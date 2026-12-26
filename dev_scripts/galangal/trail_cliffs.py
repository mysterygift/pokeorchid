"""Challenger's Trail, the cliff: a sheer face of General's rock you climb ledge by ledge.

Every column is a stack: the scree at the foot, then ledges one above another with faces of rock between them, up to the top
band. A ledge is a strip of flat rock one or two squares deep; where it stops, the rock comes down beside it as a side face. Ways
up: steps cut into the face (General's stairs), bolted chains (Rock Climb's movement, nobody's Pokemon) and cave mouths. The lower
half and the upper half don't touch on the face: the way between them is inside the mountain, through 2F.
usage: .venv/bin/python -B dev_scripts/galangal/trail_cliffs.py
"""
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from kit import *  # noqa
import cliffs as C

W, H = 40, 76
C.W = W
ROCK, SCREE = 0x71, 0x124
MOUTH_TOP, MOUTH = 0x64, 0xA7


def lin(x, a, b, ra, rb):
    return round(ra + (rb - ra) * (x - a) / max(1, b - a))


# ledges: name, x0, x1, row at x0, row at x1, depth (or a function of x). One switchback: each ledge is walked end to end and
# its way up is near the far end, with a short spur past it. The lower half (L1-L3) and the upper half (L4-L7) are parted by a
# 10-row sheer band: the way between them is inside, through 2F.
LEDGES = [
    ('L7', 4, 35, 5, 5, 2),
    ('L6', 2, 36, 13, 13, 2),
    ('LA', 17, 24, 18, 18, 2),                       # the alcove, a dead end up a chain from L5
    ('L5', 3, 37, 22, 22, lambda x: 1 if 12 <= x <= 19 else 2),
    ('L4', 2, 36, 30, 30, 2),
    ('L3', 4, 37, 42, 42, 2),
    ('L2', 2, 37, 50, 50, 2),
    ('L1', 3, 36, 58, 58, 2),
]
FOOT = 67


class Cliff:
    def __init__(s):
        # every ledge has a row in every column: its own where it runs, its end rows carried on where it doesn't (depth 0 there).
        # Each face keeps the same number of contour levels in every column, bunched where the face is short, so neighbouring
        # columns agree and side faces appear only where a ledge really stops.
        rows = {}
        for n, a, z, ra, rb, d in LEDGES:
            for x in range(W):
                xx = min(max(x, a), z); r = lin(xx, a, z, ra, rb); dd = (d(x) if callable(d) else d) if a <= x <= z else 0
                rows[n, x] = (r, dd)
        order = [l[0] for l in LEDGES]                 # top to bottom
        s.band = {x: [(rows[n, x][0], rows[n, x][0] + rows[n, x][1] - 1, n) for n in order if rows[n, x][1]] + [(FOOT, H - 1, 'foot')] for x in range(W)}
        # faces, top to bottom: from the map's top edge to L8, L8 to L7 ... L1 to the foot
        bounds = lambda x: [(-1, '')] + [(rows[n, x][0] + rows[n, x][1] - 1, n) for n in order]
        tops = lambda x: [rows[n, x][0] for n in order] + [FOOT]
        N = [max(tops(x)[i] - (bounds(x)[i][0] + 1) for x in range(W)) for i in range(len(order) + 1)]
        B = []
        for x in range(W):
            col = []
            for i in range(len(order) + 1):
                lo, hi = bounds(x)[i][0] + 1, tops(x)[i] - 1          # the face's rows here
                c = max(1, hi - lo + 1)
                col += [hi - (j * c) // N[i] for j in range(N[i])]
            B.append(col)
        h = [[sum(1 for b in B[x] if b >= y) for x in range(W)] for y in range(H)]
        s.m = C.M(H, [C.prof((0, 0))], [[1] * W for _ in range(H)]); s.m.h = h; s.m.surf = {}
        for y in range(H):
            for x in range(W):
                if s.m.kind(x, y) != 'c': s.m.surf[x, y] = 'r'
        s.chains = []; s.steps = []; s.mouths = []; s.pins = []; s.people = []

    def ledge_at(s, x, name):
        for top, bot, n in s.band[x]:
            if n == name: return top, bot
        raise KeyError((x, name))

    def face_between(s, x, upper, lower):
        """rows of the face between ledge `upper`'s foot and ledge `lower`'s top, in column x"""
        return s.ledge_at(x, upper)[1] + 1, s.ledge_at(x, lower)[0] - 1

    def climb(s, x, upper, lower): s.chains.append((x, *s.face_between(x, upper, lower)))

    def stair(s, x, upper, lower):
        a, b = s.face_between(x, upper, lower); a2, b2 = s.face_between(x + 1, upper, lower)
        s.steps.append((x, max(a, a2), min(b, b2)))

    def mouth(s, x, ledge, to):
        top = s.ledge_at(x, ledge)[0]; s.mouths.append((x, top - 1, to))

    def build(s):
        E, Wc = 31, 8                                  # steps on the east side (x 31-32), chains on the west (x 8)
        s.mouth(5, 'foot', '1F (from Challenger Gate)')
        s.stair(E, 'L1', 'foot')
        s.climb(Wc, 'L2', 'L1')
        s.stair(E, 'L3', 'L2')
        s.mouth(5, 'L3', '2F (the way on is inside)')
        s.mouth(34, 'L4', 'out of 2F')
        s.climb(Wc, 'L5', 'L4')
        s.climb(22, 'LA', 'L5')
        s.stair(E, 'L6', 'L5')
        s.climb(Wc, 'L7', 'L6')
        s.mouth(33, 'L7', '3F, the last cave')
        # the way, in order: (x, ledge) points, '*' where it goes inside the mountain
        foot = lambda x: (x, FOOT)
        on = lambda x, n: (x, s.ledge_at(x, n)[1])
        s.route = [[foot(5), foot(E), on(E, 'L1'), on(Wc, 'L1'), on(Wc, 'L2'), on(E, 'L2'), on(E, 'L3'), on(5, 'L3')],
                   [on(34, 'L4'), on(Wc, 'L4'), on(Wc, 'L5'), on(E, 'L5'), on(E, 'L6'), on(Wc, 'L6'), on(Wc, 'L7'), on(33, 'L7')]]
        s.side = [[on(22, 'L5'), on(22, 'LA')]]
        return s

    def grid(s, v=2):
        m = s.m; g = m.build()
        for y in range(H):
            for x in range(W):
                if m.kind(x, y) == 'r' and m.h[y][x] == 0: g[y][x] = SCREE
        for x, a, b in s.steps:
            C.stairs(m, x, x + 1, a, b)
            for y in range(a, b + 1): g[y][x], g[y][x + 1] = m.over[x, y], m.over[x + 1, y]
        for x, a, b in s.chains:
            for y in range(a, b + 1): g[y][x] = ('over', g[y][x], ('new', ('chain_top%d' if y == a else 'chain%d') % v))
        for x, y, _ in s.mouths: g[y][x] = MOUTH; g[y - 1][x] = MOUTH_TOP
        s.g = g; return g


# Trainers and finds on the face (x, y on a ledge), each Trainer facing the way you come
TRAINERS = [('hiker', 18, 68, 'W', 'Hiker, on the scree: Lv 51'), ('black_belt', 20, 59, 'E', 'Black Belt: Lv 52'),
            ('camper', 19, 51, 'W', 'Bird Keeper: Lv 52'), ('expert_m', 18, 43, 'E', 'Expert: Lv 53'),
            ('cooltrainer_m', 21, 31, 'E', 'Ace Trainer: Lv 53'), ('crush_girl', 16, 22, 'W', 'Battle Girl, on the narrowest ledge: Lv 54'),
            ('cooltrainer_f', 19, 14, 'E', 'Ace Trainer: Lv 54')]
FINDS = [(20, 18, 'o', 'Rare Candy (the alcove)'), (35, 14, 'o', 'Max Revive (L6, past the steps)'), (36, 43, 'o', 'Full Restore (L3, past the steps)'),
         (4, 59, 'i', 'Max Ether (hidden, L1 past the chain)'), (35, 31, 'i', 'Revive (hidden, L4 past the cave)')]


def reach(c, start):
    """cells you can walk to from start on the face: same height, or up and down steps and chains"""
    m = c.m; lad = set()
    for x, a, b in c.steps: lad |= {(x, y) for y in range(a - 1, b + 2)}
    for x, a, b in c.chains: lad |= {(x, y) for y in range(a - 1, b + 2)}
    ok = lambda x, y: 0 <= x < W and 0 <= y < H and ((x, y) in lad or m.kind(x, y) != 'c')
    seen = {start}; todo = [start]
    while todo:
        x, y = todo.pop()
        for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            n = (x + dx, y + dy)
            if n in seen or not ok(*n): continue
            if m.h[n[1]][n[0]] != m.h[y][x] and not ((x, y) in lad and n in lad and dx == 0): continue
            seen.add(n); todo.append(n)
    return seen


def check(c):
    lo = reach(c, (5, FOOT)); hi = reach(c, c.route[1][0])
    bad = []
    for x, y, to in c.mouths:
        side = lo if (x, y + 1) in lo else hi if (x, y + 1) in hi else None
        if side is None: bad.append(('mouth', to))
    if lo & hi: bad.append('the halves meet on the face')
    for pts in c.route + c.side:
        for p in pts:
            if p not in lo and p not in hi: bad.append(('route', p))
    for _, x, y, *_ in TRAINERS:
        if (x, y) not in lo | hi: bad.append(('trainer', x, y))
    for x, y, _, t in FINDS:
        if (x, y) not in lo | hi: bad.append(('find', t))
    return bad


if __name__ == '__main__':
    import art
    for v in (3,):
        art.make(2)
        c = Cliff().build(); g = c.grid(v)
        print('V%d' % v, 'warnings', c.m.warn[:8], len(c.m.warn), 'reach problems', check(c))
        im = render(g)
        for spr, x, y, face, _ in TRAINERS: person(im, spr, x, y, face=face)
        im.save(os.path.join(OUT, 'trail_cliff_test_v%d.png' % v))
