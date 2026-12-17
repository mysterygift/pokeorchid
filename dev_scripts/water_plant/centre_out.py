"""The visitor centre at Kantu Falls from outside, another round (sheet 17). Mockups only: nothing here changes the game.

The owner: "let's give the outdoor visitor centre a nicer look it needs more finesse." Three versions on the half-built pump house's own footprint (seven squares
by eight, the door in the same place), each with a timber front across the whole building, a veranda, two ponds with curved banks, a boardwalk between them,
and the stream going out under a plank bridge. The thatch, banks, plants and colours are lifted from the Reserve's tileset.

usage, from the repo root: .venv/bin/python -B dev_scripts/water_plant/centre_out.py"""
import math
import sys
from collections import Counter

import falls as F
import falls_site as S
import wart_gen3 as W
from falls import SH, kit, who
from art import Art, rect
from PIL import Image

T0, T1, T2, T3, T4 = W.T0, W.T1, W.T2, W.T3, W.T4
BL1, BL2, BL3, BL4 = W.BL1, W.BL2, W.BL3, W.BL4
X0, TOP, FOOT = S.X0, S.BACK, S.FOOT                                # the building's left column, back row and front row
GRASS = [(115, 197, 164), (164, 213, 197), (65, 180, 131), (24, 164, 106)]


def grab(rows, sec=SH):
    im = Image.new("RGB", (16 * len(rows[0]), 16 * len(rows)))
    for j, r in enumerate(rows):
        for i, n in enumerate(r):
            im.paste(kit.meta(sec, n).convert("RGB"), (i * 16, j * 16))
    return im.load()


THATCH = grab([(0x350, 0x351, 0x352, 0x353, 0x354), (0x358, 0x359, 0x35A, 0x35B, 0x35C)])
H0, H1, H2, H3 = (238, 230, 164), (222, 205, 131), (213, 180, 106), (205, 156, 82)      # the thatch's four, lit to dark
SLATE, SLATE2 = (98, 98, 123), (65, 74, 106)
POND = grab([(0x0B8, 0x0A1, 0x0BA), (0x0B0, 0x0B1, 0x0B2)])
WATER, DEEP = POND[24, 24], POND[24, 22]


# ---- the thatch: the Reserve's own roof (80 x 32), its pattern carried over a roof of any size
def front(x, y):
    return THATCH[24 + x % 8, 13 + y % 8]


def left(x, y):
    return THATCH[1 + x % 8, 3 + y % 16]


def right(x, y):
    return THATCH[71 + x % 8, 3 + y % 16]


def eave(a, x0, x1, y):
    """the cut edge of the thatch and its shade: four rows"""
    for x in range(x0, x1 + 1):
        for k in range(4):
            a.put(x, y + k, THATCH[24 + x % 8, 28 + k])


def hip(a, x0, x1, y0, y1, rx0, rx1, ry):
    """four slopes up to a ridge. The plan is x0..x1 by y0..y1, the ridge runs rx0..rx1 at row ry"""
    for y in range(y0, y1 - 3):
        for x in range(x0, x1 + 1):
            t = (y - y0) / max(1, ry - y0) if y < ry else max(0, 1 - (y - ry - 4) / max(1, y1 - 4 - ry - 4))
            l, r = x0 + (rx0 - x0) * min(1, t), x1 - (x1 - rx1) * min(1, t)
            low = y >= ry + 4
            if ry <= y < ry + 5 and rx0 - 1 <= x <= rx1 + 1:
                c = H3 if y in (ry, ry + 4) else H0 if y == ry + 1 else H3 if (x + y) % 8 == 0 else H0 if y == ry + 2 else H1
            elif x < l - .5:
                c = left(x, y)
            elif x > r + .5:
                c = right(x, y)
            elif low and abs(x - l) <= .5 or not low and x < l + .5:
                c = H3 if low else H1
            elif low and abs(x - r) <= .5:
                c = H0
            else:
                c = front(x, y) if low else THATCH[24 + x % 8, 1 + y % 2]
            a.put(x, y, c)
    eave(a, x0, x1, y1 - 3)
    for x in range(x0 + 1, x1):
        a.put(x, y0, H3)
    for y in range(y0 + 1, y1 - 1):
        a.put(x0, y, H3), a.put(x1, y, SLATE)
    for x, y in ((x0, y0), (x1, y0), (x0, y1), (x1, y1), (x0, y1 - 1), (x1, y1 - 1)):
        a.px[y][x] = None


def gable(a, cx, top, half, drop, depth, base, shade=True):
    """a thatched gable that faces you: the ridge comes towards the camera, both slopes show, and the boards under the peak. cx is the first pixel right of the middle"""
    for d in range(half):
        k = d * drop // half
        for side in (-1, 1):
            x = cx - 1 - d if side < 0 else cx + d
            if shade and side > 0:                                      # it throws a shadow on the roof behind
                for j in range(3):
                    if 0 <= x + 3 < a.w and a.px[min(a.h - 1, top + k + j)][x + 3] is not None:
                        a.put(x + 3, top + k + j + 1, H3)
            for j in range(depth):
                y = top + k + j
                c = (left if side < 0 else right)(x, y)
                if d < 2:
                    c = H0 if side < 0 else H1
                if j >= depth - 5:                                          # the thick cut edge, facing you
                    q = j - (depth - 5)
                    c = (H0, H1, H2, H3, SLATE2)[q] if side < 0 else (H0, H2, H2, H3, SLATE2)[q]
                if d == half - 1:
                    c = H3
                a.put(x, y, c)
            for y in range(top + k + depth, base):
                if d < half - 4:
                    a.put(x, y, T4 if y < top + k + depth + 2 else T2 if x % 6 == 5 else T1)
    a.put(cx - 1, top, H3), a.put(cx, top, H3)


def emblem(a, cx, cy):
    """a round sign with a lily leaf on it: the Reserve's mark"""
    for y in range(-6, 7):
        for x in range(-7, 7):
            q = (x + .5) ** 2 + (y * 1.1) ** 2
            if q < 46:
                a.put(cx + x, cy + y, T3 if q > 34 else BL4)
    for r, row in enumerate(("...LL...", ".LLLGL..", "LLLG.GGG", "LLG.GGGG", ".GGGGGD.", "..DDDD..")):
        for i, ch in enumerate(row):
            if ch != ".":
                a.put(cx - 4 + i, cy - 3 + r, {"L": W.LEAF, "G": W.LEAF2, "D": W.LEAF3}[ch])


# ---- the front: boards, windows, doors, posts
def boards(a, x0, x1, y0, y1):
    rect(a, x0, y0, x1, y1, T2)
    for x in range(x0, x1 + 1):
        if x % 8 == 0:
            rect(a, x, y0, x, y1 - 2, T1)
        elif x % 8 == 7:
            rect(a, x, y0, x, y1 - 2, T3)
    rect(a, x0, y0, x1, y0 + 3, T4), rect(a, x0, y0 + 4, x1, y0 + 4, T3)       # the eaves' shade
    rect(a, x0, y1 - 1, x1, y1, T3)


def glass(a, x0, x1, y0, y1, bars=()):
    """a window in a timber frame, its sill lit"""
    rect(a, x0, y0, x1, y1, T4), rect(a, x0 + 1, y0 + 1, x1 - 1, y1 - 2, BL2), rect(a, x0 + 1, y0 + 1, x1 - 1, y0 + 2, BL1)
    rect(a, x0, y1 - 1, x1, y1, T0)
    edges = [x0, *bars, x1]
    for l, r in zip(edges, edges[1:]):
        for i in range(min(r - l - 3, y1 - y0 - 6)):
            a.put(l + 2 + i, y1 - 3 - i, BL4), a.put(l + 3 + i, y1 - 3 - i, BL4) if l + 3 + i < r else None
    for x in bars:
        rect(a, x, y0 + 1, x, y1 - 2, T2)


def doors(a, cx, y0, y1):
    """the same green double doors as before. cx is the first pixel right of the middle"""
    rect(a, cx - 11, y0 - 2, cx + 10, y1, T4), rect(a, cx - 10, y0 - 2, cx + 9, y0 - 1, T0), rect(a, cx - 9, y0, cx + 8, y1, W.LEAF3)
    for x in (cx - 8, cx + 1):
        rect(a, x, y0 + 1, x + 6, y1 - 1, W.LEAF2), rect(a, x, y0 + 1, x, y1 - 1, W.LEAF)
        rect(a, x + 1, y0 + 4, x + 5, y0 + 13, BL1), rect(a, x + 2, y0 + 5, x + 4, y0 + 12, BL3), rect(a, x + 2, y0 + 5, x + 4, y0 + 6, BL4)
    rect(a, cx - 2, y0 + 16, cx + 1, y0 + 17, T0)


def post(a, x, y0, y1):
    rect(a, x, y0, x + 4, y1, T4), rect(a, x + 1, y0, x + 1, y1 - 1, T0), rect(a, x + 2, y0, x + 2, y1 - 1, T1), rect(a, x + 3, y0, x + 3, y1 - 1, T2)


def lift(n, sec=SH):
    """a plant off its grass"""
    return kit.lift(kit.meta(sec, n), [kit.meta(sec, 0x001)])


def stamp(a, im, x, y):
    p = im.convert("RGBA").load()
    for j in range(im.height):
        for i in range(im.width):
            if p[i, j][3] and 0 <= x + i < a.w and 0 <= y + j < a.h:
                a.put(x + i, y + j, p[i, j][:3])


def beam(a, x0, x1, y):
    rect(a, x0, y + 4, x1, y + 7, T4), rect(a, x0, y, x1, y + 3, T1), rect(a, x0, y, x1, y, T0), rect(a, x0, y + 3, x1, y + 3, T3)


# ---- the planted roof
MEADOW = [c for c, _ in Counter(kit.meta(SH, 0x025).convert("RGB").get_flattened_data()).most_common(9) if c not in GRASS]


def meadow(a, x0, x1, y0, y1, fascia=8, r=6):
    """a flat roof with a garden on it: timber kerb, gravel, then long grass. y1 is the last row of its top; the fascia hangs below"""
    tone = sorted(MEADOW, key=sum)
    dark, mid, lit = tone[1], tone[len(tone) // 2], tone[-1]
    for y in range(y0, y1 + 1):
        for x in range(x0, x1 + 1):
            d = min(x - x0, x1 - x, y - y0, y1 - y)
            if min(x - x0, x1 - x) + min(y - y0, 99) < r and y < y0 + r:
                continue
            c = T0 if d == 0 and (y == y0 or x == x0) else T2 if d == 0 else T1 if d == 1 else T3 if d == 2 and (y - y0 == 2 or x - x0 == 2) else H1 if d < 5 else None
            if c is None:
                u, w = x % 16, y % 16
                tuft = {(2, 3), (3, 2), (4, 3), (11, 6), (12, 5), (13, 6), (6, 11), (7, 10), (8, 11), (14, 14), (15, 13), (0, 14)}
                c = lit if (u, w) in tuft else dark if (u, w - 1) in tuft else mid
            a.put(x, y, c)
    for k in range(fascia):
        for x in range(x0, x1 + 1):
            a.put(x, y1 + 1 + k, T0 if k == 0 else T4 if k == fascia - 1 else T2 if x % 8 == 7 or k == fascia - 2 else T1)
    for y in range(y1 + 1, y1 + fascia + 1):
        a.put(x0, y, T3), a.put(x1, y, T4)


def skylight(a, x, y, w, h=12, up=4):
    rect(a, x - 1, y, x + w, y + h + up, T4), rect(a, x, y, x + w - 1, y + h - 1, T0), rect(a, x + 1, y + 1, x + w - 2, y + h - 2, BL2), rect(a, x + 1, y + 1, x + w - 2, y + 2, BL3)
    for q in range(x + w // 2 - 1, x + w // 2 + 1):
        rect(a, q, y + 1, q, y + h - 2, T1)
    for l in (x + 3, x + w // 2 + 3):
        for i in range(min(5, h - 5)):
            rect(a, l + i, y + h - 4 - i, l + i + 1, y + h - 4 - i, BL4)
    rect(a, x, y + h, x + w - 1, y + h + up - 1, T2), rect(a, x, y + h, x + w - 1, y + h, T1)


def lantern(a, x, y):
    """a raised box of glass that lights the hall, 48 x 24, its shade on the grass"""
    rect(a, x + 1, y + 25, x + 48, y + 26, sorted(MEADOW, key=sum)[1])
    rect(a, x, y, x + 47, y + 24, T4), rect(a, x + 1, y, x + 46, y + 15, T1)
    for i in range(x + 8, x + 47, 8):
        rect(a, i, y + 1, i, y + 14, T2)
    rect(a, x + 1, y, x + 46, y, T0), rect(a, x + 1, y, x + 1, y + 14, T0), rect(a, x + 1, y + 15, x + 46, y + 15, T2)
    rect(a, x + 1, y + 16, x + 46, y + 23, BL2), rect(a, x + 1, y + 16, x + 46, y + 17, BL1)
    for i in range(x + 8, x + 47, 8):
        rect(a, i, y + 16, i, y + 23, T0)
    for i in range(x + 2, x + 47, 8):
        for k in range(4):
            a.put(i + k, y + 22 - k, BL4)


BUSH, BLOOM = lift(0x025), lift(0x004)


def building(v):
    """112 x 128: rows 43 to 50 of the map, the door's square at x 48 to 63 of the bottom row"""
    a, wall = Art(112, 128), 127
    if v == "A":                                                       # one great thatched roof, and a gable over the doors
        boards(a, 4, 107, 86, wall)
        glass(a, 8, 30, 98, 117, (19,)), glass(a, 80, 102, 98, 117, (91,))
        hip(a, 0, 111, 0, 91, 36, 75, 12)
        gable(a, 56, 32, 28, 28, 24, 92)
        beam(a, 28, 83, 88)
        emblem(a, 56, 77)
        for x in (2, 34, 74, 106):
            post(a, x, 92, wall)
        doors(a, 56, 101, wall)
    elif v == "B":                                                     # a flat roof with a meadow on it, and glass under it
        boards(a, 4, 107, 92, wall)
        for x in (8, 20, 80, 92):
            glass(a, x, x + 11, 98, 121)
        meadow(a, 0, 111, 8, 87)
        for x, y, n in ((8, 16, BLOOM), (16, 24, BUSH), (88, 16, BUSH), (80, 16, BLOOM), (88, 64, BLOOM), (8, 64, BUSH), (24, 64, BLOOM), (72, 64, BUSH)):
            stamp(a, n, x, y)
        lantern(a, 32, 24)
        skylight(a, 9, 43, 22), skylight(a, 81, 43, 22)
        rect(a, 32, 80, 79, 95, T4), rect(a, 33, 80, 78, 89, T1)                                # the canopy over the doors
        for x in range(33, 79, 4):
            rect(a, x, 81, x, 88, T0), rect(a, x + 2, 81, x + 2, 88, T2)
        rect(a, 33, 80, 78, 80, T0), rect(a, 33, 89, 78, 94, T2), rect(a, 33, 89, 78, 89, T0), rect(a, 33, 96, 78, 98, T4)
        emblem(a, 56, 89)
        for x in (2, 34, 74, 106):
            post(a, x, 96, wall)
        doors(a, 56, 101, wall)
    else:                                                              # a thatched hall between two planted wings
        boards(a, 4, 107, 92, wall)
        meadow(a, 0, 47, 32, 87), meadow(a, 64, 111, 32, 87)
        for x, y, n in ((6, 40, BUSH), (6, 64, BLOOM), (90, 64, BUSH), (90, 40, BLOOM)):
            stamp(a, n, x, y)
        for x in (9, 88):
            glass(a, x, x + 14, 102, 119, (x + 7,))
        boards(a, 29, 82, 88, wall)
        hip(a, 24, 87, 0, 91, 48, 63, 12)
        gable(a, 56, 40, 24, 24, 24, 92)
        beam(a, 32, 79, 88)
        emblem(a, 56, 80)
        for x in (2, 26, 82, 106):
            post(a, x, 92 if 9 < x < 99 else 96, wall)
        doors(a, 56, 101, wall)
    return a.image()


# ---- timber underfoot
def planks(a, x0, x1, y0, y1, front=4, posts=()):
    """boards running away from you, with the front edge of the deck showing"""
    for x in range(x0, x1 + 1):
        rect(a, x, y0, x, y1, (T0, T1, T1, T2)[x % 4])
    for x in range(x0, x1 + 1):
        if x % 8 == 5:
            a.put(x, y0 + 4, T2), a.put(x, y1 - 3, T2)
    rect(a, x0, y0, x1, y0, T0)
    rect(a, x0, y1 + 1, x1, y1 + front, T3), rect(a, x0, y1 + 1, x1, y1 + 1, T2), rect(a, x0, y1 + front, x1, y1 + front, T4)
    for x in posts:
        rect(a, x, y1 - 3, x + 3, y1 + front + 1, T4), rect(a, x + 1, y1 - 3, x + 2, y1 + front, T2), rect(a, x + 1, y1 - 4, x + 2, y1 - 2, T0)


def pool(mask, w, h):
    """a pond of any shape with General's banks: earth then deep water along the far side and the sides, a thin lip on the near one"""
    a = Art(w, h)
    for x, y in mask:
        def far(i, j):
            n = 0
            while n < 9 and (x - i * n, y - j * n) in mask:
                n += 1
            return n - 1
        up, le, ri, dn = far(0, 1), far(1, 0), far(-1, 0), far(0, -1)
        d, k = min((up, "u"), (le, "l"), (ri, "r"))
        if d < 4:
            c = POND[16 + x % 16, 16 + d] if k == "u" else POND[d, y % 16] if k == "l" else POND[47 - d, y % 16]
            if c in GRASS or c in (WATER, DEEP):
                c = (98, 65, 82)
        elif d < 8:
            c = DEEP
        else:
            c = WATER
        if dn < 2 and d >= 4:
            c = (131, 90, 90) if dn == 0 else DEEP
        a.put(x, y, c)
    return a


def rounded(x0, x1, y0, y1, r=15):
    """a plan with round corners. Its straight sides sit on the 8-pixel grid, so General's own bank tiles do for them"""
    def out(x, y):
        dx, dy = max(x0 + r - x, x - x1 + r, 0), max(y0 + r - y, y - y1 + r, 0)
        return dx ** 2 + dy ** 2 > (r + .4) ** 2
    return {(x, y) for x in range(x0, x1 + 1) for y in range(y0, y1 + 1) if not out(x, y)}


def rocks(a, x, y, w):
    """water over a few stones, 12 rows"""
    import depth
    rect(a, x, y, x + w - 1, y + 9, (189, 205, 230))
    for i in range(w):
        for j in range(10):
            if (i + (j // 3)) % 5 == 0:
                a.put(x + i, y + j, (115, 189, 246))
            if (i * 3 + j) % 7 == 0:
                a.put(x + i, y + j, (255, 255, 255))
    for cx, cy, rw, rh in ((x - 3, y + 1, 12, 9), (x + w - 9, y + 2, 13, 9), (x + w // 2 - 5, y + 6, 10, 7)):
        o = depth.oval(rw, rh)
        for i, j in o:
            a.put(cx + i, cy + j, (222, 180, 164) if j < rh * .3 and i < rw * .6 else (189, 148, 139) if j < rh * .55 else (156, 115, 115) if j < rh - 2 else (98, 65, 82))


def solid(m, x, y, s=True):
    m.solid[y - F.Y0][x - F.X0] = s


def ground(m):
    """everything round the building"""
    cells = {(53, 39), (54, 39)} | {(x, y) for x in range(53, 65) for y in (40, 41)} | {(x, y) for x in (54, 55) for y in range(40, 48)} | {(x, y) for x in (55, 56) for y in range(47, 54)} | {(x, y) for x in range(43, 57) for y in S.YARD}
    S.lay(m, cells, S.SAND)
    for x in (53, 54):
        S.b(m, x, 39, 0x120 if x == 53 else 0x122, False)
    S.brook(m)
    ox, oy, w, h = 48, 43, 96, 144
    mask = rounded(16, 87, 0, 39) | rounded(8, 71, 16, 55) | rounded(24, 87, 88, 127) | rounded(16, 63, 104, 150) | {(x, y) for x in range(40, 64) for y in range(40, 96)}
    mask = {(x, y) for x, y in mask if y < h}
    a = pool(mask, w, h)
    rocks(a, 41, 84, 22)
    F.put(m, a.image(), ox, oy, ("ponds",))
    for j in range(h // 16):
        for i in range(w // 16):
            if sum((i * 16 + p, j * 16 + q) in mask for p in range(16) for q in range(16)) > 50:
                solid(m, ox + i, oy + j)
    for x, y, n in ((50, 44, 0x332), (52, 44, 0x331), (49, 45, 0x330), (51, 45, 0x330), (51, 50, 0x333), (52, 49, 0x331), (50, 49, 0x330), (49, 51, 0x332)):
        p = kit.lift(kit.meta(SH, n), [S.LIGHT])
        F.put(m, p, x, y, ("plant", n))
    d = Art(96, 22)                                                     # the boardwalk between the ponds
    planks(d, 0, 95, 0, 15, 4, (18, 34, 66, 82))
    F.put(m, d.image(), 48, 47, ("boardwalk",))
    d = Art(16, 64)                                                     # and down the side of the building
    planks(d, 0, 15, 0, 63, 0)
    F.put(m, d.image(), 48, 48, ("side walk",))
    for x, y in [(x, 47) for x in range(48, 54)] + [(48, y) for y in range(48, 52)]:
        solid(m, x, y, False)
    d = Art(112, 16)                                                    # the veranda, with steps down in front of the doors
    planks(d, 0, 111, 0, 11, 4)
    rect(d, 46, 11, 65, 15, T4)
    for k in range(2):
        rect(d, 47, 11 + k * 2, 64, 11 + k * 2, T0), rect(d, 47, 12 + k * 2, 64, 12 + k * 2, T2)
    F.put(m, d.image(), X0, FOOT + 1, ("veranda",))
    for x in range(X0, X0 + 7):
        solid(m, x, FOOT + 1, False)
    d = Art(48, 40)                                                     # the plank bridge over the stream
    planks(d, 4, 43, 2, 33, 4, (4, 40))
    for x in (4, 40):
        rect(d, x, 0, x + 3, 6, T4), rect(d, x + 1, 1, x + 2, 5, T2), rect(d, x + 1, 0, x + 2, 1, T0)
    F.put(m, d.image(), 49, 52, ("bridge",), dx=-8, dy=-2)
    for x, y in ((49, 52), (50, 52), (49, 53), (50, 53)):
        solid(m, x, y, False)


def planting(m):
    """in clumps: a few big ones, with bare grass between"""
    for x, y in ((53, 55), (55, 56), (52, 57), (54, 58), (41, 56)):
        S.tree(m, x, y)
    for x, y in ((41, 42), (42, 42), (48, 43), (53, 46), (57, 44), (57, 45), (45, 55), (51, 55), (57, 58), (43, 57)):
        S.b(m, x, y, 0x025, True)
    for x, y in ((43, 42), (48, 42), (49, 42), (48, 44), (53, 43), (57, 46), (58, 45) if False else (56, 44), (44, 55), (46, 55), (51, 54), (53, 54), (43, 58), (57, 55), (54, 51), (42, 54)):
        S.b(m, x, y, 0x004, False)
    for x, y in ((45, 56), (46, 57), (45, 58), (44, 57), (57, 59), (56, 59), (56, 58)):
        S.b(m, x, y, 0x00D, False)
    for i, n in enumerate((0x355, 0x356)):
        S.b(m, 47 + i, 54, n, True), S.b(m, 47 + i, 55, (0x35D, 0x35E)[i], True)
    for i, n in enumerate((0x308, 0x309, 0x30A)):                       # a bench that looks over the top pond
        S.b(m, 50 + i, 42, n, True)
    S.b(m, 42, 58, 0x227, True), S.b(m, 51, 56, 0x317, True)


def people(m):
    for n, x, y, f in (("pokemon_ranger_f", 46, 52, "right"), ("boy_1", 51, 47, "down"), ("girl_1", 52, 47, "down"), ("woman_2", 53, 53, "left"), ("little_boy", 47, 52, "left"), ("picnicker", 45, 54, "down"), ("camper", 57, 49, "left")):
        who(m, n, x, y, f)
    for n, x, y in (("lotad", 50, 45), ("marill", 50, 49)):
        m.who(kit.pokemon(n), x - F.X0, y - F.Y0)


def centre(v, folk=True):
    m = F.Falls()
    ground(m), planting(m)
    F.put(m, building(v), X0, TOP, ("centre", v), solid=["#######"] * 7 + ["###.###"])
    if folk:
        people(m)
    return m


NAMES = {"A": "A. One big thatched roof, with a gable over the doors", "B": "B. A garden on the roof, and glass below", "C": "C. A thatched hall between two garden wings"}


def vanilla(name, x0, y0, x1, y1):
    """a piece of one of the game's own maps"""
    g, s, sec = kit.grid(name, True)
    m = kit.Room(x1 - x0 + 1, y1 - y0 + 1, sec, 0x001)
    for y in range(m.h):
        for x in range(m.w):
            m.block(x, y, g[y0 + y][x0 + x], s[y0 + y][x0 + x])
    return m.render()


def close(v):
    return S.crop(centre(v), 40, 42, 54, 54)


if __name__ == "__main__":
    for v in NAMES:
        got = centre(v, False).reach((37 - F.X0, 56 - F.Y0))
        print(v, "reused, new, palettes, blocks:", centre(v).budget(), "cut off:", [q for q in ((53, 39), (44, 51), (51, 47), (48, 49), (49, 42), (64, 41)) if (q[0] - F.X0, q[1] - F.Y0) not in got])
    up = lambda im, n: im.resize((im.width * n, im.height * n), Image.NEAREST)
    kit.sheet("17_visitor_centre_outside.png", "The visitor centre from outside: three versions",
              [(NAMES[v], up(S.crop(centre(v)), 2)) for v in NAMES] + [(v + ", close up", up(S.crop(centre(v), 40, 42, 52, 53), 3)) for v in NAMES] +
              [(c, up(vanilla(*q), 3)) for c, q in (("Emerald's own, for comparison: the Weather Institute", ("Route119", 0, 23, 12, 33)), ("the Day Care on Route 117", ("Route117", 44, 0, 57, 8)), ("Verdanturf Town", ("VerdanturfTown", 0, 10, 13, 17)))], 1, 3, (
                  "All three stand on the pump house's own footprint, with the door in the same place. The grounds are the same: two ponds, a boardwalk between them you can walk on, and a plank bridge over the stream.",
                  "The thatch, banks, plants, benches and trees are the Reserve's own. The timber, windows, garden roof and bridge are new. All three fit in the tileset. Nothing here is in the game."))
