"""The Tosa Reserve's shut woods (the owner's wish: something to come back for once the Rangers have signed for a field move).
Five woods, each behind something a field move clears. Shown and proved here, put in by install_woods.py. Only the rectangle given is redrawn.

  Cut          South Tosa Reserve 2, north-east
  Rock Smash   North Tosa Reserve, east of the path
  Strength     South Tosa Reserve 3, south-east
  Surf         East Tosa Reserve 3, across the pond and through the great wood
  Cut + Smash  East Tosa Reserve, north-east
usage: woods.py <folder for the pictures>
"""
from land import *
PALE = {0xA1, 0xB0, 0xB1, 0xB2, 0xB8, 0xBA, 0xC0, 0xC2}   # the Reserve's own pond water, and the General banks round it
TOPALE = {WATER: 0xA1, 0x188: 0xB0, 0x189: 0xB1, 0x18A: 0xB2, 0x190: 0xB8, 0x192: 0xBA, 0x198: 0xC0, 0x19A: 0xC2}
TREES = {0x1D4, 0x1D5, 0x1D6, 0x1D7, 0x1DC, 0x1DD, 0x1E4, 0x1E5, 0x1F2, 0x1F3}


class Wood(Land):
    """an existing map with an uneven patch of it turned to woodland: a closed ring of trees on squares of two, broken only at its gate,
    and inside it whatever is opened up. Trees the patch cuts into go; everything else on the map stays"""
    def __init__(s, name, pts, gate=None, seed=1, water=(), top=0, left=0):
        d, l, g, sol = load(name); super().__init__(l['width'], l['height'], l['secondary_tileset'], seed, own=True); s.n = name; W, H = s.W, s.H
        s.was = [r[:] for r in g]; s.wsol = [r[:] for r in sol]; im = Image.new('1', (W // 2, H // 2)); ImageDraw.Draw(im).polygon([(x / 2, y / 2) for x, y in s.outline(pts, 2)], fill=1); px = im.load()
        c = {(x, y) for x in range(left // 2, W // 2) for y in range(top // 2, H // 2) if px[x, y]}
        for _ in range(3): c = {(x, y) for x, y in c if ((x - 1, y) in c or (x + 1, y) in c) and ((x, y - 1) in c or (x, y + 1) in c)}
        out = lambda q: q not in c; s.ring = {(x, y) for x, y in c if any(out((x + i, y + j)) for i in (-1, 0, 1) for j in (-1, 0, 1))}; s.cells_ = c
        body = {(2 * x + i, 2 * y + j) for x, y in c for i in (0, 1) for j in (0, 1)}; s.body = body; tree = set()
        for y in range(H):
            for x in range(W):
                s.put(x, y, g[y][x], sol[y][x])
                if g[y][x] in (0x1D4, 0x1D6) and x + 1 < W: tree.add((x, y))
        for x, y in tree:
            k = {(x + i, y + j) for i in (0, 1) for j in (0, 1)}
            if y and s.was[y - 1][x] in TIPS: s.put(x, y - 1, TALL if s.was[y - 1][x] == 0x1C6 else G, 0); s.put(x + 1, y - 1, TALL if s.was[y - 1][x + 1] == 0x1C7 else G, 0)
            for q in k:
                if q[1] < H: s.put(*q, G, 0)
            if not k & body: s.tree((x, y)); s.wood |= k
        for x, y in body: s.put(x, y, G, 0)
        s.room = {(x, y) for x in range(W) for y in range(H) if (x, y) not in body}; s.wet_ = [(x, y) for x, y in water if (x, y) not in s.wood]
        for x, y in s.wet_: s.put(x, y, WATER, 1); s.wet.add((x, y)); s.held.add((x, y))
        s.gate = gate
    def pond(s, c):
        for x, y in c: s.put(x, y, WATER, 1); s.wet.add((x, y)); s.held.add((x, y))
    def open(s, *ways):
        ring = {(2 * x + i, 2 * y + j) for x, y in s.ring for i in (0, 1) for j in (0, 1)}; s.room |= (set().union(*(s.swath(w) for w in ways)) & s.body) - ring
    def shut(s, *q):
        """plant the ring, then the inside; the gate is the ring's cell nearest to the point asked for with open ground on both sides of it"""
        s.gates = []; best = None
        if s.gate:
            kind, gx, gy = s.gate
            for x, y in s.ring:
                for (i, j) in ((0, 1), (1, 0), (-1, 0)):                          # out through the south, the east or the west
                    o, n = (x + i, y + j), (x - i, y - j); sq = lambda c: [(2 * c[0] + a, 2 * c[1] + b) for a in (0, 1) for b in (0, 1)]
                    if o in s.cells_ or n in s.ring or n not in s.cells_ or not all(0 <= a < s.W and 0 <= b < s.H and s.g[b][a] in (G, TALL, FLOW, 0x1D9) and not s.solid[b][a] and (a, b) not in s.wood for a, b in sq(o)): continue
                    if any((x + k * (j != 0), y + k * (i != 0)) not in s.ring for k in (-1, 1)): continue
                    d = abs(2 * x - gx) + abs(2 * y - gy)
                    if best is None or d < best[0]: best = (d, (x, y), (i, j), n)
            _, (x, y), (i, j), n = best; s.ring -= {(x, y)}; c = [(2 * x + a, 2 * y + b) for a in (0, 1) for b in (0, 1)]; s.room |= set(c) | {(2 * n[0] + a, 2 * n[1] + b) for a in (0, 1) for b in (0, 1)}; s.way |= set(c)
            s.gates = [(kind, [q for q in c if (q[1] == 2 * y + 1 if j else q[0] == 2 * x + (i < 0))])]; s.inn = (2 * n[0], 2 * n[1])
            near = min((q for q in s.trailed), key=lambda q: abs(q[0] - s.inn[0]) + abs(q[1] - s.inn[1])); s.room |= s.swath([(*s.inn, 1.6), (*near, 1.8)]) & s.body - {(2 * a + u, 2 * b + v) for a, b in s.ring for u in (0, 1) for v in (0, 1)}
        for x, y in sorted(s.ring, key=lambda q: (q[1], q[0])):
            k = {(2 * x + a, 2 * y + b) for a in (0, 1) for b in (0, 1)}
            if k & s.wet or k & set(s.skip): continue
            s.tree((2 * x, 2 * y)); s.wood |= k
        s.forest(0); s.grow(); s.banks(0, 0, s.W - 1, s.H - 1) if s.wet else None
        for x, y in s.wet: s.g[y][x] = TOPALE.get(s.g[y][x], s.g[y][x]); s.solid[y][x] = 0
        for x, y in s.wood:
            if 0 <= y < s.H and 0 <= x < s.W: s.solid[y][x] = 1
        near = {(x + i, y + j) for x, y in s.body | set(s.wet) for i in range(-2, 3) for j in range(-3, 4)}
        for y in range(s.H):                                                           # the rest of the map is left exactly as it was
            for x in range(s.W):
                if (x, y) not in near: s.g[y][x] = s.was[y][x]; s.solid[y][x] = s.wsol[y][x]
        s.err = [e for e in s.err if tuple(e[1:3]) in near]; return s
    def changed(s): return [(x, y) for y in range(s.H) for x in range(s.W) if s.g[y][x] != s.was[y][x] or s.solid[y][x] != s.wsol[y][x]]
    trailed = skip = ()
    def trail(s, *l, **k): c = super().trail(*l, **k); s.trailed = set(s.trailed) | c; return c


OLD_POND = [(x, y) for y in range(18, 28) for x in range(76, 88) if load('EastTosaReserve3')[2][y][x] in PALE or load('EastTosaReserve3')[2][y][x] in range(0x2E4, 0x2EE)] + R(78, 28, 85, 29) + R(80, 30, 87, 31) + R(80, 32, 85, 34)


def cut():
    m = Wood('SouthTosaReserve2', [(50, 2), (62, 2), (76, 2), (86, 2), (87, 8), (84, 14), (74, 15), (68, 17), (60, 16), (52, 15), (48, 9)], ('CUTTABLE_TREE', 56, 15), 21)
    m.open([(56, 13, 1.6), (58, 9, 2.6), (64, 6, 2.6), (70, 8, 3), (77, 6, 3), (83, 8, 2.6)], [(70, 8, 2), (72, 12, 2)])
    m.trail([(56, 13), (58, 9), (64, 6), (70, 8), (76, 6), (81, 8)], kind='pale')
    m.tall((62, 8, 3, 2), (74, 9, 4, 2), (79, 5, 3, 2)); m.bloom((68, 5, 2, 1), (83, 9, 2, 1)); m.trunk(66, 11, 3, True); m.solids((72, 5), (80, 9))
    return m.shut()


def smash():
    m = Wood('NorthTosaReserve', [(25, 60), (32, 58), (37, 60), (39, 70), (39, 86), (36, 91), (26, 91), (23, 84), (25, 77), (23, 69)], ('BREAKABLE_ROCK', 24, 64), 22)
    m.open([(26, 63, 1.6), (29, 66, 2.6), (32, 71, 2.6), (28, 77, 3), (31, 83, 2.8), (29, 88, 2.4)])
    m.trail([(25, 62), (29, 66), (32, 71), (28, 77), (31, 83), (29, 87)], kind='pale')
    m.tall((30, 69, 3, 3), (28, 79, 3, 3), (32, 84, 2.6, 2)); m.bloom((29, 74, 2, 1), (27, 88, 2, 1)); m.solids((34, 70), (26, 76), (33, 81))
    return m.shut()


def strength():
    m = Wood('SouthTosaReserve3', [(37, 50), (44, 48), (54, 50), (62, 49), (63, 60), (63, 76), (56, 79), (50, 76), (47, 70), (37, 66), (35, 57)], ('PUSHABLE_BOULDER', 36, 54), 23)
    m.open([(41, 53, 1.6), (45, 56, 2.6), (52, 55, 3), (56, 61, 2.6), (50, 65, 3), (44, 63, 2.4)], [(56, 61, 2), (56, 70, 3), (48, 72, 2.6)], [(50, 65, 1.6), (48, 72, 2)])
    m.trail([(39, 52), (45, 55), (51, 55), (55, 61), (50, 65), (44, 63)], [(56, 62), (56, 69), (48, 72)], kind='pale')
    m.tall((49, 57, 4, 2), (53, 65, 3, 2.4), (56, 72, 3, 2)); m.bloom((44, 65, 2, 1), (46, 73, 2, 1)); m.trunk(46, 61, 3); m.solids((57, 57), (59, 70), (52, 70))
    return m.shut()


def surf():
    m = Wood('EastTosaReserve3', [(27, 28), (99, 28), (99, 49), (27, 49)], None, 24, OLD_POND, 28, 26); m.skip = [(52, 28)]   # under the sign
    m.pond(R(54, 36, 57, 36) + R(52, 37, 59, 39) + R(54, 40, 59, 41))
    m.open([(80, 36, 2.4), (75, 38, 3), (69, 34, 2.6), (62, 33, 2.6), (60, 42, 3), (52, 43, 2.4), (47, 37, 3), (40, 34, 2.6), (36, 40, 3)], [(83, 36, 2), (90, 38, 3), (92, 33, 2.4)], [(75, 38, 2), (72, 43, 2.6)], [(47, 37, 2), (44, 43, 2)])
    m.trail([(81, 37), (75, 38), (69, 34), (62, 33), (60, 42), (52, 43), (47, 37), (40, 34), (36, 39)], [(84, 37), (90, 38)], kind='pale')
    m.tall((76, 40, 3, 2), (66, 34, 3, 2), (61, 44, 3, 1.6), (47, 39, 3, 2), (37, 41, 3, 2), (90, 36, 3, 3)); m.bloom((72, 44, 2, 1), (52, 41, 2, 1), (92, 32, 2, 1)); m.trunk(71, 40, 3, True); m.trunk(40, 37); m.solids((64, 36), (45, 35), (93, 39), (78, 41))
    return m.shut()


def both():
    m = Wood('EastTosaReserve', [(59, 1), (72, 0), (88, 0), (89, 14), (87, 25), (78, 27), (70, 25), (62, 27), (56, 22), (58, 12)], ('CUTTABLE_TREE', 62, 26), 25)
    m.open([(61, 24, 1.6), (64, 20, 3), (71, 21, 2.6), (77, 17, 3), (72, 11, 2.6), (64, 9, 3), (65, 5, 2)], [(77, 17, 2), (83, 14, 1.4), (83, 8, 3), (78, 5, 2.2)])
    m.trail([(60, 25), (63, 20), (71, 21), (76, 17), (72, 11), (64, 9)], kind='pale')
    m.tall((67, 21, 3, 2), (77, 19, 3, 2), (66, 10, 4, 2), (83, 8, 3, 3)); m.bloom((63, 7, 2, 1), (79, 5, 2, 1)); m.trunk(79, 14, 3, True); m.solids((74, 19), (62, 12), (85, 11))
    return m.shut()


ALL = [('Cut', cut, (20, 20), (81, 8)), ('Rock Smash', smash, (20, 60), (29, 87)), ('Strength', strength, (11, 60), (52, 73)), ('Surf', surf, (60, 13), (36, 39)), ('Cut in the East', both, (50, 30), (64, 9))]


def report(name, m, start, deep):
    blk = {q for _, g in m.gates for q in g}; w = {(x, y) for x, y in m.wet}; a = m.walk(start, blk | w)[0]; b = m.walk(start)[0]; e0 = Map([r[:] for r in m.was], m.wsol).check()
    e = [q for q in m.check() if q not in e0]
    print(name, m.n, 'errors', e[:8], '| let in without the move:', deep in a, m.gates, '| with it:', deep in b); return m
if __name__ == '__main__':
    for i, (n, f, s, d) in enumerate(ALL):
        m = report(n, f(), s, d); x0, y0, x1, y1 = [16 * v for v in (0, 0, m.W, m.H)]
        im = draw(m.g, m.ts)
        for _, g in m.gates:
            for x, y in g: ImageDraw.Draw(im).rectangle((x * 16 + 2, y * 16 + 2, x * 16 + 13, y * 16 + 13), fill=(220, 60, 40, 255))
        kit.ruler(im, m.W, m.H).convert('RGB').crop((x0, y0, x1 + 20, y1 + 20)).save(sys.argv[1] + '/wood%d.png' % i)
