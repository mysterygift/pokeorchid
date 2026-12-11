#!/usr/bin/env python3
"""Moolaut: dugong calf (Water/Fairy), first stage of the Moolaut -> Merduyung line.

    .venv/bin/python dev_scripts/new_species/tosa_demo/sea/moolaut.py

Brief: grazes the seagrass meadows off Wavebreak and the Route 312-314 shipping lane (surf
Lv 26-32). Riffs on the dugong ("duyung" in Malay, the animal behind sailors' mermaid tales) and
its mother-and-calf bond. Role: bulky, friendly special support met mid-late game; evolves at 36.
Signature: a sprig of seagrass growing from its crown like a cowlick (it becomes Merduyung's
flowing mermaid hair), on a big round head with the dugong's broad down-turned snout disc.
Body plan: plump upright sea-mammal (refs Spheal, Seel, Sealeo), front 3/4 facing left.
Stats like Spheal / Seel (HP-heavy, slow); see design notes at the bottom.
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.abspath(os.path.join(HERE, "..", "..", "..", ".."))
sys.path.insert(0, os.path.join(REPO, ".claude", "skills", "gen3-pokemon-sprites", "scripts"))
from spritekit import Design, Transform, blob, ellipse, spiky, tube  # noqa: E402

d = Design("Moolaut")
skin = d.ramp("skin", "#a898c0")                      # lavender-grey hide: 4 tones + outline
cream = d.ramp("cream", "#f0e0c8", n=3, outline=False)  # snout disc, belly
grass = d.ramp("grass", "#60b050", n=3, outline=True)   # seagrass sprig
d.color("pink", "#f090a8")
d.shiny_ramp("skin", "#80b8c8")                       # shiny: lavender -> sea-glass teal
d.shiny_ramp("grass", "#d86070")                      # seagrass -> red algae
d.refs = ["spheal", "seel", "sealeo", "wailmer"]
d.footprint = "none"

# ------------------------------------------------------------------ front (3/4, facing left)
# sketched at 1.0 and shrunk to basic size; face pixels are re-placed with T.ipt at full size
T = Transform(0.8, anchor=(30, 59))
f = d.front()
# seagrass sprig behind the crown (bases hidden by the head): one long ribbon curls back and
# droops at the right, one stands up, a short one flicks forward
f.tube("bladeback", T.pts([(33, 21), (37, 14), (43, 11), (48, 14), (49, 20)]), T.r([2.2, 2.6, 2.4, 1.8, 0.9]), grass, light=-1)
f.tube("blademid", T.pts([(28, 20), (28, 13), (31, 9), (36, 8)]), T.r([2.2, 2.6, 2.1, 1.0]), grass)
f.tube("bladefront", T.pts([(23, 21), (20, 16), (16, 14)]), T.r([2.0, 2.0, 0.9]), grass)
# fluke tail behind the rump, curling up at the right
f.tube("tailstock", T.pts([(40, 54), (47, 55), (51, 53)]), T.r([5, 3.5, 2.5]), skin, light=-1)
f.shape("fluke", blob(T.pts([(49, 54), (51, 47), (55, 43), (57, 46), (55, 51), (60, 53), (61, 57), (55, 57)])), skin, light=-1)
# far flipper peeking out on the left, darker
f.shape("farflip", blob(T.pts([(22, 46), (15, 47), (11, 51), (14, 54), (23, 52)])), skin, light=-1)
# body
f.shape("body", blob(T.pts([(20, 45), (26, 39), (36, 38), (44, 42), (47, 50), (44, 57), (34, 59), (24, 58), (19, 52)])), skin)
f.mark("belly", "body", ellipse(*T.pt(27, 52), *T.r([8, 7])), cream)
# near flipper over the body's right flank
f.shape("nearflip", blob(T.pts([(37, 47), (43, 48), (50, 54), (49, 58), (43, 57), (37, 52)])), skin)
# big round head over the front of the body
f.shape("head", blob(T.pts([(12, 30), (16, 22), (24, 18), (34, 19), (40, 25), (41, 33), (36, 39), (26, 41), (17, 40)])), skin, line="soft")
# broad down-turned snout disc, lower left of the head
f.shape("muzzle", blob(T.pts([(8, 37), (10, 32), (15, 30), (21, 31), (25, 35), (23, 40), (16, 43), (10, 42)])), cream, dither=False)
# face pixels (eyes big, low, just above the snout)
P = T.ipt
f.patch(*P(9, 34), ["K.K"], {"K": "skin:0"})                                          # nostrils
f.patch(*P(16, 25), ["KK", "WK", "KK", "KK", ".K"], {"K": "black", "W": "white"})          # far eye, narrow on the snout bridge
f.patch(*P(23, 24), [".KK.", "KWWK", "KWWK", "KKKK", "KIIK", ".KK."], {"K": "black", "W": "white", "I": "grass:2"})  # near eye
f.patch(*P(30, 33), ["PP"], {"P": "pink"})                                           # cheek blush
mx, my = P(12, 40)
f.line([(mx, my), (mx + 1, my + 1), (mx + 4, my + 1), (mx + 5, my)], "skin:0")       # smile on the disc
f.patch(*P(14, 36), ["c.c"], {"c": "cream:0"})                                       # bristle dots

# ------------------------------------------------------------------ back (from behind, facing right)
B = Transform(0.88, anchor=(32, 64))
b = d.back()
# the sprig fans out from one root on the crown
b.tube("blade1", B.pts([(36, 19), (31, 12), (27, 9), (23, 10)]), B.r([2.4, 2.6, 2.0, 0.9]), grass, light=-1)
b.tube("blade2", B.pts([(38, 18), (38, 10), (42, 5), (47, 5)]), B.r([2.6, 2.8, 2.2, 1.0]), grass)
b.tube("blade3", B.pts([(40, 19), (47, 14), (53, 15), (55, 21)]), B.r([2.4, 2.6, 2.0, 0.9]), grass, light=-1)
b.tube("tailstock", B.pts([(18, 60), (10, 56), (7, 50)]), B.r([6, 4, 3]), skin)
b.shape("fluke", blob(B.pts([(9, 52), (3, 47), (1, 40), (5, 41), (9, 46), (11, 40), (15, 39), (13, 48)])), skin)
b.shape("rightflip", blob(B.pts([(50, 52), (57, 53), (62, 58), (58, 61), (50, 59)])), skin, light=-1)
# snout tip drawn before the head so only a sliver peeks past the right cheek
b.shape("muzzle", blob(B.pts([(48, 34), (55, 31), (61, 34), (60, 40), (51, 41)])), cream, dither=False)
# no neck: head and back are one pear-shaped form, shaded as one
b.shape("body", blob(B.pts([(12, 66), (13, 52), (21, 42), (35, 39), (48, 42), (55, 52), (56, 66)]))
        | blob(B.pts([(20, 32), (24, 22), (35, 16), (46, 17), (54, 24), (56, 33), (50, 41), (35, 44), (24, 40)])), skin)
ex, ey = B.ipt(53, 28)
b.patch(ex, ey, ["KK", "K."], {"K": "black"})                                        # outer corner of the near eye

d.elevation = 0
d.meta = {
    "name": "Moolaut",
    "category": "Sea Cow",
    "types": ["WATER", "FAIRY"],
    "abilities": ["THICK_FAT", "HYDRATION", "HEALER"],
    "stats": {"hp": 75, "atk": 40, "def": 50, "spa": 50, "spd": 60, "spe": 30},
    "chain": 2, "stage": 0,
    "evolves": {"to": "Merduyung", "level": 36},
    "catchRate": 190, "expYield": 61, "growthRate": "MEDIUM_FAST",
    "eggGroups": ["WATER_1", "FIELD"], "genderFemale": 50, "eggCycles": 20,
    "height": 9, "weight": 820,
    "bodyColor": "PURPLE",
    "dex": "It grazes the seagrass meadows off\nWavebreak. A sprig of seagrass takes root\non its head, and mothers feed their calves\nthe tender shoots from their own tufts.",
    "biome": "sea",
    "maps": ["WavebreakTown", "Route312", "Route313"],   # surf tiers 24 / 26 / 28 -> Lv 24-34
    "levels": [24, 34],
    "time": "day and night (more common by day, grazing)",
    "role": "mid-late surf filler; slow HP/SpD support, Water/Fairy fills a gap in the sea tables",
    "frontAnim": "ANIM_V_SQUISH_AND_BOUNCE", "backAnim": "BACK_ANIM_V_SHAKE",
    "levelUp": [[1, "TACKLE"], [1, "GROWL"], [1, "WATER_GUN"], [5, "DISARMING_VOICE"],
                [9, "AQUA_RING"], [13, "YAWN"], [17, "BUBBLE_BEAM"], [21, "DRAINING_KISS"],
                [25, "BODY_SLAM"], [29, "CHARM"], [33, "AQUA_TAIL"], [37, "REST"],
                [41, "MOONBLAST"], [45, "HEAL_PULSE"]],
    "eggMoves": ["BELLY_DRUM", "SING", "LIFE_DEW", "STOCKPILE", "SWALLOW"],
    "cry": "CRY_SPHEAL",
}

if __name__ == "__main__":
    out = sys.argv[1] if len(sys.argv) > 1 else os.path.join(HERE, "moolaut")
    print(d.save(out))
