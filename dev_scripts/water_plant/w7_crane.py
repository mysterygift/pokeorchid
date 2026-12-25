"""W7, Unit 1: one overhead crane, Inka Gym's rule (include/inka_yard.h): it carries one container for good and steps round fixed
positions, one step a press of A at any of its controls; if the next position is blocked (somebody standing there) it stays put and
buzzes. The container blocks the squares it stands on.

Rows: # wall or stock, . floor, S the stairs (the goal), E where the player comes in, 1 2 controls (solid; worked from the square
below, facing up). The positions are the container's top-left squares, in the order the crane steps round them; each is 2 x 2.

    solve(rows, positions, start=0, use=None) -> (won, presses, steps, path, states, trapped)

`use`: the controls allowed (for the check that one control alone can't do it). Searched with `search()` (python3 w7_crane.py search)."""
import random
import sys
from collections import deque

W, H = 30, 20


def cells(p):
    x, y = p
    return {(x, y), (x + 1, y), (x, y + 1), (x + 1, y + 1)}


def parse(rows):
    walls, ctrl, goal, start = set(), {}, set(), None
    for y, r in enumerate(rows):
        for x, c in enumerate(r):
            if c == "#":
                walls.add((x, y))
            elif c in "123":
                walls.add((x, y))
                ctrl[(x, y + 1)] = c
            elif c == "S":
                goal.add((x, y))
            elif c == "E":
                start = (x, y)
    return walls, ctrl, goal, start


def solve(rows, positions, start_pos=0, use=None):
    walls, ctrl, goal, start = parse(rows)
    boxes = [cells(p) for p in positions]
    n = len(positions)

    def moves(s):
        i, (x, y) = s
        for dx, dy, d in ((0, -1, "up"), (0, 1, "down"), (-1, 0, "left"), (1, 0, "right")):
            q = (x + dx, y + dy)
            if 0 <= q[0] < W and 0 <= q[1] < H and q not in walls and q not in boxes[i]:
                yield (i, q), 0, d
        c = ctrl.get((x, y))
        if c and (use is None or c in use):
            j = (i + 1) % n
            yield ((j if (x, y) not in boxes[j] else i), (x, y)), 1, "press %s" % c

    s0 = (start_pos, start)
    best, prev, q = {s0: (0, 0)}, {s0: None}, deque([s0])
    while q:                                                        # 0-1 BFS on (presses, steps)
        s = q.popleft()
        for t, w, how in moves(s):
            k = (best[s][0] + w, best[s][1] + 1 - w)
            if t not in best or k < best[t]:
                best[t], prev[t] = k, (s, how)
                q.append(t) if w else q.appendleft(t)
    wins = [s for s in best if s[1] in goal]
    if not wins:
        return False, None, None, [], len(best), None
    win = min(wins, key=lambda s: best[s])
    path, k = [], win
    while prev[k]:
        k, how = prev[k]
        path.append(how)
    # trapped: a state from which the stairs can't be reached any more
    rev = {}
    for s in best:
        for t, _, _ in moves(s):
            rev.setdefault(t, []).append(s)
    good, todo = set(wins), list(wins)
    while todo:
        for s in rev.get(todo.pop(), ()):
            if s not in good:
                good.add(s)
                todo.append(s)
    trapped = sum(1 for s in best if s not in good)
    return True, best[win][0], best[win][1], path[::-1], len(best), trapped


def presses_by(path):
    return {p.split()[1] for p in path if p.startswith("press")}


# ------------------------------------------------------------------ the search
BAYS = ((4, 3), (12, 3), (20, 3))                                  # the three marked bays, 4 x 5, from the drawing (sheet 27)


def frame():
    g = [["."] * W for _ in range(H)]
    for x in range(W):
        g[0][x] = g[1][x] = g[H - 1][x] = "#"
    for y in range(H):
        g[y][0] = g[y][W - 1] = "#"
    g[1][13] = g[1][14] = "S"
    g[2][27] = "E"
    return g


def candidates(rng):
    """positions: one in each bay, somewhere inside its marks, plus sometimes a fourth on the floor below"""
    ps = [(bx + rng.randint(0, 2), by + rng.randint(0, 3)) for bx, by in BAYS]
    rng.shuffle(ps)
    return ps


def search(tries=200000, seed=1):
    rng = random.Random(seed)
    best = None
    for t in range(tries):
        g = frame()
        ps = candidates(rng)
        busy = set().union(*(cells(p) for p in ps)) | {(13, 2), (14, 2), (27, 2), (27, 3)}
        for _ in range(rng.randint(6, 14)):                         # stock, racking and drums
            w, h = rng.choice(((1, 1), (2, 1), (1, 2), (4, 1), (1, 4), (3, 1), (1, 3), (2, 2), (5, 1), (1, 5)))
            x, y = rng.randint(1, W - 1 - w), rng.randint(2, 15 - h)
            sq = {(x + i, y + j) for i in range(w) for j in range(h)}
            if sq & busy:
                continue
            for a, b in sq:
                g[b][a] = "#"
        ok = True
        for c in "12":
            for _ in range(50):
                x, y = rng.randint(1, W - 2), rng.randint(2, 15)
                if g[y][x] == "." and g[y + 1][x] == "." and not {(x, y), (x, y + 1)} & busy:
                    g[y][x] = c
                    busy |= {(x, y), (x, y + 1)}
                    break
            else:
                ok = False
        if not ok:
            continue
        rows = ["".join(r) for r in g]
        won, pr, st, path, n, trapped = solve(rows, ps)
        if not won or trapped or pr < 2 or presses_by(path) != {"1", "2"}:
            continue
        if solve(rows, ps, use="1")[0] or solve(rows, ps, use="2")[0]:
            continue
        score = (pr, st)
        if best is None or score > best[0]:
            best = (score, rows, ps, path)
            print(t, score, ps, flush=True)
            print("\n".join(rows), flush=True)
    return best


if __name__ == "__main__" and sys.argv[1:2] == ["search"]:
    search(int(sys.argv[2]) if len(sys.argv) > 2 else 200000, int(sys.argv[3]) if len(sys.argv) > 3 else 1)


# ------------------------------------------------------------------ Unit 1, as built (w7_units.unit_1 dresses these squares)
# M, the crane's first position, fills the corridor in front of the stairs, so it cuts off both the stairs and the passage from
# the way in; p stands on the stairs' landing and leaves the corridor clear; q closes the passage from the way in. Control 1 is by
# the way in, control 2 out on the floor: neither alone gets anybody up the stairs.
UNIT1 = [
    "##############################",
    "#############SS###############",
    "#...........#..##.........E..#",
    "#...........#..##............#",
    "#...........#................#",
    "#...........#................#",
    "#..............##............#",
    "#..............##.....1......#",
    "#..............##............#",
    "#..............###############",
    "#............................#",
    "#............................#",
    "#.......2....................#",
    "#............................#",
    "#............................#",
    "#............................#",
    "#............................#",
    "#............................#",
    "#............................#",
    "##############################",
]
M, P_, Q = (13, 4), (13, 2), (15, 4)
UNIT1_POSITIONS = [M, P_, Q]

if __name__ == "__main__" and sys.argv[1:2] == ["unit1"]:
    won, pr, st, path, n, trapped = solve(UNIT1, UNIT1_POSITIONS)
    print(won, pr, st, n, trapped, path)
    for u in ("1", "2"):
        print("only", u, solve(UNIT1, UNIT1_POSITIONS, use=u)[:3])
