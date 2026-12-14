"""Round 5: every shrine rebuilt as solids (tile_depth/depth.py, Stage). Plans first, heights second: the plinth's whole top,
the hall set back on it behind its columns, the roof as a full hipped plan with its back slope, ridge, sides and front, bevelled
corners climbing at 45 degrees. Colours are the same as round 4's (temples.C), from existing palettes."""
import os
from PIL import Image
import temples as T
from props import Art, depth

chamfer, oval, slab, Stage = depth.chamfer, depth.oval, depth.slab, depth.Stage
G1, G2, G3, G4, G5, G6, NAVY, WHITE = T.G1, T.G2, T.G3, T.G4, T.G5, T.G6, T.NAVY, T.WHITE


def is_forest(c):
    return c["void"] == T.FOREST["void"]


def at(mask, x, y):
    return {(x + i, y + j) for i, j in mask}


# =================================================================== roofs
HORN = ((-4, -3, 0), (-3, -3, 0), (-3, -4, 1), (-2, -3, 1), (-2, -2, 0), (-1, -2, 0), (-1, -3, 2), (0, -1, 0), (0, -2, 2), (0, 0, 0), (1, 0, 1), (1, 1, 0), (1, 2, 0),
        (1, -1, 2), (2, 2, 2), (2, 3, 0), (1, 4, 0), (2, 4, 1), (1, 3, 1))


def hip(st, c, cx, cy, W, D, r, ze, H, lift=3, p=1.35, cut=3, roll=4, horns=(-1, 1)):
    """hipped roof over a (2W x 2D) plan. r: half length of the ridge; ze: eave height; H: rise to the ridge; corners swept up by
    lift. Tile rolls run down whichever slope they are on"""
    hi, m, dk = c["roll"]; b, bs, ink = c["base"]; cap = c["cap"]

    def parts(x, y):
        X, Y = x + .5 - cx, y + .5 - cy
        return X, Y, abs(Y) / D, max(0, (abs(X) - r) / (W - r))

    def height(x, y):
        X, Y, f, s = parts(x, y)
        return ze + H * (1 - min(1, max(f, s))) ** p + lift * (min(1, abs(X) / W) ** 5) * (min(1, abs(Y) / D) ** 2) * (1 if Y > 0 else .4)

    def colour(x, y, z):
        X, Y, f, s = parts(x, y)
        d = (f - s) * min(D, W - r)
        if s > .02 and abs(d) < 1.3:                         # the ridge running down each corner
            return (cap[0] if X < 0 else cap[1]) if d * (1 if Y > 0 else -1) < .5 else cap[2]
        if f > s:
            i = int(x - cx) % roll if X >= 0 else (x - cx) % roll
            if Y < 0:                                         # back slope, tilted away from us
                return m if i < roll // 2 else bs
            if f * D < 1.8:
                return dk if i < roll // 2 else bs
            return (hi, m, b, bs)[i] if roll == 4 else (hi, m, bs)[i]
        i = int(y - cy) % 4
        if X < 0:
            return (hi, hi, b, bs)[i]
        return (m, dk, bs, ink)[i]

    def edge(x, n):
        i = (x - cx) % roll
        return (((hi, m, ink, bs) if roll == 4 else (hi, m, ink))[i], (m if i < 2 else ink), ink)[n - 1] if n < 4 else None
    st.surface(chamfer(cx - W, cx + W - 1, cy - D, cy + D - 1, cut), height, colour, edge)
    y = cy + D; z = int(ze + lift)
    for s in horns:                                         # the corner ridge runs on past the eave and curls up
        for dx, dz, t in HORN:
            st.dot(cx + W - 1 + dx if s > 0 else cx - W - dx, y, z + dz, (cap[0], cap[1], cap[3])[t])


def ridge(st, c, cx, cy, n, z, h, sweep, tip=4, wide=3):
    """the solid ridge along the top: its upper face (wide px deep), then the porcelain band facing us; ends sweep up to a point"""
    cap, band = c["cap"], c["band"]
    for x in range(cx - n - tip, cx + n + tip):
        X = x + .5 - cx; u = abs(X) / n; out = abs(X) > n
        zt = z + h + int(round(sweep * min(1.5, u) ** 2.4))
        w = wide if not out else 1
        for k in range(w):
            st.dot(x, cy - k, zt, cap[0] if k or X < 0 else cap[0])
        for k in range(1, 3 if out else h + 1):
            q = cap[1] if k == 1 else band[0] if k < h - 1 else cap[2] if k == h - 1 else cap[3]
            if out:
                q = cap[1] if k == 1 else cap[3]
            elif h > 5 and 1 < k < h - 1:
                i = int(abs(X)) % 8
                q = {(2, 3): band[1], (3, 2): band[1], (3, 3): band[2], (4, 3): band[1], (3, 4): band[1], (7, 3): band[2]}.get((i, k), q)
            if X > n - 1.5 and not out:
                q = cap[2]
            st.dot(x, cy, zt - k, q)


def dragons(st, c, cx, y, z, spread, text=None):
    t = text or T.DRAGON
    m, n, n2, o, g = c["beast"]
    k = dict(m=m, n=n, o=o, g=g, w=WHITE if not is_forest(c) else m, x=c["cap"][3])
    h = len(t.split())
    flip = "\n".join(r.ljust(13, ".")[::-1] for r in t.split())
    st.flat(cx - spread - 6, y, z + h - 2, t, k), st.flat(cx + spread - 7, y, z + h - 2, flip, k)
    st.flat(cx - 4, y, z + 5, T.PEARL, k)


# =================================================================== plinth, hall, columns
def plinth(st, c, W=40, back=-46, h=7, cut=8, cx=40, step=8, joints=True):
    """platform with bevelled corners: top in full, coping, face in two courses; steps cut into the front"""
    q = c["stone"]
    m = chamfer(cx - W, cx + W - 1, back, 0, cut)
    inner = {(x, y) for x, y in m if all((x + i, y + j) in m for i in (-2, 0, 2) for j in (-2, 0, 2))}
    steps = chamfer(cx - step, cx + step - 1, -h - 1, 0)

    def top(x, y):
        if (x, y) not in inner:
            return q[0]
        if (x + 1, y) not in inner or (x, y + 1) not in inner:
            return q[2]
        return q[2] if joints and (y % 8 == 0 or (x + (y // 8) * 8) % 16 == 0) else q[1]

    def side(x, z, f):
        t = h - z
        if z == 0:
            return q[5]
        if t == 1:
            return q[1] if f == "l" else q[2] if f == "f" else q[3]
        if t == 2:
            return q[3] if f != "r" else q[4]
        if f == 'f' and (z == 3 and h > 5 or (x + (4 if z > 3 else 0)) % 16 == 0):
            return q[3] if f != "r" else q[4]
        return q[1] if f == "l" else q[2] if f == "f" else q[3]
    st.block(m - steps if step else m, 0, h, top, side)
    if step:
        n = (h + 1) // 2
        for i in range(n):                                  # each step: 2 px of tread, 2 px of riser
            y0, z = -2 * i, 2 * i + 1
            for x in range(cx - step, cx + step):
                rim = x in (cx - step, cx + step - 1)
                for k in (0, 1):
                    st.dot(x, y0 - k, z + 1, q[0] if k == 0 else q[1])
                st.dot(x, y0, z, q[3]), st.dot(x, y0, z - 1, q[4] if i else q[5])
        for s in (0, 1):                                    # cheek walls
            for x in (cx - step - 2, cx - step - 1) if not s else (cx + step, cx + step + 1):
                for y in range(-h - 1, 1):
                    st.dot(x, y, h, q[0] if x % 2 == 0 else q[1 if not s else 2])
                for z in range(0, h):
                    st.dot(x, 0, z, q[1] if x % 2 == 0 and z else q[3] if z else q[5])


def hall(st, c, y, z0, h, W=35, back=-22, cut=7, cx=40, door=14, red=12, window=True):
    """the hall's walls: front y, bevelled ends; red middle bay with the doorway, round lattice windows outside it"""
    w, r, gd, d, vo = c["wall"], c["red"], c["gold"], c["door"], c["void"]
    m = chamfer(cx - W, cx + W - 1, back, y, cut)

    def side(x, z, f):
        k, X = z - z0, x + .5 - cx
        if f == "f" and abs(X) < 8 and k < door:
            return doorway(X, k)
        if f == "f" and abs(X) < red and k > 1:
            if abs(X) > 8 and abs(X) < 10.5 and k < door - 1:
                return vo if k % 4 == 1 and 9 < abs(X) < 10 else gd[0] if X < 0 else gd[1]
            return r[1] if k < door + 1 else r[2]
        if k < 3:
            return (w[0], w[1], w[2])[2 - k] if f == "f" else (w[1], w[2], w[2])[2 - k]
        if k > door + 1:
            return w[2]
        return w[0] if f == "l" or f == "f" and k < door - 1 else w[1]

    def doorway(X, k):
        if X < -5 or X > 5:                                 # leaves folded back
            return d[1] if X < 0 and int(abs(X)) == 5 else d[2]
        if k < 2:
            return w[1] if k == 0 else vo
        a = abs(X)
        if a < 4 and k < 7:                                 # altar: its top, then the red front
            return gd[0] if k == 6 else gd[1] if k == 5 else d[2] if k > 2 else r[1]
        if k < 11 and a in (.5, 2.5):
            return gd[0] if k > 8 else gd[1]
        return vo
    st.block(m, z0, z0 + h, w[2], side)
    if window:
        for s in (-1, 1):
            mk = oval(8, 8); e = depth.ring(mk)
            for i, j in mk:
                x = cx - 27 + i if s < 0 else cx + 19 + i
                on = i in (3, 4) and j in (2, 5) or j in (3, 4) and i in (2, 5) or (i, j) in ((3, 3), (4, 4))
                st.dot(x, y, z0 + 13 - j, (c["col"][1] if i + j < 8 else c["col"][2]) if (i, j) in e else w[0] if on else vo)


def column(st, c, x, y, z0, z1):
    """round: 4 px wide on an 6 x 3 footing stone, shaded by the eave at the top"""
    q, s = c["col"], c["stone"]
    st.block(at(slab(6, 4, 1), x - 1, y - 2), z0, z0 + 1, s[0] if not is_forest(c) else q[0], s[3] if not is_forest(c) else q[2])
    for i in range(4):
        for z in range(z0 + 1, z1):
            col = (q[1], q[0], q[1], q[2])[i]
            if z > z1 - 4:
                col = q[2] if i else q[1]
            st.dot(x + i, y + (1 if i in (1, 2) else 0), z, col)


def fittings(st, c, y, z, cx=40, lanterns=36, span=32, board=True):
    """what hangs under the eave, in front of the wall: brackets, name board, cloth, red lanterns"""
    gd, r, vo = c["gold"], c["red"], c["void"]
    for x in range(cx - span, cx + span):
        i = (x - cx) % 8
        for j, t in enumerate(("gggggh..", ".ghh....", "..h.....")):
            if t[i] != ".":
                st.dot(x, y, z - j, gd["gh".index(t[i])])
    if board:
        for x in range(cx - 7, cx + 7):
            for j in range(6):
                e = x in (cx - 7, cx + 6) or j in (0, 5)
                st.dot(x, y + 2, z - 1 - j, gd[0 if x < cx else 1] if e else vo if (x + j) % 3 else gd[1])
    k = dict(g=gd[0], R=r[0], r=r[1], d=c["door"][2], h=gd[0], x=r[2])
    for s in ((-1, 1) if lanterns else ()):
        st.flat(cx + s * lanterns - 3, y + 3, z + 1, T.LANTERN[1], k)


# =================================================================== the buildings
def outline(a, c, below):
    """silhouette, for the rows above `below`: one step darker along the top and left, ink on the right"""
    cap, (hi, m, dk), ink = c["cap"], c["roll"], c["base"][2]
    solid = {(x, y) for y in range(a.h) for x in range(a.w) if a.px[y][x]}
    light = {cap[0]: cap[2], cap[1]: cap[2], c["band"][0]: cap[2]}
    for x, y in solid:
        if y >= below or a.px[y][x] in c["beast"] and a.px[y][x] not in light and a.px[y][x] not in (hi, m):
            continue
        r, l, u, d = ((x + i, y + j) not in solid for i, j in ((1, 0), (-1, 0), (0, -1), (0, 1)))
        k = a.px[y][x]
        if k in light and r and u and not d:
            continue
        if r or d:
            a.px[y][x] = light.get(k, ink)
        elif (l or u) and k not in light:
            a.px[y][x] = dk
    return a


def temple(kind, style="gate"):
    c = dict(T.C[kind])
    if kind == "forest":
        c["roll"] = ((65, 180, 131), (24, 164, 106), (57, 139, 49))
    if kind == "falls":                                     # joints one step darker, so wall and stone keep apart when recoloured
        c["stone"] = [G1, G2, G3, G5, G5, G6]
    H_ = {"gate": 96, "hall": 80, "double": 96, "tower": 112}[style]
    a = Art(80, H_); st = Stage(a, H_ - 1)
    plinth(st, c)
    wall, porch, z0 = -11, -5, 7
    ze = 34 if style == "hall" else 37
    hall(st, c, wall, z0, ze - 7)
    for x in (8, 22, 54, 68):
        column(st, c, x, porch, z0, ze - 2)
    fittings(st, c, porch - 3, ze - 9, board=style != "hall")
    if style == "gate":                                     # wings lower than the middle, all on one plan
        for s in (-1, 1):
            hip(st, c, 40 + s * 23, -20, 15, 16, 9, ze - 1, 7, 5, horns=(s,))
            ridge(st, c, 40 + s * 24, -20, 12, ze + 5, 5, 3, 3, 2)
        hip(st, c, 40, -20, 26, 18, 18, ze + 2, 12, 5)
        ridge(st, c, 40, -20, 19, ze + 13, 7, 4, 6)
        dragons(st, c, 40, -21, ze + 22, 13, T.DRAGON2)
    elif style == "hall":
        hip(st, c, 40, -20, 38, 18, 24, ze, 12, 5)
        ridge(st, c, 40, -20, 26, ze + 11, 6, 5, 6)
        gable(st, c, 40, -2, ze)
    elif style == "double":
        hip(st, c, 40, -21, 38, 19, 26, ze, 9, 5)
        storey(st, c, 23, -32, -13, ze + 4, ze + 17)
        hip(st, c, 40, -22, 29, 13, 18, ze + 19, 8, 5)
        ridge(st, c, 40, -22, 20, ze + 26, 5, 3, 5)
    elif style == "tower":
        hip(st, c, 40, -20, 38, 18, 24, ze, 12, 5)
        ridge(st, c, 40, -20, 26, ze + 11, 6, 4, 6)
        drum(st, c, 40, -33, ze + 10)
    outline(a, c, H_ - 46)
    if kind == "forest":                                    # roof and plinth have different palettes: where a tile also shows
        for ty in range(0, H_, 8):                          # grass it can only use one, so the plinth's few pixels there go
            for tx in (0, 72):
                cells = [(x, y) for y in range(ty, ty + 8) for x in range(tx, tx + 8)]
                cols = [a.px[y][x] for x, y in cells]
                if None in cols and c["roll"][1] in cols:
                    for x, y in cells:
                        if a.px[y][x] in c["stone"]:
                            a.px[y][x] = None
    return a


def storey(st, c, W, back, y, z0, z1):
    """the low upper floor between two roofs: posts, dark lattice, a porcelain sill round its foot"""
    up, cap, band = c["upper"], c["cap"], c["band"]

    def side(x, z, f):
        X = abs(x + .5 - 40)
        if f != "f":
            return up[1] if f == "l" else up[2]
        if int(X) % 11 in (9, 10) or X < 1:
            return up[0] if x % 2 else up[1]
        return up[3] if (z + x) % 3 else up[2]
    st.block(chamfer(40 - W, 39 + W, back, y, 5), z0, z1, up[3], side)
    st.block(chamfer(40 - W - 2, 41 + W, back, y + 2, 6), z0 - 4, z0 + 2, cap[0],
             lambda x, z, f: cap[1] if z == z0 + 1 else (band[1] if x % 6 < 2 else band[0]) if z == z0 else cap[2 if f != "r" else 3])


def gable(st, c, cx, y, ze, w=14, h=11):
    """a small gable breaking through the front eave, with the flame crest: its two slopes are seen from above"""
    hi, m, dk = c["roll"]; cap, wl = c["cap"], c["wall"]
    for x in range(cx - w, cx + w):
        X = abs(x + .5 - cx); z = ze + int(round(h * (1 - X / w) ** .85))
        for k in range(0, 8):                               # slopes run back into the roof
            st.dot(x, y - k, z, (cap[0] if x < cx else cap[1]) if k < 2 else (m if k % 4 < 2 else c["base"][1]) if x < cx else (dk if k % 4 < 2 else c["base"][2]))
        st.dot(x, y, z - 1, cap[3])
        for q in range(ze - 3, z - 1):
            st.dot(x, y, q, wl[2] if q < ze - 1 else wl[1] if q == z - 2 else wl[0])
    st.flat(cx - 3, y + 1, ze + 7, "...o..\n..oo..\n.ogo.o\n.oggoo\noogwgo\n.ogwo.", dict(o=c["gold"][1], g=c["gold"][0], w=WHITE))


def octagon(cx, cy, rx, ry):
    """eight-sided plan, squashed the way the camera sees it"""
    return {(x, y) for x in range(cx - rx, cx + rx) for y in range(cy - ry, cy + ry)
            if abs(x + .5 - cx) / rx + abs(y + .5 - cy) / ry <= 1.42}


def spire(st, c, cx, cy, rx, ry, ze, H, lift=2, p=1.5, cols=None):
    """eight-sided pointed roof: front, two bevels and two sides show, each its own tone; ribs down the corners"""
    hi, m, dk = c["roll"]; b, bs, ink = c["base"]; cap = c["cap"]

    def k(x, y):
        X, Y = abs(x + .5 - cx) / rx, abs(y + .5 - cy) / ry
        return X, Y, max(X, Y, (X + Y) / 1.42)

    def height(x, y):
        X, Y, q = k(x, y)
        rib = max(0, 1 - 4 * abs(max(X, Y) - (X + Y) / 1.42))
        return ze + H * (1 - min(1, q)) ** p + lift * rib * min(1, q) ** 4 * (1 if y >= cy else 0)

    def colour(x, y, z):
        X, Y, q = k(x, y); s = x < cx
        front, diag = Y >= X and Y >= (X + Y) / 1.42, (X + Y) / 1.42 > max(X, Y)
        if q > .16 and abs(max(X, Y) - (X + Y) / 1.42) * max(rx, 8) < .55:
            return cap[0] if s else cap[1]
        i = (x - cx) % 4
        if y < cy:
            return m if i < 2 else bs
        if front:
            return (hi, m, b, bs)[i]
        if s:
            return hi if (i < 2 if diag else y % 3 < 2) else b
        return dk if (i < 2 if diag else y % 3 < 2) else ink if not diag else bs
    st.surface(octagon(cx, cy, rx, ry), height, colour, lambda x, n: ((m if (x - cx) % 4 < 2 else ink), ink)[n - 1] if n < 3 else None)


def drum(st, c, cx, cy, z):
    """the eight-sided tower behind the hall: drum, balcony, drum, pointed roof, gourd"""
    up = c["upper"]

    def wall(x, zz, f):
        X = abs(x + .5 - cx)
        if X > 12 or 5 < X < 7:
            return up[0] if x < cx else up[1]
        return up[3] if f != "l" else up[2]
    st.block(octagon(cx, cy, 14, 9), z, z + 15, up[2], wall)
    st.block(octagon(cx, cy, 18, 12), z + 4, z + 10, up[2], lambda x, zz, f: (up[0] if f != "r" else up[1]) if zz in (z + 9, z + 4) or (x - cx) % 8 in (0, 7) else up[3] if (x - cx) % 8 in (2, 5) else up[1 if f == "l" else 2])
    spire(st, c, cx, cy, 20, 11, z + 14, 12, 4, 1.9)
    r = c["red"] if c["void"] != NAVY or c["roll"][0] == T.PEACH else (G1, G3, G4)
    for i, (rad, hh) in enumerate(((3, 1), (1, 1), (2, 3), (1, 2))):
        zz = z + 25 + (0, 1, 2, 5)[i]
        for x in range(cx - rad, cx + rad):
            t = (x - cx + rad) / (2 * rad)
            for q in range(hh):
                st.dot(x, cy + 2, zz + q, r[0] if t < .45 else r[1] if t < .8 else r[2])


# =================================================================== small pieces: turned and stacked solids
def turned(st, cx, cy, prof, z0, cols, paint=None, squash=.62, flatten=1.0):
    """a solid of revolution, one slice per pixel of height: prof = radius at each height. Every slice is a whole oval, so the
    tops and shoulders are seen from above. Light from the top left. paint(x, y, z, colour index) may return a colour"""
    n = len(prof)
    for k, r in enumerate(prof):
        up = prof[k + 1] if k + 1 < n else 0
        nz = max(0, min(1, (r - up) / 1.6))
        for x in range(int(cx - r - 1), int(cx + r + 2)):
            for y in range(int(cy - r - 1), int(cy + r + 2)):
                X, Y = (x + .5 - cx) / r, (y + .5 - cy) / (r * squash)
                if X * X + Y * Y > 1:
                    continue
                v = .5 + .48 * X + .10 * Y - .42 * nz + (.16 if k < 2 else 0)
                if k + 1 == n:
                    v = .18 + .3 * X + .12 * Y
                i = max(0, min(len(cols) - 1, int(v * flatten * len(cols))))
                st.dot(x, y, z0 + k, (paint and paint(x, y, z0 + k, i)) or cols[i])


CREAM = [(230, 230, 205), (222, 222, 180), (189, 189, 156), (164, 156, 131), (131, 131, 90)]
SLATE = [(172, 197, 230), (156, 164, 189), (131, 131, 139), (131, 90, 90), (98, 65, 82)]
BASALT = [G3, G4, G5, G6, NAVY]
SMALL = {
    "falls": dict(s=CREAM, ink=(65, 74, 106), void=(41, 49, 90), rope=((230, 230, 205), (164, 156, 131), (131, 131, 90)), paper=((189, 230, 222), (98, 172, 180)), glow=((189, 230, 222), (115, 189, 246)),
                  roll=((148, 213, 197), (98, 172, 180), (98, 148, 123)), base=((148, 213, 197), (98, 172, 180), (65, 74, 106)), cap=((189, 230, 222), (148, 213, 197), (98, 148, 123), (65, 74, 106)), ash=(164, 156, 131), tip=(222, 222, 180)),
    "forest": dict(s=SLATE, ink=(98, 65, 82), void=(98, 65, 82), rope=((246, 230, 172), (189, 148, 139), (156, 115, 115)), paper=((246, 230, 172), (222, 180, 164)), glow=((246, 230, 172), (222, 180, 164)),
                   roll=((180, 255, 131), (131, 197, 98), (57, 139, 49)), base=((131, 197, 98), (57, 139, 49), (57, 82, 0)), cap=((246, 230, 172), (131, 197, 98), (57, 139, 49), (57, 82, 0)), ash=(189, 148, 139), tip=(246, 230, 172)),
    "volcano": dict(s=BASALT, ink=NAVY, void=NAVY, rope=(T.GOLD, T.PEACH, T.RED), paper=(WHITE, G2), glow=(T.GOLD, T.PEACH)),
}


def foot(st, q, y0=-9, h=3, x0=0, x1=15, cut=3):
    """the flat stone a small piece stands on"""
    s = q["s"]; m = chamfer(x0, x1, y0, 0, cut); e = depth.ring(m)
    st.block(m, 0, h, lambda x, y: (s[0] if x + y < (x0 + x1) // 2 + y0 // 2 else s[1]) if (x, y) in e else s[1], lambda x, z, f: q["ink"] if z == 0 else s[1] if f == "l" else s[2] if f == "f" else s[3])


def rope(st, q, cx, cy, r, z, squash=.62, drop=4):
    """a straw rope round a stone: a full ring, so its front sags below its back; folded papers hang from it"""
    for x in range(int(cx - r), int(cx + r)):
        X = (x + .5 - cx) / r
        y = cy + r * squash * max(0, 1 - X * X) ** .5
        for k in range(3):
            st.dot(x, int(y) + 1, z - k, q["rope"][0 if (x + k) % 3 == 0 and k < 2 else 1 if k < 2 else 2])
    for x0 in (cx - 5, cx - 1, cx + 3):                     # folded papers: two leaves, the lower one stepped across
        y = int(cy + r * squash * max(0, 1 - ((x0 + 1 - cx) / r) ** 2) ** .5) + 1
        for i, k, n in ((0, 0, 0), (1, 0, 0), (0, 1, 0), (1, 1, 1), (1, 2, 0), (2, 2, 0), (1, 3, 0), (2, 3, 1))[:2 * drop]:
            st.dot(int(x0) + i, y, z - 3 - k, q["paper"][n])


def stone(kind):
    """roped stone, 16 x 32"""
    q = SMALL[kind]; a = Art(16, 32); st = Stage(a, 31)
    foot(st, q, -10, 3)
    prof = [6.4, 6.8, 7, 7, 7, 6.9, 6.8, 6.6, 6.4, 6.2, 6, 5.7, 5.4, 5, 4.5, 3.8, 2.8]
    moss = None
    if kind == "forest":
        moss = lambda x, y, z, i: ((180, 255, 131), (131, 197, 98))[(x + y) % 5 == 0 or x > 6] if z > 15 and x + y * 2 < -3 + (x * 7 % 3) else None  # noqa: E731
    turned(st, 8, -5.5, prof, 3, q["s"], moss)
    rope(st, q, 8, -5.5, 7, 13)
    return a


def spire8(st, q, cx, cy, rx, ry, ze, H, lift=2):
    """a little stone roof on a square plan: three plain faces, lit ribs down the corners, the front corners turned up"""
    hi, m, dk = q["roll"]; cap, ink = q["cap"], q["base"][2]

    def k(x, y):
        return abs(x + .5 - cx) / rx, abs(y + .5 - cy) / ry

    def height(x, y):
        X, Y = k(x, y)
        return ze + H * (1 - min(1, max(X, Y))) ** 1.7 + (lift * (X * Y) ** 2 if y >= cy else 0)

    def colour(x, y, z):
        X, Y = k(x, y); s = x < cx
        if abs(X - Y) * rx < .75 and max(X, Y) > .2 and y >= cy:
            return cap[0] if s else cap[1]
        if y < cy and Y > X:
            return m if s else dk
        return (hi if s else dk) if X > Y else m
    m_ = {(x, y) for x, y in chamfer(cx - rx, cx + rx - 1, cy - ry, cy + ry - 1, 1) if y >= cy or min(x - cx + rx, cx + rx - 1 - x) >= (cy - y) * 1.5}
    st.surface(m_, height, colour, lambda x, n: cap[1] if n == 1 and x < cx else m if n == 1 else ink if n == 2 else None)


def lantern(kind):
    """stone lantern, 16 x 32: foot, shaft, table, light box, eight-sided roof, ball"""
    q = SMALL[kind]; a = Art(16, 32); st = Stage(a, 31); s = q["s"]
    foot(st, q, -9, 2, 1, 14)
    turned(st, 8, -4.5, [5, 4, 3.2, 2.8, 2.8, 3.2, 4.4], 2, s)
    st.block(octagon(8, -5, 7, 4), 9, 11, lambda x, y: s[0] if x < 8 else s[1], lambda x, z, f: s[1] if f == "l" else s[2] if f == "f" else s[3])
    st.block(octagon(8, -5, 6, 3), 11, 20, s[2], lambda x, z, f: (q["void"] if x in (5, 10) or z in (11, 17) else q["glow"][0] if x in (6, 8) and z > 12 else q["glow"][1]) if 4 < x < 11 and z < 18 else s[0] if x < 5 else s[3])
    spire8(st, q, 8, -4, 8, 4, 20, 6)
    turned(st, 8, -4, [1.6, 1.2], 25, [q["tip"], s[1], s[3]])
    return a


def burner(kind):
    """incense burner, 16 x 32: tripod bowl you look down into, two little roofs on posts"""
    q = SMALL[kind]; a = Art(16, 32); st = Stage(a, 31); s = q["s"]
    for x, y in ((2, -3), (12, -3), (7, -1)):
        for z in range(7):
            st.dot(x, y, z, s[1] if z else q["ink"]), st.dot(x + 1, y, z, s[3] if z else q["ink"])
    inside = lambda x, y, z, i: None if z < 10 else (q["ash"] if ((x + .5 - 8) / 5.8) ** 2 + ((y + .5 + 5) / 3.6) ** 2 < 1 else s[0] if x < 9 else s[1])  # noqa: E731
    turned(st, 8, -5, [5, 6.2, 6.9, 7, 6.8, 6.6, 7.6, 7.8], 3, s, inside)
    for x in (5, 8, 10):                                    # joss sticks
        for z in range(10, 15):
            st.dot(x, -3 - x % 2, z, q["rope"][0] if z < 14 else q["tip"])
    for x in (3, 12):
        for z in range(10, 19):
            st.dot(x, -5, z, s[1] if x < 8 else s[3])
    spire8(st, q, 8, -6, 8, 3, 18, 4)
    for x in range(5, 11):
        for z in range(19, 23):
            st.dot(x, -5, z, s[1] if x in (5, 7) else s[3] if x == 10 else q["void"])
    spire8(st, q, 8, -6, 6, 3, 21, 4)
    turned(st, 8, -6, [1], 25, [q["tip"], s[3]])
    return a


def fang():
    """cracked rock, 16 x 32: a leaning spire, lit left face, shaded right, lava in the cracks"""
    q = SMALL["volcano"]; a = Art(16, 32); st = Stage(a, 31); s = q["s"]
    prof = [7.6, 7.4, 7.2, 7, 6.8, 6.6, 6.4, 6.2, 6, 5.8, 5.5, 5.2, 5, 4.7, 4.4, 4, 3.6, 3.2, 2.9, 2.5, 2.1, 1.7, 1.2, .8]
    n = len(prof)
    for k, r in enumerate(prof):
        cx = 8 + (1.2 if k > 14 else 0) * (k - 14) / 10
        for x in range(0, 16):
            for y in range(-12, 1):
                X, Y = (x + .5 - cx) / r, (y + .5 + 5) / (r * .62)
                if abs(X) + abs(Y) > 1.32 or max(abs(X), abs(Y)) > 1:
                    continue
                up = k + 1 < n and (abs(X) + abs(Y)) * r > 1.2 * prof[k + 1]
                i = 0 if X < -.45 else 1 if X < .05 + (k % 5 == 0) * .15 else 2 if X < .5 else 3
                if up and i < 3 and k % 6 == 3:
                    i = max(0, i - 1)
                st.dot(x, y, k, s[4] if k == 0 and Y > 0 else s[i])
    cracks = ((6, 18), (7, 17), (7, 16), (8, 15), (8, 14), (9, 13), (4, 5), (5, 4), (5, 3), (6, 2), (10, 6), (9, 5), (9, 4), (10, 3), (11, 2), (8, 6), (7, 1), (10, 1))
    for n_, (x, z) in enumerate(cracks):
        st.dot(x, 0, z + 1, T.GOLD if n_ % 3 == 0 else T.PEACH), st.dot(x + 1, 0, z + 1, T.RED)
    rope(st, q, 8, -5, 6.8, 13, drop=3)
    return a


def wide():
    """volcano, 32 x 32: a little open shrine on a bevelled plinth"""
    c = T.LAVA; a = Art(32, 32); st = Stage(a, 31); r = c["red"]; gd = c["gold"]
    plinth(st, c, 16, -16, 4, 4, 16, 0, joints=False)
    st.block(chamfer(5, 26, -14, -6, 2), 4, 15, G6, lambda x, z, f: r[0] if x in (9, 22) else r[1] if x in (8, 23) else NAVY if 10 <= x <= 21 else G5 if f != "r" else G6)
    st.block(chamfer(13, 18, -6, -4), 4, 6, gd[0], lambda x, z, f: T.CORAL if z == 5 else T.RED)
    st.flat(14, -4, 11, ".gg.\ngwwg\ngwwg\n.gg.", dict(g=gd[0], w=WHITE))
    for x in (3, 27):
        for z in range(4, 15):
            st.dot(x, -3, z, r[0]), st.dot(x + 1, -3, z, r[1] if z > 4 else NAVY)
    hip(st, c, 16, -8, 14, 7, 8, 15, 5, 2, cut=2)
    ridge(st, c, 16, -8, 9, 19, 3, 3, 4, 2)
    return outline(a, c, 18)


# =================================================================== lantern and burner, drawn by hand in the same view
# 1-5 stone light to dark, 6 ink; r s t u roof light to dark, U its ink; x dark inside, g G h lamplight, o ash, P joss stick
LANTERN3 = """
.......12.......
......1235......
......6456......
......rsst......
.....rrsstu.....
....rrssstuu....
r..rrsssssttu..u
Urrrssssssttuuuu
.Urssssssssttuu.
.UrsssssssssttU.
..UUssssssssUU..
...6UUUUUUUU6...
...26xxxxxx65...
...26gGxxgG65...
...26GhxxGh65...
...26GhxxGh65...
...126xxxx645...
..112266663345..
.11222222223345.
.61222222223456.
..664444445566..
....66666666....
.....623456.....
.....612356.....
.....612356.....
....61223456....
...1122334455...
.11222222233455.
1122222222233456
6122222222334456
.66444444455566.
...6666666666..."""
BURNER3 = """
.......rt.......
......rsst......
.r...rsssttu..u.
.Ur.rrsssstt.uU.
..rrsssssstttu..
..UUssssssttUU..
....UUUUUUUU....
....46xxxx65....
....4xgGGgx5....
r..rrsUUUUtuu..u
Urrrssssssttttuu
.rrssssssssttuu.
.UUsssssssssttU.
...UUUUUUUUUU...
...26xxxxxx65...
...26xPxPxx65...
...26xPxPxP65...
.1126xPxPxP6455.
1126ooPoPoPo6455
11226oooooo63455
6112266666633456
.66122222334566.
..612222233456..
.61222222334456.
.61222222334456.
.65444444455556.
..612222233456..
..661222334566..
.12666666666645.
.126..624..6456.
.236..635..6456.
.666..666..666.."""
INKED = {
    "falls": dict(zip("123456", [(230, 230, 205), (222, 222, 180), (189, 189, 156), (164, 156, 131), (131, 131, 90), (65, 74, 106)]),
                  r=(189, 230, 222), s=(148, 213, 197), t=(98, 172, 180), u=(98, 148, 123), U=(65, 74, 106), x=(41, 49, 90),
                  g=(230, 230, 205), G=(115, 189, 246), h=(98, 172, 238), o=(131, 131, 90), P=(230, 230, 205)),
    "forest": dict(zip("123456", [(172, 197, 230), (156, 164, 189), (131, 131, 139), (131, 131, 139), (131, 90, 90), (98, 65, 82)]),
                   r=(180, 255, 131), s=(131, 197, 98), t=(57, 139, 49), u=(57, 82, 0), U=(98, 65, 82), x=(98, 65, 82),
                   g=(172, 197, 230), G=(246, 230, 172), h=(222, 180, 164), o=(131, 90, 90), P=(172, 197, 230))}
# every waterfall colour above has one forest colour, so both share their tiles and differ only in palette


def inked(text, kind):
    a = Art(16, 32)
    rows = text.split()
    assert len(rows) == 32 and all(len(r) == 16 for r in rows), [(i, len(r)) for i, r in enumerate(rows) if len(r) != 16]
    for y, r in enumerate(rows):
        for x, ch in enumerate(r):
            if ch != ".":
                a.put(x, y, INKED[kind][ch])
    return a


# =================================================================== desert: three terraces
def desert():
    """80 x 80. Each terrace is a smaller copy of the plan below it, pulled up; stairs cut into both; a chamber with a sunk roof"""
    a = Art(80, 80); st = Stage(a, 79)
    s0, s1, s2, s3, s4, s5 = (238, 230, 164), (222, 205, 131), (213, 180, 106), (205, 156, 82), G5, G6
    B1, B2 = (115, 189, 246), (98, 172, 238)

    def terrace(x0, x1, y0, y1, z0, z1, cut, band, notch):
        m = chamfer(x0, x1, y0, y1, cut); e = depth.ring(m)

        def top(x, y):
            if (x, y) in e:
                return s3 if y < y1 - cut or x < x0 + cut or x > x1 - cut else s2
            if (x + 1, y) in e or (x, y - 1) in e:
                return s2
            return s1 if y % 8 == 0 or (x + (y // 8 % 2) * 8) % 16 == 0 else s0

        def side(x, z, f):
            t = z1 - 1 - z
            if z == z0:
                return s5
            if t == 0:
                return s0 if f != "r" else s1
            if t in band:
                return (B1 if x % 4 < 2 else B2) if f != "r" else B2 if x % 4 < 2 else s4
            if t == max(band) + 1 and f == "f":
                return s3
            k = (z - z0) // 3
            if f == "f" and ((z - z0) % 3 == 0 or (x + k * 4) % 8 == 0):
                return s3
            return s1 if f == "l" else s2 if f == "f" else s3
        st.block(m - notch, z0, z1, top, side)

    def stairs(y, z0, z1, w):
        n = (z1 - z0 + 1) // 2
        for i in range(n):
            z = z0 + 2 * i
            for x in range(40 - w, 40 + w):
                st.dot(x, y - 2 * i + 1, z + 2, s0), st.dot(x, y - 2 * i, z + 2, s1), st.dot(x, y - 2 * i + 1, z + 1, s3), st.dot(x, y - 2 * i + 1, z, s3 if i else s5)
        for x0 in (40 - w - 3, 40 + w):                     # cheek walls, level with the terrace
            for x in range(x0, x0 + 3):
                for yy in range(y - 2 * n, y + 2):
                    st.dot(x, yy, z1 + 1, s0 if x < x0 + 2 else s2)
                for z in range(z0, z1 + 1):
                    st.dot(x, y + 1, z, s5 if z == z0 else s1 if x < x0 + 2 else s3)
    terrace(0, 79, -58, -2, 0, 10, 8, (1, 2), chamfer(32, 47, -11, 0))
    terrace(11, 68, -52, -15, 10, 20, 6, (1, 2), chamfer(32, 47, -24, 0))
    stairs(-2, 0, 10, 8), stairs(-15, 10, 20, 8)
    # chamber
    m = chamfer(23, 56, -46, -25, 5); e = depth.ring(m); e2 = depth.ring(m - e); e3 = depth.ring(m - e - e2)

    def roof(x, y):
        if (x, y) in e:
            return s3 if x < 40 or y < -30 else s2
        if (x, y) in e2 or (x, y) in e3:
            return s0
        g = m - e - e2 - e3
        return s3 if (x, y - 1) not in g or (x - 1, y) not in g else s2 if (x, y - 3) not in g else s1

    def wall(x, z, f):
        X = abs(x + .5 - 40); t = 35 - z
        if X < 6 and z < 32:
            return s5 if X < 5 and z < 31 else s3 if x < 40 else s4
        if X < 8 and z < 34 and f == "f" and t > 4:
            return s0 if x < 40 else s1
        if z == 20:
            return s4
        if t == 0:
            return s0 if f != "r" else s1
        if t in (1, 2):
            return B1 if (x % 4 < 2) == (f != "r") else B2
        if t == 3:
            return s3 if f != "r" else s4
        if f == "f" and (z % 3 == 0 or (x + z // 3 * 4) % 8 == 0):
            return s3
        return s1 if f == "l" else s2 if f == "f" else s3
    st.block(m, 20, 36, roof, wall)
    st.flat(37, -24, 36, ".bwwb.\nbwwwwb\n.bwwb.\n..bb..", dict(b=B2, w=WHITE))
    for x in (15, 61):                                      # obelisks on the first terrace's corners
        for k, r in enumerate((2, 2, 2, 2, 1.5, 1.5, 1.5, 1.5, 1, 1)):
            for i in range(int(-r + .5), int(r + .5)):
                st.dot(x + 2 + i, -18, 20 + k, (B1 if i < 0 else B2) if k in (5, 6) else s0 if i < 0 else s3)
        for i in range(-3, 3):
            st.dot(x + 2 + i, -17, 20, s4)
    return a


def spirit_house(kind):
    """32 x 32, 24 px of it drawn: a little raised shrine, gable end towards us. The ridge runs away from the camera, so both roof
    slopes are seen whole; pale gable boards with horns crossed at the peak; double doors; steps. Below the roof the right half
    mirrors the left, to share tiles; the slopes do not, because the left one is lit"""
    k = INKED[kind]; a = Art(32, 32)

    def both(d, y, l, r=None):                              # d: pixels out from the middle
        a.put(15 - d, y, k[l]), a.put(16 + d, y, k[r or l])
    front = lambda d: 12 + (d * 4 + 2) // 5  # noqa: E731
    # body: floor, posts, wall, doors
    for d in range(0, 9):
        for y in range(front(d), 27):
            c = "2" if d == 7 else "3" if d == 8 else "5"
            if d < 6 and y >= 17:                            # doors: frame, two dark leaves with a light pane, a middle rail
                c = "x" if 1 <= d <= 4 and y != 21 else "2" if y in (17, 21) or d == 0 else "3"
                if d in (2, 3) and y in (19, 20):
                    c = "h" if d == 3 or y == 20 else "G"
            if d == 6:
                c = "6"
            both(d, y, c)
        for y in (front(d) + 3, front(d) + 4):               # the roof's shadow
            if y < 17 or d > 5:
                both(d, y, "6" if d < 7 or y == front(d) + 3 else "4")
    for d in range(0, 11):                                  # veranda: its top, its edge, the dark gap under it
        both(d, 26, "2" if d < 10 else "3"), both(d, 27, "1" if d < 10 else "4"), both(d, 28, "4" if d < 10 else "6")
        both(d, 29, "6")
        if d < 10:
            both(d, 30, "3" if d in (8, 9) else "6")
            if d in (7, 8, 9):
                both(d, 31, "6")
    for d in range(0, 4):                                   # two steps
        for y, c in ((28, "1"), (29, "4"), (30, "2"), (31, "6")):
            both(d, y, c if d < 3 else "6" if y == 31 else "4")
    # roof: each slope is the gable's diagonal drawn back 8 px
    for d in range(0, 12):
        f = front(d)
        for y in range(f - 8, f + 1):
            l, r = "s", "t"
            if d in (4, 8):                                  # plank joints run along the ridge
                l, r = "t", "u"
            elif d in (3, 7) and y < f - 2:
                l, r = "r", "t"
            if y == f - 8:
                l, r = "t", "U"
            if d == 11:
                l, r = "u", "U"
            both(d, y, l, r)
        for y, l, r in ((f, "1", "2"), (f + 1, "2", "3"), (f + 2, "6", "6")):                  # gable board
            both(d, y, l, r)
    both(11, front(11) + 1, "6"), both(11, front(11), "3", "4")
    for y in range(4, 13):                                  # ridge beam, going away
        both(0, y, "1", "2"), both(1, y, "4", "6")
    for y0, n in ((11, 4), (5, 4)):                         # horns, front and back
        for i in range(n):
            both(i, y0 - i, "1", "2"), both(i, y0 + 1 - i, "2", "3")
            if i:
                both(i, y0 + 2 - i, "6") if y0 == 11 else None
        both(n, y0 - n + 1, "6") if y0 == 11 else None
    both(0, 14, "6"), both(0, 13, "2", "3")
    return a


def stone_lantern(kind):
    """LANTERN3 from its shaft up, standing on a small copy of the statue's plinth: angled corners, whole top, lip, dark foot"""
    k = INKED[kind]; a = Art(16, 32); st = Stage(a, 31)
    m = chamfer(0, 15, -6, 0, 3); e = depth.ring(m)
    st.block(m, 0, 4, lambda x, y: k["1" if x + y < 9 or y == 0 else "3"] if (x, y) in e else k["2"],
             lambda x, z, f: k["6"] if z == 0 else k["345"["lfr".index(f)]] if z < 3 else k["246"["lfr".index(f)]])
    top = inked(LANTERN3, kind)
    for y in range(0, 25):
        for x in range(16):
            if top.px[y][x]:
                a.put(x, y, top.px[y][x])
    for x in range(5, 12):                                  # where the shaft meets the stone, and its shade
        a.put(x, 25, k["5" if x < 11 else "4"])
    a.put(11, 24, k["4"]), a.put(12, 25, k["4"])
    return a


# =================================================================== guardian: Arcanine's own overworld sprite in grey stone
GREY = [(255, 255, 255), (213, 213, 213), (189, 189, 189), (164, 164, 164), (131, 131, 139), (65, 49, 65)]           # palette 3


def arcanine(frame=0):
    """graphics/pokemon/arcanine/overworld.png, every pixel where it was, each colour turned to a palette 3 grey"""
    root = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "graphics/pokemon/arcanine")
    im = Image.open(os.path.join(root, "overworld.png"))
    # its mane, belly and tail are the lightest stone, the coat the middle greys, stripes and outline the dark ones
    w, l, m, d, k, ink = GREY
    key = {1: ink, 2: l, 3: ink, 4: m, 5: d, 6: k, 7: k, 8: k, 9: ink, 10: l, 11: k, 12: w, 13: ink, 14: ink, 15: ink}
    out = Art(32, 32)
    for y in range(32):
        for x in range(32):
            i = im.getpixel((frame * 32 + x, y))
            if i:
                out.put(x, y, key[i])
    return out


def statue(frame=0):
    """32 x 48: the sprite standing on a bevelled plinth whose top is seen in full, the gym statue's ball plaque on its face"""
    w, l, m, d, k, ink = GREY
    a = Art(32, 48); st = Stage(a, 47); sp = arcanine(frame)
    M = chamfer(3, 28, -15, 0, 4); e = depth.ring(M)
    st.block(M, 0, 12, lambda x, y: (w if x + y < 14 else l) if (x, y) in e else l,
             lambda x, z, f: ink if z == 0 else (w, l, d)["lfr".index(f)] if z > 9 else (k, k, ink)["lfr".index(f)] if z == 9 else (l, m, k)["lfr".index(f)] if z < 3 else (m, d, k)["lfr".index(f)] if z == 3 else (l, m, k)["lfr".index(f)])
    feet = max(y for y in range(32) for x in range(32) if sp.px[y][x])
    xs = [x for y in range(32) for x in range(32) if sp.px[y][x]]; dx = 16 - (min(xs) + max(xs) + 1) // 2
    for x in range(7, 28):                                  # its shade on the stone
        for y in range(-9, -2):
            if (x - 17) ** 2 / 100 + (y + 5.5) ** 2 / 12 < 1:
                st.dot(x, y, 12, d)
    for y in range(32):
        for x in range(32):
            if sp.px[y][x]:
                a.put(x + dx, 47 - 4 - 12 + (y - feet), sp.px[y][x])
    for j, r in enumerate((".wwww.", "wwkkww", "kkwwkk", "dwkkwd", ".dddd.")):
        for i, ch in enumerate(r):
            if ch != ".":
                a.put(13 + i, 39 + j, dict(w=w, k=k, d=d)[ch])
    return a


# =================================================================== water stones
def rock(kind="mossy"):
    """16 x 16, standing in water: foam ring round the whole base, shoulders and top seen from above"""
    import water as A
    ramp, f = A.KINDS["mossy" if kind == "mossy" else "brown"]
    a = Art(16, 16); st = Stage(a, 14)
    if kind == "mossy":
        prof, cy, R = [7, 7, 6.9, 6.7, 6.3, 5.7, 4.8, 3.4], -4.5, 7.6
    else:
        prof, cy, R = [6, 6, 5.8, 5.2], -4.5, 6.8
    for x in range(16):                                     # foam: thicker in front
        for y in range(-10, 1):
            X, Y = (x + .5 - 8) / R, (y + .5 - cy) / (R * .62 + .4)
            if X * X + Y * Y <= 1.12:
                a.put(x, 14 + y, f[0] if (x * 3 + y) % 5 else f[1])
    st.near = {}
    moss = A.MOSS3

    def paint(x, y, z, i):
        if kind != "mossy":
            return None
        if z > 3 and not (x > 10 and z < 6) or z == 3 and x % 4 in (1, 2) and x < 11:
            return moss[0] if i == 0 else moss[1] if i < 3 else moss[2]
    turned(st, 8, cy, prof, 1, ramp[:5], paint, squash=.66)
    return a
