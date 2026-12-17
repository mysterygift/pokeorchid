"""Desalination Plant, new tiles, FIRST PASS: the shapes, laid out flat. The second pass (perspective, shading, colour) is art_depth.py, with the
same names. Colours come from palettes the game has: Facility's steel (palette 6), Tosa Port's concrete (6) and warehouse greys (10, 12), General's water."""
import math

from PIL import Image

import kit

# Facility's steel
W, P, M, S, D = (255, 255, 255), (213, 222, 246), (164, 172, 222), (98, 98, 123), (65, 74, 106)
G1, G2, G3 = (172, 180, 189), (139, 148, 164), (106, 123, 123)
RED, HOT, YEL, ROSE, PINK = (189, 98, 82), (222, 74, 0), (213, 213, 57), (222, 172, 164), (205, 131, 123)
# General's sea, and the same tiles in a lighter palette: water that has been through the filters
SEA = [(139, 164, 222), (82, 106, 213), (65, 90, 189), (57, 82, 156), (41, 65, 139)]
FRESH = [(222, 230, 238), (115, 189, 246), (98, 172, 238), (98, 164, 222), (82, 139, 197)]
TO_FRESH = dict(zip(SEA, FRESH)) | {(106, 131, 213): (189, 205, 230), (172, 197, 230): (255, 255, 255)}


def new(w=16, h=16, c=None):
    return Image.new("RGBA", (w, h), (c + (255,)) if c else (0, 0, 0, 0))


class Art:
    """what depth.py draws on"""

    def __init__(self, w, h):
        self.w, self.h, self.px = w, h, [[None] * w for _ in range(h)]

    def put(self, x, y, c):
        if 0 <= x < self.w and 0 <= y < self.h:
            self.px[y][x] = c

    def image(self):
        im = new(self.w, self.h)
        p = im.load()
        for y, r in enumerate(self.px):
            for x, c in enumerate(r):
                if c:
                    p[x, y] = tuple(c) + (255,)
        return im


def rect(a, x0, y0, x1, y1, c):
    for y in range(y0, y1 + 1):
        for x in range(x0, x1 + 1):
            a.put(x, y, c)


def water(state):
    """one block of what runs in a channel: None (dry), 'sea' or 'fresh'"""
    if not state:
        a = Art(16, 16)
        rect(a, 0, 0, 15, 15, G3)
        return a.image()
    im = kit.meta("facility", 0x14F).copy()
    return kit.recolour(im, TO_FRESH) if state == "fresh" else im


def over(base, a):
    out = base.copy()
    out.alpha_composite(a.image() if isinstance(a, Art) else a)
    return out


def channel_h(state):
    a = Art(16, 16)
    rect(a, 0, 0, 15, 1, P), rect(a, 0, 2, 15, 2, D), rect(a, 0, 13, 15, 13, D), rect(a, 0, 14, 15, 15, P)
    return over(water(state), a)


def channel_v(state):
    a = Art(16, 16)
    rect(a, 0, 0, 1, 15, P), rect(a, 2, 0, 2, 15, D), rect(a, 13, 0, 13, 15, D), rect(a, 14, 0, 15, 15, P)
    return over(water(state), a)


def steps_h(state):
    """where people cross, going north or south"""
    if state:
        a = Art(16, 16)
        rect(a, 0, 0, 15, 1, YEL), rect(a, 0, 2, 15, 2, D), rect(a, 0, 13, 15, 13, D), rect(a, 0, 14, 15, 15, YEL)
        return over(water(state), a)
    a = Art(16, 16)
    for k in range(4):
        rect(a, 0, k * 4, 15, k * 4 + 2, P), rect(a, 0, k * 4 + 3, 15, k * 4 + 3, S)
    return a.image()


def steps_v(state):
    return steps_h(state).rotate(90)


def basin(pos, a_state, b_state, sides="NESW"):
    """the four-way valve: a round pit with a gate across it. pos 0: gate from NW to SE (joins N-E and S-W); 1: the other way. a_state: water in the half
    with N, b_state: in the half with S"""
    im, a = new(48, 48), Art(48, 48)
    wa, wb = [Image.new("RGBA", (48, 48)) for _ in "ab"]
    for j in range(3):
        for i in range(3):
            wa.paste(water(a_state), (i * 16, j * 16)), wb.paste(water(b_state), (i * 16, j * 16))
    p, pa, pb = im.load(), wa.load(), wb.load()
    for y in range(48):
        for x in range(48):
            r = math.hypot(x - 23.5, y - 23.5)
            t = (x - y) if pos == 0 else (47 - x - y)
            if r <= 23:
                p[x, y] = (P if r > 21 else D) + (255,) if r > 20 else (pa if t > 0 else pb)[x, y]
            if r <= 21 and abs(t) <= 2:
                p[x, y] = (RED if abs(t) < 2 else D) + (255,)
    mouths(im, p, pa, pb, sides)
    return im


def mouths(im, p, pa, pb, sides):
    for k in range(3, 13):
        for d in range(5):
            if "N" in sides:
                p[16 + k, d] = pa[16 + k, d]
            if "S" in sides:
                p[16 + k, 47 - d] = pb[16 + k, 47 - d]
            for side, x in (("W", d), ("E", 47 - d)):
                if side in sides:
                    p[x, 16 + k] = (pa if p[x, 24] == pa[x, 24] else pb)[x, 16 + k]


def wheel(pos=0):
    a = Art(16, 16)
    for y in range(16):
        for x in range(16):
            r = math.hypot(x - 7.5, y - 6.5)
            if 4 < r < 6.5 or r < 1.5 or r < 5 and (x in (7, 8) or y in (6, 7)):
                a.put(x, y, HOT if r < 6 else RED)
    rect(a, 7, 13, 8, 15, S)
    return a.image()


def grille(state):
    """where a channel goes through the wall: 1 x 2"""
    a = Art(16, 32)
    rect(a, 1, 10, 14, 31, D)
    for x in range(3, 14, 3):
        rect(a, x, 12, x, 31, G2)
    return a.image()


def pipe_v():
    a = Art(32, 16)
    rect(a, 10, 0, 21, 15, G1), rect(a, 10, 0, 10, 15, D), rect(a, 21, 0, 21, 15, D)
    return a.image()


def glass(state):
    """a length of pipe against the wall with a window in it, so you can see whether anything is running"""
    a = Art(16, 16)
    c = FRESH if state == "fresh" else SEA if state else [G3] * 5
    rect(a, 0, 4, 15, 12, G1), rect(a, 0, 4, 15, 4, D), rect(a, 0, 12, 15, 12, D), rect(a, 3, 6, 12, 10, c[1])
    return a.image()


def hot(im):
    """the boilers' steel glowing: the same tiles in a palette of their own"""
    return kit.recolour(im, {W: (255, 222, 205), P: (255, 189, 131), M: (238, 148, 115), S: (164, 98, 90), G1: (238, 148, 115), G2: (222, 106, 98), G3: (164, 98, 90)})


# ------------------------------------------------------------------ outdoors
# General's palette 1 (white, greys and reds), Changu Airport's steel (12) and concrete (6), General's scorched earth (3)
K1 = dict(w=(255, 255, 255), p=(222, 230, 238), m=(189, 205, 230), h=(156, 180, 222), g=(131, 131, 139), s=(98, 98, 123), n=(65, 74, 106),
          o=(255, 189, 131), c=(238, 148, 115), r=(222, 106, 98), d=(205, 65, 82))
ST = [(248, 248, 248), (216, 224, 232), (184, 192, 208), (136, 144, 168), (96, 104, 136), (64, 72, 104)]
CON = [(230, 230, 238), (205, 205, 222), (197, 180, 189), (164, 156, 164), (98, 98, 123), (65, 74, 106)]
EARTH = [(222, 180, 164), (189, 148, 139), (156, 115, 115), (131, 90, 90), (98, 65, 82), (65, 49, 65)]
# the boiler house is the harbour shed in a palette of its own: brick
BRICK = {(197, 180, 189): (222, 156, 123), (164, 156, 164): (189, 115, 90), (98, 98, 123): (131, 74, 74), (65, 74, 106): (82, 49, 65), (131, 106, 172): (106, 57, 65),
         (172, 148, 90): (205, 189, 164), (205, 205, 148): (230, 222, 205), (230, 230, 238): (230, 222, 205), (205, 205, 222): (205, 189, 164), (197, 180, 222): (189, 148, 131),
         (222, 213, 238): (230, 222, 205)}


def stack():
    a = Art(32, 96)
    for y in range(96):
        c = K1["d"] if y // 16 % 2 == 0 and y < 64 else K1["w"]
        rect(a, 7, y, 24, y, c)
        a.put(7, y, K1["n"]), a.put(24, y, K1["n"])
    rect(a, 7, 0, 24, 0, K1["n"])
    return a.image()


def pipe(kind):
    """a pipeline over open ground: h, v, or an elbow named by its two open ends"""
    a = Art(16, 16)
    if kind == "h":
        rect(a, 0, 3, 15, 12, ST[2]), rect(a, 0, 2, 15, 2, ST[5]), rect(a, 0, 13, 15, 13, ST[5])
    elif kind == "v":
        rect(a, 3, 0, 12, 15, ST[2]), rect(a, 2, 0, 2, 15, ST[5]), rect(a, 13, 0, 13, 15, ST[5])
    else:
        rect(a, 2, 2, 13, 13, ST[5]), rect(a, 3, 3, 12, 12, ST[2])
        for side in kind:
            rect(a, *{"e": (13, 3, 15, 12), "w": (0, 3, 2, 12), "n": (3, 0, 12, 2), "s": (3, 13, 12, 15)}[side], ST[2])
    return a.image()


def rubble(k):
    """heaps: 0 and 1 are 2 x 2, 2 and 3 are 1 x 1"""
    n = 32 if k < 2 else 16
    a = Art(n, n)
    for i, (x, y) in enumerate(((2, 14), (12, 8), (18, 16), (8, 20), (20, 22), (14, 14)) if n == 32 else ((2, 6), (8, 3), (7, 9))):
        rect(a, x, y, x + 8 - i % 3, y + 6, CON[5]), rect(a, x + 1, y + 1, x + 7 - i % 3, y + 5, CON[1 + (i + k) % 3])
    return a.image()


def fallen():
    a = Art(112, 32)
    for x in range(112):
        rect(a, x, 8, x, 25, K1["d"] if x // 16 % 2 else K1["w"])
        a.put(x, 8, K1["n"]), a.put(x, 25, K1["n"])
    return a.image()


# the big front's two new pieces. Plaque: the tower's palette (airport 12). Furnace window: brick, with its three spare slots
NV, B1, B2, B3, WH, PL, GY = (40, 48, 88), (64, 112, 160), (104, 160, 208), (152, 200, 232), (248, 248, 248), (216, 224, 232), (136, 144, 168)
BK = [(230, 222, 205), (222, 156, 123), (189, 115, 90), (131, 74, 74), (106, 57, 65), (82, 49, 65)]
FIRE = [(248, 208, 88), (238, 130, 40), (205, 74, 24)]


def plaque():
    """the water company's sign over the door, 3 x 1: a drop between two waves"""
    a = Art(48, 16)
    rect(a, 1, 1, 46, 14, B1)
    for x in range(4, 44):
        if not 18 <= x <= 29:
            a.put(x, 8 + (x // 3 % 2), WH)
    rect(a, 21, 5, 26, 11, WH)
    return a.image()


def furnace():
    a = Art(16, 16)
    rect(a, 2, 3, 13, 14, BK[5]), rect(a, 3, 4, 12, 13, FIRE[1])
    for x in (6, 9):
        rect(a, x, 4, x, 13, BK[5])
    return a.image()


# ------------------------------------------------------------------ the boiler hall's set piece
# fire has three slots of its own in the boiler's palette, so lighting it is a palette change: cold, banked (a line of embers), lit
EMBER = {"cold": [(49, 49, 74)] * 3, "banked": [(49, 49, 74), (49, 49, 74), (148, 57, 24)], "lit": [(205, 49, 24), (246, 131, 24), (255, 230, 123)]}


def big_boiler(fire="cold"):
    """one and a half times the hideout's boiler, 6 x 9: a drum lying away from you with its fire door facing you"""
    a, f = Art(96, 144), EMBER[fire]
    rect(a, 2, 40, 93, 135, G1)
    rect(a, 12, 12, 83, 120, D), rect(a, 13, 13, 82, 119, P)
    rect(a, 20, 66, 75, 119, G2)
    rect(a, 30, 84, 65, 110, f[1])
    for x in range(36, 65, 6):
        rect(a, x, 84, x + 1, 110, D)
    return a.image()
