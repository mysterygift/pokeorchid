"""Changu City Gym (Larry, Normal): the office-block kit every mockup is drawn with.

All of it is gTileset_ChanguTower as installed (the Changu Airport tower: Orchid's own office art), drawn from the metatiles in
data/tilesets/secondary/changu_tower by the piece names in dev_scripts/airport_ops_tileset/kit.json. Inside walls are the tower's
outside walls set back to back. New art is only: the lift's doors in four pass colours, the passes, and what art.py lists.
"""
import json
import os
import sys

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
sys.path.insert(0, os.path.join(ROOT, "dev_scripts", "rail_tileset"))
import tsio  # noqa: E402

PICS = os.path.join(ROOT, "graphics", "object_events", "pics", "people")
TOWER = tsio.Pair("primary/general", "secondary/changu_tower")
PIECES = {n: [[int(c, 16) for c in r.split()] for r in rows]
          for n, rows in json.load(open(os.path.join(ROOT, "dev_scripts/airport_ops_tileset/kit.json")))["tower"].items()}


def piece(n):
    return PIECES[n]


def size(n):
    return len(PIECES[n][0]), len(PIECES[n])


ONE = {n: PIECES[n][0][0] for n in ("carpet", "carpet, shade", "lino", "lino, shade", "tower edge l", "tower edge r",
                                     "tower edge b", "tower edge bl", "tower edge br", "tower edge void")}
CAP, BASE = PIECES["hall wall"][0][0], PIECES["hall wall"][1][0]
TL, TR = [r[0] for r in PIECES["tower edge tl"]], [r[0] for r in PIECES["tower edge tr"]]


# ------------------------------------------------------------------ the wall colours (owner, 2026-12-15: no teal stripe, "like the
# beige of a gym roof"). The stripe takes the two tans of the Gym roof in gTileset_General; it is two slots of palette 9
# and nothing else on these floors but the compass, the badge and the window trim uses them, so that part costs no tiles.
TEAL = {(72, 184, 176): (213, 180, 106), (40, 120, 128): (205, 156, 82)}
CREAM = {(232, 240, 248): (248, 240, 216), (200, 208, 224): (232, 216, 176), (160, 168, 192): (205, 180, 139)}
SKIN = "cream"                                         # "stripe": the stripe alone; "cream": the panels warmed to match; None: teal


def _plain_wall():
    im = Image.new("RGB", (16, 32))
    TOWER.render_meta(im, CAP & 0x3FF, 0, 0)
    TOWER.render_meta(im, BASE & 0x3FF, 0, 16)
    return im.load()


PLAIN_WALL = _plain_wall()


def skin(im, x, y, face, how, frame=None):
    """recolour one drawn cell: the stripe everywhere, and the panel wherever the bare wall shows"""
    px = im.load()
    for j in range(y * 16, y * 16 + 16):
        for i in range(x * 16, x * 16 + 16):
            c = px[i, j]
            if c in TEAL:
                px[i, j] = TEAL[c]
            elif how == "cream" and face:
                row = j - y * 16 + (16 if face == 1 else 0)
                if frame and (frame == "m" or (i % 16 > 10 if frame == "l" else i % 16 < 6)):
                    continue                           # the lift's own frame stays metal
                if 9 <= row <= 22 and c == PLAIN_WALL[i % 16, row]:
                    px[i, j] = CREAM.get(c, c)


class Floor:
    """rects: the floor cells (inclusive). Walls are worked out; `put` adds furniture by its kit name.
    `over` holds new art: (RGBA image, px, py, drawn over people)"""

    def __init__(self, w, h, rects, ground="carpet", name=""):
        self.w, self.h, self.ground, self.name = w, h, ground, name
        self.cells = {(x, y) for x0, y0, x1, y1 in rects for y in range(y0, y1 + 1) for x in range(x0, x1 + 1)}
        self.solid = {(x, y) for y in range(h) for x in range(w)} - self.cells
        self.m = [[(self._floor if (x, y) in self.cells else self._wall)(x, y) & 0x3FF for x in range(w)] for y in range(h)]
        self.doors, self.over, self.frames = [], [], {}
        self.faces = {(x, y): self.face(x, y) for x in range(w) for y in range(h) if self.face(x, y)}

    def face(self, x, y):
        if (x, y) in self.cells:
            return 0
        return 1 if (x, y + 1) in self.cells else 2 if (x, y + 2) in self.cells else 0

    def _floor(self, x, y):
        return ONE[self.ground + (", shade" if self.face(x, y - 1) == 1 else "")]

    def _wall(self, x, y):
        f = self.face(x, y)
        if f:
            return CAP if f == 2 else BASE
        c = self.cells
        for d, corner, edge, low in ((-1, TR, "tower edge r", "tower edge br"), (1, TL, "tower edge l", "tower edge bl")):
            nf = self.face(x + d, y)
            if (x + d, y) in c:
                return ONE[edge]
            if nf:
                return corner[0] if nf == 2 else corner[1]
            if (x + d, y - 1) in c and (x, y - 1) not in c:
                return ONE[low]
        return ONE["tower edge b"] if (x, y - 1) in c else ONE["tower edge void"]

    def put(self, name, x, y, reps=1):
        if name in ("lift, shut", "lift, open"):
            self.frames.update({(x + i, y + j): "lmr"[i] for i in range(3) for j in (0, 1)})
        for n in range(reps):
            for j, row in enumerate(PIECES[name]):
                for i, v in enumerate(row):
                    X = x + n * len(row) + i
                    self.m[y + j][X] = v & 0x3FF
                    (self.solid.add if v >> 10 & 3 else self.solid.discard)((X, y + j))
        return self

    def things(self, text):
        """rooms.py's short form: 'name x,y; name x,y'"""
        for t in text.replace("\n", ";").split(";"):
            if t.strip():
                name, at = t.strip().rsplit(" ", 1)
                self.put(name, *map(int, at.split(",")))
        return self

    def door(self, x, y, colour):
        """a pass door in a two-deep inside wall: the lift's frame, x..x+2 by y..y+1, the way through is the middle column"""
        self.put("lift, shut", x, y)
        for j in (0, 1):
            self.cells.add((x + 1, y + j))
            self.solid.discard((x + 1, y + j))
        self.doors.append((x, y, colour))

    def shut(self, worn):
        return {(x + 1, y + j) for x, y, c in self.doors for j in (0, 1) if c != worn}

    def walkable(self, p, shut=()):
        return p in self.cells and p not in self.solid and p not in shut


# ------------------------------------------------------------------ new art
PASSES = {                                             # light, mid, dark
    "blue": ((164, 213, 255), (90, 156, 230), (57, 98, 172)),
    "yellow": ((255, 238, 148), (246, 197, 65), (189, 131, 32)),
    "red": ((255, 172, 156), (222, 90, 74), (156, 49, 57)),
    "green": ((180, 238, 172), (90, 189, 106), (41, 123, 74)),
    "white": ((255, 255, 255), (213, 213, 230), (148, 148, 180)),
    "gold": ((255, 246, 197), (230, 189, 98), (148, 98, 41)),
}


def door_art(colour, is_open):
    """the lift's frame with the pass colour on its leaves and all five lamps. Open: the leaves are gone, the floor shows"""
    im = Image.new("RGB", (48, 32))
    for j, row in enumerate(PIECES["lift, shut"]):
        for i, v in enumerate(row):
            TOWER.render_meta(im, v & 0x3FF, i * 16, j * 16)
    light, mid, dark = PASSES[colour]
    px = im.load()
    for y in range(32):
        for x in range(48):
            r, g, b = px[x, y]
            lum = (r + g + b) / 3
            if 18 <= x <= 29 and 14 <= y <= 29 and lum > 110:          # the leaves
                px[x, y] = light if lum > 205 else mid if lum > 175 else dark
            elif 14 <= x <= 33 and 6 <= y <= 10 and (r > b + 40 or 80 < lum < 150):
                px[x, y] = mid                                          # lamps
    if is_open:
        fl = Image.new("RGB", (16, 16))
        TOWER.render_meta(fl, PIECES["carpet"][0][0] & 0x3FF, 0, 0)
        for y in range(13, 32):
            for x in range(17, 31):
                px[x, y] = fl.getpixel((x % 16, y % 16))
        for y in range(13, 32):                                         # the leaves' edges, slid into the frame
            px[17, y] = px[30, y] = mid
        for x in range(17, 31):
            px[x, 13] = px[x, 14] = (57, 82, 106)
    return im


def badge(colour):
    """a pass lying on the desk in its tray, 17x10: it covers the desk's own papers"""
    ink, white, grey = (65, 65, 98), (248, 248, 255), (160, 168, 192)
    light, mid, dark = PASSES[colour]
    rows = ["kkkkkkkkkkkkkkkkk", "kmmmmmmmmmmmmmmmk", "kmlmmmmmkkmmmmmdk", "kmmmmmmmmmmmmmddk", "kwwwwwwwwwwwwwwwk", "kwgggwwgggggggwwk",
            "kwgggwwwwwwwwwwwk", "kwgggwwggggggwwwk", "kwwwwwwwwwwwwwwwk", "kkkkkkkkkkkkkkkkk"]
    c = {"d": dark, "k": ink, "m": mid, "w": white, "g": grey, "l": light}
    im = Image.new("RGBA", (17, 10), (0, 0, 0, 0))
    for y, r in enumerate(rows):
        for x, k in enumerate(r):
            im.putpixel((x, y), c[k] + (255,))
    return im


def post(left=False, right=False):
    """the end of an inside wall beside an open way through: the left half of the tower's right corner and the right half of its
    left one. On a side that is open (left, right) its outline runs up to the top, with the lit edge just inside"""
    im = Image.new("RGBA", (16, 32))
    for j in (0, 1):
        a, b = Image.new("RGB", (16, 16)), Image.new("RGB", (16, 16))
        TOWER.render_meta(a, TR[j] & 0x3FF, 0, 0)
        TOWER.render_meta(b, TL[j] & 0x3FF, 0, 0)
        im.paste(a.crop((0, 0, 8, 16)), (0, j * 16))
        im.paste(b.crop((8, 0, 16, 16)), (8, j * 16))
    for x, go in ((0, left), (15, right)):
        for y in range(32 if go else 0):
            im.putpixel((x, y), (64, 72, 104, 255))
    for y in range(1, 32 if left else 0):
        im.putpixel((1, y), (160, 168, 192, 255))
    return im


# ------------------------------------------------------------------ people
def person(img, sprite, x, y, face):
    im = Image.open(os.path.join(PICS, sprite + ".png"))
    k = {"down": 0, "up": 1, "left": 2, "right": 2}[face]
    f = im.crop((k * 16, 0, k * 16 + 16, 32))
    mask = Image.frombytes("L", f.size, bytes(255 if v else 0 for v in f.tobytes()))
    f = f.convert("RGB")
    if face == "right":
        f, mask = f.transpose(0), mask.transpose(0)
    img.paste(f, (int(x * 16), int(y * 16) - 16), mask)


def _shade(im, fl):
    """the wall's shade runs on behind things that stand on the first row of floor (a few extra metatiles, no new tiles)"""
    a, b = Image.new("RGB", (16, 16)), Image.new("RGB", (16, 16))
    TOWER.render_meta(a, ONE[fl.ground] & 0x3FF, 0, 0)
    TOWER.render_meta(b, ONE[fl.ground + ", shade"] & 0x3FF, 0, 0)
    px, a, b = im.load(), a.load(), b.load()
    for (x, y), f in fl.faces.items():
        if f == 1 and y + 1 < fl.h:
            for j in range(16):
                for i in range(16):
                    p = x * 16 + i, (y + 1) * 16 + j
                    if px[p] == a[i, j] != b[i, j]:
                        px[p] = b[i, j]


def render(fl, folk=(), worn=None, how=None):
    how = how or SKIN
    im = Image.new("RGB", (fl.w * 16, fl.h * 16))
    for y, r in enumerate(fl.m):
        for x, m in enumerate(r):
            TOWER.render_meta(im, m, x * 16, y * 16)
    for x, y, c in fl.doors:
        im.paste(door_art(c, c in worn if isinstance(worn, (set, frozenset)) else c == worn), (x * 16, y * 16))
        for j in (0, 1):                               # the doorway counts as floor: say it is wall
            for i in (0, 2):
                fl.faces[x + i, y + j] = 2 - j
    _shade(im, fl)
    if how:
        for y in range(fl.h):
            for x in range(fl.w):
                skin(im, x, y, fl.faces.get((x, y), 0), how, fl.frames.get((x, y)))
        if getattr(fl, "window_room", False):          # the same warm wall round the windows, stripe included
            px = im.load()
            for y in range(im.height):
                for x in range(im.width):
                    if px[x, y] == (8, 96, 128):
                        px[x, y] = (205, 156, 82)
                    elif 10 <= y <= 39 and 64 <= x < 256 and not (171 <= x < 198 and y >= 19):
                        px[x, y] = CREAM.get(px[x, y], px[x, y]) if px[x, y] != (160, 168, 192) else px[x, y]
    im = im.convert("RGBA")
    for a, px, py, front in fl.over:
        if not front:
            im.alpha_composite(a, (px, py))
    for f in sorted(folk, key=lambda f: f[2]):
        person(im, *f[:4])
    for a, px, py, front in fl.over:
        if front:
            im.alpha_composite(a, (px, py))
    return im.convert("RGB")


def budget(floors, how="cream"):
    """what a set of the Gym's own would hold: the tower's entries as they are, plus the wall entries that turn cream and need
    new colours. Returns tiles (flips merged), palettes, entries over 15 colours, metatiles."""
    def form(t):
        return min(tuple(map(tuple, f)) for f in (t, [r[::-1] for r in t], t[::-1], [r[::-1] for r in t[::-1]]))
    tiles, pals, warm, metas = set(), set(), {}, set()
    for fl in floors:
        for y, row in enumerate(fl.m):
            for x, m in enumerate(row):
                face, e8 = fl.faces.get((x, y), 0), TOWER.meta(m)
                metas.add((m, face if how == "cream" else 0))
                for k, e in enumerate(e8):
                    t = TOWER.tile(e & 0x3FF)
                    if not any(any(r) for r in t):
                        continue
                    pal, changed, rgb = TOWER.pal(e >> 12), False, []
                    for j in range(8):
                        for i in range(8):
                            v = t[7 - j if e >> 11 & 1 else j][7 - i if e >> 10 & 1 else i]
                            c = pal[v] if v else None
                            X, Y = k % 2 * 8 + i, k % 4 // 2 * 8 + j + (16 if face == 1 else 0)
                            fr = fl.frames.get((x, y))
                            free = not fr or (fr == "l" and X <= 10) or (fr == "r" and X >= 6)
                            if c in CREAM and face and free and 9 <= Y <= 22 and c == PLAIN_WALL[X, Y]:
                                c, changed = CREAM[c], True
                            rgb.append(c)
                    if changed:
                        warm[tuple(rgb)] = {c for c in rgb if c}
                    else:
                        tiles.add(form(t))
                        pals.add(e >> 12)
    for x in ("blue", "yellow", "red", "green") if any(f.doors for f in floors) else ():
        for op in (False, True):
            im = door_art(x, op)
            for ty in range(0, 32, 8):
                for tx in range(16, 32, 8):
                    q = tuple(im.getpixel((tx + i, ty + j)) for j in range(8) for i in range(8))
                    warm[q] = set(q)
    groups = []
    for c in sorted(warm.values(), key=len, reverse=True):
        g = max((g for g in groups if len(g | c) <= 15), key=lambda g: len(g & c), default=None)
        if g is None:
            groups.append(set(c))
        else:
            g |= c
    return len(tiles) + len(warm), len(pals) + len(groups), sum(len(c) > 15 for c in warm.values()), len(metas)
