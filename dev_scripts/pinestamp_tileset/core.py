"""Pinestamp Town tileset: palettes and the small drawing kit. Nothing here touches a tileset or a map.

A new secondary has palettes 6-12, but 11 must stay as Tosa Port's: General's Pokemon Centre and Mart metatiles draw
their lit glass with it (and 11.pla makes it glow at night). 8, 9 and 10 keep one slot order
    1 white  2 shade  3 ink  4-7 wood  8-10 ramp A  11-13 ramp B  14 15 extras
so the same 8x8 tile in another palette is the same awning in another colour, at no cost in tiles.
  6  log roof   Mauville 6 with its tan logs darkened (slots unchanged)
  7  log wall   General 5 with its tan logs darkened (slots unchanged)
  8  warm       red, gold, steel: poles, lanterns, red and gold stalls
  9  cool       blue, pink, purple, green: blue and pink stalls, greenhouse
  10 crops      greens, oranges, red, aubergine
  12 farm       hay, barn red, steel, glass: tractor, barn, tin roofs, thatch
Soil uses General's palette 3, benches General's palette 2.
"""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
for d in ("tile_depth", "rail_tileset"):
    sys.path.insert(0, os.path.join(ROOT, "dev_scripts", d))
import depth, tsio  # noqa: E402,F401

WOODS = {                                                   # light, main, dark, darkest: replaces the four tans
    "walnut": [(205, 156, 115), (172, 115, 82), (131, 82, 65), (90, 57, 57)],
    "dark oak": [(172, 123, 90), (139, 90, 65), (106, 65, 57), (74, 49, 49)],
    "smoked cedar": [(148, 123, 115), (115, 90, 90), (82, 65, 74), (57, 49, 57)],
}
WOOD = "walnut"
TAN = [(238, 230, 164), (222, 205, 131), (213, 180, 106), (205, 156, 82)]
SLOTS = "wsiLMDKabcdefxy"
WHITE, SHADE, INK = (255, 255, 255), (213, 213, 230), (57, 49, 65)


def pal(white, shade, ink, wood, a, b, extra):
    return dict(zip(SLOTS, [white, shade, ink] + list(wood) + a + b + extra))


def palettes(wood=WOOD):
    w = WOODS[wood]
    return {
        8: pal(WHITE, SHADE, INK, w, [(246, 139, 115), (222, 65, 65), (156, 41, 65)],
               [(255, 238, 139), (246, 189, 65), (213, 115, 49)], [(172, 180, 197), (106, 115, 139)]),
        9: pal(WHITE, SHADE, INK, w, [(148, 205, 255), (90, 139, 230), (65, 82, 164)],
               [(255, 189, 213), (230, 115, 164), (148, 82, 156)], [(131, 205, 123), (41, 139, 98)]),
        10: pal(WHITE, SHADE, INK, w, [(172, 230, 106), (98, 180, 74), (41, 115, 65)],
                [(255, 213, 90), (246, 148, 49), (197, 82, 41)], [(213, 49, 65), (123, 65, 139)]),
        12: pal(WHITE, (213, 222, 230), INK, [(246, 230, 148), (222, 189, 98), (189, 139, 65), (131, 90, 57)],
                [(230, 106, 82), (197, 57, 57), (131, 41, 57)], [(164, 180, 197), (115, 131, 156), (74, 82, 115)],
                [(148, 213, 246), (82, 148, 213)]),
    }


P = palettes()
# General's palette 3 (soil) and 2 (grass, benches)
S1, S2, S3, S4, S5 = (189, 148, 139), (156, 115, 115), (131, 90, 90), (98, 65, 82), (65, 49, 65)
G0, G1, G2, G3 = (164, 213, 197), (115, 197, 164), (65, 180, 131), (24, 164, 106)


class Art:
    def __init__(self, w, h):
        self.w, self.h = w, h
        self.px = [[None] * w for _ in range(h)]

    def put(self, x, y, c):
        if 0 <= x < self.w and 0 <= y < self.h:
            self.px[y][x] = c

    def get(self, x, y):
        return self.px[y][x] if 0 <= x < self.w and 0 <= y < self.h else None

    def rect(self, x0, y0, x1, y1, c):
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                self.put(x, y, c)
        return self

    def rows(self, x0, y0, text, p):
        """pixel art, one character a pixel, letters = SLOTS of palette p; '.' leaves what is there"""
        for y, r in enumerate(text.split()):
            for x, c in enumerate(r):
                if c != ".":
                    self.put(x0 + x, y0 + y, p[c])
        return self

    def blit(self, o, ox=0, oy=0):
        for y in range(o.h):
            for x in range(o.w):
                if o.px[y][x] is not None:
                    self.put(ox + x, oy + y, o.px[y][x])
        return self

    def flip(self):
        a = Art(self.w, self.h)
        a.px = [r[::-1] for r in self.px]
        return a

    def mask(self, cells, c, ox=0, oy=0):
        for x, y in cells:
            self.put(ox + x, oy + y, c(x, y) if callable(c) else c)
        return self


def disc(a, cx, cy, r, f):
    """round thing centred on a half pixel grid; f(dx, dy, distance / r) -> colour"""
    for y in range(int(cy - r - 1), int(cy + r + 2)):
        for x in range(int(cx - r - 1), int(cx + r + 2)):
            dx, dy = x + .5 - cx, y + .5 - cy
            q = (dx * dx + dy * dy) ** .5 / r
            if q <= 1:
                a.put(x, y, f(dx, dy, q))


def hsh(x, y, n):
    return (x * 73 + y * 151 + x * y * 31) % n


# one step down in each ramp, whichever palette it is in (V2 shading)
DARK = {WHITE: SHADE}
for _n, _p in P.items():
    if _n == 12:
        continue
    for _c, _d in ("LM", "MD", "DK", "ab", "bc", "de", "ef"):
        DARK[_p[_c]] = _p[_d]
DARK[P[8]["x"]] = P[8]["y"]
DARK[P[9]["x"]] = P[9]["y"]
DARK12 = {P[12][c]: P[12][d] for c, d in ("ws", "LM", "MD", "DK", "ab", "bc", "de", "ef", "xy")}


# outlines: every colour -> the deep tone of its own ramp (sides and foot), or one softer step (lit top)
OUT_D, OUT_L = {}, {}
for _n, _p in P.items():
    _d, _l = {}, {}
    for _c in "abc":
        _d[_p[_c]] = _p["c"]
    for _c in "def":
        _d[_p[_c]] = _p["f"]
    for _c in "LMD":
        _d[_p[_c]] = _p["K"]
    _d[_p["w"]] = _d[_p["s"]] = {8: _p["y"], 9: _p["c"], 10: _p["K"], 12: _p["f"]}[_n]
    _d[_p["x"]] = {8: _p["y"], 9: _p["y"], 10: _p["K"], 12: _p["f"]}[_n]
    if _n == 12:
        _d[_p["y"]] = _p["f"]
    for _a, _b in ("ws", "LM", "ab", "de"):
        _l[_p[_a]] = _p[_b]
    if _n == 9:
        _l[_p["w"]] = _p["b"]; _l[_p["s"]] = _p["b"]
    if _n in (8, 12):
        _l[_p["w"]] = _l[_p["s"]] = _p["x" if _n == 8 else "e"]
    OUT_D[_n], OUT_L[_n] = _d, _l


def outline(a, n, thin=3):
    return depth.sel_out(a, OUT_D[n], OUT_L[n], thin)
