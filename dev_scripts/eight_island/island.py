"""Eight Island, three layouts on the strip of sea that FireRed left unused as "Sevii Isle 8" (84 x 20, deleted from Orchid in
8ee39561d7). Read only: nothing here writes to a map, a script or a tileset. Every square is a metatile that the Sevii maps already
use (General + gTileset_SeviiIslands), cut the way dev_scripts/sevii/nine_island.py and sea.py cut them.

usage: .venv/bin/python -B dev_scripts/eight_island/island.py      -> dev_scripts/eight_island/mockups/island_*.png
"""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', 'sevii'))
sys.path.insert(0, os.path.join(HERE, '..', 'kantu_falls'))
from sea import *                                                     # noqa: E402,F403  (sv, Tiles, draw, stamp, piece ...)
import cliffs as C                                                    # noqa: E402
HERE = os.path.dirname(os.path.abspath(__file__))                    # sv's HERE came in with the import
OUT = os.path.join(HERE, 'mockups')
W = 84
C.W = W
N = -9
T = Tiles('sevii_islands')
GRASS, FLOWER, SIGN = 1, 4, 3
PATH = {'nw': 0x118, 'n': 0x119, 'ne': 0x11A, 'w': 0x120, 'c': 0x121, 'e': 0x122, 'sw': 0x128, 's': 0x129, 'se': 0x12A}
TREE = [[0x1D4, 0x1D5], [0x1DC, 0x1DD]]
K = 3                                                                 # the owner asked for 3x


def wide(name, n):
    """a traditional house n squares wide (odd): its middle columns repeated, no new tiles"""
    p = piece(name); extra = (n - 5) // 2
    return [r[:1] + [r[1]] * (1 + extra) + [r[2]] + [r[3]] * (1 + extra) + r[4:] for r in p]


def road(g, cells, ok=(GRASS,)):
    cells = {c for c in cells if g[c[1]][c[0]] in ok}
    for x, y in cells:
        f = lambda a, b: (a, b) in cells or g[b][a] in (0xAF, 0xCF)  # noqa: E731
        k = ('' if f(x, y - 1) else 'n') + ('' if f(x, y + 1) else 's') + ('' if f(x - 1, y) else 'w') + ('' if f(x + 1, y) else 'e')
        g[y][x] = PATH.get(k[:2]) or PATH.get(k[:1]) or 0x121
    return cells


def lane(*boxes):
    return {(x, y) for x0, y0, x1, y1 in boxes for x in range(x0, x1 + 1) for y in range(y0, y1 + 1)}


def tree(g, *pts):
    for x, y in pts:
        if all(g[y + j][x + i] in (GRASS, FLOWER) for i in (0, 1) for j in (0, 1)): stamp(g, x, y, TREE)
        else: print('  tree in the way at', x, y)


def frame(s, gaps=()):
    """the strip's own reefs: along the top, down the left side, along the bottom to x 71, and the corner at the bottom right"""
    pts = [(x, 0) for x in range(0, 83, 2)] + [(0, y) for y in range(2, 17, 2)] + [(x, 18) for x in range(2, 71, 2)] + [(72, 15), (74, 15), (76, 15), (78, 15), (72, 17)]
    for x, y in pts:
        if not any(a <= x <= b and c <= y <= d for a, b, c, d in gaps): s.reef((x, y))


def corner(g):
    """the rock in the bottom right corner of the picture, as a whole islet: in the picture it runs off the map's edge, where the
    camera would show plain sea beyond a cut rock"""
    s = Sea(W, len(g)); s.g = g; s.islet(blob((78, 11, 4), (77, 12, 5), (77, 13, 5), (78, 14, 3)))


def harbour(g, x, y):
    """the ferry terminal, with its sill on the last planks; x is the pier's left plank"""
    stamp(g, x - 1, y - 1, piece('sill')); stamp(g, x - 2, y, piece('harbour'))


# ---------------------------------------------------------------------------------------------------------- the back of the island
E = 8                                     # rows added to the north: the island runs further up, as the owner asked
BAND = 6                                  # rows of trees across the top: the camera never shows past the island's back
REEF = (0x150, 0x151, 0x158, 0x159)
SPIRE = (0x175, 0x176, 0x17D, 0x17E)
LABS = []                                 # (x, y) of the Fossil Lab in the layout being built; drawn from lab_exterior.py
BLOCK = set()
PROPS = []                                # (piece, x, y): the owner's supplied pieces (supplied.py), drawn over the ground


def prop(g, name, x, y):
    """one of the owner's pieces (palms, parasols, the boat, a bench), cut as is and remapped: solid, drawn over the ground"""
    sys.path.insert(0, HERE)
    from supplied import piece as cut
    im = cut(name)
    for j in range(im.height // 16):
        for i in range(im.width // 16): BLOCK.add((x + i, y + j))
    PROPS.append((name, x, y))


DOORS = []


def door(g, n, x, y):
    """stamp a building and note its door, in the middle column of its lowest row of wall (the houses carry a row of their own
    grass in front, the Center doesn't)"""
    p = n if isinstance(n, list) else piece(n); stamp(g, x, y, p)
    low = len(p) - (2 if all(v == GRASS for v in p[-1]) else 1)
    DOORS.append((n if isinstance(n, str) else 'house', x + len(p[0]) // 2, y + low))


def walk(g, people):
    """the squares the player can walk to, on foot only, from where they stand in the mockup (off the ferry)"""
    h, w = len(g), len(g[0]); wet = {WATER, 0x14E, 0x14F}
    start = [(x, y) for s, x, y, _ in people if s.startswith('brendan')][0]
    ok = lambda x, y: g[y][x] in GROUND and g[y][x] not in wet and (x, y) not in BLOCK  # noqa: E731
    seen, q = {start}, [start]
    while q:
        x, y = q.pop()
        for a, c in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
            if 0 <= a < w and 0 <= c < h and (a, c) not in seen and ok(a, c): seen.add((a, c)); q.append((a, c))
    return seen


def doors_ok(g, people):
    """every door's front square must be one the player can walk to (no Surf) from the ferry"""
    seen = walk(g, people)
    return [(n, x, y) for n, x, y in DOORS if (x, y + 1) not in seen]


def lab(g, x, y):
    """the Fossil Lab: FireRed's Cinnabar Lab made to fit (lab_exterior.py), 7 x 4, the door at the bottom of the middle column"""
    for j in range(4):
        for i in range(7): g[y + j][x + i] = GRASS; BLOCK.add((x + i, y + j))
    LABS.append((x, y)); DOORS.append(('lab', x + 3, y + 3))


def grow_north(g, m, people, notes):
    """E more rows on top. Land columns carry on north as the cliffs drew row 0 (grass, crag or cliff face); the sea carries on
    with its reef frame. A band of trees BAND rows deep fills the grass at the top, and the water where the island's shoulders
    meet the top edge is reefed over, so nothing the player can reach is within view of the map's edge where land meets it"""
    w = len(g[0]); row = [(GRASS if v in (0x1D4, 0x1D5, 0x1DC, 0x1DD) else v) if m.h[0][x] else WATER for x, v in enumerate(m.row0)]
    for y in (0, 1):
        for x in range(w):
            if g[y][x] in REEF: g[y][x] = WATER                     # the old top frame, now open water
    new = [list(row) for _ in range(E)] + g
    s = Sea(w, len(new)); s.g = new
    shoulders = [x + 1 for x in range(w - 1) if (row[x] == WATER) != (row[x + 1] == WATER)]
    for x in range(0, w - 1, 2):
        if s.free(x, 0): stamp(new, x, 0, [[0x150, 0x151], [0x158, 0x159]])
    for y in range(2, E + 1, 2):
        if s.free(0, y): stamp(new, 0, y, [[0x150, 0x151], [0x158, 0x159]])
    for xm in shoulders:                                          # reefs packed against the cliff, no gap a Surfer fits through
        west = row[xm - 1] == WATER
        xs = range(xm - 2, xm - 12, -2) if west else range(xm, xm + 10, 2)
        for x in range(min(xs), max(xs) + 2):
            for y in range(BAND):
                if 0 <= x < w and new[y][x] in REEF: new[y][x] = WATER
        for x in xs:
            for y in range(0, BAND, 2):
                if 0 <= x < w - 1 and s.free(x, y): stamp(new, x, y, [[0x150, 0x151], [0x158, 0x159]])
        for x in range(min(xs), max(xs) + 2):                      # what the packing left: the reef frame again
            for y in (0,):
                if 0 <= x < w - 1 and s.free(x, y): stamp(new, x, y, [[0x150, 0x151], [0x158, 0x159]])
    for y in range(0, BAND, 2):
        x = 0
        while x < w - 1:
            if all(new[y + j][x + i] == GRASS for i in (0, 1) for j in (0, 1)): stamp(new, x, y, TREE); x += 2
            else: x += 1
    for x in range(w):                                             # a strip of grass a square wide left beside a cliff: shut it
        if new[BAND - 1][x] == GRASS:
            for x0 in (x, x - 1):
                if 0 <= x0 < w - 1 and all(new[BAND + j][x0 + i] == GRASS for i in (0, 1) for j in (0, 1)): stamp(new, x0, BAND, TREE); break
    global BLOCK, LABS
    BLOCK = {(x, y + E) for x, y in BLOCK}; LABS[:] = [(x, y + E) for x, y in LABS]; DOORS[:] = [(n, x, y + E) for n, x, y in DOORS]; PROPS[:] = [(n, x, y + E) for n, x, y in PROPS]
    people = tuple((p[0], p[1], p[2] + E) + tuple(p[3:]) for p in people)
    notes = tuple((n, a, b, (x, y + E)) for n, a, b, (x, y) in notes)
    return new, people, notes


def finish(g, people, notes):
    return palms(g), people, notes


# ---------------------------------------------------------------------------------------------------------- palms
def palms(g):
    """the owner: every tree on Eight Island is a palm. Billy brought them from Alola. Each 2 x 2 tree becomes grass with the owner's
    palm (supplied.py) standing on it, solid as the tree was, so the camera check doesn't change"""
    h, w = len(g), len(g[0]); n = 0
    for y in range(h - 1):
        for x in range(w - 1):
            if all(g[y + j][x + i] == TREE[j][i] for i in (0, 1) for j in (0, 1)):
                for i in (0, 1):
                    for j in (0, 1): g[y + j][x + i] = GRASS
                prop(g, 'palm', x, y); n += 1
    left = sum(1 for r in g for v in r if v in (0x1D4, 0x1D5, 0x1DC, 0x1DD))
    assert not left, 'tree squares left over: %d' % left
    return g


# ---------------------------------------------------------------------------------------------------------- a staggered border
def stagger(g, people, keep=(), seed=8):
    """the owner's ask for layout B: the border steps in and out as vanilla's does, never a straight line. Down each side the reefs
    run one, two or three deep, in runs of two to four; the forest's front edge steps the same way. `keep` boxes (x0, x1, y0, y1)
    stay open water (the ferry's way in)"""
    h, w = len(g), len(g[0]); s = Sea(w, h); s.g = g; r = [seed]
    taken = {(p[1], p[2]) for p in people}
    def rnd(n):
        r[0] = (r[0] * 1103515245 + 12345) & 0x7FFFFFFF
        return r[0] % n
    def runs(n):
        out, d = [], 1
        while len(out) < n:
            d = 1 + (d + rnd(2)) % 3; out += [d] * (2 + rnd(3))
        return out[:n]
    def put(x, y):
        cells = {(x + i, y + j) for i in (0, 1) for j in (0, 1)}
        if s.free(x, y) and not cells & taken and not any(a <= x <= b and c <= y <= e for a, b, c, e in keep):
            stamp(g, x, y, [[0x150, 0x151], [0x158, 0x159]])
    for side in ('top', 'bottom', 'left', 'right'):
        along = range(0, (w if side in ('top', 'bottom') else h) - 1, 2)
        for k, d in zip(along, runs(len(along))):
            for i in range(d):
                x, y = {'top': (k, 2 * i), 'bottom': (k, h - 2 - 2 * i), 'left': (2 * i, k), 'right': (w - 2 - 2 * i, k)}[side]
                put(x, y)
    for x, d in zip(range(0, w - 1, 2), runs(w // 2)):          # the forest's front edge: a second row of trees here and there
        if d == 3 and all(g[BAND + j][x + i] == GRASS and (x + i, BAND + j) not in BLOCK for i in (0, 1) for j in (0, 1)):
            stamp(g, x, BAND, TREE)
    return g


# ---------------------------------------------------------------------------------------------------------- the camera
GROUND = {GRASS, FLOWER, 0x121, 0xAF, 0xCF, WATER, 0x14E, 0x14F, SAND, SHALLOW, *PATH.values(), *SAND_IN_SHALLOW, *SHALLOW_IN_SEA, *range(0x3DD, 0x3E3)}
SEA_OK = {WATER, 0x14E, 0x14F, *REEF, *SPIRE}
UP, DOWN, SIDE = 5, 6, 8                 # what the camera shows round the player, with a square to spare for the scroll


def camera(g, people):
    """every square the player can reach, and those from which the screen would show the border's water beside land at the map's
    edge (the map's border is the sea, so sea at the edge is fine)"""
    h, w = len(g), len(g[0])
    ok = lambda x, y: g[y][x] in GROUND and (x, y) not in BLOCK  # noqa: E731
    seen = {(x, y) for y in range(h) for x in range(w) if g[y][x] in (WATER, 0x14E, 0x14F)} | {(p[1], p[2]) for p in people}
    q = list(seen)
    while q:
        x, y = q.pop()
        for a, b in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
            if 0 <= a < w and 0 <= b < h and (a, b) not in seen and ok(a, b): seen.add((a, b)); q.append((a, b))
    bad_edge = {(x, y) for y in range(h) for x in range(w) if (x in (0, w - 1) or y in (0, h - 1)) and g[y][x] not in SEA_OK}
    bad = set()
    for x, y in seen:
        if any((min(max(a, 0), w - 1), min(max(b, 0), h - 1)) in bad_edge
               for a in range(x - SIDE, x + SIDE + 1) for b in range(y - UP, y + DOWN + 1) if not (0 <= a < w and 0 <= b < h)):
            bad.add((x, y))
    return seen, bad


def land(H, base, lv, stairs=(), raise_=()):
    m = C.M(H, lv, base)
    for y in range(H):
        for x in range(W):
            if m.h[y][x] == 1 and m.kind(x, y) != 'c': m.surf[x, y] = 'g'          # the crag above stays bare rock
    for x0, x1, y0, y1 in stairs: C.stairs(m, x0, x1, y0, y1)
    g = m.build()
    m.row0 = list(g[0])                                                # row 0 before anything stands on it: grow_north copies it
    for y in range(H):
        for x in range(W):
            if g[y][x] in (0x1CE, 0x1CF): g[y][x] = GRASS
    if m.warn: print('  cliff warnings', m.warn[:6])
    return m, g


# ---------------------------------------------------------------------------------------------------------- layout A
def layout_a():
    """A: the islet grows where it is. One raised island in the middle of the strip, the old L of rock kept as a crag on top.
    The ferry docks on the south side; the dive spot is the dark water west of the island, off Billy's beach"""
    H = 20; s = Sea(W, H); frame(s, gaps=[(32, 70, 0, 1), (42, 54, 18, 19)]); LABS.clear(); BLOCK.clear(); PROPS.clear(); DOORS.clear()
    s.sandbar(blob((27, 9, 6), (26, 10, 8), (26, 11, 9), (26, 12, 10), (28, 13, 14), (33, 14, 9)))   # Billy's beach
    s.dive(blob((15, 7, 5), (14, 8, 7), (14, 9, 7), (14, 10, 7), (15, 11, 5)))          # over the ruins
    s.reef((8, 6), (22, 13), (11, 13), (62, 16), (66, 13), (76, 4), (79, 8))
    s.spire((24, 4), (70, 9))
    lv = [C.prof((0, N), (33, 6), (35, 10), (37, 12), (41, 13), (44, 12), (55, 13), (60, 12), (63, 10), (66, 7), (68, 4), (70, N)),
          C.prof((0, N), (46, 3), (48, 5), (50, 6), (56, 5), (58, 3), (60, N))]
    m, g = land(H, s.g, lv, stairs=[(38, 39, 12, 12), (47, 49, 12, 12)])
    corner(g)
    harbour(g, 47, 15)
    stamp(g, 47, 13, [[0x3E0, 0x3E1, 0x3E2]])
    put = lambda n, x, y: door(g, n, x, y)  # noqa: E731
    put('hut', 34, 4)                                                                    # Billy's house, nearest the beach
    put('centre', 41, 4)
    lab(g, 51, 6)                                                                        # the Fossil Lab, under the crag
    put('dark', 60, 4)
    road(g, lane((37, 9, 38, 10), (37, 10, 61, 10), (38, 11, 39, 11), (43, 9, 43, 9), (47, 10, 49, 11), (54, 10, 54, 10), (62, 8, 62, 10)))
    tree(g, (33, 4), (39, 0), (45, 0), (64, 3), (64, 5), (58, 0))
    for x, y in ((40, 7), (46, 7), (59, 8), (66, 6), (56, 11), (40, 12), (59, 11)): g[y][x] = FLOWER if g[y][x] == GRASS else g[y][x]
    g[11][45] = SIGN
    for n, x, y in (('parasol_blue', 33, 10), ('parasol_green', 27, 11), ('palm_sand', 38, 12), ('boat', 31, 13), ('bench', 51, 11)): prop(g, n, x, y)
    people = (('old_man', 30, 10, 'Billy, out on his beach'), ('scientist', 54, 11, 'a Lab scientist, outside'), ('fisherman', 32, 12, 'an angler'),
              ('little_girl', 58, 9, 'islander'), ('woman_2', 44, 8, 'islander'), ('swimmer_m', 20, 6, 'Swimmer'), ('swimmer_f', 66, 11, 'Swimmer'),
              ('sailor', 48, 16, 'the old sailor'), ('brendan/walking', 48, 12, 'the player'))
    notes = ((1, "Billy Billions' house", 'Nearest the beach. He watches the dive spot from his window.', (37, 3.4)),
             (2, 'The Pokémon Center', 'For a rest between dives.', (43, 3.4)),
             (3, 'The Fossil Lab', 'Cinnabar\'s Lab, made to fit (option 1 shown), under the old crag.', (54.5, 5.4)),
             (4, 'A house', 'Placeholder islanders.', (62, 3.4)),
             (5, 'The ferry terminal', 'The same one as on every island. The reef along the bottom opens for it.', (48, 14.6)),
             (6, 'The dive spot', 'Dark water over the Abyssal Ruins. Dive here.', (17, 6.2)),
             (7, "Billy's beach", 'Steps down from the village. Swimmers practise off it.', (30, 8.4)))
    return finish(*grow_north(g, m, people, notes))


# ---------------------------------------------------------------------------------------------------------- layout B
def layout_b():
    """B: a cove. The strip grows ten rows south and the island wraps round a bay; the dive spot is inside it, so the ruins lie
    under the island's own harbour water. Billy's house stands on the bay's sand. The ferry docks outside the bay, on the east"""
    H = 30; s = Sea(W, H); LABS.clear(); BLOCK.clear(); PROPS.clear(); DOORS.clear()
    pts = [(x, 0) for x in range(0, 83, 2) if not 30 <= x <= 70] + [(0, y) for y in range(2, 27, 2)] + [(x, 28) for x in range(2, 83, 2) if not 56 <= x <= 66]
    for p in pts: s.reef(p)
    s.sandbar(blob((40, 18, 9), (38, 19, 13), (39, 20, 11)))                            # the bay's beach
    s.dive(blob((40, 23, 9), (39, 24, 11), (39, 25, 11), (40, 26, 9)))                  # the bay, over the ruins
    s.reef((12, 8), (20, 18), (8, 22), (76, 24), (78, 8), (72, 20))
    s.spire((24, 12), (34, 25), (54, 25))
    lv = [C.prof((0, N), (30, 8), (32, 14), (34, 22), (36, 24), (38, 16), (52, 16), (54, 24), (56, 23), (58, 17), (64, 16), (68, 12), (70, 6), (72, N)),
          C.prof((0, N), (44, 4), (46, 6), (48, 7), (54, 6), (56, 4), (58, N))]
    m, g = land(H, s.g, lv, stairs=[(44, 46, 16, 16)])
    harbour(g, 61, 23)
    stamp(g, 61, 17, [[0x3DD, 0x3DE, 0x3DF], [0x3E0, 0x3E1, 0x3E2], [0x3DD, 0x3DE, 0x3DF], [0x3E0, 0x3E1, 0x3E2], [0x3DD, 0x3DE, 0x3DF]])
    put = lambda n, x, y: door(g, n, x, y)  # noqa: E731
    put('hut', 38, 8)                                                                    # the Fossil Lab's neighbours
    put('centre', 58, 8)
    lab(g, 47, 8)                                                                        # the Fossil Lab, under the crag
    put('dark', 32, 11)                                                                  # Billy's: one row up, so the row in front of his door joins the village
    road(g, lane((34, 13, 66, 14), (49, 12, 49, 13), (40, 12, 40, 13), (60, 12, 60, 13), (44, 14, 46, 15), (61, 14, 63, 16), (34, 15, 35, 21)))
    tree(g, (36, 4), (40, 2), (60, 3), (64, 6), (66, 9), (31, 9), (55, 16), (57, 18), (52, 19))
    for x, y in ((44, 12), (56, 12), (66, 12), (38, 15), (57, 15)): g[y][x] = FLOWER if g[y][x] == GRASS else g[y][x]
    g[15][47] = SIGN
    for n, x, y in (('parasol_blue', 39, 18), ('parasol_green', 49, 18), ('palm_sand', 41, 18), ('palm', 56, 12), ('bench', 52, 12)): prop(g, n, x, y)
    people = (('old_man', 43, 20, 'Billy, on the bay'), ('scientist', 50, 13, 'a Lab scientist'), ('fisherman', 47, 21, 'an angler'),
              ('little_girl', 38, 14, 'islander'), ('woman_2', 64, 14, 'islander'), ('swimmer_m', 26, 20, 'Swimmer'), ('swimmer_f', 70, 22, 'Swimmer'),
              ('sailor', 62, 24, 'the old sailor'), ('brendan/walking', 45, 17, 'the player'))
    notes = ((1, "Billy Billions' house", 'At the west end of the village, over the bay, with a path along the west arm.', (34, 10.4)),
             (2, 'The Fossil Lab', 'Cinnabar\'s Lab, made to fit (option 1 shown), under the crag.', (50.5, 7.4)),
             (3, 'The Pokémon Center', 'By the road to the pier.', (60, 7.4)),
             (4, 'A house', 'Placeholder islanders.', (40, 7.4)),
             (5, 'The ferry terminal', 'Outside the bay, at the end of a long pier on the east arm.', (62, 22.6)),
             (6, 'The bay', 'Dark water inside the arms of the island: the ruins are under it.', (44, 22.2)),
             (7, 'The beach', 'Steps down from the village to the bay.', (45, 17.4)))
    g, people, notes = grow_north(g, m, people, notes)
    return finish(stagger(g, people, keep=[(54, 70, 28, 38)]), people, notes)


# ---------------------------------------------------------------------------------------------------------- layout C
def layout_c():
    """C: two islands, as in the picture. The village grows from the islet; Billy lives alone on the rock in the bottom right
    corner, grown into a small island of its own, over a wooden bridge. The dive spot is between the two"""
    H = 20; s = Sea(W, H); frame(s, gaps=[(36, 62, 0, 1), (44, 52, 18, 19), (70, 80, 14, 19)]); LABS.clear(); BLOCK.clear(); PROPS.clear(); DOORS.clear()
    s.sandbar(blob((66, 13, 6), (65, 14, 7), (65, 15, 6)))
    s.dive(blob((61, 3, 5), (60, 4, 7), (60, 5, 7), (61, 6, 5)))                        # between the village and Billy's island
    s.reef((10, 6), (20, 12), (28, 4), (30, 14), (74, 5), (78, 9))
    s.spire((14, 10), (24, 8))
    lv = [C.prof((0, N), (37, 6), (39, 10), (41, 12), (44, 13), (53, 12), (56, 10), (58, 7), (59, 4), (61, N), (70, N), (71, N)),
          C.prof((0, N), (46, 3), (48, 5), (50, 6), (54, 5), (56, 3), (57, N))]
    m, g = land(H, s.g, lv, stairs=[(47, 49, 13, 13)])
    # Billy's island: the corner rock, grown, with grass on top
    isle = blob((73, 7, 8), (72, 8, 10), (72, 9, 10), (72, 10, 10), (72, 11, 10), (72, 12, 10), (73, 13, 9), (73, 14, 9), (74, 15, 7))   # clear of the edges
    for x, y in isle: g[y][x] = WATER
    s2 = Sea(W, H); s2.g = g; s2.islet({c for c in isle if c[0] < W})
    for x, y in isle:
        if x < W and g[y][x] == ROCK and 8 <= y <= 14 and 73 <= x <= 80: g[y][x] = GRASS
    harbour(g, 47, 15)
    for x in range(58, 72): g[11][x] = 0x3DE if g[11][x] in (WATER,) or True else g[11][x]   # a plank walk over to Billy's
    put = lambda n, x, y: door(g, n, x, y)  # noqa: E731
    put('centre', 39, 5); lab(g, 46, 7)
    put('hut', 75, 8)                                                                    # Billy's
    road(g, lane((40, 10, 57, 11), (48, 11, 48, 12), (41, 9, 41, 10), (49, 11, 49, 11)))
    tree(g, (37, 3), (44, 0), (55, 0), (55, 5), (73, 9))
    for x, y in ((45, 6), (54, 9), (57, 9), (80, 13), (73, 13)): g[y][x] = FLOWER if g[y][x] == GRASS else g[y][x]
    for n, x, y in (('parasol_blue', 69, 13), ('palm_sand', 79, 9), ('palm', 43, 8), ('bench', 55, 9)): prop(g, n, x, y)
    people = (('old_man', 77, 13, 'Billy, at home'), ('scientist', 50, 12, 'a Lab scientist'), ('fisherman', 67, 14, 'an angler'),
              ('little_girl', 44, 11, 'islander'), ('swimmer_m', 18, 6, 'Swimmer'), ('swimmer_f', 64, 8, 'Swimmer'),
              ('sailor', 48, 16, 'the old sailor'), ('brendan/walking', 48, 12, 'the player'))
    notes = ((1, 'The Pokémon Center', 'Top of the village.', (41, 4.4)),
             (2, 'The Fossil Lab', 'Cinnabar\'s Lab, made to fit (option 1 shown).', (49.5, 6.4)),
             (3, 'The plank walk', 'Navel Rock planks, the same as the bridges on the other islands, over to Billy.', (64, 10.4)),
             (4, "Billy Billions' island", 'The rock in the corner of the picture, grown into an islet, with one house and a beach.', (77, 7.4)),
             (5, 'The ferry terminal', 'South of the village.', (48, 14.6)),
             (6, 'The dive spot', 'Between the two islands, north of the plank walk.', (63, 2.2)))
    return finish(*grow_north(g, m, people, notes))


# ---------------------------------------------------------------------------------------------------------- drawing
def prototype():
    """the picture the owner sent: FireRed's Sevii Isle 8, as it was, drawn in FireRed's tiles"""
    sys.path.insert(0, HERE)
    from frlg import FTiles
    g = old('data/layouts/Prototype_SeviiIsle_8_Frlg/map.bin', W)
    im = draw(g, FTiles('celadon_city_frlg', 'general_frlg'))
    bg = Image.new('RGBA', im.size, (82, 123, 222, 255)); bg.alpha_composite(im)
    return bg


def picture(g, people=(), option=1):
    sys.path.insert(0, HERE)
    from lab_exterior import lab_image
    im = draw(g, T).convert('RGBA'); art = lab_image(option)
    for x, y in LABS: im.alpha_composite(art, (x * 16, y * 16))
    from supplied import piece as cut
    for n, x, y in PROPS: im.alpha_composite(cut(n), (x * 16, y * 16))
    for p in people: person(im, p[0], p[1], p[2])
    return im


def sheet(name, title, sub, g, people, notes, right=None):
    im = picture(g, people)
    im = im.convert('RGB').resize((im.width * K, im.height * K), 0)
    pad = 40; o = Image.new('RGB', (im.width + pad * 2, im.height + 170 + 60 + 34 * ((len(notes) + 1) // 2) * 2), BG); d = ImageDraw.Draw(o)
    d.text((pad, 24), title, font=font(52, True), fill=INK); d.text((pad, 92), sub, font=font(26), fill=SOFT)
    o.paste(im, (pad, 150))
    for n, head, body, (x, y) in notes: pin(d, int(pad + x * 16 * K), int(150 + y * 16 * K), n, r=20)
    y0 = 150 + im.height + 30; colw = (o.width - pad * 2) // 2
    for i, (n, head, body, _) in enumerate(notes):
        x = pad + (i % 2) * colw; y = y0 + (i // 2) * 74
        pin(d, x + 20, y + 18, n, r=18); d.text((x + 52, y), head, font=font(28, True), fill=GOLD); d.text((x + 52, y + 36), body, font=font(23), fill=SOFT)
    o.save(os.path.join(OUT, name)); print(name, o.size)


def main():
    os.makedirs(OUT, exist_ok=True)
    p = prototype().convert('RGB'); p = p.resize((p.width * K, p.height * K), 0)
    o = Image.new('RGB', (p.width + 80, p.height + 190), BG); d = ImageDraw.Draw(o)
    d.text((40, 24), "The owner's picture: FireRed's unused \"Sevii Isle 8\"", font=font(52, True), fill=INK)
    d.text((40, 92), 'LAYOUT_PROTOTYPE_SEVII_ISLE_8, 84 x 20, never used by FireRed; Orchid deleted it with the other FRLG maps (8ee39561d7). Drawn here in its own FireRed tiles, at 3x.', font=font(26), fill=SOFT)
    o.paste(p, (40, 150)); o.save(os.path.join(OUT, 'island_0_the_picture.png')); print('island_0', o.size)
    checks = []
    for k, (f, t, sub) in enumerate(((layout_a, 'Layout A: the islet grows where it is (84 x 28)', 'One island in the middle of the strip, eight rows taller than the picture, wooded at the back; the old L of rock kept as a crag. Ferry on the south, the dive spot off Billy\'s beach.'),
                                     (layout_b, 'Layout B: a cove (84 x 38: ten rows added to the south, eight to the north)', 'The owner\'s pick. The island wraps round a bay, and the ruins lie under the bay. The pier runs out from the east arm. The border steps in and out.'),
                                     (layout_c, 'Layout C: two islands, as in the picture (84 x 28)', 'The village on the islet, and Billy alone on the corner rock, over a plank walk. The dive spot is between them.'))):
        print(f.__name__); g, people, notes = f()
        seen, bad = camera(g, people); print('  camera: %d squares reachable, %d see past the edge' % (len(seen), len(bad)))
        shut = doors_ok(g, people); print('  doors you can walk to: %d of %d' % (len(DOORS) - len(shut), len(DOORS)), shut)
        sheet('island_%s.png' % 'ABC'[k], t, sub + ' Camera check: %d of %d reachable squares see past the edge.' % (len(bad), len(seen)), g, people, notes)
        checks.append(('ABC'[k], g, seen, bad, list(LABS)))
        if k == 0: lab_pair(g, people)
    camera_sheet(checks)


def lab_pair(g, people):
    """the Fossil Lab in place on layout A, in both options"""
    (x, y), = LABS; box = ((x - 5) * 16, (y - 3) * 16, (x + 12) * 16, (y + 7) * 16)
    ims = [picture(g, people, o).convert('RGB').crop(box) for o in (1, 2)]
    ims = [i.resize((i.width * K, i.height * K), 0) for i in ims]
    o = Image.new('RGB', (ims[0].width * 2 + 120, ims[0].height + 200), BG); d = ImageDraw.Draw(o)
    d.text((40, 24), 'The Fossil Lab on Eight Island (layout A), both options', font=font(46, True), fill=INK)
    d.text((40, 86), 'At 3x, V2 of each (lab_exterior_options.png has V1 beside V2). Option 1 is what the island sheets show.', font=font(24), fill=SOFT)
    for i, (im, cap) in enumerate(zip(ims, ('Option 1: Sea-glass', 'Option 2: Straits jade'))):
        d.text((40 + i * (im.width + 40), 140), cap, font=font(26, True), fill=GOLD); o.paste(im, (40 + i * (im.width + 40), 180))
    o.save(os.path.join(OUT, 'island_lab_options.png')); print('island_lab_options.png', o.size)


def camera_sheet(checks):
    """what the camera can show from every square the player can reach: green = fine, red = the screen would show the border's
    sea beside land cut off at the map's edge"""
    k = 2; ims = []
    for name, g, seen, bad, labs in checks:
        LABS[:] = labs; im = picture(g); ov = Image.new('RGBA', im.size, (0, 0, 0, 0)); d = ImageDraw.Draw(ov)
        for x, y in seen: d.rectangle((x * 16, y * 16, x * 16 + 15, y * 16 + 15), fill=(255, 64, 64, 150) if (x, y) in bad else (90, 255, 120, 60))
        im.alpha_composite(ov); ims.append((name, len(seen), len(bad), im.convert('RGB').resize((im.width * k, im.height * k), 0)))
    wd = max(i[3].width for i in ims) + 80; ht = 170 + sum(i[3].height + 70 for i in ims)
    o = Image.new('RGB', (wd, ht), BG); d = ImageDraw.Draw(o)
    d.text((40, 24), 'Camera check: can the player see past the island?', font=font(46, True), fill=INK)
    d.text((40, 86), 'Green: every square the player can reach on foot or by Surf. Red: from there the screen (%d squares up, %d down, %d each side, with the scroll) would show the border\'s sea beside land at the map\'s edge.' % (UP, DOWN, SIDE), font=font(21), fill=SOFT)
    y = 150
    for name, n, b, im in ims:
        d.text((40, y), 'Layout %s: %d reachable, %d red' % (name, n, b), font=font(26, True), fill=GOLD if not b else (255, 96, 96)); o.paste(im, (40, y + 40)); y += im.height + 70
    o.save(os.path.join(OUT, 'island_camera_check.png')); print('island_camera_check.png', o.size)


if __name__ == '__main__':
    main()
