"""Casino pieces for the back rooms in Juran City (docs/orchid/pinestamp_tycoon.md, phase T2). They extend Mauville's Game Corner:
its own pieces and palettes 6 to 9 are kept as they are, and the new ones use those and three palettes of their own (10 to 12).
Each piece is drawn in one palette, on nothing, so it can stand on either carpet. mockups.py lays them out."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "..", "tile_depth"))
from depth import chamfer, extrude, oval, ring, slab  # noqa: E402

K = (82, 82, 106)                           # the outline Mauville's pieces have
GD, GM, GL = (172, 115, 32), (230, 180, 57), (255, 238, 139)
TABLE = dict(K=K, s=(205, 205, 197), W=(255, 255, 255), a=(106, 57, 57), b=(156, 90, 57), c=(213, 148, 98), f=(49, 106, 90), F=(74, 156, 115),
             e=(131, 197, 148), g=GD, G=GM, Y=GL, r=(164, 41, 57), R=(230, 74, 74), n=(57, 65, 115))
VELVET = dict(K=K, u=(90, 24, 49), v=(131, 32, 57), V=(180, 49, 74), w=(222, 98, 106), g=GD, G=GM, Y=GL, W=(255, 255, 255), p=(255, 82, 164),
              c=(106, 230, 246), n=(49, 41, 82), N=(82, 74, 139), L=(139, 131, 197), C=(246, 230, 205))
VAULT = dict(K=K, d=(98, 106, 131), m=(148, 156, 172), l=(197, 205, 213), W=(255, 255, 255), a=(106, 65, 57), b=(164, 106, 65), c=(213, 164, 106),
             h=(65, 123, 82), H=(115, 180, 106), j=(189, 222, 156), R=(230, 74, 74), G=GM, Y=GL, n=(49, 49, 74))
MACHINE = dict(K=K, d=(156, 148, 139), l=(205, 189, 197), W=(255, 255, 255), B=(82, 123, 255), H=(156, 255, 90), h=(131, 197, 90), b=(123, 148, 213),
               c=(180, 205, 230), o=(180, 123, 49), O=(222, 156, 74), Y=(255, 189, 90), P=(255, 49, 148))      # Mauville's own palette 8
PALETTES = {8: MACHINE, 10: TABLE, 11: VELVET, 12: VAULT}


class Art:
    """a piece, `w` by `h` blocks. c is its palette: names to colours"""

    def __init__(self, w, h, pal):
        self.w, self.h, self.pal, self.c = w * 16, h * 16, pal, PALETTES[pal]
        self.px = [[None] * self.w for _ in range(self.h)]
        self.shade = set()

    def put(self, x, y, c):
        if 0 <= x < self.w and 0 <= y < self.h:
            self.px[y][x] = self.c.get(c, c) if isinstance(c, str) else c

    def rect(self, x0, y0, x1, y1, c):
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                self.put(x, y, c)

    def box(self, x0, y0, x1, y1, fill, edge="K"):
        self.rect(x0, y0, x1, y1, edge)
        self.rect(x0 + 1, y0 + 1, x1 - 1, y1 - 1, fill)

    def draw(self, x, y, rows):
        """rows of palette names; . is nothing"""
        for j, r in enumerate(rows.split()):
            for i, ch in enumerate(r):
                if ch != ".":
                    self.put(x + i, y + j, ch)

    def solid(self, x, y, mask, h, top, side, lit, dark, lip=None):
        q = self.c
        t = top if callable(top) else [q[i] for i in top]
        extrude(self, x, y, mask, h, t, [q[i] for i in side], q[lit], q[dark], q[lip] if lip else None)

    def ground(self, x0, y0, x1, y1, dx=7, dy=6):
        """the floor it shades: its base moved right and down, as under Mauville's tables"""
        self.shade |= {(x, y) for x in range(x0 + dx, x1 + dx + 1) for y in range(y0 + dy, y1 + dy + 1)}


def cards(a, x, y, face="R"):
    a.draw(x, y, f"WWWs W{face}Ws WWWs WWWs ssss")


def chip(a, x, y, c, d, n=1):
    """a stack of n, seen from above and in front"""
    for k in range(n):
        a.rect(x, y + 1 - k, x + 3, y + 1 - k, d if k % 2 else "W")
    a.rect(x, y + 1 - n, x + 3, y + 2 - n, c)
    a.rect(x + 1, y - n, x + 2, y - n, c)
    a.rect(x + 1, y + 2, x + 2, y + 2, d)


def legs(a, xs, y, h=3):
    for x in xs:
        a.rect(x, y, x + 2, y + h - 1, "a")
        a.rect(x, y, x, y + h - 1, "K")
        a.rect(x + 2, y + h - 1, x + 2, y + h - 1, "K")


# ------------------------------------------------------------------ tables
def blackjack():
    a = Art(3, 2, 10)
    a.ground(4, 12, 43, 25)
    half = {(x, y) for x in range(44) for y in range(21) if ((x - 21.5) / 22) ** 2 + (y / 21) ** 2 <= 1}
    legs(a, (8, 37), 22, 6)
    a.solid(2, 2, half, 5, "c", "bba", "b", "K", "b")
    inner = {(x, y) for x in range(44) for y in range(2, 21) if ((x - 21.5) / 19) ** 2 + (y / 18) ** 2 <= 1}
    for x, y in inner:
        a.put(x + 2, y + 2, "F" if (x, y - 1) in inner else "f")
    a.rect(16, 4, 31, 6, "a")                                   # the dealer's chip rack
    for i, c in enumerate("RGnWRGn"):
        a.rect(17 + 2 * i, 4, 17 + 2 * i, 5, c)
    for x, y in ((8, 8), (15, 12), (28, 12), (35, 8)):
        cards(a, x, y, "K" if x in (15, 35) else "R")
    cards(a, 22, 8)
    chip(a, 22, 17, "R", "r", 2)
    chip(a, 13, 8, "G", "g", 1)
    return a


def poker():
    a = Art(3, 2, 10)
    a.ground(5, 12, 42, 25)
    a.rect(19, 21, 28, 27, "a")
    a.box(15, 25, 32, 29, "b")
    a.solid(1, 2, oval(46, 20), 4, "n", "nnK", "K", "K")
    for x, y in oval(38, 15):
        a.put(5 + x, 4 + y, "F")
    for x, y in ring(oval(38, 15)):
        a.put(5 + x, 4 + y, "G" if y > 7 else "g")
    for x, y in oval(28, 9) - ring(oval(28, 9)):
        pass
    for i, f in enumerate("RKRKR"):
        a.draw(14 + 4 * i, 9, f"WWW W{f}W WWs")
    for x, y in ((9, 8), (9, 13), (35, 8), (35, 13)):
        a.draw(x, y, "RWRW WRWR rrrr")
    chip(a, 21, 15, "R", "r", 2)
    chip(a, 25, 15, "G", "g", 3)
    chip(a, 17, 15, "W", "s", 1)
    return a


def dice():
    """Big and Small: three dice under a glass dome, and lit boxes to bet on"""
    a = Art(3, 2, 10)
    a.ground(3, 10, 44, 26)
    legs(a, (4, 41), 25, 5)
    a.solid(1, 1, slab(46, 21, 2), 5, "c", "bba", "b", "K", "b")
    a.box(4, 4, 43, 19, "r", "a")
    a.rect(5, 12, 14, 18, "n")
    a.rect(33, 12, 42, 18, "R")
    a.draw(7, 13, "..W.. WWWWW ..W.. .W.W. W...W".replace(".", "n"))     # big
    a.draw(35, 13, "..W.. W.W.W W.W.W ..W.. .WW..".replace(".", "R"))    # small
    for i in range(4):
        for j in range(2):
            a.rect(16 + 4 * i, 12 + 4 * j, 18 + 4 * i, 14 + 4 * j, "Y" if (i + j) % 2 else "e")
    for i in range(4):
        a.rect(6 + 2 * i, 6, 6 + 2 * i, 9, "G")
        a.rect(34 + 2 * i, 6, 34 + 2 * i, 9, "G")
    for x, y in oval(16, 9):
        a.put(16 + x, 2 + y, "s")
    for x, y in ring(oval(16, 9)):
        a.put(16 + x, 2 + y, "G" if y > 3 else "W")
    for x, y in ((19, 4), (25, 4), (22, 7)):
        a.draw(x, y, "WWW WRW WWW")
    return a


def wheel():
    """the lucky wheel, on its stand"""
    import math
    a = Art(2, 3, 10)
    a.ground(6, 36, 25, 43)
    a.solid(5, 34, slab(22, 7, 2), 5, "c", "bba", "b", "K", "b")
    a.rect(13, 28, 18, 37, "b")
    a.rect(13, 28, 13, 37, "K")
    a.rect(18, 28, 18, 37, "a")
    r = 15.5
    for y in range(32):
        for x in range(32):
            X, Y = x - 15.5, y - 16.5
            d = math.hypot(X, Y)
            if d > r:
                continue
            seg = int((math.atan2(Y, X) / math.pi * 6 + 12.5) % 12)
            c = "K" if d > 14.6 else ("Y" if X + Y < -4 else "G" if X + Y < 12 else "g") if d > 12.2 else "RWnWFWRWnWFW"[seg]
            if 12.2 < d < 14.6 and int((math.atan2(Y, X) / math.pi * 8 + 16) * 1) % 2 and d > 13:
                c = "W" if X + Y < 0 else "Y"
            if d < 4.4:
                c = "Y" if X + Y < -2 else "G" if d < 3.5 else "g"
            a.put(x, y, c)
    a.draw(13, 0, "KRRRRK .RRRR. ..RR.. ..rr..")
    return a


# ------------------------------------------------------------------ machines
def slot(state="on"):
    """faces the room. on, win (the rigged one) and off"""
    a = Art(1, 2, 8)
    a.ground(1, 22, 14, 27)
    a.solid(1, 3, slab(14, 6, 1), 20, "l", "lld", "K", "K", "W")
    lit = state != "off"
    a.box(2, 2, 13, 8, {"on": "P", "win": "Y", "off": "d"}[state])
    if state == "on":
        a.draw(4, 4, "WW.WW.WW .W..W..W W..W..W.".replace(".", "P"))
    if state == "win":
        a.draw(4, 4, "PP.PP.PP .P..P..P P..P..P.".replace(".", "Y"))
        for x in (3, 6, 9, 12):
            a.put(x, 3, "W")
            a.put(x - 1 if x > 3 else 3, 7, "O")
    a.box(2, 10, 13, 17, "W" if lit else "K")
    if lit:
        for i, (c, d) in enumerate({"on": ("Po", "hB", "YO"), "win": ("PP", "PP", "PP")}[state]):
            a.rect(3 + 4 * i, 11, 5 + 4 * i, 16, "W")
            a.draw(3 + 4 * i, 12, f"{c}{c}{c} .{d}{c} .{c}. .{c}.".replace(".", "W") if state == "win" else f".{c}. {c}{c}{d} {c}{d}{d} .{d}.".replace(".", "W"))
        a.rect(6, 11, 6, 16, "l")
        a.rect(10, 11, 10, 16, "l")
    else:
        a.draw(4, 12, "..d .d. d..".replace(".", "K"))
    a.rect(2, 19, 13, 20, "c" if lit else "d")
    for i, c in enumerate("PHYB"):
        a.rect(3 + 3 * i, 19, 4 + 3 * i, 19, c if lit else "l")
    a.box(4, 22, 11, 26, "K")
    a.rect(5, 25, 10, 25, "Y" if state == "win" else "d")
    if state == "win":
        a.draw(5, 24, "YYOYYY")
    a.rect(15, 11, 15, 17, "d")                                  # its lever
    a.draw(14, 8, "PP PP" if lit else "dd dd")
    return a


def monitors():
    """the wall of cameras"""
    a = Art(3, 2, 8)
    a.box(0, 2, 47, 26, "d")
    a.rect(1, 3, 46, 3, "l")
    for i in range(3):
        for j in range(2):
            x, y = 2 + 15 * i, 4 + 11 * j
            a.box(x, y, x + 13, y + 9, "b" if (i + j) % 3 else "c")
            a.rect(x + 1, y + 6, x + 12, y + 8, "B" if (i + j) % 3 else "b")
            a.rect(x + 2, y + 1, x + 4, y + 1, "W")
    a.rect(6, 8, 7, 11, "K"), a.rect(24, 9, 29, 10, "Y"), a.rect(37, 7, 38, 12, "K"), a.rect(42, 8, 43, 12, "K")
    a.rect(6, 20, 12, 21, "O"), a.rect(22, 19, 23, 23, "K"), a.rect(34, 18, 42, 21, "h")
    for x in (4, 20, 36):
        a.put(x + 9, 25, "P")
    return a


def aquarium():
    a = Art(3, 2, 8)
    a.ground(1, 20, 46, 27)
    a.solid(0, 2, slab(48, 5, 1), 22, "l", "ddd", "K", "K", "W")
    a.box(1, 7, 46, 21, "b")
    a.rect(2, 8, 45, 10, "c")
    for x in range(2, 46):
        a.put(x, 11 if x % 6 < 3 else 10, "W" if x % 6 == 1 else "c")
    a.rect(2, 19, 45, 20, "Y"), a.rect(2, 20, 45, 20, "O")
    for x, h in ((5, 7), (8, 5), (39, 6), (42, 8), (24, 4)):
        for k in range(h):
            a.put(x + (k // 2) % 2, 18 - k, "h" if k % 3 else "H")
            a.put(x + 1 + (k // 2) % 2, 18 - k, "h")
    for x, y, f in ((12, 12, 0), (30, 14, 1)):                   # two long gold ones, for luck
        r = "O.YYYYYY.. OYYYYYYYWK O.OOOOOOY. ....O....."
        a.draw(x, y, " ".join(i[::-1] for i in r.split()) if f else r)
    a.draw(24, 11, "P.PPW PPPPK P.PP.")
    a.draw(33, 11, ".W WP"), a.put(19, 9, "W"), a.put(21, 11, "W")
    a.rect(1, 24, 46, 24, "l")
    return a


# ------------------------------------------------------------------ gold, velvet, light
def rope(to=""):
    """a brass post, and the rope from it: l and r across, u and d away from you and towards you. - and | are rope alone"""
    a = Art(1, 1, 11)
    if to == "-":
        for x in range(16):
            y = 4 + round(3 * (1 - ((x - 7.5) / 8) ** 2))
            a.put(x, y, "w"), a.put(x, y + 1, "V"), a.put(x, y + 2, "v")
        return a
    for y in range(0 if to == "|" or "u" in to else 4, 16 if to == "|" or "d" in to else 4):
        a.draw(7, y, "wv")
    if to == "|":
        return a
    a.ground(6, 10, 9, 13, 3, 2)
    a.draw(5, 11, ".gGGg. gGYGGg .gggg.")
    a.draw(7, 4, "YG YG YG GG Gg Gg GG")
    a.draw(6, 1, ".YG. YYGG gGGg .KK.")
    for d, xs in (("l", range(0, 6)), ("r", range(10, 16))):
        if d in to:
            for x in xs:
                y = 4
                a.put(x, y, "w"), a.put(x, y + 1, "V"), a.put(x, y + 2, "v")
    if "d" in to:
        for y in range(14, 16):
            a.draw(7, y, "wv")
    return a


NEON = {"spade": ("c", "...##... ..####.. .######. ######## ######## ##.##.## ...##... ..####.."),
        "heart": ("p", ".##..##. ######## ######## ######## .######. ..####.. ...##... ........"),
        "club": ("c", "...##... ..####.. ..####.. ##.##.## ######## ##.##.## ...##... ..####.."),
        "diamond": ("p", "...##... ..####.. .######. ######## .######. ..####.. ...##... ........")}


def neon(suit):
    a = Art(1, 1, 11)
    c, rows = NEON[suit]
    a.box(1, 1, 14, 14, "n", "K")
    rows = rows.split()
    for j, r in enumerate(rows):
        for i, ch in enumerate(r):
            if ch == "#":
                edge = not (0 < i < 7 and 0 < j < 7) or "." in (rows[j][i - 1], rows[j][i + 1], rows[j - 1][i], rows[j + 1][i])
                a.put(4 + i, 4 + j, c if edge else "W")
    return a


def jackpot():
    a = Art(4, 1, 11)
    a.box(0, 1, 63, 14, "u", "g")
    a.rect(1, 1, 62, 1, "Y")
    for x in range(3, 62, 4):
        a.put(x, 3, "Y" if x % 8 == 3 else "C"), a.put(x, 12, "C" if x % 8 == 3 else "G")
    font = dict(J="..# ..# ..# #.# .#.", A=".#. #.# ### #.# #.#", C=".## #.. #.. #.. .##", K="#.# #.# ##. #.# #.#", P="##. #.# ##. #.. #..", O=".#. #.# #.# #.# .#.",
                T="### .#. .#. .#. .#.")
    for n, ch in enumerate("JACKPOT"):
        for j, r in enumerate(font[ch].split()):
            for i, q in enumerate(r):
                if q == "#":
                    a.put(8 + 7 * n + 2 * i - i // 2, 5 + j, "Y"), a.put(9 + 7 * n + 2 * i - i // 2, 5 + j, "Y")
                    if j == 4:
                        a.put(8 + 7 * n + 2 * i - i // 2, 10, "g"), a.put(9 + 7 * n + 2 * i - i // 2, 10, "g")
    return a


def curtain():
    """velvet, two blocks wide, tied back over a doorway"""
    a = Art(3, 2, 11)
    a.rect(4, 6, 43, 31, "n")                                    # the dark way through
    a.rect(0, 0, 47, 4, "V"), a.rect(0, 0, 47, 0, "w"), a.rect(0, 5, 47, 5, "v")
    for x in range(48):
        if x % 6 == 5:
            a.rect(x, 1, x, 5, "v")
        d = 1 if x % 6 in (2, 3) else 0
        a.put(x, 6 + d, "G"), a.put(x, 7 + d, "g")
    for side in (0, 1):
        for y in range(8, 32):
            w = 15 - (y - 8) * 9 // 13 if y < 21 else 7 + (y - 21) // 3
            for x in range(w):
                c = "wVVvu"[(x * 5 // w + x) % 5] if x < w - 1 else "u"
                a.put(47 - x if side else x, y, c)
        for x in range(7):
            a.put(47 - x if side else x, 20, "G"), a.put(47 - x if side else x, 21, "g")
    return a


def meowth():
    """the luck of the house: gold, one paw up"""
    a = Art(1, 2, 11)
    a.ground(2, 24, 13, 29, 4, 3)
    a.solid(1, 21, slab(14, 5, 1), 5, "w", "VVv", "v", "u", "w")
    a.rect(4, 28, 11, 29, "g"), a.rect(5, 28, 10, 28, "Y")
    a.draw(1, 3, """
..g........g..
.gYg..YY..gGg.
.gYGg.YG.gGGg.
.gYYGGYGGGGGg.
gYYYYYGGYYGGGg
gYYKYYYYYKYGGg
gYYKYYYYYKYGGg
gYYYYYggYYYGGg
.gYYYKYYKYYGg.
..gYYYKKYYGg.g
...gvVVVVvg.gY
..gYYVYGVGGgYG
..gYYYGGYGGYGg
.gYYWWYYGGGGg.
.gYYWWYYYGGg..
.gYYYYYYYGGg..
.gYYgYYYgGGgG.
.gYYgYYgGGGgGg
..gggggggggggg""")
    return a


# ------------------------------------------------------------------ counters
def cashier():
    a = Art(3, 2, 10)
    a.ground(0, 22, 47, 27)
    a.rect(0, 0, 47, 14, "n")
    for x, c in ((6, "G"), (12, "G"), (33, "F"), (39, "F")):     # what's behind the bars
        a.rect(x, 9, x + 4, 14, c), a.rect(x, 9, x + 4, 9, "Y" if c == "G" else "e")
    a.box(0, 0, 47, 3, "G", "g"), a.rect(1, 1, 46, 1, "Y")
    for x in range(1, 48, 5):
        if not 18 < x < 29:
            a.rect(x, 4, x, 14, "G"), a.rect(x + 1, 4, x + 1, 14, "g")
    a.box(18, 1, 29, 9, "r", "g")
    a.draw(21, 2, "W...W .W.W. WWWWW ..W.. WWWWW ..W..".replace(".", "r"))
    a.solid(0, 14, slab(48, 5, 0), 8, "c", "bbb", "b", "K", "c")
    for x in (3, 18, 33):
        a.box(x, 21, x + 11, 25, "a", "g")
    a.rect(19, 15, 28, 17, "a"), chip(a, 34, 16, "R", "r", 2), chip(a, 39, 16, "G", "g", 3)
    return a


def bar_shelf():
    """bottles on mirrored shelves, against the wall"""
    a = Art(3, 2, 10)
    a.box(0, 1, 47, 30, "n", "a")
    a.rect(0, 1, 47, 3, "b"), a.rect(0, 1, 47, 1, "c"), a.rect(0, 1, 0, 30, "b"), a.rect(47, 1, 47, 30, "a")
    cols = "FRGWFRFGRWGFR"
    for j, y in enumerate((14, 25)):
        a.rect(1, y, 46, y, "c"), a.rect(1, y + 1, 46, y + 1, "b"), a.rect(1, y + 2, 46, y + 2, "a")
        for i in range(11):
            c = cols[(i * (3 + j) + j) % 13]
            lo = dict(F="f", R="r", G="g", W="s", n="K")[c]
            x, tall = 3 + 4 * i, 3 + (i * 5 + j) % 3
            a.rect(x, y - 1 - tall, x, y - 1, c), a.rect(x + 1, y - 1 - tall, x + 2, y - 1, c), a.rect(x + 2, y - tall, x + 2, y - 1, lo)
            a.rect(x + 1, y - 4 - tall, x + 1, y - 2 - tall, lo), a.put(x, y - 1 - tall, None), a.put(x, y - tall, "W" if c != "W" else "s")
            a.put(x, y - 1 - tall, "n")
    return a


def bar():
    a = Art(3, 1, 10)
    a.ground(0, 9, 47, 12)
    a.solid(0, 0, slab(48, 6, 0), 9, "c", "bbb", "c", "K", "c")
    a.rect(0, 0, 47, 0, "b")
    a.rect(0, 7, 47, 7, "G"), a.rect(0, 8, 47, 8, "g")
    for x in range(2, 48, 9):
        a.rect(x, 10, x + 6, 13, "a")
    for x, c in ((8, "R"), (26, "e"), (41, "G")):
        a.draw(x, 0, f"WWW {c}{c}s .W.")
    return a


def stool():
    a = Art(1, 1, 11)
    a.ground(4, 8, 10, 12, 3, 3)
    a.draw(4, 12, ".gGGYYg. gggggggg")
    a.rect(7, 8, 8, 12, "G"), a.rect(8, 8, 8, 12, "g")
    a.solid(2, 2, oval(12, 6), 3, "wV", "Vvv", "v", "u")
    a.rect(3, 7, 12, 7, "v")
    for x, y in ring(oval(12, 6)):
        if y > 3:
            a.put(2 + x, 5 + y, "g")
    return a


# ------------------------------------------------------------------ the stores
def crate(stamp=True):
    a = Art(1, 2, 12)
    a.ground(0, 16, 15, 27)
    a.solid(0, 5, slab(16, 11, 0), 13, "c", "bbb", "b", "K", "c")
    for y in (8, 11):
        a.rect(1, y, 14, y, "b")
    a.box(1, 17, 14, 27, "b", "a")
    for y in (20, 24):
        a.rect(2, y, 13, y, "a")
    a.rect(1, 17, 14, 17, "c")
    if stamp:
        a.box(4, 18, 11, 25, "j", "H")                           # "Grown in Pinestamp", it says
        a.draw(6, 19, ".hh. hhhh .hh. hhhh .hh. .aa.")
    return a


def cage(eyes=True):
    a = Art(2, 2, 12)
    a.ground(1, 20, 30, 27)
    a.solid(0, 4, slab(32, 8, 1), 18, "ml", "nnn", "K", "K", "l")
    a.rect(1, 12, 30, 28, "n")
    for x in range(2, 31, 4):
        a.rect(x, 12, x, 27, "l"), a.rect(x + 1, 12, x + 1, 27, "d")
    a.rect(0, 26, 31, 28, "d"), a.rect(0, 26, 31, 26, "m"), a.rect(0, 29, 31, 29, "K")
    for x in (4, 24) if eyes else ():                            # somebody's in there
        a.rect(x, 18, x + 1, 19, "W"), a.rect(x + 4, 18, x + 5, 19, "W"), a.put(x, 19, "K"), a.put(x + 4, 19, "K")
    if not eyes:                                                 # the door's swung open
        a.rect(10, 12, 21, 25, "n"), a.rect(10, 12, 10, 25, "l"), a.rect(21, 12, 21, 25, "l")
        for x in (22, 25, 28):
            a.rect(x, 13, x, 28, "W"), a.rect(x + 1, 13, x + 1, 28, "m")
        a.rect(22, 12, 29, 13, "l"), a.rect(22, 27, 29, 28, "l")
        return a
    a.box(13, 17, 18, 23, "G"), a.rect(15, 19, 16, 21, "K"), a.rect(14, 18, 17, 18, "Y")
    return a


def vault():
    import math
    a = Art(3, 3, 12)
    a.box(0, 0, 47, 47, "d"), a.rect(1, 1, 46, 2, "m")
    for x in (4, 43):
        for y in range(6, 46, 8):
            a.rect(x - 1, y, x, y + 1, "l"), a.put(x, y + 1, "K")
    for y in range(48):
        for x in range(48):
            X, Y = x - 23.5, y - 24.5
            d = math.hypot(X, Y)
            if d <= 19.6:
                v = X + Y
                c = "K" if d > 18.6 else ("l" if v < -8 else "m" if v < 10 else "d") if d > 15.4 else "K" if d > 14.6 else "W" if v < -15 else "l" if v < -3 else "m" if v < 12 else "d"
                a.put(x, y, c)
    for k in range(8):
        t = k * math.pi / 4
        x, y = 23.5 + 17 * math.cos(t), 24.5 + 17 * math.sin(t)
        a.rect(int(x), int(y), int(x) + 1, int(y) + 1, "K")
    for k in range(3):                                           # the handles
        t = k * math.pi * 2 / 3 - math.pi / 2
        for q in range(0, 19):
            x, y = 23.5 + q / 2 * math.cos(t), 24.5 + q / 2 * math.sin(t)
            a.rect(int(x), int(y), int(x) + 1, int(y) + 1, "G")
        a.rect(int(x) - 1, int(y) - 1, int(x) + 1, int(y) + 1, "Y")
    for x, y in oval(8, 8):
        a.put(20 + x, 21 + y, "Y" if x + y < 6 else "G")
    for x, y in ring(oval(8, 8)):
        a.put(20 + x, 21 + y, "K")
    a.box(37, 8, 44, 13, "n"), a.rect(39, 10, 40, 11, "R"), a.rect(42, 10, 42, 11, "H")
    return a


def safe():
    a = Art(1, 2, 12)
    a.ground(0, 20, 15, 26)
    a.solid(0, 5, slab(16, 7, 1), 16, "l", "mmd", "K", "K", "W")
    a.box(2, 14, 13, 25, "m", "d"), a.rect(3, 15, 12, 15, "l")
    for x, y in oval(6, 6):
        a.put(5 + x, 17 + y, "n" if (x, y) in ring(oval(6, 6)) else "W")
    a.rect(7, 18, 8, 20, "R"), a.rect(12, 18, 12, 21, "Y")
    a.rect(1, 28, 3, 28, "K"), a.rect(12, 28, 14, 28, "K")
    return a


def money():
    """the counting table: notes in bands, gold, and the machine that counts"""
    a = Art(3, 2, 12)
    a.ground(1, 12, 46, 26)
    legs(a, (3, 42), 25, 5)
    a.solid(0, 4, slab(48, 17, 1), 5, "c", "bba", "b", "K", "b")

    def notes(x, y, n):
        for k in range(n):
            a.box(x, y - 2 * k, x + 8, y - 2 * k + 5, "H", "h"), a.rect(x + 1, y - 2 * k + 1, x + 7, y - 2 * k + 1, "j")
            a.rect(x + 4, y - 2 * k, x + 5, y - 2 * k + 5, "W")
    notes(3, 8, 3), notes(13, 8, 2), notes(3, 15, 2), notes(13, 15, 4)
    a.box(25, 2, 35, 13, "l"), a.rect(26, 3, 34, 4, "W"), a.box(27, 5, 33, 8, "n"), a.rect(28, 6, 30, 6, "H"), a.rect(27, 10, 33, 11, "j"), a.rect(27, 12, 33, 12, "m")
    for x, y in ((37, 16), (42, 16), (39, 13)):
        a.draw(x, y, "YYYY. GGGGK KKKKK")
    a.draw(25, 16, ".GG..GG. GYGGGYGG GGGGGGGG .KK..KK.")
    return a


# ------------------------------------------------------------------ the office
def desk():
    a = Art(4, 2, 10)
    a.ground(1, 14, 62, 26)
    a.solid(0, 3, slab(64, 14, 1), 12, "b", "aaa", "b", "K", "c")
    a.rect(2, 5, 61, 5, "c"), a.rect(3, 13, 60, 13, "a")
    for x in (3, 46):
        a.box(x, 19, x + 14, 26, "b", "K"), a.rect(x + 1, 20, x + 13, 20, "c"), a.rect(x + 6, 23, x + 8, 23, "G")
    a.box(20, 19, 43, 26, "b", "K"), a.rect(21, 20, 42, 20, "c")
    for x, y in oval(8, 6):
        a.put(28 + x, 20 + y, "G" if (x, y) not in ring(oval(8, 6)) else "g")
    a.box(22, 6, 41, 12, "f", "f"), a.rect(25, 7, 33, 11, "W"), a.rect(26, 8, 31, 8, "s"), a.rect(26, 10, 32, 10, "s")
    a.draw(35, 8, "RRR")
    a.draw(6, 0, ".FFFF. FeeFFf ffffff ..GG.. ..Gg.. ..Gg.. .GGGg. ")     # a banker's lamp
    a.draw(48, 5, "KKKKKK KnnnnK KKKKKK .K..K. KKKKKK KKKKKK")           # the telephone
    chip(a, 14, 10, "R", "r", 3), chip(a, 57, 10, "G", "g", 2)
    return a


def chair():
    """leather, its back to the wall"""
    a = Art(1, 2, 11)
    a.ground(2, 24, 13, 28, 4, 3)
    a.draw(4, 26, "gGGGGGGg .g.gg.g.")
    a.solid(1, 4, slab(14, 4, 1), 18, "w", "VVv", "v", "u", "w")
    for x, y in ((4, 9), (8, 9), (11, 9), (6, 12), (10, 12)):
        a.put(x, y, "u")
    a.solid(2, 15, slab(12, 5, 1), 5, "wV", "Vvv", "v", "u", "V")
    a.rect(0, 14, 1, 21, "v"), a.rect(0, 13, 1, 14, "G"), a.rect(14, 14, 15, 21, "u"), a.rect(14, 13, 15, 14, "G")
    return a


def plans():
    """the Grand Juran Resort, Pinestamp, framed. The car park is where the allotments are"""
    a = Art(3, 1, 12)
    a.box(0, 0, 47, 15, "G", "a"), a.rect(1, 1, 46, 1, "Y"), a.box(2, 2, 45, 13, "j", "a")
    a.box(5, 4, 16, 11, "W", "d")
    for x in range(7, 16, 3):
        a.rect(x, 5, x + 1, 10, "m"), a.put(x, 6, "W")
    a.rect(19, 4, 43, 11, "m")
    for x in range(20, 43, 3):
        a.rect(x, 5, x, 7, "W"), a.rect(x, 9, x, 11, "W")
    a.rect(17, 3, 18, 12, "c"), a.draw(26, 5, "R.R .R. R.R".replace(".", "m"))
    a.rect(22, 12, 40, 12, "H")
    return a


def portrait():
    a = Art(1, 1, 11)
    a.box(1, 0, 14, 15, "G", "g"), a.rect(2, 1, 13, 1, "Y"), a.box(3, 2, 12, 13, "N", "g")
    a.draw(4, 4, "..nnnn.. .nnnnnn. .nCCCCn. .CKCCKC. ..CCCC.. ..nWWn.. nnnVVnnn nnnVVnnn nnnVVnnn".replace("CCCC..", "CCCC.."))
    return a


def doors():
    """padded, with gold studs"""
    a = Art(2, 2, 11)
    a.rect(0, 0, 31, 31, "g"), a.rect(0, 0, 31, 1, "Y"), a.rect(1, 2, 1, 31, "G"), a.rect(30, 2, 30, 31, "G")
    for s in (0, 1):
        x0 = 3 + 13 * s
        a.box(x0, 3, x0 + 12, 31, "V", "u"), a.rect(x0 + 1, 4, x0 + 11, 4, "w")
        for y in range(5, 31):
            for x in range(x0 + 1, x0 + 12):
                u, v = (x - x0 - 6 + y - 5) % 8, (x - x0 - 6 - y + 5) % 8
                if u == 0 and v == 0:
                    a.put(x, y, "Y")
                elif u == 0 or v == 0:
                    a.put(x, y, "v")
    for x in (13, 17):
        a.rect(x, 16, x + 1, 22, "G"), a.rect(x, 16, x, 17, "Y"), a.rect(x + 1, 22, x + 1, 22, "g")
    return a


# ------------------------------------------------------------------ the stores' own floor and wall
def concrete():
    a = Art(1, 1, 12)
    a.rect(0, 0, 15, 15, "d"), a.rect(0, 15, 15, 15, "K"), a.rect(15, 0, 15, 15, "K")
    a.put(4, 6, "K"), a.put(10, 10, "K")
    return a


def panel(pipe=False):
    """two blocks of wall: steel sheets, and a pipe along some of it"""
    a = Art(1, 2, 12)
    a.rect(0, 0, 15, 4, "K"), a.rect(0, 1, 15, 2, "d"), a.rect(0, 5, 15, 26, "m"), a.rect(0, 5, 15, 5, "l"), a.rect(15, 5, 15, 26, "d")
    a.rect(0, 27, 15, 30, "d"), a.rect(0, 27, 15, 27, "K"), a.rect(0, 31, 15, 31, "K")
    for x, y in ((2, 8), (2, 23), (12, 8), (12, 23)):
        a.put(x, y, "d")
    if pipe:
        a.rect(0, 12, 15, 16, "b"), a.rect(0, 12, 15, 12, "c"), a.rect(0, 16, 15, 16, "a"), a.rect(0, 17, 15, 17, "d"), a.rect(6, 11, 8, 17, "d"), a.rect(6, 11, 6, 16, "l")
    return a


def rug(w=3, h=3):
    """any size: a gold border and a diamond in the middle of each block"""
    a = Art(w, h, 11)
    for y in range(a.h):
        for x in range(a.w):
            e = min(x, y, a.w - 1 - x, a.h - 1 - y)
            c = "g" if e == 0 else "G" if e < 3 else "u" if e == 3 else "v"
            d = abs(x % 16 - 7.5) + abs(y % 16 - 7.5)
            if e > 3:
                c = "G" if d <= 2 else "g" if d <= 3 else "V" if d <= 5 else "v"
            a.px[y][x] = VELVET[c]
    return a


PIECES = dict(blackjack=blackjack, poker=poker, dice=dice, wheel=wheel, slot_on=slot, slot_win=lambda: slot("win"), slot_off=lambda: slot("off"), monitors=monitors,
              aquarium=aquarium, rope=rope, spade=lambda: neon("spade"),
              heart=lambda: neon("heart"), club=lambda: neon("club"), diamond=lambda: neon("diamond"), jackpot=jackpot, curtain=curtain, meowth=meowth, cashier=cashier,
              bar_shelf=bar_shelf, bar=bar, stool=stool, crate=crate, crate_plain=lambda: crate(False), cage=cage, cage_empty=lambda: cage(False), vault=vault, safe=safe, money=money, desk=desk, chair=chair,
              plans=plans, portrait=portrait, doors=doors, rug=rug, concrete=concrete, panel=panel, pipe=lambda: panel(True))
GROUPS = dict(floor="blackjack poker dice wheel slot_on slot_win slot_off rope spade heart club diamond jackpot curtain meowth cashier bar_shelf bar stool doors rug monitors".split())
GROUPS["back"] = [n for n in PIECES if n not in GROUPS["floor"]] + ["meowth", "doors", "rug", "bar_shelf", "stool", "monitors"]
