"""The rules of the two drawn Gyms, with a solver for each, so every room in a mockup is known to be solvable and never a trap.

Mirror Hall (Two Island): the player walks on one side of a glass wall, and the reflection walks on the other, left for right. If something stops
the player, neither moves. If something stops only the reflection, it stays and the two fall out of step. Both pads must be stood on at once.
Boulders (Seven Island): two floors of Strength boulders. Push them down the right holes, then onto the switches underneath.

usage: .venv/bin/python -B dev_scripts/sevii/puzzles.py      (finds rooms again and prints them)
"""
import random
from collections import deque
D = {'U': (0, -1), 'D': (0, 1), 'L': (-1, 0), 'R': (1, 0)}


# ---- Mirror Hall: rooms are 9 wide (4, the glass, 4). '#' a standing mirror, 'a' and 'b' the pads
def mirror(rows, start=None):
    h = len(rows); free = lambda x, y: 0 <= y < h and 0 <= x < 9 and x != 4 and rows[y][x] != '#'
    pa = next((x, y) for y in range(h) for x in range(4) if rows[y][x] == 'a'); pb = next((x, y) for y in range(h) for x in range(5, 9) if rows[y][x] == 'b')
    s = start or ((3, h - 1), (5, h - 1)); seen = {s: None}; q = deque([s]); back = {}
    while q:
        c = q.popleft(); (px, py), (rx, ry) = c
        for k, (dx, dy) in D.items():
            n = (px + dx, py + dy)
            if not free(*n): continue
            m = (rx - dx, ry + dy); t = (n, m if free(*m) else (rx, ry))
            back.setdefault(t, []).append(c)
            if t not in seen: seen[t] = (c, k); q.append(t)
    goal = (pa, pb)
    if goal not in seen: return None
    path = []; c = goal
    while seen[c]: path.append(seen[c][1]); c = seen[c][0]
    ok = {goal}; q = deque([goal])
    while q:
        for p in back.get(q.popleft(), []):
            if p not in ok: ok.add(p); q.append(p)
    wide = max(abs(a[0] - b[0]) for a, b in seen); tall = max(abs(a[1] - b[1]) for a, b in seen)
    return ''.join(reversed(path)), len(ok) == len(seen), wide, tall, pa, pb


def find_mirror(seed, h, n, tries=60000):
    r = random.Random(seed); best = None
    for _ in range(tries):
        g = [['.'] * 9 for _ in range(h)]
        for y in range(h): g[y][4] = '|'
        for _ in range(n):
            x, y = r.choice((0, 1, 2, 3, 5, 6, 7, 8)), r.randrange(h)
            if (x, y) not in ((3, h - 1), (5, h - 1), (3, 0), (3, h - 2), (5, h - 2)): g[y][x] = '#'
        a, b = (r.randrange(4), r.randrange(0, 3)), (r.randrange(5, 9), r.randrange(0, 3))
        if g[a[1]][a[0]] != '.' or g[b[1]][b[0]] != '.' or (8 - a[0], a[1]) == b: continue
        g[a[1]][a[0]] = 'a'; g[b[1]][b[0]] = 'b'; rows = [''.join(x) for x in g]; m = mirror(rows)
        if not m or not m[1] or m[2] > 7 or m[3] > 4: continue
        # the player must be able to walk from the pad to the door, top row beside the glass
        seen = {a}; q = [a]
        while q:
            x, y = q.pop()
            for dx, dy in D.values():
                c = (x + dx, y + dy)
                if 0 <= c[0] < 4 and 0 <= c[1] < h and g[c[1]][c[0]] != '#' and c not in seen: seen.add(c); q.append(c)
        if (3, 0) not in seen: continue
        if best is None or len(m[0]) > len(best[1][0]): best = (rows, m)
    return best


# ---- Boulders: '#' rock, 'O' a hole, 'S' a switch, '.' floor, '_' floor that boulders won't roll on. A boulder is pushed one square at a time, as with Strength
def reach(free, at, block):
    seen = {at}; q = [at]
    while q:
        x, y = q.pop()
        for dx, dy in D.values():
            c = (x + dx, y + dy)
            if c in free and c not in block and c not in seen: seen.add(c); q.append(c)
    return seen


def boulders(rows, stones, at, done, limit=40000):
    """the fewest pushes until done(where the boulders are, which holes they went down), or None. A boulder pushed into a hole is gone from this floor"""
    cell = {(x, y): v for y, r in enumerate(rows) for x, v in enumerate(r)}; free = {c for c, v in cell.items() if v in '.S'}; holes = {c for c, v in cell.items() if v == 'O'}; walk = free | {c for c, v in cell.items() if v == '_'}
    s = (frozenset(stones), frozenset()); start = (s, min(reach(walk, at, s[0]))); seen = {start: None}; q = deque([start])
    while q and len(seen) < limit:
        c = q.popleft(); (b, f), p = c
        if done(b, f):
            path = []
            while seen[c]: path.append(seen[c][1:]); c = seen[c][0]
            return path[::-1]
        here = reach(walk, p, b)
        for x, y in b:
            for k, (dx, dy) in D.items():
                n = (x + dx, y + dy)
                if (x - dx, y - dy) not in here or n in b or (n not in free and n not in holes): continue
                nb = b - {(x, y)} | ({n} if n in free else set()); nf = f | ({n} if n in holes else set())
                if n in holes and n in f: continue                    # one boulder to a hole
                t = ((nb, nf), min(reach(walk, (x, y), nb)))
                if t not in seen: seen[t] = (c, (x, y), k); q.append(t)
    return None


def trapped(rows, stones, at, out):
    """every position the player can get a floor into, and those from which they could neither walk to `out` nor jump down an open hole.
    Should be (some number, [])"""
    cell = {(x, y): v for y, r in enumerate(rows) for x, v in enumerate(r)}; free = {c for c, v in cell.items() if v in '.S'}; holes = {c for c, v in cell.items() if v == 'O'}; walk = free | {c for c, v in cell.items() if v == '_'}
    start = (frozenset(stones), frozenset(), min(reach(walk, at, frozenset(stones)))); seen = {start}; q = [start]; bad = []
    while q:
        b, f, p = q.pop(); here = reach(walk, p, b)
        if out not in here and not any((x + dx, y + dy) in here for x, y in holes - f for dx, dy in D.values()): bad.append((b, f, p))
        for x, y in b:
            for dx, dy in D.values():
                n = (x + dx, y + dy)
                if (x - dx, y - dy) not in here or n in b or n in f or (n not in free and n not in holes): continue
                nb = b - {(x, y)} | ({n} if n in free else set()); t = (nb, f | ({n} if n in holes else set()), min(reach(walk, (x, y), nb)))
                if t not in seen: seen.add(t); q.append(t)
    return len(seen), bad


def find_boulders(seed, w, h, seconds=40):
    """a lower floor with two switches where only one pair out of three holes works, then an upper floor that leads to that pair"""
    import time
    from itertools import combinations
    r = random.Random(seed); at = (w // 2, h - 1); spots = [(x, y) for x in range(w) for y in range(h) if (x, y) != at]; R = lambda g: [''.join(g.get((x, y), '.') for x in range(w)) for y in range(h)]
    inner = [(x, y) for x in range(1, w - 1) for y in range(1, h - 2)]
    def best(make, t):
        top, end = None, time.time() + t
        while time.time() < end:
            m = make()
            if m and (top is None or len(m[-1]) > len(top[-1])): top = m
        return top
    def lower():
        holes = r.sample(inner, 3); sw = r.sample([(x, y) for x in range(1, w - 1) for y in range(0, 3)], 2)
        if set(holes) & set(sw): return
        g = {c: '#' for c in r.sample([c for c in spots if c not in holes and c not in sw], 16)}; g.update({c: 'S' for c in sw}); L = R(g)
        good = [(p, b) for p in combinations(holes, 2) if (b := boulders(L, p, at, lambda q, f: q == frozenset(sw), 1500))]
        return (L, holes, good[0][0], good[0][1]) if len(good) == 1 else None
    lo = best(lower, seconds)
    if not lo: return None
    L, holes, pair, b = lo
    def upper():
        st = r.sample([c for c in inner if c not in holes], 2); g = {c: '#' for c in r.sample([c for c in spots if c not in holes and c not in st], 16)}; g.update({c: 'O' for c in holes}); U = R(g)
        a = boulders(U, st, at, lambda q, f: f == frozenset(pair), 2500); return (U, st, a) if a else None
    up = best(upper, seconds)
    return up and (0, up[0], L, up[1], pair, up[2], b)


if __name__ == '__main__':
    for seed, h, n in ((1, 7, 12), (2, 7, 14), (3, 7, 16), (4, 7, 16), (5, 7, 18)):
        b = find_mirror(seed, h, n)
        if b: print(seed, len(b[1][0]), b[1]); print('\n'.join(b[0]))
    for seed in range(1, 7):
        b = find_boulders(seed, 11, 8)
        if b: print(seed, len(b[5]), len(b[6]), b[3], b[4]); print('\n'.join(u + '   ' + l for u, l in zip(b[1], b[2])))
