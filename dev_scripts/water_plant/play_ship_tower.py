"""W7, Matt's ship, the tower: the passage, the cabins, the canteen and the bridge, played in the headless emulator.

Up the stairs from the engine room with the stairs' shutter on (as the engine room's proof's wrong way): the tower's door shut. The
first mate's cabin: the chart, the key card. The canteen in the dark (flash level 7): the cook can't cook, the doorway behind the
galley can't be found. Then the switches as the right way leaves them (the shutter off, the tower's door and the lights on): the
passage's stairs down shut and its door out open; the canteen lit, the cook heals, the doorway open. Up to the bridge: the first
mate sees the player and battles; Matt battles, leaves by the wing door, and the story's flag is set. Back down to the canteen.
The passage's and canteen's grunts count as beaten. Port 2345, one at a time.

usage: YARD=/bin/false .venv/bin/python -B dev_scripts/water_plant/play_ship_tower.py <rom, without .gba> <folder for pictures>"""
import sys

import w7_play as W

names = ["MAP_MATT_SHIP_PASSAGE", "MAP_MATT_SHIP_CABINS", "MAP_MATT_SHIP_CANTEEN", "MAP_MATT_SHIP_BRIDGE", "VAR_REPEL_STEP_COUNT - VARS_START",
         "FLAG_MATT_SHIP_POWER_SHUTTER", "FLAG_MATT_SHIP_POWER_DOOR", "FLAG_MATT_SHIP_POWER_GATE", "FLAG_MATT_SHIP_POWER_LIGHTS",
         "FLAG_MATT_SHIP_KEY_CARD", "FLAG_MATT_SHIP_DEFEATED", "FLAG_HIDE_MATT_SHIP_MATT",
         "TRAINER_FLAGS_START + TRAINER_MATT_SHIP_FIRST_MATE", "TRAINER_FLAGS_START + TRAINER_MATT_SHIP"] + \
        ["TRAINER_FLAGS_START + TRAINER_GRUNT_MATT_SHIP_%d" % i for i in (4, 5, 6, 7)]
c = W.play.constants(names)
PASSAGE, CABINS, CANTEEN, BRIDGE, REPEL, SHUT, DOOR, GATE, LIGHTS, CARD, BEATEN, HIDE, BEAT_MATE, BEAT_MATT = c[:14]
GRUNTS = c[14:]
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


try:
    W.party()
    W.var(REPEL, 250)
    for f in (DOOR, GATE, LIGHTS, CARD, BEATEN, HIDE, BEAT_MATE, BEAT_MATT):
        G.flag(f, 0)
    G.flag(SHUT, 1)
    for f in GRUNTS:
        G.flag(f, 1)

    # ---- up the stairs with the shutter on
    W.warp(PASSAGE, 0)
    assert G.where()[1:] == (16, 2) and not solid(16, 2) and solid(1, 11), (G.where(), solid(16, 2), solid(1, 11))
    e.press("LEFT", hold=12, after=20)
    G.shot("passage")
    W.walk_to(2, 11)
    said = W.read("LEFT")
    assert any("no power" in t for t in said), said
    print("the passage, up from the engine room: the stairs open, the tower's door shut:", said[-1], flush=True)

    # ---- the first mate's cabin
    W.walk_to(7, 10)
    W.enter("up")
    wait_map(CABINS)
    assert G.where()[1:] == (13, 7), G.where()
    W.walk_to(13, 4)
    said = W.read("LEFT")
    assert any("ringed in red" in t for t in said), said
    W.walk_to(15, 4)
    said = W.read("UP")
    assert G.flag(CARD) and any("key card" in t for t in said), said
    said = W.read("UP")
    assert any("Nobody has made" in t for t in said), said
    print("the first mate's cabin: the chart, the key card:", said[-1], flush=True)
    G.shot("cabin")
    W.walk_to(13, 6)
    W.enter("down")
    W.enter("down")
    wait_map(PASSAGE)
    assert G.where()[1:] == (7, 10), G.where()

    # ---- the canteen in the dark
    W.walk_to(13, 10)
    W.enter("up")
    wait_map(CANTEEN)
    assert G.where()[1:] == (7, 10) and W.flash() == 7 and solid(10, 4), (G.where(), W.flash())
    G.shot("canteen_dark")
    W.walk_to(5, 6)
    said = W.read("UP")
    assert any("cookers went off" in t for t in said), said
    W.walk_to(10, 5)
    said = W.read("UP")
    assert any("pitch dark" in t for t in said), said
    print("the canteen, dark: the cook can't cook, the doorway can't be found:", said[-1], flush=True)

    # ---- the right way: the shutter off, the tower's door and the lights on (the engine room's play works the switchboard)
    G.flag(SHUT, 0)
    G.flag(DOOR, 1)
    G.flag(LIGHTS, 1)
    W.walk_to(7, 10)
    W.enter("down")
    wait_map(PASSAGE)
    assert solid(16, 2) and not solid(1, 11), "the passage's stairs down shut, its door out open"
    W.walk_to(13, 10)
    W.enter("up")
    wait_map(CANTEEN)
    assert W.flash() == 0 and not solid(10, 4), ("lit, and the doorway open", W.flash())
    G.shot("canteen_lit")
    W.walk_to(5, 6)
    said = W.read("UP")
    assert any("bilge" in t for t in said), said
    print("the canteen, lit: the cook heals, the doorway is open:", said[0], flush=True)

    # ---- the bridge
    W.walk_to(10, 5)
    W.enter("up")
    wait_map(BRIDGE)
    assert G.where()[1:] in ((9, 9), (10, 9)), G.where()
    G.shot("bridge")
    e.press("UP", hold=12, after=8)                                     # onto row 8, where the first mate looks
    G.fight("first_mate")
    G.talk_on("B")
    assert G.flag(BEAT_MATE), "the first mate"
    print("the first mate saw us and battled", flush=True)
    W.walk_to(13, 5)
    G.face("UP")
    e.press("A", after=30)
    G.fight("matt")
    G.talk_on("B")
    matt = [o for o in G.objects() if o[0] < 0xF0 and (o[1], o[2]) in ((13, 4), (14, 4))]
    assert G.flag(BEAT_MATT) and G.flag(BEATEN) and G.flag(HIDE) and not matt, (G.objects(),)
    G.shot("matt_gone")
    print("Matt: battled and beaten; he's gone by the wing door, FLAG_MATT_SHIP_DEFEATED set", flush=True)
    W.walk_to(9, 8)
    W.enter("down")
    W.enter("down")
    wait_map(CANTEEN)
    assert G.where()[1:] == (10, 5), G.where()
    print("back down the stairs to the canteen, at", G.where()[1:], flush=True)
    print("PASS")
finally:
    G.shot("last")
