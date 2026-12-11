#!/usr/bin/env python3
"""Sawahorn - adult water buffalo, final of the Kerbub -> Sawahorn line (Normal/Ground).

Brief: Kerbub grown into a paddy-ploughing bull (sawah = rice paddy). Head low, ready to
charge; the calf's crescent horns have become one huge swept-back crescent wider than its
body (signature). It wallows so much that rice seedlings take root in the mud saddle on
its back. Route 308 (rare, 23-25) and Route 309 (25-30).

    .venv/bin/python dev_scripts/new_species/tosa_demo/rural/sawahorn.py
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.abspath(os.path.join(HERE, *[".."] * 4))
sys.path.insert(0, os.path.join(REPO, ".claude/skills/gen3-pokemon-sprites/scripts"))
from spritekit import Design, Ramp, Transform, blob, ellipse, spiky  # noqa: E402


def ramp2(base, outline):
    """spritekit has no n=2 auto ramp: build n=3 and drop one end."""
    t = Ramp.auto("_", base, n=3, outline=outline).tones
    return t[:3] if outline else t[1:]

d = Design("Sawahorn")
hide = d.ramp("hide", "#6c7898", n=4)                 # same slate hide as Kerbub, a shade darker
mud = d.ramp("mud", tones=ramp2("#9c7048", True), has_outline=True)   # paddy mud: outline + 2
ivory = d.ramp("ivory", "#dcc89c", n=3)               # horns + muzzle (its light tone is the eye glint)
rice = d.ramp("rice", tones=ramp2("#70b038", False), has_outline=False)  # seedlings in the mud saddle
d.shiny_ramp("hide", "#c08888")                       # shiny: pink albino buffalo (as Kerbub)
d.shiny_ramp("mud", tones=ramp2("#7c6c58", True))
d.refs = ["tauros", "miltank", "donphan", "camerupt"]
d.footprint = "hoof"
d.meta = {
    "name": "Sawahorn", "category": "Paddy Bull", "types": ["NORMAL", "GROUND"],
    "abilities": ["THICK_FAT", "SAP_SIPPER", "STAMINA"],
    "stats": {"hp": 95, "atk": 105, "def": 95, "spa": 45, "spd": 70, "spe": 60},
    "chain": 2, "stage": 1, "evolves": None,
    "catchRate": 75, "expYield": 172, "growthRate": "MEDIUM_FAST",
    "eggGroups": ["FIELD", "FIELD"], "genderFemale": 50, "eggCycles": 20,
    "height": 17, "weight": 1650, "bodyColor": "GRAY",
    "dex": "Rice seedlings sprout in the mud caked on\nits back. One Sawahorn can plough a whole\npaddy by noon, so kampung farmers once\npaid it in mangoes. It charges if mocked.",
    "biome": "rural", "maps": ["Route308", "Route309"], "levels": [23, 30],
    "role": "bulky physical attacker (Bouffalant/Donphan-like, a little slower)",
    "frontAnim": "ANIM_V_SHAKE", "backAnim": "BACK_ANIM_V_SHAKE",
    "levelUp": [[0, "HORN_ATTACK"], [1, "TACKLE"], [1, "GROWL"], [4, "MUD_SLAP"],
                [7, "DEFENSE_CURL"], [10, "ROLLOUT"], [13, "HEADBUTT"], [16, "MUD_SHOT"],
                [19, "WORK_UP"], [22, "BULLDOZE"], [27, "TAKE_DOWN"], [32, "REST"],
                [37, "HORN_LEECH"], [42, "DOUBLE_EDGE"], [47, "EARTHQUAKE"], [53, "HIGH_HORSEPOWER"]],
    "eggMoves": ["SLACK_OFF", "BODY_SLAM", "MUD_SPORT", "ENDURE"],
    "cry": "CRY_TAUROS",
}


def Bl(T, pts):
    return blob(T.pts(pts))


def Sp(T, cx, cy, rx, ry, **k):
    x, y = T.pt(cx, cy)
    return spiky(x, y, rx * T.s, ry * T.s, **k)


def El(T, cx, cy, rx, ry):
    x, y = T.pt(cx, cy)
    return ellipse(x, y, rx * T.s, ry * T.s)


BOOT = dict(spikes=3, depth=0.35, start=190, end=350)


def blade(pose, name, T, base, tip, r=1.0, **o):
    pose.tube(name, T.pts([base, ((base[0] + tip[0]) / 2, (base[1] + tip[1]) / 2 - 0.5), tip]),
              T.r([r, r * 0.8, 0.4]), rice, line="black", **o)


# ------------------------------------------------------------------ front (3/4, facing left)
T = Transform(0.88, anchor=(32, 61))
TH = Transform(0.88, anchor=(32, 61), dx=-1, dy=2)   # head group: lowered, charging
f = d.front()
f.tube("tail", T.pts([(54, 40), (58, 38), (60, 32)]), T.r([1.5, 1.4, 1.3]), hide)
f.shape("tailtuft", Bl(T, [(60, 33), (58, 30), (60, 24), (62.5, 29), (62, 33)]), hide, light=-1)
# far legs
f.tube("farhind", T.pts([(53, 48), (54, 57)]), T.r(3.4), hide, light=-1)
f.mark("farhind_mud", "farhind", Sp(T, 54, 60, 5, 6, **BOOT), mud, light=-1)
f.tube("farfront", T.pts([(36, 50), (36, 57)]), T.r(3.4), hide, light=-1)
f.mark("farfront_mud", "farfront", Sp(T, 36, 60, 5, 6, **BOOT), mud, light=-1)
# rice seedlings behind the saddle top
blade(f, "rice1", T, (41, 31), (39, 22), 1.2)
blade(f, "rice2", T, (44, 31), (46, 21), 1.2)
blade(f, "rice3", T, (47, 32), (52, 25), 1.0)
# body: heavy barrel, shoulder hump at left-centre, rump up-right
f.shape("body", Bl(T, [(20, 42), (26, 32), (36, 28), (48, 29), (56, 33), (58, 42), (55, 50), (42, 54), (28, 53), (21, 49)]), hide)
f.mark("saddle", "body", Bl(T, [(33, 30), (40, 28), (50, 29), (56, 33), (56, 37), (52, 36), (50, 40), (47, 36), (42, 38), (39, 42), (37, 37), (33, 36)]), mud)
f.mark("bellymud", "body", Sp(T, 40, 57, 18, 5, spikes=6, depth=0.4, start=180, end=360), mud)
# near hind haunch + foot
f.shape("haunch", Bl(T, [(44, 44), (49, 38), (55, 40), (57, 47), (55, 58), (47, 58), (45, 51)]), hide)
f.mark("haunch_mud", "haunch", Sp(T, 51, 61, 7, 7, **BOOT), mud)
# near front leg: thick column
f.tube("nearfront", T.pts([(28, 46), (28, 57)]), T.r(4.3), hide)
f.mark("nearfront_mud", "nearfront", Sp(T, 28, 61, 6, 7, **BOOT), mud)
# horns: one huge swept crescent. Far horn out left and back; near horn back over the shoulder.
f.tube("hornfar", TH.pts([(15, 25), (8, 22), (4, 15), (6, 8), (11, 4)]), TH.r([3.4, 3.2, 2.6, 1.8, 0.8]), ivory, light=-1)
f.tube("hornnear", TH.pts([(25, 24), (33, 20), (40, 14), (42, 7), (40, 2)]), TH.r([3.8, 3.6, 3.0, 2.0, 0.9]), ivory)
f.shape("earfar", Bl(TH, [(14, 30), (7, 30), (5, 34), (11, 35)]), hide, light=-1)
# head: lowered, in front of the shoulder
f.shape("head", Bl(TH, [(9, 36), (11, 28), (17, 23), (25, 23), (31, 28), (31, 37), (26, 44), (15, 46), (9, 42)]), hide)
f.shape("forelock", Bl(TH, [(15, 27), (15, 22), (19, 18), (25, 17), (29, 20), (25, 21), (26, 25), (21, 28)]), hide, light=1, line="soft")   # cowlick, as Kerbub
f.shape("earnear", Bl(TH, [(29, 32), (35, 32), (39, 35), (33, 36)]), hide)
f.shape("muzzle", Bl(TH, [(5, 41), (7, 36), (15, 36), (20, 40), (17, 47), (9, 47)]), ivory, line="soft")
# face: fierce, brows slanting down to the nose; eyes low on the head
G = {"K": "black", "W": "ivory:3", "I": "mud:1"}
f.px(*TH.ipt(5.5, 39), "black")                                # far nostril on the contour
x, y = TH.ipt(11, 39)
f.patch(x, y, ["KK"], {"K": "mud:0"})                         # near nostril
x, y = TH.ipt(12.5, 32)
f.patch(x, y, ["K..", "KKK", "KWK", "KKK"], G)                # far eye, narrow
x, y = TH.ipt(19, 31)
f.patch(x, y, ["....KK", ".KKKK.", "KWWIK.", "KWIIK.", ".KKK.."], G)   # near eye + brow
f.line(TH.pts([(9, 45), (12, 46), (16, 45)]), "mud:0")        # set mouth

# ------------------------------------------------------------------ back (rear 3/4, facing right)
B = Transform(1.0, anchor=(32, 64))
b = d.back()
b.tube("hornL", B.pts([(30, 25), (22, 22), (16, 16), (15, 9), (19, 4)]), B.r([3.8, 3.6, 3.0, 2.0, 1.0]), ivory, light=-1)
b.tube("hornR", B.pts([(47, 22), (55, 18), (59, 11), (58, 5), (54, 2)]), B.r([3.8, 3.6, 3.0, 2.0, 1.0]), ivory)
b.shape("earL", Bl(B, [(31, 31), (24, 30), (22, 34), (29, 36)]), hide, light=-1)
b.shape("head", Bl(B, [(30, 34), (32, 25), (39, 20), (48, 20), (55, 26), (57, 35), (51, 42), (37, 42)]), hide)
b.shape("forelock", Bl(B, [(38, 25), (38, 20), (42, 17), (47, 16), (51, 19), (47, 20), (48, 24), (43, 26)]), hide, light=1, line="soft")
b.shape("earR", Bl(B, [(54, 30), (61, 29), (63, 33), (57, 35)]), hide)
b.tube("tail", B.pts([(10, 50), (5, 45), (3, 38)]), B.r([1.8, 1.8, 1.6]), hide)
b.shape("tailtuft", Bl(B, [(3, 39), (1, 35), (3, 29), (6, 34), (5, 38)]), hide, light=-1)
blade(b, "rice1", B, (14, 42), (11, 33), 1.4)
blade(b, "rice2", B, (18, 40), (19, 30), 1.4)
blade(b, "rice3", B, (23, 39), (28, 31), 1.2)
b.shape("body", Bl(B, [(4, 58), (7, 46), (17, 38), (30, 37), (44, 39), (55, 40), (62, 48), (64, 68), (4, 68)]), hide)
b.mark("saddle", "body", Bl(B, [(8, 47), (17, 39), (30, 38), (38, 40), (35, 45), (30, 44), (27, 50), (23, 45), (17, 47), (14, 53), (11, 49)]), mud)
b.mark("bodymud", "body", Sp(B, 34, 68, 32, 7, spikes=9, depth=0.4, start=180, end=360), mud)
b.shape("haunch", Bl(B, [(3, 60), (6, 50), (15, 48), (21, 55), (19, 68), (3, 68)]), hide)
b.mark("haunchmud", "haunch", Sp(B, 12, 68, 11, 6, spikes=3, depth=0.4, start=180, end=360), mud)
b.shape("muzzle", Bl(B, [(56, 37), (59, 35), (63, 38), (60, 42)]), ivory, line="soft")
b.patch(56, 31, ["KKK", "KK."], {"K": "black"})          # sliver of the near eye + brow

if __name__ == "__main__":
    print(d.save(os.path.join(HERE, "sawahorn")))
