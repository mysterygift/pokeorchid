"""Nature reserve props for gTileset_TosaReserve: log footbridges, fallen logs, benches, rest stops, signs, pond plants.

Everything is drawn in 3/4 view (full top face, then the front below it) in palettes the tileset already has:
  2   General's wood browns, leaf and grass greens: the wooden lookout's colours. Nearly all the art.
  9   TosaPort's tan and cream: the rope-lashed bridge
  10  this tileset's own: rock browns plus, in its five empty slots, the Fortree bridge's cream (see FORTREE)
  5   General's tan: the thatched roof
mockups_props.py renders the options. Every function returns an Art; None = the ground shows through.
"""
import os, sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
for d in ("tile_depth", "rail_tileset"):
    sys.path.insert(0, os.path.join(ROOT, "dev_scripts", d))
import depth, tsio  # noqa: E402

# palette 2
L, M, D, K, X = (255, 197, 148), (222, 148, 115), (164, 98, 90), (106, 90, 90), (65, 57, 49)
R1, R2 = (222, 106, 98), (205, 65, 82)
g1, g2, g3, g4 = (180, 255, 131), (131, 197, 98), (57, 139, 49), (57, 82, 0)
G0, G1, G2, G3 = (164, 213, 197), (115, 197, 164), (65, 180, 131), (24, 164, 106)
# palette 9
L9, M9, D9, K9, X9 = (246, 180, 131), (230, 139, 98), (189, 106, 82), (123, 98, 65), (65, 74, 106)
C1, C2, C3 = (246, 230, 172), (222, 180, 115), (197, 131, 65)
# palette 5
T1, T2, T3, T4, T5, T6, T7 = ((238, 230, 164), (222, 205, 131), (213, 180, 106), (205, 156, 82), (131, 131, 139),
                              (98, 98, 123), (65, 74, 106))
FORTREE = [(238, 246, 189), (205, 213, 164), (172, 180, 123), (131, 139, 74), (65, 74, 106)]
KEY = {"L": L, "M": M, "D": D, "K": K, "X": X, "r": R1, "R": R2, "1": g1, "2": g2, "3": g3, "4": g4, "w": G0, "G": G1,
       "s": G2, "S": G3}


class Art:
    def __init__(self, w, h):
        self.w, self.h = w, h
        self.px = [[None] * w for _ in range(h)]

    def put(self, x, y, c):
        if 0 <= x < self.w and 0 <= y < self.h:
            self.px[y][x] = c

    def get(self, x, y):
        return self.px[y][x] if 0 <= x < self.w and 0 <= y < self.h else None

    def rect(self, x0, y0, x1, y1, c):
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                self.put(x, y, c)

    def rows(self, x0, y0, text):
        """pixel art as text, one character a pixel (KEY); '.' leaves what is there"""
        for y, r in enumerate(text.strip("\n").split("\n")):
            for x, c in enumerate(r.strip()):
                if c != ".":
                    self.put(x0 + x, y0 + y, KEY[c])
        return self

    def blit(self, o, ox=0, oy=0):
        for y in range(o.h):
            for x in range(o.w):
                if o.px[y][x] is not None:
                    self.put(ox + x, oy + y, o.px[y][x])
        return self

    def crop(self, x0, y0, w, h):
        a = Art(w, h)
        a.px = [[self.get(x0 + x, y0 + y) for x in range(w)] for y in range(h)]
        return a

    def flip(self):
        a = Art(self.w, self.h)
        a.px = [r[::-1] for r in self.px]
        return a


def shade(a, cells):
    """soft contact shadow on grass, only where nothing is drawn"""
    for x, y in cells:
        if a.get(x, y) is None:
            a.put(x, y, G3)


def noise(x, y, n):
    return (x * 73 + y * 151 + x * y * 31) % n


# =================================================================== footbridges
# All are one metatile across. ew(n) / ns(n): n cells long, going east-west / north-south; the first and last cells
# sit on the bank. A bank metatile already uses both layers, so there the gaps between logs carry the bank's own pixels
# (mockups_props.Scene.bank) and the water still moves underneath.
BROWN, TAN = (L, M, D, K, X), (L9, M9, D9, K9, X9)


def log_away(a, x, y0, y1, c, grain=0):
    """a log pointing away from the camera, 7 px wide: its top, then the sawn end facing us"""
    l, m, d, k, ink = c
    for y in range(y0, y1 + 1):
        for i, col in enumerate((k, l, m, m, m, d, k)):
            a.put(x + i, y, col)
        if (y + grain * 3) % 7 == 2:
            a.put(x + 3, y, d)
        if (y + grain * 3) % 7 in (3, 4) and grain % 2:
            a.put(x + 3, y, d)
    for i in (0, 6):
        a.put(x + i, y0, None)
    for i in range(1, 6):
        a.put(x + i, y0, d), a.put(x + i, y0 + 1, l if i < 5 else m)
    end = y1 - 4                                           # sawn end: 5 wide, 4 high, one ring
    for i, col in enumerate((k, d, d, d, d, d, k)):
        a.put(x + i, end, col)
    for j, r in enumerate((("k", "l", "l", "l", "l", "l", "k"), ("k", "l", "m", "d", "m", "l", "k"),
                           ("k", "m", "l", "l", "l", "m", "k"))):
        for i, ch in enumerate(r):
            a.put(x + i, end + 1 + j, {"k": k, "l": l, "m": m, "d": d}[ch])
    for i in range(7):
        a.put(x + i, y1, ink if 0 < i < 6 else None)


def log_across(a, x0, x1, y, c, grain=0):
    """a log lying across the view, 8 px tall: lit top, shaded front"""
    l, m, d, k, ink = c
    for x in range(x0, x1 + 1):
        for j, col in enumerate((d, l, m, m, m, d, k)):
            a.put(x, y + j, col)
        if (x + grain * 5) % 9 in (2, 3, 4):
            a.put(x, y + 3, d)
    for x, e in ((x0, 1), (x1, 0)):
        a.put(x, y, None), a.put(x, y + 6, None)
        for j in range(1, 6):
            a.put(x, y + j, k)
        i = x + 1 if e else x - 1
        for j, col in enumerate((l, l, m, l, m) if e else (m, d, d, d, d)):
            a.put(i, y + 1 + j, col)


def fortree(n, ns=False):
    """gTileset_Fortree 0x24E / 0x25E, pixel for pixel"""
    f = tsio.Pair("primary/general", "secondary/fortree")
    a = Art(16 if ns else 16 * n, 16 * n if ns else 16)
    for i in range(n):
        for q, e in enumerate(f.meta(0x25E if ns else 0x24E)[4:]):
            t = f.tile(e & 0x3FF)
            for y in range(8):
                for x in range(8):
                    v = t[7 - y if e >> 11 & 1 else y][7 - x if e >> 10 & 1 else x]
                    if v:
                        a.put((0 if ns else i * 16) + q % 2 * 8 + x, (i * 16 if ns else 0) + q // 2 * 8 + y,
                              f.pal(e >> 12)[v])
    return a


def plain(n, ns=False, c=BROWN):
    if ns:
        a = Art(16, 16 * n)
        for i in range(2 * n):
            log_across(a, 0, 15, i * 8, c, i % 2)
    else:
        a = Art(16 * n, 16)
        for i in range(2 * n):
            log_away(a, i * 8, 0, 15, c, i % 2)
    return a


def roped(n, ns=False):
    """logs lashed with two runs of rope, posts with a rope handrail on the far side; ew: one extra row on top"""
    if ns:
        a = plain(n, True, TAN)
        for y in range(16 * n):
            for x in (3, 11):
                if y % 8 < 6:
                    a.put(x, y, C1 if y % 8 < 3 else C2), a.put(x + 1, y, C2 if y % 8 < 3 else C3)
                if y % 8 == 6:
                    a.put(x, y, K9), a.put(x + 1, y, K9)
        return a
    a = Art(16 * n, 32)
    a.blit(plain(n, False, TAN), 0, 16)
    for x in range(16 * n):
        for y in (19, 25):
            if a.get(x, y + 1) is not None:
                a.put(x, y, C1 if x % 8 in (1, 2, 3, 4) else C2), a.put(x, y + 1, C3)
    posts = [8] + [i * 16 + 6 for i in range(1, n - 1)] + [16 * n - 12]     # the end ones stay off the bank's 8x8 tiles
    for x in posts:                                        # rope sags between them
        for y in range(5, 18):
            for j, c in enumerate((K9, L9, M9, K9)):
                a.put(x + j, y, c)
        a.rect(x + 1, 4, x + 2, 4, D9), a.rect(x + 1, 5, x + 2, 5, L9), a.rect(x, 18, x + 3, 18, X9)
        a.rect(x, 8, x + 3, 8, C1), a.rect(x, 9, x + 3, 9, C3)
    for x in range(16 * n):
        d = min(abs(x - (i + 1.5)) for i in posts)
        if 2 <= d <= 8.5 and 8 < x < 16 * n - 9:
            y = 8 + (1 if d > 3 else 0) + (1 if d > 6 else 0)
            a.put(x, y, C1), a.put(x, y + 1, C3)
    return a


MOSS = ((1, 2), (2, 2), (3, 2), (2, 3), (3, 3), (1, 3), (2, 4))


def mossy(n, ns=False):
    """the plain bridge gone old: uneven logs, moss, a split log, a fern in the gap. Repeats every two cells."""
    a = Art(16 if ns else 16 * n, 16 * n if ns else 16)
    for i in range(2 * n):
        k = i % 4
        if ns:
            log_across(a, (0, 1, 0, 0)[k], (15, 15, 14, 15)[k], i * 8, BROWN, k)
            for ox, w in (((2, 5), (9, 3)), ((11, 4),), ((5, 3),), ((0, 0),))[k]:
                for x in range(ox, ox + w):
                    a.put(x, i * 8 + 1, g2), a.put(x, i * 8 + 2, g3)
                    if x % 2 == 0:
                        a.put(x, i * 8 + 3, g3)
                if w:
                    a.put(ox + 1, i * 8 + 1, g1)
            if k == 3:                                     # worn through
                for x, y in ((6, 1), (7, 1), (7, 2), (8, 2), (8, 3), (7, 4), (8, 4), (7, 5), (6, 6), (7, 6), (6, 0),
                             (7, 3), (8, 5)):
                    a.put(x, i * 8 + y, X)
        else:
            log_away(a, i * 8, (0, 1, 0, 2)[k], (15, 14, 15, 15)[k], BROWN, k)
            for y0, h in (((2, 4),), ((7, 3),), ((1, 2), (8, 2)), ((4, 5),))[k]:
                for y in range(y0, y0 + h):
                    a.put(i * 8 + 1, y, g2), a.put(i * 8 + 2, y, g2 if y % 2 else g3), a.put(i * 8 + 3, y, g3)
                a.put(i * 8 + 2, y0, g1), a.put(i * 8 + 4, y0 + h - 1, g3)
    return a


def boardwalk(n, ns=False):
    """the lookout's boards between two kerb logs"""
    if ns:
        a = Art(16, 16 * n)
        for y in range(16 * n):
            for x in range(16):
                a.put(x, y, (K, L, M, D, L, M, M, D, L, M, M, D, K, L, M, K)[x])
            if y % 16 == 15:
                a.rect(4, y, 11, y, D)
            if y % 16 == 0:
                a.rect(4, y, 11, y, K), a.rect(4, y + 1, 11, y + 1, L) if y + 1 < 16 * n else None
        for y in range(0, 16 * n, 16):                     # pegs
            for x in (2, 14):
                a.put(x, y + 7, X), a.put(x, y + 8, D)
        a.rect(0, 16 * n - 2, 15, 16 * n - 2, K), a.rect(0, 16 * n - 1, 15, 16 * n - 1, X)
        return a
    a = Art(16 * n, 16)
    for x in range(16 * n):
        for y in range(16):
            c = (D, L, M, K)[y] if y < 4 else (None, K, L, M, D, X)[y - 10] if y > 10 else (L, M, M, D)[x % 4]
            a.put(x, y, c)
        if x % 4 != 3:
            a.put(x, 4, D)
        if x % 16 in (6, 7):
            a.put(x, 2, K), a.put(x, 13, K)
    return a


def trunk(n, ns=False):
    """one great fallen tree with its top planed flat to walk on"""
    if ns:
        a = Art(16, 16 * n)
        for y in range(16 * n - 7):
            for x in range(16):
                a.put(x, y, (K, D, M, D, L, L, L, M, L, L, L, M, D, K, D, K)[x])
            if noise(3, y, 5) == 0:
                a.put(2, y, K), a.put(14, y, X)
            if y % 12 in (2, 3, 4, 5):
                a.put(7, y, L), a.put(6, y, M)
            if y % 12 in (8, 9):
                a.put(9, y, M)
        a.rect(1, 0, 14, 0, K), a.put(0, 0, None), a.put(15, 0, None)
        b = 16 * n - 8                                     # sawn end, flat on top
        a.rows(0, b, """
            KDDDDDDDDDDDDDDK
            KDLLLLLLLLLLLLDK
            KDLMMMMMMMMMMLDK
            KDLMLLLLLLLLMLDK
            KDLMLMMDDMMLMLDK
            .KDLMLLLLLLMLDK.
            ..KDLMMMMMMLDK..
            ...XXXXXXXXXX...""")
        return a
    a = Art(16 * n, 16)
    w = 16 * n
    for x in range(w):
        for y, c in enumerate((K, D, L, L, L, L, M, L, L, M, K, D, D, D, K, X)):
            a.put(x, y, c)
        p = x % 32
        if 4 <= p <= 12 or 22 <= p <= 25:
            a.put(x, 4, M)
        if 14 <= p <= 20:
            a.put(x, 7, M)
        if p in (3, 4, 5, 13, 14, 15, 24, 25):
            a.put(x, 11, M)
        if p in (8, 9, 10, 18, 19, 28, 29, 30):
            a.put(x, 12, K)
        if p in (1, 2, 12, 13, 22, 23):
            a.put(x, 13, K)
    # sawn near end on the left, splintered far end on the right
    a.rect(0, 0, 4, 15, None)
    a.rows(0, 0, """
        ..KKK
        .KDDD
        KDLLL
        KLMML
        KLMLM
        KLMDM
        KLMDM
        KLMDM
        KLMDM
        KLMLM
        KLMML
        KDLLL
        KDLLD
        .KDDD
        ..KKK
        ...XX""")
    for y, r in enumerate((2, 1, 0, 1, 0, 0, 2, 1, 0, 1, 2, 1, 2, 1, 3, 4)):
        for x in range(w - r, w):
            a.put(x, y, None)
        a.put(w - r - 1, y, K if y < 14 else X)
    return a


BRIDGES = [("A", "Fortree, unchanged", fortree), ("B", "Reserve logs, sawn ends showing", plain),
           ("C", "Rope-lashed, rope handrail", roped), ("D", "Old and mossy", mossy),
           ("E", "Boardwalk with kerb logs", boardwalk), ("F", "One planed tree trunk", trunk)]


# =================================================================== fallen logs: left end, middle, right end
BARK = (None, K, L, L, M, M, M, M, M, D, D, D, K, X)        # y 1..14 of a round log


def log_body(a, x0, x1):
    for x in range(x0, x1 + 1):
        p = x % 16
        for y, c in enumerate((K, M, L, L, M, M, M, M, D, D, D, K, X)):
            a.put(x, y + 1, c)
        for y, runs in ((4, ((2, 6),)), (6, ((9, 13),)), (8, ((0, 1), (4, 7), (15, 15))), (5, ((11, 15),)),):
            if any(s <= p <= e for s, e in runs):
                a.put(x, y, D if y > 4 else M)
        for y, runs in ((10, ((2, 4), (10, 13))), (11, ((6, 8), (14, 15)))):
            if any(s <= p <= e for s, e in runs):
                a.put(x, y, K)
        if p in (1, 2, 3, 12, 13):
            a.put(x, 9, M)


SAWN = """
...KKKK.
..KDDDDK
.KDLLLLD
KDLMMMLL
KDLMLLML
KDLMLDML
KDLMLDML
KDLMLLML
KDLMMMLL
.KDLLLLD
..KDDDDK
...KKKK.
...XXXX."""
HOLLOW = """
...KKKK.
..KDLLDK
.KDLKKLD
KDLKXXKL
KDLXXXXL
KDLXXXXL
KDLXXXXL
KDLXXXXL
KDLKXXKL
.KDLKKLD
..KDLLDK
...KKKK.
...XXXX."""
TOP_MOSS = {                                                # how far the moss hangs down, by column; 0 = bare bark
    "l": (0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 3, 5, 4, 3, 2, 2), "m": (2, 3, 2, 0, 0, 0, 2, 3, 4, 6, 5, 3, 4, 2, 2, 2),
    "r": (2, 3, 4, 3, 2, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)}


def lying(n, kind="plain"):
    """n cells long. Cells are left / middle / right and any middle may be left out: 2 cells = left + right.
    plain also has a second middle, with a lopped branch (used once, on the cell after the left end)."""
    a = Art(16 * n, 16)
    w = 16 * n
    log_body(a, 0, w - 1)
    a.rect(0, 0, 7, 15, None)
    a.rows(0, 1, HOLLOW if kind == "hollow" else SAWN)
    cut = (3, 2, 1, 0, 1, 0, 0, 1, 0, 1, 1, 2, 4)           # snapped end
    for j, r in enumerate(cut):
        for x in range(w - r, w):
            a.put(x, j + 1, None)
        a.put(w - r - 1, j + 1, X if j == 12 else K)
        if 2 < j < 11 and j % 2:
            a.put(w - r - 2, j + 1, L)
    for x in range(4, w - 2):                               # contact shadow
        a.put(x, 14, G3)
    a.put(w - 3, 13, G3), a.put(w - 2, 13, G3), a.put(w - 2, 14, G3)
    for x in range(7, w - 4):
        a.put(x, 15, G2)
    if kind == "mossy":
        for x in range(w):
            hang = TOP_MOSS["l" if x < 16 else "r" if x >= w - 16 else "m"][x % 16]
            for y in range(hang):
                c = g4 if y == 0 else g3 if y == hang - 1 else g1 if y == 1 and x % 5 in (0, 1, 2) else g2
                a.put(x, 1 + y, c)
            if hang > 3:
                a.put(x, 1 + hang, g4)
        shrooms(a, w - 9, 6)
    if kind == "plain" and n > 2:                            # a lopped branch on the middle cell
        a.rows(16 + 6, 1, """
            .KKKK.
            KLLLDK
            KLDMDK
            KLLLDK
            .KDDK.""")
    if kind == "hollow":                                    # grass grown up in front of the opening
        a.rows(0, 11, """
            4......4..
            34.4..34.4
            3234.43234
            .343234323""")
    return a


def shrooms(a, x, y):
    a.rows(x, y, """
        .KRRK..
        KRLRRK.
        KRRRLRK
        .KLMK..
        .KLMKRK
        ..KKRLRK
        ....KMK.""")


# =================================================================== benches
def planks_top(a, x0, y0, w, h, slats):
    """a flat wooden top, planks running across"""
    for y in range(h):
        c = slats[y % len(slats)]
        a.rect(x0, y0 + y, x0 + w - 1, y0 + y, c)


def log_bench(n=2):
    """a split log, flat side up, on two stumps"""
    w = 16 * n
    a = Art(w, 16)
    for lx in (4, w - 10):
        a.rect(lx, 9, lx + 5, 14, K), a.rect(lx + 1, 9, lx + 2, 13, D), a.rect(lx + 3, 9, lx + 4, 13, K)
        a.rect(lx + 1, 14, lx + 5, 14, X)
        shade(a, [(lx + i, 15) for i in range(1, 8)] + [(lx + 6, 14), (lx + 7, 14)])
    for x in range(1, w - 1):
        for y, c in enumerate((D, L, L, L, M, L, L, K, M, D, X)):
            a.put(x, y + 2, c)
        p = x % 16
        if p in (3, 4, 5, 6, 7, 8) or p in (12, 13):
            a.put(x, 4, M)
        if p in (0, 1, 2, 14, 15, 10):
            a.put(x, 6, L)
        if p in (5, 6, 7, 13):
            a.put(x, 10, D)
    for x, s in ((1, 1), (w - 2, -1)):
        a.put(x, 2, None), a.put(x, 12, None), a.put(x + s, 12, X)
        for y in range(3, 11):
            a.put(x, y, K)
        a.put(x, 11, None), a.put(x + s, 11, K), a.put(x + s, 12, None), a.put(x + 2 * s, 12, X)
    shade(a, [(x, 13) for x in range(10, w - 10)])
    return a


def park_bench(n=2, back=False):
    """slatted bench. Facing us: backrest, then the seat seen from above. back: from behind, to face a view"""
    w = 16 * n
    a = Art(w, 24)                                          # top 8 px stand in the row above
    if back:
        for lx in (3, w - 6):
            a.rect(lx, 9, lx + 2, 21, K), a.rect(lx, 9, lx, 20, D), a.rect(lx, 22, lx + 2, 22, X)
            shade(a, [(lx + i, 23) for i in range(5)] + [(lx + 3, 22), (lx + 4, 22)])
        for x in range(2, w - 2):
            for y, c in ((8, D), (9, L), (10, M), (11, D), (12, K), (13, L), (14, M), (15, D), (16, K), (17, M), (18, D),
                         (19, X)):
                a.put(x, y, c)
        for x in (1, w - 2):
            for y in (9, 10, 11, 13, 14, 15, 17, 18):
                a.put(x, y, K)
        for lx in (4, w - 6):
            a.rect(lx, 8, lx + 1, 18, D), a.rect(lx, 8, lx, 17, M), a.rect(lx, 7, lx + 1, 7, K)
        return a
    for lx in (3, w - 6):
        a.rect(lx, 19, lx + 2, 21, K), a.rect(lx, 19, lx, 21, D), a.rect(lx, 22, lx + 2, 22, X)
        shade(a, [(lx + i, 23) for i in range(5)] + [(lx + 3, 22), (lx + 4, 22)])
    for x in range(2, w - 2):
        for y, c in ((4, D), (5, L), (6, M), (7, D), (8, L), (9, M), (10, K), (11, X),         # back
                     (12, M), (13, L), (14, D), (15, L), (16, L), (17, D), (18, M), (19, X)):   # seat, front edge
            a.put(x, y, c)
        if x < w - 6 and x > 4:
            a.put(x, 20, G3), a.put(x, 21, G2)
    for x in (1, w - 2):
        for y in (5, 6, 8, 9, 10, 12, 13, 14, 15, 16, 17, 18):
            a.put(x, y, K)
    for lx in (4, w - 6):                                   # uprights and arm rests
        a.rect(lx, 3, lx + 1, 10, D), a.rect(lx, 4, lx, 10, M), a.rect(lx, 3, lx + 1, 3, K)
    for lx in (1, w - 4):
        a.rect(lx, 11, lx + 2, 16, K), a.rect(lx + 1, 12, lx + 1, 15, L), a.rect(lx, 17, lx + 2, 17, X)
    return a


def side_bench(west=False):
    """the slatted bench end on, facing east or west: 1 wide, 2 long"""
    a = Art(16, 32)
    for y in range(2, 27):
        for x, c in ((2, K), (3, L), (4, M), (5, K), (6, D), (7, L), (8, L), (9, D), (10, L), (11, M), (12, K)):
            a.put(x, y, c)
    a.rect(3, 0, 4, 0, K), a.rect(2, 1, 5, 1, K), a.rect(3, 1, 4, 1, D)
    a.rect(6, 1, 11, 1, K), a.put(12, 2, None)
    for x in range(2, 13):                                  # near end: the back is taller, so its end is too
        for y in range(27, 30):
            a.put(x, y, (M if x < 4 else D) if x < 6 else (M if y == 27 else None))
    for y in range(27, 30):
        a.put(2, y, K), a.put(5, y, K)
    a.rect(6, 28, 12, 28, X), a.put(12, 27, K)
    a.rect(10, 29, 11, 30, K), a.rect(3, 30, 4, 30, X), a.put(2, 30, None)
    for y in (4, 25):
        a.rect(6, y, 12, y, K), a.rect(7, y - 1, 11, y - 1, L)
    if west:
        a = a.flip()
    r = 13 if west else 12
    shade(a, [(x, y) for x in (r + 1, r + 2) for y in range(6, 30)] + [(x, 30) for x in range(5, r + 2)]
          + [(x, y) for x in range(5, r + 1) for y in (28, 29)])
    return a


def picnic(n=3):
    """trestle table with a bench front and back: 3 wide, 2 deep"""
    w = 16 * n
    a = Art(w, 32)
    shade(a, [(x, y) for x in range(9, w - 2) for y in range(27, 31)] + [(x, y) for x in range(w - 5, w - 1) for y in range(13, 30)])

    def plank(x0, x1, y0, top, side):
        for x in range(x0, x1 + 1):
            for j, c in enumerate(top + side):
                a.put(x, y0 + j, c)
        for x in (x0, x1):
            for j in range(1, len(top + side) - 1):
                a.put(x, y0 + j, K)
            a.put(x, y0, None), a.put(x, y0 + len(top + side) - 1, None)

    for lx in (11, w - 13):                                 # bench legs
        a.rect(lx, 26, lx + 1, 29, K), a.rect(lx, 30, lx + 1, 30, X)
    plank(5, w - 6, 2, (D, L, L, M), (D, X))
    for lx in (9, w - 12):                                  # table legs, splayed
        a.rect(lx, 17, lx + 2, 24, K), a.rect(lx, 17, lx, 24, D)
    a.rect(12, 18, w - 13, 22, G3)
    plank(3, w - 4, 6, (D, L, L, M, D, L, L, M, D, L, M), (K, D, X))
    for x in range(7, w - 6, 11):                           # board ends
        for y in (7, 8):
            a.put(x + 3, y, M)
        a.put(x + 8, 11, M), a.put(x + 8, 12, M), a.put(x, 15, D)
    plank(5, w - 6, 22, (D, L, L, M), (D, X))
    return a


def stump(kind="plain"):
    a = Art(16, 16)
    shade(a, depth.ground_shadow(2, 9, 12, 13, 2))
    depth.extrude(a, 1, 2, depth.oval(14, 8), 4, [L], [M, D, K], K, X)
    a.rows(1, 2, """
        ....KKKKKK....
        ..KKLLLLLLKK..
        .KLLLMMMMLLLK.
        KLLMMLLLLMMLLK
        KLLMLLDDLLMLLK
        .KLLMMMMMMLLK.
        ..DKLLLLLLKD..
        ....KKKKKK....""")
    a.rows(0, 10, """
        .KMDMMDDMDDKDK..
        .KMMDMMDDKDDDKK.
        KMMDKMDMKDKDDDDK
        KDDK.KXDK.KKDKXX
        .XX...XX....XX..""")
    if kind == "mossy":
        a.rows(1, 2, """
            ....4433......
            ..4322123.....
            .42121........
            4223..........
            343...........
            .3............""")
        shrooms(a, 8, 8)
    return a


# =================================================================== rest stops
def hip_roof(a, w, d, rise, inset, lip, paint, edge):
    """a hipped roof by the footprint rule: plan w x d, ridge along the middle pulled `rise` px up. paint(face, u, v) ->
    colour, u along the face, v rows up from its eave. Covers y = 0 .. d + lip - 1"""
    ry = d // 2 - rise                                      # ridge row
    for y in range(d):
        for x in range(w):
            t = (y - ry) / (d - 1 - ry) if y >= ry else (ry - y) / ry       # 0 at the ridge, 1 at the eave
            reach = inset * (1 - t)
            if x < reach:
                f, v = "left", int(x * (d - 1 - ry) / inset)
            elif x > w - 1 - reach:
                f, v = "right", int((w - 1 - x) * (d - 1 - ry) / inset)
            else:
                f, v = ("front" if y >= ry else "back"), (d - 1 - y if y >= ry else y)
            a.put(x, y, paint(f, x, y, v))
    hips = []
    for y in range(d):
        t = (y - ry) / (d - 1 - ry) if y >= ry else (ry - y) / ry
        hips += [(round(inset * (1 - t)), y), (w - 1 - round(inset * (1 - t)), y)]
    return ry, hips


def shelter(roof="plank"):
    """5 wide, 4 deep rest shelter: hipped roof on posts, a bench along the back, a boarded floor you walk onto.
    Rows 0-1 roof, row 2 eave and bench (solid), row 3 floor (middle three cells open)."""
    w, d = 80, 32                                           # roof and eave end on an 8 px line: thatch is palette 5
    a = Art(w, 64)
    for y in range(32, 63):                                 # floor: boards away from us, shaded under the roof
        for x in range(4, w - 4):
            dark = y < 44
            a.put(x, y, ((M, D, D, K) if dark else (L, M, M, D))[x % 4])
    a.rect(4, 59, w - 5, 59, L), a.rect(4, 60, w - 5, 60, M), a.rect(4, 61, w - 5, 61, D), a.rect(4, 62, w - 5, 62, X)
    a.rect(4, 44, 4, 62, K), a.rect(w - 5, 44, w - 5, 62, K)
    a.rect(6, 63, w - 5, 63, G3), shade(a, [(w - 4, y) for y in range(42, 64)] + [(w - 3, y) for y in range(44, 64)])
    for x in range(12, w - 12):                             # bench
        for y, c in ((36, K), (37, D), (38, D), (39, K), (40, M), (41, L), (42, L), (43, M), (44, D), (45, K)):
            a.put(x, y, c)
        if x % 16 not in (4, 5):
            a.put(x, 46, K), a.put(x, 47, D if x % 4 else K)
        else:
            a.put(x, 46, K), a.put(x, 47, K), a.put(x, 48, X)
    for x in (12, w - 13):
        a.rect(x, 37, x, 45, K)
    for x0 in (5, w - 10):                                  # posts
        for y in range(36, 62):
            for i, c in enumerate((K, L, M, D, K)):
                a.put(x0 + i, y, c if y > 40 else (K, M, D, D, K)[i])
        a.rect(x0, 62, x0 + 4, 62, X)
        a.rect(x0 - 1, 58, x0 + 5, 61, K), a.rect(x0, 58, x0 + 3, 58, L), a.rect(x0, 59, x0 + 3, 60, M), a.put(x0 + 4, 59, D), a.put(x0 + 4, 60, D)
        a.rect(x0 - 1, 62, x0 + 5, 62, X)
    if roof == "plank":
        def paint(f, x, y, v):                              # boards run down each slope, in two overlapping tiers
            if f == "back":
                return D if x % 6 == 5 else L
            u, low = (x if f == "front" else y * 2), v < 11
            if v == 11:
                return {"front": K, "left": D, "right": K}[f]
            if v == 10:
                return {"front": L, "left": L, "right": M}[f]
            j = (u + (0 if low else 3)) % 6
            return {"front": (L, M, M, M, M, D), "left": (L, L, L, L, M, M), "right": (M, D, D, D, D, K)}[f][j]
        edge, ridge, lipc, under = K, (L, D), (L, M, D, X), X
    else:
        def paint(f, x, y, v):
            if f == "back":
                return T1 if (x + y) % 5 else T2
            ragged = v + (0, 1, 0, 2, 1, 0, 1, 2)[(x if f == "front" else y) % 8]
            j = ragged % 9
            base = {"front": (T4, T3, T2, T2, T2, T2, T2, T1, T1), "left": (T3, T2, T1, T1, T1, T1, T1, T1, T1),
                    "right": (T4, T4, T4, T3, T3, T3, T3, T3, T3)}[f]
            c = base[j]
            if j in (3, 4, 5) and (x if f == "front" else y) % 4 == 1:
                c = {"front": T3, "left": T2, "right": T4}[f]
            return c
        edge, ridge, lipc, under = T6, (T1, T4), (T2, T3, T4, T7), T7
    ry, hips = hip_roof(a, w, d - 4, 8, 22, 4, paint, edge)
    e = d - 4
    for j, c in enumerate(lipc):                            # eave: where the roof turns over
        a.rect(0, e + j, w - 1, e + j, c)
    if roof != "plank":
        for x in range(w):                                  # ragged thatch hem
            a.put(x, e + 2, T4 if x % 3 else T6)
            if x % 5 in (1, 2):
                a.put(x, e + 3, T4)
    for x, y in hips:
        a.put(x, y, ridge[0] if x < w // 2 else ridge[1])
    for x in range(22, w - 22):
        a.put(x, ry, ridge[0]), a.put(x, ry + 1, ridge[1])
    for y in range(e + 4):
        a.put(0, y, edge), a.put(w - 1, y, edge)
    a.rect(1, 0, w - 2, 0, edge)
    for x in (0, w - 1):
        a.put(x, 0, None), a.put(x, e + 3, None)
    return a


def notice():
    """trail map under a little shingle roof, 2 wide: 32x32"""
    a = Art(32, 32)
    for x0 in (4, 25):
        for y in range(10, 30):
            for i, c in enumerate((L, M, K)):
                a.put(x0 + i, y, c)
        a.rect(x0, 30, x0 + 2, 30, X), shade(a, [(x0 + i, 31) for i in range(1, 6)] + [(x0 + 3, 30), (x0 + 4, 30)])
    a.rect(5, 11, 26, 25, K), a.rect(6, 12, 25, 24, L), a.rect(7, 13, 25, 24, M)
    a.rect(7, 13, 24, 23, g2), a.rect(5, 26, 26, 26, X)     # the map: woods, river, trail, "you are here"
    a.rows(7, 13, """
        22333222GGw2222222
        2333332222Gw222LL2
        233433222GGw2LLL22
        22333222GGw2L22322
        2222LLLLLLLLL23332
        222L222GGw2223433.
        2LLL22GGw22222332.
        2L2222Gw222LLL222.
        LL22RRGw2LLL222222
        2222RRGwL222233322
        2222222Gw22223332.""")
    for x in range(7, 25):
        for y in range(13, 24):
            if a.get(x, y) is None:
                a.put(x, y, g2)
    for x in range(2, 30):                                  # roof: far slope, ridge, near slope, eave
        for y, c in ((2, D), (3, L), (4, K), (5, M), (6, M), (7, D), (8, M), (9, M), (10, K), (11, X)):
            a.put(x, y, c)
        if x % 5 == 1:
            a.rect(x, 5, x, 9, D)
        elif x % 5 == 2:
            a.rect(x, 5, x, 9, L)
        else:
            a.put(x, 7, M)
    for x in (2, 29):
        for y in range(3, 11):
            a.put(x, y, K)
        a.put(x, 11, None), a.put(x, 2, None)
    return a


def arrows():
    """trail signpost, two boards pointing either way"""
    a = Art(16, 24)
    for y in range(3, 21):
        for i, c in enumerate((K, L, D, K)):
            a.put(6 + i, y, c)
    a.rect(7, 2, 8, 2, K), a.rect(7, 3, 8, 3, L), a.rect(6, 21, 9, 21, X)
    shade(a, [(x, 22) for x in range(7, 13)] + [(10, 21), (11, 21), (12, 21)])
    a.rows(2, 5, """
        KKKKKKKKKKK..
        KLLLLLLLLLLK.
        KLKMKKMKMKMLK
        KMMMMMMMMMDK.
        XXXXXXXXXXX..""")
    a.rows(0, 11, """
        ..KKKKKKKKKKK
        .KLLLLLLLLLLK
        KLMKMKKMKKMDK
        .KMMMMMMMMMDK
        ..XXXXXXXXXXX""")
    return a


S1, S2, S3, S4, S5, S6 = (213, 213, 213), (164, 164, 164), (131, 131, 139), (65, 49, 65), (156, 115, 115), (98, 65, 82)


def firepit():
    """cold fire ring, palette 3 (stone greys and bark browns)"""
    a = Art(16, 16)
    for x, y in depth.oval(12, 8):
        a.put(2 + x, 4 + y, S4)
    key = {"a": S1, "b": S2, "c": S3, "x": S4, "m": S5, "n": S6, "t": (189, 148, 139), "s": G2}

    def rows(x0, y0, t):
        for y, r in enumerate(t.split()):
            for x, ch in enumerate(r):
                if ch in key:
                    a.put(x0 + x, y0 + y, key[ch])
    for x, y, s in ((2, 2, 0), (6, 1, 1), (10, 2, 0), (0, 5, 1), (12, 5, 1)):
        rows(x, y, (".ab. abbc bbcc .xx.", ".aa. abbc bccx .xx.")[s])
    rows(4, 4, ".tt..mm. mtmmtmmn .nmttmn. .mtnmtm. mtn..mtn")
    for x, y, s in ((1, 9, 0), (11, 9, 0), (4, 11, 1), (8, 11, 1)):
        rows(x, y, (".ab. abbc bbcc xxxx", ".aa. abbc bccx xxxx")[s])
    for x, y in depth.ground_shadow(1, 9, 13, 13, 2):
        if a.get(x, y) is None:
            a.put(x, y, G2)
    return a


def bin_():
    """slatted litter bin with a lid, so nothing gets at it"""
    a = Art(16, 24)
    shade(a, depth.ground_shadow(3, 16, 12, 21, 2))
    depth.extrude(a, 3, 8, depth.oval(10, 6), 9, [D], [M, M, D, D], K, X)
    for y in range(13, 22):
        for x in (5, 7, 10):
            if a.get(x, y) not in (None, K, X):
                a.put(x, y, K)
    for x in range(4, 12):
        if a.get(x, 17) not in (None, K, X):
            a.put(x, 17, X)
    depth.extrude(a, 2, 4, depth.oval(12, 7), 2, [L, M], [M, D], K, X, lip=L)
    a.rect(6, 6, 9, 6, K), a.rect(6, 7, 9, 7, D)
    return a


def birdbox():
    a = Art(16, 32)
    for y in range(14, 29):
        for i, c in enumerate((K, M, K)):
            a.put(6 + i, y, c)
    a.rect(6, 29, 8, 29, X), shade(a, [(x, 30) for x in range(7, 12)] + [(9, 29), (10, 29)])
    a.rows(2, 1, """
        ...KKKKK...
        ..KLLLLLK..
        .KLMMMMMDK.
        KLMMMMMMMDK
        KDDDDDDDDDK
        .XLMMMMMDX.
        ..KLMXXMDK.
        ..KLMXXMDK.
        ..KLMMMMDK.
        ..KLMKMMDK.
        ..KLMMMMDK.
        ..KDDDDDDK.
        ...XXXXXX..""".replace("            ", ""))
    return a


def hide(n=3):
    """bird hide: a plank screen with viewing slots, a sloping cover on top. Left / middle / right, 2 rows."""
    w = 16 * n
    a = Art(w, 32)
    for x in range(2, w - 2):
        for y in range(10, 29):
            a.put(x, y, (L, M, M, D)[x % 4])
        a.put(x, 29, X)
        for y, c in ((11, K), (12, D), (19, L), (20, K)):
            a.put(x, y, c)
    for i in range(n):                                      # slots, set back
        a.rect(16 * i + 3, 14, 16 * i + 12, 18, K), a.rect(16 * i + 4, 15, 16 * i + 12, 17, X)
        a.rect(16 * i + 3, 18, 16 * i + 12, 18, L)
    for x in (2, w - 3):
        a.rect(x, 10, x, 28, K)
    for x in range(0, w):                                   # cover: top face 8 px, then its edge
        for y, c in ((2, D), (3, L), (4, L), (5, M), (6, M), (7, M), (8, L), (9, D), (10, X)):
            a.put(x, y, c)
        if x % 8 == 5:
            a.rect(x, 3, x, 8, D)
    for x in (0, w - 1):
        a.rect(x, 3, x, 9, K), a.put(x, 2, None), a.put(x, 10, None)
    shade(a, [(x, 30) for x in range(4, w - 1)] + [(w - 2, y) for y in range(14, 31)])
    a.rows(3, 25, "4..4..\n34.34.\n323234\n.3233.\n.....".replace("\n", "\n"))
    a.rows(w - 12, 26, "..4...\n4.34.4\n323233\n.3232.")
    return a


def fence(links):
    """low log rail; links: any of "nesw". One post in the middle of the cell"""
    a = Art(16, 16)

    def rail(y, x0, x1):
        a.rect(x0, y, x1, y, L), a.rect(x0, y + 1, x1, y + 1, D), a.rect(x0, y + 2, x1, y + 2, K)
    if "n" in links:
        a.rect(6, 0, 6, 5, K), a.rect(7, 0, 7, 5, L), a.rect(8, 0, 8, 5, M), a.rect(9, 0, 9, 5, K)
    if "s" in links:
        a.rect(6, 12, 6, 15, K), a.rect(7, 12, 7, 15, L), a.rect(8, 12, 8, 15, M), a.rect(9, 12, 9, 15, K)
    for s, x0, x1 in (("w", 0, 5), ("e", 10, 15)):
        if s in links:
            rail(4, x0, x1), rail(9, x0, x1)
            a.rect(x0, 13, x1, 13, G2)
    a.rows(5, 1, """
        .KKKK.
        KLLLMK
        KLMMDK
        KDDDKK
        KLMDDK
        KLMDDK
        KLMDDK
        KLMDDK
        KLMDDK
        KLMDDK
        KLMDDK
        KDMDDK
        .XXXX.""")
    if "s" in links:
        a.rect(7, 13, 8, 15, M), a.rect(7, 13, 7, 15, L)
    shade(a, [(11, 13), (10, 14), (9, 14), (11, 12), (8, 14)] if "s" not in links else [])
    return a


# =================================================================== growing things
def lily(kind=0):
    a = Art(16, 16)
    pads = (((1, 2, 8, 6), (8, 9, 7, 5)), ((6, 4, 9, 7), (1, 11, 6, 4), (1, 1, 5, 4)))[kind]
    for x0, y0, w, h in pads:
        m = depth.oval(w, h)
        for x, y in m:
            edge = (x, y + 1) not in m
            a.put(x0 + x, y0 + y, g4 if edge else g2 if y < h - 2 and x < w - 2 else g3)
        a.put(x0 + 2, y0 + 1, g1), a.put(x0 + 3, y0 + 1, g1)
        a.put(x0 + w // 2, y0, None), a.put(x0 + w // 2, y0 + 1, g4)
    if kind:
        a.rows(8, 3, ".L.L.\nLrLrL\n.LRL.\n..L..")
    return a


def reeds(kind=0):
    a = Art(16, 16)
    art = ("""
        ...........K....
        ..K........D....
        ..D...K....D.4..
        ..D...D....K.2..
        ..K.4.D.4..34.2.
        .23.2.K.2.134.2.
        .2342.3423.34.3.
        .2.3223.32.3423.
        ..2.323.32.3423.
        ..2.3234324323..
        ..3233432433234.
        ..3433432433234.
        ...343433434343.
        ...443444344443.
        ....4444444444..
        ................""", """
        ................
        ....4......1....
        ....2..4...2.4..
        .4..2..2..22.2..
        .2..34.2..2.42..
        .24.32.32.2.32..
        ..2.332.32324324
        ..34233.3232332.
        ..3423343232332.
        ...342334323343.
        ...343334333443.
        ....44344344344.
        .....4444444444.
        ................""")[kind]
    return a.rows(0, 0, art)


def fern():
    return Art(16, 16).rows(0, 0, """
        ................
        ......4...44....
        ..44..24.4124...
        .4124.234124....
        42.3124232344...
        4.4432423234124.
        .412234312323.24
        4123433432344..4
        42.4234334324...
        4.4233433433244.
        .4124.34343.4124
        .42..4233324..24
        .4..424.4.424..4
        ....44S.SS.44...
        ......SSSS......
        ................""")


def toadstools():
    a = Art(16, 16)
    a.rows(1, 2, """
        ...KKKK.......
        .KKrrRRKK.....
        KrLLrRRLRK....
        KrLrRRRRRK....
        KRRRLRRRRK....
        .KKKKKKKK.KKK.
        ...KLMK..KrRRK
        ...KLMK.KrLRRK
        ...KLMK.KRRRLK
        ..4KLMK4.KKKK.
        .43KLMK34KLMK4
        .323KK3233KK32
        ..SSSSS..SSSS.""")
    return a
