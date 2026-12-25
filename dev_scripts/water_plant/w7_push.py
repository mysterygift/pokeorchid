"""W7: pushing puzzles (Unit 2's pallets, the hold's crates), solved and checked for traps by a breadth-first search.

A room is rows of text: '#' solid, '.' floor, 'P' a pallet on floor, 'E' a square the player can leave by (the way in), 'G' the goal
square, '@' where the player starts. One push moves one pallet one square, as Strength does, onto plain floor only ('.', 'G' or '@':
never onto a way out), and never onto another pallet.

solve(rows) -> dict: pushes (the fewest), path (a list of (pallet square, direction)), states, trapped (states from which no way out
can be reached: must be 0), dead (states from which the goal can't be reached any more: leaving the room puts the pallets back)."""
from collections import deque

D = {"up": (0, -1), "down": (0, 1), "left": (-1, 0), "right": (1, 0)}


def parse(rows):
    walls, pallets, exits, goal, start = set(), set(), set(), None, None
    goals, nocrate = set(), set()
    for y, r in enumerate(rows):
        for x, c in enumerate(r):
            if c == "#":
                walls.add((x, y))
            elif c == "P":
                pallets.add((x, y))
            elif c == "E":
                exits.add((x, y))
            elif c == "G":
                goal = (x, y)
                goals.add(goal)
            elif c == "-":                                   # floor a pallet can't be pushed onto (outside its bay)
                nocrate.add((x, y))
            elif c == "Q":                                   # a pallet on floor outside the bay (it can only leave it)
                pallets.add((x, y))
                nocrate.add((x, y))
            elif c == "@":
                start = (x, y)
    parse.goals, parse.nocrate = goals, nocrate
    return walls, frozenset(pallets), exits, goal, start, len(rows[0]), len(rows)


def flood(walls, pallets, at, w, h):
    seen, todo = {at}, [at]
    while todo:
        x, y = todo.pop()
        for dx, dy in D.values():
            q = (x + dx, y + dy)
            if 0 <= q[0] < w and 0 <= q[1] < h and q not in walls and q not in pallets and q not in seen:
                seen.add(q)
                todo.append(q)
    return seen


def solve(rows, limit=3_000_000):
    walls, pallets, exits, goal, start, w, h = parse(rows)
    goals, nocrate = parse.goals, parse.nocrate
    exits = exits | goals                                    # a goal is a way out too (a ladder, a door)
    start = start or min(exits)
    key = lambda pal, reach: (pal, min(reach))
    r0 = flood(walls, pallets, start, w, h)
    first = key(pallets, r0)
    prev = {first: None}
    reach_of = {first: r0}
    order = deque([first])
    won = None
    while order:
        s = order.popleft()
        pal, _ = s
        reach = reach_of[s]
        if goals & reach and won is None:
            won = s
        for p in pal:
            for name, (dx, dy) in D.items():
                stand = (p[0] - dx, p[1] - dy)
                to = (p[0] + dx, p[1] + dy)
                if stand not in reach or not (0 <= to[0] < w and 0 <= to[1] < h):
                    continue
                if to in walls or to in pal or to in exits or to in nocrate:
                    continue
                npal = pal - {p} | {to}
                nr = flood(walls, npal, p, w, h)
                k = key(npal, nr)
                if k not in prev:
                    prev[k] = (s, p, name)
                    reach_of[k] = nr
                    order.append(k)
                    if len(prev) > limit:
                        raise RuntimeError("too many states")
    # every state: can it still get out, and can it still win? (backwards over the push graph)
    succ = {}
    for k, v in prev.items():
        if v:
            succ.setdefault(v[0], []).append(k)
    out_ok = {k for k in prev if reach_of[k] & exits}
    win_ok = {k for k in prev if goals & reach_of[k]}
    pred = {}
    for k, v in prev.items():
        pass
    # reverse edges over all pushes, not just the BFS tree
    rev = {}
    for s in prev:
        pal, _ = s
        reach = reach_of[s]
        for p in pal:
            for dx, dy in D.values():
                stand, to = (p[0] - dx, p[1] - dy), (p[0] + dx, p[1] + dy)
                if stand in reach and 0 <= to[0] < w and 0 <= to[1] < h and to not in walls and to not in pal and to not in exits and to not in nocrate:
                    npal = pal - {p} | {to}
                    k = key(npal, flood(walls, npal, p, w, h))
                    rev.setdefault(k, []).append(s)
    for good in (out_ok, win_ok):
        todo = list(good)
        while todo:
            k = todo.pop()
            for s in rev.get(k, ()):
                if s not in good:
                    good.add(s)
                    todo.append(s)
    path = []
    k = won
    while k is not None and prev[k]:
        s, p, name = prev[k]
        path.append((p, name))
        k = s
    path.reverse()
    return {"pushes": len(path) if won else None, "path": path, "states": len(prev),
            "trapped": len(set(prev) - out_ok), "dead": len(set(prev) - win_ok), "won": won is not None}


def play(rows, path):
    """try a list of pushes on a room -> True if every push can be made and the goal is reached after them"""
    walls, pallets, exits, goal, start, w, h = parse(rows)
    goals, nocrate = parse.goals, parse.nocrate
    exits = exits | goals
    pal, at = set(pallets), start or min(exits)
    for p, name in path:
        dx, dy = D[name]
        reach = flood(walls, pal, at, w, h)
        stand, to = (p[0] - dx, p[1] - dy), (p[0] + dx, p[1] + dy)
        if p not in pal or stand not in reach or to in walls or to in pal or to in exits or to in nocrate or not (0 <= to[0] < w and 0 <= to[1] < h):
            return False
        pal.discard(p)
        pal.add(to)
        at = p
    return bool(goals & flood(walls, pal, at, w, h))
