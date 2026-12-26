"""G15 mockup, a SUGGESTION (the owner asked for a path up the volcano to a dungeon, 26 Dec; neither the plan nor the cards name one):
Ashfall Cave, inside Mirage Forest's volcano. Fossil Pokemon live in it, among the ash that kept them (the cards put Fossil Pokemon in
Mirage Forest), and at its end is an old dig with a fossil for Eight Island's Lab.

The cave is General + its own copy of gTileset_Cave, drawn with dev_scripts/tiksi/cavern.py like the other caves, in the brown rock
with gTileset_Cave's own lava. Lava edges are the water edges' rims over the lava's bottom layer (no new tiles); the only new piece is
a boulder sunk in the lava.

The puzzle: two rivers of lava cross the cave. Push a boulder (Strength) into the lava and it sinks, leaving its top as a stepping
stone. The near river is one square wide; the far one is two, so it takes two boulders in one line. Push one wrong and it is stuck;
walk out and back in and everything is as it was. The nudge (a Hiker at the door): "Every boulder has one place it belongs."

B1F, the deep chamber (the owner asked for Heatran there, 26 Dec): a hole in the dig drops to a lake of lava, and an island with two
great footprints. The owner (26 Dec): the Magma Stone is found on Mt. Drake B1F, where Heatran stands today; bring it to the footprints
and Heatran rises (Lv 75, the owner's pick, as Merapura and Deoxys's Normal Form). Caught once (FLAG_CAUGHT_HEATRAN, carried over); beaten or run from, it rises again the next time.

usage: .venv/bin/python -B dev_scripts/g15_holon/mockups/volcano.py [check]
"""
import os, sys
from collections import deque
from PIL import Image
import kit as K
sys.path.insert(0, os.path.join(K.ROOT, 'dev_scripts', 'tiksi'))
import cavern as C                                                         # noqa: E402
from art import Pix, ell                                                   # noqa: E402

NAME = 'Ashfall Cave'
ROWS = '''
################
################
#####......#####
#####......#####
#####~~~~~~#####
####.#......####
####......#.####
####..#....#####
#####~~~~~~#####
#####.......####
####........####
####..#.....####
######...#######
######...#######
################
################'''.strip().split('\n')
BOULDERS = [(10, 10), (5, 6)]                                              # one in the first room, one past the near river
ENTRANCE = (7, 13)                                                         # the way in from the volcano, at the foot
GOAL_ROW = 3                                                               # the dig: rows 2-3
FOSSIL = (10, 3)
D4 = ((1, 0), (-1, 0), (0, 1), (0, -1))
# gTileset_Cave's brown rock round lava: the water edges' rims (their top layers) over the lava's bottom layer
LAVA_FLAT, LAVA_BOTTOM = 0x35F, 0x360


# palette 06's free slots (8-14 are used by no cave tile) take the Strength boulder's own colours (npc_1's 11-13) and the glow
BOULDER_PALS = {6: {12: (180, 164, 98), 13: (123, 115, 65), 14: (57, 57, 24), 9: (246, 148, 0), 8: (248, 216, 96)}}
_B = {11: 12, 12: 13, 13: 14}                                              # the sprite's light, mid and dark (its 15, the shadow, is left out)


def boulder_rows():
    """graphics/object_events/pics/misc/pushable_boulder.png, as it is in the game: 16 x 16 indices of npc_1"""
    b = Image.open(K.D('graphics', 'object_events', 'pics', 'misc', 'pushable_boulder.png')).load()
    return [[b[x, y] for x in range(16)] for y in range(16)]


def sunk(v, rim=None):
    """the game's own Strength boulder, sunk in the lava with its top showing (palette 06: 12-14 the boulder, 7 and 11 the crust, 9 the
    glow, 8 hot). rim: the river's bank (its top layer, 16 x 16 slots of 06) drawn behind it, so the bank runs on unbroken"""
    p = Pix(16, 16); br = boulder_rows()
    if rim:
        for y in range(16):
            for x in range(16):
                if rim[y][x]: p.px(x, y, rim[y][x])
    dy = 5                                                                 # it sits five pixels lower than on the floor (the owner: 2 px lower than V2 first was)
    if v == 1:                                                             # V1: cut straight across at the lava line
        for y in range(16):
            for x in range(16):
                c = br[y][x]
                if c in _B and y + dy < 12: p.px(x, y + dy, _B[c])
        return p
    import math
    line = lambda x: 10.2 + 2.4 * math.sqrt(max(0, 1 - ((x + .5 - 8) / 7.2) ** 2))     # noqa: E731  the front of the lava line, an arc (3/4 view)
    top = {}
    for y in range(16):
        for x in range(16):
            c = br[y][x]
            if c not in _B or y + dy >= line(x): continue
            k = _B[c]
            if line(x) - (y + dy) < 2.2 and k == 12: k = 13                 # the heat darkens it just above the lava
            p.px(x, y + dy, k); top[x] = y + dy
    for x, y in top.items():
        if y + 1 < 16 and br[min(15, y - dy)][x] in _B:
            p.px(x, y, 14 if (x % 3) else 7)                               # a dark crust where it meets the lava
            p.px(x, y + 1, 9)                                              # the glow along the line
            if 4 <= x <= 11 and x % 2 == 0 and y + 2 < 16: p.px(x, y + 2, 8)
    for x, y in ((2, 14), (3, 14), (12, 15), (13, 14)): p.px(x, y, 11)     # bits of crust drifting off it
    return p


def top_slots(d, m):
    """a cave metatile's top layer as 16 x 16 slots of its palette"""
    o = [[0] * 16 for _ in range(16)]
    for i, e in enumerate(d.metas[m - 512][4:]):
        n = e & 1023
        if not e or n < 512: continue
        t = d.tiles[n - 512]
        for y in range(8):
            for x in range(8):
                c = t[7 - y if e & 2048 else y][7 - x if e & 1024 else x]
                if c: o[(i >> 1) * 8 + y][(i & 1) * 8 + x] = c
    return o


def lava_skin(d):
    """a skin for cavern.Room: brown rock, lava for '~'"""
    sk = dict(C.SKIN['brown'])
    bot = list(d.metas[LAVA_BOTTOM - 512][:4])
    def over(m, name):
        top = list(d.metas[m - 512][4:]); d.metas.append(tuple(bot + top)); d.at.append(0x1000); d.names[name] = 511 + len(d.metas); return d.names[name]
    sk['wet'] = LAVA_FLAT
    sk['ww'], sk['we'] = over(sk['ww'], 'lava_w'), over(sk['we'], 'lava_e')
    sk['wn'] = (0x360, 0x361, 0x362)                                       # the cave's own
    sk['ws'] = tuple(over(m, 'lava_s%d' % i) for i, m in enumerate(sk['ws']))
    C.SKIN['lava'] = sk; C.EXITS['lava'] = C.EXITS['brown']                # its way out is the brown rock's
    return sk


def void(room, ids):
    """rock with no edge showing is the black of the cave's own fill (gTileset_Cave 0x200, as vanilla's caves), so a room reads as a
    winding cave, not a box. A pocket of it under 4 squares inside a lump of rock keeps the rock's top instead"""
    inner = {(x, y) for y in range(room.h) for x in range(room.w) if room.ch(x, y) == '#' and room.shape(x, y) is None}
    seen = set()
    for p in inner:
        if p in seen: continue
        grp, q = {p}, [p]
        while q:
            x, y = q.pop()
            for dx, dy in D4:
                n = (x + dx, y + dy)
                if n in inner and n not in grp: grp.add(n); q.append(n)
        seen |= grp
        if len(grp) < 4: continue
        for x, y in grp: ids[y][x] = VOID


VOID = 0x200


def lava_room(rows, v=2, filled=(), seed=6, d=None):
    """a floor of Ashfall Cave: rock, floor, and '~' lava lying level with the floor in gTileset_Cave's own banks; filled: lava squares
    a boulder has sunk into"""
    d = d or C.Derived(pals=BOULDER_PALS)
    sk = lava_skin(d)
    # the lava lies level with the floor, as in Magma Hideout (sunk to the floor's height, so no bank stands between it and you)
    room = C.Room('\n'.join(r.replace('~', '.') for r in rows), sk, seed=seed); room.scatter = 1
    ids, col = room.cells()
    # each river: the lava's upper bank on its squares (0x365-0x367) and its lower bank on the floor's squares below it (0x360-0x362)
    lava = lambda x, y: 0 <= y < len(rows) and 0 <= x < len(rows[0]) and rows[y][x] == '~'     # noqa: E731
    for y, r in enumerate(rows):
        for x, c in enumerate(r):
            if c != '~': continue
            i = 0 if not lava(x - 1, y) else 2 if not lava(x + 1, y) else 1
            ids[y][x] = (0x365, 0x366, 0x367)[i]; col[y][x] = (1, 0)
            if rows[y + 1][x] != '#' and not lava(x, y + 1): ids[y + 1][x] = (0x360, 0x361, 0x362)[i]
    void(room, ids)
    k = {i: d.add('sunk%d' % i, LAVA_FLAT, sunk(v, top_slots(d, (0x365, 0x366, 0x367)[i])).rows(), 6) if 'sunk%d' % i not in d.names else d.names['sunk%d' % i]
         for i in range(3)}
    for x, y in filled:
        i = 0 if not lava(x - 1, y) else 2 if not lava(x + 1, y) else 1
        ids[y][x] = k[i]; col[y][x] = (0, 3)
    return ids, col, d, room, sk


def build(v=2, state='start', filled=()):
    """B3F, the two-boulder floor (round 3's room)"""
    ids, col, d, room, sk = lava_room(ROWS, v, filled)
    ids[ENTRANCE[1]][ENTRANCE[0]] = sk['up']                              # the ladder up to B2F
    ids[DOWN_AT[1]][DOWN_AT[0]] = sk['down']                              # the hole down to Heatran's chamber
    return ids, col, d, room


# ---------------------------------------------------------------- the floors (the owner, 26 Dec: several floors, bigger winding rooms mixed in, black round them)
import math, random                                                        # noqa: E402


def carve(w, h, pts, seed=1, wob=0.6):
    """a winding cave: tunnels along pts [(x, y, r)], each a little ragged; rock bands too thin to draw (under 3 tall, under 2 wide) are opened"""
    R = random.Random(seed); g = [['#'] * w for _ in range(h)]
    for (x0, y0, r0), (x1, y1, r1) in zip(pts, pts[1:]):
        n = int(math.hypot(x1 - x0, y1 - y0) * 3) + 1
        for i in range(n + 1):
            t = i / n; cx, cy, r = x0 + (x1 - x0) * t, y0 + (y1 - y0) * t, r0 + (r1 - r0) * t
            r += R.uniform(-wob, wob)
            for y in range(max(3, int(cy - r - 1)), min(h - 2, int(cy + r + 2))):
                for x in range(max(2, int(cx - r - 1)), min(w - 2, int(cx + r + 2))):
                    if ((x - cx) / r) ** 2 + ((y - cy) / (r * .85)) ** 2 <= 1: g[y][x] = '.'
    for _ in range(6):
        for x in range(w):
            y = 0
            while y < h:
                if g[y][x] != '#': y += 1; continue
                y2 = y
                while y2 < h and g[y2][x] == '#': y2 += 1
                if y > 0 and y2 < h and y2 - y < 3:
                    for k in range(y, y2): g[k][x] = '.'
                y = y2
        for y in range(h):
            x = 0
            while x < w:
                if g[y][x] != '#': x += 1; continue
                x2 = x
                while x2 < w and g[y][x2] == '#': x2 += 1
                if x > 0 and x2 < w and x2 - x < 2:
                    for k in range(x, x2): g[y][k] = '.'
                x = x2
    return g


def joined(*gs): return [''.join('.' if any(g[y][x] == '.' for g in gs) else '#' for x in range(len(gs[0][0]))) for y in range(len(gs[0]))]


def put(rows, cells, ch):
    g = [list(r) for r in rows]
    for x, y in cells: g[y][x] = ch
    return [''.join(r) for r in g]


# 1F: the volcano's mouth. A long winding cave round a pillar of rock, a pocket with an item, the ladder down at the far end
F1 = joined(carve(40, 30, [(12, 26, 1.6), (12, 21, 2.2), (7, 16, 3.2), (9, 10, 2.6), (16, 7, 2), (22, 9, 1.8), (24, 15, 2.6), (30, 18, 2.2), (33, 12, 2.8),
                            (31, 6, 2.4)], seed=3),
            carve(40, 30, [(24, 15, 2), (20, 21, 2.4), (26, 25, 1.8), (32, 24, 2.6)], seed=5))
F1 = put(F1, [(11, 25), (12, 25), (13, 25), (11, 26), (12, 26), (13, 26)], '.')
F1 = put(F1, [(x, 27) for x in range(10, 15)], '#')
F1_IN, F1_DOWN, F1_ITEM = (12, 26), (31, 5), (33, 24)
F1_PEOPLE = [(13, 23, 'hiker'), (9, 11, 'black_belt'), (28, 17, 'camper')]
# B1F: the first boulder. One river; the far bank opens at one square, so the boulder has to be worked round to it
B1F = """
####################
####################
####################
########...#########
#####...#.##..######
#####~~~~~~~~~######
####...........#####
####.#....#....#####
###.......#..#..####
###..#.........#####
####......#....#####
#####.........######
######...#...#######
#######.....########
########...#########
########...#########
####################
####################""".strip().split('\n')
B1F_BOULDERS, B1F_UP, B1F_DOWN, B1F_GOAL = [(10, 12)], (9, 15), (9, 3), 3
# B2F: a bigger winding cave, lava pools in its bends, Trainers, the ladder on down
B2 = joined(carve(44, 32, [(6, 6, 1.8), (10, 9, 2.6), (18, 8, 3), (26, 11, 2.4), (30, 17, 3.2), (24, 22, 2.6), (14, 21, 2.8), (9, 26, 2.2), (17, 28, 1.8),
                           (28, 27, 2.4), (37, 24, 2.6), (38, 16, 2), (36, 9, 2.4)], seed=11),
            carve(44, 32, [(18, 8, 2), (21, 3.6, 1.4)], seed=12))
B2F = put(B2, [(x, y) for x in range(15, 21) for y in (9,)] + [(x, y) for x in range(27, 33) for y in (18,)] + [(x, y) for x in range(9, 15) for y in (22,)], '~')
B2F_UP, B2F_DOWN, B2F_ITEM = (6, 6), (36, 8), (21, 4)
B2F_PEOPLE = [(18, 12, 'black_belt'), (31, 22, 'hiker'), (12, 26, 'picnicker')]
FLOORS = [('1F', 'the mouth: a long winding cave'), ('B1F', 'the first boulder'), ('B2F', 'a bigger winding cave, lava in its bends'),
          ('B3F', 'two boulders, two rivers (round 3\'s room)'), ('B4F', 'Heatran\'s chamber')]


def floor(name, v=2, filled=None):
    """-> ids, col, d, room, people, (way in, way on)"""
    if name == '1F':
        ids, col, d, room, sk = lava_room(F1, v, seed=3)
        room.mat(*F1_IN); ids, col = _remat(room, ids, col, d)
        ids[F1_DOWN[1]][F1_DOWN[0]] = sk['down']
        return ids, col, d, room, F1_PEOPLE + [(F1_ITEM[0], F1_ITEM[1], 'ball')], (F1_IN, F1_DOWN)
    if name == 'B1F':
        ids, col, d, room, sk = lava_room(B1F, v, filled or ())
        ids[B1F_UP[1]][B1F_UP[0]] = sk['up']; ids[B1F_DOWN[1]][B1F_DOWN[0]] = sk['down']
        return ids, col, d, room, ([] if filled else [(x, y, 'boulder') for x, y in B1F_BOULDERS]), (B1F_UP, B1F_DOWN)
    if name == 'B2F':
        ids, col, d, room, sk = lava_room(B2F, v, seed=11)
        ids[B2F_UP[1]][B2F_UP[0]] = sk['up']; ids[B2F_DOWN[1]][B2F_DOWN[0]] = sk['down']
        return ids, col, d, room, B2F_PEOPLE + [(B2F_ITEM[0], B2F_ITEM[1], 'ball')], (B2F_UP, B2F_DOWN)
    if name == 'B3F':
        ids, col, d, room = build(v, filled=filled or ())
        return ids, col, d, room, ([] if filled else [(x, y, 'boulder') for x, y in BOULDERS]) + [(FOSSIL[0], FOSSIL[1], 'ball')], (ENTRANCE, DOWN_AT)
    ids, col, d, room = deep(v)
    return ids, col, d, room, [], (UP_AT, None)


def _remat(room, ids, col, d):
    """room.mat() after cells(): redo the cells, keeping the black fill"""
    ids2, col2 = room.cells(); void(room, ids2)
    for y in range(room.h):
        for x in range(room.w):
            if room.rows[y][x] == '~' or ids[y][x] in (0x360, 0x361, 0x362, 0x365, 0x366, 0x367): ids2[y][x] = ids[y][x]; col2[y][x] = col[y][x]
    return ids2, col2


def tileset(v=2):
    """the one copy of gTileset_Cave all five floors share, with every piece they add (the sunk boulders, the footprints)"""
    ids, col, d, room, sk = lava_room(ROWS, v, filled=[(5, 8)])
    d.add('footprints', sk['floor'], footprints(v).rows(), 6)
    return d


def floor_walk(name):
    """from the way in: the way on (and every item and person's square beside them) can be walked to, with no puzzle in the way"""
    ids, col, d, room, people, (a, b) = floor(name)
    seen = room.reach(col, a)
    near = lambda p: any((p[0] + dx, p[1] + dy) in seen for dx, dy in D4)          # noqa: E731
    return (b is None or b in seen or near(b)), all(near((x, y)) or (x, y) in seen for x, y, _ in people if _ != 'boulder'), len(seen)


# ---------------------------------------------------------------- the deep chamber, B1F: Heatran (the owner, 26 Dec)
# Down a hole in the dig (DOWN_AT on 1F), you come up a ladder at the chamber's foot. A ring of rock round a lake of lava, sunk
# below the floor as gTileset_Cave's water is; a causeway runs out to the island where Heatran stands.
DEEP = '''
####################
####################
####################
####~~~~~~~~~~~~####
###~~~~......~~~~###
###~~~~......~~~~###
###~~~~......~~~~###
###~~~~~....~~~~~###
###~~~~~....~~~~~###
###~~~~~....~~~~~###
###.............,###
###,,...........,###
###.....,,.......###
#######......#######
#######......#######
####################
####################'''.strip().split('\n')
DOWN_AT = (5, 3)                                                           # on 1F, in the dig
UP_AT = (9, 13)                                                            # on B1F, where you arrive
HEATRAN_AT = (9, 5)                                                        # the footprints; faced from (9, 6)
HEATRAN_LEVEL = 75                                                         # the owner, 26 Dec: as Merapura and Deoxys's Normal Form
# the Magma Stone (the owner, 26 Dec): found on Mt. Drake B1F where Heatran stands today; held at the footprints, it wakes Heatran
STONE_ITEM = ('ITEM_MAGMA_STONE', 740, 'was Key to Room 2, which nothing gives')
DRAKE_STONE_AT = (19, 4)
FOOTPRINT_TEXT = "Two huge footprints, sunk deep in the rock. They're cold, as if they were waiting for something hot."
BAG_TEXT_OWNER = 'Magma remains sealed inside this warm stone.'
BAG_TEXT = ['Magma remains sealed', 'inside this warm', 'stone.']                    # the owner's (26 Dec), in the Bag's box: 3 lines, 21 letters at most
STONE_TEXT = 'The Magma Stone is burning in your Bag! The footprints start to glow...'


def footprints(v):
    """two great prints sunk in the island's rock, in palette 06 (3 lit, 5-6 shade, 7 dark): the hollow's top lip in shadow, its bottom lip lit"""
    p = Pix(16, 16)
    for cx in (4, 12):
        if v == 1:
            p.d.ellipse((cx - 3, 5, cx + 2, 13), fill=7); continue
        for y in range(16):
            for x in range(16):
                e = ell(cx, 9.5, 3.1, 4.4, x + .5, y + .5)
                if e > 1: continue
                ly = (y + .5 - 9.5) / 4.4
                p.px(x, y, 7 if ly < -.2 else 6 if ly < .45 else 5)
                if e > .62 and ly > .5: p.px(x, y, 3)                    # the far lip, catching the light
        for dx in (-2, 0, 2):                                            # three claws, pressed in ahead of the print
            p.px(int(cx + dx), 3, 7); p.px(int(cx + dx), 4, 7 if dx else 6)
    return p


STONE_PAL = [(0, 0, 0), (56, 32, 32), (88, 48, 40), (128, 72, 56), (168, 104, 80), (216, 88, 24), (248, 144, 32), (248, 208, 88), (248, 248, 184)]


def stone_ow(v):
    """the Magma Stone lying on Mt. Drake's floor: an object 16 x 16 in its own palette (STONE_PAL)"""
    p = Pix(16, 16)
    if v == 1:
        p.d.ellipse((1, 4, 14, 15), fill=1); p.d.ellipse((2, 5, 13, 14), fill=3); p.d.ellipse((6, 8, 9, 11), fill=6)
        return p.rgba(STONE_PAL)
    for y in range(16):
        for x in range(16):
            e = ell(8, 10, 6.8, 5.6, x + .5, y + .5)
            if e > 1: continue
            lx, ly = (x + .5 - 8) / 6.8, (y + .5 - 10) / 5.6
            s_ = lx * .45 + ly * .9
            p.px(x, y, 1 if e > .8 and s_ > .1 else 4 if s_ < -.45 else 3 if s_ < .25 else 2)
    for x, y, c in ((7, 7, 6), (8, 8, 7), (8, 9, 8), (9, 9, 8), (7, 9, 7), (10, 9, 7), (8, 10, 7), (9, 10, 7), (10, 10, 6), (6, 10, 6), (5, 10, 5),
                    (11, 11, 6), (12, 12, 5), (4, 11, 5), (3, 12, 5), (7, 11, 6), (8, 12, 5), (8, 13, 5), (6, 8, 5), (11, 8, 5), (12, 7, 5)):
        p.px(x, y, c)                                                    # the molten heart showing through cracks in the crust
    p.px(4, 7, 4); p.px(5, 6, 4); p.px(6, 6, 4); p.px(3, 8, 4)
    return p.rgba(STONE_PAL)


def stone_icon(v):
    """the Bag's icon: the Meteorite's own icon recoloured, its purple veins glowing (V2 adds a white-hot heart)"""
    im = Image.open(K.D('graphics', 'items', 'icons', 'meteorite.png')); s = im.load()
    ramp = {1: (40, 24, 24), 3: (72, 40, 32), 2: (112, 64, 48), 8: (144, 88, 64), 4: (184, 120, 88), 5: (224, 96, 24), 6: (248, 152, 40), 7: (248, 216, 96)}
    o = Image.new('RGBA', im.size, (0, 0, 0, 0)); q = o.load()
    for y in range(im.height):
        for x in range(im.width):
            if s[x, y]: q[x, y] = ramp[s[x, y]] + (255,)
    if v == 2:
        for x, y in ((11, 9), (12, 9), (11, 10), (12, 8), (10, 13), (11, 13)):
            if s[x, y] in (6, 7): q[x, y] = (248, 248, 184, 255)
    return o


def deep(v=2, state='bare'):
    """state: bare (the footprints, cold), risen (the stone held: Heatran stands on them)"""
    d = C.Derived(pals=BOULDER_PALS)
    sk = lava_skin(d)
    room = C.Room('\n'.join(DEEP), sk, seed=9); room.scatter = 1; room.deadly = 1
    ids, col = room.cells()
    ids[UP_AT[1]][UP_AT[0]] = sk['up']
    void(room, ids)
    hx, hy = HEATRAN_AT
    ids[hy][hx] = d.add('footprints', ids[hy][hx], footprints(v).rows(), 6)
    col[hy][hx] = (1, 0)
    return ids, col, d, room


def deep_walk():
    """from the ladder: the footprints (and Heatran) can be faced from the square below them, and the ladder can always be got back to"""
    ids, col, d, room = deep()
    seen = room.reach(col, UP_AT)
    hx, hy = HEATRAN_AT
    return (hx, hy + 1) in seen, len(seen)


def drake(stone, v=2):
    """Mt. Drake B1F's middle, today (Heatran on the top island) and proposed (the Magma Stone in its place)"""
    pair = K.hr.pair_of('gTileset_General', 'gTileset_DrakeVents')
    im = K.hr.render('MtDrake_B1F', pair=pair, objects=False)[0]
    m, *_ = K.hr.load('MtDrake_B1F')
    gfx = {'OBJ_EVENT_GFX_WOMAN_5': 'woman', 'OBJ_EVENT_GFX_BLACK_BELT': 'black_belt', 'OBJ_EVENT_GFX_EXPERT_F': 'expert_f', 'OBJ_EVENT_GFX_ITEM_BALL': 'ball'}
    for o in m['object_events']:
        if o['graphics_id'] in gfx: K.hr.put(im, K.sprite(gfx[o['graphics_id']]), o['x'], o['y'])
    x, y = DRAKE_STONE_AT
    K.hr.put(im, stone_ow(v) if stone else K.sprite('heatran'), x, y)
    return im.crop((10 * 16, 0, 29 * 16, 16 * 16))


def pic(ids, d, people=()):
    vw = d.view(); h, w = len(ids), len(ids[0]); im = Image.new('RGBA', (w * 16, h * 16), (0, 0, 0, 255))
    for y in range(h):
        for x in range(w): a = vw.img(ids[y][x] & 1023); im.paste(a, (x * 16, y * 16), a)
    for x, y, s in people: K.hr.put(im, K.sprite(s), x, y)
    return im


# ---------------------------------------------------------------- the puzzle's check
def solve(rows, boulders, start, goal_row, limit=2_000_000):
    """breadth first over (where the player can walk, boulders, lava left). -> fewest pushes to reach goal_row, states, states from
    which the way out can't be walked to, the pushes of the shortest solution"""
    H, W = len(rows), len(rows[0])
    lava0 = frozenset((x, y) for y in range(H) for x in range(W) if rows[y][x] == '~')
    def floor(x, y, lava): return 0 <= x < W and 0 <= y < H and rows[y][x] != '#' and (x, y) not in lava
    def region(p, bs, lava):
        seen = {p}; q = [p]
        while q:
            x, y = q.pop()
            for dx, dy in D4:
                n = (x + dx, y + dy)
                if n not in seen and floor(*n, lava) and n not in bs: seen.add(n); q.append(n)
        return seen
    s0 = (min(region(start, frozenset(boulders), lava0)), frozenset(boulders), lava0)
    prev = {s0: None}; q = deque([s0]); best = None; home = set(); back = {}
    while q:
        st = q.popleft(); p, bs, lava = st
        reg = region(p, bs, lava)
        if start in reg: home.add(st)
        if any(c[1] <= goal_row for c in reg):
            if best is None: best = st
            continue
        for (bx, by) in bs:
            for dx, dy in D4:
                if (bx - dx, by - dy) not in reg: continue
                t = (bx + dx, by + dy)
                if not (0 <= t[0] < W and 0 <= t[1] < H) or rows[t[1]][t[0]] == '#' or t in bs or (rows[t[1]][t[0]] == '~' and t not in lava): continue   # a sunk boulder's top won't take another
                nb = set(bs); nb.discard((bx, by)); nl = lava
                if t in lava: nl = lava - {t}
                else: nb.add(t)
                nb = frozenset(nb); s = (min(region((bx, by), nb, nl)), nb, nl)
                back.setdefault(s, []).append(st)
                if s not in prev:
                    prev[s] = (st, (bx, by), (dx, dy)); q.append(s)
                    if len(prev) > limit: return None
    # locked in: states from which no pushing gets you back to the way out (walking out and in again resets the cave, so only
    # those count). Once at the dig you are past the puzzle, and its way back is the stepping stones
    ok, q2 = set(home), list(home)
    while q2:
        c = q2.pop()
        for p_ in back.get(c, ()):
            if p_ not in ok: ok.add(p_); q2.append(p_)
    locked = [k for k in prev if k not in ok and not any(c[1] <= goal_row for c in region(*k[:1], k[1], k[2]))]
    cut = len(locked); solve.locked = locked
    # dead ends: states the dig can't be reached from (walk out and back in to start again)
    win = {k for k in prev if any(c[1] <= goal_row for c in region(*k[:1], k[1], k[2]))}; q3 = list(win)
    while q3:
        c = q3.pop()
        for p_ in back.get(c, ()):
            if p_ not in win: win.add(p_); q3.append(p_)
    solve.dead = len(prev) - len(win)
    way = []; s = best
    while s is not None and prev[s] is not None: way.append(prev[s][1:]); s = prev[s][0]
    return (len(way) if best else None), len(prev), cut, way[::-1]


def trails(way, rows=None):
    """the shortest way's pushes as each boulder's path, and the lava squares it fills"""
    rows = rows or ROWS
    paths, filled = {}, []
    for (bx, by), (dx, dy) in way:
        k = next((k for k, p in paths.items() if p[-1] == (bx, by)), None)
        if k is None: k = (bx, by); paths[k] = [(bx, by)]
        paths[k].append((bx + dx, by + dy))
    for k, p in paths.items():
        if rows[p[-1][1]][p[-1][0]] == '~': filled.append(p[-1])
    return list(paths.values()), filled


def columns():
    """the near river's squares where a stepping stone still lets the second boulder reach the far river"""
    out = []
    for x in range(len(ROWS[0])):
        if ROWS[8][x] != '~': continue
        g = [list(r) for r in ROWS]; g[8][x] = '.'
        r = solve([''.join(q) for q in g], BOULDERS[1:], ENTRANCE, GOAL_ROW)
        if r and r[0]: out.append(x)
    return out


def check():
    r = solve(ROWS, BOULDERS, ENTRANCE, GOAL_ROW)
    print('%s: fewest pushes %s, states %d, states locked in (no way back to the door, even pushing) %d' % (NAME, r[0], r[1], r[2]))
    print('  pushes:', ' '.join('%s%s' % (b, {(0, -1): 'n', (0, 1): 's', (1, 0): 'e', (-1, 0): 'w'}[dd]) for b, dd in r[3]))
    print('  dead ends (walk out and in to start again): %d; near-river squares where a stepping stone still lets you on: %s' % (solve.dead, columns()))
    print('  deep chamber (Heatran faced from below it, squares reached from the ladder):', deep_walk())
    r1 = solve(B1F, B1F_BOULDERS, B1F_UP, B1F_GOAL)
    print('B1F: fewest pushes %s, states %d, locked in %d, dead ends %d' % (r1[0], r1[1], r1[2], solve.dead))
    for n in ('1F', 'B2F'): print('%s: way on reached, everyone and every item reached, squares: %s' % (n, floor_walk(n)))
    for n, _ in FLOORS:
        ids, col, d, room, people, _w = floor(n); print('  %-3s %d x %d: (w+15) x (h+14) = %d' % (n, room.w, room.h, (room.w + 15) * (room.h + 14)))
    return r


if __name__ == '__main__' and 'check' in sys.argv:
    check(); sys.exit()
