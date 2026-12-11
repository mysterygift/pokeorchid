#!/usr/bin/env python3
"""Kelawais - Ice/Flying icicle bat, single stage.

Brief: roosts upside-down in Frigo Cave (62-65) and hunts over frozen Route 409 at night (61-64).
Riffs on the bats that winter in ice caves, and on the icicles that grow along cave roofs and the
eaves of Tiksi's huts: *kelawar* (Malay: bat) + *ais* (ice). Role: late-game fast special
attacker / pivot for the night tables, filling the open icicle-bat slot (no Ice/Flying in Tiksi
besides Delibird and Articuno). Single stage, so it arrives at full strength. Signature feature:
icicles hanging from the scalloped trailing edge of both wings, like a frozen eave; plus huge
frost-tipped ears and two tiny icicle fangs.

Pose plan (front, flying, 3/4 facing left): far wing (dark, upper left, partly behind the head)
-> far-wing icicles -> near wing (big, right, lower) -> near-wing icicles -> tiny feet -> body ->
frost ruff -> head -> far ear (dark) -> near ear -> face. Near eye ~(30,27), far eye squashed at
~(23,28), mouth with fangs at (24,33). Elevation 8.
Refs: zubat, golbat, crobat (bats), gligar.
Stats: Spe/SpA like a scaled-down Noivern (123/97), with Crobat-like frailty on Def; 475 BST.
"""
import os
import sys

ROOT = "/Users/arandavies/Documents/pokedev"
sys.path.insert(0, os.path.join(ROOT, ".claude/skills/gen3-pokemon-sprites/scripts"))
from spritekit import Design, blob, ellipse, poly, spiky  # noqa: E402

OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "kelawais")

d = Design("Kelawais")
# hand-picked: the auto outline tone of this mid-dark blue is near-black, so lit top edges
# read as a uniform black line (validate: outline not selective)
fur = d.ramp("fur", tones=["#484090", "#585ca8", "#6c70b8", "#8c94d0", "#b0b8e8"], has_outline=True)
mem = d.ramp("mem", "#80b8e0", n=3)
ice = d.ramp("ice", tones=["#405878", "#90c0e0", "#c0e8f8", "#f0f8f8"], has_outline=True)  # hand-picked: auto ramp of a pale base merges the top tones
d.shiny_ramp("fur", "#b87098")
d.shiny_ramp("mem", "#e0b070")
d.refs = ["zubat", "golbat", "crobat", "gligar"]
d.footprint = "none"
d.elevation = 8


def icicle(pose, name, x, y, length, w, ramp, **o):
    """A hanging icicle: a thin downward triangle with its root at (x, y)."""
    pose.poly(name, [(x - w, y - 1), (x + w, y - 1), (x + 0.4, y + length)], ramp, profile="flat", **o)


f = d.front()
# far wing: upper left, behind the head
f.poly("wingfar", [(26, 27), (15, 13), (3, 8), (3, 20), (7, 18), (9, 29), (13, 25), (19, 34), (26, 34)], mem, light=-1)
f.tube("armfar", [(26, 27), (15, 13), (3, 8)], [1.6, 1.3, 0.8], fur, light=-1)
f.line([(15, 14), (9, 28)], "fur:1")
f.line([(15, 14), (19, 33)], "fur:1")
icicle(f, "icef1", 3, 21, 6, 1.6, ice, light=-1)
icicle(f, "icef2", 9, 30, 8, 1.8, ice, light=-1)
icicle(f, "icef3", 19, 35, 6, 1.6, ice, light=-1)
# near wing: big, right
f.poly("wingnear", [(36, 29), (49, 15), (63, 9), (62, 24), (57, 23), (58, 35), (52, 31), (49, 42), (44, 36), (38, 40)], mem, shadow=0.5)
f.tube("armnear", [(36, 30), (49, 15), (63, 9)], [2.0, 1.6, 1.0], fur)
f.line([(49, 16), (61, 24)], "fur:1")
f.line([(49, 16), (58, 34)], "fur:1")
f.line([(49, 16), (49, 41)], "fur:1")
icicle(f, "icen1", 62, 25, 8, 1.8, ice)
icicle(f, "icen2", 58, 36, 10, 2.1, ice)
icicle(f, "icen3", 49, 43, 9, 2.0, ice)
icicle(f, "icen4", 44, 37, 5, 1.5, ice)
# body and feet
f.tube("footfar", [(28, 41), (28, 46)], 1.2, fur, light=-1)
f.tube("footnear", [(34, 41), (35, 47)], 1.4, fur)
f.shape("body", blob([(25, 32), (33, 30), (39, 35), (38, 42), (32, 45), (26, 42)]), fur)
# head
f.shape("earfar", blob([(21, 20), (15, 9), (13, 3), (19, 5), (27, 15)]), fur, light=-1)
f.shape("head", blob([(17, 25), (20, 18), (28, 14), (37, 16), (41, 23), (38, 31), (29, 35), (20, 33)]), fur)
f.shape("earnear", blob([(30, 17), (33, 7), (38, 2), (42, 6), (42, 19)]), fur)
f.mark("earin", "earnear", blob([(33, 15), (36, 7), (39, 5), (40, 16)]), ice)
f.mark("earinfar", "earfar", blob([(19, 15), (16, 8), (15, 5), (19, 8), (23, 14)]), ice, light=-1)
f.shape("ruff", spiky(31, 37, 9, 4, spikes=5, depth=0.5, start=0, end=180), ice)
# face
f.patch(22, 24, ["KK", "WK", "KK", "KK"], {"K": "black", "W": "white"})
f.patch(28, 22, [".KKK.", "KWWKK", "KWKKK", "KKKKK", "KKKKK", ".KKK."], {"K": "black", "W": "white"})
f.patch(20, 30, ["KKKKK", ".W.W."], {"K": "black", "W": "white"})
f.patch(28, 20, ["..KK", "KK.."], {"K": "black"})   # brow: a confident single stage

b = d.back()
# far (right) wing: higher, darker, partly behind the head
b.poly("wingR", [(40, 36), (51, 22), (63, 16), (63, 30), (60, 28), (59, 38), (54, 36), (49, 44), (42, 44)], mem, light=-1)
b.tube("armR", [(40, 35), (51, 22), (63, 16)], [2.0, 1.6, 1.0], fur, light=-1)
icicle(b, "iceR1", 62, 31, 7, 1.8, ice, light=-1)
icicle(b, "iceR2", 59, 39, 8, 1.8, ice, light=-1)
icicle(b, "iceR3", 49, 45, 7, 1.8, ice, light=-1)
# near (left) wing: big, low
b.poly("wingL", [(28, 40), (15, 25), (0, 18), (0, 33), (5, 31), (4, 44), (11, 40), (14, 52), (20, 46), (28, 52)], mem)
b.tube("armL", [(28, 39), (15, 25), (0, 18)], [2.4, 1.9, 1.2], fur)
b.line([(15, 26), (5, 43)], "fur:1")
b.line([(15, 26), (14, 51)], "fur:1")
icicle(b, "iceL1", 1, 34, 8, 1.8, ice)
icicle(b, "iceL2", 5, 45, 10, 2.1, ice)
icicle(b, "iceL3", 14, 53, 8, 2.0, ice)

b.shape("earL", blob([(26, 29), (19, 17), (15, 7), (22, 8), (30, 15), (35, 23)]), fur)
b.shape("earR", blob([(39, 23), (42, 13), (48, 6), (52, 9), (51, 19), (48, 27)]), fur, light=-1)
b.mark("frostL", "earL", ellipse(17, 8, 4, 3.5), ice)
b.mark("frostR", "earR", ellipse(50, 7, 3.5, 3.5), ice, light=-1)
# head and back are one furry mass seen from behind (no snowman seam)
b.shape("head", blob([(24, 33), (27, 25), (35, 21), (45, 22), (50, 27), (54, 31), (54, 35), (49, 37), (42, 41), (33, 42), (27, 40)])
        | blob([(26, 42), (35, 39), (44, 42), (44, 52), (39, 59), (31, 59), (26, 52)]), fur)
b.shape("mane", spiky(37, 40, 12, 7, spikes=5, depth=0.6, start=10, end=170), ice)
b.patch(48, 28, ["KK", "K."], {"K": "black"})
b.line([(51, 35), (54, 35)], "black")
b.px(52, 36, "white")

d.meta = {
    "name": "Kelawais",
    "category": "Icicle Bat",
    "types": ["ICE", "FLYING"],
    "abilities": ["ICE_BODY", "INNER_FOCUS", "INFILTRATOR"],
    "stats": {"hp": 70, "atk": 60, "def": 60, "spa": 95, "spd": 75, "spe": 115},
    "chain": 1, "stage": 0,
    "catchRate": 75, "expYield": 166, "growthRate": "MEDIUM_FAST",
    "eggGroups": ["FLYING", "FLYING"], "genderFemale": 50, "eggCycles": 20,
    "height": 9, "weight": 140, "bodyColor": "BLUE",
    "dex": "It roosts in Frigo Cave with its wings\nwrapped tight. Icicles grow from their\nedges overnight, and it shakes them loose\non anything that disturbs its sleep.",
    "biome": "icy mountain", "maps": ["FrigoCave", "Route409"], "levels": [61, 65],
    "role": "night/cave fast special attacker; Ice/Flying bat for Frigo Cave and Route 409 night",
    "frontAnim": "ANIM_V_SLIDE_WOBBLE", "backAnim": "BACK_ANIM_CONCAVE_ARC_SMALL",
    "levelUp": [[1, "LEECH_LIFE"], [1, "POWDER_SNOW"], [1, "SUPERSONIC"], [5, "ASTONISH"],
                [10, "GUST"], [15, "ICE_SHARD"], [20, "BITE"], [25, "ICY_WIND"],
                [30, "AIR_CUTTER"], [35, "ICE_FANG"], [40, "HAZE"], [45, "AIR_SLASH"],
                [50, "ICE_BEAM"], [55, "ROOST"], [60, "HURRICANE"], [65, "BLIZZARD"]],
    "eggMoves": ["ICICLE_SPEAR", "TAILWIND", "MEAN_LOOK", "WHIRLWIND", "FREEZE_DRY"],
    "cry": "CRY_GOLBAT",
}

if __name__ == "__main__":
    print(d.save(sys.argv[1] if len(sys.argv) > 1 else OUT))
