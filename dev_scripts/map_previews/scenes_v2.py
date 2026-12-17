"""V2 of the map preview mockups: the same eight places after a perspective, shading and colour pass."""
import math
import random

from kit import Art, H, W, _h, noise
from persp import Cam, blades, crag, darker
import rock3d as R3
from scenes import bank, clump, lerp, rough

SOFT = False                                                      # scenes_v3 sets this: the cave colour is for cave mouths only


# ------------------------------------------------------------------ shared
def cumulus(a, cx, base, w, h, tones, seed=1):
    """A heaped cloud with a flat foot. tones = shade, body, lit."""
    rnd = random.Random(seed)
    puffs = []
    for i in range(int(w / 2.2)):
        t = rnd.uniform(-1, 1)
        top = h * (1 - abs(t) ** 1.6) * rnd.uniform(.45, 1)
        r = max(2, h * .34 * (1.15 - abs(t) * .6) * rnd.uniform(.7, 1.2))
        puffs.append((cx + t * w, base - max(r * .5, top - r), r))
    puffs.sort(key=lambda p: p[1])
    for k, tone in enumerate(tones):
        o = k * .17
        for x0, y0, r in puffs:
            for x, y in a.ell(x0 - r * o, y0 - r * o * 1.2, r * (1.15 - .2 * k), r * (1 - .2 * k)):
                if y <= base:
                    a.set(x, y, tone)


def mountain(a, hf, tones, horizon, f=200.0, cam=1.0, z0=6.0, z1=30.0, vx=120, y1=H, light=(-.72, .42), step=.03, keep=None):
    """A height field seen in perspective: real ridges, lit from the left. hf(x, z) -> height."""
    n, done = len(tones), set()
    for x in range(W):
        low = y1
        z = z0
        sx = (x + .5 - vx) / f
        while z < z1 and low > 0:
            wx = sx * z
            h = hf(wx, z)
            y = horizon - (h - cam) / z * f
            if y < low:
                e = z / f * 1.2
                gx, gz = (hf(wx + e, z) - hf(wx - e, z)) / (2 * e), (hf(wx, z + e) - hf(wx, z - e)) / (2 * e)
                v = (-gx * light[0] * -1 * -1 + gz * light[1] * 1 + .55) / math.sqrt(1 + gx * gx + gz * gz)
                v = v * .8 + .18
                for yy in range(max(0, int(math.ceil(y))), int(math.ceil(low))):
                    k = v * n
                    t = int(k)
                    if k - t > .9 and (x + yy) % 2:
                        t += 1
                    if yy < H and (keep is None or keep(x, yy)):
                        a.set(x, yy, tones[max(0, min(n - 1, t))])
                        done.add((x, yy))
                low = min(low, y)
            z += step * z / 8
    R3.tidy(a, done, 3)


def ridged(x, z, s, seed):
    v, amp, tot = 0, 1.0, 0
    for o in range(4):
        q = 1 - abs(noise(x * s + 31.7 * o, z * s + 11.3 * o, seed + o) * 2 - 1)
        v += amp * q * q
        tot += amp
        amp *= .5
        s *= 2.07
    return v / tot


def hip(c, cx, cz, w0, d0, y0, w1, d1, y1, front, side):
    """A hipped roof from its eaves (w0 x d0 at y0) in to (w1 x d1 at y1)."""
    ix, iz, dy = (w0 - w1) / 2, (d0 - d1) / 2, y1 - y0

    def trap(width, inset, length, paint):
        def p(s, t, px):
            k = inset * t / length
            if s < k or s > width - k:
                return None
            return paint(s, t, px, min(s - k, width - k - s), t / length)
        return p
    lf, ls = math.hypot(dy, iz), math.hypot(dy, ix)
    c.quad((cx - w0 / 2, y0, cz - d0 / 2), (w0, 0, 0), (0, dy, iz), trap(w0, ix, lf, front))
    c.quad((cx + w0 / 2, y0, cz - d0 / 2), (0, 0, d0), (-ix, dy, 0), trap(d0, iz, ls, side))
    c.quad((cx - w0 / 2, y0, cz + d0 / 2), (0, 0, -d0), (ix, dy, 0), trap(d0, iz, ls, side))


# ------------------------------------------------------------------ Kantu Falls
def kantu_falls():
    a = Art(dict(sky="cde6ff", haze="e6f6ff", white="ffffff", w0="4a73b4", w1="6a9cde", w2="9ccdf6",
                 r0="5a4a5a", r1="836a6a", r2="b4907b", r3="d5b494", r4="eedebd", g0="316a5a", g1="62a462", g2="a4d573", red="d55a52"))
    rk, far, gr = ["r0", "r0", "r1", "r2", "r3", "r4"], ["r1", "r1", "r2", "r3", "r3", "r4"], ["g0", "g1", "g2"]
    a.bands([(0, "sky"), (30, "haze")])
    cumulus(a, 46, 34, 44, 20, ["sky", "haze", "white"], 4)
    cumulus(a, 100, 22, 22, 9, ["haze", "haze", "white"], 8)
    def far_peaks(x, z):
        out = 0
        for cx, cz, R_, hh, ar, sd in ((-7.5, 16, 4.6, 5.6, 5, 3), (-3.2, 18, 4.4, 4.6, 4, 5), (-12, 19, 5, 5.4, 4, 8)):
            d = math.hypot(x - cx, z - cz)
            an = math.atan2(z - cz, x - cx) + .9 * (noise(d * .9, sd, sd) - .5)
            rr = R_ * (.68 + .55 * (1 - abs(((an * ar / (2 * math.pi) + sd * .13) % 1) * 2 - 1)))
            if d < rr:
                out = max(out, hh * (1 - d / rr) ** .8)
        return out
    mountain(a, far_peaks, ["w2", "w2", "sky", "haze"], 78, 100, .3, 6, 24, 120, 92, step=.03, keep=lambda x, y: y < 90)
    # three terraces in plan: a bay behind the falls, the left end curving back out of sight, the right arm
    # sweeping forward towards us
    c = Cam(a, (0, 5.4, 0), 0, 150, 120, 56)

    def line(z0, left, bay):
        def zf(x):
            z = z0 + 1.6 * math.sin(x / 2.3 + z0) + 1.5 * (noise(x / 1.6, z0, 4) - .5)
            if x < left:
                z += ((left - x) / 1.5) ** 2
            z += bay * math.exp(-((x - 2.2) / 3.4) ** 2)
            if x > 6:
                z -= min(13, ((x - 6) / 2.6) ** 1.5 * 1.7)
            return z
        return zf
    z1, z2, z3 = line(24.5, -9.5, 1.6), line(29.5, -6.5, 2.2), line(36, -3.6, 2.5)
    t1, t2, t3 = (lambda x, z: 3.9 + .5 * math.sin(x / 2.1) + .05 * x), (lambda x, z: 9 + .7 * math.sin(x / 2.6 + 1) + .07 * x), (lambda x, z: 16.4 + .9 * math.sin(x / 2.2) + .1 * x)
    grassy = lambda x, y, z, lit: ("g2" if noise(x * 1.5, z * .9, 5) > .45 else "g1") if lit else "g0"
    R3.render(c, R3.union(R3.wall(z1, t1), R3.wall(z2, t2), R3.wall(z3, t3), R3.ball(6.6, .2, 24, 1.7, 1.3, 1.5), R3.ball(8.6, .1, 22.2, 1.6, 1.2, 1.3), R3.ball(-5.2, 0, 25.4, 1.3, .9, 1.1)),
              rk, (3.5, 2.7, 3.5), 6, (-.62, .62, -.48), .45, grassy, .55, .30, far=58, near=6, rows=(0, 96),
              haze=lambda col, t, x, y: {"r0": "r1", "r1": "r1" if (x + y) % 2 else "r2"}.get(col, col) if t > 37 else col)
    for zf, tp, n, r0, sd in ((z3, t3, 15, 120, 1), (z2, t2, 18, 125, 2), (z1, t1, 20, 130, 3)):      # shrubs along each brow, smaller as they recede
        for k in range(n):
            x = -11 + 24 * k / n + 1.2 * _h(k, sd, 4)
            if abs(x - 2.3) < 2.3 or _h(k, sd, 9) < .3:
                continue
            z = zf(x) - .1
            X, Y, Z = c.to((x, tp(x, z) - .1, z))
            if 0 <= X < W and 0 <= Y < H and Z < c.z[int(Y)][int(X)] + 2.5:
                clump(a, X, Y, r0 / Z * (.7 + .7 * _h(k, sd, 6)), gr, k + sd)

    def lip(zf, tp, x):
        z = zf(x)
        return c.to((x, tp(x, z), z - .3))
    def fall(x0, x1, y0, y1, flare, seed, curve=2.5, spray=1.0):
        """Water rolls over a curved lip, splits into ropes and bursts at the foot."""
        for y in range(y0 - 1, y1 + 1):
            t = max(0, (y - y0) / max(1, y1 - y0))
            l, r = x0 - flare * t ** 1.5 + 2 * (noise(y / 6, 1, seed) - .5), x1 + flare * t ** 1.5 + 2 * (noise(y / 6, 9, seed) - .5)
            for x in range(int(l), int(r) + 1):
                u = (x - l) / max(1, r - l)
                if y < y0 + curve * (2 * u - 1) ** 2:
                    continue
                rope = noise(u * (x1 - x0) / 2.6 + noise(y / 14, 2, seed), y / 34 + seed, seed)
                n = rope * .75 + noise(x / 1.4, y / 8, seed + 4) * .25
                body = 1 - abs(2 * u - .75) * .45
                c = "white" if n * body > .47 else "haze" if n * body > .39 else "w2" if n * body > .25 else "w1"
                if y < y0 + curve + 2:
                    c = "white" if u < .7 else "haze"
                elif y < y0 + curve + 5 and c == "haze":
                    c = "w2"
                if u > .93 and t > .1:
                    c = "w0" if n < .5 else "w1"
                a.set(x, y, c)
        rnd = random.Random(seed)
        w = x1 - x0 + 2 * flare
        for tone, o, k in (("w2", 1.6, 1.25), ("haze", .8, 1.1), ("white", 0, 1)):
            rnd.seed(seed)
            for i in range(int(w / 2.2)):
                px = x0 - flare - 3 + rnd.random() * (w + 6)
                mid = 1 - abs((px - (x0 + x1) / 2) / (w / 2 + 4)) ** 2
                rr = rnd.uniform(1.4, 3.6) * spray * (.6 + .6 * max(0, mid))
                a.fill(a.ell(px + o * .5, y1 - rnd.uniform(0, 3.4) * spray * max(.2, mid) + o, rr * k, rr * .8 * k), tone)

    xa, ya, _ = lip(z3, t3, 2.1); xb, yb, _ = lip(z2, t2, 2.4); xc, yc, _ = lip(z1, t1, 2.2)
    xs, ys, _ = lip(z3, t3, 10.2); _, ye, _ = lip(z2, t2, 9.0)
    fall(int(xs) - 3, int(xs) + 3, int(ys), int(ye) + 1, 1, 14, 1, .6)
    fall(int(xa) - 8, int(xa) + 8, int(ya), int(yb) + 1, 1, 2, 2, .9)
    fall(int(xb) - 13, int(xb) + 14, int(yb) + 1, int(yc) + 1, 2, 5, 3, 1.1)
    # the pool in perspective: short broken ripples near the falls, long ones near us
    for x, y in {(x, y) for y in range(72, H) for x in range(W) if c.z[y][x] > 1e8}:
        k = (y - 84) / 28
        n = noise(x / (7 + 26 * k), y / (.9 + 1.6 * k), 31)
        q = "w1" if n < .62 else "w2"
        if n < .3:
            q = "w0"
        d = math.hypot((x - 130) / 62, (y - 88) / 13)
        if d < 1 and noise(x / 6, y / 1.3, 7) > .28 + d * .42:
            q = "white" if d < .62 else "haze" if d < .8 else "w2"
        a.set(x, y, q)
    fall(int(xc) - 22, int(xc) + 22, int(yc) + 2, 89, 4, 8, 4, 1.5)
    # islet and temple, turned three-quarters to us
    for x in range(2, 92):
        u = abs(x - 46) / 45
        top, foot = 92 + 6 * u ** 3, 105 + 2 * noise(x / 6, 2, 3) - 8 * u ** 4
        for y in range(int(top), int(foot) + 1):
            e, v = y - top, (y - top) / max(1, foot - top)
            a.set(x, y, "g2" if e < 2 or (v < .5 and noise(x / 6, y / 1.6, 4) > .62) else "g1" if v < .56 + .12 * _h(x // 2, 0, 1) else
                  "r3" if noise(x / 5, y / 2, 8) > .62 else "r2" if v < .8 else "r0")
        a.set(x, int(foot) + 1, "w0")
        if _h(x // 4, 5, 5) > .35:
            a.set(x, int(foot) + 1 + x % 2, "white")
    c = Cam(a, (7.2, 3.1, -13.5), -.46, 150, 45, 68)
    stone = lambda lit, dk: (lambda s, t, px: "white" if t > .42 else dk if t < .06 else dk if (s + (int(t / .2) % 2) * .4) % .8 < px else lit)
    c.box(-2.9, 0, -2.4, 2.9, .5, 2.4, stone("haze", "w2"), None, stone("w2", "w0"), lambda s, t, px: "haze")
    for i in range(3):
        c.box(-.8, 0, -2.4 - .28 * (3 - i), .8, .16 * (i + 1), -2.4, lambda s, t, px: "w1", None, lambda s, t, px: "w0", lambda s, t, px: "white")

    def hall(s, t, px):
        if 1.35 < s < 2.65:
            return "r0" if abs(s - 2) < .05 else "r4" if .5 < t < .62 and abs(abs(s - 2) - .3) < .14 else "red"
        if t > 1.2:
            return "r3"
        for k in (.7, 3.3):
            if math.hypot(s - k, t - .75) < .26:
                return "w2" if math.hypot(s - k, t - .75) < .13 else "r0"
        return "r1"
    c.box(-2, .5, -1.4, 2, 2.05, 1.5, hall, None, lambda s, t, px: "r0" if t < 1.2 else "r1")
    for x in (-2.35, -1.05, 1.05, 2.35):
        c.cyl(x, -2.05, .13, .5, 2.05, lambda s, y, px: "white" if s < .3 else "w2")
    c.cyl(2.35, .1, .13, .5, 2.05, lambda s, y, px: "w2"); c.cyl(2.35, 1.9, .13, .5, 2.05, lambda s, y, px: "w2")
    for x in (-1.75, 1.72):
        c.sphere((x, 1.5, -2.15), .25, ["red", "red", "red", "r4"])

    def tiles(lit, mid, dk, n=.46):
        def p(s, t, px, edge, v):
            if edge < px * 1.2 or t < px * .9:
                return "white"
            k = (s % n) / n
            return dk if k < .3 or t < px * 2 else lit if k > .72 else mid
        return p
    fr, sd = tiles("w2", "w1", "w0"), tiles("w1", "w1", "w0", .5)
    hip(c, 0, 0, 5.9, 4.9, 1.95, 3.3, 2.5, 2.85, fr, sd)
    c.box(-1.6, 2.8, -1.2, 1.6, 3.15, 1.2, lambda s, t, px: "r0" if .1 < (s % .55) < .42 else "white", None, lambda s, t, px: "r0" if .1 < (s % .55) < .42 else "w2")
    hip(c, 0, 0, 4.2, 3.3, 3.1, 2.3, .5, 4.25, fr, sd)
    for w, d, y, w1, d1, y1 in ((5.9, 4.9, 1.95, 3.3, 2.5, 2.85), (4.2, 3.3, 3.1, 2.3, .5, 4.25)):
        for sx in (-1, 1):                                        # upswept corners
            for sz in (-1, 1):
                if (sx, sz) != (-1, 1):
                    c.path([(sx * (w / 2 + .24), y + .3, sz * (d / 2 + .16)), (sx * (w / 2 + .12), y + .1, sz * (d / 2 + .1)), (sx * w / 2 * .93, y + .08, sz * d / 2 * .93)], "white")
    c.path([(-1.5, 4.75, 0), (-1.15, 4.36, 0), (0, 4.28, 0), (1.15, 4.36, 0), (1.5, 4.75, 0)], "white", 2)
    c.path([(-1.1, 4.18, -.2), (1.1, 4.18, -.2)], "w0")
    # near bank, with a leafy branch hanging into the picture
    blades(a, 182, 244, lambda x: 113 - max(0, x - 206) * .42, 27, lambda x: -.5 + (x - 182) / 110, gr, 4, 46)
    blades(a, -4, 22, 114, 15, -.1, gr, 9, 16)
    return a


# ------------------------------------------------------------------ Mt. Batok
def mt_batok():
    a = Art(dict(sky="cde6ff", haze="e6f6ff", white="ffffff", c0="394152", r0="5a5a6a", r1="837b83", r2="aca49c", r3="cdc5b4", r4="eee6d5",
                 g0="316a52", g1="62ac6a", g2="acd583", w0="528b9c", w1="83c5cd", rust="b47b5a"))
    rk, gr = ["r0", "r0", "r1", "r2", "r3", "r4"], ["g0", "g1", "g2"]
    a.bands([(0, "sky"), (34, "haze")])
    cumulus(a, 92, 44, 40, 24, ["sky", "haze", "white"], 5)
    cumulus(a, 20, 20, 24, 9, ["haze", "haze", "white"], 2)
    mountain(a, lambda x, z: 1.6 * ridged(x, z, .33, 8) + .4 * noise(x * 3, z * 3, 2), ["w1", "sky", "haze"], 76, 60, .9, 7, 12, y1=86)
    water = 82

    c = Cam(a, (0, 3.4, 0), 0, 150, 120, 60)
    hill = lambda x: 21 + (((1.0 - x) / 1.6) ** 2 if x < 1.0 else 0) + 1.2 * math.sin(x / 1.9) - max(0, x - 9) * .9
    brow = lambda x, z: 10.2 + 1.6 * noise(x / 2.4, z / 3, 7) + min(4.5, max(0, x - 1) * .55) - max(0, 4 - x) * .6
    mass = R3.union(R3.wall(hill, brow), R3.ball(1.2, .5, 21.4, 2.5, 2.6, 2.2), R3.ball(4.0, 1.4, 20.8, 1.7, 2.2, 1.5), R3.ball(13.2, 1.2, 15.5, 2.8, 3.4, 2.4),
                    R3.ball(7.6, 6.9, 20.2, 4.2, 1.5, 1.8))
    adit = R3.tunnel(7.4, 18.5, 2.35, 4.6, -.10, 12)
    spires = R3.union(R3.spire(-17.6, 30, 3.5, 14.5, .05, 1.2), R3.spire(-13.2, 34, 3.3, 10.6, .0, 1.15), R3.spire(-8.0, 38, 3.4, 8.2, -.05, 1.1), R3.spire(-22.5, 35, 3.6, 8.5, 0, 1.1))
    leafy = lambda x, y, z, lit: None if noise(x * .8, z * .8, 3) < .42 else ("g2" if noise(x * 2, z * 2, 5) > .5 else "g1") if lit else "g0"
    R3.render(c, R3.union(R3.cut(mass, adit), spires), rk, (3.5, 2.9, 3.5), 11, (-.60, .56, -.58), .42, leafy, .74, .32, far=48, ambient=.05, near=6, rows=(0, 100),
              dark=lambda x, y, z: None if adit(x, y, z) > .5 or z < hill(x) + .7 else "c0" if z > hill(x) + 1.5 + .9 * noise(x * 2, y * 2, 3) else "r0")
    for y in range(40, 104):                                      # the far end of the adit
        for x in range(120, 214):
            if c.z[y][x] < 1e8 and a.get(x, y) in ("g0", "g1", "g2") and y > 62 and x < 206:
                a.set(x, y, "r3")
    wood = lambda s, t, px: "rust" if s > px else "r4"
    c.box(5.0, 0, 18.6, 5.4, 4.1, 19.0, wood, None, lambda s, t, px: "r0"); c.box(9.3, 0, 18.6, 9.7, 4.1, 19.0, wood, None, None)
    c.box(4.6, 4.1, 18.4, 10.1, 4.6, 19.0, lambda s, t, px: "r4" if t > .45 - px * 1.2 else "rust" if t > .12 else "r0")
    # still green water, the spires hanging upside down in it
    ref = {"r0": "w0", "r1": "w0", "r2": "w0", "r3": "w1", "r4": "w1", "g0": "w0", "g1": "w0", "g2": "w1", "w1": "w1", "sky": "w1"}
    snap = [row[:] for row in a.b]
    for y in range(67, H):
        for x in range(W):
            if c.z[y][x] < 1e8:
                continue
            e = max(0, y - 76)
            sx = x + int((.4 + e * .12) * math.sin(y * 1.9 + x / 15))
            s = snap[max(0, int(76 - e * 1.9 - 1))][max(0, min(W - 1, sx))]
            k = ref.get(s, "haze" if e < 18 else "sky")
            n = noise(x / (6 + e * .7), y / 1.15, 9)
            if n > .74:
                k = "white" if k != "w0" else "w1"
            a.set(x, y, k)
    # quarry floor, rising to the mouth, with the old rails running out of it
    shore = lambda z: .2 - (21 - z) * .16 + 1.1 * (noise(z / 1.3, 2, 6) - .5)

    def quarry(x, z, px):
        if x < shore(min(z, 21)) or z > 30:
            return None
        if x < shore(z) + .25:
            return "r1"
        n = noise(x / 1.3, z / 1.3, 4) * .7 + noise(x * 1.6, z * 1.4, 8) * .3
        if 9.3 < x - (z - 18) * .5 < 12 and z > 14:
            return "r1"
        return "r4" if n > .62 else "r3" if n > .36 else "r2"
    c.ground(0, quarry, 32)
    way = lambda z: 7.4 - (18.5 - z) * .28 - max(0, 13 - z) ** 2 * .012
    for i in range(30):                                           # sleepers and rails, out of the dark and down to us
        z = 24.5 - i * .62
        if z > 6.6:
            c.quad((way(z) - 1.25, .06, z), (2.5, 0, 0), (0, 0, .3), lambda s, t, px: "rust", -.06)
            c.quad((way(z) - 1.25, 0, z), (2.5, 0, 0), (0, .06, 0), lambda s, t, px: "r0", -.05)
    for off in (-.75, .75):
        pts = [(way(z / 4) + off, .18, z / 4) for z in range(26, 94)]
        c.path(pts, "r0", 2); c.path([(x, .24, z - .02) for x, _, z in pts], "r4")
    R3.render(c, R3.union(R3.ball(.0, .1, 12.6, 1.1, .8, .9), R3.ball(8.6, .3, 12.6, 1.1, .9, 1.0), R3.ball(9.6, .2, 11.2, .6, .5, .5), R3.ball(-1.4, 0, 14.5, .8, .6, .8)),
              rk, (3.6, 3.0, 3.6), 4, (-.60, .56, -.58), .1, far=20, near=4, rows=(60, H), small=.0, ambient=.05)
    for k, (x, y) in enumerate(((128, 30), (146, 14), (172, 22), (200, 30), (214, 52), (30, 40), (46, 52), (18, 60), (84, 60))):
        Y = next((yy for yy in range(y, y + 30) if c.z[yy][x] < 1e8 and a.get(x, yy) in rk), None)
        if Y:
            blades(a, x - 4, x + 5, Y + 1, 8 if x > 100 else 5, lambda q, x=x: (q - x) / 6, gr, k, 11, 1.2)
    for cx, cy, r, s in ((224, 0, 12, 1), (240, 8, 14, 2), (208, -3, 9, 3), (236, 24, 8, 4)):
        clump(a, cx, cy, r, gr, s)
    # near left: a rock in shadow and long grass, to push everything else back
    fl = rough(lerp([(0, 84), (14, 82), (28, 89), (42, 100), (54, 112)]), 2, 5, 3)
    crag(a, {(x, y) for x, y in a.under(fl) if x < 54}, ["r0", "r0", "r0", "r1", "r1", "r2"] if SOFT else ["c0", "c0", "c0", "r0", "r0", "r1"], (26, 18), 4, form=lambda x, y: .1)
    blades(a, -6, 46, lambda x: 113, 24, lambda x: .75 - x / 60, gr, 5, 34)
    blades(a, 214, 246, 114, 20, lambda x: -.7 + (x - 214) / 40, gr, 8, 22)
    return a


# ------------------------------------------------------------------ Abandoned House
def abandoned_house():
    a = Art(dict(s1="a49cbd", s2="c5bdd5", haze="dedeea", white="f6f6fa", k0="41415a", k1="62627b", w1="948ca4", w2="bdbdc5", w3="dedecd",
                 st="949c73", g0="3a5a5a", g1="5a8b6a", g2="8bb47b", b="6a5252", lamp="ffe69c"))
    gr, dk = ["g0", "g1", "g2"], ["k0", "g0", "g1"]
    a.bands([(0, "s1"), (20, "s2"), (46, "haze")])
    for x, y in a.ell(34, 24, 19, 19):
        if (x + y) % 2:
            a.set(x, y, "haze")
    a.fill(a.ell(34, 24, 14, 14), "haze"); a.fill(a.ell(34, 24, 12, 12), "white")
    for cx, cy, rx, ry in ((38, 24, 4, 3), (29, 29, 3, 2), (31, 18, 2, 1.5)):
        a.fill(a.ell(cx, cy, rx, ry), "haze")
    bank(a, 46, 32, 36, 5, "s1", "s2", None, 4); bank(a, 204, 14, 40, 6, "s1", "s2", None, 6); bank(a, 150, 8, 24, 3, "s2", "s2", None, 7)

    def palm(x, yb, h, c, seed, r=13):
        for i in range(h):
            a.rect(x + 3 * math.sin(i / h * 1.6 + seed), yb - i, 2 if i < h * .6 else 1, 1, c)
        tx, ty = x + 3 * math.sin(1.6 + seed), yb - h
        for k in range(9):
            an = -math.pi + math.pi * k / 8 + .2 * (_h(k, 1, seed) - .5)
            px, py, dx, dy = tx, ty, math.cos(an), math.sin(an) * .75 - .25
            for i in range(r):
                a.set(px, py, c)
                if i > 2:
                    for j in range(1, 4 - int(3 * i / r) + 1):
                        a.set(px, py + j, c if (int(px) + j) % 2 or j < 2 else None)
                px += dx; py += dy; dy += .12
    for x, h, s, r in ((192, 34, 1, 14), (216, 44, 2, 15), (238, 32, 4, 13), (66, 26, 3, 11), (10, 30, 5, 12)):
        palm(x, 84, h, "s1" if h < 40 else "w1", s, r)
    a.bush(rough(lerp([(0, 70), (60, 72), (120, 76), (180, 68), (240, 62)]), 2, 8, 2), ["w1", "w1", "s1"], 100, 5, 7)
    c = Cam(a, (14.4, 2.5, -14.5), -.60, 176, 112, 78)

    def grass(x, z, px):
        n = noise(x / 1.1, z / 1.1, 4) * .7 + noise(x * 2.2, z * 2.2, 6) * .3
        return "g2" if n > .66 else "g1" if n > .42 else "g0"
    c.ground(0, grass, 60)
    # the terrace the house stands on
    base = 1.0

    def kerb(lit, dk_):
        return lambda s, t, px: "white" if t > base - .12 else dk_ if t < .1 or (t % .45) < px or (s + int(t / .45) * .5) % 1.1 < px else "st" if noise(s * 2, t * 3, 5) > .74 else lit
    c.box(-2, 0, -2.2, 13, base, 8, kerb("w2", "w1"), None, kerb("w1", "k1"), grass)

    def wall(w, h, floors, shade, doors=(), bal=None):
        """One face of the house: rows of windows, string courses, stains running down from the parapet."""
        lit, mid, dark = ("w3", "w2", "w1") if not shade else ("w1", "w1", "k1")

        def p(s, t, px):
            u = h - t
            stain = noise(s / .5, u / 2.6, 21 + int(w * 3)) - .05 * u
            if u < .18:
                return "white" if not shade else "w2"
            if u < .18 + px * 1.5:
                return "k1" if not shade else "k0"
            for (y0, n, ww, wh) in floors:
                if abs(t - (y0 + wh + .42)) < .12 and not shade:          # dentils
                    return "w1" if int(s / .22) % 2 else "white"
                if abs(t - (y0 + wh + .24)) < px * .8:
                    return dark
                pitch = w / n
                k = (s % pitch) - pitch / 2
                if abs(k) < ww / 2 + .12 and y0 - .16 < t < y0 + wh + .1:
                    if any(d0 < s < d1 for d0, d1 in doors):
                        break
                    if t < y0:
                        return "white" if t > y0 - .16 + px and not shade else dark
                    if abs(k) > ww / 2 or t > y0 + wh:
                        return mid if not shade else "w2"
                    if abs(k) < px * .6 or abs(t - y0 - wh * .5) < px * .6:
                        return "w2" if not shade else "w1"
                    on = not shade and bal == (int(s / pitch), y0)
                    hole = _h(int(s / pitch * 2), int((t - y0) / wh * 2), int(y0 * 7)) > .72
                    return "lamp" if on else "k0" if hole or (k + (t - y0) * .6) % .9 > .25 else "k1"
            if stain > .7 and not shade:
                return "st"
            if stain > .6 or t < .25:
                return mid
            return lit
        return p

    def bay(w, h):
        body = wall(w, h, [(5.35, 1, 1.9, .8), (3.0, 3, .62, 1.05)], False, bal=(2, 3.0))

        def p(s, t, px):
            if .62 < s < w - .62 and t < 2.55:
                if s < .86 or s > w - .86 or t > 2.32:
                    return "white" if s < .86 or t > 2.32 else "w2"
                if s < 1.1:
                    return "k1"
                return "b" if s > w - 1.12 and t < 2.1 else "k0"
            if t < 2.5:
                return "st" if noise(s * 2, t * 1.2, 8) > .68 else "w3" if s < .5 or s > w - .3 else "w2"
            return body(s, t, px)
        return p
    B = base
    c.box(0, B, 0, 11, B + 4.3, 6, wall(11, 4.3, [(1.15, 6, .85, 1.5)], False, ((3.6, 7.2),)), None, wall(6, 4.3, [(1.15, 3, .85, 1.5)], True))
    c.box(3.75, B, -1.3, 7.15, B + 6.9, 4, bay(3.4, 6.9), None, lambda s, t, px: "w2" if 6.9 - t < .18 else "k0" if abs(6.9 - t - .25) < px else "k1" if t < 4.3 and s > 1.3 else
          "k0" if (3.0 < t < 4.05 and .45 < s < .95) else "w1")
    for x0, x1, z, y in ((0, 3.75, 0, 4.3), (7.15, 11, 0, 4.3), (3.75, 7.15, -1.3, 6.9)):        # parapets stand proud
        c.box(x0 - .15, B + y, z - .15, x1 + .15, B + y + .3, z + .3, lambda s, t, px: "white" if t > .12 else "w2", None, lambda s, t, px: "w2")
    c.box(3.5, B + 2.6, -2.2, 7.4, B + 2.85, -1.3, lambda s, t, px: "white", None, lambda s, t, px: "w2")       # porch slab and posts
    for x in (3.75, 7.1):
        c.box(x - .12, B, -2.1, x + .12, B + 2.6, -1.9, lambda s, t, px: "white" if s < .12 else "w2", None, lambda s, t, px: "k1")
    for s0 in range(0, 9):                                       # balcony rail, half of it gone
        if s0 not in (5, 6):
            c.box(3.6 + s0 * .45, B + 2.85, -2.15, 3.68 + s0 * .45, B + 3.35, -2.1, lambda s, t, px: "w3")
    c.box(3.5, B + 3.3, -2.18, 5.9, B + 3.4, -2.1, lambda s, t, px: "white")
    # steps down to us
    for i in range(7):
        y1 = base * (1 - i / 7)
        z0, z1 = -2.2 - .55 * (i + 1), -2.2 - .55 * i
        c.box(4.1, 0, z0, 6.8, y1, z1, lambda s, t, px, y1=y1: "w1" if t > y1 - px * 1.4 else "k1", None, lambda s, t, px: "k0",
              lambda s, t, px, i=i: "st" if noise(s * 3, i * 2.1, 5) > .7 else "white" if t < px * 2 else "w2")

    def flags(s, t, px):
        row = int(t / .9)
        u = s + (row % 2) * .55
        if t % .9 < px * .9 or u % 1.1 < px * .9:
            return "st"
        b = _h(int(u / 1.1), row, 3)
        return None if b > .93 else "w2" if b > .35 else "w3" if b > .12 else "w1"
    c.quad((4.1, .01, -14), (2.7, 0, 0), (0, 0, 8), flags, -.05)

    def post(x, z, h, broken=False):
        c.box(x - .35, 0, z - .35, x + .35, h, z + .35, lambda s, t, px: "w3" if s < .28 else "w2" if noise(s * 4, t * 2, 3) < .62 else "st", None, lambda s, t, px: "k1",
              lambda s, t, px: "white")
        if not broken:
            c.box(x - .45, h, z - .45, x + .45, h + .18, z + .45, lambda s, t, px: "white", None, lambda s, t, px: "w1", lambda s, t, px: "white")
    post(3.5, -7.2, 1.5); post(7.6, -7.2, 1.05, True); 
    for x, z, r, s in ((.6, -.6, 10, 1), (2.6, -.9, 6, 2), (8.6, -.5, 8, 3), (11.4, -.4, 11, 4), (11.8, 3, 8, 5), (-2, -1, 9, 7)):
        sx, sy, _ = c.to((x, base, z))
        clump(a, sx, sy - r * .3, r, gr, s)
    for i in range(12):                                           # creeper up the near corner and over the parapet
        sx, sy, _ = c.to((11 - .15 * i + .3 * math.sin(i * 1.7), base + .5 + i * .36, -.1))
        clump(a, sx, sy, 4.2 - i * .12, gr, i)

    def tree(x, yb, hgt, seed, lean=0, w=3.0, depth=5, tones=("k0", "b", "w1")):
        rnd = random.Random(seed)

        def limb(px, py, an, ln, wd, n):
            for i in range(int(ln * 1.5)):
                ww = wd * (1 - .45 * i / (ln * 1.5))
                for k in range(int(-ww), int(ww) + 1):
                    u = k / max(ww, 1)
                    a.set(px + k, py, tones[0] if u > .1 or ww < 1.2 else tones[2] if u < -.72 and ww > 2 else tones[1])
                px += math.sin(an) * .67; py -= math.cos(an) * .67
                an += rnd.uniform(-.1, .1)
            if n:
                for s in (-1, 1):
                    limb(px, py, an + s * rnd.uniform(.3, .75), ln * rnd.uniform(.6, .82), wd * .56, n - 1)
        limb(x, yb, lean, hgt, w, depth)
    for cx, cy, w, h, s in ((206, 84, 40, 5, 3), (24, 86, 34, 5, 5), (226, 92, 24, 4, 8)):
        bank(a, cx, cy, w, h, "haze", "haze", "haze", s)
    a.bush(lambda x: 97 + (x if x < 60 else 60) * .16 + 2 * math.sin(x / 6), dk, seed=6, r=8, x0=0, x1=64)
    blades(a, 0, 70, 114, 16, lambda x: .4 - x / 90, dk, 3, 34)
    blades(a, 176, 244, 114, 22, lambda x: -.5 + (x - 176) / 80, dk, 5, 44)
    tree(222, 116, 36, 31, -.12, 7.0, 5)
    blades(a, 206, 244, 115, 14, lambda x: -.3 + (x - 206) / 50, dk, 7, 22)
    return a


# ------------------------------------------------------------------ Railway Tunnels
def railway_tunnels():
    a = Art(dict(white="fffff6", hz="f6eec5", smog="cdcda4", smog2="a4ac83", w3="d5d5de", w2="b4b4c5", w1="8b8ba4", w0="62627b",
                 k="39394a", v0="314a52", v1="4a7373", v2="7ba49c", rail="de945a", red="b44a52", lamp="ffde7b"))
    vx, vy, f = 152, 45, 96.0
    HW, FL, CY, RY = 1.35, .66, -.08, .80
    c = Cam(a, (0, 0, 0), 0, f, vx, vy)

    def hit(x, y):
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
        return best[0], best[1], X * best[0], Y * best[0]
    lamps = (1.2, 1.9, 2.9)
    for y in range(H):
        for x in range(W):
            z, k, px, py = hit(x, y)
            left, p = px < 0, z / f
            if k == "floor":
                if -.36 < px < .56:
                    if px < -.27 or px > .50:                     # the channel's inner face, then black-green water
                        c_ = "v0" if px < 0 else "w0"
                    else:
                        n = noise(px * 6, z * 5.5, 3)
                        c_ = "v1" if n > .52 else "v0"
                        g = abs(px - .04) / (.10 + .05 * z)
                        if g < 1 and noise(px * 4 + 9, 20 / z, 8) > .5 + g * .3:
                            c_ = "hz" if z > 2.1 and g < .6 else "smog" if z > 1.5 else "v2"
                        for lz in lamps:                          # lamps mirrored in the water
                            if abs(px - .42) < .07 and abs(z - lz * .82) < .13 * lz and noise(px * 9, y / 1.2, 4) > .4:
                                c_ = "lamp" if z > 1.2 else "v2"
                else:
                    e = px + .36 if left else px - .56
                    c_ = "w2"
                    if abs(e) < .05:
                        c_ = "w3"
                    elif .07 < abs(e) < .15:
                        c_ = "lamp" if (z * 2.4) % 1 > .35 else "w1"
                    elif z % .62 < p * 1.2 or abs(abs(px) - .92) < p * .6:
                        c_ = "w1"
                    elif noise(px * 5, z * 4, 12) > .7:
                        c_ = "w1"
                    if abs(px) > HW - .1:
                        c_ = "w0"
                    if not left and any(math.hypot((px - 1.05) / .22, (z - lz) / (.2 * lz)) < 1 for lz in lamps):
                        c_ = "hz" if c_ in ("w2", "w3") else "w2"
            elif k == "wall":
                pan = z % .62
                c_ = "w1" if left else "w3"
                lo = "w0" if left else "w2"
                if .30 < py < .30 + p:
                    c_ = lo
                elif pan < p * 1.3:
                    c_ = "w0" if left else "w1"
                elif pan < p * 2.6:
                    c_ = "w2" if left else "white"
                elif min(abs(pan - .1), abs(pan - .52)) < p * .8 and min(abs(py - .02), abs(py - .22), abs(py - .38), abs(py - .56)) < p * .8 and z < 2.6:
                    c_ = lo
                if .08 < py < .15:
                    c_ = "red" if left else "rail"
                if py > FL - .07:
                    c_ = "w0"
                if c_ in ("w1", "w3") and noise(z * 8, py * 1.5, 6) > .74:
                    c_ = lo
            else:
                ang = math.atan2(px / HW, -(py - CY) / RY)           # -1.57 left spring .. 1.57 right spring
                v = ang + .25 * (noise(ang * 3, z, 2) - .5)
                lit = 0 if v < -.75 else 1 if v < .25 else 2
                if abs(v + .75) < .05 and (x + y) % 2:
                    lit = 1
                if abs(v - .25) < .06 and (x + y) % 2:
                    lit = 2
                c_ = ("w0", "w1", "w2")[lit]
                rib = z % .62
                if rib < .10:                                      # ribs have a lit face and a shadow behind
                    c_ = ("w1", "w2", "w3")[lit]
                elif rib < .10 + .05:
                    c_ = ("k", "w0", "w1")[lit]
                elif abs(ang * 4 % 1 - .5) < p * 1.4:
                    c_ = ("k", "w0", "w1")[lit]
            far = z + .25 * (noise(x / 9, y / 7, 5) - .5)
            if far > 6.2:
                c_ = "white"
            elif far > 5 or (far > 4.7 and (x + y) % 2):
                c_ = "hz"
            elif k != "floor" and (far > 3.7 or (far > 3.35 and (x + y) % 2)):
                c_ = "smog"
            elif k == "floor" and far > 4.2:
                c_ = "hz" if (x + y) % 2 else c_
            a.set(x, y, c_)

    P = lambda px, py, z: (vx + px / z * f, vy + py / z * f)
    for py, r, ramp in ((-.10, .020, ["k", "w0", "w2"]), (-.04, .016, ["red", "rail", "rail"]), (.01, .012, ["k", "w0", "w1"])):
        for i in range(60):                                         # conduits, rounded, on brackets
            z = .78 + 2.5 * (i / 59) ** 1.4
            x, y = P(-HW + .03, py, z)
        c.tube((-HW + .03, -py, .78), (-HW + .03, -py, 3.4), r, r, ramp)
    for z in (1.02, 1.64, 2.26):
        x, y0 = P(-HW + .02, -.14, z); _, y1 = P(0, .045, z)
        a.rect(x, y0, max(1, 3 / z), y1 - y0, "k")
    for z in lamps:
        x, y = P(HW - .04, -.16, z)
        r = 10 / z
        for xx, yy in a.ell(x, y + r * .4, r * 2.3, r * 2.1):
            if (xx + yy) % 2 and a.get(xx, yy) not in ("k",):
                a.set(xx, yy, "hz")
        a.fill(a.ell(x, y, r * .95, r * .7), "lamp"); a.fill(a.ell(x, y + r * .1, r * .6, r * .42), "white")
        a.poly([(x - r, y - r * .45), (x - r * .5, y - r * 1.1), (x + r * .6, y - r * 1.1), (x + r, y - r * .45)], "w0")
        a.line(x - r * .5, y - r * 1.1, x + r * .5, y - r * 1.1, "w2")

    def culvert(side, z0, z1):
        """A barred drain with a deep arch, let into the wall."""
        for x in range(W):
            X = (x + .5 - vx) / f
            if X * side <= 0:
                continue
            z = HW / abs(X)
            u = (z - z0) / (z1 - z0)
            if not -.12 < u < 1.12:
                continue
            for y in range(H):
                py = (y + .5 - vy) / f * z
                if py > FL - .05:
                    continue
                d = math.hypot((2 * u - 1), max(0, (.36 - py) / .19))
                if d < 1:
                    near = u < .16 if side > 0 else u < .16
                    a.set(x, y, "w0" if near else "k")
                    if (u * 5.2) % 1 < .24 and not near:
                        a.set(x, y, "w1" if side < 0 else "w2")
                    if abs(py - .42) < .018 and not near:
                        a.set(x, y, "w1")
                    if py > .52 and noise(x / 2, 1, 4) > .4:
                        a.set(x, y, "v1")
                elif d < 1.2:
                    a.set(x, y, "w2" if side < 0 else "white" if (math.atan2(.36 - py, 2 * u - 1) * 4) % 1 > .2 else "w1")
    culvert(1, 1.42, 1.82); culvert(-1, 1.75, 2.15)
    bank(a, 132, 69, 24, 6, "smog", "hz", "smog", 2); bank(a, 174, 71, 24, 5, "smog", "hz", "smog", 5)
    bank(a, 12, 16, 52, 11, "smog2", "smog", "smog2", 3); bank(a, 78, 9, 30, 6, "smog2", "smog", "smog2", 7)
    motorbike(a, c, (-.86, -FL, 1.16), (.90, -.34), .36)
    bank(a, 8, 109, 40, 5, "smog", "hz", "smog", 12)
    return a


def motorbike(a, c, o, d, s):
    """A parked bike in perspective. o = ground point under its middle, d = heading (x, z), s = half its length."""
    n = math.hypot(*d)
    dx, dz = d[0] / n, d[1] / n

    def L(fw, up, sd=0.0):
        return (o[0] + (dx * fw - dz * sd) * s, o[1] + up * s, o[2] + (dz * fw + dx * sd) * s)
    dark, steel, red = ["k", "k", "w0"], ["w0", "w1", "w3", "white"], ["red", "red", "rail", "hz"]
    for i in range(-16, 17):                                       # shadow on the walkway
        for j in range(-5, 6):
            if (i / 16) ** 2 + (j / 5) ** 2 < 1:
                x, y, z = c.to(L(i / 12, 0, j / 18))
                for k in range(2):
                    if a.get(int(x) + k, int(y)) in ("w2", "w1", "w3", "lamp"):
                        a.set(x + k, y, "w0")
    for cx, r in ((-.72, .33), (.78, .33)):
        for k in range(28):
            t, u = k / 28 * 2 * math.pi, (k + 1) / 28 * 2 * math.pi
            c.tube(L(cx + r * math.cos(t), r + .05 + r * math.sin(t)), L(cx + r * math.cos(u), r + .05 + r * math.sin(u)), .035 * s * 2, .035 * s * 2, dark)
            c.tube(L(cx + r * .74 * math.cos(t), r + .05 + r * .74 * math.sin(t)), L(cx + r * .74 * math.cos(u), r + .05 + r * .74 * math.sin(u)), .006, .006, ["w2"])
        for k in range(5):
            t = k * 2 * math.pi / 5 + .3
            c.tube(L(cx, r + .05), L(cx + r * .74 * math.cos(t), r + .05 + r * .74 * math.sin(t)), .008, .008, ["w1"])
        c.sphere(L(cx, r + .05, -.04), .03, steel)
        for k in range(9):                                        # mudguards
            t, u = .25 + k * .26, .25 + (k + 1) * .26
            if cx > 0:
                t, u = t - .1, u - .1
            c.tube(L(cx + (r + .09) * math.cos(t), r + .05 + (r + .09) * math.sin(t)), L(cx + (r + .09) * math.cos(u), r + .05 + (r + .09) * math.sin(u)), .03, .03, red)
    c.tube(L(-.72, .38, -.08), L(-.1, .42, -.08), .02, .02, steel)
    for k in range(4):                                             # engine: finned barrels
        c.tube(L(-.22, .30 + k * .09, -.1), L(.22, .34 + k * .09, -.1), .035, .035, ["k", "w0", "w1"] if k % 2 else ["w0", "w1", "w3"])
    c.tube(L(-.18, .26, 0), L(.28, .28, 0), .07, .07, dark)
    c.tube(L(.1, .24, -.16), L(-1.0, .26, -.2), .022, .032, steel)   # exhaust
    c.tube(L(-.82, .78), L(-.18, .74), .05, .055, dark)               # seat
    c.tube(L(-1.02, .88), L(-.8, .8), .035, .045, dark)
    c.tube(L(-.14, .78), L(.40, .92), .062, .085, red)                # tank
    c.tube(L(.76, .40, -.07), L(.52, 1.06, -.07), .016, .018, steel); c.tube(L(.76, .40, .07), L(.52, 1.06, .07), .016, .018, steel)
    c.tube(L(.50, 1.08, -.36), L(.50, 1.10, .36), .014, .014, ["k", "w0"])
    c.tube(L(.50, 1.08, -.36), L(.38, 1.06, -.44), .02, .02, dark); c.tube(L(.50, 1.10, .36), L(.38, 1.08, .42), .02, .02, dark)
    c.sphere(L(.66, .94), .065, steel)
    x, y, z = c.to(L(.76, .94))
    for xx, yy in a.ell(x, y, 9, 8):
        if (xx + yy) % 2:
            a.set(xx, yy, "hz")
    a.fill(a.ell(x, y, 4.4, 4.6), "lamp"); a.fill(a.ell(x, y, 2.6, 2.8), "white")


# ------------------------------------------------------------------ Power Plant
def power_plant():
    a = Art(dict(s1="94c5f6", s2="bde6ff", haze="e6f6ff", white="ffffff", t2="cdd5e6", t1="94a4c5", t0="62739c",
                 sea="73acde", g0="417b5a", g1="73b45a", g2="a4d562", g3="dee68b", red="e6735a", tan="dec58b", tan2="b49c73"))
    a.bands([(0, "s1"), (22, "s2"), (50, "haze")])
    cumulus(a, 150, 62, 58, 30, ["s2", "haze", "white"], 11); cumulus(a, 226, 46, 34, 20, ["s2", "haze", "white"], 4)
    cumulus(a, 92, 20, 26, 8, ["s2", "haze", "white"], 9); cumulus(a, 10, 60, 30, 14, ["s2", "haze", "white"], 6)
    hz = 70
    for y in range(hz, 86):
        for x in range(W):
            n = noise(x / (4 + (y - hz) * 1.6), y / 1.05, 4)
            a.set(x, y, "white" if n > .78 else "s2" if n > .62 else "sea")
    c = Cam(a, (0, 1.9, 0), 0, 150, 120, hz - 1)
    track = lambda z: 1.8 + 7.5 * math.sin(z / 13 - .35) - z * .02
    posts = [(-7.8, 19, 8.2, .25), (-.5, 37, 9.4, 1.35), (6.5, 56, 9.4, .55), (14.5, 76, 9.4, 1.75), (24, 98, 9.4, .9), (-30, 84, 9.4, .2), (-44, 104, 9.4, 1.5)]
    shed = (6.4, 21, 12.4, 26)

    def land(x, z, px):
        if z > 64 + 34 * noise(x / 22, 1, 3) and not (x > 4 and z < 135):
            return None
        e = abs(x - track(z))
        if e < 1.25:
            rut = abs(e - .62) < .22
            return "tan2" if rut and noise(x, z / 2, 4) > .3 else "tan"
        for tx, tz, h, _ in posts:                                 # shadows fall away to the right
            q = (x - tx)
            if 0 < q < h * 1.5 and abs(z - tz - q * .18) < .45 * (1 - q / h / 2.2) + px:
                return "g0"
        if shed[0] < x < shed[2] + 2.6 and shed[1] - .5 < z < shed[3] and x > shed[2] - .1:
            return "g0"
        n = noise(x / 2.4, z / 2.4, 8) * .6 + noise(x * 1.3, z * 1.1, 5) * .4
        n += .12 * math.sin(z / 9 + x / 14)
        if e < 1.6 and n > .4:
            return "g3"
        far = z > 34
        return ("g3" if n > .6 else "g2" if n > .34 else "g1") if far else ("g3" if n > .74 else "g2" if n > .5 else "g1" if n > .3 else "g0")
    c.ground(0, land, 150)

    def downs(x, z):
        """Low downs behind the meadow, so the skyline rolls and the far turbines stand on something."""
        return 3.4 * math.exp(-((x - 20) / 13) ** 2 - ((z - 84) / 15) ** 2) + 2.4 * math.exp(-((x + 36) / 17) ** 2 - ((z - 92) / 14) ** 2) + 1.7 * math.exp(-((x - 4) / 8) ** 2 - ((z - 60) / 8) ** 2)
    mountain(a, downs, ["g0", "g1", "g2", "g3", "g3"], hz - 1, 150, 1.9, 44, 118, 120, 76, light=(-.9, .2), step=.08, keep=lambda x, y: y < 75)

    def turbine(x, z, h, phase):
        s = h / 9.4
        gy = downs(x, z) if z > 30 else 0
        big = z < 30

        def skin(q, y, px):
            if big and y < .5:
                return "t0" if q > .4 else "t1"
            if big and abs(y - h * .42) < px:
                return "t1"
            if big and abs(q + .15) < .24 and .6 < y < 1.9:
                return "t0" if abs(q + .15) > .18 or y > 1.8 else "t1"
            return "white" if q < -.1 else "t2" if q < .5 else "t1" if q < .88 or not big else "t0"
        r0, r1 = .62 * s, .30 * s
        # tapering tower: thin slices
        sx, _, zz = c.to((x, 0, z))
        for y in range(H):
            wy = c.pos[1] - (y + .5 - c.vy) / c.f * z - gy
            if 0 <= wy <= h:
                hw = (r0 + (r1 - r0) * wy / h) / z * c.f
                if hw < 1:
                    c.put(sx, y, z, "white")
                    if hw > .55:
                        c.put(sx + 1, y, z, "t1")
                    continue
                for xx in range(int(sx - hw), int(sx + hw) + 1):
                    c.put(xx, y, z, skin((xx + .5 - sx) / hw, wy, z / c.f))
        ax = (-.62, 0, -.78)                                       # rotor faces left and towards us
        hub = (x + ax[0] * .95 * s, gy + h + .25 * s, z + ax[2] * .95 * s)
        c.tube((x - ax[0] * 1.1 * s, gy + h + .25 * s, z - ax[2] * 1.1 * s), hub, .50 * s, .46 * s, ["t0", "t1", "t2", "white", "white"])
        e1 = (.78, 0, -.62)
        for k in range(3):
            an = phase + k * 2 * math.pi / 3
            up, sd = math.cos(an), math.sin(an)
            ln = 7.2 * s
            n = int(ln / z * c.f * 2.2) + 2
            for i in range(n):
                t = i / n
                ch = s * (.26 + .78 * min(1, t * 7)) * (1 - t) ** .8 + .03
                m = int(ch / z * c.f * 2.2) + 1
                for j in range(m + 1):
                    q = j / m
                    off = (q - .3) * ch
                    u_, v_ = t * ln * sd + off * up, t * ln * up - off * sd
                    p = (hub[0] + e1[0] * u_, hub[1] + v_, hub[2] + e1[2] * u_)
                    X, Y, Z = c.to(p)
                    shade = (sd < -.1) == (q > .5)
                    col = "white" if not shade else "t2" if q < .86 and q > .14 else "t1"
                    if t > .84 and big or (.90 < t and z < 70):
                        col = "red"
                    if z > 70:
                        col = "white" if z < 100 else "white"
                    c.put(X, Y, Z - .2, col)
        c.tube(hub, (hub[0] + ax[0] * .55 * s, hub[1], hub[2] + ax[2] * .55 * s), .44 * s, .12 * s, ["t1", "t2", "white", "white"])
    for x, z, h, ph in sorted(posts, key=lambda p: -p[1]):
        turbine(x, z, h, ph)
    # the switch house, three-quarters on
    x0, z0, x1, z1 = shed

    def front(s, t, px):
        if .8 < s < 3.2 and t < 2.1:
            return "t0" if s < .8 + px * 1.5 or s > 3.2 - px * 1.5 or t > 2.1 - px * 1.5 else "t1" if (t % .36) < .2 else "t2"
        if 4 < s < 5.2 and 1.1 < t < 1.9:
            return "t0" if min(s - 4, 5.2 - s, t - 1.1, 1.9 - t) < px else "s1" if (s + t) % .9 < .6 else "haze"
        return "t1" if t < .25 else "white" if t > 2.75 else "t2"
    c.box(x0, 0, z0, x1, 2.9, z1, front, lambda s, t, px: "t2" if t > .25 else "t1", None)
    L_, rise, dp = x1 - x0, 1.25, (z1 - z0) / 2
    c.quad((x0 - .4, 2.75, z0 - .4), (L_ + .8, 0, 0), (0, rise, dp + .4), lambda s, t, px: "white" if t > 2.75 or t < px * .9 else "t0" if (s % .62) < .18 else "t1" if (s % .62) > .4 else "t2")
    c.quad((x0, 2.9, z1), (0, 0, -(z1 - z0)), (0, rise, 0), lambda s, t, px: "t2" if t / rise < 1 - abs(s - dp) / dp else None)
    for k in (1.6, 4.2):
        c.box(x0 + k, 3.3, z0 + 1.0, x0 + k + .7, 4.3, z0 + 1.6, lambda s, t, px: "t0" if t > .55 and t < .85 else "t2", lambda s, t, px: "white", None)
    for i in range(9):                                            # fence up the track
        z = 12 + i * 4.2
        x = track(z) + 2.2 + i * .05
        c.box(x, 0, z, x + .14, 1.05, z + .1, lambda s, t, px: "white" if t > .9 else "tan2")
        if i < 8 and not (shed[1] - 3 < z < shed[3] - 1):
            z2 = z + 4.2
            c.path([(x, .85, z), (track(z2) + 2.2 + i * .05, .85, z2)], "t1"); c.path([(x, .5, z), (track(z2) + 2.2 + i * .05, .5, z2)], "t1")
    gr = ["g0", "g1", "g2"]
    blades(a, -4, 46, lambda x: 113, 22, lambda x: .55 - x / 60, gr, 5, 34)
    blades(a, 196, 246, 114, 26, lambda x: -.6 + (x - 196) / 60, gr, 8, 40)
    for k in range(9):                                            # wild flowers in the near grass
        x, y = (6 + k * 5 if k < 5 else 205 + (k - 5) * 9), 96 + int(10 * _h(k, 2, 6))
        a.fill(a.ell(x, y, 1.4, 1.2), "white" if k % 3 else "red"); a.set(x, y, "g3")
    return a


# ------------------------------------------------------------------ Mt. Drake
def mt_drake():
    a = Art(dict(s1="ffdea4", s2="fff6cd", white="fffff6", m0="8b739c", m1="b494b4", m2="dec0c5", m3="fff0d5", c0="41394a",
                 r0="6a4a4a", r1="9c6252", r2="cd8b6a", r3="e6bd8b", sd1="cd9c62", sd2="eecd83", g="8b7b39"))
    rk = ["r0", "r0", "r1", "r2", "r3", "m3"]
    a.bands([(0, "s1"), (20, "s2"), (52, "white")])
    for x, y in a.ell(206, 17, 22, 22):
        if (x + y) % 2:
            a.set(x, y, "s2")
    a.fill(a.ell(206, 17, 16, 16), "s2"); a.fill(a.ell(206, 17, 12, 12), "white")
    bank(a, 30, 50, 40, 3, "white", "white", None, 4); bank(a, 226, 46, 30, 3, "white", "white", None, 6)

    def drake(x, z):
        """Ridges run out from the summit towards us and to the sides, so the outline steps back rather than standing flat."""
        out = 0
        for cx, cz, R_, hh, ar, sd in ((1.6, 13.5, 6.8, 9.6, 6, 4), (-5.6, 17, 4.6, 4.4, 4, 7), (9.6, 17.5, 5, 6.2, 5, 9), (5.4, 12.2, 2.9, 2.3, 7, 11), (-1.4, 11.6, 2.4, 1.7, 7, 13)):
            dx, dz = x - cx, z - cz
            d = math.hypot(dx, dz)
            if d >= R_ * 1.3:
                continue
            an = math.atan2(dz, dx) + .5 * (noise(d * .8, sd, sd) - .5) * 2
            rib = 1 - abs(((an * ar / (2 * math.pi) + sd * .13) % 1) * 2 - 1)          # 1 on an arete, 0 in a gully
            rr = R_ * (.70 + .52 * rib)
            if d < rr:
                out = max(out, hh * (1 - d / rr) ** 1.12 * (1 + .20 * (ridged(x, z, .9, sd) - .5)))
        return out
    mountain(a, drake, ["m0", "m1", "m2", "m3"], 77, 100, .5, 5, 23, 120, H, light=(.85, .34), step=.02, keep=lambda x, y: y < 82)
    for x in range(W):                                           # heat haze round its foot
        for y in range(70, 82):
            if (x + y) % 2 and noise(x / 30, y / 4, 3) < (y - 68) / 16:
                a.set(x, y, "m3")
    # sand, in perspective, with wind ripples
    c = Cam(a, (0, 2.0, 0), .0, 150, 120, 76)
    stones = [(-6.3, 9.7, 2.7), (-2.5, 11.4, 2.9)]
    sun = (-.74, -.30)                                            # shadows fall left and towards us

    def sand(x, z, px):
        dune = .9 * math.sin(x / 5 + 1) + .6 * noise(x / 4, z / 4, 3)
        for sx, sz, h in stones:
            t = ((x - sx) * sun[0] + (z - sz) * sun[1]) / (sun[0] ** 2 + sun[1] ** 2)
            if 0 < t < h * 1.1 and math.hypot(x - sx - sun[0] * t, (z - sz - sun[1] * t) * .8) < .62:
                return "sd1" if t > h * 1.0 else "r2"
        rip = math.sin((z + dune) * 5.0 + 1.5 * noise(x / 1.5, z, 5))
        n = noise(x / 3.2, z / 1.6, 6)
        if z < 17 and rip > .84 and n > .3:
            return "sd1"
        return "sd1" if n > .74 else "s1" if n > .52 else "sd2" if n > .2 else "s2"
    c.ground(0, sand, 60, 84)
    # the way in: a shoulder of rock standing corner-on, one face to us, one running back to the mountain
    L_ = (.68, .58, -.45)
    ca, sa = math.cos(.50), math.sin(.50)

    def block(x, y, z):
        dx, dz = x + 2.2, z - 13.2                                 # the near corner
        u, v = dx * ca + dz * -sa * -1, -dx * sa + dz * ca          # u along the face, v into the rock
        wob = .8 * math.sin(u / 1.7) + .9 * (noise(u / 1.5, y / 2.5, 3) - .5)
        h = 8.6 + 1.2 * math.sin(u / 2.0) + 1.2 * noise(u / 1.4, v / 2, 8) - max(0, u + 2.5) * 1.3
        r = math.hypot(max(0, u + 1.6), max(0, 1.6 - v)) - 1.6
        return max((u - .1 * wob) * .7, (-v + .25 * wob + y * .12) * .7, r * .7, (y - h) * .7)
    depth = lambda x, z: -(x + 2.2) * sa + (z - 13.2) * ca
    adit = R3.tunnel(-4.6, 11.9, 1.75, 4.3, -.45, 12)
    mass = R3.union(block, R3.ball(-1.9, .6, 13.6, 1.6, 1.7, 1.5), R3.ball(-11.5, 1.0, 10.5, 2.4, 2.6, 2.2), R3.ball(-5.0, 5.6, 12.6, 3.0, 1.1, 1.5))
    sandy = lambda x, y, z, lit: ("sd2" if noise(x, z, 4) > .4 else "r3") if lit else None
    R3.render(c, R3.cut(mass, adit), rk, (2.5, 1.9, 2.5), 13, L_, .34, sandy, .78, .30, far=40, near=5, rows=(0, 106), ambient=.06,
              dark=lambda x, y, z: None if adit(x, y, z) > .45 or depth(x, z) < .9 else "c0" if depth(x, z) > 1.6 + .8 * noise(x * 2, y * 2, 3) else "r0")
    arm = lambda x: 27 - max(0, x - 5) * 1.25 + 1.6 * math.sin(x / 1.8)
    R3.render(c, R3.union(R3.wall(lambda x: arm(x) + (max(0, 6.5 - x) / 1.2) ** 2, lambda x, z: 2.2 + max(0, x - 5) * .50 + .9 * noise(x / 1.6, 1, 5)),
                          R3.ball(6.2, .3, 17.5, 1.5, 1.2, 1.3), R3.ball(8.6, .6, 15, 1.9, 1.7, 1.6), R3.ball(3.9, .1, 18.5, .7, .5, .7)),
              rk, (2.8, 2.2, 2.8), 23, (.3, .62, -.72), .34, sandy, .80, .28, far=50, near=5, rows=(30, H), ambient=.04,
              haze=lambda col, t, x, y: {"r0": "r1", "r1": "r2"}.get(col, col) if t > 22 else col)
    # guardian stones: blue-grey slabs, squared, each with its seven marks
    cs = c
    for sx, sz, h in stones:
        w = .52

        def face(s, t, px, h=h):
            if t > h - .18:
                return "m3"
            if s > 2 * w - px * 1.3:
                return "s1"
            for k in range(3):
                yy = h * .80 - k * .62
                for q in ((.3, .74) if k != 1 else (.2, .52, .84)):
                    dd = math.hypot(s - q, t - yy)
                    if dd < .12:
                        return "r0" if SOFT else "c0"
                    if dd < .12 + px and t < yy:
                        return "m2"
            return "m0" if noise(s * 3, t * 1.5, 4) > .66 or t < .2 else "m1"
        cs.box(sx - w, 0, sz, sx + w, h, sz + .8, face, lambda s, t, px: "m0", lambda s, t, px: "m2" if t < h - .15 else "m3")
        x, y, _ = cs.to((sx, 0, sz))
        for i in range(-9, 10):
            a.set(x + i, y - abs(i) * .12, "sd2"); a.set(x + i, y + 1 - abs(i) * .12, "sd1")
    dry = ["g", "sd1", "s2"]
    for x, y, l, s in ((140, 92, 6, 2), (158, 99, 9, 3), (104, 104, 9, 5), (196, 108, 10, 6), (74, 106, 8, 9)):
        blades(a, x - 5, x + 6, y, l, lambda q, x=x: (q - x) / 6, dry, s, 12, 1.2)
    blades(a, 206, 246, 114, 24, lambda x: -.8 + (x - 206) / 34, ["r0", "g", "sd2"], 4, 34, 1.8)
    return a


# ------------------------------------------------------------------ Frigo Cave
def frigo_cave():
    a = Art(dict(s1="b4bde6", s2="d5def6", white="ffffff", sn="e6eeff", i0="39528b", i1="5a7bbd", r="839ccd", i2="9cc5e6",
                 i3="c5eeff", c0="293162", sea="5a94c5", tr="5a5a7b", tr2="948ba4", pink="f6dee6", mint="e6ffff"))
    rk = ["i0", "i0", "i1", "r", "i2", "i3"]
    a.bands([(0, "s1"), (24, "s2"), (46, "pink")])
    bank(a, 34, 40, 44, 4, "sn", "white", None, 3); bank(a, 100, 30, 26, 3, "sn", "white", None, 5)
    def alps(x, z):
        out = 0
        for cx, cz, R_, hh, ar, sd in ((-6.6, 15, 4.6, 4.6, 5, 3), (-2.2, 17, 4.2, 3.6, 4, 5), (-11, 18, 5, 4.4, 4, 8), (-4.2, 12.4, 2.4, 1.5, 3, 9), (1.6, 18, 3.4, 2.4, 4, 12)):
            d = math.hypot(x - cx, z - cz)
            if d < R_ * 1.3:
                an = math.atan2(z - cz, x - cx) + .9 * (noise(d * .9, sd, sd) - .5)
                rib = 1 - abs(((an * ar / (2 * math.pi) + sd * .13) % 1) * 2 - 1)
                rr = R_ * (.68 + .55 * rib)
                if d < rr:
                    out = max(out, hh * (1 - d / rr) ** 1.1)
        return out
    mountain(a, alps, ["s1", "s1", "s2", "sn", "white"], 65, 100, .15, 6, 23, 120, 68, step=.02, keep=lambda x, y: y < 67)
    for y in range(66, H):                                        # sea: dark leads between the floes
        k = (y - 65) / 46
        for x in range(W):
            n = noise(x / (5 + 24 * k), y / (.9 + 2 * k), 5)
            a.set(x, y, "r" if y == 66 else "i1" if n < .34 else "sea" if n < .66 else "i2")

    def floe(cx, cy, rx, ry, seed, tall=2):
        pts = [(cx + rx * math.cos(t / 11 * 2 * math.pi) * (.76 + .34 * _h(t, seed, 2)), cy + ry * math.sin(t / 11 * 2 * math.pi) * (.8 + .3 * _h(t, seed, 3))) for t in range(11)]
        a.poly([(x + 1, y + tall + 1.5) for x, y in pts], "i1"); a.poly([(x, y + tall) for x, y in pts], "i2"); a.poly(pts, "white")
        for x, y in a.mask([(cx + (x - cx) * .86 + 1, cy + (y - cy) * .7 + ry * .22) for x, y in pts]):
            if noise(x / 9, y / 2, seed) > .42:
                a.set(x, y, "sn")
    for cx, cy, rx, ry, s, t in ((12, 69, 18, 1.2, 1, 1), (52, 70, 14, 1.2, 2, 1), (88, 69, 16, 1.2, 3, 1), (30, 74, 22, 2, 4, 1), (76, 76, 20, 2.2, 5, 1), (2, 81, 20, 3, 6, 2), (48, 84, 24, 3.6, 7, 2), (92, 88, 20, 3.4, 8, 2)):
        floe(cx, cy, rx, ry, s, t)
    # an iceberg with a blue shadow side
    b = rough(lerp([(22, 72), (27, 60), (33, 50), (39, 46), (44, 53), (50, 56), (56, 64), (62, 72)]), 1.2, 4, 5)
    for x, y in a.under(b, 73):
        if 22 <= x <= 62:
            side = x > 38 + (y - 46) * .25 + 3 * (noise(y / 3, 1, 4) - .5)
            a.set(x, y, "i2" if side and noise(x / 4, y / 6, 2) > .4 else "r" if side else "white" if y < b(x) + 9 else "sn")
    for x in range(20, 64):
        for y in range(73, 79):
            if noise(x / 3, y / .8, 3) > .45 and a.get(x, y) not in ("white", "sn"):
                a.set(x, y, "i3")
    # the ice cliff: it bulges towards us, and its left end curves back along the shore
    c = Cam(a, (0, 2.6, 0), 0, 150, 120, 72)
    front = lambda x: 19 + ((max(0, 3.0 - x) / 1.45) ** 2) + 1.2 * math.sin(x / 1.5) - max(0, x - 11) * .8
    ice_top = lambda x, z: 8.4 + 1.3 * math.sin(x / 1.7 + .6) + min(5, max(0, x - 1) * .5) - max(0, 3.4 - x) * .9 + (z - front(x)) * .25
    adit = R3.tunnel(7.2, 17.5, 3.0, 6.0, -.12, 14)
    mass = R3.union(R3.wall(front, ice_top, .55), R3.ball(1.0, .4, 19.8, 1.9, 2.0, 1.7), R3.ball(13.4, 1.0, 15.0, 1.9, 2.6, 1.8), R3.ball(7.3, 7.9, 18.7, 4.4, 1.2, 2.1))
    snowy = lambda x, y, z, lit: ("white" if noise(x * .8, z * .8, 6) > .3 else "sn") if lit else "i3" if noise(x, z, 3) > .4 else "i2"
    R3.render(c, R3.cut(mass, adit), rk, (3.6, 4.6, 3.6), 17, (-.60, .6, -.54), .36, snowy, .42, .22, far=42, near=5, rows=(0, 100), ambient=.05, tops_rag=.4, crack=.05,
              dark=lambda x, y, z: ("white" if y > ice_top(x, z) - .75 - .8 * noise(x * .9, 1, 5) else "sn") if y > ice_top(x, z) - 1.0 - 1.5 * noise(x * .9, 1, 5) else
              None if adit(x, y, z) > .5 or z < front(x) + .5 else
              ("i1" if noise(x * 1.6 + z, y * .7, 4) > .64 else "i0") if z < front(x) + 1.9 else ("i0" if noise(x * 1.3, y * .8, 9) > .66 else "c0"))
    for k in range(27):                                           # icicles hang from the real line of the arch
        th = math.pi * (.10 + .80 * k / 26)
        wx = 7.2 + 2.9 * math.cos(th)
        x0, y0, _ = c.to((wx, 3.0 + 2.9 * math.sin(th) + .15, front(wx) + .1))
        ln = (4 + 15 * _h(k, 1, 14) ** 1.5) * (.55 + .5 * math.sin(th))
        for j_ in range(int(ln)):
            w = 3 * (1 - j_ / ln)
            for q in range(int(w) + 1):
                a.set(x0 + q, y0 + j_ - 1, "mint" if q == 0 else "r" if q >= int(w) and w > 1 else "i3")
    # snowfield with blue hollows, and a path trodden to the mouth
    snow = rough(lerp([(48, 112), (74, 103), (104, 96), (140, 92), (214, 91), (240, 89)]), 1, 12, 7)
    for x in range(48, W):
        for y in range(int(snow(x)), H):
            k = (y - 92) / 20
            n = noise(x / (12 + 12 * k) + y / 9, y / 3.4, 9)
            a.set(x, y, "white" if y < snow(x) + 1.6 or n > .52 else "sn" if n > .34 else "s2" if n > .2 else "i3")
    for x, y in a.mask([(158, 97), (206, 97), (196, 103), (150, 104)]):
        a.set(x, y, "s1" if y < 99 else "s2" if (x + y) % 2 else a.get(x, y))
    for i in range(15):
        t = i / 14
        x, y = 176 - 46 * t ** 1.3 + (3 + 4 * t) * (1 if i % 2 else -1), 98 + 13 * t ** 1.2
        a.fill(a.ell(x, y, 1.2 + 1.5 * t, .7 + .7 * t), "s1"); a.set(x - 1, y - 1 - t, "r")

    def pine(x, yb, h, w, seed=1):
        """Snow-laden pine: boughs droop in tiers round the trunk, so each tier is a bowed skirt, not a flat fan."""
        a.rect(x - 1, yb - h * .12, max(2, w // 6), h * .14, "tr")
        n = max(4, int(h / 7))
        for k in range(n):
            t = (k + 1) / n
            yy, ww = yb - h + h * .9 * t, w * (.16 + .84 * t)
            hh = h / n * 1.75
            for i in range(int(-ww), int(ww) + 1):
                u = i / ww
                y0 = yy - hh * (1 - abs(u)) ** 1.1
                y1 = yy + 2.2 * math.sqrt(1 - u * u) * ww / 12 - 1.5 * abs(u) + 2.6 * (_h((x + i) // 2, k, seed) - .4)
                for y in range(int(y0), int(y1) + 1):
                    v = (y - y0) / max(1, y1 - y0)
                    side = u + .35 * (noise((x + i) / 2, y / 2, seed) - .5)
                    a.set(x + i, y, "tr" if v > .86 else "white" if side < -.05 and v < .72 else "sn" if side < .3 and v < .6 else "tr2" if side < .55 or v < .35 else "tr")
        for i in range(-int(w), int(w) + 1):
            a.set(x + i + 3, yb + 1, "s1"); a.set(x + i + 4, yb + 2, "s2")
    pine(96, 102, 24, 8, 3); pine(112, 105, 17, 6, 4); pine(218, 101, 22, 8, 5); pine(231, 107, 44, 15, 6)
    for x in range(0, 74):                                        # near drift, and a big pine cut by the frame
        t = 100 + x * .17 + 2 * math.sin(x / 8)
        for y in range(int(t), H):
            a.set(x, y, "white" if y < t + 3 else "sn" if noise(x / 9, y / 3, 2) > .35 else "s2")
    pine(13, 113, 74, 22, 8)
    for i in range(64):                                           # snow: small far flakes, a few large near ones
        x, y = int(_h(i, 1, 77) * W), int(_h(i, 2, 77) * 104)
        r = 0 if i % 4 else 1
        for dx in range(r + 1):
            for dy in range(r + 1):
                a.set(x + dx, y + dy, "white")
    return a


# ------------------------------------------------------------------ Tiksi Temple
def tiksi_temple():
    a = Art(dict(s0="8b9cde", s1="b4bdf6", s2="dedeff", sun="fff0bd", peach="ffdecd", white="ffffff", cl="eeeefa", cs="c5c5e6",
                 p0="525a7b", p1="7b7ba4", p2="a4a4c5", p3="cdcde0", p4="f0eef0", blue="5273bd", glow="8bcdf6"))
    hz = 46
    a.bands([(0, "s0"), (12, "s1"), (26, "s2"), (38, "peach")])
    sx, sy = 152, 36
    for x, y in a.ell(sx, sy, 27, 25):
        if (x + y) % 2:
            a.set(x, y, "peach")
    for x, y in a.ell(sx, sy, 20, 19):
        if a.get(x, y) == "peach" or (x + y) % 2:
            a.set(x, y, "sun")
    a.fill(a.ell(sx, sy, 15, 15), "sun"); a.fill(a.ell(sx, sy, 12, 12), "white")
    bank(a, 88, 20, 30, 3, "s2", "s2", None, 4); bank(a, 206, 14, 34, 3, "s2", "s2", None, 6); bank(a, 170, 27, 26, 2, "peach", "sun", None, 8)
    def tips(x, z):
        out = 0
        for cx, cz, R_, hh, ar, sd in ((-5.2, 15, 3.6, 3.6, 5, 3), (8.2, 16, 4.2, 4.6, 5, 6), (-9.5, 17, 3.6, 3.0, 4, 8), (5.2, 18, 3, 2.4, 4, 9)):
            d = math.hypot(x - cx, z - cz)
            an = math.atan2(z - cz, x - cx) + .9 * (noise(d * .9, sd, sd) - .5)
            rr = R_ * (.68 + .55 * (1 - abs(((an * ar / (2 * math.pi) + sd * .13) % 1) * 2 - 1)))
            if d < rr:
                out = max(out, hh * (1 - d / rr) ** 1.1)
        return out
    mountain(a, tips, ["s0", "s1", "cs", "s2"], 62, 100, .2, 6, 22, 120, 66, light=(.8, .3), step=.02, keep=lambda x, y: y < 66)
    # cloud sea: rows of heaped cloud, warm where the sun is, cold underneath
    a.fill({(x, y) for x in range(W) for y in range(60, H)}, "cl")
    rnd = random.Random(3)
    for row in range(5):
        y, r = 58 + row * 4.2 + row * row * .7, 5 + row * 2.6
        n = int(W / (r * 1.5)) + 2
        for i in range(n):
            cx, rr = (i + rnd.uniform(-.2, .7)) * W / (n - 1), r * rnd.uniform(.7, 1.35)
            for x, yy in a.ell(cx, y + rr * .3, rr * 1.4, rr * .85):
                u = (yy - y) / rr + (x - cx) / rr * (.35 if cx < sx else -.35) * -1
                warm = abs(x - sx) < 62 - row * 8 and u < -.18
                a.set(x, yy, ("sun" if row < 2 and abs(x - sx) < 30 else "white" if not warm or row > 2 else "sun" if (x + yy) % 2 else "white") if u < -.1 else
                      "cl" if u < .34 or (u < .5 and (x + yy) % 2) else "cs")
    c = Cam(a, (0, 2.35, 0), 0, 150, 138, hz)
    pillars = [(-3.3, 7.2, .52, 9, 0), (-3.3, 11.2, .52, 5.2, 0), (-3.3, 15.2, .52, 5.2, 0), (-3.3, 19.2, .52, 5.2, 0),
               (4.2, 8.6, .52, 2.2, 1), (4.2, 12.4, .52, 5.2, 0), (4.2, 16.2, .52, 1.3, 1), (4.2, 20, .52, 5.2, 0)]
    sdx, sdz = (sx - 138) / 150, 1.0
    zc, xc = 9.0, .4

    def shade(x, z):
        for px, pz, r, h, _ in pillars:
            t = (pz - z) / sdz
            if 0 < t < h * 2.4 and abs(x + sdx * t - px) < r * (1.05 - .02 * t):
                return True
        return False

    def floor(x, z, px):
        row = int(z / 1.15)
        lim = 5.5 + .5 * (_h(row, 1 if x > 0 else 2, 3) - .5)
        if not -lim + .6 < x < lim or z > 22.6 + .9 * _h(int(x * 1.1 + 40), 5, 1) or z < 1:
            return None
        u = x / 1.5 + (row % 2) * .5
        b = _h(int(math.floor(u)), row, 9)
        dz = z % 1.15
        glare = abs(x - sdx * (z - 0)) < .55 + .05 * z and noise(x * 1.5, z * 1.2, 4) > .32
        v = 3 if b > .25 else 2
        if b > .94:
            v = 1
        if glare:
            v = 4
        q, w = x - xc, z - zc                                       # the seal, cut into the stone
        d0, cut = math.hypot(q, w), 0
        if abs(d0 - 2.75) < .10 or abs(d0 - 2.45) < .05 or abs(d0 - 1.62) < .05:
            cut = 1
        for k in range(6):
            an = k * 2 * math.pi / 5
            cx, cz, R = (0, 0, .52) if k == 5 else (1.62 * math.sin(an), 1.62 * math.cos(an), .56)
            d = math.hypot(q - cx, w - cz)
            if d < R - .09:
                cut = 3 if d < R * .42 else 2
            elif d < R + .04:
                cut = 4
        s = shade(x, z)
        if cut:
            return {1: "p1" if not s else "p0", 2: "p4" if not s else "p2", 3: "glow", 4: "blue" if not s else "p0"}[cut]
        if dz < px * 1.4 or u % 1 < px * .8:
            v -= 1
        elif dz < px * 2.8:
            v = min(4, v + 1)
        if noise(x * 2.3, z * 2.3, 14) > .8:
            v -= 1
        return ("p1", "p1", "p2", "p3", "p4")[max(0, v - (1 if s else 0))] if not s else ("p0", "p0", "p1", "p1", "p2")[max(0, v)]
    c.ground(0, floor, 40, 50)

    def pillar(x, z, r, h, broken):
        def top(s):
            return h + (.55 * noise(s * 2.6, 1, int(z * 3)) - .1) * 1.2 if broken else h

        def skin(s, y, px):
            flute = math.sin(math.asin(max(-1, min(1, s))) * 9)
            edge = abs(s)
            # the sun is behind: bright rims, dusky middle
            v = 2 if edge < .6 else 3 if edge < .84 else 4
            if z > 14:
                v += 1
            if (s > 0) == (x < sdx * z) and edge > .5:
                v = 4 if edge > .72 else 3
            if flute > .55 and px * 5 < r:
                v += 1
            elif flute < -.6 and px * 5 < r:
                v -= 1
            if noise(s * 2 + x, y * 1.6, 7) > .76:
                v -= 1
            if broken and y > top(s) - px * 1.6:
                v = 4
            return ("p0", "p1", "p2", "p3", "p4")[max(0, min(4, v))]

        def band(dk):
            return lambda s, y, px: "p4" if s > .74 or (s < -.86) else "p3" if s > .5 else ("p1" if dk else "p2") if s > -.5 else ("p0" if dk else "p1")
        c.cyl(x, z, r, .55, top if broken else h, skin)
        c.cyl(x, z, r * 1.42, 0, .26, band(True), "p3"); c.cyl(x, z, r * 1.2, .26, .55, band(False), "p3")
        if not broken:
            c.cyl(x, z, r * 1.16, h - .5, h - .22, band(False)); c.box(x - r * 1.45, h - .22, z - r * 1.4, x + r * 1.45, h + .1, z + r * 1.4,
                  lambda s, t, px: "p2" if t > .2 else "p1", lambda s, t, px: "p1", lambda s, t, px: "p4")
    for p in sorted(pillars, key=lambda p: -p[1]):
        pillar(*p)
    beam = lambda s, t, px: "p2" if t > .62 else "p1" if t > .55 or s % 4 > px else "p0"             # a lintel still up on the left
    c.box(-3.9, 5.3, 10.6, -2.7, 6.1, 19.8, beam, None, lambda s, t, px: "p4" if t > .62 else "p0" if abs(t - .58) < px or s % 4 < px * 1.5 else "p3" if noise(s, t, 3) < .7 else "p2")
    # fallen drums, lying nearly side-on so the ends stay slivers
    c.tube((2.7, .38, 9.0), (4.6, .38, 9.5), .38, .38, ["p0", "p1", "p2", "p3", "p4"], (.35, .85))
    c.tube((2.1, .3, 11.0), (2.7, .3, 10.7), .32, .30, ["p0", "p1", "p2", "p3", "p4"], (.35, .85))
    for x, z, r in ((1.75, 5.9, .16), (2.0, 5.5, .10), (4.6, 5.8, .2), (-2.2, 7.1, .16), (-1.9, 6.6, .09), (3.2, 15.4, .3), (-2.4, 12, .2)):
        c.sphere((x, r * .8, z), r, ["p0", "p1", "p2", "p4"])
    for cx, cy, w, h, s in ((4, 112, 36, 10, 3), (234, 112, 34, 12, 5), (196, 115, 22, 6, 9)):              # cloud spilling over the edge
        bank(a, cx, cy, w, h, "cl", "white", "cl", s)
    return a
