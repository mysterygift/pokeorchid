#!/usr/bin/env python3
"""Biawet, 3D rebuild (model3d). Same species data as biawet.py (imported unchanged).

Model: low monitor-lizard barrel + chest, four splayed legs, a long laterally flattened tail
that curls up into a question mark (signature, yellow bands), a short neck joint and a head
joint with a tapered snout, yellow jaw/throat, crown spot, forked pink tongue.
Eyes: `slit` with a yellow iris (reptile). Plan: quadruped. Stage: basic of 2 -> 39 px.
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import _city3d  # noqa: E402,F401  (adds the skill scripts to sys.path)
from spritekit import Design  # noqa: E402
from model3d import Model  # noqa: E402
import biawet as old  # noqa: E402  (2D version: only its meta is reused)

OUT = os.path.join(HERE, "biawet")

d = Design("Biawet")
d.ramp("skin", tones=["#2c5848", "#407860", "#589c7c", "#80bc94", "#b0d8a8"])
d.ramp("yel", "#e8c040", n=3, outline=False)
d.color("tongue", "#e05878")
d.shiny_ramp("skin", tones=["#483068", "#685088", "#8870a8", "#a890c0", "#d0b8d8"])
d.shiny_ramp("yel", "#e8a060", outline=False)
d.refs = ["treecko", "charmander", "kecleon", "totodile"]
d.footprint = "claw"
d.meta = dict(old.d.meta)

m = Model()
for p in ("tail", "legs", "body", "neck", "head"):
    m.part(p, "skin")

# body: tapering tube, thick at the chest and belly, narrowing into the hips and the tail
m.tube("body", [(5.2, 6.0, 0), (1.6, 5.6, 0), (-2.8, 5.4, 0), (-5.4, 5.4, 0)], [3.6, 3.9, 3.3, 2.6])
m.paint("belly", "body", "yel", (1.5, 2.4, 0), (6.0, 1.8, 3.4))
for x in (-2.4, 0.8):                                            # bands across the back
    m.paint("band", "body", "yel", (x, 8.5, 0), (0.9, 2.8, 5.0), rot=(0, 0, -10))
m.texture("body", "scales", size=3.2, marks=False)
# four posable lizard legs: thin, straight segments, elbow/knee pushed OUT and up (splayed),
# small clawed feet. Thigh ~0.11 x body length (body ~11 units).
for nm, x, z in (("leg_fl", 3.4, 1), ("leg_fr", 3.4, -1), ("leg_hl", -3.0, 1), ("leg_hr", -3.0, -1)):
    m.leg("legs", nm, (x, 5.0, 2.6 * z), (x + 0.8, 0.5, 4.6 * z), radii=(1.25, 0.8, 0.7),
          knee=(0.2, 0.9, 1.4 * z), foot_kind="claw")
# tail: flattened side to side, tapering hard, curling up and over like a question mark
with m.joint("tail", (-5.0, 5.6, 0)):
    m.tube("tail", [(-4.8, 5.6, 0), (-8.4, 5.4, 0), (-11.2, 7.6, 0), (-12.0, 11.4, 0), (-10.4, 14.6, 0),
                    (-7.8, 14.4, 0), (-7.4, 12.2, 0)], [2.7, 2.3, 1.9, 1.6, 1.3, 0.9, 0.5], flat=0.6)
    for c in ((-9.0, 5.8, 0), (-11.9, 10.0, 0), (-9.4, 15.0, 0)):
        m.paint("tband", "tail", "yel", c, (0.9, 2.6, 2.6))
m.texture("tail", "scales", size=3.0, marks=False)

HEAD_C, HEAD_R = (9.2, 8.8, 0), (4.0, 3.2, 3.5)
with m.joint("neck", (5.0, 6.8, 0)):
    m.tube("neck", [(4.6, 6.6, 0), (7.0, 7.8, 0)], [2.9, 2.7])
    with m.joint("head", (7.0, 7.8, 0), scale=0.84):
        m.ellipsoid("head", HEAD_C, HEAD_R)
        m.box("head", (13.4, 7.9, 0), (3.3, 1.7, 2.3), bevel=0.75, rot=(0, -6, 0))    # wedge snout, flat front
        m.cut("head", (9.2, 6.0, 0), (0, -1, 0))                   # flat jaw line
        m.cut("head", (9.2, 11.4, 0), (0.25, 1, 0))                # flat brow / skull top
        m.paint("jaw", "head", "yel", (11.6, 6.1, 0), (5.2, 1.2, 3.6))
        m.paint("crown", "head", "yel", (8.4, 11.8, 0), (1.8, 0.8, 1.4))
        m.eye(m.on(HEAD_C, HEAD_R, 30, 14, sink=-0.3), h=4, style="slit", iris="yel", mirror=True)
        m.dot((15.6, 8.6, 0.8), "skin:0", mirror=True)                       # nostrils
        m.mouth([(15.4, 7.0, 1.4), (13.0, 6.9, 2.5), (10.8, 7.4, 3.3)], "black", mirror=True)  # grin
        m.mouth([(15.8, 7.2, 0), (17.6, 7.2, 0)], "tongue")                  # forked tongue
        m.mouth([(17.6, 7.2, 0), (18.4, 7.8, 0)], "tongue")
        m.mouth([(17.6, 7.2, 0), (18.4, 6.6, 0)], "tongue")

d.front3d(m, height=39, plan="quadruped", pose="stride", turns={"head": -2})   # adds to the plan (neck 10, head 24)
d.back3d(m, plan="quadruped", yaw=218, elev=17)

if __name__ == "__main__":
    print(d.save(OUT))
    _city3d.report(d, OUT)
