#!/usr/bin/env python3
"""Ayamjago - kampung rooster, single stage (Normal/Fighting).

Brief: the free-range village rooster (ayam jago = 'champion rooster') that struts the
kampung lanes of Routes 308 and 309, crowing at dawn and squaring up to anything that
walks into its yard. Single stage, met at Lv 22-30 by day. Signature: a towering fountain
of glossy green-black sickle tail feathers, plus a big red comb; golden hackle cape.

    .venv/bin/python dev_scripts/new_species/tosa_demo/rural/ayamjago.py
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.abspath(os.path.join(HERE, *[".."] * 4))
sys.path.insert(0, os.path.join(REPO, ".claude/skills/gen3-pokemon-sprites/scripts"))
from spritekit import Design, Transform, blob, ellipse, spiky, poly  # noqa: E402

d = Design("Ayamjago")
gold = d.ramp("gold", "#e09830", n=4)                 # hackle cape, beak, legs
red = d.ramp("red", "#d03828", n=3)                   # comb, wattles, face, wing shoulder
gloss = d.ramp("gloss", tones=["#183c34", "#245848", "#357060", "#58987a"], has_outline=True)  # emerald-black; outline kept off pure black so lit edges stay selective               # glossy green-black tail, chest, flights
d.shiny_ramp("gold", "#e8e0d0")                       # shiny: white hackles ...
d.shiny_ramp("gloss", tones=["#2c2048", "#3c3068", "#544488", "#7c6cb0"])                      # ... and violet-black tail
d.refs = ["combusken", "farfetchd", "swellow", "doduo"]
d.footprint = "claw"
d.meta = {
    "name": "Ayamjago", "category": "Rooster", "types": ["NORMAL", "FIGHTING"],
    "abilities": ["EARLY_BIRD", "SCRAPPY", "DEFIANT"],
    "stats": {"hp": 65, "atk": 100, "def": 62, "spa": 45, "spd": 60, "spe": 98},
    "chain": 1, "stage": 0, "evolves": None,
    "catchRate": 75, "expYield": 152, "growthRate": "MEDIUM_FAST",
    "eggGroups": ["FLYING", "FIELD"], "genderFemale": 25, "eggCycles": 15,
    "height": 9, "weight": 84, "bodyColor": "RED",
    "dex": "It crows at first light and kicks with\nits spurs at anything that strays into its\nyard. A kampung with a strong Ayamjago is\nsaid to never lose a chick to a Zangoose.",
    "biome": "rural", "maps": ["Route308", "Route309"], "levels": [22, 30],
    "role": "fast physical attacker (Atk/Spe like a lighter Hawlucha; Farfetch'd done right)",
    "frontAnim": "ANIM_V_STRETCH", "backAnim": "BACK_ANIM_JOLT_RIGHT",
    "levelUp": [[1, "PECK"], [1, "LEER"], [1, "GROWL"], [5, "QUICK_ATTACK"], [9, "DOUBLE_KICK"],
                [13, "FURY_ATTACK"], [17, "WING_ATTACK"], [21, "REVENGE"], [25, "BULK_UP"],
                [29, "LOW_SWEEP"], [33, "DRILL_PECK"], [37, "FACADE"], [41, "BLAZE_KICK"],
                [45, "HIGH_JUMP_KICK"], [49, "BRAVE_BIRD"]],
    "eggMoves": ["FEATHER_DANCE", "COUNTER", "FOLLOW_ME", "TRIPLE_KICK", "ROOST"],
    "cry": "CRY_COMBUSKEN",
}


def sickle(pose, name, pts, r0, ramp, **o):
    """One sickle tail feather: thick at the root, tapering to a point."""
    n = len(pts)
    radii = [r0 * (1 - 0.75 * i / (n - 1)) for i in range(n)]
    radii[-1] = 0.6
    return pose.tube(name, pts, radii, ramp, **o)


def cape(cx, top, w, h, n, drop, skew=0.0):
    """Hackle cape: rounded top, then n long pointed feathers hanging down (a poly so the
    tips stay sharp). skew slants the tips back (+ = to the right)."""
    import math
    pts = []
    for i in range(13):                       # top half-ellipse, left -> right
        a = math.pi + math.pi * i / 12
        pts.append((cx + w * math.cos(a), top + h * 0.5 + h * 0.5 * math.sin(a)))
    x0, x1 = cx - w, cx + w
    yb = top + h * 0.5
    for k in range(n, 0, -1):                 # zig-zag back from right to left
        xa = x0 + (x1 - x0) * k / n
        xm = x0 + (x1 - x0) * (k - 0.5) / n + skew
        pts.append((xa, yb + (h * 0.5 if k in (n,) else h * 0.25)))
        pts.append((xm, yb + h * 0.5 + drop * (0.7 + 0.3 * math.sin(k * 2.1))))
    pts.append((x0, yb + h * 0.25))
    return poly(pts)


# ------------------------------------------------------------------ front (3/4, facing left)
f = d.front()
# tail fountain, back to front: far sickles darker
sickle(f, "sick3", [(42, 36), (50, 22), (58, 18), (62, 26), (61, 36)], 2.4, gloss, light=-1)
sickle(f, "sick2", [(41, 34), (45, 18), (53, 9), (60, 11), (62, 19)], 2.8, gloss)
sickle(f, "sick1", [(40, 34), (42, 20), (47, 10), (54, 6), (58, 8)], 2.6, gloss, light=1)
f.shape("coverts", spiky(46, 38, 8, 7, spikes=4, depth=0.45, start=280, end=80), gloss)
# far leg (darker) behind the body
f.tube("farleg", [(36, 50), (37, 57)], [1.4, 1.2], gold, light=-1)
f.patch(34, 57, ["..OG.", "OGGGO", ".K.K."], {"O": "gold:0", "G": "gold:1", "K": "black"})
# body: upright teardrop, chest forward to the left
f.shape("body", blob([(22, 36), (26, 29), (35, 28), (44, 32), (47, 40), (43, 48), (34, 52), (26, 49), (21, 43)]), gloss)
# near thigh (feathered) + shank with spur
f.shape("thigh", blob([(26, 45), (31, 43), (34, 47), (32, 52), (27, 52)]), gloss)
f.tube("shank", [(29, 51), (28, 58)], [1.8, 1.5], gold)
f.poly("spur", [(29, 55), (33, 54), (29, 57)], gold)
f.patch(22, 58, ["...OGGO.", "OGGGGGGO", ".KK.K.KK"], {"O": "gold:0", "G": "gold:2", "K": "black"})
# folded near wing: red-brown shoulder, glossy flight feathers stepping back
f.shape("wing", blob([(31, 35), (37, 32), (44, 35), (46, 41), (42, 45), (35, 43)]), red, light=-1)
f.shape("flights", spiky(43, 44, 7, 3.5, spikes=3, depth=0.5, start=20, end=160), gloss, light=1)
# golden hackle cape: long pointed neck feathers spilling over the shoulders
f.shape("hackle", cape(23, 16, 10, 14, 4, 4, skew=1.5), gold)
# head
f.shape("comb", spiky(21, 9, 8.5, 6, spikes=5, depth=0.6, start=180, end=360, phase=0.5), red)
f.shape("head", blob([(14, 17), (17, 11), (23, 9), (28, 12), (29, 18), (26, 23), (19, 25), (14, 22)]), gold)
f.mark("face", "head", blob([(13, 18), (15, 13), (22, 13), (25, 18), (22, 23), (15, 23)]), red)
f.shape("wattle", blob([(12, 21), (17, 20), (18, 26), (15, 30), (12, 28)]), red)
f.shape("beak", poly([(15, 15), (9, 16), (6, 18.5), (8, 20), (15, 21)]), gold, light=1)
# face pixels
f.line([(8, 18), (14, 18)], "gold:0")                         # beak gape
f.patch(17, 14, ["KK....", ".KKKK.", "KWWKKK", "KWKKKK", ".KKKK."], {"K": "black", "W": "white"})   # near eye + brow

# ------------------------------------------------------------------ back (rear 3/4, facing right)
b = d.back()
sickle(b, "sick3", [(22, 44), (14, 30), (6, 26), (2, 34), (3, 44)], 2.8, gloss, light=-1)
sickle(b, "sick2", [(24, 42), (20, 24), (12, 14), (4, 15), (1, 23)], 3.2, gloss)
sickle(b, "sick1", [(26, 42), (24, 24), (19, 12), (11, 7), (6, 9)], 3.0, gloss, light=1)
b.shape("coverts", spiky(19, 46, 10, 9, spikes=4, depth=0.45, start=100, end=260), gloss)
b.shape("body", blob([(11, 57), (15, 45), (27, 37), (43, 37), (55, 45), (58, 58), (56, 66), (11, 66)]), gloss)
# folded near wing on the left flank: three glossy primaries stepping down, red coverts on top
sickle(b, "prim3", [(30, 50), (22, 58), (15, 61)], 3.0, gloss, light=-1)
sickle(b, "prim2", [(29, 47), (20, 54), (12, 56)], 3.2, gloss)
sickle(b, "prim1", [(29, 44), (19, 49), (11, 50)], 3.2, gloss, light=1)
b.shape("wing", blob([(16, 47), (22, 41), (32, 40), (38, 44), (35, 50), (27, 52), (19, 51)]), red, light=-1)
# hackle cape seen from behind: long pointed feathers spilling down the back
b.shape("hackle", cape(45, 18, 14, 17, 5, 5, skew=-1.5), gold)
b.shape("comb", spiky(46, 11, 6, 6, spikes=4, depth=0.6, start=180, end=360, phase=0.5), red)
b.shape("head", blob([(37, 21), (40, 14), (47, 11), (54, 13), (58, 19), (56, 26), (49, 29), (41, 28)]), gold, line="soft")
b.shape("wattle", blob([(55, 25), (59, 24), (60, 31), (56, 32)]), red)
b.shape("beak", poly([(57, 18), (63, 20), (58, 23)]), gold, light=1)
b.mark("face", "head", ellipse(56, 20, 3, 3.5), red)
b.patch(55, 17, ["KK", "K."], {"K": "black"})          # sliver of the near eye

if __name__ == "__main__":
    print(d.save(os.path.join(HERE, "ayamjago")))
