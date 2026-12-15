"""V2 buildings: barn, tool shed and greenhouse as solids (tile_depth/depth.py, Stage). Plans first, heights second: the roof is
the full plan with its back slope, both hips and the front; the walls' corners are cut so their side faces show.
Same cells, doors and colours as V1 (farm.py). Light from the top left; darkest tone only right, bottom and under the eaves."""
from core import *  # noqa: F401,F403

chamfer, Stage = depth.chamfer, depth.Stage


def hipped(st, p, x0, x1, y0, y1, ze, rise, run, cols, edge, cap, cut=0, lap=None):
    """hipped roof over a plan. run: how far the ridge stops short of each end; cols: dict of 4-px rolls for the front,
    back, left and right slopes; cap: (light, main, dark) ridge tiles; lap: px between sheet joints on the front"""
    cx, cy, W, D = (x0 + x1 + 1) / 2, (y0 + y1 + 1) / 2, (x1 - x0 + 1) / 2, (y1 - y0 + 1) / 2

    def parts(x, y):
        X, Y = x + .5 - cx, y + .5 - cy
        return X, Y, abs(Y) / D, max(0, (abs(X) - (W - run)) / run)

    def height(x, y):
        X, Y, f, s = parts(x, y)
        return ze + rise * (1 - min(1, max(f, s)))

    def colour(x, y, z):
        X, Y, f, s = parts(x, y)
        d = (f - s) * min(D, run)
        if s > .02 and abs(d) < .8:
            return p[cap[0] if X < 0 else cap[2]]
        if f >= s:
            if Y < 0:
                return p[cols["back"][x % 4]]
            if lap and int(f * D) % lap == lap - 1:
                return p[cols["lap"][x % 4]]
            return p[cols["low" if f > .62 and "low" in cols else "front"][x % 4]]
        return p[cols["left" if X < 0 else "right"][(y // 2) % 4]]
    st.surface(chamfer(x0, x1, y0, y1, cut), height, colour, edge)
    for x in range(int(cx - W + run), int(cx + W - run)):                   # the ridge is a solid of its own
        y = int(cy)
        for k, c in enumerate((cap[0], cap[1])):
            st.dot(x, y + k, ze + rise + 1, p[c])
        st.dot(x, y + 1, ze + rise, p[cap[2]])


TIN = {"front": "sdde", "low": "ddee", "lap": "eeef", "back": "eded", "left": "sssd", "right": "eeef"}


def barn():
    p = P[12]
    a = Art(80, 80)
    st = Stage(a, 78)
    H = 36                                                                  # foreshortened: less wall than roof, as on vanilla houses

    def wall(x, z, f):
        if z == 0:
            return p["K"] if f != "r" else p["i"]
        if z > H - 7:
            return p["c"] if f != "r" else p["i"]                            # the eave's shadow
        if x in (9, 10) or x in (69, 70):
            return p["w"] if x in (9, 69) else p["s"]
        if f == "l":
            return p["b"] if x % 4 == 3 else p["a"]
        if f == "r":
            return p["c"]
        return p["c"] if x % 8 == 7 else p["a"] if x % 8 == 0 and z > 2 else p["b"]
    st.block(chamfer(3, 76, -32, 0, 6), 0, H, p["c"], wall)
    hipped(st, p, 0, 79, -35, 2, H - 1, 15, 15, TIN, [p["d"], p["f"]], "sde", cut=5, lap=8)

    # loft gable: its own ridge runs back into the main roof
    cx, top, fy = 39.5, 56, 3
    for y in range(-17, fy + 1):
        for x in range(27, 53):
            u = abs(x - cx)
            z = int(top - u)
            for k in (0, 1):
                left = x < cx
                c = ("s" if y % 4 < 2 else "d") if left else ("e" if y % 4 < 3 else "f")
                if u < 1:
                    c = "s"
                if y == fy:
                    c = "w" if left else "s"
                st.dot(x, y, z - k, p[c])
    for x in range(29, 51):
        u = abs(x - cx)
        for z in range(33, int(top - u) - 1):
            c = "c" if x % 8 == 7 or z > top - u - 4 or x == 50 else "a" if x == 29 else "b"
            st.dot(x, fy - 1, z, p[c])
    for x in range(34, 46):
        for z in range(34, 45):
            rim = x in (34, 45) or z in (34, 44)
            c = ("w" if x == 34 or z == 44 else "s") if rim else "i"
            if not rim and z < 40:                                          # hay, heaped
                h = 40 - abs(x - 39.5) * .6
                c = "i" if z > h else "L" if z > h - 2 and x < 42 else "M" if x < 42 else "D"
            st.dot(x, fy, z, p[c])
    for x in range(33, 47):
        st.dot(x, fy + 1, 34, p["w"]), st.dot(x, fy + 1, 33, p["f"])

    # doors: a frame standing proud of the wall, leaves set back in it
    for x in range(23, 57):
        for z in range(0, 29):
            e = min(x - 23, 56 - x, 28 - z)
            if e < 2:
                c = "w" if (x < 25 or z == 28) else "s"
            elif e == 2 and (z == 26 or x == 25):
                c = "i" if z == 26 else "c"                                  # frame's shadow on the leaf
            else:
                k = 0 if x < 40 else 1
                lx = x - (25, 40)[k]
                c = "a" if lx == 1 else "b"
                if lx in (14, 15) or x in (39, 40):
                    c = "c"
                elif z in (13, 14):
                    c = "w" if z == 14 else "s"
                elif z < 26:
                    h = (z - 1 if z < 13 else z - 15) * 12 / 11
                    w = lx - 1
                    if abs(w - h) < 1 or abs((12 - w) - h) < 1:
                        c = "w"
                    elif abs(w - h - 1) < .8 or abs((12 - w) - h - 1.2) < .8:
                        c = "c"
            if z == 0:
                c = "f"
            st.dot(x, 1, z, p[c])
    for x in range(22, 58):                                                  # hood over the doors
        st.dot(x, 3, 30, p["s"]), st.dot(x, 4, 30, p["d"]), st.dot(x, 4, 29, p["f"])
    for x0 in (13, 59):                                                      # windows with a sill
        for x in range(x0, x0 + 9):
            for z in range(11, 22):
                rim = x in (x0, x0 + 8) or z in (11, 21)
                c = ("w" if x == x0 or z == 21 else "s") if rim else "w" if x == x0 + 4 or z == 16 else "y" if z < 16 or x > x0 + 4 else "x"
                if not rim and z == 20:
                    c = "f"
                st.dot(x, 1, z, p[c])
        for x in range(x0 - 1, x0 + 10):
            st.dot(x, 2, 11, p["w"]), st.dot(x, 3, 11, p["s"]), st.dot(x, 3, 10, p["c"])
    return outline(a, 12)


def tool_shed():
    f, p = P[12], P[8]
    a = Art(48, 64)
    st = Stage(a, 62)
    H = 34                                                                  # the eave ends on an 8 px line: tin above, wood below

    def wall(x, z, s):
        if z == 0:
            return p["K"]
        if z > H - 8 + (s != "f") * 2:
            return p["K"]
        if s == "l":
            return p["M"] if x % 3 == 0 else p["L"]
        if s == "r":
            return p["K"] if x % 3 == 0 else p["D"]
        if x % 8 == 7:
            return p["K"] if z < 25 else p["K"]
        if x % 8 == 0:
            return p["L"]
        return p["D"] if hsh(x % 8, z % 8, 11) == 0 or x % 8 == 6 else p["M"]
    st.block(chamfer(2, 45, -18, 0, 5), 0, H, p["D"], wall)

    def slope(x, y):
        return H - 1 + (2 - y) * 6 / 24

    def tin(x, y, z):
        if x <= 1:
            return f["s"]
        if x >= 46:
            return f["f"]
        if y == -22:
            return f["e"]
        c = "sdde"[x % 4] if y < -8 else "ddee"[x % 4]
        if (y + 22) % 10 == 9:
            c = "eeef"[x % 4]
        if 28 <= x < 36 and -11 <= y < -2:                                  # one sheet has been replaced
            c = "ssdd"[x % 4] if y > -11 else "f"
        return f[c]
    st.surface(chamfer(0, 47, -22, 2), slope, tin, [p["K"]])
    # door: frame, two ledges and a brace, set into the wall; a stone step in front
    for x in range(16, 32):
        for z in range(1, 25):
            e = min(x - 16, 31 - x, 24 - z)
            if e < 1:
                c = "L" if x == 16 or z == 24 else "D"
            elif z == 23 or x == 17:
                c = "i"
            else:
                c = "K" if x % 4 == 1 else "D"
                if z in (19, 20, 5, 6):
                    c = "L" if z in (20, 6) else "M"
                elif z in (18, 4):
                    c = "K"
                elif 6 < z < 19 and abs((x - 18) - (z - 7) * .95) < 1:
                    c = "M"
                elif 6 < z < 19 and abs((x - 18) - (z - 7) * .95 - 1.5) < .8:
                    c = "K"
            st.dot(x, 0 if e else 1, z, p[c])
    for z in (11, 12):
        st.dot(28, 1, z, p["x" if z == 12 else "y"]), st.dot(29, 1, z, p["y"])
    for x in range(17, 31):
        st.dot(x, 1, 1, p["x"]), st.dot(x, 1, 0, p["y"])
    for x in range(7, 15):                                                  # window
        for z in range(12, 21):
            rim = x in (7, 14) or z in (12, 20)
            st.dot(x, 1, z, p[("L" if x == 7 or z == 20 else "D") if rim else "M" if x == 10 or z == 16 else "i" if z == 19 else "x" if x < 10 and z > 16 else "y"])
    for x in range(7, 16):
        st.dot(x, 2, 12, p["L"]), st.dot(x, 3, 12, p["M"]), st.dot(x, 3, 11, p["K"])
    for x, t in ((34, "d d e e e e e e .x. xwx xxy xxy .y."), (39, "eee e.f .e. .e. .e. .e. .e. .e. xxx x.x x.y y.y")):
        rows = t.split()
        for j, r in enumerate(rows):
            for i, ch in enumerate(r):
                if ch != ".":
                    st.dot(x + i + (1 if len(r) == 1 else 0), 1, 20 - j, p[ch])
            st.dot(x + 2 + (len(r) == 3), 1, 19 - j, p["K"]) if j < 8 else None
    outline(a, 12), outline(a, 8)                                           # tin, then wood: each in its own palette's deep tone
    return a


def greenhouse():
    p = P[9]
    a = Art(48, 64)
    st = Stage(a, 61)
    H = 26

    def leaf(u, v, n=8):
        """a round bush every 8 px, seen through the glass; u across, v up from the staging"""
        lx = u % 8
        if v < 0 or v > 9 or abs(lx - 3.5) > (4, 4, 4, 4, 3.6, 3.6, 2.6, 2.6, 1.6, .6)[int(v)]:
            return None
        if (lx, v) in ((2, 6), (5, 3)):
            return "e"
        return "x" if lx + (9 - v) < 7 else "y"

    def wall(x, z, f):
        if z < 5:
            if z == 0:
                return p["K"]
            return p[{"l": "L", "f": "M", "r": "D"}[f]] if z < 4 else p["L" if f != "r" else "M"]
        bar = x in (6, 41) or (x - 7) % 8 == 7 or z in (H - 1, 15)
        if f == "l":
            return p["w"] if bar or x == 1 else p["a"] if z > 14 else p["x"]
        if f == "r":
            return p["s"] if bar or x == 46 else p["b"] if z > 14 else p["y"]
        if bar:
            return p["w"] if (x - 7) % 8 == 7 or z == H - 1 else p["s"]
        if z > H - 5:
            return p["b"]
        g = leaf(x - 7, z - 5)
        return p[g] if g else p["a"]
    st.block(chamfer(1, 46, -26, 0, 5), 0, H, p["a"], wall)

    cx, cy, W, D, run, rise = 24, -12.5, 24, 14.5, 12, 13
    m = chamfer(0, 47, -27, 1, 5)

    def parts(x, y):
        return x + .5 - cx, y + .5 - cy, abs(y + .5 - cy) / D, max(0, (abs(x + .5 - cx) - (W - run)) / run)

    def height(x, y):
        _, _, f, s = parts(x, y)
        return H + rise * (1 - min(1, max(f, s)))

    def colour(x, y, z):
        X, Y, f, s = parts(x, y)
        d = (f - s) * run
        if s > .02 and abs(d) < .8:
            return p["w"] if X < 0 else p["s"]
        if f >= s:
            if Y < 0:
                return p["s"]
            if x % 8 == 7 or f * D > D - 1.5:
                return p["w"]
            if 7.2 < f * D < 8.2:
                return p["s"]
            if 1.5 < f * D < D - 2 and (x + int(Y * 1.5)) % 32 in (3, 4, 7):
                return p["w"]
            return p["a"]
        if abs(X) > W - 1.6:
            return p["w"] if X < 0 else p["s"]
        if (y + 27) % 9 in (8,):
            return p["w"] if X < 0 else p["a"]
        return p["a"] if X < 0 else p["b"]
    st.surface(m, height, colour, [p["s"], p["c"]])
    for x in range(12, 36):
        st.dot(x, -13, H + rise + 1, p["w"]), st.dot(x, -12, H + rise + 1, p["w"]), st.dot(x, -12, H + rise, p["s"])
    for x in range(16, 32):                                                 # porch door
        for z in range(0, 24):
            rim = x in (16, 17, 30, 31) or z > 21 or z in (0, 11)
            c = ("w" if x < 18 or z > 21 else "s") if rim else "c" if z == 21 or x == 18 else "b"
            if not rim and z < 21 and (x - z) % 11 in (2, 3) and x > 18:
                c = "a"
            st.dot(x, 1, z, p[c])
    for x in range(15, 33):
        st.dot(x, 2, 25, p["w"]), st.dot(x, 3, 25, p["w"]), st.dot(x, 3, 24, p["s"]), st.dot(x, 2, 22, p["c"]) if 17 < x < 30 else None
    st.dot(28, 2, 12, p["i"]), st.dot(28, 2, 13, p["i"])
    return outline(a, 9)
