"""Round 3 (the owner, 16 December 2026): the palace as a grander version of the Reserve's shrines, all of it one set of solids, with rain chains
hanging from the roof's four corners into pots, and Arcanine either side of the steps. Screen row = G + y - z.
Two palettes: 8 pale stone, plaster, slate and glass; 12 the roofs, red timber, gold and green. Statues are General's palette 3."""
from building import STONE, Stage, chamfer, solid
from palace import ROOFS, Art

oval, ring = solid.oval, solid.depth.ring
C = dict(ROOFS["ember"])
K = STONE
CW, CH = 21, 19
W, H, G = CW * 16, CH * 16, 287
CX = W // 2
DOOR = (CW // 2, 15)
HI, MID, DEEP, DARK, INK = C["roll"] + C["base"][1:]
GOLD, AMBER, PEACH = C["band"][0], C["band"][1], C["beast"][3]
GR = C["posts"]
P12 = set(C["roll"] + C["base"] + C["cap"] + C["band"] + C["beast"] + C["posts"])
P8 = set(K.values())
ROCK = [K["W"], K["E"], K["e"], K["u"], K["s"], K["n"]]          # the terrace
PLASTER = (K["O"], K["d"], K["o"], K["s"])
BAYS = (28, 60, 92, 124)                                 # columns, out from the middle
EAVE = 132


# ------------------------------------------------------------------ what every front shares
def ridge(st, cx, y, n, z, h=8, bend=56, thick=4):
    """the porcelain ridge with its gold band: level in the middle, its ends sweeping up in steps that fall on the tile grid"""
    cap, band = C["cap"], C["band"]
    for x in range(cx - n - 8, cx + n + 8):
        X = abs(x + .5 - cx)
        up = [0, 1, 2, 4, 6, 9, 12][max(0, int(X - bend) // 8)] if X > bend else 0
        out, zt = X > n, z + h + up
        for k in range(1 if out else thick):
            st.dot(x, y - k, zt, cap[0])
        for k in range(1, 3 if out else h + 1):
            q = cap[1] if k == 1 else band[0] if k < h - 1 else cap[2] if k == h - 1 else cap[3]
            if out:
                q = cap[1] if k == 1 else cap[3]
            elif 1 < k < h - 1:
                q = {(3, 3): band[1], (4, 3): band[1], (3, 4): band[1], (4, 4): band[1], (2, 4): band[1], (5, 4): band[1], (3, 5): band[1], (4, 5): band[1], (0, 3): band[2], (7, 3): band[2]}.get((int(X) % 8, k), q)
            st.dot(x, y, zt - k, q)


def hip(st, cx, cy, W_, D, r, ze, rise, lift, p, cut):
    """solid.hip, with its courses laid out on the screen: the side slopes are one 8 x 4 pattern climbing 1 in 2, so they cost a tile each"""
    hi, m, dk = C["roll"]; b, bs, ink = C["base"]; cap = C["cap"]

    def parts(x, y):
        X, Y = x + .5 - cx, y + .5 - cy
        return X, Y, abs(Y) / D, max(0, (abs(X) - r) / (W_ - r))

    def height(x, y):
        X, Y, f, s = parts(x, y)
        curl = round(lift * max(0, (abs(X) - W_ + 56) / 56) ** 1.8 * 2) / 2
        return ze + rise * (1 - min(1, max(f, s))) ** p + curl * (min(1, abs(Y) / D) ** 2) * (1 if Y > 0 else .4)

    def colour(x, y, z):
        X, Y, f, s = parts(x, y)
        d = (f - s) * min(D, W_ - r)
        if s > .02 and abs(d) < 1.3:
            return (cap[0] if X < 0 else cap[1]) if d * (1 if Y > 0 else -1) < .5 else cap[2]
        if f > s:
            i = (x - cx) % 4
            if Y < 0:
                return m if i < 2 else bs
            if f * D < 1.8:
                return dk if i < 2 else bs
            return (hi, m, b, bs)[i]
        row = G + y - z
        i = (row + x // 2) % 4 if X < 0 else (row - x // 2) % 4
        return (hi, hi, b, bs)[i] if X < 0 else (m, dk, bs, ink)[i]

    def edge(x, n):
        i = (x - cx) % 4
        return ((hi, m, ink, bs)[i], (m if i < 2 else ink), ink)[n - 1] if n < 4 else None
    st.surface(chamfer(cx - W_, cx + W_ - 1, cy - D, cy + D - 1, cut), height, colour, edge)
    y, z = cy + D, int(ze + lift)
    for s in (-1, 1):
        for dx, dz, t in solid.HORN:
            st.dot(cx + W_ - 1 + dx if s > 0 else cx - W_ - dx, y, z + dz, (cap[0], cap[1], cap[3])[t])


def roofs(st):
    cx = CX
    hip(st, cx, -40, 152, 42, 108, EAVE, 22, 8, 1.35, 5)

    def posts(x, z, f):
        u, k = abs(x + .5 - cx), z - EAVE
        if k > 42:
            return C["band"][int(u) % 8 >= 4]
        if int(u) % 16 in (14, 15, 0, 1) or u > 96:
            return GR[0] if int(u + .5) % 16 == 15 and f != "r" else GR[1]
        return DARK if k > 40 or int(u) % 16 in (2, 7, 8, 13) or k % 5 == 0 else INK
    st.block(chamfer(cx - 104, cx + 103, -66, -30, 8), EAVE + 8, EAVE + 46, GR[2], posts)
    hip(st, cx, -46, 128, 31, 92, EAVE + 44, 18, 8, 1.35, 4)
    ridge(st, cx, -46, 96, EAVE + 61)
    solid.dragons(st, C, cx, -47, EAVE + 69, 62, solid.T.DRAGON2)
    # the back corners of the lower roof curl out past its sides, as the front ones do
    for s in (-1, 1):
        for i, (dx, dz, t) in enumerate(((0, 0, 0), (1, 0, 0), (2, 1, 0), (3, 1, 0), (4, 2, 0), (5, 3, 0), (5, 4, 1), (2, 0, 2), (3, 0, 2), (4, 1, 2), (5, 2, 2))):
            st.dot(cx + s * (151 + dx) - (s < 0), -80, EAVE + 3 + dz, C["cap"][t])


def chains(st):
    """iron rain chains: cups a hand apart on a thin link, each lit on its left, down to the water"""
    for x, y, top in ((8, -80, EAVE + 3), (W - 8, -80, EAVE + 3), (16, 0, EAVE + 2), (W - 16, 0, EAVE + 2)):
        pot(st, x, y)
        for z in range(13, top):
            k = (z - y) % 8
            if k in (0, 1, 2, 3):                             # a cup, wider at its rim
                r = 1 if k else 0
                for i in range(-r, r + 1):
                    st.dot(x + i, y + 1, z, K["W"] if i < 0 and k == 3 else K["g"] if i < 1 else K["n"])
            else:
                st.dot(x, y + 1, z, K["n"] if k % 2 else K["s"])


def pot(st, x, y):
    """a glazed stone jar, brim full: shoulder, belly, foot, and the whole of its mouth"""
    prof = [4.5, 5.5, 6.5, 7, 7.5, 7.5, 7.5, 7, 6.5, 6, 6.5, 7]
    solid.turned(st, x + .5, y, prof, 0, [K["W"], K["E"], K["e"], K["g"], K["s"], K["n"]], lambda px, py, z, i: (K["s"] if i > 2 else K["g"]) if z == 9 else None)
    m = {(x - 5 + i, y - 3 + j) for i, j in oval(11, 7)}
    for px, py in m:
        st.dot(px, py, 12, K["n"] if (px, py - 1) not in m or (px - 1, py) not in m and py < y else K["k"])
    for i, j in ((-3, 1), (-2, 1), (2, -1), (3, -1), (-1, 2), (0, 2), (1, 2)):
        st.dot(x + i, y + j, 12, K["c"])


def lantern(st, x, y, z):
    """a red lantern, 10 x 13"""
    rows = "...gggg...\n..rRRrrd..\n.rRhRrrdx.\nrRhRRrrddx\nrRhRrrrddx\nrRhRrrrddx\nrRRRrrrddx\n.rRRrrddx.\n..rrrddx..\n...gggh...\n....gh....\n....hg....\n....g....."
    st.flat(x - 5, y, z, rows, dict(g=GOLD, h=AMBER, R=HI, r=MID, d=DEEP, x=DARK))


def column(st, x, y, z0, z1, red=True):
    """8 px round shaft on a footing stone, dark where the eave shades it"""
    cols = (MID, HI, HI, MID, MID, DEEP, DEEP, DARK) if red else (K["E"], K["y"], K["y"], K["O"], K["d"], K["o"], K["o"], K["s"])
    base = {(x - 6 + i, y - 4 + j) for i, j in oval(12, 8)}
    st.block(base, z0, z0 + 3, K["W"], lambda a, z, f: K["s"] if z == z0 else K["e"])
    for i in range(8):
        dy = (0, 1, 2, 2, 2, 2, 1, 0)[i]
        for z in range(z0 + 3, z1):
            c = cols[i]
            if z > z1 - 8:
                c = ({HI: MID, MID: DEEP, DEEP: DARK, DARK: INK} if red else {K["y"]: K["o"], K["O"]: K["o"], K["E"]: K["o"], K["d"]: K["s"], K["o"]: K["s"], K["s"]: K["n"]})[c]
            st.dot(x - 4 + i, y + dy - 1, z, c)


def terrace(st, half, back, front, z0, h, cut, step, rail=False):
    """a platform with its corners cut: the whole top, a lip, two courses, and steps let into the front. rail: a stone balustrade"""
    q = ROCK
    m = {(x, y + front) for x, y in chamfer(CX - half, CX + half - 1, back - front, 0, cut)}
    steps = {(x, y) for x in range(CX - step, CX + step) for y in range(front - h - 1, front + 1)}
    rim = ring(m)

    def top(x, y):
        if (x, y) in rim:
            return q[0]
        u = int(abs(x + .5 - CX))
        return q[2] if (G + y - z0 - h) % 8 == 0 or (u + (G + y - z0 - h) // 8 * 8) % 16 == 0 else q[1]

    def side(x, z, f):
        t = h - z + z0
        i = "lfr".index(f)
        if z == z0:
            return q[5]
        if t == 1:
            return (q[0], q[1], q[2])[i]
        if t == 2:
            return (q[3], q[3], q[4])[i]
        if (z - z0) == h // 2 - 1 or f == "f" and (int(abs(x + .5 - CX)) + (8 if z - z0 > h // 2 else 0)) % 16 == 0:
            return (q[3], q[3], q[4])[i]
        return (q[1], q[2], q[4] if f == "r" and t > 4 and 0 else q[3])[i]
    st.block(m - steps, z0, z0 + h, top, side)
    n = h // 2
    for i in range(n):                                        # 2 px of tread, 2 px of riser
        y0, z = front - 2 * i, z0 + 2 * i
        for x in range(CX - step, CX + step):
            st.dot(x, y0, z + 2, q[0]), st.dot(x, y0 - 1, z + 2, q[1])
            st.dot(x, y0, z + 1, q[3]), st.dot(x, y0, z, q[4] if i else q[5])
    for s in (-1, 1):                                         # cheek walls, each ending in a post
        for k in range(4):
            x = CX + s * (step + k) - (s < 0)
            lit = k in (2, 3)
            for y in range(front - h - 1, front + 1):
                st.dot(x, y, z0 + h, q[0] if not lit else q[1])
            for z in range(z0, z0 + h):
                st.dot(x, front, z, q[5] if z == z0 else q[1] if k in (1, 2) else q[3])
    if rail:
        for x0, x1 in ((CX - half + cut, CX - step - 4), (CX + step + 4, CX + half - cut - 1)):
            for x in range(x0, x1 + 1):
                u = (x - x0 if x < CX else x1 - x) % 16
                for z in range(9):
                    c = q[0] if z == 8 else q[2] if z == 7 else q[3] if z < 2 else (q[1], q[0], q[1], q[3])[u] if u < 4 else (q[1] if u % 4 < 2 else None)
                    if u < 4 and z in (7, 8):
                        c = q[0]
                    st.dot(x, front - 1, z0 + h + z, c)


def round_window(st, x, y, z):
    """a round lattice window, 18 px: a dark reveal, its sill lit. Left and right are alike, so it costs half"""
    m = oval(18, 18)
    e = ring(m)
    for i, j in m:
        X, Y = abs(i - 8.5), j - 8.5
        r = (X * X + Y * Y) ** .5
        if (i, j) in e:
            c = K["o"] if Y < 0 else K["W"]
        elif r > 6.7:
            c = K["W"] if Y < 0 else K["y"]
        else:
            c = K["E"] if int(X) == 2 or int(abs(Y)) == 2 else K["N"] if Y < 1 else K["n"]
        st.dot(x - 9 + i, y, z - j, c)


def leaf(u, k, h, x):
    """one red lattice door leaf, u 0..15 across, k up from the sill: gold fretwork above, two panels below"""
    if u in (0, 15) or k in (0, 1) or k >= h - 1:
        return DEEP if u else DARK
    if k < 5:
        return DEEP if k == 2 or u in (1, 14) else MID
    if k < 16:
        if u in (1, 14) or k in (5, 15):
            return MID
        return HI if (u == 2 or k == 14) and u < 13 else DARK if u == 13 or k == 6 else MID if not (u in (7, 8) and 9 < k < 12) else GOLD
    if u in (1, 14) or k in (16, h - 2):
        return MID
    return GOLD if (u + k) % 4 == 0 or (u - k) % 4 == 0 else INK


def doors(st, y, z0, half=8, h=34):
    """the way in: red leaves with gold studs, one cell wide, in a red frame with a gold lintel"""
    for x in range(CX - half - 8, CX + half + 8):
        u = x - (CX - half)
        for k in range(h + 5):
            if k >= h:
                c = GOLD if k in (h, h + 4) else MID if k == h + 3 else DEEP
                if k == h + 2 and (x - CX) % 4 == 0:
                    c = AMBER
            elif not 0 <= u < 16:
                c = (DEEP, MID, HI, HI, MID, MID, DEEP, DARK)[u % 8 if u < 0 else 7 - u % 8]
            else:
                v = u if u < 8 else u - 8
                c = INK if u in (7, 8) and 0 else DARK if u in (0, 15) or k >= h - 2 else INK if u == 8 else DEEP if u == 7 or k < 2 else MID
                if 0 < u < 15 and u not in (7, 8) and k > 2 and k < h - 2:
                    if k % 6 == 1 and v % 3 == (1 if u < 8 else 2):
                        c = GOLD
                    elif k % 6 == 0 and v % 3 == (1 if u < 8 else 2):
                        c = DARK
                if u in (5, 6, 9, 10) and k in (15, 16, 17, 18):
                    c = GOLD if k != 15 else AMBER
            st.dot(x, y, z0 + k, c)


BOARD = """
..gggggggggggggggggggggggggggg..
.gxxxxxxxxxxxxxxxxxxxxxxxxxxxxg.
gxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxg
gxgggggggxxxxxrrrrxxxxxgggggggxg
gxgxxxxxgxxxrrrrrrrrxxxgxxxxxgxg
gxgxgggxgxxrrrrrrrrrrxxgxgggxgxg
gxgxgxgxgxxrrrrkkrrrrxxgxgxgxgxg
gxgxgxxxgxxkkkkwwkkkkxxgxxxgxgxg
gxgxgggggxxwwwwkkwwwwxxgggggxgxg
gxgxxxxxxxxwwwwwwwwwwxxxxxxxxgxg
gxggggggggxxwwwwwwwwxxggggggggxg
gxxxxxxxxxxxxxwwwwxxxxxxxxxxxxxg
gxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxg
.gxxxxxxxxxxxxxxxxxxxxxxxxxxxxg.
..hhhhhhhhhhhhhhhhhhhhhhhhhhhh.."""


def board(st, y, z):
    """the name board: gold fretwork either side of a Poké Ball, tipped out under the eave"""
    st.flat(CX - 16, y, z, BOARD, dict(g=GOLD, h=AMBER, x=INK, r=MID, k=DARK, w=C["cap"][0]))


def beam(st, y, z, half, depth=0):
    """a painted tie beam along the columns: red, gold edged, with bracket blocks over it up to the eave"""
    for x in range(CX - half, CX + half):
        u = int(abs(x + .5 - CX))
        for k, c in enumerate((AMBER, DEEP, MID, MID, GOLD)):
            if k in (2, 3) and u % 32 in (10, 11, 12, 13):
                c = GR[0] if k == 3 else GR[1]
            st.dot(x, y, z + k, c)
        t = u % 16
        for k in range(8):                                    # brackets, wider as they go up
            if abs(t - 8) < 2 + k // 2 * 1.5:
                st.dot(x, y, z + 5 + k, (GR[1], GR[0], AMBER, DEEP, GR[1], GR[0], AMBER, DEEP)[k])


# ------------------------------------------------------------------ the fronts
def wall(st, half, back, y, z0, z1, paint, cut=12):
    m = {(a, b + y) for a, b in chamfer(CX - half, CX + half - 1, back - y, 0, cut)}

    def side(x, z, f):
        c = paint(x, z - z0, f)
        return c or (PLASTER["lfr".index(f)] if f != "r" else PLASTER[2])
    st.block(m, z0, z1, PLASTER[2], side)


def dado(x, k, f):
    """the stone foot of a plastered wall"""
    if k < 10:
        i = "lfr".index(f)
        return (K["e"], K["u"], K["g"])[i] if k in (0, 9) else (K["W"], K["E"], K["e"])[i] if k == 8 else (K["E"], K["e"], K["u"])[i] if (int(abs(x + .5 - CX)) + (8 if k > 4 else 0)) % 16 and k != 4 else (K["u"], K["u"], K["g"])[i]


def shrine(st):
    """1. the shrine, tall: one storey of plaster behind red columns, round windows, the red bay and the name board"""
    terrace(st, 136, -72, 0, 0, 12, 14, 40)
    y, z0 = -20, 12

    def paint(x, k, f):
        X = abs(x + .5 - CX)
        if f == "f" and X < 24:
            return DARK if X > 22 else DEEP if k % 2 and X > 12 else MID
        return dado(x, k, f) or (PLASTER[2] if k > 78 else None)
    wall(st, 116, -66, y, z0, EAVE, paint)
    for s in (-1, 1):
        for b in (44, 76):
            round_window(st, CX + s * b, y, z0 + 50)
    doors(st, y + 1, z0, h=36)
    for s in (-1, 1):
        for b in BAYS:
            column(st, CX + s * b, -8, z0, EAVE - 14)
    beam(st, -7, EAVE - 26, 130)
    board(st, -4, EAVE - 30)
    for s in (-1, 1):
        for b in (44, 76, 108):
            lantern(st, CX + s * b, -5, EAVE - 27)


def galleries(st):
    """2, the owner's pick. Two storeys: a balcony all the way across, lattice doors behind it, round windows below"""
    terrace(st, 136, -72, 0, 0, 12, 16, 40)
    y, z0, mid = -20, 12, 62

    def paint(x, k, f):
        X = abs(x + .5 - CX)
        z = k + z0
        if z > mid:
            if f == "f" and X < 96:
                return leaf(int(X) % 16, z - mid, 40, x) if z - mid < 40 else DEEP
            return None
        if f == "f" and X < 24:
            return MID
        return dado(x, k, f) if k < 5 else None
    wall(st, 120, -66, y, z0, EAVE, paint, 16)
    for s in (-1, 1):
        for b in (44, 76):
            round_window(st, CX + s * b, y, 41)
    doors(st, y + 1, z0, h=32)
    m = {(a, b - 6) for a, b in chamfer(CX - 128, CX + 127, -40, 0, 16)}
    st.block(m, mid - 4, mid, lambda x, yy: K["E"], lambda x, z, f: (GOLD if z == mid - 1 else DEEP if z == mid - 4 else MID) if f == "f" else (GOLD if z == mid - 1 else HI if f == "l" else DARK))
    front = {}
    for a, b in m:
        front[a] = max(b, front.get(a, b))
    for x, yy in front.items():                              # the balustrade, round the corners too
        u = int(abs(x + .5 - CX))
        for k in range(12):
            c = HI if k == 11 else DEEP if k == 10 else MID if k == 0 else GR[0] if u == 127 else (GR[1] if (u % 8 == 3 or k in (4, 7) and u % 8 < 4) else None)
            st.dot(x, yy - 1, mid + k, c)
    for s in (-1, 1):
        for b in BAYS:
            if b > 120:                                       # under the balcony's cut corners
                column(st, CX + s * (b - 8), -14, z0, mid - 4)
                continue
            column(st, CX + s * b, -8, z0, mid - 4)
            if b < 120:
                column(st, CX + s * b, -10, mid, EAVE - 6)
    board(st, -4, 73)
    for s in (-1, 1):
        for b in (44, 76):
            lantern(st, CX + s * b, -9, EAVE - 11)


def lattice(st):
    """3. lattice doors in every bay, gold on red from end to end, under a high painted beam"""
    terrace(st, 136, -72, 0, 0, 12, 14, 40)
    y, z0 = -20, 12

    def paint(x, k, f):
        X = abs(x + .5 - CX)
        if f == "f" and X < 96:
            if k < 48:
                return leaf(int(X) % 16, k, 48, x)
            if k < 54:
                return GOLD if k in (48, 53) else MID if k > 49 else DEEP
            return GR[2] if (int(X) % 8 in (0, 7) or k in (54, 70)) else GR[0] if (int(X) + k) % 4 == 0 else INK if k < 70 else DEEP
        return dado(x, k, f) or (PLASTER[2] if k > 78 else None)
    wall(st, 116, -66, y, z0, EAVE, paint)
    doors(st, y + 1, z0, h=40)
    for s in (-1, 1):
        for b in BAYS:
            column(st, CX + s * b, -8, z0, EAVE - 14, red=False)
    beam(st, -7, EAVE - 26, 130)
    board(st, -4, EAVE - 30)
    for s in (-1, 1):
        for b in (44, 76, 108):
            lantern(st, CX + s * b, -5, EAVE - 27)


def ramparts(st):
    """4. the shrine raised on two terraces with balustrades and a long flight of steps"""
    terrace(st, 142, -78, 0, 0, 12, 14, 40, rail=True)
    terrace(st, 122, -70, -12, 12, 12, 12, 40, rail=True)
    y, z0 = -28, 24

    def paint(x, k, f):
        X = abs(x + .5 - CX)
        if f == "f" and X < 24:
            return DARK if X > 22 else DEEP if k % 2 and X > 12 else MID
        return dado(x, k, f) or (PLASTER[2] if k > 66 else None)
    wall(st, 108, -66, y, z0, EAVE, paint)
    for s in (-1, 1):
        for b in (44, 76):
            round_window(st, CX + s * b, y, z0 + 44)
    doors(st, y + 1, z0, h=34)
    for s in (-1, 1):
        for b in (28, 60, 92):
            column(st, CX + s * b, -20, z0, EAVE - 14)
    beam(st, -19, EAVE - 26, 100)
    board(st, -12, EAVE - 30)
    for s in (-1, 1):
        for b in (44, 76):
            lantern(st, CX + s * b, -17, EAVE - 27)


def statue():
    """the Reserve's Arcanine, as installed there, with its shade on the grass left to the ground"""
    return solid.statue()


def mirror(a):
    b = Art(a.w, a.h)
    b.px = [q[::-1] for q in a.px]
    return b


FRONTS = dict(shrine=shrine, galleries=galleries, lattice=lattice, ramparts=ramparts)


def draw(kind):
    a = Art(W, H)
    st = Stage(a, G)
    FRONTS[kind](st)
    eave_shade(a)
    b = Art(W, H)
    st2 = Stage(b, G)
    st2.near = dict(st.near)
    roofs(st2), chains(st2)
    for y in range(H):
        for x in range(W):
            a.put(x, y, C['cap'][0] if b.px[y][x] == (255, 255, 255) else b.px[y][x])
    return a


DOWN = {K["y"]: K["o"], K["O"]: K["o"], K["d"]: K["o"], K["W"]: K["e"], K["E"]: K["e"], K["e"]: K["u"], K["o"]: K["g"], K["u"]: K["s"],
        HI: MID, MID: DEEP, DEEP: DARK, DARK: INK, GOLD: AMBER, AMBER: DEEP, PEACH: AMBER, GR[0]: GR[1], GR[1]: GR[2]}


def eave_shade(a):
    """the roof throws its shade on everything just under it"""
    for y in range(150, 170):
        for x in range(W):
            if a.px[y][x]:
                a.px[y][x] = DOWN.get(a.px[y][x], a.px[y][x])


def split(a):
    """-> (stone, timber): the same drawing in its two palettes. Where ground shows too, the smaller one borrows the other's colours"""
    W, H = a.w, a.h
    out, fixed = (Art(W, H), Art(W, H)), 0
    near = lambda c, s: min(sorted(s), key=lambda p: sum((u - v) ** 2 for u, v in zip(p, c)))
    for ty in range(0, H, 8):
        for tx in range(0, W, 8):
            cells = [(x, y) for y in range(ty, ty + 8) for x in range(tx, tx + 8)]
            got = {q: a.px[q[1]][q[0]] for q in cells if a.px[q[1]][q[0]]}
            one = [q for q, c in got.items() if c in P8 and c not in P12]
            two = [q for q, c in got.items() if c in P12 and c not in P8]
            assert all(c in P8 or c in P12 for c in got.values()), [c for c in got.values() if c not in P8 and c not in P12][:3]
            if one and two and len(got) < 64:
                s, n = (P8, 0) if len(one) > len(two) else (P12, 1)
                fixed += 1
                for (x, y), c in got.items():
                    out[n].put(x, y, c if c in s else near(c, s))
                continue
            for (x, y), c in got.items():
                out[0 if c in P8 and (not two or c not in P12) else 1].put(x, y, c)
    return out[0], out[1], fixed


if __name__ == "__main__":
    import sys
    print("palettes", len(P8), len(P12))
    from PIL import Image
    from building import EG
    from sheets import stats
    from building import image
    g = Image.new("RGB", ((CW + 1) * 32, (CH + 1) * 32))
    for y in range(g.height // 16):
        for x in range(g.width // 16):
            EG.render_meta(g, 1, x * 16, y * 16)
    for n, k in enumerate(FRONTS):
        s, t, fixed = split(draw(k))
        print(k, "tiles, colours:", stats(s), stats(t), "borrowed", fixed)
        for p in (s, t):
            i = image(p)
            g.paste(i, (n % 2 * (CW + 1) * 16 + 8, n // 2 * (CH + 1) * 16 + 8), i)
    g.resize((g.width * 2, g.height * 2), 0).save(sys.argv[1])
