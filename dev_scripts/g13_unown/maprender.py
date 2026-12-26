"""G13: renders a layout from the working tree (tiles and metatiles from the tileset the header names, palettes from
its palette copy), for the mockups. Mockups only; writes nothing outside dev_scripts/g13_unown/.
"""
import json
import os
import re
import struct

from PIL import Image, ImageDraw

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
HEADERS = open(os.path.join(ROOT, "src/data/tilesets/headers.h")).read()
GRAPHICS = open(os.path.join(ROOT, "src/data/tilesets/graphics.h")).read()
METAS = open(os.path.join(ROOT, "src/data/tilesets/metatiles.h")).read()


def _symbol_path(text, sym):
    m = re.search(r"\b%s\[\][^=]*=\s*(?:\{)?\s*INC\w*\(\"([^\"]+)\"" % re.escape(sym), text)
    return m.group(1) if m else None


def _header(label):
    m = re.search(r"const struct Tileset %s =\s*\{(.*?)\};" % re.escape(label), HEADERS, re.S)
    body = m.group(1)
    get = lambda k: re.search(r"\.%s = (\w+)" % k, body).group(1)
    return get("tiles"), get("palettes"), get("metatiles")


def _pal_dir(sym):
    m = re.search(r"%s\[\]\[16\] =\s*\{\s*INC\w*\(\"([^\"]+)/00\.pal\"" % re.escape(sym), GRAPHICS)
    return m.group(1)


class TS:
    def __init__(self, label):
        tiles, pals, metas = _header(label)
        tpath = _symbol_path(GRAPHICS, tiles).replace(".4bpp.lz", ".png").replace(".4bpp", ".png")
        im = Image.open(os.path.join(ROOT, tpath))
        self.tiles = []
        w, h = im.size
        px = im.load()
        for ty in range(h // 8):
            for tx in range(w // 8):
                self.tiles.append([[px[tx * 8 + x, ty * 8 + y] & 15 for x in range(8)] for y in range(8)])
        pd = _pal_dir(pals)
        self.pals = []
        for i in range(16):
            vals = list(map(int, open(os.path.join(ROOT, pd, f"{i:02d}.pal")).read().split()[3:51]))
            self.pals.append([tuple(vals[j * 3:j * 3 + 3]) for j in range(16)])
        mpath = _symbol_path(METAS, metas)
        data = open(os.path.join(ROOT, mpath), "rb").read()
        e = struct.unpack(f"<{len(data)//2}H", data)
        self.metas = [e[i:i + 8] for i in range(0, len(e), 8)]
        data = open(os.path.join(ROOT, os.path.dirname(mpath), "metatile_attributes.bin"), "rb").read()
        self.attrs = list(struct.unpack(f"<{len(data)//2}H", data))


class Pair:
    def __init__(self, primary, secondary):
        self.p, self.s = TS(primary), TS(secondary)
        self.pals = self.p.pals[:6] + self.s.pals[6:13] + self.p.pals[13:]
        self.cache = {}

    def tile(self, t):
        if t < 512:
            return self.p.tiles[t] if t < len(self.p.tiles) else None
        t -= 512
        return self.s.tiles[t] if t < len(self.s.tiles) else None

    def entries(self, mid):
        if mid < 512:
            return self.p.metas[mid] if mid < len(self.p.metas) else None
        mid -= 512
        return self.s.metas[mid] if mid < len(self.s.metas) else None

    def attr(self, mid):
        return self.p.attrs[mid] if mid < 512 else self.s.attrs[mid - 512]

    def metatile(self, mid, pals=None, layers=(0, 1)):
        key = (mid, id(pals), layers)
        if key in self.cache:
            return self.cache[key]
        pals = pals or self.pals
        im = Image.new("RGB", (16, 16), (255, 0, 255))
        ents = self.entries(mid)
        if ents:
            px = im.load()
            for layer in layers:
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
        self.cache[key] = im
        return im


def layout(layout_id):
    L = json.load(open(os.path.join(ROOT, "data/layouts/layouts.json")))["layouts"]
    lay = next(l for l in L if l and l.get("id") == layout_id)
    w, h = lay["width"], lay["height"]
    data = open(os.path.join(ROOT, lay["blockdata_filepath"]), "rb").read()
    return lay, w, h, list(struct.unpack(f"<{w*h}H", data))


def render(layout_id, blocks=None, grid=False, scale=1, pals=None):
    lay, w, h, b = layout(layout_id)
    ts = Pair(lay["primary_tileset"], lay["secondary_tileset"])
    b = blocks or b
    im = Image.new("RGB", (w * 16, h * 16))
    for i, v in enumerate(b):
        im.paste(ts.metatile(v & 0x3FF, pals), ((i % w) * 16, (i // w) * 16))
    if scale != 1:
        im = im.resize((im.width * scale, im.height * scale), Image.NEAREST)
    if grid:
        d = ImageDraw.Draw(im)
        for x in range(w):
            d.text((x * 16 * scale + 2, 2), str(x), fill=(255, 0, 0))
        for y in range(h):
            d.text((2, y * 16 * scale + 2), str(y), fill=(255, 0, 0))
    return im, ts, lay, w, h, b
