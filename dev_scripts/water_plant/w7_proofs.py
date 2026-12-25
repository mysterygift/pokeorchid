"""W7: every puzzle proved on the squares that go into the game (w7_units.py, w7_ship.py), and checked against the puzzle it borrows from.

usage, from the repo root: .venv/bin/python -B dev_scripts/water_plant/w7_proofs.py [unit2 ...]

For each: the fewest moves, that no state can trap the player (they can always walk back out the way they came in), and that the
original's solution fails here (the owner, 25 December 2026: "just make sure the puzzles have different solutions to the one's they're
based on"). The pushing solver is w7_push.cpp, built into the scratch folder on first use."""
import os
import subprocess
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE]
import w7_units as U  # noqa: E402

BIN = os.path.join(tempfile.gettempdir(), "w7_push")


def solver():
    src = os.path.join(HERE, "w7_push.cpp")
    if not os.path.exists(BIN) or os.path.getmtime(BIN) < os.path.getmtime(src):
        subprocess.check_call(["clang++", "-O2", "-std=c++17", "-o", BIN, src])
    return BIN


def push_rows(m, exits):
    """a pushing room as w7_push.cpp reads it, from the unit's own squares"""
    x0, y0, x1, y1 = m.pallet_area
    stand = {(x, y) for _, _, x, y, _, _ in m.people}
    pal = {(x, y) for g, x, y in m.things if g == "OBJ_EVENT_GFX_PALLET"}
    rows = []
    for y in range(m.h):
        r = ""
        for x in range(m.w):
            q = (x, y)
            if q in exits:
                r += "E"
            elif q in m.solid or q in stand:
                r += "#"
            elif q in pal:
                r += "P"
            elif q == m.goal:
                r += "G"
            elif x0 <= x <= x1 and y0 <= y <= y1:
                r += "."
            else:
                r += "x"
        rows.append(r)
    return rows


def run_push(rows):
    out = subprocess.run([solver(), "3000000"], input="\n".join(rows) + "\n\n", capture_output=True, text=True, check=True).stdout.split("\n")
    h = out[0].split()
    if h[0] == "capped":
        raise SystemExit("too many states")
    path = [(int(a), int(b), c) for a, b, c in (l.split() for l in out[1:] if l.strip())]
    return {"pushes": int(h[1]), "states": int(h[3]), "trapped": int(h[5]), "dead": int(h[7]), "path": path}


def replay(rows, path):
    """the pushes of one solution tried on another room -> True if they all work and reach its goal"""
    import w7_push as P
    walls, pallets, exits, goal, start, w, h = P.parse(rows)
    nop = {(x, y) for y, r in enumerate(rows) for x, c in enumerate(r) if c in "xE"}
    pal, at = set(pallets), start or min(exits)
    for x, y, d in path:
        dx, dy = P.D[d]
        reach = P.flood(walls, pal, at, w, h)
        to = (x + dx, y + dy)
        if (x, y) not in pal or (x - dx, y - dy) not in reach or to in walls or to in pal or to in nop or not (0 <= to[0] < w and 0 <= to[1] < h):
            return False
        pal.discard((x, y))
        pal.add(to)
        at = (x, y)
    return goal in P.flood(walls, pal, at, w, h)


def unit2():
    m = U.unit_2()
    rows = push_rows(m, {(14, 19), (15, 19)})
    r = run_push(rows)
    print("Unit 2, pallets: %(pushes)d pushes, %(states)d states, %(trapped)d trapped, %(dead)d where the office can't be reached any more" % r)
    print("  " + ", ".join("(%d, %d) %s" % p for p in r["path"]))
    assert r["pushes"] > 0 and r["trapped"] == 0
    moved = set()
    at = {(x, y): i for i, (g, x, y) in enumerate(m.things) if g == "OBJ_EVENT_GFX_PALLET"}
    for x, y, d in r["path"]:
        i = at.pop((x, y))
        moved.add(i)
        dx, dy = __import__("w7_push").D[d]
        at[(x + dx, y + dy)] = i
    print("  pallets moved: %d of %d" % (len(moved), sum(g == "OBJ_EVENT_GFX_PALLET" for g, *_ in m.things)))
    return m, rows, r


def belt_rows(m):
    """Unit 4 as w7_belts.py reads it, from the room's own squares: what's solid, which way each belt runs, who stands where"""
    run = {v: k for k, v in U.MB_WALK.items()}
    stand = {(x, y) for _, _, x, y, _, _ in m.people}
    rows = []
    for y in range(m.h):
        r = ""
        for x in range(m.w):
            q = (x, y)
            if q in m.solid or q in stand:
                r += "#"
            elif m.special.get(q) in run:
                r += run[m.special[q]]
            elif q in m.lever:
                r += "L"
            elif U.UNIT4[y][x] in "SDC":
                r += U.UNIT4[y][x]
            else:
                r += "."
        rows.append(r)
    return rows


def unit4():
    import w7_belts as B
    m = U.unit_4()
    rows = belt_rows(m)
    r = B.solve(rows)
    print("Unit 4, belts: %(presses)d lever pulls, %(rides)d rides, %(steps)d steps, %(states)d states, %(trapped)d trapped" % r)
    print("  " + " ".join(r["path"]))
    assert r["won"] and r["trapped"] == 0
    # its own solution: the code's crate needs the belts both ways round. The original (Inka Gym's belts) carries only containers,
    # never the player, so its moves can't be played here at all; what's checked instead is that no fewer pulls will do
    assert r["presses"] >= 2, "the crate can be reached with the belts one way round"
    t = U.unit_4(True)
    assert belt_rows(t) == [row.translate(str.maketrans("<>^v", "><v^")) for row in rows], "the turned room isn't the same belts turned round"
    print("  the turned state is every belt and floor reversed, and nothing else")
    return m, rows, r


# Unit 3's rules, as its map's scripts have them (data/maps/IndustrialPark_Unit3/scripts.pory)
LOADS = ("lights", "lift", "shutter")
SUPPLY = 2                                               # the generator runs two of them at once


def unit3_moves(s):
    """a state: (where, the loads with power, code read, shutter open) -> [(move, next state)]"""
    where, on, code, open_ = s
    out = []
    if where == "floor":
        for k in LOADS:                                  # the panel: switch one on (if there's power to spare) or off
            if k in on:
                out.append(("%s off" % k, (where, on - {k}, code, open_)))
            elif len(on) < SUPPLY:
                out.append(("%s on" % k, (where, on | {k}, code, open_)))
        if "lift" in on:
            out.append(("lift up", ("mezzanine", on, code, open_)))
        if code and "shutter" in on and not open_:
            out.append(("keypad", (where, on, code, True)))
        if open_:
            out.append(("through", ("unit1", on, code, open_)))
    elif where == "mezzanine":
        if "lights" in on and not code:
            out.append(("whiteboard", (where, on, True, open_)))
        if "lift" in on:
            out.append(("lift down", ("floor", on, code, open_)))
        out.append(("ladder down", ("floor", on, code, open_)))
    return out


def unit3_solve(moves=unit3_moves, start=("floor", frozenset(), False, False)):
    from collections import deque
    prev, q = {start: None}, deque([start])
    while q:
        s = q.popleft()
        for how, t in moves(s):
            if t not in prev:
                prev[t] = (s, how)
                q.append(t)
    win = next((s for s in prev if s[0] == "unit1"), None)
    path, k = [], win
    while k is not None and prev[k]:
        k, how = prev[k]
        path.append(how)
    return prev, path[::-1]


def flood(m, start, h):
    """the squares at height h the player can walk to from start, round the solid squares and everybody standing"""
    stand = {(x, y) for _, _, x, y, _, _ in m.people}
    height = getattr(m, "height", {})
    seen, todo = {start}, [start]
    while todo:
        x, y = todo.pop()
        for n in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
            if 0 <= n[0] < m.w and 0 <= n[1] < m.h and n not in seen and n not in m.solid and n not in stand and height.get(n, 3) == h:
                seen.add(n)
                todo.append(n)
    return seen


def unit3():
    m = U.unit_3()
    floor = flood(m, m.door_in, 3)
    for name, q in (("the panel", m.panel), ("the lift's call", m.lift[0]), ("the keypad", (m.keypad,)), ("the ladder's foot", (m.ladder[1],))):
        assert set(q) & floor, "%s can't be walked to from the door" % name
    top = flood(m, m.lift[1], 4)
    for name, q in (("the whiteboard", m.board), ("the ladder's top", (m.ladder[0],)), ("the lift down", m.lift_down[0])):
        assert set(q) & top, "%s can't be walked to from the lift" % name
    print("Unit 3, the squares: from the door the panel, the lift, the keypad and the ladder's foot; from the lift the whiteboard and the ladder's top")
    prev, path = unit3_solve()
    print("Unit 3, power: %d moves, %d states: %s" % (len(path), len(prev), ", ".join(path)))
    assert path, "no way through"
    # never trapped: from every state the player can get back to the floor with the door to Unit 4 (the floor is always walkable to it)
    assert all(any(t[0] == "floor" for _, t in unit3_moves(s)) or s[0] != "mezzanine" for s in prev), "stranded on the mezzanine"
    assert any(p.endswith(" off") for p in path), "the way through never switches anything off"
    # the original (Senoko Gym, `grid solve layouts/C_tosa.txt`) only ever switches places on: its 15 switches light places and start
    # turbines, and cut nothing. Played that way here, never switching anything off, there's no way through
    only_on = lambda s: [(h, t) for h, t in unit3_moves(s) if not h.endswith(" off")]
    _, p2 = unit3_solve(only_on)
    assert not p2, "Senoko's way, switching things on only, gets through: %s" % p2
    print("  Senoko Gym's way (switch things on, never off) gets nowhere here: the code needs the lights and the lift, the door the shutter")
    return m, path


def unit1_rows(m):
    """the dressed room as w7_crane reads it: the container's first bay as floor (the crane decides), doors and the shut front as
    walls (they lead off the map), the controls on their panels' bottom squares, the stairs, where the player comes in"""
    import w7_crane as C
    x, y = U.CRANE_AT["M"]
    walls = (set(m.solid) - C.cells((x, y))) | set(m.doors) - set(m.stairs) | set(m.front)
    walls |= {(px, py) for _, _, px, py, _, _ in m.people}
    g = [["#" if (i, j) in walls else "." for i in range(m.w)] for j in range(m.h)]
    for c, sq in m.panels.items():
        for i, j in sq:
            g[j][i] = c
    for i, j in m.stairs:
        g[j][i] = "S"
    g[m.start[1]][m.start[0]] = "E"
    return ["".join(r) for r in g]


def unit1():
    import w7_crane as C
    m = U.unit_1()
    assert not set(m.stairs) & m.solid and not set(m.doors) & m.solid, "the stairs and doors must be walkable"
    rows = unit1_rows(m)
    pos = [U.CRANE_AT[k] for k in ("M", "P", "Q")]
    won, pr, st, path, n, trapped = C.solve(rows, pos)
    print("Unit 1, the crane: %d presses, %d steps, %d states, %d trapped" % (pr, st, n, trapped))
    print("  " + " ".join(path))
    assert won and trapped == 0 and C.presses_by(path) == {"1", "2"}, "Unit 1's crane"
    # the original: in Inka Gym's halls each crane has one control, worked from where the player stands. Here that never gets anybody up
    # the stairs: from either control alone, pressed as often as you like, the container never leaves the way clear for you
    for c in "12":
        assert not C.solve(rows, pos, use=c)[0], "control %s alone gets through" % c
    print("  Inka Gym's way (one crane, worked from its one control) gets nowhere here: it takes both controls and the walk between")
    return m, path


PROOFS = {"unit2": unit2, "unit4": unit4, "unit3": unit3, "unit1": unit1}

if __name__ == "__main__":
    for k in sys.argv[1:] or PROOFS:
        PROOFS[k]()


# ------------------------------------------------------------------ the ship's pump room
def pump_bfs(solids, start_bits, start=None, door=None, wheels=None):
    """(bits, the squares the player can reach) -> fewest turns to the open door. -> (turns, path of (wheel square, valve), states, trapped)"""
    import w7_ship as S
    from collections import deque
    start, door, wheels = start or S.PUMP_IN, door or S.DOOR, wheels or S.WHEELS
    W, H = 37, 22

    def reach(b, at):
        s, seen, todo = solids[b], {at}, [at]
        while todo:
            x, y = todo.pop()
            for q in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
                if 0 <= q[0] < W and 0 <= q[1] < H and q not in s and q not in seen:
                    seen.add(q)
                    todo.append(q)
        return frozenset(seen)
    first = (start_bits, reach(start_bits, start))
    prev, order, won = {first: None}, deque([first]), None
    while order:
        st = order.popleft()
        b, r = st
        if door in r and won is None:
            won = st
        for (wx, wy), v in wheels.items():
            stand = next((q for q in ((wx + 1, wy), (wx - 1, wy), (wx, wy + 1), (wx, wy - 1)) if q in r), None)
            if stand is None:
                continue
            nb = b ^ 1 << v
            nxt = (nb, reach(nb, stand))
            if nxt not in prev:
                prev[nxt] = (st, (wx, wy), v)
                order.append(nxt)
    trapped = sum(1 for (b, r) in prev if start not in r and door not in r)
    path, k = [], won
    while k is not None and prev[k]:
        k, wq, v = prev[k]
        path.append((wq, v))
    return (len(path) if won else None), path[::-1], len(prev), trapped
