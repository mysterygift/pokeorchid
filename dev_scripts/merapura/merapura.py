#!/usr/bin/env python3
"""Merapura (Water/Steel), the Tosa merlion legendary, from the owner's design (design.png).

The design is a painted illustration, not pixel art, so it is traced part by part at 64 px
(mirrored, to face left like every Gen 3 front) and rendered with spritekit's ramps, form shading,
dither bands and feathered outline. The mane is built from separate strands, the way Suicune's is,
so it keeps the design's flowing locks. Posing and shading follow the Gen 3 legendaries: fills the
box, light from the top-left, cool grey shadows on white like Lugia.

    .venv/bin/python dev_scripts/merapura/merapura.py [--v1] [OUTDIR]   (default out/v2; --v1 -> out/v1)

V1 is the first pass. V2 is the shape, shading and colour pass: brighter, whiter locks and sleeves
with cool shadows (as on Lugia), softer seams in the mane, a fuller head sliver on the back.

cutout.png (made by cutout.py) is the design without its background, used for side-by-side checks.
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.abspath(os.path.join(HERE, "..", ".."))
sys.path.insert(0, os.path.join(REPO, ".claude", "skills", "gen3-pokemon-sprites", "scripts"))
from spritekit import Design, blob, ellipse, poly  # noqa: E402

V1 = "--v1" in sys.argv
ARGS = [a for a in sys.argv[1:] if a != "--v1"]
# V2: more of each white form in its light tones, less in shadow (the design is mostly white)
LIT = {} if V1 else dict(lightfrac=0.34, shadow=0.28, hi=0.07)

class Merapura(Design):
    """Shifts the front 1 px right after rendering, so the far-left claw isn't on the edge."""

    def render(self, pose):
        g = super().render(pose)
        if pose is self._front:
            g = [[None] + row[:-1] for row in g]
        return g


d = Merapura("Merapura")
fur = d.ramp("fur", tones=[(80, 88, 112), (136, 144, 168), (184, 192, 208), (224, 228, 240), (248, 248, 248)],
             has_outline=True)
pad = d.ramp("pad", tones=[(48, 72, 88), (88, 120, 136), (136, 168, 184), (184, 208, 216)], has_outline=True)
coal = d.ramp("coal", tones=[(24, 24, 32), (56, 56, 72), (96, 96, 112)], has_outline=True)
d.color("eye", (48, 168, 136))
# shiny: a gold merlion; pads go sea-teal; charcoal kept; red eye
d.shiny_ramp("fur", tones=[(112, 80, 40), (168, 136, 72), (208, 184, 112), (240, 224, 160), (248, 248, 216)])
d.shiny_ramp("pad", tones=[(32, 80, 88), (56, 128, 136), (96, 176, 176), (152, 216, 208)])
d.shiny_color("eye", (216, 72, 56))
d.refs = ["suicune", "lugia", "kyogre", "entei"]
d.footprint = "paw"
d.meta = {
    "category": "Lion Fish", "types": ["WATER", "STEEL"], "legendary": True,
    "stats": {"hp": 100, "atk": 125, "def": 115, "spa": 80, "spd": 105, "spe": 75},
    "abilities": ["INTIMIDATE", "NONE", "STORM_DRAIN"], "catchRate": 3, "expYield": 300,
    "growthRate": "SLOW", "eggGroups": ["NO_EGGS_DISCOVERED"], "genderFemale": -1, "eggCycles": 120,
    "height": 30, "weight": 3800, "bodyColor": "WHITE", "chain": 1, "stage": 0,
    "dex": "Ancient Tosa worshipped it as a herald\nof good fishing harvests. It is said to\n"
           "surface from the deep only once every\n500 years. Then the nets come up full.",
    "role": "bulky physical guardian; Water/Steel legendary at the top of the Tiksi Temple, Lv 75",
    "frontAnim": "ANIM_GROW_VIBRATE", "backAnim": "BACK_ANIM_SHAKE_GLOW_BLUE",
    "levelUp": [[1, "LEER"], [1, "WATER_GUN"], [1, "METAL_CLAW"], [1, "BITE"], [8, "AQUA_JET"],
                [16, "IRON_DEFENSE"], [24, "SCARY_FACE"], [32, "WATERFALL"], [40, "METAL_SOUND"],
                [48, "IRON_HEAD"], [56, "CRUNCH"], [64, "LIQUIDATION"], [72, "NOBLE_ROAR"],
                [80, "WAVE_CRASH"], [88, "STEEL_BEAM"]],
    "cry": "CRY_MERAPURA",
}


def strand(pose, name, pts, radii, **o):
    o.setdefault("line", "soft")
    for k, v in LIT.items():
        o.setdefault(k, v)
    return pose.tube(name, pts, radii, fur, **o)



# ---- arms and paws. V2 turns the body a little to 3/4, like the Gen 3 legendaries: the far
# (right-hand) arm and paw shrink towards the shoulder, go a tone darker and sit behind the mane.
PAWS = {
    "l": dict(palm=[(1, 25), (4, 22), (9, 22), (12, 26), (12, 31), (9, 35), (4, 35), (1, 31)],
              pad=(6, 29.5, 3.2, 2.8), toes=[(3, 25), (6, 24), (9, 25)],
              claws=[(0, 21), (3, 19), (7, 18), (10, 20)]),
    "r": dict(palm=[(52, 26), (55, 22), (60, 22), (63, 25), (63, 31), (60, 35), (55, 35), (52, 31)],
              pad=(57.5, 29.5, 3.2, 2.8), toes=[(54, 25), (57, 24), (60, 25)],
              claws=[(51, 20), (55, 18), (59, 18), (61, 21)]),
}
ARM = {"l": [(25, 30), (20, 31), (14, 30), (9, 29), (6, 32), (7, 37), (12, 39), (19, 38), (24, 36)],
       "r": [(39, 31), (46, 31), (53, 30), (59, 30), (62, 33), (62, 38), (57, 40), (48, 40), (42, 37)]}
ZIG = {"l": [(x, 29) for x in (12, 15, 18)], "r": [(x, 30) for x in (46, 49, 52)]}
CLAW = [".K", "Kc", "KcK", ".CK"]          # hooked claw: K outline, c lit side, C base


def far(pt, k=0.88, origin=(40, 33)):
    return (origin[0] + (pt[0] - origin[0]) * k - 1, origin[1] + (pt[1] - origin[1]) * k)


def arm_and_paw(side):
    farside = side == "r" and not V1
    T = far if farside else (lambda q: q)
    o = dict(light=-1) if farside else {}
    f.shape("arm_" + side, blob([T(q) for q in ARM[side]]), fur, line="soft", **LIT, **o)
    for x, y in ZIG[side]:
        f.mark("zig_%s%d" % (side, x), "arm_" + side, poly([T((x, y)), T((x + 3, y)), T((x + 1.5, y + 3))]),
               coal, line="tone")
    p = PAWS[side]
    f.shape("paw_" + side, blob([T(q) for q in p["palm"]]), fur, **o)
    cx, cy, rx, ry = p["pad"]
    k = 0.88 if farside else 1
    f.mark("pad_" + side, "paw_" + side, ellipse(*T((cx, cy)), rx * k, ry * k), pad, line="tone", **o)
    for i, q in enumerate(p["toes"]):
        f.mark("toe_%s%d" % (side, i), "paw_" + side, ellipse(*T(q), 1.3 * k, 1.1 * k), pad, line="tone", **o)


def claws(side):
    farside = side == "r" and not V1
    for (x, y) in PAWS[side]["claws"]:
        if farside:
            x, y = far((x, y))
        f.patch(round(x), round(y), CLAW, {"K": "coal:0", "c": "coal:2", "C": "coal:1"})


f = d.front()
# ---- behind: the mane's back and the long locks that fall below the right arm
f.shape("mane_back", blob([(23, 8), (30, 4), (37, 6), (40, 12), (38, 20), (30, 24), (22, 22), (20, 15)]),
        fur, light=-1)
strand(f, "lock_low1", [(42, 30), (48, 38), (54, 44), (57, 50)], [2.5, 3, 2.5, 0.8], light=-1)
strand(f, "lock_low2", [(46, 37), (51, 45), (53, 51)], [2, 2, 0.6], light=-1)
if not V1:
    arm_and_paw("r")
# ---- fish body and tail: a crescent curling down and round to the fin at the left
f.shape("tail", blob([(30, 44), (38, 44), (44, 49), (46, 55), (42, 60), (32, 62), (22, 61), (15, 58),
                      (11, 54), (15, 53), (23, 57), (33, 57), (38, 54), (35, 49)]), fur)
f.shape("fin", poly([(6, 42), (13, 41), (16, 46), (15, 54), (11, 55), (5, 52), (3, 48)]), fur)
f.mark("fin_cap", "fin", poly([(6, 41), (13, 40), (14, 44), (10, 45), (7, 44)]), coal)
f.mark("fin_bolt", "fin", poly([(11, 46), (13, 46), (11, 48), (13, 49), (11, 52), (11, 50), (9, 49),
                                (10, 47)]), coal)
f.shape("body", blob([(25, 30), (33, 28), (40, 30), (42, 36), (40, 44), (35, 49), (30, 47), (26, 40)]), fur)
f.mark("spike_l", "tail", poly([(30, 47), (33, 49), (32, 53), (29, 51)]), coal, line="tone")
f.mark("spike_r", "tail", poly([(42, 46), (46, 48), (44, 52), (41, 49)]), coal, line="tone")
# ---- locks sweeping out to the right
strand(f, "lock_r1", [(31, 5), (37, 8), (41, 12), (44, 15), (47, 16)], [2.5, 3, 2.5, 1.5, 0.4])
strand(f, "lock_r2", [(34, 12), (39, 19), (43, 24), (47, 27)], [3, 3.5, 2.5, 0.5])
arm_and_paw("l")
if V1:
    arm_and_paw("r")
# ---- chest tuft: dark and jagged, pointing down the fish body
f.shape("tuft", poly([(23, 37), (42, 37), (40, 41), (38, 41), (36, 46), (34, 45), (33, 50), (31, 45),
                      (29, 46), (28, 41), (25, 42)]), coal, shadow=0.5)
# ---- locks hanging over the chest and the left shoulder
strand(f, "lock_c", [(31, 21), (35, 27), (39, 32), (42, 35)], [3, 3.5, 2.5, 0.8])
strand(f, "lock_l1", [(24, 12), (20, 19), (18, 27), (19, 35)], [3, 4, 3.5, 1])
strand(f, "lock_l2", [(27, 20), (25, 28), (24, 36)], [2.5, 3, 1])
strand(f, "wisp", [(22, 13), (18, 15), (15, 16)], [1.5, 1, 0.4])
claws("l")
claws("r")
# ---- the head: roaring, snout to the left (the face the owner picked)
f.shape("head", blob([(23, 10), (27, 7), (32, 8), (35, 12), (34, 17), (31, 20), (28, 22), (25, 21),
                      (23, 17), (21, 13)]), fur, **LIT)
f.mark("mouth", "head", poly([(23, 15), (28, 14), (30, 17), (29, 20), (25, 19)]), coal, tone=1)
f.mark("tongue", "head", ellipse(27, 18.3, 1.6, 1.0), pad)
f.patch(28, 12, ["KKKK.", ".KEEK", "..KK."], {"K": "black", "E": "eye"})      # angled eye + brow
f.patch(24, 12, ["K.K"], {"K": "fur:0"})                                         # nostril slits
f.px(28, 15, "white")                                                            # upper fang
f.px(26, 19, "white")                                                            # lower fang
# crystal chips floating round it
for (x, y) in ((16, 17), (40, 9), (37, 24), (47, 25), (27, 49), (51, 44), (29, 8)):
    f.patch(x, y, [".W.", "WlK", ".K."], {"W": "white", "l": "fur:3", "K": "fur:0"})

# ---------------------------------------------------------------- back
# Rear 3/4 from above and behind, facing right and away: the mane's long back, both arms out
# with the backs of the paws and the claw tips, the tail fin low on the left, and only a sliver
# of snout and eye at the right. Bigger than the front and cut by the bottom edge, like vanilla.
b = d.back()
b.shape("fin_b", poly([(2, 50), (10, 47), (16, 52), (17, 64), (4, 64), (1, 57)]), fur, light=-1)
b.mark("fin_b_cap", "fin_b", poly([(2, 50), (10, 47), (12, 51), (6, 54), (2, 55)]), coal)
b.mark("fin_b_bolt", "fin_b", poly([(9, 55), (11, 55), (9, 58), (11, 59), (9, 63), (9, 60), (7, 59), (8, 57)]),
       coal)
b.shape("body_b", blob([(18, 38), (44, 37), (49, 48), (46, 64), (16, 64), (14, 50)]), fur)
b.shape("arm_lb", blob([(24, 36), (17, 35), (11, 33), (6, 35), (6, 41), (12, 45), (20, 45), (25, 42)]), fur,
        line="soft", **LIT)
b.shape("arm_rb", blob([(42, 36), (49, 34), (55, 33), (60, 36), (60, 42), (54, 46), (46, 45), (41, 41)]), fur,
        line="soft", **LIT)
for x in (12, 16, 20):
    b.mark("zig_lb%d" % x, "arm_lb", poly([(x, 33), (x + 3, 33), (x + 1.5, 36)]), coal, line="tone")
for x in (45, 49, 53):
    b.mark("zig_rb%d" % x, "arm_rb", poly([(x, 33), (x + 3, 33), (x + 1.5, 36)]), coal, line="tone")
for side, palm, claws in (("l", [(1, 31), (4, 26), (10, 25), (13, 29), (12, 36), (7, 39), (2, 37)],
                           [(1, 23), (4, 22), (8, 22)]),
                          ("r", [(54, 29), (58, 24), (62, 25), (64, 30), (63, 37), (58, 39), (54, 36)],
                           [(56, 21), (59, 20), (62, 21)])):
    b.shape("paw_b" + side, blob(palm), fur)
    for (x, y) in claws:
        b.patch(x, y, [".K", "Kc", "KcK", ".CK"], {"K": "coal:0", "c": "coal:2", "C": "coal:1"})
# the mane from behind: a big round crown over the back of the head, then locks narrowing down
# the back with their tips past the body
b.shape("crown_b", blob([(22, 17), (28, 9), (38, 6), (48, 9), (53, 18), (51, 28), (42, 33), (30, 33),
                         (22, 28)]), fur, **LIT)
for i, (pts, r) in enumerate((
        ([(28, 22), (25, 32), (22, 42), (21, 52)], [4, 4.5, 3.5, 0.8]),
        ([(36, 24), (35, 36), (33, 48), (33, 58)], [4.5, 5, 4, 0.8]),
        ([(44, 22), (46, 32), (45, 42), (46, 50)], [4, 4, 3, 0.8]),
        ([(30, 8), (34, 14), (38, 20)], [2.5, 3, 1.5]),
        ([(41, 8), (46, 14), (49, 20)], [2, 2.5, 1]))):
    strand(b, "lock_b%d" % i, pts, r)
# the head's far side: a sliver of cheek, snout and eye corner past the mane at the right
if V1:
    b.shape("head_b", blob([(46, 12), (52, 11), (56, 14), (55, 19), (51, 21), (47, 18)]), fur, z=3)
    b.patch(53, 13, ["KK", ".E"], {"K": "black", "E": "eye"})
    b.patch(54, 17, ["KKK"], {"K": "coal:1"})
else:
    # V2: the cheek and the roaring snout turned a little towards us, past the mane's edge
    b.shape("head_b", blob([(45, 11), (52, 9), (58, 12), (60, 17), (57, 22), (51, 23), (46, 19)]), fur,
            z=3, **LIT)
    b.mark("mouth_b", "head_b", poly([(55, 17), (60, 16), (59, 21), (55, 20)]), coal, tone=1)
    b.patch(54, 13, ["KKK", ".EK"], {"K": "black", "E": "eye"})
    b.px(57, 20, "white")
for (x, y) in ((12, 18), (52, 46), (24, 6), (59, 48)):
    b.patch(x, y, [".W.", "WlK", ".K."], {"W": "white", "l": "fur:3", "K": "fur:0"})

if __name__ == "__main__":
    out = ARGS[0] if ARGS else os.path.join(HERE, "out", "v1" if V1 else "v2")
    print(d.save(out))
