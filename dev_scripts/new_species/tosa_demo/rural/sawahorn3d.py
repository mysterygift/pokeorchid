#!/usr/bin/env python3
"""Sawahorn (3D rebuild) - paddy bull, final of Kerbub -> Sawahorn (Normal/Ground).

Same species data as sawahorn.py (imported unchanged); only the art is rebuilt as a
model3d.Model. Signature: one huge swept-back crescent of horns, wider than the body; rice
seedlings growing out of the mud saddle. Head lowered to charge; `fierce` eyes, angry brow,
brown iris.

    .venv/bin/python dev_scripts/new_species/tosa_demo/rural/sawahorn3d.py
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.abspath(os.path.join(HERE, *[".."] * 4))
sys.path.insert(0, os.path.join(REPO, ".claude/skills/gen3-pokemon-sprites/scripts"))
sys.path.insert(0, HERE)
from spritekit import Design  # noqa: E402
from model3d import Model  # noqa: E402
import sawahorn as old  # noqa: E402  (2D version: only its d.meta is reused)


def mud_boot(m, name, hip, foot):
    """Called by legs4 inside each leg joint, so the boot swings with the leg."""
    m.paint("boot", "legs", "mud", (foot[0], foot[1] + 0.9, foot[2]), (1.5, 2.0, 1.5))


d = Design("Sawahorn")
d.ramp("hide", "#6c7898", n=4)                       # Kerbub's slate hide, a shade darker
d.ramp("mud", "#9c7048", n=2)
d.ramp("ivory", "#dcc89c", n=3)                      # horns + muzzle
d.ramp("rice", "#70b038", n=2, outline=False)
d.shiny_ramp("hide", "#c08888")                      # shiny: pink albino buffalo (as Kerbub)
d.shiny_ramp("mud", "#7c6c58")
d.refs = ["tauros", "rhyhorn", "donphan", "camerupt", "stantler"]
d.footprint = "hoof"
d.meta = dict(old.d.meta)

m = Model()
for p, r in (("tail", "hide"), ("legs", "hide"), ("hooves", "mud"), ("rice", "rice"), ("body", "hide"),
             ("horns", "ivory"), ("ears", "hide"), ("head", "hide")):
    m.part(p, r)

HEAD_C, HEAD_R = (13.4, 13.4, 0), (2.9, 2.8, 2.9)

# heavy barrel + shoulder hump; rump lower than the shoulders
m.ellipsoid("body", (-1.0, 12.0, 0), (9.6, 5.4, 5.8))
m.ellipsoid("body", (5.4, 12.8, 0), (5.0, 5.4, 5.6))
m.paint("saddle", "body", "mud", (-0.5, 17.8, 0), (7.5, 2.2, 8.0))
m.cut("body", (0, 17.4, 0), (0, 1, 0))               # squared-off back under the saddle
m.cut("body", (0, 6.8, 0), (0, -1, 0))               # flat belly line
m.paint("bellymud", "body", "mud", (1.0, 7.0, 0), (11.0, 1.3, 8.0))
# legs: straight-jointed, zigzag hinds, thigh ~0.11 x body length, small flat hooves, mud boots
m.legs4("legs", front_x=6.0, hind_x=-6.4, z=3.6, top_y=9.6, radii=(1.55, 0.85, 0.75),
        foot_kind="hoof", foot_part="hooves", inside=mud_boot)
m.texture("body", "fur", size=3.0, density=0.3)      # subtle hair strokes on the hide
# tail: whip with a tuft, hanging back; own joint so the pose can lift it
with m.joint("tail", (-9.2, 13.6, 0)):
    m.tail("tail", "tuft", (-9.2, 13.6, 0), length=7.0, width=1.5, lift=-35)
# rice seedlings sprouting from the saddle
for base, tip in (((1.0, 18.0, 1.4), (2.4, 23.2, 2.6)), ((-1.5, 18.0, -0.6), (-1.8, 23.8, -1.2)),
                  ((-4.0, 17.4, 1.0), (-6.2, 22.0, 2.4))):
    m.cone("rice", base, tip, 0.8)

with m.joint("head", (9.0, 13.0, 0)):
    m.ellipsoid("head", HEAD_C, HEAD_R)
    m.cut("head", (13.4, 15.6, 0), (0, 1, 0))                   # flat-topped skull
    m.box("head", (15.9, 12.0, 0), (1.9, 1.6, 2.3), bevel=0.78)  # boxy buffalo muzzle
    m.paint("muzzle", "head", "ivory", (16.8, 11.7, 0), (1.9, 1.8, 2.8))
    # the signature: horns sweep out sideways and back, rising into a huge crescent
    m.tube("horns", [(12.6, 16.2, 1.6), (12.2, 16.9, 4.4), (10.6, 18.4, 7.0), (8.4, 20.8, 8.0),
                     (7.2, 23.6, 7.0), (7.4, 25.2, 5.0)], [1.4, 1.3, 1.15, 0.95, 0.65, 0.3], mirror=True, sharp=True)   # kinked, not a noodle
    m.ellipsoid("ears", (12.6, 13.8, 3.1), (1.0, 0.8, 1.8), rot=(0, 0, -25), mirror=True)
    m.eye(m.on(HEAD_C, HEAD_R, 36, 10), h=3, style="fierce", iris="mud", brow="angry", mirror=True)
    m.dot((17.2, 12.6, 0.8), "mud:0", mirror=True)
    m.mouth([(16.4, 10.6, 1.2), (17.0, 10.4, 0), (16.4, 10.6, -1.2)], "mud:0")

TURN_F = {"neck": -10, "head": (12, -8, 0)}   # adds to plan (neck 10, head 24) + proud: face round to us, level
d.front3d(m, height=54, plan="quadruped", turns=TURN_F, pose="proud")   # 2-stage final: vanilla median 54
d.back3d(m, plan="quadruped", turns={"head": -10}, back_ratio=1.25)

if __name__ == "__main__":
    print(d.save(os.path.join(HERE, "sawahorn")))
