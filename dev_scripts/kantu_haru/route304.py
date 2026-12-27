"""Route 304, longer (50 -> 76 wide) and thickening from Kantu Falls' meadow into Galangal Forest's woods.

Three ways east, all meeting at the wood's mouth:
  main    the sand road, which gives out to trodden grass and then winds between the trees
  shelf   north: up through tall grass past a Trainer, an item at the end, then hop the ledge back to the road
  hollow  south: straight in from the falls' lawn, tall grass and two Trainers, comes out just before the mouth
  glade   off the main way, near the wood: a Trainer and an item, with a ledge down to the mouth
usage: ../../.venv/bin/python -B route304.py
"""
from lib import *
W, H = 76, 30
CARVE = [  # coarse 2 x 2 squares i0, j0, i1, j1
    (0, 6, 12, 7), (1, 2, 7, 5), (2, 1, 5, 1), (8, 3, 9, 6),                 # the open meadow and its nook
    (13, 6, 19, 7), (19, 8, 20, 9), (20, 9, 25, 9), (24, 7, 25, 9), (24, 5, 25, 7), (24, 5, 30, 5), (29, 5, 30, 7), (30, 7, 37, 7),   # main
    (9, 2, 19, 5), (11, 1, 14, 1),                                          # shelf
    (1, 8, 8, 11), (0, 11, 11, 11), (3, 12, 7, 12), (11, 10, 13, 11), (13, 11, 17, 12), (17, 10, 19, 11), (19, 11, 28, 11), (22, 12, 26, 12), (21, 10, 23, 10), (28, 8, 29, 11),  # hollow
    (27, 3, 28, 4), (25, 2, 32, 3), (27, 1, 30, 1), (32, 3, 33, 6),           # glade
]
KEEP = [(5, 1), (6, 2), (6, 1), (8, 4), (8, 3), (9, 4), (6, 9), (7, 9), (11, 8), (2, 12), (22, 7)]        # lone trees left standing in the open


def build():
    g = [[G] * W for _ in range(H)]; m = Map(g, [[0] * W for _ in range(H)])
    op = {(i, j) for a, b, c, d in CARVE for i in range(a, c + 1) for j in range(b, d + 1)} - set(KEEP)
    mouth = range(30, W // 2)                  # by the wood the trees stand right up to the gap, their tips in front of it
    low = {i for i in range(W // 2) if (i, 7) not in {(q, 7) for q in range(W // 2) if (q, 7) not in op} and (i, 8) not in op and i not in mouth}
    for i in range(W // 2):
        for j in range(H // 2):
            if (i, j) in op or i in low and j >= 8: continue
            m.tree((2 * i, 2 * j))
        if i in low:                                  # trees below the way stand one row down, so their tips clear it
            y = 17
            while y <= 25 and (i, y // 2) not in op and (i, (y + 1) // 2) not in op: m.tree((2 * i, y)); y += 2
            for j in range((y + 2) // 2, H // 2):
                if (i, j) not in op: m.tree((2 * i, 2 * j))
    for y in (14, 15):
        for k in range(8): m.put(68 + k, y, ('mouth', k // 2, 'plain', k == 7), 0)
    # the road, and where it wears out to trodden grass
    S = 'gTileset_TosaReserveShrines'
    m.patch([(x, y) for x in range(0, 27) for y in (14, 15)], 'sand')
    P = lambda x0, x1, y: m.patch([(x, q) for x in range(x0, x1 + 1) for q in (y, y + 1)], 'pale')
    P(30, 37, 14); P(42, 47, 18); P(58, 61, 10); P(36, 41, 21)
    # tall grass
    T = lambda x0, y0, x1, y1, cut=(): [m.put(x, y, TALL, 0) for y in range(y0, y1 + 1) for x in range(x0, x1 + 1) if (x, y) not in cut and m.g[y][x] == G]
    T(2, 7, 6, 9, {(2, 7), (6, 9)}); T(12, 7, 15, 10, {(12, 7), (15, 7), (12, 10)}); T(28, 4, 35, 8, {(28, 4), (35, 8), (34, 8)}); T(24, 2, 27, 4)
    T(4, 18, 10, 20, {(4, 18), (10, 18)}); T(26, 23, 33, 25, {(26, 23)}); T(44, 24, 53, 25); T(43, 22, 48, 22); T(56, 17, 59, 20)
    T(52, 5, 57, 7, {(54, 6)}); T(56, 2, 61, 4); T(49, 12, 51, 14)
    # ledges
    m.ledge(2, 9, 10, r='join'); m.side(10, 7, 10, 'E', bottom='out')          # the knoll: hop south or east
    for y, r in enumerate(((0x0C8, 0x0C9, 0x0C9, 0x0CA), (0x0D0, 0x0D1, 0x0D1, 0x0D2), (0x0D8, 0x0D9, 0x0D9, 0x0DA))):
        for x, v in enumerate(r): m.put(4 + x, 3 + y, v, 0)
    m.ledge(25, 39, 10, l='join'); m.side(24, 6, 10, 'W', bottom='out')     # the shelf: hop south or west
    m.ledge(42, 47, 20)                                                     # main way -> hollow
    m.ledge(64, 67, 9)                                                      # glade -> the mouth
    m.grow()
    m.bush((2, 5), (8, 2), (12, 12), (14, 6), (20, 12), (29, 13), (38, 13), (40, 17), (62, 6), (50, 17), (9, 23), (15, 21), (58, 22), (51, 11), (49, 22))
    m.small(3, 21); m.small(37, 6); m.small(24, 21); m.small(21, 7); m.small(12, 23)
    m.flowers((3, 6), (8, 6), (9, 4), (8, 8), (9, 8), (17, 12), (18, 12), (8, 24), (9, 24), (22, 12), (4, 13), (31, 22), (54, 10))
    m.log(33, 12, 3, ts=S); m.log(54, 22, 3, True, ts=S)
    for x, y, v in ((40, 16, 0x317), (59, 6, 0x31E), (35, 24, 0x31F), (51, 17, 0x31E), (59, 12, 0x317)): m.one(x, y, (S, v))
    m.one(5, 13, 0x003)
    for k in range(2, 8): m.put(68 + k, 13, ('mouth', k // 2, 'footR' if k & 1 else 'footL', False), 1)      # the gap's shade runs on under the trees behind it
    for k in range(2, 8): m.put(68 + k, 16, ('mouth', k // 2, 'crownR' if k & 1 else 'crownL', False), 1)    # and round the crowns in front of it
    for k in range(2, 8): m.put(68 + k, 12, ('mouth', k // 2, 'underR' if k & 1 else 'underL', False), 1)
    return m


PEOPLE = [  # sprite, x, y, facing, kind, note
    ('picnicker', 12, 16, 'N', 'npc'), ('bug_catcher', 33, 5, 'S', 'opt'), ('camper', 28, 25 - 3, 'W', 'opt'), ('hiker', 46, 23, 'W', 'opt'),
    ('youngster', 36, 13, 'S', 'main'), ('lass', 50, 16, 'S', 'main'), ('pokefan_m', 60, 5, 'W', 'opt')]
BALLS = [(38, 5), (52, 24), (64, 4), (25, 3)]

if __name__ == '__main__':
    m = build(); print(m.check())
    seen, par = m.walk((0, 14)); print('reach', len(seen), 'mouth', (75, 14) in seen)
    im = draw(m.g, 'gTileset_Galangal')
    kit.ruler(im, W, H).save('/private/tmp/claude-501/s/487875683413/scratchpad/t.png')
