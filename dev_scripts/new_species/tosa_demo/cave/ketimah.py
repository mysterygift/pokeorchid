#!/usr/bin/env python3
"""Ketimah - pale cave crab with one huge tin-ore claw (Water/Steel, single stage).

Brief: Mt. Batok 2F (Lv 13-17) and Mt. Batok East 1F (Lv 17-21), day; it lives in the flooded
pits of the quarry's old tin workings (Timah = tin). Name: ketam (Malay: crab) + timah (tin).
Riffs on the pale troglobite cave crabs of Malaysian limestone caves and on tin panning.
Role: rare single-stage physical wall for the quarry; Water/Steel is otherwise only Empoleon
and there is no Water type in Mt. Batok. Signature: ONE outsize claw that is a lump of tin
ore - dark cassiterite crystals on a dull tin palm - against a small pale body.
Stats: Corphish/Kingler-like Atk with Aron-like Def, slow. BST 410 (single-stage band 245-525).

    .venv/bin/python dev_scripts/new_species/tosa_demo/cave/ketimah.py
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.abspath(os.path.join(HERE, *[".."] * 4))
sys.path.insert(0, os.path.join(REPO, ".claude/skills/gen3-pokemon-sprites/scripts"))
from spritekit import Design, Transform, blob, ellipse, poly, spiky, tube  # noqa: E402

d = Design("Ketimah")
shell = d.ramp("shell", "#d4b0c0")                    # pale lilac-pink cave-crab shell
ore = d.ramp("ore", "#6c6878")                        # dark cassiterite ore rock
tin = d.ramp("tin", tones=["#8890a8", "#c0c8d8", "#e8f0f8"], has_outline=False)  # bright tin crystals
d.shiny_ramp("shell", "#a8c8e8")                      # shiny: pale ice-blue crab
d.shiny_ramp("ore", "#7a6048")                        # with a bronze-brown claw
d.shiny_ramp("tin", tones=["#c09840", "#e8c870", "#f8f0b8"])  # and gold crystals
d.refs = ["corphish", "krabby", "aron", "mawile"]
d.footprint = "claw"
d.meta = {
    "name": "Ketimah", "category": "Tin Crab", "types": ["WATER", "STEEL"],
    "abilities": ["SHELL_ARMOR", "HYPER_CUTTER", "HEAVY_METAL"],
    "stats": {"hp": 60, "atk": 95, "def": 115, "spa": 45, "spd": 60, "spe": 35},
    "chain": 1, "stage": 0,
    "catchRate": 75, "expYield": 144, "growthRate": "MEDIUM_FAST",
    "eggGroups": ["WATER_3", "MINERAL"], "genderFemale": 50, "eggCycles": 20,
    "height": 5, "weight": 420, "bodyColor": "PINK",
    "dex": "It lives in the flooded pits of old tin\n"
           "mines. One claw is a lump of solid tin\n"
           "ore that grows heavier every year, so it\n"
           "can only walk in circles around its pool.",
    "biome": "cave", "maps": ["MtBatok_2F", "MtBatok_East_1F"], "levels": [13, 21],
    "role": "rare single-stage physical wall; the quarry's only Water type",
    "frontAnim": "ANIM_H_SHAKE", "backAnim": "BACK_ANIM_H_SLIDE",
    "levelUp": [[1, "VISE_GRIP"], [1, "HARDEN"], [4, "WATER_GUN"], [8, "MUD_SLAP"],
                [12, "METAL_CLAW"], [16, "BUBBLE_BEAM"], [20, "ROCK_TOMB"], [24, "IRON_DEFENSE"],
                [28, "CRABHAMMER"], [32, "IRON_HEAD"], [36, "LIQUIDATION"], [40, "HEAVY_SLAM"],
                [44, "GUILLOTINE"]],
    "eggMoves": ["KNOCK_OFF", "AQUA_JET", "ANCIENT_POWER", "ROCK_SLIDE", "AMNESIA"],
    "cry": "CRY_CORPHISH",
}

# ------------------------------------------------------------------ front (3/4, facing left)
# sketched large, shrunk 0.9 and nudged right so the claw does not touch the left edge
T = Transform(0.9, anchor=(32, 61), dx=3)
P, R = T.pts, T.r
f = d.front()
# far claw: small, raised behind the shell at the upper right (darker)
f.tube("fararm", P([(50, 36), (55, 30), (56, 24)]), R(2.5), shell, light=-1)
f.shape("farclaw", blob(P([(52, 24), (53, 16), (58, 13), (62, 17), (60, 24), (56, 27)])) - poly(P([(57, 12), (58, 21), (63, 15)])),
        shell, light=-1)
# legs: far ones darker; the shell covers every leg top
for pts in ([(50, 44), (56, 50), (58, 58)], [(44, 46), (49, 53), (50, 59)]):
    f.tube("farleg%d" % pts[0][0], P(pts), R([2.6, 2.0, 0.8]), shell, light=-1)
for pts in ([(40, 46), (42, 55), (40, 61)], [(31, 46), (31, 55), (28, 60)]):
    f.tube("nearleg%d" % pts[0][0], P(pts), R([3.0, 2.4, 0.9]), shell)
# eye stalks (behind the shell rim), eyes on top
f.tube("stalkfar", P([(28, 34), (27, 25)]), R([1.8, 1.6]), shell, light=-1)
f.shape("eyefar", ellipse(*T.pt(26, 22), *R([4, 4.5])), shell, light=-1)
f.tube("stalknear", P([(35, 34), (36, 24)]), R([2.0, 1.8]), shell)
f.shape("eyenear", ellipse(*T.pt(36, 20), *R([5.8, 5.8])), shell)
# carapace: wide shell whose front faces left, little spines along the rim
f.shape("shell", blob(P([(22, 40), (25, 33), (33, 29), (45, 29), (53, 34), (55, 41), (50, 48), (38, 51), (27, 49)]))
        | spiky(*T.pt(40, 39), *R([16, 11]), spikes=5, depth=0.25, start=195, end=340), shell)
f.mark("face", "shell", blob(P([(20, 34), (27, 33), (31, 38), (29, 44), (20, 44)])), shell, light=1)
f.mark("spot1", "shell", ellipse(*T.pt(44, 33), *R([3, 2])), shell, light=-1)
f.mark("spot2", "shell", ellipse(*T.pt(50, 38), *R([2, 2])), shell, light=-1)
f.mark("belly", "shell", blob(P([(21, 45), (30, 45), (42, 47), (36, 53), (22, 50)])), shell, light=1)
# near arm + the giant ore claw held forward and low, pincer open towards the foe
f.tube("arm", P([(31, 47), (26, 48), (22, 47)]), R(3.0), shell)
f.tube("dactyl", P([(11, 42), (5, 40), (1, 42), (0, 45)]), R([3.8, 3.2, 2.2, 1.0]), ore)
f.tube("finger", P([(11, 51), (5, 52), (1, 50), (1, 48)]), R([3.6, 3.0, 2.0, 0.9]), ore, light=-1)
f.shape("palm", blob(P([(6, 46), (9, 39), (16, 36), (24, 39), (27, 46), (24, 53), (15, 56), (8, 53)])), ore)
# bright tin crystals growing out of the top of the claw (signature)
f.shape("xtal1", poly(P([(9, 42), (7, 32), (11, 35), (14, 40)])), tin, profile="flat")
f.shape("xtal2", poly(P([(13, 39), (16, 26), (20, 37), (18, 41)])), tin, profile="flat")
f.shape("xtal3", poly(P([(19, 39), (26, 31), (25, 42)])), tin, profile="flat")
for x, y in ((8, 35), (16, 30), (24, 34)):
    f.px(*T.ipt(x, y), "white")
# face: big eyes on the stalks (kept full size after the shrink), small smile on the shell front
f.patch(*T.ipt(24.5, 19), [".K", "KK", "WK", "KK", "KK", ".K"], {"K": "black", "W": "white"})
f.patch(*T.ipt(33.5, 17), [".KKK.", "KWWKK", "KWKKK", "KKKKK", "KKKKK", "KKKKK", ".KKK."], {"K": "black", "W": "white"})
f.patch(*T.ipt(27.5, 37), ["K...K", ".KKK."], {"K": "black"})
f.px(*T.ipt(28.5, 38), "white")                                  # tiny fang

# ------------------------------------------------------------------ back (from behind, facing right)
b = d.back()
# legs splayed out from under the near (left) side of the shell
for pts in ([(14, 50), (6, 54), (2, 62)], [(20, 55), (13, 59), (10, 64)], [(10, 44), (3, 46), (0, 52)]):
    b.tube("leg%d" % pts[0][0], pts, [3.4, 2.6, 1.0], shell, light=-1 if pts[0][0] == 10 else 0)
# eye stalks at the front of the shell, the near eye's outer corner showing
b.tube("stalkfar", [(46, 36), (50, 25)], [2.0, 1.8], shell, light=-1)
b.shape("eyefar", ellipse(51, 22, 4.5, 4.5), shell, light=-1)
b.tube("stalk", [(38, 36), (40, 25)], [2.2, 2.0], shell)
b.shape("eyenear", ellipse(40, 21, 5.5, 5.5), shell)
b.patch(54, 20, ["K", "K", "K"], {"K": "black"})
b.patch(44, 18, ["KK", "WK", "KK", "KK", "K."], {"K": "black", "W": "white"})
# carapace from behind: wide, spined rim, a darker H-groove and spots
b.shape("shell", blob([(5, 48), (9, 38), (20, 32), (34, 31), (46, 35), (52, 45), (48, 57), (30, 63), (9, 60)])
        | spiky(29, 46, 24, 15, spikes=6, depth=0.18, start=190, end=350), shell)
b.mark("ridge", "shell", blob([(13, 42), (24, 37), (36, 37), (45, 42), (36, 40), (24, 40)]), shell, light=-1)
b.mark("spotL", "shell", ellipse(17, 49, 3, 2.5), shell, light=-1)
b.mark("spotR", "shell", ellipse(41, 48, 3, 2.5), shell, light=-1)
# the ore claw on the near side, held forward to the right, crystals up
b.shape("palm", blob([(42, 52), (45, 44), (53, 41), (62, 43), (64, 52), (58, 60), (47, 60)]), ore)
b.tube("dactyl", [(58, 44), (63, 40)], [3.4, 2.6], ore)
b.shape("xtal1", poly([(45, 46), (42, 36), (46, 38), (50, 43)]), tin, profile="flat")
b.shape("xtal2", poly([(50, 42), (54, 30), (57, 41)]), tin, profile="flat")
b.shape("xtal3", poly([(56, 42), (62, 35), (61, 44)]), tin, profile="flat")
b.px(43, 38, "white")
b.px(54, 33, "white")

if __name__ == "__main__":
    print(d.save(os.path.join(HERE, "ketimah")))
