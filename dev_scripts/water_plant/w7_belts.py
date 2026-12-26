"""W7: Unit 4's belts, solved and checked for traps.

A room is rows of text: '#' solid, '.' floor, '>' a belt running east while the lever is up and west once it's pulled, '<' the other way
round, 'v' and '^' the moving floors along the sides (south and north, the other way once it's pulled), 'L' where the player stands to pull the lever, 'C' where they stand to read the crate, 'S' the way in, 'D' the way on (to Unit 3).
Stepping onto a belt carries the player along it to its end, as the game's moving floors do (MB_WALK_*), and off onto the square beyond;
if that's a wall, they stop on the belt's last square and can step off it sideways. A belt ridden against its end pushes the player back.

solve(rows) -> dict: presses (fewest lever pulls), steps, rides, trapped (states from which the way in can't be reached: must be 0), and
the moves; also every ride's landing, so the map can be checked: no ride may end on anything but floor."""
from collections import deque

D = {"up": (0, -1), "down": (0, 1), "left": (-1, 0), "right": (1, 0)}


def cells(rows):
    out = {}
    for y, r in enumerate(rows):
        for x, c in enumerate(r):
            out[x, y] = c
    return out


RUN = {">": (1, 0), "<": (-1, 0), "v": (0, 1), "^": (0, -1)}


def belt_dir(c, lever):
    if c not in RUN:
        return None
    dx, dy = RUN[c]
    return (-dx, -dy) if lever else (dx, dy)


def step(g, x, y, d, lever):
    """one press of a direction -> (x, y, rode) or None (blocked)"""
    nx, ny = x + d[0], y + d[1]
    c = g.get((nx, ny), "#")
    if c == "#":
        return None
    rode = False
    seen = set()
    while belt_dir(g.get((nx, ny), "#"), lever):
        if (nx, ny) in seen:
            raise ValueError("a loop of belts")
        seen.add((nx, ny))
        bx, by = belt_dir(g[nx, ny], lever)
        tx, ty = nx + bx, ny + by
        rode = True
        if g.get((tx, ty), "#") == "#":                              # the game stops a forced walk at a wall (DoForcedMovement), on the
            break                                                    # belt's last square, and the player can then step off it
        nx, ny = tx, ty
    return nx, ny, rode


def solve(rows):
    g = cells(rows)
    start = next(q for q, c in g.items() if c == "S")
    lever = {q for q, c in g.items() if c == "L"}
    crate = {q for q, c in g.items() if c == "C"}
    door = {q for q, c in g.items() if c == "D"}
    s0 = (start, 0, 0)                                               # where, lever, crate read
    dist = {s0: (0, 0)}
    prev = {s0: None}
    dq = deque([s0])
    edges = {}
    landings = set()
    while dq:                                                          # 0-1 search: a lever pull costs one, a step nothing
        s = dq.popleft()
        (x, y), lv, rd = s
        pr, st = dist[s]
        out = []
        for name, d in D.items():
            r = step(g, x, y, d, lv)
            if r:
                nx, ny, rode = r
                if rode:
                    landings.add((nx, ny))
                out.append((((nx, ny), lv, rd or (nx, ny) in crate), 0, name + (" (ride)" if rode else "")))
        if (x, y) in lever:
            out.append((((x, y), 1 - lv, rd), 1, "PULL"))
        if (x, y) in crate:
            out.append((((x, y), lv, 1), 0, "READ"))
        edges[s] = [t for t, _, _ in out]
        for t, cost, how in out:
            nd = (pr + cost, st + 1)
            if t not in dist or nd < dist[t]:
                dist[t] = nd
                prev[t] = (s, how)
                (dq.appendleft if cost == 0 else dq.append)(t)
    wins = [s for s in dist if s[0] in door and s[2]]
    best = min(wins, key=lambda s: dist[s]) if wins else None
    path = []
    k = best
    while k is not None and prev[k]:
        k, how = prev[k][0], prev[k][1]
        path.append(how)
    path.reverse()
    back = {s for s in dist if s[0] == start}                          # can always get back to the way in
    rev = {}
    for s, ts in edges.items():
        for t in ts:
            rev.setdefault(t, []).append(s)
    todo = list(back)
    while todo:
        k = todo.pop()
        for s in rev.get(k, ()):
            if s not in back:
                back.add(s)
                todo.append(s)
    rides = sum("ride" in h for h in path)
    return {"won": best is not None, "presses": dist[best][0] if best else None, "steps": len(path), "rides": rides,
            "trapped": len(set(dist) - back), "states": len(dist), "path": path, "landings": landings}
