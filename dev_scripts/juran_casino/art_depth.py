"""Second pass over art.py (V2): every piece rebuilt from its footprint with tile_depth/depth.Stage, so the whole top shows above the front,
with shade, coloured outlines and a floor shadow the shape of its base. Same cells, colours and names as V1. Screen row = y - z."""
import math

from art import Art, NEON, PALETTES, chip as _chip  # noqa: F401
import art as v1
from depth import Stage, chamfer, darken, oval, ring, sel_out, turned

TABLE, VELVET, VAULT, MACHINE = v1.TABLE, v1.VELVET, v1.VAULT, v1.MACHINE
PALETTES = {8: dict(MACHINE, T=(230, 222, 230), q=(172, 41, 106)), 10: dict(TABLE), 11: VELVET, 12: VAULT}   # Mauville's 8 has two free slots
PALETTES[10].pop("e")
PALETTES[10]["N"] = (98, 115, 172)                             # a lit navy, in place of the pale green
DARK = {8: dict(W="l", T="l", l="d", d="K", P="q", q="K", Y="O", O="o", o="K", H="h", h="d", c="b", b="B", B="K"),
        10: dict(W="s", s="K", c="b", b="a", a="a", F="f", f="K", Y="G", G="g", g="a", R="r", r="a", N="n", n="K"),
        11: dict(W="C", C="L", L="N", N="n", n="K", w="V", V="v", v="u", u="n", Y="G", G="g", g="u", p="V", c="L"),
        12: dict(W="l", l="m", m="d", d="K", K="n", c="b", b="a", a="a", j="H", H="h", h="K", R="a", Y="G", G="b")}


class Piece(Art):
    def __init__(self, w, h, pal):
        super().__init__(w, h, pal)
        self.c = PALETTES[pal]
        self.wall = set()
        self.one = {self.c[k]: self.c[v] for k, v in DARK[pal].items()}
        self.two = {k: self.one.get(v, v) for k, v in self.one.items()}
        stop = {"a", "u", "n"}                                   # wood, leather and navy end in their own dark, not in slate
        for k, v in DARK[pal].items():
            self.two[self.c[k]] = self.c[k] if k in stop else self.c[v] if v in stop else self.two[self.c[k]]

    def drop(self, mask, reach=5):
        """the floor it shades: its footprint dragged right and down"""
        for k in range(1, reach + 1):
            self.shade |= {(x + k, y + (k * 2 + 1) // 3) for x, y in mask}

    def hang(self, x0, y0, x1, y1):
        """a wall piece's shadow"""
        self.wall |= {(x, y) for x in range(x0 + 1, x1 + 2) for y in range(y0 + 2, y1 + 3)}

    def dim(self, cells):
        darken(self, 0, 0, set(cells), self.one)

    def on(self, x, y, rows, dx=1, dy=1):
        """a small thing standing on what's drawn already, with its shadow"""
        px = [(x + i, y + j, ch) for j, r in enumerate(rows.split()) for i, ch in enumerate(r) if ch != "."]
        own = {(i, j) for i, j, _ in px}
        self.dim({(i + dx, j + dy) for i, j in own} - own)
        for i, j, ch in px:
            self.put(i, j, ch)

    def edge(self, thin=3):
        return sel_out(self, self.two, self.one, thin)


def box(st, x0, x1, y0, y1, z0, z1, top, faces, cut=0, lip=None, lit=None):
    """a block on plan x0..x1, y0..y1 from z0 up to z1. faces: left bevel, front, right bevel"""
    m = chamfer(x0, x1, y0, y1, cut)

    def t(x, y):
        if lip and (x, y + 1) not in m:
            return lip
        if lit and ((x, y - 1) not in m or (x - 1, y) not in m):
            return lit
        return top(x, y) if callable(top) else top
    st.block(m, z0, z1, t, (lambda x, z, f: faces(x, z, f)) if callable(faces) else lambda x, z, f: faces["lfr".index(f)])
    return m


def card(a, x, y, c):
    a.on(x, y, f"WWWW W{c}Ws WWWs Wsss")


def chips(a, x, y, c, d, n):
    """a stack from above: an oval top, striped edge"""
    rows = [f".{c}{c}.", f"{c}W{c}{c}"] + [(f"W{c}W{d}", f"{c}W{c}{d}")[k % 2] for k in range(n)] + [f".{d}{d}."]
    a.on(x, y - n, " ".join(rows))


# ------------------------------------------------------------------ tables
def felt(a, mask, dz, rail):
    """sunk 1 px inside its rail: the rail's shadow falls along its top and left"""
    for x, y in mask:
        a.put(x, y - dz, "f" if (x, y - 1) not in mask or (x - 1, y) not in mask else "F")


def blackjack():
    a = Piece(3, 2, 10)
    st = Stage(a, 0)
    half = {(x + 2, y + 10) for x in range(44) for y in range(20) if ((x - 21.5) / 22) ** 2 + ((y + .5) / 20) ** 2 <= 1}
    foot = box(st, 15, 32, 20, 29, 0, 5, "a", "bba", 4)
    inner = {(x, y) for x, y in half if ((x - 23.5) / 18.5) ** 2 + ((y - 9.5) / 16.8) ** 2 <= 1 and y > 12}
    st.block(half, 4, 9, lambda x, y: "c" if (x, y + 1) in half else "c", lambda x, z, f: "a" if z == 4 or x > 34 else "b")
    a.drop(foot | {(x, y - 1) for x, y in half}, 4)
    felt(a, inner, 9, "c")
    for x, y in half - inner:                                    # the padded rail rolls away from the light
        if (x + 1, y) in inner or (x, y + 1) in inner:
            a.put(x, y - 9, "b")
    a.rect(15, 3, 32, 6, "a"), a.rect(15, 3, 32, 3, "b")
    for i, c in enumerate("RGNWRGNW"):                           # chips in their rack, end on
        a.rect(16 + 2 * i, 4, 16 + 2 * i, 5, c), a.put(16 + 2 * i, 5, DARK[10][c])
    for k in range(12, 36):                                      # the line printed on the cloth
        y = 9 + round(3.4 * math.sqrt(max(0, 1 - ((k - 23.5) / 13) ** 2)))
        a.put(k, y, "Y" if k % 2 else "F")
    for x, y, c in ((8, 7, "R"), (14, 13, "K"), (30, 13, "R"), (36, 7, "K")):
        card(a, x, y, c)
    card(a, 22, 6, "R")
    chips(a, 22, 16, "R", "r", 1), chips(a, 9, 13, "G", "g", 1)
    return a.edge()


def poker():
    a = Piece(3, 2, 10)
    st = Stage(a, 0)
    foot = box(st, 14, 33, 18, 29, 0, 5, "a", "bba", 4)
    top = {(x + 1, y + 8) for x, y in oval(46, 21)}
    st.block(top, 4, 9, "n", lambda x, z, f: "K" if z == 4 else "n")
    a.drop(foot | {(x, y - 1) for x, y in top}, 4)
    for x, y in ring(oval(42, 18)):                              # the light along the padded rim
        if x + 2 * y < 30:
            a.put(x + 3, y + 1, "N")
    race = {(x + 5, y + 10) for x, y in oval(38, 16)}
    for x, y in race:
        a.put(x, y - 9, "c" if x + 2 * y < 62 else "b")
    felt(a, {(x + 7, y + 11) for x, y in oval(34, 14)}, 9, "b")
    for i, c in enumerate("RKRKR"):
        a.on(14 + 4 * i, 5, f"WWW W{c}W WWs", 0, 1)
    for x, y in ((9, 6), (35, 6), (10, 10), (34, 10)):           # two cards face down
        a.on(x, y, "RRWR rRRr rrrr")
    chips(a, 17, 11, "W", "s", 1), chips(a, 22, 11, "R", "r", 2), chips(a, 27, 11, "G", "g", 3)
    return a.edge()


def dice():
    a = Piece(3, 2, 10)
    st = Stage(a, 0)
    feet = box(st, 3, 8, 23, 29, 0, 5, "a", "bba", 1) | box(st, 39, 44, 23, 29, 0, 5, "a", "baa", 1)
    top = box(st, 1, 46, 9, 29, 4, 9, "c", lambda x, z, f: "a" if z == 4 or f == "r" else "b", 2)
    a.drop(feet | {(x, y - 1) for x, y in top}, 4)
    a.rect(4, 3, 43, 17, "r"), a.rect(4, 3, 43, 3, "a"), a.rect(4, 3, 4, 17, "a")
    a.rect(4, 18, 43, 18, "b"), a.rect(44, 3, 44, 18, "b")
    for x in (5, 34):
        for i in range(4):
            a.rect(x + 2 * i + 1, 5, x + 2 * i + 1, 8, "G"), a.put(x + 2 * i + 1, 8, "g")
    a.rect(5, 11, 14, 17, "n"), a.rect(5, 11, 14, 11, "N"), a.rect(34, 11, 43, 17, "R"), a.rect(34, 17, 43, 17, "r")
    a.draw(7, 12, "..W.. WWWWW ..W.. .W.W. W...W".replace(".", "n"))
    a.draw(36, 12, "..W.. W.W.W W.W.W ..W.. .WW..".replace(".", "R"))
    for i in range(4):
        for j in range(2):
            c = "Y" if (i + j) % 2 else "F"
            a.rect(16 + 4 * i, 12 + 3 * j, 18 + 4 * i, 13 + 3 * j, c), a.put(18 + 4 * i, 13 + 3 * j, DARK[10][c])
    a.dim({(x + 17, y + 6) for x, y in oval(17, 7)})             # the dome: a gold foot, then glass
    for x, y in oval(16, 7):
        a.put(16 + x, 4 + y, "G" if y < 5 else "g")
    for x, y in oval(14, 11):
        edge = (x, y) in ring(oval(14, 11))
        a.put(17 + x, -1 + y, ("W" if x + y < 9 else "s") if edge else "N" if y > 7 else "s")
    for x, y in ((19, 4), (25, 4), (22, 5)):
        a.draw(x, y, "WWW WRW sss")
    a.draw(19, 1, ".WW W.. W..")
    return a.edge()


def liars():
    """the Big and Small table with another game on it: the same body, feet and size; green cloth, four cups and a throw where the mats and the dome were"""
    a = Piece(3, 2, 10)
    st = Stage(a, 0)
    feet = box(st, 3, 8, 23, 29, 0, 5, "a", "bba", 1) | box(st, 39, 44, 23, 29, 0, 5, "a", "baa", 1)
    top = box(st, 1, 46, 9, 29, 4, 9, "c", lambda x, z, f: "a" if z == 4 or f == "r" else "b", 2)
    a.drop(feet | {(x, y - 1) for x, y in top}, 4)
    felt(a, {(x, y) for x in range(4, 44) for y in range(12, 27)}, 9, "c")
    a.rect(4, 18, 43, 18, "b"), a.rect(44, 3, 44, 18, "b")
    cup = ".bbbbba. bccccccb abccccba .cbbbba. .cbbbba. cbbbbbba cbbbbbba GYYGGGGg .GGGGgg."
    for x, y in ((7, 2), (20, 2), (33, 2)):                      # one in front of each player, and yours
        a.on(x, y, cup, 1, 1)
    a.on(12, 9, cup, 1, 1)
    for x, y, p in ((23, 12, "WWWs WKWs WWWs ssss"), (28, 11, "WWWs WrWs WWWs ssss"), (33, 12, "KWWs WWWs WWKs ssss")):
        a.on(x, y, p)
    return a.edge()


def wheel():
    a = Piece(2, 3, 10)
    st = Stage(a, 0)
    foot = box(st, 4, 27, 33, 46, 0, 5, "b", "bba", 4, lip="c", lit="c")
    box(st, 8, 23, 36, 43, 5, 8, "c", "bba", 3)
    a.drop(foot, 4)
    a.dim({(x + 8, y + 31) for x, y in oval(19, 6)})
    st2 = Stage(a, 0)
    box(st2, 13, 18, 37, 40, 8, 16, "b", "cba", 1)
    r = 14.5
    for lift in (3, 2, 1, 0):                                    # its thickness, seen from above
        for y in range(34):
            for x in range(32):
                X, Y = x - 15.5, y - 17.5 + lift
                d = math.hypot(X, Y)
                if d > r:
                    continue
                if lift:
                    a.put(x, y, "c" if X < 4 else "b")
                    continue
                low = X + Y > 9
                seg = int((math.atan2(Y, X) / math.pi * 6 + 12.5) % 12)
                c = "RWnWFWRWnWFW"[seg]
                if d > 11.4:
                    c = "g" if d > 13.6 else "G" if X + Y < 11 else "g"
                    if 11.9 < d < 13.4 and abs((math.atan2(Y, X) / math.pi * 8) % 1 - .5) < .22:
                        c = "Y" if X + Y < 8 else "G"
                elif d > 10.6:
                    c = DARK[10][c] if X + Y < 0 else c           # the rim's shadow on the painted face
                elif low:
                    c = DARK[10][c]
                a.put(x, y, c)
    a.dim({(x + 13, y + 16) for x, y in oval(8, 8)})
    for x, y in oval(8, 8):
        a.put(12 + x, 13 + y, "Y" if x + y < 5 else "G" if x + y < 10 else "g")
    a.on(13, 0, "RRRRRR rRRRRr .rRRr. ..rr..", 1, 1)
    return a.edge()


# ------------------------------------------------------------------ machines
def slot(state="on"):
    """top, lit sign, reels set back, the button shelf you lean on, then the coin tray"""
    a = Piece(1, 2, 8)
    st, lit = Stage(a, 0), state != "off"
    side = lambda x, z, f: "d" if f == "r" or x > 12 else "l"    # noqa: E731
    low = box(st, 1, 14, 20, 29, 0, 8, "T", side, 1, lit="T")
    box(st, 1, 14, 19, 24, 8, 20, "T", side, 1)
    a.drop(low, 4)
    s = {"on": "P", "win": "Y", "off": "d"}[state]
    a.rect(2, 5, 13, 9, s), a.rect(2, 9, 13, 9, DARK[8][s]), a.rect(13, 5, 13, 9, DARK[8][s])
    g = "W" if state == "on" else "q"
    if lit:
        for i in range(3):
            a.draw(3 + 4 * i, 6, f"{g}{g} .{g} {g}.")
    a.rect(2, 10, 13, 16, "K")
    if lit:
        for i, (c, d) in enumerate({"on": ("Pq", "HB", "YO"), "win": ("Pq",) * 3}[state]):
            x = 2 + 4 * i
            a.rect(x, 11, x + 2, 16, "W"), a.rect(x, 11, x + 2, 11, "l"), a.rect(x, 16, x + 2, 16, "l")
            a.draw(x, 12, (f"{c}{c}{c} WW{d} W{c}W W{c}W" if state == "win" else f"W{c}W {c}{c}{d} {c}{d}{d} W{d}W"))
    else:
        a.draw(4, 12, "..d .d. d..".replace(".", "K"))
    for i, c in enumerate("PHYB"):                               # buttons, each with its own side
        a.rect(3 + 3 * i, 18, 4 + 3 * i, 18, c if lit else "d"), a.rect(3 + 3 * i, 19, 4 + 3 * i, 19, DARK[8][c] if lit else "K")
    a.rect(3, 23, 11, 27, "K"), a.rect(3, 27, 11, 27, "d"), a.rect(4, 26, 10, 26, "d")
    if state == "win":
        a.draw(4, 24, ".YY.Y.. YOYYOYY OYOOYOO".replace(".", "K"))
    a.rect(15, 12, 15, 18, "d"), a.draw(14, 9, "PP Pq .q" if lit else "dd dK .K")
    a.rect(1, 29, 14, 29, "K")
    return a.edge()


def monitors():
    """a rack on the wall: its top, then six screens set into it"""
    a = Piece(3, 2, 8)
    st = Stage(a, 0)
    box(st, 1, 46, 23, 28, 0, 22, "T", lambda x, z, f: "d" if f == "r" else "l", 1)
    a.hang(1, 4, 46, 28)
    seen = (("c", "b"), ("b", "B"), ("b", "B"), ("b", "B"), ("b", "B"), ("c", "h"))
    for n, (sky, low) in enumerate(seen):
        x, y = 3 + 14 * (n % 3), 8 + 10 * (n // 3)
        a.rect(x, y, x + 12, y + 8, "K"), a.rect(x + 1, y + 8, x + 12, y + 8, "d"), a.rect(x + 12, y + 1, x + 12, y + 8, "d")
        a.rect(x + 1, y + 1, x + 11, y + 7, sky), a.rect(x + 1, y + 5, x + 11, y + 7, low)
        a.rect(x + 1, y + 1, x + 11, y + 1, DARK[8][sky]), a.draw(x + 2, y + 2, "WW W.")
    for x, y in ((8, 11), (36, 10), (40, 12), (22, 21)):         # people on them
        a.draw(x, y, "OO KK KK")
    a.draw(20, 12, "OOOOO oKoKo"), a.draw(7, 22, "HHHHHH hhhhhh"), a.draw(34, 21, "OOOOOOO hhhhhhh")
    for x, c in ((20, "P"), (23, "H"), (26, "Y")):
        a.put(x, 27, c)
    return a.edge()


def aquarium():
    """you look down on the water as well as through the glass"""
    a = Piece(3, 2, 8)
    st = Stage(a, 0)
    m = box(st, 0, 47, 21, 30, 0, 9, "T", lambda x, z, f: "d" if f == "r" or z < 2 else "l", 2)
    box(st, 1, 46, 21, 29, 9, 21, "T", "bbb", 1)
    a.drop(m, 4)
    a.rect(3, 2, 44, 6, "c"), a.rect(3, 2, 44, 2, "b"), a.rect(3, 2, 3, 6, "b")
    for x, y, n in ((8, 4, 6), (20, 5, 4), (27, 3, 7), (38, 5, 4)):
        a.rect(x, y, x + n, y, "W")
    a.rect(1, 8, 46, 8, "l"), a.rect(2, 9, 45, 11, "c"), a.rect(2, 12, 45, 17, "b"), a.rect(1, 9, 1, 19, "T"), a.rect(46, 9, 46, 19, "d")
    a.rect(2, 17, 45, 18, "Y"), a.rect(2, 19, 45, 19, "O")
    for x in range(4, 44, 7):
        a.rect(x, 18, x + 1, 18, "O")
    a.draw(27, 15, ".dd. dldd KddK")                             # a rock
    for x, h in ((5, 8), (8, 5), (38, 6), (42, 8), (23, 4)):
        for k in range(h):
            s = (k // 2) % 2
            a.put(x + s, 17 - k, "H"), a.put(x + 1 + s, 17 - k, "h")
    fish = "O..YYYY.. OOYYYYYY. OOYYYYWK. O.OOOOOO. ....o...."
    a.draw(11, 11, fish), a.draw(29, 10, " ".join(r[::-1] for r in fish.split()))
    a.draw(21, 11, "P.PP. PPPWK q.qq.")
    a.put(20, 9, "W"), a.put(22, 10, "W"), a.put(39, 9, "W")
    a.draw(4, 10, ".W W.")
    for x in (3, 25):                                            # two doors in the cabinet
        a.rect(x, 24, x + 19, 24, "d"), a.rect(x, 24, x, 27, "d"), a.rect(x + 1, 28, x + 19, 28, "T")
    a.rect(20, 25, 21, 26, "K"), a.rect(26, 25, 27, 26, "K")
    return a.edge()


# ------------------------------------------------------------------ gold, velvet, light
def rope(to=""):
    a = Piece(1, 1, 11)

    def across(xs):
        for x in xs:
            y = 4 + round(3 * (1 - ((x - 7.5) / 8) ** 2)) if to == "-" else 4
            a.put(x, y, "w"), a.put(x, y + 1, "V"), a.put(x, y + 2, "v")
            a.shade |= {(x + 2, 13), (x + 2, 14)}
    if to == "-":
        across(range(16))
        return a
    for y in range(0 if to == "|" or "u" in to else 4, 16 if to == "|" or "d" in to else 4):
        a.draw(6, y, "wVv")
        a.shade |= {(10, y), (11, y)}
    if to == "|":
        return a
    a.drop({(x + 4, y + 11) for x, y in oval(8, 4)}, 3)
    for x, y in oval(8, 4):
        a.put(4 + x, 11 + y, "Y" if x + y < 4 and y < 2 else "G" if y < 2 else "g")
    a.draw(7, 4, "gg YG YG YG YG GG Gg gg")
    if "l" in to:
        across(range(0, 6))
    if "r" in to:
        across(range(10, 16))
    a.draw(5, 0, ".GGGg. GYYGGg GYGGgg .GGgg. ..gg..")
    if "d" in to:
        a.draw(6, 15, "wVv")
    return a


def neon(suit):
    """a shallow box on the wall, its tube lighting the back of it"""
    a = Piece(1, 1, 11)
    c, rows = NEON[suit]
    glow = "N" if c == "c" else "v"
    a.rect(1, 0, 14, 2, "N"), a.rect(1, 0, 14, 0, "L"), a.rect(1, 3, 14, 14, "n"), a.rect(1, 3, 1, 14, "N"), a.rect(14, 3, 14, 14, "K"), a.rect(1, 14, 14, 14, "K"), a.rect(1, 2, 14, 2, "N")
    a.hang(1, 1, 14, 14)
    rows = rows.split()
    on = {(i, j) for j, r in enumerate(rows) for i, ch in enumerate(r) if ch == "#"}
    for x, y in on:
        for i, j in ((-1, 0), (1, 0), (0, -1), (0, 1)):
            if (x + i, y + j) not in on:
                a.put(4 + x + i, 5 + y + j, glow)
    for x, y in on:
        a.put(4 + x, 5 + y, c if (x, y) in ring(on) else "W")
    return a


def jackpot():
    a = Piece(4, 1, 11)
    a.rect(0, 0, 63, 2, "Y"), a.rect(0, 2, 63, 2, "G"), a.rect(0, 3, 63, 14, "g"), a.rect(0, 3, 0, 14, "G"), a.rect(2, 4, 61, 12, "u"), a.rect(2, 4, 61, 4, "n")
    a.rect(2, 13, 61, 13, "G")
    a.hang(0, 0, 63, 14)
    for x in range(1, 63, 4):                                    # bulbs round the frame
        a.put(x, 3, "W" if x % 8 == 1 else "Y"), a.put(x, 13, "Y" if x % 8 == 1 else "W")
    font = dict(J="..# ..# ..# #.# .#.", A=".#. #.# ### #.# #.#", C=".## #.. #.. #.. .##", K="#.# #.# ##. #.# #.#", P="##. #.# ##. #.. #..", O=".#. #.# #.# #.# .#.",
                T="### .#. .#. .#. .#.")
    for n, ch in enumerate("JACKPOT"):
        for j, r in enumerate(font[ch].split()):
            for i, q in enumerate(r):
                if q == "#":
                    x = 8 + 7 * n + 2 * i - i // 2
                    for k in (0, 1):
                        a.put(x + k, 6 + j, "Y" if j < 3 else "G")
                        if j == 4 or font[ch].split()[j + 1][i] != "#":
                            a.put(x + k, 7 + j, "g")
    return a


def pleat(x, n=6):
    return "wVVvvu"[x * 6 // n % 6]


def curtain():
    a = Piece(3, 2, 11)
    a.rect(3, 8, 44, 31, "n")                                    # the passage: dark, its floor catching the light
    a.rect(3, 29, 44, 31, "u"), a.rect(3, 28, 44, 28, "K")
    for side in (0, 1):
        for y in range(8, 32):
            w = 15 - round(8 * math.sin(min(1, (y - 8) / 12) * math.pi / 2)) if y < 21 else 7 + (y - 21) // 5
            for x in range(w):
                p = x * 16 // w if y < 21 else x * 12 // w        # the folds close up at the tie
                c = pleat(p)
                if x == w - 1:
                    c = "u"
                c = DARK[11][c] if (y in (8, 9) or y == 22) and c != "u" else c
                a.put(47 - x if side else x, y, c if not side else {"w": "V", "V": "V"}.get(c, c))
        for x in range(8):
            a.put(47 - x if side else x, 20, "Y" if x < 4 and not side else "G"), a.put(47 - x if side else x, 21, "g")
    a.rect(0, 0, 47, 2, "w"), a.rect(0, 0, 47, 0, "V")           # the top of the pelmet, then its pleated front
    for x in range(48):
        for y in (3, 4, 5):
            a.put(x, y, pleat(x, 6) if x % 6 else "V")
        d = (0, 1, 1, 1, 1, 0)[x % 6]
        for y in range(6, 6 + d):
            a.put(x, y, pleat(x, 6))
        a.put(x, 6 + d, "Y" if x % 6 < 3 else "G"), a.put(x, 7 + d, "g")
    return a


STATUE = """
..g........g..
.gYg..YY..gGg.
.gYGg.YG.gGGg.
.gYYGGYGGGGGg.
gYYYYYGGYYGGGg
gYYKYYYYYKGGGg
gYYKYYYYYKGGGg
gYYYYYggYYGGGg
.gYYYKYYKYGGg.
..gGYYKKYGGg.g
...guVVVVug.gY
..gYYVYGVGGgYG
..gYYYWWGGGYGg
.gYYYWWWWGGGg.
.gYYYWWWWGGg..
.gYYYYWWGGGg..
.gYYgYYGgGGgG.
.gYYgYGGgGGgGg
..gGgggggGgggg"""


def meowth():
    a = Piece(1, 2, 11)
    st = Stage(a, 0)
    m = box(st, 1, 14, 22, 30, 0, 7, "V", lambda x, z, f: "u" if f == "r" or z == 0 else "v", 2, lip="w", lit="w")
    a.drop(m, 4)
    a.rect(4, 26, 11, 28, "g"), a.rect(4, 26, 11, 27, "G"), a.rect(5, 26, 8, 26, "Y")
    a.on(1, 2, STATUE, 2, 1)
    return a


# ------------------------------------------------------------------ counters
BOOTH_WINDOWS = (1, 3)                                       # blocks from the booth's left where a cashier can stand, third row down


def cashier_back():
    """the inside of the booth, drawn under whoever works there: the takings against the wall, and a floor they can walk on"""
    a = Piece(5, 3, 10)
    a.rect(0, 16, 79, 31, "n"), a.rect(0, 16, 79, 19, "K"), a.rect(2, 30, 77, 31, "a"), a.rect(0, 32, 79, 47, "a"), a.rect(0, 32, 79, 34, "K")
    for x0, x1 in ((4, 13), (35, 44), (66, 75)):                 # shelves between the windows
        a.rect(x0, 25, x1, 25, "c"), a.rect(x0, 26, x1, 27, "b")
        for k, x in enumerate(range(x0 + 1, x1 - 3, 5)):
            c = "GF"[(k + x0 // 30) % 2]
            a.rect(x, 21, x + 3, 24, c), a.rect(x, 21, x + 3, 21, "Y" if c == "G" else "W"), a.rect(x + 3, 22, x + 3, 24, DARK[10][c])
    for x in range(2, 78, 8):                                    # boards
        a.rect(x, 35, x, 47, "b")
    return a


def cashier():
    """five blocks by four: roof, bars with two open windows, and the counter. Staff stand behind it, on the third row"""
    a = Piece(5, 4, 10)
    a.hang(0, 4, 79, 31)
    a.drop({(x, y) for x in range(80) for y in range(44, 62)}, 4)
    a.rect(0, 40, 79, 49, "c"), a.rect(0, 40, 79, 40, "b")       # counter: its whole top, then panelled front
    a.rect(0, 50, 79, 61, "b"), a.rect(0, 49, 79, 49, "Y"), a.rect(0, 50, 79, 50, "g"), a.rect(0, 61, 79, 61, "K"), a.rect(0, 60, 79, 60, "a")
    for x in range(2, 78, 16):
        a.rect(x, 52, x + 11, 58, "a"), a.rect(x, 58, x + 11, 58, "c"), a.rect(x + 11, 52, x + 11, 58, "c"), a.rect(x + 1, 53, x + 10, 57, "b")
    a.rect(0, 50, 0, 60, "c"), a.rect(78, 50, 79, 60, "a"), a.rect(79, 40, 79, 49, "a")
    windows = [(16 * w - 1, 16 * w + 16) for w in BOOTH_WINDOWS]
    bars = [x for x in range(6, 76, 5) if not any(l - 3 < x < r + 4 for l, r in windows)]
    for x in bars:
        a.rect(x, 18, x, 41, "G"), a.rect(x + 1, 18, x + 1, 41, "g"), a.rect(x + 1, 42, x + 3, 43, "b")
    for l, r in windows:                                         # a gilt frame, a dish for the money
        for x in (l - 1, r):
            a.rect(x, 18, x, 41, "Y"), a.rect(x + 1, 18, x + 1, 41, "g"), a.rect(x + 2, 42, x + 3, 43, "b")
        a.rect(l + 4, 43, r - 4, 46, "a"), a.rect(l + 4, 43, r - 4, 43, "K"), a.rect(l + 4, 46, r - 4, 46, "b")
    for x in (0, 76):                                            # corner posts
        a.rect(x, 18, x + 3, 42, "b"), a.rect(x, 18, x, 42, "c"), a.rect(x + 3, 18, x + 3, 42, "a")
    m = chamfer(0, 79, 0, 11, 1)                                 # roof: top, then a deep gold fascia
    for x, y in m:
        a.put(x, y, "Y" if (x, y - 1) not in m or (x - 1, y) not in m or (x, y + 1) not in m else "G")
    a.rect(3, 2, 76, 8, "g"), a.rect(4, 3, 76, 8, "G"), a.rect(3, 9, 76, 9, "Y")
    a.rect(0, 12, 79, 16, "G"), a.rect(0, 17, 79, 17, "g"), a.rect(78, 12, 79, 17, "g"), a.rect(0, 12, 79, 12, "g")
    for x in range(3, 78, 5):
        a.put(x, 14, "Y"), a.put(x + 1, 15, "g")
    a.rect(31, 5, 48, 6, "Y"), a.box(31, 7, 48, 21, "r", "g"), a.rect(31, 7, 48, 7, "G"), a.rect(32, 8, 47, 8, "a")
    a.on(37, 10, ".WWWWW. .WW..WW .WW..WW .WW..WW .WWWWW. .WW.... WWWWWW. .WW.... WWWWWW. .WW....", 1, 1)     # the Pokedollar sign in the game's font, a little bolder
    chips(a, 37, 43, "R", "r", 2), chips(a, 42, 43, "G", "g", 3), chips(a, 9, 43, "W", "s", 1), chips(a, 69, 43, "R", "r", 1)
    return a


def bottle(a, x, foot, tall, c):
    d = DARK[10][c] if c != "W" else "s"
    hi = {"F": "W", "R": "W", "G": "Y", "N": "W", "W": "W"}[c]
    a.rect(x, foot - tall + 1, x + 2, foot, c), a.rect(x + 2, foot - tall + 1, x + 2, foot, d), a.rect(x, foot, x + 2, foot, d)
    a.put(x, foot - tall + 2, hi), a.rect(x + 1, foot - tall - 2, x + 1, foot - tall, d), a.put(x + 1, foot - tall - 2, "b")
    if tall > 4:
        a.rect(x, foot - 2, x + 1, foot - 2, "W" if c != "W" else "R")


def bar_shelf():
    """its top, then two shelves set back under it"""
    a = Piece(3, 2, 10)
    a.hang(0, 2, 47, 29)
    a.rect(0, 0, 47, 4, "c"), a.rect(0, 0, 47, 0, "b"), a.rect(0, 5, 47, 6, "b"), a.rect(0, 6, 47, 6, "a")
    a.rect(0, 7, 47, 31, "b"), a.rect(0, 7, 0, 31, "c"), a.rect(46, 5, 47, 31, "a")
    for top, foot in ((7, 17), (20, 28)):
        a.rect(2, top, 45, foot, "n"), a.rect(2, top, 45, top + 1, "K"), a.rect(2, top, 2, foot, "K")
        a.rect(2, foot - 1, 45, foot, "b"), a.rect(2, foot + 1, 45, foot + 1, "c"), a.rect(2, foot + 2, 45, foot + 2, "a")
    cols = "FRGWNRFGRWNFGR"
    for j, foot in enumerate((17, 28)):
        for i in range(11):
            c, x = cols[(i * 3 + j * 5) % 14], 3 + 4 * i
            a.put(x + 3, foot, "a")
            bottle(a, x, foot, 3 + (i * 5 + j * 2) % 3 + (1 - j) * (i % 2), c)
    a.rect(1, 31, 46, 31, "a")
    return a


def bar(left=True, right=True):
    """counter in lengths: ends only where you ask for them"""
    a = Piece(3, 1, 10)
    a.drop({(x, y) for x in range(48) for y in range(6, 16)}, 4)
    a.rect(0, 0, 47, 7, "c"), a.rect(0, 0, 47, 0, "b"), a.rect(0, 4, 47, 4, "b")
    for x in (13, 37):
        a.put(x, 4, "c"), a.put(x + 1, 4, "c")
    a.rect(0, 8, 47, 8, "Y"), a.rect(0, 9, 47, 9, "g"), a.rect(0, 10, 47, 14, "b"), a.rect(0, 10, 47, 10, "a"), a.rect(0, 15, 47, 15, "K")
    for x in range(2, 48, 8):
        a.rect(x, 11, x + 5, 13, "a"), a.rect(x, 13, x + 5, 13, "c"), a.rect(x + 1, 12, x + 4, 12, "b")
    a.rect(0, 14, 47, 14, "a")
    if left:
        a.rect(0, 1, 0, 7, "b"), a.rect(0, 9, 0, 14, "a")
    if right:
        a.rect(47, 0, 47, 7, "a"), a.rect(46, 10, 47, 14, "a")
    for x, c in ((8, "R"), (25, "N"), (41, "G")):
        a.on(x, 1, f"WWWW {c}{c}{c}s .{c}s. .ss.", 2, 0)
    return a


def stool():
    a = Piece(1, 1, 11)
    foot = {(x + 4, y + 11) for x, y in oval(9, 5)}
    a.drop(foot, 4)
    for x, y in foot:
        a.put(x, y, "G" if y < 13 and x < 9 else "g")
    a.rect(7, 9, 9, 13, "G"), a.rect(7, 9, 7, 12, "Y"), a.rect(9, 9, 9, 13, "g")
    seat = {(x + 2, y) for x, y in oval(13, 8)}
    for k in (3, 2, 1):
        for x, y in seat:
            a.put(x, y + k, "g" if k == 3 else "v" if x < 10 else "u")
    for x, y in seat:
        a.put(x, y, "w" if y < 4 and ((x - 7.5) / 4.6) ** 2 + ((y - 2.2) / 1.7) ** 2 < 1 else "V")
    a.put(8, 4, "u"), a.put(7, 4, "v")
    return a


# ------------------------------------------------------------------ the stores
def crate(stamp=True):
    a = Piece(1, 2, 12)
    a.drop({(x, y) for x in range(16) for y in range(17, 29)}, 4)
    a.rect(0, 4, 15, 15, "c"), a.rect(0, 16, 15, 28, "b")
    a.rect(2, 6, 13, 13, "b")                                    # lid: a frame round three boards
    for y in (6, 9, 12):
        a.rect(3, y + 0, 13, y + 1, "c")
    a.rect(2, 6, 13, 6, "a")
    for x, y in ((1, 5), (14, 5), (1, 14), (14, 14)):
        a.put(x, y, "a")
    a.rect(0, 16, 15, 16, "a")                                   # front: boards set back in the frame
    a.rect(2, 18, 13, 26, "a")
    for y in (19, 22, 25):
        a.rect(3, y, 13, y + 1, "b")
    a.rect(0, 17, 0, 27, "c"), a.rect(1, 27, 13, 27, "b"), a.rect(14, 17, 15, 27, "a"), a.rect(14, 17, 14, 27, "b")
    for x, y in ((1, 17), (14, 17), (1, 27), (14, 27)):
        a.put(x, y, "c" if x == 1 else "a")
    a.rect(0, 28, 15, 28, "K")
    if stamp:
        a.rect(4, 19, 11, 26, "j"), a.rect(5, 26, 12, 26, "H"), a.rect(11, 19, 11, 26, "H"), a.rect(5, 27, 12, 27, "a"), a.put(4, 26, "b")
        a.draw(5, 20, "..HH.. .HHhh. HHhhhh .hhhh. ..aa.. ".replace(".", "j"))
    return a


SLEEPER = """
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
..bb...bb.."""                                               # asleep in the holding tank in Changu's hidden base (airport_ops_tileset/art_base.py)


def cage_back(w=2, h=2):
    """behind the bars, under whoever's inside"""
    a = Piece(w, h, 8 if h == 2 else 12)
    foot, dark, lo, hi = (31, "K", "o", "O") if h == 2 else (47, "n", "b", "c")
    a.rect(0, 16 if h == 3 else 14, a.w - 1, foot, dark), a.rect(0, foot - 9, a.w - 1, foot, lo)
    for x in range(2, a.w - 3, 3):
        a.rect(x, foot - 8 + x % 4, x + 1, foot - 8 + x % 4, hi)
    if h == 2:
        for j, r in enumerate(SLEEPER.split()):
            for i, ch in enumerate(r):
                if ch != ".":
                    low = r[i + 1:i + 2] in ("", ".") or j == 11
                    a.put(10 + i, 17 + j, "K" if ch == "c" else "B" if low else "b")
    return a


def cage(shut=True, w=2, h=2):
    """bars on top as well as in front; the ones in front are drawn over what's inside"""
    a = Piece(w, h, 12)
    W, foot = a.w, a.h - 3
    a.z = 2
    a.drop({(x, y) for x in range(W) for y in range(a.h - 13, a.h)}, 4)
    bars = (1, 8, 21, 29) if w == 2 else (1, 10, 19, 28, 37, 45)         # the middle one left out: a hatch
    a.rect(0, 3, W - 1, 12, "n")
    for x in range(1, W - 1, 7 if w == 2 else 9):
        a.rect(x, 4, x, 12, "m"), a.rect(x + 1, 4, x + 1, 12, "d")
    a.rect(0, 8, W - 1, 8, "d"), a.rect(0, 3, W - 1, 4, "m"), a.rect(0, 3, W - 1, 3, "d"), a.rect(0, 4, 1, 12, "l"), a.rect(W - 2, 4, W - 1, 12, "d")
    if not shut:
        a.rect(1, 14, W - 2, foot, "n"), a.rect(1, foot - 4, W - 2, foot, "b"), a.rect(1, foot - 5, W - 2, foot - 5, "a")
        for x in range(2, W - 3, 3):
            a.rect(x, foot - 3 + x % 4, x + 1, foot - 3 + x % 4, "c")
    a.rect(0, 13, W - 1, 14, "l"), a.rect(0, 15, W - 1, 15, "d")
    for x in bars:
        if shut or not 7 < x < 22:
            a.rect(x, 15, x, foot, "l"), a.rect(x + 1, 15, x + 1, foot, "d")
    a.rect(0, foot, W - 1, foot + 1, "m"), a.rect(0, foot + 1, W - 1, foot + 1, "d"), a.rect(0, foot + 2, W - 1, foot + 2, "K")
    a.rect(0, 13, 0, foot + 1, "m"), a.rect(W - 1, 13, W - 1, foot + 1, "d")
    if shut:
        a.on(bars[-2] + 2 if w == 2 else bars[-2] - 2, foot - 11 if w == 2 else foot - 18, ".YGGG. .Y..G. YYYYYG YGKKGb YGKKGb GGGGGb")
    else:
        for k in range(9):                                       # the door, swung out towards you
            x, y = 22 + k, 14 + k // 2
            a.put(x, y, "l"), a.put(x, y + 1, "d"), a.put(x, y + 13, "l")
            if k in (0, 4, 8):
                a.rect(x, y + 1, x, y + 13, "l")
    return a


def vault():
    """a round door as thick as your arm. Flat matte steel: one tone to each face, one shadow"""
    a = Piece(3, 3, 12)
    a.rect(0, 0, 47, 47, "d"), a.rect(0, 0, 47, 3, "m"), a.rect(0, 4, 47, 4, "K"), a.rect(0, 47, 47, 47, "K")

    def disc(cx, cy, r, c):
        for y in range(48):
            for x in range(48):
                if math.hypot(x - cx, y - cy) <= r:
                    a.put(x, y, c)
    disc(25.5, 27.5, 19.6, "K"), disc(23.5, 24.5, 20.2, "K")     # the hole, and the door's shadow
    for k in (4, 3, 2, 1):
        disc(23.5, 26 - k, 18.4, "l")                            # its edge, seen from above
    disc(23.5, 26, 18.4, "m"), disc(23.5, 26, 12.4, "d"), disc(23.5, 25, 11.6, "l")
    for k in range(8):
        t = (k + .5) * math.pi / 4
        a.rect(int(23.5 + 15.4 * math.cos(t)), int(26 + 15.4 * math.sin(t)), int(23.5 + 15.4 * math.cos(t)) + 1, int(26 + 15.4 * math.sin(t)) + 1, "d")
    for y in (17, 31):                                           # hinges
        a.rect(2, y, 8, y + 3, "m"), a.rect(2, y + 4, 8, y + 4, "K")
    arms = {(int(23.5 + q / 2 * math.cos(t)) + i, int(24 + q / 2 * math.sin(t)) + j) for t in (k * math.pi * 2 / 3 - math.pi / 2 for k in range(3)) for q in range(19)
            for i in (0, 1) for j in (0, 1)}
    hub = {(20 + x, 21 + y) for x, y in oval(8, 8)}
    for x, y in arms | hub:
        a.put(x, y + 1, "m")
    for x, y in arms | hub:
        a.put(x, y, "G" if (x, y + 1) in arms | hub else "b")
    for x, y in oval(4, 4):
        a.put(22 + x, 22 + y, "Y")
    a.rect(37, 8, 45, 13, "n"), a.rect(39, 10, 40, 11, "R"), a.rect(42, 10, 43, 11, "H")
    return a


def safe():
    a = Piece(1, 2, 12)
    st = Stage(a, 0)
    m = box(st, 0, 15, 19, 29, 1, 16, "l", lambda x, z, f: "d" if f == "r" else "m", 1)
    a.drop(m, 4)
    a.rect(2, 15, 13, 26, "d"), a.rect(3, 16, 12, 25, "m"), a.rect(2, 15, 13, 15, "K"), a.rect(2, 15, 2, 26, "K"), a.rect(3, 16, 12, 16, "l")
    a.dim({(x + 5, y + 18) for x, y in oval(6, 6)})
    for x, y in oval(6, 6):
        a.put(4 + x, 17 + y, "n" if (x, y) in ring(oval(6, 6)) else "W")
    a.put(6, 18, "R"), a.put(6, 19, "R"), a.put(7, 20, "l")
    a.draw(11, 18, "Y G G b"), a.rect(1, 29, 3, 29, "K"), a.rect(12, 29, 14, 29, "K")
    a.rect(14, 17, 15, 18, "K"), a.rect(14, 23, 15, 24, "K")
    return a.edge()


def money():
    a = Piece(3, 2, 12)
    st = Stage(a, 0)
    feet = box(st, 3, 7, 25, 29, 0, 5, "a", "bba", 1) | box(st, 40, 44, 25, 29, 0, 5, "a", "baa", 1)
    top = box(st, 0, 47, 12, 30, 4, 8, "c", lambda x, z, f: "a" if z == 4 or f == "r" else "b", 1, lip="c", lit="b")
    a.drop(feet | {(x, y - 1) for x, y in top}, 4)

    def block(x, y, w, dep, h, t, side, dark):
        """a thing on the table: its base row y, w wide, dep deep, h high"""
        a.dim({(i, j) for i in range(x + 1, x + w + 2) for j in range(y - dep + 2, y + 2)} - {(i, j) for i in range(x, x + w) for j in range(y - dep - h + 1, y + 1)})
        a.rect(x, y - dep - h + 1, x + w - 1, y - h, t), a.rect(x, y - h + 1, x + w - 1, y, side), a.rect(x + w - 1, y - h + 1, x + w - 1, y, dark)

    def notes(x, y, n):
        block(x, y, 9, 5, 2 * n, "j", "H", "h")
        a.rect(x, y - 2 * n - 4, x + 8, y - 2 * n - 4, "H"), a.rect(x + 8, y - 2 * n - 4, x + 8, y - 2 * n, "H")
        for k in range(n):
            a.rect(x, y - 2 * k, x + 8, y - 2 * k, "h")
        a.rect(x + 3, y - 2 * n - 4, x + 5, y - 2 * n, "W"), a.rect(x + 3, y - 2 * n + 1, x + 5, y, "l")
        a.draw(x + 1, y - 2 * n - 2, "h"), a.draw(x + 7, y - 2 * n - 2, "h")
    notes(3, 13, 2), notes(14, 13, 3), notes(4, 20, 2), notes(15, 20, 1)
    block(26, 14, 12, 5, 6, "l", "m", "d")                       # the machine that counts, notes in its hopper
    a.rect(28, 3, 35, 7, "d"), a.rect(29, 2, 34, 6, "j"), a.rect(29, 2, 34, 2, "H"), a.rect(31, 2, 32, 6, "W")
    a.rect(27, 10, 32, 12, "n"), a.rect(28, 11, 30, 11, "H"), a.rect(34, 10, 35, 11, "R"), a.rect(27, 13, 36, 13, "d")

    def bar_(x, y):
        a.on(x, y, "YYYYYG YGGGGb bbbbbb")
    bar_(27, 18), bar_(34, 18), bar_(30, 16)
    for x, n in ((40, 3), (43, 2)):
        for k in range(n):
            a.on(x, 12 - 2 * k if x == 40 else 16 - 2 * k, ".YY. YGGb GGGb .bb.")
    return a.edge()


# ------------------------------------------------------------------ the office
def desk():
    """five blocks wide, seen from the front: the drawers are on the tycoon's side. What's on it faces whoever sits behind"""
    a = Piece(5, 2, 10)
    st = Stage(a, 0)
    foot = box(st, 3, 76, 18, 30, 0, 12, "a", lambda x, z, f: "a" if f == "r" or z < 2 else "b", 2)
    box(st, 0, 79, 14, 31, 12, 15, "b", lambda x, z, f: "a" if f == "r" or z == 12 else "c" if z == 14 else "b", 2, lit="c")
    a.drop(foot, 5)
    a.rect(4, 20, 75, 20, "a")                                   # the shadow of the top
    for x0, x1 in ((7, 25), (54, 72)):                           # plain panels, and a gold crest between them
        a.rect(x0, 22, x1, 27, "a"), a.rect(x0, 27, x1, 27, "c"), a.rect(x1, 22, x1, 27, "c"), a.rect(x0 + 2, 23, x1 - 2, 26, "b"), a.rect(x0 + 2, 23, x1 - 2, 23, "c")
    a.rect(29, 21, 50, 28, "a"), a.rect(29, 28, 50, 28, "c"), a.rect(50, 21, 50, 28, "c")
    a.draw(35, 21, ".gG....Gg. .GYG..GGg. .GYYYGGGg. .GKYYGKGg. .GYYGGGGg. ..gGGGgg..")
    a.rect(26, 3, 53, 10, "f"), a.rect(27, 4, 52, 9, "F"), a.rect(27, 3, 52, 3, "K"), a.rect(26, 11, 53, 11, "g")
    a.on(33, 3, "WWWWWWWWWWWW WKKsKKKsKKsW WWWWWWWWWWWs WsKKKsKKsWWs WWWWWWWWWWWs ssssssssssss", 1, 1), a.on(47, 4, "..R .R. K..", 1, 1)
    a.on(31, 13, "YYYYYYYYYYYYYYYYYY GaaaGaaGaaaGaaaGGg gggggggggggggggggg", 1, 0)                       # his name, for visitors
    a.on(6, 0, "..FFFFFF.. .FWFFFFFf. FFFFFFFFff FffffffffK ....GG.... ....Gg.... ....Gg.... ...YGGg... ..YGGGGg.. ...gggg...", 2, 1)
    a.on(59, 3, "KKK..KKK KnnNNnnK .KnNNnK. .nnnnnn. nnnnnnnn nnnnnnnK KKKKKKKK", 2, 1)
    chips(a, 20, 11, "R", "r", 2), chips(a, 70, 10, "G", "g", 3), chips(a, 71, 12, "W", "s", 1)
    return a.edge()


def chair():
    """back, seat and arms, each with a top"""
    a = Piece(1, 2, 11)
    st = Stage(a, 0)
    feet = box(st, 4, 11, 26, 30, 0, 2, "G", lambda x, z, f: "g" if z == 0 or x > 8 else "G", 1)
    seat = box(st, 2, 13, 23, 29, 3, 8, "V", lambda x, z, f: "u" if z == 3 else "v", 1)
    box(st, 2, 13, 19, 22, 3, 21, "w", lambda x, z, f: "v" if x > 11 else "V", 1)
    for x0, x1, t in ((0, 2, "w"), (13, 15, "V")):
        box(st, x0, x1, 21, 29, 4, 12, t, "vvv" if x0 == 0 else "uuu")
    a.drop(feet | {(x, y - 1) for x, y in seat}, 4)
    for x, y in ((6, 9), (9, 9)):      # buttons pulled into the leather, in staggered rows
        a.rect(x, 5, x, 13, "v")
    a.rect(2, 4, 13, 4, "v"), a.rect(3, 14, 12, 14, "u")
    a.rect(3, 15, 12, 20, "V"), a.rect(4, 16, 8, 17, "w"), a.rect(3, 15, 3, 20, "v"), a.rect(12, 15, 12, 20, "v"), a.rect(3, 21, 12, 21, "u")
    for x in (0, 13):                                            # the arms: rolled tops, brass at the front
        a.rect(x, 9, x + 2, 17, "V"), a.rect(x, 9, x + 1, 16, "w"), a.rect(x + 2, 9, x + 2, 17, "v"), a.rect(x, 17, x + 2, 17, "G"), a.put(x + 2, 17, "g")
    a.rect(13, 18, 15, 25, "u"), a.rect(0, 18, 1, 25, "v"), a.rect(2, 18, 2, 25, "u")
    return a


def frame(a, x0, y0, x1, y1, deep):
    """a picture frame: lit top and left, its own shade falling on the picture"""
    a.rect(x0, y0, x1, y1, "G"), a.rect(x0, y0, x1, y0 + 1, "Y"), a.rect(x0, y0, x0, y1, "Y"), a.rect(x1, y0 + 1, x1, y1, deep), a.rect(x0, y1, x1, y1, deep)
    a.rect(x0 + 2, y0 + 2, x1 - 2, y1 - 2, deep)
    a.hang(x0, y0, x1, y1)


def plans():
    a = Piece(3, 1, 12)
    frame(a, 0, 0, 47, 14, "b")
    a.rect(3, 3, 45, 12, "H"), a.rect(3, 3, 44, 11, "j"), a.rect(3, 3, 45, 3, "h")
    a.rect(6, 5, 15, 6, "W"), a.rect(6, 7, 15, 10, "m"), a.rect(15, 7, 15, 10, "d"), a.rect(16, 7, 17, 10, "H")   # the resort, roof and front
    for x in range(7, 15, 2):
        a.rect(x, 8, x, 9, "n")
    a.rect(21, 4, 43, 11, "m"), a.rect(21, 4, 43, 4, "d"), a.rect(18, 4, 19, 11, "c"), a.rect(19, 4, 19, 11, "b")
    for x in range(22, 43, 3):
        a.rect(x, 5, x, 6, "W"), a.rect(x, 9, x, 10, "W")
    a.draw(27, 5, "R...R .R.R. ..R.. .R.R. R...R".replace(".", "m"))
    return a


def portrait():
    """Tycoon Lee: the Panama hat, the moustache, the linen suit and jade tie"""
    a = Piece(1, 1, 10)
    frame(a, 1, 0, 14, 15, "g")
    a.rect(3, 3, 12, 13, "N"), a.rect(3, 3, 12, 3, "n"), a.rect(3, 3, 3, 13, "n")
    a.draw(4, 4, "..WWWs.. ..FFFf.. WWWWWWss .cKccKb. .cWWWWb. ..sWWs.. .WWFFWs. WWWFFWWs WWWWfWss WWWWfWss")
    return a


def doors():
    """padded, and set back in a gilt frame"""
    a = Piece(2, 2, 11)
    a.rect(0, 0, 31, 31, "G"), a.rect(0, 0, 31, 2, "Y"), a.rect(0, 3, 31, 3, "g"), a.rect(0, 3, 0, 31, "Y"), a.rect(31, 3, 31, 31, "g"), a.rect(2, 4, 29, 31, "g")
    a.hang(0, 3, 31, 28)
    for s in (0, 1):
        x0 = 3 + 13 * s
        for y in range(4, 31):
            for x in range(x0, x0 + 13):
                u, v = (x - x0 - 6 + y - 7) % 8, (x - x0 - 6 - y + 7) % 8
                c = "Y" if u == 0 and v == 0 else "v" if u == 0 or v == 0 else "w" if u == 1 and v in (3, 4, 5) else "v" if u == 7 or v == 1 and u > 5 else "V"
                if y < 6 or (x == x0 and s == 0):
                    c = "u"                                       # under the lintel
                elif x in (x0, x0 + 12):
                    c = "v" if x == x0 else "u"
                a.put(x, y, c)
    a.rect(3, 30, 28, 30, "u"), a.rect(0, 31, 31, 31, "g"), a.rect(2, 31, 29, 31, "G")
    for x in (12, 18):
        a.dim({(x + 2, y) for y in range(17, 25)}), a.rect(x, 16, x + 1, 23, "G"), a.rect(x, 16, x, 21, "Y"), a.rect(x, 23, x + 1, 23, "g")
    return a


# ------------------------------------------------------------------ floors and walls
def concrete():
    a = Piece(1, 1, 12)
    a.rect(0, 0, 15, 15, "d"), a.rect(0, 15, 15, 15, "K"), a.rect(15, 0, 15, 15, "K")
    a.put(4, 6, "K"), a.put(5, 6, "K"), a.put(10, 11, "K")
    return a


def panel(pipe=False):
    a = Piece(1, 2, 12)
    a.rect(0, 0, 15, 3, "d"), a.rect(0, 0, 15, 0, "K"), a.rect(0, 3, 15, 3, "m"), a.rect(0, 4, 15, 4, "K")        # the top of the wall
    a.rect(0, 5, 15, 26, "m"), a.rect(0, 5, 15, 6, "d"), a.rect(0, 7, 0, 26, "l"), a.rect(15, 5, 15, 26, "d")
    a.rect(0, 26, 15, 26, "d"), a.rect(0, 27, 15, 28, "m"), a.rect(0, 27, 15, 27, "l"), a.rect(0, 29, 15, 30, "d"), a.rect(0, 31, 15, 31, "K")
    for x, y in ((3, 9), (3, 23), (11, 9), (11, 23)):
        a.put(x, y, "d")
    if pipe:
        for y, c in zip(range(12, 20), "bccbbadd"):
            a.rect(0, y, 15, y, c)
        for y, c in zip(range(11, 19), "lllmmddK"):
            a.rect(6, y, 8, y, c)
        a.rect(9, 12, 9, 17, "a")
    return a


def rug(w=3, h=3):
    """a step quieter than what stands on it, with a pile you can see the edge of"""
    a = Piece(w, h, 11)
    for y in range(a.h):
        for x in range(a.w):
            e = min(x, y, a.w - 1 - x, a.h - 1 - y)
            low = a.h - 1 - y == e or a.w - 1 - x == e
            c = "u" if e == 0 and low else "g" if e == 0 else ("g" if e == 2 else "G") if e < 3 else "u" if e == 3 else "v"
            d = abs(x % 16 - 7.5) + abs(y % 16 - 7.5)
            if e > 3:
                c = "G" if d <= 2 and x % 16 + y % 16 < 15 else "g" if d <= 2 else "V" if d <= 4 else "v"
            a.px[y][x] = VELVET[c]
    return a


PIECES = dict(blackjack=blackjack, poker=poker, dice=dice, liars=liars, wheel=wheel, slot_on=slot, slot_win=lambda: slot("win"), slot_off=lambda: slot("off"), monitors=monitors,
              aquarium=aquarium, rope=rope, spade=lambda: neon("spade"), heart=lambda: neon("heart"), club=lambda: neon("club"), diamond=lambda: neon("diamond"), jackpot=jackpot,
              curtain=curtain, meowth=meowth, cashier=cashier, cashier_back=cashier_back, bar_shelf=bar_shelf, bar=bar, stool=stool, crate=crate, crate_plain=lambda: crate(False), cage=lambda: cage(True, 3, 3),
              cage_empty=lambda: cage(False), cage_back=lambda: cage_back(3, 3), vault=vault, safe=safe, money=money, desk=desk, chair=chair, plans=plans, portrait=portrait, doors=doors, rug=rug, concrete=concrete,
              panel=panel, pipe=lambda: panel(True))
