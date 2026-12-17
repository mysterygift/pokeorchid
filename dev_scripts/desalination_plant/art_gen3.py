"""Desalination Plant, new tiles, THIRD PASS: set beside vanilla Emerald's own tiles and brought into line. Same names and footprints as art_depth.py, and
the rebuilt plant's pieces from rebuild_art.py.

What vanilla does that the second pass didn't: every solid has a crisp slate outline, all the way round; three or four flat shades, in broad bands; no
detail smaller than two pixels. And where the game has the thing already, it is used as it is: Mossdeep's gantry, Pacifidlog's boulders, General's bushes."""
import math

import art
import depth
import kit
from art import Art, D, G1, G2, M, P, PINK, RED, S, W, new, over, rect
from art_depth import *  # noqa: F401,F403
from art_depth import MAROON, SHADOW, shade
import art_depth as two

K = art.K1
INK, SOFT = K["n"], K["s"]                                          # vanilla's outline, and the step lighter it may take on a lit edge


def solid(c):
    return c is not None and c != SHADOW


def ink(a, dark=INK, soft=SOFT, open_=""):
    """outline a drawing inside its own edge: slate where it turns from the light, a step softer along the top and left. open_: sides where it joins the next one"""
    full = {(x, y) for y in range(a.h) for x in range(a.w) if solid(a.px[y][x])}
    out = {"w": lambda x, y: x < 0, "e": lambda x, y: x >= a.w, "n": lambda x, y: y < 0, "s": lambda x, y: y >= a.h}
    gone = lambda x, y: (x, y) not in full and not any(out[s](x, y) for s in open_)
    for x, y in full:
        if gone(x + 1, y) or gone(x, y + 1):
            a.px[y][x] = dark
        elif gone(x - 1, y) or gone(x, y - 1):
            a.px[y][x] = soft
    return a


def drawn(im):
    a = Art(*im.size)
    p = im.load()
    for y in range(im.height):
        for x in range(im.width):
            if p[x, y][3]:
                a.px[y][x] = p[x, y][:3]
    return a


def inked(im, *k, **kw):
    return ink(drawn(im), *k, **kw).image()


def paste(a, im, x0, y0):
    p = im.load()
    for y in range(im.height):
        for x in range(im.width):
            if p[x, y][3]:
                a.put(x0 + x, y0 + y, p[x, y][:3])


# ------------------------------------------------------------------ outdoors, already in the game
def stack():
    """three flat shades, bands that sag, a plain foot: as Mossdeep's rocket is drawn"""
    a, cx = Art(32, 96), 15.5
    white, red = (K["w"], K["p"], K["m"]), (K["c"], K["r"], K["d"])
    for y in range(8, 90):
        r = 6.5 + 2.5 * (y - 8) / 82
        for x in range(32):
            v = (x - cx) / r
            if abs(v) <= 1:
                sag = round(2.5 * math.sqrt(1 - v * v))
                t = white if (y - sag - 5) // 14 % 2 else red
                a.put(x, y, t[0 if v < (-.15 if t is white else -.5) else 1 if v < .4 else 2])
    ink(a, open_="")
    for x, y in depth.oval(15, 8):                                   # the rim, and the dark mouth inside it
        q = ((2 * x + 1 - 15) / 15) ** 2 + ((2 * y + 1 - 8) / 8) ** 2
        a.put(8 + x, 4 + y, INK if q > .72 or q < .38 else K["w"] if x < 9 else K["p"])
    b = Art(32, 96)
    foot = depth.oval(26, 11)
    for k in (3, 2, 1, 0):
        for x, y in foot:
            b.put(3 + x, 80 + y + k, K["h"] if k else K["p"])
    ink(b)
    for y in range(96):
        for x in range(32):
            on = ((x - cx) / 9.6) ** 2 + ((y - 85.5) / 4.4) ** 2 <= 1
            if b.px[y][x] and not (a.px[y][x] and (y < 86 or on)):
                a.px[y][x] = b.px[y][x]
    for x in range(7, 25):
        ys = [y for y in range(82, 93) if ((x - cx) / 9.6) ** 2 + ((y - 85.5) / 4.4) ** 2 <= 1]
        if ys:
            a.put(x, ys[-1], SOFT)
    shade(a, {(x, y) for x in range(27, 32) for y in range(85, 95) if (x - 27) + abs(y - 90) < 5})
    return a.image()


ST = art.ST
HOR = (ST[5], ST[0], ST[0], ST[1], ST[1], ST[2], ST[2], ST[3], ST[3], ST[5])
VER = (ST[5], ST[0], ST[0], ST[0], ST[1], ST[1], ST[2], ST[2], ST[3], ST[3], ST[5])


def pipe(kind):
    """flat bands and an outline down both sides; the bend is an elbow, not a ball"""
    a = Art(16, 16)
    if kind[0] == "h":
        for i, c in enumerate(HOR):
            rect(a, 0, 2 + i, 15, 2 + i, c)
        shade(a, {(x, y) for x in range(16) for y in (12, 13)})
        if kind == "hf":
            rect(a, 5, 12, 11, 15, ST[5]), rect(a, 6, 12, 10, 13, ST[2]), rect(a, 6, 14, 10, 14, ST[3])
            rect(a, 6, 1, 10, 12, ST[5])
            for i, c in enumerate(HOR[1:-1]):
                rect(a, 7, 3 + i - (i < 4), 9, 3 + i, c)
            rect(a, 7, 2, 9, 2, ST[0]), rect(a, 7, 11, 9, 11, ST[3])
    elif kind[0] == "v":
        for i, c in enumerate(VER):
            rect(a, 2 + i, 0, 2 + i, 15, c)
        shade(a, {(x, y) for y in range(16) for x in (13, 14)})
        if kind == "vf":
            rect(a, 1, 5, 13, 10, ST[5])
            for i, c in enumerate(VER[1:-1]):
                rect(a, 3 + i, 6, 3 + i, 9, c)
            rect(a, 2, 6, 2, 9, ST[0]), rect(a, 12, 6, 12, 9, ST[3]), rect(a, 2, 9, 12, 9, ST[3])
    else:
        east, south = "e" in kind, "s" in kind
        ox, oy = (15.5 if east else -.5), (15.5 if south else -.5)
        vx = sorted(abs(x - ox) for x in (2, 12))
        hy = sorted(abs(y - oy) for y in (2, 11))
        for y in range(16):
            for x in range(16):
                r, t = math.hypot(x - ox, y - oy), math.atan2(abs(y - oy), abs(x - ox)) / (math.pi / 2)     # t 0: where it runs up and down
                r0, r1 = vx[0] + (hy[0] - vx[0]) * t, vx[1] + (hy[1] - vx[1]) * t
                if r0 - .5 <= r <= r1 + .5:
                    q = (r1 + .5 - r) / (r1 - r0 + 1)                                                # 0 at the outside of the bend
                    side = VER if t < .5 else HOR
                    lit = east if t < .5 else south
                    q = q if lit else 1 - q
                    a.put(x, y, side[min(len(side) - 1, int(q * len(side)))])
        ink(a, ST[5], ST[5], open_=kind)
        full = {(x, y) for y in range(16) for x in range(16) if a.px[y][x]}
        shade(a, {(x + i, y + j) for x, y in full for i, j in ((1, 1), (2, 1), (1, 2))} if not (east and south) else {(x + 2, y + 1) for x, y in full if x > 12})
    return a.image()


def boulder(big):
    return kit.meta("pacifidlog", 0x207 if big else 0x217, True)


CONCRETE = {(189, 205, 230): art.CON[0], (156, 180, 222): art.CON[1], (131, 131, 139): art.CON[3]}


def rubble(k):
    """vanilla's own boulders, in the concrete's colours. A heap is three of them, the near ones over the far one"""
    one = lambda big: kit.recolour(boulder(big), CONCRETE)
    if k >= 2:
        a = drawn(one(k == 2))
        shade(a, {(x + 1, y + 1) for y in range(8, 16) for x in range(16) if solid(a.px[y][x])})
        return a.image()
    a = Art(32, 32)
    for big, x, y in (((1, 9, 3), (1, 1, 14), (1, 16, 15)) if k == 0 else ((1, 3, 5), (1, 15, 8), (0, 8, 16))):
        paste(a, one(big), x, y)
    shade(a, {(x + 2, y + 1) for y in range(16, 32) for x in range(32) if solid(a.px[y][x])})
    return a.image()


def fallen():
    """the same chimney on its side: flat bands, an outline, and an end broken off in steps"""
    a, n = Art(112, 32), 106
    white, red = (K["w"], K["w"], K["p"], K["m"]), (K["c"], K["c"], K["r"], K["d"])
    for x in range(3, n):
        for y in range(6, 26):
            v = (y - 15.5) / 10
            bx = x + round(3 * math.sqrt(max(0, 1 - v * v)))
            if x > n - 9 and x - (n - 9) > (2, 6, 4, 8, 5, 1, 3, 7, 4, 2)[(y - 6) // 2]:
                continue
            a.put(x, y, (red if (bx + 4) // 16 % 2 else white)[0 if v < -.5 else 1 if v < -.1 else 2 if v < .45 else 3])
    ink(a)
    for x, y in depth.oval(9, 20):
        q = ((2 * x + 1 - 9) / 9) ** 2 + ((2 * y + 1 - 20) / 20) ** 2
        a.put(x, 6 + y, INK if q > .8 or q < .5 else K["p"])
    for y in range(6, 26):                                           # its back is broken, in three straight pieces
        j = 58 + (0, 1, 2, 1, 0, -1, -2, -1, 0, 1)[(y - 6) // 2]
        rect(a, j, y, j + 1, y, INK)
    shade(a, {(x, y) for x in range(5, n) for y in range(20, 29)})
    return a.image()


def wall(im, side):
    """what front.stump() leaves of the wall: broken off in courses, with its thickness showing along the top. side: which end stands highest"""
    import front
    out, p = new(32, 48), im.load()
    q = out.load()
    lit, mid, dark = (front.CHARRED[0], front.CHARRED[3], front.CHARRED[5]) if side == "l" else (ST[0], ST[2], ST[5])
    h = [(44, 40, 40, 32, 28, 18, 14, 6)[i // 4] for i in range(32)]
    if side == "r":
        h = h[::-1]
    for x in range(32):
        top = 48 - h[x]
        for y in range(top, 48):
            c = dark if y == top or x and h[x - 1] < h[x] and y < 48 - h[x - 1] or x < 31 and h[x + 1] < h[x] and y < 48 - h[x + 1] else lit if y < top + 3 else mid if y == top + 3 else p[x, y][:3]
            q[x, y] = tuple(c) + (255,)
    return out


# ------------------------------------------------------------------ indoors, already in the game
def wheel(pos=0):
    """a plain ring on a post: a clear hole, two spokes, three shades. Still the bright red, as the player has to find it"""
    a = Art(16, 16)
    rect(a, 5, 9, 10, 14, G2), rect(a, 6, 9, 7, 13, P), rect(a, 4, 13, 11, 15, M), rect(a, 4, 13, 11, 13, P)
    ink(a, D, D)
    ring, hole = depth.oval(16, 10), {(x + 3, y + 2) for x, y in depth.oval(10, 6)}
    for x, y in ring - hole:
        a.put(x, y + 1, MAROON)
    for x, y in ring - hole:
        a.put(x, y, PINK if y < 4 and x < 10 else art.HOT)
    for x, y in depth.ring(ring):
        a.put(x, y + (y > 4), D)
    for x, y in hole:
        a.put(x, y, D if y < 3 else S)
    for t in range(-4, 5):
        y = 4 + round(t * .5) * (1 if pos == 0 else -1)
        if (7 + t, y) in hole or (8 + t, y) in hole:
            a.put(7 + t, y, PINK), a.put(8 + t, y, art.HOT)
    rect(a, 6, 3, 9, 5, art.HOT), rect(a, 6, 3, 8, 4, PINK)
    return a.image()


def channel_h(state, posts=False):
    a = Art(16, 16)
    rect(a, 0, 0, 15, 0, S), rect(a, 0, 1, 15, 1, W), rect(a, 0, 2, 15, 2, M)
    if state:
        rect(a, 0, 3, 15, 4, D)
    else:
        rect(a, 0, 3, 15, 6, S), rect(a, 0, 7, 15, 7, D)
    rect(a, 0, 12, 15, 12, D), rect(a, 0, 13, 15, 13, W), rect(a, 0, 14, 15, 14, M), rect(a, 0, 15, 15, 15, D)
    return over(two.water(state), a)


def channel_v(state):
    a = Art(16, 16)
    for x, c in ((0, S), (1, W), (2, D), (3, D if state else S), (12, D), (13, W), (14, M), (15, D)):
        rect(a, x, 0, x, 15, c)
    return over(two.water(state), a)


def basin(pos, a_state, b_state, sides="NESW", across=None, down=None):
    """the second pass's pit, with the outline it lacked, and its gate in three flat shades. across, down: the channels it has to meet"""
    across, down = across or channel_h, down or channel_v
    im = two.basin(pos, a_state, b_state, sides)
    a = drawn(im)
    full = {(x, y) for y in range(48) for x in range(48) if a.px[y][x]}
    for x, y in full:
        mouth = 16 <= x <= 31 or 16 <= y <= 31
        edge = not {(x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)} <= full
        if edge and not (mouth and (x in (0, 47) or y in (0, 47))):
            a.px[y][x] = D
    for side, (x0, y0, w, h) in {"N": (16, 0, 16, 3), "S": (16, 45, 16, 3), "W": (0, 16, 3, 16), "E": (45, 16, 3, 16)}.items():
        if side in sides:                                            # the channel's kerbs run on into the rim
            st = {"N": a_state, "S": b_state, "E": a_state if pos == 0 else b_state, "W": b_state if pos == 0 else a_state}[side]
            c = drawn(down(st) if side in "NS" else across(st))
            for y in range(h):
                for x in range(w):
                    k = x if side in "NS" else y
                    if k < 3 or k > 11:
                        a.put(x0 + x, y0 + y, c.px[(y if side == "N" else 13 + y) if side in "NS" else y][x if side in "NS" else (x if side == "W" else 13 + x)])
    return kit.recolour(a.image(), {art.ROSE: PINK})


def grille(state):
    a = drawn(two.grille(state))
    rect(a, 0, 7, 15, 7, D), rect(a, 0, 8, 15, 9, W), rect(a, 0, 10, 15, 10, M), rect(a, 0, 11, 15, 11, D)
    rect(a, 0, 8, 0, 31, D), rect(a, 15, 8, 15, 31, D), rect(a, 1, 12, 1, 31, P), rect(a, 14, 12, 14, 31, G2)
    for x in (4, 7, 10):
        rect(a, x, 12, x + 1, 30, G2), rect(a, x, 12, x, 30, P)
    rect(a, 13, 12, 13, 31, two.DARK)
    return a.image()


def pipe_v():
    a = Art(32, 16)
    for x, c in zip(range(10, 22), (D, W, W, W, P, P, M, M, G2, G2, G2, D)):
        rect(a, x, 0, x, 15, c)
    for y in (1, 11):
        rect(a, 8, y, 23, y + 4, D), rect(a, 9, y + 1, 22, y + 1, W), rect(a, 9, y + 2, 22, y + 2, P), rect(a, 9, y + 3, 22, y + 3, G2)
    return a.image()


def glass(state):
    a = Art(16, 16)
    for y, c in zip(range(3, 13), (D, W, W, P, P, M, M, G2, G2, D)):
        rect(a, 0, y, 15, y, c)
    rect(a, 0, 2, 0, 13, D), rect(a, 15, 2, 15, 13, D), rect(a, 1, 3, 1, 12, W), rect(a, 14, 3, 14, 12, G2)
    c = art.FRESH if state == "fresh" else art.SEA if state else [G2, art.G3, art.G3, S, S]
    rect(a, 3, 5, 12, 10, D), rect(a, 4, 6, 11, 9, c[2]), rect(a, 4, 6, 11, 6, c[4]), rect(a, 5, 8, 7, 8, c[0])
    return a.image()


# ------------------------------------------------------------------ the rebuilt plant
WHITE, PALE, MIST, HAZE, GREY, SKY, SKY_D, SEA_D, NAVY = K["w"], K["p"], K["m"], K["h"], K["g"], (115, 189, 246), (98, 172, 238), (57, 115, 189), (41, 49, 90)
CAP = ("..ssss..", ".swwpps.", "swwppmmn", "swpbbpmn", "swpbbmhn", "sppmmhhn", ".nmmhhn.", "..nnnn..")


def cap(a, x, y, dim=False):
    """one vessel end on: an outlined disc, lit from the top left, with a blue port in the middle"""
    key = dict(s=SOFT, n=INK, w=WHITE, p=PALE, m=MIST, h=HAZE, b=SKY_D)
    if dim:
        key.update(w=MIST, p=HAZE, m=HAZE, h=GREY, b=SEA_D)
    for j, r in enumerate(CAP):
        for i, c in enumerate(r):
            if c != ".":
                a.put(x + i, y + j, key[c])


def vessel(a, x0, y0, long, dim=False):
    """one pressure vessel, 16 across, its round end 14 high at (x0, y0) and its body going back from it, long pixels up the screen.
    The body is that same disc swept backwards, so it can't help meeting the face: one width, one outline. The blue band goes round it"""
    key = [WHITE, PALE, MIST, HAZE, GREY, SKY, SKY_D] if not dim else [PALE, MIST, HAZE, GREY, GREY, SKY_D, SEA_D]
    W0, P0, M0, H0, G0, B0, B1 = key
    body = (M0, M0, P0, W0, W0, W0, W0, P0, P0, M0, M0, M0, H0, H0, H0, H0)
    disc = depth.oval(16, 14)
    far = {}
    for t in range(long + 1):
        for x, y in disc:
            far.setdefault((x, y - t), t)
    inner = lambda x, y, r: ((2 * x - 15) / (16 - 2 * r)) ** 2 + ((2 * y - 13) / (14 - 2 * r)) ** 2 <= 1
    for (x, y), t in far.items():
        edge = [(x + i, y + j) not in far for i, j in ((1, 0), (0, 1), (-1, 0), (0, -1))]
        if any(edge):
            c = INK if edge[0] or edge[1] else SOFT
        elif t:
            c = (B0 if x < 11 else B1) if 2 <= t <= 4 else body[x]
        elif not inner(x, y, 2.6):                                    # the rim: the body's own light carried round, a step darker underneath
            c = (W0 if x < 11 else P0) if y < 6 else body[x] if y < 9 else M0 if x < 8 else H0
        elif 6 <= x <= 9 and 5 <= y <= 8:                             # the port in the middle, where the water leaves it
            c = (INK if y == 5 or x == 6 else B0 if y == 8 or x == 9 else B1) if (x, y) not in ((6, 5), (9, 5), (6, 8), (9, 8)) else SOFT
        else:
            c = H0 if not inner(x, y, 3.8) and y < 8 else M0      # a flat plate, set in a pixel, so the rim shades the top of it
        a.put(x0 + x, y0 + y, c)


def vessels(a, x0, y0, n, rows, long):
    """a stack of them. The lowest row first: the one above sits over its body, so only the top row shows its full length"""
    for j in reversed(range(rows)):
        for i in range(n):
            vessel(a, x0 + i * 16, y0 + j * 16, long)


def bay(w):
    """a bay of the hall between the middle block's own piers: three floors high, with the same sill along the bottom"""
    a, n = Art(w, 48), (w - 8) // 16
    rect(a, 0, 0, w - 1, 41, NAVY), rect(a, 0, 0, w - 1, 0, INK), rect(a, 0, 1, w - 1, 1, SOFT)
    rect(a, 0, 43, w - 1, 43, WHITE), rect(a, 0, 44, w - 1, 47, MIST)
    vessels(a, (w - n * 16) // 2, 10, n, 2, 7)
    rect(a, 0, 42, w - 1, 42, INK)
    return a.image()


def hall_glass(h=48, w=48):
    """a bay of the membrane hall, let into a wall. The frame is outlined like every other window in the game"""
    a = Art(w, h)
    rect(a, 0, 0, w - 1, h - 1, INK)
    rect(a, 1, 1, w - 2, 2, WHITE), rect(a, 1, 3, w - 2, 3, HAZE), rect(a, 1, 1, 2, h - 3, WHITE), rect(a, w - 3, 3, w - 2, h - 3, MIST)
    rect(a, 1, h - 5, w - 2, h - 4, WHITE), rect(a, 1, h - 3, w - 2, h - 2, HAZE)
    rect(a, 3, 4, w - 4, h - 6, NAVY)
    rows = (h - 16) // 16
    vessels(a, 8, h - 6 - 16 * rows, (w - 16) // 16, rows, 5)
    rect(a, 3, 4, w - 4, 4, SOFT)
    for x, c, d in ((4, SEA_D, NAVY), (w - 7, SKY, SKY_D)):           # sea water in on the left, fresh water out on the right
        rect(a, x - 1, 5, x - 1, h - 6, INK), rect(a, x, 5, x, h - 6, c if x > 9 else SKY_D), rect(a, x + 1, 5, x + 1, h - 6, c), rect(a, x + 2, 5, x + 2, h - 6, d if x > 9 else INK)
    return a.image()


def skylight():
    a = Art(48, 32)
    depth.extrude(a, 2, 5, depth.slab(44, 18, 2), 5, [WHITE], [MIST, HAZE], INK, INK, lip=PALE)
    rect(a, 6, 8, 41, 20, INK)
    for i in range(3):
        x = 7 + i * 12
        rect(a, x, 9, x + 10, 19, SKY), rect(a, x, 9, x + 10, 10, SKY_D)
        for k in range(6):
            for q in (0, 1, 2):
                a.put(x + 2 + k + q, 18 - k, PALE)
    ink(a)
    shade(a, {(x, y) for x in range(5, 48) for y in range(24, 30)})
    return a.image()


def planter():
    """General's own bush, standing in a trough with a pale edge"""
    a = Art(16, 16)
    grass = [(115, 197, 164), (164, 213, 197), (24, 164, 106), (65, 180, 131)]
    p = kit.meta("changu_airport", 0x025).load()
    rect(a, 0, 4, 15, 10, (57, 82, 0))
    for y in range(16):
        for x in range(16):
            if p[x, y][:3] not in grass and y < 13:
                a.put(x, y - 1, p[x, y][:3])
    rect(a, 0, 10, 15, 10, INK), rect(a, 0, 11, 15, 12, WHITE), rect(a, 0, 13, 15, 14, HAZE), rect(a, 0, 15, 15, 15, INK)
    return a.image()


def tank():
    """the Power Plant's tank, with an outline"""
    import rebuild_art as ra
    a = drawn(ra.borrowed_tank())
    ink(a)
    return a.image()


def transformer():
    import rebuild_art as ra
    a = drawn(ra.borrowed_transformer())
    full = {(x, y) for y in range(a.h) for x in range(a.w) if solid(a.px[y][x])}
    for x, y in full:
        warm = a.px[y][x][0] > a.px[y][x][2] + 60
        if (x + 1, y) not in full or (x, y + 1) not in full or (x - 1, y) not in full or (x, y - 1) not in full:
            a.px[y][x] = K["d"] if warm else INK
    return a.image()


def gantry():
    """Mossdeep's red lattice, one square of it: it repeats upwards"""
    return kit.meta("mossdeep", 0x389, True)


def crane_flat():
    """V1, for the before and after. Vanilla's gantry for the mast and its control box for the cab. Only the arm, the stays and the hook are drawn, in the gantry's own colours"""
    a = Art(112, 160)
    R1, R2, R3, mx = K["c"], K["r"], K["d"], 24
    depth.extrude(a, 16, 132, depth.slab(32, 18, 3), 6, [PALE], [MIST, HAZE], INK, INK, lip=WHITE)
    ink(a)
    for k in range(7):
        paste(a, gantry(), mx, 28 + k * 16)
    rect(a, mx, 140, mx + 15, 140, INK)
    y0 = 18                                                           # the arm: 11 high, rails and braces
    rect(a, 0, y0, 111, y0 + 10, INK)
    for x in range(1, 111):
        a.put(x, y0 + 1, R2), a.put(x, y0 + 2, R3), a.put(x, y0 + 8, R2), a.put(x, y0 + 9, R3)
        k = x % 10
        y = y0 + 3 + (k if k < 5 else 9 - k)
        a.put(x, y, R2), a.put(x, y0 + 10 - (y - y0), R3)
    rect(a, 1, y0 + 1, 1, y0 + 9, R2), rect(a, 110, y0 + 1, 110, y0 + 9, R3)
    for y in range(0, 18):                                            # the peak
        w = 1 + y // 4
        rect(a, mx + 8 - w - 1, y, mx + 8 + w, y, INK), rect(a, mx + 8 - w, y, mx + 7 + w, y, R2 if y % 6 else R3)
    for x in range(mx + 10, 92):
        a.put(x, 2 + (x - mx - 10) * 15 // 58, INK)
    for x in range(5, mx + 6):
        a.put(x, 2 + (mx + 6 - x) * 15 // 25, INK)
    paste(a, kit.meta("mossdeep", 0x391 + 1, True), mx + 16, y0 + 8) # the cab
    rect(a, 1, y0 + 10, 16, y0 + 25, MIST), rect(a, 1, y0 + 10, 16, y0 + 14, WHITE), rect(a, 12, y0 + 15, 16, y0 + 25, HAZE)      # the weight
    for x0, y_0, x1, y_1 in ((0, y0 + 10, 17, y0 + 10), (0, y0 + 26, 17, y0 + 26), (0, y0 + 10, 0, y0 + 26), (17, y0 + 10, 17, y0 + 26), (8, y0 + 15, 8, y0 + 25)):
        rect(a, x0, y_0, x1, y_1, INK)
    rect(a, 80, y0 + 10, 92, y0 + 15, INK), rect(a, 81, y0 + 11, 91, y0 + 12, WHITE), rect(a, 81, y0 + 13, 91, y0 + 14, HAZE)
    rect(a, 83, y0 + 16, 83, y0 + 48, INK), rect(a, 89, y0 + 16, 89, y0 + 48, INK)
    rect(a, 81, y0 + 48, 91, y0 + 54, INK), rect(a, 82, y0 + 49, 90, y0 + 50, WHITE), rect(a, 82, y0 + 51, 90, y0 + 53, HAZE)
    for x, y in ((86, 55), (86, 56), (87, 57), (88, 58), (88, 59), (87, 60), (86, 60), (85, 60), (84, 59)):
        a.put(x, y0 + y, INK), a.put(x + 1, y0 + y, INK)
    shade(a, {(x, y) for x in range(48, 58) for y in range(142, 156) if (x - 48) + abs(y - 149) < 9})
    return a.image()


def box(a, x, y, w, d, h, top, front, lip=None):
    """a plain box: its top w x d at (x, y), its front h high under that, slate all round"""
    rect(a, x, y, x + w - 1, y + d + h - 1, INK)
    rect(a, x + 1, y + 1, x + w - 2, y + d - 1, top)
    for i in range(1, w - 1):
        rect(a, x + i, y + d, x + i, y + d + h - 2, front[0] if i < w * .4 else front[1] if i < w * .75 else front[2])
    if lip:
        rect(a, x + 1, y + d - 1, x + w - 2, y + d - 1, lip)


def crane():
    """the same mast and foot, with the top turned into solids: you see the top of the arm as well as its front, the cab's roof, the weight's top, and the peak's four legs"""
    a = Art(112, 160)
    R1, R2, R3, mx = K["c"], K["r"], K["d"], 24
    depth.extrude(a, 16, 132, depth.slab(32, 18, 3), 6, [PALE], [MIST, HAZE], INK, INK, lip=WHITE)
    ink(a)
    for k in range(7):
        paste(a, gantry(), mx, 28 + k * 16)
    rect(a, mx, 140, mx + 15, 140, INK)
    depth.extrude(a, 20, 31, depth.oval(24, 12), 4, [PALE], [PALE, MIST, HAZE], INK, INK, lip=WHITE)      # the ring it turns on
    T = 17                                                            # the arm: a box of lattice. Its top is 11 deep, its front 10 high
    for x in range(112):
        k = x % 16
        z = k if k < 8 else 15 - k                                    # 0..7..0
        for y, c in ((0, INK), (1, R1), (2, R2), (3, INK), (8, INK), (9, R1), (10, R1), (11, R2), (12, INK), (17, INK), (18, R2), (19, R3), (20, INK)):
            a.put(x, T + y, c)
        if k in (0, 1, 2, 3):                                         # struts square across the top
            for y in range(4, 8):
                a.put(x, T + y, (INK, R1, R2, INK)[k])
    for x in range(-16, 112, 16):                                    # and a zigzag down the front
        for t in range(6):
            for s, e in ((1, 0), (-1, 15)):
                for d, c in ((0, R2), (1, R3), (-1, INK), (2, INK)):
                    X = x + e + s * (t * 8 // 6) + d
                    if 0 <= X < 112 and 12 <= 12 + t <= 17 and (c != INK or a.px[T + 12 + t][X] is None):
                        a.put(X, T + 12 + t, c)
    for x, c in ((0, INK), (111, INK), (1, R1), (110, R3)):
        rect(a, x, T, x, T + 20, c)
    # the peak: near legs lit, far legs behind them, drawing in to a cap
    cx = mx + 7.5
    for far in (True, False):
        for y in range(3, 26 if not far else 20):
            t = (y - 3) / 22
            hw = 2.5 + 5.5 * t if not far else 2 + 4 * t
            x0, x1 = round(cx - hw), round(cx + hw)
            if far:
                a.put(x0, y, R3), a.put(x0 + 1, y, INK), a.put(x1, y, INK), a.put(x1 - 1, y, R3)
                continue
            if y in (9, 16, 22):
                rect(a, x0, y, x1, y, R1), rect(a, x0, y + 1, x1, y + 1, INK)
            for i, c in enumerate((INK, R1, R2, INK)):
                a.put(x0 + i, y, c)
            for i, c in enumerate((INK, R3, R2, INK)):
                a.put(x1 - i, y, c)
    depth.extrude(a, mx + 3, 0, depth.slab(10, 5, 1), 2, [WHITE], [MIST, HAZE], INK, INK, lip=PALE)
    # stays, a pair each way: one to the far rail of the arm, one to the near
    def line(x0, y0, x1, y1):
        n = max(abs(x1 - x0), abs(y1 - y0))
        for t in range(n + 1):
            a.put(round(x0 + (x1 - x0) * t / n), round(y0 + (y1 - y0) * t / n), INK)
    line(mx + 13, 2, 92, T + 1), line(mx + 13, 4, 92, T + 10)
    line(mx + 2, 2, 14, T - 4)
    # the weight: three blocks of concrete across the short end
    for i in range(3):
        box(a, i * 6, T - 5, 7, 12, 17, WHITE if i == 0 else PALE, (MIST, MIST, HAZE) if i < 2 else (HAZE, HAZE, HAZE), WHITE)
    # the cab, hung in front of the mast: roof, window wrapped round, red sill
    X, Y = mx + 15, T + 18
    box(a, X, Y, 18, 8, 15, PALE, (MIST, MIST, HAZE), WHITE)
    rect(a, X + 2, Y + 9, X + 15, Y + 16, INK), rect(a, X + 3, Y + 10, X + 10, Y + 15, SKY), rect(a, X + 12, Y + 10, X + 14, Y + 15, SKY_D)
    rect(a, X + 3, Y + 10, X + 10, Y + 10, SEA_D), rect(a, X + 12, Y + 10, X + 14, Y + 10, SEA_D)
    for t in range(4):
        a.put(X + 5 + t, Y + 14 - t, WHITE), a.put(X + 6 + t, Y + 14 - t, WHITE)
    rect(a, X + 1, Y + 18, X + 16, Y + 19, R2), rect(a, X + 1, Y + 20, X + 16, Y + 20, R3)
    # the trolley under the arm, two ropes, and the hook on its block
    box(a, 79, T + 18, 16, 4, 6, PALE, (PALE, MIST, HAZE), WHITE)
    for x in (83, 89):
        rect(a, x, T + 28, x, T + 46, INK)
    box(a, 80, T + 44, 14, 5, 6, WHITE, (PALE, MIST, HAZE), WHITE)
    for x, y in ((86, 55), (86, 56), (87, 57), (88, 58), (88, 59), (87, 60), (86, 60), (85, 60), (84, 59)):
        a.put(x, T + y, INK), a.put(x + 1, T + y, INK)
    shade(a, {(x, y) for x in range(48, 58) for y in range(142, 156) if (x - 48) + abs(y - 149) < 9})
    return a.image()


def scaffold():
    """poles four pixels across, boards with a front edge"""
    a, B1, B2 = Art(32, 32), (238, 230, 164), (205, 156, 82)
    for y in (0, 16):
        rect(a, 0, y + 3, 31, y + 3, HAZE), rect(a, 0, y + 4, 31, y + 4, INK)
        rect(a, 0, y + 10, 31, y + 11, B1), rect(a, 0, y + 12, 31, y + 13, B2), rect(a, 0, y + 14, 31, y + 14, INK)
    for x in (2, 18):
        for i, c in enumerate((INK, WHITE, HAZE, INK)):
            rect(a, x + i, 0, x + i, 31, c)
    return a.image()


def frame():
    a = Art(32, 32)
    for i, c in enumerate((INK, WHITE, PALE, MIST, HAZE, INK)):
        rect(a, 11 + (i if i < 3 else i + (i > 3) * 2), 7, 11 + (i + (i >= 3) * 2), 31, c)
    for y, c in enumerate((INK, WHITE, PALE, HAZE, HAZE, INK)):
        rect(a, 0, y, 31, y, c)
    rect(a, 8, 5, 21, 10, INK), rect(a, 9, 5, 20, 5, PALE), rect(a, 9, 6, 20, 8, MIST), rect(a, 9, 9, 20, 9, HAZE)
    for x in (10, 18):
        rect(a, x, 7, x + 1, 7, INK)
    return a.image()


def rack(w=80):
    """free-standing, indoors. Outlined posts with their tops showing, and the vessels lying on a shelf between them"""
    a = Art(w, 64)
    rect(a, 2, 4, w - 3, 60, INK), rect(a, 4, 6, w - 5, 58, NAVY)
    vessels(a, 8, 26, (w - 16) // 16, 2, 20)
    for x in (0, w - 8):
        rect(a, x, 2, x + 7, 60, INK)
        for i, c in enumerate((WHITE, WHITE, PALE, MIST, HAZE, HAZE)):
            rect(a, x + 1 + i, 7, x + 1 + i, 59, c)
        rect(a, x + 1, 3, x + 6, 5, WHITE), rect(a, x + 1, 6, x + 6, 6, HAZE)
    rect(a, 8, 56, w - 9, 57, WHITE), rect(a, 8, 58, w - 9, 59, HAZE), rect(a, 8, 60, w - 9, 60, INK)
    shade(a, {(x, y) for x in range(3, w) for y in (61, 62)})
    return a.image()


def cutaway_flat():
    """V1, for the before and after. One for the visitors: a vessel on a stand, opened up in steps. White shell, the blue membrane rolled up inside it, the mesh between its turns, and the pipe down the middle"""
    a = Art(48, 32)
    depth.extrude(a, 1, 12, depth.slab(45, 12, 2), 5, [PALE], [MIST, HAZE], INK, INK, lip=WHITE)
    for x in (8, 36):                                                 # two cradles
        rect(a, x, 16, x + 4, 19, INK), rect(a, x + 1, 17, x + 3, 18, HAZE)
    for r, x1, cols in ((2, 45, (GREY, MIST, GREY)), (5, 39, (PALE, WHITE, MIST)), (6, 31, (SKY, SKY_D, SEA_D)), (8, 22, (WHITE, PALE, HAZE))):
        cy, part = 9, {}
        for x in range(2, x1 + 3):
            for y in range(cy - r, cy + r):
                v = (y + .5 - cy) / r
                over = x - x1 + 2
                if over > 0 and (over / 3) ** 2 + v * v > 1 or x < 4 and (4 - x) / 3 > 1 - v * v * .7:
                    continue
                part[x, y] = v
        for (x, y), v in part.items():
            off = [(x + i, y + j) not in part for i, j in ((1, 0), (0, 1), (-1, 0), (0, -1))]
            c = cols[0] if v < -.25 else cols[1] if v < .45 else cols[2]
            if r == 5 and (x + y) % 4 == 0 and v > -.6:
                c = HAZE                                              # the mesh
            if r == 8 and 15 <= x <= 17:
                c = SKY if v < .45 else SKY_D
            a.put(x, y, INK if off[0] or off[1] or off[2] else SOFT if off[3] else c)
    shade(a, {(x, y) for x in range(4, 48) for y in (29, 30)})
    return a.image()


def cutaway_turned():
    """the rack's tube on its side, its cut ends turned towards you. A thin white casing, the membrane rolled up inside it like a carpet, and the pipe in the middle"""
    a = Art(64, 48)
    depth.extrude(a, 6, 26, depth.slab(42, 13, 2), 4, [PALE], [MIST, HAZE], INK, INK, lip=WHITE)
    rect(a, 8, 28, 45, 31, HAZE)       # what the tube throws on its stand
    cy = 17
    def part(x0, x1, rx, ry, body, face, band=()):
        cells = {}
        for y in range(cy - ry, cy + ry):
            v = (y + .5 - cy) / ry
            e = rx * math.sqrt(max(0, 1 - v * v))
            for x in range(x0, x1 + rx + 1):
                on = (x + .5 - x1) / rx
                if on * on + v * v <= 1:
                    cells[x, y] = face(on, v)
                elif x < x1 and x + .5 > x0 + rx - e:
                    cells[x, y] = (SKY if v < .3 else SKY_D) if round(x - e) in band else body(v)
        for (x, y), c in cells.items():
            e = [(x + i, y + j) not in cells for i, j in ((1, 0), (0, 1), (-1, 0), (0, -1))]
            a.put(x, y, INK if e[0] or e[1] else SOFT if any(e) else c)
    white = lambda v: PALE if v < -.75 else WHITE if v < -.25 else PALE if v < .15 else MIST if v < .6 else HAZE
    blue = lambda v: SKY if v < -.05 else SKY_D if v < .5 else SEA_D
    steel = lambda v: WHITE if v < -.1 else MIST if v < .4 else GREY
    def roll(on, v):
        r, t = math.hypot(on, v), (math.atan2(v, on) / (2 * math.pi)) % 1
        if r > .84:
            return SOFT
        return (SKY_D if v < .2 else SEA_D) if (r * 2 - t) % 1 < .45 else WHITE if v < .3 else PALE
    part(2, 28, 8, 11, white, lambda on, v: (WHITE if v < .25 else MIST) if math.hypot(on, v) > .86 else NAVY, range(5, 9))
    part(28 - 7, 40, 7, 9, blue, roll)
    part(40, 49, 2, 3, steel, lambda on, v: INK if math.hypot(on, v) < .7 else PALE)
    for x, t in ((10, 24), (27, 24)):                                  # the cradles: the tube lies in them, so their near side covers its foot
        rect(a, x, t, x + 9, 33, INK), rect(a, x + 1, t + 1, x + 8, t + 2, WHITE), rect(a, x + 1, t + 3, x + 8, 32, MIST), rect(a, x + 6, t + 3, x + 8, 32, HAZE)
        a.put(x, t, None) , a.put(x + 9, t, None)
    shade(a, {(x, y) for x in range(9, 51) for y in range(30, 45) if x + y < 92})
    return a.image()


def cutaway():
    """V3, the owner's "it just needed better shading": V1's drawing, side on, pixel for pixel in outline, with every layer shaded as a round tube in the steps of the
    racks' tubes. Each layer is in shadow where it comes out of the one before, and the tube throws a shadow on its stand. (V2, with its ends turned to us, is cutaway_turned)"""
    a = Art(48, 32)
    depth.extrude(a, 1, 12, depth.slab(45, 12, 2), 5, [WHITE], [MIST, HAZE], INK, INK, lip=WHITE)
    for x in range(3, 45):                                            # the stand: its top is pale, its front a clear step darker
        for y in range(13, 24):
            if a.px[y][x] == WHITE:
                a.put(x, y, PALE if y < 23 else WHITE)
    for x in range(3, 46):                                            # the tube's shadow on it: deepest under the fat end
        for y in range(14, 16 if x > 39 else 17 if x > 25 else 20):
            if a.px[y][x] in (PALE, WHITE):
                a.put(x, y, HAZE)
    for x in (8, 36):                                                 # two cradles
        rect(a, x, 16, x + 4, 19, INK), rect(a, x + 1, 17, x + 1, 18, WHITE), rect(a, x + 2, 17, x + 3, 18, MIST)
    body = (PALE, PALE, WHITE, WHITE, WHITE, WHITE, PALE, PALE, PALE, MIST, MIST, MIST, HAZE, HAZE, HAZE, HAZE)      # the racks' tube, top to bottom
    blue = (SKY, SKY, SKY, SKY, SKY, SKY_D, SKY_D, SKY_D, SEA_D, SEA_D, SEA_D, SEA_D)
    mesh = (WHITE, WHITE, WHITE, WHITE, PALE, PALE, MIST, MIST, HAZE, HAZE)
    pipe_ = (WHITE, WHITE, HAZE, HAZE)
    dim = {WHITE: MIST, PALE: HAZE, MIST: HAZE, HAZE: HAZE, SKY: SKY_D, SKY_D: SEA_D, SEA_D: SEA_D}
    cy = 9
    for r, x1, before, ramp in ((2, 45, 39, pipe_), (5, 39, 31, mesh), (6, 31, 22, blue), (8, 22, None, body)):
        part = set()
        for x in range(2, x1 + 3):
            for y in range(cy - r, cy + r):
                v, over_ = (y + .5 - cy) / r, x - x1 + 2
                if not (over_ > 0 and (over_ / 3) ** 2 + v * v > 1 or x < 4 and (4 - x) / 3 > 1 - v * v * .7):
                    part.add((x, y))
        for x, y in part:
            off = [(x + i, y + j) not in part for i, j in ((1, 0), (0, 1), (-1, 0), (0, -1))]
            i = y - cy + r
            c = ramp[i]
            if r == 8 and 15 <= x <= 17:
                c = SKY if i < 8 else SKY_D if i < 12 else SEA_D
            if r == 5 and (x + y) % 4 == 0 and i < 8:
                c = HAZE                                              # the mesh
            elif before and x <= before + 2:
                c = dim[c]                                            # in the shade of the layer it comes out of
            a.put(x, y, INK if off[0] or off[1] or off[2] else SOFT if off[3] else c)
    shade(a, {(x, y) for x in range(4, 48) for y in (29, 30)})
    return a.image()
