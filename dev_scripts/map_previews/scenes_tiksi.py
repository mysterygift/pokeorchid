"""Previews for Tiksi: ten routes, the shrines, Rimba Wood, Tanoby Delta, the old tunnels and the three lakes.

Dry and brutal, harsher the further north; only Route 409 is frozen. Nothing man-made in the shrines.
As in the originals, only a cave mouth is truly dark.
"""
import math

from kit import Art, H, W, _h, noise
from persp import Cam, blades
from scenes_v2 import cumulus, mountain, ridged
import rock3d as R3
from world import cavern, crate, crystals, fbm, haze, poly3, puff, slab, sun, tree, water

GOLD = dict(g0="94844a", g1="ccb454", g2="ecdc8c")                  # Tiksi's straw and gold leaves
RUST = dict(r0="986a60", r1="b88474", r2="d8a890", r3="f4d8bc")
RK, GR = ["r0", "r0", "r1", "r1", "r2", "r3"], ["g0", "g1", "g2"]
TR = ["r0", "r0", "r1"]


def grass_top(x, y, z, lit):
    n = noise(x * 1.3, z * .9, 5)
    return ("g2" if n > .42 else "g1") if lit else "g0"


def sand_top(x, y, z, lit):
    return ("s1" if noise(x, z, 4) > .3 else "s0") if lit else "r1"


def meadow(track=None, shore=None, seed=8):
    """Dry grass with a sandy track. track(z) -> centre x; shore(x, z) -> True where there is no ground."""
    def p(x, z, px):
        if shore and shore(x, z):
            return None
        if shore and shore(x - .25 - px * 2, z - .2):
            return "r1"
        if track:
            e = abs(x - track(z)) + .35 * (noise(z * 1.4, 2, 3) - .5)
            if e < .95:
                return "s0" if noise(x * 1.6, z * 1.1, 9) > .66 or e > .95 - px * 1.5 else "s1"
        n = fbm(x / 2.2, z / 2.4, seed)
        return "g2" if n > .46 else "g1" if n > .24 else "g0"
    return p


def falls(c, x, z, w, y0, y1, seed=1, tones=("w0", "w1", "white")):
    """A curtain of water with foam at its foot."""
    def p(s, t, px):
        if min(s, w - s) < .16 * w * noise(t * 2.2, 5 * (s > w / 2), seed + 3):
            return None
        if t < .12 * (y1 - y0) + .25 * noise(s * 3, 1, seed):
            return "white"
        v = noise(s * 3.2, t * .35, seed)
        if t > (y1 - y0) * .93:
            return tones[2] if v > .35 else tones[1]
        return tones[2] if v > .55 else tones[1] if v > .26 else tones[0]
    c.quad((x - w / 2, y0, z), (w, 0, 0), (0, y1 - y0, 0), p)


def far_range(a, hz, tones, peaks, light=(.8, .34), cam=1.0):
    """Distant mountains with ridges that run towards us. peaks = [(x, z, radius, height, ridges, seed)]."""
    def hf(x, z):
        out = 0
        for cx, cz, R_, hh, ar, sd in peaks:
            d = math.hypot(x - cx, z - cz)
            if d < R_ * 1.3:
                an = math.atan2(z - cz, x - cx) + .9 * (noise(d * .9, sd, sd) - .5)
                rr = R_ * (.68 + .55 * (1 - abs(((an * ar / (2 * math.pi) + sd * .13) % 1) * 2 - 1)))
                if d < rr:
                    out = max(out, hh * (1 - d / rr) ** 1.1)
        return out
    mountain(a, hf, tones, hz, 110, cam, 6, 24, 120, hz + 2, light=light, step=.03, keep=lambda x, y: y < hz + 1)


def mesa(cx, cz, rx, rz, h, seed=1):
    """A flat-topped stack with ribbed, sloping sides."""
    def f(x, y, z):
        an = math.atan2((z - cz) / rz, (x - cx) / rx)
        r = math.hypot((x - cx) / rx, (z - cz) / rz) - (.16 * math.sin(an * 5 + seed) + .10 * math.sin(an * 11 + seed * 2)) + .22 * max(0, y) / h
        return max((r - 1) * min(rx, rz) * .6, (y - h - .12 * h * (noise(x * .8, z * .8, seed) - .5)) * .8)
    return f


def rocks(c, spots, ramp=RK, seed=3, light=(-.6, .6, -.5)):
    """Loose boulders: (x, z, radius)."""
    z0, z1 = min(z - r for _, z, r in spots), max(z + r for _, z, r in spots)
    f = R3.union(*[R3.ball(x, .15 * r, z, r, r * (.75 + .2 * _h(i, 1, seed)), r * .9) for i, (x, z, r) in enumerate(spots)])
    R3.render(c, f, ramp, (3.2, 2.6, 3.2), seed, light, .1, far=z1 + 3, near=max(1.5, z0 - 1), small=0, ambient=.04, shadows=False)


# ------------------------------------------------------------------ routes
def route401():
    """The gold coast: shelves above a beach, the river falling in, crates nobody admits to and an old ship offshore."""
    a = Art(dict(GOLD, **RUST, s0="dcbc80", s1="f4e4b0", w0="5c8cd0", w1="90c0f0", white="ffffff", sky="a0d0f8", haze="e0f2fc", wd="b07c54"))
    hz = 40
    a.bands([(0, "sky"), (20, "haze")])
    cumulus(a, 60, 38, 46, 16, ["haze", "white", "white"], 5); cumulus(a, 150, 20, 26, 8, ["haze", "white", "white"], 9)
    c = Cam(a, (0, 4.2, 0), 0, 150, 120, hz)
    shore = lambda z: -1.6 + (z - 6) * .20 + 1.1 * math.sin(z / 3.2) - max(0, z - 26) * .2
    line = lambda x: 22.5 + max(0, 3.6 - x) ** 2 * .9 + 1.2 * math.sin(x / 1.6) + .9 * (noise(x, 1, 3) - .5) - max(0, x - 8) * .9
    line2 = lambda x: line(x) + 6.5 + 1.2 * math.sin(x / 2.3 + 2)

    def land(x, z, px):
        e = x - shore(z)
        if e < 0:
            return "white" if e > -.35 and noise(z * 1.5, x, 4) > .35 else None
        if e < .4:
            return "s0"
        if e < 5.2 + 1.2 * noise(z / 2, 1, 5):
            return "s0" if noise(x * 1.2, z / 1.2, 7) > .68 else "s1"
        return meadow()(x, z, px)
    c.ground(0, land, 60)
    top1, top2 = (lambda x, z: 3.4 + .4 * math.sin(x / 1.7)), (lambda x, z: 6.8 + .5 * math.sin(x / 2.2) + .08 * x)
    R3.render(c, R3.union(R3.wall(line, top1), R3.wall(line2, top2), R3.ball(2.6, .2, 22.4, 1.1, .9, 1)), RK, (2.8, 2.2, 2.8), 6, (-.6, .62, -.5), .35, grass_top, .6, .3, far=60, near=8, rows=(0, 92), ambient=.04)
    fx = 8.8
    falls(c, fx, line2(fx) - .9, 2.4, 3.4, top2(fx, 0), 4); falls(c, fx - .2, line(fx) - 1.0, 2.8, 0, top1(fx, 0) + .1, 7)
    for y in range(hz, H):
        for x in range(W):
            d = c.ray(x, y)
            if d[1] >= 0:
                continue
            t = -4.2 / d[1]
            if abs(t - c.z[y][x]) > .01:
                continue
            wx, wz = d[0] * t, d[2] * t
            mid = fx - .2 - (21 - wz) * .30 - .6 * math.sin((21 - wz) / 2.2)
            if wz < 21.6 and abs(wx - mid) < 1.0 + (21 - wz) * .03 and wx > shore(wz) - .2:
                e = abs(wx - mid) / (1.0 + (21 - wz) * .03)
                a.set(x, y, "white" if noise(wx * 1.6, wz * 2.6, 5) > .68 or wz > 20.4 else "w1" if e < .75 else "w0")
    for k in range(9):                                            # plank bridge
        x = 3.7 + k * .42
        c.quad((x, .42, 12.2), (.43, 0, 0), (0, 0, 1.3), lambda s, t, px, k=k: "wd" if k % 2 else "s0", -.2)
    c.quad((3.6, .20, 12.18), (3.9, 0, 0), (0, .2, 0), lambda s, t, px: "r0", -.2)
    for x, z, h, s in ((4.4, 24.6, 3.0, 2), (12.6, 18.6, 3.2, 3), (6.0, 25, 2.6, 4), (14.4, 25, 3, 6)):
        tree(c, x, z, h, GR, TR, s, top1(x, z), "tall")
    for x, z, h, s in ((9.8, 13.6, 2.9, 5), (8.4, 10.4, 2.6, 7)):
        tree(c, x, z, h, GR, TR, s, 0, "tall")
    for x, z, s, y, t in ((-.3, 9.8, .95, 0, .1), (.9, 10.2, .85, 0, -.1), (.1, 10.1, .8, .95, .2), (1.6, 8.7, .75, 0, .3)):
        crate(c, x, z, s, y, "wd", "s0", "r0", t)
    S = lambda x, y: (-9.6 + x, y, 33 - x * .5)                   # the smugglers' old ship, riding at anchor
    poly3(c, [S(-3.2, 0), S(2.6, 0), S(3.8, 1.8), S(-3.6, 1.5)], lambda s, t, px: "r0" if t < .35 else "white" if t > 1.3 else "wd")
    c.box(-12.2, 1.4, 34, -10.2, 3.0, 35.4, lambda s, t, px: "w0" if .8 < t < 1.2 and s % .7 > .25 else "white", None, lambda s, t, px: "haze")
    c.tube(S(.6, 1.5), S(.6, 5.2), .09, .06, ["r0", "r0", "wd"]); c.path([S(.6, 5.0), S(3.6, 1.8)], "r0"); c.path([S(.6, 5.0), S(-3.4, 1.5)], "r0")
    c.cyl(-9.9, 34, .34, 2.6, 4.2, lambda s, y, px: "r1" if y > 3.7 else "r0", "r0")
    rocks(c, [(-5.4, 17, .8), (-3.6, 14.4, .55), (3.6, 8.2, .5)], seed=4)
    ref = {"r0": "w0", "r1": "w0", "r2": "w0", "r3": "w1", "white": "w1", "wd": "w0", "g1": "w0"}
    water(a, c, hz, ("w0", "w1", "white"), ref, .76, 8)
    blades(a, 178, 246, 114, 18, lambda x: -.3 + (x - 178) / 110, GR, 4, 40)
    return a


def route402():
    """Hard sun on three terraces and two falls, with the standing stones on the skyline."""
    a = Art(dict(GOLD, **RUST, s0="dcbc80", s1="fff0c8", w0="5c8cd0", w1="90c0f0", white="ffffff", sky="fce0a0", haze="fff0c8", m0="bc9cac", st="909cb8"))
    a.bands([(0, "sky"), (24, "haze")])
    sun(a, 70, 14, 9, "white", "haze", "haze")
    far_range(a, 44, ["m0", "m0", "r2", "r3"], [(1.4, 13, 5, 5.6, 6, 4), (-5, 17, 4.4, 2.6, 5, 7), (7.5, 17, 5, 3.2, 5, 9)])
    c = Cam(a, (0, 4.0, 0), 0, 150, 120, 46)
    way = lambda z: -2.2 + 2.2 * math.sin(z / 4.2 + .5)
    l1 = lambda x: 17 + 1.3 * math.sin(x / 1.8) + (max(0, -x - 5) * 1.1) ** 1.2 * .2 - max(0, x - 8) * 1.1
    l2 = lambda x: 25.5 + 1.5 * math.sin(x / 2.1 + 1.4) - max(0, x - 8) * .9 - max(0, -x - 9) * .9
    t1, t2 = (lambda x, z: 3.1 + .4 * math.sin(x / 1.6)), (lambda x, z: 6.9 + .6 * math.sin(x / 2.4 + 1) + abs(x) * .06)
    river = lambda x, z: abs(x - 4.6 - .5 * math.sin(z / 2)) < 1.7 + max(0, 12 - z) * .16 + .25 * noise(z * 1.4, 1, 5)
    c.ground(0, meadow(way, river), 40)
    bare = lambda x, y, z, lit: grass_top(x, y, z, lit) if y < 4.6 else ("r3" if noise(x, z, 4) > .4 else "r2") if lit else "r1"
    R3.render(c, R3.union(R3.wall(l1, t1), R3.wall(l2, t2)), RK, (2.7, 2.0, 2.7), 9, (-.55, .66, -.5), .34, bare, .6, .28, far=50, near=8, rows=(0, 100), ambient=.13)
    for k in range(6):                                            # worn steps where the track climbs
        x = way(16.4) - .9
        c.box(x, 0, l1(x) - 1.6 + k * .26, x + 1.9, .5 * (k + 1), l1(x) + 2, lambda s, t, px, k=k: "s1" if t > .5 * (k + 1) - .16 else "s0" if t > .5 * k else None, None, None, lambda s, t, px: "s1")
    falls(c, 4.9, l2(4.9) - .9, 2.2, 3.1, t2(4.9, 0) + .1, 3); falls(c, 4.7, l1(4.7) - 1.0, 2.8, 0, t1(4.7, 0) + .1, 8)
    for x, h in ((-4.2, 2.7), (-1.9, 2.9), (.9, 2.6)):
        z = l2(x) + 1.2
        slab(c, x, z, .95, .6, h, t2(x, z) - .1, ("m0", "st", "white"), 0, lambda s, t: .25 < s < .75 and abs((t * 4) % 1 - .5) < .14, .10, int(x * 5) + 40)
    for x, z, h, s, y in ((-6.6, 20, 2.8, 2, 3.1), (8.4, 13, 3.2, 3, 0), (9.8, 11, 3.0, 4, 0), (-7.6, 12.5, 3.2, 5, 0), (-6.0, 14, 2.8, 6, 0), (.6, 21, 2.4, 7, 3.1)):
        tree(c, x, z, h, GR, TR, s, y, "tall")
    rocks(c, [(2.2, 12.4, .55), (7.2, 9.4, .7), (-5, 8.6, .5)], seed=8)
    water(a, c, 47, ("w0", "w1", "white"), {"r0": "w0", "r1": "w0", "r2": "w0", "white": "w1", "g1": "w1"}, .76, 7)
    blades(a, -6, 60, 114, 20, lambda x: .4 - x / 110, GR, 4, 36); blades(a, 206, 246, 114, 13, -.2, GR, 6, 18)
    return a


def dunes(c, hf, paint, far=60, near=2.5, rows=(0, H)):
    """Smooth sand: paint(x, y, z, shade) where shade runs 0 (lee) to 1 (facing the sun)."""
    def top(x, y, z, lit):
        e = .12
        gx, gz = (hf(x + e, z) - hf(x - e, z)) / (2 * e), (hf(x, z + e) - hf(x, z - e)) / (2 * e)
        v = (.62 * gx * -1 * -1 + .62 - .35 * gz) / math.sqrt(1 + gx * gx + gz * gz)
        return paint(x, y, z, v if lit else v * .5)
    return R3.render(c, lambda x, y, z: (y - hf(x, z)) * .62, ["r0"] * 6, (9, 9, 9), 1, (-.7, .5, -.4), .0, top, -2, 0, far=far, near=near, rows=rows, floor=-9, shadows=False)


def route403():
    """Desert: half-buried walls in a sandstorm."""
    a = Art(dict(s3="fff0c4", s2="f0d698", s1="dcb878", s0="c09860", sky="ecd4a4", haze="f8e8c4", white="fffce8", r0="986a60", r1="b88474", r2="d8a890",
                 b0="a8825c", b1="cca878", b2="e8cc9c", c0="54465c", g="908450"))
    a.bands([(0, "sky"), (30, "haze")])
    sun(a, 178, 20, 9, "white", "haze")
    far_range(a, 46, ["s1", "r2", "s2", "s2"], [(-6, 14, 4.4, 3.4, 7, 3), (4.5, 17, 5, 2.6, 7, 6), (10, 15, 4, 2.8, 6, 8)])
    c = Cam(a, (0, 3.4, 0), 0, 150, 120, 46)

    def hf(x, z):
        u = x * .55 + z * .30 + 1.2 * noise(x / 5, z / 5, 2)
        k = (u / 3.3) % 1                                          # long dunes: a slow windward side, a steep lee
        ridge = (k / .74 if k < .74 else (1 - k) / .26) ** 1.4
        return ridge * (.9 + .035 * z) * (.35 + .65 * min(1, max(0, (z - 5) / 9))) + .5 * noise(x / 3, z / 3, 7)

    def paint(x, y, z, v):
        rip = math.sin((x * .9 + z * 2.1 + 1.6 * noise(x, z, 4)) * 4.2)
        if z < 13 and rip > .82 and v > .45:
            return "s1"
        return "s3" if v > .74 else "s2" if v > .50 else "s1" if v > .10 else "s0"
    cliff = lambda x: 31 + 1.8 * math.sin(x / 2.2) - max(0, x - 6) * 1.0 + max(0, 1 - x) ** 1.5 * .9
    adit = R3.tunnel(6.6, 28.0, 1.9, 5.2, 0, 14)
    R3.render(c, R3.cut(R3.wall(cliff, lambda x, z: 8.4 + .8 * math.sin(x / 1.9) + .8 * noise(x, 1, 3) - max(0, 3 - x) * .8), adit), ["r0", "r0", "r0", "r1", "r2", "s3"], (2.8, 2.0, 2.8), 6, (-.6, .6, -.5), .35,
              lambda x, y, z, lit: "s2" if lit else "s1", .6, .3, far=56, near=12, rows=(0, 70), floor=-2, ambient=.06,
              dark=lambda x, y, z: "c0" if adit(x, y, z) < .3 and z > cliff(x) + .7 else None)
    dunes(c, hf, paint)

    def brick(top, sd, lit="b1"):
        def p(s, t, px):
            if t > top(s):
                return None
            if t > top(s) - .12 - px:
                return "b2"
            row = int(t / .42)
            if t % .42 < max(.06, px * .8) or (s + row % 2 * .4) % .8 < max(.05, px * .8):
                return "b0"
            return lit if _h(int((s + row % 2 * .4) / .8), row, sd) > .3 else "b2" if lit == "b1" else "b1"
        return p
    ruin = lambda sd, h, f: lambda s: max(.3, h * (1 - f * s) + .9 * (round(noise(s * .8, 1, sd) * 4) / 4 - .5))
    for x, z, w, d, h, sd in ((-6.2, 12.6, 4.4, 3.2, 3.0, 3), (2.6, 12.0, 3.0, 2.2, 1.5, 7), (3.4, 19.5, 3.6, 2.4, 2.8, 9)):
        y = min(hf(x, z), hf(x + w, z)) - .25
        c.quad((x, y, z), (w, 0, 0), (0, h + 1.2, 0), brick(ruin(sd, h, .16), sd))
        c.quad((x, y, z + .5), (w, 0, 0), (0, h + 1.2, 0), brick(ruin(sd, h, .16), sd, "b0"))
        c.quad((x + w, y, z), (0, 0, d), (0, h + 1.2, 0), brick(ruin(sd + 1, h * .7, .2), sd, "b0"))
        c.quad((x, y, z + d), (0, 0, -d), (0, h + 1.2, 0), brick(ruin(sd + 2, h, .2), sd, "b2"))
    c.cyl(-.6, 18, 1.5, 0, lambda s: 5.0 + .9 * (round(noise(s * 3, 1, 5) * 4) / 4) - .8 * s, lambda s, y, px: "b0" if y % .5 < px or (math.asin(max(-1, min(1, s))) * 2.2 + int(y / .5) % 2 * .5) % 1 < px * 1.6 else "b2" if s < -.4 else "b1" if s < .5 else "b0")
    keep = {(x, y) for y in range(H) for x in range(W) if a.get(x, y) == "c0"}
    haze(a, 26, 58, ("haze",), 7, .68, 48, 4)
    a.fill(keep, "c0")
    haze(a, 84, H, ("s3",), 13, .70, 60, 4)
    for k in range(60):                                           # blown grains
        x, y = int(W * _h(k, 1, 5)), int(20 + 86 * _h(k, 2, 5)); a.rect(x, y, 2 + int(4 * _h(k, 3, 5)), 1, "white" if k % 3 else "s1")
    for x, y, l, s in ((196, 96, 9, 1), (222, 108, 14, 3), (72, 108, 10, 4), (150, 90, 6, 6)):
        blades(a, x - 6, x + 7, y, l, lambda q, x=x: (q - x) / 6 + .25, ["r0", "g", "b1"], s, 14, 1.3)
    return a


def route404():
    """The high plateau: cracked earth, spurs and flat-topped stacks under a huge sky."""
    a = Art(dict(GOLD, **RUST, s0="d8b47c", s1="f0d8a0", s2="b89068", sky="78b0ec", sk2="a8d4f8", haze="e0f2fc", white="ffffff", m0="b8a8c8"))
    a.bands([(0, "sky"), (20, "sk2"), (40, "haze")])
    for x, y, w in ((40, 14, 60), (150, 8, 46), (210, 24, 40), (90, 32, 50)):     # high, thin cloud
        for k in range(w):
            h = 2.4 * math.sin(math.pi * k / w) * noise(k / 6, x, 3)
            for q in range(int(h) + 1):
                a.set(x - w // 2 + k, y - q - k // 14, "white" if q else "haze")
    hz = 50
    c = Cam(a, (0, 3.6, 0), 0, 150, 120, hz)
    far_range(a, hz, ["m0", "m0", "m0", "r2"], [(-9, 17, 4, 1.9, 7, 3), (2, 19, 5, 1.6, 7, 6), (9, 18, 4, 2.2, 6, 8)])

    def earth(x, z, px):
        if z > 70:
            return "s1"
        e, b = R3.cells(x, 0, z, (1.7, 9, 1.9), 5)
        w = .09 + px * .55
        if e < w and z < 34:
            return "r0" if e < w * .6 and z < 13 else "s2"
        if e < w * 2 and b[2] < 0 and z < 16:
            return "s0"
        n = R3.h3(b[3], b[4], b[5], 8)
        return "s0" if n > .72 or noise(x / 5, z / 5, 4) > .72 else "s1"
    c.ground(0, earth, 120)
    sand = lambda x, y, z, lit: ("s1" if noise(x, z, 4) > .3 else "s0") if lit else "s2"
    left = lambda x: 15 + (x + 5.5) * 2.2 + 1.4 * math.sin(x * 1.3) if x > -9 else 8
    spurL = lambda x, y, z: max((x + 6.2 - 1.5 * math.sin(z / 1.9) - (z - 12) * -.16 + y * .28) * .6, (y - 5.2 - .9 * math.sin(z / 2.6) - .9 * noise(x, z, 5) + max(0, z - 26) * .3) * .7, (9 - z) * .6)
    spurR = lambda x, y, z: max((-x + 7.4 + 1.3 * math.sin(z / 1.6 + 2) + (z - 18) * .12 + y * .30) * .6, (y - 3.6 - .8 * math.sin(z / 2.2) - .8 * noise(x, z, 8)) * .7, (14 - z) * .6, (z - 30) * .5)
    R3.render(c, R3.union(spurL, spurR, mesa(-1.6, 40, 4.4, 3.4, 8.2, 2), mesa(6.2, 52, 5.5, 4, 10.5, 5), mesa(1.9, 30, 1.2, 1.2, 4.4, 4)), RK, (3.0, 1.5, 3.0), 12, (-.66, .56, -.5), .3, sand, .62, .3, far=66, near=5, rows=(0, 106), ambient=.13)
    for x, z, h, s in ((4.6, 16.5, 3.6, 3), (-2.8, 22, 3.2, 6)):
        tree(c, x, z, h, GR, TR, s, 0, "thorn")
    rocks(c, [(3.2, 9.4, .6), (4.2, 9.9, .36), (-3.9, 10.6, .55), (-2.0, 14, .4)], seed=5)
    for x, y, l, s in ((92, 101, 8, 1), (170, 106, 11, 3), (132, 84, 5, 4), (206, 92, 8, 5)):
        blades(a, x - 6, x + 7, y, l, lambda q, x=x: (q - x) / 6, GR, s, 13, 1.2)
    return a


def route405():
    """Dry ranch land near evening: broken fences, an old well and the dark edge of Rimba Wood."""
    a = Art(dict(GOLD, **RUST, s0="dcbc80", s1="f4e4b0", sky="a8c8f0", sk2="f8e0cc", haze="fff0d0", white="fffcf0", st0="9088a0", st1="bcb8c8", w="a8c8f0"))
    hz = 48
    a.bands([(0, "sky"), (18, "sk2"), (36, "haze")])
    cumulus(a, 176, 34, 44, 15, ["sk2", "haze", "white"], 5); cumulus(a, 40, 26, 30, 9, ["sk2", "haze", "white"], 8)
    c = Cam(a, (0, 2.7, 0), 0, 150, 120, hz)
    way = lambda z: .6 + 3.2 * math.sin(z / 7.5 - .4) - .02 * z
    c.ground(0, meadow(way), 90)
    bluff = lambda x: 46 + 2.6 * math.sin(x / 3) - max(0, x - 10) * .6
    R3.render(c, R3.wall(bluff, lambda x, z: 4.6 + 1.1 * math.sin(x / 4) + .10 * x), RK, (3.6, 2.4, 3.6), 5, (-.6, .6, -.5), .4, grass_top, .6, .3, far=70, near=20, rows=(0, 60), ambient=.05)
    for k in range(34):                                           # Rimba Wood along the left, standing close
        tree(c, -24 + k * .42 + 1.4 * _h(k, 1, 3) - (k % 3) * 1.6, 40 - k * .66, 5 + 1.6 * _h(k, 2, 3), GR, TR, k, 0, "tall")
    for x, z, h, s in ((13.6, 30, 4.4, 2), (16.4, 27, 4.2, 3), (9.2, 38, 4, 4)):
        tree(c, x, z, h, GR, TR, s, 0, "tall")
    wood = ["r0", "r1", "s0"]

    def fence(p, q, n, sd):
        pts = [(p[0] + (q[0] - p[0]) * k / n, p[1] + (q[1] - p[1]) * k / n) for k in range(n + 1)]
        for k, (x, z) in enumerate(pts):
            lean = (_h(k, 1, sd) - .5) * .5
            if _h(k, 2, sd) > .12:
                c.tube((x, 0, z), (x + lean, 1.15 * (.75 + .35 * _h(k, 3, sd)), z), .075, .065, wood)
            if k < n:
                x2, z2 = pts[k + 1]
                for hh in (.92, .50):
                    r = _h(k, int(hh * 10), sd + 4)
                    if r > .30:
                        c.tube((x, hh, z), (x2, hh if r > .48 else .05, z2), .05, .05, wood)
    fence((1.6, 6.6), (10.4, 13.6), 8, 3); fence((-9.6, 18.6), (-1.6, 14.4), 7, 8); fence((6, 24), (16, 22), 8, 5)
    wx, wz = 5.4, 13.8                                            # the well, with its winch and a trough
    c.cyl(wx, wz, 1.0, 0, 1.05, lambda s, y, px: "st0" if y % .36 < .07 or (s * 2.2 + int(y / .36) % 2 * .5) % 1 < .08 or s > .55 else "white" if y > .98 else "st1", "st0")
    for s in (-.9, .9):
        c.tube((wx + s, .9, wz), (wx + s, 2.6, wz), .08, .07, wood)
    c.tube((wx - 1.1, 2.1, wz), (wx + 1.1, 2.1, wz), .09, .09, wood); c.path([(wx, 2.1, wz - .1), (wx, 1.25, wz - .1)], "r0")
    poly3(c, [(wx - 1.4, 2.45, wz - .8), (wx + 1.4, 2.45, wz - .8), (wx + 1.4, 3.2, wz), (wx - 1.4, 3.2, wz)], lambda s, t, px: "r1" if s % .5 < .09 else "r2")
    c.box(7.1, 0, 12.4, 9.0, .6, 13.1, lambda s, t, px: "r0" if t < .1 or s % .6 < .07 else "r1", lambda s, t, px: "r2", None, lambda s, t, px: "w" if .12 < s < 1.78 and .12 < t < .58 else "s0")
    rocks(c, [(-3.6, 8.6, .55), (-4.5, 9.2, .34), (10.6, 18, .8)], seed=6)
    blades(a, -6, 70, 114, 24, lambda x: .5 - x / 90, GR, 4, 44); blades(a, 190, 246, 114, 18, lambda x: -.4 + (x - 190) / 100, GR, 6, 30)
    return a


def route406():
    """The high road: a shelf along a broken ridge, with the drop on one side and dust filling the valley."""
    a = Art(dict(RUST, g0="94844a", g1="ccb454", s0="d8b47c", s1="f0d8a0", sky="f0c890", sk2="f8dcac", haze="fcecc8", white="fffcec", m0="c8987c", m1="dcb490", d0="e8c898"))
    a.bands([(0, "sky"), (22, "sk2"), (44, "haze")])
    sun(a, 196, 22, 9, "white", "haze")
    c = Cam(a, (-.2, 3.3, 0), 0, 150, 104, 46)
    sm = lambda t: (lambda q: q * q * (3 - 2 * q))(min(1, max(0, t)))
    edge = lambda z: .9 + 6.6 * sm((z - 8.5) / 9) - 7.5 * sm((z - 21) / 8) + 11 * sm((z - 30) / 14) + .45 * (noise(z * 1.3, 1, 4) - .5) + .25 * math.sin(z * 1.7)
    inner = lambda z: edge(z) - 2.9 - .5 * noise(z / 1.3, 2, 6)
    grade = lambda z: .9 * math.sin(z / 6.5) + .045 * z          # the shelf climbs, dips and climbs
    cliff = lambda x, y, z: max((x - inner(z) + max(0, y - grade(z)) * .30 - .4 * math.sin(y * .9 + z * .4)) * .6, (y - 9.0 - 1.6 * math.sin(z / 4) + max(0, z - 12) * .16) * .7)
    shelf = lambda x, y, z: max((x - edge(z) - max(0, grade(z) - y) * .22) * .6, (y - grade(z)) * .8)
    top = lambda x, y, z, lit: ("s1" if noise(x * 1.2, z * .8, 4) > .34 else "s0") if lit else "r2"
    R3.render(c, R3.union(cliff, shelf, R3.ball(edge(11.4) - .5, grade(11.4), 11.4, .5, .5, .5), R3.ball(edge(19) - .4, grade(19), 19, .9, .8, .9), R3.ball(inner(12) + .5, grade(12), 12, .9, .9, 1)),
              RK, (1.9, 1.35, 1.9), 14, (.50, .62, -.50), .20, top, .64, .30, far=58, near=2.2, floor=-30, ambient=.10)
    for x, z, h, w in ((21, 46, 2.6, 4.2), (33, 58, 5.4, 5.5), (27, 72, 4.4, 5), (15, 30, -2.2, 2.4)):      # stacks standing out of the dust
        R3.render(c, lambda X, Y, Z, x=x, z=z, h=h, w=w: mesa(x, z, w, w * .8, h + 9, int(x))(X, Y + 9, Z), ["m0", "m0", "m0", "m1", "d0", "haze"] if z > 40 else ["r1", "r1", "r1", "r2", "r3", "r3"], (4, 2.4, 4), 5, (.5, .62, -.5), .3, lambda *_: "haze", .6, .2, far=90, near=20, floor=-9, shadows=False)
    for y in range(44, H):                                        # the sea of dust
        for x in range(W):
            if c.z[y][x] > 1e8:
                n = noise(x / (9 + (y - 44) * .5), y / (1.6 + (y - 44) * .06), 5) * .6 + noise(x / (22 + (y - 44) * .7), y / 4, 9) * .4
                a.set(x, y, "white" if n > .66 else "haze" if n > .47 else "sk2" if n > .30 else "d0")
    for k in range(46):
        x, y = int(W * _h(k, 1, 9)), int(10 + 96 * _h(k, 2, 9)); a.rect(x, y, 2 + int(5 * _h(k, 3, 9)), 1, "white" if k % 2 else "d0")
    for x, y, l, s in ((118, 100, 9, 1), (40, 92, 8, 3), (136, 74, 5, 4)):
        blades(a, x - 6, x + 7, y, l, lambda q, x=x: (q - x) / 6 + .2, ["g0", "g0", "g1"], s, 13, 1.2)
    return a


def route407():
    """A low river between broken banks, crossed by one plank bridge."""
    a = Art(dict(GOLD, **RUST, s0="dcbc80", s1="f4e4b0", w0="5c8cd0", w1="90c0f0", white="ffffff", sky="a0d0f8", haze="e0f2fc", wd="b07c54"))
    hz = 38
    a.bands([(0, "sky"), (22, "haze")])
    cumulus(a, 46, 36, 40, 16, ["haze", "white", "white"], 11); cumulus(a, 206, 26, 36, 11, ["haze", "white", "white"], 3)
    c = Cam(a, (0, 5.0, 0), 0, 150, 120, hz)
    mid = lambda z: .4 + 1.9 * math.sin(z / 4.4 + 1.2)
    half = lambda z: 1.9 + .5 * noise(z / 1.4, 1, 4) + max(0, 10 - z) * .05
    bank = lambda x, z: abs(x - mid(z)) < half(z)
    c.ground(0, lambda x, z, px: None if bank(x, z) else "s1" if abs(x - mid(z)) < half(z) + .5 else "s0", 23)
    up = lambda x, z: 1.7 + .5 * noise(x / 1.8, z / 1.8, 3)
    L = lambda x, y, z: max((x - mid(z) + half(z) + .9 + .5 * noise(z * 1.1, y, 7) + y * .25) * .6, (y - up(x, z)) * .8)
    R_ = lambda x, y, z: max((-x + mid(z) + half(z) + .9 + .6 * noise(z * 1.1, y, 9) + y * .25) * .6, (y - up(x, z)) * .8)
    back = lambda x: 23 + 1.2 * math.sin(x / 1.7) + abs(x - mid(23)) * .14
    back2 = lambda x: 31 + 1.5 * math.sin(x / 2.3 + 1) + abs(x) * .1
    h1, h2 = (lambda x, z: 4.7 + .4 * math.sin(x / 1.9)), (lambda x, z: 8.2 + .6 * math.sin(x / 2.6) + .05 * abs(x))
    R3.render(c, R3.union(L, R_, R3.wall(back, h1), R3.wall(back2, h2)), RK, (2.5, 1.7, 2.5), 8, (-.6, .62, -.5), .28, lambda x, y, z, lit: ("s1" if abs(x - mid(z) - 3.9) < .55 and z < 22 else grass_top(x, y, z, lit)), .62, .3, far=52, near=4, ambient=.05)
    falls(c, mid(23) + .1, back(mid(23)) - .9, 2.4, 0, h1(mid(23), 0) + .1, 4); falls(c, mid(23) + .7, back2(mid(23)) - .9, 2.0, 4.6, h2(mid(23), 0) + .1, 9)
    zb = 13.6; xa, xb = mid(zb) - half(zb) - 1.3, mid(zb) + half(zb) + 1.5
    n = 15
    for k in range(n):                                            # planks on two poles, sagging a little
        t = k / n; y = 2.12 - .34 * math.sin(math.pi * t)
        c.quad((xa + (xb - xa) * t, y, zb), ((xb - xa) / n * .86, 0, 0), (0, 0, 1.35), lambda s, u, px, k=k: "s0" if k % 3 == 0 else "wd", -.3)
        c.quad((xa + (xb - xa) * t, y - .20, zb), ((xb - xa) / n, 0, 0), (0, .2, 0), lambda s, u, px: "r0", -.3)
    for x in (xa, xb):
        for z in (zb, zb + 1.35):
            c.tube((x, 1.4, z - .3), (x, 3.1, z - .3), .09, .08, ["r0", "r0", "wd"])
    for z in (zb, zb + 1.35):
        c.path([(xa + (xb - xa) * k / 12, 3.0 - .5 * math.sin(math.pi * k / 12), z - .3) for k in range(13)], "wd")
    for x, z, h, s in ((-6.4, 12, 3.2, 1), (-8.2, 14, 3.4, 2), (-5.6, 17.5, 3, 3), (7.4, 18, 3.2, 4), (9, 15.6, 3.4, 5), (-10, 19, 3.4, 6)):
        tree(c, x, z, h, GR, TR, s, 1.8, "tall")
    for x, z, h, s in ((-7, 26, 3, 7), (6.4, 26, 3, 8), (10, 27, 3.2, 9)):
        tree(c, x, z, h, GR, TR, s, 4.8, "tall")
    rocks(c, [(mid(9.5) + .4, 9.6, .55), (mid(17) - .7, 17, .55), (mid(11) - 1.2, 11.4, .4)], seed=8)
    water(a, c, hz, ("w0", "w1", "white"), {"r0": "w0", "r1": "w0", "r2": "w0", "r3": "w1", "white": "w1", "g1": "w0", "g2": "w1"}, .72, 6)
    blades(a, -6, 50, 114, 22, lambda x: .5 - x / 90, GR, 4, 34); blades(a, 204, 246, 114, 18, lambda x: -.4 + (x - 204) / 70, GR, 6, 24)
    return a


def route408():
    """The sunburnt shore: headland behind headland, the last house, and white ground where no snow should be."""
    a = Art(dict(GOLD, **RUST, s0="dcbc80", s1="f8ecc0", w0="4c98c8", w1="84c8e4", white="ffffff", sky="90c4f0", haze="dcf2f8", b0="5c78b8", b1="90c4f0"))
    hz = 42
    a.bands([(0, "sky"), (24, "haze")])
    for x in range(W):                                            # far off along the coast, white cliffs under their own cloud
        h = 9 * max(0, 1 - abs(x - 34) / 40) ** .5 + 2 * noise(x / 4, 1, 3) * (x < 74)
        for k in range(int(h)):
            a.set(x, hz - 1 - k, "white" if k > h * .35 else "b1")
    cumulus(a, 36, 28, 46, 15, ["b1", "haze", "white"], 5)
    c = Cam(a, (0, 3.6, 0), 0, 150, 120, hz)
    shore = lambda z: -2.6 + .26 * z + 1.5 * math.sin(z / 3.6 + 1)

    def land(x, z, px):
        e = x - shore(z)
        if e < -.5:
            return None
        if e < 0:
            return "white" if noise(z * 1.6, x * 2, 4) > .3 else "w1"
        if e < .55:
            return "s0"
        return "s0" if noise(x * 1.1, z * .9, 7) > .70 else "s1"
    c.ground(0, land, 60)

    def head(x0, z0, h, w):
        """A headland that runs out to the sea and stops in a broken nose."""
        zf = lambda x: z0 + 1.1 * math.sin(x / 1.4 + z0) + max(0, x0 - x) ** 2 * 1.3 - max(0, x - x0 - 5) * .35
        return lambda x, y, z: max(R3.wall(zf, lambda x, z: h + .5 * math.sin(x / 1.6 + z0) + .10 * (x - x0))(x, y, z), (z - z0 - w) * .7)
    R3.render(c, R3.union(head(8.0, 15.5, 4.2, 5), head(6.2, 25, 5.4, 6), head(2.6, 38, 6.0, 8), R3.ball(6.3, 0, 15.6, 1.0, 1.2, 1), R3.ball(3.6, 0, 25, 1.1, 1.7, 1), R3.ball(-5, 0, 22, .9, 1.1, .8), R3.ball(-7.6, 0, 31, 1.4, 2.0, 1.2)),
              RK, (2.6, 1.8, 2.6), 10, (-.6, .62, -.5), .32, grass_top, .6, .32, far=62, near=7, rows=(0, 104), ambient=.06)
    hx, hzz = 9.2, 16.6; y = 4.75                                  # the last house, blue-tiled, on its headland
    c.box(hx, y - .3, hzz, hx + 2.6, y + 1.5, hzz + 1.9, lambda s, t, px: "b0" if (.5 < s < 1.0 and t < 1.35) or (1.6 < s < 2.2 and .8 < t < 1.3) else "haze" if t > 1.6 else "white", lambda s, t, px: "white", None)
    poly3(c, [(hx - .25, y + 1.4, hzz - .25), (hx + 2.85, y + 1.4, hzz - .25), (hx + 2.85, y + 2.5, hzz + .9), (hx - .25, y + 2.5, hzz + .9)], lambda s, t, px: "b1" if s % .36 < .16 else "b0", -.1)
    tree(c, 13.2, 18.2, 2.8, GR, TR, 3, 4.6, "tall"); tree(c, 8.0, 27, 2.8, GR, TR, 5, 5.6, "tall"); tree(c, 10.4, 28, 2.8, GR, TR, 6, 5.8, "tall")
    drift = ["r1", "r2", "r3", "s1"]                              # driftwood
    c.tube((1.4, .18, 9.6), (4.4, .26, 10.6), .20, .12, drift); c.tube((3.2, .22, 10.2), (3.9, .95, 10.4), .09, .04, drift); c.tube((2.2, .2, 9.9), (1.9, .65, 9.6), .07, .03, drift)
    c.tube((4.6, .14, 8.0), (5.8, .18, 8.2), .12, .07, drift)
    rocks(c, [(-.4, 12.6, .5), (.5, 8.4, .42), (6.2, 11.6, .6)], seed=4)
    water(a, c, hz, ("w0", "w1", "white"), {"r0": "w0", "r1": "w0", "r2": "w0", "white": "w1", "g1": "w0"}, .74, 8)
    blades(a, 196, 246, 114, 18, lambda x: -.4 + (x - 196) / 90, GR, 6, 30)
    return a


def route409():
    """The frozen road: a blizzard, knee-deep snow and one lit window."""
    a = Art(dict(s1="a8b4d4", s2="c4cee6", haze="dce4f4", sn="eef4ff", white="ffffff", b0="90a4d0", r0="7c6c84", r1="a08c9c", r2="c4b0b8",
                 wd0="8c6454", wd1="b88c6c", lamp="ffd878", t0="78745c", t1="a8a07c", w0="6c98cc"))
    a.bands([(0, "s1"), (20, "s2"), (40, "haze")])
    hz = 46
    far_range(a, hz, ["s1", "s2", "haze"], [(-6, 15, 4.6, 3.4, 6, 3), (2, 18, 5, 3, 6, 6), (9, 15, 4, 3.6, 6, 8)])
    c = Cam(a, (0, 3.0, 0), 0, 150, 120, hz)

    def hf(x, z):
        return .75 * fbm(x / 4, z / 4, 3) + .35 * math.sin(x / 3 + z / 5) + .02 * z - (.34 if abs(x - trail(z)) < .42 else .0)
    trail = lambda z: -1.2 + 2.4 * math.sin(z / 6.4) + .12 * z

    def paint(x, y, z, v):
        if abs(x - trail(z)) < .40:
            return "s2" if (z * 1.6) % 1 < .55 else "haze"
        return "white" if v > .64 else "sn" if v > .52 else "haze" if v > .40 else "s2"
    ramp = ["r0", "r0", "r0", "r1", "r2", "haze"]
    snow = lambda x, y, z, lit: "white" if lit else "haze"
    cl = lambda x: 27 + 1.5 * math.sin(x / 1.9) - max(0, x - 7) * 1.2 + max(0, 3 - x) ** 1.4 * .7
    R3.render(c, R3.union(R3.wall(cl, lambda x, z: 6.2 + .7 * math.sin(x / 2) + max(0, x - 6) * .3), R3.ball(-5.2, .3, 15, 1.3, 1.3, 1.1), R3.ball(8.4, .2, 11.4, 1.2, 1.3, 1.1)), ramp, (2.6, 1.9, 2.6), 5, (-.6, .6, -.5), .32, snow, .50, .3, far=50, near=6, floor=-1, ambient=.05, tops_rag=.4)
    dunes(c, hf, paint, 60, 2.0)
    X, Z, y = 1.7, 16.2, .35                                      # the Snowbound Lodge: logs, a deep white roof, light in the windows

    def logs(s, t, px):
        if (.5 < s < 1.35 or 2.0 < s < 2.5 and t < 1.7) and (.75 < t < 1.6 or 2.0 < s):
            return "lamp" if s < 1.35 and abs(s - .92) > .05 and abs(t - 1.17) > .05 else "wd0" if s < 1.35 else "lamp" if abs(s - 2.25) < .12 and 1.0 < t < 1.35 else "wd0"
        return "wd0" if t % .36 < max(.07, px * .8) else "wd1"
    c.box(X, y, Z, X + 3.6, y + 2.0, Z + 3.4, logs, None, lambda s, t, px: "wd0")
    c.quad((X, y, Z + 3.4), (0, 0, -3.4), (0, 2, 0), lambda s, t, px: "lamp" if 1.2 < s < 2.1 and .75 < t < 1.6 and abs(s - 1.65) > .06 else "wd0" if t % .36 < .1 else "wd1")
    poly3(c, [(X, y + 2, Z), (X + 3.6, y + 2, Z), (X + 1.8, y + 3.6, Z)], lambda s, t, px: "wd0" if t % .36 < .08 else "wd1")
    for a0, a1, col in ((-.5, 1.8, "white"), (4.1, 1.8, "haze")):
        poly3(c, [(X + a0, y + 1.72, Z - .5), (X + a0, y + 1.72, Z + 3.8), (X + a1, y + 3.85, Z + 3.8), (X + a1, y + 3.85, Z - .5)], col, -.1)
        poly3(c, [(X + a0, y + 1.55, Z - .52), (X + a0, y + 1.95, Z - .52), (X + a1, y + 4.0, Z - .52), (X + a1, y + 3.6, Z - .52)], "sn" if a0 < 0 else "s2", -.2)
    c.box(X + 2.6, y + 2.6, Z + 1.6, X + 3.1, y + 4.5, Z + 2.1, lambda s, t, px: "white" if t > 1.7 else "r1", lambda s, t, px: "r2", lambda s, t, px: "r0")
    sx, sy, sz = c.to((X + .9, y, Z - 1.1))                       # window light on the snow
    for p in a.ell(sx, sy + 2, 13, 3.4):
        if sum(p) % 2 and c.z[min(H - 1, p[1])][p[0]] > Z - 3:
            a.set(*p, "lamp")
    for x, z, h, s in ((-3.6, 18.5, 4, 1), (-8.0, 21, 4.6, 2), (-5.4, 10.0, 3.6, 3), (6.8, 19, 4, 4), (10.6, 18, 4.6, 5)):
        c.tube((x, 0, z), (x, 1.4, z), .16, .14, ["wd0", "wd0", "wd1"])
        for k in range(4):                                        # dry trees, each tier under its own snow
            t = k / 3
            puff(c, (x, h * (.34 + .50 * t), z - .05 * k), h * (.27 - .14 * t), ["t0", "t0", "t1"], s + k, 1.2)
            puff(c, (x - .05, h * (.40 + .50 * t), z - .05 * k - .03), h * (.21 - .11 * t), ["haze", "white", "white"], s + k + 9, 1.35)
    for k in range(200):                                          # the wind, driving left
        x, yy = W * _h(k, 1, 7), H * _h(k, 2, 7); n = 2 + int(5 * _h(k, 3, 7) ** 2)
        for q in range(n):
            a.set(x + q, yy - q // 3, "white")
    haze(a, 34, 58, ("haze",), 4, .66, 50, 5); haze(a, 92, H, ("white",), 9, .66, 50, 5)
    return a


def thorn_row(c, spots, gr, tr, seed):
    for i, (x, z, h, lean) in enumerate(spots):
        c.tube((x, -.1, z), (x + lean * .35, h * .42, z), h * .050, h * .038, tr)
        for k in range(4):
            an = -1.1 + k * .75
            q = (x + lean + math.sin(an) * h * .34, h * (.72 + .16 * math.cos(an)), z + (k % 2) * .4)
            m = (x + lean * .35, h * .40, z)
            c.tube(m, q, h * .028, h * .014, tr)
            c.tube(((m[0] + q[0]) / 2, (m[1] + q[1]) / 2, z), (q[0] + lean * .5, h * .62, z), h * .014, h * .006, tr)


def route410():
    """The locals' path: thorn trees meeting overhead, and daylight at the far end."""
    a = Art(dict(g0="7c8058", g1="a49c54", g2="ccbc68", g3="ecdc90", t0="84685c", t1="a88870", t2="ccac8c", s0="c4a87c", s1="e4cc98", s2="f8ecbc",
                 haze="f0f0c8", white="fffff0", far="c4c48c", sh="98885c"))
    a.bands([(0, "far")])
    hz = 48
    c = Cam(a, (0, 2.0, 0), 0, 140, 128, hz)
    a.fill({p for p in a.ell(128, 44, 48, 34) if sum(p) % 2}, "haze"); a.fill(a.ell(128, 44, 36, 25), "haze"); a.fill(a.ell(128, 44, 21, 17), "white")
    way = lambda z: .9 * math.sin(z / 5) * min(1, 16 / max(z, 1))

    def floor(x, z, px):
        e = abs(x - way(z)) + .3 * (noise(z * 1.5, x, 4) - .5)
        dap = noise(x * .9 + 3, z * .55, 9) > .60                 # light falling through
        if z > 30:
            return "haze" if e < 2.6 else "g3"
        if e < 1.05:
            return "s2" if dap or z > 22 else "s1" if z > 13 else "s0"
        n = fbm(x / 1.5, z / 1.5, 6)
        if dap and e < 3.6:
            return "g3" if n > .5 else "g2"
        return "g1" if n > .52 else "sh" if n > .3 else "g0"
    c.ground(0, floor, 60)
    tr, gr = ["t0", "t0", "t1", "t2"], ["g0", "g1", "g2"]
    for z in (30, 26, 22.5, 19, 16, 13.2, 10.6, 8.2, 6.2):
        for s in (-1, 1):
            j = _h(int(z * 3), s + 2, 5)
            x = way(z) + s * (2.5 + 1.1 * j)
            lean = -s * (.9 + .5 * j)
            h = 5.0 + .9 * j
            pale = z > 18
            thorn_row(c, [(x, z, h, lean)], gr, ["t1", "t1", "t2"] if pale else tr, int(z))
            for k in range(7):                                    # the canopy, closing over the path
                u = k / 6
                puff(c, (x + s * 2.6 - s * u * 4.6, h * (.62 + .36 * math.sin(u * 2.2)), z + .3 * (k % 2)), .95 + .5 * _h(k, int(z), 3), ["g2", "g3", "haze"] if z > 24 else ["g1", "g2", "g3"] if pale else gr, int(z * 5) + k, 1.35)
            for k in range(3):
                puff(c, (x + s * (1.0 + k * 1.1), .5 + .3 * _h(k, int(z), 4), z + .4), .7, ["g1", "g2", "g3"] if pale else gr, int(z * 7) + k, 1.5)
    for x0, w in ((118, 5), (134, 7), (150, 4)):                   # slanting shafts
        for y in range(16, 92):
            for q in range(w):
                x = x0 + q - (y - 16) * .42
                if (int(x) + y) % 2 and y < 92 - q:
                    a.set(x, y, "haze" if y < 60 else "s2")
    rocks(c, [(-1.9, 7.4, .42), (2.1, 9.4, .36)], ["t0", "t0", "t0", "t1", "t2", "s2"], 4)
    blades(a, -6, 56, 114, 22, lambda x: .5 - x / 90, gr, 4, 40); blades(a, 196, 246, 114, 22, lambda x: -.5 + (x - 196) / 90, gr, 6, 36)
    return a


# ------------------------------------------------------------------ shrines, wood, delta, tunnels, lakes
def rimba_wood():
    """Trees packed so thick it's dark at noon, and the one spring with its moss rock."""
    a = Art(dict(g0="788054", g1="a4a050", g2="d4c464", g3="f0e094", t0="806458", t1="a4846c", t2="ccac88", w0="5894b0", w1="8cc4d0", white="fffff0",
                 m0="588c5c", m1="88b46c", s0="b8a068", far="b4bc80", r1="a89894"))
    hz = 46
    a.bands([(0, "far")])
    c = Cam(a, (0, 2.1, 0), 0, 145, 120, hz)
    a.fill({p for p in a.ell(78, 34, 36, 36) if sum(p) % 2}, "g3"); a.fill(a.ell(78, 32, 26, 28), "g3")
    pool = lambda x, z: math.hypot((x - 2.0) / 3.3, (z - 11.2) / 2.6) + .16 * (noise(x, z, 5) - .5) + .05 * math.sin(x * 2 + z)

    def floor(x, z, px):
        q = pool(x, z)
        if q < 1:
            return None
        if q < 1.07 + px:
            return "t1" if q < 1.04 else "s0"
        dap = noise(x * .7 + 5, z * .45, 9) > .62
        n = fbm(x / 1.4, z / 1.6, 6)
        if z > 26:
            return "g3" if n > .5 else "g2"
        if dap:
            return "g3" if n > .46 else "g2"
        return "g1" if n > .40 else "g0"
    c.ground(0, floor, 60)
    for i in range(26):                                           # far trunks, pale in the light
        x, z = -18 + 1.5 * i + .8 * _h(i, 1, 4), 30 + 8 * _h(i, 2, 4)
        c.tube((x, 0, z), (x + .3, 12, z), .34, .28, ["far", "g2", "g3"])
    for i, (x, z) in enumerate(((-11.5, 22), (-8.2, 25), (-3.4, 26), (.6, 23.5), (4.8, 25), (8.4, 22), (12.2, 24))):
        c.tube((x, -.1, z), (x + .2, 12, z), .62, .50, ["t1", "t1", "t2"])
        puff(c, (x - .8, .5, z - .5), 1.0, ["g1", "g2", "g3"], i, 1.6)
    R3.render(c, R3.union(R3.ball(4.5, .5, 12.6, 1.45, 1.5, 1.2), R3.ball(5.7, .2, 11.6, .7, .6, .6)), ["t0", "t0", "t0", "t1", "r1", "t2"], (2.4, 1.6, 2.4), 4, (-.6, .6, -.5), .16,
              lambda x, y, z, lit: ("m1" if lit and noise(x * 3, z * 3, 3) > .35 else "m0"), .35, 0, far=20, near=6, shadows=False, ambient=.05)

    def giant(x, z, r, seed):
        """A trunk with buttress roots and a crown out of sight."""
        def bark(s, y, px):
            v = noise(s * 4.5, y * .55, seed) * .5 - s * .42 + .25
            return "m0" if s > .1 and y < 1.6 + .8 * noise(s * 3, 1, seed) and noise(s * 5, y * 2, seed + 1) > .42 else "t2" if v > .62 else "t1" if v > .28 else "t0"
        c.cyl(x, z, r, -.1, 14, bark)
        for k, q in enumerate((-1.5, -.8, .5, 1.3)):
            m = (x + q * r * .78, .55, z - r * 1.0)
            c.tube((x + q * r * .52, 1.9, z - r * .8), m, r * .20, r * .30, ["t0", "t0", "t1"]); c.tube(m, (x + q * r * 1.6, -.1, z - r * 1.4), r * .30, r * .16, ["t0", "t0", "t1"])
    giant(-6.4, 12.6, .95, 3); giant(8.8, 14.6, 1.05, 5); giant(-10.4, 15.5, .9, 8); giant(5.9, 7.2, .78, 7)
    for i, (x, y, z, r) in enumerate(((-9, 7.2, 18, 2.2), (-5, 7.6, 17, 2.2), (-1.2, 8.2, 19, 2.0), (3.2, 7.8, 18, 2.2), (7, 7.2, 16, 2.2), (11, 7.4, 18, 2.4), (-7.4, 5.9, 12, 1.5), (-3.8, 6.1, 13, 1.4), (4.6, 5.6, 11, 1.4), (7.4, 4.9, 9.4, 1.4), (-9, 4.6, 12, 1.2))):
        puff(c, (x, y, z), r, ["g0", "g1", "g2"], i + 20, 1.6)
    for i, (x, z, r) in enumerate(((-4.6, 13.4, .7), (-8.2, 11.6, .8), (6.8, 12.8, .7), (-2.2, 15.4, .6), (9.2, 11.8, .8))):
        puff(c, (x, .35, z), r, ["g0", "g1", "g2"], i + 50, 1.6)
    water(a, c, hz + 14, ("w0", "w1", "white"), {"t0": "w0", "t1": "w0", "t2": "w0", "m1": "m0", "g3": "w1", "g2": "w1", "g1": "w0"}, .80, 5)
    for x0, w in ((92, 6), (112, 9), (136, 5)):                    # shafts of light on the spring
        for y in range(0, 88):
            for q in range(w):
                x = x0 + q + y * .34
                if (int(x) + y) % 2 and c.z[y][min(W - 1, int(x))] > 9:
                    a.set(x, y, "g3")
    blades(a, -6, 66, 114, 24, lambda x: .5 - x / 90, ["g0", "g1", "g2"], 4, 44); blades(a, 206, 246, 114, 18, -.4, ["g0", "g1", "g2"], 6, 22)
    return a


def tanoby_delta():
    """Five sealed chambers on their islets, seen between two pillars of Unown writing."""
    a = Art(dict(sky="b0b8ec", sk2="dcd0f4", haze="f8e4ec", white="ffffff", w0="5c80cc", w1="90b4ec", s0="dcbc80", s1="f4e4b0", b0="a08858", b1="d0b878", b2="ecdca0",
                 r1="b88474", r2="d8a890", c0="484860", g1="b8a854"))
    hz = 42
    a.bands([(0, "sky"), (16, "sk2"), (32, "haze")])
    sun(a, 126, 22, 10, "white", "haze", "haze")
    cumulus(a, 40, 38, 46, 14, ["sk2", "haze", "white"], 5); cumulus(a, 208, 36, 36, 12, ["sk2", "haze", "white"], 9)
    c = Cam(a, (0, 4.0, 0), 0, 150, 120, hz)
    isles = [(0, 24.5, 5.6, 4.6, 1.45), (-11.0, 33, 4.2, 3.4, 1.15), (12.2, 31, 4.2, 3.4, 1.15), (-9.2, 18.0, 2.8, 2.2, .85), (9.6, 17.0, 2.8, 2.2, .85)]

    def land(x, z, px):
        near = z - 9.6 - .7 * math.sin(x / 1.6) - .05 * x * x
        if near < 0:
            return "s0" if near > -.4 or noise(x, z, 4) > .70 else "s1"
        if near < .3:
            return "white"
        for cx, cz, rx, rz, _ in isles:
            q = math.hypot((x - cx) / rx, (z - cz) / rz) + .10 * (noise(x, z, 3) - .5)
            if q < 1:
                return "s1" if q < .90 and noise(x, z, 5) < .66 else "s0"
            if q < 1.06 + px * .5:
                return "white"
        return None
    c.ground(0, land, 60)
    for i, (cx, cz, rx, rz, k) in enumerate(isles):
        R3.render(c, R3.union(R3.ball(cx - .2 * k, 0, cz + 1.6 * k, 2.3 * k, 3.0 * k, 1.3 * k), R3.ball(cx + 1.5 * k, 0, cz + 1.4 * k, 1.5 * k, 1.9 * k, 1.1 * k)), ["r1", "r1", "r1", "r2", "r2", "s1"],
                  (2.2 * k, 1.7 * k, 2.2 * k), 4 + i, (-.6, .6, -.5), .22 * k, lambda x, y, z, lit: "s1" if lit else "s0", .75, .3, far=cz + 8, near=cz - 4, ambient=.08)

        def brick(s, y, px, k=k):
            if abs(s) < .40 and y < 1.12 * k:
                return "c0" if abs(s) < .30 and y < 1.0 * k else "b0"
            if .40 < abs(s) < .56 and y < 1.25 * k:
                return "b2" if s < 0 else "b1"
            an = math.asin(max(-1, min(1, s)))
            if y % (.40 * k) < max(.05, px * .9) or (an * 2.4 + int(y / (.40 * k)) % 2 * .5) % 1 < px * 1.1:
                return "b0"
            return "b2" if s < -.1 else "b1" if s < .7 else "b0"
        for j in range(9):                                        # the dome, in courses
            t = j / 9; y0, y1 = 1.25 * k + .95 * k * t, 1.25 * k + .95 * k * (t + 1 / 9)
            c.cyl(cx, cz, 1.35 * k * math.sqrt(1 - (t + .02) ** 2), y0, y1 + .02, brick, "b2")
        c.cyl(cx, cz, 1.35 * k, 0, 1.27 * k, brick)

    def pillar(x, z, h, seed):
        """A slab of pale brickwork with Unown-like marks: an eye and strokes."""
        w = h * .26

        def face(s, t, px):
            u = s / w
            if u < .10 or t > h * .965:
                return "b2"
            if u > .90 or .18 > u or u > .82 or t > h * .93:
                return "b1" if u < .9 else "b0"
            g = (t / (h * .30)) % 1 - .5; m = int(t / (h * .30))
            q = math.hypot((u - .5) * .9, g * 1.1)
            if abs(q - .23) < .055 or q < .07:
                return "b0"
            r = _h(m, 1, seed)
            if .28 < abs(g) < .42 and abs(u - .5 - (.16 if r > .5 else -.16) * (1 if g > 0 else -1)) < .05:
                return "b0"
            return "b0" if abs(abs(g) - .48) < .02 else "b1" if noise(u * 3, t * 2, seed) > .68 else "b2"
        c.quad((x, -.1, z), (w, 0, 0), (0, h, 0), face)
        c.quad((x + w, -.1, z), (0, 0, w * .7), (0, h, 0), lambda s, t, px: "b0" if t % (h * .1) > px else "c0")
        c.quad((x, -.1, z + w * .7), (0, 0, -w * .7), (0, h, 0), lambda s, t, px: "b1" if t % (h * .1) > px * 1.2 else "b0")
    pillar(-5.4, 8.2, 5.0, 3); pillar(4.2, 8.2, 5.0, 8)
    for x, z in ((-2.9, 20.4), (1.9, 20.4)):
        pillar(x, z, 3.0, int(x) + 30)
    water(a, c, hz, ("w0", "w1", "white"), {"r1": "w0", "r2": "w0", "b0": "w0", "b1": "w0", "b2": "w1", "s1": "w1"}, .75, 8)
    blades(a, 92, 150, 114, 9, lambda x: (x - 120) / 60, ["b0", "g1", "b2"], 4, 22)
    return a


def lake(pal, isle, hills, trees, moon=None, high=0.0):
    """One of the three lakes: a still round water in green country, with a rock on an islet and a way in."""
    a = Art(pal)
    hz = 44
    a.bands([(0, "s1"), (18, "s2"), (34, "haze")])
    moon and sun(a, *moon)
    c = Cam(a, (0, 3.4, 0), 0, 150, 120, hz)
    R = lambda x, z: math.hypot(x / 15.5, (z - 22) / 13.0) + .07 * (noise(x / 2.5, z / 2.5, 5) - .5)
    ix, iz = isle

    def land(x, z, px):
        q = math.hypot((x - ix) / 4.3, (z - iz) / 2.9) + .12 * (noise(x, z, 3) - .5)
        if q < 1:
            return "sand" if q > .80 else "g2" if noise(x, z, 6) > .4 else "g1"
        if R(x, z) < 1:
            return None
        if R(x, z) < 1.05 + px * .4:
            return "sand"
        n = fbm(x / 2, z / 2.2, 6)
        return "g2" if n > .48 else "g1" if n > .26 else "g0"
    c.ground(0, land, 58)
    rk, gr = ["r0", "r0", "r1", "r1", "r2", "r3"], ["g0", "g1", "g2"]
    green = lambda x, y, z, lit: ("g2" if noise(x, z, 5) > .45 else "g1") if lit else "g0"
    zf = lambda x: hills[0] + 1.6 * math.sin(x / 3 + hills[0]) - max(0, abs(x) - 12) * .55
    R3.render(c, R3.union(R3.wall(zf, lambda x, z: hills[1] + high * abs(x) + .9 * math.sin(x / 3.4)), R3.wall(lambda x: zf(x) + 8, lambda x, z: hills[2] + high * 1.6 * abs(x) + 1.3 * math.sin(x / 4 + 2))),
              rk, (3.4, 2.5, 3.4), 7, (-.6, .6, -.5), .4, green, .6, .3, far=74, near=14, rows=(0, 70), ambient=.07)
    adit = R3.tunnel(ix - .3, iz - 1.2, .82, 1.9, 0, 1.5)
    R3.render(c, R3.cut(R3.union(R3.ball(ix, 0, iz + .5, 2.5, 3.3, 1.6), R3.ball(ix + 1.7, 0, iz + .6, 1.5, 2.0, 1.2), R3.ball(ix - 1.9, 0, iz + .7, 1.3, 1.5, 1.1)), adit), rk, (1.9, 1.5, 1.9), 9, (-.6, .6, -.5), .24,
              green, .72, .25, far=iz + 8, near=iz - 6, ambient=.07, dark=lambda x, y, z: "c0" if adit(x, y, z) < .24 and z > iz - 1.0 else None)
    for x, z, h, s in trees:
        tree(c, x, z, h, gr, ["r0", "r0", "r1"], s, 0, "tall")
    ref = dict(r0="w0", r1="w0", r2="w0", r3="w1", g0="w0", g1="w0", g2="w0", sand="w1", c0="w0")
    water(a, c, hz, ("w0", "w1", "white"), ref, .78, 9)
    return a, c, gr


SHORE = [(-13, 36, 5, 1), (-16, 33, 5.4, 2), (-19, 30, 5.4, 3), (14, 36, 5, 4), (17, 33, 5.2, 5), (20, 30, 5.4, 6), (-10, 38, 4.6, 7), (10.4, 38, 4.6, 8)]


def lake_rasa():
    """Mesprit's lake, west of Ube, at first light."""
    a, c, gr = lake(dict(s1="f4c0d0", s2="fcdcd4", haze="fff0dc", white="ffffff", w0="8c90d0", w1="ecb8d0", g0="5c9474", g1="88b878", g2="b8d48c", sand="f0d8a8",
                         r0="946870", r1="b48484", r2="d4a8a0", r3="f0d0c0", c0="50486c"), (2.4, 22), (40, 4.4, 8.2), SHORE, (84, 24, 11, "white", "haze"))
    for x, y, r in ((30, 100, 7), (48, 106, 9), (18, 108, 8)):      # pink blossom on the near bank
        puff(c, ((x - 120) * 8 / 150, 3.4 - (y - 44) * 8 / 150, 8), r * 8 / 150, ["r1", "s1", "white"], x, 1.3)
    blades(a, -6, 76, 114, 15, lambda x: .4 - x / 100, gr, 4, 46); blades(a, 206, 246, 114, 20, -.35, gr, 6, 22)
    return a


def lake_ingat():
    """Uxie's lake, under the dusty high road, in a clear noon."""
    a, c, gr = lake(dict(s1="8cc4f4", s2="b8dcf8", haze="e4f4fc", white="ffffff", w0="5490cc", w1="94ccec", g0="509068", g1="80b864", g2="b8d870", sand="f4dca0",
                         r0="986a60", r1="b88474", r2="d8a890", r3="f4d8bc", c0="48485c"), (-3.4, 20), (36, 5.6, 10.4), [(x * -1, z, h, s + 20) for x, z, h, s in SHORE] + [(9.6, 12.4, 4.6, 31), (12.2, 13.8, 5.0, 32)], None, .06)
    cumulus(a, 60, 12, 30, 9, ["s2", "haze", "white"], 5)
    blades(a, -6, 52, 114, 24, lambda x: .5 - x / 80, gr, 4, 36); blades(a, 186, 246, 114, 13, -.2, gr, 6, 34)
    return a


def lake_tekad():
    """Azelf's lake, out on the point, walled in by cliffs as the moon comes up."""
    a, c, gr = lake(dict(s1="8c94d4", s2="b0b4e4", haze="d8d4f0", white="fffff4", w0="5870b4", w1="98acdc", g0="4c8484", g1="6ca48c", g2="98c49c", sand="d0c4c0",
                         r0="78688c", r1="9484a0", r2="b4a4b8", r3="d8c8d4", c0="444468"), (.6, 23), (34, 5.0, 8.0), [(-15, 25, 4.6, 41), (-12.4, 29, 4.2, 42), (15, 26, 4.6, 43), (-8.8, 10.6, 4.4, 45)], (138, 13, 9, "white", "haze"), .20)
    for k in range(16):
        x, y = int(W * _h(k, 1, 3)), int(26 * _h(k, 2, 3))
        if c.z[y][x] > 1e8 and math.hypot(x - 138, y - 13) > 18:
            a.set(x, y, "white")
    rocks(c, [(5.2, 8.6, .9), (6.8, 9.0, .6), (3.9, 8.0, .36)], ["r0", "r0", "r0", "r1", "r2", "r3"], 5)
    blades(a, -6, 60, 114, 18, lambda x: .4 - x / 90, gr, 4, 40); blades(a, 214, 246, 114, 16, -.3, gr, 6, 18)
    return a


def mouth_light(a, c, pts_fn, tones):
    """Daylight in a cave mouth: pts_fn(x, y) -> 0 at the rim .. 1 in the middle."""
    for y in range(H):
        for x in range(W):
            if c.z[y][x] > 1e8:
                v = pts_fn(x, y)
                a.set(x, y, tones[min(len(tones) - 1, int(max(0, v) * len(tones)))])


def gavani_path():
    """The thunder cave: red and blue crystals grown out of pink rock, charge jumping between them."""
    a = Art(dict(k="54465c", r0="907074", r1="ac8c8c", r2="ccaca8", r3="ecd4cc", r4="fff0e4", a0="b84454", a1="e8707c", a2="ffb8b8", b0="4468c8", b1="6ca0f0", b2="b8dcff", sp="fff48c", white="ffffff", hz="fce4c4"))
    c = Cam(a, (0, 2.2, 0), 0, 140, 120, 50)
    rise = lambda x, z: .22 * noise(x / 1.6, z / 1.6, 3) + .02 * z

    def void(x, y, z):
        w = 6.4 + 1.5 * math.sin(z / 2.6) + 1.2 * noise(z / 1.7, y / 2, 5) - max(0, z - 15) * .42
        roof = 5.6 + 1.0 * math.sin(z / 3.1 + 1) + .9 * noise(x / 1.8, z / 1.8, 8) - max(0, z - 15) * .10
        arch = math.hypot(x / w, max(0, y) / roof) - 1
        return max(arch * 3.2, (rise(x, z) - y) * .9)
    stal = [(-3.6, 12.0, .75), (3.3, 14.2, .8), (.8, 10.8, .5), (-1.8, 16.5, .6)]

    def shape(x, y, z):
        v = -void(x, y, z)
        for sx, sz, r in stal:                                    # hanging rock
            v = min(v, math.hypot(x - sx, z - sz) - r * max(0, (y - 3.4) / 2.4))
        for sx, sz, r, h in ((-5.0, 9.0, 1.0, 2.4), (5.2, 10.4, 1.1, 2.8), (-3.0, 18, 1.0, 2.4)):
            v = min(v, math.hypot(x - sx, z - sz) - r * max(0, 1 - y / h))
        return v * .55
    deep = lambda col, t, x, y: {"r4": "r3", "r3": "r2", "r2": "r1"}.get(col, col) if t > 19 else col
    R3.render(c, shape, ["r0", "r0", "r1", "r1", "r2", "r3"], (2.5, 1.9, 2.5), 6, (-.52, .40, -.75), .26, lambda x, y, z, lit: ("r3" if noise(x * .9, z * .6, 4) > .45 else "r2") if y < 1.6 else None, .70, .28, far=40, near=1.5, floor=-9, shadows=False, ambient=.10, haze=None)
    for y in range(H):                                            # the way on: a lit gap at the back
        for x in range(W):
            if c.z[y][x] > 26:
                d = math.hypot((x - 122) / 24, (y - 44) / 18)
                a.set(x, y, "white" if d < .40 else "r4" if d < .72 else "hz" if d < 1 else "k")
    red, blu = ["a0", "a1", "a2", "white"], ["b0", "b1", "b2", "white"]
    crystals(c, -4.1, 7.7, 3.1, red, 7, 3, .1); crystals(c, -3.1, 12.8, 2.0, red, 5, 8, .3); crystals(c, -2.2, 7.2, 1.0, red, 4, 5, .1)
    crystals(c, 4.5, 8.8, 3.6, blu, 7, 6, .2); crystals(c, 2.9, 13.6, 2.1, blu, 5, 9, .3); crystals(c, 2.5, 7.0, 1.0, blu, 4, 2, .1); crystals(c, -.4, 17.5, 1.6, blu, 4, 4, .4)
    rocks(c, [(-5.4, 7.2, .42), (-3.3, 7.1, .30), (-4.5, 7.0, .24), (5.5, 8.2, .46), (3.6, 8.0, .28), (4.6, 7.9, .22)], ["r0", "r0", "r1", "r1", "r2", "r3"], 4)

    for cx, cy, r, col in ((50, 90, 40, "a2"), (192, 90, 42, "b2")):
        for y in range(70, H):
            for x in range(W):
                d = math.hypot((x - cx) / r, (y - cy) / (r * .40)) + .5 * (noise(x / 7, y / 3, 6) - .5)
                if a.get(x, y) in ("r1", "r2", "r3") and ((d < .55 and (x + y) % 2) or (d < .95 and x % 2 == 0 and y % 2 == 0)):
                    a.set(x, y, col)

    def bolt(pts):
        for (x0, y0), (x1, y1) in zip(pts, pts[1:]):
            a.line(x0, y0 - 1, x1, y1 - 1, "sp"); a.line(x0, y0 + 1, x1, y1 + 1, "sp"); a.line(x0 + 1, y0, x1 + 1, y1, "sp")
        for (x0, y0), (x1, y1) in zip(pts, pts[1:]):
            a.line(x0, y0, x1, y1, "white")
    bolt([(48, 35), (57, 25), (62, 31), (84, 13), (88, 26), (103, 18), (109, 33), (131, 20), (136, 25), (158, 7), (163, 22), (175, 16), (188, 28)])
    for pts in ([(88, 26), (82, 37), (88, 42), (85, 50)], [(136, 25), (147, 34), (144, 42)], [(163, 22), (158, 32)], [(109, 33), (116, 40)]):
        for (x0, y0), (x1, y1) in zip(pts, pts[1:]):
            a.line(x0, y0, x1, y1, "sp")
    return a


def ferrum_shrine():
    """Raw ore and lodestone: iron boulders at the lip of a chasm, under a shaft of daylight."""
    a = Art(dict(k="4c4860", r0="7c7084", r1="988a98", r2="b8a8a8", r3="dccfc4", f0="a08460", f1="c0a47c", f2="dcc49c", b0="48609c", b1="7494d0", b2="b0ccf0", i0="707c90", i1="a0acbc", i2="dce4ec", white="fffff4"))
    c = Cam(a, (0, 3.5, 0), 0, 140, 120, 44)
    lip0, lip1 = (lambda x: 9.2 + .5 * math.sin(x * 1.1) + .6 * noise(x * 1.2, 1, 4)), (lambda x: 14.0 + .7 * math.sin(x * .9 + 2) + .7 * noise(x * 1.1, 2, 4))

    def ground(x, z):
        return -7 if lip0(x) < z < lip1(x) else 0

    def shape(x, y, z):
        w = 7.4 + 1.0 * math.sin(z / 2.2) + 1.1 * noise(z / 1.6, y / 1.8, 5) - max(0, z - 16) * .55
        roof = 6.6 + .8 * math.sin(z / 2.9) + .9 * noise(x / 1.7, z / 1.7, 8)
        v = -max((math.hypot(x / w, max(0, y) / roof) - 1) * 3.4 if y > 0 else (abs(x) - w), z - 24)
        fl = max(y, min(z - lip0(x), 9) if z < (lip0(x) + lip1(x)) / 2 else lip1(x) - z)          # floor, cut by the chasm
        v = min(v, fl, y + 7)
        for sx, sz, r0, r1 in ((-4.4, 17, .9, 1.5), (4.0, 18.5, 1.0, 1.7), (6.0, 8.0, .8, 1.5)):   # pillars of living rock
            v = min(v, math.hypot(x - sx, z - sz) - r0 - (r1 - r0) * abs(y - 3) / 3)
        return v * .55

    def seam(x, y, z):
        """Veins of lodestone run through the walls."""
        q = noise(x * .9 + y * .5, z * .9 - y * .8, 21); e = abs(q - .5) / (.6 + 8 / z)
        if y > .3 and z > 10 and e < .040 and noise(x * .5, z * .5 + y * .4, 33) > .42:
            return "b1" if e < .018 else "b0"
        return None
    flo = lambda x, y, z, lit: ("f2" if fbm(x * .8, z * .7, 4) > .48 else "f1") if -.5 < y < .8 else None
    R3.render(c, shape, ["r0", "r0", "r1", "r1", "r2", "r3"], (2.7, 1.8, 2.7), 9, (-.52, .40, -.75), .24, flo, .70, .28, far=40, near=1.5, floor=-9, shadows=False, ambient=.10,
              dark=lambda x, y, z: "k" if y < -.45 - .6 * noise(x * 1.4, z, 3) else seam(x, y, z))
    iron = ["i0", "i0", "i0", "i1", "i1", "i2"]
    for x, z, r, s in ((-2.6, 7.6, .95, 2), (1.9, 15.6, .9, 5), (-.6, 16.8, .7, 7)):
        R3.render(c, R3.ball(x, r * .8, z, r, r * .95, r), iron, (1.5, 1.3, 1.5), s, (-.45, .75, -.5), .10, far=z + 3, near=z - 3, small=.2, shadows=False, ambient=.08)
        sx, sy, _ = c.to((x + r * .5, 0, z))
        for p in a.ell(sx, sy, r * 150 / z * 1.1, r * 40 / z):
            if a.get(*p) in ("f1", "f2"):
                a.set(*p, "f0")
    for x, z, w in ((-1.0, 7.9, 1.5), (2.9, 15.3, 1.2)):            # seams in the floor, where the iron is drawn
        for y in range(46, H):
            for X in range(W):
                d = c.ray(X, y)
                if d[1] < 0:
                    t = -3.5 / d[1]; wx, wz = d[0] * t, d[2] * t
                    if abs(t - c.z[y][X]) < .9 and abs(wx - x) < w * .5 and abs(wz - z) < .34 + .2 * noise(wx * 3, 1, 4) and a.get(X, y) in ("f0", "f1", "f2"):
                        a.set(X, y, "b2" if noise(wx * 4, wz * 5, 8) > .66 else "b1" if noise(wx * 3, wz * 4, 6) > .42 else "b0")
    for x0, w in ((86, 8), (104, 13), (128, 7)):                   # daylight through a split in the roof
        for y in range(0, 92):
            for q in range(w + y // 14):
                x = int(x0 + q + y * .30)
                if (x + y) % 2 and c.z[y][min(W - 1, x)] > 11 and a.get(x, y) != "k" and (y < 70 or (y // 2) % 2):
                    a.set(x, y, "white" if y < 10 else "r3")
    return a


def regolis_shrine():
    """Under the desert: sand pouring through the roof and settling in heaps."""
    a = Art(dict(k="54404c", r0="986048", r1="b87c54", r2="d8a070", r3="f0c898", s0="d0a460", s1="ecc87c", s2="fce8a8", white="fffce4", f0="a87850", f1="c49464"))
    c = Cam(a, (0, 2.4, 0), 0, 140, 120, 48)
    pours = [(-2.9, 12.4, 3.6, 2.2), (3.6, 17.0, 4.0, 2.6), (5.2, 8.8, 2.4, 1.3)]

    def heap(x, z):
        h = 0
        for px, pz, r, hh in pours:
            d = math.hypot(x - px, (z - pz)) / r
            h = max(h, hh * max(0, 1 - d) ** 1.15)
        return h

    def shape(x, y, z):
        w = 7.0 + 1.2 * math.sin(z / 2.4 + 1) + 1.2 * noise(z / 1.6, y / 1.8, 15) - max(0, z - 17) * .5
        roof = 6.2 + .9 * math.sin(z / 2.7 + 2) + .9 * noise(x / 1.7, z / 1.7, 18)
        v = -max((math.hypot(x / w, max(0, y) / roof) - 1) * 3.4, z - 27)
        v = min(v, y - .12 * noise(x, z, 3))
        return v * .55
    adit = R3.tunnel(-1.6, 23, 1.3, 3.0, 0, 8)
    R3.render(c, shape, ["r0", "r0", "r1", "r1", "r2", "r3"], (2.8, 1.9, 2.8), 12, (-.52, .40, -.75), .26, lambda x, y, z, lit: (("s0" if heap(x * .72, z) > .0 or noise(x * .6, z * .9, 9) > .70 else "f1") if fbm(x * .8, z * .7, 4) > .36 else "f0") if y < .8 else None, .70, .28, far=40, near=1.5, floor=-3,
              shadows=False, ambient=.10, dark=lambda x, y, z: "k" if z > 23 and math.hypot((x + .3) / 1.9, max(0, y) / 3.9) < 1 + .1 * math.sin(y * 3) else None)

    def sand(x, y, z, v):
        rip = math.sin(math.hypot(x - 0, z) * 3 + 2 * noise(x * 1.2, z * 1.2, 4))
        return "white" if v > .80 else "s2" if v > .60 else "s1" if v > .30 else "s0"

    def hf(x, z):
        return heap(x, z) + .10 * noise(x * 1.4, z * 1.4, 6) - .12
    def top(x, y, z, lit):
        e = .1
        gx, gz = (hf(x + e, z) - hf(x - e, z)) / (2 * e), (hf(x, z + e) - hf(x, z - e)) / (2 * e)
        return sand(x, y, z, (.62 * gx + .60 - .30 * gz) / math.sqrt(1 + gx * gx + gz * gz))
    R3.render(c, lambda x, y, z: (y - hf(x, z)) * .6, ["r0"] * 6, (9, 9, 9), 1, (-.6, .6, -.5), 0, top, -2, 0, far=26, near=2, floor=.04, shadows=False)
    for i, (px, pz, r, hh) in enumerate(pours):                   # the falls themselves, from a bright crack in the roof
        sx, y1, d = c.to((px, hh * .9, pz)); _, y0, _ = c.to((px, 5.4, pz)); w = .40 * c.f / d
        for y in range(max(0, int(y0)), int(y1) + 2):
            t = (y - y0) / max(1, y1 - y0)
            ww = w * (.8 + .5 * t ** 2)
            for q in range(int(-ww - 2), int(ww) + 3):
                v = noise((sx + q) / 1.6, y / 9 - i, 5)
                if abs(q) <= ww:
                    a.set(sx + q, y, "white" if v > .62 else "s2" if v > .34 else "s1")
                elif (int(sx + q) + y) % 2:
                    a.set(sx + q, y, "s2")
        if y0 > -6:
            for p in a.ell(sx, max(0, y0), w * 1.5, 2.4):
                a.set(*p, "white")
        for p in a.ell(sx, y1, w * 2.4, w * .8):
            if sum(p) % 2:
                a.set(*p, "white")
    rocks(c, [(-5.4, 8.4, 1.0), (-4.2, 7.4, .5), (1.6, 9.6, .62), (2.5, 10.4, .4), (-.2, 16.2, .7)], ["r0", "r0", "r0", "r1", "r2", "r3"], 4, (-.4, .75, -.55))
    return a


def old_tunnels():
    """Dug by soldiers so that people could cross unseen: props, a lamp, a pick left standing and a pool."""
    a = Art(dict(k="50444c", r0="8c6854", r1="a88468", r2="c8a484", r3="e8ccac", f0="a08060", f1="bc9c78", f2="d8bc94", w0="5478bc", w1="84b0e4", wd0="7c5848", wd1="a87c58", wd2="d0a878", lamp="ffe48c", white="fffff0"))
    c = Cam(a, (0, 1.9, 0), 0, 140, 120, 50)
    cl = lambda z: 1.1 * math.sin(z / 6)
    aL, aR = (lambda z: -1.8 - .62 * (z - 11)), (lambda z: 1.9 + .46 * (z - 11))

    def tube_(x, y, w, h, n):
        return (math.hypot(x / w, max(0, y - .6) / (h - .6)) - 1) * 2.1 + .35 * (n - .5)

    def shape(x, y, z):
        n = noise(x * .9 + z * .7, y * .9 + z * .3, 5)
        main = max(tube_(x, y, 4.2 - max(0, z - 8) * .02, 4.4, n), z - 13.4)
        left = max(tube_(x - aL(z), y, 2.2, 3.6, n), 10 - z, z - 34)
        right = max(tube_(x - aR(z), y, 2.4, 3.7, n), 10 - z, z - 34)
        return -max(min(main, left, right), .08 * noise(x, z, 3) - y) * .6
    pool = lambda x, z: math.hypot((x - 2.7) / 1.5, (z - 8.6) / 1.25) + .16 * (noise(x * 1.4, z * 1.4, 5) - .5)

    def flo(x, y, z, lit):
        if y > .7:
            return None
        q = pool(x, z)
        if q < 1:
            s = noise(x * 1.8, 11 * math.log(z), 4)
            return "white" if s > .78 else "w1" if s > .5 else "w0"
        if q < 1.09:
            return "r0"
        n = fbm(x, z * .8, 4)
        return ("f2" if n > .46 else "f1") if math.hypot(x + 1.2, z - 8.8) < 4.4 else "f1" if n > .40 else "f0"
    dim = {"r3": "r2", "r2": "r1", "r1": "r0", "f2": "f1", "f1": "f0"}

    def hz_(col, t, x, y):
        if t > 24:
            return "k"
        if t > 17.5 or (t > 16.3 and (x + y) % 2):
            return dim.get(dim.get(col, col), dim.get(col, col)) if col in dim else col
        return col
    R3.render(c, shape, ["r0", "r0", "r1", "r1", "r2", "r3"], (2.0, 1.5, 2.0), 8, (-.40, .36, -.84), .18, flo, .70, .30, far=40, near=1.2, floor=-3, shadows=False, ambient=.12, haze=hz_)
    for y in range(H):
        for x in range(W):
            if c.z[y][x] > 24:
                a.set(x, y, "k")
    wd = ["wd0", "wd1", "wd2"]

    def frame(x, z, w, h, slope=0.0):
        """Two props and a cap."""
        for s in (-1, 1):
            c.box(x + s * w - .16, -.05, z, x + s * w + .16, h, z + .3, lambda u, t, px: "wd2" if u < .09 else "wd1" if noise(u * 9, t, 3) < .7 else "wd0", lambda u, t, px: "wd2" if s > 0 else "wd1", lambda u, t, px: "wd0")
        c.box(x - w - .5, h, z - .05, x + w + .5, h + .36, z + .35, lambda u, t, px: "wd2" if t > .26 else "wd1" if t > .08 else "wd0", None, None)
    frame(0, 6.3, 2.75, 2.95); frame(aL(14.6), 14.6, 1.75, 2.9); frame(aR(14.6), 14.6, 1.9, 2.95); frame(aL(20), 20, 1.75, 2.9); frame(aR(20), 20, 1.9, 2.95)
    L = (-.2, 2.2, 6.2)                                          # the lamp on its hook
    sx, sy, d = c.to(L)
    for r, odd in ((24, 1), (15, 0)):
        for p in a.ell(sx, sy, r, r * .85):
            if (sum(p) % 2 and (p[1] // 1) % (2 if odd else 1) == 0) and a.get(*p) != "lamp":
                a.set(*p, "lamp" if not odd else "r3")
    a.line(sx, c.to((L[0], 2.95, 6.2))[1], sx, sy - 5, "wd0"); a.rect(sx - 2, sy - 5, 5, 2, "wd0"); a.rect(sx - 3, sy - 3, 7, 7, "lamp"); a.rect(sx - 1, sy - 2, 3, 5, "white"); a.rect(sx - 3, sy + 4, 7, 2, "wd0")
    c.tube((-2.2, 0, 7.5), (-1.9, 1.6, 7.7), .06, .06, ["wd1", "wd2"])              # a pick and a spade against the prop
    for k in range(9):
        t = k / 8 - .5
        c.tube((-1.9 + t * 1.1, 1.56 - t * t * .8, 7.6), (-1.9 + t * 1.1 + .06, 1.56 - t * t * .8, 7.6), .07 * (1.3 - abs(t)), .06, ["k", "r0", "r2"])
    crate(c, -3.2, 8.8, .9, 0, "wd1", "wd2", "wd0"); crate(c, -2.9, 10.0, .8, 0, "wd1", "wd2", "wd0")
    rocks(c, [(.6, 11.8, .5), (1.2, 12.2, .34), (3.4, 6.6, .36), (-.9, 6.6, .22)], ["r0", "r0", "r0", "r1", "r2", "r3"], 4, (-.25, .7, -.65))
    return a


PLACES = [("route401", "Route 401"), ("route402", "Route 402"), ("route403", "Route 403"), ("route404", "Route 404"), ("route405", "Route 405"),
          ("route406", "Route 406"), ("route407", "Route 407"), ("route408", "Route 408"), ("route409", "Route 409"), ("route410", "Route 410"),
          ("gavani_path", "Gavani Path"), ("ferrum_shrine", "Ferrum Shrine"), ("regolis_shrine", "Regolis Shrine"), ("rimba_wood", "Rimba Wood"),
          ("tanoby_delta", "Tanoby Delta"), ("old_tunnels", "Old Tunnels"), ("lake_rasa", "Lake Rasa"), ("lake_ingat", "Lake Ingat"), ("lake_tekad", "Lake Tekad")]
