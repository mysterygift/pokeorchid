"""Natural-looking outdoor maps for Tosa's in-between routes. Read only: nothing here writes a map.

A map is sketched as text, one letter to a 2 x 2 block, then every edge is worked out from the shapes:
  #  woods     g  tall grass     f  flowers     .  open ground     ~  water (its shores are rounded)
Roads are lines through points, and may run at a slant. Rock is given as outlines at a height (climb.py), so its faces, corners and
steps follow from the land.
"""
import os, sys, json, random
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, os.path.join(HERE, '..', 'kantu_haru'))
from climb import *            # noqa: Climb, Map, draw, kit, load, G, TALL, FLOW, WATER, ROOT...
import overview_kit as ov
HERE = os.path.dirname(os.path.abspath(__file__))
PIECES = json.load(open(os.path.join(HERE, 'pieces.json'))) if os.path.exists(os.path.join(HERE, 'pieces.json')) else {}
OUT = os.path.join(HERE, 'mockups'); os.makedirs(OUT, exist_ok=True)
R = lambda x0, y0, x1, y1: [(x, y) for y in range(y0, y1 + 1) for x in range(x0, x1 + 1)]
CARROT, SPROUT, LEAF, TURNIP, CABBAGE, PUMPKIN, BERRY, WHEAT, CORN, BLOOM = 0x226, 0x222, 0x224, 0x228, 0x22A, 0x22C, 0x22E, 0x230, 0x232, 0x234
PAVE = {(-1, -1): 0x208, (0, -1): 0x209, (1, -1): 0x20A, (-1, 0): 0x210, (0, 0): 0x211, (1, 0): 0x212, (-1, 1): 0x218, (0, 1): 0x219, (1, 1): 0x21A}
STONE = {0x068, 0x069, 0x06A, 0x06B, 0x06C, 0x06D, 0x070, 0x071, 0x072, 0x073, 0x074, 0x075, 0x078, 0x079, 0x07A, 0x07B, 0x07C, 0x07D, 0x089, 0x08A, 0x0BE, 0x0BF, 0x0AF, 0x0CF, 0x0E1, 0x3EB}


class Wild(Map):
    def __init__(s, W, H, ts, seed=1, own=False):
        super().__init__([[G] * W for _ in range(H)], [[0] * W for _ in range(H)]); s.ts = ts; s.rnd = random.Random(seed); s.own = own; s.bridge = set(); s.stone = set(); s.wet = set(); s.way = set(); s.h = {}; s.wood = set()
        s.L = [[0] * W for _ in range(H)]; s.name = {}; s.floor = set(); s.top0 = 0; s.pieces = json.load(open(HERE + '/pieces_bura_city.json')) if ts == 'gTileset_BuraCity' else PIECES
    # pieces of gTileset_TosaRoutes, by the number they had where they came from; other tilesets (own) use the old number itself
    def p(s, name, i): return i if s.own else s.pieces['%s:%s' % (name, i if isinstance(i, str) else '%03X' % i)]
    def free(s, x, y):
        if s.g[y][x] not in (G, TALL, FLOW): s.err.append(('not plain grass', x, y, s.g[y][x]))
        else: s.g[y][x] = G
    # ---- rock ----
    def rock(s, terraces, turf=()):
        c = Climb(s.W, s.H, terraces); s.err += c.err; s.crag = c
        for t in turf: c.turf(*t)
        for y in range(s.H):
            for x in range(s.W):
                if c.L[y][x]: s.g[y][x] = c.g[y][x]; s.solid[y][x] = c.solid[y][x]; s.stone.add((x, y))
        s.floor = c.floor; s.L = c.L; s.name = c.name; c.g, c.solid = s.g, s.solid; c.err = s.err
        return c
    # ---- shapes ----
    def cells(s, rows, ch, x0=0, y0=0): return {(x0 + 2 * i + a, y0 + 2 * j + b) for j, r in enumerate(rows) for i, k in enumerate(r) if k in ch for a in (0, 1) for b in (0, 1) if 0 <= x0 + 2 * i + a < s.W and 0 <= y0 + 2 * j + b < s.H}
    def smooth(s, c, wear=0.0, keep=2):
        """round a blocky shape: cut its corners, wear or swell the long sides, and leave nothing one square wide"""
        c = set(c); off = lambda x, y: (x, y) not in c and 0 <= x < s.W and 0 <= y < s.H
        cut = {(x, y) for x, y in c if (off(x - 1, y) or off(x + 1, y)) and (off(x, y - 1) or off(x, y + 1))}; c -= cut
        for d in ((0, -1), (0, 1), (-1, 0), (1, 0)):                          # shallow bites and bulges, three or more long
            edge = sorted((k for k in c if off(k[0] + d[0], k[1] + d[1])), key=lambda k: (k[1], k[0]) if d[1] else (k[0], k[1])); run = []
            for k in edge + [None]:
                if k and (not run or (k[0] - run[-1][0], k[1] - run[-1][1]) == ((1, 0) if d[1] else (0, 1))): run.append(k); continue
                if len(run) >= 6 and s.rnd.random() < wear:
                    n = s.rnd.randint(3, len(run) - 2); a = s.rnd.randint(1, max(1, len(run) - n - 1)); part = run[a:a + n]
                    if s.rnd.random() < .5: c -= set(part)
                    else: c |= {(x + d[0], y + d[1]) for x, y in part if 0 <= x + d[0] < s.W and 0 <= y + d[1] < s.H}
                run = [k] if k else []
        for _ in range(6):                                                    # nothing thinner than `keep`
            on = lambda x, y: (x, y) in c or not (0 <= x < s.W and 0 <= y < s.H)
            k = {(x, y) for x, y in c if any(all(on(x + i - a, y + j - b) for i in range(keep) for j in range(keep)) for a in range(keep) for b in range(keep))}
            fill = {(x + 1, y) for x, y in k if (x + 1, y) not in k and (x + 2, y) in k} | {(x, y + 1) for x, y in k if (x, y + 1) not in k and (x, y + 2) in k}
            k |= {q for q in fill if q[0] < s.W and q[1] < s.H}
            if k == c: break
            c = k
        return c
    def loose(s, c, amt=9, r=2):
        """the shape with an uneven edge: how full the squares round about are, pushed and pulled by slow noise"""
        c = set(c); K = s.rnd.random() * 99; import math
        nz = lambda x, y: math.sin(x * .9 + K) * math.cos(y * .7 - K) + .7 * math.sin(x * .37 - y * .53 + 2 * K) + .5 * math.sin(x * 1.7 + y * 1.3 + K)
        full = lambda x, y: sum((min(max(x + i, 0), s.W - 1), min(max(y + j, 0), s.H - 1)) in c for i in range(-r, r + 1) for j in range(-r, r + 1))
        near = {(x + i, y + j) for x, y in c for i in (-1, 0, 1) for j in (-1, 0, 1) if 0 <= x + i < s.W and 0 <= y + j < s.H}
        return {(x, y) for x, y in near if full(x, y) + amt * .5 * nz(x, y) > (2 * r + 1) ** 2 * .45}
    def lake(s, c, wear=.6, deep=True):
        c = {q for q in s.smooth(s.loose(c, 7), 0, 3) if q not in s.stone}
        for q in c: s.put(*q, WATER, 1); s.wet.add(q)
        return c
    # ---- ways ----
    def line(s, *pts):
        """a two-wide way through the points, top left square of each; slants go down one for one along"""
        o = set()
        for (x0, y0), (x1, y1) in zip(pts, pts[1:]):
            dx, dy = x1 - x0, y1 - y0; n = max(abs(dx), abs(dy), 1); d = min(abs(dx), abs(dy)); a = (n - d) // 2; x, y = x0, y0; sx, sy = (dx > 0) - (dx < 0), (dy > 0) - (dy < 0)
            for k in range(n + 1):
                o |= {(x + i, y + j) for i in (0, 1) for j in (0, 1)}
                if k == n: break
                slant = a <= k < a + d
                if abs(dx) >= abs(dy): x += sx; y += sy if slant else 0
                else: y += sy; x += sx if slant else 0
        return {q for q in o if 0 <= q[0] < s.W and 0 <= q[1] < s.H}
    def road(s, *lines, kind='sand', skip=()):
        c = set().union(*(s.line(*l) for l in lines)) - set(skip)
        c = {q for q in c if s.g[q[1]][q[0]] not in WET and q not in s.stone}
        if kind != 'pave': s.patch(c, kind)
        else:
            on = lambda x, y: (x, y) in c or not (0 <= x < s.W and 0 <= y < s.H)
            for x, y in c: s.put(x, y, PAVE[(0 if on(x - 1, y) else -1) or (0 if on(x + 1, y) else 1), (0 if on(x, y - 1) else -1) or (0 if on(x, y + 1) else 1)], 0)
        s.way |= c; return c
    def bridge_ns(s, x, y0, y1, w=2):
        """planks over the water, from the bank row y0 to the bank row y1"""
        for i in range(w):
            for y in range(y0, y1 + 1): s.put(x + i, y, s.p('bridge', 0x325 if y == y0 else 0x32D if y == y1 else 0x3B0), 0); s.wet.discard((x + i, y))
        s.bridge |= {s.p('bridge', k) for k in (0x325, 0x32D, 0x3B0)}
    # ---- growing things ----
    def woods(s, c, stagger=True):
        """whole trees over the shape, on squares of two; the odd one is left out along the edge so no side runs straight"""
        c = {q for q in c if s.g[q[1]][q[0]] == G and q not in s.way}; n = 0
        c |= {(x, y) for x, y in ((q[0], s.H) for q in c if q[1] == s.H - 1)}
        def grow(x, y):
            k = {(x + a, y + b) for a in (0, 1) for b in (0, 1)}
            if not k <= c or not s.can(x, y) or ((x, y - 1) in s.wood) != ((x + 1, y - 1) in s.wood): return 0
            s.tree((x, y)); s.wood.update(k); return 1
        for y in range(s.top0, s.H, 2):
            n += grow(s.W - 2, y); x = 0
            while x < s.W - 1:                                                # a row starts where the shape does, so the rows don't line up
                if grow(x, y): n += 1; x += 2; x += stagger and 3 < x < s.W - 6 and s.rnd.random() < .07
                else: x += 1
        return n
    def can(s, x, y):
        """room for a tree, tip and all"""
        f = lambda a, b: 0 <= a < s.W and 0 <= b < s.H and s.g[b][a] == G
        t = lambda a, b: b < 0 or 0 <= a < s.W and s.g[b][a] in (G, TALL, FLOW) and (a, b) not in s.way
        if any((a, y + 2) in s.T and ((a, y + 1) in s.wood) == ((a + 1, y + 1) in s.wood) for a in (x - 1, x + 1)): return False      # it would cut a tip below in half
        return all(f(a, b) or b == s.H for a in (x, x + 1) for b in (y, y + 1)) and all(t(a, y - 1) for a in (x, x + 1)) and not any((a, b) in s.wood for a in (x, x + 1) for b in (y, y + 1))
    def lone(s, *pts):
        for x, y in pts:
            if s.can(x, y) and ((x, y - 1) in s.wood) == ((x + 1, y - 1) in s.wood): s.tree((x, y)); s.wood |= {(x, y), (x + 1, y), (x, y + 1), (x + 1, y + 1)}
            else: s.err.append(('no room for a tree', x, y, [hex(s.g[b][a]) for a, b in ((x, y - 1), (x, y), (x + 1, y), (x, y + 1)) if isinstance(s.g[b][a], int)]))
    def grass(s, c, wear=.7):
        for q in s.smooth(s.loose(c), 0):
            if s.g[q[1]][q[0]] == G and q not in s.wood and q not in s.way: s.put(*q, TALL, 0)
    def drift(s, c):
        """flowers in loose drifts"""
        for x, y in s.smooth(c, .5):
            if s.g[y][x] == G and (x, y) not in s.wood and (x * 5 + y * 3) % 7: s.put(x, y, FLOW, 0)
    def copse(s, *pts):
        """loose clumps of trees round (x, y), so many squares wide and deep"""
        for x, y, rx, ry in pts: s.woods({(a, b) for b in range(max(0, int(y - ry - 1)), min(s.H, int(y + ry + 2))) for a in range(max(0, int(x - rx - 1)), min(s.W, int(x + rx + 2))) if ((a - x) / rx) ** 2 + ((b - y) / ry) ** 2 < 1 + .35 * s.rnd.random()})
    def shrubs(s, *pts): s.bush(*[q for q in pts if s.g[q[1]][q[0]] == G])
    def boulders(s, *pts):
        for x, y in pts:
            if s.g[y][x] == G: s.put(x, y, 0x0E0, 1)
            elif s.g[y][x] == 0x071: s.put(x, y, 0x0E1, 1)
            else: s.err.append(('boulder on', x, y))
    def items(s, name, pts, solid=1):
        for x, y, v in pts: s.free(x, y); s.put(x, y, s.p(name, v), solid)
    def trunk(s, x, y, n=3, moss=False):
        ids = [0x314, 0x315, 0x316] if moss else [0x310, 0x311, 0x313]; s.items('log', [(x + i, y, v) for i, v in enumerate(ids[:1] + ids[1:2] * (n - 2) + ids[2:])])
    def fence(s, runs, gaps=()):
        """post and rail along lines of points; a gap is a gate"""
        c = {}
        for pts in runs:
            for (x0, y0), (x1, y1) in zip(pts, pts[1:]):
                a, b = sorted((x0, x1)); u, v = sorted((y0, y1))
                for x in range(a, b + 1):
                    for y in range(u, v + 1): c.setdefault((x, y), set()).update(({'L'} if x > a else set()) | ({'R'} if x < b else set()) | ({'U'} if y > u else set()) | ({'D'} if y < v else set()))
        for q in gaps:
            if q in c: c.pop(q)
            x, y = q
            for n, k in (((x - 1, y), 'R'), ((x + 1, y), 'L')):
                if n in c: c[n].discard(k)
        F = lambda v: s.p('fence', v)
        for (x, y), k in c.items():
            if s.g[y][x] != G: s.err.append(('fence on', x, y, s.g[y][x])); continue
            s.put(x, y, F(0x2AB if not k & {'L', 'R'} else 0x2B0 if k >= {'D', 'R'} and 'L' not in k else 0x2B1 if k >= {'D', 'L'} and 'R' not in k else 0x2A9 if k >= {'L', 'R'} else 0x2A8 if 'R' in k else 0x2AA), 1)
        return set(c)
    def field(s, x0, y0, x1, crops):
        """ploughed rows: bare soil you can walk on, a row of crops, bare soil...; the edges are the allotments' own"""
        F = lambda v: s.p('crop', v); mid = (0x207, 0x208, 0x20E, 0x20F); low = (0x23F, 0x240, 0x242, 0x244)
        def q(x, y, v, k): s.free(x, y); s.put(x, y, F(v), k); s.stone.add((x, y))
        for x in range(x0, x1 + 1): q(x, y0, 0x206 if x == x0 else 0x210 if x == x1 else mid[(x - x0 - 1) % 4], 0)
        y = y0 + 1
        for k, c in enumerate(crops):
            for soil in (1, 0):
                for x in range(x0, x1 + 1): q(x, y, 0x238 if soil else c + (x - x0) % 2, 0 if soil else 1)
                last = k == len(crops) - 1 and not soil
                q(x0 - 1, y, 0x216 if soil and not k else 0x21F if soil else 0x23C if last else 0x218, 0); q(x1 + 1, y, 0x217 if soil and not k else 0x23B if soil else 0x23D if last else 0x21E, 0); y += 1
        for x in range(x0, x1 + 1): q(x, y, 0x23E if x == x0 else 0x245 if x == x1 else low[(x - x0 - 1) % 4], 0)
    def bale(s, *pts):
        for x, y in pts: s.items('bale', [(x + i % 2, y + i // 2, v) for i, v in enumerate((0x298, 0x299, 0x2A0, 0x2A1))])
    def tent(s, x, y): s.items('tent', [(x + i % 3, y + i // 3, v) for i, v in enumerate((0x20C, 0x20D, 0x20E, 0x20F, 0x210, 0x211, 0x214, 0x215, 0x216))])
    def seat(s, x, y, solid=1): s.items('bench', [(x, y, 0x300), (x + 1, y, 0x301), (x + 2, y, 0x302)], 0); s.items('bench', [(x, y + 1, 0x308), (x + 1, y + 1, 0x309), (x + 2, y + 1, 0x30A)])
    def plank(s, x0, x1, y):
        """a two-row deck over water, its ends on the banks at x0 and x1"""
        for x in range(x0, x1 + 1):
            e = 0 if x == x0 else 2 if x == x1 else 1
            for j, v in ((0, 0x3D8), (1, 0x3DE)): s.put(x, y + j, s.p('deck', v + e), 0); s.wet.discard((x, y + j)); s.way.add((x, y + j)); s.stone.add((x, y + j))
        s.bridge |= {s.p('deck', v) for v in range(0x3D8, 0x3E1)}
    def finish(s, y0=0, y1=None):
        s.grow(); s.banks(0, y0, s.W - 1, s.H - 1 if y1 is None else y1); return s
    # ---- proofs ----
    def prove(s, start, want=(), stop=()):
        e = s.check(); sx = s.seek(start)
        for n, q in want:
            if tuple(q) not in sx: e.append(('cannot reach', n, q))
        back = trap(s, start)[:4]
        if back: e.append(('no way back from', back))
        ways = [q for q in sx if s.g[q[1]][q[0]] in WET]
        if ways: e.append(('walks on water', ways[:4]))
        buf = (s.W + 15) * (s.H + 14)
        if buf > 10240: e.append(('too big for the map buffer', buf))
        return e
    def seek(s, start): return s.walk(start)[0]
    def odd_rock(s):
        c = Climb.__new__(Climb); c.g, c.W, c.H = s.g, s.W, s.H; return Climb.odd(c)
    def picture(s, people=(), balls=(), ruler=False):
        im = ov.dress(draw(s.g, s.ts), people, balls); return kit.ruler(im, s.W, s.H) if ruler else im


def trap(m, start):
    """squares you can get to but not back from, worked out in one backwards sweep"""
    seen = m.seek(start); rev = {}
    for x, y in seen:
        for d, dx, dy in (('N', 0, -1), ('S', 0, 1), ('W', -1, 0), ('E', 1, 0)):
            a, b = x + dx, y + dy
            if not (0 <= a < m.W and 0 <= b < m.H): continue
            if LEDGES.get(m.g[b][a]) == d: a, b = a + dx, b + dy
            if (a, b) in seen: rev.setdefault((a, b), []).append((x, y))
    ok = {start}; q = [start]
    while q:
        for c in rev.get(q.pop(), []):
            if c not in ok: ok.add(c); q.append(c)
    return sorted(seen - ok)


def context(m, name, n=8, joins=None):
    """the map with the first squares of each neighbour round it, as drawn in the neighbour's own tileset (n = 8 is about what the camera shows)"""
    j = json.load(open(f'{ROOT}/data/maps/{name}/map.json')); im = Image.new('RGBA', ((m.W + 2 * n) * 16, (m.H + 2 * n) * 16), (20, 20, 20, 255)); im.paste(draw(m.g, m.ts), (n * 16, n * 16))
    names = {}
    for d in os.listdir(f'{ROOT}/data/maps'):
        p = f'{ROOT}/data/maps/{d}/map.json'
        if os.path.exists(p): names[json.load(open(p))['id']] = d
    for c in (joins if joins is not None else j['connections'] or []):
        d, l, g, s = load(names[c['map']]); w, h = l['width'], l['height']; o = c['offset']; nb = draw(g, l['secondary_tileset'])
        x, y = {'up': (o, -h), 'down': (o, m.H), 'left': (-w, o), 'right': (m.W, o)}[c['direction']]
        box = {'up': (0, h - n, w, h), 'down': (0, 0, w, n), 'left': (w - n, 0, w, h), 'right': (0, 0, n, h)}[c['direction']]
        im.paste(nb.crop([v * 16 for v in box]), ((x + box[0] + n) * 16, (y + box[1] + n) * 16))
    return im
