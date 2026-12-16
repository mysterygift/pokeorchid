"""The League's building: Ever Grande's own front (gTileset_EverGrande, palette 8), taken from the old city map, with the roof it never had.
In Hoenn the tower ran off the top of the map. Here its plan, a block with its front corners cut at 45 degrees, is pulled up and closed."""
import math
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
sys.path[:0] = [os.path.join(ROOT, "dev_scripts", "tile_depth"), os.path.join(ROOT, "dev_scripts", "rail_tileset"),
                os.path.join(ROOT, "dev_scripts", "tosa_reserve_tileset")]
from depth import Stage, chamfer  # noqa: E402
import solid  # noqa: E402
from tsio import Pair  # noqa: E402

EG = Pair("primary/general", "secondary/ever_grande")
OLD = struct.unpack("<3200H", open(os.path.join(HERE, "ref", "EverGrandeCity_40x80.bin"), "rb").read())
# palette 8's slots 1 to 15
KEYS = "yOodgsnNckWEeuY"
ORANGE = dict(zip(KEYS, EG.pal(8)[1:]))
# a and b, the raked sand in shade, take the slots of a white next to W's and of a yellow the palace doesn't use
STONE = dict(ORANGE, O=(246, 238, 222), o=(205, 180, 156), d=(230, 213, 189), a=(180, 180, 156), b=(156, 156, 139))
STONE["y"] = STONE["W"]
STONE.pop("Y")
STONE_KEYS = "aOodgsnNckWEeub"
COPPER = dict(a=(189, 230, 205), b=(139, 205, 172), c=(98, 172, 148), d=(65, 131, 123), e=(49, 90, 98))
RED = dict(a=(255, 189, 148), b=(238, 131, 98), c=(213, 90, 74), d=(164, 57, 65), e=(106, 41, 57))
CW, UP, CH = 11, 4, 12                 # cells: across, added above the old art, in all
W, H = CW * 16, CH * 16
TOP = UP * 16 + 16                     # where the front wall meets the roof: the old art's first cornice


class Art:
    def __init__(self, pal):
        self.w, self.h, self.pal = W, H, pal
        self.px = [[None] * W for _ in range(H)]

    def put(self, x, y, k):
        if k and 0 <= x < W and 0 <= y < H:
            self.px[y][x] = self.pal[k] if isinstance(k, str) else k


def front(a):
    """the old art, palette 8 only, with no wall above the roof line"""
    for cy in range(8):
        for cx in range(CW):
            m = EG.meta(OLD[cy * 40 + 13 + cx] & 0x3FF)
            for i, e in enumerate(m):
                if e >> 12 != 8:
                    continue
                t = EG.tile(e & 0x3FF)
                for y in range(8):
                    for x in range(8):
                        v = t[7 - y if e & 0x800 else y][7 - x if e & 0x400 else x]
                        X, Y = cx * 16 + i % 2 * 8 + x, (cy + UP) * 16 + i % 4 // 2 * 8 + y
                        if v and Y >= edge(X):
                            a.put(X, Y, KEYS[v - 1])


CUT = 16


def edge(x):
    """the roof's front rim on the screen: level along the front, climbing 45 degrees round each corner"""
    return TOP - max(0, CUT + 1 - x, x - (W - 2 - CUT))


def deck(a, back=52, floor="E", joint="e", lip=("W", "E", "n")):
    """the flat roof: its whole top, a parapet round it, and the shade the parapet throws"""
    def inside(x, y, n):
        return 1 + n <= x <= W - 2 - n and TOP - back + n <= y and y < edge(x) - n and \
            (x - 1 - n) + (y - (TOP - back + n)) >= 8 and (W - 2 - n - x) + (y - (TOP - back + n)) >= 8
    for y in range(TOP):
        for x in range(W):
            if not inside(x, y, 0):
                continue
            if not inside(x, y, 1):
                k = "s" if y < TOP - 20 else "n"
            elif not inside(x, y, 4):
                k = "W" if x < W - 8 or y > edge(x) - 3 else "E"
            elif not inside(x, y, 5):
                k = "u"
            elif not inside(x - 2, y - 3, 5):
                k = "e"
            else:
                k = joint if (x - 8) % 16 == 0 or (y - 4) % 12 == 0 else floor
            a.put(x, y, k)


def vent(a, x, y):
    for j in range(9):
        for i in range(16):
            rim = i in (0, 15) or j in (0, 8)
            a.put(x + i, y + j, "n" if rim and (j == 8 or i == 15) else "s" if rim else "W" if j == 1 else "g" if j % 2 else "E")
    for i in range(2, 18):
        a.put(x + i, y + 9, "u")


def ball(a, cx, cy, r=15, squash=.72):
    """the Poke Ball laid into the roof"""
    for y in range(int(cy - r), int(cy + r + 1)):
        for x in range(int(cx - r), int(cx + r + 1)):
            d = math.hypot(x + .5 - cx, (y + .5 - cy) / squash)
            if d > r:
                continue
            Y = (y + .5 - cy) / squash
            k = "n" if d > r - 1.4 else "n" if abs(Y) < 1.6 and d > 4 else "n" if 4 < d < 5.6 else "W" if d <= 4 else \
                ("O" if x < cx - 2 and Y < -r * .45 else "o") if Y < 0 else ("W" if x < cx + r * .4 else "E")
            a.put(x, y, k)


def dome(a, c, cx=W / 2, cy=TOP - 23, r=30, rise=24, drum=8):
    """a ribbed copper dome on a drum, seen from above: an oval drum, then the curved surface over the same plan"""
    st = Stage(a, 0)
    sq = .60
    R = r + 3
    ring = {(x, y) for x in range(int(cx - R), int(cx + R + 1)) for y in range(int(cy - R), int(cy + R + 1))
            if math.hypot(x + .5 - cx, (y + .5 - cy) / sq) <= R}
    lo = min(x for x, y in ring)
    hi = max(x for x, y in ring)

    def wall(x, z, face):
        u = (x - lo) / (hi - lo)
        if z == drum - 1:
            return "W" if u < .7 else "E"
        if z == 0:
            return "n"
        ang = math.degrees(math.asin(max(-1, min(1, (x + .5 - cx) / R))))
        if int(ang + 90) % 18 in range(6, 13) and 2 <= z <= 5:
            return "n" if z == 5 else "s"
        return "W" if u < .22 else "E" if u < .6 else "e" if u < .86 else "u"
    st.block(ring, 0, drum, "E", wall)
    plan = {(x, y) for x, y in ring if math.hypot(x + .5 - cx, (y + .5 - cy) / sq) <= r}

    def z(x, y):
        if (x, y + 1) not in plan:
            return drum                                          # down to the drum all round, so that the rim is closed
        d = math.hypot(x + .5 - cx, (y + .5 - cy) / sq) / r
        return drum + rise * math.sqrt(max(0, 1 - d * d))

    def skin(x, y, h):
        X, Y = (x + .5 - cx) / r, (y + .5 - cy) / sq / r
        v = .42 + .46 * X + .22 * Y - .10 * (h - drum) / rise
        i = max(0, min(3, int(v * 4.4)))
        a0 = math.degrees(math.atan2(X, Y + .0001))
        rib = abs((a0 + 11.25) % 22.5 - 11.25) * math.hypot(X, Y) < 1.5 and math.hypot(X, Y) > .2
        return c["abcde"[min(4, i + (1 if rib else 0))]]
    st.surface(plan, z, skin, edge=(c["d"],))
    # the lantern on top, and a ball finial
    top = int(round(cy - drum - rise))
    for j, row in enumerate(("..WE..", ".WWEe.", "..Ee..", ".nnnn.", "WWEEee", "WsEsen", "WsEsen", "nnnnnn")):
        for i, ch in enumerate(row):
            if ch != ".":
                a.put(int(cx) - 3 + i, top - 5 + j, ch)


TILES = dict(                                                   # glazed tiles: green over stone, with a porcelain ridge and gold
    roll=((139, 205, 172), (98, 172, 148), (65, 131, 123)), base=((65, 131, 123), (49, 90, 98), (41, 49, 90)),
    cap=((255, 255, 238), (222, 222, 197), (164, 172, 123), (98, 98, 123)), band=((246, 197, 98), (205, 115, 41), (255, 255, 238)),
    beast=((246, 197, 98), (205, 115, 41), (164, 90, 49), (238, 156, 90), (98, 172, 148)), void=(41, 49, 90), gold=((246, 197, 98),) * 3,
    upper=((205, 115, 41), (164, 90, 49), (65, 74, 106), (41, 49, 90)))
REDS = dict(TILES, roll=((238, 131, 98), (213, 90, 74), (164, 57, 65)), base=((164, 57, 65), (106, 41, 57), (65, 41, 65)),
            void=(65, 41, 65))


def palace(a, c):
    """two tiers of swept, glazed roofs over the same plan, as on the Reserves' temples"""
    for y in range(TOP):                                          # the eaves reach past the walls, so none of them shows above
        for x in range(W):
            a.px[y][x] = None
    st = Stage(a, TOP)
    solid.hip(st, c, W // 2, -25, 87, 29, 66, 0, 16, 5, cut=4)
    up = [(x, y) for x, y in chamfer(W // 2 - 52, W // 2 + 51, -42, -14, 6)]

    def side(x, z, f):
        u = abs(x + .5 - W / 2)
        return c["upper"][0] if int(u) % 12 < 2 else c["upper"][1] if z in (12, 19) else c["upper"][2] if (x + z) % 3 else c["upper"][3]
    st.block(up, 6, 20, c["upper"][3], side)
    solid.hip(st, c, W // 2, -25, 60, 19, 42, 20, 11, 5, cut=3)
    solid.ridge(st, c, W // 2, -25, 44, 30, 6, 4, 6)
    solid.dragons(st, c, W // 2, -26, 36, 22, solid.T.DRAGON2)


def league(kind):
    a = Art(ORANGE if kind == "orange" else STONE)
    front(a)
    deck(a)
    if kind == "orange":
        ball(a, W / 2, TOP - 27, 20)
        vent(a, 24, TOP - 34), vent(a, W - 40, TOP - 34)
    elif kind == "copper":
        dome(a, COPPER)
    else:
        palace(a, REDS if kind == "red" else TILES)
    return a


def image(a):
    from PIL import Image
    im = Image.new("RGBA", (a.w, a.h))
    for y in range(a.h):
        for x in range(a.w):
            if a.px[y][x]:
                im.putpixel((x, y), a.px[y][x] + (255,))
    return im
