"""Tiksi phase 3, the south: Routes 401 and 407, drawn from the installed Tiksi tilesets.

The owner, 16 December 2026: the routes "need to wind and shift in altitude and direction much more (but still keep the general sense of direction", and the maps keep their size.
So the land is shelves of rock rising to the north, each with a broken edge that swings north and south, and the road goes up, along, and down again.

usage: .venv/bin/python -B dev_scripts/tiksi/south.py        draws dev_scripts/tiksi/mockups/{route401,route407}{,_plan}.png
       .venv/bin/python -B dev_scripts/tiksi/south.py --install route407        writes that map. It stops if the map was edited since it was last written.
"""
import collections, os, random, sys
from tk import ROOT, OUT, person, font
sys.path.insert(0, os.path.join(ROOT, 'dev_scripts', 'kantu_falls'))
import cliffs as C
from tileset import Set, NORTH, STONES, BRIDGE
from PIL import Image, ImageDraw

GRASS, SEA, N = 1, 0x170, -9
PATH = {'nw': 0x118, 'n': 0x119, 'ne': 0x11A, 'w': 0x120, '': 0x121, 'e': 0x122, 'sw': 0x128, 's': 0x129, 'se': 0x12A}
SHORE = {'nw': 0x11B, 'n': 0x11C, 'ne': 0x11D, 'w': 0x123, '': 0x124, 'e': 0x125, 'sw': 0x12B, 's': 0x12C, 'se': 0x12D}
INNER = {'sw': 0x145, 'se': 0x146, 'nw': 0x13D, 'ne': 0x13E}
TREE = ((0x1D4, 0x1D5), (0x1DC, 0x1DD))
MESA = ((0x68, 0x69, 0x6A), (0x70, 0x71, 0x72), (0x78, 0x79, 0x7A))


def steps(w, pts):
    o = []
    for i, (x, v) in enumerate(pts): o += [v] * ((pts[i + 1][0] if i + 1 < len(pts) else w) - x)
    return o


class Land:
    def __init__(s, w, h, shelves, seed, flat, tall=None):
        """shelves: for each, the row its cliff stands on, per column. flat: columns where the edge isn't broken up, per shelf. tall: how many rows of rock each cliff is"""
        C.W = w; s.w, s.h = w, h; r = random.Random(seed); lv = []
        s.edge, tall, s.up = [], tall or [2] * len(shelves), [0]
        for i, pts in enumerate(shelves):
            b = steps(w, pts); j = []
            while len(j) < w: j += [r.choice((-1, 0, 0, 1))] * r.randint(2, 5)
            b = [v if v == N or any(a <= x <= z for a, z in flat[i]) else v + j[x] for x, v in enumerate(b)]
            s.edge.append(b); lv += [[v if v == N else v - k for v in b] for k in range(tall[i])]; s.up.append(len(lv))
        s.m = C.M(h, lv, [[GRASS] * w for _ in range(h)])
        for y in range(h):
            for x in range(w):
                if s.m.h[y][x] and s.m.kind(x, y) != 'c': s.m.surf[x, y] = 'g'
        s.over, s.road, s.sand, s.sea, s.solid, s.warn, s.keep = {}, set(), set(), set(), set(), [], set()

    def kind(s, x, y): return s.m.kind(x, y)
    def inside(s, x, y): return 0 <= x < s.w and 0 <= y < s.h
    def free(s, x, y): return s.inside(x, y) and s.kind(x, y) == 'g' and (x, y) not in s.over and (x, y) not in s.road and (x, y) not in s.sand and (x, y) not in s.sea and (x, y) not in s.solid

    def way(s, *pts):
        """a road two squares wide. Where it meets a cliff it becomes a stair"""
        for (x0, y0), (x1, y1) in zip(pts, pts[1:]):
            if x0 != x1 and y0 != y1: s.warn.append(('not straight', x0, y0, x1, y1))
            for y in range(min(y0, y1), max(y0, y1) + 2):
                for x in range(min(x0, x1), max(x0, x1) + 2):
                    if not s.inside(x, y): continue
                    if s.kind(x, y) == 'c':
                        if x0 == x1: s.over[x, y] = 0xAF if x == x0 else 0xCF
                        else: s.warn.append(('road into a cliff', x, y))
                    else: s.road.add((x, y))

    def water(s, top, far):
        """the inlet, from row top[x] down to the far shore at row far[x]"""
        for x, t in enumerate(top):
            for y in range(t, far[x]):
                if s.kind(x, y) == 'g' and s.m.h[y][x] == 0: s.sea.add((x, y)); s.m.base[y][x] = SEA

    def beach(s, *boxes):
        for x0, y0, x1, y1 in boxes:
            for y in range(y0, y1 + 1):
                for x in range(x0, x1 + 1):
                    if s.inside(x, y) and s.kind(x, y) == 'g' and (x, y) not in s.sea: s.sand.add((x, y))

    def drift(s, x, y, w, h):
        """sand blown over the grass"""
        s.beach((x + 1, y, x + w - 2, y + h - 1), (x, y + 1, x + w - 1, y + h - 2))

    def mesa(s, x, y, w, h):
        cells = {(x + i, y + j): MESA[0 if j == 0 else 2 if j == h - 1 else 1][0 if i == 0 else 2 if i == w - 1 else 1] for i in range(w) for j in range(h)}
        if all(s.free(*c) or c in s.sand for c in cells):
            for c, v in cells.items(): s.sand.discard(c); s.over[c] = v; s.solid.add(c)
        else: s.warn.append(('no room for rock', x, y))

    def tree(s, x, y, quiet=True):
        cells = [(x + i, y + j) for j in (0, 1) for i in (0, 1)]
        if any(c in s.keep for c in cells) or not all(s.free(*c) or not s.inside(*c) for c in cells):
            if not quiet: s.warn.append(('no room for tree', x, y))
            return False
        for j in (0, 1):
            for i in (0, 1):
                if s.inside(x + i, y + j): s.over[x + i, y + j] = TREE[j][i]; s.solid.add((x + i, y + j))
        for i in (0, 1):
            u = (x + i, y - 1)
            if s.over.get(u) == 0x1DC + i: s.over[u] = 0x1E4 + i
            elif s.free(*u): s.over[u] = 0x1CE + i
        return True

    def wood(s, x0, y0, x1, y1, gap=0, seed=1):
        r = random.Random(seed)
        for y in range(y0, y1, 2):
            for x in range(x0, x1, 2):
                if r.random() >= gap: s.tree(x, y)

    def chunk(s, x, y, w, h):
        """one outcrop, if every square is open ground"""
        if h < 2 or w < 3 or not all(s.free(x + i, y + j) or (x + i, y + j) in s.sand and (x + i, y + j) not in s.over and (x + i, y + j) not in s.road for i in range(w) for j in range(h)): return False
        s.mesa(x, y, w, h); return True

    def ridge(s, x, y, w=3, kind='rock'):
        """closes a shelf from the cliff above to the cliff (or water) below, so the road is the way round. Broken outcrops, or thorn trees"""
        open_ = lambda a, b: s.inside(a, b) and s.kind(a, b) == 'g' and (a, b) not in s.sea
        r = random.Random(x * 31 + y); y0 = y1 = y
        while any(open_(x + i, y0 - 1) for i in range(w)): y0 -= 1
        while any(open_(x + i, y1 + 1) for i in range(w)): y1 += 1
        b = y0
        while b <= y1:
            done = 0
            if kind == 'tree' and s.tree(x + r.choice((0, 1)), b): done = 2
            else:
                for h in r.sample((3, 4), 2) + [2]:
                    for dx in r.sample((-1, 0, 1), 3):
                        if b + h - 1 <= y1 and s.chunk(x + dx, b, w, h): done = h; break
                    if done: break
            if not done:
                for i in range(-1, w + 1):
                    c = (x + i, b)
                    if s.free(*c) or c in s.sand and c not in s.over and c not in s.road: s.over[c] = 0xE0 if c not in s.sand else 'rock'; s.solid.add(c)
                done = 1
            b += done

    def scree(s, x, y, w=6, seed=0):
        """closes a shelf like ridge(), but as broken ground: outcrops of different sizes, thorn trees and loose boulders, scattered over w columns, then a boulder wherever there is still a way through"""
        at = s.m.h[y][x + w // 2]; open_ = lambda a, b: s.inside(a, b) and s.kind(a, b) == 'g' and s.m.h[b][a] == at and (a, b) not in s.sea   # this shelf only
        r = random.Random(seed or x * 31 + y); y0 = y1 = y
        while any(open_(x + i, y0 - 1) for i in range(w)): y0 -= 1
        while any(open_(x + i, y1 + 1) for i in range(w)): y1 += 1
        for _ in range((y1 - y0 + 1) * w // 5):
            a, b = r.randint(x, x + w - 3), r.randint(y0, y1); k = r.random()
            if k < .4: s.chunk(a, b, r.choice((3, 3, 4)), r.choice((2, 3, 3, 4)))
            elif k < .85: s.tree(r.randint(x, x + w - 2), b)
            elif s.free(a, b): s.over[a, b] = 0xE0; s.solid.add((a, b))
        while True:                                       # from the left side to the right, through what is still open
            ok = lambda a, b: x - 1 <= a <= x + w and y0 <= b <= y1 and open_(a, b) and (a, b) not in s.solid
            prev = {(x - 1, b): None for b in range(y0, y1 + 1) if ok(x - 1, b)}; q = collections.deque(prev); hit = None
            while q and not hit:
                a, b = q.popleft()
                for c in ((a + 1, b), (a - 1, b), (a, b + 1), (a, b - 1)):
                    if c not in prev and ok(*c):
                        prev[c] = (a, b); q.append(c)
                        if c[0] == x + w: hit = c
            if not hit: return
            way = [hit]
            while prev[way[-1]]: way.append(prev[way[-1]])
            can = [c for c in way if (s.free(*c) or c in s.sand and c not in s.over and c not in s.road) and x <= c[0] < x + w]
            if not can: s.warn.append(('the road goes through the scree', x, y)); return
            c = min(can, key=lambda c: (sum(((c[0] + i, c[1] + j) in s.solid or not open_(c[0] + i, c[1] + j)) for i in (-1, 0, 1) for j in (-1, 0, 1)) * -1, abs(c[0] - x - w / 2)))
            s.over[c] = 'rock' if c in s.sand else 0xE0; s.solid.add(c)

    def bar(s, x0, x1, y, h=3):
        """the same, lying along a shelf"""
        r = random.Random(x0 * 7 + y); x = x0
        while x <= x1:
            w = min(r.choice((4, 5, 6)), x1 - x + 1)
            if x1 - x + 1 - w in (1, 2): w = x1 - x + 1
            for dy in r.sample((0, 1), 2) + [-1]:
                if s.chunk(x, y + dy, w, h): break
            else: s.warn.append(('no room for ridge', x, y, w))
            x += w

    def tall(s, x, y, w, h, seed=0):
        r = random.Random(seed or x * 97 + y)
        for j in range(h):
            a, b = r.choice((0, 0, 1, 2)) if j in (0, h - 1) else 0, r.choice((0, 0, 1, 2)) if j in (0, h - 1) else 0
            for i in range(a, w - b):
                if s.free(x + i, y + j): s.over[x + i, y + j] = 0x0D

    def rock(s, *pts):
        for x, y in pts:
            if s.free(x, y): s.over[x, y] = 0xE0; s.solid.add((x, y))
            elif (x, y) in s.sand and (x, y) not in s.over: s.over[x, y] = 'rock'; s.solid.add((x, y))
            else: s.warn.append(('no room for stone', x, y))

    def stack(s, *pts):
        for x, y in pts:
            for j, row in enumerate(C.SP):
                for i, v in enumerate(row):
                    if (x + i, y + j) not in s.sea and s.m.surf.get((x + i, y + j)) != 'w': s.warn.append(('sea rock out of the water', x, y))
                    s.over[x + i, y + j] = v; s.solid.add((x + i, y + j))

    def stone(s, x, y):
        for j in (0, 1): s.over[x, y - 1 + j] = STONES['g'][j]; s.solid.add((x, y - 1 + j)) if j else None

    def ford(s, x0, x1, y):
        """a shallow place, three rows deep, across a river"""
        for j, v in enumerate((0x1AE, 0x19E, 0x1BE)):
            for x in range(x0, x1 + 1): s.over[x, y + j] = 0x19F if x == x0 else 0x19D if x == x1 else v; s.road.discard((x, y + j))

    def bridge(s, x0, x1, y):
        """Kantu Falls' plank bridge, one row wide"""
        for x in range(x0, x1 + 1):
            s.over[x, y] = BRIDGE[0] if x == x0 else BRIDGE[2] if x == x1 else BRIDGE[1]
            for j in (-1, 0, 1): s.road.discard((x, y + j))

    def auto(s, cells, outside, table, inner=None):
        g = {}
        for x, y in cells:
            I = lambda a, b: not outside(a, b)
            n, d, l, r = I(x, y - 1), I(x, y + 1), I(x - 1, y), I(x + 1, y)
            k = ('' if n else 'n') + ('' if d else 's') + ('' if l else 'w') + ('' if r else 'e')
            if k not in table: s.warn.append(('thin', x, y, k)); k = k[:2] if k[:2] in table else k[:1]
            if not k and inner:
                for q, (a, b) in {'nw': (-1, -1), 'ne': (1, -1), 'sw': (-1, 1), 'se': (1, 1)}.items():
                    if outside(x + a, y + b): k = q; g[x, y] = inner[q]; break
                else: g[x, y] = table['']
            else: g[x, y] = table[k]
        return g

    def build(s):
        s.warn += [w for w in s.m.warn if w[0] != 'clamp']; s.m.warn = []
        sand = s.sand | {c for c in s.road if c not in s.sand}
        wet = lambda x, y: (x, y) in s.sea
        dry = lambda x, y: s.inside(x, y) and (x, y) not in sand and (x, y) not in s.sea and s.over.get((x, y)) not in (0xAF, 0xCF, 0x19D, 0x19F)
        ground = s.auto(sand, dry, PATH)
        for c, v in s.auto({c for c in sand if any((c[0] + a, c[1] + b) in s.sea for a in (-1, 0, 1) for b in (-1, 0, 1))}, wet, SHORE, INNER).items():
            if v != 0x124: ground[c] = v
        s.m.over = {**{c: v for c, v in ground.items()}, **{c: v for c, v in s.over.items() if v != 'rock'}}
        g = s.m.build()
        for (x, y), v in s.over.items():
            if v == 'rock': g[y][x] = NORTH[0xE0]
        return g


def walk(L, g, start, swim=False):
    """every square the player can reach on foot"""
    at = Set().at; ok = lambda x, y: L.inside(x, y) and (x, y) not in L.solid and (L.over.get((x, y)) in (0xAF, 0xCF, 0xA7) or L.kind(x, y) == 'g' or (x, y) in L.over and at[g[y][x]] & 255 in (0x17, 0x70) or swim and at[g[y][x]] & 255 in (0x10, 0x11, 0x12, 0x13, 0x15)) and (swim or at[g[y][x]] & 255 not in (0x10, 0x11, 0x12, 0x13, 0x15) or (x, y) in L.sand)
    seen, q = {start}, collections.deque([start])
    while q:
        x, y = q.popleft()
        for a, b in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
            if (a, b) not in seen and ok(a, b): seen.add((a, b)); q.append((a, b))
    return seen


def draw(g):
    s = Set(); o = Image.new('RGB', (len(g[0]) * 16, len(g) * 16))
    for y, r in enumerate(g):
        for x, v in enumerate(r): o.paste(s.img(v & 1023), (x * 16, y * 16))
    return o


# ---- Route 401: 180 x 36, Furong in the east to Gavani Path in the west ---------------------------------------------------------------------
def route401():
    e1 = ((0, 24), (9, 27), (20, 25), (28, 21), (41, 24), (62, 23), (71, 20), (74, 22), (80, 20), (86, 23), (90, 27), (104, 24), (108, 21), (116, 18), (128, 19), (138, 16), (151, 18), (159, 14), (168, 10), (170, N))
    e2 = ((0, 13), (12, 14), (21, 10), (30, 12), (39, 13), (47, 11), (59, 13), (70, 8), (81, 9), (88, 13), (98, 14), (101, 10), (106, 12), (114, 8), (124, 10), (134, 6), (145, 9), (154, 7), (164, 5), (168, N))
    e3 = ((0, 5), (8, 3), (15, N), (68, N), (74, 2), (90, 3), (98, 1), (103, N))
    L = Land(180, 36, (e1, e2, e3), 11, (((3, 6), (9, 18), (21, 24), (29, 32), (50, 60), (65, 68), (75, 78), (109, 112), (145, 148), (162, 165)), ((6, 9), (16, 19), (33, 36), (47, 58), (83, 86), (101, 104), (156, 159)), ()), (2, 3, 3))
    U = L.up
    # the river from Route 402: over two falls, then into the inlet
    for a in ((53, 0, 57, 8, U[2]), (53, 12, 57, 22, U[1])): L.m.paint(*a[:4], 'w', a[4])
    L.m.fall(53, 57, 9, 11); L.m.fall(53, 57, 23, 24)
    L.water(steps(180, ((0, 36), (19, 33), (21, 32), (27, 30), (33, 31), (38, 29), (45, 27), (52, 25), (59, 28), (63, 30), (72, 31), (80, 29), (85, 27), (88, 24), (104, 26), (107, 28), (113, 29), (119, 30), (123, 31), (126, 32), (128, 36))), steps(180, ((0, 33), (30, 32), (36, 33), (58, 32), (64, 33), (78, 32), (92, 33), (110, 34), (124, 33))))
    L.beach((20, 22, 128, 33), (120, 20, 127, 30), (126, 24, 130, 31))
    L.sand -= {(x, y) for x in range(41, 61) for y in (21, 22)}
    L.keep = {(x, y) for a, b, c, d in ((152, 28, 153, 35), (152, 28, 161, 29), (160, 20, 161, 29)) for x in range(a, c + 1) for y in range(b, d + 1)}   # the hidden way to Route 410
    # the road
    L.way((179, 8), (173, 8), (173, 18), (163, 18), (163, 10), (157, 10), (157, 2), (152, 2), (152, 0))
    L.way((158, 10), (153, 10), (153, 13), (146, 13), (146, 22), (138, 22), (138, 26), (128, 26))
    L.way((110, 23), (110, 15), (104, 15)); L.way((104, 15), (102, 15), (102, 4), (98, 4), (98, 7), (90, 7), (90, 5), (84, 5), (84, 13), (80, 13), (80, 16), (76, 16), (76, 24))
    L.way((66, 25), (66, 18), (61, 18), (61, 15), (58, 15)); L.way((51, 15), (49, 15), (49, 6), (44, 6), (44, 0))
    L.way((45, 6), (39, 6), (39, 4), (34, 4), (34, 16), (30, 16), (30, 23)); L.way((22, 28), (22, 18), (17, 18), (17, 8), (11, 8), (11, 7), (7, 7), (7, 17), (4, 17), (4, 30), (14, 30), (14, 28))
    L.bridge(53, 57, 16)
    L.over[14, 26] = 0x9F; L.over[14, 27] = 0xA7
    for a in ((129, 14, 7), (129, 2, 7), (68, 14, 7), (40, 18, 8), (25, 17, 5), (17, 30, 5), (9, 19, 7)): L.scree(*a)
    return L


def dress401(L):
    for x, y in ((12, 29), (17, 29), (42, 3), (47, 3), (42, 9), (151, 5), (155, 5)): L.stone(x, y)
    L.stack((40, 30), (83, 30), (98, 29), (63, 31), (93, 28), (101, 31))
    L.mesa(88, 16, 3, 3); L.mesa(117, 11, 5, 3); L.mesa(93, 19, 5, 3); L.mesa(140, 12, 3, 3); L.mesa(122, 22, 3, 3); L.mesa(36, 24, 3, 3); L.mesa(165, 20, 4, 3)
    L.wood(132, 30, 180, 36, 0, 3); L.wood(154, 22, 180, 30, .06, 4); L.wood(176, 0, 180, 6, 0); L.wood(176, 12, 180, 22, 0); L.wood(170, 0, 176, 6, .1, 8); L.wood(142, 28, 152, 30, 0, 5); L.wood(166, 12, 172, 16, .3, 2)
    L.wood(126, 34, 180, 36, 0); L.wood(0, 34, 130, 36, 0); L.wood(0, 25, 3, 34, 0); L.wood(8, 32, 18, 34, 0, 2)
    for y, a, b, gp, sd in ((0, 60, 72, .1, 1), (0, 108, 151, .12, 2), (0, 158, 168, .1, 3), (0, 26, 43, .1, 4), (0, 47, 52, 0, 5), (0, 16, 26, .2, 6), (2, 112, 134, .55, 7), (2, 18, 30, .5, 8)): L.wood(a, y, b, y + 2, gp, sd)
    for x, y in ((149, 24), (151, 27), (143, 25), (132, 22), (134, 28), (161, 1), (127, 13), (131, 14), (114, 12), (106, 17), (64, 5), (62, 8), (68, 15), (72, 16), (47, 18), (44, 20), (38, 17), (27, 13), (24, 13), (10, 19), (1, 17), (1, 8), (2, 20), (19, 4), (60, 4), (120, 14), (136, 9)): L.tree(x, y)
    for a in ((165, 8, 4, 2), (140, 24, 3, 4), (150, 15, 4, 2), (134, 12, 5, 4), (112, 14, 4, 4), (123, 14, 4, 3), (113, 3, 6, 3), (88, 9, 6, 3), (89, 21, 7, 3), (78, 11, 5, 2), (70, 16, 4, 3), (62, 10, 5, 2), (60, 20, 4, 2), (43, 15, 5, 4), (36, 8, 6, 3), (38, 14, 4, 2), (22, 3, 7, 4), (25, 21, 4, 2), (9, 17, 6, 4), (12, 3, 4, 3), (1, 10, 4, 2), (6, 26, 2, 3), (128, 22, 6, 3), (137, 2, 8, 3), (156, 19, 5, 2)): L.tall(*a)
    for a in ((137, 3, 7, 3), (120, 5, 8, 4), (104, 18, 5, 4), (92, 16, 7, 3), (70, 4, 4, 3) if False else (63, 2, 5, 3), (29, 6, 5, 3), (19, 20, 4, 3) if False else (12, 11, 4, 3), (41, 10, 6, 2), (112, 11, 5, 4), (66, 5, 8, 3), (33, 18, 8, 3), (22, 6, 6, 3), (1, 14, 5, 3), (144, 4, 7, 3)): L.drift(*a)
    L.rock((118, 26), (113, 26), (107, 25), (79, 25), (71, 28), (63, 27), (34, 27), (27, 27), (29, 29), (124, 29), (100, 18), (130, 4), (46, 26), (27, 4), (6, 21), (9, 10), (66, 10))
    return L


# ---- Route 407: 60 x 120, Route 401 in the south to Ube City in the north-west ----------------------------------------------------------------
def route407():
    e1 = ((0, 106), (10, 108), (21, 102), (33, 96), (41, 91), (53, 98))
    e2 = ((0, 92), (13, 84), (27, 80), (42, 76), (47, 82))
    e3 = ((0, 76), (11, 70), (22, 66), (30, 64), (40, 60), (52, 56))
    e4 = ((0, 42), (12, 41), (21, 46), (33, 40), (45, 36), (55, 34))
    e5 = ((0, N), (15, 8), (19, 9), (27, 20), (37, 24), (44, 26), (53, 22))
    e6 = ((0, N), (36, 5), (42, 8), (50, 10), (56, 7))
    L = Land(60, 120, (e1, e2, e3, e4, e5, e6), 5, (((14, 17), (26, 29), (45, 48)), ((20, 23), (30, 39), (53, 56)), ((15, 18), (30, 39)), ((27, 30), (37, 40), (49, 52)), ((31, 34), (45, 48)), ()), (2, 3, 2, 3, 4, 3))
    U = L.up
    # a tarn on the third shelf, its stream, and two falls; the last pool sinks into the sand
    P = L.m.paint
    P(10, 52, 19, 57, 'w', U[3]); P(9, 53, 20, 56, 'w', U[3]); P(21, 54, 36, 56, 'w', U[3]); P(33, 54, 36, 62, 'w', U[3]); L.m.fall(33, 36, 63, 64)
    P(31, 65, 38, 70, 'w', U[2]); P(30, 66, 39, 69, 'w', U[2]); P(33, 71, 36, 77, 'w', U[2]); L.m.fall(33, 36, 78, 80)
    P(31, 81, 38, 86, 'w', U[1]); P(30, 82, 39, 85, 'w', U[1])
    L.way((44, 119), (44, 112), (34, 112), (34, 115), (22, 115), (22, 112), (15, 112), (15, 98), (21, 98), (21, 95), (27, 95), (27, 107), (37, 107), (37, 101), (46, 101), (46, 86), (54, 86), (54, 74), (50, 74), (50, 68), (43, 68), (43, 72), (39, 72), (39, 74), (37, 74))
    L.way((32, 74), (26, 74), (26, 76), (16, 76), (16, 63), (9, 63), (9, 60), (5, 60), (5, 48), (14, 48), (14, 50), (28, 50), (28, 35), (38, 35), (38, 45), (42, 45), (42, 48), (50, 48), (50, 31), (46, 31), (46, 17), (41, 17), (41, 14), (32, 14), (32, 25), (24, 25), (24, 29), (17, 29), (17, 20), (10, 20), (10, 14), (0, 14))
    L.way((21, 88), (21, 77))
    L.bridge(33, 36, 75)
    L.bar(26, 58, 109); L.ridge(23, 107); L.ridge(33, 90); L.ridge(33, 46); L.ridge(42, 31); L.bar(25, 40, 28); L.ridge(22, 34)
    return L


def dress407(L):
    L.wood(0, 112, 12, 120, .05, 1); L.wood(0, 108, 8, 112, .1, 1); L.wood(48, 110, 60, 120, .08, 2); L.wood(56, 100, 60, 110, .1, 2); L.wood(12, 118, 43, 120, 0, 3); L.wood(47, 118, 60, 120, 0, 3)
    L.wood(0, 94, 4, 104, .1, 4); L.wood(56, 84, 60, 96, .1, 4); L.wood(0, 78, 4, 90, .1, 5); L.wood(56, 60, 60, 78, .1, 5); L.wood(0, 44, 4, 74, .12, 6); L.wood(56, 38, 60, 54, .1, 6); L.wood(0, 17, 8, 40, .1, 7); L.wood(0, 0, 14, 12, .06, 7); L.wood(56, 12, 60, 32, .1, 8); L.wood(16, 0, 60, 4, .1, 9)
    L.mesa(27, 92, 4, 3) if False else None
    L.mesa(39, 104, 4, 3); L.mesa(16, 92, 4, 3); L.mesa(48, 94, 4, 3) if False else None; L.mesa(41, 80, 4, 3); L.mesa(6, 81, 4, 3); L.mesa(44, 63, 4, 4); L.mesa(22, 70, 3, 3) if False else None; L.mesa(22, 59, 5, 3); L.mesa(41, 51, 4, 4); L.mesa(9, 32, 5, 4); L.mesa(36, 27, 4, 4); L.mesa(22, 13, 4, 4); L.mesa(51, 14, 4, 3)
    L.stone(42, 116); L.stone(47, 116); L.stone(12, 45); L.stone(8, 12); L.stone(8, 18)
    for x, y in ((30, 110), (40, 114), (18, 108) if False else (24, 108), (50, 103), (43, 97), (23, 93), (9, 98), (6, 101), (33, 91), (25, 86), (44, 88), (51, 90), (12, 88), (10, 73), (42, 66), (52, 66), (51, 60), (27, 69), (20, 62), (30, 60), (7, 44), (22, 47), (45, 42), (52, 41), (34, 46), (21, 41), (14, 38), (18, 34), (30, 30), (43, 22), (36, 15), (49, 19), (20, 16), (13, 24), (12, 8), (29, 10)): L.tree(x, y)
    for a in ((24, 109, 6, 3), (37, 116, 5, 2), (49, 105, 6, 4), (29, 103, 5, 3), (5, 96, 7, 4), (21, 88, 1, 1), (24, 89, 7, 4), (48, 87, 5, 4), (40, 86, 5, 3), (5, 86, 5, 3), (6, 74, 6, 4), (40, 70, 3, 5), (51, 70, 4, 5), (45, 73, 4, 3), (18, 71, 4, 4), (25, 62, 4, 3), (40, 55, 5, 4), (48, 50, 5, 4), (7, 49, 5, 3), (17, 47, 4, 2), (30, 48, 6, 4), (4, 44, 1, 1), (31, 41, 1, 1), (20, 35, 5, 5), (40, 30, 5, 4), (51, 28, 4, 5), (27, 27, 4, 3), (10, 24, 5, 4), (35, 17, 4, 2), (49, 13, 1, 1), (41, 11, 6, 2), (25, 18, 1, 1), (18, 11, 4, 3), (36, 10, 4, 3)): L.tall(*a)
    for a in ((37, 109, 6, 3), (16, 104, 5, 3) if False else (8, 110, 6, 4), (49, 99, 7, 3), (24, 94, 1, 1) if False else (30, 98, 5, 4), (28, 87, 13, 3), (13, 79, 6, 4), (46, 78, 6, 2) if False else (43, 78, 5, 2), (24, 71, 5, 2), (10, 65, 5, 4), (45, 57, 6, 3), (22, 51, 7, 2), (43, 38, 5, 3), (22, 31, 6, 4), (47, 24, 1, 1) if False else (38, 20, 2, 1) if False else (52, 24, 4, 3), (26, 12, 4, 3), (13, 35, 6, 3), (46, 43, 8, 4), (45, 93, 8, 4), (4, 88, 8, 4), (16, 112, 5, 3), (50, 62, 6, 4), (6, 69, 6, 4), (41, 29, 4, 4), (14, 24, 8, 4), (28, 8, 7, 3)): L.drift(*a)
    L.rock((34, 110), (19, 116), (11, 103), (35, 104), (44, 84), (30, 89), (15, 81), (29, 73), (41, 66), (13, 67), (8, 58), (31, 52), (46, 46), (33, 36) if False else (25, 38), (34, 28), (48, 22), (36, 13), (14, 17), (21, 26), (53, 18))
    return L


# ---- people, items and the sheets to pick from ------------------------------------------------------------------------------------------------
# trainers and items are first drafts: places, not teams
WHO = {'route401': {'trainers': (('fisherman', 121, 28), ('black_belt', 148, 12), ('tuber_m', 80, 27), ('hiker', 99, 8), ('woman_5', 42, 7), ('expert_m', 22, 18)),
                    'people': (('expert_f', 14, 28), ('fisherman', 169, 10)), 'items': ((162, 3), (119, 4), (96, 25), (69, 3), (5, 5), (40, 33)), 'crates': ((116, 24), (117, 24), (117, 25), (114, 28), (111, 27)), 'boat': (105, 27)},
       'route407': {'trainers': (('camper', 33, 108), ('picnicker', 48, 86), ('hiker', 29, 76), ('man_4', 12, 48), ('black_belt', 46, 33)),
                    'people': (('lass', 47, 20),), 'items': ((55, 106), (4, 84), (53, 62), (55, 46), (36, 11)), 'crates': (), 'boat': None}}


def sprite(im, rel, x, y, box=None):
    b = Image.open(os.path.join(ROOT, 'graphics', 'object_events', 'pics', 'misc', rel + '.png'))
    if b.mode == 'P': a = b.convert('RGBA'); z = Image.new('L', b.size); z.putdata([255 if v else 0 for v in b.tobytes()]); a.putalpha(z)
    else: a = b.convert('RGBA')
    if box: a = a.crop(box)
    im.paste(a, (x * 16 + 8 - a.width // 2, y * 16 + 16 - a.height), a)


def picture(name, L):
    im = draw(L.g); w = WHO[name]
    for x, y in w['items']:
        if (x, y) in L.solid or L.kind(x, y) != 'g' or (x, y) in L.sea: print('item off its ground', name, x, y)
        sprite(im, 'ball_poke', x, y, (0, 0, 16, 32) if Image.open(os.path.join(ROOT, 'graphics/object_events/pics/misc/ball_poke.png')).height > 16 else (0, 0, 16, 16))
    for x, y in w['crates']: sprite(im, 'moving_box', x, y)
    for p in w['trainers'] + w['people']:
        if p[1:] in L.solid or L.kind(*p[1:]) != 'g' or p[1:] in L.sea: print('person off their ground', name, p)
        person(im, *p)
    return im


def journey(L, a, b, off=1):
    """the shortest way on foot; off=3 keeps to the road where there is one. -> [(x, y)]"""
    import heapq
    cost, prev, q = {a: 0}, {}, [(0, a)]
    while q:
        c, u = heapq.heappop(q)
        if u == b: break
        for v in ((u[0] + 1, u[1]), (u[0] - 1, u[1]), (u[0], u[1] + 1), (u[0], u[1] - 1)):
            if v in L.seen:
                n = c + (1 if v in L.road or L.over.get(v) in (0xAF, 0xCF) else off)
                if n < cost.get(v, 10**9): cost[v] = n; prev[v] = u; heapq.heappush(q, (n, v))
    o = [b]
    while o[-1] != a: o.append(prev[o[-1]])
    return o[::-1]


def climbs(L, way):
    """the shelf under each step, and how often it goes up and down"""
    lv = [next((i for i in range(len(L.up) - 1, -1, -1) if L.m.h[y][x] >= L.up[i]), 0) for x, y in way if L.kind(x, y) != 'c']
    up = sum(b > a for a, b in zip(lv, lv[1:])); return up, sum(b < a for a, b in zip(lv, lv[1:]))


def graph(L, way, w, h):
    o = Image.new('RGB', (w, h), (34, 37, 48)); d = ImageDraw.Draw(o); n = len(way); top = len(L.m.B) - 1
    at = lambda i: (10 + i * (w - 20) // (n - 1), h - 10 - L.m.h[way[i][1]][way[i][0]] * (h - 24) // max(L.m.h[y][x] for x, y in way))
    pts = [at(i) for i in range(n)]; d.polygon([(10, h - 4)] + pts + [(w - 10, h - 4)], fill=(120, 72, 78)); d.line(pts, fill=(255, 210, 90), width=4)
    return o


def label(d, x, y, t, f, fill=(255, 255, 255)):
    for a in (-2, 0, 2):
        for b in (-2, 0, 2): d.text((x + a, y + b), t, font=f, fill=(24, 26, 34))
    d.text((x, y), t, font=f, fill=fill)


ROUTES = {'route401': (route401, dress401, (179, 8), {'Route 407': (152, 0), 'Route 402': (44, 0), 'Gavani Path': (14, 28), 'Route 410': (152, 35)}, 'Gavani Path'),
          'route407': (route407, dress407, (44, 119), {'Ube City': (0, 14), 'the short way': (21, 86)}, 'Ube City')}


def make(name):
    f, d, start, ends, last = ROUTES[name]; L = d(f()); L.g = L.build(); L.seen = walk(L, L.g, start)
    print(name, 'reached', len(L.seen), {k: v in L.seen for k, v in ends.items()})
    for w in sorted(set(map(str, L.warn))):
        if 'thin' not in w: print('  ', w)
    L.seen -= set(EXTRA.get(name, {}).get('cut', ()))               # the long way round, without Cut
    L.way_there = journey(L, start, ends[last], 3); L.cut = journey(L, start, ends[last]); print('   cutting corners: steps', len(L.cut), 'up and down', climbs(L, L.cut)); print('   steps', len(L.way_there), 'up and down', climbs(L, L.way_there)); return L


def sheets():
    BG, GOLD, SOFT = (24, 26, 34), (255, 210, 90), (206, 212, 226); f = font(21, True)
    L = make('route401'); im = picture('route401', L); im.save(OUT + '/route401.png'); u, v = climbs(L, L.way_there)
    o = Image.new('RGB', (1500, 1500), BG); d = ImageDraw.Draw(o)
    d.text((30, 20), 'Route 401: Furong Village to Gavani Path', font=font(40, True), fill='white')
    d.text((30, 72), f'Same size as now, 180 x 36. The road is {len(L.way_there)} steps, and climbs {u} times and drops {v} times on the way.', font=font(23), fill=SOFT)
    o.paste(im.crop((1440, 0, 2880, 576)), (30, 116)); o.paste(im.crop((0, 0, 1440, 576)), (30, 722))
    def tag(x, y, t): label(d, 30 + (x % 90) * 16, (116 if x >= 90 else 722) + y * 16, t, f)
    for a in ((166, 7, 'from Furong Village'), (153, .2, 'up to Route 407'), (151, 33, 'the locals\' path to Route 410'), (111, 21.4, 'smugglers\' crates'), (91, 2.2, 'cliff path'), (46.5, .2, 'up to Route 402'), (59, 13.2, 'bridge'), (10, 22.4, 'Gavani Path'), (60, 29.6, 'the inlet')): tag(*a)
    d.text((30, 1318), 'How high the road is, from Furong (left) to Gavani Path (right)', font=font(23, True), fill=GOLD); o.paste(graph(L, L.way_there, 1440, 130), (30, 1352)); o.save(OUT + '/route401_plan.png')
    L = make('route407'); im = picture('route407', L); im.save(OUT + '/route407.png'); u, v = climbs(L, L.way_there)
    o = Image.new('RGB', (2010, 1290), BG); d = ImageDraw.Draw(o)
    d.text((30, 20), 'Route 407: Route 401 to Ube City', font=font(40, True), fill='white')
    d.text((30, 72), f'Same size as now, 60 x 120. The road is {len(L.way_there)} steps, and climbs {u} times and drops once on the way. Start at the bottom of the left half; the right half carries on from its top.', font=font(23), fill=SOFT)
    o.paste(im.crop((0, 960, 960, 1920)), (30, 116)); o.paste(im.crop((0, 0, 960, 960)), (1020, 116))
    def tag(x, y, t): label(d, (30 if y >= 60 else 1020) + x * 16, 116 + (y % 60) * 16, t, f)
    for a in ((37, 118, 'from Route 401'), (37.5, 73, 'bridge'), (24, 84.5, 'Cut: the short way'), (1, 12.4, 'to Ube City'), (11, 53.5, 'the tarn')): tag(*a)
    d.text((30, 1090), 'How high the road is, from Route 401 (left) to Ube City (right)', font=font(23, True), fill=GOLD); o.paste(graph(L, L.way_there, 1950, 140), (30, 1126)); o.save(OUT + '/route407_plan.png')


# ---- installing a route the owner has picked --------------------------------------------------------------------------------------------------
# what the map has that the drawing doesn't: signs, and the Cut trees (objects) that the walk must not go through
EXTRA = {'route401': {'map': 'Route401', 'sign': ((171, 9), (151, 2), (46, 3)), 'cut': (), 'start': (179, 8), 'clear': ((172, 179, 0, 35),)},
         'route407': {'map': 'Route407', 'sign': ((43, 116),), 'cut': ((21, 85), (22, 85)), 'start': (44, 119), 'clear': ((0, 7, 0, 40),)}}
SWIM = (0x10, 0x11, 0x12, 0x13, 0x15)


def cells(name, L):
    """[(collision, height)] for every square. Flat ground that can't be reached, even with Cut, Surf and Waterfall, is solid"""
    at = Set().at; e = EXTRA[name]
    for x, y in e['sign']:
        if not L.free(x, y): sys.exit(f'no room for the sign at {x}, {y}')
        L.g[y][x] = 3; L.solid.add((x, y))
    for x0, x1, y0, y1 in e['clear']:
        bad = [(x, y, hex(L.g[y][x])) for y in range(y0, y1 + 1) for x in range(x0, x1 + 1) if L.g[y][x] >= 512]
        if bad: sys.exit(f'second-tileset squares next to a map with another one: {bad}')
    ends = {(x + d, y) for (x, y), v in L.over.items() if v in (BRIDGE[0], BRIDGE[2]) for d in [-1 if v == BRIDGE[0] else 1]}
    def cell(x, y):
        v = L.g[y][x]
        if (x, y) in L.solid: return (1, 0)
        if v in BRIDGE: return (0, 15 if v == BRIDGE[1] else 4)        # as on Kantu Falls: walk over it, surf under it
        if v == 0xA7 or (x, y) in ends: return (0, 0)
        if at[v] & 255 in SWIM: return (0, 1)
        return (1, 0) if L.kind(x, y) == 'c' and v not in (0xAF, 0xCF) else (0, 3)
    c = [[cell(x, y) for x in range(L.w)] for y in range(L.h)]
    seen, q = {e['start']}, collections.deque([e['start']])
    while q:
        x, y = q.popleft()
        for a, b in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
            if L.inside(a, b) and (a, b) not in seen and c[b][a][0] == 0: seen.add((a, b)); q.append((a, b))
    for y in range(L.h):
        for x in range(L.w):
            if c[y][x] == (0, 3) and (x, y) not in seen: c[y][x] = (1, 0)
    return c


def install(name):
    import hashlib, json, struct, subprocess
    L = make(name); c = cells(name, L); m = EXTRA[name]['map']; h = lambda b: hashlib.sha1(b).hexdigest()
    log = os.path.join(ROOT, 'dev_scripts', 'tiksi', 'installed_maps.json'); had = json.load(open(log))
    l = next(l for l in json.load(open(os.path.join(ROOT, 'data', 'layouts', 'layouts.json')))['layouts'] if l.get('id') == 'LAYOUT_' + name.upper())
    if (l['width'], l['height']) != (L.w, L.h): sys.exit('the map has another size')
    f = os.path.join(ROOT, l['blockdata_filepath']); new = b''.join(struct.pack('<H', L.g[y][x] | c[y][x][0] << 10 | c[y][x][1] << 12) for y in range(L.h) for x in range(L.w))
    if h(open(f, 'rb').read()) not in (had.get(m, PLACEHOLDER.get(m)), h(new)): sys.exit(m + ' was edited since it was last written, so nothing was changed')
    open(f, 'wb').write(new); had[m] = h(new); json.dump(had, open(log, 'w'), indent=1); print('installed', m)


PLACEHOLDER = {'Route401': 'ff3625ff45c7d04d3ad1b8aea47e8e796082a492', 'Route407': '1bb3f4206d3be64332abed614aed1a882ca9b784'}                                   # the maps before phase 3


if __name__ == '__main__':
    if '--install' in sys.argv: install(sys.argv[sys.argv.index('--install') + 1])
    else: sheets()
