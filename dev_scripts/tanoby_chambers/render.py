"""Shared renderer for the Tanoby chamber mockups: tilesets (from the working tree or any git commit) and layouts.

Mockups only; nothing here writes outside dev_scripts/tanoby_chambers/.
"""
import io
import json
import os
import re
import struct
import subprocess

from PIL import Image

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
OUT = os.path.dirname(os.path.abspath(__file__))


def git_bytes(path, rev=None):
    if rev is None:
        return open(os.path.join(ROOT, path), "rb").read()
    return subprocess.run(["git", "-C", ROOT, "show", f"{rev}:{path}"], capture_output=True, check=True).stdout


def ts_path(label):
    name = re.sub(r"^gTileset_", "", label)
    snake = re.sub(r"(?<!^)(?=[A-Z])", "_", name).lower()
    for kind in ("primary", "secondary"):
        p = f"data/tilesets/{kind}/{snake}"
        if os.path.isdir(os.path.join(ROOT, p)):
            return p
    raise SystemExit(label)


def load_pals(d, rev=None):
    pals = []
    for i in range(16):
        try:
            vals = list(map(int, git_bytes(f"{d}/palettes/{i:02d}.pal", rev).decode().split()[3:51]))
            pals.append([tuple(vals[j * 3:j * 3 + 3]) for j in range(16)])
        except Exception:
            pals.append([(0, 0, 0)] * 16)
    return pals


def load_tiles(d, rev=None):
    img = Image.open(io.BytesIO(git_bytes(f"{d}/tiles.png", rev)))
    w, h = img.size
    px = img.load()
    return [[[px[tx * 8 + x, ty * 8 + y] & 15 for x in range(8)] for y in range(8)]
            for ty in range(h // 8) for tx in range(w // 8)]


def load_metas(d, rev=None):
    data = git_bytes(f"{d}/metatiles.bin", rev)
    return [list(struct.unpack_from("<8H", data, i)) for i in range(0, len(data), 16)]


def load_attrs(d, rev=None):
    data = git_bytes(f"{d}/metatile_attributes.bin", rev)
    return list(struct.unpack(f"<{len(data)//2}H", data))


class Tilesets:
    def __init__(self, primary="gTileset_General", secondary="gTileset_TanobyChamber", rev=None, prev=None):
        pd, sd = ts_path(primary), ts_path(secondary)
        self.ptiles, self.stiles = load_tiles(pd, prev), load_tiles(sd, rev)
        self.ppals, self.spals = load_pals(pd, prev), load_pals(sd, rev)
        self.pmeta, self.smeta = load_metas(pd, prev), load_metas(sd, rev)
        self.sattr = load_attrs(sd, rev)

    @property
    def pals(self):
        return self.ppals[:6] + self.spals[6:13] + self.ppals[13:]

    def tile(self, t):
        if t < 512:
            return self.ptiles[t] if t < len(self.ptiles) else None
        return self.stiles[t - 512] if t - 512 < len(self.stiles) else None

    def entries(self, mid):
        if mid < 512:
            return self.pmeta[mid] if mid < len(self.pmeta) else None
        return self.smeta[mid - 512] if mid - 512 < len(self.smeta) else None

    def metatile(self, mid, pals=None):
        pals = pals or self.pals
        ents = self.entries(mid)
        im = Image.new("RGB", (16, 16), (255, 0, 255))
        if ents is None:
            return im
        px = im.load()
        for layer in range(2):
            for q in range(4):
                e = ents[layer * 4 + q]
                t, hf, vf, pal = e & 0x3FF, (e >> 10) & 1, (e >> 11) & 1, e >> 12
                tile = self.tile(t)
                if tile is None:
                    continue
                ox, oy = (q & 1) * 8, (q >> 1) * 8
                for y in range(8):
                    for x in range(8):
                        c = tile[7 - y if vf else y][7 - x if hf else x]
                        if c == 0 and layer == 1:
                            continue
                        px[ox + x, oy + y] = pals[pal][c]
        return im


def layout(layout_id, rev=None):
    L = json.loads(git_bytes("data/layouts/layouts.json", rev))["layouts"]
    lay = next(l for l in L if l and l.get("id") == layout_id)
    w, h = lay["width"], lay["height"]
    blocks = list(struct.unpack(f"<{w*h}H", git_bytes(lay["blockdata_filepath"], rev)))
    return lay, w, h, blocks


def render_blocks(ts, w, h, blocks, mapper=None):
    im = Image.new("RGB", (w * 16, h * 16))
    cache = {}
    for i, b in enumerate(blocks):
        mid = b & 0x3FF
        if mapper:
            mid = mapper(mid, i % w, i // w)
        if mid not in cache:
            cache[mid] = ts.metatile(mid)
        im.paste(cache[mid], ((i % w) * 16, (i // w) * 16))
    return im


class FrlgTilesets(Tilesets):
    """FRLG split: 640 primary tiles and metatiles, palettes 0-6 primary, 7-12 secondary"""
    NP = 640

    def __init__(self, primary="gTileset_BuildingFrlg", secondary="gTileset_TanobyRuinsFrlg", rev=None):
        super().__init__(primary, secondary, rev, rev)

    @property
    def pals(self):
        return self.ppals[:7] + self.spals[7:13] + self.ppals[13:]

    def tile(self, t):
        if t < self.NP:
            return self.ptiles[t] if t < len(self.ptiles) else None
        return self.stiles[t - self.NP] if t - self.NP < len(self.stiles) else None

    def entries(self, mid):
        if mid < self.NP:
            return self.pmeta[mid] if mid < len(self.pmeta) else None
        return self.smeta[mid - self.NP] if mid - self.NP < len(self.smeta) else None


FRLG_REV = "8ee39561d7^"
# what the mockups and install_a.py build from: None is the working tree; install_a.py pins it to the commit before
# look A went in, so running it again gives the same files
BASE_REV = None
CHAMBERS = ["Monean", "Liptoo", "Weepth", "Dilford", "Scufib", "Rixy", "Viapois"]


def frlg_chamber(name):
    import struct as _s
    b = git_bytes(f"data/layouts/SevenIsland_TanobyRuins_{name}Chamber_Frlg/map.bin", FRLG_REV)
    return 23, 17, list(_s.unpack(f"<{len(b)//2}H", b))
