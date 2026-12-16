"""Juran City's skyline. Each one: plan with cut corners, so a lit left face and a dark right face show; the whole roof seen from above behind
its parapet; large windows, few floors (as Rustboro and Lilycove do it); a plinth and a canopy at the foot. Floors are 16 px, so tiles repeat."""
import math

from kit import FONT, Canvas, Stage, chamfer, oval, text_width


def roof(st, mask, z, rim, floor, shade, lip):
    """a parapet round a sunken roof. rim/lip: wall top and its lit edge; shade falls inside along the top and left"""
    inner = {(x, y) for x, y in mask if all((x + i, y + j) in mask for i, j in ((3, 0), (-3, 0), (0, 3), (0, -3), (2, 2), (-2, 2), (2, -2), (-2, -2)))}

    def top(x, y):
        if (x, y) not in inner:
            return lip if (x, y - 1) not in mask or (x - 1, y) not in mask or (x, y + 1) not in mask else rim
        return shade if any((x - i, y - j) not in inner for i, j in ((0, 1), (0, 2), (0, 3))) else floor
    return top


def unit(st, x0, x1, y0, y1, z, h, top, lit, main, dark, vent=None):
    """plant on a roof: a box with its top and front"""
    m = chamfer(x0, x1, y0, y1, 1)
    st.block(m, z, z + h, lambda x, y: lit if (x, y - 1) not in m or (x - 1, y) not in m else top,
             lambda x, k, f: dark if k == z or x >= x1 - 1 else (vent if vent and (x - x0) % 3 == 1 and z + 1 < k < z + h - 1 else main))
    for x in range(x0 + 2, x1 + 3):                             # its shadow on the roof
        st.dot(x, y1 + 1, z, dark)
    return m


# ------------------------------------------------------------------ 1 and 2: glass towers
def curtain(x0, x1, base, top):
    """blue curtain wall between steel corners; base 0 has a lobby. Panes are 16 px, so every tower's walls are the same few tiles"""
    def wall(x, z, f):
        z -= base
        h = top - base
        if z >= h - 8:                                          # the parapet
            k = z - h + 8
            return {"l": "W", "f": "E", "r": "l"}[f] if k > 1 else {"l": "L", "f": "g", "r": "s"}[f]
        if not base and z < 16:
            if z < 3:
                return "s" if f != "r" else "n"
            if f == "f" and (x - 8) % 16 in (0, 1):
                return "E" if (x - 8) % 16 == 0 else "g"
            if z >= 14:
                return {"l": "W", "f": "L", "r": "g"}[f]
            return {"l": "k", "f": "K", "r": "n"}[f]
        k = z % 16
        if f == "l":
            return "W" if k < 4 else "C" if k > 5 else "c"
        if f == "r":
            return "g" if k < 4 else "K"
        if x < x0 + 16 or x > x1 - 16:
            return "L" if (x - 8) % 8 == 7 else "E"
        if k < 4:
            return "L" if k else "g"                            # the floor's edge, and its shade on the glass below
        u = (x - 8) % 16
        if u in (0, 15):
            return "l" if u == 15 else "E"
        if k == 15:
            return "K"
        return "C" if u + (15 - k) in (5, 6) else "c" if k > 8 else "k"
    return wall


def office(w=7, floors=7):
    """one block, a helipad and a fan unit on its roof"""
    D, Z = 48, 16 + floors * 16 + 8
    cv = Canvas(w, math.ceil((D + Z) / 16), "glass")
    g = cv.h - D
    st = Stage(cv, g)
    m = chamfer(0, cv.w - 1, 0, D - 1, 8)
    st.block(m, 0, Z, roof(st, m, Z, "E", "l", "s", "W"), curtain(0, cv.w - 1, 0, Z))
    cx = cv.w // 2
    for x, y in oval(34, 22):                                   # helipad, painted
        X, Y = (x - 16.5) / 17, (y - 10.5) / 11
        d = X * X + Y * Y
        st.dot(cx - 17 + x, 12 + y, Z, "W" if .68 < d <= .96 else "g" if d <= .68 else "l")
    for i in range(6):
        for dx in (-5, -4, 3, 4):
            st.dot(cx + dx, 20 + i, Z, "W")
    for dx in range(-3, 3):
        st.dot(cx + dx, 23, Z, "W")
    unit(st, cv.w - 24, cv.w - 13, 7, 14, Z, 6, "E", "W", "L", "s", "g")
    canopy(st, cx, D - 1, "E", "W", "g", "K", "c")
    cv.drop(0, cv.w - 1, cv.h - 32, cv.h - 1)
    return cv.edge()


def stepped(w=7, low=4, high=3):
    """two blocks of the same glass, the upper set back on a terrace, with a fan unit and a mast"""
    D, z1 = 48, 16 + low * 16 + 8
    z2 = z1 + high * 16 + 8
    cv = Canvas(w, math.ceil((D + z2 + 8) / 16), "glass")
    g = cv.h - D
    st = Stage(cv, g)
    m1 = chamfer(0, cv.w - 1, 0, D - 1, 8)
    m2 = chamfer(16, cv.w - 17, 0, D - 17, 8)
    st.block(m1, 0, z1, roof(st, m1, z1, "E", "l", "s", "W"), curtain(0, cv.w - 1, 0, z1))
    st.block(m2, z1, z2, roof(st, m2, z2, "E", "l", "s", "W"), curtain(16, cv.w - 17, z1, z2))
    unit(st, cv.w - 40, cv.w - 29, 7, 14, z2, 6, "E", "W", "L", "s", "g")
    for z in range(z2, z2 + 26):
        st.dot(39, 16, z, "E" if z < z2 + 18 else "W"), st.dot(40, 16, z, "s")
        if z < z2 + 8:
            st.dot(38, 16, z, "W"), st.dot(41, 16, z, "n")
    canopy(st, cv.w // 2, D - 1, "E", "W", "g", "K", "c")
    cv.drop(0, cv.w - 1, cv.h - 32, cv.h - 1)
    return cv.edge()


def canopy(st, cx, yf, top, lit, dark, frame, glass, wide=15):
    """an entrance: one-cell glass doors at full height, under a thin canopy three cells wide"""
    for x in range(cx - 8, cx + 8):
        for z in range(0, 16):
            st.dot(x, yf + 1, z, frame if x in (cx - 8, cx + 7, cx - 1, cx) or z > 14 else ("W" if (x - cx) % 8 + (14 - z) in (5, 6) else glass))
    for y in range(yf + 1, yf + 6):
        for x in range(cx - wide, cx + wide):
            if abs(x - cx + .5) > wide - 1 and y > yf + 4:
                continue
            st.dot(x, y, 22, lit if y == yf + 1 or x == cx - wide else top)
            if y == yf + 5:
                for z in (19, 20, 21):
                    st.dot(x, y, z, dark if z == 19 else top)


# ------------------------------------------------------------------ 3: round tower
def round_tower(w=5, floors=7):
    """a drum of bands, with a garden roof"""
    D, Z = 48, 16 + floors * 16 + 8
    cv = Canvas(w, math.ceil((D + Z) / 16), "glass")
    g = cv.h - D
    st = Stage(cv, g)
    m = {(x + 1, y) for x, y in oval(cv.w - 2, D)}
    inner = {(x + 6, y + 4) for x, y in oval(cv.w - 12, D - 8)}

    def wall(x, z, f):
        v = (x - 1) / (cv.w - 3)
        s = 0 if v < .22 else 1 if v < .62 else 2 if v < .86 else 3
        if z < 3:
            return "ssnn"[s]
        if z < 16:
            return "kKKn"[s] if z < 13 else "WELl"[s]
        k = (z - 16) % 16
        if z >= 16 + floors * 16 or k < 7:
            return "WELl"[s] if k else "lggs"[s]
        if (x - cv.w // 2) % 12 in (0,) and .1 < v < .9:
            return "Lllg"[s]
        return "CckK"[s] if k < 15 else "kKKn"[s]

    def top(x, y):
        if (x, y) not in inner:
            return "W" if x + y < cv.w // 2 + 10 else "E"
        if any((x - i, y - j) not in inner for i, j in ((0, 2), (2, 0), (0, 1), (1, 0))):
            return "T"
        return "t"
    st.block(m, 0, Z, top, wall)
    cx = cv.w // 2
    for x, y in oval(26, 14):                                    # a pool on the roof
        e = any((x + i, y + j) not in oval(26, 14) for i, j in ((1, 0), (-1, 0), (0, 1), (0, -1)))
        st.dot(cx - 13 + x, 18 + y, Z, "W" if e else "c" if y > 3 else "k")
    for x, y in ((-5, 24), (-4, 24), (3, 27), (4, 27)):
        st.dot(cx + x, y, Z, "C")
    canopy(st, cx, D - 1, "E", "W", "g", "n", "c", 13)
    cv.drop(0, cv.w - 1, cv.h - 32, cv.h - 1)
    return cv.edge()


# ------------------------------------------------------------------ 4: the slab block of flats
def slab_block(w=9, floors=5, num="64"):
    """a long block: a coloured lift core with its number, open corridors with washing out on poles, shops' void deck below"""
    D, Z = 40, 16 + floors * 16 + 8
    cv = Canvas(w, math.ceil((D + Z) / 16), "flats")
    g = cv.h - D
    st = Stage(cv, g)
    x0, x1 = 0, cv.w - 1
    m = chamfer(x0, x1, 0, D - 1, 8)
    cx = cv.w // 2

    def wall(x, z, f):
        core = abs(x - cx + .5) < 16
        if z < 3:
            return "U" if f == "r" else "u"
        if z < 16:                                              # the open ground floor on its pillars
            if f != "f":
                return "e" if f == "l" else "f"
            u = (x - 8) % 16
            if z > 13:
                return "F"
            return "E" if u in (0, 1) else "F" if u == 2 else "u" if z > 4 else "F"
        if z >= 16 + floors * 16:
            k = z - 16 - floors * 16
            return {"l": "W", "f": "e", "r": "f"}[f] if k > 1 else "F"
        k = (z - 16) % 16
        if f == "l":
            return "W" if k > 5 else "o"
        if f == "r":
            return "f" if k > 5 else "R"
        if core:
            if abs(x - cx + .5) > 14:
                return "o" if x < cx else "R"
            if abs(x - cx + .5) < 3 and 4 < k < 14 and z < floors * 16:   # the stair's narrow window
                return "u" if k in (5, 13) or abs(x - cx + .5) > 2 else "c"
            return "O"
        u = (x - 8) % 16
        if k < 6:                                               # the corridor's parapet, one colour a block
            return "F" if k == 0 else "o" if k < 5 else "W"
        if x < x0 + 8 or x > x1 - 8:
            return "e" if k < 15 else "E"
        if k == 15:
            return "F"                                          # the slab above throws its shade
        if 3 <= u <= 12:
            if u in (3, 12) or k == 14:
                return "U" if u == 3 or k == 14 else "F"
            if u in (7, 8):
                return "W" if u == 7 else "F"
            return "k" if k > 10 or u > 8 else "c"
        return "E"
    st.block(m, 0, Z, roof(st, m, Z, "e", "g", "u", "W"), wall)
    m2 = chamfer(cx - 16, cx + 15, 10, D - 14, 4)                # lift house
    st.block(m2, Z, Z + 12, lambda x, y: "W" if (x, y - 1) not in m2 or (x - 1, y) not in m2 else "e",
             lambda x, z, f: "u" if z == Z else {"l": "o", "f": "O", "r": "R"}[f])
    for i, tx in enumerate((17, cv.w - 31)):                    # water tanks
        mt = {(tx + x, 10 + y) for x, y in oval(14, 9)}
        st.block(mt, Z, Z + 7, lambda x, y: "W" if x + y < tx + 16 else "e", lambda x, z, f, tx=tx: "u" if z == Z else "E" if x < tx + 9 else "F")
    if num:                                                     # painted on the core under the roof, twice the size
        top = g + D - 1 - (Z - 11)
        x = cx - text_width(num)
        for ch in num:
            rows = FONT[ch].split()
            for j, r in enumerate(rows):
                for i, v in enumerate(r):
                    if v == "#":
                        cv.rect(x + 2 * i, top + 2 * j, x + 2 * i + 1, top + 2 * j + 1, "W")
            x += 2 * len(rows[0]) + 2
    st.near.clear()
    for px, n in ((24, 1), (cv.w - 40, 3)):                  # washing hung out on a pole
        row = g + D - 1 - (16 + n * 16 + 7)
        cv.draw(px, row, "uuuuuuuuuuuuuuuu .WWWW.tttt.RRRR. .WWWW.tttt.RRRR. .WWWW.tttt.RRRR. .WWWW.TTTT.uuuu. .FFFF......RRRR.")
    cv.drop(0, cv.w - 1, cv.h - 32, cv.h - 1)
    return cv.edge()


# ------------------------------------------------------------------ 5: the point block of flats
def point_block(w=5, floors=7):
    """a tall square block: balconies in the middle bay, sea-green panels either side"""
    D, Z = 40, 16 + floors * 16 + 8
    cv = Canvas(w, math.ceil((D + Z) / 16), "flats")
    g = cv.h - D
    st = Stage(cv, g)
    x0, x1 = 0, cv.w - 1
    m = chamfer(x0, x1, 0, D - 1, 8)
    cx = cv.w // 2

    def wall(x, z, f):
        if z < 3:
            return "U" if f == "r" else "u"
        if z >= 16 + floors * 16:
            k = z - 16 - floors * 16
            return {"l": "W", "f": "e", "r": "f"}[f] if k > 1 else "F"
        if z < 16:
            return {"l": "e", "f": "E", "r": "f"}[f] if z < 14 else {"l": "t", "f": "T", "r": "u"}[f]
        k = (z - 16) % 16
        if f == "l":
            return "W" if k > 2 else "t"
        if f == "r":
            return "f" if k > 2 else "u"
        a = abs(x - cx + .5)
        if a < 14:                                              # the balcony bay
            if k < 7:
                return "u" if k == 0 else "W" if k == 6 else "t" if int(a) % 4 else "T"
            if a > 12:
                return "E" if x < cx else "F"
            if k > 13:
                return "U"
            return "W" if 0 < a < 1 else "k" if k > 11 or x > cx + 6 else "c"
        if a > 16 and k in (0, 1, 2):
            return "t" if k else "T"
        if 17 < a < 28:
            u = a - 17
            if 4 < k < 14:
                return "u" if k in (5, 13) or u < 1 or u > 9 else "k" if k > 10 else "c"
        return "e"
    st.block(m, 0, Z, roof(st, m, Z, "e", "g", "u", "W"), wall)
    unit(st, 16, 31, 9, 18, Z, 9, "e", "W", "E", "u")
    mt = {(49 + x, 10 + y) for x, y in oval(14, 9)}
    st.block(mt, Z, Z + 7, lambda x, y: "W" if x + y < 65 else "e", lambda x, z, f: "u" if z == Z else "E" if x < 58 else "F")
    for x in range(cx - 8, cx + 8):                             # a red door one cell wide, with a canopy
        for z in range(0, 16):
            st.dot(x, D, z, "u" if x in (cx - 8, cx + 7) or z > 13 else "U" if x in (cx - 1,) else "c" if 6 < z < 12 and 2 < abs(x - cx + .5) < 6 else "R")
    for y in range(D, D + 5):
        for x in range(cx - 13, cx + 13):
            st.dot(x, y, 21, "o" if y == D else "O")
            if y == D + 4:
                st.dot(x, y, 20, "R"), st.dot(x, y, 19, "u")
    cv.drop(0, cv.w - 1, cv.h - 32, cv.h - 1)
    return cv.edge()


ALL = {"office": office, "stepped": stepped, "round": round_tower, "slab": slab_block, "point": point_block}
