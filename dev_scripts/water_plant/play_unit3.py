"""W7, Unit 3 at the Industrial Park, played in the headless emulator.

In from Unit 4, in the dark (as a cave before Flash). The dark grunt battles. The panel: lights on (the dark lifts), the lift on, and a
third thing refused. The lift up to the mezzanine; the whiteboard gives code 3; the lift down; up again and down the ladder; the
ladder's foot can't be climbed. The keypad with no power on the shutter, then the panel: lights off (dark again), shutter on; the
keypad opens the shutter, and it warps. Coming back in: the shutter still open, the panel as it was left. Port 2345, one at a time.

usage: YARD=/bin/false .venv/bin/python -B dev_scripts/water_plant/play_unit3.py <rom, without .gba> <folder for pictures>"""
import sys

import w7_play as W

ROOM, PATH = W.w7_proofs.unit3()
c = W.play.constants(["MAP_INDUSTRIAL_PARK_UNIT3", "MAP_INDUSTRIAL_PARK", "VAR_REPEL_STEP_COUNT - VARS_START", "FLAG_MARLIN_CODE_3",
                      "FLAG_MARLIN_UNIT1_DOOR", "FLAG_MARLIN_POWER_LIGHTS", "FLAG_MARLIN_POWER_LIFT", "FLAG_MARLIN_POWER_SHUTTER",
                      "TRAINER_FLAGS_START + TRAINER_GRUNT_MARLIN_5", "TRAINER_FLAGS_START + TRAINER_GRUNT_MARLIN_6"])
UNIT3, PARK, REPEL, CODE, DOOR, LIGHTS, LIFT, SHUTTER, BEAT5, BEAT6 = c
G = W.start(sys.argv[1], sys.argv[2])
e = G.e
ITEM = {"lights": 0, "lift": 1, "shutter": 2}


def power():
    return {k for k, f in (("lights", LIGHTS), ("lift", LIFT), ("shutter", SHUTTER)) if G.flag(f)}


def ride(d, to):
    """a lift or the ladder: read it, answer yes, and wait out the warp (the script ends a few frames before the warp starts)"""
    said = W.read(d)
    for _ in range(80):
        if G.where()[1:] == to and G.overworld() and not G.locked():
            break
        e.frames(5)
    e.frames(20)
    return said


def panel(k):
    W.walk_to(9, 9)
    said = W.menu("UP", ITEM[k])
    for _ in range(40):                                                 # the lights going out reload the room where you stand
        e.frames(5)
    while not (G.overworld() and not G.locked()):
        e.frames(5)
    return said


try:
    W.party()
    W.var(REPEL, 250)
    for f in (CODE, DOOR, LIGHTS, LIFT, SHUTTER, BEAT5):
        G.flag(f, 0)
    W.warp(UNIT3, 0)
    assert G.where()[1:] == (12, 17), G.where()
    assert W.flash() == 7, ("dark", W.flash())
    G.shot("unit3_dark")
    print("Unit 3: in from Unit 4, dark (flash level 7)", flush=True)

    W.walk_to(13, 11)                                                  # the dark grunt looks left along row 9
    W.walk_to(13, 10)
    e.press("UP", hold=12, after=8)
    G.fight("grunt_dark")
    G.talk_on("B")
    assert G.flag(BEAT5) and W.flash() == 7, "the dark grunt, and still dark after"
    print("the dark grunt: battled and beaten, still dark after", flush=True)

    said = panel("lights")
    assert power() == {"lights"} and W.flash() == 0, (said, power(), W.flash())
    G.shot("lights_on")
    said = panel("lift")
    assert power() == {"lights", "lift"}, said
    said = panel("shutter")
    assert power() == {"lights", "lift"} and any("third" in t for t in said), said
    print("the panel: lights on (light again), the lift on, a third thing refused:", said[-1], flush=True)

    W.walk_to(10, 2)
    ride("UP", (12, 3))
    assert G.where()[1:] == (12, 3) and W.cell(12, 3) >> 12 == 4, ("the lift up", G.where())
    W.walk_to(18, 2)
    said = W.read("UP")
    assert G.flag(CODE) and any("2741" in t for t in said), said
    G.shot("whiteboard")
    print("the lift up; the whiteboard: code 3", flush=True)
    W.walk_to(19, 4)                                                    # the mezzanine's grunt looks left along row 5
    e.press("DOWN", hold=12, after=8)
    G.fight("grunt_mezz")
    G.talk_on("B")
    assert G.flag(BEAT6) and W.cell(*G.where()[1:]) >> 12 == 4, "the mezzanine's grunt"
    print("the mezzanine's grunt: battled and beaten, still up on the mezzanine", flush=True)
    W.walk_to(12, 3)
    ride("LEFT", (10, 2))
    assert G.where()[1:] == (10, 2), ("the lift down", G.where())
    ride("UP", (12, 3))
    W.walk_to(24, 6)
    ride("DOWN", (24, 10))
    assert G.where()[1:] == (24, 10), ("down the ladder", G.where())
    said = W.read("UP")
    assert G.where()[1:] == (24, 10) and any("reach" in t for t in said), said
    print("the lift down, up again, the ladder down; its foot can't be climbed", flush=True)

    W.walk_to(3, 2)
    said = W.read("UP")
    assert not G.flag(DOOR) and any("no power" in t for t in said), said
    said = panel("lights")
    assert power() == {"lift"} and W.flash() == 7, (said, W.flash())
    said = panel("shutter")
    assert power() == {"lift", "shutter"}, said
    G.shot("dark_again")
    W.walk_to(3, 2)
    said = W.read("UP")
    assert G.flag(DOOR) and not W.cell(1, 1) & 0xC00 and not W.cell(2, 1) & 0xC00, said
    print("the keypad: no power at first; then lights off, shutter on:", said[-1], flush=True)
    W.walk_to(2, 2)
    W.enter("up")
    assert W.here() != UNIT3, ("through the shutter", G.where())
    print("through the shutter to", G.where(), flush=True)          # the park until Unit 1 is built
    W.warp(UNIT3, 0)
    assert not W.cell(1, 1) & 0xC00 and power() == {"lift", "shutter"} and W.flash() == 7, "coming back"
    print("in again: the shutter open, the panel as it was left, dark", flush=True)
    print("PASS")
finally:
    G.shot("last")
