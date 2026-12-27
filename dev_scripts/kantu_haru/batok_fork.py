"""The training route at Mt. Batok's west foot, mocked up: off Route 302's open south edge, round the mountain's south side, to a
clearing with TM Bulk Up. The east end is shut by woods: optional, for EXP before the climb. Read only.
Row 0 joins Route 302's bottom edge at its x 50.

  main    the sand road, round the mountain's foot
  shelf   up steps on to the mountain's side: a Trainer, an item, and steps down further east
  lake    south through the woods: tall grass, a fisherman, and back up by the glade below the clearing
usage: ../../.venv/bin/python -B batok_fork.py
"""
from lib import *
from route303 import terrain, stairs
W, H = 82, 40
CARVE = [
    (3, 0, 9, 3), (4, 3, 11, 8), (7, 5, 14, 9), (12, 6, 18, 9), (7, 9, 24, 12), (14, 9, 33, 10), (24, 10, 40, 11), (30, 6, 36, 9), (36, 8, 37, 10),
    (5, 13, 9, 17), (8, 15, 14, 18), (13, 13, 24, 18), (25, 12, 27, 14), (24, 15, 31, 17), (31, 13, 36, 16), (33, 9, 36, 13),
]
KEEP = [(6, 2), (9, 2), (10, 6), (12, 8), (9, 9), (14, 10), (19, 10), (11, 15), (13, 13), (14, 13), (16, 13), (22, 13), (23, 13), (24, 14), (24, 13), (20, 18), (28, 15), (31, 16), (33, 13), (32, 13), (31, 13), (37, 16), (29, 11), (31, 8), (34, 8), (33, 8), (14, 8), (15, 8), (16, 8), (16, 7), (15, 7), (21, 10), (22, 10), (11, 6), (12, 5), (20, 10), (26, 14), (17, 17)]
KEEP = [k for k in KEEP if k not in {(14, 7), (15, 7), (16, 7), (19, 10), (31, 8), (14, 10)}]


def heights():
    L = [[0] * W for _ in range(H)]
    for n, steps in ((1, ((21, 27, 7), (28, 35, 11), (36, 58, 17), (59, 69, 13), (70, 81, 9))), (2, ((23, 29, 4), (30, 37, 8), (38, 56, 11), (57, 67, 9), (68, 81, 6))),
                     (3, ((25, 32, 2), (33, 40, 5), (41, 53, 8), (54, 64, 6), (65, 81, 3))), (4, ((26, 43, 0), (44, 52, 5), (53, 60, 3), (61, 81, 0)))):
        for a, b, y1 in steps:
            for x in range(a, b + 1):
                for y in range(y1 + 1): L[y][x] = n
    for x0 in (28, 59):                                       # the rock comes forward either side of each stair
        y0 = 11 if x0 == 28 else 13
        for a, b in ((x0, x0 + 2), (x0 + 5, x0 + 7)):
            for x in range(a, b + 1):
                for y in range(y0 + 1, y0 + 3): L[y][x] = max(L[y][x], 1)
    return L


def build():
    m = Map([[G] * W for _ in range(H)], [[0] * W for _ in range(H)]); L = heights(); terrain(m, L)
    rock = {(x, y) for y in range(H) for x in range(W) if L[y][x]}; R = lambda x0, y0, x1, y1: [(x, y) for y in range(y0, y1 + 1) for x in range(x0, x1 + 1)]
    pond = {c for y, x0, x1 in ((30, 33, 39), (31, 31, 42), (32, 29, 42), (33, 29, 42), (34, 31, 40)) for c in R(x0, y, x1, y)}
    for x, y in pond:                                         # banks above and beside, a plain shore below, as at North Tosa Reserve
        n = lambda a, b: (a, b) not in pond
        U, l, r = n(x, y - 1), n(x - 1, y), n(x + 1, y)
        m.put(x, y, 0x0B0 if U and l else 0x0B2 if U and r else 0x0B1 if U else 0x0B8 if l else 0x0BA if r else 0x0C0 if n(x - 1, y - 1) else 0x0C2 if n(x + 1, y - 1) else 0x0A1, 1)
    op = {(i, j) for a, b, c, e in CARVE for i in range(a, c + 1) for j in range(b, e + 1)} - set(KEEP)
    ok = lambda x, y: all((a, b) not in rock and (b == 0 or (a, b - 1) not in rock) and m.g[b][a] == G for a in (x, x + 1) for b in (y, y + 1))
    for i in range(W // 2):
        for j in range(H // 2):
            if (i, j) not in op and ok(2 * i, 2 * j): m.tree((2 * i, 2 * j))
    m.patch([*R(10, 0, 11, 14), *R(10, 13, 17, 14), *R(16, 13, 17, 24), *R(16, 23, 29, 24), *R(28, 19, 29, 24), *R(28, 19, 39, 20), *R(38, 19, 39, 24), *R(38, 23, 48, 24), *R(47, 19, 48, 24), *R(47, 19, 66, 20), *R(65, 19, 66, 22), *R(65, 21, 70, 22)], 'sand')
    stairs(m, 31, 11); stairs(m, 62, 13)
    m.ledge(34, 43, 27)                                       # the road -> the lake
    T = lambda x0, y0, x1, y1, cut=(): [m.put(x, y, TALL, 0) for y in range(y0, y1 + 1) for x in range(x0, x1 + 1) if (x, y) not in cut and m.g[y][x] == G]
    T(12, 27, 18, 31, {(12, 27), (18, 31)}); T(18, 32, 26, 35, {(18, 32), (26, 35)}); T(44, 30, 50, 33, {(44, 30), (50, 33)}); T(50, 32, 57, 34, {(57, 34)})
    T(64, 28, 70, 31, {(64, 28), (70, 31)}); T(70, 27, 74, 29); T(12, 9, 15, 11, {(12, 9)}); T(20, 17, 26, 20, {(20, 17), (26, 20)}); T(68, 15, 73, 18, {(68, 15), (73, 18)}); T(52, 25, 54, 28)
    m.grow()
    for x, y in ((34, 10), (42, 14), (50, 16), (55, 13), (46, 12), (60, 11), (66, 11), (27, 6)):
        if m.g[y][x] == 0x071: m.put(x, y, 0x0E1, 1)
    m.log(21, 9, 3); m.log(52, 22, 3, True); m.log(24, 30, 3)
    for x, y, v in ((14, 7, 0x317), (46, 28, 0x31E), (28, 30, 0x31F), (72, 25, 0x317), (20, 15, 0x317)): m.one(x, y, v)
    m.bush((8, 5), (15, 5), (19, 7), (20, 21), (30, 22), (37, 22), (27, 36), (44, 28), (50, 21), (66, 18), (62, 28), (9, 13), (26, 13), (46, 36), (30, 36), (55, 30))
    m.flowers((14, 2), (15, 2), (18, 9), (18, 10), (32, 22), (33, 22), (35, 29), (36, 29), (37, 29), (43, 36), (53, 23), (54, 23), (70, 24), (74, 19), (60, 17), (61, 17), (47, 36), (27, 14), (32, 36), (70, 13), (71, 13))
    m.small(26, 21); m.small(72, 11); m.small(35, 22); m.small(30, 27)
    m.one(13, 12, 0x003) if m.g[12][13] == G else None        # which way: the tunnel, or Pinestamp Town
    return m


if __name__ == '__main__':
    m = build(); print(m.check()); s0 = (10, 0); seen, par = m.walk(s0)
    for n, c in (('TM', (73, 19)), ('shelf', (45, 13)), ('lake', (36, 29)), ('glade', (68, 27)), ('nook', (24, 34))): print(n, c in seen, len(route(par, c)) if c in seen else '')
    print('no way back', [c for c in seen if s0 not in m.walk(c)[0]][:5])
    kit.ruler(draw(m.g, 'gTileset_TosaReserveShrines'), W, H).save('/private/tmp/claude-501/s/487875683413/scratchpad/fork.png')
