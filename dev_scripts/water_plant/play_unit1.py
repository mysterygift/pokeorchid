"""W7, Unit 1 and its office at the Industrial Park, played in the headless emulator.

In from Unit 3's fire door, and back out through it and in again (never locked in). The way-in grunt battles. Control 1: the container
goes onto the stairs' landing. Out onto the floor; the floor grunt battles at control 2; control 2: the container closes the passage
from the way in, and the stairs are clear. Up to the office: the papers refused before the foreman, the foreman battled, the papers
taken, the front shutter's switch. Down again: the container still clear of the stairs. Out of the front shutter onto the park, and
back in through it. Port 2345, one at a time.

usage: YARD=/bin/false .venv/bin/python -B dev_scripts/water_plant/play_unit1.py <rom, without .gba> <folder for pictures>"""
import re
import sys

import w7_play as W

ROOM, PATH = W.w7_proofs.unit1()
c = W.play.constants(["MAP_INDUSTRIAL_PARK_UNIT1", "MAP_INDUSTRIAL_PARK_UNIT1_OFFICE", "MAP_INDUSTRIAL_PARK_UNIT3", "MAP_INDUSTRIAL_PARK",
                      "VAR_REPEL_STEP_COUNT - VARS_START", "VAR_TEMP_1 - VARS_START", "FLAG_MARLIN_UNIT1_DOOR", "FLAG_MARLIN_OFFICE_REACHED",
                      "FLAG_MARLIN_FRONT_OPEN", "FLAG_MARLIN_SHIP_PAPERS", "TRAINER_FLAGS_START + TRAINER_GRUNT_MARLIN_7",
                      "TRAINER_FLAGS_START + TRAINER_GRUNT_MARLIN_8", "TRAINER_FLAGS_START + TRAINER_MARLIN_FOREMAN",
                      "VAR_WATER_PLANT_STATE - VARS_START"])
UNIT1, OFFICE, UNIT3, PARK, REPEL, BAY, DOOR3, REACHED, FRONT, PAPERS, BEAT7, BEAT8, BEATF, STAGE = c
STAGE6 = int(re.search(r"#define WATER_PLANT_COURTNEY_BEATEN\s+(\d+)", open(W.play.I.ROOT + "/include/constants/water_plant.h").read()).group(1))
G = W.start(sys.argv[1], sys.argv[2])
e = G.e
SOLID = 0xC00


def solid(x, y):
    return bool(W.cell(x, y) & SOLID)


def bay():
    """which bay the container stands in, read off the map's collision: 0 the corridor, 1 the landing, 2 the passage"""
    got = [k for k, (x, y) in enumerate(((13, 4), (13, 2), (15, 4))) if all(solid(x + i, y + j) for i in (0, 1) for j in (0, 1))]
    assert len(got) == 1 and got[0] == W.var(BAY), ("the container", got, W.var(BAY))
    return got[0]


def mat(x, y):
    """out by a doormat, as in any building: onto it, then down once more"""
    m = W.here()
    W.walk_to(x, y - 1)
    for _ in range(3):
        W.enter("down")
        if W.here() != m:
            return


def crane(x, y):
    W.walk_to(x, y)
    said = W.read("UP")
    e.frames(30)
    return said


try:
    W.party()
    W.var(REPEL, 250)
    W.var(STAGE, STAGE6)
    for f in (REACHED, FRONT, PAPERS, BEAT7, BEAT8, BEATF):
        G.flag(f, 0)
    G.flag(DOOR3, 1)
    W.warp(UNIT1, 2)
    assert W.here() == UNIT1 and G.where()[1:] == (26, 2), G.where()
    assert bay() == 0 and solid(4, 19) and solid(5, 19), "the container in the corridor, the front shut"
    G.shot("unit1_in")
    W.enter("up")
    assert W.here() == UNIT3, ("back out to Unit 3", G.where())
    W.enter("up")
    assert W.here() == UNIT1 and bay() == 0, ("in again from Unit 3", G.where())
    print("Unit 1: in from Unit 3, out to it and in again; the container in the corridor, the front shut", flush=True)

    W.walk_to(17, 7)                                                      # the way-in grunt looks left along row 6
    e.press("UP", hold=12, after=8)
    G.fight("grunt_way")
    G.talk_on("B")
    assert G.flag(BEAT8), "the way-in grunt"
    said = crane(22, 8)
    assert bay() == 1 and not solid(13, 4) and solid(13, 2), said
    G.shot("crane_landing")
    print("control 1: the way-in grunt beaten; the container onto the stairs' landing:", said[-1], flush=True)

    W.walk_to(9, 13, avoid={(10, 13), (10, 14)})                         # the floor grunt looks up column 10
    e.press("RIGHT", hold=12, after=8)
    G.fight("grunt_floor")
    G.talk_on("B")
    assert G.flag(BEAT7) and G.where()[1:] == (10, 13), ("the floor grunt", G.where())
    said = crane(10, 13)
    assert bay() == 2 and not solid(13, 2) and solid(15, 4), said
    G.shot("crane_passage")
    print("control 2: the floor grunt beaten; the container into the passage, the stairs clear", flush=True)

    W.walk_to(13, 2)
    W.enter("up")
    assert W.here() == OFFICE and G.flag(REACHED), ("up to the office", G.where())
    W.walk_to(6, 5)
    said = W.read("UP")
    assert not G.flag(PAPERS) and any("before you can read" in t for t in said), said
    W.walk_to(5, 2)
    G.face("RIGHT")
    e.press("A", after=30)
    G.fight("foreman")
    G.talk_on("B")
    assert G.flag(BEATF), "the foreman"
    W.walk_to(6, 5)
    said = W.read("UP")
    assert G.flag(PAPERS) and any("Wavebreak" in t for t in said), said
    W.walk_to(9, 2)
    said = W.read("UP")
    assert G.flag(FRONT), said
    G.shot("office")
    print("the office: the papers refused, the foreman beaten, the papers taken, the front shutter raised", flush=True)

    mat(5, 8)
    assert W.here() == UNIT1 and G.where()[1:] == (13, 2) and bay() == 2, ("down again", G.where())
    assert not solid(4, 19), "the front open"
    mat(4, 19)
    assert W.here() == PARK, ("out onto the park", G.where())
    raised = [W.cell(x, y) & 0x3FF for x, y in ((6, 8), (7, 8), (6, 9), (7, 9))]
    assert raised == [0x3AD, 0x3AE, 0x2DB, 0x2DB], ("Unit 1's shutter raised, from the park", [hex(r) for r in raised])
    G.shot("park")
    _, x, y = G.where()
    for q in ((x + 1, y), (x - 1, y), (x, y + 1), (x + 1, y + 1)):         # out of the follower's way, then back in
        try:
            W.walk_to(*q)
            break
        except AssertionError:
            continue
    W.walk_to(x, y)
    W.enter("up")
    assert W.here() == UNIT1 and bay() == 2 and not solid(4, 19), ("in again by the front", G.where())
    print("down again: the stairs still clear; out of the front onto the park at", (x, y), "and in again", flush=True)
    print("PASS")
finally:
    G.shot("last")
