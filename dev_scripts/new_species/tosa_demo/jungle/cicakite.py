#!/usr/bin/env python3
"""Cicakite: Tosa's flying dragon (Draco lizard), single stage, Route 304 / Galangal Forest.

    .venv/bin/python dev_scripts/new_species/tosa_demo/jungle/cicakite.py

Name: cicak terbang (Malay "flying gecko", the local name for Draco lizards) + kite.
Body plan: hovering glider, 3/4 left. Signature: two ribbed fan wings (patagia) raised in a V
over the back, plus a bright yellow throat flag (dewlap) it flicks at rivals.
"""
import math
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.abspath(os.path.join(HERE, *[".."] * 4))
sys.path.insert(0, os.path.join(REPO, ".claude/skills/gen3-pokemon-sprites/scripts"))
from spritekit import Design, Mask, blob, ellipse, poly, spiky, tube  # noqa: E402


def fan(px, py, r, a0, a1, ribs, scallop=0.86, r0=2.0):
    """Fan-shaped wing membrane: pivot (px, py), radius r, from angle a0 to a1 (deg, 0 = right,
    -90 = up). The rim dips between `ribs` rib tips, so the trailing edge is scalloped."""
    pts = [(px + r0 * math.cos(math.radians(a0 - 90)), py + r0 * math.sin(math.radians(a0 - 90)))]
    N = ribs * 6
    for i in range(N + 1):
        t = i / N
        a = a0 + (a1 - a0) * t
        f = (t * ribs) % 1.0
        rr = r * (1 - (1 - scallop) * math.sin(math.pi * f))
        pts.append((px + rr * math.cos(math.radians(a)), py + rr * math.sin(math.radians(a))))
    pts.append((px + r0 * math.cos(math.radians(a1 + 90)), py + r0 * math.sin(math.radians(a1 + 90))))
    return poly(pts)


def linemask(points):
    m = Mask()
    for (x0, y0), (x1, y1) in zip(points, points[1:]):
        n = int(max(abs(x1 - x0), abs(y1 - y0)) * 2) + 1
        for i in range(n + 1):
            x = int(round(x0 + (x1 - x0) * i / n))
            y = int(round(y0 + (y1 - y0) * i / n))
            if 0 <= x < 64 and 0 <= y < 64:
                m.b[y][x] = True
    return m


def ribs(px, py, r, a0, a1, n, inner=0.25):
    """Rib lines from near the pivot out to each rib tip."""
    m = Mask()
    for i in range(n + 1):
        a = math.radians(a0 + (a1 - a0) * i / n)
        m = m | linemask([(px + r * inner * math.cos(a), py + r * inner * math.sin(a)),
                          (px + (r - 1) * math.cos(a), py + (r - 1) * math.sin(a))])
    return m


def cicakite():
    d = Design("Cicakite")
    sk = d.ramp("skin", "#58a048")                       # green scales, 4 tones + outline
    wing = d.ramp("wing", "#f08838", n=3)                # orange patagium + dark rib tone
    flag = d.ramp("flag", "#f8d050", n=3, outline=False)  # throat flag / belly
    band = d.ramp("band", tones=["#b83828"], has_outline=False)  # dark red rim on the wings
    d.shiny_ramp("skin", "#8868c8")                      # shiny: violet body, wings kept
    d.refs = ["flygon", "gligar", "vibrava", "altaria"]
    d.footprint = "none"
    d.elevation = 8
    d.meta = {
        "name": "Cicakite", "category": "Kite Lizard", "types": ["DRAGON", "FLYING"],
        "abilities": ["INTIMIDATE", "TANGLED_FEET", "WIND_RIDER"],
        # fast mixed glider: Swellow-like speed (60/85/60/75/50/125), a little bulkier
        "stats": {"hp": 60, "atk": 80, "def": 60, "spa": 75, "spd": 60, "spe": 110},
        "chain": 1, "stage": 0,
        "catchRate": 45, "expYield": 158, "growthRate": "SLOW",
        "eggGroups": ["DRAGON", "FLYING"], "genderFemale": 50, "eggCycles": 25,
        "height": 7, "weight": 45, "bodyColor": "GREEN",
        "dex": "It glides from tree to tree on Route 304\non wings of stretched skin. Rivals flick\ntheir yellow throat flags at each other\nuntil one of them loses its nerve.",
        "biome": "jungle", "maps": ["Route304", "GalangalForest"], "levels": [30, 37], "time": "day",
        "role": "fast mixed glider; the highland forest's rare early Dragon",
        "frontAnim": "ANIM_H_SLIDE_WOBBLE", "backAnim": "BACK_ANIM_CONCAVE_ARC_SMALL",
        "levelUp": [[1, "TACKLE"], [1, "LEER"], [1, "GUST"], [5, "QUICK_ATTACK"], [10, "TWISTER"],
                    [14, "WING_ATTACK"], [19, "DRAGON_BREATH"], [24, "AGILITY"], [29, "AIR_CUTTER"],
                    [33, "ACROBATICS"], [37, "DRAGON_PULSE"], [42, "TAILWIND"], [46, "DRAGON_DANCE"],
                    [51, "AIR_SLASH"], [56, "OUTRAGE"]],
        "eggMoves": ["U_TURN", "DETECT", "DRAGON_RUSH", "SUCKER_PUNCH", "ROOST"],
        "cry": "CRY_FLYGON",
    }

    f = d.front()
    # far wing: raised behind the back, up and to the right, darker
    f.shape("farwing", fan(33, 34, 21, -125, -70, 3), wing, light=-1, profile="flat")
    f.mark("farribs", "farwing", ribs(33, 34, 21, -125, -70, 3, inner=0.35), wing, tone=1)
    f.mark("farwingband", "farwing", fan(33, 34, 21, -125, -70, 3) - fan(33, 34, 17.5, -128, -67, 3, r0=0), band, tone=0)
    # tail: long and thin, trailing right and curling up at the tip
    f.tube("tail", [(42, 42), (50, 48), (57, 49), (61, 45), (60, 39)], [4, 3, 2.5, 2, 1.5], sk)
    # far legs (darker), splayed
    f.tube("farhind", [(44, 44), (49, 50)], 2, sk, light=-1)
    f.tube("farfront", [(30, 38), (34, 45)], 2, sk, light=-1)
    # nuchal crest: a row of little dark spines along the neck and back (the dragon read)
    for i, (x, y) in enumerate([(27, 27), (32, 30), (37, 33), (42, 37)]):
        f.poly("spine%d" % i, [(x - 3, y + 3), (x, y - 3), (x + 2, y + 3)], sk, light=-1)
    # body: slender, diagonal from the head down to the tail
    f.tube("body", [(24, 31), (32, 36), (40, 41), (45, 43)], [6, 7, 6.5, 4.5], sk)
    f.mark("belly", "body", tube([(25, 37), (33, 42), (42, 45)], [3, 3.5, 2.5]), flag)
    # near wing: in front, bigger, spread out to the right from the flank
    f.shape("nearwing", fan(37, 38, 25, -50, 12, 4), wing, profile="flat")
    f.mark("nearribs", "nearwing", ribs(37, 38, 25, -50, 12, 4, inner=0.35), wing, tone=1)
    f.mark("nearwingband", "nearwing", fan(37, 38, 25, -50, 12, 4) - fan(37, 38, 21.5, -53, 15, 4, r0=0), band, tone=0)
    # near legs: little splayed lizard legs below
    f.tube("nearhind", [(40, 45), (37, 51)], 2.4, sk)
    f.tube("nearfront", [(26, 37), (22, 43)], 2.4, sk)
    # throat flag (the dewlap it flicks at rivals), then the big head
    f.shape("flag", blob([(11, 29), (20, 29), (19, 34), (15, 44), (12, 36)]), flag)
    head = blob([(6, 25), (9, 19), (16, 15), (24, 16), (28, 22), (27, 29), (20, 32), (11, 31)])
    f.shape("head", head, sk)
    f.tube("hornfar", [(19, 17), (23, 12), (27, 10)], [2, 1.4, 0.8], sk, light=-1, z=f.part("head").z - 0.5)
    f.tube("horn", [(22, 18), (28, 14), (32, 13)], [2.2, 1.6, 0.9], sk)
    # eyes: big, round, low on the face; far eye squashed against the snout bridge
    f.patch(11, 21, ["KK", "WK", "KK", "K."], {"K": "black", "W": "white"})
    f.patch(16, 20, [".KKK.", "KWWKK", "KWKKK", "KKKKK", ".KKK."], {"K": "black", "W": "white"})
    f.px(7, 25, "black")
    f.line([(8, 28), (11, 29), (14, 29)], "skin:0")

    b = d.back()
    # wings spread wide like a kite, seen from above-behind: near (left) bigger and lower
    b.shape("wingR", fan(42, 48, 21, -40, 20, 3), wing, profile="flat", light=-1)
    b.mark("ribsR", "wingR", ribs(42, 48, 21, -40, 20, 3, inner=0.35), wing, tone=1)
    b.mark("wingRband", "wingR", fan(42, 48, 21, -40, 20, 3) - fan(42, 48, 17.5, -43, 23, 3, r0=0), band, tone=0)
    b.shape("wingL", fan(28, 50, 27, -205, -115, 4), wing, profile="flat")
    b.mark("ribsL", "wingL", ribs(28, 50, 27, -205, -115, 4, inner=0.35), wing, tone=1)
    b.mark("wingLband", "wingL", fan(28, 50, 27, -205, -115, 4) - fan(28, 50, 23.5, -208, -112, 4, r0=0), band, tone=0)
    # tail on the left, curling up
    b.tube("tail", [(28, 62), (16, 63), (9, 58), (7, 50), (10, 45)], [4.5, 4, 3, 2.5, 2], sk)
    b.tube("legL", [(28, 56), (19, 60)], 3, sk)
    b.tube("armL", [(30, 44), (22, 46)], 2.6, sk)
    bodyb = blob([(26, 62), (25, 50), (29, 42), (37, 38), (45, 44), (46, 56), (45, 66), (26, 66)])
    b.shape("body", bodyb, sk)
    b.tube("legR", [(44, 56), (50, 60)], 3, sk, light=-1)
    # spine ridge running down the middle of the back
    for i, (x, y) in enumerate([(36, 44), (35, 50), (35, 56), (35, 62)]):
        b.mark("bspine%d" % i, "body", poly([(x - 2, y + 2), (x, y - 1), (x + 2, y + 2), (x, y + 1)]), sk, tone=1)
    headb = blob([(33, 37), (35, 30), (41, 25), (49, 25), (56, 29), (58, 34), (53, 38), (44, 41), (37, 41)])
    b.shape("head", headb, sk)
    b.tube("hornR", [(45, 27), (47, 20), (49, 16)], [2.2, 1.6, 0.9], sk, light=-1, z=b.part("head").z - 0.5)
    b.tube("hornL", [(39, 28), (35, 21), (33, 17)], [2.2, 1.6, 0.9], sk)
    b.shape("flag", blob([(50, 39), (56, 37), (56, 46)]), flag)
    b.patch(54, 30, ["KK", "WK", "K."], {"K": "black", "W": "white"})
    return d


if __name__ == "__main__":
    d = cicakite()
    print(d.save(os.path.join(HERE, "cicakite")))
