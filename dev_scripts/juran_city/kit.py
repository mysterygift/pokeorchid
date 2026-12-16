"""Canvas, palettes and checks for Juran City's buildings. Every building is solids in plan, drawn by tile_depth/depth.Stage."""
import os
import struct
import sys

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
sys.path[:0] = [os.path.join(ROOT, "dev_scripts", "tile_depth"), os.path.join(ROOT, "dev_scripts", "rail_tileset")]
from tsio import Pair  # noqa: E402
from depth import Stage, chamfer, oval, sel_out  # noqa: E402,F401

# Mauville Game Corner's own palette (its slots 1-14), with the door's dark from General in the slot that held grass
CASINO = dict(W=(255, 255, 255), m=(148, 222, 205), M=(123, 180, 172), b=(131, 164, 205), g=(131, 131, 139), s=(98, 98, 123),
              n=(65, 74, 106), N=(41, 49, 90), Y=(246, 197, 98), C=(148, 222, 255), P=(230, 172, 238), p=(213, 139, 222),
              q=(197, 115, 164), r=(148, 98, 106), D=(65, 49, 65))
# glass and steel: General's blues and greys, with a lit glass and the sea green the Pokemon Mart never uses
GLASS = dict(W=(255, 255, 255), E=(222, 230, 238), L=(189, 205, 230), l=(156, 180, 222), g=(131, 131, 139), s=(98, 98, 123),
             n=(65, 74, 106), N=(41, 49, 90), C=(172, 222, 255), c=(115, 189, 246), k=(82, 139, 197), K=(74, 115, 172),
             t=(148, 213, 197), T=(98, 172, 180), Y=(246, 197, 98))
# flats: warm render with two accents, window blue from the same family
FLATS = dict(W=(255, 255, 246), e=(246, 230, 205), E=(230, 205, 172), f=(205, 172, 139), F=(164, 131, 115), u=(115, 90, 98),
             U=(74, 65, 90), o=(255, 189, 131), O=(238, 148, 115), R=(205, 98, 90), c=(115, 189, 246), k=(82, 139, 197),
             t=(148, 213, 180), T=(98, 172, 148), g=(172, 164, 164))
PALS = {"casino": CASINO, "glass": GLASS, "flats": FLATS}
DARK = {"casino": dict(W="b", m="M", M="n", b="n", g="n", s="n", n="N", Y="r", C="b", P="q", p="q", q="r", r="n"),
        "glass": dict(W="s", E="s", L="s", l="s", g="n", s="n", n="N", C="K", c="K", k="n", K="n", t="K", T="n", Y="s"),
        "flats": dict(W="F", e="F", E="u", f="u", F="u", u="U", o="R", O="R", R="u", c="k", k="U", t="T", T="u", g="u")}
LIT = {"casino": dict(W="C", P="q", p="q", q="r", r="n", Y="r", g="s", b="s", C="b", m="M"),
       "glass": dict(W="g", E="g", L="g", l="g", C="k", c="K", g="s", t="T", T="K"),
       "flats": dict(W="F", e="F", E="F", f="F", o="O", O="R", t="T", g="u", R="u")}


class Canvas:
    """w x h in cells. px holds colours or None"""

    def __init__(self, w, h, pal):
        self.cw, self.ch, self.w, self.h, self.name = w, h, w * 16, h * 16, pal
        self.c = PALS[pal]
        self.px = [[None] * self.w for _ in range(self.h)]
        self.shade = set()                                       # ground pixels it shades, piece coordinates

    def put(self, x, y, k):
        if 0 <= x < self.w and 0 <= y < self.h and k:
            self.px[y][x] = self.c[k] if isinstance(k, str) else k

    def rect(self, x0, y0, x1, y1, k):
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                self.put(x, y, k)

    def draw(self, x, y, rows, key=None):
        for j, r in enumerate(rows.split()):
            for i, ch in enumerate(r):
                if ch != ".":
                    self.put(x + i, y + j, key[ch] if key else ch)

    def edge(self, thin=3):
        d, l = DARK[self.name], LIT[self.name]
        return sel_out(self, {self.c[k]: self.c[v] for k, v in d.items()}, {self.c[k]: self.c[v] for k, v in l.items()}, thin)

    def drop(self, x0, x1, y0, y1, reach=16):
        """ground shadow, Rustboro's kind: the foot (px, on the 8 px grid) dragged right and down at 45 degrees, so it's few tiles"""
        for k in range(1, reach + 1):
            for x in range(x0 + k, x1 + k + 1):
                for y in (y1 + k,):
                    self.shade.add((x - 0, y))
            for y in range(y0 + k, y1 + k + 1):
                self.shade.add((x1 + k, y))

    def image(self):
        im = Image.new("RGBA", (self.w, self.h))
        for y in range(self.h):
            for x in range(self.w):
                if self.px[y][x]:
                    im.putpixel((x, y), self.px[y][x] + (255,))
        return im


def tiles_of(cv):
    """unique 8x8 tiles, flips merged, as colours"""
    out = set()
    for ty in range(cv.h // 8):
        for tx in range(cv.w // 8):
            t = tuple(tuple(cv.px[ty * 8 + y][tx * 8 + x] or 0 for x in range(8)) for y in range(8))
            if any(any(r) for r in t):
                out.add(min(t, tuple(r[::-1] for r in t), t[::-1], tuple(r[::-1] for r in t[::-1]), key=repr))
    return out


def clashes(cv):
    ok = set(cv.c.values())
    return sum(1 for r in cv.px for c in r if c and c not in ok)


# ------------------------------------------------------------------ vanilla: Mauville's Game Corner, off its grass
def game_corner():
    p = Pair("primary/general", "secondary/mauville")
    c = struct.unpack("<800H", open(os.path.join(HERE, "ref", "MauvilleCity.bin"), "rb").read())
    im = Image.new("RGB", (7 * 16, 5 * 16))
    for y in range(5):
        for x in range(7):
            p.render_meta(im, c[(y + 10) * 40 + x + 5] & 0x3ff, x * 16, y * 16)
    grass = {(115, 197, 164), (164, 213, 197), (65, 180, 131), (24, 164, 106), (106, 90, 90), (222, 106, 98), (255, 197, 148), (222, 148, 115),
             (164, 98, 90), (65, 57, 49)}
    px = im.load()
    out = [[px[x, y] for x in range(im.width)] for y in range(im.height)]
    todo = [(x, y) for x in range(im.width) for y in (0, im.height - 1)] + [(x, y) for y in range(im.height) for x in (0, im.width - 1)]
    while todo:
        x, y = todo.pop()
        if 0 <= x < im.width and 0 <= y < im.height and out[y][x] in grass:
            out[y][x] = None
            todo += [(x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)]
    return out


# ------------------------------------------------------------------ lettering, 4 to 5 px wide capitals
FONT = {"A": ".##. #..# #### #..# #..#", "C": ".### #... #... #... .###", "D": "###. #..# #..# #..# ###.", "E": "### #.. ##. #.. ###",
        "G": ".### #... #.## #..# .###", "H": "#..# #..# #### #..# #..#", "I": "# # # # #", "J": "..# ..# ..# #.# .#.", "L": "#.. #.. #.. #.. ###",
        "N": "#..# ##.# #.## #..# #..#", "O": ".##. #..# #..# #..# .##.", "R": "###. #..# ###. #.#. #..#", "S": ".### #... .##. ...# ###.",
        "T": "### .#. .#. .#. .#.", "U": "#..# #..# #..# #..# .##.", "&": ".#.. #.#. .#.# #.#. .#.#", " ": ".. .. .. .. ..",
        "B": "###. #..# ###. #..# ###.", "K": "#..# #.#. ##.. #.#. #..#", "P": "###. #..# ###. #... #...", "M": "#...# ##.## #.#.# #...# #...#",
        "1": ".# ## .# .# .#", "2": "##. ..# .#. #.. ###", "4": "#.# #.# ### ..# ..#", "6": ".## #.. ### #.# ###", "8": "### #.# ### #.# ###"}


def text_width(s):
    return sum(len(FONT[ch].split()[0]) + 1 for ch in s) - 1


def text(cv, x, y, s, k, shade=None):
    for ch in s:
        g = FONT[ch].split()
        for j, r in enumerate(g):
            for i, v in enumerate(r):
                if v == "#":
                    if shade:
                        cv.put(x + i + 1, y + j + 1, shade)
        for j, r in enumerate(g):
            for i, v in enumerate(r):
                if v == "#":
                    cv.put(x + i, y + j, k)
        x += len(g[0]) + 1


def union(cvs):
    out = {}
    for c in cvs:
        for t in tiles_of(c):
            out.setdefault((c.name, t), 0)
    return len(out)
