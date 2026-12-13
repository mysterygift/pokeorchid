"""Cargo terminal: your airfield floor, hatching, belts, numbers and crates carried over as they are, plus a warehouse
wall and the things that stand in front of it. Palettes 6 (shell), 7 (goods), 8 (machines)."""
from kit import Art, C, Piece
from shapes import box, extrude, hbox, oval, rows, shade, slab

S = C.FS


# ------------------------------------------------------------------ walls (palette 6)
def rib(a, x, y0, y1):
    for k, c in enumerate((C.WH, C.W, C.W, C.W, C.WD, C.WX, C.WX, C.WD)):
        a.rect(x + k, y0, x + k, y1, c)


def wall(w=1):
    """2 high: the wall's own thickness seen from above, ribbed steel, orange band, then a kick plate to the floor"""
    a = Art(16 * w, 32)
    W = a.w - 1
    a.rect(0, 0, W, 4, C.G7).rect(0, 0, W, 0, C.VO).rect(0, 1, W, 1, C.FS).rect(0, 5, W, 5, C.VO)
    for x in range(0, a.w, 8):
        rib(a, x, 6, 20)
        a.rect(x + 1, 6, x + 4, 7, C.WD).rect(x, 6, x, 7, C.WD).rect(x + 5, 6, x + 7, 7, C.WX)   # shade under the cap
    a.rect(0, 20, W, 20, C.WX).rect(0, 21, W, 22, C.OR).rect(0, 23, W, 23, C.OD)
    a.rect(0, 24, W, 24, C.FH).rect(0, 25, W, 29, C.FS).rect(0, 30, W, 30, C.G7).rect(0, 31, W, 31, C.VO)
    for x in range(0, a.w, 16):
        a.put(x + 3, 27, C.F), a.put(x + 3, 28, C.G7), a.put(x + 12, 27, C.F), a.put(x + 12, 28, C.G7)
    return a


def column():
    """steel I-beam holding the roof, in front of the wall: painted hazard yellow where the forklifts pass"""
    a = wall()
    a.rect(2, 0, 13, 31, C.G7)
    for x, c in ((3, C.WH), (4, C.W), (5, C.WD), (6, C.WX), (7, C.FS), (8, C.FS), (9, C.WX), (10, C.WH), (11, C.W), (12, C.WD)):
        a.rect(x, 5, x, 18, c)
    a.rect(2, 0, 13, 0, C.WD).rect(3, 1, 12, 3, C.W).rect(3, 4, 12, 4, C.WX)
    for y in range(19, 30):
        for x in range(3, 13):
            a.put(x, y, (C.Y if x < 10 else C.YD) if (x + y) % 8 < 4 else (C.G7 if x < 10 else C.VO))
    a.rect(3, 19, 12, 19, C.WHITE).rect(1, 30, 14, 31, C.G7).rect(1, 30, 13, 30, C.FH)
    return a


def shutter(open_=False):
    """roller door, 3 x 2: the drum's housing stands out of the wall, hazard posts each side"""
    a = wall(3)
    a.rect(0, 5, 47, 31, C.G7)
    for x0 in (0, 43):
        for y in range(10, 31):
            for x in range(x0, x0 + 5):
                a.put(x, y, (C.Y if x - x0 < 4 else C.YD) if (x + y) % 8 < 4 else C.G7)
        a.rect(x0, 31, x0 + 4, 31, C.VO)
    top = 10
    if open_:
        a.rect(5, 10, 42, 31, C.F).rect(5, 12, 42, 13, C.VO).rect(5, 14, 42, 15, C.G7).rect(5, 16, 42, 16, C.FS)
        a.rect(6, 17, 41, 31, C.F).rect(5, 12, 5, 31, C.VO).rect(42, 12, 42, 31, C.VO)
        for x, y in ((10, 20), (30, 19), (21, 25), (37, 28), (14, 29)):
            a.rect(x, y, x + 1, y, C.FH)
        a.rect(22, 17, 25, 31, C.Y).rect(22, 17, 25, 17, C.YD)                    # the apron outside, its lead-in line
        bottom = 12
    else:
        bottom = 30
        a.rect(5, 10, 42, 31, C.WD)
        for y in range(top, 29, 4):
            a.rect(5, y, 42, y, C.WH), a.rect(5, y + 1, 42, y + 1, C.W), a.rect(5, y + 2, 42, y + 2, C.WD)
            a.rect(5, y + 3, 42, y + 3, C.WX)
        a.rect(5, 29, 42, 29, C.FS).rect(5, 30, 42, 30, C.G7).rect(5, 31, 42, 31, C.VO)
        a.rect(19, 26, 28, 27, C.G7).rect(20, 26, 27, 26, C.Y)                   # pull handle
        a.rect(42, 10, 42, 28, C.WX)
    hbox(a, 0, 1, 48, 4, 6, C.W, [(1, C.WD), (3, C.WD), (1, C.WX)], C.WH, C.G7, C.WH)
    a.rect(1, 9, 46, 9, C.FS)
    if bottom == 12:
        a.rect(5, 10, 42, 10, C.WD).rect(5, 11, 42, 11, C.Y)
    return a


def doorway(hidden=False):
    """1 x 2. Plain doorway, or the same wall panel slid aside on a dark stair: what your grunt is standing in"""
    a = wall()
    if not hidden:
        a.rect(0, 5, 15, 31, C.G7).rect(1, 6, 14, 31, C.WD).rect(1, 6, 14, 6, C.WH).rect(1, 6, 1, 31, C.WH)
    x0, x1 = (3, 12) if not hidden else (1, 12)
    a.rect(x0, 8, x1, 31, C.VO)
    for i, y in enumerate((17, 20, 23, 26, 29)):                                  # steps going down into the dark
        a.rect(x0 + (4 - i) // 2, y, x1 - (4 - i) // 2, y + 1, (C.G7, C.G7, C.FS, C.F, C.FH)[i])
    if hidden:                                                                   # the panel, pushed behind its neighbour
        a.rect(0, 6, 0, 31, C.G7).rect(13, 5, 13, 31, C.WHITE).rect(14, 5, 14, 31, C.W).rect(15, 5, 15, 31, C.WX)
        a.rect(13, 21, 15, 22, C.OR).rect(13, 23, 15, 23, C.OD).rect(13, 24, 15, 30, C.FS).rect(0, 31, 15, 31, C.VO)
        a.rect(1, 6, 12, 7, C.G7)
    else:
        a.rect(1, 31, 2, 31, C.G7).rect(13, 31, 14, 31, C.G7).rect(13, 8, 14, 30, C.WX)
        a.rect(0, 5, 15, 5, C.VO)
    return a


def office():
    """2 x 2: the supervisor's window, blind half down, on a deep sill"""
    a = wall(2)
    a.rect(2, 8, 29, 19, C.G7).rect(3, 9, 28, 18, C.WX).rect(3, 9, 28, 9, C.FS)
    for y in (10, 12):
        a.rect(4, y, 27, y, C.WH), a.rect(4, y + 1, 27, y + 1, C.WD)
    a.rect(4, 14, 27, 17, C.F).rect(4, 14, 27, 14, C.FS)
    a.rect(7, 15, 9, 17, C.FH), a.rect(8, 15, 8, 15, C.WHITE)                     # glints
    a.rect(15, 9, 16, 18, C.WD).rect(20, 15, 22, 17, C.FH)
    a.rect(1, 18, 30, 18, C.WHITE).rect(1, 19, 30, 19, C.WD).rect(1, 20, 30, 20, C.G7)
    return a


def vent():
    a = Art(16, 32)
    a.rect(2, 9, 13, 17, C.FS).rect(2, 9, 13, 9, C.WH).rect(2, 9, 2, 17, C.WH).rect(3, 10, 12, 16, C.WD)
    for y in (11, 13, 15):
        a.rect(4, y, 11, y, C.FS)
    return a


def plate(n):
    """bay number hung over a door or a belt, same numerals as the floor, quarter size"""
    from art import SMALL
    a = Art(16, 32)
    a.rect(2, 8, 13, 18, C.G7).rect(3, 9, 12, 17, C.Y).rect(3, 9, 12, 9, C.WHITE).rect(12, 10, 12, 17, C.YD)
    return a.text(5, 10, n, C.IN, SMALL)


def edge(part):
    """the other sides of the room: only the top of the wall shows, with the dark beyond it. l r b bl br il ir"""
    a = Art(16, 16, C.VO)
    f = Art(16, 16, C.F)
    if part in "lr":
        a.rect(9, 0, 9, 15, C.FS).rect(10, 0, 14, 15, C.G7).rect(15, 0, 15, 15, C.VO)
        if part == "r":
            a = Art(16, 16, C.VO).rect(0, 0, 0, 15, C.VO).rect(1, 0, 1, 15, C.FS).rect(2, 0, 6, 15, C.G7)
        return a
    a.rect(0, 0, 15, 0, C.VO).rect(0, 1, 15, 1, C.FS).rect(0, 2, 15, 6, C.G7).rect(0, 7, 15, 7, C.VO)
    if part == "bl":
        a.rect(0, 0, 8, 15, C.VO).rect(9, 0, 9, 6, C.FS).rect(10, 0, 14, 1, C.G7).rect(15, 0, 15, 0, C.VO)
    if part == "br":
        a.rect(7, 0, 15, 15, C.VO).rect(1, 0, 1, 1, C.FS).rect(2, 0, 6, 6, C.G7).rect(0, 0, 0, 0, C.VO)
    if part == "tl":
        a = wall().rect(0, 0, 8, 31, C.VO).rect(9, 0, 9, 31, C.FS).rect(10, 1, 14, 31, C.G7).rect(15, 5, 15, 31, C.VO)
        a.rect(9, 0, 15, 0, C.VO)
    if part == "tr":
        a = wall().rect(7, 0, 15, 31, C.VO).rect(1, 5, 1, 31, C.FS).rect(2, 1, 6, 31, C.G7).rect(0, 5, 0, 31, C.VO)
    return a


# ------------------------------------------------------------------ on the wall (palettes 7 and 8)
def extinguisher():
    a = Art(16, 32)
    a.rect(4, 8, 11, 8, C.G7).rect(4, 9, 11, 9, C.WHITE)
    rows(a, 4, 11, """
..gggg..
..gTgg..
.gg..g..
.gRRRg..
gRWRRDg.
gRWRRDg.
gRWWWDg.
gRRRRDg.
gRRRRDg.
gDRRDDg.
.gggggg.""", {"g": C.RD, "R": C.R, "W": C.KL, "D": C.RD, "T": C.TL})
    return a


def fusebox():
    """1 x 2: a steel cabinet standing 2 px off the wall, cable up, two lights"""
    a = Art(16, 32)
    a.rect(7, 6, 8, 8, C.SD)
    hbox(a, 2, 8, 12, 3, 12, C.SH, [(10, C.SM), (1, C.SD)], C.SL, C.IN, C.SH)
    a.rect(4, 13, 7, 17, C.SL).rect(4, 13, 7, 13, C.IN).rect(5, 14, 6, 14, C.OL).rect(9, 13, 10, 14, C.Y)
    a.rect(9, 16, 10, 17, C.O).rect(5, 16, 6, 16, C.SD)
    return a


def noticeboard():
    a = Art(32, 32)
    a.rect(2, 8, 29, 19, C.TD).rect(2, 8, 28, 8, C.TL).rect(2, 8, 2, 18, C.TL).rect(3, 9, 28, 18, C.K)
    a.rect(3, 9, 28, 9, C.KD)
    for x, y, w, h, c, d in ((5, 11, 5, 6, C.WHITE, C.MV), (12, 10, 4, 4, C.KL, C.KD), (17, 11, 6, 6, C.WHITE, C.MV),
                             (24, 10, 3, 5, C.TL, C.T)):
        a.rect(x, y, x + w - 1, y + h - 1, c)
        for j in range(2, h - 1, 2):
            a.rect(x + 1, y + j, x + w - 2, y + j, d)
        a.put(x + w // 2, y, C.R)
    a.rect(12, 15, 15, 17, C.B).rect(12, 15, 15, 15, C.WHITE)
    return a


def lamp():
    """wall lamp over a door"""
    a = Art(16, 32)
    a.rect(5, 8, 10, 8, C.SL).rect(4, 9, 11, 9, C.IN).rect(4, 10, 11, 10, C.O).rect(5, 11, 10, 12, C.OL)
    a.rect(6, 11, 7, 11, C.SH).rect(5, 13, 10, 13, C.OX)
    return a


# ------------------------------------------------------------------ floor paint (palette 6, see-through)
def paint():
    y, m = C.Y, {}
    m["walkway"] = Art().rect(0, 1, 15, 5, C.W).rect(0, 9, 15, 13, C.W)          # crossing, walked east-west
    m["walkway v"] = m["walkway"].turn()
    a = rows(Art(), 2, 1, """
.....yy.....
....yyyy....
...yyyyyy...
..yyyyyyyy..
.yyyyyyyyyy.
yyyyyyyyyyyy
....yyyy....
....yyyy....
....yyyy....
....yyyy....
....yyyy....
....yyyy....
....yyyy....""", {"y": y})
    m["arrow up"], m["arrow down"], m["arrow left"] = a, a.vflip(), a.turn()
    m["arrow right"] = a.turn().hflip()
    br = Art().rect(1, 1, 9, 2, y).rect(1, 1, 2, 9, y)                           # corner of a parking bay
    m["bay tl"], m["bay tr"], m["bay bl"], m["bay br"] = br, br.hflip(), br.vflip(), br.hflip().vflip()
    return m


def drain():
    a = Art()
    a.rect(2, 4, 13, 11, C.G7).rect(2, 11, 13, 11, C.FH).rect(13, 4, 13, 11, C.FH)
    for x in range(4, 12, 2):
        a.rect(x, 5, x, 10, C.VO)
    return a


# ------------------------------------------------------------------ goods (palette 7)
def carton(a, x, y, w, d, h, label=False, tape=True):
    box(a, x, y, w, d, h, [C.KL], [C.K], C.KD, C.TD, lip=C.TL, r=0)                   # flat tones: lid, fold, front
    a.rect(x + w - 3, y + d, x + w - 2, y + d + h - 2, C.KD)                     # right side of the front, in shade
    if tape:
        m = x + w // 2 - 1
        a.rect(m, y + 1, m + 1, y + d - 1, C.TL).rect(m, y + d, m + 1, y + d + min(2, h - 2), C.T)
    if label:
        a.rect(x + 2, y + d + 2, x + 4, y + d + 4, C.WHITE), a.rect(x + 2, y + d + 3, x + 3, y + d + 3, C.MV)
    return a


def one_carton():
    a = shade(Art(), 1, 6, 13, 13, S)
    return carton(a, 1, 2, 13, 6, 7, True)


def open_carton():
    """flaps folded out, packing paper and something round inside"""
    a = shade(Art(), 2, 6, 12, 13, S)
    box(a, 2, 3, 11, 5, 7, [C.K], [C.K], C.KD, C.TD, r=0)
    a.rect(3, 4, 11, 6, C.TD).rect(4, 5, 10, 6, C.WHITE).rect(5, 5, 6, 5, C.MV).rect(8, 4, 10, 6, C.R).rect(8, 4, 9, 4, C.KL)
    a.rect(0, 5, 2, 9, C.KL).rect(0, 9, 2, 9, C.TD).rect(0, 5, 0, 9, C.KD).rect(12, 5, 14, 9, C.K).rect(12, 9, 14, 9, C.TD)
    a.rect(3, 8, 11, 10, C.KL).rect(3, 11, 11, 11, C.TD)
    return a


def carton_pile():
    """1 x 2"""
    a = shade(Art(16, 32), 0, 18, 13, 30, S)
    carton(a, 0, 15, 14, 7, 9, True)
    carton(a, 2, 5, 11, 6, 8)
    return a


def pallet(a, x, y, w, d):
    """timber pallet: boards run across, gaps between them, blocks under the front edge"""
    a.rect(x, y, x + w - 1, y + d + 3, C.TD)
    for j in range(0, d - 1, 4):
        a.rect(x, y + j, x + w - 1, y + j, C.TL).rect(x, y + j + 1, x + w - 1, y + j + 2, C.T)
    a.rect(x, y + d - 1, x + w - 1, y + d - 1, C.TL).rect(x, y + d, x + w - 1, y + d, C.T)
    a.rect(x, y + d + 1, x + w - 1, y + d + 3, C.G7)
    for i in (0, (w - 3) // 2, w - 3):
        a.rect(x + i, y + d + 1, x + i + 2, y + d + 2, C.TD)
    return a


def empty_pallet():
    return pallet(shade(Art(), 0, 4, 13, 14, S), 0, 2, 14, 9)


def pallet_stack():
    a = shade(Art(), 0, 4, 13, 14, S)
    for k in (2, 1, 0):
        pallet(a, 0, 1 + k * 2 - 1, 14, 8)
    return a


def loaded_pallet():
    """2 x 2: cartons on a pallet, wrapped at two heights"""
    a = shade(Art(32, 32), 1, 10, 29, 30, S)
    pallet(a, 1, 18, 28, 9)
    for x in (3, 15):
        carton(a, x, 11, 12, 7, 11, x == 3)
    for x in (3, 15):
        carton(a, x, 2, 12, 8, 9, x == 15)
    a.rect(3, 15, 26, 15, C.B).rect(3, 24, 26, 24, C.B)
    return a


def big_crate():
    """2 x 2 timber crate in the colours of your crates, with a Poke Ball stencil"""
    a = shade(Art(32, 32), 1, 10, 29, 30, S)
    hbox(a, 1, 2, 29, 11, 18, C.T, [(17, C.T)], C.TL, C.G7, C.TL)
    for y in (5, 8):
        a.rect(4, y, 26, y, C.TD)
    a.rect(2, 3, 3, 11, C.TL).rect(26, 3, 28, 11, C.TL).rect(25, 3, 25, 11, C.TD).rect(4, 3, 4, 11, C.TD)
    a.rect(2, 13, 28, 13, C.TD).rect(2, 14, 28, 16, C.TL).rect(2, 17, 28, 17, C.TD).rect(2, 26, 28, 28, C.T)
    a.rect(2, 25, 28, 25, C.TD).rect(2, 29, 28, 29, C.TD).rect(2, 14, 4, 29, C.TL).rect(26, 14, 28, 29, C.T)
    a.rect(5, 17, 5, 25, C.TD).rect(25, 17, 25, 25, C.TD)
    for x in (12, 19):
        a.rect(x, 18, x, 24, C.TD)
    for p in ((3, 15), (27, 15), (3, 27), (27, 27)):
        a.put(*p, C.G7)
    rows(a, 11, 16, """
..ttttt..
.t.....t.
t..ttt..t
tttt.tttt
t..ttt..t
.t.....t.
..ttttt..""", {"t": C.G7})
    for j, i0, i1 in ((1, 2, 6), (2, 1, 2), (2, 6, 7)):
        a.rect(11 + i0, 16 + j, 11 + i1, 16 + j, C.R)
    return a


def carrier():
    """Pokémon travel crate: pale lid with a handle, barred door, two eyes inside"""
    a = shade(Art(), 1, 6, 13, 14, S)
    box(a, 1, 2, 13, 5, 8, [C.WHITE], [C.B], C.MV, C.G7, lip=C.WHITE)
    a.rect(5, 3, 9, 4, C.B).rect(5, 3, 9, 3, C.G7)
    a.rect(3, 8, 11, 12, C.G7)
    for x in (4, 7, 10):
        a.rect(x, 8, x, 12, C.MV)
    for x in (5, 8):
        a.put(x, 10, C.TL)
    return a


def sacks():
    a = shade(Art(), 1, 6, 13, 14, S)
    for x, y in ((6, 1), (1, 5), (7, 7)):
        extrude(a, x, y, oval(8, 5), 3, [C.KL], [C.TL, C.T], C.T, C.TD, lip=C.TL)
        a.rect(x + 3, y + 1, x + 4, y + 1, C.T)
    return a


RACK_LOADS = {
    "a": ((("c", 4, 11), ("c", 16, 11)), (("k", 4, 9), ("b", 14, 8), ("c", 22, 7)), (("k", 4, 12), ("c", 17, 11))),
    "b": ((("k", 5, 12), ("b", 19, 9)), (("c", 4, 12), ("k", 17, 11)), (("b", 4, 9), ("b", 14, 9), ("k", 23, 6))),
}


def rack(load):
    """Pallet racking, 2 x 3. The shelves are boards seen from above: goods stand on them, the gap above each load
    is dark, and the top deck shows in full with the goods' lids."""
    a = shade(Art(32, 48), 0, 20, 31, 46, S, 1)
    a.rect(0, 8, 31, 46, C.G7)

    def goods(items, base, h):
        for kind, x, w in items:
            if kind == "c":
                carton(a, x, base - h - 4, w, 5, h, w > 9)
            else:
                t, s, l, dk = ((C.TL, C.T, C.TL, C.TD) if kind == "k" else (C.WHITE, C.B, C.MV, C.G7))
                box(a, x, base - h - 4, w, 5, h, [t], [s], l, dk, lip=C.WHITE if kind == "b" else C.TL, r=0)
                if kind == "k":
                    a.rect(x + 2, base - h + 3, x + w - 3, base - h + 3, C.TD)
                else:
                    a.rect(x + 2, base - 4, x + w - 3, base - 3, C.WHITE)
    a.rect(1, 9, 30, 15, C.T).rect(1, 9, 30, 9, C.TL).rect(1, 12, 30, 12, C.TD)    # top deck
    goods(RACK_LOADS[load][0], 14, 8)
    for y, n in ((16, 1), (31, 2)):
        a.rect(0, y, 31, y, C.KL).rect(0, y + 1, 31, y + 2, C.R).rect(0, y + 3, 31, y + 3, C.RD)
        bot = y + 14 if n == 1 else 45
        a.rect(2, y + 4, 29, bot, C.G7).rect(2, bot - 2, 29, bot, C.T).rect(2, bot - 2, 29, bot - 2, C.TD)
        goods(RACK_LOADS[load][n], bot - 1, 6)
        a.rect(2, y + 4, 29, y + 4, C.G7)
    a.rect(0, 46, 31, 46, C.G7)
    for x in (0, 29):                                                            # uprights, in front of everything
        a.rect(x, 12, x + 1, 46, C.B).rect(x + 2, 12, x + 2, 46, C.G7).rect(x, 12, x, 45, C.WHITE if x == 0 else C.B)
        for y in range(14, 45, 4):
            a.put(x + 1, y, C.G7)
        a.rect(x, 45, x + 2, 46, C.G7)
    return a


# ------------------------------------------------------------------ machines (palette 8)
def uld(stripe, open_=False):
    """Air-freight container, 2 x 2: aluminium, with the corner cut away at the foot so it fits an aircraft's belly"""
    dk, lt = {"blue": (C.BM, C.BL), "orange": (C.OX, C.O)}[stripe]
    a = shade(Art(32, 32), 2, 12, 24, 30, S, 3)
    body = {(x, y) for x in range(30) for y in range(2, 31) if x <= 29 - max(0, y - 21) * .7}
    for x, y in body:
        out = (x + 1, y) not in body or (x, y + 1) not in body
        c = C.SH if y < 13 else C.SL
        if out:
            c = C.IN
        elif x == 0 or y == 2:
            c = C.SL if y < 13 else C.SH
        elif y == 12:
            c = C.SL
        a.put(x, y, c)
    a.rect(3, 4, 26, 10, C.SM).rect(4, 5, 26, 10, C.SL).rect(3, 4, 26, 4, C.SD).rect(3, 4, 3, 10, C.SD)    # roof panel
    for x in (9, 15, 21):
        a.rect(x, 5, x, 10, C.SH)
    a.rect(1, 13, 28, 13, C.SD)
    if open_:
        a.rect(3, 15, 20, 28, C.IN).rect(3, 27, 20, 28, C.SD)
        for x, y, w, h in ((4, 18, 8, 9), (12, 20, 7, 7)):
            a.rect(x, y, x + w - 1, y + h, C.U2).rect(x, y, x + w - 1, y + 2, C.OL).rect(x, y + 3, x + w - 1, y + h - 1, C.U3)
            a.rect(x + w - 1, y + 3, x + w - 1, y + h, C.U2)
        a.rect(3, 15, 20, 16, lt).rect(3, 17, 20, 17, dk)                        # the curtain, rolled up
    else:
        a.rect(3, 15, 20, 28, C.SH).rect(3, 15, 20, 15, C.SM).rect(3, 28, 20, 28, C.SD)
        a.rect(3, 18, 20, 22, lt).rect(3, 22, 20, 22, dk)
        for x in (8, 14, 20):
            a.rect(x, 16, x, 28, C.SD if x == 20 else C.SM)
        a.rect(5, 25, 6, 26, C.IN).rect(17, 25, 18, 26, C.IN)
    a.rect(22, 15, 22, 28, C.SD).rect(23, 15, 24, 24, C.SH).rect(1, 29, 21, 29, C.SD)
    return a


def belt_v(part):
    """your belt, turned to run up and down: top end, middle, bottom end (where its front shows)"""
    a = Art()
    a.rect(1, 0, 14, 15, C.U3).rect(1, 0, 1, 15, C.SH).rect(14, 0, 14, 15, C.U1).rect(3, 0, 12, 15, C.U2)
    a.rect(3, 0, 3, 15, C.U1).rect(12, 0, 12, 15, C.SH)
    for y in range(3, 16, 4):
        a.rect(3, y, 11, y, C.U1)
    if part == "t":
        a.rect(1, 0, 14, 1, None).rect(1, 2, 14, 3, C.SH).rect(3, 4, 11, 4, C.U1)
    if part == "b":
        a.rect(1, 9, 14, 9, C.SH).rect(1, 10, 14, 12, C.U3).rect(1, 13, 14, 13, C.U1).rect(1, 14, 14, 15, None)
        a.rect(1, 9, 1, 12, C.SH).rect(14, 10, 14, 13, C.U1)
    return a


def loaded_belt(kind):
    """your belt with something riding on it"""
    import carried
    a = Art().blit(next(x.art for x in carried.pieces() if x.name == "belt m"))
    a.rect(4, 9, 13, 9, C.U1).rect(13, 5, 13, 9, C.U1)
    if kind == "carton":
        box(a, 3, 0, 10, 4, 5, [C.OL], [C.U3], C.U3, C.U2, lip=C.OL, r=0)
        return a.rect(7, 1, 8, 5, C.O)
    box(a, 2, 1, 11, 4, 4, [C.BL], [C.BM], C.BL, C.IN, lip=C.SH, r=1)
    return a.rect(6, 2, 8, 2, C.IN).rect(4, 5, 4, 7, C.OL).rect(10, 5, 10, 7, C.OL)


def rollers(part):
    """steel roller deck, joins up sideways: l m r"""
    a = Art()
    a.rect(0, 1, 15, 13, C.SD).rect(0, 1, 15, 1, C.SH).rect(0, 2, 15, 2, C.IN)
    for x in range(0, 16, 4):
        a.rect(x, 3, x, 9, C.SL).rect(x + 1, 3, x + 1, 9, C.SH).rect(x + 2, 3, x + 2, 9, C.SL).rect(x + 3, 3, x + 3, 9, C.SD)
    a.rect(0, 10, 15, 10, C.OL).rect(0, 11, 15, 11, C.O).rect(0, 12, 15, 12, C.OX).rect(0, 13, 15, 13, C.IN)
    for x in (3, 12):
        a.rect(x, 13, x + 1, 15, C.SD).rect(x + 1, 13, x + 1, 15, C.IN)
    if part == "l":
        a.rect(0, 0, 0, 15, None).rect(1, 1, 1, 12, C.OL).rect(1, 13, 1, 13, C.OX)
    if part == "r":
        a.rect(15, 0, 15, 15, None).rect(14, 2, 14, 13, C.OX)
    return a


def xray():
    """3 x 2 scanner the belt runs through: lead curtain in each mouth, screen on top, warning lamp"""
    a = shade(Art(48, 32), 8, 14, 39, 30, S)
    for x0 in (0, 40):                                                            # your belt, row for row
        for y, c in zip(range(17, 31), (C.U3, C.U1, *[C.U2] * 7, C.SH, C.U3, C.U3, C.U3, C.U1)):
            a.rect(x0, y, x0 + 7, y, c)
        for x in (x0 + 3, x0 + 7):
            a.rect(x, 19, x, 25, C.U1)
    hbox(a, 8, 5, 32, 10, 16, C.SH, [(1, C.SM), (12, C.SL), (2, C.SD)], C.SL, C.IN, C.SL)
    a.rect(8, 15, 8, 28, C.SH).rect(34, 7, 37, 12, C.SM)
    for y in (8, 10, 12):
        a.rect(34, y, 37, y, C.SD)
    a.rect(12, 17, 27, 26, C.BM).rect(12, 17, 27, 17, C.BL).rect(12, 17, 12, 26, C.BL)
    a.rect(14, 20, 25, 24, C.SH).rect(14, 24, 25, 24, C.SL)                      # name plate with a case on it
    rows(a, 16, 20, "..III..\n.IIIII.\n.IOIOI.\n.IIIII.", {"I": C.BM, "O": C.SH})
    for i, c in enumerate((C.O, C.Y, C.BL)):
        a.rect(30 + i * 3, 18, 31 + i * 3, 19, c)
    a.rect(30, 22, 37, 22, C.SD).rect(30, 24, 37, 24, C.SD)
    # monitor on the roof
    box(a, 13, 0, 13, 3, 9, [C.SH], [C.SM], C.SL, C.IN, r=0)
    a.rect(14, 4, 24, 9, C.IN).rect(15, 4, 23, 8, C.BM)
    rows(a, 16, 4, ".bbbbb.\nb.yy.ob\nb.yy..b\nbbbbbbb", {"b": C.BL, "y": C.OL, "o": C.O})
    a.rect(29, 5, 31, 8, C.O).rect(29, 4, 30, 5, C.OL).rect(31, 6, 31, 8, C.OX).rect(28, 9, 32, 9, C.IN)
    return a


def scale():
    """2 x 2: platform scale set on the floor, its read-out on a post at the back"""
    a = shade(Art(32, 32), 2, 13, 28, 28, S)
    hbox(a, 2, 11, 27, 15, 4, C.SM, [(3, C.SD)], C.SH, C.IN, C.SH)
    a.rect(5, 13, 25, 23, C.SL).rect(5, 13, 25, 13, C.SD).rect(5, 13, 5, 23, C.SD)
    for y in range(15, 23, 3):
        for x in range(7 + (y % 2) * 2, 25, 4):
            a.rect(x, y, x + 1, y, C.SH)
    a.rect(14, 8, 16, 13, C.SD).rect(14, 8, 14, 13, C.SL)
    box(a, 8, 0, 15, 4, 8, [C.SH], [C.SM], C.SL, C.IN, r=0)
    a.rect(10, 5, 20, 9, C.IN)
    for x in (11, 14, 17):
        a.rect(x, 6, x + 1, 8, C.Y), a.put(x, 7, C.IN)
    return a


def pallet_jack():
    """2 x 2 hand truck for pallets, side on: two long forks flat on the floor, pump, and the handle leaning back"""
    a = shade(Art(32, 32), 3, 18, 29, 29, S)
    for y in (17, 24):                                                           # forks: flat tops, thin edge
        a.rect(11, y, 29, y + 3, C.SL).rect(11, y, 29, y, C.SH).rect(11, y + 4, 29, y + 4, C.SD).rect(30, y + 1, 30, y + 3, C.SD)
        a.rect(26, y + 5, 28, y + 5, C.IN)
    box(a, 4, 15, 9, 10, 5, [C.OL], [C.O], C.OL, C.OX, lip=C.OL)
    a.rect(6, 17, 10, 20, C.OX).rect(7, 17, 10, 19, C.IN)                        # the pump's well
    for k in range(13):                                                          # handle
        x, y = 8 - k // 3, 18 - k
        a.put(x, y, C.SL), a.put(x + 1, y, C.SD)
    a.rect(1, 2, 7, 2, C.OL).rect(1, 3, 7, 3, C.OX).rect(1, 4, 1, 5, C.OX).rect(7, 4, 7, 5, C.OX).rect(2, 6, 6, 6, C.OX)
    a.rect(5, 29, 7, 30, C.IN)
    return a


def bollard():
    a = shade(Art(), 4, 9, 11, 13, S)
    extrude(a, 4, 1, oval(8, 4), 10, [C.Y], [C.Y, C.Y, C.OL], C.OL, C.IN)
    a.rect(6, 2, 8, 2, C.SH)
    for y in (6, 7, 10, 11):
        a.rect(5, y, 10, y, C.U1)
    a.rect(4, 14, 11, 14, C.IN)
    return a


def drum(main, lt, dk):
    """oil drum, one cell: flat lid inside a raised rim, two hoops that follow its curve, dark down the right side"""
    a = shade(Art(), 2, 7, 12, 14, S)
    m = oval(12, 6)
    for i in range(12):
        j1 = max(j for x, j in m if x == i)
        for k in range(10):
            c = dk if i in (9, 10) else C.IN if i == 11 else lt if i == 1 else main
            if k in (4, 7) and 0 < i < 11:
                c = dk if i < 9 else C.IN
            a.put(1 + i, j1 + k, C.IN if k == 9 else c)
    for i, j in m:
        out = any((i + u, j + v) not in m for u, v in ((1, 0), (-1, 0), (0, 1), (0, -1)))
        a.put(1 + i, j, (main if i < 2 else dk if i > 9 else lt) if out else main)
    return a.rect(4, 1, 8, 1, dk).rect(8, 3, 8, 3, C.IN)


def mesh(part):
    """security cage in steel mesh, yellow rails: h, post, v, gate, and corners tl tr bl br"""
    a = Art()

    def h(x0, x1):
        for y in range(3, 12):
            for x in range(x0, x1 + 1):
                if (x + y) % 4 == 0 or (x - y) % 4 == 0:
                    a.put(x, y, C.SM)
        a.rect(x0, 1, x1, 1, C.Y).rect(x0, 2, x1, 2, C.OX).rect(x0, 12, x1, 12, C.SD).rect(x0, 13, x1, 13, C.IN)

    def post(x=6):
        a.rect(x, 0, x + 2, 0, C.SH).rect(x, 1, x, 14, C.SL).rect(x + 1, 1, x + 1, 14, C.SM).rect(x + 2, 1, x + 2, 14, C.IN)
        a.rect(x - 1, 15, x + 3, 15, C.IN)

    def v(y0, y1):
        a.rect(6, y0, 6, y1, C.Y).rect(7, y0, 7, y1, C.SM).rect(8, y0, 8, y1, C.IN)
    if part == "h":
        h(0, 15)
    if part == "post":
        h(0, 15), post()
    if part == "v":
        v(0, 15)
    if part in ("tl", "bl"):
        h(8, 15)
    if part in ("tr", "br"):
        h(0, 6)
    if part in ("tl", "tr"):
        post(), a.rect(6, 15, 8, 15, C.IN)
    if part in ("bl", "br"):
        v(0, 3), post()
    if part == "gate":
        h(0, 15)
        a.rect(0, 0, 1, 14, C.SL).rect(1, 1, 1, 14, C.SD).rect(14, 0, 15, 14, C.SL).rect(15, 1, 15, 14, C.IN)
        a.rect(5, 5, 10, 10, C.IN).rect(5, 5, 9, 9, C.Y).rect(7, 6, 7, 8, C.IN).rect(5, 5, 9, 5, C.SH)
    return a


def charger():
    """1 x 2 forklift charging post: hose and plug, level lights"""
    a = shade(Art(16, 32), 2, 16, 12, 30, S)
    hbox(a, 2, 4, 11, 7, 20, C.BL, [(17, C.BM), (2, C.IN)], C.SH, C.IN, C.SH)
    a.rect(4, 12, 10, 16, C.IN).rect(5, 13, 6, 15, C.Y).rect(8, 13, 9, 13, C.O).rect(8, 14, 9, 15, C.Y)
    rows(a, 4, 18, "..yy\n.yy.\nyyyy\n.yy.\nyy..", {"y": C.Y})
    for x, y in ((13, 14), (14, 15), (14, 16), (14, 17), (14, 18), (14, 19), (13, 20), (13, 21)):
        a.put(x, y, C.U1)
    a.rect(12, 21, 13, 23, C.O).rect(12, 23, 13, 23, C.OX)
    return a


def lockers():
    """2 x 2 staff lockers, hard hats on top"""
    a = shade(Art(32, 32), 1, 14, 29, 30, S, 1)
    hbox(a, 1, 4, 30, 7, 20, C.SL, [(17, C.BM), (2, C.SD)], C.SH, C.IN, C.SH)
    for x in (1, 11, 21):
        a.rect(x + 1, 11, x + 8, 27, C.BM).rect(x, 12, x, 27, C.BL).rect(x + 9, 11, x + 9, 27, C.IN)
        for y in (13, 15):
            a.rect(x + 3, y, x + 6, y, C.IN)
        a.rect(x + 7, 19, x + 7, 21, C.SH)
    a.rect(1, 11, 1, 27, C.BL)
    for x, c, l, d in ((4, C.Y, C.SH, C.OX), (18, C.O, C.OL, C.OX)):
        extrude(a, x, 3, oval(8, 5), 1, [c], [c], d, d)
        a.rect(x + 2, 4, x + 4, 4, l).rect(x, 7, x + 7, 7, c)
    return a


def desk():
    """3 x 2 dispatch counter: computer, parcel, papers"""
    a = shade(Art(48, 32), 1, 16, 46, 30, S, 1)
    hbox(a, 1, 10, 46, 10, 11, C.SL, [(1, C.SD), (3, C.BM), (4, C.BM), (2, C.IN)], C.SH, C.IN, C.SH)
    a.rect(2, 22, 45, 22, C.BL).rect(2, 26, 45, 26, C.BL)
    for x in (16, 31):
        a.rect(x, 21, x, 28, C.IN)
    box(a, 5, 2, 13, 4, 11, [C.SH], [C.SM], C.SL, C.IN, r=0)
    a.rect(7, 7, 15, 12, C.IN).rect(8, 8, 14, 11, C.BM).rect(8, 8, 11, 8, C.BL).rect(8, 10, 12, 10, C.BL)
    a.rect(6, 14, 17, 16, C.SM).rect(6, 14, 17, 14, C.SH).rect(6, 17, 17, 17, C.SD)
    a.rect(22, 12, 28, 17, C.SH).rect(22, 17, 28, 17, C.SD).rect(23, 13, 27, 13, C.SD).rect(23, 15, 26, 15, C.SD)
    a.rect(24, 11, 26, 11, C.O)
    box(a, 34, 6, 10, 5, 7, [C.OL], [C.U3], C.U3, C.U2, lip=C.OL, r=0)
    a.rect(38, 7, 39, 13, C.O)
    return a


def floor_hatch(open_):
    """hatch in the warehouse floor: shut, or open on a ladder"""
    a = Art()
    a.rect(1, 2, 14, 14, C.SD).rect(1, 14, 14, 14, C.SH).rect(14, 2, 14, 14, C.SH).rect(1, 2, 14, 2, C.IN).rect(1, 2, 1, 14, C.IN)
    if not open_:
        a.rect(2, 3, 13, 13, C.SM).rect(2, 3, 12, 3, C.SL).rect(2, 3, 2, 12, C.SL)
        for x, y in ((4, 5), (8, 5), (6, 7), (10, 7), (4, 9), (8, 9), (6, 11), (10, 11)):
            a.rect(x, y, x + 1, y, C.SL)
        a.rect(6, 12, 9, 12, C.IN).rect(6, 13, 9, 13, C.Y)
        return a
    a.rect(2, 3, 13, 13, C.IN).rect(2, 3, 13, 4, C.SD)
    a.rect(5, 3, 5, 12, C.Y).rect(10, 3, 10, 12, C.Y)
    for y in (5, 8, 11):
        a.rect(6, y, 9, y, C.OL if y < 9 else C.OX)
    return a


# ------------------------------------------------------------------ the list
def pieces():
    P = []

    def add(name, art, floor="tarmac", **k):
        P.append(Piece(name, art, floor, **k))
    g = "warehouse walls"
    add("wall", wall(), None, group=g)
    add("column", column(), None, group=g)
    add("shutter, shut", shutter(), None, group=g)
    add("shutter, open", shutter(True), None, group=g, solid="#...#"[:3] + "#.#")
    add("doorway", doorway(), None, group=g, solid="#.")
    add("sliding wall panel", doorway(True), None, group=g, solid="#.")
    add("office window", office(), None, group=g)
    for p in ("l", "r", "b", "bl", "br", "tl", "tr"):
        add("edge " + p, edge(p), None, group=g)
    g = "on the wall"
    for n, f in (("vent", vent), ("extinguisher", extinguisher), ("fuse box", fusebox), ("notice board", noticeboard),
                 ("warning lamp", lamp)):
        add(n, f(), "wall", group=g)
    for n in "1234":
        add("bay plate " + n, plate(n), "wall", group=g)
    import carried
    hatch = Art().blit(next(x.art for x in carried.pieces() if x.name == "tarmac"))
    add("hatch floor", hatch.blit(next(x.art for x in carried.pieces() if x.name == "hatch")), None, solid=False, group="floor paint")
    g = "floor paint"
    for n, a in paint().items():
        add(n, a, solid=False, group=g)
    add("drain", drain(), solid=False, group=g)
    g = "goods"
    for n, f in (("carton", one_carton), ("open carton", open_carton), ("carton pile", carton_pile), ("pallet", empty_pallet),
                 ("pallet stack", pallet_stack), ("loaded pallet", loaded_pallet), ("big crate", big_crate),
                 ("Pokémon carrier", carrier), ("sacks", sacks)):
        add(n, f(), group=g)
    add("racking a", rack("a"), group=g), add("racking b", rack("b"), group=g)
    g = "machines"
    add("air container, blue", uld("blue"), group=g), add("air container, orange", uld("orange"), group=g)
    add("air container, open", uld("blue", True), group=g)
    for p in "tmb":
        add("belt v " + p, belt_v(p), group=g)
    add("x-ray, hatched", xray(), [("hatch floor", 0), ("tarmac", 0)], group=g)
    for p in ("carton", "case"):
        add("belt + " + p, loaded_belt(p), group=g)
    for p in "lmr":
        add("rollers " + p, rollers(p), group=g)
    for n, f in (("x-ray", xray), ("scale", scale), ("pallet jack", pallet_jack), ("bollard", bollard), ("charger", charger),
                 ("lockers", lockers), ("dispatch desk", desk)):
        add(n, f(), group=g)
    add("drum, blue", drum(C.BL, C.SL, C.BM), group=g), add("drum, orange", drum(C.O, C.OL, C.OX), group=g)
    for p in ("h", "post", "v", "gate", "tl", "tr", "bl", "br"):
        add("mesh " + p, mesh(p), group=g)
    add("floor hatch, shut", floor_hatch(False), group=g, solid=False)
    add("floor hatch, open", floor_hatch(True), group=g, solid=False)
    return P
