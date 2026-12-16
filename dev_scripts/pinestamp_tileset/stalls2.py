"""V2 stalls: the same goods and colours as stalls.py on rebuilt stands. Each stall is two drawings, the way the game layers it:
  back    bottom layer: the rear wall, its shelf or hangings, the floor and the posts
  front   top layer: the roof, the goods, and the counter with its corners cut and its whole top showing
so a vendor on row 2 stands between them, and every stall shares the same back tiles."""
import math
from core import *  # noqa: F401,F403
import stalls as V1
import town2

W, H = 48, 64
chamfer, Stage = depth.chamfer, depth.Stage


def ramp(p, r):
    return [p[c] for c in r]


# =================================================================== roofs, rows 2-27
def hip_parts(x, y, top=3, back=9, eave=18, inset=8):
    """which face of a hipped roof a pixel is on: None outside, l, f or r"""
    if y < top or y > eave:
        return None
    i = inset * (eave - y) / (eave - top)
    s = max(0, inset * (back - y) / (back - top)) if y < back else 0
    u = min(x, W - 1 - x)
    if u < s - .5:
        return None
    return "f" if u >= i - .5 else "l" if x < W / 2 else "r"


def valance(a, p, r, y0=19, white=True):
    """hanging cloth: one scallop per 8 px, each a soft fold lit from the left"""
    l, m, d = ramp(p, r)
    for x in range(W):
        stripe = (x + 4) // 8 % 2 == 0 or not white
        n = (x + 4) % 8
        low = (3, 5, 6, 7, 7, 6, 5, 3)[n] + y0
        for y in range(y0, low + 1):
            c = (l if n == 1 and y > y0 else d if n == 7 or y == low or y == y0 else m) if stripe else \
                (p["s"] if n > 4 or y in (low, y0) else p["w"])
            a.put(x, y, c)


def awning(p, r="abc"):
    a, (l, m, d) = Art(W, 32), ramp(p, r)
    for y in range(3, 19):
        for x in range(W):
            f = hip_parts(x, y)
            if not f:
                continue
            stripe = (x + 4) // 8 % 2 == 0
            if f == "f":
                c = (l if y < 8 else m) if stripe else p["w"] if y < 14 else p["s"]
                if y == 18:
                    c = l if stripe else p["w"]                             # the fold at the eave catches the light
                if y == 3:
                    c = m if stripe else p["s"]
            else:                                                           # ends: stripes run down the other way
                k = (y - 3) // 4 % 2 == 0
                c = (l if k else p["w"]) if f == "l" else (d if k else p["s"])
            if f == "f" and x < W / 2 and hip_parts(x - 1, y) == "l":
                c = l if y > 4 else m
            if f == "f" and x > W / 2 and hip_parts(x + 1, y) == "r":
                c = d
            a.put(x, y, c)
    valance(a, p, r)
    return a


def tent(p, r="abc"):
    """peaked tent: four panels sagging from the pole, corner seams, scalloped edge"""
    a, (l, m, d) = Art(W, 32), ramp(p, r)
    top, eave, back = 2, 18, 10
    for y in range(top, eave + 1):
        g = (y - top) / (eave - top)
        hw = 24 * g ** 1.18
        for x in range(W):
            u = x + .5 - 24
            if abs(u) <= hw:
                s = u / max(hw, .5)
                k = int((s + 1) * 2.5)
                c = [m, p["w"], m, p["w"], m][min(4, max(0, k))] if g > .1 else m
                c = {m: l if u < 0 and g < .5 else m, p["w"]: p["w"] if s < .3 and y < 15 else p["s"]}[c]
                if abs(u) > hw - 1:
                    c = l if u < 0 else d
                if y == eave:
                    c = l if c in (m, l, d) else p["w"]
            else:
                q = (back - top) * (abs(u) / 24) ** .8
                if y - top < q:
                    continue
                k = (abs(u) - hw) / max(1, 24 - hw)
                c = (p["w"] if k < .5 else l) if u < 0 else (d if k < .5 else p["s"])
                if y - top < q + 1:
                    c = (m if u < 0 else d) if k >= .5 or u > 0 else p["s"]
            a.put(x, y, c)
    valance(a, p, r)
    for j, t in enumerate((".lm.", "lmmd", "lmmd", ".dd.")):
        for i, ch in enumerate(t):
            if ch != ".":
                a.put(22 + i, j, {"l": l, "m": m, "d": d}[ch])
    return a


def yatai(p, r="abc"):
    """pitched plank roof: the back slope, a ridge log, two courses of planks, then a split curtain on a rail"""
    a, (l, m, d) = Art(W, 32), ramp(p, r)
    for y in range(2, 19):
        for x in range(W):
            if y < 5:
                c = "D" if x % 6 != 5 else "K"                              # back slope, tilted away
            elif y < 12:
                c = "L" if x % 6 == 0 else "K" if x % 6 == 5 else "M"
                if y == 11:
                    c = "D"
                if y == 8 and x % 6 == 2:
                    c = "D"
            else:
                c = "L" if (x + 3) % 6 == 0 else "K" if (x + 3) % 6 == 5 else "M"
                if y == 12:
                    c = "L"
                if y == 15 and (x + 3) % 6 == 3:
                    c = "D"
            if x in (0, 1) and y > 4:
                c = "L"
            if x in (46, 47) and y > 4:
                c = "D" if x == 46 else "K"
            if (y < 5 and x in (0, 47)) or (y == 2 and x in (1, 46)):
                continue
            a.put(x, y, p[c])
    for x in range(1, 47):                                                  # ridge log
        for y, c in ((4, "L"), (5, "L"), (6, "M"), (7, "K")):
            a.put(x, y, p[c if 1 < x < 46 or c == "K" else "D"])
    for x in range(W):
        a.put(x, 17, p["L"] if x < 46 else p["D"]), a.put(x, 18, p["D"]), a.put(x, 19, p["K"])
    for x in range(1, 47):                                                  # curtain: three cloths, soft folds
        n = x % 16
        for y in range(19, 28):
            if n in (0, 15) and y > 21:
                continue
            if y == 27 and n in (1, 14, 7, 8):
                continue
            c = d if y == 19 or n in (14, 15) or (y == 27) or (y == 26 and n in (1, 14, 7, 8)) else l if n in (1, 2) else m
            if n in (5, 10) and y > 22:
                c = d if n == 10 else m
            a.put(x, y, c)
    for k in range(3):
        a.rows(5 + 16 * k, 21, ".wwws. wwwwss wwwwss wwwwss .wsss.", p)
    return a


def thatch():
    """hipped thatch in four courses; each is lit at its top and frays dark over the next"""
    p = P[12]
    a = Art(W, 32)
    for x in range(W):
        for y in range(2, 24):
            f = hip_parts(x, y, 2, 10, 22, 9) if y < 23 else ("f" if hsh(x % 8, 5, 3) else None)
            if not f:
                continue
            t = (y - 2 + hsh(x // 2 % 8, 1, 2)) % 5
            c = "LLMMD"[t]
            if hsh(x % 8, y % 5, 7) == 0:
                c = {"L": "M", "M": "D", "D": "D"}[c]
            if f == "l":
                c = "LLLMM"[t]
            if f == "r":
                c = {"L": "M", "M": "D", "D": "K"}[c]
            if y < 5:
                c = ("L", "L", "D")[y - 2]
                if x in (9, 38) or x % 8 == 4:
                    c = "K" if y > 2 else "D"
            if y >= 22:
                c = "D" if y == 22 else "K"
            a.put(x, y, p[c])
    return a


# =================================================================== the stand
def back(p, kind="boards", r="abc"):
    """rear wall set back from the counter, its foot and the floor in front of it, then the posts"""
    a, (l, m, d) = Art(W, H), ramp(p, r)
    for y in range(22, 41):
        for x in range(4, 44):
            c = p["K"] if y < 28 or x % 8 == 7 else p["D"]
            if kind == "cloth" and y >= 26:
                n = x % 8
                c = d if y < 28 or n in (0, 7) else l if n == 3 else m
            if y == 40:
                c = p["K"]
            a.put(x, y, c)
    if kind == "shelf":
        a.rect(6, 37, 41, 37, p["L"]), a.rect(6, 38, 41, 38, p["M"]), a.rect(6, 39, 41, 40, p["K"])
    for y in range(41, 48):
        for x in range(4, 44):
            a.put(x, y, p["D"] if y < 43 else p["M"])
    for x in (2, 42):
        for y in range(22, 48):
            for i, c in enumerate("LMMK"):
                a.put(x + i, y, p["K" if y < 27 else c])
        if x == 2:
            for y in range(27, 40):
                a.put(6, y, p["K"])
    return a


def counter(p, kind="boards", r="abc"):
    """plan 48 x 11 with its corners cut, 10 high: body, then a slab of worktop that overhangs it"""
    a, (l, m, d) = Art(W, H), ramp(p, r)
    st = Stage(a, 62)

    def side(x, z, f):
        if z == 0:
            return p["K"]
        if kind == "cloth":
            n = x % 8
            c = l if f == "l" or n == 2 else d if f == "r" or n in (6, 7) else m
            if z > 6:
                c = d
            return (p["w"] if f != "r" and n < 6 else p["s"]) if z == 2 else c
        if z > 6:
            return p["K"]
        if kind == "crates" and f == "f":
            n = x % 16
            if n in (0, 15) or z == 5:
                return p["K"]
            return p["L" if n == 1 else "D" if n == 14 else "L" if z in (4, 2) else "M" if z != 1 else "D"] if z != 3 else p["D"]
        return p["L" if f == "l" else "D" if f == "r" else "K" if x % 8 == 7 else "L" if x % 8 == 0 else "M"]
    st.block(chamfer(1, 46, -9, -1, 3), 0, 8, p["K"], side)
    slab = chamfer(0, 47, -10, 0, 3)
    st.block(slab, 8, 10, lambda x, y: p["D"] if (x, y - 1) not in slab else p["L"],
             lambda x, z, f: p["L" if f == "l" else "D" if f == "r" else "M"] if z == 9 else p["D" if f != "r" else "K"])
    return a


def split(draw, cut):
    """V1's goods, parted into what hangs at the back and what stands on the counter; each edged in its own ramp"""
    a = Art(W, H)
    draw(a)
    b, f = Art(W, H), Art(W, H)
    for y in range(H):
        for x in range(W):
            if a.px[y][x]:
                (b if cut(x, y) else f).put(x, y, a.px[y][x])
    return depth.edge_shade(b, DARK), depth.edge_shade(f, DARK)


def stand_outline(a, n, r, roof):
    """white cloth takes the deep tone of its own stripes, white goods the wood's: the same palette slots on every stall, so the
    roofs still share their tiles"""
    p = P[n]
    hi, lo = Art(a.w, a.h).blit(a), Art(a.w, a.h).blit(a)
    soft = {**OUT_L[n], p["w"]: p["s"], p["s"]: p["s"]}
    depth.sel_out(hi, {**OUT_D[n], p["w"]: p[r[2]], p["s"]: p[r[2]]}, soft)
    depth.sel_out(lo, {**OUT_D[n], p["w"]: p["K"], p["s"]: p["K"], p["x"]: p["x"]}, soft)
    for y in range(a.h):
        a.px[y] = (hi if y < roof else lo).px[y]
    return a


ROOFS = {"awning": awning, "tent": tent, "yatai": yatai}


def stall(roof, kind, front, goods, n, r="abc", lanterns=False, cut=lambda x, y: y < 39):
    """-> (back, front)"""
    p = P[n]
    gb, gf = split(goods, cut)
    b = back(p, kind, r)
    depth.cast(b, gb, DARK, 1, 1)
    b.blit(gb)
    f = counter(p, front, r)
    depth.cast(f, gf, {p["L"]: p["M"], p["M"]: p["D"]}, 2, 1)
    f.blit(gf)
    f.blit(thatch() if roof == "thatch" else ROOFS[roof](p, r))
    if lanterns:
        for x in (-1, 41):
            f.blit(town2.lantern("red"), x, 26)
    a = whole((b, f))                                                       # one outline round the stand, whichever layer it lands in
    if roof == "thatch":
        outline(a, 12)
    stand_outline(a, n, r, 27)
    for y in range(H):
        for x in range(W):
            if f.px[y][x]:
                f.px[y][x] = a.px[y][x]
            elif b.px[y][x]:
                b.px[y][x] = a.px[y][x]
    return b, f


def whole(s):
    return Art(W, H).blit(s[0]).blit(s[1])


NONE = lambda x, y: False
STALLS = [
    ("Harvest vegetables", lambda: stall("awning", "boards", "crates", V1.produce, 10, cut=NONE)),
    ("Sweetcorn, aubergine and squash", lambda: stall("awning", "boards", "crates", V1.produce2, 10, "def", cut=NONE)),
    ("Satay grill", lambda: stall("yatai", "boards", "boards", V1.satay, 8, lanterns=True, cut=NONE)),
    ("Goldeen scooping", lambda: stall("awning", "cloth", "cloth", V1.scoop, 9)),
    ("Candyfloss", lambda: stall("awning", "boards", "cloth", V1.candyfloss2, 9, "def", cut=NONE)),
    ("Festival masks", lambda: stall("yatai", "boards", "boards", V1.mask_wall, 8, "def")),
    ("Honey and jam", lambda: stall("awning", "shelf", "boards", jars, 8, "def")),
    ("Coconut and sugarcane", lambda: stall("thatch", "boards", "boards", V1.coconut, 10, cut=lambda x, y: y < 42 and x < 35)),
    ("Flowers", lambda: stall("tent", "boards", "boards", V1.flowers, 9, cut=NONE)),
    ("Ring toss and prizes", lambda: stall("tent", "shelf", "cloth", V1.prizes, 8)),
    ("Bakery", lambda: stall("awning", "boards", "boards", V1.buns, 8, cut=NONE)),
]


def jars(a):
    b = Art(W, H); V1.jars(b)
    for y in range(H):                                                      # the back row stands on the shelf
        for x in range(W):
            if b.px[y][x]:
                a.put(x, y - (1 if y < 39 else 0), b.px[y][x])


# =================================================================== carts
def parasol(n, r, goods):
    p = P[n]
    a, (l, m, d) = Art(32, 48), ramp(p, r)
    st = Stage(a, 43)

    def side(x, z, f):
        if z == 0:
            return p["K"]
        if z > 6:
            return d
        return l if f == "l" or x % 6 == 3 else d if f == "r" or x % 6 == 2 else m
    st.block(chamfer(2, 29, -8, -1, 3), 0, 7, p["K"], side)
    slab = chamfer(1, 30, -9, 0, 3)
    st.block(slab, 7, 9, lambda x, y: p["D"] if (x, y - 1) not in slab else p["L"],
             lambda x, z, f: p["L" if f == "l" else "D" if f == "r" else "M"] if z == 8 else p["D"])
    for cx in (8, 24):
        for yy, t in enumerate(("..KKK..", ".KLMDK.", "KLKMKDK", "KMMLMDK", "KMKMKDK", ".KDDDK.", "..KKK..")):
            for xx, c in enumerate(t):
                if c != ".":
                    a.put(cx - 4 + xx, 41 + yy, p[c])
    g = Art(32, 48); goods(g)
    for y in range(47, -1, -1):                                             # the worktop's deeper now: goods stand 2 px lower
        for x in range(32):
            g.px[y][x] = g.px[y - 2][x] if y > 1 else None
    if n == 8:
        g.rect(2, 34, 29, 34, None)
    g.rect(15, 18, 16, 34, None)
    depth.edge_shade(g, DARK)
    for y in range(16, 36):
        a.put(14, y, p["w"]), a.put(15, y, p["s"]), a.put(16, y, p["y"] if n == 8 else p["c"])
    a.rows(13, 35, ".KKK.", p)
    depth.cast(a, g, {p["L"]: p["M"]}, 2, 1)
    a.blit(g)
    for y in range(0, 21):                                                  # canopy: ten gores on a dome, seen from above
        for x in range(32):
            X, Y = (x + .5 - 16) / 15.8, (y + .5 - 10) / 9.2
            q = X * X + Y * Y
            ang = math.atan2((y + .5 - 6) * 1.5, x + .5 - 16)
            g_ = (ang + math.pi) / (math.pi / 5)
            k, f = int(g_), g_ % 1
            dip = .10 * (2 * abs(f - .5)) ** 2                               # the rim scallops between the ribs
            if q > 1 - dip:
                continue
            v = .42 + .42 * X + .38 * Y
            col = k % 2 == 1
            c = (l if v < .3 else m if v < .72 else d) if col else (p["w"] if v < .62 else p["s"])
            if q > .86 - dip and Y > -.2:
                c = (d if X > -.5 else m) if col else p["s"]                 # its edge turns down
            a.put(x, y, c)
    a.rows(14, 3, ".ww. wwss .yy.".replace("y", "s"), p)
    return stand_outline(a, n, r, 21)


# =================================================================== ground cloths
def mat(n, r, goods):
    p = P[n]
    a, (l, m, d) = Art(W, 32), ramp(p, r)
    shape = {(x, y) for x in range(1, 47) for y in range(1, 30)} - {(1, 1), (46, 1), (1, 29), (46, 29)}
    for x, y in shape:
        c = m
        if x in (3, 44) or y in (3, 26):
            c = p["w"] if x != 44 and y != 26 else p["s"]
        elif ((x + y) % 8 == 0 or (x - y) % 8 == 0) and 4 < y < 25 and 4 < x < 43:
            c = l
        elif x in (1, 2) or y in (1, 2):
            c = l if x == 1 or y == 1 else m
        elif x == 46 or y == 28:
            c = d
        if y == 29:
            c = p["K"]                                                      # the cloth's own thickness
        a.put(x, y, c)
    for x in range(2, 46, 2):
        a.put(x, 30, d)
    for x, y in ((8, 27), (9, 27), (30, 27), (31, 27), (45, 12), (45, 13)):    # a few soft wrinkles
        a.put(x, y, d)
    g = Art(W, 32); goods(g); depth.edge_shade(g, DARK)
    under = {l: m, p["w"]: p["s"]} if d == p["K"] else {l: m, m: d, p["w"]: p["s"]}     # white cloth: no dark step to use
    depth.cast(a, g, under, 1, 1)
    return outline(a.blit(g), n)


SMALL = [
    ("Shaved ice cart", lambda: parasol(9, "abc", V1.ices)),
    ("Kueh cart", lambda: parasol(8, "abc", V1.kueh)),
    ("Pottery mat", lambda: mat(8, "abc", V1.pots)),
    ("Allotment surplus mat", lambda: mat(10, "wsK", V1.veg_mat)),
]


# =================================================================== no market today
def packed():
    p = P[9]
    a = Art(W, H)
    for x in (2, 42):
        for y in range(14, 46):
            for i, c in enumerate("LMMK"):
                a.put(x + i, y, p[c])
    for x in range(W):                                                      # beam with its top face, awning rolled on it
        a.put(x, 9, p["D"]), a.put(x, 10, p["L"]), a.put(x, 11, p["L"]), a.put(x, 12, p["M"]), a.put(x, 13, p["K"])
    for x in range(1, 47):
        for y, c in ((13, "a"), (14, "a"), (15, "b"), (16, "b"), (17, "b"), (18, "c")):
            a.put(x, y, p[c if 1 < x < 46 else "c"])
        if x % 12 in (5, 6):
            for y in range(12, 19):
                a.put(x, y, p["w" if x % 12 == 5 and y < 17 else "s"])
    st = Stage(a, 62)

    def side(x, z, f):
        n = (x + (2 if z < 5 else 0)) % 10
        if z == 0:
            return p["c"]
        if f == "l":
            return p["a"]
        if f == "r":
            return p["c"]
        return p["c"] if n in (7, 8) and z < 9 else p["a"] if n == 1 or z > 9 else p["b"]
    m = chamfer(0, 47, -12, 0, 4)

    def lump(x, y):                                                         # crates under the sheet
        return 11 + max(0, 4 - abs(x - 13) // 3) * (1 if y < -2 else 0) + max(0, 5 - abs(x - 33) // 2) * (1 if y < -3 else 0)
    st.block(m, 0, 11, p["a"], side)
    st.surface(chamfer(1, 46, -11, -1, 4), lump, lambda x, y, z: p["b"] if (z > 11 and (18 <= x <= 24 or x > 37)) or (y in (-2, -3) and lump(x, y - 3) > 11) else p["a"])
    for x in range(1, 47):
        y = 56 + (1 if 14 < x < 33 else 0)
        a.put(x, y, p["w" if x % 4 < 2 else "s"]), a.put(x, y + 1, p["c"])
    return outline(a, 9)


# =================================================================== festival
def arch():
    p = P[8]
    a = Art(80, 64)
    for x in (4, 68):
        for y in range(6, 62):
            for i, c in enumerate("DLLMMMDK"):
                a.put(x + i, y, p[c])
            if hsh(x % 5, y, 9) == 0:
                a.put(x + 4, y, p["D"])
        a.rows(x - 1, 55, ".xxxxxxxx. xwwxxxxxyy xwxxxxxyyy xwxxxxxyyy xxxxxxyyyi yyyyyyyyii .iiiiiiii.", p)      # stone foot
        a.rows(x - 1, 2, "..DDDDDD.. .DLLLLMMD. DLLLLLMMMK DDLLMMMDKK .KKKKKKKK.", p)                             # cap, seen from above

    def beam(x0, x1, y, h):
        for x in range(x0, x1 + 1):
            a.put(x, y, p["D"]), a.put(x, y + 1, p["L"]), a.put(x, y + 2, p["L"])
            for k in range(h):
                a.put(x, y + 3 + k, p["M" if k < h - 1 else "K"])
            if hsh(x, y, 7) == 0:
                a.put(x, y + 4, p["D"])
        for yy in range(y + 1, y + 3 + h):
            a.put(x0, yy, p["L"]), a.put(x1, yy, p["K"])
    beam(0, 79, 7, 4)
    for x in (4, 68):                                                       # posts' shadow line under the beam
        for i in range(8):
            a.put(x + i, 14, p["K"])
    for y in range(8, 25):                                                  # banner, tied to the beam, hanging in folds
        for x in range(15, 65):
            lift = 1 if x % 12 in (0, 1, 11) else 0
            if y > 23 - lift:
                continue
            n = (x - 15) % 12
            c = "a" if n in (1, 2) else "c" if n in (10, 11) else "b"
            if y == 8:
                c = "a"
            if y > 21 - lift:
                c = "e" if y == 22 - lift else "f"
            if x == 64:
                c = "c"
            a.put(x, y, p[c])
    for cx in (27, 52):
        a.rows(cx - 5, 10, "..d.d.d... ...ddd.... .dddddde.. ..dwdddef. ddwddddeee ..ddddeef. .ddddeee.. ...eee.... ..e.e.e...", p)
    a.rows(36, 9, ".d.dd.d. dedddded .eddddf. d.dddd.e .edddef. d.eddf.e ..ssss.. ..dede.. .d.ee.f. d..ee..f ...ee...", p)
    for x in (12, 62):
        a.blit(town2.lantern("gold"), x - 1, 15)
    return outline(a, 8)


def giant_pumpkin():
    """seven lobes round a stalk, on a pallet; the far ones drawn first"""
    p = P[10]
    a = Art(32, 32)
    st = Stage(a, 30)
    slab = chamfer(2, 30, -11, 0, 2)
    st.block(slab, 0, 3, lambda x, y: p["K"] if y % 4 == 3 else p["L"] if y % 4 == 0 else p["M"],
             lambda x, z, f: p["K"] if z == 0 or (z == 1 and x % 10 > 3) else p["M" if f != "r" else "D"])
    for cx, rx, cy, ry in ((16, 5, 13, 8), (10, 6, 14.5, 7.2), (22, 6, 14.5, 7.2), (6, 5.5, 17.5, 6.4), (26, 5.2, 17.5, 6.4), (10.5, 6, 18, 9), (21.5, 6, 18, 9), (16, 5.5, 18.6, 9.3)):
        for y in range(3, 30):
            for x in range(0, 32):
                X, Y = (x + .5 - cx) / rx, (y + .5 - cy) / ry
                q = X * X + Y * Y
                if q > 1:
                    continue
                v = .36 + .30 * X + .34 * Y + (cx - 16) / 45
                c = "d" if v < .16 else "e" if v < .72 else "f"
                if q > .80 and (X > .1 or Y > .6 or (X < -.2 and cx > 8)):
                    c = "f"                                                 # the crease between two lobes
                a.put(x, y, p[c])
    a.rows(12, 4, "...bb... ..abc... ...abc.. .aabbcc. abbcbbbc .bc..bc.", p)
    a.rows(18, 8, ".aab. abbbc bbcbb .c.c.", p), a.rows(8, 8, ".ab. abbc .bc.", p)
    a.rows(12, 15, "..xxxx.. .xxxxxx. xxwwwwxx xxwddwxx xxwddwKx .xwwwwK. ..xxxK.. .xx..xx. .xK..xK.", p)
    return outline(a, 10)
