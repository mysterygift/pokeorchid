"""W7, Matt's ship below decks: the hold, the pump room and the engine room, played in the headless emulator.

The hold: in by the ladder from the forward hatch; the grunt steps out of the aisle; the three drums pushed as w7_proofs.py (hold) has
them; down the grating to the pump room. The pump room: the three turns as w7_proofs.py (pump), each from a square beside its handwheel;
the watertight door shut before, open after; through it to the engine room. The engine room: a generator won't start before the
inlet has water (checked first, with the valves put back); all three started; the stairs' shutter takes all three (its square opens), the
lights are refused with it on; the shutter off (its square shuts), the tower's door and the lights on, the gate refused; a generator
can't stop while they draw on it; back down to the pump room. The Trainers are counted as beaten (their battles are played in the
warehouses' plays). Port 2345, one at a time.

usage: YARD=/bin/false .venv/bin/python -B dev_scripts/water_plant/play_ship_below.py <rom, without .gba> <folder for pictures>"""
import sys

import w7_play as W

HOLD_PUSHES = W.w7_proofs.hold()["path"]
_, PUMP_PATH = W.w7_proofs.pump()
names = ["MAP_MATT_SHIP_HOLD", "MAP_MATT_SHIP_PUMP_ROOM", "MAP_MATT_SHIP_ENGINE_ROOM", "VAR_REPEL_STEP_COUNT - VARS_START",
         "FLAG_MATT_SHIP_GEN_1", "FLAG_MATT_SHIP_GEN_2", "FLAG_MATT_SHIP_GEN_3", "FLAG_MATT_SHIP_POWER_SHUTTER", "FLAG_MATT_SHIP_POWER_DOOR",
         "FLAG_MATT_SHIP_POWER_GATE", "FLAG_MATT_SHIP_POWER_LIGHTS"] + ["FLAG_MATT_SHIP_VALVE_%d" % i for i in range(6)] + \
        ["TRAINER_FLAGS_START + TRAINER_GRUNT_MATT_SHIP_%d" % i for i in (1, 2, 3)]
c = W.play.constants(names)
HOLD, PUMP, ENGINE, REPEL = c[:4]
GENS, (SHUT, DOOR, GATE, LIGHTS), VALVES, BEATEN = c[4:7], c[7:11], c[11:17], c[17:]
G = W.start(sys.argv[1], sys.argv[2])
e = G.e
D = {"up": "UP", "down": "DOWN", "left": "LEFT", "right": "RIGHT"}
BY = {(0, -1): "DOWN", (0, 1): "UP", (-1, 0): "RIGHT", (1, 0): "LEFT"}


def wait_map(m):
    for _ in range(200):
        if W.here() == m and G.overworld() and not G.locked():
            e.frames(20)
            return
        e.frames(5)
    raise SystemExit("never got to %#x, at %s" % (m, G.where()))


def next_to(q, avoid=()):
    """walk to a free square beside q (a handwheel, a panel) and say which way it is from there"""
    for dx, dy in ((0, 1), (1, 0), (-1, 0), (0, -1)):
        s = (q[0] + dx, q[1] + dy)
        if W.cell(*s) & 0xC00 or s in avoid:
            continue
        try:
            W.walk_to(*s)
            return BY[(dx, dy)]
        except AssertionError:
            continue
    raise SystemExit("nowhere to stand by %s" % (q,))


try:
    W.party()
    W.var(REPEL, 250)
    for f in GENS + [SHUT, DOOR, GATE, LIGHTS] + VALVES:
        G.flag(f, 0)
    for f in BEATEN:
        G.flag(f, 1)

    # ---- the hold
    W.warp(HOLD, 0)
    assert G.where()[1:] == (14, 2), G.where()
    e.press("DOWN", hold=12, after=20)
    G.shot("hold_in")
    W.walk_to(10, 5)                                                    # the grunt in the aisle below: he goes down and out of it
    said = W.read("DOWN")
    e.frames(60)
    grunt = [o for o in G.objects() if o[0] < 0xF0 and (o[1], o[2]) == (11, 8)]
    assert any("enough" in t for t in said) and grunt, (said, G.objects())
    print("the hold: in by the ladder; the grunt let us by:", said[-1], flush=True)
    for (x, y), d in HOLD_PUSHES:                                       # stand behind the drum, walk into it
        dx, dy = W.D[d]
        W.walk_to(x - dx, y - dy)
        e.press(D[d], hold=12, after=40)
        e.frames(30)
        drums = {(o[1], o[2]) for o in G.objects() if o[0] < 0xF0}
        assert (x + dx, y + dy) in drums, ("the drum at", (x, y), "didn't go", d, drums)
    print("the drums pushed:", HOLD_PUSHES, flush=True)
    G.shot("hold_pushed")
    W.walk_to(7, 11)
    W.enter("down")
    wait_map(PUMP)
    assert G.where()[1:] == (29, 19), G.where()
    print("down the grating to the pump room, at", G.where()[1:], flush=True)

    # ---- the pump room
    e.press("UP", hold=12, after=20)
    assert W.cell(12, 1) & 0xC00, "the watertight door should be shut"
    for k, (q, v) in enumerate(PUMP_PATH):
        d = next_to(q)
        said = W.read(d)
        assert G.flag(VALVES[v]) == (sum(1 for _, u in PUMP_PATH[:k + 1] if u == v) % 2), ("valve", v, said)
        print("turned valve %d at %s: %s" % (v + 1, q, said[-1] if said else ""), flush=True)
    assert not W.cell(12, 1) & 0xC00 and any("door clanks open" in t for t in said), said
    G.shot("pump_open")
    said = W.read(next_to(PUMP_PATH[-1][0]))
    assert any("leave this alone" in t for t in said), said
    print("the door is open; the wheels are left alone now:", said[-1], flush=True)
    W.walk_to(12, 2)
    W.enter("up")
    wait_map(ENGINE)
    assert G.where()[1:] in ((10, 14), (11, 14)), G.where()
    print("through the watertight door to the engine room, at", G.where()[1:], flush=True)

    # ---- the engine room
    e.press("UP", hold=12, after=20)
    for f in VALVES:                                                    # no cooling water: the generator won't start
        G.flag(f, 0)
    W.walk_to(4, 6)
    said = W.read("UP")
    assert not G.flag(GENS[0]) and any("dry" in t for t in said), said
    for k, f in enumerate(PUMP_PATH):                                   # the valves back as they were left
        G.flag(VALVES[f[1]], G.flag(VALVES[f[1]]) ^ 1)
    print("generator 1 refused with the inlet dry:", said[-1], flush=True)
    for n, x in ((0, 4), (1, 10), (2, 16)):
        W.walk_to(x, 6)
        W.read("UP")
        assert G.flag(GENS[n]), ("generator", n + 1)
    print("all three generators running", flush=True)

    def board(item):
        W.walk_to(1, 3)
        return W.menu("UP", item)
    said = board(0)
    assert G.flag(SHUT) and not W.cell(0, 9) & 0xC00, ("the shutter", said)
    said = board(3)
    assert not G.flag(LIGHTS) and any("power" in t for t in said), said
    print("the shutter on (its square open); the lights refused with it:", said[-1], flush=True)
    G.shot("engine_shutter")
    said = board(0)
    assert not G.flag(SHUT) and W.cell(0, 9) & 0xC00, ("the shutter off", said)
    board(1)
    board(3)
    assert G.flag(DOOR) and G.flag(LIGHTS), "the door and the lights"
    said = board(2)
    assert not G.flag(GATE) and any("power" in t for t in said), said
    print("the shutter off (shut again); the tower's door and the lights on; the gate refused", flush=True)
    W.walk_to(10, 6)
    said = W.read("UP")
    assert G.flag(GENS[1]) and any("drawing on it" in t for t in said), said
    print("generator 2 can't stop while they draw on it:", said[-1], flush=True)
    W.walk_to(10, 13)
    W.enter("down")                                                     # onto the arrow mat, then down it
    W.enter("down")
    wait_map(PUMP)
    assert G.where()[1:] in ((12, 1), (12, 2)), G.where()             # through the door, and a step out of it
    print("back down to the pump room's door, at", G.where()[1:], flush=True)
    print("PASS")
finally:
    G.shot("last")
