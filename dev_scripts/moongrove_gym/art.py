"""Moongrove City Gym (Tork): the mangroves and the rowboat, plus the vanilla pieces they stand among.

Mangroves = the owner's supplied willow trees with their own in-water bases, pixel for pixel (willow_source.png is the pasted
screenshot put back to 1x: it was exactly 4x, through a wide-gamut display profile). The leaves are General's own four tree
greens; the pool under the roots is moved onto General's sea colours, one for one. Nothing is redrawn.
Rowboat = new: 32x32 frames that take the place of the surf blob, 8 px lower than the player's own 32x32 frame, as the blob is.
"""
import os
import sys

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
sys.path.insert(0, os.path.join(ROOT, "dev_scripts", "rail_tileset"))
import tsio  # noqa: E402

GEN = tsio.Pair("primary/general", "secondary/tosa_reserve")     # water, trees, lily pads, reeds, the stilt deck, timber wall
TIM = tsio.Pair("primary/building", "secondary/timah_gym")       # Gym statue, door mat
PICS = os.path.join(ROOT, "graphics", "object_events", "pics")

P2, P3, P4, P5 = (GEN.p.pals[i] for i in (2, 3, 4, 5))
GRASS = {P2[13], P2[12], P2[14], P2[15]}                         # what vanilla pieces stand on outdoors
SEA = P4[14]

# the supplied tree: colour in the screenshot -> the game's. (*) = the very colour the sheet was drawn in
WILLOW = {(196, 249, 146): P2[1], (146, 193, 110): P2[2], (79, 136, 61): P2[3], (62, 80, 19): P2[4],         # leaves (*)
          (63, 49, 65): P3[8], (133, 91, 91): P3[13], (192, 163, 108): P5[14],                               # roots (*, *, near)
          (77, 89, 120): P4[9], (118, 157, 186): P4[13], (175, 237, 231): P4[11]}                            # pool -> sea


class Art:
    """transparent canvas with the put / px interface depth.py draws on"""

    def __init__(self, w, h):
        self.w, self.h, self.px = w, h, [[None] * w for _ in range(h)]

    def put(self, x, y, c):
        if 0 <= x < self.w and 0 <= y < self.h:
            self.px[y][x] = c

    def paste(self, o, x0, y0):
        for y in range(o.h):
            for x in range(o.w):
                if o.px[y][x]:
                    self.put(x0 + x, y0 + y, o.px[y][x])

    def image(self):
        im = Image.new("RGBA", (self.w, self.h))
        im.putdata([(c + (255,)) if c else (0, 0, 0, 0) for r in self.px for c in r])
        return im


def lift(pair, ids, drop=(), layer=None):
    """metatiles as an Art; drop: colours to make see-through. layer 1 = only the top layer"""
    a = Art(16 * len(ids[0]), 16 * len(ids))
    for j, r in enumerate(ids):
        for i, n in enumerate(r):
            if n is None:
                continue
            m = pair.meta(n)
            for k in range(8) if layer is None else range(4, 8):
                e = m[k]
                t, cols = pair.tile(e & 0x3FF), pair.pal(e >> 12)
                for y in range(8):
                    for x in range(8):
                        c = t[7 - y if e >> 11 & 1 else y][7 - x if e >> 10 & 1 else x]
                        if c and cols[c] not in drop:
                            a.put(i * 16 + k % 2 * 8 + x, j * 16 + k // 2 % 2 * 8 + y, cols[c])
    return a


# ------------------------------------------------------------------ the mangroves
def willow(colours=WILLOW):
    """(3 cells wide, 2 cells wide), both 3 cells tall, standing in water"""
    src = Image.open(os.path.join(HERE, "willow_source.png")).convert("RGB")
    out = []
    for x0, w in ((0, 48), (48, 32)):
        a = Art(w, 48)
        for y in range(48):
            for x in range(w):
                c = src.getpixel((x0 + x, y if y < 32 else y + 32))      # rows 64-79 are the in-water base
                near = min(WILLOW, key=lambda k: sum((k[i] - c[i]) ** 2 for i in range(3)))
                off = sum((near[i] - c[i]) ** 2 for i in range(3))
                assert off < 12 or off > 150, (x, y, c)                   # either clearly the tree or clearly the dark backing
                if off < 12:
                    a.px[y][x] = colours[near]
        out.append(a)
    return out


WIDE, SLIM = willow()


def run(n):
    """trees for a run of n columns: mostly the wide one, slim ones to make up the length"""
    slim = {0: 0, 1: 2, 2: 1}[n % 3]
    out = [WIDE] * ((n - 2 * slim) // 3)
    for i in range(slim):
        out.insert(i * 2, SLIM)
    return out


# ------------------------------------------------------------------ the rowboat
HULL = {"rim": P5[11], "side": P5[13], "low": P5[14], "in": P2[7], "deep": P2[6], "floor": P2[5], "seat": P5[12], "ink": P2[8],
        "foam": P4[2], "oar": P5[12], "blade": P5[11]}
PAINT = dict(HULL, low=P2[11])                                   # the second look: a red strake along the waterline


def boat(face, beat=0, k=HULL):
    """(behind the rower, in front of the rower), both 32 x 32. face: s, n, w"""
    back, front = Art(32, 32), Art(32, 32)
    if face == "w":
        # plan: bow at the left, square stern at the right. 26 px long, no more: two boats side by side are only 16 px apart
        x0, x1, yc = 3, 28, 16

        def half(x):
            t = (x - x0) / (x1 - x0)
            return 5.4 * (1 - (1 - t / .5) ** 2.4) if t < .5 else 5.4 * (1 - .18 * ((t - .5) / .5) ** 2)

        def lift_(x):
            return 3 * max(0, (x0 + 8 - x) / 8) ** 1.6 + 1.2 * max(0, (x - x1 + 5) / 5)
        for x in range(x0, x1 + 1):
            h = half(x)
            top, near = int(round(yc - h - lift_(x))), int(round(yc + h - lift_(x)))
            if near - top < 1:
                near = top + 1
            for y in range(top, near + 1):                          # the well: far inner side, then the boards
                back.put(x, y, k["deep"] if y <= top + 3 else k["in"] if y <= top + 4 else k["floor"])
            back.put(x, top, k["rim"])
            back.put(x, top - 1, k["ink"])
            keel = int(round(yc + 5.4 + 5 - 6.5 * max(0, (x0 + 9 - x) / 9) ** 1.5 - 1.2 * max(0, (x - x1 + 4) / 4)))
            front.put(x, near, k["rim"])
            for y in range(near + 1, keel):
                front.put(x, y, k["side"] if y < keel - 2 else k["low"])
            front.put(x, keel, k["ink"])
        for y in range(10, 23):                                     # ends
            for x in (x0, x1):
                for a in (back, front):
                    if a.px[y][x] and a.px[y][x] != k["rim"]:
                        a.px[y][x] = k["ink"]
        for s in (8, 23):                                           # thwarts
            h = half(s)
            for x in (s, s + 1, s + 2):
                for y in range(int(yc - h - lift_(x)) + 2, int(yc + h - lift_(x))):
                    back.put(x, y, k["seat"] if x < s + 2 else k["in"])
        dx = (5, 1)[beat]                                           # the near oar, from its rowlock down into the water
        for i in range(9):
            x, y = 17 + i * dx // 5, 20 + i
            front.put(x, y, k["oar"] if i < 6 else k["blade"]), front.put(x + 1, y, k["ink"] if i < 6 else k["blade"])
            if i >= 6:
                front.put(x + 2, y, k["ink"])
        for x in range(x0 + 2, x1):
            b = max((y for y in range(32) if front.px[y][x]), default=0)
            if x % 7 != 3 and not 15 <= x <= 24 and b + 1 < 32:
                front.put(x, b + 1, k["foam"])
    else:
        # plan seen along its length: pointed bow, square stern
        y0, y1 = (8, 27) if face == "s" else (6, 25)

        def half(y):
            t = (y - y0) / (y1 - y0)
            t = t if face == "s" else 1 - t                         # 0 at the stern, 1 at the bow
            return 8.2 * (1 - .14 * (1 - t / .5) ** 2) if t < .5 else 8.2 * (1 - ((t - .5) / .5) ** 2.3) + .6
        plan = {(x, y) for y in range(y0, y1 + 1) for x in range(32) if abs(x - 15.5) <= half(y)}
        inner = {(x, y) for x, y in plan if all((x + i, y + j) in plan for i, j in ((-2, 0), (2, 0), (0, -2), (0, 2)))}
        low = {x: max(y for X, y in plan if X == x) for x in {x for x, _ in plan}}
        for x, y in plan:
            edge = any((x + i, y + j) not in plan for i, j in ((-1, 0), (1, 0), (0, -1)))
            c = k["ink"] if edge else k["rim"]
            back.put(x, y, c)
        for x, y in inner:
            back.put(x, y, k["deep"] if (x, y - 2) not in inner or (x - 1, y) not in inner else k["floor"] if (x + 1, y) in inner else k["in"])
        for yy in ((12, 22) if face == "s" else (10, 20)):
            for x in range(32):
                for j in (0, 1, 2):
                    if (x, yy + j) in inner:
                        back.put(x, yy + j, k["seat"] if j < 2 else k["in"])
        for x, y in low.items():                                    # the hull below the near rim
            side = x - 15.5
            d = 4 if abs(side) < 7.4 else 3
            near = y
            for j in range(1, d + 1):
                c = k["side"] if j < d - 1 else k["low"]
                if side > 3 and c == k["side"]:
                    c = k["low"] if k is HULL else c
                front.put(x, near + j, c if j < d else k["ink"])
            if abs(side) > 7.4:
                for j in range(1, d + 1):
                    front.put(x, near + j, k["ink"])
            front.put(x, near, k["rim"])
            if near + d + 1 < 32 and x % 5:
                front.put(x, near + d + 1, k["foam"])
        ry = 17 if face == "s" else 16
        for s in (-1, 1):                                           # oars over the sides
            for i in range(9):
                x = int(15.5 + s * (7 + i) + .5 * s)
                y = ry + (i * (3 if beat else 5)) // 8 + (0 if beat else 1)
                front.put(x, y, k["oar"] if i < 5 else k["blade"])
                front.put(x, y + 1, k["ink"] if i < 5 else k["blade"])
                if i >= 5:
                    front.put(x, y + 2, k["ink"])
    return back, front


def flip(a):
    b = Art(a.w, a.h)
    b.px = [r[::-1] for r in a.px]
    return b


def sprite(path, frame, w=16, h=32):
    """a frame of an overworld sprite sheet, colour 0 see-through"""
    im = Image.open(os.path.join(PICS, path))
    pal = im.getpalette()
    a = Art(w, h)
    for y in range(h):
        for x in range(w):
            c = im.getpixel((frame * w + x, y)) & 15
            if c:
                a.px[y][x] = tuple(pal[c * 3:c * 3 + 3])
    return a


FRAME = {"s": 0, "n": 1, "w": 2, "e": 2}


def rower(face, beat=0, who=None, k=HULL):
    """player or trainer sitting in the boat: 32 x 40, the top 32 rows are the player's own frame.
    who None = the player, using the surfing sprite exactly as it is; a trainer is their standing frame, sunk 3 px so the
    near side hides their feet"""
    a = Art(32, 40)
    back, front = boat("w" if face == "e" else face, beat, k)
    if who is None:
        rider = sprite("people/brendan/surfing.png", {"s": 0, "n": 2, "w": 4, "e": 4}[face], 32)
        ox, oy = 0, 0
    else:
        rider, ox, oy = sprite(who, FRAME[face]), 8, 1
    if face == "e":
        back, front, rider = flip(back), flip(front), flip(rider)
    a.paste(back, 0, 8), a.paste(rider, ox, oy), a.paste(front, 0, 8)
    return a
