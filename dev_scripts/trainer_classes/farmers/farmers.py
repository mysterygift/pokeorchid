"""Farmer trainer class: battle sprites (64x64) and overworld sheets (9 frames of 16x32), edited from vanilla sprites.

  A  teal checked hat, face wrap, plaid shirt, rice seedlings   front: Tourist F (Lady) on the FRLG Painter's legs
  B  pale hat, work shirt, green gloves, golden sheaf            front: Bug Maniac, Bug Catcher's hat
  C  navy checked hat, teal scarf, red shirt, raised sheaf       front: Pyramid King Brandon, FRLG Bug Catcher's hat

The first round drew hats and heads flat on; these keep the turn, the hats and the arms of the vanilla sprites.

Run with the project's .venv python -B. Writes out/<id>_{front,ow}.png (indexed) and out/farmer.pal.
Nothing in graphics/ is touched; install.py does that after the owner picks.
Pixels are role letters while drawing ('.' is transparent); PAL turns them into palette slots."""
import os
import sys

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "..", "..", "corral_gym"))
sys.dont_write_bytecode = True
from marina import F, O, load, remap, stamp  # noqa: E402

OUT = os.path.join(HERE, "out")
CLEAR = (115, 197, 164)
FLESH = {"1": "a", "2": "b", "3": "c", "4": "d"}
# role letters in slot order, slot 1 first
PAL = {
    "farmer_a": [("a", "ffdecd"), ("b", "eeb494"), ("c", "c58b6a"), ("d", "624139"),
                 ("t", "8bdede"), ("T", "39a4b4"), ("K", "205a73"),             # hat and neck flap
                 ("g", "419c73"), ("n", "414a83"), ("D", "29315a"),             # plaid green, navy; trousers
                 ("s", "d5d5de"), ("u", "f6e6bd"), ("U", "bd9c73"),             # grey top; face wrap, roots
                 ("G", "8bd541"), ("x", "000000")],
    "farmer_b": [("a", "ffdecd"), ("b", "eeb494"), ("c", "c58b6a"), ("d", "624a39"),
                 ("h", "fff6d5"), ("H", "d5bd8b"),                              # hat
                 ("p", "b4def6"), ("q", "7bb4de"), ("Q", "416a9c"),             # work shirt
                 ("v", "41946a"), ("V", "205241"),                              # gloves
                 ("y", "ffe673"), ("Y", "d5a431"), ("m", "947b4a"), ("x", "000000")],
    # one overworld palette does for both A and B: the skin slots are the NPC ones
    "farmer_ow": [("a", "ffd5b4"), ("b", "ffc594"), ("c", "de9473"), ("d", "7b4141"),
                  ("t", "83d5d5"), ("T", "39a4b4"), ("K", "205a73"),
                  ("p", "a4d5f6"), ("q", "628bc5"), ("n", "29314a"),
                  ("g", "398b62"), ("G", "83cd41"), ("y", "f6cd52"), ("S", "bd945a"), ("h", "fff6d5")],
    "farmer_c_ow": [("a", "ffd5b4"), ("b", "ffc594"), ("c", "de9473"), ("d", "7b4141"),
                    ("w", "f6f6ff"), ("q", "5a6aac"), ("n", "293152"),
                    ("t", "6acdc5"), ("T", "298b94"),
                    ("r", "f65a52"), ("R", "bd3139"), ("e", "6a2039"), ("y", "f6cd52"), ("S", "bd945a"), ("x", "000000")],
    "farmer_c": [("a", "ffdecd"), ("b", "eeb494"), ("c", "cd9473"), ("d", "6a4139"),
                 ("w", "f6f6ff"), ("n", "5a6aac"), ("N", "293162"),             # hat, trousers
                 ("t", "6acdc5"), ("T", "298b94"),                              # scarf, gloves
                 ("r", "ff6a62"), ("R", "cd3941"), ("e", "7b2041"),             # shirt
                 ("y", "ffe673"), ("Y", "cd9c31"), ("x", "000000")],
}


def plaid(c, rows, x0, y0, along=None):
    """stamps a shirt panel: g is cloth, n and D its navy lines and folds. Every fifth row gets a navy line, dark where it
    crosses another, with one pale thread above the crossing"""
    for j, r in enumerate(rows):
        for i, v in enumerate(r):
            x, y = x0 + i, y0 + j
            if v == ".":
                continue
            if v in "gn" and y % 5 == 3:
                v = "D" if v == "n" else "n"
            elif v == "g" and y % 5 == 1 and i + 1 < len(r) and r[i + 1] == "n":
                v = "T"
            c[y][x] = "." if v == "_" else v


def recheck(c, box, table, slope=0.0, size=2):
    """turns the plain cloth of a vanilla hat into a check that leans with the hat, keeping its light and shade"""
    x0, y0, x1, y1 = box
    for y in range(y0, y1 + 1):
        for x in range(x0, x1 + 1):
            if c[y][x] in table:
                c[y][x] = table[c[y][x]][(x // size + int((y - x * slope) // size)) % 2]


def graft(c, src, box, dx, dy, table, skip=""):
    """copies part of another vanilla sprite over, through a table of its colours"""
    x0, y0, x1, y1 = box
    for y in range(y0, y1 + 1):
        for x in range(x0, x1 + 1):
            v = src[y][x]
            if v != "." and v not in skip:
                c[y + dy][x + dx] = table.get(v, v)


def sheaf(c, rows, x0, y0, pivot, n=5.0, bend=0.02, behind=False):
    """the ripe heads: every strand runs out from where the stalks are held, and droops a little more the further it goes"""
    import math
    px, py = pivot
    for j, r in enumerate(rows):
        for i, v in enumerate(r):
            x, y = x0 + i, y0 + j
            if v == "." or (behind and c[y][x] != "."):
                continue
            d = math.hypot(x - px, y - py)
            k = (math.atan2(y - py, x - px) * n + d * bend * n) % 1.0
            edge = i + 1 == len(r) or r[i + 1] == "." or j + 1 == len(rows) or rows[j + 1][i:i + 1] in ("", ".")
            grain = (int(d) % 5 == 0) and 0.4 < k < 0.6
            c[y][x] = "d" if v == "d" else "Y" if k < 0.3 or grain or (edge and y > py - 4) else "y"


def smooth(c, box, light, shade, split):
    """two clean tones instead of the weave's dots: shade to the right of a line that leans with the crown"""
    x0, y0, x1, y1 = box
    for y in range(y0, y1 + 1):
        for x in range(x0, x1 + 1):
            if c[y][x] in (light, shade):
                c[y][x] = light if x + y // 3 < split else shade


def brim(c, x, y, cols):
    """the near end of the Bug Catcher's brim, which his arm hides in the vanilla sprite"""
    stamp(c, x + 5, y - 10, ["_" * 10] * 10)
    stamp(c, x, y, [r.translate(str.maketrans("hHmx", cols)) for r in ("....HHm......", "..HHHHHHHmm..", "hhHHHHHHHHHmx", "xxxxxmmmmmmx.")])


# ---------------------------------------------------------------- A: seedlings
def front_a():
    t, lady, legs = load(F + "tourist_f.png"), load(F + "lady.png"), load(F + "painter_frlg.png")
    c = [["."] * 64 for _ in range(64)]
    graft(c, legs, (20, 36, 43, 62), -1, 0, {"1": "b", "2": "c", "3": "c", "4": "d", "5": "n", "6": "D", "7": "D", "c": "c", "d": "d", "f": "x"})
    for y in range(52, 62):                                                     # bare shins and shoes become rubber boots
        for x in range(64):
            c[y][x] = {"b": "T", "c": "T", "d": "K", "n": "D"}.get(c[y][x], c[y][x])
    # head, hat and trunk: traced over Tourist F, whose hat tips back and whose face turns to the left
    bundle = ["...G....G..G..",
              ".G..G..GG.G...",
              "..G.gG.Gg.G.G.",
              ".G.GgGGgG.gG..",
              "...gGgGGgGg...",
              "....gGgGGgK...",
              "....gGgGGgK...",
              "...GGgGGgGgK..",
              "...GgGGgGGgK..",
              "...GgGGgGGgK..",
              "..GGgGGGgGgK..",
              ".uGGgGGgGGgKU.",
              ".uuGgGGgGgKUUc",
              "uuuUuGguuUuUUc",
              "uuUuuUuuUuUUcd",
              "uuUuuUuuUuUUcd",
              "uUuuuUuuUuUUc.",
              "uU.uUuuUu.Uc..",
              "U..u.U.uU.c...",
              ".....U..U....."]
    stamp(c, 8, 26, bundle)
    plaid(c, [
        "............Dgg..",
        "...........Dgng..",
        "...........Dgng..",
        "..........Dggng..",
        "..........DggngD.",
        ".........DggnggD.",
        "........DgggnggD.",
        "......DDggnggngD.",
        ".....DgnggnggnD..",
        ".....DgnggnggD...",
        ".....DgnggnDD....",
        "......DDDDD......"], 13, 21)
    stamp(c, 13, 29, ["..cbb", ".cbaab", ".cbbab", ".dbbcb", "..dcc."])
    plaid(c, [
        "gngggssssggggngg.",
        "gngggssssggggnggD",
        "ggngDssssDgggnggD",
        "ggngDssssDggngggD",
        "ggngDssssDggnggD.",
        "DgngDssssDggnggD.",
        "DgngDsssUDggnggD.",
        ".DgnDsssUDggnggD.",
        ".DgnDsssUDggngDx.",
        ".DgnDsssUDggngDx.",
        ".DgnDsssUDggnggx.",
        ".DgnDsssUDggnggx.",
        ".DgngDssUDggnggD.",
        ".DggnDssUDggnggD.",
        "DgggnDssUDgggngD.",
        "DgggnDssUDgggnggD",
        "DgggnDsUUDgggnggD",
        "DDggnDUUDDDggngDD",
        ".xDDDDxxxxDDDDDx."], 26, 21)
    plaid(c, [
        "ggD......",
        "gnggD....",
        "gnggD....",
        "DgnggD...",
        "DgnggD...",
        ".DgnggD..",
        ".DgnggD..",
        ".DgnggD..",
        "..DgnggD.",
        "..DgnggD.",
        "..DgnggDx",
        "...DgnggD",
        "...DgnggD",
        "...DDDDDx"], 38, 21)
    stamp(c, 37, 32, [r[::-1] for r in bundle])
    stamp(c, 41, 35, ["cbbbc", "cbaab", "dbabc", ".dcd."])
    head = [                                                                    # y 10: face, wrap and the cloth round them
        "........ddbbbddbcSSSSK....",
        ".......KbbbbbbbbbcSSSSK...",
        ".......KbsxaabbxsbcSSSK...",
        ".......KbsxaaabxsbcSSSK...",
        ".......KuuuuaauuuUcSSSK...",
        ".......KuuuuuuuuUUKSSSSK..",
        ".......KuuuuuuuuUUKSSSSK..",
        "........KuuuuuuUUKSSSSSK..",
        "........KKuuuuUUKSSSSSSK..",
        "........KLKUUUUKLSSSSSSSK.",
        ".......KLLLKKKKLLLSSSSSSK.",
        ".......KLLLLLLLLSSSSSSSSK.",
        "........KLLLLLLSSSSSSSSK..",
        ".........KKLLLSSSSSSKKK...",
        "...........KLLSSSKKK......",
        "............KLSSK.........",
        ".............KSK..........",
        "..............K..........."]
    stamp(c, 19, 11, head)
    recheck(c, (18, 9, 47, 30), {"L": "tT", "S": "TK"})
    stamp(c, 16, 1, [                                                           # the hat, set like the FRLG Bug Catcher's
        ".............KKKKKKK..........",
        "...........KKLLLLLSSKK........",
        "..........KLLLLLLLLSSSK.......",
        "..........KLLLLLLLLSSSSK......",
        "...KKKK..KLLLLLLLLSSSSSK......",
        "..KLLLLKKKLLLLLLLSSSSSSK......",
        ".KLLLLLLLLKKKLLLLSSSSSKKKK....",
        ".KLLLLLLLLLLLKKKKKKKKKSSSSKK..",
        "..KKKLLLLLLLLLLLLLSSSSSSSSSSK.",
        ".....KKKKLLLLLLLLSSSSSSSSSSSSK",
        ".........KKKKKKKSSSSSSSSSSSSSK",
        "................KKKKSSSSSSSSK.",
        "....................KKKKKKKK.."])
    recheck(c, (18, 1, 47, 14), {"L": "tT", "S": "TK"})
    return c


# ---------------------------------------------------------------- B: golden sheaf
def front_b():
    c, kid = load(F + "bug_maniac.png"), load(F + "bug_catcher.png")
    stamp(c, 0, 18, ["_" * 18] * 25)                                           # net and lunch boxes
    stamp(c, 43, 13, ["_" * 10] * 7), stamp(c, 45, 20, ["_" * 10] * 5), stamp(c, 48, 36, ["_" * 14] * 4)
    stamp(c, 14, 44, ["_" * 9] * 12), stamp(c, 23, 44, ["_" * 2] * 8), stamp(c, 51, 44, ["_" * 10] * 12)

    def f(x, y, v):
        if v in "1234":
            if y >= 24 and y < 38 and (x <= 28 or (38 <= x <= 47 and y >= 31)):  # gloves
                return {"1": "v", "2": "v", "3": "V", "4": "V"}[v]
            if 23 < y < 38:                                                     # bare forearms to sleeves
                return {"1": "p", "2": "q", "3": "q", "4": "Q"}[v]
            return FLESH[v]
        if y <= 20:
            return "h" if v == "e" else "d" if v in "7d" else "x"
        if y < 38:
            return {"c": "p", "5": "q", "6": "Q", "8": "H", "b": "m", "9": "m"}.get(v, "x")
        if y >= 50:
            return {"a": "v", "e": "v", "d": "V", "7": "V"}.get(v, "x")
        return {"9": "H", "8": "H", "b": "m", "4": "d"}.get(v, "x")
    remap(c, f)
    stamp(c, 0, 18, ["_" * 20] * 24), stamp(c, 41, 10, ["_" * 12] * 5)
    hatpal = {"a": "h", "5": "h", "6": "H", "7": "m", "f": "x"}
    graft(c, kid, (12, 18, 34, 26), 8, -15, hatpal, skip="1234e8d")
    graft(c, kid, (12, 27, 41, 28), 8, -15, hatpal, skip="1234e8d")
    smooth(c, (29, 4, 41, 9), "h", "H", 40)
    brim(c, 37, 11, "hHmx")
    stamp(c, 60, 40, ["_" * 4] * 20), stamp(c, 22, 50, ["__"] * 5)
    stamp(c, 29, 13, [                                                          # laughing, turned to the left like his
        "..cc.......cdd",
        "bccbabccbbcbdd",
        "bbbaabbbbbcacd",
        "bddaabddabcbcd",
        "cbbaaabbbbccd.",
        "_baabaaabbcd__",
        "_cdhhhhhdbcd__",
        "__bdhhhdbcd___",
        "__cbdddbccd___"])
    band = [[d for d in r] for r in c]
    for x in range(17, 59):                                                     # stalks, along the line of his net pole
        mid, half = 28 + (x - 24) * 0.32, 3 if x < 50 else 2
        for y in range(64):
            k = y - round(mid)
            if abs(k) <= half and c[y][x] not in "vV":
                band[y][x] = "d" if k == half else "Y" if k == half - 1 or (x + 2 * k) % 9 < 3 else "y"
    c[:] = band
    for y, x1 in ((36, 58), (37, 56), (38, 58), (39, 57), (40, 58)):             # cut ends
        stamp(c, x1, y, ["_" * 6])
    sheaf(c, [
        "...........y..y.......",
        ".......y..yy.yy.y.....",
        "....y..yy.yyYyy.yy....",
        "...yy.yyYyyyyYyyyYy...",
        "..yyYyyyyYyyyyYyyyYy..",
        ".yyyyYyyyyYyyyyYyyyyY.",
        ".yYyyyYyyyyYyyyyYyyyyy",
        "yyyYyyyYyyyyYyyyyYyyyy",
        "yYyyYyyyYyyyyYyyyyYyyy",
        "yyYyyYyyyYyyyYYyyyyYyy",
        "YyyYyyYyyyYyyyYYyyyyYY",
        "yYyyYyyYyyyYyyYYYYyYYd",
        "y.YyyYyyYyYYyYYdYYYYd.",
        "Y.yYyyYyyYdYYyYd.ddd..",
        "..Y.YyyYyYd.YyYd......",
        "..y.yYyYYyd.yYd.......",
        "....Y.yYdYy..Yd.......",
        "....y.Yy.Yd..y........",
        "......yY..y..Y........",
        "......Y...Y..........."], 1, 15, (27, 30))
    return c


# ---------------------------------------------------------------- C: raised sheaf
def front_c():
    c, kid = load(F + "pyramid_king_brandon.png"), load(F + "bug_catcher_frlg.png")

    def f(x, y, v):
        if x <= 25 and v in "1234" and y <= 22:                                 # the raised fist, gloved
            return {"1": "t", "2": "t", "3": "T", "4": "N"}[v]
        if y <= 19 and v in "ac34" and (x >= 35 or y <= 11):
            return "N" if v in "4c" else "n"
        if v in "1234":
            return FLESH[v]
        if y <= 17:
            return {"a": "N", "c": "N", "e": "w"}.get(v, "x")
        if v == "d":
            return "T"
        if y >= 54:
            return {"b": "c", "9": "b", "a": "c", "c": "d"}.get(v, "x")
        if y >= 41:
            return {"5": "n", "6": "n", "7": "N", "8": "N"}.get(v, "x")
        return {"5": "r", "6": "r", "7": "R", "8": "e", "9": "R", "e": "w", "a": "c"}.get(v, "x")
    remap(c, f)
    stamp(c, 23, 1, ["_" * 20] * 9)
    kid, hat = load(F + "bug_catcher.png"), {"a": "L", "5": "L", "6": "S", "7": "N", "f": "x"}
    graft(c, kid, (12, 18, 34, 26), 5, -16, hat, skip="1234e8d")
    graft(c, kid, (12, 27, 41, 28), 5, -16, hat, skip="1234e8d")
    smooth(c, (26, 3, 38, 8), "L", "S", 37)
    brim(c, 34, 10, "LSNx")
    stamp(c, 24, 12, ["xcbbbbbbbbcdNnN", "xbwxabbxwbcdNnN", "xbaaaabbbbcdnNN"])
    stamp(c, 27, 19, ["TttttTTTTTN", "NttttTTTTTN", ".NttttTTTN.", "..NtttTTN..", "...NtTTN...", "....NNN...."])
    for y in (32, 33):
        for x in range(27, 44):
            c[y][x] = "e" if c[y][x] == "x" else c[y][x]
    recheck(c, (12, 1, 50, 13), {"L": "wn", "S": "nN"})
    heads = [
        "......y...y..y.....",
        "..y..yy..yy.yy.y...",
        ".yY.yyY.yyYyyYyY...",
        "yyYyyYyyYyyYyyYyy..",
        "yYyyyyyYyyyYyyyyY..",
        "YyYyYyyyyyYyyYyyYd.",
        "yYYyyyYyyYyyyyYyYd.",
        "Y.YyYyYyyyyYyYyYd..",
        "y.YdYyYyYyyyYyYYd..",
        "..Y.dYyyYyYyyYYd...",
        "..Y..dYyYyyyYYd....",
        ".....dYyyYyYYd.....",
        "......dYyyyYYd.....",
        ".......YyYyYd......",
        ".......dYyyYYd....."]
    heads = ["." * (j // 2) + r for j, r in enumerate(heads)]
    sheaf(c, heads, 1, 1, (20, 20), behind=True)
    return c


# ---------------------------------------------------------------- overworld
# frames: 0 down, 1 up, 2 left, 3-4 walk down, 5-6 walk up, 7-8 walk left; walking frames sit one pixel lower
VIEW = ("down", "up", "left", "down", "down", "up", "up", "left", "left")
HAT = [".....KKKKKK.....",                                                         # Tourist F's straw hat: crown, seam, wide brim
       "....KttTTttK....",
       "...KTttTTttTK...",
       "...KKKKKKKKKK...",
       ".KKTTttTTttTTKK.",
       "KttTTttTTttTTttK",
       ".KKKKKKKKKKKKKK."]


def ow(base, colour, heads, hat, props, hat_y=9):
    sheet = load(O + base + ".png", (0, 0, 144, 32))
    out = [["."] * 144 for _ in range(32)]
    for i, view in enumerate(VIEW):
        dy = i >= 3
        f = [r[16 * i:16 * i + 16] for r in sheet]
        stamp(f, 0, 0, ["_" * 16] * (21 + dy))
        remap(f, lambda x, y, v: colour(x, y - dy, v))
        stamp(f, 0, 16 + dy, heads[view])
        stamp(f, 0, hat_y + dy, hat)
        props(f, i, view, dy)
        for y in range(32):
            out[y][16 * i:16 * i + 16] = f[y]
    return out


WRAPPED = {"down": ["..KKccccccccKK..",
                    "..KtbaaaaaabTK..",
                    "..KTbanaanabTK..",
                    "..KThhnhhnhhTK..",
                    "..KtThhhhhhTTK..",
                    "...KtThhhhTTK...",
                    "....KttTTTTK...."],
           "up": ["..KKTTTTTTTTKK..",
                  "..KttTTttTTttK..",
                  "..KTTttTTttTTK..",
                  "..KttTTttTTttK..",
                  "..KTTttTTttTTK..",
                  "...KTTttTTttK...",
                  "....KKKKKKKK...."],
           "left": ["...ccccKTTTTK...",
                    "...aaabKttTTK...",
                    "...anabKTTttK...",
                    "...hnhhKttTTK...",
                    "...hhhhKTTttK...",
                    "....hhhTttTTK...",
                    ".....KTTTTttK...",
                    "......KKKKKK...."]}
BUNDLE = ["G.G", "gGG", "GGg", "hhS", "hSh"]


def ow_a():
    def colour(x, y, v):
        if v in "1234" and y < 28:
            return FLESH[v]
        if y >= 29 or (y == 28 and v in "9a"):
            return {"8": "T", "9": "K", "a": "n"}.get(v, "n")
        if y >= 27 and v != "a":
            return "q" if v == "e" else "n"
        return {"e": "g", "7": "n", "5": "g", "6": "n", "8": "g", "9": "G" if y == 25 else "g", "b": "n", "c": "n", "d": "n"}.get(v, "n")

    def props(f, i, view, dy):
        if view == "left":
            at = {2: [(6, 26)], 7: [(8, 27)], 8: [(5, 26)]}[i]
        else:
            at = {0: [(0, 26), (13, 26)], 1: [(0, 26), (13, 26)], 3: [(0, 25), (12, 27)], 4: [(1, 27), (13, 25)],
                  5: [(0, 25), (12, 27)], 6: [(1, 27), (13, 25)]}[i]
        for x, y in at:
            stamp(f, x, y, BUNDLE)
    return ow("picnicker", colour, WRAPPED, HAT, props)


LAUGH = {"down": ["...dccccccccd...",
                  "..cdbaaaaaabdc..",
                  "..cbannaannabc..",
                  "...cbaabbaabc...",
                  "...ccbhhhhbcc...",
                  ".....cbbbbc....."],
         "up": ["...dddddddddd...",
                "..cdcddddddcdc..",
                "..cddcccccczdc..".replace("z", "d"),
                "...dddddddddd...",
                "....dddddddd....",
                ".....dccccd....."],
         "left": ["...ccccdddddd...",
                  "...aaaabddddd...",
                  "...annabcbddd...",
                  "...aaabacbdd....",
                  "...bhhbbbcd.....",
                  "....bbbbcc......"]}


def ow_b():
    def colour(x, y, v):
        if v in "1234" and 21 <= y <= 27:
            return "g" if v in "123" and y >= 24 else "n"
        if y >= 28:
            return {"1": "a", "2": "b", "3": "c", "4": "g", "d": "n", "a": "S", "9": "S"}.get(v, "n")
        if y >= 26:
            return {"9": "S", "8": "p", "a": "n" if x in (1, 2, 13, 14) else "S"}.get(v, "n")
        return {"e": "p", "7": "n", "5": "p", "6": "q", "8": "p", "9": "q", "a": "q" if 4 <= x <= 11 and y >= 22 else "n"}.get(v, "n")

    def props(f, i, view, dy):
        if view == "down":
            stamp(f, 0, 21 + dy, ["yy..............", "yyyy............", "yySyyyy.........", ".yyySyyggy......",
                                  "..S..SSggyyygg..", ".........SSyggyS", "............SSS."])
        elif view == "left":
            stamp(f, 0, 21 + dy, ["yyy.........", "yyyyy.......", "ySyyyyy.....", "yySyyyyyy...", ".S..SSyyggyy", ".......Sggyy"])
        else:
            stamp(f, 0, 21 + dy, ["..............yy", ".............yyy", ".............ySy", ".............yyy", "..............S."])
    hat = [r.replace("K", "S").replace("T", "h").replace("t", "h") for r in HAT]
    hat[2], hat[3] = "...ShhhhhhSSS...", "...dddddddddd..."
    hat[4], hat[5], hat[6] = ".SShhhhhhhhSSSS.", "ShhhhhhhhhhhSSSd", ".dddddddddddddd."
    return ow("camper", colour, LAUGH, hat, props)


def ow_c():
    def colour(x, y, v):
        if v in "1234" and y < 28:
            return {"1": "t", "2": "t", "3": "T", "4": "n"}[v] if y >= 24 else {"1": "r", "2": "r"}.get(v, "e")
        if y >= 29:
            return "d" if v == "a" else "c"
        if y >= 27:
            return "n" if v in "a7d" else "q"
        return {"e": "r", "7": "e", "5": "r", "6": "R", "8": "r", "9": "R", "a": "e"}.get(v, "e")

    def props(f, i, view, dy):
        x = {"down": 0, "up": 13, "left": 0}[view]                              # held up beside the hat, as in battle
        stamp(f, x, 10 + dy, ["y.y", "yyy", "ySy", "yyS", "ySy", "yyS", ".yS", ".yS"])
        stamp(f, x, 18 + dy, ["nTn", "nTt", "nTT", "err", ".er"] if view == "down" else ["nTn", "tTn", "TTn", "Rre", "Re."] if view == "up"
              else ["nTn", "nTt", ".nT.", "..err", "...erR"])
    tr = str.maketrans({"K": "n", "t": "w", "T": "q", "h": "a"})
    heads = {k: [r.translate(tr) for r in v] for k, v in WRAPPED.items()}
    heads["down"][3:] = ["..nqbanaanabqn..", "..nwcbbbbbbcqn..", "...nttttttTTn...", "....nttTTTTn...."]
    heads["left"][3:] = ["...anabnwwqqn...", "...bbbbnqqwwn...", "....tttTTqqqn...", ".....ntTTTTn....", "......nnnnnn...."]
    return ow("picnicker", colour, heads, [r.translate(tr) for r in HAT], props)


def save(c, name, pal):
    slots = {v: i + 1 for i, (v, _) in enumerate(PAL[pal])}
    im = Image.new("P", (len(c[0]), len(c)))
    cols = [CLEAR] + [tuple(int(h[i:i + 2], 16) >> 3 << 3 for i in (0, 2, 4)) for _, h in PAL[pal]]
    im.putpalette([v for col in cols + [(0, 0, 0)] * (16 - len(cols)) for v in col])
    im.putdata([0 if v == "." else slots[v] for r in c for v in r])
    im.save(os.path.join(OUT, name + ".png"), bits=4)
    used = {v for r in c for v in r} - {"."}
    print(name, len(used), "colours")


if __name__ == "__main__":
    for fn, name, pal in ((front_a, "farmer_a_front", "farmer_a"), (front_b, "farmer_b_front", "farmer_b"),
                          (front_c, "farmer_c_front", "farmer_c"), (ow_a, "farmer_a_ow", "farmer_ow"),
                          (ow_b, "farmer_b_ow", "farmer_ow"), (ow_c, "farmer_c_ow", "farmer_c_ow")):
        save(fn(), name, pal)
