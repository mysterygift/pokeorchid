"""Option A, "One pass at a time": the arrangement search_a.py found, laid out in cells and solved again on the real floor.
You wear one pass. A pass desk swaps the pass it holds for yours. Doors of your colour stand open, all others are shut."""
from collections import deque

import kit
import search_a
from plans import DIRS, exits, walk

NET = {
    "gaps": {(2, 0, 1), (2, 1, 2), (2, 3, 4), (2, 4, 5), (3, 0, 1), (3, 1, 2), (3, 3, 4), (3, 4, 5), (4, 1, 2), (4, 3, 4), (4, 4, 5)},
    "doors": {(4, 1): "Y", (4, 0): "R", (2, 0): "B", (2, 2): "G", (3, 0): "Y", (3, 2): "G", (2, 1): "R", (3, 1): "R"},
    "lift": {2: 1, 3: 2, 4: 0}, "stairs": [((2, 2), (3, 1)), ((3, 0), (4, 2))],
    "rights": {"V": (2,), "B": (2,), "Y": (2,), "R": (2, 4), "G": (2, 3), "D": (5,)},
    "desks": [(2, 4), (4, 0), (3, 5), (2, 0), (4, 5)], "on": ["G", "D", "Y", "B", "R"]}
COL = {"B": "blue", "Y": "yellow", "R": "red", "G": "green", "V": "white", "D": "gold"}
RX, RY = (1, 10, 19), (2, 9)

DECOR = {                                              # room: furniture, offsets from the room's top left floor cell
    (2, 1): "plant | carpet, wall 0,-1; hall window 5,-2", (2, 2): "plant | carpet, wall 0,-1; hall window 1,-2; sofa | carpet 0,2",
    (2, 3): "filing cabinet | wall 0,-1; filing cabinet | wall 1,-1; console l 0,2; console map 1,2; console r 2,2; chair up 1,4; plant | carpet 6,0",
    (2, 5): "strip board 5,-2; console l 4,1; console list 5,1; console r 6,1; chair up 5,3; bookshelf 0,1",
    (3, 0): "hall window 0,-2; hall window 6,-2; rack a 0,0; rack b 1,0; plant | carpet 6,0",
    (3, 1): "clocks 0,-2; front desk | carpet 0,1; chair down 1,0; water cooler | wall 6,-1",
    (3, 2): "strip board 0,-2; plant | carpet 0,0; sofa | carpet 4,2",
    (3, 3): "bookshelf | wall 0,-1; front desk | carpet 4,1; chair down 5,0; filing cabinet 0,2",
    (3, 4): "rack a | wall 0,-1; rack b | wall 1,-1; rack a | wall 6,-1; console l 1,2; console radar 2,2; console r 3,2; chair up 2,4",
    (4, 1): "wall screen 0,-2; console l 4,0; console map 5,0; console r 6,0; chair up 5,2; plant | carpet 0,0",
    (4, 2): "bookshelf | wall 0,-1; hall window 6,-2; sofa | carpet 0,2; plant | carpet 6,0",
    (4, 3): "radar table 0,1; filing cabinet | wall 5,-1; filing cabinet | wall 6,-1",
    (4, 4): "front desk | carpet 4,1; chair down 5,0; plant | carpet 0,0; water cooler | wall 6,-1",
    (2, 0): "hall window 0,-2; strip board 1,-2; bin 0,0", (2, 4): "bookshelf | wall 0,-1; plant | carpet 0,1", (3, 5): "plant | carpet 0,1; hall window 0,-2",
    (4, 0): "plant | carpet 0,0; hall window 0,-2", (4, 5): "bookshelf | wall 0,-1; bin 0,2"}
CLERKS = {(2, 0): "link_receptionist", (2, 4): "teala", (3, 5): "woman_5", (4, 5): "mart_employee", (4, 0): "woman_4"}
TRAINERS = [(2, "recruit", 14, 12, "left", 4), (2, "executive", 20, 12, "right", 4), (3, "maniac", 25, 6, "left", 4),
            (3, "influencer", 6, 13, "up", 3), (4, "executive", 24, 5, "left", 4), (4, "gentleman", 11, 12, "right", 5)]


def at(room):
    return RX[room % 3], RY[room // 3]


def floors():
    out = {}
    for f in (2, 3, 4):
        rects = [(x, y, x + 6, y + 4) for y in RY for x in RX]
        for g, a, b in NET["gaps"]:
            if g == f:
                x, y = at(a)
                rects.append((x + 7, y + 3, x + 8, y + 4))
        fl = kit.Floor(27, 15, rects, "carpet", "%dF" % f)
        fl.desk = {}
        doors = []
        x, _ = at(NET["lift"][f])
        fl.put("lift, shut", x + 2, 0)
        fl.lift = (x + 3, 1)
        doors.append(fl.lift)
        fl.stairs = {}
        for (a, b) in NET["stairs"]:
            for here, there, name in ((a, b, "stairs up"), (b, a, "stairs down")):
                if here[0] == f:
                    x, _ = at(here[1])
                    fl.put(name, x + 2, 0)
                    X, _ = at(there[1])
                    fl.stairs[x + 3, 1] = (there[0], (X + 3, 2))
                    doors.append((x + 3, 1))
        for (g, a), c in NET["doors"].items():
            if g == f:
                fl.door(at(a)[0] + 2, 7, COL[c])
        exits(fl, *doors)
        for (g, r), things in DECOR.items():
            if g == f:
                x, y = at(r)
                for t in things.split(";"):
                    name, p = t.strip().rsplit(" ", 1)
                    i, j = map(int, p.split(","))
                    fl.put(name, x + i, y + j)
        fl.people = []
        for k, (g, r) in enumerate(NET["desks"]):
            if g == f:
                x, y = at(r)
                fl.put("front desk | carpet", x + 4, y + 1).put("chair down", x + 5, y)
                fl.solid.add((x + 5, y))
                fl.desk[k] = [(x + i, y + 3) for i in (4, 5, 6)]
                fl.over.append((kit.badge(COL[NET["on"][k]]), (x + 4) * 16 + 6, (y + 1) * 16 + 4, False))
                fl.people.append((CLERKS[g, r], x + 5, y, "down"))
        fl.trainers = [t[1:] for t in TRAINERS if t[0] == f]
        fl.people += [t[:4] for t in fl.trainers]
        for t in fl.trainers:
            assert fl.walkable((t[1], t[2])), t
            fl.solid.add((t[1], t[2]))
        out[f] = fl
    return out


def solve(fs):
    """every position x pass worn x what lies on the desks. Returns the fewest-steps route, states seen, states with no way on"""
    start = (1, (0, 0), "V", tuple(NET["on"]))
    prev, q, edges, end = {start: None}, deque([start]), {}, None
    while q:
        s = q.popleft()
        f, p, held, on = s
        nxt = []
        if f == 1:
            nxt = [(g, (fs[g].lift[0], 2), held, on) for g in NET["rights"][held] if g != 5]
            if 5 in NET["rights"][held]:
                nxt.append((5, (0, 0), held, on))
        elif f == 5:
            end = end or s
        else:
            fl = fs[f]
            shut = fl.shut(COL[held])
            for dx, dy in DIRS.values():
                n = p[0] + dx, p[1] + dy
                if fl.walkable(n, shut):
                    if n == fl.lift:
                        nxt.append((1, (0, 0), held, on))
                        for g in NET["rights"][held]:
                            if g != f:
                                nxt.append((g, (0, 0) if g == 5 else (fs[g].lift[0], 2), held, on))
                    elif n in fl.stairs:
                        nxt.append((*fl.stairs[n], held, on))
                    else:
                        nxt.append((f, n, held, on))
            for k, cells in fl.desk.items():
                if p in cells:
                    nxt.append((f, p, on[k], on[:k] + (held,) + on[k + 1:]))
        edges[s] = nxt
        for n in nxt:
            if n not in prev:
                prev[n] = s
                q.append(n)
    back = {}
    for s, ns in edges.items():
        for n in ns:
            back.setdefault(n, []).append(s)
    good = {s for s in prev if s[0] == 5}
    q = deque(good)
    while q:
        for b in back.get(q.popleft(), ()):
            if b not in good:
                good.add(b)
                q.append(b)
    path = [end]
    while prev[path[-1]]:
        path.append(prev[path[-1]])
    return path[::-1], len(prev), len(set(prev) - good)


def parked(fs):
    """a beaten trainer stays where they stopped, next to you. Does that ever cut a floor in two?"""
    bad = 0
    for fl in fs.values():
        for name, x, y, face, n in fl.trainers:
            dx, dy = DIRS[face]
            for k in range(2, n + 1):
                cells = [(x + dx * i, y + dy * i) for i in range(1, k + 1)]
                if not all(fl.walkable(c) for c in cells):
                    break
                stand, you = cells[-2], cells[-1]
                fl.solid.discard((x, y))
                free = set(walk(fl, you))
                now = set(walk(fl, you, blocked={stand}))
                fl.solid.add((x, y))
                bad += bool(free - now - {stand})
                if free - now - {stand}:
                    print("  ", fl.name, name, "stops at", stand, "cuts off", sorted(free - now - {stand})[:6])
    return bad


if __name__ == "__main__":
    r = search_a.solve(NET, True)
    print("rooms: fewest swaps", r[0], "states", len(r[2]), "stuck", len(r[3]))
    fs = floors()
    path, n, stuck = solve(fs)
    print("cells: steps", len(path) - 1, "swaps", sum(a[2] != b[2] for a, b in zip(path, path[1:])), "states", n, "with no way on", stuck)
    print("order", [(a[0], a[2] + ">" + b[2]) for a, b in zip(path, path[1:]) if a[2] != b[2]])
    print("parked trainers that cut the floor", parked(fs))
