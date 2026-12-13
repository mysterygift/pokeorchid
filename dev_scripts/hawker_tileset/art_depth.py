"""Depth pass for the hawker centre: furniture, counters and kitchen props redrawn in the 3/4 top-down view.

Each solid is its own footprint pulled upwards (extrude): the top face is drawn in full, the side below it, and the
outline takes a darker shade of whatever it borders, lighter along the top and left. Light comes from the top left;
contact shadows fall right and down and live in the bottom layer, in the floor's or the steel's own colours.

The solids themselves (extrude, oval, ramp ...) are shared: dev_scripts/tile_depth/depth.py.
redraw(defs) swaps art into export_tileset's metatile list by label. Labels, order (ids), behaviours and layer
types are never touched. Shading is flat everywhere except the dining tables, which are dithered (the owner's pick). The signboards, menu boards and pillar plates are left alone: the owner likes them.
"""
import os
import sys

import kit
from kit import Art, art, FLOOR, SHELL, FURN, P1, P2, P3, P4
import art_shell as S

sys.path.insert(0, os.path.join(kit.ROOT, "dev_scripts", "tile_depth"))
import depth                                                           # noqa: E402
from depth import CUTS, extrude, oval, ramp, ring, slab                # noqa: E402

DARKER = {SHELL["W"]: SHELL["l"], SHELL["l"]: SHELL["M"], SHELL["M"]: SHELL["d"], SHELL["d"]: SHELL["o"],
          SHELL["C"]: SHELL["c"], SHELL["c"]: SHELL["x"], SHELL["t"]: SHELL["T"], SHELL["T"]: SHELL["e"], **S.SHADE}


def shadow(a, ox, oy, mask):
    """darken the bottom layer under mask, one step"""
    return depth.darken(a, ox, oy, mask, DARKER)


# ------------------------------------------------------------------ furniture (palette 8 over the dining floor)
def dining(*shadows):
    f = S.floor(S.dining_px)
    cells = set()
    for ox, oy, mask in shadows:
        cells |= {(x + ox, y + oy) for x, y in mask}
    return shadow(f, 0, 0, cells)


def stool(main, lit, dk, edge):
    """round seat: flat top with a lit rolled rim, a 2 px side in shade, then the pole and foot"""
    a, F = Art(), FURN
    extrude(a, 4, 11, oval(8, 3), 1, [F["l"], F["M"]], [F["M"], F["d"]], F["d"], F["K"])
    for y in (10, 11, 12):
        for x, c in zip(range(6, 10), "dlMK" if y > 10 else "KddK"):
            a.put(x, y, F[c])
    m = oval(12, 8)
    extrude(a, 2, 0, m, 2, [F[main]], [F[dk]], F[dk], F[edge], lip=F[lit])
    for x, y in ring(m):                                                         # the rim, lit at the back left
        if y < 7 and x + y < 10 and (x, y) not in ring({(i, j + k) for i, j in m for k in range(3)}):
            a.put(2 + x, y, F[lit])
    for x, y in oval(10, 6):                                                     # the cushion's own shading
        c = ramp((x + 2 * y) / 19, x, y, [F[lit], F[main], F[dk]], (.2, .78), .12)
        if (x, y + 1) in oval(10, 6) or c != F[lit]:
            a.put(3 + x, 1 + y, c)
    a.put(5, 2, F["W"]), a.put(6, 2, F["W"])
    return a


def round_table():
    a, F = Art(), FURN
    extrude(a, 3, 11, oval(10, 4), 1, [F["l"], F["M"]], [F["M"], F["d"]], F["d"], F["K"])
    side = lambda: [F["t"], F["T"], F["e"]]                                                  # noqa: E731
    return extrude(a, 0, 0, oval(16, 11), 3, [F["W"], F["W"], F["l"]], side(), F["d"], F["K"], lip=F["M"])


def long_table(part):
    """top seen in full (10 rows), a 2 px teal edge, then short legs in its shadow"""
    a, F = Art(), FURN
    for y in range(13):
        for x in range(16):
            
            if y == 0:
                c = "d"
            elif y == 12:
                c = "K"
            elif y in (10, 11):
                c = "T" if y == 10 else "e"
            elif y == 9:
                c = "M"
            else:
                streak = part == "m" and x + y in (10, 11, 12, 15)                                 # laminate sheen
                c = "l" if y == 8 or (streak and 2 <= y <= 6) else "W"
                if depth.DITHER and ((y == 7 and x % 2) or (y == 6 and x % 4 == 0)):
                    c = "l"
            a.put(x, y, F[c])
    if part == "l":
        for y in range(1, 12):
            a.put(0, y, F["d"])
        a.put(0, 0, None), a.put(0, 12, None), a.put(1, 10, F["t"]), a.put(1, 11, F["T"])
    if part == "r":
        for y in range(1, 12):
            a.put(15, y, F["K"])
            if y < 9:
                a.put(14, y, F["l"])
        a.put(15, 0, None), a.put(15, 12, None), a.put(14, 10, F["e"])
    if part != "m":
        x = 2 if part == "l" else 10
        a.rect(x, 13, x + 3, 15, F["M"]), a.rect(x, 13, x, 14, F["l"]), a.rect(x + 3, 13, x + 3, 15, F["K"])
        a.rect(x, 13, x + 2, 13, F["d"]), a.rect(x, 15, x + 3, 15, F["K"])
    return a


BOWL = """
..dddd..
.dOROYd.
dlOOOROK
dWlOOlMK
.dWllMK.
..KKKK..
"""
PLATE = """
..ddddd..
.dWWWWld.
dWWccBBlK
dWRcWOBlK
.dlWWllK.
..KKKKK..
"""
CUP = """
.dd.
dBBd
KBBK
KWlK
.KK.
"""
TISSUE = """
.ddddd
dWTTlK
dWWWlK
deTTeK
.KKKKK
"""
STICKS = """
.dd.
dpOK
dpOK
dMdK
.KK.
"""


def furn(text, subs=None):
    rows = [r for r in text.split("\n") if r]
    return art(FURN, text, w=max(map(len, rows)), subs=subs)


def set_table(t, *things):
    """tableware on a top, each with a 1 px shadow on the laminate"""
    t = t.copy()
    for piece, x, y in things:
        for j in range(piece.h):
            for i in range(piece.w):
                if piece.px[j][i] is not None and 0 <= x + i + 1 < 16 and 0 <= y + j < 9:
                    if t.px[y + j][x + i + 1] in (FURN["W"], FURN["l"]):
                        t.px[y + j][x + i + 1] = FURN["M"]
        t.blit(piece, x, y)
    return t


def tray_return():
    """rack seen from above: steel top with trays left on it, three open shelves below"""
    a, F = Art(16, 32), FURN
    for x in (1, 11):
        a.rect(x, 29, x + 2, 30, F["K"])
        a.put(x + 1, 29, F["M"])
    top = slab(14, 9)
    extrude(a, 1, 1, top, 20, [F["l"]], [F["M"]], F["d"], F["K"], lip=F["W"])
    a.rect(3, 3, 12, 7, F["e"]), a.rect(3, 2, 12, 6, F["T"]), a.rect(3, 2, 12, 2, F["t"]), a.rect(3, 2, 3, 6, F["t"])
    a.rect(5, 4, 10, 5, F["e"])
    for y0, lit, main, dk in ((10, "t", "T", "e"), (17, "p", "O", "o")):
        a.rect(3, y0, 12, y0 + 5, F["K"])                                       # the dark inside
        a.rect(4, y0 + 1, 12, y0 + 2, F[main]), a.rect(4, y0 + 1, 11, y0 + 1, F[lit])     # top tray, from above
        a.rect(4, y0 + 3, 12, y0 + 3, F[dk]), a.rect(4, y0 + 4, 12, y0 + 4, F[main])       # the stack's edges
        a.rect(2, y0 + 6, 13, y0 + 6, F["l"])
        a.rect(13, y0, 13, y0 + 5, F["d"])
    a.rect(3, 24, 12, 27, F["K"])
    for x in (3, 8):                                                             # bowls on the bottom shelf
        a.rect(x, 25, x + 4, 25, F["W"]), a.rect(x, 26, x + 4, 26, F["l"]), a.rect(x + 1, 27, x + 3, 27, F["M"])
    for y in range(22, 30):
        a.put(1, y, F["d"]), a.put(2, y, F["l"]), a.put(13, y, F["d"]), a.put(14, y, F["K"])
    a.rect(2, 28, 13, 28, F["l"]), a.rect(2, 29, 13, 29, F["K"])
    return a


def bin_():
    a, F = Art(), FURN
    extrude(a, 3, 5, slab(10, 5), 5, [F["T"]], [F["t"], F["T"], F["e"]], F["e"], F["K"])
    extrude(a, 2, 0, slab(12, 7, 2), 2, [F["t"], F["T"], F["T"]], [F["T"], F["T"], F["e"]], F["e"], F["K"], lip=F["t"])
    a.rect(5, 2, 10, 4, F["K"]), a.rect(5, 4, 10, 4, F["d"]), a.rect(6, 3, 10, 3, F["e"])
    for x, y in ((7, 11), (8, 11), (6, 12), (9, 12), (7, 13), (8, 13)):
        a.put(x, y, F["W"])
    return a


BASIN = """
......dddd......
.....dWllMK.....
.....dK.dlK.....
..dddddddlKddd..
.dWWWWWWdlKWWlK.
.dWMddddddKdMlK.
.dWddMMMMMMMMlK.
.dWdMMllllllMlK.
.dWWMMMllllMWlK.
.dlWWWWWWWWWllK.
.dlllllllllMMMK.
..KMMMMMMMMddK..
...dWllllMMdK...
...dWllllMMdK...
...dlMMMMddKK...
....KKKKKKKK....
"""


def palm():
    """the same leaves; the pot gets a rim you can see into"""
    a = S.POTTED_PALM.copy()
    a.blit(art(FLOOR, """
..DDDDDDD..
.DtEEEEETE.
.DtTTTTTDE.
..DtTTTDE..
..DtTTTDE..
...DTTDE...
...EEEEE...
""", w=11), 3, 9)
    for y in range(11):                                                          # leaves hang over the rim
        for x in range(16):
            if S.POTTED_PALM.px[y][x] is not None and S.POTTED_PALM.px[y][x] != FLOOR["K"] and y < 10:
                a.px[y][x] = S.POTTED_PALM.px[y][x]
    return a


def roof_pillar():
    """column cut where the roof starts, so its square top shows"""
    a, P = Art(16, 32), SHELL
    extrude(a, 3, 20, slab(10, 5), 3, [P["l"]], [P["W"], P["l"], P["M"]], P["d"], P["K"])
    a.rect(4, 8, 11, 24, P["l"])
    for y in range(8, 25):
        for x, c in zip(range(4, 12), "dWlllMMK"):
            a.put(x, y, P[c])
    for y in (20, 21, 22, 23):
        for x, c in zip(range(4, 12), "etTTTTeK" if y > 20 else "dttTTTeK"):
            a.put(x, y, P[c])
    extrude(a, 3, 3, slab(10, 6), 2, [P["W"], P["l"], P["l"]], [P["l"], P["M"], P["d"]], P["d"], P["K"], lip=P["W"])
    return a


# ------------------------------------------------------------------ stall shell (palette 7, bottom layer)
def counter(stripe=False):
    a, P = Art(), SHELL
    for y, c in enumerate("dWlllllllWKMMMdK"):
        a.rect(0, y, 15, y, P[c])
    for y in range(11, 15):
        a.put(0, y, P["l"]), a.put(15, y, P["d"])
    a.rect(0, 8, 15, 8, P["M"])
    return a


def vcounter(part, side):
    a = S.vcounter(part, "W")
    P = SHELL
    for y in range(16):
        a.px[y][0] = P["d"]
    if part == "top":
        a.rect(0, 0, 15, 0, P["d"])
    if part == "mid":
        a.rect(3, 4, 12, 11, P["l"])
        extrude(a, 2, 3, slab(11, 8), 1, [P["T"]], [P["e"]], P["e"], P["K"])
        a.rect(4, 4, 10, 4, P["t"]), a.rect(3, 5, 3, 8, P["t"])
        a.blit(art(P, """
.dddd.
dWWllK
dWllMK
.KKKK.
""", w=6), 5, 5)
        for y in range(5, 12):
            if a.px[y][13] == P["M"]:
                a.px[y][13] = P["d"]
    if part == "bot":
        for y, c in enumerate("WKMMMdK"):
            a.rect(0, 9 + y, 15, 9 + y, P[c])
        for y in range(11, 15):
            a.put(0, y, P["l"]), a.put(15, y, P["d"])
    return a.hflip() if side == "E" else a


def bench(h=5, x0=0, x1=15, y0=4, floor=None):
    """steel prep table on the kitchen floor: top face, rolled front edge, drawers"""
    a, P = floor or S.kitchen_floor(), SHELL
    a.rect(x0, y0, x1, 14, P["l"]), a.rect(x0, y0, x1, y0, P["W"]), a.rect(x0, y0, x0, 14, P["W"])
    a.rect(x1, y0 + 1, x1, 14, P["d"])
    a.rect(x0 + 1, 10, x1 - 1, 10, P["W"]), a.rect(x0, 11, x1, 11, P["K"])
    for y in (12, 13):
        a.rect(x0, y, x1, y, P["M"]), a.put(x0, y, P["l"]), a.put(x1, y, P["d"])
    a.rect(x0, 14, x1, 14, P["d"]), a.rect(x0, 15, x1, 15, P["K"])
    for x in (x0 + 3, x1 - 5):
        a.rect(x, 12, x + 2, 12, P["d"])
    return a


def wall_shelf():
    a, P = S.back_wall(), SHELL
    for y, c in ((8, "x"), (9, "W"), (10, "l"), (11, "l"), (12, "d"), (13, "x")):
        a.rect(0, y, 15, y, P[c])
    return a


WALL_BOWLS = """
................
................
..ddddd.........
.dWWWWlK........
.dlMMMlK.ddddd..
.KWWWllKdttttTK.
.dlllMMKdTeeeTK.
.KWWWllKKttTTeK.
.dlllMMKdTTTeeK.
.KWWWllKKttTTeK.
..KMMdK..KTeeK..
...KKK....KKK...
"""
WALL_UTENSILS = """
................
dddddddddddddddd
WWWWWWWWWWWWWWWW
KKKKKKKKKKKKKKKK
..d..d...d...d..
..d.dldK.d..dlMK
..d.dlMK.d..dlMK
..d.dlMK.d..dlMK
.dlKdMMKdWK.dMMK
dWMK.KKdWlMK.KK.
dlMK...dllMK....
.KK....dMMdK....
........KKK.....
"""


# ------------------------------------------------------------------ stalls
def st(leg, text, subs=None, anchor="top"):
    return art(leg, text, h=16, subs=subs, anchor=anchor)


def pan(a, leg, x, y, w, d, h, food, spots=()):
    """steel pot: rim, the food inside it, round body. food: colours lit to dark"""
    m = oval(w, d)
    inner = m - ring(m)
    deep = inner - {(i, j) for i, j in inner if (i, j - 1) not in inner}

    def top(i, j):
        if (i, j) not in deep:
            return leg["K"]                                                     # the far wall's inside, in shade
        return leg[ramp((i + j * 1.5) / (w + d * 1.5), i, j, food, CUTS[len(food)], 0.09 if w >= 10 else 0)]
    extrude(a, x, y, m, h, top, [leg["W"], leg["l"], leg["d"]], leg["d"], leg["K"])
    for i, j in ring(m):                                                         # rim stands proud, lit
        a.put(x + i, y + j, leg["W" if j <= d // 2 and i < w * .7 else "l"])
    for i, j, c in spots:
        a.put(x + i, y + j, leg[c])
    return a, [(x + i, y + j + h) for i, j in m]


def cast(b, cells, dx=1, dy=1):
    return shadow(b, 0, 0, {(x + dx, y + dy) for x, y in cells} | set(cells))


def plate(a, leg, x, y, w, d):
    m = oval(w, d)
    extrude(a, x, y, m, 1, lambda i, j: leg["W"], [leg["l"], leg["l"], leg["d"]], leg["d"], leg["K"], lip=leg["l"])
    return [(x + i, y + j + 1) for i, j in m]


def rice_pot(leg, band):
    a = Art()
    _, cells = pan(a, leg, 2, 1, 12, 6, 8, ["W", "W", "c"], [(4, 2, "W"), (7, 3, "c"), (5, 3, "c")])
    for x in range(3, 13):                                                       # painted band follows the curve
        y = 1 + max(j for i, j in oval(12, 6) if i == x - 2) + 4
        a.put(x, y, leg[band])
    for x, s in ((0, 1), (14, -1)):
        a.rect(x, 6, x + 1, 6, leg["l"]), a.rect(x, 7, x + 1, 7, leg["K"])
    return a, cells


def wok(leg, food, spots, flame, hot):
    a, b = Art(), S.kitchen_floor()
    P = SHELL
    b.rect(2, 8, 13, 14, P["M"]), b.rect(2, 8, 2, 14, P["l"]), b.rect(13, 8, 13, 14, P["d"])
    b.rect(3, 8, 12, 9, P["N"]), b.rect(2, 10, 13, 10, P["W"]), b.rect(2, 11, 13, 11, P["K"])
    b.rect(2, 14, 13, 14, P["d"]), b.rect(2, 15, 13, 15, P["K"]), b.rect(7, 12, 8, 13, P["K"]), b.put(7, 12, P["W"])
    b.rect(14, 10, 14, 15, P["o"])
    for x in (3, 5, 8, 10, 12):
        a.put(x, 9, leg[flame]), a.put(x, 8, leg[hot])
    m = oval(14, 8)
    extrude(a, 1, 0, m, 1, [leg["n"]], [leg["n"]], leg["K"], leg["n"])
    for i, j in ring(m):
        if j < 4 and i < 10:
            a.put(1 + i, j, leg["l"])
        elif j < 5:
            a.put(1 + i, j, leg["d"])
    f = oval(10, 5)
    for i, j in f:
        a.put(3 + i, 2 + j, leg[ramp((i + 2 * j) / 18, i, j, food, CUTS[len(food)])])
    for i, j, c in spots:
        a.put(i, j, leg[c])
    a.rect(0, 3, 0, 4, leg["K"]), a.rect(15, 3, 15, 4, leg["K"])
    return a, b


def drums(a, leg, specs, w=4, d=3, h=4):
    """little cans / jars / glasses: (x, y, top colour, side colours lit to dark, dark outline)"""
    cells = []
    for x, y, top, side, edge, dk in specs:
        m = slab(w, d, 1)
        extrude(a, x, y, m, h, [leg[top]], [leg[c] for c in side], leg[edge], leg[dk])
        for i, j in m:                                                           # lids have no outline on top
            a.put(x + i, y + j, leg[top])
        cells += [(x + i, y + j + h) for i, j in m]
    return cells


def stall_art():
    """{stall: {key: (top, shadow cells or None, bottom or None)}}"""
    out = {}

    # ---- curry (P1: a A h, g G j, b B Y m c)
    L = P1
    k = bench()
    a = Art()
    _, c1 = pan(a, L, 0, 1, 8, 5, 3, ["h", "A", "A"], [(3, 2, "m"), (5, 3, "m")])
    _, c2 = pan(a, L, 8, 1, 8, 5, 3, ["c", "Y", "Y"], [(3, 2, "c"), (5, 3, "B")])
    kl = (a, cast(k, c1 + c2))
    rp, cells = rice_pot(L, "A")
    kr = (rp, cast(S.kitchen_floor(), cells))
    cabl = st(L, """
ddddddddddddddd.
dWWWWWWWWWWWWWlK
dWaaaadbbbbdgglK
dlAhAAdYYcYdGjdK
dlAAmAdYcYYdjGdK
dlhAAAdYYBYdGGdK
dlWWWWWWWWWWWWdK
dldddddddddddddK
.KKKKKKKKKKKKKK.
""")
    cabr = Art()
    cabr.blit(st(L, """
................
.BBBBB..........
BcYcYcb.........
BYcYcYb.........
BcYcYcb.........
BbbbbbK.........
BcYYYbK.........
BYYYYbK.........
.KKKKK..........
"""))
    _, c = pan(cabr, L, 7, 0, 9, 6, 3, ["h", "A", "A"], [(4, 2, "m"), (6, 3, "m"), (3, 3, "h")])
    out["Curry"] = dict(kit_l=kl, kit_r=kr, cab_l=(cabl, None), cab_r=(cabr, c + [(x, 8) for x in range(1, 7)]))

    # ---- hokkien mee (P2: yellow a A h, green g G j, o c r p n)
    L = P2
    noodles = [(5, 3, "h"), (7, 3, "h"), (9, 4, "p"), (8, 3, "p"), (6, 5, "h"), (10, 3, "h"), (5, 4, "a"), (8, 5, "a"),
               (11, 4, "a"), (9, 5, "h")]
    k = bench()
    a = Art()
    c = []
    for x, food, dk in ((0, "p", "r"), (8, "c", "o")):
        extrude(a, x, 1, slab(8, 7), 1, [L["K"]], [L["l"]], L["d"], L["K"], lip=L["l"])
        a.rect(x + 1, 2, x + 6, 2, L["W"])
        for i in range(1, 6):
            for j in range(3):
                a.put(x + i, 3 + j, L["W" if (i + j) % 3 == 0 else food] if (2 * i + j) % 5 else L[dk])
        c += [(x + i, 8) for i in range(1, 7)]
    out["HokkienMee"] = dict(kit_l=wok(L, ["h", "A", "A"], noodles, "r", "h"), kit_r=(a, cast(k, c)))
    a = Art()
    c = plate(a, L, 0, 0, 15, 8)
    a.blit(st(L, """
................
....hhAhhA......
...hAAhpprAa....
...AhAAppAhAaG..
...AAhAAAhAAgGj.
....aAAhAAaaG...
......aaaa......
"""))
    out["HokkienMee"]["cab_l"] = (a, c)
    a = Art()
    a.blit(st(L, """
..dddddd........
.dWWWWWWd.......
dWWllllWWK......
dlWWWWWWlK......
.dddddddK.......
dWWWWWWWlK......
.dddddddK.......
dWWWWWWllK......
.KKKKKKKK.......
"""))
    extrude(a, 11, 3, slab(4, 3), 3, [L["r"]], [L["p"], L["r"]], L["r"], L["K"])
    a.rect(12, 0, 13, 3, L["r"]), a.put(12, 0, L["G"]), a.put(13, 0, L["g"]), a.put(12, 1, L["G"]), a.put(13, 1, L["g"])
    a.put(12, 6, L["W"]), a.put(13, 6, L["W"])
    out["HokkienMee"]["cab_r"] = (a, [(x, 8) for x in range(2, 15)])

    # ---- soft-shell crab (P3: red a A h, brown g G j, u U o c n)
    L = P3
    crabs = [(5, 3, "h"), (8, 3, "h"), (6, 4, "o"), (9, 5, "o"), (10, 4, "a"), (7, 5, "a"), (4, 4, "a"), (11, 3, "o")]
    a = Art()
    cells = None
    for y in (7, 4, 1):                                                          # steamer baskets, stacked
        m = oval(14, 6)
        extrude(a, 1, y, m, 2, [L["j"], L["j"], L["G"]], [L["j"], L["G"], L["g"]], L["G"], L["g"])
        cells = cells or [(1 + i, y + j + 2) for i, j in m]
    for i, j in oval(14, 6) - ring(oval(14, 6)):                                # woven lid
        a.put(1 + i, 1 + j, L["G" if (i + 2 * j) % 4 == 0 else "j"])
    a.rect(7, 3, 8, 3, L["g"]), a.put(7, 2, L["c"])
    out["Crab"] = dict(kit_l=wok(L, ["h", "A", "a"], crabs, "A", "o"), kit_r=(a, cast(S.kitchen_floor(), cells)))
    tank = st(L, """
ddddddddddddddd.
dWWWWWWWWWWWWWWK
dWUaaUUUUUaaUUlK
dWUaUaAAAaUaUWlK
dWUUaAnAnAaUUUlK
dWWUaUaAaUaUUUlK
dWWWWWWWWWWWWWlK
duUUuuuuuuuuuUuK
.KKKKKKKKKKKKKK.
""")
    a = Art()
    c = plate(a, L, 0, 1, 16, 7)
    a.blit(st(L, """
..aa........aa..
.aAha......aAha.
.aA.a.aaaa.a.Aa.
..aAaahhAAaaAa..
...oaAnAAnAao...
..oaaAAAAAaaao..
....a.aaaa.a....
"""))
    out["Crab"].update(cab_l=(tank, None), cab_r=(a, c))

    # ---- chicken rice (P2, ramp B)
    L = P2
    k = bench()
    a = Art()
    m = oval(16, 8)
    extrude(a, 0, 1, m, 2, [L["o"]], [L["o"], L["a"], L["a"]], L["o"], L["K"], lip=L["a"])     # chopping block
    for i, j in ((4, 1), (9, 1), (2, 4), (12, 5), (6, 6), (10, 6)):
        a.put(i, 1 + j, L["a"]), a.put(i + 1, 1 + j, L["a"])
    a.blit(st(L, """
................
................
.....WWWWWK.....
..nnnlllllKco...
..KKKWllldKhco..
.....KKKKKcohco.
.........oococa.
..........aaaa..
"""))
    cb = cast(k, [(i, j + 3) for i, j in m])
    rp, cells = rice_pot(L, "G")
    out["ChickenRice"] = dict(kit_l=(a, cb), kit_r=(rp, cast(S.kitchen_floor(), cells)))
    case = st(L, """
ddddddddddddddd.
dWWWWllWWWWWlllK
dWWllWWWWWllWWWK
dlllllllllllllKK
dloallcclloallWK
dohoacWccohoalWK
doooacccooooalWK
dlaallocllaallWK
.KKKKKKKKKKKKKK.
""")
    a = Art()
    c = plate(a, L, 0, 0, 16, 8)
    a.blit(st(L, """
................
......cWcc......
....ccWccccoo...
...jGcccccohoo..
...GjGcccooohoa.
....gG...aoooa..
................
"""))
    out["ChickenRice"].update(cab_l=(case, None), cab_r=(a, c), wall=st(L, """
................
dddddddddddddddd
llllllllllllllll
KKKKKKKKKKKKKKKK
..d....d.....d..
..o....c.....o..
.oha..cWo...oha.
.ohoa.cco..ohooa
ohooa.ccco.ohooa
oooaa.ccoo.oooaa
aooaa.ocoo.aooaa
.aaa...oo...aaa.
"""))

    # ---- satay (P1, ramp B)
    L = P1
    b = S.kitchen_floor()
    P = SHELL
    b.rect(0, 0, 15, 12, P["M"]), b.rect(0, 0, 15, 0, P["l"]), b.rect(0, 0, 0, 12, P["l"]), b.rect(15, 1, 15, 12, P["d"])
    b.rect(0, 9, 15, 9, P["W"]), b.rect(0, 10, 15, 10, P["K"]), b.rect(0, 13, 15, 13, P["K"])
    b.rect(2, 14, 14, 15, P["o"]), b.rect(1, 13, 2, 15, P["K"]), b.rect(13, 13, 14, 15, P["K"])
    a = Art()
    for y in range(1, 9):                                                        # bed of coals
        for x in range(1, 15):
            a.put(x, y, L["b" if y == 1 else ("A" if (x * 3 + y * 5) % 7 == 0 else "m" if (x + y) % 2 else "b")])
    for x in (2, 5, 8, 11):                                                      # skewers, handles to the cook
        a.rect(x, 2, x + 1, 6, L["B"]), a.rect(x, 2, x, 5, L["h" if x % 2 else "A"])
        a.put(x, 4, L["B"]), a.put(x + 1, 6, L["b"]), a.put(x + 1, 3, L["b"])
        a.rect(x, 7, x, 9, L["c"])
    k = bench()
    c_ = Art()
    _, cells = pan(c_, L, 2, 0, 12, 6, 3, ["B", "B", "b"], [(4, 2, "Y"), (7, 3, "c"), (5, 3, "b")])
    c_.rect(0, 4, 1, 4, L["l"]), c_.rect(0, 5, 1, 5, L["K"]), c_.rect(14, 4, 15, 4, L["l"]), c_.rect(14, 5, 15, 5, L["K"])
    out["Satay"] = dict(kit_l=(a, b), kit_r=(c_, cast(k, cells)))
    a = Art()
    c = plate(a, L, 0, 0, 11, 8)
    a.blit(st(L, """
................
...B.B.B........
..hBhBhBj.......
..BbBbBbGj......
..hBhBhBGG......
...c.c.c........
...c.c.c........
"""))
    _, c2 = pan(a, L, 10, 2, 6, 4, 2, ["B", "b"], [(2, 2, "Y")])
    kp = Art()
    extrude(kp, 0, 2, slab(16, 6), 1, [L["l"]], [L["l"]], L["d"], L["K"], lip=L["W"])
    diamond = st(L, """
...g....
..gjg...
.gjGjg..
gjGjGGK.
gGjGGgK.
.gGGgK..
..ggK...
""")
    kp.blit(diamond, 1, 0), kp.blit(diamond, 8, 0)
    out["Satay"].update(cab_l=(a, c + c2), cab_r=(kp, [(x, 8) for x in range(1, 16)]), wall=st(L, """
................
dddddddddddddddd
llllllllllllllll
KKKKKKKKKKKKKKKK
..g....g.....g..
..g...gjg....g..
.gjg.gjGjg..gjg.
gjGjggGjGGggjGjg
gGjGggjGGgggGjGg
.gGg.gGGg...gGg.
..g...gg.....g..
"""))

    # ---- kopi (P3, ramp B)
    L = P3
    k = bench()
    a = Art()
    extrude(a, 4, 0, oval(8, 4), 5, [L["W"], L["l"]], [L["W"], L["l"], L["d"]], L["d"], L["K"], lip=L["d"])
    a.rect(7, 0, 8, 1, L["n"]), a.put(7, 0, L["d"])
    a.blit(st(L, """
................
................
.ddK............
.dWWK.......KKK.
..dWWK......K.K.
...dWWK.....K.K.
....dl......KKK.
"""))
    cells = [(4 + i, j + 5) for i, j in oval(8, 4)]
    g = Art()
    c3 = []
    for x in (0, 4, 8):                                                          # stacked glasses
        extrude(g, x, 0, slab(4, 3), 6, [L["U"]], [L["W"], L["l"]], L["d"], L["K"])
        g.rect(x + 1, 1, x + 2, 1, L["d"]), g.rect(x + 1, 4, x + 2, 4, L["d"]), g.rect(x + 1, 6, x + 2, 6, L["d"])
        g.put(x + 1, 0, L["W"]), g.put(x + 2, 0, L["W"])
        c3 += [(x + i, 8) for i in range(1, 4)]
    extrude(g, 12, 3, slab(4, 3), 3, [L["l"]], [L["h"], L["A"]], L["d"], L["K"])
    g.rect(13, 6, 14, 6, L["c"]), c3.extend([(13, 8), (14, 8), (15, 8)])
    out["Kopi"] = dict(kit_l=(a, cast(k, cells)), kit_r=(g, cast(bench(), c3)))
    a = Art()
    a = st(L, """
.dddd.dddd......
dWWWWKWWWWK.....
dGgggKjGGGK.ggg.
dWGGWKWjjWKgjGjg
dWggWKWGGWKgGjcg
dWgglKWGGlKgjccG
dWgglKWGGlKgcccG
.dllKKdllK..GGG.
..KKK..KKK......
""")
    c = [(x, 8) for x in (1, 2, 3, 4, 5, 7, 8, 9, 10, 12, 13, 14, 15)]
    t = Art()
    for x, main, dk, spot in ((0, "A", "a", "h"), (5, "u", "n", "U"), (10, "o", "g", "c")):      # drinks cans
        extrude(t, x, 0, slab(5, 3), 5, [L["l"]], [L[spot], L[main], L[dk]], L["d"], L["K"])
        t.rect(x + 1, 0, x + 3, 0, L["W"]), t.put(x + 2, 1, L["d"]), t.rect(x + 1, 4, x + 2, 4, L["W"])
    out["Kopi"].update(cab_l=(a, c), cab_r=(t, [(x + i, 8) for x in (0, 5, 10) for i in range(1, 5)]))

    # ---- berries (P4: pink a A h, blue g G j, e E Y r B)
    L = P4
    a = Art()
    a = st(L, """
...dddddd.......
..dWWllllK......
..dlWlllKK......
..dWhAAAaKKK.E..
..dWhAAAaK.Krrr.
..dWhAAAaKKrhrrr
.YY.KAAaK..rrrrr
YYYYWllllK.rrrrK
BYYWllrldK..rrK.
.BB.KKKKK.......
""")
    cells = [(x, 8) for x in range(3, 11)] + [(13, 9), (14, 9)]
    fruit = """
.gGGg.aAAa..rr..
gjGGgaAhAAarrrr.
gGGGgaAAAArrhrrE
.gjGgEaAAagGGgrr
aAAagGjGGgGjGGga
AhAAgGGGgaAAGggA
aAAaAgggaAhAAgaa
"""
    crate = Art()
    extrude(crate, 0, 1, slab(16, 9, 0), 4, [L["B"]], [L["B"]], L["Y"], L["K"])
    for y in (9, 10, 12, 13):
        crate.rect(1, y, 14, y, L["B"])
    crate.rect(0, 9, 15, 9, L["Y"]), crate.rect(0, 11, 15, 11, L["K"]), crate.rect(1, 12, 14, 12, L["Y"])
    crate.rect(0, 14, 15, 14, L["K"])
    crate.blit(art(L, fruit, h=7), 0, 2)
    for y in range(1, 9):
        crate.put(0, y, L["B"]), crate.put(15, y, L["B"])
    out["Berry"] = dict(kit_l=(a, cast(bench(), cells)),
                        kit_r=(crate, cast(S.kitchen_floor(), [(x, 14) for x in range(1, 15)])))
    basket = Art()
    m = oval(16, 7)
    extrude(basket, 0, 1, m, 2, [L["B"]], [L["B"]], L["B"], L["K"])
    for x in range(1, 15):
        yb = 1 + max(j for i, j in m if i == x) + 1
        basket.put(x, yb, L["Y" if x % 2 else "B"])
    basket.blit(art(L, """
....E......E....
..gGGg.aAAarr...
.gjGGGaAhAArhrr.
.gGGGgaAAAArrrYY
..gGgaEaAaaYYYY.
...ggaAAaagYWY..
""", h=6), 0, 0)
    j = Art()
    cj = []
    for x, main, lit, dk, in ((0, "A", "h", "a"), (5, "G", "j", "g"), (10, "Y", "W", "B")):
        extrude(j, x, 2, slab(5, 4), 3, [L[lit]], [L[lit], L[main], L[dk]], L["W"], L[dk])
        j.rect(x + 1, 3, x + 3, 4, L[main]), j.rect(x + 1, 3, x + 2, 3, L[lit])
        j.rect(x + 3, 0, x + 3, 3, L["r"]), j.put(x + 4, 0, L["r"])
        cj += [(x + i, 8) for i in range(1, 5)]
    out["Berry"].update(cab_l=(basket, [(i, y + 3) for i, y in m]), cab_r=(j, cj), wall=st(L, """
................
dddddddddddddddd
llllllllllllllll
KKKKKKKKKKKKKKKK
..E....E.....E..
.EeE..EeE...EeE.
..E....E.....E..
.aAa..gGg...rr..
aAhAagGjGg.rhrr.
aAAAagGGGg.rrrrK
aaAaaggGgg.rrrrK
.aaa..ggg...rr..
"""))

    # ---- ice kachang (P4, ramp B)
    a = Art()
    a = st(L, """
....dddddddd....
...dWWjWWWjWd...
...dWjWWjWWlK.KK
...gjjjjjjjGgKKr
...gWjjjjGGGg...
...gjWGGGGGgg...
...gjGGGGGGgg...
...gjGGGGGGgg...
....gggggggg....
....dWWjWWK.....
..ddWWWWWjWKdd..
..dWKjjjjjKlWK..
..dllKKKKKlllK..
..dllllllllldK..
..KKKKKKKKKKKK..
""")
    s = Art()
    cs = []
    for x, main, dk, lit in ((0, "r", "K", "h"), (5, "e", "E", "j"), (10, "Y", "B", "W")):
        extrude(s, x, 3, slab(5, 3), 3, [L[main]], [L[lit], L[main], L[dk]], L[dk if dk != "K" else "a"], L["K"])
        s.rect(x + 2, 0, x + 2, 3, L[main]), s.put(x + 2, 0, L["W"]), s.put(x + 3, 0, L["d"]), s.put(x + 1, 4, L[lit])
        s.rect(x + 1, 6, x + 3, 6, L["W"])
        cs += [(x + i, 8) for i in range(1, 5)]
    out["IceKachang"] = dict(kit_l=(a, cast(S.kitchen_floor(), [(x, 14) for x in range(3, 14)])), kit_r=(s, cast(bench(), cs)))
    a = Art()
    m = oval(16, 6)
    extrude(a, 0, 2, m, 2, [L["j"]], [L["j"], L["G"], L["g"]], L["j"], L["g"])
    a.blit(art(L, """
......WWW.......
....hWWWWYY.....
...hrWWjWeYY....
..rrrWWWWeeYj...
..WrrrWjeeejW...
...WWWBBWWWl....
.....llll.......
""", h=7))
    t = Art()
    for x, main, dk, spot in ((0, "r", "a", "h"), (5, "e", "E", "j"), (10, "Y", "B", "W")):
        extrude(t, x, 1, slab(5, 4), 3, [L[main]], [L["W"], L[main], L[dk]], L["W"], L["K"])
        t.rect(x + 1, 2, x + 3, 3, L[main]), t.put(x + 1, 2, L[spot]), t.put(x + 3, 3, L[spot]), t.put(x + 2, 3, L[dk])
    out["IceKachang"].update(cab_l=(a, [(i, j + 4) for i, j in m]), cab_r=(t, cs))
    return out


# ------------------------------------------------------------------ put it all into the metatile list
def redraw(defs):
    """new art for export_tileset's metatiles, in place, matched by label"""
    by = {m.label: m for m in defs}
    F = FURN
    round_sh = [(5, 12, oval(11, 4))]
    stool_sh = [(5, 11, oval(9, 4))]

    def put(label, top=None, bottom=None):
        m = by[label]
        m.top = top if top is not None else m.top
        m.bottom = bottom if bottom is not None else m.bottom

    put("Stool", stool("O", "p", "o", "B"), dining(*stool_sh))
    put("Stool_Teal", stool("T", "t", "e", "K"), dining(*stool_sh))
    depth.DITHER = True
    t, fl = round_table(), dining(*round_sh)
    bowl, plate_, cup, tissue, sticks = furn(BOWL), furn(PLATE), furn(CUP), furn(TISSUE), furn(STICKS)
    soup = furn(BOWL, {"O": "c", "R": "T", "Y": "B"})
    put("Table", t, fl)
    put("Table_Laksa", set_table(t, (bowl, 4, 2)), fl)
    put("Table_Meal", set_table(t, (plate_, 2, 3), (cup, 10, 2)), fl)
    put("Table_Chope", set_table(t, (tissue, 5, 3)), fl)
    under = {(x, y) for x in range(16) for y in range(13, 16)}
    lt = {}
    for p in "lmr":
        sh = under - ({(0, y) for y in range(16)} if p == "l" else set())
        lt[p] = (long_table(p), dining((0, 0, sh)))
    depth.DITHER = False
    for name, p, things in (("L", "l", ()), ("M", "m", ()), ("R", "r", ()),
                            ("L_Meal", "l", ((soup, 3, 2), (sticks, 12, 3))),
                            ("M_Laksa", "m", ((bowl, 1, 2), (cup, 11, 2))), ("M_Rice", "m", ((plate_, 3, 2),)),
                            ("R_Chope", "r", ((tissue, 2, 3), (cup, 10, 3)))):
        put(f"LongTable_{name}", set_table(lt[p][0], *things), lt[p][1])
    tr = tray_return()
    put("TrayReturn_Top", tr.crop(0, 0)), put("TrayReturn_Top_Floor", tr.crop(0, 0))
    put("TrayReturn_Base", tr.crop(0, 16), dining((2, 12, slab(14, 4, 0)), (15, 0, slab(1, 12, 0))))
    box = dining((3, 12, slab(13, 4)), (13, 9, slab(2, 4, 0)))
    put("Bin", bin_(), box), put("Basin", art(F, BASIN), box), put("PottedPalm", palm(), dining((6, 12, oval(9, 4))))
    rp = roof_pillar()
    put("RoofPillar_Top", rp.crop(0, 0)), put("RoofPillar_Base", S.RAIL_S.over(rp.crop(0, 16)))

    shelf = wall_shelf()
    put("BackWall_Shelf", bottom=shelf)
    bowls = art(SHELL, WALL_BOWLS)
    put("BackWall_Bowls", bowls, shelf)

    def on_wall(a):                                                              # things hung on the tiles shade them
        b = S.back_wall()
        return shadow(b, 1, 1, {(x, y) for y in range(15) for x in range(16) if a.px[y][x] is not None and y < 13})
    ut = art(SHELL, WALL_UTENSILS)
    put("BackWall_Utensils", ut, on_wall(ut))

    put("Counter", bottom=counter())
    for side in "WE":
        for part in ("top", "mid", "bot"):
            put(f"VCounter_{side}_{part.title()}", bottom=vcounter(part, side))
    for n, a in stall_art().items():
        stripe = by[f"Counter_{n}_Mid"].top.copy()                              # moves one row down, clear of the lip
        stripe = Art().blit(stripe, 0, 1)
        put(f"Counter_{n}_Mid", stripe, counter())
        for key in ("l", "r"):
            top, cells = a["cab_" + key]
            cells = {(x + dx, y + dx) for x, y in cells or [] for dx in (0, 1) if y + dx < 10}
            put(f"Counter_{n}_{key.upper()}", stripe.over(top), shadow(counter(), 0, 0, cells))
            for side in "WE":
                part = "top" if key == "l" else "bot"
                put(f"VCounter_{side}_{n}_{part.title()}", top if key == "l" else stripe.over(top),
                    vcounter(part, side))                                        # no shadow here: 56 tiles for little
            ktop, kbot = a["kit_" + key]
            put(f"Kit_{n}_{key.upper()}", ktop, kbot)
        if "wall" in a:
            put(f"BackWall_{n}", a["wall"], on_wall(a["wall"]))
    return defs
