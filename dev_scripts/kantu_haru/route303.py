"""Route 303, mocked up: down from Faber Town's mountain (south) across a wooded plain to Kantu Waterfalls (north). Read only.

  heights   3 the crags, 2 Faber Town's own level, 1 the terrace, 0 the plain; terrain() works out every cliff piece from them
  main      a switchback: the rock hooks round twice, with stone stairs down the inside of each hook; then the sand road, the bridge
            and the gatehouse
  spur      stay up on the terrace to the east: a Trainer and an item, and stairs of its own down to the eastern way
  east      tall grass, over the second bridge, back to the road by the lanterns
  dell      west of the road, north of the stream: grass, a Trainer, then hop the ledge back to the road
usage: ../../.venv/bin/python -B route303.py
"""
from lib import *
W, H = 30, 100


def stairs(m, x, y0, y1=None):
    """Emerald's stone stairs, two wide, in a rock face that looks south (as on Mt. Batok and Sevault Canyon)"""
    for y in range(y0, (y1 or y0) + 1): m.put(x, y, 0x0AF, 0); m.put(x + 1, y, 0x0CF, 0)
SAGES = [(14, y) for y in range(6, 11)]


def terrain(m, L):
    """every cliff piece from the heights: rock on grass, or rock on rock"""
    on0 = {'NW': 0x068, 'N': 0x069, 'NE': 0x06A, 'W': 0x070, 'E': 0x072, 'SW': 0x078, 'S': 0x079, 'SE': 0x07A}
    on1 = {'NW': 0x06B, 'N': 0x06C, 'NE': 0x06D, 'W': 0x073, 'E': 0x075, 'SW': 0x07B, 'S': 0x07C, 'SE': 0x07D}
    l = lambda x, y: L[min(max(y, 0), m.H - 1)][min(max(x, 0), m.W - 1)]
    for y in range(m.H):
        for x in range(m.W):
            n = L[y][x]
            if not n: continue
            lo = {k: l(x + dx, y + dy) for k, dx, dy in (('N', 0, -1), ('S', 0, 1), ('W', -1, 0), ('E', 1, 0)) if l(x + dx, y + dy) < n}
            if 'N' in lo and 'S' in lo or 'W' in lo and 'E' in lo: m.err.append(('rock one wide', x, y))
            k = ('N' if 'N' in lo else 'S' if 'S' in lo else '') + ('W' if 'W' in lo else 'E' if 'E' in lo else '')
            if k: m.put(x, y, (on1 if min(lo.values()) else on0)[k], 1)
            elif l(x - 1, y + 1) < n: m.put(x, y, 0x089, 1)                                 # a face turning into a side
            elif l(x + 1, y + 1) < n: m.put(x, y, 0x074 if l(x + 1, y + 1) else 0x08A, 1)
            else: m.put(x, y, 0x071, 0)


def heights():
    L = [[0] * W for _ in range(H)]
    def r(n, x0, x1, y0, y1):
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1): L[y][x] = n
    r(1, 0, 29, 79, 99); r(1, 0, 16, 77, 78); r(1, 17, 29, 66, 78); r(1, 24, 29, 56, 65)     # the terrace and the spur
    r(1, 8, 16, 66, 70); r(1, 8, 9, 71, 72); r(1, 12, 13, 71, 72)                       # its hook, and the rock either side of the stairs
    r(1, 18, 23, 56, 60); r(1, 18, 19, 61, 62); r(1, 22, 23, 61, 62)                    # the spur's hook
    r(2, 0, 29, 91, 99); r(2, 0, 9, 79, 90); r(2, 10, 18, 79, 83); r(2, 11, 12, 84, 85); r(2, 15, 16, 84, 85)       # Faber's level and its hook
    r(2, 25, 29, 82, 90); r(2, 27, 29, 68, 81); r(2, 21, 24, 72, 75)                    # the east side, and an outcrop to walk round
    r(3, 0, 3, 83, 95); r(3, 0, 5, 90, 95); r(3, 26, 29, 86, 95); r(3, 22, 29, 92, 95)      # the crags
    return L


CARVE = [  # coarse 2 x 2 squares i0, j0, i1, j1: open ground between the trees
    (5, 0, 9, 2), (4, 3, 10, 6), (5, 7, 9, 8),                                              # the pilgrims' court
    (7, 8, 9, 15), (4, 14, 9, 15), (4, 14, 6, 19),                                          # the road, north of the stream
    (1, 10, 6, 13), (2, 9, 5, 9), (1, 14, 2, 18), (1, 17, 4, 19),                            # the dell and its way in, along the bank
    (1, 21, 13, 21), (4, 21, 6, 24), (5, 23, 8, 24), (7, 23, 8, 30), (3, 30, 7, 32), (2, 31, 3, 38), (2, 35, 8, 38),        # the road, south of it
    (1, 26, 5, 28), (2, 25, 5, 25), (5, 27, 6, 28), (1, 29, 3, 29),                          # the glade
    (8, 26, 8, 32), (9, 31, 11, 32), (10, 26, 13, 26), (11, 22, 13, 27), (10, 22, 12, 23),                 # the east way
    (11, 14, 13, 19), (10, 13, 12, 16), (9, 11, 11, 13), (4, 30, 6, 35), (9, 30, 10, 32),
]
KEEP = [(3, 11), (4, 5), (10, 4), (12, 17), (12, 25), (11, 28), (5, 33), (2, 27)]

def build():
    m = Map([[G] * W for _ in range(H)], [[0] * W for _ in range(H)]); L = heights(); terrain(m, L); m.bridge = {0x325, 0x32D, 0x3B0, 0x326, 0x32E, 0x3B1}
    rock = {(x, y) for y in range(H) for x in range(W) if L[y][x]}
    # the stream, three rows deep, stepping down to the west
    wet = [(x, y) for x in range(W) for y in range((40 if x < 9 else 39 if x < 20 else 38), (43 if x < 9 else 42 if x < 20 else 41))]
    for c in wet: m.put(*c, WATER, 1)
    # the gatehouse, as at North Tosa Reserve
    d, l, g, s = load('NorthTosaReserve')
    for y in range(6):
        for x in range(9): m.put(10 + x, y, g[y][16 + x], s[y][16 + x])
    # trees
    op = {(i, j) for a, b, c, e in CARVE for i in range(a, c + 1) for j in range(b, e + 1)} - set(KEEP)
    ok = lambda x, y: all(0 <= a < W and 0 <= b < H and (a, b) not in rock and (a, b) not in wet and (b == 0 or (a, b - 1) not in rock and (a, b - 1) not in wet) and m.g[b][a] == G for a in (x, x + 1) for b in (y, y + 1))
    for i in range(W // 2):
        for j in range(H // 2):
            if (i, j) not in op and ok(2 * i, 2 * j): m.tree((2 * i, 2 * j))
    # road
    R = lambda x0, y0, x1, y1: [(x, y) for y in range(y0, y1 + 1) for x in range(x0, x1 + 1)]
    m.patch([*R(14, 6, 15, 18), *R(14, 17, 18, 18), *R(17, 17, 18, 30), *R(9, 29, 18, 30), *R(9, 29, 10, 38)], 'sand')
    m.patch([*R(9, 42, 10, 48), *R(9, 47, 15, 48), *R(14, 47, 15, 62), *R(5, 61, 15, 62), *R(5, 61, 6, 76), *R(5, 75, 11, 76), *R(10, 71, 11, 76)], 'sand')
    for x, a, b in ((9, 39, 41), (10, 39, 41), (24, 38, 40)):
        for y in range(a, b + 1): m.put(x, y, 0x325 if y == a else 0x32D if y == b else 0x3B0, 0)
    for y in range(94, 100):
        for x, v in ((14, 0x120), (15, 0x122)): m.put(x, y, v, 0)
    stairs(m, 13, 83); stairs(m, 10, 70); stairs(m, 20, 60)
    for x, v in ((10, 0x120), (11, 0x122)): m.put(x, 71, v, 0)
    # ledges
    m.ledge(4, 11, 50)                                        # hop down off the road into the glade, on the way home
    m.side(14, 19, 27, 'E')                                 # the dell: hop east to the road
    T = lambda x0, y0, x1, y1, cut=(): [m.put(x, y, TALL, 0) for y in range(y0, y1 + 1) for x in range(x0, x1 + 1) if (x, y) not in cut and m.g[y][x] == G]
    T(4, 20, 11, 23, {(4, 20), (11, 23), (11, 20)}); T(3, 24, 8, 26, {(8, 26)}); T(2, 29, 4, 34, {(4, 34)})      # dell
    T(23, 29, 27, 35, {(23, 29), (27, 35), (23, 35)}); T(21, 27, 24, 30, {(21, 27)})                            # east way, north
    T(22, 46, 27, 50, {(22, 46), (27, 50)}); T(20, 51, 26, 54, {(20, 51), (26, 54)})          # east way, south
    T(3, 53, 7, 56, {(3, 53), (7, 56)}); T(8, 55, 11, 57, {(8, 57)}); T(12, 44, 15, 45); T(16, 63, 19, 65, {(16, 63)}); T(7, 64, 13, 65, {(7, 64)}); T(2, 66, 4, 71, {(2, 66), (4, 71)})
    m.grow(); m.banks(0, 38, 29, 42)
    S_ = None
    for x, y in ((21, 80), (18, 71), (25, 78), (28, 73), (6, 82), (21, 88), (12, 89), (23, 84), (9, 97), (19, 96), (15, 68), (26, 60), (28, 65), (7, 93), (17, 93)):
        if m.g[y][x] == 0x071: m.put(x, y, 0x0E1, 1)
    m.log(5, 35, 3, True); m.log(21, 44, 3)
    for x, y, v in ((12, 16, 0x317), (25, 26, 0x31E), (11, 32, 0x31F), (16, 52, 0x31E), (13, 74, 0x31F), (23, 36, 0x317)): m.one(x, y, v)
    m.bush((10, 8), (19, 16), (12, 28), (8, 18), (19, 21), (13, 38), (22, 43), (16, 56), (15, 72), (12, 34), (13, 42), (8, 74))
    m.flowers((10, 6), (11, 6), (18, 7), (11, 16), (16, 20), (19, 26), (12, 33), (13, 36), (12, 36), (22, 42), (12, 60), (16, 50), (14, 73), (14, 74), (7, 68), (7, 69), (22, 64), (22, 65))
    m.small(16, 25); m.small(21, 24); m.small(4, 63)
    # benches and the court's lanterns
    for x, y in ((10, 10), (18, 10)):
        for q in range(3): m.put(x + q, y, 0x300 + q, 0); m.put(x + q, y + 1, 0x308 + q, 1)
    # the pilgrims' court
    for x, y in ((12, 8), (17, 8), (12, 13), (17, 13), (12, 40)[:0] or (16, 21), (19, 23)):
        if m.g[y][x] == G and m.g[y + 1][x] == G: m.put(x, y, 0x206, 0); m.put(x, y + 1, 0x20E, 1)
    return m


if __name__ == '__main__':
    m = build(); print(m.check()); START = (14, 99); seen, _ = m.walk(START); blk, _ = m.walk(START, blocked=SAGES)
    print('door', (14, 5) in seen, 'past the sages', (14, 5) in blk, 'north bank', (10, 36) in seen, 'east bridge', (24, 39) in seen, 'terrace', (20, 78) in seen, 'spur', (26, 58), 'spur stairs only up top', (21, 63) in seen, 'dell', (6, 24) in seen, 'glade', (6, 54) in seen)
    wet = [c for c in seen if m.g[c[1]][c[0]] in WET]; print('walked on water', wet[:4], 'no way back', [c for c in seen if START not in m.walk(c)[0]][:5])
    im = draw(m.g, 'gTileset_TosaReserveShrines'); a = im.crop((0, 0, 480, 800)); b = im.crop((0, 800, 480, 1600))
    o = Image.new('RGBA', (1000, 800)); o.paste(a, (0, 0)); o.paste(b, (520, 0)); o = o.resize((1500, 1200), 0); q = ImageDraw.Draw(o)
    for k in range(50):
        if k % 2 == 0: q.text((722, k * 24), str(k), fill=(255, 0, 0)); q.text((1502 - 25, k * 24), str(k + 50), fill=(255, 0, 0))
    for x in range(0, 30, 2): q.text((x * 24, 0), str(x), fill=(255, 0, 0)); q.text((780 + x * 24, 0), str(x), fill=(255, 0, 0))
    o.save('/private/tmp/claude-501/s/487875683413/scratchpad/r3.png')
