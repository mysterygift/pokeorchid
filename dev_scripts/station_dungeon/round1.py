#!/usr/bin/env python3
"""
Underground station dungeon tiles: round 1 mockups (two options per item).

Target: gTileset_UrbanPlatform (secondary, paired with gTileset_Building).  Its own palettes 6-12
are all in use, so the new art gets two fresh primary palette slots that nothing on a Building
map uses (Building pals 2-4 are magenta placeholders):
  * pal 2 "concrete": every wall, floor, drip, graffiti, grate, stair and LED tile (shared by
    both options, so A and B items can be mixed);
  * pal 3 "water": the murky water (a straight recolour of General's animated water; one
    palette per option).  Pool lips are concrete drawn in the top layer over the water, so the
    water tiles stay plain and can keep animating.

Items (the owner's list, numbered 1-7):
  1 dripping water + puddles   2 ruined concrete walls (map edges, branching)   3 graffiti
  4 sewer grates               5 stairwell (FRLG style, grey concrete)          6 floor LEDs
  7 murky surfable water

usage: .venv/bin/python dev_scripts/station_dungeon/round1.py
writes dev_scripts/station_dungeon/mockups/round1.png
"""
import os
import sys

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
sys.path.insert(0, os.path.join(ROOT, "dev_scripts", "station_gatehouse"))
sys.path.insert(0, os.path.join(ROOT, "dev_scripts", "rail_tileset"))
import mockups_v4 as m4  # noqa: E402
from tsio import Pair  # noqa: E402

OUT = os.path.join(HERE, "mockups")

# ------------------------------------------------------------------ palette 2: concrete (15 colours)
C1, C2, C3, C4 = (40, 40, 52), (64, 64, 76), (88, 88, 100), (116, 116, 124)
C5, C6, C7 = (146, 146, 150), (176, 176, 176), (208, 206, 200)
WD, WS = (56, 80, 96), (96, 136, 160)                 # wet stain, wet sheen
MO, RU = (96, 112, 72), (152, 96, 64)                 # moss, rust
GM, GC = (216, 80, 152), (80, 192, 208)               # graffiti magenta, cyan (also teal LED)
LA, LW = (240, 176, 48), (255, 240, 184)              # amber LED / paint, LED core
CONCRETE = [C1, C2, C3, C4, C5, C6, C7, WD, WS, MO, RU, GM, GC, LA, LW]
assert len(set(CONCRETE)) == 15

# ------------------------------------------------------------------ palette 3: murky water (per option)
WATER_A = [(20, 36, 36), (36, 56, 48), (56, 78, 60), (76, 96, 70), (100, 118, 86), (128, 144, 108),
           (156, 170, 136)]                           # sewer: green-brown
WATER_B = [(10, 14, 22), (20, 28, 40), (32, 44, 60), (50, 66, 88), (76, 96, 120), (110, 128, 156),
           (150, 168, 192)]                           # oily: blue-black


def H(x, y, s=0):
    """Deterministic noise on cell-local coordinates (so tiles repeat)."""
    v = (x * 73856093) ^ (y * 19349663) ^ (s * 83492791)
    v = (v ^ (v >> 13)) * 1274126177
    return (v ^ (v >> 16)) & 0xFFFF


def blank(v=None):
    return [[v] * 16 for _ in range(16)]


def put(t, x, y, v):
    if 0 <= x < 16 and 0 <= y < 16:
        t[y][x] = v


# ================================================================== base: floor, wall top, faces
def floor(mx, my, opt):
    t = blank(C4)
    for y in range(16):
        for x in range(16):
            h = H(x, y, 1)
            if h % 19 == 0:
                t[y][x] = C3
            elif h % 29 == 0:
                t[y][x] = C5
    if my % 2 == 0:                                      # slab joints every 2 metatiles
        for x in range(16):
            t[0][x] = C3
            t[1][x] = C5 if x % 7 else C4
    if mx % 2 == 0:
        for y in range(16):
            t[y][0] = C3
            t[y][1] = C5 if y % 5 else C4
    if opt == "B" and (mx * 7 + my * 3) % 5 == 0:          # B: grit and a hairline crack
        for i in range(6):
            put(t, 6 + i, 5 + i // 2, C3)
            put(t, 6 + i, 6 + i // 2, C5 if i % 2 else C4)
    return t


def wall_top(n, w, e, opt):
    t = blank(C2)
    for y in range(16):
        for x in range(16):
            h = H(x, y, 2 if opt == "A" else 3)
            if h % 11 == 0:
                t[y][x] = C1
            elif h % 13 == 0:
                t[y][x] = C3
    if opt == "B":                                      # B: rubble lumps on the top
        for cx, cy in ((4, 5), (11, 10), (12, 3)):
            for y in range(cy - 1, cy + 2):
                for x in range(cx - 2, cx + 2):
                    put(t, x, y, C3)
            put(t, cx - 2, cy - 1, C4)
            put(t, cx - 1, cy - 1, C4)
            put(t, cx + 1, cy + 1, C1)
    if n:
        for x in range(16):
            t[0][x] = C5
            t[1][x] = C3
    if w:
        for y in range(16):
            t[y][0] = C5
            t[y][1] = C3
    if e:
        for y in range(16):
            t[y][15] = C3
            t[y][14] = C1
    if n and w:
        t[0][0] = C4
    if n and e:
        t[0][15] = C4
    return t


def face(row, w, e, opt, mx):
    """row 0 = upper face cell, 1 = lower (ground contact).  Local y = row * 16 + y."""
    t = blank()
    for y in range(16):
        Y = row * 16 + y
        for x in range(16):
            if Y <= 1:
                v = C7 if Y == 0 else C6                   # lit lip
            elif Y == 2:
                v = C4
            elif Y >= 28:
                v = C4 if Y < 30 else C3 if Y == 30 else C2   # skirting, darkest at the ground
            elif opt == "A":                                # poured panels
                v = C5
                if x == 15:
                    v = C3
                elif x == 0:
                    v = C6
                elif Y == 15:
                    v = C4
                elif (x, Y) in ((4, 8), (11, 8), (4, 21), (11, 21)):
                    v = C3
                elif (x, Y) in ((5, 9), (12, 9), (5, 22), (12, 22)):
                    v = C6
            else:                                           # broken blockwork
                course = (Y - 3) // 8
                yy = (Y - 3) % 8
                jx = 0 if course % 2 == 0 else 8
                v = C5
                if yy == 7:
                    v = C3
                elif x == jx:
                    v = C3
                elif yy == 0:
                    v = C6
                elif (x - jx) % 16 == 15 or x == (jx + 15) % 16:
                    v = C4
            t[y][x] = v
    if w:
        for y in range(16):
            t[y][0] = C6 if row * 16 + y > 1 else C7
            t[y][1] = C5 if t[y][1] not in (C7, C6) else t[y][1]
    if e:
        for y in range(16):
            t[y][15] = C3
            t[y][14] = C4 if row * 16 + y > 1 else t[y][14]
    return t


def face_damage(t, row, opt):
    """One damaged face variant per option: crack + rebar (A) / missing block (B)."""
    if opt == "A" and row == 0:
        for i in range(8):
            put(t, 6 + i // 2 + (i % 2), 4 + i, C3)
            put(t, 7 + i // 2 + (i % 2), 4 + i, C6)
        for y in range(9, 14):
            for x in range(2, 7):
                put(t, x, y, C2)
        for x in range(2, 7):
            put(t, x, 11, RU)
        put(t, 4, 9, RU)
        put(t, 4, 10, RU)
    if opt == "B" and row == 0:
        for y in range(11, 16):
            for x in range(3, 13):
                put(t, x, y, C2 if y > 11 else C3)
        for x in range(3, 13):
            put(t, x, 11, C1)
        put(t, 3, 12, C3)
        put(t, 12, 15, C4)
    if opt == "B" and row == 1:
        for y in range(0, 3):
            for x in range(3, 13):
                put(t, x, y, C2)
        for x, y in ((5, 12), (6, 12), (10, 13)):            # rubble at the base
            put(t, x, y, C4)
            put(t, x, y - 1, C6)
    return t


# ================================================================== 1. drips and puddles
def drip_face(t, row, opt):
    if opt == "A":                      # a wet streak running down from a seam crack
        for y in range(16):
            Y = row * 16 + y
            if 3 <= Y <= 27:
                wdt = 2 if Y < 18 else 3 if Y < 24 else 4
                for x in range(7, 7 + wdt):
                    put(t, x, y, WD)
                put(t, 6, y, WS if Y % 6 else WD)
        if row == 0:
            for x in range(5, 11):
                put(t, x, 3, C3)
        if row == 1:
            put(t, 8, 9, WS)
            put(t, 8, 10, C7)                               # droplet glint
    else:                               # a rusty pipe stub dripping
        if row == 0:
            for y in range(5, 10):
                for x in range(5, 11):
                    put(t, x, y, RU if y > 5 else C6)
            for y in range(6, 9):
                put(t, 5, y, C4)
                put(t, 10, y, C3)
            put(t, 7, 9, C2)
            put(t, 8, 9, C2)
            for y in range(10, 16):
                put(t, 7, y, WD)
                put(t, 8, y, WD)
            put(t, 8, 13, WS)
        else:
            for y in range(0, 12):
                put(t, 7, y, WD)
                put(t, 8, y, WD)
            put(t, 8, 4, WS)
            put(t, 7, 9, WS)
    return t


def puddle(t, shape, opt, ox=0):
    """shape: list of (cx, cy, rx, ry) ellipses in this cell's coords (ox shifts for 2-wide)."""
    for cx, cy, rx, ry in shape:
        cx -= ox
        for y in range(16):
            for x in range(16):
                d = ((x - cx) / rx) ** 2 + ((y - cy) / ry) ** 2
                if d <= 1:
                    v = WD
                    if d > 0.6 and y < cy and x < cx + rx * 0.3:
                        v = C3                               # dark near rim (lit from top-left)
                    elif opt == "A" and 0.15 < d < 0.4 and y < cy:
                        v = WS                               # reflection streak
                    elif opt == "B" and abs(d - 0.45) < 0.08:
                        v = WS                               # ripple ring
                    t[y][x] = v
        if opt == "A":
            put(t, int(cx - rx * 0.3), int(cy - ry * 0.3), C7)
        else:
            put(t, int(cx), int(cy), C7)
            put(t, int(cx + rx * 0.9), int(cy - ry - 1), WS)  # splash dot
    return t


# ================================================================== 3. graffiti
FONT = {
    "Y": ["1.1", "1.1", ".1.", ".1.", ".1."], "O": ["111", "1.1", "1.1", "1.1", "111"],
    "!": ["1", "1", "1", ".", "1"], "B": ["11.", "1.1", "11.", "1.1", "11."],
    "2": ["11.", "..1", ".1.", "1..", "111"],
}


def graffiti(t2, opt, row, pair_x):
    """2-wide piece on the upper face (row 0) only; pair_x = 0/1 for the left/right cell."""
    if row != 0:
        return t2
    canvas = [[None] * 32 for _ in range(16)]
    if opt == "A":                     # bubble-letter tag: magenta fill, cyan outline, drips
        x = 3
        for ch in "YO!":
            g = FONT[ch]
            for gy, line in enumerate(g):
                for gx, c in enumerate(line):
                    if c == "1":
                        for dy in range(2):
                            for dx in range(2):
                                canvas[4 + gy * 2 + dy][x + gx * 2 + dx] = GM
            x += len(g[0]) * 2 + 2
        for y in range(16):                                  # outline
            for x in range(32):
                if canvas[y][x] is None and any(
                        0 <= y + dy < 16 and 0 <= x + dx < 32 and canvas[y + dy][x + dx] == GM
                        for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1))):
                    canvas[y][x] = GC
        for x in (5, 12, 19):                                # paint runs
            for y in range(14, 16):
                if canvas[y][x] is None:
                    canvas[y][x] = GM
    else:                              # stencil: level marker and arrow in safety amber
        x = 4
        for ch in "B2":
            g = FONT[ch]
            for gy, line in enumerate(g):
                for gx, c in enumerate(line):
                    if c == "1":
                        for dy in range(2):
                            for dx in range(2):
                                canvas[3 + gy * 2 + dy][x + gx * 2 + dx] = LA
            x += 8
        for i in range(9):                                   # arrow
            canvas[8][19 + i] = LA
            canvas[7][19 + i] = LA
        for i in range(4):                                   # barbs: the tip is the right end
            canvas[7 - i][27 - i] = LA
            canvas[8 + i][27 - i] = LA
        for y in range(2, 15):                               # stencil bridge gaps stay concrete
            for x in (8, 16):
                pass
    for y in range(16):
        for x in range(16):
            v = canvas[y][pair_x * 16 + x]
            if v is not None:
                t2[y][x] = v
    return t2


# ================================================================== 4. grates
def grate(t, opt, part=0):
    if opt == "A":                     # square drain, 1x1: cast lattice over a dark sump
        for y in range(2, 14):
            for x in range(2, 14):
                v = C4
                if 3 <= x <= 12 and 3 <= y <= 12 and (x - 3) % 3 != 0 and (y - 3) % 3 != 0:
                    v = C1 if (y - 3) % 3 == 1 else C2           # holes, lit lower lip
                t[y][x] = v
        for x in range(2, 14):
            t[2][x] = C6
            t[13][x] = C3
        for y in range(2, 14):
            t[y][2] = C6
            t[y][13] = C3
        put(t, 11, 12, RU)
        put(t, 12, 11, RU)
        put(t, 7, 8, WS)
    else:                              # long trench drain, 2x1 (part 0 = left, 1 = right)
        for y in range(5, 11):
            for x in range(16):
                X = part * 16 + x
                if X < 1 or X > 30:
                    continue
                v = C1
                if y in (5, 10) or X in (1, 30):
                    v = C3
                elif X % 4 == 0:
                    v = C5
                elif y == 8 and X % 4 == 2:
                    v = WS
                t[y][x] = v
                if y == 5 and 1 < X < 30:
                    t[y][x] = C6
        if part == 1:
            put(t, 3, 9, RU)
            put(t, 4, 9, RU)
    return t


# ================================================================== 5. stairwell
def stairs_up(opt_part):
    """FRLG-style flight rising left to right against the back wall: 3 wide x 2 tall
    (drawn over the face cells).  opt_part = (cell_x 0..2, row 0..1)."""
    cx, row = opt_part
    t = blank()
    for y in range(16):
        Y = row * 16 + y
        for x in range(16):
            X = cx * 16 + x
            k = X // 6                                       # 8 steps, 6 px wide, 4 px rise
            top = 30 - 4 * (k + 1)
            if Y >= top:
                d = Y - top
                v = C7 if d == 0 else C6 if d < 3 else C5 if d < 8 else C4
                if X % 6 == 5:
                    v = C3 if d > 0 else C5                  # riser edge, shaded right
                if Y >= 30:
                    v = C2
                t[y][x] = v
            rail = top - 7
            if Y == rail or Y == rail + 1:                   # handrail following the flight
                t[y][x] = LA if Y == rail else RU
            elif X % 12 == 2 and rail + 2 <= Y < top:
                t[y][x] = C3                                 # balusters
    return t


def stairs_down(part, opt):
    """Stairwell into the floor: 2x2 opening, steps going down (away, north) into the dark."""
    px_, py_ = part
    t = blank()
    shades = [C1, C2, C2, C3, C3, C4, C5]
    for y in range(16):
        Y = py_ * 16 + y
        for x in range(16):
            X = px_ * 16 + x
            if Y < 2 or X < 2 or X > 29:
                v = C6 if (Y < 2 and X > 1 and X < 30) or (X < 2) else C3
                if X > 29:
                    v = C3
                if Y < 2 and X >= 30:
                    v = C3
                t[y][x] = v
                continue
            if Y >= 30:
                t[y][x] = C5 if Y == 30 else C6                # near rim
                continue
            step = (Y - 2) // 4
            d = (Y - 2) % 4
            v = shades[min(step, len(shades) - 1)]
            if d == 0:
                v = shades[min(step + 1, len(shades) - 1)]    # tread nose catches light
            if X in (2, 3) or X in (28, 29):
                v = C2 if step < 3 else C3                     # stringers
            t[y][x] = v
    for y in range(16):                                        # side rails
        Y = py_ * 16 + y
        if 4 <= Y <= 29:
            for X in (1, 30):
                if px_ * 16 <= X < px_ * 16 + 16:
                    t[y][X - px_ * 16] = LA if opt == "A" else C6
    return t


# ================================================================== 6. LEDs
def led_face(t, row):                  # A: amber pin lights set in the skirting
    if row == 1:
        for cx in (7,):
            put(t, cx, 12, LW)
            put(t, cx + 1, 12, LW)
            put(t, cx - 1, 12, LA)
            put(t, cx + 2, 12, LA)
            put(t, cx, 11, LA)
            put(t, cx + 1, 11, LA)
    return t


def led_floor(t):                      # B: teal strip set in the floor along the wall base
    for x in range(16):
        t[0][x] = C2
        t[1][x] = GC if x % 8 in (2, 3, 4) else C3
        t[2][x] = C3 if x % 8 in (2, 3, 4) else t[2][x]
    return t


# ================================================================== 7. murky water
_WATER = None


def water_cell(opt, mx, my):
    global _WATER
    if _WATER is None:
        p = Pair("primary/general")
        im = Image.new("RGB", (16, 16))
        p.render_meta(im, 0x170, 0, 0, layers=(0,))
        px = im.load()
        cols = sorted({px[x, y] for y in range(16) for x in range(16)}, key=lambda c: sum(c))
        _WATER = ([[px[x, y] for x in range(16)] for y in range(16)], cols)
    src, cols = _WATER
    ramp = WATER_A if opt == "A" else WATER_B
    m = {c: ramp[min(len(ramp) - 1, round(i * (len(ramp) - 1) / max(1, len(cols) - 1)))]
         for i, c in enumerate(cols)}
    return [[m[v] for v in row] for row in src]


def pool_lip(t, n, w, e, s):
    """Concrete lip over the water (top layer): back wall of the pool on the north side."""
    if n:
        for x in range(16):
            t[0][x] = C6
            t[1][x] = C4
            t[2][x] = C3
            t[3][x] = C2
    if w:
        for y in range(16):
            t[y][0] = C5
            t[y][1] = C3
    if e:
        for y in range(16):
            t[y][15] = C3
            t[y][14] = C2
    if s:
        for x in range(16):
            t[15][x] = C6
            t[14][x] = C5
    return t


# ================================================================== the room
LAYOUT = [
    "WWWWWWWWWWWWWWWWW",
    "WWWWWWWWWWWWWWWWW",
    "WWWWWWWWWWWWWWWWW",
    "WWWWWWWWWWWWWWWWW",
    "W.......W.......W",
    "W.......W.......W",
    "W.......W.......W",
    "W.......W.......W",
    "W...............W",
    "W...........WWWWW",
    "W~~~~~......WWWWW",
    "W~~~~~..........W",
    "WWWWWWWWWWWWWWWWW",
]


def room(opt):
    rows, cols = len(LAYOUT), len(LAYOUT[0])
    isw = lambda x, y: not (0 <= x < cols and 0 <= y < rows) or LAYOUT[y][x] == "W"  # noqa: E731
    isp = lambda x, y: 0 <= x < cols and 0 <= y < rows and LAYOUT[y][x] == "~"  # noqa: E731
    cells, tags = {}, {}
    for y in range(rows):
        for x in range(cols):
            if isw(x, y):
                if not isw(x, y + 1):
                    t, tag = face(1, not isw(x - 1, y), not isw(x + 1, y), opt, x), 2
                elif not isw(x, y + 2):
                    t, tag = face(0, not isw(x - 1, y), not isw(x + 1, y), opt, x), 2
                else:
                    t, tag = wall_top(not isw(x, y - 1), not isw(x - 1, y), not isw(x + 1, y), opt), 2
            elif isp(x, y):
                t = water_cell(opt, x, y)
                pool_lip(t, not isp(x, y - 1), not isp(x - 1, y), not isp(x + 1, y), not isp(x, y + 1))
                tag = 7
            else:
                t, tag = floor(x, y, opt), 2
            cells[(x, y)], tags[(x, y)] = t, {tag}
    # damaged face sections
    for (x, r) in ((5, 2), (5, 3), (14, 9), (14, 10)):
        face_damage(cells[(x, r)], r - (2 if r < 4 else 9), opt)
    # 1. drips on the back wall + a puddle under them, more puddles about
    for r in (2, 3):
        drip_face(cells[(2, r)], r - 2, opt)
        tags[(2, r)].add(1)
    puddle(cells[(2, 4)], [(8, 6, 5, 3)], opt)
    tags[(2, 4)].add(1)
    for x in (5, 6):
        puddle(cells[(x, 6)], [(16, 8, 9, 4)], opt, ox=(x - 5) * 16)
        tags[(x, 6)].add(1)
    puddle(cells[(11, 6)], [(7, 9, 5, 3), (12, 4, 2, 2)], opt)
    tags[(11, 6)].add(1)
    # 3. graffiti on the back wall and on the low block
    for i, x in enumerate((9, 10)):
        graffiti(cells[(x, 2)], opt, 0, i)
        tags[(x, 2)].add(3)
    # 4. grates
    if opt == "A":
        for g in ((4, 8), (13, 11)):
            grate(cells[g], "A")
            tags[g].add(4)
    else:
        for i, x in enumerate((3, 4)):
            grate(cells[(x, 8)], "B", i)
            tags[(x, 8)].add(4)
        for i, x in enumerate((12, 13)):
            grate(cells[(x, 11)], "B", i)
            tags[(x, 11)].add(4)
    # 5. stairwell
    if opt == "A":
        for cx in range(3):
            for r in range(2):
                st = stairs_up((cx, r))
                base = cells[(12 + cx, 2 + r)]
                for yy in range(16):
                    for xx in range(16):
                        if st[yy][xx] is not None:
                            base[yy][xx] = st[yy][xx]
                tags[(12 + cx, 2 + r)].add(5)
    else:
        for px_ in range(2):
            for py_ in range(2):
                cells[(13 + px_, 4 + py_)] = stairs_down((px_, py_), opt)
                tags[(13 + px_, 4 + py_)] = {5}
    # 6. LEDs along the base of every wall face
    for (x, y), t in cells.items():
        if isw(x, y) and not isw(x, y + 1) and 5 not in tags[(x, y)]:
            if opt == "A":
                led_face(t, 1)
                tags[(x, y)].add(6)
            elif (x, y + 1) in cells and not isp(x, y + 1) and 5 not in tags[(x, y + 1)]:
                led_floor(cells[(x, y + 1)])
                tags[(x, y + 1)].add(6)
    img = Image.new("RGB", (cols * 16, rows * 16))
    px = img.load()
    for (x, y), t in cells.items():
        for yy in range(16):
            for xx in range(16):
                v = t[yy][xx]
                if v is not None:
                    px[x * 16 + xx, y * 16 + yy] = v
    m4.blit(img, m4.PLAYER, 6 * 16, 7 * 16)                 # player for scale
    m4.blit(img, m4.PLAYER, 3 * 16, 9 * 16 - 8)
    return img, cells, tags


# ================================================================== checks
def tile_stats(cells, tags, opt):
    """Unique 8x8 tiles (flips merged) per item, and palette clashes."""
    ramp = set(WATER_A if opt == "A" else WATER_B)
    conc = set(CONCRETE)
    per, clashes, seen_base = {}, 0, set()

    def canon(q):
        f = [q, tuple(r[::-1] for r in q), q[::-1], tuple(r[::-1] for r in q[::-1])]
        return min(f, key=str)
    allq = {}
    for (x, y), t in cells.items():
        for ty in (0, 8):
            for tx in (0, 8):
                q = tuple(tuple(t[ty + yy][tx:tx + 8]) for yy in range(8))
                cols = {v for r in q for v in r if v is not None}
                if not (cols <= conc or cols <= ramp):
                    if 7 in tags[(x, y)]:
                        # pool edges: lip (pal 2, top layer) over water (pal 3, bottom layer)
                        lip = {v for v in cols if v in conc}
                        wat = {v for v in cols if v in ramp}
                        if lip | wat != cols:
                            clashes += 1
                    else:
                        clashes += 1
                allq.setdefault(canon(q), set()).update(tags[(x, y)])
    for q, ts in allq.items():
        for tg in ts:
            per.setdefault(tg, set()).add(q)
    base = set()                                             # walls + floor: undecorated cells only
    for (x, y), t in cells.items():
        if tags[(x, y)] == {2}:
            for ty in (0, 8):
                for tx in (0, 8):
                    base.add(canon(tuple(tuple(t[ty + yy][tx:tx + 8]) for yy in range(8))))
    out = {2: len(base)}
    for tg in (1, 3, 4, 5, 6, 7):
        out[tg] = len(per.get(tg, set()) - base)
    return out, clashes, len(allq)


NAMES = {1: "drips + puddles", 2: "walls + floor", 3: "graffiti", 4: "grates", 5: "stairwell",
         6: "floor LEDs", 7: "murky water"}
DESC = {
    "A": {1: "wet streak from a seam crack, droplet; glossy puddles",
          2: "poured concrete panels, tie holes, crack + rebar; dark rough top",
          3: "bubble-letter tag, magenta + cyan, paint runs",
          4: "square 1x1 floor drain",
          5: "FRLG-style flight up the back wall (3x2), amber handrail",
          6: "amber pin lights in the wall skirting",
          7: "sewer green-brown recolour of General's water"},
    "B": {1: "rusty pipe stub dripping; puddles with ripple rings",
          2: "broken blockwork, missing blocks, rubble on top and at the base",
          3: "stencilled 'B2 ->' level marker in safety amber",
          4: "long 2x1 trench drain with wet glints",
          5: "stairwell down into the floor (2x2), metal side rails",
          6: "teal LED strip set in the floor along the wall base",
          7: "oily blue-black recolour of General's water"},
}


def sheet(title, panels, ncol, scale):
    from mockups import label_font
    from PIL import ImageDraw
    f1, f2, f3 = label_font(30), label_font(22), label_font(18)
    pad = 28
    import textwrap
    imgs = [(n, im.resize((im.width * scale, im.height * scale), Image.NEAREST),
             [w for ln in ls for w in textwrap.wrap(ln, max(30, im.width * scale // 9))])
            for n, im, ls in panels]
    colw = max(i.width for _, i, _ in imgs)
    rowh = max(i.height + 26 * len(ls) for _, i, ls in imgs) + 70
    nrow = (len(imgs) + ncol - 1) // ncol
    sh = Image.new("RGB", (pad + ncol * (colw + pad), 80 + nrow * rowh), (244, 242, 236))
    d = ImageDraw.Draw(sh)
    d.text((pad, 22), title, font=f1, fill=(30, 30, 40))
    for i, (name, im, lines) in enumerate(imgs):
        x, y = pad + (i % ncol) * (colw + pad), 80 + (i // ncol) * rowh
        d.text((x, y), name, font=f2, fill=(30, 30, 40))
        sh.paste(im, (x, y + 34))
        ty = y + 42 + im.height
        for ln in lines:
            d.text((x, ty), ln, font=f3, fill=(70, 70, 80))
            ty += 26
    return sh


CROPS = {1: (1, 1, 4, 6), 2: (6, 1, 11, 8), 3: (8, 1, 12, 4), 4: (2, 7, 6, 10), 5: (11, 1, 16, 7),
         6: (0, 1, 5, 6), 7: (0, 9, 7, 13)}


def main():
    os.makedirs(OUT, exist_ok=True)
    rooms, panels = {}, []
    for opt in ("A", "B"):
        img, cells, tags = room(opt)
        stats, clashes, total = tile_stats(cells, tags, opt)
        rooms[opt] = (img, stats)
        print("option", opt, "tiles per item", stats, "total", total, "clashes", clashes)
        lines = ["%d %s: %s  (%d tiles)" % (k, NAMES[k], DESC[opt][k], stats[k]) for k in range(1, 8)]
        lines.append("everything: %d unique 8x8 tiles, palette clashes: %d" % (total, clashes))
        panels.append(("Option %s" % opt, img, lines))
    sheet("Underground station dungeon  -  round 1 rooms (pick A or B per item)", panels, 2, 3) \
        .save(os.path.join(OUT, "round1.png"))
    items = []
    for k in range(1, 8):
        for opt in ("A", "B"):
            x0, y0, x1, y1 = CROPS[k]
            im = rooms[opt][0].crop((x0 * 16, y0 * 16, x1 * 16, y1 * 16))
            items.append(("%d%s  %s" % (k, opt, NAMES[k]), im, [DESC[opt][k], "%d tiles" % rooms[opt][1][k]]))
    sheet("Underground station dungeon  -  round 1 close-ups", items, 4, 4) \
        .save(os.path.join(OUT, "round1_items.png"))


if __name__ == "__main__":
    main()
