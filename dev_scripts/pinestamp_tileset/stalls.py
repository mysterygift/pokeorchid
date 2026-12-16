"""Festival and market stalls, 3 x 4 cells unless noted. Rows of a stall, in pixels:
   4-26 roof (top layer, vendor's head shows below it)   27-45 the open middle, where the vendor stands (row 2)
   44-52 counter top with the goods   53-63 counter front
One roof per style, recoloured by palette; goods and fronts swap on 8 px lines."""
from core import *  # noqa: F401,F403
import town

W, H = 48, 64


# =================================================================== roofs
def awning(p, r="abc"):
    """striped cloth sloping towards the camera, hipped at both ends, with a scalloped valance"""
    a, (l, m, d) = Art(W, 32), [p[c] for c in r]
    for y in range(4, 19):
        ins = max(0, (11 - y) // 2) if y < 11 else 0
        for x in range(ins, W - ins):
            stripe = (x + 4) // 8 % 2 == 0
            c = (l if y < 8 else m) if stripe else (p["w"] if y < 15 else p["w"])
            if x == ins or y == 4:
                c = m if stripe else p["s"]
            if x == W - ins - 1:
                c = d if stripe else p["s"]
            a.put(x, y, c)
    for x in range(W):
        stripe = (x + 4) // 8 % 2 == 0
        a.put(x, 18, l if stripe else p["w"])
        n = (x + 4) % 8
        for y in range(19, 25 + (1 if 0 < n < 7 else 0) + (1 if 1 < n < 6 else 0)):
            last = y >= 24 + (0 < n < 7) + (1 < n < 6)
            a.put(x, y, (d if last or y == 19 else m) if stripe else (p["s"]))
    return a


def tent(p, r="abc"):
    """a peaked tent: four cloth panels meeting at a pole, as on Slateport's beach market"""
    a, (l, m, d) = Art(W, 32), [p[c] for c in r]
    cx, top, eave, back = 23.5, 2, 19, 11                                  # the peak, the front eave, the back corners
    for y in range(top, eave + 1):
        for x in range(W):
            u = x - cx
            f = (y - top) / (eave - top)                                   # front panel widens towards the eave
            front = abs(u) <= 23.5 * f
            side = abs(u) <= 23.5 and (y - top) >= (back - top) * abs(u) / 23.5 and not front
            if front:
                c = m if abs(u) < 23.5 * f - 1 else l
                if abs(u) < 8 * f:
                    c = p["w"]
                if y == eave:
                    c = l
            elif side:
                c = p["w"] if u < 0 else d
                if u < 0 and (y - top) < (back - top) * abs(u) / 23.5 + 1:
                    c = p["s"]
            else:
                continue
            a.put(x, y, c)
    for x in range(W):
        n = x % 8
        for y in range(eave + 1, 24 + (n in (2, 3, 4, 5)) + (n in (3, 4))):
            a.put(x, y, d if y == eave + 1 else p["w"] if x // 8 % 2 else m)
        a.put(x, 24 + (n in (2, 3, 4, 5)) + (n in (3, 4)), d)
    a.rows(22, 0, "ddee deee .ef.", {**p, "d": l, "e": m, "f": d})
    return a


def yatai(p, r="abc", icon=None):
    """plank roof with a ridge board, and a split cloth curtain under its eave"""
    a, (l, m, d) = Art(W, 32), [p[c] for c in r]
    for y in range(4, 18):
        ins = 1 if y < 7 else 0
        for x in range(ins, W - ins):
            c = p["M"] if (x // 4 + (y > 10)) % 2 else p["L"]
            if x % 4 == 3:
                c = p["D"]
            if y in (10, 11):
                c = p["D"] if y == 10 else p["L"]
            if x in (ins, W - ins - 1):
                c = p["D"]
            a.put(x, y, c)
    a.rect(1, 4, 46, 4, p["D"]), a.rect(1, 5, 46, 5, p["L"]), a.rect(1, 6, 46, 6, p["M"]), a.rect(1, 7, 46, 7, p["K"])
    a.rect(0, 17, 47, 17, p["L"]), a.rect(0, 18, 47, 18, p["M"]), a.rect(0, 19, 47, 19, p["K"])
    for x in range(1, 47):
        n = x % 16 if 0 < x % 16 < 15 else 13
        n -= 1 if n < 13 else 0
        n = 12 if x % 16 == 14 else n
        for y in range(20, 27):
            if n == 13 and y > 21:
                continue
            a.put(x, y, d if n in (12,) or y == 26 else l if n == 0 or y == 21 else m)
    for k in range(3):                                                      # a white disc on each curtain
        a.rows(6 + 16 * k, 21, ".www. wwwww wwwww .www.", p)
        if icon:
            a.rows(7 + 16 * k, 22, icon, p)
    return a


def thatch(seed=0):
    p = P[12]
    a = Art(W, 32)
    for y in range(3, 24):
        ins = max(0, 5 - (y - 3) // 2)
        for x in range(ins, W - ins):
            c = "LMMLMMDM"[hsh(x % 8, (y - 4) // 5 + seed, 8)]
            if (y - 4) % 5 == 4:
                c = "D" if hsh(x % 8, y, 3) else "K"
            if y < 7:
                c = "L" if y < 6 else "D"
            if x < ins + 1:
                c = "L"
            if x >= W - ins - 2:
                c = "D"
            if y >= 22:
                c = "K" if y == 23 else "D"
                if y == 23 and hsh(x, 3, 3) == 0:
                    continue
            a.put(x, y, p[c])
    return a


# =================================================================== body
def body(p, back="boards", front="boards", r="abc"):
    """posts, the back, the counter with its whole top showing, and its front. Drawn from y = 24 down"""
    a, (l, m, d) = Art(W, H), [p[c] for c in r]
    a.rect(2, 24, 45, 45, p["K"])
    if back == "boards":
        for y in range(27, 45):
            for x in range(6, 42):
                a.put(x, y, p["K"] if x % 8 == 7 else p["D"])
    if back == "cloth":
        for y in range(27, 45):
            for x in range(6, 42):
                a.put(x, y, d if x % 8 in (6, 7) else m)
    if back == "shelf":
        for y in range(27, 45):
            for x in range(6, 42):
                a.put(x, y, p["D"])
        a.rect(6, 27, 41, 28, p["K"])
        a.rect(6, 38, 41, 38, p["L"]), a.rect(6, 39, 41, 39, p["M"]), a.rect(6, 40, 41, 41, p["K"])
    for x in (2, 42):
        a.rect(x, 24, x, 45, p["L"]), a.rect(x + 1, 24, x + 2, 45, p["M"]), a.rect(x + 3, 24, x + 3, 45, p["K"])
    a.rect(0, 45, 47, 45, p["D"]), a.rect(0, 46, 47, 52, p["L"]), a.rect(0, 53, 47, 53, p["M"])    # counter top, full depth
    a.rect(0, 46, 0, 53, p["D"]), a.rect(47, 46, 47, 53, p["D"])
    if front == "boards":
        for y in range(54, 63):
            for x in range(1, 47):
                a.put(x, y, p["D"] if x % 8 == 7 else p["M"] if x % 8 else p["L"])
        a.rect(1, 54, 46, 54, p["K"]), a.rect(1, 61, 46, 61, p["D"])
    elif front == "cloth":
        for y in range(54, 63):
            for x in range(1, 47):
                a.put(x, y, d if x % 8 == 7 else l if x % 8 == 1 else m)
        a.rect(1, 54, 46, 54, d), a.rect(1, 60, 46, 60, p["w"])
    elif front == "crates":
        for k in range(3):
            x = 1 + 16 * k
            a.rect(x, 54, x + 13, 62, p["K"])
            for y in (55, 58):
                a.rect(x + 1, y, x + 12, y, p["L"]), a.rect(x + 1, y + 1, x + 12, y + 1, p["M"])
            for y in range(55, 62):
                a.put(x + 1, y, p["L"]), a.put(x + 12, y, p["D"])
    a.rect(1, 62, 46, 62, p["K"])
    a.put(0, 63, None)
    return a


def board_sign(a, p, text, x=16):
    """a small white card on the counter's front"""
    a.rect(x, 55, x + 15, 61, p["w"]), a.rect(x, 61, x + 15, 61, p["s"])
    a.rows(x + 4, 55, text, p)


# =================================================================== goods. Each sits on the counter: bottom row at y = 51
def tray(a, p, x, w, fill, y=43):
    """a shallow wooden tray, its inside seen from above, heaped with fill(i, j) -> colour"""
    a.rect(x, y + 4, x + w - 1, y + 8, p["M"]), a.rect(x, y + 8, x + w - 1, y + 8, p["K"])
    a.rect(x, y + 4, x, y + 8, p["L"]), a.rect(x + w - 1, y + 4, x + w - 1, y + 8, p["D"])
    a.rect(x + 1, y + 1, x + w - 2, y + 6, p["D"])
    fill(a, x + 1, y, w - 2)


def heap(p, rows, step):
    """lay one small drawing in two overlapping rows"""
    def f(a, x, y, w):
        hh, ww = len(rows.split()), len(rows.split()[0])
        for j in range(2):
            for x0 in range(x + (j * step // 2), x + w - ww + 1, step):
                a.rows(x0, y - hh + 4 + j * 3, rows, p)
    return f


def produce(a):
    p = P[10]
    tray(a, p, 1, 15, heap(p, "..y.. .xxx. xwxxx xxxxK .xxK.", 4))          # tomatoes
    tray(a, p, 17, 14, heap(p, ".aba. awabb aabbc babbc .bcc.", 5))         # cabbages
    tray(a, p, 32, 15, heap(p, "b.b .b. dee eee eef .f.", 3))               # carrots
    return a


def produce2(a):
    p = P[10]
    tray(a, p, 1, 15, heap(p, ".b. ddb ede ddb ede bdb", 3))                # corn
    tray(a, p, 17, 14, heap(p, ".b.. bcb. yyyi ywyi .yyi", 4))              # aubergines
    tray(a, p, 32, 15, heap(p, "..c.. .dee. deeef eeeff .eff.", 5))         # squash
    return a


def satay(a):
    p = P[8]
    a.rect(3, 44, 30, 50, p["i"]), a.rect(3, 44, 30, 44, p["x"]), a.rect(3, 50, 30, 51, p["y"])
    for x in range(5, 29):
        if x % 2:
            a.put(x, 48, p["f"]), a.put(x, 46, p["c"])
    for k in range(6):
        x = 5 + k * 4
        a.rows(x, 43, "MD KM MD KM MD e. e. d. d.", p)
    for x, y in ((8, 40), (9, 38), (8, 36), (18, 41), (17, 39), (18, 37), (19, 35), (25, 40), (26, 38)):
        a.put(x, y, p["s"])
    a.rows(34, 43, ".wwwwwwww. wsssssssws wdedMMdews wededeeMws .wwwwwwww. ..xxxxxx..", p)
    a.rows(35, 48, "bcbcbcbc", p)
    return a


def scoop(a):
    p = P[9]
    a.rect(2, 43, 45, 52, p["w"]), a.rect(2, 52, 45, 53, p["s"]), a.rect(3, 44, 44, 50, p["b"])
    a.rect(3, 44, 44, 45, p["c"])
    for x, y, n in ((6, 47, 5), (17, 49, 4), (29, 46, 6), (38, 49, 4), (12, 50, 3), (25, 50, 3)):
        a.rect(x, y, x + n, y, p["a"])
    fish = "..w.... .wdew.d wiwdwde .wwew.e"
    for x, y, f in ((7, 46, 0), (22, 46, 1), (33, 47, 0)):
        rows = fish.split()
        a.rows(x, y, " ".join(r[::-1] for r in rows) if f else " ".join(rows), p)
    for x in (9, 33):                                                       # paper scoops hanging from the eave
        a.rows(x, 28, "..L.. ..L.. .eee. ewwse ewsse .eee.", p)
    a.rows(20, 28, "..i.. .asa. aawsb aewsb aewwb .bbb.", p)                # a fish in a bag
    return a


def candyfloss(a):
    p = P[9]
    for k, (l, m, d) in enumerate(("wde", "wab", "wde", "wab", "wde", "wab")):
        x = 1 + k * 8
        q = {**p, "d": p[l] if 0 else p[m], "e": p[d], "w": p[l]}
        a.rows(x, 40, ".ddd.. dwdddd ddddde dddede .dede. ...... ", q)
        a.rect(x + 2, 45, x + 2, 48, p["w"])
        a.rows(x, 48, ".KMK. .MMD. .KKK.", p)
    a.rect(1, 51, 46, 52, p["L"])
    return a


def candyfloss2(a):
    """V2: the same without the plank drawn under it"""
    candyfloss(a)
    a.rect(0, 51, 47, 51, None)


MASKS = {
    "yellow": (8, "i.......i dd.....ed ddd...edd .ddddddd. ddidddidd ddddidddd bbdddddbb .ddddeed. ..eeeee.."),
    "pink": (9, "dd.....dd dedddddde dddddddde dwaddwade dabddabde ddddddddd .ddideed. ..ddeee.. ........."),
    "fox": (8, "ff.....ff fef...fef ffddfffff fffffffff fwiffiwff ffwwiwwff .fwwwwwf. ..wwwww.. ...sss..."),
    "cat": (9, "cc.....cc cbc...cbc cbbccbbbc cbbbbbbbc cwibbiwbc cbbbibbbc .cwwwwwc. ..cwwwc.. ....c...."),
}


def masks(a, row=28):
    for k, m in enumerate(("yellow", "fox")):                               # red and gold pair share palette 8
        a.rows(8 + k * 8 + (k and 1), row, MASKS[m][1], P[MASKS[m][0]])
    return a


def jars(a):
    p = P[8]
    for k in range(6):
        x = 2 + k * 8
        m, d = ("e", "f") if k % 2 == 0 else ("b", "c")
        a.rows(x, 41, ".ssss. .wwws. .iiii. qMMMMz qwMMMz qwssMz qMMMMz .zzzz.".replace("M", "Q").replace("q", "Q"),
               {**p, "Q": p[m], "z": p[d]})
    for k in range(4):
        x = 9 + k * 8 - (k > 3)
        a.rows(x, 31, ".wws. .iii. qQQQz qwQQz qQQQz qQQQz .zzz.".replace("q", "Q"), {**p, "Q": p["b" if k % 2 else "e"], "z": p["c" if k % 2 else "f"]})
    return a


def coconut(a):
    p = P[10]
    for k in range(4):
        x = 2 + k * 8
        a.rows(x, 42, "....x.. ...x... .swwws. awsssac abbbbbc abbbbbc .bbbcc. ..ccc..", p)
    a.rows(35, 37, "..x... ..x... wwwwws wddddw wdeedw wddddw wddddw wdeedw wdeddw .wwww.", p)
    a.rows(42, 41, ".x.. wwws wdes wdds wdes .ws.", p)
    for k in range(8):                                                      # sugarcane standing at the back
        x = 7 + k * 4
        a.rect(x, 30, x + 1, 41, p["b"])
        a.rect(x, 30, x, 41, p["a"])
        a.put(x, 34, p["c"]), a.put(x + 1, 34, p["c"]), a.put(x, 39, p["c"]), a.put(x + 1, 39, p["c"])
    return a


def flowers(a):
    for k in range(6):
        x = k * 8
        p = P[10] if k % 2 else P[9]
        h = ("dxd", "exe")[k // 2 % 2] if k % 2 else ("dwd", "ede")[k // 2 % 2]
        c = {**p, "1": p[h[0]], "2": p[h[1]], "g": p["b" if k % 2 else "x"], "G": p["c" if k % 2 else "y"]}
        a.rows(x, 37, "..1..1.. .121121. .g1.21g. gg11g1g. .1G121.. .g1G1gG. ..gGgG.. .ssssss. .swwwsi. .swwwsi. ..wwsi.. ..sssi..", c)
    return a


def buns(a):
    p = P[8]
    loaf = ".deee. deeeef eMeMef eeeeef .ffff."
    tray(a, p, 1, 15, heap(p, ".dee. deeef eeeff .fff.", 4))
    tray(a, p, 17, 14, heap(p, "..deef deeeef feMeMf .fff..", 6))
    tray(a, p, 32, 15, heap(p, ".MLM. MwbwM LwwwM .DDD.", 5))
    return a


def prizes(a):
    p = P[8]
    for k, t in enumerate(("i...i. dd.dd. ddddd. didid. bdddb. .ddee. .dede.", "f...f. ff.ff. fffff. fifif. fwwwf. .fffc. .f.fc.",
                           ".bbbb. bbbbbc iiwiii wwwwws wwwwws .wwss.")):
        a.rows(8 + k * 12, 31, t, p)
    for k in range(5):                                                      # bottles to ring
        x = 4 + k * 8
        a.rows(x + 1, 40, ".x. .x. xwy xwy bbc xwy xwy xwy yyy", p)
    a.rows(11, 48, ".eeee. e....e .eeee.", p), a.rows(30, 48, ".bbbb. b....b .bbbb.", p)
    return a


def lantern_pair(a, p=None):
    for x in (0, 41):
        a.rows(x, 27, " ".join(town.LANTERN["red"]), P[8])
    return a


def stall(roof, back, front, goods, p, r="abc", lanterns=False, sign=None, icon=None):
    a = body(P[p], back, front, r)
    goods(a)
    if sign:
        board_sign(a, P[p], sign)
    a.blit({"awning": awning, "tent": tent}[roof](P[p], r) if roof in ("awning", "tent") else
           yatai(P[p], r, icon) if roof == "yatai" else thatch())
    if lanterns:
        lantern_pair(a)
    return a


# =================================================================== small stands
def parasol(p, r, goods):
    """a hand cart under a round parasol, 2 x 3 cells"""
    a, (l, m, d) = Art(32, 48), [p[c] for c in r]
    a.rect(15, 14, 15, 33, p["w"]), a.rect(16, 14, 16, 33, p["x"] if p is P[8] else p["s"])
    import math
    for y in range(1, 19):
        for x in range(32):
            u, v = (x + .5 - 16) / 15.5, (y + .5 - 14) / (12.5 if y < 14 else 4.5)
            if u * u + v * v > 1:
                continue
            ang = math.atan2((y - 5) * 1.6, x + .5 - 16)
            k = int((ang + math.pi) / (math.pi / 5)) % 2
            c = m if k else p["w"]
            if u * u + v * v > .88:
                c = (d if u > .2 or y > 13 else l) if k else p["s"]
            elif k and u < -.2 and y < 11:
                c = l
            a.put(x, y, c)
    a.rows(14, 0, ".ww. mmmd".replace("m", "b").replace("d", "c") if r == "abc" else ".ww. eeef", p)
    a.rect(1, 31, 30, 31, p["D"]), a.rect(1, 32, 30, 36, p["L"]), a.rect(1, 37, 30, 37, p["M"])
    a.rect(1, 32, 1, 37, p["D"]), a.rect(30, 32, 30, 37, p["D"])
    for y in range(38, 45):
        for x in range(2, 30):
            a.put(x, y, d if y == 38 or x % 6 == 5 else m if x % 6 else l)
    a.rect(2, 44, 29, 44, p["K"])
    for cx in (8, 24):                                                      # wheels
        for yy, r_ in enumerate(("..KKK..", ".KMMMK.", "KMLKDMK", "KMKLKDK", "KMDKDMK", ".KDDDK.", "..KKK..")):
            for xx, c in enumerate(r_):
                if c != ".":
                    a.put(cx - 4 + xx, 41 + yy, p[c])
    goods(a)
    return a


def ices(a):
    p = P[9]
    for k, c in enumerate(("de", "ab", "xy", "de")):
        x = 3 + k * 7
        a.rows(x, 26, "..1.. .112. 11122 wwwss .wws. .sss.", {**p, "1": p[c[0]], "2": p[c[1]]})


def kueh(a):
    p = P[8]
    for k in range(4):
        x = 3 + k * 7
        a.rows(x, 28, (".ddd. deeef eeeff .fff.", ".www. wwbws wwwss .sss.")[k % 2], p)
    a.rect(2, 32, 29, 32, p["s"])


def mat(p, r, goods):
    """a cloth spread on the ground, 3 x 2 cells"""
    a, (l, m, d) = Art(W, 32), [p[c] for c in r]
    for y in range(2, 30):
        for x in range(1, 47):
            c = m
            if x in (1, 46) or y in (2, 29):
                c = d
            elif x in (3, 44) or y in (4, 27):
                c = p["w"]
            elif ((x + y) % 8 == 0 or (x - y) % 8 == 0) and 5 < y < 26 and 4 < x < 43:
                c = l
            a.put(x, y, c)
    for x in range(1, 47, 2):
        a.put(x, 30, d), a.put(x, 1, d)
    goods(a)
    return a


def pots(a):
    p = P[8]
    pot = "..MMMM.. .MKKKKM. ..LMMD.. .LLMMMD. LLMMMMMD LLddddMD LMMMMMMD .MMMMDD. ..KKKK.."
    blue = "..xxxx.. .xiiiix. ..wxxy.. .wwxxxy. wwxxxxxy wwbbbbxy wxxxxxxy .xxxxyy. ..iiii.."
    for k in range(4):
        a.rows(5 + 10 * k, 6, (pot, blue)[k % 2], p)
        a.rows(7 + 10 * k - 2, 17, (blue, pot)[k % 2], p)


def veg_mat(a):
    p = P[10]
    for k in range(4):
        a.rows(6 + 10 * k, 6, (".aaba. awabab aabbbc babbbc .bbcc.", "..cc.. .deee. deeeef eeefef .eeff.")[k % 2], p)
        a.rows(6 + 10 * k, 14, ("..b.b. ...b.. ..dee. ..eee. ..eef. ...f..", "..b... .xxx.. xwxxK. xxxxK. .xKK..")[k % 2], p)
        a.rows(6 + 10 * k, 21, ("bbcb.. .yyyi. ywyyyi .yyyi.", ".dwdb. dededb .dedb.")[k % 2], p)


def packed():
    """the same stall on a day with no market: frame up, tarpaulin over the counter"""
    p = P[9]
    a = Art(W, H)
    for x in (2, 42):
        a.rect(x, 14, x, 60, p["L"]), a.rect(x + 1, 14, x + 2, 60, p["M"]), a.rect(x + 3, 14, x + 3, 60, p["K"])
    a.rect(0, 12, 47, 12, p["L"]), a.rect(0, 13, 47, 14, p["M"]), a.rect(0, 15, 47, 15, p["K"])
    for x in range(1, 47):                                                  # furled cloth along the beam
        a.put(x, 16, p["a"]), a.put(x, 17, p["b"]), a.put(x, 18, p["b"]), a.put(x, 19, p["c"])
        if x % 11 == 5:
            for y in range(15, 20):
                a.put(x, y, p["w"])
    for y in range(40, 63):
        for x in range(0, 48):
            if y < 44 and not 2 + (44 - y) < x < 45 - (44 - y):
                continue
            c = p["a"] if y < 47 else p["b"]
            if y == 47:
                c = p["a"]
            if y > 47 and (x + (y > 55)) % 9 in (7, 8):
                c = p["c"]
            if y == 62 or x == 47:
                c = p["c"]
            a.put(x, y, c)
    for y, n in ((44, 0), (52, 0)):
        for x in range(0, 48):
            a.put(x, y + (1 if 16 < x < 31 else 0), p["s"] if x % 3 else p["L"])
    return a


# =================================================================== festival pieces
def arch():
    """harvest gate, 5 x 4 cells: walk under the middle three"""
    p = P[8]
    a = Art(80, 64)
    for x in (5, 69):
        for y in range(8, 62):
            for i, c in enumerate("DLMMDK"):
                a.put(x + i, y, p[c])
        a.rows(x - 1, 59, ".DLMMDK. DDLMMDKK KKDMDKKK", p)
    a.rect(1, 4, 78, 4, p["D"]), a.rect(1, 5, 78, 7, p["L"]), a.rect(1, 8, 78, 9, p["M"]), a.rect(1, 10, 78, 10, p["K"])
    a.rect(16, 2, 63, 18, p["c"]), a.rect(17, 3, 62, 17, p["b"]), a.rect(18, 4, 61, 4, p["a"])
    # wheat sheaf between two harvest suns, no words to translate
    for cx in (27, 52):
        a.rows(cx - 5, 6, "...eded... ..dddddd.. .eddddddf. ddddddddde ddddddddef .eddddddf. ..deddee.. ...fefe...", p)
    a.rows(36, 5, ".d.dd.d. dedddded .eddddf. d.dddd.e .edddef. d.eddf.e ..bbbb.. ..dede.. .d.ee.f. d..ee..f ...ee...", p)
    for x in (12, 64):
        a.rows(x - (x > 40) * 1, 11, " ".join(town.LANTERN["gold"]), p)
    return a


def giant_pumpkin():
    """the weigh-in winner, 2 x 2 cells"""
    p = P[10]
    a = Art(32, 32)
    for y in range(8, 30):
        for x in range(1, 31):
            u, v = (x + .5 - 16) / 15, (y + .5 - 19) / 10.8
            if u * u + v * v > 1:
                continue
            rib = abs(abs(u) - .33 * (1 - v * v) ** .5) < .05 or abs(abs(u) - .72 * (1 - v * v) ** .5) < .05
            c = "d" if u < -.1 and v < -.35 else "e"
            if rib or (u > .55 and v > 0) or v > .72:
                c = "f"
            a.put(x, y, p[c])
    a.rows(12, 4, "..bc.... ..abc... ...abc.. ..aabbc. .abbbbcc ...cc...", p)
    a.rows(18, 8, "bb.ab. abbab. .bb...", p)
    a.rows(13, 16, ".wxxw. xxwwxx xwddwx xwddwx xxwwxx .xxxx. .x..x. xx..xx", p)
    return a


def drum():
    """festival drum on a stand, 2 x 2"""
    p = P[8]
    a = Art(32, 32)
    a.rows(3, 24, "LM.....................MD LLM...................MMD LM......................MD MLLLLLLLLLLLLLLLLLLLLLLLD KKKKKKKKKKKKKKKKKKKKKKKKK LM.....................MD KK.....................KK", p)
    for y in range(3, 27):
        for x in range(2, 30):
            u, v = (x + .5 - 16) / 13.5, (y + .5 - 15) / 11.5
            q = u * u + v * v
            if q > 1:
                continue
            c = "c" if q > .9 else "b" if q > .74 else "i" if q > .68 else "w" if u + v < .4 else "s"
            if .74 < q < .9 and (x + y) % 4 == 0:
                c = "d"
            a.put(x, y, p[c])
    a.rows(12, 11, "..bb..bb .bbb.bbb .bb..bb. ........ bb..bb.. bbb.bbb. .bb..bb.", p)
    return a


STALLS = [
    ("Harvest vegetables", lambda: stall("awning", "boards", "crates", produce, 10)),
    ("Sweetcorn, aubergine and squash", lambda: stall("awning", "boards", "crates", produce2, 10, "def")),
    ("Satay grill", lambda: stall("yatai", "boards", "boards", satay, 8, lanterns=True)),
    ("Goldeen scooping", lambda: stall("awning", "cloth", "cloth", scoop, 9)),
    ("Candyfloss", lambda: stall("awning", "boards", "cloth", candyfloss, 9, "def")),
    ("Festival masks", lambda: stall("yatai", "boards", "boards", mask_wall, 8, "def")),
    ("Honey and jam", lambda: stall("awning", "shelf", "boards", jars, 8, "def")),
    ("Coconut and sugarcane", lambda: stall("thatch", "boards", "boards", coconut, 10)),
    ("Flowers", lambda: stall("tent", "boards", "boards", flowers, 9)),
    ("Ring toss and prizes", lambda: stall("tent", "shelf", "cloth", prizes, 8)),
    ("Bakery", lambda: stall("awning", "boards", "boards", buns, 8)),
]


def mask_wall(a):
    p = P[8]
    for k, m in enumerate(("yellow", "", "fox", "")):
        m and a.rows((7, 7, 32, 32)[k], 28, MASKS[m][1], p)
    for k, t in enumerate(("fox", "yellow", "fox", "yellow")):
        a.rows(1 + k * 12 + (k > 1), 43, MASKS[t][1], p)
    return a


SMALL = [
    ("Shaved ice cart", lambda: parasol(P[9], "abc", ices)),
    ("Kueh cart", lambda: parasol(P[8], "abc", kueh)),
    ("Pottery mat", lambda: mat(P[8], "abc", pots)),
    ("Allotment surplus mat", lambda: mat(P[10], "wsK", veg_mat)),
]
