"""01: the studio's outside, on Bura City as it stands, in two looks made of vanilla pieces.

A: the Mossdeep Space Center, cut down to 7 x 6 (its dish, fan, glass column and door as they are).
B: the Lilycove Contest Hall's flat studded roof and red front, 7 x 6, with the Space Center's dish set on the roof.
"""
from kit import *

M = Source("general", "mossdeep", "Mossdeep")
LC = Source("general", "lilycove", "Lilycove")
X0, Y0 = 2, 22            # top-left of the 7 x 6 footprint; door at (5, 27)
OLIVE = (13,)             # Mossdeep palette 8: the roof's plain olive, knocked out round the dish for look B


def cell(b, src, x, y, quads):
    """quads: four (metatile, quadrant) pairs, both layers"""
    for q, (m, s) in enumerate(quads):
        st = [src.quad(m, 0, s)]
        top = src.quad(m, 1, s)
        if top:
            st.append(top)
        b.q[x, y, q] = st


def clear_site(b, bura):
    for y in range(Y0 - 1, Y0 + 6):
        for x in range(X0, X0 + 7):
            b.put(bura, 0x001, x, y)
    for x in range(X0 + 7, X0 + 8):           # the tree at (6-7, 23-25) goes; the bushes at x9 stay
        pass


# plain Space Center roof, by row of the dish: top edge, middle, front lip (vanilla quadrants)
TOP = [(0x32E, 0), (0x32E, 0), (0x32F, 2), (0x32F, 3)]
MID = [(0x32F, 0), (0x32F, 1), (0x32F, 2), (0x32F, 3)]
LIP = [(0x3B5, 0), (0x3B5, 0), (0x3B5, 2), (0x3B5, 2)]


def look_a(b):
    rows = [[[(0x3A0, 0), (0x32E, 0), (0x3A0, 2), (0x32F, 3)], TOP, 0x3A5, 0x3A6, 0x3A7, TOP, 0x32E],
            [[(0x3A8, 0), (0x32F, 1), (0x3A8, 2), (0x32F, 3)], MID, 0x3AD, 0x3AE, 0x3AF, MID, 0x336],
            [[(0x3B0, 0), (0x32F, 1), (0x3B0, 2), (0x3B5, 2)], LIP, 0x3B5, 0x3B6, 0x3B7, LIP, 0x35B],
            [0x3B8, 0x3B9, 0x3BA, 0x2DD, 0x3BB, 0x3BC, 0x3BD],
            [0x2E2, 0x2E3, 0x2E4, 0x2E5, 0x2E6, 0x2E7, 0x2CF],
            [0x2EA, 0x2EB, 0x2EC, 0x2ED, 0x2EE, 0x2EF, 0x2D7]]
    for j, r in enumerate(rows):
        for i, v in enumerate(r):
            if isinstance(v, list):
                cell(b, M, X0 + i, Y0 + j, v)
            else:
                b.put(M, v, X0 + i, Y0 + j)


def flat(src, m, q):
    l = src.quad(m, 1, q) or src.quad(m, 0, q)
    st = [src.quad(m, 0, q), src.quad(m, 1, q)]
    t = list(st[0].t)
    if st[1]:
        t = [b_ or a for a, b_ in zip(t, st[1].t)]
    return t


def dish_on(b, x, y, pal_to):
    """The Space Center's dish (3 x 3) set on another roof. Every pixel equal to the plain roof behind it in the
    Space Center is knocked out; what is left keeps its drawing and takes the nearest colour of pal_to."""
    src = M.p.pal(8)

    def near(c):
        return min(range(1, 16), key=lambda k: sum((a - b_) ** 2 for a, b_ in zip(c, pal_to[k])))
    remap = {k: near(src[k]) for k in range(1, 16)}
    for j, (row, plain) in enumerate((((0x3A5, 0x3A6, 0x3A7), TOP), ((0x3AD, 0x3AE, 0x3AF), MID), ((0x3B5, 0x3B6, 0x3B7), LIP))):
        for i, m in enumerate(row):
            for q in range(4):
                t, bg = flat(M, m, q), flat(M, *plain[q])
                edge = lambda k: (j == 0 and q < 2 and k < 16) or (j == 2 and q >= 2 and k >= 48)   # roof edge and lip
                t = tuple(0 if v == g or edge(k) else remap[v] for k, (v, g) in enumerate(zip(t, bg)))
                if any(t):
                    b.over(x + i, y + j, q, Layer(t, pal_to, "Mossdeep (dish)", "cut out"))


def door_anim(name):
    im = Image.open(os.path.join(ROOT, "graphics/door_anims", name + ".png"))
    px = im.load()
    return [[tuple(px[(q & 1) * 8 + k % 8, half * 16 + (q >> 1) * 8 + k // 8] & 15 for k in range(64)) for q in range(4)]
            for half in (0, 1)]


def look_b(b):
    rows = [[0x2C0, 0x2C1, 0x2C1, 0x2C1, 0x2C1, 0x2C1, 0x2C2],
            [0x2C8, 0x2C9, 0x2C9, 0x2C9, 0x2C9, 0x2C9, 0x2CA],
            [0x2C8, 0x2C9, 0x2C9, 0x2C9, 0x2C9, 0x2C9, 0x2CA],
            [0x2D0, 0x2D1, 0x2D1, 0x2D1, 0x2D1, 0x2D1, 0x2D2],
            [0x2D8, 0x2D9, 0x2DA, None, 0x2DB, 0x2D9, 0x2DC],
            [0x2E0, 0x2E1, 0x2E2, None, 0x2E3, 0x2E1, 0x2E4]]
    for j, r in enumerate(rows):
        for i, v in enumerate(r):
            if v:
                b.put(LC, v, X0 + i, Y0 + j)
    pal1 = LC.p.pal(1)
    for half, quads in enumerate(door_anim("contest")):          # the Contest Hall's own door, closed frame
        for q, t in enumerate(quads):
            b.q[X0 + 3, Y0 + 4 + half, q] = [Layer(t, pal1, "door_anims/contest")]
    dish_on(b, X0 + 2, Y0 + 1, pal1)


def people(b):
    b.who("cameraman", 4, 29, 0)
    b.who("reporter_f", 6, 29, 2)
    b.who("little_girl", 8, 30, 1)


def build(look):
    b, bura, m = city("BuraCity")
    clear_site(b, bura)
    look(b)
    people(b)
    return b, bura


if __name__ == "__main__":
    cells = []
    for name, look in (("A  Space Center, cut down", look_a), ("B  Contest Hall with the dish", look_b)):
        b, bura = build(look)
        cells.append((name, b.render().crop((0, 15 * 16, 18 * 16, 34 * 16))))
        site = Board(7, 6)
        site.q = {(x - X0, y - Y0, q): st for (x, y, q), st in b.q.items() if X0 <= x < X0 + 7 and Y0 <= y < Y0 + 6}
        c = site.count()
        print(name, c["tiles"], c["by"], "palettes", c["palettes"], "clashes", c["clashes"])
    sheet("01_outside.png", "TV studio, Bura City: outside", cells, 3,
          "South-west corner, 7 x 6, door at (5, 27) on the south road. One tree goes. Vanilla pieces only.", cols=2)
