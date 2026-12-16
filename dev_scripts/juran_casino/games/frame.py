"""The look all three games share: the slot machine's own cabinet, counters and bottom bar (graphics/slot_machine), cut out of its screen, with
a play area where the reels were. Plus the pieces: cards, dice, cups, chips, the game's own text box."""
import math
import os
import struct
import sys

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", "..", ".."))
G = os.path.join(ROOT, "graphics")
sys.path[:0] = [os.path.join(ROOT, "dev_scripts", "orchid_ui"), os.path.join(ROOT, "dev_scripts", "juran_city")]
import gamefont  # noqa: E402

K, INK, PALE, WHITE = (0, 0, 0), (57, 57, 49), (230, 230, 230), (255, 255, 255)        # the slot machine's palette
MINT, DEEP, MID, PINE = (131, 213, 172), (49, 123, 74), (90, 172, 106), (0, 65, 24)
AMBER, ORANGE, PEACH, RUST = (255, 164, 41), (255, 98, 57), (255, 197, 156), (172, 57, 0)
LAMP, LAMPD, WINE, GREY = (255, 90, 0), (222, 41, 0), (156, 0, 0), (65, 65, 65)
RED, REDD, BLUE, BLUED = (230, 65, 24), (172, 24, 24), (74, 106, 222), (41, 57, 139)
GOLD, GOLDD, GOLDK = (255, 222, 74), (238, 164, 41), (164, 98, 24)


def screen(name):
    raw, t = open(os.path.join(G, "slot_machine", name + ".bin"), "rb").read(), Image.open(os.path.join(G, "slot_machine", "menu.png"))
    tw, out = t.width // 8, Image.new("RGB", (256, 160))
    for i in range(32 * 20):
        e = struct.unpack_from("<H", raw, i * 2)[0]
        n = e & 0x3FF
        c = t.crop((n % tw * 8, n // tw * 8, n % tw * 8 + 8, n // tw * 8 + 8)).convert("RGB")
        c = c.transpose(Image.FLIP_LEFT_RIGHT) if e & 0x400 else c
        c = c.transpose(Image.FLIP_TOP_BOTTOM) if e & 0x800 else c
        out.paste(c, (i % 32 * 8, i // 32 * 8))
    return out.crop((0, 0, 240, 160))


FONT = {c: r.split() for c, r in {
    "A": ".##. #..# #..# #### #..# #..# #..#", "B": "###. #..# #..# ###. #..# #..# ###.", "C": ".##. #..# #... #... #... #..# .##.", "D": "###. #..# #..# #..# #..# #..# ###.",
    "E": "#### #... #... ###. #... #... ####", "F": "#### #... #... ###. #... #... #...", "G": ".##. #..# #... #.## #..# #..# .##.", "H": "#..# #..# #..# #### #..# #..# #..#",
    "I": "# # # # # # #", "J": "..# ..# ..# ..# ..# #.# .#.", "K": "#..# #..# #.#. ##.. #.#. #..# #..#", "L": "#... #... #... #... #... #... ####", "M": "#...# ##.## #.#.# #.#.# #...# #...# #...#",
    "N": "#..# ##.# ##.# #.## #.## #..# #..#", "O": ".##. #..# #..# #..# #..# #..# .##.", "P": "###. #..# #..# ###. #... #... #...", "Q": ".##. #..# #..# #..# #.## #..# .###",
    "R": "###. #..# #..# ###. #.#. #..# #..#", "S": ".### #... #... .##. ...# ...# ###.", "T": "### .#. .#. .#. .#. .#. .#.", "U": "#..# #..# #..# #..# #..# #..# .##.",
    "V": "#.# #.# #.# #.# #.# #.# .#.", "W": "#...# #...# #...# #.#.# #.#.# ##.## #...#", "X": "#.# #.# #.# .#. #.# #.# #.#", "Y": "#.# #.# #.# .#. .#. .#. .#.", "Z": "#### ...# ..#. .#.. #... #... ####",
    "0": ".##. #..# #..# #..# #..# #..# .##.", "1": ".# ## .# .# .# .# .#", "2": ".##. #..# ...# ..#. .#.. #... ####", "3": ".##. #..# ...# .##. ...# #..# .##.", "4": "..#. .##. #.#. #.#. #### ..#. ..#.",
    "5": "#### #... ###. ...# ...# #..# .##.", "6": ".##. #... #... ###. #..# #..# .##.", "7": "#### ...# ...# ..#. ..#. .#.. .#..", "8": ".##. #..# #..# .##. #..# #..# .##.", "9": ".##. #..# #..# .### ...# ...# .##.",
    " ": ".. .. .. .. .. .. ..", ".": ". . . . . . #", "+": "... ... .#. ### .#. ... ...", "/": "..# ..# .#. .#. .#. #.. #..", "?": ".##. #..# ...# ..#. .#.. .... .#..", "!": "# # # # # . #", "x": "... ... #.# .#. #.# ... ...",
    "<": "..# .## ### ### ### .## ..#", ">": "#.. ##. ### ### ### ##. #..", "-": "... ... ... ### ... ... ...", ":": ". . # . . # .", "'": "# # . . . . .", ",": ".. .. .. .. .. .# #."}.items()}


def width(s):
    return sum(len(FONT[c][0]) + 1 for c in s) - 1


class Screen:
    def __init__(self, play=None, base="menu"):
        self.im = screen(base)
        self.px = self.im.load()
        if play:
            self.rect(0, 12, 175, 143, play)

    def put(self, x, y, c):
        if 0 <= x < 240 and 0 <= y < 160 and c:
            self.px[x, y] = c

    set = put

    def rect(self, x0, y0, x1, y1, c):
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                self.put(x, y, c)

    def box(self, x0, y0, x1, y1, c, edge, r=2):
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                a, b = min(x - x0, x1 - x), min(y - y0, y1 - y)
                if a + b >= r:
                    self.put(x, y, edge if a == 0 or b == 0 or a + b == r else c)

    def cap(self, x, y, s, c=WHITE, edge=K):
        """the cabinet's lettering: capitals with a one-pixel outline"""
        cells, u = [], x
        for ch in s:
            g = FONT[ch]
            cells += [(u + i, y + j) for j, r in enumerate(g) for i, v in enumerate(r) if v == "#"]
            u += len(g[0]) + 1
        if edge:
            for i, j in cells:
                for a in (-1, 0, 1):
                    for b in (-1, 0, 1):
                        self.put(i + a, j + b, edge)
        for i, j in cells:
            self.put(i, j, c)

    def mid(self, cx, y, s, c=WHITE, edge=K):
        self.cap(cx - width(s) // 2, y, s, c, edge)

    def draw(self, x, y, rows, key):
        for j, r in enumerate(rows.split()):
            for i, ch in enumerate(r):
                if ch != ".":
                    self.put(x + i, y + j, key[ch])

    def bar(self, hints):
        """the orange bar: its squares kept, the pills redrawn"""
        self.rect(48, 144, 232, 159, ORANGE)
        x = 238
        for key, what in reversed(hints):
            a, b = width(key) + 10, width(what) + 11
            x -= a + b + 3
            for j, cut in enumerate((4, 2, 1, 1, 0, 0, 0, 1, 1, 2, 4)):             # round ends, as on the slot machine
                self.rect(x + cut, 147 + j, x + a, 147 + j, INK), self.rect(x + a + 1, 147 + j, x + a + b - 1 - cut, 147 + j, RUST if j in (0, 10) else ORANGE)
                self.rect(x + a + b - 1 - cut - (1 if j in (1, 2, 8, 9) else 0), 147 + j, x + a + b - 1 - cut, 147 + j, RUST)
            self.cap(x + 5, 149, key, WHITE, None), self.cap(x + a + 6, 149, what, WHITE, RUST)

    def digits(self, x, n):
        """lit numbers on the cabinet's counters, the slot machine's own digits"""
        for i, ch in enumerate(("%4d" % n)):
            if ch != " ":
                d = Image.open(os.path.join(G, "slot_machine", "numbers", ch + ".png"))
                p = d.getpalette()
                for b in range(d.height):
                    for a in range(d.width):
                        v = d.getpixel((a, b))
                        if v:
                            self.put(x + i * 7 + a, 15 + b, tuple(p[v * 3:v * 3 + 3]))

    def counters(self, credit, right, name="PAYOUT"):
        self.digits(178, credit), self.digits(210, right)  # 7 px apart, as CreateCreditPayoutNumberSprites has them
        if name != "PAYOUT":
            self.rect(210, 9, 237, 13, K)                        # CREDIT's own lettering, 5 px high
            small = {"W": "#.#.# #.#.# #.#.# #.#.# .#.#.", "I": "# # # # #", "N": "#..# ##.# #.## #..# #..#", "P": "###. #..# ###. #... #...", "O": ".##. #..# #..# #..# .##.",
                     "T": "### .#. .#. .#. .#."}
            x = 224 - sum(len(small[c].split()[0]) + 1 for c in name) // 2
            for c in name:
                self.draw(x, 9, small[c], {"#": WHITE})
                x += len(small[c].split()[0]) + 1

    def panel(self):
        """the dark screen on the right, with the cabinet's grey"""
        self.box(177, 32, 238, 135, GREY, K, 2)

    def textbox(self, s, x0=0, y0=112, x1=239, y1=159):
        """the game's own window (text_window/1.png) and font"""
        t = Image.open(os.path.join(G, "text_window", "1.png"))
        p = t.getpalette()
        self.rect(x0 + 8, y0 + 8, x1 - 8, y1 - 8, WHITE)
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                a = x - x0 if x - x0 < 8 else 16 + 7 - (x1 - x) if x1 - x < 8 else 8 + (x - x0) % 8
                b = y - y0 if y - y0 < 8 else 16 + 7 - (y1 - y) if y1 - y < 8 else 8 + (y - y0) % 8
                v = t.getpixel((a, b))
                if not (8 <= a < 16 and 8 <= b < 16) and v:
                    self.put(x, y, tuple(p[v * 3:v * 3 + 3]))
        self.say(x0 + 9, y0 + 9, s)

    def say(self, x, y, s, c=(98, 98, 98), sh=(213, 213, 205)):
        gamefont.draw_text(self, x, y, s, c, sh)

    def paste(self, i, x, y):
        self.im.paste(i, (x, y), i)


# ------------------------------------------------------------------ cards, 24 by 32
SUITS = {"H": (".##.##. ####### ####### ####### .#####. ..###.. ...#...", RED), "D": ("...#... ..###.. .#####. ####### .#####. ..###.. ...#...", RED),
         "S": ("...#... ..###.. .#####. ####### ####### ...#... ..###..", INK), "C": ("..###.. ..###.. .#.#.#. ####### .#.#.#. ...#... ..###..", INK)}
COURT = {"J": "wynaut", "Q": "skitty", "K": "makuhita"}      # the heads off the roulette wheel


def head(name):
    im = Image.open(os.path.join(G, "roulette", name + ".png"))
    p, out = im.getpalette(), Image.new("RGBA", (16, 14))
    for y in range(14):
        for x in range(16):
            v = im.getpixel((x, y))
            if v:
                out.putpixel((x, y), tuple(p[v * 3:v * 3 + 3]) + (255,))
    return out


def card(s, x, y, rank=None, suit=None, w=24):
    """face up, or the back when rank is None; w < 24 is a card part way through its turn"""
    i = Image.new("RGBA", (24, 32))
    px = i.load()
    for b in range(32):
        for a in range(24):
            m, n = min(a, 23 - a), min(b, 31 - b)
            if m + n >= 2:
                e = m == 0 or n == 0 or m + n == 2
                if rank:
                    c = (INK if a == 23 or b == 31 or m + n == 2 and (a > 12 or b > 16) else (123, 123, 131)) if e else (213, 213, 222) if a == 22 or b == 30 else WHITE
                else:
                    c = WINE if e else WHITE if m == 1 or n == 1 else RED if (a + b) % 4 and (a - b) % 4 else (255, 123, 90)
                px[a, b] = c + (255,)
    if not rank:
        for b in range(-6, 7):
            for a in range(-6, 7):
                d = a * a + b * b
                if d <= 40:
                    c = WINE if d > 30 or abs(b) < 1 and d > 6 else WHITE if b > 0 or d <= 3 else RED
                    c = WINE if 3 < d <= 7 else c
                    px[12 + a, 16 + b] = c + (255,)
    else:
        rows, col = SUITS[suit]
        u = 3
        for ch in rank:
            for j, r in enumerate(FONT[ch]):
                for k, v in enumerate(r):
                    if v == "#":
                        px[u + k, 3 + j] = col + (255,)
            u += len(FONT[ch][0]) + (0 if rank == "10" else 1)
        for j, r in enumerate(rows.split()):
            for k, v in enumerate(r):
                if v == "#":
                    px[14 + k, 3 + j] = col + (255,)
        if rank in COURT:
            f = head(COURT[rank])
            gold = (255, 238, 156)
            for v in range(13, 30):                              # a gold panel behind the head
                for u in range(3, 21):
                    px[u, v] = (GOLDD if u in (3, 20) or v in (13, 29) else gold) + (255,)
            i.paste(f, (4, 14), f)
        else:
            for j, r in enumerate(rows.split()):                 # one big suit, twice the size
                for k, v in enumerate(r):
                    if v == "#":
                        for q in range(4):
                            px[5 + k * 2 + q % 2, 14 + j * 2 + q // 2] = col + (255,)
    if w < 24:
        i = i.resize((w, 32), Image.NEAREST)
    for b in range(32):                                          # its shadow on the cloth
        for a in range(w):
            if i.getpixel((a, b))[3]:
                X, Y = x + (24 - w) // 2 + a + 2, y + b + 2
                if X < 240 and Y < 160:
                    s.px[X, Y] = SHADE.get(s.px[X, Y], s.px[X, Y])
    s.paste(i, x + (24 - w) // 2, y)


SHADE = {MID: DEEP, MINT: MID, DEEP: PINE, (156, 16, 0): (98, 8, 0)}


# ------------------------------------------------------------------ dice, 16 by 16, and cups
PIPS = {1: [(1, 1)], 2: [(0, 0), (2, 2)], 3: [(0, 0), (1, 1), (2, 2)], 4: [(0, 0), (2, 0), (0, 2), (2, 2)], 5: [(0, 0), (2, 0), (1, 1), (0, 2), (2, 2)],
        6: [(0, 0), (2, 0), (0, 1), (2, 1), (0, 2), (2, 2)]}


def die(s, x, y, n, dim=False, hot=False):
    """seen from above and in front: top face 14 by 13 with the number, 3 px of front below. The one is red: it is wild"""
    top, lo, ed = ((255, 238, 156), (238, 164, 41), GOLDK) if hot else ((189, 189, 197), (139, 139, 148), INK) if dim else (WHITE, (197, 197, 213), (98, 98, 123))
    for b in range(16):
        for a in range(15):
            m = min(a, 14 - a) + min(b, 15 - b)
            if m >= 1:
                s.put(x + a, y + b, ed if a in (0, 14) or b in (0, 15) or m == 1 else lo if b > 12 else top)
    for c, r in PIPS[n]:
        col = RED if n == 1 else INK
        big = n == 1
        for q in range(9 if big else 4):
            s.put(x + 3 + c * 3 + (q % 3 if big else q % 2), y + 2 + r * 4 - (1 if r == 2 else 0) + (q // 3 if big else q // 2), col)


def cup_art(h=26):
    """the leather dice cup, mouth down, upright, in the middle of a 64 by 64 sprite: the only picture of it there is"""
    im = Image.new("RGBA", (64, 64))
    px = im.load()
    L, M, D, B = (222, 115, 74), (180, 65, 49), (139, 41, 41), (82, 16, 32)
    top = 30 - h // 2
    for b in range(5, h + 4):
        r = 10.5 + 2.5 * min(1, (b - 5) / (h - 5))
        for a in range(-14, 15):
            X = (a + .5) / r
            sag = 3.6 * max(0, 1 - X * X) ** .5                  # how far the near side hangs below its edges
            if abs(X) > 1 or b > h - .5 + sag:
                continue
            c = L if X < -.6 else M if X < .3 else D if X < .8 else B
            if h - 5.5 + sag < b <= h - 1.5 + sag:
                c = GOLD if X < -.35 else GOLDD if X < .5 else GOLDK
            if b > h - 1.5 + sag or abs(X) > .93:
                c = B
            px[32 + a, top + b] = c + (255,)
    for b in range(-4, 5):                                       # its round base, uppermost
        for a in range(-11, 11):
            d = ((a + .5) / 10.8) ** 2 + (b / 4.4) ** 2
            if d <= 1:
                px[32 + a, top + 5 + b] = (B if d > .82 else GOLDD if .5 < d < .68 else L if a + b * 2 < -2 else M) + (255,)
    return im


def cup(s, x, y, lift=0, turn=0, shade=True, wide=1.0, tall=1.0):
    """the cup as the GBA draws an affine sprite: turn in degrees (right is positive) about its middle, each pixel looked up once, no smoothing.
    The shadow stays on the cloth and draws in as the cup goes up"""
    if shade:
        k = 1 - min(lift, 30) / 60
        for b in range(9):
            for a in range(30):
                X, Y = x + a, y + 22 + b
                if ((a - 14.5) / 15 / k) ** 2 + ((b - 4) / 4.6 / k) ** 2 <= 1 and 0 <= X < 240 and 0 <= Y < 160:
                    s.put(X, Y, SHADE.get(s.px[X, Y]))
    art, t = cup_art().load(), math.radians(turn)
    for b in range(64):
        for a in range(64):
            u, v = a - 31.5, b - 31.5 - 13 * (1 - tall)          # a squash keeps its mouth on the table
            i, j = math.floor((u * math.cos(t) + v * math.sin(t)) / wide + 32), math.floor((-u * math.sin(t) + v * math.cos(t)) / tall + 32)
            if 0 <= i < 64 and 0 <= j < 64 and art[i, j][3]:
                s.put(x - 19 + a, y - 17 + b - lift, art[i, j][:3])


# ------------------------------------------------------------------ chips: red is 10, blue 50, gold 100
CHIPS = {"R": ((255, 131, 90), RED, REDD, (98, 8, 24)), "B": ((131, 164, 255), BLUE, BLUED, (16, 24, 82)), "G": ((255, 246, 164), GOLD, GOLDD, (123, 65, 16))}


# the top one's face, placed by hand: a white rim mark at the back, the front and each quarter, a dark ring, a pale middle
FACE = ("......llWWWWmm...... ...WWlmmWWWWmmmww... .lWWWmmddddddmmwwwm. .lWWmddiiiiiiddmwwm. lmmmdiiiiiiiiiidmmmm lmmmdiiiiiiiiggdmmmd lmmmdiiiiiiigggdmmmd "
        ".mWWmddiiigggddmwwd. .mWWWmmddddddmmwwwd. ...WWmmmWWWwmmmww... ......mmWWWwmd......").split()


def chips(s, cx, foot, stack):
    """a stack of chips, bottom one first: 20 across. foot is the cloth under the middle of the bottom one. Each is a solid of its own, 4 px
    thick: lit top lip, body, and its dark foot, so they can be counted; the white marks run from the face down over the edge"""
    n, cool, grey = len(stack), (213, 213, 230), (156, 156, 180)
    low = [max(j for j in range(11) if FACE[j][i] != ".") for i in range(20)]           # where the face turns over, column by column
    for b in range(-5, 7):                                       # the shadow falls right and down, further for a taller stack
        for a in range(-10, 12 + n):
            if any(((a - q + .5) / 10) ** 2 + ((b - 1) / 5.4) ** 2 <= 1 for q in range(1, min(n, 4) + 2)):
                X, Y = cx + a, foot + b
                if 0 <= X < 240 and 0 <= Y < 160:
                    s.put(X, Y, SHADE.get(s.px[X, Y]))
    for k, c in enumerate(stack):
        lit, main, dark, deep = CHIPS[c]
        x, y, last = cx - 10 + (0, 1, 0, -1, 0)[k % 5], foot - 5 - (k + 1) * 4, k == n - 1        # nobody stacks them dead straight
        marks = ((2, 5), (8, 12), (15, 18)) if last or k % 2 == 0 else ((0, 1), (4, 8), (12, 16), (19, 20))
        for i in range(20):
            for j in range(11):
                ch = FACE[j][i]
                if ch != ".":
                    s.put(x + i, y + j, {"l": lit, "m": main, "d": dark, "W": WHITE, "w": cool, "i": WHITE, "g": cool}[ch] if last else dark)
            mark = any(p <= i < q for p, q in marks)
            for j in range(1, 5):
                v = (WHITE if i < 11 else cool if i < 17 else grey) if mark else lit if i < 3 or j == 1 and i < 9 else main if i < 13 else dark
                if j == 4:
                    v = deep
                s.put(x + i, y + low[i] + j, v)
