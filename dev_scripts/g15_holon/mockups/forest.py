"""G15 mockup: Mirage Forest, sprawling (round 4): one forest of 160 x 112 cut into four maps of 80 x 56, joined at their edges,
all on gTileset_General_Holon + gTileset_Holon (today: one map, 44 x 48).

The owner (26 Dec): "more sprawling and windy ... split it up into more maps". Long winding trails, two ways round (a big loop: north
past the lagoon and under the gully, or south along the coral coast), dead-end clearings, and wide stretches of trees between the
landmarks. Everything decided stays, each landmark moved whole:
  sun    a band of the forest's trees is a mirage: in strong sun it isn't there, and the hills north of the road open (the dead
         trees, the Giant Stump)
  rain   the dry gully fills; Surf up it to the Power Tree. Dry, its steps are ledges you can only jump down
  hail   the lagoon's broken pack ice freezes into one sheet with rocks in it; slide past them to the Cursed Shrine (the Strange Cave,
         which comes out at the Power Spot, the deepest clearing, with a ledge back down to the trail)
The volcano in the north-east has steps up its face to a cave mouth, the way into Ashfall Cave (volcano.py, a suggestion). The hidden way
into the Faraway Forest (G18) is a gap in the north edge's trees behind the Power Tree, reached in rain.
Every weather-gated place has a ledge or a way back that works in any weather, and both trails from the landing to the village's
gatehouse are open in all of them, so nobody is ever shut in.

usage: .venv/bin/python -B dev_scripts/g15_holon/mockups/forest.py [check]
"""
import os, sys
from PIL import Image, ImageDraw
import kit as K
import hr
import pieces

W, H = 160, 112                       # the whole forest; MAPS cuts it into four
MAPS = {'NW': (0, 0, 80, 56), 'NE': (80, 0, 80, 56), 'SW': (0, 56, 80, 56), 'SE': (80, 56, 80, 56)}
MAP_NAMES = {'SW': 'HolonMirageForest (today\'s map, the landing)', 'NW': 'HolonMirageForest_North (new)', 'NE': 'HolonMirageForest_East (new)',
             'SE': 'HolonMirageForest_South (new)'}
JOINS = [('SW', 'up', 'NW'), ('SW', 'right', 'SE'), ('NW', 'right', 'NE'), ('SE', 'up', 'NE')]
sys.path.insert(0, os.path.join(K.ROOT, 'dev_scripts', 'kantu_falls'))

LEDGE = (0xD5, 0x87, 0xD6)            # General's grass ledge (hop south): left end, middle, right end
SIGN = 0x03                           # General's wooden sign
# where each landmark, drawn whole in round 3, now stands (its old corner -> the new one): even, so the trees keep their pairs
LAG, PS, GU, NE_, CAMP = (4, 6), (28, 8), (56, 0), (70, 0), (0, 40)


def carve(g, pts, ch='p', w=2):
    """a trail through squares (x, y) in turn, each leg straight across or down; w wide, its top-left on the points"""
    for (x0, y0), (x1, y1) in zip(pts, pts[1:]):
        g.rect(min(x0, x1), min(y0, y1), max(x0, x1) + w - 1, max(y0, y1) + w - 1, ch)


# the trails (all weathers). South: the landing, down to the coral coast, east, up through the south woods to the road. North:
# the camp, up past the lagoon's path, east under the Power Spot's ledge and the gully, to the road. Branches end in clearings
TRAIL_S = [(26, 84), (26, 92), (36, 92), (36, 98), (52, 98), (52, 90), (64, 90), (64, 96), (90, 96), (90, 88), (100, 88), (100, 80), (110, 80),
           (110, 92), (124, 92), (124, 84), (134, 84), (134, 72), (122, 72), (122, 62), (130, 62), (130, 48), (140, 48), (140, 38), (130, 38), (130, 28)]
TRAIL_N = [(20, 80), (20, 68), (12, 68), (12, 60), (22, 60), (22, 50), (30, 50), (30, 34), (66, 34), (66, 42), (88, 42), (88, 30), (108, 30),
           (108, 40), (118, 40), (118, 26)]
BRANCHES = [[(22, 50), (17, 50), (17, 44)],                       # up to the lagoon's path
            [(100, 80), (100, 72), (110, 72), (110, 80)],           # a ring round a stand of trees
            [(44, 98), (44, 100)],                                  # down onto the beach
            [(64, 90), (64, 82), (70, 82)],                         # dead end: a clearing with an item
            [(134, 72), (146, 72)],                                 # dead end: a Bug Catcher's clearing
            [(110, 72), (110, 66)],                                 # dead end: a pond
            [(140, 48), (150, 48), (150, 44)],                      # dead end: a clearing with an item
            [(66, 42), (66, 50)],                                   # dead end: a meadow by the edge
            [(30, 34), (30, 26), (34, 26)]]                         # dead end: the old clearing


def layout(weather='clear', v=3):
    S, Pc = pieces.build(v)
    g = K.Grid(W, H, 'T')
    o = lambda off, x, y: (x + off[0], y + off[1])                                     # noqa: E731
    R = lambda off, x0, y0, x1, y1, ch: g.rect(x0 + off[0], y0 + off[1], x1 + off[0], y1 + off[1], ch)     # noqa: E731
    # ---- the coast: open sea on the west from row 60 down, and all along the south, with a wavy beach
    import math
    g.rect(0, 60, 3, H - 1, '~'); g.text(0, 58, ['~~', '~~~'])
    g.rect(4, 62, 9, 104, 's'); g.rect(3, 66, 4, 100, 's')
    for x in range(0, W, 2):
        top = 101 + int(round(1.6 * math.sin(x / 9.0) + .8 * math.sin(x / 3.7)))
        g.rect(x, top, x + 1, 105, 's'); g.rect(x, 106 + (1 if math.sin(x / 6.0) > .6 else 0), x + 1, H - 1, '~')
    for x0, x1, y in ((18, 21, 104), (46, 49, 103), (74, 77, 104), (112, 115, 103), (138, 141, 104)): g.rect(x0, y, x1, 105, '~')   # tide pools
    # ---- the landing and the camp (as in round 3, forty rows further south)
    R(CAMP, 12, 38, 22, 47, '.'); R(CAMP, 12, 41, 23, 46, '.'); R(CAMP, 10, 39, 12, 46, 's'); R(CAMP, 13, 43, 15, 45, '"')
    R(CAMP, 6, 44, 26, 45, 'p')
    # ---- the lagoon and the Cursed Shrine (round 3's, whole): trees close its west and east sides; the north shore is trees but
    # for one square under the shrine
    R(LAG, 6, 7, 20, 17, '~'); R(LAG, 5, 18, 21, 20, 's'); R(LAG, 12, 5, 12, 6, '.'); R(LAG, 5, 1, 21, 4, '.')
    R(LAG, 13, 21, 14, 39, 'p'); R(LAG, 12, 21, 15, 21, 's')
    # ---- the Power Spot, deep in the north woods: reached only through the Strange Cave; a ledge takes you back down to the trail
    g.blob(*o(PS, 28, 12), 6, 5, '.'); R(PS, 26, 17, 27, 19, '.')
    # ---- the rain gully up to the Power Tree
    R(GU, 40, 12, 42, 29, '.'); R(GU, 36, 2, 50, 11, '.'); R(GU, 37, 1, 48, 1, '.')
    # ---- the north-east: the road to the gatehouse, the hills past the mirage trees, the volcano
    g.rect(118, 25, W - 1, 26, 'p')
    R(NE_, 53, 27, 85, 29, '.'); R(NE_, 58, 27, 66, 29, '"'); R(NE_, 72, 21, 85, 24, '.'); R(NE_, 76, 22, 82, 24, '"')
    R(NE_, 54, 9, 71, 19, '.'); R(NE_, 56, 8, 70, 9, '.')
    MIRAGE = [o(NE_, x, y) for y in range(20, 25) for x in range(56, 60)]
    R(NE_, 64, 20, 65, 24, '.'); ledge_ne = o(NE_, 64, 20)
    # ---- the trails, their bends opened into small clearings, and the dead ends
    for t in [TRAIL_S, TRAIL_N] + BRANCHES:
        for i, leg in enumerate(zip(t, t[1:])):                               # every other stretch runs between grassy verges
            if i % 2 == 0: carve(g, [(leg[0][0] - 2, leg[0][1] - 2), (leg[1][0] - 2, leg[1][1] - 2)], '.', 6)
        carve(g, t)
    for cx, cy, rx, ry in ((32, 70, 6, 4), (58, 80, 6, 4), (84, 84, 6, 4), (118, 100, 8, 3), (104, 46, 7, 4), (136, 56, 6, 4), (52, 46, 5, 3),
                           (16, 92, 5, 4), (118, 14, 6, 5), (76, 26, 6, 4)):
        g.blob(cx, cy, rx, ry, '.')                                                        # glades off the trail, a little way into the trees
    for cx, cy, rx, ry in ((46, 94, 6, 3), (96, 92, 5, 3), (128, 66, 5, 3), (40, 46, 6, 3), (92, 36, 4, 3), (26, 64, 4, 3)):
        g.blob(cx, cy, rx, ry, '.')
    for cx, cy, rx, ry in ((74, 80, 5, 4), (150, 72, 5, 4), (112, 64, 6, 4), (152, 42, 5, 4), (62, 52, 6, 3), (38, 22, 5, 4)):
        g.blob(cx, cy, rx, ry, '.')                                                        # the dead ends' clearings
    for x0, y0, x1, y1 in ((42, 93, 47, 95), (94, 91, 99, 93), (126, 65, 131, 67), (60, 51, 66, 53), (148, 70, 153, 73), (36, 45, 43, 47),
                           (24, 63, 27, 65), (114, 81, 121, 83)):
        g.rect(x0, y0, x1, y1, '"')
    g.rect(110, 62, 114, 64, 'w')                                                          # the pond
    for x0, y0, x1, y1 in ((32, 70, 33, 71), (58, 80, 59, 81), (118, 100, 119, 101), (104, 46, 105, 47)): g.rect(x0, y0, x1, y1, 'T')   # trees left standing in the glades
    for x0, y0, x1, y1 in ((28, 72, 31, 73), (54, 79, 57, 81), (100, 45, 103, 47), (134, 55, 139, 57), (114, 13, 121, 15), (72, 25, 79, 27)):
        g.rect(x0, y0, x1, y1, '"')
    for t in [TRAIL_S, TRAIL_N] + BRANCHES: carve(g, t)                                   # the trail runs on through the tall grass
    # ---- weather
    if weather == 'sun':
        for x, y in MIRAGE: g.c[y][x] = '.'
    ids, col = g.cells()
    # ---- the volcano, after Mt. Chimney (round 3's, whole, at the north-east corner)
    import cliffs as C
    C.W = W
    sh = lambda pts: C.prof(*[(x + NE_[0] if x else 0, y) for x, y in pts])               # noqa: E731
    lv = [sh([(0, -1), (58, 5), (62, 6), (72, 12), (74, 16), (76, 19), (86, 18)]),
          sh([(0, -1), (63, 3), (68, 4), (72, 9), (74, 13), (77, 16), (86, 15)]),
          sh([(0, -1), (67, 1), (70, 2), (73, 7), (75, 10), (78, 13), (87, 12)]),
          sh([(0, -1), (71, 1), (74, 5), (76, 8), (79, 10), (86, 8)]),
          sh([(0, -1), (75, 3), (77, 7), (88, 7)])]
    m = C.M(H, lv, ids)
    for s_ in VOLCANO_STAIRS: C.stairs(m, *s_)
    dx_, dy_ = VOLCANO_CAVE; m.over[dx_, dy_ - 1] = 0x9F; m.over[dx_, dy_] = 0xA7
    vol = m.build()
    steps = {(x, y) for x0, x1, y0, y1 in VOLCANO_STAIRS for x in range(x0, x1 + 1) for y in range(y0, y1 + 1)}
    for y in range(H):
        for x in range(W):
            if m.at(x, y) > 0:
                ids[y][x] = vol[y][x]
                col[y][x] = K.WALK if (x, y) in steps or (x, y) == VOLCANO_CAVE or (m.kind(x, y) != 'c' and m.at(x, y) < 5) else K.SOLID
    for x in range(VOLCANO_STAIRS[0][0], VOLCANO_STAIRS[0][1] + 1): ids[20][x] = K.GRASS; col[20][x] = K.WALK
    cr = Pc['crater']; cx, cy = o(NE_, 78, 0)
    for y in range(0, 7):
        for x in range(NE_[0] + 76, W):
            if m.kind(x, y) != 'c': ids[y][x] = Pc['lava_floor'][(x + y) % 3 == 0]
    for j, r in enumerate(cr):
        for i, v_ in enumerate(r): ids[cy + j][cx + i] = v_
    VOLCANO_TOP = (cx + 3, cy + 1)
    tags, people = [], []
    st = lambda x, y, rows, solid=True: _stamp(ids, col, x, y, rows, solid)                     # noqa: E731
    # ---- the lagoon: broken ice (clear, sun, rain) or one sheet (hail), with its rocks
    lx, ly = LAG
    for y in range(7 + ly, 18 + ly):
        for x in range(6 + lx, 21 + lx):
            if g.c[y][x] == '~':
                if weather == 'hail': ids[y][x] = Pc['ice']['sheet']; col[y][x] = K.WALK
                else: ids[y][x] = Pc['ice']['pack'][(x * 3 + y) % 2]; col[y][x] = K.SOLID
    for x, y in ((9, 9), (15, 12), (11, 15)):
        if weather != 'hail': ids[y + ly][x + lx] = Pc['ice']['floe'][0]; ids[y + ly][x + lx + 1] = Pc['ice']['floe'][1]
    for x, y in ICE_ROCKS: ids[y][x] = Pc['ice_rock']; col[y][x] = K.SOLID
    # ---- the gully: dry with ledges, or full in the rain
    gx_, gy_ = GU
    for y in range(12, 30):
        for x in range(40 + gx_, 43 + gx_):
            if weather == 'rain': ids[y][x] = 0x170; col[y][x] = (0, 1)
    if weather == 'rain':
        for y in range(12, 30):
            ids[y][39 + gx_] = 0x190 if ids[y][39 + gx_] in (K.TREE, K.TREE_TOP, *K.TREE_FOOT) else ids[y][39 + gx_]
    else:
        for y in (15, 19, 23, 27): st(40 + gx_, y, [list(LEDGE)], solid=None); [col[y].__setitem__(x, (0, 3)) for x in range(40 + gx_, 43 + gx_)]
    # ---- the Power Spot's ledge down to the trail
    st(*o(PS, 26, 20), [[LEDGE[0], LEDGE[2]]], solid=None)
    for y in range(21, 26):
        for x in (26, 27): X, Y = o(PS, x, y); ids[Y][X] = K.GRASS; col[Y][X] = K.WALK
    st(ledge_ne[0], ledge_ne[1], [[LEDGE[0], LEDGE[2]]], solid=None)
    # ---- landmarks
    tx, ty = o(GU, 40, 3); st(tx, ty, Pc['tree']); tags.append((tx + 2, ty + 5, '2', 'Power Tree'))
    sx, sy = o(NE_, 61, 13); st(sx, sy, Pc['stump']); tags.append((sx + 1, sy + 3, '3', 'Giant Stump'))
    for k, (x, y) in enumerate(((55, 11), (58, 16), (66, 12), (68, 17), (55, 18), (64, 18), (70, 14), (59, 10))):
        st(*o(NE_, x, y), Pc['dead'][k % 2])
    dome = [[None, 0x334 + 0, 0x335, 0x336, None], [0x334, 0x324, 0x322, 0x326, 0x336], [0x337, 0x329, Pc['dome_door'][0], 0x32B, 0x338],
            [0x339, 0x327, Pc['dome_door'][1], 0x32D, 0x33A]]
    cx, cy = o(LAG, 10, 1); st(cx, cy, dome); ids[cy + 4][cx + 2] = K.GRASS
    st(cx - 1, cy + 3, [[0x35C]]); st(cx + 5, cy + 3, [[0x35C]])
    tags.append((cx + 2, cy + 4, '4', 'Cursed Shrine'))
    px_, py_ = o(PS, 22, 7); st(px_, py_, dome); ids[py_ + 4][px_ + 2] = K.GRASS; col[py_ + 4][px_ + 2] = K.WALK
    tags.append((px_ + 2, py_ + 4, '7', 'Strange Cave way out'))
    for x, y in ((27, 9), (32, 9), (25, 13), (33, 13), (27, 16), (32, 16)): st(*o(PS, x, y), [[0x35C]])
    for y in range(11, 15):
        for x in range(27, 32):
            if (x, y) not in ((27, 11), (31, 11), (27, 14), (31, 14)): X, Y = o(PS, x, y); ids[Y][X] = 0x71
    tags.append((*o(PS, 29, 12), '5', 'Power Spot'))
    tags.append((VOLCANO_TOP[0], VOLCANO_TOP[1], '6', 'volcano'))
    tags.append((VOLCANO_CAVE[0] - 1, VOLCANO_CAVE[1], 'D', 'the volcano dungeon (suggestion)'))
    gx, gy = W - 4, 26 - Pc['gate_door'][1]
    st(gx, gy, Pc['gate']); col[26][gx] = K.WALK
    GATE[:] = [(gx + Pc['gate_door'][0], gy + Pc['gate_door'][1])]
    tags.append((HIDDEN[0], HIDDEN[1] + 1, 'F', 'Faraway Forest'))
    # rocks, coral
    for x, y in ((11, 7), (20, 8), (101, 9), (124, 13), (30, 95), (60, 92), (104, 86), (138, 64), (150, 46), (46, 36), (84, 44), (28, 66), (68, 53)):
        st(x, y, K.ROCKS['big'])
    for x, y in ((127, 14), (132, 11), (120, 28), (56, 99), (92, 98), (116, 90), (126, 74), (20, 52), (62, 36), (37, 21)): st(x, y, [[K.ROCKS['small']]])
    for k, (x, y) in enumerate(((8, 90), (6, 96), (16, 102), (28, 103), (40, 102), (58, 103), (68, 102), (86, 103), (100, 102), (122, 102), (132, 103), (150, 102))):
        if g.c[y][x] == 's': st(x, y, [[Pc['coral_sand'][k % 2]]])
    for k, (x, y) in enumerate(((14, 108), (30, 109), (52, 108), (66, 110), (90, 109), (108, 108), (126, 109), (146, 108), (2, 80), (1, 94), (2, 70))):
        if ids[y][x] == K.SEA: st(x, y, [[Pc['coral_sea'][k % 2]]])
    # the jetty where Stern's ship ties up (Holon's own planks)
    jy = LANDING[1]
    for x in range(1, 6): ids[jy][x] = 0x210; ids[jy + 1][x] = 0x218
    ids[jy][0] = 0x216; ids[jy + 1][0] = 0x21E
    st(*o(CAMP, 19, 41), [[SIGN]])
    # ---- people
    people += [(1, jy, 'boat'), (3, jy, 'sailor'), (*o(CAMP, 17, 41), 'expert_m'), (*o(CAMP, 18, 41), 'castform'), (*o(CAMP, 13, 44), 'player'),
               (40, 22, 'camper'), (*o(GU, 44, 10), 'researcher'), (*o(NE_, 63, 17), 'hiker'), (60, 103, 'fisherman'), (46, 93, 'picnicker'),
               (151, 72, 'bug_catcher'), (128, 66, 'researcher'), (96, 36, 'camper'), (124, 92, 'lass'), (40, 46, 'black_belt')]
    people += [(74, 80, 'ball'), (*o(NE_, 68, 11), 'ball'), (*o(PS, 27, 17), 'ball'), (*o(LAG, 11, 3), 'ball'), (152, 42, 'ball'), (62, 52, 'ball'),
               (112, 66, 'ball'), (24, 102, 'ball')]
    tags += [(*o(CAMP, 17, 40), 'A', 'camp'), (*o(GU, 41, 21), 'R', 'rain'), (*o(NE_, 57, 22), 'S', 'sun'), (*o(LAG, 9, 16), 'H', 'hail'),
             (2, jy - 1, 'L', 'landing'), (GATE[0][0] - 1, GATE[0][1] - 1, 'V', 'village')]
    return ids, col, people, tags, S


def _stamp(ids, col, x, y, rows, solid=True):
    for j, r in enumerate(rows):
        for i, v in enumerate(r):
            if v is not None and 0 <= y + j < len(ids) and 0 <= x + i < len(ids[0]):
                ids[y + j][x + i] = v
                if solid is not None: col[y + j][x + i] = K.SOLID if solid else K.WALK


def pieces_smoke():
    import art as A
    p, g = A.smoke(2); return p.rgba(g)


TAGCOL = {'7': (255, 196, 90), '1': (255, 196, 90), '2': (255, 196, 90), '3': (255, 196, 90), '4': (255, 196, 90), '5': (255, 196, 90), '6': (255, 196, 90),
          'A': (140, 220, 255), 'R': (120, 170, 255), 'S': (255, 230, 90), 'H': (220, 240, 255), 'L': (160, 255, 160), 'V': (160, 255, 160), 'F': (240, 150, 255), 'D': (255, 140, 90)}


def picture(weather='clear', s=2, v=3, tags=True, maps=True):
    ids, col, people, tg, S = layout(weather, v)
    im = K.draw(ids, S.pair, people)
    im = K.scale(im, s)
    if maps:                                                       # the four maps' edges, dashed white, and their names
        d = ImageDraw.Draw(im); u = 16 * s
        for k, (x0, y0, w, h) in MAPS.items():
            for x in range(x0 * u, (x0 + w) * u, 24): d.line((x, y0 * u, x + 12, y0 * u), fill=(255, 255, 255), width=3)
            for y in range(y0 * u, (y0 + h) * u, 24): d.line((x0 * u, y, x0 * u, y + 12), fill=(255, 255, 255), width=3)
            lab = MAP_NAMES[k].split(' (')[0]; fnt = K.font(max(14, 9 * s), True)
            tw = d.textlength(lab, font=fnt); bx, by = x0 * u + 6 * s, y0 * u + (h - 3) * u
            d.rectangle((bx - 4, by - 2, bx + tw + 4, by + 11 * s), fill=(255, 255, 255)); d.text((bx, by), lab, font=fnt, fill=(40, 40, 40))
    if tags:
        K.outline(im, (HIDDEN[0], HIDDEN[1], HIDDEN[0], HIDDEN[1] + 1), s, col=(240, 150, 255), width=3)
        K.marks(im, [(x, y, l, TAGCOL[l]) for x, y, l, _ in tg], s, r=10)
    return im, ids, col, S


LANDING = (5, 84)                                                  # world squares; in HolonMirageForest (SW), (5, 28)
VOLCANO_STAIRS = [(150, 151, 19, 19), (153, 154, 16, 16), (149, 150, 13, 13)]       # x0, x1, y0, y1: ground to the first terrace, then up two more
VOLCANO_CAVE = (157, 8)                                                               # the dungeon's door, in the top terrace's two-row face
ICE_ROCKS = [(x + 4, y + 6) for x, y in [(6, 11), (11, 12), (12, 13), (16, 13), (16, 15), (17, 10)]]
ICE_WAY = [(x + 4, y + 6) for x, y in [(7, 18), (7, 7), (6, 7), (6, 10), (16, 10), (16, 12), (12, 12), (12, 6)]]   # up, left, down, right, down, left, up
GATE = [(156, 26)]                                                 # set by layout(): the gatehouse's door
HIDDEN = (102, 0)                                                  # the hidden way north (G18)
PLACES = {'Power Tree': (98, 9), 'Giant Stump': (132, 16), 'Cursed Shrine': (16, 11), 'Power Spot': (57, 20),
          'coral beach': (44, 102), 'camp': (16, 81), 'the way north (G18)': (102, 1), 'volcano cave': (157, 8)}
DEAD_ENDS = {'item clearing (SW)': (74, 80), 'Bug Catcher (SE)': (150, 74), 'pond (SE)': (112, 66), 'item clearing (NE)': (152, 43),
             'meadow (NW)': (60, 52), 'old clearing (NW)': (38, 24)}
LINKS = {(16, 10): (52, 19), (52, 18): (16, 11)}                   # the Strange Cave: in at the Cursed Shrine's door, out at the Power Spot's


def local(x, y):
    """world square -> (map, x, y)"""
    for k, (x0, y0, w, h) in MAPS.items():
        if x0 <= x < x0 + w and y0 <= y < y0 + h: return k, x - x0, y - y0


def walk(weather):
    """squares reachable from the landing by the game's rules: trees, rocks and people's squares solid, Surf on water, ledges only
    jumped south, ice slid across until something stops you (hail), the Strange Cave as a link from the Cursed Shrine's door to the
    Power Spot's mound (and back). -> reached, and the reached squares from which the landing can't be got back to"""
    ids, col, people, tags, S = layout(weather)
    ice_id = pieces.build()[1]['ice']['sheet']
    led = {(x, y) for y in range(H) for x in range(W) if ids[y][x] in LEDGE}
    ice = {(x, y) for y in range(H) for x in range(W) if ids[y][x] == ice_id}
    def ok(x, y): return 0 <= x < W and 0 <= y < H and col[y][x][0] == 0
    def step(x, y):
        for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            a, b = x + dx, y + dy
            if (a, b) in led:
                if dy == 1 and ok(a, b + 1) and (a, b + 1) not in led: yield (a, b + 1)
                continue
            if not ok(a, b): continue
            while (a, b) in ice and ok(a + dx, b + dy) and (a + dx, b + dy) not in led: a, b = a + dx, b + dy
            yield (a, b)
        for k, v in LINKS.items():
            if (x, y) == (k[0], k[1] + 1) or (x, y) == k: yield v
    seen, q, edges = {LANDING}, [LANDING], {}
    while q:
        c = q.pop()
        for n in step(*c):
            edges.setdefault(n, set()).add(c)
            if n not in seen: seen.add(n); q.append(n)
    home, q = {LANDING}, [LANDING]
    while q:
        c = q.pop()
        for p in edges.get(c, ()):
            if p not in home: home.add(p); q.append(p)
    return seen, [c for c in seen if c not in home]


def seams():
    """each map's size against the limit, and each join: where you can cross it (in clear weather), and that the corner where all four
    meet, which no map draws past its own two neighbours (Gen 3 loads no map across a corner), is trees for 8 squares round"""
    ids, col, people, tags, S = layout('clear')
    sizes = {k: ((w, h), (w + 15) * (h + 14), (w + 15) * (h + 14) <= 10240) for k, (x0, y0, w, h) in MAPS.items()}
    walk = lambda x, y: col[y][x][0] == 0                                         # noqa: E731
    joins = []
    for a, side, b in JOINS:
        x0, y0, w, h = MAPS[a]
        if side == 'up': xs = [x for x in range(x0, x0 + w) if walk(x, y0) and walk(x, y0 - 1)]; joins.append((a, side, b, 'x', xs))
        else: ys = [y for y in range(y0, y0 + h) if walk(x0 + w - 1, y) and walk(x0 + w, y)]; joins.append((a, side, b, 'y', ys))
    cx, cy = 80, 56
    corner = all(not walk(x, y) for y in range(cy - 8, cy + 8) for x in range(cx - 8, cx + 8))
    edge_people = [(x, y, k) for x, y, k in people if any(abs(x - e) < 2 for e in (80,)) or abs(y - 56) < 2]
    return sizes, joins, corner, edge_people


def cost():
    """bytes the four maps add over today's one (44 x 48): their block data (2 bytes a square), borders, headers, connections and events"""
    blocks = sum(w * h * 2 for _, _, w, h in MAPS.values()) - 44 * 48 * 2
    other = 3 * (2 * 2 * 2 + 28 + 1500) + 4 * 2 * 12                             # 3 new maps: border, header, events and scripts (about); 8 connections
    return blocks, other


def check():
    sizes, joins, corner, ep = seams()
    for k, (wh, n, ok) in sizes.items(): print('%-2s %s  %d x %d: (w+15) x (h+14) = %d  %s' % (k, MAP_NAMES[k], wh[0], wh[1], n, 'fits' if ok else 'TOO BIG'))
    for a, side, b, ax, v in joins: print('join %s %s %s: crossings at %s %s' % (a, side, b, ax, v))
    print('the four maps\' corner is trees for 8 squares round:', corner, ' people by a join:', ep)
    bl, ot = cost(); print('cost: %d bytes of block data and about %d of the rest: %.1f KiB' % (bl, ot, (bl + ot) / 1024))
    for k in ('LANDING',):
        print('Stern lands at world', LANDING, '=', local(*LANDING), '; Stern', local(3, LANDING[1]), '; his ship', local(1, LANDING[1]))
    print('gatehouse door', GATE[0], '=', local(*GATE[0]), '; hidden way', HIDDEN, '=', local(*HIDDEN), '; volcano cave', VOLCANO_CAVE, '=', local(*VOLCANO_CAVE))
    out = []
    for w in ('clear', 'sun', 'rain', 'hail'):
        r, back = walk(w)
        got = [k for k, p in PLACES.items() if p in r]
        out.append((w, GATE[0] in r, got, len(back)))
        print('%-5s village gate %-5s  shut in: %d  reaches: %s' % (w, GATE[0] in r, len(back), ', '.join(got)))
        if w == 'clear': print('      dead ends reached:', ', '.join(k for k, p in DEAD_ENDS.items() if p in r), '| missed:', [k for k, p in DEAD_ENDS.items() if p not in r])
    return out


if __name__ == '__main__' and 'check' in sys.argv:
    check(); sys.exit()

if __name__ == '__main__':
    im, ids, col, S = picture('clear')
    im.save('/private/tmp/claude-501/s/020118220815/scratchpad/forest.png')
