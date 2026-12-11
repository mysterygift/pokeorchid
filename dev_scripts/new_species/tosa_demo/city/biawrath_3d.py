#!/usr/bin/env python3
"""Biawrath, 3D rebuild (model3d). Same species data as biawrath.py (imported unchanged).

Model: the grown monitor rearing into a tripod stance: upright torso on two planted legs,
the long flattened banded tail sweeping back and curling up (line signature, now propping it),
arms out in a threat pose with claws, a neck joint with a nuchal crest, and a head joint with
the jaw gaping on a pink mouth, fangs, a yellow lower jaw and puffed yellow throat pouch.
Eyes: `fierce` with a yellow iris and brow="angry". Plan: biped. Stage: final of 2 -> 54 px.
"""
import math
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import _city3d  # noqa: E402,F401
from spritekit import Design  # noqa: E402
from model3d import Model  # noqa: E402
import biawrath as old  # noqa: E402  (2D version: only its meta is reused)

OUT = os.path.join(HERE, "biawrath")

d = Design("Biawrath")
d.ramp("skin", tones=["#244838", "#386c58", "#4e9074", "#74b08c", "#a8d0a0"])
d.ramp("yel", "#e8c040", n=3, outline=False)
d.ramp("mouth", tones=["#a03048", "#d06078"], has_outline=False)
d.shiny_ramp("skin", tones=["#402860", "#604880", "#8068a0", "#a088b8", "#c8b0d0"])
d.shiny_ramp("yel", "#e8a060", outline=False)
d.refs = ["croconaw", "feraligatr", "nidoking", "grovyle"]
d.footprint = "claw"
d.meta = dict(old.d.meta)

TAIL_SWING = -24        # degrees the tail plane swings towards the creature's right (-z)


def tw(x, y, swing=None):
    """Tail point in a vertical plane swung by `swing` degrees about the hip."""
    a = math.radians(TAIL_SWING if swing is None else swing)
    return (x * math.cos(a), y, -x * math.sin(a) * -1)


def build(back=False):
    m = Model()
    sw = -15 if back else TAIL_SWING
    for p in ("tail", "legs", "body", "arms", "crest", "neck", "pouch", "maw", "jaw", "head"):
        m.part(p, {"pouch": "yel", "maw": "mouth"}.get(p, "skin"))

    # legs: heavy thighs, shins to flat feet stepping forward
    # posable legs: heavy thigh tapering to a thin ankle and a broad clawed foot
    # thin, straight-jointed legs: knee forward, hock back (digitigrade), small clawed feet
    for nm, z in (("leg_l", 1), ("leg_r", -1)):
        m.leg("legs", nm, (0.0, 8.6, 2.8 * z), (1.2, 0.5, 3.4 * z), radii=(2.0, 1.1, 0.8),
              knee=1.6, hock=-1.0, foot_kind="claw")
    # torso: upright, leaning forward a little; yellow belly; bands on the back
    m.tube("body", [(-0.4, 7.6, 0), (0.6, 12.0, 0), (1.8, 17.0, 0)], [3.8, 4.4, 3.4])   # chest-heavy torso
    m.paint("belly", "body", "yel", (4.0, 12.0, 0), (2.4, 6.5, 2.6), rot=(0, -12, 0))
    for y in (11.0, 15.5):
        m.paint("band", "body", "yel", (-3.2, y, 0), (2.2, 0.9, 5.0), rot=(0, 20, 0))
    # tail: long, flattened, sweeping back and curling up (tripod prop + signature)
    tp = [(-2.6, 8.0), (-7.5, 4.6), (-12.5, 4.0), (-16.5, 6.5), (-17.8, 11.0), (-15.8, 14.4), (-13.0, 14.0),
          (-12.6, 11.6)]
    if back:                     # lift the curl so it stays clear of the bottom crop
        tp = [(x, y + (0 if k < 2 else 3.5)) for k, (x, y) in enumerate(tp)]
    m.tube("tail", [tw(x, y, sw) for x, y in tp], [3.4, 2.9, 2.4, 2.0, 1.6, 1.2, 0.8, 0.45], flat=0.6)
    for x, y, r in ((-9.5, 4.2, (1.0, 3.2, 3.2)), (-17.7, 11.2, (3.2, 1.0, 3.2)), (-13.8, 15.0, (1.0, 3.2, 3.2))):
        y += 3.5 if (back and x < -12) else 0
        m.paint("tband", "tail", "yel", tw(x, y, sw), r, rot=(-sw, 0, 0))
    # arms out in a threat pose: elbows out, clawed hands up and forward
    for nm, z in (("arm_l", 1), ("arm_r", -1)):                    # posable, tapered, clawed
        with m.joint(nm, (2.2, 16.5, 3.6 * z)):
            m.tube("arms", [(2.2, 16.5, 3.6 * z), (3.6, 13.6, 6.0 * z), (6.6, 15.2, 5.6 * z)], [1.4, 0.9, 0.8],
                   sharp=True)
            for dz in (0.7, -0.7):
                m.cone("arms", (7.0, 15.5, (5.6 + dz) * z), (8.6, 16.8, (5.6 + dz * 1.4) * z), 0.4)
                m.dot((8.8, 16.8, (5.6 + dz * 1.4) * z), "white")

    HEAD_C, HEAD_R = (6.6, 24.0, 0), (3.3, 2.4, 2.8)
    with m.joint("neck", (2.2, 19.0, 0)):
        m.tube("neck", [(1.6, 18.0, 0), (3.8, 22.4, 0)], [3.4, 2.9])
        m.ellipsoid("pouch", (5.2, 20.4, 0), (2.8, 2.6, 2.5))                    # puffed throat pouch
        for b, t in (((1.2, 23.0, 0), (-1.2, 25.2, 0)), ((0.2, 20.4, 0), (-2.4, 21.8, 0)),
                     ((-0.8, 17.4, 0), (-3.6, 18.2, 0))):
            m.cone("crest", b, t, 1.3, flat=0.45)                                           # nuchal crest
        m.paint("crestY", "crest", "yel", (-2.2, 21.4, 0), (2.6, 5.0, 2.0))
        with m.joint("head", (3.8, 22.4, 0), scale=0.92):
            m.ellipsoid("head", HEAD_C, HEAD_R)
            m.box("head", (11.0, 23.1, 0), (3.3, 1.2, 2.1), rot=(0, -4, 0), bevel=0.75)   # wedge upper jaw
            m.cut("head", (6.6, 26.0, 0), (0.3, 1, 0))                             # flat brow ridge
            m.paint("crown", "head", "yel", (6.0, 27.0, 0), (2.0, 0.7, 1.5))
            m.ellipsoid("maw", (9.8, 21.8, 0), (2.9, 1.3, 1.8))                     # pink gape
            m.box("jaw", (9.4, 20.4, 0), (3.2, 1.0, 2.0), rot=(0, -22, 0), bevel=0.75)   # lower jaw, open
            m.paint("jawY", "jaw", "yel", (9.6, 20.2, 0), (3.6, 1.0, 2.4))
            # near eye (+z) gets the angry brow; the far eye none (its brow would float off the
            # skull's silhouette), and the back view none at all
            EYE_AZ, EYE_EL = 38, 7
            m.eye(m.on(HEAD_C, HEAD_R, EYE_AZ, EYE_EL, sink=-0.4), h=3, style="fierce", iris="yel",
                  brow=None if back else "angry")
            m.eye(m.on(HEAD_C, HEAD_R, -20, EYE_EL, sink=-0.4), h=3, style="fierce", iris="yel")
            m.dot((13.8, 24.1, 0.7), "skin:0", mirror=True)                         # nostrils
            for x in (9.0, 11.0, 12.8):                                             # fangs
                m.dot((x, 22.3, 1.6), "white", mirror=True)
            m.mouth([(13.0, 22.1, 0), (15.0, 22.1, 0), (15.8, 22.7, 0)], "mouth:1")  # forked tongue
            m.mouth([(15.0, 22.1, 0), (15.8, 21.5, 0)], "mouth:1")

    m.texture("body", "scales", size=3.4, marks=False)
    m.texture("tail", "scales", size=3.2, marks=False)
    return m


m = build()
d.front3d(m, height=54, plan="biped", yaw=46, cx=29,
          turns={"neck": 6, "head": 12, "leg_l": (0, 16, 0), "leg_r": (0, -12, 0),
                 "arm_l": (0, 30, 0), "arm_r": (0, 12, 0)})          # stepping in, near claw raised
d.back3d(build(back=True), plan="biped", turns={"neck": -8, "head": -20}, back_ratio=1.1, cx=34)

if __name__ == "__main__":
    print(d.save(OUT))
    _city3d.report(d, OUT, head_parts=("head", "jaw", "maw"))
