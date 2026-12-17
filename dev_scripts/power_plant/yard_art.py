"""The outdoor detailing pass: small pieces that finish the joins (pipe ends, beam landings, overhead wires) and wear the ground (cracks,
scorch, oil). v1 = first pass, v2 = second. Same colours as art.py; the ground marks use the tarmac's own six."""
import math, sys
import art
from art import Art, depth, outline, ovalmask, WHITE, PALE, MIST, HAZE, GREY, SLATE, STEEL, NAVY, YEL, YEL_D, INK, SKY, RED

TAR, TAR_L, TAR_D = (123, 131, 156), (164, 156, 164), (98, 98, 123)


# ------------------------------------------------------------------ a pipe going to ground, 1 x 1. side = where the rest of the pipe is
def pipe_end_v1(side):
    a = Art(16, 16)
    if side in "ew": a.rect(*((6, 4, 15, 10) if side == "e" else (0, 4, 9, 10)), PALE); a.rect(*((3, 4, 8, 13) if side == "e" else (7, 4, 12, 13)), HAZE)
    else: a.rect(4, 0, 11, 10, PALE); a.rect(3, 9, 12, 13, HAZE)
    return a


def pipe_end_v2(side, third=False):
    """the pipe bends over and drops into a bolted steel collar set in the ground"""
    a = Art(16, 16); cx = {"e": 7, "w": 8}.get(side, 8); plate = ovalmask(cx, 11, 6.4, .56)
    for x, y in plate: a.put(x, y, MIST if x + y * 1.5 < cx + 15 else HAZE)
    for x, y in plate:
        if (x, y + 1) not in plate: a.put(x, y, GREY)
    if side in "ew":
        run = range(cx + 1, 16) if side == "e" else range(0, cx)
        for x in run:
            for k, c in enumerate([GREY, WHITE, PALE, PALE, MIST, HAZE, SLATE, STEEL]): a.put(x, 3 + k, c)
        for y in range(3, 12):                                      # the bend, then the drop
            for x in range(cx - 4, cx + 4):
                u = x - cx + .5; far = (u if side == "e" else -u)
                if y < 7 and far < 0 and (far / 4) ** 2 + ((7 - y) / 4) ** 2 > 1.08: continue
                a.put(x, y, GREY if y == 3 else [PALE, WHITE, PALE, PALE, MIST, MIST, HAZE, SLATE][x - cx + 4] if y > 4 or far < 0 else WHITE)
    else:
        for y in range(0, 12):
            for k, c in enumerate([GREY, PALE, WHITE, PALE, PALE, MIST, HAZE, STEEL]): a.put(4 + k, y, c)
        for x in range(5, 11): a.put(x, 8, GREY)
    for x in range(cx - 3, cx + 3): a.put(x, 12, SLATE)
    for x, y in ((cx - 5, 11), (cx + 4, 11), (cx - 3, 14), (cx + 2, 14)): a.put(x, y, SLATE)
    outline(a)
    if third: art.ink_out(a, side)
    a.shadow = {(x + 2, y + 2) for x, y in plate}
    return a


# ------------------------------------------------------------------ where a beam lands: a bolted plate. side = where the beam comes from
def landing_v1(side):
    a = Art(16, 16)
    a.rect(*{"w": (0, 4, 9, 12), "e": (6, 4, 15, 12), "n": (4, 0, 10, 6), "s": (4, 9, 10, 15)}[side], HAZE)
    return a


def landing_v2(side):
    if side == "turbine":                                            # the end of the sea turbine's beam: a plate in front of its ladder
        b = art.beam_v2("h"); a = Art(16, b.h)
        for x in range(13):
            for y in range(b.h): a.px[y][x] = b.px[y][x]
            for y in range(8, 15): a.put(x, y, GREY if x == 12 else PALE if y == 8 else MIST if y < 14 else HAZE)
        for x in (2, 10): a.put(x, 10, SLATE); a.put(x, 13, SLATE)
        a.shadow = {(x, y) for x in range(14) for y in (b.h, b.h + 1)} | {(x, y) for x in (13, 14) for y in range(11, b.h)}
        return a
    b = art.beam_v2("h" if side in "ew" else "v"); a = Art(16, b.h)
    if side in "ew":
        for x in (range(0, 8) if side == "w" else range(8, 16)):
            for y in range(b.h): a.px[y][x] = b.px[y][x] if not (x in (7, 8) and 10 <= y <= 14) else (MIST if y < 14 else HAZE)
        x0, x1 = (8, 12) if side == "w" else (3, 7)
        for x in range(x0, x1 + 1):
            for y in range(8, 18): a.put(x, y, PALE if y == 8 else MIST if y < 15 else HAZE if y == 15 else GREY if y == 16 else SLATE)
        for y in (10, 14): a.put((x0 + x1) // 2, y, SLATE)
        a.shadow = {(x, 18) for x in range(x0 + 1, x1 + 2)} | {(x1 + 1, y) for y in range(10, 18)}
    else:
        y0, y1 = (0, 4) if side == "n" else (10, 14)
        for y in range(y0, y1 + 1):
            for x in range(3, 13): a.put(x, y, PALE if y == y0 and side == "s" or x == 3 else MIST if x < 10 else HAZE)
        for x in range(3, 13): a.put(x, y1 + 1, SLATE if side == "n" else GREY)
        for x in (5, 10): a.put(x, y0 + 2, SLATE)
        for y in range(y0, y1 + 1): a.put(13, y, SLATE)
    return a


def corner_v2(tile):
    """the basin platform's front left corner without its mooring post, which the beam would run into: its neighbours' own edges.
    tile(metatile) gives Tosa Port's 944 (back corner), 945 (this one) and 948 (front edge)"""
    c, up, low = (tile(m).convert("RGB") for m in (945, 944, 948)); a = Art(16, 16)
    for y in range(16):
        for x in range(16): a.px[y][x] = up.getpixel((x, 12)) if 0 < y < 13 else low.getpixel((min(x, 8), y)) if y and x > 3 else c.getpixel((x, y))
    return a


# ------------------------------------------------------------------ the wires from one transformer to the next (2 x 1, laid over both)
def wires_v1():
    a = Art(64, 16)
    for x in range(8, 56): a.put(x, 4, NAVY)
    return a


def wires_v2(snapped=False):
    """three wires, each from a bushing to its neighbour's, hanging in a shallow curve; lit on top where they catch the light"""
    a = Art(64, 24)
    for n, (x0, sag, y0) in enumerate(((2, 5, 3), (2, 8, 3))[:1 if snapped else 2]):
        x1 = 42
        for x in range(x0, x1 + 1):
            u = (x - x0) / (x1 - x0); y = y0 + sag * 4 * u * (1 - u)
            if snapped and u > .42 + n * .12: continue
            a.put(x, int(y), STEEL if abs(u - .5) > .18 else SLATE)
        if snapped:                                                   # the loose end drops
            x, y = int(x0 + (x1 - x0) * (.42 + n * .12)), int(y0 + sag * .98)
            for k in range(9 - n * 2): a.put(x + (k // 3), y + k, STEEL)
            a.put(x + (9 - n * 2) // 3, y + 9 - n * 2, YEL); a.put(x + (9 - n * 2) // 3 + 1, y + 8 - n * 2, WHITE)
    return a


# ------------------------------------------------------------------ marks on the tarmac
def crack(kind=0, flip=False):
    """a crack the sun catches: dark line, light lip below and right"""
    a = Art(16, 16); pts = [[(0, 4), (1, 4), (2, 5), (3, 5), (4, 5), (5, 6), (6, 7), (7, 7), (8, 7), (9, 8), (10, 8), (11, 9), (12, 10), (13, 10), (14, 10), (15, 11), (9, 9), (9, 10), (10, 11), (10, 12)],
                            [(4, 0), (4, 1), (5, 2), (5, 3), (5, 4), (6, 5), (6, 6), (7, 7), (7, 8), (7, 9), (8, 10), (9, 11), (9, 12), (9, 13), (8, 7), (9, 6), (10, 6), (11, 5)]][kind]
    for x, y in pts: a.put(x, y, TAR_D)
    for x, y in pts:
        if a.px[y + 1][x] is None and (x + y) % 3: a.put(x, y + 1, TAR_L)
    if flip: a.px = [q[::-1] for q in a.px]
    return a


def scorch_v1():
    a = Art(64, 16); a.rect(6, 0, 57, 11, STEEL); return a


def scorch_v2():
    """soot thrown out from under the burst transformer, breaking into flecks at the rim. The right half is the left turned over, to save tiles"""
    a = Art(64, 24)
    for y in range(24):
        for x in range(32):
            t = math.atan2((y - 5) / .55, x - 32); r = math.hypot(x + .5 - 32, (y - 5) / .55); R = 27 + 2.5 * math.sin(t * 9 + 1) + 1.5 * math.sin(t * 17)
            c = STEEL if r < R * .72 else TAR_D if r < R or r < R * 1.18 and (x * 7 + y * 13) % 7 == 0 else None
            if c: a.put(x, y, c); a.put(63 - x, y, c)
    return a


def oil():
    a = Art(16, 16)
    for x, y in ovalmask(8, 8, 6.5, .6) - {(2, 8), (3, 10)}: a.put(x, y, TAR_D)
    for x, y in ovalmask(7, 8, 3, .5): a.put(x, y, STEEL)
    a.put(5, 6, TAR_L); a.put(6, 6, TAR_L); a.put(14, 11, TAR_D); a.put(13, 12, TAR_D)
    return a


def sea_rock():
    """the tileset's own boulder, set in open water (as drawn it comes with pale shallows round it)"""
    import ppkit as K
    r, sea = K.tile_img("TosaPort", 404).load(), K.tile_img("TosaPort", 368).load(); a = Art(16, 16)
    out, todo = set(), [(x, y) for x in range(16) for y in range(16) if x in (0, 15) or y in (0, 15)]
    while todo:
        x, y = todo.pop()
        if (x, y) in out or not (0 <= x < 16 and 0 <= y < 16) or r[x, y] != (156, 164, 189): continue
        out.add((x, y)); todo += [(x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)]
    for y in range(16):
        for x in range(16): a.put(x, y, sea[x, y] if (x, y) in out else r[x, y])
    for x in range(1, 15):                                             # a little foam where it meets the water
        y = max((y for y in range(16) if (x, y) not in out), default=None)
        if y is not None and y < 15 and x % 5 != 2: a.put(x, y + 1, PALE)
    return a


def sign_v1():
    a = Art(16, 16); a.rect(2, 2, 13, 12, YEL); return a


def sign_v2():
    """the bolt plate over the Hall's door, in a lit frame"""
    a = Art(16, 16)
    a.rect(1, 1, 14, 12, SLATE); a.rect(1, 1, 14, 1, PALE); a.rect(1, 1, 1, 12, PALE); a.rect(2, 2, 13, 11, NAVY)
    for j, row in enumerate(("...yy", "..yy.", ".yyyy", "..yy.", ".yy..", ".y...")):
        for i, ch in enumerate(row):
            if ch == "y": a.put(5 + i, 4 + j, YEL)
    for x in range(2, 15): a.put(x, 13, STEEL)
    return a


# ------------------------------------------------------------------ the wind instruments, 1 x 2: the post's foot is in the lower cell
from art import CORAL, BRICK


def mast_v1(a, top):
    a.rect(7, top, 8, 27, GREY); a.rect(4, 27, 11, 29, HAZE)


def anemometer_v1():
    a = Art(16, 32); mast_v1(a, 8)
    a.rect(1, 7, 14, 7, SLATE)
    for x in (1, 7, 12): a.rect(x, 5, x + 2, 9, RED)
    return a


def vane_v1():
    a = Art(16, 32); mast_v1(a, 8)
    a.rect(1, 7, 14, 7, SLATE); a.rect(0, 5, 3, 9, RED); a.rect(12, 4, 15, 10, MIST)
    return a


def mast_v2(a, top):
    """a steel post on a round concrete pad: lit down its left side, and thrown on the ground to the right and below"""
    pad = ovalmask(8, 28, 4.6, .5)
    for x, y in pad: a.put(x, y, PALE if x + y * 2 < 62 else MIST)
    for x, y in pad:
        if (x, y + 1) not in pad: a.put(x, y + 1, SLATE)
    for y in range(top, 29): a.put(7, y, WHITE if y % 9 else MIST); a.put(8, y, HAZE); a.put(9, y, STEEL)
    for x, c in ((6, SLATE), (7, HAZE), (8, GREY), (9, SLATE), (10, SLATE)): a.put(x, 28, c)
    a.shadow = {(x + 2, y + 2) for x, y in pad}


def cup(a, x, y, hollow):
    """one cup, four across. hollow: the side it opens to (you look into it), or None for its round back"""
    rows = {None: (".ll.", "lrrd", "rrdd", ".dd."), "e": (".lr.", "lrnn", "rrnn", ".dd."), "w": (".ll.", "nnrd", "nnrd", ".dd.")}[hollow]
    for j, r in enumerate(rows):
        for i, ch in enumerate(r):
            if ch != ".": a.put(x + i, y + j, {"l": CORAL, "r": BRICK, "d": RED, "n": NAVY}[ch])


def anemometer_v2():
    """three cups on arms that lie flat, so seen from above and in front they go round an oval: two behind the post's head, one this side of it"""
    a = Art(16, 32); mast_v2(a, 9)
    for x, y in ((4, 5), (5, 5), (6, 6)): a.put(x, y, GREY); a.put(x, y + 1, STEEL)           # the arms: lit on top, dark below
    for x, y in ((9, 6), (10, 5), (11, 5)): a.put(x, y, GREY); a.put(x, y + 1, STEEL)
    cup(a, 0, 3, "e"); cup(a, 12, 3, None)
    for x, y, c in ((7, 5, WHITE), (8, 5, PALE), (6, 6, PALE), (7, 6, MIST), (8, 6, HAZE), (9, 6, SLATE), (6, 7, HAZE), (7, 7, HAZE), (8, 7, SLATE), (9, 7, STEEL), (7, 8, SLATE), (8, 8, STEEL)): a.put(x, y, c)
    cup(a, 6, 9, "w")                                                                    # the near one hangs lowest and hides the post's neck
    for y, c in ((17, PALE), (18, MIST), (19, MIST), (20, HAZE), (21, SLATE)):             # the box that keeps the readings
        a.rect(6, y, 10, y, c); a.put(11, y, STEEL)
    a.put(8, 19, RED); a.put(6, 18, WHITE)
    return a


def vane_v2():
    """an arrow that points into the wind. It comes a little towards you from its point to its tail, so it slopes down and the tail plate, the near
    end, is the big one"""
    a = Art(16, 32); mast_v2(a, 9)
    for k in range(9): a.put(4 + k, 3 + k // 3, WHITE if k < 4 else PALE); a.put(4 + k, 4 + k // 3, STEEL)         # the shaft
    for j, r in enumerate(("...l", "..lr", "llrr", "drrr", "..dr", "...d")):                                       # the point
        for i, ch in enumerate(r):
            if ch != ".": a.put(i, 1 + j, {"l": CORAL, "r": BRICK, "d": RED}[ch])
    for x, t, b in ((10, 4, 7), (11, 3, 8), (12, 3, 9), (13, 3, 9), (14, 3, 10), (15, 4, 10)):                     # the tail plate, notched
        for y in range(t, b + 1): a.put(x, y, WHITE if y == t else BRICK if y in (6, 7) and 11 <= x <= 13 else PALE if x < 12 else MIST if y < b - 1 else HAZE)
        a.put(x, b + 1, SLATE)
    a.put(15, 6, SLATE); a.put(15, 7, STEEL); a.put(14, 7, HAZE)
    for x, y, c in ((6, 6, PALE), (7, 6, WHITE), (8, 6, MIST), (9, 6, SLATE), (6, 7, HAZE), (7, 7, MIST), (8, 7, HAZE), (9, 7, STEEL), (7, 8, SLATE), (8, 8, STEEL), (7, 3, PALE), (8, 3, GREY)): a.put(x, y, c)
    for y, c in ((13, MIST), (14, HAZE), (15, SLATE)):                                                             # a clamp, and the cable down
        a.rect(6, y, 9, y, c); a.put(10, y, STEEL)
    return a
