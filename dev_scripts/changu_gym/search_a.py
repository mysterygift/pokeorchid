"""Option A: look for a hard but fair arrangement of doors, stairs, lift rights and pass desks.

A floor is six rooms, 0 1 2 over 3 4 5. Rooms side by side may be joined by a gap, rooms one above the other by a security door.
Prints the best few; the one picked is written out by hand in plans.py and checked again there cell by cell.
"""
import math
import random
import sys
from collections import deque

COLOURS = "BYRG"
GOAL = "D"


def solve(net, full=False):
    """net: gaps {(f,a,b)}, doors {(f,upper): colour}, stairs [((f,r),(f2,r2))], lift {f: room}, rights {pass: floors},
    desks [(f,r)], start 'V' + passes on desks in order"""
    adj = {}
    for f, a, b in net["gaps"]:
        adj.setdefault((f, a), []).append(((f, b), None))
        adj.setdefault((f, b), []).append(((f, a), None))
    for (f, a), c in net["doors"].items():
        adj.setdefault((f, a), []).append(((f, a + 3), c))
        adj.setdefault((f, a + 3), []).append(((f, a), c))
    for a, b in net["stairs"]:
        adj.setdefault(a, []).append((b, None))
        adj.setdefault(b, []).append((a, None))
    liftroom = {(f, r) for f, r in net["lift"].items()}
    desk = {d: i for i, d in enumerate(net["desks"])}
    start = ((1, 0), "V", tuple(net["on"]))
    best = {start: 0}
    prev = {start: None}
    q = deque([start])
    edges = {}
    end = None
    while q:                                           # every move costs 0, a swap 1
        s = q.popleft()
        room, held, on = s
        nxt = []
        if room == (5, 0):
            if end is None or best[s] < best[end]:
                end = s
            edges[s] = []
            continue
        for r, c in adj.get(room, ()):
            if c is None or c == held:
                nxt.append(((r, held, on), 0))
        if room in liftroom or room == (1, 0):
            for f in net["rights"][held]:
                r = (5, 0) if f == 5 else (f, net["lift"][f])
                if r != room:
                    nxt.append(((r, held, on), 0))
            if room != (1, 0):
                nxt.append((((1, 0), held, on), 0))
        if room in desk:
            i = desk[room]
            nxt.append(((room, on[i], on[:i] + (held,) + on[i + 1:]), 1))
        edges[s] = [n for n, _ in nxt]
        for n, w in nxt:
            if n not in best or best[s] + w < best[n]:
                best[n] = best[s] + w
                prev[n] = s, w
                (q.append if w else q.appendleft)(n)
    if end is None:
        return None
    path = [end]
    while prev[path[-1]]:
        path.append(prev[path[-1]][0])
    path.reverse()
    if not full:
        return best[end], path, best
    back = {}
    for s, ns in edges.items():
        for n in ns:
            back.setdefault(n, []).append(s)
    ok, q = {s for s in best if s[0] == (5, 0)}, deque(s for s in best if s[0] == (5, 0))
    while q:
        for p in back.get(q.popleft(), ()):
            if p not in ok:
                ok.add(p)
                q.append(p)
    return best[end], path, best, set(best) - ok


def rand(rng):
    gaps, doors = set(), {}
    for f in (2, 3, 4):
        for a, b in ((0, 1), (1, 2), (3, 4), (4, 5)):
            if rng.random() < .42:
                gaps.add((f, a, b))
        for a in (0, 1, 2):
            if rng.random() < .85:
                doors[f, a] = rng.choice(COLOURS)
    lift = {f: rng.randrange(3) for f in (2, 3, 4)}
    up = {}
    stairs = []
    for f in (2, 3):
        a = rng.choice([r for r in range(3) if r != lift[f] and (f != 3 or r != up.get(3))])
        b = rng.choice([r for r in range(3) if r != lift[f + 1]])
        up[f + 1] = b
        stairs.append(((f, a), (f + 1, b)))
    rights = {"V": (2,), "D": (5,)}
    for c in COLOURS:
        rights[c] = (rng.choice((2, 3, 4)),)
    rooms = [(f, r) for f in (2, 3, 4) for r in range(6)]
    desks = rng.sample(rooms, 5)
    on = list(COLOURS + GOAL)
    rng.shuffle(on)
    return dict(gaps=gaps, doors=doors, lift=lift, stairs=stairs, rights=rights, desks=desks, on=on)


def score(net, r):
    n, path, best = r
    used = {}
    rooms = [p[0] for p in path]
    for a, b in zip(rooms, rooms[1:]):
        if a[0] == b[0] and abs(a[1] - b[1]) == 3:
            used[a[0], min(a[1], b[1])] = 1
    colours = {net["doors"][k] for k in used}
    lifts = sum(1 for a, b in zip(rooms, rooms[1:]) if a[0] != b[0])
    return len(colours) == 4, n * 40 + len(used) * 4 + len(set(rooms)) * 2 - len(net["doors"]) - lifts


def mutate(net, rng):
    n = {k: (set(v) if isinstance(v, set) else dict(v) if isinstance(v, dict) else list(v)) for k, v in net.items()}
    other = rand(rng)
    for _ in range(rng.choice((1, 1, 2, 3))):
        k = rng.choice(("gap", "door", "door", "stairs", "lift", "rights", "desk", "on"))
        if k == "gap":
            f, (a, b) = rng.choice((2, 3, 4)), rng.choice(((0, 1), (1, 2), (3, 4), (4, 5)))
            n["gaps"] ^= {(f, a, b)}
        elif k == "door":
            d = rng.choice((2, 3, 4)), rng.randrange(3)
            if rng.random() < .25:
                n["doors"].pop(d, None)
            else:
                n["doors"][d] = rng.choice(COLOURS)
        elif k in ("stairs", "lift"):
            n["stairs"], n["lift"] = other["stairs"], other["lift"]
        elif k == "rights":
            c = rng.choice(COLOURS)
            n["rights"][c] = tuple(sorted(rng.sample((2, 3, 4), rng.choice((1, 2)))))
        elif k == "desk":
            rooms = [(f, r) for f in (2, 3, 4) for r in range(6) if (f, r) not in n["desks"]]
            n["desks"][rng.randrange(5)] = rng.choice(rooms)
        else:
            i, j = rng.sample(range(5), 2)
            n["on"][i], n["on"][j] = n["on"][j], n["on"][i]
    return n


def value(net):
    r = solve(net)
    if not r:
        return -99, r
    ok, sc = score(net, r)
    n = r[0]
    floors = {d[0] for d in net["desks"]}
    return sc + min(len(r[2]), 600) // 30 - (0 if ok else 25) - 60 * max(0, n - LIMIT) - 8 * (3 - len(floors)), r


LIMIT = 7                                              # swaps: more than this is a chore, not a puzzle

if __name__ == "__main__":
    rng = random.Random(int(sys.argv[1]) if len(sys.argv) > 1 else 7)
    top = []
    for restart in range(int(sys.argv[2]) if len(sys.argv) > 2 else 6):
        net = rand(rng)
        v, r = value(net)
        keep = v, net, r
        for i in range(5000):
            m = mutate(net, rng)
            w, q = value(m)
            if w >= v or rng.random() < math.exp((w - v) / (14 * (1 - i / 5000) + .5)):
                net, v, r = m, w, q
                if v > keep[0] and not solve(net, True)[3]:
                    keep = v, net, r
        v, net, r = keep
        if not r:
            continue
        full = solve(net, True)
        print("value", v, "swaps", r[0], "states", len(r[2]), "stuck", len(full[3]), "all four colours", score(net, r)[0])
        print({k: (sorted(v) if isinstance(v, set) else v) for k, v in net.items()})
        print(" ".join("%d%s%s" % (p[0][0], "abcdef"[p[0][1]], p[1]) for p in r[1]), flush=True)
