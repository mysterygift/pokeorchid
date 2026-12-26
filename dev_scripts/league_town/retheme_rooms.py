#!/usr/bin/env python3
"""Retheme the League's first three rooms for Tosa's Elite Four (owner's pick, 26 December 2026):

  Room 1 (Siya, Ghost)  palette 07: dusk-violet floor, old stone slabs and will-o'-wisps in the pits
  Room 2 (Fue, Fire)    palette 08: warm basalt floor, lava under dark crust in the pits
  Room 3 (Stern, Steel) palette 09: riveted steel-grey floor, steel plates in the pits
  Room 4 (Mawray, Dragon) keeps its spikes.

How the rooms are built (gTileset_EliteFour): every room draws the same floor, court and pit-rim tiles in its own
palette (07-10, nothing else uses them), and each room's pits are filled, in the bottom layer, with a few tiles only
that room uses. So a room is rethemed by new colours in its palette and new pixels in its own pit tiles: no new
tiles and no map changes (room 1's own pit metatiles are rearranged so its wisps don't stand in rows). In each palette only slots 4 and 9-12 belong to the pit tiles alone; the others
draw the floor, the court lines, the rims and the walls, and are recoloured to the theme. The pit art may use any
colour in the palette. Each pit tile repeats on its own 8 px grid (the maps put them next to each other in many
orders), so its edges always meet.

The colours are the ones in dev_scripts/battle_backgrounds/scenes_league.py (ROOMS ghost/fire/steel), so the rooms
match their battle backgrounds. Slot 2 is both the far half of the court's ring and the middle band of the pit rims,
so each theme has one colour for both.

    .venv/bin/python dev_scripts/league_town/retheme_rooms.py --write    # palettes 07-09 and the pit tiles

Check by drawing the rooms back out: dev_scripts/battle_backgrounds/render_map.py layout LAYOUT_EVER_GRANDE_CITY_*_ROOM.
Running it twice gives the same files (it sets the slots and pixels outright).
"""
import math
import os
import sys

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
TS = os.path.join(ROOT, "data", "tilesets", "secondary", "elite_four")
sys.path.insert(0, os.path.join(ROOT, "dev_scripts", "battle_backgrounds"))

# palette slot -> colour, for the slots each theme sets. Floor slots follow the vanilla roles:
# 5 t3, 6 t2, 7 t1, 8 t0 (also the rims' top band), 13 the court lines' shade, 14 court lines, 15 the ring's near
# half and the court's corner dots, 2 the ring's far half and the rims' middle band, 3 the rims' highlight.
THEMES = {
    "07": dict(name="Room 1: Ghost", tiles=[864, 865, 880, 881, 897], slots={
        2: "3c3858", 3: "a4a4bc", 5: "8478a4", 6: "746a94", 7: "5c547c", 8: "4c4468", 13: "8478a4", 14: "d8d0f0",
        15: "4c4468",
        4: "f0ecfc", 9: "4c4a64", 10: "b494e8", 11: "8c64c4", 12: "2c2c44"}),
    "08": dict(name="Room 2: Fire", tiles=[866, 867, 868, 869, 882, 883, 884, 898, 899, 915], slots={
        2: "c44c30", 3: "b4a49c", 5: "a0887c", 6: "8c7468", 7: "6c5854", 8: "5c4848", 13: "a0887c", 14: "f0cc94",
        15: "e0743c",
        4: "fce8a8", 9: "c84c2c", 10: "f8c45c", 11: "6c4038", 12: "4c3434"}),
    "09": dict(name="Room 3: Steel", tiles=[870, 871, 886, 887, 902, 903, 918, 919], slots={
        2: "6c7890", 3: "d4dae2", 5: "bcc4cc", 6: "a4acb8", 7: "848c9c", 8: "6c7484", 13: "bcc4cc", 14: "eef2f6",
        15: "6c7c94",
        4: "e4e8ee", 9: "646c7c", 10: "c4ccd8", 11: "8c94a4", 12: "3c4454"}),
}


def h(*k):
    """A small stable hash in [0, 1)."""
    v = 2166136261
    for q in k:
        v = ((v ^ (q & 0xffffffff)) * 16777619) & 0xffffffff
    return (v >> 8) / float(1 << 24)


def blank(c):
    return [[c] * 8 for _ in range(8)]


# ------------------------------------------------------------------ Room 1: slabs and will-o'-wisps
def slab(seed):
    """One old stone slab: lit along its top and left, its joint along the right and foot, a crack now and then."""
    t = blank(9)
    for i in range(8):
        t[0][i] = 7
        t[i][0] = 7
        t[7][i] = 12
        t[i][7] = 12
    t[0][7] = t[7][0] = 12
    if h(seed) > .5:
        x, y = 2 + int(h(seed, 1) * 4), 2 + int(h(seed, 2) * 3)
        t[y][x] = 12
        t[y + 1][x + (1 if h(seed, 3) > .5 else -1)] = 12
    return t


def mist(t, seed):
    """A thin streak of pale mist lying across the slab."""
    y = 3 + int(h(seed) * 3)
    x0 = 1 + int(h(seed, 1) * 2)
    for x in range(x0, min(7, x0 + 4)):
        t[y][x] = 6
    t[y - 1][x0 + 1] = 6
    return t


WISP_SMALL = ["...v....",
              "..vlv...",
              "..vlv...",
              ".vlwlv..",
              ".vlwlv..",
              "..vvv..."]
WISP_TALL = ["....v...",
             "...vv...",
             "...vlv..",
             "..vllv..",
             "..vlwlv.",
             ".vlwwlv.",
             ".vlwwlv.",
             "..vvvv.."]


def wisp(t, tall):
    """A will-o'-wisp: violet outside, lilac within, a white heart, its tip leaning right."""
    art = WISP_TALL if tall else WISP_SMALL
    y0 = 0 if tall else 1
    for j, row in enumerate(art):
        for x, ch in enumerate(row):
            if ch != ".":
                t[y0 + j][x] = {"v": 11, "l": 10, "w": 4}[ch]
    return t


def room1():
    return {864: mist(slab(1), 1), 865: wisp(slab(2), False), 880: slab(3), 881: mist(slab(4), 4), 897: wisp(slab(5), True)}


# ------------------------------------------------------------------ Room 2: lava under crust
def lava_tile(seed, plate):
    """Orange lava with yellow running through it; plate = None or (cx, cy, rx, ry), a dark crust plate lit on its
    top-left, ringed in red where the lava meets it. The tile's edges are always lava, so any two meet."""
    t = blank(15)
    for y in range(8):
        for x in range(8):
            q = math.sin((x + seed * 1.7) * .9 + (y + seed) * .6) + math.sin((y - seed) * 1.3 - x * .4)
            if q > 1.1:
                t[y][x] = 10
            elif q < -1.2:
                t[y][x] = 9
    if plate:
        cx, cy, rx, ry = plate
        for y in range(8):
            for x in range(8):
                d = ((x + .5 - cx) / rx) ** 2 + ((y + .5 - cy) / ry) ** 2
                if d <= 1:
                    lit = ((x + .5 - cx) / rx) + ((y + .5 - cy) / ry) < -.6
                    t[y][x] = 11 if lit else 12
                elif d <= 1.9:
                    t[y][x] = 9
    return t


def room2():
    return {866: lava_tile(1, (3.5, 3.6, 2.4, 1.9)), 867: lava_tile(2, None), 882: lava_tile(3, None),
            883: lava_tile(4, (4.2, 4.0, 2.0, 1.6)), 868: lava_tile(5, (4.0, 3.2, 2.6, 2.0)),
            869: lava_tile(6, (3.4, 4.4, 1.6, 1.4)), 884: lava_tile(7, None), 898: lava_tile(8, (4.6, 3.8, 2.2, 2.2)),
            899: lava_tile(9, (3.0, 3.0, 1.4, 1.2)), 915: lava_tile(10, (4.0, 4.4, 2.6, 1.6))}


# ------------------------------------------------------------------ Room 3: steel plates
def plate(kind):
    """A steel plate: pale along the top and left, dark along the right and foot, rivets in the corners."""
    t = blank(11)
    for i in range(8):
        t[0][i] = 10
        t[i][0] = 10
        t[7][i] = 12
        t[i][7] = 12
        t[6][i] = 9 if 0 < i < 7 else t[6][i]
    t[7][0] = t[0][7] = 12
    if kind in ("rivet", "tread"):
        for x, y in ((2, 2), (5, 2), (2, 5), (5, 5)) if kind == "rivet" else ():
            t[y][x] = 4
            t[y + 1][x + 1] = 9
        if kind == "tread":                                       # raised diagonal tread marks
            for x, y in ((2, 2), (5, 2), (3, 4), (2, 5), (5, 5)):
                t[y][x] = 10
                t[y + 1][x - 1] = 9
    if kind == "vent":
        for y in (2, 4):
            for x in range(2, 6):
                t[y][x] = 12
            t[y + 1][2] = 10
    return t


def room3():
    return {902: plate("rivet"), 903: plate("plain"), 918: plate("plain"), 919: plate("tread"),
            870: plate("tread"), 871: plate("plain"), 886: plate("vent"), 887: plate("rivet")}


ART = {"07": room1, "08": room2, "09": room3}

# Room 1's pits, metatile by metatile (bottom layer TL, TR, BL, BR; None keeps the entry as it is). Vanilla repeated
# one tile down each column, which stood the wisps in a row; these spread them out. Every one of these metatiles is
# used only in Siya's room (cols 0-1 and 11-12, rows 5-9; col 12 repeats col 0's metatiles). Slabs are never
# mirrored: their lit edge must stay top and left. 865 is the small wisp, 897 the tall one.
ROOM1_PITS = {
    0x21D: (897, 864, 881, 880),        # (0,5) and (12,5)
    0x225: (880, 881, 864, 865),        # (0,6) and (12,6)
    0x23F: (865, 864, 880, 881),        # (0,7) and (12,7)
    0x22D: (864, 880, 881, 897),        # (0,8) and (12,8)
    0x23D: (880, 865, None, None),      # (0,9) and (12,9): the rim's foot below
    0x21E: (881, 880, 864, 881),        # (1,5)
    0x226: (865, 864, 881, 880),        # (1,6)
    0x23A: (880, 881, 864, 880),        # (1,7)
    0x22E: (881, 864, 897, 880),        # (1,8)
    0x236: (864, 880, None, None),      # (1,9)
    0x21F: (864, 897, 880, 881),        # (11,5)
    0x227: (864, 880, 881, 864),        # (11,6) and (11,7): no wisp, or two would stack
    0x22F: (880, 865, 864, 881),        # (11,8)
    0x237: (881, 880, None, None),      # (11,9)
    0x235: (881, 864, None, None),      # (12,9)
}


def lay_room1_pits(mt):
    """Rewrite room 1's pit metatiles' bottom layers (palette 07, no flips)."""
    import struct
    mt = bytearray(mt)
    for m, tiles in ROOM1_PITS.items():
        i = m - 0x200
        for k, t in enumerate(tiles):
            if t is None:
                continue
            old = struct.unpack_from("<H", mt, i * 16 + k * 2)[0]
            assert old >> 12 == 7 and (old & 0x3FF) in THEMES["07"]["tiles"], (hex(m), k, hex(old))
            struct.pack_into("<H", mt, i * 16 + k * 2, (7 << 12) | t)
    return bytes(mt)


# ------------------------------------------------------------------ files
def rgb(hx):
    """A theme colour as the tileset's .pal files store it (5 bits each, written back as v * 255 // 31)."""
    return tuple((int(hx[i:i + 2], 16) >> 3) * 255 // 31 for i in (0, 2, 4))


def read_pal(n):
    lines = open(os.path.join(TS, "palettes", n + ".pal"), newline="").read().split("\r\n")
    return [tuple(int(v) for v in l.split()) for l in lines[3:19]]


def write_pal(n, cols):
    body = "JASC-PAL\r\n0100\r\n16\r\n" + "".join("%d %d %d\r\n" % c for c in cols)
    open(os.path.join(TS, "palettes", n + ".pal"), "w", newline="").write(body)


def apply(tiles_im):
    px = tiles_im.load()
    pals = {}
    for n, th in THEMES.items():
        cols = read_pal(n)
        for s, hx in th["slots"].items():
            cols[s] = rgb(hx)
        pals[n] = cols
        art = ART[n]()
        assert sorted(art) == sorted(th["tiles"]), (n, sorted(art))
        for t, rows in art.items():
            k = t - 512
            for y in range(8):
                for x in range(8):
                    px[(k % 16) * 8 + x, (k // 16) * 8 + y] = rows[y][x]
    return pals


if __name__ == "__main__":
    write = "--write" in sys.argv
    im = Image.open(os.path.join(TS, "tiles.png"))
    im.load()
    pals = apply(im)
    if write:
        im.save(os.path.join(TS, "tiles.png"))
        mp = os.path.join(TS, "metatiles.bin")
        laid = lay_room1_pits(open(mp, "rb").read())
        open(mp, "wb").write(laid)
        for n, cols in pals.items():
            write_pal(n, cols)
        print("wrote tiles.png and palettes", ", ".join(sorted(pals)))
    else:
        print("dry run: pass --write to change", TS)
