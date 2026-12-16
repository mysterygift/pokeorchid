"""Round 2: the town as it was, and above it a wooded hill of three terraces. A trail leaves the end of the town's path, winds up through the
trees and three flights of stairs, and ends at the palace. The map is W x H; the old town (ref/PokemonLeague_36x34.bin) starts at row UP,
and its right hand trees move WIDE columns out. Cliffs come from kantu_falls/cliffs.py, in General's own rock."""
import os
import random
import struct
import sys
from collections import deque

from PIL import Image

from building import EG, HERE, ROOT, STONE, Pair
import fronts as P

sys.path.insert(0, os.path.join(ROOT, "dev_scripts", "kantu_falls"))
import cliffs as C  # noqa: E402
import town as T  # noqa: E402
import zen  # noqa: E402

TOSA = Pair("primary/general", "secondary/tosa_port")
REF = os.path.join(HERE, "ref", "PokemonLeague_36x34.bin")
OW, OH, UP, WIDE = 36, 34, 76, 8
W, H = OW + WIDE, OH + UP
GRASS, EGB = 1, 0x1000
PAL = (11, 1)                                            # the palace's top left cell
CX = PAL[0] + P.DOOR[0]
DOOR = (CX, PAL[1] + P.DOOR[1])
LIONS = PAL[1] + P.CH - 1                                  # the row the statues' tails are on
GATE = (CX - 3, 23)                              # the beige gate from round 1, over the avenue
C.W = W
# each hill's foot, as (column, row) steps; its face is three rows tall
HILLS = [((0, 69), (6, 71), (15, 72), (28, 71), (37, 69)),
         ((0, 52), (7, 53), (19, 51), (31, 50), (38, 48)),
         ((0, 28), (6, 30), (11, 31), (32, 30), (37, 28))]
STAIRS = [(32, 33), (10, 11), (CX - 1, CX + 1)]
# the trail's middle line, two cells wide, from the town upwards
TRAIL = [[(34, UP + 12), (34, UP + 8), (36, UP + 6), (36, UP + 2), (32, UP - 2), (32, 72)],
         [(32, 68), (32, 66), (29, 63), (24, 64), (20, 61), (23, 57), (19, 55), (15, 57), (14, 61), (10, 59), (10, 54)],
         [(10, 50), (10, 47), (13, 44), (19, 46), (24, 47), (29, 45), (32, 41), (28, 37), (22, 40), (16, 41), (12, 38), (16, 35), (CX, 35), (CX, 32)]]


def raw():
    v = struct.unpack("<%dH" % (OW * OH), open(REF, "rb").read())
    return [list(v[y * OW:y * OW + OW]) for y in range(OH)]


class Map:
    PAL, START = PAL, (19, UP + 9)                           # the palace, and a cell in front of the station

    def __init__(self, look="galleries", seed=7):
        self.old, self.src = raw(), {}
        m = C.M(UP + 2, [[b - k for b in C.prof(*h)] for h in HILLS for k in range(3)], [[GRASS] * W for _ in range(UP + 2)])
        for y in range(m.H):
            for x in range(W):
                if m.kind(x, y) == "r":
                    m.surf[x, y] = "g"
        for (x0, x1), h in zip(STAIRS, HILLS):
            row = C.prof(*h)[x0]
            C.stairs(m, x0, x1, row - 2, row)
        g = m.build()
        self.warn = {w for w in m.warn if w[0] != "clamp"}
        self.m = [r[:] for r in g[:UP]] + [[GRASS] * W for _ in range(OH)]
        self.cliff = {(x, y) for y in range(UP) for x in range(W) if self.m[y][x] != GRASS}
        self.town()
        self.keep = set()                                    # nothing grows here
        self.paths()
        self.front()
        self.woods(random.Random(seed))
        a, r, _ = P.split(P.draw(look))
        lion = P.statue()
        self.things = [("walls", a, *PAL), ("roofs", r, *PAL), ("gate", T.gate(STONE), *GATE),
                       ("statue", lion, CX - 4, LIONS), ("statue", P.mirror(lion), CX + 3, LIONS)]
        self.things = [("ground", self.gravel, 0, 0), ("rocks", self.rocks, 0, 0), ("ground", self.avenue, 0, 0)] + self.things

    def town(self):
        for y in range(OH):
            for x in range(OW):
                if y < 2 and 2 <= x < 32:
                    continue                                 # the old top row of trees
                X = x + WIDE if x >= 32 else x
                self.m[y + UP][X], self.src[X, y + UP] = self.old[y][x] & 0x3FF, (x, y)
        for x in range(32, 40):
            for y in (OH - 2, OH - 1):
                self.m[y + UP][x], self.src[x, y + UP] = self.old[y][x - 4] & 0x3FF, (x - 4, y)
            self.m[OH - 3 + UP][x] = 0x1CE + x % 2

    def paths(self):
        dots = set()
        for line in TRAIL:
            for (x0, y0), (x1, y1) in zip(line, line[1:]):
                n = max(abs(x1 - x0), abs(y1 - y0))
                for i in range(n + 1):
                    x, y = x0 + round((x1 - x0) * i / n), y0 + round((y1 - y0) * i / n)
                    dots |= {(x + a, y + b) for a in (0, 1) for b in (0, 1)}
        dots |= {(x, y) for x in (CX - 1, CX + 1) for y in (32, 33, 34, 35, 36)}
        stair = {(x, y) for x, y in self.cliff if self.m[y][x] in (0xAF, 0xCF)}
        dots = {d for d in dots if d not in self.cliff and d[1] < UP + 12}
        inn = dots | stair
        for x, y in dots:
            n, s, w, e = (x, y - 1) in inn, (x, y + 1) in inn or y == UP + 11, (x - 1, y) in inn, (x + 1, y) in inn
            self.m[y][x] = 0x118 + (0 if not n else 16 if not s else 8) + (0 if not w else 2 if not e else 1)
        y = UP + 12                                          # the town's own path, on as far as the trail
        for x in range(29, 36):
            self.m[y][x], self.m[y + 1][x] = 0x209, 0x219
        self.m[y][35], self.m[y + 1][35] = 0x20A, 0x21A
        self.trail = dots
        for x, y in dots | stair:
            self.keep.add((x, y))
        for (x0, x1), h in zip(STAIRS, HILLS):                # room to see each flight
            row = C.prof(*h)[x0]
            self.keep |= {(x, y) for x in range(x0 - 1, x1 + 2) for y in range(row - 4, row + 3)}

    def front(self):
        """the summit: raked gravel up to a ring of grass, rocks either side of the palace and the avenue, and a slab walk to the steps"""
        m, y0 = self.m, PAL[1] + P.CH
        foot = C.prof(*HILLS[2])[CX] - 2
        cells = {(x, y) for x in range(8, 35) for y in range(3, 26)} | {(x, y) for x in range(12, 31) for y in (26, 27)}
        cells -= {(x, y) for x in (8, 9, 33, 34) for y in (3, 4)} | {(x, y) for x in (8, 34) for y in (5,)} | {(8, 25), (34, 25)}
        left = [(19, 15, "big"), (18, 24, "small"), (19, 35, "big"), (21, 46, "small"), (27, 45, "big"), (33, 50, "small")]
        rocks = left + [((2 * CX + 1) * 2 - x, y, k) for x, y, k in left]
        self.gravel, self.rocks, self.solid = zen.field(TOSA, cells, rocks, W * 16, 30 * 16)
        self.avenue = zen.walk(CX - 1, CX + 2, y0 - 1, foot, W * 16, 30 * 16)
        self.keep |= {(x, y) for y in range(3, foot + 1) for x in range(7, 36)}

    def woods(self, rnd):
        """trees, 2 x 3, each in its own pair of columns. Two in a row share one: the near tree's top covers the far one's trunk"""
        m = self.m

        def free(x, y):
            return y < 0 or m[y][x] == GRASS and (x, y) not in self.keep and (y < UP or x > 35)
        for x in range(0, W, 2):
            at, y = [], -1                                    # the top trees start a row above the map, as the border's do
            while x < 8 or x > 35:                            # the sides: every free run filled from end to end, so nobody gets through
                while y < UP + 11 and not (free(x, y) and free(x + 1, y)):
                    y += 1
                n = 0
                while y + n < UP + 11 and free(x, y + n) and free(x + 1, y + n):
                    n += 1
                if not n:
                    break
                if n >= 3:
                    odd = (n - 3) % 2
                    odd += 2 if x % 4 and n - 3 >= 3 * (odd + 2) else 0
                    steps = [3] * odd + [2] * ((n - 3 - 3 * odd) // 2)
                    at.append(y)
                    for k in steps:
                        at.append(at[-1] + k)
                y += n
            while 8 <= x <= 35 and y < UP + 11:
                if all(free(x + i, y + j) for i in (0, 1) for j in range(3)) and (y == -1 or rnd.random() < .7):
                    at.append(y)
                    y += 2 if all(free(x + i, y + j) for i in (0, 1) for j in (3, 4)) and rnd.random() < .85 else 3
                else:
                    y += 1
            for y in at:
                for i in (0, 1):
                    if y >= 0:
                        m[y][x + i] = (0x1E4 if y - 2 in at else 0x1CE) + i
                    m[y + 1][x + i], m[y + 2][x + i] = 0x1D4 + i, 0x1DC + i
        for x in (0, 1, 40, 41, 42, 43):                      # where the town's own trees carry on
            k = m[UP - 1][x]
            assert k in (GRASS, 0x1DC + x % 2), (x, hex(k))
            m[UP - 1][x] = (0x1CE if k == GRASS else 0x1E4) + x % 2
        spare = [(x, y) for y in range(UP) for x in range(8, 36) if free(x, y)]
        for x, y in rnd.sample(spare, 26):
            m[y][x] = 4

    def render(self, things=True):
        im = Image.new("RGB", (W * 16, H * 16))
        for y in range(H):
            for x in range(W):
                k = self.m[y][x]
                (EG if k >= EGB else TOSA).render_meta(im, k & 0xFFF, x * 16, y * 16)
        px = im.load()
        for _, a, x, y in self.things if things else ():
            for j in range(a.h):
                for i in range(a.w):
                    if a.px[j][i]:
                        px[x * 16 + i, y * 16 + j] = a.px[j][i]
        return im


if __name__ == "__main__":
    t = Map()
    print("warnings", t.warn)
    t.render().save(sys.argv[1])
