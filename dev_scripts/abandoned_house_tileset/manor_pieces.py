"""Furniture for the manor's upstairs, kitchen and bathroom (gTileset_AbandonedManor), in the same hand as haunted_depth.py.

Lifted from vanilla's gTileset_GenericBuilding and matched to the house's colours: fridge, sink, bed, chest of drawers.
Drawn here, because no tileset in the game has one: washing machine, electric fan, lawnmower. Also an oven, bath, basin, mirror, wardrobe,
doll's house, suitcase, side table (telephone or book), shoes and a doormat.

piece(name) -> Pic, a whole number of cells; the bottom row of cells stands on the floor.
"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [os.path.join(HERE, "..", "tile_depth"), os.path.join(HERE, "..", "rail_tileset")]
import depth                                                          # noqa: E402
import haunted_depth as D                                             # noqa: E402
import tsio                                                           # noqa: E402
from depth import oval                                                # noqa: E402
from PIL import Image                                                 # noqa: E402

C = D.C
PALE, WARM = "abcdKkSsgWYzLBX", "abcdKkRrmSsEeYX"                      # haunted_depth.PALETTES


class Pic(D.Pic):
    def __init__(self, w=16, h=32):
        self.w, self.h = w, h
        self.px = [[None] * w for _ in range(h)]

    def put(self, x, y, c):
        super().put(x, y, c)
        return self


def shadow(a, x0, y0, x1, y1, reach=2):
    """darker floorboards, in the bottom cell only"""
    step = {C[k]: C[v] for k, v in D.DARKER.items()}
    for x, y in depth.ground_shadow(x0, y0, x1, y1, reach):
        if a.h - 16 <= y < a.h and 0 <= x < a.w:
            a.px[y][x] = step[D.FLOOR[x % 16, y - a.h + 16]]


# ------------------------------------------------------------------ lifted
_pair = None


def lift(ids, inks, swap=(), cut=None):
    """a block of vanilla metatiles, minus the wall and floor round it (flooded in from the edge), in the house's colours"""
    global _pair
    _pair = _pair or tsio.Pair("primary/building", "secondary/generic_building")
    im = Image.new("RGB", (16 * len(ids[0]), 16 * len(ids)))
    for y, r in enumerate(ids):
        for x, n in enumerate(r):
            _pair.render_meta(im, n, x * 16, y * 16)
    px, w, h = im.load(), im.width, im.height
    x0, y0, x1, y1 = cut or (0, 0, w, h)
    a, near = Pic(w, h), {}
    pool = {k: C[k] for k in inks}
    for y in range(y0, y1):
        for x in range(x0, x1):
            c = px[x, y]
            if c not in near:
                m = dict(swap).get(c)
                near[c] = m or min(pool, key=lambda k: sum((p - q) ** 2 for p, q in zip(pool[k], c)))
            a.put(x, y, near[c])
    return a


def clear(a, spans):
    """rub out what's left of the old floor: {row: (first, last) kept}"""
    for y in range(a.h):
        for x in range(a.w):
            if y not in spans or not any(p <= x <= q for p, q in [spans[y]]):
                a.px[y][x] = None
    return a


def fridge():
    a = lift([[0x280], [0x288]], PALE)
    a = clear(a, {y: (0, 15) for y in range(0, 24)})
    b = Pic()
    for y in range(24):
        for x in range(16):
            b.px[y + 6][x] = a.px[y][x]
    b.rect(0, 6, 15, 6, "k").rect(1, 7, 14, 8, "W").rect(1, 9, 14, 9, "S")
    return b.rect(1, 30, 3, 30, "K").rect(12, 30, 14, 30, "K")


def sink():
    a = lift([[0x26C, 0x26D], [0x274, 0x275]], "abcdKkSsgW")
    keep = {y: (0, 31) for y in range(5, 23)}
    keep.update({y: (4, 13) for y in range(0, 5)})
    clear(a, keep)
    for y in range(5):                                                 # the tap stands against bare wall
        for x in range(4, 14):
            if a.px[y][x] in (C["S"], C["W"], C["s"]) and not (7 <= x <= 10):
                a.px[y][x] = None
    return a


def bed(turned_down=False):
    blue = {(164, 164, 255): "R", (131, 131, 222): "r", (139, 139, 230): "r"}
    a = lift([[0x25A, 0x25B], [0x262, 0x263]], "abcdKkRrmSs")
    im = Image.new("RGB", (32, 32))
    for i, n in enumerate((0x25A, 0x25B, 0x262, 0x263)):
        _pair.render_meta(im, n, i % 2 * 16, i // 2 * 16)
    for y in range(32):
        for x in range(32):
            r, g, b = im.getpixel((x, y))
            if b > r + 35 and b > 180:
                a.px[y][x] = C["R" if r > 150 else "r"]
            if r > 90 and b < 90:                                      # the olive floor
                a.px[y][x] = None
    for y in range(32):
        for x in list(range(0, 5)) + list(range(27, 32)):
            a.px[y][x] = None
    if turned_down:
        a.rect(16, 13, 23, 13, "S").rect(17, 14, 23, 17, "S").rect(17, 18, 23, 18, "s")
        a.rect(16, 13, 16, 18, "m")
    return a


def drawers():
    a = lift([[0x281, 0x282], [0x289, 0x28A]], "abcdK")
    return clear(a, {y: (2, 23) for y in range(0, 23)})


# ------------------------------------------------------------------ drawn
def box(w, y, d, h, top, lip, front, wide=None, lit="d", dark="K"):
    a = Pic(wide or 16)
    shadow(a, 0, y + d + 2, w - 1, y + d + h - 1)
    return D.cabinet(a, 0, y, w, d, h, top, lip, front, lit, dark)


def washer():
    a = box(15, 8, 8, 15, "W", "W", "S", lit="k")
    a.rect(1, 9, 13, 9, "S").rect(1, 16, 13, 18, "s").rect(1, 19, 13, 19, "g")       # control strip
    a.rect(2, 17, 5, 17, "k").put(8, 17, "K"), a.put(10, 17, "K"), a.put(12, 17, "X")
    a.rows(3, 20, "..kkkk.. .kKKKKs. kKkkKKKs kKkKKKKs kKKKKBKs .kKKKKs. ..ssss..")
    a.rows(3, 23, "kKkbbKKs kKbbabKs")                                               # something wet against the glass
    return a.rect(1, 28, 13, 28, "s").rect(1, 29, 13, 29, "g")


def oven():
    a = box(15, 8, 9, 14, "k", "S", "s", lit="k")
    a.rows(2, 10, ".KKK...KKK. KkgkK.KkgkK .KKK...KKK. ........... .KKK...KKK. KkgkK.KkgkK")
    a.rect(1, 18, 13, 18, "g")
    for x in (2, 5, 8, 11):
        a.rect(x, 19, x + 1, 19, "K")
    a.rect(2, 21, 12, 21, "W").rect(2, 22, 12, 28, "g").rect(3, 23, 11, 27, "K")      # rail, door, glass
    return a.rows(4, 24, "kk...... k.......")


def fan():
    a = Pic()
    shadow(a, 3, 27, 11, 29)
    depth.extrude(a, 3, 25, oval(10, 4), 1, ["S"], ["g"], "k", "K")
    a.rect(7, 19, 7, 26, "S").rect(8, 19, 8, 26, "g").rect(9, 19, 9, 25, "K")
    a.rows(1, 6, """
....kkkkkk....
..kkSsSSsSkk..
.kSskkkkkksSK.
.ksBkkBBkkBsK.
kSkBBkBBkBBkSK
kskkBBkkBBkksK
kSkkkkWSkkkkSK
kskkBBSgBBkksK
kSkBBkBBkBBkSK
.ksBkkBBkkBsK.
.kSskkkkkksSK.
..KKSsSSsSKK..
....KKKKKK....
""")
    return a


def mower():
    a = Pic()
    shadow(a, 0, 26, 14, 29)
    a.rect(3, 3, 12, 3, "k").rect(3, 4, 12, 4, "K")                                  # the bar, then two arms
    for y in range(4, 17):
        a.put(3, y, "S"), a.put(4, y, "k"), a.put(11, y, "S"), a.put(12, y, "k")
    a.rect(4, 11, 11, 11, "k")
    a.rows(1, 14, """
...kkkkkkkk...
..kSSSSSSSsK..
..kSssssssgK..
..kkKKKKKKKK..
.mRRRRRRRRRRm.
mRRRRRRRRRRRrm
mRRRRRRRRRRrrm
mRRRRRRRRRrrrm
mrrrrrrrrrrrrm
mrrrrrrrrrrrrm
kkKrrrrrrrrkkK
kSkKEeEEeEKkSk
kkKKeEEeEEKkkK
.KK.E..E..E.KK
""")
    return a


def bath():
    a = Pic(32)
    shadow(a, 1, 20, 29, 29)
    a.rows(0, 7, """
..kkkkkkkkkkkkkkkkkkkkkkkkkkkk..
.kWWWWWWWWWWWWWWWWWWWWWWWWWWWSK.
kWWkkkkkkkkkkkkkkkkkkkkkkkkkkSSK
kWkBBBBBBBBBBBBBBBBBBBBBBBBBBkSK
kWkBBLLBBBBBBBBBBBBBBBBBLLBBBkSK
kWkBBBBBBBBBBBBBBBBBBBBBBBBBBkSK
kWkBBBBBBBBBLLLBBBBBBBBBBBBBBkSK
kWkBBBBBBBBBBBBBBBBBBBBBBBBBBkSK
kWWWWWWWWWWWWWWWWWWWWWWWWWWWWSSK
kSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSK
kSssssssssssssssssssssssssssssgK
kSssssssssssssssssssssssssssssgK
kSssssssssssssssssssssssssssssgK
kSssssssssssssssssssssssssssssgK
.kssssssssssssssssssssssssssggK.
.kgggggggggggggggggggggggggggK.
..KKKKKKKKKKKKKKKKKKKKKKKKKKKK..
...KK......................KK...
""")
    return a


def basin():
    a = box(13, 13, 8, 9, "W", "W", "s", lit="k")
    a.rows(2, 14, ".kkkkkkk. kSSSSSSSk kSSSKSSSk kSSSSSSSk .kkkkkkk.")
    return a.rect(6, 11, 7, 14, "g").rect(8, 11, 8, 14, "K")


def mirror(turned=False):
    a = D.hung(D.PORTRAIT.replace("%", "K"))
    b = Pic(16)
    b.px = a.px
    if turned:                                                                     # its back: bare boards and a loop of string
        b.rect(4, 11, 10, 20, "b").rect(4, 14, 10, 14, "c").rect(4, 17, 10, 17, "c")
    else:
        b.rect(4, 11, 10, 19, "s").rect(4, 11, 10, 11, "g").rows(4, 13, "..SSS.. .SSSSS. .SkkkS. .SSSSS. ..SSS..")
    return b


def wardrobe():
    a = box(15, 0, 8, 23, "b", "a", "c")
    a.rect(1, 1, 13, 1, "c").rect(1, 8, 13, 8, "d")
    for x in (2, 8):
        a.rect(x, 10, x + 4, 27, "b").rect(x, 10, x + 4, 10, "d").rect(x, 10, x, 27, "d")
    a.rect(7, 9, 7, 28, "K").rect(8, 9, 9, 28, "K")                                 # one door's a hand's width open
    return a.put(6, 19, "Y").rect(1, 29, 13, 29, "d")


def dollshouse():
    a = box(15, 14, 5, 11, "b", "a", "a")
    a.rows(0, 7, ".......dK....... .....ddrrKK..... ...ddRRrrrrKK... .ddRRRRrrrrrrKK. dRRRRRRrrrrrrrrK dmmmmmmmmmmmmmmK")
    a.rect(1, 13, 13, 18, "a").rect(1, 13, 13, 13, "b")
    for x, y in ((2, 15), (9, 15), (2, 22), (9, 22)):
        a.rect(x, y, x + 3, y + 3, "K")
    a.put(10, 16, "Y").rect(6, 23, 7, 28, "d")                                      # a light on, upstairs
    return a.put(11, 16, "Y").put(10, 17, "Y").put(11, 17, "Y")


def table(what):
    a = box(13, 12, 9, 8, "b", "a", "c")
    a.rect(2, 23, 10, 27, None).rect(1, 22, 11, 22, "d")
    if what == "phone":
        a.rows(2, 9, ".KKKKKK. KkkkkkkK KKkKKkKK .KSSSSK. .KSKKSK. KkSSSSkK KKKKKKKK")
    else:
        a.rows(1, 12, ".kkkkkkkkk. kWWWWkWWWWK kSkkSkSkkSK kSSSSkSSSSK kSkkSkSkSSK mrrrrmrrrrK")
    return a


def suitcase():
    a = Pic(16)
    shadow(a, 1, 24, 13, 29)
    a.rows(0, 17, """
.....kkkkk.....
.....k...K.....
.dddddddddddddK
.dbbbbbbbbbbbbK
.dbabbbbbbbabbK
.dbbbbbbbbbbbbK
.dccdcccccdcccK
.dccYcccccYcccK
.dccdcccccdcccK
.dcccccccccccdK
.dcccccccccccdK
.KKKKKKKKKKKKKK
""")
    return a


def shoes(wet=False):
    a = Pic(16, 16)
    for x, c in ((1, "K"), (9, "d")):
        a.rows(x, 4, ".%s%s.%s%s ..%s%s.%s%s ..%s%s.%s%s ..%s%s.%s%s".replace("%s", c).replace(" ..", " ."))
        a.put(x + 1, 5, "k"), a.put(x + 4, 5, "k")
    if wet:
        a.rows(8, 9, "BB.BBBB. .BBBLB.. ..B.BB..")
    return a


def mat():
    a = Pic(16, 16)
    a.rect(0, 5, 15, 14, "d").rect(1, 6, 14, 13, "c").rect(2, 7, 13, 7, "b").rect(2, 12, 13, 12, "b")
    return a.rect(0, 14, 15, 14, "K")


def marks():
    """pencilled heights up the wall, and one much higher"""
    a = Pic(16, 32)
    for y, n in ((29, 4), (27, 4), (25, 5), (23, 4), (12, 9)):
        a.rect(4, y, 4 + n, y, "K")
    return a


NEW = {
    "fridge": fridge, "sink": sink, "bed": bed, "bed turned down": lambda: bed(True), "drawers": drawers, "washer": washer,
    "oven": oven, "fan": fan, "mower": mower, "bath": bath, "basin": basin, "mirror": mirror, "mirror turned": lambda: mirror(True),
    "wardrobe": wardrobe, "dollshouse": dollshouse, "phone": lambda: table("phone"), "book": lambda: table("book"),
    "suitcase": suitcase, "shoes": shoes, "shoes wet": lambda: shoes(True), "mat": mat, "marks": marks,
}


def piece(name):
    return NEW[name]() if name in NEW else D.pieces()[name]


def sheet(path, names, bare):
    x, ims = 0, []
    for n in names:
        a = piece(n)
        im = Image.new("RGB", (a.w, 48))
        for j in range(48):
            for i in range(a.w):
                im.putpixel((i, j), bare(i, j))
        for j in range(a.h):
            for i in range(a.w):
                if a.px[j][i]:
                    im.putpixel((i, 48 - 8 - a.h + j if a.h == 32 else 24 + j), a.px[j][i])
        ims.append(im)
    out = Image.new("RGB", (sum(i.width + 6 for i in ims), 48), (40, 30, 40))
    for i in ims:
        out.paste(i, (x, 0))
        x += i.width + 6
    out.resize((out.width * 4, 192), 0).save(path)


if __name__ == "__main__":
    import build as B
    B.haunted_rows()

    def bare(i, j):
        g = B.WOOD[1] if 8 <= j < 24 else B.WOOD[0] if j < 8 else B.PLANKS
        y = (j - 8) % 16
        return g[y // 8 * 2 + i % 16 // 8][y % 8 * 8 + i % 8]
    N = list(NEW)
    sheet(sys.argv[1] + "/pieces1.png", N[:11], bare)
    sheet(sys.argv[1] + "/pieces2.png", N[11:] + ["tv on", "bookcase"], bare)
