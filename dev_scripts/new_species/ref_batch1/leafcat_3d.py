#!/usr/bin/env python3
"""09 leafcat: conversion of the owner's concept (refs/09_leafcat.png) to a Gen 3 pair.

A dark green cat-head blob seen nearly face-on, head tilted a little to the viewer's left:
small pointed ears, square yellow eyes, a white grin with two fangs, a thin tail with a
knobbed tip, and two long serrated (dandelion-like) leaf blades sprouting from the crown,
one sweeping out to the left and one standing up to the right.
"""
import math
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "..", "..", "..", ".claude", "skills", "gen3-pokemon-sprites", "scripts"))
from spritekit import Design  # noqa: E402
from model3d import Model  # noqa: E402

d = Design("Leafcat")
# reference: #202b22 / #304138 / #455f57 / #57776c body, #528339 / #62bd5a / #9cde5a leaves,
# #ffff00 / #e09b0c eyes, #f1edf1 / #a99fae teeth
d.ramp("skin", tones=["#202b22", "#304138", "#455f57", "#57776c"], has_outline=True)
d.ramp("leaf", tones=["#528339", "#62bd5a", "#9cde5a", "#bcec80"], has_outline=True)
d.ramp("eye", tones=["#e09b0c", "#ffff00"], has_outline=False)
d.ramp("tooth", tones=["#a99fae", "#f1edf1"], has_outline=False)
d.shiny_ramp("skin", tones=["#2a2030", "#40304a", "#5a4468", "#745a84"])
d.shiny_ramp("leaf", tones=["#8a5a20", "#c08a30", "#e8b850", "#f8dc88"])
d.shiny_ramp("eye", tones=["#e09b0c", "#ffff00"])
d.shiny_ramp("tooth", tones=["#a99fae", "#f1edf1"])
d.refs = ["oddish", "bellsprout", "skitty", "hoppip"]
d.footprint = "none"
d.meta = {"name": "Leafcat"}

m = Model()
LEAF = dict(shadow=0.28, lightfrac=0.5, hi=0.06)          # the reference leaves are mostly the light green
m.part("leaf_l", "leaf", **LEAF)
m.part("leaf_r", "leaf", **LEAF)
m.part("leaf_l_t", "leaf", **LEAF)
m.part("leaf_r_t", "leaf", **LEAF)
m.part("tail", "skin", cover=0.35)
m.part("body", "skin")
m.part("ears", "skin")


def leaf(part, base, tip, width, side, teeth=4, profile=(0.25, 0.9, 0.75, 0.15), reach=2.6):
    """A serrated leaf blade in the screen plane (x ~ const): a tapering blade plus `teeth`
    triangular lobes on its `side` edge (+1 / -1), each pointing towards the tip."""
    bx, by, bz = base
    tx, ty, tz = tip
    dy, dz = ty - by, tz - bz
    L = math.hypot(dy, dz)
    uy, uz = dy / L, dz / L
    ny, nz = -uz * side, uy * side                         # perpendicular in the y-z plane
    m.blade(part, [base, ((bx + tx) / 2, by + dy * 0.5, bz + dz * 0.5), tip], width,
            thick=0.18, flat_axis="fwd", profile=profile)
    for k in range(teeth):                                 # lobes point back to the base
        t = 0.26 + 0.2 * k
        w = width * (1.0 - 0.12 * k)
        p0 = (bx - 0.5, by + dy * (t + 0.12), bz + dz * (t + 0.12))
        p1 = (bx - 0.5, by + dy * (t - 0.04) + ny * (w + reach), bz + dz * (t - 0.04) + nz * (w + reach))
        m.blade(part + "_t", [p0, p1], w * 0.6, thick=0.18, flat_axis="fwd", profile=(0.9, 0.55, 0.12))
    m.mouth([(bx + 0.45, by + dy * 0.12, bz + dz * 0.12), (bx + 0.45, by + dy * 0.85, bz + dz * 0.85)], "leaf:1")


BC, BR = (0, 9.0, 0), (8.0, 9.2, 12.6)
with m.joint("body", (0, 4, 0)):
    m.ellipsoid("body", BC, BR)
    m.cut("body", (0, 17.0, 0), (0, 1, 0))                     # flatter crown
    m.cone("ears", (-0.6, 14.4, 10.4), (-1.0, 22.0, 16.4), 3.8, flat=0.5)        # big right ear
    m.cone("ears", (-0.6, 13.6, -9.6), (-1.0, 18.4, -13.2), 2.8, flat=0.5)      # small left ear
    m.texture("body", "fur", size=2.4, density=0.25)
    # square yellow eyes, white fanged grin
    m.eye(m.on(BC, BR, 29, 2), h=3, style="dot", dark="eye:1", mirror=True, glint=False)
    m.mouth([m.on(BC, BR, 24, -16), m.on(BC, BR, 20, -24), m.on(BC, BR, 6, -27),
             m.on(BC, BR, -8, -26), m.on(BC, BR, -20, -22), m.on(BC, BR, -24, -14)], "tooth:1")
    m.mouth([m.on(BC, BR, 24, -16), m.on(BC, BR, 24, -11)], "tooth:1")
    m.mouth([m.on(BC, BR, -24, -14), m.on(BC, BR, -24, -9)], "tooth:1")
# two serrated leaves from the crown and the tail stay level when the head tilts
leaf("leaf_l", (-1.0, 17.0, -4.0), (-1.2, 32.0, -28.2), 4.4, side=-1, reach=2.4, teeth=3)
leaf("leaf_r", (-1.4, 16.5, -0.8), (-1.6, 39.5, 11.6), 5.0, side=-1, reach=2.2, teeth=3,
     profile=(0.25, 0.7, 0.95, 0.6))
# thin tail out to the right with a knobbed tip
m.tube("tail", [(-3.0, 5.4, 10.6), (-2.2, 5.0, 14.2), (-1.5, 5.0, 17.6), (-1.0, 5.4, 19.4)],
       [1.2, 1.0, 1.0, 1.1])
m.ellipsoid("tail", (-1.0, 5.2, 19.8), (1.4, 1.5, 2.0))

d.front3d(m, height=32, plan="floater", yaw=12, turns={"body": (0, 0, -12)})
d.back3d(m, plan="floater")

if __name__ == "__main__":
    print(d.save(sys.argv[1] if len(sys.argv) > 1 else os.path.join(HERE, "leafcat")))
