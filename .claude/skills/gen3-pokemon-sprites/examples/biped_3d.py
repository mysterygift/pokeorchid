#!/usr/bin/env python3
"""3D worked example: basic biped (Torchic / Treecko / Makuhita family of poses).

Wide planted stance, arms raised in an action pose (never hanging), big head on a short torso,
tail sweeping out behind for balance. Proportions (basic): head diameter ~ torso height.
"""
import os
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "scripts"))
from spritekit import Design  # noqa: E402
from model3d import Model  # noqa: E402

d = Design("Exampaw")
d.ramp("fur", "#68a8d8")
d.ramp("cream", "#f0e8c8", n=3, outline=False)
d.ramp("pad", "#e07850", n=3, outline=False)
d.shiny_ramp("fur", "#78c088")
d.refs = ["torchic", "treecko", "mudkip", "makuhita"]
d.footprint = "paw"
d.meta = {"category": "Example", "types": ["WATER"], "chain": 3, "stage": 0,
          "stats": {"hp": 45, "atk": 60, "def": 45, "spa": 50, "spd": 45, "spe": 65}}

m = Model()
for p in ("tail", "legs", "body", "arms", "head", "ears"):
    m.part(p, "fur")
HEAD_C, HEAD_R = (1.0, 17.0, 0), (5.6, 5.4, 5.8)
m.tube("tail", [(-3, 6, 0), (-8, 6.5, 0), (-11, 9.5, 0), (-10.5, 13, 0)], [2.0, 2.4, 2.6, 1.8])
m.tube("legs", [(0, 6, 2.6), (0.6, 2.2, 3.6), (2.4, 1.0, 4.0)], [2.3, 2.0, 2.1], mirror=True)
m.ellipsoid("body", (0, 8.5, 0), (4.6, 5.2, 4.4))
m.paint("belly", "body", "cream", (3.0, 8.0, 0), (3.2, 4.2, 3.4))
# arms raised forward/out: elbow out, paw up by the chest - an action pose
m.tube("arms", [(0.5, 10.5, 3.8), (3.0, 9.5, 6.2), (5.0, 12.0, 6.6)], [1.6, 1.5, 1.9], mirror=True)
m.paint("pads", "arms", "pad", (5.4, 12.4, 6.8), 1.3, mirror=True)
with m.joint("head", (0.5, 12.5, 0)):
    m.ellipsoid("head", HEAD_C, HEAD_R)
    m.ellipsoid("head", (5.4, 15.4, 0), (2.4, 2.0, 2.6))                # snout
    m.paint("snout", "head", "cream", (6.2, 15.0, 0), (2.4, 2.2, 2.8))
    m.ellipsoid("ears", (-1.5, 21.5, 4.2), (2.2, 3.4, 1.2), rot=(0, -20, -35), mirror=True)
    m.eye(m.on(HEAD_C, HEAD_R, 30, 8), h=5, style="iris", iris="pad", mirror=True)
    m.dot((7.6, 15.6, 0))
    m.mouth([(6.8, 13.6, 1.4), (7.3, 13.2, 0), (6.8, 13.6, -1.4)], "black")

d.front3d(m, height=37, plan="biped")       # 3-stage basic: vanilla median 37 px
d.back3d(m, plan="biped")

if __name__ == "__main__":
    print(d.save(sys.argv[1] if len(sys.argv) > 1 else "/tmp/exampaw"))
