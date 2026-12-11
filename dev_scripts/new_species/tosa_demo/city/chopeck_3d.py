#!/usr/bin/env python3
"""Chopeck, 3D rebuild (model3d). Same species data as chopeck.py (imported unchanged).

Model: perched myna - teardrop chocolate body pitched forward with the black hood running onto
the breast, folded wings with stepped primaries and a white flash, a dark tail fan with white
tips, short yellow legs; a neck/head joint with a black head, stout yellow bill, bare yellow
eye skin, and the signature forward-sweeping pompadour quiff of stepped feathers.
Eyes: `pupil` (white eye, small pupil: a cheeky, chatty myna) in a yellow eye patch.
Plan: bird. Stage: single -> 53 px.
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import _city3d  # noqa: E402,F401
from spritekit import Design  # noqa: E402
from model3d import Model  # noqa: E402
import chopeck as old  # noqa: E402  (2D version: only its meta is reused)

OUT = os.path.join(HERE, "chopeck")

d = Design("Chopeck")
d.ramp("brown", tones=["#704428", "#7c4c30", "#a06840", "#c48c5c"])
d.ramp("head", tones=["#544c78", "#4c5070", "#64688a", "#8a90ac"])
d.ramp("yel", "#f0c028", n=3, outline=False)
d.ramp("wht", tones=["#b8b8c8", "#f8f8f8"], has_outline=False)
d.shiny_ramp("brown", tones=["#284868", "#386890", "#5088b0", "#78a8c8"])
d.shiny_ramp("head", tones=["#503040", "#603c4c", "#805868", "#a87c88"])
d.refs = ["murkrow", "swellow", "doduo", "pidgeotto"]
d.footprint = "claw"
d.meta = dict(old.d.meta)

m = Model()
for p, r in (("tail", "head"), ("legs", "yel"), ("body", "brown"), ("wings", "brown"),
             ("head", "head"), ("quiff", "head"), ("quiff2", "head"), ("bill", "yel")):
    m.part(p, r, **({"cover": 0.3} if p in ("legs", "wings", "tail") else {}))

# thin, straight-jointed legs (shin ~0.4 units = 2 px) with small clawed feet
def _talons(m, name, hip, foot):
    # leg()'s own claw foot scales with the ankle radius and is ~1 px on a bird this thin:
    # a slightly bigger claw foot plus a back toe, inside the joint so it moves with the leg
    m.foot("legs", (foot[0], 0.0, foot[2]), 0.8, "claw")
    m.cone("legs", (foot[0], 0.25, foot[2]), (foot[0] - 1.2, 0.05, foot[2]), 0.22)


for nm, z in (("leg_l", 1.7), ("leg_r", -1.7)):
    m.leg("legs", nm, (1.2, 6.4, z), (1.6, 0.4, z), radii=(0.5, 0.4, 0.35), knee=0.3,
          inside=_talons)
# body: slim teardrop - full chest, tapering hard to a narrow rump (radius per point)
m.tube("body", [(4.6, 11.4, 0), (1.6, 9.4, 0), (-2.4, 7.6, 0), (-6.0, 6.6, 0)], [3.7, 3.9, 2.8, 1.3])
m.paint("bib", "body", "head", (5.4, 12.6, 0), (2.6, 2.8, 3.8))
m.paint("vent", "body", "wht", (-3.8, 5.6, 0), (2.4, 1.4, 2.4))
m.texture("body", "feathers", size=2.4, marks=False)
# tail fan: thin stepped feathers angled down-back, white tips
m.feathers("tail", (-5.4, 6.8, 0), [(-12.8, 3.8, 1.2), (-13.4, 5.0, 0.0), (-12.8, 6.2, -1.2)], 1.5,
           thick=0.25, flat_axis="up")
m.paint("tailtip", "tail", "wht", (-12.9, 5.0, 0), (1.6, 2.6, 3.4))
m.paint("tailtip", "tail_b", "wht", (-12.9, 5.0, 0), (1.6, 2.6, 3.4))
# folded wing: one thin blade along the flank, stepped primaries trailing back, white flash
m.blade("wings", [(3.0, 10.4, 3.2), (-1.4, 9.6, 3.6), (-5.6, 7.8, 3.0)], 2.6, thick=0.2,
        mirror=True, profile=(0.7, 1.0, 0.45))
# angular primaries: long, narrow, each ending in a point
m.feathers("wings", (-3.0, 8.6, 3.2), [(-11.4, 6.0, 2.8), (-11.8, 4.8, 2.6), (-10.2, 4.0, 2.6)],
           0.85, thick=0.22, mirror=True)
m.paint("flash", "wings", "wht", (-5.0, 8.0, 3.4), (1.4, 1.2, 1.4), mirror=True)
m.texture("wings", "feathers", size=2.0)

HEAD_C, HEAD_R = (6.0, 16.0, 0), (3.1, 2.9, 3.0)
with m.joint("head", (4.4, 13.0, 0)):
    m.ellipsoid("head", HEAD_C, HEAD_R)
    # signature pompadour: two thick strands rolling up off the crown and forward over the bill
    m.tube("quiff", [(4.6, 18.4, 0.7), (6.8, 21.6, 0.7), (10.0, 22.0, 0.7), (11.8, 20.2, 0.7)],
           [1.8, 1.7, 1.2, 0.15])
    m.tube("quiff2", [(5.4, 18.2, -0.8), (7.6, 20.8, -0.8), (10.4, 20.8, -0.8), (11.6, 19.2, -0.8)],
           [1.6, 1.5, 1.0, 0.12])
    m.cone("bill", (8.4, 15.7, 0), (13.2, 14.6, 0), 1.05)                       # sharp, pointed bill
    m.cone("bill", (8.4, 15.0, 0), (11.8, 14.3, 0), 0.7)                        # lower mandible
    # near eye at az 34; the far one a little further forward so the bill doesn't hide it
    for az in (34, -24):
        eye = m.on(HEAD_C, HEAD_R, az, 10, sink=-0.3)
        m.paint("eyeskin", "head", "yel", eye, (1.9, 1.8, 1.6))              # bare yellow skin
        m.eye(eye, h=4, style="pupil")
    m.mouth([(8.8, 15.2, 1.0), (11.8, 14.8, 0.4)], "yel:0", mirror=True)    # bill gape

d.front3d(m, height=53, plan="bird", pose="tilt", cx=30)         # cocky head-tilt
d.back3d(m, plan="bird")

if __name__ == "__main__":
    print(d.save(OUT))
    _city3d.report(d, OUT)
