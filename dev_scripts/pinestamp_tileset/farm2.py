"""V2 allotments: soil, crops, scarecrows, hay, yard things and fence. Buildings are in solid.py, tractor and wagon in vehicles.py.
ground(name, art) gives the soft shadow a piece throws on grass: the bottom layer's own grass tiles with General's dark green."""
from core import *  # noqa: F401,F403
import farm as V1

chamfer, Stage = depth.chamfer, depth.Stage
_g = tsio.Pair("primary/general", "secondary/tosa_port")
_im = __import__("PIL.Image", fromlist=["Image"]).new("RGB", (16, 16)); _g.render_meta(_im, 1, 0, 0)


def grass(x, y):
    """General's own grass, so a bed's edge runs into the field without a seam"""
    return _im.getpixel((x % 16, y % 16))


# =================================================================== soil
def soil(w, h, wet=False):
    """raised ridges, two to a cell, each a long mound with rounded ends; lit along the top, falling into a dark furrow"""
    a = Art(16 * w, 16 * h)
    W, H = a.w, a.h
    hi, m, lo, furrow = (S2, S3, S4, S5) if wet else (S1, S2, S3, S4)
    # ground stays quieter than what stands on it: the ridge is two close tones, the deep one only a line in the furrow
    row = (None, m, m, m, m, lo, lo, lo)
    for y in range(H):
        for x in range(W):
            ex, ey, k = min(x, W - 1 - x), min(y, H - 1 - y), y % 8
            nib = hsh(x // 2 % 8, y // 2 % 8, 5) < 2
            if ex + ey < 3 or (ex == 0 or ey == 0) and (nib or ex + ey < 5):
                a.put(x, y, grass(x, y)); continue
            if ex < 2 or ey < 1:                                            # the trodden rim
                a.put(x, y, furrow); continue
            inset = 2 + (0, 3, 1, 0, 0, 1, 2, 4)[k]
            c = row[k] if ex >= inset else None
            if c is None:
                a.put(x, y, furrow if k == 0 and hsh(x % 16, 0, 7) else lo); continue
            n = hsh(x % 16, k, 13)
            if k == 1 and n in (3, 4, 8) and not wet:
                c = hi
            elif k in (3, 4) and n in (1, 8):
                c = lo
            if x >= W / 2 and ex == inset:
                c = lo
            a.put(x, y, c)
    return a


# =================================================================== crops
def crops():
    """V1's plants, each leaf edged in its own green and standing on a contact shadow"""
    out = []
    for n, v in V1.crops():
        a = Art(v.w, v.h).blit(v)
        if n not in ("Seedlings", "Young plants"):
            depth.edge_shade(a, DARK)
        foot = [(x, y + 1) for y in range(a.h - 1) for x in range(a.w) if a.px[y][x] and not any(a.get(x, y + k) for k in (1, 2, 3))]
        big = n in ("Cabbage", "Pumpkins")
        for x, y in foot:
            if big or (a.get(x - 1, y - 1) and a.get(x + 1, y - 1)) or a.get(x, y - 2):
                a.put(x, y, P[10]["K"])
        out.append((n, a))
        if n == "Strawberries":
            out.append(("Wheat", wheat()))
    return out


# =================================================================== a working bed (docs/orchid/pinestamp_allotments.md)
# Ridged cells are plots, trodden cells are where you walk: a headland behind, a row, a furrow, a row. The bed's rim is drawn in
# the ring of grass cells round it, so every plot is the same metatile wherever it lies: crop x wet or dry, and nothing else.
def plot(wet=False):
    """one 16 x 16 plot, bare: the middle of soil()"""
    s, a = soil(3, 3, wet), Art(16, 16)
    for y in range(16):
        for x in range(16):
            a.put(x, y, s.px[16 + y][16 + x])
    return a


def trodden():
    """16 x 16 of packed earth: flat, paler than the ridges, lightly scuffed. Dry even when the plots are wet"""
    a = Art(16, 16)
    for y in range(16):
        for x in range(16):
            a.put(x, y, S3 if y == 0 else S2 if y == 15 and x % 5 != 2 else S1)
    for x, y, n in ((1, 4, 3), (9, 2, 2), (11, 7, 4), (3, 10, 2), (7, 12, 3), (14, 12, 2)):    # scuffs, longer than they are tall
        for i in range(n):
            a.put((x + i) % 16, y, S2)
    a.put(2, 5, S2), a.put(12, 8, S2), a.put(13, 8, S2), a.put(6, 6, S2)
    return a


ROWS = ("walk", "plot", "walk", "plot")


def bed(w, wet=(), rows=ROWS):
    """(w + 2) x (rows + 2) cells, ring of rim included. wet: {(column, row)} of watered plots"""
    h = len(rows); a = Art(16 * (w + 2), 16 * (h + 2))
    for j, k in enumerate(rows):
        for i in range(w):
            a.blit(trodden() if k == "walk" else plot((i, j) in wet), 16 * (i + 1), 16 * (j + 1))
    x1, y1 = 16 * (w + 1), 16 * (h + 1)
    for x in range(16, x1):                                                 # back and front rims
        n = hsh(x % 16 // 2, 1, 5)
        a.put(x, 15, S3 if n else S4), a.put(x, 14, S3 if n in (1, 2) else None)
        a.put(x, y1, S4), a.put(x, y1 + 1, S4 if n > 1 else None)
    for j, k in enumerate(rows):
        for y in range(16):
            if k == "plot":                                                 # each ridge runs out in a rounded end
                r = y % 8
                d = (0, 2, 3, 3, 3, 3, 2, 1)[r]
                for i in range(d):
                    end = i == d - 1
                    a.put(15 - i, 16 * (j + 1) + y, S4 if end or r > 5 else S3), a.put(x1 + i, 16 * (j + 1) + y, S4 if end or r > 3 else S3)
            else:                                                           # the walk opens onto the grass
                d = (1, 2, 1, 3, 2, 4, 3, 2, 4, 3, 2, 3, 1, 2, 1, 1)[y]
                for i in range(d):
                    c = S2 if i == d - 1 else S1
                    a.put(15 - i, 16 * (j + 1) + y, c), a.put(x1 + i, 16 * (j + 1) + y, c)
    for ty in range(0, a.h, 8):                                             # ring tiles carry their own grass
        for tx in range(0, a.w, 8):
            cell = [(tx + i, ty + j) for j in range(8) for i in range(8)]
            if any(a.px[y][x] for x, y in cell):
                for x, y in cell:
                    if a.px[y][x] is None:
                        a.put(x, y, grass(x, y))
    return a


def wheat():
    """ripe, one plot: ears at uneven heights over their stalks, dark between them; meets its neighbour without a gap"""
    p = P[12]; a = Art(16, 16)
    tops = (2, 4, 1, 3)
    for k, t in enumerate(tops):                                            # behind: ears half hidden, in shade
        x = 4 * k + 2
        a.rows(x, t - 1 if k != 2 else 0, ".D. DMK DDK DMK DDK .K.", p)
        for q in range(16, 19):
            if x + 3 > 16 and q < x + 3:
                for y in range(6):
                    c = ".D. DMK DDK DMK DDK .K.".split()[y][q - x]
                    if c != ".":
                        a.put(q - 16, t - 1 + y, p[c])
    for y in range(8, 15):                                                  # stalks
        for x in range(16):
            a.put(x, y, p["K"] if x % 4 in (3, 0) and y > 8 else p["D"] if x % 4 == 2 or y > 12 else p["M"])
    for k, t in enumerate(tops):
        a.rows(4 * k, t + 2, ".L.. LLM. LMD. LLM. LMD. MMD. .DK.", p)
    for x in (0, 4, 8, 12):                                                 # foot: separate stems on the soil
        a.put(x, 14, None), a.put(x + 3, 14, None)
    return a


def sprinkler():
    """16 x 16, two arms, so the same piece serves both ends of a bed. Matte steel, red cap"""
    p = P[8]; a = Art(16, 16); st = Stage(a, 12)
    metal = [p["s"], p["x"], p["x"], p["y"]]
    depth.turned(st, 8, 0, [3.6, 3.2], 0, metal)
    depth.turned(st, 8, 0, [1.2] * 6, 2, metal)
    for s in (0, 180):
        depth.tube(st, 8, 0, 8, s, 6.0, 1.2, metal)
    depth.turned(st, 8, 0, [2.2, 2.4, 2.2], 7, metal)
    depth.turned(st, 8, 0, [1.7], 10, [p["a"], p["b"], p["b"], p["c"]])
    for x in (1, 13):                                                       # nozzles, tipped up
        a.rows(x, 1, "sx xy", p)
    return outline(a, 8)


# =================================================================== scarecrows
def scarecrow(kind="straw"):
    a = Art(16, 32)
    if kind == "straw":
        # the owner's own, cut from the farm sheet they supplied (drawn there at double size). Its pixels, moved onto palettes 8 and 12
        a.rows(0, 4, """
        ......KKKK......
        .....KeeLeK.....
        ....KedddeLK....
        ..KKLdddLeLMKK..
        .KedLeddeLLMMLK.
        .KedeLLLMMMMLLK.
        ..KKddddeLeLKK..
        ...DKKKKKKKKD...
        ...DxsissixxD...
        ...DswiwwisxD...
        ....DswwwsxD....
        .DDDDDsssxDDDDD.""", P[8])
        a.rows(0, 16, """
        KLMLMDKKKKDLLMDK
        iMDMDMLMDDDMMMDi
        .KDKKLLLLMDKKMK.
        .KK.KMLLLMDK.KK.
        ....KMLMLMDK....
        ....KDMMMMDK....
        ....KKMDMDKK....
        .....KKiDKK.....
        .......Ki.......
        .......Ki.......
        .......Ki.......""", P[12])
    else:
        a.rows(0, 2, """
        .......bc.......
        ......abc.......
        ....dddeeff.....
        ...ddeefeeff....
        ..ddeeefeeeff...
        ..deiieeiieff...
        ..deiieeiieff...
        ..eeeeieeefff...
        ..eeiieeiieff...
        ...eeiiiieff....
        ....ffffff......
        dd...KKKKK....dd
        .d.aaabbbbbcc.d.
        ddLaabbbbbbbcMde
        deMaabbbbbbbcKee
        .e.cabbddbbcc.e.
        ....abbddbbc....
        ....aabbbbcc....
        ....abbbbbcc....
        ....LLMMMDDK....
        ....yyyKyyyK....
        ....yyyKyyyK....
        ....yyyKyyyK....
        ....yyK.yyKK....
        ....dde.dee.....
        ....d.eMDe.e....
        ......LMK.......
        ......LMK.......
        .....KKMKKK.....""", P[10])
    return a


# =================================================================== hay
def bale(st, x0, y, z, w=15, d=8, h=8, p=None):
    """a square bale as a solid: its whole top, two strings running over it and down the front"""
    p = p or P[12]

    def top(x, yy):
        if x - x0 in (3, w - 4):
            return p["D"]
        return p["M"] if hsh(x - x0, (yy - y) % d, 5) == 0 or yy == y - d + 1 else p["L"]

    def side(x, zz, f):
        t = h - (zz - z)
        if zz == z:
            return p["K"]
        if f == "r":
            return p["K"] if t % 3 == 0 else p["D"]
        if x - x0 in (3, w - 4):
            return p["K"]
        if t == 1:
            return p["L"]
        return p["D"] if hsh(x - x0, t, 4) == 0 else p["M"] if f == "f" else p["L"]
    st.block(chamfer(x0, x0 + w - 1, y - d + 1, y, 2), z, z + h, top, side)


def bales(n=1):
    if n == 1:
        a = Art(16, 16); bale(Stage(a, 14), 0, 0, 0, 14, 7, 7); return outline(a, 12)
    a = Art(32, 32)
    st = Stage(a, 30)
    for x, y, z in ((1, 0, 0), (16, 0, 0), (8, -1, 8)):
        bale(st, x, y, z, 14)
    return outline(a, 12)


def round_bale():
    """a roll lying east to west: the barrel lit along its top, its wound end only a sliver"""
    p = P[12]
    a = Art(32, 32)
    r, cy = 11.5, 17
    for x in range(1, 30):
        for y in range(4, 30):
            v = (y + .5 - cy) / r
            if abs(v) > 1:
                continue
            bow = (1 - v * v) ** .5
            x0, x1 = 6 - 4.5 * bow, 25 + 4 * bow
            if not x0 <= x + .5 <= x1:
                continue
            end = ((x + .5 - 6) / 4.5) ** 2 + v * v <= 1
            if end:
                q = (((x + .5 - 6) / 4.5) ** 2 + v * v) ** .5
                c = "K" if q < .2 else "D" if .42 < q < .6 or q > .88 else "L" if v < .2 else "M"
            else:
                k = (x - int(4 * bow)) % 7
                c = "L" if v < -.35 else "M" if v < .40 else "D"
                if k == 6:
                    c = {"L": "M", "M": "D", "D": "K"}[c]                   # net wrap
                if hsh(x, y, 9) == 0 and c != "D":
                    c = {"L": "M", "M": "D"}.get(c, c)
                if v > .82 or x + 1.5 > x1:
                    c = "K"
                elif v < -.88:
                    c = "M"
            a.put(x, y, p[c])
    return outline(a, 12)


# =================================================================== yard
def small():
    w, g, b = P[8], P[10], P[9]
    v1 = dict(V1.small())
    out = []

    a = Art(16, 32)                                                         # rain butt
    st = Stage(a, 26)

    def stave(x, y, z, i):
        if z in (3, 11):
            return (b["s"], b["s"], b["b"], b["c"])[min(3, i)]
        return b["DK"[i > 2]] if x % 4 == 3 else None
    depth.turned(st, 8, 0, [5.6, 6, 6.4, 6.7, 6.9, 7, 7, 7, 6.9, 6.8, 6.6, 6.4, 6.2, 6], 0, [b["L"], b["M"], b["M"], b["D"], b["K"]], stave)
    for y in range(-5, 5):
        for x in range(1, 15):
            q = ((x + .5 - 8) / 6.2) ** 2 + ((y + .5) / 4) ** 2
            q2 = ((x + .5 - 8) / 5) ** 2 + ((y + .2) / 2.9) ** 2
            if q <= 1:
                st.dot(x, y + 30, 14 + 30, b["L" if x + y < 9 else "D"] if q2 > 1 else b["c"] if y < -1 else b["a"] if x < 7 and y > 0 else b["b"])
    for y in range(4, 10):
        a.put(9, y, b["a"]), a.put(10, y, b["b"]), a.put(11, y, b["c"])
    out.append(("Rain butt", outline(a, 9)))

    a = Art(32, 16)                                                         # wheelbarrow: looking down into the tray
    a.rows(2, 1, """
        ........................LM..
        ......................LMD...
        ..yxxxxxxxxxxxxxxxxyMMD.....
        .yxKKKKKKKKKKKKKKKKxyD......
        .xKDDMDDDMDDDDMDDKKKxy......
        .xKMDDDDDDMDDDDDMDKKxy......
        .axxxxxxxxxxxxxxxxxxyc......
        .aabbbbbbbbbbbbbbbbbcc......
        ..aabbbbbbbbbbbbbbbcc.......
        .yyyabbbbbbbbbbbbbcc........
        yxxyyccccccccccccccLLM......
        yxwxyMMMMMMMMMMMMMMMD.......
        yxxxy.....KM....KM..........
        .yyyi.....KK....KK..........""", w)
    out.append(("Wheelbarrow", outline(a, 8)))

    a = Art(32, 32)                                                         # compost bay: box open on top
    st = Stage(a, 30)
    box = chamfer(1, 29, -17, 0, 0)
    inner = chamfer(4, 26, -14, -3, 1)

    def slat(x, z, f):
        k = z % 4
        if x < 4 or x > 26 or 14 <= x <= 16:
            i = (x - (1 if x < 4 else 27 if x > 26 else 14))
            return g["LMK"[i]] if z else g["K"]
        return g["K"] if k == 0 else g["D"] if k == 1 else g["M"] if k == 2 else g["L"]
    st.block(box - inner, 0, 11, lambda x, y: g["L"] if y < -1 and x < 27 else g["M"], slat)
    st.block(inner | chamfer(4, 26, -16, -3, 0), 0, 8, lambda x, y: g["K"], g["K"])
    for x in range(4, 27):                                                  # inside of the rear boards
        for z in range(8, 11):
            st.dot(x, -15, z, g["D" if z != 9 else "K"])
    st.surface(inner, lambda x, y: 8 + 5.5 * max(0, 1 - ((x - 15) / 11.5) ** 2 - ((y + 8) / 7) ** 2) ** .8,
               lambda x, y, z: g["KDDKDMKbDcDK"[hsh(x, y, 12)]] if (x - 15) * .6 + (y + 8) < 4 else g["KKDK"[hsh(x, y, 4)]])
    a.rows(9, 9, "e..b bea. .fc.", g), a.rows(18, 10, "ab.x .bbc", g)
    out.append(("Compost bay", outline(a, 10)))

    a = Art(16, 32).blit(v1["Spade and fork"]); depth.edge_shade(a, DARK)
    a.rows(0, 27, "..DMMD..DMMMD... .DMMDDKDMMDDDK.. .KKKKK.KKKKKK...", w)          # a little heaped earth round each
    out.append(("Spade and fork", a))

    for n, (m, l, d) in {"Crate of tomatoes": ("x", "w", "K"), "Crate of cabbages": ("b", "a", "c"), "Crate of squash": ("e", "d", "f")}.items():
        a = Art(16, 16)
        st = Stage(a, 14)
        box = chamfer(0, 14, -8, 0, 0)
        inner = chamfer(1, 13, -7, -1, 0)
        st.block(box - inner, 0, 6, lambda x, y: g["L"], lambda x, z, f: g["K" if z in (0, 3) or x == 14 else "L" if x == 0 or z in (5, 2) else "D" if x in (4, 9) else "M"])
        st.block(inner, 0, 3, g["K"], g["K"])
        for j in range(3):
            for i in range(4 - j % 2):
                a.rows(i * 3 + 1 + j % 2 * 2, 1 + j * 2, " ".join(("." + m + m + ".", l + m + m + d, m + m + d + d, "." + d + d + ".")), g)
        for x in range(0, 15):
            a.put(x, 8, g["L"] if x < 14 else g["D"])
        out.append((n, outline(a, 10)))

    a = Art(16, 16).blit(v1["Sacks of seed"]); out.append(("Sacks of seed", outline(depth.edge_shade(a, DARK), 10)))
    a = Art(16, 16)                                                         # plot marker
    a.rows(2, 1, """
        .LLLLLLLLLL.
        LLLLLLLLLLMD
        KMMMMMMMMMDK
        KMabMMMabMDK
        KMbcMMMbcMDK
        KMMMeeMMMMDK
        KMMMfMMMMDDK
        .KKKKKKKKKK.
        ....KKKK....
        ....LMMK....
        ....LMMK....
        ....LMDK....
        ...KLMDKK...
        ....KKKK....""", g)
    out.append(("Plot marker", a))
    a = Art(16, 32).blit(v1["Hand pump"]); depth.edge_shade(a, DARK)        # pump, on a round stone
    a.rect(0, 24, 15, 31, None)
    a.rows(1, 23, "...xxssxxx... .xsssssssxxy. xssssssssxxxy xxssssxxxxxyy yyxxxxxxxyyyi .yyyyyyyyyii. ...iiiiiii...", w)
    a.rows(5, 23, "abbcc acccc", w)
    out.append(("Hand pump", a))
    return out


# =================================================================== fence
def fence(kind):
    """round-topped posts; rails with a lit upper face, shaded where they meet a post"""
    p = P[8]
    a = Art(16, 16)

    def post():
        for y in range(2, 15):
            for i, c in enumerate("LMMK"):
                a.put(6 + i, y, p[c])
        a.rows(6, 0, ".LL. LLMD DMMK", p), a.rows(5, 13, ".LMMK. .KKKK.", p)
    if kind in ("ew", "left", "right"):
        x0, x1 = (6 if kind == "left" else 0), (9 if kind == "right" else 15)
        for y in (4, 9):
            for x in range(x0, x1 + 1):
                a.put(x, y, p["L"]), a.put(x, y + 1, p["D" if x in (10, 11) else "M"]), a.put(x, y + 2, p["K"])
    if kind == "ns":                                                        # seen along its length: rail tops, a post cap each cell
        for y in range(16):
            for i, c in enumerate("DLMK"):
                a.put(6 + i, y, p[c])
        a.rows(5, 3, ".LLLD. LLLMMK LLMMMK DMMMDK KMMDKK .KKKK.", p)
        return a
    post()
    return a


def fence_run(w, h):
    keep, V1.fence = V1.fence, fence
    a = V1.fence_run(w, h)
    V1.fence = keep
    return a


# =================================================================== shadows on grass
BASE = {  # the footprint on the ground: x0, y0, x1, y1 (pixels of the piece)
    "barn": (3, 50, 76, 77), "tool shed": (2, 44, 45, 61), "greenhouse": (1, 42, 46, 60),
    "scarecrow": (7, 25, 8, 26), "scarecrow, pumpkin head": (5, 28, 10, 30), "bales 1": (0, 7, 13, 13), "bales 3": (1, 22, 29, 29), "round bale": (3, 22, 28, 28),
    "Rain butt": (2, 22, 13, 28), "Wheelbarrow": (5, 12, 20, 13), "Compost bay": (1, 19, 29, 30), "Sacks of seed": (3, 10, 13, 14),
    "Plot marker": (6, 12, 9, 13), "Hand pump": (1, 25, 13, 29), "Spade and fork": (1, 27, 12, 28),
    "pumpkin": (2, 24, 29, 29),
}
for _c in ("tomatoes", "cabbages", "squash"):
    BASE["Crate of " + _c] = (0, 8, 13, 14)


def ground(name, a):
    """Art of grass tiles with the shadow on them, only in the 8 px tiles the shadow touches"""
    x0, y0, x1, y1 = BASE[name]
    cells = {(x, y) for x, y in depth.ground_shadow(x0, y0, x1, y1, 3) if 0 <= x < a.w and 0 <= y < a.h and a.px[y][x] is None}
    b = Art(a.w, a.h)
    for tx, ty in {(x // 8, y // 8) for x, y in cells}:
        for y in range(ty * 8, ty * 8 + 8):
            for x in range(tx * 8, tx * 8 + 8):
                b.put(x, y, G3 if (x, y) in cells else grass(x, y))
    return b
