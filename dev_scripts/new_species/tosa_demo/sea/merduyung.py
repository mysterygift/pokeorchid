#!/usr/bin/env python3
"""Merduyung: the grown dugong (Water/Fairy), final stage of the Moolaut -> Merduyung line.

    .venv/bin/python dev_scripts/new_species/tosa_demo/sea/merduyung.py

Brief: Moolaut evolves at Lv 36; Merduyung is not met in the wild (a calm, rare sight that
players raise). It is the "duyung" of Malay sailors' mermaid stories: it rears up out of the
water on its fluke, and its crown sprig has grown into long streaming seagrass hair.
Signature: the seagrass mane flowing back over its shoulders (Moolaut's sprig, exaggerated),
plus the mermaid fluke. Keeps the lavender hide, cream snout disc and blush of Moolaut.
Body plan: upright rearing sea-mammal (refs Dewgong, Sealeo, Lapras), front 3/4 facing left.
Stats: Moolaut's profile scaled; HP/SpD wall with usable SpA, like a slower, bulkier Lanturn.
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.abspath(os.path.join(HERE, "..", "..", "..", ".."))
sys.path.insert(0, os.path.join(REPO, ".claude", "skills", "gen3-pokemon-sprites", "scripts"))
from spritekit import Design, Transform, blob, ellipse  # noqa: E402

d = Design("Merduyung")
skin = d.ramp("skin", "#a898c0")                        # same hide as Moolaut
cream = d.ramp("cream", "#f0e0c8", n=3, outline=False)
grass = d.ramp("grass", "#60b050", n=3, outline=True)
d.color("pink", "#f090a8")
d.shiny_ramp("skin", "#80b8c8")
d.shiny_ramp("grass", "#d86070")
d.refs = ["dewgong", "sealeo", "lapras", "milotic"]
d.footprint = "none"

# ------------------------------------------------------------------ front (3/4, facing left)
T = Transform(0.88, anchor=(30, 61))
P = T.ipt
f = d.front()
# Reclining mermaid pose (a U, like Dewgong): head raised high at the left, body lying along the
# ground, tail sweeping up at the right into a crescent fluke; hair streams back between them.
# mermaid tail first (behind the body), fluke at the upper right
f.tube("tail", T.pts([(38, 53), (49, 52), (55, 45), (56, 36)]), T.r([8, 6.5, 5, 3.5]), skin)
f.shape("fluke", blob(T.pts([(54, 38), (51, 31), (47, 25), (52, 26), (56, 31), (60, 25), (63, 24), (61, 31), (58, 38)])), skin)
# far flipper lifted behind on the left, darker
f.shape("farflip", blob(T.pts([(17, 41), (11, 39), (6, 34), (8, 32), (14, 35), (20, 37)])), skin, light=-1)
# body: chest raised at the left, lying along the ground to the right
f.shape("body", blob(T.pts([(15, 36), (21, 28), (30, 27), (38, 33), (45, 42), (50, 48), (48, 56), (38, 60), (24, 60), (15, 54), (12, 45)])), skin)
f.mark("belly", "body", ellipse(*T.pt(23, 47), *T.r([7, 12])), cream)
# near flipper braced on the ground at the right flank
f.shape("nearflip", blob(T.pts([(33, 45), (40, 46), (47, 53), (46, 58), (39, 56), (33, 51)])), skin)
# seagrass hair: separate ribbons stream back from behind the head and lie over the back
f.tube("hair2", T.pts([(30, 15), (37, 17), (39, 24), (37, 31), (40, 37), (44, 39)]), T.r([2.4, 2.4, 2.2, 2.0, 1.4, 0.6]), grass, light=-1)
f.tube("hair1", T.pts([(29, 11), (37, 9), (44, 13), (45, 21), (43, 28), (46, 34), (51, 36)]), T.r([2.4, 2.6, 2.6, 2.4, 2.2, 1.4, 0.6]), grass)
f.tube("hair3", T.pts([(27, 8), (33, 3), (41, 2), (48, 5), (52, 11), (53, 18), (56, 22)]), T.r([2.0, 2.4, 2.4, 2.2, 1.8, 1.2, 0.6]), grass)
# head held high over the chest
f.shape("head", blob(T.pts([(10, 20), (13, 12), (21, 7), (30, 8), (35, 14), (35, 22), (30, 28), (20, 30), (12, 27)])), skin, line="soft")
# ... and a short lock flicks forward over the brow (Moolaut's sprig)
f.tube("lock", T.pts([(23, 9), (20, 4), (16, 1), (12, 2)]), T.r([2.4, 2.2, 1.6, 0.7]), grass)
f.shape("muzzle", blob(T.pts([(6, 24), (8, 20), (13, 19), (18, 21), (20, 25), (17, 29), (12, 30), (7, 28)])), cream, dither=False)
# face: calm, heavy-lidded eyes with a seagrass-green iris, low on the head above the disc
f.patch(*P(6, 21), ["K.K"], {"K": "skin:0"})                                     # nostrils
f.patch(*P(14, 14), ["KK", "WK", "KK", "IK", ".K"], {"K": "black", "W": "white", "I": "grass:2"})   # far eye
f.patch(*P(20, 14), [".KKKK.", "KWWKKK", "KWKKKK", "KKIIKK", "KIIIIK", ".KKKK."], {"K": "black", "W": "white", "I": "grass:2"})  # near eye: dark, green glow below
f.patch(*P(28, 21), ["PPP"], {"P": "pink"})                                     # blush
mx, my = P(9, 27)
f.line([(mx, my), (mx + 1, my + 1), (mx + 5, my + 1), (mx + 6, my)], "skin:0")  # smile
f.patch(*P(11, 24), ["c.c"], {"c": "cream:0"})                                  # bristles

# ------------------------------------------------------------------ back (from behind, facing right)
B = Transform(1.0, anchor=(32, 64), dy=2)
b = d.back()
b.tube("tail", B.pts([(22, 62), (12, 58), (7, 50)]), B.r([8, 6, 4]), skin)
b.shape("fluke", blob(B.pts([(9, 53), (2, 48), (0, 40), (4, 41), (8, 45), (9, 38), (14, 36), (13, 47)])), skin)
b.shape("rightflip", blob(B.pts([(48, 48), (56, 50), (62, 56), (58, 59), (48, 56)])), skin, light=-1)
b.shape("muzzle", blob(B.pts([(47, 24), (55, 21), (61, 24), (60, 30), (50, 31)])), cream, dither=False)
b.shape("body", blob(B.pts([(14, 66), (16, 50), (22, 38), (34, 33), (46, 37), (53, 50), (54, 66)]))
        | blob(B.pts([(21, 24), (25, 13), (35, 8), (46, 9), (54, 16), (56, 25), (50, 33), (34, 36), (24, 32)])), skin)
# the hair streams down the back towards the near (left) side, in separate ribbons
b.tube("hair3", B.pts([(42, 10), (40, 18), (41, 27), (38, 36), (39, 44), (43, 48)]), B.r([2.6, 2.8, 2.6, 2.4, 1.8, 0.8]), grass, light=-1)
b.tube("hair2", B.pts([(38, 9), (33, 16), (32, 26), (28, 35), (28, 44), (31, 50)]), B.r([2.8, 3.0, 2.8, 2.6, 2.0, 0.8]), grass)
b.tube("hair1", B.pts([(35, 9), (27, 11), (22, 19), (20, 29), (16, 37), (16, 45)]), B.r([2.6, 2.8, 2.8, 2.4, 1.8, 0.8]), grass)
b.tube("lock", B.pts([(43, 9), (47, 4), (52, 2), (56, 4)]), B.r([2.6, 2.4, 1.6, 0.8]), grass)
ex, ey = B.ipt(53, 18)
b.patch(ex, ey, ["KK", "IK"], {"K": "black", "I": "grass:1"})                    # outer corner of the near eye

d.meta = {
    "name": "Merduyung",
    "category": "Sea Siren",
    "types": ["WATER", "FAIRY"],
    "abilities": ["THICK_FAT", "HYDRATION", "HEALER"],
    "stats": {"hp": 105, "atk": 55, "def": 75, "spa": 85, "spd": 100, "spe": 50},
    "chain": 2, "stage": 1,
    "evolves": None,
    "catchRate": 75, "expYield": 168, "growthRate": "MEDIUM_FAST",
    "eggGroups": ["WATER_1", "FIELD"], "genderFemale": 50, "eggCycles": 20,
    "height": 26, "weight": 3150,
    "bodyColor": "PURPLE",
    "dex": "Sailors who glimpsed it combing its long\nseagrass hair told of mermaids. It sings\nto calm storms, and fishermen at kelongs\nleave out sea lettuce in thanks.",
    "biome": "sea",
    "maps": [],
    "levels": None,
    "time": "n/a (evolution only)",
    "role": "evolution only (Moolaut Lv 36); slow HP/SpD wall with Moonblast, Heal Pulse and Wish",
    "frontAnim": "ANIM_V_STRETCH", "backAnim": "BACK_ANIM_CONCAVE_ARC_SMALL",
    "levelUp": [[1, "SING"], [1, "GROWL"], [1, "WATER_GUN"], [5, "DISARMING_VOICE"],
                [9, "AQUA_RING"], [13, "YAWN"], [17, "BUBBLE_BEAM"], [21, "DRAINING_KISS"],
                [25, "BODY_SLAM"], [29, "CHARM"], [33, "AQUA_TAIL"], [36, "MOONLIGHT"],
                [40, "REST"], [45, "MOONBLAST"], [50, "HEAL_PULSE"], [56, "HYDRO_PUMP"]],
    "eggMoves": ["BELLY_DRUM", "LIFE_DEW", "STOCKPILE", "SWALLOW", "WISH"],
    "cry": "CRY_DEWGONG",
}

if __name__ == "__main__":
    out = sys.argv[1] if len(sys.argv) > 1 else os.path.join(HERE, "merduyung")
    print(d.save(out))
