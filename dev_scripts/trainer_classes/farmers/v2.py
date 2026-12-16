"""V2 of farmers A and B: the same drawings as farmers.py (V1) with the shading, colours and dithering gone over again.

What was wrong with V1, measured against every trainer sprite in the game:
  A  18% of its pixels sat in a checkerboard; the most any other trainer has is 13%. The hat's even check read as dithering.
  B  Bug Maniac's speckled shirt folds and the weave of the Bug Catcher's hat survived as loose dots; the sheaf had no light side.
Here each shape has one light side (top left) and one shaded side, patterns thin out into the shade, and nothing is dithered.
"""
import math
import os

import farmers as V1
from farmers import PAL, plaid, save, stamp

PAL.update({
    "farmer_a2": [("a", "ffdecd"), ("b", "eeb494"), ("c", "c58b6a"), ("d", "6a4a41"),
                  ("t", "94dede"), ("T", "4aacb4"), ("K", "296273"),
                  ("g", "62ac7b"), ("n", "525a94"), ("D", "31315a"),
                  ("s", "dedee6"), ("u", "f6e6c5"), ("U", "cdac7b"),
                  ("G", "a4de5a"), ("x", "000000")],
    "farmer_b2": [("a", "ffdecd"), ("b", "eeb494"), ("c", "c58b6a"), ("d", "624139"),
                  ("h", "fff6c5"), ("H", "e6c583"), ("m", "a47b41"),
                  ("p", "b4d5f6"), ("q", "7ba4d5"), ("Q", "4a6aa4"),
                  ("v", "5a9c73"), ("V", "295a4a"),
                  ("y", "ffd552"), ("Y", "d59c31"), ("x", "000000")],
    "farmer_ow2": [("a", "ffd5b4"), ("b", "ffc594"), ("c", "de9473"), ("d", "7b4141"),
                   ("t", "94dede"), ("T", "4aacb4"), ("K", "296273"),
                   ("p", "b4d5f6"), ("q", "7ba4d5"), ("n", "31315a"),
                   ("g", "52946a"), ("G", "a4de5a"), ("y", "ffd552"), ("S", "c59452"), ("h", "fff6c5")],
})


def gingham(c, box, at=(0, 0)):
    """the check as small squares with a thread between them: pale squares where the light falls (L), thinning
    out to plain teal in the middle (M) and dark teal in the shade (S). Squares never meet corner to corner, which is what read as dithering in V1"""
    x0, y0, x1, y1 = box
    for y in range(y0, y1 + 1):
        for x in range(x0, x1 + 1):
            v = c[y][x]
            if v in "LMS":
                square = (x + at[0]) % 3 < 2 and (y + at[1]) % 3 < 2
                c[y][x] = {"L": "Tt", "M": "TT", "S": "KK"}[v][square]


def settle(c, box, what):
    """a pixel of cloth with no neighbour of its own colour joins the tone round it"""
    x0, y0, x1, y1 = box
    for _ in range(2):
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                near = [c[y + b][x + a] for a, b in ((-1, 0), (1, 0), (0, -1), (0, 1))]
                if c[y][x] in what and c[y][x] not in near:
                    same = [v for v in near if v in what]
                    if len(same) > 1:
                        c[y][x] = max(sorted(set(same)), key=same.count)


# ---------------------------------------------------------------- A
BUNDLE = ["....G.....G...",
          ".G..GG...gG.G.",
          ".GG..G.GG.g.Gg",
          "..GG.GGG.gg.g.",
          "...GGgGGGggg..",
          "....GGgGGgK...",
          "....GGgGGgK...",
          "...GGGgGGggK..",
          "...GGgGGggKK..",
          "...GGgGGgggK..",
          "..GGGgGGGggKK.",
          "..GGGGgGGggKK.",
          ".UUgGGgGggKKUc",
          ".uuUUgggUUUUUc",
          "uuuUuuUUuuUUcd",
          "uuuUuuuUuuUUcd",
          "uuUuuuUuuUUcc.",
          ".uUuu.Uuu.Uc..",
          ".U.uU..uU.c...",
          "...U...U......"]


def front_a(legs=0):
    c = V1.front_a()
    if legs:                                                                    # V3 stands further to the right
        stamp(c, 18, 40, ["_" * 30] * 23)
    for y in range(64):                                                         # clear the old bundles, hat and flap
        for x in range(64):
            if c[y][x] in "GuUc" and y >= 26 and not 26 <= x <= 38 or (c[y][x] in "gK" and (x <= 21 and y >= 26)):
                c[y][x] = "."
    stamp(c, 16, 0, ["_" * 34] * 20), stamp(c, 37, 33, ["_" * 14] * 19), stamp(c, 8, 26, ["_" * 10] * 20)
    # trousers: one lit thigh and shin each, the fold behind the knee left dark
    stamp(c, 22 + legs, 39, ["...DDDDDDDDDDDDDD...",
                      "...DnnnnnnDDDDDDx...",
                      "...DnnnnnDDDnnDDx...",
                      "...DnnnnnDxDnnDDx...",
                      "...DnnnnnDxDnnnDx...",
                      "...DnnnnDDxDnnnDDx..",
                      "..DnnnnnDx.DnnnDDx..",
                      "..DnnnnDDx.DnnnDDx..",
                      "..DnnnnDDx.DDnnDDx..",
                      ".DnnnnDDx..DDDDDDx..",
                      ".DnnnDDDx...DnnDDx..",
                      "DDnnnDDDx...DnnDDDx.",
                      "xDDDDDDDx...xDDDDDx."])
    stamp(c, 18, 52, ["_" * 34] * 11)                                           # tan rubber boots
    stamp(c, 19 + legs, 52, ["....dUUccd", "....dUUccx", "....dUUcdx", "....dUUcdx", "....dUUcdx", "...dUUccdx", "..dUUUccdx", ".dUUUcccdx",
                      ".ddddddxx.", "..xxxxxx.."])
    stamp(c, 32 + legs, 52, ["..dUUccx...", "..dUUccx...", "..dUUcdx...", "...dUUcdx..", "...dUUcdx..", "...dUUccdx.", "...dUUUccdx",
                      "...dUUUcccx", "....ddddddx", ".....xxxxx."])
    # shirt: the left front and upper arm take the light, the far side goes into teal shade
    stamp(c, 13, 21, ["............Dgg",
                      "...........Dggn",
                      "...........Dggn",
                      "..........Dgggn",
                      "..........DgggnD",
                      ".........DggggnD",
                      "........DggggnKD",
                      "......DDnnnnnnKD",
                      ".....DggggggnKD.",
                      ".....DgggggnKKD.",
                      ".....DgKKKKnDD..",
                      "......DDDDDD...."])
    stamp(c, 26, 21, ["ggggsssssKgggnKK.",
                      "ggggsssssKgggnKKD",
                      "gngDssssnKggnKKKD",
                      "gngDssssnggngKKKD",
                      "gngDssssnggngKKD.",
                      "DngDssssnggngKKD.",
                      "DngDssssnggngKKD.",
                      "DnnDsssnnnnnnDDD.",
                      ".ngDsssnKggngKKD.",
                      ".ngDsssnKggngKKx.",
                      ".ngDsssnKggngKKx.",
                      ".ngDsssnKggngKKx.",
                      ".gngDssnKggnggKD.",
                      ".nnnDssnnnnnnnDD.",
                      "DggnDssnKggnggKD.",
                      "DggnDssnKggnggKKD",
                      "DggnDssnKggnggKKD",
                      "DKKnDnnDDKKnKKKDD",
                      ".xDDDDxxxxDDDDDx."])
    stamp(c, 26, 22, ["_" if False else "."] * 1)
    stamp(c, 25, 27, ["D", "D", ".", "D", "D", "D", "D", "D", "D", "D", "D", "D", "D"][:0] or ["."])
    stamp(c, 38, 21, ["ggD......",
                      "gggnD....",
                      "gggnD....",
                      "DggnKD...",
                      "DggnKD...",
                      ".DggnKD..",
                      ".DggnKD..",
                      ".DnnnDD..",
                      "..DgnKKD.",
                      "..DgnKKD.",
                      "..DgnKKDx",
                      "...DgnKKD",
                      "...DnnDDD",
                      "...DDDDDx"])
    stamp(c, 8, 26, BUNDLE)
    stamp(c, 13, 29, ["..dcc", ".cbaab", ".cbabc", ".dbbcd", "..ddd."])
    stamp(c, 37, 32, BUNDLE)
    stamp(c, 41, 35, ["ccccd", "cbaab", "cbabc", "dcbcd", ".ddd."])
    stamp(c, 19, 11, [
        "........cccccccddSSSSK....",
        ".......KcbbbbbccdSSSSK....",
        ".......KbsxaabbxscMSSSK...",
        ".......KbsxaaabxscMSSSK...",
        ".......KuuuuaauuuUMMSSK...",
        ".......KuuuuuuuuUUKMSSSK..",
        ".......KuuuuuuuUUUKMSSSK..",
        "........KuuuuuUUUKMMSSSK..",
        "........KKUUUUUUKMMMSSSK..",
        "........KMKUUUUKMMMMMSSSK.",
        ".......KLLMKKKKMLLMMMSSSK.",
        ".......KLLLLLLLLLMMMSSSSK.",
        "........KLLLLLLMMMMSSSSK..",
        ".........KKMLMMMMMSSKKK...",
        "...........KMMMMSKKK......",
        "............KMMSK.........",
        ".............KSK..........",
        "..............K..........."])
    stamp(c, 16, 1, [
        ".............KKKKKKK..........",
        "...........KKLLLLLMMKK........",
        "..........KLLLLLLLMMMSK.......",
        "..........KLLLLLLLMMMSSK......",
        "...KKKK..KLLLLLLLMMMMSSK......",
        "..KLLLMKKKMLLLLMMMMMSSSK......",
        ".KLLLLLLMMKKKMMMMMSSSSKKKK....",
        ".KLLLLLLLMMMMKKKKKKKKKMMSSKK..",
        "..KKKLLLLLLMMMMMMMMMMMMMMSSSK.",
        ".....KKKKMMLLMMMMMMMMMMMSSSSSK",
        ".........KKKKKKKMMMMMSSSSSSSSK",
        "................KKKKSSSSSSSSK.",
        "....................KKKKKKKK.."])
    for r in c[:30]:                                                            # the check runs three pixels on past the light
        for n in [x for x in range(16, 45) if r[x] == "M" and r[x - 1] == "L"]:
            r[n:n + 3] = ["L" if v == "M" else v for v in r[n:n + 3]]
    gingham(c, (16, 1, 47, 29), (1, 1))
    return c


# ---------------------------------------------------------------- B
def ripe(c, rows, x0, y0, pivot, n=5.0, bend=0.02):
    """the heads as one rounded mass: lit on top, golden in the middle, brown below, with the strands breaking up each tone"""
    px, py = pivot
    cells = {(x0 + i, y0 + j) for j, r in enumerate(rows) for i, v in enumerate(r) if v != "."}
    top = {x: min(y for a, y in cells if a == x) for x, _ in cells}
    low = {x: max(y for a, y in cells if a == x) for x, _ in cells}
    for x, y in cells:
        d = math.hypot(x - px, y - py)
        k = (math.atan2(y - py, x - px) * n + d * bend * n) % 1.0
        v = (y - top[x]) / max(8, low[x] - top[x]) + 0.012 * (x - x0)
        v += 0.3 if k < 0.28 else -0.12 if k > 0.7 else 0
        c[y][x] = "h" if v < 0.1 else "y" if v < 0.55 else "Y" if v < 1.02 else "m"


def front_b(sheaf=True):
    c = V1.front_b()
    heads = [r[:] for r in c]
    for y in range(64):                                                         # take the sheaf off, keep the gloves
        for x in range(64):
            if c[y][x] in "yY" or (y >= 25 and x <= 20):
                c[y][x] = "."
    stamp(c, 27, 21, ["..QpQq.......qqq...",                                   # the shirt: clean folds, light on the chest
                      "..QppQxxxQqqqqqQ...",
                      "..QpppQQQpppqqqqQ..",
                      ".QpppppQppppqqqqqqq",
                      ".QpppqqQpppppqqqqqQ",
                      ".QpppqqQpppppqqqqQQ",
                      "..QpppqQpppppqqqqQ.",
                      "..QpppqQppppqqqqqQx",
                      "...QppqQppppqqqqQx.",
                      "...QqqqQpppqqqqqQx.",
                      "....QqqQppqqqqqqQx.",
                      ".....QqQpqqqqqqQx..",
                      "......QQqqqqqqQQx..",
                      ".......QQqqqqQQQ..."])
    stamp(c, 44, 25, ["qpppqqQ", "QpppqqqQ", "QqpppqqqQ"])
    stamp(c, 46, 28, ["xqppqqqQ", ".xqpppqQ", "..qpppqQ", ".VqppqqQ"])
    gloves = {(x, y): v for y, r in enumerate(c) for x, v in enumerate(r) if v in "vV" and y < 40}
    if sheaf:
        for x in range(19, 59):                                                     # stalks: a bundle, so light above and brown below
            mid, half = round(28 + (x - 24) * 0.32), 3 if x < 50 else 2
            for k in range(-half, half + 1):
                run = (x + 3 * k) % 11
                v = "d" if k == half else "m" if k == half - 1 and half == 3 else "Y" if k >= half - 2 + (half == 2) else "y"
                if k == -half:
                    v = "h" if run < 7 else "y"
                elif v == "y" and run < 4:
                    v = "Y"
                elif v == "Y" and run < 3:
                    v = "y" if k < 1 else "m"
                c[mid + k][x] = v
        for y, x1 in ((36, 58), (37, 56), (38, 58), (39, 57), (40, 58)):
            stamp(c, x1, y, ["_" * 6])
        ripe(c, ["".join("y" if x <= 23 and (heads[y][x] in "yYd") and not (x >= 14 and y >= 28) else "." for x in range(24)) for y in range(15, 35)],
             0, 15, (27, 30))
    for (x, y), v in gloves.items():
        c[y][x] = v
    stamp(c, 20, 25, ["...VV...", ".VvvvV..", "VvvvvvV.", "VvvVvvVV", ".VvvVvVV", "..VVvVVV"])
    stamp(c, 40, 30, [".....VV...", "....VvvV..", "...VvvvvV.", "..VvvVvvV.", ".VvvVvvVV.", ".VvVvvVVx.", "..VVVVVx.."])
    stamp(c, 20, 2, ["_" * 30] * 11)                                            # the hat: crown and brim in three clean tones
    stamp(c, 21, 3, ["............mmmmmm..........",
                     "..........mmhhhhhHmd........",
                     ".........mhhhhhhhHHHd.......",
                     "........mhhhhhhhhHHHHd......",
                     "........mhhhhhhhhHHHHd......",
                     ".......mhhhhhhhhHHHHmd......",
                     ".mmmm..mhhhhhhhhHHHHmd......",
                     "mhhhhmmmmhhhhhhHHHHmmdmm....",
                     "mHhhhhhhhmmmmmmmmmmmmHHHmm..",
                     ".mmHHhhhhhhhhhhhHHHHHHHHHHmd",
                     "...mmmmHHHHHhhhHHHHHHHHmmdd.",
                     ".......mmmmmmmmmmmmmmmdd...."])
    stamp(c, 29, 15, ["cccaaccccbcacd"])
    stamp(c, 42, 20, ["___", "___"])
    settle(c, (24, 36, 52, 60), "Hm"), settle(c, (19, 51, 56, 60), "vV")
    return c


# ---------------------------------------------------------------- overworld: the same sheets, calmer cloth
def ow_a():
    hat, wrap, V1.HAT = V1.HAT, V1.WRAPPED, [".....KKKKKK.....",
                                             "....KttttTTK....",
                                             "...KtTTtttTKK...",
                                             "...KKKKKKKKKK...",
                                             ".KKttTTttTTTKKK.",
                                             "KttttttttTTTTTKK",
                                             ".KKKKKKKKKKKKKK."]
    V1.WRAPPED = {**wrap, "up": ["..KKKKKKKKKKKK..",
                                 "..KttTTttTTTKK..",
                                 "..KttttttTTTKK..",
                                 "..KTTttTTTTTKK..",
                                 "..KttttttTTTKK..",
                                 "...KtTTttTTKK...",
                                 "....KKKKKKKK...."],
                  "left": ["...cccKKKKKKK...",
                           "...aaabKtTTKK...",
                           "...anabKttTKK...",
                           "...hnhhKTTTKK...",
                           "...hhhhKttTKK...",
                           "....hhhttTTKK...",
                           ".....KtTTTKK....",
                           "......KKKKK....."]}
    c = V1.ow_a()
    V1.HAT, V1.WRAPPED = hat, wrap
    return c


if __name__ == "__main__":
    os.makedirs(V1.OUT, exist_ok=True)
    for fn, name, pal in ((front_a, "farmer_a_v2_front", "farmer_a2"), (front_b, "farmer_b_v2_front", "farmer_b2"),
                          (ow_a, "farmer_a_v2_ow", "farmer_ow2"), (V1.ow_b, "farmer_b_v2_ow", "farmer_ow2")):
        save(fn(), name, pal)
