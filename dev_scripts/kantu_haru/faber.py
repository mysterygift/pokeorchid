"""Faber Town, mocked up as mountain tops joined by bridges (60 x 56, now 42 x 38). Read only; every tile is already in its tilesets.

  road      in from Route 303 by the stairs, then down the valley floor through the middle of town, under both long bridges
  tops      Pokemon Centre and Mart (north west), station (north east), Gym (south west), houses (south east), each with stairs up
            from the valley, and all four joined in a ring by bridges
  Mt. Batok a side valley runs west and another east, each under a bridge, to a cave mouth at the foot of a crag
usage: ../../.venv/bin/python -B faber.py
"""
from lib import *
from route303 import stairs
W, H = 60, 56
FACE = {'crag': 3, 'square': 3, 'station': 4, 'gym': 5, 'houses': 2, 'perch': 4, 'needle': 3, 'stack': 2}      # rows of cliff under each top
TOPS = {   # rectangles x0, y0, x1, y1 of level ground, rims included
    'crag': [(0, 0, 59, 3), (0, 0, 14, 5), (0, 0, 8, 7), (0, 0, 6, 12), (0, 0, 5, 20), (19, 0, 34, 4), (40, 0, 48, 5), (51, 0, 59, 6), (54, 0, 59, 13), (55, 0, 59, 22),
             # and on round: the town sits in a dip, ringed by rock
             (0, 0, 1, 55), (0, 32, 3, 55), (0, 45, 5, 55), (0, 50, 13, 55), (0, 53, 59, 55), (10, 52, 22, 55),
             (58, 0, 59, 55), (56, 33, 59, 55), (54, 46, 59, 55), (47, 50, 59, 55), (40, 52, 59, 55)],
    'square': [(10, 10, 21, 20), (10, 12, 24, 20), (8, 13, 22, 19), (13, 10, 21, 20)],
    'station': [(37, 12, 50, 21), (38, 10, 48, 21), (50, 14, 52, 19)],
    'gym': [(7, 34, 20, 42), (9, 31, 23, 42), (20, 35, 25, 41), (11, 31, 18, 43)],
    'houses': [(37, 33, 51, 41), (40, 31, 50, 42), (35, 36, 38, 41)],
    'stack': [(26, 31, 28, 33)],
}
WE = [(25, 36, 17), (26, 34, 38), (4, 6, 38), (52, 55, 37)]           # bridges west to east: x0, x1, upper deck row
NS = [(20, 21, 30), (44, 22, 30)]           # north to south: left column, y0, y1
ROAD = 29
OPEN = [(25, 7, 36, 52), (1, 24, 24, 30), (36, 26, 58, 30), (16, 45, 46, 51)]     # the valley floor you can walk on
WOODS = [(25, 8, 26, 13), (34, 8, 35, 11), (25, 21, 26, 22), (34, 32, 35, 33), (26, 43, 27, 46), (36, 44, 39, 45), (6, 28, 7, 31), (52, 30, 53, 32), (34, 22, 35, 23)]
LOOKOUTS = [(1, 34, 2, 41), (57, 34, 58, 41), (15, 0, 44, 4)]                    # the only parts of the ring you can stand on
TIER = [(0, 0, 13, 1), (0, 0, 3, 4), (0, 0, 2, 17), (46, 0, 59, 1), (55, 0, 59, 4), (57, 0, 59, 19), (0, 43, 1, 55), (0, 47, 3, 55), (0, 52, 9, 55), (0, 54, 59, 55), (58, 43, 59, 55), (56, 49, 59, 55), (50, 52, 59, 55)]

def build():
    m = Map([[G] * W for _ in range(H)], [[1] * W for _ in range(H)]); top = {}; face = {}
    for n, rs in TOPS.items():
        for x0, y0, x1, y1 in rs:
            for x in range(x0, x1 + 1):
                for y in range(y0, y1 + 1): top[x, y] = n
    for (x, y), n in list(top.items()):
        for k in range(1, FACE[n] + 1):
            if (x, y + k) in top and top[x, y + k] == n: break
            if (x, y + k) not in top and y + k < H: face[x, y + k] = min(k, face.get((x, y + k), 9))
    mass = set(top) | set(face); inm = lambda x, y: (min(max(x, 0), W - 1), min(max(y, 0), H - 1)) in mass
    hi = lambda x, y: (min(max(x, 0), W - 1), min(max(y, 0), H - 1)) in face
    floor = set()
    for x, y in mass:
        l, r, u, d = not inm(x - 1, y), not inm(x + 1, y), not inm(x, y - 1), not inm(x, y + 1)
        if (x, y) in face:
            last = d or (x, y + 1) in top
            on = 0x07B if (x, y + 1) in top else 0x078
            v = on if last and l else on + 2 if last and r else on + 1 if last else 0x070 if l else 0x072 if r else 0x07C
        else:
            v = 0x068 if u and l else 0x06A if u and r else 0x069 if u else 0x070 if l else 0x072 if r else None
            if v is None and hi(x, y - 1): v = 0x071; floor.add((x, y))
            elif v is None: v = 0x071; floor.add((x, y))
        m.put(x, y, v, 0 if (x, y) in floor else 1)
    # inside every inward step of the rock's foot: General's corner pieces, or a tall face meets the grass with a square cut
    for x, y in mass:
        if m.g[y][x] in (0x071, 0x07C) and inm(x, y + 1):
            if not inm(x - 1, y + 1): m.put(x, y, 0x089, 1); floor.discard((x, y))
            elif not inm(x + 1, y + 1): m.put(x, y, 0x08A, 1); floor.discard((x, y))
    look = {(x, y) for a, b, c, e in LOOKOUTS for x in range(a, c + 1) for y in range(b, e + 1)}
    for c in floor:
        if top[c] == 'crag' and c not in look: m.solid[c[1]][c[0]] = 1
    tier = {(x, y) for a, b, c, e in TIER for x in range(a, c + 1) for y in range(b, e + 1)}
    for x, y in tier & floor:
        o = lambda a, b: 0 <= a < W and 0 <= b < H and (a, b) not in tier
        l, r, u, d = o(x - 1, y), o(x + 1, y), o(x, y - 1), o(x, y + 1)
        k = (0x06B if l else 0x06D if r else 0x06C) if u else (0x07B if l else 0x07D if r else 0x07C) if d else 0x073 if l else 0x075 if r else 0x089 if o(x - 1, y + 1) else 0x074 if o(x + 1, y + 1) else 0x071
        m.put(x, y, k, 1)
    # grass on the tops, a step in from the edge; bare rock along the rims
    turf = {c for c in floor if top[c] != 'crag' and all((c[0] + i, c[1] + j) in top and top[c[0] + i, c[1] + j] == top[c] for i in (-1, 0, 1) for j in (-1, 0, 1))}
    m.floor, m.top = floor, top
    for c in turf: m.put(*c, G, 0)
    d, l, g, s = load('FaberTown')
    def copy(x0, y0, x1, y1, X, Y):
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1): m.put(X + x - x0, Y + y - y0, g[y][x], s[y][x])
    m.copy = copy
    R = lambda x0, y0, x1, y1: [(x, y) for y in range(y0, y1 + 1) for x in range(x0, x1 + 1)]
    copy(19, 19, 23, 23, 11, 11)                      # Centre a row up, Mart a row down
    _, _, g2, s2 = load('SenokoCity')                 # the Mart whose corners are grass, not sand
    for y in range(5):
        for x in range(5): m.put(17 + x, 13 + y, g2[17 + y][25 + x], s2[17 + y][25 + x])
    copy(26, 6, 34, 11, 39, 11)                       # station
    copy(14, 8, 19, 12, 11, 32)                       # Gym
    copy(7, 20, 10, 23, 41, 35); copy(12, 20, 15, 23, 46, 33)         # houses, two rows apart
    # the valley floor, and the roads
    for c in {c for o in OPEN for c in R(*o)} - mass: m.solid[c[1]][c[0]] = 0
    m.patch([*R(12, 16, 15, 17), *R(12, 18, 23, 19), *R(22, 17, 23, 19), *R(38, 17, 49, 18), *R(14, 37, 15, 39), *R(12, 38, 24, 39), *R(36, 38, 39, 39), *R(38, 39, 47, 40), *R(46, 37, 50, 38), *R(46, 37, 47, 40)], 'sand')
    m.patch([*R(29, 7, 30, 28), *R(29, 27, 32, 28), *R(31, 27, 32, 50), *R(3, 25, 30, 26), *R(31, 27, 56, 28), *R(21, 49, 43, 50)], 'sand')
    # the square at the crossroads: Tosa Port's grey paving, open to each road it meets
    sq = set(R(25, 22, 36, 30)) - set(R(25, 22, 26, 23)) - set(R(35, 22, 36, 23)) - {(25, 30), (36, 30), (25, 29), (36, 29)}
    sand = {(x, y) for x, y in R(20, 18, 42, 36) if m.g[y][x] in range(0x118, 0x12B)}
    for x, y in sq:
        o = lambda a, b: (a, b) not in sq and (a, b) not in sand
        l, r_, u, d_ = o(x - 1, y), o(x + 1, y), o(x, y - 1), o(x, y + 1)
        m.put(x, y, 0x208 if u and l else 0x20A if u and r_ else 0x209 if u else 0x218 if d_ and l else 0x21A if d_ and r_ else 0x219 if d_ else 0x210 if l else 0x212 if r_ else 0x203, 0)
    # bridges
    for x0, x1, y in WE:
        for x in range(x0 - 1, x1 + 2):
            e = 0 if x == x0 - 1 else 2 if x == x1 + 1 else 1
            m.put(x, y, 0x3D8 + e, 0); m.put(x, y + 1, 0x3DE + e, 0)
            if x0 <= x <= x1 and m.g[y + 2][x] == G: m.put(x, y + 2, 0x3E2 if x == x0 else 0x3E3 if x == x1 else 0x3E4 if (x - x0) % 3 == 0 else 0x3E5, 0)
    for x, y0, y1 in NS:
        for y in range(y0 - 1, y1 + 2): m.put(x, y, 0x3DB, 0); m.put(x + 1, y, 0x3DD, 0)
    # Mt. Batok: a cave mouth in the cliff under each top, and stairs up
    for x, y in ((3, 23), (56, 25)): m.put(x, y - 1, 0x064, 1); m.put(x, y, 0x0A7, 0)
    stairs(m, 29, 5, 7); stairs(m, 12, 21, 23); stairs(m, 40, 22, 25); stairs(m, 21, 43, 47); stairs(m, 42, 43, 44)
    for x, y0, y1 in ((12, 24, 24), (40, 26, 26), (21, 48, 48), (42, 45, 48)):
        for y in range(y0, y1 + 1): m.put(x, y, 0x120, 0); m.put(x + 1, y, 0x122, 0)
    # woods round the valley
    keep = {c for o in OPEN for c in R(*o)} - {c for o in WOODS for c in R(*o)}
    busy = set(mass) | keep | {(x, y) for y in range(H) for x in range(W) if m.g[y][x] != G}
    for j in range(H // 2):
        for i in range(W // 2):
            x, y = 2 * i, 2 * j; c = [(x, y), (x + 1, y), (x, y + 1), (x + 1, y + 1)]
            if y + 1 < H and all(q not in busy for q in c) and all((q, y - 1) not in busy for q in (x, x + 1)): m.tree((x, y))
    m.grow()
    # loose rock and green
    for x, y in ((27, 15), (34, 14), (23, 28), (15, 29), (9, 25 + 2), (38, 30), (49, 30), (34, 25), (28, 36), (34, 43), (22, 33), (8, 36), (38, 34), (51, 16), (9, 15), (30, 46), (36, 48), (18, 50), (27, 32), (33, 20), (28, 9)):
        if m.g[y][x] == G: m.put(x, y, 0x0E0, 1)
    for x, y in ((4, 9), (11, 2), (24, 2), (36, 1), (46, 3), (55, 9), (17, 1), (2, 36), (57, 40), (4, 49), (30, 53)):
        if m.g[y][x] == 0x071: m.put(x, y, 0x0E1, 1)
    q = lambda *c: [k for k in c if m.g[k[1]][k[0]] == G]
    m.bush(*q((23, 12), (9, 18), (22, 19), (38, 19), (48, 20), (10, 41), (19, 32), (24, 40), (49, 33), (38, 40), (26, 28), (34, 30), (28, 48), (45, 48), (8, 26), (24, 50), (37, 51)))
    m.flowers(*q((16, 19), (17, 19), (42, 20), (43, 20), (12, 41), (13, 41), (44, 36), (45, 36), (45, 41), (46, 41), (28, 20), (28, 21), (33, 35), (20, 51), (21, 51), (33, 51), (34, 51)))
    # a stall, planters and jars on the square; the old stone lantern; the wayside
    for i, v in enumerate((0x215, 0x216, 0x216, 0x217, 0x21D, 0x21E, 0x21E, 0x21F, 0x23D, 0x23E, 0x23E, 0x2DF)): m.put(32 + i % 4, 24 + i // 4, v, 1)
    for x, y, v in ((28, 23, 0x213), (31, 23, 0x213), (26, 25 - 1, 0x20C), (27, 28, 0x213), (28, 28, 0x20C), (33, 29, 0x213), (34, 29, 0x213), (30, 30, 0x20C)): m.put(x, y, v, 1)
    for i, v in enumerate((0x246, 0x247, 0x24E, 0x24F, 0x256, 0x257, 0x25E, 0x25F)): m.free(34 + i % 2, 32 + i // 2); m.put(34 + i % 2, 32 + i // 2, v, 1)
    m.flowers(*q((33, 33), (33, 34)))
    for x, y, v in ((28, 10, 0x01B), (33, 37 - 1, 0x003), (24, 24, 0x003), (34, 48, 0x01B)): 
        if m.g[y][x] == G: m.put(x, y, v, 1)
    m.flowers(*q((36, 33), (36, 34), (29, 32), (30, 32), (30, 33), (27, 12), (28, 12), (31, 9), (31, 10), (32, 13), (32, 14), (28, 16), (31, 20), (32, 20), (29, 42), (30, 42), (29, 43), (33, 41), (34, 41), (33, 46), (34, 46), (26, 48), (27, 48), (17, 16 + 4)))
    m.bush(*q((31, 12), (28, 14), (31, 15), (27, 20), (33, 21), (30, 35), (29, 37), (33, 43), (30, 41), (30, 45), (33, 48), (25, 42)))
    m.small(29, 38 + 3) if all(m.g[y][29] == G for y in (39, 40, 41)) else None
    return m


if __name__ == '__main__':
    m = build(); print(m.check()[:12]); seen, par = m.walk((29, 1))
    for n, c in (('Centre', (13, 17)), ('Mart', (19, 18)), ('station', (43, 17)), ('Gym', (14, 38)), ('house 1', (42, 39)), ('house 2', (47, 37)), ('west cave', (3, 24)), ('east cave', (56, 26)), ('south green', (32, 50)), ('perch', (2, 38)), ('needle', (57, 38))): print(n, c in seen, len(route(par, c)) if c in seen else '')
    kit.ruler(draw(m.g, 'gTileset_TosaPort'), W, H).save('/private/tmp/claude-501/s/487875683413/scratchpad/faber.png')
