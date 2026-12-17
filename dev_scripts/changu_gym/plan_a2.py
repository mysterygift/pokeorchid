"""Option A, round 2: four floors of nine rooms, found by search_a2.c, laid out in cells and solved again on the real floors.

You wear one pass. A pass desk swaps the pass it holds for yours. A door stands open if you wear its colour, OR if a pass of its
colour lies on that floor's desk. That second rule is what sends you back and forth: you park passes to hold doors for later."""
from collections import deque

import kit
from plans import DIRS, exits, walk

# rooms 0 1 2 / 3 4 5 / 6 7 8. W, H: how wide and deep each column and row of rooms is
GRID = {2: ((7, 9, 7), (5, 5, 5)), 3: ((9, 7, 8), (5, 6, 4)), 4: ((7, 8, 9), (5, 4, 6)), 5: ((8, 9, 7), (6, 5, 4))}
GAPS = {2: "01 34 67 78", 3: "12 34 45 67 78", 4: "01 34 78", 5: "01 34 45 67 78"}
WIDE = {(3, 4), (4, 7), (5, 3)}                        # no wall at all between this room and the next: open-plan
DOORS = {2: {1: ("R", 5), 2: ("Y", 4), 3: ("Y", 3), 4: ("R", 1), 5: ("R", 3)},                 # upper room: colour, offset of the frame
         3: {0: ("R", 1), 1: ("Y", 2), 2: ("R", 4), 3: ("R", 5), 4: ("G", 1)},
         4: {0: ("B", 1), 1: ("R", 0), 3: ("Y", 3), 4: ("Y", 4), 5: ("Y", 5)},
         5: {0: ("Y", 1), 2: ("B", 3), 4: ("G", 0)}}
OPEN = {2: {0: (2, 3)}, 3: {5: (0, 8)}, 4: {2: (5, 2)}, 5: {1: (5, 3), 3: (0, 8), 5: (2, 2)}}  # offset, width
LIFT = {2: (0, 2), 3: (0, 5), 4: (1, 1), 5: (0, 3)}    # room, offset of the frame
UP = {2: (1, 5), 3: (1, 2), 4: (0, 2)}                 # the stairs up from this floor
DOWN = {3: (2, 3), 4: (2, 3), 5: (2, 2)}
RIGHTS = {"V": (2,), "G": (2, 4), "Y": (4, 5), "B": (4,), "R": (3, 5), "D": (6,)}
DESKS = [(5, 7, 5, "Y", "mart_employee"), (4, 1, 5, "R", "woman_4"), (3, 6, 0, "B", "woman_5"), (2, 1, 1, "G", "link_receptionist"),
         (2, 2, 0, "D", "teala")]                      # floor, room, offset, pass on it at the start, clerk
COL = {"B": "blue", "Y": "yellow", "R": "red", "G": "green", "V": "white", "D": "gold"}

DECOR = {                                              # offsets from the room's top left floor cell
    (2, 0): "hall window 0,-2; plant | carpet, wall 6,-1", (2, 1): "strip board 3,-2; plant | carpet, wall 8,-1",
    (2, 2): "clocks 1,-2; plant | carpet 6,0; hall window 5,-2",
    (2, 3): "filing cabinet | wall 0,-1; filing cabinet | wall 6,-1; plant | carpet 0,3",
    (2, 4): "hall window 1,-2; console l 5,1; console list 6,1; console r 7,1; chair up 6,3; plant | carpet 0,0",
    (2, 5): "filing cabinet | wall 0,-1; filing cabinet | wall 1,-1; hall window 3,-2; sofa | carpet 0,2",
    (2, 6): "sofa | carpet 0,1; hall window 0,-2; water cooler | wall 1,-1",
    (2, 7): "strip board 5,-2; front desk | carpet 4,1; chair down 5,0; bin 8,0",
    (2, 8): "hall window 2,-2; bookshelf | wall 0,-1; plant | carpet 6,3",
    (3, 0): "rack a | wall 0,-1; rack b | wall 1,-1; rack a | wall 2,-1; console l 1,2; console radar 2,2; console r 3,2; chair up 2,4; hall window 4,-2",
    (3, 1): "plant | carpet 0,0; hall window 5,-2; water cooler | wall 6,-1",
    (3, 2): "strip board 0,-2; plant | carpet 7,0; filing cabinet | wall 2,-1; sofa | carpet 0,1",
    (3, 3): "rack b | wall 4,-1; rack a | wall 5,-1; rack b | wall 6,-1; hall window 8,-2; plant | carpet 0,4",
    (3, 4): "console l 1,2; console map 2,2; console list 3,2; console r 4,2; chair up 2,4; chair up 3,4; rack a | wall 0,-1; hall window 5,-2",
    (3, 5): "bookshelf | wall 0,-1; filing cabinet | wall 7,-1; plant | carpet 7,3; hall window 3,-2",
    (3, 6): "strip board 1,-2", (3, 7): "rack a | wall 4,-1; rack b | wall 5,-1; plant | carpet 0,0",
    (3, 8): "sofa | carpet 5,1; plant | carpet 4,1",
    (4, 0): "hall window 0,-2; plant | carpet 6,0; hall window 1,-2", (4, 1): "wall screen 5,-2",
    (4, 2): "bookshelf | wall 0,-1; plant | carpet 8,0; hall window 7,-2; front desk | carpet 1,2; chair down 2,1",
    (4, 3): "filing cabinet | wall 4,-1; filing cabinet | wall 5,-1; filing cabinet | wall 6,-1; plant | carpet 0,1",
    (4, 4): "console l 5,0; console list 6,0; console r 7,0; chair up 6,2; hall window 4,-2; plant | carpet 0,0",
    (4, 5): "filing cabinet | wall 0,-1; filing cabinet | wall 1,-1; hall window 3,-2; plant | carpet 8,1; bin 3,0",
    (4, 6): "bookshelf | wall 0,-1; sofa | carpet 0,3; plant | carpet 6,4",
    (4, 7): "front desk | carpet 1,2; chair down 2,1; hall window 1,-2; water cooler | wall 3,-1",
    (4, 8): "front desk | carpet 1,2; chair down 2,1; front desk | carpet 5,2; chair down 6,1; strip board 1,-2; plant | carpet 8,4",
    (5, 0): "plant | carpet 0,0; hall window 1,-2; model plane | carpet 7,0", (5, 1): "clocks 1,-2; wall screen 5,-2; sofa | carpet 0,1; plant | carpet 8,1",
    (5, 2): "plant | carpet 6,0; bookshelf | wall 0,-1; hall window 5,-2; hall window 6,-2",
    (5, 3): "hall window 0,-2; radar table 2,3; plant | carpet 0,6; filing cabinet | wall 6,-1; filing cabinet | wall 7,-1",
    (5, 4): "coffee bar | wall 0,-1; front desk | carpet 3,1; chair down 4,0; clocks 2,-2",
    (5, 5): "bookshelf | wall 0,-1; sofa | carpet 4,1; bin 6,0",
    (5, 6): "sofa | carpet 3,1; plant | carpet 2,1", (5, 7): "strip board 5,-2", (5, 8): "hall window 5,-2; plant | carpet 6,0; model plane | carpet, wall 0,-1"}
NAMES = {2: "2F  Admissions", 3: "3F  IT", 4: "4F  Accounts", 5: "5F  Management"}
TRAINERS = [                                           # floor, sprite, x, y, facing, sight
    (2, "recruit", 18, 13, "left", 6), (2, "gentleman", 27, 18, "left", 5), (3, "maniac", 8, 10, "left", 5), (3, "recruit", 23, 17, "down", 3),
    (4, "influencer", 19, 15, "down", 5), (4, "executive", 20, 12, "right", 6), (5, "executive", 22, 13, "right", 4), (5, "expert_m", 8, 11, "down", 3)]


def grid(f):
    ws, hs = GRID[f]
    xs = [1, 3 + ws[0], 5 + ws[0] + ws[1]]
    ys = [2, 4 + hs[0], 6 + hs[0] + hs[1]]
    return xs, ys, ws, hs


def at(f, r):
    xs, ys, ws, hs = grid(f)
    return xs[r % 3], ys[r // 3], ws[r % 3], hs[r // 3]


def room_of(f, p):
    for r in range(9):
        x, y, w, h = at(f, r)
        if x <= p[0] < x + w and y <= p[1] < y + h:
            return r


def floors():
    out = {}
    for f in (2, 3, 4, 5):
        rects = [(x, y, x + w - 1, y + h - 1) for x, y, w, h in (at(f, r) for r in range(9))]
        for g in GAPS[f].split():
            x, y, w, h = at(f, int(g[0]))
            rects.append((x + w, y if (f, int(g[0])) in WIDE else y + h - 2, x + w + 1, y + h - 1))
        for a, (dx, n) in OPEN[f].items():
            x, y, w, h = at(f, a)
            rects.append((x + dx, y + h, x + dx + n - 1, y + h + 1))
        xs, ys, ws, hs = grid(f)
        fl = kit.Floor(xs[2] + ws[2] + 1, ys[2] + hs[2] + 1, rects, "carpet", "%dF" % f)
        fl.stairs, fl.desk, fl.people, fl.n, doors = {}, {}, [], f, []
        x = at(f, LIFT[f][0])[0] + LIFT[f][1]
        fl.put("lift, shut", x, 0)
        fl.lift = (x + 1, 1)
        doors.append(fl.lift)
        for mine, theirs, g, name in ((UP, DOWN, f + 1, "stairs up"), (DOWN, UP, f - 1, "stairs down")):
            if f in mine:
                x = at(f, mine[f][0])[0] + mine[f][1]
                fl.put(name, x, 0)
                fl.stairs[x + 1, 1] = (g, (at(g, theirs[g][0])[0] + theirs[g][1] + 1, 2))
                doors.append((x + 1, 1))
        for a, (c, dx) in DOORS[f].items():
            x, y, w, h = at(f, a)
            fl.door(x + dx, y + h, COL[c])
        exits(fl, *doors)
        for r in range(9):
            x, y, w, h = at(f, r)
            for t in filter(str.strip, DECOR.get((f, r), "").split(";")):
                name, p = t.strip().rsplit(" ", 1)
                i, j = map(int, p.split(","))
                fl.put(name, x + i, y + j)
        fl.trays = []
        for k, (g, r, dx, c, clerk) in enumerate(DESKS):
            if g == f:
                x, y, w, h = at(f, r)
                fl.put("front desk | carpet", x + dx, y + 1).put("chair down", x + dx + 1, y)
                fl.solid.add((x + dx + 1, y))
                fl.desk[k] = [(x + dx + i, y + 3) for i in range(3)]
                fl.trays.append((k, (x + dx) * 16 + 6, (y + 1) * 16 + 4))
                fl.people.append((clerk, x + dx + 1, y, "down"))
        fl.ends = []                                   # the wall's ends beside an open way through
        for a, (dx, n) in OPEN[f].items():
            x, y, w, h = at(f, a)
            fl.ends += [(X, y + h) for X, there in ((x + dx - 1, dx > 0), (x + dx + n, dx + n < w)) if there]
        for x, y in fl.ends:
            fl.faces.pop((x, y), 0), fl.faces.pop((x, y + 1), 0)
        dress(fl, [d[3] for d in DESKS])
        fl.trainers = [t[1:] for t in TRAINERS if t[0] == f]
        fl.people += [t[:4] for t in fl.trainers]
        for t in fl.trainers:
            assert fl.walkable((t[1], t[2])), t
            fl.solid.add((t[1], t[2]))
        out[f] = fl
    return out


def dress(fl, on):
    """the passes lying on this floor's desks, and the wall ends"""
    fl.over = [(kit.post((x - 1, y) in fl.cells, (x + 1, y) in fl.cells), x * 16, y * 16, False) for x, y in fl.ends] + [(kit.badge(COL[on[k]]), px, py, False) for k, px, py in fl.trays]


def live(fl, worn, on):
    return {COL[worn]} | {COL[on[k]] for k in fl.desk}


def shut(fl, worn, on):
    """the cells of every door that is closed"""
    ok = live(fl, worn, on)
    return {(x + 1, y + j) for x, y, c in fl.doors for j in (0, 1) if c not in ok}


def solve(fs):
    """every position x pass worn x what lies on the desks: the fewest swaps, then the fewest steps. Also states with no way on"""
    start = (1, (0, 0), "V", tuple(d[3] for d in DESKS))
    prev, cost, edges, end, closed = {start: None}, {start: 0}, {}, None, {}
    for level in range(99):
        q = deque(sorted((s for s in (nextq if level else [start])), key=lambda s: cost[s])) if level == 0 or nextq else deque()
        if not q:
            break
        nextq, cur = [], deque()
        while q or cur:
            s = cur.popleft() if cur and (not q or cost[cur[0]] <= cost[q[0]]) else q.popleft()
            if s in edges:
                continue
            f, p, held, on = s
            nxt, sw = [], []
            if f == 1:
                nxt = [(g, (0, 0) if g == 6 else (fs[g].lift[0], 2), held, on) for g in RIGHTS[held]]
            elif f == 6:
                end = end or s
            else:
                fl = fs[f]
                key = (f, held, tuple(on[k] for k in fl.desk))
                if key not in closed:
                    closed[key] = shut(fl, held, on)
                for dx, dy in DIRS.values():
                    n = p[0] + dx, p[1] + dy
                    if fl.walkable(n, closed[key]):
                        if n == fl.lift:
                            nxt.append((1, (0, 0), held, on))
                            nxt += [(g, (0, 0) if g == 6 else (fs[g].lift[0], 2), held, on) for g in RIGHTS[held] if g != f]
                        elif n in fl.stairs:
                            nxt.append((*fl.stairs[n], held, on))
                        else:
                            nxt.append((f, n, held, on))
                sw = [(f, p, on[k], on[:k] + (held,) + on[k + 1:]) for k, cells in fl.desk.items() if p in cells]
            edges[s] = nxt + sw
            for n in nxt:
                if n not in cost or (n not in edges and cost[n] > cost[s] + 1):
                    cost[n], prev[n] = cost[s] + 1, s
                    cur.append(n)
            for n in sw:
                if n not in cost:
                    cost[n], prev[n] = cost[s] + 1, s
                    nextq.append(n)
    back = {}
    for s, ns in edges.items():
        for n in ns:
            back.setdefault(n, []).append(s)
    good = {s for s in edges if s[0] == 6}
    q = deque(good)
    while q:
        for b in back.get(q.popleft(), ()):
            if b not in good:
                good.add(b)
                q.append(b)
    path = [end]
    while prev[path[-1]]:
        path.append(prev[path[-1]])
    return path[::-1], edges, len(edges) - len(good)


def legs(path):
    """the route cut at every swap"""
    out = [[path[0]]]
    for a, b in zip(path, path[1:]):
        if a[2] != b[2]:
            out.append([])
        out[-1].append(b)
    return out


def parked(fs):
    """a beaten trainer stays where they stopped. Does that ever cut a floor in two (every door open)?"""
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
                cut = set(walk(fl, you)) - set(walk(fl, you, blocked={stand})) - {stand}
                fl.solid.add((x, y))
                bad += bool(cut)
                if cut:
                    print("  ", fl.name, name, "stops at", stand, "cuts off", sorted(cut)[:6])
    return bad


if __name__ == "__main__":
    fs = floors()
    for fl in fs.values():                             # with every door open the whole floor joins up
        free = {c for c in fl.cells if fl.walkable(c)}
        lost = free - set(walk(fl, (fl.lift[0], 2)))
        print(fl.name, fl.w, "x", fl.h, "doors", len(fl.doors), "cells", len(free), "cut off", sorted(lost)[:8])
    path, seen, stuck = solve(fs)
    print("steps", len(path) - 1, "swaps", len(legs(path)) - 1, "states", len(seen), "with no way on", stuck)
    for leg in legs(path):
        rooms = []
        for s in leg:
            n = "%dF" % s[0] if s[0] in (1, 6) else "%dF%s" % (s[0], room_of(s[0], s[1])) if room_of(s[0], s[1]) is not None else None
            if n and (not rooms or rooms[-1] != n):
                rooms.append(n)
        print("  ", leg[0][2], len(leg), " ".join(rooms))
    seen_by = {(f, n, x, y): sum((s[0], s[1]) in {(f, (x + DIRS[d][0] * i, y + DIRS[d][1] * i)) for i in range(1, r + 1)} for s in path)
               for f, n, x, y, d, r in TRAINERS}
    print("trainers on the best route", seen_by)
    print("parked trainers that cut a floor", parked(fs))
