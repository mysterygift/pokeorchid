"""Sea routes for the Tosa installer: the Sevii sea kit (dev_scripts/sevii_sea_routes/land.py) with this folder's Land interface,
the owner's own rocks kept where they put them, rock you can climb on to and the beach pieces (gTileset_SeviiSea). Read only."""
import collections, functools, importlib.util, json, os, struct, sys
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.abspath(os.path.join(HERE, '..', '..'))
_s = importlib.util.spec_from_file_location('sea_land', os.path.join(ROOT, 'dev_scripts', 'sevii_sea_routes', 'land.py')); K = importlib.util.module_from_spec(_s); _s.loader.exec_module(K)
K.DECOR |= {0x00E, 0x016, 0x0F8, 0x0FC, 0x0FD, 0x12E}                                       # small trees: never a shore's edge
for p in ('kantu_haru', 'tosa_routes'): sys.path.insert(0, os.path.join(ROOT, 'dev_scripts', p))
from wild import draw, kit, ov  # noqa: E402
from sea_words import WORDS     # noqa: E402  (each square's collision and height on the Sevii sea routes)
oval, rect, poly, ring, edge, opened, G, TALL, WATER, SAND = K.oval, K.rect, K.poly, K.ring, K.edge, K.opened, K.GRASS, K.TALL, K.WATER, K.SAND
OWN = {0x150, 0x151, 0x158, 0x159, 0x175, 0x176, 0x17D, 0x17E}
# nw n ne w c e sw s se, then the inner corners missing se, sw, ne, nw
ROCK_SEA, ROCK_SHALLOW, ROCK = K.CLIFF, K.ROCK_IN_SHALLOW, K.ROCK                                  # the exterior rock every other cliff on Tosa's routes is made of
BOULDER, STAIRS = 0x0E1, (0x0AF, 0x0CF)
STAMP = {'palm': ((0x210, 0x211), (0x212, 0x213)), 'blue': ((0x200, 0x201), (0x202, 0x203), (0x204, 0x205)), 'red': ((0x235, 0x236), (0x208, 0x209), (0x20A, 0x20B)),
         'green': ((0x225, 0x226), (0x227, 0x228), (0x229, 0x22A)), 'rocks': ((0x22F, 0x230, 0x231), (0x232, 0x233, 0x234)), 'round': ((0x214,), (0x215,), (0x216,))}
FOOT = {'palm': 1, 'blue': 1, 'red': 1, 'green': 1, 'rocks': 2, 'round': 1}                       # rows at the bottom that stop you


class Sea(K.Route):
    sea = True
    def __init__(s, w, h, ts, keep=None):
        super().__init__(w, h); s.W, s.H, s.ts = w, h, ts; s.raw = {}; s.z = {}; s.err = []; s.rocks = []; s.stairs = []; s.put_ = {}; s.kept = {}; s.over = set(); s.lone = []
        if keep:
            b = open(os.path.join(HERE, keep), 'rb').read(); v = struct.unpack('<%dH' % (len(b) // 2), b); s.old = [v[i * w:(i + 1) * w] for i in range(h)]
            s.kept = {(x, y): s.old[y][x] for y in range(h) for x in range(w) if s.old[y][x] & 1023 in OWN}
            s.fixed.update({q: v & 1023 for q, v in s.kept.items()})
    def inb(s, q): return 0 <= q[0] < s.W and 0 <= q[1] < s.H
    def drop(s, cells):
        """take away whole rocks standing in the way of new land"""
        for x, y in cells:
            v = s.fixed.get((x, y))
            if v in OWN:
                a, b = x - (v & 1 if v < 0x170 else v in (0x176, 0x17E)), y - (v in (0x158, 0x159, 0x17D, 0x17E))
                for i in (0, 1):
                    for j in (0, 1): s.fixed.pop((a + i, b + j), None)
    def sandbar(s, c): s.drop(ring(ring(c))); super().sandbar(c)
    def shallows(s, c):
        c = s.whole(c); s.drop(c); super().shallows(c)
    def whole(s, c):
        c = opened(set(c))
        for _ in range(4): c |= {(x, y) for x, y in ring(c) if (x - 1, y) in c and (x + 1, y) in c or (x, y - 1) in c and (x, y + 1) in c}
        return c
    def shoal(s, c): s.drop(ring(c)); super().shoal(c)
    def islet(s, c): s.drop(c); super().islet(c)
    def land(s, c): s.drop(ring(c)); super().land(c)
    def beach(s, c, over=False):
        """over: the beach is cut out of grass that is already there"""
        c = s.whole(c); s.drop(ring(c)); super().beach(c); s.over |= c if over else set()
    def same(s, x0, y0, x1, y1):
        """squares kept as the owner drew them (but for the shore pieces lying in the middle of the sand)"""
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1): v = s.old[y][x] & 1023; s.fixed[(x, y)] = SAND if v in (0x11C, 0x13D, 0x13E) else v
    def rock(s, cells, shallow=False, stairs=()):
        c = opened(set(cells)); s.drop(ring(c)); s.rocks.append((c, shallow)); s.stairs += stairs
        if shallow: s.shallows(ring(c))
    def loose(s, *pts):
        for q in pts: s.lone.append(q)
    def stamp(s, name, x, y): s.put_[(x, y)] = name                                                 # its foot's left square
    def finish(s):
        s.L['G'] = {q for q in s.L['G'] - s.over if s.inb(q)}; s.L['S'] = {q for q in s.L['S'] if s.inb(q)}; marks, s.marks = s.marks, []; super().finish(); g = s.g; T = {}
        Gs, Ss = s.L['G'], s.L['S']; wet = lambda q: s.inb(q) and q not in Gs and q not in Ss
        for x, y in Gs:                                                        # grass that only meets sand is a lawn, not a cliff
            if not any(wet((x + i, y + j)) for i in (-1, 0, 1) for j in (-1, 0, 1)): g[y][x] = G
        for x, y in Ss:                                                        # and the sand has its own edge there
            if not any((x + i, y + j) in Gs for i in (-1, 0, 1) for j in (-1, 0, 1)): g[y][x] = SAND
            f = lambda i, j: (x + i, y + j) not in Gs
            if any((x + i, y + j) in Gs and g[y + j][x + i] == G for i, j in ((1, 0), (-1, 0), (0, 1), (0, -1))): g[y][x] = (0x118, 0x120, 0x128)[0 if not f(0, -1) else 2 if not f(0, 1) else 1] + (0 if not f(-1, 0) else 2 if not f(1, 0) else 1)
        s.marks = marks; s.fixed, fx = {}, s.fixed; b, s.borders = s.borders, []; L, s.L = s.L, collections.defaultdict(set); super().finish(); s.L, s.fixed, s.borders = L, fx, b
        for c, sh in s.rocks:
            for x, y in c:
                if 0 <= x < s.W and 0 <= y < s.H: g[y][x] = edge(c, x, y, ROCK_SHALLOW if sh else ROCK_SEA)
        for x, y in s.stairs:                                                   # on the nearest straight piece of face with shallows under it
            c = [(abs(a - x) + abs(b - y), a, b) for b in range(1, s.H - 1) for a in range(s.W - 1) if all(g[b][a + i] == 0x079 and g[b - 1][a + i] == ROCK and g[b + 1][a + i] in K.SHALLOW_IN_SEA for i in (0, 1))]
            if not c or min(c)[0] > 8: s.err.append(('no face for stairs', x, y)); continue
            _, a, b = min(c); g[b][a], g[b][a + 1] = STAIRS
        for x, y in s.lone:
            if g[y][x] != ROCK: s.err.append(('boulder not on the rock', x, y))
            g[y][x] = BOULDER
        for (x, y), n in s.put_.items():
            r = STAMP[n]; base = SAND if n != 'round' else G
            for j, row in enumerate(r):
                for i, v in enumerate(row):
                    b = y - len(r) + 1 + j
                    if g[b][x + i] != base: s.err.append((n, 'not on plain ground', x + i, b, hex(g[b][x + i])))
                    g[b][x + i] = v; T[(x + i, b)] = (v | 1 << 10) if j >= len(r) - FOOT[n] else v | 3 << 12
        tops = set().union(*(c for c, _ in s.rocks), set())
        for y in range(s.H):
            for x in range(s.W):
                v = g[y][x]; k = s.kept.get((x, y))
                s.raw[(x, y)] = k if k is not None and k & 1023 == v else T[(x, y)] if (x, y) in T else v | 3 << 12 if v == ROCK and (x, y) in tops else s.word(v)
        s.solid = [[s.raw[(x, y)] >> 10 & 3 for x in range(s.W)] for y in range(s.H)]; return s
    def word(s, v):
        if v in STAIRS: return v | 3 << 12
        if v == BOULDER or v in ROCK_SEA or v in ROCK_SHALLOW: return v | 1 << 10
        if v not in WORDS: s.err.append(('unknown square', hex(v)))
        return v | WORDS.get(v, 1 << 10)
    # ---- the installer's questions
    def flood(s, start, on=None, block=()):
        """(x, y, surfing): walking needs equal heights, Surf gets you on from the shore and off on to land at height 3"""
        h = lambda q: s.raw[q] >> 12; wet = lambda q: K.surf(s.raw[q] & 1023) and h(q) == 1
        a = (*start, wet(start)); seen = {a}; todo = [a]
        while todo:
            x, y, f = todo.pop()
            for i, j in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                q = (x + i, y + j)
                if q not in s.raw or s.raw[q] >> 10 & 3 or q in block: continue
                n = (*q, wet(q))
                if not f and not n[2] and 0 not in (h(q), h((x, y))) and h(q) != h((x, y)): continue
                if n not in seen: seen.add(n); todo.append(n)
        return seen
    def seek(s, start): return {c[:2] for c in s.flood(start)}
    def prove(s, start, want=(), stop=()):
        got = s.seek(start); e = list(s.err) + [('cannot reach', n, q) for n, q in want if tuple(q) not in got]
        if (s.W + 15) * (s.H + 14) > 10240: e.append('too big for the map buffer')
        land = {q for q in s.raw if not s.raw[q] >> 10 & 3 and s.raw[q] >> 12 != 1} - got; return e + ([('shut off', len(land), sorted(land)[:6])] if land else [])
    def odd_rock(s): return []
    def picture(s, people=(), balls=(), ruler=False):
        im = ov.dress(draw(s.g, s.ts), people, balls); return kit.ruler(im, s.W, s.H) if ruler else im
