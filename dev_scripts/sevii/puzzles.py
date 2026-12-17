"""The rules of the two drawn Gyms, with a solver for each, so every room in a mockup is known to be solvable and never a trap.

Mirror Hall (Two Island): the player walks on one side of a glass wall, and the reflection walks on the other, left for right. If something stops
the player, neither moves. If something stops only the reflection, it stays and the two fall out of step. Both pads must be stood on at once.
Monoliths (Seven Island): a stone twice as tall as it's wide. Pushed while standing it falls over, away from you. Pushed on its end it stands up
again. Pushed on its long side it rolls. It has to finish upright in its socket.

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


# ---- Monoliths: '#' rock, '.' floor, 'S' socket. The stone is (x, y, kind): 'u' upright, 'h' lying to x + 1, 'v' lying to y + 1
def cells(s):
    x, y, k = s
    return [(x, y)] if k == 'u' else [(x, y), (x + 1, y)] if k == 'h' else [(x, y), (x, y + 1)]


def tip(s, d):
    x, y, k = s; dx, dy = D[d]
    if k == 'u': return {'L': (x - 2, y, 'h'), 'R': (x + 1, y, 'h'), 'U': (x, y - 2, 'v'), 'D': (x, y + 1, 'v')}[d]
    if k == 'h': return {'L': (x - 1, y, 'u'), 'R': (x + 2, y, 'u')}.get(d) or (x, y + dy, 'h')
    return {'U': (x, y - 1, 'u'), 'D': (x, y + 2, 'u')}.get(d) or (x + dx, y, 'v')


def reach(free, at, block):
    seen = {at}; q = [at]
    while q:
        x, y = q.pop()
        for dx, dy in D.values():
            c = (x + dx, y + dy)
            if c in free and c not in block and c not in seen: seen.add(c); q.append(c)
    return seen


def monolith(rows, stone, at, limit=40):
    free = {(x, y) for y, r in enumerate(rows) for x, v in enumerate(r) if v != '#'}; goal = next((x, y, 'u') for y, r in enumerate(rows) for x, v in enumerate(r) if v == 'S')
    start = (stone, min(reach(free, at, cells(stone)))); seen = {start: None}; q = deque([start])
    while q:
        c = q.popleft(); s, p = c
        if s == goal:
            path = []
            while seen[c]: path.append((seen[c][1], seen[c][2], c[0])); c = seen[c][0]
            return list(reversed(path)), len(seen)
        here = reach(free, p, cells(s))
        for d, (dx, dy) in D.items():
            for x, y in cells(s):
                f = (x - dx, y - dy)
                if f in here and f not in cells(s):
                    n = tip(s, d)
                    if all(z in free for z in cells(n)):
                        t = (n, min(reach(free, (x, y), cells(n))))
                        if (x, y) in cells(n): continue
                        if t not in seen: seen[t] = (c, d, f); q.append(t)
                    break
    return None


def find_monolith(seed, w, h, n, tries=6000):
    r = random.Random(seed); best = None
    for _ in range(tries):
        g = [['.'] * w for _ in range(h)]
        for _ in range(n): g[r.randrange(h)][r.randrange(w)] = '#'
        at = (w // 2, h - 1); st = (r.randrange(2, w - 2), r.randrange(h // 2, h - 2), 'u'); so = (r.randrange(1, w - 1), r.randrange(0, 2))
        if any(g[c[1]][c[0]] == '#' for c in (at, st, so)): continue
        g[so[1]][so[0]] = 'S'; rows = [''.join(x) for x in g]; m = monolith(rows, st, at)
        if m and (best is None or len(m[0]) > len(best[2][0])): best = (rows, st, m, at)
    return best


if __name__ == '__main__':
    for seed, h, n in ((1, 7, 12), (2, 7, 14), (3, 7, 16), (4, 7, 16), (5, 7, 18)):
        b = find_mirror(seed, h, n)
        if b: print(seed, len(b[1][0]), b[1]); print('\n'.join(b[0]))
    for seed, w, h, n in ((1, 11, 8, 16), (2, 11, 8, 20), (3, 11, 8, 22), (4, 11, 8, 26)):
        b = find_monolith(seed, w, h, n)
        if b: print(seed, len(b[2][0]), b[1], b[3], b[2][1]); print('\n'.join(b[0]))
