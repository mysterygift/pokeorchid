#!/usr/bin/env python3
"""Spikeshell (ref 07): conversion of the owner's concept sprite to a Gen 3 front + back pair.

A grey spiked shell creature facing left: a wide rounded lower shell carrying the face (stern
lidded eyes, a long seam of a mouth with two pairs of pale fangs), a smaller domed upper shell
pocked with dark holes, a crown of spikes on top, horn spikes at the sides and a tail spike.
Model units are roughly the reference's pixels.

    .venv/bin/python dev_scripts/new_species/ref_batch1/spikeshell_3d.py
"""
import math
import os
import sys

HERE = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
REPO = os.path.abspath(os.path.join(HERE, *[".."] * 3))
sys.path.insert(0, os.path.join(REPO, ".claude/skills/gen3-pokemon-sprites/scripts"))
from spritekit import Design  # noqa: E402
from model3d import Model  # noqa: E402

d = Design("Spikeshell")
d.ramp("shell", tones=["#52525a", "#8b9494", "#b4bdbd", "#deded5", "#f7f7f7"])   # ref greys
d.ramp("hole", tones=["#262a38", "#363f52"])                                     # dark holes
d.ramp("fang", tones=["#616356", "#afaf9a", "#deded5"])                          # pale fangs
d.shiny_ramp("shell", tones=["#5a4a52", "#94808b", "#bda8b4", "#ded0d5", "#f7f0f2"])
d.shiny_ramp("hole", tones=["#38262a", "#52363f"])
d.shiny_ramp("fang", tones=["#635c48", "#c8b880", "#ece0b0"])
d.meta = {"name": "Spikeshell", "refs": ["cloyster", "shellder", "forretress", "lairon"]}
d.refs = ["cloyster", "shellder", "forretress", "lairon"]

m = Model()
m.part("spikes", "shell")
m.part("dome", "shell")
m.part("body", "shell")
m.part("fangs", "fang")

# lower shell: wide and rounded, flat-ish underneath; it carries the face
C1, R1 = (0.0, 13.0, 0), (18.5, 13.0, 16.5)
m.ellipsoid("body", C1, R1, cuts=[((0, 0.6, 0), (0, -1, 0))])
# upper shell: a smaller dome set back on top, its base hidden in the lower shell
C2, R2 = (-3.0, 25.0, 0), (14.5, 11.0, 14.0)
m.ellipsoid("dome", C2, R2, cuts=[((0, 21.0, 0), (0, -1, 0))])
# holes pocking the dome
for az, el, r in ((35, 25, 1.9), (70, 15, 1.7), (95, 40, 1.5), (55, 55, 1.4), (125, 25, 1.5),
                  (10, 45, 1.3), (-30, 30, 1.4), (160, 45, 1.5), (200, 25, 1.6), (-120, 35, 1.5)):
    m.paint("holes", "dome", "hole", m.on(C2, R2, az, el), (r * 1.3, r * 1.1, r * 1.3))
# spikes, placed from the reference in screen terms: s = sideways offset seen from the front
# camera (yaw Y), on the plane through the centre facing the camera; y = height
Y = 33.0
SX, SZ = -math.sin(math.radians(Y)), math.cos(math.radians(Y))


def P(s_, y, depth=0.0):
    """Model point at screen offset s_, height y, pushed `depth` towards the camera."""
    fx, fz = math.cos(math.radians(Y)), math.sin(math.radians(Y))
    return (s_ * SX + depth * fx, y, s_ * SZ + depth * fz)


for b, t, r in (((6, 33), (8, 49), 3.0),            # the big crown spike
                ((0, 33), (1, 44.5), 2.4),          # crown, front
                ((11, 32), (13.5, 42.5), 2.2),      # crown, back
                ((12, 29), (19.5, 36), 2.2),        # back horn, up
                ((14, 25), (21, 28), 2.0),          # back horn, out
                ((-8, 29), (-13, 37), 2.2)):        # front horn, up and forward
    m.cone("spikes", P(*b), P(*t), r, flat=0.55)
# the lower shell's side spikes and the tail spike, down at the back
m.cone("spikes", P(-14, 18), P(-23, 18.5), 1.9, flat=0.55)
m.cone("spikes", P(14, 18), P(23, 17.5), 1.9, flat=0.55)
m.cone("spikes", P(13, 7), P(22, 2.0), 1.8, flat=0.55)
# the same spikes seen from behind: a mirrored pair on the far side so the back is spiky too
m.cone("spikes", P(-6, 30, -6), P(-10, 40, -8), 2.2, flat=0.55)
m.cone("spikes", P(16, 22, -8), P(22, 26, -12), 1.9, flat=0.55)

# face on the front of the lower shell: stern lidded eyes, the long mouth seam, two fang pairs
m.eye(m.on(C1, R1, 37, 33), h=4, style="lidded", mirror=True)
m.mouth([m.on(C1, R1, a, 12) for a in (-62, -45, -25, -5, 15, 35, 55, 75, 95)], "black")
for az in (-46, -30, 28, 44):
    top = m.on(C1, R1, az, 12, sink=0.2)
    nx, nz = math.cos(math.radians(az)), math.sin(math.radians(az))
    m.cone("fangs", top, (top[0] + 2.6 * nx, top[1] - 3.6, top[2] + 2.6 * nz), 1.4, flat=0.6)

d.front3d(m, height=62, plan="floater", yaw=Y)
d.back3d(m, plan="floater")

if __name__ == "__main__":
    print(d.save(os.path.join(HERE, "_tools", "dbg")))
