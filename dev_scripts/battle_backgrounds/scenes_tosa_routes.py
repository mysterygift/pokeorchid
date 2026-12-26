"""Tosa's land routes (302 to 311 and the Inka Seawall), one picture each, drawn from its own map.

Most of these maps are the same Gen 3 pieces (mint grass, round evergreens, tall grass, orange flowers, sandy
paths, one-way ledges), so each picture takes its own layout from its map and its landmark from what the route
leads to or runs past: Mt. Batok's terraces (302), Kantu Falls at the end of the path (303), the orange meadow
between the falls and Galangal Forest (304), rain (305), Changu's control tower (306), the timbered tunnel into
Mt. Batok East (307), the crossroads by the Industrial Park (308), the rain trees on the road to Bura (309),
Juran's casino over the trees (310), the Damp Path's hill by the coast (311) and the promenade (Inka Seawall).

Same rules as scenes_v1: pads on open floor, landmark up and to the right, quiet behind the Pokemon.
"""
import math

import bbkit as B
from bbkit import BArt, H, W, _h, noise, sx
import rock3d as R3
from persp import blades
from scenes_v2 import cumulus
from world import drum, fbm, gable, poly3, puff, tree, water
from scenes_v1 import falls, palm

# ------------------------------------------------------------------ shared pieces
# The routes' own colours, taken from the map tiles (mint grass, yellow-green trees, pink-brown ledges).
GRASS = dict(g0="2c7048", g1="44985c", g2="6cb878", g3="9cd09c")
TREES = dict(l0="2c5c34", l1="3c8a3c", l2="7cbc5c", l3="b4e084", b0="4c3c34", b1="7c5c48")
SAND = dict(s0="b89c64", s1="d4b46c", s2="e4cc88", s3="f0e2a8")
PAD = ("g0", "g1", "g2", "g3", "g3")
SKY = dict(sky="7cbcf0", sk2="b4dcf8", white="ffffff")


def pal(*parts, **extra):
    out = {}
    for p in parts:
        out.update(p)
    out.update(extra)
    return out


def dist_poly(x, z, pts):
    """Distance in the ground plane from (x, z) to a polyline."""
    best = 1e9
    for (x0, z0), (x1, z1) in zip(pts, pts[1:]):
        dx, dz = x1 - x0, z1 - z0
        t = max(0, min(1, ((x - x0) * dx + (z - z0) * dz) / (dx * dx + dz * dz)))
        best = min(best, math.hypot(x - x0 - t * dx, z - z0 - t * dz))
    return best


def meadow(path=None, width=1.5, beds=(), seed=6, far_tone=48):
    """Grass with a sandy path along `path` (a polyline in x, z) and beds of tall grass (x, z, rx, rz)."""
    def p(x, z, px):
        if path:
            e = dist_poly(x, z, path) + .35 * (noise(z * 1.1, x * .3, seed) - .5)
            if e < width:
                return "s3" if noise(x * 1.6, z * 1.2, seed + 2) > .66 else "s2"
            if e < width + .22 + px * .6:
                return "s1"
        for bx, bz, rx, rz in beds:
            q = math.hypot((x - bx) / rx, (z - bz) / rz) + .25 * (noise(x * .8, z * .8, seed + 4) - .5)
            if q < 1:
                if px > .12:                                      # far off: just a darker patch
                    return "g1" if (int(x / .5) + int(z / .7)) % 3 else "g0"
                row = int(z / .5)
                u, v = (x / .45 + row * .5) % 1, (z / .5) % 1
                if abs(u - .5) < .5 * (1 - v) + .05:
                    return "g2" if v > .55 and u < .5 else "g1"
                return "g0"
        n = fbm(x / 2.6, z / 2.6, seed)
        if z > far_tone:
            return "g1" if n < .40 else "g2"
        return "g3" if n > .67 else "g1" if n < .25 else "g2"
    return p


def flowers(c, spots, cols=("fr", "fp"), base="g1", seed=3):
    """The maps' orange flower clumps: heads of colour on a darker tuft, clumps a world unit or two across."""
    for k, (x0, z0, r) in enumerate(spots):
        heads = sorted(((x0 + r * 2 * (_h(i, 1, seed + k) - .5), z0 + r * 1.4 * (_h(i, 2, seed + k) - .5)) for i in range(int(10 * r * r) + 5)),
                       key=lambda q: -q[1])
        for i, (x, z) in enumerate(heads):
            X, Y, Z = c.to((x, 0, z))
            if Z < 2:
                continue
            s = min(1.6, max(1.0, .30 * c.f / Z))
            for dx in range(-int(s), int(s) + 1):
                c.put(X + dx, Y + 1, Z - .02, base)
            for dy in range(int(s * .8) + 1):
                for dx in range(-int(s * .7), int(s * .7) + 1):
                    c.put(X + dx, Y - dy, Z - .05, cols[1] if dy == int(s * .8) and dx <= 0 else cols[0])


def ledge(c, x0, x1, z, h=.42, cols=("e0", "e1", "e2"), top="g2"):
    """A one-way ledge from the maps: a low lip of earth, its face shaded, grass on top."""
    def face(s, t, px):
        if t > h - max(.08, px):
            return cols[2]
        return cols[1] if noise(s * 2.2, t * 4, 7) > .35 else cols[0]
    c.quad((x0, 0, z), (x1 - x0, 0, 0), (0, h, 0), face)
    c.quad((x0, h, z), (x1 - x0, 0, 0), (0, 0, .9), lambda s, t, px: top)
    c.quad((x1, 0, z), (0, 0, .9), (0, h, 0), lambda s, t, px: cols[0])


def treeline(c, x0, x1, z0, z1, n, h=(6, 8.5), seed=9, ramp=("l0", "l1", "l2"), trunk=("b0", "b0", "b1"), shape="tall", skip=None):
    for k in range(n):
        x = x0 + (x1 - x0) * (k + _h(k, 1, seed) * .8) / n
        z = z0 + (z1 - z0) * _h(k, 2, seed)
        if skip and skip(x, z):
            continue
        tree(c, x, z, h[0] + (h[1] - h[0]) * _h(k, 3, seed), ramp, trunk, k + seed, 0, shape)


def off_pads(pe, pp, x, z, grow=.3):
    return pe.inside(x, z, grow) or pp.inside(x, z, grow)


def keep_pads(a):
    return {q: a.get(*q) for m in a.pads.values() for q in m}


def arch(a, c, x, z, y0, hw, h, dark, rim=None):
    """A cave mouth on a rock face that faces us: a round-topped hole from y0 up to y0 + h, hw either side."""
    pts = [c.to((x - hw, y0, z))[:2]]
    for k in range(13):
        an = math.pi * (1 - k / 12)
        pts.append(c.to((x + hw * math.cos(an), y0 + h - hw + hw * math.sin(an), z))[:2])
    pts.append(c.to((x + hw, y0, z))[:2])
    m = a.cave(pts, dark, rim)
    for q in m:
        c.z[q[1]][q[0]] = min(c.z[q[1]][q[0]], z)
    return m


def corners(a, ramp=("l0", "l1", "l2"), left=True, right=True, seed=3):
    """Tall grass in the near corners, as the maps' tall grass beds come up to the path."""
    if left:
        blades(a, sx(-10), sx(30), 74, 13, .28, ramp, seed, 26)
    if right:
        blades(a, sx(212), sx(252), 108, 15, -.3, ramp, seed + 2, 26)


# ------------------------------------------------------------------ Route 302
def tr_route302():
    """West of Faber Town under Mt. Batok: the sandy path across the grass, and the mountain's pink rock rising in
    terraces on the right with the dark mouth of the way into Mt. Batok. Map: data/maps/Route302."""
    a = BArt(pal(SKY, GRASS, TREES, SAND, fr="e8784c", fp="fcc8a0",
                 r0="6c4854", r1="8c5c5c", r2="a87878", r3="c8988c", r4="e4bcac", k="3c3448"))
    hz = 33
    a.bands([(0, "sky"), (20, "sk2")])
    cumulus(a, sx(70), 24, 40, 11, ["sk2", "white", "white"], 5)
    cumulus(a, sx(150), 12, 20, 5, ["sk2", "white", "white"], 2)
    c = B.cam(a, 2.2, hz)
    pe, pp = B.pads(c)
    path = [(-30, 15), (-8, 15), (-6, 19), (4, 22), (6, 40)]
    c.ground(0, meadow(path, 1.3, [(-14, 28, 6, 5), (-3, 36, 5, 3.5), (17, 21, 5, 4)], 6), 90)

    # Mt. Batok: three terraces of the map's pink rock, rising to the right
    ramp = lambda x, x0, w: max(0, min(1, (x - x0) / w))
    l1, l2, l3 = (lambda x: 35 + 1.2 * math.sin(x / 2.0) + .5 * noise(x, 2, 2) - max(0, x - 14) * .4,
                  lambda x: 41 + 1.4 * math.sin(x / 2.6 + 1),
                  lambda x: 48 + 1.6 * math.sin(x / 3.1 + 2))
    t1 = lambda x, z: 2.6 * ramp(x, 3, 3) + .3 * math.sin(x / 1.7)
    t2 = lambda x, z: 5.4 * ramp(x, -1, 5) + .4 * math.sin(x / 2.1)
    t3 = lambda x, z: 9.0 * ramp(x, -8, 9) + .6 * math.sin(x / 2.6)
    top = lambda x, y, z, lit: ("r4" if noise(x, z, 4) > .3 else "r3") if lit else "r2"
    R3.render(c, R3.union(R3.wall(l1, t1), R3.wall(l2, t2), R3.wall(l3, t3)), ["r0", "r0", "r1", "r2", "r3", "r4"],
              (2.6, 1.8, 2.6), 4, (-.6, .6, -.5), .3, top, .55, .3, far=90, near=10, rows=(0, 60), ambient=.10)
    # the cave mouth in the second terrace's face
    arch(a, c, 14.0, l2(14.0) - .3, t1(14.0, 0), 1.1, 1.9, "k", "r0")

    # trees along the far side of the field, on the left
    treeline(c, -40, -2, 40, 56, 22, (5.5, 8), 9, skip=lambda x, z: x > -4 and z < 44)
    for x, z, h, sd in ((-16, 21, 6.4, 3), (-11, 24, 5.6, 4)):
        tree(c, x, z, h, ("l0", "l1", "l2"), ("b0", "b0", "b1"), sd, 0, "tall")
    ledge(c, -11, -4.5, 13, cols=("r1", "r2", "r3"))
    flowers(c, [(-7.5, 24, 1.1), (6.5, 25, 1.0), (-15, 14, .9), (-3, 30, .8)])
    B.draw_pads(a, c, PAD)
    B.pad_rims(a, "g0", "g1")
    corners(a)
    a.night.update(sky="1c2c58", sk2="2c4474", white="b4c4e4")
    return a


# ------------------------------------------------------------------ Route 303
def tr_route303():
    """North of Faber Town: the straight sandy path between its two rows of trees, running on to Kantu Falls,
    whose white cascade drops off the red rock at the far end. Map: data/maps/Route303."""
    a = BArt(pal(SKY, GRASS, TREES, SAND, fr="e8784c", fp="fcc8a0",
                 r0="7c5058", r1="a06c64", r2="c49484", m0="9cc4a8", m1="c4dcc8",
                 w0="6c9cd8", w1="a8ccf0"))
    hz = 33
    a.bands([(0, "sky"), (21, "sk2")])
    cumulus(a, sx(200), 22, 36, 10, ["sk2", "white", "white"], 4)
    cumulus(a, sx(40), 16, 26, 6, ["sk2", "white", "white"], 9)
    yaw = -.50
    c = B.cam(a, 2.2, hz, yaw=yaw)
    pe, pp = B.pads(c)
    # the path runs straight along +z; the camera looks off to its left so the far end sits up on the right
    px0 = -5.0
    path = [(px0, -5), (px0, 140)]
    c.ground(0, meadow(path, 1.1, [(-9, 18, 3, 6), (-10, 40, 3.5, 8), (9, 30, 2.6, 6)], 6, 999), 150)

    # Kantu Falls at the end of the path: the red rock terraces, green on top, and the white fall
    endz = 118
    l1 = lambda x: endz + 2.0 * math.sin(x / 3.0) + .8 * noise(x / 2, 1, 2)
    t1 = lambda x, z: 12.0 + 1.6 * math.sin(x / 4.2) + 1.2 * noise(x / 3, 2, 5)
    top = lambda x, y, z, lit: "l2" if lit else "l1"
    R3.render(c, R3.wall(l1, t1), ["r0", "r0", "r0", "r1", "r2", "r2"], (3.4, 2.4, 3.4), 3, (-.6, .6, -.5), .35, top, .5, .3,
              far=170, near=60, rows=(0, 40), ambient=.15)
    fx = px0 + 1.0
    falls(c, fx, l1(fx) - 1.2, 4.4, 0, t1(fx, 0) + .2, 5, ("w0", "w1", "white"))
    for k in range(10):                                           # spray at the foot
        X, Y, Z = c.to((fx + 4.4 * (_h(k, 1, 3) - .5), .4 * _h(k, 2, 3), l1(fx) - 1.6))
        for q in a.ell(X, Y, 2.5, 1.4):
            if sum(q) % 2 == 0 or _h(k, 4, 3) > .5:
                a.set(*q, "white")
    # the two rows of trees along the path, as on the map
    for side, x in ((-1, px0 - 8.5), (1, px0 + 7.5)):
        for k in range(26):
            z = 6 + k * 4.4 + 1.2 * _h(k, side + 3, 2)
            if z > endz - 6:
                break
            xx = x + side * 1.4 * _h(k, 5, 2)
            if off_pads(pe, pp, xx, z, .5):
                continue
            X, Y, Z = c.to((xx, 0, z))
            if Z < 15 or (Y > hz + 9 and X > sx(100)):
                continue                                          # keep the ground clear behind the enemy
            tree(c, xx, z, 6.5 + 1.8 * _h(k, 6, 2), ("l0", "l1", "l2"), ("b0", "b0", "b1"), k * 3 + side, 0, "tall")
    flowers(c, [(px0 - 3.2, 22, .8), (px0 + 4.0, 38, .9), (px0 - 3.6, 52, .8)])
    B.draw_pads(a, c, PAD)
    B.pad_rims(a, "g0", "g1")
    corners(a, right=False)
    a.night.update(sky="1c2c58", sk2="2c4474", white="b4c4e4")
    return a


# ------------------------------------------------------------------ Route 304
def tr_route304():
    """Between Kantu Falls and Galangal Forest: the road runs across the meadow, orange flowers in the grass, the
    forest close on the right and Kantu Peak's snow far off above it. Map: data/maps/Route304."""
    a = BArt(pal(SKY, GRASS, TREES, SAND, fr="e8784c", fp="fcc8a0",
                 m0="8ca8c4", m1="b0c4dc", n0="d4e0f0", e0="7c5458", e1="a07470", e2="c09890"))
    hz = 34
    a.bands([(0, "sky"), (22, "sk2")])
    cumulus(a, sx(70), 22, 30, 8, ["sk2", "white", "white"], 11)
    c = B.cam(a, 2.2, hz)
    pe, pp = B.pads(c)
    # Kantu Peak, far and pale, snow on its top
    from scenes_v1 import far_range
    far_range(a, hz - 1, ["m0", "m1", "m1", "n0"], [(16, 22, 6.0, 7.6, 6, 4), (26, 23, 4.6, 5.4, 7, 6)], cam=1.4)
    for y in range(H):
        for x in range(W):
            if a.get(x, y) in ("m0", "m1") and y < 12 + 4 * noise(x / 5, 1, 3):
                a.set(x, y, "n0" if a.get(x, y) == "m1" else "white" if (x + y) % 3 == 0 else "n0")
    road = [(-60, 6.0), (60, 6.0)]
    c.ground(0, meadow(road, .55, [(-12, 16, 5, 2.6), (6, 26, 7, 3), (19, 15, 4, 2.4)], 7), 90)
    # Galangal Forest's edge: a dark wall of round trees on the right, thinning to pairs on the left
    for k in range(34):
        x = -6 + 44 * _h(k, 1, 4)
        z = 40 + 14 * _h(k, 2, 4) - max(0, x - 22) * .4
        tree(c, x, z, 5.5 + 2.5 * _h(k, 3, 4), ("l0", "l1", "l2"), ("b0", "b0", "b1"), k + 20, 0, "round")
    for x, z, sd in ((-22, 30, 1), (-19, 31, 2), (-10, 37, 3), (-7.5, 38, 4), (-30, 24, 5), (-27, 24.5, 6)):
        tree(c, x, z, 6 + _h(sd, 1, 1), ("l0", "l1", "l2"), ("b0", "b0", "b1"), sd, 0, "tall")
    ledge(c, -15, -6, 20, cols=("e0", "e1", "e2"))
    ledge(c, 10, 17, 31, cols=("e0", "e1", "e2"))
    flowers(c, [(-9, 9.5, 1.0), (3, 18, 1.1), (-3, 24, .9), (12, 11, .8), (-16, 12, .9), (8, 30, 1.0), (21, 21, .9)])
    B.draw_pads(a, c, PAD)
    B.pad_rims(a, "g0", "g1")
    corners(a, left=False)
    a.night.update(sky="1c2c58", sk2="2c4474", white="b4c4e4", n0="8090b0")
    return a


# ------------------------------------------------------------------ Route 305
def tr_route305():
    """The long upland route east of Galangal Forest, where it always rains: grey sky, the wet path with puddles
    mirroring it, clumps of trees in the mist. Map: data/maps/Route305 (WEATHER_RAIN)."""
    a = BArt(pal(GRASS, TREES, SAND, sky="8c9cb4", sk2="aab8c8", white="dce4ec", m0="7c9098", m1="98aab0",
                 w0="7c8ca4", w1="a4b4c8"))
    a.pal.update({k: tuple(int(v[i:i + 2], 16) for i in (0, 2, 4)) for k, v in
                  dict(g0="2c6450", g1="40866c", g2="62a68a", g3="88c0a8", s1="b4a074", s2="c8b488", s3="dccca4").items()})
    hz = 33
    a.bands([(0, "sky"), (12, "sk2")])
    for cx, cy, w in ((sx(40), 8, 50), (sx(170), 4, 60), (sx(250), 12, 30)):
        cumulus(a, cx, cy, w, 8, ["sky", "sk2", "sk2"], cx)
    c = B.cam(a, 2.2, hz)
    pe, pp = B.pads(c)
    # low hills in the mist behind
    from scenes_v2 import mountain
    hill = lambda x, z: 3.2 * max(0, 1 - ((x - 10) / 60) ** 2) + 1.6 * noise(x / 9, z / 9, 3)
    mountain(a, hill, ["m0", "m1", "m1", "sk2"], hz, c.f, 2.2, 60, 140, sx(120), hz + 1, step=.05, keep=lambda x, y: y <= hz)
    path = [(-40, 24), (-3.5, 24), (-3.5, -4)]
    pools = [(-9, 24, 1.8, .5), (-3.3, 13, .7, 1.4), (-20, 24.2, 1.4, .4), (-3.8, 6.5, .5, .8)]

    def ground(x, z, px):
        for qx, qz, rx, rz in pools:
            if math.hypot((x - qx) / rx, (z - qz) / rz) + .3 * (noise(x * 2, z * 2, 3) - .5) < 1:
                return None                                       # the water is drawn after
        return meadow(path, 1.2, [(-14, 13, 5, 3), (12, 26, 6, 4), (-4, 38, 8, 3)], 8)(x, z, px)
    c.ground(0, ground, 110)
    for k in range(9):                                            # clumps of trees, as the map has them
        x, z = -34 + 70 * _h(k, 1, 6), 30 + 26 * _h(k, 2, 6)
        if x > 4 and z < 40:
            continue
        for j in range(2 + k % 2):
            tree(c, x + j * 2.4, z + j * .8, 6 + 1.5 * _h(k, j, 7), ("l0", "l1", "l2"), ("b0", "b0", "b1"), k * 5 + j, 0, "tall")
    water(a, c, hz, ("w0", "w1", "white"), {"sky": "w0", "sk2": "w1", "white": "white", "l1": "g0", "l0": "g0"}, .80, 6)
    B.draw_pads(a, c, PAD)
    B.pad_rims(a, "g0", "g1")
    corners(a)
    # mist in the distance and the rain: long thin streaks, kept off the pads
    for y in range(hz - 9, hz + 1):                               # mist over the far hills
        for x in range(W):
            if a.get(x, y) in ("m0", "m1") and noise(x / 30 + y * .02, y / 3, 4) > .52 - .02 * (y - hz + 9):
                a.set(x, y, "sk2")
    keep = keep_pads(a)
    for k in range(170):
        x, y = int(W * _h(k, 1, 9)), int((H + 20) * _h(k, 2, 9)) - 10
        ln = 4 + int(4 * _h(k, 3, 9))
        for i in range(ln):
            q = (x - i // 2, y + i)
            if q not in keep and 0 <= q[1] < H:
                a.set(*q, "white" if i < ln - 1 else "w1")
    for q, k in keep.items():
        a.set(*q, k)
    for k in range(10):                                           # rings on the puddles
        qx, qz, rx, rz = pools[k % len(pools)]
        X, Y, Z = c.to((qx + rx * 1.2 * (_h(k, 1, 4) - .5), 0, qz + rz * (_h(k, 2, 4) - .5)))
        for d in range(-2, 3):
            if a.get(int(X + d), int(Y)) in ("w0", "w1"):
                a.set(X + d, Y, "white")
    a.night.update(sky="1c2440", sk2="283450", white="98a4c0", w0="34446c", w1="4c6088")
    return a


# ------------------------------------------------------------------ Route 306
def tower(c, TX, TZ, S=1.0):
    """Changu's control tower (after the Control Tower preview), drawn to scale S."""
    def shaft(k, j, s, t, px):
        base = "k2" if k < -.1 else "k1" if k < .75 else "k0"
        if j == 1:
            return "k0" if (t % (1.1 * S)) < px * 1.3 else "gl0" if abs(s - .34 * S) < .1 * S and -.5 < k < .5 and (t / S) % 1.1 > .4 else base
        return base
    drum(c, TX, TZ, [(0, 1.15 * S), (.5 * S, 1.0 * S), (6.1 * S, .84 * S), (6.7 * S, 1.55 * S), (6.95 * S, 1.55 * S)], shaft)

    def cab(k, j, s, t, px):
        if j == 0:
            return "white" if s < .07 * S or t < .06 * S else "gl1" if k < .1 else "gl0"
        return ("white" if k < .1 else "k2") if j == 1 else "k1"
    drum(c, TX, TZ, [(6.95 * S, 1.22 * S), (8.15 * S, 1.66 * S), (8.45 * S, 1.78 * S), (8.5 * S, .4 * S)], cab)
    c.tube((TX, 8.4 * S, TZ), (TX, 9.2 * S, TZ), .10 * S, .10 * S, ["k0", "k1", "k2"])
    c.sphere((TX, 9.3 * S, TZ), .14 * S, ["red", "red"])


def tr_route306():
    """South of Changu City: the sandy path through short grass and its tall grass bed, the airport's control tower
    over the trees and an airliner climbing out. Map: data/maps/Route306."""
    a = BArt(pal(SKY, GRASS, TREES, SAND, k0="8484a4", k1="b0b0c8", k2="dcdce8", gl0="5078a8", gl1="8cc4dc", red="e06858", fr="e8784c", fp="fcc8a0",
                 e0="7c5458", e1="a07470", e2="c09890"))
    hz = 34
    a.bands([(0, "sky"), (23, "sk2")])
    cumulus(a, sx(30), 26, 40, 10, ["sk2", "white", "white"], 3)
    cumulus(a, sx(130), 14, 22, 6, ["sk2", "white", "white"], 6)
    c = B.cam(a, 2.2, hz)
    pe, pp = B.pads(c)
    path = [(-1.3, -5), (-1.3, 140)]
    c.ground(0, meadow(path, .95, [(-9, 13, 5.5, 4), (-9, 24, 4.5, 4), (9, 34, 3, 2.5)], 9), 160)
    # the airport beyond the trees: the terminal's long low roof and the tower, on the right
    def term(s, t, px):
        if t > 1.6:
            return "white"
        if .5 < t < 1.2:
            return "k1" if s % 1.6 < .2 else "gl0"
        return "k2"
    c.box(26, 0, 78, 60, 2.2, 86, term, None, lambda s, t, px: "k0", lambda s, t, px: "white")
    tower(c, 37, 74, 2.1)
    treeline(c, -60, 70, 56, 70, 46, (6, 8.5), 13, skip=lambda x, z: 28 < x < 50)
    treeline(c, 22, 70, 60, 66, 10, (4, 5), 14, shape="round")
    for x, z, sd in ((-14, 20, 1), (-15.5, 23, 2), (11, 30, 3), (14, 44, 4), (-9, 44, 5)):
        tree(c, x, z, 6.2 + .8 * _h(sd, 1, 2), ("l0", "l1", "l2"), ("b0", "b0", "b1"), sd, 0, "tall")
    ledge(c, -22, -13, 30, cols=("e0", "e1", "e2"))
    flowers(c, [(-8, 7.5, .8), (7, 40, 1.0), (13, 22, .7)])
    # the airliner, small and high, climbing away to the right
    wh = ["k0", "k1", "k2", "white", "white"]
    O, d = (40, 26, 130), (.86, .22, .43)
    P = lambda t, u=0, s=0: (O[0] + d[0] * t * 2.2 + s * .9, O[1] + d[1] * t * 2.2 + u * 2.2, O[2] + d[2] * t * 2.2 - s * 2.0)
    poly3(c, [P(-.1, .1, -.2), P(.9, .1, -.2), P(-.5, 1.1, -3.0), P(-.95, 1.1, -3.0)], "k1")
    c.tube(P(-2.5, .12), P(-1.3), .25, .75, wh); c.tube(P(-1.3), P(1.7), .75, .75, wh); c.tube(P(1.7), P(2.45, -.06), .75, .26, wh)
    poly3(c, [P(-2.5, .15), P(-1.6, .25), P(-2.2, 1.35), P(-2.65, 1.35)], lambda s, t, px: "red" if t > .6 else "white", -.4)
    poly3(c, [P(-.3, -.20, .2), P(1.1, -.16, .2), P(-1.0, -.95, 3.0), P(-1.6, -.95, 3.0)], "k2", -.5)
    B.draw_pads(a, c, PAD)
    B.pad_rims(a, "g0", "g1")
    blades(a, sx(-12), sx(84), lambda x: 70 + (x - sx(-12)) * .05, 15, .22, ("l0", "l1", "l2"), 17, 70)   # the tall grass bed by the path
    blades(a, sx(214), sx(252), 108, 14, -.3, ("l0", "l1", "l2"), 19, 22)
    a.glow |= {"red"}
    a.night.update(sky="1c2c58", sk2="2c4474", white="b4c4e4", gl1="f0d890", gl0="c8a868")
    return a


# ------------------------------------------------------------------ Route 307
def tr_route307():
    """North of Pinestamp: the path climbs to Mt. Batok's east side, where the old timbered tunnel goes into the
    grey granite, its rails running in. Map: data/maps/Route307 (warp to MtBatokEast)."""
    a = BArt(pal(SKY, GRASS, TREES, SAND, fr="e8784c", fp="fcc8a0",
                 k0="5c5864", k1="7c7880", k2="a09c9c", k3="c4c0b8", k4="e4e0d4", k="383448"))
    hz = 33
    a.bands([(0, "sky"), (20, "sk2")])
    cumulus(a, sx(40), 22, 34, 9, ["sk2", "white", "white"], 7)
    c = B.cam(a, 2.2, hz)
    pe, pp = B.pads(c)
    path = [(-1, -5), (-1, 18), (8, 28), (17, 38)]
    c.ground(0, meadow(path, 1.15, [(-11, 15, 4, 3), (12, 18, 3.4, 3), (-6, 32, 4, 3)], 4), 90)
    # the granite: rounded boulders heaped into a knoll on the right, the tunnel cut into its face
    tx, tz = 17.0, 41.0
    rocks = [(9, 45, 6, 5, 5), (16, 46, 7, 7, 6), (3, 47, 4.5, 4, 4), (23, 49, 7, 9, 7), (12, 52, 6, 9, 6), (28, 43, 4, 3.5, 4),
             (19, 40, 3, 2.4, 3), (0, 50, 4, 6, 4)]
    f = R3.union(*[R3.ball(x + 10.5, 0, z, rx, ry, rz) for x, z, rx, ry, rz in rocks])
    f = R3.cut(f, R3.tunnel(tx, tz - 2.5, 1.6, 3.4, 0, 12))
    top = lambda x, y, z, lit: ("l2" if lit else "l1") if noise(x * .6, z * .6, 3) > .45 else None
    R3.render(c, f, ["k0", "k0", "k1", "k2", "k3", "k4"], (2.2, 1.7, 2.2), 6, (-.6, .6, -.5), .3, top, .72, .4,
              far=90, near=10, rows=(0, 60), ambient=.08)
    # inside the tunnel: dark
    for y in range(H):
        for x in range(W):
            d = c.ray(x, y)
            if c.z[y][x] > 1e8 or c.z[y][x] < tz - 3:
                continue
            X, Y, Z = (c.pos[i] + d[i] * c.z[y][x] for i in range(3))
            if abs(X - tx) < 1.65 and Y < 3.5 and Z > tz - 2.0:
                a.set(x, y, "k")
    # the timber frame and the rails, from the Mt. Batok preview
    fz = tz - 2.6
    wood = ["b0", "b1", "s1"]
    for x in (tx - 1.65, tx + 1.65):
        c.box(x - .2, 0, fz - .2, x + .2, 3.4, fz + .2, lambda s, t, px: "b1", lambda s, t, px: "s1", lambda s, t, px: "b0")
    c.box(tx - 2.1, 3.25, fz - .25, tx + 2.1, 3.7, fz + .2, lambda s, t, px: "b1" if t > .1 else "b0", None, lambda s, t, px: "b0",
          lambda s, t, px: "s1")
    for z in [fz + 2 - k * .9 for k in range(16)]:
        if z < 18:
            break
        c.quad((tx - .75, .01, z), (1.5, 0, 0), (0, 0, .28), lambda s, t, px: "b1")
    for off in (-.45, .45):
        c.path([(tx + off, .06, fz + 2), (tx + off, .06, 22)], "k2")
    treeline(c, -50, 0, 44, 60, 22, (6, 8.5), 17, skip=lambda x, z: x > -3)
    for x, z, sd in ((-12, 22, 1), (-14, 25, 2), (-8, 30, 3), (3, 44, 4), (0.5, 46, 5)):
        tree(c, x, z, 6.2 + .8 * _h(sd, 1, 2), ("l0", "l1", "l2"), ("b0", "b0", "b1"), sd, 0, "tall")
    flowers(c, [(-7, 10, .9), (11, 27, .9), (-4.5, 23, .7)])
    B.draw_pads(a, c, PAD)
    B.pad_rims(a, "g0", "g1")
    corners(a, left=False, seed=8)
    a.night.update(sky="1c2c58", sk2="2c4474", white="b4c4e4")
    return a


# ------------------------------------------------------------------ Route 308
def tr_route308():
    """Pinestamp's crossroads: the road south to the Industrial Park crosses the one from Changu to Route 309, deep
    tall grass where Scyther hides, and the park's long grey warehouses beyond the trees. Map: data/maps/Route308."""
    a = BArt(pal(SKY, GRASS, TREES, SAND, fr="e8784c", fp="fcc8a0",
                 wh0="6c7088", wh1="9498ac", wh2="c0c4d0", wh3="e0e2ea", rf="a0a8b8", e0="7c5458", e1="a07470", e2="c09890"))
    hz = 30
    a.bands([(0, "sky"), (19, "sk2")])
    cumulus(a, sx(80), 21, 46, 11, ["sk2", "white", "white"], 12)
    c = B.cam(a, 4.6, hz)
    pe, pp = B.pads(c)
    roads = [(-60, 27), (60, 27)]
    north = [(1.5, 27), (1.5, 140)]
    m1, m2 = meadow(roads, 1.4, [(-12, 15, 6, 4), (-16, 38, 8, 4.5), (15, 15, 3, 2.5), (20, 38, 6, 4)], 5), meadow(north, 1.3, (), 5)

    def ground(x, z, px):
        q = m2(x, z, px) if z > 25 else None
        return q if q and q[0] == "s" else m1(x, z, px)
    c.ground(0, ground, 110)
    # the Industrial Park beyond the trees on the right: two long sheds, end on and side on
    def wall_(s, t, px):
        if t < .25:
            return "wh0"
        return "wh1" if (s / .45) % 1 < .18 else "wh2"

    def roof_(s, t, px):
        return "rf" if (s / .6) % 1 < .3 else "wh3"
    gable(c, 14, 51, 31, 61, 0, 3.2, 1.6, wall_, lambda s, t, px: "wh1", roof_)
    gable(c, 35, 49, 56, 59, 0, 3.4, 1.7, wall_, lambda s, t, px: "wh1", roof_)
    treeline(c, -80, 70, 56, 68, 54, (6, 8), 21, skip=lambda x, z: x > 12)
    treeline(c, 12, 90, 82, 90, 16, (5, 6.5), 22, shape="round")
    for x in (12.5, 33, 57.5):
        puff(c, (x, .5, 52 + .1 * x), 1.0, ("l0", "l1", "l2"), int(x), 1.4)
    for x, z, sd in ((-16, 44, 1), (-13.5, 45, 2), (-26, 28, 5)):
        tree(c, x, z, 6.2 + .8 * _h(sd, 1, 2), ("l0", "l1", "l2"), ("b0", "b0", "b1"), sd, 0, "tall")
    ledge(c, -24, -13, 33, cols=("e0", "e1", "e2"))
    flowers(c, [(8, 20, .9), (-6, 33, .8), (24, 32, .9)])
    B.draw_pads(a, c, PAD)
    B.pad_rims(a, "g0", "g1")
    corners(a, right=False, seed=5)
    a.night.update(sky="1c2c58", sk2="2c4474", white="b4c4e4")
    return a


# ------------------------------------------------------------------ Route 309
def rain_tree(c, x, z, h, ramp, trunk, seed=1):
    """Singapore's roadside rain tree, as the map draws it: a short, thick trunk and a broad, dense, domed crown
    of leaves, much wider than it is tall, its underside in shade."""
    c.tube((x, 0, z), (x, h * .30, z), h * .095, h * .075, trunk)
    for k in range(3):                                            # the thick limbs, just showing under the crown
        an = math.pi * (.2 + .3 * k) + .2 * (_h(k, 1, seed) - .5)
        c.tube((x, h * .26, z), (x + math.cos(an) * h * .34, h * .44, z - .05), h * .05, h * .035, trunk)
    W_, Hd, base = h * .78, h * .56, h * .38                      # half width, dome height, crown's foot
    pts = []
    for k in range(44):
        u = 2 * _h(k, 1, seed) - 1
        v = 2 * _h(k, 2, seed) - 1
        if u * u + v * v > 1:
            u, v = u * .7, v * .7
        top = math.sqrt(max(0, 1 - u * u - v * v * .5))
        t = .25 + .75 * _h(k, 3, seed)                            # from the skirt up to the dome's surface
        pts.append((x + u * W_, base + Hd * top * t + h * .06, z + v * W_ * .5))
    pts += [(x + W_ * (2 * q / 8 - 1) * .92, base + h * .02, z - W_ * .35) for q in range(9)]     # the low front edge
    pts += [(x + W_ * .45 * (2 * q / 4 - 1), base + Hd * .95, z) for q in range(5)]               # the crown's top
    for k, p in enumerate(sorted(pts, key=lambda q: -q[2])):
        puff(c, (p[0], p[1], p[2] - .1), h * (.20 + .05 * _h(k, 5, seed)), ramp, seed + k, 1.35)
    # shade the underside: the lowest band of leaves steps down a tone
    X0, Y0, Z0 = c.to((x, base + h * .12, z - W_ * .3))
    hw = int(W_ * c.f / Z0) + 2
    for xx in range(int(X0 - hw), int(X0 + hw) + 1):
        for yy in range(int(Y0) - 1, int(Y0) + int(h * .16 * c.f / Z0) + 2):
            if 0 <= xx < W and 0 <= yy < H and abs(c.z[yy][xx] - Z0) < W_ and c.a.get(xx, yy) in ramp[1:]:
                c.a.set(xx, yy, ramp[max(0, ramp.index(c.a.get(xx, yy)) - 1)] if (xx + yy) % 3 else ramp[0])


def tr_route309():
    """The long road east to Bura City: the road lined with wide rain trees, as Singapore's old roads are, tall
    grass either side and Bura's red roofs at the far end. Map: data/maps/Route309."""
    a = BArt(pal(SKY, GRASS, TREES, SAND, fr="e8784c", fp="fcc8a0", h0="8c3c34", h1="c05c44", h2="e08c64",
                 hw0="c8b8a4", hw1="ece0cc", wn="7c94b4"))
    hz = 33
    a.bands([(0, "sky"), (22, "sk2")])
    cumulus(a, sx(120), 18, 60, 9, ["sk2", "white", "white"], 21)
    yaw = -.52
    c = B.cam(a, 2.2, hz, yaw=yaw)
    pe, pp = B.pads(c)
    rx = -3.0
    road = [(rx, -5), (rx, 160)]
    c.ground(0, meadow(road, 1.3, [(rx - 9, 14, 3.5, 5), (rx - 10, 32, 4, 6), (rx + 9.5, 26, 2.5, 5)], 11, 999), 170)
    for k in range(16):                                           # more rain trees across the far fields
        x = -70 + 9 * k + 3 * _h(k, 1, 8)
        if abs(x - rx) < 24:
            continue
        rain_tree(c, x, 70 + 10 * _h(k, 2, 8), 5.0, ("l0", "l1", "l2"), ("b0", "b0", "b1"), 90 + k)
    # Bura City at the end: low houses with red hipped roofs
    for k, (x, z, w) in enumerate(((rx - 8, 98, 6), (rx + 4, 104, 7), (rx + 13, 96, 6), (rx - 17, 106, 6))):
        win = lambda s, t, px, w=w: "wn" if 1.0 < t < 2.0 and (s % 1.8) > .9 and .5 < s < w - .5 else "hw1" if t > .6 else "hw0"
        c.box(x, 0, z, x + w, 3.0, z + 5, win, lambda s, t, px: "hw1", lambda s, t, px: "hw0", None)
        poly3(c, [(x - .5, 3.0, z - .5), (x + w + .5, 3.0, z - .5), (x + w - 1.4, 5.0, z + 2.5), (x + 1.4, 5.0, z + 2.5)], "h1")
        poly3(c, [(x + w + .5, 3.0, z - .5), (x + w + .5, 3.0, z + 5.5), (x + w - 1.4, 5.0, z + 2.5)], "h0")
        poly3(c, [(x - .5, 3.0, z - .5), (x - .5, 3.0, z + 5.5), (x + 1.4, 5.0, z + 2.5)], "h2")
    # the rain trees, in a row down each side of the road
    for side in (-1, 1):
        for k in range(8):
            z = 14 + k * 10 + 2 * _h(k, side + 5, 4)
            x = rx + side * (6.5 + .6 * _h(k, 2, 4))
            X, Y, _ = c.to((x, 0, z))
            if off_pads(pe, pp, x, z, .6) or (Y > hz + 9 and X > sx(110) and side < 0) or (side > 0 and k > 0) or (side < 0 and k > 3):
                continue
            rain_tree(c, x, z, 5.5 + .8 * _h(k, 3, 4), ("l0", "l1", "l2"), ("b0", "b0", "b1"), k * 7 + side)
    for x, z, sd in ((rx - 13, 22, 61), (rx - 17, 34, 62), (rx + 13, 52, 63)):    # a few more along the fields
        X, Y, _ = c.to((x, 0, z))
        if not off_pads(pe, pp, x, z, .6) and not (Y > hz + 9 and X > sx(110)):
            rain_tree(c, x, z, 6.0, ("l0", "l1", "l2"), ("b0", "b0", "b1"), sd)
    flowers(c, [(rx - 3.2, 18, .8), (rx + 3.6, 34, .8), (rx - 3.5, 56, .9)])
    B.draw_pads(a, c, PAD)
    B.pad_rims(a, "g0", "g1")
    corners(a, left=False, seed=9)
    a.night["wn"] = "f0d890"
    a.glow |= {"wn"}
    a.night.update(sky="1c2c58", sk2="2c4474", white="b4c4e4")
    return a


# ------------------------------------------------------------------ Route 310
def tr_route310():
    """South from the East Tosa Reserve to Juran City: the long path through the thick trees, and over them Juran's
    glass towers round the red casino with its gold dome. Map: data/maps/Route310."""
    a = BArt(pal(SKY, GRASS, TREES, SAND, fr="e8784c", fp="fcc8a0",
                 gl0="5c7cb8", gl1="88a8d8", gl2="bcd0ec", cs0="8c2c34", cs1="c0443c", cs2="e07858", y0="c89838", y1="f0d070"))
    hz = 34
    a.bands([(0, "sky"), (23, "sk2")])
    cumulus(a, sx(40), 24, 40, 10, ["sk2", "white", "white"], 31)
    c = B.cam(a, 2.2, hz)
    pe, pp = B.pads(c)
    path = [(-2.0, -5), (-2.0, 40), (-3, 120)]
    c.ground(0, meadow(path, 1.0, [(-10, 16, 4, 6), (8, 30, 5, 6), (-8, 40, 4, 5)], 12), 110)
    # Juran City, far off to the right over the trees
    def glass(s, t, px):
        if (t / 1.1) % 1 < .3:
            return "gl0"
        return "gl2" if (s / 1.3) % 1 < .2 else "gl1"
    for x, z, w, h in ((14, 96, 6, 17), (36, 90, 7, 22), (46, 104, 6, 15), (6, 108, 5, 12)):
        c.box(x, 0, z, x + w, h, z + w, glass, None, lambda s, t, px: "gl0", lambda s, t, px: "gl2")
    cx, cz = 26, 84
    c.box(cx - 6, 0, cz, cx + 6, 7, cz + 8, lambda s, t, px: "y1" if 1.0 < t < 1.8 else "cs1" if (s / 1.2) % 1 > .2 else "cs0", None,
          lambda s, t, px: "cs0", lambda s, t, px: "cs2")
    c.box(cx - 4, 7, cz + 1.5, cx + 4, 11, cz + 6.5, lambda s, t, px: "cs1" if (s / 1.0) % 1 > .25 else "cs0", None,
          lambda s, t, px: "cs0", lambda s, t, px: "cs2")
    c.cyl(cx, cz + 4, 2.2, 11, lambda s: 11 + 2.6 * math.sqrt(max(0, 1 - s * s)),
          lambda s, y, px: "y1" if s < -.2 else "y0" if s < .6 else "cs0")
    c.tube((cx, 13.4, cz + 4), (cx, 14.6, cz + 4), .12, .12, ["y0", "y1"])
    # the thick trees along both sides
    treeline(c, -60, -6, 30, 70, 40, (6.5, 9), 23)
    treeline(c, 4, 70, 58, 72, 40, (4.2, 5.4), 24, shape="round")
    for x, z, sd in ((-11, 20, 1), (-13, 23, 2), (8.5, 44, 3)):
        tree(c, x, z, 6.5 + .8 * _h(sd, 1, 2), ("l0", "l1", "l2"), ("b0", "b0", "b1"), sd, 0, "tall")
    flowers(c, [(-6, 9, .8), (4, 24, .9), (-5, 28, .7)])
    B.draw_pads(a, c, PAD)
    B.pad_rims(a, "g0", "g1")
    corners(a, right=False, seed=11)
    a.glow |= {"y1"}
    a.night.update(sky="1c2c58", sk2="2c4474", white="b4c4e4", gl2="f0d890", gl1="5870a8", gl0="34446c")
    return a


# ------------------------------------------------------------------ Route 311
def tr_route311():
    """Between Wavebreak and Telok on the west coast: the path to the Damp Path's low brown hill and the dark cave
    into it, palms along the shore and the sea beyond. Map: data/maps/Route311_West and Route311_East."""
    a = BArt(pal(SKY, GRASS, TREES, SAND, fr="e8784c", fp="fcc8a0",
                 r0="6c5048", r1="94745c", k="3c3448",
                 w0="4c84c8", w1="7cace4", w2="b4d4f4"))
    del a.pal["fp"]
    hz = 33
    a.bands([(0, "sky"), (22, "sk2")])
    cumulus(a, sx(30), 26, 40, 10, ["sk2", "white", "white"], 41)
    c = B.cam(a, 2.2, hz)
    pe, pp = B.pads(c)
    path = [(-30, 17), (-5, 17), (-3, 25), (20, 25), (22, 42)]
    shore = lambda z: -16 - .25 * (z - 30) + 1.2 * math.sin(z / 3)

    def ground(x, z, px):
        e = x - shore(z)
        if e < 0 and z > 24:
            return None                                           # the sea
        if e < 1.6 and z > 22:
            return "s3" if noise(x, z, 3) > .5 else "s2"
        return meadow(path, 1.2, [(-9, 12, 4, 3), (16, 18, 4, 3), (-4, 34, 4, 3)], 13)(x, z, px)
    c.ground(0, ground, 5000)
    water(a, c, hz, ("w0", "w1", "w2"), {"white": "w2", "sk2": "w2"}, .78, 5)
    for y in range(hz, hz + 2):
        for x in range(W):
            if a.get(x, y) in ("w0", "w1"):
                a.set(x, y, "w2" if (x + y) % 3 else "w1")
    # the Damp Path's hill: a low brown mound, the cave mouth facing the path
    cx, cz = 23.0, 45
    f = R3.union(R3.ball(cx, -1, cz + 4, 9, 6, 6), R3.ball(cx + 9, -1, cz + 7, 8, 7.5, 6), R3.ball(cx - 7, -1, cz + 8, 6, 4.5, 5),
                 R3.ball(cx + 17, -1, cz + 2, 5, 4, 4))
    top = lambda x, y, z, lit: ("l2" if lit else "l1") if noise(x * .5, z * .5, 6) > .38 else None
    R3.render(c, f, ["r0", "r0", "r1", "s1", "s2", "s3"], (2.4, 1.8, 2.4), 8, (-.6, .6, -.5), .3, top, .62, .35,
              far=90, near=10, rows=(0, 60), ambient=.08)
    X, Y, Z = c.to((cx - .6, 0, cz - 1.1))
    m = a.cave([(X - 9, Y + 1), (X - 8, Y - 7), (X - 4, Y - 11), (X + 3, Y - 11), (X + 7, Y - 6), (X + 8, Y + 1)], "k", "r1")
    for x, z, h, l, sd in ((-14, 30, 6.0, .12, 1), (-17, 37, 6.6, -.06, 2), (-12.5, 46, 5.8, .1, 3), (22, 31, 5.6, -.14, 4)):
        palm(c, x, z, h, l, ("l0", "l1", "l2"), ("r0", "r1", "s1"), sd)
    for x, z, sd in ((-8, 36, 1), (2, 46, 2), (27, 40, 3)):
        tree(c, x, z, 6 + .8 * _h(sd, 1, 2), ("l0", "l1", "l2"), ("r0", "r0", "r1"), sd, 0, "tall")
    flowers(c, [(-9, 22, .9), (14, 29, .9), (5, 13, .7)], ("fr", "s3"))
    B.draw_pads(a, c, PAD)
    B.pad_rims(a, "g0", "g1")
    corners(a, left=False, seed=13)
    a.night.update(sky="1c2c58", sk2="2c4474", white="b4c4e4", w0="102448", w1="1c3864", w2="34548c")
    return a


# ------------------------------------------------------------------ Inka Seawall
def tr_inka_seawall():
    """Inka City's seawall promenade: pale paving, the railing and its lamps along the top of the wall, the sea out
    to the horizon, and the domed pavilion on the lawn among round hedges. Map: data/maps/InkaSeawall."""
    a = BArt(pal(SKY, p0="9c98a8", p1="cccad8", p2="e6e6ee", n0="34385c", n1="5c6488", lamp="fff0b0",
                 w0="4c68c8", w1="6c88d8", w2="a8c4ec", g0="2f7650", g1="48a068", g2="7cc488",
                 d0="a49c84", d1="d4d0b4", d2="f0eedc", fr="e8784c", fp="fcc8a0", l0="2c5c34", l1="3c8a3c", l2="7cbc5c"))
    hz = 34
    a.bands([(0, "sky"), (24, "sk2")])
    cumulus(a, sx(60), 29, 44, 11, ["sk2", "white", "white"], 51)
    cumulus(a, sx(170), 18, 24, 6, ["sk2", "white", "white"], 52)
    c = B.cam(a, 2.4, hz)
    pe, pp = B.pads(c)
    wall_z = lambda x: 38 - max(0, x - 8) * .55                    # the wall line, bending in on the right where the lawn is
    lawn = lambda x, z: x > 17 + .12 * (z - 20)

    def ground(x, z, px):
        if z > wall_z(x) and not lawn(x, z):
            return None                                           # the sea
        if lawn(x, z):
            if x < 18 + .12 * (z - 20):
                return "p0"
            return "g2" if fbm(x / 2, z / 2, 3) > .4 else "g1"
        u, v = (x / 1.2) % 1, (z / 1.2 + .5 * (int(x / 1.2) % 2)) % 1
        if px < .045 and (u < .05 or v < .05):
            return "p1"
        return "p1" if fbm(x / 2.5, z / 2.5, 4) > .76 else "p2"
    c.ground(0, ground, 160)
    water(a, c, hz, ("w0", "w1", "w2"), {"white": "w2", "sk2": "w2", "lamp": "w2"}, .80, 7)
    for y in range(hz, hz + 2):
        for x in range(W):
            if a.get(x, y) in ("w0", "w1"):
                a.set(x, y, "w2" if (x + y) % 3 else "w1")
    # a ship far out
    X, Y, _ = c.to((-30, 0, 160))
    a.rect(X, Y - 2, 12, 2, "n1"); a.rect(X + 2, Y - 4, 6, 2, "p1"); a.rect(X + 5, Y - 6, 2, 2, "n1")
    # the coping along the top of the wall, the railing and lamps
    pts = [(x, wall_z(x)) for x in range(-60, 18)]
    for (x0, z0), (x1, z1) in zip(pts, pts[1:]):
        c.quad((x0, 0, z0), (x1 - x0, 0, z1 - z0), (0, .35, 0), lambda s, t, px: "p0" if t < .12 else "p1")
        c.quad((x0, .35, z0), (x1 - x0, 0, z1 - z0), (0, 0, .5), lambda s, t, px: "p2")
    for k in range(-60, 18, 2):
        z = wall_z(k)
        c.tube((k, .35, z + .25), (k, 1.3, z + .25), .06, .06, ["n0", "n0", "n1"])
    for hh in (.85, 1.3):
        c.path([(x, hh, wall_z(x) + .25) for x in range(-60, 18)], "n1")
    for k in range(-56, 17, 8):
        z = wall_z(k) - .1
        c.tube((k, .35, z), (k, 3.0, z), .09, .08, ["n0", "n0", "n1"])
        c.box(k - .32, 2.95, z - .1, k + .32, 3.05, z + .1, lambda s, t, px: "n0", None, None, lambda s, t, px: "n0")
        X, Y, Z = c.to((k, 3.2, z))
        for q in a.ell(X, Y, 1.3, 1.6):
            c.put(q[0], q[1], Z - .05, "lamp")
        c.put(X - 1, Y - 1, Z - .06, "white")
    # the pavilion on the lawn: pale columns under a cream dome, round hedges and flower tubs about it
    PX, PZ = 25, 46
    for k in range(6):
        an = math.pi * 2 * k / 6 + .3
        c.tube((PX + 2.1 * math.cos(an), 0, PZ + 2.1 * math.sin(an)), (PX + 2.1 * math.cos(an), 2.6, PZ + 2.1 * math.sin(an)), .16, .16, ["d0", "d1", "d2"])
    c.cyl(PX, PZ, 2.6, 2.6, 3.0, lambda s, y, px: "d0" if s > .55 else "d1")
    c.cyl(PX, PZ, 2.4, 3.0, lambda s: 3.0 + 2.0 * math.sqrt(max(0, 1 - s * s)), lambda s, y, px: "d2" if s < -.25 else "d1" if s < .5 else "d0")
    c.tube((PX, 4.9, PZ), (PX, 5.6, PZ), .1, .1, ["d0", "d1"])
    for k in range(9):
        x, z = 19.5 + 1.5 * k * .9, 26 + k * 2.6
        if off_pads(pe, pp, x, z, .3):
            continue
        puff(c, (x, .5, z), .7, ("g0", "g1", "g2"), k, 1.3)
    for x, z, h, sd in ((30, 54, 7, 1), (34, 48, 6.5, 2), (21, 60, 7.5, 3), (37, 58, 7.2, 4)):
        tree(c, x, z, h, ("l0", "l1", "l2"), ("n0", "n0", "n1"), sd, 0, "tall")
    flowers(c, [(21.5, 32, .5), (24, 38, .5)], base="g0")
    B.draw_pads(a, c, ("p0", "p1", "p1", "p2", "p2"))
    B.pad_rims(a, "p0", "p1")
    a.glow |= {"lamp"}
    a.night.update(sky="1c2c58", sk2="2c4474", white="b4c4e4", w0="102448", w1="1c3864", w2="34548c")
    return a


SAT = dict(tr_route302=.30, tr_route303=.30, tr_route304=.30, tr_route305=.22, tr_route306=.28, tr_route307=.28, tr_route308=.30,
           tr_route309=.30, tr_route310=.30, tr_route311=.30, tr_inka_seawall=.26)

PLACES = [("tr_route302", "Route 302", tr_route302), ("tr_route303", "Route 303", tr_route303),
          ("tr_route304", "Route 304", tr_route304), ("tr_route305", "Route 305", tr_route305),
          ("tr_route306", "Route 306", tr_route306), ("tr_route307", "Route 307", tr_route307),
          ("tr_route308", "Route 308", tr_route308), ("tr_route309", "Route 309", tr_route309),
          ("tr_route310", "Route 310", tr_route310), ("tr_route311", "Route 311", tr_route311),
          ("tr_inka_seawall", "Inka Seawall", tr_inka_seawall)]

# Where each picture is used: region map sections (every outdoor map in them). Route 311's two maps share one.
WHERE = dict(tr_route302=["MAPSEC_ROUTE_302"], tr_route303=["MAPSEC_ROUTE_303"], tr_route304=["MAPSEC_ROUTE_304"],
             tr_route305=["MAPSEC_ROUTE_305"], tr_route306=["MAPSEC_ROUTE_306"], tr_route307=["MAPSEC_ROUTE_307"],
             tr_route308=["MAPSEC_ROUTE_308"], tr_route309=["MAPSEC_ROUTE_309"], tr_route310=["MAPSEC_ROUTE_310"],
             tr_route311=["MAPSEC_ROUTE_311"], tr_inka_seawall=["MAPSEC_INKA_SEAWALL"])
