"""Read tilesets and layouts from a dev tree (git archive of origin/dev) and render them.

Everything takes the tree's path, so it works on a scratch extract without touching the main checkout.
"""
import json
import os
import re
import struct

from PIL import Image


def load_pal(p):
    if not os.path.exists(p):
        return [(255, 0, 255)] * 16
    v = open(p).read().split()
    vals = list(map(int, v[3:3 + 48]))
    return [tuple(vals[j * 3:j * 3 + 3]) for j in range(16)]


class Tree:
    def __init__(self, root):
        self.root = root
        hdr = open(f"{root}/src/data/tilesets/headers.h").read()
        gfx = open(f"{root}/src/data/tilesets/graphics.h").read()
        mts = open(f"{root}/src/data/tilesets/metatiles.h").read()
        self.sets = {}
        for m in re.finditer(r"const struct Tileset (gTileset_\w+) =\s*\{(.*?)\};", hdr, re.S):
            name, body = m.group(1), m.group(2)
            tsym = re.search(r"\.tiles = (\w+)", body).group(1)
            msym = re.search(r"\.metatiles = (\w+)", body).group(1)
            psym = re.search(r"\.palettes = (\w+)", body).group(1)
            tp = re.search(rf"{tsym}\[\] = INCGFX_U32\(\"([^\"]+)\"", gfx)
            mp = re.search(rf"{msym}\[\] = INCBIN_U16\(\"([^\"]+)\"", mts)
            pp = re.search(rf"{psym}\[\]\[16\] =\s*\{{\s*INCGFX_U16\(\"([^\"]+)\"", gfx)
            if not tp or not mp:
                continue
            png = tp.group(1)
            if ".4bpp" in png:
                png = png.rsplit(".4bpp", 1)[0] + ".png"
            self.sets[name] = dict(png=f"{root}/{png}", meta=f"{root}/{mp.group(1)}",
                                   dir=os.path.dirname(f"{root}/{png}"),
                                   sec="isSecondary = TRUE" in body)
        self.layouts = {L["name"]: L for L in json.load(open(f"{root}/data/layouts/layouts.json"))["layouts"] if "name" in L}
        self._ts = {}

    def ts(self, name):
        if name not in self._ts:
            self._ts[name] = Tileset(self.sets[name])
        return self._ts[name]

    def pair(self, primary, secondary):
        return Pair(self.ts(primary), self.ts(secondary) if secondary else None)

    def layout(self, name):
        L = self.layouts[name]
        w, h = L["width"], L["height"]
        raw = open(f"{self.root}/{L['blockdata_filepath']}", "rb").read()
        cells = list(struct.unpack(f"<{w * h}H", raw[:w * h * 2]))
        return L, w, h, cells


class Tileset:
    def __init__(self, info):
        self.info = info
        self.dir = info["dir"]
        im = Image.open(info["png"])
        if im.mode != "P":
            im = im.convert("P")
        self.img = im
        w, h = im.size
        px = im.load()
        self.cols = w // 8
        self.tiles = [tuple(px[tx * 8 + x, ty * 8 + y] & 15 for y in range(8) for x in range(8))
                      for ty in range(h // 8) for tx in range(w // 8)]
        self.pals = [load_pal(os.path.join(self.dir, "palettes", f"{i:02d}.pal")) for i in range(16)]
        self.pla = {}
        for i in range(16):
            p = os.path.join(self.dir, "palettes", f"{i:02d}.pla")
            if os.path.exists(p):
                self.pla[i] = [int(x) for x in open(p).read().split("\n") if x.strip() and not x.startswith("#")]
        raw = open(info["meta"], "rb").read()
        self.metas = [list(struct.unpack_from("<8H", raw, i)) for i in range(0, len(raw), 16)]
        ap = os.path.join(self.dir, "metatile_attributes.bin")
        araw = open(ap, "rb").read() if os.path.exists(ap) else b""
        self.attrs = list(struct.unpack(f"<{len(araw) // 2}H", araw)) if araw else []


class Pair:
    def __init__(self, p, s):
        self.p, self.s = p, s

    def tile(self, n):
        src, j = (self.p, n) if n < 512 else (self.s, n - 512)
        if src is None or j >= len(src.tiles):
            return (0,) * 64
        return src.tiles[j]

    def pal(self, n):
        return self.p.pals[n] if n < 6 or self.s is None else self.s.pals[n]

    def meta(self, n):
        return self.p.metas[n] if n < 512 else self.s.metas[n - 512]

    def attr(self, n):
        a = self.p.attrs if n < 512 else self.s.attrs
        k = n if n < 512 else n - 512
        return a[k] if k < len(a) else 0

    def layer_type(self, n):
        return (self.attr(n) >> 12) & 0xF

    def draw_entry(self, img, e, ox, oy, transparent, pals=None):
        t = self.tile(e & 0x3FF)
        hf, vf, pn = e >> 10 & 1, e >> 11 & 1, e >> 12
        cols = (pals or {}).get(pn) or self.pal(pn)
        px = img.load()
        for y in range(8):
            for x in range(8):
                c = t[(7 - y if vf else y) * 8 + (7 - x if hf else x)]
                if c == 0 and transparent:
                    continue
                X, Y = ox + x, oy + y
                if 0 <= X < img.width and 0 <= Y < img.height:
                    px[X, Y] = cols[c]

    def draw_meta(self, img, n, ox, oy, layers=(0, 1), pals=None):
        m = self.meta(n)
        for li, layer in enumerate(layers):
            for i in range(4):
                self.draw_entry(img, m[layer * 4 + i], ox + (i % 2) * 8, oy + (i // 2) * 8,
                                transparent=li > 0, pals=pals)


TINT_NIGHT = (0.456, 0.456, 0.615)   # src/overworld.c
LIGHT = (248, 224, 120)              # src/palette.c DEFAULT_LIGHT_COLOR


def night(pal, pla):
    """The game's full-night colours: lights (.pla) blend halfway to colour 0 (or the default light), the rest tint."""
    lamp = pal[0] if 0 in pla else LIGHT
    out = []
    for i, c in enumerate(pal):
        if i in pla and i != 0:
            out.append(tuple(int(c[k] + (lamp[k] - c[k]) * 16 / 32) for k in range(3)))
        else:
            out.append(tuple(min(248, int(c[k] * TINT_NIGHT[k])) for k in range(3)))
    return out


def night_pals(pair):
    out = {}
    for n in range(13):
        src = pair.p if n < 6 or pair.s is None else pair.s
        out[n] = night(src.pals[n], src.pla.get(n, []))
    return out


def render_area(pair, cells, w, x0, y0, x1, y1, at_night=False, pals=None):
    img = Image.new("RGB", ((x1 - x0) * 16, (y1 - y0) * 16))
    if at_night and pals is None:
        pals = night_pals(pair)
    for y in range(y0, y1):
        for x in range(x0, x1):
            pair.draw_meta(img, cells[y * w + x] & 0x3FF, (x - x0) * 16, (y - y0) * 16, pals=pals)
    return img
