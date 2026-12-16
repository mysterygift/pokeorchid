"""The Grand Juran Hotel & Casino, three ways. The ground floor is Mauville's Game Corner itself, pixel for pixel, with its middle bays repeated;
the hotel stands behind it on the casino's flat roof. Doors and lanes: see LANE at the foot."""
import math
import os

from PIL import Image

import kit
from kit import Canvas, Stage, chamfer, game_corner

# the third version's colours: the approved rooms' velvet and gold, in the Game Corner palette's slots
VELVET = dict(kit.CASINO, P=(222, 90, 90), p=(189, 65, 74), q=(148, 41, 65), r=(115, 49, 65), M=(197, 148, 57), m=(255, 238, 172), b=(180, 164, 164))
kit.PALS["velvet"] = VELVET
kit.DARK["velvet"] = dict(kit.DARK["casino"], W="M", Y="M", m="M", M="r", b="s")
kit.LIT["velvet"] = dict(kit.LIT["casino"], W="Y", Y="M", m="Y", M="r")
FRONT = 5 * 16                                                  # the Game Corner's height


def front(cv, w, x, y):
    """Mauville's front, w cells wide (odd)"""
    src, k = game_corner(), (w - 5) // 2
    back = {c: n for n, c in kit.CASINO.items()}
    for i, col in enumerate([0] + [1] * k + [2, 3, 4] + [5] * k + [6]):
        for j in range(FRONT):
            for u in range(16):
                c = src[j][col * 16 + u]
                if c:
                    cv.put(x + i * 16 + u, y + j, cv.c[back[c]] if c in back else "D")


def chest(cv, x, y):
    """Gimmighoul in its chest: the game's own icon, each colour swapped for the nearest of the casino's, shapes untouched"""
    im = Image.open(os.path.join(kit.ROOT, "graphics", "pokemon", "gimmighoul", "icon.png"))
    raw = im.getpalette()
    use = [k for k in "WmMbgsnNYPpqr"]
    b = im.crop((0, 0, 32, 32)).getbbox()
    for j in range(32):
        for i in range(32):
            v = im.getpixel((i, j)) & 15
            if v:
                c = raw[v * 3:v * 3 + 3]
                k = ICON.get(tuple(c)) or min(use, key=lambda k: sum((p - q) ** 2 * w for p, q, w in zip(cv.c[k], c, (2, 4, 3))))
                cv.put(x + i, y + j, k)
    return b


ICON = {}


# two dice caught mid-roll, 16 by 17, standing on a corner: lit top, shaded left, darker right
DICE = ("......nnn....... ....nnWWWnn..... ..nnWWWWWWWnn... nnWWWWqqqWWWWnn. nWWWWWqqqWWWWWn. nbnWWWWWWWWWngn. nbbnnWWWWWnnggn. nbnnbnnWnnggggn. "
        "nbnnbbbnggggnnn. nbbbbbbngnngnnn. .nbbbbbngnngggn. .nbbbnnngggggn.. ..nnbnnngggnn... ....nnbnggn..... ......nnn.......",
        ".......nnn...... .....nnWWWnn.... ...nnWnnWWWWnn.. .nnWWWnnWWWWWWnn .nWWWWWWWWnnWWWn .ngnWWWWWWnnWnbn .nggnnWWWWWnnbbn .nggggnnWnnnnbbn "
        ".ngnngggnbbnnbbn .ngnngggnbbbbbbn .ngggggnnbbbbbn. ..ngggnnnbnnbbn. ...nnggnnbnnnn.. .....nngnbnn.... .......nnn......")


def board(cv, cx, y):
    """the sign, 80 by 32 on the tile grid: Gimmighoul in its chest, dice rolling away either side. No lettering: the post by the door has the name"""
    x0, x1 = cx - 40, cx + 39
    cv.rect(x0, y, x1, y + 1, "p"), cv.rect(x0, y + 2, x1, y + 31, "r"), cv.rect(x0 + 4, y + 6, x1 - 4, y + 25, "N"), cv.rect(x0, y + 31, x1, y + 31, "n")
    for yy in (y + 3, y + 27):
        for i in range(x0 + 1, x1, 4):
            cv.put(i, yy, "W"), cv.put(i + 1, yy, "C"), cv.put(i, yy + 1, "C"), cv.put(i + 1, yy + 1, "n")
    for j in range(y + 8, y + 25, 4):
        for xx in (x0 + 1, x1 - 2):
            cv.put(xx, j, "W"), cv.put(xx + 1, j, "C"), cv.put(xx, j + 1, "C"), cv.put(xx + 1, j + 1, "n")
    cv.draw(cx - 33, y + 8, DICE[0]), cv.draw(cx + 17, y + 7, DICE[1])
    for x, yy in ((-35, 10), (-34, 9), (-33, 8), (-32, 7), (-18, 23), (-17, 22), (-16, 21), (34, 9), (33, 8), (32, 7), (31, 6), (17, 23), (16, 22), (15, 21)):
        cv.put(cx + x, y + yy, "Y")                             # the marks of their roll
    chest(cv, cx - 16, y + 1)


def rooms(x0, x1, base, ztop, bulbs=True):
    """hotel wall: the Game Corner roof's own tall windows, a floor each, between pink piers; bulbs run up the corners"""
    def wall(x, z, f):
        k = (z - base) % 16
        if z >= ztop - 8:
            j = z - (ztop - 8)
            if f == "f" and bulbs and j in (3, 4) and (x - x0) % 4 < 2:
                return ("W" if (x - x0) % 4 == 0 else "C") if j == 4 else ("C" if (x - x0) % 4 == 0 else "n")
            return {"l": "p", "f": "r", "r": "r"}[f] if j > 0 else "n"
        if f == "l":
            return "q" if k < 2 else "P"
        if f == "r":
            return "r" if k < 2 else "q"
        e = min(x - x0, x1 - x)
        if e < 16:                                              # the corner pier
            if bulbs and e in (12, 13) and z % 4 < 2:
                left = (x - x0) % 2 == 0
                return ("W" if left else "C") if z % 4 == 1 else ("C" if left else "n")
            return "r" if e in (11, 14, 15) or bulbs and e in (12, 13) else "p" if x - x0 < 16 else "q"
        u = (x - x0 - 16) % 8
        if k < 2:
            return "q" if k else "r"
        if k == 15:
            return "p"
        if 2 <= u <= 5:
            return "r" if u in (2, 5) or k in (2, 14) else "b" if u == 4 and k < 12 or k == 8 else "C"
        return "P" if u < 2 or u > 5 else "p"
    return wall


def parapet(st, m, z, cv):
    inner = {(x, y) for x, y in m if all((x + i, y + j) in m for i, j in ((3, 0), (-3, 0), (0, 3), (0, -3), (2, 2), (-2, 2), (2, -2), (-2, -2)))}
    return lambda x, y: ("p" if (x, y - 1) not in m or (x - 1, y) not in m or (x, y + 1) not in m else "q") if (x, y) not in inner else \
        "n" if any((x - i, y - j) not in inner for i, j in ((0, 1), (0, 2))) else "b"


def terrace(st, m, z):
    """the casino's own flat roof, behind its pink front"""
    inner = {(x, y) for x, y in m if all((x + i, y + j) in m for i, j in ((3, 0), (-3, 0), (0, -3), (2, -2), (-2, -2)))}
    st.block(m, z, z + 1, lambda x, y: ("p" if (x, y - 1) not in m or (x - 1, y) not in m else "q") if (x, y) not in inner else
             "n" if (x, y - 2) not in inner else "g" if (y - 18) % 8 else "s", "r")


def chip(cv, cx, cy, r=15):
    """a casino chip standing on the roof"""
    for lift in (3, 2, 1, 0):
        for y in range(-r, r + 1):
            for x in range(-r, r + 1):
                d = math.hypot(x, y)
                if d > r + .3:
                    continue
                a = (math.atan2(y, x) / math.pi * 6 + 12.5) % 2
                c = "r" if lift else ("W" if a < 1 else "q") if d > r - 5 else "Y" if d > r - 6.6 else "N"
                cv.put(cx + x + lift, cy + y + (lift > 1), c)
    cv.draw(cx - 5, cy - 6, ".YYYYYYY.. .YYYYYYYY. .YY....YY. .YY....YY. YYYYYYYYY. YYYYYYYY.. .YY....... YYYYYYY... .YY....... .YY.......")
    cv.rect(cx - 9, cy + r, cx + 9, cy + r + 2, "r"), cv.rect(cx - 9, cy + r, cx + 9, cy + r, "q")


# ------------------------------------------------------------------ A: one tower, a chip on top
def marquee():
    w, floors = 11, 5
    Dt, zr, zt = 40, 58, 58 + floors * 16 + 8
    cv = Canvas(w, 16, "casino")
    foot = cv.h - 8                                              # where the front wall meets the ground
    g = foot - 72                                                # plan row 72 is the front wall
    st = Stage(cv, g)
    m0 = chamfer(8, cv.w - 9, 22, 61, 8)
    terrace(st, m0, zr)
    m = chamfer(32, cv.w - 33, 22, 22 + Dt - 9, 8)
    st.block(m, zr, zt, parapet(st, m, zt, cv), rooms(32, cv.w - 33, zr, zt))
    front(cv, w, 0, cv.h - FRONT)
    chip(cv, cv.w // 2 - 1, g + 36 - zt - 11)
    board(cv, cv.w // 2, cv.h - FRONT)
    cv.drop(0, cv.w - 1, cv.h - 48, cv.h - 17)
    return cv.edge()


# ------------------------------------------------------------------ B: two towers carrying a garden deck
def twin():
    w, floors = 13, 5
    zr, zt = 58, 58 + floors * 16 + 4
    cv = Canvas(w, 16, "casino")
    foot = cv.h - 8
    g = foot - 72
    st = Stage(cv, g)
    terrace(st, chamfer(8, cv.w - 9, 22, 61, 8), zr)
    for x0 in (16, cv.w - 80):
        m = chamfer(x0, x0 + 63, 22, 52, 8)
        st.block(m, zr, zt, "r", rooms(x0, x0 + 63, zr, zt, False))
    r = 17
    deck = {(x, y) for x in range(2, cv.w - 2) for y in range(18, 18 + 2 * r + 4)
            if math.hypot(max(0, 26 - x, x - (cv.w - 27)) / 24, (y - 36.5) / 19) <= 1}
    inner = {(x, y) for x, y in deck if all((x + i, y + j) in deck for i, j in ((4, 0), (-4, 0), (0, 3), (0, -3)))}

    def top(x, y):
        if (x, y) not in inner:
            return "W" if (x, y - 1) not in deck or (x - 1, y) not in deck else "P"
        if 46 < x < cv.w - 78 and 30 < y < 44:                  # the pool
            return "W" if x in (47, cv.w - 79) or y in (31, 43) else "b" if y < 34 else "C"
        return "M" if any((x - i, y - j) not in inner for i, j in ((0, 1), (0, 2), (1, 0))) else "m"
    st.block(deck, zt, zt + 12, top, lambda x, z, f: ("n" if z == zt else ("W" if x % 4 == 0 else "C") if z == zt + 6 and x % 4 < 2 else
                                                      ("C" if x % 4 == 0 else "n") if z == zt + 5 and x % 4 < 2 else "r" if 3 < z - zt < 8 else
                                                      "P" if f != "r" and x < cv.w - 24 else "q"))
    row = g - zt - 12
    for x, y in ((26, 37), (170, 37), (154, 45)):                          # palms in tubs
        cv.draw(x, row + y - 9, ".nMM.MMn.. nMMMnMMMn. MMnMMMnMM. Mn.MrM.nM. n..nr..... ...rr..... ....r..... ..MrrMM... .MMMMMMM.. ..MMMMM...")
    cv.rect(58, row + 34, 66, row + 34, "W"), cv.rect(92, row + 39, 98, row + 39, "W")
    front(cv, w, 0, cv.h - FRONT)
    board(cv, cv.w // 2, cv.h - FRONT)
    cv.drop(0, cv.w - 1, cv.h - 48, cv.h - 17)
    return cv.edge()


# ------------------------------------------------------------------ C: set back in steps to a gold dome
def crown():
    w = 13
    zr = 58
    cv = Canvas(w, 17, "velvet")
    foot = cv.h - 8
    g = foot - 72
    st = Stage(cv, g)
    terrace(st, chamfer(8, cv.w - 9, 22, 61, 8), zr)
    z1, z2 = zr + 3 * 16 + 8, zr + 5 * 16 + 16
    m1, m2 = chamfer(16, cv.w - 17, 20, 59, 8), chamfer(48, cv.w - 49, 20, 51, 8)
    st.block(m1, zr, z1, parapet(st, m1, z1, cv), rooms(16, cv.w - 17, zr, z1))
    st.block(m2, z1, z2, parapet(st, m2, z2, cv), rooms(48, cv.w - 49, z1, z2))
    cx, cy = cv.w // 2 - .5, 35
    drum = {(x, y) for x in range(cv.w) for y in range(80) if ((x - cx) / 23.9) ** 2 + ((y - cy) / 11) ** 2 <= 1}
    st.block(drum, z2, z2 + 8, "Y", lambda x, z, f: "r" if z == z2 else "M" if x > cx + 8 or z == z2 + 7 else "Y" if x > cx - 16 else "m")
    R = 21
    for k in range(R):                                          # ribs of gold, lit from the top left
        rr = math.sqrt(R * R - k * k)
        for x in range(int(cx - rr) - 1, int(cx + rr) + 2):
            for y in range(int(cy - rr * .46) - 1, int(cy + rr * .46) + 2):
                X, Y = (x - cx) / rr, (y - cy) / (rr * .46)
                if X * X + Y * Y > 1:
                    continue
                rib = any(abs(X - v) < 1.1 / rr for v in (-.8, -.35, .15, .6))
                v = X * .75 - k / R * .55 + .25
                st.dot(x, y, z2 + 8 + k, "M" if rib and v < .55 else "r" if v > .75 else "M" if v > .42 else "Y" if v > -.45 else "m")
    for k in range(14):
        for dx in (-1, 0, 1):
            if k < 4 or dx == 0 or 6 <= k <= 9:
                st.dot(int(cx) + dx, cy, z2 + 8 + R + k, "m" if dx < 0 else "Y" if dx == 0 else "M")
    front(cv, w, 0, cv.h - FRONT)
    board(cv, cv.w // 2, cv.h - FRONT)
    cv.drop(0, cv.w - 1, cv.h - 48, cv.h - 17)
    return cv.edge()


# ------------------------------------------------------------------ the lane: a back wing between two towers, and what's left lying in it
def wing(look="casino"):
    """four cells wide, the outer two behind the buildings either side: staff door, its lamp, a barred window, a fan"""
    D, Z = 20, 44
    cv = Canvas(4, 4, look)
    g = cv.h - D
    st = Stage(cv, g)
    m = chamfer(0, 63, 0, D - 1, 0)
    st.block(m, 0, Z, parapet(st, m, Z, cv), lambda x, z, f: "n" if z < 2 else "p" if z == Z - 1 else "q" if z > Z - 5 else "n" if z == Z - 5 else
             "s" if z % 4 == 0 or (x + (z // 4 % 2) * 4) % 8 == 0 else "r")
    y, x = cv.h - 1, 32                                          # the staff door: a whole tile wide, as the town's other doors, in a steel frame
    cv.rect(x, y - 24, x + 15, y, "n"), cv.rect(x + 1, y - 23, x + 14, y, "s")
    cv.rect(x + 2, y - 21, x + 13, y, "n"), cv.rect(x + 2, y - 20, x + 13, y, "g")
    cv.rect(x + 2, y - 20, x + 2, y, "W"), cv.rect(x + 12, y - 20, x + 13, y, "s")
    cv.rect(x + 4, y - 18, x + 10, y - 12, "n"), cv.rect(x + 5, y - 17, x + 9, y - 13, "C"), cv.rect(x + 8, y - 17, x + 9, y - 13, "b")
    cv.rect(x + 10, y - 9, x + 11, y - 8, "Y"), cv.rect(x + 3, y - 4, x + 11, y - 2, "s")
    cv.rect(x + 2, y - 31, x + 13, y - 29, "g"), cv.rect(x + 2, y - 31, x + 13, y - 31, "W"), cv.rect(x + 2, y - 28, x + 13, y - 28, "n")
    cv.rect(x + 4, y - 27, x + 11, y - 26, "Y"), cv.rect(x + 6, y - 26, x + 9, y - 26, "W")
    cv.rect(50, y - 17, 55, y - 8, "n"), cv.rect(51, y - 16, 54, y - 9, "g"), cv.rect(51, y - 16, 54, y - 16, "W")     # the card reader: lamp, slot
    cv.rect(52, y - 14, 53, y - 13, "Y"), cv.rect(51, y - 11, 54, y - 11, "n"), cv.rect(54, y - 15, 54, y - 12, "s")
    cv.rect(17, y - 23, 30, y - 12, "n"), cv.rect(18, y - 22, 29, y - 13, "b")          # a barred window, 12 by 10
    for i in (20, 23, 26):
        cv.rect(i, y - 22, i + 1, y - 13, "s")
    cv.rect(17, y - 11, 30, y - 11, "g")
    return cv


def props():
    """bins, crates with Team Torrent's three waves, and a standing unit: one cell each, seen from above"""
    out = {}
    cv = Canvas(1, 2, "glass")                                   # bin
    st = Stage(cv, 18)
    m = chamfer(2, 13, 2, 11, 1)
    st.block(m, 0, 11, lambda x, y: "t" if (x, y - 1) not in m or (x - 1, y) not in m else "T", lambda x, z, f: "n" if z == 0 else "s" if z == 8 else "K" if x > 10 else "T")
    cv.rect(6, 14, 9, 14, "n")
    out["bin"] = cv.edge()
    cv = Canvas(1, 2, "flats")                                   # crates
    st = Stage(cv, 18)
    for z in (0, 10):
        m = chamfer(1 + z // 10, 14 - z // 10, 1, 11, 0)
        st.block(m, z, z + 10, lambda x, y: "e" if (x, y - 1) not in m or (x - 1, y) not in m else "F" if (y - 1) % 4 == 0 else "E",
                 lambda x, k, f, z=z: "F" if k in (z, z + 9) else "u" if x in (1, 14) else "f" if (k - z) % 4 else "F")
    cv.draw(5, 22, ".T.T.T T.T.T.")
    out["crate"] = cv.edge()
    return out


ALL = {"A": marquee, "B": twin, "C": crown}
