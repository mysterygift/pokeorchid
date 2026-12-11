#!/usr/bin/env python3
"""Moolaut, 3D rebuild (replaces the 2D drawing in moolaut.py; species data reused unchanged).

    .venv/bin/python dev_scripts/new_species/tosa_demo/sea/moolaut3d.py

Dugong calf, plan="swimmer", floating (elevation). Spindle body, tail tapering back into a
horizontal crescent fluke tipped up so it reads, paddle flippers, a smallish head with the
dugong's broad down-turned snout disc, and the signature seagrass sprig on its crown.
Eyes: `lidded` (placid, gentle grazer).
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.abspath(os.path.join(HERE, "..", "..", "..", ".."))
sys.path.insert(0, os.path.join(REPO, ".claude", "skills", "gen3-pokemon-sprites", "scripts"))
sys.path.insert(0, HERE)
from spritekit import Design  # noqa: E402
from model3d import Model  # noqa: E402
import moolaut as old  # noqa: E402  (species data only: d.meta kept exactly)

d = Design("Moolaut")
d.ramp("skin", "#a898c0")
d.ramp("cream", "#f0e0c8", n=3, outline=False)
d.ramp("grass", "#60b050", n=3)
d.color("pink", "#f090a8")
d.shiny_ramp("skin", "#80b8c8")                      # shiny: lavender -> sea-glass teal
d.shiny_ramp("grass", "#d86070")                     # seagrass -> red algae
d.refs = ["seel", "spheal", "wailmer", "lapras"]
d.footprint = "none"
d.meta = dict(old.d.meta)

m = Model()
m.part("fluke", "skin")
m.part("flip", "skin")
m.part("flipfar", "skin")
m.part("body", "skin")
m.part("head", "skin")
m.part("snout", "cream")
m.part("grass", "grass")

# body: one tapering tube, thick at the raised chest, thinning into the tail stock
m.tube("body", [(3.0, 7.2, 0), (0.4, 6.4, 0), (-2.8, 5.8, 0), (-6.0, 5.8, 0), (-8.6, 7.4, 0)],
       [4.5, 5.4, 5.0, 3.6, 2.2])
m.paint("belly", "body", "cream", (3.0, 3.6, 0), (6.0, 3.6, 4.2), rot=(0, 15, 0))
m.texture("body", "spots", size=2.2, density=0.3)                  # dappled dugong hide
# fluke tail in its own joint so the pose can flick it up
with m.joint("tail", (-8.6, 7.4, 0)):
    # tail stock, then two flat lobes ending in sharp points (Dewgong / Wailmer flukes are pointed)
    m.tube("fluke", [(-8.6, 7.4, 0), (-10.2, 10.2, 0), (-10.8, 12.0, 0)], [2.0, 1.4, 1.0])
    for zs in (1, -1):
        m.blade("fluke", [(-10.8, 12.0, 0), (-11.6, 13.2, zs * 1.8), (-12.0, 14.8, zs * 3.8)], 1.5,
                thick=0.3, flat_axis="up", profile=(0.8, 1.0, 0.0), sharp=True)
# flippers as thin tapering blades: the near one waves up, the far one paddles down
m.blade("flip", [(3.6, 5.4, 4.4), (6.2, 6.6, 5.4), (8.8, 8.8, 5.8)], 1.6, thick=0.3, profile=(0.7, 1.0, 0.5, 0.0), sharp=True)
m.blade("flipfar", [(3.0, 4.2, -4.4), (3.6, 2.0, -6.6), (2.6, 0.4, -8.2)], 1.5, thick=0.3, profile=(0.7, 1.0, 0.5, 0.0), sharp=True)

# the head was sketched round (8.2, 8.6); K scales it into the basic-of-2 head band (0.30-0.36)
HC, K = (7.2, 10.2), 0.70


def H(x, y, z):
    return (HC[0] + K * (x - 8.2), HC[1] + K * (y - 8.6), K * z)


def R(*r):
    return tuple(K * v for v in r)


HEAD_C, HEAD_R = H(8.2, 8.6, 0), R(3.9, 3.7, 3.8)
with m.joint("head", (5.0, 9.6, 0)):
    m.ellipsoid("head", HEAD_C, HEAD_R)
    # broad snout disc, down-turned
    m.ellipsoid("snout", H(11.4, 6.8, 0), R(2.9, 2.7, 3.1), rot=(0, -25, 0))
    m.cut("snout", H(13.4, 6.2, 0), (0.91, -0.42, 0))                  # flat, down-facing disc front
    # seagrass sprig from the crown: one blade up, one curling back, one flicking forward
    # (the sprig is the signature, so it is NOT shrunk with the head: G = crown-relative)
    cx, cy, _ = H(8.0, 11.6, 0)

    def G(x, y, z):
        return (cx + x, cy + y, z)
    m.tube("grass", [G(0, -0.6, 0), G(-0.3, 2.6, 0.3), G(-2.0, 5.0, 0.6), G(-4.4, 5.4, 0.6)],
           [1.15, 1.1, 0.9, 0.4], squash=(0.45, 1.0))
    m.tube("grass", [G(-0.6, -0.6, 0.8), G(-2.4, 1.6, 1.8), G(-5.0, 2.2, 2.6), G(-6.4, 1.0, 2.8)],
           [1.1, 1.0, 0.8, 0.35], squash=(0.45, 1.0))
    m.tube("grass", [G(0.6, -0.6, -0.5), G(1.8, 2.0, -0.8), G(3.8, 2.8, -0.8)],
           [1.0, 0.9, 0.4], squash=(0.45, 1.0))
    # face
    m.eye(m.on(HEAD_C, HEAD_R, 36, 8), h=3, style="lidded", mirror=True)
    m.dot(H(13.4, 7.4, 0.9), "skin:0", mirror=True)                     # nostrils
    m.mouth([H(12.6, 4.4, 1.4), H(13.0, 4.2, 0), H(12.6, 4.4, -1.4)], "skin:0")
    m.dot(m.on(HEAD_C, HEAD_R, 52, -12), "pink", mirror=True)          # blush
    m.whiskers("skin:1", H(13.0, 5.6, 1.8), n=2, length=1.3, spread=24)  # snout bristles (1 px lines)

d.elevation = 8
d.front3d(m, height=38, plan="swimmer", turns={"tail": (0, 18, 0)})        # 2-stage basic (median 39 px); a little under keeps the long body inside the area band
d.back3d(m, plan="swimmer")

if __name__ == "__main__":
    out = sys.argv[1] if len(sys.argv) > 1 else os.path.join(HERE, "moolaut")
    print(d.save(out))
