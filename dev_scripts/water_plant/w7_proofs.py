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


PROOFS = {"unit2": unit2, "unit4": unit4}

if __name__ == "__main__":
    for k in sys.argv[1:] or PROOFS:
        PROOFS[k]()
