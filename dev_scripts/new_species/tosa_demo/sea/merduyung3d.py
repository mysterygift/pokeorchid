#!/usr/bin/env python3
"""Merduyung, 3D rebuild (replaces the 2D drawing in merduyung.py; species data reused unchanged).

    .venv/bin/python dev_scripts/new_species/tosa_demo/sea/merduyung3d.py

Grown dugong as the sailors' "duyung" mermaid, plan="swimmer": the chest rears up out of the
water, the long tail lies back and curls up into a big crescent fluke, the flippers are lifted
like arms, and Moolaut's crown sprig has grown into long seagrass hair streaming down its back.
Final-of-2 proportions: smaller head share than Moolaut. Eyes: `iris` with a seagrass-green iris.
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.abspath(os.path.join(HERE, "..", "..", "..", ".."))
sys.path.insert(0, os.path.join(REPO, ".claude", "skills", "gen3-pokemon-sprites", "scripts"))
sys.path.insert(0, HERE)
from spritekit import Design  # noqa: E402
from model3d import Model  # noqa: E402
import merduyung as old  # noqa: E402  (species data only: d.meta kept exactly)

d = Design("Merduyung")
d.ramp("skin", "#a898c0")                       # Moolaut's hide
d.ramp("cream", "#f0e0c8", n=3, outline=False)
d.ramp("grass", "#50b070", n=3)                 # seagrass hair, a touch more sea-green; also the iris
d.color("pink", "#f090a8")
d.shiny_ramp("skin", "#80b8c8")
d.shiny_ramp("grass", "#d86070")
d.refs = ["dewgong", "sealeo", "walrein", "lapras"]
d.footprint = "none"
d.meta = dict(old.d.meta)

m = Model()
m.part("fluke", "skin")
m.part("body", "skin")
m.part("flip", "skin")
m.part("flipfar", "skin")
m.part("hairA", "grass")
m.part("hairB", "grass")
m.part("hairC", "grass")
m.part("head", "skin")
m.part("snout", "cream")
m.part("lock", "grass")

# chest reared up and leaning forward; one tapering tube runs from the thick chest down and back,
# thinning into the tail stock
m.ellipsoid("body", (2.2, 10.8, 0), (4.6, 7.4, 4.6), rot=(0, -14, 0))
m.tube("body", [(2.0, 9.0, 0), (-1.6, 5.4, 0), (-6.0, 4.2, 0), (-10.0, 4.4, 0), (-12.2, 6.6, 0)],
       [5.0, 5.2, 3.9, 2.6, 1.7])
m.paint("belly", "body", "cream", (5.6, 9.0, 0), (3.0, 8.5, 3.8), rot=(0, -14, 0))
m.texture("body", "spots", size=2.4, density=0.3)
# fluke in its own joint, flicked up by the pose
with m.joint("tail", (-12.2, 6.6, 0)):
    # tail stock rising, then two flat lobes ending in sharp points (like Dewgong's fluke)
    m.tube("fluke", [(-12.2, 6.6, 0), (-12.8, 9.6, 0), (-12.6, 11.8, 0)], [1.7, 1.2, 0.9])
    for zs in (1, -1):
        m.blade("fluke", [(-12.6, 11.8, 0), (-13.2, 13.4, zs * 1.8), (-13.0, 15.8, zs * 3.6)], 1.7,
                thick=0.3, flat_axis="up", profile=(0.8, 1.0, 0.0), sharp=True)
# flippers as thin blades: the near one raised in a wave, the far one reaching forward
m.blade("flip", [(4.4, 11.4, 4.2), (7.2, 13.4, 5.2), (9.0, 16.6, 5.4)], 1.7, thick=0.3, profile=(0.7, 1.0, 0.5, 0.0), sharp=True)
m.blade("flipfar", [(4.4, 9.6, -4.0), (7.4, 8.6, -5.2), (10.2, 7.8, -5.6)], 1.6, thick=0.3, profile=(0.7, 1.0, 0.5, 0.0), sharp=True)

# seagrass hair: separate ribbons (separate parts, so Gen 3 lines split them) stream back from the
# crown and fall over the shoulders and down the back, each ending in a tapered tip
m.tube("hairA", [(4.2, 22.4, 0), (1.2, 23.6, 0), (-2.2, 21.8, 0.2), (-4.0, 17.4, 0.4), (-5.0, 12.8, 0.4), (-7.6, 10.2, 0.4)],
       [1.15, 1.25, 1.2, 1.05, 0.8, 0.3], flat=0.45)
m.tube("hairB", [(4.2, 22.0, 1.6), (1.4, 22.4, 3.2), (-0.8, 19.6, 4.4), (-1.6, 15.2, 5.0), (-1.0, 11.6, 5.4)],
       [1.1, 1.2, 1.1, 0.85, 0.3], flat=0.45, mirror=True)
m.tube("hairC", [(4.0, 22.6, 0.9), (0.6, 24.6, 1.6), (-3.6, 24.2, 2.2), (-6.6, 20.6, 2.6), (-8.0, 16.4, 2.8)],
       [1.0, 1.15, 1.1, 0.85, 0.3], flat=0.45, mirror=True)

HEAD_C, HEAD_R = (5.6, 19.8, 0), (3.0, 2.85, 2.95)
with m.joint("head", (3.8, 16.6, 0)):
    m.ellipsoid("head", HEAD_C, HEAD_R)
    m.ellipsoid("snout", (8.2, 18.5, 0), (1.8, 1.8, 1.9), rot=(0, -25, 0))      # snout disc
    m.cut("snout", (9.4, 18.2, 0), (0.91, -0.42, 0))                          # flat, down-facing front
    # Moolaut's forward-flicking blade survives as a lock over the brow
    m.tube("lock", [(5.8, 22.2, -0.3), (7.0, 24.0, -0.5), (8.8, 24.4, -0.5)], [0.9, 0.8, 0.35], squash=(0.5, 1.0))
    m.eye(m.on(HEAD_C, HEAD_R, 34, 10), h=3, style="iris", iris="grass", mirror=True)
    m.dot((9.7, 19.0, 0.7), "skin:0", mirror=True)                          # nostrils
    m.mouth([(9.0, 17.0, 1.0), (9.4, 16.8, 0), (9.0, 17.0, -1.0)], "skin:0")
    m.dot(m.on(HEAD_C, HEAD_R, 55, -10), "pink", mirror=True)                # blush
    m.whiskers("skin:1", (9.2, 17.6, 1.4), n=2, length=1.6, spread=24)         # snout bristles

d.elevation = 6
d.front3d(m, height=52, plan="swimmer", turns={"tail": (0, 20, 0), "head": (8, 0, 0)})        # 2-stage final: vanilla median 54 px
d.back3d(m, plan="swimmer", back_ratio=1.1)

if __name__ == "__main__":
    out = sys.argv[1] if len(sys.argv) > 1 else os.path.join(HERE, "merduyung")
    print(d.save(out))
