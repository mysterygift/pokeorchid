"""G15 mockup: Mirage Forest, fleshed out (72 x 60, gTileset_General_Holon + gTileset_Holon, as today).

The paths really shift. Holon's Castform, at the Adventurer's camp by the landing, takes the form you ask for and the forest's weather
follows it (kept in a var, so the forest stays as you left it until you ask again):
  sun    a band of the forest's trees is a mirage: in strong sun it isn't there, and the way north-east opens (bare hills, the dead
         trees, the Giant Stump, the volcano's foot)
  rain   the dry gully fills; Surf up it to the Power Tree. Dry, its steps are ledges you can only jump down
  hail   the lagoon's broken pack ice freezes into one sheet; walk over it to the Cursed Shrine (a cave: the Strange Cave, lit yellow,
         which comes out at the Power Spot, the deepest clearing, with a ledge back down to the trail)
Every weather-gated place has a ledge or a way back that works in any weather, and the trail from the landing to the village is open
in all of them, so nobody is ever shut in.

usage: .venv/bin/python -B dev_scripts/g15_holon/mockups/forest.py
"""
import os, sys
from PIL import Image, ImageDraw
import kit as K
import hr
import pieces

W, H = 72, 60
sys.path.insert(0, os.path.join(K.ROOT, 'dev_scripts', 'kantu_falls'))

LEDGE = (0xD5, 0x87, 0xD6)            # General's grass ledge (hop south): left end, middle, right end
SIGN = 0x03                           # General's wooden sign


def layout(weather='clear', v=2):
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
    g.rect(53, 27, W - 1, 29, '.'); g.rect(58, 27, 66, 29, '"')
    # the Lasting Flame's clearing, by the trail
    g.rect(29, 20, 40, 29, '.')
    # ---- the north-west: a lagoon full of broken pack ice, and the Cursed Shrine on its far shore. Trees close its west and east
    # sides, so the only way to the far shore is over the ice
    g.rect(6, 7, 20, 17, '~'); g.rect(5, 18, 21, 20, 's'); g.rect(6, 5, 20, 6, 's'); g.rect(5, 1, 21, 4, '.')
    g.rect(13, 21, 14, 37, 'p'); g.rect(12, 21, 15, 21, 's')
    # ---- the Power Spot, deep in the forest: reached only through the Strange Cave; a ledge takes you back down to the trail
    g.blob(28, 12, 6, 5, '.'); g.rect(26, 17, 27, 19, '.')
    # ---- the rain gully up to the Power Tree
    g.rect(40, 12, 42, 29, '.')
    g.rect(36, 2, 50, 11, '.'); g.rect(37, 1, 48, 1, '.')
    # ---- the north-east: past the mirage trees, bare hills, the dead trees, the Giant Stump and the volcano
    g.rect(54, 9, W - 1, 19, '.'); g.rect(56, 8, 70, 9, '.')
    MIRAGE = [(x, y) for y in range(20, 25) for x in range(56, 60)]              # looks like the rest of the forest
    g.rect(64, 20, 65, 24, '.')                                                   # the way back down (a ledge at its top)
    ledge_ne = (64, 20)
    # ---- weather
    if weather == 'sun':
        for x, y in MIRAGE: g.c[y][x] = '.'
    ids, col = g.cells()
    # ---- the volcano: General's mountain rock in shelves rising north, at the top right
    import cliffs as C
    C.W = W
    lv = [C.prof((0, -1), (56, 7), (60, 8), (66, 9)), C.prof((0, -1), (56, 6), (60, 7), (66, 8)),
          C.prof((0, -1), (60, 4), (63, 5), (68, 6)), C.prof((0, -1), (60, 3), (63, 4), (68, 5)),
          C.prof((0, -1), (64, 1), (67, 2)), C.prof((0, -1), (64, 0), (67, 1))]
    m = C.M(H, lv, ids)
    vol = m.build()
    for y in range(H):
        for x in range(W):
            if m.at(x, y) > 0: ids[y][x] = vol[y][x]; col[y][x] = K.SOLID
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
    fx, fy = 33, 22; st(fx, fy, Pc['flame']); tags.append((fx + 1, fy + 3, '1', 'Lasting Flame'))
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
    # the volcano's smoke
    smoke = pieces_smoke()
    people += [(65, 2, smoke), (67, 1, smoke), (66, 0, smoke)]
    tags.append((66, 4, '6', 'volcano'))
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
    tags += [(17, 40, 'A', 'camp'), (41, 21, 'R', 'rain'), (57, 22, 'S', 'sun'), (13, 12, 'H', 'hail'), (2, 43, 'L', 'landing'),
             (70, 25, 'V', 'village'), (30, 7, 'F', 'Faraway (B)'), (62, 16, 'F', 'Faraway (A)')]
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
          'A': (140, 220, 255), 'R': (120, 170, 255), 'S': (255, 230, 90), 'H': (220, 240, 255), 'L': (160, 255, 160), 'V': (160, 255, 160), 'F': (240, 150, 255)}


def picture(weather='clear', s=2, v=2, tags=True):
    ids, col, people, tg, S = layout(weather, v)
    im = K.draw(ids, S.pair, people)
    im = K.scale(im, s)
    if tags: K.marks(im, [(x, y, l, TAGCOL[l]) for x, y, l, _ in tg], s, r=10)
    return im, ids, col, S


LANDING, VILLAGE = (5, 44), (71, 25)
PLACES = {'Lasting Flame': (34, 26), 'Power Tree': (42, 9), 'Giant Stump (its hollow)': (62, 16), 'Cursed Shrine': (12, 5), 'Power Spot': (29, 12),
          'coral beach': (30, 50), 'camp': (16, 41)}
LINKS = {(12, 4): (24, 11), (24, 10): (12, 5)}                    # the Strange Cave: in at the Cursed Shrine's door, out at the Power Spot's


def walk(weather):
    """squares reachable from the landing by the game's rules: trees, rocks and people's squares solid, Surf on water, ledges only
    jumped south, the Strange Cave as a link from the Cursed Shrine's door to the Power Spot's mound (and back)"""
    ids, col, people, tags, S = layout(weather)
    led = {(x, y) for y in range(H) for x in range(W) if ids[y][x] in LEDGE}
    def ok(x, y): return 0 <= x < W and 0 <= y < H and col[y][x][0] == 0
    def step(x, y):
        for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            a, b = x + dx, y + dy
            if (a, b) in led:
                if dy == 1 and ok(a, b + 1) and (a, b + 1) not in led: yield (a, b + 1)
                continue
            if ok(a, b): yield (a, b)
        for k, v in LINKS.items():
            if (x, y) == (k[0], k[1] + 1) or (x, y) == k: yield v
    def reach(start):
        seen, q = {start}, [start]
        while q:
            c = q.pop()
            for n in step(*c):
                if n not in seen: seen.add(n); q.append(n)
        return seen
    r = reach(LANDING)
    back = [c for c in r if LANDING not in reach(c)] if len(r) < 4000 else []
    return r, back


def check():
    out = []
    for w in ('clear', 'sun', 'rain', 'hail'):
        r, back = walk(w)
        got = [k for k, p in PLACES.items() if p in r]
        out.append((w, VILLAGE in r, got, len(back)))
        print('%-5s village %-5s  shut in: %d  reaches: %s' % (w, VILLAGE in r, len(back), ', '.join(got)))
    return out


if __name__ == '__main__' and 'check' in sys.argv:
    check(); sys.exit()

if __name__ == '__main__':
    im, ids, col, S = picture('clear')
    im.save('/private/tmp/claude-501/s/020118220815/scratchpad/forest.png')
