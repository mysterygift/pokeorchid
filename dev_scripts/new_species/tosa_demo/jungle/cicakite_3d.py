#!/usr/bin/env python3
"""Cicakite rebuilt with the 3D pipeline (model3d). Species data reused unchanged from
cicakite.py; only the art is new. Renders over the old output dir.

    .venv/bin/python dev_scripts/new_species/tosa_demo/jungle/cicakite_3d.py [OUTDIR]

Gliding Draco lizard: slender body, two ribbed patagium wings spread sideways (thin
ellipsoids, red rim), yellow throat flag under the chin, little horns and a spine crest.
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.abspath(os.path.join(HERE, *[".."] * 4))
sys.path.insert(0, os.path.join(REPO, ".claude/skills/gen3-pokemon-sprites/scripts"))
sys.path.insert(0, HERE)
from spritekit import Design  # noqa: E402
from model3d import Model  # noqa: E402
import cicakite as old  # noqa: E402  (2D version: only its d.meta is reused)



WING_ROLL = 55


def cicakite():
    d = Design("Cicakite")
    d.ramp("skin", "#58a048")
    d.ramp("wing", "#f08838", n=3)
    d.ramp("flag", "#f8d050", n=3, outline=False)
    d.ramp("band", tones=["#b83828"], has_outline=False)
    d.shiny_ramp("skin", "#8868c8")
    d.refs = ["gligar", "kecleon", "aerodactyl", "charmeleon"]
    d.footprint = "none"
    d.elevation = 8
    d.meta = dict(old.cicakite().meta)

    m = Model()
    for p in ("tail", "legs", "body", "spines", "horns"):
        m.part(p, "skin")
    m.part("head", "skin")
    m.part("wings", "wing")
    m.part("flag", "flag")
    # slender body, pitched slightly nose-up in the glide
    # tapered body: deep at the chest, thinning towards the hips (one smooth tube)
    m.tube("body", [(6.0, 10.0, 0), (2.5, 9.6, 0), (-2.0, 9.0, 0), (-6.5, 8.8, 0)], [3.2, 3.0, 2.5, 1.9],
           flat=[0.95, 1.0, 1.1, 1.0])
    m.paint("belly", "body", "flag", (1, 7.0, 0), (6.5, 1.5, 2.2))
    # patagia: thin fans spread out sideways from the flanks, a dark red rim and radiating ribs
    # Wing fans raised in a V over the back (roll R), so the cameras see their faces.
    R = WING_ROLL
    import math
    cr, sr = math.cos(math.radians(R)), math.sin(math.radians(R))

    def wpt(x, out):          # point on the left wing plane, `out` units from the flank
        return (x, 10.0 + out * sr, 2.4 + out * cr)
    # (a thin blade fanning out from the flank: narrow at the root, widest at the rounded rim)
    m.blade("wings", [wpt(-1.6, 0.0), wpt(-1.8, 4.0), wpt(-2.0, 8.0), wpt(-2.0, 11.0)], 5.0,
            thick=0.12, flat_axis="up", rot=(0, 0, -R), mirror=True, profile=(0.35, 0.85, 1.0, 0.75))
    m.paint("rim", "wings", "band", wpt(-2.0, 12.6), (6.0, 3.0, 2.2), rot=(0, 0, -R), mirror=True, tone=0)
    for x, yaw in ((-4.2, -30), (-2.0, 0), (0.2, 30)):
        m.paint("ribs", "wings", "wing", wpt(x, 5.8), (0.4, 1.5, 4.6), rot=(yaw, 0, -R), mirror=True, tone=1)
    # four little legs splayed out under the glide
    # (thin straight-jointed limbs splayed out, small clawed feet: Kecleon-thin)
    for name, x, sz in (("leg_fl", 4.0, 1), ("leg_fr", 4.0, -1), ("leg_hl", -3.6, 1), ("leg_hr", -3.6, -1)):
        m.leg("legs", name, (x, 8.4, 2.0 * sz), (x + 1.2, 5.0, 5.2 * sz), radii=(1.0, 0.7, 0.6),
              knee=(0.4, 0.8, 1.2 * sz), foot_kind="claw")
    # long thin tail trailing back and curling up
    with m.joint("tail", (-6.5, 8.8, 0)):
        m.tube("tail", [(-6.0, 8.8, 0), (-9.5, 8.0, 0), (-11.8, 8.8, 0), (-12.6, 11.2, 0), (-11.4, 13.0, 0)],
               [1.8, 1.2, 0.8, 0.5, 0.25])
    # nuchal crest: little spines along the neck and back
    for x in (3.0, 0.5, -2.0):
        m.cone("spines", (x, 11.0, 0), (x - 0.8, 12.6, 0), 0.6)
    HEAD_C, HEAD_R = (8.8, 11.4, 0), (3.7, 3.2, 3.3)
    with m.joint("head", (5.6, 10.2, 0)):
        m.ellipsoid("head", HEAD_C, HEAD_R)
        m.ellipsoid("head", (12.4, 10.3, 0), (3.0, 1.8, 2.2), rot=(0, -14, 0))      # snout
        m.cut("head", (0, 9.0, 0), (0, -1, 0))                                       # flat jaw
        m.cone("horns", (8.0, 13.8, 1.6), (4.6, 17.4, 2.4), 1.1, mirror=True, flat=0.5)
        # the throat flag: a thin yellow plate hanging under the chin
        m.ellipsoid("flag", (10.0, 7.4, 0), (2.0, 3.0, 0.5), rot=(0, 25, 0))
        m.eye(m.on(HEAD_C, HEAD_R, 34, 10), h=4, style="slit", iris="flag", mirror=True)
        m.dot((15.0, 10.4, 0.7), "black", mirror=True)
        m.mouth([(12.8, 9.0, 1.5), (13.8, 8.8, 0.8), (14.8, 9.2, 0)], "skin:0", mirror=True)
    # surface detail: fine scales on the body, Draco-style dark bands on the tail
    m.texture("body", "scales", size=1.8)
    m.texture("tail", "stripes", size=1.6)
    # dynamic pose: head cocked at the opponent, tail whipped up
    d.front3d(m, height=44, plan="bird", turns={"head": (22, 4, -4), "tail": (0, 18, 0)})
    d.back3d(m, plan="bird", back_ratio=1.0, cx=27)
    return d


if __name__ == "__main__":
    out = sys.argv[1] if len(sys.argv) > 1 else os.path.join(HERE, "cicakite")
    print(cicakite().save(out))
