#!/usr/bin/env python3
"""02 fawn: Gen 3 conversion of the owner concept refs/02_fawn.png.

Pink-brown fawn standing in a 3/4 view facing left: a big cream curly mane on the head, a long
ear swept back, a huge cream curly tail behind, thin legs, small dark eyes.

    .venv/bin/python dev_scripts/new_species/ref_batch1/fawn_3d.py
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.abspath(os.path.join(HERE, *[".."] * 3))
sys.path.insert(0, os.path.join(REPO, ".claude/skills/gen3-pokemon-sprites/scripts"))
from spritekit import Design  # noqa: E402
from model3d import Model  # noqa: E402

d = Design("Fawn")
d.ramp("hide", tones=["#7a443d", "#b77057", "#de8e83", "#f0aa98"], has_outline=True)
d.ramp("cream", tones=["#898370", "#c8c4b5", "#e2ddcc", "#f6f3ea"], has_outline=True)
d.shiny_ramp("hide", tones=["#4c4870", "#8078b0", "#a8a0d8", "#c8c0ec"])
d.refs = ["ponyta", "stantler", "mareep", "eevee"]
d.footprint = "hoof"
d.meta = {"name": "Fawn", "refs": d.refs}

m = Model()
for p, r in (("legs", "hide"), ("body", "hide"), ("ears", "hide"), ("head", "hide"),
             ("mane", "cream")):
    m.part(p, r)
m.part("tail", "cream", shadow=0.45, lightfrac=0.15)    # the tail sits low right: keep it in shade

HEAD_C, HEAD_R = (4.5, 24.0, 0), (6.8, 6.0, 6.0)

# small body: chest and rump
m.ellipsoid("body", (-2.0, 11.5, 0), (7.5, 5.4, 4.6))
m.ellipsoid("body", (3.2, 12.5, 0), (4.2, 5.2, 4.4))
m.cut("body", (0, 16.8, 0), (0, 1, 0))                              # flat back line
# thin straight legs, zigzag hinds, small hooves (vanilla Ponyta/Stantler thinness)
m.legs4("legs", front_x=3.6, hind_x=-6.0, z=2.4, top_y=9.0, radii=(1.5, 0.95, 0.85),
        foot_kind="hoof")
# huge cream curly tail: a cloud behind the rump with a curl line on it
with m.joint("tail", (-8.0, 13.0, 0)):
    m.ellipsoid("tail", (-15.0, 18.5, 0), (7.4, 8.4, 6.4))
    m.ellipsoid("tail", (-14.0, 9.5, 0), (6.0, 4.6, 5.2))
    m.tufts("tail", (-15.0, 18.5, 0), (7.4, 8.4, 6.4), az=(160, 200), el=(-20, 70), n=4,
            length=2.2, width=1.6, sweep=(0.0, 0.0), flat=0.8)
    m.mouth([(-11.5, 23.0, 5.8), (-14.0, 25.0, 5.2), (-17.0, 22.5, 5.4), (-15.5, 19.0, 6.2),
             (-13.0, 20.5, 6.2), (-14.0, 21.9, 6.1)], "cream:0")      # spiral curl

with m.joint("head", (4.0, 18.0, 0)):
    m.ellipsoid("head", HEAD_C, HEAD_R)
    m.box("head", (10.6, 21.6, 0), (3.2, 2.6, 3.0), rot=(0, -12, 0), bevel=0.8)   # snout
    m.cut("head", (6.0, 19.0, 0), (0.3, -1, 0))                       # flat jaw line
    # long ear swept back and up from behind the mane
    # long ears out sideways under the mane (near one swept back to the right, far one up-left)
    m.cone("ears", (1.5, 24.5, 4.6), (-3.0, 28.5, 11.5), 2.1, flat=0.5)
    m.paint("earin", "ears", "hide", (-0.6, 26.8, 8.4), (1.0, 1.0, 2.6), tone=0)
    # the far ear is raised (alert), so it shows up-left past the mane like the reference
    m.cone("ears", (2.5, 26.0, -4.4), (4.5, 31.5, -9.5), 2.0, flat=0.5)
    # big curly cream mane piled on the head
    m.ellipsoid("mane", (2.5, 31.0, 0), (6.8, 5.0, 5.6))
    m.ellipsoid("mane", (6.5, 28.8, 0), (3.2, 2.8, 4.2))
    m.tufts("mane", (2.5, 31.0, 0), (6.8, 5.0, 5.6), az=(-180, 180), el=(40, 80), n=3,
            length=3.2, width=1.8, sweep=(-0.3, 0.2), flat=0.8)
    m.mouth([(5.0, 33.5, 4.0), (2.5, 34.8, 3.6), (1.0, 32.6, 4.4), (3.0, 31.4, 4.8)], "cream:0")
    m.eye(m.on(HEAD_C, HEAD_R, 38, 8), h=3, style="bead")   # one eye: the snout hides the far one, as in the reference
    m.dot((13.6, 22.4, 1.0), "hide:0", mirror=True)                    # nostril
    m.mouth([(13.2, 20.2, 1.4), (12.2, 19.9, 2.2)], "hide:0", mirror=True)

d.front3d(m, height=34, plan="quadruped")   # ref 42 px x 0.8
d.back3d(m, plan="quadruped")

if __name__ == "__main__":
    print(d.save(os.path.join(HERE, "fawn")))
