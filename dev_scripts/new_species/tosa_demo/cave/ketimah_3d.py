#!/usr/bin/env python3
"""Ketimah, 3D rebuild (replaces the 2D ketimah.py art; species data imported unchanged).

Pale cave crab: low, wide carapace on six mirrored legs, goofy eyes on stalks, a small normal
claw on one side and ONE huge claw of dark tin ore on the other, bright tin crystals bursting
from it. plan="quadruped" (yaw eased to 44 so the wide shell and both stalks show), single
stage: front ~50 px. Eyes: `pupil` (white eye, small pupil) on the stalk balls.

    .venv/bin/python dev_scripts/new_species/tosa_demo/cave/ketimah_3d.py
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.abspath(os.path.join(HERE, *[".."] * 4))
sys.path.insert(0, os.path.join(REPO, ".claude/skills/gen3-pokemon-sprites/scripts"))
sys.path.insert(0, HERE)
from spritekit import Design  # noqa: E402
from model3d import Model  # noqa: E402
import ketimah as old  # noqa: E402  (2D design: only its meta/refs are reused)

d = Design("Ketimah")
d.ramp("shell", "#d4b0c0")                                        # pale lilac-pink cave crab
d.ramp("ore", "#6c6878")                                          # dark cassiterite ore
d.ramp("tin", tones=["#8890a8", "#c0c8d8", "#e8f0f8"], has_outline=False)   # bright tin crystals
d.shiny_ramp("shell", "#a8c8e8")                                  # shiny: ice-blue crab,
d.shiny_ramp("ore", "#7a6048")                                    # bronze-brown claw,
d.shiny_ramp("tin", tones=["#c09840", "#e8c870", "#f8f0b8"])      # gold crystals
d.refs = ["krabby", "kingler", "corphish", "anorith"]
d.footprint = old.d.footprint
d.meta = dict(old.d.meta)

BIG = -1      # the ore claw is on the creature's right (-z): the near side in the front view

m = Model()
m.part("legs", "shell", cover=0.3)
for p, r in (("smallclaw", "shell"), ("body", "shell"), ("stalks", "shell"), ("eyeballs", "shell"),
             ("arm", "shell"), ("claw", "ore"), ("pincer_top", "ore"), ("pincer_bot", "ore"),
             ("teeth", "tin"), ("tin", "tin")):
    m.part(p, r)

# carapace: wide (long along z), sliced flat on top, front and belly so it reads as a hard
# shell, not a ball; rim spines, segment plates, paler face front
BODY_C, BODY_R = (0, 5.8, 0), (5.0, 3.3, 6.2)
m.ellipsoid("body", BODY_C, BODY_R)
m.cut("body", (0, 8.4, 0), (0, 1, 0))            # flat-topped carapace
m.cut("body", (0, 3.6, 0), (0, -1, 0))           # flat belly
m.cut("body", (4.3, 0, 0), (1, 0, 0))            # flat face plate
m.cut("body", (0, 0, 5.4), (0, 0, 1), mirror=True)   # squared-off flanks
for zz in (-4.2, -2.1, 0.0, 2.1, 4.2):
    m.cone("body", (3.6, 7.6, zz), (5.6, 8.6, zz * 1.1), 0.75, flat=0.5)
m.texture("body", "plates", size=3.0)
m.paint("face", "body", "shell", (4.8, 5.4, 0), (1.4, 1.8, 3.4), light=1)
m.mouth([(4.35, 5.0, 1.6), (4.35, 4.4, 0.0), (4.35, 5.0, -1.6)], "black")
# six thin angular legs: straight segments, each knee arching UP and out like a real crab's,
# the shin dropping almost vertically to a pointed tip
for k, (hx, fx, kx) in enumerate(((2.0, 4.8, 0.8), (-0.4, 0.0, 0.0), (-2.4, -3.2, -0.6))):
    for side in (1, -1):
        m.leg("legs", "leg_%d%s" % (k, "l" if side > 0 else "r"), (hx, 5.2, 4.8 * side),
              (fx, 0.0, (8.4 - 0.4 * (k == 2)) * side), radii=(0.75, 0.5, 0.12), knee=(kx, 2.4, 1.6 * side))
# eye stalks: the stalks and eyes turn together towards the viewer like a head
with m.joint("head", (3.2, 8.0, 0)):
    for zz in (1.7, -1.7):
        m.tube("stalks", [(3.2, 8.0, zz), (3.6, 10.6, zz * 1.1), (3.8, 12.2, zz * 1.2)], [0.7, 0.5, 0.45],
               sharp=True)
        c, r = (4.0, 13.2, zz * 1.25), (1.4, 1.5, 1.3)
        m.ellipsoid("eyeballs", c, r)
        m.eye(m.on(c, r, 28 if zz > 0 else -28, -4), h=3, style="pupil")
# small ordinary claw on the creature's left, held low and forward: a boxy palm, two flat blades
s = -BIG
m.tube("smallclaw", [(2.4, 6.0, 5.0 * s), (4.0, 6.2, 6.6 * s), (5.4, 6.8, 7.0 * s)], [0.85, 0.75, 0.7],
       sharp=True)
m.box("smallclaw", (6.4, 7.2, 7.0 * s), (1.6, 1.2, 1.0), rot=(0, 10, 0), bevel=0.7)
m.cone("smallclaw", (7.4, 7.8, 7.0 * s), (9.0, 8.6, 7.0 * s), 0.6, flat=0.5)
m.cone("smallclaw", (7.6, 6.8, 7.0 * s), (9.0, 6.6, 7.0 * s), 0.5, flat=0.5)
# the signature: a huge claw of tin ore BRANDISHED high overhead, pincer gaping forward
with m.joint("bigclaw", (2.6, 5.6, 4.8 * BIG)):
    W = 7.4                                                       # held out wide of the eye stalks
    m.tube("arm", [(2.6, 5.6, 4.8 * BIG), (4.0, 8.6, 6.6 * BIG), (4.8, 11.0, W * BIG)], [1.0, 0.9, 0.9],
           sharp=True)
    # palm: a bevelled block of ore, not a balloon
    m.box("claw", (5.6, 13.6, W * BIG), (2.4, 2.6, 1.9), rot=(0, 35, -15), bevel=0.72)
    m.texture("claw", "cracks", size=1.6, density=0.6)
    # pincer halves: straight segments, each sliced flat along its biting edge
    m.tube("pincer_top", [(7.0, 16.0, W * BIG), (9.8, 18.4, W * BIG), (12.6, 17.2, W * BIG)], [1.4, 1.0, 0.15],
           sharp=True)
    m.cut("pincer_top", (9.8, 16.9, 0), (0.3, -1, 0))
    m.tube("pincer_bot", [(7.8, 12.0, W * BIG), (10.8, 11.8, W * BIG), (12.8, 13.2, W * BIG)], [1.25, 0.85, 0.15],
           sharp=True)
    m.cut("pincer_bot", (10.6, 12.5, 0), (-0.4, 1, 0))
    # tin teeth along both biting edges
    for b, t in (((8.8, 16.6), (9.1, 15.5)), ((10.6, 17.2), (11.0, 16.1)),
                 ((9.2, 12.4), (9.4, 13.4)), ((10.8, 12.6), (11.1, 13.6))):
        m.cone("teeth", (b[0], b[1], W * BIG), (t[0], t[1], W * BIG), 0.4, flat=0.5)
    # bright tin crystals bursting up and out of the back of the claw, angled towards the camera
    for base, tip, r in (((4.8, 15.8, (W - 0.4) * BIG), (3.4, 20.6, (W - 1.6) * BIG), 1.35),
                         ((3.6, 14.0, (W - 0.8) * BIG), (0.6, 17.2, (W - 2.2) * BIG), 1.1),
                         ((4.4, 12.0, (W - 1.6) * BIG), (1.8, 12.6, (W - 4.0) * BIG), 0.95),
                         ((6.2, 16.0, (W - 1.2) * BIG), (6.4, 19.4, (W - 3.2) * BIG), 0.9),
                         ((3.6, 15.0, (W + 0.6) * BIG), (2.0, 17.6, (W + 2.0) * BIG), 0.8)):
        m.cone("tin", base, tip, r, flat=0.6)

# pose: crab rearing its ore claw, eye stalks cocked
d.front3d(m, height=50, plan="quadruped", yaw=44, turns={"head": (0, 6, -10)})   # turns add to the quadruped preset
d.back3d(m, plan="quadruped")

if __name__ == "__main__":
    print(d.save(os.path.join(HERE, "ketimah")))
