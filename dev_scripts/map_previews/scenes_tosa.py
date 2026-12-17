"""Previews for the newer Tosa places: the marsh, Torrent's base, the control tower and the Desalination Plant."""
import math
import os

from kit import Art, H, W, _h, noise
from persp import Cam, blades
import rock3d as R3
from scenes_v2 import cumulus
from world import crate, drum, fbm, gable, haze, poly3, puff, sprite, sun, tree


MON = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "graphics", "pokemon")


def moongrove_marsh():
    """Swimming at the waterline, down a channel between mangroves, towards light in the mist."""
    a = Art(dict(l0="fffff0", l1="eef0d4", ha="d2dac4", hb="b0c0ae", hc="8ea498", g0="50685a", g1="6e8866", g2="98aa78", t0="5e5852", t1="80766a", t2="a89c88",
                 w0="4e6c68", w1="6c8c84", w2="98b0a2", w3="c6d4c0"))
    hz, vx = 60, 126
    c = Cam(a, (0, .62, 0), 0, 140, vx, hz)
    for y in range(H):                                            # the glow at the end of the channel
        for x in range(W):
            d = math.hypot((x - vx) / 1.35, (y - 40) * 1.1) + 9 * (noise(x / 13, y / 8, 3) - .5)
            for lim, k in ((15, "l0"), (30, "l1"), (58, "ha"), (999, "hb")):
                if d < lim or (d < lim + 4 and (x + y) % 2):
                    a.set(x, y, k); break
    lane = lambda z: .9 * math.sin(z / 5.5 + .4) * min(1, 14 / z)

    def tones(z):
        if z > 19:
            return ["hb", "hb", "ha"], ["hb", "hb", "ha"]
        if z > 12:
            return ["hc", "hc", "hb"], ["hc", "hc", "hb"]
        if z > 7.5:
            return ["g1", "g1", "g2"], ["t1", "t1", "t2"]
        return ["g0", "g1", "g2"], ["t0", "t1", "t2"]

    def mangrove(x, z, s, seed):
        lv, tr = tones(z)
        R = lambda k: _h(k, 3, seed)
        lean = (R(1) - .5) * .9 * s
        base = 1.25 * s
        c.tube((x, base * .8, z), (x + lean * .5, 2.6 * s, z), .17 * s, .14 * s, tr); c.tube((x + lean * .5, 2.6 * s, z), (x + lean, 4.6 * s, z), .14 * s, .10 * s, tr)
        n = 11
        for k in range(n):                                        # stilt roots: out, over and down into the water
            side = -1 if k % 2 else 1
            reach = side * (.35 + 1.5 * R(k + 10)) * s
            y0 = base * (.75 + .75 * R(k + 30)); dz = (R(k + 50) - .6) * .9 * s
            r = (.045 + .03 * R(k + 70)) * s
            pts = []
            for q in range(8):
                t = q / 7 * math.pi / 2
                pts.append((x + reach * math.sin(t) ** .8, (y0 + .1) * math.cos(t) ** .9 - .1, z + dz * q / 7))
            for p, q in zip(pts, pts[1:]):
                c.tube(p, q, r, r, tr)
            if R(k + 90) > .55:                                   # some fork on the way
                p = pts[4]; c.tube(p, (p[0] + side * .34 * s, -.1, p[2]), r * .8, r * .7, tr)
        for k in range(4):                                        # limbs, and roots let down from them
            an = (k - 1.5) * .75
            q = (x + lean + math.sin(an) * 1.9 * s, (4.1 + 1.0 * math.cos(an)) * s, z)
            c.tube((x + lean * .7, 3.2 * s, z), q, .08 * s, .05 * s, tr)
            if R(k + 120) > .35:
                c.path([(q[0] * .7 + x * .3, q[1] * .9, z), (q[0] * .7 + x * .3, (.2 + 1.6 * R(k + 130)) * s, z)], tr[0])
        for k in range(9):
            t = (k - 4) / 4
            puff(c, (x + lean + t * 2.3 * s, (4.7 - .9 * t * t + .5 * R(k + 140)) * s, z - .03 * k), (.62 + .25 * R(k + 150)) * s, lv, seed + k, 1.4)

    def veil(y0, y1, lim, sd, cols):
        """A sheet of mist: thick near the water, broken higher up."""
        for y in range(y0, y1):
            for x in range(W):
                v = noise(x / 30, y / 6, sd) * .7 + noise(x / 10, y / 3, sd + 1) * .3 + .22 * (y - y0) / max(1, y1 - y0) - .16 * min(1, abs(x - vx) / 110)
                if v > lim + .07 or (v > lim and (x + y) % 2):
                    a.set(x, y, cols)
    rows = [(27, 1.5), (23, 1.5), (19.5, 1.45), (16, 1.4), (13, 1.3), (10.4, 1.2), (8.2, 1.1), (6.4, 1.0), (4.7, .95)]
    for i, (z, s) in enumerate(rows):
        for side in (-1, 1):
            j = _h(i, side + 4, 6)
            mangrove(lane(z) + side * (1.75 + .9 * j + .035 * z), z + .5 * side * j, s, i * 7 + side + 2)
            if z > 12:
                mangrove(lane(z) + side * (5.2 + 1.6 * j), z + 1, s, i * 7 + side + 40)
            elif z > 6:
                mangrove(lane(z) + side * (4.2 + .8 * j), z + .8, s, i * 7 + side + 40)
        if z in (23, 16, 13):
            veil(34, hz + 1, .56, int(z), "l1" if z > 20 else "ha")
        if z == 10.4:
            veil(46, hz + 1, .62, 5, "ha")
    for k, (an, w) in enumerate(((-1.16, .07), (-.80, .13), (-.42, .09), (-.08, .10), (.28, .08), (.62, .14), (1.0, .08))):   # light fanning out through the leaves
        for y in range(6, hz + 18):
            for x in range(W):
                r = math.hypot(x - vx, y + 12)
                e = abs(math.atan2(x - vx, y + 12) - an * .95)
                if r > 26 and e < w * .5 and (x + y) % 2 and a.get(x, y) in ("hb", "hc", "g1", "g0", "t1", "t0", "g2", "t2"):
                    a.set(x, y, {"hb": "ha", "hc": "hb"}.get(a.get(x, y), "hc" if r > 70 else "hb"))
    snap = [row[:] for row in a.b]
    mir = dict(l0="l1", l1="w3", ha="w3", hb="w2", hc="w1", g0="w0", g1="w0", g2="w1", t0="w0", t1="w0", t2="w1")
    lv = dict(w0=0, w1=1, w2=2, w3=3, l1=4)
    val = [[lv[mir[snap[y][x]]] for x in range(W)] for y in range(hz)]
    for y in range(hz, H):                                        # the water we're in: murky, with soft reflections and long flat ripples
        e = y - hz + 1
        z = .62 * 140 / e
        for x in range(W):
            if c.z[y][x] < z:
                continue
            r = 3 + e // 8
            x2, y2 = x + 1.5 * math.sin(7 * math.log(z) + x / 50), hz - 2 - int(e * .9)
            got = [val[max(0, min(hz - 1, y2 + q))][max(0, min(W - 1, int(x2) + p))] for p in range(-r, r + 1, 2) for q in (-3, 0, 3)]
            v = sum(got) / len(got) - .25 - .010 * e
            rip = noise(x / (7 + e * .55), 9 * math.log(z) + 5, 8) - .5
            g = abs(x - vx - 9 * (noise(1, e / 7, 5) - .5)) / (9 + e * .62)      # the bright path towards the light
            v += 2.2 * rip + max(0, 1 - g) * (1.6 + 3.2 * rip)
            q = int(v); f = v - q
            if f > .80 and (x + y) % 2:
                q += 1
            a.set(x, y, ("w0", "w1", "w2", "w3", "l1")[max(0, min(4, q))])
    R3.tidy(a, {(x, y) for y in range(hz + 1, H) for x in range(W)}, 1)
    for cx, cy, rx in ((152, 102, 30),):  # rings spreading on the surface
        for q in (1, .5):
            for k in range(140):
                an = k / 140 * 2 * math.pi
                if noise(k / 9, q * 9, cx) > .34:
                    a.set(cx + rx * q * math.cos(an), cy + rx * q * .22 * math.sin(an), "w3" if math.sin(an) < .2 else "w0")
    lf = ["g0", "g1", "g2"]
    for k, (x, y, r) in enumerate(((-4, -3, 14), (16, -6, 13), (36, -9, 12), (204, -9, 13), (224, -5, 14), (242, 0, 15), (238, 16, 9), (2, 15, 8))):      # leaves close overhead
        puff(c, ((x - vx) * 2 / 140, .62 - (y - hz) * 2 / 140, 2), r * 2 / 140, lf, k + 60, 1.3)
    for x, y0, ln in ((27, 4, 26), (31, 2, 17), (212, 4, 30), (218, 6, 19)):
        for q in range(ln):
            a.set(x + round(1.3 * math.sin(q / 6 + x)), y0 + q, "g0" if q % 5 else "g1")
    for cx, cy, rx, ry, sd in ((30, 53, 46, 8, 1), (84, 60, 36, 5, 2), (196, 56, 50, 8, 3), (150, 62, 26, 3.4, 4), (232, 45, 30, 6, 5), (2, 41, 30, 6, 6)):   # banks of mist drifting over the water
        for y in range(int(cy - ry * 2), int(cy + ry * 2)):
            for x in range(int(cx - rx * 1.5), int(cx + rx * 1.5)):
                v = 1 - math.hypot((x - cx) / rx, (y - cy) / ry) + 1.5 * (noise(x / 13, y / 4.5, sd + 20) - .5)
                if v > .80 or (v > .34 and (x + y) % 2) or (v > .04 and x % 2 == 0 and y % 2 == 0):
                    if 0 <= x < W:
                        a.set(x, y, "hb" if abs(x - vx) > 88 + 16 * noise(x / 9, y / 4, 5) else "ha")
    return a


def hidden_base():
    """Under the Cargo Terminal, lights down: stolen Pokemon in cages, and a door standing open on the lift."""
    a = Art(dict(k="363c56", k1="444c68", f0="566080", f1="6c7894", f2="8894ac", f3="acb8cc", white="f4f8ff", haz="dcbc6c", c0="6c5450", c1="947460", c2="c0a07c",
                 b0="4c70a8", b1="84acd0", org="b87058", pad="b4ecf0"))
    c = Cam(a, (-.6, 1.75, 0), .16, 138, 120, 46)
    X0, X1, Z1, CE = -5.4, 7.6, 15.5, 4.2
    pads = ((1.2, 9.6), (4.9, 12.6))
    dith = lambda v, x, y, lo, hi: hi if v > .58 or (v > .42 and (x + y) % 2) else lo

    def floor(x, z, px):
        g = (x / 1.1) % 1 < px * 1.1 or (z / 1.1) % 1 < px * 2.2
        sx, sy, _ = c.to((x, 0, z)); sx, sy = int(sx + .01), int(sy + .01)
        for cx, cz in pads:
            d = math.hypot(x - cx, z - cz)
            if d < .62:
                return "white" if d < .3 else "pad" if d < .52 else "f3"
            if d < .74:
                return "k"
            if d < 1.5 and not g:
                return dith(1.35 - d, sx, sy, "f0", "b0")
        beam = abs(x - 2.9 + (Z1 - z) * .16) - (.95 + (Z1 - z) * .07)   # light from the door falls across the floor
        v = .5 - beam * 1.1 - max(0, 9 - z) * .05
        if beam < .45 and z > 5.4:
            if g:
                return "f0"
            return dith(v, sx, sy, "f1" if beam < .1 else "f0", "f2" if z > 8 else "f1")
        if g:
            return "k"
        return dith(noise(x / 2.2, z / 2.2, 6) + (z - 8) * .02, sx, sy, "k1", "f0")
    c.ground(0, floor, 40)

    def wall(lit, mid, dk):
        def p(s, t, px):
            if t < .35 or t > CE - .5:
                return dk
            if 1.65 < t < 2.0:
                return "b0" if abs(t - 1.82) < .07 else mid
            if s % 1.5 < px * 1.4:
                return dk
            if s % 1.5 < px * 2.8:
                return lit
            for u in (.18, 1.32):                                 # rivets
                if abs(s % 1.5 - u) < px * .8 and min(abs(t - .6), abs(t - 1.45), abs(t - 2.2), abs(t - 3.4)) < px * .8:
                    return lit
            return lit if t > 2.6 and noise(s, t, 4) > .75 else mid
        return p
    c.quad((X0, 0, Z1), (0, 0, -Z1 + .4), (0, CE, 0), wall("f0", "k1", "k"))
    c.quad((X1, 0, 2), (0, 0, Z1 - 2), (0, CE, 0), wall("f1", "f0", "k"))

    def back(s, t, px):
        x = X0 + s
        if 1.0 < x < 5.2 and t < 3.25:
            if x < 1.35 or x > 4.85 or t > 2.9:
                return "haz" if ((x + t) * 1.5) % 1 > .5 else "k"
            if x < 2.05 or x > 3.95:
                e = x - 1.35 if x < 2.05 else x - 3.95
                return "f3" if e < .08 else "k1" if (t * 1.5) % 1 < .12 else "f1"
            if 1.9 < t < 2.5 and abs(x - 3.0) < .55:
                return "white"
            return "f3" if t > 1.2 and abs(x - 3) < .8 else "b1" if t > .5 else "f2"
        if -4.4 < x < -.4 and 1.45 < t < 2.75:
            u, v = (x + 4.4) % 1.34, t - 1.45
            if u < .08 or u > 1.24 or v < .08 or v > 1.2:
                return "k"
            n = int((x + 4.4) / 1.34)
            if n == 1:
                return "pad" if abs(math.hypot(u - .66, v - .64) - .40) < .05 or abs(u - .66) < .03 else "b0"
            return "pad" if abs(v - .64 - .28 * math.sin(u * 7 + n * 2)) < .06 else "b0"
        near = abs(x - 3.1) < 3.6
        return wall("f2" if near else "f0", "f1" if near else "f0", "k1")(s, t, px)
    c.quad((X0, 0, Z1), (X1 - X0, 0, 0), (0, CE, 0), back)

    def ceiling(s, t, px):
        x, z = X0 + s, t
        if z % 3.4 < .34:
            return "f0" if z % 3.4 < .1 else "k1"
        if abs(x - 1.2) < .34 and z % 3.4 > .9 and z % 3.4 < 2.9:
            return ("white" if 10 < z < 14 else "k1") if abs(x - 1.2) < .24 else "f0"     # only one strip still works
        return "k1" if abs(x - 1.2) < 1.5 and z > 10 else "k"
    c.quad((X0, CE, .1), (X1 - X0, 0, 0), (0, 0, Z1), ceiling)
    tb = ["k", "k1", "f0", "f1"]
    c.tube((X1 - .5, 3.7, 2.2), (X1 - .5, 3.7, Z1), .20, .20, tb); c.tube((X1 - 1.0, 3.9, 2.2), (X1 - 1.0, 3.9, Z1), .12, .12, ["c0", "org", "c2"])
    for x, z in pads:                                             # a thin column of light over each warp panel
        sx, y0, d = c.to((x, 0, z)); _, y1, _ = c.to((x, 2.0, z)); r = .46 * c.f / d
        for y in range(int(y1), int(y0)):
            t = (y0 - y) / (y0 - y1)
            for q in range(int(-r), int(r) + 1):
                if (t < .40 and (q + y) % 2) or (.40 <= t < .75 and q % 2 == 0 and y % 2 == 0) or (t >= .75 and q % 4 == 0 and y % 4 == 0):
                    c.put(sx + q, y, d - .2, "pad")
    for x, z, s, y in ((-4.9, 13.0, 1.4, 0), (-3.3, 13.6, 1.2, 0), (-4.7, 13.2, 1.1, 1.4), (5.6, 14.0, 1.2, 0)):
        crate(c, x, z, s, y, "c1", "c2", "c0")

    def shade(rgb, lit):
        """A sprite's colour, seen in the dark of a cage."""
        r, g, b = (v * lit for v in rgb)
        warm = r > b * 1.35
        pool = ("k", "c0", "c1", "c2") if warm else ("k", "b0", "b1") if b > r * 1.35 else ("k", "k1", "f0", "f1", "f2", "f3")
        return min(pool, key=lambda q: sum(((a.pal[q][i] - v) * w) ** 2 for i, (v, w) in enumerate(((r, 1), (g, 1.4), (b, .8)))))

    def cage(x, z, w, h, d, mon=None, lit=.8, size=64, flip=False, dy=0, dx=0, eyes=(), dark=False, bars=0, k_=1):
        """An iron cage: dark inside, whoever is in it, then bars with one lit edge."""
        fr = .13
        def back_bars(s, t, px):
            if dark:                                               # a little light behind, so the shape shows
                return "k1" if t > h * .84 or t < .2 else "f0"
            return "k1" if s % .42 < .07 else "k"
        c.quad((x, 0, z + d), (w, 0, 0), (0, h, 0), back_bars)
        c.quad((x + w, 0, z), (0, 0, d), (0, h, 0), lambda s, t, px: ("k1" if t > h * .84 or t < .2 else "f0") if dark else "k1" if s % .42 < .10 else "k")
        c.quad((x, 0, z + d), (0, 0, -d), (0, h, 0), lambda s, t, px: "k1" if s % .42 < .10 else "k")
        c.quad((x, .05, z), (w, 0, 0), (0, 0, d), lambda s, t, px: "c0" if noise(s * 4, t * 9, 4) > .46 else "k1")       # straw
        x0, y0, deep = c.to((x + w / 2, .12, z + d * .45))
        if mon:
            art, pal = mon
            sp = sprite(os.path.join(MON, art), os.path.join(MON, pal) if pal else None, size)
            rows = [k for k in range(size) if any(sp[k])]; cols = [k for k in range(size) if any(sp[q][k] for q in range(size))]
            foot, mid = max(rows), (min(cols) + max(cols)) // 2
            for yy in range(size):
                for xx in range(size):
                    v = sp[yy][size - 1 - xx if flip else xx]
                    if v:
                        m = size - 1 - mid if flip else mid
                        bright = v[0] + v[1] + v[2] > 690 and yy < (min(rows) + foot) / 2 + 4
                        c.put(x0 + (xx - m) * k_ + dx, y0 + (yy - foot) * k_ + dy, deep, "k" if dark else "f3" if bright else shade(v, lit))
        for ex, ey in eyes:
            for q in (-2, 2):
                [c.put(x0 + ex + q + u, y0 + ey + w_, z - .1, "pad") for u in (0, 1) for w_ in (0, 1) if u + w_ < 2]
        bar = lambda s, t, px: "f3" if s < .035 + px * .3 else "f1" if s < .075 else "f0"
        n = bars or max(4, int(w / .40))
        for k in range(1, n):
            c.quad((x + w * k / n - .05, fr, z), (.11, 0, 0), (0, h - 2 * fr, 0), bar)
        m = max(2, int(d / .5))
        for k in range(1, m):
            for xx in (x, x + w):
                c.quad((xx, fr, z + d * k / m), (0, 0, .10), (0, h - 2 * fr, 0), lambda s, t, px: "f0")
        rail = lambda s, t, px: "f3" if t > fr * .62 else "f1" if t > fr * .25 else "k1"
        for yy in (0, h - fr):
            c.quad((x, yy, z - .02), (w, 0, 0), (0, fr, 0), rail)
            c.quad((x + w, yy, z - .02), (0, 0, d), (0, fr, 0), lambda s, t, px: "f0")
        for xx in (x, x + w - fr):
            c.quad((xx, 0, z - .03), (fr, 0, 0), (0, h, 0), lambda s, t, px: "f3" if s < .04 else "f1")
        c.quad((x, h, z - .02), (w, 0, 0), (0, 0, d), lambda s, t, px: "f2" if min(s, w - s, t, d - t) < .10 else "k1" if s % .34 < .09 else "f0")
        lx, ly, _ = c.to((x + w * .72, h * .48, z - .05))            # padlock
        for yy in range(4):
            for xx in range(4):
                c.put(lx + xx, ly + yy, z - .06, "haz" if yy > 0 else "f2")
    cage(-3.35, 5.0, 1.85, 1.75, 1.5, ("eevee/anim_front.png", "eevee/normal.pal"), .80)
    cage(-2.15, 9.4, 1.5, 1.4, 1.3, None, 1, 32, eyes=((1, -8),))
    cage(4.15, 7.2, 1.9, 1.7, 1.5, ("mudkip/icon.png", "icon_palettes/pal0.pal"), .85, 32, True, dark=True, bars=5, k_=1, dx=4)
    cage(4.45, 9.8, 1.6, 1.45, 1.3, None, 1, 32, eyes=((-2, -7),))
    for x, z, p in ((-.6, 13.6, ("k1", "b0", "b1")), (-.0, 14.0, ("c0", "org", "c2"))):
        c.cyl(x, z, .33, 0, 1.0, lambda s, y, px: "k" if abs(y - .34) < .03 or abs(y - .68) < .03 else p[2] if -.7 < s < -.4 else p[1] if s < .2 else p[0], p[1])
    for y in range(H):                                            # a bulkhead close on the right, as in the old hideouts
        for x in range(216 - (3 if y < 8 else 0), W):
            u = x - 216
            a.set(x, y, "f1" if u < 1 else "k" if u < 3 else "f0" if u < 5 else "k" if u == 5 else "k1")
    for y in (10, 52, 94):
        a.fill(a.ell(230, y, 2, 2), "f0"); a.fill(a.ell(230, y, .8, .8), "k")
        a.rect(222, y + 20, 18, 1, "k")
    for y in range(26, 44):                                       # a Torrent wave, stencilled
        for x in range(222, 240):
            v = y - 35 - 3.2 * math.sin((x - 222) / 2.6)
            if abs(v) < 1.7 or abs(v - 6) < 1.2:
                a.set(x, y, "b0")
    return a


def control_tower():
    a = Art(dict(s1="84a4e0", s2="b4c8f0", s3="ffe0c8", s4="fff0b8", white="ffffff", k0="8484a4", k1="b0b0c8", k2="dcdce8", gl0="5078a8", gl1="8cc4dc",
                 tar="78789a", red="e06858", g0="78ac70", g1="a8cc80", lamp="ffe070"))
    hz = 84
    a.bands([(0, "s1"), (22, "s2"), (46, "s3"), (66, "s4")])
    cumulus(a, 206, 76, 46, 20, ["s3", "s4", "white"], 4); cumulus(a, 20, 78, 34, 14, ["s3", "s4", "white"], 8); cumulus(a, 22, 38, 34, 11, ["s2", "s3", "white"], 3)
    sun(a, 128, 70, 9, "white", "s4")
    c = Cam(a, (0, 1.5, 0), 0, 150, 120, hz)
    for k in range(60):
        puff(c, (-70 + k * 2.4, .6, 96), 2.6 + 1.6 * _h(k, 1, 3), ["g0", "g0", "g1"], k)
    way = lambda z: 5.2 + (z - 6) * .02                            # the runway heads for the sun
    vxr = lambda z: 2.2 + (z - 4) * .02

    def field(x, z, px):
        u = x - vxr(z)
        if abs(u) < 3.0:
            if abs(abs(u) - 2.72) < .09 + px * .5:
                return "white"
            if abs(u) < .10 + px * .5 and z % 5.2 < 3:
                return "white"
            if z < 26 and 24 < z and abs(u) % .7 < .4:
                return "white"
            return "k0" if noise(x * 1.4, z / 4, 3) > .70 else "tar"
        if abs(u) < 3.35:
            return "k1"
        if x < -2.2 and 14 < z < 30:                               # the apron
            return "k1" if noise(x, z / 2, 3) > .36 else "k2"
        return "g1" if fbm(x / 3, z / 5, 6) > .48 else "g0"
    c.ground(0, field, 120)
    for k in range(12):                                           # edge lights
        z = 5 + k * 2.6 + k * k * .16
        for s in (-3.2, 3.2):
            x, y, d = c.to((vxr(z) + s, .18, z))
            for p in a.ell(x, y, 3.2 * 10 / d, 3.2 * 10 / d):
                if sum(p) % 2 and d < 24:
                    a.set(*p, "s4")
            c.put(x, y, d - .5, "lamp"); c.put(x + 1, y, d - .5, "white"); c.put(x, y + 1, d - .5, "k0")

    def term(s, t, px):                                           # the terminal, low behind the tower
        if t > 2.6:
            return "white"
        if .9 < t < 2.0:
            return "k1" if s % 1.2 < .14 else "gl1" if (s + t) % 3 < 1.2 else "gl0"
        return "k2"
    c.box(-19, 0, 31, -5.4, 2.9, 37, term, None, lambda s, t, px: "k0", lambda s, t, px: "white")
    c.box(-27, 0, 30, -19.5, 4.2, 38, lambda s, t, px: "red" if 3.5 < t < 3.85 else "lamp" if t < 2.6 and s % 2.4 > .5 and (t * 3) % 1 > .2 else "k1" if t < 2.6 else "k2", None, lambda s, t, px: "k0", lambda s, t, px: "white")
    TX, TZ = -4.9, 15.6

    def shaft(k, j, s, t, px):
        base = "k2" if k < -.1 else "k1" if k < .75 else "k0"
        dk = {"k2": "k1", "k1": "k0", "k0": "tar"}[base]
        if j == 1 and (int(s / px) + int(t / px)) % 2 and (s > .42 if k < .75 else s < .2):
            base = dk
        if j == 1:
            return dk if (t % 1.1) < px * 1.3 or s < px else "gl0" if abs(s - .34) < .1 and t % 1.1 > .35 and t % 1.1 < .8 and -.5 < k < .5 else base
        return base if j != 2 else dk
    rings = [(0, 1.15), (.5, 1.0), (6.1, .84), (6.7, 1.55), (6.95, 1.55)]
    drum(c, TX, TZ, rings, shaft)

    def cab(k, j, s, t, px):
        if j == 0:
            if s < .07 or t < .06:
                return "white"
            v = s * .9 - t * .5 + k * .7
            return "s4" if abs(v - .1) < .10 else "gl1" if k < .1 or abs(v - .42) < .08 else "gl0"
        return ("white" if k < .1 else "k2") if j == 1 else "k1"
    drum(c, TX, TZ, [(6.95, 1.22), (8.15, 1.66), (8.45, 1.78), (8.5, .4)], cab)
    for k in range(17):                                           # the gallery rail
        an = math.pi + math.pi * k / 16
        p = (TX + 1.5 * math.cos(an), 6.95, TZ + 1.5 * math.sin(an))
        c.path([p, (p[0], 7.3, p[2])], "k0")
    c.path([(TX + 1.5 * math.cos(math.pi + math.pi * k / 16), 7.32, TZ + 1.5 * math.sin(math.pi + math.pi * k / 16)) for k in range(17)], "white")
    c.tube((TX, 8.4, TZ), (TX, 9.0, TZ), .10, .10, ["k0", "k1", "k2"])
    c.box(TX - .95, 9.0, TZ - .1, TX + .95, 9.34, TZ + .1, lambda s, t, px: "red" if t > .24 or t < .07 else "white", None, lambda s, t, px: "red")
    c.path([(TX + .9, 8.5, TZ), (TX + .9, 9.9, TZ)], "k0"); c.sphere((TX + .9, 9.9, TZ), .08, ["red", "red"])
    c.box(TX - 1.9, 0, TZ - 1.5, TX + 2.1, 1.05, TZ + 1.2, lambda s, t, px: "white" if t > .92 else "gl0" if .35 < t < .72 and s % .8 > .2 else "k2", lambda s, t, px: "white", lambda s, t, px: "k0", lambda s, t, px: "k2")

    # an airliner just off the ground, climbing away to the right
    wh = ["k0", "k1", "k2", "white", "white"]
    O = (4.6, 6.3, 17.5); d = (.86, .27, .43)
    P = lambda t, u=0, s=0: (O[0] + d[0] * t + s * .42, O[1] + d[1] * t + u, O[2] + d[2] * t - s * .90)
    poly3(c, [P(-.1, .1, -.2), P(.9, .1, -.2), P(-.5, 1.1, -3.0), P(-.95, 1.1, -3.0)], "k1")
    c.tube(P(-2.5, .12), P(-1.3), .11, .34, wh); c.tube(P(-1.3), P(1.7), .34, .34, wh); c.tube(P(1.7), P(2.45, -.06), .34, .12, wh)
    poly3(c, [P(-2.5, .15), P(-1.6, .25), P(-2.2, 1.35), P(-2.65, 1.35)], lambda s, t, px: "red" if t > .3 else "white", -.4)
    poly3(c, [P(-2.45, .1, .05), P(-1.9, .1, .05), P(-2.35, .15, .95), P(-2.65, .15, .95)], "k2", -.5)
    poly3(c, [P(-.3, -.20, .2), P(1.1, -.16, .2), P(-1.0, -.95, 3.0), P(-1.6, -.95, 3.0)], lambda s, t, px: "red" if t > 2.1 else "k2" if s < .75 else "white", -.5)
    c.tube(P(.1, -.38, .95), P(.75, -.36, .95), .15, .17, ["k0", "k0", "k1", "k2"])
    for k in range(11):
        x, y, z = c.to(P(-1.2 + k * .27, .10, .33)); c.put(x, y, z - 1, "gl0")
    x, y, z = c.to(P(2.1, .10, .22)); c.put(x, y, z - 1, "gl0"); c.put(x + 1, y, z - 1, "gl0")
    blades(a, -4, 60, 114, 12, lambda x: .4 - x / 120, ["g0", "g0", "g1"], 4, 40); blades(a, 216, 244, 114, 10, 0, ["g0", "g0", "g1"], 6, 16)
    return a


def desalination_plant():
    """The plant from the yard wall: basins, brick boiler house, stacks and the sea pipes, in late light from the left."""
    a = Art(dict(s1="94c4ec", haze="d8ecf8", white="ffffff", sea="5a88c0", pw="84bce0", r0="8c5c50", r1="b87c60", r2="dcac88", red="d06860",
                 c0="78809c", c1="9ca4b8", c2="bcc4d0", c3="dce4ec", g0="649c6c", g1="98c47c"))
    a.bands([(0, "s1"), (30, "haze")])
    cumulus(a, 30, 40, 42, 17, ["haze", "white", "white"], 5); cumulus(a, 218, 42, 36, 13, ["haze", "white", "white"], 9)
    hz = 41
    c = Cam(a, (0, 5.2, 0), -.30, 142, 120, hz)
    for y in range(hz, 60):
        for x in range(W):
            n = noise(x / (4 + (y - hz) * 1.3), y / 1.05, 4)
            a.set(x, y, "white" if n > .80 else "pw" if n > .56 else "sea")
    halls = [(-8.4, 24.5, 4.0, 32, 4.6, 2.6), (-21.6, 27, -11.4, 34, 4.2, 2.3)]

    def shadow(x, z):
        """Cast on the yard, away from the sun: to the right of every wall and a little towards us."""
        for x0, z0, x1, z1, h, rh in halls:
            if x0 - .2 < x < x1 + 2.6 and z0 - 1.5 < z < z1 and (x > x1 - .2 or z < z0 + .2) and z0 - z < 1.5 * min(1, (x - x0) / 1.2) and (x < x1 + .4 or x - x1 < 2.6 - max(0, z0 - z)):
                return True
        for cx, cz in ((7.4, 24.4), (7.4, 29)):
            if 0 < x - cx < 3.4 and abs(z - cz + .5) < 1.4:
                return True
        return False

    def yard(x, z, px):
        shore = 46 + 5 * noise(x / 9, 1, 3) - max(0, -x - 14) * .5
        if z > shore:
            return None
        if z > shore - 1.2:
            return "white" if z > shore - .3 else "r2"
        X, Y, _ = c.to((x, 0, z)); odd = (int(X + .01) + int(Y + .01)) % 2
        sh = shadow(x, z)
        if -19 < x < 12.4 and z < 35:
            if x > 12.1 or x < -18.7:
                return "c3"
            if -8.2 < x < 3.8 and 21.9 < z < 22.9 and not sh:       # warning hatch before the boiler house
                return "r2" if ((x + z) * 1.1) % 1 > .5 else "c0"
            if (x % 4.2) < px * 1.2 or (z % 4.2) < px * 2.4:
                return "c0" if sh else "c1"
            if sh:
                return "c0" if odd or noise(x, z, 3) < .5 else "c1"
            n = fbm(x / 2.4, z / 2.4, 5)
            if noise(x * 1.6, z * 1.2, 11) > .84:                  # damp patches and stains
                return "c1" if odd else "c2"
            return "c3" if n > .62 else "c3" if n > .52 and odd else "c2"
        n = fbm(x / 3, z / 3, 6)
        if sh:
            return "g0"
        return "g1" if n > .50 or (n > .42 and odd) else "g0"
    c.ground(0, yard, 90)
    for k in range(16):
        x, z = 13.4 + 2.4 * _h(k, 2, 4) + (k % 3) * 1.6, 38 - k * 1.5
        tree(c, x, z, 4.4, ["g0", "g0", "g1"], ["r0", "r0", "r1"], k)
    for k in range(34):                                           # the back fence
        x = -20 + k
        c.path([(x, 0, 36), (x, 1.5, 36)], "c1")
    c.path([(-20, 1.5, 36), (13, 1.5, 36)], "c2"); c.path([(-20, .8, 36), (13, .8, 36)], "c2")

    def hall(x0, z0, x1, z1, h, rh, t, doors, vents):
        dk, md, lt, hi = t
        grain = lambda s, u, sd: noise(s * .8, u * 3.2, sd)

        def front(s, u, px):
            for d in doors:
                if d - .16 < s < d + 1.66 and u < 2.46:
                    if d < s < d + 1.5 and u < 2.3:
                        return "c0" if u > 2.3 - .3 or (u * 3) % 1 < .25 else dk if dk != "c1" else "c1"
                    return hi if s < d or u > 2.3 else dk
            if 3.0 < u < 3.8 and .5 < s % 2.2 < 1.9 and 0 < int(s / 2.2) * 2.2 + .5 and s < x1 - x0 - .4:
                q, v = s % 2.2, u - 3.0
                if q < .62 or q > 1.78 or v < .12 or v > .70:
                    return hi if q < .62 or v > .70 else dk
                if abs(q - 1.2) < .05:
                    return "c3"
                return "haze" if q + v < 1.25 else "sea" if q > 1.2 else "pw"
            if u > h - .45:                                       # shade under the eaves
                return dk
            if s < .28 or s > x1 - x0 - .28:
                return lt if s < .28 else dk
            if u < .34:
                return dk if u > .26 else md
            if u % .72 < px * 1.1:
                return dk
            g = grain(s, u, 4)
            if .34 < u < 1.4 and noise(s * 2.2, 1, 7) > .62 + .2 * u:     # rising damp
                return dk if (int(s / px) + int(u / px)) % 2 else md
            return lt if g > .66 or (g > .56 and (int(s / px) + int(u / px)) % 2) else md

        def end(s, u, px):
            if u % .72 < px * 1.1 or u > h + rh * .62 and abs(s - (z1 - z0) / 2) > .9:
                return dk
            if 1.0 < u - h + .7 < 1.9 and abs(s - (z1 - z0) / 2) < .7:
                return "c0"
            return dk if (int(s / px) + int(u / px)) % 2 else md

        def roof(s, u, px):
            L = math.hypot((z1 - z0) / 2 + .3, rh)
            if u < .16:
                return hi
            if u > L - .22:
                return hi
            if s % .9 < max(.13, px * .9):
                return md
            if s % .9 < max(.13, px * .9) * 2.1:
                return hi
            v = u / L + .35 * (noise(s / 1.3, u, 9) - .5)
            return lt if v > .55 or (v > .30 and (int(s / px) + int(u / px)) % 2) else md if v < .12 else lt
        gable(c, x0, z0, x1, z1, 0, h, rh, front, end, roof)
        zm = (z0 + z1) / 2
        for vx_ in vents:                                         # ridge ventilators
            c.box(x0 + vx_, h + rh * .55, zm - 1.3, x0 + vx_ + 1.3, h + rh + .75, zm + .4, lambda s, u, px: "c0" if .25 < s < 1.05 and (u * 3) % 1 < .55 else lt, None, lambda s, u, px: dk, lambda s, u, px: hi)

    def stack(s, y, px):
        band = 8.7 < y < 10.2 or 5.6 < y < 7.2
        t = 0 if s < -.72 else 3 if s < -.30 else 2 if s < .30 else 1 if s < .72 else 0
        X = int((s + 2) * .95 / px) + int(y / px)
        if abs(s - .28) < .10 and X % 2 and not band:
            t = 1
        if .02 < s < .24:                                         # the ladder
            return "c0" if s < .05 or s > .20 or y % .5 < px * 1.1 else (("r1" if band else "c2"))
        if band:
            return ("r0", "r0", "red", "red" if s > -.55 else "r2")[t]
        return ("c1", "c1", "c3", "white")[t]
    for x in (-5.2, 1.0):
        c.cyl(x, 33.5, 1.0, 0, 12.0, stack, "c0")
        c.cyl(x, 33.5, 1.14, 11.6, 12.1, lambda s, y, px: "white" if s < -.2 else "c2" if s < .5 else "c0", "c0")
    for x in (-5.2, 1.0):
        X, Y, _ = c.to((x, 12.3, 33.5))
        for k in range(10):
            t = k / 9; cx, cy, rx, ry = X + 26 * t ** 1.3 + 2, Y - 3 - 13 * t ** .8, 3 + 5 * t, 2.4 + 2.8 * t
            for p in a.ell(cx, cy, rx, ry):
                if c.z[min(H - 1, max(0, p[1]))][min(W - 1, p[0])] > 1e8:
                    u = (p[0] - cx) / rx * .5 + (p[1] - cy) / ry
                    a.set(*p, "white" if u < .15 else "haze" if u < .55 or sum(p) % 2 else "c3")
    hall(*halls[0], ("r0", "r1", "r2", "r2"), (2.4, 8.2), (2.0, 8.4))
    hall(*halls[1], ("c1", "c2", "c3", "white"), (4.6,), (2.2, 6.8))
    for z in (29, 24.4):                                          # holding tanks with a level glass and a rail on top
        def tank(s, y, px):
            q = y + .14 * math.sqrt(max(0, 1 - s * s)); X = int((s + 2) * 1.45 / px) + int(y / px)
            if 1.35 < q < 2.2:
                return "haze" if -.62 < s < -.44 else "pw" if s < .2 or (s < .42 and X % 2) else "sea"
            if abs(q - 1.28) < .07 or abs(q - 2.27) < .07 or abs(q - 3.3) < .05:
                return "c0"
            return "c2" if s < -.80 else "white" if s < -.34 else "c3" if s < .16 or (s < .36 and X % 2) else "c2" if s < .62 else "c1"
        c.cyl(7.4, z, 1.5, 0, 3.6, tank, "c3")
        for k in range(13):
            an = 2 * math.pi * k / 12; p = (7.4 + 1.4 * math.cos(an), 3.6, z + 1.4 * math.sin(an)); c.path([p, (p[0], 4.2, p[2])], "c0")
        c.path([(7.4 + 1.4 * math.cos(2 * math.pi * k / 20), 4.2, z + 1.4 * math.sin(2 * math.pi * k / 20)) for k in range(21)], "c1")
    c.box(9.9, 0, 25, 12.2, 2.6, 30, lambda s, t, px: "white" if t > 2.3 else ("haze" if (s + t) % 1 < .4 else "sea") if 1.1 < t < 1.9 and .25 < s % 1.1 < .95 else "r2" if .86 < t < .98 else "c2", lambda s, t, px: "c3", None, lambda s, t, px: "c2")

    def basin(x0, z0, x1, z1, cols):
        """A sunken tank: kerb, shaded inner walls, water below the rim."""
        wl = -.42
        for y in range(H):
            for x in range(W):
                dd = c.ray(x, y)
                if dd[1] >= 0:
                    continue
                t = -c.pos[1] / dd[1]
                if abs(t - c.z[y][x]) > .01:
                    continue
                wx, wz = c.pos[0] + dd[0] * t, c.pos[2] + dd[2] * t
                if x0 < wx < x1 and z0 < wz < z1:
                    t2 = (wl - c.pos[1]) / dd[1]; qx, qz = c.pos[0] + dd[0] * t2, c.pos[2] + dd[2] * t2
                    if qz > z1 or qx < x0 or qx > x1:
                        a.set(x, y, "c0" if qz > z1 and (x + y) % 2 else "c1" if qz > z1 or qx > x1 else "c0")
                        continue
                    n = noise(qx * .9 + qz * .35, qz * 1.5, 7)
                    k = cols[2] if n > .74 else cols[1] if n > .46 or (n > .38 and (x + y) % 2) else cols[0]
                    if qx < x0 + .9 and (qx < x0 + .55 or (x + y) % 2):    # the left wall's shadow on the water
                        k = cols[0]
                    a.set(x, y, k)
                elif x0 - .55 < wx < x1 + .55 and z0 - .55 < wz < z1 + .55:
                    a.set(x, y, "white")
        c.quad((x0 - .55, -.3, z0 - .56), (x1 - x0 + 1.1, 0, 0), (0, .3, 0), lambda s, t, px: "c0", -.3)
        cor = [(x0 - .4, z0 - .4), (x1 + .4, z0 - .4), (x1 + .4, z1 + .4), (x0 - .4, z1 + .4)]
        for (xa, za), (xb, zb) in zip(cor, cor[1:] + cor[:1]):
            n = int(math.hypot(xb - xa, zb - za) / 1.15)
            for k in range(n + 1):
                x, z = xa + (xb - xa) * k / n, za + (zb - za) * k / n
                c.path([(x, 0, z), (x, .95, z)], "c0")
            c.path([(xa, .95, za), (xb, .95, zb)], "white"); c.path([(xa, .88, za), (xb, .88, zb)], "c0"); c.path([(xa, .48, za), (xb, .48, zb)], "c1")
    basin(-14.6, 18.2, -6.4, 21.2, ("pw", "haze", "white"))
    basin(-11.2, 10.4, -3.4, 14.6, ("pw", "haze", "white"))
    basin(1.8, 15.6, 8.4, 20.2, ("sea", "sea", "pw"))
    c.box(-8.0, .05, 10.0, -7.0, .16, 15.0, None, None, None, lambda s, t, px: "c1" if t % .5 < .12 else "c2")             # a walkway over the near one
    c.path([(-8.0, 1.0, 10), (-8.0, 1.0, 15)], "c3"); c.path([(-7.0, 1.0, 10), (-7.0, 1.0, 15)], "white")
    pipe = ["c0", "c1", "c2", "c3", "white", "c3"]
    runs = [[(-2.6, .6, 8.2), (2.4, .6, 13.0), (2.4, .6, 15.0)], [(-1.2, .6, 7.6), (3.6, .6, 12.2), (9.8, .6, 12.2), (9.8, .6, 18), (8.8, .6, 18)],
            [(-5.8, .6, 20.4), (-4.6, .6, 20.4), (-4.6, .6, 24.4)], [(-11.2, 3.0, 28.5), (-8.4, 3.0, 28.5)]]
    for r_i, run in enumerate(runs):
        for p, q in zip(run, run[1:]):
            if p[1] < 1:                                          # the pipe's own shadow
                for k in range(60):
                    t = k / 59; X, Y, z = c.to((p[0] + (q[0] - p[0]) * t + .5, 0, p[2] + (q[2] - p[2]) * t - .25))
                    for dx in range(-2, 4):
                        if a.get(int(X) + dx, int(Y)) in ("c2", "c3", "c1"):
                            a.set(int(X) + dx, int(Y), "c0" if (int(X) + dx + int(Y)) % 2 else "c1")
            c.tube(p, q, .34, .34, pipe)
            L = math.dist(p, q); n = max(1, int(L / 2.4))
            for k in range(n):
                t0 = (k + .5) / n
                m = [tuple(p[i] + (q[i] - p[i]) * t for i in range(3)) for t in (t0, t0 + .16 / max(.2, L))]
                c.tube(m[0], m[1], .43, .43, ["c0", "c0", "c1", "c2", "c3"])
                if p[1] < 1:
                    c.box(m[0][0] - .2, 0, m[0][2] + .1, m[0][0] + .2, .4, m[0][2] + .4, lambda s, t, px: "c0", None, None)
        for p in run[1:-1]:
            c.sphere(p, .46, pipe)
    for x, z in ((.6, 11.3), (6.6, 12.2)):                        # valve wheels
        c.tube((x, .8, z), (x, 1.35, z), .07, .07, ["c0", "c1"])
        X, Y, d = c.to((x, 1.4, z)); r = .42 * 142 / d
        for k in range(40):
            an = 2 * math.pi * k / 40
            c.put(X + r * math.cos(an), Y + r * .42 * math.sin(an), d - .6, "red" if math.sin(an) > 0 else "r0"); c.put(X + r * math.cos(an), Y + r * .42 * math.sin(an) - 1, d - .6, "r2" if math.sin(an) > .3 else "red")
        for q in range(-int(r), int(r) + 1):
            c.put(X + q, Y, d - .6, "red")
    for x, z, s in ((5.0, 21.9, .9), (6.0, 22.1, .9), (5.4, 22.0, .75)):
        crate(c, x, z, s, .9 if s < .8 else 0, "r1", "r2", "r0")
    for x, z in ((10.6, 21),):                       # yard lamps
        c.tube((x, 0, z), (x, 4.0, z), .07, .05, ["c0", "c1"]); c.tube((x, 4.0, z), (x - .8, 4.2, z), .05, .05, ["c0", "c1"])
        c.box(x - 1.2, 4.05, z - .1, x - .6, 4.28, z + .2, lambda s, t, px: "white" if t < .1 else "c1", None, None)
    blades(a, 176, 246, 114, 15, lambda x: -.3 + (x - 176) / 120, ["g0", "g0", "g1"], 4, 34); blades(a, -6, 26, 114, 12, .3, ["g0", "g0", "g1"], 7, 16)
    return a


def cold_storage():
    """The walk-in freezer by Tosa Port: an aisle of frosted containers on a floor of clear ice."""
    pal = dict(b0="5c78c8", b1="90b0e8", r0="c86450", r1="f09878", y0="cc9840", y1="f4d070", n0="4c9878", n1="84c89c",
               i0="88c0e8", i1="b8e0f8", white="ffffff", k="585c78", g0="8c94ac", g1="b8c0d0", g2="dce4f0")
    ZE = 17.5
    stacks = [(-5.2, -2.55, 3.0, 8.2, 0, "r"), (-5.2, -2.55, 3.4, 8.0, 2.3, "b"), (-5.4, -2.7, 8.9, 13.6, 0, "y"), (-5.4, -2.7, 9.2, 13.4, 2.3, "n"), (-5.3, -2.6, 14.2, 17, 0, "b"),
              (3.2, 5.9, 2.4, 7.4, 0, "n"), (3.2, 5.9, 2.8, 7.2, 2.3, "y"), (3.0, 5.7, 8.2, 13.0, 0, "b"), (3.1, 5.8, 8.6, 12.8, 2.3, "r"), (3.2, 5.8, 13.8, 17, 0, "r")]

    def scene(a, c):
        for x0, x1, z0, z1, y, k in stacks:
            lo, hi = k + "0", k + "1"
            left = x1 < 0

            def side(s, t, px, lo=lo, hi=hi, L=z1 - z0, sd=int(z0 * 10 + y)):
                ice = 2.25 - .16 - .75 * max(0, noise(s * 3.1, 1, sd) - .42) * (1.6 if noise(s * 9, 2, sd) > .5 else .5)
                if t > ice:                                       # frost along the top rail, hanging down in points
                    return "white" if t > ice + .06 else "i1"
                if t < .14 or s < .12 or s > L - .12:
                    return lo
                u, v = (s - L * .52), t - 1.12                      # the snow-cloud badge
                if (abs(u) < .52 and 0 < v < .16) or any(math.hypot(u - q, v - .14) < r for q, r in ((-.28, .19), (.05, .27), (.34, .17))):
                    return "white"
                q = (int(s / px) + int(t / px)) % 2
                if (s % .46) < .25:
                    return lo if (t < .55 and q) or (t < .30) else hi
                return lo

            def end(s, t, px, lo=lo, hi=hi):
                if t > 2.1:
                    return "white"
                if s < .14 or s > x1 - x0 - .14 or t < .14:
                    return lo
                if abs(s - (x1 - x0) / 2) < .04:
                    return "k"
                if min(abs(s - q * (x1 - x0)) for q in (.34, .66)) < .045:
                    return "g2"
                return lo if abs(t - .9) < .05 or abs(t - 1.6) < .05 else hi
            c.box(x0, y, z0, x1, y + 2.25, z1, end, side if not left else None, side if left else None, lambda s, t, px: "white" if noise(s * 2, t * 2, 5) > .3 else "i1")

        def back(s, t, px):
            x = s - 6.5
            if -1.5 < x < 1.7 and t < 2.7:                        # roller door with a warning strip
                if x < -1.3 or x > 1.5 or t > 2.5:
                    return "k" if ((x + t) * 2.2) % 1 > .5 else "y1"
                if t < .25:
                    return "y1" if (x * 2.2) % 1 > .5 else "k"
                return "g0" if (t * 3.2) % 1 < .22 else "g1"
            for q in (-3.9, -1.4, 1.5, 4.0):                      # chiller fans
                if abs(x - q) < .95 and 3.25 < t < 4.45:
                    e = math.hypot((x - q), (t - 3.85))
                    if e < .5:
                        an = math.atan2(t - 3.85, x - q)
                        return "k" if (an * 4 / math.pi + e * 1.2) % 2 < 1 and e > .12 else "g0"
                    return "g1" if e < .58 or abs(x - q) > .88 else "white"
                if abs(x - q) < .95 and 3.25 - .7 * max(0, noise(x * 5, 1, 4) - .3) < t <= 3.25:
                    return "i1" if (int(s / px)) % 2 else "white"
            if 4.5 < t < 4.7 or 2.95 < t < 3.06:
                return "i0" if t > 4 else "g0"
            return "g0" if s % 1.1 < px * 1.2 else "g2" if s % 1.1 < px * 2.6 else "g1"
        c.quad((-6.5, 0, ZE), (13, 0, 0), (0, 5.2, 0), back)
        c.quad((-6.5, 0, ZE), (0, 0, -ZE + .3), (0, 5.2, 0), lambda s, t, px: "g0" if s % 1.1 < px * 1.2 else "g1")
        c.quad((6.5, 0, .3), (0, 0, ZE), (0, 5.2, 0), lambda s, t, px: "g0" if s % 1.1 < px * 1.2 else "g2")

        def roof(s, t, px):
            x = s - 6.5
            if min(abs(x - 1.9), abs(x + 1.7)) < .28 and t % 3.6 > .9:
                return "white"
            return "g0" if t % 3.6 < .34 else "k" if t % 3.6 < .5 else "g0" if abs(x) % 1.6 < .12 else "g1" if abs(x - .1) < 3.6 else "g0"
        c.quad((-6.5, 5.2, .3), (13, 0, 0), (0, 0, ZE), roof)
        for x, z, s in ((1.7, 10.4, .95), (-2.1, 6.3, 1.0)):       # blocks of ice with a catch inside
            def block(u, t, px, s=s):
                if u < s * .12 or t > s * .88:
                    return "white"
                q = ((u - s * .5) / .30) ** 2 + ((t - s * .48) / .15) ** 2
                if q < 1 or (u > s * .72 and abs(t - s * .48) < (u - s * .70) * .8 and u < s * .90):
                    return "k" if math.hypot(u - s * .34, t - s * .52) < .05 else "b0"
                return "i1" if u + t < s else "i0"
            c.box(x, 0, z, x + s, s, z + s, block, lambda u, t, px: "i1", lambda u, t, px: "i0", lambda u, t, px: "white")
        for x, z in ((1.9, 7.4), (-1.5, 13.0)):                   # cones
            c.cyl(x, z, .30, 0, .10, lambda s, y, px: "r0", "r1")
            for k in range(14):
                y = .10 + k * .05
                c.cyl(x, z, .20 * (1 - k / 15) + .02, y, y + .055, lambda s, t, px, k=k: "white" if k in (5, 6, 7) else "r1" if s < .2 else "r0")
        for x, z, s, y in ((2.2, 14.6, 1.0, 0), (2.3, 14.8, .85, 1.0), (-2.5, 15.6, 1.0, 0)):
            crate(c, x, z, s, y, "y0", "y1", "r0")
    cam = dict(yaw=-.06, f=132, vx=120, vy=48)
    m = Art(pal); scene(m, Cam(m, (.1, -1.9, 0), cam["yaw"], cam["f"], cam["vx"], H - 1 - cam["vy"] + 0))     # the mirror world under the ice
    a = Art(pal); c = Cam(a, (.1, 1.9, 0), cam["yaw"], cam["f"], cam["vx"], cam["vy"])
    scene(a, c)
    tone = {"b0": "b1", "b1": "b1", "r0": "r1", "r1": "r1", "y0": "y1", "y1": "y1", "n0": "n1", "n1": "n1", "white": "i1", "g2": "i1"}
    for y in range(cam["vy"], H):
        for x in range(W):
            d = c.ray(x, y); t = 1.9 / -d[1] if d[1] < 0 else 99
            if t > c.z[y][x]:
                continue
            wx, wz = .1 + d[0] * t, d[2] * t
            if wz > 13.4 or (abs(wx + .4) < 1.15 and 9.2 < wz < 11.6):      # bare concrete where the ice has melted
                g = wx % 1.2 < t / 132 * 1.2 or wz % 1.2 < t / 132 * 2.2
                a.set(x, y, "g0" if g else "g1"); continue
            r = m.get(int(x + (noise(x / 4, y / 1.2, 8) - .5) * 2.4), H - 1 - y)
            s = noise((x - y * 1.3) / 5, (x + y) / 46, 6)                    # long slanting shine, as on the map's ice
            col = "i1" if s > .60 else "i0"
            if r in tone and noise(x / 7, y / 1.6, 3) > .44 and s < .7:
                col = tone[r]
            if s > .80:
                col = "white"
            a.set(x, y, col)
    return a
