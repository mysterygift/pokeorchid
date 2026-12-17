"""Battle Resort's islet (layout B, the cove) as a real map: ground in the game's own blocks, pieces laid on top, what is solid and where the doors are.

The shape is layouts.layout_b's. What a drawing can get away with and a map can't is put right: the north shore is a belt of trees instead of grass
cut off at the sea, the cliffs on the coast rise out of the water, the waterfall is fed by a spring, and nobody can stroll round the back to the villa."""
import houses
import kit
import layouts as L
import mockups as m
from pack import GRASS, Piece, TOSA, near
from PIL import Image, ImageOps

TP, VV, SL, PN = L.TP, L.VV, L.SL, L.PN
MISC, WHITE, LAMP, GREY, POOL, PALACE, GRAVEL = 6, 7, 8, 9, 10, 11, 12
zero = (248, 184, 56)                                             # never drawn: the lamplight that lit windows turn to at night
cols = lambda im: {p[:3] for _, p in im.convert("RGBA").getcolors(99999) if p[3]}

PARASOL_COLS = sorted(cols(L.PARASOL[0]) | cols(L.PARASOL[1]) | cols(L.PARASOL[2]))
MISC_COLS = PARASOL_COLS + [(205, 65, 65), (131, 82, 65), (205, 156, 115), (90, 139, 230)]


def reduce(im, palette):
    o = im.convert("RGBA")
    px, seen = o.load(), {}
    for y in range(o.height):
        for x in range(o.width):
            if px[x, y][3]:
                c = px[x, y][:3]
                seen.setdefault(c, near(c, palette))
                px[x, y] = seen[c] + (255,)
    return o


def palace():
    """the Battle Palace out of its own tiles. The flowers round it are General's, so they go back on the ground: -> picture, its squares of flowers"""
    import struct
    raw = struct.unpack("<%dH" % (56 * 44), open("dev_scripts/battle_resort/old_park.bin", "rb").read())
    p, im, bloom = m.pair("gTileset_BattleFrontierOutsideEast"), Image.new("RGBA", (176, 112)), []
    px = im.load()
    for y in range(7):
        for x in range(11):
            v = raw[(y + 23) * 56 + x + 22] & 1023
            es = p.meta(v)
            if y == 6 and not 4 <= x <= 6:
                continue
            if [e & 1023 for e in es[:4]] == [508, 509, 510, 511]:
                bloom.append((x, y))
            for q, e in enumerate(es):
                if e >> 12 == 2 or not e & 1023:
                    continue
                if e == 804:                                       # a hole: the dark of the doorway and the windows
                    px_ = [(a, b) for a in range(8) for b in range(8)]
                    for a, b in px_:
                        px[x * 16 + q % 2 * 8 + a, y * 16 + q % 4 // 2 * 8 + b] = HOLE + (255,)
                    continue
                t, c = p.tile(e & 1023), p.pal(e >> 12)
                for b in range(8):
                    for a in range(8):
                        k = t[7 - b if e & 0x800 else b][7 - a if e & 0x400 else a]
                        if k:
                            px[x * 16 + q % 2 * 8 + a, y * 16 + q % 4 // 2 * 8 + b] = tuple(c[k]) + (255,)
    return im, bloom


HOLE = (49, 41, 66)
PALACE_PIC, BLOOM = palace()
PALACE_COLS = [tuple(c) for c in m.pair("gTileset_BattleFrontierOutsideEast").pal(12)[1:15]] + [HOLE]                     # its last slot was grass
MAPLE = reduce(L.MAPLE, PALACE_COLS)                                # the red trees share the palace's reds


def canvas(cv, pal, cells, beh=None):
    p = Piece(cv.name, cv.image(), cells, (pal,), cv.shade)
    p.beh = beh or {}
    return p


def cells_of(cv, over_rows=1, over_max=170):
    """solid wherever the building stands. Its topmost squares are only the edge of the roof, so people can walk behind them"""
    out = []
    for cy in range(cv.ch):
        row = ""
        for cx in range(cv.cw):
            n = sum(bool(cv.px[cy * 16 + j][cx * 16 + i]) for j in range(16) for i in range(16))
            row += " " if not n else "^" if cy < over_rows and n <= over_max else "#" if n > 20 else " "
        out.append(row)
    return out


def put(rows, x, y, ch):
    rows[y] = rows[y][:x] + ch + rows[y][x + 1:]


def house(tone):
    cv = houses.house(tone, tone == "grey")
    c = cells_of(cv)
    c[7] = "......."                                              # the step, and the house's shade
    put(c, 3, 6, "D")
    return canvas(cv, WHITE if tone == "white" else GREY, c)


IMPASSABLE_SOUTH = None                                           # filled in by install_resort from the game's headers


def villa():
    cv = houses.villa()
    c = cells_of(cv)
    c[7] = "##" + "." * 11                                        # the deck along the front: the step is the only way on to it
    c[8] = "." * 13
    put(c, 6, 6, "D")
    return canvas(cv, WHITE, c, {(x, 7): IMPASSABLE_SOUTH for x in range(2, 13) if x != 6})


def pool():
    cv = houses.pool()
    c = ["######" + "#.#"] * 5 + [".......#."]
    c[5] = "........."
    return canvas(cv, POOL, c, {(x, 5): IMPASSABLE_SOUTH for x in range(9) if x not in (3, 4)})


WHITE_, GREY_ = house("white"), house("grey")
PAL_ = Piece("palace", reduce(PALACE_PIC, PALACE_COLS), ["###########"] * 6 + ["    #D#    "], (PALACE,))
LANTERN = Piece("lantern", L.LANTERN, ["^", "#"], (LAMP,))
MAPLE_ = Piece("maple", MAPLE, ["^^", "##", "##"], (PALACE,))
PARASOL = [Piece("parasol", i, ["^^", "##"], (MISC,)) for i in L.PARASOL]
TABLE = [Piece("table", reduce(i, MISC_COLS), ["^^", "##"], (MISC,)) for i in L.TABLE]
YACHT = Piece("yacht", reduce(L.YACHT, MISC_COLS), ["###", "###"], (MISC, 4))
BENCH = Piece("bench", L.BENCH, ["###"], (2,))


def flat(name, im, pals):
    return Piece(name, im, ["."], pals)


def cobble(g, x, y, pal=WHITE):
    o = lambda i, j: not (0 <= x + i < len(g[0]) and 0 <= y + j < len(g)) or g[y + j][x + i] not in "cS"
    col = 0 if o(-1, 0) and not o(1, 0) else 2 if o(1, 0) and not o(-1, 0) else 1
    row = 0 if o(0, -1) and not o(0, 1) else 2 if o(0, 1) and not o(0, -1) else 1
    im = L.cut(m.meta(520 + row * 8 + col, TP))
    return flat("cobble", reduce(im, [(230, 230, 238), (205, 205, 222), (255, 255, 255)]), (pal,))


GRAVEL_COLS = [tuple(c) for c in m.pair(VV).pal(8)[1:]]


def gravel(g, x, y):
    o = lambda i, j: g[y + j][x + i] != "r"
    t = 614 if o(0, -1) and (o(1, 0) or o(-1, 0)) else 667 if o(0, 1) and (o(1, 0) or o(-1, 0)) else 613 if o(0, -1) else 666 if o(0, 1) else 644 if o(1, 0) or o(-1, 0) else 641
    im = L.cut(m.meta(t, VV))
    if o(-1, 0) and t in (614, 667, 644):
        im = ImageOps.mirror(im)
    return flat("gravel", reduce(im, GRAVEL_COLS + [(65, 180, 131)]), (GRAVEL,))


def rock(size):
    rows = L.ROCK[size]
    im = Image.new("RGBA", (32, 32))
    for j, r in enumerate(rows):
        for i, t in enumerate(r):
            im.paste(m.meta(t, VV), (i * 16, j * 16))
    return Piece("rock", reduce(im, GRAVEL_COLS), ["##", "##"], (GRAVEL,))


STONE = flat("stone", reduce(L.cut(m.meta(583, VV)), GRAVEL_COLS), (GRAVEL,))
G3, SOLID = 3 << 12, 1 << 10


class Map:
    """k: a letter for every square. fix: squares whose block is named outright. pieces: (Piece, x, y) in pixels"""

    def __init__(self, w, h, deck_posts=True):
        self.w, self.h = w, h
        self.k = [["w"] * w for _ in range(h)]
        self.fix, self.flat, self.pieces, self.people = {}, [], [], []

    def box(self, ch, x0, y0, x1, y1):
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                self.k[y][x] = ch

    def at(self, x, y):
        return self.k[min(max(y, 0), self.h - 1)][min(max(x, 0), self.w - 1)]

    def put(self, p, x, y):
        self.pieces.append((p, int(x * 16), int(y * 16)))

    def tree(self, x, y):
        """one of the round trees, on its own: its crown shows over people"""
        for j, row in enumerate(((462 | G3, 463 | G3), (468 | SOLID, 469 | SOLID), (476 | SOLID, 477 | SOLID))):
            for i, v in enumerate(row):
                if j == 0 and self.fix.get((x + i, y), (0,))[0] & 1023 in (476, 477):
                    v = 484 + i | SOLID
                self.fix[x + i, y + j] = (v & 1023, v & ~1023)

    def belt(self, x0, x1, y, n=1):
        """a belt of trees n deep along a north shore: its crowns stand against the sea"""
        for x in range(x0, x1 + 1):
            s = (x - x0) % 2
            if self.at(x, y - 1) == "w" and (x, y - 1) not in self.fix:
                self.fix[x, y - 1] = 502 + s, None
            elif (x, y - 1) not in self.fix:
                self.fix[x, y - 1] = 462 + s, G3
            for r in range(n * 2):
                self.fix[x, y + r] = (468, 484)[r % 2] + s - (8 if r == n * 2 - 1 else 0), SOLID

    def terrace(self, cols_, face, top, carry=()):
        """higher ground. cols_: (x0, x1, last row of the flat). Its cliff stands `face` rows below that"""
        bot = {x: b for x0, x1, b in cols_ for x in range(x0, x1 + 1)}
        F = {(x, y) for x, b in bot.items() for y in range(top(x), b + face + 1)}
        for x, b in bot.items():
            for y in range(top(x), b + face + 1):
                l, r, last = (x - 1, y) in F, (x + 1, y) in F, y == b + face
                wl, wr = self.at(x - 1, y) == "w", self.at(x + 1, y) == "w"
                self.fix.pop((x, y), None)
                if y > b:
                    on = self.at(x, y + 1) != "w" and x in carry
                    t = (378 if wl and (on or not last) else 120 if last else 112) if not l else (380 if wr and (on or not last) else 122 if last else 114) if not r else 121 if last else 124
                elif not l:
                    t = 378 if wl else 112
                elif not r:
                    t = 380 if wr else 114
                elif y > bot[x - 1]:
                    t = 137 if y == bot[x - 1] + 1 else 123
                elif y > bot[x + 1]:
                    t = 116 if y == bot[x + 1] + 1 else 125
                else:
                    continue
                self.fix[x, y] = t, SOLID

    def steps(self, x, y0, y1):
        for y in range(y0, y1 + 1):
            self.fix[x, y], self.fix[x + 1, y] = (175, G3), (207, G3)

    def ground(self):
        g = [[1] * self.w for _ in range(self.h)]
        a, look = self.at, {}
        for y in range(self.h):
            for x in range(self.w):
                c = self.k[y][x]
                if (x, y) in self.fix:
                    v, how = self.fix[x, y]
                    g[y][x] = v if how is None else (v, how)
                    continue
                if c == "w" or c == "B":
                    dry = lambda i, j: a(x + i, y + j) not in "wBb" and 0 <= x + i < self.w and 0 <= y + j < self.h and self.fix.get((x + i, y + j), (0,))[0] not in (378, 380) and a(x + i, y + j) != "s"
                    n, l, r = dry(0, -1), dry(-1, 0), dry(1, 0)
                    g[y][x] = 392 if n and l else 394 if n and r else 393 if n else 400 if l else 402 if r else 408 if dry(-1, -1) else 410 if dry(1, -1) else 368
                elif c == "s":
                    w = lambda i, j: a(x + i, y + j) == "w"
                    col = 0 if w(-1, 0) else 2 if w(1, 0) else 1
                    row = 0 if w(0, -1) else 2 if w(0, 1) else 1
                    v = 283 + row * 8 + col
                    if v == 292:
                        v = 325 if w(-1, 1) else 326 if w(1, 1) else 317 if w(-1, -1) else 318 if w(1, -1) else 292
                    if v == 292:                                  # where the beach meets the grass
                        e = lambda i, j: a(x + i, y + j) in ".r"
                        col = 0 if e(-1, 0) else 2 if e(1, 0) else 1
                        row = 0 if e(0, -1) else 2 if e(0, 1) else 1
                        v = 280 + row * 8 + col if (col, row) != (1, 1) else 292
                    g[y][x] = v
                elif c == "b":
                    o = lambda i, j: 0 <= y + j < self.h and 0 <= x + i < self.w and a(x + i, y + j) != "b"
                    g[y][x] = (984 if o(0, -1) else 990 if o(0, 1) else 987) + (0 if o(-1, 0) else 2 if o(1, 0) else 1), G3
        return g

    def lay(self):
        """the pieces in drawing order: what lies flat, then by the foot of each"""
        low = []
        for y in range(self.h):
            for x in range(self.w):
                c = self.k[y][x]
                if c in "cS" and (x, y) not in self.fix:
                    low.append((cobble(self.k, x, y), x * 16, y * 16))
                elif c == "r":
                    low.append((gravel(self.k, x, y), x * 16, y * 16))
                elif c == "B":
                    low.append((POSTS[x % 3], x * 16, y * 16))
        return low + self.flat + sorted(self.pieces, key=lambda t: (t[2] + t[0].im.height - (12 if t[0].shade else 0), t[1]))


def post(i):
    p = Piece("posts", L.cut(m.meta(994 + i, TP)), ["#"], (2,))
    return p


POSTS = [post(i) for i in range(3)]


def islet():
    r = Map(66, 64)
    land = lambda rows, ch=".": [r.box(ch, x0, y0, x1, y1) for y0, y1, x0, x1 in rows]
    land([(2, 3, 7, 28), (2, 3, 49, 60), (4, 35, 5, 62), (36, 39, 7, 62), (40, 41, 7, 61), (42, 44, 33, 61), (45, 51, 38, 60)])
    land([(39, 41, 14, 25), (42, 43, 9, 25), (44, 44, 11, 22), (45, 45, 13, 18), (42, 45, 33, 39), (46, 50, 36, 41), (51, 53, 38, 57), (54, 55, 41, 54), (56, 56, 43, 49)], "s")
    r.box("w", 29, 18, 31, 43)
    # cliffs, from the beach up
    r.terrace([(32, 40, 36), (41, 49, 38), (50, 62, 37)], 2, lambda x: 25 if x < 47 else 29)
    r.terrace([(32, 38, 20), (39, 46, 22), (47, 62, 25)], 3, lambda x: 12 if x < 47 else 17, (32, 62))
    r.terrace([(47, 50, 12), (51, 62, 13)], 3, lambda x: 4, (62,))
    r.terrace([(5, 12, 21), (13, 21, 23), (22, 28, 20)], 5, lambda x: 6 if x < 28 else 12)
    for y in (*range(12, 17), *range(26, 29)):                    # two terraces meet here: the upper one's side is wall enough
        r.fix.pop((46, y), None)
    for y in range(4, 12):                                        # the spring stands level with the villa's hill and the town's upper terrace
        for x in (27, 28, 32):
            r.fix.pop((x, y), None)
    for y in range(6, 12):
        for i in range(3):
            r.fix[29 + i, y] = ((176, 177, 178) if y == 6 else (184, 161, 186))[i], None
    for i in range(3):
        for y in range(12, 18):
            r.fix[29 + i, y] = 179 if y == 12 else 193 if y == 17 else 185, None
    # the north shore
    r.belt(5, 6, 4), r.belt(7, 28, 2), r.belt(49, 60, 2), r.belt(29, 48, 4), r.belt(61, 62, 4)
    r.belt(33, 46, 6), r.belt(33, 36, 8), r.belt(43, 46, 8), r.belt(33, 34, 10), r.belt(27, 28, 5)
    # ways
    for b in ((43, 41, 44, 56), (43, 51, 51, 52), (24, 40, 44, 41), (24, 26, 25, 41), (37, 35, 54, 36), (43, 35, 44, 38), (48, 29, 49, 36), (36, 20, 49, 21), (48, 16, 49, 25), (48, 24, 55, 25),
              (48, 11, 55, 12), (24, 18, 25, 20)):
        r.box("c", *b)
    r.steps(43, 39, 40), r.steps(48, 26, 28), r.steps(48, 13, 15), r.steps(24, 21, 25)
    for x in (29, 30, 31):
        r.k[40][x] = r.k[41][x] = "b"
        r.fix[x, 40], r.fix[x, 41] = (985, G3), (991, G3)
        r.k[42][x] = "B"
    r.box("r", 8, 15, 23, 18)
    r.flat += [(STONE, x * 16, y * 16) for x, y in ((23, 17), (22, 17), (21, 16), (19, 16), (18, 15), (16, 15), (14, 14), (13, 14))]
    # buildings
    r.put(villa(), 7, 5), r.put(pool(), 20, 9)
    r.put(WHITE_, 51, 3)
    r.put(GREY_, 34, 12), r.put(WHITE_, 41, 13), r.put(PAL_, 50, 18)
    for x, y in BLOOM:
        r.fix[50 + x, 18 + y] = 4, SOLID
    r.put(WHITE_, 34, 27), r.put(GREY_, 41, 27), r.put(WHITE_, 51, 27)
    r.put(GREY_, 48, 43)
    r.put(rock("big"), 17, 17), r.put(rock("small"), 10, 16)
    r.box("r", 40, 46, 42, 50), r.put(rock("small"), 40, 47)
    for t in ((7, 30), (10, 28), (8, 35), (12, 32), (18, 30), (15, 29), (12, 36), (27, 28), (21, 33), (27, 33), (18, 36), (5, 27), (9, 39), (59, 30), (58, 34), (56, 42), (57, 47), (59, 18), (32, 24)):
        r.tree(*t)
    for t in ((6, 17), (45, 10), (22, 28), (59, 8), (46, 45)):
        r.put(MAPLE_, *t)
    for x, y in ((8, 14), (20, 20), (23, 27), (26, 39), (28, 39), (42, 43), (50, 34), (47, 24), (47, 11), (42, 53), (45, 54), (33, 22)):
        r.put(LANTERN, x, y - 1)
    for x0, x1, y in ((10, 12, 21), (14, 17, 22), (28, 28, 8), (56, 59, 13), (40, 42, 22), (35, 36, 36), (51, 53, 37)):
        for x in range(x0, x1 + 1):
            r.fix[x, y - 1], r.fix[x, y] = (14, SOLID), (22, SOLID)
    for x, y in ((18, 23), (19, 23), (20, 23), (33, 20), (34, 19), (45, 22), (46, 22), (41, 37), (45, 38), (46, 38), (55, 37), (27, 18), (27, 19), (7, 20)):
        r.fix[x, y] = 4, G3
    for x, y in ((45, 49), (35, 20), (42, 37), (47, 50)):        # signs: the resort, the inn, the Exchange Corner, the café
        r.fix[x, y] = 3, SOLID
    r.put(TABLE[0], 53, 50)
    r.box("b", 2, 42, 9, 43)
    for x in range(2, 9):
        r.k[44][x] = "B"
    r.put(YACHT, 2, 40)
    r.box("b", 43, 57, 46, 63)
    for x, y, i in ((34, 43, 0), (18, 41, 1)):
        r.put(PARASOL[i], x, y)
    return r


# ------------------------------------------------------------------ the boardwalk
SHADE_PAL, FOOD1, FOOD2, FOOD3, SAIL = 6, 7, 9, 10, 11             # gTileset_ResortBoardwalk's own slots; the lantern (8) and gravel (12) match the resort's
PNP = m.pair(PN)
ROUTE_PALS = {SHADE_PAL: [tuple(c) for c in m.pair(SL).pal(11)[1:]], FOOD1: [tuple(c) for c in PNP.pal(8)[1:]], FOOD2: [tuple(c) for c in PNP.pal(9)[1:]],
              FOOD3: [tuple(c) for c in PNP.pal(10)[1:]], SAIL: sorted(cols(L.YACHT))}
STALLS = [Piece("stall", i, ["^^^", "###", "###", "###"], (FOOD1, FOOD2, FOOD3, 2)) for i in L.STALL]
ROUTE_PARASOL = [Piece("parasol", i, ["^^", "##"], (SHADE_PAL,)) for i in L.PARASOL]
ROUTE_TABLE = [Piece("table", i, ["^^", "##"], (FOOD1, FOOD2)) for i in L.TABLE]
ROUTE_YACHT = Piece("yacht", L.YACHT, ["###", "###"], (SAIL,))


def route():
    """layouts.route, with Corral City's wood carried on down the coast, so the town's east side doesn't end at a straight edge of water"""
    r = Map(58, 58)
    for y0, y1, x0, x1 in ((3, 29, 0, 3), (30, 39, 0, 5), (36, 39, 0, 7)):
        r.box(".", x0, y0, x1, y1)
    r.box("s", 0, 40, 7, 43)
    r.box("s", 13, 9, 22, 18), r.box("s", 15, 7, 21, 20)              # the sandbar
    r.box(".", 16, 10, 19, 16)
    r.belt(0, 3, 3, 14)
    r.belt(0, 1, 31, 2), r.tree(4, 29)
    for t in ((2, 34), (6, 35), (3, 37)):
        r.tree(*t)
    for x0, y0, x1, y1 in ((8, 40, 22, 43), (18, 35, 27, 47), (27, 44, 46, 46), (44, 34, 47, 46), (24, 22, 27, 35), (24, 22, 40, 25), (38, 19, 51, 34), (43, 8, 46, 19),
                           (34, 8, 46, 11), (34, 0, 37, 8), (21, 19, 27, 20), (24, 21, 27, 21), (21, 47, 23, 54), (52, 26, 55, 27), (47, 10, 53, 11)):
        r.box("b", x0, y0, x1, y1)
    for y in range(r.h - 1):
        for x in range(r.w):
            if r.k[y][x] == "b" and r.k[y + 1][x] == "w":
                r.k[y + 1][x] = "B"
    r.box("r", 43, 25, 46, 27)
    r.put(rock("small"), 44, 25)
    r.put(STALLS[0], 19, 34), r.put(STALLS[1], 23, 34)
    for i, (x, y) in enumerate(((19, 44), (25, 43), (39, 20), (48, 20), (39, 30), (49, 30))):
        r.put(ROUTE_TABLE[i % 2], x, y)
    for x, y, i in ((16, 17, 1), (20, 13, 0), (14, 11, 2)):
        r.put(ROUTE_PARASOL[i], x, y)
    for x, y in ((24, 30), (27, 30), (38, 19), (51, 19), (43, 14), (46, 14), (34, 44), (40, 44)):
        r.put(LANTERN, x, y - 1)
    for t in ((18, 9), (16, 12)):
        r.tree(*t)
    for x, y in ((5, 36), (1, 38), (19, 14), (18, 16)):
        r.fix[x, y] = 4, G3
    r.fix[7, 39], r.fix[7, 40] = (3, SOLID), (281, G3)            # the sign, and sand under it, not surf
    for x, y in ((53, 24), (53, 8), (15, 50), (9, 53), (52, 44), (25, 10)):
        r.put(ROUTE_YACHT, x, y)
    for x, y in ((30, 38), (39, 37), (33, 30), (50, 51), (11, 28), (27, 13), (31, 12), (9, 33)):
        r.put(BOULDER[(x + y) % 2], x, y)
    return r


def boulder(i):
    im = Image.new("RGBA", (16, 16))
    for q, e in enumerate(TOSA.meta(224 + i)[4:]):
        TOSA.render_entry(im, e, q % 2 * 8, q // 2 * 8, True)
    for x, y in ((x, y) for x in range(16) for y in range(16)):
        p = im.getpixel((x, y))
        if p[:3] in GRASS or p[:3] == (24, 164, 106) or not p[3]:
            im.putpixel((x, y), (0, 0, 0, 0))
    return Piece("boulder", im, ["#"], (3,))


BOULDER = [boulder(0), boulder(1)]
