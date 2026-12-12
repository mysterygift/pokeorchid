#!/usr/bin/env python3
"""08 Fish: Gen 3 conversion of the owner concept refs/08_fish.png.

    .venv/bin/python dev_scripts/new_species/ref_batch1/fish_3d.py

Pale blue fish swimming level to the left with its mouth gaping open. It has a big round head,
a pale crest on the brow, a big white eye, a pale dorsal fan, a striped far fin, a pale fan tail
fin, a thin pelvic fin, and a round ball with a ring marking hanging low behind the body on a
thin curling stalk. Plan "swimmer". The model is
authored in the reference's pixel coordinates (see _work01/screen3d.py).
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

d = Design("Fish")
d.ramp("skin", tones=["#295a83", "#628ba4", "#8bacbd", "#b4ded5", "#d5f6f6"], has_outline=True)
d.ramp("belly", tones=["#4e8c80", "#83c5b4", "#b0e4d4"], has_outline=True)
d.ramp("mouth", tones=["#4a1818", "#7b2929"], has_outline=False)
d.ramp("eyew", tones=["#d0d0d8", "#fdfdfd"], has_outline=False)
d.ramp("ringc", tones=["#1c4470", "#295a83"], has_outline=False)
d.color("pupil", "#87828a")
d.shiny_ramp("skin", tones=["#7a4a20", "#b07a40", "#d0a060", "#f0d090", "#f8f0c8"])
d.refs = ["remoraid", "luvdisc", "goldeen", "chinchou"]
d.footprint = "none"
d.meta = {"name": "Fish", "refs": list(d.refs), "chain": 2, "stage": 0}

S = Screen(58, 6, 32, 18)
P, ROT = S.P, S.rot

m = Model()
for p, r in (("farfin", "skin"), ("tailfan", "skin"), ("ball", "skin"), ("stalk", "skin"),
             ("body", "skin"), ("dorsal", "skin"), ("head", "skin"), ("crest", "skin"),
             ("pelvic", "skin")):
    m.part(p, r)


def oval(part, rx, ry, dd, rw, rh, rd, ang=0.0):
    m.ellipsoid(part, P(rx, ry, dd), (rw, rh, rd), rot=ROT(ang))


def fin(part, pts, width, thick=0.3, profile=(0.6, 1.0, 0.8, 0.0)):
    m.blade(part, [P(*q) for q in pts], width, thick=thick, profile=profile, rot=ROT(0), sharp=True)


# ---- far fins (behind the body): a striped blue-grey fin rising off the back
fin("farfin", [(19, 13, -4), (22.5, 9, -4), (25.5, 4.5, -4)], 3.0, profile=(0.7, 1.0, 0.9, 0.4))
m.paint("stripe", "farfin", "ringc", P(22.5, 8.5, -4), (0.8, 3.5, 3), rot=ROT(-40))

# ---- body: a level, rounded fish shape, teal belly below, ending in a pale fan tail fin
oval("body", 18.5, 12.5, 0, 7.4, 6.6, 5.6, ang=-4)
m.paint("bellyp", "body", "belly", P(16, 18.5, 4), (8, 4.0, 6), rot=ROT(-6))
fin("tailfan", [(23.5, 10.5, 0), (28.5, 8.5, 0), (34.5, 6.5, 0)], 3.8, profile=(0.4, 0.9, 1.0, 0.7))
fin("dorsal", [(17.5, 7.5, 0), (17.5, 4.5, 0), (18, 2.2, 0)], 3.4, profile=(1.0, 1.0, 0.9, 0.6))
fin("pelvic", [(15, 17.5, 3.5), (14.8, 23, 4.0), (15.5, 27.5, 4.0)], 1.6)

# ---- tail-ball: hangs low behind the body on a thin stalk curling down, a gap under the body
m.tube("stalk", [P(22.5, 16, -1), P(25, 18, -1.5), P(26, 21, -1.5), P(27, 24, -1.5)],
       [2.0, 1.6, 1.5, 1.5])
BC, BR = (29, 25.2, -1.5), (5.6, 5.4, 5.0)
oval("ball", *BC, *BR)
m.paint("ring", "ball", "ringc", P(29, 25.2, 3.0), (3.2, 3.2, 2.2))
m.paint("ringin", "ball", "belly", P(29, 25.2, 3.8), (1.9, 1.9, 1.8))
m.paint("ringb", "ball", "ringc", P(30.5, 25.2, -6.0), (3.0, 3.0, 2.0))   # the marking shows behind too

# ---- head: big and round, crest sweeping up off the brow, mouth gaping open to the left
HC, HR = (8.6, 10.2, 0), (8.6, 8.2, 7.0)
oval("head", *HC, *HR)
m.cut("head", P(0.9, 11.5, 0), (-1.0, 0.0, 0.0))                 # flat mouth face
m.paint("headbelly", "head", "belly", P(8, 17.5, 4), (7.5, 3.0, 5))
fin("crest", [(8.5, 4, 1), (6.5, 1.5, 1), (5, -0.8, 1)], 3.4, thick=0.4, profile=(1.0, 0.9, 0.6, 0.0))
m.paint("gape", "head", "mouth", P(0.9, 11.6, 2.0), (2.4, 4.6, 5.0))
m.dot(P(3.4, 8.6, 5.0), "white")                                    # teeth
m.dot(P(3.2, 14.6, 5.0), "white")
# the concept's eye is a big round white disc with a grey pupil: painted, not an eye stamp
m.paint("eyering", "head", "ringc", P(9.6, 9.4, 6.8), (3.9, 3.9, 2.8))
m.paint("eyewhite", "head", "eyew", P(9.6, 9.4, 7.0), (3.0, 3.0, 2.6))
m.dot(P(9.6, 9.2, 7.6), "pupil")
m.dot(P(9.6, 10.4, 7.5), "pupil")

d.front3d(m, height=28, plan="swimmer")       # basic of 2: inside the vanilla 28-50 band
d.back3d(m, plan="swimmer")

if __name__ == "__main__":
    out = sys.argv[1] if len(sys.argv) > 1 else os.path.join(HERE, "fish")
    print(d.save(out))
