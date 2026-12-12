#!/usr/bin/env python3
"""06 bellcat: conversion of the owner's concept (refs/06_bellcat.png) to a Gen 3 pair.

A navy-black cat sitting nearly face-on, with a cream lower face and chest, big gold eyes, gold
cuffs at the ear bases, a small gold bell on its collar, black whiskers, and a long thin tail
that runs along the ground and curls up to hold a big flattened gold bell (a suzu / lantern)
up beside its head.
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "..", "..", "..", ".claude", "skills", "gen3-pokemon-sprites", "scripts"))
from spritekit import Design  # noqa: E402
from model3d import Model  # noqa: E402

d = Design("Bellcat")
# reference: #201f2c / #2f3146 / #444d62 navy, #d8c4be / #fcf7f5 cream, #834723 / #db8c22 / #eec139 gold
d.ramp("fur", tones=["#201f2c", "#2f3146", "#444d62", "#586480"], has_outline=True)
d.ramp("cream", tones=["#d8c4be", "#fcf7f5"], has_outline=False)
d.ramp("gold", tones=["#834723", "#db8c22", "#eec139", "#f8e088"], has_outline=True)
d.shiny_ramp("fur", tones=["#3a2418", "#5c3828", "#80503a", "#a06c50"])
d.shiny_ramp("cream", tones=["#d8c4be", "#fcf7f5"])
d.shiny_ramp("gold", tones=["#505060", "#9098a8", "#c8d0d8", "#f0f4f8"])
d.refs = ["meowth", "skitty", "espeon", "chimecho"]
d.footprint = "paw"
d.meta = {"name": "Bellcat"}

m = Model()
m.part("tail", "fur", cover=0.35)
m.part("legs", "fur")
m.part("body", "fur")
m.part("collar", "gold")
m.part("bell", "gold", line="none")
m.part("head", "fur")
m.part("ears", "fur")

# ---- sitting body: barrel + chest, haunches out to the sides, straight front legs
m.ellipsoid("body", (-1.5, 6.5, 0), (5.5, 6.8, 6.4))
m.ellipsoid("body", (1.5, 9.5, 0), (4.0, 5.0, 4.8))
m.ellipsoid("body", (-2.6, 4.6, 6.4), (5.4, 4.6, 3.2), mirror=True)       # haunches
m.paint("chest", "body", "cream", (5.0, 7.0, 0), (2.4, 3.2, 2.0), light=1)
m.texture("body", "fur", size=2.4, density=0.35)
m.leg("legs", "leg_fl", (2.6, 9.0, 2.3), (3.4, 0.0, 2.3), radii=(1.45, 1.2, 1.1), foot_kind="paw")
m.leg("legs", "leg_fr", (2.6, 9.0, -2.3), (3.4, 0.0, -2.3), radii=(1.45, 1.2, 1.1), foot_kind="paw")

# collar bell under the chin
m.ellipsoid("collar", (5.0, 12.4, 0), (2.4, 3.0, 3.4))
m.ellipsoid("collar", (4.6, 14.4, 0), (1.8, 0.9, 4.2))                   # rim
m.mouth([(7.1, 11.6, 1.8), (7.3, 11.5, 0), (7.1, 11.6, -1.8)], "gold:0")  # slot

# ---- tail: back of the right haunch, along the ground to the viewer's left, then straight up
with m.joint("tail", (-5, 2, -2)):
    m.tube("tail", [(-5.5, 2.0, -3.0), (-3.5, 1.3, -9.0), (-1.5, 1.3, -15.0), (-0.5, 2.6, -20.5),
                    (0, 6.0, -27.5), (0, 12.0, -29.2), (0, 18.5, -29.5), (0, 25.0, -29.5)],
           [1.5, 1.35, 1.25, 1.2, 1.2, 1.15, 1.1, 1.1])
    # the big bell: knob, domed top, wide brim, deeper lower half with a slot
    BC = (0, 29.5, -29.5)
    m.ellipsoid("bell", (0, 30.6, -29.5), (6.4, 6.4, 7.0), cuts=[((0, 30.2, -29.5), (0, -1, 0)), ((0, 35.6, -29.5), (0, 1, 0))])
    m.ellipsoid("bell", (0, 30.4, -29.5), (10.4, 1.6, 11.2))
    m.ellipsoid("bell", (0, 30.0, -29.5), (7.0, 6.0, 7.4), cuts=[((0, 30.4, -29.5), (0, 1, 0))])
    m.ellipsoid("bell", (0, 36.2, -29.5), (1.6, 1.2, 1.6))
    m.mouth([(6.0, 27.4, -32.7), (6.6, 27.3, -29.5), (6.0, 27.4, -26.3)], "gold:0")

# ---- head: wide cat head, cream lower face, gold ear cuffs
HC, HR = (0.8, 23.4, 0), (8.0, 9.4, 12.6)
with m.joint("head", (1.0, 13.5, 0)):
    m.ellipsoid("head", HC, HR)
    m.cut("head", (0.8, 15.2, 0), (0, -1, 0))
    m.paint("face", "head", "cream", (6.8, 19.6, 0), (5.8, 6.6, 10.6), light=1)
    m.cone("ears", (-0.6, 28.6, 8.4), (-1.2, 37.4, 11.6), 3.9, mirror=True, flat=0.45)
    m.paint("earin", "ears", "fur", (0.6, 33.0, 9.6), (1.0, 2.8, 1.5), mirror=True, tone=0)
    m.paint("cuff", "ears", "gold", (-0.6, 29.8, 9.4), (4.4, 1.6, 4.4), mirror=True)
    m.paint("cheekspot", "head", "gold", m.on(HC, HR, 82, 18), (2.2, 2.0, 2.2), mirror=True)
    m.eye(m.on(HC, HR, 30, -5), h=4, style="iris", iris="gold", mirror=True)
    m.dot(m.on(HC, HR, 0, -16), "cream:0")
    m.mouth([m.on(HC, HR, 8, -26), m.on(HC, HR, 0, -23), m.on(HC, HR, -8, -26)], "fur:1")
    m.whiskers("black", m.on(HC, HR, 58, -14), n=2, length=8.0, spread=30, droop=-3)

d.front3d(m, height=30, plan="biped", yaw=22)
d.back3d(m, plan="biped")

if __name__ == "__main__":
    print(d.save(sys.argv[1] if len(sys.argv) > 1 else os.path.join(HERE, "bellcat")))
