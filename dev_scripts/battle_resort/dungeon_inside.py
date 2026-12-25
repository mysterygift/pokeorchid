"""The Battle Dungeon inside: mockups of the lobby, a random floor and the deepest floor (30) as a cave.

Drafts only: writes PNGs into mockups/dungeon_inside/ and touches no game file.
usage: .venv/bin/python dev_scripts/battle_resort/dungeon_inside.py

The mix: the cave's own rock walls and floor (gTileset_Cave, the Lost Cave's pieces) with the Pyramid's flagstones,
stairs and fire grates (gTileset_BattlePyramid). New pieces: wall sconces (the outside torches' flame and bowl on an
iron bracket, with a warm glow on the rock), low rock ridges for the floors' walls, and the outside's arch over the
way down, and Lavaridge's lava round the deepest chamber's stone. Two looks for the worked stone: A keeps the Pyramid's sandstone (an old tomb found in the cave), B recolours
it into the cave's own stone.

How the floors work (src/battle_pyramid.c, GenerateBattlePyramidFloorLayout): each floor is a 4 x 4 grid of 8 x 8 squares, each
square one of 16 hand-made layouts (BattlePyramidSquare01-16), picked from the run seed; harder floors pick from later layouts.
Every square has an exit tile (metatile 0x28E); one square keeps it, the rest turn it into floor (0x28D). Both ids are fixed in
the code, so a reskin keeps them and repaints the art. The floors are dark: only a circle round the player is lit.
"""
import json
import math
import os
import random
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
os.chdir(ROOT)
sys.path[:0] = [HERE, os.path.join(ROOT, "dev_scripts", "rail_tileset")]
import mockups as m          # noqa: E402
import dungeon as dg         # noqa: E402
from PIL import Image, ImageDraw   # noqa: E402

OUT = "dev_scripts/battle_resort/mockups/dungeon_inside/"
LAY = {l["id"]: l for l in json.load(open("data/layouts/layouts.json"))["layouts"] if l}
CAVE = m.pair("gTileset_Cave", "gTileset_General")
PYR = m.pair("gTileset_BattlePyramid", "gTileset_Building")
LAVARIDGE = m.pair("gTileset_Lavaridge", "gTileset_General")

# the cave's rock (pal 10 of gTileset_Cave): lightest to darkest
R = [(230, 197, 139), (205, 172, 123), (164, 139, 115), (131, 106, 106), (90, 74, 82), (65, 41, 65)]
SHADE = {c: R[min(i + 1, 5)] for i, c in enumerate(R)}
FLAG = [(180, 156, 123), (139, 123, 123), (90, 82, 123), (49, 49, 131)]     # the Pyramid's grey flagstones, light to dark
SHADE.update({FLAG[i]: FLAG[i + 1] for i in range(3)})
LAVA = (205, 49, 0)
GLOW = {c: R[max(i - 1, 0)] for i, c in enumerate(R)}
ROUND = "v2"                                  # v1: the first pass; v2: the perspective, shading and colour pass
WALL6 = {(148, 106, 90): (172, 139, 106), (172, 139, 106): R[0], (115, 74, 57): (148, 106, 90), (82, 41, 49): (115, 74, 57)}
# the outside's grey stone (the arch) and flame colours, from look B of dungeon.py
STONE_V1 = {k: dg.LOOKS["B"]["pal6"][v[1]] for k, v in dg.LOOKS["B"]["roles"].items()}
# v2: the arch and the iron in the cave's own rock, so the walls, sconces and arch share one palette
STONE_V2 = dict(STONE_V1, a3=R[0], a2=R[1], a1=R[2], a0=R[3], jt=R[4], k=R[5], ib=R[5], ir=R[4])
STONE = dict(STONE_V1)

# B: the Pyramid's sandstone into the cave's stone, by tone; the grey flagstones and flames keep their colours (the owner's call)
SAND_TO_CAVE = {(255, 230, 172): R[0], (230, 197, 123): R[0], (180, 156, 123): R[1], (156, 115, 57): R[3],
                (255, 156, 0): R[1], (197, 172, 90): R[2], (255, 222, 82): R[1], (255, 255, 172): R[0],
                (148, 131, 106): R[3], (255, 222, 131): R[0]}
FIRE = {0x216}                                         # the fire grates keep the Pyramid's flame


def layout(lid):
    l = LAY[lid]
    w, h = l["width"], l["height"]
    return w, h, list(struct.unpack("<%dH" % (w * h), open(l["blockdata_filepath"], "rb").read()))


def meta(pr, n, layers=(0, 1)):
    t = Image.new("RGBA", (16, 16), (0, 0, 0, 0))
    if layers == (1,):                                 # the top layer alone, its colour 0 see-through
        for i in range(4):
            pr.render_entry(t, pr.meta(n)[4 + i], i % 2 * 8, i // 2 * 8, True)
    else:
        pr.render_meta(t, n, 0, 0, layers)
    return t


def render(w, h, g, pr):
    im = Image.new("RGB", (w * 16, h * 16))
    for i, v in enumerate(g):
        im.paste(meta(pr, v & 1023).convert("RGB"), (i % w * 16, i // w * 16))
    return im


def recolour(t, cmap):
    t = t.copy()
    px = t.load()
    for y in range(t.height):
        for x in range(t.width):
            c = px[x, y]
            if c[3] and c[:3] in cmap:
                px[x, y] = cmap[c[:3]] + (255,)
    return t


class Room:
    """a map drawn cell by cell from either tileset, then painted on"""
    def __init__(self, w, h, look="A"):
        self.w, self.h, self.look = w, h, look
        self.im = Image.new("RGBA", (w * 16, h * 16), (0, 0, 0, 255))
        self.solid = set()
        self.reuse = {}                                # cells that are a Pyramid metatile as it stands: no new tiles
        self.bottoms = {}                              # cells keeping a Pyramid object's top layer: their new bottom layer
        self.layered = {}                              # ... and which Pyramid metatile's top layer
        self.dirty = set()                             # cells painted on after their metatile went down
        self.lava = {}                                 # lava cells: which Lavaridge metatile

    def c(self, x, y, n, layers=(0, 1)):
        self.reuse.pop((x, y), None)
        if n == FILL:                                  # the dark above the walls: black (pal 10 has spare black slots)
            self.im.paste((0, 0, 0, 255), (x * 16, y * 16, x * 16 + 16, y * 16 + 16))
            return
        t = meta(CAVE, n, layers)
        self.im.paste(t, (x * 16, y * 16), t)

    def p(self, x, y, n, layers=(0, 1)):
        if layers == (1,):                             # an object's top layer over our ground: the ground is the cost
            self.bottoms[x, y] = self.im.crop((x * 16, y * 16, x * 16 + 16, y * 16 + 16)).convert("RGB")
            self.layered[x, y] = n
        t = meta(PYR, n, layers)
        if layers == (0, 1) and self.look == "A":
            self.reuse[x, y] = n
        else:
            self.reuse.pop((x, y), None)
        if self.look == "B" and n not in FIRE:
            t = recolour(t, SAND_TO_CAVE)
        self.im.paste(t, (x * 16, y * 16), t)

    def put(self, x, y, c):
        if 0 <= x < self.im.width and 0 <= y < self.im.height:
            self.reuse.pop((x // 16, y // 16), None)
            self.dirty.add((x // 16, y // 16))
            self.im.putpixel((x, y), tuple(c) + (255,))

    def get(self, x, y):
        return self.im.getpixel((x, y))[:3]


# ------------------------------------------------------------------ new pieces
FLAME = [r for r in dg.FLAME.split()]
BOWL = [r for r in dg.BOWL.split()]
FKEY = {"o": "fo", "y": "fy", "w": "fw", "f": "fr", "i": "ir", "b": "ib"}
# the flame in the colours of the Pyramid's fire grates (0x216): red rim, orange, a pale core
FIRE_COL = {"o": (255, 8, 0), "y": (255, 156, 0), "f": (255, 156, 0), "w": (255, 230, 172)}


def flame_col(ch):
    return FIRE_COL.get(ch) or STONE[FKEY[ch]]


def sconce(rm, cx, cy):
    """a bracket on the wall face with the outside torches' bowl and flame; cx, cy the cell. Glow first, then the iron."""
    ox, oy = cx * 16 + 8, cy * 16
    for y in range(oy - 12, oy + 16):                 # warm glow on the rock round the flame
        for x in range(ox - 9, ox + 9):
            d = math.hypot(x - ox, (y - (oy + 2)) * 1.2)
            if d < 9 and 0 <= y < rm.im.height:
                c = rm.get(x, y)
                g = {**GLOW, **WALL6} if ROUND == "v2" else GLOW
                if c in g:
                    rm.put(x, y, g[c] if d > 4 or g[c] not in g else g[g[c]])
    for y in range(oy + 9, oy + 15):                  # the wall plate and its shadow
        rm.put(ox, y, STONE["ib"]); rm.put(ox - 1, y, STONE["ib"]); rm.put(ox + 1, y + 1, R[5])
    for x in range(ox - 2, ox + 3):
        rm.put(x, oy + 11, STONE["ib"])
    for j, row in enumerate(BOWL):
        for i, ch in enumerate(row):
            if ch != ".":
                rm.put(ox - 3 + i, oy + 8 + j, STONE[FKEY[ch]])
    for j, row in enumerate(FLAME[1:]):
        for i, ch in enumerate(row):
            if ch != ".":
                rm.put(ox - 3 + i, oy - 2 + j, flame_col(ch))


def side_sconce(rm, cx, cy, east):
    """a sconce on a side wall's inner edge, its arm reaching out over the floor; east: the wall is on the left"""
    edge = cx * 16 + 15 if east else cx * 16
    d = 1 if east else -1
    fx, oy = edge + d * 5, cy * 16
    for y in range(oy - 12, oy + 16):
        for x in range(fx - 9, fx + 10):
            r = math.hypot(x - fx, (y - (oy + 2)) * 1.2)
            if r < 9 and 0 <= y < rm.im.height:
                c = rm.get(x, y)
                g = {**GLOW, **WALL6} if ROUND == "v2" else GLOW
                if c in g:
                    rm.put(x, y, g[c] if r > 4 or g[c] not in g else g[g[c]])
    for y in range(oy + 8, oy + 14):                  # the plate on the wall's edge
        rm.put(edge, y, STONE["ib"])
    for i in range(0, 6):                             # the arm out to the bowl
        rm.put(edge + d * i, oy + 11, STONE["ib"])
    rm.put(edge + d * 4, oy + 12, R[5])
    for j, row in enumerate(BOWL):
        for i, ch in enumerate(row):
            if ch != ".":
                rm.put(fx - 3 + i, oy + 8 + j, STONE[FKEY[ch]])
    for j, row in enumerate(FLAME[1:]):
        for i, ch in enumerate(row):
            if ch != ".":
                rm.put(fx - 3 + i, oy - 2 + j, flame_col(ch))


class ArchCanvas:
    """dungeon.draw_arch draws into one of these; roles become the outside's grey stone"""
    def __init__(self, w, h):
        self.w, self.h = w, h
        self.px = [[None] * w for _ in range(h)]
        self.near = {}


def arch(rm, cx, foot_y):
    """the outside's arch, its door's middle over cell column cx, its foot on pixel row foot_y; inside: steps down into the dark"""
    cv = ArchCanvas(rm.im.width, rm.im.height)
    dg.CX, dg.BASE = cx * 16 + 8, foot_y - 2
    dg.draw_arch(cv)
    for y in range(cv.h):
        for x in range(cv.w):
            r = cv.px[y][x]
            if r == "k":                                  # steps going down: lighter at the lip, then black
                d = foot_y - y
                rm.put(x, y, R[3] if d in (1, 2) else R[4] if d in (5, 6) else R[5] if d in (9, 10) else (0, 0, 0))
            elif r:
                rm.put(x, y, STONE[r])


# ---- the floors' low rock ridges, one piece per joined shape
T0, T1, X0, X1, FH = 2, 9, 1, 14, 5


def ridge_mask(conn):
    top = set()
    for y in range(16):
        for x in range(16):
            core = X0 <= x <= X1 and T0 <= y <= T1
            e = "E" in conn and x > X1 and T0 <= y <= T1
            w = "W" in conn and x < X0 and T0 <= y <= T1
            n = "N" in conn and y < T0 and X0 <= x <= X1
            s = "S" in conn and y > T1 and X0 <= x <= X1
            if core or e or w or n or s:
                top.add((x, y))
    return top


def ridge_piece(conn, floor, seed):
    """a 16 x 16 RGBA piece: the ridge's rough top seen from above, its face below, outlined, shadow on the floor.
    v2: the cave wall's own darker rock (no longer sandy on the grey flagstones), and a taller face"""
    global T1, FH
    T1, FH = (9, 5) if ROUND == "v1" else (8, 6)
    k = 0 if ROUND == "v1" else 1                          # v2 shifts the whole ramp a step darker
    rnd = random.Random(seed)
    t = floor.copy()
    top = ridge_mask(conn)
    # roughen the outer edges a pixel, away from joins
    for (x, y) in list(top):
        edge = [(dx, dy) for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)) if (x + dx, y + dy) not in top and 0 <= x + dx < 16 and 0 <= y + dy < 16]
        if edge and rnd.random() < .25 and 1 < x < 14:
            top.discard((x, y))
    face = set()
    for (x, y) in top:
        if (x, y + 1) not in top and y + 1 < 16 and not ("S" in conn and X0 <= x <= X1):
            for d in range(1, FH + 1):
                if y + d < 16:
                    face.add((x, y + d))
    RIDGE_ROCK[seed] = top | face                          # the installer puts these in the top layer, the floor below
    px = t.load()
    # floor shadow along the foot and up the right side, inside the cell
    for (x, y) in face | top:
        for sx, sy in ((x, y + 1), (x + 1, y), (x + 1, y + 1)):
            if 0 <= sx < 16 and 0 <= sy < 16 and (sx, sy) not in face | top:
                c = px[sx, sy][:3]
                px[sx, sy] = SHADE.get(c, c) + (255,)
    for (x, y) in top:
        c = R[1 + k]
        if (x - 1, y) not in top and x > 0 or (x, y - 1) not in top and y > 0:
            c = R[0 + k]                                   # lit rim, top and left
        if (x + 1, y) not in top and x < 15:
            c = R[3 + k]
        px[x, y] = c + (255,)
    for _ in range(3):                                     # a few cracks on the top
        x, y = rnd.randint(X0 + 2, X1 - 2), rnd.randint(T0 + 2, T1 - 1)
        for _ in range(rnd.randint(2, 4)):
            if (x, y) in top and px[x, y][:3] == R[1 + k]:
                px[x, y] = R[2 + k] + (255,)
            x += rnd.choice((-1, 0, 1)); y += rnd.choice((0, 1))
    for (x, y) in face:
        lit = (x - 1, y) not in face and (x - 1, y) not in top
        c = R[3] if lit or (x + y) % 5 == 0 and x < 8 else R[4]
        if (x, y + 1) not in face or (x + 1, y) not in face and (x + 1, y) not in top:
            c = R[5]                                       # the foot and the right edge
        px[x, y] = c + (255,)
    return t


FILL = -1             # the dark above the walls, drawn black
RIDGE_ROCK = {}
RIDGE_IDS = range(0x260, 0x275)


def ridge_shapes():
    """the joined shape of every wall piece the squares use, checked consistent"""
    shapes = {}
    for s in range(1, 17):
        w, h, g = layout("LAYOUT_BATTLE_PYRAMID_SQUARE%02d" % s)
        wall = lambda x, y: 0 <= x < w and 0 <= y < h and (g[y * w + x] & 1023) in RIDGE_IDS
        for y in range(h):
            for x in range(w):
                n = g[y * w + x] & 1023
                if n in RIDGE_IDS:
                    conn = "".join(d for d, dx, dy in (("N", 0, -1), ("S", 0, 1), ("E", 1, 0), ("W", -1, 0)) if wall(x + dx, y + dy))
                    if shapes.setdefault(n, conn) != conn:
                        print("piece %x joins %s and %s" % (n, shapes[n], conn))
    return shapes


# ------------------------------------------------------------------ the lobby (15 x 18): every event cell and walk kept


def lobby(look):
    w, h, g = layout("LAYOUT_BATTLE_FRONTIER_BATTLE_PYRAMID_LOBBY")
    rm = Room(w, h, look)
    for y in range(h):
        for x in range(w):
            rm.c(x, y, FILL)
    # floors: the upper hall (rows 4-9 at the sides, 4-7 in the middle) and the lower hall (13-16), flagstones
    for y in range(4, 17):
        for x in range(1, 14):
            if y <= 7 or y >= 13 or x <= 2 or x >= 12 or 6 <= x <= 8:
                rm.p(x, y, 0x20B)
    # back wall, two rows, with its corners; side walls; bottom wall with the way out
    for x in range(1, 14):
        rm.c(x, 2, 0x2F9); rm.c(x, 3, 0x2F9)
    for y in range(2, 17):
        rm.c(0, y, 0x2F2); rm.c(14, y, 0x2F0)
    rm.c(0, 1, 0x2EB); rm.c(14, 1, 0x2EC)
    for x in range(0, 15):
        rm.c(x, 17, 0x2E9)
    rm.c(0, 17, 0x2F3); rm.c(14, 17, 0x2F3)
    rm.c(6, 17, 0x2E5); rm.c(7, 17, 0x2E6); rm.c(8, 17, 0x2E7)
    # the upper hall's front: rock faces either side of the stairs, the sides' faces behind the board and the machine
    for x in list(range(3, 6)) + list(range(9, 12)):
        rm.p(x, 8, 0x21C); rm.p(x, 9, 0x21D)           # the Pyramid's parapet along the upper hall's edge, as before
        for y in (10, 11, 12):
            rm.c(x, y, 0x2F9)
    for x in (1, 2, 12, 13):
        rm.c(x, 10, 0x2F9); rm.c(x, 11, 0x2F9)
    # the stairs up, the Pyramid's own
    for y in range(8, 13):
        rm.p(6, y, 0x223); rm.p(7, y, 0x224); rm.p(8, y, 0x225)
    # fire grates where the braziers were, and the attendant's rug
    rm.p(4, 5, 0x216); rm.p(10, 5, 0x216)
    for x, n in ((6, 0x2C0), (7, 0x2C1), (8, 0x2C2)):
        rm.p(x, 13, n)
    # the board, the results PC and the machine stand in front of the rock: only their top layers
    for x, n in ((1, 0x2D3), (2, 0x2D4)):
        rm.p(x, 12, 0x20B); rm.p(x, 12, n, (1,))
    for x, n in ((1, 0x2DB), (2, 0x2DC)):
        rm.p(x, 13, n, (1,))
    rm.p(5, 12, 0x2D0, (1,)); rm.p(5, 13, 0x2D8, (1,))
    rm.p(13, 12, 0x226, (1,)); rm.p(13, 13, 0x22E, (1,)); rm.p(13, 11, 0x21E, (1,))
    # sconces: four on the back wall, one on each face beside the stairs
    for x in (2, 4, 10, 12):
        sconce(rm, x, 3)
    for x in (4, 10):
        sconce(rm, x, 11)
    # the way down: the outside's arch in the back wall, its foot on the panel's row
    arch(rm, 7, 4 * 16 + 4)
    return rm


# ------------------------------------------------------------------ a floor
def floor_cells(seed=4, offsets=(7, 8, 9, 10, 11, 12, 13, 14)):
    rnd = random.Random(seed)
    squares = [rnd.choice(offsets) for _ in range(16)]
    exit_sq, entry_sq = rnd.randrange(16), rnd.randrange(16)
    if entry_sq == exit_sq:
        entry_sq = (entry_sq + 1) % 16
    cells, start = {}, None
    for i, o in enumerate(squares):
        w, h, g = layout("LAYOUT_BATTLE_PYRAMID_SQUARE%02d" % (o + 1))
        for y in range(8):
            for x in range(8):
                n = g[y * 8 + x] & 1023
                X, Y = i % 4 * 8 + x, i // 4 * 8 + y
                if n == 0x28E and i != exit_sq:
                    n = 0x28D
                    if i == entry_sq:
                        start = (X, Y)
                cells[X, Y] = n
    return cells, start


def floor_before(cells):
    im = Image.new("RGB", (32 * 16, 32 * 16))
    for (x, y), n in cells.items():
        im.paste(meta(PYR, n).convert("RGB"), (x * 16, y * 16))
    return im


CAVE_FLOOR = 0x2F5
FLOOR = 0x28D          # the Pyramid's grey flagstones: the floors keep them
EXIT_DOWN = 0x23F      # the cave's hole with a ladder going down, lifted off its cave floor onto the flagstones


def exit_down():
    flr = meta(PYR, FLOOR)
    hole = meta(CAVE, EXIT_DOWN)
    t = flr.copy()
    ground = {(148, 106, 90), (115, 74, 57), (172, 139, 106)}
    HOLE.clear()
    for y in range(1, 15):
        for x in range(1, 15):
            c = hole.getpixel((x, y))
            if c[:3] not in ground:
                t.putpixel((x, y), c)
                HOLE.add((x, y))
    return t


HOLE = set()


def floor_after(cells, shapes):
    flr = meta(PYR, FLOOR)
    pieces = {n: ridge_piece(conn, flr, n) for n, conn in shapes.items()}
    im = Image.new("RGBA", (32 * 16, 32 * 16))
    for (x, y), n in cells.items():
        t = pieces.get(n) or (exit_down() if n == 0x28E else flr)
        im.paste(t, (x * 16, y * 16), t)
    return im.convert("RGB"), pieces


def dark(im, cx, cy, r=32):
    """the floors' darkness: black outside a circle round the player (the starting light)"""
    out = im.copy()
    px = out.load()
    for y in range(out.height):
        for x in range(out.width):
            if math.hypot(x - cx, y - cy) > r:
                px[x, y] = (0, 0, 0)
    return out


LAVA_IDS = (0x2BD, 0x21C, 0x333)   # gTileset_Lavaridge: still lava, and two bubbling


def lava_light(rm, lava):
    """v2: the lava lights the rock walls round it, warm and strongest at their foot"""
    g = {**GLOW, **WALL6}
    hot = {(x * 16 + i, y * 16 + j) for x, y in lava for i in range(16) for j in range(16)}
    for y in range(rm.im.height):
        for x in range(rm.im.width):
            if (x, y) in hot:
                continue
            d = min((abs(x - hx) + abs(y - hy) for hx, hy in ((x, y + 1), (x, y + 3), (x, y + 6), (x + 1, y), (x + 3, y), (x - 1, y), (x - 3, y), (x + 6, y), (x - 6, y)) if (hx, hy) in hot), default=99)
            c = rm.get(x, y)
            if d <= 6 and c in g:
                rm.put(x, y, g[c] if d > 2 or g[c] not in g else g[g[c]])


def lava_lips(rm, stone, lava):
    """the flagstones' edge seen over the lava: a 3 px face on the south, a dark rim at the sides, the lava glowing at the foot"""
    for x, y in stone:
        if (x, y + 1) in lava:
            for i in range(16):
                X, Y = x * 16 + i, (y + 1) * 16
                rm.put(X, Y, FLAG[2]); rm.put(X, Y + 1, FLAG[2]); rm.put(X, Y + 2, FLAG[3]); rm.put(X, Y + 3, (246, 148, 0))
        for dx in (1, -1):
            if (x + dx, y) in lava:
                X = x * 16 + (16 if dx > 0 else -1)
                for j in range(16):
                    rm.put(X, y * 16 + j, FLAG[3]); rm.put(X + dx, y * 16 + j, (246, 148, 0))


# ------------------------------------------------------------------ floor 30: the chamber at the bottom (34 x 23)
def deepest(look):
    W, H = 34, 23
    rm = Room(W, H, look)
    for y in range(H):
        for x in range(W):
            rm.c(x, y, FILL)
    L, Rt, TOP, BOT = 6, 28, 4, 20          # inside the walls: a lava pool
    lava_cells = [(x, y) for y in range(TOP, BOT + 1) for x in range(L, Rt + 1)]
    rnd = random.Random(30)
    for x, y in lava_cells:                 # Lavaridge's lava: mostly still, some cells bubbling (both animated in the game)
        n = rnd.choices(LAVA_IDS, (14, 3, 3))[0]
        t = meta(LAVARIDGE, n)
        rm.im.paste(t, (x * 16, y * 16), t)
        rm.lava[x, y] = n
    for x in range(L, Rt + 1):
        rm.c(x, 2, 0x2F9); rm.c(x, 3, 0x2F9)
    rm.c(L - 1, 1, 0x2EB); rm.c(Rt + 1, 1, 0x2EC)
    for x in range(L, Rt + 1):
        rm.c(x, 1, FILL)
    for y in range(2, BOT + 1):
        rm.c(L - 2, y, 0x2F2); rm.c(L - 1, y, 0x2F2); rm.c(Rt + 1, y, 0x2F0); rm.c(Rt + 2, y, 0x2F0)
    rm.c(L - 2, 1, 0x2EB); rm.c(Rt + 2, 1, 0x2EC)
    for x in range(L - 2, Rt + 3):
        rm.c(x, BOT + 1, 0x2E9); rm.c(x, BOT + 2, 0x2F1)
    for x in (L - 2, L - 1, Rt + 1, Rt + 2):
        rm.c(x, BOT + 1, 0x2F3)
    stone = set()
    # the dais: flagstones, its front a row of stairs-and-walls, the Master on the top step at (17, 7)
    for y in range(4, 8):
        for x in range(12, 23):
            rm.p(x, y, 0x20B); stone.add((x, y))
    for x in range(12, 23):
        rm.p(x, 7, 0x21C)
    rm.p(16, 7, 0x223); rm.p(17, 7, 0x224); rm.p(18, 7, 0x225)
    # the causeway up from where the player arrives (17, 17), fire grates down both edges
    for y in range(8, BOT + 1):
        for x in range(14, 21):
            rm.p(x, y, 0x20B); stone.add((x, y))
    for y in (10, 13, 16, 19):
        rm.p(14, y, 0x216); rm.p(20, y, 0x216)
    rm.p(13, 5, 0x216); rm.p(21, 5, 0x216)
    lava_lips(rm, stone, set(lava_cells) - stone)
    if ROUND == "v2":
        lava_light(rm, set(lava_cells) - stone)
    # sconces along the back wall, the outside's arch behind the Master, and sconces down both sides' faces
    for x in (7, 10, 13, 21, 24, 27):
        sconce(rm, x, 3)
    for y in (7, 11, 15, 19):
        side_sconce(rm, L - 1, y, True); side_sconce(rm, Rt + 1, y, False)
    arch(rm, 17, 4 * 16 + 2)
    return rm


# ------------------------------------------------------------------ people, labels, sheets
def sprite(path, frame=0, w=16, h=32):
    sp = Image.open(path)
    fr = sp.crop((frame * w, 0, frame * w + w, h)).convert("RGBA")
    src, q = sp.crop((frame * w, 0, frame * w + w, h)).load(), fr.load()
    for j in range(h):
        for i in range(w):
            if src[i, j] == 0:
                q[i, j] = (0, 0, 0, 0)
    return fr


BRENDAN_N = sprite("graphics/object_events/pics/people/brendan/walking.png", 1)
HIKER = sprite("graphics/object_events/pics/people/hiker.png", 0)


def stand(im, spr, x, y):
    im.paste(spr, (x * 16, y * 16 - 16), spr)
    return im


def label(im, text, scale=2):
    big = im.resize((im.width * scale, im.height * scale), Image.NEAREST)
    out = Image.new("RGB", (big.width, big.height + 22), (24, 22, 34))
    out.paste(big, (0, 22))
    ImageDraw.Draw(out).text((6, 5), text, fill=(240, 236, 220))
    return out


def side_by_side(*ims, gap=12):
    w = sum(i.width for i in ims) + gap * (len(ims) - 1)
    h = max(i.height for i in ims)
    out = Image.new("RGB", (w, h), (24, 22, 34))
    x = 0
    for i in ims:
        out.paste(i, (x, 0))
        x += i.width + gap
    return out


def budget(rooms, pieces):
    """what installing it costs gTileset_BattlePyramid: new 8x8 tiles (flips merged), new metatiles, and the palettes the
    new tiles need (each tile in one palette of 15 colours: a tile that can't be is a clash)"""
    pyr_pals = [[tuple(c) for c in PYR.pal(i)] for i in (6, 7, 8)]
    cells, tiles = {}, {}
    def add(img):
        key = img.tobytes()
        if key in cells:
            return
        cells[key] = img
        for ty in (0, 8):
            for tx in (0, 8):
                t = img.crop((tx, ty, tx + 8, ty + 8))
                vs = [t, t.transpose(Image.FLIP_LEFT_RIGHT), t.transpose(Image.FLIP_TOP_BOTTOM), t.transpose(Image.ROTATE_180)]
                k = min(v.tobytes() for v in vs)
                tiles[k] = set(t.get_flattened_data())
    for rm in rooms:
        im = rm.im.convert("RGB")
        for y in range(rm.h):
            for x in range(rm.w):
                if (x, y) in rm.bottoms:
                    add(rm.bottoms[x, y])
                elif (x, y) not in rm.reuse:
                    add(im.crop((x * 16, y * 16, x * 16 + 16, y * 16 + 16)))
    for t in pieces:
        add(t.convert("RGB"))
    pals, clash, old = [], 0, 0
    for cols in sorted(tiles.values(), key=len, reverse=True):
        if any(cols <= set(pp) for pp in pyr_pals):
            old += 1
            continue
        if len(cols) > 15:
            clash += 1
            continue
        best = min((p for p in pals if len(p | cols) <= 15), key=lambda p: len(p | cols), default=None)
        if best is None:
            pals.append(set(cols))
        else:
            best |= cols
    from collections import Counter
    use = Counter(c for cols in tiles.values() for c in cols)
    return {"metatiles": len(cells), "tiles": len(tiles), "in old palettes": old, "new palettes": len(pals),
            "palette sizes": [len(p) for p in pals], "clashes": clash, "colours": len(use), "by use": use.most_common()}


def sheets(rnd):
    """every picture of one round; returns the rooms and pieces for the budget"""
    global ROUND
    ROUND = rnd
    STONE.clear(); STONE.update(STONE_V2 if rnd == "v2" else STONE_V1)
    v = rnd + "_"
    w, h, g = layout("LAYOUT_BATTLE_FRONTIER_BATTLE_PYRAMID_LOBBY")
    lob = lobby("A")
    shapes = ridge_shapes()
    cells, start = floor_cells()
    a, pieces = floor_after(cells, shapes)
    deep = deepest("A")
    return lob, a, start, pieces, deep, shapes


def main():
    os.makedirs(OUT, exist_ok=True)
    ppl = lambda im, a, b: stand(stand(im.copy(), HIKER, *a), BRENDAN_N, *b).convert("RGB")
    r1 = sheets("v1")
    r2 = sheets("v2")
    # lobby: before, V1, V2
    w, h, g = layout("LAYOUT_BATTLE_FRONTIER_BATTLE_PYRAMID_LOBBY")
    before = render(w, h, g, PYR).convert("RGBA")
    side_by_side(label(ppl(before, (7, 12), (7, 14)), "BEFORE"), label(ppl(r1[0].im, (7, 12), (7, 14)), "V1 (look A)"),
                 label(ppl(r2[0].im, (7, 12), (7, 14)), "V2: second pass")).save(OUT + "v2_lobby.png")
    # floor: V1 and V2 of the same floor, and the squares in V2
    sx, sy = r2[2]
    cx0, cy0 = min(max(0, sx * 16 - 112), 512 - 240), min(max(0, sy * 16 - 72), 512 - 160)
    crop = lambda im: im.crop((cx0, cy0, cx0 + 240, cy0 + 160))
    f1 = stand(r1[1].convert("RGBA"), BRENDAN_N, sx, sy).convert("RGB")
    f2 = stand(r2[1].convert("RGBA"), BRENDAN_N, sx, sy).convert("RGB")
    side_by_side(label(crop(f1), "V1, lit (a screen's worth)", 3), label(crop(f2), "V2: darker rock ridges, taller faces", 3)).save(OUT + "v2_floor.png")
    sq = Image.new("RGB", (4 * 136, 4 * 136), (24, 22, 34))
    flr = meta(PYR, FLOOR)
    shapes, pieces = r2[5], r2[3]
    for s in range(16):
        w, h, g = layout("LAYOUT_BATTLE_PYRAMID_SQUARE%02d" % (s + 1))
        t = Image.new("RGBA", (128, 128))
        for i, v in enumerate(g):
            n = v & 1023
            p = pieces.get(n) or (exit_down() if n == 0x28E else flr)
            t.paste(p, (i % 8 * 16, i // 8 * 16), p)
        sq.paste(t.convert("RGB"), (s % 4 * 136, s // 4 * 136))
    label(sq, "V2: the 16 squares every floor is built from").save(OUT + "v2_squares.png")
    # floor 30
    w, h, g = layout("LAYOUT_BATTLE_FRONTIER_BATTLE_PYRAMID_TOP")
    side_by_side(label(ppl(r1[4].im, (17, 7), (17, 9)), "V1 (look A)"), label(ppl(r2[4].im, (17, 7), (17, 9)), "V2: second pass")).save(OUT + "v2_deepest.png")
    b = budget([r2[0], r2[4]], list(r2[3].values()) + [exit_down()])
    print("V2 budget:", b)
    return b


if __name__ == "__main__":
    main()
