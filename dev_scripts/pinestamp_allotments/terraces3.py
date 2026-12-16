"""Pinestamp Terraces as the owner asked for them on 2026-12-16: look C (clay banks and stakes on a winding hillside), and
  - the aquifer is a rock face along the whole top edge, built from General's own cliff. Only the wet layer in it is new
  - the paddies run the width of the map and off both sides of the screen. A cross bank stops the player 7 cells short of the edge,
    so the border is never seen. (What's past the bank belongs to the same strip, and is planted and cut with it.)

50 x 36, joined to the farm at offset 0: the path is columns 24-25 in both. install_terraces.py packs what this draws.

Layers, one palette each:  w water and mud   b bund, wall, stair   r rice   s the wet layer and what runs out of it
"""
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from PIL import Image, ImageDraw, ImageFont
from world import *                                                         # noqa: F401,F403

W, H = 50, 36
SL, SR = 24, 25                                                             # the stair's columns
TOP = (8, 12, 16, 20)                                                       # first row of each terrace, highest first. The channel under the cliff is one more
BUND, FACE = 5, 11                                                          # px of bund top and of wall below it: one row
DYKE = 17                                                                   # the cross bank, in columns from the stair: x = 6 and 43
LEDGE, SEAM, FALL, FOOT = 1, 3, 4, 5                                        # the cliff's rows. FOOT is General's rock standing in water

# ------------------------------------------------------------------ palettes: only colours that are already in the game's own
G0, G1, G2, G3 = (164, 213, 197), (115, 197, 164), (65, 180, 131), (24, 164, 106)                       # General 2, grass
B1, B2, B3, B4 = (180, 255, 131), (131, 197, 98), (57, 139, 49), (57, 82, 0)                            # General 2, leaves
T1, T2, T3, T4, T5, T6, T7 = (238, 213, 205), (222, 180, 164), (189, 148, 139), (156, 115, 115), (131, 90, 90), (98, 65, 82), (65, 49, 65)      # General 3, rock
GL, WL, WM, WD, WK, SH, SM = (222, 230, 238), (148, 213, 246), (115, 189, 246), (82, 139, 197), (74, 115, 172), (156, 180, 222), (156, 164, 189)   # General 0 and 4, farm 12
N1, N2 = (57, 82, 156), (41, 65, 139)                                       # General 4, deep water
R1, R2, R3 = (172, 230, 106), (98, 180, 74), (41, 115, 65)                  # the farm's crops
Y1, Y2, Y3, Y4 = (246, 230, 148), (222, 189, 98), (189, 139, 65), (131, 90, 57)                         # the farm's hay
PALS = {"w": [GL, WL, WM, WD, WK, SH, SM, T3, T4, T5, T6, G1, G2, B2, B3],
        "b": [B1, B2, B3, B4, G0, G1, G2, G3, T1, T2, T3, T4, T5, T6, T7],
        "r": [R1, R2, R3, Y1, Y2, Y3, Y4, WD, WK, WL, WM],
        # slots 2, 8, 11, 12 and 13 are the ones General's waterfall tiles (496, 497, animated) use: this palette turns them the paddies' blue
        "s": [T1, GL, T2, T3, T4, T5, T6, WM, N1, N2, WL, WM, WD, T7, WK]}
FALLS = {13: WD, 12: WM, 11: WL, 2: GL, 8: WM}

# ------------------------------------------------------------------ the hillside's shape
# Runs from the stair outwards, +1 = the contour climbs one row across that column. It stays within a row of the middle, all the way out
LINES = ([0] * 3 + [1] + [0] * 3 + [-1] + [0] * 3 + [-1] + [0] * 3 + [1] + [0] * 5 + [1] + [0] * 9,
         [0] * 4 + [-1] + [0] * 4 + [1] + [0] * 4 + [1] + [0] * 4 + [-1] + [0] * 11)
N = 24                                                                      # columns in each half
CLIFF = Image.new("RGB", (48, 16))                                          # General's cliff front, a row of cliff foot in water, its ledge
for _i, _m in enumerate((0x079, 0x0b1, 0x071)):
    tsio.Pair("primary/general", "secondary/pinestamp_allotments").render_meta(CLIFF, _m, _i * 16, 0)
ROCK = {(x, y): CLIFF.getpixel((x, y)) if CLIFF.getpixel((x, y)) != (131, 131, 139) else T6 for x in range(48) for y in range(16)}        # (the cliff's own foot is grey)


class Hill:
    def __init__(self, built):
        self.built = built
        self.L = {k: {} for k in "wbrs"}
        self.cells = {}                                                     # (x, y) -> ("rice" | "wade" | "bank", terrace, side)
        self.falls = {}                                                     # (x, y, quadrant) -> General's animated tile

    def col(self, side, d):
        return SL - 1 - d if side == 0 else SR + 1 + d

    def rows_up(self, side, d):
        return sum(LINES[side][:d])

    def off(self, side, X):
        """pixels the contour has climbed at X pixels from the stair"""
        d, r = divmod(X, 16)
        return sum(LINES[side][:d]) * 16 + LINES[side][d] * (r + 1)

    def px(self, side, X):
        return SL * 16 - 1 - X if side == 0 else (SR + 1) * 16 + X

    def put(self, l, x, y, c):
        if 0 <= x < W * 16 and 0 <= y < H * 16 and c:
            for o in "wbrs":                                                # what is drawn last covers the rest
                if o != l and not (l == "r" and o == "w"):
                    self.L[o].pop((x, y), None)
            self.L[l][x, y] = c

    # -------------------------------------------------------------- the bund and wall along the front of a terrace, or of the channel (k = -1)
    def front(self, k, side, X):
        return ((TOP[k] if k >= 0 else TOP[0] - 4) + 3) * 16 + BUND - self.off(side, X)

    def edge(self, k, side, shift=0):
        near = [(dx, int((BUND ** 2 - dx * dx) ** .5)) for dx in range(-BUND + 1, BUND)]
        for X in range(N * 16):
            front, x = self.front(k, side, X), self.px(side, X)
            bund = min(self.front(k, side, X + dx) - r for dx, r in near if X + dx >= 0)
            if not LINES[side][X // 16]:                                    # rice cells hold water and nothing else
                bund = front - BUND
            for y in range(bund, front):
                self.put("b", x, y, self.bund(X, y - bund, front - 1 - y))
            for d in range(FACE):
                self.put("b", x, front + d, self.wall(X, d, FACE))

    def bund(self, x, i, j):
        """trodden clay, a little turf along the front. i: px from the water, j: px from the wall"""
        return T5 if i == 0 else T3 if i == 1 else T2 if j >= 1 else B3 if x % 8 in (0, 1, 2, 5) else T4

    def wall(self, x, d, h):
        """clay, shored up with stakes and a rail. Repeats every 16 px, or every block would be its own tiles"""
        u = x % 16
        if 6 <= u <= 9:
            return T1 if d == 0 and u < 9 else T2 if u == 6 else T3 if u < 9 else T5
        if d >= h - 1:
            return T6
        if d in (3, 4):
            return T2 if d == 3 else T5
        if d == 5 or u == 10:
            return T6
        return T5 if (u * 5 + d * 9) % 13 < 3 or d < 2 else T4

    # -------------------------------------------------------------- one half terrace
    def half(self, k, side, stage):
        for X in range(N * 16):
            back, front = TOP[k] * 16 - self.off(side, X), self.front(k, side, X)
            x, flat = self.px(side, X), not LINES[side][X // 16]
            for y in range(back, front):
                u = y - back
                self.put("w", x, y, WK if u < 2 else WD if u < 5 else self.water(u, front - BUND - y, X, y, flat))
        self.edge(k, side)
        for d in range(N):
            x, y0 = self.col(side, d), TOP[k] - self.rows_up(side, d)
            if d == DYKE:
                self.dyke(x, y0, side)
                for j in range(3):
                    self.cells[x, y0 + j] = ("bank", k, side)
            elif not LINES[side][d]:
                self.cells[x, y0 + 1] = ("wade", k, side)
                self.cells[x, y0] = self.cells[x, y0 + 2] = ("rice", k, side)
            else:
                lo = min(y0, y0 - LINES[side][d])
                self.cells[x, lo + 1] = self.cells[x, lo + 2] = ("wade", k, side)
        if stage:
            for (x, y), v in sorted(self.cells.items()):
                if v == ("rice", k, side):
                    self.rice(x, y, stage, self.cells.get((x, y - 1), ("",))[0] == "wade")
        for d in ((1, 10, 20), (6, 13, 21))[side] if k % 2 else ((5, 13, 22), (2, 11, 18))[side]:        # on down to the next terrace
            if k < 3:
                self.spill(x0=self.col(side, d) * 16, y0=(TOP[k] + 3 - self.rows_up(side, d)) * 16)

    def water(self, u, f, X, y, flat):
        """shallow: pale margins where the mud comes up, ripples, and patches of mud showing along the row you wade"""
        i = X % 16
        if f <= 3:
            return SM if f <= 1 else SH if f <= 2 or (X + y) % 4 < 2 else WM
        if not flat:                                                        # the bends: plain water, one glint
            return WL if y % 16 == 5 and 4 < i < 11 else WM
        if u == 5 and i % 8 in (1, 2, 3):
            return WD
        v = u - 16
        if 0 <= v < 16:
            for y0, x0, rows in ((1, 0, (7, 12, 9)), (9, 7, (8, 12, 6))):
                j = v - y0
                if 0 <= j < 3:
                    q = (i - x0 + (0, 2, 1)[j]) % 16
                    if q < rows[j]:
                        return SM if j == 1 and 3 <= q < 9 else SH
            return WL if v == 7 and i in (2, 3, 4) or v == 14 and i in (11, 12, 13, 14) else WM
        return WL if u % 8 == 4 and (i + 8 * (u // 8 % 2)) % 16 < 4 else WM

    def dyke(self, cx, y0, side):
        """the cross bank that stops the player: the same clay, seen along its length"""
        for y in range(y0 * 16, (y0 + 3) * 16 + 1):
            v = y % 16
            for i in range(4, 14):
                c = {4: T5, 5: T2, 6: T2, 7: T2, 8: T2, 9: T3, 10: T4, 11: T6, 12: WK, 13: WD}[i]
                if i in (5, 9) and v in (2, 3, 7, 12):
                    c = B3 if v != 7 else B2
                if i in (7, 8) and v in (5, 13):
                    c = T3
                if i < 12:
                    self.put("b", cx * 16 + i, y, c)
                elif y >= y0 * 16 + 5 and y < (y0 + 3) * 16 - 3:
                    self.put("w", cx * 16 + i, y, c)

    # -------------------------------------------------------------- rice
    SEED = ("..l", "l.m", "mlm", ".m.", "ddd")
    YOUNG = ("..l....l", ".lm..lm.", ".lm.lmm.", "l.mlm.md", "lm.mm.md", ".mmmmmd.", ".dmmmdd.", "..dmdd..", "..kdkk..")
    YOUNG2 = ("....l...", ".l..lm..", ".ml.mm.l", "..mlm.lm", "lm.mmlmd", ".mmmmmd.", ".dmmdmd.", "..dmdd..", "..kkdk..")
    RIPE = ("..11..1.", ".1221122", "1223.223", "12231223", "23l3233m", "3.lm23.m", ".dmm3md.", "..dmmd..", "..4dd4..")
    RIPE2 = (".11..11.", "12211223", "22311223", "23.12232", "3ml1233m", ".mlm23md", ".dmmmmd.", "..dmmd..", "..4dd4..")
    KEY = {"l": R1, "m": R2, "d": R3, "k": WK, "1": Y1, "2": Y2, "3": Y3, "4": Y4}

    def rice(self, cx, cy, stage, tips):
        def stamp(rows, x0, base):
            for j, r in enumerate(rows):
                y = base - len(rows) + 1 + j
                if 0 <= y < 16 or (tips and y < 0):
                    for i, c in enumerate(r):
                        if c != "." and 0 <= x0 + i < 16:
                            self.put("r", cx * 16 + x0 + i, cy * 16 + y, (WD if c == "d" and stage == "Seedling" else self.KEY[c]))
        if stage == "Seedling":
            for base, xs in ((7, (1, 6, 12)), (14, (1, 6, 12))):
                for x in xs:
                    stamp(self.SEED, x, base)
            return
        A, B = (self.YOUNG, self.YOUNG2) if stage == "Young" else (self.RIPE, self.RIPE2)
        stamp(B, 4, 8), stamp(A, -4, 8), stamp(A, 12, 8)
        stamp(A, 0, 15), stamp(B, 8, 15)
        if tips:                                                            # the front row stands tall enough to cover a wader's feet
            t = A if stage == "Ripe" else B
            for j, r in enumerate(t[:3]):
                for i, c in enumerate(r * 2):
                    if c != ".":
                        self.put("r", cx * 16 + i, cy * 16 - 3 + j, self.KEY[c])

    # -------------------------------------------------------------- water over a wall: 8 px wide and on the tile grid, all in the water's palette
    def spill(self, x0, y0):
        for v in range(16):
            for i in range(8):
                if i in (0, 7):
                    c = (T3 if v < BUND else T4) if i == 0 else T6
                elif v < BUND:
                    c = WD if i == 1 else WL if v == BUND - 1 else WM
                elif v >= 14:
                    c = GL if (i + v) % 3 else WL
                else:
                    c = (WD, WL, GL, WL, WM, WD)[i - 1] if (v + i) % 5 else GL
                self.put("w", x0 + i, y0 + v, c)

    # -------------------------------------------------------------- the aquifer
    # what runs out of the wet layer in each column: t a trickle, L / R half a cell of waterfall, F a whole one
    RUNS = ".t.L...FF..t.R.t..L..F.t"

    def cliff(self, world):
        for x in range(W):
            for y in range(FOOT):
                world.set(x, y, 0x079)
            world.set(x, LEDGE, 0x071)
            world.set(x, FOOT, 0x0b1)
        wave = (0, 0, 0, 1, 1, 1, 0, 0, -1, -1, -1, 0, 0, 1, 1, 0)
        for x in range(W * 16):                                             # the wet layer: the rock above hangs over it, and it's full of water
            i = x % 16
            a = 3 + wave[i]
            for v in range(16):
                u = v - a
                if u < 0 or u >= 9:
                    c = ROCK[i, v]
                    if v == a + 9:
                        c = T2 if i % 8 not in (3, 7) else T3               # the sill catches the light
                else:
                    c = (T7, T7, N2, N2, N1, WK, WD, WM if (i * 5) % 16 > 4 else WL, WL if i % 5 else GL)[u]
                self.put("s", x, SEAM * 16 + v, c)
        for x in range(W):
            r = self.RUNS[(x - SL + 7) % 24]
            qs = {"L": (0,), "R": (1,), "F": (0, 1)}.get(r, ())
            for q in qs:
                for v in range(11, 16):
                    for i in range(8):
                        self.put("s", x * 16 + q * 8 + i, SEAM * 16 + v, (WL, GL, WL, WM, WM)[v - 11])
                for h in (0, 1):
                    self.falls[x, FALL, h * 2 + q] = 496 + h
                    t = world.pair.tile(496 + h)
                    for v in range(8):
                        for i in range(8):
                            self.put("s", x * 16 + q * 8 + i, FALL * 16 + h * 8 + v, FALLS[t[v][i]])
            lands = [(q * 8, 8) for q in qs]
            if r == "t":
                lands = [(6, 3)]
                for y in range(SEAM * 16 + 11, FOOT * 16):
                    for i in range(-1, 4):
                        c = T6 if i in (-1, 3) else GL if (y + i * 3) % 7 < 2 else WL
                        self.put("s", x * 16 + 6 + i, y, c)
                for v in range(16):                                         # the rock either side of it, in this layer's palette
                    for i in range(16):
                        if (x * 16 + i, FALL * 16 + v) not in self.L["s"]:
                            self.put("s", x * 16 + i, FALL * 16 + v, ROCK[i, v])
            if lands:
                for v in range(16):
                    for i in range(16):
                        c = ROCK[16 + i, v]
                        for a, w in lands:
                            if a <= i < a + w and v < 8:
                                c = GL if v % 8 in (2, 3) else WL if (v + i // 3) % 4 else WM
                            elif a - 2 <= i < a + w + 2 and 8 <= v < 12:
                                c = GL if (i * 3 + v) % 4 else WL
                            elif v == 13 and (i in (a - 2, a - 1, a + w, a + w + 1) or a < i < a + w - 1):
                                c = WL
                        self.put("s", x * 16 + i, FOOT * 16 + v, c)
        # the channel under it, held by a bank like all the others
        for side in (0, 1):
            for X in range(N * 16):
                for y in range((FOOT + 1) * 16, self.front(-1, side, X)):
                    f = self.front(-1, side, X) - BUND - y
                    self.put("w", self.px(side, X), y, self.water(99, f, X, y, False))
            self.edge(-1, side)
            if self.built == 4:                                             # nothing to feed until the top terrace is back
                for d in ((1, 9), (7, 12))[side]:
                    self.spill(self.col(side, d) * 16, (TOP[0] - 1 - self.rows_up(side, d)) * 16)

    # -------------------------------------------------------------- a terrace nobody has looked after. Nothing in it can be walked on
    def ruin(self, k, side, world):
        runs = []
        for d in range(N):                                                  # only the flat runs still stand. The bends went first
            x, y0 = self.col(side, d), TOP[k] - self.rows_up(side, d)
            gone = LINES[side][d] or (d * 3 + k * 5 + side * 2) % 7 == 0
            if not gone:
                runs.append(d)
            for y in range(TOP[k] - 1, TOP[k] + 5):
                if not (y0 <= y < y0 + 4 or LINES[side][d] and y0 - LINES[side][d] <= y < y0 + 4 - LINES[side][d]):
                    continue
                v = (x * 5 + y * 11 + x * x * 3 + x * y * 2 + y * y) % 17
                m = 0x00d if v < 4 else 0x00e if v < 8 else 0x015 if v < 10 else 0x0e0 if v == 10 else GRASS
                if y == y0 + 3 or k == 3 and y > y0 + 2:
                    m = 0x00e if v < 9 else 0x00d if v < 14 else 0x0e0
                if world.g.get((x, y)) == GRASS:
                    world.set(x, y, m)
        for d in runs:
            x, y = self.col(side, d) * 16, (TOP[k] + 3 - self.rows_up(side, d)) * 16
            world.set(x // 16, y // 16, GRASS)
            lo, hi = d - 1 in runs or d == 0, d + 1 in runs                 # is there wall on the stair's side, and on the other
            for X in range(16):
                px = x + (15 - X if side == 0 else X)
                end = min(16 if lo else X, 16 if hi else 15 - X)
                top = 4 + (0, 1, 0, 0, 1, 1, 0, 0, 0, 1, 1, 0, 0, 1, 0, 0)[X] + (6, 5, 3, 2, 2, 1, 1)[min(end, 6)] * (end < 6)
                hang = (2, 3, 4, 3, 2, 2, 4, 5, 3, 2, 3, 5, 4, 2, 3, 2)[X]
                for v in range(top, 16):
                    if end == 0 and v < 12:
                        continue
                    c = self.wall(X, v - 5, FACE) if v >= 5 else B2
                    c = {T1: T3, T2: T3, T3: T4}.get(c, c)
                    if v - top < hang:
                        c = B2 if v - top < 2 else B3
                    self.put("b", px, y + v, c)

    # -------------------------------------------------------------- the stair, with a step out over the channel at the top
    def stair(self):
        x0 = SL * 16
        for k in range(-1, 4):
            first = TOP[k] if k >= 0 else TOP[0] - 4
            ok = k < 0 or 3 - k < self.built
            for y in range(first * 16, (first + 4) * 16):
                row, v = y - first * 16, y % 16
                if not ok and row < 48 or k < 0 and row < 32:
                    continue
                for a in range(32):
                    kerb = a < 4 or a > 27
                    if row >= 48:                                           # four steps, each a tread you look down on and a riser
                        good = ok and (k >= 0 or self.built == 4)
                        s = v % 4
                        if kerb:
                            i = a if a < 4 else a - 28
                            c = T1 if i == 1 and v % 8 < 6 else T2 if i in (1, 2) else T4 if i == 0 else T6
                            c = T6 if v % 8 == 7 else c
                        else:
                            c = T1 if s == 0 else T2 if s == 1 else T4 if s == 2 else T6
                            if not good and (a * 5 + (y // 4) * 9) % 13 < 5:
                                c = {T1: B2, T2: B3, T4: B3, T6: B4}[c]
                        if not good:
                            c = {T1: T3, T2: T3}.get(c, c)
                    elif kerb and (k < 0 or not 16 <= row < 32):
                        i = a if a < 4 else a - 28
                        c = (T5, T2, T2, T4)[i] if v % 8 != 7 else T5
                    elif kerb:                                              # a flat stone to step off into the paddy
                        c = T2 if row < 29 and row > 17 else T4
                    else:                                                   # the landing: flagstones, kept quiet
                        e = (a - 4 + (row // 8 % 2) * 4) % 8
                        c = T4 if row % 8 == 7 or e == 7 else T2 if row % 8 == 0 and e < 5 else T3
                        if row < 2:
                            c = T4
                    if k < 0 and row < 34:                                  # its far edge, over the water
                        c = T5 if row == 32 else T2
                    self.put("b", x0 + a, y, c)

    # -------------------------------------------------------------- packing: what the tileset will hold
    def pack(self, world):
        """{cell: (bottom, top)}, each four quadrants of None, ("g", entry), ("f", General's waterfall tile) or (palette, rows of colours)"""
        tiles = {}
        for l, d in self.L.items():
            for (x, y), c in d.items():
                assert c in PALS[l], (l, c, x, y)
                tiles.setdefault((x // 16, y // 16), {}).setdefault((y // 8 % 2) * 2 + x // 8 % 2, {}).setdefault(l, {})[x % 8, y % 8] = c
        out, self.clash, self.bad = {}, 0, []
        for cell, quads in tiles.items():
            base = world.pair.meta(world.g[cell])
            bottom, top = [None] * 4, [None] * 4
            for q in range(4):
                ls = quads.get(q, {})
                under = [("g", e) for e in (base[q], base[q + 4]) if e & 1023]
                if (cell[0], cell[1], q) in self.falls:
                    bottom[q] = ("f", self.falls[cell[0], cell[1], q]); continue
                if not ls:
                    bottom[q], top[q] = (under + [None, None])[:2]
                    continue
                got = [(l, ls[l]) for l in "wbrs" if l in ls]
                full = len({p for l, v in got if l != "r" for p in v}) == 64
                if not full and len(got) + len(under) > 2:                  # three things in one tile: the grass goes into the art's own layer
                    if world.g[cell] != GRASS or "b" not in ls:
                        self.clash += 1; self.bad.append((cell, q, hex(world.g[cell]), sorted(ls))); continue
                    t, cols = world.pair.tile(base[q] & 1023), world.pair.pal(2)
                    for y in range(8):
                        for x in range(8):
                            if all((x, y) not in v for l, v in got):
                                ls["b"][x, y] = cols[t[y][x]]
                    full = True
                got = [(l, tuple(tuple(v.get((x, y)) for x in range(8)) for y in range(8))) for l, v in got]
                stack = ([] if full else under) + got
                if len(stack) > 2:
                    self.clash += 1; self.bad.append((cell, q, hex(world.g[cell]), sorted(ls))); continue
                bottom[q], top[q] = (stack + [None])[:2]
            out[cell] = (tuple(bottom), tuple(top))
        return out

    def report(self, world):
        tiles, metas = set(), set()
        for cell, (b, t) in self.pack(world).items():
            metas.add((b, t))
            for e in b + t:
                if e and e[0] not in "gf":
                    g = e[1]
                    tiles.add((e[0], min(str(f) for f in (g, g[::-1], tuple(r[::-1] for r in g), tuple(r[::-1] for r in g[::-1])))))
        return tiles, metas, self.clash

    def image(self):
        im = Image.new("RGBA", (W * 16, H * 16)); p = im.load()
        for l in "wbrs":
            for (x, y), c in self.L[l].items():
                p[x, y] = c + (255,)
        return im


PROPS = ("Scarecrow", "Hay bale", "Sacks of seed", "Wheelbarrow", "Plot marker")


def terraces(built=4, stages=None, people=()):
    """built: terraces rebuilt, lowest first. stages[(terrace, side)]: None, Seedling, Young or Ripe"""
    w = World(W, H); h = Hill(built)
    h.cliff(w)
    w.road([(SL, TOP[3] + 4, SR, H - 1)])
    ts = {(x, y) for y in range(26, H + 2, 2) for x in range(0, W, 2) if x < 8 or x > 40 or y >= 34 and x != SL or y == 32 and not 20 < x < 28}
    w.trees(ts)
    for x in (0, 2, 4, 6, 7, 42, 43, 45, 47, 49):                           # the wall's foot, where the trees can't start yet
        w.set(x, 24, 0x00e if x % 4 else 0x00d)
        w.set(x, 25, w.g[x, 25] if w.g[x, 25] != GRASS or x not in (7, 42) else 0x00e)
    for k in range(4):
        for side in (0, 1):
            if 3 - k < built:
                h.half(k, side, (stages or {}).get((k, side)))
            else:
                h.ruin(k, side, w)
    for x, y in {(x // 16, y // 16) for l in "wb" for x, y in h.L[l]}:      # no weeds under a bank
        if w.g[x, y] in (0x00d, 0x00e, 0x015, 0x0e0):
            w.set(x, y, GRASS)
    h.stair()
    for k in range(4):                                                      # rubble on the first step nobody has cleared
        if 3 - k >= built:
            for x, y in ((SL, TOP[k] + 1), (SR, TOP[k]), (SR, TOP[k] + 2)):
                w.set(x, y, 0x0e0)
            w.set(SL, TOP[k] + 2, 0x00d); w.set(SR, TOP[k] + 1, 0x00e); w.set(SL, TOP[k], 0x00e)
    for x, y in ((14, 28), (15, 28), (36, 27), (37, 27), (31, 30), (17, 30)):
        w.set(x, y, 4)
    w.piece("Scarecrow", 20, 26); w.piece("Hay bale", 28, 27); w.piece("Sacks of seed", 29, 27); w.piece("Wheelbarrow", 17, 28); w.piece("Plot marker", 26, 25)
    w.over = h.image(); w.hill = h
    for p in people:
        getattr(w, p[0])(*p[1:])
    return w


def everything():
    """every state the map can be in"""
    return [terraces(4, {(k, i): st for k in range(4) for i in (0, 1)}) for st in (None, "Seedling", "Young", "Ripe")] + [terraces(n) for n in range(4)]


FULL = {(3, 0): "Ripe", (3, 1): "Ripe", (2, 0): "Ripe", (2, 1): "Young", (1, 0): "Young", (1, 1): "Seedling", (0, 0): "Seedling", (0, 1): None}

if __name__ == "__main__":
    tiles, metas = set(), set()
    for w in everything():
        t, m, clash = w.hill.report(w); tiles |= t; metas |= m
        assert not clash, w.hill.bad[:12]
    props = {e & 1023 for n in PROPS for row in KIT["pinestamp_allotments"]["prefabs"][n] for c in row for e in w.pair.meta(int(c.split("/")[0], 16)) if e & 1023 > 511}
    print(len(tiles), "tiles", {l: len([1 for t in tiles if t[0] == l]) for l in "wbrs"}, "+ props", len(props), "+ blank =", len(tiles) + len(props) + 1, "of 496;", len(metas), "blocks; 0 clashes")
    font = lambda n: ImageFont.load_default(size=n)                         # noqa: E731
    seng = ("who", "expert_m", 23, 26, "right")
    for tag, w in (("finished", terraces(4, FULL, (("player", 21, 21, "down"), seng))), ("part_rebuilt", terraces(2, {(3, 0): "Young", (3, 1): "Seedling"}, (("player", 24, 18, "up"), seng))),
                   ("overgrown", terraces(0, None, (("player", 25, 26, "up"), seng)))):
        im = w.draw().convert("RGB"); im.resize((im.width * 2, im.height * 2), 0).save(os.path.join(OUT, "terraces3_%s.png" % tag))
    shots = (("From the top step", terraces(4, FULL, (("player", 24, 6, "up"),)), (24, 6)), ("As far left as you can go", terraces(4, FULL, (("player", 7, 13, "left"),)), (7, 13)),
             ("As far right as you can go", terraces(4, FULL, (("player", 42, 8, "right"),)), (42, 8)), ("The way in", terraces(0, None, (("player", 25, 26, "up"), seng)), (25, 26)))
    sheet = Image.new("RGB", (2 * 720 + 3 * 24, 2 * (480 + 60) + 10), (32, 32, 44)); d = ImageDraw.Draw(sheet)
    for i, (t, w, (cx, cy)) in enumerate(shots):
        x, y = 24 + i % 2 * 744, 10 + i // 2 * 540
        x0, y0 = (cx - 7) * 16, cy * 16 - 72 - 8
        assert 0 <= x0 <= W * 16 - 240, t
        d.text((x, y + 6), t, fill=(248, 216, 120), font=font(24))
        sheet.paste(w.draw().convert("RGB").crop((x0, y0, x0 + 240, y0 + 160)).resize((720, 480), 0), (x, y + 40))
    sheet.save(os.path.join(OUT, "terraces3_screens.png"))
