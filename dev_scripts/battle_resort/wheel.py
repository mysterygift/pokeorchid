#!/usr/bin/env python3
"""Ferris wheels for the Battle Park: drafts. Drawn as solids: two rims with the cabins hung between them, so the back one sits higher on
the screen, and every cabin shows its roof. Colours are all from palettes the park already has.

.venv/bin/python -B dev_scripts/battle_resort/wheel.py"""
import math
import sys

import mockups as m
from layouts import FONT, SMALL, person
from PIL import Image, ImageDraw

W1, W2, W3, W4 = (255, 255, 255), (222, 230, 238), (189, 205, 230), (156, 180, 222)
G1, G2, G3, NAVY = (131, 131, 139), (98, 98, 123), (65, 74, 106), (41, 49, 90)
CORAL = ((255, 189, 131), (238, 148, 115), (222, 106, 98), (205, 65, 82))             # glint, lit, main, shade
CREAM = (W1, W1, W2, W3)
GOLD = ((255, 238, 139), (246, 189, 65), (246, 189, 65), (213, 115, 49))
BLUE = ((115, 189, 246), (115, 189, 246), (98, 172, 238), (74, 115, 172))
GLASS = ((115, 189, 246), (98, 172, 238))
LAWN = (24, 164, 106)


class Wheel:
    def __init__(self, R, n, cabins, rim, deep=10, cab=(14, 9, 6), hub=7, same=None):
        self.same = same or {}                                     # colours to merge, so it stays within one palette
        self.R, self.n, self.cabins, self.rim, self.deep, self.cab, self.hub = R, n, cabins, rim, deep, cab, hub
        tiles = math.ceil((2 * R + cab[0] + 4) / 16)
        self.w = (tiles + (tiles + 1) % 2) * 16                    # an odd number of squares wide
        self.up = deep + 6
        self.h = math.ceil((self.up + 2 * R + cab[1] + cab[2] + 20) / 16) * 16
        self.cx, self.cy = self.w // 2, self.h - 20 - cab[1] - cab[2] - R

    def draw(self, turn=0.0):
        self.im = Image.new("RGBA", (self.w, self.h))
        self.px = self.im.load()
        cx, cy, D, foot = self.cx, self.cy, self.deep, self.h - 9
        a0 = math.radians(turn)
        at = [a0 + 2 * math.pi * i / self.n for i in range(self.n)]
        lit, main, shade, line = self.rim
        spread = round(self.R * .62)
        # the back half, in shade: its legs, rim and spokes
        self.leg(cx, cy - D, cx - spread, foot - D, (shade, G1, G2))
        self.leg(cx, cy - D, cx + spread, foot - D, (shade, G1, G2))
        for a in at:
            self.line(cx, cy - D, cx + self.R * math.cos(a), cy - D + self.R * math.sin(a), (G1,))
        self.ring(cx, cy - D, self.R, (shade, shade, G1, G2))
        self.deck(cx, foot)
        # the axle, then each cabin with the bar it hangs from
        for y in range(cy - D, cy):
            for x in range(-4, 5):
                self.dot(cx + x, y, G2 if abs(x) == 4 else main if x < 1 else shade)
        order = sorted(range(self.n), key=lambda i: math.sin(at[i]))
        for a in at:
            self.line(cx, cy, cx + self.R * math.cos(a), cy + self.R * math.sin(a), (main, G1))
        self.ring(cx, cy, self.R, (lit, main, shade, line))
        self.ring(cx, cy, round(self.R * .56), (main, shade, G1), 2)
        self.leg(cx, cy, cx - spread, foot, (lit, main, shade, line))
        self.leg(cx, cy, cx + spread, foot, (lit, main, shade, line))
        for x in (cx - spread, cx + spread):
            for k in range(-5, 5):
                self.dot(x + k, foot, G1), self.dot(x + k, foot + 1, G3)
        for i in order:
            x, y = round(cx + self.R * math.cos(at[i])), round(cy + self.R * math.sin(at[i]))
            for k in range(D + 1):
                self.dot(x, y - k, G2), self.dot(x + 1, y - k, G3)
            self.cabin(x, y - D // 2 + 2, self.cabins[i % len(self.cabins)])
        self.boss(cx, cy)
        return self.im

    def dot(self, x, y, c):
        x, y = round(x), round(y)
        if 0 <= x < self.w and 0 <= y < self.h:
            self.px[x, y] = self.same.get(c, c) + (255,)

    def line(self, x0, y0, x1, y1, cols):
        n = int(max(abs(x1 - x0), abs(y1 - y0)))
        flat = abs(x1 - x0) >= abs(y1 - y0)
        for i in range(n + 1):
            x, y = x0 + (x1 - x0) * i / n, y0 + (y1 - y0) * i / n
            for k, c in enumerate(cols):
                self.dot(x + (0 if flat else k), y + (k if flat else 0), c)

    def ring(self, cx, cy, R, cols, width=4):
        """lit on top and to the left, dark along the outside of the bottom and right"""
        lit, main, line = cols[0], cols[1], cols[-1]
        for y in range(-R - 2, R + 3):
            for x in range(-R - 2, R + 3):
                d = math.hypot(x, y) - (R - width / 2)
                if 0 <= d < width:
                    sun = -(x * .6 + y * .8) / R
                    if d >= width - 1:
                        c = cols[-2] if sun > .35 else line
                    elif d < 1 and width > 2:
                        c = cols[-2]
                    else:
                        c = lit if sun > -.1 else main
                    self.dot(cx + x, cy + y, c)

    def leg(self, x0, y0, x1, y1, cols):
        """a tapering strut, lit down its left side"""
        for y in range(round(y0), round(y1) + 1):
            x = x0 + (x1 - x0) * (y - y0) / (y1 - y0)
            for k, c in enumerate(cols):
                self.dot(round(x) - len(cols) // 2 + k, y, c)

    def cabin(self, x, y, cols):
        w, h, d = self.cab
        glint, lit, main, shade = cols
        x0, edge = x - w // 2, NAVY
        for j in range(d):                                         # the roof, seen from above, with its corners taken off
            cut = 2 if j == 0 else 1 if j == 1 else 0
            for i in range(cut, w - cut):
                c = shade if i == w - 1 - cut else glint if j == 0 or i == cut else lit if i < w * .6 else main
                self.dot(x0 + i, y + j, c)
        for i in range(w):
            self.dot(x0 + i, y + d, shade)                         # the eave
        for j in range(1, h):
            for i in range(1, w - 1):
                glass = 1 <= j <= h - 5 and 2 < i < w - 3
                c = G3 if i in (1, w - 2) else (GLASS[0] if i + j < w * .55 else GLASS[1]) if glass else main if i < w - 4 else shade
                if j == h - 1:
                    if i in (1, w - 2):
                        continue
                    c = edge
                self.dot(x0 + i, y + d + j, c)
        if w > 11:
            for j in range(1, h - 4):
                self.dot(x, y + d + j, W2)                         # the window bar

    def boss(self, cx, cy):
        """the hub: a round plate with a star of bolts"""
        r = self.hub
        g, l, n, s = self.cabins[0]
        for y in range(-r, r + 1):
            for x in range(-r, r + 1):
                d = math.hypot(x, y)
                if d <= r + .3:
                    c = G3 if d > r - .7 else W2 if d > r - 2 else (g if x + y < -r * .55 else l if x + y < r * .3 else n)
                    self.dot(cx + x, cy + y, c)
        for x, y in ((0, 0), (1, 0), (0, 1), (1, 1)):
            self.dot(cx + x, cy + y, W1)

    def deck(self, cx, foot):
        """the platform it's boarded from: its whole top, then its front, with steps in the middle"""
        half, D = round(self.R * .62) + 8, self.deep
        g, l, n, s = self.cabins[0]
        for y in range(foot - D - 3, foot + 2):
            for x in range(cx - half, cx + half + 1):
                e = min(x - cx + half, cx + half - x)
                if e + (y - foot + D + 3) < 2:
                    continue
                c = W1 if y == foot - D - 3 else W3 if e in (0,) else W2 if (x - cx + half) % 12 else W4 if self.same else W3
                self.dot(x, y, c)
        for y in range(foot + 2, foot + 8):
            for x in range(cx - half, cx + half + 1):
                step = abs(x - cx) <= 11
                if step:
                    c = (W1, W3, G1, W1, W3, G1)[y - foot - 2] if abs(x - cx) < 11 else G3
                else:
                    c = l if y == foot + 2 else G3 if y == foot + 7 else s if x > cx + half - 2 else n
                self.dot(x, y, c)


STEEL, PALE = (W1, W2, W3, G2), (W1, W3, W4, G3)
BIG = (18, 12, 7)
DESIGNS = [
    ("A  Coral and white", "Ten cabins, in the Dome's and the big top's colours", Wheel(48, 10, (CORAL, CREAM), STEEL, cab=BIG)),
    ("B  All the stalls' colours", "The tallest. Nine cabins, coral, gold and blue", Wheel(52, 9, (CORAL, GOLD, BLUE), PALE, cab=BIG, hub=8, same={CORAL[0]: CORAL[1], NAVY: G3, W2: W3})),
    ("C  The small one", "Eight gold cabins, like the Factory and the flags", Wheel(37, 8, (GOLD,), STEEL, deep=8, cab=(15, 10, 6), hub=6)),
]


def count(w, step, frames):
    """tiles a turning wheel needs: every square that any frame draws in"""
    on, cols = set(), set()
    for f in range(frames):
        im = w.draw(f * step)
        p = im.load()
        for y in range(w.h):
            for x in range(w.w):
                if p[x, y][3]:
                    on.add((x // 8, y // 8)), cols.add(p[x, y][:3])
    return len(on), len(cols)


def lawn(w, h):
    im = Image.new("RGB", (w, h))
    for y in range(0, h, 16):
        for x in range(0, w, 16):
            im.paste(m.meta(1), (x, y))
    return im


def stand(im, w, x, y, turn=0.0):
    """on the ground, with its shadow"""
    px, half = im.load(), round(w.R * .62) + 8
    for j in range(w.h - 12 - w.deep, w.h + 2):
        for i in range(w.cx - half + 3, w.cx + half + 5):
            if 0 <= x + i < im.width and 0 <= y + j < im.height and px[x + i, y + j] in {p for _, p in m.meta(1).getcolors(99)}:
                px[x + i, y + j] = LAWN
    o = w.draw(turn)
    im.paste(o, (x, y), o)


def spots(w, turn=7.0):
    """the park with the wheel in each of the two gaps it fits: beside the Spire, and by the first aid post"""
    out = []
    for k in (0, 1):
        a = Image.open(m.OUT + "installed_PoketopiaPark.png").convert("RGB")
        x0, y0, x1, y1 = ((40, 3, 47, 17), (2, 48, 11, 57))[k]
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                a.paste(m.meta(1), (x * 16, y * 16))
        if k:                                                      # the first aid post's path, carried on to the wheel
            for y in range(58, 62):
                for x in range(3, 11):
                    a.paste(m.meta((256 if y == 58 else 272 if y == 61 else 264) + (x > 3)), (x * 16, y * 16))
        cx = (x0 + x1 + 1) * 8
        stand(a, w, cx - w.cx, (y1 + 1) * 16 - w.h, turn)
        people = ((("brendan/walking", 41, 19), ("twin", 44, 18), ("gentleman", 46, 20)), (("brendan/walking", 8, 60), ("lass", 6, 58), ("little_boy", 5, 59)))[k]
        for n, x, y in people:
            p = person(n)
            a.paste(p, (x * 16 + 8 - p.width // 2, y * 16 + 16 - p.height), p)
        out.append(a.crop(tuple(v * 16 for v in ((20, 0, 60, 27), (0, 42, 40, 69))[k])))
    return out


def board(name, title, cells, s):
    o = Image.new("RGB", (sum(c[2].width * s + 10 for c in cells) + 10, max(c[2].height for c in cells) * s + 66), (24, 30, 30))
    d, x = ImageDraw.Draw(o), 10
    for a, b, im in cells:
        d.text((x, 8), a, font=FONT, fill="white"), d.text((x, 32), b, font=SMALL, fill=(190, 200, 200))
        o.paste(im.resize((im.width * s, im.height * s), 0), (x, 56))
        x += im.width * s + 10
    o.save(m.OUT + name)


def alone(w, turn=7.0, size=(176, 192)):
    im = lawn(*size)
    for i in range(size[0] // 16):
        im.paste(m.meta(257), (i * 16, size[1] - 16))
    stand(im, w, (size[0] - w.w) // 2, size[1] - 16 - w.h, turn)
    p = person("brendan/walking")
    im.paste(p, (size[0] // 2 + 22, size[1] - p.height), p)
    return im


if __name__ == "__main__":
    for name, _, w in DESIGNS:
        turn = 360 / w.n * len(w.cabins)
        print(name, (w.w // 16, w.h // 16), "tiles, colours", count(w, turn / 12, 12), "frames for a repeat at 4 degrees:", round(turn / 4))
    board("r4_1_wheels.png", "", [(a, b, alone(w)) for a, b, w in DESIGNS], 3)
    for k, (_, _, w) in zip("abc", DESIGNS):
        turn = 360 / w.n * len(w.cabins)
        fr = [alone(w, f * turn / round(turn / 4)).resize((352, 384), 0).convert("P", palette=Image.ADAPTIVE, colors=64) for f in range(round(turn / 4))]
        fr[0].save(m.OUT + f"r4_turning_{k}.gif", save_all=True, append_images=fr[1:], duration=130, loop=0)
    one, two = spots(DESIGNS[0][2])
    board("r4_2_where.png", "", [("1  Beside the Spire, on the plaza", "Takes out a hedge, some flowers and three trees", one), ("2  By the first aid post", "Takes out two trees and some flowers. The path is carried on to it", two)], 1)
    board("r4_3_by_the_spire.png", "", [(a, "", spots(w)[0].crop((224, 0, 496, 352))) for a, b, w in DESIGNS], 2)
