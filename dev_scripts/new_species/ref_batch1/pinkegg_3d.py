#!/usr/bin/env python3
"""17 pinkegg: conversion of the owner's concept (refs/17_pinkegg.png) to a Gen 3 pair.

A round, Chansey-like egg body in peach-pink: a rose-pink heart crest on the head, layered
frilled ears curling out at each side, white-and-cream puffs below them, a cream belly pouch,
stubby rose-pink arms, small feet, dot eyes, blushing cheeks and an open smile with a tongue.
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "..", "..", "..", ".claude", "skills", "gen3-pokemon-sprites", "scripts"))
from spritekit import Design  # noqa: E402
from model3d import Model  # noqa: E402

d = Design("Pinkegg")
# hues from the reference: peach skin #9e4c48 / #f0a491 / #fed6cb, rose #98395a / #d06c7d / #ee9db4 /
# #f7d2dc, cream #736a4a / #d4cdae / #fcfcfc, tongue #d54a62
d.ramp("skin", tones=["#9e4c48", "#f0a491", "#fed6cb", "#fff0ea"], has_outline=True)
d.ramp("rose", tones=["#98395a", "#d06c7d", "#ee9db4", "#f7d2dc"], has_outline=True)
d.ramp("cream", tones=["#736a4a", "#d4cdae", "#fcfcfc"], has_outline=True)
d.ramp("tongue", tones=["#d54a62"], has_outline=False)
d.ramp("maw", tones=["#101010"], has_outline=False)
d.shiny_ramp("skin", tones=["#8c5c30", "#e8b878", "#f8e0b0", "#fff4dc"])
d.shiny_ramp("rose", tones=["#5c3c90", "#8868c0", "#b098e0", "#d8ccf4"])
d.refs = ["chansey", "blissey", "happiny", "clefairy"]
d.footprint = "none"
d.meta = {"name": "Pinkegg"}

m = Model()
# the reference body is mostly the flat #fed6cb with #f0a491 shadow: small light share
SKIN = dict(shadow=0.32, deep=0.05, lightfrac=0.14, hi=0.02)
for p, r in (("feet", "skin"), ("puffs", "cream"), ("ears", "rose"), ("body", "skin"), ("pouch", "cream"),
             ("arms", "rose"), ("heart", "rose")):
    m.part(p, r, **(SKIN if r == "skin" else {}))

BODY_C, BODY_R = (0, 15.0, 0), (12.0, 14.4, 13.0)
m.ellipsoid("feet", (3.8, -1.4, 5.2), (3.2, 2.4, 2.4), mirror=True)          # short legs / feet below the egg
with m.joint("body", (0, 8, 0)):
    m.ellipsoid("body", BODY_C, BODY_R)
    # cream belly pouch, low on the front
    m.ellipsoid("pouch", (8.6, 6.4, 0.6), (3.6, 5.2, 7.0))
    # white-and-cream puffs at the sides, under the ears
    m.ellipsoid("puffs", (2.0, 11.0, 11.8), (3.8, 4.6, 3.0), mirror=True)
    # layered frilled ears: two curled rose blades fanning out and down at each side
    for y0, y1, w in ((23.0, 20.6, 3.0), (18.6, 15.4, 2.8)):
        m.blade("ears", [(0.4, y0, 9.4), (0.8, y0 + 0.2, 13.4), (1.4, y1, 16.6)], w, thick=0.45,
                flat_axis="up", profile=(0.9, 1.0, 0.8, 0.0), mirror=True)
    # stubby arms held at the sides, rose like the ears
    m.tube("arms", [(4.6, 6.4, 10.0), (6.4, 5.4, 11.4), (7.6, 4.8, 11.8)], [2.3, 2.2, 1.9], mirror=True)
    with m.joint("head", (0, 20, 0)):
        # heart crest on the top-front of the head: two lobes and a point down onto the forehead
        m.ellipsoid("heart", (6.6, 28.4, 3.6), (1.8, 3.4, 3.4), rot=(0, -40, -18), mirror=True)
        m.cone("heart", (8.4, 25.4, 0), (10.8, 21.0, 0), 3.8, flat=0.45, flat_axis="fwd")   # notch stays open
        m.eye(m.on(BODY_C, BODY_R, 18, 24), h=2, style="dot", mirror=True)
        m.paint("cheek", "body", "rose", m.on(BODY_C, BODY_R, 32, 12), (1.6, 1.0, 1.8), mirror=True)
        MOUTH = m.on(BODY_C, BODY_R, 2, 8)
        m.paint("mouth", "body", "maw", MOUTH, (1.6, 1.4, 2.6), shade=False)
        m.paint("tongue", "body", "tongue", (MOUTH[0], MOUTH[1] - 0.9, MOUTH[2]), (1.6, 0.9, 1.4), shade=False)

d.front3d(m, height=42, plan="floater")
d.back3d(m, plan="floater")

if __name__ == "__main__":
    print(d.save(sys.argv[1] if len(sys.argv) > 1 else os.path.join(HERE, "pinkegg")))
