#!/usr/bin/env python3
"""Walistorm - adult cave swiftlet (Normal/Flying, 2-stage final; evolves from Sarangling at Lv 22).

Brief: Challenger's Trail 1F/2F (Lv 44-50), day; the cave swift flocks that pour out of the
Victory Road caves at dusk. Name: burung walit (Malay: swiftlet) + storm. Role: the line's
fast physical flyer, a late-game Swellow-alike for the trail. Signature carried from the chick:
the golden-white saliva nest - now a crescent collar of hardened nest strands on its chest -
plus the crown cowlick grown into a swept-back crest, and long sickle wings in silhouette.
Stats: Swellow (60/85/60/75/50/125, 455) profile, a little more special bulk, BST 450.

    .venv/bin/python dev_scripts/new_species/tosa_demo/cave/walistorm.py
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.abspath(os.path.join(HERE, *[".."] * 4))
sys.path.insert(0, os.path.join(REPO, ".claude/skills/gen3-pokemon-sprites/scripts"))
from spritekit import Design, Transform, blob, ellipse, poly, spiky, tube  # noqa: E402

d = Design("Walistorm")
# slate swift plumage, darker than the chick. Hand-picked so the outline tone stays a readable
# navy (lum ~45) rather than the near-black the auto ramp gives such a dark base.
down = d.ramp("down", tones=["#283058", "#3c4468", "#58607e", "#7880a0", "#a0a8c0"])
nest = d.ramp("nest", "#ecd8a0", n=3)                 # golden-white nest collar
bib = d.ramp("bib", tones=["#b0b8d0", "#e8e8f0"], has_outline=False)  # pale throat / rump
beak = d.ramp("beak", tones=["#d88028", "#f8b848"], has_outline=False)
d.shiny_ramp("down", tones=["#482818", "#684030", "#9a7050", "#b89070", "#d0b090"])
d.shiny_ramp("nest", "#f0b8c0")
d.refs = ["swellow", "crobat", "pelipper", "skarmory"]
d.footprint = "claw"
d.elevation = 10
d.meta = {
    "name": "Walistorm", "category": "Swiftlet", "types": ["NORMAL", "FLYING"],
    "abilities": ["KEEN_EYE", "INFILTRATOR", "PUNK_ROCK"],
    "stats": {"hp": 60, "atk": 85, "def": 55, "spa": 65, "spd": 60, "spe": 125},
    "chain": 2, "stage": 1,
    "catchRate": 60, "expYield": 162, "growthRate": "MEDIUM_SLOW",
    "eggGroups": ["FLYING", "FLYING"], "genderFemale": 50, "eggCycles": 15,
    "height": 6, "weight": 120, "bodyColor": "GRAY",
    "dex": "Flocks pour out of Challenger's Trail at\n"
           "dusk like black smoke. It flies blind in\n"
           "the dark, clicking its tongue and steering\n"
           "by the echoes off the cave walls.",
    "biome": "cave", "maps": ["ChallengersTrail_1F", "ChallengersTrail_2F"], "levels": [44, 50],
    "role": "fast physical flyer; Swellow-like sweeper for the late trail",
    "frontAnim": "ANIM_V_SLIDE_WOBBLE", "backAnim": "BACK_ANIM_CONVEX_DOUBLE_ARC",
    "levelUp": [[0, "AIR_SLASH"], [1, "PECK"], [1, "GROWL"], [5, "QUICK_ATTACK"],
                [9, "SUPERSONIC"], [12, "GUST"], [15, "DOUBLE_TEAM"], [18, "WING_ATTACK"],
                [21, "ROOST"], [26, "UPROAR"], [31, "AERIAL_ACE"], [36, "AGILITY"],
                [41, "HYPER_VOICE"], [46, "BOOMBURST"], [52, "BRAVE_BIRD"]],
    "eggMoves": ["FEATHER_DANCE", "STEEL_WING", "PURSUIT", "MIRROR_MOVE", "HAZE"],
    "cry": "CRY_SWELLOW",
}

# ------------------------------------------------------------------ front (3/4, flying, facing left)
f = d.front()
# far wing: raised up-left behind the head, darker; primaries stepped on the trailing edge
f.shape("farwing", poly([(28, 20), (20, 11), (11, 5), (1, 1), (5, 7), (8, 7), (9, 11), (13, 11), (14, 15),
                         (18, 16), (20, 22)]), down, line="black", lightfrac=0.4)  # far wing: lit (it faces the light), black overlap line gives the depth
# forked tail, down-right behind the body
f.shape("tail", poly([(40, 42), (51, 49), (58, 58), (52, 54), (52, 61), (45, 52), (38, 48)]), down, light=-1)
# body: teardrop from the chest to the tail
f.shape("body", blob([(18, 36), (26, 29), (37, 30), (46, 37), (50, 46), (43, 51), (31, 49), (21, 44)]), down)
f.mark("rump", "body", blob([(43, 37), (46, 37), (50, 44), (49, 50), (46, 49), (47, 44)]), bib)
# near wing: long sickle swept up and back, primaries stepped on the trailing edge
f.shape("wing", poly([(29, 33), (31, 22), (38, 13), (48, 5), (62, 0), (60, 6), (57, 7), (56, 11), (53, 12),
                      (52, 17), (48, 18), (47, 23), (44, 24), (43, 31), (37, 37)]), down)
f.mark("wingband", "wing", poly([(62, 0), (60, 6), (57, 7), (56, 11), (53, 12), (52, 17), (48, 18), (47, 23),
                                 (44, 24), (43, 31), (40, 29), (43, 19), (51, 9)]), down, light=-1, line="soft")
# head
f.shape("head", blob([(9, 28), (12, 19), (20, 14), (29, 15), (34, 22), (32, 31), (23, 36), (13, 34)]), down, lightfrac=0.34, hi=0.08)
f.mark("throat", "head", blob([(7, 29), (14, 28), (21, 33), (19, 38), (8, 36)]), bib)
# crest: the chick's cowlick grown into one swept-back plume with a notch
f.shape("crest", spiky(27, 15, 9, 6, spikes=3, depth=0.6, start=200, end=330, rot=-20) - blob([(14, 20), (34, 20), (34, 30), (14, 30)]), down)
# nest collar: crescent of hardened strands under the head, tufted lower rim
f.shape("collar", (blob([(13, 35), (21, 37), (29, 35), (34, 30), (37, 34), (32, 41), (22, 43), (14, 40)])
                   | spiky(25, 38, 11, 5, spikes=5, depth=0.45, start=20, end=160)), nest)
f.line([(16, 38), (22, 40), (28, 39), (33, 35)], "nest:1")
f.line([(19, 42), (25, 43)], "nest:1")
# beak: short and wide
f.shape("beak", poly([(10, 25), (4, 27), (10, 29)]), beak)
f.px(9, 28, "beak:0")
# eyes: fierce, golden iris, brow slanting down to the beak, low on the head
f.patch(12, 23, ["K.", "KK", "WK", "IK", "KK"], {"K": "black", "W": "white", "I": "beak:1"})          # far
f.patch(17, 22, ["KK....", ".KKKK.", "KWWIIK", "KWIKKK", "KIIKKK", ".KKKK."],
        {"K": "black", "W": "white", "I": "beak:1"})  # near

# ------------------------------------------------------------------ back (from behind/above, facing right)
b = d.back()
# far wing: up-right, smaller, darker
b.shape("farwing", poly([(40, 34), (46, 24), (54, 14), (62, 6), (61, 12), (59, 13), (58, 17), (56, 18), (54, 23),
                         (51, 24), (48, 32), (45, 38)]), down, light=-1)
# tail fork at the lower left (near side)
b.shape("tail", poly([(26, 48), (14, 54), (6, 62), (13, 58), (12, 64), (22, 58), (30, 54)]), down, light=-1)
b.shape("body", blob([(19, 50), (24, 40), (34, 34), (45, 36), (49, 45), (45, 55), (32, 60), (21, 58)]), down)
b.mark("rump", "body", blob([(16, 50), (22, 46), (27, 50), (24, 58), (16, 58)]), bib)
# near wing: big, up-left, primaries stepped on the trailing edge
b.shape("wing", poly([(34, 44), (26, 36), (16, 24), (8, 13), (0, 3), (7, 5), (9, 9), (13, 9), (15, 13), (19, 13),
                      (22, 19), (26, 19), (30, 26), (37, 30), (42, 40)]), down)
b.mark("wingband", "wing", poly([(1, 4), (6, 6), (8, 9), (12, 9), (14, 14), (18, 14), (21, 20), (25, 20), (29, 27),
                                 (36, 32), (34, 35), (22, 24), (10, 12)]), down, light=-1, line="soft")
# head, turned right: sliver of beak, eye corner and throat on the right
b.shape("crest", spiky(41, 22, 9, 6, spikes=3, depth=0.6, start=210, end=340, rot=20), down)
b.shape("head", blob([(35, 34), (37, 26), (44, 20), (53, 21), (58, 28), (56, 36), (47, 40), (38, 40)]), down)
b.mark("throat", "head", blob([(53, 33), (60, 30), (60, 39), (51, 40)]), bib)
b.shape("collar", (blob([(36, 39), (45, 41), (55, 37), (58, 41), (50, 46), (39, 45)])
                   | spiky(47, 43, 10, 4, spikes=4, depth=0.45, start=20, end=160)), nest)
b.shape("beak", poly([(57, 27), (62, 29), (57, 31)]), beak)
b.patch(54, 25, ["KK", "WK", "IK", "K."], {"K": "black", "W": "white", "I": "beak:1"})

if __name__ == "__main__":
    print(d.save(os.path.join(HERE, "walistorm")))
