"""Allotments: soil, crops, scarecrows, tractor, sheds and yard things."""
from core import *  # noqa: F401,F403


# =================================================================== soil: General's palette 3, so it matches the dirt paths
def grass(x, y):
    return G0 if hsh(x % 16, y % 16, 29) == 3 else G2 if hsh(x % 16, y % 16, 23) == 7 else G1


def soil(w, h, wet=False):
    """a tilled bed of w x h cells, ridges running east-west, two to a cell. Opaque: the bed draws its own grass edge"""
    a = Art(16 * w, 16 * h)
    W, H = a.w, a.h
    ridge = (S3, S3, S4, S4, S5, S5) if wet else (S1, S2, S2, S3, S4, S4)
    for y in range(H):
        for x in range(W):
            ex, ey = min(x, W - 1 - x), min(y, H - 1 - y)
            rough = 1 + (hsh(x // 2 % 4, y // 2 % 4, 5) < 2)
            if ex + ey < 3 or ex < rough - 1 or ey < rough - 1:
                a.put(x, y, grass(x, y)); continue
            if ex < rough or ey < rough or ex + ey < 4:
                a.put(x, y, S4); continue
            k = y % 8
            c = ridge[(1, 0, 1, 2, 2, 3, 4, 5)[k]]
            n = hsh(x % 16, y % 8, 11)
            if k in (2, 3, 4) and n == 0:
                c = ridge[3]
            if k in (2, 3) and n == 5:
                c = ridge[0]
            if k == 6 and n < 3:
                c = ridge[3]
            a.put(x, y, c)
    return a


# =================================================================== crops: 1 cell each, transparent, over the soil
def pair(rows, p, y=0, x=0):
    """two plants to a cell, or one wide one"""
    a = Art(16, 16 if y >= 0 else 32)
    w = len(rows.split()[0])
    if w <= 8:
        a.rows(x, abs(y), rows, p), a.rows(x + 8, abs(y), rows, p)
    else:
        a.rows(x, abs(y), rows, p)
    return a


def crops():
    p = P[10]
    two = {
        "Seedlings": "........ ........ ........ ..a..... .ab.ab.. .bbab... ..cb.... ...c.... ........ ..a..... .ab.ab.. .bbab... ..cb.... ...c....",
        "Young plants": "........ ..a..a.. .ab.ab.. aabbabb. .bbabbc. ..cbbc.. ...cc... ........ ..a..a.. .ab.ab.. aabbabb. .bbabbc. ..cbbc.. ...cc...",
        "Carrots": "..a..a.. a.b.ba.. .babab.. .bbabc.. ..bbc... ..dee... ..eef... ........ ..a..a.. a.b.ba.. .babab.. .bbabc.. ..bbc... ..dee... ..eef...",
        "Pak choi": ".aa..aa. abbaabbc abbabbbc .bbabbc. ..wwws.. ..wwss.. ...ss... ........ .aa..aa. abbaabbc abbabbbc .bbabbc. ..wwws.. ..wwss.. ...ss...",
    }
    out = [(n, pair(r, p, 1)) for n, r in two.items()]
    out.append(("Cabbage", pair("""
        ...............
        ....aa..aaa....
        ..aabba.abbaa..
        .abbbbaaabbbba.
        .abbaawwaabbbc.
        abbaawaawaabbbc
        abbawaabbaabbbc
        abbaaabbaaabbcc
        .bbaabbbaabbbc.
        abbbaaaaabbbbcc
        .bbbbbbbbbbbcc.
        ..cbbbcbbbccc..
        ...ccccccccc...""", p, 1)))
    out.append(("Pumpkins", pair("""
        .....aa........
        .bb.abba...bb..
        abbababbc.abbb.
        .bbccbbc.babbc.
        ..c..ddccddcc..
        ...ddeefdeeff..
        ..deeeefeeeeff.
        ..deeeefeeeeff.
        ..deeeefeeeeff.
        bb.eeeffeeeff..
        abb.ffffffffbb.
        .bbc....c..abbc
        ..cc........cc.""", p, 1)))
    out.append(("Strawberries", pair("""
        ..aa...aa......
        .abba.abba.aa..
        abbbbaabbbabba.
        .bbcbbbbcbbbbc.
        .cxxbbcxxbbcc..
        ..xdx.cxdx.xx..
        ...x....x..xd..
        ..aa...aa...x..
        .abba.abba.aa..
        abbbbaabbbabba.
        .bbcxxbbcbxxbc.
        ..c.xdx.cxdx...
        .....x....x....""", p, 1)))
    tall = {
        "Sweetcorn": """
        ......dd........
        .....dde..dd....
        ......de.dde....
        ...a..bb..de....
        ..ab..bb.abb..a.
        .abba.bbabbb.ab.
        .b.bb.bbb.bbabb.
        .c..bbbb..bbb.b.
        ..a..bbde.bb..c.
        .aba.bbdddbb....
        .b.bbbbddebb.aa.
        .c..bbbddebbabb.
        .....bbcdebbb.b.
        ..aa.bb.ccbb..c.
        .abbabb...bb....
        .b..bbb.aabb....
        .c...bbabbbb....
        .....bbb..bb....
        .....cb...bc....
        .....cc...cc....""",
        "Tomatoes on canes": """
        ...L.......L....
        ...M.......M....
        ..aMa.....aMa...
        .abMba...abMba..
        .bbMbb...bbMbb..
        ..xMc..a..cMxx..
        .xwxba.abaxxwx..
        .xxxbbbbbaxxxK..
        ..cMbb.cbbbMc...
        .abMba..abbMba..
        .bbMxx..bbxMbb..
        ..cxwx..cxwxc...
        ..axxxa.axxxba..
        .abbMbb.bbKMbb..
        ..bxMbc..cbMxb..
        ..cM.c....cMcc..
        ...M.......M....
        ...D.......D....
        ...K.......K....""",
        "Aubergines": """
        .....aa.........
        ...aabba..aa....
        ..abbbbbaabba...
        .abbcbbbabbbba..
        .bbbbbcbbbbcbb..
        ..bc.bbbbc.bbc..
        ...yabbbbbya.c..
        ..yyybb.cyyy....
        ..ywyc.b.ywy....
        ..yyy.bb.yyyi...
        ...yi.bc..yi....
        .....cbc........
        ......cc........""",
    }
    for n, r in tall.items():
        k = len(r.split())
        a = Art(16, 32)
        a.rows(0, 31 - k, r, p)
        out.append((n, a))
    return out


# =================================================================== scarecrows, 1 x 2
def scarecrow(kind="straw"):
    a = Art(16, 32)
    if kind == "straw":
        a.rows(0, 1, """
        .....KKKKK......
        ....KLMMMDK.....
        ....KLMMMDK.....
        ....bbbbbbc.....
        .KLLMMMMMMMDDK..
        ..KKKKKKKKKKK...
        ....ddddde......
        ....dididef.....
        ....dddddef.....
        ....diiidf......
        .....eeef.......
        .d..bbbbbc...d..
        dedabaabbabcede.
        edeabbbaabbcedef
        .e.aaabbaaac.f..
        ...cabaabbcc....
        .....bbbbc......
        ....abaabbc.....
        ....bbbaabc.....
        ....wwwddwc.....
        ....xxyxxyy.....
        ....xyxxxyy.....
        ....xxxyxyy.....
        .....deded......
        ....d.MD.e......
        ......MD........
        ......MD........
        .....KMDK.......""", P[8])
    else:
        a.rows(0, 0, """
        .......c........
        ......bc........
        ....deedef......
        ...deeeeeff.....
        ...diieiief.....
        ...eeeieeef.....
        ...eiiiiief.....
        ....eeeeff......
        .....KKKK.......
        .d..aabbbc...d..
        dddabbbbbbbcddd.
        .LLLbbabbbbLLLL.
        dddabbabbbbcddd.
        .d..abbbabc..d..
        ....abbbabc.....
        ....bbddbbc.....
        ....bbddbbc.....
        ....abbbbcc.....
        ....yyyyyyy.....
        ....yyyiyyy.....
        ....yyyiyyi.....
        ....yyyiyyi.....
        ....ddd.dde.....
        ......MD........
        ......MD........
        ......MD........
        ......MD........
        .....KMDK.......""", P[10])
    return a


# =================================================================== tractor
def wheel(a, cx, cy, r, hub):
    p = P[12]

    def f(dx, dy, q):
        if q > .62:
            lug = int((dx * 1.3 + dy * 1.7) * .9) % 2 == 0 and q > .82
            if dx + dy > -r * .5:
                return p["f" if lug else "i"]
            return p["e" if lug else "f"]
        if q > .5:
            return p["i"]
        return p[hub[0]] if dx + dy < -1 else p[hub[1]] if dx + dy < 2.5 else p[hub[2]]
    disc(a, cx, cy, r, f)
    a.rect(int(cx) - 1, int(cy) - 1, int(cx), int(cy), p["i"])


def tractor():
    """facing east, 3 x 3 cells: bonnet, mudguard and cab roof are seen from above"""
    p = P[12]
    a = Art(48, 48)
    # far wheels, just showing
    a.rect(33, 36, 41, 40, p["i"])
    # cab: roof slab, posts, glass
    a.rows(5, 5, """
    ..waaaaaaaaaaaaaaaaa..
    .waaabbbbbbbbbbbbbbba.
    .abbbbbbbbbbbbbbbbbbb.
    .abbbbbbbbbbbbbbbbbbb.
    .bbbbbbbbbbbbbbbbbbcc.
    .cccccccccccccccccccc.
    ..iiiiiiiiiiiiiiiiii..""", p)
    for y in range(12, 25):
        for x in range(8, 24):
            a.put(x, y, p["x"] if (x + y) % 9 < 3 else p["y"])
    for x in (7, 15, 24):
        a.rect(x, 12, x, 25, p["b"]), a.rect(x + 1, 12, x + 1, 25, p["c"])
    # seat and wheel behind the glass
    a.rect(10, 19, 13, 24, p["i"]), a.rect(19, 18, 21, 18, p["i"]), a.rect(20, 18, 20, 24, p["i"])
    # bonnet: top face then side
    for y in range(20, 36):
        for x in range(25, 45):
            if x > 42 and y in (20, 35):
                continue
            c = "a" if y < 21 else "a" if y < 25 and x < 42 else "b"
            if y == 25:
                c = "a"
            if y > 25:
                c = "b" if x < 42 else "c"
            if y > 32 or x == 44:
                c = "c"
            a.put(x, y, p[c])
    for x in range(28, 40, 3):
        a.rect(x, 28, x + 1, 31, p["f"])
    a.rect(26, 26, 43, 26, p["w"])
    a.rect(43, 27, 44, 30, p["L"]), a.rect(43, 30, 44, 30, p["D"])           # headlamp
    a.rect(34, 12, 35, 21, p["e"]), a.rect(36, 12, 36, 21, p["f"]), a.rows(33, 10, ".dde .iif", p)     # exhaust
    a.rect(8, 25, 26, 33, p["b"]), a.rect(8, 33, 30, 35, p["f"])
    # mudguard
    disc(a, 14, 33, 12.5, lambda dx, dy, q: p["a"] if q > .9 and dx + dy < 0 else p["b"] if dy < 0 else None)
    wheel(a, 14, 35, 11, "LMD")
    wheel(a, 37, 39, 7, "LMD")
    return a


def tractor_front():
    """facing the camera, 2 x 3 cells"""
    p = P[12]
    a = Art(32, 48)
    a.rows(6, 6, """
    .waaaaaaaaaaaaaaaaa.
    waabbbbbbbbbbbbbbbba
    abbbbbbbbbbbbbbbbbbb
    abbbbbbbbbbbbbbbbbbc
    bbbbbbbbbbbbbbbbbbcc
    cccccccccccccccccccc
    .iiiiiiiiiiiiiiiiii.""", p)
    for y in range(13, 24):
        for x in range(8, 24):
            a.put(x, y, p["x"] if (x + y) % 9 < 3 else p["y"])
    for x in (7, 23):
        a.rect(x, 13, x, 24, p["b"]), a.rect(x + 1, 13, x + 1, 24, p["c"])
    a.rows(12, 19, "..iiii.. .i....i. .i....i.", p)
    for x in (1, 24):                                                       # rear tyres, seen end on
        for y in range(24, 45):
            for i in range(7):
                a.put(x + i, y, p["f" if (y + (i > 3)) % 3 == 0 else "i"] if 0 < i < 6 else p["f" if i == 0 else "i"])
        a.rect(x, 23, x + 6, 25, p["a"]), a.rect(x, 26, x + 6, 26, p["c"])
    for y in range(22, 42):                                                 # bonnet
        for x in range(10, 22):
            a.put(x, y, p["a"] if y < 29 else p["b"] if x < 20 else p["c"])
    a.rect(10, 28, 21, 28, p["w"]), a.rect(10, 22, 10, 41, p["a"]), a.rect(21, 22, 21, 41, p["c"])
    for y in range(31, 38):
        a.rect(13, y, 18, y, p["f" if y % 2 else "d"])
    a.rows(10, 30, "LL LD MD", p), a.rows(20, 30, "LM LD DD", p)
    a.rect(9, 40, 22, 42, p["f"])
    for x in (8, 19):
        a.rect(x, 37, x + 4, 46, p["i"])
        for y in range(38, 46, 3):
            a.rect(x + 1, y, x + 3, y, p["f"])
    return a


def trailer():
    """flat trailer loaded with bales, 3 x 2 cells, hitches to the tractor's west side"""
    p = P[12]
    a = Art(48, 32)
    for k, (x, y) in enumerate(((5, 3), (21, 3), (5, 9), (21, 9))):
        bale(a, x, y, 16)
    a.rect(2, 21, 40, 21, p["a"]), a.rect(2, 22, 40, 24, p["b"]), a.rect(2, 25, 40, 25, p["c"])
    a.rect(41, 23, 47, 24, p["f"])
    for cx in (12, 30):
        wheel(a, cx, 26.5, 4.6, "LMD")
    return a


# =================================================================== hay
def bale(a, x, y, w=16):
    """square bale: 5 px of top, 7 of front, two strings"""
    p = P[12]
    for j in range(13):
        for i in range(w):
            if (i in (0, w - 1)) and j in (0, 12):
                continue
            c = "L" if j < 6 else "M"
            if j < 6 and hsh(x + i, j, 5) == 0:
                c = "M"
            if j >= 6 and hsh(x + i, j, 4) == 0:
                c = "D"
            if j == 6:
                c = "L"
            if i in (4, w - 5):
                c = "D"
            if j == 12 or (i == w - 1 and j > 5):
                c = "K"
            if j == 0 or (i == 0 and j <= 12):
                c = "D"
            a.put(x + i, y + j, p[c])


def bales(n=1):
    """one bale, 1 x 1; or a stack of three, 2 x 2"""
    if n == 1:
        a = Art(16, 16); bale(a, 0, 2); return a
    a = Art(32, 32)
    bale(a, 8, 6), bale(a, 0, 17), bale(a, 16, 17)
    return a


def round_bale():
    p = P[12]
    a = Art(32, 32)
    for y in range(5, 30):                                                  # the roll going back, then its near end
        for x in range(1, 31):
            u, v = (x + .5 - 12) / 11, (y + .5 - 18) / 11.2
            u2 = (x + .5 - 20) / 10.5
            if u * u + v * v <= 1:
                q = (u * u + v * v) ** .5
                c = "D" if int(q * 11 + .8) % 3 == 0 else "L" if u + v < .1 else "M"
                if q > .92:
                    c = "K" if u + v > 0 else "D"
                a.put(x, y, p[c])
            elif u2 * u2 + v * v <= 1 or (12 < x < 20 and abs(v) <= 1):
                c = "L" if v < -.55 else "M" if v < .35 else "D"
                if x % 6 == 0:
                    c = "D" if v < .35 else "K"
                if v > .88 or u2 * u2 + v * v > .9 and x > 20:
                    c = "K"
                a.put(x, y, p[c])
    return a


# =================================================================== buildings
def tin_roof(a, x0, x1, y0, y1, p, l="w", m="d", d="e", k="f"):
    for y in range(y0, y1 + 1):
        for x in range(x0, x1 + 1):
            c = (m, l, m, d)[x % 4]
            if y == y0:
                c = d
            if y == y0 + 1:
                c = l
            if y >= y1 - 1:
                c = d if y == y1 - 1 else k
            if (y - y0) % 11 == 10 and x % 4 != 3 and y < y1 - 2:
                c = d
            if x == x1:
                c = k
            if x == x0:
                c = d
            a.put(x, y, p[c])


def tool_shed():
    """3 x 4 cells: log-wood boards under a lean-to tin roof, door in the middle"""
    f, p = P[12], P[8]
    a = Art(48, 64)
    tin_roof(a, 0, 47, 6, 31, f)
    for y in range(32, 63):
        for x in range(2, 46):
            c = "D" if x % 8 == 7 else "L" if x % 8 == 0 else "M"
            if y < 35:
                c = "K"
            if hsh(x % 8, y % 8, 13) == 0 and c == "M":
                c = "D"
            if x in (2, 45) or y == 62:
                c = "K"
            a.put(x, y, p[c])
    a.rect(16, 38, 31, 62, p["K"]), a.rect(17, 39, 30, 61, p["D"])
    for x in range(17, 31):
        if x % 4 == 1:
            a.rect(x, 39, x, 61, p["K"])
    for y in (42, 56):
        a.rect(17, y, 30, y + 1, p["L"]), a.rect(17, y + 2, 30, y + 2, p["K"])
    for i in range(12):
        a.put(18 + i, 55 - i, p["L"]), a.put(19 + i, 55 - i, p["M"])
    a.rect(28, 49, 29, 50, p["x"])
    a.rect(5, 41, 13, 49, p["K"]), a.rect(6, 42, 12, 48, p["y"]), a.rect(9, 42, 9, 48, p["K"]), a.rect(6, 45, 12, 45, p["K"])
    a.put(7, 43, p["x"]), a.put(10, 43, p["x"])
    a.rows(34, 39, ".M....MM. .M...M..M .M...M..M .M....MM. .M....M.. .M....M.. .M....M.. .M....M.. xxx..xxx. xwx..x.x. xxy..x.x. .y...y.y.".replace("M", "d"), p)
    return a


def barn():
    """5 x 5 cells: red boards, white trim, a steel roof seen from above, doors in the middle"""
    p = P[12]
    a = Art(80, 80)
    tin_roof(a, 0, 79, 3, 36, p)
    a.rect(0, 2, 79, 4, p["w"]), a.rect(0, 5, 79, 5, p["f"])
    for y in range(37, 79):
        for x in range(3, 77):
            c = "c" if x % 8 == 7 else "a" if x % 8 == 0 else "b"
            if y < 40:
                c = "c"
            if x in (3, 76) or y == 78:
                c = "c"
            a.put(x, y, p[c])
    for x in (4, 73):
        a.rect(x, 40, x + 2, 77, p["w"]), a.rect(x + 2, 40, x + 2, 77, p["s"])
    # the loft hatch breaks the eave, as a small gable
    for y in range(18, 41):
        half = min(12, (y - 18) + 2)
        for x in range(40 - half, 40 + half):
            edge = min(x - 40 + half, 39 + half - x)
            c = "w" if edge < 2 else "c" if edge == 2 else "b" if (x % 8) < 7 else "c"
            if y > 28 and edge < 2:
                c = "w" if edge == 1 else "f"
            a.put(x, y, p[c])
    a.rect(34, 28, 45, 39, p["w"]), a.rect(35, 29, 44, 38, p["i"])
    a.rows(35, 33, "..LMMLLM.. .LLMLLMMD. LMLLMMLMDD MLMMLLMMDD LLMLMMLDMK MMDMDMDDKK", p)
    # big doors
    a.rect(24, 45, 55, 77, p["w"])
    for k in (0, 1):
        x0 = 26 + k * 15
        a.rect(x0, 47, x0 + 12, 77, p["b"]), a.rect(x0 + 12, 47, x0 + 12, 77, p["c"])
        for i in range(13):
            for j in (0, 1):
                a.put(x0 + i, 47 + i + j, p["w"]), a.put(x0 + 12 - i, 47 + i + j, p["w"])
                a.put(x0 + i, 64 + i + j, p["w"]), a.put(x0 + 12 - i, 64 + i + j, p["w"])
        a.rect(x0, 61, x0 + 12, 62, p["w"]), a.rect(x0, 63, x0 + 12, 63, p["s"])
    a.rect(39, 47, 40, 77, p["c"]), a.rect(24, 78, 55, 78, p["f"])
    for x in (10, 61):                                                      # windows, 10 x 10
        a.rect(x, 50, x + 9, 60, p["w"]), a.rect(x + 1, 51, x + 8, 59, p["y"]), a.rect(x + 1, 51, x + 8, 52, p["f"])
        a.rect(x + 4, 51, x + 4, 59, p["w"]), a.rect(x + 1, 55, x + 8, 55, p["w"]), a.put(x + 2, 53, p["x"]), a.put(x + 6, 53, p["x"])
    return a


def greenhouse():
    """3 x 4 cells: glass on a white frame, plants showing through"""
    p = P[9]
    a = Art(48, 64)
    for y in range(6, 62):
        for x in range(1, 47):
            c = "a"
            if y < 32:
                ins = max(0, (12 - y)) if y < 12 else 0
                if x < 1 + ins or x > 46 - ins:
                    continue
                if (x + y) % 16 in (3, 4, 5):
                    c = "w"
            else:
                lx, ly = x % 8, y - 47
                if 0 <= ly < 10 and abs(lx - 4) <= (1, 2, 3, 3, 3, 3, 3, 3, 3, 3)[ly]:
                    c = "x" if lx < 5 and ly % 4 < 2 else "y"
                    if (lx, ly) in ((3, 2), (5, 5)):
                        c = "e"
                if y < 35:
                    c = "b"
            a.put(x, y, p[c])
            if x % 8 == 0 or x in (1, 46) or y in (6, 7, 31, 47):
                a.put(x, y, p["w"])
            if y == 32 or (y >= 32 and x == 46):
                a.put(x, y, p["s"])
            if y > 56:
                a.put(x, y, p["M"] if y > 57 else p["L"])
            if y == 61:
                a.put(x, y, p["K"])
    a.rect(16, 38, 31, 61, p["w"]), a.rect(17, 39, 30, 60, p["b"]), a.rect(17, 50, 30, 50, p["w"])
    for i in range(6):
        a.put(19 + i, 46 - i, p["w"]), a.put(20 + i, 46 - i, p["a"]), a.put(19 + i, 57 - i, p["a"])
    a.rect(28, 51, 29, 52, p["c"]), a.rect(16, 61, 31, 61, p["s"])
    return a


# =================================================================== yard
def small():
    w, c, f = P[8], P[10], P[12]
    out = []

    def add(name, cells, rows, p, y=0, x=0):
        a = Art(*(16 * n for n in cells)); a.rows(x, y, rows, p); out.append((name, a))
    add("Rain butt", (1, 2), """
        ......yy......
        ......yy......
        ......yy......
        ......yy......
        ...KKKyyKKK...
        .KKLLMyyMMMKK.
        KLMbbbbbbbbMDK
        KLbbabbbbbbbDK
        KLMbbaaabbbMDK
        KKLLMMMMMMDDKK
        KLMMDMMMDMMDDK
        KLMMDMMMDMMDDK
        sssssssssscccc
        KLMMDMMMDMMDDK
        KLMMDMMMDMMDDK
        KLMMDMMMDMMDDK
        KLMMDMMMDMMDDK
        sssssssssscccc
        KLMMDMMMDMMDDK
        KLMMDMMMDMMDDK
        .KKDDDDDDDDKK.
        ...KKKKKKKK...""".replace("s", "a").replace("y", "c"), P[9], 9, 1)
    add("Wheelbarrow", (2, 1), """
        ......................LM..
        ..yyyyyyyyyyyyyyyyy.LMD...
        .yMMMMMMMMMMMMMMMMMLMD....
        .yMLMMDMMMLMMDMMMMLMD.....
        ..abbbbbbbbbbbbbbbbc......
        ..abbbbbbbbbbbbbbbc.......
        ...abbbbbbbbbbbbbc........
        ....abbbbbbbbbbbc.........
        .yyy.cccccccccccc.........
        yxxyyLLLLLLLLLLLMD........
        yxixy......KM...KM........
        yxxxy......KM...KM........
        .yyy.......KK...KK........""", w, 2, 3)
    a = Art(32, 32)                                                         # compost bay
    for y in range(8, 30):
        for x in range(1, 31):
            if y < 16:
                v = (x + .5 - 16) / 15
                if v * v + ((y - 16) / 8.5) ** 2 > 1:
                    continue
                a.put(x, y, c["KDKKDKcKbD"[hsh(x, y, 10)]])
            else:
                k = (y - 16) % 5
                a.put(x, y, c["LMMDK"[k]])
    for x in (0, 14, 28):
        a.rect(x, 12, x, 30, c["L"]), a.rect(x + 1, 12, x + 2, 30, c["M"]), a.rect(x + 3, 12, x + 3, 30, c["K"])
        a.rect(x, 11, x + 3, 11, c["L"])
    a.rows(7, 10, "ee.b ede. .f..", c), a.rows(20, 11, "ab. .bb .x.", c)
    out.append(("Compost bay", a))
    add("Spade and fork", (1, 2), """
        KLLK............
        K..K...KLLK.....
        KMMK...K..K.....
        .LM....KMMK.....
        .LM.....LM......
        .LM.....LM......
        .LM.....LM......
        .LM.....LM......
        .LM.....LM......
        .LM.....LM......
        .LM.....LM......
        .LM.....LM......
        yyyy....yy......
        ywxy..yxxxxy....
        ywxy..y.yy.y....
        ywxy..y.yy.y....
        ywxy..x.xx.x....
        ywxy..x.xx.x....
        .KKK...KKKKK....
        KDMDKKDMDMDKK...""", w, 11, 1)
    veg = {"Crate of tomatoes": ("x", "w", "K"), "Crate of cabbages": ("b", "a", "c"), "Crate of squash": ("e", "d", "f")}
    for n, (m, l, d) in veg.items():
        a = Art(16, 16)
        a.rect(0, 4, 15, 15, c["K"]), a.rect(1, 5, 14, 9, c["D"])
        for j in range(2):
            for i in range(3 + (j == 0)):
                a.rows(0 + i * 4 + j * 2, 2 + j * 3, ".mm. lmmd mmmd .dd.", {**c, "m": c[m], "l": c[l], "d": c[d]})
        for y in (9, 12):
            a.rect(1, y, 14, y, c["L"]), a.rect(1, y + 1, 14, y + 1, c["M"]), a.rect(1, y + 2, 14, y + 2, c["D"] if y < 12 else c["K"])
        a.rect(0, 5, 0, 15, c["L"]), a.rect(15, 5, 15, 15, c["K"])
        out.append((n, a))
    add("Sacks of seed", (1, 1), """
        ....K..........
        ..LLDL.........
        ..KKKK...K.....
        .LLLMMD.LDL....
        LLLLMMMDKKKK...
        LLccMMMDLLMMD..
        LcbbcMMLLLMMMD.
        LLccMMMLLccMMD.
        LLLMMMDLcbbcMD.
        LLMMMMDLLccMMD.
        LLMMMDDLLMMMMD.
        .MMMDDKLLMMMDD.
        ..KKKK.MMMMDDK.
        ........KKKKK..""", c, 1, 1)
    add("Milk churn", (1, 1), """
        ...yyyyy...
        ..ywwxxxy..
        ..yyyyyyy..
        ...ywxxy...
        ..ywwxxxy..
        .ywwwxxxxy.
        .ywwxxxxyy.
        .yyyyyyyyy.
        .ywwxxxxyy.
        .ywwxxxxyy.
        .ywwxxxxyy.
        .yyyyyyyyy.
        .ywwxxxxyy.
        ..yyyyyyy..""", w, 1, 2)
    add("Plot marker", (1, 1), """
        .KKKKKKKKKK.
        KLLLLLLLLLMK
        KLabLMMabMMK
        KLbcMMMbcMDK
        KLLMeeMMMMDK
        KMMMfMMMMDDK
        .KKKKKKKKKK.
        ....LMMK....
        ....LMMK....
        ....LMMK....
        ....KMDK....
        ..KKKDDKKK..""", c, 2, 2)
    add("Hand pump", (1, 2), """
        .....bb........
        ....abbc.......
        .....bc..iii...
        ....abbciii....
        ...abbbcci.....
        ...abbbc.......
        bbbbbbbc.......
        bcccbbbc.......
        bc.abbbc.......
        ....bbbc.......
        ....bbbc.......
        ....bbbc.......
        ....bbbc.......
        ....bbbc.......
        ...abbbcc......
        .xxxxxxxxxxx...
        xxwwwwwwwwxxy..
        xwxxxxxxxxxxy..
        yxxxxxxxxxxyy..
        yyyyyyyyyyyyy..""", w, 10, 1)
    return out


def fence(kind):
    """low allotment fence in the town's own wood. ew, ns, or a corner / gate; 1 cell each"""
    p = P[8]
    a = Art(16, 16)

    def post(x):
        a.rect(x, 2, x, 14, p["L"]), a.rect(x + 1, 2, x + 2, 14, p["M"]), a.rect(x + 3, 2, x + 3, 14, p["K"])
        a.rect(x, 1, x + 3, 1, p["L"]), a.rect(x, 15, x + 3, 15, p["K"]), a.rect(x, 3, x + 3, 3, p["D"])
    if kind in ("ew", "left", "right"):
        x0, x1 = (6 if kind == "left" else 0), (9 if kind == "right" else 15)
        for y in (5, 10):
            a.rect(x0, y, x1, y, p["L"]), a.rect(x0, y + 1, x1, y + 1, p["M"]), a.rect(x0, y + 2, x1, y + 2, p["K"])
    if kind == "ns":
        a.rect(6, 0, 6, 15, p["D"]), a.rect(7, 0, 7, 15, p["L"]), a.rect(8, 0, 8, 15, p["M"]), a.rect(9, 0, 9, 15, p["K"])
    post(6)
    return a


def fence_run(w, h):
    """a plot's fence, w x h cells, with a one-cell gap in the front for the way in"""
    a = Art(16 * w, 16 * h)
    for y in range(h):
        for x in range(w):
            if y in (0, h - 1):
                if y and x == w // 2:
                    continue
                k = "left" if x == 0 or (y and x == w // 2 + 1) else "right" if x == w - 1 or (y and x == w // 2 - 1) else "ew"
                a.blit(fence(k), 16 * x, 16 * y)
                if x in (0, w - 1) and y == 0:
                    a.rect(16 * x + 6, 15, 16 * x + 9, 15, P[8]["K"])
            elif x in (0, w - 1):
                a.blit(fence("ns"), 16 * x, 16 * y)
    return a
