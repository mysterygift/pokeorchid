"""Depth pass for the rest of the Pokemon Centre: bench, orchid table, stools, storage tablet, medicine cabinet,
window, scroll, crest and the cafe's wall shelf, redrawn as solids seen from above (tile_depth/depth.py).

Left alone: the pieces finished on 2026-12-13 (counters, coffee machine, drinks cabinet, dining set, flowers, mugs)
and the vanilla healing machine and ferns. The room on disk is the source: pieces() is drawn over it cell by cell.
Uses only the colours already in palettes 6-9.

    python mockup_depth.py          # before / after sheets
"""
import os
import sys

import centre_interior as C
from mock import Art

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "tile_depth"))
import depth                                                           # noqa: E402
from depth import extrude, oval, ring, slab                            # noqa: E402

FLOOR, WALL, FURN, DECO = C.FLOOR, C.WALL, C.FURN, C.DECO
W_PX, H_PX = C.W_PX, C.H_PX
WALL_SHADE = {WALL["c1"]: WALL["c2"], WALL["W"]: WALL["c2"], WALL["b1"]: WALL["b2"]}


def cols(pal, keys):
    return [pal[k] for k in keys.split()]


# ------------------------------------------------------------------ on the wall (palette 7)
def window(t, x0, y0):
    """Set back in the wall: the head and left jamb shade the glass, the shutters fold out, the sill has a top."""
    c, x1 = WALL, x0 + 25
    t.rect(x0, y0, x1, y0 + 12, c["b2"])
    t.rect(x0 + 8, y0 + 1, x0 + 17, y0 + 12, c["s"])
    t.hline(x0 + 8, x0 + 17, y0 + 1, c["j3"]), t.vline(x0 + 8, y0 + 1, y0 + 12, c["j3"])
    t.vline(x0 + 12, y0 + 2, y0 + 12, c["W"]), t.vline(x0 + 13, y0 + 2, y0 + 12, c["c2"])
    t.hline(x0 + 9, x0 + 17, y0 + 6, c["W"])
    t.rect(x0 + 15, y0 + 3, x0 + 16, y0 + 3, c["W"]), t.rect(x0 + 9, y0 + 9, x0 + 10, y0 + 9, c["W"])
    t.hline(x0 + 9, x0 + 11, y0 + 10, c["W"])
    for lx, lit in ((x0 + 1, True), (x1 - 6, False)):
        t.rect(lx, y0 + 1, lx + 5, y0 + 12, c["j2"])
        for y in range(y0 + 3, y0 + 12, 2):                                      # louvres: lit slat, dark gap
            t.hline(lx + 1, lx + 4, y, c["j3"])
            t.hline(lx + 1, lx + 4, y - 1, c["j1"] if lit else c["j2"])
        t.hline(lx, lx + 5, y0 + 1, c["j1"]), t.vline(lx, y0 + 1, y0 + 12, c["j1"])
        t.vline(lx + 5, y0 + 2, y0 + 12, c["j3"])
    t.hline(x0 - 1, x1 + 1, y0 + 13, c["L"]), t.hline(x0 - 1, x1 + 1, y0 + 14, c["L"])      # sill: top, then edge
    t.hline(x0 + 1, x1, y0 + 13, c["b1"])
    t.hline(x0 - 1, x1 + 1, y0 + 15, c["b1"]), t.hline(x0 - 1, x1 + 1, y0 + 16, c["b2"])


def scroll(t, x0, y0):
    """Same orchid, hung from a round rod, its sheet curling off the wall."""
    c = WALL
    C.scroll(t, x0, y0)
    t.vline(x0, y0 + 1, y0 + 15, c["W"]), t.vline(x0 + 9, y0 + 1, y0 + 15, c["c2"])
    t.hline(x0, x0 + 9, y0 + 1, c["c2"])
    for y in (y0 + 15, ):
        t.hline(x0 - 1, x0 + 10, y, c["L"]), t.hline(x0 - 1, x0 + 10, y + 1, c["b2"])
        t.put(x0 + 10, y, c["b1"])


CREST = """
...rrrr...
.rrRRRRrr.
.rRppRRRr.
rRpRRRRRrr
rRRRKKRRrr
KKKKWWKKKK
cWWWKKWWcK
.cWWWWWcK.
.KccWcccK.
...KKKK...
"""


def cabinet(t, x0, ybot):
    """Medicine cabinet: wood top with three jars on it, two rows of small drawers over a wide one."""
    c = WALL
    y0 = ybot - 23
    extrude(t, x0, y0 + 2, slab(16, 8), 14, [c["L"]], [c["b1"]], c["b2"], c["K"], lip=c["y"])
    for row in (0, 1, 2):
        y = y0 + 10 + row * 4
        t.hline(x0 + 1, x0 + 14, y, c["b2"])
        for i in range(3 if row < 2 else 1):
            w = 4 if row < 2 else 13
            dx = x0 + 1 + i * 5
            t.hline(dx, dx + w - 1, y + 1, c["L"])
            if row < 2:
                t.put(dx + (1 if i == 2 else 2), y + 2, c["y"])
                if i < 2:
                    t.vline(dx + w, y + 1, y + 3, c["b2"])
            else:
                t.hline(x0 + 7, x0 + 8, y + 2, c["y"])
    t.vline(x0 + 14, y0 + 10, y0 + 22, c["b2"])
    for x, top, main, dk in ((2, "W", "W", "c2"), (6, "j1", "j2", "j3"), (10, "p", "r2", "r3")):      # jars on the top
        extrude(t, x0 + x, y0, slab(4, 3), 4, [c["b1"]], [c[main], c[dk]], c["b2"], c["K"])
        t.put(x0 + x + 1, y0, c["L"]), t.put(x0 + x + 2, y0, c["b1"])
        t.vline(x0 + x + 1, y0 + 3, y0 + 5, c[top]), t.put(x0 + x + 1, y0 + 2, c["b2"]), t.put(x0 + x + 2, y0 + 2, c["b2"])


# ------------------------------------------------------------------ storage tablet (palette 8)
def tablet(t, x0, ybot):
    """Screen tipped back so its top edge shows, on a round pole and an oval foot."""
    c, y0 = FURN, ybot - 19
    extrude(t, x0 + 2, ybot - 6, oval(12, 6), 1, cols(c, "W l m"), cols(c, "l m d"), c["d"], c["K"], lip=c["l"])
    for y in range(y0 + 9, ybot - 2):
        for x, k in zip(range(x0 + 6, x0 + 10), ("d", "W", "m", "K")):
            t.put(x, y, c[k])
    t.hline(x0 + 7, x0 + 8, ybot - 2, c["d"]), t.hline(x0 + 7, x0 + 8, y0 + 12, c["d"])
    extrude(t, x0 + 1, y0, slab(14, 11), 2, [c["W"]], cols(c, "l m"), c["d"], c["K"], lip=c["l"])
    t.rect(x0 + 3, y0 + 2, x0 + 12, y0 + 8, c["g2"])
    t.hline(x0 + 3, x0 + 12, y0 + 2, c["g3"]), t.vline(x0 + 3, y0 + 2, y0 + 8, c["g3"])      # set into the frame
    for i, (a, b) in enumerate((("W", "g1"), ("y", "r1"), ("r2", "g1"))):
        x = x0 + 4 + i * 3
        t.rect(x, y0 + 4, x + 1, y0 + 5, c[a]), t.rect(x, y0 + 7, x + 1, y0 + 7, c[b])


# ------------------------------------------------------------------ furniture (palette 9)
def stool(t, x0, y0):
    """Rattan drum: woven round top, a rolled rim, short legs."""
    c = DECO
    for lx in (x0 + 4, x0 + 10):
        t.rect(lx, y0 + 11, lx + 1, y0 + 13, c["b"]), t.put(lx + 1, y0 + 13, c["K"]), t.put(lx, y0 + 13, c["K"])
    m = oval(12, 8)
    extrude(t, x0 + 2, y0, m, 4, [c["t"]], cols(c, "T B b"), c["B"], c["K"], lip=c["T"])
    for x, y in oval(10, 6):
        if x + 2 * y > 15 or (x - 1, y - 1) in ring(oval(8, 4)):                 # one woven ring; the far side in shade
            t.put(x0 + 3 + x, y0 + 1 + y, c["T"])


def bench(t, x0, y0):
    """Rattan bench, 32x22: back rail, woven back, a deep cushion seen from above, arms either side."""
    c = DECO
    for lx in (x0 + 1, x0 + 28):
        t.rect(lx, y0 + 18, lx + 2, y0 + 21, c["b"]), t.hline(lx, lx + 2, y0 + 21, c["K"])
        t.vline(lx + 2, y0 + 18, y0 + 21, c["K"])
    extrude(t, x0, y0, slab(32, 3), 7, [c["t"]], [c["B"]], c["B"], c["K"], lip=c["t"])      # back
    for y in range(y0 + 3, y0 + 9):
        for x in range(x0 + 2, x0 + 30):
            t.put(x, y, c["B"] if y == y0 + 3 else (c["T"] if (x + y) % 3 else c["t"]))
    t.rect(x0 + 15, y0 + 3, x0 + 16, y0 + 8, c["B"])
    t.rect(x0 + 1, y0 + 9, x0 + 30, y0 + 18, c["b"])                             # frame under the cushion
    t.hline(x0 + 1, x0 + 30, y0 + 18, c["K"])
    for cx, w in ((x0 + 3, 13), (x0 + 16, 13)):                                  # two cushions
        extrude(t, cx, y0 + 8, slab(w, 7), 2, [c["W"]], [c["r"]], c["m"], c["b"], lip=c["l"])
        t.vline(cx + w - 2, y0 + 10, y0 + 13, c["l"]), t.hline(cx + 2, cx + w - 3, y0 + 8, c["m"])
        t.hline(cx + 1, cx + w - 2, y0 + 15, c["r"])
    t.hline(x0 + 3, x0 + 28, y0 + 17, c["B"])
    for ax in (x0, x0 + 29):                                                     # arm rests run towards the camera
        t.rect(ax, y0 + 6, ax + 2, y0 + 15, c["T"]), t.vline(ax, y0 + 6, y0 + 15, c["B"])
        t.vline(ax + 2, y0 + 6, y0 + 17, c["K"] if ax != x0 else c["b"])
        t.hline(ax, ax + 1, y0 + 6, c["t"]), t.vline(ax + 1, y0 + 6, y0 + 14, c["t"])
        t.rect(ax, y0 + 16, ax + 1, y0 + 18, c["B"]), t.hline(ax, ax + 2, y0 + 16, c["b"])
        t.hline(ax, ax + 2, y0 + 18, c["K"])


VASE = """
...mmmmmm...
.mWWvgvVWWK.
mWWVVVVVVWlK
mlWWWWWWWllK
mWlWUWWUWlmK
.mWUUUUUUmK.
.mlWUWWUlmK.
..KllllmmK..
...KKKKKK...
"""
STEMS = """
......oo........
.....oWoo.......
......oo.v......
...oo...vV......
..ooWo..v.......
...oo..vV.......
.......v...oo...
......vV..oWoo..
......v....oo...
......v.VV......
......vv........
"""


def orchid_table(t, x0, y0):
    """Round wooden side table with its top showing, the vase standing in the middle."""
    c = DECO
    for lx in (x0 + 3, x0 + 11):
        t.rect(lx, y0 + 12, lx + 1, y0 + 15, c["b"]), t.hline(lx, lx + 1, y0 + 15, c["K"])
    extrude(t, x0, y0, oval(16, 11), 3, cols(c, "T T"), cols(c, "B B b"), c["B"], c["K"], lip=c["t"])
    for x in range(3, 9):
        t.put(x0 + x, y0 + (2 if x < 5 else 1), c["t"])                          # lit back edge
    for x, y in oval(11, 4):
        t.put(x0 + 4 + x, y0 + 4 + y, c["B"]) if y + 4 < 9 else None             # the vase's shadow
    t.stamp(c, VASE, x0 + 2, y0 - 2)
    t.stamp(c, STEMS, x0, y0 - 11)


def cafe_wall(t, x0):
    """Menu board with a proud frame; two shelves seen from above with tins and mugs standing on them."""
    c, x1 = DECO, W_PX - 1
    mx, my = x0 + 2, 5
    t.stamp(c, C.MENU, mx, my)
    t.hline(mx, mx + 15, my, c["T"]), t.vline(mx, my, my + 10, c["T"])
    t.hline(mx + 1, mx + 14, my + 1, c["K"]), t.vline(mx + 1, my + 1, my + 9, c["K"])        # recessed slate
    t.hline(mx + 1, mx + 15, my + 10, c["B"]), t.vline(mx + 15, my + 1, my + 10, c["B"])
    sx0, sx1 = x0 + 21, x1 - 2
    for sy in (10, 18):
        t.hline(sx0, sx1, sy, c["t"]), t.hline(sx0, sx1, sy + 1, c["B"])
        t.hline(sx0, sx1, sy + 2, c["b"]) if sy == 10 else None
        t.put(sx1, sy, c["B"])
    for i, (main, dk) in enumerate((("r", "b"), ("U", "K"), ("T", "B"), ("v", "V"))):
        x = sx0 + 1 + i * 6
        t.stamp(dict(c, c=c[main], x=c[dk]), ".mmm.\nmWllK\nmcccK\nmWcxK\nmccxK\nKccxK\n.KKK.", x, 4)        # lid, then tin
        t.stamp(c, ".mmm..\nmWbWK.\nKWWlKK\nKWWlKK\n.KKK..", x, 14)


def jar(t, x0, y0):
    """Biscuit jar on the cafe counter: a round red lid seen from above."""
    c = DECO
    extrude(t, x0, y0, oval(8, 5), 4, [c["r"]], cols(c, "W t T"), c["b"], c["K"])
    for x, y in ring(oval(8, 5)):
        t.put(x0 + x, y0 + y, c["b"])
    t.put(x0 + 3, y0 + 1, c["W"]), t.put(x0 + 2, y0 + 1, c["l"]), t.put(x0 + 4, y0 + 2, c["b"])
    for x, y in ((2, 6), (4, 6), (3, 7), (5, 7)):
        t.put(x0 + x, y0 + y, c["B"])


# ------------------------------------------------------------------ everything, at its place in the room
def pieces():
    """-> {name: (Art the size of the room, (tile cells it replaces, in 8x8 units))}"""
    out = {}

    def piece(name, fn, *a):
        t = Art(W_PX, H_PX)
        fn(t, *a)
        out[name] = t
    piece("window", window, 17, 4), piece("scroll", scroll, 141, 3)
    piece("crest", lambda t: t.stamp({"K": WALL["K"], "r": WALL["r3"], "R": WALL["r2"], "W": WALL["W"], "p": WALL["p"],
                                      "c": WALL["c2"]}, CREST, 115, 5))
    piece("cafe_wall", cafe_wall, 176)
    piece("cabinet", cabinet, 48, 46), piece("tablet", tablet, 160, 46)
    piece("jar", jar, 214, 48)
    piece("stool_l", stool, 176, 64), piece("stool_r", stool, 208, 64)
    piece("bench", bench, 16, 88), piece("orchid", orchid_table, 48, 94)
    return out


def old_pieces():
    """the same things as they are on disk now, so they can be lifted off first"""
    out, legend = {}, dict(DECO)

    def piece(name, fn):
        t = Art(W_PX, H_PX)
        fn(t)
        out[name] = t
    piece("window", lambda t: C.window(t, 17, 4)), piece("scroll", lambda t: C.scroll(t, 141, 2))
    piece("crest", lambda t: C.crest(t, 115, 5))
    piece("cabinet", lambda t: C.cabinet(t, 48, 46)), piece("tablet", lambda t: C.tablet(t, 160, 46))
    piece("stool_l", lambda t: C.stamp_bottom(t, legend, C.STOOL, 11, 4, dy=-2))
    piece("stool_r", lambda t: C.stamp_bottom(t, legend, C.STOOL, 13, 4, dy=-2))
    piece("bench", lambda t: C.bench(t, 16, 89))

    def orchid(t):
        C.stamp_bottom(t, legend, C.SIDE_TABLE, 3, 6, dy=-1)
        t.stamp(legend, C.ORCHID, 48, 89)
    piece("orchid", orchid)
    piece("jar", lambda t: t.stamp(legend, C.JAR, 214, 48))

    def wall(t):
        t.stamp(legend, C.MENU, 178, 5)
        for sy in (11, 18):
            t.hline(197, 221, sy, DECO["B"]), t.hline(197, 221, sy + 1, DECO["b"])
        for i, col in enumerate(("r", "U", "T", "v")):
            t.stamp({"K": DECO["K"], "c": DECO[col]}, C.TIN, 198 + i * 6, 6)
            t.stamp(legend, C.MUG, 198 + i * 6, 14)
    piece("cafe_wall", wall)
    return out


def shadows():
    """(wall cells, floor cells) to darken under the new art"""
    wall = {(x, 21) for x in range(18, 46)}
    disc = {(115 + i, 5 + j) for i, j in oval(10, 10)}
    wall |= {(x + 1, y + 1) for x, y in disc} | {(x + 2, y + 2) for x, y in disc}
    wall |= {(x, y) for x in (151, 152) for y in range(5, 20)}
    wall |= {(x, y) for x in (194, 195) for y in range(7, 17)} | {(x, 16) for x in range(180, 195)}
    wall |= {(x, 13) for x in range(198, 222)} | {(x, 20) for x in range(198, 222)}
    g = depth.ground_shadow
    floor = {(x + dx, y + dy) for dx, dy in ((1, 1), (2, 1), (3, 1)) for x, y in {(i + 178, j + 72) for i, j in oval(12, 6)}}
    floor |= {(x + 32, y) for x, y in floor}
    floor |= g(16, 98, 47, 108, 2) | g(51, 101, 60, 108, 2) | g(48, 38, 63, 46, 2)
    floor |= {(x + 164, y + 43) for x, y in oval(13, 6)}
    return wall, floor
