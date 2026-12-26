"""G15 mockup: Mirage Forest, fleshed out (90 x 60, gTileset_General_Holon + gTileset_Holon, as today).

The paths really shift. Holon's Castform, at the Adventurer's camp by the landing, takes the form you ask for and the forest's weather
follows it (kept in a var, so the forest stays as you left it until you ask again):
  sun    a band of the forest's trees is a mirage: in strong sun it isn't there, and the way north-east opens (bare hills, the dead
         trees, the Giant Stump, the volcano's foot)
  rain   the dry gully fills; Surf up it to the Power Tree. Dry, its steps are ledges you can only jump down
  hail   the lagoon's broken pack ice freezes into one sheet with rocks in it; slide past them to the Cursed Shrine (a cave: the Strange Cave, lit yellow,
         which comes out at the Power Spot, the deepest clearing, with a ledge back down to the trail)
The volcano in the north-east has steps up its face to a cave mouth, the way into Ashfall Cave (volcano.py, a suggestion).
Every weather-gated place has a ledge or a way back that works in any weather, and the trail from the landing to the village is open
in all of them, so nobody is ever shut in.

usage: .venv/bin/python -B dev_scripts/g15_holon/mockups/forest.py
"""
import os, sys
from PIL import Image, ImageDraw
import kit as K
import hr
import pieces

W, H = 90, 60                         # 72 x 60 before the volcano; it widens the forest to the east
sys.path.insert(0, os.path.join(K.ROOT, 'dev_scripts', 'kantu_falls'))

LEDGE = (0xD5, 0x87, 0xD6)            # General's grass ledge (hop south): left end, middle, right end
SIGN = 0x03                           # General's wooden sign


def layout(weather='clear', v=3):
    S, Pc = pieces.build(v)
    g = K.Grid(W, H, 'T')
    # ---- the coast: open sea on the west from row 20 down, and along the south
    g.rect(0, 20, 4, H - 1, '~'); g.rect(0, 54, W - 1, H - 1, '~')
    g.text(0, 18, ['~~', '~~~'])
    g.rect(5, 22, 11, 53, 's'); g.rect(4, 26, 5, 51, 's')
    g.rect(5, 48, 44, 53, 's'); g.rect(45, 50, 52, 53, 's')
    for x, y in ((5, 22), (6, 22), (5, 23)): g.c[y][x] = 'T'
    # coral beach: tide pools and spits
    g.rect(14, 52, 18, 53, '~'); g.rect(28, 51, 31, 53, '~'); g.rect(40, 52, 42, 53, '~')
    # ---- the landing and the camp
    g.rect(12, 38, 22, 47, '.'); g.rect(12, 41, 23, 46, '.'); g.rect(10, 39, 12, 46, 's')
    g.rect(13, 43, 15, 45, '"')
    # ---- the trail: landing -> Lasting Flame -> gully foot -> village (east edge, rows 25-26 = the village's road)
    g.rect(12, 44, 26, 45, 'p'); g.rect(25, 30, 26, 45, 'p'); g.rect(25, 30, 52, 31, 'p'); g.rect(51, 25, 52, 31, 'p'); g.rect(51, 25, W - 1, 26, 'p')
    g.rect(23, 32, 30, 43, '.'); g.rect(27, 33, 33, 40, '.')
    g.rect(28, 36, 31, 39, '"'); g.rect(21, 36, 24, 41, '"')
    g.rect(27, 26, 50, 29, '.'); g.rect(33, 32, 50, 35, '.'); g.rect(44, 33, 49, 35, '"')
    g.rect(53, 27, 85, 29, '.'); g.rect(58, 27, 66, 29, '"'); g.rect(72, 21, 85, 24, '.'); g.rect(76, 22, 82, 24, '"')
    # the old clearing by the trail (the Lasting Flame was here; the owner dropped it)
    g.rect(29, 20, 40, 29, '.')
    # ---- the north-west: a lagoon full of broken pack ice, and the Cursed Shrine on its far shore. Trees close its west and east
    # sides, so the only way to the far shore is over the ice
    # the north shore is trees but for one square under the shrine, so the only landing is there (the ice puzzle, below)
    g.rect(6, 7, 20, 17, '~'); g.rect(5, 18, 21, 20, 's'); g.rect(12, 5, 12, 6, '.'); g.rect(5, 1, 21, 4, '.')
    g.rect(13, 21, 14, 37, 'p'); g.rect(12, 21, 15, 21, 's')
    # ---- the Power Spot, deep in the forest: reached only through the Strange Cave; a ledge takes you back down to the trail
    g.blob(28, 12, 6, 5, '.'); g.rect(26, 17, 27, 19, '.')
    # ---- the rain gully up to the Power Tree
    g.rect(40, 12, 42, 29, '.')
    g.rect(36, 2, 50, 11, '.'); g.rect(37, 1, 48, 1, '.')
    # ---- the north-east: past the mirage trees, bare hills, the dead trees, the Giant Stump and the volcano
    g.rect(54, 9, 71, 19, '.'); g.rect(56, 8, 70, 9, '.')
    MIRAGE = [(x, y) for y in range(20, 25) for x in range(56, 60)]              # looks like the rest of the forest
    g.rect(64, 20, 65, 24, '.')                                                   # the way back down (a ledge at its top)
    ledge_ne = (64, 20)
    # ---- weather
    if weather == 'sun':
        for x, y in MIRAGE: g.c[y][x] = '.'
    ids, col = g.cells()
    # ---- the volcano, after Mt. Chimney: General's mountain rock in terraces rising to the north-east corner, Mt. Chimney's own crater
    # of lava on the top. It stands off the edge of the map, so only its south and west faces show
    import cliffs as C
    C.W = W
    lv = [C.prof((0, -1), (58, 5), (62, 6), (72, 12), (74, 16), (76, 19), (86, 18)),
          C.prof((0, -1), (63, 3), (68, 4), (72, 9), (74, 13), (77, 16), (86, 15)),
          C.prof((0, -1), (67, 1), (70, 2), (73, 7), (75, 10), (78, 13), (87, 12)),
          C.prof((0, -1), (71, 1), (74, 5), (76, 8), (79, 10), (86, 8)),       # x86 on: a two-row face for the cave mouth
          C.prof((0, -1), (75, 3), (77, 7), (88, 7))]
    m = C.M(H, lv, ids)
    # the way up (the owner, 26 Dec): three flights of steps in General's rock, one up each face, to a cave mouth high on the
    # volcano, the way into the dungeon (G15's suggestion). The summit and its crater stay out of reach
    for s in VOLCANO_STAIRS: C.stairs(m, *s)
    dx_, dy_ = VOLCANO_CAVE; m.over[dx_, dy_ - 1] = 0x9F; m.over[dx_, dy_] = 0xA7
    vol = m.build()
    steps = {(x, y) for x0, x1, y0, y1 in VOLCANO_STAIRS for x in range(x0, x1 + 1) for y in range(y0, y1 + 1)}
    for y in range(H):
        for x in range(W):
            if m.at(x, y) > 0:
                ids[y][x] = vol[y][x]
                col[y][x] = K.WALK if (x, y) in steps or (x, y) == VOLCANO_CAVE or (m.kind(x, y) != 'c' and m.at(x, y) < 5) else K.SOLID
    for x in range(VOLCANO_STAIRS[0][0], VOLCANO_STAIRS[0][1] + 1): ids[20][x] = K.GRASS; col[20][x] = K.WALK     # a gap in the trees at its foot
    cr = Pc['crater']; cx, cy = 78, 0
    for y in range(0, 7):                                   # the summit: Mt. Chimney's ash-dusted rock round the crater
        for x in range(76, 90):
            if m.kind(x, y) != 'c': ids[y][x] = Pc['lava_floor'][(x + y) % 3 == 0]
    for j, r in enumerate(cr):
        for i, v in enumerate(r): ids[cy + j][cx + i] = v
    VOLCANO_TOP = (cx + 3, cy + 1)
    tags, people, notes = [], [], []
    st = lambda x, y, rows, solid=True: _stamp(ids, col, x, y, rows, solid)                     # noqa: E731
    # lagoon: broken ice (clear, sun, rain) or one sheet (hail)
    for y in range(7, 18):
        for x in range(6, 21):
            if g.c[y][x] == '~':
                if weather == 'hail': ids[y][x] = Pc['ice']['sheet']; col[y][x] = K.WALK
                else: ids[y][x] = Pc['ice']['pack'][(x * 3 + y) % 2]; col[y][x] = K.SOLID
    for x, y in ((9, 9), (15, 12), (11, 15)):
        if weather != 'hail': ids[y][x] = Pc['ice']['floe'][0]; ids[y][x + 1] = Pc['ice']['floe'][1]
    # the rocks frozen into the lagoon (the owner, 26 Dec): in hail you slide until a rock, the trees or a shore stops you, and the
    # one landing on the north shore is under the shrine. The straight run up to it is blocked; seven slides get you there
    for x, y in ICE_ROCKS: ids[y][x] = Pc['ice_rock']; col[y][x] = K.SOLID
    # gully: dry with ledges, or full in the rain
    for y in range(12, 30):
        for x in range(40, 43):
            if weather == 'rain':
                ids[y][x] = g._pond(x, y) if False else 0x170; col[y][x] = (0, 1)
    if weather == 'rain':
        for y in range(12, 30):
            ids[y][39] = 0x190 if ids[y][39] in (K.TREE, K.TREE_TOP, *K.TREE_FOOT) else ids[y][39]
    else:
        for y in (15, 19, 23, 27): st(40, y, [list(LEDGE)], solid=None); [col[y].__setitem__(x, (0, 3)) for x in range(40, 43)]
    # the Power Spot's ledge down to the trail
    st(26, 20, [[LEDGE[0], LEDGE[2]]], solid=None); g2 = [(26, 21), (27, 21), (26, 22), (27, 22), (26, 23), (27, 23)]
    for x, y in g2: ids[y][x] = K.GRASS; col[y][x] = K.WALK
    for x in (26, 27):
        ids[24][x] = K.GRASS; col[24][x] = K.WALK; ids[25][x] = K.GRASS; col[25][x] = K.WALK
    # the NE ledge back down onto the trail (works in any weather)
    st(ledge_ne[0], ledge_ne[1], [[LEDGE[0], LEDGE[2]]], solid=None)
    # ---- landmarks
    tx, ty = 40, 3; st(tx, ty, Pc['tree']); tags.append((tx + 2, ty + 5, '2', 'Power Tree'))
    sx, sy = 61, 13; st(sx, sy, Pc['stump']); tags.append((sx + 1, sy + 3, '3', 'Giant Stump'))
    for k, (x, y) in enumerate(((55, 11), (58, 16), (66, 12), (68, 17), (55, 18), (64, 18), (70, 14), (59, 10))):
        st(x, y, Pc['dead'][k % 2])
    # the Cursed Shrine: Holon's carved mound with its way in, two carved posts and a warning stone
    dome = [[None, 0x334 + 0, 0x335, 0x336, None], [0x334, 0x324, 0x322, 0x326, 0x336], [0x337, 0x329, Pc['dome_door'][0], 0x32B, 0x338],
            [0x339, 0x327, Pc['dome_door'][1], 0x32D, 0x33A]]
    cx, cy = 10, 1; st(cx, cy, dome); ids[cy + 4][cx + 2] = K.GRASS
    st(cx - 1, cy + 3, [[0x35C]]); st(cx + 5, cy + 3, [[0x35C]])
    tags.append((cx + 2, cy + 4, '4', 'Cursed Shrine'))
    # the Strange Cave's far end: a second carved mound at the Power Spot's west side
    px_, py_ = 22, 7; st(px_, py_, dome); ids[py_ + 4][px_ + 2] = K.GRASS; col[py_ + 4][px_ + 2] = K.WALK
    tags.append((px_ + 2, py_ + 4, '7', 'Strange Cave way out'))
    # the Power Spot: a ring of Holon's carved stones round bare ground
    for x, y in ((27, 9), (32, 9), (25, 13), (33, 13), (27, 16), (32, 16)): st(x, y, [[0x35C]])
    for y in range(11, 15):
        for x in range(27, 32): ids[y][x] = 0x71 if (x, y) not in ((27, 11), (31, 11), (27, 14), (31, 14)) else ids[y][x]
    tags.append((29, 12, '5', 'Power Spot'))
    tags.append((VOLCANO_TOP[0], VOLCANO_TOP[1], '6', 'volcano'))
    tags.append((VOLCANO_CAVE[0] - 1, VOLCANO_CAVE[1], 'D', 'the volcano dungeon (suggestion)'))
    # the gatehouse to the village: Timah City's, at the east edge, its door in its west end on the road
    gx, gy = W - 4, 26 - Pc['gate_door'][1]
    st(gx, gy, Pc['gate']); col[26][gx] = K.WALK
    GATE[:] = [(gx + Pc['gate_door'][0], gy + Pc['gate_door'][1])]
    # the hidden way into the Faraway Forest (G18): a gap in the trees on the north edge, behind the Power Tree, that looks like
    # the rest of the trees (their tops drawn over it). Shut until G16 is done
    tags.append((HIDDEN[0], HIDDEN[1] + 1, 'F', 'Faraway Forest'))
    # rocks in the clearings (Holon's blue-grey boulders)
    for x, y in ((30, 34), (17, 38), (36, 21), (38, 27), (45, 9), (54, 13), (7, 1), (16, 2)):
        st(x, y, K.ROCKS['big'])
    for x, y in ((24, 33), (20, 46), (46, 28), (33, 27), (57, 14), (62, 11), (50, 23)): st(x, y, [[K.ROCKS['small']]])
    # coral along the beach and in the shallows
    for k, (x, y) in enumerate(((8, 50), (12, 52), (20, 53), (24, 52), (33, 52), (37, 53), (44, 52), (48, 52), (6, 46), (9, 40))):
        st(x, y, [[Pc['coral_sand'][k % 2]]])
    for k, (x, y) in enumerate(((15, 54), (22, 55), (29, 54), (35, 55), (41, 54), (50, 55), (3, 38), (2, 30), (3, 47))):
        if ids[y][x] == K.SEA: st(x, y, [[Pc['coral_sea'][k % 2]]])
    # the jetty where Stern's ship ties up (Holon's own planks, as today)
    for x in range(1, 6): ids[44][x] = 0x210; ids[45][x] = 0x218
    ids[44][0] = 0x216; ids[45][0] = 0x21E
    st(19, 41, [[SIGN]])
    # ---- people
    people += [(1, 44, 'boat'), (3, 44, 'sailor'), (17, 41, 'expert_m'), (18, 41, 'castform'), (13, 44, 'player'),
               (31, 27, 'researcher'), (44, 10, 'researcher'), (63, 17, 'hiker'), (38, 50, 'fisherman'), (30, 44, 'picnicker'),
               (47, 34, 'bug_catcher'), (20, 25, 'camper')]
    people += [(23, 49, 'ball'), (68, 11, 'ball'), (27, 17, 'ball'), (11, 3, 'ball')]
    tags += [(17, 40, 'A', 'camp'), (41, 21, 'R', 'rain'), (57, 22, 'S', 'sun'), (9, 16, 'H', 'hail'), (2, 43, 'L', 'landing'),
             (GATE[0][0] - 1, GATE[0][1] - 1, 'V', 'village')]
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


def picture(weather='clear', s=2, v=3, tags=True):
    ids, col, people, tg, S = layout(weather, v)
    im = K.draw(ids, S.pair, people)
    im = K.scale(im, s)
    if tags:
        K.outline(im, (HIDDEN[0], HIDDEN[1], HIDDEN[0], HIDDEN[1] + 1), s, col=(240, 150, 255), width=3)
        K.marks(im, [(x, y, l, TAGCOL[l]) for x, y, l, _ in tg], s, r=10)
    return im, ids, col, S


LANDING = (5, 44)
VOLCANO_STAIRS = [(80, 81, 19, 19), (83, 84, 16, 16), (79, 80, 13, 13)]           # x0, x1, y0, y1: ground to the first terrace, then up two more
VOLCANO_CAVE = (87, 8)                                                                # the dungeon's door, in the top terrace's two-row face
ICE_ROCKS = [(6, 11), (11, 12), (12, 13), (16, 13), (16, 15), (17, 10)]
ICE_WAY = [(7, 18), (7, 7), (6, 7), (6, 10), (16, 10), (16, 12), (12, 12), (12, 6)]   # the shortest way: up, left, down, right, down, left, up
GATE = [(86, 26)]                                                  # set by layout(): the gatehouse's door
HIDDEN = (46, 0)                                                   # the hidden way north (G18)
PLACES = {'Power Tree': (42, 9), 'Giant Stump': (62, 16), 'Cursed Shrine': (12, 5), 'Power Spot': (29, 12),
          'coral beach': (30, 50), 'camp': (16, 41), 'the way north (G18)': (46, 1), 'volcano cave': (87, 8)}
LINKS = {(12, 4): (24, 11), (24, 10): (12, 5)}                    # the Strange Cave: in at the Cursed Shrine's door, out at the Power Spot's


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


def check():
    out = []
    for w in ('clear', 'sun', 'rain', 'hail'):
        r, back = walk(w)
        got = [k for k, p in PLACES.items() if p in r]
        out.append((w, GATE[0] in r, got, len(back)))
        print('%-5s village gate %-5s  shut in: %d  reaches: %s' % (w, GATE[0] in r, len(back), ', '.join(got)))
    return out


if __name__ == '__main__' and 'check' in sys.argv:
    check(); sys.exit()

if __name__ == '__main__':
    im, ids, col, S = picture('clear')
    im.save('/private/tmp/claude-501/s/020118220815/scratchpad/forest.png')
