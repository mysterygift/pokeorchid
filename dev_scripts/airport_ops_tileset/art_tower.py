"""Control tower: the ground-floor hall and the control cab. The cab is the eight-sided room of the tower outside, seen
from within: level along the back, and on the two bevelled walls every line - cap, header, glass, sill, skirting and
the view - drops away at 45 degrees. Palettes 9 (shell), 10 (consoles), 11 (windows), 12 (furniture)."""
from kit import Art, C, Piece
from shapes import box, extrude, hbox, oval, rows, shade, slab

S = C.PS


# ------------------------------------------------------------------ floors (palette 9)
def carpet():
    """carpet tiles laid quarter-turned"""
    a = Art(16, 16, C.P)
    for ox, oy in ((0, 0), (8, 8)):
        for x, y in ((2, 2), (5, 5)):
            a.rect(ox + x, oy + y, ox + x + 1, oy + y, C.PH)
        a.put(ox + 6, oy + 1, C.PL), a.put(ox + 2, oy + 6, C.PL)
    for ox, oy in ((8, 0), (0, 8)):
        for x, y in ((2, 4), (5, 1)):
            a.rect(ox + x, oy + y, ox + x, oy + y + 1, C.PL)
        a.put(ox + 6, oy + 6, C.PH)
    return a


def carpet_shade():
    """the strip under a wall or window"""
    return carpet().rect(0, 0, 15, 2, C.PL).rect(0, 0, 15, 0, C.PS)


def lino():
    a = Art(16, 16, C.LN)
    a.rect(0, 0, 7, 7, C.NL).rect(8, 8, 15, 15, C.NL)
    for x, y in ((0, 0), (8, 8)):
        a.rect(x, y, x + 7, y, C.NH)
    for x, y in ((8, 0), (0, 8)):
        a.rect(x, y + 7, x + 7, y + 7, C.LD)
    return a


def lino_shade():
    a = lino()
    return a.rect(0, 0, 15, 2, C.LD).rect(0, 0, 15, 0, C.NM)


def platform(part):
    """the raised edge of the control floor: two cells, deck edge and riser; l m r, and 'step'"""
    a = Art(16, 16, C.P).blit(carpet())
    a.rect(0, 6, 15, 6, C.PH).rect(0, 7, 15, 8, C.NL).rect(0, 7, 15, 7, C.NH).rect(0, 9, 15, 13, C.NM)
    a.rect(0, 13, 15, 13, C.ND).rect(0, 14, 15, 15, C.PS)
    if part == "step":
        a.rect(0, 5, 15, 15, C.NM)
        for y in (5, 9, 13):
            a.rect(0, y, 15, y, C.Y).rect(0, y + 1, 15, y + 1, C.NL).rect(0, y + 2, 15, y + 2, C.NM).rect(0, y + 3, 15, y + 3, C.ND)
        a.rect(0, 15, 15, 15, C.ND)
    return a


def compass():
    """4 x 4 compass rose set in the hall floor, centred on the two-cell door; the four points in the tower's teal"""
    a = Art(64, 64)
    for y in range(4):
        for x in range(4):
            a.blit(lino(), x * 16, y * 16)
    for y in range(64):
        for x in range(64):
            dx, dy = x - 31.5, y - 31.5
            r = (dx * dx + dy * dy) ** .5
            ax, ay = abs(dx), abs(dy)
            if r < 30:
                a.put(x, y, C.TX if r >= 28 else C.NH if r >= 27 else C.NL)
            if 20 <= r < 21.2:
                a.put(x, y, C.NM)
            u, v = abs(dx + dy) / 1.414, abs(dx - dy) / 1.414
            if min(u, v) <= (19 - max(u, v)) * .3 and max(u, v) < 19:
                a.put(x, y, C.NM if (dx + dy < 0) == (u > v) else C.ND)
            if min(ax, ay) <= (27 - max(ax, ay)) * .26 and max(ax, ay) < 27:     # long points: one half lit, one in shade
                a.put(x, y, C.TE if (dx < 0 if ay > ax else dy < 0) else C.TX)
    return a


# ------------------------------------------------------------------ hall walls (palette 9)
def wall(w=1):
    """2 high: wall top, pale panels, teal band, dark skirting"""
    a = Art(16 * w, 32)
    W = a.w - 1
    a.rect(0, 0, W, 5, C.ND).rect(0, 0, W, 0, C.NK).rect(0, 1, W, 1, C.NM).rect(0, 6, W, 6, C.NK)
    a.rect(0, 7, W, 8, C.NM).rect(0, 9, W, 22, C.NL).rect(0, 23, W, 25, C.TE).rect(0, 25, W, 25, C.TX)
    a.rect(0, 26, W, 28, C.NM).rect(0, 29, W, 30, C.ND).rect(0, 31, W, 31, C.NK)
    for x in range(0, a.w, 16):
        a.rect(x, 9, x, 22, C.NH).rect(x + 15, 9, x + 15, 22, C.NM)
    a.rect(0, 9, W, 9, C.NH)
    return a


def hall_window():
    a = wall()
    a.rect(1, 10, 14, 21, C.ND).rect(2, 11, 13, 20, C.PL).rect(2, 11, 13, 15, C.P).rect(2, 11, 13, 12, C.PH)
    a.rect(4, 13, 5, 13, C.WHITE).rect(3, 14, 4, 14, C.WHITE).rect(7, 11, 8, 20, C.NM).rect(1, 20, 14, 21, C.NH)
    a.rect(1, 22, 14, 22, C.NM)
    return a


def lift(gap=0, back=None):
    """3 x 2 lift, the middle cell is the way in: deep frame, floor lights over the doors. gap: px each leaf has slid
    back (0 shut, 7 open). back: the wall it stands in (the hall's if None)"""
    a = back or wall(3)
    a.rect(10, 4, 37, 31, C.NK).rect(11, 5, 36, 31, C.NM).rect(11, 5, 36, 5, C.NH).rect(11, 5, 11, 31, C.NH).rect(36, 6, 36, 31, C.ND)
    a.rect(13, 7, 34, 10, C.NK)
    for i in range(5):
        a.rect(15 + i * 4, 8, 16 + i * 4, 9, C.Y if i == 1 else C.ND)
    a.rect(16, 12, 31, 31, C.NK)
    a.rect(17, 13, 30, 24, C.NL).rect(17, 13, 30, 14, C.ND).rect(19, 15, 28, 21, C.NK).rect(18, 20, 29, 20, C.NH)      # the car:
    a.rect(21, 17, 26, 17, C.WHITE).rect(17, 23, 30, 23, C.TE).rect(17, 24, 30, 24, C.ND)                              # window, rail
    a.rect(17, 25, 30, 30, C.P).rect(17, 25, 30, 25, C.PL)                                                             # and floor
    for x in (17 - gap, 24 + gap):
        leaf = Art(7, 18, C.NL)
        leaf.rect(0, 0, 6, 1, C.ND).rect(0, 2, 0, 17, C.NH).rect(6, 2, 6, 17, C.NM).rect(2, 4, 4, 14, C.NM).rect(4, 4, 4, 14, C.NH)
        for i in range(7):
            for j in range(18):
                if 17 <= x + i <= 30 and (x + i <= 23) == (x < 24):
                    a.put(x + i, 13 + j, leaf.px[j][i])
    return a.rect(17, 30, 30, 30, C.ND)


def cab_lift(gap=0):
    """the same lift in the cab's solid wall, 3 x 3"""
    back = Art(48, 48)
    for x in (0, 16, 32):
        back.blit(cab_panel(), x, 0)
    low = Art(48, 32)
    low.px = [r[:] for r in back.px[16:]]
    return back.blit(lift(gap, low), 0, 16)


# ------------------------------------------------------------------ inside the lift (palette 9)
def car_wall(stage):
    """5 x 3: the back of the car. Its window looks into the shaft, where the lights go by: three stages, 8 px apart,
    coming round every 24 (0, 1, 2 is the car going up; stage 0 is how it stands). Buttons at the right"""
    a = Art(80, 48, C.NL)
    a.rect(0, 0, 79, 5, C.ND).rect(0, 0, 79, 0, C.NK).rect(0, 1, 79, 1, C.NM).rect(0, 6, 79, 6, C.NK).rect(0, 7, 79, 8, C.NM)
    a.rect(0, 9, 79, 9, C.NH).rect(0, 10, 0, 38, C.NH).rect(79, 10, 79, 38, C.NM)
    a.rect(0, 39, 79, 41, C.TE).rect(0, 41, 79, 41, C.TX).rect(0, 42, 79, 44, C.NM).rect(0, 45, 79, 46, C.ND).rect(0, 47, 79, 47, C.NK)
    a.rect(13, 11, 66, 37, C.ND).rect(13, 11, 66, 11, C.NM).rect(13, 11, 13, 37, C.NM).rect(14, 37, 66, 37, C.NH).rect(66, 12, 66, 37, C.NH)
    a.rect(15, 13, 64, 35, C.NK)
    for y in range(13, 36):
        k = (y - 14 - 8 * stage) % 24
        if k < 3:
            for x in (17, 33, 49):                                                # one to a cell
                a.rect(x, y, x + 13, y, C.NM).rect(x + 1, y, x + 12, y, C.WHITE if k == 1 else C.NL)
    a.rect(11, 31, 68, 31, C.NH).rect(11, 32, 68, 32, C.NL).rect(11, 33, 68, 33, C.ND).rect(10, 31, 10, 33, C.ND).rect(69, 31, 69, 33, C.ND)
    a.rect(70, 15, 78, 35, C.NK).rect(71, 16, 77, 34, C.NM).rect(71, 16, 77, 16, C.NH).rect(71, 16, 71, 34, C.NH)     # the panel:
    a.rect(73, 18, 76, 20, C.NK).rect(74, 19, 75, 19, C.Y)                                                             # floor, buttons
    for y in (23, 26, 29):
        for x in (73, 76):
            a.rect(x, y, x, y + 1, C.Y if (x, y) == (73, 29) else C.WHITE).put(x, y + 1, C.ND)
    return a


def car_floor():
    """5 x 3: rubber tiles, darker along the back wall and the left side"""
    a = Art(80, 48, C.PH)
    for j in range(6):
        for i in range(10):
            a.rect(i * 8 + 1, j * 8 + 1, i * 8 + 6, j * 8 + 6, C.PL if j == 0 or i == 0 else C.P)
    return a.rect(0, 0, 79, 0, C.PS)


def lift_out(tileset, rows, colours, primary="building"):
    """pixels taken from another tileset's metatiles: {colour there: colour here}; anything else stays clear"""
    import tsio
    pair = tsio.Pair("primary/" + primary, "secondary/" + tileset)
    a = Art(16 * len(rows[0]), 16 * len(rows))
    for j, row in enumerate(rows):
        for i, m in enumerate(row):
            for k, e in enumerate(pair.meta(m)):
                t, pal = pair.tile(e & 1023), pair.pal(e >> 12)
                for y in range(8):
                    for x in range(8):
                        v = t[7 - y if e >> 11 & 1 else y][7 - x if e >> 10 & 1 else x]
                        if v and pal[v] in colours:
                            a.put(i * 16 + k % 2 * 8 + x, j * 16 + k // 2 % 2 * 8 + y, colours[pal[v]])
    return a


def stairs(way):
    """the Oceanic Museum's stair arch, pixel for pixel: 3 cells wide, the middle one is the way through"""
    ids = {"up": [(605, 518, 599), (606, 526, 607)], "down": [(609, 519, 611), (610, 527, 612)]}[way]
    grey = {(205, 205, 205): C.M4, (164, 164, 164): C.M5, (123, 123, 123): C.M6, (82, 82, 82): C.M7, (41, 65, 90): C.M8}
    a = lift_out("oceanic_museum", ids, grey)
    return a.rect(0, 0, 7, 31, None).rect(40, 0, 47, 31, None)                   # the museum's own wall


def bin_():
    """gTileset_Facility's waste bin, as it is (metatile 517)"""
    same = {(255, 255, 255): C.WHITE, (213, 222, 246): C.AH, (164, 172, 222): C.AL, (98, 98, 123): C.AD, (65, 74, 106): C.NK,
            (172, 180, 189): C.AG, (139, 148, 164): C.A}
    return lift_out("facility", [(517,)], same, "general")


def cab_panel():
    """1 x 3 stretch of cab wall without a window, for the stairs to go through"""
    a = Art(16, 48)
    for x in range(16):
        for y in range(48):
            a.put(x, y, cab_column(5, y) if y < 9 or y > 36 else C.NM if y in (9, 36) else C.NL)
    return a


def edge(part):
    """hall and cab: the tops of the walls you look over. l r b, corners, and 'void'"""
    a = Art(16, 16, C.NK)
    if part == "void":
        return a
    if part in "lr":
        a.rect(9, 0, 9, 15, C.NM).rect(10, 0, 14, 15, C.ND)
        if part == "r":
            a = Art(16, 16, C.NK).rect(1, 0, 1, 15, C.NM).rect(2, 0, 6, 15, C.ND)
        return a
    a.rect(0, 1, 15, 1, C.NM).rect(0, 2, 15, 6, C.ND)
    if part == "bl":
        a.rect(0, 0, 8, 15, C.NK).rect(9, 0, 9, 6, C.NM).rect(10, 0, 14, 1, C.ND)
    if part == "br":
        a.rect(7, 0, 15, 15, C.NK).rect(1, 0, 1, 1, C.NM).rect(2, 0, 6, 6, C.ND).rect(0, 0, 0, 0, C.NK)
    if part in ("tl", "tr"):
        a = wall()
        if part == "tl":
            a.rect(0, 0, 8, 31, C.NK).rect(9, 0, 9, 31, C.NM).rect(10, 1, 14, 31, C.ND).rect(15, 6, 15, 31, C.NK).rect(9, 0, 15, 0, C.NK)
        else:
            a.rect(7, 0, 15, 31, C.NK).rect(1, 6, 1, 31, C.NM).rect(2, 1, 6, 31, C.ND).rect(0, 6, 0, 31, C.NK)
    return a


# ------------------------------------------------------------------ the cab's windows (palette 11)
CLOUD = {(x, y) for x, y in [(i, 14) for i in range(6, 17)] + [(i, 13) for i in range(7, 15)] + [(i, 12) for i in range(9, 13)]
         + [(i, 18) for i in range(21, 29)] + [(i, 17) for i in range(23, 27)]}


def cab_column(x, y):
    """colour of the cab wall x px along, y px down from its top (0..47); repeats every 32 px"""
    x %= 32
    bands = ((1, C.NK), (2, C.NL), (6, C.ND), (7, C.NK), (9, C.NM))
    for end, c in bands:
        if y < end:
            return c
    if y < 37:
        if y == 9 or y == 36 or x in (0, 31):
            return C.NK
        if x == 1:
            return C.NL                                                          # mullion, lit on its left
        if x == 30:
            return C.ND
        if (x, y) in CLOUD:
            return C.WHITE
        if (x - 2) + (y - 10) in (3, 4, 7) and y < 18:
            return C.S3                                                          # glint, top left corner
        for end, c in ((14, C.S1), (19, C.S2), (24, C.S3), (26, C.GB), (28, C.GA)):
            if y < end:
                return c
        if y < 33:
            return C.WHITE if y == 30 and (x // 4) % 2 else C.RW
        return C.GA if y < 35 else C.GB
    for end, c in ((38, C.NH), (40, C.NL), (41, C.ND), (45, C.NM), (46, C.M2), (47, C.ND)):
        if y < end:
            return c
    return C.NK


def cab_wall():
    a = Art(32, 48)
    for x in range(32):
        for y in range(48):
            a.put(x, y, cab_column(x, y))
    return a


def cab_bevel(side):
    """3 x 6. The left wall: from the back wall's end it runs down and outwards, one px down for each px out"""
    a = Art(48, 96)
    for x in range(48):
        drop = 48 - x                                                            # the outer end stands 48 px lower
        for y in range(96):
            if y < drop:
                a.put(x, y, C.NK)
            elif y - drop < 48:
                a.put(x, y, cab_column(x + 16, y - drop))
    return a.hflip() if side == "r" else a


def cab_side(side, part="m"):
    """the side walls run straight away from you, so only their top and the edge of the sill show"""
    a = Art(16, 16)
    a.rect(0, 0, 8, 15, C.NK).rect(9, 0, 9, 15, C.NM).rect(10, 0, 13, 15, C.ND).rect(14, 0, 15, 15, C.NL)
    if part == "t":                                                              # follows the bevels into the corner
        for x in range(9, 16):
            a.rect(x, 0, x, 15 - x, C.NK).put(x, 16 - x, C.NL), a.put(x, 17 - x, C.ND)
    if part == "b":
        for x in range(9, 16):
            for k, c in enumerate((C.ND, C.NM)):
                a.put(x, x - 1 + k, c)
            a.rect(x, x + 1, x, 15, C.NK)
    return a.hflip() if side == "r" else a


def cab_front(part):
    """the wall nearest you, seen from above: its two bevels (3 x 3) and the middle"""
    prof = (C.NL, C.NL, C.ND, C.ND, C.ND, C.NM, C.NK)                             # sill first, then the wall's top
    if part == "m":
        a = Art(16, 16)
        for y, c in enumerate(prof):
            a.rect(0, 8 + y, 15, 8 + y, c)
        return a.rect(0, 15, 15, 15, C.NK)
    a = Art(48, 48)
    for x in range(48):
        top = x - 7                                                              # joins the middle piece at its right end
        for y in range(48):
            if top <= y < top + 7:
                a.put(x, y, prof[y - top])
            elif y >= top + 7:
                a.put(x, y, C.NK)
    return a.hflip() if part == "r" else a


# ------------------------------------------------------------------ on the hall wall
def clocks():
    """2 x 2 overlay: three cities' time over name plates (palette 9)"""
    a = Art(32, 32)
    for i, (x, hands) in enumerate(((1, ((4, 2), (4, 3), (5, 4))), (11, ((4, 3), (3, 4), (2, 4))), (21, ((4, 2), (4, 3), (5, 5))))):
        for u, v in oval(10, 10):
            e = (u - 4.5) ** 2 + (v - 4.5) ** 2 > 15
            a.put(x + u, 9 + v, (C.NM if u + v < 8 else C.NK) if e else C.WHITE)
        a.put(x + 4, 13, C.NK)
        for u, v in hands:
            a.put(x + u, 9 + v, C.NK)
        a.rect(x + 2, 20, x + 7, 21, C.NK).rect(x + 3, 20, x + 6, 20, C.Y)
    return a


def plaque():
    """the airport's badge: a wing and a tower in teal"""
    a = Art(16, 32)
    rows(a, 2, 9, """
.kkkkkkkkkk.
kttttttttttd
ktttwwwwtttd
kttttwwttttd
kwwttwwttwwd
ktwwwwwwwwtd
kttwwwwwwttd
kttttwwttttd
.dttwwwwttd.
..dttttttd..
...dddddd...""", {"k": C.NM, "t": C.TE, "d": C.TX, "w": C.WHITE})
    return a


def weather_map():
    """3 x 2 wall screen: the region, its airways and a storm (palette 10, flat like any wall panel)"""
    a = Art(48, 32)
    a.rect(1, 7, 46, 23, C.NK).rect(1, 7, 45, 7, C.AL).rect(1, 7, 1, 22, C.AL).rect(2, 8, 45, 22, C.SC)
    rows(a, 5, 10, """
....gggg.......................
..ggggggggg............ggg.....
.gggggggggggg.........ggggg....
..ggggggggggg.......gggggggg...
....ggggggg..........ggggggg...
......ggg..............ggg.....
.......g.......................
...................gggg........
....ggg...........gggggg.......
...ggggg...........ggg.........""", {"g": C.GD})
    for x, y in ((12, 12), (15, 12), (18, 13), (21, 13), (24, 14), (27, 13), (30, 13)):
        a.rect(x, y, x + 1, y, C.WHITE)
    for x, y, c in ((10, 12, C.AB), (32, 13, C.AB), (27, 19, C.AB)):
        a.rect(x, y, x + 1, y + 1, c)
    for u, v in oval(7, 5):
        a.put(36 + u, 15 + v, C.BB)
    a.rect(38, 16, 40, 17, C.CY).rect(39, 18, 39, 18, C.WHITE)
    for x in (3, 44):
        a.rect(x, 9, x, 21, C.GD)
    return a


def strip_board():
    """2 x 2 board of flight strips on the wall"""
    a = Art(32, 32)
    a.rect(1, 7, 30, 23, C.NK).rect(1, 7, 29, 7, C.AH).rect(1, 7, 1, 22, C.AH).rect(2, 8, 29, 22, C.A)
    for i, x in enumerate((3, 12, 21)):
        a.rect(x, 8, x + 7, 8, C.AL)
        for j in range(4 - (i == 1) - 2 * (i == 2)):
            y = 10 + j * 3
            a.rect(x, y, x + 7, y + 1, C.WHITE).rect(x, y, x + 1, y + 1, (C.AB, C.CY, C.RE)[(i + j) % 3])
            a.rect(x + 3, y + 1, x + 6, y + 1, C.AL).rect(x, y + 2, x + 7, y + 2, C.AD)
    return a


# ------------------------------------------------------------------ consoles (palette 10)
def screen(a, x, y, w, h, kind):
    a.rect(x, y, x + w - 1, y + h - 1, C.SC)
    if kind == "radar":
        m = oval(w - 1, h)
        for u, v in m:
            if any((u + i, v + j) not in m for i, j in ((1, 0), (-1, 0), (0, 1), (0, -1))):
                a.put(x + u, y + v, C.GD)
        a.rect(x + 4, y + 1, x + 4, y + 3, C.GR).put(x + 6, y + 4, C.GR)
    if kind == "list":
        for j, (c, n) in enumerate(((C.AB, 6), (C.GR, 4), (C.GR, 7))):
            a.rect(x + 1, y + 1 + 2 * j, x + n, y + 1 + 2 * j, c)
    if kind == "map":
        a.rect(x, y, x + w - 1, y + h - 1, C.BB).rect(x + 1, y + 1, x + 3, y + 3, C.GR).rect(x + 5, y + 3, x + 8, y + 5, C.GR)
        a.put(x + 4, y + 2, C.WHITE)
    return a


def worktop(a, x0, x1, y0, y1, left=True, right=True):
    """a desk's top: flat and pale, thin grey line behind, light rolled edge in front, then a dark line"""
    a.rect(x0, y0, x1, y0, C.AD).rect(x0, y0 + 1, x1, y1 - 2, C.AH).rect(x0, y1 - 1, x1, y1 - 1, C.WHITE).rect(x0, y1, x1, y1, C.NK)
    if left:
        a.rect(x0, y0, x0, y1 - 1, C.AD).put(x0, y0, None)
    if right:
        a.rect(x1, y0 + 1, x1, y1, C.NK).put(x1, y0, None)
    return a


def desk_base(left=False, right=False):
    """1 x 2 slice of the long desk: worktop in full, closed front one step darker, plinth, and its shadow"""
    a = Art(16, 32)
    x0, x1 = 1 if left else 0, 14 if right else 15
    a.rect(x0 + (3 if left else 0), 30, 15, 30, C.PS)
    if right:
        a.rect(15, 15, 15, 30, C.PS)
    worktop(a, x0, x1, 11, 22, left, right)
    a.rect(x0, 23, x1, 27, C.AL).rect(x0, 28, x1, 28, C.A).rect(x0, 29, x1, 29, C.NK)
    if left:
        a.rect(1, 23, 1, 28, C.AD)
    if right:
        return a.rect(14, 23, 14, 29, C.NK)
    return a.rect(15, 23, 15, 27, C.A)


def monitor(a, kind):
    """white casing: its top, a flat dark screen, a lilac chin; a keyboard in front"""
    a.rect(2, 1, 13, 1, C.AD).rect(1, 2, 1, 13, C.AD).rect(14, 2, 14, 13, C.NK).rect(2, 14, 13, 14, C.NK)
    a.rect(2, 2, 13, 3, C.WHITE).rect(2, 4, 13, 11, C.AH).rect(2, 12, 13, 13, C.AL).rect(3, 4, 12, 11, C.AD)
    screen(a, 3, 5, 10, 7, kind)
    a.put(11, 12, C.GR)
    a.rect(2, 17, 11, 18, C.WHITE).rect(2, 19, 11, 19, C.A)
    for k in (3, 5, 7, 9):
        a.put(k, 18, C.AL)
    return a.rect(13, 18, 13, 19, C.AL)


def console(kind):
    a = desk_base(kind == "l", kind == "r")
    if kind in ("radar", "list", "map"):
        monitor(a, kind)
    if kind == "strips":                                                         # flight strips in a sloping rack
        a.rect(2, 5, 13, 5, C.AD).rect(1, 6, 1, 18, C.AD).rect(14, 6, 14, 18, C.NK).rect(2, 19, 13, 19, C.NK)
        a.rect(2, 6, 13, 7, C.WHITE).rect(2, 8, 13, 18, C.AL)
        for j, c in enumerate((C.CY, C.AB, C.CY, C.RE)):
            y = 8 + j * 3
            a.rect(3, y, 12, y + 1, C.WHITE).rect(3, y, 4, y + 1, c).rect(6, y + 1, 10, y + 1, C.AG)
    if kind == "radio":
        a.rect(2, 4, 13, 4, C.AD).rect(1, 5, 1, 13, C.AD).rect(14, 5, 14, 13, C.NK).rect(2, 14, 13, 14, C.NK)
        a.rect(2, 5, 13, 7, C.WHITE).rect(2, 8, 13, 13, C.AL)
        for k, c in enumerate((C.GR, C.AB, C.RE)):
            a.rect(3 + 3 * k, 9, 4 + 3 * k, 10, c)
        a.rect(3, 12, 12, 12, C.AD).rect(12, 9, 12, 10, C.AD)
        a.rect(4, 16, 6, 17, C.AD).rect(6, 18, 7, 18, C.NK).rect(6, 19, 9, 19, C.A)  # microphone on its stand
        a.rect(10, 16, 12, 18, C.WHITE).rect(10, 19, 12, 19, C.AL).put(11, 17, C.AL)
    if kind == "l":                                                              # papers and a mug
        a.rect(4, 14, 8, 18, C.WHITE).rect(4, 19, 8, 19, C.AL).rect(5, 15, 7, 15, C.AL).rect(5, 17, 7, 17, C.AL)
        a.rect(11, 15, 13, 18, C.CY).rect(11, 15, 13, 15, C.BB).rect(11, 18, 13, 18, C.BB)
    if kind == "r":                                                              # a pile of folders
        a.rect(3, 14, 10, 17, C.AB).rect(3, 14, 10, 14, C.WHITE).rect(3, 18, 10, 18, C.BB).rect(3, 19, 10, 19, C.A).rect(5, 15, 8, 16, C.WHITE)
    return a


def console_back(part):
    """the same desk from behind, for operators who face you"""
    a = Art(16, 32)
    left, right = part == "l", part == "r"
    x0, x1 = 1 if left else 0, 14 if right else 15
    a.rect(x0 + (3 if left else 0), 30, 15, 30, C.PS)
    if right:
        a.rect(15, 13, 15, 30, C.PS)
    worktop(a, x0, x1, 7, 14, left, right)
    a.rect(x0, 15, x1, 27, C.AL).rect(x0, 28, x1, 28, C.A).rect(x0, 29, x1, 29, C.NK)
    if left:
        a.rect(1, 15, 1, 28, C.AD)
    if right:
        a.rect(14, 15, 14, 29, C.NK)
    else:
        a.rect(15, 15, 15, 27, C.A)
    if part == "m":
        a.rect(2, 0, 13, 0, C.AD).rect(1, 1, 1, 11, C.AD).rect(14, 1, 14, 11, C.NK).rect(2, 12, 13, 12, C.NK)
        a.rect(2, 1, 13, 3, C.WHITE).rect(2, 4, 13, 11, C.AL)
        for y in (6, 8):
            a.rect(4, y, 11, y, C.AD)
        a.rect(3, 18, 12, 24, C.A).rect(4, 19, 12, 24, C.AL)                     # panel let into the front
    return a


def rounded(a, x, y, w, d, h, top, side, dk):
    """a round thing in matte metal: flat lid, plain side with one step of shade down the right, thin outline.
    side: (lit, main, shade)"""
    m = oval(w, d)
    for i in range(w):
        js = [j for u, j in m if u == i]
        f = (i + .5) / w
        for k in range(1, h + 1):
            c = side[0] if f < .12 else side[1] if f < .8 else side[2]
            a.put(x + i, y + max(js) + k, C.NK if k == h or i == w - 1 else C.AD if i == 0 else c)
    for i, j in m:
        out = [n for n in ((-1, 0), (0, -1), (1, 0), (0, 1)) if (i + n[0], j + n[1]) not in m]
        a.put(x + i, y + j, top if not out or (0, 1) in out else C.AD)
    return a


def radar_table():
    """3 x 3 round plotting table, in the same pale matte metal as the desks: the scope lies flat in its top"""
    a = Art(48, 48)
    for u, v in oval(44, 22):
        a.put(4 + u, 23 + v, C.PS)
    rounded(a, 10, 24, 28, 12, 7, C.AL, (C.A, C.A, C.A), C.NK)                    # pedestal
    rounded(a, 2, 3, 44, 27, 7, C.AH, (C.AL, C.AL, C.A), C.NK)
    s = oval(34, 18)
    cx, cy = 16.5, 8.5
    for u, v in s:
        out = any((u + i, v + j) not in s for i, j in ((1, 0), (-1, 0), (0, 1), (0, -1)))
        dx, dy = (u - cx) / 17, (v - cy) / 9
        r = (dx * dx + dy * dy) ** .5
        c = C.SC
        if dy < 0 and 0 < dx < -dy * 1.1 and r < .9:                             # the sweep, one flat tone
            c = C.GD
        a.put(7 + u, 7 + v, (C.AD if v < 9 else C.A) if out else c)
    for u, v in oval(20, 10):
        ring = any((u + i, v + j) not in oval(20, 10) for i, j in ((1, 0), (-1, 0), (0, 1), (0, -1)))
        if ring:
            a.put(14 + u, 11 + v, C.GD)
    for k in range(7):
        a.put(24 + k, 15 - k, C.GR)
    for u, v in ((6, 5), (22, 12), (11, 13)):
        a.rect(7 + u, 7 + v, 8 + u, 7 + v, C.GR)
    for k, c in enumerate((C.RE, C.AB, C.GR)):
        a.rect(19 + k * 4, 27, 20 + k * 4, 27, c)
    return a


def upright(a, x, y, w, d, h):
    """a standing cabinet: white top, lilac front, the same outline as the desks"""
    a.rect(x + 1, y, x + w - 2, y, C.AD).rect(x, y + 1, x, y + d + h - 2, C.AD).rect(x + w - 1, y + 1, x + w - 1, y + d + h - 1, C.NK)
    a.rect(x + 1, y + 1, x + w - 2, y + d - 2, C.WHITE).rect(x + 1, y + d - 1, x + w - 2, y + d - 1, C.AH)
    a.rect(x + 1, y + d, x + w - 2, y + d + h - 3, C.AL).rect(x + 1, y + d + h - 2, x + w - 2, y + d + h - 2, C.A)
    return a.rect(x, y + d + h - 1, x + w - 1, y + d + h - 1, C.NK)


def server(kind):
    """1 x 2 equipment rack"""
    a = shade(Art(16, 32), 1, 14, 13, 29, S)
    upright(a, 1, 2, 13, 8, 20)
    for j in range(4 if kind == "a" else 3):
        if kind == "a":
            y = 11 + j * 4
            a.rect(3, y, 11, y + 2, C.AD).rect(4, y + 1, 4, y + 1, C.GR).put(6, y + 1, C.AB if j % 2 else C.GR).rect(8, y + 1, 10, y + 1, C.AL)
        elif j == 1:
            a.rect(3, 16, 11, 20, C.AD).rect(4, 17, 10, 19, C.SC).rect(5, 18, 8, 18, C.GR)
        else:
            y = 11 if j == 0 else 22
            for k in (0, 2):
                a.rect(3, y + k, 11, y + k, C.AD)
            a.rect(10, y + 1, 11, y + 1, C.RE if j else C.AB)
    return a


def telescope():
    """1 x 2 binoculars on a post, pointing out of the window"""
    a = shade(Art(16, 32), 4, 25, 11, 29, S)
    rounded(a, 3, 23, 10, 5, 3, C.AH, (C.AL, C.AL, C.A), C.NK)
    for x, c in ((6, C.AD), (7, C.AH), (8, C.AL), (9, C.NK)):
        a.rect(x, 11, x, 25, c)
    for x in (2, 9):                                                             # barrels: tops, then the eyepieces
        a.rect(x + 1, 2, x + 3, 2, C.AD).rect(x, 3, x, 10, C.AD).rect(x + 4, 3, x + 4, 10, C.NK).rect(x + 1, 11, x + 3, 11, C.NK)
        a.rect(x + 1, 3, x + 3, 8, C.BB).rect(x + 1, 3, x + 1, 8, C.CY).rect(x + 1, 9, x + 3, 10, C.SC)
    return a.rect(7, 5, 8, 7, C.AL).rect(7, 8, 8, 8, C.NK)


def weather_post():
    """1 x 2 instrument cabinet: wind dial and a trace, cups on the roof"""
    a = shade(Art(16, 32), 1, 14, 13, 29, S)
    upright(a, 1, 4, 13, 7, 19)
    for u, v in oval(9, 8):
        out = any((u + i, v + j) not in oval(9, 8) for i, j in ((1, 0), (-1, 0), (0, 1), (0, -1)))
        a.put(3 + u, 12 + v, C.AD if out else C.WHITE)
    for x, y in ((7, 16), (8, 15), (9, 14)):
        a.put(x, y, C.RE)
    a.rect(3, 21, 11, 25, C.AD).rect(4, 22, 10, 24, C.SC).rect(5, 23, 6, 23, C.GR).put(7, 22, C.GR).rect(8, 23, 9, 23, C.GR)
    return a.rect(7, 1, 7, 6, C.AD).rect(4, 1, 10, 1, C.AD).put(4, 2, C.NK).put(10, 2, C.NK)


def cooler():
    a = shade(Art(16, 32), 2, 16, 12, 29, S)
    upright(a, 2, 12, 12, 5, 14)
    a.rect(5, 1, 10, 1, C.BB).rect(4, 2, 4, 12, C.BB).rect(11, 2, 11, 12, C.BB).rect(5, 13, 10, 13, C.BB)
    a.rect(5, 2, 10, 12, C.CY).rect(5, 2, 10, 3, C.WHITE).rect(5, 5, 5, 9, C.WHITE).rect(10, 4, 10, 12, C.BB)
    a.rect(5, 19, 6, 20, C.BB).rect(9, 19, 10, 20, C.RE)
    return a.rect(4, 23, 11, 23, C.AD).rect(4, 24, 11, 24, C.AH)


# ------------------------------------------------------------------ furniture (palette 12)
def chair(way):
    """swivel chair. Seen from behind (up) the backrest hides the seat; from the front and sides the whole pad shows"""
    a = Art()
    for u, v in oval(12, 4):
        a.put(2 + u, 12 + v, C.PS)
    a.rect(7, 10, 8, 13, C.ND).rect(3, 13, 12, 13, C.NK).rect(5, 14, 10, 14, C.NK)

    def pad(x, y, w, d, h):
        """cushion: top face, lit front edge, side below; cut corners"""
        a.rect(x + 1, y, x + w - 2, y + d + h - 1, C.VD).rect(x, y + 1, x + w - 1, y + d + h - 2, C.VD)
        a.rect(x + 1, y, x + w - 3, y, C.VL).rect(x, y + 1, x, y + d - 1, C.VL).rect(x + 1, y + 1, x + w - 2, y + d - 2, C.V)
        a.rect(x + 1, y + d - 1, x + w - 2, y + d - 1, C.VL)
        a.rect(x + 1, y + d, x + w - 2, y + d + h - 2, C.V if h > 3 else C.VD)
    if way == "up":
        a.rect(1, 7, 14, 8, C.ND).rect(1, 9, 1, 9, C.NK).rect(14, 8, 14, 9, C.NK)   # armrests
        pad(3, 1, 10, 3, 8)
        a.rect(5, 6, 10, 7, C.VD)
    if way == "down":
        pad(3, 0, 10, 3, 6)
        a.rect(1, 6, 2, 8, C.ND).rect(13, 6, 14, 8, C.ND).rect(13, 9, 14, 9, C.NK).rect(1, 9, 2, 9, C.NK)
        pad(3, 5, 10, 5, 2)
    if way in ("right", "left"):
        pad(3, 4, 11, 6, 2)
        pad(1, 0, 4, 6, 5)
        a.rect(6, 5, 10, 5, C.ND)
        if way == "left":
            a = a.hflip()
    return a


def sofa():
    """3 x 2, against a wall"""
    a = shade(Art(48, 32), 1, 17, 45, 29, S)
    a.rect(1, 29, 46, 30, C.VD)
    hbox(a, 2, 6, 44, 5, 9, C.VL, [(8, C.V)], C.VL, C.VD, C.VL)                    # back
    hbox(a, 4, 14, 40, 10, 6, C.V, [(3, C.V), (2, C.VD)], C.VL, C.VD, C.VL)       # seat
    for x in (17, 30):
        a.rect(x, 14, x, 24, C.VD), a.rect(x + 1, 14, x + 1, 22, C.VL)
    for x in (1, 41):                                                            # arms
        box(a, x, 11, 6, 11, 8, [C.VL], [C.V], C.VL, C.VD, lip=C.VL)
    return a


def plant():
    a = shade(Art(16, 32), 3, 24, 12, 29, S)
    extrude(a, 3, 20, oval(10, 5), 6, [C.EH], [C.WHITE, C.NL, C.ND], C.NL, C.ND, lip=C.WHITE)
    for u, v in oval(7, 3):
        a.put(5 + u, 21 + v, C.ED)
    blades = ((7, 20, -6, -9), (8, 20, 6, -10), (7, 20, -2, -16), (8, 20, 3, -17), (7, 21, -7, -3), (8, 21, 7, -4), (7, 20, -5, -14), (8, 20, 6, -14))
    for i, (x, y, dx, dy) in enumerate(blades):
        n = max(abs(dx), abs(dy))
        for k in range(n + 1):
            t = k / n
            px, py = x + dx * t, y + dy * t + 4 * t * t * (abs(dx) / 7)
            w = 1.6 * (1 - abs(t - .45) * 1.5)
            for q in range(-2, 3):
                if abs(q) <= w:
                    X = round(px + q)
                    if 0 <= X < 16:
                        a.put(X, max(1, round(py)), C.LL if q < 0 else C.LF if q < 1.2 else C.LX)
        a.put(round(x + dx * .5) + (1 if dx > 0 else -1), round(y + dy * .5) + 2, C.LX)
    return a


def bookshelf():
    """2 x 2: flight manuals and binders, standing back on the shelves"""
    a = shade(Art(32, 32), 1, 14, 30, 30, S, 1)
    hbox(a, 0, 1, 31, 7, 22, C.EL, [(21, C.E)], C.EH, C.ED, C.EH)
    for y, seq in ((10, "rrngbbrnngrrb"), (20, "gbbnrrgnnbbgr")):
        a.rect(2, y, 28, y + 7, C.NK)
        x = 3
        for i, ch in enumerate(seq):
            m, l = {"r": (C.V, C.VL), "g": (C.LF, C.LL), "n": (C.NL, C.WHITE), "b": (C.ND, C.NL)}[ch]
            t = 1 + (i * 7 % 3 == 0)
            a.rect(x, y + t, x + 1, y + 6, m).rect(x, y + t, x, y + 6, l)
            x += 2
        a.rect(2, y + 7, 28, y + 8, C.EL).rect(2, y + 7, 28, y + 7, C.ED)
    a.rect(0, 30, 30, 30, C.NK)
    box(a, 20, 0, 7, 3, 4, [C.WHITE], [C.NL], C.NL, C.ND, r=0)
    return a


def front_desk():
    """3 x 2 reception desk in oak, bell and visitors' book"""
    a = shade(Art(48, 32), 1, 16, 46, 30, S, 1)
    hbox(a, 1, 8, 46, 11, 12, C.EL, [(1, C.ED), (9, C.E), (1, C.NK)], C.EH, C.ED, C.EH)
    for x in (12, 24, 36):
        a.rect(x, 20, x, 28, C.ED).rect(x + 1, 20, x + 1, 28, C.EL)
    a.rect(2, 20, 2, 28, C.EL).rect(2, 27, 45, 28, C.ED)
    a.rect(7, 10, 18, 16, C.WHITE).rect(7, 16, 18, 16, C.ND).rect(12, 10, 13, 16, C.NL)
    for y in (11, 13):
        a.rect(8, y, 11, y, C.ND), a.rect(14, y, 17, y, C.ND)
    extrude(a, 24, 11, oval(6, 4), 1, [C.EH], [C.EL], C.EL, C.ED)
    box(a, 33, 2, 11, 4, 10, [C.WHITE], [C.NL], C.NL, C.ND, r=0)
    for y in (8, 10, 12):
        a.rect(36, y, 41, y, C.ND)
    return a


def cabinet():
    """1 x 2 filing cabinet, three drawers, a folder left on top (palette 10)"""
    a = shade(Art(16, 32), 1, 14, 13, 29, S)
    upright(a, 1, 4, 13, 7, 19)
    for y in (12, 17, 22):
        a.rect(2, y + 4, 12, y + 4, C.A).rect(5, y + 1, 9, y + 1, C.WHITE).rect(5, y + 2, 9, y + 2, C.AD)
    return a.rect(3, 6, 8, 8, C.AB).rect(3, 9, 8, 9, C.A)


def coffee():
    """2 x 2 oak counter: coffee machine, cups"""
    a = shade(Art(32, 32), 1, 16, 29, 30, S)
    hbox(a, 1, 11, 30, 9, 11, C.EL, [(1, C.ED), (8, C.E), (1, C.NK)], C.EH, C.ED, C.EH)
    a.rect(15, 21, 15, 28, C.ED).rect(16, 21, 16, 28, C.EL).rect(12, 23, 13, 24, C.EH).rect(18, 23, 19, 24, C.EH)
    box(a, 4, 1, 12, 4, 13, [C.VL], [C.V], C.VL, C.VD, r=0)
    a.rect(6, 6, 13, 7, C.NL).rect(6, 9, 13, 15, C.NK).rect(6, 15, 13, 16, C.ND)
    a.rect(8, 12, 11, 14, C.WHITE).rect(8, 12, 11, 12, C.ED)
    for x, y in ((18, 14), (22, 14), (26, 14)):
        a.rect(x, y, x + 2, y + 2, C.WHITE).rect(x, y, x + 2, y, C.ED).rect(x, y + 3, x + 2, y + 3, C.ND)
    return a


def model_plane():
    """1 x 2: an airliner on a stand under the hall lights"""
    a = shade(Art(16, 32), 2, 21, 13, 29, S)
    hbox(a, 2, 17, 12, 5, 9, C.EL, [(8, C.E)], C.EH, C.ED, C.EH)
    a.rect(5, 25, 10, 27, C.EH).rect(5, 27, 10, 27, C.ED).rect(7, 13, 8, 19, C.ND).rect(5, 19, 10, 19, C.ND)
    rows(a, 0, 1, """
.......ww.......
......wwnd......
......wcnd......
......wwnd......
......wwnd......
....wwwwndnn....
..wwwwwwndnnnn..
wwwvvwwwndnvvnnd
wdddd.wwnd.dddd.
......wwnd......
......wwnd......
....wvwwndvd....
....dd.wn.dd....
.......vd.......""", {"w": C.WHITE, "n": C.NL, "d": C.ND, "c": C.ND, "v": C.V})
    return a


def on_lino(a):
    """the pale hall floor takes a paler shadow (palette 8)"""
    b = Art(a.w, a.h)
    b.px = [[C.NM if c == C.PS else c for c in r] for r in a.px]
    return b


def pieces():
    P = []

    def add(name, art, floor="carpet", **k):
        P.append(Piece(name, art, floor, **k))
    g = "tower shell"
    add("carpet", carpet(), None, solid=False, group=g), add("carpet, shade", carpet_shade(), None, solid=False, group=g)
    add("lino", lino(), None, solid=False, group=g), add("lino, shade", lino_shade(), None, solid=False, group=g)
    add("platform edge", platform("m"), None, group=g), add("platform step", platform("step"), None, solid=False, group=g)
    add("compass", compass(), None, solid=False, group=g)
    add("hall wall", wall(), None, group=g), add("hall window", hall_window(), None, group=g)
    add("lift, shut", lift(), None, group=g, solid="####.#"), add("lift, open", lift(7), None, group=g, solid="####.#")
    add("stairs up", stairs("up"), "hall wall", group=g, solid="####.#")
    add("stairs down", stairs("down"), "hall wall", group=g, solid="####.#")
    for p in ("l", "r", "b", "bl", "br", "tl", "tr", "void"):
        add("tower edge " + p, edge(p), None, group=g)
    for n, f in (("clocks", clocks), ("badge", plaque), ("wall screen", weather_map), ("strip board", strip_board)):
        add(n, f(), "hall wall", group="on the hall wall")
    g = "control cab"
    add("cab window", cab_wall(), None, group=g)
    add("cab panel", cab_panel(), None, group=g)
    for w in ("up", "down"):
        add("cab stairs " + w, Art(48, 48).blit(stairs(w), 0, 16), "cab panel", group=g, solid="#######.#")
    add("cab lift, shut", cab_lift(), None, group=g, solid="#######.#")
    add("cab bevel l", cab_bevel("l"), group=g), add("cab bevel r", cab_bevel("r"), group=g)
    add("cab side l", cab_side("l"), None, group=g), add("cab side r", cab_side("r"), None, group=g)
    for p in "tb":
        for q in "lr":
            add("cab side %s %s" % (q, p), cab_side(q, p), None, group=g)
    add("cab front", cab_front("m"), group=g)
    add("cab front l", cab_front("l"), group=g), add("cab front r", cab_front("r"), group=g)
    g = "inside the lift"
    for k in range(3):
        add("car wall %d" % k, car_wall(k), None, group=g)
    add("car floor", car_floor(), None, solid=False, group=g)
    g = "consoles"
    for k in ("l", "radar", "list", "map", "strips", "radio", "r"):
        add("console " + k, console(k), group=g, over=0)
    for k in "lmr":
        add("console back " + k, console_back(k), group=g, over=1)
    add("radar table", radar_table(), group=g)
    for n, f in (("rack a", lambda: server("a")), ("rack b", lambda: server("b")), ("binoculars", telescope),
                 ("weather post", weather_post)):
        add(n, f(), group=g)
    g = "furniture"
    for w in ("up", "down", "left", "right"):
        add("chair " + w, chair(w), group=g, solid=False)
    for n, f in (("water cooler", cooler), ("bookshelf", bookshelf), ("filing cabinet", cabinet), ("coffee bar", coffee),
                 ("bin", bin_)):
        add(n, f(), group=g)
    for n, f in (("sofa", sofa), ("plant", plant), ("model plane", model_plane), ("front desk", front_desk)):
        add(n, on_lino(f()), "lino", group=g)
    return P


def either_floor():
    """furniture for the floors between hall and cab: the same props on the other floor, each with that floor's shadow"""
    P = []
    for n, f in (("sofa", sofa), ("plant", plant), ("model plane", model_plane), ("front desk", front_desk)):
        P.append(Piece(n + " | carpet", f(), "carpet", group="furniture on carpet"))
    for n, f in (("bookshelf", bookshelf), ("coffee bar", coffee), ("bin", bin_)):       # (the grey ones have no lino shadow)
        P.append(Piece(n + " | lino", on_lino(f()), "lino", group="furniture on lino"))
    for w in ("up", "down", "left", "right"):
        P.append(Piece("chair %s | lino" % w, on_lino(chair(w)), "lino", solid=False, group="furniture on lino"))
    return P
