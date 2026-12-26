"""Regolis Shrine: three rooms before Regirock's, where sand pours out of the rock (phase 6).

Each sandfall drains into a crack in the floor and wells up again as dunes that bury some of the ways between the chambers. Push a boulder on to the crack and that sand has to go somewhere else:
its dunes sink, and others pile up in other ways. Push the boulder off and it all goes back. Boulders won't roll through soft sand, which lies wherever a dune can be, so each chamber keeps its own, and two squares
to each side of a crack, so a boulder that has been on a crack can always be pushed back on to it.
`Maze` finds rooms whose shortest answer is long enough, and proves that the way back out can be reached from every position anybody can get to. Leaving a room puts everything back, and once
somebody is through, that room's sand has run out for good (VAR_REGOLIS_SAND). Its rules must match src/field_tiksi.c.

usage: .venv/bin/python -B dev_scripts/tiksi/regolis.py --search <room> [seconds] [seed]   looks for rooms
       .venv/bin/python -B dev_scripts/tiksi/regolis.py <folder>                           draws the rooms
       .venv/bin/python -B dev_scripts/tiksi/regolis.py --check                            proves the installed rooms, with everybody in them. Run it after moving anything
       .venv/bin/python -B dev_scripts/tiksi/regolis.py --install                          writes the tileset and the maps
"""
import collections, random, sys, time

DIRS = ((0, -1), (0, 1), (-1, 0), (1, 0))
SETTLED = None


class Maze:
    def __init__(s, floor, rocks, cracks, dunes, boulders, start, goal, soft=()):
        """soft: sand no boulder rolls through. cracks: {square: channel}. dunes: {square: (channel, buried while its crack is shut)}"""
        s.floor, s.rocks, s.cracks, s.dunes, s.boulders, s.start, s.goal = set(floor), set(rocks), dict(cracks), dict(dunes), frozenset(boulders), start, goal
        s.open = s.floor - s.rocks; s.memo = {}; s.soft = set(soft) | set(dunes)

    def walls(s, b):
        shut = frozenset(s.cracks[p] for p in b if p in s.cracks)
        if shut not in s.memo: s.memo[shut] = s.open - {p for p, (c, when) in s.dunes.items() if (c in shut) == when}
        return shut, s.memo[shut]

    def region(s, at, ground, b):
        seen, q = {at}, [at]
        while q:
            x, y = q.pop()
            for i, j in DIRS:
                p = (x + i, y + j)
                if p in ground and p not in seen and p not in b: seen.add(p); q.append(p)
        return seen

    def solve(s, limit=30000):
        """-> (pushes, answer, states, the way out can be reached again from every one of them)"""
        g = s.walls(s.boulders)[1]; r = s.region(s.start, g, s.boulders); k = (s.boulders, min(r)); dist, prev, q, win = {k: 0}, {}, collections.deque([(k, r)]), None
        back, out = collections.defaultdict(list), []
        while q:
            k, r = q.popleft(); b = k[0]; shut, ground = s.walls(b)
            if s.start in r: out.append(k)
            if win is None and s.goal in r: win = k
            for p in b:
                for d in DIRS:
                    me = (p[0] - d[0], p[1] - d[1]); to = (p[0] + d[0], p[1] + d[1])
                    if me not in r or to not in s.open or to in b or to in s.soft: continue
                    nb = b - {p} | {to}; nshut, ng = s.walls(nb)
                    if p not in ng: return None
                    nr = s.region(p, ng, nb); nk = (nb, min(nr))             # the player has stepped on to the boulder's old square
                    back[nk].append(k)
                    if nk not in dist:
                        dist[nk] = dist[k] + 1; prev[nk] = (k, p, to, nshut != shut); q.append((nk, nr))
                        if len(dist) > limit: return None
        if win is None: return None
        safe = set(out)
        while out:
            for k in back[out.pop()]:
                if k not in safe: safe.add(k); out.append(k)
        ok = len(safe) == len(dist); a, k = [], win
        while k in prev: k, *m = prev[k]; a.append(m)
        return dist[win], a[::-1], len(dist), ok


# chambers across and down, channels, ways buried by each, loose rocks, times the sand must turn in the shortest answer
SPEC = {1: dict(nx=2, ny=2, ch=1, rocks=5, turns=(1, 3), push=(3, 12)), 2: dict(nx=3, ny=2, ch=2, rocks=7, turns=(3, 5), push=(6, 22)), 3: dict(nx=3, ny=3, ch=3, rocks=10, turns=(5, 9), push=(10, 40))}
CW, CH, GX, GY, OX, OY = 7, 6, 4, 4, 5, 5                                                     # a chamber, the rock between two, and the rock round the room


def plan(ways, kinds, homes, start, goal):
    """the fewest times the sand has to turn, if every boulder could simply be pushed on to its crack and off again; -1 if there's no way"""
    q, seen = collections.deque([(start, 0, 0)]), {(start, 0)}
    while q:
        at, shut, n = q.popleft()
        if at == goal: return n
        go = [(b if a == at else a, shut) for (a, b, *_), k in zip(ways, kinds) if k is not None and at in (a, b) and (k == 'open' or bool(shut >> k[0] & 1) != k[1])]
        for e in go:
            if e not in seen: seen.add(e); q.appendleft((*e, n))
        for c, h in enumerate(homes):
            e = (at, shut ^ 1 << c)
            if h == at and e not in seen: seen.add(e); q.append((*e, n + 1))
    return -1


def make(n, seed):
    q = SPEC[n]; R = random.Random(seed); nx, ny = q['nx'], q['ny']; cells = [(i, j) for j in range(ny) for i in range(nx)]; floor, rooms = set(), {}
    for i, j in cells:
        x0, y0 = OX + i * (CW + GX), OY + j * (CH + GY); f = {(x0 + a, y0 + b) for a in range(CW) for b in range(CH)}
        for cx, cy in ((x0, y0), (x0 + CW - 1, y0), (x0, y0 + CH - 1), (x0 + CW - 1, y0 + CH - 1)):        # uneven corners
            k = R.choice((0, 1, 1, 2)); sx, sy = (1 if cx == x0 else -1), (1 if cy == y0 else -1)
            f -= {(cx + sx * a, cy + sy * b) for a in range(k) for b in range(k - a)}
        rooms[i, j] = f; floor |= f
    ways = []                                                                                 # every way there could be, and its squares
    for i, j in cells:
        x0, y0 = OX + i * (CW + GX), OY + j * (CH + GY)
        if i + 1 < nx:
            y = y0 + R.choice((2, 3)); ways.append(((i, j), (i + 1, j), {(x0 + CW + a, y + b) for a in range(-1, GX + 1) for b in (0, 1)}, {(x0 + CW + a, y + b) for a in range(GX - 1) for b in (0, 1)}))
        if j + 1 < ny:
            x = x0 + R.choice((1, 2, 3)); ways.append(((i, j), (i, j + 1), {(x + a, y0 + CH + b) for a in range(3) for b in range(-1, GY + 1)}, {(x + a, y0 + CH + b) for a in range(3) for b in (1, 2)}))
    kinds = []; pool = [(c, w) for c in range(q['ch']) for w in (False, True)]
    for w in ways: k = R.random(); kinds.append(None if k < .12 else 'open' if k < .28 else R.choice(pool))
    for p in pool:
        if p not in kinds and n > 1: return None
    homes = R.sample(cells, q['ch']); sc = (R.randrange(nx), ny - 1); gc = (R.choice([i for i in range(nx) if (i, 0) != sc]), 0)
    if not q['turns'][0] <= plan(ways, kinds, homes, sc, gc) <= q['turns'][1]: return None
    dunes, steps = {}, set()
    for (a, b, f, d), k in zip(ways, kinds):
        if k is None: continue
        floor |= f; steps |= f
        if k != 'open': dunes.update({p: k for p in d})
    top, low = min(y for _, y in floor), ny - 1
    sx, sy = OX + sc[0] * (CW + GX) + CW // 2, OY + low * (CH + GY) + CH - 1
    gx, gy = OX + gc[0] * (CW + GX) + CW // 2, OY
    floor |= {(sx + a, sy) for a in (-1, 0, 1)} | {(gx + a, gy) for a in (-1, 0, 1)}
    cracks, boulders, keep = {}, [], {(sx + a, sy - b) for a in (-1, 0, 1) for b in (0, 1)} | {(gx + a, gy + b) for a in (-1, 0, 1) for b in (0, 1)} | steps
    soft = set()
    for c, (i, j) in enumerate(homes):
        x0, y0 = OX + i * (CW + GX), OY + j * (CH + GY); f = rooms[i, j]
        at = [(x, y0) for x in range(x0 + 2, x0 + CW - 2) if all((x + a, y0) in f and (x + a, y0) not in keep and (x + a, y0 + 1) in f for a in (-2, -1, 0, 1, 2)) and all((x + a, y0 - 1) not in floor for a in (-1, 0, 1))]
        if not at: return None
        p = R.choice(at); cracks[p] = c; keep |= {(p[0] + a, p[1] + b) for a in (-2, -1, 0, 1, 2) for b in (0, 1)}; soft |= {(p[0] - 2, p[1]), (p[0] + 2, p[1])}
        in_ = [s for s in f if s not in keep and s[1] > y0 - 1 and abs(s[0] - p[0]) + abs(s[1] - y0) > 0 and (s[0] - 1, s[1]) in f and (s[0] + 1, s[1]) in f]
        if not in_: return None
        b = R.choice(in_); boulders.append(b); keep.add(b)
    if len(set(boulders)) < len(boulders): return None
    if any(abs(a[0] - d[0]) + abs(a[1] - d[1]) < 3 for a in cracks for d in dunes): return None   # nobody can stand where sand is about to fall
    free = [p for p in floor if p not in keep and p not in dunes]; rocks = set(R.sample(free, q['rocks']))
    z = Maze(floor, rocks, cracks, dunes, boulders, (sx, sy), (gx, gy), soft); z.kinds = [k for k in kinds]
    run = z.region((sx, sy), z.open, z.boulders)
    if z.goal not in run or not (z.open - z.boulders) <= run: return None                      # with the sand gone, everything can be walked to past the boulders
    return z


def search(n, secs=60, base=0):
    t = time.time(); seed = base; best = []; q = SPEC[n]
    while time.time() - t < secs:
        seed += 1; z = make(n, seed)
        if not z: continue
        a = z.solve(60000)
        if not a or not a[3]: continue
        turns = sum(m[2] for m in a[1])
        if not (q['turns'][0] <= turns <= q['turns'][1] and q['push'][0] <= a[0] <= q['push'][1]): continue
        best.append((turns, len({m[0] for m in a[1]}), a[0], a[2], seed)); best.sort(reverse=True)
    print(n, 'tried', seed - base, 'found', len(best), best[:8], flush=True); return best


# ---- art ------------------------------------------------------------------------------------------------------------------------------------------
PICK = {1: (1, 11559), 2: (2, 313017), 3: (3, 10743756)}                                     # (spec, seed) of the rooms in use
PAL, FALL = 12, 11                                                                           # 11 is the ice, which these rooms never show
ROCK = {1: (240, 200, 144), 2: (216, 168, 112), 3: (184, 136, 88), 4: (152, 104, 72), 5: (120, 80, 64), 6: (88, 56, 56), 7: (56, 32, 48)}          # the cave's brown, sunburnt
SAND = {8: (248, 240, 192), 9: (240, 224, 160), 10: (232, 200, 128), 11: (208, 168, 96), 12: (176, 136, 80), 13: (136, 96, 64), 14: (40, 24, 32)}   # 14: the dark of a crack
CHANNELS = 3


def dune(sunk=0):
    """a drift 48 x 32, banked up against whatever is round it. The back slope is long and catches the light; past the crest the front falls away in shade, and spills out at its foot.
    The first pass was lit from below and looked like a loaf. sunk: half drained away"""
    import math
    W, H = 48, 32; o = [[0] * W for _ in range(H)]
    top = lambda x: 1 + 9 * sunk + (10 - 5 * sunk) * (abs(x - 21) / 24) ** 2.2 + .8 * math.sin(x / 2.9)               # the skyline, the crest and the foot, for each column
    crest = lambda x: 14 + 7 * sunk + (4.5 - 3 * sunk) * math.sin((x - 6) / 9.5) + 1.2 * math.sin(x / 3.4 + 1)
    foot = lambda x: 30.5 - 8 * (abs(x - 24.5) / 24.5) ** 4 + 1.0 * math.sin(x / 2.3) + .7 * math.sin(x / 1.3 + 2)
    for x in range(W):
        a, c, b = top(x), crest(x), foot(x); c = max(a + 2, min(c, b - 4))
        for y in range(H):
            if y < a or y > b: continue
            if y < c:                                                                        # the windward slope, brighter to the left and towards the crest
                k = (y - a) / max(1, c - a); t = 9 if k > .25 else 10
                if x > 33: t += 1
                if k > .72 and x < 36: t = 8
                if (y * 1.0 + 2.0 * math.sin(x / 5.2 + .5) + x * .18) % 5 < 1 and k < .7: t = min(11, t + 1)
            else:                                                                            # the slip face
                k = (y - c) / max(1, b - c) + .10 * math.sin(x / 4.1 + y * .5) + (.16 if x > 34 else -.10 if x < 14 else 0) * -1
                t = 13 if y - c < 1 and 8 < x < 42 else 12 if k < .50 else 11 if k < .84 else 10
            o[y][x] = t
        y = int(b)
        if y + 1 < H and (x * 7) % 5 < 3: o[y + 1][x] = 11 if (x * 3) % 4 else 4             # it thins out into grains
    return o


def patch(w, h, seed):
    """soft sand lying level, w x h squares, with wind ripples and an edge that thins out into grains. Quieter than the dunes"""
    import math
    R = random.Random(seed); W, H = w * 16, h * 16; o = [[0] * W for _ in range(H)]; ph = [R.random() * 6.28 for _ in range(4)]
    big = w > 1; cut = 7.5 if big else 5.5
    def edge(t, k): return (1.8 if big else 1.2) + 1.3 * math.sin(t / 3.3 + ph[k]) + .8 * math.sin(t / 1.6 + ph[k] * 2)
    for y in range(H):
        for x in range(W):
            m = min(x - edge(y, 0), W - 1 - x - edge(y, 1), y - edge(x, 2), H - 1 - y - edge(x, 3)); a, b = min(x, W - 1 - x), min(y, H - 1 - y)
            if a < cut and b < cut: m = min(m, cut - math.hypot(cut - a, cut - b) - .4)
            if m < 0: o[y][x] = 12 if m > -1.2 and R.random() < .28 else 0; continue
            r = (y + 1.7 * math.sin(x / 4.6 + ph[1])) % 5
            o[y][x] = (11 if m < 1 else 12 if r < 1 else 10 if r < 2 else 11)
    return o


def tiles():
    """gTileset_RegolisShrine: gTileset_Cave's brown rock, sunburnt, with sandfalls, cracks, soft sand and dunes"""
    from cavern import Derived, SKIN, snap
    d = Derived({6: ROCK}, quiet=True); K = SKIN['brown']; floor, wall = d.flat(K['floor'], 6), d.flat(K['s'][1], 6)
    for i, c in {**ROCK, **SAND}.items(): d.pals[PAL][i] = snap(c)
    for i, c in {1: (248, 240, 192), 2: (248, 240, 192), 8: (248, 240, 192), 11: (240, 224, 160), 12: (232, 200, 128), 13: (208, 168, 96), 14: (176, 136, 80)}.items(): d.pals[FALL][i] = snap(c)
    cut = lambda o, a, b: [r[a * 16:a * 16 + 16] for r in o[b * 16:b * 16 + 16]]
    on = lambda top: [[t or f for t, f in zip(a, b)] for a, b in zip(top, floor)]
    # the sand pours down the main tileset's own waterfall, recoloured, behind a frame of the cave's wall. So it moves by itself
    from tsio import Tileset
    G = Tileset('primary/general').metatiles
    lf = (3, 3, 4, 4, 3, 3, 2, 3, 3, 4, 4, 4, 3, 3, 3, 4); rt = (4, 3, 3, 3, 4, 4, 4, 3, 3, 2, 3, 3, 4, 4, 3, 3); fall = {}
    for k in ('top', 'foot'):
        f = [r[:] for r in wall]
        for y in range(16):
            a, b = lf[y], rt[y]
            if k == 'top':
                if y < 3: continue
                if y < 6: a, b = a + (6 - y), b + (6 - y)
            for x in range(a, 16 - b): f[y][x] = 0
            f[y][a - 1] = 7; f[y][16 - b] = 6
            if k == 'top' and y == 3:
                for x in range(a, 16 - b): f[y][x] = 7
        fall[k] = f
    crack = [[0] * 16 for _ in range(16)]; up = (9, 8, 8, 7, 7, 6, 6, 7, 7, 6, 7, 7, 8, 8, 9, 10); dn = (10, 10, 11, 11, 12, 12, 11, 12, 13, 12, 12, 11, 11, 10, 10, 10)
    for x in range(16):
        for y in range(up[x], dn[x] + 1): crack[y][x] = 14
        crack[up[x] - 1][x] = 5
        if dn[x] < 15: crack[dn[x] + 1][x] = 1 if 2 < x < 13 else 2
    dry = [r[:] for r in crack]; pour = [r[:] for r in crack]
    for y in range(16):                                                                      # a spreading heap that slides into the crack
        half = 4 + (y * 5) // 9 if y < 9 else 8 - (y - 9) * 2
        for x in range(16):
            u = x - 7.5
            if abs(u) <= half and y < 12: pour[y][x] = (9 if u < -half * .35 else 10 if u < half * .5 else 11) if y < up[x] + 1 else (11 if (x + y) % 3 else 12) if y < up[x] + 3 else pour[y][x]
    N = d.names; dn1, st = dune(), patch(3, 2, 5)
    first = 512 + len(d.metas)
    for c in range(CHANNELS):                                                                # the same pictures again for each sandfall, so a map says which sand is whose
        for w in (0, 1):
            for j in (0, 1):
                for i in (0, 1, 2): d.add(f'dune {c}{w}{i}{j}', None, on(cut(dn1, i, j)), PAL)
    for c in range(CHANNELS): d.add(f'crack {c}', None, on(pour), PAL)
    for c in range(CHANNELS):
        for k in ('top', 'foot'):
            n = d.add(f'fall {k} {c}', None, fall[k], 6); m = list(d.metas[n - 512]); hi = m[4:]; e = [q & 0xfff | FALL << 12 for q in G[0xb3][:4]]
            d.metas[n - 512] = tuple(e + hi); d.at[n - 512] = 0x1000 | 0
    for j in (0, 1):
        for i in (0, 1, 2): d.add(f'settled {i}{j}', None, on(cut(st, i, j)), PAL)
    half = dune(1); half = [[a or b for a, b in zip(*r)] for r in zip(half, st)]
    for j in (0, 1):
        for i in (0, 1, 2): d.add(f'half {i}{j}', None, on(cut(half, i, j)), PAL)
    d.add('dry crack', None, on(dry), PAL); d.add('soft', None, on(patch(1, 1, 3)), PAL); d.add('wall', None, wall, 6)
    return d


def room(n):
    """-> Room, Maze (both in the map's squares), answer, names of places"""
    from cavern import Room, SKIN
    spec, seed = PICK[n]; z = make(spec, seed); up = 2; mv = lambda p: (p[0], p[1] + up); R = random.Random(seed)
    w, h = max(x for x, _ in z.floor) + 6, max(y for _, y in z.floor) + up + 5; g = [['#'] * w for _ in range(h)]
    for x, y in map(mv, z.floor): g[y][x] = '.'
    calm = {(x + i, y + j) for x, y in list(map(mv, z.boulders)) + list(map(mv, z.cracks)) + [mv(z.goal), mv(z.start)] for i in range(-2, 3) for j in range(-2, 3)}
    spots = [(x + R.random(), y + R.random(), R.choice((1.6, 2.2))) for x, y in R.sample(sorted(map(mv, z.floor)), len(z.floor) // 22)]
    for x, y in map(mv, z.floor):                                                            # wild Pokemon only in the rough corners
        if (x, y) not in calm and any((x - a) ** 2 + (y - b) ** 2 < r * r for a, b, r in spots): g[y][x] = ','
    r = Room('\n'.join(map(''.join, g)), SKIN['brown'], seed); gx, gy = mv(z.goal); sx, sy = mv(z.start); r.door(gx, gy - 1); r.mat(sx, sy)
    q = Maze(map(mv, z.floor), map(mv, z.rocks), {mv(p): c for p, c in z.cracks.items()}, {mv(p): v for p, v in z.dunes.items()}, map(mv, z.boulders), (sx, sy), (gx, gy), map(mv, z.soft - set(z.dunes)))
    return r, q, q.solve(), dict(door=(gx, gy - 1), mat=(sx, sy))


def dress(r, q, d, shut=None):
    """shut: draw it with these channels' cracks covered"""
    N = d.names; R = random.Random(len(q.floor)); left = set(q.dunes)
    while left:
        x0, y0 = min(left, key=lambda p: (p[1], p[0])); c, w = q.dunes[x0, y0]
        for j in (0, 1):
            for i in (0, 1, 2):
                p = (x0 + i, y0 + j); left.remove(p); gone = shut is not None and (c in shut) != w
                r.put(*p, N[f'settled {i}{j}' if gone else f'dune {c}{int(w)}{i}{j}'])
    for (x, y), c in q.cracks.items():
        off = shut is not None and c in shut; r.put(x, y, N['dry crack' if off else f'crack {c}'])
        for k, v in enumerate(('foot', 'top')): r.put(x, y - 1 - k, N['wall' if off else f'fall {v} {c}'], True)
    for x, y in q.soft - set(q.dunes): r.put(x, y, N['soft'])
    for x, y in sorted(q.rocks): r.put(x, y, R.choice(r.k['rock']), True)


# who and what stands in the rooms. People and item balls stop boulders, so they are part of the proof
PEOPLE = {1: (5, 9), 2: (27, 10), 3: (27, 9)}
BALLS = {1: ((6, 18),), 2: ((5, 18), (33, 18)), 3: ((5, 20), (32, 30))}


def proof(n):
    """the room with everything standing in it, and with the items gone"""
    r, q, a, p = room(n); o = []
    for extra in ({PEOPLE[n]}, {PEOPLE[n], *BALLS[n]}):
        bad = extra & (q.rocks | q.soft | set(q.boulders) | set(q.cracks)) or extra - q.floor
        assert not bad, (n, bad)
        z = Maze(q.floor, q.rocks | extra, q.cracks, q.dunes, q.boulders, q.start, q.goal, q.soft - set(q.dunes)); b = z.solve(200000)
        assert b and b[3], (n, 'somebody could be trapped', extra); o.append((b[0], sum(m[2] for m in b[1]), b[2]))
        run = z.region(q.goal, z.open, z.boulders); assert q.start in run and all(any((x + i, y + j) in run for i, j in DIRS) for x, y in extra), (n, 'cut off')     # the way back once the sand has gone
    return o


def install():
    from cavern import write_map, SKIN
    d = tiles(); d.save('regolis_shrine')
    for n in PICK:
        r, q, a, p = room(n); print(n, proof(n)); dress(r, q, d); ids, col = r.cells(); write_map(f'RegolisShrine_Room{n}', ids, col, [SKIN['brown']['floor'] | 1 << 10] * 4)
    print({k: hex(x) for k, x in d.names.items() if not k.startswith('dune') or k == 'dune 0000'})


def installed_room(n, N=None):
    """room n as installed, objects and all: -> (floor, people, item balls, cracks, dunes, boulders, way in, square below the far door, soft)"""
    import json
    from tk import ROOT, layout
    N = N or tiles().installed('regolis_shrine'); lo = N['dune 0000']
    l, v = layout(f'RegolisShrine_Room{n}'); w = l['width']; m = json.load(open(f'{ROOT}/data/maps/RegolisShrine_Room{n}/map.json')); at = {(i % w, i // w): c for i, c in enumerate(v)}
    floor = {p for p, c in at.items() if not c >> 10 & 3 and c >> 12 == 3}; dunes = {p: ((at[p] & 1023) - lo) for p in floor if lo <= at[p] & 1023 < lo + CHANNELS * 12}; dunes = {p: (k // 12, bool(k // 6 % 2)) for p, k in dunes.items()}
    cracks = {p: (at[p] & 1023) - N['crack 0'] for p in floor if N['crack 0'] <= at[p] & 1023 < N['crack 0'] + CHANNELS}; soft = {p for p in floor if at[p] & 1023 == N['soft']}
    obs = m['object_events']; b = [(o['x'], o['y']) for o in obs if o['graphics_id'].endswith('PUSHABLE_BOULDER')]; still = {(o['x'], o['y']) for o in obs} - set(b); balls = {(o['x'], o['y']) for o in obs if o['graphics_id'].endswith('ITEM_BALL')}
    out, door = [(e['x'], e['y']) for e in m['warp_events']][:2]; goal = (door[0], door[1] + 1)
    return floor, still, balls, cracks, dunes, b, out, goal, soft


def check():
    """reads the installed maps, objects and all, and proves them"""
    N = tiles().installed('regolis_shrine')
    for n in PICK:
        floor, still, balls, cracks, dunes, b, out, goal, soft = installed_room(n, N)
        for k in (still, still - balls):
            z = Maze(floor, k, cracks, dunes, b, out, goal, soft); a = z.solve(200000)
            assert a and a[3], (n, 'could trap somebody'); assert out in z.region(goal, z.open, z.boulders), (n, 'no way back'); print(f'room {n}: {a[0]} pushes, the sand turns {sum(x[2] for x in a[1])} times, {a[2]} positions, none of them a trap')
    print('OK')


def sheet(folder):
    from cavern import picture
    d = tiles(); v = d.view()
    for n in PICK:
        for tag, shut in (('', ()), ('b', tuple(range(CHANNELS)))):
            r, q, a, p = room(n); dress(r, q, d, shut); ids, col = r.cells()
            picture(v, ids, [('brendan/walking', *q.start, 1)], [('misc/pushable_boulder', x, y) for x, y in sorted(q.boulders, key=lambda p: p[1])]).save(f'{folder}/regolis{n}{tag}.png')
        print(n, r.w, r.h, 'pushes', a[0], 'turns', sum(m[2] for m in a[1]), 'states', a[2], 'safe', a[3], p)
    print(len(d.tiles), 'tiles', len(d.metas), 'metatiles', {k: hex(x) for k, x in d.names.items() if not k.startswith('dune') or k == 'dune 0000'})


if __name__ == '__main__':
    if '--search' in sys.argv: i = sys.argv.index('--search'); search(int(sys.argv[i + 1]), int(sys.argv[i + 2]), int(sys.argv[i + 3]) if len(sys.argv) > i + 3 else 0)
    elif '--install' in sys.argv: install()
    elif '--check' in sys.argv: check()
    else: sheet(sys.argv[1])
