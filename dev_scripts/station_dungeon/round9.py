#!/usr/bin/env python3
"""
Underground station dungeon tiles: round 9: wall grates the sewer water runs into.

The grate is a wall cell (solid). Wherever water shows through the bars, that 8x8 quadrant's
bottom layer is the channel's own animated water tile, the same one the surfable water uses, and
the bars, frame and culvert dark sit in the top layer (concrete palette). So the grate animates in
step with the channel and needs no new animation.  Water quadrants keep the water metatile's tile
order (a b / b a), so the water lines up with the channel cell below.

  A: drain inlet, 1x1 in the lower wall: square cast frame, two bars, fed by a 1-wide channel
     (water_we);
  B: arched outfall, 2x2 (both wall rows): low concrete arch, five bars and a cross bar,
     fed by a 2-wide channel (water_w + water_e).

art grids: a colour, or None where the water shows (bottom-layer water quadrants only).

usage: .venv/bin/python dev_scripts/station_dungeon/round9.py
writes mockups/round9.png (still, 5x) and mockups/round9_anim.gif (all 8 water frames, 3x)
"""
import os
import sys

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
sys.path.insert(0, HERE)
import round1 as d1  # noqa: E402
import round2 as r2  # noqa: E402  (sets the final concrete palette)
from round1 import C1, C2, C3, C4, C5, C6, C7, RU, WD, WS  # noqa: E402

WATER_ORDER = (0, 1, 1, 0)           # General 0x170: tiles 454 455 / 455 454


# ------------------------------------------------------------------------------- water frames
_FR = None


def water_frames():
    """The 8 animation frames as 16x16 RGB cells, in the murky-water palette."""
    global _FR
    if _FR is None:
        import install
        wpal, _ = install.water_palette()
        _FR = []
        for i in range(8):
            im = Image.open(os.path.join(ROOT, "data", "tilesets", "primary", "general", "anim", "water",
                                         "%d.png" % i))
            px = im.load()
            tl = [[[wpal[px[(t % 2) * 8 + x, (t // 2) * 8 + y] & 15] for x in range(8)] for y in range(8)]
                  for t in (22, 23)]
            cell = [[None] * 16 for _ in range(16)]
            for q, k in enumerate(WATER_ORDER):
                for y in range(8):
                    for x in range(8):
                        cell[(q >> 1) * 8 + y][(q & 1) * 8 + x] = tl[k][y][x]
            _FR.append(cell)
    return _FR


# ------------------------------------------------------------------------------- the grates
def lower(led=False):
    t = d1.face(1, False, False, "A", 0)
    if led:
        d1.led_face(t, 1)
    return t


def grate_a():
    """1x1 drain inlet in the lower wall.  Frame x 1-14 / y 2-15, opening x 3-12 / y 4-15,
    water from y 10 (the lower quadrants' water shows from y 8 under the culvert dark)."""
    t = lower()
    for y in range(2, 16):                          # cast frame, 2 px, lit top-left
        for x in range(1, 15):
            if y == 2:
                v = C7 if x < 14 else C5
            elif y == 3:
                v = C5 if x < 14 else C3
            elif x == 1:
                v = C6
            elif x == 2:
                v = C4
            elif x == 13:
                v = C4
            elif x == 14:
                v = C3
            else:
                continue
            t[y][x] = v
    for x in range(3, 13):                          # the opening
        t[4][x] = C2                                # shadow under the lintel
        for y in range(5, 10):
            t[y][x] = C1                            # culvert dark
        for y in range(10, 16):
            t[y][x] = None                          # water
    for bx in (5, 9):                               # two round bars, lit left
        for y in range(4, 16):
            t[y][bx] = C5
            t[y][bx + 1] = C3
    for x in range(3, 13):                          # cross bar
        t[7][x] = C6 if x in (5, 9) else C4
        if t[8][x] == C1:
            t[8][x] = C2
    for y, x, v in ((14, 2, WD), (15, 2, WD), (15, 13, WD), (8, 9, RU), (9, 9, RU), (4, 6, RU)):
        t[y][x] = v                                 # wet stain at the waterline, rust on the bars
    return t


def grate_b():
    """2x2 arched outfall across both wall rows (32 x 32): a low elliptical arch whose base opening
    (x 4-27) sits on the 2-wide channel.  Water from Y 24 (the lower row's bottom quadrants)."""
    up = d1.face(0, False, False, "A", 0)
    up2 = d1.face(0, False, False, "A", 1)
    lo, lo2 = lower(), lower()
    a = [up[y] + up2[y] for y in range(16)] + [lo[y] + lo2[y] for y in range(16)]
    cx, sy = 15.5, 18                               # centre x, spring line

    def inside(x, y, rx, ry):
        if y >= sy:
            return abs(x - cx) <= rx
        return ((x - cx) / rx) ** 2 + ((y - sy) / ry) ** 2 <= 1
    IN, MID, OUT = (11.5, 9.5), (12.5, 10.5), (14.5, 12.5)   # opening, inner ring edge, outer
    for y in range(4, 32):
        for x in range(32):
            if inside(x, y, *IN):
                a[y][x] = None if y >= 24 else C2 if y == 23 else C1
            elif inside(x, y, *OUT):                # arch ring, lit from the top-left
                lit = (x - cx) < 0 if y >= sy else (x - cx) / 14 + (y - sy) / 12 < 0.15
                if inside(x, y, *MID):              # inner edge (the soffit)
                    v = C4 if lit else C2
                elif not inside(x, y, OUT[0] - 1, OUT[1] - 1):
                    v = C7 if lit else C3           # outer edge
                else:
                    v = C6 if lit else C4
                a[y][x] = v
    for y in range(4, 32):                          # five bars, lit left
        for bx in (7, 11, 15, 19, 23):              # symmetric: the middle bar on the centre
            if inside(bx, y, *IN) and inside(bx + 1, y, *IN):
                a[y][bx] = C5
                a[y][bx + 1] = C3
    for x in range(32):                             # cross bar on the spring line
        if inside(x, sy, *IN):
            a[sy][x] = C6 if a[sy][x] == C5 else C4
            if a[sy + 1][x] == C1:
                a[sy + 1][x] = C2
    for y, x, v in ((28, 3, WD), (29, 3, WD), (29, 2, WD), (30, 28, WD), (31, 28, WD)):
        if a[y][x] is not None and a[y][x] != C1:
            a[y][x] = v                             # wet stains at the waterline (no rust: owner)
    return a


# ------------------------------------------------------------------------------- the scene
def scene(kind, frame=0):
    """9 x 7: void, two wall rows along the top, the channel running south from the grate."""
    cols, rows = 9, 7
    water = water_frames()[frame]
    ch = {2} if kind == "A" else {5, 6}             # channel columns
    isw = lambda x, y: not (0 <= x < cols) or y < 3  # noqa: E731
    isp = lambda x, y: x in ch and 3 <= y < rows + 1  # noqa: E731
    cells, tags = {}, {}
    for y in range(rows):
        for x in range(cols):
            if isw(x, y):
                if y == 2:
                    t = lower(led=x % 3 == 0)
                elif y == 1:
                    t = d1.face(0, False, False, "A", x)
                else:
                    t = r2.void(False, False, False)
                tag = {2}
            elif isp(x, y):
                t = [row[:] for row in water]
                d1.pool_lip(t, False, not isp(x - 1, y), not isp(x + 1, y), False)
                tag = {7}
            else:
                t = d1.floor(x, y, "A")
                tag = {2}
            cells[(x, y)], tags[(x, y)] = t, tag
    if kind == "A":
        g = {(2, 2): grate_a()}
    else:
        b = grate_b()
        g = {(5 + cx, 1 + cy): [row[cx * 16:cx * 16 + 16] for row in b[cy * 16:cy * 16 + 16]]
             for cx in (0, 1) for cy in (0, 1)}
    grates = {}
    for (x, y), art in g.items():
        grates[(x, y)] = art
        cells[(x, y)] = [[water[yy][xx] if art[yy][xx] is None else art[yy][xx] for xx in range(16)]
                         for yy in range(16)]
        tags[(x, y)] = {4}
    img = Image.new("RGB", (cols * 16, rows * 16))
    px = img.load()
    for (x, y), t in cells.items():
        for yy in range(16):
            for xx in range(16):
                px[x * 16 + xx, y * 16 + yy] = t[yy][xx]
    d1.m4.blit(img, d1.m4.PLAYER, (4 if kind == "A" else 2) * 16, 4 * 16 - 16)
    return img, cells, tags, grates


def grate_stats(grates):
    """Layer check and tile count for the grate cells alone."""
    conc = set(d1.CONCRETE)
    tiles, bad, water_q = set(), 0, 0

    def canon(q):
        f = [q, tuple(r[::-1] for r in q), q[::-1], tuple(r[::-1] for r in q[::-1])]
        return min(f, key=str)
    for art in grates.values():
        for qy in (0, 8):
            for qx in (0, 8):
                q = tuple(tuple(art[qy + y][qx:qx + 8]) for y in range(8))
                vals = [v for r in q for v in r]
                if any(v is not None and v not in conc for v in vals):
                    bad += 1
                if None in vals:
                    water_q += 1
                    if any(v is not None for v in vals):
                        tiles.add(canon(q))
                else:
                    tiles.add(canon(q))
    return len(tiles), water_q, bad


def main():
    panels, frames = [], {"A": [], "B": []}
    desc = {"A": ["drain inlet, 1x1 in the lower wall, fed by a 1-wide channel (water_we)",
                  "square cast frame, two round bars and a cross bar, wet stain at the waterline"],
            "B": ["arched outfall, 2x2 across both wall rows, fed by a 2-wide channel (water_w + water_e)",
                  "concrete arch ring, five bars on the spring-line cross bar, no rust"]}
    for kind in ("A", "B"):
        img, cells, tags, grates = scene(kind)
        n, wq, bad = grate_stats(grates)
        print(kind, "tiles", n, "water quadrants", wq, "clashes", bad)
        panels.append(("Option %s" % kind, img, desc[kind] + [
            "%d new 8x8 tiles; %d quadrants show the animated water; palette clashes: %d" % (n, wq, bad),
            "wall cell: solid, MB_NORMAL"]))
        for f in range(8):
            frames[kind].append(scene(kind, f)[0])
    d1.sheet("Round 9: wall grates the sewer water runs into (5x)", panels, 2, 5) \
        .save(os.path.join(d1.OUT, "round9.png"))
    gap = 8
    w, h = frames["A"][0].size
    gif = []
    for f in range(8):
        im = Image.new("RGB", (w * 2 + gap, h), (244, 242, 236))
        im.paste(frames["A"][f], (0, 0))
        im.paste(frames["B"][f], (w + gap, 0))
        gif.append(im.resize((im.width * 3, im.height * 3), Image.NEAREST))
    gif[0].save(os.path.join(d1.OUT, "round9_anim.gif"), save_all=True, append_images=gif[1:],
                duration=267, loop=0)          # 16 frames at 60 fps per water frame, as in game


if __name__ == "__main__":
    main()
