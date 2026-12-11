#!/usr/bin/env python3
"""Chopeck - hawker-centre myna (single stage, Normal/Flying).

Brief: the common myna of Tosa's hawker centres, food courts and the Changu Airport perimeter
(Route 306, Lv 24-28, by day). It "chopes" a table the Singapore way, by dropping a tissue
packet on it, then robs whoever sits down, and it mimics hawkers' calls. Riffs on the common
and Javan mynas: chocolate body, black head, yellow bill, legs and bare eye skin, white wing
flash and tail tip. Role: cocky mid-game physical flyer for the airport route (fast attacker).
Signature (silhouette): a huge forward-curling quiff on its forehead (the Javan myna's tuft,
exaggerated into a hawker uncle's pompadour) over a stout yellow bill.
Refs: Taillow / Swellow (perched 3/4 bird), Murkrow (crest), Pidgeotto (single big bird).
Stats: Swellow's shape with less Speed and SpA, more bulk: BST 435 (single-stage median 440).
"""
import os
import sys

REPO = os.path.abspath(os.path.join(os.path.dirname(__file__), *[".."] * 4))
sys.path.insert(0, os.path.join(REPO, ".claude/skills/gen3-pokemon-sprites/scripts"))
from spritekit import Design, Transform, blob, ellipse, poly, spiky  # noqa: E402

OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "chopeck")

d = Design("Chopeck")
br = d.ramp("brown", tones=["#704428", "#7c4c30", "#a06840", "#c48c5c"])                                     # body + wings
hd = d.ramp("head", tones=["#544c78", "#4c5070", "#64688a", "#8a90ac"])  # black head + quiff
yl = d.ramp("yel", "#f0c028", n=3, outline=False)                       # bill, eye skin, legs
wh = d.ramp("wht", tones=["#b8b8c8", "#f8f8f8"], has_outline=False)     # wing flash, tail tip
d.shiny_ramp("brown", tones=["#284868", "#386890", "#5088b0", "#78a8c8"])                                        # shiny: sky blue body
d.shiny_ramp("head", tones=["#503040", "#603c4c", "#805868", "#a87c88"])
d.refs = ["taillow", "swellow", "murkrow", "pidgeotto"]
d.footprint = "claw"
d.meta = {
    "name": "Chopeck", "category": "Hawker", "types": ["NORMAL", "FLYING"],
    "abilities": ["PICKUP", "PICKPOCKET", "SCRAPPY"],
    "stats": {"hp": 70, "atk": 88, "def": 58, "spa": 52, "spd": 60, "spe": 107},
    "chain": 1, "stage": 0,
    "catchRate": 120, "expYield": 152, "growthRate": "MEDIUM_FAST",
    "eggGroups": ["FLYING", "FLYING"], "genderFemale": 50, "eggCycles": 15,
    "height": 4, "weight": 28, "bodyColor": "BROWN",
    "dex": ("It saves a hawker table by dropping a\n"
            "tissue packet on it, then steals food\n"
            "from anyone who sits there. It mimics\n"
            "hawkers' calls to lure diners away."),
    "biome": "city", "maps": ["Route306"], "levels": [24, 28],
    "role": "Route 306 day flyer: fast physical attacker and item thief (Pickpocket / Covet)",
    "frontAnim": "ANIM_V_STRETCH", "backAnim": "BACK_ANIM_DIP_RIGHT_SIDE",
    "levelUp": [[1, "PECK"], [1, "GROWL"], [1, "MIMIC"], [6, "QUICK_ATTACK"], [10, "PLUCK"],
                [14, "COVET"], [18, "ROUND"], [22, "FAKE_OUT"], [26, "AERIAL_ACE"],
                [30, "SWAGGER"], [34, "KNOCK_OFF"], [38, "HYPER_VOICE"], [42, "FEATHER_DANCE"],
                [47, "BRAVE_BIRD"]],
    "eggMoves": ["UPROAR", "ROOST", "PURSUIT", "ECHOED_VOICE", "TICKLE"],
    "cry": "CRY_CHATOT",
}
E = {"K": "black", "W": "white", "Y": "yel:1", "y": "yel:0"}

# ------------------------------------------------------------------ front (perched, faces left)
T = Transform(0.87, anchor=(30, 60))
P = T.pts
f = d.front()
# tail: dark feather fan angled down-right behind the body, white tips
f.shape("tail", poly(P([(38, 44), (52, 46), (60, 52), (58, 55), (60, 58), (55, 60), (50, 57), (38, 52)])), hd)
f.mark("tailtip", "tail", poly(P([(55, 50), (61, 52), (58, 55), (61, 58), (55, 61), (52, 56)])), wh)
f.tube("farleg", P([(32, 52), (33, 59)]), T.r(1.4), yl, light=-1)
# body: teardrop leaning forward-left; the black hood runs down onto the breast
f.shape("body", blob(P([(17, 38), (25, 31), (38, 31), (46, 38), (47, 48), (40, 55), (28, 56), (19, 50)])), br)
f.mark("bib", "body", blob(P([(16, 36), (26, 32), (32, 36), (28, 42), (20, 44)])), hd, light=-1)
f.mark("vent", "body", ellipse(*T.pt(42, 55), *T.r([5, 3])), wh)
# near wing folded, feather steps at the tip, white flash at the primaries
f.shape("wing", blob(P([(29, 37), (40, 34), (48, 39), (55, 47), (51, 47), (52, 50), (47, 49), (40, 47), (30, 43)])), br,
        light=-1)
f.mark("flash", "wing", ellipse(*T.pt(44, 43), *T.r([3.2, 2.4]), rot=30), wh)
f.tube("nearleg", P([(25, 53), (24, 59)]), T.r(1.7), yl)
# head: big and black, turned with the body
f.shape("head", blob(P([(9, 25), (12, 17), (20, 12), (29, 13), (34, 19), (35, 27), (30, 34), (20, 36), (12, 32)])), hd)
# signature quiff: a forward-sweeping pompadour of bristly tufts over the bill
f.tube("quiff0", P([(28, 15), (25, 6), (18, 2), (13, 3)]), T.r([3, 2.8, 2.2, 1.3]), hd, light=-1)
f.tube("quiff1", P([(25, 15), (21, 7), (13, 5), (7, 9)]), T.r([3.4, 3.2, 2.4, 1.3]), hd)
f.tube("quiff2", P([(22, 16), (16, 10), (10, 11), (6, 15)]), T.r([3, 2.8, 2.2, 1.3]), hd)
# bare yellow eye skin and the stout yellow bill
f.shape("eyeskin", blob(P([(18, 21), (24, 19), (29, 23), (27, 28), (20, 28)])), yl, line="none")
f.shape("bill", poly(P([(12, 22), (3, 25), (3, 27), (12, 30)])), yl)
ex, ey = T.ipt(19, 21)
f.patch(ex, ey, ["KKKK.", "KWKKK", "KKKK.", ".KK.."], E)           # near eye, smug flat lid
fx, fy = T.ipt(12, 22)
f.patch(fx, fy, ["K", "K"], E)                                     # far eye: a sliver past the bill
bx, by = T.ipt(4, 26)
f.line([(bx, by), (bx + 6, by)], "yel:0")                          # bill gape
lx, ly = T.ipt(24, 60)
f.patch(lx - 2, ly, ["y.y.y"], E)                                  # toes
lx, ly = T.ipt(33, 60)
f.patch(lx - 1, ly, ["y.y"], E)

# ------------------------------------------------------------------ back (faces right, away)
B = Transform(0.9, anchor=(34, 64))
Q = B.pts
b = d.back()
b.shape("tail", poly(Q([(30, 50), (14, 54), (2, 60), (4, 64), (24, 64), (34, 58)])), hd)
b.mark("tailtip", "tail", poly(Q([(8, 56), (0, 60), (2, 64), (12, 64)])), wh)
b.shape("body", blob(Q([(14, 56), (18, 42), (30, 34), (46, 34), (56, 44), (58, 58), (54, 66), (18, 66)])), br)
b.mark("hood", "body", blob(Q([(28, 34), (46, 32), (54, 40), (40, 44), (30, 42)])), hd, light=-1)
b.shape("wingL", blob(Q([(13, 54), (19, 42), (30, 38), (34, 46), (30, 56), (24, 58), (20, 62), (14, 62)])), br, light=-1)
b.mark("flashL", "wingL", ellipse(*B.pt(19, 55), *B.r([4, 3]), rot=-30), wh)
b.shape("wingR", blob(Q([(46, 42), (53, 43), (58, 52), (57, 62), (50, 58)])), br, light=-1)
b.shape("head", blob(Q([(29, 27), (33, 18), (42, 13), (52, 14), (59, 20), (61, 28), (56, 35), (44, 38), (33, 35)])), hd)
b.tube("quiff0", Q([(42, 16), (45, 7), (52, 2), (57, 2)]), B.r([3.4, 3.2, 2.4, 1.4]), hd)
b.tube("quiff1", Q([(46, 17), (50, 9), (57, 5), (62, 8)]), B.r([3.6, 3.4, 2.6, 1.4]), hd)
b.shape("eyeskin", blob(Q([(55, 21), (60, 20), (62, 25), (59, 29), (56, 27)])), yl, line="none")
b.shape("bill", poly(Q([(60, 25), (63, 27), (63, 30), (59, 29)])), yl)
b.patch(*B.ipt(59, 22), ["KK", "WK", "KK"], E)

if __name__ == "__main__":
    print(d.save(OUT))
