"""
Station furniture: rubbish bin, metal benches, drinks vending machine.

The shapes come from vanilla Emerald and are recoloured into palettes that gTileset_UrbanInterior
and gTileset_UrbanPlatform share, so the same tiles work on the concourse and on every platform:
  bin      gTileset_MauvilleGameCorner 0x22E            -> secondary pal 10
  bench    A: gTileset_Shop 0x2B8 / 0x2B9 (Lilycove roof); B (approved): new art -> Building pal 5
  side     gTileset_Shop 0x2C0 (Lilycove roof)          -> Building pal 5
  vending  gTileset_Shop 0x26F / 0x277 (Lilycove roof)  -> secondary pal 10 (A, approved) or Building pal 0 (B)

Every piece is a 16x16 grid of palette indices (0 = transparent) plus one palette number. It goes in
the top layer; the paving and its baked shadow (pal 8) go in the bottom layer, so there are never
two palettes in one 8x8 tile.
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
sys.path.insert(0, os.path.join(ROOT, "dev_scripts", "rail_tileset"))
from tsio import Pair  # noqa: E402

# Building pal 5 (steel)
WHITE, LIT, MID, SHADE, GREY, OUT, DARK = 1, 2, 3, 4, 5, 6, 7
PAVE_PAL, PAVE_SHADOW = 8, 9                 # pal 8: 7 paving, 8 joint, 9 edge (used as shadow), 10 lit


def source(pair, meta, layer):
    """16x16 palette indices of one layer of a metatile."""
    out = [[0] * 16 for _ in range(16)]
    for i, e in enumerate(pair.meta(meta)[layer * 4:layer * 4 + 4]):
        t = pair.tile(e & 0x3FF)
        hf, vf = e >> 10 & 1, e >> 11 & 1
        for y in range(8):
            for x in range(8):
                out[(i // 2) * 8 + y][(i % 2) * 8 + x] = t[7 - y if vf else y][7 - x if hf else x]
    return out


def remap(g, m):
    return [[m.get(c, 0) for c in row] for row in g]


def mirror(g):
    return [row[::-1] for row in g]


def rows(*lines):
    """Grid from text: '.' transparent, hex digit = palette index."""
    assert len(lines) == 16, len(lines)
    assert all(len(s) == 16 for s in lines), [len(s) for s in lines]
    return [[0 if c == "." else int(c, 16) for c in s] for s in lines]


# ------------------------------------------------------------------------------ bin
def bin_():
    """Mauville Game Corner's bin. Its greys (indices 1-4 of its palette) are indices 1-4 of pal 10."""
    return source(Pair("primary/building", "secondary/mauville_game_corner"), 0x22E, 1)


# ---------------------------------------------------------------------------- benches
def bench_slatted():
    """Lilycove's rooftop bench in steel: two back slats, seat, legs. L / M / R, any length."""
    left = rows(
        "................",
        "................",
        "................",
        ".666666666666666",
        "6111111111111111",
        "6233333333333333",
        "6555555555555555",
        "6233333333333333",
        "6666666666666666",
        "6111111111111111",
        "6222222222222222",
        "6333333333333333",
        "7777777777777777",
        "..737...........",
        "..737...........",
        "..777...........")
    mid = [[r[8]] * 16 for r in left]
    right = mirror(left)
    for y in (5, 7, 10, 11):                                      # right end turns away from the light
        right[y][14] = GREY if y != 10 else MID
    return {"L": left, "M": mid, "R": right}


def bench_perforated():
    """Pressed-steel bench: punched back panel, one panel and armrest per seat."""
    def seat(first, last):
        g = rows(
            "................",
            "................",
            ".66666666666666.",
            "6111111111111116",
            "6233333333333356",
            "6235353535353356",
            "6233333333333356",
            "6233535353533356",
            "6233333333333356",
            "6666666666666666",
            "1611111111111161",
            "3622222222222263",
            "5633333333333365",
            "7777777777777777",
            "......7337......",
            "......7777......")
        if first:
            for y, c in ((10, OUT), (11, OUT), (12, OUT)):
                g[y][0] = c
                g[y][1] = WHITE if y == 10 else LIT
        if last:
            for y in (10, 11, 12):
                g[y][15] = OUT
                g[y][14] = GREY
        return g
    return {"L": seat(True, False), "M": seat(False, False), "R": seat(False, True)}


def bench_side():
    """Lilycove's side-on seat (faces left), in steel. Mirror it for one that faces right."""
    g = source(Pair("primary/building", "secondary/shop"), 0x2C0, 1)
    g = remap(g, {1: OUT, 12: MID, 14: GREY})
    top = min(y for y in range(16) if MID in g[y][:8])
    for x in range(16):
        if g[top][x] == MID:
            g[top][x] = WHITE
            g[top + 1][x] = LIT if g[top + 1][x] == MID else g[top + 1][x]
    for y in range(12, 16):
        g[y] = [DARK if c == OUT else c for c in g[y]]
    return g


# ---------------------------------------------------------------------------- vending
def vending(style):
    """Lilycove's rooftop machine, 30 px tall (2 rows of its plain top removed) so the floor shadow
    fits inside the bottom cell. Shelves hold still water, lemonade and green tea."""
    p = Pair("primary/building", "secondary/shop")
    g = source(p, 0x26F, 0) + source(p, 0x277, 0)
    del g[3:5]
    # roles of the Shop pal 7 indices: 1 outline, 2 shade, 3 body, 4 white, 5 panel, 6 can, 9 button
    if style == "A":                                              # secondary pal 10
        m = {1: 1, 2: 2, 3: 3, 4: 4, 5: 11, 9: 14}
        drink = {"w": (4, 10), "l": (4, 5), "t": (4, 9)}
    else:                                                         # Building pal 0
        m = {1: 1, 2: 2, 3: 3, 4: 4, 5: 10, 9: 13}
        drink = {"w": (4, 12), "l": (4, 13), "t": (4, 15)}
    out = [[m.get(5 if c == 6 else 0 if c == 9 else c, 3) for c in r] for r in g]
    # two shelves, one 2 px bottle per drink: white cap, drink, drink; its button underneath
    shelves = sorted({y for y in range(len(g)) if 6 in g[y] and 6 not in g[y - 1]})
    for y0, order in zip(shelves, ("wlt", "twl")):
        btn = next(y for y in range(y0, len(g)) if 9 in g[y])
        for x0, d in zip((3, 7, 11), order):
            cap, col = drink[d]
            for x in (x0, x0 + 1):
                out[y0][x] = cap
                out[y0 + 1][x] = out[y0 + 2][x] = col
                out[btn][x] = m[9]
    assert len(out) == 30
    out += [[0] * 16, [0] * 16]
    return out[:16], out[16:]


# ------------------------------------------------------------------------------ floor
PAVING = {"A": 0x20D, "B": 0x20E}


def paving(pair, v, shadow=()):
    """Paving indices (pal 8) with a baked shadow over the given (x0, y0, x1, y1) boxes."""
    g = source(pair, PAVING[v], 0)
    for x0, y0, x1, y1 in shadow:
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                g[y][x] = PAVE_SHADOW
    return g


SHADOWS = {
    "bin": [(5, 15, 11, 15), (10, 14, 12, 14)],
    "slat_L": [(2, 13, 15, 14)], "slat_M": [(0, 13, 15, 14)], "slat_R": [(0, 13, 14, 14)],
    "perf_L": [(1, 14, 15, 15)], "perf_M": [(0, 14, 15, 15)], "perf_R": [(0, 14, 14, 15)],
    "side_l": [(3, 14, 13, 15)], "side_r": [(2, 14, 12, 15)],
    "vend": [(0, 14, 15, 15)],
}
