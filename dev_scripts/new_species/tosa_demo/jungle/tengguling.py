#!/usr/bin/env python3
"""Tengguling -> Sisikuat: Tosa's pangolin line (jungle reserves).

    .venv/bin/python dev_scripts/new_species/tosa_demo/jungle/tengguling.py [tengguling|sisikuat]

Tengguling (tenggiling = pangolin, guling = to roll): a soft-scaled baby pangolin, quadruped,
3/4 left. Sisikuat (sisik = scale, kuat = strong): hardened bronze scales, rears up and walks
on its hind legs like a real pangolin (biped), huge digging claws, tail as a counterweight.
Signature through the line: shingled scale hood + broad curled scaly tail.
"""
import math
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.abspath(os.path.join(HERE, *[".."] * 4))
sys.path.insert(0, os.path.join(REPO, ".claude/skills/gen3-pokemon-sprites/scripts"))
from spritekit import Design, Transform, blob, ellipse, spiky, tube, poly  # noqa: E402


def spade(cx, cy, r, dirdeg, tip=1.3, squash=0.9):
    """A pangolin scale: round on the head side, pointed towards `dirdeg` (the tail side)."""
    pts = []
    for k, a in enumerate((90, 135, 180, 225, 270)):
        ang = math.radians(dirdeg + a)
        rr = r * (squash if a in (135, 225) else 1.0)
        pts.append((cx + rr * math.cos(ang), cy + rr * math.sin(ang)))
    ang = math.radians(dirdeg)
    pts.insert(0, (cx + r * tip * math.cos(ang), cy + r * tip * math.sin(ang)))
    return blob(pts)


def scales(pose, prefix, items, ramp, centre, R, clip=None, tip=1.3, **o):
    """Shingled scales, each its own small part (so each gets a dark line where it overlaps the
    one behind). items: (cx, cy, r, dir) listed tail-end first, so head-side scales overlap like
    roof tiles. Each scale is biased lighter/darker by where it sits on the whole form
    (centre, R), so the dome keeps one top-left light instead of looking like bubble wrap."""
    if isinstance(pose, XPose):
        T = pose.T
        items = [(*T.pt(x, y), T.r(r), a) for x, y, r, a in items]
        centre, R = T.pt(*centre), T.r(R)
        pose = pose.p
    gx, gy = centre
    for n, (cx, cy, r, dr) in enumerate(items):
        m = spade(cx, cy, r, dr, tip=tip)
        if clip is not None:
            m = m & clip
        if not m.count():
            continue
        t = ((cx - gx) * -0.6 + (cy - gy) * -0.8) / R
        light = 1 if t > 0.55 else (-1 if t < -0.1 else 0)
        oo = dict(line="tone", light=light, shadow=0.42, lightfrac=0.3)
        oo.update(o)
        pose.shape("%s%d" % (prefix, n), m, ramp, **oo)


def brown_inner_lines(d, ramp="scale", keep_black=()):
    """spritekit workaround: line="tone" puts near-black on the shadow side of every overlap,
    which turns a field of shingled scales into a black crackle. Vanilla scale fields
    (Sandshrew, Sandslash) use the material's dark tone for inner lines. This wraps
    Design.render so interior black line pixels bordering this ramp become its outline tone.
    The outer silhouette keeps its selective outline. keep_black: (x, y, pose_kind) to skip."""
    orig = d.render
    blk = ("col", "black", 0)

    def render(pose):
        key = orig(pose)
        H, W = len(key), len(key[0])
        fix = []
        for y in range(H):
            for x in range(W):
                if key[y][x] != blk or (x, y, pose.kind) in keep_black:
                    continue
                nb = [key[y + dy][x + dx] if 0 <= x + dx < W and 0 <= y + dy < H else None
                      for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1))]
                if None in nb:
                    continue
                if sum(1 for k in nb if k and k[0] == "ramp" and k[1] == ramp) >= 2:
                    fix.append((x, y))
        for x, y in fix:
            key[y][x] = ("ramp", ramp, 0)
        return key
    d.render = render


# ============================================================== Tengguling
def tengguling():
    d = Design("Tengguling")
    sc = d.ramp("scale", "#c08848", step=38)
    skin = d.ramp("skin", "#ecc0a0", n=3)
    d.color("eye", "#302028")
    d.color("nose", "#c86878")
    d.shiny_ramp("scale", "#6898a0")           # shiny: blue-green scales, face kept
    d.refs = ["sandshrew", "phanpy", "eevee", "vulpix"]
    d.footprint = "claw"
    brown_inner_lines(d)
    d.meta = {
        "name": "Tengguling", "category": "Pangolin", "types": ["GROUND"],
        "abilities": ["SHELL_ARMOR", "STICKY_HOLD", "ROUGH_SKIN"],
        # Sandshrew-like defensive Ground (50/75/85/20/30/40), less Atk, more SpD
        "stats": {"hp": 50, "atk": 60, "def": 80, "spa": 25, "spd": 45, "spe": 40},
        "chain": 2, "stage": 0, "evolves": {"to": "Sisikuat", "level": 22},
        "catchRate": 120, "expYield": 60, "growthRate": "MEDIUM_FAST",
        "eggGroups": ["FIELD", "FIELD"], "genderFemale": 50, "eggCycles": 20,
        "height": 4, "weight": 72, "bodyColor": "BROWN",
        "dex": "It hatches with scales as soft as\nfingernails. When startled it rolls into\na ball and tumbles down the reserve's\nslopes, then waits there to be found.",
        "biome": "jungle", "maps": ["NorthTosaReserve", "SouthTosaReserve4"], "levels": [7, 12],
        "time": "day",
        "role": "early defensive Ground wall for the reserves; rolls (Defense Curl + Rollout)",
        "frontAnim": "ANIM_V_SQUISH_AND_BOUNCE", "backAnim": "BACK_ANIM_V_SHAKE",
        "levelUp": [[1, "SCRATCH"], [1, "DEFENSE_CURL"], [4, "SAND_ATTACK"], [7, "ROLLOUT"],
                    [10, "MUD_SLAP"], [13, "FURY_SWIPES"], [16, "BULLDOZE"], [19, "BUG_BITE"],
                    [22, "DIG"], [25, "SLASH"], [28, "IRON_DEFENSE"], [31, "GYRO_BALL"],
                    [34, "SWORDS_DANCE"], [37, "EARTHQUAKE"]],
        "eggMoves": ["COUNTER", "ENDURE", "RAPID_SPIN", "NIGHT_SLASH", "CURSE", "ROCK_CLIMB"],
        "cry": "CRY_SANDSHREW",
    }

    T = Transform(0.8, anchor=(32, 57))       # sketch at 1.0 -> basic size (front ~36 px)
    P = T.pts

    def S(items):
        return [(*T.pt(x, y), T.r(r), a) for x, y, r, a in items]

    # Front: turned only ~35 degrees from the camera. The head faces the viewer (face centre
    # ~45% across it, both eyes fully visible), the body is foreshortened behind it to the
    # right, the front legs stand side by side under the chest, the hind leg peeks out right.
    f = d.front()
    # tail: broad, rising behind the rump and curling forward over the back
    f.tube("tail", [(44, 50), (51, 46), (55, 37), (54, 27), (48, 22)], [4.5, 4.5, 4, 3, 2], sc)
    scales(f, "ts", [(48, 22, 3, 190), (53, 25, 3.6, 230), (55, 31, 4, 260), (55, 38, 4.4, 280),
                     (52, 45, 4.4, 310)], sc, (50, 34), 8)
    # far hind leg (darker), peeking out at the far right
    f.tube("farhind", [(45, 50), (46, 54)], 2.4, sc, light=-1)
    # body: foreshortened dome behind the head
    body = blob([(30, 38), (36, 32), (44, 33), (49, 40), (49, 49), (44, 55), (34, 55), (29, 48)])
    f.shape("body", body, sc)
    scales(f, "bs", [(46, 48, 4.2, 40), (46, 40, 4.4, 10), (40, 50, 4.4, 50), (40, 41, 4.6, 20),
                     (38, 33, 4.2, -10)], sc, (40, 44), 9, clip=body | ellipse(42, 36, 8, 5))
    # near hind leg, a haunch at the rear
    f.tube("nearhind", [(41, 50), (41, 55)], 3.2, sc)
    # front legs side by side under the chest: far (left) one darker and a touch higher
    f.tube("farfront", [(23, 46), (23, 54)], 3.0, sc, light=-1)
    f.mark("chest", "body", ellipse(30, 50, 5, 5), skin)
    f.tube("nearfront", [(31, 47), (31, 55)], 3.3, sc)
    for x, y in ((21, 55), (23, 55), (29, 56), (31, 56), (39, 56), (41, 56)):
        f.px(x, y, "skin:0")
    # head: big and nearly frontal; hood of shingles ending in a fringe above the eyes
    head = blob([(14, 34), (16, 26), (22, 21), (30, 21), (36, 26), (38, 34), (35, 42), (27, 46), (19, 45)])
    f.shape("head", head, skin)
    scales(f, "hs", [(33, 25, 4.6, 0), (27, 20, 5, -40), (21, 22, 5, -90), (16, 27, 3.8, -150),
                     (27, 25, 4.4, -60)], sc, (26, 26), 8,
           clip=blob([(12, 30), (16, 20), (26, 14), (37, 18), (40, 30), (34, 29), (26, 28), (18, 30)]))
    # snout: short cone pointing down-left towards the viewer, from the face centre
    f.shape("snout", tube([(25, 38), (19, 43)], [3.4, 2.4]), skin, light=1, line="none", cast=False)
    f.patch(17, 42, ["NN", "KN"], {"N": "nose", "K": "eye"})
    f.line([(21, 45), (23, 44), (25, 43), (26, 41)], "skin:0")                    # snout underside
    # both eyes fully visible on the face plane, low; far eye 1 px narrower
    f.patch(17, 33, [".K.", "KWK", "KKK", ".K."], {"K": "eye", "W": "white"})
    f.patch(27, 32, [".KK.", "KWWK", "KWKK", "KKKK", ".KK."], {"K": "eye", "W": "white"})
    f.line([(20, 46), (22, 47), (23, 47)], "skin:0")
    f.px(32, 39, "nose"); f.px(33, 39, "nose")                                     # blush
    f.px(15, 38, "nose")

    B = Transform(0.8, anchor=(34, 66))
    Q = B.pts

    def SB(items):
        return [(*B.pt(x, y), B.r(r), a) for x, y, r, a in items]

    b = d.back()
    b.tube("tail", Q([(24, 56), (12, 52), (7, 42), (10, 32), (17, 29)]), B.r([7, 7, 6, 5, 3]), sc)
    scales(b, "ts", SB([(17, 29, 4.5, -20), (9, 34, 5.5, -80), (8, 43, 6.5, -100),
                        (13, 52, 6.5, -130)]), sc, B.pt(14, 42), 10)
    bodyb = blob(Q([(16, 58), (20, 44), (32, 37), (46, 40), (55, 52), (54, 70), (16, 70)]))
    b.shape("body", bodyb, sc)
    scales(b, "bs", SB([
        (22, 62, 6.5, 140), (35, 63, 6.5, 100), (48, 61, 6.5, 60),
        (27, 52, 6.5, 140), (40, 52, 6.5, 100), (51, 50, 5.5, 60),
        (33, 43, 6, 130), (44, 42, 5.5, 80),
    ]), sc, B.pt(36, 52), 13, clip=bodyb | ellipse(*B.pt(36, 44), *B.r([18, 9])))
    headb = blob(Q([(36, 36), (40, 27), (48, 23), (55, 25), (59, 32), (57, 40), (48, 43), (40, 42)]))
    b.shape("head", headb, skin)
    scales(b, "hs", SB([(42, 37, 5.5, 150), (44, 28, 5.5, 160), (52, 30, 5, 130)]), sc, B.pt(46, 30), 7,
           clip=headb | ellipse(*B.pt(47, 24), *B.r([9, 5])))
    b.shape("snout", tube(Q([(57, 38), (62, 40)]), B.r([2.8, 2])), skin, line="soft")
    ex, ey = B.ipt(57, 33)
    b.patch(ex, ey, ["KK", "K."], {"K": "eye"})
    return d


class XPose:
    """spritekit workaround: Transform only maps points, so resizing a finished sketch means
    wrapping every call. This proxy applies a Transform to every coordinate a Pose call takes
    (parts, details) so a whole pose can be resized in one place. Masks built for shape()/mark()
    use xblob / xell / xtube, which read the same transform from CUR."""

    def __init__(self, pose, T):
        self.p, self.T = pose, T
        CUR[0] = T

    def tube(self, name, pts, radii, ramp, **o):
        return self.p.tube(name, self.T.pts(pts), self.T.r(radii), ramp, **o)

    def ellipse(self, name, cx, cy, rx, ry, ramp, **o):
        return self.p.ellipse(name, *self.T.pt(cx, cy), self.T.r(rx), self.T.r(ry), ramp, **o)

    def shape(self, *a, **o):
        return self.p.shape(*a, **o)

    def mark(self, *a, **o):
        return self.p.mark(*a, **o)

    def part(self, name):
        return self.p.part(name)

    def patch(self, x, y, rows, legend):
        return self.p.patch(*self.T.ipt(x, y), rows, legend)

    def px(self, x, y, c):
        return self.p.px(*self.T.ipt(x, y), c)

    def line(self, pts, c):
        return self.p.line([self.T.ipt(x, y) for x, y in pts], c)


CUR = [None]


def xblob(pts):
    return blob(CUR[0].pts(pts))


def xell(cx, cy, rx, ry):
    return ellipse(*CUR[0].pt(cx, cy), CUR[0].r(rx), CUR[0].r(ry))


def xtube(pts, radii):
    return tube(CUR[0].pts(pts), CUR[0].r(radii))


# ============================================================== Sisikuat
def sisikuat():
    d = Design("Sisikuat")
    sc = d.ramp("scale", "#b07838", step=36)
    sc.tones[-1] = (248, 232, 160)            # brass glint: the highlight goes almost white
    skin = d.ramp("skin", "#e8b898", n=3)
    claw = d.ramp("claw", "#d8d0c0", n=3, outline=False)
    d.color("eye", "#302028")
    d.shiny_ramp("scale", "#5890a0")
    d.refs = ["sandslash", "kangaskhan", "marowak", "zangoose"]
    d.footprint = "claw"
    brown_inner_lines(d)
    d.meta = {
        "name": "Sisikuat", "category": "Bronzescale", "types": ["GROUND", "STEEL"],
        "abilities": ["SHELL_ARMOR", "STICKY_HOLD", "ROUGH_SKIN"],
        # Sandslash (75/100/110/45/55/65) with Steel bulk on the special side
        "stats": {"hp": 75, "atk": 100, "def": 115, "spa": 40, "spd": 70, "spe": 70},
        "chain": 2, "stage": 1,
        "catchRate": 60, "expYield": 170, "growthRate": "MEDIUM_FAST",
        "eggGroups": ["FIELD", "FIELD"], "genderFemale": 50, "eggCycles": 20,
        "height": 12, "weight": 480, "bodyColor": "BROWN",
        "dex": "Its scales harden into bronze that can\nsplit a log. It walks on its hind legs\nwith its tail held out behind, and digs\nup termite mounds along Route 304.",
        "biome": "jungle", "maps": ["Route304", "GalangalForest"], "levels": [30, 37], "time": "day",
        "role": "physical tank: Ground/Steel wall that hits back with claws",
        "frontAnim": "ANIM_V_SHAKE", "backAnim": "BACK_ANIM_V_SHAKE",
        "levelUp": [[0, "METAL_CLAW"], [1, "SCRATCH"], [1, "DEFENSE_CURL"], [1, "SAND_ATTACK"],
                    [7, "ROLLOUT"], [10, "MUD_SLAP"], [13, "FURY_SWIPES"], [16, "BULLDOZE"],
                    [19, "BUG_BITE"], [22, "DIG"], [26, "SLASH"], [30, "IRON_DEFENSE"],
                    [34, "GYRO_BALL"], [38, "SWORDS_DANCE"], [43, "IRON_HEAD"], [48, "EARTHQUAKE"]],
        "eggMoves": ["COUNTER", "ENDURE", "RAPID_SPIN", "NIGHT_SLASH", "CURSE", "ROCK_CLIMB"],
        "cry": "CRY_SANDSLASH",
    }

    f = XPose(d.front(), Transform(0.87, anchor=(32, 61)))
    # tail: broad counterweight held out low behind, tip curling up; the scale tips stick out
    # of the contour so the whole back edge is serrated (the line's signature)
    f.tube("tail", [(42, 52), (51, 57), (59, 55), (64, 48), (64, 39), (60, 33)], [6, 6, 5.5, 4.5, 3.5, 2.5], sc)
    scales(f, "ts", [(60, 32, 3.4, 230), (64, 37, 4.2, 260), (65, 44, 4.8, 280), (62, 51, 5.2, 310),
                     (55, 56, 5.5, 335), (47, 57, 5.5, 350)], sc, (56, 46), 10, tip=1.8, hi=0.1)
    # far arm, peeking out at the left behind the body, darker; claws forward
    f.tube("fararm", [(29, 33), (22, 37), (17, 38)], [3.6, 3.2, 3], sc, light=-1)
    for i, pts in enumerate(([(16, 36), (11, 35), (8, 37)], [(16, 39), (11, 39), (8, 41)])):
        f.tube("farclaw%d" % i, pts, [1.6, 1.1, 0.5], claw, light=-1, line="black")
    # far leg (darker) behind the near one
    f.tube("farleg", [(41, 50), (43, 58)], 4.2, sc, light=-1)
    f.ellipse("farfoot", 43, 59, 4.5, 2.2, sc, light=-1)
    # body: upright, chest turned to the viewer; bare cream belly at the front
    body = xblob([(26, 33), (30, 24), (38, 20), (45, 26), (48, 39), (46, 51), (38, 57), (29, 54), (25, 44)])
    f.shape("body", body, sc)
    belly = xblob([(24, 36), (27, 30), (32, 29), (35, 38), (34, 56), (27, 53), (23, 45)])
    f.mark("belly", "body", belly, skin)
    scales(f, "bs", [(45, 49, 5.5, 50), (47, 39, 5.8, 15), (44, 29, 5.8, -15),
                     (39, 45, 6, 40), (38, 34, 6.2, 0), (34, 24, 5.5, -40)],
           sc, (40, 40), 12, tip=1.8, hi=0.1, clip=(body | xell(48, 39, 6, 15)) - belly)
    # near leg: thigh haunch and a big foot forward and lower
    f.shape("haunch", xblob([(32, 47), (39, 44), (44, 50), (42, 57), (34, 58), (30, 53)]), sc)
    f.ellipse("nearfoot", 33, 60, 6, 2.3, sc)
    for i, x in enumerate((26, 29)):
        f.tube("toe%d" % i, [(x + 2, 60), (x - 1, 61)], [1.2, 0.6], claw, line="black")
    # near arm: from the right shoulder down across the belly, three big ivory claws held low
    f.tube("neararm", [(40, 36), (34, 44), (27, 46)], [4.4, 4, 3.6], sc)
    for i, pts in enumerate(([(25, 43), (19, 41), (15, 42)], [(24, 46), (18, 46), (13, 48)],
                             [(25, 48), (20, 51), (16, 53)])):
        f.tube("claw%d" % i, pts, [2, 1.4, 0.5], claw, line="black")
    # head: crest of three big swept-back scales, long pangolin snout
    head = xblob([(10, 19), (13, 13), (20, 10), (28, 11), (33, 17), (32, 25), (25, 29), (15, 28)])
    f.shape("head", head, skin)
    scales(f, "hs", [(32, 15, 5, -30), (25, 10, 5.2, -55), (18, 13, 4.4, -40)], sc, (24, 12), 8,
           tip=1.9, hi=0.1)
    f.shape("snout", xtube([(13, 23), (6, 25)], [3.6, 2.8]), skin, line="soft")
    f.patch(3, 23, ["KK", "KK"], {"K": "eye"})
    # fierce eyes, low on the face: white sclera, amber iris, brow slanting down to the snout
    f.patch(14, 17, [".K", "KK", "WK", "KK"], {"K": "eye", "W": "white"})
    f.patch(19, 16, ["....K", "..KK.", "KKWIK", "KWIIK", ".KKK."],
            {"K": "eye", "W": "white", "I": "scale:1"})
    f.line([(8, 28), (10, 29), (13, 29)], "skin:0")

    b = XPose(d.back(), Transform(0.9, anchor=(32, 66)))
    b.tube("tail", [(26, 60), (12, 58), (5, 48), (6, 37), (12, 31)], [8, 8, 7, 5.5, 3.5], sc)
    scales(b, "ts", [(12, 30, 4.5, -40), (6, 37, 5.5, -80), (5, 46, 6.5, -100), (9, 54, 7, -130),
                     (19, 60, 7, -160)], sc, (12, 46), 14, tip=1.6)
    bodyb = xblob([(16, 62), (19, 42), (28, 31), (42, 29), (52, 38), (55, 66), (16, 66)])
    b.shape("body", bodyb, sc)
    scales(b, "bs", [
        (22, 62, 6.5, 140), (35, 63, 6.5, 100), (48, 62, 6.5, 70),
        (24, 52, 6.5, 150), (37, 52, 6.5, 110), (49, 51, 6, 70),
        (27, 42, 6.5, 150), (39, 40, 6.5, 110), (48, 37, 5, 60),
    ], sc, (36, 48), 16, tip=1.5, clip=bodyb | xell(22, 45, 6, 12))
    # near arm held low at the right side, claw tips just showing
    b.tube("arm", [(48, 50), (54, 54), (57, 52)], [4.5, 4.2, 3.8], sc)
    for i, pts in enumerate(([(58, 50), (61, 47), (62, 44)], [(59, 53), (62, 51), (63, 48)])):
        b.tube("bclaw%d" % i, pts, [1.8, 1.2, 0.5], claw, line="black")
    headb = xblob([(30, 28), (33, 19), (40, 13), (48, 13), (54, 19), (54, 27), (46, 32), (36, 32)])
    b.shape("head", headb, skin)
    scales(b, "hs", [(35, 28, 5.5, 150), (44, 26, 5.5, 110), (37, 19, 5.5, 170), (46, 17, 5.5, 140),
                     (41, 11, 4.2, -150)], sc, (42, 20), 9, tip=1.7, hi=0.1,
           clip=headb | xell(42, 12, 10, 7) | xell(32, 26, 5, 6))
    b.shape("snout", xtube([(53, 26), (58, 28)], [2.8, 2]), skin, line="soft")
    b.patch(52, 21, ["KK", "K."], {"K": "eye"})
    return d


if __name__ == "__main__":
    which = sys.argv[1:] or ["tengguling"]
    for w in which:
        d = globals()[w]()
        print(d.save(os.path.join(HERE, w)))
