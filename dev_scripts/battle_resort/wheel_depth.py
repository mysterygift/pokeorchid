#!/usr/bin/env python3
"""The coral and white Ferris wheel (wheel.py's A), rebuilt as solids in the game's 3/4 view.

Every point has a place: x across, y towards the player, z up. It lands on screen row ground + y - z, and of two points on one pixel the
nearer (bigger y) shows. So tops are seen in full, near parts hide far ones, and any angle of the wheel comes out right.

.venv/bin/python -B dev_scripts/battle_resort/wheel_depth.py"""
import math
import os
import sys

sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "tile_depth"))
import depth
import mockups as m
import wheel as V1
from layouts import person
from PIL import Image
from wheel import CORAL, CREAM, G1, G2, G3, GLASS, NAVY, W1, W2, W3, W4

R, HOOP, N, TILT = 51, 40, 10, .93                                           # looked down on, an upright circle is a little less tall than wide
NEAR = 7                                                           # the two rims stand this far in front of and behind the axle's middle
CAB = (18, 10, 9)                                                  # a cabin: across, deep, wall height
DECK = (41, 17, 6)                                                 # the platform: half across, half deep, height
HUB = DECK[2] + 3 + CAB[2] + 7 + round(R * TILT)


class Wheel3:
    def __init__(self):
        self.R, self.n, self.cabins = R, N, (CORAL, CREAM)
        self.w, self.h = 144, 160
        self.cx, self.ground = 72, self.h - 5 - DECK[1]            # the row of the axle's middle on the ground

    def dot(self, x, y, z, c):
        x, r = round(x), round(self.ground + y - z)
        if 0 <= x < self.w and 0 <= r < self.h and y >= self.near.get((x, r), -999):
            self.near[x, r], self.px[x, r] = y, c + (255,)

    def draw(self, turn=0.0):
        self.im, self.near = Image.new("RGBA", (self.w, self.h)), {}
        self.px = self.im.load()
        at = [math.radians(turn) + 2 * math.pi * i / N for i in range(N)]
        self.deck()
        for y in (-NEAR, NEAR):
            self.rim(y, at)
            self.legs(y + (4 if y > 0 else -4))
        self.axle()
        for i, a in enumerate(at):
            x, z = self.cx + R * math.cos(a), HUB - R * TILT * math.sin(a)
            b = a + math.pi / N
            self.tie(self.cx + (HOOP - 2) * math.cos(b), HUB - (HOOP - 2) * TILT * math.sin(b), (W4, G1))
            self.cabin(round(x), round(z), self.cabins[i % 2])
        return self.im

    # ------------------------------------------------------------ the wheel
    def rim(self, y, at):
        """a square-section hoop: its upper faces (outside at the top, inside at the bottom) catch the light, its front is in half shade"""
        far = y < 0
        for hoop, wide, thick in ((HOOP, 3, 3), (round(HOOP * .52), 2, 2))[:1 if far else 2]:
            for k in range(thick):
                front = k == thick - 1
                for zz in range(-hoop - 2, hoop + 3):
                    for xx in range(-hoop - 2, hoop + 3):
                        d = math.hypot(xx, zz / TILT)
                        if hoop - wide <= d <= hoop + .25:
                            right = xx - zz * .4 > hoop * .5
                            if not front:
                                c = W3 if far else W1 if not right else W2
                            elif hoop != HOOP:
                                c = W4
                            elif far:
                                c = G1 if d < hoop - wide + 1 else W4
                            else:
                                c = (G2 if right else G1) if d > hoop - .9 and (zz < 0 or xx > hoop * .7) or d < hoop - wide + .9 and zz > 0 else W4 if right else W3
                            self.dot(self.cx + xx, y - thick + 1 + k, HUB + zz, c)
        for a in at:
            self.spoke(y - 1, a, 0, HOOP - 2, (G1,) if far else (W3, G1))
            if not far:                                            # the arm that holds the cabin, which hides its end
                self.spoke(y, a, HOOP, R + 1, (W2, W4, G2), 2)

    def spoke(self, y, a, r0, r1, cols, back=0):
        c, s = math.cos(a), -math.sin(a) * TILT
        flat = abs(c) > abs(s)
        for i in range(5 * r0, 5 * r1 + 1):
            t = i / 5
            for k, col in enumerate(cols):
                # back: drawn where it is, but kept behind whatever stands there
                self.dot(self.cx + c * t + (0 if flat else k), -y if back else y, HUB + s * t - (k if flat else 0) - (2 * y if back else 0), col)

    def tie(self, x, z, cols):
        for y in range(-NEAR, NEAR - 2):
            for k, c in enumerate(cols):
                self.dot(x + k, y, z, c)

    def axle(self):
        """a thin shaft lying front to back between two hubs, and the round end plate"""
        for r, y0, y1 in ((2, -NEAR - 4, NEAR), (7, NEAR + 1, NEAR + 6)):
            for y in range(y0, y1 + 1):
                for zz in range(-r, r + 1):
                    for xx in range(-r, r + 1):
                        d = math.hypot(xx, zz)
                        if d > r + .3:
                            continue
                        if r < 7 or y < y1:                        # along its length: lit on the upper left, dark on the right
                            c = (W2, W4, G1)[(xx > -r * .4) + (xx > r * .5)] if r == 7 else (W2, W4, G1)[(xx > -r * .4) + (xx > r * .4)]
                        else:
                            c = G3 if d > r - .7 and (zz < 0 or xx > r * .5) else G1 if d > r - .7 else W2 if d > r - 1.8 else CORAL[1] if zz - xx > r * .4 else CORAL[2] if zz - xx > -r * .5 else CORAL[3]
                            if d < 1.5:
                                c = W1
                        self.dot(self.cx + xx, y, HUB + zz, c)

    def legs(self, y):
        """an A-frame each side of the wheel. Its feet stand wider than its top, across and front to back"""
        far, spread, z0 = y < 0, 31, DECK[2]
        cols = (W4, G1, G2) if far else (W1, W2, W4, G2)
        for side in (-1, 1):
            foot = y + (2 if y > 0 else -1)
            steps = 3 * (HUB - z0)
            for i in range(steps + 1):
                t = i / steps
                x, z, yy = self.cx + side * (2 + (spread - 2) * t), HUB - (HUB - z0) * t, y + (foot - y) * t
                for k, c in enumerate(cols):
                    self.dot(round(x) - 2 + k, yy, z, c)
            for j in range(-3, 4):                                 # the foot: a block with its top showing
                for i in range(-5, 5):
                    self.dot(self.cx + side * spread + i, foot + j, z0 + 2, W3 if i < 3 else W4)
            for i in range(-5, 5):
                self.dot(self.cx + side * spread + i, foot + 3, z0 + 1, G1), self.dot(self.cx + side * spread + i, foot + 3, z0, G2)

    # ------------------------------------------------------------ a cabin
    def cabin(self, x, z, cols):
        """eight-sided, so its left and right walls show as well as its front. Its roof is a shallow cone seen from above"""
        w, d, h = CAB
        glint, lit, main, shade = cols
        white = cols is CREAM
        top = z - 4                                                # the eaves
        x0, y0, cut = x - w // 2, -(d // 2), 4
        plan = depth.chamfer(0, w, 0, d, cut)
        front = {i: max(y for xx, y in plan if xx == i) for i in range(w)}
        for i in range(1, w - 1):                                  # walls, one pixel inside the eaves
            y = y0 + front[i] - 1
            face = 0 if i < cut else 2 if i >= w - cut else 1
            for j in range(h):
                zz = top - 1 - j
                if face == 1:
                    c = main if j in (0, h - 3) else GLASS[0] if i + j < w * .5 else GLASS[1]
                    if j < h - 3 and i in (cut, w // 2, w - cut - 1):
                        c = W2 if not white else W3
                    if j >= h - 2:
                        c = main if not white else W3
                elif face == 0:
                    c = lit if j in (0,) or j >= h - 3 or i == 1 else GLASS[0]
                else:
                    c = shade if j in (0,) or j >= h - 3 or i == w - 2 else G2
                if j == h - 1:
                    c = G3 if white else cols[3] if face < 2 else NAVY
                self.dot(x0 + i, y, zz, c)
        for step, inset in enumerate((0, 1, 3)):                   # the roof, in three shallow steps
            for i, j in depth.chamfer(inset, w - inset, inset, d - inset, max(cut - inset, 2)):
                u, v = (i - w / 2) / (w / 2), (j - d / 2) / (d / 2)
                sun = -u * .7 - v * .5
                c = glint if sun > .45 else lit if sun > -.12 else main if sun > -.62 else shade
                self.dot(x0 + i, y0 + j, top + step, c)
        for i in range(1, w - 1):                                  # the shadow line under the eaves
            self.dot(x0 + i, y0 + front[i], top - 1, shade if not white else W4)
        for i in (-1, 0):                                          # the pin it hangs from
            self.dot(x + i, 0, top + 3, W3 if i else G1), self.dot(x + i, 1, top + 3, G2)

    # ------------------------------------------------------------ the platform
    def deck(self):
        hw, hd, h = DECK
        glint, lit, main, shade = CORAL
        plan = depth.chamfer(0, 2 * hw + 1, 0, 2 * hd + 1, 7)
        x0, y0 = self.cx - hw, -hd
        steps = {(i, j) for i, j in plan if abs(i - hw) <= 11 and j > 2 * hd - 6}
        front = {}
        for i, j in plan - steps:
            front[i] = max(front.get(i, 0), j)
        edge = {p for p in plan if any((p[0] + a, p[1] + b) not in plan for a, b in ((1, 0), (-1, 0), (0, 1), (0, -1)))}
        for i, j in plan - steps:
            x, y = i - hw, j - hd
            c = W2
            if (x + 1) % 10 == 0:
                c = W3
            if ((x - 5) / (R * .78)) ** 2 + ((y - 2) / (NEAR + 4)) ** 2 < 1:   # the wheel's shadow
                c = W4 if (x + 1) % 10 == 0 else W3
            if (i, j) in edge:
                c = W1 if i < 2 * hw - 6 else W3
            self.dot(x0 + i, y, h, c)
        for i, j in front.items():
            if abs(i - hw) <= 11:
                continue
            face = 0 if i < 7 else 2 if i > 2 * hw - 7 else 1
            for k in range(h):
                c = (lit, main, shade)[face] if k < h - 1 else NAVY if face == 2 else G3
                if k == 0:
                    c = (glint, lit, main)[face]
                self.dot(x0 + i, j - hd, h - 1 - k, c)
        for j in range(2 * hd - 5, 2 * hd + 1):                    # steps cut into the front: two pixels of tread, two of rise
            top = 4 if j < 2 * hd - 2 else 2
            for i in range(hw - 11, hw + 12):
                side = abs(i - hw) == 11
                for z in range(top):
                    self.dot(x0 + i, j - hd, z, G2 if side else G1 if z in (0, top - 1) else W4)
                if top:
                    self.dot(x0 + i, j - hd, top, G2 if side else W2 if j in (2 * hd - 3, 2 * hd) else W1)
        for i in range(hw - 11, hw + 12):                          # the rise from the top step to the platform
            self.dot(x0 + i, hd - 6, h - 1, W4), self.dot(x0 + i, hd - 6, h - 2, G1)


def ground_shadow(a, x, y, w):
    """on the lawn: to the right of the platform and below its far corner"""
    grass = {p for _, p in m.meta(1).getcolors(99)}
    px = a.load()
    for i, j in depth.chamfer(0, 2 * DECK[0] + 1, 0, 2 * DECK[1] + 1, 7):
        for k in range(1, 7):
            p = x + w.cx - DECK[0] + i + k, y + w.ground - DECK[1] + j
            if p[0] < a.width and p[1] < a.height and px[p] in grass:
                px[p] = V1.LAWN


def stand(a, w, x, y, turn):
    ground_shadow(a, x, y, w)
    o = w.draw(turn)
    a.paste(o, (x, y), o)


def alone(w, turn=7.0, size=(176, 192)):
    im = V1.lawn(*size)
    for i in range(size[0] // 16):
        im.paste(m.meta(257), (i * 16, size[1] - 16))
    stand(im, w, (size[0] - w.w) // 2, size[1] - 16 - w.h, turn)
    p = person("brendan/walking")
    im.paste(p, (size[0] // 2 + 22, size[1] - p.height), p)
    return im


if __name__ == "__main__":
    w, old = Wheel3(), V1.DESIGNS[0][2]
    n, c = V1.count(w, 4, 18)
    pal = {tuple(v) for v in m.pair("gTileset_BattleFrontierOutsideEast").pal(1)[1:]}
    used = {p for f in range(18) for _, p in w.draw(f * 4).getcolors(999) if p[3]}
    print("tiles", n, "colours", c, "outside palette 1:", {p[:3] for p in used} - pal)
    V1.board("r5_1_before_after.png", "", [("Before", "", V1.alone(old)), ("After", "", alone(w))], 4)
    flat, V1.stand = V1.stand, lambda a, k, x, y, turn: stand(a, k, x, y, turn) if k is w else flat(a, k, x, y, turn)
    V1.board("r5_2_by_the_spire.png", "", [("Wheel A after the perspective pass, beside the Spire", "", V1.spots(w)[0])], 2)
    fr = [alone(w, f * 4).resize((352, 384), 0).convert("P", palette=Image.ADAPTIVE, colors=64) for f in range(18)]
    fr[0].save(m.OUT + "r5_turning.gif", save_all=True, append_images=fr[1:], duration=130, loop=0)
