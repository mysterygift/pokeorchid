"""Sevii, the places added since FireRed and LeafGreen: Eight Island, Nine Island, Resort Gorgeous, the Water
Labyrinth, and the four lengthened sea straits, each drawn from its finished map.

The straits are sea routes broken up by islets, sandbars and walkable shallows (data/maps/SeviiSeaRoute*).
Battles on the water keep the water background, so these four are for battles on the islets: the pads lie on
rock, sand or grass with the sea behind. Each strait has its own picture and its own landmark from its map:
A the beach islet with its parasols, B the grass island and the flat rock tables, C the long curved sandbar
through the shallows, D the beach by the grey boulders, the big domed rocks and the current.

As in scenes_v1: the pads on open floor, the landmark up and to the right round the enemy, the left (under the
enemy's healthbox) quiet, quieter than a map preview. Underwater maps keep the underwater background.
"""
import math

import bbkit as B
from bbkit import BArt, H, W, _h, noise, sx
import rock3d as R3
from persp import blades
from scenes_v2 import cumulus
from world import fbm, gable, poly3, puff, tree, water
from scenes_home import tri
from scenes_v1 import palm
from scenes_sevii_a import steps, trad_house

LIT = (-.6, .62, -.5)
RK = ["r0", "r0", "r1", "r1", "r2", "r3"]                         # the islands' pink-brown rock
FAR = ["r0", "r0", "r1", "r1", "r2", "r2"]                        # the same, far off
SKY = dict(sky="80bcf0", sk2="b8dcf8", white="fffff4")
SEA = dict(w0="3c70c0", w1="5c94d8", w2="98c8f0")
SAND = dict(s0="c4a070", s1="dcc08c", s2="eed8a8", s3="faecc8")
ROCK = dict(r0="7c5458", r1="a47870", r2="c89c8c", r3="e4c4b0")
GRASS = dict(g0="2c6c50", g1="4c9464", g2="78bc84", g3="a8daa0")
NIGHT = dict(sky="1c2a58", sk2="2c4474", white="c0cce4", w0="102448", w1="1c3864", w2="34548c")


def pal(*ds, **kw):
    out = {}
    for d in ds:
        out.update(d)
    out.update(kw)
    return out


def sky(a, hz, clouds=(), lo=10):
    a.bands([(0, "sky"), (hz - lo, "sk2")])
    for cx, base, w, h, sd in clouds:
        cumulus(a, sx(cx), base, w, h, ["sk2", "white", "white"], sd)


def sand(x, z, px, seed=7):
    n = fbm(x / 2.6, z / 2.6, seed)
    return "s2" if n > .58 else "s3"


def grass_top(x, y, z, lit):
    return ("g3" if noise(x * 1.1, z, 5) > .5 else "g2") if lit else "g1"


def cones(c, spots, ramp=RK, seed=5):
    """The small pointed sea rocks the straits' borders are built of: (x, z, radius, height)."""
    if spots:
        R3.render(c, R3.union(*[R3.spire(x, z, r, h, 0, 1.3) for x, z, r, h in spots]), ramp, (1.0, .8, 1.0), seed, LIT, .12,
                  far=200, near=4, small=.2, ambient=.06, shadows=False, floor=-1)


def border(x0, x1, z, step=3.2, seed=1, r=(.9, 1.4), h=(1.6, 2.6)):
    """A staggered line of them, as the routes' edges are drawn: two rows, never in step."""
    out = []
    k = 0
    x = x0
    while x < x1:
        row = k % 2
        out.append((x + .8 * (_h(k, 1, seed) - .5), z + row * 2.4 + 1.6 * _h(k, 2, seed),
                    r[0] + (r[1] - r[0]) * _h(k, 3, seed), h[0] + (h[1] - h[0]) * _h(k, 4, seed)))
        x += step * (.7 + .6 * _h(k, 5, seed))
        k += 1
    return out


def table(cx, cz, w, d, h, round_=.9, tier=None):
    """One of the flat rock tables standing in the straits: steep ribbed sides, a flat top. tier = (w, d, h) of a
    second, smaller step on top (the stepped rocks of C2)."""
    def body(w, d, h, cx=cx, cz=cz):
        def f(x, y, z):
            an = math.atan2(z - cz, x - cx)
            q = math.hypot(max(0, abs(x - cx) - w + round_), max(0, abs(z - cz) - d + round_)) - round_
            q += .18 * math.sin(an * 7 + cx) + .25 * max(0, y) / h + .3 * (noise(an * 2 + cx, y, 6) - .5)
            return max(q * .6, (y - h - .08 * noise(x, z, 3)) * .8)
        return f
    if tier:
        return R3.union(body(w, d, h), body(tier[0], tier[1], h + tier[2], cx + tier[3] if len(tier) > 3 else cx, cz + (tier[4] if len(tier) > 4 else 0)))
    return body(w, d, h)


def rock_top(x, y, z, lit):
    return ("r3" if noise(x * 1.3, z * 1.3, 4) > .35 else "r2") if lit else "r1"


def foam(a, c, sea, solid, col="white", seed=7, y0=0):
    """Surf where the open sea touches rock, sand or shallows."""
    out = []
    for y in range(max(1, y0), H):
        for x in range(1, W - 1):
            if a.get(x, y) in sea and c.z[y][x] > 1e8:
                for i, j in ((1, 0), (-1, 0), (0, -1), (2, 0), (-2, 0)):
                    if a.get(x + i, y + j) in solid:
                        if noise(x / 2.5, y / 1.5, seed) > .3:
                            out.append((x, y))
                        break
    for q in out:
        a.set(*q, col)


def horizon_haze(a, c, hz, rows=2):
    for y in range(hz, hz + rows):
        for x in range(W):
            if c.z[y][x] > 1e8 or a.get(x, y) in ("w0", "w1"):
                a.set(x, y, "w2" if (x + y) % 3 else "w1")


def parasol(c, x, z, y0, cols, pole="r0", r=1.5, h=3.4, drop=1.0):
    """A beach parasol, eight panels in two colours, seen from the side as the cone it is."""
    w = max(.10, 1.1 * c.to((x, 0, z))[2] / c.f)                  # at least a pixel wide
    c.quad((x - w / 2, y0, z), (w, 0, 0), (0, h - drop * .5, 0), lambda *_: pole)
    for k in range(8):
        a0, a1 = k * math.pi / 4 + .2, (k + 1) * math.pi / 4 + .2
        tri(c, ((x, y0 + h, z), (x + r * math.cos(a0), y0 + h - drop, z + r * math.sin(a0)), (x + r * math.cos(a1), y0 + h - drop, z + r * math.sin(a1))),
            lambda *_, k=k: cols[k % 2])


def shallows(x, z, px, seed=3):
    """Walkable shallows: pale water over sand, its ripples catching the light."""
    v = noise(x * .9 + 3 * noise(z / 3, x / 4, seed), z * 2.4, seed)
    return "sk2" if v > .78 else "h0" if v < .30 else "h1"


# ------------------------------------------------------------------ One-Two Strait (Sevii sea route A)
def strait_one_two():
    """Sea route A between One and Two Island: the beach islet with its two parasols and a palm, the sandbar in
    the pale shallows off to the left, the wooded islet out on the right, and the route's staggered border of
    small pointed rocks along the horizon. Map: data/maps/SeviiSeaRouteA."""
    a = BArt(pal(SKY, SEA, SAND, ROCK, GRASS, h0="7cb4dc", h1="a4d0e8", p0="c8483c", p1="3c70c0"))
    hz = 27
    sky(a, hz, ((40, 19, 36, 9, 4), (150, 13, 22, 6, 9), (232, 21, 26, 7, 2)))
    c = B.cam(a, 3.0, hz)
    pe, pp = B.pads(c)
    shore = lambda x: 28.5 + 1.4 * math.sin(x / 4.4 + 1) + .6 * noise(x / 2, 1, 5) - max(0, -x - 1) * 1.25
    flat = lambda x: 44 + 1.5 * math.sin(x / 5) + .5 * noise(x / 3, 2, 6)   # where the shallows give way to the deep
    bar = lambda x, z: math.hypot((x + 17) / 8.5, (z - 23) / 3.2) + .18 * (noise(x / 2, z, 3) - .5) < 1

    def land(x, z, px):
        e = shore(x) - z
        if e > 1.4:
            return sand(x, z, px)
        if e > .25:
            return "s1" if noise(x * 1.4, z, 9) > .55 else "s0"   # wet sand
        if e > -.35:
            return "white" if noise(x * 1.6, z * .7, 4) > .28 else "sk2"
        if bar(x, z):
            return "s2" if bar(x, z - .5) and bar(x, z + .5) else "s1"
        if bar(x * .96, z * .96 + .2):
            return "sk2"                                           # the lip round the sandbar
        if z < flat(x):
            return shallows(x, z, px)
        return None
    c.ground(0, land, 180)
    # the wooded islet out on the right: a grass top on a low rock wall, conifers on it
    isle = lambda x, y, z: max((math.hypot((x - 34) / 9.0, (z - 78) / 5.0) - 1) * 4 + y * .2, y - 1.7 - .3 * noise(x, z, 3))
    R3.render(c, isle, RK, (1.6, 1.2, 1.6), 3, LIT, .25, grass_top, .62, .3, far=160, near=50, floor=-1, ambient=.10, shadows=False)
    for k in range(7):
        x = 28 + 2.0 * k + .8 * _h(k, 1, 4)
        tree(c, x, 78 + 1.6 * _h(k, 2, 4), 4.6 + 1.6 * _h(k, 3, 4), ("g0", "g1", "g2"), ("r0", "r0", "r1"), k + 9, 1.6, "tall")
    cones(c, border(-90, 110, 120, 13.0, 2, (1.0, 1.4), (2.0, 2.8)) + [(-7, 58, 1.0, 1.9), (-30, 66, 1.2, 2.2), (12, 96, 1.0, 1.8)], FAR)
    water(a, c, hz, ("w0", "w1", "w2"), {"r3": "w1", "r2": "w0"}, .78, 9)
    horizon_haze(a, c, hz)
    foam(a, c, ("w0", "w1"), ("h0", "h1", "sk2", "r0", "r1", "r2", "r3"), "w2", 5, hz + 2)
    # the parasols and the palm, up on the right behind the enemy
    spots = ((6.5, shore(6.5) - 2.4, ("p1", "white")), (13.0, shore(13.0) - 2.0, ("p0", "white")))
    for x, z, cols in spots:
        X, Y, Z = c.to((x + .5, 0, z - .2))                       # their shadows on the sand
        for q in a.ell(X, Y, 1.3 * c.f / Z, .32 * c.f / Z):
            if a.get(*q) in ("s2", "s3"):
                a.set(*q, "s1")
        parasol(c, x, z, 0, cols)
    palm(c, 20.5, shore(20.5) - 1.0, 6.0, -.14, ("g0", "g1", "g3"), ("r0", "r1", "s1"), 3)
    B.draw_pads(a, c, ("s0", "s1", "s2", "s3", "white"))
    B.pad_rims(a, "s0", "s1")
    a.night.update(NIGHT, h0="244c78", h1="34608c")
    return a


# ------------------------------------------------------------------ Two-Three Strait (Sevii sea route B)
def strait_two_three():
    """Sea route B between Two and Three Island: the big grass island's open top with its tall grass, the grove
    of conifers behind on the left, the island's rock edge, and beyond it the low flat-topped rock tables
    standing in the sea with a few small pointed rocks between them. Map: data/maps/SeviiSeaRouteB."""
    a = BArt(pal(SKY, SEA, ROCK, GRASS, t0="5c4434", t1="846048", g4="1c5040"))
    hz = 27
    sky(a, hz, ((24, 18, 30, 8, 7), (176, 11, 20, 6, 3)))
    c = B.cam(a, 3.2, hz)
    pe, pp = B.pads(c)
    edge = lambda x: 30.5 + 1.1 * math.sin(x / 3.1 + .6) + .5 * noise(x / 2, 3, 4) + max(0, -x - 2) * 1.6

    def top(x, z, px):
        if z > edge(x):
            return None
        n = noise(x / 2.2, z / 2.2, 7) * .5 + noise(x / 5, z / 5, 9) * .5
        return "g3" if n > .64 else "g2" if n > .24 else "g1"
    c.ground(0, top, 160)
    # the island's edge: a low rock lip and the face dropping to the sea
    R3.render(c, lambda x, y, z: max((z - edge(x) - .2 + y * .25) * .62, y + .05, edge(x) - 4 - z), RK, (1.6, 1.2, 1.6), 4, LIT, .25,
              far=90, near=14, floor=-3, ambient=.12, shadows=False)
    # the grove behind on the left, tiered conifers as on the map
    for k in range(16):
        x = -34 + 2.2 * k + .9 * _h(k, 1, 5)
        z = edge(x) + 2 + 3.2 * _h(k, 2, 5)
        if x > -6:
            break
        tree(c, x, z, 5.6 + 1.6 * _h(k, 3, 5), ("g4", "g1", "g2"), ("t0", "t0", "t1"), k + 2, 0, "tall")
    # the rock tables out at sea
    tabs = [(4.5, 44, 3.2, 1.9, 2.0), (26.5, 62, 4.0, 2.2, 2.3), (38, 50, 3.4, 2.0, 2.1), (23, 92, 4.4, 2.4, 2.2), (70, 80, 4.6, 2.4, 2.4), (-14, 80, 3.6, 2.0, 1.9)]
    R3.render(c, R3.union(*[table(*t, round_=1.5) for t in tabs]), RK, (1.8, 1.1, 1.8), 7, LIT, .3, rock_top, .62, .3,
              far=170, near=30, floor=-1, ambient=.12, shadows=False)
    cones(c, [(-14, 56, 1.0, 1.9), (6, 76, 1.1, 2.0), (34, 54, .9, 1.6), (-26, 84, 1.2, 2.2)])
    water(a, c, hz, ("w0", "w1", "w2"), {"r3": "w1", "r2": "w0", "g2": "w1", "g1": "w0"}, .78, 9)
    horizon_haze(a, c, hz)
    foam(a, c, ("w0", "w1"), ("r0", "r1", "r2", "r3"), "white", 7, hz + 1)
    B.draw_pads(a, c, ("g1", "g2", "g3", "g3", "white"))
    B.pad_rims(a, "g1", "g0")
    keep = {q: a.get(*q) for m in a.pads.values() for q in m}
    for x0, x1, base, ln, sd in ((-14, 34, 84, 12, 3), (212, 252, 106, 16, 5), (100, 122, 62, 6, 8)):
        blades(a, sx(x0), sx(x1), base, ln, lambda q: .18 * math.sin(q / 9), ("g0", "g1", "g3"), sd, int((x1 - x0) * .7))
    for q, k in keep.items():
        a.set(*q, k)
    a.night.update(NIGHT)
    return a


# ------------------------------------------------------------------ Four-Five Strait (Sevii sea routes C and C2)
def strait_four_five():
    """Sea routes C and C2 between Four and Five Island: out on the long sandbar where it curves away through the
    pale shallows, the stepped rocks of C2 and a line of small rocks marking a channel beyond, and the wooded
    island with its beach far off on the right. Map: data/maps/SeviiSeaRouteC, SeviiSeaRouteC2."""
    a = BArt(pal(SKY, SEA, SAND, ROCK, GRASS, h0="74b0dc", h1="9ccce8", p0="5c9c6c"))
    hz = 24
    sky(a, hz, ((70, 17, 40, 11, 12), (206, 12, 24, 7, 5)), 8)
    c = B.cam(a, 4.0, hz)                                        # higher than the others, to see the bar's curve
    pe, pp = B.pads(c)
    # the bar: wide where we stand, bending away to the right and thinning as it goes
    mid = lambda z: 3.0 + .018 * max(0, z - 12) ** 2 + .8 * math.sin(z / 5)
    half = lambda z: (12 - .18 * z if z < 24 else max(1.0, 7.7 - .45 * (z - 24))) + .4 * noise(z / 2, 1, 3)

    def land(x, z, px):
        e = half(z) - abs(x - mid(z))
        if z > 74:
            e = -99
        if e > .9:
            return sand(x, z, px) if e > 1.7 else "s1" if noise(x * 1.4, z, 9) > .5 else "s0"
        if e > .25:
            return "white" if noise(x * 1.6, z * .7, 4) > .3 else "sk2"
        if e > -4.5 - .10 * z + 2.0 * noise(x / 4, z / 4, 8) - (3.0 if x > mid(z) else 0):
            return shallows(x, z, px, 5)
        return None
    c.ground(0, land, 220)
    # C2's stepped rocks, a channel of small rocks beyond, and the wooded island with its beach on the right
    R3.render(c, R3.union(table(-9, 58, 3.4, 2.0, 1.6, .8, (2.0, 1.3, 1.4, .9, .5)), table(-30, 76, 3.0, 1.8, 1.5, .8, (1.8, 1.1, 1.3, -.8, .4))), RK, (1.2, .8, 1.2), 11, LIT, .2, rock_top, .62, .3,
              far=170, near=30, floor=-1, ambient=.10, shadows=False)
    cones(c, [(30, 50, .9, 1.7), (-24, 58, 1.0, 1.8), (-6, 92, 1.0, 1.8), (-38, 100, 1.1, 2.0)], seed=6)
    isle = lambda x, y, z: max((math.hypot((x - 52) / 18.0, (z - 120) / 7.0) - 1) * 6 + y * .1, y - 3.2 - .5 * noise(x / 2, z, 3))
    R3.render(c, isle, RK, (2.2, 1.6, 2.2), 13, LIT, .25, grass_top, .62, .3, far=220, near=80, floor=-1, ambient=.10, shadows=False)
    for k in range(14):
        x = 37 + 2.4 * k + .8 * _h(k, 1, 6)
        tree(c, x, 121 + 2 * _h(k, 2, 6), 5.5 + 2 * _h(k, 3, 6), ("g0", "g1", "g2"), ("r0", "r0", "r1"), k + 30, 3.0, "tall")
    beach = lambda x, z: math.hypot((x - 40) / 6.5, (z - 112.5) / 1.8) < 1
    c.ground(0, lambda x, z, px: "s2" if beach(x, z) else None, 220)
    water(a, c, hz, ("w0", "w1", "w2"), {"r3": "w1", "r2": "w0", "g2": "w1", "g1": "w0"}, .78, 9)
    horizon_haze(a, c, hz)
    foam(a, c, ("w0", "w1"), ("h0", "h1", "sk2", "r0", "r1", "r2", "r3", "s2"), "w2", 3, hz + 1)
    parasol(c, 41, 112.6, 0, ("p0", "white"), r=1.4, h=3.2)
    B.draw_pads(a, c, ("s0", "s1", "s2", "s3", "white"))
    B.pad_rims(a, "s0", "s1")
    a.night.update(NIGHT, h0="244c78", h1="34608c")
    return a


# ------------------------------------------------------------------ Six-Seven Strait (Sevii sea routes D and D2)
def strait_six_seven():
    """Sea routes D and D2 between Six and Seven Island: the beach where the grey boulders lie heaped, the
    current running in dark streaks across the channel to the wooded island on the left, and the big domed rocks
    out at sea on the right. Map: data/maps/SeviiSeaRouteD, SeviiSeaRouteD2."""
    a = BArt(pal(SKY, SEA, SAND, ROCK, GRASS, sky="88bcec", sk2="c0dcf4", c0="2c5ca8", e0="6c707c", e1="9ca0a8", e2="cccfd4"))
    hz = 28
    sky(a, hz, ((44, 20, 30, 8, 8), (196, 12, 26, 7, 13)))
    c = B.cam(a, 3.0, hz)
    pe, pp = B.pads(c)
    shore = lambda x: 30 + 1.4 * math.sin(x / 3.6) + .6 * noise(x / 2, 4, 3) - max(0, -x - 1) * 1.5 - max(0, x - 16) * .4

    def land(x, z, px):
        e = shore(x) - z
        if e > 1.4:
            return sand(x, z, px)
        if e > .3:
            return "s1" if noise(x * 1.4, z, 9) > .55 else "s0"
        return None
    c.ground(0, land, 160)
    # the wooded island across the water on the left: its rock edge, grass and trees on top
    isl = lambda x, y, z: max((math.hypot((x + 34) / 20.0, (z - 66) / 11.0) - 1) * 6 + y * .12 + .6 * noise(x / 2, z / 2, 4), (y - 1.9 - .4 * noise(z / 2, x, 4)) * .8)
    R3.render(c, isl, RK, (2.2, 1.7, 2.2), 5, LIT, .3, grass_top, .62, .28, far=120, near=30, floor=-2, ambient=.22, shadows=False)
    for k in range(18):
        x, z = -50 + 30 * _h(k, 1, 7), 58 + 14 * _h(k, 2, 7)
        if math.hypot((x + 34) / 18.0, (z - 66) / 9.5) < 1:
            tree(c, x, z, 5.0 + 1.6 * _h(k, 3, 7), ("g0", "g1", "g2"), ("r0", "r0", "r1"), k + 5, 1.9, "tall")
    # the big domed rocks, tier on tier, and smaller ones
    def dome(cx, cz, r, h, seed):
        def f(x, y, z):
            an = math.atan2(z - cz, x - cx)
            t = min(1, max(0, y) / h)
            rr = r * (1 - t ** 1.6) ** .6 * (1 + .10 * math.sin(an * 5 + seed) + .05 * math.sin(an * 9))
            rr -= .35 * r * (int(t * 3) / 3)          # stepped, as the map draws them
            return max((math.hypot(x - cx, (z - cz) * 1.4) - rr) * .6, (y - h) * .8)
        return f
    R3.render(c, R3.union(dome(17, 48, 5.6, 5.0, 1), dome(36, 70, 7.0, 6.0, 2), dome(56, 96, 6.0, 5.0, 3)), RK, (1.6, 1.1, 1.6), 9, LIT, .25, rock_top, .70, .3,
              far=170, near=34, floor=-1, ambient=.12, shadows=False)
    cones(c, [(8, 41, .9, 1.6), (28, 40, 1.0, 1.8), (-4, 70, 1.0, 1.8), (-14, 44, .8, 1.5)], seed=4)
    water(a, c, hz, ("w0", "w1", "w2"), {"r3": "w1", "r2": "w0", "g2": "w1", "g1": "w0"}, .80, 9)
    # the current: long dark streaks lying across the sea, each with a pale crest, never against the rocks
    for y in range(hz + 2, H):
        d = c.ray(sx(120), y)
        if d[1] >= 0:
            continue
        wz = -c.pos[1] / d[1] * d[2] + c.pos[2]
        for x in range(W):
            if c.z[y][x] < 1e8 or a.get(x, y) not in ("w0", "w1", "w2"):
                continue
            wx = c.pos[0] + (x - c.vx) / c.f * wz
            u = wz / 2.6 + .10 * wx + .8 * math.sin(wx / 7)
            k = u % 1
            if wz > 16 and noise(wx / 6, int(u), 3) > .32:
                if k < .20:
                    a.set(x, y, "c0")
                elif k < .30:
                    a.set(x, y, "w2")
    horizon_haze(a, c, hz)
    foam(a, c, ("w0", "w1", "c0"), ("r0", "r1", "r2", "r3", "s0", "s1"), "white", 4, hz + 1)
    # the heap of grey boulders on the sand, left of the battle
    gb = [(-5.6, 12.6, .8), (-4.4, 13.4, .68), (-6.5, 13.8, .62), (-4.8, 12.0, .5), (-3.6, 12.4, .45)]
    R3.render(c, R3.union(*[R3.ball(x, .3 * r, z, r * 1.05, r * .9, r) for x, z, r in gb]), ["e0", "e0", "e0", "e1", "e1", "e2"], (1.6, 1.3, 1.6), 3, LIT, .12,
              far=40, near=6, small=0, ambient=.06, shadows=False)
    B.draw_pads(a, c, ("s0", "s1", "s2", "s3", "white"))
    B.pad_rims(a, "s0", "s1")
    a.night.update(NIGHT, c0="0c1c3c")
    return a


# ------------------------------------------------------------------ Eight Island
def fossil_lab(c, cx, cz, L, D, h, rise):
    """Eight Island's Fossil Lab, the sea-glass one: a long low capsule, round at both ends, its vaulted roof
    banded with silver ribs and a strip of teal glass over the middle, round portholes and a glass door in
    front. Colours l0 (ribs, shade), l1 (pale metal), white, q0 and q1 (the glass; q1 lights up at night)."""
    r = D / 2
    x0, x1 = cx - L / 2 + r, cx + L / 2 - r
    zf = cz - r
    ribs = [x0, x0 + (x1 - x0) * .26, x1 - (x1 - x0) * .26, x1]

    def front(s, t, px):
        x = x0 + s
        if t < .22:
            return "l0"
        if any(abs(x - q) < max(.14, px * .8) for q in ribs):
            return "l0"
        if abs(x - cx) < .9:                                      # the glass door and the glass band above it
            if abs(x - cx) > .78 or t > h - .12:
                return "l0"
            return "q1" if (x - cx + t * .6) % .9 < .25 else "q0"
        for q in (x0 + (x1 - x0) * .13, x1 - (x1 - x0) * .13, cx - 1.8, cx + 1.8):
            d = math.hypot(x - q, (t - 1.35) * 1.1)
            if d < .42:
                return "l0" if d > .32 else "q1" if d < .2 and x < q else "q0"
        return "white" if t > h - .3 else "l1"
    c.quad((x0, 0, zf), (x1 - x0, 0, 0), (0, h, 0), front)
    for ex, sg in ((x0, -1), (x1, 1)):                            # the round ends
        c.cyl(ex, cz, r, 0, h, lambda s, y, px, sg=sg: "l0" if y < .22 or (sg < 0 and s < -.55) or (sg > 0 and s > .35) else "white" if y > h - .3 else "l1")

    def half(x):                                                  # how far the roof reaches front and back at x
        e = max(0.0, abs(x - cx) - (L / 2 - r))
        return r * math.sqrt(max(0.0, 1 - (e / r) ** 2))

    def roof(u, v):
        x = cx - L / 2 + .02 + (L - .04) * u
        hz_ = half(x)
        w = 2 * v - 1
        return (x, h + rise * math.sqrt(max(0, 1 - w * w)) * (hz_ / r) ** .5, cz + hz_ * w)

    def paint(x, y, z, px):
        if abs(x - cx) < .9:
            return "q1" if (z * 1.4 + x) % 1 < .3 else "q0"
        if any(abs(x - q) < max(.14, px * .9) for q in ribs[1:3]) or abs(x - cx) < 1.05:
            return "l0"
        t = (y - h) / rise
        if t < .10:
            return "l0"                                           # the eave
        if t > .62 or (t > .42 and int(x / px + y / px) % 2):
            return "white"
        return "l1"
    from scenes_home import sheet
    sheet(c, roof, 36, 8, paint)


def eight_island():
    """Eight Island from the lawn by the sandy path through the town: the sea-glass Fossil Lab up on the right
    with the big rock rising behind it, the palms Billy brought from Alola all round, and a traditional house along the path
    on the left. Map: data/maps/EightIsland."""
    a = BArt(pal(SKY, SAND, ROCK, GRASS, l0="8c98a8", l1="ccd4dc", q0="3c8c9c", q1="78c4c8",
                 h0="5c3c34", h1="845a40", h2="a47870", t1="eed8a8", k="5c3c34", y="f4e0a0", f0="d85c48"))   # h2, t1 and k share the rock, sand and roof colours
    hz = 24
    sky(a, hz, ((30, 17, 36, 9, 5), (120, 10, 20, 6, 11)), 8)
    c = B.cam(a, 4.0, hz)                                        # up a little, to see over the Lab's roof
    pe, pp = B.pads(c)
    near = lambda x: 24.6 + .4 * math.sin(x / 2.6)                # the sandy path's near edge, just behind the battle
    far = lambda x: 29.4 + .4 * math.sin(x / 3.1 + 1)

    def flo(x, z, px):
        on = near(x) < z < far(x) or (far(x) - .1 < z < 34 and abs(x - 23.0) < 1.0)   # the path, and the spur up to the Lab's door
        if on:
            n = fbm(x / 2.4, z / 2.4, 7)
            return "s0" if min(z - near(x), far(x) - z) < .3 and z < far(x) else "s2" if n > .60 else "s1" if n < .22 else "s3"
        n = noise(x / 2.4, z / 2.4, 7) * .5 + noise(x / 5, z / 5, 9) * .5
        return "g3" if n > .64 else "g2" if n > .24 else "g1"
    c.ground(0, flo, 120)
    # the big rock behind the Lab, stepping in towards its foot as the map draws it
    def big(x, y, z):
        stepin = 1.4 * (y < 2.2) + .8 * (y < 1.0)
        w = 10.0 - stepin * 1.6 + .6 * math.sin(z / 3)
        return max((abs(x - 21) - w) * .6, (42.0 + stepin - z + y * .06) * .62, (y - 7.0 - .6 * noise(x / 4, z / 4, 3)) * .8)
    R3.render(c, big, RK, (2.6, 2.0, 2.6), 8, LIT, .32, rock_top, .66, .28, far=110, near=30, floor=-1, ambient=.12)
    fossil_lab(c, 23.0, 36.6, 12.0, 5.0, 2.6, 1.8)
    trad_house(c, -22.5, 37.5, 7.0, 4.2, 0, 2.0, 1.7)
    for x, z, hh, l, sd in ((11.0, 37.0, 5.8, -.10, 2), (34.5, 36.0, 6.0, .12, 5), (-10.0, 46.0, 5.4, .14, 7), (-30.5, 50, 5.8, -.1, 9),
                            (3.5, 56.0, 5.6, .08, 11), (36, 52, 5.8, -.12, 12)):
        palm(c, x, z, hh, l, ("g0", "g1", "g3"), ("r0", "r1", "s1"), sd)
    B.draw_pads(a, c, ("g1", "g2", "g3", "g3", "white"))
    B.pad_rims(a, "g1", "g0")
    for k, (x, z) in enumerate(((-6.5, 32.4), (12.6, 33.2), (-15.0, 32.0))):   # the flower clumps along the path
        X, Y, Z = c.to((x, 0, z))
        for q in range(4):
            fx, fy = X + (q - 1.5) * 2.2, Y - (q % 2)
            a.set(fx, fy, "f0"); a.set(fx + 1, fy, "y"); a.set(fx, fy - 1, "f0"); a.set(fx, fy + 1, "g0")
    a.glow |= {"y"}
    a.night.update(NIGHT, q1="d8cc98", q0="2c4c70")
    return a


# ------------------------------------------------------------------ Nine Island
def nine_house(c, x0, z0, w, d, y0, h=2.0, rh=1.6, straw=False):
    """One of Nine Island's terrace houses: a traditional house with a shopfront under a blue and white striped
    awning, its roof of brown slats or straw. Colours h0-h2 (posts, brown roof), n0-n1 (straw), t1 (walls),
    k (the dark shopfront), b0 and white (the awning), y (lamp-lit at night)."""
    def front(s, t, px):
        if s < .2 or s > w - .2:
            return "h1"
        if t > h - .35:
            return "h1"
        if t < .16:
            return "h1"
        if w * .18 < s < w * .62 and t < h - .55:
            return "y" if .9 < t < 1.2 and int(s / .5) % 2 else "k"  # the open shopfront
        return "t1"
    roof_c = ("n0", "n1", "n1") if straw else ("h0", "h1", "h2")

    def roof(s, t, px):
        if t < .22:
            return roof_c[0]
        q = (s / .34) % 1
        return roof_c[0] if q < .18 and px < .25 else roof_c[2] if q < .6 else roof_c[1]
    gable(c, x0, z0, x0 + w, z0 + d, y0, h, rh, front, lambda s, t, px: "h1" if s < .15 or t < .16 else "t1", roof, .42)
    c.quad((x0 + .15, y0 + h - .5, z0 - .02), (w - .3, 0, 0), (0, -.38, -.95),     # the striped awning over the shopfront
           lambda s, t, px: "h0" if t > .95 else "white" if int(s / .42) % 2 else "b0", -.05)
    zm = z0 + d / 2
    c.tube((x0 - .45, y0 + h + rh + .04, zm), (x0 + w + .45, y0 + h + rh + .04, zm), .14, .14, [roof_c[0], roof_c[0], roof_c[1]])


def nine_island():
    """Nine Island from the lowest terrace: the ledge up to the next one with its white steps and its row of
    houses under striped awnings, trees along the island's edge, and Navel Rock rising shelf on shelf behind the
    village with cloud lying round its top. Map: data/maps/NineIsland."""
    a = BArt(pal(SKY, SAND, ROCK, GRASS, h0="5c3c34", h1="845a40", h2="a47850", n0="b08c4c", n1="dcb86c",
                 t1="eee4c8", k="4c3c44", b0="4c7cc0", y="f4e0a0"))
    hz = 24
    sky(a, hz, ((24, 17, 32, 9, 3), (110, 9, 18, 5, 8)), 8)
    c = B.cam(a, 3.4, hz)
    pe, pp = B.pads(c)
    lip1 = lambda x: 27.0 + .35 * math.sin(x / 2.3) + .25 * noise(x, 2, 3)
    lip2 = lambda x: 38.0 + .35 * math.sin(x / 2.0 + 1) + .25 * noise(x, 4, 3)
    Y1, Y2 = 1.4, 2.8

    def flo(x, z, px):
        if z > 24.5 + .3 * math.sin(x / 3):                      # the lawn along the foot of the ledge
            return "g3" if noise(x / 1.4, z / 1.4, 7) > .6 else "g2"
        n = fbm(x / 2.4, z / 2.4, 7)
        return "s2" if n > .60 else "s1" if n < .22 else "s3"
    c.ground(0, flo, 80)
    path2 = lambda x, z: z > lip2(x) - 3.2 or abs(x + 3.4) < 1.1  # the next terrace's path along its back, and to the steps
    top = lambda x, y, z, lit: (("s2" if lit else "s1") if path2(x, z) and y < Y1 + .3 else ("g3" if noise(x, z, 4) > .5 else "g2") if lit else "g1")

    # Navel Rock: shelf on shelf above the village, up and to the right
    def shelf(cx, cz, rx, rz, h, sd):
        def f(x, y, z):
            an = math.atan2((z - cz) / rz, (x - cx) / rx)
            q = math.hypot((x - cx) / rx, (z - cz) / rz) - 1 - .06 * math.sin(an * 6 + sd) - .04 * math.sin(an * 13)
            return max(q * min(rx, rz) * .7 + .05 * max(0, y), (y - h - .15 * noise(x / 2, z / 2, sd)) * .8)
        return f
    rock = R3.union(*[shelf(19 - .3 * k, 84 + 2.6 * k, 20 - 3.4 * k, 11 - 1.9 * k, 4.6 + 3.2 * k, k + 2) for k in range(5)])
    R3.render(c, rock, RK, (3.2, 2.4, 3.2), 9, LIT, .30, rock_top, .66, .22, far=150, near=55, floor=0, ambient=.14)
    ring = []                                                     # cloud lying round the summit
    for k in range(26):
        an = 2 * math.pi * k / 26
        ring.append((18.4 + 8.0 * math.cos(an), 13.6 + .5 * (_h(k, 2, 21) - .5), 92 + 4.6 * math.sin(an), 1.5 + .9 * _h(k, 3, 21)))
    from scenes_sevii import mist
    for x, y, z, q in sorted(ring, key=lambda v: -v[2]):
        mist(c, (x, y, z), q * 1.25, q * .5, ("sk2", "white", "white"))
    # the two terraces, the houses on the nearer one, trees along the edges
    R3.render(c, R3.union(R3.wall(lip1, lambda x, z: Y1), R3.wall(lip2, lambda x, z: Y2)), RK, (3.0, 2.0, 3.0), 6, LIT, .28, top, .62, .28,
              far=70, near=12, floor=-2, ambient=.12)
    for k, (x, straw) in enumerate(((1.2, 0), (7.6, 1), (14.0, 0), (20.4, 1), (26.8, 0))):
        nine_house(c, x, lip1(x + 2.5) + 2.4, 5.2, 3.4, Y1, 2.0, 1.6, straw)
    for x, z, hh, sd, y in ((-9.5, 30.5, 3.6, 3, Y1), (-13.0, 32.5, 3.8, 5, Y1), (-16.5, 30.0, 3.4, 7, Y1), (-12, 40, 3.8, 9, Y2), (-17.5, 41, 4.0, 11, Y2),
                            (33.5, 31, 3.6, 13, Y1), (-21.5, 24.5, 3.6, 15, 0)):
        tree(c, x, z, hh, ("g0", "g1", "g2"), ("r0", "r0", "r1"), sd, y, "round")
    steps(c, -3.4, lip1(-3.4) - 1.2, lip1(-3.4) + .4, 0, Y1, 2.2, 4)
    B.draw_pads(a, c, ("s0", "s1", "s2", "s3", "white"))
    B.pad_rims(a, "s0", "s1")
    a.glow |= {"y"}
    a.night.update(NIGHT)
    return a


# ------------------------------------------------------------------ Resort Gorgeous
def hotel(c, X0, X1, Z0, Z1, HT, BAY=1.2):
    """The resort's grand hotel, after its map preview: two floors of tall windows between white pilasters, end
    pavilions standing forward under their own pyramid roofs, a gold hipped roof, a porch of white columns over
    the doors. Colours t1 (walls), white, k1 (trim and shade), k0 (dark glass), w2 (lit glass), y0-y2 (roof)."""
    def facade(s, t, px, x0=X0):
        x = x0 + s
        if t < .3:
            return "k1"
        if 2.3 < t < 2.55 or t > HT - .3:
            return "white"
        fl = 0 if t < 2.3 else 1
        u = (x - X0) % BAY
        lo, hi = (.75, 2.0) if fl == 0 else (2.9, HT - .6)
        if .34 < u < .86 and lo < t < hi:
            return "w2" if t > hi - .22 or u < .44 else "k0"
        return "white" if u < .16 else "t1"
    c.quad((X0, 0, Z0), (X1 - X0, 0, 0), (0, HT, 0), facade)
    c.quad((X0, 0, Z1), (0, 0, Z0 - Z1), (0, HT, 0), lambda s, t, px: "k1" if t < .3 or (s % BAY > .4 and (.75 < t < 2.0 or 2.9 < t < HT - .6)) else "t1")
    pav = []
    for x0, x1 in ((X0 - .3, X0 + 2.7), (X1 - 2.7, X1 + .3)):   # the end pavilions, forward and higher
        c.box(x0, 0, Z0 - .8, x1, HT + .5, Z0 + 1.0, lambda s, t, px, x0=x0: facade(s + .5, t * .95, px, x0) if t < HT + .2 else "white",
              lambda s, t, px: "t1" if t > .3 else "k1", lambda s, t, px: "k1", None)
        pav.append((x0, x1))
    E = .5
    mz = (Z0 + Z1) / 2

    def rp(lit):
        return lambda s, t, px: ("y0" if t < .2 else ("y1", "y1", "y0")[lit] if s % .6 < .14 else ("y2", "y1", "y0")[lit])
    poly3(c, [(X0 - E, HT, Z0 - E), (X1 + E, HT, Z0 - E), (X1 - 3.4, HT + 2.8, mz), (X0 + 3.4, HT + 2.8, mz)], rp(0))
    poly3(c, [(X0 - E, HT, Z1 + E), (X0 - E, HT, Z0 - E), (X0 + 3.4, HT + 2.8, mz)], rp(1))
    c.quad((X0 - E, HT - .2, Z0 - E), (X1 - X0 + 2 * E, 0, 0), (0, .2, 0), lambda *_: "y0")
    for x0, x1 in pav:
        cx, top = (x0 + x1) / 2, HT + .5
        for k, (p0, p1) in enumerate((((x0 - .25, Z0 - 1.05), (x1 + .25, Z0 - 1.05)), ((x0 - .25, Z0 + 1.25), (x0 - .25, Z0 - 1.05)))):
            tri(c, ((p0[0], top, p0[1]), (p1[0], top, p1[1]), (cx, top + 1.9, Z0 + .1)), lambda x, y, z, px, k=k: ("y0" if (x * 3) % 1 < .3 else "y1", "y2" if (z * 3) % 1 > .3 else "y1")[k])
    mx = (X0 + X1) / 2                                            # the porch: four columns and a gold pediment
    c.box(mx - 2.2, 0, Z0 - 1.6, mx + 2.2, .25, Z0, lambda *_: "k1", lambda *_: "k1", lambda *_: "k1", lambda *_: "white")
    for x in (-1.9, -.65, .65, 1.9):
        c.tube((mx + x, .25, Z0 - 1.35), (mx + x, 2.9, Z0 - 1.35), .17, .17, ["k1", "white", "white"])
    c.box(mx - 2.3, 2.9, Z0 - 1.65, mx + 2.3, 3.35, Z0, lambda s, t, px: "y1" if t > .1 else "y0", lambda *_: "y0", lambda *_: "y0", lambda *_: "y2")
    poly3(c, [(mx - 2.4, 3.35, Z0 - 1.65), (mx + 2.4, 3.35, Z0 - 1.65), (mx, 4.2, Z0 - 1.65)], lambda s, t, px: "y2" if t > .12 else "y1")
    c.quad((mx - 1.1, .25, Z0 - .02), (2.2, 0, 0), (0, 2.2, 0), lambda s, t, px: "y1" if s < .12 or s > 2.08 or t > 2.08 else "k0")


def resort_gorgeous():
    """Resort Gorgeous, Tycoon Lee's grand hotel on its islet: the sand in front with the empty loungers, the lawn
    behind its white railing, the hotel up on the right among its trees, and the sea dotted with rocks on the
    left with a bare little islet out in it. Map: data/maps/FiveIsland_ResortGorgeous."""
    a = BArt(pal(SKY, SEA, SAND, g0="3c7c50", g1="68b060", g2="a8d878", t1="ecdcb0", k0="545870", k1="aca8a0",
                 y0="8c5c38", y1="c08c48", y2="ecc470", p="d86048"))
    hz = 26
    sky(a, hz, ((34, 18, 40, 11, 7), (226, 13, 30, 8, 12)), 8)
    c = B.cam(a, 3.0, hz)
    pe, pp = B.pads(c)
    shore = lambda x: 40 + .8 * math.sin(x / 4) - max(0, -x - 1) * 1.15 + .5 * noise(x / 2, 3, 4)
    rail_z = lambda x: 28.0

    def land(x, z, px):
        e = shore(x) - z
        if e < 0:
            return None
        if z > rail_z(x) and x > -1.5:                            # the lawn, in squares, with flower beds before the hotel
            if 31.0 < z < 32.6 and x > 6 and int(x / 1.6) % 3:
                return "p" if _h(int(x * 4), int(z * 4), 3) > .5 else "g0"
            v = fbm(x * .6, z * .6, 4)
            return "g2" if v > .62 else "g1" if (int(x / 1.2) + int(z / 1.2)) % 2 or v > .4 else "g0"
        if e < .8:
            return "s1" if noise(x * 1.4, z, 9) > .5 else "s0"
        return sand(x, z, px)
    c.ground(0, land, 140)
    hotel(c, 7.0, 31.0, 36.5, 42.5, 4.7)
    for k, (x, z, h) in enumerate(((4.2, 35.0, 3.8), (3.0, 39.5, 4.4), (34.0, 35.4, 4.0), (5.8, 44.0, 4.2), (-.4, 33.0, 3.4))):
        tree(c, x, z, h, ("g0", "g1", "g2"), ("y0", "y0", "y1"), 40 + k, 0)
    for k in range(26):                                           # the railing round the lawn
        x = -1.5 + k * 1.2
        c.tube((x, 0, rail_z(x)), (x, .8, rail_z(x)), .07, .07, ["k1", "white"])
    c.tube((-1.5, .78, 28.0), (31, .78, 28.0), .06, .06, ["k1", "white"])
    # the sea on the left, its rocks, and the bare islet
    for k in range(18):
        x, z = -70 + 66 * _h(k, 2, 30), 34 + 60 * _h(k, 3, 30)
        if shore(x) > z - 3:
            continue
        R3.render(c, R3.spire(x, z, .7 + .3 * _h(k, 4, 30), .9 + .5 * _h(k, 5, 30)), ["k0", "k0", "y0", "k1", "k1", "white"], (.8, .6, .8), 4 + k, LIT, .1,
                  far=110, near=10, shadows=False, small=.1)
    R3.render(c, R3.ball(-34, .2, 66, 4.4, 3.0, 3.6), ["y0", "y0", "s0", "s0", "s1", "s2"], (1.3, 1.0, 1.3), 6, LIT, .25, far=110, near=30, small=.3, shadows=False)
    water(a, c, hz, ("w0", "w1", "w2"), {"s2": "w1", "k1": "w1"}, .78, 7)
    horizon_haze(a, c, hz)
    foam(a, c, ("w0", "w1"), ("s0", "s1", "s2", "k0", "k1", "y0"), "white", 6, hz + 1)
    B.draw_pads(a, c, ("s0", "s1", "s2", "s3", "white"))
    B.pad_rims(a, "s0", "s1")
    for k, x in enumerate((-9.5, -6.6)):                          # empty loungers on the sand, one parasol shut
        z = 21.0 + .4 * k
        poly3(c, [(x - .45, .32, z - .9), (x + .45, .32, z - .9), (x + .45, .32, z + .5), (x - .45, .32, z + .5)], lambda s, t, px: "white" if int(t / .3) % 2 else "y2")
        poly3(c, [(x - .45, .32, z + .5), (x + .45, .32, z + .5), (x + .45, .95, z + .95), (x - .45, .95, z + .95)], lambda s, t, px: "white" if int(t / .3) % 2 else "y2")
        c.box(x - .45, 0, z - .9, x + .45, .3, z + .5, None, lambda *_: "k1", lambda *_: "k1")
    c.tube((-4.9, 0, 21.6), (-4.9, 2.2, 21.6), .05, .05, ["k1", "white"])
    c.tube((-4.9, .9, 21.6), (-4.9, 2.35, 21.6), .3, .1, ["y0", "p", "y2"])
    a.glow |= {"w2"}
    a.night.update(NIGHT, w2="f0d890")
    return a


# ------------------------------------------------------------------ the Water Labyrinth
def water_labyrinth():
    """The Water Labyrinth north of Five Island: the little islet's sandy path through its grass and flowers,
    its rock edge, the raised corner of the islet on the right, and the sea all round packed with the low dark
    rocks that make the maze. Map: data/maps/FiveIsland_WaterLabyrinth."""
    a = BArt(pal(SKY, SEA, SAND, ROCK, GRASS, q0="4c5470", q1="6c7894", f0="d85c48", f1="f4c858"))
    hz = 22
    sky(a, hz, ((40, 15, 36, 10, 9), (176, 8, 22, 6, 4)), 7)
    c = B.cam(a, 4.6, hz)                                        # up high, to look out over the maze
    pe, pp = B.pads(c)
    lip = lambda x: 32.0 + .6 * math.sin(x / 2.4) + .3 * noise(x, 1, 5) - max(0, -x - 4) * .9
    path = lambda x, z: abs(x - 3.0 - .18 * (z - 10) - 1.6 * math.sin(z / 5)) < 4.6 + .5 * noise(z / 2, 3, 6)

    def top(x, z, px):
        if z > lip(x):
            return None
        if path(x, z):
            n = fbm(x / 2.4, z / 2.4, 7)
            return "s2" if n > .60 else "s1" if n < .24 else "s3"
        n = noise(x / 1.4, z / 1.4, 7) * .55 + noise(x / 4, z / 4, 9) * .45
        return "g3" if n > .64 else "g2" if n > .22 else "g1"
    c.ground(0, top, 120)
    # the islet's edge, and its raised corner on the right behind the battle
    R3.render(c, lambda x, y, z: max((z - lip(x) - .1 + y * .25) * .62, y + .05, lip(x) - 4 - z), FAR, (1.6, 1.2, 1.6), 4, LIT, .25,
              far=90, near=14, floor=-3, ambient=.12, shadows=False)
    knoll = lambda x, y, z: max((16.0 - x + y * .15) * .62, (28.5 - z + y * .1) * .62, (y - 1.8 - .2 * noise(x / 2, z, 3)) * .8, (z - lip(x) + .3) * .6)
    R3.render(c, knoll, RK, (2.2, 1.6, 2.2), 7, LIT, .3, grass_top, .62, .28, far=90, near=20, floor=-2, ambient=.12)
    # the maze: rows of low rocks across the sea, each in its ring of foam
    rocks = []
    for row, z in enumerate((41.0, 52.0, 68.0)):
        gap = (4, 22, -10)[row]                                   # one way through each line, never in step
        x = -64 + 2.3 * row
        k = 0
        while x < 72:
            r = 1.0 + .4 * _h(k, row, 3)
            if abs(x - gap) > 5.0 and z > lip(x) + 5.5:
                rocks.append((x, z + 1.6 * (_h(k, row + 9, 3) - .5), r))
            x += 5.0 + 2.6 * _h(k, row + 4, 3) + 1.6 * row
            k += 1
    for k, (x, z, r) in enumerate(rocks):
        R3.render(c, R3.ball(x, .05 * r, z, r * 1.2, r * .55, r), ["q0", "q0", "q0", "q1", "q1", "w2"], (1.2, 1.0, 1.2), k + 3, LIT, .15,
                  far=150, near=6, small=.2, shadows=False, ambient=.06)
    water(a, c, hz, ("w0", "w1", "w2"), {"q1": "w0"}, .78, 9)
    horizon_haze(a, c, hz)
    for k, (x, z, r) in enumerate(rocks):                         # foam round each rock, lying on the water
        for q in range(24):
            an = 2 * math.pi * q / 24
            X, Y, Z = c.to((x + 1.45 * r * math.cos(an), 0, z + 1.2 * r * math.sin(an)))
            if 0 <= int(X) < W and 0 <= int(Y) < H and c.z[int(Y)][int(X)] > 1e8 and _h(q, k, 9) > .25:
                a.set(X, Y, "white" if math.sin(an) < .3 else "w2")
                if Z < 40:
                    a.set(X + 1, Y, "white")
    foam(a, c, ("w0", "w1"), ("r0", "r1", "r2", "r3"), "white", 8, hz + 1)
    B.draw_pads(a, c, ("s0", "s1", "s2", "s3", "white"))
    B.pad_rims(a, "s0", "s1")
    for k, (x, z) in enumerate(((-6.0, 24.5), (-9.5, 19.0), (15.5, 25.0), (-3.5, 13.0))):   # the islet's flowers
        if pe.inside(x, z, .2) or pp.inside(x, z, .2):
            continue
        X, Y, Z = c.to((x, 0, z))
        for q in range(4):
            fx, fy = X + (q - 1.5) * 3.0, Y - (q % 2)
            col = ("f0", "f1")[q % 2]
            a.set(fx, fy, col); a.set(fx + 1, fy, col); a.set(fx, fy - 1, col); a.set(fx + 1, fy - 1, "white"); a.set(fx, fy + 1, "g1"); a.set(fx + 1, fy + 1, "g1")
    a.night.update(NIGHT)
    return a


PLACES = [("sx_eight_island", "Eight Island", eight_island), ("sx_nine_island", "Nine Island", nine_island),
          ("sx_resort_gorgeous", "Resort Gorgeous", resort_gorgeous), ("sx_water_labyrinth", "Water Labyrinth", water_labyrinth),
          ("sx_strait_one_two", "One-Two Strait (route A)", strait_one_two),
          ("sx_strait_two_three", "Two-Three Strait (route B)", strait_two_three),
          ("sx_strait_four_five", "Four-Five Strait (routes C, C2)", strait_four_five),
          ("sx_strait_six_seven", "Six-Seven Strait (routes D, D2)", strait_six_seven)]

WHERE = dict(sx_eight_island=["MAPSEC_EIGHT_ISLAND"], sx_nine_island=["MAPSEC_NINE_ISLAND"],
             sx_resort_gorgeous=["MAPSEC_FIVE_RESORT_GORGEOUS"], sx_water_labyrinth=["MAPSEC_FIVE_WATER_LABYRINTH"],
             sx_strait_one_two=["MAPSEC_ONE_TWO_STRAIT"], sx_strait_two_three=["MAPSEC_TWO_THREE_STRAIT"],
             sx_strait_four_five=["MAPSEC_FOUR_FIVE_STRAIT"], sx_strait_six_seven=["MAPSEC_SIX_SEVEN_STRAIT"])
