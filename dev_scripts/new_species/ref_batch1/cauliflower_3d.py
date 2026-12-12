#!/usr/bin/env python3
"""11 cauliflower: conversion of the owner's concept (refs/11_cauliflower.png) to a Gen 3 pair.

A round peach-pink floating creature turned a little to the viewer's left, with a long pointed
ear up on the left and another out to the right, small red eyes, an open smile with a red
tongue, a collar of pointed green leaves round its crown holding a big lumpy cream
cauliflower head with tan swirls, and a long thin tail hanging below with a hooked tip.
"""
import math
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "..", "..", "..", ".claude", "skills", "gen3-pokemon-sprites", "scripts"))
from spritekit import Design  # noqa: E402
from model3d import Model  # noqa: E402

d = Design("Cauliflower")
# reference: #914848 / #df937c / #ffd7bb skin, #29834a / #57a85b / #83cd7b leaves,
# #c6ab4f / #e3d78c / #fff9ca curd, #b02d39 / #ee4152 eyes and tongue
d.ramp("skin", tones=["#914848", "#df937c", "#ffd7bb", "#ffeadc"], has_outline=True)
d.ramp("leaf", tones=["#1f6038", "#29834a", "#57a85b", "#83cd7b"], has_outline=True)
d.ramp("curd", tones=["#c6ab4f", "#e3d78c", "#fff9ca"], has_outline=True)
d.ramp("red", tones=["#b02d39", "#ee4152"], has_outline=False)
d.shiny_ramp("skin", tones=["#5a4a8a", "#a090d0", "#d8ccf4", "#f0ecff"])
d.shiny_ramp("leaf", tones=["#5c4a18", "#8a7024", "#b89a3c", "#dcc464"])
d.shiny_ramp("curd", tones=["#9c8a4a", "#d8cc8c", "#fff9ca"])
d.shiny_ramp("red", tones=["#b02d39", "#ee4152"])
d.refs = ["clefairy", "jigglypuff", "bellossom", "snubbull"]
d.footprint = "none"
d.meta = {"name": "Cauliflower"}

m = Model()
SKIN = dict(shadow=0.30, deep=0.05, lightfrac=0.18, hi=0.03)
m.part("tail", "skin", cover=0.35, **SKIN)
m.part("body", "skin", **SKIN)
m.part("ears", "skin", **SKIN)
CURD = dict(outline="tone", line="tone", lightfrac=0.45, shadow=0.24)
m.part("curd", "curd", **CURD)
m.part("leaves", "leaf")
m.part("leaves_b", "leaf")

BC, BR = (0, 27.0, 0), (10.0, 11.4, 14.0)
m.ellipsoid("body", BC, BR)
# long pointed ears: one up to the upper left, one straight out to the right
m.tube("ears", [(-1.0, 32.0, -8.5), (-1.6, 38.5, -13.6), (-2.0, 45.5, -17.6)], [6.0, 3.4, 0.5],
       flat=0.45, flat_axis="fwd", sharp=True)
m.tube("ears", [(-1.0, 30.5, 9.5), (-1.6, 31.4, 18.0), (-2.0, 32.4, 27.0)], [6.0, 3.2, 0.5],
       flat=0.45, flat_axis="fwd", sharp=True)

# face: small red eyes with a glint, open smile with a red tongue
m.eye(m.on(BC, BR, 24, 6), h=3, style="dot", dark="red:1", mirror=True, glint=False)
m.dot(m.on(BC, BR, 27, 10), "white", mirror=True)
m.paint("tongue", "body", "red", m.on(BC, BR, 12, -20), (2.0, 2.2, 2.2))
m.mouth([m.on(BC, BR, 30, -10), m.on(BC, BR, 20, -16), m.on(BC, BR, 12, -14),
         m.on(BC, BR, 3, -17), m.on(BC, BR, -4, -12)], "skin:0")

# the cauliflower head: a big curd with lumpy florets, sitting on the crown
CC, CR = (-2.5, 50.0, 4.0), (10.5, 11.6, 14.6)
m.ellipsoid("curd", CC, CR)
FLORETS = [(-75, 30), (-45, 48), (-12, 62), (22, 58), (52, 44), (80, 28), (105, 14), (-100, 12),
           (-30, 22), (8, 30), (40, 18), (-58, 4), (68, 2), (140, 40), (-140, 40), (180, 66)]
for i, (az, el) in enumerate(FLORETS):
    m.ellipsoid("curd", m.on(CC, CR, az, el, sink=1.6), 4.2)
# tan swirls on the florets: small open curls
for az, el in [(-35, 36), (20, 40), (0, 12), (50, 16), (-62, 14), (160, 30), (-160, 34), (130, 10), (-130, 12)]:
    pts = []
    for k in range(8):
        ang = math.radians(200 - k * 40)
        rad = 3.0 + 4.0 * k / 7
        pts.append(m.on(CC, CR, az + rad * math.cos(ang), el + rad * math.sin(ang), sink=-1.4))
    m.mouth(pts, "curd:1")

# collar of pointed leaves round the crown, in front of the curd
LC = (-0.5, 37.0, 3.0)
for i, a in enumerate([-84, -48, -14, 20, 52, 84, 116]):
    ra = math.radians(a)
    dx, dz = math.cos(ra), math.sin(ra)
    p0 = (LC[0] + dx * 7.0, LC[1], LC[2] + dz * 9.0)
    p1 = (LC[0] + dx * 11.0, LC[1] + 4.5, LC[2] + dz * 13.0)
    p2 = (LC[0] + dx * 12.4, LC[1] + 8.5 + 1.5 * (i % 2), LC[2] + dz * 14.0)
    axis = "fwd" if abs(dx) > 0.6 else "side"
    m.blade("leaves" if i % 2 else "leaves_b", [p0, p1, p2], 4.6, thick=0.25, flat_axis=axis,
            profile=(0.55, 1.0, 0.6, 0.1), sharp=True)

# long thin tail hanging below, ending in a hook
with m.joint("tail", (-3.0, 18.0, 10.0)):
    m.tube("tail", [(-3.0, 18.5, 10.5), (-2.0, 14.5, 12.0), (-1.2, 11.2, 9.0), (-0.6, 9.4, 4.0),
                    (0, 6.6, -0.6), (0, 3.2, -2.4), (0, 1.0, -1.2), (0, 1.0, 1.2), (0, 2.6, 2.4)],
           [1.4, 1.3, 1.2, 1.2, 1.2, 1.3, 1.5, 1.4, 1.1])

d.front3d(m, height=49, plan="floater", yaw=18)
d.back3d(m, plan="floater")

if __name__ == "__main__":
    print(d.save(sys.argv[1] if len(sys.argv) > 1 else os.path.join(HERE, "cauliflower")))
