#!/usr/bin/env python3
"""20 Bubblemonkey: Gen 3 conversion of the owner concept refs/20_bubblemonkey.png.

    .venv/bin/python dev_scripts/new_species/ref_batch1/bubblemonkey_3d.py

Pink monkey sitting, with a round face, a muzzle, tiny eyes and a blue nose, framed by a ring of
blue bubble balls. It wears a red bib and red shorts, its feet are blue bubble balls with pink
soles, and its thin tail ends in a bubble. Plan "biped". The model is authored in the
reference's pixel coordinates (see _work01/screen3d.py).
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

d = Design("Bubblemonkey")
d.ramp("bubble", tones=["#313962", "#31739c", "#4a9cd5", "#78c4f0"], has_outline=True)
d.ramp("pink", tones=["#5a394a", "#c87777", "#eeac9c", "#f6d5c5"], has_outline=True)
d.ramp("red", tones=["#94416a", "#c84a5a", "#ee5a62"], has_outline=True)
d.shiny_ramp("bubble", tones=["#5a3162", "#8c3c9c", "#c060d0", "#f0a8ff"])
d.refs = ["aipom", "azurill", "spheal", "jynx"]
d.footprint = "none"
d.meta = {"name": "Bubblemonkey", "refs": list(d.refs)}

S = Screen(30, 4, 45, 20)
P, ROT = S.P, S.rot

m = Model()
for p, r in (("tailball", "bubble"), ("body", "pink"), ("shorts", "red"),
             ("bib", "red"), ("head", "pink"), ("muzzle", "pink"), ("foot", "bubble"),
             ("footn", "bubble")):
    m.part(p, r)
for i in range(7):                    # one part per bubble, so Gen 3 lines separate them
    m.part("ring%d" % i, "bubble")


def ball(part, rx, ry, dd, r, rw=None):
    m.ellipsoid(part, P(rx, ry, dd), (rw or r, r, r), rot=ROT(0))


# ---- tail: a thin line out to the right, ending in a bubble
ball("tailball", 34.3, 33.6, -3, 3.4)
m.line([P(21, 37.5, -1), P(26, 36.5, -2), P(31.0, 35, -3)], "black")

# ---- body: sitting pink body, red shorts, blue bubble feet with pink soles
m.ellipsoid("body", P(14, 31.5, 0), (6.6, 5.0, 5.4), rot=ROT(0))
m.ellipsoid("shorts", P(13, 37, 0), (6.2, 4.2, 5.6), rot=ROT(0))
ball("foot", 4.6, 37.5, 3, 5.0)
ball("footn", 18.6, 39, 3.5, 5.0)
m.paint("sole", "foot", "pink", P(5, 39.5, 7), (1.6, 2.2, 2.4))
m.paint("solen", "footn", "pink", P(17.6, 40.5, 7.5), (2.0, 2.2, 2.4))

# ---- the ring of bubble balls behind and around the face
RING = ((16, 5.2, -3, 4.9), (25.6, 9.2, -4, 5.1), (7.6, 7.8, -3, 4.5), (27.0, 21, -4, 5.6),
        (24.4, 28.5, -4, 4.7), (3.8, 16.8, -1, 4.3), (4.8, 25.5, -1, 3.9))
for i, (x, y, dd, r) in enumerate(RING):
    ball("ring%d" % i, x, y, dd, r)

# ---- red bib under the chin
m.ellipsoid("bib", P(12, 25.8, 1), (9.2, 3.0, 6.0), rot=ROT(-4))

# ---- head: round pink face, muzzle, tiny eyes, blue nose
HC = (13.2, 17.5, 1)
m.ellipsoid("head", P(*HC), (9.2, 8.8, 7.0), rot=ROT(0))
m.ellipsoid("muzzle", P(12.8, 21.8, 5.5), (6.4, 3.4, 3.2), rot=ROT(0))
m.eye(P(10.2, 15.4, 7.6), h=2, style="dot", dark="pink:0")
m.eye(P(16.6, 16.0, 7.4), h=2, style="dot", dark="pink:0")
m.dot(P(12.2, 19.2, 8.2), "bubble:2")                                  # blue nose
m.dot(P(13.2, 19.2, 8.2), "bubble:1")
# the concept's muzzle is drawn with a dark "moustache" line over it and a wide mouth below
m.line([P(6.5, 20.6, 6.8), P(9.5, 19.4, 7.8), P(12.0, 19.9, 8.4), P(14.5, 19.4, 8.2), P(17.5, 20.2, 7.2)], "pink:0")
m.line([P(8.5, 23.0, 7.6), P(12.8, 23.8, 8.3), P(17.0, 23.0, 7.4)], "pink:0")     # mouth

d.front3d(m, height=36, plan="biped")         # ref 45 px x 0.8
d.back3d(m, plan="biped")

if __name__ == "__main__":
    out = sys.argv[1] if len(sys.argv) > 1 else os.path.join(HERE, "bubblemonkey")
    print(d.save(out))
