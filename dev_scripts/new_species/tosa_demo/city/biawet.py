#!/usr/bin/env python3
"""Biawet - storm-drain monitor lizard hatchling (basic of a 2-stage line -> Biawrath).

Brief: lives in the monsoon drains and maintenance tunnels under Tosa Port station (Railway
Tunnels, Lv 5-9, day and night). Riffs on the Malayan water monitor (biawak) that every
Singapore canal has. Role: early Water/Dark filler for the tunnels, a sneaky physical biter.
Signature (silhouette): a big flat swimming tail curled up behind it like a question mark,
ringed with yellow bands; plus a forked pink tongue always flicking.
Refs: Mudkip (big head, stubby legs), Electrike / Zigzagoon (low 3/4 quadruped).
Stats: Atk/Spe like Poochyena with Mudkip's spread; BST 290 (2-stage basic median 305).
"""
import os
import sys

REPO = os.path.abspath(os.path.join(os.path.dirname(__file__), *[".."] * 4))
sys.path.insert(0, os.path.join(REPO, ".claude/skills/gen3-pokemon-sprites/scripts"))
from spritekit import Design, Transform, blob, ellipse  # noqa: E402

OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "biawet")

d = Design("Biawet")
sk = d.ramp("skin", tones=["#2c5848", "#407860", "#589c7c", "#80bc94", "#b0d8a8"])  # teal monitor skin
yl = d.ramp("yel", "#e8c040", n=3, outline=False)   # bands, jaw, belly
d.color("eye", "#202028")
d.color("tongue", "#e05878")
d.shiny_ramp("skin", tones=["#483068", "#685088", "#8870a8", "#a890c0", "#d0b8d8"])  # shiny: violet
d.shiny_ramp("yel", "#e8a060", outline=False)         # bands go orange
d.refs = ["mudkip", "electrike", "zigzagoon", "poochyena"]
d.footprint = "claw"
d.meta = {
    "name": "Biawet", "category": "Drain Lizard", "types": ["WATER", "DARK"],
    "abilities": ["SWIFT_SWIM", "STAKEOUT", "STRONG_JAW"],
    "stats": {"hp": 50, "atk": 62, "def": 45, "spa": 35, "spd": 40, "spe": 58},
    "chain": 2, "stage": 0, "evolves": {"to": "Biawrath", "level": 22},
    "catchRate": 190, "expYield": 58, "growthRate": "MEDIUM_FAST",
    "eggGroups": ["WATER_1", "MONSTER"], "genderFemale": 50, "eggCycles": 20,
    "height": 5, "weight": 62, "bodyColor": "GREEN",
    "dex": ("It noses through the storm drains under\n"
            "Tosa Port station for dropped food. When\n"
            "monsoon rain floods the tunnels, it swims\n"
            "the rails, steering with its flat tail."),
    "biome": "city", "maps": ["RailwayTunnels"], "levels": [5, 9],
    "role": "early Water/Dark tunnel filler; physical biter, evolves at 22 into a Route 306 bruiser",
    "frontAnim": "ANIM_V_SQUISH_AND_BOUNCE", "backAnim": "BACK_ANIM_V_SHAKE",
    "levelUp": [[1, "TACKLE"], [1, "LEER"], [4, "WATER_GUN"], [7, "BITE"], [11, "MUD_SLAP"],
                [15, "AQUA_JET"], [19, "SWAGGER"], [23, "AQUA_TAIL"], [27, "CRUNCH"],
                [31, "SUCKER_PUNCH"], [36, "LIQUIDATION"], [41, "THRASH"]],
    "eggMoves": ["POISON_FANG", "DIG", "BEAT_UP", "FLAIL", "AQUA_RING"],
    "cry": "CRY_TOTODILE",
}

# ------------------------------------------------------------------ front (faces left)
# sketched at 1.0, shrunk to basic size (~34 px tall, ~1000 px area)
T = Transform(0.88, anchor=(30, 56))
P = T.pts
f = d.front()
# tail: rises behind the rump and curls back over like a question mark
f.tube("tail", P([(40, 47), (48, 45), (53, 37), (51, 27), (45, 23), (40, 26), (41, 32), (45, 31)]),
       T.r([4.0, 4.8, 5.0, 4.6, 3.8, 3.0, 2.2, 1.6]), sk)
f.mark("tband0", "tail", ellipse(*T.pt(51.5, 42), *T.r([6, 1.6]), rot=-40), yl)
f.mark("tband1", "tail", ellipse(*T.pt(53, 32), *T.r([6, 1.6]), rot=5), yl)
f.mark("tband2", "tail", ellipse(*T.pt(46, 22), *T.r([1.6, 5]), rot=-10), yl)
# far legs, darker, lower halves only
f.tube("farhind", P([(43, 49), (45, 55)]), T.r(2.6), sk, light=-1)
f.tube("farfront", P([(30, 50), (31, 55)]), T.r(2.6), sk, light=-1)
# body (foreshortened: chest near at left, rump higher and behind)
f.shape("body", blob(P([(24, 43), (31, 38), (40, 38), (46, 42), (46, 48), (40, 52), (30, 53), (24, 50)])), sk)
f.mark("belly", "body", ellipse(*T.pt(31, 53), *T.r([8, 3])), yl)
f.mark("band", "body", ellipse(*T.pt(41, 42), *T.r([1.8, 6])), yl)
# near hind leg as a haunch + foot, near front leg splayed
f.shape("haunch", blob(P([(35, 47), (40, 44), (44, 47), (44, 53), (39, 56), (35, 53)])), sk)
f.tube("nearfront", P([(25, 47), (22, 56)]), T.r(3.0), sk)
# head: big, flattish crown, snout to the lower left, jowl at lower right
f.shape("head", blob(P([(6, 37), (8, 30), (14, 25), (22, 22), (30, 23), (35, 29), (35, 38),
                        (30, 44), (20, 46), (10, 45), (6, 41)])), sk)
f.mark("jaw", "head", blob(P([(5, 41), (14, 41), (24, 42), (32, 40), (29, 47), (12, 48)])), yl)
f.mark("crown", "head", ellipse(*T.pt(27, 24), *T.r([4, 1.6])), yl)
# face pixels, placed by hand at the final size
E = {"K": "eye", "W": "white"}
f.px(*T.ipt(7, 34), "skin:0")                                        # nostril
f.patch(14, 33, ["KK", "WK", "KK", "KK"], E)                          # far eye, narrow
f.patch(21, 31, [".KKK.", "KWWKK", "KWKKK", "KKKKK", ".KKK."], E)     # near eye, low on the head
f.line([(8, 40), (13, 42), (20, 42), (24, 41), (25, 40)], "black")    # long lizard grin
f.patch(3, 39, ["T....", ".TTTT", "T...."], {"T": "tongue"})             # forked tongue


def claws(pose, part, xs):
    """White claw tips poking through the outline under a foot."""
    m = pose.part(part).mask
    for x in xs:
        ys = [y for y in range(64) if m.get(x, y)]
        if ys:
            pose.px(x, max(ys) + 1, "white")


claws(f, "nearfront", [19, 21])
claws(f, "haunch", [35, 37])

# ------------------------------------------------------------------ back (faces right, away)
B = Transform(0.9, anchor=(34, 64))
Q = B.pts
b = d.back()
b.tube("tail", Q([(28, 58), (14, 56), (6, 46), (8, 34), (15, 30), (18, 36), (15, 40)]),
       B.r([6, 6.5, 6.5, 6, 4.8, 3.6, 2.6]), sk)
b.mark("tband0", "tail", ellipse(*B.pt(7.5, 49), *B.r([8, 2.2]), rot=30), yl)
b.mark("tband1", "tail", ellipse(*B.pt(8, 38), *B.r([8, 2.2]), rot=-20), yl)
b.shape("body", blob(Q([(16, 56), (22, 45), (34, 41), (48, 44), (56, 56), (52, 66), (18, 66)])), sk)
b.mark("band1", "body", ellipse(*B.pt(30, 50), *B.r([2.6, 10]), rot=-35), yl)
b.mark("band2", "body", ellipse(*B.pt(40, 57), *B.r([2.6, 10]), rot=-35), yl)
b.shape("haunch", blob(Q([(14, 60), (18, 52), (26, 55), (25, 66), (14, 66)])), sk)
b.tube("arm", Q([(50, 52), (56, 58), (58, 66)]), B.r([4, 4, 4.4]), sk)        # near front leg at the right
b.shape("head", blob(Q([(30, 36), (34, 27), (44, 22), (54, 23), (60, 28), (63, 34), (61, 40),
                        (52, 45), (38, 45)])), sk)
b.mark("crown", "head", ellipse(*B.pt(45, 27), *B.r([5, 2])), yl)
b.mark("jaw", "head", blob(Q([(50, 44), (58, 40), (63, 37), (62, 42), (54, 47)])), yl)
b.patch(*B.ipt(60, 31), ["KK", "WK", "K."], {"K": "eye", "W": "white"})   # sliver of the near eye
tx, ty = B.ipt(63, 37)
b.patch(tx, ty, ["T.", ".T"], {"T": "tongue"})                               # tongue tip

if __name__ == "__main__":
    print(d.save(OUT))
