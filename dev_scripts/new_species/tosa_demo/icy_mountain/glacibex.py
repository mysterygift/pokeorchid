#!/usr/bin/env python3
"""Glacibex - Ice/Fighting glacier ibex, final of a 2-stage line (Aiskid -> Glacibex, Ice Stone).

Brief: the king of Tiksi's frozen Route 409 (61-64, day), where it leaps between the ice shelves
that Regice's chill has frozen over the route. Riffs on the Siberian / Alpine ibex and the
rutting clashes that echo across scree slopes. Role: late-game physical attacker, fast and
hard-hitting but frail on the special side; fills the open snow-ibex niche and gives Tiksi an
Ice/Fighting type (only Crabominable has it). Signature feature: two huge ridged scimitar horns
of glacier ice sweeping back over the whole body (Aiskid's crystal buds, exaggerated), plus the
woolly shoulder mane and goat beard kept from the basic.

Pose plan (front, 3/4 facing left): far horn (dark) -> tail tuft -> far legs (dark) -> body ->
near haunch + hind leg -> near front leg -> wool mane/beard -> head -> near ear -> near horn.
Fierce eyes (white sclera, ice iris, slanted brow) low on the face; near eye ~(20,27).
Refs: stantler (hooved standing final), houndoom (horned quadruped), absol, tauros.
Stats: Atk/Spe like Sawsbuck (100/95), a little bulkier and harder-hitting; 495 BST is at the
upper quartile for a 2-stage final, fitting a Lv 61-64 post-game Ice Stone evolution.
"""
import math
import os
import sys

ROOT = "/Users/arandavies/Documents/pokedev"
sys.path.insert(0, os.path.join(ROOT, ".claude/skills/gen3-pokemon-sprites/scripts"))
import spritekit as sk  # noqa: E402
from spritekit import Design, Transform  # noqa: E402

# ---- workaround: spritekit has no pose-level scale, so every coordinate in this sketch goes
# through the current Transform (CUR) - mask builders and pose calls alike. Pixel patches (eyes)
# are only re-anchored, not scaled, which keeps a basic's eyes big.
CUR = [Transform(1.0)]


def blob(pts):
    return sk.blob(CUR[0].pts(pts))


def ellipse(cx, cy, rx, ry, rot=0):
    return sk.ellipse(*CUR[0].pt(cx, cy), CUR[0].r(rx), CUR[0].r(ry), rot)


def spiky(cx, cy, rx, ry, **k):
    return sk.spiky(*CUR[0].pt(cx, cy), CUR[0].r(rx), CUR[0].r(ry), **k)


def rect(x0, y0, x1, y1):
    return sk.rect(*CUR[0].ipt(x0, y0), *CUR[0].ipt(x1, y1))


class Scaled:
    def __init__(self, pose, T):
        self.p, self.T = pose, T
        CUR[0] = T

    def shape(self, name, mask, ramp, **o):
        return self.p.shape(name, mask, ramp, **o)

    def mark(self, name, on, mask, ramp, **o):
        return self.p.mark(name, on, mask, ramp, **o)

    def tube(self, name, pts, radii, ramp, **o):
        return self.p.tube(name, self.T.pts(pts), self.T.r(radii), ramp, **o)

    def poly(self, name, pts, ramp, **o):
        return self.p.poly(name, self.T.pts(pts), ramp, **o)

    def line(self, pts, c):
        self.p.line([self.T.ipt(x, y) for x, y in pts], c)

    def patch(self, x, y, rows, legend):
        self.p.patch(*self.T.ipt(x, y), rows, legend)

    def px(self, x, y, c):
        self.p.px(*self.T.ipt(x, y), c)

OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "glacibex")


def cloud(cx, cy, rx, ry, br, bumps=9, start=0, end=360, core=0.75):
    """Scalloped wool cloud (core ellipse + rim bumps); same helper as aiskid.py."""
    m = ellipse(cx, cy, rx * core, ry * core)
    for i in range(bumps):
        a = math.radians(start + (end - start) * (i + 0.5) / bumps)
        m = m | ellipse(cx + (rx - br * 0.7) * math.cos(a), cy + (ry - br * 0.7) * math.sin(a), br, br * 0.9)
    return m


def ridges(pose, pts, colour, every=2, length=2):
    """Annulation ridges across a horn: short lines on the outer (upper) side of the curve."""
    for (x0, y0), (x1, y1) in zip(pts[::every], pts[1::every]):
        dx, dy = x1 - x0, y1 - y0
        L = math.hypot(dx, dy) or 1
        nx, ny = dy / L, -dx / L
        pose.line([(x0, y0), (x0 + nx * length, y0 + ny * length)], colour)


d = Design("Glacibex")
# hand-picked: the auto ramp of a near-white base gives two almost identical top tones
wool = d.ramp("wool", tones=["#485070", "#a0a8c8", "#d0d8e8", "#f0f0f8"], has_outline=True)
hide = d.ramp("hide", "#7484bc", n=3)
pink = d.ramp("pink", tones=["#e098a8"], has_outline=False)
ice = d.ramp("ice", "#78c8f0", n=3)
d.shiny_ramp("wool", "#e8d0a0")
d.shiny_ramp("hide", "#a87058")
d.shiny_ramp("ice", "#f0a0c8")
d.shiny_ramp("pink", tones=["#e0a0b0"])
d.refs = ["stantler", "houndoom", "absol", "tauros"]
d.footprint = "hoof"

f = Scaled(d.front(), Transform(0.87, anchor=(30, 60)))
hornfar = [(18, 22), (21, 12), (30, 5), (40, 3), (48, 6)]
f.tube("hornfar", hornfar, [3.0, 2.8, 2.4, 1.8, 1.0], ice, light=-1)
f.shape("tail", spiky(55, 33, 4, 4, spikes=5, depth=0.4), wool)
f.tube("farhind", [(50, 43), (52, 51), (50, 59)], [3.2, 2.0, 2.0], hide, light=-1)
f.tube("farfront", [(34, 44), (35, 52), (34, 59)], [3.2, 2.0, 2.0], hide, light=-1)
f.shape("body", blob([(26, 34), (34, 30), (46, 30), (54, 34), (55, 42), (49, 47), (34, 47), (27, 43)]), hide)
f.mark("belly", "body", cloud(39, 48, 12, 4, 2.4, bumps=6, start=180, end=360), wool)
f.shape("haunch", blob([(43, 34), (50, 32), (55, 38), (53, 47), (47, 50), (43, 44)]), hide, line="soft")
f.tube("nearhind", [(48, 46), (45, 53), (47, 60)], [3.4, 2.2, 2.3], hide)
f.tube("nearfront", [(29, 44), (23, 50), (25, 55)], [3.4, 2.4, 2.4], hide)
for leg, x, y in (("farhind", 50, 59), ("farfront", 34, 59), ("nearhind", 47, 60)):
    f.mark(leg + "hoof", leg, rect(x - 4, y - 1, x + 4, y + 3), hide, tone=0)
f.mark("nearfronthoof", "nearfront", rect(22, 54, 29, 59), hide, tone=0)
f.shape("mane", cloud(29, 35, 9, 9, 3.2, bumps=8), wool)
f.shape("beard", blob([(9, 34), (17, 36), (16, 42), (13, 47), (10, 41)]), wool)
f.shape("head", blob([(5, 31), (8, 24), (15, 18), (25, 18), (31, 23), (31, 30), (25, 35), (16, 37), (7, 36)]), hide)
f.mark("muzzle", "head", blob([(3, 32), (5, 30), (10, 31), (12, 35), (9, 38), (4, 37)]), wool)
f.shape("earnear", blob([(28, 25), (36, 24), (37, 27), (30, 29)]), hide)
f.mark("earin", "earnear", blob([(30, 26), (35, 25), (35, 27), (31, 27)]), pink)
horn = [(23, 22), (27, 12), (36, 6), (46, 6), (53, 11), (57, 19)]
f.tube("hornnear", horn, [3.8, 3.4, 3.0, 2.5, 1.8, 0.8], ice)
ridges(f, [(25, 15), (28, 11), (31, 8), (35, 6), (39, 5), (43, 5), (47, 6), (50, 8), (53, 11)], "ice:0", every=2, length=2)
# face, hand-placed at the final (scaled) size with raw pose pixels: nose on the muzzle tip,
# far eye squashed above the pale muzzle, near eye fierce (sclera + ice iris, brow sloping
# down to the nose) just under the horn base.
f.p.patch(9, 33, ["K", "K"], {"K": "black"})
f.p.patch(11, 30, ["KK", "WK", "KK"], {"K": "black", "W": "white"})
f.p.patch(15, 27, ["....KK", "..KK..", ".KWWIK", "KWWIIK", ".KKKK."], {"K": "black", "W": "white", "I": "ice:1"})
f.p.line([(10, 36), (11, 37), (13, 37), (14, 36)], "black")

b = Scaled(d.back(), Transform(0.92, anchor=(32, 64)))
b.tube("hornL", [(36, 34), (32, 22), (24, 14), (14, 12), (8, 16)], [3.4, 3.2, 2.8, 2.0, 1.0], ice, light=-1)
b.shape("tail", spiky(10, 46, 5, 5, spikes=5, depth=0.4), wool)
b.shape("body", blob([(8, 50), (16, 42), (30, 40), (44, 42), (52, 50), (52, 64), (8, 64)]), hide)
b.shape("haunch", blob([(6, 56), (10, 48), (20, 50), (22, 64), (6, 64)]), hide, line="soft")
b.shape("mane", cloud(42, 44, 13, 9, 3.4, bumps=9), wool)
b.shape("saddle", cloud(26, 46, 12, 5, 2.6, bumps=6, start=180, end=360), wool, line="soft")
b.shape("head", blob([(36, 34), (40, 27), (48, 25), (55, 28), (58, 35), (55, 41), (46, 43), (38, 40)]), hide)
b.shape("muzzle", blob([(54, 36), (59, 35), (62, 39), (59, 43), (54, 42)]), hide)
b.shape("earR", blob([(53, 30), (60, 28), (61, 31), (56, 33)]), hide)
b.tube("hornR", [(46, 31), (44, 20), (37, 10), (27, 6), (19, 8)], [3.6, 3.4, 3.0, 2.2, 1.0], ice)
ridges(b, [(44, 20), (41, 15), (37, 10), (32, 7), (27, 6), (23, 6)], "ice:0", every=1, length=-2)
b.patch(56, 33, ["KK", ".K"], {"K": "black"})
b.px(62, 38, "black")

d.meta = {
    "name": "Glacibex",
    "category": "Glacier",
    "types": ["ICE", "FIGHTING"],
    "abilities": ["SLUSH_RUSH", "FLUFFY", "RECKLESS"],
    "stats": {"hp": 85, "atk": 120, "def": 80, "spa": 45, "spd": 70, "spe": 95},
    "chain": 2, "stage": 1,
    "catchRate": 60, "expYield": 178, "growthRate": "MEDIUM_FAST",
    "eggGroups": ["FIELD", "FIELD"], "genderFemale": 50, "eggCycles": 20,
    "height": 15, "weight": 1020, "bodyColor": "BLUE",
    "dex": "Its horns are glacier ice that never\nmelts. When two males clash on Route 409,\nthe crack rings for miles and sets off\nsmall avalanches down the slopes.",
    "biome": "icy mountain", "maps": ["Route409"], "levels": [61, 64],
    "role": "late-game physical sweeper; Ice/Fighting ibex king of the frozen route",
    "frontAnim": "ANIM_V_STRETCH", "backAnim": "BACK_ANIM_JOLT_RIGHT",
    "levelUp": [[1, "ICICLE_CRASH"], [1, "TACKLE"], [1, "POWDER_SNOW"], [1, "DOUBLE_KICK"],
                [12, "ICE_SHARD"], [16, "HEADBUTT"], [20, "COTTON_GUARD"], [25, "ICY_WIND"],
                [30, "ZEN_HEADBUTT"], [35, "ICE_FANG"], [40, "TAKE_DOWN"], [45, "HIGH_HORSEPOWER"],
                [50, "BULK_UP"], [55, "DOUBLE_EDGE"], [60, "HIGH_JUMP_KICK"], [66, "HEAD_SMASH"]],
    "eggMoves": ["HIGH_JUMP_KICK", "ROCK_CLIMB", "FAKE_TEARS", "STOMP", "SHEER_COLD"],
    "cry": "CRY_STANTLER",
}

if __name__ == "__main__":
    print(d.save(sys.argv[1] if len(sys.argv) > 1 else OUT))
