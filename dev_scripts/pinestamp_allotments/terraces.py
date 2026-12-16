"""Pinestamp Terraces mockup: rice paddies on their own hillside map. NEW ART, not installed: nothing here writes a tileset.

A terrace is three rows of shallow water (rice, a row to wade along, rice) held in by a green bank one row high. Every terrace bends
by the same amount at the same column, so the contours nest. A stone stair climbs the middle.
Each half of a terrace is one strip, planted and cut in one go: 4 terraces x 2 = 8 strips.
"""
import os
from PIL import Image, ImageChops
from world import *                                                         # noqa: F401,F403
import world as Wd
import core
from core import P as PAL, S1, S2, S3, S4, S5

W, H = 34, 32
STAIR = (16, 17)
TOP = (5, 9, 13, 17)                                                        # first row of each terrace, highest first
WIDE = ((8, 25), (6, 27), (5, 29), (4, 30))                                 # its first and last column
WL, WM, WD, GL = (148, 213, 246), (115, 189, 246), (74, 139, 205), (230, 246, 255)
R1, R2, R3 = PAL[10]["a"], PAL[10]["b"], PAL[10]["c"]
Y1, Y2, Y3, Y4 = (PAL[12][c] for c in "LMDK")
B1_, B2_, B3_, B4_ = (180, 255, 131), (131, 197, 98), (57, 139, 49), (57, 82, 0)       # General's palette 2 greens
WATER_PAL = {WL, WM, WD, GL, R1, R2, R3, Y1, Y2, Y3, Y4, S2, S3, B2_, B3_}             # 15: one new palette holds water, mud lip and rice
BANK_PAL = {B1_, B2_, B3_, B4_, S2, S3, WL, WM, WD} | {(164, 213, 197), (115, 197, 164), (65, 180, 131), (24, 164, 106)}


def bend(x):
    d = STAIR[0] - x if x < STAIR[0] else x - STAIR[1]
    return 0 if d <= 4 else -1 if d <= (8 if x < STAIR[0] else 9) else -2


def cells(k, side):
    a, b = WIDE[k]
    xs = range(a, STAIR[0]) if side == 0 else range(STAIR[1] + 1, b + 1)
    return {(x, TOP[k] + bend(x) + j): j for x in xs for j in range(3)}     # j 0 and 2 grow rice, 1 is waded


def shift(m, dx, dy):
    return ImageChops.offset(m, dx, dy)


def grow(m, r):
    out = m
    for dy in range(-r, r + 1):
        for dx in range(-r, r + 1):
            if dx * dx + dy * dy <= r * r + 1 and (dx or dy):
                out = ImageChops.lighter(out, shift(m, dx, dy))
    return out


def rounded(m, r=6):
    no = ImageChops.invert
    m = grow(no(grow(no(m), r)), r)                                         # opening: convex corners
    return no(grow(no(grow(m, r)), r))                                      # closing: concave ones


def pixels(m):
    """{(x, y)} of a mask"""
    w = m.width
    return {(i % w, i // w) for i, v in enumerate(m.tobytes()) if v}


def rice(stage, wet=True):
    """one 16 x 16 plot of rice, drawn over the water. None = transparent"""
    a = [[None] * 16 for _ in range(16)]

    def px(x, y, c):
        if 0 <= y < 16:
            a[y][x % 16] = c
    if stage == "Seedling":                                                 # six tufts in lines, each with its dark reflection
        for x, y in ((3, 5), (8, 5), (13, 5), (3, 12), (8, 12), (13, 12)):
            px(x, y, R2), px(x, y - 1, R1), px(x - 1, y - 2, R1), px(x + 1, y - 3, R2), px(x, y - 2, R2), px(x + 1, y - 1, R3)
            px(x - 1, y + 1, WD), px(x, y + 1, WD), px(x + 1, y + 1, WD)
    elif stage == "Young":
        for row, y0 in enumerate((7, 15)):
            for x in range(16):
                h = (6, 4, 7, 5, 3, 6, 7, 4)[(x + 3 * row) % 8]
                for i in range(h):
                    px(x, y0 - i, R3 if i < 2 else R2 if i < h - 2 or x % 4 == 1 else R1)
    elif stage == "Ripe":                                                   # heads bow to the right
        for row, y0 in enumerate((7, 15)):
            for x in range(16):
                h = (7, 5, 6, 7, 5, 7, 6, 5)[(x + 3 * row) % 8]
                for i in range(h):
                    px(x, y0 - i, R3 if i == 0 and x % 3 else Y4 if i < 2 else Y3 if i < 3 or (x + row) % 4 == 3 else Y2)
                if (x + 3 * row) % 4 in (0, 1):
                    px(x, y0 - h + 1, Y1), px(x + 1, y0 - h + 2, Y1)
    return a


def hillside(state, stages):
    """state: terraces built, from the bottom. stages[(terrace, side)]: None, 'Seedling', 'Young', 'Ripe' -> RGBA art over General's grass"""
    art = Image.new("RGBA", (W * 16, H * 16), (0, 0, 0, 0)); ap = art.load()

    def put(x, y, c):
        if 0 <= x < W * 16 and 0 <= y < H * 16:
            ap[x, y] = tuple(c) + (255,)
    for k in range(4):
        if 3 - k >= state:
            continue
        for side in (0, 1):
            C = cells(k, side); M = Image.new("L", (W * 16, H * 16), 0)
            for x, y in C:
                M.paste(255, (x * 16, y * 16, x * 16 + 16, y * 16 + 16))
            m = pixels(rounded(M))
            face = {(x, y + i) for x, y in m for i in range(1, 16)} - m
            for x, y in face:                                               # the bank: grass, lit at the top, dark at the foot
                d = 1
                while (x, y - d) not in m:
                    d += 1
                t = (x * 5 + (x // 3) * 7) % 8
                c = B1_ if d <= 1 + (t in (1, 4)) else B2_ if d <= 5 + (t in (0, 3, 6)) * 2 else B3_ if d <= 11 + (t in (2, 5)) * 2 else B4_
                if 5 < d < 12 and (x + 2 * d) % 11 == 3:
                    c = B2_
                put(x, y, c)
            inner = {(x, y) for x, y in m if (x, y + 3) in m and (x - 3, y) in m and (x + 3, y) in m}
            for x, y in m:
                if (x, y) not in inner:                                     # the mud lip that holds the water
                    out = not ((x, y + 1) in m and (x - 1, y) in m and (x + 1, y) in m)
                    put(x, y, B2_ if out else S2 if not ((x, y + 2) in m and (x - 2, y) in m and (x + 2, y) in m) else S3)
                else:
                    u = 0
                    while u < 5 and (x, y - u - 1) in m:
                        u += 1
                    put(x, y, WD if u < 3 else WL if y % 8 == 5 and (x + 5 * (y // 8 % 2)) % 16 < 5 else WM)
            st = stages.get((k, side))
            if st:
                R = rice(st)
                for (x, y), j in C.items():
                    for b in range(16) if j != 1 else ():
                        for a in range(16):
                            if R[b][a] and (x * 16 + a, y * 16 + b) in inner:
                                put(x * 16 + a, y * 16 + b, R[b][a])
    # the stair: four treads to a bank, packed earth between
    for y in range(TOP[4 - state] if state else H, TOP[3] + 4) if state else ():
        k = next((k for k in range(4) if y == TOP[k] + 3), None)
        for b in range(16):
            for a in range(32):
                X_, Y_ = STAIR[0] * 16 + a, y * 16 + b
                rim = a in (0, 1, 30, 31)
                if k is None:
                    c = S3 if rim and a in (0, 31) else S2 if rim or (a * 7 + b * 5) % 41 == 0 else S1
                else:
                    s = b % 4
                    c = S4 if a in (0, 31) else (238, 213, 205) if s == 0 else (222, 180, 164) if s == 1 else S2 if s == 2 else S4
                put(X_, Y_, c)
    return art


def terraces(state=4, stages=None, people=()):
    """state 0 to 4: terraces rebuilt, lowest first"""
    w = World(W, H)
    w.road([(16, 21, 17, 31)])
    ts = set()
    for x in range(0, W, 2):
        for y in range(0, H, 2):
            col = (x, y)
            wide = (WIDE[3][0] - 2, WIDE[3][1] + 2)
            if y < 2 or (x < 2 or x > W - 4) or (y > 27 and not 12 < x < 20):
                ts.add(col)
            elif y < 18:
                k = max([i for i in range(4) if TOP[i] - 2 <= y + 1] or [0])
                if x + 1 < WIDE[k][0] - 1 or x > WIDE[k][1] + 1:
                    ts.add(col)
    w.trees(ts)
    for k in range(4):                                                      # terraces still to rebuild: overgrown steps
        if 3 - k >= state:
            for side in (0, 1):
                for (x, y), j in cells(k, side).items():
                    n = (x * 7 + y * 13 + x * y) % 9
                    w.set(x, y, 0x00d if n < 4 else 0x00e if n < 6 else 0x0e0 if n == 6 else 0x015 if n == 7 else GRASS)
    for x, y in ((7, 24), (8, 24), (25, 23), (26, 23), (22, 26), (10, 26)):
        w.set(x, y, 4)
    w.piece("Scarecrow", 13, 22); w.piece("Hay bale", 20, 23); w.piece("Sacks of seed", 21, 23); w.piece("Wheelbarrow", 12, 25); w.piece("Plot marker", 18, 22)
    w.over = hillside(state, stages or {})
    for p in people:
        getattr(w, p[0])(*p[1:])
    return w


def report():
    """tiles and palettes the new art would need"""
    tiles, clash = set(), 0
    stone = {S1, S2, S3, S4, S5, (238, 213, 205), (222, 180, 164)}
    for st in (None, "Seedling", "Young", "Ripe"):
        im = hillside(4, {(k, s): st for k in range(4) for s in (0, 1)}); px = im.load()
        for y in range(0, H * 16, 8):
            for x in range(0, W * 16, 8):
                t = [[px[x + i, y + j] for i in range(8)] for j in range(8)]
                cols = {c[:3] for r in t for c in r if c[3]}
                if cols:
                    clash += not (cols <= WATER_PAL or cols <= BANK_PAL or cols <= stone)
                    tiles.add(min(str(f) for f in (t, t[::-1], [r[::-1] for r in t], [r[::-1] for r in t[::-1]])))
    print("terraces: %d new 8x8 tiles, %d placed tiles need a second layer or a palette fix" % (len(tiles), clash))


if __name__ == "__main__":
    report()
