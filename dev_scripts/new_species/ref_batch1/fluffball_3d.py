#!/usr/bin/env python3
"""Fluffball (ref 18): conversion of the owner's concept sprite to a Gen 3 front + back pair.

A grey-white fur ball facing left: two little dark horns on top, orange eyes under dark lids
low on the front, charcoal patches, and a jagged fur fringe round the back and bottom.

    .venv/bin/python dev_scripts/new_species/ref_batch1/fluffball_3d.py
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.abspath(os.path.join(HERE, *[".."] * 3))
sys.path.insert(0, os.path.join(REPO, ".claude/skills/gen3-pokemon-sprites/scripts"))
from spritekit import Design  # noqa: E402
from model3d import Model  # noqa: E402

d = Design("Fluffball")
d.ramp("fur", tones=["#667e84", "#9bb5b9", "#dadee9", "#fbfffd"])     # ref colours, dark to light
d.ramp("patch", tones=["#1e211d", "#2d2f2d", "#4f5450"])             # charcoal patches and horns
d.ramp("eye", tones=["#a05a30", "#e29a60", "#f8c898"])               # orange irises
d.shiny_ramp("fur", tones=["#8a7a60", "#c0b090", "#e8e0c8", "#fffff0"])
d.shiny_ramp("patch", tones=["#402818", "#5a3820", "#7a5030"])
d.shiny_ramp("eye", tones=["#3070a0", "#60a0e0", "#a0d0f8"])
d.meta = {"name": "Fluffball", "refs": ["swablu", "whismur", "spheal", "jigglypuff"]}
d.refs = ["swablu", "whismur", "spheal", "jigglypuff"]

m = Model()
m.part("horns", "patch")
m.part("body", "fur")
m.part("fringe", "fur", cover=0.3, line="soft")   # fur spikes: a soft line inside, so no speckle

C, R = (0, 8.0, 0), (8.0, 7.6, 7.6)
m.ellipsoid("body", C, R)
# the jagged fringe: flat tufts round the back, the bottom and the top-back, so the outline
# breaks into spikes where the reference does and stays smooth round the face
m.tufts("fringe", C, R, az=(110, 230), el=(-45, 40), n=24, length=2.0, width=0.9, sweep=(-0.4, -0.1))
m.tufts("fringe", C, R, az=(-40, 200), el=(-72, -50), n=16, length=1.6, width=0.9, sweep=(0, -0.3))
m.tufts("fringe", C, R, az=(90, 200), el=(45, 70), n=8, length=1.4, width=0.8, sweep=(-0.5, 0.0))
# charcoal patches, placed as in the reference: under the near eye, on the near flank at the
# back, low on the front, and a dark spot under the belly
m.paint("patch1", "body", "patch", m.on(C, R, 50, -8), (1.5, 2.2, 1.5), rot=(0, 0, 25))
m.paint("patch2", "body", "patch", m.on(C, R, 100, -18), (1.6, 2.8, 1.6))
m.paint("patch3", "body", "patch", m.on(C, R, -8, -28), (1.6, 1.3, 1.6))
m.paint("patch4", "body", "patch", m.on(C, R, 25, -70), (1.8, 1.4, 1.8))
m.paint("patch5", "body", "patch", m.on(C, R, 205, 10), (1.6, 2.4, 1.6), rot=(0, 0, -20))   # back
m.paint("patch6", "body", "patch", m.on(C, R, 165, 42), (1.5, 1.3, 1.5))
# little dark horns, mirrored
H0 = m.on(C, R, 55, 48, sink=0.6)
m.cone("horns", H0, (H0[0] + 0.4, H0[1] + 4.0, H0[2] + 1.0), 1.6, mirror=True, flat=0.6)
# face: orange eyes under dark lids, each sunk in a charcoal eye patch as in the reference,
# high on the front, a nostril dot between them
m.paint("mask", "body", "patch", m.on(C, R, 19, 13), (1.6, 1.5, 1.9), rot=(0, 0, -15), mirror=True)
m.eye(m.on(C, R, 19, 14), h=4, style="iris", iris="eye", mirror=True)
m.dot(m.on(C, R, 10, 34), "patch:1")

d.front3d(m, height=32, plan="floater", yaw=45)
d.back3d(m, plan="floater")

if __name__ == "__main__":
    print(d.save(os.path.join(HERE, "fluffball")))
