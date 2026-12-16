"""Pinestamp Terraces, the second pass: three looks for the owner to pick from. NEW ART, nothing here writes a tileset or a map.

Every look keeps the approved idea (terraces.py): four paddies each side of a stair, three rows deep (rice, a row to wade, rice).
What's new: the bunds have a top you can see and a wall below it, contours turn at 45 degrees so the corners are solid, the water is
shallow (mud shows through, the bank shades its back edge), and land that isn't rebuilt yet is a ruined terrace, not loose weeds.

    B "banks"   turf banks, closest to the first mockup
    A "stone"   dry-stone walls in General's rock browns, a stone spout from each paddy to the next
    C "spring"  clay banks shored up with stakes, on a winding hillside, fed by a spring pool at the top

The picture is kept in layers, and each layer has one palette, so it packs without clashes:
    w  water, mud and the water's edge     b  bund, wall, stair     r  rice     (General's grass is under all of them)
A cell may use two of them. The flat runs are on the 16 px grid, so rice cells hold only water and rice.
"""
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from PIL import Image, ImageDraw, ImageFont
from world import *                                                         # noqa: F401,F403

W, H = 34, 32
SL, SR = 16, 17                                                             # the stair's columns
TOP = (5, 9, 13, 17)                                                        # first row of each terrace, highest first
BUND, FACE = 5, 11                                                          # px of bund top and of wall below it: one row

# ------------------------------------------------------------------ palettes: only colours that are already in the game's own
G0, G1, G2, G3 = (164, 213, 197), (115, 197, 164), (65, 180, 131), (24, 164, 106)                       # General 2, grass
B1, B2, B3, B4 = (180, 255, 131), (131, 197, 98), (57, 139, 49), (57, 82, 0)                            # General 2, leaves
T1, T2, T3, T4, T5, T6, T7 = (238, 213, 205), (222, 180, 164), (189, 148, 139), (156, 115, 115), (131, 90, 90), (98, 65, 82), (65, 49, 65)      # General 3, rock
GL, WL, WM, WD, WK, SH, SM = (222, 230, 238), (148, 213, 246), (115, 189, 246), (82, 139, 197), (74, 115, 172), (156, 180, 222), (156, 164, 189)   # General 0 and 4, farm 12
R1, R2, R3 = (172, 230, 106), (98, 180, 74), (41, 115, 65)                                              # the farm's crops
Y1, Y2, Y3, Y4 = (246, 230, 148), (222, 189, 98), (189, 139, 65), (131, 90, 57)                         # the farm's hay
PALS = {"w": [GL, WL, WM, WD, WK, SH, SM, T3, T4, T5, T6, G1, G2, B2, B3],
        "b": [B1, B2, B3, B4, G0, G1, G2, G3, T1, T2, T3, T4, T5, T6, T7],
        "r": [R1, R2, R3, Y1, Y2, Y3, Y4, WD, WK, WL, WM]}


# ------------------------------------------------------------------ the hillside's shape
# For each half: the runs from the stair outwards, +1 = the contour climbs one row across that column. Every terrace follows the same line
LINES = {"straight": ([0] * 5 + [1] + [0] * 4 + [1] + [0] * 6, [0] * 4 + [1] + [0] * 5 + [1] + [0] * 6),
         "winding": ([0] * 3 + [1] + [0] * 3 + [1] + [0] * 3 + [1] + [0] * 5, [0] * 4 + [-1] + [0] * 4 + [1] + [0] * 3 + [1] + [0] * 4)}
WIDE = {"straight": ((9, 9), (11, 10), (12, 12), (13, 13)), "winding": ((7, 9), (10, 11), (12, 12), (13, 14))}       # columns in each half


class Hill:
    def __init__(self, look):
        self.look = look
        self.line = "winding" if look == "spring" else "straight"
        self.L = {k: {} for k in "wbrs"}
        self.cells = {}                                                     # (x, y) -> "rice" or "wade", with (terrace, side)

    def col(self, side, d):
        return SL - 1 - d if side == 0 else SR + 1 + d

    def rows_up(self, side, d):
        return sum(LINES[self.line][side][:d])

    def off(self, side, X):
        """pixels the contour has climbed at X pixels from the stair"""
        d, r = divmod(X, 16)
        s = LINES[self.line][side]
        return sum(s[:d]) * 16 + (s[d] * (r + 1) if d < len(s) else 0)

    def edge(self, k, side, X):
        """(back, front) of the terrace's top at X, or None outside it"""
        n = WIDE[self.line][k][side] * 16
        if not 0 <= X < n:
            return None
        o = self.off(side, X)
        back, front = TOP[k] * 16 - o, (TOP[k] + 3) * 16 + BUND - o
        e = n - 1 - X                                                       # the outer end is rounded off: 45 degrees, then straight
        return back + max(0, 7 - e), front - max(0, 14 - e)

    def px(self, side, X):
        return SL * 16 - 1 - X if side == 0 else (SR + 1) * 16 + X

    def put(self, l, x, y, c):
        if 0 <= x < W * 16 and 0 <= y < H * 16 and c:
            self.L[l][x, y] = c
            for o in "wbr":                                                 # what is drawn last covers the rest
                if o != l and not (l == "r" and o == "w") and not (l == "b" and o == "w" and (x, y) in self.keep):
                    self.L[o].pop((x, y), None)

    keep = ()

    # -------------------------------------------------------------- one half terrace
    def half(self, k, side, stage):
        E = {X: self.edge(k, side, X) for X in range(-8, 16 * 20)}
        near = [(dx, int((BUND ** 2 - dx * dx) ** .5)) for dx in range(-BUND + 1, BUND)]
        n = WIDE[self.line][k][side] * 16
        above = {}
        if k:
            for X in range(n):
                u = self.edge(k - 1, side, X)
                above[X] = bool(u) and X < WIDE[self.line][k - 1][side] * 16 - 12
        lit = side == 0
        for X in range(n):
            back, front = E[X]
            x = self.px(side, X)
            bund = front
            for dx, r in near:                                              # the bund: whatever is within BUND px of the front or the outer end
                e = E.get(X + dx)
                if X + dx < 0:
                    continue
                bund = min(bund, (e[1] if e else back) - r)
            if not LINES[self.line][side][X // 16] and X // 16 < n // 16 - 1:       # rice cells hold water and nothing else
                bund = front - BUND
            for y in range(back, front):
                u = y - back
                if y >= bund:
                    self.put("b", x, y, self.bund(X, y, y - bund, front - 1 - y))
                elif not above.get(X):                                      # its back edge is cut into the slope: turf, mud, then shade
                    self.put("w", x, y, B3 if u < 1 else T5 if u < 2 else T4 if u < 3 else WD if u < 5 else self.water(x, y, u, bund - y, X, n, side))
                else:
                    self.put("w", x, y, WK if u < 2 else WD if u < 5 else self.water(x, y, u, bund - y, X, n, side))
            e = n - 1 - X
            tall = FACE if e > 12 else max(0, FACE - (12 - e) * FACE // 12)
            for d in range(tall):
                self.put("b", x, front + d, self.wall(X, front + d, d, tall, self.off(side, X) % 16, side))
        # cells
        for d in range(WIDE[self.line][k][side]):
            x = self.col(side, d); flat = not LINES[self.line][side][d]
            y0 = TOP[k] - self.rows_up(side, d)
            if flat:
                self.cells[x, y0 + 1] = ("wade", k, side)
                if d < WIDE[self.line][k][side] - 1:
                    self.cells[x, y0] = self.cells[x, y0 + 2] = ("rice", k, side)
            else:
                lo = min(y0, y0 - LINES[self.line][side][d])
                self.cells[x, lo + 1] = self.cells[x, lo + 2] = ("wade", k, side)
        if stage:
            for (x, y), v in sorted(self.cells.items()):
                if v == ("rice", k, side):
                    self.rice(x, y, stage, y > 0 and self.cells.get((x, y - 1), ("",))[0] == "wade")
        if self.look == "stone":
            self.spout(k, side)
        elif self.look == "spring":
            self.spill(k, side)

    def bund(self, x, y, i, j):
        """the top of the bund. i: px from the water, j: px from the wall"""
        x %= 16
        if self.look == "spring":
            return T5 if i == 0 else T3 if i == 1 else T2 if j > 1 else T2 if j == 1 else B3 if x % 8 in (0, 1, 2, 5) else T4
        if i == 0:
            return B3
        if self.look == "banks":                                            # trodden along the top, turf either side
            return B2 if i == 1 or j == 0 else T2 if j > 1 else T3 if x not in (3, 4, 11) else B2
        return B1 if j == 0 and x % 8 not in (3, 7) or (x, j) in ((2, 2), (3, 2), (9, 3), (13, 1), (12, 2)) else B2

    def wall(self, x, y, d, h, o, side):
        if self.look == "banks":                                            # tussocks in three rows, each lit on its crown
            t = (0, 1, 2, 1, 0, 0, 1, 0, 2, 1, 0, 1, 2, 2, 1, 0)[x % 16]      # blades hang over each other, lit above and dark at the foot
            if d >= h - 1:
                return B4
            if d <= t:
                return B1
            if d <= 3 + t:
                return B2
            return B4 if d >= h - 3 and t == 0 else B2 if d in (6, 7) and t == 2 else B3
        if self.look == "stone":
            if d == 0:
                return B3 if x % 8 not in (2, 5) else T6
            if d == 1 and x % 16 in (0, 1, 7, 11, 12):
                return B3
            r, v = divmod(d - 1, 4) if d < 9 else (2, d - 9)
            joints = ((0, 6, 11, 18, 25), (3, 9, 15, 22, 28), (1, 8, 14, 19, 26))[r]
            u = x % 32
            a = max([j for j in joints if j <= u], default=joints[-1] - 32)
            b = min([j for j in joints if j > u], default=joints[0] + 32)
            s = (a * 7 + r * 5) % 4
            last = v == 3 or (r == 2 and v == 1)
            if u == a or last:
                return T6 if u == a or d >= h - 1 else T5
            if d >= h - 1:
                return T6
            if v == 0:
                return T1 if u <= a + 2 and s != 2 else T2
            return (T3, T3, T4, T3)[s] if u < b - 1 else T4 if s != 2 else T5
        # clay, shored up with stakes and a rail
        u = x % 16
        if 6 <= u <= 9:                                                     # a stake, its top seen from above
            return T1 if d == 0 and u < 9 else T2 if u == 6 else T3 if u < 9 else T5
        if d >= h - 1:
            return T6
        if d in (3, 4):
            return T2 if d == 3 else T5
        if d == 5 or u == 10:
            return T6
        return T5 if (u * 5 + d * 9) % 13 < 3 or d < 2 else T4      # repeats every 16 px, or every block is its own tiles

    def water(self, x, y, u, f, X, n, side):
        """shallow: pale margins where the mud comes up, ripples, and patches of mud showing along the row you wade"""
        d, i = divmod(X, 16)
        flat = not LINES[self.line][side][d]
        if f <= 3 or n - 1 - X < 9:
            e = min(f, n - 1 - X - BUND)
            return SM if e <= 1 else SH if e <= 2 or (e <= 3 and (X + y) % 4 < 2) else WM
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

    # -------------------------------------------------------------- rice
    SEED = ("..l", "l.m", "mlm", ".m.", "ddd")
    YOUNG = ("..l....l", ".lm..lm.", ".lm.lmm.", "l.mlm.md", "lm.mm.md", ".mmmmmd.", ".dmmmdd.", "..dmdd..", "..kdkk..")
    YOUNG2 = ("....l...", ".l..lm..", ".ml.mm.l", "..mlm.lm", "lm.mmlmd", ".mmmmmd.", ".dmmdmd.", "..dmdd..", "..kkdk..")
    RIPE = ("..11..1.", ".1221122", "1223.223", "122312 23".replace(" ", "2"), "23l3233m", "3.lm23.m", ".dmm3md.", "..dmmd..", "..4dd4..")
    RIPE2 = (".11..11.", "12211223", "2231122 ".replace(" ", "3"), "23.12232", "3ml1233m", ".mlm23md", ".dmmmmd.", "..dmmd..", "..4dd4..")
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

    # -------------------------------------------------------------- water going down the hill
    def fall(self, x0, y0, h, side, stone):
        """8 px wide and on the tile grid, all in the water's palette"""
        for y in range(y0, y0 + h):
            for i in range(8):
                v = y - y0
                if i in (0, 7):
                    c = (T3 if v < BUND else T4) if i == 0 else T6
                elif v < BUND:
                    c = WD if i == 1 else WL if v == BUND - 1 else WM
                elif v >= h - 2:
                    c = GL if (i + v) % 3 else WL
                else:
                    c = (WD, WL, GL, WL, WM, WD)[i - 1] if (v + i) % 5 else GL
                self.put("w", x0 + i, y, c)

    def spout(self, k, side):
        if k == 3:
            return
        d = (2, 2)[side]
        self.fall(self.col(side, d) * 16 + (8 if side else 0), (TOP[k] + 3) * 16, 16, side, True)

    def spill(self, k, side):
        if k == 3:
            return
        d = (1, 2)[side] if k % 2 else (5, 6)[side]
        self.fall(self.col(side, d) * 16, (TOP[k] + 3 - self.rows_up(side, d)) * 16, 16, side, False)

    # -------------------------------------------------------------- a terrace nobody has looked after
    def ruin(self, k, side, world):
        n = WIDE[self.line][k][side] * 16
        for X in range(n):
            front = self.edge(k, side, X)[1]
            x = self.px(side, X); e = n - 1 - X
            tall = FACE if e > 12 else max(0, FACE - (12 - e) * FACE // 12)
            if e < 18:                                                      # the end has sunk back into the hill
                continue
            q = (X + 32 * k + 48 * side) % 96
            slump = 34 <= q < 58 and not any(LINES[self.line][side][max(0, (X + i) // 16)] for i in (-18, 0, 18))                                            # the wall has gone here and grass has grown over it
            ends = min(q - 34, 57 - q) if slump else 9
            for d in range(0, tall):
                g = (X * 5 + X // 3) % 7
                hang = (1, 2, 3, 2, 1, 1, 3, 4, 2, 1, 2, 4, 3, 1, 2, 1)[X % 16]
                if slump and ends > 2:
                    c = G2 if d in (3, 4) and (X // 2 + d) % 5 < 3 else G3 if d >= tall - 2 and (X // 3) % 3 else None
                elif d < 0:
                    c = B2 if g < 3 and d == -1 else None
                elif d < hang:
                    c = B2 if d == 0 and g < 4 else B3
                else:
                    c = self.wall(X, front + d, d, tall, 0, side)
                    c = {T1: T3, T2: T3, T3: T4, B1: B2}.get(c, c)
                if c:
                    self.put("b", x, front + d, c)
        for d in range(WIDE[self.line][k][side]):
            if LINES[self.line][side][d]:
                continue
            x, y0 = self.col(side, d), TOP[k] - self.rows_up(side, d)
            for j in range(3):
                y = y0 + j; v = (x * 5 + y * 11 + x * x * 3 + x * y * 2 + y * y) % 17
                m = 0x00d if v < 4 else 0x00e if v < 8 else 0x015 if v < 10 else 0x0e0 if v == 10 else GRASS
                if d == WIDE[self.line][k][side] - 1 and j != 1:
                    m = GRASS
                world.set(x, y, m)

    # -------------------------------------------------------------- the stair
    def stair(self, built):
        x0 = SL * 16
        for k in range(4):
            ok = 3 - k < built
            for y in range(TOP[k] * 16, (TOP[k] + 4) * 16):
                row, v = y - TOP[k] * 16, y % 16
                if not ok and row < 48:
                    continue
                for a in range(32):
                    kerb = a < 4 or a > 27
                    if row >= 48:                                           # four steps, each a tread you look down on and a riser
                        s = v % 4
                        if kerb:
                            i = a if a < 4 else a - 28
                            c = T1 if i == 1 and v % 8 < 6 else T2 if i in (1, 2) else T4 if i == 0 else T6
                            c = T6 if v % 8 == 7 else c
                        else:
                            c = T1 if s == 0 else T2 if s == 1 else T4 if s == 2 else T6
                            if not ok and (a * 5 + (y // 4) * 9) % 13 < 5:
                                c = {T1: B2, T2: B3, T4: B3, T6: B4}[c]
                        if not ok:
                            c = {T1: T3, T2: T3}.get(c, c)
                    elif kerb and not 16 <= row < 32:
                        i = a if a < 4 else a - 28
                        c = (T5, T2, T2, T4)[i] if v % 8 != 7 else T5
                    elif kerb:                                              # a flat stone to step off into the paddy
                        c = T2 if row < 29 and row > 17 else T4
                    else:                                                   # the landing: flagstones, kept quiet
                        q = (a - 4) // 8 + (row // 8) * 3
                        e = (a - 4 + (row // 8 % 2) * 4) % 8
                        c = T4 if row % 8 == 7 or e == 7 else T2 if row % 8 == 0 and e < 5 else T3
                        if row < 2:
                            c = T4
                    self.put("b", x0 + a, y, c)

    def pool(self, world):
        """the spring at the top: General's own pond edge, with a channel down to the first landing's sides"""
        pond(world, 13, 1, 20, 3)
        for x, y in ((12, 1), (21, 3), (21, 2), (12, 2)):
            world.set(x, y, 0x0e0)
        for x0, end in ((14 * 16, TOP[0] * 16), (19 * 16 + 8, TOP[0] * 16)):          # a ditch down to each side of the top terrace
            for y in range(4 * 16, end + 2):
                for i in range(8):
                    self.put("w", x0 + i, y, T4 if i == 0 else T5 if i == 7 else WD if i == 1 else WL if i == 3 and y % 8 in (2, 3, 4) else WM)

    # -------------------------------------------------------------- packing: what the tileset will hold
    def pack(self, world):
        """{cell: (bottom, top)}, each four quadrants of None, ("g", entry) or (palette, rows of colours). Raises on a clash"""
        tiles = {}
        for l, d in self.L.items():
            for (x, y), c in d.items():
                assert c in PALS[l], (l, c)
                tiles.setdefault((x // 16, y // 16), {}).setdefault((y // 8 % 2) * 2 + x // 8 % 2, {}).setdefault(l, {})[x % 8, y % 8] = c
        out, self.clash, self.bad = {}, 0, []
        for cell, quads in tiles.items():
            base = world.pair.meta(world.g[cell])
            bottom, top = [None] * 4, [None] * 4
            for q in range(4):
                ls = quads.get(q, {})
                under = [("g", e) for e in (base[q], base[q + 4]) if e & 1023]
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
                if len(stack) == 1:
                    bottom[q] = stack[0]
                elif stack[1][0] == "r" or True:
                    bottom[q], top[q] = stack
            out[cell] = (tuple(bottom), tuple(top))
        return out

    def report(self, world):
        tiles, metas = set(), set()
        for cell, (b, t) in self.pack(world).items():
            metas.add((b, t))
            for e in b + t:
                if e and e[0] != "g":
                    g = e[1]
                    tiles.add((e[0], min(str(f) for f in (g, g[::-1], tuple(r[::-1] for r in g), tuple(r[::-1] for r in g[::-1])))))
        return tiles, metas, self.clash

    def image(self):
        im = Image.new("RGBA", (W * 16, H * 16)); p = im.load()
        for l in "wbrs":
            for (x, y), c in self.L[l].items():
                p[x, y] = c + (255,)
        return im


def terraces(look, built=4, stages=None, people=()):
    """built: terraces rebuilt, lowest first. stages[(terrace, side)]: None, Seedling, Young or Ripe"""
    w = World(W, H); h = Hill(look)
    w.road([(SL, 21, SR, 31)])
    out = WIDE[h.line]
    ts = set()
    for x in range(0, W, 2):
        for y in range(0, H, 2):
            if y < 2 and not (look == "spring" and 12 <= x <= 20) or x < 2 or x > W - 4 or (y > 27 and not 12 < x < 20):
                ts.add((x, y))
            elif y < 20:
                k = max([i for i in range(4) if TOP[i] - 3 <= y + 1] or [0])
                if x + 1 < SL - out[k][0] - 1 or x > SR + out[k][1] + 1:
                    ts.add((x, y))
    if look == "spring":
        ts -= {(x, y) for x, y in ts if y < 4 and 11 <= x <= 21}
        h.pool(w)
    w.trees(ts)
    for k in range(4):
        for side in (0, 1):
            if 3 - k < built:
                h.half(k, side, (stages or {}).get((k, side)))
            else:
                h.ruin(k, side, w)
    h.stair(built)
    for k in range(4):                                                      # rubble on the first step nobody has cleared
        if 3 - k >= built:
            for x, y in ((SL, TOP[k] + 1), (SR, TOP[k]), (SR, TOP[k] + 2)):
                w.set(x, y, 0x0e0)
            w.set(SL, TOP[k] + 2, 0x00d); w.set(SR, TOP[k] + 1, 0x00e); w.set(SL, TOP[k], 0x00e)
    for x, y in ((7, 24), (8, 24), (25, 23), (26, 23), (22, 26), (10, 26)):
        w.set(x, y, 4)
    w.piece("Scarecrow", 12, 23); w.piece("Hay bale", 20, 24); w.piece("Sacks of seed", 21, 24); w.piece("Wheelbarrow", 9, 25); w.piece("Plot marker", 18, 22)
    w.over = h.image(); w.hill = h
    for p in people:
        getattr(w, p[0])(*p[1:])
    return w


PROPS = ("Scarecrow", "Hay bale", "Sacks of seed", "Wheelbarrow", "Plot marker")
NAMES = {"stone": "A. Stone walls (recommended)", "banks": "B. Green banks (closest to the first mockup)", "spring": "C. Winding hillside: clay banks and stakes, fed by a spring"}
FULL = {(3, 0): "Ripe", (3, 1): "Ripe", (2, 0): "Ripe", (2, 1): "Young", (1, 0): "Young", (1, 1): "Seedling", (0, 0): "Seedling", (0, 1): None}

if __name__ == "__main__":
    done = []
    for look in ("stone", "banks", "spring"):
        a = terraces(look, 4, FULL, (("player", 12, 18, "down"), ("who", "expert_m", 15, 23, "right")))
        b = terraces(look, 2, {(3, 0): "Young", (3, 1): "Seedling"}, (("player", 16, 15, "up"),))
        tiles, metas = set(), set()
        every = [terraces(look, 4, {(k, i): st for k in range(4) for i in (0, 1)}) for st in (None, "Seedling", "Young", "Ripe")]
        for w in every + [terraces(look, n) for n in range(4)] + [a, b]:
            t, m, clash = w.hill.report(w); tiles |= t; metas |= m
            assert not clash, (look, clash, w.hill.bad)
        print(look, len(tiles), "tiles", len(metas), "metatiles, no clashes", {l: len([1 for t in tiles if t[0] == l]) for l in "wbr"})
        props = set()
        for n in PROPS:
            for row in KIT["pinestamp_allotments"]["prefabs"][n]:
                for c in row:
                    props |= {e & 1023 for e in a.pair.meta(int(c.split("/")[0], 16)) if e & 1023 > 511}
        total = len(tiles) + len(props) + 1
        print("   with the farm's props: %d of 496 tiles, 3 new palettes + the props' 3" % total)
        done.append((look, a, b, terraces(look, 0, people=(("player", 17, 23, "up"), ("who", "expert_m", 15, 23, "right"))), total, len(metas)))
    font = lambda n: ImageFont.load_default(size=n)                         # noqa: E731
    sheet = Image.new("RGB", (3 * 720 + 4 * 24, 70 + 3 * (480 + 60)), (32, 32, 44)); d = ImageDraw.Draw(sheet)
    d.text((24, 18), "Pinestamp Terraces: what the player sees, 3x.   Finished with rice   |   part rebuilt   |   overgrown", fill=(232, 232, 232), font=font(26))
    for j, (look, a, b, c, total, metas) in enumerate(done):
        y = 70 + j * 540
        d.text((24, y + 4), NAMES[look] + "     %d of 496 tiles, %d blocks, 0 clashes" % (total, metas), fill=(248, 216, 120), font=font(24))
        for i, (w, at) in enumerate(((a, (12, 16)), (b, (13, 15)), (c, (17, 21)))):
            sheet.paste(screen(w.draw(), *at).convert("RGB").resize((720, 480), 0), (24 + i * 744, y + 40))
        n = {"stone": "a_stone", "banks": "b_banks", "spring": "c_spring"}[look]
        for tag, w in (("finished", a), ("part_rebuilt", b), ("overgrown", c)):
            im = w.draw().convert("RGB"); im.resize((im.width * 3, im.height * 3), 0).save(os.path.join(OUT, "terraces2_%s_%s.png" % (n, tag)))
    sheet.save(os.path.join(OUT, "terraces2_compare.png"))
