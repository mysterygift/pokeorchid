"""Mt. Batok's lower face, mocked up: a real mountainside (44 x 62, now 36 x 44). Read only.

  wood    out of the cave into woods, a stream across the middle
  quick   stairs up the east side, two Trainers, stairs again to the shelf
  long    over the bridge in front of the falls, up through the goats' meadow, and back along to the same shelf
  camp    bare rock with a campfire; the cave in, and a glade out to the east
"""
from climb import *
W, H = 44, 62
TER = [  # name, height, outline
    ('wood', 4, [(0, 41), (15, 41), (15, 30), (25, 30), (25, 41), (43, 41), (43, 50), (38, 51), (36, 54), (28, 55), (25, 53), (17, 53), (14, 56), (6, 56), (4, 53), (0, 53)]),
    ('west', 9, [(0, 28), (15, 28), (16, 31), (14, 35), (11, 37), (9, 40), (3, 41), (0, 39)]),
    ('east', 9, [(24, 29), (43, 29), (43, 38), (39, 40), (35, 39), (31, 41), (27, 40), (25, 37), (23, 34)]),
    ('goat', 14, [(0, 17), (14, 17), (17, 19), (17, 24), (13, 25), (9, 24), (6, 27), (0, 27)]),
    ('shelf', 14, [(15, 20), (43, 20), (43, 24), (38, 26), (33, 25), (30, 23), (17, 22)]),
    ('camp', 19, [(6, 6), (43, 6), (43, 14), (38, 15), (34, 13), (28, 14), (24, 16), (17, 15), (13, 12), (8, 12)]),
    ('crag', 23, [(0, 0), (43, 0), (43, 3), (36, 2), (30, 4), (18, 4), (12, 2), (8, 4), (4, 10), (0, 11)]),
]
TREES = [(0, 47), (0, 49), (0, 45), (9, 52), (11, 50), (13, 49), (17, 50), (28, 50), (30, 51), (34, 50), (32, 49), (39, 45), (41, 45), (41, 47), (39, 47),
         (2, 34), (0, 34), (0, 36), (12, 30), (41, 33), (41, 31), (12, 20), (13, 7), (26, 29), (38, 32)]
def build():
    m = Climb(W, H, TER); R = lambda x0, y0, x1, y1: [(x, y) for y in range(y0, y1 + 1) for x in range(x0, x1 + 1)]
    for n, b, sd in (('wood', 0, 3), ('west', 0.12, 4), ('east', 0.12, 5), ('goat', 0.4, 6), ('shelf', 0.5, 7), ('camp', 0.7, 8)): m.turf(n, b, sd)
    # the falls, the gorge and the stream
    top = next(y for y in range(22, 30) if m.g[y][19] in (0x07C, 0x079)); foot = next(y for y in range(top, 45) if (19, y) in m.floor)
    for x, y in [*R(17, top - 2, 22, top - 1), *R(16, foot, 25, 53)]:
        if (x, y) in m.floor: m.put(x, y, G, 0)
    m.falls(18, 21, top, foot); bot = next(y for y in range(48, 60) if m.g[y][22] in (0x07C, 0x079)); end = next(y for y in range(bot, 62) if m.g[y][22] == G)
    for c in [*R(18, top - 2, 21, top - 1), *R(18, foot + 1, 21, 38), *R(17, 36, 21, 39), *R(18, 40, 22, 41), *R(19, 42, 23, 43), *R(20, 44, 23, bot - 1), *R(20, 49, 24, 50), *R(20, end, 23, H - 1)]: m.put(*c, WATER, 1)
    m.falls(20, 23, bot, end); m.st_w = (top, foot, bot, end)
    m.bridge = {0x325, 0x32D, 0x3B0}
    # ways up
    m.cave(6, 44); m.cave(23, 7); m.st = [(30, 45), (36, 30), (22, 20)]
    for x, y in m.st: m.stair(x, y)
    m.ladder(4, 32)
    m.bridge_we(15, 23, 32)
    return m
def logs(m, x0, x1, y, k=0):
    for x in range(x0, x1 + 1): m.put(x, y, 0x318 if x == x0 else 0x31A if x == x1 else (0x319, 0x321)[(x + k) % 2], 0)
def dress(m):
    R = lambda x0, y0, x1, y1: [(x, y) for y in range(y0, y1 + 1) for x in range(x0, x1 + 1)]
    m.patch([c for c in [*R(5, 45, 7, 46), *R(5, 46, 19, 47), *R(24, 46, 31, 47), *R(30, 45, 31, 47)] if m.g[c[1]][c[0]] == G], 'sand')
    for x, y in TREES:
        if all(m.g[b][a] == G for a in (x, x + 1) if a < W for b in (y, y + 1)) and m.g[y - 1][x] in (G, TALL) : m.tree((x, y))
        else: m.err.append(('no room for a tree', x, y))
    own = {(a + i, b + j) for a, b in m.T for i in (0, 1) for j in (0, 1)}
    for j in range(56 // 2, H // 2):                                # the woods below
        for i in range(W // 2):
            c = [(2 * i + a, 2 * j + b) for a in (0, 1) for b in (0, 1)]
            if all(m.g[y][x] == G and (x, y) not in m.floor and m.g[y - 1][x] == G for x, y in c): m.tree((2 * i, 2 * j))
    m.tall((7, 48, 13, 51), (1, 43, 4, 46), (33, 44, 38, 48), (23, 42, 27, 45), (3, 30, 9, 33), (4, 36, 8, 38), (28, 33, 33, 36), (37, 34, 40, 37), (5, 19, 11, 21), (0, 23, 5, 24), (37, 20, 42, 21), (30, 9, 37, 10))
    m.grow(); m.banks(0, 0, W - 1, H - 1)
    for y, k in ((46, 0), (47, 1)): logs(m, 20, 23, y, k)
    logs(m, 18, 21, 21, 1)
    for c in ((29, 11), (9, 17)): m.put(*c, 0x071, 0)
    q = lambda *c: [k for k in c if m.g[k[1]][k[0]] == G]
    m.rocks((14, 9), (19, 12), (33, 8), (27, 9), (35, 6), (30, 21), (26, 20), (2, 25), (34, 22), (31, 38), (25, 31), (13, 33), (34, 31), (12, 42), (36, 51), (7, 53))
    m.bush(*q((16, 44), (12, 44), (10, 48), (26, 45), (32, 45), (7, 34), (11, 33), (27, 35), (35, 33), (37, 31), (24, 49), (10, 9), (38, 11), (7, 22)))
    m.flowers(*q((13, 44), (14, 44), (17, 44), (28, 48), (29, 48), (5, 35), (6, 35), (34, 34), (34, 35), (29, 37), (30, 37), (9, 21), (10, 21), (40, 10), (17, 36), (22, 36)))
    if all(m.g[50][x] == G for x in (6, 5, 4)): m.log(4, 50, 3, True)
if __name__ == '__main__':
    m = build(); dress(m); print(len(m.err), m.err[:30]); S = '/private/tmp/claude-501/s/487875683413/scratchpad/'
    print([(n, c in m.walk((6, 45))[0]) for n, c in (('gorge', (17, 40)), ('east', (32, 34)), ('west', (6, 34)), ('goat', (8, 22)), ('shelf', (26, 21)), ('camp', (25, 10)))])
    kit.ruler(draw(m.g, 'gTileset_TosaReserveShrines'), W, H).save(S + 'lower.png')
