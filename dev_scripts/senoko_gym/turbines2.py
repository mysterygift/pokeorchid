"""The turbines, second pass: perspective and outlines. turbines.py stays as the first version.

What changed: the rotor and nacelle are turned 30 degrees to the left, so the disc is a slanted oval, the nacelle shows its roof, nose and
shaded side, and the spinner points out of the picture. Mast, pad, pile and platform are stacks of ovals, so every joint sags in front.
Each blade is lit along its upper left edge whichever way it points, and shades the mast behind it. Outlines are the piece's own ramp:
pale along the lit top and left, slate on the right and underneath, navy only where it meets the ground, deep red round red, ochre round yellow."""
import math
import os

import kit
import turbines as v1
from kit import CORAL, GREY, HAZE, MIST, NAVY, PALE, RED, SLATE, T, WHITE, Sheet, a4

from PIL import Image

BRICK, YEL, YEL_D, INK, SEA_D = v1.BRICK, v1.YEL, v1.YEL_D, v1.INK, v1.SEA_D
STEEL_B = (156, 164, 189)                                  # General palette 4's grey, beside the yellow
SIZE = {
    "small": dict(w=3, h=5, mast=39, blade=23, r0=3.0, r1=2.0, pad=8, ph=3, hub=2.6, nac=(3, 3, 5, 5), foot=8),
    "medium": dict(w=5, h=8, mast=66, blade=40, r0=5.0, r1=3.2, pad=13, ph=4, hub=4.2, nac=(5, 4, 11, 7), foot=13),
    "big": dict(w=9, h=14, mast=122, blade=73, r0=8.8, r1=5.4, pad=22, ph=6, hub=7.2, nac=(8, 7, 19, 12), foot=20),
}                                                          # nac: half width, in front of the mast, behind it, height
YAW, SQ = math.radians(30), .62                            # SQ: how much the camera squashes the ground plan, as in tile_depth
AX, AY = -math.sin(YAW), math.cos(YAW) * SQ                # the rotor's axis on screen, towards us
HX, HY = math.cos(YAW), math.sin(YAW) * SQ                 # along the rotor's disc, to the right
FRAMES = 4
LIGHT = {WHITE: HAZE, PALE: HAZE, MIST: HAZE, HAZE: GREY, GREY: SLATE, CORAL: BRICK, BRICK: RED, RED: RED, YEL: YEL_D, YEL_D: YEL_D, STEEL_B: GREY, SLATE: SLATE, NAVY: NAVY, INK: INK}
DEEP = {WHITE: SLATE, PALE: SLATE, MIST: SLATE, HAZE: SLATE, GREY: SLATE, CORAL: RED, BRICK: RED, RED: RED, YEL: YEL_D, YEL_D: INK, STEEL_B: INK, SLATE: NAVY, NAVY: NAVY, INK: INK}


class Part(dict):
    """{(x, y): colour}"""

    def dot(self, x, y, c):
        self[int(round(x)), int(round(y))] = c

    def oval(self, cx, cy, r, col, sq=SQ):
        for y in range(int(-r * sq) - 1, int(r * sq) + 2):
            for x in range(int(-r) - 1, int(r) + 2):
                q = (x / (r + .3)) ** 2 + (y / (r * sq + .3)) ** 2
                if q <= 1:
                    c = col(x / r, y / (r * sq), q) if callable(col) else col
                    if c:
                        self.dot(cx + x, cy + y, c)

    def outline(self, foot=None, soft=None):
        """a ring round the part, coloured from the pixel it goes round. soft: pixels of things behind, where the ring is lighter"""
        ring = {}
        for (x, y), c in self.items():
            for i, j, deep in ((-1, 0, 0), (0, -1, 0), (1, 0, 1), (0, 1, 1)):
                k = (x + i, y + j)
                if k not in self and ring.get(k, (0, -1))[1] < deep:
                    ring[k] = c, deep
        out = Part(self)
        for k, (c, deep) in ring.items():
            v = (DEEP if deep else LIGHT)[c]
            if soft and k in soft and c in (WHITE, PALE, MIST, HAZE):
                v = GREY if deep else HAZE
            if foot is not None and deep and k[1] >= foot:
                v = NAVY if v == SLATE else v
            out[k] = v
        return out


def round_col(v, w=.06):
    """a lit pipe: white a little in from the left, then down to grey"""
    return MIST if v < -.82 else WHITE if v < -.3 else PALE if v < .14 else MIST if v < .52 else HAZE if v < .84 else GREY


def stone(v):
    return MIST if v < -.45 else HAZE if v < .42 else GREY


def darker(c):
    return {WHITE: MIST, PALE: HAZE, MIST: HAZE, HAZE: GREY, GREY: SLATE}.get(c, c)


def draw(size, frame=0, sea=False, shadow=True):
    z = SIZE[size]
    W, H = z["w"] * T, z["h"] * T
    cx, gy = W // 2, H - z["foot"]
    big, med = size == "big", size == "medium"
    im = Image.new("RGBA", (W, H), (0, 0, 0, 0))
    p = im.load()
    done = {}

    def lay(part):
        for (x, y), c in part.items():
            if 0 <= x < W and 0 <= y < H:
                p[x, y] = a4(c)
                done[x, y] = c
    r0, r1, mast = z["r0"], z["r1"], z["mast"]
    if sea:
        pr, top = r0 * 1.15, (18 if big else 11 if med else 7)
        foam = Part()
        foam.oval(cx + 1, gy + 1, pr + (5 if big else 3), lambda u, v, q: SEA_D if q > .0 and (u + v > .5) else None)
        foam.oval(cx, gy, pr + (3.4 if big else 2.4), lambda u, v, q: (222, 230, 238) if q > .62 and v > -.5 else None)
        lay(foam)
        pile = Part()
        for k in range(top):
            pile.oval(cx, gy - k, pr, lambda u, v, q: YEL_D if u < -.86 or u > .3 else YEL)
        lay(pile.outline())
        if size != "small":                                # boat ladder down the pile
            lad = Part()
            lx, w = cx - int(pr * .45), 4 if big else 2
            ly = gy + int(math.sqrt(1 - .45 ** 2) * pr * SQ)
            for k in range(-1, top - 2):
                lad.dot(lx - w // 2, ly - k, INK), lad.dot(lx + w - w // 2, ly - k, INK)
                if k % 3 == 1:
                    for x in range(lx - w // 2 + 1, lx + w - w // 2):
                        lad.dot(x, ly - k, INK)
            lay(lad)
        base, pf = top, pr + (8 if big else 5 if med else 3)
        rh = 7 if big else 5 if med else 3
        plat = Part()
        for k in range(3):
            plat.oval(cx, gy - top + 2 - k, pf, (lambda u, v, q: YEL_D) if k < 2 else (lambda u, v, q: STEEL_B if q > .8 or u + v > .5 else (222, 230, 238)))
        lay(plat.outline())

        def rail(front):
            q = Part()
            n = int(pf)
            for x in range(-n, n + 1):
                y = math.sqrt(max(0, 1 - (x / pf) ** 2)) * pf * SQ * (1 if front else -1)
                q.dot(cx + x, gy - top + y - rh, YEL if x < n * .6 else YEL_D)
                if big:
                    q.dot(cx + x, gy - top + y - rh // 2, YEL_D)
                if (x + n) % (n // 2 if size == "small" else n // 3) == 0 or abs(x) == n:
                    for k in range(rh):
                        q.dot(cx + x, gy - top + y - k, YEL_D)
            return q
        lay(rail(False))
    else:
        pr, base = z["pad"], z["ph"]
        pad = Part()
        for k in range(base + 1):
            if k < base:
                pad.oval(cx, gy - k, pr, lambda u, v, q: stone(u - .1))
            else:                                          # its whole top, and a paler rim where it turns over
                pad.oval(cx, gy - k, pr, lambda u, v, q: (PALE if u + v < .5 else MIST) if q > .86 else MIST)
        lay(pad.outline(foot=gy))
        fl = Part()                                        # the mast's shadow on the pad, then its flange
        fl.oval(cx + r0 * .55, gy - base + 1, r0 + 1.5, HAZE)
        lay({k: c for k, c in fl.items() if k in pad})
        fl = Part()
        for k in range(2):
            fl.oval(cx, gy - base - k, r0 + (2.4 if big else 1.4), lambda u, v, q, k=k: stone(u) if not k else PALE if u + v < .3 else MIST)
        lay(fl.outline(soft=done))
        base += 2
    m = Part()                                             # the mast
    joints = [int(base + (mast - base) * j) for j in ((.34, .67) if big else (.5,) if med else ())]
    for k in range(base, mast + 1):
        r = r0 + (r1 - r0) * (k - base) / (mast - base)
        j = k in joints
        m.oval(cx, gy - k, r + (.5 if j else 0), lambda u, v, q, j=j: (darker(round_col(u)) if j else round_col(u)))
    for k in joints:                                       # a lit lip above each joint
        r = r0 + (r1 - r0) * (k - base) / (mast - base)
        for x in range(-int(r * .7), int(r * .3)):
            m.dot(cx + x, gy - k - 1 + math.sqrt(max(0, 1 - (x / r) ** 2)) * r * SQ, WHITE)
    lay(m.outline(soft=None))
    if sea:
        lay(rail(True))
    if size != "small" or not sea:                         # the door, on the mast's curve and a little to the left
        dw, dh = (6, 12) if big else (4, 8) if med else (2, 4)
        dx = -int(r0 * .25)
        up = (rh + 1) if sea and size != "small" else 0
        for x in range(-1, dw + 1):
            u = (dx - dw / 2 + x + .5) / r0
            y0 = gy - base + math.sqrt(max(0, 1 - u * u)) * r0 * SQ - 1
            for k in range(dh + 1):
                edge = x in (-1, dw) or k == dh
                if edge and size == "small":
                    continue
                if not (sea and k < up):
                    done[int(cx + dx - dw / 2 + x + .5), int(round(y0 - k))] = 0
                    p[int(cx + dx - dw / 2 + x + .5), int(round(y0 - k))] = a4(SLATE if edge and (x == dw or k == dh) else GREY if edge else NAVY if k == dh - 1 and big else HAZE if x < dw * .6 else GREY)
            if not sea and not (x in (-1, dw)) and size != "small":         # two steps down to the pad
                for n, c in enumerate((PALE, GREY, PALE, GREY) if big else (PALE, GREY)):
                    p[int(cx + dx - dw / 2 + x + .5), int(round(y0 + 1 + n))] = a4(c)
    # nacelle: slices from the bottom up, each a turned rectangle
    nw, nf, nb, nh = z["nac"]
    hz = mast + nh * .45                                   # the axis
    under = Part()
    for (x, y), c in list(done.items()):                   # the nacelle shades the top of the mast
        if gy - mast + (nw + nf) * .5 - 1 <= y <= gy - mast + (nw + nf) * .5 + (3 if big else 2) and abs(x - cx) <= r1 + .6 and c in (WHITE, PALE, MIST, HAZE):
            under[x, y] = darker(c)
    lay(under)
    nac = Part()
    for k in range(nh + 1):
        cut = 1.0 if k == nh else .4 if k == nh - 1 else .5 if k == 0 else 0
        for i in range(-2 * (nw + nb) - 4, 2 * (nw + nb) + 5):
            for j in range(-2 * (nw + nb) - 4, 2 * (nw + nb) + 5):
                x, yy = i / 2, j / 2
                y = yy / SQ
                t, s = x * -math.sin(YAW) + y * math.cos(YAW), x * math.cos(YAW) + y * math.sin(YAW)
                if -nb + cut <= t <= nf - cut and abs(s) <= nw - cut:
                    front = nf - t < nw - s
                    if k == nh:
                        c = WHITE if s < nw * .45 else PALE
                    elif k == nh - 1:
                        c = PALE if front else MIST
                    else:
                        c = (MIST if s < nw * .5 else HAZE) if front else (HAZE if k > nh * .35 else GREY)
                    nac.dot(cx + x, gy - mast - k + yy, c)
    if big:                                                # a hatch on the roof, a vent in its side, and the red lamp at the back
        for t in range(-13, -6):
            for s in range(-3, 4):
                e = t in (-13, -7) or s in (-3, 3)
                nac.dot(cx + t * -math.sin(YAW) + s * HX, gy - mast - nh + t * AY + s * HY, HAZE if e else PALE)
        for t in (-14, -12, -10, -8):
            for k in range(4, 9):
                nac.dot(cx - math.sin(YAW) * t + HX * (nw - .6), gy - mast - k + AY * t + HY * (nw - .6), GREY)
    lay(nac.outline(soft=None))
    if size != "small":
        lx, ly = cx + math.sin(YAW) * (nb - 2), gy - mast - nh - AY * (nb - 2)
        for x, y, c in (((0, 0, RED), (1, 0, RED), (0, -1, CORAL), (1, -1, BRICK), (0, 1, SLATE), (1, 1, SLATE)) if big else ((0, 0, RED), (0, -1, CORAL))):
            done[int(lx + x), int(ly + y)] = c
            p[int(lx + x), int(ly + y)] = a4(c)
    # rotor: a disc in the plane across the axis, so a point U along and V up it lands at (U cos, U sin * SQ - V)
    e = nf + (3 if big else 2 if med else 1.4)
    rx, ry = cx + AX * e, gy - hz + AY * e
    L, hb = z["blade"], z["hub"]
    blades = Part()
    for b in range(3):
        a = math.radians(-90 + 12 + frame * 30 + b * 120)
        u, v = math.cos(a), math.sin(a)
        X1, Y1 = u * HX, u * HY + v                        # the blade's direction on screen
        n = math.hypot(X1, Y1)
        nx, ny = -Y1 / n, X1 / n                           # across it
        if nx + ny * 1.2 > 0:
            nx, ny = -nx, -ny                              # towards the light
        for Y in range(int(ry - L * 1.1) - 2, int(ry + L * 1.1) + 3):
            for X in range(int(rx - L) - 2, int(rx + L) + 3):
                U = (X - rx) / HX
                V = (Y - ry) - U * HY
                q, s = U * u + V * v, -U * v + V * u
                if q < hb * .5 or q > L:
                    continue
                f = q / L
                wide = L * .128
                chord = L * .062 if f < .07 else L * .062 + (wide - L * .062) * math.sin(min(1, (f - .07) / .17) * math.pi / 2) if f < .24 else wide * (1 - (f - .24) / .76) ** .9 + 1.1
                lead = -chord * (.5 - .2 * min(1, max(0, (f - .07) / .17)))      # straight leading edge, the belly behind it
                if not lead <= s <= lead + chord:
                    continue
                k = ((X - rx) * nx + (Y - ry) * ny)
                w = chord * (abs(nx * (-v * HX) + ny * (-v * HY + u)))            # its width on screen
                mid = (lead + chord / 2) * (nx * (-v * HX) + ny * (-v * HY + u))
                t = .5 - (k - mid) / max(1, w)             # 0 at the lit edge, 1 at the shaded one
                red = f > .84 or (size != "small" and .62 < f < .72)
                if f < .07:
                    c = PALE if t < .5 else HAZE
                elif red:
                    c = CORAL if t < .55 else BRICK
                else:
                    c = WHITE if t < .46 else PALE if t < .72 else MIST if t < .9 or w < 5 else HAZE
                blades[X, Y] = c
    sh = Part()                                            # what the blades shade on the mast and nacelle
    d = 4 if big else 2 if med else 1
    for (x, y) in blades:
        k = (x + d, y + d)
        if k in done and k not in blades and done[k] in (WHITE, PALE, MIST, HAZE) and k[1] < gy - base - 14:
            sh[k] = darker(done[k])
    lay(sh)
    lay(blades.outline(soft=set(done)))
    spin = Part()
    for i in range(0, int(hb * 2.6) + 1):
        o = i / 2
        r = hb * math.sqrt(max(0, 1 - (o / (hb * 1.35)) ** 2)) + .2
        for Y in range(-int(r) - 2, int(r) + 3):
            for X in range(-int(r) - 2, int(r) + 3):
                U = X / HX
                V = Y - U * HY
                if U * U + V * V <= r * r:
                    g = (X * .8 + Y) / hb + (hb - r) / hb * -.5
                    spin.dot(rx + AX * o + X, ry + AY * o + Y, WHITE if g < -.35 else PALE if g < .2 else MIST if g < .6 else HAZE if g < 1.0 else GREY)
    lay(spin.outline(soft=set(done)))
    return im


def ground_shadow(size):
    """the strip of darker grass to the right of and below the pad, as a picture to lay on the grass"""
    z = SIZE[size]
    W, H = z["w"] * T, z["h"] * T
    im = Image.new("RGBA", (W, H), (0, 0, 0, 0))
    q = Part()
    d = 4 if size == "big" else 3 if size == "medium" else 2
    q.oval(W // 2 + d, H - z["foot"] + d - 1, z["pad"], (65, 180, 131))
    for (x, y), c in q.items():
        if 0 <= x < W and 0 <= y < H:
            im.putpixel((x, y), a4(c))
    return im


def budget(size, sea):
    old, old_f = v1.draw, v1.SIZE
    v1.draw, v1.SIZE = (lambda s, f, q: draw(s, f, q)), SIZE
    try:
        return v1.budget(size, sea)
    finally:
        v1.draw, v1.SIZE = old, old_f


def scene(frame=0):
    keep = v1.draw
    v1.draw = lambda s, f=0, q=False: draw(s, f, q)
    try:
        b = v1.scene(frame)
    finally:
        v1.draw = keep
    for s, x, y in (("big", 3, 4), ("medium", 13, 10), ("small", 17, 13)):
        b.put(ground_shadow(s), x * T, y * T)
    return b


def on(im, sea, size=None):
    g = kit.meta("port", 368 if sea else 1)
    bg = Image.new("RGBA", im.size)
    for y in range(0, im.height, T):
        for x in range(0, im.width, T):
            bg.paste(g, (x, y))
    if not sea and size:
        bg.alpha_composite(ground_shadow(size))
    bg.alpha_composite(im)
    return bg


def main():
    out = os.path.join(kit.HERE, "mockups")
    sn = v1.snapped
    # before and after
    sh = Sheet(28 * 2 + 4 * (9 * 48 + 20) + 40, 112 + 40 + 14 * 48 + 60 + 8 * 48 + 60, "Power Plant turbines: before and after", "V1 on the left of each pair, V2 on the right. Same sizes and same cells.")
    x = 28
    for sea in (False, True):
        for n, (nm, f) in enumerate((("V1", v1.draw), ("V2", draw))):
            sh.pic(on(sn(f("big", 0, sea)), sea, "big" if n else None), x, 112, 3, "Big %s, %s" % ("at sea" if sea else "on land", nm))
            x += 9 * 48 + 20
        x += 20
    x, y = 28, 112 + 40 + 14 * 48 + 24
    for s in ("medium", "small"):
        for sea in (False, True):
            for n, (nm, f) in enumerate((("V1", v1.draw), ("V2", draw))):
                a = on(sn(f(s, 0, sea)), sea, s if n else None)
                sh.pic(a, x, y, 3, "%s, %s" % (s.capitalize() if not sea else "At sea", nm))
                x += a.width * 3 + 14
            x += 12
    sh.save("11_turbines_before_after.png")
    sc = scene().render()
    st = {(s, q): budget(s, q) for s in SIZE for q in (False, True)}
    sh = Sheet(28 * 2 + sc.width * 3 + 40 + 830, 112 + 32 + sc.height * 3 + 60 + 34 + 448 + 30, "Power Plant turbines, V2", "Perspective and outline pass. Small, medium and big, on land and at sea.")
    sh.pic(sc, 28, 112, 3, "In a map: grass, quay and sea")
    x, y = 28, 112 + 32 + sc.height * 3 + 24
    for s in SIZE:
        sh.d.text((x, y), "%s, %d x %d cells" % (s.capitalize(), SIZE[s]["w"], SIZE[s]["h"]), fill=kit.FG, font=kit.font(22, True))
        for f in range(FRAMES):
            g = v1.gridded(sn(draw(s, f)), 2)
            sh.im.paste(g.convert("RGB"), (x, y + 34))
            x += g.width + 8
        x += 24
    nx = 28 + sc.width * 3 + 40
    tell = lambda s, q: "%s %s: %d spinning tiles, %d still ones, %d cells." % (s.capitalize(), "at sea" if q else "on land", st[s, q]["moving"], st[s, q]["still"], st[s, q]["cells"])
    sh.notes(nx, 112, 830, [
        ("What changed", ["The rotor and nacelle are turned to the left, so you see the roof, the nose and the shaded side, and the blades sweep a slanted oval.",
                          "Mast, pad and sea platform are drawn as round solids, so joints and rims curve towards you. The platform's rail goes round behind the mast.",
                          "Every blade is lit on its upper left edge, and shades the mast as it passes.",
                          "Outlines use each part's own colours: pale on the lit side, slate on the dark side, navy only at the ground, red round red, ochre round yellow.",
                          "The pads shade the grass."]),
        ("Walking round them", ["Only the foot blocks you: 1 cell on the small and medium, 3 x 2 on the big. Mast and blades are drawn over people, so you walk behind them."]),
        ("Colours", ["Still only General's own palettes."]),
        ("Tile cost", [tell(*k) for k in st] + ["Every turbine of a size shares one set, so ten cost the same as one. They then turn in step."])])
    sh.save("12_power_plant_turbines_v2.png")
    fr = [scene(f).render().convert("RGB").resize((sc.width * 2, sc.height * 2), Image.NEAREST) for f in range(FRAMES)]
    fr = [f.quantize(128, dither=Image.Dither.NONE) for f in fr]
    fr[0].save(os.path.join(out, "13_power_plant_turbines_v2.gif"), save_all=True, append_images=fr[1:], duration=130, loop=0)
    for k, v in st.items():
        print(*k, v)


if __name__ == "__main__":
    main()
