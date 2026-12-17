"""Ferrum Shrine: three rooms before Registeel's, where iron boulders have to be slid into the chasms (phase 5).

Push an iron boulder and it slides until rock stops it, a seam of lodestone catches it, or it drops into a chasm and fills that square. `Puzzle` finds rooms whose shortest answer
is long enough, and proves that from every position anybody can reach, the way back out is still open. Leaving a room puts its boulders back.

usage: .venv/bin/python -B dev_scripts/tiksi/ferrum.py --search <room> [seconds]   looks for rooms
       .venv/bin/python -B dev_scripts/tiksi/ferrum.py <folder>                   draws the rooms
"""
import collections, random, sys, time

DIRS = ((0, -1), (0, 1), (-1, 0), (1, 0))


class Puzzle:
    def __init__(s, floor, rocks, seams, chasm, boulders, start, goal, stop=()):
        s.stop = set(stop); s.floor, s.rocks, s.seams, s.chasm, s.boulders, s.start, s.goal = set(floor), set(rocks), set(seams), set(chasm), frozenset(boulders), start, goal

    def region(s, at, b, full):
        seen, q = {at}, [at]
        while q:
            x, y = q.pop()
            for i, j in DIRS:
                p = (x + i, y + j)
                if p in s.floor and p not in seen and p not in s.rocks and p not in b and (p not in s.chasm or p in full): seen.add(p); q.append(p)
        return seen

    def slide(s, p, d, b, full):
        """where a boulder pushed from p ends: ('stop', square), ('drop', square), or None if it can't move"""
        o = p
        while True:
            n = (p[0] + d[0], p[1] + d[1])
            if n not in s.floor or n in s.rocks or n in b or n in s.stop: return ('stop', p) if p != o else None
            p = n
            if p in s.chasm and p not in full: return 'drop', p
            if p in s.seams: return 'stop', p

    def solve(s, limit=20000):
        """-> (pushes, answer, states, ok). ok: the way out can be reached from everywhere"""
        first = (s.boulders, frozenset()); r = s.region(s.start, *first); k = (first, min(r)); dist, prev, q = {k: 0}, {}, collections.deque([(k, r)]); win = None; ok = True
        while q:
            k, r = q.popleft(); (b, full), _ = k
            if s.start not in r: ok = False
            if win is None and s.goal in r: win = k
            for p in b:
                for d in DIRS:
                    if (p[0] - d[0], p[1] - d[1]) not in r: continue
                    e = s.slide(p, d, b, full)
                    if not e: continue
                    nb, nf = b - {p}, full
                    if e[0] == 'drop': nf = full | {e[1]}
                    else: nb = nb | {e[1]}
                    nr = s.region((p[0] - d[0], p[1] - d[1]), nb, nf); nk = ((nb, nf), min(nr))
                    if nk not in dist:
                        dist[nk] = dist[k] + 1; prev[nk] = (k, p, d, e); q.append((nk, nr))
                        if len(dist) > limit: return None
        if win is None: return None
        a, k = [], win
        while k in prev: k, *m = prev[k]; a.append(m)
        return dist[win], a[::-1], len(dist), ok


def blob(R, w, h, x0, y0):
    """an uneven chamber, with no slivers of rock in it"""
    def edge(n, deep):
        o, v = [], R.randint(0, deep)
        while len(o) < n: o += [v] * R.choice((2, 2, 3, 4)); v = max(0, min(deep, v + R.choice((-1, 1))))
        return o[:n]
    t, b, l, r = edge(w, 2), edge(w, 1), edge(h, 2), edge(h, 2)
    f = {(x0 + x, y0 + y) for y in range(h) for x in range(w) if y >= t[x] and h - 1 - y >= b[x] and x >= l[y] and w - 1 - x >= r[y]}
    return smooth(f)


def smooth(f):
    f = set(f)
    while True:
        xs, ys = [x for x, _ in f], [y for _, y in f]
        bad = [(x, y) for y in range(min(ys), max(ys) + 1) for x in range(min(xs), max(xs) + 1) if (x, y) not in f and
               ((x - 1, y) in f and (x + 1, y) in f or (x, y - 1) in f and any((x, y + k) in f for k in (1, 2, 3)))]
        if not bad: return f
        f |= set(bad)


# size of the chamber, rows of the chasms (from its top), boulders, seams, loose rocks, pushes wanted
SPEC = {1: dict(w=15, h=15, chasm=(5,), n=2, seams=2, rocks=8, want=(4, 6)), 2: dict(w=19, h=17, chasm=(5, 6), n=3, seams=3, rocks=12, want=(7, 11)), 3: dict(w=21, h=20, chasm=(5, 11), n=4, seams=4, rocks=16, want=(9, 16))}
ROOMS = {}


def make(n, seed):
    q = SPEC[n]; R = random.Random(seed); w, h = q['w'], q['h']; ox, oy = 5, 5
    f = blob(R, w, h, ox, oy); low = [oy + c for c in q['chasm']]; chasm = {p for p in f if p[1] in low}
    cx = ox + w // 2; gate = {(cx + i, oy + h + j) for i in (-2, -1, 0, 1, 2) for j in range(-3, 1)}; f = smooth(f | gate)
    start = (cx, max(y for x, y in f if x == cx)); top = [p for p in f if p[1] < low[0]]; bx = R.choice([x for x in range(ox + 3, ox + w - 3)]); ty = min([y for x, y in f if x == bx], default=99); goal = (bx, ty)
    if not all((bx + i, ty) in f and (bx + i, ty - 1) not in f for i in (-1, 0, 1)): return None
    near = lambda p: abs(p[0] - start[0]) + abs(p[1] - start[1]) < 4 or abs(p[0] - goal[0]) + abs(p[1] - goal[1]) < 3
    open_ = sorted(p for p in f if p not in chasm and not near(p)); below = [p for p in open_ if p[1] > low[-1] + 1 and p[1] < oy + h - 2]
    if len(below) < 30: return None
    b = R.sample(below, q['n']) if n != 3 else R.sample(below, 3) + R.sample([p for p in open_ if low[0] + 1 < p[1] < low[1] - 1], 1)
    rest = [p for p in open_ if p not in b and p[1] > low[0]]; seams = set(R.sample(rest, q['seams'])); rocks = set(R.sample([p for p in rest if p not in seams], q['rocks']))
    z = Puzzle(f, rocks, seams, chasm, b, start, goal)
    if not {p for p in f if p not in chasm} - rocks - z.boulders <= (lambda s: s)(z.region(start, frozenset(), frozenset(chasm))): return None
    return z


def search(n, secs=60, base=0):
    t = time.time(); seed = base; best = []
    while time.time() - t < secs:
        seed += 1; z = make(n, seed)
        if not z: continue
        a = z.solve(6000)
        if not a or not a[3] or not SPEC[n]['want'][0] <= a[0] <= SPEC[n]['want'][1]: continue
        used = {tuple(m[0]) for m in a[1]}; caught = sum(m[2][0] == 'stop' and m[2][1] in z.seams for m in a[1])
        best.append((caught >= 2, a[0], caught, a[2], seed)); best.sort(reverse=True)
    print(n, 'tried', seed - base, 'found', len(best), best[:6]); return best


# ---- drawing --------------------------------------------------------------------------------------------------------------------------------------
PICK = {1: (1, 105), 2: (2, 100229), 3: (2, 42)}                                             # (spec, seed) of the rooms in use
PAL, BOULDER = 12, 11                                                                        # 11 is the ice, which these rooms never show
JAG = (0, 1, 1, 2, 1, 1, 0, 0, 1, 2, 2, 1, 1, 0, 1, 1)


def tiles():
    """gTileset_FerrumShrine: gTileset_Cave's dark rock, with chasms, seams of lodestone and wedged boulders"""
    from cavern import Derived, SKIN, snap, holds
    d = Derived(quiet=True); K = SKIN['dark']; floor = d.flat(K['floor'], 10)
    for i in range(1, 8): d.pals[PAL][i] = d.pals[10][i]
    for i, c in {8: (16, 12, 24), 9: (216, 232, 248), 10: (144, 176, 216), 11: (88, 120, 176), 12: (56, 72, 120), 13: (32, 40, 80)}.items(): d.pals[PAL][i] = snap(c)
    def chasm(top, bottom):
        o = [[8] * 16 for _ in range(16)]
        for x in range(16):
            if top:
                e = 1 + JAG[x]
                for y in range(16):
                    o[y][x] = floor[y][x] if y < e else 2 if y == e else 5 if y <= e + 2 else 6 if y <= e + 4 and (x * 5 + y) % 4 or y == e + 3 else 7 if y <= e + 7 else 8
            if bottom:
                e = 15 - JAG[(x + 5) % 16] // 2
                for y in range(16):
                    if y > e: o[y][x] = floor[y][x]
                    elif y == e: o[y][x] = 3
                    elif y == e - 1: o[y][x] = 6
        return o
    for n, t, b in (('chasm', 1, 1), ('chasm top', 1, 0), ('chasm foot', 0, 1)): d.add(n, None, chasm(t, b), PAL)
    # a wedged boulder is the boulder's own sprite, three rows down in the chasm and in shadow at its foot
    from cavern import ROOT, Image, os
    im = Image.open(os.path.join(ROOT, 'graphics', 'object_events', 'pics', 'misc', 'pushable_boulder.png')); pl = im.getpalette(); px = im.load(); used = sorted({px[x, y] for x in range(16) for y in range(16)} - {0})
    for i in range(1, 9): d.pals[BOULDER][i] = d.pals[PAL][i]
    lum = lambda i: sum(pl[i * 3:i * 3 + 3]); slot = {}
    for k, i in enumerate(sorted(used, key=lum)[-7:] if len(used) > 7 else used): slot[i] = 9 + k; d.pals[BOULDER][9 + k] = snap(tuple(pl[i * 3:i * 3 + 3]))
    order = sorted(slot, key=lum); dark = {slot[i]: slot[order[max(0, k - 2)]] for k, i in enumerate(order)}
    for n, t, b in (('filled', 1, 1), ('filled top', 1, 0), ('filled foot', 0, 1)):
        o = chasm(t, b)
        for y in range(16):
            for x in range(16):
                v = px[x, y]
                if v and y + 2 < 16: c = slot.get(v, 8); o[y + 2][x] = dark.get(c, c) if y > 9 else c
        d.add(n, None, o, BOULDER)
    # a band of ore right across the square: facets on a slant, dark edges, and only a few bright points. The first pass was pale and curly, and read as spilt water
    o = [r[:] for r in floor]; up_ = (4, 3, 3, 4, 5, 4, 3, 2, 3, 4, 4, 3, 2, 3, 4, 4); dn = (11, 12, 12, 11, 11, 12, 13, 13, 12, 11, 12, 13, 13, 12, 11, 11)
    for x in range(16):
        for y in range(up_[x], dn[x] + 1):
            f = (x + y) % 8; o[y][x] = 13 if y in (up_[x], dn[x]) else 7 if y == dn[x] - 1 or f == 0 else 11 if f in (2, 3) and y < 8 else 12 if f < 6 else 13
    for x, y in ((3, 6), (10, 5), (14, 7), (6, 9)): o[y][x] = 9; o[y + 1][x - 1] = 10; o[y][x + 1] = 10
    d.add('seam', None, o, PAL)
    holds(d, 'handholds', K['s'][1], 10); d.copy('boulders stop', K['floor'], 0)
    return d


def room(n):
    """-> Room, Puzzle moved to the map's squares, places"""
    from cavern import Room, SKIN
    spec, seed = PICK[n]; z = make(spec, seed); a = z.solve(); gx, gy = z.goal; R = random.Random(seed)
    up = {1: 9, 2: 9, 3: 15}[n]; mv = lambda p: (p[0], p[1] + up); w = max(x for x, _ in z.floor) + 6; h = max(y for _, y in z.floor) + up + 5
    # the hall above the puzzle, joined to it by a short way three squares wide
    hx0, hx1 = max(5, gx - 6), min(w - 6, gx + 6); hy0, hy1 = gy + up - 8, gy + up - 3; hall = blob(R, hx1 - hx0 + 1, 6, hx0, hy0) | {(gx + i, y) for i in (-1, 0, 1) for y in range(gy + up - 4, gy + up)}
    floor = smooth({mv(p) for p in z.floor} | hall); g = [['#'] * w for _ in range(h)]
    for x, y in floor: g[y][x] = '.'
    for x, y in hall:                                                                        # wild Pokemon only up here and by the way in
        if abs(x - gx) > 2 and R.random() < .75: g[y][x] = ','
    place = dict(goal=mv(z.goal), gx=gx, hall=(hx0, hy0, hx1, hy1))
    top = min(y for x, y in floor if x == gx)
    if n == 3:                                                                               # a raised shelf, reached only by climbing
        sh = blob(R, 11, 5, gx - 5, hy0 - 5); wall = hy0 + 1
        for x, y in hall:
            if y <= hy0 + 1: g[y][x] = '#'
        for x in range(gx - 6, gx + 7):
            for y in range(hy0 - 4, hy0 + 2):
                if 3 <= x < w - 3: g[y][x] = '+' if abs(x - gx) < 6 - (y in (hy0 - 4,)) else g[y][x]
        place['climb'] = (gx + 2, hy0 + 1); top = hy0 - 4
    r = Room('\n'.join(''.join(q) for q in g), SKIN['dark'], seed); r.climbs = [place['climb']] if n == 3 else []; r.door(gx, top - 1); place['door'] = (gx, top - 1); sx, sy = mv(z.start); place['mat'] = r.mat(sx, sy)
    q = Puzzle({p for p in floor}, map(mv, z.rocks), map(mv, z.seams), map(mv, z.chasm), map(mv, z.boulders), (sx, sy), mv(z.goal), {p for p in floor if p in hall and p not in set(map(mv, z.floor))})
    top = min(y for _, y in q.chasm); q.stop = {p for p in floor if p[1] < top - 1}         # a boulder that rolls across stops just beyond the chasm
    place['line'] = sorted(p for p in floor if p[1] == top - 2)
    return r, q, place, q.solve()


def dress(r, q, d):
    N = d.names
    for x, y in r.climbs: r.put(x, y, N['handholds'], True)
    R = random.Random(len(q.floor))
    for x, y in q.chasm:
        k = 'chasm' if (x, y - 1) not in q.chasm and (x, y + 1) not in q.chasm else 'chasm top' if (x, y + 1) in q.chasm else 'chasm foot'; r.put(x, y, N[k], True)
    for x, y in q.seams: r.put(x, y, N['seam'])
    for x, y in q.stop:
        if y == max(b for _, b in q.stop): r.put(x, y, N['boulders stop'])
    for x, y in sorted(q.rocks): r.put(x, y, R.choice(r.k['rock']), True)


def install():
    from cavern import write_map, SKIN
    d = tiles(); d.save('ferrum_shrine')
    for n in PICK:
        r, q, p, a = room(n); dress(r, q, d); ids, col = r.cells()
        for x, y in q.chasm: col[y][x] = (1, 3)                                              # height 3, so that a filled square can be walked on
        assert a[3] and not q.boulders & q.seams; write_map(f'FerrumShrine_Room{n}', ids, col, [SKIN['dark']['floor'] | 1 << 10] * 4)


def sheet(folder):
    from cavern import picture
    d = tiles(); v = d.view()
    for n in PICK:
        r, q, p, a = room(n); dress(r, q, d)
        ids, col = r.cells(); picture(v, ids, [('brendan/walking', *q.start, 1)], [('misc/pushable_boulder', x, y) for x, y in sorted(q.boulders, key=lambda p: p[1])]).save(f'{folder}/ferrum{n}.png'); print(n, r.w, r.h, 'pushes', a[0], 'states', a[2], 'safe', a[3], p)
    print(len(d.tiles), 'tiles', len(d.metas), 'metatiles')


if __name__ == '__main__':
    if '--install' in sys.argv: install()
    elif '--search' in sys.argv: i = sys.argv.index('--search'); search(int(sys.argv[i + 1]), int(sys.argv[i + 2]), int(sys.argv[i + 3]) if len(sys.argv) > i + 3 else 0)
    else: sheet(sys.argv[1])
