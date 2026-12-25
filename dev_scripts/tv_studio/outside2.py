"""04: round 2 of the outside. Three apartment-sized buildings (9 x 6), each from a vanilla Gen 3 block, on Bura City.

A: Rustboro's flat-roofed block of flats, recoloured 1:1 onto General palette 5 (the Bura Gym's own colours), with a small
   Space Center dish and the Mossdeep gantry's lattice as a mast.
B: Slateport's Oceanic Museum front, already in gTileset_TosaPort, widened to 9 with the gantry lattice as a mast.
C: Tosa Port's own blue terminal (as in Inka City), widened to 9 with a fourth roof row, its shutter as the scenery dock
   and the Space Center's big dish on the roof.

Footprint for all three: x2-10, y22-27, door (6, 27) on the south road. The mast or dish rises into y19-21.
Moves: the tree at (6-7, 23-25) and the four bushes at x9 go; House1 slides two columns east (x10-13 -> x12-15, door warp
(11, 27) -> (13, 27)); its two flowers at x14 move to x11.
"""
from kit import *
import outside

R = Source("general", "rustboro", "Rustboro")
T = Source("general", "tosa_port", "Tosa Port")
M = Source("general", "mossdeep", "Mossdeep")
X0, Y0, W9 = 2, 22, 9
DOOR = (X0 + 4, Y0 + 5)


def recolour(b, cells, frm, to, how="recoloured", imap=None):
    """every layer drawn in palette frm on these cells is redrawn in palette to, index for index (shading untouched)"""
    frm = tuple(frm)
    for k in cells:
        for q in range(4):
            st = b.q.get(k + (q,), [])
            for i, l in enumerate(st):
                if l.pal == frm:
                    t = l.t if not imap else tuple(imap.get(v, v) for v in l.t)
                    st[i] = Layer(t, to, l.src, how)


def lay(b, src, rows, x0=X0, y0=Y0, under=None):
    """rows of metatile ids; ('f', id) is the same piece mirrored; None leaves the cell"""
    placed = []
    for j, r in enumerate(rows):
        for i, v in enumerate(r):
            if v is None:
                continue
            flip = isinstance(v, tuple)
            m = v[1] if flip else v
            b.put(src, m, x0 + i, y0 + j, flip=flip, under=under if j == 0 else None)
            placed.append((x0 + i, y0 + j))
    return placed


def tops(b, src, m, x, y, pal_to=None, how="as is"):
    """only the top layer of a metatile, laid over what is there (the gantry lattice and box are top-layer pieces)"""
    for q in range(4):
        l = src.quad(m, 1, q)
        if l and any(l.t):
            if pal_to:
                l = Layer(l.t, pal_to, l.src, "recoloured")
            elif how != "as is":
                l = Layer(l.t, l.pal, l.src, how)
            b.over(x, y, q, l)


def mast(b, x, y_base, n=3):
    """The Mossdeep rocket gantry's lattice (top-layer pieces in General palette 1): its box on top, n lattice cells"""
    tops(b, M, 0x371, x, y_base - n)
    for k in range(n):
        tops(b, M, 0x379, x, y_base - n + 1 + k)


def small_dish(b, x, y, pal_to, shade=4):
    """the Space Center's little dish (top layer, Mossdeep olive palette 8), nearest colour in pal_to"""
    src = M.p.pal(8)
    near = lambda c: min(range(1, 16), key=lambda k: sum((a - b_) ** 2 for a, b_ in zip(c, pal_to[k])))
    remap = {k: near(src[k]) for k in range(1, 16)}
    # olive roof and its shade (13-15) knocked out, and the Space Center's roof lip
    # (bottom two rows) dropped
    for q in range(4):
        l = M.quad(0x334, 1, q)
        t = [0 if v in (13, 14, 15) or (q >= 2 and k >= 48) else shade if v == 14 else remap[v] if v else 0
             for k, v in enumerate(l.t)]
        b.over(x, y, q, Layer(tuple(t), pal_to, "Mossdeep (dish)", "cut out"))


# the lifebuoy over the museum's door becomes a little television: the frame band, its red stripes and colours kept
TV_EMBLEM = ["2222777777772222",
             "4444719aaaa74444",
             "ddd479aaaaa74ddd",
             "ddd47aaaaaa74ddd",
             "ddd47aaaaaa74ddd",
             "4444777777774444",
             "5555555775555555"]


def tv_emblem(b, x, y):
    for q in (2, 3):
        old = T.quad(0x2BE, 1, q)
        t = list(old.t)
        for j, row in enumerate(TV_EMBLEM):
            for i in range(8):
                t[(j + 1) * 8 + i] = int(row[(q - 2) * 8 + i], 16)
        st = b.q[x, y, q]
        st[-1] = Layer(t, old.pal, "emblem (new)", "new")


def clear_site(b, bura):
    """the corner as it will be: tree and bushes gone, House1 two columns east"""
    house = {(x, y, q): list(b.q[x, y, q]) for x in range(10, 14) for y in range(24, 28) for q in range(4)}
    for y in range(Y0 - 1, Y0 + 6):
        for x in range(X0, 16):
            b.put(bura, 0x001, x, y)
    for (x, y, q), st in house.items():
        b.q[x + 2, y, q] = st
    for y in (26, 27):
        b.put(bura, 0x004, 11, y)


GRASS = None


def look_a(b):
    """Rustboro's block, 9 x 6, as vanilla but in General palette 5; its roof unit kept; mast and a small dish added"""
    rows = [[0x220] + [0x221] * 6 + [0x222, 0x223],
            [0x228] + [0x229] * 6 + [0x22A, 0x22B],
            [0x230] + [0x231] * 7 + [0x233],
            [0x238, 0x23A, 0x239, 0x23A, 0x239, 0x23A, 0x239, 0x23A, 0x23B],
            [0x238, 0x23A, 0x239, 0x239, 0x227, 0x239, 0x239, 0x23A, 0x23B],
            [0x240, 0x241, 0x241, 0x241, 0x22F, 0x241, 0x241, 0x241, 0x243]]
    cells = lay(b, R, rows, under=(Source("general", "tosa_port", "Bura"), 0x001))
    pal5 = R.p.pal(5)              # General palette 5, the Gym's tan, blue-grey and navy
    recolour(b, cells, R.p.pal(11), pal5)
    recolour(b, cells, R.p.pal(8), pal5, imap={})
    small_dish(b, X0 + 3, Y0 + 1, pal5)
    mast(b, X0 + 1, Y0 + 1)


def look_b(b):
    """Slateport's Oceanic Museum front as Tosa Port has it, 9 wide; the gantry's lattice behind the ridge"""
    rows = [[0x295] + [0x296] * 7 + [0x297],
            [0x29D] + [0x29E] * 7 + [0x29F],
            [0x29D] + [0x29E] * 7 + [0x29F],
            [0x2A5] + [0x2A6] * 7 + [0x2A7],
            [0x2AD, 0x2AE, 0x268, 0x2BD, 0x2BE, 0x2BF, 0x269, 0x2AE, 0x2AF],
            [0x2B5, 0x2B6, 0x2B6, 0x2C5, 0x2C6, 0x2D7, 0x2B6, 0x2B6, 0x2B7]]
    lay(b, T, rows)
    tv_emblem(b, X0 + 4, Y0 + 4)
    mast(b, X0 + 7, Y0 - 1, 3)              # stands on the ground behind the ridge


def look_c(b):
    """Tosa Port's blue terminal, 9 wide, four roof rows; shutter as the scenery dock; Space Center dish on the roof"""
    rows = [[0x396] + [0x397] * 7 + [0x398],
            [0x399, 0x39A, 0x3A5, 0x39A, 0x39A, 0x39A, 0x39A, 0x39A, 0x39B],
            [0x399] + [0x39A] * 7 + [0x39B],
            [0x39C] + [0x39D] * 7 + [0x39E],
            [0x39F, 0x3AB, 0x3AC, 0x3A0, 0x3A9, 0x3A0, 0x3A8, 0x3A0, 0x3A1],
            [0x3A2, 0x3AD, 0x3AE, 0x3A3, 0x3AA, 0x3A3, 0x3A3, 0x3A3, 0x3A4]]
    lay(b, T, rows)
    outside.dish_on(b, X0 + 5, Y0, T.p.pal(12))


LOOKS = (("A  Rustboro block (Gym colours)", look_a), ("B  Oceanic Museum front (Tosa Port)", look_b),
         ("C  Tosa Port terminal, widened", look_c))


def people(b):
    b.who("brendan/walking", DOOR[0], DOOR[1] + 1, 1)
    b.who("cameraman", 8, 28, 2)
    b.who("reporter_f", 9, 28, 3, flip=True)
    b.who("little_girl", 4, 29, 1)


def build(look):
    b, bura, m = city("BuraCity")
    clear_site(b, bura)
    look(b)
    people(b)
    return b, bura


def site(b, x0=X0, y0=Y0 - 3, w=W9, h=9):
    s = Board(w, h)
    s.q = {(x - x0, y - y0, q): st for (x, y, q), st in b.q.items() if x0 <= x < x0 + w and y0 <= y < y0 + h}
    return s


if __name__ == "__main__":
    cells = []
    for name, look in LOOKS:
        b, bura = build(look)
        cells.append((name, b.render().crop((0, 15 * 16, 18 * 16, 31 * 16))))
        c = site(b).count()
        print(name, c["tiles"], c["by"], "palettes", c["palettes"], "clashes", c["clashes"])
    sheet("04_outside_ABC.png", "TV studio, Bura City: outside, round 2 (apartment sized, 9 x 6)", cells, 3,
          "x2-10, y22-27, door (6, 27). Tree and bushes go; House1 moves two columns east. Vanilla pieces only.", cols=3)
