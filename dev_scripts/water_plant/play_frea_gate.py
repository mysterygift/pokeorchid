"""W7, Frea comes last: the Gym Guide in front of Inka City's Gym at every stage of the story, played in the headless emulator.

docs/orchid/water_plant.md, "Frea comes last". Each stage is set by its flags and VAR_WATER_PLANT_STATE, then the player comes into
Inka City by the Mart's door, walks up to the Gym and talks to whoever is in front of its door:
before the blackout, the blackout, the water limits without seven Badges and with them, after Courtney. Then with Matt beaten the
Guide has gone and the door leads into the Gym. Last, a save that has Frea's Badge but not Matt beaten finds the door clear too.
Port 2345 (or W7_PORT), one at a time.

usage: YARD=/bin/false .venv/bin/python -B dev_scripts/water_plant/play_frea_gate.py <rom, without .gba> <folder for pictures>"""
import os
import sys

import w7_play as W

names = ["MAP_INKA_CITY", "MAP_INKA_CITY_GYM", "VAR_REPEL_STEP_COUNT - VARS_START", "VAR_WATER_PLANT_STATE - VARS_START",
         "VAR_POWER_PLANT_STORY - VARS_START", "FLAG_POWER_PLANT_SAVED", "FLAG_INKA_CITY_LIGHTS_BACK", "FLAG_DESALINATION_PLANT_DESTROYED",
         "FLAG_KANTU_COURTNEY_DEFEATED", "FLAG_MATT_SHIP_DEFEATED", "FLAG_BADGE01_GET"]
c = W.play.constants(names)
INKA, GYM, REPEL, STATE, STORY, SAVED, LIGHTS, DESAL, COURTNEY, MATT, BADGE1 = c


def define(path, name):
    """a #define's number from a header the harness's constants() doesn't include"""
    for line in open(os.path.join(ROOT, path)):
        f = line.split()
        if f[:2] == ["#define", name]:
            return int(f[2], 0)
    raise SystemExit(name + " isn't in " + path)


ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
GUIDE = define("include/constants/map_event_ids.h", "LOCALID_INKA_GYM_GUIDE")
PETITION = define("include/constants/water_plant.h", "WATER_PLANT_PETITION")
COURTNEY_BEATEN = define("include/constants/water_plant.h", "WATER_PLANT_COURTNEY_BEATEN")
G = W.start(sys.argv[1], sys.argv[2])
e = G.e
MART_DOOR = 3                                     # Inka City's warp at the Mart's door, (31, 21), straight down the street from the Gym
DOOR, FRONT = (31, 13), (31, 14)


def badges(n):
    for i in range(8):
        G.flag(BADGE1 + i, int(i < n))


def stage(name, state, badge_count, saved=0, lights=0, courtney=0, matt=0):
    """set the story's flags, come into Inka City, walk up to the Gym's door: -> what the Guide says ([] if nobody's there)"""
    W.var(STATE, state)
    W.var(STORY, 0)
    G.flag(SAVED, saved)
    G.flag(LIGHTS, lights)
    G.flag(DESAL, lights)
    G.flag(COURTNEY, courtney)
    G.flag(MATT, matt)
    badges(badge_count)
    W.warp(INKA, MART_DOOR)
    e.press("DOWN", hold=10, after=30)
    W.walk_to(FRONT[0], FRONT[1] + 1)
    e.frames(30)
    here = [o for o in G.objects() if o[0] == GUIDE]
    said = W.read("UP")
    G.shot("guide_" + name)
    print("%-26s Guide %s: %s" % (name, "at %s" % (here[0][1:3],) if here else "gone", " / ".join(said) or "-"), flush=True)
    return here, said


try:
    W.party()
    W.var(REPEL, 250)

    here, said = stage("before the blackout", 0, 4)
    assert here and here[0][1:3] == FRONT and any("seven Badges" in t for t in said), said

    here, said = stage("the blackout", 0, 5, saved=1)
    assert here and any("cold store" in t for t in said), said

    here, said = stage("limits, five Badges", PETITION, 5, saved=1, lights=1)
    assert here and any("Gym's shut" in t for t in said), said

    here, said = stage("limits, seven Badges", PETITION, 7, saved=1, lights=1)
    assert here and any("next on Frea's list" in t for t in said), said

    here, said = stage("Courtney beaten", COURTNEY_BEATEN, 7, saved=1, lights=1, courtney=1)
    assert here and any("Marlin Co." in t for t in said), said

    for name, b, matt in (("Frea's Badge, no Matt", 8, 0), ("Matt beaten", 7, 1)):
        here, said = stage(name, COURTNEY_BEATEN, b, saved=1, lights=1, courtney=1, matt=matt)
        assert not here and not any("Frea" in t or "Gym" in t for t in said), (here, said)   # nobody there: only stale text, if any
        W.walk_to(*FRONT)
        W.enter("up")
        for _ in range(100):
            if W.here() == GYM and G.overworld():
                break
            e.frames(10)
        assert W.here() == GYM, G.where()
        G.shot("gym_in")
        print("%-26s in through the Gym's door, at %s" % (name, G.where()[1:]), flush=True)
    print("PASS")
finally:
    G.shot("last")
