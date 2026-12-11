#!/usr/bin/env python3
"""Sarangling - cave swiftlet chick sitting in its edible saliva nest (Normal/Flying, 2-stage basic).

Brief: Damp Path (Lv 5-9) and Mt. Batok 1F/2F (Lv 12-17), day. Riffs on the edible-nest
swiftlet (burung walit) whose saliva nests are harvested from Malaysian caves; Timah's old
nest traders. Role: the regional early bird Tosa's rookie routes lack, in the cave slot that
Zubat holds in Hoenn. Evolves at Lv 22 into Walistorm (met wild on Challenger's Trail).
Signature: the golden-white saliva nest cup it never leaves (Lotad's-lily-pad logic) plus a
down tuft - both read in silhouette.
Stats: Taillow-like (40/55/30/30/30/85) speed profile, a touch bulkier, BST 265.

    .venv/bin/python dev_scripts/new_species/tosa_demo/cave/sarangling.py
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.abspath(os.path.join(HERE, *[".."] * 4))
sys.path.insert(0, os.path.join(REPO, ".claude/skills/gen3-pokemon-sprites/scripts"))
from spritekit import Design, Transform, blob, ellipse, poly, spiky  # noqa: E402

d = Design("Sarangling")
down = d.ramp("down", "#707898")                      # dusky blue-grey down
nest = d.ramp("nest", "#ecd8a0", n=3)                 # golden-white saliva nest
bib = d.ramp("bib", tones=["#b0b8d0", "#e8e8f0"], has_outline=False)  # pale chest ruff (auto ramps need n>=3)
beak = d.ramp("beak", tones=["#d88028", "#f8b848"], has_outline=False)
d.shiny_ramp("down", "#b88a60")                        # shiny: cocoa-brown chick
d.shiny_ramp("nest", "#f0b8c0")                        # rosy "red nest" (the prized blood nest)
d.refs = ["natu", "taillow", "swablu", "pidgey"]
d.footprint = "none"
d.meta = {
    "name": "Sarangling", "category": "Nestling", "types": ["NORMAL", "FLYING"],
    "abilities": ["KEEN_EYE", "INFILTRATOR", "PUNK_ROCK"],
    "stats": {"hp": 40, "atk": 45, "def": 35, "spa": 35, "spd": 40, "spe": 70},
    "chain": 2, "stage": 0, "evolves": {"to": "Walistorm", "level": 22},
    "catchRate": 200, "expYield": 54, "growthRate": "MEDIUM_SLOW",
    "eggGroups": ["FLYING", "FLYING"], "genderFemale": 50, "eggCycles": 15,
    "height": 2, "weight": 8, "bodyColor": "GRAY",
    "dex": "It never leaves the cup nest its parents\n"
           "spun from their own saliva. Nest traders\n"
           "in old Timah once paid a fortune for one,\n"
           "so it shrieks at anyone who comes close.",
    "biome": "cave", "maps": ["DampPath", "MtBatok_1F", "MtBatok_2F"], "levels": [5, 17],
    "role": "regional early bird (cave slot); fast and frail, evolves Lv 22",
    "frontAnim": "ANIM_V_SQUISH_AND_BOUNCE", "backAnim": "BACK_ANIM_V_SHAKE",
    "levelUp": [[1, "PECK"], [1, "GROWL"], [5, "QUICK_ATTACK"], [9, "SUPERSONIC"],
                [12, "GUST"], [15, "DOUBLE_TEAM"], [18, "WING_ATTACK"], [21, "ROOST"],
                [24, "UPROAR"], [27, "AERIAL_ACE"], [30, "AGILITY"], [33, "HYPER_VOICE"],
                [36, "BRAVE_BIRD"]],
    "eggMoves": ["FEATHER_DANCE", "STEEL_WING", "PURSUIT", "MIRROR_MOVE", "HAZE"],
    "cry": "CRY_TAILLOW",
}

# ------------------------------------------------------------------ front (3/4, facing left)
# sketched at a comfortable size, shrunk to 2-stage-basic size (front ~37 px tall)
T = Transform(0.8, anchor=(31, 56))
P = T.pts
f = d.front()
# nest interior / back rim (seen from slightly above), darker
f.shape("nestback", blob(P([(13, 44), (20, 40), (32, 39), (44, 40), (50, 44), (44, 46), (20, 46)])), nest, light=-1)
# far wing, raised up-left behind the head (darker)
f.shape("farwing", blob(P([(18, 31), (13, 26), (10, 20), (12, 18), (14, 21), (16, 19), (18, 24), (22, 29)])), down, light=-1)
# body / head: one big round chick
f.shape("body", blob(P([(16, 34), (17, 25), (24, 19), (34, 18), (42, 23), (45, 33), (42, 43), (30, 46), (19, 44)])), down)
# down cowlick on the crown (signature 2), swept back
f.shape("tuft", spiky(*T.pt(33, 19), *T.r([6, 6]), spikes=3, depth=0.75, start=190, end=350, rot=10), down, line="soft")
# fluffy pale chest ruff
f.shape("ruff", spiky(*T.pt(23, 39), *T.r([8, 7]), spikes=4, depth=0.4, start=0, end=180, rot=10)
        & blob(P([(14, 32), (30, 32), (31, 48), (14, 48)])), bib, line="soft")
# near wing, raised and flapping out to the right
f.shape("wing", blob(P([(38, 35), (41, 28), (45, 22), (48, 18), (50, 21), (52, 20), (52, 24), (54, 26), (49, 31), (44, 36)])), down)
f.line([T.ipt(48, 24), T.ipt(50, 26)], "down:1")
# nest front wall: covers the chick's lower half
f.shape("nest", blob(P([(12, 44), (24, 47), (32, 47.5), (42, 47), (51, 44), (49, 51), (40, 56), (24, 56), (15, 51)])), nest)
for pts in ([(16, 49), (22, 51), (29, 51)], [(34, 51), (41, 50), (47, 48)], [(22, 54), (28, 53), (35, 54)]):
    f.line([T.ipt(*p) for p in pts], "nest:1")
# beak: open in a cheep, sticking out of the left contour
f.shape("beak", poly(P([(18, 29), (13, 30), (8, 32), (15, 33), (9, 35), (13, 37), (18, 37)])), beak)
f.patch(*T.ipt(13, 33), ["KK"], {"K": "nest:0"})        # open gape
f.patch(*T.ipt(18, 32), ["Y", "Y"], {"Y": "beak:1"})    # yellow gape flange at the mouth corner
# far eye: narrow, against the beak; near eye: full, glint top-left (kept big after the shrink)
f.patch(*T.ipt(18.5, 27), ["KK", "WK", "KK", "KK"], {"K": "black", "W": "white"})
f.patch(*T.ipt(24.5, 26), [".KKK.", "KWWKK", "KWKKK", "KKKKK", "KKKKK", ".KKK."], {"K": "black", "W": "white"})

# ------------------------------------------------------------------ back (from behind, facing right)
b = d.back()
B = Transform(0.98, anchor=(32, 62))
b.shape("nestback", blob(B.pts([(10, 46), (20, 41), (32, 40), (46, 41), (54, 46), (46, 48), (18, 48)])), nest, light=-1)
b.shape("farwing", blob(B.pts([(41, 33), (45, 26), (48, 22), (50, 25), (51, 23), (50, 29), (47, 35)])), down, light=-1)
b.shape("body", blob(B.pts([(15, 35), (18, 26), (25, 21), (35, 20), (43, 24), (47, 33), (46, 42), (38, 48), (24, 48), (17, 44)])), down)
b.mark("cap", "body", blob(B.pts([(17, 30), (22, 20), (38, 18), (46, 25), (42, 30), (30, 32), (20, 35)])), down, light=-1)
b.mark("rump", "body", blob(B.pts([(18, 41), (30, 39), (44, 40), (44, 50), (18, 50)])), bib)
b.shape("tuft", spiky(*B.pt(30, 21), *B.r([6, 6]), spikes=3, depth=0.75, start=190, end=350, rot=-10), down, line="none")
b.shape("wing", blob(B.pts([(22, 32), (18, 27), (14, 22), (12, 18), (10, 21), (8, 21), (9, 26), (12, 31), (17, 35), (21, 36)])), down)
b.line([B.ipt(11, 24), B.ipt(14, 27)], "down:1")
# sliver of cheek ruff + beak tip + eye corner at the right
b.mark("cheek", "body", ellipse(*B.pt(47, 36), *B.r([4, 5])), bib)
b.shape("beak", poly(B.pts([(45, 30), (52, 32), (45, 35)])), beak)
ex, ey = B.ipt(43.5, 28)
b.patch(ex, ey, ["KK", "WK", "KK"], {"K": "black", "W": "white"})
b.shape("nest", blob(B.pts([(8, 46), (20, 49), (32, 49.5), (44, 49), (56, 46), (54, 53), (44, 58), (20, 58), (11, 53)])), nest)

if __name__ == "__main__":
    print(d.save(os.path.join(HERE, "sarangling")))
