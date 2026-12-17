"""Orchid's map preview mockups. Each function returns a kit.Art (240x112, 15 colours)."""
import math

from kit import Art, H, W, _h, noise


def lerp(pts):
    def f(x):
        for (a, b), (c, d) in zip(pts, pts[1:]):
            if a <= x <= c:
                return b + (d - b) * (x - a) / max(1, c - a)
        return pts[-1][1] if x > pts[-1][0] else pts[0][1]
    return f


def rough(f, amp=3, sc=6, seed=1):
    return lambda x: f(x) + (noise(x / sc, 0, seed) - .5) * 2 * amp + (noise(x / 2, 3, seed) - .5) * amp * .5


# ------------------------------------------------------------------ Kantu Falls
def kantu_falls():
    a = Art(dict(sky="cde6ff", haze="e6f6ff", white="ffffff", far="c5cdd5", w1="6a94cd", w2="94bdee", w3="c5deff",
                 r0="6a5252", r1="947373", r2="bd9c8b", r3="dec5ac", g0="417b62", g1="6aac73", g2="a4d58b",
                 red="cd6252", navy="6a94cd"))
    rk = ["r0", "r1", "r2", "r3", "r3"]
    gr = ["g0", "g1", "g2"]
    a.bands([(0, "sky"), (22, "haze")])
    a.cloud([(40, 14, 22, 4), (56, 11, 14, 5), (24, 16, 16, 3)], "white", "haze")
    a.cloud([(196, 9, 20, 3), (212, 6, 12, 4)], "white", "haze")
    ridge = rough(lerp([(0, 34), (30, 24), (60, 30), (84, 20), (240, 12)]), 4, 9, 4)
    for x, y in a.under(ridge):
        n = noise(x / 4, y / 30, 3) * .6 + noise(x / 11, y / 14, 8) * .4
        a.set(x, y, "w3" if n < .45 and y > ridge(x) + 2 else "sky" if y < 64 or (x + y) % 2 else "haze")
    # three tiers of cliff, each with a grassy lip, stepping down towards the viewer
    for k, (pts, size, sd) in enumerate([
            ([(58, 60), (70, 22), (92, 12), (150, 8), (200, 10), (240, 4)], (22, 20), 5),
            ([(30, 74), (46, 50), (74, 40), (130, 38), (180, 36), (240, 30)], (26, 20), 11),
            ([(0, 72), (20, 70), (48, 66), (90, 64), (160, 62), (196, 58), (240, 52)], (30, 19), 23)]):
        f = rough(lerp(pts), 2, 7, sd)
        m = {(x, y) for x, y in a.under(f) if x >= pts[0][0]}
        a.rocks(m, rk, size, sd, light=lambda x, y: -.12 if x > 150 else .1)
        a.bush(lambda x, f=f: f(x) - 4, gr, 0, 1)
        for x in range(pts[0][0], W):
            t = int(f(x))
            d = 3 + int(3 * noise(x / 3, 1, sd)) + (1 if x % 3 == 0 else 0)
            for y in range(t - 1, t + d):
                a.set(x, y, "g2" if y < t + 1 else "g1" if y < t + d - 1 else "g0")

    def fall(x0, x1, y0, y1, flare=3, seed=1, spray=1.0):
        for y in range(y0 - 2, y1):
            t = max(0, (y - y0) / max(1, y1 - y0))
            l, r = x0 - flare * t - 1.6 * (noise(y / 5, 1, seed) - .5), x1 + flare * t + 1.6 * (noise(y / 5, 9, seed) - .5)
            for x in range(int(l), int(r) + 1):
                u = (x - l) / max(1, r - l)
                if y < y0 + 2 * abs(u - .5) ** 2 * 6 - 1:          # the lip curves over
                    continue
                n = noise(u * (x1 - x0) / 2.1, y / 19 + seed, seed)
                c = "w1" if u > .94 else "white" if n > .64 or u < .05 else "w3" if n > .42 else "w2" if n > .2 else "w1"
                if y < y0 + 3 and n > .3:
                    c = "white"
                a.set(x, y, c)
        rnd = __import__("random").Random(seed)
        w = x1 - x0 + 2 * flare
        for i in range(int(w / 2.6)):                              # spray at the foot
            cx = x0 - flare - 2 + rnd.random() * (w + 4)
            rr = rnd.uniform(1.6, 3.6) * spray
            cy = y1 - rnd.uniform(-1, 2.5) * spray
            a.fill(a.ell(cx + 1, cy + 1, rr, rr * .8), "w3")
            a.fill(a.ell(cx, cy, rr, rr * .8), "white")
    for x, y, r, sd in ((76, 22, 6, 1), (90, 13, 5, 2), (160, 7, 6, 3), (176, 7, 5, 4), (228, 4, 7, 5), (56, 47, 6, 6), (88, 39, 5, 7),
                        (170, 37, 6, 8), (236, 30, 7, 9), (72, 65, 5, 10), (168, 61, 7, 11), (182, 59, 5, 12), (230, 53, 6, 13)):
        clump(a, x, y, r, gr, sd)
    fall(118, 137, 10, 38, 1, 2, .8)
    fall(110, 141, 40, 63, 2, 5)
    fall(199, 207, 9, 33, 1, 12, .7)
    fall(197, 209, 35, 58, 1, 14, .7)
    # the pool
    pool = lambda x: 88 + 1.5 * math.sin(x / 19)
    for x, y in a.under(pool):
        n = noise(x / 13, y / 1.6, 31)
        c = "w2" if n > .46 else "w1"
        if n > .74:
            c = "w3"
        if abs(x - 124) < 46 - (y - 88) * .7 and noise(x / 6, y / 1.4, 7) > .5:
            c = "white" if y < 96 else "w3"
        a.set(x, y, c)
    fall(101, 148, 65, 90, 4, 8, 1.3)
    # the shrine's islet
    for x in range(5, 84):
        u = abs(x - 44) / 39
        top, foot = 91 + 5 * u ** 4, 101 + 1.5 * noise(x / 5, 2, 3) - 5 * u ** 5
        for y in range(int(top), int(foot) + 1):
            e = y - top
            a.set(x, y, "g2" if e < 2 else "g1" if e < 4 + _h(x, 0, 1) * 2 else "r2" if e < 7 and _h(x // 4, 1, 2) > .4 else "r1" if y < foot - 1 else "r0")
        if _h(x // 3, 5, 5) > .3:
            a.set(x, int(foot) + 1, "white")
    cx, b = 43, 91
    a.rect(cx - 21, b - 3, 42, 3, "far"); a.rect(cx - 21, b - 1, 42, 1, "r1")
    a.rect(cx - 16, b - 16, 32, 13, "r2")
    a.rect(cx - 16, b - 16, 32, 3, "r0"); a.rect(cx - 16, b - 5, 32, 2, "r1")
    for i in (-11, 9):                                            # lanterns under the eave
        a.rect(cx + i, b - 13, 3, 4, "red"); a.rect(cx + i, b - 12, 2, 1, "r3")
    for i in (-16, -7, 5, 14):
        a.rect(cx + i, b - 14, 2, 11, "red")
    a.rect(cx - 4, b - 13, 8, 10, "navy"); a.rect(cx - 4, b - 13, 8, 1, "r3")

    def roof(y, w, h, up):
        for j in range(h):
            t = j / (h - 1)
            half = w * (.68 + .32 * t ** 1.5)
            for x in range(int(-half), int(half) + 1):
                lift = up * max(0, abs(x) / w - .55) ** 2 * 5
                a.set(cx + x, y + j - lift, "g2" if j < 1 else "g0" if (x % 4 == 0 or j == h - 1) else "g1")
    roof(b - 24, 22, 9, 4)
    a.rect(cx - 9, b - 29, 18, 5, "red"); a.rect(cx - 9, b - 25, 18, 1, "r0")
    roof(b - 36, 15, 8, 4)
    for s in (-1, 1):
        a.line(cx + s * 9, b - 36, cx + s * 14, b - 40, "red")
    a.line(cx - 10, b - 37, cx + 10, b - 37, "red"); a.set(cx, b - 38, "r3"); a.set(cx, b - 39, "red")
    # near bank and ferns
    a.bush(lambda x: 91 + (240 - x) * .34 + 2 * math.sin(x / 7), gr, seed=8, r=8, x0=176)
    a.bush(lambda x: 100 + x * .3, gr, seed=3, r=7, x0=0, x1=40)
    a.tuft(222, 116, gr, 11, 30, 1.25, 5)
    a.tuft(184, 118, gr, 9, 20, 1.2, 9, 2.4)
    return a


# ------------------------------------------------------------------ Mt. Batok
def mt_batok():
    a = Art(dict(sky="cde6ff", haze="e6f6ff", white="ffffff", far="c5d5d5", c0="414a5a", r0="6a6a73", r1="948c8b",
                 r2="bdb4a4", r3="d5cdbd", r4="eee6d5", g0="4a8362", g1="7bbd73", g2="b4de94", w1="7bb4bd", w2="a4d5cd"))
    rk = ["r0", "r1", "r2", "r3", "r4"]
    gr = ["g0", "g1", "g2"]
    a.bands([(0, "sky"), (30, "haze")])
    a.cloud([(58, 18, 26, 5), (74, 13, 16, 6), (40, 21, 20, 3)], "white", "haze")
    a.cloud([(120, 8, 18, 2), (134, 6, 10, 3)], "white", "haze")
    a.bush(rough(lerp([(0, 60), (40, 54), (90, 58), (150, 50), (240, 50)]), 3, 10, 3), ["far", "far", "w2"], 84, 4, 8)
    water = 84

    def crag(pts, seed, size, lt=0):
        f = rough(lerp(pts), 2.2, 4, seed)
        m = {(x, y) for x, y in a.under(f, water + 1) if pts[0][0] <= x <= pts[-1][0]}
        a.rocks(m, rk, size, seed, p=3.2, light=lambda x, y: lt, jitter=.4)
        return f
    crag([(2, 84), (8, 62), (12, 34), (18, 16), (25, 9), (31, 14), (35, 34), (43, 52), (48, 84)], 4, (15, 27), .08)
    crag([(38, 84), (44, 60), (50, 46), (57, 42), (63, 52), (68, 66), (78, 74), (84, 84)], 14, (15, 20))
    crag([(96, 84), (104, 66), (114, 48), (122, 22), (134, 8), (152, 4), (168, 8), (186, 0), (240, -4)], 8, (25, 30), .05)
    # boulders piled around the old quarry adit
    for cx, cy, rx, ry, sd in ((112, 82, 18, 13, 3), (134, 72, 13, 12, 5), (207, 76, 18, 15, 7), (231, 86, 20, 18, 9),
                               (170, 46, 30, 9, 12)):
        boulder(a, cx, cy, rx, ry, rk, sd)
    mouth(a, 169, 92, 22, 36, "c0", "r0", 5)
    for cx, cy, rx, ry, sd in ((148, 86, 8, 8, 31), (190, 88, 7, 6, 33)):
        boulder(a, cx, cy, rx, ry, rk, sd)
    # water, with the crags upside down in it
    for y in range(water, H):
        for x in range(W):
            if x > 146:
                continue
            src = a.get(x + int(1.4 * math.sin(y * 1.3 + x / 17)), max(0, 2 * water - y - 2))
            c = {"r0": "w1", "r1": "w1", "r2": "w1", "r3": "w2", "r4": "w2", "far": "w2", "g0": "w1", "g1": "w1"}.get(src, "haze" if src in ("haze", "white") else "w2")
            if noise(x / 12, y / 1.3, 9) > .72:
                c = "white"
            if y == water:
                c = "r0"
            a.set(x, y, c)
    g = rough(lerp([(118, 112), (136, 96), (150, 90), (200, 89), (240, 94)]), 1.4, 6, 2)
    for x in range(118, W):
        for y in range(int(g(x)), H):
            e = y - g(x)
            n = noise(x / 7, y / 2.2, 4)
            a.set(x, y, "r4" if e < 1 or n > .7 else "r3" if n > .36 else "r2")
    for cx, cy, rx, ry, sd in ((128, 104, 13, 9, 21), (150, 109, 10, 6, 22), (214, 101, 12, 8, 23)):
        boulder(a, cx, cy, rx, ry, rk, sd)
    # greenery caught in the granite
    for x, y, s in ((128, 24, 3), (168, 14, 5), (205, 34, 7), (20, 22, 9), (34, 44, 4), (222, 58, 2), (57, 48, 6)):
        a.tuft(x, y + 4, gr, 8, 9, 1.4, s, 1.2)
    for cx, cy, r in ((206, -2, 10), (222, 2, 12), (238, 6, 14), (232, 14, 9)):
        clump(a, cx, cy, r, gr)
    a.bush(lambda x: 92 + x * .35 + 2 * math.sin(x / 6), gr, seed=12, r=8, x0=0, x1=56)
    a.tuft(228, 117, gr, 11, 26, 1.25, 8)
    a.tuft(8, 116, gr, 9, 26, 1.1, 4)
    return a


def bank(a, cx, cy, w, h, body, top, rim=None, seed=1):
    """A flat-bottomed drift of smoke or fog made of small puffs."""
    puffs = []
    n = max(4, int(w / 5))
    for i in range(n):
        t = (i + .5) / n * 2 - 1
        r = h * (1 - t * t) ** .5 * (.6 + .6 * _h(i, 3, seed)) + 1.2
        puffs.append((cx + t * w, cy - r * .35, r * 1.5, r * .8))
    if rim:
        for p in puffs:
            for x, y in a.ell(p[0], p[1], p[2] + 2, p[3] + 1.6):
                if (x + y) % 2:
                    a.set(x, y, rim)
    for p in puffs:
        a.fill(a.ell(*p), body)
    for x0, y0, rx, ry in puffs:
        a.fill(a.ell(x0 - 1, y0 - ry * .35, rx * .72, max(.8, ry * .5)), top)


def mouth(a, cx, yb, w, h, dark, rim, seed=1):
    """An irregular cave mouth: a lopsided arch with chipped edges and a lit lower lip of rock."""
    pts = []
    for i in range(19):
        t = math.pi * i / 18
        k = 1 + (_h(i, 1, seed) - .5) * .2
        pts.append((cx - w * math.cos(t) * (abs(math.cos(t)) ** -.22 if abs(math.cos(t)) > .05 else 1) * k,
                    yb - h * .42 - h * .58 * math.sin(t) ** .8 * k))
    pts = [(cx - w * 1.02, yb)] + pts + [(cx + w * .98, yb)]
    return a.cave(pts, dark, rim)


def clump(a, cx, cy, r, ramp, seed=1):
    """A hanging or standing ball of leaves with a sawtooth rim."""
    for x in range(int(cx - r * 1.5), int(cx + r * 1.5) + 1):
        for y in range(int(cy - r - 3), int(cy + r + 4)):
            an = math.atan2(y - cy, x - cx)
            d = math.hypot((x - cx) / 1.3, y - cy) + (((an * r / 2.6) % 1) - .5) * 2.6 + (_h(x // 2, y // 2, seed) - .5) * 1.6
            if d <= r:
                u = ((x - cx) * .4 + (y - cy)) / r + (_h((x + (y // 2) % 2) // 2, y // 2, seed + 3) - .5) * .75
                a.set(x, y, ramp[2] if u < -.35 else ramp[1] if u < .35 else ramp[0])


def boulder(a, cx, cy, rx, ry, ramp, seed=1):
    """One big rounded boulder: lit cap, mid body, dark right and foot, thin crack-tone edge."""
    for x in range(int(cx - rx - 2), int(cx + rx + 3)):
        for y in range(int(cy - ry - 2), int(cy + ry + 3)):
            dx, dy = (x - cx) / rx, (y - cy) / ry
            d = (abs(dx) ** 2.5 + abs(dy) ** 2.5) ** .4 + (noise(x / 6, y / 6, seed) - .5) * .16
            if d > 1:
                continue
            u = dx * .62 + dy * .95 + (noise(x / 5, y / 4, seed + 1) - .5) * .5
            t = 3 if u < -.22 else 2 if u < .3 else 1
            if u < -.62 and len(ramp) > 4:
                t = 4
            if abs(u - .3) < .07 and (x + y) % 2:
                t = 2 if t == 1 else 1
            if d > .93:
                t = 0 if u > -.1 else 2
            a.set(x, y, ramp[t])


# ------------------------------------------------------------------ Power Plant
def power_plant():
    a = Art(dict(s1="a4cdf6", s2="c5e6ff", haze="e6f6ff", white="ffffff", t2="cdd5e6", t1="9ca4bd", t0="6a7394",
                 far="acc5cd", sea="83b4de", g0="5a9c5a", g1="83c562", g2="b4e273", g3="deeea4", red="de7b6a", tan="dec594"))
    a.bands([(0, "s1"), (14, "s2"), (40, "haze")])
    a.cloud([(96, 30, 34, 5), (120, 24, 20, 7), (76, 34, 24, 3)], "white", "haze")
    a.cloud([(206, 48, 30, 4), (222, 43, 18, 5)], "white", "s2")
    a.cloud([(18, 52, 26, 3)], "white", "s2")
    a.bands([(62, "sea"), (70, "sea")], {(x, y) for x in range(W) for y in range(62, 80)})
    for i in range(60):
        x, y = int(_h(i, 1, 4) * W), 63 + int(_h(i, 2, 4) * 9)
        a.line(x, y, x + 3 + 8 * _h(i, 3, 4), y, "haze" if y > 65 else "s2")
    a.bush(rough(lerp([(0, 62), (40, 58), (84, 64), (110, 68), (111, 90)]), 1, 8, 3), ["far", "far", "far"], 80, 3, 6, 0, 108, 1)
    a.fill({(x, y) for x, y in a.under(lambda x: 69 + 2 * noise(x / 6, 1, 5), 80) if x < 110 - (80 - y) * .4}, "g3")

    def turbine(x, yb, yh, w, ln, rot, cut=0):
        for y in range(int(yh), int(yb)):
            t = (y - yh) / (yb - yh)
            hw = max(.5, w * (.45 + .55 * t))
            l, r = round(x - hw), round(x + hw)
            if w < 1:
                l = r = int(x)
            for xx in range(l, r + 1):
                u = (xx - l) / max(1, r - l)
                a.set(xx, y, "white" if u < .34 else "t2" if u < .72 else "t1")
            if w > 4:
                a.set(r, y, "t0")
        for k in range(3):
            an = rot + k * 2 * math.pi / 3
            ux, uy = math.sin(an), -math.cos(an)
            nx, ny = -uy, ux
            for i in range(int(ln * 2)):
                t = i / (ln * 2)
                wd = w * (.5 + 1.5 * min(1, t * 6)) * (1 - t) ** .75 * .52 + .4
                for j in range(-int(wd * 1), int(wd * 2) + 1):
                    q = j / max(1, wd * 2)
                    px, py = x + ux * t * ln + nx * j * .5, yh + uy * t * ln + ny * j * .5
                    lit = (nx * -1 + ny * -1) * (1 if j > wd * .5 else -1)
                    c = "white" if q < .45 else "t2"
                    if q > .8 and wd > 1:
                        c = "t1"
                    if t > .86 and w > 2.4:
                        c = "red" if q < .5 else "red"
                    a.set(px, py, c)
        r = max(1, w * .95)
        a.fill(a.ell(x, yh, r, r), "t2")
        if r > 2:
            a.fill(a.ell(x - r * .25, yh - r * .25, r * .6, r * .6), "white")
            for th in range(0, 100):
                an = th / 100 * math.pi - .5
                a.set(x + math.cos(an) * r, yh + math.sin(an) * r, "t1")
    for x, yb, yh, w, ln, rot in ((20, 62, 36, .6, 13, .4), (46, 62, 32, .6, 14, 1.3), (72, 66, 40, .6, 12, .9)):
        turbine(x, yb, yh, w, ln, rot)
    hill1 = rough(lerp([(0, 82), (60, 76), (120, 72), (180, 70), (240, 64)]), 1.5, 22, 5)
    turbine(150, 74, 24, 1.6, 25, .25)
    turbine(112, 76, 38, 1.1, 18, 1.0)

    def meadow(f, sd, ramp):
        for x, y in a.under(f):
            e = y - f(x)
            n = noise(x / 9, y / 2.6, sd) * .75 + _h(x // 2, y, sd) * .25
            a.set(x, y, ramp[3] if e < 1 else ramp[2] if n > .56 else ramp[1] if n > .3 else ramp[0])
    meadow(hill1, 5, ["g1", "g2", "g3", "g3"])
    # the transformer shed and its fence on the far hill
    sx, sy = 172, 60
    a.rect(sx, sy, 40, 14, "t2"); a.rect(sx, sy + 12, 40, 2, "t1")
    a.poly([(sx - 3, sy), (sx + 3, sy - 8), (sx + 37, sy - 8), (sx + 43, sy)], "t1")
    for i in range(0, 42, 3):
        a.line(sx - 1 + i, sy - 1, sx + 4 + i * .82, sy - 8, "t2")
    a.line(sx + 3, sy - 8, sx + 37, sy - 8, "white"); a.rect(sx - 3, sy, 47, 1, "t0")
    a.rect(sx + 6, sy + 3, 12, 11, "t0")
    for i in range(0, 10, 2):
        a.rect(sx + 7, sy + 4 + i, 10, 1, "t1")
    a.rect(sx + 24, sy + 4, 9, 5, "t0"); a.rect(sx + 25, sy + 5, 3, 2, "s2")
    hill2 = rough(lerp([(0, 78), (50, 84), (110, 92), (170, 88), (240, 78)]), 1.5, 18, 9)
    meadow(hill2, 8, ["g0", "g1", "g2", "g3"])
    # track
    for y in range(80, H):
        t = (y - 80) / 32
        c, hw = 176 - 44 * t ** 1.4, 2 + 17 * t
        for x in range(int(c - hw), int(c + hw)):
            if y >= hill2(min(W - 1, max(0, x))) and noise(x / 4, y / 2, 3) > .12:
                a.set(x, y, "tan" if abs(x - c) < hw * .9 else "g1")
    turbine(57, 104, 20, 6.2, 58, 2.45 - 2 * math.pi / 3)
    for i in range(-11, 12):
        for y in range(99, 108):
            if (i / 11) ** 2 + ((y - 103) / 4.5) ** 2 <= 1:
                a.set(57 + i, y, "t2" if y < 103 else "t1")
    turbine(57, 102, 20, 6.2, 58, 2.45 - 2 * math.pi / 3)
    gr = ["g0", "g1", "g2"]
    for cx, r, sd in ((36, 7, 1), (78, 6, 2), (92, 5, 3)):
        clump(a, cx, 111, r, gr, sd)
    a.tuft(10, 116, gr, 9, 24, 1.2, 4, 2.4)
    a.bush(lambda x: 92 + (240 - x) * .5 + 2 * math.sin(x / 5), gr, seed=6, r=8, x0=200)
    return a


# ------------------------------------------------------------------ Abandoned House
def abandoned_house():
    a = Art(dict(s1="b4acc5", s2="cdc5d5", haze="dedee6", white="eeeef6", far="a49cb4", k0="4a4a62", k1="6a6a83",
                 w1="a49cb4", w2="c5c5c5", w3="e6e6d5", st="9ca483", g0="4a6a62", g1="6a9473", g2="94b483",
                 b="7b6262", lamp="f6dea4"))
    gr = ["g0", "g1", "g2"]
    a.bands([(0, "s1"), (16, "s2"), (40, "haze")])
    a.fill(a.ell(196, 20, 12, 12), "haze"); a.fill(a.ell(196, 20, 10, 10), "white")
    a.cloud([(206, 26, 24, 3), (184, 30, 20, 2)], "s2")
    a.cloud([(40, 12, 30, 3), (64, 9, 18, 3)], "s2")

    def tree(x, yb, hgt, c, seed, lean=0, w=3.0, depth=5):
        rnd = __import__("random").Random(seed)

        def limb(px, py, an, ln, wd, n):
            for i in range(int(ln * 1.5)):
                t = i / (ln * 1.5)
                ww = wd * (1 - .45 * t)
                for k in range(int(-ww), int(ww) + 1):
                    a.set(px + k, py, c if not isinstance(c, tuple) else c[1] if k <= -ww * .2 and ww > 1 else c[0])
                px += math.sin(an) * .67
                py -= math.cos(an) * .67
                an += rnd.uniform(-.09, .09)
            if n:
                for s in (-1, 1):
                    limb(px, py, an + s * rnd.uniform(.3, .75), ln * rnd.uniform(.6, .8), wd * .55, n - 1)
        limb(x, yb, lean, hgt, w, depth)
    for x, h, sd in ((12, 18, 3), (64, 15, 4), (176, 17, 8), (222, 18, 9)):
        tree(x, 78, h, "far", sd, 0, 1.4, 4)
    a.bush(rough(lerp([(0, 64), (60, 68), (120, 74), (180, 66), (240, 60)]), 2, 8, 2), ["far", "far", "s1"], 92, 5, 7)
    hill = lerp([(0, 92), (50, 82), (80, 78), (160, 78), (190, 82), (240, 92)])
    for x, y in a.under(hill):
        n = noise(x / 8, y / 2.4, 4)
        a.set(x, y, "g2" if y < hill(x) + 1 or n > .68 else "g1" if n > .34 else "g0")

    # the house: three stepped storeys, a long balcony, a tall dark doorway
    def wall(x, y, w, h, side=5):
        a.rect(x, y, w, h, "w3")
        a.rect(x + w, y, side, h, "w1")
        for i in range(w):
            for j in range(h):
                n = noise((x + i) / 2.6, (y + j) / 11, 21) - .16 * j / h + .06
                if n > .78:
                    a.set(x + i, y + j, "st")
                elif n > .66 or (j > h - 3):
                    a.set(x + i, y + j, "w2")

    def slab(x, y, w, side=5):
        a.rect(x - 2, y, w + 4, 2, "white"); a.rect(x - 2, y + 2, w + 4 + side, 1, "k1")
        a.rect(x + w + 2, y, side, 2, "w2")

    def window(x, y, w=7, h=9, lit=False):
        a.rect(x - 1, y - 1, w + 2, h + 2, "w2")
        a.rect(x, y, w, h, "lamp" if lit else "k0")
        a.rect(x + w // 2, y, 1, h, "w1"); a.rect(x, y + h // 2, w, 1, "w1")
        if not lit:
            a.line(x, y + 2, x + 2, y, "k1")
        a.rect(x - 2, y + h + 1, w + 4, 1, "w1")
    hx = 78
    wall(hx, 46, 76, 34); wall(hx + 12, 24, 52, 22); wall(hx + 25, 10, 26, 14)
    slab(hx + 25, 8, 26); slab(hx + 12, 22, 52); slab(hx, 44, 76)
    window(hx + 34, 13, 8, 7)
    for x in (15, 25, 45, 55):
        window(hx + x, 29, 6, 9, x == 45)
    a.rect(hx + 10, 40, 56, 1, "white")
    for x in range(hx + 10, hx + 66, 3):
        a.rect(x, 41, 1, 3, "w1")
    for x in (5, 16, 53, 64):
        window(hx + x, 54, 7, 12)
    a.rect(hx + 28, 47, 20, 33, "w2"); a.rect(hx + 26, 46, 24, 3, "white"); a.rect(hx + 26, 49, 24, 1, "k1")
    a.rect(hx + 31, 52, 14, 28, "k0"); a.rect(hx + 31, 52, 3, 28, "k1"); a.rect(hx + 42, 60, 3, 20, "b")
    a.line(hx + 42, 60, hx + 44, 57, "b")
    for pts in (((hx + 70, 47), (hx + 67, 53), (hx + 70, 57), (hx + 66, 64)), ((hx + 14, 25), (hx + 18, 28), (hx + 16, 33))):
        for p, q in zip(pts, pts[1:]):
            a.line(*p, *q, "w1")
    for x, y, r, sd in ((hx + 1, 78, 8, 1), (hx + 22, 80, 6, 2), (hx + 58, 80, 7, 3), (hx + 78, 78, 9, 4), (hx + 12, 47, 4, 7), (hx + 66, 45, 4, 8)):
        clump(a, x, y, r, gr, sd)
    for i in range(9):                                            # creeper down the corner
        clump(a, hx + 73 + 2 * math.sin(i), 46 + i * 4, 3, gr, i)
    # path and steps
    for y in range(80, H):
        t = (y - 80) / 32
        c, hw = 116 - 8 * t, 8 + 25 * t
        step = int(8 * t ** .75 * 1.0 + .001)
        for x in range(int(c - hw), int(c + hw) + 1):
            e = (8 * t ** .75) % 1
            col = "white" if e < .28 else "w2" if e < .7 else "w1"
            if noise(x / 2.2, y / 2, 5) > .8:
                col = "st"
            a.set(x, y, col)
    for s in (-1, 1):
        for y0, hh in ((88, 9), (100, 15)):
            t = (y0 - 80) / 32
            x = int(116 - 8 * t + s * (12 + 25 * t))
            w = 3 + int(3 * t)
            a.rect(x - w, y0 - hh, 2 * w, hh, "w2"); a.rect(x + w - 2, y0 - hh, 2, hh, "k1"); a.rect(x - w, y0 - hh, 2, hh, "w3")
            a.rect(x - w - 1, y0 - hh - 2, 2 * w + 2, 2, "white"); a.rect(x - w - 1, y0 - hh, 2 * w + 2, 1, "k1")
    # fog lies in drifts
    for cx, cy, rx, ry in ((20, 78, 40, 3), (50, 81, 24, 2), (208, 76, 38, 3), (188, 80, 20, 2), (232, 84, 22, 3)):
        for x, y in a.ell(cx, cy, rx + 3, ry + 2):
            if (x + y) % 2:
                a.set(x, y, "haze")
        a.fill(a.ell(cx, cy, rx, ry), "haze")
    a.bush(lambda x: 92 + x * .28 + 2 * math.sin(x / 6), ["k0", "g0", "g1"], seed=6, r=8, x0=0, x1=74)
    a.bush(lambda x: 94 + (240 - x) * .2 + 2 * math.sin(x / 7), ["k0", "g0", "g1"], seed=9, r=8, x0=160)
    tree(220, 114, 32, ("k0", "b"), 31, -.06, 5.0, 5)
    tree(16, 114, 30, ("k0", "b"), 25, .12, 4.4, 5)
    a.tuft(200, 116, ["k0", "g0", "g1"], 9, 18, 1.25, 2, 2.2)
    return a


# ------------------------------------------------------------------ Railway Tunnels
def railway_tunnels():
    a = Art(dict(white="fffff6", hz="eeeecd", smog="cdcdac", smog2="acb494", w3="d5d5de", w2="acb4bd", w1="838b9c", w0="626a7b",
                 k="414a5a", v1="5a837b", v2="83aca4", rail="de9c73", red="c56262", lamp="ffeea4", v0="3a5a62"))
    vx, vy, f = 146, 46, 92.0
    HW, FL, CY, RY = 1.3, .62, -.05, .78                       # half width, floor, spring line, vault height
    for y in range(H):
        for x in range(W):
            X, Y = (x + .5 - vx) / f, (y + .5 - vy) / f
            best = (99, "end")
            if Y > 0:
                best = min(best, (FL / Y, "floor"))
            if X:
                z = HW / abs(X)
                if CY <= Y * z <= FL:
                    best = min(best, (z, "wall"))
            A, B, C = X * X / HW ** 2 + Y * Y / RY ** 2, -2 * Y * CY / RY ** 2, CY * CY / RY ** 2 - 1
            z = (-B + math.sqrt(max(0, B * B - 4 * A * C))) / (2 * A)
            if Y * z <= CY:
                best = min(best, (z, "vault"))
            z, k = best
            px, py = X * z, Y * z
            left = X < 0
            if k == "floor":
                if -.34 < px < .5:                              # the flooded channel
                    n = noise(px * 7, z * 1.4, 3)
                    c = "v0" if px < -.22 else "v2" if n > .66 else "v1" if n > .3 else "v0"
                    g = abs(px - .08)                                # the far light breaks up on the water
                    if z < 3.4 and g < .24 and noise(px * 5 + 9, y / 1.5, 8) > .6 + g * .5 + (.12 if z < 1.3 else 0):
                        c = "v2" if z < 1.5 else "smog"
                    elif z < 3.4 and c == "v2":
                        c = "v1"
                    if z > 3.4:
                        c = "hz"
                else:
                    c = "w2"
                    if abs(px + .34) < .05 or abs(px - .5) < .05:
                        c = "w3"
                    elif z % .8 < .05 * z or abs(px + .85) < .012 * z:
                        c = "w1"
                    if -.46 < px < -.4 or .56 < px < .62:
                        c = "lamp" if (z * 2.2) % 1 > .4 else "w2"
            elif k == "wall":
                c = "w2" if left else "w3"
                if z % 1.0 < .03 * z:
                    c = "w1"
                if py > .48:
                    c = "w1" if left else "w2"
                if abs(py - .12) < .035:
                    c = "red"
            else:
                g = px / HW + .35 + (_h(x, y, 2) - .5) * .02        # the roof turns from shade into light
                c = "w1" if g < -.06 or (g < .06 and (x + y) % 2) else "w2"
                if z % 1.0 < .13:
                    c = "w0" if c == "w1" else "w1"
            if z > 6.5:
                c = "white"
            elif z > 4.6:
                c = "hz" if not (z > 6 and (x + y) % 2) else "white"
            elif z > 4.1 and (x + y) % 2:
                c = "hz"
            elif z > 3.2 and k != "floor":
                c = "smog"
            elif z > 2.9 and k != "floor" and (x + y) % 2:
                c = "smog"
            a.set(x, y, c)

    def P(px, py, z):
        return vx + px / z * f, vy + py / z * f
    # conduits along the left wall, lamps along the right
    for py, c, w in ((-.02, "w0", .035), (.03, "rail", .03), (.3, "w0", .02)):
        for s in (-1,):
            p0, p1 = P(s * HW * .98, py, .8), P(s * HW * .98, py, 3.4)
            q0, q1 = P(s * HW * .98, py + w, .8), P(s * HW * .98, py + w, 3.4)
            a.poly([p0, p1, q1, q0], c)
    for z in (1.15, 1.75, 2.6):
        x, y = P(HW * .99, -.12, z)
        r = 9 / z
        for xx, yy in a.ell(x, y, r * 1.9, r * 1.6):
            if (xx + yy) % 2:
                a.set(xx, yy, "hz")
        a.fill(a.ell(x, y, r * .95, r * .8), "lamp"); a.fill(a.ell(x, y, r * .55, r * .45), "white")
        a.rect(x - r, y - r * .9, 2 * r, max(1, r * .3), "w0")
    # a barred culvert in the right wall
    z0, z1 = 1.28, 1.62
    for x in range(W):
        for y in range(H):
            X, Y = (x + .5 - vx) / f, (y + .5 - vy) / f
            if X <= 0:
                continue
            z = HW / X
            py = Y * z
            u = (z - z0) / (z1 - z0)
            if -.12 < u < 1.12 and py < .62:
                top = .24 - .13 * math.sqrt(max(0, 1 - (2 * u - 1) ** 2)) if 0 <= u <= 1 else .62
                if 0 <= u <= 1 and py > top:
                    a.set(x, y, "w2" if (u * 5) % 1 < .3 else "k")
                elif py > top - .05 and 0 <= u <= 1 or (py > .2 and not 0 <= u <= 1):
                    a.set(x, y, "w0")
    # wet streaks and cracks
    for i in range(16):
        z = .95 + 2 * _h(i, 1, 3)
        s = -1 if i % 2 else 1
        x, y = P(s * HW, .15, z)
        if a.get(int(x), int(y)) in ("w2", "w3", "red"):
            a.line(x, y, x, y + 14 / z * _h(i, 2, 3) + 3, "w1")
    # smog rolling along the channel and under the roof
    bank(a, 126, 70, 22, 5, "smog", "hz", "smog", 2)
    bank(a, 168, 73, 26, 5, "smog", "hz", "smog", 5)
    bank(a, 20, 20, 44, 9, "smog2", "smog", "smog2", 3)
    bank(a, 74, 12, 24, 5, "smog2", "smog", "smog2", 7)
    motorbike(a, 46, 104)
    return a


def motorbike(a, x, y):
    """A biker's machine on the walkway, seen from the side. (x, y) = the ground between its wheels."""
    for s in (-17, 18):
        a.fill(a.ell(x + s, y - 9, 9.5, 9.5), "k"); a.fill(a.ell(x + s, y - 9, 6, 6), "w1")
        a.fill(a.ell(x + s, y - 9, 4.6, 4.6), "w0"); a.fill(a.ell(x + s, y - 9, 1.6, 1.6), "w3")
        for x2, y2 in a.ell(x + s, y - 9, 9.5, 9.5):
            if y2 < y - 16 and x2 < x + s + 2:
                a.set(x2, y2, "w0")
    a.poly([(x - 16, y - 9), (x - 4, y - 6), (x + 9, y - 6), (x + 10, y - 9), (x - 4, y - 11)], "w0")
    a.poly([(x - 8, y - 17), (x + 7, y - 17), (x + 9, y - 8), (x - 6, y - 7)], "k")
    for i in range(4):
        a.rect(x - 5, y - 16 + i * 2, 10, 1, "w2")
    a.poly([(x - 8, y - 21), (x + 2, y - 25), (x + 12, y - 23), (x + 10, y - 17), (x - 6, y - 17)], "red")
    a.poly([(x - 5, y - 21), (x + 3, y - 24), (x + 9, y - 22)], "rail")
    a.poly([(x - 26, y - 23), (x - 8, y - 20), (x - 7, y - 17), (x - 24, y - 18)], "k"); a.line(x - 25, y - 23, x - 9, y - 20, "w0")
    a.poly([(x - 28, y - 19), (x - 18, y - 21), (x - 9, y - 16), (x - 11, y - 14), (x - 19, y - 18), (x - 27, y - 15)], "red")
    a.line(x + 18, y - 9, x + 11, y - 28, "w3", 2); a.line(x + 11, y - 29, x + 5, y - 31, "k", 2)
    a.fill(a.ell(x + 15, y - 24, 3.2, 3.2), "w2"); a.fill(a.ell(x + 16, y - 24, 2, 2.2), "lamp")
    a.poly([(x + 9, y - 19), (x + 18, y - 21), (x + 28, y - 13), (x + 19, y - 18)], "red")
    a.line(x - 24, y - 5, x + 4, y - 5, "w3", 2); a.line(x - 24, y - 4, x + 4, y - 4, "w1")
    for i in range(-28, 30):
        for j in range(0, 3):
            if (abs(i) < 27 - j * 4) and a.get(x + i, y + j) in ("w2", "w1", "w3", "lamp"):
                a.set(x + i, y + j, "w0")


# ------------------------------------------------------------------ Mt. Drake
def mt_drake():
    a = Art(dict(s1="ffe6b4", s2="fff6d5", white="fffff6", m0="a48ba4", m1="c5a4b4", m2="dec5c5", m3="f6dece", c0="4a4a5a",
                 r0="735252", r1="a4736a", r2="cd9c83", r3="e6c59c", sd1="d5ac6a", sd2="eecd83", g="947b41"))
    rk = ["r0", "r1", "r2", "r3", "s1"]
    a.bands([(0, "s1"), (18, "s2"), (50, "white")])
    a.fill(a.ell(56, 18, 15, 15), "s2"); a.fill(a.ell(56, 18, 11, 11), "white")
    a.cloud([(20, 40, 24, 2), (36, 37, 14, 2)], "white")

    def peak(px, f, ridges, tones, seed, foot=96, spread=70):
        """Ridges run down from the summit: lit on the left, a ragged shadow on the right of each."""
        for x, y in a.under(f):
            d = y - f(px)
            if d < 0:
                d = 0
            rag = (noise(x / 3, y / 3, seed) - .5) * 3.4
            t = 2
            for i, (slope, wide) in enumerate(ridges):
                c = px + slope * d + (noise(y / 9, i, seed + 1) - .5) * (4 + d * .16) + (noise(y / 3.2, i, seed + 2) - .5) * 4
                w = (2 + d * wide) * (.55 + .9 * noise(y / 7, i + 20, seed + 3))
                if c <= x + rag * .4 < c + w:
                    t = 0 if x < c + w * .62 + rag else 1
                elif c - w * .5 <= x + rag * .4 < c and len(tones) > 3:
                    t = 3
            if t == 2 and x - px > d * .55 + rag:
                t = 1
            a.set(x, y, tones[t])
    peak(206, rough(lerp([(0, 78), (90, 70), (150, 62), (182, 50), (206, 38), (226, 50), (240, 52)]), 2, 6, 5),
         [(-.9, .25), (.1, .2), (.9, .2)], ["m2", "m2", "m3"], 4)
    peak(124, rough(lerp([(0, 86), (40, 74), (70, 56), (92, 37), (108, 19), (117, 8), (123, 11), (129, 4), (140, 17), (158, 34), (184, 58), (214, 74), (240, 82)]), 2.2, 4, 9),
         [(-1.15, .12), (-.62, .15), (-.18, .13), (.3, .2), (.85, .2), (1.35, .2)], ["m0", "m1", "m2", "m3"], 12)
    for cx, cy, rx in ((90, 60, 34), (170, 64, 30), (124, 68, 40)):           # heat haze round its foot
        for x, y in a.ell(cx, cy, rx, 3):
            if (x + y) % 2:
                a.set(x, y, "m3")
    # rock walls on both sides of a sandy way up
    fl = rough(lerp([(0, 10), (26, 12), (50, 20), (66, 34), (80, 56), (96, 74), (112, 86)]), 2.4, 5, 3)
    a.rocks({(x, y) for x, y in a.under(fl) if x < 112}, rk, (25, 21), 7, p=3.4, light=lambda x, y: .12 if y < 40 else 0)
    fr = rough(lerp([(160, 88), (176, 76), (194, 60), (210, 52), (240, 40)]), 2.4, 5, 8)
    a.rocks({(x, y) for x, y in a.under(fr) if x >= 160}, rk, (24, 19), 17, p=3.4)
    mouth(a, 57, 98, 18, 46, "c0", "r0", 9)
    sand = lambda x: 88 + 4 * math.sin(x / 31 + 1.2) + 1.4 * math.sin(x / 11)
    for x, y in a.under(sand):
        e = y - sand(x)
        n = noise(x / 22 + y / 9, y / 2.1, 6)
        a.set(x, y, "s2" if e < 1 else "sd1" if n > .7 else "s1" if n < .24 else "sd2")
    for x, y in a.mask([(40, 90), (74, 90), (90, 98), (60, 99)]):
        if a.get(x, y) in ("sd2", "s1", "s2"):
            a.set(x, y, "sd1")

    def stone(x, yb, w, h):
        a.poly([(x - w, yb), (x - w + 1, yb - h + 3), (x - 1, yb - h), (x + w - 2, yb - h + 2), (x + w, yb)], "m1")
        a.poly([(x - w, yb), (x - w + 1, yb - h + 3), (x - 1, yb - h), (x - 1, yb)], "m2")
        a.line(x - w + 1, yb - h + 3, x - 1, yb - h, "white"); a.line(x + w, yb, x + w - 2, yb - h + 2, "m0", 2)
        for i in range(3):
            yy = yb - h * .72 + i * h * .2
            a.rect(x - w * .5, yy, w * 1.0, 2, "m0"); a.rect(x - w * .5, yy + 2, w * 1.0, 1, "m3")
        for i in range(int(w * 2.4)):
            a.line(x + i, yb + 1 - i * .12, x + i, yb + 2, "sd1")
    stone(30, 98, 6, 34); stone(86, 100, 6, 31)
    for cx, cy, rx, ry, s in ((104, 92, 11, 7, 3), (172, 90, 14, 10, 4), (199, 92, 12, 8, 5), (232, 92, 18, 15, 6), (8, 102, 15, 11, 8)):
        boulder(a, cx, cy, rx, ry, rk, s)
    dry = ["g", "sd1", "sd2"]
    for x, y, n, l, s in ((130, 97, 8, 8, 1), (150, 92, 7, 6, 2), (112, 108, 9, 11, 3), (184, 107, 9, 12, 5), (54, 110, 8, 9, 4)):
        a.tuft(x, y, dry, n, l, 1.25, s, 1.3)
    a.tuft(216, 116, dry, 11, 24, 1.25, 7, 2.2)
    return a


# ------------------------------------------------------------------ Frigo Cave
def frigo_cave():
    a = Art(dict(s1="bdc5e6", s2="d5def6", white="ffffff", sn="e6eeff", far="c5cdee", i0="41528b", i1="6a83bd", i2="94b4de",
                 i3="bddef6", c0="31396a", sea="6294c5", tr="736a83", tr2="a494a4", mint="d5f6ff", r="8b9ccd"))
    rk = ["i0", "i1", "r", "i2", "i3"]
    a.bands([(0, "s1"), (26, "s2"), (48, "sn")])
    for pts, c, d in (([(0, 66), (10, 48), (24, 40), (34, 50), (46, 44), (62, 60), (74, 66)], "far", "sn"),
                      ([(58, 66), (72, 54), (84, 47), (92, 55), (108, 60), (120, 66)], "far", "white")):
        f = rough(lerp(pts), 1.4, 5, len(pts))
        for x, y in a.under(f, 67):
            if pts[0][0] <= x <= pts[-1][0]:
                a.set(x, y, d if noise(x / 5 + y / 7, y / 9, 3) > .52 else c)
    for x in range(W):                                       # sea, then pack ice
        for y in range(66, H):
            n = noise(x / 14, y / 1.8, 5)
            a.set(x, y, "i2" if n > .64 else "sea" if y > 67 else "i1")
    floes = [(14, 72, 22, 2.4), (58, 71, 18, 1.8), (96, 74, 24, 2.8), (36, 79, 28, 4), (92, 85, 30, 5), (14, 90, 26, 5)]
    for cx, cy, rx, ry in floes:
        pts = [(cx + rx * math.cos(t / 9 * 2 * math.pi) * (.78 + .3 * _h(t, int(cx), 2)),
                cy + ry * math.sin(t / 9 * 2 * math.pi) * (.85 + .25 * _h(t, int(cy), 3))) for t in range(9)]
        a.poly([(x, y + 1 + ry * .5) for x, y in pts], "i2"); a.poly(pts, "white")
        a.poly([(x * .8 + cx * .2 + 3, y * .6 + cy * .4 + ry * .3) for x, y in pts], "sn")
    # the cliff
    top = rough(lerp([(96, 92), (106, 70), (116, 48), (130, 30), (146, 18), (166, 8), (196, 4), (240, -2)]), 2.4, 5, 6)
    m = {(x, y) for x, y in a.under(top) if x >= 98}
    a.rocks(m, rk, (21, 27), 9, p=3.4, light=lambda x, y: .06, merge=.5)
    for x in range(98, W):                                   # snow cap, dripping down the faces
        t = top(x)
        d = 5 + 11 * noise(x / 8, 1, 4) + 3 * noise(x / 2, 1, 8)
        for y in range(int(t) - 2, int(t + d)):
            a.set(x, y, "white" if y < t + d * .55 else "sn" if y < t + d - 2 else "i3")
    for cx, cy, w in ((124, 60, 9), (206, 38, 14), (226, 62, 11), (143, 46, 8), (117, 84, 9), (222, 30, 8)):     # snow caught on ledges
        for x in range(cx - w, cx + w):
            u = 1 - ((x - cx) / w) ** 2
            h0 = cy + (x - cx) * .22 - 3 * u * noise(x / 3, 2, cx)
            for y in range(int(h0), int(cy + (x - cx) * .22 + 1 + 5 * u * noise(x / 2.2, 3, cx))):
                a.set(x, y, "white" if y < h0 + 2 else "i3")
    cav = a.cave([(150, 100), (151, 76), (156, 62), (165, 53), (177, 50), (190, 55), (198, 66), (201, 80), (202, 100)], "c0", "i0")
    for x, y in cav:                                         # blue light deep inside
        if ((x - 180) / 15) ** 2 + ((y - 94) / 20) ** 2 < 1 and noise(x / 4, y / 5, 3) > .46:
            a.set(x, y, "i0")
    for x in range(148, 205):                                # snow brow over the mouth
        u = 1 - ((x - 176) / 29) ** 2
        yy = 68 - 20 * max(0, u) ** .55
        for y in range(int(yy - 3 - 2 * noise(x / 4, 1, 2)), int(yy + 2)):
            a.set(x, y, "white" if y < yy - 1 else "sn")
    for i, x in enumerate(range(154, 200, 4)):               # icicles
        u = 1 - ((x - 176) / 27) ** 2
        y0, ln = 68 - 20 * max(0, u) ** .55, 4 + 11 * _h(i, 1, 14)
        for j in range(int(ln)):
            w = 3 * (1 - j / ln)
            for k in range(int(w) + 1):
                a.set(x + k, y0 + j + 1, "mint" if k == 0 else "i2" if k >= int(w) and w > 1 else "i3")
    snow = rough(lerp([(60, 112), (84, 100), (112, 92), (150, 91), (204, 90), (240, 84)]), 1, 12, 7)
    for x in range(60, W):
        for y in range(int(snow(x)), H):
            n = noise(x / 18 + y / 8, y / 3, 9)
            a.set(x, y, "white" if y < snow(x) + 2 or n > .5 else "sn" if n > .27 else "s2")
    for x, y in a.mask([(152, 92), (202, 91), (190, 98), (150, 99)]):
        a.set(x, y, "i3" if (x + y) % 2 or y < 95 else "sn")
    for i in range(7):                                       # footprints coming out
        a.rect(166 - i * 5 + (i % 2) * 5, 97 + i * 2, 3, 1, "i2")

    def pine(x, yb, h, w):
        a.rect(x - 1, yb - 5, 3, 6, "tr")
        n = int(h / 7)
        for k in range(n):
            t = (k + 1) / n
            y1, ww = yb - 4 - (n - 1 - k) * (h - 6) / n, w * (.3 + .7 * t)
            hh = h / n * 1.5
            for j in range(int(hh)):
                v = j / hh
                for i in range(int(-ww * v), int(ww * v) + 1):
                    edge = j > hh - 2.5 - 2 * _h((x + i) // 2, k, 4)
                    c = "tr" if edge or i > ww * v * .55 else "tr2" if i > ww * v * .1 and v > .4 else "white"
                    a.set(x + i, y1 - hh + j + (abs(i) / 4), c)
    pine(226, 106, 46, 15); pine(207, 100, 26, 9); pine(98, 103, 24, 8)
    boulder(a, 132, 100, 12, 7, rk, 4)
    a.fill({(x, y) for x, y in a.ell(130, 96, 11, 4)}, "white")
    for x in range(0, 60):                                   # near drift
        for y in range(int(98 + x * .22 + 2 * math.sin(x / 8)), H):
            a.set(x, y, "white" if y < 101 + x * .22 + 2 * math.sin(x / 8) else "sn" if noise(x / 9, y / 3, 2) > .3 else "s2")
    pine(16, 110, 40, 13)
    for i in range(70):                                      # falling snow
        x, y = int(_h(i, 1, 77) * W), int(_h(i, 2, 77) * 96)
        a.set(x, y, "white")
        if i % 3 == 0:
            a.set(x + 1, y, "white"); a.set(x, y + 1, "white"); a.set(x + 1, y + 1, "white")
    return a


# ------------------------------------------------------------------ Tiksi Temple
def tiksi_temple():
    a = Art(dict(s0="94a4de", s1="b4c5f6", s2="d5e6ff", white="ffffff", cl="e6e6f6", cs="cdcde6", sun="fff6cd",
                 p0="626283", p1="8b8bac", p2="b4b4cd", p3="d5d5e6", p4="f6f6ff", far="acacd5", blue="6a7bbd"))
    a.bands([(0, "s0"), (12, "s1"), (30, "s2")])
    for x, y in a.ell(120, 32, 19, 19):
        if (x + y) % 2:
            a.set(x, y, "cl")
    a.fill(a.ell(120, 32, 15.5, 15.5), "sun"); a.fill(a.ell(120, 32, 12.4, 12.4), "white")
    a.cloud([(60, 22, 26, 2), (80, 19, 14, 2)], "cl"); a.cloud([(176, 26, 24, 2), (160, 23, 12, 2)], "cl")
    for px, py, w in ((36, 42, 26), (62, 48, 18), (200, 40, 30), (176, 49, 15)):     # peaks through the cloud
        for x in range(px - w, px + w):
            h = py + abs(x - px) * .72 + 2 * noise(x / 3, 1, px)
            for y in range(int(h), 64):
                a.set(x, y, "cs" if (x - px) < (noise(x / 4, y / 5, 2) - .4) * 9 else "far")
    a.fill({(x, y) for x in range(W) for y in range(62, H)}, "cl")
    for row, (y, r, n) in enumerate(((61, 7, 15), (68, 10, 11), (77, 14, 9))):         # the cloud sea, nearer banks larger
        for i in range(n):
            cx = (i + .5 + .5 * (_h(i, row, 5) - .5)) * W / n
            rr = r * (.75 + .6 * _h(i, row, 6))
            for x, yy in a.ell(cx, y + rr * .35, rr * 1.35, rr * .8):
                u = (yy - y) / rr + (x - cx) / rr * .25
                a.set(x, yy, "white" if u < .02 else "cl" if u < .5 or (u < .66 and (x + yy) % 2) else "cs")
    # the floor, in perspective
    vx, vy, f = 120, 50, 100.0
    cells = {}
    for y in range(72, H):
        for x in range(W):
            Y = (y + .5 - vy) / f
            z = .62 / Y
            px = (x + .5 - vx) / f * z
            row = int(z / .26)
            edge = 1.62 + .12 * (_h(row, 1 if px > 0 else 2, 3) - .5) * 2
            if abs(px) > edge or z > 2.55 + .2 * _h(int(px * 5 + 40), 5, 1):
                continue
            u = px / .42 + (row % 2) * .5
            joint = (z / .26) % 1 < .10 * z / 1.0 or u % 1 < .03 * z / .6
            b = _h(int(math.floor(u)), row, 9)
            c = "p3" if b > .3 else "p2" if b > .1 else "p4"
            if joint:
                c = "p2" if c != "p2" else "p1"
            q, w = px, z - 1.46                                   # the seal: five rings round a sixth
            for k in range(6):
                an = k * 2 * math.pi / 5 + math.pi
                cx, cz, R = (0, 0, .11) if k == 5 else (.36 * math.sin(an), -.36 * math.cos(an), .125)
                d = math.hypot(q - cx, w - cz)
                if abs(d - R) < .028:
                    c = "blue"
                elif d < R - .02:
                    c = "p4"
            if abs(math.hypot(q, w) - .36) < .016 and c not in ("blue", "p4"):
                c = "p1"
            if math.hypot(q, w) < .58 and math.hypot(q, w) > .545:
                c = "p1"
            a.set(x, y, c)
            cells[x, y] = 1
    for x in range(W):                                           # broken lip at the far edge
        ys = [y for y in range(72, 90) if (x, y) in cells]
        if ys:
            a.set(x, ys[0], "p4")
            if (x, ys[0] - 1) not in cells:
                a.set(x, ys[0] + 1, "p4")

    def pillar(x, yb, w, h, broken=0, seed=1):
        yt = yb - h
        for i in range(-w, w + 1):
            u = (i + w) / (2 * w)
            c = ["p2", "p4", "p4", "p3", "p2", "p3", "p2", "p1", "p1", "p0"][min(9, int(u * 10))]
            if w > 5 and int((i + w) / max(2, w / 4)) % 2 and u < .8:
                c = {"p4": "p3", "p3": "p2", "p2": "p1"}.get(c, c)
            t0 = yt + (broken * (noise(i / 2.2, 1, seed) * 1.6 - .2) if broken else 0)
            for y in range(int(t0), int(yb - 1.6 * (1 - ((i / w) ** 2)) * 0 + 1.8 * math.sqrt(max(0, 1 - (i / w) ** 2)))):
                a.set(x + i, y, c)
            if broken:
                a.set(x + i, int(t0), "p4"); a.set(x + i, int(t0) + 1, "p4" if u < .6 else "p3")

        def ring(y, ww, hh):
            for j in range(hh):
                for i in range(-ww, ww + 1):
                    u = (i + ww) / (2 * ww)
                    c = "p4" if j == 0 or u < .3 else "p3" if u < .55 else "p2" if u < .75 else "p1" if u < .92 else "p0"
                    a.set(x + i, y + j + (1.6 * math.sqrt(max(0, 1 - (i / ww) ** 2)) if w > 4 else 0), c)
        k = max(1, w // 4)
        ring(yb - 2 * k, w + 2 * k, 2 * k + 1); ring(yb - 4 * k, w + k, 2 * k)
        if not broken:
            ring(yt, w + 2 * k, 2 * k + 1); ring(yt + 2 * k, w + k, k + 1)
        for i in range(int(h / 14)):                              # cracks and chips
            cy = yt + 8 + _h(i, 3, seed) * (h - 16)
            cx = x - w * .5 + _h(i, 4, seed) * w
            a.line(cx, cy, cx + 2, cy + 3, "p1"); a.line(cx + 2, cy + 3, cx + 1, cy + 6, "p1")
    for px, yb, w, h, br in ((76, 78, 3, 34, 0), (164, 78, 3, 18, 5), (57, 84, 5, 50, 0), (183, 84, 5, 54, 0)):
        pillar(px, yb, w, h, br, px)
    pillar(24, 99, 9, 120, 0, 4)
    pillar(217, 99, 9, 48, 10, 6)
    # a fallen drum
    for x in range(176, 204):
        for y in range(94, 107):
            v = (y - 94) / 13
            a.set(x, y + (x - 176) * .12, "p4" if v < .2 else "p3" if v < .45 else "p2" if v < .65 else "p1" if v < .9 else "p0")
    a.fill(a.ell(176, 100, 4, 6.4), "p2"); a.fill(a.ell(176, 100, 2.6, 4.6), "p3")
    for cx, cy, rx, ry in ((-2, 108, 30, 8), (24, 113, 24, 6), (242, 110, 28, 7), (214, 115, 22, 5)):      # cloud spilling over the edge
        a.fill(a.ell(cx, cy, rx, ry), "cs"); a.fill(a.ell(cx - 1, cy - 1, rx - 1, ry - 1), "cl"); a.fill(a.ell(cx - 2, cy - 2, rx - 3, ry - 2), "white")
    return a
