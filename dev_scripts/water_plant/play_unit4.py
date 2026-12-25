"""W7, Unit 4 at the Industrial Park, played in the headless emulator.

In from Unit 2's door. The proved route (w7_proofs.py), pressed one direction at a time: after each press, where the player stops is where
the proof says (the belts carry them; a ride ends at its landing). The lever twice, each time checking the belts' squares changed. The
crate gives code 2; the keypad opens the door to Unit 3. A battle with the south grunt keeps the belts turned round. Leaving puts them back.
Port 2345, one emulator at a time.

usage: YARD=/bin/false .venv/bin/python -B dev_scripts/water_plant/play_unit4.py <rom, without .gba> <folder for pictures>"""
import sys

import w7_play as W
import w7_belts as B

ROOM, ROWS, SOLVED = W.w7_proofs.unit4()
c = W.play.constants(["MAP_INDUSTRIAL_PARK_UNIT2", "MAP_INDUSTRIAL_PARK_UNIT4", "VAR_REPEL_STEP_COUNT - VARS_START", "FLAG_MARLIN_CODE_2",
                      "FLAG_MARLIN_UNIT3_DOOR", "FLAG_TEMP_MARLIN_TURNED", "TRAINER_FLAGS_START + TRAINER_GRUNT_MARLIN_3",
                      "TRAINER_FLAGS_START + TRAINER_GRUNT_MARLIN_4", "FLAG_MARLIN_UNIT4_DOOR"])
UNIT2, UNIT4, REPEL, CODE, DOOR, TURNED, BEAT3, BEAT4, DOOR4 = c
G = W.start(sys.argv[1], sys.argv[2])
e = G.e
g = B.cells(ROWS)
BELT = sorted(q for q, ch in g.items() if ch in "<>^v")


def belts():
    return [W.cell(*q) & 0x3FF for q in BELT]


def battle():
    """the south grunt, in the booth's lane, with the belts turned round: they stay turned round after; then back to the lever"""
    turned = belts()
    G.flag(BEAT4, 0)
    W.walk_to(13, 13, BELT)
    e.press("DOWN", hold=12, after=8)
    G.fight("grunt_south")
    G.talk_on("B")
    assert G.flag(BEAT4) and belts() == turned and G.flag(TURNED), "after the battle"
    print("the south grunt: battled and beaten, the belts still turned round", flush=True)
    W.walk_to(7, 15, BELT)
    return True


try:
    W.party()
    W.var(REPEL, 250)
    for f in (CODE, DOOR, TURNED):
        G.flag(f, 0)
    G.flag(BEAT3, 1), G.flag(BEAT4, 1)                         # out of the way of the route; the south grunt is fought on it, below
    W.warp(UNIT4, 0)
    assert G.where()[1:] == (2, 2), ("in at", G.where())
    G.flag(DOOR4, 1)
    W.enter("up")                                                     # back out to Unit 2 the way you came, and in again
    assert W.here() == UNIT2, ("back out to Unit 2", G.where())
    W.enter("up")
    assert W.here() == UNIT4 and G.where()[1:] == (2, 2), ("in again from Unit 2", G.where())
    print("Unit 4: out to Unit 2 by the door you came in, and in again", flush=True)
    G.shot("unit4_in")
    first = belts()
    print("Unit 4: in from Unit 2's door at (2, 2)", flush=True)
    (x, y), lever, fought = (2, 2), 0, False
    for n, how in enumerate(SOLVED["path"]):
        if how == "PULL":
            said = W.read("LEFT")
            lever ^= 1
            assert G.flag(TURNED) == lever and any("turned round" in t for t in said), said
            assert (belts() != first) == bool(lever), "the belts' squares didn't change"
            G.shot("lever_%d" % lever)
            print("the lever: pulled, belts %s" % ("turned round" if lever else "back as they were"), flush=True)
            if lever and not fought:
                fought = battle()
            continue
        d = how.split()[0]
        r = B.step(g, x, y, W.D[d], lever)
        want = (r[0], r[1]) if r else (x, y)
        e.press(d.upper(), hold=12, after=8)
        got = W.still()[1:]
        assert got == want, ("move %d, %s from %s: at %s, not %s" % (n, how, (x, y), got, want))
        x, y = want
        if g.get((x, y)) == "C" and not G.flag(CODE):
            dx, dy = ROOM.crate[0] - x, ROOM.crate[1] - y
            said = W.read({(0, -1): "UP", (0, 1): "DOWN", (-1, 0): "LEFT", (1, 0): "RIGHT"}[(dx, dy)])
            assert G.flag(CODE) and any("6082" in t for t in said), said
            G.shot("crate")
            print("the crate: code 2, at", (x, y), flush=True)
    assert G.flag(CODE), "the route never reached the crate"
    print("the route: all %d moves land where the proof says, %d rides" % (len(SOLVED["path"]), SOLVED["rides"]), flush=True)
    W.walk_to(24, 2, BELT)
    said = W.read("UP")
    assert G.flag(DOOR) and not W.cell(24, 1) & 0xC00, said
    G.shot("door_open")
    print("the keypad:", said[-1], flush=True)

    assert fought, "the south grunt's battle never came"
    W.warp(UNIT2, 0)                                                 # leave, and come back in
    W.warp(UNIT4, 0)
    assert belts() == first and not G.flag(TURNED), "the belts after leaving"
    assert not W.cell(24, 1) & 0xC00, "the door shut again"
    print("in again: the belts back as they were, the door still open", flush=True)
    print("PASS")
finally:
    G.shot("last")
