"""New art for Kantu Cave: warm pools, the heater (two passes), puddles, the gap melted in the wall. Everything else is gTileset_Cave's ice and Frigo Cave's icicles.

Colours: the cave's ice (palette 11) with five of its empty slots filled, and one palette for the heater."""
import os
import random
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "..", "desalination_plant"))
sys.path.insert(1, os.path.join(HERE, "..", "tile_depth"))
import depth  # noqa: E402
from wart import box, dot, new  # noqa: E402

ICE = [None, (255, 255, 255), (213, 238, 255), (180, 222, 255), (139, 197, 255), (106, 180, 255), (57, 148, 246), (0, 115, 222), (24, 72, 152),
       (32, 112, 144), (56, 152, 168), (112, 200, 200), (176, 232, 224), None, None, (16, 32, 80)]     # 9 to 12 are new: the warm water. 8 and 15 are Frigo Cave's
W1, W2, W3, W4 = ICE[9], ICE[10], ICE[11], ICE[12]
# the heater's own palette: the old plant's greys, its hazard red, and fire
S1, S2, S3, S4, S5, INK = (248, 248, 248), (208, 216, 224), (160, 168, 184), (112, 120, 144), (80, 88, 112), (48, 48, 72)
F1, F2, F3, F4 = (255, 238, 148), (248, 184, 56), (232, 104, 32), (160, 48, 24)
R1, R2, R3 = (232, 96, 80), (192, 48, 48), (128, 24, 40)


def water(n, e, s, w, seed=0):
    """one square of a warm pool. n, e, s, w: True where the pool ends. You see the face of the ice on the far side"""
    im = new(16, 16)
    box(im, 0, 0, 15, 15, W2)
    for x in range(16):                                                # slow, wide ripples
        k = (x + 3) % 16
        if k < 6:
            dot(im, x, 5 + (k in (0, 5)), W3)
        if 8 <= (x + 11) % 16 < 13:
            dot(im, x, 12, W3)
        if 2 <= k < 5:
            dot(im, x, 6, W1)
    if w:
        box(im, 0, 0, 1, 15, ICE[4]), box(im, 2, 0, 4, 15, W1), box(im, 0, 0, 0, 15, ICE[2])
    if e:
        box(im, 14, 0, 15, 15, ICE[3]), box(im, 13, 0, 13, 15, W1), box(im, 14, 0, 14, 15, ICE[6])
    if n:
        box(im, 0, 0, 15, 0, ICE[2]), box(im, 0, 1, 15, 4, ICE[6]), box(im, 0, 5, 15, 5, ICE[7]), box(im, 0, 6, 15, 8, W1)
        for x in range(2, 16, 5):
            box(im, x, 1, x, 4, ICE[5]), dot(im, x + 1, 4, ICE[7])
        if w:
            box(im, 0, 1, 1, 15, ICE[4]), box(im, 0, 0, 0, 15, ICE[2])
        if e:
            box(im, 14, 1, 15, 15, ICE[3])
    if s:
        box(im, 0, 14, 15, 15, ICE[3]), box(im, 0, 13, 15, 13, ICE[6])
        if w:
            box(im, 0, 13, 1, 15, ICE[4])
    return im


def steam(k):
    """a wisp over warm water, drawn over people. Three of these in turn would make it move"""
    im = new(16, 16)
    rows = {0: ((9, 3, 3), (7, 4, 5), (6, 5, 4), (7, 6, 2), (9, 9, 4), (8, 10, 6), (10, 11, 3)), 1: ((3, 2, 4), (2, 3, 6), (4, 4, 5), (8, 5, 2), (5, 8, 3), (4, 9, 5), (3, 10, 4)),
            2: ((6, 6, 4), (5, 7, 7), (7, 8, 4), (4, 12, 3), (3, 13, 6))}[k]
    for x, y, n in rows:
        box(im, x, y, x + n - 1, y, ICE[1])
        if n > 3:
            box(im, x + n - 2, y, x + n - 1, y, W4)
    return im


def puddle(k=0):
    """meltwater on the floor"""
    im = new(32 if k else 16, 16)
    w = im.width
    cx, cy, rx, ry = w / 2, 9, w / 2 - 2, 4.5
    for y in range(16):
        for x in range(w):
            u = ((x + .5 - cx) / rx) ** 2 + ((y + .5 - cy) / ry) ** 2 + (.12 if (x * 3 + y) % 7 < 3 else 0)
            if u < 1:
                dot(im, x, y, W2)
                if y + .5 < cy and u > .62:
                    dot(im, x, y, ICE[7])
                elif y + .5 > cy and u > .78:
                    dot(im, x, y, ICE[2])
    box(im, int(cx) - 3, 9, int(cx) + 1, 9, W3), box(im, int(cx) - 1, 8, int(cx) + 1, 8, W4)
    return im


def heater_one(on):
    """first pass: a drum seen from the front"""
    im = new(32, 32)
    box(im, 5, 6, 26, 28, S3), box(im, 5, 6, 7, 28, S2), box(im, 23, 6, 26, 28, S4)
    box(im, 5, 4, 26, 6, S2), box(im, 5, 28, 26, 29, INK), box(im, 4, 4, 4, 28, S5), box(im, 27, 4, 27, 28, INK)
    box(im, 9, 13, 22, 23, INK)
    for x in range(10, 22, 3):
        box(im, x, 14, x + 1, 22, F2 if on else S5)
    box(im, 9, 8, 22, 10, R2)
    return im


class Canvas:
    def __init__(self, w, h):
        self.im = new(w, h)

    def put(self, x, y, c):
        dot(self.im, x, y, c)


def heater(on):
    """second pass: a round stove on a skid. You look down on its domed lid and into the flue. The mesh wraps round it, and the fuel drum beside it stands a little behind"""
    c = Canvas(32, 40)
    st = depth.Stage(c, 26)
    grey, red = [S1, S2, S2, S3, S3, S4, S5], [R1, R1, R2, R2, R2, R3, R3]
    fire, cold = [F1, F1, F2, F2, F3, F3, F4], [S4, S5, S5, S5, S5, INK, INK]

    def skid(x, z, f):
        return S4 if f != "r" else S5
    st.block(depth.chamfer(1, 30, -3, 9, 2), 0, 2, lambda x, y: S3 if y < 7 else S4, skid)                        # the skid: its top shows all round
    depth.turned(st, 25.5, -.5, [5] * 13 + [4.6, 3.6], 3, red, paint=lambda x, y, z, i: (S3, S3, S4, S4, S5, S5, INK)[i] if z in (6, 12) else None)
    prof = [10.5] * 2 + [10] * 17 + [10.6, 10.2, 9, 7.4, 5.4]

    def belly(x, y, z, i):
        if z in (3, 4, 19, 20, 21):
            return None
        if 6 <= z <= 14:
            if z in (6, 14) or x % 3 == 0:                             # the cage over the mesh
                return (S3, S3, S4, S4, S5, S5, INK)[i]
            return (fire if on else cold)[max(0, min(6, i + (1 if z > 11 else 0)))]
        return None
    depth.turned(st, 12, 2, prof, 3, grey, paint=belly)
    depth.turned(st, 12, 2, [3.4, 3.2, 3.2, 3.2, 3.9], 26, grey, paint=lambda x, y, z, i: (F3 if on else INK) if z == 30 and (x + .5 - 12) ** 2 / 5.5 + (y + .5 - 2) ** 2 / 2.2 < 1 else None)
    im = c.im
    if not on:                                                         # frost on the lid
        for x, y in ((6, 9), (7, 8), (8, 8), (9, 7), (6, 10), (5, 11), (12, 11), (13, 11), (14, 10), (5, 31), (6, 31), (20, 32), (21, 32), (22, 32)):
            if im.getpixel((x, y))[3]:
                dot(im, x, y, ICE[2])
    return im


def fall(on, w=3):
    """the head of the river: meltwater pouring out of the back wall, or the same frozen solid"""
    W = w * 16
    im = new(W, 48)
    R = random.Random(4)
    for x in range(W):
        e = min(x, W - 1 - x)
        top = 2 if e > 3 else 4 - e // 2
        for y in range(top, 46 - (0 if e > 2 else 2)):
            k = (x * 5 // 3 + (y // 9 if on else 0)) % 8
            c = (W4, W3, W3, W2, W2, W3, W2, W1)[k] if on else (ICE[1], ICE[2], ICE[3], ICE[4], ICE[5], ICE[4], ICE[3], ICE[6])[k]
            if y < top + 2:
                c = ICE[2]
            dot(im, x, y, c)
    if on:
        for x in range(2, W - 2):
            for y in range(40, 47):
                if R.random() < .62:
                    dot(im, x, y, ICE[1] if y > 41 else W4)
    else:
        for x in range(0, W):
            n = (x * 7 // 4) % 5
            for y in range(46 - n, 47):
                dot(im, x, y, ICE[6]) if y == 46 - n else None
    return im


def gap():
    """the first room's back wall with a hole melted through: 48 x 32, a dark way on with wet, rounded edges"""
    im = new(48, 32)
    for y in range(32):
        for x in range(48):
            u = abs(x + .5 - 24) / (17 if y > 12 else 17 * (1 - ((12 - y) / 13) ** 2) ** .5 if y > 0 else 1)
            if u < 1:
                d = (1 - u) * 17
                dot(im, x, y, ICE[15] if d > 5 else ICE[8] if d > 3 else ICE[6] if d > 1.6 else ICE[2] if x < 24 else ICE[5])
    for x, n in ((14, 6), (18, 3), (27, 4), (32, 7)):                  # what's left of the ice, dripping
        box(im, x, 3, x + 1, 3 + n, ICE[2]), dot(im, x, 4 + n, ICE[1]), dot(im, x, 8 + n, W3)
    for x in range(12, 36):
        dot(im, x, 31, W2 if x % 6 else W3), dot(im, x, 30, W1)
    return im


def cable(kind):
    """a heater's cable. kind: v, h, or the two ends of a corner"""
    im = new(16, 16)
    cells = {"v": [(7, y) for y in range(16)], "h": [(x, 9) for x in range(16)], "ne": [(7, y) for y in range(8)] + [(x, 9) for x in range(9, 16)] + [(7, 8), (8, 9)], "sw": [(x, 9) for x in range(7)] + [(7, y) for y in range(10, 16)] + [(7, 10), (6, 9)]}[kind]
    for x, y in cells:
        dot(im, x + 2, y + 1, ICE[5])
    for x, y in cells:
        dot(im, x, y, S4), dot(im, x + 1, y, INK), dot(im, x, y + 1, S5) if kind == "h" else None
    return im
