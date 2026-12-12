#!/usr/bin/env python3
"""05 giraffe: Gen 3 conversion of the owner concept refs/05_giraffe.png.

Girafarig-like two-tone giraffe in a 3/4 view facing left: yellow front half with dark spots,
dark brown back half with yellow spots, a pink spiky mane down the neck and back, a white face
mask, ossicones tipped with white-lilac knobs, thin angular legs with navy hooves, and a second
dark head on the tail rising behind, facing right.

    .venv/bin/python dev_scripts/new_species/ref_batch1/giraffe_3d.py
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.abspath(os.path.join(HERE, *[".."] * 3))
sys.path.insert(0, os.path.join(REPO, ".claude/skills/gen3-pokemon-sprites/scripts"))
from spritekit import Design  # noqa: E402
from model3d import Model  # noqa: E402

d = Design("Giraffe")
d.ramp("fur", tones=["#8a5434", "#c5a439", "#eede52", "#f8f098"], has_outline=True)     # yellow
d.ramp("dark", tones=["#4a3939", "#625252", "#947b6a"], has_outline=True)                # brown half
d.ramp("pale", tones=["#414a73", "#7d8aa2", "#acb4d5", "#fcfcfc"], has_outline=True)     # mask, knobs, hooves
d.ramp("mane", tones=["#9c395a", "#cd6a94"], has_outline=False)
d.shiny_ramp("fur", tones=["#8a6834", "#c5b479", "#eee6b2", "#faf6d8"])
d.shiny_ramp("mane", tones=["#3c6aa0", "#6a9ccd"])
d.refs = ["girafarig", "stantler", "ponyta"]
d.footprint = "hoof"
d.meta = {"name": "Giraffe", "refs": d.refs}

m = Model()
for p, r in (("tail", "dark"), ("tailhead", "dark"), ("hind", "dark"), ("legs", "fur"),
             ("hooves", "pale"), ("body", "fur"), ("mane", "mane"), ("neck", "fur"),
             ("ears", "fur"), ("head", "fur"), ("horns", "fur"), ("knobs", "pale")):
    m.part(p, r)

HEAD_C, HEAD_R = (19.0, 55.5, 0), (7.4, 7.0, 6.8)
TAIL_C, TAIL_R = (-24.5, 53.0, 0), (7.0, 6.4, 5.8)

# body: deep barrel; the back half is dark with yellow spots, the front yellow with dark spots
m.ellipsoid("body", (-3.0, 31.0, 0), (18.0, 9.0, 7.6))
m.ellipsoid("body", (11.5, 32.0, 0), (7.5, 9.0, 7.6))
m.cut("body", (0, 23.0, 0), (0, -1, 0))                                # flat belly line
m.paint("rear", "body", "dark", (-17.0, 32.0, 0), (13.5, 16.0, 12.0))
for c, r in (((5.0, 33.0, 7.0), (2.4, 2.4, 1.6)), ((-0.5, 29.0, 7.4), (2.2, 2.2, 1.6)),
             ((10.5, 27.5, 6.0), (1.6, 1.6, 1.6))):
    m.paint("spot", "body", "dark", c, r, mirror=True)
for c, r in (((-7.5, 35.0, 6.6), (2.2, 2.4, 1.6)), ((-12.0, 29.0, 6.8), (2.4, 2.4, 1.6)),
             ((-7.0, 27.0, 7.2), (1.6, 1.6, 1.6))):
    m.paint("yspot", "body", "fur", c, r, mirror=True)

# thin angular legs: yellow in front, dark behind, navy hooves (Girafarig / Stantler thin)
for nm, x, z in (("leg_fl", 14.5, 5.0), ("leg_fr", 4.5, -5.0)):
    m.leg("legs", nm, (x, 26.0, z), (x + 0.6, 0.8, z * 1.05), radii=(2.2, 1.7, 1.5), knee=-0.3,
          foot_kind="hoof", foot_part="hooves")
for nm, x, z in (("leg_hl", -10.5, 5.0), ("leg_hr", -20.0, -5.0)):
    m.leg("hind", nm, (x, 26.0, z), (x + 0.4, 0.8, z * 1.05), radii=(2.5, 1.7, 1.5), knee=1.2,
          hock=-1.4, foot_kind="hoof", foot_part="hooves")

# pink spiky mane down the back
for x, y in ((1.0, 40.0), (-5.0, 40.2), (-11.0, 40.0)):
    m.cone("mane", (x, y - 1.4, 0), (x - 3.4, y + 4.2, 0), 2.0, flat=0.45)

# the tail is a second dark head on a thick stalk, rising behind and facing right (back)
with m.joint("tail", (-18.0, 36.0, 0)):
    m.tube("tail", [(-18.0, 36.0, 0), (-21.0, 42.0, 0), (-23.0, 48.0, 0)], [4.4, 4.0, 4.0])
    with m.joint("tailhead", (-23.0, 48.0, 0), scale=1.3):
        m.ellipsoid("tailhead", TAIL_C, TAIL_R)
        m.box("tailhead", (-28.6, 51.5, 0), (2.8, 3.0, 3.4), bevel=0.8)   # snout pointing back
        m.cut("tailhead", (-24.0, 48.6, 0), (-0.2, -1, 0))
        m.paint("tmouth", "tailhead", "pale", (-30.8, 49.8, 0), (1.2, 0.6, 3.6))   # teeth line
        # its pink mane runs up the front of the stalk and the back of its skull (facing us)
        for x, y in ((-17.5, 43.0), (-18.6, 47.5), (-19.2, 52.0), (-20.2, 56.0)):
            m.cone("mane", (x, y, 0), (x + 4.0, y + 2.2, 0), 1.8, flat=0.45)
        m.tube("horns", [(-23.5, 59.0, 0), (-23.3, 61.6, 0)], [1.0, 0.9])
        m.ellipsoid("knobs", (-23.3, 62.9, 0), (2.0, 2.0, 2.0))
        m.eye(m.on(TAIL_C, TAIL_R, 150, 14), h=3, style="gem", iris="pale")

with m.joint("neck", (9.0, 37.0, 0)):
    m.tube("neck", [(9.0, 37.0, 0), (12.5, 43.0, 0), (16.0, 49.0, 0)], [5.0, 4.0, 3.6])
    m.paint("spot", "neck", "dark", (12.5, 43.5, 3.6), (1.6, 1.6, 1.6), mirror=True)
    for x, y in ((6.0, 43.0), (9.0, 47.0), (12.0, 51.5)):
        m.cone("mane", (x, y - 1.0, 0), (x - 4.2, y + 2.0, 0), 2.0, flat=0.45)
    with m.joint("head", (16.0, 49.0, 0), scale=1.4):
        m.ellipsoid("head", HEAD_C, HEAD_R)
        m.box("head", (24.0, 52.5, 0), (3.6, 3.2, 3.8), bevel=0.8)      # blocky muzzle
        m.cut("head", (19.0, 49.6, 0), (0.2, -1, 0))                     # flat jaw
        m.paint("mask", "head", "pale", (24.0, 58.5, -1.5), (5.0, 4.4, 3.4), light=1)
        m.paint("nose", "head", "mane", (27.2, 51.2, 0), (1.8, 2.4, 4.2))
        # ears out sideways, ossicones with white knobs
        m.cone("ears", (18.0, 58.0, 5.4), (16.5, 59.0, 11.0), 1.9, mirror=True, flat=0.5)
        m.tube("horns", [(18.0, 61.5, 2.6), (17.6, 64.6, 3.0)], [1.0, 0.9], mirror=True)
        m.ellipsoid("knobs", (17.6, 66.0, 3.0), (2.0, 2.0, 2.0), mirror=True)
        m.eye(m.on(HEAD_C, HEAD_R, 46, 6), h=3, style="bead")   # one eye shows, as in the reference

d.front3d(m, height=55, plan="quadruped", yaw=74, turns={"head": 20, "tail": (-20, 0, 0), "leg_fl": (0, 6, 0), "leg_hr": (0, -4, 0)})   # ref 69 px x 0.8
d.back3d(m, plan="quadruped")

if __name__ == "__main__":
    print(d.save(os.path.join(HERE, "giraffe")))
