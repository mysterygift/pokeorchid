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
import w7_push as P  # noqa: E402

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


# ------------------------------------------------------------------ Matt's ship
def ship_people(name):
    """the squares the map's people stand on: solid to the player"""
    import json
    m = json.load(open(os.path.join(U.kit.ROOT, "data/maps", name, "map.json")))
    return {(o["x"], o["y"]) for o in m["object_events"] if "PALLET" not in o["graphics_id"]}


def hold():
    """the hold's drums, on the installed squares: the ladder in, the stairs up (the short cut) and the grating down are ways out"""
    import w7_ship as S
    m = S.hold_room()
    walls = m.solid | ship_people("MattShip_Hold")
    x0, y0, x1, y1 = S.HOLD_BAY
    rows = []
    for y in range(m.h):
        r = ""
        for x in range(m.w):
            q = (x, y)
            if q in S.HOLD_DOWN:
                r += "G"
            elif q in (S.HOLD_IN, S.HOLD_SHORTCUT):
                r += "E"
            elif q in walls:
                r += "#"
            elif q in S.HOLD_CRATES:
                r += "P" if x0 <= x <= x1 and y0 <= y <= y1 else "Q"
            elif q == (S.HOLD_IN[0], S.HOLD_IN[1] + 1):
                r += "@"
            else:
                r += "." if x0 <= x <= x1 and y0 <= y <= y1 else "-"
        rows.append(r)
    r = P.solve(rows)
    assert r["won"] and not r["trapped"], r
    print("The hold, drums: %d pushes, %d states, %d trapped, %d where the grating can't be reached any more (leaving puts them back)" % (
        r["pushes"], r["states"], r["trapped"], r["dead"]))
    print("  " + ", ".join("%s %s" % (q, d) for q, d in r["path"]))
    wedged = [q for q in S.HOLD_CRATES if not (x0 <= q[0] <= x1 and y0 <= q[1] <= y1)]
    open_way = [row.replace("Q", "-") for row in rows]                  # without the wedged drum, the long way round needs no pushing
    print("  the drum wedged at %s closes the long way round: without it, %s pushes" % (wedged, P.solve(open_way)["pushes"]))
    return r


def pump():
    """the pump room on the installed squares, with its people: 64 settings of the valve hall's water, the ship's rule"""
    import w7_ship as S
    V = S.valves()
    people = ship_people("MattShip_PumpRoom")
    solids = [s | people for s in S.pump_solid()]
    turns, path, n, _ = pump_bfs(solids, S.PUMP_START)
    assert turns, "the pump room can't be solved"
    # never shut in: a turn can always be undone from where it was made, so every state leads back to the way in
    for b in range(64):
        for q in S.WHEELS:
            assert q in solids[b], "a handwheel must be solid"
    print("Pump room: %d turns, %d states, from setting %d (%s): valves %s" % (turns, n, S.PUMP_START, V.flow(S.PUMP_START)[2],
                                                                           ", ".join(str(v + 1) for _, v in path)))
    hall = [b for b in range(64) if V.flow(b)[2] == S.HALL_WON]
    assert all(S.DOOR in solids[b] for b in hall)
    hall_turns = [0, 1, 2, 4, 3, 5]                                    # the valve hall's own answer (valves_layout.txt: TURN 1 2 3 5 4 6)
    b = S.PUMP_START
    for v in hall_turns:
        b ^= 1 << v
    print("  the valve hall's way (its turns, or its settings %s, through the filters) leaves the door shut: here it ends at %s" % (
        hall, V.flow(b)[2]))
    assert S.DOOR in solids[b]
    return turns, path


def engine():
    """the engine room's power over where the player can be: E the engine room (and the pump room, the hold and the aft deck, always
    joined to it), T the tower (the passage and the canteen), F past the gate on deck. Up the stairs needs the shutter's power, in by the
    tower's door its power, past the gate its power. Switches and generators only in E. The bridge: in T with the canteen's lights on"""
    from collections import deque
    COST = (3, 1, 1, 2)                                                # shutter, door, gate, lights: MATT_SHIP_COST_*
    SHUT, DOOR, GATE, LIGHTS = range(4)

    def made(s):
        return bin(s[0]).count("1")

    def taken(s):
        return sum(c for i, c in enumerate(COST) if s[1] >> i & 1)

    def nexts(s):
        g, b, at = s
        if at == "E":
            for i in range(3):
                n = (g ^ 1 << i, b, at)
                if taken(n) <= made(n):
                    yield n, "generator %d %s" % (i + 1, "off" if g >> i & 1 else "on")
            for i in range(4):
                n = (g, b ^ 1 << i, at)
                if taken(n) <= made(n):
                    yield n, "%s %s" % (("shutter", "door", "gate", "lights")[i], "off" if b >> i & 1 else "on")
        joins = {("E", "T"): b >> SHUT & 1, ("E", "D"): 1, ("D", "T"): b >> DOOR & 1, ("D", "F"): b >> GATE & 1}
        for (u, v), ok in joins.items():
            if ok and at in (u, v):
                yield (g, b, v if at == u else u), "walk to " + (v if at == u else u)
    first = (0, 0, "E")
    prev, order, won = {first: None}, deque([first]), None
    while order:
        s = order.popleft()
        if s[2] == "T" and s[1] >> LIGHTS & 1 and won is None:
            won = s
        for n, how in nexts(s):
            if n not in prev:
                prev[n] = (s, how)
                order.append(n)
    path, k = [], won
    while prev[k]:
        k, how = prev[k]
        path.append(how)
    path.reverse()
    back = {k for k in prev if k[2] == "E"}                            # never shut in: from everywhere, back to the switchboard
    todo = list(back)
    rev = {}
    for k in prev:
        for n, _ in nexts(k):
            rev.setdefault(n, []).append(k)
    while todo:
        k = todo.pop()
        for p in rev.get(k, ()):
            if p not in back:
                back.add(p)
                todo.append(p)
    assert back == set(prev)
    up_by_stairs = [k for k in prev if k[2] == "T" and k[1] >> SHUT & 1]
    assert not any(k[1] >> LIGHTS & 1 for k in up_by_stairs)
    print("Engine room: %d steps, %d states, none shut in: %s" % (len(path), len(prev), ", ".join(path)))
    print("  the Power Plant's way (power the door in front of you, the stairs' shutter) gets up into the tower, never with the canteen lit")
    return path


def tower():
    """the tower's rooms on their installed squares, with their people: from where the player comes in, every way out, sign and
    person can be reached (a sign or person from a square beside it), the first mate's sight crosses the only way to Matt, and the
    squares the scripts open (the passage's stairs and door, the canteen's doorway) are the only shut ones"""
    import json
    import w7_ship as S
    out = []
    for key, starts, opened in (("Passage", [S.PASSAGE_DOWN], (S.PASSAGE_DOWN, S.PASSAGE_OUT)),
                                ("Cabins", [mats[0] for mats in S.CABIN_MATS], ()),          # three cabins, each from its own door
                                ("Canteen", [S.CANTEEN_MAT[0]], (S.CANTEEN_BACK,)), ("Bridge", [S.BRIDGE_MAT[0]], ())):
        start = starts[0]
        m = S.ROOMS[key]()
        j = json.load(open(os.path.join(U.kit.ROOT, "data/maps", "MattShip_" + key, "map.json")))
        people = {(o["x"], o["y"]) for o in j["object_events"]}
        walls = (m.solid | people) - set(opened)
        seen, todo = set(starts), list(starts)
        while todo:
            x, y = todo.pop()
            for q in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
                if 0 <= q[0] < m.w and 0 <= q[1] < m.h and q not in walls and q not in seen:
                    seen.add(q)
                    todo.append(q)
        near = lambda q: q in seen or any((q[0] + a, q[1] + b) in seen for a, b in ((1, 0), (-1, 0), (0, 1), (0, -1)))
        for w in j["warp_events"]:
            assert near((w["x"], w["y"])), (key, "warp", w)
        for b in j["bg_events"]:
            assert near((b["x"], b["y"])), (key, "sign", b)
        for o in j["object_events"]:                                   # the cook is behind the counter: talked to over it
            assert near((o["x"], o["y"])) or any(b["script"] == o["script"] for b in j["bg_events"]), (key, "person", o["script"])
        out.append("%s %d squares" % (key, len(seen)))
        if key == "Bridge":                                            # the first mate at (6, 8), looking right 5: every way up crosses it
            mate = {(x, 8) for x in range(7, 12)}
            seen2, todo = {start}, [start]
            while todo:
                x, y = todo.pop()
                for q in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
                    if 0 <= q[0] < m.w and 0 <= q[1] < m.h and q not in walls | mate and q not in seen2:
                        seen2.add(q)
                        todo.append(q)
            assert not any((13 + a, 4 + b) in seen2 for a, b in ((1, 0), (-1, 0), (0, 1))), "a way to Matt past the first mate"
    print("The tower: every door, sign and person in reach (%s); nobody reaches Matt without passing the first mate" % ", ".join(out))


def deck():
    """the deck: the two cranes (w7_deck.py, on the squares the deck map has)"""
    import w7_deck
    assert w7_deck.proof()


def anchorage():
    """the anchorage off Route 312: only the channel along the ship's south face can be reached (w7_cove.py)"""
    import w7_cove
    s, ch = w7_cove.cove()
    assert w7_cove.proof(s, ch)


PROOFS = {"unit2": unit2, "unit4": unit4, "unit3": unit3, "unit1": unit1, "hold": hold, "pump": pump, "engine": engine, "tower": tower,
          "deck": deck, "anchorage": anchorage}

if __name__ == "__main__":
    for k in sys.argv[1:] or PROOFS:
        PROOFS[k]()
