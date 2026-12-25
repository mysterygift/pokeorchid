"""G15: the new outdoor pieces for Holon, each drawn twice: V1 (a first pass, flat) and V2 (the perspective, colour and shading pass,
as .claude/skills/gen3-building-tiles/SKILL.md asks). Every piece is palette indices, drawn over a ground metatile (its own pixels go in the
top layer), so no piece needs the grass or sand colours in its palette. No black outlines: each piece is edged in the dark of its own ramp.

Palettes: the trees and the stump use gTileset_Holon's own palette 07 (its browns and drained greens, unchanged); the dome door and the lit
pillar use palette 06 (Holon's blue-grey rock); the Lasting Flame gets a fire palette; the coral shares the copied pack-ice palette.

usage: .venv/bin/python -B dev_scripts/g15_holon/mockups/art.py      writes art_v1_v2.png
"""
import math, random
from PIL import Image, ImageDraw
from kit import *                                                          # noqa: F401,F403
import hr

H7 = hr.holon_pair().s.pals[7]           # Holon 07: 1 pale, 2-4 drained greens, 5 tan, 6 grey-brown, 7 red-brown, 8 dark brown, 9 peach, 10-11 reds
H6 = hr.holon_pair().s.pals[6]           # Holon 06: 1 white, 2-5 greys, 8 navy, 9-14 blue-greys light to dark
FIRE = [(0, 0, 0), (248, 248, 232), (248, 240, 160), (248, 208, 72), (240, 152, 48), (224, 96, 40), (176, 48, 40), (112, 40, 48),
        (80, 64, 56), (56, 48, 48), (208, 208, 200), (168, 168, 160), (128, 128, 128), (96, 96, 104), (232, 184, 120), (184, 136, 96)]
CORAL = [(248, 216, 224), (240, 168, 192), (216, 112, 152), (168, 72, 112), (112, 48, 80)]      # light to dark; set into the ice palette


class Pix:
    """a palette-index picture: 0 is clear"""

    def __init__(self, w, h):
        self.w, self.h = w, h; self.im = Image.new('P', (w, h), 0); self.d = ImageDraw.Draw(self.im)

    def px(self, x, y, i):
        if 0 <= x < self.w and 0 <= y < self.h and i is not None: self.im.putpixel((int(x), int(y)), i)

    def get(self, x, y): return self.im.getpixel((x, y)) if 0 <= x < self.w and 0 <= y < self.h else 0

    def rgba(self, pal):
        o = Image.new('RGBA', (self.w, self.h), (0, 0, 0, 0)); q = o.load(); s = self.im.load()
        for y in range(self.h):
            for x in range(self.w):
                v = s[x, y]
                if v: q[x, y] = tuple(pal[v][:3]) + (255,)
        return o

    def rows(self): s = self.im.load(); return [[s[x, y] for x in range(self.w)] for y in range(self.h)]

    def edge(self, ink, lit=None, only=None):
        """sel-out: the clear pixels round the shape get `ink` on the right and below, `lit` above and left"""
        s = self.im.load(); add = {}
        for y in range(self.h):
            for x in range(self.w):
                if s[x, y] and (only is None or s[x, y] in only):
                    for dx, dy in ((1, 0), (0, 1), (-1, 0), (0, -1)):
                        a, b = x + dx, y + dy
                        if 0 <= a < self.w and 0 <= b < self.h and not s[a, b]:
                            add[a, b] = ink if (dx, dy) in ((1, 0), (0, 1)) or lit is None else add.get((a, b), lit)
        for (a, b), v in add.items(): s[a, b] = v


def ell(cx, cy, rx, ry, x, y): return ((x - cx) / rx) ** 2 + ((y - cy) / ry) ** 2


# ---------------------------------------------------------------- the Lasting Flame (3 x 3)
def tongue(p, bx, by, h, w, lean=0.0, back=False):
    """one flame, standing on (bx, by): red rim, orange, yellow core, a pale tip; back flames are a step darker"""
    ramp = (6, 5, 4, 3) if back else (5, 4, 3, 2)
    for j in range(h):
        t = j / max(1, h - 1)                                             # 0 at the foot, 1 at the tip
        half = w / 2 * (1 - t ** 1.6) * (1.0 if t > .15 else .8 + t * 1.3)
        cx = bx + lean * t * h
        for x in range(int(cx - half - .5), int(cx + half + 1.5)):
            u = abs(x - cx) / max(.6, half)
            if u > 1.05: continue
            core = 1 - u
            v = ramp[3] if core > .62 and t < .7 else ramp[2] if core > .32 else ramp[1] if core > .1 else ramp[0]
            if t > .78: v = ramp[1] if core < .4 else ramp[2]
            p.px(x, by - j, v)


def lasting_flame(v):
    p = Pix(48, 48)
    if v == 1:                                                            # flat: a ring and a band seen from above
        for y in range(48):
            for x in range(48):
                e = ell(24, 24, 21, 21, x + .5, y + .5)
                if .62 <= e <= 1: p.px(x, y, 4 if e > .8 else 3)
                if abs(y - 24) <= 2 and e < .7: p.px(x, y, 4 if abs(y - 24) == 2 else 3)
                if ell(24, 24, 5, 5, x + .5, y + .5) <= 1: p.px(x, y, 11 if ell(24, 24, 5, 5, x + .5, y + .5) > .45 else 10)
        p.edge(6)
        return p
    # V2: the ring lies on the ground as an ellipse; flames stand up off it: the far half, then the band across the middle (the ball's
    # seam) and the stone button, then the near half, so the shape still reads as a Poke Ball from the 3/4 view
    cx, cy, rx, ry = 24, 31, 20, 11
    for y in range(48):                                                   # scorched ground, warmer just inside the ring
        for x in range(48):
            e = ell(cx, cy, rx + 2, ry + 2, x + .5, y + .5)
            if e <= 1: p.px(x, y, 9 if e > .78 else 8 if e > .5 else 15 if e > .22 else 14)
    R = random.Random(7)
    ring = [(cx + rx * math.cos(2 * math.pi * k / 24), cy + ry * math.sin(2 * math.pi * k / 24), math.sin(2 * math.pi * k / 24)) for k in range(24)]
    far = sorted([q for q in ring if q[2] < 0], key=lambda q: q[1]); near = sorted([q for q in ring if q[2] >= 0], key=lambda q: q[1])
    for x, y, s in far: tongue(p, round(x), round(y), 8 + R.randrange(3), 6, lean=(-.08 if x < cx else .08), back=True)
    for x in range(cx - rx + 4, cx + rx - 3):                             # the seam: a low line of fire straight across
        if abs(x - cx) > 6 and x % 3 == 0: tongue(p, x, cy, 6 + (x % 2) * 2, 4)
    for y in range(48):                                                   # the button: a stone drum, its top lit from the top left
        for x in range(48):
            if ell(cx, cy - 2, 6, 3.5, x + .5, y + .5) <= 1: p.px(x, y, 10 if x < cx + 1 and y < cy - 2 else 11)
            elif ell(cx, cy, 6, 3.5, x + .5, y + .5) <= 1 and y >= cy - 2: p.px(x, y, 12 if x < cx + 2 else 13)
    for y in range(48):
        for x in range(48):
            if ell(cx, cy - 2, 2.6, 1.6, x + .5, y + .5) <= 1: p.px(x, y, 1 if (x < cx and y < cy - 2) else 10)
    for x, y, s in near: tongue(p, round(x), round(y), 8 + R.randrange(2), 6, lean=(-.08 if x < cx else .08))
    p.edge(7, only={2, 3, 4, 5, 6})
    return p


# ---------------------------------------------------------------- the Giant Stump (4 x 3)
def giant_stump(v, hollow=True):
    p = Pix(64, 48)
    if v == 1:
        p.d.rectangle((8, 14, 55, 42), fill=7); p.d.rectangle((8, 8, 55, 14), fill=5)
        for r in (4, 9, 14, 19): p.d.line((32 - r, 11, 32 + r, 11), fill=9)
        if hollow: p.d.rectangle((19, 30, 28, 42), fill=8)
        p.edge(8)
        return p
    cx, top, rx, ry, hgt = 32, 13, 25, 9, 22
    base = top + hgt
    # roots first, flaring out over the ground
    for (x0, dx, ln) in ((10, -1, 9), (17, -1, 6), (47, 1, 6), (54, 1, 9), (24, -.4, 5), (40, .4, 5)):
        for j in range(ln):
            x = x0 + dx * j; y = base - 3 + j * .55
            for k in range(-2, 3):
                p.px(round(x) + (k if abs(dx) < 1 else 0), round(y) + (k if abs(dx) >= 1 else 0) // 2, 6 if x < cx else 8)
    for y in range(top, base + 2):                                        # the trunk: a short wide drum, lit left, dark right
        for x in range(cx - rx, cx + rx + 1):
            e = ell(cx, y, rx, ry, x + .5, y + .5)
            if abs(x + .5 - cx) <= rx and y <= base + (ry * math.sqrt(max(0, 1 - ((x + .5 - cx) / rx) ** 2))) * .55 - 1:
                u = (x + .5 - (cx - rx)) / (2 * rx)
                c = 5 if u < .16 else 7 if u < .58 else 6 if u < .82 else 8
                if (x * 7 + (y // 3) * 3) % 9 == 0 and u > .12: c = 8 if c != 8 else 6           # bark grooves
                p.px(x, y, c)
    for y in range(48):                                                   # the cut top: rings, lit from the top left
        for x in range(64):
            e = ell(cx, top, rx, ry, x + .5, y + .5)
            if e <= 1:
                r = math.sqrt(e); ring = int(r * 7)
                c = 9 if ring % 2 == 0 else 5
                if r > .9: c = 7
                if x < cx - 6 and y < top - 2 and c == 5: c = 9
                if ring == 0: c = 7
                p.px(x, y, c)
    for y in range(top + ry - 1, top + ry + 1):                           # the lip where the top turns down
        for x in range(cx - rx + 3, cx + rx - 2):
            if p.get(x, y) in (5, 9, 7): p.px(x, y, 7)
    if hollow:                                                            # the hollow: an arch into the dark, with the far wall just showing
        hx = 24                                                           # in the second square, so its warp is one square
        for y in range(base - 15, base + 3):
            for x in range(hx - 6, hx + 7):
                if ell(hx, base - 8, 6.5, 10, x + .5, y + .5) <= 1 and y >= base - 15: p.px(x, y, 8 if x > hx - 4 else 6)
        for y in range(base - 4, base + 3):
            for x in range(hx - 3, hx + 4): p.px(x, y, 8)
    p.edge(8, only={5, 6, 7, 9})
    return p


# ---------------------------------------------------------------- the Power Tree (5 x 5)
def power_tree(v):
    if v >= 3: return power_tree_v3()
    p = Pix(80, 80); R = random.Random(3)
    if v == 1:
        p.d.rectangle((33, 46, 46, 76), fill=7)
        p.d.ellipse((4, 2, 75, 54), fill=3)
        for _ in range(14):
            x, y = R.randrange(14, 66), R.randrange(8, 46); p.d.ellipse((x - 2, y - 2, x + 2, y + 2), fill=1)
        p.edge(4)
        return p
    # trunk with buttress roots, lit left
    for y in range(40, 79):
        t = (y - 40) / 38; half = 7 + 9 * max(0, t - .55) ** 1.4 * 3
        for x in range(int(40 - half), int(40 + half) + 1):
            u = (x - (40 - half)) / (2 * half)
            c = 5 if u < .18 else 7 if u < .6 else 6 if u < .85 else 8
            if t > .6 and (x - 40) % 6 == 0 and abs(x - 40) > 4: c = 8                   # gaps between the roots
            p.px(x, y, c)
    # canopy: overlapping clumps, back ones darker, each lit from its top left
    clumps = [(40, 30, 30, 20, 4), (20, 30, 15, 12, 4), (60, 30, 15, 12, 4), (40, 14, 22, 12, 3), (24, 18, 13, 10, 3), (56, 18, 13, 10, 3),
              (30, 36, 14, 9, 3), (52, 37, 14, 9, 3), (40, 26, 16, 12, 2), (28, 10, 10, 7, 2), (50, 9, 11, 7, 2)]
    for cx, cy, rx, ry, tone in clumps:
        for y in range(80):
            for x in range(80):
                e = ell(cx, cy, rx, ry, x + .5, y + .5)
                if e <= 1:
                    lx, ly = (x - cx) / rx, (y - cy) / ry
                    shade = lx * .5 + ly * .7 + e * .3
                    c = {4: (3, 4, 4), 3: (2, 3, 4), 2: (1, 2, 3)}[tone][0 if shade < -.25 else 1 if shade < .45 else 2]
                    if (x * 5 + y * 3) % 11 == 0 and c != 4 and e > .3: c = min(4, c + 1)          # leaf texture
                    p.px(x, y, c)
    for _ in range(16):                                                    # the motes of light it gives off
        x, y = R.randrange(14, 66), R.randrange(4, 44)
        if p.get(x, y): p.px(x, y, 9); p.px(x + 1, y, 1); p.px(x, y - 1, 1)
    p.edge(8, only={1, 2, 3, 4, 5, 6, 7, 9})
    return p


# ---------------------------------------------------------------- a dead tree (2 x 2)
def dead_tree(v, seed=1):
    if v >= 3: return dead_tree_v3(seed)
    p = Pix(32, 32); R = random.Random(seed)
    if v == 1:
        p.d.rectangle((14, 12, 17, 30), fill=6)
        for x0, y0, x1, y1 in ((15, 14, 6, 6), (16, 12, 26, 4), (15, 18, 8, 11), (16, 20, 24, 13), (15, 10, 13, 2)): p.d.line((x0, y0, x1, y1), fill=6, width=2)
        p.edge(8)
        return p
    for y in range(9, 31):                                                 # the trunk, a little wider at the foot, lit left
        half = 2 + (y > 26) * (y - 26) * .7
        for x in range(int(16 - half), int(16 + half) + 1):
            u = (x - (16 - half)) / (2 * half + .01)
            p.px(x, y, 7 if u < .3 else 6 if u < .75 else 8)
    def branch(x, y, ang, ln, w):
        for k in range(ln):
            x2, y2 = x + math.cos(ang) * k, y - math.sin(ang) * k
            for d in range(w): p.px(round(x2), round(y2) + d, 7 if d == 0 else 6 if d < w - 1 or w == 1 else 8)
        return x + math.cos(ang) * ln, y - math.sin(ang) * ln
    for a, ln, y0 in ((2.4, 9, 15), (.7, 10, 13), (1.9, 6, 11), (1.2, 7, 10), (2.9, 5, 20), (.25, 6, 19)):
        ex, ey = branch(16, y0, a, ln, 2)
        branch(ex, ey, a + R.choice((-.5, .5)), 4, 1)
    p.edge(8, only={6, 7})
    for x in range(12, 22): p.px(x, 31, 8) if not p.get(x, 31) else None
    return p


# ---------------------------------------------------------------- the detail pass (V3, the owner asked for it 25 Dec)
# Holon 07: 1 pale, 2-4 drained greens light to dark, 5 tan, 6 grey-brown, 7 red-brown, 8 dark brown, 9 peach, 12-15 greens light to dark
def _shadow(p, cx, cy, rx, ry, c=15):
    """a soft oval of shadow on the grass, falling to the right of the foot (as under Emerald's town buildings)"""
    for y in range(p.h):
        for x in range(p.w):
            if ell(cx, cy, rx, ry, x + .5, y + .5) <= 1 and not p.get(x, y): p.px(x, y, c)


def _limb(p, x, y, ang, ln, w0, w1, R, depth, tips):
    """a branch that tapers from w0 to w1 wide, its upper side lit, forking towards its end"""
    pts = []
    for k in range(ln):
        t = k / max(1, ln - 1); ang2 = ang + math.sin(k * .7 + depth) * .06
        x += math.cos(ang2); y -= math.sin(ang2); w = w0 + (w1 - w0) * t
        pts.append((x, y))
        nx, ny = -math.sin(ang2), -math.cos(ang2)                           # the side facing up (towards the light)
        n = max(1, round(w))
        for d in range(n):
            off = d - (n - 1) / 2
            c = 5 if d == 0 and n > 2 else 7 if d == 0 or (d == 1 and n > 3) else 8 if d == n - 1 and n > 1 else 6
            p.px(round(x + nx * off), round(y + ny * off), c)
    if depth > 0:
        for da in (R.uniform(.35, .7), -R.uniform(.35, .7)):
            if R.random() < .85: _limb(p, x, y, ang + da, max(2, int(ln * R.uniform(.45, .65))), max(1, w1), 1, R, depth - 1, tips)
    else: tips.append((round(x), round(y)))


def dead_tree_v3(seed=1):
    """a dead tree with bark, a knot, a snapped crown, splayed roots and its shadow; 2 x 2 like V2"""
    p = Pix(32, 32); R = random.Random(seed * 7 + 1)
    lean = (-.6, .6)[seed % 2]
    for y in range(8, 30):                                                  # the trunk, leaning a little, wider at the foot
        t = (y - 8) / 21; cx = 16 + lean * (1 - t) * 3; half = 1.6 + t * 1.2 + (y > 26) * (y - 26) * .8
        for x in range(int(cx - half), int(cx + half) + 1):
            u = (x - (cx - half)) / (2 * half + .01)
            c = 5 if u < .14 else 7 if u < .38 else 6 if u < .78 else 8
            if c in (7, 6) and (x + (y // 3)) % 3 == 0: c = 8 if c == 6 else 6          # the bark's grooves
            p.px(x, y, c)
    kx, ky = int(16 + lean * 1.5), 19                                       # a knot hole
    for x, y, c in ((kx, ky, 8), (kx, ky + 1, 8), (kx + 1, ky, 8), (kx + 1, ky + 1, 8), (kx - 1, ky, 7), (kx, ky - 1, 5), (kx, ky + 2, 6), (kx + 1, ky + 2, 6)): p.px(x, y, c)
    top = int(16 + lean * 3)                                                # the crown snapped off: jagged pale wood
    for x, y in ((top - 1, 7), (top, 6), (top + 1, 8), (top + 2, 7)): p.px(x, y, 9)
    p.px(top, 7, 5); p.px(top + 1, 7, 9)
    tips = []
    for a, ln, y0 in ((2.45, 8, 14), (.65, 9, 12), (2.0, 5, 10), (1.05, 6, 9), (2.85, 5, 20), (.3, 5, 18)):
        _limb(p, 16 + lean * (1 - (y0 - 8) / 21) * 3, y0, a, ln, 2 if y0 < 16 else 1.6, 1, R, 2 if ln > 6 else 1, tips)
    for dx, ln in ((-1, 6), (1, 6), (-.35, 3), (.45, 3)):                   # roots splaying out over the ground
        for k in range(ln):
            x, y = 16 + dx * k * 1.3, 29 + min(2, k * .4)
            p.px(round(x), round(y), 7 if k < 2 else 6); p.px(round(x), round(y) + 1, 8)
    p.edge(8, only={5, 6, 7, 9})
    _shadow(p, 20, 30.5, 9, 1.8)
    return p


def power_tree_v3():
    """the Power Tree with a detail pass: leaf clusters with lit rims and shaded undersides, the clumps casting shade on the ones behind,
    bark and moss on the trunk, buttress roots, motes of light, and its shadow; 5 x 5 like V2"""
    p = Pix(80, 80); R = random.Random(5)
    _shadow(p, 46, 77, 26, 3.2)
    for y in range(38, 79):                                                 # trunk and buttress roots, lit left
        t = (y - 38) / 40; half = 6.5 + 10 * max(0, t - .5) ** 1.5 * 2.6
        for x in range(int(40 - half), int(40 + half) + 1):
            u = (x - (40 - half)) / (2 * half)
            c = 5 if u < .12 else 7 if u < .5 else 6 if u < .82 else 8
            if t > .55 and abs(x - 40) > 4 and (x - 40) % 6 in (0, 1): c = 8 if (x - 40) % 6 == 0 else 6     # between the roots
            elif c in (7, 6) and (x * 2 + y // 4) % 5 == 0: c = 8 if c == 6 else 6                         # bark
            if t > .7 and c in (7, 5) and (x + y) % 4 == 0 and abs(x - 40) > 3: c = 3                       # moss on the roots
            p.px(x, y, c)
    for y in range(38, 44):                                                 # the canopy's shade on the top of the trunk
        for x in range(30, 51):
            if p.get(x, y) in (5, 7, 6): p.px(x, y, 8 if y < 41 else 6)
    clumps = [(40, 31, 31, 18, 4), (18, 31, 15, 11, 4), (62, 31, 15, 11, 4), (40, 15, 23, 12, 3), (23, 19, 14, 10, 3), (57, 19, 14, 10, 3),
              (29, 37, 14, 8, 3), (52, 38, 14, 8, 3), (40, 26, 17, 11, 2), (28, 10, 11, 7, 2), (51, 9, 12, 7, 2), (40, 6, 9, 5, 1)]
    ramp = {4: (3, 4, 4, 8), 3: (2, 3, 4, 4), 2: (1, 2, 3, 4), 1: (1, 1, 2, 3)}
    for n, (cx, cy, rx, ry, tone) in enumerate(clumps):
        lit, mid, dark, under = ramp[tone]
        for y in range(80):
            for x in range(80):
                e = ell(cx, cy, rx, ry, x + .5, y + .5)
                if e > 1: continue
                # the clump's edge is lumpy: leaf clusters, not a smooth oval
                bump = math.sin(math.atan2(y - cy, x - cx) * 9 + n) * .08
                if e > 1 - .1 + bump: continue
                lx, ly = (x - cx) / rx, (y - cy) / ry
                shade = lx * .45 + ly * .75
                c = lit if shade < -.35 else mid if shade < .35 else dark
                if ly > .72 and e > .55: c = under                                   # the underside, in shade
                p.px(x, y, c)
        # leaf clusters scattered over the clump: a small leaf shape, lighter on the lit side, darker on the shaded
        for _ in range(int(rx * ry / 9)):
            x, y = R.uniform(cx - rx, cx + rx), R.uniform(cy - ry, cy + ry)
            e = ell(cx, cy, rx, ry, x, y)
            if e > .8: continue
            shade = (x - cx) / rx * .45 + (y - cy) / ry * .75
            hi, lo = (lit, mid) if shade < -.1 else (mid, dark) if shade < .4 else (dark, under)
            x, y = int(x), int(y)
            for dx, dy, cc in ((-1, 0, hi), (0, 0, hi), (1, 0, lo), (0, -1, hi), (0, 1, lo), (1, 1, lo)): p.px(x + dx, y + dy, cc)
        # this clump shades the top of whatever lies just under its lower edge
        for x in range(int(cx - rx), int(cx + rx) + 1):
            yb = cy + ry * math.sqrt(max(0, 1 - ((x + .5 - cx) / rx) ** 2))
            for y in (int(yb) + 1, int(yb) + 2):
                if p.get(x, y) in (1, 2): p.px(x, y, 3)
                elif p.get(x, y) == 3: p.px(x, y, 4)
    for _ in range(22):                                                     # the motes of light it gives off, some drifting round the trunk
        x, y = R.randrange(10, 70), R.randrange(2, 60)
        if p.get(x, y) not in (0, 15) or y > 44:
            p.px(x, y, 9); p.px(x - 1, y, 1); p.px(x + 1, y, 1); p.px(x, y - 1, 1); p.px(x, y + 1, 1)
    p.edge(8, only={1, 2, 3, 4, 5, 6, 7, 9})
    return p


# ---------------------------------------------------------------- coral (1 x 1), on sand or in the shallows
def coral(v, seed=1, wet=False):
    p = Pix(16, 16); R = random.Random(seed)
    L, M, Dk, Ink, Hi = 5, 6, 14, 15, 1                                   # the copied pack-ice palette: 5, 6, 14 and 15 are free there, 1 is its white
    if v == 1:
        p.d.ellipse((3, 5, 12, 13), fill=M); p.d.ellipse((5, 3, 10, 8), fill=L)
        p.edge(Ink)
        return p
    def stalk(x, y, ln, ang):
        for k in range(ln):
            xx, yy = x + math.cos(ang) * k, y - math.sin(ang) * k
            p.px(round(xx), round(yy), M if k < ln - 2 else L)
            p.px(round(xx) + 1, round(yy), Dk)
        return xx, yy
    for x0, a, ln in ((8, 1.57, 9), (6, 2.2, 7), (10, .9, 7), (7, 2.7, 4), (9, .4, 4)):
        ex, ey = stalk(x0, 14 if not wet else 12, ln, a)
        p.px(round(ex), round(ey) - 1, Hi); p.px(round(ex), round(ey), L)
    p.edge(Ink, only={L, M, Dk})
    if wet:                                                              # the water's line across its foot
        for x in range(2, 14):
            if p.get(x, 12): p.px(x, 12, Hi)
    return p


# ---------------------------------------------------------------- the dome's way in (two squares, in the plaque's place)
def dome_door(v):
    """over Holon's dome: its plaque squares 0x36D (top) and 0x36E (foot) become an opening. Palette 06"""
    p = Pix(16, 32)
    if v == 1:
        p.d.rectangle((3, 10, 12, 31), fill=8)
        return p
    for y in range(6, 32):                                               # an arch cut into the rock, the left reveal lit, the far wall glowing faintly
        for x in range(2, 14):
            if y >= 12 or ell(8, 12, 6, 6, x + .5, y + .5) <= 1:
                p.px(x, y, 13 if x < 4 else 8)
    for y in range(14, 30):
        for x in range(6, 11):
            if ell(8.5, 22, 3, 8, x + .5, y + .5) <= 1: p.px(x, y, 14)
    for x in range(3, 13): p.px(x, 30, 11); p.px(x, 31, 12)               # the sill
    for y in range(7, 30): p.px(2 if y > 11 else 3, y, 10)
    return p


# ---------------------------------------------------------------- a lake pillar, tuned (three squares, over 0x35E/0x35F/0x360)
def pillar_band(v):
    """the band of light a tuned pillar shows: drawn over Holon's pillar, palette 06, whose indices 3 and 4 (unused by any
    Holon tile today) become two of the sphere's glow blues (see H6G)"""
    p = Pix(16, 48)
    rows = (9, 14, 34) if v == 2 else (14,)                                # clear of the carved diamond
    for y0 in rows:
        for x in range(4, 12):
            if v == 1: p.px(x, y0, 3); p.px(x, y0 + 1, 4)
            else:
                curve = 1 if x in (4, 11) else 0                          # the band follows the round of the pillar
                p.px(x, y0 + curve, 1 if x in (6, 7) else 3 if x < 9 else 4); p.px(x, y0 + 1 + curve, 4 if x < 9 else 13)
    if v == 2:
        for y in range(0, 6):
            for x in range(6, 10):
                if (x + y) % 3 == 0: p.px(x, y + 2, 3)                     # a little hum rising off the top
    return p


H6G = list(H6); H6G[3], H6G[4] = (168, 240, 248), (72, 168, 232)


# ---------------------------------------------------------------- the volcano's smoke (an object, 32 x 32)
def smoke(v, frame=0):
    p = Pix(32, 32); g = [(0, 0, 0), (232, 232, 232), (200, 200, 208), (160, 160, 172), (120, 120, 136)]
    puffs = [(16, 26, 7), (13, 18, 6), (18, 11, 5), (14, 5, 4)] if frame == 0 else [(16, 27, 7), (18, 19, 6), (14, 12, 5), (17, 5, 4)]
    for cx, cy, r in puffs:
        for y in range(32):
            for x in range(32):
                e = ell(cx, cy, r, r * .85, x + .5, y + .5)
                if e <= 1:
                    if v == 1: p.px(x, y, 2)
                    else:
                        s = (x - cx) / r * .5 + (y - cy) / r * .6
                        p.px(x, y, 1 if s < -.35 else 2 if s < .25 else 3)
    if v == 2: p.edge(4)
    return p, g


PIECES = [('Lasting Flame', lasting_flame, FIRE, (3, 3)), ('Giant Stump', giant_stump, H7, (4, 3)), ('Power Tree', power_tree, H7, (5, 5)),
          ('Dead tree', dead_tree, H7, (2, 2)), ('Coral', coral, None, (1, 1)), ('Dome door', dome_door, H6, (1, 2)), ('Pillar band', pillar_band, H6, (1, 3))]


def coral_pal():
    """the copied pack-ice palette, with coral pinks in its spare slots (filled in by maps.py once the ice is copied)"""
    pal = [(0, 0, 0)] * 11 + [(248, 248, 248)] + CORAL[:4]
    return pal


if __name__ == '__main__':
    pass
