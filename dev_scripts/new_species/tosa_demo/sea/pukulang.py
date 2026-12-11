#!/usr/bin/env python3
"""Pukulang: peacock mantis shrimp (Water/Fighting), single stage.

    .venv/bin/python dev_scripts/new_species/tosa_demo/sea/pukulang.py

Brief: lives in burrows on the Corral City reef and the Route 313 rubble flats (surf Lv 28-36);
name = Malay "pukul" (to hit) + "udang" (shrimp). Riffs on the peacock mantis shrimp, whose club
strike is one of the fastest blows in nature and cracks aquarium glass. Role: mid-late reef
glass cannon, a Water/Fighting physical sweeper (a combination vanilla Tosa water lacks).
Signature: two oversized red club fists held up in a boxer's guard, read in silhouette as two
big round gloves; secondary: bulging stalked eyes and paddle-shaped antennal scales like ears.
Body plan: upright crustacean biped on little walking legs, segmented tail curling back into a
fan (refs Corphish, Crawdaunt, Hitmonchan, Heracross). Front 3/4 facing left.
Stats: Atk/Spe like a faster Crawdaunt with Hitmonchan's frailty on the special side.
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.abspath(os.path.join(HERE, "..", "..", "..", ".."))
sys.path.insert(0, os.path.join(REPO, ".claude", "skills", "gen3-pokemon-sprites", "scripts"))
from spritekit import Design, Transform, blob, ellipse, spiky  # noqa: E402

d = Design("Pukulang")
# teal-green carapace: the auto ramp's outline tone (lum 45) is dark for a bright reef animal, so
# the tones are hand-picked with a lighter coloured outline (lum ~65) for the lit edges
shell = d.ramp("shell", tones=["#185c40", "#208058", "#40a878", "#58c890", "#70e8a0"], has_outline=True)
club = d.ramp("club", "#e85838", n=3)                     # red clubs and legs: 3 tones + outline
blue = d.ramp("blue", "#5878e0", n=3)                     # antennal scales, tail fan (+ outline)
d.shiny_ramp("shell", tones=["#684010", "#a07020", "#d0a040", "#e8c060", "#f8e088"])  # shiny: green -> gold
d.shiny_ramp("blue", "#c058c8")                           # blue accents -> magenta
d.refs = ["corphish", "crawdaunt", "hitmonchan", "heracross"]
d.footprint = "claw"

# ------------------------------------------------------------------ front (3/4, facing left)
T = Transform(0.92, anchor=(30, 60))
P = T.ipt
f = d.front()
# antennal scales: blue paddles flaring back from behind the head (far one darker)
f.tube("stemfar", T.pts([(31, 12), (36, 8)]), T.r(1.4), blue, light=-1)
f.ellipse("scalefar", *T.pt(40, 6), *T.r([5, 3]), blue, rot=-20, light=-1)
f.tube("stemnear", T.pts([(34, 17), (40, 15)]), T.r(1.6), blue)
f.ellipse("scalenear", *T.pt(45, 13), *T.r([6, 3.5]), blue, rot=-15)
# segmented body, drawn tail-first: each plate overlaps the one behind it.
# tail fan resting on the ground at the lower right, then the abdomen curling up into the thorax
f.shape("fan", spiky(*T.pt(50, 50), *T.r([9, 9]), spikes=5, depth=0.32, start=-110, end=80), blue, profile="flat")
f.mark("eyespot", "fan", ellipse(*T.pt(53, 47), *T.r([2.5, 2.5])), "club", tone=2)
f.mark("eyespot2", "fan", ellipse(*T.pt(54, 55), *T.r([2, 2])), "club", tone=2)
f.ellipse("seg5", *T.pt(44, 53), *T.r([5.5, 4.5]), shell, rot=-30)
f.ellipse("seg4", *T.pt(39, 50), *T.r([7, 5]), shell, rot=-35)
# far walking legs and far raptorial arm (darker)
f.tube("leg2", T.pts([(36, 50), (38, 55), (38, 57)]), T.r([2.0, 1.6, 1.0]), club, light=-1)
f.ellipse("seg3", *T.pt(34, 46), *T.r([8, 5.5]), shell, rot=-40)
f.ellipse("seg2", *T.pt(30, 40), *T.r([8.5, 5.5]), shell, rot=-30)
f.ellipse("seg1", *T.pt(27, 34), *T.r([9, 5.5]), shell, rot=-15)
# near walking legs
f.tube("leg1", T.pts([(25, 46), (23, 52), (21, 57)]), T.r([2.6, 2.0, 1.0]), club)
f.tube("leg0", T.pts([(31, 50), (31, 55), (31, 58)]), T.r([2.6, 2.0, 1.0]), club)
f.tube("armfar", T.pts([(22, 31), (14, 31), (9, 28)]), T.r(3.0), shell, light=-1)
f.shape("clubfar", blob(T.pts([(1, 24), (3, 18), (9, 16), (13, 19), (13, 26), (8, 30), (3, 29)])), club, light=-1)
# big round head with the carapace shield, face to the left
f.shape("head", blob(T.pts([(11, 21), (14, 13), (21, 8), (30, 8), (36, 13), (38, 20), (35, 27), (27, 30), (17, 29), (12, 26)])), shell)
f.mark("carapace", "head", blob(T.pts([(20, 9), (30, 8), (37, 13), (38, 20), (32, 15), (24, 13)])), "shell", tone=1)
f.patch(*P(27, 11), ["S..S", "...", ".S"], {"S": "shell:1"})                        # peacock-shrimp spots
f.poly("rostrum", T.pts([(13, 15), (8, 19), (13, 21)]), shell)
# near raptorial arm folded up in front of the chest, club raised in a guard
f.tube("armnear", T.pts([(34, 35), (30, 40), (24, 40)]), T.r(3.2), shell)
f.shape("clubnear", blob(T.pts([(13, 37), (16, 31), (23, 30), (28, 34), (27, 42), (20, 46), (14, 43)])), club)
f.mark("heel", "clubnear", ellipse(*T.pt(18, 34), *T.r([2.5, 2])), "club", tone=3)
# feelers: two thin antennae sweeping up and back from the front of the head
f.line([P(15, 12), P(18, 6), P(24, 2), P(31, 1)], "club:0")
f.line([P(19, 10), P(24, 5), P(29, 3)], "club:0")
# face: big banded eyes low on the head; cocky fanged grin under them
f.patch(*P(14, 15), ["SS.", "KKK", "WCK", "CKK", "KKK", ".K."], {"K": "black", "W": "white", "C": "club:3", "S": "shell:0"})     # far eye
f.patch(*P(21, 14), ["SSS...", ".KKKKS", "KWWCCK", "KWCCKK", "KCCKKK", "KCCKKK", ".KKKK."], {"K": "black", "W": "white", "C": "club:3", "S": "shell:0"})  # near eye under a slanted brow
mx, my = P(16, 25)
f.line([(mx, my), (mx + 2, my + 1), (mx + 6, my + 1), (mx + 7, my)], "black")      # grin
f.px(mx + 5, my + 2, "white")                                                       # fang

# ------------------------------------------------------------------ back (from behind, facing right)
B = Transform(1.0, anchor=(32, 64))
b = d.back()
# antennal scale paddles flaring back over the head, feelers sweeping back from the face
b.tube("stemA", B.pts([(32, 15), (28, 11)]), B.r(1.5), blue, light=-1)
b.ellipse("scaleA", *B.pt(23, 9), *B.r([6, 3.5]), blue, rot=25, light=-1)
b.tube("stemB", B.pts([(39, 12), (36, 8)]), B.r(1.6), blue)
b.ellipse("scaleB", *B.pt(32, 4), *B.r([6.5, 3.5]), blue, rot=15)
b.tube("armfar", B.pts([(46, 38), (53, 38), (57, 35)]), B.r(3.2), shell, light=-1)
b.shape("clubfar", blob(B.pts([(53, 36), (56, 30), (62, 29), (65, 35), (63, 42), (57, 43)])), club, light=-1)
b.shape("head", blob(B.pts([(22, 24), (25, 15), (34, 10), (45, 11), (53, 17), (56, 25), (51, 32), (36, 35), (26, 32)])), shell)
b.ellipse("eyebulb", *B.pt(54, 22), *B.r([4, 4.5]), shell)
b.mark("carapace", "head", blob(B.pts([(26, 16), (34, 11), (45, 12), (51, 17), (40, 18), (30, 21)])), "shell", tone=1)
# body plates, head end first: each nearer plate laps over the one above it
b.ellipse("seg1", *B.pt(36, 40), *B.r([17, 8]), shell)
b.ellipse("seg2", *B.pt(33, 48), *B.r([16.5, 8]), shell)
b.shape("fan", spiky(*B.pt(9, 57), *B.r([10, 9]), spikes=5, depth=0.3, start=95, end=280), blue, profile="flat")
b.mark("eyespot", "fan", ellipse(*B.pt(6, 54), *B.r([2.5, 2.5])), "club", tone=2)
b.ellipse("seg3", *B.pt(28, 55), *B.r([15, 7.5]), shell)
b.ellipse("seg4", *B.pt(23, 62), *B.r([13, 6.5]), shell)
# near raptorial arm and club raised at the left
b.tube("armnear", B.pts([(22, 40), (14, 36), (10, 31)]), B.r(3.6), shell, light=-1)
b.shape("clubnear", blob(B.pts([(1, 26), (4, 18), (12, 16), (17, 21), (16, 29), (9, 33), (3, 32)])), club)
b.mark("heel", "clubnear", ellipse(*B.pt(6, 21), *B.r([3, 2])), "club", tone=3)
b.line([B.ipt(54, 17), B.ipt(53, 9), B.ipt(48, 3), B.ipt(42, 1)], "club:0")             # feeler
ex, ey = B.ipt(56, 20)
b.patch(ex, ey, ["KK", "CK", "CK", "KK"], {"K": "black", "C": "club:3"})                 # outer edge of the near eye

d.meta = {
    "name": "Pukulang",
    "category": "Boxer Prawn",
    "types": ["WATER", "FIGHTING"],
    "abilities": ["IRON_FIST", "SHELL_ARMOR", "ANTICIPATION"],
    "stats": {"hp": 65, "atk": 125, "def": 70, "spa": 40, "spd": 55, "spe": 95},
    "chain": 1, "stage": 0,
    "evolves": None,
    "catchRate": 60, "expYield": 158, "growthRate": "MEDIUM_FAST",
    "eggGroups": ["WATER_3", "WATER_3"], "genderFemale": 50, "eggCycles": 20,
    "height": 6, "weight": 145,
    "bodyColor": "GREEN",
    "dex": "Its clubs strike so fast that the water\naround them boils. Divers on the Corral\nreef have watched one punch through the\nglass float of a kelong net.",
    "biome": "sea",
    "maps": ["CorralCity", "Route313"],
    "levels": [28, 36],                                  # surf tiers 28 / 30
    "time": "day (hides in its burrow at night)",
    "role": "reef glass cannon; Water/Fighting physical sweeper (Iron Fist punches)",
    "frontAnim": "ANIM_H_SHAKE", "backAnim": "BACK_ANIM_JOLT_RIGHT",
    "levelUp": [[1, "MACH_PUNCH"], [1, "LEER"], [1, "BUBBLE"], [6, "AQUA_JET"], [11, "DETECT"],
                [16, "POWER_UP_PUNCH"], [21, "BRICK_BREAK"], [26, "SCREECH"], [31, "CRABHAMMER"],
                [36, "DRAIN_PUNCH"], [41, "BULK_UP"], [46, "LIQUIDATION"], [51, "CLOSE_COMBAT"],
                [56, "FOCUS_PUNCH"]],
    "eggMoves": ["ICE_PUNCH", "COUNTER", "RAPID_SPIN", "VACUUM_WAVE", "METEOR_MASH"],
    "cry": "CRY_CORPHISH",
}

if __name__ == "__main__":
    out = sys.argv[1] if len(sys.argv) > 1 else os.path.join(HERE, "pukulang")
    print(d.save(out))
