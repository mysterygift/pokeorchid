#!/usr/bin/env python3
"""
Mockups for (1) an underground Tosa Rail station exterior and (2) a general route gatehouse.

Every mockup is drawn only with colours from palettes the game already loads, and each 8x8 tile is
checked to fit ONE palette (GBA rule). Unique tiles are counted with H/V flips merged, the way the
metatile format can reuse them.

  station   -> gTileset_TosaPort (secondary): General pal 1 (the gateway's roof/wall palette),
               General pal 2 (grass greens) and Tosa pal 10 (station greys); no new palette slot.
  gatehouse -> gTileset_General (primary): only General pals 0-5, so it works on any route whatever
               the secondary.

usage: .venv/bin/python dev_scripts/station_gatehouse/mockups.py      (Pillow)
writes dev_scripts/station_gatehouse/mockups/{station,gatehouse}.png
"""
import os
import sys

from PIL import Image, ImageDraw, ImageFont

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
sys.path.insert(0, os.path.join(ROOT, "dev_scripts", "rail_tileset"))
from tsio import Pair  # noqa: E402

OUT = os.path.join(HERE, "mockups")
PAIR = Pair("primary/general", "secondary/tosa_port")
PALS = {i: PAIR.pal(i) for i in range(13)}

# ---- palette 1 (General): the gateway's palette ----------------------------------------------
OL = (41, 49, 90)      # outline
DK = (65, 74, 106)
G6 = (98, 98, 123)
G5 = (131, 131, 139)
B4 = (156, 180, 222)
B3 = (189, 205, 230)
B2 = (222, 230, 238)
WH = (255, 255, 255)
S9 = (115, 189, 246)   # glass
S10 = (98, 172, 238)
R11 = (255, 189, 131)  # roof peach -> red
R12 = (238, 148, 115)
R13 = (222, 106, 98)
R14 = (205, 65, 82)
# ---- palette 2 (General): greens / earth -----------------------------------------------------
GA = (164, 213, 197)
GB = (115, 197, 164)
GC = (65, 180, 131)
GD = (24, 164, 106)
EA = (164, 98, 90)
EB = (106, 90, 90)
EC = (65, 57, 49)
# ---- palette 4 (General): Mart blue + yellow -------------------------------------------------
P4 = dict(W=(255, 255, 255), L=(222, 230, 238), Y=(248, 208, 48), YD=(200, 144, 24), OL=(40, 40, 48),
          GR=(156, 164, 189), b0=(172, 197, 230), b1=(139, 164, 222), b2=(106, 131, 213), b3=(82, 106, 213),
          b4=(65, 90, 189), b5=(57, 82, 156), b6=(41, 65, 139))
# ---- palette 5 (General): tan roof + pal-1 blues -----------------------------------------------
T1 = (238, 230, 164)
T2 = (222, 205, 131)
T3 = (213, 180, 106)
T4 = (205, 156, 82)
# ---- palette 10 (Tosa): station greys / terracotta ------------------------------------------
C1 = (64, 72, 104)
C2 = (96, 96, 120)
C3 = (128, 128, 144)
C4 = (160, 168, 184)
C5 = (200, 208, 216)
C6 = (232, 232, 232)
C7 = (248, 248, 248)


class Art:
    def __init__(self, cols, rows):
        self.cols, self.rows = cols, rows
        self.w, self.h = cols * 16, rows * 16
        self.px = [[None] * self.w for _ in range(self.h)]
        self.notes = []

    def put(self, x, y, c):
        if 0 <= x < self.w and 0 <= y < self.h:
            self.px[y][x] = c

    def get(self, x, y):
        return self.px[y][x] if 0 <= x < self.w and 0 <= y < self.h else None

    def rect(self, x0, y0, x1, y1, c):
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                self.put(x, y, c)

    def box(self, x0, y0, x1, y1, edge, fill=None):
        if fill is not None:
            self.rect(x0, y0, x1, y1, fill)
        self.rect(x0, y0, x1, y0, edge)
        self.rect(x0, y1, x1, y1, edge)
        self.rect(x0, y0, x0, y1, edge)
        self.rect(x1, y0, x1, y1, edge)

    def clear(self, x0, y0, x1, y1):
        self.rect(x0, y0, x1, y1, None)


# ============================================================================================
# building parts, Gen 3 proportions (measured from the Tosa gateway, houses, Centre and Mart):
#   door      1 metatile: 12x18 opening inside a 16 px frame, sill on the ground line
#   windows   12x10 (2x2 panes) or a 12 px porthole, top 6-8 px under the eave
#   wall      ~30 px tall under a 4-6 px eave band; roof 3-4 metatiles deep incl. eave
# ============================================================================================

def outline(a, edge=OL, alt=None):
    """Silhouette outline: any pixel touching transparency (or the art's edge) becomes the edge
    colour; pixels in the `alt` palette get that palette's own dark instead (no palette clash)."""
    hit = []
    for y in range(a.h):
        for x in range(a.w):
            c = a.px[y][x]
            if c is None:
                continue
            for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                nx, ny = x + dx, y + dy
                if not (0 <= nx < a.w and 0 <= ny < a.h) or a.px[ny][nx] is None:
                    hit.append((x, y, c))
                    break
    for x, y, c in hit:
        a.px[y][x] = alt[1] if alt and c in alt[0] else edge


def stripe_roof(a, x0, x1, top_of, eave_of, ramp=(R11, R12, R13, R14), edge=OL):
    """Gateway roof: vertical ribs every 8 px, light ridge band, a darker eave face with ribs and
    a dark line under it. top_of / eave_of give the roof's top and eave line per column."""
    lt, md, dk, dd = ramp
    for x in range(x0, x1 + 1):
        top, ey = top_of(x), eave_of(x)
        if top is None:
            continue
        k = x % 8
        for y in range(top, ey + 1):
            if y >= ey - 5:
                c = dd if k in (3, 4) else dk
                if y == ey - 5:
                    c = md
            elif y <= top + 2:
                c = lt if k not in (3, 4) else md
            else:
                c = dk if k == 3 else md if k == 4 else lt
            a.put(x, y, c)
        a.put(x, ey + 1, edge)


def shingle_roof(a, x0, x1, top, eave, ramp, edge):
    """Gen 3 house roof: a light ridge band, 4 px shingle courses with staggered seams in the
    mid tone, an eave face in the dark tone and a dark line under it."""
    lt, md, dk, dd = ramp
    for x in range(x0, x1 + 1):
        for y in range(top, eave + 1):
            k = y - top
            if y > eave - 4:
                c = dk if y < eave else dd
            elif k < 3:
                c = lt
            elif k == 3:
                c = dd
            else:
                ck = (k - 4) % 4
                course = (k - 4) // 4
                c = md
                if ck == 0:
                    c = lt
                elif ck == 3:
                    c = dk
                elif (x + (4 if course % 2 else 0)) % 8 == 0:
                    c = dk
            a.put(x, y, c)
        a.put(x, eave + 1, edge)


def wall(a, x0, x1, y0, y1, face=B3, line=B4, shade=G5, base=G6, edge=OL, hi=B2):
    """Siding wall: shadow under the eave, horizontal boards, a base course, outline."""
    for y in range(y0, y1 + 1):
        for x in range(x0, x1 + 1):
            k = y - y0
            if k < 2:
                c = shade if k == 0 else line
            elif y >= y1 - 3:
                c = base if y < y1 else edge
            else:
                c = line if (k - 2) % 5 == 4 else face
                if (k - 2) % 5 == 0:
                    c = hi
            a.put(x, y, c)
    a.rect(x0, y0, x0, y1, edge)
    a.rect(x1, y0, x1, y1, edge)


def window(a, x, y, frame=WH, glass=S9, glass2=S10, edge=OL, mull=B3):
    """12x10 window, 2x2 panes."""
    a.box(x, y, x + 11, y + 9, edge, frame)
    a.rect(x + 2, y + 2, x + 9, y + 7, glass)
    a.rect(x + 2, y + 5, x + 9, y + 7, glass2)
    a.rect(x + 2, y + 5, x + 9, y + 5, mull)
    a.rect(x + 5, y + 2, x + 6, y + 7, mull)
    a.put(x + 3, y + 3, frame)
    a.put(x + 4, y + 3, frame)
    a.put(x + 3, y + 4, frame)
    a.rect(x + 1, y + 9, x + 10, y + 9, edge)


def porthole(a, cx, cy, r=6, edge=OL, ring=WH, glass=S9, glass2=S10):
    for y in range(cy - r, cy + r):
        for x in range(cx - r, cx + r):
            d = (x + 0.5 - cx) ** 2 + (y + 0.5 - cy) ** 2
            if d < r * r:
                c = edge if d > (r - 1) ** 2 else ring if d > (r - 2) ** 2 else (glass if y < cy + 1 else glass2)
                a.put(x, y, c)
    a.put(cx - 2, cy - 2, ring)
    a.put(cx - 3, cy - 1, ring)


def door(a, col, ground, kind="glass", frame=B2, edge=OL, glass=S9, glass2=S10, dark=OL):
    """1-metatile door: 16 px frame, 12x18 opening, sill on the ground line."""
    x = col * 16
    top = ground - 21
    a.box(x + 1, top, x + 14, ground - 1, edge, frame)
    a.rect(x + 2, top + 1, x + 13, top + 1, WH if frame != WH else B2)
    ox0, ox1, oy0, oy1 = x + 2, x + 13, top + 3, ground - 2
    if kind == "glass":                      # sliding glass door, as the Centre / Mart
        a.box(ox0, oy0, ox1, oy1, edge, glass)
        a.rect(ox0 + 1, oy0 + 9, ox1 - 1, oy1 - 1, glass2)
        a.rect(x + 7, oy0, x + 8, oy1, edge)
        a.put(ox0 + 2, oy0 + 2, WH)
        a.put(ox0 + 2, oy0 + 3, WH)
        a.put(x + 10, oy0 + 2, WH)
    else:                                    # open doorway (dark)
        a.box(ox0, oy0, ox1, oy1, edge, dark)
    a.rect(x + 1, ground - 1, x + 14, ground - 1, edge)


def rear_door(a, col, top, frame=B2, edge=OL, dark=OL, lintel=B4):
    """Back entrance cut into the roof's top edge (walk in from the north)."""
    x = col * 16
    a.clear(x + 1, 0, x + 14, top + 9)
    a.box(x + 1, top - 2, x + 14, top + 9, edge, frame)
    a.rect(x + 2, top - 1, x + 13, top, lintel)
    a.rect(x + 3, top + 1, x + 12, top + 9, dark)
    a.rect(x + 2, top + 9, x + 13, top + 9, edge)


def roundel(a, cx, cy, ring=R14, bar=S10, edge=OL):
    """Rail sign: ring with a bar (generic, not a real operator's mark)."""
    for y in range(cy - 5, cy + 5):
        for x in range(cx - 5, cx + 5):
            d = (x + 0.5 - cx) ** 2 + (y + 0.5 - cy) ** 2
            if d < 25:
                a.put(x, y, edge if d > 16 else ring if d > 6.25 else WH)
    a.rect(cx - 6, cy - 1, cx + 5, cy, bar)
    a.rect(cx - 7, cy - 2, cx + 6, cy - 2, edge)
    a.rect(cx - 7, cy + 1, cx + 6, cy + 1, edge)
    a.put(cx - 7, cy - 1, edge)
    a.put(cx - 7, cy, edge)
    a.put(cx + 6, cy - 1, edge)
    a.put(cx + 6, cy, edge)


def stairs_down(a, x0, x1, y0, y1):
    """Treads seen from above, getting darker as they go down (pal 10 greys)."""
    ramp = [C6, C5, C4, C3, C2]
    n = 0
    for y in range(y0, y1 + 1):
        step = (y - y0) // 4
        c = ramp[min(step, len(ramp) - 1)]
        if (y - y0) % 4 == 3:
            c = C1
        a.rect(x0, y, x1, y, c)
        n += 1


# ============================================================================================
# STATIONS
# ============================================================================================

def posts(a, xs, y0, y1, face=B2, shade=B4, edge=OL):
    """Gen 3 corner / bay posts: 4 px pilasters with a lit face and a shaded side."""
    for x in xs:
        a.rect(x, y0, x + 3, y1, face)
        a.rect(x + 3, y0, x + 3, y1, shade)
        a.rect(x, y0, x, y1, edge)
        a.rect(x + 4, y0, x + 4, y1, edge)


def curb(a, x0, x1, ground, rows=4):
    """Concrete coping where the building meets the dug-out ground (pal 1 greys)."""
    a.rect(x0, ground - rows, x1, ground - 2, B2)
    a.rect(x0, ground - rows, x1, ground - rows, WH)
    a.rect(x0, ground - 2, x1, ground - 2, G5)
    for x in range(x0, x1 + 1, 8):
        a.put(x, ground - rows + 1, B4)
        a.put(x, ground - rows + 2, B4)


def station_terrace():
    """S1 'Terrace': the gateway's striped roof over a 6-column hall; the right three columns
    step down a metatile each, the building walking into the ground."""
    a = Art(9, 6)
    G, eave = 96, 55
    drop = {6: 16, 7: 32, 8: 48}
    top_of = lambda x: 4 + drop.get(x // 16, 0)
    eave_of = lambda x: min(eave + drop.get(x // 16, 0), G - 6)
    stripe_roof(a, 0, 143, top_of, eave_of)
    wall(a, 0, 95, eave + 2, G - 1)
    wall(a, 96, 111, eave + 18, G - 1)
    wall(a, 112, 127, eave + 34, G - 1)
    # side face of each higher section, seen past the step
    for c, d in drop.items():
        x = c * 16
        prev = drop.get(c - 1, 0)
        a.rect(x - 3, 4 + prev + 1, x - 1, 4 + d, R13)
        a.rect(x - 3, 4 + prev + 1, x - 3, 4 + d, R12)
    # last section: roof goes straight into a concrete cut
    a.rect(128, G - 6, 143, G - 6, OL)
    curb(a, 128, 143, G, rows=5)
    for c in range(9):
        for y in range(eave_of(c * 16) + 2, G):
            a.put(c * 16 if c in drop else -1, y, OL)
    posts(a, [1, 92], eave + 2, G - 2)
    for cx in (22, 46):
        porthole(a, cx, 70)
    window(a, 74, 64)
    door(a, 4, G)
    roundel(a, 72, 61)
    for x in range(56, 70):
        pass
    rear_door(a, 4, 4)
    outline(a)
    a.notes = ["9 x 6, door in column 5 of 9 (single glass door)",
               "rear: doorway cut into the roof edge",
               "roof steps down one metatile per column, last one into a concrete cut"]
    return a


def station_ramp():
    """S2 'Ramp': gateway roof; the right third pitches down at 45 degrees into a concrete cut,
    with escalator windows following the slope. Triple glass doors (3 metatiles, 3 warps)."""
    a = Art(9, 6)
    G, eave, xs = 96, 55, 96
    top_of = lambda x: 4 + max(0, x - xs)
    eave_of = lambda x: min(eave + max(0, x - xs), G - 6)
    stripe_roof(a, 0, 143, top_of, eave_of)
    wall(a, 0, xs - 1, eave + 2, G - 1)
    for x in range(xs, 144):
        ey = eave_of(x)
        for y in range(ey + 2, G):
            a.put(x, y, B2 if (y - ey) % 5 == 2 else B4 if (y - ey) % 5 == 1 else B3)
        a.put(x, G - 2, G6)
        a.put(x, G - 1, OL)
    curb(a, 134, 143, G, rows=5)
    # escalator glazing along the slope
    for i in range(3):
        x, y = xs + 2 + i * 10, eave + 10 + i * 10
        a.box(x, y, x + 9, y + 6, OL, S9)
        a.rect(x + 1, y + 4, x + 8, y + 5, S10)
        a.put(x + 2, y + 1, WH)
    # fascia over the triple door
    a.rect(48, 58, 95, 62, WH)
    a.rect(48, 63, 95, 63, B4)
    a.rect(47, 58, 47, 74, OL)
    a.rect(96, 58, 96, 74, OL)
    for c in (3, 4, 5):
        door(a, c, G)
    roundel(a, 72, 60)
    posts(a, [1], eave + 2, G - 2)
    for cx in (18, 38):
        porthole(a, cx, 70)
    rear_door(a, 4, 4)
    outline(a)
    a.notes = ["9 x 6, triple glass door in columns 4-6 of 9 (3 warps)",
               "rear: doorway cut into the roof edge",
               "roof pitches down 45 degrees on the right, escalator windows"]
    return a


PAL2 = {GA, GB, GC, GD, EA, EB, EC}


def station_berm():
    """S3 'Berm': a 7x6 hall set into a grass bank: the bank covers the right two columns and
    falls to the ground, held back by a brick retaining wall. The bank tiles use General pal 2
    (the grass greens); the seam sits on a tile edge so no tile mixes palettes."""
    a = Art(7, 6)
    G, eave, xb = 96, 55, 80
    stripe_roof(a, 0, xb - 1, lambda x: 4, lambda x: eave)
    wall(a, 0, xb - 1, eave + 2, G - 1)
    posts(a, [1], eave + 2, G - 2)
    for x in (8, 26):
        window(a, x, 64)
    door(a, 3, G)
    roundel(a, 56, 60)
    # bank: convex fall from roof height at the seam to wall height at the right edge
    for x in range(xb, 112):
        t = (x - xb) / 31.0
        top = int(4 + 46 * t * t)
        for y in range(top, G):
            d = y - top
            c = GA if d < 2 else GB if d < 7 else GC
            if d >= 7 and (x * 7 + y * 3) % 13 == 0:
                c = GD
            a.put(x, y, c)
    # brick retaining wall at the bank's foot, continuing the hall's wall line
    for x in range(xb, 112):
        for y in range(G - 12, G):
            k = y - (G - 12)
            c = EA if k % 4 != 3 else EB
            if k % 4 != 3 and (x + (4 if (k // 4) % 2 else 0)) % 8 == 0:
                c = EB
            if k == 0:
                c = (222, 148, 115)
            a.put(x, y, c)
        a.put(x, G - 1, EC)
    # skylight in the bank
    for i, y in enumerate((20, 26, 32)):
        a.rect(86 + i, y, 101 - i, y + 1, EB)
        a.rect(86 + i, y + 2, 101 - i, y + 2, GD)
    outline(a, alt=(PAL2 | {(222, 148, 115)}, EC))
    a.rect(xb, 4, xb, G - 1, EC)
    rear_door(a, 3, 4)
    outline(a, alt=(PAL2 | {(222, 148, 115)}, EC))
    a.notes = ["7 x 6, door in column 4 of 7 (single glass door)",
               "rear: doorway cut into the roof edge",
               "right two columns buried under a grass bank + brick wall"]
    return a


# ============================================================================================
# GATEHOUSES (General primary only)
# ============================================================================================

def gate_red():
    """G1 'Route Gate': red shingle roof (pal 1), white boards, corner posts, two windows a side."""
    a = Art(7, 5)
    G, eave = 80, 41
    shingle_roof(a, 0, 111, 4, eave, (R11, R12, R13, R14), OL)
    wall(a, 0, 111, eave + 2, G - 1, face=B2, line=B3, hi=WH)
    posts(a, [1, 106], eave + 2, G - 2, face=B3, shade=B4)
    for x in (10, 30, 70, 90):
        window(a, x, 50)
    door(a, 3, G)
    rear_door(a, 3, 4)
    outline(a)
    a.notes = ["7 x 5, door in column 4 of 7", "General pal 1 only (red roof, white walls)",
               "front door + rear doorway"]
    return a


def gate_blue():
    """G2 'Booth': compact 5x4, Mart-blue roof (pal 4), yellow band, one window a side."""
    a = Art(5, 4)
    G, eave = 64, 29
    p = P4
    shingle_roof(a, 0, 79, 4, eave, (p["b0"], p["b2"], p["b4"], p["b6"]), p["OL"])
    wall(a, 0, 79, eave + 2, G - 1, face=p["L"], line=p["b0"], shade=p["GR"], base=p["b5"],
         edge=p["OL"], hi=p["W"])
    a.rect(1, eave + 2, 78, eave + 3, p["Y"])
    a.rect(1, eave + 4, 78, eave + 4, p["YD"])
    posts(a, [1, 74], eave + 5, G - 2, face=p["W"], shade=p["b0"], edge=p["OL"])
    for x in (8, 60):
        window(a, x, 40, frame=p["W"], glass=p["b1"], glass2=p["b2"], edge=p["OL"], mull=p["b0"])
    door(a, 2, G, frame=p["L"], edge=p["OL"], glass=p["b1"], glass2=p["b2"])
    rear_door(a, 2, 4, frame=p["L"], edge=p["OL"], dark=p["OL"], lintel=p["b0"])
    outline(a, edge=p["OL"])
    a.notes = ["5 x 4, door in column 3 of 5", "General pal 4 only (Mart blue + yellow band)",
               "front door + rear doorway, smallest"]
    return a


def gate_tan():
    """G3 'Checkpoint': 9x5, tan roof (pal 5) with a raised centre section over the door."""
    a = Art(9, 5)
    G, eave = 80, 41
    ramp = (T1, T2, T3, T4)
    shingle_roof(a, 0, 143, 10, eave, ramp, OL)
    shingle_roof(a, 48, 95, 2, eave + 5, ramp, OL)
    wall(a, 0, 143, eave + 2, G - 1, face=B2, line=B3, hi=WH)
    wall(a, 48, 95, eave + 7, G - 1, face=B2, line=B3, hi=WH)
    posts(a, [1, 138], eave + 2, G - 2, face=B3, shade=B4)
    posts(a, [46, 93], eave + 7, G - 2, face=B3, shade=B4)
    for x in (8, 28, 104, 124):
        window(a, x, 50)
    door(a, 4, G)
    rear_door(a, 4, 2)
    outline(a)
    a.notes = ["9 x 5, door in column 5 of 9", "General pal 5 only (tan roof, white walls)",
               "front door + rear doorway, raised centre bay"]
    return a


# ============================================================================================
# checks, scene, sheet
# ============================================================================================

def check(a, allowed):
    """Every 8x8 tile must fit one allowed palette (indices 1-15). Return (ok, palettes, unique)."""
    bad, used, uniq = [], set(), set()
    for ty in range(a.h // 8):
        for tx in range(a.w // 8):
            cols = set()
            t = []
            for y in range(8):
                row = []
                for x in range(8):
                    c = a.px[ty * 8 + y][tx * 8 + x]
                    row.append(c)
                    if c is not None:
                        cols.add(c)
                t.append(tuple(row))
            if not cols:
                continue
            fits = [p for p in allowed if cols <= set(PALS[p][1:])]
            if not fits:
                bad.append((tx, ty, cols - set(PALS[allowed[0]][1:])))
            else:
                used.add(fits[0])
            flips = [tuple(t), tuple(r[::-1] for r in t), tuple(t[::-1]), tuple(r[::-1] for r in t[::-1])]
            uniq.add(min(flips, key=lambda f: str(f)))
    return bad, used, len(uniq)


def scene(a, path_meta, margin=2, path_edges=None):
    """Building on grass with a path to its front and rear doors."""
    W, H = a.cols + margin * 2, a.rows + margin * 2
    img = Image.new("RGB", (W * 16, H * 16))
    door_cols = sorted({x // 16 for x in range(a.w) for y in range(a.h - 4, a.h)
                        if a.px[y][x] in (S9, OL, P4["b1"]) and (x % 16) == 8})
    for my in range(H):
        for mx in range(W):
            PAIR.render_meta(img, 1, mx * 16, my * 16)
    for c in a.door_cols:
        for my in list(range(0, margin)) + list(range(margin + a.rows, H)):
            PAIR.render_meta(img, path_meta, (margin + c) * 16, my * 16)
    px = img.load()
    for y in range(a.h):
        for x in range(a.w):
            c = a.px[y][x]
            if c is not None:
                px[margin * 16 + x, margin * 16 + y] = c
    return img


def label_font(size):
    for f in ("/System/Library/Fonts/Supplemental/Arial Bold.ttf", "/System/Library/Fonts/Helvetica.ttc"):
        if os.path.exists(f):
            return ImageFont.truetype(f, size)
    return ImageFont.load_default()


def gateway_ref():
    """The existing Tosa Port gateway, cut from the map, for scale."""
    import struct
    raw = open(os.path.join(ROOT, "data/layouts/TosaPort/map.bin"), "rb").read()
    B = struct.unpack("<%dH" % (len(raw) // 2), raw)
    img = Image.new("RGB", (11 * 16, 10 * 16))
    for my in range(10):
        for mx in range(11):
            PAIR.render_meta(img, B[my * 38 + mx + 6] & 0x3FF, mx * 16, my * 16)
    return img


def sheet(title, items, scale, path_meta, budget, ref=None):
    f1, f2, f3 = label_font(30), label_font(22), label_font(18)
    pad = 28
    tiles = []
    for name, a, allowed in items:
        bad, used, uniq = check(a, allowed)
        img = scene(a, path_meta)
        img = img.resize((img.width * scale, img.height * scale), Image.NEAREST)
        lines = a.notes + ["palettes: " + ", ".join(("General %d" if p < 6 else "Tosa %d") % p for p in sorted(used)),
                           "unique 8x8 tiles: %d  (budget ~%d)  metatiles: %d" % (uniq, budget, a.cols * a.rows)]
        if bad:
            lines.append("PALETTE CLASH in %d tiles" % len(bad))
            print(name, "clash", bad[:6])
        tiles.append((name, img, lines))
        print("%-28s tiles %3d  pals %s  clashes %d" % (name, uniq, sorted(used), len(bad)))
    if ref is not None:
        r = ref.resize((ref.width * scale, ref.height * scale), Image.NEAREST)
        tiles.insert(0, ("Reference: Tosa Port gateway (7 x 6)", r,
                         ["existing, for scale and palette", "door in the middle column",
                          "rear: 2 warps under the roof, no visible door"]))
    colw = max(t[1].width for t in tiles)
    rowh = max(t[1].height for t in tiles) + 30 * 6 + 20
    ncol = min(len(tiles), 4)
    nrow = (len(tiles) + ncol - 1) // ncol
    S = Image.new("RGB", (pad + ncol * (colw + pad), 80 + nrow * rowh), (244, 242, 236))
    d = ImageDraw.Draw(S)
    d.text((pad, 22), title, font=f1, fill=(30, 30, 40))
    for i, (name, img, lines) in enumerate(tiles):
        x = pad + (i % ncol) * (colw + pad)
        y = 80 + (i // ncol) * rowh
        d.text((x, y), name, font=f2, fill=(30, 30, 40))
        S.paste(img, (x, y + 34))
        ty = y + 40 + img.height
        for ln in lines:
            col = (180, 30, 30) if "CLASH" in ln else (70, 70, 80)
            d.text((x, ty), ln, font=f3, fill=col)
            ty += 26
    return S


def main():
    os.makedirs(OUT, exist_ok=True)
    st = [("S1  Terrace", station_terrace(), [1, 2]),
          ("S2  Ramp", station_ramp(), [1, 2]),
          ("S3  Berm", station_berm(), [1, 2])]
    st[0][1].door_cols = [4]
    st[1][1].door_cols = [3, 4, 5]
    st[2][1].door_cols = [3]
    sheet("Underground station  -  gTileset_TosaPort", st, 3, 528, 106, ref=gateway_ref()) \
        .save(os.path.join(OUT, "station.png"))
    gt = [("G1  Route Gate (red)", gate_red(), [1, 0, 5]),
          ("G2  Booth (blue)", gate_blue(), [4]),
          ("G3  Checkpoint (tan)", gate_tan(), [5, 1, 0])]
    gt[0][1].door_cols = [3]
    gt[1][1].door_cols = [2]
    gt[2][1].door_cols = [4]
    sheet("Route gatehouse  -  gTileset_General (any route)", gt, 3, 289, 57) \
        .save(os.path.join(OUT, "gatehouse.png"))


if __name__ == "__main__":
    main()
