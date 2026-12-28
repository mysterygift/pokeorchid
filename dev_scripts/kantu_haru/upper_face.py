"""Mt. Batok's upper face, mocked up: bare rock, stacks and bridges, in and out of the crevice (44 x 60, now 32 x 40). Read only.

  lip     out of the cave, stairs up to the spur
  spur    into the crevice and out by the tarn; or straight up the ladder to the stack
  tarn, stack, notch    three tops joined by bridges; the crevice again from the notch
  high    stairs to the brow and the summit; a bridge out to the White Rock on its own top
"""
from climb import *
W, H = 44, 57
TER = [
    ('brow', 31, [(14, 0), (31, 0), (32, 4), (30, 7), (26, 7), (23, 9), (17, 8), (14, 5)]),
    ('high', 26, [(4, 13), (30, 13), (30, 17), (26, 18), (22, 20), (12, 19), (9, 17), (4, 17)]),
    ('wish', 26, [(36, 11), (43, 11), (43, 19), (40, 20), (36, 18)]),
    ('tarn', 20, [(0, 26), (18, 26), (19, 30), (15, 33), (9, 32), (5, 34), (0, 33)]),
    ('stack', 20, [(24, 27), (29, 27), (30, 31), (27, 32), (24, 31)]),
    ('notch', 20, [(35, 25), (43, 25), (43, 32), (39, 33), (35, 31)]),
    ('spur', 14, [(8, 40), (43, 40), (43, 43), (37, 45), (30, 44), (24, 46), (15, 45), (12, 43), (8, 43)]),
    ('lip', 9, [(0, 48), (43, 48), (43, 51), (36, 53), (29, 52), (22, 54), (13, 53), (8, 55), (0, 54)]),
]
def build():
    m = Climb(W, H, TER); R = lambda x0, y0, x1, y1: [(x, y) for y in range(y0, y1 + 1) for x in range(x0, x1 + 1)]
    for n, b, sd in (('lip', 0.3, 3), ('spur', 0.6, 4), ('tarn', 0, 5), ('notch', 0.8, 6), ('high', 0.9, 7), ('wish', 0, 8), ('brow', 0.55, 9)): m.turf(n, b, sd)
    for x in (16, 17, 18): m.put(x, 0, 0x071, 0)
    m.cave(6, 48); m.cave(10, 39); m.cave(10, 25); m.cave(40, 26); m.cave(26, 13)
    m.stair(19, 50); m.stair(20, 13); m.ladder(26, 39)
    m.decks = [m.span(21, 29), m.span(32, 28), m.span(33, 15)]
    return m
def dress(m):
    R = lambda x0, y0, x1, y1: [(x, y) for y in range(y0, y1 + 1) for x in range(x0, x1 + 1)]
    for c in R(1, 27, 13, 32):
        if c in m.floor: m.put(*c, G, 0)
    for c in [*R(3, 28, 7, 28), *R(2, 29, 9, 30), *R(4, 31, 8, 31)]: m.put(*c, WATER, 1)
    m.banks(0, 0, W - 1, H - 1)
    m.tall((26, 50, 32, 52), (3, 50, 9, 52), (12, 27, 16, 31), (17, 41, 23, 43), (18, 14, 25, 16), (20, 2, 27, 4), (37, 27, 42, 30))
    m.scatter(5, 34); m.deep(); m.grow()
    m.put(41, 15, ('gTileset_Cave', 0x39E), 1)
    q = lambda *c: [k for k in c if m.g[k[1]][k[0]] == G]
    m.flowers(*q((40, 14), (42, 14), (40, 16), (42, 16), (41, 17), (39, 15), (10, 28), (11, 28), (1, 31), (24, 50), (25, 50)))
if __name__ == '__main__':
    m = build(); dress(m); print(len(m.err), m.err[:20]); w = m.walk((4, 48))[0]; w2 = m.walk((8, 26))[0]; w3 = m.walk((27, 13))[0]
    print('spur', (12, 41) in w, 'stack by the ladder', (26, 29) in w, 'notch', (40, 26) in w2, 'wish', (39, 17) in w3, 'top', (22, 0) in w3)
    kit.ruler(draw(m.g, 'gTileset_TosaReserveShrines'), W, H).save('/private/tmp/claude-501/s/487875683413/scratchpad/upper.png')
