"""Morty's Gym, Five Island: the Vault (S4). The wisps' rules, its three rooms, and the proof that each can be done and none can trap anybody.

After every step you take, each wisp in the room you're in does this (src/sevii_gyms.c, SeviiVault_Step):
  - if it's on the side you're facing, it stops still;
  - or else it comes one square nearer: along the longer way first (up or down if they're the same), and if that's blocked along the other;
  - beside you, it waits.
A wisp that floats into a lantern lights it. Touching one (A) sends them all home, so nobody can be shut in.

# a tomb   o a lantern (you can't walk through it, a wisp can)   w a wisp's home   . floor. You come in from below, anywhere, and leave above the middle column.
usage: .venv/bin/python -B dev_scripts/sevii/wisps.py [find]
"""
import random, sys
from collections import deque
W, H = 9, 7
DIRS = ((0, -1), (0, 1), (-1, 0), (1, 0))
ROOMS = [t.split() for t in (                                          # in the order you meet them: 12, 21 and 25 steps at the least
    """
.........
o##...##.
.........
w.#...#..
..#...#..
.........
.........""", """
.........
o........
.##...##.
.........
..##.##..
.......w.
.........""", """
.........
..##.##..
..#...#w.
........o
o........
.#...w.#.
.........""")]


def parse(r):
    at = lambda c: frozenset((x, y) for y, l in enumerate(r) for x, v in enumerate(l) if v == c)             # noqa: E731
    return at('#'), tuple(sorted(at('w'), key=lambda p: (p[1], p[0]))), at('o')


def move(w, p, d, tombs, others):
    dx, dy = p[0] - w[0], p[1] - w[1]
    if d[0] * -dx + d[1] * -dy > 0 or abs(dx) + abs(dy) <= 1: return w
    sx, sy = (dx > 0) - (dx < 0), (dy > 0) - (dy < 0)
    for s in (((0, sy), (sx, 0)) if abs(dy) >= abs(dx) else ((sx, 0), (0, sy))):
        n = w[0] + s[0], w[1] + s[1]
        if s != (0, 0) and n not in tombs and n not in others and n != p and 0 <= n[0] < W and 0 <= n[1] < H: return n
    return w


def step(st, d, tombs, lamps):
    """st: player, wisps (None once one's in a lantern), lanterns lit"""
    p, ws, lit = st; n = p[0] + d[0], p[1] + d[1]
    if n[1] == H and n[0] in range(W): return (None, ws, lit)          # out of the room, where nothing follows
    if not (0 <= n[0] < W and 0 <= n[1] < H) or n in tombs or n in lamps or n in ws: return None
    ws = list(ws); lit = set(lit)
    for i, w in enumerate(ws):
        if w is None: continue
        ws[i] = move(w, n, d, tombs | lit, [v for j, v in enumerate(ws) if j != i and v])
        if ws[i] in lamps and ws[i] not in lit: lit.add(ws[i]); ws[i] = None
    return n, tuple(ws), frozenset(lit)


def solve(r, touch=True):
    """how many steps it takes at least, and whether every place you can get to still leads out"""
    tombs, homes, lamps = parse(r); s0 = None, homes, frozenset(); seen = {s0: 0}; back = {}; q = deque([s0]); best = None; goals = []
    while q:
        s = q.popleft()
        if len(s[2]) == len(lamps): best = seen[s] if best is None else best; goals.append(s); continue
        if s[0] is None: nxt = [t for x in range(W) for t in [step(((x, H), *s[1:]), DIRS[0], tombs, lamps)] if t]
        else: nxt = [t for d in DIRS for t in [step(s, d, tombs, lamps)] if t]
        if s[0] is None:                                               # and one that's off the screen goes home by itself
            nxt += [(None, tuple(h if k == i and w else w for k, (w, h) in enumerate(zip(s[1], homes))), s[2]) for i in range(len(homes))]
        if touch and s[0]:
            if any(w and abs(w[0] - s[0][0]) + abs(w[1] - s[0][1]) == 1 for w in s[1]):
                nxt.append((s[0], tuple(w and (w if h == s[0] else h) for w, h in zip(s[1], homes)), s[2]))
        for t in nxt:
            back.setdefault(t, []).append(s)
            if t not in seen: seen[t] = seen[s] + 1; q.append(t)
    ok = set(goals); q = deque(goals)
    while q:
        for t in back.get(q.popleft(), ()):
            if t not in ok: ok.add(t); q.append(t)
    return best, len(seen), len(ok) == len(seen)


def find(n, want, tombs, tries=20000, seed=1):
    """rooms the same on both sides but for the wisps and lanterns, with `want` steps or more"""
    rnd = random.Random(seed); out = []
    for _ in range(tries):
        g = [['.'] * W for _ in range(H)]
        for _ in range(tombs):
            x, y = rnd.randrange(0, 4), rnd.randrange(1, H - 1); g[y][x] = g[y][W - 1 - x] = '#'
        free = [(x, y) for y in range(1, H - 1) for x in range(W) if g[y][x] == '.' and x != W // 2]; rnd.shuffle(free)
        for c in 'o' * n + 'w' * n: x, y = free.pop(); g[y][x] = c
        r = [''.join(l) for l in g]; b, size, ok = solve(r)
        if b and b >= want and ok: out.append((b, r))
    return sorted(out, reverse=True)


if __name__ == '__main__':
    if sys.argv[1:] == ['find']:
        for n, want, tombs, tries in ((1, 10, 3, 1500), (1, 18, 5, 4000), (2, 20, 5, 500)):
            for b, r in find(n, want, tombs, tries)[:6]: print(n, b, *r, sep='\n')
    for r in ROOMS: print(solve(r))
