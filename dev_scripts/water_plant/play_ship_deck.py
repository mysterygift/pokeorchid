"""W7, Matt's ship, the deck: up the ship's ladder from Route 312 and across the stacks, played in the headless emulator.

The anchorage off Route 312: on the landing at the foot of the ship's ladder (it runs straight up the hull), up the ladder onto the
deck, down and up again (that the anchorage's water reaches only the channel along the south face is w7_cove.py's proof).
The tower's door and the gate have no power. The watch grunt sees the player and battles. Then the deck's proof's own way across
(w7_deck.solve()): the two cranes' controls pressed where it presses them, each time checking the boxes' squares against the proof's,
walking the rest on the live map, down to the forward hatch and into the hold. Up the hatch again with the gate and the tower's door
powered: the gate open, the door open into the passage. The cranes are put back when the player leaves the deck. Port 2345 (or
W7_PORT), one at a time.

usage: YARD=/bin/false .venv/bin/python -B dev_scripts/water_plant/play_ship_deck.py <rom, without .gba> <folder for pictures>"""
import sys

import w7_play as W
import w7_deck as D
import w7_cove as C

names = ["MAP_ROUTE312_ANCHORAGE", "MAP_MATT_SHIP_DECK", "MAP_MATT_SHIP_HOLD", "MAP_MATT_SHIP_PASSAGE", "VAR_REPEL_STEP_COUNT - VARS_START",
         "FLAG_MATT_SHIP_POWER_GATE", "FLAG_MATT_SHIP_POWER_DOOR", "VAR_TEMP_1 - VARS_START", "VAR_TEMP_2 - VARS_START",
         "TRAINER_FLAGS_START + TRAINER_GRUNT_MATT_SHIP_8", "TRAINER_FLAGS_START + TRAINER_GRUNT_MATT_SHIP_9"]
c = W.play.constants(names)
ANCHORAGE, DECK, HOLD, PASSAGE, REPEL, GATE, DOOR, T1, T2, WATCH, STACKS = c
G = W.start(sys.argv[1], sys.argv[2])
e = G.e


def wait_map(m):
    for _ in range(200):
        if W.here() == m and G.overworld() and not G.locked():
            e.frames(20)
            return
        e.frames(5)
    raise SystemExit("never got to %#x, at %s" % (m, G.where()))


def solid(x, y):
    return bool(W.cell(x, y) & 0xC00)


def check_places(a, b, gate=False, door=False):
    """every square of the deck as the proof's grid has it for crane places a and b: walkable or not, and its height"""
    g = D.grid_for({1: a, 2: b}, gate, door)
    bad = []
    for y in range(D.H):
        for x in range(D.W):
            lv = D.level(g.get((x, y)))
            if (lv is None) != solid(x, y) or (lv is not None and W.cell(x, y) >> 12 != lv):
                bad.append(((x, y), g.get((x, y)), hex(W.cell(x, y))))
    assert not bad, ("the deck differs from the proof's at places", a, b, bad[:6])


try:
    W.party()
    W.var(REPEL, 250)
    for f in (GATE, DOOR, WATCH):
        G.flag(f, 0)
    G.flag(STACKS, 1)

    # ---- the anchorage: on the landing at the foot of the ship's ladder, up it, down again, and up
    W.warp(ANCHORAGE, 0)
    assert G.where()[1:] == C.LANDING and not solid(*C.LANDING) and solid(C.LANDING[0], C.LANDING[1] - 1), (G.where(), hex(W.cell(*C.LANDING)))
    G.shot("anchorage_landing")
    print("the anchorage: on the landing at the foot of the ship's ladder,", C.LANDING, flush=True)
    for there, back in ((DECK, "up"), (ANCHORAGE, "down"), (DECK, "up")):
        W.enter(back)
        wait_map(there)
        assert G.where()[1:] == (D.ARRIVE if there == DECK else C.LANDING), G.where()
    print("up the ship's ladder to", D.ARRIVE, "on the deck, down to the landing and up again", flush=True)
    G.shot("deck_arrive")
    check_places(0, 0)
    print("up the ship's ladder onto the deck at", D.ARRIVE, "- every square as the proof has it", flush=True)

    # ---- the tower's door, unpowered, and the watch grunt
    W.walk_to(D.TOWER_DOOR[0], D.TOWER_DOOR[1] + 1, avoid={D.WATCH})
    said = W.read("UP")
    assert any("no power" in t for t in said), said
    print("the tower's door:", said[-1], flush=True)
    W.walk_to(32, 12)
    e.press("UP", hold=12, after=8)                                     # onto row 11, where the watch looks west
    G.fight("watch")
    G.talk_on("B")
    assert G.flag(WATCH), "the watch grunt"
    print("the watch grunt saw us and battled", flush=True)

    # ---- the proof's way across
    trail = []
    won, presses, steps, path, _, _ = D.solve(trail=trail)
    assert won
    W.walk_to(*D.ARRIVE)
    for how, (q, el, a, b), nxt in zip(path, trail, trail[1:]):
        if not how.startswith("press"):
            continue
        n = int(how[-1])
        W.walk_to(*q)
        said = W.read("DOWN")
        assert any("next yellow mark" in t for t in said), said
        assert (W.var(T1), W.var(T2)) == (nxt[2], nxt[3]), ("crane places", W.var(T1), W.var(T2), "not", nxt[2:])
        check_places(nxt[2], nxt[3])
        G.shot("deck_press_%d_%d%d" % (n, nxt[2], nxt[3]))
        print("crane %d's control at %s: its box moved; places now %s, the deck as the proof has it" % (n, q, nxt[2:]), flush=True)
    last = max(i for i, how in enumerate(path) if how.startswith("press")) + 1
    DIRS = {(0, -1): "UP", (0, 1): "DOWN", (-1, 0): "LEFT", (1, 0): "RIGHT"}
    for k, (a, b) in enumerate(zip(trail[last:], trail[last + 1:])):  # then the proof's own steps, up the ladders and over the tops
        if a[0] == b[0]:
            continue
        d = DIRS[(b[0][0] - a[0][0], b[0][1] - a[0][1])]
        if b[0] == D.HATCH:
            G.shot("deck_bow")
            W.enter(d.lower())
            break
        for _ in range(3):
            e.press(d, hold=12, after=12)
            e.frames(6)
            if G.where()[1:] == b[0]:
                break
        assert G.where()[1:] == b[0], ("stepped to", G.where(), "not", b[0], "at height", b[1])
    wait_map(HOLD)
    print("down the forward hatch into the hold, at", G.where()[1:], flush=True)

    # ---- back up with the gate and the door powered (the engine room's switchboard): the cranes are back where they started
    G.flag(GATE, 1)
    G.flag(DOOR, 1)
    W.walk_to(14, 3)
    W.enter("up")
    wait_map(DECK)
    assert G.where()[1:] == D.HATCH and (W.var(T1), W.var(T2)) == (0, 0), (G.where(), W.var(T1), W.var(T2))
    check_places(0, 0, gate=True, door=True)
    G.shot("deck_powered")
    print("up the hatch again, powered: the gate and the tower's door open, the cranes back at their first places", flush=True)
    trail = []
    won, presses, _, path, _, _ = D.solve(gate=True, start=D.HATCH, goal=D.ARRIVE, trail=trail)
    assert won
    DIRS = {(0, -1): "UP", (0, 1): "DOWN", (-1, 0): "LEFT", (1, 0): "RIGHT"}
    for how, a, b in zip(path, trail, trail[1:]):                   # aft again by the proof's way: its press, its steps
        if how.startswith("press"):
            said = W.read("DOWN")
            assert any("next yellow mark" in t for t in said) and (W.var(T1), W.var(T2)) == (b[2], b[3]), (said, W.var(T1), W.var(T2))
            continue
        if a[0] == b[0]:
            continue
        d = DIRS[(b[0][0] - a[0][0], b[0][1] - a[0][1])]
        for _ in range(3):
            e.press(d, hold=12, after=12)
            e.frames(6)
            if G.where()[1:] == b[0]:
                break
        assert G.where()[1:] == b[0], ("stepped to", G.where(), "not", b[0])
    print("aft from the hatch with the gate open: %d press, back at the ship's ladder" % presses, flush=True)
    W.walk_to(D.TOWER_DOOR[0], D.TOWER_DOOR[1] + 1)
    W.enter("up")
    wait_map(PASSAGE)
    print("through the tower's door into the passage, at", G.where()[1:], flush=True)
    print("PASS")
finally:
    G.shot("last")
