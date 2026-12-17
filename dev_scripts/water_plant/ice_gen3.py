"""Kantu Cave's new art, THIRD PASS: beside vanilla. Same names as ice_art.py, which keeps the first two passes.

Banks are gTileset_Cave's own (its lava pools), the water is its own water, and the fall is General's waterfall, all in the ice's colours. What's left to draw
has vanilla's outline, flat bands, and nothing smaller than two pixels."""
import kit
import depth
import art_gen3 as g3
from art import Art, rect
from PIL import Image
from ice_art import *  # noqa: F401,F403
from ice_art import ICE, W1, W2, W3, W4, S1, S2, S3, S4, S5, INK, F1, F2, F3, F4, R1, R2, R3
import ice_art as two

CAVE, GEN = "cave", "tosa_reserve_shrines"


def by_light(im, ramp):
    """every colour of a vanilla piece to the one as bright in another ramp: its drawing and its number of shades stay"""
    cs = sorted({p[:3] for p in im.get_flattened_data() if p[3]}, key=lambda c: c[0] * 3 + c[1] * 6 + c[2])
    n = max(1, len(cs) - 1)
    return {c: ramp[round(i * (len(ramp) - 1) / n)] for i, c in enumerate(cs)}


_lava = kit.meta(CAVE, 0x35F).convert("RGB").getpixel((8, 8))


def bank(n):
    """one of the cave's lava banks, without the lava"""
    im = kit.meta(CAVE, n).copy()
    p = im.load()
    for y in range(16):
        for x in range(16):
            r, g, b = p[x, y][:3]
            if r > 180 and g < 140 and b < 60:
                p[x, y] = (0, 0, 0, 0)
    return im


BANKS = {k: bank(n) for k, n in (("nw", 0x365), ("n", 0x366), ("ne", 0x367), ("w", 0x371), ("e", 0x370))}
_all = Image.new("RGBA", (16 * 5, 16))
for _i, _b in enumerate(BANKS.values()):
    _all.paste(_b, (_i * 16, 0))
COLD = by_light(_all, (ICE[7], ICE[7], ICE[6], ICE[5], ICE[4], ICE[3], ICE[2]))
BANKS = {k: kit.recolour(b, COLD) for k, b in BANKS.items()}
SEA = kit.meta(GEN, 0x170)
WARM = by_light(SEA, (W2, W3)) if len(set(SEA.get_flattened_data())) == 2 else by_light(SEA, (W1, W2, W3))


def water(n, e, s, w, seed=0):
    im = kit.recolour(SEA, WARM)
    a = Art(16, 16)
    if n:
        rect(a, 0, 8, 15, 11, W1)
    if w:
        rect(a, 0, 8 if n else 0, 7, 15, W1)
    if e:
        rect(a, 9, 8 if n else 0, 15, 15, W1)
    im.alpha_composite(a.image())
    for k, on in (("nw", n and w), ("ne", n and e), ("n", n and not w and not e), ("w", w and not n), ("e", e and not n)):
        if on:
            im.alpha_composite(BANKS[k])
    if s:
        b = Art(16, 16)
        rect(b, 0, 13, 15, 13, ICE[7]), rect(b, 0, 14, 15, 15, ICE[2])
        im.alpha_composite(b.image())
    return im


def steam(k):
    """a small puff, round, two shades"""
    a = Art(16, 16)
    for x0, y0, w, h in {0: ((2, 6, 8, 5), (7, 3, 7, 5)), 1: ((4, 5, 9, 6),), 2: ((1, 8, 7, 4), (6, 6, 8, 5))}[k]:
        m = depth.oval(w, h)
        for x, y in m:
            a.put(x0 + x, y0 + y, W4 if (x, y + 1) not in m or (x + 1, y) not in m else ICE[1])
    return a.image()


def puddle(k=0):
    """a clean oval: a dark far edge, a light near one, one glint"""
    w = 32 if k else 16
    a = Art(w, 16)
    m = depth.oval(w - 4, 9)
    for x, y in m:
        a.put(x + 2, y + 4, ICE[7] if (x, y - 1) not in m else W1 if (x, y - 2) not in m else ICE[2] if (x, y + 1) not in m else W2)
    rect(a, w // 2 - 3, 9, w // 2 + 1, 10, W3)
    return a.image()


def heater(on):
    """the second pass's stove, inked, with wide bars and no specks"""
    c = two.Canvas(32, 40)
    st = depth.Stage(c, 26)
    grey, red = [S1, S1, S2, S3, S4], [R1, R1, R2, R3]
    st.block(depth.chamfer(1, 30, -3, 9, 2), 0, 3, lambda x, y: S3 if y < 8 else S2, lambda x, z, f: S4)
    depth.turned(st, 25.5, -.5, [5] * 13 + [4.6, 3.6], 4, red, paint=lambda x, y, z, i: R3 if z in (8, 9) else None)

    def belly(x, y, z, i):
        if 7 <= z <= 14:
            if z in (7, 14) or x % 5 in (0, 1):
                return S5
            return (F1 if z > 10 else F2) if on else INK
        return None
    depth.turned(st, 12, 2, [10.5] * 2 + [10] * 17 + [10.6, 10.2, 9, 7.4, 5.4], 4, grey, paint=belly)
    depth.turned(st, 12, 2, [3.6] * 4 + [4], 27, grey, paint=lambda x, y, z, i: (F3 if on else INK) if z == 31 and (x + .5 - 12) ** 2 / 5.5 + (y + .5 - 2) ** 2 / 2.2 < 1 else None)
    a = g3.ink(g3.drawn(c.im), INK, S5)
    if not on:                                                         # frost, in patches you can see
        for x0, y0, x1, y1 in ((5, 9, 9, 10), (4, 11, 6, 12), (17, 35, 21, 36), (6, 35, 8, 36)):
            rect(a, x0, y0, x1, y1, ICE[2])
    return a.image()


def curtain():
    """16 x 32: three thick icicles frozen to the floor, waisted, outlined like the cave's own rocks"""
    a = Art(16, 32)
    for cx, w0, foot in ((3, 6, 29), (12, 7, 29), (8, 7, 31)):
        for y in range(0, foot + 1):
            t = y / foot
            w = w0 if t < .2 or t > .88 else w0 - 2 if t < .34 or t > .72 else w0 - 3
            x0 = cx - w // 2
            for x in range(x0, x0 + w):
                j = (x - x0 + .5) / w
                a.put(x, y, ICE[6] if x == x0 else ICE[7] if x == x0 + w - 1 or y == foot else ICE[1] if j < .45 else ICE[2] if j < .7 else ICE[4])
    return a.image()


def fall(on, w=3):
    """a fall the way General draws them: a pale lip, scalloped sheets on the way down and foam at the foot. Frozen, the sheets are columns"""
    W, im = w * 16, None
    a = Art(W, 48)
    if on:
        for x in range(W):
            for y in range(2, 44):
                v = (y - 8 + (0, 1, 2, 2, 2, 1, 0, 0)[x % 8]) % 12
                a.put(x, y, W1 if v == 0 else W2 if v < 5 else W3 if v < 9 else W4 if x % 8 in (2, 3, 4) else W3)
        rect(a, 0, 2, W - 1, 6, W3), rect(a, 0, 3, W - 1, 4, W4)
        for x in range(0, W, 8):
            for i, j in depth.oval(12, 7):
                a.put(x - 2 + i, 40 + j, ICE[1] if j < 5 else W4)
    else:
        for c in range(0, W, 8):
            foot = 46 - (c // 8 * 3) % 4
            for y in range(2, foot + 1):
                n = 8 if y < 8 or y > foot - 5 else 7
                for i in range(n):
                    a.put(c + i, y, ICE[6] if i == 0 else ICE[7] if i == n - 1 or y == foot else ICE[1] if i < 4 else ICE[2] if i < 5 else ICE[4])
                if n == 7:
                    a.put(c + 7, y, ICE[7])
        rect(a, 0, 2, W - 1, 2, ICE[6]), rect(a, 0, 3, W - 1, 6, ICE[2]), rect(a, 0, 3, W - 1, 4, ICE[1])
    for y in range(2, 46):
        for x in (0, W - 1):
            if a.px[y][x] and not (on and y > 39):
                a.put(x, y, ICE[7])
    return a.image()


def gap():
    """the hole melted in the back wall, with the cave's own outline and icicles you can see"""
    a = Art(48, 32)
    for y in range(32):
        h = 17 if y > 12 else int(17 * (1 - ((12 - y) / 13) ** 2) ** .5)
        for x in range(24 - h, 24 + h):
            d = min(x - (24 - h), 24 + h - 1 - x)
            a.put(x, y, ICE[7] if d == 0 or y == 0 else (ICE[2] if x < 24 else ICE[4]) if d < 3 or y < 3 else ICE[8] if d < 5 or y < 5 else ICE[15])
    for x, n in ((14, 8), (20, 5), (27, 6), (32, 9)):
        rect(a, x, 3, x + 2, 2 + n, ICE[1]), rect(a, x + 2, 3, x + 2, 2 + n, ICE[4]), rect(a, x, 3 + n, x + 1, 4 + n, ICE[3])
    rect(a, 12, 29, 35, 31, W1), rect(a, 12, 30, 35, 31, W2)
    return a.image()


def cable(kind):
    """thick enough to read: four pixels, lit along one side, with its shade on the ice"""
    a = Art(16, 16)
    if kind == "v":
        rect(a, 10, 0, 11, 15, ICE[6])
        for i, c in enumerate((INK, S3, S4, INK)):
            rect(a, 6 + i, 0, 6 + i, 15, c)
    else:
        rect(a, 0, 11, 15, 12, ICE[6])
        for i, c in enumerate((INK, S3, S4, INK)):
            rect(a, 0, 7 + i, 15, 7 + i, c)
    return a.image()


def crack(k):
    """a split in the wall with water coming out of it, 16 x 32"""
    a = Art(16, 32)
    for y in range(0, 14):
        x = 7 + (0, 1, 2, 1, 0, -1, 0)[y // 2 % 7] * (1 if k else -1)
        rect(a, x - 1, y, x + 2, y, ICE[7]), rect(a, x, y, x + 1, y, ICE[8])
    rect(a, 4, 12, 11, 30, W1), rect(a, 5, 12, 6, 30, W4), rect(a, 7, 12, 8, 30, W3), rect(a, 9, 12, 9, 30, W2)
    rect(a, 2, 28, 13, 31, ICE[1])
    return a.image()
