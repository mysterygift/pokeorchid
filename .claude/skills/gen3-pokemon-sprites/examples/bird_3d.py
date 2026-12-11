#!/usr/bin/env python3
"""3D worked example: perched bird (Taillow / Pidgey / Natu family of poses).

Teardrop body leaning forward, folded wings as flat ellipsoids along the flanks with a stepped
feather tip (flat 'tail' fan as squashed tube), short legs, beak as a cone. The camera turns the
face towards the viewer: both eyes show, the beak points down-left. For a FLYING pose, spread
the wings (rotate the wing ellipsoids out to roll ~ -70) and set d.elevation = 8-14.
"""
import os
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "scripts"))
from spritekit import Design  # noqa: E402
from model3d import Model  # noqa: E402

d = Design("Examwing")
d.ramp("plume", "#5878c0")
d.ramp("chest", "#f0d8b0", n=3, outline=False)
d.ramp("beak", "#f0b030", n=3, outline=False)
d.shiny_ramp("plume", "#c06878")
d.refs = ["taillow", "pidgey", "natu", "spearow"]
d.footprint = "claw"
d.meta = {"category": "Example", "types": ["NORMAL", "FLYING"], "chain": 3, "stage": 0,
          "stats": {"hp": 40, "atk": 55, "def": 35, "spa": 30, "spd": 35, "spe": 70}}

m = Model()
m.part("tail", "plume")
m.part("legs", "beak", cover=0.3)
m.part("body", "plume")
m.part("wings", "plume", cover=0.3)          # thin parts: lower coverage so tips survive
m.part("head", "plume")
m.part("crest", "plume", cover=0.3)
m.part("beak", "beak")
HEAD_C, HEAD_R = (4.8, 13.6, 0), (3.9, 3.7, 3.8)

# sleek teardrop body, pitched nose-up: thick chest, thin towards the tail (radius per point)
m.tube("body", [(4.0, 9.0, 0), (0.5, 7.0, 0), (-4.0, 6.0, 0), (-7.0, 5.6, 0)], [3.6, 3.7, 2.6, 1.3])
m.paint("chestp", "body", "chest", (3.8, 6.4, 0), (3.2, 3.4, 3.0))
m.texture("body", "feathers", size=2.2, marks=False)
m.texture("wings", "feathers", size=2.0)
# forked swallow tail: two long thin feathers, flat side-to-side
m.feathers("tail", (-6.5, 5.8, 0), [(-15, 3.4, 1.4), (-14, 4.6, -1.4)], 1.1, thick=0.25,
           flat_axis="up")
# folded wing: one flat blade along the flank, then stepped primaries trailing back
m.blade("wings", [(2.0, 8.4, 3.3), (-2.0, 8.0, 3.6), (-6.0, 6.6, 3.2)], 2.6, thick=0.22,
        mirror=True, profile=(0.7, 1.0, 0.6))
m.feathers("wings", (-3.0, 7.4, 3.2), [(-9.5, 6.0, 2.8), (-10.5, 5.0, 2.6), (-9.0, 4.4, 2.6)],
           1.0, thick=0.25, mirror=True)
# thin legs and forward toes: 1 px strokes, crisp at any scale
m.stroke("legs", [(1.2, 4.0, 1.4), (1.4, 0.6, 1.5)], mirror=True)
m.stroke("legs", [(0.6, 0.4, 1.5), (3.0, 0.3, 1.6)], mirror=True)
with m.joint("head", (3.0, 10.5, 0)):
    m.ellipsoid("head", HEAD_C, HEAD_R)
    m.paint("face", "head", "chest", (7.6, 12.6, 0), (2.4, 2.2, 3.0))
    m.cone("beak", (7.9, 13.4, 0), (10.8, 12.8, 0), 1.1)
    m.crest("crest", "plume", (3.8, 16.6, 0), length=5.0, width=0.8, n=2)  # swept-back plume
    m.eye(m.on(HEAD_C, HEAD_R, 40, 10), h=3, style="angry", mirror=True)

d.front3d(m, height=34, plan="bird")
d.back3d(m, plan="bird")

if __name__ == "__main__":
    print(d.save(sys.argv[1] if len(sys.argv) > 1 else "/tmp/examwing"))
