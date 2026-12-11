#!/usr/bin/env python3
"""Sarangling, 3D rebuild (replaces the 2D sarangling.py art; species data imported unchanged).

Cave-swiftlet chick sitting in its golden-white saliva nest cup, little wings flapping, down
cowlick on the crown. plan="bird", 2-stage basic: front ~39 px, head 0.30-0.36 of the height.
Eyes: `bead` (cute basic).

    .venv/bin/python dev_scripts/new_species/tosa_demo/cave/sarangling_3d.py
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.abspath(os.path.join(HERE, *[".."] * 4))
sys.path.insert(0, os.path.join(REPO, ".claude/skills/gen3-pokemon-sprites/scripts"))
sys.path.insert(0, HERE)
from spritekit import Design  # noqa: E402
from model3d import Model  # noqa: E402
import sarangling as old  # noqa: E402  (2D design: only its meta/refs are reused)

d = Design("Sarangling")
d.ramp("down", "#707898")                                         # dusky blue-grey down
d.ramp("nest", "#ecd8a0", n=3)                                    # golden-white saliva nest
d.ramp("bib", tones=["#b0b8d0", "#e8e8f0"], has_outline=False)    # pale chest
d.ramp("beak", tones=["#d88028", "#f8b848"], has_outline=False)
d.shiny_ramp("down", "#b88a60")                                   # cocoa-brown chick
d.shiny_ramp("nest", "#f0b8c0")                                   # rosy "red nest"
d.refs = ["taillow", "swablu", "natu", "pidgey"]
d.footprint = old.d.footprint
d.meta = dict(old.d.meta)

m = Model()
m.part("nestback", "nest")
m.part("tail", "down", cover=0.3)
m.part("wings", "down", cover=0.3)
m.part("body", "down")
m.part("nest", "nest")
m.part("head", "down")
m.part("tuft", "down", cover=0.3)
m.part("beak", "beak")
HEAD_C, HEAD_R = (2.4, 12.2, 0), (3.4, 3.2, 3.5)

# nest: a wide shallow cup; the back rim shows behind the chick, the front wall hides its lap
m.ellipsoid("nestback", (-1.0, 4.6, 0), (6.4, 1.4, 7.0))
m.ellipsoid("nest", (0.4, 2.6, 0), (7.6, 2.6, 7.8))
m.cut("nest", (0, 4.3, 0), (0, 1, 0))                            # flat-topped rim: a hard edge
m.cut("nestback", (0, 5.3, 0), (0, 1, 0))
m.texture("nest", "stripes", size=1.4, density=0.5)               # saliva strands
# body: a tapering tube, plump at the chest, narrowing to the neck and to the stubby tail
m.tube("body", [(-3.0, 6.2, 0), (0.0, 7.4, 0), (1.6, 9.6, 0)], [3.2, 4.0, 2.6])
m.paint("chest", "body", "bib", (3.8, 8.2, 0), (1.4, 2.0, 1.9))
m.texture("body", "feathers", size=2.4, marks=False)
m.tail("tail", "fan", (-4.6, 7.4, 0), length=3.0, width=1.6, lift=35)
# wings: thin pointed blades flapping up and out (near one higher: an excited cheep), with
# stepped feathers along the trailing edge
for name, s_, up in (("wing_l", 1, 1.0), ("wing_r", -1, 0.8)):
    S = (-0.6, 9.4, 3.0 * s_)
    M = (-0.9, 9.4 + 2.8 * up, 5.4 * s_)
    T = (-1.4, 9.4 + 6.0 * up, 7.8 * s_)
    with m.joint(name, S):
        m.blade("wings", [S, M, T], 1.8, thick=0.3, flat_axis="fwd", profile=(0.8, 1.0, 0.6, 0.0), sharp=True)
        m.feathers("wings", M, [(-2.8, M[1] + 2.6 * up, 7.0 * s_), (-3.0, M[1] + 1.2 * up, 6.6 * s_),
                                (-2.6, M[1] - 0.2, 5.8 * s_)], 0.7, thick=0.3, flat_axis="fwd")
with m.joint("head", (1.6, 9.8, 0), scale=0.93):
    m.ellipsoid("head", HEAD_C, HEAD_R)
    m.paint("cheek", "head", "bib", (5.2, 10.6, 0), (1.8, 1.6, 2.6))
    # down cowlick: a plume of three swept-back down feathers
    m.crest("tuft", "plume", (2.4, 15.0, 0), length=3.6, width=0.8, n=3)
    # open cheeping beak: wide yellow gape
    m.cone("beak", (5.2, 11.8, 0), (8.2, 11.4, 0), 1.2, flat=0.6, flat_axis="side")   # sharp wedge beak
    m.mouth([(6.8, 11.4, 0.6), (5.8, 11.2, 1.4)], "beak:0", mirror=True)
    m.eye(m.on(HEAD_C, HEAD_R, 34, 6), h=4, style="bead", mirror=True)

# pose: head cocked up mid-cheep, wings flapping
d.front3d(m, height=39, plan="bird", turns={"head": (4, 6, -10)})   # turns add to the bird preset: head cocked mid-cheep
d.back3d(m, plan="bird")

if __name__ == "__main__":
    print(d.save(os.path.join(HERE, "sarangling")))
