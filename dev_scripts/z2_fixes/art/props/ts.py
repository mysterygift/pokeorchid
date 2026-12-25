"""Z2 props: read any tileset the way the game links it (headers.h -> graphics.h / metatiles.h), render metatiles and map crops,
and count free tile slots across every tileset that shares a tiles.png. Mockups only: nothing here writes data/."""
import json, os, re, struct
from PIL import Image

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", "..", "..", ".."))
SRC = os.path.join(ROOT, "src", "data", "tilesets")


def _read(n):
    return open(os.path.join(SRC, n)).read()


def _registry():
    hdr, gfx, mt = _read("headers.h"), _read("graphics.h"), _read("metatiles.h")
    tiles = dict(re.findall(r'(gTilesetTiles_\w+)\[\]\s*=\s*INCGFX_U32\("([^"]+)\.png"', gfx))
    tiles.update(dict(re.findall(r'(gTilesetTiles_\w+)\[\]\s*=\s*INCGFX_U32\("([^"]+)"', gfx)))
    tiles = {k: (v if v.endswith(".png") else v + ".png") for k, v in tiles.items()}
    pals = {}
    for name, body in re.findall(r'(gTilesetPalettes_\w+)\[\]\[16\]\s*=\s*\{(.*?)\};', gfx, re.S):
        pals[name] = re.findall(r'"([^"]+\.pal)"', body)
    metas = dict(re.findall(r'(gMetatiles_\w+)\[\]\s*=\s*INCBIN_U16\("([^"]+)"\)', mt))
    attrs = dict(re.findall(r'(gMetatileAttributes_\w+)\[\]\s*=\s*INCBIN_U16\("([^"]+)"\)', mt))
    reg = {}
    for name, body in re.findall(r'const struct Tileset (gTileset_\w+)\s*=\s*\{(.*?)\};', hdr, re.S):
        g = lambda k: (re.search(r'\.%s\s*=\s*(\w+)' % k, body) or [None, None])[1]
        reg[name] = dict(secondary=g("isSecondary") == "TRUE", tiles=tiles.get(g("tiles")), tiles_sym=g("tiles"),
                         pals=pals.get(g("palettes")), meta=metas.get(g("metatiles")), attr=attrs.get(g("metatileAttributes")))
    return reg


REG = _registry()


def load_pal(path):
    v = open(os.path.join(ROOT, path)).read().split()
    n = int(v[2])
    return [tuple(map(int, v[3 + i * 3:6 + i * 3])) for i in range(n)]


class TS:
    def __init__(self, name):
        r = REG[name]
        self.name, self.secondary = name, r["secondary"]
        self.tiles_path = r["tiles"]
        im = Image.open(os.path.join(ROOT, r["tiles"]))
        assert im.mode == "P"
        px, w = im.load(), im.width // 8
        self.tiles = [[[px[(t % w) * 8 + x, (t // w) * 8 + y] & 15 for x in range(8)] for y in range(8)]
                      for t in range(w * (im.height // 8))]
        self.pals = [load_pal(p) for p in r["pals"]]
        raw = open(os.path.join(ROOT, r["meta"]), "rb").read()
        self.meta = [list(struct.unpack_from("<8H", raw, i)) for i in range(0, len(raw), 16)]
        self.meta_path, self.attr_path = r["meta"], r["attr"]


class Pair:
    def __init__(self, primary, secondary):
        self.p, self.s = TS(primary), TS(secondary)

    def tile(self, n):
        t = self.p.tiles if n < 512 else self.s.tiles
        n = n if n < 512 else n - 512
        return t[n] if n < len(t) else [[0] * 8 for _ in range(8)]

    def pal(self, n):
        return (self.p if n < 6 else self.s).pals[n]

    def meta(self, n):
        return self.p.meta[n] if n < 512 else self.s.meta[n - 512]

    def entry(self, img, e, ox, oy, transparent):
        t, hf, vf, cols = self.tile(e & 0x3FF), e >> 10 & 1, e >> 11 & 1, self.pal(e >> 12)
        px = img.load()
        for y in range(8):
            for x in range(8):
                c = t[7 - y if vf else y][7 - x if hf else x]
                if c == 0 and transparent:
                    continue
                if 0 <= ox + x < img.width and 0 <= oy + y < img.height:
                    px[ox + x, oy + y] = cols[c]

    def draw_meta(self, img, m, ox, oy, entries=None):
        e = entries or self.meta(m)
        for li in range(2):
            for i in range(4):
                self.entry(img, e[li * 4 + i], ox + (i % 2) * 8, oy + (i // 2) * 8, transparent=li > 0)


LAYOUTS = [l for l in json.load(open(os.path.join(ROOT, "data/layouts/layouts.json")))["layouts"] if l]


def layout(lid):
    return next(l for l in LAYOUTS if l["id"] == lid)


def cells(lay):
    raw = open(os.path.join(ROOT, lay["blockdata_filepath"]), "rb").read()
    return list(struct.unpack("<%dH" % (len(raw) // 2), raw))


def find(secondary, ids):
    """[(layout id, x, y, metatile)] for every cell drawing one of ids, in layouts on this secondary"""
    out = []
    for l in LAYOUTS:
        if l.get("secondary_tileset") != secondary:
            continue
        try:
            c = cells(l)
        except FileNotFoundError:
            continue
        for i, v in enumerate(c):
            if v & 0x3FF in ids:
                out.append((l["id"], i % l["width"], i // l["width"], v & 0x3FF))
    return out


def render_map(lay, x0, y0, w, h, pair=None, override=None):
    """crop of a map at 1x. override: {metatile id: 8 entries} to draw in place of the tileset's own"""
    pair = pair or Pair(lay["primary_tileset"], lay["secondary_tileset"])
    c, W = cells(lay), lay["width"]
    img = Image.new("RGB", (w * 16, h * 16), (0, 0, 0))
    for y in range(h):
        for x in range(w):
            X, Y = x0 + x, y0 + y
            if 0 <= X < W and 0 <= Y < lay["height"]:
                m = c[Y * W + X] & 0x3FF
                pair.draw_meta(img, m, x * 16, y * 16, (override or {}).get(m))
    return img


# ------------------------------------------------------------------ room: which tile slots no metatile references
def sharers(tiles_path):
    return [n for n, r in REG.items() if r["tiles"] == tiles_path and r["meta"]]


def used_slots(tiles_path):
    """tile slots (local index) referenced by any metatile of any tileset whose tiles are this png; secondaries reference
    512+, primaries 0-511"""
    used, sec = set(), None
    for n in sharers(tiles_path):
        r = REG[n]
        sec = r["secondary"]
        raw = open(os.path.join(ROOT, r["meta"]), "rb").read()
        for (e,) in struct.iter_unpack("<H", raw):
            t = e & 0x3FF
            if r["secondary"]:
                if t >= 512:
                    used.add(t - 512)
            elif t < 512:
                used.add(t)
    return used, sec


def free_slots(tiles_path, cap=None):
    """free secondary slots (local index), never 496-511, and never past the png's own tile count or a -num_tiles cap"""
    used, sec = used_slots(tiles_path)
    im = Image.open(os.path.join(ROOT, tiles_path))
    n = (im.width // 8) * (im.height // 8)
    gfx = _read("graphics.h")
    m = re.search(re.escape(tiles_path) + r'"[^)]*-num_tiles (\d+)', gfx)
    lim = min(n, int(m.group(1))) if m else n
    lim = min(lim, cap or 512)
    return [i for i in range(1, lim) if i not in used and not 496 <= i <= 511], lim, n


def sprite(path="brendan/walking.png", pal="brendan.pal", frame=0, hflip=False):
    """an overworld sprite frame as RGBA (frames 0 down, 1 up, 2 left)"""
    im = Image.open(os.path.join(ROOT, "graphics/object_events/pics/people", path))
    cols = load_pal("graphics/object_events/palettes/" + pal)
    fw = im.height if im.width > im.height else im.width
    fw = 16 if im.height == 32 else fw
    out = Image.new("RGBA", (fw, im.height), (0, 0, 0, 0))
    px, o = im.load(), out.load()
    for y in range(im.height):
        for x in range(fw):
            i = px[frame * fw + x, y] & 15
            if i:
                o[fw - 1 - x if hflip else x, y] = cols[i] + (255,)
    return out


def with_player(img, tx, ty, frame=0, hflip=False):
    """the player standing on cell (tx, ty) of a crop"""
    im = img.convert("RGBA")
    s = sprite(frame=frame, hflip=hflip)
    im.alpha_composite(s, (tx * 16, ty * 16 + 16 - s.height))
    return im.convert("RGB")
