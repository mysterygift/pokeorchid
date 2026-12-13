"""Original art for gTileset_ChanguAirport: runway and tarmac, painted markings, signs, airfield and terminal props.

Every piece is an Art canvas of RGB values (None = transparent) using only colours the tileset's palettes hold, so
build.py can find each 8x8 tile's palette by itself. House rules (.claude/skills/gen3-building-tiles): light from
the top left, no solid black outlines, tops of objects visible, no dithering."""


class Art:
    def __init__(self, w=16, h=16, fill=None):
        self.w, self.h, self.px = w, h, [[fill] * w for _ in range(h)]

    def put(self, x, y, c):
        if 0 <= x < self.w and 0 <= y < self.h:
            self.px[y][x] = c

    def rect(self, x0, y0, x1, y1, c):
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                self.put(x, y, c)
        return self

    def blit(self, o, ox=0, oy=0):
        for y in range(o.h):
            for x in range(o.w):
                if o.px[y][x] is not None:
                    self.put(ox + x, oy + y, o.px[y][x])
        return self

    def copy(self):
        return Art(self.w, self.h).blit(self)

    def hflip(self):
        a = Art(self.w, self.h); a.px = [r[::-1] for r in self.px]; return a

    def vflip(self):
        a = Art(self.w, self.h); a.px = self.px[::-1]; return a

    def turn(self):
        """transpose (horizontal piece -> vertical piece)"""
        a = Art(self.h, self.w); a.px = [list(r) for r in zip(*self.px)]; return a

    def text(self, x, y, s, c, font):
        for ch in s:
            g = font[ch]
            for j, row in enumerate(g):
                for i, v in enumerate(row):
                    if v == "#":
                        self.put(x + i, y + j, c)
            x += len(g[0]) + 1
        return self


def ascii_art(rows, cols):
    a = Art(len(rows[0]), len(rows))
    for y, r in enumerate(rows):
        assert len(r) == a.w, r
        for x, ch in enumerate(r):
            if ch != ".":
                a.px[y][x] = cols[ch]
    return a


SEGMENTS = {"0": "abcdef", "2": "abged", "3": "abgcd", "4": "fgbc", "5": "afgcd", "6": "afgedc", "7": "abc",
            "8": "abcdefg", "9": "abcdfg"}     # painted numerals, as a seven-segment display names its bars


def numeral(d, c):
    """16x16 runway numeral in straight strokes: each quarter is one of a few shapes, mirrored"""
    a = Art()
    if d == "1":
        return a.rect(7, 2, 8, 13, c)
    on = SEGMENTS[d]
    for sx, side in ((0, "f"), (1, "b")):
        for sy, end in ((0, "a"), (1, "d")):
            side = {"f": "fe", "b": "bc"}[side[0]][sy] if side in "fb" else side
            q = Art(8, 8)
            if side in on:
                q.rect(3, 1, 4, 7, c)
            if end in on:
                q.rect(3, 1, 7, 2, c)
            if "g" in on:
                q.rect(3, 7, 7, 7, c)
            if side in on and end in on:
                q.put(3, 1, None)
            q = q.hflip() if sx else q
            a.blit(q.vflip() if sy else q, sx * 8, sy * 8)
            side = {"f": "f", "e": "f", "b": "b", "c": "b"}[side]
    return a


SMALL = {k: v.split("/") for k, v in {          # 5x6 lettering for the signs
    # taxiways A-D, in the spirit of the unreadable script on signs in the newer Pokémon games (our own shapes)
    "A": "#.###/#...#/###.#/....#/.####/.#...", "B": ".###./#...#/#.#.#/#..../#.###/#....",
    "C": "######/..##../#.##.#/#.##.#/#....#/######", "D": "..##../.#..#./#....#/....../######/..##..",
    "G": ".###./#..../#.###/#...#/#...#/.###.", "1": "..#../.##../..#../..#../..#../.###.",
    "2": "####./....#/...#./..#../.#.../#####", "3": "####./....#/..##./....#/....#/####.",
    "4": "#..#./#..#./#..#./#####/...#./...#.", "0": ".###./#...#/#...#/#...#/#...#/.###.",
    "7": "#####/....#/...#./..#../..#../..#..", "9": ".###./#...#/#...#/.####/....#/.###.",
    "-": ".../.../###/.../.../...", "<": "..#../.#.../#####/.#.../..#../.....", ">": "..#../...#./#####/...#./..#../.....",
    "^": "..#../.###./#.#.#/..#../..#../.....",
    "p": "...#...../#..##..../#########/#..##..../...#...../.........",
    "s": "...###.../...#.#.../#########/#.#####.#/#.#####.#/#########",
}.items()}

# gTileset_Slateport palette 6 (asphalt, painted white)
W, L2, L3, G5, G6, G7, G8, G13 = ((255, 255, 255), (230, 230, 238), (205, 205, 222), (123, 131, 156), (98, 98, 123),
                                  (65, 74, 106), (41, 49, 90), (164, 156, 164))
# palette 12 (Cold Storage steel and blues, yellow)
K1, K2, B3, B4, B5, B6 = (64, 72, 104), (40, 48, 88), (64, 112, 160), (104, 160, 208), (152, 200, 232), (208, 232, 248)
S7, S8, S9, S10, S11, Y = ((136, 144, 168), (184, 192, 208), (216, 224, 232), (248, 248, 248), (96, 104, 136),
                           (248, 208, 88))
MARKW = (248, 248, 248)                       # painted white: palette 8 holds it at the index palette 12 has yellow
# gTileset_General palette 1 (reds)
R, RL, P1, P2, P3, P4, P5, P7 = ((205, 65, 82), (222, 106, 98), (255, 255, 255), (222, 230, 238), (189, 205, 230),
                                 (156, 180, 222), (131, 131, 139), (65, 74, 106))


# ---------------------------------------------------------------- ground

def asphalt(base, hi, lo):
    """16x16 plain surface: flat, with a few flecks (two tiles, laid a b / b a)"""
    a = Art(16, 16, base)
    for ox, oy in ((0, 0), (8, 8)):
        a.rect(ox + 2, oy + 2, ox + 3, oy + 2, hi); a.put(ox + 6, oy + 5, lo)
    for ox, oy in ((8, 0), (0, 8)):
        a.rect(ox + 4, oy + 6, ox + 5, oy + 6, lo); a.put(ox + 1, oy + 1, hi)
    return a


def runway():
    return asphalt(G6, G5, G7)


def tarmac():
    return asphalt(G5, G13, G6)


def slab():
    """apron concrete: one 16x16 slab with its joints on the top and left"""
    a = Art(16, 16, S8)
    return a.rect(0, 0, 15, 0, S7).rect(0, 0, 0, 15, S7).rect(1, 1, 15, 1, S9).rect(1, 1, 1, 15, S9)


def edges(base, lit, dark, line=None):
    """3x3 block: the surface against grass (transparent shoulder of 2 px), optionally with a painted line"""
    a = Art(48, 48, base)
    if line:
        a.rect(6, 6, 41, 7, line).rect(6, 40, 41, 41, line).rect(6, 6, 7, 41, line).rect(40, 6, 41, 41, line)
    for i in range(48):
        for k in (0, 1):
            a.px[k][i] = a.px[47 - k][i] = a.px[i][k] = a.px[i][47 - k] = None
    a.rect(3, 2, 44, 2, lit).rect(2, 3, 2, 44, lit).rect(45, 3, 45, 44, dark).rect(3, 45, 44, 45, dark)
    for x, y in ((2, 2), (45, 2), (2, 45), (45, 45)):
        a.px[y][x] = None
    a.px[3][3] = lit
    return a


def inner(base, lit, dark):
    """2x2 block of inner corners: grass only in the outer corner of each piece (TL, TR / BL, BR)"""
    a = Art(32, 32, base)
    for cx, cy, c in ((0, 0, lit), (31, 0, dark), (0, 31, dark), (31, 31, dark)):
        sx, sy = (1 if cx == 0 else -1), (1 if cy == 0 else -1)
        for i in range(3):
            a.put(cx + sx * 2, cy + sy * i, c); a.put(cx + sx * i, cy + sy * 2, c)
        for i in range(2):
            for j in range(2):
                a.px[cy + sy * j][cx + sx * i] = None
        a.px[cy + sy * 2][cx + sx * 2] = a.px[cy + sy * 5][cx + sx * 5]
    return a


# ---------------------------------------------------------------- painted markings (one colour, transparent ground)

def markings(c):
    m = {}
    m["line_h"] = Art().rect(0, 7, 15, 8, c)
    m["line_v"] = m["line_h"].turn()
    m["dash_h"] = Art().rect(3, 7, 12, 8, c)
    m["dash_v"] = Art().rect(7, 2, 8, 13, c)
    curve = Art()                              # joins the right and bottom edges
    for y in range(16):
        for x in range(16):
            d = ((x - 15.5) ** 2 + (y - 15.5) ** 2) ** .5
            if 7 <= d < 9 and (x < 15 or y in (7, 8)) and (y < 15 or x in (7, 8)):
                curve.put(x, y, c)
    curve.rect(14, 7, 15, 8, c).rect(7, 14, 8, 15, c)
    m["curve_br"], m["curve_bl"] = curve, curve.hflip()
    m["curve_tr"], m["curve_tl"] = curve.vflip(), curve.hflip().vflip()
    m["tee_d"] = m["line_h"].copy().rect(7, 9, 8, 15, c)
    m["tee_u"] = m["tee_d"].vflip()
    m["tee_r"] = m["tee_d"].turn()
    m["tee_l"] = m["tee_r"].hflip()
    m["cross"] = m["line_h"].copy().blit(m["line_v"])
    m["edge_n"] = Art().rect(0, 2, 15, 3, c)
    m["edge_s"] = m["edge_n"].vflip()
    m["edge_w"] = m["edge_n"].turn()
    m["edge_e"] = m["edge_w"].hflip()
    m["bars_h"] = Art().rect(1, 2, 14, 5, c).rect(1, 10, 14, 13, c)      # threshold "piano keys"
    m["bars_v"] = m["bars_h"].turn()
    hold = Art().rect(0, 3, 15, 4, c).rect(0, 6, 15, 7, c)               # hold line: solid side = the aircraft's side
    for x in (0, 8):
        hold.rect(x + 1, 9, x + 5, 10, c).rect(x + 1, 12, x + 5, 13, c)
    m["hold_s"], m["hold_n"] = hold, hold.vflip()
    m["hold_e"] = hold.turn(); m["hold_w"] = m["hold_e"].hflip()
    m["stop"] = Art().rect(2, 3, 13, 5, c).rect(7, 6, 8, 15, c)          # stand stop bar, lead-in line below it
    hatch = Art()
    for y in range(16):
        for x in range(16):
            if (x + y) % 8 < 3:
                hatch.put(x, y, c)
    m["hatch"] = hatch
    for d in "0123456789":
        m["n" + d] = numeral(d, c)
    return m


def helipad(ring, letter):
    a = Art(48, 48)
    for y in range(48):
        for x in range(48):
            if 20 <= ((x - 23.5) ** 2 + (y - 23.5) ** 2) ** .5 < 22.6:
                a.put(x, y, ring)
    return a.rect(16, 14, 19, 33, letter).rect(28, 14, 31, 33, letter).rect(20, 22, 27, 25, letter)


# ---------------------------------------------------------------- signs

def board(text, face, ink, w=16, red=False):
    """A low box of a sign, as beside a taxiway: lit top edge, face, dark lower lip. All lettering sits in the lower
    half, so every sign shares the same upper tiles."""
    top, rim, lip, side = (P1, P3, P7, P5) if red else (S10, S8, K1, S11)
    a = Art(w, 16)
    a.rect(1, 4, w - 2, 5, top).rect(0, 5, 0, 14, rim).rect(w - 1, 5, w - 1, 14, side)
    a.rect(1, 6, w - 2, 14, face).rect(1, 15, w - 2, 15, lip)
    if len(text) == 2 and w == 16:             # one character per tile
        for i, c in enumerate(text):
            a.text((2, 9)[i], 8, c, ink, SMALL)
        return a
    tw = sum(len(SMALL[c][0]) + 1 for c in text) - 1
    return a.text((w - tw + 1) // 2, 8, text, ink, SMALL)


def no_entry():
    return board("", R, P1, red=True).rect(3, 9, 12, 11, P1)


# ---------------------------------------------------------------- airfield props

WIND = ((0, 0, 0, 1, 1, 2), (0, 0, -1, -1, 0, 1), (0, 1, 1, 2, 3, 3))          # height of the sock along its length


def windsock(wave=0):
    """Windsock on a thin pole, 2 x 2 metatiles (the lower right one stays empty). The sock is a tapering tube seen
    from slightly above: an open hoop at the mouth, stripes that curve round it. wave: which frame of WIND."""
    a = Art(32, 32)
    a.rect(7, 0, 7, 27, P2).rect(8, 0, 8, 27, P5)
    for y, x0, c in ((26, 5, P3), (27, 4, P3), (28, 4, P3), (29, 4, P5), (30, 5, P7)):
        a.rect(x0, y, 15 - x0, y, c)
    a.rect(7, 25, 7, 27, P2).rect(8, 25, 8, 27, P5)
    for x in range(9, 30):
        u = (x - 9) / 20
        w = WIND[wave]
        i = min(4, int(u * 5)); mid = 7.5 + w[i] + (w[i + 1] - w[i]) * (u * 5 - i)
        half = 5 - 2.4 * u
        for y in range(16):
            t = (y - mid) / half
            if abs(t) > 1:
                continue
            ring = x - 10 - 2 * t * t           # stripes bow towards the mouth
            if ring < 0 or ring > 18.5:
                continue
            red = int(ring // 4) % 2 == 0
            edge = abs((y + 1 - mid) / half) > 1
            a.put(x, y, P7 if edge else (RL if red else P1) if t < -.35 else (R if red else P2) if t < .5 else
                  (R if red else P4))
    for y in range(2, 14):                     # the hoop, open towards the wind
        t = (y - 7.5) / 5.4
        if abs(t) <= 1:
            x = 11 - round(2 * (1 - t * t) ** .5)
            a.put(x, y, P3); a.rect(x + 1, y, 10 + round(1.6 * (1 - t * t) ** .5), y, P7)
    return a


def cone():
    """Traffic cone: a plate with cut corners, its top showing, and the round cone standing in the middle of it. The
    bands bow downwards round the front, and the open tip shows from above."""
    return ascii_art(["................", "......rrrr......", "......rddR......", "......rRRR......",
                      ".....wrRRRG.....", ".....wwvvGG.....", ".....rwvvGR.....", "....rrrRRRRR....",
                      "....wrrRRRRG....", "...rwwwvvGGGr...", "..rRrwwvvGGRRr..", ".rRRrrrRRRRRRRR.",
                      ".rRRrrrRRRRRRRR.", ".dRRddddddddRRd.", "..dRRRRRRRRRRd..", "...dddddddddd..."],
                     {"r": RL, "R": R, "w": P1, "v": P2, "G": P4, "d": P7})


def barrier():
    """red and white works barrier; repeats sideways. The board shows its top edge, and each leg stands on a foot that
    runs from back to front."""
    a = Art()
    for x in (2, 10):
        a.rect(x, 10, x + 3, 13, P3).rect(x, 10, x, 13, P1).rect(x + 3, 10, x + 3, 13, P4).rect(x, 14, x + 3, 14, P7)
        a.rect(x + 1, 8, x + 1, 11, P2).rect(x + 2, 8, x + 2, 11, P5).rect(x + 1, 12, x + 2, 12, P5)
    for x in range(16):
        for y in range(2, 4):                  # top edge
            a.put(x, y, RL if (x + 4) % 8 < 4 else P1)
        for y in range(4, 9):
            a.put(x, y, R if (x + y) % 8 < 4 else P2)
        a.put(x, 9, P7)
    return a


def light(kind):
    """A ground light in the middle of a metatile's lower half: a short round lamp on an eight-sided plate, both with
    their top faces showing. Left and right mirror."""
    hi, mid, lo = {"white": (S10, S9, S8), "blue": (B6, B4, B3), "amber": (S10, Y, TAN)}[kind]
    half = [".....khh", "...sskhm", "..spskml", ".skpskkl", ".skppskk", ".dskpppp", "..ddskkk", "....dddd"]
    rows = ["." * 16] * 8 + [r + r[::-1] for r in half]
    return ascii_art(rows, {"k": S11, "h": hi, "m": mid, "l": lo, "s": S9, "p": S8, "d": K1})


WHEEL = ("..tttt..", ".tththt.", "tthththt", "thsggsht", "ttsGgstt", "thtssttt", ".tttttt.", "..ssss..")


def belt_truck():
    """Baggage belt loader facing left, 3 x 2 metatiles: the same bevelled plan for body, cab and belt, each seen from
    above with its front face below. Shaded with checkers like the digger, and edged in darker shades of each part's
    own colour. The lower half mirrors and the belt repeats every 8 px, to save tiles."""
    a = Art(48, 32)
    mix = lambda x, y, p, q: p if (x + y) % 2 else q                           # noqa: E731
    for x in range(1, 24):                     # body: deck, lit edge, side wall in shade towards the ground
        d = x - 1
        k = max(0, 3 - d)
        wall = [S10, Y, Y, mix(x, 21, Y, TAN), TAN, mix(x, 23, TAN, WALL), WALL]
        if d < 3:                              # the bevelled corner turns away from the light
            wall = [Y, mix(x, 20, Y, TAN), TAN, TAN, mix(x, 23, TAN, WALL), WALL, WALL]
        a.rect(x, 16, x, 18 - k, Y)
        for i, c in enumerate(wall):
            a.put(x, max(16, 18 - k + i), c)
        if x > 4:
            a.put(x, 16, TAN); a.put(x, 17, mix(x, 17, Y, TAN))                 # shadow of the cab and belt
            a.put(x, 25, K1)
    a.rect(1, 16, 1, 21, TAN)
    for j, r in enumerate(WHEEL):              # wheel under its arch
        for i, ch in enumerate(r):
            if ch != ".":
                a.put(8 + i, 22 + j, {"t": K1, "h": mix(i, j, S11, K1), "s": S11, "g": S7, "G": S9}[ch])
    for i in range(10):
        a.put(7 + i, 21 + (i in (0, 9)), WALL)
    for y in range(16, 32):
        for x in range(24):
            a.px[y][47 - x] = a.px[y][x]
    # belt: frame, rubber lit on each slat, and the frame's side
    a.rect(15, 2, 46, 15, S9)
    for x in range(16, 46):
        for y in range(3, 12):
            s = (x - 19) % 4
            a.put(x, y, S7 if s == 0 else mix(x, y, S11, K1) if s in (1, 3) else K1)
    a.rect(15, 2, 46, 2, S10).rect(15, 12, 46, 12, S10)
    for x in range(15, 47):
        a.put(x, 13, S9); a.put(x, 14, mix(x, 14, S9, S8)); a.put(x, 15, S7)
    a.rect(46, 3, 46, 14, S8).rect(46, 15, 46, 15, S11)
    # cab: roof, then windows following the bevel, then the sill
    prism(a, 1, 14, 3, 8, [(1, S7, S11), (5, B4, B3), (1, S9, S8), (1, S7, S11)])
    for x in range(4, 12):                     # sky in the windscreen: pale at the bottom, checkered into the blue
        a.put(x, 11, mix(x, 11, B5, B4)); a.put(x, 12, B5); a.put(x, 13, mix(x, 13, B6, B5))
    a.rect(5, 9, 5, 10, B6).rect(6, 9, 6, 9, B6)
    for x in (1, 14):
        a.rect(x, 5, x, 13, S11)
    for x in (4, 11):
        a.rect(x, 8, x, 13, S8 if x == 4 else S7)
    for x in range(1, 15):
        k = max(0, 2 - min(x - 1, 14 - x))
        for y in range(1 + k, 9 - k):
            e = min(y - 1 - k, 8 - k - y, x - 1, 14 - x)
            lit = y - 1 - k == e or x - 1 == e
            a.put(x, y, (S8 if lit else S7) if e == 0 else S10 if e == 1 and lit else
                  mix(x, y, S9, S8) if x + y > 14 else S9)
    a.rect(6, 3, 8, 4, Y).rect(7, 4, 8, 4, TAN)
    return a


def fence():
    """security fence: {name: Art}; h repeats sideways, v downwards"""
    h = Art()
    for y in range(4, 13):
        for x in range(16):
            if (x + y) % 4 == 0 or (x - y) % 4 == 0:
                h.put(x, y, S8)
    h.rect(0, 3, 15, 3, S9).rect(0, 13, 15, 13, S11)
    post = Art().rect(0, 1, 0, 14, S9).rect(1, 1, 1, 14, S8).rect(2, 2, 2, 15, K1).rect(0, 15, 2, 15, K1)
    v = Art().rect(6, 0, 6, 15, S9).rect(7, 0, 7, 15, S8).rect(8, 0, 8, 15, K1)
    half = h.copy().rect(0, 0, 5, 15, None)
    left = h.copy().rect(9, 0, 15, 15, None)
    vpost = Art().blit(post, 6, 0)
    return {"h": h, "post": h.copy().blit(post, 6, 0), "v": v, "vpost": v.copy().blit(vpost),
            "tl": half.copy().blit(vpost), "tr": left.copy().blit(vpost),
            "bl": half.copy().blit(v).blit(vpost), "br": left.copy().blit(v).blit(vpost)}


TAN, WALL = (176, 160, 88), (115, 115, 123)   # palette 12's two spare colours
BASE_COLOURS = {  # sheets/tower.png -> palette 12
    (115, 115, 123): WALL, (143, 159, 175): S7, (49, 57, 89): K2, (51, 59, 90): K2, (200, 216, 232): S9,
    (176, 160, 88): TAN, (152, 136, 64): TAN, (191, 155, 57): TAN, (223, 199, 96): Y, (208, 192, 120): Y,
    (75, 158, 214): B4, (112, 187, 238): B5, (153, 212, 255): B6, (61, 123, 184): B3, (77, 77, 101): K1,
    (168, 184, 200): S8, (119, 131, 142): WALL}


def prism(a, x0, x1, c, y, bands):
    """The walls of an eight-sided block seen from above, like the ground floor's: the front runs x0+c..x1-c, and the
    bevelled faces climb away at 45 degrees on both sides. bands, from y (front face) down: (rows, front, bevel)"""
    for x in range(x0, x1 + 1):
        d = min(x - x0, x1 - x)
        yy = y - max(0, c - 1 - d)
        for rows, front, bevel in bands:
            for _ in range(rows):
                a.put(x, yy, front if d >= c else bevel)
                yy += 1


def flat_roof(a, x0, x1, c, y0, y1, fill):
    """its roof, from the back edge y0 to the front edge y1: pale rim with a thin line inside, as on the ground floor"""
    for x in range(x0, x1 + 1):
        k = max(0, c - 1 - min(x - x0, x1 - x))
        for y in range(y0 + k, y1 - k + 1):
            e = min(y - y0 - k, y1 - k - y, x - x0, x1 - x)
            a.put(x, y, WALL if e == 0 else S9 if e < 3 else WALL if e == 3 else fill)


def tower(src):
    """Control tower, 7 x 12 metatiles, door in the middle. The ground floor and its roof are the supplied tower's
    (src: sheets/tower.png), its green block taken off and the roof made shallower. Shaft and cab are new: the same
    eight-sided plan, shrunk and drawn upwards."""
    a, top = Art(112, 192), 112                # top: where the ground floor's roof starts
    sheet = lambda x, y: BASE_COLOURS.get(src[x, y][:3]) if src[x, y][3] else None  # noqa: E731
    for y in range(80):
        sy = 113 + y if y < 16 else 130 if y < 40 else 128 + y
        for x in range(112):
            half = min(x, 111 - x)
            c = sheet(half, sy)
            if half >= (5 if y > 7 else 8) and sy < 170:         # the green block stood here: plain roof
                c = S7
            a.put(x, top + y, c)
    a.rect(7, top, 104, top, WALL).rect(7, top + 1, 104, top + 2, S9).rect(7, top + 3, 104, top + 3, WALL)

    # shaft: bottom edge bent like the roof edge it stands on; bands and windows sit on the 8 px grid to share tiles
    prism(a, 36, 75, 8, 144, [(2, WALL, WALL)])
    prism(a, 36, 75, 8, 80, [(16, S8, S9), (2, B4, B5), (6, B3, B4), (37, S8, S9), (2, S7, S8), (1, K2, K2)])
    for y in (112, 128):                       # windows in the front face
        a.rect(51, y, 60, y + 7, K2).rect(52, y + 1, 59, y + 6, B4).rect(52, y + 1, 59, y + 1, B3)
        a.rect(52, y + 5, 59, y + 5, B5).rect(52, y + 6, 59, y + 6, B6)
    a.rect(36, 80, 75, 87, S11)                # the cab's shadow
    for x in (36, 75):
        a.rect(x, 72, x, 136, K2)

    # cab: sill and windows, then the roof over them
    glass = [(1, K2, K2), (4, B3, B3), (9, B4, B4), (5, B5, B5), (3, B6, B6), (1, K2, K2)]
    prism(a, 16, 95, 16, 48, [(2, S7, S8), (3, S11, S7)] + glass + [(1, S10, S10), (5, S8, S9), (3, S7, S8), (1, K2, K2)])
    for x in (16, 17, 31, 32, 47, 48, 63, 64, 79, 80, 94, 95):                 # mullions, following the bevel
        k = max(0, 15 - min(x - 16, 95 - x))
        a.rect(x, 53 - k, x, 75 - k, K2)
    for x in (16, 95):
        a.rect(x, 33, x, 69, K2)
    flat_roof(a, 16, 95, 16, 10, 50, S7)
    # plant deck and mast on the roof
    flat_roof(a, 40, 71, 6, 20, 36, S8)
    prism(a, 40, 71, 6, 37, [(2, K1, S11)])
    a.rect(55, 2, 55, 28, S9).rect(56, 2, 56, 28, K1).rect(55, 0, 56, 2, Y).rect(52, 9, 59, 9, S9).rect(53, 29, 58, 30, K1)
    return a


# ---------------------------------------------------------------- terminal props (palettes 8, 9, 11: the sheet's colours)

TK, TD, TM, TH = (40, 40, 40), (0, 72, 104), (8, 96, 128), (24, 112, 144)            # 11: seat and scanner teal
BK, BM, ST, LV, WH = (64, 64, 64), (96, 80, 72), (176, 176, 160), (216, 216, 248), (248, 248, 248)
BD = (56, 48, 48)


def belt():
    """baggage belt, one metatile deep: left end, repeating middle, right end"""
    a = Art(48, 16)
    a.rect(2, 1, 45, 14, TK).rect(3, 1, 44, 1, BK)
    a.rect(2, 2, 45, 9, BM).rect(2, 2, 45, 2, BK)
    for x in range(3, 46, 4):
        a.rect(x, 3, x, 9, BD)
    a.rect(1, 2, 1, 13, ST).rect(46, 2, 46, 13, BK).rect(2, 1, 45, 1, ST)
    a.rect(1, 10, 46, 10, LV).rect(1, 11, 46, 13, ST).rect(1, 14, 46, 14, BK).rect(46, 10, 46, 13, BK)
    return a


def suitcase(body, lit, dark):
    """small case standing on the floor"""
    a = Art()
    a.rect(5, 2, 10, 2, BK).rect(5, 3, 5, 4, BK).rect(10, 3, 10, 4, BK)
    a.rect(2, 5, 13, 13, body).rect(3, 5, 12, 5, lit).rect(2, 6, 2, 12, lit).rect(13, 6, 13, 13, dark)
    a.rect(3, 13, 13, 13, dark).rect(5, 6, 5, 12, dark).rect(10, 6, 10, 12, dark)
    a.put(2, 5, None); a.put(13, 5, None); a.put(2, 13, dark)
    return a.rect(3, 14, 4, 14, BK).rect(11, 14, 12, 14, BK)


def bench():
    """row of seats facing the viewer, in the sheet's teal: left, repeating middle, right"""
    a = Art(48, 16)
    a.rect(1, 1, 46, 11, TK)
    for x in range(1, 47, 8):
        x1 = min(x + 7, 46)
        a.rect(x + (x == 1), 2, x1 - 1, 6, TM).rect(x + (x == 1), 1, x1 - 1, 1, TH).rect(x1, 2, x1, 6, TD)
        a.rect(x + (x == 1), 7, x1 - 1, 9, TH).rect(x1, 7, x1, 9, TD).rect(x + (x == 1), 10, x1, 10, TD)
    a.rect(1, 2, 1, 10, TK).rect(46, 2, 46, 10, TK)
    return a.rect(3, 12, 44, 12, BM).rect(3, 12, 4, 14, BK).rect(43, 12, 44, 14, BK)


def trolley():
    return ascii_art(["................", "..kk............", "...sk...........", "...sk...........", "...sk.hhhhhh....",
                      "...skhbbbbbbd...", "...skhbbbbbbd...", "...skhbbbbbbd...", "...skhbbbbbbd...", "...skbddddddd...",
                      "...slllllllllk..", "...sssssssssskk.", "...kkkkkkkkkkk..", "....kk.....kk...", "....kk.....kk...",
                      "................"],
                     {"k": BK, "s": ST, "l": LV, "h": TH, "b": TM, "d": TD})


def mat():
    """exit mat, two metatiles wide"""
    a = Art(32, 16)
    a.rect(1, 1, 30, 14, TD).rect(2, 2, 29, 13, TM)
    for y in (4, 7, 8, 11):
        a.rect(3, y, 28, y, TD)
    return a


def gate_door(sheet_glass):
    """glass boarding door set in the wall, 2 x 2 metatiles; colours from the sheet's window"""
    dk, md, lo, gl, hi, w = sheet_glass
    a = Art(32, 32)
    a.rect(0, 5, 31, 31, md).rect(0, 5, 31, 5, dk).rect(1, 6, 30, 7, w).rect(0, 5, 0, 31, dk).rect(31, 5, 31, 31, dk)
    for x in (3, 16):
        a.rect(x, 9, x + 12, 30, dk).rect(x + 1, 10, x + 11, 29, gl).rect(x + 1, 27, x + 11, 29, lo)
        for k in range(8):
            a.rect(x + 9 - k, 11 + k, x + 10 - k, 11 + k, hi if k % 2 else hi)
        a.rect(x + 3, 11, x + 5, 11, w)
    return a.rect(1, 31, 30, 31, dk).rect(15, 18, 16, 22, w)
