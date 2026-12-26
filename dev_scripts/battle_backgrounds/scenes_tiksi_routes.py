"""Tiksi's routes, Rimba Wood and Drake Base Camp: one battle background each, drawn from its finished map
(data/maps/<Map>) and its approved map preview (dev_scripts/map_previews/scenes_tiksi.py, mockups/new/).

Tiksi is dry and brutal, harsher the further north; only Route 409 is frozen. Route 403 (scenes_v1) is the
approved example. As there: the pads sit on open floor, walls and water start well behind the enemy's pad,
the landmark goes up and to the right round the enemy, and the enemy healthbox's corner stays quiet.

The camera's floor is in front of everything up to about Z5 = height * 150 / (43 - hz) deep in the enemy pad's
columns (5 px above the pad's top edge), so every wall, tree and pool behind the pads starts past that.
"""
import math

import bbkit as B
from bbkit import BArt, H, W, _h, noise, sx
import rock3d as R3
from persp import blades
from world import crate, fbm, poly3, puff, slab, sun, tree, water
from scenes_v2 import cumulus, mountain, ridged
from scenes_tiksi import grass_top, mesa, rocks, thorn_row
from scenes_v1 import falls, far_range

GOLD = dict(g0="94844a", g1="ccb454", g2="ecdc8c")               # Tiksi's straw and gold leaves
RUST = dict(r0="986a60", r1="b88474", r2="d8a890", r3="f4d8bc")  # its red-brown rock
RK, GR, TR = ["r0", "r0", "r1", "r1", "r2", "r3"], ["g0", "g1", "g2"], ["r0", "r0", "r1"]


def z5(c, hz):
    """How deep the floor must run, in the enemy pad's columns, before anything may stand on it."""
    return c.pos[1] * c.f / (43 - hz)


def off_pads(pe, pp, x, z, g=.3):
    return not (pe.inside(x, z, g) or pp.inside(x, z, g))


def straw(track=None, shore=None, seed=8, tw=.95):
    """Dry grass, two tones (the third only as small tufts), with a sandy track. Calmer than the previews' meadow
    so the Pokemon read in front of it. track(z) -> centre x; shore(x, z) -> True where there is no ground."""
    def p(x, z, px):
        if shore and shore(x, z):
            return None
        if shore and shore(x - .25 - px * 2, z - .2):
            return "r1"
        if track:
            e = abs(x - track(z)) + .35 * (noise(z * 1.4, 2, 3) - .5)
            if e < tw:
                return "s0" if noise(x * 1.6, z * 1.1, 9) > .70 or e > tw - px * 1.5 else "s1"
        n = fbm(x / 2.6, z / 2.6, seed)
        if n > .64:
            return "g1"
        return "g1" if noise(x * 2.2, z * 2.2, seed + 3) > .80 else "g2"
    return p


def tufts(a, c, spots, ramp, pe, pp, lean=.25, n=12):
    """Dry bushes from the map, as in Route 403: (x, z, seed), kept off the pads."""
    for x, z, s in spots:
        if not off_pads(pe, pp, x, z):
            continue
        X, Y, Z = c.to((x, 0, z))
        blades(a, X - 6, X + 7, Y - 1, 8 + 30 / Z, lambda q, X=X: (q - X) / 6 + lean, ramp, s, n, 1.3)


# ------------------------------------------------------------------ Route 401
def kr_route401():
    """The gold coast south of Furong: the beach below the shelves, the river falling off them in two steps into
    the lagoon, smugglers' crates at the cliff foot and the old ship riding at anchor. Map: data/maps/Route401."""
    a = BArt(dict(GOLD, **RUST, s0="dcbc80", s1="f4e4b0", w0="5c8cd0", w1="90c0f0", white="ffffff",
                  sky="a0d0f8", haze="e0f2fc", wd="b07c54"))
    hz = 32
    a.bands([(0, "sky"), (18, "haze")])
    cumulus(a, sx(56), 30, 46, 12, ["haze", "white", "white"], 5)
    cumulus(a, sx(176), 12, 22, 6, ["haze", "white", "white"], 9)
    c = B.cam(a, 2.2, hz)
    pe, pp = B.pads(c)
    Z = z5(c, hz)
    shore = lambda z: -9.5 + .24 * z + .8 * math.sin(z / 3.2)       # the sea comes in on the left
    line = lambda x: Z + 6.5 + 1.1 * math.sin(x / 1.6) + .8 * (noise(x, 1, 3) - .5) + max(0, 12 - x) ** 1.3 * .9
    line2 = lambda x: line(x) + 6 + 1.0 * math.sin(x / 2.3 + 2)
    lag = lambda x, z: z > line(x) - 3.2 - .5 * math.sin(x * .9)    # the lagoon at the cliff foot

    def land(x, z, px):
        e = x - shore(z)
        if e < 0 or lag(x, z):
            return None
        if e < .35 or lag(x, z + .5):
            return "white" if noise(z * 1.5, x, 4) > .4 else "s0"
        n = fbm(x / 2.6, z / 2.6, 7)
        return "s0" if n > .72 else "s1"
    c.ground(0, land, 90)
    top1, top2 = (lambda x, z: 3.2 + .4 * math.sin(x / 1.7)), (lambda x, z: 6.4 + .5 * math.sin(x / 2.2) + .06 * x)
    R3.render(c, R3.union(lambda X, Y, Zz: max(R3.wall(line, top1)(X, Y, Zz), (10.5 - X) * .6),
                          lambda X, Y, Zz: max(R3.wall(line2, top2)(X, Y, Zz), (13 - X) * .6)),
              RK, (2.8, 2.2, 2.8), 6, (-.6, .62, -.5), .35, grass_top, .6, .3, far=80, near=Z, rows=(0, 60), ambient=.05)
    fx = 22.5
    falls(c, fx, line2(fx) - .9, 2.4, top1(fx, 0), top2(fx, 0) + .1, 4)
    falls(c, fx - .3, line(fx) - 1.0, 2.8, 0, top1(fx, 0) + .1, 7)
    for x, h, s in ((13, 2.6, 2), (16, 2.9, 3), (19, 2.7, 4), (27, 3.0, 6)):
        tree(c, x, line(x) + 1.2, h, GR, TR, s, top1(x, 0), "tall")
    for x, h, s in ((15, 3.0, 5), (17.5, 2.8, 7), (29, 3.2, 8)):
        tree(c, x, line2(x) + 1.2, h, GR, TR, s, top2(x, 0), "tall")
    S = lambda x, y: (8.4 + x, y, 66 - x * .4)                       # the smugglers' old ship, riding at anchor
    poly3(c, [S(-3.2, 0), S(2.6, 0), S(3.8, 1.8), S(-3.6, 1.5)], lambda s, t, px: "r0" if t < .35 else "white" if t > 1.3 else "wd")
    c.box(S(-2.4, 0)[0], 1.4, S(-2.4, 0)[2] + .2, S(-.4, 0)[0], 3.0, S(-2.4, 0)[2] + 1.6, lambda s, t, px: "w0" if .8 < t < 1.2 and s % .7 > .25 else "white", None, lambda s, t, px: "haze")
    c.tube(S(.6, 1.5), S(.6, 5.6), .09, .06, ["r0", "r0", "wd"])
    c.path([S(.6, 5.4), S(3.6, 1.8)], "r0"); c.path([S(.6, 5.4), S(-3.4, 1.5)], "r0")
    ref = {"r0": "w0", "r1": "w0", "r2": "w0", "r3": "w1", "white": "w1", "wd": "w0", "g1": "w0", "g2": "w1"}
    water(a, c, hz, ("w0", "w1", "white"), ref, .76, 8)
    B.draw_pads(a, c, ("s0", "s0", "s1", "s1", "white"))
    B.pad_rims(a, "s0", "r1")
    rocks(c, [(-6.2, 9.5, .5), (14.5, 12, .6), (-7.8, 15, .45)], seed=4)
    for x, z, s, y, t in ((16.0, Z + 2.6, 1.0, 0, .1), (17.4, Z + 2.9, .9, 0, -.1), (16.6, Z + 2.8, .85, 1.0, .2)):
        crate(c, x, z, s, y, "wd", "s1", "r0", t)
    tufts(a, c, [(12.5, 8, 3), (-3.6, 6, 5)], GR, pe, pp)
    a.night.update(sky="1c2c58", haze="2c4474", white="b4c4e4", w0="102448", w1="1c3864")
    return a


# ------------------------------------------------------------------ Route 402
def kr_route402():
    """Hard sun on Route 402: the dry meadow at the foot of the terraces, the river falling down them, and the
    four standing stones on the bare red plateau above. Map: data/maps/Route402."""
    a = BArt(dict(GOLD, **RUST, s0="dcbc80", s1="fff0c8", w0="5c8cd0", w1="90c0f0", white="ffffff",
                  sky="fce0a0", haze="fff0c8", m0="bc9cac", st="909cb8"))
    hz = 32
    a.bands([(0, "sky"), (16, "haze")])
    sun(a, sx(222), 10, 8, "white", "haze", "haze")
    far_range(a, hz - 4, ["m0", "m0", "r2", "r3"], [(-6, 16, 4.6, 2.6, 5, 7), (9, 18, 5, 3.4, 5, 9)])
    c = B.cam(a, 2.2, hz)
    pe, pp = B.pads(c)
    Z = z5(c, hz)
    way = lambda z: -3.6 + 1.6 * math.sin(z / 4.2 + .5)
    l1 = lambda x: Z + 5 + 1.2 * math.sin(x / 1.8) - max(0, x - 15) * .3
    l2 = lambda x: l1(x) + 7 + 1.4 * math.sin(x / 2.1 + 1.4)
    t1, t2 = (lambda x, z: 3.0 + .4 * math.sin(x / 1.6)), (lambda x, z: 6.6 + .5 * math.sin(x / 2.4 + 1) + abs(x) * .03)
    fx = 23.5
    pool = lambda x, z: z > l1(x) - 2.6 and abs(x - fx) < 3.4 + .4 * math.sin(z)
    c.ground(0, straw(way, pool), 70)
    bare = lambda x, y, z, lit: grass_top(x, y, z, lit) if y < 4.6 else ("r3" if noise(x, z, 4) > .4 else "r2") if lit else "r1"
    R3.render(c, R3.union(R3.wall(l1, t1), R3.wall(l2, t2)), RK, (2.7, 2.0, 2.7), 9, (-.55, .66, -.5), .34, bare, .6, .28,
              far=70, near=Z, rows=(0, 60), ambient=.13)
    for k in range(6):                                            # worn steps where the track climbs
        x = way(l1(-3.6)) - .9
        c.box(x, 0, l1(x) - 1.6 + k * .26, x + 1.9, .5 * (k + 1), l1(x) + 2,
              lambda s, t, px, k=k: "s1" if t > .5 * (k + 1) - .16 else "s0" if t > .5 * k else None, None, None, lambda s, t, px: "s1")
    falls(c, fx + .2, l2(fx) - .9, 2.2, t1(fx, 0), t2(fx, 0) + .1, 3)
    falls(c, fx, l1(fx) - 1.0, 2.8, 0, t1(fx, 0) + .1, 8)
    for x, h in ((6.5, 2.7), (9.5, 3.0), (13.0, 2.6), (15.8, 2.9)):  # the standing stones on the plateau
        z = l2(x) + 1.8 + 1.0 * (x > 11)
        slab(c, x, z, .95, .6, h, t2(x, z) - .1, ("m0", "st", "white"), 0, lambda s, t: .25 < s < .75 and abs((t * 4) % 1 - .5) < .14, .10, int(x * 5) + 40)
    for x, h, s, y, d in ((-7, 2.8, 2, 3.0, 1), (-1.5, 2.6, 7, 3.0, 1), (17, 3.0, 3, 3.0, 1), (-11, 3.2, 5, 0, -1), (30, 3.2, 6, 0, -2)):
        tree(c, x, l1(x) + 1.0 if d > 0 else l1(x) + d, h, GR, TR, s, y, "tall")
    water(a, c, hz, ("w0", "w1", "white"), {"r0": "w0", "r1": "w0", "r2": "w0", "white": "w1", "g1": "w1"}, .76, 7)
    B.draw_pads(a, c, ("g0", "g1", "g2", "s1", "white"))
    B.pad_rims(a, "g0", "r1")
    rocks(c, [(-6.4, 9.0, .55), (13, 11, .6)], seed=8)
    blades(a, sx(-12), sx(36), 112, 14, .3, GR, 4, 22)
    blades(a, sx(214), sx(256), 112, 12, -.25, GR, 6, 18)
    a.night.update(sky="20284c", haze="384068", white="c8d0e8", w0="102448", w1="1c3864")
    return a


# ------------------------------------------------------------------ Route 404
def kr_route404():
    """The high plateau above Base Camp: cracked earth between low ledges, flat-topped stacks under a huge sky,
    thorn trees. Map: data/maps/Route404."""
    a = BArt(dict(GOLD, **RUST, s0="d8b47c", s1="f0d8a0", s2="b89068", sky="78b0ec", sk2="a8d4f8", haze="e0f2fc",
                  white="ffffff", m0="b8a8c8"))
    hz = 33
    a.bands([(0, "sky"), (12, "sk2"), (26, "haze")])
    for x, y, w in ((sx(150), 7, 60), (sx(214), 18, 44), (sx(60), 6, 50)):     # high, thin cloud
        for k in range(w):
            h = 2.2 * math.sin(math.pi * k / w) * noise(k / 6, x, 3)
            for q in range(int(h) + 1):
                a.set(x - w // 2 + k, y - q - k // 16, "white" if q else "haze")
    c = B.cam(a, 2.2, hz)
    pe, pp = B.pads(c)
    Z = z5(c, hz)
    far_range(a, hz, ["m0", "m0", "m0", "r2"], [(-9, 17, 4, 1.4, 7, 3), (3, 19, 5, 1.2, 7, 6), (11, 18, 4, 1.7, 6, 8)])

    def earth(x, z, px):
        e, b = R3.cells(x, 0, z, (1.5, 9, 1.6), 5)
        w = .05 + px * .5
        patch = noise(x / 4.0, z / 4.0, 6) + .25 * noise(x, z, 2) > .68
        if e < w and z < 34 and patch:
            return "s0"                                           # the cracks
        n = R3.h3(b[3], b[4], b[5], 8)
        if patch:
            return "s0" if n > .80 else "s1"
        return "s0" if noise(x / 2.4, z / 2.4, 4) > .70 else "s1"
    c.ground(0, earth, 140)
    sand = lambda x, y, z, lit: ("s1" if noise(x, z, 4) > .3 else "s0") if lit else "s2"
    ledge = lambda x: Z + 4 + 1.3 * math.sin(x / 1.5) + .8 * noise(x, 2, 3) - max(0, x + 4) * .0
    R3.render(c, R3.union(lambda X, Y, Zz: max(R3.wall(ledge, lambda x, z: 1.5 + .3 * math.sin(x))(X, Y, Zz), (X - 2) * .6),
                          mesa(-9, Z + 22, 4.4, 3.4, 7.8, 2), mesa(16, Z + 30, 6, 4.4, 10.5, 5), mesa(7.5, Z + 13, 1.6, 1.4, 4.6, 4),
                          mesa(30, Z + 22, 4, 3.2, 6.5, 7)),
              RK, (3.0, 1.5, 3.0), 12, (-.66, .56, -.5), .3, sand, .62, .3, far=100, near=Z, rows=(0, 50), ambient=.13)
    B.draw_pads(a, c, ("s2", "s0", "s1", "s1", "white"))
    B.pad_rims(a, "s2", "r1")
    for x, z, h, s in ((-10, 13, 4.2, 3), (19, Z + 1, 3.6, 6)):
        if off_pads(pe, pp, x, z):
            tree(c, x, z, h, GR, TR, s, 0, "thorn")
    rocks(c, [(-6.2, 8.2, .55), (-5.2, 8.7, .34), (12.4, 10.4, .5)], seed=5)
    tufts(a, c, [(-2.8, 7.6, 1), (10.6, 7.8, 3), (-9, 19, 4), (2.2, Z - 2, 5)], GR, pe, pp, 0)
    a.night.update(sky="182c58", sk2="243c6c", haze="3c5080", white="c0cce4")
    return a


# ------------------------------------------------------------------ Route 405
def kr_route405():
    """Dry ranch land late in the day: the track past broken fences and the old well, Rimba Wood standing dark
    along the left, the bluff behind. Map: data/maps/Route405."""
    a = BArt(dict(GOLD, **RUST, s0="dcbc80", s1="f4e4b0", sky="a8c8f0", sk2="f8e0cc", haze="fff0d0", white="fffcf0",
                  st0="9088a0", st1="bcb8c8"))
    hz = 33
    a.bands([(0, "sky"), (12, "sk2"), (24, "haze")])
    cumulus(a, sx(196), 24, 40, 11, ["sk2", "haze", "white"], 5)
    cumulus(a, sx(70), 16, 30, 8, ["sk2", "haze", "white"], 8)
    c = B.cam(a, 2.0, hz)
    pe, pp = B.pads(c)
    Z = z5(c, hz)
    way = lambda z: 3.0 + 2.6 * math.sin(z / 6.5 + .4) - .05 * z
    c.ground(0, straw(way), 120)
    bluff = lambda x: Z + 22 + 2.6 * math.sin(x / 3) - max(0, x - 14) * .4
    R3.render(c, R3.wall(bluff, lambda x, z: 4.4 + 1.0 * math.sin(x / 4) + .08 * x), RK, (3.6, 2.4, 3.6), 5, (-.6, .6, -.5), .4, grass_top, .6, .3,
              far=90, near=Z + 10, rows=(0, 50), ambient=.05)
    for k in range(30):                                           # Rimba Wood along the left, standing close
        z = Z + 30 - k * 1.15
        x = -9 - .55 * (Z + 30 - z) * .5 - 1.4 * _h(k, 1, 3) - (k % 3) * 1.2
        tree(c, x, z, 4.6 + 1.6 * _h(k, 2, 3), GR, TR, k, 0, "tall")
    for x, z, h, s in ((24, Z + 8, 4.2, 2), (28, Z + 5, 4.0, 3), (15, Z + 16, 3.8, 4)):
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
    fence((-1, Z + 2), (11, Z + 4), 9, 3)
    fence((14, Z + 4.5), (24, Z + 3), 7, 5)
    wx, wz, k = 21.0, Z + 3.0, 1.3                                # the old well, with its winch, roof and trough
    c.cyl(wx, wz, 1.0 * k, 0, 1.05 * k, lambda s, y, px: "st0" if y % (.36 * k) < .07 * k or (s * 2.2 + int(y / .36 / k) % 2 * .5) % 1 < .08 or s > .55 else "white" if y > .98 * k else "st1", "st0")
    for s_ in (-.9, .9):
        c.tube((wx + s_ * k, .9 * k, wz), (wx + s_ * k, 2.6 * k, wz), .08 * k, .07 * k, wood)
    c.tube((wx - 1.1 * k, 2.1 * k, wz), (wx + 1.1 * k, 2.1 * k, wz), .09 * k, .09 * k, wood)
    c.path([(wx, 2.1 * k, wz - .1), (wx, 1.25 * k, wz - .1)], "r0")
    poly3(c, [(wx - 1.4 * k, 2.45 * k, wz - .8 * k), (wx + 1.4 * k, 2.45 * k, wz - .8 * k), (wx + 1.4 * k, 3.2 * k, wz), (wx - 1.4 * k, 3.2 * k, wz)],
          lambda s, t, px: "r1" if s % .5 < .09 else "r2")
    c.box(wx - 3.6, 0, wz - .4, wx - 1.8, .6, wz + .3, lambda s, t, px: "r0" if t < .1 or s % .6 < .07 else "r1", None, lambda s, t, px: "r2",
          lambda s, t, px: "sky" if .12 < s < 1.68 and .12 < t < .58 else "s0")
    B.draw_pads(a, c, ("g0", "g1", "g2", "s1", "white"))
    B.pad_rims(a, "g0", "r0")
    fence((-12, 6.5), (-5, 9), 5, 8)
    rocks(c, [(-4.8, 12.2, .5), (-5.6, 12.8, .32), (14, 9.6, .55)], seed=6)
    blades(a, sx(-12), sx(40), 112, 16, .35, GR, 4, 26)
    blades(a, sx(210), sx(256), 112, 12, -.3, GR, 6, 18)
    a.night.update(sky="1c2448", sk2="2c3458", haze="3c4468", white="b8c0dc")
    return a


# ------------------------------------------------------------------ Route 406
def kr_route406():
    """The high road: a sand shelf along the broken ridge, old paving and the stumps of sandstone pillars on it,
    the cliff rising on the left and the drop on the right into a sea of dust under a low sun. Map: data/maps/Route406."""
    a = BArt(dict(RUST, g0="94844a", g1="ccb454", s0="d8b47c", s1="f0d8a0", sky="f0c890", sk2="f8dcac", haze="fcecc8",
                  white="fffcec", m0="c8987c", m1="dcb490", d0="e8c898", p0="b49470", p1="ccb08c"))
    hz = 33
    a.bands([(0, "sky"), (12, "sk2"), (26, "haze")])
    sun(a, sx(214), 18, 8, "white", "haze")
    c = B.cam(a, 2.2, hz)
    pe, pp = B.pads(c)
    Z = z5(c, hz)
    edge = lambda z: 11.5 + .42 * z + .5 * (noise(z * .9, 1, 4) - .5) + .35 * math.sin(z * 1.3)  # the shelf's lip, right
    inner = lambda z: -11 - .05 * z - .6 * noise(z / 1.3, 2, 6) + 2.4 * math.exp(-((z - Z - 8) / 5) ** 2)
    cliff = lambda x, y, z: max((x - inner(z) + y * .26 - .4 * math.sin(y * .9 + z * .4)) * .6, (y - 9.0 - 1.6 * math.sin(z / 4)) * .7, (-.5 - z) * .6)

    def floor(x, z, px):
        if x > edge(z):
            return None
        if x > edge(z) - .4 - px:
            return "r2"
        e, b = R3.cells(x, 0, z, (1.3, 9, 1.1), 3)                # the old paving, worn into the sand
        pav = math.hypot((x + 5.5) / 4.2, (z - 19) / 7) + .35 * (noise(x / 2, z / 2, 5) - .5) < 1
        if pav:
            if e < .06 + px * .5:
                return "p1"
            return "s0" if R3.h3(b[3], b[4], b[5], 4) > .5 else "s1"
        n = fbm(x / 2.2, z / 2.2, 6)
        return "s0" if n > .64 else "s1"
    c.ground(0, floor, 90)
    top = lambda x, y, z, lit: ("s1" if noise(x * 1.2, z * .8, 4) > .34 else "s0") if lit else "r2"
    R3.render(c, cliff, RK, (1.9, 1.35, 1.9), 14, (.50, .62, -.50), .20, top, .64, .30, far=70, near=2.0, ambient=.10)
    for x, z, h, w in ((34, 52, 3.4, 4.2), (52, 70, 6.4, 6.5), (24, 40, -1.0, 2.6), (70, 88, 3, 6)):  # stacks out of the dust
        R3.render(c, lambda X, Y, Zz, x=x, z=z, h=h, w=w: mesa(x, z, w, w * .8, h + 9, int(x))(X, Y + 9, Zz),
                  ["m0", "m0", "m0", "m1", "d0", "haze"], (4, 2.4, 4), 5, (.5, .62, -.5), .3, lambda *_: "haze", .6, .2, far=120, near=20, floor=-9, shadows=False)
    for y in range(hz - 2, H):                                    # the sea of dust, below the shelf
        for x in range(W):
            if c.z[y][x] > 1e8:
                k = y - hz + 2
                n = noise(x / (9 + k * .5), y / (1.6 + k * .06), 5) * .6 + noise(x / (22 + k * .7), y / 4, 9) * .4
                a.set(x, y, "white" if n > .68 else "haze" if n > .48 else "sk2" if n > .32 else "d0")
    for x, z, h, sd in ((11.5, Z + 1.5, 4.4, 1), (15.0, Z + 3.0, 2.4, 2), (8.6, Z + 4, 1.4, 3)):   # pillar stumps
        c.cyl(x, z, 1.0, 0, lambda s, h=h, sd=sd: h - .6 * (round(noise(s * 2.2, 1, sd) * 4) / 4) - .3 * s,
              lambda s, y, px: "p0" if y % .55 < max(.07, px * .9) or s > .55 else "s1" if s < -.3 else
              "p0" if (math.asin(max(-1, min(1, s))) * 1.6 + int(y / .55) % 2 * .5) % 1 < px * 1.4 else "p1")
    c.tube((14.0, .5, Z + 1.0), (17.2, .5, Z + 1.8), .5, .5, ["p0", "p1", "s1"])         # a fallen drum
    B.draw_pads(a, c, ("p0", "s0", "s1", "s1", "white"))
    B.pad_rims(a, "p0", "r1")
    rocks(c, [(-6.6, 9.5, .55), (12.2, 11.5, .45)], seed=7)
    tufts(a, c, [(-3.8, 6.6, 1), (11.5, 8.5, 3), (-7.5, 17, 4)], ["g0", "g0", "g1"], pe, pp, .2)
    keep = {q for m in a.pads.values() for q in m}
    for k in range(34):                                           # blown dust
        x, y = int(W * _h(k, 1, 9)), int(8 + 90 * _h(k, 2, 9))
        if (x, y) not in keep:
            a.rect(x, y, 2 + int(4 * _h(k, 3, 9)), 1, "white" if k % 2 else "d0")
    a.night.update(sky="20284c", sk2="2c3458", haze="3c4468", white="c8d0e8", d0="34405c")
    return a


# ------------------------------------------------------------------ Route 407
def kr_route407():
    """The low river south of Tanglyn: dry grass between broken banks, the river falling off the terrace and
    winding away under the one plank bridge. Map: data/maps/Route407."""
    a = BArt(dict(GOLD, **RUST, s0="dcbc80", s1="f4e4b0", w0="5c8cd0", w1="90c0f0", white="ffffff",
                  sky="a0d0f8", haze="e0f2fc", wd="b07c54"))
    hz = 32
    a.bands([(0, "sky"), (18, "haze")])
    cumulus(a, sx(200), 26, 40, 11, ["haze", "white", "white"], 3)
    cumulus(a, sx(40), 30, 30, 9, ["haze", "white", "white"], 11)
    c = B.cam(a, 2.2, hz)
    pe, pp = B.pads(c)
    Z = z5(c, hz)
    back = lambda x: Z + 7 + 1.2 * math.sin(x / 1.7) + .6 * noise(x, 1, 2)
    back2 = lambda x: back(x) + 7 + 1.4 * math.sin(x / 2.3 + 1)
    h1, h2 = (lambda x, z: 3.4 + .4 * math.sin(x / 1.9)), (lambda x, z: 6.8 + .5 * math.sin(x / 2.6) + .03 * abs(x))
    fx = 22.0
    # the river: from the falls' pool along the terrace foot, then forward down the left and off the picture
    pts = [(fx, back(fx) - 1.4), (8, back(8) - 2.0), (-2, Z + 1), (-5.5, Z - 7), (-8.5, 9), (-12, 3)]

    def mid(z):
        for (x0, z0), (x1, z1) in zip(pts[1:], pts[2:]):
            if z1 <= z <= z0:
                t = (z0 - z) / (z0 - z1)
                return x0 + (x1 - x0) * t
        return None

    def river(x, z):
        if z > back(x) - 3.6 and x > -2 + .2 * (back(x) - z):
            return True                                           # the long pool along the terrace foot
        m = mid(z)
        return m is not None and abs(x - m) < 1.3 + .25 * noise(z * 1.4, 1, 4) + max(0, 14 - z) * .06

    def land(x, z, px):
        if river(x, z):
            return None
        if river(x - .3 - px, z) or river(x + .3 + px, z) or river(x, z - .5):
            return "r1"
        return straw()(x, z, px)
    c.ground(0, land, 70)
    R3.render(c, R3.union(R3.wall(back, h1), R3.wall(back2, h2)), RK, (2.5, 1.7, 2.5), 8, (-.6, .62, -.5), .28, grass_top, .62, .3,
              far=70, near=Z, rows=(0, 60), ambient=.05)
    falls(c, fx, back2(fx) - .9, 2.2, h1(fx, 0), h2(fx, 0) + .1, 9)
    falls(c, fx - .2, back(fx) - .9, 2.6, 0, h1(fx, 0) + .1, 4)
    zb = 17.0                                                     # planks on two poles, sagging a little
    m = mid(zb)
    xa, xb = m - 2.2, m + 2.2
    n = 13
    for k in range(n):
        t = k / n
        y = .62 - .18 * math.sin(math.pi * t)
        c.quad((xa + (xb - xa) * t, y, zb), ((xb - xa) / n * .86, 0, 0), (0, 0, 1.3), lambda s, u, px, k=k: "s0" if k % 3 == 0 else "wd", -.3)
        c.quad((xa + (xb - xa) * t, y - .16, zb), ((xb - xa) / n, 0, 0), (0, .16, 0), lambda s, u, px: "r0", -.3)
    c.quad((xa, .08, zb - .02), (xb - xa, 0, 0), (0, .5, 0), lambda s, u, px: None if u < .5 - .18 * math.sin(math.pi * s / (xb - xa)) - .16 else
           "r0" if (s / .34) % 1 < .2 or u > .48 - .18 * math.sin(math.pi * s / (xb - xa)) else "wd", -.35)
    for x in (xa, xb):
        for z in (zb, zb + 1.3):
            c.tube((x, 0, z - .2), (x, 1.5, z - .2), .08, .07, ["r0", "r0", "wd"])
    for z in (zb, zb + 1.3):
        c.path([(xa + (xb - xa) * k / 12, 1.45 - .2 * math.sin(math.pi * k / 12), z - .2) for k in range(13)], "wd")
    for x, h, s in ((-6, 2.8, 1), (1.5, 3.0, 2), (9.5, 2.8, 3), (14, 3.0, 5), (27, 3.0, 6)):
        tree(c, x, back(x) + 1.1, h, GR, TR, s, h1(x, 0), "tall")
    for x, h, s in ((-3, 3.0, 7), (5, 2.8, 8), (12, 3.2, 9), (18, 2.9, 10)):
        tree(c, x, back2(x) + 1.1, h, GR, TR, s, h2(x, 0), "tall")
    tree(c, -14, 13, 3.4, GR, TR, 12, 0, "tall")
    water(a, c, hz, ("w0", "w1", "white"), {"r0": "w0", "r1": "w0", "r2": "w0", "r3": "w1", "white": "w1", "g1": "w0", "g2": "w1", "wd": "w0"}, .72, 6)
    B.draw_pads(a, c, ("g0", "g1", "g2", "s1", "white"))
    B.pad_rims(a, "g0", "r0")
    rocks(c, [(13.5, 11, .55), (-9.6, 15, .45), (-5.4, 23, .4)], seed=8)
    blades(a, sx(-12), sx(30), 112, 14, .3, GR, 4, 20)
    blades(a, sx(212), sx(256), 112, 12, -.3, GR, 6, 18)
    a.night.update(sky="1c2c58", haze="2c4474", white="b4c4e4", w0="102448", w1="1c3864")
    return a


# ------------------------------------------------------------------ Route 408
def kr_route408():
    """The sunburnt shore below Tanglyn: the beach between headlands, driftwood, sea rocks off the point, and the
    last house with its blue-tiled roof up on the headland. Map: data/maps/Route408."""
    a = BArt(dict(GOLD, **RUST, s0="dcbc80", s1="f8ecc0", w0="4c98c8", w1="84c8e4", white="ffffff", sky="90c4f0",
                  haze="dcf2f8", b0="5c78b8", b1="90c4f0"))
    hz = 32
    a.bands([(0, "sky"), (18, "haze")])
    cumulus(a, sx(150), 28, 36, 9, ["b1", "haze", "white"], 5)
    for x in range(W):                                            # far along the coast, white cliffs under their own haze
        h = 5 * max(0, 1 - abs(x - sx(140)) / 26) ** .5 + 1.2 * noise(x / 4, 1, 3) * (abs(x - sx(140)) < 26)
        for k in range(int(h)):
            a.set(x, hz - 1 - k, "white" if k > h * .35 else "b1")
    c = B.cam(a, 2.2, hz)
    pe, pp = B.pads(c)
    Z = z5(c, hz)
    shore = lambda z: -9.0 + .25 * z + 1.2 * math.sin(z / 3.6 + 1)

    def land(x, z, px):
        e = x - shore(z)
        if e < -.5:
            return None
        if e < 0:
            return "white" if noise(z * 1.6, x * 2, 4) > .3 else "w1"
        if e < .55:
            return "s0"
        return "s0" if noise(x * 1.1, z * .9, 7) > .76 else "s1"
    c.ground(0, land, 90)

    def head(x0, z0, h, w):
        """A headland that runs out towards the sea and stops in a broken nose."""
        zf = lambda x: z0 + 1.1 * math.sin(x / 1.4 + z0) + max(0, x0 - x) ** 2 * 1.3 - max(0, x - x0 - 5) * .35
        return lambda x, y, z: max(R3.wall(zf, lambda x, z: h + .5 * math.sin(x / 1.6 + z0) + .10 * (x - x0))(x, y, z), (z - z0 - w) * .7)
    R3.render(c, R3.union(head(9.0, Z + 4, 4.4, 6), head(5.0, Z + 14, 5.8, 8), R3.ball(7.2, 0, Z + 4.2, 1.0, 1.2, 1)),
              RK, (2.6, 1.8, 2.6), 10, (-.6, .62, -.5), .32, grass_top, .6, .32, far=80, near=Z, rows=(0, 60), ambient=.06)
    k = 1.7                                                       # the last house on its headland, white with a blue-tiled roof
    hx, hzz = 13.6, Z + 5.2
    y = 4.4 + .5 * math.sin(hx / 1.6 + Z + 4) + .10 * (hx - 9.0) - .15
    win = lambda s, t: (.5 * k < s < 1.0 * k and t < 1.35 * k) or (1.6 * k < s < 2.2 * k and .8 * k < t < 1.3 * k)
    c.box(hx, y - .3, hzz, hx + 2.6 * k, y + 1.5 * k, hzz + 1.9 * k, lambda s, t, px: "b0" if win(s, t) else "haze" if t > 1.6 * k else "white",
          lambda s, t, px: "haze", None)
    poly3(c, [(hx - .25 * k, y + 1.4 * k, hzz - .25 * k), (hx + 2.85 * k, y + 1.4 * k, hzz - .25 * k), (hx + 2.85 * k, y + 2.5 * k, hzz + .9 * k),
              (hx - .25 * k, y + 2.5 * k, hzz + .9 * k)], lambda s, t, px: "b1" if s % (.36 * k) < .16 * k else "b0", -.1)
    poly3(c, [(hx - .25 * k, y + 1.4 * k, hzz - .25 * k), (hx - .25 * k, y + 2.5 * k, hzz + .9 * k), (hx - .25 * k, y + 1.4 * k, hzz + 2.1 * k)],
          lambda s, t, px: "white", -.05)
    tree(c, hx + 6.5, hzz + 2, 2.8, GR, TR, 3, y - .2, "tall"); tree(c, hx - 2.2, hzz + 2.5, 2.6, GR, TR, 5, y - .3, "tall")
    S = lambda x, z: R3.ball(x, 0, z, 1.0, 1.3, .9)
    R3.render(c, R3.union(S(-9, Z + 26), S(-22, Z + 40), R3.ball(-4, 0, Z + 46, 1.4, 1.6, 1.2)), RK, (2.6, 1.8, 2.6), 3, (-.6, .62, -.5), .2,
              far=120, near=Z, rows=(0, 50), small=0, ambient=.06, shadows=False)
    water(a, c, hz, ("w0", "w1", "white"), {"r0": "w0", "r1": "w0", "r2": "w0", "white": "w1", "g1": "w0"}, .74, 8)
    B.draw_pads(a, c, ("s0", "s0", "s1", "s1", "white"))
    B.pad_rims(a, "s0", "r1")
    drift = ["r1", "r2", "r3", "s1"]                              # driftwood
    c.tube((13.4, .18, 9.6), (16.4, .26, 10.6), .20, .12, drift); c.tube((15.2, .22, 10.2), (15.9, .95, 10.4), .09, .04, drift)
    c.tube((-6.6, .14, 7.0), (-5.0, .18, 7.4), .12, .07, drift)
    rocks(c, [(-4.6, 6.4, .42), (12.6, 13, .6)], seed=4)
    blades(a, sx(214), sx(256), 112, 12, -.3, GR, 6, 18)
    a.night.update(sky="1c2c58", haze="2c4474", white="b4c4e4", w0="102448", w1="1c3864", b1="2c4474")
    return a


# ------------------------------------------------------------------ Route 409
def kr_route409():
    """The frozen road, the one cold place in Tiksi: knee-deep snow in a driving wind, the red rock under its snow,
    dry trees bent under their load, the Snowbound Lodge with its windows lit. Map: data/maps/Route409."""
    a = BArt(dict(s1="a8b4d4", s2="c4cee6", haze="dce4f4", sn="eef4ff", white="ffffff", r0="7c6c84", r1="a08c9c", r2="c4b0b8",
                  wd0="8c6454", wd1="b88c6c", lamp="ffd878", t0="78745c", t1="a8a07c", i0="7ca0d8", i1="b4d0f0"))
    hz = 32
    a.bands([(0, "s1"), (12, "s2"), (24, "haze")])
    far_range(a, hz - 2, ["s1", "s2", "haze", "sn"], [(-6, 15, 4.6, 3.4, 6, 3), (4, 18, 5, 3.6, 6, 6), (12, 15, 4, 3.0, 6, 8)], cam=1.4)
    c = B.cam(a, 2.0, hz)
    pe, pp = B.pads(c)
    Z = z5(c, hz)
    trail = lambda z: -5.5 + 2.0 * math.sin(z / 6.4) + .25 * z
    pond = lambda x, z: math.hypot((x + 9.5) / 3.6, (z - 13) / 2.4) + .1 * (noise(x, z, 3) - .5) < 1

    def snow(x, z, px):
        if pond(x, z):
            return "i1" if (x * .8 + z * .4 + noise(x, z, 6)) % 1.3 < .5 else "i0"
        if math.hypot((x + 9.5) / 3.6, (z - 13) / 2.4) < 1.12:
            return "s2"
        e = abs(x - trail(z))
        if e < .55 and z < Z + 2:
            return "s2" if e < .25 and (int(z * 1.4) % 2 or z > 12) else "haze"
        n = fbm(x / 2.2, z / 2.2, 5)
        return "sn" if n > .40 else "haze" if n > .30 else "white" if n < .16 else "sn"
    c.ground(0, snow, 80)
    snowy = lambda x, y, z, lit: ("white" if noise(x, z, 4) > .4 else "sn") if lit else "haze"
    cl = lambda x: Z + 6 + 1.5 * math.sin(x / 1.9) + max(0, -4 - x) * .5 - max(0, x - 22) * .4
    cl2 = lambda x: cl(x) + 8 + 1.4 * math.sin(x / 2.4 + 1)
    R3.render(c, R3.union(R3.wall(cl, lambda x, z: 3.6 + .6 * math.sin(x / 2)), R3.wall(cl2, lambda x, z: 7.4 + .7 * math.sin(x / 2.7) + .04 * x)),
              ["r0", "r0", "r0", "r1", "r2", "haze"], (2.6, 1.9, 2.6), 5, (-.6, .6, -.5), .32, snowy, .50, .3,
              far=70, near=Z, rows=(0, 60), ambient=.05, tops_rag=.4)
    X0, Z0, y = 14.0, Z + 1.6, 0                                  # the Snowbound Lodge at the cliff's foot, light in the windows

    def logs(s, t, px):
        if 2.2 < s < 3.0 and t < 1.6:
            return "wd0" if abs(s - 2.6) < .04 or s < 2.26 or s > 2.94 else "wd1" if t > 1.5 else "wd0"   # the door
        if (.5 < s < 1.5) and .7 < t < 1.5:
            return "wd0" if abs(s - 1.0) < .05 or abs(t - 1.1) < .05 or s < .56 or s > 1.44 or t > 1.44 else "lamp"
        return "wd0" if t % .36 < max(.07, px * .8) else "wd1"
    c.box(X0, y, Z0, X0 + 3.6, y + 2.0, Z0 + 3.4, logs, None, lambda s, t, px: "wd0")
    c.quad((X0 + 3.6, y, Z0), (0, 0, 3.4), (0, 2, 0), lambda s, t, px: "lamp" if 1.0 < s < 1.9 and .7 < t < 1.5 and abs(s - 1.45) > .06 else "wd0" if t % .36 < .1 else "wd0")
    poly3(c, [(X0, y + 2, Z0), (X0 + 3.6, y + 2, Z0), (X0 + 1.8, y + 3.4, Z0)], lambda s, t, px: "wd0" if t % .36 < .08 else "wd1")
    for a0, a1, col in ((-.5, 1.8, "white"), (4.1, 1.8, "sn")):
        poly3(c, [(X0 + a0, y + 1.72, Z0 - .5), (X0 + a0, y + 1.72, Z0 + 3.8), (X0 + a1, y + 3.65, Z0 + 3.8), (X0 + a1, y + 3.65, Z0 - .5)], col, -.1)
        poly3(c, [(X0 + a0, y + 1.55, Z0 - .52), (X0 + a0, y + 1.95, Z0 - .52), (X0 + a1, y + 3.8, Z0 - .52), (X0 + a1, y + 3.4, Z0 - .52)], "haze" if a0 < 0 else "s2", -.2)
    c.box(X0 + 2.6, y + 2.6, Z0 + 1.6, X0 + 3.1, y + 4.3, Z0 + 2.1, lambda s, t, px: "white" if t > 1.5 else "r1", lambda s, t, px: "r2", lambda s, t, px: "r0")
    lx, ly, lz = c.to((X0 + 1.0, 0, Z0 - .6))                     # window light on the snow
    for p in a.ell(lx, ly + 1, 9, 1.6):
        if sum(p) % 2 and c.z[min(H - 1, p[1])][p[0]] > Z0 - 3:
            a.set(*p, "lamp")
    for x, z, h, s in ((-12, Z + 2, 3.8, 1), (-7, Z + 3, 3.2, 2), (22, Z + 1, 3.8, 4), (25.5, Z + 3, 4.2, 5), (-17, 14, 4.4, 3), (9.5, Z + 3, 3.0, 6)):
        c.tube((x, 0, z), (x, 1.2, z), .14, .12, ["wd0", "wd0", "wd1"])
        for k in range(4):                                        # dry trees, each tier under its own snow
            t = k / 3
            puff(c, (x, h * (.34 + .50 * t), z - .05 * k), h * (.27 - .14 * t), ["t0", "t0", "t1"], s + k, 1.2)
            puff(c, (x - .05, h * (.40 + .50 * t), z - .05 * k - .03), h * (.21 - .11 * t), ["haze", "white", "white"], s + k + 9, 1.35)
    B.draw_pads(a, c, ("s1", "s2", "haze", "sn", "white"))
    B.pad_rims(a, "s1", "s2")
    keep = {q for m in a.pads.values() for q in m}
    for k in range(150):                                          # the wind, driving left
        x, yy = W * _h(k, 1, 7), H * _h(k, 2, 7)
        n = 2 + int(4 * _h(k, 3, 7) ** 2)
        for q in range(n):
            if (int(x + q), int(yy - q // 3)) not in keep:
                a.set(x + q, yy - q // 3, "white")
    a.glow |= {"lamp"}
    a.night.update(s1="1c2448", s2="2c3860", haze="5c6890", sn="7c88b0", white="a8b4d8")
    return a


# ------------------------------------------------------------------ Route 410
def kr_route410():
    """The locals' path to Tanoby: a clearing among thorn trees whose crowns meet overhead, the path running on
    under them towards daylight at the far end. Map: data/maps/Route410."""
    a = BArt(dict(g0="7c8058", g1="a49c54", g2="ccbc68", g3="ecdc90", t0="84685c", t1="a88870", t2="ccac8c",
                  s0="c4a87c", s1="e4cc98", s2="f8ecbc", haze="f0f0c8", white="fffff0", far="c4c48c", sh="98885c"))
    a.bands([(0, "far")])
    hz = 33
    c = B.cam(a, 1.9, hz, 145)
    pe, pp = B.pads(c)
    Z = z5(c, hz)
    way = lambda z: 1.5 + .45 * max(0, z - 10) + .8 * math.sin(z / 5)
    lx, ly = sx(196), 30
    a.fill({p for p in a.ell(lx, ly, 34, 24) if sum(p) % 2}, "haze"); a.fill(a.ell(lx, ly, 24, 17), "haze"); a.fill(a.ell(lx, ly, 13, 10), "white")

    def floor(x, z, px):
        e = abs(x - way(z)) + .3 * (noise(z * 1.5, x, 4) - .5)
        dap = noise(x * .9 + 3, z * .55, 9) > .62
        if z > 40:
            return "haze" if e < 3 else "g3"
        if e < 1.2 + .02 * z:
            return "s2" if dap or z > 26 else "s1"
        n = fbm(x / 1.5, z / 1.5, 6)
        if dap:
            return "g3" if n > .5 else "g2"
        return "g1" if n > .60 else "g2"
    c.ground(0, floor, 70)
    tr, gr = ["t0", "t0", "t1", "t2"], ["g0", "g1", "g2"]
    zw = Z + 26
    for k in range(90):                                           # the wood closing in behind, open only where the path goes
        x = -46 + 92 * k / 90 + .6 * _h(k, 1, 8)
        if abs(x - way(zw)) < 4.2:
            continue
        puff(c, (x, 1.6 + 5.4 * _h(k, 2, 8), zw + 2 * _h(k, 3, 8)), 1.6 + .8 * _h(k, 4, 8), gr if abs(x - way(zw)) > 9 else ["g1", "g2", "g3"], k + 200, 1.3)
    for z in (Z + 22, Z + 16, Z + 11, Z + 7, Z + 3.5, Z + .5):
        for s in (-1, 1):
            j = _h(int(z * 3), s + 2, 5)
            x = way(z) + s * (3.2 + 1.1 * j + max(0, Z + 4 - z) * .8)
            lean = -s * (.9 + .5 * j)
            h = 5.0 + .9 * j
            pale = z > Z + 12
            thorn_row(c, [(x, z, h, lean)], gr, ["t1", "t1", "t2"] if pale else tr, int(z))
            for k in range(7):                                    # the canopy, closing over the path
                u = k / 6
                puff(c, (x + s * 2.6 - s * u * 4.6, h * (.62 + .36 * math.sin(u * 2.2)), z + .3 * (k % 2)), .95 + .5 * _h(k, int(z), 3),
                     ["g2", "g3", "haze"] if z > Z + 18 else ["g1", "g2", "g3"] if pale else gr, int(z * 5) + k, 1.35)
    for i, x in enumerate((-15, -10.5, -6.5, 14, 19, 24)):        # the clearing's own trees, either side
        z = Z + 1 + 2.5 * _h(i, 1, 6)
        thorn_row(c, [(x, z, 5.6, .9 if x < 0 else -.9)], gr, tr, 40 + i)
        for k in range(6):
            puff(c, (x + (k - 2.5) * 1.1, 4.4 + .6 * _h(k, i, 3), z), 1.3, gr, 60 + i * 7 + k, 1.4)
    for k in range(60):                                           # the canopy overhead
        x, y = sx(-20) + 280 * _h(k, 1, 4), -6 + 14 * _h(k, 2, 4)
        r = 7 + 8 * _h(k, 3, 4)
        for q in a.ell(x, y, r * 1.2, r):
            if a.get(*q) is not None and noise(q[0] / 3, q[1] / 2, k) > .28:
                a.set(*q, "g0" if q[1] < y + r * .3 else "g1")
    for x0, w in ((sx(176), 5), (sx(198), 7), (sx(214), 4)):      # slanting shafts
        for y in range(10, hz + 6):
            for q in range(w):
                x = x0 + q - (y - 10) * .42
                if (int(x) + y) % 2 and a.get(int(x), y) in ("g0", "g1", "g2", "far", "t0", "t1"):
                    a.set(x, y, "haze")
    B.draw_pads(a, c, ("g0", "g1", "g2", "g3", "s2"))
    B.pad_rims(a, "g0", "sh")
    rocks(c, [(-6.4, 8.4, .42), (12.4, 9.4, .36)], ["t0", "t0", "t0", "t1", "t2", "s2"], 4)
    blades(a, sx(-12), sx(40), 112, 16, .35, gr, 4, 26)
    blades(a, sx(206), sx(256), 112, 14, -.35, gr, 6, 22)
    a.night.update(far="1c2838", haze="34445c", white="5c6c80")
    return a


# ------------------------------------------------------------------ Drake Base Camp
def kr_drake_base_camp():
    """Base Camp at the foot of Mt. Drake: the climbers' tents and their supply table on the dry ground, gold trees
    round the clearing and the violet mountain filling the sky behind. Map: data/maps/DrakeBaseCamp."""
    a = BArt(dict(GOLD, t0="7c5c48", t1="a07c5c", s0="c8a470", s1="e4c890", s2="f4e0b0",
                  sky="9cc4ec", haze="e4eef8", white="ffffff", v0="7c6894", v1="a490b8", v2="c8b8dc",
                  o0="b45c3c", o1="e08850", q0="3c7c74", q1="64a898"))
    hz = 32
    a.bands([(0, "sky"), (20, "haze")])
    c = B.cam(a, 1.8, hz)
    pe, pp = B.pads(c)
    Z = z5(c, hz)
    peak = lambda x, z: 52 * max(0, 1 - math.hypot((x - 64) / 52, (z - 150) / 40)) ** 1.25 + 14 * max(0, 1 - math.hypot((x - 10) / 44, (z - 140) / 30))
    mountain(a, lambda x, z: peak(x, z) * (.78 + .22 * ridged(x / 9, z / 9, 2, 3)), ["v0", "v0", "v1", "v2"], hz, c.f, 1.8, 100, 200, sx(120), hz + 1,
             light=(-.7, .45), step=.03, keep=lambda x, y: y < hz + 1)

    def ground(x, z, px):
        if abs(x - 1.5) < 1.2 and z > Z + 4:
            return "s2" if noise(x * 1.5, z, 9) > .62 else "s1"       # the path up the mountain
        n = fbm(x / 2.0, z / 2.0, 6)
        return "s2" if n > .70 else "s1" if n > .26 else "s0"
    c.ground(0, ground, 120)
    for k in range(48):                                           # the gold trees round the clearing
        x = -34 + 70 * _h(k, 1, 7)
        z = Z + 9 + 12 * _h(k, 2, 7)
        if abs(x - 1.5) < 2.4:
            continue
        tree(c, x, z, 4.2 + 1.6 * _h(k, 3, 7), GR, ["t0", "t0", "t1"], k, 0, "tall")

    def tent(x, z, w, d, h, cols, sd):
        """A ridge tent seen corner-on: two sloping sheets, a dark doorway in the end."""
        dk, lt = cols
        poly3(c, [(x - w, 0, z), (x, h, z), (x, h, z + d), (x - w, 0, z + d)], lambda s, t, px: lt if (s * 2.4) % 1 > .12 else dk)
        poly3(c, [(x, h, z), (x + w, 0, z), (x + w, 0, z + d), (x, h, z + d)], lambda s, t, px: dk)
        poly3(c, [(x - w, 0, z - .02), (x + w, 0, z - .02), (x, h, z - .02)],
              lambda s, t, px: "t0" if abs(s - w) < (h - t) * .32 * w / h and t < h * .72 else lt)
        c.tube((x, h, z - .25), (x, h + .5, z - .25), .05, .04, ["t0", "t0", "t1"])
    tent(13.0, Z + 2.4, 2.2, 3.2, 2.9, ("o0", "o1"), 1)
    tent(21.5, Z + 4.4, 2.0, 3.0, 2.6, ("q0", "q1"), 2)
    tent(-9.0, Z + 3.4, 2.0, 3.0, 2.6, ("o0", "o1"), 3)
    tx, tz = 5.6, Z + 2.2                                          # the supply table, crates and a pack on it
    c.box(tx, .9, tz, tx + 2.4, 1.05, tz + 1.0, lambda s, t, px: "t0", None, lambda s, t, px: "t0", lambda s, t, px: "t1")
    for x in (tx + .15, tx + 2.25):
        c.tube((x, 0, tz + .2), (x, .9, tz + .2), .05, .05, ["t0", "t0", "t1"])
    crate(c, tx + .5, tz + .3, .5, 1.05, "t1", "s1", "t0", .1)
    c.box(tx + 1.4, 1.05, tz + .3, tx + 1.9, 1.5, tz + .7, lambda s, t, px: "q0", None, lambda s, t, px: "q0", lambda s, t, px: "q1")
    B.draw_pads(a, c, ("s0", "s0", "s1", "s2", "white"))
    B.pad_rims(a, "s0", "t0")
    tufts(a, c, [(-7.2, 9.5, 2), (12.6, 9.0, 4), (-3.6, Z - 3, 6)], GR, pe, pp, .1)
    rocks(c, [(-9.6, 13, .5)], ["t0", "t0", "t0", "t1", "s1", "s2"], 3)
    a.night.update(sky="182850", haze="2c3c68", white="b8c4e0")
    return a


# ------------------------------------------------------------------ Rimba Wood
def kr_rimba_wood():
    """Deep in Rimba Wood, where the trees stand so close it's dim at noon: giant trunks on buttress roots, pale
    trunks crowding behind, shafts of light, and the spring with its mossy rock. Map: data/maps/RimbaWood."""
    a = BArt(dict(g0="6c7450", g1="8c904c", g2="b8b058", g3="e4d888", t0="6c5448", t1="94745c", t2="bc9c7c",
                  w0="5894b0", w1="8cc4d0", white="fffff0", m0="588c5c", m1="88b46c", s0="b8a068", far="b4bc80", fa2="98a070"))
    hz = 33
    a.bands([(0, "fa2"), (22, "far")])
    c = B.cam(a, 2.0, hz, 145)
    pe, pp = B.pads(c)
    Z = z5(c, hz)
    a.fill({p for p in a.ell(sx(150), 30, 30, 26) if sum(p) % 2}, "g3"); a.fill(a.ell(sx(150), 30, 18, 17), "g3")
    px_, pz_ = 1.0, Z + 3.4
    pool = lambda x, z: math.hypot((x - px_) / 7.0, (z - pz_) / 2.6) + .16 * (noise(x, z, 5) - .5)

    def floor(x, z, px):
        q = pool(x, z)
        if q < 1:
            return None
        if q < 1.08 + px:
            return "t1" if q < 1.04 else "s0"
        dap = noise(x * .7 + 5, z * .45, 9) > .64
        n = fbm(x / 1.6, z / 1.8, 6)
        if z > Z + 10:
            return "g2" if n > .5 else "g1"
        if dap:
            return "g3" if n > .55 else "g2"
        return "g0" if n > .68 else "g1"
    c.ground(0, floor, 200)
    for i in range(34):                                           # pale trunks crowding behind
        x, z = -34 + 2.0 * i + .8 * _h(i, 1, 4), Z + 13 + 9 * _h(i, 2, 4)
        c.tube((x, 0, z), (x + .3, 16, z), .42, .34, ["fa2", "far", "g3"])
    for i, (x, z) in enumerate(((-20, Z + 7), (-13, Z + 9), (-6.5, Z + 8), (8.5, Z + 9), (15, Z + 7.5), (21, Z + 10))):
        c.tube((x, -.1, z), (x + .2, 16, z), .74, .60, ["t0", "t1", "t2"])
        puff(c, (x - .8, .5, z - .5), 1.0, ["g0", "g1", "g2"], i, 1.6)
    R3.render(c, R3.union(R3.ball(px_ + 6.4, .6, pz_ + .6, 2.2, 2.1, 1.6), R3.ball(px_ + 8.4, .2, pz_ - .4, 1.0, .8, .8)), ["t0", "t0", "t0", "t1", "t2", "t2"],
              (2.4, 1.6, 2.4), 4, (-.6, .6, -.5), .16, lambda x, y, z, lit: ("m1" if lit and noise(x * 3, z * 3, 3) > .35 else "m0"), .35, 0,
              far=60, near=Z, shadows=False, ambient=.05)

    def giant(x, z, r, seed):
        """A trunk with buttress roots and a crown out of sight."""
        def bark(s, y, px):
            v = noise(s * 4.5, y * .55, seed) * .5 - s * .42 + .25
            return "m0" if s > .1 and y < 1.6 + .8 * noise(s * 3, 1, seed) and noise(s * 5, y * 2, seed + 1) > .42 else "t2" if v > .62 else "t1" if v > .28 else "t0"
        c.cyl(x, z, r, -.1, 20, bark)
        for k, q in enumerate((-1.5, -.8, .5, 1.3)):
            m = (x + q * r * .78, .55, z - r * 1.0)
            c.tube((x + q * r * .52, 1.9, z - r * .8), m, r * .20, r * .30, ["t0", "t0", "t1"])
            c.tube(m, (x + q * r * 1.6, -.1, z - r * 1.4), r * .30, r * .16, ["t0", "t0", "t1"])
    giant(-7.6, 12.5, 1.5, 3); giant(-4.4, 22, 1.0, 8); giant(27, Z + 2.5, 1.3, 7); giant(12.5, Z + 3.0, .9, 5)
    for i, (x, y, z, r) in enumerate(((-16, 7.6, Z + 3, 2.8), (-8, 8.4, Z + 5, 2.6), (6, 8.6, Z + 6, 2.6), (14, 8.0, Z + 4, 2.6),
                                       (22, 7.6, Z + 3, 2.8), (30, 7.4, Z + 2, 2.8))):
        puff(c, (x, y, z), r, ["g0", "g1", "g2"], i + 20, 1.6)
    for k in range(70):                                           # the canopy overhead
        x, y = sx(-20) + 280 * _h(k, 1, 6), -6 + 16 * _h(k, 2, 6)
        r = 8 + 9 * _h(k, 3, 6)
        for q in a.ell(x, y, r * 1.2, r):
            if a.get(*q) is not None and noise(q[0] / 3, q[1] / 2, k) > .26 and not (abs(q[0] - sx(150)) < 16 and q[1] > 6):
                a.set(*q, "g0" if q[1] < y + r * .3 else "g1")
    water(a, c, hz, ("w0", "w1", "white"), {"t0": "w0", "t1": "w0", "t2": "w0", "m1": "m0", "g3": "w1", "g2": "w1", "g1": "w0", "far": "w1", "fa2": "w0"}, .80, 5)
    for x0, w in ((sx(126), 5), (sx(140), 8), (sx(158), 4)):      # shafts of light down onto the spring
        for y in range(6, 44):
            for q in range(w):
                x = x0 + q - (y - 6) * .26
                if (int(x) + y) % 2 and a.get(int(x), y) in ("g0", "g1", "g2", "far", "fa2", "t1", "t2"):
                    a.set(x, y, "g3")
    B.draw_pads(a, c, ("g0", "g1", "g2", "g3", "g3"))
    B.pad_rims(a, "t0", "g0")
    for i, (x, z, r) in enumerate(((-9.5, 16, .8), (-12, 9.6, .7), (14.5, 8.5, .6))):
        if off_pads(pe, pp, x, z):
            puff(c, (x, .35, z), r, ["g0", "g1", "g2"], i + 50, 1.6)
    blades(a, sx(-12), sx(46), 112, 18, .35, ["g0", "g1", "g2"], 4, 30)
    blades(a, sx(208), sx(256), 112, 14, -.35, ["g0", "g1", "g2"], 6, 22)
    a.night.update(far="1c2838", fa2="18202c", white="8894b0")
    return a


PLACES = [("kr_route401", "Route 401", kr_route401), ("kr_route402", "Route 402", kr_route402), ("kr_route404", "Route 404", kr_route404),
          ("kr_route405", "Route 405", kr_route405), ("kr_route406", "Route 406", kr_route406), ("kr_route407", "Route 407", kr_route407),
          ("kr_route408", "Route 408", kr_route408), ("kr_route409", "Route 409", kr_route409), ("kr_route410", "Route 410", kr_route410),
          ("kr_drake_base_camp", "Drake Base Camp", kr_drake_base_camp), ("kr_rimba_wood", "Rimba Wood", kr_rimba_wood)]

WHERE = dict(kr_route401=["MAPSEC_ROUTE_401"], kr_route402=["MAPSEC_ROUTE_402"], kr_route404=["MAPSEC_ROUTE_404"],
             kr_route405=["MAPSEC_ROUTE_405"], kr_route406=["MAPSEC_ROUTE_406"], kr_route407=["MAPSEC_ROUTE_407"],
             kr_route408=["MAPSEC_ROUTE_408"], kr_route409=["MAPSEC_ROUTE_409"], kr_route410=["MAPSEC_ROUTE_410"],
             kr_drake_base_camp=["MAPSEC_DRAKE_BASE_CAMP"], kr_rimba_wood=["MAPSEC_RIMBA_WOOD"])

SAT = dict(kr_route402=.20, kr_route406=.24, kr_route409=.20, kr_rimba_wood=.24)
