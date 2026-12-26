"""Frigo Cave: three rooms of ice before Regice's (phase 8).

Room 1 is sliding ice: once on it you go on until something stops you. Room 2 is two frozen pools of thin ice, which cracks under the first step and breaks under the second. When a pool has cracked all over,
it sets hard and the curtain of icicles beyond it comes down, for good. Room 3 has both: patches of thin ice in the sliding ice, each of which stops a slide once, and has to.
Falling through drops you into the cave below, where there's something to find, and the way up from there comes out at the room's entrance with the ice whole again. So nobody can be trapped on thin ice: the way
back is always to fall. Sliding ice has no such way out, so `Slide` proves that the entrance can be reached again from everywhere in rooms 1 and 3.
Its rules must match src/field_tiksi.c and the game's own sliding.

usage: .venv/bin/python -B dev_scripts/tiksi/frigo.py --search <room> [seconds]
       .venv/bin/python -B dev_scripts/tiksi/frigo.py <folder>      draws the rooms, and both passes of the new pieces
       .venv/bin/python -B dev_scripts/tiksi/frigo.py --check       proves the installed rooms, with everybody in them. Run it after moving anything
       .venv/bin/python -B dev_scripts/tiksi/frigo.py --install     writes the tileset and the maps
"""
import collections, random, sys, time

DIRS = ((0, -1), (0, 1), (-1, 0), (1, 0))


class Slide:
    """floor: ordinary ground. ice: sliding. thin: holds you once. Everything else is rock"""
    def __init__(s, floor, ice, thin=()): s.floor, s.ice, s.thin = set(floor), set(ice), set(thin)

    def move(s, at, d, gone):
        """-> (where you stop, the thin ice that has now cracked, True if you went through)"""
        x, y = at; first = True
        while True:
            p = (x + d[0], y + d[1])
            if p in s.floor: return p, gone, False
            if p in s.thin: return (p, gone, True) if p in gone else (p, gone | {p}, False)
            if p not in s.ice: return (None if first else (x, y)), gone, False
            x, y = p; first = False

    def solve(s, start, goal, hard=False, limit=400000):
        """-> (moves, path, positions, everywhere leads back to `start`). With thin ice, the answer is to crack all of it. hard: it has set, so it's floor"""
        if hard: return Slide(s.floor | s.thin, s.ice).solve(start, goal)
        k = (start, frozenset()); dist, prev, q, win, back, out = {k: 0}, {}, collections.deque([k]), None, collections.defaultdict(list), [k]
        while q:
            k = q.popleft()
            if win is None and (len(k[1]) == len(s.thin) if s.thin else k[0] == goal): win = k
            if s.thin and len(k[1]) == len(s.thin): out.append(k); continue                   # all set hard: `hard` proves the rest
            for d in DIRS:
                p, g, fell = s.move(*[k[0], d, k[1]])
                if p is None: continue
                n = (start, frozenset()) if fell else (p, g)                     # out of the cave below, the ice is whole
                back[n].append(k)
                if n not in dist:
                    dist[n] = dist[k] + 1; prev[n] = (k, d); q.append(n)
                    if n[0] == start: out.append(n)
                    if len(dist) > limit: return None
        if win is None: return None
        safe = set(out)
        while out:
            for k in back[out.pop()]:
                if k not in safe: safe.add(k); out.append(k)
        a, k = [], win
        while k in prev: k, d = prev[k]; a.append('UDLR'[DIRS.index(d)])
        return dist[win], ''.join(a[::-1]), len(dist), len(safe) == len(dist)


def walks(cells, a, b, most=50):
    """how many ways there are to cross a pool from a to b treading on every square once, up to `most`, and the first"""
    cells = set(cells); n = len(cells); found = []
    near = {c: [(c[0] + i, c[1] + j) for i, j in DIRS if (c[0] + i, c[1] + j) in cells] for c in cells}
    def go(c, seen, path):
        if len(found) >= most: return
        if len(seen) == n:
            if c == b: found.append(tuple(path))
            return
        if c == b: return
        left = cells - seen; q, r = [next(iter(left))], set()                                  # what is left must hang together
        while q:
            p = q.pop()
            if p in r: continue
            r.add(p); q += [t for t in near[p] if t in left]
        if len(r) < len(left): return
        for t in near[c]:
            if t in left: go(t, seen | {t}, path + [t])
    go(a, {a}, [a]); return len(found), found[0] if found else None


# ---- looking for rooms --------------------------------------------------------------------------------------------------------------------------
def pool(w, h, rocks, R):
    """a pool with a way on at the bottom and off at the top"""
    cells = [(x, y) for y in range(h) for x in range(w)]; out = set(R.sample(cells, rocks)); c = set(cells) - out
    lo, hi = [p for p in c if p[1] == h - 1 and 0 < p[0] < w - 1], [p for p in c if p[1] == 0 and 0 < p[0] < w - 1]
    if not lo or not hi: return None
    return c, R.choice(lo), R.choice(hi)


POOLS = {0: (5, 4, 3, 1, 4), 1: (7, 5, 5, 1, 6)}                                               # width, height, rocks, fewest and most answers
FIELD = {1: (13, 11), 3: (13, 12)}


def field(n, seed):
    """a sheet of ice with rocks and (room 1) an islet of firm ground or (room 3) patches of thin ice. Ledges of floor above and below"""
    R = random.Random(seed); w, h = FIELD[n]; ice = {(x, y) for x in range(w) for y in range(h)}
    for cx, cy in ((0, 0), (w - 1, 0), (0, h - 1), (w - 1, h - 1)):                           # uneven corners
        k = R.choice((1, 2, 2, 3)); ice -= {(x, y) for x, y in ice if abs(x - cx) + abs(y - cy) < k}
    sx, gx = R.randint(3, w - 4), R.randint(3, w - 4); rocks = set(R.sample(sorted(p for p in ice if p not in ((sx, h - 1), (gx, 0))), R.randint(9, 15) if n == 1 else R.randint(7, 12))); ice -= rocks
    floor = {(sx + i, h + j) for i in (-1, 0, 1) for j in (0, 1)} | {(gx + i, -1 - j) for i in (-1, 0, 1) for j in (0, 1)}; thin = set(); isle = set()
    if n == 1:
        x, y = R.randint(2, w - 5), R.randint(3, h - 5); isle = {(x + i, y + j) for i in (0, 1, 2) for j in (0, 1)}
        if isle & rocks: return None
        ice -= isle; floor |= isle
    else: thin = set(R.sample(sorted(ice), R.randint(5, 8))); ice -= thin
    for i in (-1, 0, 1):                                                                    # only one square of each ledge touches the ice, so nobody walks round
        if i: ice.discard((sx + i, h - 1)), ice.discard((gx + i, 0)), thin.discard((sx + i, h - 1)), thin.discard((gx + i, 0))
    return Slide(floor, ice, thin), (sx, h + 1), (gx, -2), isle


def search(n, secs):
    t = time.time(); best = []; seed = 0
    while time.time() - t < secs:
        seed += 1
        if n == 2:
            for k, (w, h, r, lo, hi) in POOLS.items():
                p = pool(w, h, r, random.Random(seed * 10 + k))
                if not p: continue
                c, _ = walks(*p, most=hi + 1)
                if lo <= c <= hi: best.append((k, -c, seed))
            continue
        z = field(n, seed)
        if not z: continue
        m, a, b, isle = z
        if n == 3:
            easy, back = m.solve(a, b, hard=True), m.solve(b, a, hard=True)
            if not easy or not back: continue
        s = m.solve(a, b, limit=60000 if n == 1 else 15000)
        if not s or not s[3]: continue
        if n == 1:
            i = m.solve(a, min(isle))
            if not i: continue
            best.append((s[0], len(set(s[1])), i[0], s[2], seed))
        else:
            if not all(m.solve(p, q, hard=True) for p in m.thin for q in (a, b)): continue
            best.append((s[0], len(m.thin), s[2], seed))
        best.sort(reverse=True); best = best[:12]
    if n == 2: best.sort(key=lambda b: (b[0], -b[1])); best = [b for b in best if b[0] == 0][:8] + [b for b in best if b[0] == 1][:8]
    print(n, 'tried', seed, best)


# ---- the pieces ---------------------------------------------------------------------------------------------------------------------------------
PICK = {1: 112368, 2: (42, 854), 3: 205080}                                                   # seeds of the rooms in use
PAL = 11; DEEP, DARK = 8, 15                                                                  # gTileset_Cave's ice: 1 white to 7 blue. Two darker blues are added: deep water, and the dark of a hole
LAKES, GLIDE = 3, 0x38D                                                                       # room 2's two pools, and room 3


def pane(kind, second=True):
    """a square of thin ice, 16 x 16: the darker it is, the less there is between you and the water. `thin`, `cracked`, `hole` and `firm` (set hard)"""
    o = [[0] * 16 for _ in range(16)]
    if not second:                                                                            # Sootopolis Gym's, in the cave's colours
        from tk import tsio
        t = tsio.Tileset('secondary/sootopolis_gym'); m = {'thin': 0x20D, 'cracked': 0x20E, 'hole': 0x20E, 'firm': 0x20F}[kind]; pal = tsio.load_pal(__import__('tk').ROOT + '/data/tilesets/secondary/sootopolis_gym/palettes/06.pal')
        for i, e in enumerate(t.metatiles[m - 512][:4]):
            for y in range(8):
                for x in range(8):
                    c = pal[t.tiles[(e & 1023) - 512][7 - y if e & 2048 else y][7 - x if e & 1024 else x]]; v = sum(c) / 3; o[(i >> 1) * 8 + y][(i & 1) * 8 + x] = DARK if kind == 'hole' and v > 150 else 1 if v > 235 else 2 if v > 215 else 3 if v > 195 else 4 if v > 170 else 5
        return o
    if kind == 'firm':
        for y in range(16):
            for x in range(16): k = (x + y) % 16; o[y][x] = 1 if k in (3, 4) and 2 < x < 13 else 2 if k in (2, 5, 9) or y == 0 else 3
        for x, y in ((4, 10), (5, 9), (6, 9), (7, 8), (8, 8), (9, 7), (10, 7), (10, 11), (9, 10), (8, 9), (11, 12)): o[y][x] = 1      # the cracks, healed
        return o
    for y in range(16):
        for x in range(16):
            k = (x + y) % 16; o[y][x] = 4 if k in (3, 4) and 2 < x + 1 < 13 else 5 if k in (5, 9) and 1 < x < 14 else 6
            if y == 0 or x == 0: o[y][x] = 3                                                    # the near and far edges of each pane, so the squares can be counted
            elif y == 15 or x == 15: o[y][x] = 7
    if kind == 'thin': return o
    web = [(7, 8), (6, 7), (5, 6), (4, 6), (3, 5), (2, 4), (8, 7), (9, 6), (9, 5), (10, 4), (11, 3), (12, 2), (8, 9), (9, 10), (10, 10), (11, 11), (12, 12), (13, 13), (6, 9), (5, 10), (5, 11), (4, 12), (3, 13), (9, 8), (10, 8), (11, 7), (12, 7), (13, 8), (14, 8), (6, 8), (5, 8), (4, 9), (3, 9), (2, 9), (7, 9), (7, 10), (7, 11), (8, 12), (8, 13), (8, 14), (7, 7), (7, 6), (6, 5), (6, 4), (7, 3), (7, 2)]
    if kind == 'cracked':
        for x, y in web:
            if y < 15 and o[y + 1][x] != 1: o[y + 1][x] = DEEP
        for x, y in web: o[y][x] = 1
        return o
    rim = (4, 3, 3, 2, 3, 4, 3, 2, 2, 3, 4, 3, 2, 3, 3, 4)
    for y in range(16):
        for x in range(16):
            n, u, w, e = y - rim[x], 15 - y - rim[(x * 3) % 16], x - rim[(y + 5) % 16], 15 - x - rim[(y * 5 + 2) % 16]; m = min(n, u, w, e)
            if m < 0: o[y][x] = 2 if m < -1 else 1
            elif n in (0, 1) and m >= 0: o[y][x] = 4 if n == 0 else 6                            # the broken edge of the far side
            else: o[y][x] = DARK if m > 1 or n > 3 else DEEP
    return o


def curtain(second=True):
    """icicles down to the floor, 16 x 32. Second pass: each one round, lit from the left, thick at the top, a few not quite reaching"""
    o = [[0] * 16 for _ in range(32)]; spikes = ((0, 4, 30), (3, 3, 24), (5, 5, 31), (9, 3, 22), (11, 5, 30))
    for x0, w, n in spikes:
        for y in range(2, n):
            k = max(1, round(w * (1 - (y / n) ** 3 * .8))) if second else w; a = x0 + (w - k) // 2
            for i in range(k):
                if a + i < 16: o[y][a + i] = (1 if i == 0 else 7 if i == k - 1 and k > 2 else 3 if i < k / 2 else 5) if second else 2
        if second and n > 28:
            for i in range(-1, w + 1):                                                          # where it has run on to the floor
                if 0 <= x0 + i < 16: o[30][x0 + i] = 2; o[31][x0 + i] = 5 if 0 <= i < w else 0
    for x in range(16): o[0][x] = o[1][x] = 3 if second and x % 5 else 5
    if second:
        for x in range(16):
            if x % 5 == 0: o[2][x] = 5
    return o


def shards(second=True):
    o = [[0] * 16 for _ in range(16)]
    for x, y, n in ((2, 4, 4), (9, 3, 3), (6, 8, 5), (12, 10, 3), (3, 12, 3)):
        for i in range(n):
            if x + i < 16 and y - i // 2 >= 0: o[y - i // 2][x + i] = 1
            if second and x + i < 16: o[y - i // 2 + 1][x + i] = 3 if i < n - 1 else 6
    return o


def tiles(second=True):
    from cavern import Derived, SKIN, MB; SKIN['ice']['door'] = None
    d = Derived({PAL: {DEEP: (24, 72, 152), DARK: (16, 32, 80)}}, quiet=True); floor = d.flat(SKIN['ice']['floor'], PAL); on = lambda top: [[t or f for t, f in zip(a, b)] for a, b in zip(top, floor)]
    for k in range(LAKES): d.add(f'thin {k}', None, pane('thin', second), PAL, MB['MB_THIN_ICE'])
    d.add('cracked', None, pane('cracked', second), PAL, MB['MB_CRACKED_ICE']); d.add('hole', None, pane('hole', second), PAL); d.add('firm', None, pane('firm', second), PAL)
    c = curtain(second)
    for k in range(LAKES): d.add(f'curtain top {k}', None, on(c[:16]), PAL); d.add(f'curtain foot {k}', None, on(c[16:]), PAL)
    d.add('shards', None, on(shards(second)), PAL)
    for i, m in enumerate((0x20B, 0x20C, 0x20D)):                                               # a hole in the rock, as in the cave's other colours
        d.metas.append(tuple(e & 0xfff | PAL << 12 if e else 0 for e in d.metas[m - 512])); d.at.append(0x60 if i == 1 else 0); d.names[f'door {i}'] = 511 + len(d.metas)
    slope = [[0] * 16 for _ in range(16)]                                                     # packed ice worn into a slope, up to where Regice stands. It was a flight of steps
    for y in range(16):
        for x in range(16):
            e = min(x + (1 if y % 7 < 3 else 0), 15 - x + (1 if y % 5 < 2 else 0)); w = (x * 2 + y * 3 + (x * y) % 3) % 11
            slope[y][x] = (7 if e < 1 else 6 if e < 2 else 5 if e < 3 else 2 if w < 1 and y > 2 else 3 if w < 4 else 4) if second else (6 if e < 2 else 4)
    d.add('slope', None, slope, PAL)
    SKIN['ice']['door'] = tuple(d.names[f'door {i}'] for i in range(3)); SKIN['ice']['mat'] = (SKIN['ice']['floor'],) * 3
    return d


# ---- the rooms ----------------------------------------------------------------------------------------------------------------------------------
class Cave:
    """squares by kind, in the map's own numbers"""
    def __init__(s, w, h): s.w, s.h = w, h; s.floor, s.ice, s.thin, s.rocks, s.rough, s.gates = set(), set(), {}, set(), set(), {}

    def room(s, seed):
        from cavern import Room, SKIN
        g = [['#'] * s.w for _ in range(s.h)]
        for x, y in s.floor | s.ice | set(s.thin) | s.rocks: g[y][x] = '.'
        for x, y in s.rough: g[y][x] = ','
        r = Room('\n'.join(map(''.join, g)), SKIN['ice'], seed); R = random.Random(seed); N = s.names
        for p in s.ice: r.put(*p, GLIDE)
        for p, k in s.thin.items(): r.put(*p, N[f'thin {k}'])
        for p in s.rocks: r.put(*p, R.choice(r.k['rock']), True)
        for (x, y), k in s.gates.items(): r.put(x, y, N[f'curtain foot {k}'], True); r.put(x, y - 1, N[f'curtain top {k}'], True)
        if s.door: r.door(*s.door)
        if s.mat: r.mat(*s.mat)
        return r


def ledge(c, x0, x1, y0, y1, R, keep=()):
    """a floor of its own, with uneven corners"""
    f = {(x, y) for x in range(x0, x1 + 1) for y in range(y0, y1 + 1)}
    for cx, cy in ((x0, y0), (x1, y0), (x0, y1), (x1, y1)):
        k = R.choice((0, 1, 1, 2)); f -= {(x, y) for x, y in f if abs(x - cx) + abs(y - cy) < k and (x, y) not in keep}
    c.floor |= f


def sheet_room(n, names):
    """rooms 1 and 3"""
    m, a, b, isle = field(n, PICK[n]); fw, fh = FIELD[n]; R = random.Random(PICK[n]); ox, oy = 4, 9 if n == 3 else 7; c = Cave(fw + 8, fh + oy + 7); c.names = names; mv = lambda p: (p[0] + ox, p[1] + oy)
    c.ice = set(map(mv, m.ice)); c.thin = {mv(p): 2 for p in m.thin}; sx, sy = mv(a); gx, gy = mv(b)
    inside = {mv((x, y)) for x in range(fw) for y in range(fh)}; c.floor = set(map(mv, isle)) | {(sx, oy + fh), (gx, oy - 1)}
    c.rocks = {p for p in inside - c.ice - set(c.thin) - c.floor if 0 < p[0] - ox < fw - 1 and p[1] - oy > 1}                        # by the edge it is the wall itself
    c.mat = (sx, oy + fh + 3); ledge(c, max(3, sx - 5), min(c.w - 4, sx + 5), oy + fh + 1, oy + fh + 3, R, {(sx + i, c.mat[1]) for i in (-1, 0, 1)})
    top = oy - 2 if n == 1 else oy - 4
    if n == 3: c.floor |= {(gx, oy - 2), (gx, oy - 3)}; c.gates = {(gx, oy - 2): 2}
    ledge(c, max(3, gx - 4), min(c.w - 4, gx + 4), top - 2, top, R, {(gx + i, top - 2) for i in (-1, 0, 1)}); c.door = (gx, top - 3); c.isle = set(map(mv, isle)); c.start, c.goal = c.mat, (gx, top - 2); return c


def pools_room(names):
    """room 2: from the bottom, a ledge, a pool, icicles, a ledge, a wider pool, icicles, a ledge"""
    R = random.Random(7); c = Cave(17, 30); c.names = names; c.door = None; y = 5
    def lay(k, y0):
        w, h, r, *_ = POOLS[k]; cells, lo, hi = pool(w, h, r, random.Random(PICK[2][k] * 10 + k)); x0 = (c.w - w) // 2; mv = lambda p: (p[0] + x0, p[1] + y0)
        c.thin.update({mv(p): k for p in cells}); c.rocks |= {mv((x, y)) for x in range(w) for y in range(h)} - set(map(mv, cells))
        g, e = mv(hi), mv(lo); c.floor |= {(g[0], g[1] - 1), (g[0], g[1] - 2), (e[0], e[1] + 1)}; c.gates[g[0], g[1] - 1] = k; return g[0], e[0]
    gx, ex = lay(1, 8); ledge(c, gx - 3, gx + 3, 3, 5, R, {(gx + i, 3) for i in (-1, 0, 1)}); c.door = (gx, 2); c.goal = (gx, 3)
    hx, fx = lay(0, 20); ledge(c, 3, 13, 14, 17, R, {(ex, 14), (hx, 17)})
    ledge(c, fx - 4, fx + 4, 25, 26, R, {(fx + i, 26) for i in (-1, 0, 1)}); c.mat = c.start = (fx, 26); return c


def below(n, names):
    """under room 2 or 3: ground wherever somebody can come down, and a way up at the back"""
    top = build(n, names); R = random.Random(40 + n); c = Cave(top.w, top.h); c.names = names; f = set()
    for x, y in top.thin: f |= {(x + i, y + j) for i in (-1, 0, 1) for j in (-1, 0, 1, 2)}
    xs, ys = [x for x, _ in f], [y for _, y in f]; mx = (min(xs) + max(xs)) // 2
    f |= {(x, y) for x in (mx - 1, mx, mx + 1) for y in range(min(ys), max(ys) + 1)}
    if n == 3: f |= {(x, y) for x in range(min(xs) + 2, max(xs) - 1) for y in range(min(ys) + 2, max(ys) - 1)}
    f = {p for p in f if 2 < p[0] < c.w - 3 and 4 < p[1] < c.h - 3}
    while True:                                                                                 # no rock too thin to draw, and no nicks
        add = {(x, y) for x in range(3, c.w - 3) for y in range(5, c.h - 3) if (x, y) not in f and ((x - 1, y) in f and (x + 1, y) in f or (x, y - 1) in f and ((x, y + 1) in f or (x, y + 2) in f))}
        if not add: break
        f |= add
    t = min(y for x, y in f if abs(x - mx) < 2); f |= {(mx + i, t) for i in (-1, 0, 1)} | {(mx + i, t + 1) for i in (-1, 0, 1)}; c.floor = f; c.door, c.mat = (mx, t - 1), None; c.goal = (mx, t)
    free = sorted(p for p in f if p not in top.thin and abs(p[0] - mx) > 1 and all((p[0] + i, p[1] + j) in f for i in (-1, 0, 1) for j in (-1, 0, 1)))
    for p in R.sample(free, len(free)):
        if len(c.rocks) < 7 and not any(abs(p[0] - a) < 3 and abs(p[1] - b) < 3 for a, b in c.rocks): c.rocks.add(p)
    c.floor -= c.rocks; c.rough = {p for p in c.floor if R.random() < 0} | {p for p in c.floor if any((p[0] - a) ** 2 + (p[1] - b) ** 2 < 5 for a, b in R.sample(sorted(top.thin), 4))}; return c


def build(n, names): return pools_room(names) if n == 2 else sheet_room(n, names)


def rough(c, seed):
    """where wild Pokemon are: corners of the ledges, never by the way in or out"""
    R = random.Random(seed); calm = {p for p in c.floor if any(abs(p[0] - a) + abs(p[1] - b) < 3 for a, b in (c.start, c.goal))}; spots = R.sample(sorted(c.floor - calm), min(3, len(c.floor - calm)))
    c.rough = {p for p in c.floor - calm if any((p[0] - a) ** 2 + (p[1] - b) ** 2 < 4 for a, b in spots)} - getattr(c, 'isle', set())


def everything():
    d = tiles(); o = {}
    for n in (1, 2, 3): c = build(n, d.names); rough(c, n); o[f'FrigoCave_Room{n}'] = c
    for n in (2, 3): o[f'FrigoCave_Below{n}'] = below(n, d.names)
    return d, o


def sheet(folder):
    from cavern import picture
    from PIL import Image
    d, o = everything(); v = d.view()
    for k, c in o.items(): ids, col = c.room(5).cells(); picture(v, ids, [('brendan/walking', *(c.start if hasattr(c, 'start') else c.goal), 1)]).save(f'{folder}/{k}.png'); print(k, c.w, c.h, 'door', c.door, 'mat', c.mat, 'gates', c.gates)
    print(len(d.tiles), 'tiles', len(d.metas), 'metatiles', {k: hex(x) for k, x in d.names.items()})
    im = Image.new('RGB', (7 * 16 * 2 + 16, 48), (24, 26, 34))
    for j, second in enumerate((False, True)):
        d = tiles(second); w = d.view()
        for i, m in enumerate(('thin 0', 'cracked', 'hole', 'firm', 'shards', 'door 1')): im.paste(w.img(d.names[m]).convert('RGB'), (j * 120 + i * 16, 0))
        im.paste(w.img(d.names['curtain top 0']).convert('RGB'), (j * 120 + 96, 0)); im.paste(w.img(d.names['curtain foot 0']).convert('RGB'), (j * 120 + 96, 16))
    im.resize((im.width * 5, im.height * 5), 0).save(f'{folder}/frigo_pieces.png')


# who and what stands where. A Trainer who walks up to you stays on their ledge, so only a ball on the ice could matter
PEOPLE = {'FrigoCave_Room1': ((8, 19), (8, 4)), 'FrigoCave_Room2': ((4, 15),), 'FrigoCave_Room3': ((8, 23),)}
BALLS = {'FrigoCave_Room1': ((12, 11),), 'FrigoCave_Room2': ((12, 16),), 'FrigoCave_Room3': (), 'FrigoCave_Below2': ((11, 23),), 'FrigoCave_Below3': ((7, 12),)}


def prove(name, floor, ice, thin, still, balls, start, goal, gates):
    """thin: {square: pool}. gates: {square: pool}, floor once that pool has set"""
    floor, ice = set(floor), set(ice); said = []
    for here in (set(still), set(still) | set(balls)):
        assert here <= floor, (name, 'not standing on firm ground', here - floor)
        f, at, g = floor - here, start, dict(gates)
        for k in sorted(set(thin.values())):              # one pool after another
            pool_ = {p for p, q in thin.items() if q == k}; other = {p for p, q in thin.items() if q < k}; z = Slide(f | other | {p for p, q in g.items() if q < k}, ice, pool_)
            s = z.solve(at, goal); assert s and s[3], (name, k, 'cannot be solved, or somebody could be trapped', s and s[:3]); said.append((s[0], s[2]))
        z = Slide(f | set(thin) | set(g), ice); s, b = z.solve(start, goal), z.solve(goal, start); assert s and b and s[3], (name, 'no way through, or back'); said.append((s[0], b[0]))
        for p in here: assert any(z.solve(start, (p[0] + i, p[1] + j)) for i, j in DIRS if (p[0] + i, p[1] + j) in z.floor), (name, 'out of reach', p)
    return said


def install():
    from cavern import write_map, SKIN, REPLACE
    from tk import layout
    d, o = everything(); d.save('frigo_cave'); border = [SKIN['ice']['floor'] | 1 << 10] * 4
    for k, c in o.items():
        if c.thin or c.ice: print(k, prove(k, c.floor, c.ice, c.thin, PEOPLE.get(k, ()), BALLS[k], c.start, c.goal, {q: g for (x, y), g in c.gates.items() for q in ((x, y), (x, y - 1))}))
        else: assert set(BALLS[k]) <= c.floor, (k, 'ball in the rock')
        ids, col = c.room(5).cells(); write_map(k, ids, col, border)
    l, v = layout('FrigoCave'); w = l['width']; g = [[c & 1023 for c in v[y * w:y * w + w]] for y in range(l['height'])]; col = [[(c >> 10 & 3, c >> 12) for c in v[y * w:y * w + w]] for y in range(l['height'])]      # Regice's own: the ladder and the steps go
    for x, y in ((6, 10), (7, 10), (8, 10), (6, 11), (7, 11), (8, 11), (7, 12)): g[y][x] = SKIN['ice']['rough'] if y < 12 else 0x386; col[y][x] = (0, 3)
    for x in (6, 7, 8): g[13][x] = SKIN['ice']['floor']
    for y in range(l['height']):
        for x in range(w):
            if g[y][x] == 0x363: g[y][x] = d.names['slope']
    REPLACE.add('FrigoCave'); write_map('FrigoCave', g, col)


def installed_room(n, N=None):
    """room n as installed, with everybody in it: -> (floor, ice, thin {square: pool}, people, item balls, way in, square below the far door,
    gates {square: pool}), as prove() takes them"""
    import json
    from tk import ROOT, layout
    N = N or tiles().installed('frigo_cave'); T0 = N['thin 0']
    name = f'FrigoCave_Room{n}'; l, v = layout(name); w = l['width']; m = json.load(open(f'{ROOT}/data/maps/{name}/map.json')); at = {(i % w, i // w): c for i, c in enumerate(v)}
    walk = {p for p, c in at.items() if not c >> 10 & 3 and c >> 12 == 3}; ice = {p for p in walk if at[p] & 1023 == GLIDE}; thin = {p: (at[p] & 1023) - T0 for p in walk if T0 <= at[p] & 1023 < T0 + LAKES}
    gates = {p: ((c & 1023) - N['curtain top 0']) // 2 for p, c in at.items() if N['curtain top 0'] <= c & 1023 < N['curtain top 0'] + 2 * LAKES}
    balls = {(o['x'], o['y']) for o in m['object_events'] if o['graphics_id'].endswith('ITEM_BALL')}; still = {(o['x'], o['y']) for o in m['object_events']} - balls
    a, b = [(e['x'], e['y']) for e in m['warp_events']][:2]
    return walk - ice - set(thin), ice, thin, still, balls, a, (b[0], b[1] + 1), gates


def check():
    """reads the installed maps, with everybody in them, and proves them"""
    import json
    from tk import ROOT, layout
    N = tiles().installed('frigo_cave')
    for n in (1, 2, 3):
        name = f'FrigoCave_Room{n}'; l, v = layout(name); w = l['width']
        floor, ice, thin, still, balls, a, goal, gates = installed_room(n, N); print(name, prove(name, floor, ice, thin, still, balls, a, goal, gates))
        if thin:                                                                             # under every square that can break there must be somewhere to land, and a way up from it
            k, u = layout(f'FrigoCave_Below{n}'); assert (k['width'], k['height']) == (w, l['height']); f = {(i % w, i // w) for i, c in enumerate(u) if not c >> 10 & 3}
            e = json.load(open(f'{ROOT}/data/maps/FrigoCave_Below{n}/map.json')); f -= {(o['x'], o['y']) for o in e['object_events']}; up = e['warp_events'][0]; assert set(thin) <= f, (n, 'no floor under', set(thin) - f)
            assert up['dest_map'].endswith(f'ROOM{n}') and up['dest_warp_id'] == '0'; r = Slide(f | {(up['x'], up['y'])}, ()).solve((up['x'], up['y']), min(thin)); assert r and r[3]
            assert all(Slide(f | {(up['x'], up['y'])}, ()).solve(p, (up['x'], up['y'])) for p in thin), (n, 'no way up')
    print('OK')


if __name__ == '__main__':
    if '--search' in sys.argv: i = sys.argv.index('--search'); search(int(sys.argv[i + 1]), int(sys.argv[i + 2]) if len(sys.argv) > i + 2 else 60)
    elif '--install' in sys.argv: install()
    elif '--check' in sys.argv: check()
    else: sheet(sys.argv[1])
