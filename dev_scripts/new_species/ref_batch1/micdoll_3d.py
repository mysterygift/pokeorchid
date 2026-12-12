#!/usr/bin/env python3
"""Micdoll (ref_batch1 #14): tan doll / mime figure waving a microphone.

Conversion of refs/14_micdoll.png. The model is laid out in REFERENCE PIXELS through P(u, v, depth):
u, v = the pixel in the reference (37x43), depth = towards the front camera. So the front matches
the drawing directly, and the back camera shows the same model from behind.
Front 36 px (inside the single-stage band; ref x0.84).
"""
import math
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import _rb_14_15_19 as rb  # noqa: E402  (adds the skill scripts to sys.path)
from spritekit import Design  # noqa: E402
from model3d import Model  # noqa: E402

YAW = 30.0                                   # biped front camera
_s, _c = math.sin(math.radians(YAW)), math.cos(math.radians(YAW))
RIGHT = (-_s, 0.0, _c)                       # screen-right in model space
TOWARD = (_c, 0.0, _s)                       # towards the front camera
W, GROUND = 37, 42.5


def P(u, v, dep=0.0):
    sx, sy = u - W / 2, GROUND - v
    return (sx * RIGHT[0] + dep * TOWARD[0], sy, sx * RIGHT[2] + dep * TOWARD[2])


def S(cu, cv, r, u, v, sink=0.0):
    """Point on the front of a sphere (centre cu,cv, radius r) under reference pixel (u, v)."""
    du, dv = u - cu, v - cv
    dep = math.sqrt(max(0.0, r * r - du * du - dv * dv)) - sink
    return P(u, v, dep)


d = Design("Micdoll")
d.ramp("tan", tones=["#805430", "#a77645", "#cfad65", "#f0da97", "#f9efd0"])
d.ramp("ink", tones=["#18181c", "#2b2c2f", "#46464e"])
d.ramp("mic", tones=["#64637a", "#9797a4", "#c7c8cb", "#f4f4f4"])
d.ramp("tongue", tones=["#c05868", "#e88890"])
d.shiny_ramp("tongue", tones=["#3c70a8", "#70a0d8"])
d.shiny_ramp("tan", tones=["#704068", "#a06890", "#c890b0", "#ecc4d8", "#f8e4ee"])
d.shiny_ramp("ink", tones=["#182030", "#283448", "#405070"])
d.shiny_ramp("mic", tones=["#806020", "#b09040", "#d8c070", "#f8f0c0"])
d.refs = ["mr_mime", "jigglypuff", "chimecho"]
d.meta = {"name": "Micdoll"}

m = Model()
for p, r in (("ears", "ink"), ("tuft", "tan"), ("legs", "tan"), ("body", "tan"), ("arms", "tan"),
             ("head", "tan"), ("mic", "mic")):
    # the reference is mostly the light tan: more light share, less shadow
    m.part(p, r, **({"lightfrac": 0.42, "shadow": 0.26} if r == "tan" else {}))

HC, HR = (20.0, 16.2), 9.3
# head: big round ball
m.ellipsoid("head", P(*HC, 0), (HR, 9.0, HR))
# black pointed ears: one up-left behind the crown, one sticking out to the right
m.cone("ears", P(15.5, 9.5, -2.0), P(13.2, 2.6, -3.0), 2.7, flat=0.5)
m.cone("ears", P(28.5, 16.5, -1.5), P(36.4, 17.6, -2.0), 2.9, flat=0.5)
# head tuft: a two-lobed tan flame from the crown, leaning up-right
m.cone("tuft", P(22.6, 9.0, 0.5), P(22.4, 0.2, 0.0), 1.9, flat=0.55)
m.cone("tuft", P(25.6, 8.4, 0.5), P(29.6, 2.0, 0.0), 2.5, flat=0.55)
m.cone("tuft", P(27.0, 8.6, 0.0), P(32.4, 7.2, -0.5), 1.4, flat=0.55)

# torso, small under the head
m.ellipsoid("body", P(19.8, 30.2, -0.5), (5.6, 5.0, 5.0))
# legs: the near-left one kicked out sideways, the right one straight down
m.tube("legs", [P(15.0, 34.6, 1.0), P(9.0, 36.4, 1.5), P(4.2, 36.6, 1.5)], [2.4, 2.1, 1.9])
m.ellipsoid("legs", P(4.4, 36.9, 1.5), (2.2, 1.8, 2.2))
m.tube("legs", [P(20.0, 33.6, -1.0), P(19.8, 38.4, -1.0)], [2.8, 2.5])
m.ellipsoid("legs", P(19.8, 39.8, -1.0), (2.7, 2.2, 2.7))

# waving arm with the microphone (up-left), relaxed arm out to the right
m.tube("arms", [P(15.4, 27.6, 1.2), P(11.0, 29.0, 2.6), P(8.4, 29.8, 3.0)], [1.9, 1.7, 1.6])
m.ellipsoid("arms", P(8.0, 29.8, 3.2), (2.2, 2.0, 2.0))
m.tube("arms", [P(24.0, 28.4, -1.0), P(27.6, 31.0, -1.2), P(29.2, 32.2, -1.2)], [2.0, 1.8, 1.7])
m.ellipsoid("arms", P(29.0, 32.0, -1.2), (1.9, 1.8, 1.9))
m.tube("mic", [P(12.6, 30.2, 4.2), P(9.0, 27.0, 4.2), P(6.2, 24.6, 4.2)], [0.9, 0.9, 1.0])
m.ellipsoid("mic", P(4.2, 22.6, 4.2), 3.6)
m.texture("mic", "cracks", size=1.4)
# the cable trailing from behind the body down to the right
m.line([P(23.2, 34.6, -2.0), P(25.2, 36.4, -2.0), P(27.2, 38.4, -2.0)], "mic:1")

# face: one big eye (the other is turned away), a wide open V grin
m.eye(S(*HC, HR, 18.6, 11.6, sink=0.3), h=4, style="pupil")
# wide open grin: a filled dark D (flat top from corner to corner, round bottom) with a
# lighter tongue in the bottom. Paints take no cuts=, so the flat top is cut into the paint's
# ellipsoid after it is added (workaround).
m.paint("mouth", "head", "ink", S(*HC, HR, 20.4, 14.8), (5.2, 5.0, 4.0), rot=(60, 4, 0), tone=0)
m.paints[-1][2].cuts.append((P(20.4, 14.2, 8.0), (0.0, 1.0, 0.0)))
m.paint("tongue", "head", "tongue", S(*HC, HR, 21.2, 18.2), (2.6, 1.6, 3.0), rot=(60, 0, 0))

d.front3d(m, height=36, plan="biped", yaw=YAW)
d.back3d(m, plan="biped")

if __name__ == "__main__":
    rb.finish(d, "micdoll", "14_micdoll.png")
