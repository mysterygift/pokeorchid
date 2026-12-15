"""Changu City Gym: the floors of every option, and the checks that each can be finished. Run it to print the checks.

Shared by all three: lobby() (1F) and top() (5F, Larry). A: plan_a.py. B: the memos below. C: the patrols below."""
import itertools
from collections import deque

from kit import PIECES, Floor

DIRS = {"up": (0, -1), "down": (0, 1), "left": (-1, 0), "right": (1, 0)}


def walk(fl, start, shut=(), blocked=()):
    seen, q = {start: None}, deque([start])
    while q:
        p = q.popleft()
        for dx, dy in DIRS.values():
            n = p[0] + dx, p[1] + dy
            if n not in seen and n not in blocked and fl.walkable(n, shut):
                seen[n] = p
                q.append(n)
    return seen


def route(seen, p):
    out = [p]
    while seen[out[-1]]:
        out.append(seen[out[-1]])
    return out[::-1]


def exits(fl, *doors):
    """lift doors and stairs are cells in the wall that you walk onto"""
    for p in doors:
        fl.cells.add(p)
        fl.solid.discard(p)
    return fl


# ------------------------------------------------------------------ 1F and 5F
def lobby():
    f = Floor(18, 15, [(1, 2, 16, 13)], "lino", "1F  Lobby")
    f.things("""plant | wall 1,1; hall window 5,0; strip board 6,0; badge 8,0; badge 9,0; clocks 10,0; hall window 12,0; plant | wall 16,1
        compass 7,5; front desk 2,5; sofa 13,5; sofa 13,9; plant 1,11; plant 16,11; mat l 8,13; mat r 9,13""")
    f.put("lift, shut", 2, 0).put("stairs up", 13, 0)
    f.people = [("teala", 3, 4, "down"), ("man_2", 6, 11, "right"), ("brendan/walking", 9, 11, "up"), ("expert_m", 12, 7, "right")]
    return exits(f, (3, 1), (14, 1))


def top():
    """the control tower's window room, refurnished: the view is the runway"""
    f = Floor(20, 14, [(1, 3, 18, 12)], "carpet", "5F  Larry's office")
    f.put("tower edge void", 0, 0, 20)
    for y in range(1, 14):
        f.put("tower edge void", 0, y, 20)
    for y in range(3, 14):
        f.put("carpet", 1, y, 18)
    f.put("cab window", 4, 0, 3).put("cab lift, shut", 10, 0).put("cab panel", 13, 0, 3)
    for y in range(3, 11):
        f.put("cab side l", 0, y).put("cab side r", 19, y)
    f.put("cab side l t", 0, 3).put("cab side r t", 19, 3).put("cab side l b", 0, 10).put("cab side r b", 19, 10)
    f.put("cab bevel l", 1, 0).put("cab bevel r", 16, 0).put("cab front l", 1, 11).put("cab front r", 16, 11).put("cab front", 4, 13, 12)
    f.faces, f.window_room = {}, True
    f.things("""front desk | carpet 5,6; chair down 6,5; filing cabinet 1,6; filing cabinet 2,6; bookshelf 13,4; water cooler 15,4; plant | carpet 18,6
        sofa | carpet 13,8; plant | carpet 1,8; model plane | carpet 8,6; bin 4,7; plant | carpet 5,10; plant | carpet 14,10; coffee bar 16,6""")
    f.people = [("gym_leaders/norman", 6, 4, "up"), ("brendan/walking", 9, 9, "left")]
    f.cells = {(x, y) for x in range(20) for y in range(14) if (x, y) not in f.solid}
    return f


# ------------------------------------------------------------------ B: Form N-7
DEPTS = ("Sales", "HR", "Accounts", "Legal", "IT", "Facilities")
MEMOS = [                                              # (where, text, rule); the rule is what the checker tests
    ("2F landing", "ORG CHART: Sales reports to Accounts. Accounts reports to Legal. Nobody signs before the people under them.",
     lambda p: p["Sales"] < p["Accounts"] < p["Legal"]),
    ("2F HR", "HR signs straight after Sales. We have asked for a gap. It was denied.", lambda p: p["HR"] == p["Sales"] + 1),
    ("3F landing", "3 MAR: All forms start with IT, who must open a ticket.", None),
    ("3F IT", "9 JUN, replaces 3 MAR: IT is out every morning. Boxes 4 to 6 only.", lambda p: p["IT"] >= 4),
    ("4F landing", "Legal and Facilities must never sign one after the other. You know why. It was a nice plant.",
     lambda p: abs(p["Legal"] - p["Facilities"]) > 1),
    ("4F Facilities", "Facilities signs after IT. The lift key is on the same hook as the server room's.", lambda p: p["IT"] < p["Facilities"]),
]


def orders(memos):
    out = []
    for p in itertools.permutations(DEPTS):
        at = {d: i + 1 for i, d in enumerate(p)}
        if all(m[2](at) for m in memos if m[2]):
            out.append(p)
    return out


B_ROOMS = [(1, 2, 21, 4), (1, 7, 10, 12), (13, 7, 21, 12), (4, 5, 5, 6), (17, 5, 18, 6)]


def floors_b():
    out = []
    for name, left, right, things, folk in (
        ("2F", "Sales", "HR", """hall window 2,0; model plane | carpet, wall 5,1; strip board 13,0; plant | carpet, wall 8,1; hall window 17,0; hall window 18,0; plant | carpet, wall 21,1
            wall screen 6,5; console l 1,8; console list 2,8; console map 3,8; console r 4,8; chair up 2,10; console l 6,8; console radio 7,8; console map 8,8; console r 9,8; chair up 8,10; plant | carpet 1,11; bin 9,11
            strip board 13,5; hall window 15,5; hall window 20,5; sofa | carpet 13,11; plant | carpet 16,11; front desk | carpet 18,9; chair down 19,8; filing cabinet 21,7; water cooler 13,8""",
         [("recruit", 19, 3, "left"), ("influencer", 5, 11, "up"), ("woman_5", 19, 8, "down")]),
        ("3F", "Accounts", "IT", """clocks 2,0; filing cabinet | wall 6,1; filing cabinet | wall 7,1; strip board 13,0; hall window 16,0; water cooler | wall 18,1; hall window 20,0
            filing cabinet | wall 1,6; filing cabinet | wall 2,6; filing cabinet | wall 3,6; bookshelf | wall 6,6; bookshelf | wall 8,6; front desk | carpet 2,10; chair down 3,9; front desk | carpet 6,10; chair down 7,9
            rack a | wall 13,6; rack b | wall 14,6; rack a | wall 15,6; strip board 19,5; console l 14,9; console radar 15,9; console list 16,9; console map 17,9; console radio 18,9; console r 19,9; chair up 15,11; chair up 18,11; rack b 21,7; rack a 21,9; bin 21,12""",
         [("executive", 4, 3, "right"), ("maniac", 16, 11, "up"), ("gentleman", 7, 9, "down")]),
        ("4F", "Legal", "Facilities", """bookshelf | wall 2,1; hall window 5,0; hall window 6,0; strip board 13,0; bookshelf | wall 16,1; hall window 19,0; hall window 20,0
            bookshelf | wall 1,6; bookshelf | wall 7,6; filing cabinet 9,9; sofa | carpet 1,11; front desk | carpet 5,9; chair down 6,8; plant | carpet 9,11
            coffee bar | wall 13,6; weather post | wall 15,6; strip board 19,5; front desk | carpet 14,10; chair down 15,9; bin 18,9; bin 19,9; bin 20,9; weather post 21,7; rack b 18,11; rack a 19,11; filing cabinet 20,11""",
         [("executive", 20, 4, "left"), ("beauty", 6, 8, "down"), ("construction_worker", 15, 9, "down")])):
        f = Floor(23, 14, B_ROOMS, "carpet", name)
        f.depts = left, right
        f.put("lift, shut", 10, 0).things(things)
        f.people = folk
        exits(f, (11, 1))
        out.append(f)
    return out


# ------------------------------------------------------------------ C: look busy
SIGHT = 5


def loop(*corners):
    """cells of a rectangle walk, corner to corner, coming back to the first"""
    out = []
    for (x, y), (X, Y) in zip(corners, corners[1:] + corners[:1]):
        while (x, y) != (X, Y):
            out.append((x, y))
            x += (X > x) - (X < x)
            y += (Y > y) - (Y < y)
    return out


def floors_c():
    """aisles one cell wide round blocks of 3x3: a desk with its chair. Sitting on any chair counts as looking busy"""
    desks = {"C": ("console l", "console %s", "console r"), "W": "front desk | carpet"}
    screens = itertools.cycle(("map", "radar", "list", "radio", "strips"))
    out = []
    for name, rows, extra, patrols, up in C_PLANS:
        f = Floor(23, 16, [(1, 2, 21, 14)], "carpet", name)
        f.chairs = set()
        for j, row in enumerate(rows):
            for i, k in enumerate(row):
                x, y = 2 + i * 4, 3 + j * 4
                if k == "C":
                    f.put("console l", x, y).put("console " + next(screens), x + 1, y).put("console r", x + 2, y).put("chair up", x + 1, y + 2)
                    f.chairs.add((x + 1, y + 2))
                elif k == "W":
                    f.put("chair down", x + 1, y).put("front desk | carpet", x, y + 1)
                    f.chairs.add((x + 1, y))
                elif k == "B":
                    f.put("bookshelf", x, y).put("filing cabinet", x + 2, y).put("plant | carpet", x, y + 1) if 0 else \
                        f.put("bookshelf", x, y + 1).put("filing cabinet", x + 2, y + 1)
                elif k == "R":
                    f.put("rack a", x, y + 1).put("rack b", x + 1, y + 1).put("rack a", x + 2, y + 1)
                elif k == "S":
                    f.put("sofa | carpet", x, y + 1)
                elif k == "T":
                    f.put("radar table", x, y)
        f.put("stairs down", 1, 0).put("stairs up", up, 0).things(extra)
        f.start, f.goal = (2, 2), (up + 1, 1)
        f.patrols = patrols
        exits(f, (2, 1), (up + 1, 1))
        out.append(f)
    return out


C_PLANS = [
    ("2F  Open plan", ["CWCWC", "WCBCW", "CWCWC"],
     "filing cabinet | wall 9,1; filing cabinet 13,8; hall window 5,0; hall window 12,0; strip board 14,0; clocks 16,0",
     [("executive", loop((5, 6), (9, 6), (9, 10), (5, 10))), ("executive", loop((17, 2), (17, 14)))], 19),
    ("3F  Sales floor", ["WCRCW", "CSCSC", "RCWCR"],
     "filing cabinet | wall 5,1; filing cabinet | wall 13,1; filing cabinet 9,8; filing cabinet 17,12; wall screen 6,0; hall window 10,0; strip board 14,0; clocks 16,0",
     [("executive", loop((1, 6), (21, 6))), ("executive", loop((5, 10), (13, 10), (13, 14), (5, 14))), ("gentleman", loop((17, 2), (17, 10)))], 19),
    ("4F  Management", ["CBWCB", "WCTCW", "BCWCC"],
     "filing cabinet | wall 5,1; filing cabinet | wall 17,1; filing cabinet 9,4; filing cabinet 13,12; hall window 6,0; hall window 7,0; strip board 9,0; clocks 12,0; hall window 16,0",
     [("executive", loop((1, 2), (1, 14))), ("executive", loop((5, 6), (9, 6), (9, 10), (5, 10))), ("gentleman", loop((13, 6), (17, 6), (17, 10), (13, 10))),
      ("executive", loop((21, 2), (21, 14)))], 19),
]


def sight(fl, cell, face):
    x, y = cell
    dx, dy = DIRS[face]
    for _ in range(SIGHT):
        x, y = x + dx, y + dy
        if (x, y) not in fl.cells or (x, y) in fl.solid:
            return
        yield x, y


def patrol_at(fl, p, t):
    """where a supervisor is and which way they face after t steps (one step = 16 frames, the player's walking pace)"""
    path = p[1]
    a, b = path[t % len(path)], path[(t + 1) % len(path)]
    return a, next(k for k, v in DIRS.items() if v == (b[0] - a[0], b[1] - a[1]))


def check_c(fl):
    """can the stairs be reached unseen, whatever moment you arrive? Time is in steps; you may wait or walk"""
    from math import lcm
    T = 1
    for p in fl.patrols:
        assert all(fl.walkable(c) and c not in fl.chairs for c in p[1]), (fl.name, [c for c in p[1] if not fl.walkable(c)])
        T = lcm(T, len(p[1]))
    watched, body = [], []
    for t in range(T):
        w, b = set(), set()
        for p in fl.patrols:
            c, face = patrol_at(fl, p, t)
            b.add(c)
            w |= set(sight(fl, c, face)) | set(sight(fl, c, patrol_at(fl, p, t - 1)[1]))      # arriving, then turned
        watched.append(w - fl.chairs)
        body.append(b)
    cells = [c for c in fl.cells if fl.walkable(c) and c != (2, 1)]
    ok = {(c, t) for c in cells for t in range(T) if c not in watched[t] and c not in body[t]}
    # backwards from the stairs
    dist = {(fl.goal, t): 0 for t in range(T)}
    q = deque(dist)
    while q:
        c, t = q.popleft()
        u = (t - 1) % T
        for dx, dy in list(DIRS.values()) + [(0, 0)]:
            s = (c[0] + dx, c[1] + dy), u
            if s in ok and s not in dist and s[0] not in body[t] and c not in watched[u] and c not in body[u]:
                dist[s] = dist[c, t] + 1
                q.append(s)
    starts = [dist.get((fl.start, t)) for t in range(T)]
    ever = set().union(*watched)
    # what happens if you just walk there
    seen = walk(fl, fl.start)
    path = route(seen, fl.goal)
    naive = sum(all(path[min(i, len(path) - 1)] not in watched[(t + i) % T] | body[(t + i) % T] for i in range(len(path))) for t in range(T))
    return dict(period=T, arrivals_ok=sum(s is not None for s in starts), longest=max((s or 0) for s in starts), shortest_walk=len(path) - 1,
                naive_ok=naive, ever=ever, dist=dist, ok=ok, watched=watched, body=body, starts=starts)


if __name__ == "__main__":
    for f in (lobby(), top()):
        print(f.name, "cells reached", len(walk(f, (8, 12) if f.name[0] == "1" else (11, 3))))
    print("B: orders that fit every memo", orders(MEMOS))
    for i, m in enumerate(MEMOS):
        if m[2]:
            print("   without '%s': %d orders" % (m[0], len(orders(MEMOS[:i] + MEMOS[i + 1:]))))
    for f in floors_b():
        seen = walk(f, (11, 2))
        free = {c for c in f.cells if f.walkable(c)}
        print("B", f.name, "unreached cells", sorted(free - set(seen)))
    for f in floors_c():
        r = check_c(f)
        free = {c for c in f.cells if f.walkable(c)}
        print("C", f.name, {k: r[k] for k in ("period", "arrivals_ok", "longest", "shortest_walk", "naive_ok")}, "unreached", sorted(free - set(walk(f, f.start))))
