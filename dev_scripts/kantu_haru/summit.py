"""Mt. Batok's summit, mocked up: the top of the mountain, with nothing above it (44 x 32, now 28 x 22). Read only."""
from climb import *
W, H = 44, 34
TER = [
    ('top', 23, [(14, 8), (29, 8), (32, 11), (31, 15), (26, 17), (18, 17), (13, 14)]),
    ('ring', 20, [(8, 6), (15, 4), (29, 4), (35, 7), (38, 12), (36, 19), (31, 22), (31, 33), (14, 33), (14, 24), (8, 21), (6, 13)]),
    ('low', 15, [(2, 3), (12, 2), (30, 1), (40, 4), (43, 12), (41, 21), (37, 25), (32, 28), (13, 28), (9, 25), (3, 17), (1, 12)]),
]
def build():
    m = Climb(W, H, TER)
    for n, b, sd in (('ring', 0.5, 3), ('top', 0.4, 4)): m.turf(n, b, sd)
    for c in m.floor:
        if m.name[c] == 'low': m.solid[c[1]][c[0]] = 1
    m.stair(21, 20)
    return m
def dress(m):
    m.tall((9, 13, 12, 18), (33, 11, 36, 15), (16, 24, 20, 27), (25, 25, 29, 29))
    # a ring of stones round the place she stands
    m.rocks(*[c for c in ((19, 10), (22, 9), (25, 10), (26, 13), (18, 13)) if m.g[c[1]][c[0]] in (0x071, G)])
    for x, v in ((2, 0x073), (3, 0x071), (4, 0x071), (43, 0x071)): m.put(x, H - 1, v, 1)     # the faces join the Upper Face's
    m.scatter(2, 16, 'ring'); m.scatter(4, 8, 'low'); m.deep(); m.grow()
    q = lambda *c: [k for k in c if m.g[k[1]][k[0]] == G]
    m.flowers(*q((18, 10), (19, 11), (24, 14), (23, 14), (17, 12), (28, 11), (15, 30), (16, 30), (22, 31), (23, 31), (10, 11), (11, 11), (17, 22), (18, 22), (28, 22), (20, 5), (21, 5)))
if __name__ == '__main__':
    m = build(); dress(m); print(len(m.err), m.err[:20]); print('top', (22, 12) in m.walk((22, 33))[0])
    kit.ruler(draw(m.g, 'gTileset_TosaReserveShrines'), W, H).save('/private/tmp/claude-501/s/487875683413/scratchpad/summit.png')
