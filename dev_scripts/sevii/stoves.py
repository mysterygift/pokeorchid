"""Lorelei's Gym, Four Island: the Cold Count. Finds and checks the hall: '#' ice, '.' snow, 'S' the stove by the door (always lit), 'T' a
Trainer's stove (lit for good once they're beaten), 'o' an empty stove that burns a lump of coal, and 'x' the way out at the top.

You keep warm beside a lit stove, corners too, and have WARMTH steps from there. You carry COAL lumps in from the bucket by the door, and a stove
you light stays lit until you go back to the bucket. So the question is which stoves to light. Every step can be walked back, so nobody is stuck.
usage: .venv/bin/python -B dev_scripts/sevii/stoves.py [seed seconds]       checks ROOM, then looks for another
"""
import random, sys
from collections import deque
WARMTH, COAL = 13, 3
ROOM = """
#########x#########
.......#...#.......
#o.....o..#........
..#...#...#........
..#.......#........
.o#.....##.........
...#..##.T..T......
..#..#.............
...................
.......#.....#o....
........o.###....o.
.......#.#.........
.......#.....##....
......o......T#...#
...................
..........S........
...................
""".split()
D4 = ((1, 0), (-1, 0), (0, 1), (0, -1))


def parse(rows):
    s = {(x, y): v for y, r in enumerate(rows) for x, v in enumerate(r)}
    st = sorted([c for c, v in s.items() if v in 'STo'], key=lambda c: ('STo'.index(s[c]), c)); return s, st, [s[c] for c in st], next(c for c, v in s.items() if v == 'x')


def zone(s, c): return [(c[0] + i, c[1] + j) for i in (-1, 0, 1) for j in (-1, 0, 1) if s.get((c[0] + i, c[1] + j)) in ('.', 'x')]


def walk(s, starts):
    d = {c: 0 for c in starts}; q = deque(starts)
    while q:
        x, y = q.popleft()
        for i, j in D4:
            n = (x + i, y + j)
            if s.get(n) in ('.', 'x') and n not in d: d[n] = d[x, y] + 1; q.append(n)
    return d


def solve(rows, warmth=WARMTH, coal=COAL, skip=()):
    """(the sets of empty stoves that get you out, the Trainers met on the way for each, distances)"""
    from itertools import combinations
    s, st, kind, out = parse(rows); n = len(st); zones = [zone(s, c) for c in st]; dist = [walk(s, z) if z else {} for z in zones]
    far = [[min((dist[i].get(c, 99) for c in zones[j]), default=99) for j in range(n)] for i in range(n)]; leave = [dist[i].get(out, 99) for i in range(n)]; wins = []
    for k in range(coal + 1):
        for pick in combinations([i for i in range(n) if kind[i] == 'o'], k):
            if any(set(w[0]) < set(pick) for w in wins): continue
            can = {i for i in range(n) if kind[i] != 'o' and i not in skip} | set(pick); got, todo = {0}, [0]
            while todo:
                i = todo.pop()
                for j in can - got:
                    if far[i][j] < warmth: got.add(j); todo.append(j)
            if set(pick) <= got and any(leave[i] < warmth for i in got): wins.append((pick, sorted(i for i in got if kind[i] == 'T')))
    return wins, far, leave


def score(g):
    rows = [''.join(q) for q in g]; s, st, k, out = parse(rows); d = walk(s, zone(s, st[0])); lost = sum(v in '.x' for v in s.values()) - len(d)
    if out not in d or any(not any(c in d for c in zone(s, q)) for q in st): return -50 - lost, None
    a = solve(rows); wins, far, leave = a
    if not wins: return -20 - lost, None
    w = wins[0]; T = [i for i, v in enumerate(k) if v == 'T']; o = [i for i, v in enumerate(k) if v == 'o']
    cold = [leave[i] for i in T if leave[i] < WARMTH]; first = sum(far[0][i] < WARMTH for i in o)
    near = sum(far[i][j] < WARMTH for i in range(len(st)) for j in range(i))                                                       # real choices: pairs you can walk between
    need = sum(not any(q[0] == w[0] for q in solve(rows, skip=(i,))[0]) for i in T)                                                  # Trainers you can't do without
    return 10 * need + 12 * len(w[0]) + 8 * len(w[1]) - 6 * (len(wins) - 1) - 3 * lost + near * .5 + min(first, 3) * 2 + min(len([1 for i in o if min(far[i][j] for j in range(len(st)) if j != i) < WARMTH]), 7), a


def find(seed, secs, w=19, h=17):
    """starts from anything and keeps the changes that make it longer"""
    import math, time
    r = random.Random(seed); end = time.time() + secs; best = None
    while time.time() < end:
        g = [['.'] * w for _ in range(h)]; g[0] = ['#'] * w; g[0][w // 2] = 'x'; g[h - 2][w // 2 + 1] = 'S'
        def fits(x, y, me=None): return all(max(abs(x - a), abs(y - b)) > 2 for a in range(w) for b in range(h) if g[b][a] in 'STo' and (a, b) != me) and (x, y - 1) != (w // 2, 0)        # noqa: E306
        for v in 'TTTooooooo':
            while True:
                x, y = r.randrange(1, w - 1), r.randrange(2, h - 3)
                if fits(x, y) and g[y][x] == '.': g[y][x] = v; break
        now, a = score(g); t0 = time.time(); span = min(60, end - t0)
        while time.time() < t0 + span:
            heat = 3 * (1 - (time.time() - t0) / span) + .05; was = [q[:] for q in g]; k = r.random()
            if k < .75:
                x, y, n = r.randrange(w), r.randrange(1, h - 2), r.randrange(1, 6); i, j = r.choice(((1, 0), (0, 1))); v = r.choice('##.')
                for m in range(n):
                    a1, b1 = x + i * m, y + j * m
                    if a1 < w and b1 < h - 2 and g[b1][a1] in '.#' and (a1, b1) != (w // 2, 1): g[b1][a1] = v
            else:
                c = r.choice([(x, y) for y in range(h) for x in range(w) if g[y][x] in 'To']); x, y = max(1, min(w - 2, c[0] + r.randrange(-3, 4))), max(2, min(h - 4, c[1] + r.randrange(-3, 4)))
                if g[y][x] not in '.#' or not fits(x, y, c): continue
                g[y][x], g[c[1]][c[0]] = g[c[1]][c[0]], '.'
            if any(g[q[1] + 1][q[0]] == '#' for q in [(x, y) for y in range(h) for x in range(w) if g[y][x] in 'STo']): g = was; continue      # you stand in front of it
            new, b = score(g)
            if new >= now or r.random() < math.exp((new - now) / heat): now, a = new, b
            else: g = was
            if a and (best is None or now > best[0]): best = (now, [''.join(q) for q in g], a)
    print(round(best[0], 1), best[2][0], best[2][2]); print('\n'.join(best[1])); return best


if __name__ == '__main__':
    print(solve(ROOM)[0]); find(int(sys.argv[1]) if len(sys.argv) > 1 else 1, int(sys.argv[2]) if len(sys.argv) > 2 else 60)
