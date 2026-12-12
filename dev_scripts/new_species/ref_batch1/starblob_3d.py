#!/usr/bin/env python3
"""03 starblob: conversion of the owner's concept (refs/03_starblob.png) to a Gen 3 pair.

A peach-pink five-pointed star blob: a round body with a knobbed point on top, two side points
(the arms), two short bottom points (the feet), tiny paws on the belly, bead eyes, a wavy
frown, and a dark red mark on the right-hand point.
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "..", "..", "..", ".claude", "skills", "gen3-pokemon-sprites", "scripts"))
from spritekit import Design  # noqa: E402
from model3d import Model  # noqa: E402

d = Design("Starblob")
# hues from the reference: #622018 line, #de7b6a / #ff9c8a / #ffc5ac / #ffe1d5 body, #c54a41 marks
d.ramp("skin", tones=["#622018", "#de7b6a", "#ff9c8a", "#ffc5ac", "#ffe1d5"], has_outline=True)
d.ramp("mark", tones=["#622018", "#c54a41"], has_outline=False)
d.shiny_ramp("skin", tones=["#283c70", "#6c8cd8", "#90b0f0", "#b8d0f8", "#e0ecff"])
d.shiny_ramp("mark", tones=["#283c70", "#4868c0"])
d.refs = ["cleffa", "clefairy", "staryu", "jigglypuff"]
d.footprint = "none"
d.meta = {"name": "Starblob"}

m = Model()
# the reference is mostly the light peach (#ffc5ac): bias the shading light
SKIN = dict(shadow=0.30, deep=0.05, lightfrac=0.46, hi=0.05)
for p in ("feet", "paws"):
    m.part(p, "skin", **SKIN)
m.part("body", "skin", line="none", **SKIN)
m.part("knob", "skin", line="soft", **SKIN)
m.part("points", "skin", line="none", **SKIN)          # points flow out of the body, no seam

BODY_C, BODY_R = (0, 10.2, 0), (7.4, 7.8, 9.4)
with m.joint("body", (0, 8, 0)):
    m.ellipsoid("body", BODY_C, BODY_R)
    # star points: thick flattened cones so they flow out of the body, not stuck-on spikes
    m.cone("points", (0, 13.0, 6.4), (0.2, 13.6, 14.6), 3.7, flat=0.6, flat_axis="fwd", mirror=True)   # arms
    # top point: a broad base so the shoulders run straight out to the arm points, star-like
    m.tube("points", [(0, 12.0, 0), (0, 17.0, 0), (0, 21.0, 0), (0, 23.4, 0)], [7.0, 3.6, 1.3, 0.8])
    m.ellipsoid("knob", (0, 24.4, 0), (1.6, 1.5, 1.6))     # knob (own part, soft seam)
    m.paint("redtip", "points", "mark", (0.4, 13.6, 14.2), (3.4, 2.8, 3.4))       # dark red mark, right-hand point
    m.eye(m.on(BODY_C, BODY_R, 22, 6), h=2, style="dot", mirror=True)
    m.dot(m.on(BODY_C, BODY_R, 22, 14), "white", mirror=True)                 # glint above each eye
    m.mouth([m.on(BODY_C, BODY_R, 13, -14), m.on(BODY_C, BODY_R, 0, -10), m.on(BODY_C, BODY_R, -13, -14)],
            "mark:1")                                                            # small frown
    # tiny paws resting on the lower belly
    m.ellipsoid("paws", m.on(BODY_C, BODY_R, 30, -50, sink=0.2), (1.5, 1.1, 1.5), mirror=True)
# stubby bottom points as feet
m.cone("feet", (0, 4.2, 4.2), (0.6, 0.0, 6.6), 3.2, flat=0.75, flat_axis="up", mirror=True)

d.front3d(m, height=26, plan="floater")
d.back3d(m, plan="floater")

if __name__ == "__main__":
    print(d.save(sys.argv[1] if len(sys.argv) > 1 else os.path.join(HERE, "starblob")))
