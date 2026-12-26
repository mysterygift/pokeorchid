#!/usr/bin/env python3
"""The Battle Dungeon's new outside on MAP_POKETOPIA_PARK: a cave mouth in a rocky knoll among the park's trees, a stone arch with a
keystone over the way in, and a torch burning on a post either side. It replaces the old Pike's Seviper at (50-54, 8-21).

The reference is the map preview, dev_scripts/map_previews/mockups/special/battle_dungeon.png (scenes_special.battle_dungeon()).
The knoll is drawn as solids, the way depth.Stage does it (screen row = ground + y - z, nearer hides farther): a union of
half-ellipsoids, cut into slab stones (Voronoi cells on the surface), lit from the top left, with grass where the top is flat.

Drafts only: writes PNGs into mockups/dungeon/ and touches nothing else. It drew against the tileset before install_dungeon.py,
while the Seviper was still in it: rerun it now and the room it counts is wrong.
usage: .venv/bin/python -B dev_scripts/battle_resort/dungeon.py
"""
import math
import os
import random
import struct
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
os.chdir(ROOT)
sys.path.insert(0, os.path.join(ROOT, "dev_scripts", "rail_tileset"))
sys.path.insert(0, os.path.join(ROOT, "dev_scripts", "tile_depth"))
import tsio
from PIL import Image, ImageDraw

OUT = "dev_scripts/battle_resort/mockups/dungeon/"
PRI, SEC = "primary/battle_park", "secondary/battle_park"
W, H = 64, 76                                    # the park
DOOR = (55, 7)                                   # deep in the woods in the park's north-east corner (the Seviper's was 52, 18)
X0, Y0, CW, CH = DOOR[0] - 7, DOOR[1] - 7, 12, 11  # the drawing: 12 x 11 cells, the door 7 in from the left
CX = (DOOR[0] - X0) * 16 + 8                     # the middle of the door, in drawing pixels
BASE = (DOOR[1] - Y0) * 16 + 15                  # 127: the front foot of the knoll, on the door's bottom row


def q5(c):
    """a 24-bit colour as the GBA shows it"""
    return tuple((v >> 3) * 8 + (v >> 3 >> 2) for v in c)


def hexc(s):
    return q5(tuple(int(s[i:i + 2], 16) for i in (0, 2, 4)))


# ------------------------------------------------------------------ the two looks
# role -> (palette, index). Every role of the knoll and arch is in one palette, so no 8x8 tile clashes but the torch tiles in A.
GRASS = {"g2": 7, "g1": 15, "g0": 6}             # pal 3's copy of the ground's teal ramp (the ground tiles are pal 2, same colours)
LOOKS = {
    # A: General's own rock colours (pal 3, the pinkish brown of Route 111's hills), the arch in its greys, the torches in pal 4
    "A": {"name": "General's rock", "pal6": None,
          "roles": {"hi": (3, 9), "r3": (3, 10), "r2": (3, 11), "r1": (3, 12), "r0": (3, 13), "jt": (3, 14), "k": (3, 8),
                    "a3": (3, 2), "a2": (3, 3), "a1": (3, 4), "a0": (3, 5), "sh": (3, 6),
                    **{k: (3, v) for k, v in GRASS.items()},
                    "fw": (4, 1), "fy": (4, 11), "fo": (4, 12), "fr": (4, 13), "ib": (4, 3), "ir": (4, 7),
                    "t1": (4, 5), "t0": (4, 6), "p1": (4, 4), "p0": (4, 5)}},
    # B: the preview's warm grey stone, in a palette of its own (slot 6 is free); flames listed in 06.pla so they stay lit at night
    "B": {"name": "the preview's grey stone",
          "pal6": [hexc("183152"), (255, 255, 255), hexc("d8d0c0"), hexc("aca094"), hexc("847a70"), hexc("5c5450"), hexc("28243a"),
                   (164, 213, 197), (115, 197, 164), (65, 180, 131), hexc("f8c848"), hexc("e86830"), hexc("c8a070"), hexc("8c6038"),
                   hexc("3c3444"), hexc("fff8d0")],
          "roles": {"hi": (6, 2), "r3": (6, 2), "r2": (6, 3), "r1": (6, 4), "r0": (6, 5), "jt": (6, 5), "k": (6, 6),
                    "a3": (6, 2), "a2": (6, 3), "a1": (6, 4), "a0": (6, 5), "sh": (6, 9),
                    "g2": (6, 7), "g1": (6, 8), "g0": (6, 9),
                    "fw": (6, 15), "fy": (6, 10), "fo": (6, 11), "fr": (6, 11), "ib": (6, 14), "ir": (6, 5),
                    "t1": (6, 12), "t0": (6, 13), "p1": (6, 12), "p0": (6, 13)}},
}


# ------------------------------------------------------------------ drawing
class Canvas:
    def __init__(self):
        self.w, self.h = CW * 16, CH * 16
        self.px = [[None] * self.w for _ in range(self.h)]
        self.near = {}

    def dot(self, x, y, z, c):
        """a point in plan (x across, y towards the camera) at height z; nearer points win"""
        sx, sy = int(round(x)), int(round(y - z))
        if 0 <= sx < self.w and 0 <= sy < self.h and y >= self.near.get((sx, sy), -1e9):
            self.near[sx, sy] = y
            self.px[sy][sx] = c

    def get(self, x, y):
        return self.px[y][x] if 0 <= x < self.w and 0 <= y < self.h else None


BALLS = [  # (x, y, rx, ry, height, grass from): the main dome, a crest behind it and a lower shoulder either side
    (CX, BASE - 22, 46, 22, 36, 99), (CX + 3, BASE - 34, 28, 13, 44, 36),
    (CX - 37, BASE - 15, 19, 14, 24, 22.5), (CX + 37, BASE - 16, 19, 14, 22, 20.5)]


def height(x, y):
    best, who = 0.0, None
    for i, (bx, by, rx, ry, hh, _) in enumerate(BALLS):
        q = 1 - ((x - bx) / rx) ** 2 - ((y - by) / ry) ** 2
        if q > 0:
            h = hh * math.sqrt(q) * (1 + .07 * (smooth(x / 6, y / 5, i) - .5))     # a rougher skyline
            if h > best:
                best, who = h, i
    return best, who


def normal(x, y, z, i):
    bx, by, rx, ry, hh, _ = BALLS[i]
    n = ((x - bx) / rx ** 2, (y - by) / ry ** 2, max(z, .01) / hh ** 2)
    l = math.sqrt(sum(v * v for v in n))
    return tuple(v / l for v in n)


LIGHT = (-.55, -.25, .8)
_l = math.sqrt(sum(v * v for v in LIGHT))
LIGHT = tuple(v / _l for v in LIGHT)


def knoll(cv):
    """the surface points of the knoll, front-most per screen pixel: {(sx, sy): (x, y, z, ball)}"""
    pts = {}
    for sx in range(cv.w):
        prev = None
        y = 40.0
        while y < BASE + 1:
            z, who = height(sx + .5, y)
            if who is not None:
                sy = y - z
                lo = int(math.floor(sy))
                hi = int(math.floor(prev[1] - prev[2])) if prev else lo
                for r in range(min(lo, hi), max(lo, hi) + 1):         # fill the rows a steep face jumps over
                    k = (sx, r)
                    if y >= cv.near.get(k, -1e9):
                        cv.near[k] = y
                        zz = y - r - .5
                        pts[k] = (sx + .5, y, max(0.0, min(z, zz) if prev else z), who)
                prev = (sx, y, z)
            else:
                prev = None
            y += .1
    return pts


def stones(pts, size, seed):
    """seed points spread over the surface, at least `size` apart: the middle of each slab"""
    rnd = random.Random(seed)
    keys = list(pts)
    rnd.shuffle(keys)
    seeds = []
    for k in keys:
        p, r = pts[k][:3], size * (.75 + .5 * rnd.random())             # big slabs and small ones
        if all((p[0] - s[0]) ** 2 + (p[1] - s[1]) ** 2 + (p[2] - s[2]) ** 2 > ((r + s[3]) / 2) ** 2 for s in seeds):
            seeds.append(p + (r,))
    return seeds


def nearest(p, seeds):
    d = sorted(((p[0] - s[0]) ** 2 + (p[1] - s[1]) ** 2 * .6 + (p[2] - s[2]) ** 2, i) for i, s in enumerate(seeds))
    return d[0][1], math.sqrt(d[1][0]) - math.sqrt(d[0][0])


def noise(x, y, s):
    return (math.sin(x * 12.9898 + y * 78.233 + s * 37.719) * 43758.5453) % 1


def smooth(x, y, s):
    """value noise, 0..1, varying over about one unit"""
    ix, iy = math.floor(x), math.floor(y)
    fx, fy = x - ix, y - iy
    fx, fy = fx * fx * (3 - 2 * fx), fy * fy * (3 - 2 * fy)
    a, b, c, d = (noise(ix + i, iy + j, s) for j in (0, 1) for i in (0, 1))
    return (a * (1 - fx) + b * fx) * (1 - fy) + (c * (1 - fx) + d * fx) * fy


def in_mouth(x, z):
    """the cave mouth on the knoll's face: 13 px wide, round topped, inside the arch"""
    u = abs(x - CX)
    return u < RI and (z < SPRING or math.hypot(u, z - SPRING) < RI)


def draw_knoll(cv):
    pts = knoll(cv)
    seeds = stones(pts, 8.5, 7)
    cell = {}
    for k, p in pts.items():
        cell[k] = nearest(p[:3], seeds)
    # each slab's own light: the mean normal of its pixels
    acc = {}
    for k, p in pts.items():
        n = normal(*p)
        a = acc.setdefault(cell[k][0], [0, 0, 0, 0])
        for i in range(3):
            a[i] += n[i]
        a[3] += 1
    tone = {}
    for s, a in acc.items():
        n = [v / a[3] for v in a[:3]]
        l = math.sqrt(sum(v * v for v in n)) or 1
        tone[s] = sum(v / l * w for v, w in zip(n, LIGHT)) + (noise(s, 3, 1) - .5) * .18
    for (sx, sy), p in pts.items():
        x, y, z, who = p
        n = normal(*p)
        lit = sum(a * b for a, b in zip(n, LIGHT))
        if n[2] > .5 and z > BALLS[who][5] - 4 * smooth(sx / 2.5, sy / 2, 5):      # the tops hold grass, raggedly
            tuft = (sx * 3 + sy * 5 + int(4 * smooth(sx / 3, sy / 3, 8))) % 7          # short strokes of light and shade, as in General's grass
            c = "g2" if lit > .8 and tuft == 0 else "g0" if lit < .55 or tuft == 3 and lit < .85 else "g1"
        elif y > BASE - 8 and in_mouth(x, z) and who == 0:
            c = "k"
        else:
            s, gap = cell[sx, sy]
            t = tone[s]
            c = "jt" if gap < 1.1 else "r3" if t > .7 else "r2" if t > .42 else "r1" if t > .14 else "r0"
        cv.px[sy][sx] = c
    # slab edges: a lit rim top left, a dark one bottom right, as on General's rocks
    snap = [r[:] for r in cv.px]
    step = {"r0": "r1", "r1": "r2", "r2": "r3", "r3": "hi"}
    down = {"hi": "r2", "r3": "r2", "r2": "r1", "r1": "r0", "r0": "jt"}
    for sy in range(cv.h):
        for sx in range(cv.w):
            c = snap[sy][sx]
            if c in step:
                up, left = snap[sy - 1][sx] if sy else None, snap[sy][sx - 1] if sx else None
                dn = snap[sy + 1][sx] if sy + 1 < cv.h else None
                rt = snap[sy][sx + 1] if sx + 1 < cv.w else None
                if up == "jt" or left == "jt":
                    cv.px[sy][sx] = step[c]
                elif dn == "jt" or rt == "jt":
                    cv.px[sy][sx] = down[c]
    # grass hangs over the rock: a dark fringe on its lower edge, and a shadow line on the rock under it
    snap = [r[:] for r in cv.px]
    for sy in range(cv.h - 1):
        for sx in range(cv.w):
            if snap[sy][sx] in ("g2", "g1", "g0") and snap[sy + 1][sx] not in ("g2", "g1", "g0", None):
                cv.px[sy][sx] = "g0"
                if snap[sy + 1][sx] != "k":
                    drip = int(3 * noise(sx, 0, 11) ** 2)                 # blades hanging over the edge
                    for d in range(drip):
                        if sy + 1 + d < cv.h and snap[sy + 1 + d][sx] not in (None, "k"):
                            cv.px[sy + 1 + d][sx] = "g1" if d < drip - 1 else "g0"
                    sy2 = sy + 1 + drip
                    if sy2 < cv.h and snap[sy2][sx] not in (None, "k"):
                        cv.px[sy2][sx] = "jt"
                    if noise(sx, sy, 9) > .5 and sy2 + 1 < cv.h and snap[sy2 + 1][sx] not in (None, "k"):
                        cv.px[sy2 + 1][sx] = "r0"
    # the outline: deep tone of the rock along the sides and foot, softer (r1) where the knoll meets the sky behind
    snap = [r[:] for r in cv.px]
    for sy in range(cv.h):
        for sx in range(cv.w):
            c = snap[sy][sx]
            if c is None or c == "k":
                continue
            nb = [snap[sy + j][sx + i] if 0 <= sx + i < cv.w and 0 <= sy + j < cv.h else None for i, j in ((-1, 0), (1, 0), (0, -1), (0, 1))]
            if None in nb:
                if c in ("g2", "g1", "g0"):
                    cv.px[sy][sx] = "g0"
                elif nb[3] is None or nb[1] is None:
                    cv.px[sy][sx] = "jt"
                else:
                    cv.px[sy][sx] = "r1" if c != "jt" else c
    return pts


SPRING, RI, RO = 16, 6.5, 13                       # the arch: its springing line, the ring's inner and outer radius


def arch_part(x, z):
    """the arch as a front elevation, x from the door's middle, z up: None, 'open', 'pier', 'plinth', 'ring' or 'key'"""
    u, r = abs(x), math.hypot(x, z - SPRING)
    if z < SPRING and u < RI or z >= SPRING and r < RI:
        return "open"
    if u < 3 and z >= SPRING and RI - .5 <= r and z - SPRING < RO + 2.5:
        return "key"
    if z >= SPRING and r < RO:
        return "ring"
    if z < 2 and u < 14:
        return "plinth"
    if z < SPRING and u < 13:
        return "pier"
    return None


def draw_arch(cv):
    """two square piers in courses, a ring of six wedge stones and a keystone standing proud, 2 px in front of the knoll's foot.
    Drawn as a front elevation with a 2 px top, then outlined: lighter top and left, the rock's deep tone right and below."""
    Y1 = BASE + 2
    el = {}
    for zi in range(0, 34):
        for xi in range(-15, 15):
            x, z = xi + .5, zi + .5
            part = arch_part(x, z)
            if part:
                el[xi, zi] = (part, x, z)
    out = {}
    for (xi, zi), (part, x, z) in el.items():
        if part == "open":
            c = "k"
        elif part == "plinth":
            c = "a1" if x > 0 else "a2"
        elif part == "pier":
            u = abs(x)
            c = "a0" if zi % 5 == 4 and u < 12.5 else "a3" if (x < 0 and u > 12) or (x > 0 and u < 7) else "a1" if (x < 0 and u < 7) or (x > 0 and u > 12) else "a2"
        elif part == "key":
            c = "a0" if abs(x) > 2.5 else "a3" if x < 0 else "a2"
        else:                                       # six wedges, three a side of the keystone, with dark joints between
            ang = math.degrees(math.atan2(z - SPRING, x))
            r = math.hypot(x, z - SPRING)
            cuts = (0, 26, 52, 180 - 52, 180 - 26, 180)
            near = min(abs(ang - a) for a in cuts[1:-1]) * math.pi / 180 * r
            left = ang > 90
            if near < .7:
                c = "a0"
            elif r > RO - 1.2:
                c = "a3" if left else "a2"
            elif r < RI + 1:
                c = "a1"
            else:
                c = "a2" if left else "a1" if ang < 26 else "a2"
        out[xi, zi] = c
    # the top: 2 px of the ring and keystone seen from above
    top = {}
    for (xi, zi), c in out.items():
        if el[xi, zi][0] in ("ring", "key") and (xi, zi + 1) not in out:
            for d in (1, 2):                        # joints carry over the top; the keystone's top is the lightest
                top[xi, zi + d] = "a0" if c == "a0" and el[xi, zi][0] == "ring" else "a3" if xi < 0 or el[xi, zi][0] == "key" and d == 2 else "a2"
    out.update(top)
    # outline
    solid = {k for k, c in out.items() if c != "k"}
    for (xi, zi) in list(solid):
        if (xi + 1, zi) not in out or (xi, zi - 1) not in out and zi > 0:
            out[xi, zi] = "jt"
        elif (xi - 1, zi) not in out or (xi, zi + 1) not in out:
            out[xi, zi] = "a1"
    for (xi, zi), c in out.items():
        sx, sy = CX + xi, Y1 - zi
        if 0 <= sx < cv.w and 0 <= sy < cv.h:
            cv.px[sy][sx] = c
            cv.near[sx, sy] = Y1


FLAME = """
...o...
...oo..
..ofo..
..ofyo.
.ofyyo.
.oyywyo
oyywyyo
oywwwyo
oywwwyo
.oywyo.
..ooo..
"""
BOWL = """
iiiiiii
.bbbbb.
..bbb..
"""


def draw_torch(cv, x, y):
    """a post, an iron bowl and the flame, on the ground at plan (x, y)"""
    for z in range(0, 13):
        cv.dot(x - 1, y, z, "t1")
        cv.dot(x, y, z, "t0")
    key = {"o": "fo", "y": "fy", "w": "fw", "f": "fr", "i": "ir", "b": "ib"}
    for art, z0 in ((BOWL, 15), (FLAME, 26)):           # the bowl's rim at 15, the flame on it
        for j, row in enumerate(art.split()):
            for i, ch in enumerate(row):
                if ch != ".":
                    cv.dot(x - 4 + i, y + .25, z0 - j, key[ch])


TURN_Y, TURN_R, TRAIL_END = BASE + 26, 12, 40        # the trail bends west under the torches and fades out at the ride


def draw_path(cv):
    """trodden earth from the door, bending west across the glade to the ride the player came up. The straight run west
    repeats every 16 px, so it costs only a few tiles"""
    cy = TURN_Y - TURN_R                                # the bend's centre
    for sy in range(BASE - 1, cv.h):
        for sx in range(cv.w):
            x, y = sx + .5, sy + .5
            if y < cy:                                  # down from the door
                d, run = abs(x - CX), False
            elif x > CX - TURN_R:                       # the bend
                d, run = abs(math.hypot(x - (CX - TURN_R), y - cy) - TURN_R), False
            else:                                       # west, repeating
                d, run = abs(y - TURN_Y), True
            if x < TRAIL_END + 8:                       # worn away to nothing at the end
                d += (TRAIL_END + 8 - x) * .5
            k = sx % 16 if run else sx
            half = 5.5 + (noise(k, 0 if run else sy, 4) - .5) * 1.4
            if d < half and cv.px[sy][sx] is None and x > TRAIL_END - 4:
                edge = d > half - 1.2
                cv.px[sy][sx] = "p0" if edge or noise(k, sy, 6) > .86 else "p1"


def shadows(cv):
    """building-style: along the foot and up the right side, 2-3 px, only on the ground"""
    solid = {(x, y) for y in range(cv.h) for x in range(cv.w) if cv.px[y][x] not in (None, "p0", "p1")}
    for x, y in solid:
        for i, j in ((1, 0), (2, 0), (3, 0), (1, 1), (2, 1), (0, 1), (0, 2), (1, 2)):
            k = (x + i, y + j)
            if k not in solid and 0 <= k[0] < cv.w and 0 <= k[1] < cv.h and cv.px[k[1]][k[0]] is None:
                cv.px[k[1]][k[0]] = "sh"


def draw(look):
    cv = Canvas()
    draw_knoll(cv)
    draw_arch(cv)
    cv.near = {k: v for k, v in cv.near.items()}
    for sg in (-1, 1):
        draw_torch(cv, CX + sg * 32, BASE + 14)
    shadows(cv)
    draw_path(cv)
    return cv




# ------------------------------------------------------------------ tiles
# An entry is (tile, hflip, vflip, pal) with tile ("old", n) for one already in the pair or ("new", k) for one this drawing adds.
BLANK = (("old", 0), 0, 0, 0)


class Pack:
    """the drawing cut into metatiles, both layers, against the installed pair"""

    def __init__(self, look):
        self.look = LOOKS[look]
        self.pr = tsio.Pair(PRI, SEC)
        if self.look["pal6"]:
            self.pr.s.pals[6] = self.look["pal6"]
        self.ground = [(("old", e & 1023), e >> 10 & 1, e >> 11 & 1, e >> 12) for e in self.pr.meta(1)[:4]]   # the park's grass
        self.tiles, self.index, self.clash = [], {}, 0

    def pix(self, ent):
        (kind, n), hf, vf, _ = ent
        t = self.pr.tile(n) if kind == "old" else self.tiles[n]
        t = [list(r[::-1]) if hf else list(r) for r in t]
        return t[::-1] if vf else t

    def add(self, pix, pal):
        t = tuple(map(tuple, pix))
        if not any(map(any, t)):
            return BLANK
        for hf, vf in ((0, 0), (1, 0), (0, 1), (1, 1)):
            v = tuple(r[::-1] if hf else r for r in t)
            v = v[::-1] if vf else v
            if v in self.index:
                return (self.index[v], hf, vf, pal)
        self.index[t] = ("new", len(self.tiles))
        self.tiles.append(t)
        return (self.index[t], 0, 0, pal)

    def role(self, r):
        return self.look["roles"][r]

    def cell(self, cv, cx, cy, under=1):
        """under: the metatile the drawing sits on there (its bottom layer is kept)"""
        m = self.pr.meta(under)
        assert not any(e & 1023 for e in m[4:]) or not any(cv.px[cy * 16 + j][cx * 16 + i] for j in range(16) for i in range(16)) or under == 1, under
        ground = [(("old", e & 1023), e >> 10 & 1, e >> 11 & 1, e >> 12) for e in m[:4]]
        bottom, top = [], []
        for q in range(4):
            ox, oy = cx * 16 + q % 2 * 8, cy * 16 + q // 2 * 8
            roles = [[cv.px[oy + j][ox + i] for i in range(8)] for j in range(8)]
            count = {}
            for row in roles:
                for r in row:
                    if r:
                        count[self.role(r)[0]] = count.get(self.role(r)[0], 0) + 1
            pals = sorted(count, key=lambda p: -count[p])
            full = sum(count.values()) == 64
            if not pals:
                bottom.append(ground[q]), top.append(BLANK)
            elif len(pals) > 2:
                raise ValueError("three palettes in one tile at %d,%d" % (cx, cy))
            elif len(pals) == 1 and full:
                bottom.append(self.add([[self.role(r)[1] for r in row] for row in roles], pals[0])), top.append(BLANK)
            elif len(pals) == 1:
                bottom.append(ground[q])
                top.append(self.add([[self.role(r)[1] if r else 0 for r in row] for row in roles], pals[0]))
            else:                                        # two palettes: the bigger over the grass, the other on top of it
                self.clash += 1
                g = self.pix(ground[q])
                gc = self.pr.pal(ground[q][3])
                a, b = sorted(pals, key=lambda p: not all(gc[c] in self.pr.pal(p)[1:] for row in g for c in row))
                base = self.pr.pal(a)
                under = [[self.role(roles[j][i])[1] if roles[j][i] and self.role(roles[j][i])[0] == a else base.index(gc[g[j][i]], 1)
                          for i in range(8)] for j in range(8)]
                bottom.append(self.add(under, a))
                top.append(self.add([[self.role(r)[1] if r and self.role(r)[0] == b else 0 for r in row] for row in roles], b))
        return bottom, top

    def render(self, layers):
        im = Image.new("RGB", (16, 16))
        px = im.load()
        for li, layer in enumerate(layers):
            for q, ent in enumerate(layer):
                t, cols = self.pix(ent), self.pr.pal(ent[3])
                for j in range(8):
                    for i in range(8):
                        if t[j][i] or li == 0:
                            px[q % 2 * 8 + i, q // 2 * 8 + j] = tuple(cols[t[j][i]])
        return im


def build(look):
    """-> (canvas, {cell: (bottom, top)}, pack)"""
    cv = draw(look)
    pk = Pack(look)
    g = new_ground(park_cells())
    cells = {}
    for cy in range(CH):                    # the drawing only goes on grass: trees and hedges round it keep their own cells
        for cx in range(CW):
            if g[(Y0 + cy) * W + X0 + cx] != GRASS_CELL:
                for j in range(16):
                    for i in range(16):
                        cv.px[cy * 16 + j][cx * 16 + i] = None
    for cy in range(CH):
        for cx in range(CW):
            if any(cv.px[cy * 16 + j][cx * 16 + i] for j in range(16) for i in range(16)):
                cells[X0 + cx, Y0 + cy] = pk.cell(cv, cx, cy, g[(Y0 + cy) * W + X0 + cx] & 1023)
    return cv, cells, pk


# ------------------------------------------------------------------ the map, before and after
def park_cells():
    return list(struct.unpack("<%dH" % (W * H), open("data/layouts/PoketopiaPark/map.bin", "rb").read()))


SEVIPER = [(x, y) for y in range(8, 22) for x in range(50, 55)]
# The woods the trail winds through, cells 48-61 x 2-21: T trees, . grass, K the knoll (grass under the drawing). From the plaza
# the trail goes north, west along a ride, north again up a lane into a glade, then east to the cave. Trees stand in pairs of
# columns on even x, as the park's border does, crowns on even rows and trunks on odd ones; a column one cell wide is a hedge.
# Column 47 and everything west of it are left alone: the Ferris wheel reaches into 47.
WOODS_AT = (48, 2)
WOODS = """
TTTTKKKKKKKTTT
TTTTKKKKKKKTTT
TTTTKKKKKKKTTT
TTTTKKKKKKKTTT
TTTTKKKKKKKTTT
TTTTKKKKKKKTTT
TT..........TT
TT..........TT
TT..........TT
TT..........TT
TT..TTTTTTTTTT
TT..TTTTTTTTTT
TT..TTTTTTTTTT
TT..TTTTTTTTTT
TT........TTTT
TT........TTTT
TTTTTTTT..TTTT
TTTTTTTT..TTTT
TTTTTTTT..TTTT
TTTTTTTT..TTTT
""".split()
WHEEL = range(0x3AD, 0x3EF)                         # the Ferris wheel's metatiles: the woods must never cover one
GRASS_CELL = 0x001 | 3 << 12
SOLID = 1 << 10


def new_ground(g):
    """the Seviper, its gravel and the hedged avenue gone: the woods, the trail and the glade, from WOODS"""
    g = g[:]
    ax, ay = WOODS_AT
    t = lambda x, y: 0 <= y - ay < len(WOODS) and 0 <= x - ax < len(WOODS[0]) and WOODS[y - ay][x - ax] == "T"
    for y in range(ay, ay + len(WOODS)):
        for x in range(ax, ax + len(WOODS[0])):
            assert g[y * W + x] & 1023 not in WHEEL, (x, y)
            g[y * W + x] = GRASS_CELL
    for y in range(ay, ay + len(WOODS)):
        for x in range(ax, ax + len(WOODS[0])):
            mate = x + 1 if x % 2 == 0 else x - 1
            if not t(x, y):
                if t(x, y + 1) and t(mate, y + 1) and (y + 1) % 2 == 0 and not t(x, y):      # a crown's top over the grass
                    g[y * W + x] = (0x1CE if x % 2 == 0 else 0x1CF) | 3 << 12
                continue
            if t(mate, y) and (t(x, y + 1) and t(mate, y + 1) if y % 2 == 0 else True):
                if y % 2 == 0:
                    v = 0x1D4
                    if y == ay and (g[(y - 1) * W + x] & 1023) in (0x1DC, 0x1DD):              # under the border: its trunk row
                        g[(y - 1) * W + x] = (0x1E4 if x % 2 == 0 else 0x1E5) | SOLID   # takes this crown's top too
                else:
                    v = 0x1E4 if t(x, y + 1) and t(mate, y + 1) else 0x1DC
                g[y * W + x] = (v + (x % 2)) | SOLID
            else:                                                                            # a hedge
                v = 0x00E if not t(x, y - 1) or y == ay else 0x017 if not t(x, y + 1) else 0x0C6
                g[y * W + x] = v | SOLID
    return g


def picture(g, pr, cells=None, pk=None, area=(44, 0, 64, 24)):
    x0, y0, x1, y1 = area
    im = Image.new("RGBA", ((x1 - x0) * 16, (y1 - y0) * 16))
    for y in range(y0, y1):
        for x in range(x0, x1):
            if cells and (x, y) in cells:
                im.paste(pk.render(cells[x, y]), ((x - x0) * 16, (y - y0) * 16))
            else:
                pr.render_meta(im, g[y * W + x] & 1023, (x - x0) * 16, (y - y0) * 16)
    return im.convert("RGB")


def player(im, x, y, area=(44, 0)):
    """Brendan, facing north, standing on cell (x, y)"""
    sp = Image.open("graphics/object_events/pics/people/brendan/walking.png")
    fr = sp.crop((16, 0, 32, 32)).convert("RGBA")
    pal = sp.getpalette()[:3]
    px, q = sp.crop((16, 0, 32, 32)).load(), fr.load()
    for j in range(32):
        for i in range(16):
            if px[i, j] == 0:
                q[i, j] = (0, 0, 0, 0)
    im.paste(fr, ((x - area[0]) * 16, (y - area[1]) * 16 - 16), fr)
    return im


def budget():
    """free tile slots once the Seviper's own tiles are gone"""
    pr = tsio.Pair(PRI, SEC)
    g = park_cells()
    sev = {g[y * W + x] & 1023 for x, y in SEVIPER if 0x280 <= g[y * W + x] & 1023 <= 0x2BB}
    used = set()
    for i, m in enumerate(pr.p.metatiles + pr.s.metatiles):
        if i not in sev:
            used |= {e & 1023 for e in m}
    anim = {*range(432, 462), *range(464, 474), *range(480, 490), *range(496, 502), *range(508, 512)}
    return [t for t in range(1, 1008) if t not in used and t not in anim and t != 512], sev


ROUTE = [(56, 22), (56, 16), (50, 16), (50, 9), (55, 9), (55, 8)]       # the walk from the plaza to the door, for the mockup


def dots(im, pts, area=(44, 0), col=(255, 235, 120)):
    d = ImageDraw.Draw(im)
    for (x0, y0), (x1, y1) in zip(pts, pts[1:]):
        n = max(abs(x1 - x0), abs(y1 - y0)) * 2
        for i in range(n):
            x = x0 + (x1 - x0) * i / n + .5 - area[0]
            y = y0 + (y1 - y0) * i / n + .5 - area[1]
            d.ellipse((x * 16 - 2, y * 16 - 2, x * 16 + 2, y * 16 + 2), fill=col)
    return im


def main(look="B", rnd="v2"):
    os.makedirs(OUT, exist_ok=True)
    import depth
    g = park_cells()
    before = player(picture(g, tsio.Pair(PRI, SEC)), 52, 19)
    free, sev = budget()
    cv, cells, pk = build(look)
    ground = new_ground(g)
    after = player(picture(ground, pk.pr, cells, pk), DOOR[0], DOOR[1] + 1)
    route = dots(picture(ground, pk.pr, cells, pk), ROUTE)
    pals = sorted({e[3] for b, t in cells.values() for e in b + t if e != BLANK})
    line = "%s: %d new tiles (%d free), %d metatiles (%d free), palettes %s, palette clashes per tile %d" % (
        LOOKS[look]["name"], len(pk.tiles), len(free), len(cells), len(sev) + 17, pals, pk.clash)
    print(line)
    close = Image.new("RGB", (CW * 16, CH * 16))
    for (x, y), m in cells.items():
        close.paste(pk.render(m), ((x - X0) * 16, (y - Y0) * 16))
    close.save(OUT + "%s_piece.png" % rnd)
    sh = depth.sheet("Battle Dungeon: %s, deeper in the woods" % rnd.upper(), line, [("", [before, after, route])], 3,
                     names=("BEFORE", "AFTER", "THE WALK IN"))
    sh.save(OUT + "%s_map.png" % rnd)


if __name__ == "__main__":
    main()
