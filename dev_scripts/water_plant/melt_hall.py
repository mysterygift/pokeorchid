"""The Melt Hall's puzzle, and the proof that nobody can be trapped in it (docs/orchid/water_plant.md, W5).

Nine ledges, three by three. A running heater keeps one pool too hot to swim in, and keeps one curtain of icicles from forming. Shut it, and the pool freezes, so you can slide over it, but the curtain
grows across its passage. Each heater can be shut and started as often as you like. All four start running, and the way to the Spring only counts once all four are off.

usage: .venv/bin/python -B dev_scripts/water_plant/melt_hall.py --search [seconds]    looks for layouts of ways and heaters
       .venv/bin/python -B dev_scripts/water_plant/melt_hall.py --check               proves the hall on its own squares, sliding and all"""
import collections
import itertools
import os
import random
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "..", "tiksi"))
DIRS = ((0, -1), (0, 1), (-1, 0), (1, 0))
LEDGES = [(c, r) for r in range(3) for c in range(3)]
WAYS = [((c, r), (c + 1, r)) for r in range(3) for c in range(2)] + [((c, r), (c, r + 1)) for r in range(2) for c in range(3)]
START, DOOR, ALL = (1, 2), (1, 0), 15


def solve(ways, heaters):
    """ways: {way: 'P0'.. | 'C0'.. | 'open'}, heaters: {ledge: k}. State: where, which are off.
    -> (fewest walks and switches, the order heaters are used in, how many states, whether every state can still win and get back out) or None"""
    near = collections.defaultdict(list)
    for (a, b), k in ways.items():
        near[a].append((b, k)), near[b].append((a, k))

    def nexts(s):
        at, off = s
        for b, k in near[at]:
            if k == "open" or (off >> int(k[1]) & 1) == (k[0] == "P"):
                yield (b, off), None
        if at in heaters:
            yield (at, off ^ 1 << heaters[at]), heaters[at]
    s0, goal = (START, 0), (DOOR, ALL)
    dist, prev, back, q = {s0: 0}, {}, collections.defaultdict(list), collections.deque([s0])
    while q:
        s = q.popleft()
        for t, h in nexts(s):
            back[t].append(s)
            if t not in dist:
                dist[t], prev[t] = dist[s] + 1, (s, h)
                q.append(t)
    if goal not in dist:
        return None

    def all_reach(x):
        seen, st = {x}, [x]
        while st:
            for p in back[st.pop()]:
                if p not in seen:
                    seen.add(p), st.append(p)
        return len(seen) == len(dist)
    order, s = [], goal
    while s in prev:
        s, h = prev[s]
        if h is not None:
            order.append(h)
    early = any((DOOR, o) in dist for o in range(15))                  # can the door be reached with a heater still on?
    return dist[goal], order[::-1], len(dist), all_reach(goal) and all_reach(s0), early


def search(seconds):
    R, best, t = random.Random(), [], time.time()
    while time.time() - t < seconds:
        w = WAYS[:]
        R.shuffle(w)
        ways = dict(zip(w, ["P0", "P1", "P2", "P3", "C0", "C1", "C2", "C3"] + ["open"] * R.choice((0, 1, 1, 2))))
        heaters = {}
        for k in range(4):                                             # a heater stands where you can see both of the things it does
            p, c = [next(x for x, y in ways.items() if y == z + str(k)) for z in "PC"]
            both = [l for l in set(p) & set(c) if l not in (START, DOOR) and l not in heaters]
            if not both:
                break
            heaters[R.choice(both)] = k
        if len(heaters) < 4:
            continue
        r = solve(ways, heaters)
        if r and r[3] and 6 <= len(r[1]) <= 8 and r[0] <= 24 and len(set(r[1])) == 4:   # a puzzle, not a chore: two or so have to be started again
            best.append((len(r[1]), -r[0], r, ways, heaters))
    best = sorted(best, key=lambda b: (b[0] != 8, b[1] * -1, len(b[3])))[:8]
    return best


# ------------------------------------------------------------------ the hall, square by square
PICK = {((0, 0), (1, 0)): "P0", ((0, 1), (0, 2)): "P1", ((1, 0), (2, 0)): "P2", ((1, 0), (1, 1)): "P3", ((0, 0), (0, 1)): "C0", ((0, 1), (1, 1)): "C1", ((2, 0), (2, 1)): "C2", ((1, 1), (2, 1)): "C3",
        ((1, 1), (1, 2)): "open"}
HEATERS = {(0, 0): 0, (0, 1): 1, (2, 0): 2, (1, 1): 3}
LW, LH, GW, GH, OX, OY = 5, 4, 7, 5, 3, 8                            # a ledge, the gaps between ledges, and where the first one is
GALLERY = (482293, 695628)
SEED = {0: 3229, 1: 4548, 2: 2681, 3: 5993}


def corner(c, r):
    return OX + c * (LW + GW), OY + r * (LH + GH)


class Hall:
    items_in_the_way = True                                              # an item ball is a wall until it's picked up, so both are proved

    """floor: ground. pools: {k: squares}. rocks: stones that stop a slide. curtains: {k: square}. stream: the warm stream in front of the way out, which freezes once everything is off"""

    def __init__(s, seeds=None):
        s.w, s.h = OX * 2 + 3 * LW + 2 * GW, OY + 3 * LH + 2 * GH + 3
        s.floor, s.pools, s.rocks, s.curtains, s.heaters = set(), {}, set(), {}, {}
        s.ice, s.all, s.items, s.people = set(), ALL, [], []
        for c, r in LEDGES:
            if (c, r) != (2, 2):
                x, y = corner(c, r)
                s.floor |= {(x + i, y + j) for i in range(LW) for j in range(LH)}
        for (a, b), k in PICK.items():
            (x, y), side = corner(*a), a[1] == b[1]
            if k[0] == "P":
                area = {(x + LW + i, y + j) for i in range(GW) for j in range(LH)} if side else {(x + i, y + LH + j) for i in range(2 if k == "P3" else 0, LW) for j in range(GH)}      # P3 leaves a wall for its heater to stand against
                s.pools[int(k[1])] = area
            elif k == "open":
                s.floor |= {(x + i, y + LH + j) for i in (1, 2, 3) for j in range(GH)}
            elif side:
                s.floor |= {(x + LW + i, y + 2) for i in range(GW)}
                s.curtains[int(k[1])] = (x + LW + 3, y + 2)
            else:
                s.floor |= {(x + 2, y + LH + j) for j in range(GH)}
                s.curtains[int(k[1])] = (x + 2, y + LH + 3)
        for (c, r), k in HEATERS.items():                              # two squares wide, against the ledge's back wall where there is one
            x, y = corner(c, r)
            s.heaters[k] = {0: (x, y), 1: (x, y), 2: (x + 3, y), 3: (x, y)}[k]
            s.floor -= {(s.heaters[k][0] + i, s.heaters[k][1]) for i in (0, 1)}
        x, y = corner(1, 0)
        s.stream = {(x + i, y - 2 + j) for i in range(LW) for j in (0, 1)}
        s.floor |= {(x + i, y - 3) for i in range(LW)} | {(x + i, y - 4) for i in range(LW)}
        s.door, s.mat = (x + 2, y - 5), (corner(1, 2)[0] + 2, corner(1, 2)[1] + LH - 1)
        s.items = [(corner(0, 2)[0] + 1, corner(0, 2)[1] + 2)]
        a, b = corner(1, 1), corner(2, 1)
        s.people = [("team_aqua/aqua_member_m", a[0] + 3, a[1] + 1, "left"), ("team_aqua/aqua_member_f", b[0] + 3, b[1] + 1, "left")]           # they stand still, so the proof counts them as walls
        for k, sd in (seeds or SEED).items():
            s.rocks |= stones(s.pools[k], sd, k)
        s.start, s.goal = s.mat, (s.door[0], s.door[1] + 1)

    def kind(s, p, off):
        """floor, ice or None, with the heaters in `off` (bits) shut"""
        if p in s.rocks or any(p == (x, y) for _, x, y, _ in s.people) or p in s.items and s.items_in_the_way:
            return None
        for k, c in s.curtains.items():
            if p == c:
                return None if off >> k & 1 else "floor"
        if p in s.floor:
            return "floor"
        for k, c in s.pools.items():
            if p in c:
                return "ice" if off >> k & 1 else None
        if p in s.ice:
            return "ice"
        if p in s.stream:
            return "ice" if off == s.all else None
        return None

    def step(s, at, d, off):
        x, y = at
        first = True
        while True:
            p = (x + d[0], y + d[1])
            k = s.kind(p, off)
            if k == "floor":
                return p
            if k is None:
                return None if first else (x, y)
            (x, y), first = p, False

    def switches(s, at):
        """a heater is worked from the square in front of either half"""
        for k, (x, y) in s.heaters.items():
            if at in ((x, y + 1), (x + 1, y + 1)):
                yield k

    def prove(s):
        s0 = (s.start, 0)
        dist, prev, back, q = {s0: 0}, {}, collections.defaultdict(list), collections.deque([s0])
        while q:
            st = q.popleft()
            at, off = st
            for d in DIRS:
                p = s.step(at, d, off)
                if p is not None:
                    back[p, off].append(st)
                    if (p, off) not in dist:
                        dist[p, off], prev[p, off] = dist[st] + 1, (st, None)
                        q.append((p, off))
            for k in s.switches(at):
                n = (at, off ^ 1 << k)
                back[n].append(st)
                if n not in dist:
                    dist[n], prev[n] = dist[st] + 1, (st, k)
                    q.append(n)

        def all_reach(x):
            seen, todo = {x}, [x]
            while todo:
                for p in back[todo.pop()]:
                    if p not in seen:
                        seen.add(p), todo.append(p)
            return len(seen) == len(dist)
        goal = (s.goal, s.all)
        if goal not in dist:
            return None
        path, st = [], goal
        while st in prev:
            path.append((st, prev[st][1]))
            st = prev[st][0]
        path = path[::-1]
        return dict(moves=dist[goal], states=len(dist), win=all_reach(goal), out=all_reach(s0), path=path, order=[k for _, k in path if k is not None],
                    early=any(a == s.goal and o != s.all for a, o in dist), item=all(any(abs(a[0] - i) + abs(a[1] - j) == 1 for a, _ in dist) for i, j in s.items))


class Galleries(Hall):
    """Sliding ice first, then one heater. It keeps the second sheet melted and an alcove open, so it teaches the Melt Hall's rule with nothing to lose: you can always start it again"""
    W0, W1, N = (13, 8, 13), (13, 6, 8), 1                                # the two sheets: width, height, stones

    def __init__(s, seeds=(0, 0)):
        s.w, s.h, s.all = 27, 33, 1
        s.floor, s.pools, s.rocks, s.curtains, s.heaters, s.stream = set(), {}, set(), {}, {}, set()
        (w, h, n), (a, b, k) = s.W0, s.W1
        x0, y0 = 5, 7
        s.sheets = [{(x0 + i, y0 + b + 4 + j) for i in range(w) for j in range(h)}, {(x0 + i, y0 + j) for i in range(a) for j in range(b)}]
        R = random.Random(seeds[0])
        s.rocks |= set(R.sample(sorted(s.sheets[0]), n))
        R = random.Random(seeds[1])
        s.rocks |= set(R.sample(sorted(s.sheets[1]), k))
        s.ice, s.pools = s.sheets[0], {0: s.sheets[1]}
        mid, low = y0 + b, y0 + b + 4 + h
        s.floor |= {(x, y) for x in range(x0, x0 + a) for y in range(mid, mid + 4)}
        s.floor |= {(x, mid + 2) for x in range(x0 + a, x0 + a + 3)} | {(x, y) for x in (x0 + a + 3, x0 + a + 4, x0 + a + 5) for y in range(mid + 1, mid + 4)}
        s.curtains = {0: (x0 + a + 1, mid + 2)}
        s.heaters = {0: (x0 + a - 3, mid + 1)}
        s.floor -= {(x0 + a - 3, mid + 1), (x0 + a - 2, mid + 1)}
        s.floor |= {(x, y) for x in range(x0 + 4, x0 + 9) for y in range(low, low + 3)} | {(x, y) for x in range(x0 + 4, x0 + 9) for y in (5, 6)}
        s.door, s.mat = (x0 + 6, 4), (x0 + 6, low + 2)
        s.start, s.goal = s.mat, (x0 + 6, 5)
        s.items = [(x0 + a + 5, mid + 1), (x0, mid + 1)]
        s.people = [("team_aqua/aqua_member_m", x0 + 3, mid + 2, "down"), ("team_aqua/aqua_member_f", x0 + 8, 5, "left")]
        for x in range(x0 + 4, x0 + 9):                                   # one way on to each sheet at the narrow ledges, so nobody walks round
            for y in (y0, low - 1):
                if x != x0 + 6:
                    s.rocks.discard((x, y))
        s.rocks -= {(x0 + 6, low - 1), (x0 + 6, y0)}


def pick_gallery(seconds=40):
    t, best = time.time(), (0,)
    n = 0
    while time.time() - t < seconds:
        n += 1
        sd = random.randrange(10 ** 6), random.randrange(10 ** 6)
        g = Galleries(sd)
        r = g.prove()
        if r and r["win"] and r["out"] and r["item"]:
            slides = sum(1 for (a, o), k in r["path"] if k is None and g.kind(a, o) == "ice")
            best = max(best, (slides, -r["moves"], sd))
    print(n, best)


def stones(area, seed, k):
    if not seed:
        return set()
    R = random.Random(seed * 10 + k)
    return set(R.sample(sorted(area), {0: 5, 1: 6, 2: 5, 3: 3}[k]))


def crossing(area, rocks, side):
    """the fewest slides over a pool from any square of one side to any square of the other, both ways, and whether you can always get off it"""
    xs, ys = [x for x, _ in area], [y for _, y in area]
    if side:
        a, b = [{(x, y) for y in set(ys)} for x in (min(xs) - 1, max(xs) + 1)]
    else:
        a, b = [{(x, y) for x in set(xs)} for y in (min(ys) - 1, max(ys) + 1)]
    out = []
    for p, q in ((a, b), (b, a)):
        seen, todo, won = {c: 0 for c in p}, collections.deque(p), None
        while todo:
            c = todo.popleft()
            for d in DIRS:
                (x, y), first = c, True
                while True:
                    n = (x + d[0], y + d[1])
                    if n in a | b:
                        stop = n
                        break
                    if n not in area or n in rocks:
                        stop = None if first else (x, y)
                        break
                    (x, y), first = n, False
                if stop is not None and stop not in seen:
                    seen[stop] = seen[c] + 1
                    if stop in q and won is None:
                        won = seen[stop]
                    if stop not in q:
                        todo.append(stop)
        out.append((won, len([c for c in seen if c in area])))
    return out


def pick_stones():
    """the pool seeds that take the most slides to cross"""
    h, o = Hall({}), {}
    for k, area in h.pools.items():
        best = (0,)
        for seed in range(1, 6000):
            r = stones(area, seed, k)
            (m, i), (n, j) = crossing(area, r, k in (0, 2))
            if m and n:
                best = max(best, (min(m, n, 4), -abs(m - n), min(i, j), seed))
        o[k] = best
    return o


if __name__ == "__main__":
    if sys.argv[1:2] == ["--search"]:
        for b in search(float(sys.argv[2]) if len(sys.argv) > 2 else 20):
            print(b[2]), print("  ", b[3]), print("  ", b[4])
    elif sys.argv[1:2] == ["--stones"]:
        print(pick_stones())
    elif sys.argv[1:2] == ["--gallery"]:
        pick_gallery()
    else:
        for name, h in (("The Galleries", Galleries(GALLERY)), ("The Melt Hall", Hall())):
            print(name, h.w, "x", h.h)
            for y in range(h.h):
                print("".join("H" if any((x, y) in ((a, b), (a + 1, b)) for a, b in h.heaters.values()) else "o" if (x, y) in h.rocks else str([k for k, c in h.curtains.items() if c == (x, y)][0])
                              if (x, y) in h.curtains.values() else "i" if (x, y) in h.items else "g" if any((x, y) == (a, b) for _, a, b, _ in h.people) else "." if (x, y) in h.floor
                              else "~" if any((x, y) in c for c in h.pools.values()) else "-" if (x, y) in h.ice else "=" if (x, y) in h.stream else " " for x in range(h.w)))
            for way in (True, False):
                Hall.items_in_the_way = way
                r = h.prove()
                print("items there:" if way else "items taken:", {k: v for k, v in r.items() if k != "path"} if r else "CAN'T BE SOLVED")
                assert r and r["win"] and r["out"] and not r["early"] and r["item"]
        print("proved: from every position that can be reached, both rooms can still be solved, and the way back out can be reached")
