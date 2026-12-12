#!/usr/bin/env python3
"""04 ghostblob: conversion of the owner's concept (refs/04_ghostblob.png) to a Gen 3 pair.

A salmon-pink teardrop ghost: a wide, slumped base that spreads into small lobes on the ground,
a body tapering up into a tall point that leans back, small dot eyes, and a big gaping black
mouth with a mauve rim and tiny white fangs at its corners.
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "..", "..", "..", ".claude", "skills", "gen3-pokemon-sprites", "scripts"))
from spritekit import Design  # noqa: E402
from model3d import Model  # noqa: E402

d = Design("Ghostblob")
# hues from the reference: #8b474f line, #cb85ab mauve shadow, #f99e99 body, #fbb9b7 / #fee9e8 light
d.ramp("skin", tones=["#8b474f", "#cb85ab", "#f99e99", "#fbb9b7", "#fee9e8"], has_outline=True)
d.ramp("rim", tones=["#8b474f", "#b15d75"], has_outline=False)
d.ramp("maw", tones=["#101010"], has_outline=False)
d.ramp("tooth", tones=["#c2c1be"], has_outline=False)
d.shiny_ramp("skin", tones=["#3c4c70", "#8890c8", "#a8c8f0", "#c8e0f8", "#f0f8ff"])
d.shiny_ramp("rim", tones=["#3c4c70", "#5870a8"])
d.refs = ["ditto", "grimer", "duskull", "wynaut"]
d.footprint = "none"
d.meta = {"name": "Ghostblob"}

m = Model()
# the reference is nearly flat #f99e99, mauve only low down: a narrow shadow band
SKIN = dict(shadow=0.20, deep=0.04, lightfrac=0.16, hi=0.02)
m.part("base", "skin", line="soft", **SKIN)
m.part("body", "skin", line="none", **SKIN)

BODY_Y = [0.0, 7.0, 13.0, 18.0, 21.5, 24.0]
BODY_RAD = [11.0, 10.8, 10.6, 9.8, 7.8, 3.8]
FLAT = 0.76


def front(y, z, sink=0.3):
    """Point on the front face of the (flattened) body column at height y, side offset z."""
    import bisect
    k = min(max(bisect.bisect(BODY_Y, y) - 1, 0), len(BODY_Y) - 2)
    t = (y - BODY_Y[k]) / (BODY_Y[k + 1] - BODY_Y[k])
    r = BODY_RAD[k] + (BODY_RAD[k + 1] - BODY_RAD[k]) * t
    return (FLAT * max(r * r - z * z, 0) ** 0.5 - sink, y, z)


with m.joint("body", (0, 6, 0)):
    # a broad column with sloping shoulders (wider side to side than front to back) ...
    m.tube("body", [(0, y, 0) for y in BODY_Y], BODY_RAD, flat=FLAT, flat_axis="fwd")
    m.cut("body", (0, 0.0, 0), (0, -1, 0))                       # sits flat on the ground
    # ... rising into a thin point that leans back (screen right) towards the tip
    m.tube("body", [(-0.6, 22.0, 1.0), (-1.0, 28.0, 1.6), (-1.6, 33.5, 2.4), (-2.2, 38.0, 3.2)], [3.0, 2.0, 1.1, 0.0])
    # gaping mouth: a big ragged, squarish black hole over most of the lower face, slanting
    # slightly (its lower half sits further right, as in the reference), in a mauve rim. Built
    # from a 2x2 cluster of overlapping paints so the outline comes out square, not oval.
    HOLE = [(13.0, -1.4), (13.0, 3.0), (8.8, -0.9), (8.8, 3.6)]       # (y, z) of each lobe
    for y, z in HOLE:
        c = front(y, z, sink=0.0)
        m.paint("lip", "body", "rim", (c[0], y, z), (3.4, 3.4, 3.4))
    for y, z in HOLE:
        c = front(y, z, sink=0.0)
        m.paint("mouth", "body", "maw", (c[0], y, z), (3.4, 2.6, 2.5), shade=False)
    c = front(10.9, 1.2, sink=0.0)                                    # fill the middle of the cluster
    m.paint("mouth", "body", "maw", (c[0], 10.9, 1.2), (3.4, 3.0, 2.8), shade=False)
    # ragged lower lip: a pouting rim lobe in the middle and a notch of skin at one side
    c = front(4.8, 1.8, sink=0.0)
    m.paint("lip", "body", "rim", (c[0], 4.8, 1.8), (3.0, 1.5, 2.2))
    m.paint("mouth", "body", "maw", (c[0], 6.3, 0.6), (3.0, 1.3, 1.6), shade=False)
    # teeth at the four corners: a white tip with a grey root, upper pair pointing down,
    # lower pair pointing up
    for y, z, dy in ((15.0, -3.4, 0.9), (14.8, 5.0, 0.9), (6.4, -2.0, -0.9), (6.4, 5.2, -0.9)):
        m.dot(front(y, z, sink=0.0), "tooth:0")
        m.dot(front(y - dy, z, sink=0.0), "white")
    m.eye(front(20.0, 5.4, sink=0.0), h=2, style="dot")
    m.eye(front(20.0, -3.2, sink=0.0), h=2, style="dot")
# slumped base: a low puddle that spreads past the body into little lobes
# (wider than the body, with a lobe pushed out at each side like the reference)
m.ellipsoid("base", (0.4, 1.6, 0), (9.4, 2.0, 12.8))
m.ellipsoid("base", (1.2, 2.4, 12.6), (2.8, 2.6, 3.0), mirror=True)

d.front3d(m, height=38, plan="floater")
d.back3d(m, plan="floater")

if __name__ == "__main__":
    print(d.save(sys.argv[1] if len(sys.argv) > 1 else os.path.join(HERE, "ghostblob")))
