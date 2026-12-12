#!/usr/bin/env python3
"""01 Seadragon: Gen 3 conversion of the owner concept refs/01_seadragon.png.

    .venv/bin/python dev_scripts/new_species/ref_batch1/seadragon_3d.py

Blue/white sea serpent: upright neck, horned and finned head looking left, white muzzle and
belly, pink chest spot, little chest fins, two flippers, and a long tail that curls round
behind and rises into a big white leaf fin. Plan "swimmer". The model is authored in the
reference's own pixel coordinates (see _work01/screen3d.py), so the front matches the concept.
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.abspath(os.path.join(HERE, "..", "..", ".."))
sys.path.insert(0, os.path.join(REPO, ".claude", "skills", "gen3-pokemon-sprites", "scripts"))
sys.path.insert(0, os.path.join(HERE, "_work01"))
from spritekit import Design  # noqa: E402
from model3d import Model  # noqa: E402
from screen3d import Screen  # noqa: E402

d = Design("Seadragon")
d.ramp("blue", tones=["#324a85", "#3571a2", "#51a4d0", "#80c8e8"], has_outline=True)
d.ramp("fin", tones=["#707c89", "#bfccd0", "#fcfcfc"], has_outline=True)
d.ramp("pink", tones=["#d87298", "#fbab97"], has_outline=False)
d.shiny_ramp("blue", tones=["#305a40", "#3a8050", "#58b070", "#90d8a0"])
d.refs = ["dragonair", "lapras", "milotic", "kingdra"]
d.footprint = "none"
d.meta = {"name": "Seadragon", "refs": list(d.refs)}

YAW, ELEV = 58, 6
S = Screen(YAW, ELEV, 69, 30)
P, ROT = S.P, S.rot

m = Model()
for p, r in (("tailfin", "fin"), ("tail", "blue"), ("rearfin", "fin"), ("body", "blue"),
             ("flipfar", "blue"), ("neck", "blue"), ("chestfin", "fin"), ("head", "blue"),
             ("horn", "fin"), ("earfin", "fin"), ("muzzle", "fin"), ("cheekfin", "fin"),
             ("flip", "blue"), ("flipnear", "blue")):
    m.part(p, r)


def oval(part, rx, ry, d, rw, rh, rd, ang=0.0, cuts=None):
    m.ellipsoid(part, P(rx, ry, d), (rw, rh, rd), rot=ROT(ang), cuts=cuts)


def fin(part, pts, width, thick=0.3, profile=(0.6, 1.0, 0.8, 0.0)):
    m.blade(part, [P(*q) for q in pts], width, thick=thick, profile=profile, rot=ROT(0), sharp=True)


# ---- tail: from the hip it curls right and round, rises behind the body, ends in a leaf fin
m.tube("tail", [P(36, 50, -2), P(46, 48.5, -4), P(52.5, 44, -5), P(50.5, 36, -5), P(47.5, 29, -5),
                P(47, 23, -5)], [6.2, 5.2, 4.0, 2.6, 1.9, 1.5])
oval("tailfin", 49.8, 12.5, -5.5, 7.4, 12.5, 1.4, ang=-24)
m.tube("tail", [P(47, 23, -5), P(47.6, 19.5, -3.8), P(48.4, 15.5, -3.6)], [1.9, 1.5, 0.8])   # midrib into the fin
fin("rearfin", [(47, 55, -3), (52, 56, -3), (58, 56.5, -3)], 1.5)

# ---- body: low, lying, belly white on the near side
oval("body", 27.5, 52, 0, 13.5, 8.5, 9, ang=6)
m.paint("belly", "body", "fin", P(23, 54.5, 8), (12.5, 7.5, 8), rot=ROT(4))

# ---- flippers: front one paddling left, rear one down and back towards us, far one hidden
fin("flipnear", [(15, 54, 6), (9, 56.5, 7), (1, 60, 8)], 3.6)
m.paint("flipedge", "flipnear", "fin", P(3, 61.5, 8), (5.5, 2.2, 3))
fin("flip", [(35, 55, 6), (41, 60, 8), (50, 67, 9)], 4.6, profile=(0.7, 1.0, 0.8, 0.0))
m.paint("flipedge2", "flip", "fin", P(43, 66, 9), (8, 2.6, 3), rot=ROT(-35))

# ---- neck: upright, a little thicker at the base
m.tube("neck", [P(26, 50, 0), P(25, 40, 0), P(24, 30, 0), P(25, 22, 0)], [7.6, 6.6, 5.3, 4.8])
m.paint("throat", "neck", "fin", P(19, 46, 6), (4.5, 5, 4))
m.paint("spot", "neck", "pink", P(19.7, 34.5, 5.2), (3.0, 3.0, 3.0))
fin("chestfin", [(17, 36, 5.5), (14, 38, 6.5), (12, 40, 7)], 1.6)
fin("chestfin", [(27, 35, 1), (30.5, 37.5, 1), (33.5, 40, 1)], 1.8)

# ---- head: horn on top, ear fin to the right, cheek fin on the near side, white muzzle left
HC, HR = (26.5, 13, 0), (6.2, 7.2, 6.2)
oval("head", *HC, *HR)
oval("muzzle", 19.5, 18.6, 1.0, 5.6, 3.1, 4.3, ang=-8)
m.cone("horn", P(21.5, 7.5, 0.5), P(19, 1.5, 0.5), 1.8)
fin("earfin", [(29, 10, -2.5), (32, 7, -3), (36.5, 4, -3)], 2.5, profile=(0.7, 1.0, 0.9, 0.2))
fin("cheekfin", [(22, 12, 5), (19, 10.5, 5.8), (15.5, 9, 6.2)], 1.9, profile=(0.8, 1.0, 0.9, 0.3))
m.eye(P(25.6, 15.2, 5.8), h=3, style="iris", iris="pink", dark="blue:1")
m.line([P(14.5, 20.3, 3.5), P(18, 20.5, 4.6), P(20.6, 20.1, 4.4)], "fin:0")       # mouth

d.front3d(m, height=55, plan="swimmer")       # ref 69 px x 0.8
d.back3d(m, plan="swimmer")

if __name__ == "__main__":
    out = sys.argv[1] if len(sys.argv) > 1 else os.path.join(HERE, "seadragon")
    print(d.save(out))
