"""The high road (phase 7): Routes 404, 405 and 406.

Same shelves as north.py. Route 404 is sand and cracked earth above, dry grass on the low ground by Base Camp and Route 405. Within eight columns (six rows) of a neighbour with
another tileset, only the region's shared numbers (0x200-0x2BF) and the main tileset are used.

usage: .venv/bin/python -B dev_scripts/tiksi/high.py route404 <picture.png> [--walk] [--grid]
       .venv/bin/python -B dev_scripts/tiksi/high.py route404 --install
"""
import random, sys
import tileset as T
from north import Harsh, scatter
from south import N, PATH, Land, draw, steps
from PIL import ImageDraw

BARE = T.NORTH[0x001]
INSIDE = {'ne': PATH[''], 'se': PATH[''], 'nw': PATH[''], 'sw': PATH['']}


def patch(L, *boxes):
    """boxes of ground that join into one patch of cracked earth"""
    for x0, y0, x1, y1 in boxes:
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                if L.kind(x, y) == 'g' and (x, y) not in L.over: L.flat.add((x, y))


def crack(L):
    """lays L.flat, once nothing in it is thinner than two squares. Stones may stand on ordinary sand only"""
    F = {p for p in L.flat if L.inside(*p) and p not in L.over}; I = lambda x, y: (x, y) in F
    while True:
        bad = {(x, y) for x, y in F if not any(all(I(x + i + a, y + j + b) for a in (0, 1) for b in (0, 1)) for i in (-1, 0) for j in (-1, 0))}
        if not bad: break
        F -= bad
    for x, y in F:
        k = ''.join(q for q, p in (('n', (x, y - 1)), ('s', (x, y + 1)), ('w', (x - 1, y)), ('e', (x + 1, y))) if not I(*p))
        if not k: k = next(('i' + q for q, (i, j) in {'nw': (-1, -1), 'ne': (1, -1), 'sw': (-1, 1), 'se': (1, 1)}.items() if not I(x + i, y + j)), '')
        if k not in T.SHAPES: L.warn.append(('cracked earth', x, y, k)); continue
        L.over[x, y] = T.CRACK + T.SHAPES.index(k) * 4 + (y % 2) * 2 + x % 2
    L.flat = F


def signs(L, *pts):
    for x, y in pts:
        if L.free(x, y): L.over[x, y] = 3; L.solid.add((x, y))
        else: L.warn.append(('no room for a sign', x, y))


def route404():
    """144 x 48. Along a shelf from Route 403, down into a gully and to Base Camp's gate, up three cliffs to the cracked plateau, down the far side, and up to Route 406 or down to 405"""
    a = ((0, 46), (14, 44), (20, 41), (26, 38), (32, 39), (40, 41), (48, 36), (56, 39), (66, 43), (78, 44), (92, 41), (104, 43), (112, 40), (120, 35), (128, 37), (137, 39))
    b = ((0, 20), (9, 42), (14, 24), (22, 28), (30, 22), (40, 26), (47, 30), (54, 25), (64, 31), (76, 35), (86, 30), (95, 24), (101, 30), (110, 27), (117, 22), (124, 19), (130, 23), (138, 17))
    c = ((0, 7), (6, 9), (13, 6), (20, 12), (27, 16), (33, 8), (40, 10), (46, 15), (52, 13), (60, 19), (66, 23), (76, 26), (84, 21), (93, 17), (97, 9), (106, 13), (112, 9), (120, 7), (131, 9), (138, 8))
    d = ((0, N), (22, 4), (30, N), (55, 4), (62, 7), (68, 11), (72, 6), (78, 3), (84, N), (88, 6), (94, N), (103, 4), (110, N))
    L = Harsh(144, 48, (a, b, c, d), 404, (((0, 2), (26, 31), (41, 47), (113, 119)), ((0, 8), (14, 21), (40, 46), (88, 94), (101, 109), (131, 136)), ((0, 5), (52, 59), (86, 92), (78, 82), (138, 143)), ((62, 67), (103, 109))), (2, 3, 3, 2)); L.flat = set()
    L.grassy = lambda x, y: L.m.h[y][x] < L.up[1]
    L.clear((0, 11), (16, 11), (16, 32), (28, 32), (28, 42), (34, 42), (34, 47)); L.clear((34, 42), (43, 42), (43, 20), (54, 20), (54, 9), (66, 9), (66, 13), (77, 13), (77, 10), (87, 10), (87, 25), (90, 25), (90, 36), (105, 36), (105, 18), (118, 18), (118, 12), (143, 12))
    L.clear((105, 36), (115, 36), (115, 43), (130, 43), (130, 47))
    L.climb(4, L.edge[1][4]); L.climb(65, L.edge[3][65]); L.climb(80, L.edge[2][80]); L.climb(134, L.edge[1][134])
    for y in range(10, 14): L.keep |= {(x, y) for x in (0, 1, 2, 141, 142, 143)}
    L.keep |= {(x, y) for x in range(34, 38) for y in (44, 45, 46, 47)} | {(x, y) for x in range(130, 134) for y in (44, 45, 46, 47)}
    return L


def dress404(L):
    signs(L, (33, 44), (14, 13), (134, 45), (139, 10))
    patch(L, (58, 12, 63, 17), (62, 13, 75, 20), (70, 9, 82, 15), (74, 16, 84, 23), (80, 6, 86, 12)); patch(L, (18, 33, 25, 37), (20, 30, 23, 35)); patch(L, (92, 33, 101, 38), (96, 30, 100, 36)); patch(L, (44, 20, 50, 24)); patch(L, (108, 17, 116, 21), (112, 15, 117, 19))
    for s in ((30, 18, 4), (60, 34, 5), (70, 30, 5), (96, 20, 4), (120, 30, 5)): L.scree(*s)
    crack(L); was = L.free; L.free = lambda x, y: was(x, y) and (x, y) not in L.flat
    L.wood(46, 42, 64, 48, .12, 4); L.wood(64, 46, 112, 48, 0, 5); L.wood(14, 46, 33, 48, 0, 6); L.wood(39, 46, 46, 48, 0, 6); L.wood(135, 42, 144, 48, .1, 7); L.wood(112, 46, 128, 48, 0, 8); L.wood(94, 44, 112, 46, .3, 8); L.wood(24, 42, 27, 45, .2, 3)
    for x in (60, 128, 134, 136): L.tree(x, 46, False)                                            # no bare rock between the trees
    for x in (38, 45, 138):
        for y in (46, 47): L.over[x, y] = 'rock'; L.solid.add((x, y))
    L.rim(); tidy(L)
    for x, y in [(x, y) for y in range(10, 14) for x in (0, 143)] + [(0, y) for y in range(30, 34)]: L.over.pop((x, y), 0); L.solid.discard((x, y))
    for x in (*range(34, 38), *range(130, 134)):
        for y in (46, 47): L.over.pop((x, y), 0); L.solid.discard((x, y))
    for k, box in enumerate(((1, 1, 30, 45), (31, 1, 58, 45), (59, 1, 95, 45), (96, 1, 142, 45))): scatter(L, box, 34, 40 + k)


class Ranch(Harsh):
    """gold grass with a worn sand track, as on Routes 401 and 407"""
    def build(s):
        g = Land.build(s)
        for x, y in s.holds: g[y][x] = T.HOLD
        return g


def fence(L, x0, x1, y, gaps=(), seed=1):
    """a broken fence along row y. Nothing stands in a gap, or in the track"""
    r = random.Random(seed)
    for x in range(x0, x1 + 1):
        if not L.free(x, y) or x in gaps: continue
        k = 'left' if x == x0 or x - 1 in gaps or (x - 1, y) in L.road else 'right' if x == x1 or x + 1 in gaps or (x + 1, y) in L.road else r.choice(('ew', 'ew', 'ew', 'ew', 'post', 'hang', 'fallen'))
        L.over[x, y] = T.PIECES[k]
        if k != 'fallen': L.solid.add((x, y))


def rails(L, x, y0, y1, gaps=()):
    for y in range(y0, y1 + 1):
        if L.free(x, y) and y not in gaps: L.over[x, y] = T.PIECES['ns']; L.solid.add((x, y))


def put(L, what, *pts):
    for x, y in pts:
        p = {'well': ((0, 0), (1, 0), (0, 1), (1, 1)), 'trough': ((0, 0), (1, 0))}[what]; ids = T.PIECES['well'] if what == 'well' else (T.PIECES['trough_w'], T.PIECES['trough_e'])
        if not all(L.free(x + i, y + j) for i, j in p): L.warn.append(('no room for', what, x, y)); continue
        for (i, j), v in zip(p, ids): L.over[x + i, y + j] = v; L.solid.add((x + i, y + j))


def honey(L, x, y):
    """a thorn tree with sap running down it: (x, y) is its upper left square"""
    if not L.tree(x, y): L.warn.append(('no room for a honey tree', x, y)); return
    L.over[x, y + 1], L.over[x + 1, y + 1] = T.PIECES['honey']; L.sap.append((x, y + 1))


def route405():
    """30 x 150. From Route 404 down to Ube City: broken ground, the old ranch, the edge of Rimba Wood (a gap in the thorns to the east), then a dry valley"""
    a = ((0, 130), (9, 136), (16, 127), (23, 133))
    b = ((0, 113), (5, 108), (12, 114), (21, 109), (26, 111))
    c = ((0, 77), (7, 83), (12, 75), (19, 78), (25, 81))
    d = ((0, 44), (4, 37), (10, 33), (17, 40), (25, 36))
    e = ((0, 21), (4, 25), (11, 18), (17, 22), (24, 15))
    f = ((0, 9), (3, 5), (9, N), (21, 3), (26, 7))
    L = Ranch(30, 150, (a, b, c, d, e, f), 405, (((2, 8),), ((12, 20),), ((19, 24),), ((17, 24),), ((4, 10),), ()), (2, 2, 3, 2, 3, 2)); L.grassy = lambda x, y: True; L.sap, L.flat = [], set()
    L.way((14, 0), (14, 11), (7, 11), (7, 29), (20, 29), (20, 46), (12, 46), (12, 58), (6, 58), (6, 68), (21, 68), (21, 88), (10, 88), (10, 100), (16, 100), (16, 119), (5, 119), (5, 141), (14, 141), (14, 149)); L.way((10, 94), (29, 94))
    return L


def dress405(L):
    L.keep |= {(x, y) for x in range(14, 18) for y in range(140, 150)} | {(x, y) for x in range(8, 30) for y in (92, 93, 96, 97)}
    signs(L, (13, 4), (13, 146), (23, 92))
    put(L, 'well', (24, 50), (3, 102)); put(L, 'trough', (17, 52), (8, 63))
    fence(L, 2, 10, 49, (5,), 3); fence(L, 15, 27, 48, (22,), 4); fence(L, 9, 27, 64, (18, 19), 5); rails(L, 27, 49, 63, (55, 56)); rails(L, 2, 50, 66, (57, 58, 61)); fence(L, 2, 9, 31, (4,), 6); fence(L, 18, 27, 102, (24,), 7)
    for x, y in ((10, 52), (24, 70), (3, 92), (24, 33), (22, 122)): honey(L, x, y)
    L.mesa(16, 8, 4, 3); L.mesa(12, 24, 3, 3); L.mesa(24, 25, 4, 3); L.mesa(11, 103, 4, 3); L.mesa(21, 138, 4, 3); L.mesa(10, 124, 3, 2); L.mesa(2, 85, 3, 3)
    for a in ((18, 14, 6, 3), (8, 38, 5, 3), (14, 34, 4, 3), (21, 55, 5, 4), (14, 60, 4, 3), (3, 72, 5, 3), (14, 80, 5, 3), (9, 121, 6, 3), (18, 130, 6, 4), (22, 115, 5, 3), (1, 134, 3, 5), (8, 142, 5, 3)): L.tall(*a)
    for a in ((19, 5, 6, 4), (6, 53, 4, 4), (19, 58, 6, 4), (14, 71, 5, 4), (2, 97, 6, 4), (22, 104, 6, 4), (10, 130, 5, 4), (20, 143, 7, 4), (25, 124, 4, 4)): L.drift(*a)
    L.wood(18, 84, 30, 92, .06, 5); L.wood(19, 98, 30, 102, .1, 6) ; L.wood(23, 96, 30, 98, 0, 6)
    for k, (x, y0, y1, g) in enumerate(((0, 0, 150, .25), (28, 0, 82, .25), (28, 104, 150, .25), (26, 108, 150, .55), (2, 0, 46, .6), (26, 0, 46, .6), (2, 112, 150, .65))): L.wood(x, y0, x + 2, y1, g, 20 + k)
    L.wood(0, 148, 14, 150, 0, 9); L.keep -= {(16, 148), (17, 148), (16, 149), (17, 149)}; L.tree(16, 148, False); L.wood(18, 148, 30, 150, 0, 9); L.wood(0, 0, 14, 2, 0, 9); L.wood(16, 0, 30, 2, 0, 9)
    L.rim(); tidy(L)
    for x, y in [(x, y) for x in (14, 15) for y in (0, 148, 149)] + [(29, 94), (29, 95)]: L.over.pop((x, y), 0); L.solid.discard((x, y))
    tidy(L)
    for k, box in enumerate(((1, 3, 28, 46), (3, 50, 26, 80), (1, 100, 28, 146))): scatter(L, box, (12, 6, 16)[k], 60 + k, ('rock', 'rock', 'scrub'))


def route406():
    """210 x 30. Up out of Route 404, over an open ridge in the dust, down to a lower path under tall cliffs, up again, then through what is left of an old wall to Tanglyn Town"""
    a = ((0, 45), (13, 27), (26, 26), (40, 28), (55, 25), (68, 28), (84, 26), (97, 22), (107, 17), (119, 21), (132, 16), (149, 20), (163, 24), (172, 28), (182, 45))
    b = ((0, 20), (9, 23), (20, 16), (32, 20), (41, 15), (52, 21), (69, 22), (83, 18), (93, 14), (103, 10), (116, 13), (128, 9), (143, 11), (157, 15), (168, 19), (179, 14), (186, 9), (198, 7))
    c = ((0, 11), (10, 8), (21, 9), (33, 12), (40, 6), (58, 13), (66, 14), (78, 10), (90, 6), (97, 4), (107, N), (124, 3), (134, N), (148, 4), (161, 6), (172, 10), (181, 3), (188, N))
    L = Harsh(210, 30, (a, b, c), 406, (((97, 106), (149, 162)), ((20, 31), (39, 45), (83, 92), (157, 167), (168, 178)), ((59, 65), (78, 89))), (2, 3, 3)); L.flat = set(); E = steps(30, ((0, 195), (4, 193), (9, 195), (12, 196), (17, 194), (21, 197), (25, 195))); L.grassy = lambda x, y: x >= E[y]; L.edge_of_sand = E
    L.clear((0, 14), (15, 14), (15, 12), (26, 12), (26, 21), (42, 21), (42, 10), (55, 10), (55, 15), (62, 15), (62, 8), (72, 8), (72, 4), (83, 4), (83, 13), (88, 13), (88, 19), (101, 19), (101, 25), (121, 25), (121, 27), (142, 27), (142, 24), (156, 24), (156, 17), (162, 17), (162, 10), (170, 10), (170, 13), (174, 13), (174, 22), (188, 22), (188, 15), (196, 15), (196, 14), (209, 14))
    L.climb(112, L.edge[0][112]); L.climb(146, L.edge[1][146])
    return L


def verge(L):
    """where sand gives way to grass: the last square of sand is the main tileset's, which has the grass drawn in"""
    E = L.edge_of_sand; cells = {(x, y) for y in range(L.h) for x in range(E[y] - 4, E[y])}; out = lambda x, y: L.inside(x, y) and x >= E[y]
    for (x, y), v in L.auto(cells, out, PATH, INSIDE).items():
        if v != PATH[''] and L.kind(x, y) == 'g' and (x, y) not in L.over: L.over[x, y] = v


def dress406(L):
    from shore import Shore
    D = Shore(); L.sees = D.view()
    def ruin(name, x, y):
        cells = D.ruins[name]
        if not all(L.free(x + i, y + j) or not L.inside(x + i, y + j) or not k and (x + i, y + j) in L.road for (i, j), (m, k) in cells.items()): L.warn.append(('no room for', name, x, y)); return
        for (i, j), (m, k) in cells.items():
            if not L.inside(x + i, y + j): continue
            L.over[x + i, y + j] = m
            if k: L.solid.add((x + i, y + j))
    ruin('north', 191, 12); ruin('south', 191, 17); ruin('pair', 185, 25); ruin('stub', 182, 18); ruin('bit', 134, 22); ruin('stub', 81, 1); ruin('pair', 66, 4)
    signs(L, (5, 16), (206, 12))
    patch(L, (64, 1, 76, 6), (70, 3, 80, 8)); patch(L, (106, 21, 116, 27), (112, 23, 124, 28)); patch(L, (144, 23, 153, 27)); patch(L, (36, 22, 44, 26)); patch(L, (14, 11, 21, 14))
    for s in ((30, 14, 4), (54, 23, 5), (94, 10, 4), (110, 14, 4)): L.scree(*s)
    crack(L); verge(L); was = L.free; L.free = lambda x, y: was(x, y) and (x, y) not in L.flat
    L.wood(200, 8, 210, 13, .1, 3); L.wood(200, 18, 210, 30, .12, 4); L.wood(198, 20, 200, 30, .4, 5)
    L.rim(); tidy(L)
    for x, y in [(x, y) for x in (0, 209) for y in range(13 if x == 0 else 14, 17)]: L.over.pop((x, y), 0); L.solid.discard((x, y))
    for k in range(6): scatter(L, (1 + k * 32, 1, 32 + k * 32 if k < 5 else 190, 28), 20, 80 + k)


def tidy(L):
    """after rim(): a scrap of bare cliff between trees becomes boulders"""
    for x in (0, L.w - 1):
        run = []
        for y in range(L.h + 1):
            if y < L.h and L.over.get((x, y)) in (0x70, 0x71, 0x72) and L.grassy(x, y): run.append(y); continue
            if 0 < len(run) <= 4:
                for j in run: L.over[x, j] = 0xE0
            run = []


ROUTES = {'route404': ('Route404', route404, dress404, ((0, 11), (34, 47), (143, 12), (130, 47))), 'route405': ('Route405', route405, dress405, ((14, 0), (14, 149), (29, 94))),
          'route406': ('Route406', route406, dress406, ((0, 14), (209, 14)))}


def result(name):
    m, f, d, start = ROUTES[name]; L = f(); d(L); g = L.build(); return L, g, L.cells(g, start)


def main(name, border=None):
    m, _, _, start = ROUTES[name]; L, g, c = result(name); w = sorted(set(map(str, L.warn)))
    if '--install' in sys.argv:
        from cavern import write_map, REPLACE
        if w: sys.exit('\n'.join(w))
        REPLACE.add(m); write_map(m, g, c, [(border or T.NORTH.get(0x071, 0x071)) | 1 << 10] * 4 if name != 'route405' else [v | 1 << 10 for v in (0x1D4, 0x1D5, 0x1DC, 0x1DD)]); return
    print(m, '\n'.join(w)); foot = L.flood(c, [start[0]]); up = L.flood(c, [start[0]], climb=True); print('reached on foot', len(foot), [s in foot for s in start], 'climbing', len(up), 'all', sum(k[0] == 0 for r in c for k in r))
    import south; south.Set = (lambda: L.sees) if hasattr(L, 'sees') else T.Set; im = draw(g).convert('RGB'); q = ImageDraw.Draw(im, 'RGBA')
    if '--walk' in sys.argv:
        for y in range(L.h):
            for x in range(L.w):
                if c[y][x][0]: q.rectangle((x * 16, y * 16, x * 16 + 15, y * 16 + 15), fill=(255, 0, 0, 60))
                elif (x, y) not in foot: q.rectangle((x * 16, y * 16, x * 16 + 15, y * 16 + 15), fill=(0, 0, 255, 60))
    if '--grid' in sys.argv:
        for y in range(0, L.h, 2):
            for x in range(0, L.w, 24): q.text((x * 16 + 1, y * 16), str(y), fill=(0, 0, 160, 255))
        for x in range(0, L.w, 2):
            for y in range(0, L.h, 24): q.text((x * 16 + 2, y * 16), str(x), fill=(160, 0, 0, 255))
    im.save(sys.argv[2])


if __name__ == '__main__': main(sys.argv[1])
