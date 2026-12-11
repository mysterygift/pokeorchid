#!/usr/bin/env python3
"""Kerbub - water-buffalo calf, basic of the Kerbub -> Sawahorn line (Normal/Ground).

Brief: a stubby slate-grey buffalo calf (kerbau = water buffalo) that wallows in the paddy
mud of Route 311 East. Signature: big ivory crescent horns that curve up into a U over its
head (they sweep back into huge swept horns on Sawahorn). Mud 'socks' on its legs.

    .venv/bin/python dev_scripts/new_species/tosa_demo/rural/kerbub.py
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.abspath(os.path.join(HERE, *[".."] * 4))
sys.path.insert(0, os.path.join(REPO, ".claude/skills/gen3-pokemon-sprites/scripts"))
from spritekit import Design, Transform, blob, ellipse, spiky  # noqa: E402

d = Design("Kerbub")
hide = d.ramp("hide", "#7c88a8", n=4)                 # slate blue-grey buffalo hide
mud = d.ramp("mud", "#9c7048", n=3)                   # paddy mud socks
ivory = d.ramp("ivory", "#e0cca0", n=3)               # horns + muzzle
d.shiny_ramp("hide", "#c89090")                       # shiny: pink albino buffalo
d.shiny_ramp("mud", "#7c6c58")
d.refs = ["phanpy", "mareep", "teddiursa", "miltank"]
d.footprint = "hoof"
d.meta = {
    "name": "Kerbub", "category": "Mud Calf", "types": ["NORMAL", "GROUND"],
    "abilities": ["THICK_FAT", "SAP_SIPPER", "STAMINA"],
    "stats": {"hp": 62, "atk": 62, "def": 58, "spa": 30, "spd": 45, "spe": 35},
    "chain": 2, "stage": 0, "evolves": {"to": "Sawahorn", "level": 22},
    "catchRate": 190, "expYield": 59, "growthRate": "MEDIUM_FAST",
    "eggGroups": ["FIELD", "FIELD"], "genderFemale": 50, "eggCycles": 20,
    "height": 5, "weight": 380, "bodyColor": "GRAY",
    "dex": "It rolls in paddy mud until only its horns\nshow. Kampung children ride the gentle\ncalves to school along the field bunds.\nIt bawls if left out of a mud bath.",
    "biome": "rural", "maps": ["Route311_East"], "levels": [3, 6],
    "role": "early bulky Normal/Ground filler; slow, hits hard (Phanpy/Tepig-like spread)",
    "frontAnim": "ANIM_V_SQUISH_AND_BOUNCE", "backAnim": "BACK_ANIM_V_SHAKE",
    "levelUp": [[1, "TACKLE"], [1, "GROWL"], [4, "MUD_SLAP"], [7, "DEFENSE_CURL"],
                [10, "ROLLOUT"], [13, "HEADBUTT"], [16, "MUD_SHOT"], [19, "WORK_UP"],
                [22, "BULLDOZE"], [25, "TAKE_DOWN"], [29, "REST"], [33, "HORN_LEECH"],
                [37, "DOUBLE_EDGE"], [41, "EARTHQUAKE"]],
    "eggMoves": ["SLACK_OFF", "HORN_ATTACK", "BODY_SLAM", "MUD_SPORT", "ENDURE"],
    "cry": "CRY_MILTANK",
}



def Bl(T, pts):
    return blob(T.pts(pts))


def Sp(T, cx, cy, rx, ry, **k):
    x, y = T.pt(cx, cy)
    return spiky(x, y, rx * T.s, ry * T.s, **k)


def El(T, cx, cy, rx, ry):
    x, y = T.pt(cx, cy)
    return ellipse(x, y, rx * T.s, ry * T.s)


MUDSOCK = dict(spikes=2, depth=0.3, start=200, end=340)

# ------------------------------------------------------------------ front (3/4, facing left)
# sketched at 1.0, shrunk to 2-stage-basic size (~40 px tall)
T = Transform(0.78, anchor=(32, 59))
_ax, _ay = T.pt(24, 42)          # head group is shrunk less: the chibi head stays big
TH = Transform(0.9, anchor=(24, 42), dx=_ax - 24, dy=_ay - 42)
f = d.front()
# tail: thin, rising behind the rump, dark tuft at the tip
f.tube("tail", T.pts([(45, 44), (50, 41), (52, 36)]), T.r([1.4, 1.3, 1.2]), hide)
f.shape("tailtuft", Bl(T, [(52, 37), (50.5, 34), (52, 29), (54.5, 33), (54, 36)]), hide, light=-1)
# far legs (darker), only the lower half shows between the near legs
f.tube("farhind", T.pts([(47, 50), (48, 56)]), T.r(2.8), hide, light=-1)
f.mark("farhind_mud", "farhind", Sp(T, 48, 58, 4, 4, **MUDSOCK), mud, light=-1)
f.tube("farfront", T.pts([(36, 50), (36, 56)]), T.r(2.7), hide, light=-1)
f.mark("farfront_mud", "farfront", Sp(T, 36, 58, 4, 4, **MUDSOCK), mud, light=-1)
# body: round barrel, rump recedes up-right
f.shape("body", Bl(T, [(23, 46), (28, 40), (37, 38), (46, 40), (50, 46), (47, 52), (36, 54), (26, 52)]), hide)
f.mark("saddle", "body", Bl(T, [(34, 39), (40, 37), (47, 39), (49, 43), (45, 43), (43, 46), (41, 43), (37, 44), (35, 42)]), mud)
# near hind leg as a haunch + foot
f.shape("haunch", Bl(T, [(40, 47), (44, 43), (48, 45), (49, 51), (47, 58), (42, 58), (40, 52)]), hide)
f.mark("haunch_mud", "haunch", Sp(T, 44.5, 60, 6, 5, **MUDSOCK), mud)
# near front leg: stubby column under the chest
f.tube("nearfront", T.pts([(29, 49), (29, 57)]), T.r(3.6), hide)
f.mark("nearfront_mud", "nearfront", Sp(T, 29, 59, 5, 4, **MUDSOCK), mud)
# horns first so the head covers their roots: far horn (left, darker) then near horn.
# Buffalo crescent: out sideways, then up, tips curling in.
f.tube("hornfar", TH.pts([(17, 27), (11, 26), (8, 22), (9, 17)]), TH.r([2.6, 2.4, 1.9, 1.0]), ivory, light=-1)
f.tube("hornnear", TH.pts([(26, 26), (33, 25), (37, 21), (36, 16)]), TH.r([3.0, 2.8, 2.2, 1.1]), ivory)
# ears: droop sideways under the horns
f.shape("earfar", Bl(TH, [(15, 31), (9, 30), (7, 33), (12, 34)]), hide, light=-1)
# head: big, round, overlapping the chest
f.shape("head", Bl(TH, [(12, 34), (13, 27), (19, 23), (27, 23), (32, 28), (32, 35), (27, 41), (18, 42)]), hide)
f.shape("forelock", Bl(TH, [(18, 26), (18, 22), (21, 19), (25, 18), (28, 20), (25, 21), (26, 24), (23, 26)]), hide, light=1, line="soft")   # cowlick curl
f.shape("earnear", Bl(TH, [(29, 30), (35, 29), (38, 32), (33, 34)]), hide)
f.mark("earin", "earnear", El(TH, 34, 31.5, 2.5, 1), mud)
# muzzle: broad pale nose pad sticking out lower-left
f.shape("muzzle", Bl(TH, [(9, 37), (11, 33), (18, 33), (22, 37), (19, 42), (12, 42)]), ivory, line="soft")
# face pixels, placed by hand at the final size
f.px(*TH.ipt(10, 36), "black")                                 # far nostril on the contour
x, y = TH.ipt(15, 36)
f.patch(x, y, ["KK"], {"K": "mud:0"})                         # near nostril
x, y = TH.ipt(15, 29)
f.patch(x, y, ["KK", "WK", "KK", "K."], {"K": "black", "W": "white"})          # far eye, narrow
x, y = TH.ipt(22, 28)
f.patch(x, y, [".KK.", "KWKK", "KKKK", "KKKK", ".KK."], {"K": "black", "W": "white"})  # near eye
f.line(TH.pts([(13, 40.5), (15, 41.5), (18, 41.5), (19.5, 40.5)]), "mud:0")    # small smile

# ------------------------------------------------------------------ back (rear 3/4, facing right)
B = Transform(0.8, anchor=(34, 66))
b = d.back()
# from above and behind: the head sits up past the shoulders, turned right; the shoulder hump
# (nearer the camera) overlaps the bottom of the head.
b.tube("hornL", B.pts([(34, 27), (28, 25), (24, 20), (25, 13)]), B.r([3.0, 2.8, 2.2, 1.2]), ivory, light=-1)
b.tube("hornR", B.pts([(49, 25), (55, 22), (59, 17), (57, 10)]), B.r([3.0, 2.8, 2.2, 1.2]), ivory)
b.shape("earL", Bl(B, [(33, 33), (26, 32), (24, 36), (31, 38)]), hide, light=-1)
b.shape("head", Bl(B, [(32, 36), (34, 28), (41, 23), (50, 23), (56, 29), (58, 38), (52, 46), (38, 46)]), hide)
b.shape("forelock", Bl(B, [(40, 28), (40, 24), (43, 21), (47, 20), (50, 22), (47, 23), (48, 27), (44, 29)]), hide, light=1, line="soft")
b.shape("earR", Bl(B, [(55, 33), (61, 32), (63, 36), (57, 38)]), hide)
b.tube("tail", B.pts([(14, 52), (9, 47), (7, 40)]), B.r([1.7, 1.7, 1.5]), hide)
b.shape("tailtuft", Bl(B, [(7, 41), (5, 37), (7, 31), (10, 36), (9, 40)]), hide, light=-1)
b.shape("body", Bl(B, [(8, 60), (11, 49), (21, 42), (33, 41), (44, 43), (54, 44), (60, 50), (61, 68), (8, 68)]), hide)
b.mark("saddle", "body", Bl(B, [(13, 50), (21, 43), (33, 42), (40, 44), (37, 48), (33, 48), (30, 53), (26, 49), (21, 50), (18, 55), (16, 51)]), mud)
b.mark("bodymud", "body", Sp(B, 34, 68, 28, 6, spikes=8, depth=0.4, start=180, end=360), mud)
b.shape("haunch", Bl(B, [(7, 61), (10, 51), (19, 50), (24, 57), (22, 68), (7, 68)]), hide)
b.mark("haunchmud", "haunch", Sp(B, 15, 68, 10, 5, **MUDSOCK), mud)
b.shape("muzzle", Bl(B, [(57, 39), (60, 37), (63, 40), (60, 44)]), ivory, line="soft")
x, y = B.ipt(58, 33)
b.patch(x, y, ["KK", "K."], {"K": "black"})          # sliver of the near eye

if __name__ == "__main__":
    print(d.save(os.path.join(HERE, "kerbub")))
