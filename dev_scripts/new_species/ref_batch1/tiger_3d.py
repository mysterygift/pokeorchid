#!/usr/bin/env python3
"""13 tiger: Gen 3 conversion of the owner concept refs/13_tiger.png (evolves from 12 tigercub).

Big yellow tiger in a 3/4 view facing left: round dark ears, white cheeks / chest / belly,
open mouth, white whiskers, the red lightning mark on the chest, stripes on the forehead and
back, chunky legs, a banded zigzag tail raised behind. Materials shared with the cub
(_tigerline.py).

    .venv/bin/python dev_scripts/new_species/ref_batch1/tiger_3d.py
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.abspath(os.path.join(HERE, *[".."] * 3))
sys.path.insert(0, os.path.join(REPO, ".claude/skills/gen3-pokemon-sprites/scripts"))
sys.path.insert(0, HERE)
from spritekit import Design  # noqa: E402
from model3d import Model  # noqa: E402
import _tigerline as TL  # noqa: E402

d = Design("Tiger")
TL.ramps(d)
d.refs = ["raikou", "entei", "arcanine", "luxray"]
d.footprint = "paw"
d.meta = {"name": "Tiger", "refs": d.refs}

m = Model()
for p, r in (("tail", "fur"), ("legs", "fur"), ("body", "fur"), ("cheeks", "white"),
             ("ears", "stripe"), ("head", "fur")):
    m.part(p, r)

HEAD_C, HEAD_R = (9.0, 45.0, 0), (14.5, 12.8, 16.0)
CHEST_C, CHEST_R = (3.0, 28.0, 0), (12.5, 16.0, 13.5)
FACE = lambda az, el, sink=0.2: m.on(HEAD_C, HEAD_R, az, el, sink=sink)

m.ellipsoid("body", (-11.0, 27.0, 0), (18.5, 13.0, 13.0))           # stocky barrel
m.ellipsoid("body", CHEST_C, CHEST_R)                                # deep chest
m.ellipsoid("body", (-25.0, 25.5, 0), (11.5, 11.5, 12.5))           # high round rump
m.paint("chest", "body", "white", (13.0, 26.0, 3.0), (7.0, 16.0, 12.0), light=1, shadow=0.3, lightfrac=0.35)
m.paint("chest", "body", "white", (-3.0, 14.6, 0), (14.0, 2.6, 7.0))                     # belly
TL.bolt(m, "body", (14.0, 21.0, 4.5), 12.0)
# stripes running down from the spine
for x in (-5.0, -11.0, -17.0, -23.0):
    m.paint("stripes", "body", "stripe", (x, 33.0, 0), (1.3, 7.0, 14.0), rot=(0, 0, -15))
m.texture("body", "fur", size=3.0, density=0.3)
# chunky legs (the reference's legs are thick stumps), flat-soled paws
m.legs4("legs", front_x=2.5, hind_x=-15.0, z=7.8, top_y=15.0, radii=(5.6, 5.0, 4.6),
        foot_kind="paw")
# banded zigzag tail raised behind
with m.joint("tail", (-35.5, 29.0, 0)):
    m.tail("tail", "bolt", (-35.5, 29.0, 0), length=22.0, width=2.4, lift=84)
    for k in (0.2, 0.45, 0.7):
        p = (-35.5 - 22.0 * k * 0.10, 29.0 + 22.0 * k * 0.99, 0)
        m.paint("tailband", "tail", "stripe", p, (3.2, 3.0, 5.0), rot=(0, 0, 20))

with m.joint("neck", (6.0, 31.5, 0)):
    with m.joint("head", (8.0, 35.5, 0)):
        m.ellipsoid("head", HEAD_C, HEAD_R)
        m.box("head", (21.5, 39.5, 0), (4.4, 4.6, 7.0), bevel=0.8)       # broad blunt muzzle
        m.cut("head", (10.0, 34.0, 0), (0.2, -1, 0))                      # flat jaw line
        m.paint("muzzle", "head", "white", (21.5, 36.5, 0), (8.0, 6.5, 13.5), light=1, shadow=0.3)
        # white cheek ruff fluffing out on both sides
        m.ellipsoid("cheeks", (13.0, 37.5, 11.0), (6.0, 5.5, 4.5), mirror=True)
        m.tufts("cheeks", (13.0, 37.5, 11.0), (6.0, 5.5, 4.5), az=(60, 120), el=(-50, -5), n=3,
                length=2.6, width=1.2, sweep=(-0.2, -0.6), mirror=True)
        # open mouth under the nose
        m.paint("mouth", "head", "red", (26.0, 37.0, 0), (2.5, 1.8, 2.6))
        # forehead stripes
        for dz, ln in ((0.0, 3.6), (3.4, 2.8), (-3.4, 2.8)):
            m.paint("stripes", "head", "stripe", (16.0, 55.5, dz * 1.3), (5.5, ln, 1.3))
        # round dark ears with a pale inside
        m.ellipsoid("ears", (1.5, 56.0, 13.0), (3.2, 6.0, 6.0), rot=(30, 0, 30), mirror=True)
        m.paint("earin", "ears", "white", (4.2, 55.5, 13.0), (1.6, 4.0, 4.0), mirror=True)
        m.eye(FACE(24, 16), h=3, mirror=True, **TL.EYE)
        m.dot((26.0, 41.6, 0), "stripe:0")                                  # nose
        # whiskers: true 1 px lines fanning out forward-left (near side) and back-right (far side)
        for dy in (1.6, 0.0, -1.6):
            m.line([(24.0, 38.0, 7.0), (29.0, 38.0 + dy * 1.4, 10.0), (33.0, 37.6 + dy * 2.6, 12.0)], "white:1")
            m.line([(24.0, 38.0, -7.0), (22.0, 38.0 + dy * 1.4, -13.0), (20.0, 37.6 + dy * 2.6, -18.0)], "white:1")

d.front3d(m, height=53, plan="quadruped", yaw=80, turns={"head": 36, "leg_fr": (0, 24, 0), "leg_hl": (0, -10, 0)})   # ref 66 px x 0.8
d.back3d(m, plan="quadruped")

if __name__ == "__main__":
    print(d.save(os.path.join(HERE, "tiger")))
