"""Timah City Gym: Celadon's garden tiles in Orchid's colours, plus the sprinklers, beds and room.

Nothing here writes to the game. mockups.py draws the sheets; the same pieces are what an installer would pack.

A layer is four quadrants (tl, tr, bl, br), each (8x8 index rows, palette name). A cell is (bottom, top).
Celadon's art is only re-palettised: every index keeps its place, so shading and pixels are untouched.
"""
import math
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
sys.path.insert(0, os.path.join(ROOT, "dev_scripts", "rail_tileset"))
import tsio  # noqa: E402

CEL = tsio.Tileset("secondary/celadon_gym_frlg")
BLD = tsio.Pair("primary/building", "secondary/dewford_gym")
BLANK = tuple((0,) * 8 for _ in range(8))

# ------------------------------------------------------------------ palettes
# General's outdoor colours, so the garden matches Timah City outside the door.
MAGENTA = (255, 0, 255)
INK, SLATE, GREY = (65, 74, 106), (98, 98, 123), (131, 131, 139)
WHITE, ICE, MIST, HAZE = (255, 255, 255), (222, 230, 238), (189, 205, 230), (156, 180, 222)
SKY, BLUE, DEEP, NAVY = (115, 189, 246), (98, 172, 238), (82, 139, 197), (74, 115, 172)
LEAF = [(57, 82, 0), (57, 139, 49), (131, 197, 98), (156, 222, 115), (180, 255, 131)]   # outline .. highlight
GRASS = [(24, 148, 106), (24, 164, 106), (65, 180, 131), (115, 197, 164), (164, 213, 197)]
SAND = [(205, 156, 82), (213, 180, 106), (222, 205, 131), (238, 230, 164)]
EARTH = [(98, 65, 82), (131, 90, 90), (156, 115, 115), (189, 148, 139)]
RED, CORAL, SALMON, PEACH = (205, 65, 82), (222, 106, 98), (238, 148, 115), (255, 197, 148)


def ground(earth, sand):
    p = [MAGENTA, INK, GREY] + GRASS + list(earth) + [sand[0], sand[0], sand[1], sand[2], sand[3]]
    return p[:8] + [earth[0], earth[1], earth[2], sand[1], sand[0], sand[1], sand[2], sand[3]]


def plants(petal, mid, light, trunk=(164, 98, 90)):
    """hedge greens + one flower colour, in Celadon palette 7's slot order"""
    return [MAGENTA, LEAF[0], GREY, LEAF[1], GRASS[1], LEAF[2], LEAF[3], LEAF[4], trunk, petal, mid, light, LEAF[0],
            EARTH[0], EARTH[1], EARTH[2]]


def walls(dark, frame, lit, shade):
    """Celadon palette 8's slot order; 3-4 and 12 are the plaster"""
    return [MAGENTA, INK, GREY, ICE, WHITE, DEEP, BLUE, SKY, ICE, dark, frame, lit, shade, SAND[3], NAVY, PEACH]


WATER = [MAGENTA, INK, SLATE, GREY, HAZE, MIST, ICE, WHITE, NAVY, DEEP, BLUE, SKY, RED, CORAL, (98, 65, 82), EARTH[1]]

FLOWERS = dict(coral=(RED, CORAL, PEACH), violet=((123, 82, 172), (172, 131, 213), (230, 205, 246)),
               gold=((205, 156, 82), (248, 208, 48), (255, 246, 156)))
SCHEMES = {
    "original": None,
    "A": dict(ground=ground(EARTH[:3], SAND), wall=walls((131, 90, 90), (205, 156, 82), (222, 205, 131), MIST)),
    "B": dict(ground=ground(EARTH[:3], SAND), wall=walls(INK, (123, 148, 197), MIST, MIST)),
}


def palettes(scheme):
    if scheme == "original":
        p = dict(ground=CEL.pals[12], wall=CEL.pals[8], water=WATER)
        p["coral"] = CEL.pals[7][:13] + [(106, 90, 74), (131, 106, 74), (156, 131, 65)]
        p["violet"] = p["gold"] = p["coral"]
        return p
    s = SCHEMES[scheme]
    p = dict(ground=s["ground"], wall=s["wall"], water=WATER)
    p.update({k: plants(*v) for k, v in FLOWERS.items()})
    return p


# ------------------------------------------------------------------ tiles
def flip(t, h, v):
    t = t[::-1] if v else t
    return tuple(tuple(r[::-1] if h else r) for r in t)


NAMES = {12: "ground", 8: "wall", 7: "coral"}


def cel(meta, layer, pal=None):
    """one layer of a Celadon metatile (FireRed numbering, 640+)"""
    out = []
    for e in CEL.metatiles[meta - 640][layer * 4:layer * 4 + 4]:
        n = (e & 1023) - 640
        out.append((flip(CEL.tiles[n], e >> 10 & 1, e >> 11 & 1), pal or NAMES[e >> 12]) if 0 <= n else (BLANK, "ground"))
    return out


def prim(entries):
    """primary-tileset (gTileset_Building) or Dewford tiles, by raw entry"""
    return [(flip(tuple(tuple(r) for r in BLD.tile(e & 1023)), e >> 10 & 1, e >> 11 & 1), "bld%d" % (e >> 12)) for e in entries]


def cut(rows, pal):
    """a 16x16 index picture -> a layer"""
    return [(tuple(tuple(rows[y + j][x:x + 8]) for j in range(8)), pal) for y in (0, 8) for x in (0, 8)]


def picture(layer):
    """a layer -> 16x16 index rows"""
    g = [[0] * 16 for _ in range(16)]
    for q, (t, _) in enumerate(layer):
        for y in range(8):
            for x in range(8):
                g[y + q // 2 * 8][x + q % 2 * 8] = t[y][x]
    return g


NONE = [(BLANK, "ground")] * 4


# ------------------------------------------------------------------ new pieces: beds, sprinkler, spray
def bed(colour, left, right, flowers=True):
    """a raised planting bed seen from above and in front; Celadon's own flower stands in it.
    slots 13-15 of a plant palette are the soil and its edging, 8 the lit rim"""
    g = [[14] * 16 for _ in range(16)]
    for x in range(16):
        g[0][x] = g[1][x] = 8
        g[0][x] = 15
        g[2][x] = 13
        g[12][x] = 15
        g[13][x] = g[14][x] = 8
        g[15][x] = 13
    for x, y in ((3, 5), (11, 4), (6, 9), (13, 9), (1, 10), (8, 6)):
        g[y][x] = 13
    for y in range(16):
        if left:
            g[y][0], g[y][1] = 13, 15 if y < 13 else 8
        if right:
            g[y][15], g[y][14] = 13, 8
    if flowers:
        f = picture(cel(694, 1))
        for y in range(16):
            for x in range(16):
                if f[y][x] and 0 <= y - 2 and f[y][x] != 4:
                    g[y - 2][x] = f[y][x]
    return cut(g, colour)


SPRINKLER = """
................
....1111........
...1777511..111.
..17765541111771
.1766cc555777b51
.1765cc544555441
..1554443111.111
...1443211......
....13421.......
....1ed31.......
...11ed311......
..1776554311....
.176665544321...
.165554433221...
..1133332211....
....111111......
"""


SPRINKLER_FRONT = """
................
.....111111.....
....17776551....
...1777655541...
...1761111541...
...176bccb541...
...165bccb431...
...1541111431...
....15544431....
.....113411.....
....11d311......
..1776554311....
.176665544321...
.165554433221...
..1133332211....
....111111......
"""                                                        # halfway round, nozzle towards the camera


STYLE = "depth"                                            # "flat": the first side-view drawing, kept for comparison


def sprinkler(pose):
    """pose: E, W, S (front) or the diagonals SE, SW"""
    if STYLE == "depth":
        import sprinkler_depth
        return cut(sprinkler_depth.sprinkler(pose), "water")
    east = pose != "W"
    g = [[0 if c == "." else int(c, 16) for c in r] for r in (SPRINKLER_FRONT if pose == "S" else SPRINKLER).split()]
    return cut(g if east else [r[::-1] for r in g], "water")


WATER_FRAMES = 4                                           # frame 4 is frame 0 again


def spray(frame):
    """64x16 index picture of the jet pointing east: a solid plume that widens, then foam over the gate"""
    W, H = 64, 16
    g = [[0] * W for _ in range(H)]

    def put(x, y, c):
        if 0 <= x < W and 0 <= y < H:
            g[y][x] = c
    for x in range(0, 54):
        t = x / 54
        mid = 5.5 + 3.5 * t - 9 * t * (1 - t)
        half = 1 + 3.6 * t
        top, bot = round(mid - half), round(mid + half)
        for y in range(top, bot + 1):
            v = (y - top) / max(1, bot - top)
            k = (x - frame * 3 + int(v * 4) * 5) % 12        # streaks run along the water
            c = 7 if y == top or k < 3 else 11 if k < 8 else 10
            if y == bot:
                c = 9
            put(x, y, c)
    # foam where it lands: lit puffs with a blue underside, as on General's waterfalls
    puffs = [(32, 10, 1.6), (36, 11, 2.6), (42, 11, 3.2), (39, 4, 2), (48, 10, 4), (47, 4, 3), (54, 11, 3.2), (54, 6, 3.6), (59, 9, 2.6), (58, 5, 2)]
    for i, (cx, cy, r) in enumerate(puffs):
        r += (0, .5, 1, .5)[(i * 3 + frame) % 4]
        for y in range(H):
            for x in range(W):
                d = math.hypot(x - cx, (y - cy) * 1.25)
                if d <= r:
                    low = (y - cy) * 1.25 + (x - cx) * .4
                    put(x, y, 9 if low > r * .75 else 11 if low > r * .35 else 7)
    for i in range(7):                                        # loose drops
        x, y = 30 + (i * 13 + frame * 8) % 32, 1 + (i * 5 + frame * 3) % 12
        if not g[y][x]:
            put(x, y, 11)
    return g


def spray_cell(n, east, frame=0, end=None):
    """n = 0 beside the sprinkler .. 3 the far end; end = "tip" (front of water shooting out) or "tail" (back of water
    that has been shut off) rounds the cut edge and breaks it into drops"""
    g = [r[n * 16:n * 16 + 16] for r in spray(frame)]
    if end:
        rows = [y for y in range(16) if any(g[y])]
        mid, half = (rows[0] + rows[-1]) / 2, (rows[-1] - rows[0]) / 2 + .5
        for y in rows:
            trim = 3 + round(7 * ((y - mid) / half) ** 2) + (y * 5 % 3)
            for x in range(16):
                d = 15 - x if end == "tip" else x              # how far in from the cut edge
                if d < trim:
                    g[y][x] = 0
                elif d < trim + 2 and g[y][x]:
                    g[y][x] = 7
        for k in range(3):                                     # drops thrown clear of it
            d, y = (1, 4, 2)[k], round(mid + (k - 1) * half * .8)
            x = 15 - d if end == "tip" else d
            g[y][x], g[min(15, y + 1)][x] = 7, 11
    return cut(g if east else [r[::-1] for r in g], "water")


# ------------------------------------------------------------------ the room
W, H = 15, 23
ROOM = """
.............
.fv.ooooo.gf.
.vf.ooooo.vg.
..oooooooo.v.
HHooBBSBBBBHH
g.oo.Hooooo.f
vfoo.Hooooofv
.voo..Hg.oo.g
.foo.vHH.oovg
HHooBBSBBooHH
f.oo.Hooooo.v
gfoo.Hooooovf
.goo..Hf.oo..
.foo.gHH.oofv
HHooBBSBBooHH
.gooooooooov.
.vooooooooof.
.fv..ooo..vf.
.vf..ooo..fv.
ooooooooooooo
ooooooooooooo
""".split()
SPRINKLERS = [(7, 16), (7, 11), (7, 6)]                  # first to last
BEDS = {16: "coral", 11: "violet", 6: "gold"}
START = ("W", "E", "W")                                   # which way each points when you walk in
TRAINERS = [(13, 14, "left"), (8, 9, "right"), (5, 9, "left")]
HANA, GUIDE, DOOR = (7, 3), (9, 19), (7, 22)
STATUES = [(4, 19), (10, 19)]                             # top halves
FLOWER = {"f": "coral", "v": "violet", "g": "gold"}


def at(x, y):
    return ROOM[y - 2][x - 1] if 1 <= x <= 13 and 2 <= y < 2 + len(ROOM) else "#"


def look(d):
    """a sprinkler's state -> (pose, jet direction, jet cells showing). "E"/"W" are the two resting states;
    the steps of a turn are spelled out in full"""
    return d if isinstance(d, tuple) else (d, d, (0, 1, 2, 3))


def turn(a):
    """[(sprinkler state, ticks)]: the water dies away, the head swings round, the water shoots out the other way.
    Each step is one batch of setmetatile + delay in the map script"""
    b = "W" if a == "E" else "E"
    off = [((a, a, ((n, "tail"),) + tuple(range(n + 1, 4))), 4) for n in (1, 2, 3)] + [((a, a, ()), 6)]
    on = [((b, b, tuple(range(n)) + ((n, "tip"),)), 4) for n in (0, 1, 2)]
    if STYLE == "depth":                                    # the solid one swings through its diagonals too
        swing = [(("S" + a, a, ()), 4), (("S", a, ()), 4), (("S" + b, a, ()), 4), ((b, b, ()), 4)]
    else:
        swing = [(("S", a, ()), 8), ((b, b, ()), 6)]
    return off + swing + on


def jet(state):
    """{(x, y): (distance from the sprinkler, points east, cut end)}"""
    out = {}
    for (sx, sy), s in zip(SPRINKLERS, state):
        _, d, cells = look(s)
        for n in cells:
            n, end = n if isinstance(n, tuple) else (n, None)
            out[sx + (n + 1) * (1 if d == "E" else -1), sy] = (n, d == "E", end)
    return out


def blocked(x, y, state):
    if at(x, y) in "#HBS" or (x, y) in jet(state):
        return True
    return (x, y) in {HANA, GUIDE} | {t[:2] for t in TRAINERS} or any((x, y) in ((a, b), (a, b + 1)) for a, b in STATUES)


def sand(x, y):
    if y >= 21 and 1 <= x <= 13:
        return True
    return at(x, y) == "o"


def floor(x, y):
    """the ground layer: grass with Celadon's shade along the top and left walls, sand paths autotiled"""
    if sand(x, y) or (x, y) in STATUES or (x, y - 1) in STATUES and sand(x + 1, y):
        s = lambda i, j: not (1 <= x + i <= 13) or y + j > 22 or sand(x + i, y + j)
        n, so, w, e = s(0, -1), s(0, 1), s(-1, 0), s(1, 0)
        if x == 1:
            return cel(676 if n else 668, 0)
        if not n:
            return cel(683 if not w else 685 if not e else 669, 0)
        if not so:
            return cel(680 if not w else 682 if not e else 681, 0)
        if not w or not e:
            return cel(678 if not w else 679, 0)
        for (i, j), m in (((-1, -1), 686), ((1, -1), 687), ((-1, 1), 670), ((1, 1), 671)):
            if not s(i, j):
                return cel(m, 0)
        return cel(677, 0)
    if y == 2:
        return cel({1: 673, 2: 655, 13: 674}.get(x, 647 if x % 2 else 648), 0)
    if x == 1:
        return cel(649 if y % 2 else 650, 0)
    return cel(641 + (x * 3 + y * 5 + x * y) % 2, 0)


def cell(x, y, state, frame=0):
    """(bottom, top) of one map cell"""
    if x in (0, 14) or y < 2:
        if y == 0:
            m = {0: 656, 1: 657, 13: 658, 14: 659}.get(x, 644 if x in (3, 4, 10, 11) else 643)
        elif y == 1:
            m = {0: 664, 1: 665, 13: 666, 14: 667}.get(x, 652 if x in (3, 4, 10, 11) else 651)
        else:
            m = 675 if y == 21 else 660 if y == 22 else 672
        bottom, top = cel(m, 0) if m not in (656, 659) else wall_corner(m), cel(m, 1)
        return (bottom, top) if m != 660 else (NONE, top)
    c, bottom, top = at(x, y), None, NONE
    if c in "BS":
        bottom = bed(BEDS[y], at(x - 1, y) not in "BS", at(x + 1, y) not in "BS", flowers=c == "B")
        if c == "S":
            top = sprinkler(look(state[[s[1] for s in SPRINKLERS].index(y)])[0])
        elif at(x, y + 1) == "H":
            top = cel(645, 1)
    else:
        bottom = floor(x, y)
        below = at(x, y + 1) == "H"
        if c == "H":
            top = cel(653 if below else 661, 1)
        elif below:
            top = cel(645, 1)
        elif c in FLOWER:
            top = cel(694, 1, FLOWER[c])
            if (x + y) % 2:                                    # every other one faces the other way
                top = [(flip(tt, 1, 0), p) for tt, p in (top[1], top[0], top[3], top[2])]
    if (x, y) in ((1, 2), (13, 2)):
        top = cel(673 if x == 1 else 674, 1)
    for a, b in STATUES:
        if (x, y) == (a, b):
            top = prim(BLD.meta(0x21f)[4:])
        if (x, y) == (a, b + 1):
            top = prim(BLD.meta(0x227)[4:])
    if y == DOOR[1] and abs(x - DOOR[0]) < 2:              # Emerald's two-cell mat, centred on one cell
        a, b = BLD.meta(6)[:4], BLD.meta(7)[:4]
        top = prim({-1: (0, a[0], 0, a[2]), 0: (a[1], b[0], a[3], b[2]), 1: (b[1], 0, b[3], 0)}[x - DOOR[0]])
    if (x, y) in jet(state):
        n, east, end = jet(state)[x, y]
        under = top
        top = spray_cell(n, east, 0 if end else frame, end)
        if c == "B" and at(x, y + 1) == "H":                # the hedge's tip shows below the thin end of the jet
            top = top[:2] + under[2:]
    return bottom, top


def wall_corner(m):
    """Celadon fills the room's outer corners with a primary tile; here they are plain black (slot 0)"""
    return [(t, p) if any(any(r) for r in t) else (BLANK, "black") for t, p in cel(m, 0)]


def render(scheme, state=START, frame=0):
    from PIL import Image
    pals = palettes(scheme)
    for i in range(16):
        pals["bld%d" % i] = BLD.pal(i)
    img = Image.new("RGB", (W * 16, H * 16))
    px = img.load()
    for y in range(H):
        for x in range(W):
            for layer in cell(x, y, state, frame):
                for q, (t, p) in enumerate(layer):
                    if p == "black":
                        continue
                    for j in range(8):
                        for i in range(8):
                            if t[j][i]:
                                px[x * 16 + q % 2 * 8 + i, y * 16 + q // 2 * 8 + j] = tuple(pals[p][t[j][i]])
    return img
