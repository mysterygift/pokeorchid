"""The six outdoor Night Safari maps as Boards (round 1 of the mockups).

World layout (map corners in world cells; the trails only connect to each other):
    Plaza (0, 0) 36x28 | Riverbank (-44, 0) 44x36 | Rainforest (0, -36) 44x36 | Grassland (36, 0) 48x32
    Ridge (44, -36) 44x36 | Smugglers' Grove (0, -64) 40x28
Edge crossings (world): Plaza-Rainforest road x 17-18; Plaza-Riverbank and Plaza-Grassland road y 12-13;
Rainforest-Ridge road y -10..-9; Grassland-Ridge path x 70-71; Rainforest-Grove gap x 24-25.
"""
import ns
from kit import (R, bench, boardwalk_ew, boardwalk_ns, boulder, bridge_ew, bush, falls, fence_ew, feeder,
                 fire_ring, flowers, house, lamp, ledge_s, lily, log, lotus, mark, pine, reeds, rock, shelter, stump,
                 tall_face, toadstools, trailmap, tree, willow, sign, soil)


def forest_edges(b, top=2, bottom=2, left=2, right=2, kind="forest"):
    if top: b.rect("ground", 0, 0, b.w - 1, top - 1, kind)
    if bottom: b.rect("ground", 0, b.h - bottom, b.w - 1, b.h - 1, kind)
    if left: b.rect("ground", 0, 0, left - 1, b.h - 1, kind)
    if right: b.rect("ground", b.w - right, 0, b.w - 1, b.h - 1, kind)


def clear(b, x0, y0, x1, y1, v="grass"):
    b.rect("ground", x0, y0, x1, y1, v)


def carve(b, cx, cy, rx, ry, wob=.18, seed=1, v="grass"):
    b.blob("ground", cx, cy, rx, ry, v, wob, seed)


def trail(b, pts, kind="pale", w=2):
    b.line("ground", pts, w, kind)


def blob_grass(b, cx, cy, rx, ry, kind="tall", wob=.2, seed=2):
    b.blob("veg", cx, cy, rx, ry, kind, wob, seed)


def finish(b, forest="forest"):
    """after shapes and before props: hills smoothed, whole trees, no grass on rock or road"""
    b.smooth()
    for y in range(b.h):
        for x in range(b.w):
            if b.hgt[y][x] > 0 and b.ground[y][x] in ("forest", "jungle"):
                b.ground[y][x] = "grass"
    b.tidy_forest(forest)
    for y in range(b.h):
        for x in range(b.w):
            if b.veg[y][x] and (b.ground[y][x] != "grass" or b.hgt[y][x] != 0):
                b.veg[y][x] = None


def lamps_on(b, pts):
    for x, y in pts:
        lamp(b, x, y)


def scatter(b, pts, fn):
    for p in pts:
        fn(b, *p)


def tram_parked(b, x, y):
    for i in range(5):
        b.put(x + i, y, [R, ("n", "tram_%d_0" % i)], False)
        b.put(x + i, y + 1, [R, ("n", "tram_%d_1" % i)], False)


# ====================================================================== Plaza
def plaza():
    """The lodge village: a tram terminus with a parked tram and a stop, lamp-lined roads out to three trails,
    a lookout with a waterfall into a lily pond, a berry garden, the lodge and rest house on a forecourt."""
    b = ns.Board(36, 28)
    forest_edges(b, top=2, bottom=3, left=2, right=2)
    clear(b, 16, 0, 19, 1); clear(b, 0, 11, 1, 14); clear(b, 34, 11, 35, 14)
    b.blob("ground", 33, 4, 3, 3, "forest", .2, 2); b.blob("ground", 2, 23, 3, 3, "forest", .2, 4)
    b.blob("ground", 34, 24, 3, 2.5, "forest", .2, 6)
    b.rect("ground", 17, 0, 18, 13, "road")
    b.rect("ground", 0, 12, 35, 13, "road")
    b.rect("ground", 10, 14, 25, 15, "road")
    # NW: the lookout, two cells of cliff, a waterfall into the pond
    b.poly("hgt", [(2, 2), (15, 2), (15, 6), (2, 6)], 1)
    b.rect("ground", 3, 8, 12, 10, "water")
    b.rect("ground", 2, 21, 31, 22, "sand")
    b.rect("ground", 13, 16, 14, 22, "sand"); b.rect("ground", 20, 16, 21, 22, "sand")
    b.rect("ground", 14, 6, 16, 7, "sand"); b.rect("ground", 13, 7, 14, 11, "sand")
    finish(b)
    b.stair(13, 6)
    boulder(b, 4, 3)
    lotus(b, 4, 9); lily(b, 6, 10, True); lily(b, 11, 9); reeds(b, 5, 10); reeds(b, 10, 9, False)
    # NE: berry garden, trail map, trees
    soil(b, 24, 5); soil(b, 26, 5); b.veg[5][28] = "flowers"
    trailmap(b, 20, 8)
    tree(b, 22, 2); tree(b, 29, 7); pine(b, 26, 8); bush(b, 31, 10); bush(b, 23, 10)
    flowers(b, [(24, 7), (25, 7), (27, 7), (28, 4), (24, 3)])
    lamps_on(b, [(16, 4), (16, 9), (19, 6), (9, 11), (26, 11), (32, 11), (8, 16), (22, 19)])
    # the tram terminus
    tram_parked(b, 11, 14)
    shelter(b, 27, 14)
    rest = house(b, 4, 17, "rest")
    lodge = house(b, 15, 18, "lodge")
    # SE: a lotus pool by the stop
    b.rect("ground", 23, 18, 31, 19, "water")
    lotus(b, 25, 19); reeds(b, 24, 18, False); lily(b, 29, 18, True); lily(b, 30, 19)
    for x in range(22, 33, 2):
        b.veg[23][x] = "orchid"
    for x in range(4, 13, 2):
        b.veg[23][x] = "flowers"
    tree(b, 9, 18); bush(b, 2, 15); bush(b, 24, 17); bench(b, 22, 16, 2)
    mark(b, lodge[0], lodge[1], "warp", "Gate"); mark(b, rest[0], rest[1], "warp", "Rest House")
    mark(b, 27, 6, "npc", "gardener"); mark(b, 25, 17, "npc", "ranger"); mark(b, 19, 15, "npc")
    mark(b, 23, 8, "npc"); mark(b, 7, 4, "npc", "cameraman")
    mark(b, 24, 5, "berry"); mark(b, 26, 5, "berry")
    sign(b, 2, 11); sign(b, 19, 3); sign(b, 34, 11)
    b.open = [(2, 7, 15, 7)]                           # the lawn between the lookout's face and the pond
    b.starts = [(17, 0), (0, 12), (35, 12), lodge, rest, (9, 3)]
    densify(b)
    return b


# ====================================================================== Riverbank Trail
def riverbank():
    """Asian riverine forest: a river cuts off the far bank, then spreads into a lagoon with willows, lotus,
    reeds and boardwalks. The east hill's waterfall feeds a pool; the far bank's knoll, with a rare patch
    behind it, is reached over a swaying bridge from the east hill (or by Surf)."""
    b = ns.Board(44, 36)
    forest_edges(b, top=2, bottom=2, left=2, right=2)
    clear(b, 42, 10, 43, 15)
    b.blob("ground", 40, 33, 4, 3, "forest", .2, 3); b.blob("ground", 2, 31, 3, 4, "forest", .2, 5)
    # river from the north, the lagoon, out to the south
    b.rect("ground", 12, 0, 16, 9, "water")
    b.blob("ground", 14, 13, 3, 5, "water", .1, 2)
    b.blob("ground", 14, 23, 12, 5.5, "water", .12, 3)
    b.rect("ground", 15, 27, 19, 35, "water")
    # far bank knoll
    b.poly("hgt", [(2, 2), (11, 2), (11, 9), (6, 9), (6, 7), (2, 7)], 1)
    b.poly("hgt", [(3, 2), (9, 2), (9, 5), (3, 5)], 2)
    # east hill: a lookout in two steps
    b.poly("hgt", [(18, 2), (31, 2), (31, 9), (27, 9), (27, 11), (18, 11)], 1)
    b.poly("hgt", [(21, 2), (29, 2), (29, 6), (21, 6)], 2)
    # NE bluff
    b.poly("hgt", [(33, 2), (42, 2), (42, 7), (33, 7)], 1)
    b.rect("ground", 18, 13, 22, 14, "water")          # the falls' pool, draining west
    b.rect("ground", 26, 12, 43, 13, "road")
    b.rect("ground", 24, 12, 27, 19, "road"); b.rect("ground", 24, 18, 33, 19, "road")
    b.rect("ground", 32, 14, 33, 19, "road")
    trail(b, [(28, 20), (28, 26), (35, 26)], "pale"); trail(b, [(36, 8), (36, 11)], "pale")
    blob_grass(b, 6, 13, 4, 3.5, "tall", seed=5)
    blob_grass(b, 22, 16, 2, 1.5, "tall", seed=1)
    blob_grass(b, 34, 28, 6, 4, "tall", seed=7)
    blob_grass(b, 38, 9, 3, 1.5, "long", seed=2)
    blob_grass(b, 4, 23, 2, 2.5, "tall", seed=4)
    finish(b)
    b.stair(7, 8); b.stair(5, 5); b.stair(24, 10); b.stair(26, 6); b.stair(35, 6)
    bridge_ew(b, 10, 18, 4)
    shelter(b, 35, 14)
    lamps_on(b, [(29, 11), (36, 11), (41, 11), (23, 16), (31, 16), (34, 20), (25, 20)])
    tree(b, 28, 15)
    boardwalk_ew(b, 18, 26, 24)
    boardwalk_ns(b, 18, 20, 23)
    willow(b, 6, 21); willow(b, 21, 26); willow(b, 9, 25)
    scatter(b, [(4, 20), (25, 21), (23, 27), (13, 28), (3, 24)], reeds)
    scatter(b, [(11, 20), (16, 21), (22, 22), (14, 25)], lotus)
    scatter(b, [(8, 19), (17, 26), (12, 23), (15, 11)], lily)
    log(b, 30, 31, 3, mossy=True); stump(b, 26, 22); toadstools(b, 38, 23); toadstools(b, 9, 16)
    boulder(b, 39, 4); rock(b, 24, 4); bush(b, 31, 22); bush(b, 40, 18); pine(b, 2, 9)
    feeder(b, 7, 15); feeder(b, 33, 25)
    mark(b, 21, 24, "npc", "fisherman"); mark(b, 31, 28, "npc", "bug catcher"); mark(b, 40, 18, "npc", "ranger")
    mark(b, 4, 3, "item", "far bank"); mark(b, 38, 30, "hidden"); mark(b, 5, 12, "rare", "far bank patch")
    mark(b, 37, 19, "drop", "tram"); mark(b, 39, 20, "berry"); mark(b, 41, 20, "berry")
    soil(b, 39, 20); soil(b, 41, 20); sign(b, 34, 16)
    b.starts = [(43, 12), (37, 19), (25, 4), (4, 12), (5, 3), (38, 3)]
    densify(b)
    return b


# ====================================================================== Rainforest Trail
def rainforest():
    """Dense jungle canopy: trails wind and branch through ferns and long grass; two hills joined by a
    treetop walk; a stream falls from the east hill and runs south; the gap north to the grove."""
    b = ns.Board(44, 36)
    b.rect("ground", 0, 0, 43, 35, "jungle")
    # clearings
    carve(b, 9, 21, 7, 5, .2, 2)           # west clearing
    carve(b, 30, 19, 8, 4.5, .2, 3)        # middle clearing
    carve(b, 24, 10, 5, 3.5, .2, 4)        # north clearing
    carve(b, 7, 8, 6, 6, .15, 5)           # NW hill
    carve(b, 36, 7, 6, 6, .15, 6)          # NE hill
    clear(b, 10, 25, 43, 29); clear(b, 15, 29, 20, 35); clear(b, 24, 0, 25, 7)
    carve(b, 40, 22, 2.5, 4, .2, 7)
    # the road from the Plaza to the stop, then east to the Ridge
    b.rect("ground", 17, 26, 18, 35, "road"); b.rect("ground", 17, 26, 43, 27, "road")
    b.rect("ground", 12, 24, 19, 25, "road")
    # trails
    trail(b, [(10, 24), (10, 19), (5, 19), (5, 12)]); trail(b, [(10, 19), (16, 19), (16, 16), (22, 16)])
    trail(b, [(22, 16), (22, 12), (24, 12), (24, 2)]); trail(b, [(22, 16), (30, 16), (30, 22), (36, 22)])
    trail(b, [(36, 22), (40, 22), (40, 19)]); trail(b, [(30, 16), (36, 16), (36, 13)])
    # hills
    b.blob("hgt", 7, 8, 5.5, 5, 1, .1, 2); b.blob("hgt", 7, 7, 3.5, 3, 2, .1, 3)
    b.blob("hgt", 36, 7, 5.5, 5, 1, .1, 4)
    b.rect("hgt", 36, 6, 39, 8, 0)                         # the glade: a hollow in the hilltop
    # the stream from the NE hill down through the middle clearing
    b.rect("ground", 32, 12, 33, 21, "water")
    blob_grass(b, 7, 22, 4, 2.5, "long", seed=4); blob_grass(b, 13, 21, 2, 1.5, "fern", seed=1)
    blob_grass(b, 27, 20, 3, 2, "fern", seed=6); blob_grass(b, 35, 19, 2.5, 1.5, "long", seed=2)
    blob_grass(b, 25, 9, 2.5, 2, "jungle", seed=1); blob_grass(b, 41, 24, 1.5, 2.5, "long", seed=3)
    blob_grass(b, 13, 27, 2, 1, "fern", seed=8)
    b.rect("ground", 36, 6, 39, 8, "grass"); b.rect("veg", 36, 7, 39, 8, "tall")
    finish(b, "jungle")
    for x, y, t in ((7, 12, 1), (6, 9, 2), (36, 11, 1), (37, 5, 1)):
        b.stair(x, y, t)
    falls(b, 31, 11, rows=0) if False else None
    bridge_ew(b, 10, 32, 6)
    b.put(32, 18, [("tr", 0x326)], True); b.put(33, 18, [("tr", 0x326)], True)
    shelter(b, 20, 21)
    lamps_on(b, [(16, 31), (19, 33), (15, 28), (24, 28), (31, 28), (38, 28), (12, 23)])
    log(b, 26, 14, 3, mossy=True); stump(b, 28, 9, True); toadstools(b, 21, 9); toadstools(b, 38, 15)
    stump(b, 3, 22); fire_ring(b, 13, 17); log(b, 5, 25, 2); toadstools(b, 30, 23)
    feeder(b, 9, 21); feeder(b, 34, 21)
    mark(b, 24, 1, "story", "lookouts"); mark(b, 25, 1, "story")
    mark(b, 21, 25, "drop", "tram"); mark(b, 8, 18, "npc", "hex maniac"); mark(b, 38, 7, "rare", "hilltop glade")
    mark(b, 36, 7, "item", "hilltop glade"); mark(b, 3, 20, "hidden"); mark(b, 28, 17, "npc", "bug catcher")
    mark(b, 40, 20, "npc", "picnicker"); mark(b, 15, 18, "berry")
    soil(b, 15, 18); sign(b, 14, 23)
    b.starts = [(17, 35), (43, 26), (24, 0), (21, 25), (37, 7), (6, 6)]
    # the trails' last steps to the hills' stairs, which whole trees had closed: the NW trail up to (7, 12), and the
    # NE one round to (35, 11) (ns.reach with the board, as the game has its bridges)
    clear(b, 5, 13, 6, 16, "pale"); clear(b, 34, 13, 35, 13, "pale")
    b.open = [(5, 13, 6, 16), (34, 13, 35, 13)]
    densify(b, kind="jungle")
    return b


# ====================================================================== Grassland Trail
def grassland():
    """Open plains: wide grass, rock terraces in the north with ledges stepping down, a watering hole,
    a fenced paddock the tram loops round, lone trees and boulders."""
    b = ns.Board(48, 32)
    forest_edges(b, top=2, bottom=2, left=2, right=2)
    clear(b, 0, 11, 1, 14); clear(b, 34, 0, 35, 1)
    b.blob("ground", 46, 28, 4, 3, "forest", .2, 1); b.blob("ground", 1, 29, 3, 2, "forest", .2, 2)
    b.rect("ground", 0, 12, 31, 13, "road")
    b.rect("ground", 14, 12, 15, 24, "road"); b.rect("ground", 14, 23, 31, 24, "road")
    b.rect("ground", 30, 12, 31, 24, "road")
    # the north: a long terrace in two steps west of the Ridge path, a mesa east of it
    b.poly("hgt", [(2, 2), (30, 2), (30, 7), (22, 7), (22, 9), (2, 9)], 1)
    b.poly("hgt", [(6, 2), (20, 2), (20, 5), (6, 5)], 2)
    b.rect("hgt", 37, 2, 46, 10, 1)
    b.rect("hgt", 40, 5, 43, 7, 0)                          # the mesa's hollow, ringed by a rim of rock
    trail(b, [(34, 0), (34, 11)], "sand"); trail(b, [(42, 11), (42, 16), (32, 16)], "pale", 1)
    b.rect("ground", 20, 17, 25, 19, "water")
    b.rect("ground", 38, 18, 42, 20, "water")
    blob_grass(b, 8, 21, 6, 5, "tall", seed=2); blob_grass(b, 40, 22, 5.5, 5, "tall", seed=4)
    blob_grass(b, 23, 28, 8, 1.5, "tall", seed=1); blob_grass(b, 8, 11, 4, 1, "tall", seed=6)
    blob_grass(b, 42, 13, 3, 2, "long", seed=3); blob_grass(b, 26, 9, 3, 1, "tall", seed=5)
    b.rect("veg", 40, 6, 43, 7, "tall")
    finish(b)
    b.stair(28, 7); b.stair(13, 4); b.stair(42, 10); b.stair(41, 4, 1)
    # ledges from the terrace's grass strip down to the road (row 10)
    ledge_s(b, 3, 11, 10)
    fence_ew(b, 17, 28, 15); fence_ew(b, 17, 28, 21)
    shelter(b, 4, 15)
    lamps_on(b, [(12, 11), (17, 11), (25, 11), (33, 14), (33, 22), (13, 19), (21, 26),
                 (28, 26), (2, 15)])
    tree(b, 17, 17); boulder(b, 27, 17); tree(b, 5, 26); tree(b, 35, 26); tree(b, 44, 15)
    boulder(b, 10, 16); boulder(b, 43, 24); rock(b, 37, 16); boulder(b, 9, 4); rock(b, 24, 3)
    reeds(b, 38, 18); lily(b, 41, 19, True); reeds(b, 25, 19, False)
    feeder(b, 8, 22); feeder(b, 40, 24)
    mark(b, 6, 19, "drop", "tram")
    mark(b, 13, 9, "npc", "camper"); mark(b, 24, 14, "npc", "pokéfan"); mark(b, 18, 25, "npc", "ranger")
    mark(b, 3, 26, "item"); mark(b, 42, 6, "rare", "mesa hollow"); mark(b, 7, 25, "berry")
    soil(b, 7, 25); sign(b, 3, 19); mark(b, 45, 22, "hidden")
    b.starts = [(0, 12), (34, 0), (20, 3), (42, 6), (8, 3)]
    densify(b)
    return b


# ====================================================================== Ridge Trail
def ridge():
    """Himalayan foothills: a west massif climbing in three steps by switchback stairs, a gorge of forest,
    and an east massif round a hidden meadow. Swaying bridges cross the gorge: the high one is gusty and
    leads to the meadow's rim. A waterfall drops from the massif into a pool in the foothills."""
    b = ns.Board(44, 36)
    forest_edges(b, top=2, bottom=2, left=2, right=2)
    clear(b, 0, 24, 1, 29); clear(b, 26, 34, 27, 35)
    b.blob("ground", 42, 33, 4, 3, "forest", .2, 1)
    b.rect("ground", 0, 26, 9, 27, "road"); b.rect("ground", 8, 26, 11, 29, "road")
    # west massif: three steps, each smaller and pushed north-west
    b.poly("hgt", [(2, 2), (25, 2), (25, 17), (21, 17), (21, 20), (14, 20), (14, 22), (2, 22)], 1)
    b.poly("hgt", [(3, 3), (22, 3), (22, 12), (17, 12), (17, 15), (3, 15)], 2)
    b.poly("hgt", [(4, 3), (14, 3), (14, 9), (9, 9), (9, 10), (4, 10)], 3)
    # east massif round a hollow
    b.poly("hgt", [(30, 2), (42, 2), (42, 24), (37, 24), (37, 26), (30, 26)], 1)
    b.rect("hgt", 33, 6, 40, 12, 0)
    b.poly("hgt", [(31, 15), (41, 15), (41, 21), (31, 21)], 2)
    b.rect("ground", 25, 0, 29, 21, "forest")
    b.rect("ground", 11, 23, 16, 25, "water")
    trail(b, [(26, 34), (26, 28), (22, 28), (22, 24)], "sand")
    trail(b, [(26, 28), (33, 28)], "sand")
    blob_grass(b, 19, 31, 6, 2.5, "tall", seed=3); blob_grass(b, 38, 30, 3.5, 2.5, "tall", seed=5)
    blob_grass(b, 27, 23, 2, 1.5, "tall", seed=2); blob_grass(b, 6, 31, 3, 1.5, "long", seed=1)
    blob_grass(b, 36.5, 9, 3.5, 2.5, "tall", seed=4)
    finish(b)
    for x, y, t in ((5, 21, 1), (19, 14, 2), (11, 9, 3), (33, 25, 1), (36, 20, 2), (37, 5, 1)):
        b.stair(x, y, t)
    bridge_ew(b, 21, 32, 4, windy=True)
    bridge_ew(b, 24, 31, 18)
    lamps_on(b, [(2, 25), (7, 25), (12, 26), (7, 30)])
    boulder(b, 6, 5); boulder(b, 16, 8); boulder(b, 34, 17); rock(b, 19, 5); rock(b, 32, 23)
    boulder(b, 13, 31); rock(b, 32, 30); rock(b, 8, 13); rock(b, 39, 19); rock(b, 22, 16); rock(b, 5, 18)
    pine(b, 3, 31); pine(b, 29, 31); pine(b, 34, 9); pine(b, 39, 11)
    feeder(b, 18, 30); feeder(b, 38, 31)
    mark(b, 4, 28, "drop", "tram"); mark(b, 36, 9, "rare", "hidden meadow"); mark(b, 39, 7, "item")
    mark(b, 13, 18, "npc", "hiker"); mark(b, 22, 31, "npc", "black belt"); mark(b, 38, 18, "npc", "psychic")
    mark(b, 8, 5, "npc", "trader"); mark(b, 20, 10, "hidden")
    sign(b, 5, 25)
    b.starts = [(0, 26), (26, 35), (4, 28), (36, 9), (9, 5), (38, 16)]
    densify(b)
    return b


# ====================================================================== Smugglers' Grove
CRATES = [[0x32E, 0x32F, None, None, None, None, None, None, None, None, 0x32E, 0x32F],
          [0x336, 0x337, 0x32E, None, 0x32F, None, None, None, None, 0x32E, 0x336, 0x337]]


def grove():
    """The hidden clearing in a hollow under a rim of rock, reached by a dirt track through the jungle.
    Story cells stay put: crates on rows 2-3, cages on row 4, Shelly (14, 7), triggers (14-15, 10)."""
    b = ns.Board(40, 28)
    b.rect("ground", 0, 0, 39, 27, "jungle")
    clear(b, 5, 2, 24, 8)
    clear(b, 13, 8, 16, 13)
    carve(b, 18, 15, 13, 2.5, .15, 2); carve(b, 8, 20, 3, 4, .15, 3); carve(b, 16, 22, 9, 2.2, .15, 4)
    carve(b, 28, 17, 3, 5, .15, 5); carve(b, 28, 10, 2.5, 3, .15, 6); clear(b, 23, 24, 26, 27)
    trail(b, [(24, 27), (24, 22), (8, 22), (8, 15), (27, 15), (27, 9)], "sand")
    trail(b, [(14, 14), (14, 8)], "sand")
    # a rim of rock round the hollow, open at the mouth
    b.poly("hgt", [(3, 0), (27, 0), (27, 11), (17, 11), (17, 9), (13, 9), (13, 11), (3, 11)], 1)
    b.rect("hgt", 5, 2, 24, 8, 0)
    blob_grass(b, 20, 21, 3, 1.2, "long", seed=2); blob_grass(b, 30, 19, 1.5, 2, "long", seed=3)
    finish(b, "jungle")
    for x0, (r0, r1) in ((8, (0, 1)),):
        for j, row in enumerate(CRATES):
            for i, m in enumerate(row):
                if m:
                    b.put(x0 + i, 2 + j, [R, ("g", m)], False)
    for j, row in enumerate(CRATES):
        for i, m in enumerate(row):
            if m and i < 6:
                b.put(18 + i, 2 + j, [R, ("g", m)], False)
    fire_ring(b, 19, 6); log(b, 6, 6, 2); stump(b, 23, 6)
    lamp(b, 12, 8); lamp(b, 17, 8)
    mark(b, 14, 7, "story", "Shelly"); mark(b, 14, 10, "story"); mark(b, 15, 10, "story")
    for x, y in ((26, 24), (14, 22), (28, 18), (28, 11)):
        mark(b, x, y, "npc", "grunt")
    b.starts = [(24, 27), (14, 7)]
    densify(b, kind="jungle")
    return b


MAPS = {"Plaza": plaza, "Riverbank": riverbank, "Rainforest": rainforest, "Grassland": grassland,
        "Ridge": ridge}


def densify(b, kind="forest", keep=()):
    """thicken the woods, as on Gen 3 routes: every plain lawn cell becomes forest, in whole trees (column
    pairs, 2+ rows), except the cells on paths, water and grass, and a ring of one cell round people,
    feeders, signs, benches, stairs, doors and drop points, so each can still be reached and talked to"""
    near = set(b.stairs) | {(x, y + 1) for (x, y) in b.stairs} | set(keep)
    near |= {(m[0], m[1]) for m in getattr(b, "marks", [])} | set(getattr(b, "starts", []))
    for p, (stack, passable) in b.props.items():
        if b.hgt[p[1]][p[0]] == 0 and passable is not False or p in b.notes:
            near.add(p)
    near |= {(x, y + 1) for (x, y) in getattr(b, "feeders", [])}
    for x0, y0, x1, y1 in getattr(b, "open", []):
        near |= {(x, y) for x in range(x0, x1 + 1) for y in range(y0, y1 + 1)}
    def ok(x, y):
        if b.ground[y][x] != "grass" or b.hgt[y][x] or b.veg[y][x] or (x, y) in b.props:
            return False
        return not any((x + i, y + j) in near for i in (-1, 0, 1) for j in (-1, 0, 1))
    for x in range(0, b.w - 1, 2):
        col = [ok(x, y) and ok(x + 1, y) for y in range(b.h)]
        y = 0
        while y < b.h:
            if col[y]:
                y1 = y
                while y1 + 1 < b.h and col[y1 + 1]:
                    y1 += 1
                if y1 > y or y in (0, b.h - 1):
                    for yy in range(y, y1 + 1):
                        b.ground[yy][x] = b.ground[yy][x + 1] = kind
                y = y1 + 1
            else:
                y += 1
