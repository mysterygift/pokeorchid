"""Corral City Gym, option B round 2: the same idea (read the maze through the glass, swim it in the dark), a harder layout.

Round 1 was three galleries in a row with one tunnel between each. Here the glass is split into closed rooms, most with two pools,
and the sea floor is six tunnels that never meet: the only way from one to the next is to come up in a room and dive at its
other pool. The right order crosses the Gym from side to side and doubles back down once. Some tunnels have loops, so
you can swim in a circle. One pool in the lobby leads to a prize and nowhere else.

    python3 dev_scripts/corral_gym/plan_b2.py        prints every check; exits 1 if one fails
"""
import heapq
import random
import sys

import plans
from plans import DIRS, FACE, Plan, carve, parked, say

W, H = 33, 44
COLS, ROWS = range(2, 30, 3), range(9, 40, 3)
ROOMS = {"L": (2, 33, 19, 39), "X": (24, 33, 30, 37), "W2": (2, 21, 10, 30), "E2": (15, 21, 30, 30),
         "W3": (2, 9, 14, 18), "E3": (19, 9, 30, 18), "M": (2, 2, 30, 6)}
NETS = [("L", "E2"), ("E2", "W3"), ("W3", "W2"), ("W2", "E3"), ("E3", "M"), ("L", "X")]   # five to swim in order, one to the prize
PRIZE = (29, 33)                                                  # an item ball in the room the sixth tunnel leads to
SEED = 92276                                                      # best of 150,000 with every fork on the way readable from above
VIEW = (7, 4, 5)                                                  # cells the screen shows to each side, above and below you


def spots(room):
    x0, y0, x1, y1 = ROOMS[room]
    return [(x, 6) for x in COLS if 5 <= x <= 23] if room == "M" else \
        [(x, y) for x in COLS for y in ROWS if x0 <= x and x + 3 <= x1 and y0 < y <= y1]


def water(room, x, y):
    x0, y0, x1, y1 = ROOMS[room]
    return max(x0, x - 1), y - 1, min(x1, x + 4), y


def join(rng, free, a, b):
    """a winding way over free nodes from pool a to pool b (random costs, so seldom the straight one)"""
    cost = {}
    q, prev = [(0, a)], {a: None}
    dist = {a: 0}
    while q:
        d, n = heapq.heappop(q)
        if n == b:
            out = [n]
            while prev[out[-1]]:
                out.append(prev[out[-1]])
            return out[::-1]
        if d > dist[n]:
            continue
        for i, j in DIRS:
            m = (n[0] + 3 * i, n[1] + 3 * j)
            if m in free or m == b:
                c = d + cost.setdefault(m, rng.random() ** 2 * 9 + .5)
                if c < dist.get(m, 1e9):
                    dist[m], prev[m] = c, n
                    heapq.heappush(q, (c, m))
    return None


def layout(rng):
    """-> pools per tunnel and links per tunnel, or None"""
    boxes, spot = {}, {}
    for k, pair in enumerate(NETS):
        for r in pair:
            for x, y in rng.sample(spots(r), len(spots(r))):
                x0, y0, x1, y1 = water(r, x, y)
                if all(x0 > u1 + 2 or u0 > x1 + 2 or y0 > v1 + 2 or v0 > y1 + 2 for u0, v0, u1, v1 in boxes.get(r, [])):
                    break
            else:
                return None
            boxes.setdefault(r, []).append((x0, y0, x1, y1))
            spot[k, r] = (x, y)
    pools = [[spot[k, r] for r in pair] for k, pair in enumerate(NETS)]
    taken = {n for pr in pools for x, y in pr for n in ((x, y), (x + 3, y))}
    if len(taken) < 4 * len(NETS):
        return None
    for _ in range(12):
        free, ways = {(x, y) for x in COLS for y in ROWS} - taken, {}
        for k in rng.sample(range(len(NETS)), len(NETS)):
            a, b = pools[k]
            b = (b[0] + rng.choice((0, 3)), b[1])
            ways[k] = join(rng, free | {b}, (a[0] + rng.choice((0, 3)), a[1]), b)
            if not ways[k]:
                break
            free -= set(ways[k])
        if len(ways) == len(NETS) and all(ways.values()):
            break
    else:
        return None
    for _ in range(400):                                          # bend the short ones through free nodes
        k = min(ways, key=lambda k: len(ways[k]) + rng.random() * 5)
        if len(ways[k]) > 12:
            continue
        i = rng.randrange(len(ways[k]) - 1)
        a, b = ways[k][i:i + 2]
        dx, dy = b[0] - a[0], b[1] - a[1]
        g = rng.choice((1, -1))
        u, v = (a[0] + g * dy, a[1] + g * dx), (b[0] + g * dy, b[1] + g * dx)
        if u in free and v in free:
            ways[k][i + 1:i + 1] = [u, v]
            free -= {u, v}
    links, own = [[] for _ in NETS], {}
    for k, pr in enumerate(pools):
        for x, y in pr:
            links[k].append(((x, y), (x + 3, y)))
            own[(x, y)] = own[(x + 3, y)] = k
        links[k] += list(zip(ways[k], ways[k][1:]))
        own.update({n: k for n in ways[k]})
    edge = True
    while free and edge:                                          # the rest becomes wrong turnings, off whichever tunnel has fewest
        edge = [(n, m) for n in own for i, j in DIRS for m in [(n[0] + 3 * i, n[1] + 3 * j)] if m in free and n[1] != 6]
        if edge:
            size = {k: sum(1 for v in own.values() if v == k) for k in range(len(NETS))}
            n, m = min(edge, key=lambda e: size[own[e[0]]] * .5 + rng.random() * 9)
            links[own[n]].append((n, m))
            own[m] = own[n]
            free.discard(m)
    have = {frozenset(l) for ls in links for l in ls}
    for n in sorted(own):                                         # loops
        for m in ((n[0] + 3, n[1]), (n[0], n[1] + 3)):
            if own.get(m) == own[n] and frozenset((n, m)) not in have and n[1] != 6 and rng.random() < .13:
                links[own[n]].append((n, m))
    return pools, links


def build(seed):
    got = layout(random.Random(seed))
    if not got:
        return None
    p = Plan(W, H)
    p.seed, (p.pairs, links) = seed, got
    for ls in links:
        for a, b in ls:
            carve(p, a, b)
    for name, (x0, y0, x1, y1) in ROOMS.items():
        p.box(p.top, x0, y0, x1, y1, "f" if name == "M" else "g")
    p.box(p.top, 2, 40, 30, 43, "f")
    for (a, b), pr in zip(NETS, p.pairs):
        for r, (x, y) in zip((a, b), pr):
            p.box(p.top, *water(r, x, y), "w")
    for pr in p.pairs:
        for x, y in pr:
            p.patch(x, y, x + 3, y)
    p.start, p.marina = (0, 16, 43), (0, 16, 4)
    return p


def open_(p, x, y):
    return sum(p.s(x + i, y + j) != "#" for i, j in DIRS)


def seen_from(p, cells):
    """sea floor cells you can read through glass from these surface cells"""
    out = set()
    for _, x, y in cells:
        for j in range(-VIEW[1], VIEW[2] + 1):
            for i in range(-VIEW[0], VIEW[0] + 1):
                if p.t(x + i, y + j) == "g":
                    out.add((x + i, y + j))
    return out


def room_cells(p, at):
    """the surface you can get about on without diving"""
    return [c for c in p.reach(at, {(1, x, y) for x in range(p.w) for y in range(p.h)})]


def study(p):
    r = p.route(p.start, p.marina)
    if not r:
        return None
    p.full = r
    p.legs = []
    for c in r:
        if c[0] == 1:
            if not p.legs or not last:
                p.legs.append([])
            p.legs[-1].append(c[1:])
        last = c[0] == 1
    if len(p.legs) != 5:
        return None
    p.lens = [len(l) for l in p.legs]
    p.onway = {c for l in p.legs for c in l}
    p.dead = [(x, y) for y in range(p.h) for x in range(p.w) if p.s(x, y) == "." and open_(p, x, y) == 1]
    p.forks = [[c for c in l if p.s(*c) == "." and open_(p, *c) > 2] for l in p.legs]
    p.turns = sum((b[0] - a[0], b[1] - a[1]) != (c[0] - b[0], c[1] - b[1]) for l in p.legs for a, b, c in zip(l, l[1:], l[2:]))
    read, p.blind = set(), []                                     # forks you'd meet without having been able to see them first
    for l, f in zip(p.legs, p.forks):
        read |= seen_from(p, room_cells(p, (0, *l[0])))
        p.blind += [c for c in f if c not in read]
    return p


def score(p):
    n, f = p.lens, [len(f) for f in p.forks]
    if not (12 <= n[0] <= 34 and all(16 <= k <= 50 for k in n[1:]) and sum(n) <= 200 and min(f) >= 2) or p.blind or p.check_art():
        return None
    return sum(f) * 2 + p.turns + len(p.dead) * 1.5


def station(p):
    """divers in the wrong turnings: each sees no farther than the first fork and never the right way"""
    can = []
    for x, y in p.dead:
        if (x, y) in p.onway or p.t(x, y) != "g":                # his shadow has to show through the glass
            continue
        for face, (i, j) in FACE.items():
            n = 0
            while n < 4:
                c = (x + i * (n + 1), y + j * (n + 1))
                if p.s(*c) != "." or c in p.onway:
                    break
                n += 1
                if open_(p, *c) > 2:
                    break
            if n >= 2:
                can.append((x, y, face, n))
    net = {}
    for k, pr in enumerate(p.pairs):
        for c in p.reach((1, *pr[0]), {(0, *pr[0])} | {(0, x, y) for x in range(p.w) for y in range(p.h)}):
            net[c[1:]] = k
    p.net = net
    p.divers = []
    for k, want in enumerate((1, 1, 1, 2, 1, 1)):
        for d in sorted((d for d in can if net[d[:2]] == k), key=lambda d: -d[3]):
            solid = {(1, *e[:2]) for e in p.divers} | {(1, *d[:2])}
            if want and all(abs(d[0] - t[0]) + abs(d[1] - t[1]) > 5 for t in p.divers) and parked(p, d, solid, [[p.start], [p.marina]]):
                p.divers.append(d)
                want -= 1


def plan(seed=SEED):
    p = study(build(seed))
    station(p)
    return p


def search(n=150000):
    """every layout that passes, best first. Takes minutes: the winner is kept in SEED"""
    got = [(score(p), s) for s in range(n) for p in [build(s)] if p and study(p) and score(p)]
    return sorted(got, reverse=True)


def notes(p):
    return ["Follow the numbers: dive at pool 1 in the lobby, come up at pool 1 in Room 1, cross to pool 2, and so on. Coloured lines on the sea "
            "floor are the right way through each tunnel. P leads only to the prize.",
            "Room 1 is east, Room 2 is up in the west, Room 3 is back down, and Room 4 is across in the east again: tunnel 4 runs right under Room 1. "
            "Some tunnels loop back on themselves, so you can swim in a circle if you lose your place.",
            "Yellow squares: what the divers see. All %d wait in wrong turnings and show as shadows through the glass. Every fork on the right way can be "
            "read from a room you have already stood in." % len(p.divers)]


def check(p):
    print("B2  Through the glass, round 2   (seed %d)" % p.seed)
    solid = {(1, d[0], d[1]) for d in p.divers}
    view = set().union(*(set(p.sight(d)) for d in p.divers))
    seen = p.reach(p.start, solid)
    say(p.marina in seen, "Marina can be reached")
    say(all(p.start in p.reach(q, solid) for q in list(seen)[::31]), "the door can be reached from anywhere")
    say(p.marina not in room_cells(p, p.start), "without diving she can't")
    for k, (a, b) in enumerate(NETS[:5]):
        x, y = p.pairs[k][0]
        shut = {(lay, x + i, y) for i in range(4) for lay in (0, 1)}     # its pool closed, above and below
        say(p.marina not in p.reach(p.start, solid | shut), "tunnel %d (%s to %s) can't be skipped" % (k + 1, a, b))
    say(len({frozenset(c for c, n in p.net.items() if n == k) for k in range(6)}) == 6 and
        all(p.net[p.pairs[k][0]] == p.net[p.pairs[k][1]] == k for k in range(6)), "the six tunnels never meet")
    p.full = p.route(p.start, p.marina, solid | view)
    say(bool(p.full) and len(p.full) == len(p.route(p.start, p.marina)), "the right way meets no diver (%d wait in wrong turnings)" % len(p.divers))
    say(all(parked(p, d, solid, [[p.start], [p.marina]]) for d in p.divers), "no beaten diver is ever left standing in the way")
    say(all(p.t(d[0], d[1]) == "g" for d in p.divers), "every diver's shadow shows through the glass")
    say(not p.blind, "every fork on the right way can be read through glass before you dive")
    say(not p.check_art(), "walls and dive water fit the tileset")
    say((W + 15) * (H + 14) <= 0x2800, "the map fits the engine's map buffer")
    print("  strokes %s = %d; forks on the way %s; turns %d; dead ends %d" % (p.lens, sum(p.lens), [len(f) for f in p.forks], p.turns, len(p.dead)))


if __name__ == "__main__":
    p = plan(seed=int(sys.argv[1]) if len(sys.argv) > 1 else SEED)
    check(p)
    for y in range(H):
        print("".join(p.top[y]), "".join(p.sea[y]))
    sys.exit(bool(plans.FAILS))
