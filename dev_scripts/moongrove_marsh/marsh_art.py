"""Moongrove Marsh: draws the marsh and its three groves whole, square by square, for build.py to cut into tiles.

Lifted as they are: Tork's willows standing in water (dev_scripts/moongrove_gym/art.py), Pacifidlog's strong currents, General's sea, grass,
dirt and trees, Tosa Reserve's lily pads and reeds. Drawn new, in General's own colours: the banks, the mudflats' edges and the furrows a
race leaves. Everything stands in the middle layer over the sea, so all of it's COVERED and the fog lies on top (as in the Gym).
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "..", "moongrove_gym"))
import art as G  # noqa: E402
from art import Art, GEN, P2, P3, P4, SLIM, WIDE, lift, run  # noqa: E402

GRASS, DIRT, SEA = lift(GEN, [(0x001,)]), lift(GEN, [(0x10C,)]), 0x170
WATER_HUES = {(98, 172, 238), (115, 189, 246), (115, 197, 164), (164, 213, 197)}
LILY = [lift(GEN, [(m,)], (), 1) for m in (0x330, 0x331)]
REED = [lift(GEN, [(m,)], (), 1) for m in (0x332, 0x333)]
INK, DARK, FACE, LIT = P3[8], P3[14], P3[13], P3[12]                      # a bank, from its foot to its lip
WET, SHINE = P3[14], P3[11]
AROUND = [(-1, -1), (0, -1), (1, -1), (-1, 0), (1, 0), (-1, 1), (0, 1), (1, 1)]


def edge(px, py, open_, wide):
    """how far a pixel is inside its shape: (squares' width left on the nearest open side, that side), corners rounded.
    open_: the neighbours (dx, dy) that aren't the same ground; wide: the rim's width for each side"""
    best = None
    dist = {(0, -1): py, (0, 1): 15 - py, (-1, 0): px, (1, 0): 15 - px}
    for s, d in dist.items():
        if s in open_ and (best is None or d - wide[s] < best[0] - wide[best[1]]):
            best = (d, s)
    for cx, cy in ((-1, -1), (1, -1), (-1, 1), (1, 1)):
        ax, ay = (px if cx < 0 else 15 - px), (py if cy < 0 else 15 - py)
        if (cx, 0) in open_ and (0, cy) in open_ and ax < 5 and ay < 5:     # a corner sticking out
            d = 5 - ((5 - ax) ** 2 + (5 - ay) ** 2) ** .5
            s = (0, cy)
            if best is None or d - wide[s] < best[0] - wide[best[1]]:
                best = (d, s)
        elif (cx, cy) in open_ and (cx, 0) not in open_ and (0, cy) not in open_:   # a notch
            d = max(ax, ay)
            s = (0, cy)
            if ax < wide[(cx, 0)] and ay < wide[s] and (best is None or d - wide[s] < best[0] - wide[best[1]]):
                best = (d, s)
    return best


BANK = {(0, -1): 3, (0, 1): 6, (-1, 0): 3, (1, 0): 3}
FLAT = {(0, -1): 2, (0, 1): 3, (-1, 0): 2, (1, 0): 2}


def bank(open_):
    """dry ground with the water's edge on the open sides"""
    a = Art(16, 16)
    for y in range(16):
        for x in range(16):
            e = edge(x, y, open_, BANK)
            c = GRASS.px[y][x]
            if e and e[0] < BANK[e[1]]:
                d, s = int(e[0]) if e[0] >= 0 else -1, e[1]
                if d < 0:
                    continue
                if s == (0, 1):
                    c = (INK, DARK, DARK if (x * 5 + y) % 7 < 2 else FACE, FACE, FACE if (x * 3) % 8 < 2 else LIT, P2[14])[d]
                elif s == (0, -1):
                    c = (INK, FACE, LIT)[d]
                else:
                    c = (INK, FACE, LIT)[d]
            a.px[y][x] = c
    return a


def mud(open_, race=None, wet=0):
    """a flat at low tide; race: which way the water ran off it"""
    a = Art(16, 16)
    for y in range(16):
        for x in range(16):
            e = edge(x, y, open_, FLAT)
            c = DIRT.px[y][x]
            if race in ("l", "r") and y % 8 in (3, 4):
                c = (WET if y % 8 == 3 else SHINE) if (x + (y // 8) * 5) % 16 > 2 else c
            elif race in ("u", "d") and x % 8 in (3, 4):
                c = (WET if x % 8 == 3 else SHINE) if (y + (x // 8) * 5) % 16 > 2 else c
            elif (x, y) in PUDDLES[wet]:
                c = PUDDLES[wet][x, y]
            if e and e[0] < FLAT[e[1]]:
                d = int(e[0]) if e[0] >= 0 else -1
                if d < 0:
                    continue
                c = (WET, FACE, SHINE)[d]
            a.px[y][x] = c
    return a


def puddle(x0, y0, w, h):
    """standing water, dark round the edge, a glint along its near side"""
    out = {}
    for y in range(h):
        for x in range(w):
            r = ((x - (w - 1) / 2) / (w / 2)) ** 2 + ((y - (h - 1) / 2) / (h / 2)) ** 2
            if r < 1:
                out[x0 + x, y0 + y] = WET if r > .45 or y == 0 else P4[13] if y < h - 2 else P4[11]
        for x in range(2, w - 2):
            out.setdefault((x0 + x, y0 + h), SHINE)
    return out


PUDDLES = [{}, puddle(3, 4, 9, 5), {**{(x, 5 + x % 2): WET for x in range(8, 13)}, **{(x, 11): SHINE for x in range(2, 6)}}]


def shoal():
    """a flat at high tide: the mud showing through the water, darker"""
    a = Art(16, 16)
    for y in range(16):
        for x in range(16):
            blob = ((x - 5) / 4.5) ** 2 + ((y - 5) / 2.5) ** 2 < 1 or ((x - 11) / 3.5) ** 2 + ((y - 12) / 2) ** 2 < 1
            if blob and (x + y) % 2 == 0:
                a.px[y][x] = P4[9]
    return a


def darker(c, n):
    ramp = [P2[1], P2[2], P2[3], P2[4], P3[8]]
    if c in ramp:
        return ramp[min(ramp.index(c) + n, 3)]
    return {P3[13]: P3[8], G.P5[14]: P3[13], P4[11]: P4[13], P4[13]: P4[9]}.get(c, c)


class Scene:
    """w x h squares. ground: {(x, y): letter} as marsh_maze.py's, with # for trees. tide: which of the two to draw"""

    def __init__(self, w, h, ground):
        self.w, self.h, self.g = w, h, ground
        self.a = Art(w * 16, h * 16)
        self.base = {}                                                      # square -> metatile of General drawn as it is
        self.seams = set()

    def same(self, x, y, kinds):
        p = min(max(x, 0), self.w - 1), min(max(y, 0), self.h - 1)          # the ground runs on past the map's edge
        return self.g.get(p, "#") in kinds

    def shores(self):
        for (x, y), c in self.g.items():
            if c in "LT":
                o = {d for d in AROUND if not self.same(x + d[0], y + d[1], "LT")}
                if o:
                    self.a.paste(bank(o), x * 16, y * 16)
                elif (x, y) not in self.base:
                    self.base[x, y] = 0x00D if c == "T" else 0x001
            elif c in "Mrlud":
                o = {d for d in AROUND if not self.same(x + d[0], y + d[1], "MrludLT")}
                self.a.paste(mud(o, None if c == "M" else c, 0 if c != "M" else (0, 0, 1, 0, 2, 2, 0)[(x * 5 + y * 3 + x * y) % 7]), x * 16, y * 16)

    def trees(self, x, y, n):
        """a line of n squares of willows whose feet are in row y + 2"""
        x *= 16
        if n == 1:                                                          # behind the next one along
            return self.a.paste(SLIM, x - 16, y * 16)
        for t in run(n):
            self.a.paste(t, x, y * 16)
            x += t.w

    def seam(self, x, y):
        """a grotto between two willows whose feet are in row y: squares x and x + 1"""
        self.a.paste(SLIM, (x - 1) * 16, (y - 2) * 16), self.a.paste(SLIM, (x + 1) * 16, (y - 2) * 16)
        mid = (x + 1) * 16
        for j in range(30):                                                 # a gap a person wide, its leaves in shadow
            yy, half = y * 16 + 13 - j, 6 if 3 < j < 22 else 5 - max(0, j - 22) // 2
            for xx in range(mid - half, mid + half):
                deep = 2 if mid - half + 2 <= xx < mid + half - 2 and j < 24 else 1
                c = self.a.px[yy][xx]
                self.a.px[yy][xx] = darker(c, deep) if c else P2[4] if j > 6 else P4[9]
        self.seams |= {(x, y), (x + 1, y)}

    def dress(self, pieces):
        for x, y, p in pieces:
            self.a.paste(p, x * 16, y * 16)
