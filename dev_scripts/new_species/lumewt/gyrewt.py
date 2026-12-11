#!/usr/bin/env python3
"""Gyrewt: the Spiral Newt Pokemon (Lumewt's evolution). Drawn from the 2011 'Chameleon
Pokemon (stage 2)' concept sheet the owner is studying, recast as a newt.

    .venv/bin/python dev_scripts/new_species/lumewt/gyrewt.py OUTDIR

Signature: its tail coils into a huge flat spiral (a lavender disc with a teal band) that stands
taller than its head; that coil is the poison sac. Cyan spiral horns that glow in the dark, a
magenta mask and collar, a long pale flat snout, legs with swirl marks and two striped toes.
"""
import math
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "..", "..", "..", ".claude", "skills", "gen3-pokemon-sprites",
                                "scripts"))
sys.path.insert(0, HERE)
from spritekit import Design  # noqa: E402
from model3d import Model  # noqa: E402
import common  # noqa: E402

d = Design("Gyrewt")
d.ramp("teal", "#3a9eb0")
d.ramp("lav", "#c4b8ec", n=3, outline=False)
d.ramp("horn", "#18d8c8", n=3, outline=False)
d.ramp("mag", "#d05898", n=2, outline=False)
d.color("ring", "#38c060")
d.color("iris", "#f0e030")
d.shiny_ramp("teal", "#3a5ab8")
d.shiny_ramp("horn", "#f0c040")
d.refs = ["kecleon", "houndoom", "ampharos"]
d.footprint = "claw"
d.meta = {
    "name": "Gyrewt", "category": "Spiral Newt", "types": ["POISON", "DARK"],
    "abilities": ["POISON_TOUCH", "ILLUMINATE", "MERCILESS"],
    "stats": {"hp": 80, "atk": 98, "def": 75, "spa": 65, "spd": 80, "spe": 82},
    "chain": 2, "stage": 1,
    "catchRate": 75, "expYield": 172, "growthRate": "MEDIUM_SLOW",
    "eggGroups": ["WATER_1", "MONSTER"], "genderFemale": 50, "eggCycles": 20,
    "height": 13, "weight": 368, "bodyColor": "BLUE",
    "dex": "The spiral on its tail is a sac of venom.\nIts horns give off a faint glow, and\n"
           "Moongrove's boatmen follow them home\nthrough the marsh on moonless nights.",
    "biome": "mangrove (night)", "maps": ["MoongroveMarsh"], "levels": [28, 32],
    "role": "physical Poison/Dark attacker; Sucker Punch + Poison Jab",
    "frontAnim": "ANIM_V_SHAKE_TWICE", "backAnim": "BACK_ANIM_JOLT_RIGHT",
    "levelUp": [[0, "POISON_TAIL"], [1, "LICK"], [1, "POISON_STING"], [1, "FLASH"],
                [1, "QUICK_ATTACK"], [12, "BITE"], [16, "POISON_FANG"], [20, "CONFUSE_RAY"],
                [24, "SUCKER_PUNCH"], [33, "POISON_JAB"], [38, "TOXIC"],
                [43, "CRUNCH"], [48, "GUNK_SHOT"], [54, "COIL"]],
}

TEAL_DARK = "teal:0"
RINGS = {"K": "mag:0", "G": "ring", "Y": "iris", "B": TEAL_DARK}

m = Model()
for p, r in (("coil", "lav"), ("band", "teal"), ("legs", "teal"), ("toes", "lav"),
             ("body", "teal"), ("horns", "horn"), ("head", "teal"), ("snout", "lav")):
    m.part(p, r, **({"cover": 0.3} if p == "band" else {}))

# -- the coiled tail: a tall lavender disc with a teal spiral band on both faces
CC, CR = (-6.6, 15.8, -0.6), (9.0, 9.8, 2.2)
m.ellipsoid("coil", CC, CR)
for side in (1, -1):
    pts = common.on_disc(common.spiral(CC, 7.0, 2.1, 0, start=-100, shrink=0.9, cw=False),
                         CC, CR, side, lift=-0.1)
    n = len(pts)
    m.tube("band", pts, [1.15 * (1 - 0.35 * i / n) for i in range(n)], flat=0.4,
           flat_axis="side")


def toes(mm, name, hip, foot):
    x, y, z = foot
    for dz in (0.55, -0.55):
        mm.cone("toes", (x + 0.4, 0.8, z + dz), (x + 2.6, 0.25, z + dz * 1.5), 0.75)
        mm.paint("toetip_%s_%d" % (name, dz > 0), "toes", "mag", (x + 2.5, 0.4, z + dz * 1.5),
                 (0.7, 0.9, 0.9))
        mm.paint("toering_%s_%d" % (name, dz > 0), "toes", "mag", (x + 1.4, 0.6, z + dz * 1.2),
                 (0.25, 1.0, 1.0))
    # a swirl on the thigh
    sc = (hip[0], hip[1] - 2.2, hip[2] + (2.25 if hip[2] > 0 else -2.25))
    mm.mouth(common.spiral(sc, 1.3, 1.2, sc[2], start=-90, shrink=0.8, n=18), TEAL_DARK)


# -- four legs: thick thighs, thin shins, crouched and splayed
m.legs4("legs", front_x=5.4, hind_x=-4.4, z=3.9, top_y=7.5, radii=(2.6, 1.5, 1.15),
        foot_kind=None, inside=toes)

# -- body: barrel + chest, lavender belly and a cloud-shaped chest patch
m.ellipsoid("body", (0.2, 9.6, 0), (6.4, 5.2, 4.8))
m.ellipsoid("body", (5.4, 10.6, 0), (4.0, 4.8, 4.4))
m.paint("belly", "body", "lav", (1.0, 5.6, 0), (7.0, 3.0, 5.0))
m.paint("chest", "body", "lav", (8.4, 10.0, 1.0), (2.4, 3.6, 3.2))
m.paint("chest2", "body", "lav", (7.6, 7.4, 2.4), (2.2, 2.0, 2.4))

# -- head on a short neck with a magenta collar
with m.joint("head", (6.5, 13.0, 0)):
    m.tube("head", [(5.6, 12.4, 0), (8.2, 15.0, 0)], [3.0, 2.8])
    m.paint("collar", "head", "mag", (7.2, 13.6, 0), (0.7, 3.2, 3.6), rot=(0, -40, 0))
    HC, HR = (10.2, 16.6, 0), (3.6, 3.1, 3.0)
    m.ellipsoid("head", HC, HR)
    m.tube("snout", [(10.4, 15.0, 0), (13.8, 14.2, 0), (18.0, 13.0, 0)], [2.4, 1.6, 0.2],
           flat=0.45, flat_axis="up")
    # magenta mask: around the eye, down to the snout and back over the brow
    EYE = m.on(HC, HR, 48, 2)
    m.paint("mask", "head", "mag", EYE, (1.6, 1.7, 1.6), mirror=True)
    m.paint("mask2", "head", "mag", m.on(HC, HR, 28, -22), (1.4, 0.6, 1.4), mirror=True)
    m.paint("mask3", "head", "mag", m.on(HC, HR, 80, 34), (2.2, 0.6, 1.4), rot=(0, 25, 0),
            mirror=True)
    common.target_eye(m, EYE, 6, RINGS)
    # cyan spiral horns: flat shell-like discs behind the eyes, pointed at the top
    for side in (1, -1):
        hc, hr = (5.8, 19.8, side * 3.2), (4.4, 4.4, 1.0)
        m.ellipsoid("horns", hc, hr)
        m.tube("horns", [(4.4, 23.2, side * 3.2), (2.8, 24.8, side * 3.3), (1.0, 25.6, side * 3.3)],
               [1.4, 0.7, 0.0], flat=0.45, flat_axis="side")
        m.mouth(common.on_disc(common.spiral(hc, 3.4, 1.6, 0, start=70, shrink=0.85, n=34),
                               hc, hr, side, lift=0.05), TEAL_DARK)

YAW = os.environ.get("YAW")
fp = d.front3d(m, height=50, plan="quadruped", yaw=float(YAW) if YAW else 76,
          turns={"head": 0 if YAW else -6})
fp.ox += 1.5        # the coil pulls the mass centre right; keep the snout tip off the edge
fp.geom = None
d.back3d(m, plan="quadruped")

if __name__ == "__main__":
    print(d.save(sys.argv[1] if len(sys.argv) > 1 else os.path.join(HERE, "out", "gyrewt")))
