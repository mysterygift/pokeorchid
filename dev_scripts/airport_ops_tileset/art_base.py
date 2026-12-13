"""Hidden base under the warehouse: gunmetal floor plates, steel panels bolted over cut rock, pipes and a blue glow.
Palette 6 for the shell, 10 for screens and tanks; crates, drums, lockers and the cage come from the cargo set."""
import art_cargo as G
import art_tower as T
from kit import Art, C, Piece
from shapes import box, extrude, hbox, oval, rows, shade, slab

S = C.QL                                      # shadow: the floor plates, one step darker


def recast(a):
    """a cargo piece standing on this floor: same pixels, this floor's shadow colour"""
    b = Art(a.w, a.h)
    b.px = [[S if c in (C.FS, C.PS) else c for c in r] for r in a.px]
    return b


# ------------------------------------------------------------------ floors (palette 6)
def plates():
    """one riveted plate to a cell"""
    a = Art(16, 16, C.Q)
    a.rect(0, 0, 15, 0, C.QH).rect(0, 0, 0, 15, C.QH).rect(15, 0, 15, 15, C.QL).rect(0, 15, 15, 15, C.QL)
    for x, y in ((2, 2), (13, 2), (2, 13), (13, 13)):
        a.put(x, y, C.QL)
    return a


def grating():
    a = Art(16, 16, C.QL)
    a.rect(0, 0, 15, 0, C.QH).rect(0, 0, 0, 15, C.QH)
    for y in range(3, 14, 4):
        a.rect(2, y, 6, y + 1, C.QV).rect(9, y, 13, y + 1, C.QV).rect(2, y + 2, 6, y + 2, C.Q).rect(9, y + 2, 13, y + 2, C.Q)
    return a


def hazard_edge():
    a = plates()
    for y in range(11, 16):
        for x in range(16):
            a.put(x, y, C.Y if (x + y) % 8 < 4 else C.QV)
    a.rect(0, 10, 15, 10, C.QH)
    return a


def cables():
    """cables taped across the floor"""
    a = Art()
    a.rect(0, 6, 15, 6, C.N3).rect(0, 7, 15, 7, C.QV).rect(0, 9, 15, 9, C.GX).rect(0, 10, 15, 10, C.QV)
    a.rect(6, 5, 8, 11, C.Y)
    return a


# ------------------------------------------------------------------ walls (palette 6)
def panel_wall(kind="plain"):
    """2 high. The top is the rock the room was cut from, seen from above; steel panels hang in front of it."""
    a = Art(16, 32, C.Z3)
    a.rect(0, 0, 15, 9, C.N2).rect(0, 0, 15, 0, C.N3)
    for x, y, w in ((1, 2, 4), (8, 1, 5), (4, 5, 5), (12, 5, 4), (0, 7, 3), (9, 8, 3)):
        a.rect(x, y, x + w - 1, y, C.N1), a.rect(x + 1, y + 1, x + w - 1, y + 1, C.N3)
    if kind == "rock":                                                           # a panel is missing: bare rock face
        a.rect(0, 8, 15, 31, C.N2)
        for x, y, w in ((2, 10, 6), (10, 12, 5), (0, 15, 5), (6, 17, 7), (12, 20, 4), (1, 21, 6), (8, 24, 6), (0, 27, 5)):
            a.rect(x, y, x + w - 1, y, C.N1).rect(x, y + 1, x + w - 2, y + 1, C.N1)
            a.rect(x, y + 3, x + w, y + 3, C.N3).put(x + w - 1, y + 2, C.N3)
        a.rect(0, 8, 15, 9, C.N3).rect(0, 30, 15, 31, C.N3).rect(0, 31, 15, 31, C.QV)
        a.rect(0, 9, 1, 30, C.Z4).rect(0, 9, 0, 30, C.Z2).rect(14, 9, 15, 30, C.QV).rect(14, 9, 14, 30, C.Z4)
        return a
    a.rect(0, 8, 15, 8, C.N3).rect(0, 9, 15, 10, C.Z1).rect(0, 11, 15, 11, C.Z4)
    a.rect(0, 12, 15, 26, C.Z2).rect(0, 12, 0, 26, C.Z1).rect(15, 12, 15, 26, C.Z4).rect(0, 12, 15, 12, C.Z3)
    a.rect(1, 24, 14, 24, C.Z3).rect(0, 25, 15, 25, C.Z4)
    a.rect(0, 26, 15, 29, C.QL).rect(0, 26, 15, 26, C.QH).rect(0, 30, 15, 31, C.QV)
    for y in (14, 22):
        a.put(2, y, C.Z4), a.put(13, y, C.Z4), a.put(2, y - 1, C.Z1), a.put(13, y - 1, C.Z1)
    if kind == "light":
        a.rect(3, 15, 12, 20, C.Z4).rect(4, 16, 11, 19, C.GX).rect(4, 16, 11, 17, C.GW).rect(3, 21, 12, 21, C.Z1)
    if kind == "pipes":
        for y, hi, lo in ((13, C.Z1, C.Z4), (18, C.GW, C.GX)):
            a.rect(0, y, 15, y, hi).rect(0, y + 1, 15, y + 2, C.Z2 if y == 13 else C.GX).rect(0, y + 3, 15, y + 3, lo if y == 13 else C.Z4)
            a.rect(0, y + 4, 15, y + 4, C.Z4)
        a.rect(6, 12, 9, 22, C.Z3).rect(6, 12, 6, 22, C.Z1).rect(9, 12, 9, 22, C.QL)
    if kind == "slats":
        for y in (14, 16, 18, 20):
            a.rect(4, y, 11, y, C.QL), a.rect(4, y + 1, 11, y + 1, C.Z1)
    return a


def blast_door(open_=False):
    """3 x 2 sliding door: heavy frame standing out from the wall, hazard sill, lamp over it"""
    a = Art(48, 32)
    for k in range(3):
        a.blit(panel_wall(), 16 * k, 0)
    a.rect(3, 4, 44, 31, C.QV).rect(4, 4, 43, 30, C.Z3).rect(4, 4, 43, 7, C.Z1).rect(4, 8, 43, 8, C.Z4)
    a.rect(4, 5, 4, 30, C.Z1).rect(43, 8, 43, 30, C.Z4).rect(8, 9, 39, 31, C.QV)
    for y in range(12, 30):
        for x in (*range(5, 8), *range(40, 43)):
            a.put(x, y, C.Y if (x + y) % 8 < 4 else C.QL)
    a.rect(21, 5, 26, 6, C.GX).rect(21, 5, 26, 5, C.GW)
    if not open_:
        for x0, x1 in ((9, 23), (24, 38)):
            a.rect(x0, 10, x1, 28, C.Z2).rect(x0, 10, x1, 10, C.Z4).rect(x0, 11, x0, 28, C.Z1).rect(x1, 10, x1, 28, C.Z4)
            a.rect(x0 + 3, 13, x1 - 3, 17, C.Z3).rect(x0 + 3, 13, x1 - 3, 13, C.Z4).rect(x0 + 3, 17, x1 - 3, 17, C.Z1)
            a.rect(x0 + 1, 25, x1 - 1, 27, C.Z4)
        a.rect(20, 19, 27, 23, C.QL).rect(21, 20, 26, 22, C.GX).rect(21, 20, 24, 20, C.GW)
        a.rect(8, 29, 39, 30, C.QL)
    else:
        for x in (9, 38):
            a.rect(x, 10, x, 29, C.Z2)
        for y, c in ((19, C.N3), (23, C.QL), (27, C.Q)):
            a.rect(10, y, 37, y + 3, c)
        a.rect(10, 31, 37, 31, C.Q)
    return a


def ladder(bottom=True):
    """1 x 2: up the wall to the warehouse hatch, daylight at the top"""
    a = panel_wall()
    a.rect(2, 0, 13, 7, C.QV).rect(3, 0, 12, 5, C.Z1).rect(3, 5, 12, 5, C.Z3).rect(2, 0, 2, 7, C.Z4).rect(13, 0, 13, 7, C.Z4)
    a.rect(11, 8, 12, 29, C.Z4)
    for x in (3, 11):
        a.rect(x, 1, x, 31, C.Y).rect(x + 1, 1, x + 1, 31, C.QL)
    for y in range(3, 31, 4):
        a.rect(5, y, 10, y, C.Y).rect(5, y + 1, 10, y + 1, C.Z4)
    return a


def base_edge(part):
    a = Art(16, 16, C.QV)
    R = [(10, C.N3), (11, C.N2), (12, C.N1), (13, C.N2), (14, C.N3), (15, C.QV)]
    if part in "lr":
        for x, c in R:
            a.rect(x, 0, x, 15, c)
        for y in (2, 3, 8, 13):
            a.rect(11, y, 12, y, C.N3), a.put(13, y + 1 if y < 13 else 14, C.N1)
        return a.hflip() if part == "r" else a
    if part == "b":
        for y, c in enumerate((C.QV, C.N3, C.N1, C.N2, C.N2, C.N3)):
            a.rect(0, y, 15, y, c)
        for x in (2, 7, 12):
            a.rect(x, 3, x + 1, 3, C.N3), a.put(x + 2, 4, C.N1)
        return a
    if part in ("bl", "br"):
        for k, (x, c) in enumerate(R[:5]):
            a.rect(x, 0, x, 5 - k, c).rect(x, 5 - k, 15, 5 - k, c)
        a.rect(15, 0, 15, 0, C.QV)
        return a.hflip() if part == "br" else a
    t = Art(16, 32, C.QV)                                                        # top corners
    for k, (x, c) in enumerate(R):
        t.rect(x, 0 + k // 2, x, 31, c)
    t.rect(10, 0, 15, 0, C.N3)
    for y in range(3, 30, 6):
        t.rect(11, y, 12, y, C.N3)
    return t.hflip() if part == "tr" else t


# ------------------------------------------------------------------ equipment (palettes 6 and 10)
def generator():
    """3 x 2: a drum lying in a cradle, gauges on its end box, glowing core"""
    a = shade(Art(48, 32), 1, 16, 45, 30, S)
    hbox(a, 1, 17, 45, 6, 8, C.Z3, [(6, C.Z4), (1, C.QL)], C.Z2, C.QV, C.Z2)
    for x in range(3, 32):                                                       # the cylinder, lit along its top
        for y, c in zip(range(3, 22), (C.QL, C.Z2, C.Z2, C.Z2, C.Z1, C.Z1, C.Z1, C.Z2, C.Z2, C.Z2, C.Z2, C.Z2, C.Z3, C.Z3, C.Z3, C.Z3, C.Z4, C.Z4, C.QV)):
            a.put(x, y, c)
    for x in (3, 12, 22, 31):
        a.rect(x, 3, x, 20, C.QL).rect(x + 1, 4, x + 1, 19, C.Z4)
    a.rect(15, 7, 20, 16, C.QL).rect(16, 8, 19, 15, C.GX).rect(16, 8, 19, 11, C.GW).rect(16, 13, 17, 13, C.GW)
    hbox(a, 32, 3, 13, 6, 18, C.Z1, [(1, C.Z3), (15, C.Z2), (1, C.Z4)], C.Z1, C.QV, C.Z1)
    a.rect(35, 11, 37, 13, C.QV).rect(40, 11, 42, 13, C.QV).put(36, 12, C.GW), a.put(41, 12, C.Y)
    a.rect(35, 16, 42, 16, C.QL).rect(35, 18, 42, 18, C.QL).rect(35, 23, 41, 27, C.Y).rect(35, 23, 41, 23, C.Y)
    rows(a, 36, 23, "..qq.\n.qq..\nqqqq.\n..qq.\n.qq..", {"q": C.QV})
    return a


def tank():
    """2 x 3 holding tank: plain glass between two matte collars, something asleep inside (palette 10)"""
    a = Art(32, 48)
    for u, v in oval(26, 12):
        a.put(5 + u, 34 + v, S)
    side = (C.AL, C.AL, C.A)
    T.rounded(a, 3, 30, 26, 10, 7, C.AH, side, C.NK)
    for i in range(22):
        js = [j for u, j in oval(22, 8) if u == i]
        for y in range(8 + max(js), 31 + max(js)):
            c = C.BB if i == 0 or i > 18 else C.CY
            a.put(5 + i, y, C.BB if y < 13 + max(js) else c)
    rows(a, 10, 19, """
..b.....b..
..bb...bb..
..bbbbbbb..
.bbbbbbbbb.
.bccbbbccb.
..bbbbbbb..
...bbbbb..b
..bbbbbbb.b
.bbbbbbbbbb
.bbbbbbbbb.
..bbbbbbb..
..bb...bb..""", {"b": C.BB, "c": C.CY})
    a.rect(7, 17, 8, 22, C.WHITE).rect(7, 24, 8, 25, C.WHITE).put(21, 18, C.WHITE).put(22, 16, C.WHITE).put(9, 31, C.WHITE)
    T.rounded(a, 3, 1, 26, 10, 6, C.AH, side, C.NK)
    for i, j in oval(14, 5):
        out = any((i + u, j + v) not in oval(14, 5) for u, v in ((1, 0), (-1, 0), (0, 1), (0, -1)))
        a.put(9 + i, 3 + j, C.AL if out else C.AH)
    for x, c in ((11, C.GR), (15, C.GR), (19, C.AB)):
        a.rect(x, 42, x + 1, 42, c)
    return a


def warp_pad():
    """teleport pad let into the floor: two flat rings"""
    a = Art()
    T.rounded(a, 0, 1, 16, 12, 2, C.AH, (C.AL, C.AL, C.A), C.NK)
    for i, j in oval(10, 6):
        a.put(3 + i, 4 + j, C.CY)
    for i, j in oval(6, 4):
        a.put(5 + i, 5 + j, C.WHITE)
    return a


def war_table():
    """3 x 2 planning table on four legs: a chart pinned to its top"""
    a = Art(48, 32)
    a.rect(4, 25, 45, 29, S)
    for x in (3, 41):
        a.rect(x, 24, x + 3, 29, C.NK).rect(x + 1, 24, x + 2, 28, C.AL)
    T.worktop(a, 1, 46, 2, 22)
    a.rect(2, 23, 45, 24, C.AL).rect(2, 25, 45, 25, C.NK).rect(1, 23, 1, 24, C.AD).rect(46, 23, 46, 24, C.NK)
    a.rect(5, 5, 42, 18, C.WHITE).rect(5, 18, 42, 18, C.AG).rect(42, 6, 42, 18, C.AG)
    rows(a, 9, 7, """
...gggg................
.gggggggg.........ggg..
.ggggggggg.......gggg..
..gggggg........ggggg..
....gg............gg...
.......................
..............gg.......
.gg..........ggggg.....
.ggg..........ggg......""", {"g": C.GR})
    for x, y in ((15, 10), (18, 11), (21, 11), (24, 10), (27, 9)):
        a.rect(x, y, x + 1, y, C.RE)
    a.rect(13, 8, 14, 9, C.RE).rect(29, 8, 30, 9, C.RE)
    for x, y in ((5, 5), (41, 5), (5, 17), (41, 17)):
        a.put(x, y, C.AD)
    return a.rect(35, 12, 39, 16, C.AH).rect(36, 13, 38, 13, C.AD).rect(36, 15, 37, 15, C.AD)


def vault():
    """2 x 2 safe: plain steel box on feet, hinged on the left, a combination dial and a lever on its door"""
    a = shade(Art(32, 32), 2, 14, 28, 29, S)
    hbox(a, 2, 2, 27, 8, 19, C.Z1, [(1, C.Z3), (16, C.Z2), (1, C.Z4)], C.Z4, C.QV, C.Z1)
    for x in (4, 24):
        a.rect(x, 29, x + 2, 30, C.QV)
    a.rect(5, 12, 25, 26, C.Z4).rect(6, 13, 25, 26, C.Z1).rect(6, 13, 24, 25, C.Z2).rect(25, 12, 25, 26, C.QL).rect(5, 26, 25, 26, C.QL)
    a.rect(6, 13, 24, 13, C.Z1).rect(6, 13, 6, 25, C.Z1)
    for y in (14, 22):                                                           # hinges
        a.rect(6, y, 7, y + 2, C.Z4).rect(6, y, 7, y, C.Z1)
    for i, j in oval(7, 7):                                                      # dial: dark rim, pointer at the top
        out = any((i + u, j + v) not in oval(7, 7) for u, v in ((1, 0), (-1, 0), (0, 1), (0, -1)))
        a.put(11 + i, 16 + j, C.QL if out else C.Z1)
    a.rect(14, 17, 14, 19, C.QL)
    a.rect(19, 15, 22, 16, C.Z4).rect(19, 22, 22, 23, C.Z4)                      # upright pull handle on two brackets
    a.rect(20, 15, 21, 23, C.Z1).rect(22, 16, 22, 24, C.QL).rect(20, 24, 22, 24, C.QL)
    return a


def pieces(shared):
    """shared: names of the cargo pieces that also go in this tileset"""
    P = []

    def add(name, art, floor="plates", **k):
        P.append(Piece(name, art, floor, **k))
    g = "base shell"
    add("plates", plates(), None, solid=False, group=g)
    add("grating", grating(), None, solid=False, group=g)
    add("hazard edge", hazard_edge(), None, solid=False, group=g)
    add("cables", cables(), solid=False, group=g)
    for k in ("plain", "light", "pipes", "slats", "rock"):
        add("base wall, " + k, panel_wall(k), None, group=g)
    for k in ("l", "r", "b", "bl", "br", "tl", "tr"):
        add("base edge " + k, base_edge(k), None, group=g)
    add("blast door, shut", blast_door(), None, group=g)
    add("blast door, open", blast_door(True), None, group=g, solid="####.#")
    add("ladder", ladder(), None, group=g, solid="#.")
    g = "base equipment"
    for n, f in (("generator", generator), ("holding tank", tank), ("planning table", war_table), ("vault", vault)):
        add(n, f(), group=g)
    add("warp pad", warp_pad(), group=g, solid=False)
    for x in G.pieces():
        if x.name in shared:
            add("base " + x.name, recast(x.art), group="from the warehouse", solid=x.solid)
    return P
