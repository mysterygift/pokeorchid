#!/usr/bin/env python3
"""Aiskid - Ice kid-goat, basic of a 2-stage line (Aiskid -> Glacibex, Ice Stone).

Brief: a woolly snow kid of Tiksi's cold north coast (Route 408, day). Riffs on the Himalayan
tahr / Siberian ibex kids that skip over scree, with *ais* (Malay: ice) + kid. Rare filler on
Route 408; carries Ice Stone evolution so a Lv 58+ wild basic is fine. Signature feature: a big
cloud of snow-wool round the body and head, with two stubby ice-crystal horn buds poking up out
of the forelock (they grow into Glacibex's scimitar glacier horns).

Pose plan (front, 3/4 facing left): wool tail puff -> far legs (dark) -> wool body (covers leg
tops) -> near haunch (wool) -> near front leg -> chest ruff -> slate face -> horns ->
forelock -> near ear -> eyes low on face plane. Near eye at ~(23,31), far eye squashed at ~(16,31).
Refs: mareep (woolly basic), eevee (head/leg tuck), skitty.
validate WARN (light not from the top-left) is intended: the dark slate face sits at the
top-left and the white wool at the bottom-right, a material split, not lighting; Snorunt
measures the same way (TL 127 vs BR 160), as do 32 of the 385 vanilla fronts.
Front drawn at sketch size and shrunk x0.85 (back x0.86) through the Scaled wrapper below.
Stats note: Atk/Spe like Ponyta's basic profile but lower (295 BST, 2-stage basic median 305).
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

OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "aiskid")

def cloud(cx, cy, rx, ry, br, bumps=9, start=0, end=360, core=0.75):
    """Scalloped wool cloud: a core ellipse plus round bumps along its rim.
    (spritekit has spiky() for zig-zag tufts but no rounded-scallop rim; built here from ellipses.)"""
    m = ellipse(cx, cy, rx * core, ry * core)
    for i in range(bumps):
        a = math.radians(start + (end - start) * (i + 0.5) / bumps)
        m = m | ellipse(cx + (rx - br * 0.7) * math.cos(a), cy + (ry - br * 0.7) * math.sin(a), br, br * 0.9)
    return m


d = Design("Aiskid")
# hand-picked: the auto ramp of a near-white base gives two almost identical top tones
wool = d.ramp("wool", tones=["#485070", "#a0a8c8", "#d0d8e8", "#f0f0f8"], has_outline=True)
pink = d.ramp("pink", tones=["#e098a8"], has_outline=False)
hide = d.ramp("hide", "#7484bc", n=3)
ice = d.ramp("ice", "#78c8f0", n=3)
d.shiny_ramp("wool", "#e8d0a0")
d.shiny_ramp("hide", "#a87058")
d.shiny_ramp("ice", "#f0a0c8")
d.shiny_ramp("pink", tones=["#e0a0b0"])
d.refs = ["mareep", "eevee", "skitty"]
d.footprint = "hoof"

f = Scaled(d.front(), Transform(0.85, anchor=(30, 58)))
f.shape("tail", cloud(49, 38, 4.5, 4, 2.2, bumps=5), wool)
f.tube("farhind", [(46, 50), (46, 57)], 2.2, hide, light=-1)
f.tube("farfront", [(32, 51), (32, 57)], 2.2, hide, light=-1)
f.shape("body", cloud(38, 45, 12, 8, 3.6, bumps=9), wool)
f.shape("haunch", cloud(43, 48, 6, 5.5, 2.8, bumps=5, start=-60, end=200), wool, line="soft")
f.tube("nearhind", [(42, 52), (42, 57)], 2.4, hide)
f.tube("nearfront", [(27, 51), (27, 58)], 2.6, hide)
for leg, x, y in (("farhind", 46, 57), ("farfront", 32, 57), ("nearhind", 42, 57), ("nearfront", 27, 58)):
    f.mark(leg + "hoof", leg, rect(x - 4, y - 1, x + 4, y + 3), hide, tone=0)
f.shape("ruff", cloud(26, 44, 8, 5, 2.6, bumps=6, start=0, end=180), wool)
f.shape("head", blob([(9, 35), (12, 28), (19, 24), (28, 25), (33, 30), (33, 38), (27, 43), (17, 44), (10, 41)]), hide)
f.poly("hornfar", [(17, 27), (17, 21), (19, 17), (22, 15), (23, 16), (22, 20), (22, 27)], ice, light=-1)
f.poly("hornnear", [(25, 27), (26, 20), (29, 15), (33, 12), (35, 13), (32, 17), (31, 22), (31, 27)], ice)
f.shape("forelock", cloud(23, 25, 8, 5, 2.8, bumps=6, start=140, end=400), wool)
f.shape("earnear", blob([(31, 31), (38, 30), (40, 33), (33, 36)]), hide)
f.mark("earin", "earnear", blob([(33, 32), (38, 31), (38, 33), (34, 34)]), pink)
# face
f.patch(8, 36, ["KK"], {"K": "black"})
f.patch(15, 32, ["KK", "WK", "KK", "KK"], {"K": "black", "W": "white"})
f.patch(22, 31, [".KK.", "KWWK", "KWKK", "KKKK", "KKKK", ".KK."], {"K": "black", "W": "white"})
f.line([(11, 40), (12, 41), (14, 41), (15, 40)], "black")

b = Scaled(d.back(), Transform(0.86, anchor=(32, 64)))
b.shape("tail", cloud(13, 46, 6, 5, 2.6, bumps=6), wool)
b.shape("body", cloud(31, 55, 19, 12, 4.0, bumps=11), wool)
b.shape("haunch", cloud(17, 58, 7, 6, 2.8, bumps=5, start=90, end=330), wool, line="soft")
b.shape("collar", cloud(42, 45, 13, 6, 3.0, bumps=7), wool)
b.shape("earL", blob([(36, 35), (28, 33), (27, 36), (35, 39)]), hide, light=-1)
b.shape("head", blob([(34, 36), (37, 29), (45, 25), (53, 27), (57, 34), (55, 41), (47, 45), (39, 43)]), hide)
b.shape("muzzle", blob([(53, 38), (58, 37), (61, 40), (59, 43), (54, 43)]), hide)
b.shape("earR", blob([(53, 31), (60, 30), (61, 33), (55, 35)]), hide)
b.poly("hornL", [(37, 30), (37, 23), (39, 18), (42, 16), (43, 17), (42, 22), (42, 30)], ice, light=-1)
b.poly("hornR", [(46, 29), (47, 22), (50, 17), (54, 14), (56, 15), (53, 19), (52, 24), (52, 30)], ice)
b.shape("forelock", cloud(44, 28, 7, 4, 2.6, bumps=6, start=150, end=390), wool)
b.patch(56, 35, ["KK", ".K"], {"K": "black"})
b.px(61, 40, "black")

d.meta = {
    "name": "Aiskid",
    "category": "Snow Kid",
    "types": ["ICE"],
    "abilities": ["SLUSH_RUSH", "FLUFFY", "RECKLESS"],
    "stats": {"hp": 55, "atk": 65, "def": 45, "spa": 30, "spd": 40, "spe": 60},
    "chain": 2, "stage": 0,
    "evolves": {"to": "Glacibex", "item": "ICE_STONE"},
    "catchRate": 120, "expYield": 62, "growthRate": "MEDIUM_FAST",
    "eggGroups": ["FIELD", "FIELD"], "genderFemale": 50, "eggCycles": 20,
    "height": 6, "weight": 180, "bodyColor": "WHITE",
    "dex": "Its wool traps so much air that it can nap\nin a snowdrift. Herders on Route 408 say a\nkid that butts your boots has chosen you\nas its climbing partner.",
    "biome": "icy mountain", "maps": ["Route408"], "levels": [58, 61],
    "role": "rare Route 408 day filler; cute Ice basic of a physical Ice/Fighting line",
    "frontAnim": "ANIM_V_SQUISH_AND_BOUNCE", "backAnim": "BACK_ANIM_V_SHAKE",
    "levelUp": [[1, "TACKLE"], [1, "POWDER_SNOW"], [4, "TAIL_WHIP"], [8, "DOUBLE_KICK"],
                [12, "ICE_SHARD"], [16, "HEADBUTT"], [20, "COTTON_GUARD"], [25, "ICY_WIND"],
                [30, "ZEN_HEADBUTT"], [35, "ICE_FANG"], [40, "TAKE_DOWN"], [45, "HIGH_HORSEPOWER"],
                [50, "ICICLE_CRASH"], [55, "DOUBLE_EDGE"]],
    "eggMoves": ["HIGH_JUMP_KICK", "ROCK_CLIMB", "FAKE_TEARS", "STOMP", "SHEER_COLD"],
    "cry": "CRY_MAREEP",
}

if __name__ == "__main__":
    print(d.save(sys.argv[1] if len(sys.argv) > 1 else OUT))
