#!/usr/bin/env python3
"""Depth pass for the Pokemart interior: every prop redrawn as a solid seen from above (tile_depth/depth.py).

Same room, footprints, collision and behaviours as mart_interior.py; the floor, wall stripes and door mat are kept.
Palettes go from four to seven (slots 6-12) so each colour of goods has a shaded side.

    python mart_depth.py            # renders out/mart_depth.png and checks palettes
"""
import os
import sys

import mart_interior as M
from mock import Art, check, palette

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "tile_depth"))
import depth                                                           # noqa: E402
from depth import extrude, oval, ramp, ring, slab                      # noqa: E402

W, H = M.W, M.H
BASE = dict(K=M.INK, W=M.WHITE, l=M.LITE, m=M.MID, d=M.DARK)
R, r, Y, y = M.RED, (168, 48, 56), M.YEL, (208, 152, 48)
b, D, O, o = M.BLUE, M.DEEP, M.ORA, (200, 96, 40)
E, e, P, p, q = M.GRN, (56, 136, 80), M.PUR, M.LPUR, (96, 64, 160)

FLOOR, SHELL = M.PAL_FLOOR, M.PAL_SHELL
GOODS = palette(**BASE, R=R, r=r, Y=Y, O=O, E=E, b=b, D=D, s=M.SKY, C=M.CREAM, B=M.BROWN)            # machines, till
COLD_A = palette(**BASE, a=M.G1, g=M.G2, G=M.G3, R=R, r=r, Y=Y, y=y, b=b, D=D)                       # chiller, warm
COLD_B = palette(**BASE, a=M.G1, g=M.G2, G=M.G3, O=O, o=o, E=E, e=e, P=P, q=q, b=b)                  # chiller, cool
BALLS = palette(**BASE, R=R, r=r, b=b, D=D, P=P, p=p, q=q, O=O, o=o, Y=Y)
SNACK = palette(**BASE, R=R, r=r, Y=Y, y=y, E=E, e=e, b=b, D=D, C=M.CREAM, O=O)
PALETTES = {"mart_floor": FLOOR, "mart_shell": SHELL, "mart_goods": GOODS, "mart_cold_a": COLD_A,
            "mart_cold_b": COLD_B, "mart_balls": BALLS, "mart_snacks": SNACK}
WALL_SHADE = {SHELL["W"]: SHELL["l"], SHELL["l"]: SHELL["m"], SHELL["m"]: SHELL["d"], SHELL["s"]: SHELL["b"],
              SHELL["b"]: SHELL["D"]}

# ------------------------------------------------------------------ goods, lit from the top left
BALL = """
..rrrr..
.rRRRRr.
rRWWRRrK
rRWRRRrK
KrrWWrKK
dWWKKllK
.dWWllK.
..KKKK..
"""
GREAT = """
..DDDD..
.DRbbRD.
DbWWbRDK
DbWbbbDK
KDDWWDKK
dWWKKllK
.dWWllK.
..KKKK..
"""
POTION = """
.ddK..
.WlK..
.dldK.
qPPPqK
qpPPqK
qWWlqK
qWWlqK
qpPPqK
.KKKK.
"""
SUPER = M.swap(POTION, {"P": "O", "p": "Y", "q": "o"})
BAG = """
yWYWYWy
yYYYYyK
yYWWWyK
yWWRWyK
yYWWWyK
yYYYYyK
yYYYyyK
yYYyyyK
.KKKKK.
"""
BAG_R = M.swap(BAG, {"Y": "R", "y": "r", "R": "Y"})
BAG_E = M.swap(BAG, {"Y": "E", "y": "e"})
CUP = """
.ddddd.
dWWWWld
dlWWllK
dmmmmmK
RRRRRrK
WWWWllK
.RRRrK.
.RRRrK.
..KKK..
"""
CARTON = """
..dd..
.dWlK.
dWWllK
eEEEeK
eWWWeK
eWRWeK
eEEEeK
eEEeeK
.KKKK.
"""
CARTON_B = M.swap(CARTON, {"E": "b", "e": "D"})


def rows_of(text):
    return [t for t in text.split("\n") if t.strip()]


# ------------------------------------------------------------------ bottom layer
def chiller(a, x0, doors):
    """Wall of drinks coolers, 32 px tall: its own top in full, a lit fascia, glass doors, a vented plinth."""
    n = len(doors)
    for i, (pal, kinds) in enumerate(doors):
        c, x = pal, x0 + i * 16
        for yy, k in zip(range(1, 32), "dWllmWbbK"):
            a.hline(x, x + 15, yy, c[k])
        for xx in range(x + 4, x + 12, 2):                                       # lettering on the fascia
            a.put(xx, 7, c["W"])
        a.rect(x, 10, x + 15, 27, c["g"])
        for t, (shape, main, dark) in enumerate(kinds):
            y0 = 10 + t * 6
            a.hline(x, x + 15, y0, c["G"] if t else c["d"])                      # shade under the shelf above
            a.hline(x, x + 15, y0 + 4, c["l"])                                   # the shelf seen from above ...
            a.hline(x, x + 15, y0 + 5, c["W"])                                   # ... and its edge
            for j in range(3):
                bx = x + 3 + j * 4
                body = (".Wl.", "cccx", "cWWx", "cccx") if shape == "bottle" else ("Wllm", "cccx", "cWcx", "cccx")
                a.stamp({**c, "c": c[main], "x": c[dark]}, "\n".join(body), bx, y0 + 1)
        for k in range(11):                                                      # sheen, on the glass only
            for dx in (0, 1):
                px, py = x + 13 - k // 2 + dx, 11 + k
                if px < x + 16 and a.px[py][px] in (c["g"], c["G"]):
                    a.px[py][px] = c["a"]
        a.vline(x, 10, 28, c["d"]), a.vline(x + 1, 10, 27, c["l"])               # door frame and handle
        a.vline(x + 1, 17, 21, c["K"])
        a.hline(x, x + 15, 28, c["l"]), a.rect(x, 29, x + 15, 30, c["d"]), a.hline(x, x + 15, 31, c["K"])
        for vx in range(x + 3, x + 14, 3):
            a.rect(vx, 30, vx + 1, 30, c["K"])
    a.vline(x0, 2, 30, doors[0][0]["d"])
    xe = x0 + n * 16 - 1
    a.vline(xe, 2, 30, doors[-1][0]["K"]), a.vline(xe - 1, 3, 5, doors[-1][0]["m"])


def counter(a):
    """Same build as the Centre's counters: coloured top, darker lip, pale inset base. Return at the east end."""
    c, yt = SHELL, 48

    def top(x, yy):
        return c["b"]
    a.rect(48, 32, 63, 49, c["K"]), a.rect(49, 33, 62, 49, c["b"])               # return
    a.rect(0, yt, 63, 63, c["K"]), a.rect(0, 49, 62, 56, c["b"])
    a.rect(49, 48, 62, 49, c["b"])
    a.vline(49, 33, 48, c["s"]), a.hline(49, 61, 33, c["s"])
    a.hline(0, 49, 49, c["s"])
    a.vline(62, 33, 56, c["D"])
    a.rect(0, 57, 62, 58, c["D"])                                                # lip
    a.rect(0, 60, 61, 61, c["l"]), a.hline(0, 61, 62, c["m"])
    for x in range(0, 62):
        if x % 8 in (0, 1, 2):
            a.put(x, 59, c["m"])
    a.rect(59, 60, 61, 61, c["W"]), a.vline(58, 60, 61, c["m"])


def base_layer():
    a = Art(W * 16, H * 16)
    a.fill(0, 32, W * 16 - 1, H * 16 - 1, M.floor_px)
    M.wall(a, 0, W * 16 - 1)
    B_, C_ = "bottle", "can"
    A, Z = COLD_A, COLD_B
    chiller(a, 80, [(A, ((B_, "R", "r"), (C_, "Y", "y"), (B_, "b", "D"))),
                    (Z, ((C_, "E", "e"), (B_, "O", "o"), (C_, "P", "q"))),
                    (A, ((B_, "b", "D"), (C_, "R", "r"), (B_, "Y", "y"))),
                    (Z, ((C_, "O", "o"), (B_, "P", "q"), (C_, "E", "e"))),
                    (A, ((B_, "Y", "y"), (C_, "b", "D"), (B_, "R", "r"))),
                    (Z, ((C_, "P", "q"), (B_, "E", "e"), (C_, "O", "o")))])
    counter(a)
    f = FLOOR                                                                    # entrance mat, as before
    a.rect(97, 131, 126, 143, f["D"]), a.rect(98, 132, 125, 143, f["b"]), a.frame(100, 134, 123, 146, f["s"])
    a.rect(98, 132, 125, 132, f["s"])
    # things on the wall shade it
    disc = {(20 + i, 10 + j) for i, j in oval(11, 11)}
    cells = {(i + 1, j + 1) for i, j in disc} | {(i + 2, j + 2) for i, j in disc}
    for x0, x1, y0 in ((15, 16, 15), (47, 48, 15), (79, 79, 10), (206, 207, 13)):
        cells |= {(x, yy) for x in range(x0, x1 + 1) for yy in range(y0, 31)}
    depth.darken(a, 0, 0, cells, WALL_SHADE)
    # floor: under the wall, the counter and each solid, all in one go
    cells = {(x, yy) for x in range(W * 16) for yy in range(32, 36)}
    cells |= {(x, yy) for x in range(0, 66) for yy in range(64, 67)} | {(x, yy) for x in (64, 65, 66) for yy in range(36, 66)}
    for x0, y0, x1, y1 in ((80, 72, 127, 95), (144, 72, 191, 95), (160, 115, 191, 127), (65, 117, 78, 127)):
        cells |= depth.ground_shadow(x0, y0, x1, y1)
    depth.darken(a, 0, 0, cells, M.SHADE)
    return a


# ------------------------------------------------------------------ top layer
def cols(pal, keys):
    return [pal[k] for k in keys]


def gondola(a, c, x, y0, tier1, tier2, dither):
    """Double-sided shelf run, 48x32: 8 rows of top with the back panel's ridge, then two tiers set back in shade."""
    with depth.dithered() if dither else _flat():
        extrude(a, x, y0, slab(48, 9), 23, cols(c, "Wlm") if dither else cols(c, "l"), cols(c, "l"), c["d"], c["K"],
                lip=c["W"])
    if not dither:                                                               # flat: each side of the ridge lit once
        a.hline(x + 1, x + 46, y0 + 1, c["W"]), a.hline(x + 1, x + 46, y0 + 3, c["m"])
    a.hline(x + 1, x + 46, y0 + 4, c["d"]), a.hline(x + 1, x + 46, y0 + 5, c["W"])          # ridge of the back panel
    a.hline(x + 1, x + 46, y0 + 9, c["d"])
    for t, goods in enumerate((tier1, tier2)):
        top = y0 + 10 + t * 10
        a.rect(x + 2, top, x + 45, top + 8, c["m"])
        a.rect(x + 2, top, x + 45, top + 1, c["d"])                              # shade of the shelf above
        a.rect(x + 2, top + 6, x + 45, top + 7, c["l"])                          # the shelf itself, from above
        a.hline(x + 1, x + 46, top + 8, c["W"])
        a.vline(x + 2, top, top + 7, c["d"])
        gx = x + 24 - (sum(len(rows_of(g)[0]) + 1 for g in goods) - 1) // 2         # centred on the shelf
        for g in goods:
            rr = rows_of(g)
            a.stamp(c, g, gx, top + 8 - len(rr))
            gx += len(rr[0]) + 1
        a.hline(x + 1, x + 46, top + 9, c["d"]) if t == 0 else None
    a.hline(x + 1, x + 46, y0 + 28, c["W"])
    a.rect(x + 1, y0 + 29, x + 46, y0 + 30, c["d"]), a.hline(x + 1, x + 46, y0 + 29, c["m"])
    a.vline(x + 46, y0 + 9, y0 + 30, c["m"])


class _flat:
    def __enter__(self):
        pass

    def __exit__(self, *_):
        pass


def back_shelf(a, x, ball, potion):
    """Low cabinet behind the counter: a ball on display on its top, potions on the shelf below."""
    c = BALLS
    extrude(a, x + 1, 12, slab(14, 8), 12, cols(c, "Wl"), cols(c, "lm"), c["d"], c["K"], lip=c["W"])
    for i in range(7):
        a.put(x + 5 + i, 18, c["m"])                                             # the ball's own shadow
    a.stamp(c, ball, x + 4, 10)
    a.rect(x + 2, 20, x + 13, 29, c["m"]), a.rect(x + 2, 20, x + 13, 21, c["d"])
    a.rect(x + 2, 27, x + 13, 28, c["l"]), a.hline(x + 2, x + 13, 29, c["W"])
    a.stamp(c, potion, x + 2, 20), a.stamp(c, potion, x + 8, 20)


def clock(a, x, y0):
    c = GOODS
    m = oval(11, 11)
    for i, j in m:
        a.put(x + i, y0 + j, c["W"])
    inner = m - ring(m)
    for i, j in ring(inner):
        a.put(x + i, y0 + j, c["m"] if i + j < 10 else c["l"])                   # the rim's shade falls inside
    for i, j in ring(m):
        a.put(x + i, y0 + j, c["d"] if i + j < 10 else c["K"])
    a.vline(x + 5, y0 + 3, y0 + 5, c["K"]), a.hline(x + 5, x + 7, y0 + 5, c["R"])
    for i, j in ((5, 2), (8, 5), (5, 8), (2, 5)):
        a.put(x + i, y0 + j, c["d"])


def frozen_drinks(a, x):
    """Two slush drums on a low cabinet, against the back wall (16x32)."""
    c = GOODS
    extrude(a, x + 1, 16, slab(14, 7), 9, cols(c, "Wl"), cols(c, "Wlm"), c["d"], c["K"], lip=c["W"])
    a.rect(x + 2, 25, x + 13, 26, c["b"]), a.hline(x + 2, x + 5, 25, c["s"]), a.rect(x + 12, 25, x + 13, 26, c["D"])
    a.rect(x + 2, 29, x + 13, 30, c["m"]), a.hline(x + 2, x + 13, 30, c["d"])
    a.hline(x + 3, x + 12, 21, c["d"])                                           # drip tray
    for bx, lit, main, dk in ((x + 1, "s", "b", "D"), (x + 8, "O", "R", "r")):
        extrude(a, bx, 4, oval(7, 4), 13, cols(c, "lm"), [c[lit], c[main], c[dk]], c["d"], c["K"], lip=c["m"])
        a.hline(bx + 1, bx + 5, 8, c["K"]), a.hline(bx + 1, bx + 4, 9, c["W"]), a.put(bx + 5, 9, c["l"])
        a.vline(bx + 2, 11, 14, c["W"])
        a.rect(bx + 2, 17, bx + 4, 18, c["l"]), a.put(bx + 3, 19, c["K"]), a.hline(bx + 2, bx + 4, 18, c["d"])


def magazine_rack(a, x):
    """Stepped rack: each row of covers leans back behind a lip."""
    c = SNACK
    extrude(a, x + 1, 7, slab(30, 5), 20, cols(c, "l"), cols(c, "lm"), c["d"], c["K"], lip=c["W"])
    covers = (("R", "r", "Y"), ("b", "D", "W"), ("E", "e", "Y"), ("Y", "y", "R"),
              ("O", "y", "W"), ("Y", "y", "b"), ("b", "D", "R"), ("R", "r", "W"))
    for t in range(2):
        y0 = 12 + t * 9
        a.rect(x + 2, y0, x + 29, y0 + 8, c["d"])
        for i in range(4):
            main, dk, spot = (c[k] for k in covers[t * 4 + i])
            mx = x + 2 + i * 7
            a.rect(mx + 1, y0 + 1, mx + 5, y0 + 6, main), a.vline(mx + 6, y0 + 2, y0 + 6, dk)
            a.hline(mx + 1, mx + 5, y0 + 1, c["W"])
            a.rect(mx + 2, y0 + 3, mx + 4, y0 + 5, spot), a.put(mx + 4, y0 + 5, dk)
        a.hline(x + 2, x + 29, y0 + 7, c["W"]), a.hline(x + 2, x + 29, y0 + 8, c["m"])


def atm(a, x):
    c = SHELL
    extrude(a, x + 1, 7, slab(14, 7), 18, cols(c, "s"), cols(c, "sbD"), c["D"], c["n"], lip=c["W"])
    a.rect(x + 3, 9, x + 12, 10, c["b"]), a.hline(x + 4, x + 11, 9, c["D"])      # vent in the top
    a.rect(x + 4, 14, x + 11, 29, c["b"])
    a.rect(x + 3, 15, x + 11, 20, c["n"]), a.rect(x + 4, 16, x + 10, 19, c["a"])
    a.hline(x + 4, x + 10, 16, c["G"]), a.hline(x + 5, x + 8, 18, c["g"]), a.put(x + 4, 19, c["W"])
    a.hline(x + 2, x + 13, 21, c["n"])
    a.rect(x + 2, 22, x + 13, 24, c["l"]), a.hline(x + 2, x + 13, 22, c["W"])    # keypad ledge, sticking out
    for kx in (x + 4, x + 6, x + 8):
        a.put(kx, 23, c["d"])
    a.rect(x + 10, 23, x + 11, 23, c["Y"])
    a.hline(x + 2, x + 13, 25, c["d"]), a.hline(x + 2, x + 13, 26, c["D"])       # its edge and shadow
    a.hline(x + 5, x + 10, 28, c["n"]), a.hline(x + 5, x + 10, 29, c["s"])


def warmer(a, x, y0):
    """Hot bun case: red hood with its top showing, glass front, two racks."""
    c = GOODS
    extrude(a, x, y0, slab(14, 6), 12, cols(c, "R"), cols(c, "lm"), c["r"], c["K"], lip=c["r"])
    a.hline(x + 2, x + 11, y0 + 1, c["O"]), a.put(x + 1, y0 + 2, c["O"])
    a.rect(x + 5, y0 + 2, x + 8, y0 + 3, c["C"]), a.put(x + 8, y0 + 3, c["O"])
    a.rect(x + 1, y0 + 6, x + 12, y0 + 14, c["O"]), a.hline(x + 1, x + 12, y0 + 6, c["Y"])
    for sy in (y0 + 7, y0 + 11):
        for bx in (x + 1, x + 7):
            a.stamp(c, ".WWW.\nWWWCC\nCCCCO" if bx == x + 7 else ".WWWC.\nWWWWCC\nCCCCCO", bx, sy)
        a.hline(x + 1, x + 12, sy + 3, c["B"])
    a.vline(x + 12, y0 + 6, y0 + 14, c["r"])
    a.hline(x + 1, x + 12, y0 + 15, c["W"]), a.hline(x + 1, x + 12, y0 + 16, c["m"])


# Faces the clerk: we see the monitor's back, with the customer's price read-out, and the keys beside it.
TILL = """
.DDDDDDD.....
DsssssssK....
DsssssssK....
DbbbbbbDKddd.
DbKKKKbDKWWlK
DbKEEKbDKKKlK
DbKKKKbDKWWlK
DbbbbbbDKKKlK
KDDDDDDKKWWlK
dlKddKmmmWWlK
dWWddlWWWWWlK
dWWWWWWWWWWmK
dmmmmmmmmmmdK
.KKKKKKKKKKK.
"""


def coffee(a, x, y0):
    c = GOODS
    extrude(a, x, y0, slab(12, 7), 11, cols(c, "Wl"), cols(c, "lmd"), c["d"], c["K"], lip=c["W"])
    for i, j in oval(6, 4):                                                      # bean hopper
        a.put(x + 3 + i, y0 + 1 + j, c["K"] if (i, j) in ring(oval(6, 4)) else c["B"])
    a.rect(x + 2, y0 + 8, x + 7, y0 + 15, c["K"])
    a.rect(x + 4, y0 + 8, x + 5, y0 + 9, c["d"]), a.rect(x + 3, y0 + 11, x + 5, y0 + 14, c["W"])
    a.hline(x + 3, x + 5, y0 + 11, c["B"]), a.vline(x + 6, y0 + 12, y0 + 14, c["l"])
    a.put(x + 9, y0 + 9, c["R"]), a.put(x + 9, y0 + 11, c["E"]), a.hline(x + 2, x + 7, y0 + 15, c["m"])


def freezer(a, x, y0):
    """Chest freezer, 32x16: sunk glass lids with the ice creams below, then a short front."""
    for xx in range(x, x + 32):
        c, lx = (COLD_A, xx - x) if xx < x + 16 else (COLD_B, xx - x)
        for j, k in enumerate("dWKggggggGlmWblK"):
            a.put(xx, y0 + j, c[k])
        a.put(xx, y0 + 12, c["W"]), a.put(xx, y0 + 13, c["b"]), a.put(xx, y0 + 14, c["m"])
        if lx in (0, 31):
            for j in range(1, 15):
                a.put(xx, y0 + j, c["d" if lx == 0 else "K"])
        if lx in (1, 15, 16, 30):                                                # frame round each lid
            for j in range(1, 11):
                a.put(xx, y0 + j, c["W" if lx in (1, 16) else "l"])
    for lid, (c, ks) in enumerate(((COLD_A, ("Rr", "Yy", "bD")), (COLD_B, ("Oo", "Ee", "Pq")))):
        for i, (main, dk) in enumerate(ks):
            for row in (0, 1):
                bx, by = x + 3 + lid * 15 + i * 4, y0 + 4 + row * 3
                mm, dd = (main, dk) if row == 0 else ks[(i + 1) % 3]
                a.rect(bx, by, bx + 2, by + 1, c[mm]), a.put(bx, by, c["W"])
                a.hline(bx, bx + 2, by + 2, c[dd]) if row == 0 else None
        for k in range(5):                                                       # sheen across the glass
            px, py = x + 12 + lid * 15 - k, y0 + 3 + k
            a.put(px, py, c["a"])
    for lid, c in ((0, COLD_A), (1, COLD_B)):
        a.hline(x + 6 + lid * 15, x + 9 + lid * 15, y0 + 10, c["d"])             # handles
    a.put(x, y0, None), a.put(x + 31, y0, None), a.put(x, y0 + 15, None), a.put(x + 31, y0 + 15, None)


def baskets(a, x, y0):
    """Stack of shopping baskets: you look down into the top one."""
    c = FLOOR
    extrude(a, x, y0, slab(14, 9), 6, cols(c, "b"), cols(c, "b"), c["D"], c["n"], lip=c["s"])
    a.frame(x + 1, y0 + 1, x + 12, y0 + 7, c["s"])
    a.rect(x + 2, y0 + 2, x + 11, y0 + 6, c["D"]), a.hline(x + 2, x + 11, y0 + 2, c["n"])
    a.vline(x + 2, y0 + 2, y0 + 6, c["n"])
    for i in range(4, 11, 3):
        a.vline(x + i, y0 + 4, y0 + 6, c["b"])
    a.hline(x + 3, x + 10, y0 + 5, c["W"]), a.put(x + 2, y0 + 4, c["W"]), a.put(x + 11, y0 + 4, c["W"])     # handle
    for yy in (y0 + 9, y0 + 11, y0 + 13):                                        # the rims stacked below
        a.hline(x + 1, x + 12, yy, c["D"])
    a.vline(x + 12, y0 + 9, y0 + 13, c["D"])


def top_layer(dither=False):
    a = Art(W * 16, H * 16)
    back_shelf(a, 0, BALL, POTION), back_shelf(a, 32, GREAT, SUPER)
    clock(a, 20, 10)
    frozen_drinks(a, 64), magazine_rack(a, 176), atm(a, 208)
    warmer(a, 1, 37)
    a.stamp(GOODS, TILL, 33, 42)
    coffee(a, 50, 28)
    a.stamp(BALLS, BALL, 52, 47)
    a.stamp(GOODS, "dddddddd\ndKKKKKKD\ndKRRRRKD\nDDDDDDDD", 20, 51)              # scanner plate
    gondola(a, BALLS, 80, 64, [BALL, BALL, BALL, GREAT, GREAT], [POTION, POTION, POTION, SUPER, SUPER, SUPER], dither)
    gondola(a, SNACK, 144, 64, [BAG, BAG_R, BAG_E, BAG, BAG_R], [CUP, CUP, CARTON, CARTON, CARTON_B], dither)
    freezer(a, 160, 112), baskets(a, 65, 112)
    return a


def build(dither=False):
    return dict(base=base_layer(), top=top_layer(dither), palettes=PALETTES, size=(W, H))


if __name__ == "__main__":
    from PIL import Image
    for d in (False, True):
        m = build(d)
        check({"base": m["base"], "top": m["top"]}, PALETTES, "mart depth" + (" dithered" if d else ""))
    m = build()
    im = Image.new("RGBA", (W * 16, H * 16))
    im.alpha_composite(m["base"].image()), im.alpha_composite(m["top"].image())
    im.convert("RGB").save(sys.argv[1] if len(sys.argv) > 1 else os.path.join(os.path.dirname(os.path.abspath(__file__)), "out", "mart_depth.png"))
