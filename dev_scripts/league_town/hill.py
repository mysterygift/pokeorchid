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
import village as V  # noqa: E402
import zen  # noqa: E402

TOSA = Pair("primary/general", "secondary/tosa_port")
REF = os.path.join(HERE, "ref", "PokemonLeague_36x34.bin")
OW, OH, UP, WIDE = 36, 34, 76, 8
W, H = OW + WIDE, OH + UP
GRASS, EGB, HEDGE = 1, 0x1000, 0x243
PAL = (11, 1)                                            # the palace's top left cell
CX = PAL[0] + P.DOOR[0]
DOOR = (CX, PAL[1] + P.DOOR[1])
LIONS = PAL[1] + P.CH - 1                                  # the row the statues' tails are on
GATE = (CX - 3, 23)                              # the beige gate from round 1, over the avenue
C.W = W
SPLIT = 44                                               # the summit's map is the rows above this one, the village's the rest
VGATE = (33, UP + 5)                                     # the village's own gate, at the foot of the trail
# each hill's foot, as (column, row) steps; its face is three rows tall
HILLS = [((0, 69), (6, 71), (15, 72), (28, 71), (37, 69)),
         ((0, 52), (7, 53), (19, 51), (31, 50), (38, 48)),
         ((0, 28), (6, 30), (11, 31), (32, 30), (37, 28))]
STAIRS = [(32, 33), (10, 11), (CX - 1, CX + 1)]
# the trail's middle line, two cells wide, from the town upwards
TRAIL = [[(36, UP + 4), (36, UP + 1), (32, UP - 3), (32, 72)],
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
        self.village()
        self.woods(random.Random(seed))
        self.palace = P.draw(look)
        a, r, _ = P.split(self.palace)
        self.doors = {DOOR} | {(x + n // 2, y + 4) for x, y, n in self.halls}
        self.rock_cells = self.solid | {(x + self.garden[0], y + self.garden[1]) for x, y in self.vsolid}
        lion = P.statue()
        self.things = [("walls", a, *PAL), ("roofs", r, *PAL), ("gate", T.gate(STONE), *GATE),
                       ("statue", lion, CX - 4, LIONS), ("statue", P.mirror(lion), CX + 3, LIONS)] + self.extra
        self.things = [("ground", self.gravel, 0, 0), ("moss", self.rocks, 0, 0), ("ground", self.avenue, 0, 0)] + self.things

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
        dots = {d for d in dots if d not in self.cliff and d[1] < UP + 5}
        inn = dots | stair
        for x, y in dots:
            n, s, w, e = (x, y - 1) in inn, (x, y + 1) in inn or y == UP + 4, (x - 1, y) in inn, (x + 1, y) in inn
            self.m[y][x] = 0x118 + (0 if not n else 16 if not s else 8) + (0 if not w else 2 if not e else 1)
        y = UP + 12                                          # the town's own street, on as far as the gate, and up through it
        for x in range(29, 39):
            self.m[y][x], self.m[y + 1][x] = 0x209, 0x219
        self.m[y][38], self.m[y + 1][38] = 0x20A, 0x21A
        for yy in range(UP + 5, UP + 13):
            for k, x in enumerate((35, 36, 37)):
                self.m[yy][x] = (0x208 if yy == UP + 5 else 0x211 if yy == UP + 12 else 0x210) + (k if yy < UP + 12 else 0)
        self.keep |= {(x, yy) for x in range(32, 40) for yy in range(UP + 3, UP + 15)}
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
        left = [(20, 15, "big"), (19, 22, "small"), (20, 28, "big"), (20, 46, "small"), (27, 45, "big"), (34, 50, "small")]
        rocks = left + [((2 * CX + 1) * 2 - x, y, k) for x, y, k in left]
        self.gravel, self.rocks, self.solid = zen.field(TOSA, cells, rocks, W * 16, 30 * 16)
        self.rocks = zen.moss(self.gravel, self.rocks)
        self.avenue = zen.walk(CX - 1, CX + 2, y0 - 1, foot, W * 16, 30 * 16)
        self.keep |= {(x, y) for y in range(3, foot + 1) for x in range(7, 36)}
        px, py = PAL[0] * 16, PAL[1] * 16
        foot = {(x + px + P.CX, y + py + P.G) for x, y in P.chamfer(-136, 135, -72, 0, 16)}
        zen.cast((self.gravel, self.avenue), foot, 32)

    def village(self):
        """Victory Village: what the town gains. Trees and houses in the way go; everything stands on the old streets"""
        m, e = self.m, []

        def clear(x0, y0, x1, y1):
            for y in range(y0, y1 + 1):
                for x in range(x0, x1 + 1):
                    m[y + UP][x] = GRASS

        def street(x0, x1, y):                                 # two rows of cobble
            for x in range(x0, x1 + 1):
                k = 0 if x == x0 else 2 if x == x1 else 1
                m[y + UP][x], m[y + 1 + UP][x] = 0x208 + k, 0x218 + k

        def lane(x, y0, y1):                                   # two columns, joined to the street above
            for y in range(y0, y1 + 1):
                m[y + UP][x], m[y + UP][x + 1] = 0x210, 0x212
        clear(10, 5, 14, 8), clear(23, 8, 31, 11)              # the two old houses, their hedges and flowers
        clear(2, 11, 8, 21), clear(9, 11, 14, 13)              # trees by the plaza
        clear(2, 22, 34, 30), clear(29, 15, 35, 21)
        for x in range(2, 35):                                 # the bottom row's crowns, now nothing stands in front
            m[31 + UP][x] = 0x1CE + x % 2
        for x, y in ((15, 15), (22, 15)):                      # the plaza's flower pots give way to statues
            m[y + UP][x] = 0x218 if x == 15 else 0x21A
        m[10 + UP][21], m[10 + UP][22] = 0x209, 0x20A
        self.extra, self.halls, self.posts, self.shrines, self.lions = e, [], [], [], []
        self.garden = (3, 11 + UP)                             # the shrine garden, off the upper street

        def add(a, x, y):
            s, t, _ = P.split(a)
            e.extend([("plaster", s, x, y + UP), ("tiles", t, x, y + UP)])
            self.halls.append((x, y + UP, a.w // 16))
        add(V.LODGE, 10, 4), add(V.INN, 24, 7)
        for x, y in ((2, 15), (30, 15), (29, 23)):
            add(V.HOUSE, x, y)
        lion = P.statue()
        for x, a in ((14, lion), (22, P.mirror(lion))):        # the summit's two guardians, at the head of the plaza's south end
            e.append(("statue", a, x, 13 + UP)), self.lions.append((x, 13 + UP))
        for x, y in ((15, 18), (21, 18), (33, 11), (39, 11), (9, 7), (12, 22), (25, 22), (12, 28), (25, 28)):
            e.append(("shrine", V.LANTERN, x, y - 1 + UP)), self.posts.append((x, y + UP))
        sand, rocks, self.vsolid = zen.field(TOSA, {(x, y) for x in range(10) for y in range(4)}, [(4, 4, "big"), (16, 4, "small")], 160, 64)
        e += [("ground", sand, *self.garden), ("moss", zen.moss(sand, rocks), *self.garden)]
        for x, y in ((7, 12), (37, 16)):                       # a spirit house in the raked garden, one on the east lawn
            e.append(("shrine", V.SHRINE, x, y + UP)), self.shrines.append((x, y + UP))
        e.append(("court", V.court(TOSA), 13, 23 + UP))
        street(3, 35, 20)                                      # the south street, from house to house
        for x in (18, 19):                                     # and down to the court
            m[20 + UP][x], m[21 + UP][x], m[22 + UP][x] = 0x211, 0x211, 0x210 + 2 * (x - 18)
        street(28, 35, 28)                                     # the lane to the last house
        lane(34, 22, 27)
        for x, k in ((34, 0x211), (35, 0x212)):
            m[21 + UP][x] = m[28 + UP][x] = k
        e.append(("gate", T.gate(STONE), *VGATE))

        def tree(x, y):
            for j, k in enumerate((0x1CE, 0x1D4, 0x1DC)):
                for i in (0, 1):
                    m[y + UP + j][x + i] = k + i
        for x, y in ((10, 23), (10, 27), (3, 22), (6, 23), (2, 25), (5, 26), (8, 25), (26, 24), (36, 22), (38, 24), (36, 26)):
            tree(x, y)
        for x in range(13, 25):                                # a low hedge along the court's far side
            m[30 + UP][x] = HEDGE
        for x, y in ((7, 18), (7, 19), (9, 18), (9, 19), (14, 19), (29, 18), (35, 18), (35, 19), (34, 27), (31, 11), (9, 8), (2, 12), (2, 13), (5, 25), (9, 22), (4, 29)):
            if m[y + UP][x] == GRASS:
                m[y + UP][x] = 4

    def pot(self, x, y):
        """does one of the four rain jars stand here?"""
        px, py = PAL[0] * 16, PAL[1] * 16 + P.G
        return any(abs(x * 16 + 8 - px - a) <= 14 and 0 <= py + b - y * 16 + 1 < 20 for a in (8, P.W - 8) for b in (-80,)) or \
            any(abs(x * 16 + 8 - px - a) <= 14 and 0 <= py - y * 16 + 1 < 20 for a in (16, P.W - 16))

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
                    odd = odd if 3 * odd <= n - 3 else 0             # four rows: one tree and a gap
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
