#!/usr/bin/env python3
"""
Underground station dungeon tiles: round 2.

Picks from round 1: option A throughout (poured concrete panels, slab floor, lattice drain,
FRLG-style stair flight, amber skirting LEDs, sewer-green water), with option B's dripping pipe.

Changes asked for:
  * the void beyond the walls is plain black, as in the current tileset: interior void cells
    reuse UrbanPlatform's own black metatile 0x200; only void cells that touch the floor get a
    thin concrete rim (top edge of the wall);
  * graffiti is faded and Pokemon-themed: a Koffing, the Poison type symbol, a Team Aqua mark
    (foreshadowing) and a line of made-up Pokemon-style signage script.  Paint is in low-contrast
    faded colours with worn-off patches showing the concrete through.

Palette 2 ("concrete") after the round-1 choices: the darkest grey becomes true black (void rims,
drain holes), and the freed moss/magenta/cyan slots become faded purple (2) and faded blue.

usage: .venv/bin/python dev_scripts/station_dungeon/round2.py
writes dev_scripts/station_dungeon/mockups/round2.png and round2_graffiti.png
"""
import os
import sys

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import round1 as d1  # noqa: E402
from round1 import H, blank, put, C2, C3, C4, C5, C6, C7, WD, WS, RU, LA, LW  # noqa: E402

BLACK = (0, 0, 0)
FP1, FP2, FB = (164, 146, 172), (134, 118, 150), (118, 142, 170)   # faded purple, deeper, faded aqua
CONCRETE = [BLACK, C2, C3, C4, C5, C6, C7, WD, WS, FP1, RU, FP2, FB, LA, LW]
assert len(set(CONCRETE)) == 15
d1.C1 = BLACK                                     # drain holes etc. now use the true black
d1.CONCRETE = CONCRETE


# ------------------------------------------------------------------ void
def void(n, w, e):
    """Black void; where it touches the floor, a thin concrete rim marks the wall's top edge."""
    t = blank(BLACK)
    if n:
        for x in range(16):
            t[0][x] = C5
            t[1][x] = C3
    if w:
        for y in range(16):
            t[y][0] = C5
            t[y][1] = C3
    if e:
        for y in range(16):
            t[y][15] = C3
            t[y][14] = C2
    if n and e:
        t[0][15] = C4
    return t


# ------------------------------------------------------------------ graffiti
def faded(t, art, seed, wear=0.28):
    """Paint `art` (16x16, None = no paint) onto t, with worn-off pixels left as concrete."""
    for y in range(16):
        for x in range(16):
            v = art[y][x]
            if v is None:
                continue
            if (H(x, y, seed) % 1000) / 1000 < wear:
                continue
            t[y][x] = v
    return t


def disc(cx, cy, r):
    return {(x, y) for y in range(16) for x in range(16) if (x - cx) ** 2 + (y - cy) ** 2 <= r * r}


def koffing():
    a = blank()
    body = disc(8, 9, 6.2)
    for (x, y) in body:
        a[y][x] = FP2 if (x - 8) + (y - 9) > 5 else FP1          # shaded lower right
    for (x, y) in ((4, 6), (12, 7), (5, 12), (11, 13)):          # craters
        a[y][x] = FP2
    for (x, y) in ((6, 7), (7, 7), (10, 7), (11, 7)):            # eyes
        a[y][x] = C7
    a[8][7] = FP2
    a[8][10] = FP2
    for x in range(6, 12):                                        # toothy grin
        a[10][x] = C7
        a[11][x] = C7 if x % 2 else FP2
    for i in range(3):                                            # crossbones mark
        a[13 + i][7 + i] = C6 if 13 + i < 16 else None
        a[13 + i][9 - i] = C6 if 13 + i < 16 else None
    for (x, y) in ((1, 3), (2, 2), (14, 3), (15, 4), (13, 2)):    # gas puffs
        a[y][x] = C6
    return a


def poison_symbol():
    a = blank()
    for (x, y) in disc(8, 9, 6.2):
        a[y][x] = FP2
    for (x, y) in disc(8, 9, 4.8):
        a[y][x] = FP1
    for (x, y) in disc(8, 10, 2.8) | {(8, 5), (8, 6), (7, 6), (9, 6), (7, 7), (9, 7)}:
        a[y][x] = C7                                              # the drop
    a[10][7] = FP2
    a[10][9] = FP2                                                # skull eyes in the drop
    a[12][8] = FP2
    return a


def aqua_mark():
    a = blank()
    for y in range(3, 15):                                        # rounded shield
        half = min(6, 2 + (y - 3)) if y < 9 else 6 - max(0, y - 11) * 2
        for x in range(8 - half, 8 + half):
            a[y][x] = FB
    for i in range(6):                                            # the "A" peak
        a[11 - i][5 + i // 2] = C7
        a[11 - i][10 - i // 2] = C7
    for x in range(6, 10):
        a[9][x] = C7
    for x, y in ((4, 13), (5, 12), (6, 12), (7, 13), (8, 13), (9, 12), (10, 12), (11, 13)):
        if a[y][x] is not None:
            a[y][x] = C6                                          # wave under it
    return a


# made-up signage script: angular glyphs in the spirit of the newer games' in-world lettering
GLYPHS = [
    ["111", "1..", "11.", "..1", "11."], ["1.1", "1.1", "111", "..1", "..1"],
    ["111", "..1", ".1.", "1..", "1.1"], ["11.", "1.1", "111", "1..", "1.."],
    [".1.", "1.1", "1.1", ".11", "..1"], ["1..", "11.", "1.1", "1.1", "111"],
]


def script_line(pair_x, word=(0, 3, 1, 5, 2)):
    """2 cells wide; returns this cell's half."""
    c = [[None] * 32 for _ in range(16)]
    x = 2
    for gi in word:
        g = GLYPHS[gi]
        for gy, line in enumerate(g):
            for gx, ch in enumerate(line):
                if ch == "1":
                    c[5 + gy][x + gx] = C7
        c[11][x] = C6                                             # baseline ticks under each glyph
        c[11][x + 2] = C6
        x += 6
    for xx in range(1, 31):                                       # underline swoosh
        if xx % 5:
            c[13][xx] = FP1
    return [row[pair_x * 16:pair_x * 16 + 16] for row in c]


GRAFFITI = {"koffing": koffing, "poison": poison_symbol, "aqua": aqua_mark}


# ------------------------------------------------------------------ the room
STAIR_FOOT = set()                                # floor cells a stair block stands on


def place_stairs(cells, tags):
    """Round 2 stairs: the flight drawn into the back wall's face cells."""
    for cx in range(3):
        for r in range(2):
            st = d1.stairs_up((cx, r))
            base = cells[(12 + cx, 2 + r)]
            for yy in range(16):
                for xx in range(16):
                    if st[yy][xx] is not None:
                        base[yy][xx] = st[yy][xx]
            tags[(12 + cx, 2 + r)].add(5)


def room():
    rows, cols = len(d1.LAYOUT), len(d1.LAYOUT[0])
    L = d1.LAYOUT
    isw = lambda x, y: not (0 <= x < cols and 0 <= y < rows) or L[y][x] == "W"  # noqa: E731
    isp = lambda x, y: 0 <= x < cols and 0 <= y < rows and L[y][x] == "~"  # noqa: E731
    cells, tags = {}, {}
    for y in range(rows):
        for x in range(cols):
            if isw(x, y):
                if not isw(x, y + 1):
                    t = d1.face(1, not isw(x - 1, y), not isw(x + 1, y), "A", x)
                elif not isw(x, y + 2):
                    t = d1.face(0, not isw(x - 1, y), not isw(x + 1, y), "A", x)
                else:
                    t = void(not isw(x, y - 1), not isw(x - 1, y), not isw(x + 1, y))
                tag = 2
            elif isp(x, y):
                t = d1.water_cell("A", x, y)
                d1.pool_lip(t, not isp(x, y - 1), not isp(x - 1, y), not isp(x + 1, y), not isp(x, y + 1))
                tag = 7
            else:
                t, tag = d1.floor(x, y, "A"), 2
            cells[(x, y)], tags[(x, y)] = t, {tag}
    for (x, r) in ((5, 2), (5, 3), (14, 9), (14, 10)):
        d1.face_damage(cells[(x, r)], r - (2 if r < 4 else 9), "A")
    # 1. B's dripping pipe on the A wall, a rippling puddle where it lands, A puddles elsewhere
    for r in (2, 3):
        d1.drip_face(cells[(2, r)], r - 2, "B")
        tags[(2, r)].add(1)
    d1.puddle(cells[(2, 4)], [(8, 6, 5, 3)], "B")
    tags[(2, 4)].add(1)
    for x in (5, 6):
        d1.puddle(cells[(x, 6)], [(16, 8, 9, 4)], "A", ox=(x - 5) * 16)
        tags[(x, 6)].add(1)
    d1.puddle(cells[(11, 6)], [(7, 9, 5, 3), (12, 4, 2, 2)], "A")
    tags[(11, 6)].add(1)
    # 3. faded graffiti
    spots = [((9, 2), "koffing", 1), ((10, 3), "poison", 2), ((15, 2), "aqua", 3), ((12, 9), "koffing", 4)]
    for (xy, kind, seed) in spots:
        faded(cells[xy], GRAFFITI[kind](), seed)
        tags[xy].add(3)
    for i, x in enumerate((6, 7)):
        faded(cells[(x, 3)], script_line(i), 10 + i, wear=0.22)
        tags[(x, 3)].add(3)
    # 4, 5, 6 as option A
    for g in ((4, 8), (13, 11)):
        d1.grate(cells[g], "A")
        tags[g].add(4)
    place_stairs(cells, tags)
    for (x, y), t in cells.items():
        if isw(x, y) and not isw(x, y + 1) and 5 not in tags[(x, y)] and (x, y + 1) not in STAIR_FOOT:
            d1.led_face(t, 1)
            tags[(x, y)].add(6)
    img = Image.new("RGB", (cols * 16, rows * 16))
    px = img.load()
    for (x, y), t in cells.items():
        for yy in range(16):
            for xx in range(16):
                if t[yy][xx] is not None:
                    px[x * 16 + xx, y * 16 + yy] = t[yy][xx]
    d1.m4.blit(img, d1.m4.PLAYER, 6 * 16, 7 * 16)
    d1.m4.blit(img, d1.m4.PLAYER, 3 * 16, 9 * 16 - 8)
    return img, cells, tags


def main():
    img, cells, tags = room()
    # the plain black void cell is UrbanPlatform's existing 0x200: not a new tile
    void_q = tuple(tuple([BLACK] * 8) for _ in range(8))
    stats, clashes, total = d1.tile_stats(cells, tags, "A")
    allq = set()
    for t in cells.values():
        for ty in (0, 8):
            for tx in (0, 8):
                q = tuple(tuple(t[ty + yy][tx:tx + 8]) for yy in range(8))
                if q != void_q:
                    allq.add(q)
    print("round 2 tiles per item", stats, "clashes", clashes)
    names = dict(d1.NAMES)
    desc = {1: "B's rusty pipe dripping onto A's panels; ripple puddle under it, glossy ones elsewhere",
            2: "A's poured panels and slab floor; void is the tileset's own black (0x200), "
               "with a thin rim only where it meets the floor",
            3: "faded: Koffing, Poison type symbol, Team Aqua mark, Pokemon-style script",
            4: "A's square lattice drain", 5: "A's FRLG-style flight, amber handrail",
            6: "A's amber pin lights", 7: "A's sewer-green water"}
    lines = ["%d %s: %s  (%d tiles)" % (k, names[k], desc[k], stats[k]) for k in range(1, 8)]
    lines.append("palette 2: black, 6 greys, wet x2, rust, amber x2, faded purple x2, faded blue")
    lines.append("palette clashes: %d" % clashes)
    d1.sheet("Underground station dungeon  -  round 2", [("A base + B drips", img, lines)], 1, 3) \
        .save(os.path.join(d1.OUT, "round2.png"))
    # graffiti close-up: each piece on a plain panel, 6x
    panels = []
    for kind, fn in list(GRAFFITI.items()) + [("script", None)]:
        if fn:
            w = 1
            t = d1.face(0, False, False, "A", 0)
            faded(t, fn(), 1)
            ts = [t]
        else:
            w = 2
            ts = []
            for i in range(2):
                t = d1.face(0, False, False, "A", i)
                faded(t, script_line(i), 10 + i, wear=0.22)
                ts.append(t)
        im = Image.new("RGB", (16 * w + 8, 40), (244, 242, 236))
        for i, t in enumerate(ts):
            lo = d1.face(1, False, False, "A", i)
            for yy in range(16):
                for xx in range(16):
                    im.putpixel((4 + i * 16 + xx, 4 + yy), t[yy][xx])
                    im.putpixel((4 + i * 16 + xx, 20 + yy), lo[yy][xx])
        panels.append((kind, im, []))
    d1.sheet("Faded graffiti pieces (on a wall section, 6x)", panels, 4, 6) \
        .save(os.path.join(d1.OUT, "round2_graffiti.png"))


if __name__ == "__main__":
    main()
