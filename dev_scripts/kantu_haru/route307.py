"""Route 307, mocked up longer (44 x 132, now 30 x 50): from the foot of Mt. Batok's east side, south to Pinestamp Town, wild at the
top and slowly giving way to farms. Read only; every tile is already in General or gTileset_PinestampAllotments.
  0-42     wild: the cave on its shelf, crags and boulders either side, thick woods, tall grass, no road at all
  42-64    the edge of things: the woods thin, a pale trodden way, an overgrown broken fence, a forester's cottage, one small plot
  62-66    the first hill down, by stone stairs; the sand road begins
  70-84    the first ranch and the first proper field
  86-90    the second hill down
  91-131   the plain: wheat, vegetables, barns, then flower fields right down to Pinestamp Town
usage: ../../.venv/bin/python -B route307.py
"""
from lib import *
from route303 import terrain, stairs
W, H = 44, 132; TS = 'gTileset_PinestampAllotments'
CARROT, SPROUT, LEAF, TURNIP, CABBAGE, PUMPKIN, BERRY, WHEAT, CORN, BLOOM = 0x226, 0x222, 0x224, 0x228, 0x22A, 0x22C, 0x22E, 0x230, 0x232, 0x234
CARVE = [  # 2 x 2 squares i0, j0, i1, j1: open ground through the woods, from row 12 to row 62
    (9, 6, 13, 9), (6, 8, 11, 11), (4, 10, 8, 15), (6, 14, 14, 16), (12, 13, 17, 18), (15, 17, 18, 22), (10, 20, 17, 22), (7, 21, 12, 26),
    (12, 7, 17, 9), (16, 8, 18, 12), (1, 13, 4, 17), (2, 16, 5, 20), (5, 19, 8, 21), (8, 25, 14, 29), (3, 24, 8, 28), (13, 25, 19, 29), (2, 28, 19, 31), (18, 20, 19, 25)]
KEEP = [(10, 8), (13, 8), (7, 12), (6, 15), (11, 15), (15, 15), (16, 19), (13, 21), (9, 23), (4, 18), (17, 10), (15, 27), (6, 26), (11, 28), (18, 23), (2, 14), (17, 30), (4, 30), (14, 17)]


# two hills down: a low bank of rock wandering across the land, three rows deep (rim, top, foot), so terrain() can give it the proper
# corners inside every step. first row, then how far south each stretch hangs; each step is one row
BANKS = ((62, ((0, 5, 1), (6, 10, 0), (11, 13, 1), (14, 19, 2), (20, 21, 0), (22, 26, 2), (27, 31, 1), (32, 37, 0), (38, 43, 1))),
         (86, ((0, 3, 0), (4, 6, 1), (7, 11, 2), (12, 13, 0), (14, 19, 2), (20, 25, 1), (26, 31, 0), (32, 34, 1), (35, 39, 2), (40, 43, 1))))


def heights():
    L = [[0] * W for _ in range(H)]
    for n, x0, y0, x1, y1 in ((1, 0, 0, 43, 5), (1, 13, 0, 32, 11), (1, 0, 0, 7, 15), (1, 0, 0, 10, 10), (1, 36, 0, 43, 13), (1, 40, 0, 43, 21), (2, 0, 0, 43, 3), (2, 10, 0, 34, 6), (2, 0, 0, 5, 11), (2, 0, 0, 7, 7),
                             (2, 39, 0, 43, 10), (2, 41, 0, 43, 16), (3, 0, 0, 43, 1), (3, 15, 0, 29, 5), (3, 0, 0, 2, 7), (3, 41, 0, 43, 6), (4, 18, 0, 27, 2),
                             (1, 18, 12, 20, 13), (1, 23, 12, 25, 13), (1, 21, 24, 25, 26), (1, 23, 23, 25, 26), (1, 0, 34, 3, 39)):
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1): L[y][x] = max(L[y][x], n)
    for base, runs in BANKS:
        for x0, x1, d in runs:
            for x in range(x0, x1 + 1):
                for y in range(base + min(d, 1), base + d + 3): L[y][x] = 1
    return L


def build():
    m = Map([[G] * W for _ in range(H)], [[0] * W for _ in range(H)]); L = heights(); terrain(m, L)
    m.put(22, 5, 0x064, 1); m.put(22, 6, 0x0A7, 0); stairs(m, 21, 11)
    rock = {(x, y) for y in range(H) for x in range(W) if L[y][x]}; R = lambda x0, y0, x1, y1: [(x, y) for y in range(y0, y1 + 1) for x in range(x0, x1 + 1)]
    A = load('PinestampAllotments'); N = load('PinestampRanch')
    def copy(M, x0, y0, x1, y1, X, Y):
        for x, y in R(x0, y0, x1, y1): m.free(X + x - x0, Y + y - y0); m.put(X + x - x0, Y + y - y0, M[2][y][x], M[3][y][x])
    cottage = lambda x, y: copy(A, 35, 8, 39, 11, x, y)
    barn = lambda x, y: copy(N, 27, 5, 31, 9, x, y)
    bale = lambda x, y: [m.one(x + i % 2, y + i // 2, v, i // 2) for i, v in enumerate((0x298, 0x299, 0x2A0, 0x2A1))]
    glass = lambda x, y: [m.one(x + i % 3, y + i // 3, v, 1) for i, v in enumerate((0x295, 0x296, 0x297, 0x29D, 0x29E, 0x29F, 0x2A5, 0x2A6, 0x2A7, 0x2AD, 0x2AE, 0x2AF))]
    def field(x0, y0, x1, crops):
        """ploughed rows: bare soil you can walk on, a row of crops, bare soil...; the edges are the allotments' own"""
        mid = (0x207, 0x208, 0x20E, 0x20F); low = (0x23F, 0x240, 0x242, 0x244)
        for x in range(x0, x1 + 1): m.free(x, y0); m.put(x, y0, 0x206 if x == x0 else 0x210 if x == x1 else mid[(x - x0 - 1) % 4], 0)
        y = y0 + 1
        for k, c in enumerate(crops):
            for soil in (1, 0):
                for x in range(x0, x1 + 1): m.free(x, y); m.put(x, y, 0x238 if soil else c + (x - x0) % 2, 0 if soil else 1)
                last = k == len(crops) - 1 and not soil
                m.put(x0 - 1, y, 0x216 if soil and not k else 0x21F if soil else 0x23C if last else 0x218, 0); m.put(x1 + 1, y, 0x217 if soil and not k else 0x23B if soil else 0x23D if last else 0x21E, 0); y += 1
        for x in range(x0, x1 + 1): m.free(x, y); m.put(x, y, 0x23E if x == x0 else 0x245 if x == x1 else low[(x - x0 - 1) % 4], 0)
    def fence(x0, y0, x1, y1, gaps=()):
        for y in (y0, y1):
            for x in range(x0, x1 + 1):
                if (x, y) in gaps: continue
                l, r = x > x0 and (x - 1, y) not in gaps, x < x1 and (x + 1, y) not in gaps
                v = (0x2B0 if y == y0 else 0x2A8) if x == x0 else (0x2B1 if y == y0 else 0x2AA) if x == x1 else 0x2A9 if l and r else 0x2AA if l else 0x2A8
                m.one(x, y, v)
        for y in range(y0 + 1, y1):
            for x in (x0, x1):
                if (x, y) not in gaps: m.one(x, y, 0x2AB)
    bed = lambda x0, y0, x1, y1: m.flowers(*R(x0, y0, x1, y1))
    # ways: bare grass, then trodden, then sand
    for a in (R(30, 41, 33, 42), R(20, 46, 25, 47), R(18, 54, 21, 57)): m.patch(a, 'pale')
    m.patch([*R(20, 65, 21, 77), *R(12, 76, 21, 77), *R(12, 76, 13, 85), *R(12, 89, 13, 101), *R(12, 100, 29, 101), *R(28, 100, 29, 105), *R(20, 126, 36, 127), *R(20, 126, 21, 131), *R(35, 125, 36, 127)], 'sand')
    stairs(m, 20, 62, 64); stairs(m, 12, 86, 88)                 # the road down each bank
    # the first signs of people: a cottage, a small plot, runs of old fence
    cottage(4, 49); field(5, 56, 9, (LEAF, CARROT))
    for x0, x1, y in ((27, 30, 51), (33, 35, 51), (28, 29, 59)):
        for x in range(x0, x1 + 1): m.one(x, y, 0x2A8 if x == x0 else 0x2AA if x == x1 else 0x2A9)
    # the ranch and the first field
    fence(24, 70, 38, 84, {(24, 76), (24, 77), (31, 84), (32, 84)}); barn(33, 72); bale(30, 72); bale(26, 80)
    fence(4, 71, 10, 81, {(10, 78), (10, 79)}); field(6, 72, 8, (CABBAGE, TURNIP, PUMPKIN))
    # farmland
    field(17, 92, 26, (WHEAT, WHEAT, CORN)); glass(31, 93); glass(35, 93); field(32, 98, 37, (BERRY, CARROT))
    fence(2, 91, 10, 101, {(10, 95), (10, 96)}); barn(4, 93); bale(3, 98)
    # the flower gardens: three fences right across, their gates at opposite ends, and two short ones hanging in each garden, so the
    # way south winds between the beds. Flowers can be walked through; the ploughed blooms cannot
    def run(pts, gaps=()):
        c = {}
        for (x0, y0), (x1, y1) in zip(pts, pts[1:]):
            if y0 == y1:
                for x in range(x0, x1 + 1): c.setdefault((x, y0), set()).update({'L'} if x > x0 else set()); c[x, y0].update({'R'} if x < x1 else set())
            else:
                a, b = sorted((y0, y1))
                for y in range(a, b + 1): c.setdefault((x0, y), set()).update(({'U'} if y > a else set()) | ({'D'} if y < b else set()))
        for x, y in gaps:
            c.pop((x, y))
            for q, k in (((x - 1, y), 'R'), ((x + 1, y), 'L')):
                if q in c: c[q].discard(k)
        for (x, y), k in c.items():
            m.one(x, y, 0x2AB if not k & {'L', 'R'} else 0x2B0 if k >= {'D', 'R'} else 0x2B1 if k >= {'D', 'L'} else 0x2A9 if k >= {'L', 'R'} else 0x2A8 if 'R' in k else 0x2AA)
    run([(2, 108), (12, 108), (12, 106), (41, 106)], [(28, 106), (29, 106)])
    run([(2, 114), (16, 114), (16, 116), (41, 116)], [(6, 114), (7, 114)])
    run([(2, 122), (20, 122), (20, 124), (41, 124)], [(35, 124), (36, 124)])
    for x, a, b in ((18, 107, 112), (23, 109, 115), (14, 115, 119), (27, 119, 123)):
        for y in range(a, b + 1): m.one(x, y, 0x2AB)
    for q in ((31, 108, 35, 110), (31, 112, 36, 114), (25, 111, 28, 114), (24, 107, 26, 108), (20, 109, 22, 112), (9, 109, 16, 110), (9, 112, 15, 113), (8, 103, 11, 105), (14, 103, 20, 104), (23, 103, 26, 104),
              (9, 116, 13, 118), (6, 119, 7, 121), (9, 120, 10, 121), (16, 118, 19, 120), (22, 118, 25, 119), (22, 121, 25, 122), (29, 121, 33, 122), (8, 124, 10, 126), (12, 124, 17, 125), (24, 128, 31, 128)): bed(*q)
    field(30, 117, 35, (BLOOM,))
    # tall grass: plenty up north, hardly any by the farms
    T = lambda x0, y0, x1, y1, cut=(): [m.put(x, y, TALL, 0) for y in range(y0, y1 + 1) for x in range(x0, x1 + 1) if (x, y) not in cut and m.g[y][x] == G]
    T(26, 15, 34, 18, {(26, 15), (34, 18)}); T(33, 18, 37, 25, {(33, 18), (37, 25)}); T(9, 21, 15, 26, {(9, 21), (15, 26)}); T(12, 28, 20, 31, {(12, 28)}); T(3, 27, 8, 34, {(3, 27), (8, 34)}); T(5, 35, 10, 40, {(5, 35)}); T(26, 29, 33, 33, {(26, 29), (33, 33)})
    T(22, 40, 28, 44, {(28, 40)}); T(32, 35, 36, 39); T(14, 42, 18, 49, {(14, 42), (18, 49)}); T(27, 54, 35, 57, {(27, 54), (35, 57)}); T(36, 42, 38, 49); T(10, 56, 13, 60, {(13, 60)}); T(31, 79, 36, 82, {(36, 82)})
    # woods
    op = {(i, j) for a, b, c, e in CARVE for i in range(a, c + 1) for j in range(b, e + 1)} - set(KEEP); wood = set()
    for j in range(6, 66):
        for i in range(W // 2):
            if j < 31 and (i, j) not in op or j >= 31 and i in (0, 21): wood.add((i, j))
    # the woods lean in by differing amounts down both sides, wherever nothing stands in the way
    LEFT = '233211223321112332122112332112233'; RIGHT = '122334321122343211223321223432112'
    for j in range(33, 66):
        wood |= {(i, j) for i in range(int(LEFT[j - 33]))} | {(21 - i, j) for i in range(int(RIGHT[j - 33]))}
    wood |= {(i, 65) for i in range(22) if i != 10} | {(i, 64) for i in (3, 4, 5, 12, 13, 17)}
    for i, j in sorted(wood, key=lambda t: (t[1], t[0])):
        x, y = 2 * i, 2 * j; c = [(a, b) for a in (x, x + 1) for b in (y, y + 1)]
        if all(k not in rock and m.g[k[1]][k[0]] == G for k in c) and all((a, y - 1) not in rock and (m.g[y - 1][a] in (G, TALL)) for a in (x, x + 1)): m.tree((x, y))
    m.grow()
    q = lambda *c: [k for k in c if m.g[k[1]][k[0]] == G]
    for x, y in ((14, 9), (30, 9), (18, 13), (24, 25)):
        if m.g[y][x] == 0x071: m.put(x, y, 0x0E1, 1)
    for c in q((20, 17), (27, 13), (24, 19), (16, 20), (13, 27), (22, 29), (29, 27), (33, 28), (35, 34), (27, 45), (9, 42), (10, 32), (31, 36), (23, 53), (16, 40)): m.one(*c, 0x0E0)
    m.bush(*q((19, 16), (25, 17), (29, 14), (17, 23), (21, 21), (12, 33), (25, 31), (30, 34), (34, 43), (21, 44), (19, 50), (26, 50), (15, 52), (24, 58), (17, 60), (36, 59), (12, 68), (18, 73), (23, 80), (15, 83), (15, 98), (31, 108), (18, 119), (23, 119), (15, 103), (40, 98), (27, 68), (38, 52), (11, 46)))
    m.flowers(*q((30, 45), (31, 45), (23, 49), (24, 49), (10, 51), (10, 52), (3, 53), (16, 57), (17, 57), (30, 61), (31, 61), (18, 69), (18, 70), (23, 73), (23, 74), (16, 79), (17, 79), (18, 79), (15, 91), (15, 92), (29, 92), (29, 93), (31, 98), (32, 98), (18, 83), (19, 83), (20, 83), (11, 103), (12, 103), (18, 121), (18, 122), (18, 125), (18, 126), (17, 125), (22, 121), (22, 124), (22, 125)))
    for x, y, v, s in ((24, 14, 0x003, 1), (23, 68, 0x003, 1), (9, 53, 0x25F, 1), (30, 96, 0x261, 1), (28, 97, 0x249, 0), (28, 98, 0x256, 1), (32, 77, 0x269, 1), (14, 96, 0x262, 1), (30, 119, 0x24B, 1)):
        if m.g[y][x] == G: m.one(x, y, v, s)
    return m


PEOPLE = [('hiker', 25, 9, 'W'), ('camper', 30, 17, 'W'), ('picnicker', 6, 33, 'E'), ('bug_catcher', 34, 37, 'W'), ('old_woman', 8, 53, 'S'), ('pokemon_breeder_f', 29, 78, 'E'), ('farmer_m', 36, 77, 'S'),
          ('farmer_f', 22, 95, 'S'), ('farmer_m', 7, 98, 'E'), ('expert_f', 34, 97, 'S'),
          # beside the scarecrow, talk only: "That scarecrow does a terrible job. The Murkrow perch on it while they pick out which of my crops to eat!"
          ('farmer_m', 29, 98, 'W'),
          # the gardens
          ('beauty', 30, 111, 'W'), ('little_girl', 21, 111, 'S'), ('lass', 13, 111, 'E'), ('school_kid_f', 8, 117, 'N'), ('little_boy', 17, 121, 'N'), ('girl_1', 24, 120, 'W'), ('woman_2', 37, 121, 'W')]
BALLS = [(36, 20), (4, 30), (8, 38), (38, 46), (35, 53), (35, 82), (37, 111), (12, 120)]

if __name__ == '__main__':
    m = build(); print(m.check()); seen, par = m.walk((22, 7))
    for n, c in (('town', (20, 131)), ('cottage', (7, 53)), ('ranch', (30, 76)), ('wheat', (20, 95)), ('garden 1', (13, 111)), ('garden 2', (24, 120)), *(('ball', b) for b in BALLS)): print(n, c in seen, len(route(par, c)) if c in seen else '')
    print('clash', [p for p in [(a, b) for _, a, b, _ in PEOPLE] if p not in seen], 'trapped', [c for c in seen if (22, 7) not in m.walk(c)[0]][:3])
    im = draw(m.g, TS); o = Image.new('RGBA', (44 * 16 * 2 + 20, 66 * 16)); o.paste(im.crop((0, 0, 704, 1056)), (0, 0)); o.paste(im.crop((0, 1056, 704, 2112)), (724, 0)); o.save('/private/tmp/claude-501/s/487875683413/scratchpad/r307.png')
