"""Round 2: the pieces picked from props.py, as V1 (the picks with the requested corrections) and V2 (a second
perspective, shading and colour pass). Every function takes v = 1 or 2 and keeps the same cells, so either can be installed.

Corrections in V1: the rope bridge has no handrail; the mossy bridge is lashed too; the fallen logs' ends are seen nearly
edge-on instead of facing the camera; pond plants redrawn with General's four leaf greens in solid clumps.

V2, all from things Emerald does itself:
  outlines    mid-brown on the lit top and left, dark only right and bottom
  logs        a real round: lit band, body, shade, dark underside. Rope climbs over each log and dips between them
  over water  bridges throw a shadow on the water; plants have a dark waterline and pale ripples (Pacifidlog's logs)
  greens      palette 10's five empty slots take General's leaf greens and a cream, so the pond plants share one palette
              with the pond's own blues
"""
import props as P
from props import Art, depth, shade, L, M, D, K, X, R1, R2, g1, g2, g3, g4, G2, G3, L9, M9, D9, K9, X9, C1, C2, C3  # noqa: F401
from props import T1, T2, T3, T4, T6, T7

W1, W2, W3, W4, W5 = (222, 180, 164), (189, 148, 139), (156, 115, 115), (131, 90, 90), (98, 65, 82)     # pal 10 browns
PALE, DEEP = (172, 197, 230), (74, 115, 172)                # pal 10 blues: ripple, pond shade
PAL10_NEW = [g1, g2, g3, g4, C1]
KEY = dict(P.KEY, c=C1, p=W1, q=W2, u=W3, v=W4, V=W5, b=PALE, B=DEEP)
STONE = {"W": (213, 213, 213), "A": (189, 189, 189), "B": (164, 164, 164), "C": (131, 131, 139), "X": (65, 49, 65),
         "t": W2, "m": W3, "n": W4, "v": W5, "s": G2}


def draw(a, x0, y0, text, key=KEY):
    """pixel art, one character a pixel; short rows end early"""
    for y, r in enumerate(text.split()):
        for x, c in enumerate(r):
            if c != ".":
                a.put(x0 + x, y0 + y, key[c])
    return a


# =================================================================== footbridges (C and D)
# ramp: light, main, shade, edge, ink, sawn face, its ring, rope light / main / shade
TAN2 = (L9, M9, D9, K9, X9, C2, D9, C1, C2, C3)           # palette 9
OLD2 = (M, D, K, K, X, M, D, L, M, D)                       # palette 2, a step darker than new wood: damp, old


def lash1(a, n, ns):
    """round 1's rope: two straight runs"""
    for i in range(16 * n):
        for j in ((3, 11) if ns else (3, 9)):
            if ns and i % 8 < 7:
                c = (C1, C2) if i % 8 < 3 else (C2, C3) if i % 8 < 6 else (K9, K9)
                a.put(j, i, c[0]), a.put(j + 1, i, c[1])
            elif not ns and a.get(i, j + 1) is not None:
                a.put(i, j, C1 if i % 8 in (1, 2, 3, 4) else C2), a.put(i, j + 1, C3)
    return a


def away2(a, x, y0, y1, c, grain):
    """a round log pointing away: lit left, dark right, its sawn end foreshortened below"""
    l, m, d, k, ink, f, r = c[:7]
    for y in range(y0, y1 - 4):
        for i, col in enumerate((d, l, l, m, m, d, k)):
            a.put(x + i, y, col)
        g = (y * 3 + grain * 5) % 11
        if g in (0, 3):
            a.put(x + 3, y, d)
        if g == 6:
            a.put(x + 4, y, d)
    for i, col in enumerate((None, d, d, d, d, k, None)):
        a.put(x + i, y0, col)
    for j, row in enumerate(("kdfffdk", "kfrrrfk", "kfffffk", ".kfffk.", "..iii..")):
        for i, ch in enumerate(row):
            a.put(x + i, y1 - 4 + j, {"d": d, "m": m, "k": k, "f": f, "r": r, "i": ink, ".": None}[ch])


def across2(a, x0, x1, y, c, grain):
    """a round log across the view: 7 px of it, then a 1 px gap"""
    l, m, d, k, ink, f, r = c[:7]
    for x in range(x0, x1 + 1):
        for j, col in enumerate((d, l, l, m, m, d, k)):
            a.put(x, y + j, col)
        g = (x + grain * 5) % 13
        if g in (2, 3, 4, 5):
            a.put(x, y + 3, d)
        if g in (8, 9, 10):
            a.put(x, y + 4, d)
        if g in (10, 11):
            a.put(x, y + 2, m)
    for j, (a0, a1) in enumerate(((None, None), (d, m), (f, d), (f, d), (f, k), (d, k), (None, None))):
        a.put(x0, y + j, a0), a.put(x1, y + j, a1)
    a.put(x0 + 1, y + 6, k), a.put(x1 - 1, y + 6, ink)


def rope_over(a, x, y, c):
    """E-W bridge: rope climbing over one log at x, its top at y, and dipping into the gap to its right"""
    k, (h, m, s) = c[3], c[7:]
    for i, (u, w) in enumerate(((None, s), (h, m), (h, h), (h, m), (m, m), (m, s), (None, s))):
        if u:
            a.put(x + i, y, u)
        a.put(x + i, y + 1, w)
    for i in (1, 2, 3, 4):
        a.put(x + i, y + 2, c[2])
    a.put(x, y + 2, k), a.put(x + 5, y + 2, k), a.put(x + 6, y + 2, k)
    a.put(x + 7, y + 1, s), a.put(x + 7, y + 2, k)


def rope_down(a, x, y, c):
    """N-S bridge: the same over a log lying across, top at y"""
    k, ink, (h, m, s) = c[3], c[4], c[7:]
    for j, (u, w) in enumerate(((h, m), (h, h), (h, m), (m, m), (m, s), (s, s), (s, k), (k, ink))):
        a.put(x, y + j, u), a.put(x + 1, y + j, w)
        if 0 < j < 6:
            a.put(x + 2, y + j, c[2] if j < 5 else k)


MOSS_E = (("112..", "12223", "22233", ".3234", "..44."), ("112.", "2223", ".334"), (".1122", "122233", "322334", ".4344"), ("112", "2223", "32334", ".344."))


def bridge(kind, n, ns=False, v=1):
    """kind "rope" or "mossy", n cells long"""
    a = Art(16 if ns else 16 * n, 16 * n if ns else 16)
    old = kind == "mossy"
    if v == 1:
        c = P.TAN
        if not old:
            return lash1(P.plain(n, ns, c), n, ns)
        keep = P.BROWN, P.g1, P.g2, P.g3, P.X
        P.BROWN, P.g1, P.g2, P.g3, P.X = P.TAN, (205, 222, 172), (131, 172, 123), (90, 115, 98), X9      # all in palette 9
        a = P.mossy(n, ns)
        P.BROWN, P.g1, P.g2, P.g3, P.X = keep
        return lash1(a, n, ns)
    c = OLD2 if old else TAN2
    for i in range(2 * n):
        k = i % 4
        if ns:
            across2(a, (0, 1, 0, 0)[k] if old else 0, (15, 15, 14, 15)[k] if old else 15, i * 8, c, k)
        else:
            away2(a, i * 8, (0, 1, 0, 2)[k] if old else 0, (15, 14, 15, 15)[k] if old else 15, c, k)
    if old:
        for i in range(2 * n):
            k = i % 4
            if ns:
                for x, t in (((5, "..1122.\n.122223\n.223333\n..34434"),), ((0, ".1122\n122232\n2233334\n.4434"),), ((8, "11222\n222333\n.34434"),),
                             ((0, ".1122\n122233\n.33434"),))[k]:
                    draw(a, x, i * 8 + (0 if k != 2 else 1), t)
                if k == 3:
                    draw(a, 7, i * 8, "XX.\nXX.\n.XX\n.X.\nXX.\n.XX\n.X.")
            else:
                draw(a, i * 8, (4, 5, 0, 9)[k], "\n".join(MOSS_E[k]))
    for i in range(2 * n):
        if ns:
            rope_down(a, 3, i * 8, c), rope_down(a, 11, i * 8, c)
        else:
            rope_over(a, i * 8, 2, c), rope_over(a, i * 8, 7, c)
    return a


def water_shadow(n, ns, col):
    """what a bridge throws on the water: E-W, the row below it; N-S, the column to its right"""
    a = Art(16 if ns else 16 * n, 16 * n if ns else 16)
    for i in range(16 * n):
        for j in range(4):
            if j < 2 or (j == 2 and i % 8 != 7) or (j == 3 and 1 < i % 8 < 5):
                a.put(j if ns else i, i if ns else j, col)
    return a


# =================================================================== fallen logs
END1 = "..KKK .KLLD .KLMD KLMLD KLMLD KLDLD KLDLD KLDLD KLMLD KLMLD .KLMD .KLLD ..KKK"
END2 = "..DDD .DLMM .LLDL DLMDL DLMDL DLMDM DLMDM KLMDM KLMDM KLMKD .KMKD .KDKK ..XXX"
BARK2 = """
DDDDDDDDDDDDDDDD
LLLLMLLLLLLLMMLL
LLLLLLLLLLLLLLLL
LLMMMMLLLLLMMMLL
MMMMMMMMMMMMMMMM
MDDDDMMMMDDDDDMM
MMMMMMMMMMMMMMMM
MMMMDDDDDMMMMMDD
DDDMMMMDDDDMMMDD
DDDDDDDDDDDDDDDD
DKKKKDDDDKKKKKDD
KKKKKKKKKKKKKKKK
XXXXXXXXXXXXXXXX"""
MOSS2 = {
    "l": """
    .........4434444
    .......442112221
    ........42221122
    .........3232223
    ..........343232
    ...........K.343
    ..............4.""", "m": """
    4443.......44344
    112224...4421122
    2212223...322112
    3232234....32233
    343234K.....3433
    .K34K........K4K
    ..4.............""", "r": """
    444434
    21122224
    122232234
    232234334
    3343K4KK
    .4K"""}
SHROOM2 = """
.DRRD
DrLrRK
rrrRLRK
.KKMKK.
..LMDRRD
..LMrLRRK
...K.KMK"""


def log(n, kind="plain", v=1):
    """n cells: left end, any number of middles, right end. 2 = the ends joined"""
    w = 16 * n
    a = Art(w, 16)
    if v == 1:
        a = P.lying(n, kind)
        body = Art(16, 16)
        P.log_body(body, 0, 15)
        a.rect(0, 0, 7, 15, None)
        for x in range(5, 8):
            for y in range(16):
                a.put(x, y, body.px[y][x])
        for x in range(3, 8):
            a.put(x, 14, G3)
        a.rect(5, 15, 7, 15, G2)
        return draw(a, 0, 1, END1)
    for i in range(n):
        draw(a, 16 * i, 1, BARK2)
    a.rect(0, 0, 4, 15, None)
    draw(a, 0, 1, END2)
    for j, r in enumerate((3, 1, 1, 0, 0, 0, 0, 0, 0, 0, 1, 1, 3)):      # far end: bark curving out of sight
        e = w - 2 - r
        for x in range(e + 1, w):
            a.put(x, j + 1, None)
        a.put(e, j + 1, D if j < 2 else K if j < 12 else X)
        if 1 < j < 9:
            a.put(e - 1, j + 1, D), a.put(e - 2, j + 1, M if j < 5 else D)
    if kind == "plain" and n > 2:                           # stub of a branch: a short round seen from above and in front
        draw(a, 20, 0, ".DDDDD. DLLMLLK DLMDMLK KLLMLDK KDLLDDK KDDDDKK .KDDKK.")
    if kind == "mossy":
        for i in range(n):
            t = MOSS2["l" if i == 0 else "r" if i == n - 1 else "m"]
            draw(a, 16 * i, 1, t)
        draw(a, w - 11, 7, SHROOM2)
    shade(a, [(x, 14) for x in range(3, w - 1)] + [(w - 1, y) for y in range(11, 14)] + [(w - 2, y) for y in range(12, 15)]
          + [(w - 3, 13), (w - 4, 13)])
    for x in range(5, w - 3):
        if a.get(x, 15) is None:
            a.put(x, 15, G2 if x < 8 or x > w - 7 else G3)
    return a


# =================================================================== seats
STUMP2 = """
....DDDDDDD.....
..DDLLLLLLLDD...
.DLLLMMMMMLLLK..
DLLMMLLLLLMMLLK.
DLMLLMDDMLLMLLK.
DLLMMLLLLMMLLMK.
KMLLLMMMMLLLMDK.
KLMMLLLLLLMDDKK.
KLMKMMDMDKDDKDK.
KLMDMMDMDKDDKKK.
KLMDMKDMDDDKKDKK
KMMDMKDDKDDKKDDK
KDKDDKKKDDKXKKDX
.X.XX..XXX..XXX."""
MOSSCAP2 = """
....443.........
..44212.........
.4221122........
.21222334.......
43223.4.........
32234...........
4234............
.34.............
.4.............."""


def stump(kind="plain", v=1):
    if v == 1:
        return P.stump(kind)
    a = draw(Art(16, 16), 0, 1, STUMP2)
    if kind == "mossy":
        draw(a, 0, 0, MOSSCAP2), draw(a, 7, 8, SHROOM2)
    for x, y in depth.oval(16, 6):
        if a.get(x, y + 10) is None:
            a.put(x, y + 10, G3 if x > 1 else G2)
    return a


def bench(view="front", n=2, v=1):
    if v == 1:
        return {"front": lambda: P.park_bench(n), "back": lambda: P.park_bench(n, True), "east": P.side_bench,
                "west": lambda: P.side_bench(True)}[view]()
    if view in ("east", "west"):
        return bench_side2(view == "west")
    w = 16 * n
    a = Art(w, 24)
    if view == "back":                                      # the back leans towards us; its two posts are in front
        rows = ((4, D), (5, L), (6, M), (7, D), (9, L), (10, M), (11, D), (13, M), (14, D), (15, K))
        for x in range(2, w - 2):
            for y, c in rows:
                a.put(x, y, c)
            for y in (8, 12):
                a.put(x, y, X if y == 12 else K)
            a.put(x, 16, X)
        for x in (1, w - 2):
            for y in (5, 6, 7, 9, 10, 11, 13, 14, 15):
                a.put(x, y, D if x == 1 else K)
        for lx in (5, w - 8):
            for y in range(3, 22):
                a.put(lx, y, D), a.put(lx + 1, y, L if y < 12 else M), a.put(lx + 2, y, K)
            a.rect(lx, 3, lx + 2, 3, D), a.rect(lx, 22, lx + 2, 22, X)
        for lx in (2, w - 4):                               # front legs, further off and in shade
            a.rect(lx, 17, lx + 1, 19, K)
        shade(a, [(x, y) for x in range(4, w - 1) for y in range(17, 21)] + [(x, 21) for x in range(9, w)]
              + [(w - 5 + i, 22) for i in range(4)] + [(8 + i, 22) for i in range(4)])
        return a
    for x in range(3, w - 3):
        for y, c in ((1, D), (2, L), (3, M), (4, D), (5, K), (6, L), (7, M), (8, D), (9, K),     # back: two slats
                     (10, K), (11, D), (12, M), (13, D), (14, L), (15, L), (16, D), (17, L), (18, L), (19, D), (20, K)):
            a.put(x, y, c)                                  # seat: three slats, the far one in the back's shade; front edge
    for x in (2, w - 3):
        for y in (2, 3, 4, 6, 7, 8):
            a.put(x, y, D if x == 2 else K)
    for lx in (6, w - 8):                                   # back posts between the slats
        a.put(lx, 5, D), a.put(lx + 1, 5, K), a.put(lx, 9, D), a.put(lx + 1, 9, K), a.put(lx, 0, D), a.put(lx + 1, 0, D)
        a.put(lx, 1, L), a.put(lx + 1, 1, M)
    for lx in (0, w - 4):                                   # arms: flat tops running towards us, then the front leg
        a.rect(lx, 8, lx + 3, 16, K)
        a.rect(lx, 9, lx, 16, D), a.rect(lx + 1, 9, lx + 1, 15, L), a.rect(lx + 2, 9, lx + 2, 15, M)
        a.put(lx, 8, None), a.rect(lx + 1, 8, lx + 2, 8, D), a.put(lx + 3, 8, None)
        a.rect(lx + 1, 16, lx + 2, 16, D)
        for y in range(17, 23):
            a.put(lx, y, None), a.put(lx + 3, y, K if y < 21 else None)
            a.put(lx + 1, y, M if y < 20 else D), a.put(lx + 2, y, K)
        a.put(lx, 16, None), a.rect(lx + 1, 23, lx + 2, 23, X)
    shade(a, [(x, y) for x in range(4, w - 4) for y in (21, 22)] + [(x, 23) for x in range(6, w - 4)]
          + [(w - 1, y) for y in range(17, 24)] + [(3, 23), (4, 23)])
    return a


def bench_side2(west):
    """end on. The back stands 9 px above the seat, so it is drawn 9 px further up, and its near end shows"""
    a = Art(16, 32)
    for y in range(8, 27):                                  # seat, 3 slats running away
        for x, c in ((5, K), (6, M), (7, D), (8, L), (9, L), (10, D), (11, L), (12, M), (13, K)):
            a.put(x, y, c)
    a.rect(6, 7, 12, 7, D)
    for x in range(6, 13):
        a.put(x, 27, D if x % 3 else K), a.put(x, 28, X)
    a.put(5, 27, K), a.put(13, 27, K)
    for x0 in (11,):                                        # near legs
        a.rect(x0, 29, x0 + 1, 30, K), a.rect(x0, 29, x0, 30, D), a.rect(x0, 31, x0 + 1, 31, X)
    for y in range(1, 20):                                  # top edge of the back
        for x, c in ((2, D), (3, L), (4, M), (5, K)):
            a.put(x, y, c)
    a.rect(3, 0, 4, 0, D)
    for y in range(19, 30):                                 # its near end: two slats and the post
        for x, c in ((2, D), (3, M), (4, D), (5, K)):
            a.put(x, y, c)
    a.rect(3, 19, 4, 19, L), a.rect(3, 23, 4, 23, K), a.rect(2, 30, 5, 30, X)
    for y in (6, 22):                                       # arms, level with the middle of the back
        a.rect(6, y - 1, 13, y - 1, D), a.rect(6, y, 13, y, L), a.rect(6, y + 1, 13, y + 1, M), a.rect(6, y + 2, 13, y + 2, K)
        a.put(13, y - 1, None), a.put(14, y, K), a.put(14, y + 1, K)
    a.rect(12, 25, 13, 30, K), a.rect(12, 25, 12, 29, M), a.rect(12, 31, 13, 31, X), a.rect(11, 29, 11, 31, None)
    if west:
        a = a.flip()
    r = 13 if west else 13
    shade(a, [(x, y) for x in (r + 1, r + 2) for y in range(11, 31)] + [(x, y) for x in range(4, r + 1) for y in (29, 30)]
          + [(x, 31) for x in range(6, r + 2)])
    return a


# =================================================================== rest stop
def shelter(v=1):
    """5 x 4 cells, walk-in: row 3's middle three cells are open floor"""
    if v == 1:
        return P.shelter("thatch")
    w, e, inset = 80, 28, 22
    a = Art(w, 64)
    # floor: boards away from us, in the roof's shade at the back
    for y in range(32, 60):
        for x in range(5, w - 5):
            a.put(x, y, ((D, D, K, K) if y < 46 else (M, M, D, D) if y < 52 else (L, M, M, D))[x % 4] if x % 4 != 3 or y >= 46 else K)
    for x in range(5, w - 5):
        for y, c in ((59, L), (60, M), (61, D), (62, K), (63, X)):
            a.put(x, y, c)
        if x % 16 in (3, 4):
            a.put(x, 61, K)
    # back rail, then the bench: a deep plank top, a front edge and its own shadow on the floor
    a.rect(10, 32, w - 11, 33, X), a.rect(10, 34, w - 11, 34, D), a.rect(10, 35, w - 11, 35, K)
    for x in range(13, w - 13):
        for y, c in ((37, D), (38, M), (39, M), (40, D), (41, L), (42, L), (43, M), (44, D), (45, K), (46, X)):
            a.put(x, y, c)
        if 47 <= 47 and x % 4 != 3:
            a.put(x, 47, K), a.put(x, 48, D)
    for x in (13, w - 14):
        a.rect(x, 38, x, 45, K)
    for lx in (18, 38, w - 21):
        a.rect(lx, 47, lx + 2, 49, K), a.rect(lx, 47, lx, 49, D), a.rect(lx, 50, lx + 2, 50, X)
    # posts: round, on stone-dark feet
    for x0 in (4, w - 10):
        for y in range(32, 62):
            for i, c in enumerate((K, D, D, K, K, X) if y < 37 else (D, L, L, M, D, K)):
                a.put(x0 + i, y, c)
            if y % 9 == 5 and y > 37:
                a.put(x0 + 3, y, D), a.put(x0 + 2, y, D)
        for y, r in ((58, (D, L, L, M, M, D, K)), (59, (D, L, M, M, D, D, K)), (60, (K, M, M, D, D, K, K)), (61, (K, D, D, D, K, K, K)),
                     (62, (X,) * 7)):
            for i, c in enumerate(r):
                a.put(x0 + i, y, c)
        a.rect(x0, 63, x0 + 6, 63, None)
        for x in range(x0 + 6, min(x0 + 9, w - 4)):         # shade of the post on the floor
            for y in range(50, 58):
                if a.get(x, y) == L:
                    a.put(x, y, M)
                elif a.get(x, y) == M:
                    a.put(x, y, D)
    shade(a, [(x, 63) for x in range(5, w - 1)] + [(x, y) for x in range(w - 4, w) for y in range(40 + 0, 64) if x - (w - 4) < (y - 38) // 2])
    # thatch: courses of bundles, each ragged hem shading the one below
    ry = e // 2 - 8
    HEM = (0, 1, 2, 1, 0, 1, 2, 2, 1, 0, 0, 1)
    F = {"front": (T4, T4, T3, T2, T2, T1, T2, T2), "left": (T3, T2, T1, T1, T1, T1, T1, T1), "right": (T4, T4, T4, T3, T3, T3, T3, T3)}

    def paint(f, x, y, v):
        if f == "back":
            return T2 if (x * 3 + y) % 7 < 2 or y == ry - 1 else T1
        u = x if f == "front" else y
        k = (v + HEM[(u + v // 8 * 5) % 12]) % 8
        c = F[f][k]
        if k in (3, 4, 6) and u % 3 == 1:
            c = {"front": T3, "left": T2, "right": T4}[f]
        return c
    roof = Art(w, 32)
    _, hips = P.hip_roof(roof, w, e, 8, inset, 4, paint, T6)
    for x, y in hips:                                       # hips: a lit roll on the left, a shaded one on the right
        left = x < w // 2
        roof.put(x, y, T1), roof.put(x + 1, y, T1 if left else T3), roof.put(x + (2 if left else -1), y, T4 if left else T3)
    for x in range(inset - 1, w - inset + 1):               # ridge roll, tied every 8 px
        for j, c in enumerate((T4, T1, T1, T2, T4)):
            roof.put(x, ry - 2 + j, c)
        if x % 6 < 3:                                       # binding, wound on a slant
            roof.put(x, ry + 1 - x % 6, T4 if x % 6 < 2 else T3)
    for x in range(w):                                      # eave: the thatch's cut thickness, ragged below
        u = HEM[x % 12]
        lit = T2 if x < 8 else T3 if x < w - 10 else T4
        for j, c in enumerate((T1 if x < w - 10 else T3, lit, T4, T4)):
            roof.put(x, e + j, c if j < 4 - (u == 2) else T7)
        if x % 4 == 1:
            roof.put(x, e + 1, T4)
        if u == 0:
            roof.put(x, e + 3, T6)
    for y in range(32):
        roof.put(0, y, T4 if y < e + 2 else None), roof.put(w - 1, y, T6 if y < e + 2 else None)
    roof.rect(1, 0, w - 2, 0, T4)
    for x, y in ((0, 0), (1, 0), (0, 1), (w - 1, 0), (w - 2, 0), (w - 1, 1), (1, 31), (w - 2, 31)):
        roof.put(x, y, None)
    for x, y in ((1, 1), (w - 2, 1)):
        roof.put(x, y, T4)
    for y in range(32):
        for x in range(w):
            a.px[y][x] = roof.px[y][x]
    return a


def trail_map(v=1):
    if v == 1:
        return P.notice()
    a = Art(32, 32)
    for x0 in (3, 25):                                      # round posts
        for y in range(9, 30):
            for i, c in enumerate((D, L, M, K)):
                a.put(x0 + i, y, c)
        a.rect(x0, 30, x0 + 3, 30, X)
    a.rect(7, 12, 24, 13, X)                                # shade under the roof
    a.rect(6, 13, 25, 26, D), a.rect(6, 13, 6, 26, L), a.rect(25, 13, 25, 26, K)
    draw(a, 7, 13, """
        KKKKKKKKKKKKKKKKKK
        K22334322wGG223322
        K23343322wGG2343LL
        K223322222wGG2LL22
        K2222LLLL2wGLLL332
        K22LLL22LLLLG23433
        KLLL222222wGG23332
        KL233322222wGG2222
        KL343432RR2wGGLLLL
        KL233322RRwGGLL222
        KLLLLLLLLwGGLL2332
        K22222222wGG222332""")
    a.rect(5, 25, 26, 25, L), a.rect(5, 26, 26, 26, M), a.rect(5, 27, 26, 27, K)   # ledge
    for x in range(1, 31):                                  # roof: far slope, ridge, near slope running down to the lip
        for y, c in ((0, D), (1, L), (2, M), (3, K), (4, L), (5, M), (6, M), (7, M), (8, M), (9, L), (10, D), (11, K)):
            a.put(x, y, c)
        if x % 5 == 0:
            a.rect(x, 4, x, 8, D)
        if x % 5 == 1:
            a.rect(x, 5, x, 7, L)
        if x > 25 and a.get(x, 6) == M:
            a.rect(x, 5, x, 8, D)
    for x in (1, 30):
        a.rect(x, 0, x, 11, D if x == 1 else K), a.put(x, 0, None), a.put(x, 11, None)
    shade(a, [(x, 31) for x in range(5, 11)] + [(x, 30) for x in range(7, 12)] + [(x, 31) for x in range(27, 32)]
          + [(x, 30) for x in range(29, 32)] + [(x, 29) for x in range(8, 11)] + [(30, 29), (31, 29), (29, 29)])
    return a


NEST2 = """
....DDDDDDD.....
...DLLLLLLLK....
..DLLLLLLLMMK...
.DLLMLLLMLLMDK..
.DLMMMMMMMMMDK..
.KMDDDDDDDDDKK..
..XKKKKKKKKKX...
..DLMMMMMMDDK...
..DLMMXXMMDDK...
..DLMXXXXMDDK...
..DLMKXXKMDDK...
..DLMLKKLMDDK...
..DLMMMMMMDDK...
..DLMMLDKMDDK...
..KMDDKKDDDKK...
...XXXXXXXXX...."""


def nest_box(v=1):
    if v == 1:
        return P.birdbox()
    a = Art(16, 32)
    for y in range(16, 30):
        for i, c in enumerate((D, M, K) if y > 17 else (K, K, X)):
            a.put(6 + i, y, c)
    a.rect(6, 29, 8, 29, X)
    draw(a, 0, 1, NEST2)
    draw(a, 2, 26, "..1......\n.12.....2\n.23.4..23\n.3234.323\n4.3434.34".replace("\n", " "))
    for y in range(26, 30):
        a.put(7, y, M)
    shade(a, [(x, 31) for x in range(5, 12)] + [(x, 30) for x in range(4, 14)] + [(x, 29) for x in range(9, 13)])
    return a


FIRE2 = """
.....XCCCX......
..CCXCWWABXCC...
.CWACXABBCXWAC..
.XABCXXXXXXABCX.
CCXXXXntXXXXXCC.
WACXXmttXXnXCWAC
ABBXXXmtmttXXABC
BCCXXnmmttXXXBCC
XXXXnttmmnXXXXXX
.CCXXXXXXXXXCCXs
CWACXCCCXCCXWACs
ABBCCWWACWACABCs
XCCXCABBCABCXXss
..XXXCCCXCCXXs..
....sXXXsXXss..."""


def fire_ring(v=1):
    return P.firepit() if v == 1 else draw(Art(16, 16), 0, 1, FIRE2, STONE)


# =================================================================== growing things
TOAD2 = """
....DDDDD.......
..DDrrLLrDD.....
.DrLrrLLrRRD....
.DrrrrrrRRRK....
.DrrLLrRRLRK....
.KRrLLRRRRRKDDD.
..KKMLLLMKKDrLRK
....DLLMK.DrrrRK
....DLLMK.KRRLRK
.1..DLMMK..KLMK.
.22.DLMMK1.DLMK.
43234LMK4234LMK2
.4343KKS3434KKS4
..SSSSSSSSSSSSS."""


def toadstools(v=1):
    return P.toadstools() if v == 1 else draw(Art(16, 16), 0, 1, TOAD2)


PAD = """
...222222...
.2211122322.
221112..2223
22211..22233
322222232233
.3322223333.
...444444..."""
PADLET = """
..2222..
.211.223
22112233
.322233.
..4444.."""


def lily(kind=0, v=1):
    """two pads, or one large pad in flower"""
    a = Art(16, 16)
    if v == 1:
        if kind == 0:
            return draw(draw(a, 1, 1, PAD), 7, 10, PADLET)
        draw(a, 0, 8, PADLET), draw(a, 3, 4, PAD)
        return draw(a, 6, 2, "...LL... .L.LL.L. .LLrrLL. .rLLLLr. ..rrrr..")
    big = """
        ...11222.22..
        .11122232.222
        1112223..2223
        2122322222223
        .22322232233.
        ..333333333B.
        ....44444BB..
        .....BBBB...."""
    small = """
        ..112.2..
        .1123.223
        122222223
        .3322333B
        ...444BB.
        ....BB..."""
    if kind == 0:
        draw(a, 1, 0, big), draw(a, 6, 9, small)
        for x, y in ((0, 6), (0, 7), (1, 8), (2, 9), (3, 9), (4, 13), (5, 14), (6, 15), (15, 10), (15, 11)):
            a.put(x, y, PALE)
        return a
    draw(a, 0, 9, small), draw(a, 3, 4, big)
    draw(a, 6, 2, """
        ...c...
        .cqcqc.
        cpcccpc
        qcpcpcq
        .qpqpq.""")
    for x, y in ((2, 6), (2, 7), (1, 8), (15, 13), (14, 14), (10, 14), (11, 14), (2, 15), (3, 15)):
        a.put(x, y, PALE)
    return a


REED1 = """
......1.........
..KK..2....KK...
..DK..21...DK..1
..DK.122...DK.12
1.KK.123.1.KK.2.
21.2.13..21.2.23
.212.13.122.213.
.2132.3.132.23..
..213231233233..
1.32323132323.2.
.2323332323323..
.33343433343333.
..34344343443...
..444444444444.."""


def blade(a, x, y, h, lean, lit, dark):
    """one leaf: 2 px at the foot, 1 px at the tip, bending `lean` px over the top third"""
    for i in range(h):
        t = i / max(1, h - 1)
        bx = x + round(lean * t * t)
        a.put(bx, y - i, lit)
        if t < .7:
            a.put(bx + 1, y - i, dark)


def cattail(a, x, y, h):
    for i in range(h):
        a.put(x, y - i, g3 if i < h - 7 else g2)
    top = y - h
    draw(a, x, top - 1, "2. uv uv uv uV V.".replace(" ", "\n"))


def reeds(kind=0, v=1):
    a = Art(16, 16)
    if v == 1:
        a = draw(a, 0, 1, REED1)
        if kind:
            for y in range(16):                             # leaves only
                for x in range(16):
                    if a.px[y][x] in (K, D):
                        a.put(x, y, g2 if a.px[y][x] == D and y > 2 else None)
            a = a.flip()
        return a
    for x in range(1, 15):                                  # foot in the water
        a.put(x, 13, DEEP)
        if 2 < x < 13:
            a.put(x, 14, DEEP)
    back = ((2, 9, -2), (6, 12, 0), (9, 11, 2), (12, 9, 2)) if kind == 0 else ((2, 9, -2), (6, 10, 1), (9, 12, 0), (12, 9, 2))
    front = ((3, 6, -2), (7, 9, 0), (11, 7, 2)) if kind == 0 else ((4, 9, -2), (8, 8, 2), (11, 6, 1))
    near = ((5, 5, -2), (9, 6, 2)) if kind == 0 else ((2, 5, -1), (6, 6, -1), (10, 5, 2))
    for x, h, l in back:
        blade(a, x, 12, h, l, g3, g4)
    if kind == 0:
        cattail(a, 4, 12, 10), cattail(a, 11, 12, 9)
    for x, h, l in front:
        blade(a, x, 13, h, l, g2, g3)
    for x, h, l in near:
        blade(a, x, 13, h, l, g1, g2)
    for x in range(3, 13):                                  # dark foot where the leaves crowd together
        if a.get(x, 13) in (g2, g3, g1, DEEP) and x % 3 != 2:
            a.put(x, 13, g4)
    for x, y in ((0, 13), (1, 14), (2, 15), (3, 15), (4, 15), (15, 13), (14, 14), (12, 15), (13, 15), (8, 15)):
        a.put(x, y, PALE)
    return a
