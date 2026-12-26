"""Sevii, part A: One, Two, Three and Four Island and the places round them, each drawn from its finished map.

The islands keep their FireRed and LeafGreen layouts, so every picture is built from the map's own pieces: the
pink-brown island rock, mint grass, the traditional houses with their slatted brown roofs, the ferry piers, and
the round sea rocks dotted about the water. Caves (Mt. Ember's insides, Dunsparce Tunnel, Icefall Cave) have no
night. As in scenes_v1, every pad sits on open floor below the wall line, the landmark stands up and to the right
round the enemy, and the left, under the enemy's healthbox, stays quiet.
"""
import math

import bbkit as B
from bbkit import BArt, H, W, _h, noise, sx
import rock3d as R3
from persp import blades
from scenes_v2 import cumulus, hip, mountain
from scenes_sevii import plume, wisp
from world import fbm, gable, poly3, puff, tree, water
from scenes_v1 import falls, far_range, snowfall  # noqa: F401

RK = ["r0", "r0", "r1", "r1", "r2", "r3"]                         # the islands' pink-brown rock
LIT = (-.6, .62, -.5)
PINE = ("g0", "g1", "g2")


# ------------------------------------------------------------------ shared pieces
def sky(a, top, low, y_low, clouds=()):
    a.bands([(0, top), (y_low, low)])
    for x, base, w, h, sd in clouds:
        cumulus(a, sx(x), base, w, h, [low, "white", "white"], sd)


def grass_floor(lo="g2", hi="g3", dk="g1", s=4):
    def p(x, z, px):
        n = fbm(x / 2.2, z / 2.2, s)
        return hi if n > .60 else dk if n < .22 else lo
    return p


def ledge(c, zf, h, top=None, seed=6, near=10, far=70, rows=(0, H), ramp=RK, light=LIT):
    """A wall of island rock with a flat top at height h (a number or h(x, z)): the map's terrace edges."""
    hf = h if callable(h) else (lambda x, z: h)
    top = top or (lambda x, y, z, lit: ("g3" if noise(x * 1.2, z, 5) > .5 else "g2") if lit else "g1")
    R3.render(c, R3.wall(zf, hf), ramp, (2.4, 1.8, 2.4), seed, light, .30, top, .62, .28, far=far, near=near, rows=rows, floor=-2, ambient=.10)


def sea(a, c, hz, ref=None, rocks=(), ramp=("q0", "q0", "q0", "q1", "q2", "q2"), glint=.78, haze_rows=2, seed=3):
    """The sea to the horizon, with the round rocks that stand in the Sevii sea, each in a ring of foam."""
    for k, (x, z, r) in enumerate(rocks):
        R3.render(c, R3.ball(x, .05 * r, z, r * 1.15, r * .8, r), list(ramp), (1.4, 1.1, 1.4), seed + k, LIT, .15, far=150, near=4, small=.2, shadows=False, ambient=.06)
    water(a, c, hz, ("w0", "w1", "w2"), ref or {"white": "w2", "sk2": "w2"}, glint, 9)
    for y in range(hz, hz + haze_rows):                           # the far line of the sea, hazy
        for x in range(W):
            if c.z[y][x] > 1e8 or a.get(x, y) in ("w0", "w1"):
                a.set(x, y, "w2" if (x + y) % 3 else "w1")
    for k, (x, z, r) in enumerate(rocks):                         # foam round each rock, lying on the water
        n = 26
        for q in range(n):
            an = 2 * math.pi * q / n
            for rr in (1.25, 1.45):
                X, Y, Z = c.to((x + rr * r * math.cos(an), 0, z + rr * .9 * r * math.sin(an)))
                if 0 <= int(X) < W and 0 <= int(Y) < H and c.z[int(Y)][int(X)] > 1e8 and _h(q, int(rr * 9), k + seed) > .3:
                    a.set(X, Y, "white" if rr < 1.3 else "w2")
                    if Z < 30:
                        a.set(X + 1, Y, "white" if rr < 1.3 else "w2")


def trad_house(c, x0, z0, w, d, y0=0.0, h=2.0, rh=1.6, lit_windows=True):
    """A Sevii traditional house, as on the maps: pale timber walls between dark posts, lattice windows, a dark
    doorway, and a steep roof of brown slats. Colours h0-h2 (roof and posts), t1 (walls), k (doorway), y (the
    paper windows, lamp-lit at night)."""
    def front(s, t, px):
        if t < .16 or s < .22 or s > w - .22 or abs(s - w * .5) < .12 or t > h - .2:
            return "h1"
        if abs(s - w * .66) < .5 and t < 1.45:
            return "k"                                            # the open doorway
        lat = (s * 3.0) % 1 < max(.2, px * 3.0) or (t * 3.0) % 1 < max(.2, px * 3.0)
        if .6 < t < 1.45 and (w * .1 < s < w * .42 or s > w * .84):
            return "h1" if lat else "y" if lit_windows else "t1"
        return "t1"

    def end(s, t, px):
        return "h1" if s < .15 or t < .16 or t > h - .2 else "t1"

    def roof(s, t, px):
        if t < .24:
            return "h0"
        q = (s / .36) % 1
        return "h0" if q < .16 and px < .25 else "h2" if q < .55 else "h1"
    gable(c, x0, z0, x0 + w, z0 + d, y0, h, rh, front, end, roof, .45)
    zm = z0 + d / 2
    c.tube((x0 - .5, y0 + h + rh + .05, zm), (x0 + w + .5, y0 + h + rh + .05, zm), .16, .16, ["h0", "h0", "h1"])


def centre(c, x0, z0, w, d, y0=0.0, h=2.6):
    """A Pokemon Center: pale walls, glass doors, a red hipped roof with a white band and the Ball sign.
    Colours p0-p1 (red), c1 (walls), b0 (glass), white, y (windows, lit at night)."""
    def front(s, t, px):
        if t < .14:
            return "p0"
        if abs(s - w / 2) < 1.0 and t < 1.6:
            return "p0" if abs(s - w / 2) < .07 or t > 1.48 or abs(s - w / 2) > .9 else "b0"
        if 1.65 < t < 2.4 and abs(s - w / 2) < .62:
            d_ = math.hypot((s - w / 2) / .62, (t - 2.0) / .36)
            if d_ < 1:
                return "p0" if d_ > .8 or abs(t - 2.0) < .05 else "p1" if t > 2.0 else "white"
        if .7 < t < 1.55 and (.5 < s < w / 2 - 1.4 or w / 2 + 1.4 < s < w - .5):
            return "p0" if (s * 2) % 1 < .14 or t < .78 else "y"
        return "c1"
    c.quad((x0, y0, z0), (w, 0, 0), (0, h, 0), front)
    c.quad((x0 + w, y0, z0), (0, 0, d), (0, h, 0), lambda s, t, px: "p0" if t < .14 or (.7 < t < 1.55 and int(s) % 2) else "c1")
    c.quad((x0, y0, z0 + d), (0, 0, -d), (0, h, 0), lambda s, t, px: "c1")

    def rf(s, t, px, e, v):
        return "white" if v < .18 else "p0" if e < .14 else "p1"
    hip(c, x0 + w / 2, z0 + d / 2, w + .5, d + .5, y0 + h, w * .5, d * .3, y0 + h + 1.6, rf,
        lambda s, t, px, e, v: "white" if v < .18 else "p0")
    c.box(x0 + w * .25, y0 + h + 1.6, z0 + d * .35, x0 + w * .75, y0 + h + 1.75, z0 + d * .65, None, None, None, lambda s, t, px: "p0")


def kanto_house(c, x0, z0, w, d, y0=0.0, h=2.0, rh=1.3, roof=("p0", "p1")):
    """One of the islands' older houses (FireRed's): pale walls, a window either side of the door and a tiled
    gable roof in red or orange. Colours t1 (walls), h1 (frames), b0 (glass), y (glass lit at night), k (door)."""
    def front(s, t, px):
        if t < .14:
            return "h1"
        if abs(s - w * .5) < .45 and t < 1.35:
            return "h1" if abs(s - w * .5) > .36 or t > 1.26 else "k"
        if .6 < t < 1.4 and (abs(s - w * .2) < .5 or abs(s - w * .8) < .5):
            return "h1" if abs((s - w * .2) if s < w / 2 else (s - w * .8)) > .40 or t < .68 or t > 1.32 else "y"
        return "t1"

    def rf(s, t, px):
        return roof[0] if t < .22 or (t / .42) % 1 < max(.2, px * 2.4) else roof[1]
    gable(c, x0, z0, x0 + w, z0 + d, y0, h, rh, front, lambda s, t, px: "h1" if t < .14 else "t1", rf, .4)
    zm = z0 + d / 2
    c.tube((x0 - .45, y0 + h + rh + .02, zm), (x0 + w + .45, y0 + h + rh + .02, zm), .13, .13, [roof[0], roof[0], roof[1]])


def steps(c, x, z0, z1, y0, y1, w=2.2, n=5, cols=("white", "r2", "r1")):
    """White stone steps up a ledge, as between the map's terraces."""
    for k in range(n):
        h0, h1 = (y1 - y0) * k / n, (y1 - y0) * (k + 1) / n
        zz = z0 + (z1 - z0) * k / n
        c.box(x - w / 2, y0, zz, x + w / 2, y0 + h1, z1, lambda s, t, px, h0=h0, h1=h1: cols[0] if t > (h0 + h1) / 2 else cols[1] if t > h0 else None,
              lambda *_: cols[1], lambda *_: cols[2], lambda *_: cols[0])


def flowers(a, c, spots, cols=("f0", "f1", "white")):
    for k, (x, z) in enumerate(spots):
        X, Y, Z = c.to((x, 0, z))
        for q in range(5):
            dx, dy = int(4 * (_h(q, k, 3) - .5) * 12 / Z * 3), int(2 * (_h(q, k, 4) - .5))
            c.put(X + dx, Y + dy, Z - .1, cols[q % 2])
            c.put(X + dx, Y + dy - 1, Z - .1, cols[2] if q == 2 else cols[q % 2])


def tall_grass(a, x0, x1, base, length, seed, ramp=("g1", "g2", "g3")):
    blades(a, sx(x0), sx(x1), base, length, lambda x: .18 * math.sin(x / 9), ramp, seed, int((x1 - x0) * .7))


def keep_pads(a):
    return {q: a.get(*q) for m in a.pads.values() for q in m}




# ------------------------------------------------------------------ One Island
def one_island():
    """One Island from the lower lawn by the harbour: the rock face of the terrace above with its white steps,
    a traditional house and the Pokemon Center up on the top, the island's pines behind. Map: data/maps/OneIsland."""
    a = BArt(dict(sky="7cc0f0", sk2="b4dcf8", white="fffcf0",
                  g0="2c7058", g1="4c9868", g2="78c088", g3="a8dca0",
                  r0="7c5458", r1="a47870", r2="c89c8c", r3="e4c4b0",
                  h0="5c3c34", h1="845a40", h2="a47850", t1="e4d8b8", k="4c3c44", y="f4e0a0",
                  p0="9c3438", p1="d0504c", c1="f0ece0", b0="5c88b0"))
    hz = 27
    sky(a, "sky", "sk2", 18, ((30, 20, 34, 9, 4), (128, 12, 22, 6, 9)))
    c = B.cam(a, 2.6, hz, 210)
    pe, pp = B.pads(c)
    zf = lambda x: 31.0 + .4 * math.sin(x / 2.3) + .3 * noise(x, 2, 3) - max(0, -x - 9) * .25
    c.ground(0, grass_floor(), 80)
    top = 1.3
    for x, z, hh, sd in ((-13.5, 38, 5.6, 1), (-16.5, 40.5, 6.2, 2), (-19.5, 37.5, 5.8, 3), (17.5, 39, 5.6, 5), (20.5, 41.5, 6.4, 6), (23.5, 38.0, 5.4, 7)):
        tree(c, x, z, hh, PINE, ("h0", "h0", "h1"), sd, top, "tall")
    trad_house(c, -10.0, 35.0, 7.4, 4.6, top, 2.0, 1.8)
    centre(c, 6.0, 35.5, 8.6, 5.0, top)
    ledge(c, zf, top, near=16)
    steps(c, -1.8, zf(-1.8) - 1.2, zf(-1.8) + .4, 0, top, 2.4, 4)
    B.draw_pads(a, c, ("g1", "g2", "g3", "g3", "white"))
    B.pad_rims(a, "g1", "g0")
    flowers(a, c, ((-12, 20), (-10, 16), (18.5, 22), (21, 26)), ("p1", "t1", "white"))
    a.glow |= {"y"}
    a.night.update(sky="1c2c58", sk2="2c4474", white="b8c4e0")
    return a


# ------------------------------------------------------------------ Kindle Road
def kindle_road():
    """Kindle Road, the long beach up One Island's east side: sand between the sea on the left and the island's
    cliffs on the right, sea rocks offshore, and Mt. Ember steaming at the road's end. Map: data/maps/OneIsland_KindleRoad."""
    a = BArt(dict(sky="78bcf0", sk2="b0dcfa", white="ffffff",
                  w0="3c78c4", w1="5c9cdc", w2="94ccf0",
                  s0="c4a070", s1="dcc08c", s2="f0dcac", s3="fcf0cc",
                  r0="7c5054", r1="a4706c", r2="c89888", r3="e4c0ac",
                  m0="b08078", m1="d0a49c", m2="ecc8bc", q0="5c6478", q1="848ca0", q2="b0b8c8",
                  g1="4c9868", g2="78c088", g3="a8dca0"))
    hz = 30
    sky(a, "sky", "sk2", 20, ((40, 22, 30, 8, 3),))
    c = B.cam(a, 2.4, hz, 160)
    pe, pp = B.pads(c)

    def ember(x, z):                                              # Mt. Ember at the road's end, over the cliffs
        d = math.hypot((x - 14) / 34, (z - 150) / 30)
        an = math.atan2(z - 150, x - 14)
        d *= 1 + .1 * math.sin(an * 5 + 2) + .06 * math.sin(an * 11)
        return min(22 + .8 * math.sin(x * .5), 30 * max(0, 1 - d) ** 1.05)
    mountain(a, ember, ["m0", "m1", "m1", "m2"], hz, c.f, 2.4, 100, 200, sx(120), hz + 2, light=(-.7, .45), step=.04)
    xm, ym, _ = c.to((14, 22, 150))
    plume(a, xm - 1, ym, 20, 2.5, .2, ("sk2", "white", "white"), 4)

    shore = lambda z: -9.0 - .12 * z + 1.0 * math.sin(z / 3.4) + .5 * noise(z, 2, 3)

    def land(x, z, px):
        e = x - shore(z)
        if e < -.4:
            return None
        if e < .35 and noise(z * 1.6, x * .7, 4) > .32:
            return "white"
        if e < 1.5:
            return "s1" if noise(x * 1.4, z, 9) > .55 else "s0"
        n = fbm(x / 2.6, z / 2.6, 7)
        return "s2" if n > .58 else "s3"
    c.ground(0, land, 140)
    # the island's cliff along the right of the road, running away towards the mountain
    cx = lambda z: 22 - .10 * z + .9 * math.sin(z / 2.7) + .4 * noise(z, 1, 3)
    ctop = lambda x, z: 6.5 + .7 * math.sin(z / 2.1) - .02 * z
    top = lambda x, y, z, lit: ("g3" if noise(x, z, 4) > .5 else "g2") if lit else "g1"
    R3.render(c, lambda x, y, z: max((cx(z) - x + y * .1) * .62, (y - ctop(x, z)) * .8), RK, (2.4, 1.8, 2.4), 7, LIT, .30, top, .62, .28,
              far=110, near=8, floor=-2, ambient=.10)
    sea(a, c, hz, {"white": "w2", "m2": "w2", "m1": "w1"},
        ((-16, 30, .9), (-25, 44, 1.2), (-13, 56, .8), (-34, 34, 1.0), (-22, 72, 1.3), (-38, 58, 1.2)))
    f = R3.union(*[R3.ball(x, .15 * r, z, r * 1.2, r * .8, r) for x, z, r in ((16.5, 13, .7), (-2.0, 36, .5), (14, 34, .6))])
    R3.render(c, f, RK, (3, 2.6, 3), 3, LIT, .1, far=40, near=3, small=0, ambient=.04, shadows=False)
    B.draw_pads(a, c, ("s0", "s1", "s2", "s3", "white"))
    B.pad_rims(a, "s0", "s1")
    a.night.update(sky="1c2c58", sk2="2c4474", white="b4c4e4", w0="102448", w1="1c3864", w2="34548c")
    return a


# ------------------------------------------------------------------ Treasure Beach
def treasure_beach():
    """Treasure Beach, south of One Island: the sand and its patch of tall grass, open sea all round with the
    sea rocks scattered across it, and a low point of island rock on the right. Map: data/maps/OneIsland_TreasureBeach."""
    a = BArt(dict(sky="84c4f4", sk2="c0e4fa", white="ffffff",
                  w0="3474c0", w1="5498dc", w2="8cc8f0",
                  s0="c09c6c", s1="dcbc88", s2="f0d8a8", s3="fcecc8",
                  r0="7c5054", r1="a4706c", r2="c89888", r3="e4c0ac", q0="5c6478", q1="848ca0", q2="b0b8c8",
                  g0="2c7058", g1="4c9868", g2="78c088", g3="a8dca0"))
    hz = 30
    sky(a, "sky", "sk2", 20, ((30, 27, 40, 10, 6), (150, 24, 30, 8, 2), (236, 28, 24, 7, 11)))
    c = B.cam(a, 2.4, hz, 160)
    pe, pp = B.pads(c)
    shore = lambda x: 33 + 2.0 * math.sin(x / 4.2 + 1) + .8 * noise(x / 2, 1, 5) - max(0, -x - 14) * .5
    patch = lambda x, z: math.hypot((x + 13) / 7.5, (z - 19) / 6.0) + .25 * (noise(x / 2, z / 2, 3) - .5) < 1

    def land(x, z, px):
        e = shore(x) - z
        if e < -.4:
            return None
        if e < .4 and noise(x * 1.6, z * .7, 4) > .3:
            return "white"
        if e < 1.6:
            return "s1" if noise(x * 1.4, z, 9) > .55 else "s0"
        if patch(x, z):
            return "g1" if fbm(x, z, 4) > .55 else "g2"
        n = fbm(x / 2.6, z / 2.6, 7)
        return "s2" if n > .58 else "s3"
    c.ground(0, land, 120)
    # the point of rock on the right, running out into the sea
    px_ = lambda z: 17 + .25 * (z - 10) + .6 * math.sin(z / 1.6)
    R3.render(c, lambda x, y, z: max((px_(z) - x + y * .2) * .62, (y - 2.2 - .5 * math.sin(z / 1.3) + .06 * max(0, z - 30)) * .8), RK, (2.0, 1.6, 2.0), 8, LIT, .3,
              lambda x, y, z, lit: ("g3" if noise(x, z, 4) > .5 else "g2") if lit else "g1", .62, .28, far=90, near=6, floor=-2, ambient=.10)
    sea(a, c, hz, {"white": "w2", "r3": "w2"},
        ((-4, 44, 1.0), (7, 60, 1.2), (-17, 52, 1.1), (-30, 70, 1.3), (-2, 84, 1.1), (-42, 50, 1.2), (14, 90, 1.3)))
    B.draw_pads(a, c, ("s0", "s1", "s2", "s3", "white"))
    B.pad_rims(a, "s0", "s1")
    keep = keep_pads(a)
    for k in range(5):                                            # the tall grass, in clumps over the patch
        x, z = -17 + 8 * _h(k, 1, 6), 15 + 9 * _h(k, 2, 6)
        X, Y, Z = c.to((x, 0, z))
        blades(a, X - 70 / Z * 2, X + 70 / Z * 2, Y - 2, 60 / Z + 3, lambda q: .15 * math.sin(q / 7), ("g0", "g1", "g3"), k + 3, int(40 / Z * 4))
    for q, k in keep.items():
        a.set(*q, k)
    for k in range(9):                                            # things glinting in the sand
        x, z = -4 + 26 * _h(k, 1, 13), 9 + 18 * _h(k, 2, 13)
        if pe.inside(x, z, .2) or pp.inside(x, z, .2) or patch(x, z):
            continue
        X, Y, Z = c.to((x, 0, z))
        a.set(X, Y, "white"); a.set(X - 1, Y, "s3"); a.set(X + 1, Y, "s3"); a.set(X, Y - 1, "s3")
    a.night.update(sky="1c2c58", sk2="2c4474", white="b4c4e4", w0="102448", w1="1c3864", w2="34548c")
    return a


# ------------------------------------------------------------------ Mt. Ember
def mt_ember_exterior():
    """At Mt. Ember's foot: the pink rock path and its patches of grass, boulders, the first terrace with a
    plank ladder up it, steam from the cracks, and the summit high behind. Map: data/maps/MtEmber_Exterior."""
    a = BArt(dict(sky="88b8e8", sk2="bcdcf4", white="fffcf4", haze="e4ecf0",
                  r0="704858", r1="9c6468", r2="c88c80", r3="e4b4a0",
                  m0="9c7078", m1="c09090", m2="dcb4a8",
                  f0="b07c70", f1="cc9c8c", f2="e4bcaa",
                  g0="3c8068", g1="6cb890", g2="a4dcac", y0="a87840", y1="ecc060", k="4c3444"))
    hz = 30
    a.bands([(0, "sky"), (18, "sk2")])
    cumulus(a, sx(20), 22, 34, 9, ["sk2", "white", "white"], 5)
    c = B.cam(a, 2.4, hz, 170)
    pe, pp = B.pads(c)

    def peak(x, z):                                               # the summit, up and to the right
        d = math.hypot((x - 30) / 40, (z - 160) / 30)
        an = math.atan2(z - 160, x - 30)
        d *= 1 + .12 * math.sin(an * 5 + 1) + .08 * math.sin(an * 11)
        return min(24 + 1.2 * math.sin(x * .9), 34 * max(0, 1 - d) ** 1.1)
    mountain(a, peak, ["m0", "m1", "m1", "m2"], hz, c.f, 2.4, 100, 220, sx(120), hz + 2, light=(-.7, .45), step=.04)
    xm, ym, _ = c.to((27, 24.5, 160))
    plume(a, xm, ym + 2, 24, 3, .2, ("sk2", "haze", "white"), 5)

    def ground(x, z, px):
        q = abs(x - 3.0) + 1.6 * (noise(x / 3, z / 3, 3) - .5) - .12 * z
        if q > 13.5:
            n = fbm(x / 1.8, z / 2, 6)
            return "g2" if n > .55 else "g1" if n > .3 else "g0"
        n = fbm(x / 3.2, z / 3.2, 5)
        return "f2" if n > .64 else "f0" if n < .20 else "f1"
    c.ground(0, ground, 80)
    zf = lambda x: 31.5 + .7 * math.sin(x / 2.0 + 1) + .4 * noise(x, 3, 2) - max(0, -x - 10) * .4
    top = lambda x, y, z, lit: (("g2" if noise(x * 1.3, z, 5) > .5 else "g1") if lit else "g0") if noise(x * .4, z * .5, 3) > .5 else ("r3" if lit else "r2")
    cave = R3.tunnel(16.0, zf(16) + .4, 1.5, 2.6, 0, 9, -.1)
    body = R3.cut(R3.wall(zf, lambda x, z: 2.9 + .4 * noise(x / 2, z, 4)), cave)
    R3.render(c, body, RK, (2.3, 1.8, 2.3), 8, LIT, .28, top, .62, .25,
              lambda x, y, z: "k" if z > zf(x) + .9 and abs(x - 16) < 1.6 and y < 2.6 else None, far=60, near=14, rows=(0, 80), ambient=.08)
    # the plank ladder up the terrace, left of the battle
    lx, lw = -3.8, 1.8

    def plank(s, t, px):
        e = t % .46
        return "k" if abs(s - lw / 2) < .06 else ("y0" if min(s, lw - s) < .16 else "k") if e < .15 else "y1" if e > .25 else "y0"
    c.quad((lx - lw / 2, 0, zf(lx) - 1.0), (lw, 0, 0), (0, 3.1, .8), plank, -.6)
    f2 = R3.union(*[R3.ball(x, .2, z, r, r * .85, r * .9) for x, z, r in ((-13, 16, .9), (-11.5, 15.2, .45), (19, 17, .8), (21, 21, .5), (-6.5, 27, .6), (24, 27, .8))])
    R3.render(c, f2, RK, (3, 2.6, 3), 3, LIT, .1, far=40, near=8, small=0, shadows=False, ambient=.06)
    B.draw_pads(a, c, ("f0", "f1", "f2", "r3", "white"))
    B.pad_rims(a, "f0", "r1")
    for k, (x, z, r) in enumerate(((9.0, 33.0, 20), (-11.5, 31.5, 24))):                  # steam from the cracks
        X, Y, _ = c.to((x, 2.9, z))
        plume(a, X, Y + 2, r, 2, .17, ("sk2", "haze", "white"), k + 2)
    a.night.update(sky="1c2a54", sk2="2c4070", white="b8c4e0", haze="8c98b8")
    return a


def mt_ember():
    """Inside Mt. Ember (the Ruby Path and the summit path): a hall of pink-red rock, warm steam rising from
    vents in the floor, and the way on into the dark. Map: data/maps/MtEmber_RubyPath_1F and the rest."""
    a = BArt(dict(k="502c3c", r0="844854", r1="ac6464", r2="d08878", r3="ecb09c",
                  f0="a46460", f1="c08074", f2="d89c88", f3="ecbca4",
                  v0="d8b0ac", v1="f0d8d0", v2="fff4ec"))
    c = B.cam(a, 1.8, 46 - 9, 138)
    pe, pp = B.pads(c)

    def shape(x, y, z):
        n = noise(x * .8 + z * .5, y * .8 + z * .3, 7)
        hall = (math.hypot((x - 2.5) / (16 - .1 * z), max(0, y - .6) / 5.0) - 1) * 2.4 + .4 * (n - .5)
        on = (math.hypot((x + 3.0 + .12 * z) / 2.8, max(0, y - .6) / 3.0) - 1) * 2.0 + .35 * (n - .5)
        inner = min(max(hall, z - 42), max(on, 36 - z, z - 80))
        return -max(inner, .1 * noise(x, z, 3) - y) * .6
    vents = [(-7.5, 13.0), (12.5, 27.0), (-3.0, 35.0), (18.0, 15.0)]

    def flo(x, y, z, lit):
        if y > .7:
            return None
        if pe.inside(x, z, .05) or pp.inside(x, z, .05):
            return "f2"
        for vx, vz in vents:
            q = math.hypot((x - vx) / 1.0, (z - vz) / .7)
            if q < 1:
                return "k" if q < .5 else "r0"
        n = fbm(x / 1.6, z / 1.6, 4)
        if abs(math.sin(x * .45 + z * .3 + 2.2 * noise(x / 3, z / 3, 2))) < .05:
            return "f0"                                           # cracks across the floor
        return "f3" if n > .64 else "f2" if n > .40 else "f1" if lit else "f0"
    dim = {"r3": "r2", "r2": "r1", "r1": "r0", "f3": "f2", "f2": "f1", "f1": "f0"}

    def hz_(col, t, x, y):
        if t > 54:
            return "k"
        if t > 42 or (t > 38 and (x + y) % 2):
            return dim.get(dim.get(col, col), col)
        return col
    R3.render(c, shape, ["r0", "r0", "r1", "r2", "r2", "r3"], (2.8, 2.0, 2.8), 11, (-.45, .5, -.8), .26, flo, .70, .30,
              far=90, near=1.2, floor=-3, shadows=False, ambient=.18, haze=hz_)
    for y in range(H):
        for x in range(W):
            if c.z[y][x] > 54:
                a.set(x, y, "k")
    spots = [(-10.5, 18, .9), (15.5, 9, .8), (7.0, 44, 1.0), (-8.5, 32, 1.1), (19.5, 31, .9)]
    f = R3.union(*[R3.ball(x, .25 * r, z, r * 1.1, r * .9, r) for x, z, r in spots if not (pe.inside(x, z, .25) or pp.inside(x, z, .25))])
    R3.render(c, f, ["r0", "r0", "r1", "r1", "r2", "r3"], (2.6, 2.0, 2.6), 4, (-.4, .6, -.6), .12, far=60, near=3, small=.2, ambient=.08, shadows=False)
    B.draw_pads(a, c, ("r0", "f1", "f2", "f3", "r3"))
    B.pad_rims(a, "r0", "f0")
    keep = keep_pads(a)
    for k, (x, z) in enumerate(vents):                            # steam rising from the vents
        X, Y, Z = c.to((x, 0, z))
        plume(a, X, Y, 150 / Z * 3.0, 70 / Z * .35, .16, ("v0", "v1", "v2"), k + 4)
    for q, k in keep.items():
        a.set(*q, k)
    a.floor_names = {"f0", "f1", "f2", "f3", "v0", "v1", "v2"}
    a.no_night = True
    return a


# ------------------------------------------------------------------ Two Island
def two_island():
    """Two Island's lower lawn: the terrace above it with the red-roofed house and the market stall under its
    striped awning, the row of round trees and the flower beds along the ledge. Map: data/maps/TwoIsland."""
    a = BArt(dict(sky="80c0f0", sk2="b8dcf8", white="fffcf0",
                  g0="2c7058", g1="4c9868", g2="78c088", g3="a8dca0",
                  r0="7c5458", r1="a47870", r2="c89c8c", r3="e4c4b0",
                  h1="7c5444", t1="ece4cc", k="4c3c44", b0="6890b8", y="f4e0a0",
                  p0="9c3c40", p1="cc5c50", o0="b0603c", o1="e08c50", y1="f0c850"))
    hz = 27
    sky(a, "sky", "sk2", 18, ((60, 18, 30, 8, 3), (230, 14, 20, 6, 7)))
    c = B.cam(a, 2.6, hz, 210)
    pe, pp = B.pads(c)
    zf = lambda x: 31.5 + .4 * math.sin(x / 2.1) + .3 * noise(x, 2, 5)
    c.ground(0, grass_floor(), 80)
    top = 1.3
    kanto_house(c, 10.5, 36.5, 5.6, 4.2, top, 2.0, 1.4, ("p0", "p1"))
    kanto_house(c, 16.8, 37.0, 5.8, 4.2, top, 2.0, 1.4, ("o0", "o1"))
    # the market stall: four posts, a table of goods, a striped awning
    x0, z0, w, d = 2.6, 34.5, 6.0, 2.6
    for x in (x0, x0 + w):
        for z in (z0, z0 + d):
            c.tube((x, top, z), (x, top + 2.4, z), .09, .09, ["h1", "h1", "t1"])
    c.box(x0 + .3, top, z0 + .2, x0 + w - .3, top + .9, z0 + 1.2, lambda s, t, px: "h1" if t < .7 else "t1", None, lambda *_: "h1",
          lambda s, t, px: ("p1", "y1", "g2", "o1")[int(s / .5) % 4] if t > .2 else "t1")
    stripe = lambda s, t, px: "y1" if int(s / .6) % 2 else "white"
    c.quad((x0 - .3, top + 2.2, z0 - .5), (w + .6, 0, 0), (0, .6, d + .6), stripe, -.05)
    c.quad((x0 - .3, top + 1.9, z0 - .5), (w + .6, 0, 0), (0, .3, 0), lambda s, t, px: "y1" if int(s / .6) % 2 else "white", -.05)
    for k in range(5):                                            # the island's row of round trees
        x = -9.6 + 2.4 * k
        tree(c, x, 34.0 + .6 * (k % 2), 3.4, ("g0", "g1", "g2"), ("h1", "h1", "r1"), k + 4, top, "round")
    for x, z, hh, sd in ((-17.5, 38, 5.6, 1), (-20.5, 40, 6.0, 2), (-14.5, 40.5, 6.0, 3), (25.5, 41.0, 5.4, 9)):
        tree(c, x, z, hh, PINE, ("h1", "h1", "r1"), sd, top, "tall")
    ledge(c, zf, top, near=16)
    steps(c, 1.6, zf(1.6) - 1.2, zf(1.6) + .4, 0, top, 2.4, 4)
    B.draw_pads(a, c, ("g1", "g2", "g3", "g3", "white"))
    B.pad_rims(a, "g1", "g0")
    flowers(a, c, ((-14.0, 27.0), (-11.5, 24.0), (-9, 21), (16.5, 24), (19, 27)), ("p1", "y1", "white"))
    a.glow |= {"y"}
    a.night.update(sky="1c2c58", sk2="2c4474", white="b8c4e0")
    return a


# ------------------------------------------------------------------ Cape Brink
def cape_brink():
    """Cape Brink, Two Island's northern point: the grass shelf high over the sea, the old traditional house
    at its tip, sea rocks far below, and the island's cliffs falling away on the left. Map: data/maps/TwoIsland_CapeBrink."""
    a = BArt(dict(sky="78bcf0", sk2="b4dcfa", white="ffffff",
                  w0="3474c0", w1="5498dc", w2="8cc8f0",
                  g0="2c7058", g1="4c9868", g2="78c088", g3="a8dca0",
                  r0="7c5458", r1="a47870", r2="c89c8c", r3="e4c4b0",
                  h0="5c3c34", h1="845a40", h2="a47850", t1="e4d8b8", k="4c3c44", y="f4e0a0"))
    hz = 30
    sky(a, "sky", "sk2", 20, ((40, 24, 40, 10, 5), (190, 20, 28, 7, 12)))
    c = B.cam(a, 2.6, hz, 190)
    pe, pp = B.pads(c)
    edge = lambda x: 36 + 1.0 * math.sin(x / 2.6) + .5 * noise(x / 2, 3, 4) - .5 * max(0, -x - 6) - .4 * max(0, x - 22)

    def shelf(x, z, px):
        e = edge(x) - z
        if e < 0:
            return None                                           # over the edge: the sea far below
        if e < .5 + px:
            return "r1" if noise(x * 2, 1, 6) > .45 else "r0"      # the lip of rock
        if e < 1.4:
            return "g1"
        n = fbm(x / 2.2, z / 2.2, 4)
        return "g3" if n > .60 else "g1" if n < .22 else "g2"
    c.ground(0, shelf, 90)
    trad_house(c, 7.0, 33.0, 8.4, 4.4, 0, 2.1, 1.9)
    # the cliffs on the left, running down to the sea
    ridge = lambda z: -17 + .15 * (z - 10) + 1.0 * math.sin(z / 2.4) + .4 * noise(z, 2, 6)
    R3.render(c, lambda x, y, z: max((x - ridge(z) + y * .15) * .62, (y - 3.6 + .06 * max(0, z - 20) - .5 * noise(z / 2, x, 4)) * .8), RK, (2.4, 1.8, 2.4), 9, LIT, .30,
              lambda x, y, z, lit: ("g3" if noise(x, z, 4) > .5 else "g2") if lit else "g1", .62, .28, far=90, near=6, floor=-2, ambient=.10)
    sea(a, c, hz, {"white": "w2", "sk2": "w2"}, haze_rows=2)
    B.draw_pads(a, c, ("g1", "g2", "g3", "g3", "white"))
    B.pad_rims(a, "g1", "g0")
    a.glow |= {"y"}
    a.night.update(sky="1c2c58", sk2="2c4474", white="b4c4e4", w0="102448", w1="1c3864", w2="34548c")
    return a


# ------------------------------------------------------------------ Three Island
def three_island():
    """Three Island's sandy main street: grass either side, the island's grey post fences, the dark pines all
    round, and a traditional house behind its fence. Map: data/maps/ThreeIsland."""
    a = BArt(dict(sky="84c4f0", sk2="bce0f8", white="fffcf0",
                  g0="2c6c58", g1="4c9468", g2="78bc88", g3="a8d8a0",
                  s0="c4a474", s1="dcc090", s2="ecd4a8", s3="f8e8c4",
                  e0="7c8490", e1="b4bcc4", e2="e0e4e8",
                  h0="5c3c34", h1="845a40", h2="a47850", t1="e4d8b8", k="4c3c44", y="f4e0a0"))
    hz = 30
    sky(a, "sky", "sk2", 20, ((150, 16, 26, 7, 2),))
    c = B.cam(a, 2.4, hz, 180)
    pe, pp = B.pads(c)
    road = lambda z: 3.0 + 1.5 * math.sin(z / 10 + .5)

    def flo(x, z, px):
        e = abs(x - road(z)) - (8.5 - .10 * z) + .8 * (noise(z / 2, x / 3, 3) - .5)
        if e < 0:
            n = fbm(x / 2.4, z / 2.4, 7)
            return "s2" if n > .60 else "s1" if n < .25 else "s3"
        if e < .5:
            return "s0"
        return "g3" if fbm(x / 2, z / 2, 4) > .6 else "g2"
    c.ground(0, flo, 90)
    # the wall of pines all round the town
    for k in range(34):
        x = -34 + 2.1 * k + .8 * _h(k, 1, 5)
        z = 44 + 3 * _h(k, 2, 5)
        tree(c, x, z, 6.2 + 1.6 * _h(k, 3, 5), PINE, ("h0", "h0", "h1"), k, 0, "tall")
    trad_house(c, 9.0, 36.0, 8.0, 4.4, 0, 2.1, 1.8)
    for x, z, hh, sd in ((-15.5, 30, 5.4, 41), (-18.5, 33, 6.0, 42), (22.5, 31.5, 5.8, 43)):
        tree(c, x, z, hh, PINE, ("h0", "h0", "h1"), sd, 0, "tall")

    def fence(x0, x1, z, gap=None):                               # grey posts and two rails
        n = int((x1 - x0) / 1.0)
        for i in range(n + 1):
            x = x0 + i * (x1 - x0) / n
            if gap and gap[0] < x < gap[1]:
                continue
            c.box(x - .2, 0, z - .2, x + .2, 1.25, z + .2, lambda s, t, px: "e2" if t > 1.1 or s < .1 else "e1", None, lambda *_: "e0", lambda *_: "e2")
        for y in (.5, .95):
            for i in range(n):
                xa, xb = x0 + i * (x1 - x0) / n, x0 + (i + 1) * (x1 - x0) / n
                if gap and (gap[0] < xa < gap[1] or gap[0] < xb < gap[1]):
                    continue
                c.box(xa, y, z - .08, xb, y + .16, z + .08, lambda s, t, px: "e1" if t > .06 else "e0", None, None, lambda *_: "e2")
    fence(-22, 26, 33.5, (-2.0, 6.0))
    B.draw_pads(a, c, ("s0", "s1", "s2", "s3", "white"))
    B.pad_rims(a, "s0", "s1")
    a.glow |= {"y"}
    a.night.update(sky="1c2c58", sk2="2c4474", white="b8c4e0")
    return a


# ------------------------------------------------------------------ Three Isle Port
def three_isle_port():
    """Three Isle Port: the sand square inside its ring of stone posts, the island's rock wall behind with
    the dark mouth of Dunsparce Tunnel, and the sea and the far rock with its own cave on the right.
    Map: data/maps/ThreeIsland_Port."""
    a = BArt(dict(sky="80c0f0", sk2="b8dcf8", white="ffffff",
                  w0="3474c0", w1="5498dc", w2="8cc8f0",
                  s0="c4a474", s1="dcc090", s2="ecd4a8", s3="f8e8c4",
                  r0="7c5458", r1="a47870", r2="c89c8c", r3="e4c4b0",
                  e0="7c8490", e1="b4bcc4", e2="e0e4e8", q0="5c6478", q1="848ca0", q2="b0b8c8",
                  g1="4c9868", g2="78c088", g3="a8dca0", k="3c3040"))
    hz = 30
    sky(a, "sky", "sk2", 20, ((40, 16, 26, 7, 3), (226, 18, 22, 6, 8)))
    c = B.cam(a, 2.4, hz, 180)
    pe, pp = B.pads(c)
    zf = lambda x: 31.0 + .5 * math.sin(x / 2.2) + .3 * noise(x, 2, 7) - max(0, -x - 14) * .4 + max(0, x - 9) * 3.0
    edge = lambda x: 33.0 + .3 * math.sin(x / 1.7)                 # the square's far kerb on the right; the sea beyond

    def flo(x, z, px):
        if x > 8.5 and z > edge(x) + 1.2:
            return None
        if x > 8.5 and z > edge(x):
            return "e0" if z > edge(x) + .9 else "e1"             # the stone kerb
        n = fbm(x / 2.4, z / 2.4, 7)
        return "s2" if n > .60 else "s1" if n < .25 else "s3"
    c.ground(0, flo, 90)
    top = lambda x, y, z, lit: ("g3" if noise(x, z, 4) > .5 else "g2") if lit else "g1"
    hole = R3.tunnel(3.5, zf(3.5) + .3, 1.6, 2.6, 0, 9, -.1)
    R3.render(c, R3.cut(R3.wall(lambda x: zf(x) if x < 12 else 999, lambda x, z: 3.4 + .5 * noise(x / 2, z, 4) + .12 * max(0, -x - 4)), hole), RK, (2.4, 1.8, 2.4), 6, LIT, .30, top, .62, .28,
              lambda x, y, z: "k" if z > zf(x) + .8 and abs(x - 3.5) < 1.7 and y < 2.6 else None, far=70, near=14, rows=(0, 80), floor=-2, ambient=.10)
    # the far rock across the water, with the other cave in it
    zf2 = lambda x: 56 + .8 * math.sin(x / 2.6) - .2 * (x - 20)
    hole2 = R3.tunnel(24.0, zf2(24) + .3, 1.6, 2.6, 0, 9, -.1)
    R3.render(c, R3.cut(R3.wall(lambda x: zf2(x) if x > 14 else 999, lambda x, z: 3.6 + .5 * noise(x / 2, z, 5)), hole2), RK, (2.6, 2.0, 2.6), 9, LIT, .30, top, .62, .28,
              lambda x, y, z: "k" if z > zf2(x) + .8 and abs(x - 24) < 1.7 and y < 2.6 else None, far=90, near=30, rows=(0, 60), floor=-2, ambient=.10)
    sea(a, c, hz, {"white": "w2", "r3": "w2", "r2": "w1"}, ((17, 44, .9), (30, 40, 1.1)))
    post = lambda x, z: c.box(x - .4, 0, z - .4, x + .4, 1.1, z + .4, lambda s, t, px: "e2" if t > .95 else "e1", None, lambda *_: "e0", lambda *_: "g2")
    for x in (10.5, 14.5, 18.5, 22.5):                            # the stone posts along the kerb
        post(x, edge(x) + .5)
    for x in (-17, -13, -9, -5):                                  # and along the foot of the rock on the left
        post(x, zf(x) - 1.4)
    B.draw_pads(a, c, ("s0", "s1", "s2", "s3", "white"))
    B.pad_rims(a, "s0", "s1")
    a.night.update(sky="1c2c58", sk2="2c4474", white="b4c4e4", w0="102448", w1="1c3864", w2="34548c")
    return a


# ------------------------------------------------------------------ Dunsparce Tunnel
def dunsparce_tunnel():
    """Dunsparce Tunnel, dug through Three Island's rock: a dry, sandy passage with banded earth walls, the
    burrows the Dunsparce dug, loose rocks, and the tunnel running on into the dark. Map: data/maps/ThreeIsland_DunsparceTunnel."""
    a = BArt(dict(k="40343c", r0="745a48", r1="98745a", r2="bc966e", r3="dcbc8c",
                  f0="ac8c64", f1="c4a47a", f2="d8bc90", f3="ecd4a8", d0="584438"))
    c = B.cam(a, 1.7, 46 - 9, 140)
    pe, pp = B.pads(c)

    def shape(x, y, z):
        n = noise(x * .7 + z * .4, y * .7 + z * .3, 3)
        hall = (math.hypot((x - 3.0) / (14.5 - .12 * z), max(0, y - .5) / 4.2) - 1) * 2.4 + .3 * (n - .5)
        on = (math.hypot((x - 4.5 + .1 * z) / 2.6, max(0, y - .5) / 2.8) - 1) * 2.0 + .3 * (n - .5)
        inner = min(max(hall, z - 40), max(on, 34 - z, z - 80))
        return -max(inner, .1 * noise(x, z, 3) - y) * .6

    def flo(x, y, z, lit):
        if y > .7:
            return None
        if pe.inside(x, z, .05) or pp.inside(x, z, .05):
            return "f2"
        n = fbm(x / 1.4, z / 1.4, 5)
        if abs(math.sin(x * 2.2 + 1.5 * noise(z / 3, x / 3, 4))) < .07 and z > 8:
            return "f1"                                           # furrows left by the digging
        return "f3" if n > .64 else "f2" if n > .42 else "f1" if lit else "f0"
    dim = {"r3": "r2", "r2": "r1", "r1": "r0", "f3": "f2", "f2": "f1", "f1": "f0"}

    def hz_(col, t, x, y):
        if t > 52:
            return "k"
        if t > 40 or (t > 36 and (x + y) % 2):
            return dim.get(dim.get(col, col), col)
        return col

    def strata(x, y, z):                                          # banded earth in the walls
        if y < .7:
            return None
        b = (y + .25 * noise(x / 3, z / 3, 6) + .04 * z) % 1.25
        return "r0" if b < .10 else "r1" if b < .22 else None
    R3.render(c, shape, ["r0", "r0", "r1", "r2", "r3", "r3"], (4.2, 1.5, 4.2), 5, (-.55, .55, -.6), .20, flo, .70, .15, strata,
              far=90, near=1.2, floor=-3, shadows=False, ambient=.22, haze=hz_)
    for y in range(H):
        for x in range(W):
            if c.z[y][x] > 52:
                a.set(x, y, "k")
    # burrows in the walls, where the Dunsparce came through
    for k, (x, y, z, r) in enumerate(((-11.0, 1.5, 21, 1.2), (16.5, 1.3, 24, 1.1), (-8.5, 2.4, 33, .9), (11.5, 1.0, 36, .8))):
        X, Y, Z = c.to((x, y, z))
        rr = r * c.f / Z
        for q in a.ell(X, Y, rr * 1.15, rr * .85):
            if c.z[q[1]][q[0]] < Z + 3 and a.get(*q) in ("r0", "r1", "r2", "r3"):
                d_ = math.hypot((q[0] - X) / (rr * 1.15), (q[1] - Y) / (rr * .85))
                a.set(*q, "k" if d_ < .66 else "d0" if q[1] < Y - rr * .2 else "r3" if q[1] > Y + rr * .3 else "r1")
    spots = [(-8.5, 14, .8), (14.5, 10, .7), (7.0, 42, .9), (-7.0, 30, 1.0), (16.0, 30, .8), (-12, 9, .5)]
    f = R3.union(*[R3.ball(x, .25 * r, z, r * 1.1, r * .9, r) for x, z, r in spots if not (pe.inside(x, z, .25) or pp.inside(x, z, .25))])
    R3.render(c, f, ["r0", "r0", "r1", "r1", "r2", "r3"], (2.6, 2.0, 2.6), 4, (-.4, .6, -.6), .12, far=60, near=3, small=.2, ambient=.08, shadows=False)
    B.draw_pads(a, c, ("r0", "f1", "f2", "f3", "f3"))
    B.pad_rims(a, "r0", "f0")
    a.floor_names = {"f0", "f1", "f2", "f3"}
    a.no_night = True
    return a


# ------------------------------------------------------------------ Bond Bridge
def bond_bridge():
    """Bond Bridge: the sand bank on the west shore, the channel beyond it, and the long plank bridge running
    across the water to the wooded far side. Map: data/maps/ThreeIsland_BondBridge."""
    a = BArt(dict(sky="80c0f0", sk2="b8dcf8", white="ffffff",
                  w0="3474c0", w1="5498dc", w2="8cc8f0",
                  s0="c4a474", s1="dcc090", s2="ecd4a8", s3="f8e8c4",
                  g0="2c6c58", g1="4c9468", g2="78bc88", g3="a8d8a0",
                  y0="9c7444", y1="d0a860", y2="ecd088", h0="5c4034", q0="5c6478", q1="848ca0", q2="b0b8c8"))
    hz = 23
    sky(a, "sky", "sk2", 15, ((30, 14, 30, 8, 2), (200, 11, 24, 7, 6)))
    c = B.cam(a, 2.4, hz, 170)
    pe, pp = B.pads(c)
    shore = lambda x: 22.0 + 1.0 * math.sin(x / 3.5 + .4) + .4 * noise(x / 2, 2, 3) + max(0, -x - 8) * 1.2
    far = lambda x: 54 - .3 * max(0, x - 10) + 1.2 * math.sin(x / 5)

    def land(x, z, px):
        e = shore(x) - z
        if e < -.3:
            if z > far(x):
                n = fbm(x / 3, z / 3, 2)
                return "s2" if n > .5 else "s3"                   # the far bank
            return None
        if e < .4 and noise(x * 1.6, z * .7, 4) > .3:
            return "white"
        if e < 1.6:
            return "s1" if noise(x * 1.4, z, 9) > .55 else "s0"
        n = fbm(x / 2.6, z / 2.6, 7)
        return "s2" if n > .58 else "s3"
    c.ground(0, land, 200)
    for k in range(40):                                           # the woods on both sides
        x = -60 + 120 * _h(k, 1, 8)
        z = far(x) + 3 + 8 * _h(k, 2, 8)
        tree(c, x, z, 6 + 2 * _h(k, 3, 8), PINE, ("h0", "h0", "y0"), k, 0, "tall")
    for k in range(10):
        x, z = -17 - 6 * _h(k, 1, 9), 18 + 22 * _h(k, 2, 9)
        tree(c, x - .3 * (z - 18), z, 5.5 + 1.8 * _h(k, 3, 9), PINE, ("h0", "h0", "y0"), k + 50, 0, "tall")
    # the bridge: from our bank on the left, across to the far side
    p0, p1 = (-11.0, 0, 26.0), (24.0, 0, 56.0)
    L = math.hypot(p1[0] - p0[0], p1[2] - p0[2])
    ux, uz = (p1[0] - p0[0]) / L, (p1[2] - p0[2]) / L
    wv = 1.8
    nx, nz = -uz * wv, ux * wv
    deck = .8

    def planks(s, t, px):
        return "h0" if (s / .45) % 1 < max(.12, px * 1.6) else "y2" if t < .2 or t > wv - .2 else "y1"
    c.quad((p0[0] - nx / 2, deck, p0[2] - nz / 2), (p1[0] - p0[0], 0, p1[2] - p0[2]), (nx, 0, nz), planks)
    c.quad((p0[0] - nx / 2, deck - .25, p0[2] - nz / 2), (p1[0] - p0[0], 0, p1[2] - p0[2]), (0, .25, 0), lambda s, t, px: "y0")
    for k in range(0, int(L), 3):                                 # posts and the rails
        for sd in (-.5, .5):
            x, z = p0[0] + ux * k + nx * sd, p0[2] + uz * k + nz * sd
            c.tube((x, -.8, z), (x, deck + .8, z), .09, .09, ["h0", "y0", "y1"])
    for sd in (-.5, .5):
        c.tube((p0[0] + nx * sd, deck + .75, p0[2] + nz * sd), (p1[0] + nx * sd, deck + .75, p1[2] + nz * sd), .05, .05, ["y0", "y1", "y2"])
    sea(a, c, hz, {"white": "w2", "y1": "w1", "y2": "w2", "g2": "w1", "g1": "w0"},
        ((4, 34, 1.0), (-4, 44, .9), (18, 32, .8), (30, 40, 1.1), (12, 48, .8)))
    B.draw_pads(a, c, ("s0", "s1", "s2", "s3", "white"))
    B.pad_rims(a, "s0", "s1")
    a.night.update(sky="1c2c58", sk2="2c4474", white="b4c4e4", w0="102448", w1="1c3864", w2="34548c")
    return a


# ------------------------------------------------------------------ Berry Forest
def berry(a, x, y, r, dark, body, shine="white"):
    a.fill(a.ell(x, y, r + .4, r + .4), dark); a.fill(a.ell(x - .5, y - .6, r - .4, r - .4), body)
    a.set(x - r * .5, y - r * .6, shine)


def berry_forest():
    """Berry Forest on Three Island: a clearing in the misty trees, one of the forest's still pools behind,
    and bushes heavy with berries at the sides. Map: data/maps/ThreeIsland_BerryForest."""
    a = BArt(dict(far="b4dcc4", mist="dcf4dc", g0="20585c", g1="387c68", g2="64a874", g3="a0d088",
                  t0="54485c", t1="80686c", t2="b09888", p0="b83c6c", p1="f47c98", b0="4450a8", b1="7c98ec",
                  w1="84c8d0", white="fcfff4"))
    hz = 24
    a.bands([(0, "far")])
    a.fill({p for p in a.ell(sx(150), 20, 62, 23) if sum(p) % 2}, "mist"); a.fill(a.ell(sx(150), 20, 58, 21), "mist")
    c = B.cam(a, 3.0, hz, 170)
    pe, pp = B.pads(c)
    pool = lambda x, z: math.hypot((x - 7) / 10.0, (z - 31.5) / 5.0) + .14 * (noise(x, z, 5) - .5) < 1

    def floor(x, z, px):
        if pool(x, z):
            return None
        n = fbm(x / 2.8, z / 3.0, 6)
        if z > 44:
            return "g3" if n > .5 else "g2"
        return "g3" if n > .72 else "g2" if n > .36 else "g1"
    c.ground(0, floor, 80)
    for i in range(34):                                           # trunks fading into the mist
        x, z = -28 + 1.9 * i + .9 * _h(i, 1, 4), 47 + 10 * _h(i, 2, 4)
        c.tube((x, 0, z), (x + .2, 16, z), .38, .34, ["far", "far", "mist"] if z > 52 else ["g2", "far", "far"])
    for i, (x, z) in enumerate(((-13, 40), (-9, 44), (17, 43), (21, 40), (-3, 46), (12, 47))):
        c.tube((x, -.1, z), (x + .2, 16, z), .55, .5, ["g1", "t1", "t2"])
        puff(c, (x - .7, .4, z - .5), 1.0, ["g1", "g2", "g3"], i, 1.6)
    for i, (x, y, z, r) in enumerate(((-14, 7.2, 40, 3.4), (-8.5, 8.2, 43, 3.0), (-2, 9.6, 46, 2.8), (12, 9.0, 46, 3.0), (17.5, 8.0, 43, 3.2), (22, 7.2, 40, 3.4))):
        puff(c, (x, y, z), r, ("g0", "g1", "g2"), i + 20, 1.6)
    water(a, c, hz, ("g1", "w1", "white"), {"t0": "g0", "t1": "g0", "t2": "t1", "g3": "w1", "g2": "g1", "g1": "g0", "mist": "mist", "far": "far"}, .84, 8, wob=.6)

    def bush(x, z, r, seed, dk, lt):                              # a round bush with fruit on it
        for k, (dx, dy, q) in enumerate(((-.7, .34, .62), (.7, .36, .60), (0, .55, .8), (-.2, .24, .7))):
            puff(c, (x + dx * r, dy * r, z - .06 * k), q * r, ("g1", "g2", "g3"), seed + k, 1.3)
        for k in range(10):
            bx, by, d = c.to((x + (_h(k, 1, seed) - .5) * 2.1 * r, r * (.22 + .85 * _h(k, 2, seed)), z - r * .5))
            yy, xx = int(min(H - 1, max(0, by))), int(min(W - 1, max(0, bx)))
            if d < c.z[yy][xx] + 1.2:
                berry(a, bx, by, max(1.5, .14 * c.f / d), dk, lt)
    bush(-14.5, 22.0, 1.6, 3, "b0", "b1"); bush(-10.0, 30.0, 1.4, 7, "p0", "p1"); bush(17.0, 33.0, 1.5, 12, "p0", "p1"); bush(-4.0, 34.5, 1.2, 15, "b0", "b1")
    for y in range(28, 40):                                       # mist lying on the far side of the pool
        for x in range(W):
            v = noise(x / 24, y / 4, 8) + .3 * math.sin(math.pi * (y - 28) / 12)
            if 38 < c.z[y][x] < 90 and (v > .80 or v > .66 and (x + y) % 2):
                a.set(x, y, "mist")
    up = {"g0": "g1", "g1": "g2", "g2": "g3", "far": "mist", "t0": "t1", "t1": "t2"}
    for x0, w in ((sx(150), 8),):                                 # light coming down through the leaves
        for y in range(0, 60):
            for q in range(w):
                x = int(x0 + q - y * .30)
                if (x + y) % 2 and 0 <= x < W and c.z[y][x] > 30:
                    a.set(x, y, up.get(a.get(x, y), a.get(x, y)))
    B.draw_pads(a, c, ("g0", "g1", "g2", "g3", "g3"))
    B.pad_rims(a, "g1", "g0")
    from persp import leaves
    bx = W - 1                                                    # a bough across the top right, with fruit hanging
    pts = [(bx - t * 96, 2 + 8 * t + 4 * math.sin(t * 5)) for t in [i / 12 for i in range(13)]]
    for p_, q_ in zip(pts, pts[1:]):
        a.line(*p_, *q_, "t0", 3); a.line(p_[0], p_[1] - 1, q_[0], q_[1] - 1, "t1", 1)
    leaves(a, [(x + 3 * (_h(i, 3, 7) - .5), y + 1, (.4 + 2.0 * _h(i, k, 6))) for i, (x, y) in enumerate(pts) for k in range(4)], ("g0", "g1", "g3"), 6, 8)
    for i, (x, y) in enumerate(pts[1::3]):
        for dx, dy in ((-2, 9), (3, 12)):
            a.line(x, y, x + dx, y + dy - 3, "g0"); berry(a, x + dx, y + dy, 2.6, *(("p0", "p1") if i % 2 else ("b0", "b1")))
    a.night.update(far="1c3040", mist="3c5464", white="c0d0dc")
    return a


# ------------------------------------------------------------------ Four Island
def four_island():
    """Four Island's lawn: the Day Care under its long orange roof, the island's pines, and the rock behind
    with the dark mouth of Icefall Cave. (The big pond lies flat on the ground and doesn't show from down
    here, so it's left out.) Map: data/maps/FourIsland."""
    a = BArt(dict(sky="84c4f0", sk2="c0e0f8", white="fffcf0",
                  g0="2c7058", g1="4c9868", g2="78c088", g3="a8dca0",
                  r0="7c5458", r1="a47870", r2="c89c8c", r3="e4c4b0",
                  h1="7c5444", t1="ece4cc", k="3c3040", y="f4e0a0", o0="b0603c", o1="e08c50"))
    hz = 26
    sky(a, "sky", "sk2", 16, ((40, 12, 30, 8, 5),))
    c = B.cam(a, 2.6, hz, 200)
    pe, pp = B.pads(c)
    lawn = grass_floor()
    c.ground(0, lawn, 90)
    # the high rock behind the town, with the cave mouth on the right
    zf = lambda x: 47 + .6 * math.sin(x / 2.4) + .4 * noise(x, 3, 3) - max(0, x - 14) * .3
    hole = R3.tunnel(21.5, zf(21.5) + .3, 1.6, 2.7, 0, 9, -.1)
    body = R3.cut(R3.wall(zf, lambda x, z: 4.3 + .6 * noise(x / 2, z, 4) + .06 * max(0, x)), hole)
    R3.render(c, body, RK, (2.6, 2.0, 2.6), 6, LIT, .30,
              lambda x, y, z, lit: ("g3" if noise(x, z, 4) > .5 else "g2") if lit else "g1", .62, .28,
              lambda x, y, z: "k" if z > zf(x) + .8 and abs(x - 21.5) < 1.7 and y < 2.7 else None, far=90, near=20, rows=(0, 70), floor=-2, ambient=.10)
    for x, z, hh, sd in ((-17.5, 44.5, 5.4, 1), (-20, 42, 5.8, 2), (-22.5, 45, 5.2, 3), (27.5, 41.5, 5.6, 5), (-3, 43.5, 5.0, 6), (-6, 41.5, 5.4, 4)):
        tree(c, x, z, hh, PINE, ("h1", "h1", "r1"), sd, 0, "tall")
    kanto_house(c, 4.5, 36.0, 11.0, 4.4, 0, 2.2, 1.5, ("o0", "o1"))
    B.draw_pads(a, c, ("g1", "g2", "g3", "g3", "white"))
    B.pad_rims(a, "g1", "g0")
    flowers(a, c, ((3.5, 34.5), (16.5, 35), (19, 35.5), (-17, 26), (-15, 22)), ("o1", "t1", "white"))
    a.glow |= {"y"}
    a.night.update(sky="1c2c58", sk2="2c4474", white="b8c4e0")
    return a


# ------------------------------------------------------------------ Icefall Cave
def icefall_cave():
    """Icefall Cave under Four Island: a floor of ice, the pool at the back where the fall comes down through
    the ice, walls of blue ice and icicles hanging from the roof. Map: data/maps/FourIsland_IcefallCave_Entrance."""
    a = BArt(dict(k="2c3c70", r0="34609c", r1="4c84c4", r2="74acdc", r3="a4d0f0", r4="d8f0ff", white="ffffff",
                  w0="3c4ca8", w1="5c78d0", w2="98b0ec", f0="8cb4dc", f1="b4d4f0", f2="d4ecfc"))
    c = B.cam(a, 1.9, 46 - 10, 140)
    pe, pp = B.pads(c)
    LITI = (.15, .70, -.62)

    def void(x, y, z):
        w = 16 + 1.1 * math.sin(z / 2.6) + 1.2 * noise(z / 1.7, y / 2, 5) - max(0, z - 30) * .3
        roof = 8.5 + 1.0 * math.sin(z / 3.1 + 1) + .9 * noise(x / 1.8, z / 1.8, 8)
        return (math.hypot((x - 3) / w, max(0, y) / roof) - 1) * 3.4
    back = lambda x, y, z: (44.0 + 1.2 * math.sin(x * .5) - z) * .8
    pool = lambda x, z: math.hypot((x - 9) / 9.5, (z - 39) / 4.2) + .1 * noise(x, z, 3) < 1
    ground = lambda x, y, z: y + (1.0 if pool(x, z) else 0)

    def top(x, y, z, lit):
        if pool(x, z):
            return None
        if pe.inside(x, z, .05) or pp.inside(x, z, .05):
            return "f1"
        n = fbm(x / 1.6, z / 1.6, 4)
        streak = (x * .35 + z * .9) % 4.5 < .35                   # shine on the ice
        return "f2" if streak or n > .66 else "f1" if n > .3 else "f0"
    R3.render(c, R3.union(lambda x, y, z: -max(void(x, y, z), -ground(x, y, z)) * .5, back), ["r0", "r0", "r1", "r2", "r3", "r4"], (2.3, 2.5, 2.3), 6, LITI, .22, top, .62, .28,
              far=60, near=1.6, floor=-.5, shadows=False, ambient=.10)
    # the fall, frozen at its sides, coming down into the pool at the back
    def fall(s, t, px):
        v = noise(s * 4.2, t * .30, 3)
        if min(s, 4.0 - s) < .3:
            return "r4" if v > .4 else "r3"
        if t < .4 + .4 * noise(s * 3, 1, 4):
            return "white"
        return "white" if v > .66 else "r4" if v > .50 else "w2" if v > .30 else "w1"
    c.quad((7.0, 0, 43.0), (4.0, 0, 0), (0, 8.5, 0), fall, -1.5)
    water(a, c, 46 - 10, ("w0", "w1", "w2"), {"white": "r4", "r4": "w2", "w2": "w2", "r3": "w2"}, .80, 8, wob=.7)
    X0, Y0, _ = c.to((9, 0, 43))
    for k in range(160):                                          # spray at its foot
        an, r = math.pi * _h(k, 1, 9), 16 * _h(k, 2, 9)
        x, y = int(X0 + r * 1.3 * math.cos(an)), int(Y0 - r * .4 * math.sin(an))
        if (x + y) % 2 and 0 <= x < W and 0 <= y < H and c.z[y][x] > 30:
            a.set(x, y, "white" if r < 8 else "r4")
    for k in range(34):                                           # icicles hanging from the roof
        z = 8 + 26 * _h(k, 1, 4)
        x = -14 + 34 * _h(k, 5, 4)
        y1 = 1.9 + .30 * z
        ln = .6 + 2.2 * _h(k, 3, 4) ** 1.6
        for q in range(10):
            t = q / 10; w = .12 * (1 - t) * (.6 + ln / 3)
            c.tube((x, y1 - ln * t, z), (x, y1 - ln * (t + .1), z), w, w, ["r2", "r3", "white"])
    B.draw_pads(a, c, ("r1", "f0", "f1", "f2", "white"))
    B.pad_rims(a, "r1", "r0")
    a.floor_names = {"f0", "f1", "f2"}
    a.no_night = True
    return a


PLACES = [("sa_one_island", "One Island", one_island), ("sa_kindle_road", "Kindle Road", kindle_road),
          ("sa_treasure_beach", "Treasure Beach", treasure_beach), ("sa_mt_ember_exterior", "Mt. Ember (outside)", mt_ember_exterior),
          ("sa_mt_ember", "Mt. Ember (inside)", mt_ember), ("sa_two_island", "Two Island", two_island),
          ("sa_cape_brink", "Cape Brink", cape_brink), ("sa_three_island", "Three Island", three_island),
          ("sa_three_isle_port", "Three Isle Port", three_isle_port), ("sa_dunsparce_tunnel", "Dunsparce Tunnel", dunsparce_tunnel),
          ("sa_bond_bridge", "Bond Bridge", bond_bridge), ("sa_berry_forest", "Berry Forest", berry_forest),
          ("sa_four_island", "Four Island", four_island), ("sa_icefall_cave", "Icefall Cave", icefall_cave)]

WHERE = dict(sa_one_island=["MAPSEC_ONE_ISLAND"], sa_kindle_road=["MAPSEC_KINDLE_ROAD"], sa_treasure_beach=["MAPSEC_TREASURE_BEACH"],
             sa_mt_ember_exterior=["MAP_MT_EMBER_EXTERIOR", "MAP_MT_EMBER_SUMMIT"], sa_mt_ember=["MAPSEC_MT_EMBER"],
             sa_two_island=["MAPSEC_TWO_ISLAND"], sa_cape_brink=["MAPSEC_CAPE_BRINK"], sa_three_island=["MAPSEC_THREE_ISLAND"],
             sa_three_isle_port=["MAPSEC_THREE_ISLE_PORT"], sa_dunsparce_tunnel=["MAP_THREE_ISLAND_DUNSPARCE_TUNNEL"],
             sa_bond_bridge=["MAPSEC_BOND_BRIDGE"], sa_berry_forest=["MAPSEC_BERRY_FOREST"], sa_four_island=["MAPSEC_FOUR_ISLAND"],
             sa_icefall_cave=["MAPSEC_ICEFALL_CAVE"])
SAT = dict(sa_mt_ember=.30, sa_dunsparce_tunnel=.28, sa_icefall_cave=.34)
