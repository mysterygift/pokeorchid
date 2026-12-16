"""The League town with the League in it. The town as it was (ref/PokemonLeague_36x34.bin) moves down UP rows, gains WIDE columns on the right for
House 1, and the League stands above it at the head of an avenue, behind Ever Grande's own gate.
m holds metatile ids of General and Tosa Port; ids from 0x1000 are Ever Grande's. Things are drawn over the ground in order."""
import os
import struct

from PIL import Image

import building as B
from building import EG, HERE, OLD, Pair

TOSA = Pair("primary/general", "secondary/tosa_port")
REF = os.path.join(HERE, "ref", "PokemonLeague_36x34.bin")
OW, OH = 36, 34
UP, WIDE = 10, 8
W, H = OW + WIDE, OH + UP
CX = 28                                        # the avenue's middle column: the door, the gate and the path
GRASS, EGB = 0x001, 0x1000
LEAGUE, GATE = (CX - 5, 1), (CX - 3, 16)       # top left cells
DOOR = (CX, LEAGUE[1] + 9)
MOVED = {(x, y) for x in range(24, 32) for y in range(8, 12)}   # House 1, its bushes and flower, in the old town

SHRUBS = {(x, y) for x in (29, 30) for y in (4, 5)}              # under the new forecourt


def raw():
    v = struct.unpack("<%dH" % (OW * OH), open(REF, "rb").read())
    return [list(v[y * OW:y * OW + OW]) for y in range(OH)]


class Sprite:
    """a piece of Ever Grande's palette 8 layer, w x h cells"""

    def __init__(self, cells, pal):
        self.h, self.w, self.pal = len(cells) * 16, len(cells[0]) * 16, pal
        self.px = [[None] * self.w for _ in range(self.h)]
        for cy, r in enumerate(cells):
            for cx, m in enumerate(r):
                for i, e in enumerate(EG.meta(m)):
                    if i < 4 or e >> 12 != 8:
                        continue
                    t = EG.tile(e & 0x3FF)
                    for y in range(8):
                        for x in range(8):
                            v = t[7 - y if e & 0x800 else y][7 - x if e & 0x400 else x]
                            if v:
                                self.px[cy * 16 + i % 4 // 2 * 8 + y][cx * 16 + i % 2 * 8 + x] = pal[B.KEYS[v - 1]]


def gate(pal):
    return Sprite([[OLD[y * 40 + x] & 0x3FF if not (y == 15 and 15 < x < 21) else 1 for x in range(15, 22)] for y in range(11, 16)], pal)


class Town:
    def __init__(self, kind):
        old = raw()
        self.kind, self.old, self.src = kind, old, {}
        m = [[GRASS] * W for _ in range(H)]

        def copy(x, y, sx, sy):
            m[y][x] = old[sy][sx] & 0x3FF
            self.src[x, y] = (sx, sy)
        for y in range(H):                     # the trees all round, carried on at the same step
            sy = y - UP if y >= UP + 2 else y if y < 2 else 2 + (y - UP) % 2 + (2 if y % 4 < 2 else 0)
            for x in (0, 1):
                copy(x, y, x, sy)
            for x in range(32, 36):
                copy(x + WIDE, y, x, sy if y >= UP + 2 or y < 2 else 2 + (y - UP) % 2)
        for x in range(2, W - 4):
            for y in (0, 1):
                copy(x, y, 2 + (x - 2) % 30, y)
            for y in (H - 2, H - 1):
                copy(x, y, 2 + (x - 2) % 30, y - UP)
        for y in range(2, OH - 2):
            for x in range(2, 32):
                if (x, y) not in MOVED and (x, y) not in SHRUBS:
                    copy(x, y + UP, x, y)
        for x, y in MOVED:
            if x < 31:
                copy(x + 9, y + UP, x, y)
        self.m = m
        self.trees([(4, 2), (6, 2), (10, 2), (2, 3), (8, 3), (12, 3), (16, 3), (2, 5), (4, 4), (6, 5), (10, 5), (14, 5), (2, 7), (4, 6), (8, 6), (12, 7), (2, 9),
                    (4, 8), (6, 8), (10, 9), (2, 11), (4, 10), (6, 11), (36, 2), (38, 4), (36, 5), (38, 8)])
        self.trees([(33, 33), (37, 31), (36, 36), (32, 37), (38, 26)])
        for x in range(32, W - 4):             # the new trees along the bottom need their tops
            if m[H - 3][x] == GRASS:
                m[H - 3][x] = 0x1CE + x % 2
        self.path()
        self.beds()
        self.things = [("league", B.league(kind), *LEAGUE), ("gate", gate(B.ORANGE if kind == "orange" else B.STONE), *GATE)]

    def trees(self, at):
        """(x, y) is the tree's top left cell, 2 x 3; where the next one stands right below, its top covers the trunk"""
        full = {0x1CE: (0x1CE, 0x1CF), 0x1D4: (0x1D4, 0x1D5), 0x1DC: (0x1DC, 0x1DD)}
        for x, y in at:
            for j, k in enumerate((0x1CE, 0x1D4, 0x1DC)):
                assert all(self.m[y + j][x + i] == GRASS or 0x1CE <= self.m[y + j][x + i] <= 0x1E5 for i in (0, 1)), (x, y, j)
                for i in (0, 1):
                    was = self.m[y + j][x + i]
                    self.m[y + j][x + i] = 0x1E4 + i if was in (0x1CE, 0x1CF) and j == 2 or was in (0x1DC, 0x1DD) and j == 0 else full[k][i]

    def path(self):
        m, y0 = self.m, UP + 12
        for y in range(DOOR[1] + 3, y0):
            m[y][CX - 1], m[y][CX], m[y][CX + 1] = 0x210, 0x211, 0x212
        for i, k in enumerate((0x208, 0x209, 0x20A)):
            m[DOOR[1] + 3][CX - 1 + i] = k
        for x in range(CX - 1, CX + 2):
            m[y0][x] = 0x211
        for x in range(29, 39):                # the old path, on to House 1's new door
            m[y0][x], m[y0 + 1][x] = 0x209, 0x219
        m[y0][38], m[y0 + 1][38] = 0x20A, 0x21A

    def beds(self):
        """Ever Grande's flowers either side of the forecourt, in its own diagonal order, and its clipped bushes"""
        for x0, x1, y0, y1 in ((35, 39, 11, 14), (17, 21, 7, 10)):
            for y in range(y0, y1 + 1):
                for x in range(x0, x1 + 1):
                    if self.m[y][x] == GRASS and not (GATE[0] <= x < GATE[0] + 7 and GATE[1] - 1 < y < GATE[1] + 5):
                        self.m[y][x] = EGB + 0x288 + (x + (y0 - y) * -1 * 7 + 8) % 8
        for y in (13, 14, 15):
            for x in (CX - 4, CX - 3, CX + 3, CX + 4):
                self.m[y][x] = EGB + 0x23B

    def render(self):
        im = Image.new("RGB", (W * 16, H * 16))
        for y in range(H):
            for x in range(W):
                k = self.m[y][x]
                (EG if k >= EGB else TOSA).render_meta(im, k & 0xFFF, x * 16, y * 16)
        px = im.load()
        for _, a, x, y in self.things:
            for j in range(a.h):
                for i in range(a.w):
                    if a.px[j][i]:
                        px[x * 16 + i, y * 16 + j] = a.px[j][i]
        return im
