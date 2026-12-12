#!/usr/bin/env python3
"""10 sunblob: conversion of the owner's concept (refs/10_sunblob.png) to a Gen 3 pair.

A wide lime-green blob turned a little to the viewer's left, with a sunflower (yellow petal
ring round a dark seed disc) sitting on its crown, a rounded ear up on the left and a pointed
ear out to the right, small orange eyes, a dark green cat mouth, and a stalk hanging from its
underside that ends in a leaf.
"""
import math
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "..", "..", "..", ".claude", "skills", "gen3-pokemon-sprites", "scripts"))
from spritekit import Design  # noqa: E402
from model3d import Model  # noqa: E402

d = Design("Sunblob")
# reference: #446d1b / #7fa41c / #c9ec24 body, #7e5822 / #c89c32 / #e1c739 / #ffe869 petals,
# #101010 / #7e5822 seed disc, #f86300 / #ffce81 eyes
d.ramp("skin", tones=["#446d1b", "#7fa41c", "#c9ec24", "#e4f87c"], has_outline=True)
d.ramp("petal", tones=["#7e5822", "#c89c32", "#e1c739", "#ffe869"], has_outline=True)
d.ramp("seed", tones=["#101010", "#2a1c0c", "#7e5822"], has_outline=False)
d.ramp("eye", tones=["#f86300", "#ffce81"], has_outline=False)
d.shiny_ramp("skin", tones=["#6d4a1b", "#a4781c", "#ecc424", "#f8e47c"])
d.shiny_ramp("petal", tones=["#5a2a6e", "#9c50b8", "#c878e0", "#f0b0f8"])
d.shiny_ramp("seed", tones=["#101010", "#2a1c0c", "#7e5822"])
d.shiny_ramp("eye", tones=["#f86300", "#ffce81"])
d.refs = ["sunkern", "sunflora", "ditto", "bellossom"]
d.footprint = "none"
d.meta = {"name": "Sunblob"}

m = Model()
SKIN = dict(shadow=0.30, deep=0.05, lightfrac=0.22, hi=0.04)   # the reference is mostly #c9ec24
m.part("tail", "skin", cover=0.35, **SKIN)
m.part("leaf", "skin", **SKIN)
m.part("body", "skin", **SKIN)
m.part("ears", "skin", **SKIN)
PET = dict(shadow=0.2, lightfrac=0.5, hi=0.0, light=1)
m.part("petals", "petal", **PET)
m.part("petals_b", "petal", **PET)
m.part("disc", "seed", line="none", shadow=0.55, lightfrac=0.12)

BC, BR = (0, 19.5, 1.6), (8.4, 8.6, 13.0)
m.ellipsoid("body", BC, BR)
# rounded ear up on the left, pointed ear out to the right
m.tube("ears", [(-1.5, 24.0, -8.4), (-1.5, 27.4, -12.0), (-1.8, 29.6, -14.6)], [3.4, 2.8, 1.8],
       flat=0.5)
m.tube("ears", [(-2.5, 22.0, 10.5), (-3.0, 22.4, 15.5), (-3.2, 22.0, 20.4)], [4.4, 3.0, 0.6],
       flat=0.5, flat_axis="up")

# sunflower on the crown, its face tipped towards the viewer
FC, TILT = (0.6, 28.4, 3.2), math.radians(18)
n = (math.sin(TILT), math.cos(TILT), 0.0)
e1 = (math.cos(TILT), -math.sin(TILT), 0.0)
NPET = 11
for i in range(NPET):
    a = 2 * math.pi * (i + 0.5) / NPET
    dv = (math.cos(a) * e1[0], math.cos(a) * e1[1], math.sin(a))
    p0 = tuple(FC[k] + dv[k] * 3.8 for k in range(3))
    p1 = tuple(FC[k] + dv[k] * 13.0 for k in range(3))
    m.blade("petals" if i % 2 else "petals_b", [p0, p1], 2.3, thick=0.25, flat_axis="up",
            profile=(0.45, 1.0, 0.75, 0.2))
m.ellipsoid("disc", (FC[0] + n[0] * 0.7, FC[1] + n[1] * 0.7, FC[2]), (5.6, 1.6, 5.8),
            rot=(0, -18, 0))

# face
m.eye(m.on(BC, BR, 26, 6), h=3, style="dot", dark="eye:0", mirror=True, glint=False)
m.dot(m.on(BC, BR, 30, 10), "eye:1", mirror=True)
m.mouth([m.on(BC, BR, 36, -10), m.on(BC, BR, 31, -20), m.on(BC, BR, 24, -23), m.on(BC, BR, 18, -14),
         m.on(BC, BR, 12, -23), m.on(BC, BR, 5, -20), m.on(BC, BR, 0, -10)], "skin:0")

# stalk under the body ending in a leaf
with m.joint("tail", (-2.0, 12.0, 8.0)):
    m.tube("tail", [(-2.0, 12.4, 8.2), (-1.6, 9.5, 8.8), (-1.2, 7.4, 8.4)], [1.2, 1.1, 1.0])
    m.blade("leaf", [(-1.2, 7.6, 8.4), (-0.6, 4.6, 4.6), (0, 1.6, 0.0)], 3.2, thick=0.3,
            flat_axis="fwd", profile=(0.5, 1.0, 0.8, 0.2))
    m.mouth([(-0.4, 6.6, 7.2), (0.4, 2.8, 1.6)], "skin:1")

d.front3d(m, height=30, plan="floater", yaw=28)
d.back3d(m, plan="floater", elev=22)

if __name__ == "__main__":
    print(d.save(sys.argv[1] if len(sys.argv) > 1 else os.path.join(HERE, "sunblob")))
