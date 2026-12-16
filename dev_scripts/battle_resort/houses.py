"""Battle Resort's buildings: modern Japanese houses after the owner's three photos. Thin seamed-metal roofs that oversail the walls, plain render or
board-marked concrete, cedar slats, dark timber-framed glass set back in its frames, decks, a pool. They are solids in plan (tile_depth.Stage) on Juran
City's canvas. Every colour is already in one of the game's palettes. Storeys, eaves and windows sit on one 8 px grid, so the buildings share tiles.

.venv/bin/python -B dev_scripts/battle_resort/houses.py out.png     draws them all and prints the tile count"""
import os
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
sys.path[:0] = [os.path.join(ROOT, "dev_scripts", "juran_city")]
import kit  # noqa: E402
from kit import Canvas, Stage, chamfer  # noqa: E402

BASE = dict(a=(131, 131, 139), b=(98, 98, 123), d=(74, 74, 98), N=(41, 49, 90),                       # roof metal
            C=(197, 222, 238), c=(115, 189, 246), k=(74, 115, 172), K=(57, 65, 98),                   # glass
            y=(222, 172, 115), o=(197, 131, 82), O=(136, 88, 56))                                     # cedar
kit.PALS["white"] = dict(BASE, W=(255, 255, 255), E=(230, 230, 238), L=(205, 205, 222), P=(156, 164, 189))
kit.PALS["grey"] = dict(BASE, W=(205, 205, 205), E=(172, 164, 172), L=(148, 139, 139), P=(106, 106, 123))   # same tiles, four colours changed
kit.PALS["pool"] = dict(W=(248, 248, 240), E=(230, 230, 222), L=(205, 205, 197), P=(164, 164, 164), d=(65, 65, 82), N=(40, 40, 56),
                        C=(172, 222, 255), c=(115, 189, 246), k=(82, 139, 197), K=(74, 115, 172), t=(148, 213, 197), y=(222, 172, 115), o=(197, 131, 82), O=(136, 88, 56))
DK = dict(W="P", E="P", L="P", P="d", a="d", b="d", d="N", C="K", c="K", k="K", K="N", y="O", o="O", O="N", t="K")
LT = dict(W="P", E="P", L="P", P="d", a="b", b="d", d="N", C="k", c="k", k="K", y="O", o="O", t="k")
for p in ("white", "grey", "pool"):
    have = kit.PALS[p]
    kit.DARK[p] = {k: v for k, v in DK.items() if k in have and v in have}
    kit.LIT[p] = {k: v for k, v in LT.items() if k in have and v in have}
SHADE = dict(W="L", E="P", L="P", P="d", a="b", b="d", C="c", c="k", k="K", K="K", y="o", o="O", O="O", d="d", N="N")
ST, UP = 24, 28                                                 # a storey, and the floor above it


def box(x0, x1, y0, y1, c=0):
    return chamfer(x0, x1, y0, y1, c)


# ------------------------------------------------------------------ walls and what is set in them
def wall(h, holes=(), z0=0, eave=5, boards=False, foot=True):
    """holes: (kind, x0, x1, z0, z1), z from the block's own foot. Light from the top left, the eave's shade along the top"""
    def plain(x, z, face):
        if face == "l":
            return "W"
        if face == "r":
            return "L"
        if foot and z < 3:
            return "P" if z < 2 else "L"
        if boards:                                              # concrete: board marks and the tie holes
            if z % 8 == 7:
                return "L"
            if z % 8 == 3 and x % 16 == 4:
                return "P"
        return "E"

    def f(x, z, face):
        z -= z0
        c = None
        if face == "f":
            for kind, a, b, lo, hi in holes:
                if a <= x <= b and lo <= z <= hi:
                    c = hole(kind, x - a, b - x, z - lo, hi - z, x)
                if x == b + 1 and lo <= z <= hi and kind not in ("slats", "louvre"):
                    c = c or "W"                                # the lit reveal on the right
                if a <= x <= b and z == lo - 1 and kind == "win":
                    c = "W"                                     # its sill
        c = c or plain(x, z, face)
        t = h - 1 - z
        if t < eave - 2:
            return SHADE[SHADE[c]] if c in "WEL" else SHADE[c]
        return SHADE[c] if t < eave else c
    return f


def hole(kind, l, r, b, t, x):
    w = l + r + 1
    if kind == "slats":                                          # upright cedar battens with a dark gap
        if not t or not b:
            return "O"
        return "yooO"[l % 4]
    if kind == "louvre":
        return "O" if not l or not r or not t else ("O", "o", "y", "o")[b % 4]
    if kind == "slot":
        return "N" if not t or not l else "K" if t < 4 else "k" if r else "c"
    if kind == "door":                                           # cedar door with a glazed strip
        if not l or not r or not t:
            return "O"
        if t == 1 or l == 1:
            return "N"
        if l in (3, 4):
            return "c" if t in (4, 5, 6) else "k" if b > 1 else "O"
        if l == 5:
            return "O"
        if r == 3 and 5 < b < 10:
            return "N"
        return "o" if (l - 6) % 4 else "y"
    # sliders: cedar frame, the glass set back 2 px so the head and the left jamb throw shade on it
    if not l or not r or not t or not b:
        return "o" if l and t else "O"
    u, n = l % 16, (x // 16) % 4
    if not u or r < 1:
        return "o"
    if u == 15:
        return "O"
    if t < 3 or u == 1:
        return "K"
    if kind != "win" and n == 3 and u < 6:                       # a curtain drawn back
        return "P" if u % 2 else "L"
    g = u + b
    if n % 2 == 0 and g in (13, 14):
        return "C"
    return "c" if b > 8 else "k"


# ------------------------------------------------------------------ roofs
def metal(x):
    """standing seams every 8 px, each with a lit side and the shade it throws"""
    return {4: "a", 5: "d"}.get(x % 8, "b")


def roof(st, x0, x1, y0, y1, z, cut=4):
    """a thin slab of seamed metal: a lit cap along the back and left, a dark one on the right, a snow rail, a gutter, and cedar under the eave"""
    m = box(x0, x1, y0, y1, cut)

    def top(x, y):
        if (x, y - 1) not in m or (x - 1, y) not in m or (x - 1, y - 1) not in m:
            return "P"
        if (x, y - 2) not in m or (x - 2, y) not in m:
            return "a"
        if (x + 2, y) not in m:
            return "d"
        if y == y1:
            return "P"
        if y == y1 - 1:
            return "d"
        return "d" if y == y1 - 8 and x % 8 != 4 else metal(x)
    st.block(m, z, z + 4, top, lambda x, k, f: "O" if k == z else "N" if k == z + 1 or f == "r" else "d")


def metal_fill(st, x0, x1, y0, y1, z, shade=6):
    """the lower roof where it runs along the foot of an upper wall, in that wall's shade"""
    for x, y in box(x0, x1, y0, y1):
        st.dot(x, y, z, SHADE[metal(x)] if y < y0 + shade else metal(x))


def paving(st, x0, x1, y0, y1, z):
    """the terrace on a lower roof: pale slabs, shaded along the wall behind"""
    for x, y in box(x0, x1, y0, y1):
        row = st.g + y - z
        c = "L" if row % 8 == 0 or (x + row // 8 % 2 * 8) % 16 == 0 else "E"
        st.dot(x, y, z, SHADE[c] if y - y0 < 4 else c)


def flat_roof(st, x0, x1, y0, y1, z):
    """a lower roof, the same slab; a terrace may be laid on it"""
    roof(st, x0, x1, y0, y1, z)


def cast(st, x0, x1, y0, y1, z):
    """the shade a storey throws to its right on the roof below"""
    for x, y in box(x0, x1, y0, y1):
        k = (x, st.g + y - z)
        if st.near.get(k) == y and 0 <= k[1] < st.a.h and 0 <= x < st.a.w:
            c = {v: q for q, v in st.a.c.items()}.get(st.a.px[k[1]][x])
            if c:
                st.a.put(x, k[1], SHADE[c])


def skylight(st, x, y, z):
    for i in range(12):
        for j in range(7):
            st.dot(x + i, y + j, z, "a" if not i or not j else "N" if j == 6 or i == 11 else "C" if i + j in (7, 8) else "c" if j < 3 else "k")


# ------------------------------------------------------------------ fittings
def rail(st, x0, x1, y, z, h=8):
    """a glass balustrade: what is behind it shows through"""
    for x in range(x0, x1 + 1):
        u = x % 16
        st.dot(x, y, z + h, "W")
        st.dot(x, y, z + h - 1, "P")
        st.dot(x, y, z, "P")
        for k in range(1, h - 1):
            st.dot(x, y, z + k, "d" if not u else "C" if u + k in (9, 10) else None)


def deck(st, x0, x1, y0, y1, z=4):
    """boards running along the house, the edge board lit, dark underneath"""
    m = box(x0, x1, y0, y1)

    def top(x, y):
        if y - y0 < 3:
            return "O"                                           # the house's shade
        if y == y1:
            return "y"
        k = (y1 - y) % 4
        return "O" if k == 3 else "y" if k == 0 and (x + (y1 - y) * 2) % 16 < 8 else "O" if (x + ((y1 - y) // 4 % 2) * 16) % 32 == 5 else "o"
    st.block(m, 0, z, top, lambda x, k, f: "O" if k == z - 1 else "N" if x % 16 > 1 else "O")


def step(st, c, y, w=10):
    st.block(box(c - w, c + w - 1, y, y + 6), 0, 3, lambda x, j: "W" if j < y + 5 else "E", "P")


def lounger(st, x, y, z):
    st.block(box(x, x + 13, y, y + 5), z, z + 2, lambda i, j: "C" if i < x + 4 else "L" if j == y + 5 else "W", "P")
    st.block(box(x, x + 4, y, y + 5), z + 2, z + 4, lambda i, j: "c" if j > y + 3 else "C", "P")
    for i in range(x + 1, x + 15):
        st.dot(i, y + 6, z, "P")


def table(st, x, y, z):
    for d in (-6, 10):
        st.block(box(x + d, x + d + 4, y, y + 4), z, z + 4, lambda i, j: "y" if j < y + 4 else "o", "O")
    st.block(box(x, x + 8, y - 1, y + 4, 2), z, z + 7, lambda i, j: "W" if i + j < x + y + 7 else "E", lambda i, k, f: "P" if k > z + 4 else "N" if abs(i - x - 4) < 2 else None)
    for i in range(x - 5, x + 16):
        st.dot(i, y + 5, z, "O")


def lamp(st, x, y, z=11):
    for i, j, c in ((0, 0, "N"), (1, 0, "N"), (0, 1, "y"), (1, 1, "W"), (0, 2, "y"), (1, 2, "y"), (0, 3, "O"), (1, 3, "O")):
        st.dot(x + i, y, z - j, c)


def finish(cv, reach=10):
    cv.drop(2, cv.w - 5, cv.h - 28, cv.h - 14, reach)
    return cv.edge(2)


# ------------------------------------------------------------------ the buildings
def villa():
    """Villa de Pula, 13 x 9: a long glass floor with a terrace over it, a second floor set back to the left under a wide roof, a concrete wall at one end"""
    cv = Canvas(13, 9, "white")
    st = Stage(cv, 77)
    st.block(box(6, 201, 0, 34, 6), 0, ST, "E", wall(ST, [("glass", 24, 71, 1, 18), ("slats", 72, 87, 0, 18), ("door", 96, 111, 0, 16), ("slats", 120, 135, 0, 18), ("glass", 136, 199, 1, 18)]))
    flat_roof(st, 2, 205, -2, 40, ST)
    z = UP
    paving(st, 16, 202, 14, 38, z)
    st.block(box(24, 139, -6, 14, 6), z, z + ST, "E", wall(ST, [("glass", 32, 95, 1, 18), ("louvre", 104, 127, 4, 18)], z, foot=False))
    roof(st, 18, 141, -14, 20, z + ST)
    skylight(st, 60, 4, z + ST + 4), skylight(st, 76, 4, z + ST + 4)
    st.block(box(113, 126, -8, 0, 1), z + ST + 4, z + ST + 14, lambda x, y: "N" if 115 < x < 124 and -7 < y < -2 else "W", lambda x, k, f: "P" if f == "r" else "L" if k % 4 else "E")
    cast(st, 140, 146, 0, 20, z)
    rail(st, 22, 202, 38, z)
    lounger(st, 152, 18, z), lounger(st, 176, 18, z)
    st.block(box(4, 17, 22, 40, 3), 0, z + 16, lambda x, y: "W", lambda x, k, f: {"l": "W", "f": "P" if k % 8 == 7 or (k % 8 == 3 and x == 11) else "L", "r": "P"}[f])
    lamp(st, 91, 35), lamp(st, 115, 35)
    deck(st, 24, 203, 35, 50)
    step(st, 104, 51)
    return finish(cv)


def house(tone="white", flip=False, w=7):
    """two floors, the upper stepped back over the lower roof: the first photo in white, the second in grey concrete"""
    cv = Canvas(w, 8, tone)
    X = cv.w - 1
    st = Stage(cv, 79)
    c = cv.w // 2
    st.block(box(6, X - 6, 0, 32, 6), 0, ST, "E", wall(ST, [("door", c - 8, c + 7, 0, 16), ("slats", 24, 39, 0, 18), ("glass", 72, 103, 1, 18), ("slot", 13, 16, 5, 17), ("slot", 19, 22, 5, 17)], boards=tone == "grey"))
    flat_roof(st, 2, X - 2, -4, 38, ST)
    z = UP
    a, b = (6, X - 30) if not flip else (30, X - 6)
    paving(st, *((b + 1, X - 5) if not flip else (5, a - 1)), 0, 36, z)
    st.block(box(a, b, -6, 20, 6), z, z + ST, "E", wall(ST, [("louvre", 16, 31, 3, 18), ("win", 40, 71, 3, 18)] if tone == "white" else
                                                        [("win", 40, 71, 3, 18), ("louvre", 72, 87, 3, 18), ("slot", 93, 96, 5, 18)], z, foot=False, boards=tone == "grey"))
    metal_fill(st, a - 2, b + 2, 21, 37, z)
    roof(st, a - 4, b + 3, -8, 26, z + ST)
    skylight(st, 60, 8, z + ST + 4)
    cast(st, b + 1, b + 5, 0, 24, z)
    r = (b + 5, X - 5) if not flip else (5, a - 5)
    rail(st, *r, 36, z)
    lamp(st, c + 10, 33)
    step(st, c, 33)
    return finish(cv, 8)


def pool(w=9, h=6):
    """the villa's pool: white coping, water to the brim at the front, the tiled back wall seen under the edge, steps in at the left, a deck with loungers"""
    cv = Canvas(w, h, "pool")
    st = Stage(cv, 4)
    X, Y = cv.w - 1, cv.h - 1
    deck(st, 0, X, 0, Y - 8, 4)
    x0, x1, y0, y1 = 8, X - 40, 8, Y - 16
    for x in range(x0, x1 + 1):
        for y in range(y0, y1 + 1):
            i, j, r, s = x - x0, y - y0, x1 - x, y1 - y
            if min(i, r) < 4 or j < 4 or s < 3:
                c = "W" if i < 1 or j < 1 else "P" if r < 1 else "E" if (x if j < 4 or s < 3 else y) % 8 else "L"
            elif j < 10:                                          # the far wall, seen through the water: mosaic
                c = "K" if j == 4 else ("k", "t")[(x // 4 + j // 3) % 2] if j < 8 else "k"
            elif i < 6:
                c = "k"                                          # shade of the left side
            elif i < 22 and j < 34:                               # steps going down
                c = "C" if (i - 6) % 5 == 0 else "c"
            else:
                u = (x + y // 8 % 2 * 8) % 16
                c = "C" if y % 8 == 2 and u < 7 or y % 8 == 6 and 11 < u < 15 else "c"
            st.dot(x, y, 4, c)
    for y in (12, 28, 44):
        lounger(st, X - 26, y, 4)
    return cv.edge(2)


ALL = dict(villa=villa, white=lambda: house("white"), grey=lambda: house("grey", True), pool=pool)


def budget():
    """tiles the whole set needs: shared between buildings, flips merged, white and grey counted once (they differ by palette only)"""
    out, each = set(), {}
    for n, f in ALL.items():
        cv = f()
        back = {v: k for k, v in cv.c.items()}
        t = set()
        for ty in range(cv.h // 8):
            for tx in range(cv.w // 8):
                g = tuple(tuple(back.get(cv.px[ty * 8 + y][tx * 8 + x], ".") for x in range(8)) for y in range(8))
                if any(c != "." for r in g for c in r):
                    t.add(min(g, tuple(r[::-1] for r in g), g[::-1], tuple(r[::-1] for r in g[::-1])))
        each[n] = len(t)
        out |= t
    return len(out), each


if __name__ == "__main__":
    from PIL import Image
    print("tiles", budget(), "clashes", sum(kit.clashes(f()) for f in ALL.values()))
    o = Image.new("RGB", (380, 290), (115, 197, 164))
    for f, p in zip(ALL.values(), [(8, 4), (8, 155), (130, 155), (225, 20)]):
        i = f().image()
        o.paste(i, p, i)
    o.resize((o.width * 3, o.height * 3), 0).save(sys.argv[1])
