#!/usr/bin/env python3
"""Biawrath - final stage of the Biawet line (Water/Dark), evolves from Biawet at Lv 22.

Brief: the grown storm-drain monitor. It patrols the canals and drains around Changu Airport
(Route 306, Lv 24-28, at night) and rears up into a tripod stance on its hind legs and tail to
face rivals, puffing out a yellow throat pouch. Role: mid-game physical bruiser / revenge killer
(Stakeout) for the airport route. Signature (silhouette): the same banded question-mark tail as
Biawet, now huge and propping it up, plus the rearing tripod stance with the gaping jaw.
Refs: Feraligatr / Croconaw (rearing reptile biped), Charmeleon (3/4 biped with tail).
Stats: Feraligatr's shape scaled to a 2-stage final: Atk/Spe like Mightyena-plus, BST 460
(2-stage final median 467). Gain +170 over Biawet.
"""
import os
import sys

REPO = os.path.abspath(os.path.join(os.path.dirname(__file__), *[".."] * 4))
sys.path.insert(0, os.path.join(REPO, ".claude/skills/gen3-pokemon-sprites/scripts"))
from spritekit import Design, Transform, blob, ellipse, poly, spiky  # noqa: E402

OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "biawrath")

d = Design("Biawrath")
sk = d.ramp("skin", tones=["#244838", "#386c58", "#4e9074", "#74b08c", "#a8d0a0"])  # line family
yl = d.ramp("yel", "#e8c040", n=3, outline=False)
d.color("eye", "#202028")
d.color("tongue", "#e05878")
mo = d.ramp("mouth", tones=["#a03048", "#d06078"], has_outline=False)
d.shiny_ramp("skin", tones=["#402860", "#604880", "#8068a0", "#a088b8", "#c8b0d0"])
d.shiny_ramp("yel", "#e8a060", outline=False)
d.refs = ["croconaw", "feraligatr", "charmeleon", "kecleon"]
d.footprint = "claw"
d.meta = {
    "name": "Biawrath", "category": "Drain Lizard", "types": ["WATER", "DARK"],
    "abilities": ["SWIFT_SWIM", "STAKEOUT", "STRONG_JAW"],
    "stats": {"hp": 82, "atk": 105, "def": 72, "spa": 50, "spd": 62, "spe": 89},
    "chain": 2, "stage": 1,
    "catchRate": 75, "expYield": 165, "growthRate": "MEDIUM_FAST",
    "eggGroups": ["WATER_1", "MONSTER"], "genderFemale": 50, "eggCycles": 20,
    "height": 18, "weight": 680, "bodyColor": "GREEN",
    "dex": ("It rears up on its hind legs and tail and\n"
            "puffs out its throat to stare down a foe.\n"
            "Ground crews at Changu Airport halt the\n"
            "planes when one suns itself on the tarmac."),
    "biome": "city", "maps": ["Route306"], "levels": [24, 28],
    "role": "Route 306 night bruiser: Atk/Spe physical attacker, Stakeout revenge killer",
    "frontAnim": "ANIM_GROW_VIBRATE", "backAnim": "BACK_ANIM_JOLT_RIGHT",
    "levelUp": [[1, "TACKLE"], [1, "LEER"], [1, "WATER_GUN"], [1, "BITE"],
                [11, "MUD_SLAP"], [15, "AQUA_JET"], [19, "SWAGGER"], [22, "SLAM"],
                [24, "AQUA_TAIL"], [29, "CRUNCH"], [34, "SUCKER_PUNCH"], [39, "LIQUIDATION"],
                [44, "BULK_UP"], [50, "THRASH"]],
    "eggMoves": ["POISON_FANG", "DIG", "BEAT_UP", "FLAIL", "AQUA_RING"],
    "cry": "CRY_FERALIGATR",
}

E = {"K": "eye", "W": "white", "Y": "yel:2", "T": "tongue"}


def claws(pose, part, xs, side="down"):
    """White claw tips poking through the outline below (or above) a foot / hand."""
    m = pose.part(part).mask
    for x in xs:
        ys = [y for y in range(64) if m.get(x, y)]
        if ys:
            pose.px(x, max(ys) + 1 if side == "down" else min(ys) - 1, "white")


# ------------------------------------------------------------------ front (faces left, rearing)
f = d.front()
# the big banded tail sweeps out behind on the right and curls up: it props the body up
f.tube("tail", [(38, 52), (47, 57), (55, 54), (59, 46), (58, 38), (54, 33), (50, 36), (51, 41), (55, 41)],
       [4.6, 5, 5, 4.6, 4, 3.2, 2.6, 2, 1.4], sk)
f.mark("tband0", "tail", ellipse(51, 56, 1.8, 7, rot=-30), yl)
f.mark("tband1", "tail", ellipse(59, 47, 7, 1.8, rot=-15), yl)
f.mark("tband2", "tail", ellipse(55, 34, 1.8, 6, rot=40), yl)
# far limbs (darker): far arm reaches forward under the near arm
f.tube("farleg", [(41, 48), (44, 55), (47, 59)], [3.6, 3.2, 2.8], sk, light=-1)
f.tube("fararm", [(30, 44), (22, 48), (16, 45)], [3, 2.6, 2.4], sk, light=-1)
# dorsal crest: Biawet's crown spot grown into a row of scale spikes down the neck
f.shape("crest", spiky(35, 20, 10, 14, spikes=5, depth=0.6, start=-100, end=40), sk)
f.mark("crestY", "crest", spiky(35, 20, 10, 14, spikes=5, depth=0.6, start=-100, end=40) - ellipse(35, 20, 6.5, 10), yl)
# torso, leaning forward-left
f.shape("body", blob([(24, 30), (30, 24), (38, 24), (44, 30), (46, 42), (43, 52), (35, 56), (27, 52), (23, 41)]), sk)
f.mark("belly", "body", ellipse(28, 43, 5.5, 12, rot=12), yl)
f.mark("bband", "body", ellipse(41, 39, 1.8, 9, rot=-20), yl)
# near leg: big thigh + flat clawed foot stepping forward
f.shape("thigh", blob([(30, 44), (37, 41), (43, 46), (42, 54), (35, 57), (29, 53)]), sk)
f.tube("foot", [(34, 56), (26, 59)], [3.2, 2.6], sk)
# head: mouth open on a pink gape, yellow lower jaw swelling into the throat pouch
f.shape("gape", poly([(6, 20), (32, 17), (32, 26), (9, 26)]), mo, cast=False)
f.shape("jaw", blob([(7, 26), (12, 24), (22, 25), (31, 22), (36, 27), (34, 34), (25, 37), (17, 34), (10, 29)]), yl)
f.shape("head", blob([(3, 17), (7, 12), (14, 8), (23, 6), (31, 8), (36, 14), (34, 20), (27, 21),
                      (18, 20), (10, 21), (4, 20)]), sk)
f.mark("crown", "head", ellipse(27, 7, 4, 1.4), yl)
# near arm in front of the chest, claws forward
f.tube("arm", [(34, 32), (30, 41), (21, 39)], [3.6, 3.2, 2.8], sk)
# face pixels
f.px(4, 15, "skin:0")                                          # nostril
f.patch(11, 11, [".K", "KK", "WK", "KK"], E)                          # far eye, squashed on the snout
f.patch(17, 9, ["....KKK", "..KKKK.", "KKWWYK.", "KWYYKK.", "KYYKKK.", ".KKKK.."], E)   # near eye, brow to the nose
for x in (8, 13, 18):                                          # fangs on the upper jaw
    f.px(x, 21, "white")
    f.px(x + 1, 21, "white")
    f.px(x, 22, "white")
f.patch(1, 22, ["T...", ".TTT", "T..."], E)                     # forked tongue out of the gape
claws(f, "arm", [18, 20], side="up")
claws(f, "fararm", [13, 15], side="up")
claws(f, "foot", [23, 25, 27])
claws(f, "farleg", [47])

# ------------------------------------------------------------------ back (faces right, away)
b = d.back()
b.tube("tail", [(30, 60), (16, 60), (6, 50), (5, 37), (10, 29), (16, 31), (16, 37), (12, 39)],
       [7, 7, 6.6, 6, 5, 4, 3, 2], sk)
b.mark("tband0", "tail", ellipse(9, 54, 9, 2.4, rot=40), yl)
b.mark("tband1", "tail", ellipse(5, 41, 7, 2.4, rot=0), yl)
b.shape("body", blob([(18, 62), (21, 46), (30, 32), (44, 30), (54, 38), (58, 54), (56, 66), (18, 66)]), sk)
b.mark("band1", "body", ellipse(28, 46, 2.6, 12, rot=-50), yl)
b.mark("band2", "body", ellipse(40, 58, 2.6, 13, rot=-50), yl)
b.shape("haunch", blob([(15, 62), (19, 52), (28, 55), (27, 66), (15, 66)]), sk)
b.tube("arm", [(52, 44), (59, 49), (62, 43)], [4.2, 3.8, 3.2], sk)
# nuchal crest at the nape, poking up-left between the head and the shoulders
# (drawn behind the body with an explicit z, so only the spikes show above the back)
CR = spiky(36, 32, 13, 12, spikes=5, depth=0.6, start=165, end=300)
b.shape("crest", CR, sk, z=3.5)
b.mark("crestY", "crest", CR - ellipse(36, 32, 9, 8), yl, z=3.6)
b.shape("jaw", blob([(52, 31), (59, 29), (63, 27), (63, 34), (57, 36), (51, 35)]), yl)
b.shape("head", blob([(35, 28), (38, 19), (46, 14), (54, 14), (60, 18), (63, 23), (63, 28), (57, 32),
                      (44, 33)]), sk)
b.mark("crown", "head", ellipse(47, 16, 5, 1.6), yl)
b.patch(59, 19, ["KK", "WK", "KK"], E)                          # sliver of the near eye
b.px(61, 28, "white")
b.px(62, 28, "white")
claws(b, "arm", [61, 63], side="up")

if __name__ == "__main__":
    print(d.save(OUT))
