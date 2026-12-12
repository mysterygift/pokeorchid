#!/usr/bin/env python3
"""Yeti (ref_batch1 #19): a big shaggy blue fur ball with a jagged fringe, a light brow over a
dark slit eye, a gaping mouth with big white fangs, white-clawed dark hands, dark feet and a
bushy tail sweeping up behind on the right.

Conversion of refs/19_yeti.png (76x60). The reference is 76 px wide, so the fit is width-bound
(the renderer caps the front at 60 px wide): ~47 px tall instead of 48. Laid out in reference
pixels via rb.Frame, so the front lines up with the drawing; the back is the same model.
"""
import math
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import _rb_14_15_19 as rb  # noqa: E402
from spritekit import Design  # noqa: E402
from model3d import Model  # noqa: E402

F = rb.Frame(76, 59.5)
P, S = F.P, F.S

d = Design("Yeti")
d.ramp("fur", tones=["#3f6a80", "#6099ae", "#94c1e2", "#b9e1ee"])
d.ramp("ink", tones=["#1e211d", "#2d2f2d", "#4f5450"])
d.ramp("wht", tones=["#8ea092", "#c4d2bf", "#f9f9f9"])
d.shiny_ramp("fur", tones=["#7a5a88", "#a07ab0", "#c8a4d8", "#e4cef0"])
d.shiny_ramp("ink", tones=["#201828", "#302838", "#504860"])
d.shiny_ramp("wht", tones=["#a09878", "#d8d0b0", "#fcf8e8"])
d.refs = ["primeape", "ursaring", "piloswine", "snorlax"]
d.meta = {"name": "Yeti"}

m = Model()
for p, r, o in (("tail", "fur", {"light": -1}), ("feet", "ink", {}), ("body", "fur", {}),
                ("fringe", "fur", {}), ("brow", "fur", {"light": 1}), ("hands", "ink", {}),
                ("arms", "fur", {}), ("fangs", "wht", {}), ("claws", "wht", {})):
    m.part(p, r, **o)

BC, BR, BD = (31.2, 28.0), (22.6, 25.0), 17.0       # the body ball (centre, across/up radii, depth)


def surf(u, v, out=0.0):
    """Point on the camera-facing surface of the body ball, pushed `out` towards the camera."""
    return S(BC[0], BC[1], BR, u, v, sink=-out, rdep=BD)


F.E(m, "body", BC[0], BC[1], 0.0, (BR[0], BR[1], BD))
F.E(m, "body", 27.0, 38.0, 0.0, (17.6, 14.4, 14.0))            # fuller lower-left belly

# --- shaggy fringe: spikes all round the silhouette (top crest, left side, bottom, right shoulder)
def spike(a_deg, length, r=2.0, dep=0.0, scale=0.92):
    a = math.radians(a_deg)
    bu, bv = BC[0] + BR[0] * scale * math.cos(a), BC[1] - BR[1] * scale * math.sin(a)
    tu, tv = BC[0] + (BR[0] + length) * math.cos(a), BC[1] - (BR[1] + length) * math.sin(a)
    m.cone("fringe", P(bu, bv, dep), P(tu, tv, dep), r)


for a, ln in ((66, 3.5), (78, 4.5), (90, 4.0), (102, 4.5), (116, 3.0), (130, 2.5), (148, 2.0),
              (166, 1.8), (196, 1.6), (214, 2.0), (232, 2.6), (250, 2.4), (268, 2.2), (292, 2.2),
              (316, 2.0), (36, 2.6), (20, 2.0)):
    spike(a, ln)
# pointed shoulder tuft / ear on the upper right
m.cone("fringe", P(46.0, 13.0, -4.0), P(52.6, 7.0, -4.0), 3.6)
m.cone("fringe", P(43.0, 11.0, -3.0), P(46.6, 7.6, -3.0), 2.4)

# --- face: light brow ridge over a dark slit eye, gaping mouth with big fangs
m.ellipsoid("brow", surf(19.4, 13.6, -1.8), (4.0, 2.6, 7.0), rot=(F.rot_yaw, -8, 0))
m.paint("socket", "body", "ink", surf(16.4, 17.6), (3.4, 1.4, 2.0), rot=(F.rot_yaw, 6, 0), tone=1)
m.eye(surf(16.2, 17.6, -0.2), h=2, style="sleepy")
m.paint("mouth", "body", "ink", surf(19.0, 26.4), (10.0, 4.8, 10.0), rot=(F.rot_yaw, -4, 0))
for (u0, v0), (u1, v1), r in (((11.6, 24.6), (11.4, 35.6), 1.7),      # long tusk, left corner
                              ((22.2, 24.4), (22.0, 29.6), 1.6),
                              ((26.4, 24.4), (26.4, 35.2), 1.8)):
    m.cone("fangs", surf(u0, v0, 1.6), surf(u1, v1, 2.6), r * 1.3)

# --- hands: the near one clenched in front of the belly, claws up; the far one out on the left
m.ellipsoid("hands", surf(36.6, 39.6, 1.8), (6.4, 2.4, 3.0), rot=(F.rot_yaw, 0, 0))
for u, top in ((33.4, 32.0), (38.4, 31.4), (43.0, 32.6)):
    m.cone("claws", surf(u, 38.4, 2.8), surf(u + 0.2, top, 3.6), 1.8)
m.tube("arms", [surf(12.0, 36.6, -2.0), P(6.6, 36.8, 2.0)], [2.8, 2.6])
m.ellipsoid("hands", P(4.2, 36.6, 2.0), (4.4, 2.6, 3.0), rot=(F.rot_yaw, 0, 0))
m.cone("claws", P(1.8, 35.6, 2.4), P(1.6, 29.6, 2.4), 1.3)
m.cone("claws", P(4.6, 35.6, 2.6), P(4.8, 32.0, 2.6), 1.1)

# --- feet
m.ellipsoid("feet", P(20.4, 55.4, 3.0), (6.4, 2.8, 4.4), rot=(F.rot_yaw, 0, 0))
m.ellipsoid("feet", P(43.4, 55.8, -2.0), (4.2, 3.4, 4.0), rot=(F.rot_yaw, 0, 0))

# --- bushy tail sweeping up behind on the right, spiky tip
with m.joint("tail", P(48.0, 44.0, -8.0)):
    m.tube("tail", [P(47.0, 46.6, -8.0), P(56.6, 39.6, -8.0), P(65.6, 31.0, -8.0), P(72.0, 25.8, -8.0)],
           [7.0, 8.4, 6.0, 2.8])
    for (u0, v0), (u1, v1) in (((60.0, 29.0), (61.0, 22.4)), ((66.0, 26.0), (68.0, 21.6)),
                               ((70.0, 25.0), (75.4, 22.0)), ((72.0, 28.0), (75.4, 27.6)),
                               ((64.0, 35.0), (68.4, 36.0))):
        m.cone("tail", P(u0, v0, -8.0), P(u1, v1, -8.0), 2.0)
m.texture("body", "fur", size=2.6)
m.texture("tail", "fur", size=2.4)

d.front3d(m, height=48, plan="biped", yaw=F.yaw, cx=30)   # 61 px wide: keep off the right edge
d.back3d(m, plan="biped")

if __name__ == "__main__":
    rb.finish(d, "yeti", "19_yeti.png")
