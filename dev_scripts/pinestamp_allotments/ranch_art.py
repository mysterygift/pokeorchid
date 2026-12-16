"""New art for Pinestamp Ranch (farm phase 8). Every colour is from the farm tileset's own palettes; the barns are solid.py's barn with other widths,
doors and gable signs, so they share most of its tiles. Writes nothing: ranch_map.py packs and draws it.
pieces() -> {name: (Art, shadow base or None, palette)}"""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "..", "pinestamp_tileset"))
from core import *                                                          # noqa: E402,F401,F403
import farm2 as F                                                           # noqa: E402
import solid as S                                                           # noqa: E402
grass = F.grass

chamfer, Stage = depth.chamfer, depth.Stage
# The milking shed is drawn red like the barn and packed with palette 11, so it shares the barn's tiles. On the farm only crops use that palette, which
# here is palette 12 with its three reds swapped for its own glass and steel blues, so no new colours either
P12 = P[12]
COOL = dict(P12); COOL.update({"a": P12["x"], "b": P12["y"], "c": P12["f"]})


# =================================================================== barns
def gable_window(st, p, cx, fy):
    for x in range(34, 46):
        for z in range(34, 45):
            rim = x in (34, 45) or z in (34, 44)
            c = ("w" if x == 34 or z == 44 else "s") if rim else "i"
            if not rim and z < 40:
                h = 40 - abs(x - 39.5) * .6
                c = "i" if z > h else "L" if z > h - 2 and x < 42 else "M" if x < 42 else "D"
            st.dot(int(cx - 39.5) + x, fy, z, p[c])
    for x in range(33, 47):
        st.dot(int(cx - 39.5) + x, fy + 1, 34, p["w"]), st.dot(int(cx - 39.5) + x, fy + 1, 33, p["f"])


# 12 x 11, painted on a cream board in the gable: what the building's for
EMBLEM = {
    "milk": "....eeee.... ....deef.... ...eeeeef... ....deef.... ...ddeeef... ...dweeef... ...dweeef... ...dweeef... ...deeeef... ...eeffff... ............",
    "egg": "............ ....wwws.... ...wwwwws... ..wwwwwwws.. ..wwwwwwss.. ..wwwwwwss.. ..swwwwsss.. LMLssssssLML .DMLMDLMDMD. ..DDKDDKDD.. ............",
}


def gable_board(st, p, cx, fy, what):
    rows = EMBLEM[what].split()
    for x in range(32, 48):
        for z in range(33, 47):
            rim = x in (32, 47) or z in (33, 46)
            c = ("w" if x == 32 or z == 46 else "D") if rim else "L"
            j, i = 45 - z, x - 34
            if not rim and 0 <= j < 11 and 0 <= i < 12 and rows[j][i] != ".":
                c = rows[j][i]
            st.dot(int(cx - 39.5) + x, fy, z, p[c])


def barn(w=80, gable="hay", doors="shut", p=P12, windows=1):
    """solid.py's barn. w: 80 or 112. doors: shut, or open on a straw floor"""
    a = Art(w, 80); st = Stage(a, 78); H = 36; cx = w / 2 - .5; m = w // 2 - 40
    posts = (9, w - 11)

    def wall(x, z, f):
        if z == 0:
            return p["K"] if f != "r" else p["i"]
        if z > H - 7:
            return p["c"] if f != "r" else p["i"]
        for q in posts:
            if x in (q, q + 1):
                return p["w"] if x == q else p["s"]
        if f == "l":
            return p["b"] if x % 4 == 3 else p["a"]
        if f == "r":
            return p["c"]
        return p["c"] if x % 8 == 7 else p["a"] if x % 8 == 0 and z > 2 else p["b"]
    st.block(chamfer(3, w - 4, -32, 0, 6), 0, H, p["c"], wall)
    S.hipped(st, p, 0, w - 1, -35, 2, H - 1, 15, 15, S.TIN, [p["d"], p["f"]], "sde", cut=5, lap=8)
    top, fy = 56, 3
    for y in range(-17, fy + 1):
        for x in range(27 + m, 53 + m):
            u = abs(x - cx); z = int(top - u)
            for k in (0, 1):
                left = x < cx
                c = ("s" if y % 4 < 2 else "d") if left else ("e" if y % 4 < 3 else "f")
                if u < 1:
                    c = "s"
                if y == fy:
                    c = "w" if left else "s"
                st.dot(x, y, z - k, p[c])
    for x in range(29 + m, 51 + m):
        u = abs(x - cx)
        for z in range(33, int(top - u) - 1):
            st.dot(x, fy - 1, z, p["c" if (x - m) % 8 == 7 or z > top - u - 4 or x == 50 + m else "a" if x == 29 + m else "b"])
    gable_window(st, p, cx, fy) if gable == "hay" else gable_board(st, p, cx, fy, gable)
    for x in range(23, 57):
        for z in range(0, 29):
            e = min(x - 23, 56 - x, 28 - z)
            if e < 2:
                c = "w" if (x < 25 or z == 28) else "s"
            elif doors == "open":                                           # you look in at a floor of straw, and the dark behind it
                c = "i" if z > 11 else "K" if z > 9 else "D" if hsh(x, z, 5) == 0 or z > 7 else "M"
                if x in (25, 26) and z <= 11:
                    c = "K"
                if 29 <= x <= 37 and z in (10, 11, 12, 13, 14, 15):           # a bale at the back
                    c = "K" if z == 10 else "D" if x in (31, 35) else "L" if z > 13 else "M"
            elif e == 2 and (z == 26 or x == 25):
                c = "i" if z == 26 else "c"
            else:
                k = 0 if x < 40 else 1; lx = x - (25, 40)[k]
                c = "a" if lx == 1 else "b"
                if lx in (14, 15) or x in (39, 40):
                    c = "c"
                elif z in (13, 14):
                    c = "w" if z == 14 else "s"
                elif z < 26:
                    h = (z - 1 if z < 13 else z - 15) * 12 / 11; q = lx - 1
                    c = "w" if abs(q - h) < 1 or abs((12 - q) - h) < 1 else "c" if abs(q - h - 1) < .8 or abs((12 - q) - h - 1.2) < .8 else c
            if z == 0:
                c = "f"
            st.dot(x + m, 1, z, p[c])
    if doors == "open":                                                     # the leaves slid along their rail, over the walls
        for side in (-1, 1):
            for lx in range(11):
                for z in range(1, 27):
                    x = (22 - lx if side < 0 else 57 + lx) + m
                    c = "w" if lx in (0, 10) or z in (1, 26, 13) else "a" if x % 4 == 0 else "b"
                    c = "s" if c == "w" and (lx == (0 if side < 0 else 10)) else c
                    if c in "ab" and abs(lx - 1 - ((z - 1) % 13) * .72) < .9:
                        c = "w"
                    st.dot(x, 2, z, p[c])
    r = (11, 69) if doors == "open" else (22, 58)
    for x in range(*r):
        st.dot(x + m, 3, 30, p["s"]), st.dot(x + m, 4, 30, p["d"]), st.dot(x + m, 4, 29, p["f"])
    glass = [] if doors == "open" and w == 80 else [13, w - 21] + ([29, w - 37] if w > 80 and doors == "shut" else [])
    for x0 in glass:
        for x in range(x0, x0 + 9):
            for z in range(11, 22):
                rim = x in (x0, x0 + 8) or z in (11, 21)
                c = ("w" if x == x0 or z == 21 else "s") if rim else "w" if x == x0 + 4 or z == 16 else "y" if z < 16 or x > x0 + 4 else "x"
                st.dot(x, 1, z, p["f" if not rim and z == 20 else c])
        for x in range(x0 - 1, x0 + 10):
            st.dot(x, 2, 11, p["w"]), st.dot(x, 3, 11, p["s"]), st.dot(x, 3, 10, p["c"])
    out, lit = dict(OUT_D[12]), dict(OUT_L[12])
    for c in "abc":
        out[p[c]] = p["c"]
    lit[p["a"]] = p["b"]
    return depth.sel_out(a, out, lit, 3)


# =================================================================== paddock furniture: palette 8, the fence's own wood
def trough(full=True):
    """two cells long: you look down into it"""
    p = P[8]; a = Art(32, 16); st = Stage(a, 14)
    for x0 in (4, 24):                                                      # feet, under each end
        st.block(chamfer(x0, x0 + 3, -7, 0, 0), 0, 3, p["D"], p["K"])
    plan = chamfer(1, 30, -9, 1, 1); well = chamfer(3, 28, -7, -1, 1)

    def top(x, y):
        if (x, y) not in well:
            return p["L"] if y < 0 or x < 3 else p["M"]
        if y == -7 or (y == -6 and not full):
            return p["K"]
        if not full:
            return p["D"] if hsh(x, y, 7) else p["K"]
        n = hsh(x, y + 9, 6)
        return p["f"] if n == 0 or x == 28 else p["d"] if n in (1, 2) and y < -3 else p["e"]
    st.block(plan, 2, 7, top, lambda x, z, f: p["K"] if z == 2 or x in (9, 22) else p["L"] if z == 6 else p["D"] if z == 4 else p["M"])
    return F.outline(a, 8)


def hay_rack():
    """a cradle of slats heaped with hay, two cells wide and two tall"""
    p = P[8]; a = Art(32, 32); st = Stage(a, 30)
    for x in (3, 26):                                                       # legs
        for y in (-8, 0):
            for z in range(0, 18):
                for k in range(3):
                    st.dot(x + k, y, z, p["LMD"[k] if z > 1 else "K"])
    for x in range(5, 27):                                                  # the cradle: hay behind slats, narrowing downwards
        for z in range(5, 17):
            if not 5 + (16 - z) * .35 <= x <= 26 - (16 - z) * .35:
                continue
            k = (x - 5) % 5
            c = "L" if k == 1 else "D" if k == 2 else "K" if z == 5 else "f" if hsh(x, z, 3) == 0 or z < 9 else "e"
            st.dot(x, -1, z, p["M" if c == "L" and z < 8 else c])
    heap = {(x, y) for x in range(2, 30) for y in range(-9, 1) if ((x - 15.5) / 13.8) ** 2 + ((y + 4.5) / 5.2) ** 2 <= 1}
    st.surface(heap, lambda x, y: 17 + 4 * max(0, 1 - ((x - 15.5) / 14.5) ** 2 - ((y + 4.5) / 6) ** 2) ** .6,
               lambda x, y, z: p["f"] if hsh(x, y, 11) == 0 else p["d"] if hsh(x // 2, y, 4) and x + y < 14 else p["e"], [p["e"]])
    for x in range(3, 29):                                                  # the top rail, in front of the heap
        st.dot(x, 1, 17, p["L"]), st.dot(x, 1, 16, p["M"]), st.dot(x, 1, 15, p["K"])
    for x, n in ((8, 4), (15, 3), (23, 5)):                                 # wisps over the rail
        for k in range(n):
            st.dot(x, 2, 18 - k, p["d"]), st.dot(x + 1, 2, 18 - k, p["e"])
    return F.outline(a, 8)


def gate(state):
    """shut: two cells wide, in the fence's line. open: the left and right leaves swung into the paddock, one cell each"""
    p = P[8]
    if state == "shut":
        a = Art(32, 16)
        for x in range(1, 31):
            for y, c in ((4, "L"), (5, "D"), (8, "L"), (9, "D"), (12, "L"), (13, "K")):
                a.put(x, y, p[c])
        for leaf in (0, 1):                                                 # a brace across each leaf
            for k in range(13):
                x = (2 + k) if leaf == 0 else 29 - k
                y = 12 - round(k * 8 / 12)
                a.put(x, y, p["M"]), a.put(x, y + 1, p["K"] if a.get(x, y + 1) is None else a.get(x, y + 1))
        for x in (1, 14, 16, 29):
            for y in range(3, 15):
                a.put(x, y, p["L"]), a.put(x + 1, y, p["D"])
            a.put(x, 14, p["K"]), a.put(x + 1, 14, p["K"])
        for k in range(14, 18):                                             # the latch
            a.put(k, 8, p["x"]), a.put(k, 9, p["y"])
        return a
    a = Art(16, 16)                                                         # seen along its length: top rail and posts at each end
    for y in range(0, 14):
        a.put(6, y, p["L"]), a.put(7, y, p["M"]), a.put(8, y, p["D"])
    for y in (0, 11):
        a.rows(5, y, ".LM. LMMD LMDK KMDK .KK.", p)
    for y in range(5, 11):
        a.put(9, y, p["K"])
    return a if state == "left" else a


SIGN_ART = {                                                                # 12 x 7, for a board on a post
    "fleece": "..wwwwww.... .wwswwswwii. .wswwwwwiii. .wwwswwwwii. .swwwwsws... ..i.ii.i.... ............",
    "milk": ".....xxy.... ....wxxy.... .....xy..... ....wxxy.... ...wwxxxy... ...wwxxxy... ...xxxyyy...",
    "egg": ".....ww..... ....wwws.... ...wwwwss... ...wwwwss... .dewwwssfef. ..edfefdef.. ............",
    "bed": "............ .K.......... .Kwwaabbbc.. .Ksabbbbbc.. .KKKKKKKKK.. .K.......K.. ............",
    "rosette": "....abbc.... ...abddbc... ...bdwedb... ...abdebc... ....bbcc.... ...bc..bc... ...b....c...",
    "barn": ".....bb..... ....bbbb.... ...bbwwcc... ..bbbwwccc.. ..bwwiiwwc.. ..bwwiiwwc.. ............",
}


def sign(what):
    """the farm's plot marker with another picture on it"""
    p = P[8]; a = Art(16, 16)
    for n, b in F.small():
        if n == "Plot marker":
            a.blit(b)
    a.rows(2, 1, """
        .LLLLLLLLLL.
        LLLLLLLLLLMD
        KddddddddddK
        KddddddddddK
        KddddddddddK
        KddddddddddK
        KddddddddddK
        KddddddddddK
        KddddddddddK
        .KKKKKKKKKK.""", p)
    a.rows(2, 3, SIGN_ART[what], p)
    for y in range(11, 16):
        for x in range(16):
            a.px[y][x] = None
    a.rows(2, 11, "....LMDK.... ....LMDK.... ...KLMDKK... ....KKKK....", p)
    return a


def nest():
    """straw and two eggs, beside the hatchery's door"""
    p = P[8]; a = Art(16, 16)
    a.mask(depth.oval(15, 9), lambda x, y: p["f"] if hsh(x, y, 4) == 0 else p["e"] if y > 4 or x > 10 else p["d"], 0, 6)
    a.mask(depth.oval(10, 5), p["D"], 3, 7)
    for x, y in ((4, 4), (8, 5)):
        a.rows(x, y, ".ww. wwws wwws wwss .ss.", p)
    return F.outline(a, 8)


def churn():
    """a milk churn"""
    p = P[8]; a = Art(16, 16); st = Stage(a, 13); metal = [p["w"], p["s"], p["x"], p["y"]]
    depth.turned(st, 8, 0, [4.6] * 7 + [4.0, 3.0, 2.6, 2.6, 3.4], 0, metal)
    return F.outline(a, 8)


def bin_():
    """the feed bin by the barn: a chest with a lid that slopes towards you"""
    p = P[8]; a = Art(16, 32); st = Stage(a, 30)
    st.block(chamfer(1, 14, -9, 0, 1), 0, 8, p["M"], lambda x, z, f: p["K"] if z == 0 or x % 5 == 0 else p["L"] if x % 5 == 1 else p["M"] if z > 2 else p["D"])
    st.surface({(x, y) for x in range(0, 16) for y in range(-10, 2)}, lambda x, y: 12 - (y + 10) * .35,
               lambda x, y, z: p["L"] if y < -8 else p["D"] if x % 8 == 7 else p["M"] if y > -1 else p["L"] if (x + y) % 9 == 0 else p["M"], [p["D"], p["K"]])
    for x in range(7, 10):
        st.dot(x, 2, 7, p["x"]), st.dot(x, 2, 6, p["y"])
    return F.outline(a, 8)


# =================================================================== worn grass: nine blocks, ragged at the edge
def worn():
    """3 x 3 blocks, so a patch can be any size: grazed short and gone yellow, in the grass's own palette (General 2). Ragged at the
    edge, with the grass's own marks still showing"""
    a = Art(48, 48); yellow, pale, dark = (131, 197, 98), (180, 255, 131), (57, 139, 49)
    wob = (1, 2, 4, 5, 4, 2, 1, 0, 1, 3, 3, 2, 0, 0, 2, 2)                  # how far the edge wanders, every 16 px
    for y in range(48):
        for x in range(48):
            l, r, t, b = x - wob[y % 16], 47 - x - wob[(y + 5) % 16], y - wob[(x + 3) % 16], 47 - y - wob[(x + 9) % 16]
            cx, cy = max(0, 11 - min(l, r)), max(0, 11 - min(t, b)); e = min(l, r, t, b, 10.5 - (cx * cx + cy * cy) ** .5) - 1
            if e < 0:
                continue
            g = grass(x, y); n = hsh(x % 16, y % 16, 7)
            q = pale if g == G0 and n < 2 else dark if g in (G2, G3) and n == 0 else g if g != G1 else yellow
            if e < 3 and (x % 16 * 5 + y % 16 * 3) % 7 < 3 - e:                # thins out towards the edge
                q = g
            a.put(x, y, q)
    return a


def pieces():
    """name: (art, the base its shadow falls from, palette it needs)"""
    return {
        "Barn, open": (barn(doors="open"), (3, 46, 76, 78), 12),
        "Milking shed": (barn(gable="milk"), (3, 46, 76, 78), 11),
        "Big barn": (barn(112, doors="open"), (3, 46, 108, 78), 12),
        "Trough, full": (trough(), (2, 8, 29, 14), 8), "Trough, empty": (trough(False), (2, 8, 29, 14), 8),
        "Hay rack": (hay_rack(), (3, 22, 28, 30), 8),
        "Gate, shut": (gate("shut"), None, 8), "Gate, open": (gate("left"), None, 8),
        "Feed bin": (bin_(), (1, 22, 14, 30), 8), "Milk churn": (churn(), (4, 8, 12, 13), 8), "Nest": (nest(), None, 8),
        **{"Sign, " + k: (sign(k), (6, 12, 9, 13), 8) for k in ("fleece", "egg", "bed", "rosette")},
        "Worn grass": (worn(), None, 2),
    }


if __name__ == "__main__":                                                  # a quick look: ranch_art.py out.png
    from PIL import Image
    import sheet as Z
    q = pieces(); im = Z.ground(40, 24); x = y = 8; h = 0
    for n, (a, b, _) in q.items():
        if x + a.w + 8 > im.width:
            x, y, h = 8, y + h + 8, 0
        if b:
            for c in depth.ground_shadow(*b, 3):
                if a.get(*c) is None:
                    im.putpixel((x + c[0], y + c[1]), G3)
        Z.paste(im, a, x, y); x += a.w + 10; h = max(h, a.h)
    im.resize((im.width * 3, im.height * 3), 0).save(sys.argv[1])
