"""Tractor and hay wagon as overworld sprites: 64 x 64 frames, each with a palette of its own (15 colours), so they cost no
tiles in the tileset. Built as solids; one set of measurements gives every direction. West is east mirrored.
usage: .venv/bin/python dev_scripts/pinestamp_tileset/vehicles.py   -> out/tractor.png, out/wagon.png (indexed) and .pal"""
from core import *  # noqa: F401,F403

chamfer, Stage = depth.chamfer, depth.Stage
TRACTOR = dict(r=(255, 156, 115), R=(230, 82, 65), d=(189, 41, 57), D=(131, 24, 49), x=(82, 16, 41),       # red
               t=(90, 90, 115), T=(57, 57, 82), k=(33, 33, 49),                                              # rubber, shadow
               s=(197, 205, 222), S=(123, 131, 156),                                                         # steel
               g=(180, 230, 255), G=(115, 180, 230), b=(74, 115, 172),                                       # glass
               y=(255, 222, 106), Y=(213, 148, 57))                                                          # hubs, lamps
WAGON = dict(h=(255, 238, 164), H=(230, 197, 106), n=(189, 139, 65), N=(131, 90, 57),                       # hay
             w=(205, 156, 115), m=(172, 115, 82), v=(131, 82, 65), V=(90, 57, 57),                           # wood
             r=(230, 82, 65), d=(189, 41, 57), D=(131, 24, 49),                                              # red frame
             t=(90, 90, 115), k=(41, 41, 57), y=(255, 222, 106), Y=(213, 148, 57))


def wheel_side(st, p, cx, y, r, wide, hub):
    """a wheel seen from its side: tread on top where it goes back, then its face. y: plan row of its near face"""
    for yy in range(y - wide, y + 1):
        for x in range(int(cx - r - 1), int(cx + r + 2)):
            for z in range(0, int(2 * r) + 1):
                X, Z = x + .5 - cx, z + .5 - r
                q = (X * X + Z * Z) ** .5
                if q > r:
                    continue
                if yy < y:
                    c = "T" if (x + yy * 2) % 4 < 2 else "k"
                elif q > r - 1.2:
                    c = "k" if X - Z > -r * .6 else "t"
                elif q > hub + .6:
                    import math
                    a_ = math.atan2(Z, X) * r / 2.4
                    c = "t" if q > hub + 2 and int(a_ + 40) % 2 and X - Z < r * .9 else "T"
                elif q > hub - .5:
                    c = "k"
                else:
                    c = "y" if X - Z < -hub * .35 else "Y"
                    if q < hub * .30:
                        c = "k"
                    elif q < hub * .5:
                        c = "Y"
                st.dot(x, yy, z, p.get(c, p["k"]))


def wheel_end(st, p, x0, x1, yc, r, squash=.6):
    """the same wheel rolling towards us: a band of tread, lugs across it"""
    for x in range(x0, x1 + 1):
        for z in range(0, int(2 * r) + 1):
            Z = z + .5 - r
            h = max(0, r * r - Z * Z) ** .5 * squash
            y = int(round(yc + h))
            for yy in range(int(yc - h), y + 1):
                e = min(x - x0, x1 - x)
                c = "k" if e == 0 or z < 1 else ("t" if (z + (x - x0 > (x1 - x0) // 2)) % 3 == 0 else "T") if Z > -r * .5 else ("T" if z % 3 == 0 else "k")
                if x == x0 and Z > 0:
                    c = "t"
                st.dot(x, yy, z, p.get(c, p["k"]))


def box(st, m, z0, z1, p, top, l, f, r, lip=None, foot=None):
    """a painted block: top, left bevel, front, right bevel; lip under its top edge, foot along the bottom"""
    def side(x, z, s):
        if foot and z == z0:
            return p[foot]
        if lip and z == z1 - 1:
            return p[lip if s != "r" else f]
        return p[{"l": l, "f": f, "r": r}[s]]
    st.block(m, z0, z1, (lambda x, y: p[top]) if isinstance(top, str) else top, side)


def tractor_side():
    p = TRACTOR
    a = Art(64, 64)
    st = Stage(a, 58)
    wheel_side(st, p, 45, -13, 6, 3, 2.6), wheel_side(st, p, 19, -15, 10.5, 3, 5)
    box(st, chamfer(16, 48, -12, -4, 2), 7, 11, p, "t", "T", "T", "k", foot="k")                              # chassis
    # bonnet: rounded nose, panel line, grille slots
    def hood(x, y):
        return p["r"] if y < -9 and x < 50 else p["R"] if x < 51 else p["d"]

    def flank(x, z, s):
        if s == "r":
            return p["x" if z < 12 else "D"]
        if z == 21:
            return p["r"]
        if z == 11:
            return p["x"]
        if z == 19 and x < 50:
            return p["y"]
        if x in (36, 39, 42, 45) and 13 <= z <= 16:
            return p["x"]
        if x in (37, 40, 43, 46) and 13 <= z <= 16:
            return p["D"]
        return p["d"] if z < 18 else p["R"]
    st.block(chamfer(30, 53, -13, -3, 3), 11, 22, hood, flank)
    for z in (17, 18):
        st.dot(51, -3, z, p["y"]), st.dot(52, -4, z, p["Y"])                                                  # lamp
    # cab
    def cab(x, z, s):
        if z < 20:
            return p["d" if s != "r" else "D"]
        post = x in (12, 13, 21, 29, 30) or z == 20
        if post:
            return p["R" if x < 14 else "d" if s != "r" else "D"]
        if s == "r":
            return p["b"]
        return p["g"] if (x + z) % 13 in (0, 1, 2, 4) else p["G"] if z < 33 else p["b"]
    st.block(chamfer(11, 31, -13, -3, 2), 10, 36, p["d"], cab)
    for z in range(21, 26):
        for x in (16, 17, 18):
            st.dot(x, -2, z, p["T"])                                                                            # seat
    for x, z in ((25, 25), (26, 26), (27, 27), (25, 24), (26, 21), (26, 22), (26, 23)):
        st.dot(x, -2, z, p["k"])
    roof = chamfer(8, 34, -14, 0, 3)

    def lid(x, y):
        if (x - 1, y) not in roof or (x, y - 1) not in roof:
            return p["r"]
        return p["R"] if (x + 1, y) in roof else p["d"]
    st.block(roof, 35, 39, lid, lambda x, z, s: p["r" if z == 38 and s != "r" else "x" if z == 35 else "D" if s == "r" else "d"])
    for x in range(13, 30):                                                                                    # pressed rib
        st.dot(x, -5, 39, p["d"]), st.dot(x, -6, 39, p["r"])
    for z in range(21, 37):                                                                                    # exhaust
        for i, c in enumerate("sSt"):
            st.dot(44 + i, -10, z, p[c if z < 35 else "k"])
    wheel_side(st, p, 19, 1, 11.5, 5, 6)
    for x in range(6, 32):                                                                                     # mudguard
        for yy in range(-6, 3):
            X = x + .5 - 19
            h = max(0, 13.2 ** 2 - X * X) ** .5 + 11.5
            if h < 15.5:
                continue
            for z in range(int(h) - (1 if yy < 2 else 2), int(h) + 1):
                st.dot(x, yy, z, p["r" if X < 2 and yy < 2 else "R" if X < 8 and yy < 2 else "d" if X < 8 else "D"])
    wheel_side(st, p, 45, 0, 7, 4, 3.2)
    return a


def tractor_front(back=False):
    p = TRACTOR
    a = Art(64, 64)
    st = Stage(a, 58)
    f = not back
    if f:
        for x0, x1 in ((14, 21), (42, 49)):
            wheel_end(st, p, x0, x1, -18, 11.5)
        box(st, chamfer(22, 41, -27, -13, 2), 8, 20, p, "d", "d", "d", "D")
        glass = lambda x, z, s: p["R" if x < 24 else "D" if x > 39 else "d" if z == 20 or z > 33 else "g" if (x + z) % 13 in (0, 1, 2, 4) else "G"]
        st.block(chamfer(22, 41, -27, -14, 1), 20, 34, p["d"], glass)
        for x in range(28, 36):
            st.dot(x, -13, 23 if 29 < x < 34 else 22, p["k"])
        roof = chamfer(19, 44, -26, -12, 3)
        st.block(roof, 33, 36, lambda x, y: p["r" if (x - 1, y) not in roof or (x, y - 1) not in roof else "R" if (x + 1, y) in roof else "d"],
                 lambda x, z, s: p["r" if z == 35 and s != "r" else "x" if z == 33 else "D" if s == "r" else "d"])
        for x0, x1 in ((13, 22), (41, 50)):                                                                    # mudguards
            for yy in range(-26, -10):
                z = 23 - max(0, yy + 17)
                fall = yy > -17
                for x in range(x0, x1 + 1):
                    c = p["r" if x == x0 or yy == -26 or yy == -17 else "D" if x == x1 else "d" if fall else "R"]
                    st.dot(x, yy, z, c), st.dot(x, yy, z - 1, c if yy < -11 else p["x"])
        def nose(x, z, s):
            if s != "f":
                return p["R" if s == "l" else "D"]
            if z == 21:
                return p["r"]
            if 28 <= x <= 35 and 11 <= z <= 18:
                return p["k" if z % 2 else "S"] if x not in (28, 35) else p["s" if x == 28 else "S"]
            if x in (26, 27, 36, 37) and z in (15, 16, 17):
                return p["y" if x in (26, 36) and z > 15 else "Y"]
            return p["x"] if z == 8 else p["d"]
        st.block(chamfer(23, 40, -14, 0, 3), 8, 22, lambda x, y: p["r"] if x < 27 or y < -12 else p["R"] if x < 38 else p["d"], nose)
        for y in range(-11, -1):
            st.dot(31, y, 22, p["d"]), st.dot(32, y, 22, p["r"])
        box(st, chamfer(21, 42, -5, -1, 0), 5, 8, p, "t", "T", "T", "k")
        for z in range(22, 32):
            for i, c in enumerate("sSt"):
                st.dot(37 + i, -7, z, p[c if z < 30 else "k"])
        wheel_end(st, p, 17, 22, -2, 6.5), wheel_end(st, p, 41, 46, -2, 6.5)
    else:
        box(st, chamfer(23, 40, -30, -14, 3), 8, 22, p, "R", "d", "d", "D")
        box(st, chamfer(22, 41, -16, -1, 2), 6, 20, p, "d", "d", "d", "D", foot="x")
        glass = lambda x, z, s: p["R" if x < 24 else "D" if x > 39 else "d" if z == 20 or z > 33 else "g" if (x + z) % 13 in (0, 1, 2, 4) else "G"]
        st.block(chamfer(22, 41, -12, -2, 1), 20, 34, p["d"], glass)
        for x in range(28, 36):
            for z in range(21, 28):
                if z < 27 or 28 < x < 35:
                    st.dot(x, -1, z, p["T" if x < 34 else "k"])
        roof = chamfer(19, 44, -13, 1, 3)
        st.block(roof, 33, 36, lambda x, y: p["r" if (x - 1, y) not in roof or (x, y - 1) not in roof else "R" if (x + 1, y) in roof else "d"],
                 lambda x, z, s: p["r" if z == 35 and s != "r" else "x" if z == 33 else "D" if s == "r" else "d"])
        for x0, x1 in ((14, 21), (42, 49)):
            wheel_end(st, p, x0, x1, -5, 11.5)
        for x0, x1 in ((13, 22), (41, 50)):
            for yy in range(-14, 3):
                z = 24 - max(0, yy + 5)
                fall = yy > -5
                for x in range(x0, x1 + 1):
                    c = p["r" if x == x0 or yy == -14 or yy == -5 else "D" if x == x1 else "d" if fall else "R"]
                    st.dot(x, yy, z, c), st.dot(x, yy, z - 1, c if yy < 2 else p["x"])
            for x in (x0 + 4, x0 + 5):
                st.dot(x, 3, 16, p["Y"]), st.dot(x, 3, 17, p["y"])
        box(st, chamfer(26, 37, -2, 1, 0), 6, 9, p, "S", "S", "t", "k")                                        # drawbar
        box(st, chamfer(30, 33, 0, 4, 0), 4, 6, p, "s", "S", "S", "t")
    return a


def wbale(st, x0, x1, y0, y1, z, h=8, along="x"):
    p = WAGON
    strings = ((x0 + 3, x1 - 3) if along == "x" else (y0 + 2, y1 - 2))

    def top(x, y):
        if (x if along == "x" else y) in strings:
            return p["n"]
        return p["H"] if hsh(x - x0, y - y0, 5) == 0 or x == x1 else p["h"]

    def side(x, zz, s):
        t = zz - z
        if t == 0 or (s == "r" and t < 2):
            return p["N"]
        if s == "r":
            return p["n"]
        if along == "x" and x in strings:
            return p["N" if t < h - 1 else "n"]
        if t == h - 1:
            return p["h"]
        return p["n"] if hsh(x - x0, t, 4) == 0 or x == x1 else p["H"]
    st.block(chamfer(x0, x1, y0, y1, 1), z, z + h, top, side)


def wagon_side(loaded=True):
    p = WAGON
    a = Art(64, 64)
    st = Stage(a, 58)
    for cx in (15, 44):
        wheel_side(st, p, cx, -14, 5, 2, 2)
    bed = chamfer(5, 54, -18, 0, 0)

    def deck(x, y):
        return p["V"] if (y + 18) % 4 == 3 else p["w"] if (y + 18) % 4 == 0 else p["m"]
    st.block(bed, 9, 12, deck, lambda x, z, s: p["r" if z == 11 else "d" if z == 10 else "D"])
    for x in range(54, 62):                                                                                    # drawbar, towards the tractor
        st.dot(x, -8, 9, p["t"]), st.dot(x, -8, 8, p["k"])
    for x0 in (5, 53):                                                                                         # end boards
        for yy in range(-18, 1):
            for z in range(12, 20):
                for i in (0, 1):
                    c = "w" if z == 19 else "m" if yy == 0 and z % 3 else "v"
                    st.dot(x0 + i, yy, z, p[c if i == 0 or z == 19 else "V"])
    if loaded:
        for yy in (-10, -1):
            for x0 in (8, 23, 38):
                wbale(st, x0, x0 + 13, yy - 7, yy, 12)
        for x0 in (15, 30):
            wbale(st, x0, x0 + 13, -12, -4, 20)
    for cx in (15, 44):
        wheel_side(st, p, cx, 1, 5.5, 3, 2.4)
    return a


def wagon_end(loaded=True):
    """from behind (and, close enough, from in front): the long bed is foreshortened"""
    p = WAGON
    a = Art(64, 64)
    st = Stage(a, 58)
    wheel_end(st, p, 19, 22, -20, 5.5), wheel_end(st, p, 41, 44, -20, 5.5)
    bed = chamfer(20, 43, -26, 0, 0)
    st.block(bed, 9, 12, lambda x, y: p["V"] if x % 4 == 3 else p["w"] if x % 4 == 0 else p["m"], lambda x, z, s: p["r" if z == 11 else "d" if z == 10 else "D"])
    if loaded:
        for yy in (-18, -10, -3):
            for x0 in (21, 32):
                wbale(st, x0, x0 + 10, yy - 6, yy, 12)
        for yy in (-14, -6):
            wbale(st, 26, 37, yy - 6, yy, 20)
    for y0 in (-26, 0):
        for x in range(20, 44):
            for z in range(12, 18):
                st.dot(x, y0, z, p["w" if z == 17 or x == 20 else "V" if z in (14, 12) or x == 43 else "m"])
            st.dot(x, y0 - 1, 17, p["w"])
    wheel_end(st, p, 18, 22, -4, 6), wheel_end(st, p, 41, 45, -4, 6)
    for x in (30, 31, 32, 33):
        st.dot(x, 1, 8, p["t"]), st.dot(x, 1, 7, p["k"])
    return a


TRACTOR_FRAMES = [("south", tractor_front), ("north", lambda: tractor_front(True)), ("east", tractor_side)]
WAGON_FRAMES = [("loaded, side", wagon_side), ("loaded, end", wagon_end), ("empty, side", lambda: wagon_side(False)), ("empty, end", lambda: wagon_end(False))]


def save():
    """indexed strips, slot 0 transparent, ready for graphics/object_events; plus JASC palettes"""
    from PIL import Image
    d = os.path.join(HERE, "out"); os.makedirs(d, exist_ok=True)
    for n, frames, pal_ in (("tractor", TRACTOR_FRAMES, TRACTOR), ("wagon", WAGON_FRAMES, WAGON)):
        cols = [(115, 197, 164)] + list(pal_.values())
        assert len(cols) == 16 and len(set(cols)) == 16
        im = Image.new("P", (64 * len(frames), 64)); im.putpalette([v for c in cols for v in c])
        for k, (_, f) in enumerate(frames):
            a = f()
            foot = 61 - max(y for y in range(64) if any(a.px[y]))            # wheels on the cell's bottom edge, as people stand
            for y in range(64):
                for x in range(64):
                    if a.px[y][x]:
                        im.putpixel((64 * k + x, y + foot), cols.index(a.px[y][x]))
        im.save(os.path.join(d, n + ".png"))
        open(os.path.join(d, n + ".pal"), "w").write("JASC-PAL\n0100\n16\n" + "\n".join("%d %d %d" % c for c in cols) + "\n")


if __name__ == "__main__":
    save()
