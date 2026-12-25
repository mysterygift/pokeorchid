"""07: round 3 of the outside. Outside A (Rustboro's block of flats on General palette 5), made taller, with the two big dishes
on the roof and a wrap-around marquee canopy over the door.

Owner: "I like the exterior of A but I want it to be taller and have the big satellite dishes from C, maybe one pointing
forward and one pointing right. I'd like a scrolling marquee on the front of the building as well on an overhang above the
entrance that wraps around."

Three storeys (the inside's round 3 has three floors: 1F reception, 2F studio, 3F gallery and newsroom, joined by a
lift): 9 x 7, x2-10 y21-27, one more row of windows than Rustboro's, door still at (6, 27), grown north only.
HEIGHTS keeps a four-storey "B" (x2-10 y20-27) for reference; the sheets draw only A.
The roof (parapet, flat roof, roof unit) is Rustboro's as it was. The red gantry mast and the small dish are gone: the two big
dishes take the roof. Moves, as round 2 plus: the tree at (10-11, 19-21) slides two columns east to (12-13, 19-21) and the
flower at (13, 21) goes; the old path stub at x4-5 is ended two rows above the building.

V = 1 draws every new piece at its first pass, V = 2 at its perspective, colour and shading pass (art3.py).
"""
import copy as _copy

from kit import *
import art3 as A
import outside2 as O

R = O.R
BURA = Source("general", "tosa_port", "Bura")
X0 = 2
PAL5 = tuple(R.p.pal(5))
HEIGHTS = {"A": 3, "B": 4}            # storeys
GRASS, PATH_L, PATH_R, PATH_BL, PATH_BR = 0x001, 0x210, 0x212, 0x218, 0x21A


def top_row(storeys):
    return 27 - 3 - storeys           # roof rows, then one row a storey, then the base row


# ------------------------------------------------------------------ the map as it would be
def clear_site(b, storeys):
    y0 = top_row(storeys)
    house = {(x, y, q): list(b.q[x, y, q]) for x in range(10, 14) for y in range(24, 28) for q in range(4)}
    tree = {(x, y, q): list(b.q[x, y, q]) for x in (10, 11) for y in range(19, 22) for q in range(4)}
    for y in range(19, 28):
        for x in range(X0, 16):
            if (x, y) in ((14, 20),):                      # the flower that stays
                continue
            if x in (4, 5) and y < 22:
                continue
            b.put(BURA, GRASS, x, y)
    for (x, y, q), st in house.items():                    # House1 two columns east
        b.q[x + 2, y, q] = st
    for y in (26, 27):
        b.put(BURA, 0x004, 11, y)
    for (x, y, q), st in tree.items():                     # the tree two columns east
        b.q[x + 2, y, q] = st
    end = y0 - 2                                           # the stub ends two rows behind the building
    for y in range(18, 22):
        if y < end:
            b.put(BURA, PATH_L, 4, y), b.put(BURA, PATH_R, 5, y)
        elif y == end:
            b.put(BURA, PATH_BL, 4, y), b.put(BURA, PATH_BR, 5, y)
        else:
            b.put(BURA, GRASS, 4, y), b.put(BURA, GRASS, 5, y)


def block(b, storeys):
    """Rustboro's block, 9 wide, on palette 5: roof (3 rows), a row of windows a storey above the door row, the base row"""
    y0 = top_row(storeys)
    win = [0x238, 0x23A, 0x239, 0x23A, 0x239, 0x23A, 0x239, 0x23A, 0x23B]
    rows = [[0x220] + [0x221] * 6 + [0x222, 0x223],
            [0x228] + [0x229] * 6 + [0x22A, 0x22B],
            [0x230] + [0x231] * 7 + [0x233]]
    rows += [win] * (storeys - 1)
    rows += [[0x238, 0x23A, 0x239, 0x239, 0x227, 0x239, 0x239, 0x23A, 0x23B],
             [0x240, 0x241, 0x241, 0x241, 0x22F, 0x241, 0x241, 0x241, 0x243]]
    cells = O.lay(b, R, rows, X0, y0, under=(BURA, GRASS))
    O.recolour(b, cells, R.p.pal(11), PAL5)
    O.recolour(b, cells, R.p.pal(8), PAL5, imap={})
    return y0


# ------------------------------------------------------------------ laying drawings onto the board, two layers a quadrant at most
def paint(b, art, X, Y, src, how="new", pal=PAL5):
    """art (indices of pal) with its top left at board pixel (X, Y). Each quadrant it touches gets one more layer; if the
    quadrant already has two and the top one is in the same palette, the drawing is merged into that top tile instead"""
    hit = {}
    for y in range(art.h):
        for x in range(art.w):
            v = art.px[y][x]
            if v is None:
                continue
            gx, gy = X + x, Y + y
            k = (gx // 16, gy // 16, (gy % 16) // 8 * 2 + (gx % 16) // 8)
            hit.setdefault(k, {})[(gy % 8) * 8 + gx % 8] = v
    for k, pix in hit.items():
        st = b.q.setdefault(k, [])
        if len(st) >= 2 and st[-1].pal == tuple(pal):
            t = list(st[-1].t)
            for i, v in pix.items():
                t[i] = v
            st[-1] = Layer(t, pal, src, how)
        elif len(st) >= 2 and all(0 not in l.t for l in st[:1]) and st[0].pal == tuple(pal) and st[1].pal == tuple(pal):
            t = [hi or lo for lo, hi in zip(st[0].t, st[1].t)]
            for i, v in pix.items():
                t[i] = v
            b.q[k] = [Layer(t, pal, src, how)]
        else:
            t = [0] * 64
            for i, v in pix.items():
                t[i] = v
            st.append(Layer(t, pal, src, how))


def shade(b, mask, darker=A.DARKER, name="shadow"):
    """one step darker at these board pixels, on whatever palette-5 layer shows there (a shadow on the roof or wall)"""
    hit = {}
    for gx, gy in mask:
        k = (gx // 16, gy // 16, (gy % 16) // 8 * 2 + (gx % 16) // 8)
        hit.setdefault(k, []).append((gy % 8) * 8 + gx % 8)
    for k, idx in hit.items():
        st = b.q.get(k)
        if not st:
            continue
        for i in idx:
            for n in range(len(st) - 1, -1, -1):
                l = st[n]
                if l.t[i] or n == 0:
                    if l.pal == PAL5 and l.t[i] in darker:
                        t = list(l.t)
                        t[i] = darker[t[i]]
                        st[n] = Layer(t, l.pal, l.src if l.src.endswith("(shaded)") else l.src + " (shaded)", "new" if l.how == "new" else "cut out")
                    break


# ------------------------------------------------------------------ the dishes and the canopy
def dishes(b, y0, V):
    """facing you on the left, facing east in the middle (its feed arm pointing at the roof unit's side of the roof)"""
    roof = y0 * 16
    if V == 1:
        fwd = A.trim(A.dish_fwd_v1())[0]
        east = A.dish_east_v1()
        put = [(fwd, 44, roof + 31 - fwd.h, "dish facing you (Mossdeep, cut out)", "cut out"),
               (east, 104 - 22, roof + 32 - 58, "dish facing east (new)", "new")]
    else:
        fwd, east = A.dish_fwd_v2(), A.dish_east_v2()
        put = [(fwd, 62 - 28, roof + 32 - 58, "dish facing you (Mossdeep bowl + new mount)", "new"),
               (east, 104 - 28, roof + 31 - 58, "dish facing east (new)", "new")]
    if V == 2:
        mask = set()
        for art, X, Y, _, _ in put:
            mask |= {(X + x, Y + y) for x, y in A.cast_mask(art)}
        shade(b, mask)
    for art, X, Y, name, how in put:
        if V == 2 and "Mossdeep" in name:
            # the vanilla bowl's pixels stay "cut out"; only the mount is new
            v, dx, dy = A.trim(A.vanilla_dish())
            mount = A.copy(art)
            bowl = A.Art(art.w, art.h)
            top = 58 - 13 - v.h + 4
            for y in range(v.h):
                for x in range(v.w):
                    if v.px[y][x] is not None:
                        bowl.put(28 - v.w // 2 + x, top + y, v.px[y][x])
                        mount.px[top + y][28 - v.w // 2 + x] = None
            paint(b, mount, X, Y, "dish mount (new)", "new")
            paint(b, bowl, X, Y, name, "cut out")
        else:
            paint(b, art, X, Y, name, how)


CANOPY_XY = (4 * 16, 26 * 16)           # over cells x4-8 of the door row's upper cell (y26)


def canopy(b, V, frame):
    X, Y = CANOPY_XY
    if V == 1:
        art = A.canopy_v1(frame)
    else:
        art = A.canopy_v2(frame)
    paint(b, art, X, Y, "marquee canopy (new)", "new")


def canopy_shadow(b, V):
    X, Y = CANOPY_XY
    if V == 1:
        mask = {(x, 16) for x in range(A.CW)}
    else:
        mask = A.canopy_shadow()
    shade(b, {(X + x, Y + y) for x, y in mask})


def people(b):
    b.who("brendan/walking", 6, 28, 1)
    b.who("cameraman", 8, 28, 2)
    b.who("reporter_f", 9, 28, 3, flip=True)
    b.who("little_girl", 4, 29, 1)


def base(height, V):
    """everything but the canopy's moving band"""
    storeys = HEIGHTS[height]
    b, _, _ = city("BuraCity")
    clear_site(b, storeys)
    y0 = block(b, storeys)
    canopy_shadow(b, V)
    dishes(b, y0, V)
    people(b)
    return b, y0


def build(height, V, frame=0):
    b, y0 = base(height, V)
    canopy(b, V, frame)
    return b, y0


def with_frame(b, V, frame):
    c = Board(b.w, b.h)
    c.q = {k: list(st) for k, st in b.q.items()}
    c.sprites = list(b.sprites)
    canopy(c, V, frame)
    return c


def site(b, y0):
    """the building's cells and the row behind it (the dishes rise into it)"""
    return O.site(b, X0, y0 - 1, 9, 28 - (y0 - 1))


VIEW = (0, 16 * 16, 18 * 16, 31 * 16)


if __name__ == "__main__":
    for V in (1, 2):
        cells = []
        for h in ("A",):
            b, y0 = build(h, V)
            cells.append(("Three storeys (1F reception, 2F studio, 3F gallery), 9 x %d: x2-10, y%d-27" % (28 - y0, y0),
                          b.render().crop(VIEW)))
            c = site(b, y0).count()
            print("V%d %s" % (V, h), c["tiles"], c["by"], "palettes", c["palettes"], "clashes", c["clashes"])
        sheet("07_outside_tall_v%d.png" % V,
              "TV studio round 3: outside A, %s" % ("first pass (V1)" if V == 1 else "depth pass (V2)"),
              cells, 3, "Door (6, 27). Tree at x10-11 and House1 move 2 east; round 2's tree, bushes go. Marquee frame 0/16.",
              cols=1)
