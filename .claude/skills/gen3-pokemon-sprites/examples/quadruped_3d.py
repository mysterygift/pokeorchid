#!/usr/bin/env python3
"""3D worked example: basic quadruped (first of a 2-stage line). Copy this, not the 2D one.

    .venv/bin/python .claude/skills/gen3-pokemon-sprites/examples/quadruped_3d.py OUTDIR

Creature space: +x forward, +y up, +z the creature's LEFT; ground at y = 0. Paired parts are
defined once on the left (z > 0) with mirror=True. The Gen 3 cameras do the 3/4 front and the
rear back view; you never draw perspective by hand.
Proportions (basic): body length 16, head diameter ~11 (about 0.7 x body), legs short.
"""
import os
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "scripts"))
from spritekit import Design  # noqa: E402
from model3d import Model  # noqa: E402

d = Design("Examplup")
d.ramp("fur", "#d09858")
d.ramp("cream", "#f8e8b8", n=3, outline=False)
d.ramp("dark", "#684838", n=3, outline=False)
d.shiny_ramp("fur", "#8890c8")
d.refs = ["eevee", "vulpix", "growlithe"]
d.footprint = "paw"
d.meta = {"category": "Example", "types": ["NORMAL"], "chain": 2, "stage": 0,
          "stats": {"hp": 50, "atk": 55, "def": 45, "spa": 35, "spd": 45, "spe": 65},
          "abilities": ["RUN_AWAY", "NONE", "PICKUP"], "catchRate": 190, "expYield": 59,
          "growthRate": "MEDIUM_FAST", "eggGroups": ["FIELD", "FIELD"], "height": 4, "weight": 70,
          "dex": "An example for the sprite skill.\nCopy its build, not its looks.",
          "evolves": {"to": "Examplor", "level": 20}}

m = Model()
# parts: same-part prims merge smoothly; different parts get Gen 3 overlap lines
m.part("tail", "fur")
m.part("legs", "fur")
m.part("body", "fur")
m.part("head", "fur")
m.part("ears", "fur")

HEAD_C, HEAD_R = (8.5, 16.5, 0), (5.0, 4.6, 5.0)

m.ellipsoid("body", (0, 8.5, 0), (8, 5.0, 4.6))                    # barrel
m.ellipsoid("body", (5, 9.8, 0), (4.3, 4.7, 4.4))                  # chest, merges with barrel
m.paint("belly", "body", "cream", (6.5, 6.5, 0), (4.5, 4.0, 3.4))
m.tufts("body", (5, 9.8, 0), (4.3, 4.7, 4.4), az=(-50, 50), el=(-35, 5), n=4, length=1.8,
        width=1.0, sweep=(0.2, -0.9))                               # chest ruff
m.texture("body", "fur", size=2.6, density=0.45)
# four posable legs (joints leg_fl / leg_fr / leg_hl / leg_hr) so poses can move them
# thin, straight-jointed legs (vanilla: ~6-9% of sprite height wide), zigzag hind legs, small
# flat-soled paws. Thigh radius ~0.1 x body length (16) = 1.6.
m.legs4("legs", front_x=5, hind_x=-5.5, z=2.8, top_y=7.5, radii=(1.6, 0.95, 0.75), foot_kind="paw")
# tail preset in its own joint so poses can raise it
with m.joint("tail", (-7, 10, 0)):
    m.tail("tail", "fluffy", (-7, 10, 0), length=12, width=2.6, lift=55)
    m.paint("tailtip", "tail", "cream", (-12.5, 21.5, 0), (3.6, 3.6, 5))
# head and ears turn as one joint (pivot = the neck)
with m.joint("head", (6.5, 12.5, 0)):
    m.ellipsoid("head", HEAD_C, HEAD_R)
    m.box("head", (11.8, 14.8, 0), (2.8, 1.9, 2.1), bevel=0.78)    # angular muzzle: flat front
    m.cut("head", (8.5, 12.6, 0), (0.25, -1, 0))                    # flat jaw line under the head
    m.paint("muzzle", "head", "cream", (13.0, 14.6, 0), (2.7, 2.4, 2.8))
    m.tufts("head", HEAD_C, HEAD_R, az=(70, 110), el=(-25, 10), n=3, length=1.8, width=1.0,
            mirror=True)                                            # cheek fluff
    m.cone("ears", (7.5, 19.5, 2.4), (6.0, 26, 4.6), 2.4, mirror=True, flat=0.6)
    m.paint("earin", "ears", "dark", (8.4, 23.0, 3.4), (1.0, 3.0, 1.6), mirror=True)
    m.eye(m.on(HEAD_C, HEAD_R, 33, 6), h=5, style="bead", mirror=True)
    m.dot((14.7, 15.4, 0))
    m.mouth([(13.8, 13.6, 1.1), (14.2, 13.3, 0), (13.8, 13.6, -1.1)], "dark:0")
    m.whiskers("dark:1", (13.2, 14.6, 1.6), n=2, length=3.0)

d.front3d(m, height=40, plan="quadruped", pose="paw_up")   # 2-stage basic: vanilla median 39 px
d.back3d(m, plan="quadruped")

if __name__ == "__main__":
    print(d.save(sys.argv[1] if len(sys.argv) > 1 else "/tmp/examplup3d"))
