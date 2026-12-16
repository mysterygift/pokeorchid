"""Option C as a walk-in mini Tosa: the floor plan, the new art and a cell-by-cell check. sheets_c.py draws the sheets from this.

The coast is the region map's own (dev_scripts/orchid_ui/ref/tosa_terrain.png), the districts stand where their cities do, and roads join
the ones the region joins. Roads are the power lines too: the line down the middle is yellow when the district has power.
District art keeps to General palettes 1 to 5, so lights out is a darkened copy of those five palettes and no new tiles."""
import importlib.util
import math
import os
import random
import re
import subprocess

import kit
import turbines2 as t2
from kit import T, a4, gate, meta, person, piece

from PIL import Image, ImageDraw

HERE = os.path.dirname(os.path.abspath(__file__))
_s = importlib.util.spec_from_file_location("changu_kit", os.path.join(HERE, "..", "changu_gym", "kit.py"))
ck = importlib.util.module_from_spec(_s)                    # Gym 7's office walls
_s.loader.exec_module(ck)
GRID = os.environ.get("GRID", os.path.join(HERE, "grid"))    # clang++ -O2 -std=c++17 -o grid grid.cpp
NAME = ["Timah", "Faber", "Pinestamp", "Senoko", "Telok", "Changu", "Bura", "Juran", "Tosa Port", "Moongrove", "Inka", "Corral"]
W, H = 50, 39
PW, PH = 6, 4                                              # a plaza
AT = {0: (9, 7), 1: (20, 7), 2: (30, 9), 3: (41, 10), 4: (3, 15), 5: (20, 16), 6: (31, 18), 7: (33, 27), 8: (3, 24), 9: (12, 24), 10: (21, 29), 11: (42, 29)}


def run(*pts):
    out = [pts[0]]
    for (x, y) in pts[1:]:
        a, b = out[-1]
        while (a, b) != (x, y):
            a += (x > a) - (x < a)
            b += (y > b) - (y < b) if a == x else 0
            out.append((a, b))
    return out


# a road: from, to, its cells, the gate's cell and which way the bar lies, and what it crosses
ROADS = [(8, 4, run((8, 23), (8, 19)), (8, 21), "h"), (8, 9, run((9, 26), (11, 26)), (10, 26), "v"), (4, 0, run((8, 14), (8, 10)), (8, 11), "h"),
         (4, 9, run((9, 17), (12, 17), (12, 23)), (12, 20), "h"), (0, 1, run((15, 9), (19, 9)), (17, 9), "v"), (1, 2, run((26, 10), (29, 10)), (28, 10), "v"),
         (1, 5, run((20, 11), (20, 15)), (20, 13), "h"), (2, 5, run((30, 13), (30, 14), (27, 14), (27, 18), (26, 18)), (28, 14), "v"),
         (5, 6, run((26, 19), (30, 19)), (29, 19), "v"), (5, 10, run((21, 20), (21, 28)), (21, 24), "h"),
         (6, 3, run((36, 17), (36, 16), (41, 16), (41, 14)), (38, 16), "v"), (9, 10, run((18, 27), (19, 27), (19, 31), (20, 31)), (19, 29), "h"),
         (10, 7, run((27, 31), (30, 31), (30, 29), (32, 29)), (29, 31), "v"), (7, 11, run((39, 29), (41, 29)), (40, 29), "v")]
PIER = run((5, 28), (5, 34))                               # from the hall's platform to Tosa Port
DESK = (3, 35, 8, 37)                                      # the platform, in the hall
FARM = [(11, 33), (15, 33), (41, 26), (45, 25)]            # offshore turbines, always turning: the 6 MW you start with
TRAINERS = [(9, "pokemon_ranger_m", 4, 3, "up"), (0, "picnicker", 2, 3, "up"), (10, "port_worker", 1, 3, "up"), (11, "man_5", 3, 3, "up"), (6, "executive", 3, 3, "up")]
MO = (3, 2, 2, "down")

# ------------------------------------------------------------------ colours
L1, L2, L3, L4, L5 = [kit.GENERAL[i] for i in (1, 2, 3, 4, 5)]
WHT, PAL, MIS, HAZ, GRE, SLA, NAV = (255, 255, 255), (222, 230, 238), (189, 205, 230), (156, 180, 222), (131, 131, 139), (98, 98, 123), (65, 74, 106)
YEL, OCH, INK, STL, SKY = (248, 208, 48), (200, 144, 24), (40, 40, 48), (156, 164, 189), (172, 197, 230)
G, GD, GL = (115, 197, 164), (65, 180, 131), (164, 213, 197)
TL, TM, TG, TK = (180, 255, 131), (131, 197, 98), (57, 139, 49), (57, 82, 0)
SAND = (255, 197, 148)
ROOF = {"red": ((238, 148, 115), (222, 106, 98), (205, 65, 82), (65, 74, 106)), "blue": ((115, 189, 246), (98, 172, 238), (98, 98, 123), (65, 74, 106)),
        "tan": ((238, 230, 164), (222, 205, 131), (205, 156, 82), (98, 98, 123)), "grey": ((222, 230, 238), (189, 205, 230), (156, 180, 222), (98, 98, 123)),
        "green": ((180, 255, 131), (131, 197, 98), (57, 139, 49), (57, 82, 0)), "brown": ((222, 148, 115), (164, 98, 90), (106, 90, 90), (65, 57, 49))}
HALL = [kit.pal("tower", 10), kit.pal("tower", 12)]
ASPH, KERB, LINE, OFF = (96, 96, 120), (136, 144, 160), (248, 184, 72), (64, 72, 104)


EDGE, DASPH, DKERB, DLINE = (64, 72, 104), (64, 72, 104), (56, 80, 112), (48, 64, 80)
DISTRICT = [L1, L2, L3, L4, L5]


def dim(c):
    if c in (YEL, OCH):                                    # bulbs and windows go out altogether
        return (40, 48, 80)
    r, g, b = c
    return (int(r * .34 + 8) // 8 * 8, int(g * .37 + 10) // 8 * 8, int(b * .46 + 30) // 8 * 8)


DARKS = [tuple(dim(c) for c in p) for p in DISTRICT]


# ------------------------------------------------------------------ palettes: each 8x8 tile on one of General 1-5, or on the hall's two
_best = {}


def fit(t, pals):
    """(palette number, the tile in that palette's colours, how far its colours moved)"""
    k = (t.tobytes(), len(pals), pals[0])
    if k not in _best:
        cols, best = [(n, c[:3]) for n, c in t.getcolors() if c[3]], None
        for i, q in enumerate(pals):
            m, err = {}, 0
            for n, c in cols:
                e = min(q, key=lambda v: sum((a - b) ** 2 for a, b in zip(v, c)))
                m[c], err = e, err + n * sum((a - b) ** 2 for a, b in zip(e, c))
            if best is None or err < best[0]:
                best = err, i, m
        u, p = t.copy(), None
        p = u.load()
        for y in range(8):
            for x in range(8):
                if p[x, y][3]:
                    p[x, y] = best[2][p[x, y][:3]] + (255,)
        _best[k] = best[1], u, best[0] / 64
    return _best[k]


_dim, UNDIM = {}, {}


def dimmed(t):
    k = t.tobytes()
    if k not in _dim:
        u = t.copy()
        p = u.load()
        for y in range(u.height):
            for x in range(u.width):
                if p[x, y][3]:
                    p[x, y] = dim(p[x, y][:3]) + (255,)
        _dim[k] = u
        UNDIM[u.tobytes()] = t
    return _dim[k]


# ------------------------------------------------------------------ little things
def new(w, h):
    return Image.new("RGBA", (w, h), (0, 0, 0, 0))


def rows(text, key):
    r = text.split()
    im = new(len(r[0]), len(r))
    for y, l in enumerate(r):
        for x, c in enumerate(l):
            if c != ".":
                im.putpixel((x, y), a4(key[c]))
    return im


GK = {"l": TL, "m": TM, "g": TG, "k": TK, "t": (106, 90, 90), "s": GD, "b": (65, 57, 49), "o": (222, 148, 115), "r": (205, 65, 82)}
PINE = rows("...kk... ..kllk.. ..kmgk.. .klmmgk. .kmgggk. klmmgggk kmmggggk .kgkkgk. ...tb...", GK)
BUSH = rows("..kkkk.. .klllgk. klllmmgk kllmmggk klmmmggk kmmmgggk .kggggk. ..kttk.. ..ssssss", GK)
WILLOW = rows(".....kkkkkk..... ...kkllllmmkk... ..kllllmmmmmgk.. .kllllmmmmmmggk. .klllmmmmmgmggk. klllmmgmmmgmgggk klmlmmgmmggmgggk klmgmmgmggkmggkg kmmgmkgmgkkmggkg kmkgmktmgktkgk.g k.k.mktbg.tkg..k ....k.tbk.tb.... ......tb..tb.... .....ttbbttbb... ....ssssssssss..", GK)
LAMP = rows(".kwwk... .wyyw... .wyyw... .kssk... ..gs.... ..gs.... ..gs.... ..gs.... ..gs.... ..gs.... .kggk...", {"k": INK, "w": WHT, "y": YEL, "s": STL, "g": STL})


def house(w, roof, h=8, rf=8, win=True, door=True, ears=False, flat=False):
    """a little building with its whole roof showing: w and h in pixels, on an 8-pixel grid"""
    lt, md, dk, ol = ROOF[roof]
    top = 8 if ears else 0
    im = new(w, top + rf + h)
    d = ImageDraw.Draw(im)
    box = lambda a, b, c, e, col: d.rectangle((a, b, c, e), fill=a4(col))
    if flat:
        box(0, top, w - 1, top + rf - 1, lt), box(1, top + 1, w - 2, top + rf - 3, md), box(0, top + rf - 2, w - 1, top + rf - 1, dk), box(0, top, w - 1, top, dk), box(w - 1, top, w - 1, top + rf - 1, dk)
    else:
        box(0, top, w - 1, top + rf - 1, md), box(1, top, w - 2, top + 1, lt)
        for y in range(top + 3, top + rf - 1, 3):
            box(1, y, w - 2, y, dk)
        box(0, top, 0, top + rf - 1, dk), box(w - 1, top, w - 1, top + rf - 1, ol), box(0, top + rf - 1, w - 1, top + rf - 1, ol)
        im.putpixel((0, top), (0, 0, 0, 0)), im.putpixel((w - 1, top), (0, 0, 0, 0))
    if ears:
        for x0, s in ((1, 1), (w - 2, -1)):
            for k in range(7):
                for j in range(k + 1):
                    im.putpixel((x0 + s * j if s > 0 else x0 + s * j, top - 7 + k + 1), a4(dk if j in (0, k) else lt))
    y0 = top + rf
    box(0, y0, w - 1, y0 + h - 1, WHT), box(0, y0, w - 1, y0, STL), box(w - 2, y0, w - 1, y0 + h - 1, SKY), box(0, y0 + h - 1, w - 1, y0 + h - 1, STL), box(w - 1, y0, w - 1, y0 + h - 1, STL)
    mid = w // 2 - 2
    for y in range(y0 + 2, y0 + h - 3, 8):
        for x in range(2, w - 4, 4):
            if win and not (door and y + 8 >= y0 + h - 1 and mid - 2 <= x <= mid + 3):
                box(x, y, x + 1, y + 2, YEL), box(x, y + 2, x + 1, y + 2, OCH)
    if door:
        box(mid, y0 + h - 6, mid + 3, y0 + h - 1, OCH), box(mid + 1, y0 + h - 5, mid + 2, y0 + h - 1, INK)
    return im


def paste(im, a, x, y):
    im.paste(a, (x, y), a)


def landmark(n):
    """32 wide, its foot at the bottom: what each place is known for on its own signs"""
    im = new(32, 48)
    d = ImageDraw.Draw(im)
    box = lambda a, b, c, e, col: d.rectangle((a, b, c, e), fill=a4(col))

    def bot(a, x, up=0):
        paste(im, a, x, 48 - a.height - up)
    if n == 0:                                             # the green heart of the Reserve: a glasshouse and beds
        bot(BUSH, 0, 24), bot(BUSH, 24, 24), bot(PINE, 8, 26), bot(PINE, 16, 26)
        box(4, 22, 27, 37, SKY), box(4, 22, 27, 23, WHT)
        for x in range(4, 28, 4):
            box(x, 22, x, 37, WHT)
        box(4, 30, 27, 30, WHT), box(4, 37, 27, 37, STL), box(27, 22, 27, 37, STL), box(14, 32, 17, 37, OCH)
        for x in (1, 9, 17, 25):
            box(x, 40, x + 5, 46, (106, 90, 90)), box(x, 40, x + 5, 41, TM), box(x, 43, x + 5, 44, TM), box(x, 46, x + 5, 46, (65, 57, 49))
    elif n == 1:                                           # carved from the cliffs
        for y in range(8, 32):
            t = y - 8
            for x in range(0, 32):
                e = 3 if t < 3 else 1 if t < 8 else 0
                if e <= x < 32 - e:
                    col = (x // 5 + (t > 12)) % 3
                    c = (222, 180, 164) if t < 6 else ((189, 148, 139), (156, 115, 115), (189, 148, 139))[col] if x % 5 else (131, 90, 90)
                    im.putpixel((x, y), a4((98, 65, 82) if x == 31 - e or (t == 0 and 0) else c if t != 6 else (156, 115, 115)))
        bot(house(32, "red", 8, 16), 0)
        box(13, 26, 18, 30, WHT), box(14, 27, 17, 29, (222, 106, 98))
    elif n == 2:                                           # cottages, pines and the market
        bot(PINE, 0, 26), bot(PINE, 8, 28), bot(PINE, 16, 28), bot(PINE, 24, 26)
        bot(house(16, "brown", 8, 8), 0, 12), bot(house(16, "tan", 8, 8), 16, 12)
        for x, c in ((1, (222, 106, 98)), (17, (98, 172, 238))):
            for k in range(14):
                box(x + k, 38, x + k, 41, WHT if k // 2 % 2 else c)
            box(x, 42, x + 13, 45, (164, 98, 90)), box(x, 46, x + 13, 46, (65, 57, 49))
    elif n == 4:                                           # Palm Labs and a kampong house
        bot(house(24, "grey", 16, 8, flat=True), 8, 8), bot(BUSH, 0, 8), bot(house(16, "green", 8, 8), 0), bot(BUSH, 24, 0)
        box(17, 17, 22, 21, (115, 189, 246)), box(17, 17, 22, 17, WHT)
    elif n == 5:                                           # office towers and the airport's control tower
        bot(house(16, "blue", 32, 8, flat=True), 0), bot(house(8, "grey", 24, 8, door=False, flat=True), 16)
        box(26, 22, 28, 47, WHT), box(28, 22, 28, 47, STL), box(26, 47, 28, 47, STL), box(24, 14, 30, 21, SKY), box(24, 14, 30, 15, WHT), box(24, 18, 30, 19, INK), box(24, 21, 30, 21, STL), box(27, 9, 27, 13, STL)
    elif n == 6:                                           # the house with the ears
        bot(house(32, "tan", 16, 16, ears=True), 0)
        box(9, 27, 11, 29, (98, 98, 123)), box(20, 27, 22, 29, (98, 98, 123))
    elif n == 7:                                           # the Grand Juran
        bot(house(24, "red", 24, 8, flat=True), 4, 8), bot(house(32, "red", 8, 8, flat=True), 0)
        box(8, 3, 23, 7, INK), box(9, 4, 22, 6, YEL)
        for x in range(10, 22, 3):
            box(x, 4, x, 6, OCH)
    elif n == 8:                                           # the ferry terminal and a ship
        bot(house(32, "blue", 8, 8), 0, 24)
        box(0, 24, 31, 47, (82, 106, 213))
        for x, y in ((2, 27), (20, 30), (26, 44), (5, 45)):
            box(x, y, x + 3, y, SKY)
        box(5, 37, 27, 42, WHT), box(4, 36, 28, 37, SKY), box(7, 43, 25, 44, (248, 208, 48)), box(5, 41, 27, 42, STL)
        box(9, 31, 23, 36, WHT), box(9, 34, 23, 35, INK), box(9, 31, 23, 31, STL), box(14, 27, 18, 31, YEL), box(14, 27, 18, 28, OCH)
    elif n == 9:                                           # a house on stilts among the mangroves
        box(0, 30, 31, 47, (82, 106, 213))
        for x, y in ((3, 44), (14, 46), (25, 43)):
            box(x, y, x + 3, y, SKY)
        bot(WILLOW, 0, 24), bot(WILLOW, 16, 26), bot(house(16, "brown", 8, 8), 8, 8)
        for x in (9, 14, 20):
            box(x, 40, x + 1, 44, OCH)
    elif n == 10:                                          # boxes under a gantry
        for k, (x, y, c) in enumerate(((1, 40, "red"), (17, 40, "blue"), (1, 32, "blue"), (17, 32, "red"), (9, 24, "red"))):
            lt, md, dk, ol = ROOF[c]
            box(x, y, x + 13, y + 7, md), box(x, y, x + 13, y + 1, lt), box(x, y + 7, x + 13, y + 7, ol)
            for j in range(x + 2, x + 13, 3):
                box(j, y + 3, j, y + 6, dk)
        for x in (0, 29):
            box(x, 10, x + 2, 47, YEL), box(x + 2, 10, x + 2, 47, OCH), box(x, 47, x + 2, 47, INK)
        box(0, 8, 31, 12, YEL), box(0, 12, 31, 13, OCH), box(0, 8, 31, 8, WHT), box(14, 13, 17, 16, INK), box(15, 17, 15, 23, INK)
    elif n == 11:                                          # Pokétopia's big wheel over the glass dome
        for a in range(0, 360, 2):
            x, y = 16 + 14 * math.cos(math.radians(a)), 15 + 14 * math.sin(math.radians(a))
            im.putpixel((int(x), int(y)), a4(STL))
            if a % 45 == 0:
                d.line((16, 15, x, y), fill=a4(SKY))
        for a in range(0, 360, 45):
            x, y = 16 + 13.4 * math.cos(math.radians(a + 22)), 15 + 13.4 * math.sin(math.radians(a + 22))
            box(int(x) - 1, int(y) - 1, int(x) + 1, int(y) + 1, YEL), box(int(x) - 1, int(y) + 1, int(x) + 1, int(y) + 1, OCH)
        d.line((16, 15, 10, 36), fill=a4(STL)), d.line((16, 15, 22, 36), fill=a4(STL)), box(15, 14, 17, 16, WHT)
        bot(house(32, "blue", 8, 8, flat=True), 0)
    elif n == 3:                                           # Senoko's substation: transformers under a bus bar
        for x in (2, 13, 24):
            box(x, 30, x + 6, 45, STL), box(x, 30, x + 6, 33, WHT), box(x + 6, 31, x + 6, 45, INK), box(x, 45, x + 6, 46, INK), box(x + 1, 36, x + 5, 36, INK), box(x + 1, 39, x + 5, 39, INK)
            box(x + 1, 25, x + 2, 29, OCH), box(x + 4, 25, x + 5, 29, OCH), box(x + 1, 24, x + 2, 24, WHT), box(x + 4, 24, x + 5, 24, WHT)
            box(x + 2, 41, x + 4, 43, YEL)
        for x in (0, 30):
            box(x, 14, x + 1, 47, STL), box(x + 1, 14, x + 1, 47, INK)
        box(0, 14, 31, 15, STL), box(0, 16, 31, 16, INK)
        for x in (4, 10, 15, 21, 26):
            box(x, 17, x, 23, INK)
    return im


def cabinet(on):
    """a district's switch. The bulb on it is lit while the place it feeds has power"""
    im = rows("""................ ...kkkkkkkkkk... ..kwwwwwwwwwwk.. ..kwppppppppsk.. ..kppppppppssk.. ..kkkkkkkkkkkk.. ..kpkkkkkkkksk.. ..kpkoooookksk..
                 ..kpkobbookksk.. ..kpkobbookksk.. ..kpkoooookksk.. ..kpkkkkkkkksk.. ..kpppppppsssk.. ..kpiipiipsssk.. ..kkkkkkkkkkkk.. ...kkkkkkkkkk...""",
              {"k": INK, "w": WHT, "p": PAL, "s": STL, "i": INK, "o": YEL if on else (41, 65, 139), "b": WHT if on else (41, 65, 139)})
    return im


def mountain(w, h, snow=False):
    """a peak lit from the left: creases run down from the summit, the ridge wanders, the foot is green"""
    im = new(w, h)
    rnd = random.Random(w * 7 + h + snow)
    j, wob = 0, []
    for y in range(h):
        j = max(-3, min(3, j + rnd.choice((-1, 0, 0, 1))))
        wob.append(j)
    for y in range(h):
        t = y / (h - 1)
        half = 2.5 + (w / 2 - 2.5) * (t ** 1.15 * .55 + t * .45)
        for x in range(w):
            k = (x - w * .46 + .5) / (half * (.92 if x < w * .46 else 1.08))
            if abs(k) > 1:
                continue
            r = (x - w * .46 - wob[y] * min(1, t * 2)) / half
            if r < 0:                                      # the lit face, with two creases
                c = (222, 180, 164) if r < -.12 else (238, 213, 205)
                if -.46 < r < -.36 and t > .3 or -.78 < r < -.7 and t > .55:
                    c = (189, 148, 139)
            else:
                c = (156, 115, 115) if r < .34 or .5 < r < .66 and t > .4 else (131, 90, 90)
            if snow and t < .3 + .10 * (int(abs(r) * 7 + wob[y]) % 2):
                c = WHT if r < 0 else (189, 189, 189)
            if t > .78 and (int((r + 2) * half) // 3 + y) % 3 and y > h - 5 - (int((r + 2) * half) // 4 % 3):
                c = GD
            if abs(k) > 1 - 1.3 / half:
                c = (189, 148, 139) if k < 0 else (98, 65, 82)
            im.putpixel((x, y), a4(c))
    return im


PLANK = new(16, 16)
for _y in range(16):
    for _x in range(16):
        PLANK.putpixel((_x, _y), a4((106, 90, 90) if _x in (0, 15) else (164, 98, 90) if _y % 4 == 3 else (222, 148, 115)))


# ------------------------------------------------------------------ the floor plan
class Tosa:
    def __init__(self):
        self.plaza = {(x0 + i, y0 + j): n for n, (x0, y0) in AT.items() for i in range(PW) for j in range(PH)}
        self.solid, self.road, self.gates, self.cab, self.wheel = set(), {}, {}, {}, {}
        self.sup, self.rooms, self.head, self.way = self.load()
        for n, (x0, y0) in AT.items():
            for i in range(1, 5):                          # back rows: switch, landmark, switch, with a lamp or scenery behind
                self.solid.add((x0 + i, y0)), self.solid.add((x0 + i, y0 + 1))
            spots = [(x0 + (3 if self.rooms[n]["tur"] else 1), y0 + 1), (x0 + 4, y0 + 1)]   # a turbine needs the cells beside it clear
            for k, m in enumerate(self.rooms[n]["br"]):
                self.cab[spots[k]] = (n, m)
            if self.rooms[n]["tur"]:
                self.wheel[n] = spots[1]
        for a, b, cells, g, way in ROADS:
            i = cells.index(g)
            for k, c in enumerate(cells):
                self.road[c] = a if k < i else b if k > i else None
            self.gates[g] = (a, b, way)
        self.street = {}
        for n, (x0, y0) in AT.items():
            self.street.update({(x0 + i, y0 + 2): n for i in range(PW)})
        for a, b, cells, g, way in ROADS:
            for end, n in ((cells[0], a), (cells[-1], b)):
                x0, y0 = AT[n]
                q = [(end[0] + i, end[1] + j) for i, j in ((0, -1), (1, 0), (0, 1), (-1, 0)) if self.plaza.get((end[0] + i, end[1] + j)) == n]
                x, y = min(q, key=lambda c: abs(c[1] - y0 - 2))
                while y != y0 + 2:
                    self.street[x, y] = n
                    y += 1 if y < y0 + 2 else -1
        self.deck = {(x, y) for x in range(DESK[0], DESK[2] + 1) for y in range(DESK[1], DESK[3] + 1)}
        self.walk = (set(self.plaza) - self.solid) | set(self.road) | set(PIER) | self.deck
        self.npc = {(AT[n][0] + i, AT[n][1] + j) for n, _, i, j, _ in TRAINERS}
        self.mo = (AT[MO[0]][0] + MO[1], AT[MO[0]][1] + MO[2])
        self.land()

    @staticmethod
    def load():
        f, rooms, sup = os.path.join(HERE, "layouts", "C_tosa.txt"), {}, 0
        for l in open(f):
            m = re.match(r"supply (\d+)", l)
            sup = int(m[1]) if m else sup
            m = re.match(r"room (\d+) (\d+) (\d+) (\d+) :([ \d]*)", l)
            if m:
                rooms[int(m[1])] = dict(mw=int(m[2]), door=int(m[3]), tur=int(m[4]), br=[int(v) for v in m[5].split()])
        out = subprocess.run([GRID, "solve", f], capture_output=True, text=True).stdout.split("\n")
        head = dict(zip(out[0].split()[1::2], map(int, out[0].split()[2::2])))
        way = []
        for l in out:
            m = re.match(r"# (.+?)  \[(\d+) MW:(.*)\]", l)
            if m:
                way.append((m[1], int(m[2]), [i for i, n in enumerate(NAME) if " " + n in m[3]]))
        return sup, rooms, head, way

    def land(self):
        """land or sea for every 8x8 tile: the region map's coast, pushed out where a plaza needs the room"""
        src = Image.open(os.path.join(HERE, "..", "orchid_ui", "ref", "tosa_terrain.png")).convert("RGB").rotate(180)
        sea = {(160, 176, 248), (152, 208, 248)}
        self.tl = {}
        near = {(x + i, y + j) for (x, y) in self.plaza for i in (-1, 0, 1) for j in (-1, 0, 1)}
        for ty in range(2 * H):
            for tx in range(2 * W):
                x, y = tx / 2, ty / 2
                rx, ry = 7 + (x - 6) / 1.9, 4 + (y - 9) / 2.2
                px, py = int(8 + 8 * rx + 4), int(16 + 8 * ry + 4)
                inside = 0 <= px < 240 and 0 <= py < 160
                v = src.getpixel((min(239, max(0, px)), min(159, max(0, py)))) not in sea
                c = (tx // 2, ty // 2)
                if c in near or c in self.plaza:
                    v = True
                if c[0] < 1 or c[0] > W - 2 or ty > 2 * 34 or ty < 6:
                    v = False if ty >= 6 else True
                self.tl[tx, ty] = v
        for _ in range(3):                                 # no one-tile spits, gaps or corners touching
            for (tx, ty), v in list(self.tl.items()):
                n = [self.tl.get((tx + i, ty + j), v) for i, j in ((0, -1), (1, 0), (0, 1), (-1, 0))]
                if (tx // 2, ty // 2) not in self.plaza and sum(q != v for q in n) >= 3 or (v is False and ((not (n[0] or n[2]) and False) or (n[0] and n[2]) or (n[1] and n[3]))):
                    self.tl[tx, ty] = not v
        self.owner = {}
        mine = {(x + i, y - j): n for n, (x, y) in self.wheel.items() for i in (-1, 0, 1) for j in range(5)}
        seeds = {**self.plaza, **{c: d for c, d in self.road.items() if d is not None}}
        for y in range(H):
            for x in range(W):
                if (x, y) in self.road and self.road[x, y] is None:
                    self.owner[x, y] = None
                elif any(self.tl[2 * x + i, 2 * y + j] for i in (0, 1) for j in (0, 1)) or (x, y) in self.road:
                    self.owner[x, y] = seeds.get((x, y)) if (x, y) in seeds else mine[x, y] if (x, y) in mine else min(seeds.items(), key=lambda q: ((q[0][0] - x) ** 2 + (q[0][1] - y) ** 2 * 1.2, q[1]))[1]
                else:
                    self.owner[x, y] = None

    # -------------------------------------------------------------- the check: cells, gates and trainers against the solver's graph
    def reach(self, start, lit, block):
        seen, todo = {start: 0}, [start]
        for c in todo:
            for i, j in ((0, -1), (1, 0), (0, 1), (-1, 0)):
                q = (c[0] + i, c[1] + j)
                if q in seen or q not in self.walk or q in block:
                    continue
                g = self.gates.get(q)
                if g and not (g[0] in lit and g[1] in lit):
                    continue
                d = self.plaza.get(q, self.road.get(q))
                if d is not None and d not in lit and not g:
                    continue
                seen[q] = seen[c] + 1
                todo.append(q)
        return seen

    def check(self):
        bad = []
        block = self.npc | {self.mo}
        for n, r in self.rooms.items():
            want = {m for m in range(12) if r["door"] >> m & 1}
            have = {b if a == n else a for a, b, _ in self.gates.values() if n in (a, b)}
            if want != have:
                bad.append("doors of %s: %s, solver %s" % (NAME[n], have, want))
            x0, y0 = AT[n]
            here = self.reach((x0, y0 + 2), {n}, block)
            for (x, y), (d, m) in self.cab.items():
                if d == n and (x, y + 1) not in here:
                    bad.append("switch in %s out of reach" % NAME[n])
            if n in self.wheel and (self.wheel[n][0], self.wheel[n][1] + 1) not in here:
                bad.append("turbine in %s out of reach" % NAME[n])
            for m in want:                                  # both lit, nothing else: you can walk there, and back
                if (AT[m][0], AT[m][1] + 2) not in self.reach((x0, y0 + 2), {n, m}, block):
                    bad.append("no way %s to %s" % (NAME[n], NAME[m]))
            alone = {self.plaza.get(c, self.road.get(c)) for c in here} - {None}
            if alone != {n}:
                bad.append("%s alone reaches %s" % (NAME[n], alone))
        if (AT[8][0], AT[8][1] + 2) not in self.reach((5, 37), {8}, block):
            bad.append("no way in from the entrance")
        return bad

    def steps(self):
        """walk the solver's way cell by cell: [(what, mw, lit, cells walked to get there)] and the total"""
        pos, room, out, lit, total = (5, 37), 8, [], {8}, 0
        block = self.npc | {self.mo}

        def to(goal):
            nonlocal pos, total
            d = self.reach(goal, lit, block)
            path = [pos]
            while path[-1] != goal:
                x, y = path[-1]
                path.append(min(((x + i, y + j) for i, j in ((0, -1), (1, 0), (0, 1), (-1, 0)) if (x + i, y + j) in d), key=lambda c: d[c]))
            pos, total = goal, total + len(path) - 1
            return path
        for what, mw, l in self.way:
            if what.startswith("at "):
                room = NAME.index(what[3:])
                continue
            if what.startswith("turbine"):
                c = self.wheel[room]
            else:
                m = NAME.index(re.sub(r"^(light|cut) | from .*", "", what))
                c = [k for k, v in self.cab.items() if v == (room, m)][0]
            p = to((c[0], c[1] + 1))
            lit = set(l)
            out.append((what, mw, set(l), p))
        out.append(("walk to Mo", self.way[-1][1], set(lit), to((self.mo[0], self.mo[1] + 1))))
        return out, total

    # -------------------------------------------------------------- the picture
    def scenery(self):
        """ground, under and over for the region with every light on, without gates, cabinets or turbines"""
        if hasattr(self, "_sc"):
            return self._sc
        grass, sea = meta("port", 1), meta("port", 368)
        g, u, o = Image.new("RGBA", (W * T, H * T)), new(W * T, H * T), new(W * T, H * T)
        for y in range(H):
            for x in range(W):
                g.paste(sea, (x * T, y * T))
        p = g.load()
        for (tx, ty), v in self.tl.items():                # grass, with a strip of sand at the water and foam off it
            if not v:
                continue
            for j in range(8):
                for i in range(8):
                    X, Y = tx * 8 + i, ty * 8 + j
                    n = [self.tl.get((tx + a, ty + b), True) for a, b in ((0, -1), (1, 0), (0, 1), (-1, 0))]
                    m = [self.tl.get((tx + a, ty + b), True) for a, b in ((1, -1), (1, 1), (-1, 1), (-1, -1))]
                    dist = min([9] + [k for k, q in ((j, n[0]), (7 - i, n[1]), (7 - j, n[2]), (i, n[3])) if not q] +
                               [max(a, b) for (a, b), q in (((7 - i, j), m[0]), ((7 - i, 7 - j), m[1]), ((i, 7 - j), m[2]), ((i, j), m[3])) if not q])
                    for (a, b), (q, r) in (((i, j), (n[0], n[3])), ((7 - i, j), (n[0], n[1])), ((7 - i, 7 - j), (n[2], n[1])), ((i, 7 - j), (n[2], n[3]))):
                        if not q and not r and a + b < 3:
                            dist = -1
                    if dist == -1:
                        continue
                    p[X, Y] = a4((222, 148, 115) if dist == 0 else SAND if dist < 4 else GD if dist == 4 else grass.getpixel((X % 16, Y % 16))[:3])
        busy = set(self.plaza) | set(self.road) | set(PIER)
        # mountains first: where they stand is full
        rock = set()
        for x, y, w, h, snow in ((18, 3, 4, 3, 1), (15, 5, 4, 3, 0), (22, 4, 3, 2, 0), (15, 11, 4, 3, 0), (26, 6, 4, 3, 0), (33, 4, 4, 3, 0), (37, 5, 3, 2, 0), (33, 13, 3, 2, 0), (23, 13, 3, 2, 0)):
            cells = {(x + i, y + j) for i in range(w) for j in range(h)}
            if cells & busy:
                raise SystemExit("a mountain stands on a road at %s" % (sorted(cells & busy),))
            rock |= cells
            paste(u, mountain(w * T, h * T, snow), x * T, y * T)
        self.rock = rock
        full = lambda x, y: all(self.tl.get((2 * x + i, 2 * y + j)) for i in (0, 1) for j in (0, 1))
        edge = lambda x, y: any((x + i, y + j) in busy for i in (-1, 0, 1) for j in (-1, 0, 1))
        rnd = random.Random(5)
        tall = {(x + i, y - j) for x, y in list(self.wheel.values()) + FARM for i in (-1, 0, 1) for j in range(5)}
        tall |= {(x + i, y - 1) for x, y in AT.values() for i in (1, 2, 3)} | {(x, y - 1) for x, y in self.gates}
        wood = {(x, y) for y in range(3, 34) for x in range(1, W - 1) if not ((x, y) in busy or (x, y) in rock or (x, y) in tall or not full(x, y))}
        deep = {c for c in wood if not edge(*c) and (c[0] * 7 + c[1] * 5) % 11}
        for x, y in sorted(wood, key=lambda c: (c[1], c[0])):  # woods: pines two to a cell in two rows; a pair of round trees by the roads
            if (x, y) in deep:
                for i in (0, 8):
                    paste(u, PINE, x * T + i, y * T)
                for i in (-4, 4, 12):
                    if 0 <= i < 8 or (x + (1 if i > 0 else -1), y) in deep:
                        k = PINE.crop((max(0, -i), 0, min(8, 16 - i), PINE.height))
                        paste(u, k, x * T + max(0, i), y * T + 7)
            elif edge(x, y) and (x + y) % 2 == 0:
                paste(u, BUSH, x * T, y * T + 7), paste(u, BUSH, x * T + 8, y * T + 7)
        for (x, y), n in self.plaza.items():               # paving
            i, j = x - AT[n][0], y - AT[n][1]
            for b in range(T):
                for a in range(T):
                    joint = b % 8 == 7 or (a + (b // 8) * 4) % 8 == 7
                    c = MIS if joint else PAL
                    if (i == 0 and a == 0) or (j == 0 and b == 0):
                        c = WHT
                    if (i == PW - 1 and a == 15) or (j == PH - 1 and b == 15):
                        c = GRE
                    p[x * T + a, y * T + b] = a4(c)
            u.paste((0, 0, 0, 0), (x * T, y * T, x * T + T, y * T + T))
        for n, (x0, y0) in AT.items():
            im = landmark(n)
            X, Y = (x0 + (1 if n in self.wheel else 2)) * T, (y0 + 2) * T - 48
            low = im.crop((0, 16, 32, 48))
            paste(u, low, X, Y + 16), paste(o, im.crop((0, 0, 32, 16)), X, Y)
            for c in ((x0 + 1, y0 + 1), (x0 + 4, y0 + 1)):
                if c not in self.cab and n not in self.wheel:
                    paste(u, BUSH, c[0] * T + 4, c[1] * T + 5)
            for c in ((x0 + 1, y0), (x0 + 4, y0)):
                if n not in self.wheel:
                    paste(u, LAMP, c[0] * T + 4, c[1] * T + 3)
        self._sc = g, u, o
        return self._sc

    def roadtile(self, c, live, dark):
        """asphalt with the power line down its middle: yellow when there is power in it"""
        x, y = c
        asph, kerb, edge, line = (DASPH, DKERB, DASPH, DLINE) if dark else (ASPH, KERB, EDGE, LINE if live else OFF)
        im = Image.new("RGBA", (T, T), a4(asph))
        p = im.load()
        con = [q for q, (i, j) in enumerate(((0, -1), (1, 0), (0, 1), (-1, 0))) if (x + i, y + j) in self.joined(c)]
        for k in range(T):
            for q, (a, b) in enumerate(((k, 0), (15, k), (k, 15), (0, k))):
                if q not in con:
                    p[a, b] = a4(kerb if q in (0, 3) else edge)
        for q in con:
            for k in range(0, 9):
                for w in (7, 8):
                    a, b = {0: (w, k), 1: (15 - k, w), 2: (w, 15 - k), 3: (k, w)}[q]
                    p[a, b] = a4(line)
        return im

    def joined(self, c):
        """the cells this road cell runs on to: its neighbours along its own road, and the plaza at its end"""
        if not hasattr(self, "_join"):
            j = {}
            for a, b, cells, g, way in ROADS:
                for p, q in zip(cells, cells[1:]):
                    j.setdefault(p, set()).add(q), j.setdefault(q, set()).add(p)
                for end, n in ((cells[0], a), (cells[-1], b)):
                    j.setdefault(end, set())
                    for d in ((0, -1), (1, 0), (0, 1), (-1, 0)):
                        q = (end[0] + d[0], end[1] + d[1])
                        if self.street.get(q) == n and not any(z in self.plaza for z in j[end]):
                            j[end].add(q), j.setdefault(q, set()).add(end)
            for s, n in self.street.items():
                for d in ((1, 0), (0, 1)):
                    q = (s[0] + d[0], s[1] + d[1])
                    if self.street.get(q) == n and (d == (1, 0)) == (s[1] == AT[n][1] + 2 and q[1] == s[1]):
                        j.setdefault(s, set()).add(q), j.setdefault(q, set()).add(s)
            self._join = j
        return self._join[c]

    def lights(self):
        """(lit, dark) copies of the three layers, every tile on one palette"""
        if hasattr(self, "_li"):
            return self._li
        lit, dark = [], []
        self.moved = []
        for lay in self.scenery():
            a, b = lay.copy(), lay.copy()
            for y in range(0, lay.height, 8):
                for x in range(0, lay.width, 8):
                    t = lay.crop((x, y, x + 8, y + 8))
                    if t.getextrema()[3][1]:
                        i, t, e = fit(t, DISTRICT)
                        self.moved.append(e)
                        wet = len(lit) == 0 and not self.tl[x // 8, y // 8] and (x // T, y // T) not in self.plaza
                        a.paste(t, (x, y)), b.paste(t if wet else dimmed(t), (x, y))
            lit.append(a), dark.append(b)
        self._li = lit, dark
        return self._li

    def hall(self):
        """the control hall round the model: Gym 7's office walls and floor"""
        if not hasattr(self, "_hall"):
            f = ck.Floor(W, H, [(1, 3, W - 2, 33), (DESK[0], 34, DESK[2], DESK[3])])
            im = Image.new("RGB", (W * T, H * T))
            for y in range(H):
                for x in range(W):
                    ck.TOWER.render_meta(im, f.m[y][x], x * T, y * T)
                    ck.skin(im, x, y, f.faces.get((x, y), 0), "cream")
            im = im.convert("RGBA")
            for x in (4, 12, 20, 28, 36, 44):              # the grid board's screens along the back wall
                a = piece("tower", "wall screen")
                im.paste(a, (x * T, T), a)
            p = im.load()                                  # the carpet in the blues of the wall's palette, to save one
            tone = {}
            for y in range(DESK[1] * T, DESK[3] * T):
                for x in range((DESK[0] + 1) * T, DESK[2] * T):
                    tone[p[x, y][:3]] = None
            for k, c in enumerate(sorted(tone, key=sum)):
                tone[c] = ((48, 64, 80), (56, 80, 112), (96, 96, 120))[min(2, k * 3 // len(tone))]
            for y in range(34 * T, H * T):
                for x in range(DESK[0] * T, DESK[2] * T + T):
                    if p[x, y][:3] in tone:
                        p[x, y] = a4(tone[p[x, y][:3]])
            for x in (5, 6):                               # the way out
                d = ImageDraw.Draw(im)
                a, b = x * T, DESK[3] * T
                d.rectangle((a, b + 3, a + 15, b + 15), fill=a4((152, 56, 64))), d.rectangle((a, b + 3, a + 15, b + 3), fill=a4((216, 88, 80)))
                d.polygon([(a + 4, b + 7), (a + 11, b + 7), (a + 8, b + 11), (a + 7, b + 11)], fill=a4((248, 248, 248)))
            self._hall = fitted(im, HALL)
        return self._hall

    def layers(self, lit, online=(), frame=0):
        (lg, lu, lo), (dg, du, do) = self.lights()
        g, u, o = self.hall().copy(), new(W * T, H * T), new(W * T, H * T)
        for y in range(3, 34):
            for x in range(1, W - 1):
                d = self.owner[x, y]
                box = (x * T, y * T, x * T + T, y * T + T)
                off = d is not None and d not in lit
                for a, b, c in ((g, lg, dg), (u, lu, du), (o, lo, do)):
                    a.paste((c if off else b).crop(box), box[:2])
        for c, d in self.road.items():
            if d is None:
                a, b, way = self.gates[c]
                g.paste(self.roadtile(c, a in lit and b in lit, False), (c[0] * T, c[1] * T))
                u.paste((0, 0, 0, 0), (c[0] * T, c[1] * T, c[0] * T + T, c[1] * T + T))
            else:
                g.paste(self.roadtile(c, d in lit, d not in lit), (c[0] * T, c[1] * T))
        for c, n in self.street.items():
            g.paste(self.roadtile(c, n in lit, n not in lit), (c[0] * T, c[1] * T))
        for x, y in PIER:                                  # a jetty of the port's own planks
            g.paste(PLANK, (x * T, y * T))
        for c, (a, b, way) in self.gates.items():
            ok = a in lit and b in lit
            k = new(T, 32)
            paste(k, gate("green" if ok else "red", ok, way), 0, 10)
            k = fitted(k, HALL)
            u.paste((0, 0, 0, 0), (c[0] * T, c[1] * T - T, c[0] * T + T, c[1] * T + T))
            paste(u, k, c[0] * T, c[1] * T - T)
        for c, (n, m) in self.cab.items():
            a = fitted(cabinet(m in lit and n in lit))
            u.paste((0, 0, 0, 0), (c[0] * T, c[1] * T, c[0] * T + T, c[1] * T + T))
            paste(u, a if n in lit else dimpic(a), c[0] * T, c[1] * T)
        for n, (x, y) in self.wheel.items():
            a = fitted(t2.draw("small", frame % 4 if n in online else 0))
            a = a if n in lit else dimpic(a)
            paste(o, a.crop((0, 0, 48, 64)), (x - 1) * T, (y - 4) * T), paste(u, a.crop((16, 64, 32, 80)), x * T, y * T)
        for k, (x, y) in enumerate(FARM):
            a = fitted(t2.draw("small", frame % 4, True))
            paste(o, a.crop((0, 0, 48, 64)), (x - 1) * T, (y - 4) * T), paste(u, a.crop((0, 64, 48, 80)), (x - 1) * T, y * T)
        return g, u, o

    def draw(self, lit, online=(), frame=0, player=None, facing="up", people=True):
        g, u, o = self.layers(lit, online, frame)
        g.alpha_composite(u)
        who = [(AT[n][0] + i, AT[n][1] + j, person(s, d)) for n, s, i, j, d in TRAINERS if n in lit] if people else []
        if people and 3 in lit:
            who.append((*self.mo, person("mo", MO[3])))
        if people:
            who.append((DESK[0] + 4, DESK[1] + 1, person("gym_guy", "right")))
        if player:
            who.append((*player, person("brendan/walking", facing)))
        for x, y, a in sorted(who, key=lambda q: q[1]):
            g.paste(a, (x * T + 8 - a.width // 2, y * T + T - a.height - 2), a)
        g.alpha_composite(o)
        return g


def dimpic(a):
    return on_tiles(a, dimmed)


def fitted(a, pals=None):
    return on_tiles(a, lambda t: fit(t, pals or DISTRICT)[1])


def on_tiles(a, f):
    out = a.copy()
    for y in range(0, a.height, 8):
        for x in range(0, a.width, 8):
            t = a.crop((x, y, x + 8, y + 8))
            if t.getextrema()[3][1]:
                out.paste(f(t), (x, y))
    return out


if __name__ == "__main__":
    t = Tosa()
    print("faults:", t.check() or "none")
    s, n = t.steps()
    print(len(s) - 1, "switches,", n, "steps")
