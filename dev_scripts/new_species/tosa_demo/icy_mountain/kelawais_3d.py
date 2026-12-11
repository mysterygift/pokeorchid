#!/usr/bin/env python3
"""Kelawais (3D rebuild) - Ice/Flying icicle bat, single stage.

Replaces the 2D drawing in kelawais.py. Species data (d.meta) is taken unchanged from
kelawais.py. Renders to ./kelawais/.

Model (flying, plan="floater" so the spread wings face the camera like Zubat/Golbat/Crobat):
small furry body + round head in a head joint, big pointed ears with frost-pale insides, a frost
ruff on the chest, two arm tubes spreading sideways with three thin membrane ellipsoids per wing
(their bottoms make the scalloped trailing edge) and the signature icicles hanging from each
scallop as downward cones; tiny dangling feet, two fang dots.
Eyes: `gem` (icy cyan glow, no pupil) - a cave hunter. Refs: zubat, golbat, crobat, gligar.
"""
import importlib.util
import math
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = "/Users/arandavies/Documents/pokedev"
sys.path.insert(0, os.path.join(ROOT, ".claude/skills/gen3-pokemon-sprites/scripts"))
from spritekit import Design  # noqa: E402
from model3d import Model  # noqa: E402


def old_meta(name):
    spec = importlib.util.spec_from_file_location(name + "_2d", os.path.join(HERE, name + ".py"))
    mod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    return dict(mod.d.meta)


d = Design("Kelawais")
d.ramp("fur", tones=["#484090", "#585ca8", "#6c70b8", "#8c94d0"], has_outline=True)
d.ramp("mem", "#5c8cc8", n=3)
d.ramp("ice", tones=["#405878", "#90c0e0", "#c0e8f8", "#f0f8f8"], has_outline=True)
d.ramp("gem", tones=["#38b0e8", "#70e0f8"], has_outline=False)
d.shiny_ramp("fur", tones=["#783858", "#985078", "#b87098", "#d090b0"])
d.shiny_ramp("mem", "#e0b070")
d.shiny_ramp("gem", tones=["#e85868", "#f8a0a0"])
d.refs = ["zubat", "golbat", "crobat", "gligar"]
d.footprint = "none"
d.elevation = 8
d.meta = old_meta("kelawais")

m = Model()
for p, r in (("wings", "mem"), ("wings_b", "mem"), ("icicles", "ice"), ("arms", "fur"), ("feet", "fur"),
             ("body", "fur"), ("ruff", "ice"), ("head", "fur"), ("ears", "fur")):
    m.part(p, r)

HEAD_C, HEAD_R = (1.0, 19.8, 0), (2.9, 2.7, 3.1)
SHOULDER = (0, 17.5, 2.4)
WRIST = (-0.6, 23.4, 7.6)
# finger tips (where the scallops end and the icicles hang) and membrane half-widths
FINGERS = [((-0.4, 11.8, 3.8), 2.0), ((-0.7, 13.4, 7.8), 1.75), ((-1.0, 16.6, 11.4), 1.55), ((-1.3, 22.4, 13.8), 1.2)]


def mz(p, side):
    return (p[0], p[1], p[2] * side)


def wing(side, name):
    """One posable wing: arm bone, membrane as thin blades flat front-to-back (flat_axis='fwd')
    fanning from the wrist, finger bones as 1 px strokes, icicles hanging from each scallop."""
    with m.joint(name, mz(SHOULDER, side)):
        m.tube("arms", [mz(p, side) for p in (SHOULDER, (-0.3, 20.8, 5.0), WRIST, (-1.2, 25.6, 11.6), (-1.5, 26.4, 13.8))],
               [0.9, 0.75, 0.55, 0.3, 0.0])
        m.cone("arms", mz(WRIST, side), mz((-0.7, 26.2, 8.0), side), 0.5)               # thumb hook
        for k, (tip, w) in enumerate(FINGERS):
            mid = tuple((WRIST[i] + tip[i]) / 2 for i in range(3))
            # alternate panels in a twin part (same ramp) so a dark line steps each scallop
            m.blade("wings" if k % 2 == 0 else "wings_b", [mz(WRIST, side), mz(mid, side), mz(tip, side)], w, thick=0.18,
                    flat_axis="fwd", profile=(0.8, 1.0, 0.6, 0.0), sharp=True)   # scallops end in points
            end = tuple(WRIST[i] + (tip[i] - WRIST[i]) * 0.8 for i in range(3))
            m.stroke("arms", [mz(WRIST, side), mz(end, side)], px=1)
        m.blade("wings", [mz(SHOULDER, side), mz((-0.3, 14.8, 3.4), side), mz((-0.4, 11.8, 3.8), side)], 2.0,
                thick=0.2, flat_axis="fwd", profile=(0.9, 1.0, 0.6, 0.0), sharp=True)
        for (tip, _), ln, rr in zip(FINGERS[:3:2], (5.6, 4.4), (0.9, 0.7)):
            m.cone("icicles", mz((tip[0], tip[1] + 1.2, tip[2]), side), mz((tip[0], tip[1] - ln, tip[2]), side), rr,
                   flat=0.45, flat_axis="fwd")                                        # blade-like icicles
        m.cone("icicles", mz((-0.6, 14.4, 5.8), side), mz((-0.6, 10.6, 5.8), side), 0.55, flat=0.45, flat_axis="fwd")


with m.joint("body", (0, 15, 0)):
    wing(1, "wing_l")
    wing(-1, "wing_r")
    m.tube("feet", [(0.2, 11.6, 1.3), (0.4, 9.6, 1.4)], [0.7, 0.45], mirror=True)
    # body tapers from a fluffy chest to a narrow rump
    m.tube("body", [(0.6, 16.6, 0), (0.2, 14.4, 0), (-0.4, 11.4, 0)], [3.2, 3.0, 1.8])
    m.texture("body", "fur", size=1.6, density=0.7)
    m.ellipsoid("ruff", (1.6, 16.4, 0), (1.9, 1.4, 2.8))
    m.tufts("ruff", (1.6, 16.4, 0), (1.9, 1.4, 2.8), az=(-70, 70), el=(-60, -20), n=5, length=1.3, width=0.7,
            sweep=(0.1, -0.9))

    with m.joint("head", (0.4, 16.8, 0), scale=0.92):
        m.ellipsoid("head", HEAD_C, HEAD_R)
        m.cone("ears", (0.5, 21.8, 1.9), (-0.4, 27.8, 4.6), 1.7, flat=0.4, flat_axis="fwd", mirror=True)   # flat, knife-tipped ears
        m.paint("earin", "ears", "ice", (1.5, 24.9, 3.1), (0.9, 2.6, 1.2), rot=(0, 0, 25), mirror=True)
        m.eye(m.on(HEAD_C, HEAD_R, 24, 8), h=4, style="gem", iris="gem", mirror=True)
        m.mouth([m.on(HEAD_C, HEAD_R, 26, -26), m.on(HEAD_C, HEAD_R, 0, -30), m.on(HEAD_C, HEAD_R, -26, -26)], "black")
        m.dot(m.on(HEAD_C, HEAD_R, 12, -42, sink=0.1), "white", mirror=True)     # icicle fangs

# swoop: banking into a dive, far wing swept up, near wing low and forward, head turned to the foe
d.front3d(m, height=50, plan="floater",
          turns={"head": (16, -6, 0), "body": (0, -10, -6), "wing_l": (0, 0, 6), "wing_r": (0, 0, 22)})
d.back3d(m, plan="floater", turns={"head": -20, "wing_l": (0, 0, -10), "wing_r": (0, 0, 10)})

if __name__ == "__main__":
    print(d.save(sys.argv[1] if len(sys.argv) > 1 else os.path.join(HERE, "kelawais")))
