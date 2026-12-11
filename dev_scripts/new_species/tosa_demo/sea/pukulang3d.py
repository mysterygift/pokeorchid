#!/usr/bin/env python3
"""Pukulang, 3D rebuild (replaces the 2D drawing in pukulang.py; species data reused unchanged).

    .venv/bin/python dev_scripts/new_species/tosa_demo/sea/pukulang3d.py

Peacock mantis shrimp boxer, plan="quadruped" (stands on its walking legs, front raised).
Segmented body = one ellipsoid per segment in separate parts (so every plate gets its overlap
line), blue tail fan with red eyespots on the ground behind, six stubby red walking legs,
raptorial arms as tubes ending in the signature oversized red club fists held up in a guard,
stalked eyes (small spheres on short tubes) with `bead` pupils, blue paddle antennal scales and
two feelers. Single-stage proportions: small head share (0.16-0.24).
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.abspath(os.path.join(HERE, "..", "..", "..", ".."))
sys.path.insert(0, os.path.join(REPO, ".claude", "skills", "gen3-pokemon-sprites", "scripts"))
sys.path.insert(0, HERE)
from spritekit import Design  # noqa: E402
from model3d import Model  # noqa: E402
import pukulang as old  # noqa: E402  (species data only: d.meta kept exactly)

d = Design("Pukulang")
d.ramp("shell", tones=["#185c40", "#208058", "#40a878", "#58c890", "#70e8a0"], has_outline=True)
d.ramp("club", "#e85838", n=3)
d.ramp("blue", "#5878e0", n=3, outline=False)
# eyeballs: 2 tones, the light one is the shared white, so this costs one palette slot
d.ramp("eyeb", tones=["#c0c8a8", "#f8f8f8"], has_outline=False)
d.shiny_ramp("shell", tones=["#684010", "#a07020", "#d0a040", "#e8c060", "#f8e088"])  # green -> gold
d.shiny_ramp("blue", "#c058c8", outline=False)                                        # blue -> magenta
d.refs = ["kingler", "crawdaunt", "armaldo", "kabutops"]
d.footprint = "claw"
d.meta = dict(old.d.meta)

m = Model()
for i in range(6):
    m.part("seg%d" % i, "shell")
m.part("fan", "blue")
m.part("legs", "shell")
m.part("arms", "shell")
m.part("clubs", "club")
m.part("scales", "blue")
m.part("head", "shell")
m.part("stalks", "shell")
m.part("eyes", "eyeb")

# segmented body, front reared up (boxer stance), tail end low; the fan flares up behind
SEG = [  # centre, radii (length, height, width), pitch
    ((4.2, 11.0, 0), (2.4, 3.4, 3.2), 60),
    ((2.8, 8.4, 0), (2.5, 3.4, 3.4), 45),
    ((1.0, 6.2, 0), (2.5, 3.3, 3.4), 28),
    ((-1.2, 4.6, 0), (2.4, 3.0, 3.2), 14),
    ((-3.4, 3.6, 0), (2.2, 2.6, 2.8), 4),
]
for i, (c, r, p) in enumerate(SEG):
    m.box("seg%d" % i, c, r, rot=(0, p, 0), bevel=0.75)          # bevelled plates: flat faces, hard edges
# tail fan (uropods) in its own joint, fanned up behind; red eyespots
with m.joint("tail", (-4.8, 4.2, 0)):
    m.tail("fan", "fan", (-4.8, 4.2, 0), length=5.0, width=1.8, lift=50)
m.paint("spot", "fan", "club", (-8.2, 7.6, 1.6), (1.0, 1.0, 1.2), mirror=True)
# four thin walking legs (strokes: crustacean legs are spindly next to the clubs)
# thin jointed walking legs: straight segments, knee arching up and out like a crab's
for k, (x, z) in enumerate(((2.2, 2.0), (-1.2, 2.2), (2.2, -2.0), (-1.2, -2.2))):
    zs = 1 if z > 0 else -1
    m.leg("legs", "walk%d" % k, (x, 3.4, z), (x + 1.2, 0.1, z + zs * 1.6), radii=(0.5, 0.38, 0.26),
          knee=(0.4, 1.0, zs * 0.8))
# raptorial arms: the near club cocked back at the shoulder ready to strike, the far one jabbing
m.tube("arms", [(4.4, 10.0, 2.4), (3.4, 11.8, 3.4), (2.8, 13.0, 3.8)], [1.1, 1.0, 0.85])
# clubs: rounded behind, a flat striking face in front and a flat underside (angular, like a hammer)
m.ellipsoid("clubs", (2.8, 14.4, 3.9), (2.3, 2.4, 2.0), rot=(0, -30, 0),
            cuts=[((4.4, 14.4, 3.9), (0.87, 0.5, 0)), ((2.8, 12.6, 3.9), (0, -1, 0))])
m.paint("heel", "clubs", "eyeb", (1.8, 15.6, 4.6), (0.9, 0.9, 1.2))
m.tube("arms", [(4.6, 9.6, -2.2), (7.4, 9.4, -2.8), (9.8, 10.6, -2.8)], [1.0, 0.95, 0.85])
m.ellipsoid("clubs", (11.0, 11.4, -2.8), (2.3, 2.4, 2.0), rot=(0, 20, 0),
            cuts=[((12.7, 11.4, -2.8), (0.94, 0.34, 0)), ((11.0, 9.6, -2.8), (0, -1, 0))])
m.paint("heel", "clubs", "eyeb", (12.0, 12.8, -2.8), (0.9, 0.9, 1.2))

HEAD_C, HEAD_R = (6.0, 15.0, 0), (2.35, 2.15, 2.3)
with m.joint("head", (4.6, 13.0, 0)):
    m.box("head", HEAD_C, HEAD_R, bevel=0.8)                      # blocky carapace head
    m.ellipsoid("head", (7.9, 14.6, 0), (1.3, 1.0, 1.2))          # rostrum / face plate
    # blue paddle antennal scales flaring up and back like ears
    m.ellipsoid("scales", (4.0, 17.6, 2.6), (2.4, 0.5, 1.1), rot=(20, -40, 25), mirror=True)
    # stalked eyes: short tubes up from the brow, an eyeball sphere on each
    m.tube("stalks", [(6.6, 17.0, 1.0), (7.0, 18.2, 1.7)], [0.55, 0.45], mirror=True)
    EYE_C, EYE_R = (7.3, 19.0, 1.9), 1.15
    m.ellipsoid("eyes", EYE_C, EYE_R, mirror=True)
    m.eye(m.on(EYE_C, EYE_R, 12, 4), h=3, style="bead", mirror=True)
    m.texture("head", "plates", size=1.4)
    # feelers: true 1 px lines reaching forward from the face plate into the air
    m.line([(9.2, 14.8, 0.3), (12.2, 16.6, 0.6), (13.6, 19.4, 0.8), (12.8, 22.2, 0.8)], "club:0", mirror=True)
    # a cocky grin under the face plate
    m.mouth([(8.6, 14.0, 1.2), (9.2, 13.6, 0), (8.6, 14.0, -1.2)], "black")
    m.dot((9.1, 13.4, -0.5), "white")                                          # fang

d.front3d(m, height=55, plan="quadruped")      # single stage: vanilla median 53 px
d.back3d(m, plan="quadruped", back_ratio=1.1)

if __name__ == "__main__":
    out = sys.argv[1] if len(sys.argv) > 1 else os.path.join(HERE, "pukulang")
    print(d.save(out))
