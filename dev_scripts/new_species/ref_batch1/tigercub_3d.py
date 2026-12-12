#!/usr/bin/env python3
"""12 tigercub: Gen 3 conversion of the owner concept refs/12_tigercub.png.

Round yellow tiger cub: big round head, round dark ears, white muzzle and belly, black
stripes, red lightning mark on the belly, zigzag striped tail up behind. Evolves into 13 tiger
(shared ramps / bolt / eyes in _tigerline.py).

    .venv/bin/python dev_scripts/new_species/ref_batch1/tigercub_3d.py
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

d = Design("Tigercub")
TL.ramps(d)
d.refs = ["teddiursa", "growlithe", "skitty", "electrike"]
d.footprint = "paw"
d.meta = {"name": "Tigercub", "refs": d.refs}

m = Model()
for p, r in (("tail", "fur"), ("legs", "white"), ("body", "fur"), ("ears", "white")):
    m.part(p, r)

BODY_C, BODY_R = (0.0, 14.0, 0), (14.5, 12.2, 14.5)   # one round ball: head and body together
FACE = lambda az, el, sink=0.3: m.on(BODY_C, BODY_R, az, el, sink=sink)

with m.joint("head", (0.0, 8.0, 0)):        # the whole ball turns a little like a head
    m.ellipsoid("body", BODY_C, BODY_R)
    m.cut("body", (0, 3.4, 0), (0, -1, 0))                            # sits flat on its feet
    # white muzzle + belly: one soft bib down the front, grey-shaded at the bottom
    m.paint("belly", "body", "white", (10.0, 8.0, 0), (6.5, 8.5, 11.0), light=1, shadow=0.25, lightfrac=0.4)
    m.paint("belly", "body", "white", (9.5, 13.8, 0), (5.0, 3.2, 12.0))
    TL.bolt(m, "body", (12.0, 8.0, 0.6), 9.0)
    # stripes: three on the forehead, arcs down each side, a pair on the back
    for dz, ln in ((0.0, 3.0), (3.0, 2.4), (-3.0, 2.4)):
        m.paint("stripes", "body", "stripe", (7.0, 23.5, dz * 1.3), (4.0, ln, 1.0))
    for x, y in ((3.5, 20.0), (-1.0, 19.5), (-5.5, 18.0), (-3.0, 11.5)):
        m.paint("stripes", "body", "stripe", (x, y - 1.0, 13.0), (0.8, 3.6, 4.0), rot=(0, 0, -20),
                mirror=True)
    m.paint("stripes", "body", "stripe", (-10.0, 20.0, 0), (3.0, 0.9, 6.0), rot=(0, 0, 25))
    m.paint("stripes", "body", "stripe", (-11.0, 14.0, 0), (3.0, 0.9, 6.0), rot=(0, 0, 25))
    # round ears: pale rim, dark inside
    m.ellipsoid("ears", (0.0, 23.5, 10.0), (2.4, 4.2, 4.2), rot=(25, 0, 35), mirror=True)
    m.paint("earin", "ears", "stripe", (1.6, 23.4, 10.0), (1.4, 2.8, 2.8), mirror=True)
    # face
    m.eye(FACE(22, 22), h=3, mirror=True, **TL.EYE)
    m.dot(FACE(0, 11, 0.1), "stripe:0")                                 # nose
    m.mouth([FACE(-9, 6, 0.1), FACE(-4, 3, 0.1), FACE(0, 6, 0.1), FACE(4, 3, 0.1),
             FACE(9, 6, 0.1)], "stripe:0")                              # w-shaped cat mouth
    m.whiskers("stripe:1", FACE(38, 4, 0.1), n=2, length=4.5, spread=18, droop=-2)

# stubby white feet peeking out under the ball
m.legs4("legs", front_x=5.5, hind_x=-5.0, z=6.0, top_y=4.5, radii=(2.4, 2.2, 2.1), foot_kind="paw")
# zigzag striped tail rising behind on the right
with m.joint("tail", (-13.0, 9.0, 3.0)):
    m.tail("tail", "bolt", (-13.0, 9.0, 3.0), length=19.0, width=1.3, lift=58, side=0.0)
    for k in (0.3, 0.55, 0.8):
        p = (-13.0 - 19.0 * k * 0.53, 9.0 + 19.0 * k * 0.85, 3.0)
        m.paint("tailband", "tail", "stripe", p, (1.6, 1.6, 4.0), rot=(0, 0, 32))

d.front3d(m, height=30, plan="quadruped", yaw=50, turns={"head": 8})   # ref 37 px x 0.8
d.back3d(m, plan="quadruped")

if __name__ == "__main__":
    print(d.save(os.path.join(HERE, "tigercub")))
