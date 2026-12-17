"""The cold north (phase 8): Routes 408 and 409, and the ground outside Frigo Cave.

Route 408 is a dry coast to its last step. Route 409 begins dry, then the ground turns white in one line, and stays so.
Within eight columns (six rows) of a neighbour with another tileset, only the region's shared numbers and the main tileset are used.

usage: .venv/bin/python -B dev_scripts/tiksi/cold.py route408 <picture.png> [--walk] [--grid]       (or north: Route 409 with the ground outside the cave)
       .venv/bin/python -B dev_scripts/tiksi/cold.py route408 --install       (north also writes the lodge's room)
"""
import json, math, os, random, struct, sys
import tileset as T
from tk import ROOT
from high import Ranch, signs, main as _main, ROUTES, tidy
from north import Harsh, scatter
from south import N, PATH, SEA, Land, steps
from PIL import ImageDraw


# ---- Route 408 ----------------------------------------------------------------------------------------------------------------------------------
SEA408 = ((0, 27), (6, 30), (9, 36), (18, 39), (30, 43), (33, 45), (47, 44), (52, 41), (56, 38), (67, 39), (71, 43), (76, 48), (101, 47), (106, 45), (118, 46), (124, 48))


def route408():
    """130 x 52. Down two cliffs from Tanglyn Town to a beach, up over a headland, round a bay, behind a long point, and down to the last house. The sea is south all the way"""
    a = ((0, 24), (9, 30), (21, 27), (32, 43), (46, 31), (56, 26), (67, 31), (76, 46), (101, 36), (110, 31), (123, 34))
    b = ((0, 11), (7, 17), (19, 13), (29, 19), (41, 22), (48, 15), (61, 12), (70, 18), (86, 23), (98, 17), (112, 13), (121, 18))
    c = ((0, N), (18, 5), (27, 9), (38, 12), (47, 6), (59, 5), (70, 8), (82, 13), (93, 8), (105, 6), (116, 9), (125, 6))
    d = ((0, N), (34, 4), (45, N), (76, 3), (91, N))
    L = Ranch(130, 52, (a, b, c, d), 408, (((11, 15), (23, 28), (48, 53), (57, 63), (103, 107), (112, 121)), ((10, 15), (62, 68), (100, 108)), (), ()), (3, 3, 3, 2)); L.grassy = lambda x, y: True; L.flat = set()
    L.water(steps(130, SEA408), [52] * 130)
    low = [(x, y) for y in range(52) for x in range(130) if L.kind(x, y) == 'g' and L.m.h[y][x] == 0 and (x, y) not in L.sea]; G = steps(130, ((0, 0), (103, 2), (108, 5), (120, 5), (126, 6)))
    for x, y in low:
        if y >= L.edge[0][x] + G[x]: L.sand.add((x, y))
    thick(L.sand, L.sea)
    L.way((12, 0), (12, 13)); L.way((12, 13), (12, 25), (12, 33), (25, 33), (25, 22), (36, 22), (36, 26), (39, 26), (39, 36)); L.way((39, 26), (50, 26), (50, 35), (60, 35), (60, 20), (74, 20), (74, 24), (84, 24), (84, 30), (97, 30), (97, 27), (104, 27), (104, 38), (129, 38))
    L.way((84, 30), (84, 41), (93, 41))
    L.climb(66, L.edge[1][66])
    return L


def dress408(L):
    from shore import Shore
    D = Shore(); L.sees = D.view()
    signs(L, (15, 10), (101, 25), (111, 35))
    house(L, D.house, 113, L.edge[0][113] + 1)
    for x, y in ((20, 35), (53, 37), (69, 35), (106, 42)): wood(L, D.drift, x, y)
    for x, y in ((3, 34), (24, 45), (49, 48), (61, 44), (74, 48), (112, 48)): L.stack((x, y))
    L.scree(19, 18, 4); L.chunk(71, 26, 3, 3); L.chunk(92, 25, 3, 4); L.chunk(91, 33, 4, 3)
    L.rim(left=True, right=False, bottom=False)
    for b in ((78, 33, 5, 4), (40, 28, 3, 3), (110, 25, 5, 3), (60, 28, 4, 3), (2, 13, 5, 3), (26, 12, 4, 3), (103, 18, 4, 3), (52, 17, 4, 3)): L.chunk(*b)
    for k, b in enumerate(((2, 3, 7, 5), (20, 7, 6, 2), (22, 16, 6, 4), (36, 30, 5, 6), (49, 22, 5, 3), (63, 22, 6, 3), (76, 19, 7, 4), (86, 36, 6, 3), (80, 37, 4, 3), (98, 21, 7, 4), (106, 24, 4, 4), (116, 20, 6, 4), (124, 23, 5, 4), (120, 33, 3, 2), (30, 21, 5, 2), (98, 12, 6, 3), (112, 15, 4, 2))): L.tall(*b, seed=k + 3)
    L.rock((15, 33), (28, 36), (47, 33), (56, 31), (67, 34), (72, 35), (108, 41), (121, 43), (126, 41), (30, 30), (12, 35), (54, 35), (118, 39))
    for k in range(4): scatter(L, (1 + k * 32, 1, 32 + k * 32, 45), 14, 70 + k)


def thick(F, also=()):
    """takes out sand too narrow to draw: anything not part of a 2 x 2 block"""
    I = lambda x, y: (x, y) in F or (x, y) in also
    while True:
        bad = {(x, y) for x, y in F if not any(all(I(x + i + a, y + j + b) for a in (0, 1) for b in (0, 1)) for i in (-1, 0) for j in (-1, 0))}
        if not bad: return
        F -= bad


def house(L, cells, x, y):
    for (i, j), m in cells.items():
        if not L.free(x + i, y + j): L.warn.append(('no room for the house', x + i, y + j))
        L.over[x + i, y + j] = m; L.solid.add((x + i, y + j))


def wood(L, ids, x, y):
    for i, m in enumerate(ids):
        c = (x + i, y)
        if c in L.sand and c not in L.over: L.over[c] = m; L.solid.add(c)
        else: L.warn.append(('no sand for driftwood', *c))


# ---- Route 409 and outside the cave --------------------------------------------------------------------------------------------------------------
class Frozen(Ranch):
    """dry west of `line`, white east of it. The way through isn't drawn on snow"""
    def open(s, snow, line, deep):
        s.S, s.sees, s.line, s.deeps, s.pond, s.pale = snow, snow.view(), line, deep, set(), set(); s.pieces = {}
        s.S.snow[3] = s.S.sign

    def white(s, x, y): return x >= s.line[y]

    def shape(s, F, x, y):
        k = ''.join(q for q, p in (('n', (x, y - 1)), ('s', (x, y + 1)), ('w', (x - 1, y)), ('e', (x + 1, y))) if not F(*p))
        if not k: k = next(('i' + q for q, (i, j) in {'nw': (-1, -1), 'ne': (1, -1), 'sw': (-1, 1), 'se': (1, 1)}.items() if not F(x + i, y + j)), '')
        return k

    def build(s):
        S = s.S; road = s.road; s.road = {(x, y) for x, y in road if x < s.line[y] - 3}; g = Ranch.build(s); s.road = road; bare = lambda x, y: s.kind(x, y) == 'g' and (x, y) not in s.over
        for y in range(s.h):
            for x in range(s.w):
                if g[y][x] < 512 and s.white(x, y): g[y][x] = S.snow.get(POND.get(g[y][x], g[y][x]), POND.get(g[y][x], g[y][x]))
        from_ = lambda x, y: s.white(x, y) or s.kind(x, y) != 'g'; to = lambda x, y: x < s.line[min(max(y, 0), s.h - 1)] + 4 or s.kind(x, y) != 'g'
        for y in range(s.h):
            for x in range(s.line[y], s.line[y] + 4):
                if not bare(x, y): continue
                k, j = s.shape(lambda a, b: from_(a, min(max(b, 0), s.h - 1)), x, y), s.shape(to, x, y); g[y][x] = S.drifts[k] if k in S.drifts and k else S.deep['shallow', None, j] if j in T.SHAPES else S.deep['shallow', None, '']
        for depth, F, low in (('shallow', s.deeps['shallow'], None), ('deep', s.deeps['deep'], None), ('very_deep', s.deeps['very_deep'], 'deep')):
            thick(F); F -= {c for c in F if not (s.inside(*c) and bare(*c))}; thick(F)
            for x, y in F:
                k = s.shape(lambda a, b: (a, b) in F or not s.inside(a, b), x, y)
                if k not in T.SHAPES: s.warn.append(('snow too thin', x, y, k)); continue
                g[y][x] = S.deep[depth, low if low else None, k]
        for x, y in s.pond: g[y][x] = S.ice[s.shape(lambda a, b: (a, b) in s.pond, x, y)]
        for c, m in s.pieces.items(): g[c[1]][c[0]] = m
        return g

    def lay(s, cells, x, y, what):
        for (i, j), m in cells.items():
            c = (x + i, y + j)
            if not s.free(*c) or not s.white(*c): s.warn.append(('no room for', what, *c))
            s.over[c] = 0x71; s.pieces[c] = m; s.solid.add(c)

    def drift(s, depth, *rounds):
        """snow lying deep: (middle x, middle y, half width, half height) of each heap, with a ragged edge"""
        for n, (cx, cy, rx, ry) in enumerate(rounds):
            r = random.Random(cx * 31 + cy * 7 + n); rag = [r.uniform(.75, 1.12) for _ in range(12)]
            for y in range(int(cy - ry) - 1, int(cy + ry) + 2):
                for x in range(int(cx - rx) - 2, int(cx + rx) + 3):
                    a = math.atan2((y - cy) / ry, (x - cx) / rx) % (2 * math.pi) / (2 * math.pi) * 12; i = int(a); k = rag[i % 12] * (1 - a + i) + rag[(i + 1) % 12] * (a - i)
                    if math.hypot((x - cx) / rx, (y - cy) / ry) <= k and s.inside(x, y) and s.white(x, y) and x >= s.line[y] + 5: s.deeps[depth].add((x, y))

    def freeze(s, *boxes):
        for x0, y0, x1, y1 in boxes:
            for x in range(x0, x1 + 1):
                for y in range(y0, y1 + 1):
                    if not s.free(x, y): s.warn.append(('no room for ice', x, y))
                    s.pond.add((x, y))
        for c in s.pond: s.over[c] = 0x71


POND = {0x188: 0xb0, 0x189: 0xb1, 0x18a: 0xb2, 0x180: 0xc3, 0x181: 0xc4, 0x190: 0xb8, 0x192: 0xba, 0x198: 0xc0, 0x19a: 0xc2}
SEA409 = ((0, 24), (14, 25), (24, 26), (32, 25), (40, 24), (46, 25), (56, 26), (66, 25), (76, 23), (88, 24), (97, 22), (108, 25), (116, 23))
LINE = [11, 11, 12, 12, 13, 13, 12, 12, 12, 13, 14, 14, 13, 13, 12, 12, 11, 11, 12, 12, 13, 14, 14, 15, 15, 14, 14, 14, 14, 14]


def north409():
    """Route 409 is columns 0-89, outside the cave 90-119. Along the shore into the snow, over a headland, down to the lodge in its hollow, up two cliffs to the bare top, and down to the foot of the cave's cliff"""
    from snow import Snow
    L0 = route408(); e = [L0.edge[0][129] - 24] * 3
    a = ((0, e[0]), (3, 10), (9, 8), (15, 12), (24, 11), (33, 18), (45, 15), (56, 16), (64, 18), (72, 21), (86, 20), (97, 18), (110, 21))
    b = ((0, N), (14, 4), (21, 3), (32, 5), (42, 7), (49, 3), (58, 6), (66, 4), (71, 9), (80, 12), (91, 8), (97, 6), (101, 7), (110, 10), (115, 12))
    c = ((0, N), (33, 1), (43, N), (78, 3), (90, 2), (98, 4), (112, 5))
    L = Frozen(120, 30, (a, b, c), 409, (((0, 3), (26, 31), (50, 55), (64, 69), (96, 105)), ((73, 87), (102, 108)), ((101, 109),)), (3, 3, 2)); L.grassy = lambda x, y: True; L.flat = set()
    L.open(Snow(), LINE, {k: set() for k in ('shallow', 'deep', 'very_deep')})
    L.water(steps(120, SEA409), [30] * 120)
    for y in range(30):
        for x in range(120):
            if (x, y) in L.sea and L.white(x, y): L.sea.discard((x, y)); L.m.paint(x, y, x, y, 'w', 0)
            elif L.kind(x, y) == 'g' and L.m.h[y][x] == 0 and x < LINE[y] - 2 and y >= 17 + (x > 5): L.sand.add((x, y))
    thick(L.sand, L.sea)
    L.way((0, 14), (18, 14), (18, 19), (28, 19), (28, 6), (38, 6), (38, 8), (43, 8), (43, 11), (52, 11), (52, 23), (66, 23), (66, 12), (74, 12), (74, 5), (84, 5), (84, 14), (104, 14), (104, 8))
    L.mouth(105, L.edge[1][105])
    return L


def dress409(L):
    S = L.S
    L.lay(S.lodge, 56, L.edge[0][57] + 1, 'the lodge'); signs(L, (55, 22), (9, 13), (107, 9))
    L.lay({(q & 1, q >> 1): m for q, m in enumerate(S.crag)}, 82, 7, 'the ice rock')
    L.freeze((36, 10, 41, 13), (38, 14, 41, 14))
    for c in ((98, 3), (112, 12), (93, 24)): L.keep |= {c}
    for x, y in ((53, 17), (51, 18), (62, 18), (64, 20), (70, 22), (72, 24), (24, 22), (28, 24), (36, 21), (33, 22), (46, 8), (56, 5), (61, 9), (20, 4), (24, 5), (92, 3), (94, 10), (111, 14), (114, 15), (116, 14), (108, 23), (99, 20), (91, 20), (112, 3), (116, 8), (47, 19), (76, 13), (90, 23)): L.tree(x, y)
    for b in ((30, 22, 3, 2), (19, 21, 3, 3), (60, 11, 4, 3), (48, 8, 3, 2), (90, 16, 3, 2), (106, 13, 3, 3), (68, 5, 3, 3), (41, 22, 3, 2), (76, 21, 3, 2)): L.chunk(*b)
    L.drift('shallow', (23, 15, 5, 3), (47, 11, 6, 2.2), (63, 23, 5, 2.5), (95, 13, 7, 2.6), (30, 6, 5, 2.4))
    L.drift('deep', (71, 12, 5, 3.2), (84, 14, 6.5, 3.6), (45, 21, 6, 2.6), (25, 20, 5, 2.4), (102, 12, 4, 2.6), (111, 18, 4, 2), (62, 13, 4, 1.8), (93, 5, 4, 2))
    L.drift('very_deep', (84, 14, 4, 1.8), (45, 21, 3.2, 1.4), (111, 18, 2.2, 1.2), (71, 12, 2.6, 1.4))
    for i, x in enumerate((21, 34, 47, 60, 74, 86, 99, 112)):                                # a floe or two, and beyond them the sea is frozen over: nobody can swim out to where the map ends
        y = 26 if L.kind(x, 25) == 'w' else 27
        for j in (0, 1) if i % 2 == 0 else (0,):
            if L.kind(x + j, y) == 'w': L.over[x + j, y] = 0x71; L.pieces[x + j, y] = S.floes[('big', j) if i % 2 == 0 else ('small', 0)]; L.solid.add((x + j, y))
    for x in range(9, 120):
        for y in (28, 29): L.over[x, y] = 0x71; L.pieces[x, y] = S.pack[y - 28][x % 2]; L.solid.add((x, y))
    L.wood(0, 0, 10, 4, 0, 2); L.stack(*((x, 27) for x in (0, 2, 4, 6))); L.over[8, 27] = 0x170; L.solid |= {(8, 27), (8, 28)}
    for x in range(76, 82): L.over[x, 5] = 0x71; L.pieces[x, 5] = S.prints[x > 78]; L.keep |= {(x, 5)}          # somebody's boots. Torrent's
    L.rim(left=False, right=True, bottom=False, top=True)
    for k in range(4): scatter(L, (1 + k * 30, 1, 29 + k * 30, 26), 12, 90 + k)


ROUTES['route408'] = ('Route408', route408, dress408, ((12, 0), (129, 38)))

ROUTES['north'] = ('Route409', north409, dress409, ((0, 14), (105, 8)))
SPLIT = (('Route409', 0, 90), ('FrigoCave_Exterior', 90, 30))


# ---- the lodge's room, from Pinestamp's cottage -------------------------------------------------------------------------------------------------
LODGE = '''354 355 351 355 351 355 35b 35c 36c 36d 36e 352
34c 34d 349 34d 349 34d 357 358 366 367 368 34a
35d 35e .   35d 35e .   359 35a 36b 369 36a .
35f 361 .   35f 361 .   .   .   .   .   .   .
.   .   .   .   .   .   .   .   .   .   .   .
.   .   .   .   2c9 293 294 295 2c9 .   .   .
.   .   .   .   2c9 29b 29c 29d 2c9 .   .   .
.   .   .   .   .   .   .   .   .   .   .   .
.   .   .   .   .   347 348 .   .   .   .   .'''


def lodge_room():
    r = random.Random(4); ids, col = [], []
    for row in LODGE.split('\n'):
        c = row.split(); ids.append([r.choice((0x344, 0x344, 0x344, 0x344, 0x345, 0x346)) if v == '.' else int(v, 16) for v in c]); col.append([(0, 3) if v in ('.', '347', '348') else (1, 0) for v in c])
    return ids, col


def install():
    from cavern import write_map, REPLACE
    REPLACE.update(('Route409', 'FrigoCave_Exterior')); f, d = ROUTES['north'][1:3]; L = f(); d(L); g = L.build(); c = L.cells(g, [(0, 14)])
    if L.warn: sys.exit(str(sorted(set(map(str, L.warn)))))
    for m, x, w in SPLIT: write_map(m, [r[x:x + w] for r in g], [r[x:x + w] for r in c], [L.S.snow[0x71] | 1 << 10] * 4)
    write_map('SnowboundLodge', *lodge_room(), [0x356 | 1 << 10 | 1 << 12] * 4)


BORDERS = {'route408': 0x170}                                                               # it stands out into the sea

if __name__ == '__main__': install() if sys.argv[1:] == ['north', '--install'] else _main(sys.argv[1], BORDERS.get(sys.argv[1]))
