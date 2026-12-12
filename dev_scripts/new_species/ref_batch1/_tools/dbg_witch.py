#!/usr/bin/env python3
"""Witchcrow (ref 16): conversion of the owner's concept sprite to a Gen 3 front + back pair.

A navy crow walking left in a witch hat: wide drooping brim, a red band, and a crown that
curls over into a hook behind. Big yellow beak, small red eye, a fanned tail with a red band at
the base, yellow feet mid-stride. Model units are roughly the reference's pixels.

    .venv/bin/python dev_scripts/new_species/ref_batch1/witchcrow_3d.py
"""
import os
import sys

HERE = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
REPO = os.path.abspath(os.path.join(HERE, *[".."] * 3))
sys.path.insert(0, os.path.join(REPO, ".claude/skills/gen3-pokemon-sprites/scripts"))
from spritekit import Design  # noqa: E402
from model3d import Model  # noqa: E402

d = Design("Witchcrow")
d.ramp("navy", tones=["#1c1c30", "#292941", "#314162", "#41629c"])     # ref navy + a deep tone
d.ramp("beak", tones=["#5a4a20", "#b49c20", "#d5bd52", "#eed583"])     # ref yellows
d.ramp("red", tones=["#732939", "#d54152", "#ffac8b"])                 # hat band, tail band, eye
d.shiny_ramp("navy", tones=["#201828", "#30283a", "#4a3a5a", "#6a5a8a"])
d.shiny_ramp("beak", tones=["#5a3020", "#b46020", "#d59052", "#eec083"])
d.shiny_ramp("red", tones=["#29734a", "#41d580", "#a0ffc8"])
d.meta = {"name": "Witchcrow", "refs": ["murkrow", "taillow", "natu", "misdreavus"]}
d.refs = ["murkrow", "taillow", "natu", "misdreavus"]

m = Model()
m.part("tail", "navy", cover=0.3)
m.part("legs", "beak", cover=0.3)
m.part("body", "navy")
m.part("wing", "navy")
m.part("head", "navy")
m.part("beak", "beak")
m.part("brim", "navy")
m.part("hat", "navy")
m.part("tip", "navy")

BODY_C, BODY_R = (1.5, 17.0, 0), (6.4, 7.2, 6.0)
m.ellipsoid("body", BODY_C, BODY_R, rot=(0, 10, 0))
# folded wing on the near flank
m.ellipsoid("wing", (-1.0, 16.0, 5.2), (6.5, 4.6, 1.6), rot=(0, -15, 0))
m.texture("wing", "feathers", size=2.2, marks=False)
# fanned tail sweeping up and back, a red band across its base
with m.joint("tail", (-6.0, 14.0, 0)):
    m.feathers("tail", (-5.0, 15.5, 0), [(-12.5, 29.0, 1.5), (-20.0, 26.0, 1.0), (-22.0, 21.0, 0.5),
                                       (-19.0, 15.5, 0.0)], 3.2, thick=0.8, flat_axis="side")
    m.paint("tailband", "tail", "red", (-8.0, 14.6, 0), (1.3, 2.4, 3.0))
# yellow legs mid-stride: the far leg lifted forward, the near leg planted; three toes each
for side, hip, knee, foot, toes in (
        (-1, (4.0, 9.5, -2.4), (8.5, 7.5, -2.6), (11.5, 6.6, -2.6),
         [(16.0, 7.2, -2.6), (14.5, 4.6, -2.0), (10.5, 4.2, -3.0)]),
        (1, (0.0, 8.0, 2.6), (1.5, 4.5, 2.8), (2.0, 1.2, 2.8),
         [(6.0, 0.4, 2.8), (4.0, 0.2, 4.4), (-1.5, 0.4, 2.4)])):
    m.stroke("legs", [hip, knee, foot])
    for t in toes:
        m.cone("legs", foot, t, 0.75)

with m.joint("head", (3.0, 20.0, 0), scale=1.15):   # the drawing's big hat and beak
    HEAD_C, HEAD_R = (4.0, 24.0, 0), (5.0, 5.0, 4.4)
    m.ellipsoid("head", HEAD_C, HEAD_R)
    # big blunt yellow beak, slightly hooked
    m.tube("beak", [(7.5, 24.6, 0), (14.5, 24.0, 0), (21.5, 21.2, 0)], [3.0, 2.3, 0.4], sharp=True,
           flat=0.75, flat_axis="side")
    m.mouth([(9.5, 22.8, 1.9), (15.0, 22.4, 1.2)], "beak:0")
    m.eye(m.on(HEAD_C, HEAD_R, 40, 0), h=3, style="iris", iris="red")   # one eye: the head is in profile
    # the witch hat: wide brim drooping over the beak, a crown that leans back and curls over
    m.ellipsoid("brim", (9.0, 31.6, 0), (13.0, 1.8, 10.5), rot=(0, -4, 12))
    # crown: a tall ellipsoid leaning back, sliced flat where it meets the brim (a tube is a
    # sweep of spheres, so a fat tube cone bulges into a dome at its base)
    m.ellipsoid("hat", (0.2, 36.0, 0), (6.6, 8.2, 6.6), rot=(0, 22, 0), cuts=[((0, 32.0, 0), (0, -1, 0))])
    m.paint("band", "hat", "red", (0.5, 37.0, 0), (12.0, 2.0, 12.0))      # level red band
    # thin tip curling over behind and hooking forward, leaving a gap
    m.tube("tip", [(-2.4, 42.0, 0), (-5.5, 44.2, 0), (-9.0, 44.0, 0), (-11.0, 41.5, 0),
                   (-11.3, 37.8, 0), (-10.0, 35.0, 0), (-8.5, 34.4, 0)],
           [2.2, 1.6, 1.1, 0.9, 0.7, 0.5, 0.3], sharp=True)

d.front3d(m, height=60, plan="bird", yaw=76, turns={"head": (-16, 0, 0)})
d.back3d(m, plan="bird")

if __name__ == "__main__":
    print(d.save(os.path.join(HERE, "_tools", "dbg")))
