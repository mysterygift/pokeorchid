#!/usr/bin/env python3
"""Kerbub (3D rebuild) - water-buffalo calf, basic of Kerbub -> Sawahorn (Normal/Ground).

Same species data as kerbub.py (imported from it unchanged); only the art is rebuilt as a
model3d.Model rendered with the Gen 3 cameras. Signature: ivory crescent horns curving up
into a U; mud socks and a mud saddle. Placid calf -> `lidded` eyes.

    .venv/bin/python dev_scripts/new_species/tosa_demo/rural/kerbub3d.py
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.abspath(os.path.join(HERE, *[".."] * 4))
sys.path.insert(0, os.path.join(REPO, ".claude/skills/gen3-pokemon-sprites/scripts"))
sys.path.insert(0, HERE)
from spritekit import Design  # noqa: E402
from model3d import Model  # noqa: E402
import kerbub as old  # noqa: E402  (2D version: only its d.meta is reused)

def mud_sock(m, name, hip, foot):
    """Called by legs4 inside each leg joint, so the sock swings with the leg."""
    m.paint("sock", "legs", "mud", (foot[0], foot[1] + 0.6, foot[2]), (1.2, 1.5, 1.2))


d = Design("Kerbub")
d.ramp("hide", "#7c88a8", n=4)                   # slate blue-grey buffalo hide
d.ramp("mud", "#9c7048", n=3)                    # paddy mud
d.ramp("ivory", "#e0cca0", n=3)                  # horns + muzzle
d.shiny_ramp("hide", "#c89090")                  # shiny: pink albino buffalo
d.shiny_ramp("mud", "#7c6c58")
d.refs = ["tauros", "miltank", "mareep", "stantler", "ponyta"]
d.footprint = "hoof"
d.meta = dict(old.d.meta)

m = Model()
for p, r in (("tail", "hide"), ("legs", "hide"), ("hooves", "mud"), ("body", "hide"),
             ("horns", "ivory"), ("ears", "hide"), ("head", "hide")):
    m.part(p, r)

HEAD_C, HEAD_R = (9.2, 13.8, 0), (3.6, 3.4, 3.6)

# body: short round barrel + chest, compact (basic)
m.ellipsoid("body", (-0.5, 8.2, 0), (7.4, 5.0, 5.0))
m.ellipsoid("body", (4.2, 8.8, 0), (4.2, 4.6, 4.6))
m.paint("saddle", "body", "mud", (-2.0, 13.0, 0), (5.5, 2.6, 6.0))
m.cut("body", (0, 3.9, 0), (0, -1, 0))               # flat belly line, not a balloon
m.paint("bellymud", "body", "mud", (0.5, 3.6, 0), (7.5, 1.4, 6.0))
# legs: thin, straight-jointed (zigzag hinds), small flat hooves, a mud sock in each joint
m.legs4("legs", front_x=4.4, hind_x=-4.8, z=2.8, top_y=6.0, radii=(1.2, 0.72, 0.62),
        foot_kind="hoof", foot_part="hooves", inside=mud_sock)
m.texture("body", "fur", size=2.6, density=0.3)      # subtle fur strokes on the barrel
# tail: thin whip with a tuft, in its own joint so the pose can lift it
with m.joint("tail", (-7.0, 9.6, 0)):
    m.tail("tail", "tuft", (-7.0, 9.6, 0), length=6.5, width=1.4, lift=62)

with m.joint("head", (6.0, 11.0, 0), scale=0.82):
    m.ellipsoid("head", HEAD_C, HEAD_R)
    m.cut("head", (9.2, 16.6, 0), (0, 1, 0))                    # flat-topped skull
    m.box("head", (12.4, 11.9, 0), (2.0, 1.8, 2.5), bevel=0.8)   # boxy buffalo muzzle
    m.paint("muzzle", "head", "ivory", (13.7, 11.6, 0), (2.1, 2.0, 3.0))
    m.ellipsoid("head", (9.5, 17.0, 0.4), (1.9, 1.1, 1.6), rot=(0, -25, 0))   # cowlick
    # crescent horns: out sideways from the top of the skull, then up, tips curling in
    m.tube("horns", [(9.2, 16.0, 2.4), (9.1, 16.5, 4.8), (8.8, 18.5, 6.4), (8.4, 21.0, 6.0),
                     (8.2, 22.4, 4.6)], [1.35, 1.25, 1.05, 0.8, 0.45], mirror=True)
    # ears droop sideways under the horns
    m.ellipsoid("ears", (8.6, 14.6, 4.4), (1.0, 0.8, 2.0), rot=(0, 0, -25), mirror=True)
    m.paint("earin", "ears", "mud", (9.4, 14.4, 4.8), (0.6, 0.5, 1.5), mirror=True)
    # face: placid lidded eyes, nostrils, small smile
    m.eye(m.on(HEAD_C, HEAD_R, 40, 12), h=3, style="lidded", mirror=True)
    m.dot((14.3, 12.3, 0.9), "mud:0", mirror=True)
    m.mouth([(13.6, 10.4, 1.3), (14.1, 10.1, 0), (13.6, 10.4, -1.3)], "mud:0")

d.front3d(m, height=40, plan="quadruped", turns={"head": 16}, pose="stride")   # turns now add to plan (24) + pose      # 2-stage basic: vanilla median 39
d.back3d(m, plan="quadruped")

if __name__ == "__main__":
    print(d.save(os.path.join(HERE, "kerbub")))
