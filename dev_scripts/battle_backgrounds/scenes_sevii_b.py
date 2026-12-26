"""Sevii, Islands Five to Seven: battle backgrounds for each place, drawn from its finished map.

Original FRLG layouts: Five Island's town on its ledge and the punks' warehouse on the Meadow, the Memorial
Pillar in its walled garden, Six Island under its mountain, the Water Path, Ruin Valley's Dotted Hole, the
Green Path's wood, Outcast Island, Pattern Bush, Altering Cave, Seven Island's harbour, the canyon, the
Tanoby islets and the chambers inside them. As in scenes_v1: the pads on open floor, the landmark up and to
the right round the enemy, quieter than a map preview. Caves and chambers have no night.
"""
import math

import bbkit as B
from bbkit import BArt, H, W, _h, noise, sx
import rock3d as R3
from persp import blades
from scenes_v2 import cumulus
from world import fbm, gable, poly3, puff, tree, water

LIT = (-.6, .62, -.5)
ROCK = ["r0", "r0", "r1", "r1", "r2", "r3"]
SKY = dict(sky="80b8f0", sk2="b8dcf8", white="fffff4")
SEA = dict(w0="3c6cc0", w1="5c90d8", w2="98c4f0")
SAND = dict(s0="c0a070", s1="dcc08c", s2="ecd8a8", s3="f8ecc8")
GRASS = dict(g0="2c6448", g1="448c58", g2="6cb064", g3="a0d47c")
CLIFF = dict(r0="6c4844", r1="8c6058", r2="b08070", r3="d0a490")
NIGHT_SKY = dict(sky="1c2a58", sk2="2c4474", white="c0cce4", w0="102448", w1="1c3864", w2="34548c")


def pal(*ds, **kw):
    out = {}
    for d in ds:
        out.update(d)
    out.update(kw)
    return out


def sky(a, hz, clouds=(), lo=12):
    a.bands([(0, "sky"), (hz - lo, "sk2")])
    for cx, base, w, h, sd in clouds:
        cumulus(a, sx(cx), base, w, h, ["sk2", "white", "white"], sd)


def grass_top(x, y, z, lit):
    return ("g2" if noise(x * .8, z * .8, 5) > .42 else "g1") if lit else "g0"


def ledge(c, zf, h, top=grass_top, seed=3, ramp=ROCK, far=90, near=6, size=(2.4, 1.7, 2.4), rows=(0, H), ambient=.12, bulge=.30):
    """A cliff whose foot runs along z = zf(x), as high as h(x) (or h), its top painted by top()."""
    hf = h if callable(h) else (lambda x, h=h: h)
    return R3.render(c, R3.wall(zf, lambda x, z: hf(x)), ramp, size, seed, LIT, bulge, top, .55, .30,
                     far=far, near=near, rows=rows, floor=-2, ambient=ambient)


def sea_rocks(c, spots, ramp=("k0", "k0", "k0", "k1", "k1", "k2"), seed=5):
    """The FRLG sea rocks: low grey boulders standing out of the water, foam laid on after the sea."""
    if not spots:
        return
    f = R3.union(*[R3.ball(x, .1 * r, z, r * 1.25, r * .75, r) for x, z, r in spots])
    R3.render(c, f, list(ramp), (1.4, 1.1, 1.4), seed, LIT, .15, far=120, near=3, small=.2, ambient=.05, shadows=False)


def foam(a, sea, solid, col="white", seed=7, reach=2):
    """Surf where the sea touches the rocks and the sand."""
    out = []
    for y in range(1, H):
        for x in range(1, W - 1):
            if a.get(x, y) in sea:
                for i, j in ((1, 0), (-1, 0), (0, -1), (reach, 0), (-reach, 0), (0, -2)):
                    if a.get(x + i, y + j) in solid:
                        if noise(x / 2.5, y / 1.5, seed) > .3:
                            out.append((x, y))
                        break
    for q in out:
        a.set(*q, col)


def house(c, x, z, w, d, h, rh, y=0.0, roof=("q0", "q1", "q2"), wall=("h0", "h1"), win="win", door="t0", n_win=2):
    """A Sevii house as the FRLG maps draw it: pale walls, a window or two, a door, the roof with its ridge along x."""
    x0, x1, z0, z1 = x - w / 2, x + w / 2, z, z + d

    def front(s, t, px):
        if t < .25:
            return wall[0]
        dx = abs(s - w * .30)
        if dx < .55 and t < 1.7:
            return door if dx < .45 and t < 1.6 else wall[0]
        for k in range(n_win):
            cx = w * (.62 + .24 * k) if n_win > 1 else w * .72
            if abs(s - cx) < .55 and .85 < t < 1.75:
                return wall[0] if abs(s - cx) > .45 or t < .95 or t > 1.65 else win
        return wall[1]

    def end(s, t, px):
        return wall[0]
    L = math.hypot(d / 2 + .3, rh)

    def rf(s, u, px):
        if u < .18:
            return roof[0]
        if u > L - .2:
            return roof[2]
        if s % .7 < max(.12, px * .9):
            return roof[0]
        return roof[2] if u > L * .55 else roof[1]
    gable(c, x0, z0, x1, z1, y, h, rh, front, end, rf, .32)


def tuft_row(a, c, spots, ramp=("g0", "g1", "g2"), size=1.0, seed=3):
    """Tall grass clumps on the floor at world points (x, z)."""
    for k, (x, z) in enumerate(spots):
        X, Y, Z = c.to((x, 0, z))
        a.tuft(X, Y, ramp, 9, max(4, size * 70 / Z), 1.25, seed + k, max(1.2, size * 14 / Z))


def flowers(a, c, spots, cols=("o0", "o1"), seed=4):
    for k, (x, z) in enumerate(spots):
        X, Y, Z = c.to((x, 0, z))
        r = max(1, int(5 / Z * 10) // 4)
        for q in range(3):
            fx, fy = X + (q - 1) * (2 + r), Y - (q % 2) * 2
            a.set(fx, fy, cols[0]); a.set(fx + 1, fy, cols[1]); a.set(fx, fy - 1, cols[1])
            if r > 1:
                a.set(fx - 1, fy, cols[0]); a.set(fx, fy + 1, cols[0])


def keep_pads(a):
    return {q: a.get(*q) for m in a.pads.values() for q in m}


# ------------------------------------------------------------------ Five Island
def grass_floor(x, z, px, seed=7):
    """Short grass: one green with small lighter patches, as the FRLG ground tiles read from a distance."""
    n = noise(x / 1.3, z / 1.3, seed) * .55 + noise(x / 4, z / 4, seed + 2) * .45
    return "g3" if n > .64 else "g2"


def five_island():
    """Five Island from its beach: the sand round the west shore, the ledge with its stone stair, the town on
    top (red-roofed houses, round trees), the sea and its rocks out to the left. Map: data/maps/FiveIsland."""
    a = BArt(pal(SKY, SEA, SAND, GRASS, CLIFF, q1="c05040", q2="e07858", win="88b0d8"))
    hz = 30
    sky(a, hz, ((40, 25, 44, 12, 5), (196, 15, 22, 7, 3)))
    c = B.cam(a, 2.4, hz)
    pe, pp = B.pads(c)
    shore = lambda z: -5.2 - .26 * z + 1.0 * math.sin(z / 3.4) + .5 * noise(z, 2, 3)
    zf = lambda x: 28 + .8 * math.sin(x / 3.1) + .4 * noise(x, 1, 4) + max(0, -1 - x) * 1.2
    top_h = lambda x: 3.6 + .2 * math.sin(x / 2.3)

    def land(x, z, px):
        e = x - shore(z)
        if e < 0:
            return None
        if e < 1.2:
            return "s1" if noise(x * 1.4, z, 9) > .5 else "s0"
        n = fbm(x / 2.6, z / 2.6, 7)
        return "s2" if n > .58 else "s3"
    c.ground(0, land, 160)

    def town(x, y, z):
        return max((zf(x) - z + y * .10) * .62, (y - top_h(x)) * .8, (shore(z) + 1.5 - x) * .6)
    R3.render(c, town, ROCK, (2.4, 1.7, 2.4), 4, LIT, .30, grass_top, .55, .30, far=120, near=10, floor=-2, ambient=.12)
    for k in range(8):                                            # the stair up into the town
        z0, y1 = zf(7.2) - 2.6 + k * .33, top_h(7.2) * (k + 1) / 8
        c.box(6.0, 0, z0, 8.6, y1, z0 + .35, lambda s, t, px, y1=y1: "s3" if t > y1 - .14 else "s1", None, lambda *_: "s0", lambda *_: "s3")
    hs = dict(roof=("r0", "q1", "q2"), wall=("s1", "s3"), door="r0")
    house(c, 15.0, zf(15.0) + 2.6, 7.4, 4.4, 2.6, 2.0, top_h(15), **hs)
    house(c, 27.5, zf(27.5) + 4.0, 6.6, 4.2, 2.5, 1.9, top_h(27.5), **hs)
    for x, zz, hh, sd in ((21.2, 3.4, 4.6, 3), (1.0, 3.0, 4.2, 5), (-4.5, 4.0, 3.8, 8)):
        tree(c, x, zf(x) + zz, hh, ("g0", "g1", "g2"), ("r0", "r0", "r1"), sd, top_h(x))
    sea_rocks(c, [(-16, 24, 1.0), (-13, 38, 1.2), (-26, 46, 1.5), (-17, 60, 1.4), (-34, 70, 1.8)], ROCK)
    water(a, c, hz, ("w0", "w1", "w2"), {"white": "w2", "sk2": "w2", "r3": "w1", "r2": "w0"}, .78, 9)
    foam(a, ("w0", "w1"), ("r0", "r1", "r2", "r3", "s0", "s1"))
    for x in range(W):
        if a.get(x, hz) in ("w0", "w1"):
            a.set(x, hz, "w2")
    B.draw_pads(a, c, ("s0", "s1", "s2", "s3", "white"))
    B.pad_rims(a, "s0", "s1")
    a.night.update(NIGHT_SKY, win="f8d878")
    return a


# ------------------------------------------------------------------ Five Isle Meadow
def five_meadow():
    """Five Isle Meadow: open grass and tall grass, a dark wood all round, and the old warehouse in the trees,
    sprayed by the local punks. Map: data/maps/FiveIsland_Meadow."""
    a = BArt(pal(SKY, GRASS, g4="cce8a0", f0="2c5448", f1="3c7058", f2="5c9468", t0="5c4438",
                 m0="6c7480", m1="98a0a8", m2="c4c8cc", d0="7c4c34", d1="a4643c", d2="c8844c",
                 p0="d0587c", p1="48b0a8", p2="e8c850"))
    hz = 32
    sky(a, hz, ((52, 22, 40, 11, 6), (206, 12, 22, 6, 2)), 14)
    c = B.cam(a, 2.2, hz)
    pe, pp = B.pads(c)
    c.ground(0, lambda x, z, px: grass_floor(x, z, px, 6), 90)
    # the warehouse, up and to the right in a gap in the trees
    wx, wz, ww, wd, wh = 17.5, 31.5, 12.0, 7.0, 3.9

    def wall_(s, t, px):
        if t < .25:
            return "m0"
        if abs(s - ww * .42) < 1.7 and t < 2.6:                  # the rolling shutter
            if abs(s - ww * .42) > 1.55 or t > 2.45:
                return "m0"
            return "m0" if (t / .24) % 1 < .3 else "m1"
        # the punks' spray paint: blobs and loops, no letters
        for k, (cx, cy, r, col) in enumerate(((1.5, 1.4, .95, "p0"), (3.0, 1.0, .7, "p1"), (8.4, 1.5, 1.05, "p2"), (10.0, .95, .75, "p0"), (7.4, 2.6, .6, "p1"), (2.2, 2.9, .55, "p2"))):
            d = math.hypot(s - cx, (t - cy) * 1.4) + .25 * (noise(s * 3, t * 3, k) - .5)
            if d < r and (d > r * .55 or k % 2):
                return col
        return "m1" if (s / .5) % 1 > .12 else "m0"
    c.quad((wx - ww / 2, 0, wz), (ww, 0, 0), (0, wh, 0), wall_)
    c.quad((wx - ww / 2, 0, wz + wd), (0, 0, -wd), (0, wh, 0), lambda s, t, px: "m2" if (s / .5) % 1 > .14 else "m1")
    L = math.hypot(wd / 2 + .35, 1.5)
    gable(c, wx - ww / 2, wz, wx + ww / 2, wz + wd, 0, wh, 1.5, lambda *_: None, lambda s, t, px: "m1",
          lambda s, u, px: "d0" if u < .2 or s % .55 < max(.1, px) else "d2" if u > L * .6 else "d1", .35)
    # the wood: a ring of tall trees behind, thinning to the sides, clear of the warehouse's front
    for k in range(52):
        x = -44 + 88 * _h(k, 1, 9)
        z = 31 + 22 * _h(k, 2, 9)
        if abs(x - wx) < ww / 2 + 2.5 and z < wz + wd + 4:
            continue
        tree(c, x, z, 7 + 3 * _h(k, 3, 9), ("f0", "f1", "f2"), ("t0", "t0", "d0"), k, 0, "tall")
    for x, z, h, sd in ((-15, 17, 7.5, 41), (-21, 24, 8, 42), (-10.5, 29, 7, 44)):
        tree(c, x, z, h, ("f0", "f1", "f2"), ("t0", "t0", "d0"), sd, 0, "tall")
    B.draw_pads(a, c, ("g1", "g2", "g3", "g4", "g4"))
    B.pad_rims(a, "g1", "g0")
    tuft_row(a, c, [(-9, 9), (-7.2, 12.5), (-13, 20), (-5, 27), (25, 15)], ("g0", "g1", "g2"), 1.0, 5)
    blades(a, sx(-10), sx(34), 74, 12, .25, ("g0", "g1", "g2"), 3, 26)
    blades(a, sx(214), sx(252), 104, 14, -.3, ("g0", "g1", "g2"), 6, 24)
    a.night.update(NIGHT_SKY)
    return a


# ------------------------------------------------------------------ Memorial Pillar
def memorial_pillar():
    """The Memorial Pillar on Five Island's south tip: a walled garden of grass, the grey stone stacked in its
    sandy square, orange flowers and brown boulders round it, the rock wall behind and the sea past its end.
    Map: data/maps/FiveIsland_MemorialPillar."""
    a = BArt(pal(SKY, SEA, GRASS, CLIFF, s1="dcc08c", s2="ecd8a8", s3="f8ecc8",
                 k0="5c6070", k1="80889c", k2="a8b0c0", k3="d4d8e0", o0="e86c3c", o1="f8b058", g4="c8e6a0"))
    hz = 31
    sky(a, hz, ((36, 24, 40, 11, 4), (140, 12, 18, 5, 9)), 13)
    c = B.cam(a, 2.4, hz)
    pe, pp = B.pads(c)
    px_, pz_ = 16.0, 28.5                                         # the pillar
    shore = lambda z: -15 - .25 * z + .8 * math.sin(z / 3)
    zf = lambda x: 34 + .8 * math.sin(x / 2.7) + .5 * noise(x, 2, 6) + max(0, -9 - x) * 2.4

    def flo(x, z, px):
        if x < shore(z):
            return None
        if x < shore(z) + 2.2:
            return "s2" if noise(x * 1.5, z, 3) > .5 else "s1"
        if abs(x - px_) < 3.4 and abs(z - pz_) < 3.2:
            return "s2" if noise(x * 2, z * 2, 3) > .5 else "s3"
        if abs(x - px_) < 3.7 and abs(z - pz_) < 3.5:
            return "s1"
        return grass_floor(x, z, px, 4)
    c.ground(0, flo, 140)
    ledge(c, zf, lambda x: 4.2 + .3 * math.sin(x / 2), seed=6, near=12)
    # the pillar: rough stone rings, each smaller than the last, to a point
    n = 10
    rings = [(.85 * k, 2.3 * (1 - k / (n + .6)) ** .9 + .05) for k in range(n + 1)]
    for (y0, r0), (y1, _) in zip(rings, rings[1:]):
        def stone(s, y, px, y0=y0, y1=y1):
            if y - y0 < max(.10, px * 1.2):
                return "k0"
            v = -s * .8 + .35 * (y - y0) / (y1 - y0) + .25 * (noise(s * 3, y * 3, 4) - .5)
            return "k3" if v > .55 else "k2" if v > .05 else "k1" if v > -.5 else "k0"
        c.cyl(px_, pz_, r0, y0, y1 + .02, stone, "k2")
    R3.render(c, R3.union(*[R3.ball(x, .2, z, r * 1.2, r * .8, r) for x, z, r in ((px_ - 5.6, pz_ - 1.6, .8), (px_ + 5.0, pz_ - .6, .7), (-8, 31, 1.0), (-13, 20, .9))]),
              ROCK, (1.6, 1.2, 1.6), 4, LIT, .14, far=80, near=4, small=.2, ambient=.06, shadows=False)
    water(a, c, hz, ("w0", "w1", "w2"), {"white": "w2", "sk2": "w2", "r3": "w1", "r2": "w0"}, .78, 5)
    foam(a, ("w0", "w1"), ("r0", "r1", "r2", "r3", "s1", "s2"))
    B.draw_pads(a, c, ("g1", "g2", "g3", "g4", "g4"))
    B.pad_rims(a, "g1", "g0")
    flowers(a, c, [(px_ - 3.8, pz_ - 3.9), (px_ - 1.4, pz_ - 4.1), (px_ + 1.6, pz_ - 4.0), (px_ + 4.2, pz_ - 3.6), (px_ - 4.6, pz_ + 1.0), (px_ + 4.5, pz_ + 1.4)], ("o0", "o1"))
    blades(a, sx(-12), sx(30), 80, 10, .25, ("g0", "g1", "g2"), 3, 20)
    a.night.update(NIGHT_SKY)
    return a


# ------------------------------------------------------------------ Six Island
def six_island():
    """Six Island's green under its mountain: grass and flowers, the dark wood on the left, the long wooden
    house in the middle, the pink rock mountain rising on the right with a white fence at its foot.
    Map: data/maps/SixIsland."""
    a = BArt(pal(SKY, GRASS, CLIFF, g4="cce8a0", f0="244c40", f1="34684c", f2="54905c",
                 d1="84583c", d2="a87850", h1="e8dcc4", win="88b0d8", o0="e0603c", o1="f8b058"))
    hz = 31
    sky(a, hz, ((86, 24, 40, 11, 7),), 13)
    c = B.cam(a, 2.3, hz)
    pe, pp = B.pads(c)
    c.ground(0, lambda x, z, px: grass_floor(x, z, px, 8), 120)
    # the mountain: a high mass of pink rock on the right, its foot well back from the green
    mf = lambda x: 33 + 1.2 * math.sin(x / 3.3) + .6 * noise(x, 1, 3) - max(0, x - 24) * .7 + max(0, 17.5 - x) * 2.0
    mt = lambda x: 4.5 + max(0, x - 15) * .65 + 1.2 * noise(x / 3, 2, 5)
    ledge(c, mf, mt, lambda x, y, z, lit: ("g2" if lit else "g1") if y < 3.5 else None, seed=9, size=(3.0, 2.2, 3.0), near=12)
    for k in range(15):                                           # the white fence along its foot
        x = 15.5 + k * 1.3
        z = mf(x) - 1.6
        c.tube((x, 0, z), (x, 1.1, z), .09, .09, ["d1", "h1", "white"])
        if k:
            c.tube((x - 1.3, .85, mf(x - 1.3) - 1.6), (x, .85, z), .07, .07, ["d1", "h1", "white"])
    # the long wooden house in the middle, back from the green
    hx, hz0, hw = 8.6, 34.0, 8.6                                   # clear of the enemy's healthbox (x < 130)

    def front(s, t, px):
        if t < .25:
            return "r0"
        if abs(s - hw * .5) < .9 and t < 1.9:
            return "r0" if abs(s - hw * .5) > .78 else "r1"
        if 1.0 < t < 1.8 and (s % 1.6) > .3 and abs(s - hw * .5) > 1.3:
            return "win" if (s % 1.6) > .45 and 1.1 < t < 1.7 else "r0"
        return "d2" if (s / .4) % 1 > .15 else "d1"
    L = math.hypot(2.6 + .4, 1.7)
    gable(c, hx - hw / 2, hz0, hx + hw / 2, hz0 + 5.2, 0, 2.5, 1.7, front, lambda s, t, px: "d1",
          lambda s, u, px: "r0" if u < .2 or s % .45 < max(.1, px) else "d2" if u > L * .55 else "d1", .4)
    # the wood on the left
    for k in range(44):
        x = -46 + 36 * _h(k, 1, 4)
        z = 18 + 30 * _h(k, 2, 4)
        if x > -11 - .1 * z:
            continue
        tree(c, x, z, 7.5 + 2.5 * _h(k, 3, 4), ("f0", "f1", "f2"), ("r0", "r0", "d1"), k, 0, "round")
    for x, z, h, sd in ((-6, 40, 6.5, 31), (-1.5, 44, 6.0, 33)):
        tree(c, x, z, h, ("f0", "f1", "f2"), ("r0", "r0", "d1"), sd, 0, "round")
    B.draw_pads(a, c, ("g1", "g2", "g3", "g4", "g4"))
    B.pad_rims(a, "g1", "g0")
    flowers(a, c, [(-6, 14), (-9, 24), (0, 28), (9.5, 25), (17, 20), (-3.5, 20)], ("o0", "o1"))
    blades(a, sx(-10), sx(26), 82, 10, .25, ("g0", "g1", "g2"), 4, 18)
    a.night.update(NIGHT_SKY, win="f8d878")
    return a


# ------------------------------------------------------------------ Water Path
def water_path():
    """The Water Path's north end: grass with its sandy crossings, firs, a wooden house with a dark roof, and the
    sea along the east side with its rocks. Map: data/maps/SixIsland_WaterPath."""
    a = BArt(pal(SKY, SEA, SAND, GRASS, CLIFF, g4="cce8a0", d1="6c4c3c", d2="8c6448", win="88b0d8", o0="e0603c", o1="f8b058"))
    hz = 31
    sky(a, hz, ((48, 25, 40, 11, 12), (196, 13, 22, 6, 4)), 13)
    c = B.cam(a, 2.4, hz)
    pe, pp = B.pads(c)
    edge = lambda z: -5.6 - .15 * z + .8 * math.sin(z / 3.0) + .4 * noise(z, 3, 2)
    sand = lambda x, z: min(abs((x - 4) - (z - 20) * .7), abs((x - 4) + (z - 20) * .7)) < 1.5 + .5 * noise(x, z, 8) and 13 < z < 30

    def flo(x, z, px):
        if x < edge(z):
            return None
        if sand(x, z):
            return "s2" if noise(x * 1.5, z, 9) > .5 else "s3"
        return grass_floor(x, z, px, 3)
    c.ground(0, flo, 150)
    # the shore: a low bank down to the sea on the left
    R3.render(c, lambda x, y, z: max((edge(z) - x) * .8, (x - edge(z) - 1.4) * .8, (y - .05) * .9, -(y + 3)), ROCK, (1.8, 1.2, 1.8), 7, LIT, .2,
              grass_top, .55, .2, far=150, near=4, floor=-2, ambient=.1, shadows=False)
    # the wooden house up and to the right, firs round it
    hx, hzz, hw = 16.0, 31.5, 9.0

    def front(s, t, px):
        if t < .25:
            return "r0"
        if abs(s - hw * .36) < .8 and t < 1.85:
            return "r0" if abs(s - hw * .36) > .68 else "d1"
        for cx, hw2 in ((hw * .72, .9), (hw * .12, .5)):
            if abs(s - cx) < hw2 and 1.0 < t < 1.75:
                return "win" if abs(s - cx) < hw2 - .1 and 1.08 < t < 1.68 else "r0"
        return "s3" if (s / .5) % 1 > .12 else "s1"
    L = math.hypot(2.4 + .38, 1.9)
    gable(c, hx - hw / 2, hzz, hx + hw / 2, hzz + 4.8, 0, 2.4, 1.9, front, lambda s, t, px: "s1",
          lambda s, u, px: "r0" if u < .2 or s % .6 < max(.1, px) else "d2" if u > L * .55 else "d1", .38)
    for k, (x, z, h) in enumerate(((7, 33, 6.2), (26, 36, 6.6), (32, 31, 6.4), (2, 42, 5.8), (-3, 38, 6.0), (21, 46, 5.8), (38, 44, 6.4))):
        tree(c, x, z, h, ("g0", "g1", "g2"), ("r0", "r0", "d1"), k + 3, 0, "tall")
    sea_rocks(c, [(-13, 20, .9), (-19, 34, 1.3), (-15, 50, 1.4), (-30, 58, 1.8), (-12, 76, 1.6)], ROCK)
    water(a, c, hz, ("w0", "w1", "w2"), {"white": "w2", "sk2": "w2", "r3": "w1", "r2": "w0"}, .78, 6)
    foam(a, ("w0", "w1"), ("r0", "r1", "r2", "r3", "s1"))
    for x in range(W):
        if a.get(x, hz) in ("w0", "w1"):
            a.set(x, hz, "w2")
    B.draw_pads(a, c, ("g1", "g2", "g3", "g4", "g4"))
    B.pad_rims(a, "g1", "g0")
    flowers(a, c, [(8, 17), (12.5, 27), (-2, 26), (20, 24)], ("o0", "o1"))
    blades(a, sx(206), sx(252), 100, 14, -.3, ("g0", "g1", "g2"), 8, 24)
    a.night.update(NIGHT_SKY, win="f8d878")
    return a


# ------------------------------------------------------------------ Ruin Valley
def ruin_valley():
    """Ruin Valley: grass and tall grass shut in by pink cliffs, a sandy shelf of boulders on the left, and the
    Dotted Hole on the right, a dome of rock with its dark door, in a square pool with a stone kerb and the
    two barred stones before it. Map: data/maps/SixIsland_RuinValley."""
    a = BArt(pal(SKY, GRASS, CLIFF, g4="cce8a0", s1="d8bc88", s2="ecd8a8", w1="5c9cdc", w2="a0d0f4",
                 k0="6c7080", k1="a0a4b0", k2="d4d8e0", k="3c3040"))
    hz = 30
    sky(a, hz, ((70, 16, 26, 7, 3),), 16)
    c = B.cam(a, 2.3, hz)
    pe, pp = B.pads(c)
    hx, hz0, qx, qz = 17.0, 31.5, 4.0, 2.2                         # the Dotted Hole and its pool's half sizes
    shelf = lambda x, z: x < -7.5 + .25 * (z - 20) + .8 * noise(z / 2, 1, 5) and z > 17

    def flo(x, z, px):
        if abs(x - hx) < qx and abs(z - hz0) < qz:
            return "w2" if noise(x * 1.6, z * 3, 4) > .66 else "w1"
        if abs(x - hx + 1) < 1.5 + .02 * (z - 20) and 18 < z < hz0:
            return "g4" if noise(x * 2, z * 2, 6) > .4 else "g3"   # the worn way up to it
        if shelf(x, z):
            return "s2" if noise(x * 1.5, z, 2) > .5 else "s1"
        return grass_floor(x, z, px, 5)
    c.ground(0, flo, 120)
    back = lambda x: 47 + 1.4 * math.sin(x / 3.2) + .7 * noise(x, 2, 7)
    left = lambda z: -17 - .35 * (z - 20) + .9 * math.sin(z / 2.6)
    right = lambda z: 36 + .3 * (z - 30) + 1.0 * math.sin(z / 2.2)
    top = lambda x, z: 5.8 + .5 * noise(x / 2, z / 2, 3) + .03 * abs(x)

    def valley(x, y, z):
        r = min((back(x) - z + y * .10) * .62, (x - left(z) - y * .10) * .62, max((right(z) - x - y * .10) * .62, 26 - z))
        return max(r, (y - top(x, z)) * .8)
    far = {"r0": "r1", "r1": "r2", "r2": "r3", "g0": "g1", "g1": "g2"}
    R3.render(c, valley, ROCK, (2.6, 1.9, 2.6), 11, LIT, .30, grass_top, .55, .30, far=120, near=8, floor=-2, ambient=.12,
              haze=lambda col, t, x, y: far.get(col, col) if t > 40 and (t > 44 or (x + y) % 2) else col)
    for x0, z0, w, d in ((hx - qx - .4, hz0 - qz - .4, 2 * qx + .8, .4), (hx - qx - .4, hz0 - qz, .4, 2 * qz), (hx + qx, hz0 - qz, .4, 2 * qz)):
        c.box(x0, 0, z0, x0 + w, .45, z0 + d, lambda s, t, px: "k1" if t > .12 else "k0", lambda *_: "k0", lambda *_: "k0",
              lambda s, t, px: "k2" if (s / .9) % 1 > .08 else "k1")      # the pool's stone kerb
    mound = R3.union(R3.ball(hx, 0, hz0 + .8, 3.6, 6.4, 2.0), R3.ball(hx - 1.8, 0, hz0 + 1.0, 2.2, 4.2, 1.5), R3.ball(hx + 2.0, 0, hz0 + 1.0, 2.1, 3.6, 1.4))
    door = lambda x, y, z: "k" if abs(x - hx) < .75 and y < 1.9 - (abs(x - hx) / .75) ** 2 * .5 and z < hz0 else None
    R3.render(c, mound, ["r0", "r0", "r0", "r1", "r2", "r3"], (1.2, .9, 1.2), 13, LIT, .24, dark=door, far=80, near=20, small=.3, ambient=.14, shadows=False)
    for x in (hx - 2.0, hx + 1.4):                                # the two stones, barred like the door
        c.box(x, 0, hz0 - qz - 1.6, x + .6, 1.1, hz0 - qz - 1.0, lambda s, t, px: "k0" if (s / .15) % 1 < .35 and .2 < t < .85 else "k2",
              None, lambda *_: "k0", lambda *_: "k2")
    rocks = [(-10.5, 24, .7), (-12.5, 31, .8), (-9.8, 37, .6), (-14, 42, .9)]
    R3.render(c, R3.union(*[R3.ball(x, .2, z, r * 1.2, r * .9, r) for x, z, r in rocks]), ROCK, (1.2, 1, 1.2), 4, LIT, .12, far=80, near=4, small=.2, ambient=.06, shadows=False)
    B.draw_pads(a, c, ("g1", "g2", "g3", "g4", "g4"))
    B.pad_rims(a, "g1", "g0")
    tuft_row(a, c, [(-6, 9), (-4.4, 12), (-7.6, 15), (-3, 22), (4, 27), (-1, 30), (9, 33)], ("g0", "g1", "g2"), 1.0, 7)
    blades(a, sx(-10), sx(36), 80, 12, .25, ("g0", "g1", "g2"), 3, 26)
    blades(a, sx(216), sx(252), 104, 14, -.3, ("g0", "g1", "g2"), 9, 22)
    a.night.update(NIGHT_SKY, w1="1c3864", w2="34548c")
    return a


# ------------------------------------------------------------------ Green Path
def green_path():
    """The Green Path: the grass at the west end of the island, the dense wood filling it to the east, and the
    sea to the west with its sandbar and rocks. Map: data/maps/SixIsland_GreenPath."""
    a = BArt(pal(SKY, SEA, SAND, GRASS, CLIFF, g4="cce8a0", f0="244c40", f1="34684c", f2="54905c", f3="7cb468"))
    hz = 31
    sky(a, hz, ((40, 25, 42, 12, 8), (110, 12, 18, 5, 2)), 13)
    c = B.cam(a, 2.4, hz)
    pe, pp = B.pads(c)
    edge = lambda z: -5.0 - .12 * z + .8 * math.sin(z / 3.0) + .4 * noise(z, 3, 2)
    bar = lambda x, z: math.hypot((x + 24) / 6.5, (z - 44) / 3.2) + .12 * noise(x, z, 4) < 1

    def flo(x, z, px):
        if bar(x, z):
            return "s2" if noise(x * 1.5, z, 9) > .5 else "s3"
        if x < edge(z):
            return None
        if x < edge(z) + 1.8:
            return "s2" if noise(x * 1.5, z, 9) > .45 else "s1"
        if 10 < z < 34 and abs(x - 2 - .1 * z) < 1.4 + .4 * noise(z, 1, 6):
            return "s2" if noise(x * 1.5, z, 9) > .5 else "s3"   # the sandy way into the wood
        return grass_floor(x, z, px, 2)
    c.ground(0, flo, 160)
    # the wood: big round trees packed in rows, its front clear of the green
    spots = []
    for row in range(6):
        for k in range(14):
            x = -1 + 4.6 * k + 2.3 * (row % 2) + 1.4 * (_h(k, row, 3) - .5)
            z = 32 + 4.2 * row + 1.6 * _h(k, row, 4) + max(0, 4 - x) * .8
            spots.append((x, z, 6.6 + 3.0 * _h(k, row, 5) + .3 * row, row * 20 + k))
    for x, z, h, sd in sorted(spots, key=lambda q: -q[1]):
        tree(c, x, z, h, ("f0", "f1", "f2"), ("r0", "r0", "r1"), sd, 0, "round")
    for k in range(30):                                           # the low bushes along the wood's edge
        x = -2 + 2.0 * k
        puff(c, (x, .7, 31.0 + max(0, 4 - x) * .8 + .6 * _h(k, 1, 7)), 1.1 + .3 * _h(k, 2, 7), ("f0", "f1", "f3"), k, 1.5)
    sea_rocks(c, [(-26, 45, .9), (-21.5, 43.5, .7), (-14, 26, .8), (-30, 32, 1.2), (-38, 56, 1.6), (-16, 64, 1.4)], ROCK)
    water(a, c, hz, ("w0", "w1", "w2"), {"white": "w2", "sk2": "w2", "f2": "w1", "f1": "w0", "r3": "w1"}, .78, 3)
    foam(a, ("w0", "w1"), ("r0", "r1", "r2", "r3", "s1", "s2", "s3"))
    for x in range(W):
        if a.get(x, hz) in ("w0", "w1"):
            a.set(x, hz, "w2")
    B.draw_pads(a, c, ("g1", "g2", "g3", "g4", "g4"))
    B.pad_rims(a, "g1", "g0")
    blades(a, sx(214), sx(252), 102, 14, -.3, ("g0", "g1", "g2"), 8, 24)
    a.night.update(NIGHT_SKY)
    return a


# ------------------------------------------------------------------ Outcast Island
def outcast_island():
    """Outcast Island: the beach under its heap of pink rock, a dark hole in the rock, the open sea on every
    side with long low rocks in it. Map: data/maps/SixIsland_OutcastIsland."""
    a = BArt(pal(SKY, SEA, SAND, CLIFF, r4="e8c4ac", k="3c2c38"))
    hz = 30
    sky(a, hz, ((36, 25, 40, 11, 14), (210, 14, 22, 6, 6)), 12)
    c = B.cam(a, 2.4, hz)
    pe, pp = B.pads(c)
    edge = lambda z: -6.0 - .16 * z + 1.0 * math.sin(z / 2.6) + .5 * noise(z, 4, 1)

    def flo(x, z, px):
        if x < edge(z) or z > 50:
            return None
        if x < edge(z) + 1.2:
            return "s1" if noise(x * 1.4, z, 9) > .5 else "s0"
        n = fbm(x / 2.6, z / 2.6, 3)
        return "s2" if n > .58 else "s3"
    c.ground(0, flo, 160)
    tier = lambda zf, hh, xl: (lambda x, y, z: max((zf(x) - z + y * .12) * .62, (y - hh(x)) * .8, (xl - x - y * .1) * .62))
    t1 = tier(lambda x: 31 + 1.6 * math.sin(x / 2.4) + 1.2 * noise(x / 1.5, 1, 2), lambda x: 3.2 + 1.4 * noise(x / 3, 1, 3) + .6 * math.sin(x / 1.7), -3.0)
    t2 = tier(lambda x: 35.5 + 1.8 * math.sin(x / 2.9 + 1) + noise(x / 1.6, 4, 2), lambda x: 6.6 + 1.8 * noise(x / 3.4, 2, 3) - max(0, x - 18) * .35, -7.5)
    t3 = tier(lambda x: 41 + 1.5 * math.sin(x / 2.2) + noise(x / 1.4, 5, 2), lambda x: 9.4 + 2.2 * noise(x / 3.0, 3, 3) - max(0, x - 11) * .45 - max(0, -4 - x) * .5, -1.0)
    hole = R3.tunnel(9.5, 31.5, 1.3, 2.6, 0, 8, 0)
    rock = R3.cut(R3.union(t1, t2, t3), hole)
    R3.render(c, rock, ROCK, (2.0, 1.5, 2.0), 17, LIT, .32, lambda x, y, z, lit: ("r4" if noise(x, z, 3) > .5 else "r3") if lit else "r2", .62, .25,
              lambda x, y, z: "k" if abs(x - 9.5) < 1.8 and y < 3.1 and z > 32.4 else None, far=120, near=12, floor=-2, ambient=.12)
    bars = [(-17, 30, 2.4, .5), (-22, 47, 3.2, .7), (-12, 58, 2.6, .6), (-34, 62, 3.6, .8), (36, 54, 3.0, .7), (-28, 38, 1.6, .5)]
    R3.render(c, R3.union(*[R3.ball(x, .1, z, w, h, .9) for x, z, w, h in bars]), ROCK, (1.2, 1, 1.2), 6, LIT, .14, far=120, near=6, small=.2, ambient=.08, shadows=False)
    water(a, c, hz, ("w0", "w1", "w2"), {"white": "w2", "sk2": "w2", "r3": "w1", "r2": "w0", "r4": "w1"}, .78, 11)
    foam(a, ("w0", "w1"), ("r0", "r1", "r2", "r3", "r4", "s0", "s1"))
    for x in range(W):
        if a.get(x, hz) in ("w0", "w1"):
            a.set(x, hz, "w2")
    B.draw_pads(a, c, ("s0", "s1", "s2", "s3", "white"))
    B.pad_rims(a, "s0", "s1")
    a.night.update(NIGHT_SKY)
    return a


# ------------------------------------------------------------------ Pattern Bush
from scenes_sevii_old import PATTERN  # noqa: E402


def pattern_bush():
    """Pattern Bush: the pale paths of the maze, the rows of tall grass grown in its pattern (the map's own,
    its north end nearest), the wood all round. Map: data/maps/SixIsland_PatternBush."""
    a = BArt(pal(SKY, GRASS, g4="c8e6a0", m0="94bc80", m1="b0d494", m2="cce4ac", f0="244c40", f1="34684c", f2="54905c"))
    hz = 27
    sky(a, hz, ((70, 19, 40, 11, 3), (200, 10, 18, 5, 8)), 11)
    c = B.cam(a, 3.2, hz)
    pe, pp = B.pads(c)
    S, HT = 1.3, .95
    rows = PATTERN[1:]
    X0, Z0 = -38.0, 8.0
    cells = set()
    for j, row in enumerate(rows):
        for i, v in enumerate(row):
            if v != "#":
                continue
            x0, z0 = X0 + i * S, Z0 + j * S
            X, Y, Z = c.to((x0 + S / 2, 0, z0))
            if z0 < 31 and X > sx(98) or z0 < 12:                 # keep the battle clear: near rows only on the left
                continue
            cells.add((i, j))
    cell_at = lambda x, z: (int(math.floor((x - X0) / S)), int(math.floor((z - Z0) / S)))

    def flo(x, z, px):
        i, j = cell_at(x, z)
        if (i, j - 1) in cells and ((z - Z0) / S) % 1 < .45:     # the shade just behind each row
            return "m0"
        n = noise(x / 1.4, z / 1.4, 4)
        return "m2" if n > .64 else "m1"
    c.ground(0, flo, 100)
    for k in range(60):                                           # the wood behind
        x = -50 + 100 * k / 60 + 1.2 * _h(k, 1, 3)
        tree(c, x, Z0 + len(rows) * S + 2 + 2 * _h(k, 2, 3), 7 + 2 * _h(k, 3, 3), ("f0", "f1", "f2"), ("f0", "f0", "g0"), k, 0, "tall")
    for (i, j) in sorted(cells, key=lambda q: -q[1]):             # far rows first
        x0, z0 = X0 + i * S, Z0 + j * S
        front = (i, j - 1) not in cells
        if front:
            c.quad((x0, 0, z0 + .02), (S, 0, 0), (0, HT, 0), lambda s, t, px, i=i, j=j: "g0" if t < .34 + .2 * _h(int((s + i) * 7), j, 5) else "g1" if t < .62 else "g2")
        if (i - 1, j) not in cells and x0 > c.pos[0]:
            c.quad((x0, 0, z0 + S), (0, 0, -S), (0, HT, 0), lambda s, t, px: "g0" if t < .4 else "g1")
        if (i + 1, j) not in cells and x0 + S < c.pos[0]:
            c.quad((x0 + S, 0, z0), (0, 0, S), (0, HT, 0), lambda s, t, px: "g0" if t < .4 else "g1")

        def tips(s, t, px, i=i, j=j):
            u, v = i * S + s, j * S + t
            e = _h(int(u * 6), int(v * 1.8 + 2.2 * noise(u * 2.1, v, 7)), 6)
            k = (v * 1.8 + 2.2 * noise(u * 2.1, v, 7) + .5 * _h(int(u * 6), 3, 8)) % 1
            return "g3" if k < .30 and e > .52 else "g1" if k > .55 and e > .3 else "g2"
        c.quad((x0, HT, z0), (S, 0, 0), (0, 0, S), tips, -.01)
        if front:
            for q in range(6):
                bx = x0 + (q + _h(i, q, j)) * S / 6
                c.path([(bx, HT - .12, z0), (bx + .12 * (_h(q, i, 4) - .5), HT + .22 * _h(q, j, i + 2) + .05, z0)], "g3" if q % 2 else "g2")
    B.draw_pads(a, c, ("m0", "m1", "m2", "g4", "g4"))
    B.pad_rims(a, "m0", "g1")
    blades(a, sx(212), sx(252), 104, 14, -.3, ("g0", "g1", "g2"), 5, 26)
    a.night.update(NIGHT_SKY)
    return a


# ------------------------------------------------------------------ Altering Cave
def altering_cave():
    """Altering Cave: a sandy cave lit warm, a raised rock shelf on the left with wooden steps up its end and
    grey boulders along it, a pale sand patch, and the way on into the dark on the right.
    Map: data/maps/SixIsland_AlteringCave."""
    a = BArt(dict(k="3c3430", r0="6c5444", r1="8c6c54", r2="ac8c68", r3="ccac84",
                  f0="9c8058", f1="b49a6c", f2="ccb484", f3="e0cc9c", y0="e4cc84", y1="f4e4a8",
                  b0="7c7c88", b1="a8a8b4", b2="d4d4dc", d0="7c5434", d1="a8783c"))
    c = B.cam(a, 1.8, 46 - 9, 138)
    pe, pp = B.pads(c)
    SH = 2.6                                                      # the shelf's height

    def room(x, y, z):
        """Rock wherever this is above zero: the hall, the way on, the shelf on the left."""
        n = noise(x * .8 + z * .5, y * .8 + z * .3, 7)
        hall = (math.hypot((x - 4.0) / (18.5 - .1 * z), max(0, y - .8) / 5.4) - 1) * 2.4 + .4 * (n - .5)
        on = (math.hypot((x - 16.0 - .05 * z) / 3.6, max(0, y - .6) / 3.8) - 1) * 2.0 + .35 * (n - .5)
        void = min(max(hall, z - 43), max(on, 37 - z, z - 80))
        shelf = max(x + 6.5 + .6 * math.sin(z / 1.3), -30 - x, 19 - z + .5 * math.sin(x * .9), y - SH - .15 * noise(x, z, 2))
        return min(-max(void, .1 * noise(x, z, 3) - y) * .6, shelf * .6)
    patch = lambda x, z: math.hypot((x - 1) / 4.0, (z - 27) / 3.0) + .2 * noise(x, z, 4) < 1

    def flo(x, y, z, lit):
        if y > SH + .3:
            return None
        if y > SH - .6:
            return "f3" if lit else "f2"                          # the shelf's top
        if y > .7:
            return None
        if pe.inside(x, z, .05) or pp.inside(x, z, .05):
            return "f2"
        if patch(x, z):
            return "y1" if noise(x * 2, z * 2, 5) > .45 else "y0"
        n = fbm(x / 1.3, z / 1.3, 4)
        return "f3" if n > .66 else "f2" if n > .44 else "f1" if lit else "f0"
    dim = {"r3": "r2", "r2": "r1", "r1": "r0", "f3": "f2", "f2": "f1", "f1": "f0", "y1": "y0"}

    def hz_(col, t, x, y):
        if t > 52:
            return "k"
        if t > 44 or (t > 40 and (x + y) % 2):
            return dim.get(dim.get(col, col), col)
        return col
    R3.render(c, room, ["r0", "r0", "r1", "r1", "r2", "r3"], (2.2, 1.7, 2.2), 12, (-.45, .4, -.8), .2, flo, .70, .30,
              far=90, near=1.2, floor=-3, shadows=False, ambient=.14, haze=hz_)
    for y in range(H):
        for x in range(W):
            if c.z[y][x] > 52:
                a.set(x, y, "k")
    n = 9                                                         # wooden steps up the shelf's end
    for k in range(n):
        x1 = -6.3 + (n - k) * .34
        c.box(-6.6, 0, 22.0, x1, SH * (k + 1) / n, 24.4, lambda s, t, px, k=k: "d1" if t > SH * k / n + .12 else "d0", None, lambda *_: "d0", lambda *_: "d1")
    spots = [(-10.5, 20.5, .9), (-13.5, 21.5, .7), (-16, 24, 1.1), (-9, 29, .8), (16.5, 12, .9), (19, 15.5, 1.1), (21, 30, 1.0), (23.5, 33, .8), (-2, 44, .9), (3, 45, 1.1)]
    f = R3.union(*[R3.ball(x, .45 * r + (SH if x < -6.5 and z > 19.5 else 0), z, r, r * .9, r) for x, z, r in spots if not (pe.inside(x, z, .25) or pp.inside(x, z, .25))])
    R3.render(c, f, ["b0", "b0", "b0", "b1", "b1", "b2"], (3, 2.6, 3), 4, (-.4, .6, -.6), .05, far=60, near=3, small=0, ambient=.08, shadows=False)
    B.draw_pads(a, c, ("r0", "f1", "f2", "f3", "y1"))
    B.pad_rims(a, "r0", "f0")
    a.floor_names = {"f0", "f1", "f2", "f3", "y0", "y1"}
    a.no_night = True
    return a


# ------------------------------------------------------------------ Seven Island
def seven_island():
    """Seven Island from the green above its harbour: the grass running out to the edge, the sea beyond, the
    yellow boardwalk heading out to the left and the ferry pier with its orange roof on the right, rocks
    going down into the water either side. Map: data/maps/SevenIsland."""
    a = BArt(pal(SKY, SEA, GRASS, CLIFF, g4="cce8a0", y1="d8b058", y2="f0d488",
                 o1="e08440", o2="f4ac60", h1="f0ece0"))
    hz = 30
    sky(a, hz, ((44, 25, 44, 12, 21), (180, 15, 26, 7, 13)))
    c = B.cam(a, 2.4, hz)
    pe, pp = B.pads(c)
    edge = lambda x: 28.5 + .8 * math.sin(x / 2.4) + .5 * noise(x, 2, 2) + max(0, x - 6) * .25 + max(0, -10 - x) * -.4

    def flo(x, z, px):
        if z > edge(x):
            return None
        if z > edge(x) - .8:
            return "g1"                                           # the grass's lip before it drops away
        return grass_floor(x, z, px, 11)
    c.ground(0, flo, 120)
    SEA_Y = -.7
    # the rocks down either side of the harbour
    side = lambda x, y, z: min(max((x + 22 + .25 * (z - 30)) * .62, (y - 2.6 + .05 * (z - 30) - .8 * noise(z / 3, 1, 2)) * .8),
                               max((29 + .2 * (z - 30) - x) * .62, (y - 3.0 + .04 * (z - 30) - .8 * noise(z / 3, 2, 2)) * .8, 30 - z))
    R3.render(c, lambda x, y, z: max(side(x, y, z), 28 - z), ROCK, (2.2, 1.6, 2.2), 21, LIT, .3, grass_top, .55, .3, far=120, near=12, floor=SEA_Y, ambient=.12)
    # the boardwalk out to sea on the left, on its posts
    an = math.radians(-42)                                        # out from the foot of the green, away to the left
    dx, dz = math.sin(an), math.cos(an)
    o, ln, bw = (-2.0, SEA_Y + .9, 29.0), 70, 2.8
    nx, nz = dz, -dx                                              # across the boardwalk

    def planks(s, t, px):
        return "r1" if (s / .55) % 1 < max(.14, px * 1.2) else "y2" if t < .6 else "y1"
    c.quad(o, (dx * ln, 0, dz * ln), (nx * bw, 0, nz * bw), planks)
    c.quad((o[0], o[1] - .4, o[2]), (dx * ln, 0, dz * ln), (0, .4, 0), lambda *_: "r1")
    for k in range(1, 24):
        for q in (.2, bw - .2):
            x, z = o[0] + dx * k * 3 + nx * q, o[2] + dz * k * 3 + nz * q
            c.tube((x, SEA_Y - .4, z), (x, SEA_Y + .9, z), .11, .11, ["r0", "r1", "y1"])
    # the ferry pier: a white hall on stilts under an orange roof, its deck of yellow planks
    px0, pz0, pw, pd = 15.0, 36.0, 10.0, 6.5
    c.quad((px0 - 1.2, SEA_Y + .9, pz0 - 1.6), (pw + 2.4, 0, 0), (0, 0, pd + 2.0), planks)
    c.quad((px0 - 1.2, SEA_Y + .5, pz0 - 1.6), (pw + 2.4, 0, 0), (0, .4, 0), lambda *_: "r1")

    def hall(s, t, px):
        if t < .2:
            return "w2"
        if abs(s - pw / 2) < .9 and t < 1.6:
            return "r0" if abs(s - pw / 2) > .75 else "w0"
        return "h1" if (s % 2.0) > .25 else "w2"
    L = math.hypot(pd / 2 + .35, 2.0)
    gable(c, px0, pz0, px0 + pw, pz0 + pd, SEA_Y + .9, 2.0, 2.0, hall, lambda s, t, px: "w2",
          lambda s, u, px: "r0" if u < .2 or s % .6 < max(.1, px) else "o2" if u > L * .55 else "o1", .45)
    for x in (px0 - 1.0, px0 + pw + 1.0):
        for z in (pz0 - 1.4, pz0 + pd):
            c.tube((x, SEA_Y - .4, z), (x, SEA_Y + .9, z), .14, .14, ["r0", "r0", "o1"])
    sea_rocks(c, [(-20, 50, 1.3), (-28, 70, 1.8), (36, 62, 1.6), (4, 80, 1.4)], ROCK)
    water(a, c, hz, ("w0", "w1", "w2"), {"white": "w2", "sk2": "w2", "h1": "w2", "o2": "w1", "y2": "w1", "r3": "w1"}, .78, 13)
    foam(a, ("w0", "w1"), ("r0", "r1", "r2", "r3", "r1"))
    for x in range(W):
        if a.get(x, hz) in ("w0", "w1"):
            a.set(x, hz, "w2")
    B.draw_pads(a, c, ("g1", "g2", "g3", "g4", "g4"))
    B.pad_rims(a, "g1", "g0")
    a.night.update(NIGHT_SKY, w0="102448")
    return a


# ------------------------------------------------------------------ Sevault Canyon Entrance
def canyon_entrance():
    """The way up into Sevault Canyon: grass terraces one above another with white stone stairs, tall grass,
    orange flowers, the pink canyon wall rising steep on the right and the sea down on the left.
    Map: data/maps/SevenIsland_SevaultCanyon_Entrance."""
    a = BArt(pal(SKY, SEA, GRASS, CLIFF, g4="cce8a0", k1="c8c4bc", k2="f0ece4", o0="e0603c", o1="f8b058"))
    hz = 30
    sky(a, hz, ((48, 24, 40, 11, 17), (150, 12, 18, 5, 4)), 13)
    c = B.cam(a, 2.4, hz)
    pe, pp = B.pads(c)
    edge = lambda z: -8.0 - .30 * z + .8 * math.sin(z / 2.8)

    def flo(x, z, px):
        if x < edge(z):
            return None
        return grass_floor(x, z, px, 13)
    c.ground(0, flo, 140)
    l1 = lambda x: 29 + .8 * math.sin(x / 2.6) + .4 * noise(x, 1, 3)
    l2 = lambda x: 37 + .9 * math.sin(x / 2.2 + 1) + .4 * noise(x, 2, 3)
    h1, h2 = 1.4, 3.4
    wall_r = lambda x, y, z: max((26 - .55 * (z - 20) - x + y * .12) * .62, (y - 9.5 - .9 * noise(z / 3, 1, 4)) * .8, 18 - z)
    terr = lambda x, y, z: min(max((l1(x) - z + y * .1) * .62, (y - h1) * .8), max((l2(x) - z + y * .1) * .62, (y - h2) * .8))
    R3.render(c, lambda x, y, z: max(min(terr(x, y, z), wall_r(x, y, z)), (edge(z) - 1.2 - x) * .6), ROCK, (2.4, 1.8, 2.4), 23, LIT, .30,
              grass_top, .55, .30, far=130, near=10, floor=-3, ambient=.12)
    for xs, zf, y0, y1 in ((1.5, l1, 0, h1), (-4.5, l2, h1, h2)):     # white stone stairs up each terrace
        n = 5
        for k in range(n):
            ya, yb = y0 + (y1 - y0) * k / n, y0 + (y1 - y0) * (k + 1) / n
            z0 = zf(xs) - 1.3 + k * .3
            c.box(xs - 1.3, y0, z0, xs + 1.3, yb, z0 + .32, lambda s, t, px, ya=ya, yb=yb: "k2" if t > (yb - y0) - .1 else "k1", None, lambda *_: "k1", lambda *_: "k2")
    sea_rocks(c, [(-24, 40, 1.2), (-32, 58, 1.6), (-20, 70, 1.4)], ROCK)
    water(a, c, hz, ("w0", "w1", "w2"), {"white": "w2", "sk2": "w2", "r3": "w1", "r2": "w0"}, .78, 15)
    foam(a, ("w0", "w1"), ("r0", "r1", "r2", "r3"))
    for x in range(W):
        if a.get(x, hz) in ("w0", "w1"):
            a.set(x, hz, "w2")
    B.draw_pads(a, c, ("g1", "g2", "g3", "g4", "g4"))
    B.pad_rims(a, "g1", "g0")
    tuft_row(a, c, [(-5, 10), (-7, 14), (-3.6, 17), (-8.5, 21), (-6, 25), (6, 26), (9, 24.5)], ("g0", "g1", "g2"), 1.0, 9)
    flowers(a, c, [(-1.5, 22), (3.5, 19), (12, 22), (-2.5, 13)], ("o0", "o1"))
    blades(a, sx(-10), sx(34), 82, 12, .25, ("g0", "g1", "g2"), 6, 26)
    a.night.update(NIGHT_SKY)
    return a


# ------------------------------------------------------------------ Sevault Canyon
def sevault_canyon():
    """Deep in Sevault Canyon: a sandy floor between high pink walls, tall grass in the corners, boulders, and
    stone stairs climbing on where the canyon turns. Map: data/maps/SevenIsland_SevaultCanyon."""
    a = BArt(pal(SKY, GRASS, CLIFF, s0="c4a474", s1="dcc08c", s2="ecd8a8", s3="f8ecc8", k1="c8c4bc", k2="f0ece4"))
    hz = 33
    sky(a, hz, ((104, 15, 24, 7, 5),), 18)
    c = B.cam(a, 2.2, hz)
    pe, pp = B.pads(c)

    def flo(x, z, px):
        n = fbm(x / 2.6, z / 2.6, 19)
        return "s2" if n > .60 else "s3" if n > .30 else "s2"
    c.ground(0, flo, 120)
    left = lambda z: -14 + .22 * z + 1.2 * math.sin(z / 2.6) + .6 * noise(z, 1, 3)
    right = lambda z: 22.0 - .10 * (z - 24) + 1.3 * math.sin(z / 2.3 + 1) + .6 * noise(z, 2, 3)
    back = lambda x: 46 + 1.2 * math.sin(x / 2.5) + .5 * noise(x, 3, 3)
    top = lambda x, z: 6.8 + 1.4 * noise(x / 3, z / 3, 6) + .12 * abs(x - 5) - 1.6 * math.exp(-((x - 4) / 7) ** 2)

    def canyon(x, y, z):
        r = min((x - left(z) - y * .12) * .62, max((right(z) - x - y * .12) * .62, 22 - z), (back(x) - z + y * .10) * .62)
        step = max((back(x) - 4.5 - z + y * .1) * .62, (y - 2.2) * .8, (x + 1.5) * .62, (-8 - x) * .62)     # a shelf at the turn, the stairs up it
        return max(min(r, step), (y - top(x, z)) * .8)
    R3.render(c, canyon, ROCK, (2.0, 1.5, 2.0), 19, LIT, .32, lambda x, y, z, lit: (("s2" if lit else "s1") if y < 3 else ("g2" if lit else "g1")),
              .55, .30, far=120, near=6, floor=-2, ambient=.14)
    n = 7
    for k in range(n):                                            # stone stairs up onto the shelf
        y1 = 2.2 * (k + 1) / n
        z0 = back(-4.5) - 4.5 - 2.2 + k * .32
        c.box(-6.0, 0, z0, -3.2, y1, z0 + .34, lambda s, t, px, y1=y1: "k2" if t > y1 - .12 else "k1", None, lambda *_: "k1", lambda *_: "k2")
    rocks = [(14, 30, .9), (16.5, 34, .7), (-5.5, 18, .6), (-7.5, 26, .8), (12, 38, .6)]
    R3.render(c, R3.union(*[R3.ball(x, .2, z, r * 1.2, r * .9, r) for x, z, r in rocks]), ROCK, (1.2, 1, 1.2), 4, LIT, .12, far=80, near=4, small=.2, ambient=.06, shadows=False)
    B.draw_pads(a, c, ("s0", "s1", "s2", "s3", "white"))
    B.pad_rims(a, "s0", "s1")
    tuft_row(a, c, [(-6, 11), (-7.5, 15), (-5, 21), (13, 27), (15.5, 25), (11, 33)], ("g0", "g1", "g2"), 1.1, 11)
    blades(a, sx(-10), sx(30), 84, 12, .25, ("g0", "g1", "g2"), 7, 24)
    blades(a, sx(214), sx(252), 104, 14, -.3, ("g0", "g1", "g2"), 12, 22)
    a.night.update(NIGHT_SKY)
    return a


# ------------------------------------------------------------------ Tanoby Ruins
def chamber(c, cx, cz, r, h, y=0.0, door=True, s=1.0):
    """A Tanoby chamber: a round wall of tan stone courses under a stepped dome, a dark doorway between carved
    posts. b0-b3 stone, k the dark inside."""
    courses = .34 * s

    def brick(sv, yy, px, up=0.0):
        hh = yy - y + up
        row = int(hh / courses)
        an = math.asin(max(-1, min(1, sv)))
        if hh % courses < max(.045, px * .9) or (an * 2.6 + row % 2 * .5 + 20) % 1 < max(.05, px * 1.2):
            return "b0"
        v = -sv * .60 + (_h(int(an * 2.6 + row % 2 * .5 + 20), row, 4) - .5) * .4 + .16
        return "b3" if v > .42 else "b2" if v > .0 else "b1" if v > -.36 else "b0"
    c.cyl(cx, cz, r, y, y + h, brick)
    n = 7
    for k in range(n):                                            # the dome in courses, each drawn in
        y0 = y + h + k * courses
        rr = r * math.cos(math.pi / 2 * (k + .5) / (n + .4)) + .05
        c.cyl(cx, cz, rr, y0, y0 + courses + .01, lambda sv, yy, px, k=k: brick(sv, yy, px, 0), "b3" if k == n - 1 else None)
    if door:
        w, dh = .9 * s, 1.7 * s
        c.quad((cx - w, y, cz - r * .985), (2 * w, 0, 0), (0, dh, 0), lambda u, t, px: "k" if t < dh - .2 * s and .18 * s < u < 2 * w - .18 * s else None, -.5)
        for sx_ in (cx - w - .32 * s, cx + w - .05 * s):         # carved posts and a lintel
            c.box(sx_, y, cz - r - .35 * s, sx_ + .38 * s, y + dh + .15 * s, cz - r + .4 * s,
                  lambda u, t, px: "b0" if abs(t - dh * .55) < .07 * s or abs(t - dh * .3) < .05 * s else "b3", lambda *_: "b2", lambda *_: "b1", lambda *_: "b3")
        c.box(cx - w - .45 * s, y + dh + .1 * s, cz - r - .45 * s, cx + w + .45 * s, y + dh + .5 * s, cz - r + .4 * s,
              lambda u, t, px: "b0" if (u / (.5 * s)) % 1 < .12 else "b3", lambda *_: "b2", lambda *_: "b1", lambda *_: "b3")


def tanoby_ruins():
    """Tanoby Ruins: the sand of one islet, the chamber on its pink rock plinth, the sea all round and the other
    islets out on it with their domes. Map: data/maps/SevenIsland_TanobyRuins."""
    a = BArt(pal(SKY, SEA, SAND, CLIFF, b0="8c7450", b1="b49c68", b2="d8c488", b3="f0e4b0", k="3c3450", g1="7c9458", g2="a8bc74"))
    hz = 30
    sky(a, hz, ((40, 25, 44, 12, 31), (200, 14, 22, 6, 9)))
    c = B.cam(a, 2.4, hz)
    pe, pp = B.pads(c)
    isl = lambda x, z: math.hypot((x - 7) / 21, (z - 18) / 19) + .08 * noise(x / 2, z / 2, 4) < 1

    def flo(x, z, px):
        if not isl(x, z):
            return None
        if not isl(x * .95 + .35, z * .95 + .9):
            return "s1" if noise(x * 1.4, z, 9) > .5 else "s0"
        n = fbm(x / 2.6, z / 2.6, 33)
        return "s2" if n > .58 else "s3"
    c.ground(0, flo, 160)
    CX, CZ = 15.5, 34.5
    plinth = lambda x, y, z: max((math.hypot((x - CX) / 6.2, (z - CZ) / 4.8) - 1) * 3.0 + y * .25, (y - 1.4 - .2 * noise(x, z, 2)) * .8)
    R3.render(c, plinth, ROCK, (1.8, 1.3, 1.8), 31, LIT, .26, lambda x, y, z, lit: ("r3" if lit else "r2") if noise(x, z, 5) > .3 else ("g2" if lit else "g1"),
              .6, .25, far=80, near=20, floor=-2, ambient=.12)
    chamber(c, CX, CZ, 3.0, 2.9, 1.4, s=1.15)
    for x, z in ((CX - 4.2, CZ - 2.2), (CX + 4.0, CZ - 2.8)):
        X, Y, Z = c.to((x, 1.4, z))
        a.tuft(X, Y, ("g1", "g1", "g2"), 7, 9, 1.2, int(x * 9), 1.6)
    for x, z, r, rr in ((-40, 90, 6, 2.4), (-14, 120, 5, 2.0), (34, 106, 6, 2.4), (62, 140, 5, 2.0)):      # the other islets
        R3.render(c, lambda X, Y, Z, x=x, z=z, r=r: max((math.hypot((X - x) / r, (Z - z) / (r * .7)) - 1) * 3 + Y * .3, (Y - 1.0) * .8), ROCK, (2.0, 1.5, 2.0), 7,
                  LIT, .2, lambda *_: "s2", .6, .2, far=170, near=60, floor=-2, ambient=.14, shadows=False)
        chamber(c, x, z + .6, rr, rr, 1.0, door=False, s=2.0)
    water(a, c, hz, ("w0", "w1", "w2"), {"white": "w2", "sk2": "w2", "r3": "w1", "r2": "w0", "b3": "w1", "b2": "w1"}, .78, 31)
    foam(a, ("w0", "w1"), ("r0", "r1", "r2", "r3", "s0", "s1", "s2"))
    for x in range(W):
        if a.get(x, hz) in ("w0", "w1"):
            a.set(x, hz, "w2")
    B.draw_pads(a, c, ("s0", "s1", "s2", "s3", "white"))
    B.pad_rims(a, "s0", "s1")
    a.night.update(NIGHT_SKY)
    return a


# ------------------------------------------------------------------ Tanoby chambers
def tanoby_chamber():
    """Inside a Tanoby chamber (all seven share it): a dusty floor marked with dry grass, the low rock ridges
    of the inner walls, and the row of yellow carved stones with their eyes, as the maps lay them out.
    Map: data/maps/SevenIsland_TanobyRuins_MoneanChamber (the others are the same room)."""
    a = BArt(dict(k="40302c", r0="5c4438", r1="7c5c48", r2="9c7858", r3="bc9870",
                  f0="8c6c50", f1="a88860", f2="c0a074", f3="d4b88c", t0="8c7448",
                  y0="a08038", y1="d0b050", y2="f0d880", e0="4c3c34"))
    c = B.cam(a, 1.8, 46 - 9, 138)
    pe, pp = B.pads(c)

    def room(x, y, z):
        n = noise(x * .7 + z * .4, y * .7, 9)
        box_ = max(abs(x - 3) - 21 + .6 * (n - .5), z - 44 + 1.0 * (n - .5), -z - 30)
        void = max(box_, y - 7.0 - .8 * n)
        inner = []                                               # the low ridges of the inner walls, like the map's
        for x0, x1, z0 in ((-18, -4, 38.5), (7, 25, 39.5)):
            inner.append(max(x0 - x, x - x1, z0 - .8 - z, z - z0 - .8, y - 2.2 - .2 * noise(x, z, 5)))
        ridge = min(inner)
        return min(-max(void, .1 * noise(x, z, 3) - y) * .6, ridge * .6)

    def flo(x, y, z, lit):
        if y > 2.5:
            return None
        if y > 1.5:
            return "r3" if lit else "r2"
        if pe.inside(x, z, .05) or pp.inside(x, z, .05):
            return "f2"
        if noise(x * 1.8, z * 1.8, 6) > .70 and _h(int(x * 4), int(z * 4), 3) > .5:
            return "t0"                                           # dry grass
        n = fbm(x / 1.4, z / 1.4, 8)
        return "f3" if n > .64 else "f2" if n > .42 else "f1" if lit else "f0"
    dim = {"r3": "r2", "r2": "r1", "r1": "r0", "f3": "f2", "f2": "f1", "f1": "f0"}
    R3.render(c, room, ["r0", "r0", "r1", "r1", "r2", "r3"], (2.0, 1.5, 2.0), 15, (-.45, .5, -.8), .22, flo, .70, .30,
              far=90, near=1.2, floor=-3, shadows=False, ambient=.16, haze=lambda col, t, x, y: dim.get(col, col) if t > 42 and (t > 45 or (x + y) % 2) else col)
    # the carved stones: three in a row on the right, an eye on each
    for k in range(3):
        x0, z0, w = 19.0 + k * 2.45, 34.5 + .3 * k, 2.2

        def face(u, t, px, k=k):
            if u < .1 or t > 1.85:
                return "y2"
            if t < .1 or u > w - .1:
                return "y0"
            q = math.hypot(u - w / 2, (t - 1.0) * 1.5)
            if q < .2:
                return "e0"
            if abs(q - .55) < .09 and abs(t - 1.0) < .36:
                return "e0"
            if k % 2 and abs(u - w / 2) < .08 and .25 < t < .55 or k == 2 and abs(t - .4) < .07 and abs(u - w / 2) < .5:
                return "e0"                                       # a stroke under the eye, as on the Unown
            return "y1" if noise(u * 3, t * 3, k) < .72 else "y2"
        c.box(x0, 0, z0, x0 + w, 2.0, z0 + 1.2, face, lambda *_: "y2", lambda *_: "y0", lambda u, t, px: "y2")
    B.draw_pads(a, c, ("r0", "f1", "f2", "f3", "y2"))
    B.pad_rims(a, "r0", "f0")
    a.floor_names = {"f0", "f1", "f2", "f3", "t0"}
    a.no_night = True
    return a


PLACES = [("sb_five_island", "Five Island", five_island), ("sb_five_meadow", "Five Isle Meadow", five_meadow),
          ("sb_memorial_pillar", "Memorial Pillar", memorial_pillar), ("sb_six_island", "Six Island", six_island),
          ("sb_water_path", "Water Path", water_path), ("sb_ruin_valley", "Ruin Valley", ruin_valley),
          ("sb_green_path", "Green Path", green_path), ("sb_outcast_island", "Outcast Island", outcast_island),
          ("sb_pattern_bush", "Pattern Bush", pattern_bush), ("sb_altering_cave", "Altering Cave", altering_cave),
          ("sb_seven_island", "Seven Island", seven_island), ("sb_canyon_entrance", "Sevault Canyon Entrance", canyon_entrance),
          ("sb_sevault_canyon", "Sevault Canyon", sevault_canyon), ("sb_tanoby_ruins", "Tanoby Ruins", tanoby_ruins),
          ("sb_tanoby_chamber", "Tanoby chambers", tanoby_chamber)]

WHERE = dict(sb_five_island=["MAPSEC_FIVE_ISLAND"], sb_five_meadow=["MAPSEC_FIVE_ISLE_MEADOW"],
             sb_memorial_pillar=["MAPSEC_MEMORIAL_PILLAR"], sb_six_island=["MAPSEC_SIX_ISLAND"],
             sb_water_path=["MAPSEC_WATER_PATH"], sb_ruin_valley=["MAPSEC_RUIN_VALLEY"], sb_green_path=["MAPSEC_SIX_GREEN_PATH"],
             sb_outcast_island=["MAPSEC_SIX_OUTCAST_ISLAND"], sb_pattern_bush=["MAPSEC_PATTERN_BUSH"],
             sb_altering_cave=["MAPSEC_ALTERING_CAVE_FRLG"], sb_seven_island=["MAPSEC_SEVEN_ISLAND"],
             sb_canyon_entrance=["MAPSEC_CANYON_ENTRANCE"], sb_sevault_canyon=["MAPSEC_SEVAULT_CANYON"],
             sb_tanoby_ruins=["MAPSEC_TANOBY_RUINS"],
             sb_tanoby_chamber=["MAPSEC_DILFORD_CHAMBER", "MAPSEC_LIPTOO_CHAMBER", "MAPSEC_MONEAN_CHAMBER", "MAPSEC_RIXY_CHAMBER",
                                "MAPSEC_SCUFIB_CHAMBER", "MAPSEC_VIAPOIS_CHAMBER", "MAPSEC_WEEPTH_CHAMBER"])
