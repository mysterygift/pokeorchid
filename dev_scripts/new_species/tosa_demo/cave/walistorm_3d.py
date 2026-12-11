#!/usr/bin/env python3
"""Walistorm, 3D rebuild (replaces the 2D walistorm.py art; species data imported unchanged).

Adult cave swift in flight: sickle wings raised in a V, forked tail, pale rump band, the
chick's saliva nest grown into a golden-white crescent collar, cowlick grown into a swept
crest. plan="bird" (flying), elevation 10, 2-stage final: front ~54 px, head 0.20-0.28.
Eyes: `fierce` with a yellow iris.

    .venv/bin/python dev_scripts/new_species/tosa_demo/cave/walistorm_3d.py
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.abspath(os.path.join(HERE, *[".."] * 4))
sys.path.insert(0, os.path.join(REPO, ".claude/skills/gen3-pokemon-sprites/scripts"))
sys.path.insert(0, HERE)
from spritekit import Design  # noqa: E402
from model3d import Model  # noqa: E402
import walistorm as old  # noqa: E402  (2D design: only its meta/refs are reused)

d = Design("Walistorm")
# hand-picked so the outline tone stays a readable navy, not the auto ramp's near-black
d.ramp("down", tones=["#283058", "#3c4468", "#58607e", "#7880a0", "#a0a8c0"])
d.ramp("nest", "#ecd8a0", n=3)                                    # golden-white nest collar
d.ramp("bib", tones=["#b0b8d0", "#e8e8f0"], has_outline=False)    # pale throat / rump
d.ramp("beak", tones=["#d88028", "#f8c048"], has_outline=False)   # beak + iris
d.shiny_ramp("down", tones=["#482818", "#684030", "#9a7050", "#b89070", "#d0b090"])
d.shiny_ramp("nest", "#f0b8c0")
d.refs = ["swellow", "fearow", "skarmory", "pidgeot"]
d.footprint = old.d.footprint
d.elevation = 10
d.meta = dict(old.d.meta)

m = Model()
m.part("tail", "down", cover=0.3)
m.part("legs", "down", cover=0.3)
m.part("farwing", "down", cover=0.3)
m.part("body", "down")
m.part("collar", "nest")
m.part("wings", "down", cover=0.3)
m.part("head", "down")
m.part("crest", "down", cover=0.3)
m.part("beak", "beak")
HEAD_C, HEAD_R = (6.6, 12.6, 0), (2.6, 2.4, 2.5)

# streamlined body: a tube thick at the chest, thin at the tail; pale rump band
m.tube("body", [(-5.4, 9.6, 0), (-1.6, 10.2, 0), (2.4, 11.0, 0), (4.6, 11.6, 0)], [1.1, 2.7, 3.1, 2.2])
m.paint("rump", "body", "bib", (-3.6, 10.2, 0), (1.1, 3.0, 3.2))
m.texture("body", "feathers", size=2.0, marks=False)
with m.joint("tail", (-5.0, 9.6, 0)):
    m.tail("tail", "fork", (-5.0, 9.6, 0), length=7.5, width=1.5, lift=-8)
# tiny swift legs tucked up under the belly
m.stroke("legs", [(1.2, 8.6, 0.9), (-0.4, 7.6, 1.1)], mirror=True)
# wings: thin sickle blades swept up and back in a V with stepped primaries on the trailing
# edge; mid-upstroke and banking, so the near wing (+z) is raised higher than the far one
with m.joint("wing_l", (0.8, 11.2, 2.2)):
    root, elbow, wrist, tip = (0.8, 11.2, 2.2), (1.4, 14.4, 5.0), (0.0, 18.8, 7.0), (-4.8, 24.4, 8.4)
    m.blade("wings", [root, elbow, wrist, tip], 1.7, thick=0.25, flat_axis="side", profile=(0.8, 1.0, 0.7, 0.15), sharp=True)
    m.feathers("wings", wrist, [(-5.2, 21.6, 7.8), (-5.0, 19.6, 7.4), (-3.8, 17.8, 6.8)], 1.0,
               thick=0.3, flat_axis="side")
with m.joint("wing_r", (0.6, 11.6, -2.2)):
    root, elbow, wrist, tip = (0.6, 11.6, -2.2), (1.2, 14.0, -5.0), (-0.4, 17.6, -7.2), (-5.4, 22.6, -9.0)
    m.blade("farwing", [root, elbow, wrist, tip], 1.6, thick=0.25, flat_axis="side", profile=(0.8, 1.0, 0.7, 0.15), sharp=True)
    m.feathers("farwing", wrist, [(-5.4, 19.4, -8.2), (-5.0, 17.6, -7.8), (-3.8, 16.2, -7.2)], 1.0,
               thick=0.3, flat_axis="side")
# nest collar: a proud crescent of hardened strands round the throat, ragged lower edge
COL_C, COL_R = (4.6, 10.4, 0), (1.5, 2.1, 3.0)
m.ellipsoid("collar", COL_C, COL_R, rot=(0, -25, 0))
m.tufts("collar", COL_C, COL_R, az=(-70, 70), el=(-60, -20), n=6, length=1.3, width=0.6)
with m.joint("head", (4.8, 11.6, 0), scale=0.86):   # into the final-stage head band
    m.ellipsoid("head", HEAD_C, HEAD_R)
    m.paint("throat", "head", "bib", (8.6, 11.4, 0), (1.5, 1.3, 2.0))
    m.crest("crest", "plume", (5.8, 14.8, 0), length=4.2, width=0.75, n=2)   # the chick's cowlick, grown
    m.cone("beak", (8.8, 12.2, 0), (11.0, 11.6, 0), 0.85, flat=0.55, flat_axis="side")   # sharp wedge beak
    m.eye(m.on(HEAD_C, HEAD_R, 34, 8), h=3, style="fierce", iris="beak", mirror=True)

# pose: banking dive, head pressing forward, tail spread
d.front3d(m, height=52, plan="bird", yaw=50, turns={"head": (-14, -4, 0), "tail": (0, 10, 0)})   # turns add to the bird preset
d.back3d(m, plan="bird", back_ratio=0.95)

if __name__ == "__main__":
    print(d.save(os.path.join(HERE, "walistorm")))
