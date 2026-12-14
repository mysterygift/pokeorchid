"""Round 4: Singapore Chinese temples for the waterfall and the forest, and V1 / V2 of every shrine and stone picked.

Temples, from the owner's photos:
  gate    Thian Hock Keng's entrance: raised middle bay, two lower wings, dragons facing a flaming pearl
  tower   the same hall with an eight-sided tower and a gourd finial behind it (80 x 96)
  double  Lian Shan Shuang Lin: two roofs, one over the other
v=1 is the first drawing, v=2 the second depth pass: round tile rolls, round tile ends, shade under every edge, one roof's
shadow on the next, the ridge as a solid thing with a top. Roofs stop at y 40 (or 56 in `tower`), so the roof and the walls
can use different palettes:    falls  roof 0, walls and stone 1      forest  roof and walls 2, stone 3      volcano  all 1
"""
import shrines as H
import water as A
from props import Art, depth

WHITE = (255, 255, 255)
G1, G2, G3, G4, G5, G6 = (222, 230, 238), (189, 205, 230), (156, 180, 222), (131, 131, 139), (98, 98, 123), (65, 74, 106)
RED, CORAL, PEACH, GOLD = (205, 65, 82), (222, 106, 98), (238, 148, 115), (255, 189, 131)
NAVY = (41, 49, 90)
TEAL = (115, 197, 164)
FALLS = dict(
    roll=((115, 189, 246), (98, 164, 222), (74, 115, 172)), base=((82, 139, 197), (74, 115, 172), G6),
    cap=(WHITE, G2, G4, G6), band=(WHITE, (98, 172, 238), (189, 189, 131)), beast=(WHITE, (115, 189, 246), (98, 164, 222), (74, 115, 172), (189, 189, 131)),
    upper=(G1, G3, G4, G6), gold=(GOLD, PEACH), red=(CORAL, RED, NAVY), wall=(G4, G5, G6), col=(WHITE, G2, G4), void=NAVY,
    stone=[G1, G2, G3, G4, G5, G6], door=(GOLD, CORAL, RED), shade=None)
FOREST = dict(
    roll=((65, 180, 131), (24, 164, 106), (57, 82, 0)), base=((222, 106, 98), (164, 98, 90), (106, 90, 90)),
    cap=((164, 213, 197), (106, 90, 90), (106, 90, 90), (65, 57, 49)), band=((255, 197, 148), (24, 164, 106), (205, 65, 82)),
    beast=((255, 197, 148), (222, 148, 115), (222, 106, 98), (106, 90, 90), (205, 65, 82)),
    upper=((255, 197, 148), (222, 148, 115), (164, 98, 90), (65, 57, 49)), gold=((255, 197, 148), (222, 148, 115)),
    red=((222, 106, 98), (205, 65, 82), (65, 57, 49)), wall=((164, 98, 90), (106, 90, 90), (65, 57, 49)),
    col=((255, 197, 148), (222, 148, 115), (106, 90, 90)), void=(65, 57, 49),
    stone=[(213, 213, 213), (189, 189, 189), (164, 164, 164), (131, 131, 139), (98, 65, 82), (65, 49, 65)], door=((255, 197, 148), (222, 106, 98), (205, 65, 82)),
    shade=(65, 180, 131))
LAVA = dict(
    roll=(PEACH, CORAL, RED), base=(RED, RED, G6), cap=(G3, G4, G5, NAVY), band=(G6, GOLD, CORAL), beast=(GOLD, PEACH, CORAL, RED, WHITE),
    upper=(G3, G4, G5, NAVY), gold=(GOLD, PEACH), red=(CORAL, RED, NAVY), wall=(G4, G5, G6), col=(CORAL, RED, NAVY), void=NAVY,
    stone=[G3, G4, G5, G6, G6, NAVY], door=(GOLD, CORAL, RED), shade=None)
C = {"falls": FALLS, "forest": FOREST, "volcano": LAVA}


# =================================================================== roofs
def tiles(a, x, y, c, v, cx, top, eave, lit=1.0):
    """one pixel of tiled roof: a round roll every 4 px, tile courses between"""
    d = (x - cx) % 4
    hi, m, dk = c["roll"]
    b, bs, ink = c["base"]
    if v == 1:
        return m if d < 2 else (b if y % 4 else bs)
    if y - top < 2:                                         # in the ridge's own shadow
        return dk if d < 2 else bs
    if y - top < 3:
        return m if d < 2 else bs
    return hi if d == 0 else m if d == 1 else (bs if y % 4 == 3 else b) if d == 2 else bs


def roof(a, cx, c, v, ridge, hr, eave, hw, sweep, rh=8, flare=1.8, lift=2, left=True, right=True, tip=4, tails=True):
    """one tiled roof. ridge: y of the ridge's top at its middle; hr, hw: half width at ridge and eave; sweep: how far the ridge
    ends rise; rh: ridge height, cap and porcelain band; left / right: which ends stand free"""
    R = lambda u: ridge - sweep * min(1.15, abs(u)) ** 2.6  # noqa: E731
    E = lambda x: eave - (round(lift * (abs(x + .5 - cx) / hw) ** 5) if (left if x < cx else right) else 0)  # noqa: E731
    cap, band = c["cap"], c["band"]
    for x in range(int(cx - hw), int(cx + hw)):
        X = x + .5 - cx
        for y in range(0, eave + 4):
            u = max(-1, min(1, X / hr))
            top = int(round(R(u))) + rh
            if abs(X) > hr:
                top = int(round(R(1))) + rh
            e = E(x)
            if y < top or y > e + 3:
                continue
            k = max(0, min(1, (y - top) / max(1, e - top)))
            half = hr + (hw - hr) * k ** flare
            if abs(X) > half:
                continue
            free = (left if X < 0 else right)
            edge = half - abs(X)
            if y <= e:
                if free and edge < 3 and y < e - 1:                       # the ridge that runs down the end
                    col = (cap[0], cap[1], cap[3])[int(edge)] if X < 0 else (cap[3], cap[1], cap[0])[int(edge)]
                    if v == 2 and edge >= 2:
                        col = cap[3]
                else:
                    col = tiles(a, x, y, c, v, cx, top, e)
            else:
                d, j = (x - cx) % 4, y - e
                hi, m, dk = c["roll"]
                if v == 1:
                    col = (m if d < 2 else c["base"][2]) if j == 1 else c["base"][2] if j == 2 else None
                else:                                                     # round tile ends, then the board under them
                    col = ((hi, m, c["base"][2], c["base"][1]), (m, dk, c["base"][2], c["base"][2]), (c["base"][2],) * 4)[j - 1][d]
            if col:
                a.put(x, y, col)
    # the ridge
    n = int(hr + (tip if tails else 0))
    for x in range(int(cx - n), int(cx + n)):
        X = x + .5 - cx
        if not (left if X < 0 else right) and abs(X) > hr:
            continue
        u = X / hr
        y0 = int(round(R(u)))
        out = abs(X) > hr
        body = [cap[0], cap[1] if v == 2 else cap[2]] + ([] if out else [band[0]] * (rh - 4) + [cap[2], cap[3]])
        if v == 2 and not out:
            body[-2], body[-1] = cap[1], cap[3]
            body[2] = cap[2] if cap[2] != cap[1] else band[0]
        if out:
            body = [cap[0], cap[2]] if v == 1 else [cap[0], cap[1], cap[3]][:3 if abs(X) < hr + tip - 1 else 2]
        for j, col in enumerate(body):
            a.put(x, y0 + j, col)
        if not out and rh >= 7:                              # flowers on the porcelain band
            i = int(X) % 8
            for j in range(rh - 5 if v == 2 else rh - 4):
                q = {(2, 1): band[1], (3, 0): band[1], (3, 1): band[2], (4, 1): band[1], (3, 2): band[1], (6, 1): band[2]}.get((i, j))
                if q:
                    a.put(x, y0 + 2 + (v == 2) + j, q)
            if v == 2 and abs(X) > hr - 1:
                for j in range(2, rh - 1):
                    a.put(x, y0 + j, cap[1])
    return R


DRAGON = """
...nnn.......
..nn.nn......
..nn..n......
...nnn.......
.....nnn.....
......nnn....
.......nn.gg.
....nnnnn.gnn
..nnnnn..nnnn
.nnnoo..nnxnn
.nnnnnnnnnnnn
..nnnnnnnn.g.
...oo..oo...."""
DRAGON2 = """
...gmmm......
..gmm.nmg....
..mm...ng....
..mnm...g....
...mnnm......
..g.ommnn....
.....g.mnng..
.......omno.g
...gmmmmno.gg
.gmmmnnoo.gmm
.mmno...gmmmn
.mmno..gmmxnn
.ommmmmmnmnng
..ommnnnnno.g
...ooooooo...
..oo.o..oo..."""
PEARL = """
...gg...
.g.mg.g.
..gwwg..
g.wwwwng
.gwwwwg.
..gwwn..
...oo..."""


def beast(a, x, y, c, text, flip=False):
    m, n, n2, o, g = c["beast"]
    k = dict(m=m, n=n, o=o, g=g, w=WHITE if c is not FOREST else m, x=c["cap"][3])
    rows = text.split()
    for j, r in enumerate(rows):
        r = r.ljust(max(map(len, rows)), ".")
        for i, ch in enumerate(r[::-1] if flip else r):
            if ch != ".":
                a.put(x + i, y + j, k[ch])


def ridge_top(a, cx, y, c, v, spread, pearl=True):
    """two dragons facing the pearl"""
    t = DRAGON2 if v == 2 else DRAGON
    h = len(t.split())
    beast(a, cx - spread - 6, y - h + 1, c, t), beast(a, cx + spread - 7, y - h + 1, c, t, True)
    if pearl:
        beast(a, cx - 4, y - 5, c, PEARL)


# =================================================================== walls
LANTERN = ("..oo..\n.rRRd.\nrRhRRd\nrhRRRd\nrRRRRd\n.drrd.\n..gg..\n..g...", "..gg..\n.rRRd.\nrhRRrd\nhhRdRd\nrhRRrd\nrRRdrd\n.drrx.\n..gg..\n..rg..\n..r...")


def red_lantern(a, x, y, c, v):
    hi, r, dk = c["red"]
    k = dict(o=c["void"], g=c["gold"][0], R=hi, r=r, d=r if v == 1 else c["door"][2], h=c["gold"][0], x=dk)
    for j, row in enumerate(LANTERN[v - 1].split()):
        for i, ch in enumerate(row):
            if ch != ".":
                a.put(x + i, y + j, k[ch])


def column(a, x, y0, y1, c, v, w=4):
    q = c["col"]
    for y in range(y0, y1 + 1):
        for i in range(w):
            col = q[0] if i == 0 else q[1] if i < w - 1 else q[2]
            if v == 2:
                col = (q[1], q[0], q[1], q[2])[i] if w == 4 else col
                if y < y0 + 3:
                    col = q[2] if i else q[1]
                elif (y + i * 2) % 8 == 0 and i in (1, 2) and c is not LAVA:          # carved dragon winding round it
                    col = q[2]
            a.put(x + i, y, col)
    for i in range(-1, w + 1):
        a.put(x + i, y1 - 1, c["stone"][1] if c is not FOREST else q[1]), a.put(x + i, y1, c["stone"][3] if c is not FOREST else q[2])


def lattice(a, x, y, c, v, d=8):
    m = depth.oval(d, d); e = depth.ring(m)
    for i, j in m:
        if (i, j) in e:
            col = c["col"][1] if v == 1 or i + j < d else c["col"][2]
        elif v == 1:
            col = c["void"] if (i + j) % 2 else c["wall"][0]
        else:
            col = c["wall"][0] if i in (d // 2 - 1, d // 2) and j in (2, d - 3) or j in (d // 2 - 1, d // 2) and i in (2, d - 3) or (i, j) in ((d // 2 - 1, d // 2 - 1), (d // 2, d // 2)) else c["void"]
        a.put(x + i, y + j, col)


def body(a, y, c, v, x0=4, x1=75, plain=False):
    """the front wall from y (under the eaves) to y + 23, its doorway at x 32-47"""
    w, r, gd, b = c["wall"], c["red"], c["gold"], y + 23
    for j in range(y, b + 1):
        for x in range(x0, x1 + 1):
            k = j - y
            col = w[0]
            if v == 1:
                col = w[2] if k < 4 else w[0]
                if k >= 4 and (k % 6 == 5):
                    col = w[1]
            else:
                col = w[2] if k < 5 else w[1] if k < 8 or x > x1 - 2 else w[0]
                if k > 19:
                    col = w[1] if k < 22 else w[2]
                if x == x0:
                    col = w[0]
            a.put(x, j, col)
    for x in range(24, 56):                                 # the middle bay is painted red
        for j in range(y + 4, b + 1):
            a.put(x, j, r[1] if v == 1 or j > y + 7 else r[2])
        if v == 2:
            a.put(x, b, r[2])
            if x < 30 or x > 49:                            # a dark bay, so the lantern glows
                for j in range(y + 4, b - 1):
                    a.put(x, j, w[2] if j < b - 5 else r[1])
    for x in range(32, 48):                                 # doorway
        for j in range(y + 7, b + 1):
            a.put(x, j, c["void"])
    d = c["door"]
    if v == 2:                                              # an altar seen through the door, leaves folded back
        for j in range(y + 9, b + 1):
            for i, col in enumerate((d[1], d[2], d[2])):
                a.put(32 + i, j, col if (j - y) % 5 else c["void"]), a.put(47 - i, j, d[2] if i else d[1])
        for x in range(36, 44):
            a.put(x, b - 6, gd[0]), a.put(x, b - 5, d[1]), a.put(x, b - 4, d[2]), a.put(x, b - 3, d[2])
        for x in (37, 42):
            a.put(x, b - 8, gd[0]), a.put(x, b - 7, gd[1])
        a.put(39, b - 9, gd[0]), a.put(40, b - 9, gd[1]), a.put(39, b - 8, gd[1]), a.put(40, b - 8, gd[1]), a.put(39, b - 7, gd[0]), a.put(40, b - 7, gd[1])
        for x in range(35, 45):
            a.put(x, b, c["stone"][3] if c is not FOREST else w[1])
    else:
        for x in range(37, 43):
            a.put(x, b - 4, gd[0]), a.put(x, b - 3, gd[1])
    for x in (30, 48):                                      # couplet boards
        for j in range(y + 8, b - 1):
            on = (j - y) % 4 in (0, 1, 2)
            a.put(x, j, gd[1] if v == 1 or not on else gd[0]), a.put(x + 1, j, (c["void"] if (j - y) % 3 == 1 else gd[1]) if v == 1 else (w[2] if (j - y) % 4 == 1 else gd[1]))
    for x in range(30, 50):                                 # red cloth over the door
        s = abs(x - 39.5) / 10
        s = int(round(3 * 4 * s * (1 - s)))
        for j in range(3):
            a.put(x, y + 6 + s + j, (r[0], r[0], r[1])[j] if v == 1 else (gd[1] if x % 5 == 0 and c is not FOREST else r[0], r[0] if x % 4 else r[1], r[1] if c is LAVA else r[1])[j])
    for x in range(x0, x1 + 1):                             # gilt brackets under the eaves
        i = (x - 40) % 8
        if v == 1:
            if i in (2, 3, 4):
                a.put(x, y + 1, gd[0]), a.put(x, y + 2, gd[1])
        else:
            for j, t in enumerate(("gggggh..", ".hgh....", "..g.....", "..h.....")):
                if t[i] != ".":
                    a.put(x, y + j, gd["gh".index(t[i])] if t[i] == "g" else gd[1])
    for x in range(34, 46):                                 # name board
        for j in range(5):
            e = x in (34, 45) or j in (0, 4)
            a.put(x, y + j + 1, gd[0 if v == 1 or x < 40 else 1] if e else c["void"] if (x + j) % 3 else gd[1])
    for x in (19, 57):
        column(a, x, y + 3, b, c, v)
    if not plain:
        column(a, x0, y + 3, b, c, v, 3), column(a, x1 - 2, y + 3, b, c, v, 3)
    for x in (9, 63):
        lattice(a, x, y + 10, c, v)
    red_lantern(a, 24, y + 6, c, v), red_lantern(a, 51, y + 6, c, v)


def base(a, y, c, v):
    """platform and steps, 16 px of it from y"""
    q = c["stone"]
    for j in range(16):
        for x in range(1, 79):
            if j in (0, 15) and x in (1, 78):
                continue
            if j < 7:
                col = q[0] if j == 0 or x == 1 else q[1]
                if v == 2:
                    col = q[2] if j < 2 and 4 <= x <= 76 else q[0] if x < 3 or j == 6 else q[2] if x == 78 else q[1]   # the wall's contact shade
                    if j == 4 and x % 8 == 3:
                        col = q[2]
            elif j == 7:
                col = q[0] if x < 76 else q[1]
            elif j == 15:
                col = q[5]
            else:
                k = j - 8
                col = q[3] if k == 3 or (x + (4 if k > 3 else 0)) % 8 == 7 else q[2]
                if v == 2:
                    col = q[3] if k == 3 or (x + (4 if k > 3 else 0)) % 16 == 15 else q[4] if k == 6 or x > 75 else q[2] if k else q[3]
            a.put(x, y + j, col)
    H.steps(a, 32, y, 16, 16, dict(stone=q), 4)
    if v == 2:
        for j in range(1, 15):
            for x in (50, 51):
                a.put(x, y + j, q[3] if j < 8 else q[4])
        for x0 in (28, 49):                                 # drum stones either side
            pass


def tower(a, c, v):
    """eight-sided drum, balustrade, roof with three faces showing, gourd on top"""
    up, cap, gd, cx = c["upper"], c["cap"], c["gold"], 40
    for j in range(17, 33):                                 # balustrade, then the drum set back inside it
        for x in range(25, 55):
            e = 2 if x in (25, 54) else 0
            if j >= 25 + (2 if abs(x - 39.5) > 9 and False else 0):
                col = up[0] if j in (25, 31) or x in (25, 31, 48, 54) else (c["band"][1] if (x + j) % 2 else up[1]) if v == 1 else (up[3] if (x * 2 + j) % 4 in (0, 1) else up[1])
                if v == 2 and x > 48 and col == up[0]:
                    col = up[1]
                if v == 2 and j == 26:
                    col = up[2]
                a.put(x, j, col)
            elif 28 <= x <= 51:
                p = x in (28, 29, 34, 35, 44, 45, 50, 51)
                a.put(x, j, (c["col"][1] if x % 2 == 0 else up[2]) if p and c is FOREST else (up[1] if x % 2 == 0 else up[2]) if p else up[3])
    ry, ey = 8, 18
    for y in range(ry, ey + 4):
        k = min(1, (y - ry) / (ey - ry))
        half = 4 + 15 * k ** 1.5
        inner = 2 + 6.5 * k ** 1.3
        for x in range(cx - 20, cx + 20):
            X = x + .5 - cx
            lift = int(round(3 * (abs(X) / 19) ** 4))
            e = ey - lift
            if abs(X) > (half if y <= ey else 19) or y > e + (2 if v == 1 else 3):
                continue
            hi, m, dk = c["roll"]
            if y > e:
                d = (x - cx) % 4
                col = (m if d < 2 else c["base"][2]) if y == e + 1 else c["base"][2]
            elif abs(abs(X) - inner) < .9 or (half - abs(X) < 1.4):
                col = cap[0] if X < 0 else cap[1]
            else:
                col = tiles(a, x, y, c, v, cx, ry, e)
                if v == 2 and X > inner:
                    col = {hi: m, m: dk, c["base"][0]: c["base"][1]}.get(col, col)
                if v == 2 and X < -inner and (x - cx) % 4 == 1:
                    col = hi
            a.put(x, y, col)
    for d in (-1, 1):
        curl(a, cx + 18 if d > 0 else cx - 19, 16, c, d, v)
    r = c["red"]if c is not FALLS else (G1, G3, G4)
    for y, (h, cols) in enumerate(((1, "a"), (1, "a"), (2, "ab"), (2, "ab"), (1, "b"), (3, "abc"), (4, "abbc"), (4, "bbcc"), (3, "ccc"))):
        for i in range(-h, h):
            t = (i + h) / (2 * h)
            a.put(cx + i, y, r[0] if t < .45 else r[1] if t < .8 or v == 1 else r[2])


def curl(a, x, y, c, s, v):
    """the swept-up corner of an eave: a scroll growing out of the tile ends. x, y: the corner pixel; s: which way it points"""
    n = [(0, 0, 1), (0, -1, 0), (1, -1, 1), (1, -2, 0), (1, -3, 0), (0, -4, 0), (-1, -4, 1), (-2, -3, 1)] if v == 1 else \
        [(-2, 1, 3), (-1, 1, 3), (-2, 0, 1), (-1, 0, 1), (0, 0, 3), (-1, -1, 0), (0, -1, 1), (0, -2, 0), (1, -2, 3), (0, -3, 0), (1, -3, 1), (0, -4, 0), (-1, -5, 0), (-2, -5, 1), (-3, -4, 1), (-2, -4, 3)]
    for dx, dy, t in n:
        a.put(x + s * dx, y + dy, (c["cap"][0], c["cap"][1], c["cap"][2], c["cap"][3])[t])


def temple(kind, style="gate", v=1):
    c = C[kind]
    h = 96 if style == "tower" else 80
    a = Art(80, h); o = h - 80
    if style == "tower":
        tower(a, c, v)
    body(a, o + 40, c, v)
    if style == "double":
        roof(a, 40, c, v, 24, 29, 36, 40, 2, rh=5, flare=1.5, lift=3, tip=0, tails=False)
        up = c["upper"]
        for y in range(16, 26):                             # the storey between the roofs
            for x in range(15, 65):
                p = (x - 15) % 12 < 2
                a.put(x, y, up[3] if y < 18 + v else up[0] if p and (x - 15) % 12 == 0 else up[2] if p else (up[3] if (x + y) % 2 or v == 2 and y % 3 else up[2]))
        for x in range(12, 68):                             # ridge at the foot of it
            for j, col in enumerate((c["cap"][0], c["band"][0], c["cap"][2])):
                a.put(x, 24 + j, col if j != 1 or x % 6 > 1 else c["band"][1])
        roof(a, 40, c, v, 9, 20, 18, 31, 5, rh=5, flare=1.4, lift=3, tip=4)
        for d in (-1, 1):                                   # scrolls on the four corners
            for x, y in ((38, 33), (29, 15)):
                curl(a, 40 + x if d > 0 else 39 - x, y, c, d, v)
        beast(a, 36, 2, c, PEARL)
    else:
        for s in (0, 1):                                    # wings: the outer end sweeps up, the inner one runs in behind
            w = Art(80, h)
            roof(w, 22, c, v, o + 20, 20, o + 36, 22, 6, rh=6, flare=1.2, lift=2, right=False, tip=2)
            for y in range(h):
                for x in range(30):
                    if w.px[y][x]:
                        a.put(79 - x if s else x, y, w.px[y][x])
        if v == 2:                                          # the middle roof's shadow on them
            dark = {c["roll"][0]: c["roll"][1], c["roll"][1]: c["roll"][2], c["base"][0]: c["base"][1]}
            for y in range(o + 20, o + 37):
                for x in list(range(10, 15)) + list(range(65, 70)):
                    if a.get(x, y) in dark and (x > 64 or x > 12):
                        a.put(x, y, dark[a.get(x, y)])
        for y in range(o + 34, o + 41):                     # the middle bay stands higher: its own brackets fill the gap
            for x in range(14, 66):
                a.put(x, y, c["cap"][3] if y < o + 40 else a.get(x, y))
        roof(a, 40, c, v, o + 15, 21, o + 34, 28, 6, rh=8, flare=1.5, lift=2, tip=6)
        if style == "gate":
            ridge_top(a, 40, o + 15, c, v, 13)
    for y in range(o + 36, o + 41):
        for x in range(5, 75):
            if a.get(x, y) is None:
                a.put(x, y, c["cap"][3] if kind != "volcano" else NAVY)
    base(a, o + 64, c, v)
    return H.cast(a, c["shade"], 9, 1) if c["shade"] else a


# =================================================================== V2 of the small picks
STONE2 = """
................
......2222......
....22111123....
...2111111233...
..211111122233..
..211111222334..
..211112222334..
.3111122222334..
.31112222223344.
.31122222233344.
w31122222223345.
vwv122222233345w
yvwwv22223345wwv
.yvvwwwwwwwwvvvy
..yyvwvvwvvwvyy.
.311yyyyyyyyy44.
.31PP22PP223PP4.
.31PP42PP423PP5.
3112PP42PP433PP5
3112PP42PP433PP5
311PP42PP433PP45
3112222222333445
3112222222333445
3122222223334455
3122222233334455
4322222333344455
m43333333444455n
mnn444444555nnno
nonnn5555nnonoo.
.oonnnnnnoooo...
................"""
LANTERN2 = """
.......12.......
......1123......
......2233......
.......34.......
......rsst......
.....rrsstt.....
...rrrssssttt...
r.rrrssssssttt.t
rrrrsssssssttttu
trrssssssssstttu
.ttsssssssstttu.
..UuuuuuuuuuuU..
...3322222244...
...2xxxxxxxx4...
...2xGGxxGHx5...
...2xGHxxHHx5...
...2xHHxxHIx5...
...2xxxxxxxx5...
..112222222334..
.11222222222334.
.34444444444456.
...5122222345...
....12222345....
....12222345....
....12222345....
...1122222345...
.11222222222334.
1122222222222334
3222222222233345
3322322232223445
.44444444444556."""
BURNER = """
.......st.......
......rstt......
.r...rssstt...t.
.tr.rssssstt.tu.
..trsssssstttu..
...UuuuuuuuuU...
....4xxxxxx5....
r...4xxGGxx5...t
tr..4xxxxxx5..tu
.trrssssssttttu.
..trsssssssttuu.
.rrssssssssstttu
rrsssssssssstttu
.UuUuUuUuUuUuUu.
..3xxxxxxxxxx5..
..3xxxPxPxxxx5..
..3xxxPxPxPxx5..
..3xxxPxPxPxx5..
..3xx1222233x5..
.11122222222334.
1112222222223334
4333333333333445
.31122222233345.
3112222222233345
3122222222233445
3122222222334455
.32222222333455.
..443333344455..
..3245....2345..
.32245....23455.
.4455......4455."""
FANG2 = """
.......12.......
......1123......
......1224......
.....11234......
.....122344.....
.....12H344.....
....112Hs344....
....122tH344....
....1222Ht44....
...11222sH344...
...12222tHs44...
...1222H2tH344..
..1122Hs23t344..
..122Hst233H44..
..122Ht2233sH44.
.w12H22223334tw.
.vww2222233344wv
.yvwwv22233wwvvy
..yvvwwwwwwwvyy.
.12yyvwvvwvyy44.
.12PPyyyPPyPP44.
.12PP42PP43PP45.
1122PP42PP43PP45
1122PP4HPP43PP45
122PP4HPP4H3PP45
122H2sHt22sH3445
12HtH22t2Ht3s445
1Ht22tH22sH33H45
2t2222sH22tH3445
3222222333334445
6344444444555566
.666666666666..."""


def stone(kind, v):
    c = dict(H.F8B, paper=(189, 230, 222)) if kind == "falls" else dict(H.F10, rope=[(246, 230, 172), (222, 180, 164), (98, 65, 82)])
    if kind == "forest":
        c["moss"] = [(180, 255, 131), (131, 197, 98), (57, 139, 49)]
        c["stone"] = [(172, 197, 230), (156, 164, 189), (131, 131, 139), (131, 90, 90), (98, 65, 82), (98, 65, 82)]
    a = H.draw(Art(16, 32), 0, 1 if v == 2 else 0, STONE2 if v == 2 else H.STONE, c)
    if kind == "forest":                                    # moss down one shoulder
        H.draw(a, 3, 2, "..mmm\n.mmnnn\nmnnnno\nnnno\nno" if v == 2 else "..mmn\n.mnno\nmnno\n.no", c)
    return H.cast(a, H.SHADE["falls"] if kind == "falls" else (57, 139, 49))


def small(text, kind):
    c = H.F8 if kind == "falls" else H.F10 if kind == "forest" else H.SETS[kind]
    a = H.draw(Art(16, 32), 0, 1 if text in (BURNER, LANTERN2) else 0, text, c)
    return H.cast(a, H.SHADE["falls"] if kind == "falls" else (57, 139, 49)) if kind in ("falls", "forest") else a


def lantern(kind, v):
    return small(LANTERN2, kind) if v == 2 else H.cast(H.lantern(kind), H.SHADE["falls"] if kind == "falls" else (57, 139, 49))


def fang(v):
    return small(FANG2, "volcano") if v == 2 else H.small("fang", "volcano")


def lava_wide(v):
    if v == 1:
        return H.hokora("volcano", 32)
    c, a = LAVA, Art(32, 32); q = c["stone"]
    for y in range(13, 26):
        for x in range(4, 28):
            a.put(x, y, c["wall"][2] if y < 18 else c["wall"][1] if x > 24 or y > 23 else c["wall"][0])
    for y in range(15, 26):
        for x in range(10, 22):
            a.put(x, y, NAVY)
    H.draw(a, 12, 17, "...GG...\n..GGH...\n.HGGHs..\n.sHHst..\n..tst...", dict(H.F1))
    for x in range(12, 20):
        a.put(x, 21, q[0]), a.put(x, 22, q[1]), a.put(x, 23, q[2]), a.put(x, 24, q[3])
    for x0 in (4, 8, 21, 25):
        for y in range(15, 26):
            for i, col in enumerate((CORAL, RED, NAVY)):
                a.put(x0 + i, y, col if y > 17 else (RED, NAVY, NAVY)[i])
    for y in range(24, 32):                                 # stone base: top, lip, front
        for x in range(2, 30):
            if y in (24, 31) and x in (2, 29):
                continue
            col = q[2] if y == 24 else q[1] if y < 27 else q[0] if y == 27 else q[5] if y == 31 else q[3] if (x + y // 30 * 4) % 8 == 7 or y == 29 else q[2]
            a.put(x, y, q[0] if x == 2 and y < 28 else q[3] if x > 27 and y > 27 else col)
    roof(a, 16, c, 2, 5, 11, 14, 16, 4, rh=4, flare=1.3, lift=2, tip=2)
    for x, y in ((6, 17), (23, 17)):
        for i, j, col in ((0, 0, GOLD), (1, 0, GOLD), (0, 1, GOLD), (1, 1, PEACH), (0, 2, PEACH), (1, 2, CORAL), (0, 3, GOLD)):
            a.put(x + i, y + j, col)
    return a


def lava_hall(v):
    if v == 1:
        return H.hall("volcano")
    c, a = LAVA, Art(80, 80)
    body(a, 40, c, 2)
    roof(a, 40, c, 2, 9, 26, 37, 40, 6, rh=7, flare=1.35, lift=4, tip=6)
    for y in range(13):                                     # the gable over the door, standing out of the slope
        half = 3 + y * 1.25
        for x in range(-17, 17):
            X = abs(x + .5)
            if X > half:
                continue
            d = half - X
            a.put(40 + x, 26 + y, (G3 if x < 0 else G4) if d < 1 else (G5 if x < 0 else G6) if d < 2 else NAVY if d < 3 or y < 3 else G5 if d < 4.2 else G4)
        for x in (40 + int(half), 41 + int(half), 42 + int(half)):           # its shadow on the tiles
            if a.get(x, 27 + y) in (PEACH, CORAL) and y < 11:
                a.put(x, 27 + y, RED)
    for x in range(21, 59):
        if a.get(x, 39) not in (NAVY,):
            a.put(x, 39, NAVY)
    H.draw(a, 36, 30, H.EMBLEM["volcano"], H.F1)
    base(a, 64, c, 2)
    return a


# =================================================================== desert temple, flat roof
def desert(v):
    c, a = H.F5, Art(80, 80); q, g = c["stone"], c["glow"]
    if v == 1:
        a = H.temple("desert", dome_on=False)
        return a
    hi, li, md, dk, g1, g0 = q

    def terrace(x0, y0, w, d, h):
        for y in range(d + h):
            for x in range(w):
                X, Y = x0 + x, y0 + y
                if y < d:
                    e = min(x, w - 1 - x, y)
                    col = li if e == 0 else hi if e < 3 else dk if (y == 3 or x == 3) else li if (y + y0) % 8 == 7 or (X + (Y // 8 % 2) * 8) % 16 == 0 else hi
                    if x >= w - 2:
                        col = md
                    if e == 0:
                        col = dk if x in (0, w - 1) or y == 0 else col
                    if y >= d - 2:
                        col = hi
                else:
                    k = y - d
                    if k == 0:
                        col = li
                    elif k in (1, 2):
                        col = (g[1], g[2])[(X // 2 + k) % 2]
                    elif k == 3:
                        col = dk
                    elif k == h - 1:
                        col = g0
                    else:
                        row = (k - 4) // 4
                        col = dk if (k - 4) % 4 == 3 or (X + row * 4) % 8 == 7 else md
                        if k == h - 2:
                            col = dk
                    if x == 0 and k < h - 1:
                        col = li
                    if x > w - 3 and k < h - 1:
                        col = dk if x == w - 2 else g1
                a.put(X, Y, col)

    terrace(0, 21, 80, 46, 13)
    for x in range(11, 73):                                 # each block shades the one below it, to the right and in front
        for y in (56, 57, 58):
            if x - 10 > y - 56:
                a.put(x, y, dk if y == 56 else md)
    for y in range(26, 56):
        for x in (70, 71, 72):
            a.put(x, y, md)
    terrace(10, 9, 60, 34, 13)
    for x in range(24, 60):
        for y in (32, 33, 34):
            if x - 23 > y - 32:
                a.put(x, y, dk if y == 32 else md)
    for y in range(14, 32):
        for x in (57, 58):
            a.put(x, y, md)
    for y in range(13, 32):                                 # the chamber: walls lean in a little
        for x in range(23, 57):
            lean = 1 if y < 22 else 0
            if not 23 + lean <= x <= 56 - lean:
                continue
            k = y - 13
            col = dk if k % 4 == 3 or (x + k // 4 * 4) % 8 == 7 else md
            if x < 25:
                col = li
            if x > 54:
                col = dk if x == 55 else g1
            a.put(x, y, col)
    for x in range(22, 58):                                 # cornice with its blue band, and the flat roof behind a parapet
        for j, col in enumerate((hi, li, (g[1], g[2])[x // 2 % 2], (g[2], g[1])[x // 2 % 2], dk, g1)):
            a.put(x, 11 + j, col if x < 56 or j > 3 else md)
        for y in range(1, 11):
            e = min(x - 22, 57 - x, y - 1)
            col = dk if e == 0 else hi if e < 3 else g1 if y == 4 else dk if x == 25 or y == 5 else li if (x + y) % 8 else md
            if y > 8:
                col = hi if 22 < x < 57 else dk
            a.put(x, y, col)
    for y in range(18, 32):                                 # doorway, one cell, set back in a stepped frame
        for x in range(30, 50):
            e = min(x - 30, 49 - x, y - 18)
            lit = x < 40
            a.put(x, y, (hi if lit else md) if e == 0 else (li if lit else dk) if e == 1 else dk if e == 2 else g0)
    for x, y in depth.oval(10, 6):                          # winged sun over the door
        pass
    H.draw(a, 36, 15, "..HIIH..\n.HIGGIH.\nHIGGGIIH\n.HIIIIH.", c)
    for y in range(32, 80):                                 # one long flight with sloped sides
        for x in range(28, 52):
            i = x - 28
            r = (y - 32) % 4
            if 4 <= i < 20:
                col = hi if r == 0 else li if r < 3 else dk
                if i == 4:
                    col = md if r < 3 else dk               # the left wall's shade on the tread
                if i == 19:
                    col = md if r < 3 else g1
            else:
                col = (li, hi, hi, dk)[i % 4] if i < 4 else (li, hi, li, g1)[i - 20]
                if (y - 32) % 12 == 11:
                    col = dk if col != g1 else col
            a.put(x, y, col if y < 79 else g0)
    for x0 in (15, 61):                                     # stone posts on the first terrace
        H.draw(a, x0, 32, ".1123\n.1234\n.1H34\n.HI34\n.1H34\n.1234\n.1234\n112234\n122345\n355555", c)
    H.sand_edge(a)
    return H.cast(a, H.SHADE["desert"], 12, 2)


# =================================================================== the guardian: Arcanine on the gym statue's plinth
LION = """
......1.........
.....112...111..
.3..11122.11112.
.33111122331122.
.34111122342123.
..3112223311223.
.31x122x2241233.
.311222232.234..
3112332223.234..
312x44x223424...
3112xx2233434...
.31122223344....
..311222334444..
.3112223344245..
.3211223334425..
.32122233422445.
.3213224332x445.
3112222421233455
3121222421223455
.55555555555555."""
LION2 = """
......3445......
.....311245.....
....31112245....
....31122445....
.4...311244..5..
.424.3112245.45.
.43421112224535.
.43521121222354.
..4111212222245.
.311111222222345
.31xx112222xx345
.311xx1122xx2345
3112112332212345
3111213xx3122345
.31122344322235.
.43112444422345.
..431112222345..
.34431122234554.
.31243122345235.
3112443123451245
31x2434x2455x245
.555.5555555.55."""


def lion(v, stone=None):
    """1 x 2. V2 is drawn from Arcanine's own overworld sprite, facing front. The plinth and its Poke Ball plaque are the gym statue's (RustboroGym 0x21E, 0x226)"""
    q = stone or [G1, G2, G3, G4, G5, G6]
    a = Art(16, 32)
    for y in range(18, 32):
        for x in range(16):
            edge = x in (0, 15)
            if y in (18, 31) and edge or 23 < y < 30 and edge:
                continue
            if y < 22:
                col = q[0] if y == 18 or x == 0 else q[2] if x == 15 else q[1]
            elif y == 22:
                col = q[0] if v == 1 or x < 13 else q[1]
            elif y == 23:
                col = q[3] if v == 1 or x < 13 else q[4]
            elif y < 30:
                col = q[1] if x == 1 else q[4] if x == 14 else q[2]
                if v == 2 and (y == 24 or x == 13):
                    col = q[3]
            else:
                col = q[1] if y == 30 else q[4] if v == 1 else q[5]
                if v == 2 and y == 30 and x > 12:
                    col = q[3]
            a.put(x, y, col)
    for j, r in enumerate((".llll.", "llssll", "dsllsd", ".dddd.")):          # plaque
        for i, ch in enumerate(r):
            if ch != ".":
                a.put(5 + i, 25 + j, dict(l=q[0], s=q[3] if v == 1 else q[4], d=q[3])[ch])
    if v == 2:
        for x in range(2, 15):                              # the statue's shade on its plinth
            a.put(x, 20, q[3] if x > 2 else q[2])
        a.put(14, 19, q[2]), a.put(14, 21, q[2])
    t = LION2 if v == 2 else LION
    k = {str(i + 1): col for i, col in enumerate(q)}; k["x"] = NAVY if not stone else stone[5]
    for y, r in enumerate(t.strip("\n").split("\n")):
        for x, ch in enumerate(r):
            if ch not in ". ":
                a.put(x, y, k[ch])
    return a
