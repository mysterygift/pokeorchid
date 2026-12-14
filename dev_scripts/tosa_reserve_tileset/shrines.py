"""Round 3, V1: shrines for four places. Small ones are 1x2 (and 2x2), large ones 5x5 with a one-cell door in the middle of
row 4 and steps in row 5. All in 3/4 view: the whole roof or terrace top is drawn, then the front below it.

One existing palette per 8x8 tile:  falls 8 (reserve)   forest 2 over 3   desert 5   volcano 1
"""
from props import Art, depth

F8 = dict(stone=[(230, 230, 205), (222, 222, 180), (189, 189, 156), (164, 156, 131), (131, 131, 90), (65, 74, 106)],
          roof=[(189, 230, 222), (148, 213, 197), (98, 172, 180), (98, 148, 123), (65, 74, 106)],
          wall=[(230, 230, 205), (222, 222, 180), (189, 189, 156), (131, 131, 90)], post=[(164, 156, 131), (131, 131, 90), (65, 74, 106)],
          void=(41, 49, 90), glow=[(230, 230, 205), (115, 189, 246), (98, 172, 238)], rope=[(230, 230, 205), (189, 189, 156), (131, 131, 90)],
          paper=(230, 230, 205), moss=[(148, 213, 197), (115, 197, 164), (98, 148, 123)])
F2 = dict(stone=[(213, 213, 213), (189, 189, 189), (164, 164, 164), (131, 131, 139), (98, 65, 82), (65, 49, 65)],
          roof=[(180, 255, 131), (131, 197, 98), (57, 139, 49), (57, 82, 0), (65, 57, 49)],
          wall=[(255, 197, 148), (222, 148, 115), (164, 98, 90), (106, 90, 90)], post=[(222, 148, 115), (164, 98, 90), (65, 57, 49)],
          void=(65, 57, 49), glow=[(255, 197, 148), (222, 106, 98), (205, 65, 82)], rope=[(255, 197, 148), (222, 148, 115), (106, 90, 90)],
          paper=(164, 213, 197), moss=[(164, 213, 197), (115, 197, 164), (65, 180, 131)])
F5 = dict(stone=[(238, 230, 164), (222, 205, 131), (213, 180, 106), (205, 156, 82), (98, 98, 123), (65, 74, 106)],
          roof=[(238, 230, 164), (222, 205, 131), (213, 180, 106), (205, 156, 82), (98, 98, 123)],
          wall=[(238, 230, 164), (222, 205, 131), (213, 180, 106), (205, 156, 82)], post=[(222, 205, 131), (205, 156, 82), (98, 98, 123)],
          void=(65, 74, 106), glow=[(255, 255, 255), (115, 189, 246), (98, 172, 238)], rope=[(255, 255, 255), (189, 205, 230), (131, 131, 139)],
          paper=(255, 255, 255), moss=[(115, 189, 246), (115, 197, 164), (98, 172, 238)])
F1 = dict(stone=[(156, 180, 222), (131, 131, 139), (98, 98, 123), (65, 74, 106), (65, 74, 106), (41, 49, 90)],
          roof=[(238, 148, 115), (222, 106, 98), (205, 65, 82), (65, 74, 106), (41, 49, 90)],
          wall=[(156, 180, 222), (131, 131, 139), (98, 98, 123), (65, 74, 106)], post=[(222, 106, 98), (205, 65, 82), (41, 49, 90)],
          void=(41, 49, 90), glow=[(255, 255, 255), (255, 189, 131), (238, 148, 115)], rope=[(255, 189, 131), (238, 148, 115), (205, 65, 82)],
          paper=(222, 230, 238), moss=[(255, 189, 131), (238, 148, 115), (205, 65, 82)])
F10 = dict(F2, paper=(246, 230, 172), joint=(57, 82, 0), stone=[(172, 197, 230), (156, 164, 189), (131, 131, 139), (98, 65, 82), (98, 65, 82), (98, 65, 82)],
           roof=[(180, 255, 131), (131, 197, 98), (57, 139, 49), (57, 82, 0), (98, 65, 82)], void=(98, 65, 82),
           glow=[(246, 230, 172), (222, 180, 164), (189, 148, 139)], moss=[(180, 255, 131), (131, 197, 98), (57, 139, 49), (57, 82, 0)])
F8B = dict(F8, stone=[(222, 222, 180), (189, 189, 156), (164, 156, 131), (131, 131, 90), (115, 115, 123), (65, 74, 106)],
           rope=[(230, 230, 205), (222, 222, 180), (65, 74, 106)])
SHADE = {"falls": (98, 148, 123), "forest": (24, 164, 106), "desert": (205, 156, 82)}
SETS = {"falls": F8, "forest": F2, "desert": F5, "volcano": F1}


def keys(c):
    k = {str(i + 1): v for i, v in enumerate(c["stone"])}
    k.update(zip("rstuU", c["roof"])); k.update(zip("abcd", c["wall"])); k.update(zip("efh", c["post"]))
    k.update(zip("GHI", c["glow"])); k.update(zip("wvy", c["rope"])); k.update(zip("mno", c["moss"]))
    k.update(x=c["void"], P=c["paper"])
    return k


def cast(a, col, rows=10, reach=2):
    """a narrow shadow on the ground to the right of the base"""
    last = max(y for y in range(a.h) if any(a.px[y]))
    for y in range(max(0, last - rows), last + 1):
        xs = [x for x in range(a.w) if a.px[y][x]]
        if xs:
            for i in range(1, reach + 1 - (y < last - rows + 2) - (y == last)):
                if a.get(max(xs) + i, y) is None:
                    a.put(max(xs) + i, y, col)
    return a


def sand_edge(a):
    """sandstone on sand: a darker edge all round, or the pale top melts into the ground"""
    q = F5["stone"]; px = [r[:] for r in a.px]
    for y in range(a.h):
        for x in range(a.w):
            if px[y][x] in q[:3]:
                n = [(x + i, y + j) for i, j in ((-1, 0), (1, 0), (0, -1), (0, 1))]
                if any(not (0 <= u < a.w and 0 <= v < a.h) or px[v][u] is None for u, v in n):
                    a.put(x, y, q[3])
    return a


def dome(a, x0, y0, w, h, c):
    """a round dome seen from above and in front: lit from the top left"""
    q, m = c["stone"], depth.oval(w, h)
    edge = depth.ring(m)
    for x, y in m:
        u, v = (x + .5) / w * 2 - 1, (y + .5) / h * 2 - 1
        k = ((u + .42) ** 2 + (v + .5) ** 2) ** .5
        col = q[0] if k < .52 else q[1] if k < .98 else q[2] if k < 1.36 else q[3]
        if (x, y) in edge:
            col = q[1] if k < .75 else q[2] if k < 1.1 else q[4] if v > .3 else q[3]
        a.put(x0 + x, y0 + y, col)


def draw(a, x0, y0, text, c):
    k = keys(c)
    for y, r in enumerate(text.split()):
        for x, ch in enumerate(r):
            if ch != ".":
                a.put(x0 + x, y0 + y, k[ch])
    return a


EMBLEM = {"falls": "...H...\n...H...\n..HIH..\n..HIH..\n.HGIIH.\n.HIIIH.\n..HHH..", "forest": "...u...\n..usu..\n.ustsu.\nuststsu\n.uttsu.\n..uhu..\n...h...",
          "desert": "..H.H..\n.HIIIH.\nHIGGIIH\n.IGIII.\nHIIIIIH\n.HIIIH.\n..H.H..", "volcano": "...G...\n.H.HG..\n.HHHH.H\nHHGHHHH\nHGGGHHu\nuHGGHHu\n.uuuuu."}


# =================================================================== roofs, plinths, steps
def hip_roof(a, x0, y0, w, h, c, inset, back=5, lift=2, rib=4, flat=1.35, cap=True):
    """a whole hipped roof: strip of back slope, ridge, long front slope and both ends; eaves sweep up at the corners"""
    r, s, t, u, ink = c["roof"]
    ry, ey = back, h - 4
    up = lambda x: max(0, lift - min(x, w - 1 - x) // 3)  # noqa: E731
    for y in range(h):
        k = 0 if y <= ry else (y - ry) / (ey - ry)
        hl = inset * (1 - min(1, k)) ** flat if y >= ry else inset - (ry - y) * inset / (ry + 2) * 0.6
        for x in range(w):
            e = ey - up(x)
            if y > e + 3 or y < 0 or (y == 0 and min(x, w - 1 - x) < 2):
                continue
            side = x < hl - 1 or x > w - hl
            if y > e:
                col = (r, t, ink)[y - e - 1]
                if x > w - 4 and y == e + 1:
                    col = t
            elif y < ry and not side:
                col = t if (x - w // 2) % rib else u
            elif x < hl - 1:
                col = (r, s, s, s)[(y - int(x * .3)) % 4] if x else t
            elif x > w - hl:
                col = (t, t, t, u)[(y - int((w - x) * .3)) % 4] if x < w - 1 else u
            elif abs(x - hl) < 1.6 or abs(x - (w - 1 - hl)) < 1.6:
                col = r if x < w / 2 else s
            else:
                d = (x - w // 2) % rib
                col = t if d == rib - 1 else s
                if d == 0 and (y - ry) < (ey - ry) * .55 or d == 1 and y > ey - 3:
                    col = r
                if y == ry + 3:
                    col = u
            a.put(x0 + x, y0 + y, col)
    if cap:
        l0, l1 = x0 + int(inset) - 3, x0 + w - 1 - int(inset) + 3
        for x in range(l0, l1 + 1):
            for j, col in enumerate((t, r, s, t, ink)):
                if j in (0, 4) and x in (l0, l1):
                    continue
                a.put(x, y0 + ry - 3 + j, col if x not in (l0, l1) else t)
        for x in (l0, l1 - 2):                              # end tiles stand a little proud
            for j, row in enumerate((".t.", "trs", "tst", "ttu", "uuu")):
                for i, ch in enumerate(row):
                    if ch != ".":
                        a.put(x + i, y0 + ry - 4 + j, dict(r=r, s=s, t=t, u=u)[ch])


def plinth(a, x0, y0, w, top, face, c):
    """stone base: top px of its upper face, then face px of front"""
    q = c["stone"]
    for y in range(top + face):
        for x in range(w):
            if y in (0, top + face - 1) and x in (0, w - 1):
                continue
            if y < top:
                col = q[0] if y == 0 or x == 0 else q[2] if x == w - 1 else q[1]
            elif y == top:
                col = q[0] if x < w - 2 else q[1]
            elif y == top + face - 1:
                col = q[5]
            else:
                v = y - top
                off = 8 if v > face // 2 else 0
                col = q[3] if v == face // 2 or (x0 + x + off) % 16 == 15 else q[2]
                if x == 0:
                    col = q[1]
                if x >= w - 2:
                    col = q[4]
            a.put(x0 + x, y0 + y, col)


def steps(a, x0, y0, w, h, c, n=3, rail=True):
    """a straight flight seen from the front: a lit tread and a darker riser for each step"""
    q = c["stone"]
    for y in range(h):
        v = y % n
        for x in range(w):
            col = q[0] if v == 0 else q[1] if v < n - 1 else q[3]
            if x == w - 1:
                col = q[3] if v < n - 1 else q[4]
            a.put(x0 + x, y0 + y, col)
        if rail:
            for x, col in ((-2, q[1]), (-1, q[3]), (w, q[1]), (w + 1, q[4])):
                a.put(x0 + x, y0 + y, col if y < h - 1 else q[5])
    for x in range(w):
        a.put(x0 + x, y0 + h - 1, q[5])


def rope(a, x0, x1, y, c, papers=3):
    """a sagging straw rope with folded paper strips"""
    w, v, d = c["rope"]
    n = x1 - x0
    for x in range(x0, x1 + 1):
        k = (x - x0) / n
        s = int(round(4 * k * (1 - k) * 2))
        b = (x - x0) % 3
        a.put(x, y + s, (w, w, v)[b]), a.put(x, y + s + 1, (v, w, v)[b]), a.put(x, y + s + 2, d)
    for i in range(papers):
        x = x0 + int((i + 1) * n / (papers + 1)); s = y + 4 + (1 if papers == 1 or 0 < i < papers - 1 else 0)
        for j, (p0, p1) in enumerate(((0, 1), (0, 1), (1, 2), (1, 2), (0, 1))):
            a.put(x + p0, s + j, c["paper"]), a.put(x + p1, s + j, c["paper"])


# =================================================================== small shrines
def hokora(kind, w=16):
    """a little house on a stone block: 16 or 32 px wide, 32 tall"""
    c, a = SETS[kind], Art(w, 32)
    b, p = c["wall"], c["post"]
    plinth(a, 1 if w == 16 else 2, 24, w - (2 if w == 16 else 4), 3, 5, c)
    x0, x1 = (3, 12) if w == 16 else (5, 26)
    for y in range(13, 24):
        for x in range(x0, x1 + 1):
            col = p[0] if x == x0 else p[2] if x == x1 else p[1] if x in (x0 + 1, x1 - 1) else b[1]
            if y < 16:
                col = b[3] if p[2] != col else col
            a.put(x, y, col)
    dx0, dx1 = (6, 9) if w == 16 else (11, 20)
    for y in range(15, 24):
        for x in range(dx0, dx1 + 1):
            a.put(x, y, c["void"])
        a.put(dx0 - 1, y, b[3]), a.put(dx1 + 1, y, b[2])
    if w == 16:
        for x, y, i in ((7, 20, 0), (8, 20, 1), (7, 21, 1), (8, 21, 2), (7, 22, 1), (8, 22, 2)):
            a.put(x, y, c["glow"][i])
        hip_roof(a, 0, 0, 16, 16, c, 3, 4, 1, 3)
    else:
        for y in range(20, 24):                             # altar with one offering
            for x in range(13, 19):
                a.put(x, y, b[0] if y == 20 else b[2] if x < 18 else b[3])
        draw(a, 14, 16, ".GG.\nGGHH\nGHHI\n.HI.", c)
        hip_roof(a, 0, 0, 32, 17, c, 6, 4, 2, 4)
        rope(a, 7, 24, 15, c, 0)
    return cast(a, SHADE[kind]) if kind in SHADE and kind != "forest" else a


LANTERN = """
.......rr.......
......rsst......
.....rsssst.....
...rrssssttt....
.rrssssssttttt..
rssssssssttttttu
usssssstttttttuU
.UUuuuuuuuuuuU..
...4xxxxxxxx5...
...2xGGxxGHx5...
...2xGHxxHHx5...
...2xHHxxHIx5...
...2xxxxxxxx5...
..122222222335..
..455555555556..
....122233345...
.....122345.....
.....122345.....
.....123345.....
.....122345.....
.....122445.....
.....122345.....
.....122345.....
....12222345....
...1222233345...
..122222233345..
.11111111122234.
.22222222233345.
.23322223322345.
.34444444444556.
..666666666666..
................"""


def lantern(kind):
    c = dict(SETS[kind])
    if kind == "forest":                                    # stone and leaf greens together: palette 10
        c = F10
    if kind == "volcano":
        c["roof"] = [(156, 180, 222), (131, 131, 139), (98, 98, 123), (65, 74, 106), (41, 49, 90)]
    return draw(Art(16, 32), 0, 0, LANTERN, c)


STONE = """
................
......3333......
....33111234....
...3111122234...
...3111122234...
..311112222334..
..311122222334..
..311122222334..
.31112222222334.
.31112222222344.
wvwwvwwvwwvwwvwv
vwvvwvvwvvwvvwvy
yyPPyyyPPyyyPPyy
.3PP12.PP223PP4.
.31PP22.PP223PP.
.31PP22.PP223PP.
.31PP222PP2233P.
3111222222233344
3112222222223344
3112222222223345
3112222232223345
3112222332233345
3122223322233445
3122222222333445
3222222222334455
4322222233344455
.mmnn33334445mn.
mnnnnommmnonnnno
nonnonnnonnonono
.ooo..oo.oo.oo..
................
................""".replace("12.PP", "122PP").replace("22.PP", "222PP")


def standing_stone(kind="falls"):
    return cast(draw(Art(16, 32), 0, 0, STONE, F8B), SHADE["falls"])


STUMP = """
................
......mn........
....mnnnno......
...mnsrsno.nn...
..rsssrsstnnto..
.rssrsssstttttu.
rsssssrsstsstttu
ussrssssttttttuU
.ussstttttttuuU.
..Uuttuutuuuud..
...abbccccbccd..
...abcccccbbcd..
...abchhhhcbcd..
...abhxxxxhbcd..
...bhxxxxxxhcd..
...bhxxGHxxhcd..
...bhxxHHxxhcd..
...bhxbbbbxhcd..
...bhxcccchhcd..
...bbhxxxxhbcd..
...abbccccbbcd..
..abbcbbbccbccd.
..abccbbcccbccd.
.abbccbbcccbbccd
abbcdabbccdabccd
bcdh.abccdh.bcdh
.hh..bcddh...hh.
......hhh.......
................
................
................
................"""


def stump_shrine(kind="forest"):
    """a hollow trunk with a moss cap, an offering inside"""
    return draw(Art(16, 32), 0, 4, STUMP[:STUMP.rindex("......hhh")] + "......hhh.......", SETS[kind])


NICHE = """
.......12.......
......1223......
.....311233.....
....31122234....
...3112222334...
...3112222334...
..311222223344..
..312222233344..
..322222333445..
.11111111111124.
.22222222222234.
.HIHIHIHIHIHIH4.
.12222222222234.
.1223xxxxxx3234.
.123xxxxxxxx334.
.123xxxGHxxx334.
.123xxxHIxxx334.
.123xx1113xx334.
.123xx2234xx334.
.123xx2234xx334.
.222x122234x334.
1111111111111124
2222222222222234
3333333333333345
.22232222322234.
.22232222322234.
.33333333333344.
.23222232223234.
.23222232223234.
.55555555555556.
..66666666666...
................"""
OBELISK = """
.......1........
......113.......
.....11233......
.....11233......
.....33444......
.....12233......
....1122334.....
....12HH334.....
....1HIIH34.....
....1HGIH34.....
....12HH334.....
....1222334.....
....1222334.....
...112222334....
...1244442334...
...1222222334...
...1224423334...
...1222222334...
...1244222334...
...1222222334...
..11222222333...
..12244442333...
..12222222333...
..12222222334...
.111111111122...
.222222222223...
.111111111112234
.22222222222234.
.22322223222334.
.33333333333344.
.55555555555556.
................"""
OBELISK = OBELISK.replace(".111111111122...\n.222222222223...\n.111111111112234", ".11111111111124.\n.12222222222234.\n.12222222222234.")
IDOL = """
...11....11.....
...123..1234....
...1223122234...
...1222222234...
..112222222234..
..122222222334..
..12xx222xx334..
..12xG222xG334..
..122222222334..
..112244422334..
...1122222334...
....12222334....
..HIHIHIHIHIHI..
..1122222223334.
.11222222223334.
.12222111223334.
.12221HH1223334.
.1222HGIH223334.
.12222HH2223334.
.12222222233344.
.11222222333344.
..122222233334..
..111223311234..
.11223342223345.
1111111111111124
2222222222222234
3333333333333345
.22232222322234.
.22232222322234.
.33333333333344.
.55555555555556.
................"""
BRAZIER = """
.......G........
......GH...H....
...H..GHH.HH....
...HGHGHHGHs....
..sHGGGHHGHHs...
..sHGGGGGHHst...
..tsHGGGHHsst...
.3tssHHHssstt44.
31tttssssstttt45
3122tttttttt2345
.31222222222345.
.43222222333445.
..444333344455..
...5544445556...
.....122345.....
.....122345.....
......1345......
......1345......
.....122345.....
.....122345.....
....12222345....
....H222234H....
...12H2223H45...
...122H33H345...
..1222HssH3345..
.11111111111124.
.22222222222234.
.2232222s222334.
.2232H2s2H22334.
.333HtHtHtH3344.
.66666666666666.
................"""
FANG = """
.......12.......
......1123......
......1223......
.....112234.....
.....122234.....
.....12H334.....
....112H2334....
....12Hs2334....
....12Ht2334....
...1122Hs2334...
...12222Ht334...
...122222H334...
...1222H2s344...
..1122Hs2t3344..
..122Hst2H3344..
..122Ht22sH344..
..1222H222t334..
..12222H22H344..
wvwwvwwvwwvwwvwv
vwvvwvvwvvwvvwvy
yyPPyyyPPyyyPPyy
.1PP222PP223PP4.
.12PP222PP223PP.
.12PP222PP223PP.
.12PPHs2PPs23PP.
11222tH2H2t23345
122H22sHt2H33345
12HtH22H2Hts3445
.2s2tH2s2tH3345.
1223322332334456
344555444555666.
.6666..66666....""".replace("344555444555666.", "3445554445556665")
TEXT = {"niche": NICHE, "obelisk": OBELISK, "idol": IDOL, "brazier": BRAZIER, "fang": FANG}


def small(name, kind):
    a = draw(Art(16, 32), 0, 0, TEXT[name], SETS[kind])
    a = sand_edge(a) if kind == "desert" else a
    return cast(a, SHADE[kind]) if kind in SHADE else a


SMALL = {"falls": [("hokora", lambda: hokora("falls")), ("lantern", lambda: lantern("falls")), ("roped stone", standing_stone), ("wide", lambda: hokora("falls", 32))],
         "forest": [("hokora", lambda: hokora("forest")), ("lantern", lambda: lantern("forest")), ("hollow trunk", stump_shrine), ("wide", lambda: hokora("forest", 32))],
         "desert": [("domed niche", lambda: small("niche", "desert")), ("obelisk", lambda: small("obelisk", "desert")), ("idol", lambda: small("idol", "desert")), ("wide", lambda: desert_wide())],
         "volcano": [("hokora", lambda: hokora("volcano")), ("fire bowl", lambda: small("brazier", "volcano")), ("cracked fang", lambda: small("fang", "volcano")), ("wide", lambda: hokora("volcano", 32))]}


def desert_wide():
    """a low chapel, two columns and a flat roof seen from above"""
    c, a = F5, Art(32, 32)
    q, g = c["stone"], c["glow"]
    plinth(a, 1, 21, 30, 3, 8, c)
    for y in range(12, 23):
        for x in range(4, 28):
            a.put(x, y, q[4] if y < 14 else q[3] if x > 25 else q[2])
    for y in range(13, 23):
        for x in range(12, 20):
            a.put(x, y, c["void"])
    for x0 in (4, 9, 20, 25):
        for y in range(12, 23):
            for i, col in enumerate((q[0], q[1], q[3])):
                a.put(x0 + i, y, col)
        for i in range(-1, 4):
            a.put(x0 + i, 22, q[2]), a.put(x0 + i, 12, q[3])
    draw(a, 13, 15, "..GH..\n.GHHI.\n.HHII.\n..HI..\n.1112.\n122223\n122223", c)
    for y in range(0, 9):                                   # roof: top face, parapet, then a blue band on the front edge
        for x in range(2, 30):
            rim = y in (0, 7, 8) or x in (2, 3, 28, 29)
            a.put(x, y, (q[0] if y == 0 or x == 2 else q[1]) if rim else q[3] if y == 1 or x == 4 else q[2])
    for x in range(1, 31):
        a.put(x, 8, q[0]), a.put(x, 9, g[1] if x % 4 < 2 else g[2]), a.put(x, 10, q[2]), a.put(x, 11, q[4])
    return cast(sand_edge(a), SHADE["desert"])


# =================================================================== large shrines, 80 x 80
def hall(kind):
    """hip-roofed hall on a stone platform"""
    c, a = SETS[kind], Art(80, 80)
    b, p, q = c["wall"], c["post"], c["stone"]
    plinth(a, 2, 60, 76, 8, 11, c)
    for y in range(42, 64):
        for x in range(8, 72):
            col = b[1]
            if kind == "forest":
                col = b[2] if (x - 8) % 5 == 4 else b[1]
            elif (y - 42) % 8 == 7:
                col = b[2]
            if y > 60:
                col = b[2] if y < 63 else b[3]
            a.put(x, y, col)
    for x0 in (8, 20, 29, 48, 57, 69):                      # posts
        for y in range(42, 64):
            for i, col in enumerate(p):
                a.put(x0 + i, y, col)
    for x0 in (12, 60):                                     # round windows low on the wall
        for x, y in depth.oval(8, 8):
            edge = (x, y) in depth.ring(depth.oval(8, 8))
            a.put(x0 + x, 50 + y, p[1] if edge else c["void"])
        for j in range(1, 7):
            a.put(x0 + 3, 50 + j, p[1]), a.put(x0 + 4, 50 + j, p[0])
    for y in range(46, 64):                                 # doorway, one cell
        for x in range(32, 48):
            a.put(x, y, c["void"])
    for y in range(48, 64):                                 # two leaves, closed
        for x0 in (33, 40):
            for i in range(7):
                a.put(x0 + i, y, b[2] if (x0 + i) in (33, 46) or (y - 48) % 6 == 5 else b[0] if i == (1 if x0 == 33 else 0) else b[1])
        a.put(39, y, b[3])
    for x in (37, 38, 41, 42):
        a.put(x, 56, c["void"]), a.put(x, 57, b[3])
    for x in range(8, 72):                                  # eave shadow
        for y in (42, 43, 44):
            a.put(x, y, b[3] if y < 44 or x % 2 == 0 else a.get(x, y))
    hip_roof(a, 0, 1, 80, 45, c, 19, 6, 4, 4)
    # gable over the door
    r, s, t, u, ink = c["roof"]
    for y in range(16):
        half = int(1 + y * 1.15)
        for x in range(-half - 3, half + 4):
            X, Y = 40 + x - (x < 0), 29 + y
            d = half + 3 - abs(x)
            a.put(X, Y, u if d == 0 else r if d == 1 else s if d == 2 else u if d == 3 else b[1])
    for x in range(22, 58):
        a.put(x, 45, u if a.get(x, 45) != ink else ink)
    for dx in (0, 1):
        for y in range(27, 31):
            a.put(39 + dx, y, r if dx == 0 else s)
    draw(a, 36, 36, EMBLEM[kind], c)
    rope(a, 31, 48, 46, c, 3)
    steps(a, 32, 64, 16, 16, c, 4)
    if kind == "forest":
        for x, y, m in ((14, 18, "..mm.\n.mnnm\nnnnoo\n.oo.."), (58, 30, ".mmm..\nmnnnm.\nnnonoo\n.oo..."), (8, 33, ".mm.\nmnno\n.oo.")):
            k = dict(m=(164, 213, 197), n=(115, 197, 164), o=(65, 180, 131))
            for j, row in enumerate(m.split()):
                for i, ch in enumerate(row):
                    if ch != ".":
                        a.put(x + i, y + j, k[ch])
        for x0 in (19, 57):                                 # crossed finials
            draw(a, x0, 0, "e...f\n.e.f.\n..e..\n.f.e.\nf...e", c)
    return a if kind == "volcano" else cast(a, (65, 180, 131) if kind == "forest" else SHADE[kind])


def slab_box(a, x0, y0, w, d, h, c, joints=True):
    """a stone terrace: top face d px deep, front h px high"""
    q = c["stone"]
    for y in range(d + h):
        for x in range(w):
            if (x in (0, w - 1)) and y in (0, d + h - 1):
                continue
            if y < d:
                col = q[0] if c is F5 else q[1]
                if joints and y == d - 2:
                    col = q[0] if x % 8 > 1 else q[1]
                if y == 0 or x == 0:
                    col = q[2] if c is F5 else q[0]
                if x == w - 1:
                    col = q[2]
            else:
                v = y - d
                col = q[0] if v == 0 else q[2]
                row = (v - 1) // 4
                if v and ((v - 1) % 4 == 3 or (x0 + x + row * 4) % 8 == 7):
                    col = c.get("joint", q[3])
                if x == 0:
                    col = q[1]
                if x > w - 3:
                    col = q[3] if x == w - 2 else q[4]
                if v == h - 1:
                    col = q[5]
            a.put(x0 + x, y0 + y, col)


def temple(kind, dome_on=True):
    """stepped temple: two terraces and a chamber, a flight of steps up the middle"""
    c = F10 if kind == "forest" else SETS[kind]; a = Art(80, 80); q = c["stone"]
    slab_box(a, 0, 22, 80, 47, 11, c)
    slab_box(a, 10, 9, 60, 36, 11, c)
    for x in range(10, 72):                                 # contact shade under the second terrace and the chamber
        for y in (56, 57, 58):
            if x - 10 >= (y - 56) and a.get(x, y):
                a.put(x, y, q[3] if y == 56 else q[2])
    for y in range(24, 56):                                 # and down its right side
        for x in (70, 71):
            if a.get(x, y) and y > 22 + x - 68:
                a.put(x, y, q[2])
    slab_box(a, 24, 1, 32, 13, 18, c, False)
    for x in range(24, 58):
        a.put(x, 32, q[3]), a.put(x, 33, q[2]), a.put(x, 34, q[2])
    for y in range(13, 32):
        a.put(56, y, q[2]), a.put(57, y, q[2])
    # cornice and doorway
    for x in range(23, 57):
        a.put(x, 13, q[0] if x < 55 else q[1]), a.put(x, 14, q[1] if x < 55 else q[3]), a.put(x, 15, q[4])
    for y in range(17, 32):
        for x in range(32, 48):
            edge = x in (32, 33, 46, 47) or y < 19
            a.put(x, y, (q[1] if x < 40 else q[3]) if edge else c["void"])
    for y in range(19, 21):
        for x in range(34, 46):
            a.put(x, y, q[5])
    steps(a, 32, 32, 16, 14, c, 3); steps(a, 32, 45, 16, 11, c, 3)
    steps(a, 32, 56, 16, 13, c, 3); steps(a, 32, 68, 16, 12, c, 3)
    hi, g1, g2 = c["glow"]
    if kind in ("falls", "volcano"):                        # water or lava runs down channels either side of the steps
        lava = kind == "volcano"
        L = ((255, 189, 131), (238, 148, 115), (222, 106, 98), (205, 65, 82)) if lava else ((230, 230, 205), (189, 230, 222), (115, 189, 246), (98, 172, 238))
        for x0 in (16, 58):
            for y in range(36, 80):
                fall = 45 <= y < 56 or 69 <= y
                for i in range(-1, 7):
                    if i in (-1, 6):
                        a.put(x0 + i, y, q[4] if i < 0 else q[0]) if y < 79 else None
                        continue
                    if fall:
                        col = L[(2, 1, 2, 3, 1, 2)[i]]
                    else:
                        col = L[3] if i == 0 or y < 38 else L[1] if y % 8 == (3 if i < 3 else 4) and i not in (2, 5) else L[2]
                    if y in (45, 69):
                        col = L[0]
                    if y in (55, 79, 78):
                        col = L[0] if (i + y) % 3 else L[1]
                    a.put(x0 + i, y, col)
            for i in range(-1, 7):
                a.put(x0 + i, 35, q[4])
        for x, y in depth.oval(20, 9):                      # the pool on the roof
            m = depth.oval(20, 9); e = (x, y) in depth.ring(m)
            a.put(30 + x, 3 + y, (q[4] if y < 5 else q[0]) if e else L[3] if y < 3 else L[1] if (x - y * 2) % 10 in (0, 1, 2) and y in (4, 6) else L[2])
    if kind == "desert":
        for x in range(11, 69):                             # blue bands, a sun over the door
            if not 29 < x < 50:
                a.put(x, 49, g1 if x % 4 < 2 else g2), a.put(x, 50, g2 if x % 4 < 2 else g1)
        for x in range(1, 78):
            if not 29 < x < 50:
                a.put(x, 73, g1 if x % 4 < 2 else g2), a.put(x, 74, g2 if x % 4 < 2 else g1)
        if dome_on:
            dome(a, 29, 0, 22, 13, c)
        for x0 in (14, 60):                                 # small pillars on the first terrace
            draw(a, x0, 32, "..12..\n.1123.\n.12H3.\n.1HI3.\n.12H3.\n.1223.\n.1223.\n.1234.\n112233\n122334\n.5555.", c)
    if kind == "forest":
        def ivy(x, y, n, seed):
            m = c["moss"]; w = x
            for j in range(n):
                w += (0, 1, 0, -1, 0, -1, 1)[(j + seed) % 7]
                for i, col in ((0, m[1]), (1, m[2])):
                    a.put(w + i, y + j, col)
                if j % 3 == seed % 3:
                    a.put(w - 1, y + j, m[0]), a.put(w - 1, y + j + 1, m[1])
                if j % 4 == 1:
                    a.put(w + 2, y + j, m[1]), a.put(w + 2, y + j + 1, m[2])

        def moss(x, y, w, h):
            m = c["moss"]
            for i, j in depth.oval(w, h):
                k = (i * 3 + j * 5) % 7
                a.put(x + i, y + j, m[0] if j < h / 3 and k < 5 else m[2] if j > h * .7 or k == 6 else m[1])
        for v in ((4, 60, 18, 8), (60, 38, 9, 6), (12, 34, 10, 9), (64, 62, 14, 6), (25, 2, 12, 5), (49, 8, 6, 5), (50, 24, 5, 3)):
            moss(*v)
        for v in ((6, 67, 11, 0), (12, 67, 8, 3), (19, 66, 10, 5), (15, 42, 12, 2), (62, 43, 12, 1), (66, 43, 8, 4), (68, 67, 10, 3), (75, 66, 12, 1), (26, 6, 20, 2), (52, 12, 15, 4), (57, 66, 9, 6)):
            ivy(*v)
    if kind == "desert":
        sand_edge(a)
    return cast(a, (57, 139, 49) if kind == "forest" else SHADE[kind], 10) if kind != "volcano" else a


def desert_hall():
    """flat-roofed temple with a dome and four columns"""
    c, a = F5, Art(80, 80); q, g = c["stone"], c["glow"]
    plinth(a, 2, 60, 76, 8, 11, c)
    for y in range(40, 64):
        for x in range(7, 73):
            v = y - 40
            col = q[4] if v < 3 else q[2]
            if v >= 3 and ((v - 3) % 6 == 5 or (x + (v - 3) // 6 * 8) % 16 == 15):
                col = q[3]
            if x > 70:
                col = q[4] if x == 72 else q[3]
            a.put(x, y, col)
    for y in range(45, 64):                                 # doorway with a stepped frame
        for x in range(30, 50):
            e = min(x - 30, 49 - x)
            a.put(x, y, (q[0], q[1], q[3])[e] if e < 3 and x < 40 else (q[3], q[2], q[4])[e] if e < 3 else q[4] if y < 48 else c["void"])
    for x in range(31, 49):
        a.put(x, 44, q[0])
    for x0 in (9, 20, 54, 65):                              # columns stand forward of the wall
        for y in range(41, 66):
            for i, col in enumerate((q[1], q[0], q[1], q[2], q[2], q[3])):
                a.put(x0 + i, y, col if y > 42 else q[3])
            a.put(x0 + 6, y, q[4])
        for i in range(-1, 8):
            a.put(x0 + i, 43, q[0]), a.put(x0 + i, 44, q[3]), a.put(x0 + i, 64, q[1]), a.put(x0 + i, 65, q[3]), a.put(x0 + i, 66, q[4])
    for y in range(2, 33):                                  # roof: parapet, sunk floor
        for x in range(3, 77):
            e = min(x - 3, 76 - x, y - 2, 32 - y)
            col = q[0] if e == 0 and (x < 70 or y == 2) else q[1] if e < 3 else q[3] if (y < 7 or x < 8) and e < 5 else q[2] if (y % 8 == 0 or (x + y // 8 * 8) % 16 == 0) else q[1]
            a.put(x, y, col)
    for x in range(2, 78):                                  # front edge with its blue band
        for j, col in enumerate((q[0], q[1], g[1] if x % 6 < 3 else g[2], g[2] if x % 6 < 3 else g[1], q[2], q[3], q[4], q[4])):
            a.put(x, 33 + j, col if j < 7 or 6 < x < 73 else None) if j < 7 or 6 < x < 73 else None
    for x0 in (3, 69):                                      # corner blocks
        for y in range(27, 38):
            for x in range(8):
                a.put(x0 + x, y, (q[0] if y == 27 or x == 0 else q[1] if y < 32 else q[0] if y == 32 else q[2] if x < 6 else q[3]))
    for x, y in depth.oval(36, 25):                         # the dome's shadow on the roof, then the dome on its drum
        if a.get(26 + x, 7 + y) in (q[1], q[2]) and 7 + y < 31:
            a.put(26 + x, 7 + y, q[3])
    for x, y in depth.oval(34, 10):
        a.put(23 + x, 20 + y, q[4] if y == 9 else q[2] if x < 24 else q[3])
    dome(a, 23, 3, 34, 24, c)
    for j, (w, col) in enumerate(((2, g[0]), (4, g[1]), (4, g[2]), (2, g[2]), (6, q[3]))):
        for x in range(w):
            a.put(40 - w // 2 + x, j, col)
    draw(a, 36, 34, EMBLEM["desert"], c)
    steps(a, 32, 64, 16, 16, c, 4)
    return cast(sand_edge(a), SHADE["desert"])


LARGE = {"falls": [("hall", lambda: hall("falls")), ("temple", lambda: temple("falls"))], "forest": [("hall", lambda: hall("forest")), ("temple", lambda: temple("forest"))],
         "desert": [("hall", desert_hall), ("temple", lambda: temple("desert"))], "volcano": [("hall", lambda: hall("volcano")), ("temple", lambda: temple("volcano"))]}
