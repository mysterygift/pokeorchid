"""Tosa's wild places and its two plants (V1): Kantu Falls, the three lakes, Moongrove Marsh, the five parts of the
Tosa Reserve, Quiet Cove and its sea cave, the Desalination Plant and the Senoko Power Plant grounds.

Each is drawn from its finished map in data/maps/ and the approved map preview where there is one, the way
scenes_v1 does it: the pads on open floor with the wall, water or trees set back behind them, the landmark up and
to the right round the enemy, and quieter than a preview so the Pokemon read.
"""
import math

import bbkit as B
from bbkit import BArt, H, W, _h, noise, sx
import rock3d as R3
from persp import blades
from scenes_v2 import cumulus, hip
from world import fbm, haze, poly3, puff, sun, tree, water
from scenes_v1 import falls, palm


# ------------------------------------------------------------------ shared pieces
def grass_patch(a, c, x0, x1, z, h, ramp, seed=1, lean=.15, dens=.55):
    """Tall grass standing on the ground at depth z, from x0 to x1 (world units), h high."""
    X0, Y, Z = c.to((x0, 0, z))
    X1 = c.to((x1, 0, z))[0]
    if X1 < 0 or X0 > W:
        return
    blades(a, X0, X1, Y - 3, h * c.f / Z, lean, ramp, seed, int(max(2, (X1 - X0) * dens)), max(1.2, 2.4 * 12 / Z))


def flowers(a, c, x, z, cols, seed=1, n=5, r=.5):
    for k in range(n):
        X, Y, Z = c.to((x + (r * 2) * (_h(k, 1, seed) - .5), 0, z + r * (_h(k, 2, seed) - .5)))
        s = max(1, int(round(.18 * c.f / Z)))
        a.rect(int(X), int(Y) - s, s, s, cols[k % len(cols)])
        if s == 1:
            a.set(int(X), int(Y), cols[-1])


def keep_off(pe, pp, x, z, g=.25):
    return pe.inside(x, z, g) or pp.inside(x, z, g)


def tree_row(c, n, x0, x1, z0, z1, h, ramp, trunk, seed, shape="tall", skip=None, y=0.0):
    for k in range(n):
        x = x0 + (x1 - x0) * (k + .5 * _h(k, 1, seed)) / n
        z = z0 + (z1 - z0) * _h(k, 2, seed)
        if skip and skip(x, z):
            continue
        tree(c, x, z, h * (.85 + .3 * _h(k, 3, seed)), ramp, trunk, k + seed, y, shape)


def meadow_floor(tones, path=None, path_tones=None, extra=None):
    """Grass with soft patches; path(x, z) -> distance from the path's middle, in path widths (< 1 on it)."""
    def paint(x, z, px):
        if extra:
            k = extra(x, z, px)
            if k is not False:
                return k
        if path:
            e = path(x, z)
            if e < 1:
                return path_tones[1] if noise(x * 1.3, z * .9, 9) > .62 else path_tones[0]
            if e < 1 + px * 1.6:
                return path_tones[2]
        k = 1.0 + 7 * px                                          # finer near us, broad further off
        n = fbm(x / k, z / (k * .7), 6)
        return tones[2] if n > .74 else tones[1] if n > .22 else tones[0]
    return paint


# ------------------------------------------------------------------ the lakes
def lake_scene(pal, isle_x, cliffs, pines, sky, mood, green_at=.6, hills=None):
    """A lake from its south shore: the near bank where the battle is, the round lake behind, the rock islet with
    the cave, and the cliffs and pines on the far side (data/maps/LakeIngat, LakeRasa, LakeTekad)."""
    a = BArt(pal)
    hz = 18
    a.bands(sky)
    c = B.cam(a, 3.6, hz, 150)
    pe, pp = B.pads(c)
    near = lambda x: 22.5 + 1.2 * math.sin(x / 3.1 + mood) + .6 * noise(x / 2, 1, 3) + max(0, abs(x) - 18) * .8
    ix, iz = isle_x, 38.0
    far_z = lambda x: 66 + 3 * math.sin(x / 9 + mood) - max(0, abs(x) - 40) * .3

    def land(x, z, px):
        e = z - near(x)
        q = math.hypot((x - ix) / 6.6, (z - iz) / 3.6) + .12 * (noise(x / 2, z / 2, 3) - .5)
        if q < 1:
            return "sand" if q > .80 else "g2" if noise(x, z, 6) > .45 else "g1"
        if z > far_z(x) - 1.6:
            return "sand" if z < far_z(x) - .5 else "g1"
        if e > 0:
            return None                                           # the lake
        if e > -1.1 - px * 1.5:
            return "sand" if e < -.25 else "sd"                   # beach, wet at the edge
        k = 1.0 + 7 * px
        n = fbm(x / k, z / (k * .7), 6)
        return "g2" if n > .74 else "g1" if n > .22 else "g0"
    c.ground(0, land, 140)
    rk = ["r0", "r0", "r1", "r1", "r2", "r3"]
    green = lambda x, y, z, lit: ("g2" if noise(x, z, 5) > .45 else "g1") if lit else "g0"
    (h1, h2, rise) = cliffs
    zf = lambda x: far_z(x) + .8
    R3.render(c, R3.union(R3.wall(zf, lambda x, z: h1 + rise * abs(x) / 10 + 1.0 * math.sin(x / 4 + mood)),
                          R3.wall(lambda x: zf(x) + 12, lambda x, z: h2 + rise * 1.6 * abs(x) / 10 + 1.4 * math.sin(x / 5 + 2))),
              rk, (5.0, 3.6, 5.0), 7, (-.6, .6, -.5), .5, green, green_at, .3, far=150, near=50, rows=(0, hz + 10), ambient=.14,
              haze=lambda col, t, x, y: FAR.get(col, col) if t > 76 else col)
    if hills:                                                     # low green hills over the far bank
        from scenes_v2 import mountain
        hf = lambda x, z: hills * (.55 + .45 * math.sin(x / 7 + mood) + .3 * noise(x / 4, z / 4, 3)) * max(0, min(1, (z - 70) / 10))
        mountain(a, hf, ["g0", "g1", "g1", "g2"], hz, c.f, 3.6, 70, 140, sx(120), hz + 1, light=(-.7, .45), step=.04,
                 keep=lambda x, y: c.z[y][x] > 1e8 and y < hz)
    adit = R3.tunnel(ix - .3, iz - 2.1, 1.0, 2.2, 0, 2.5)
    R3.render(c, R3.cut(R3.union(R3.ball(ix, 0, iz + .5, 3.6, 3.5, 2.3), R3.ball(ix + 2.6, 0, iz + .7, 2.1, 2.2, 1.6), R3.ball(ix - 2.7, 0, iz + .8, 1.9, 1.8, 1.5)), adit),
              rk, (2.4, 1.9, 2.4), 9, (-.6, .6, -.5), .3, green, .72, .25, far=iz + 9, near=iz - 7, ambient=.12,
              dark=lambda x, y, z: "c0" if adit(x, y, z) < .3 and z > iz - 2.0 else None)
    for x, z, h, s in pines:
        tree(c, x, z, h, ["g0", "g1", "g2"], ["r0", "r0", "r1"], s, 0, "tall")
    ref = dict(r0="w0", r1="w0", r2="w1", r3="w1", g0="w0", g1="w0", g2="w1", sand="w1", c0="w0", sd="w1")
    water(a, c, hz, ("w0", "w1", "white"), ref, .78, 10)
    return a, c, pe, pp


FAR = dict(r0="r1", r1="r2", r2="r2", g0="g1")                 # the far cliffs, one step paler in the haze


def lake_finish(a, c, pe, pp):
    B.draw_pads(a, c, ("sd", "sand", "g2", "s3", "white"))
    B.pad_rims(a, "g0", "sd")


FAR_PINES = [(-30, 68, 5.4, 7), (-17, 69, 6, 8), (-6, 70, 5.4, 9), (30, 68, 6, 11), (41, 67, 5.6, 12), (-42, 67, 6, 13), (12, 70, 5, 14)]


def tw_lake_ingat():
    """Uxie's lake below the high road, at noon: blue water, warm brown rock, the islet off to the right."""
    pal = dict(sky="8cc4f4", sk2="b8dcf8", white="ffffff", w0="5490cc", w1="94ccec",
               g0="509068", g1="80b864", g2="b8d870", sand="f4dca0", sd="d8bc80", s3="fcecc4",
               r0="986a60", r1="b88474", r2="d8a890", r3="f4d8bc", c0="48485c")
    a, c, pe, pp = lake_scene(pal, 23, (5.0, 9.5, .3), FAR_PINES + [(14, 16.5, 5.4, 1), (16.5, 21, 6, 2)], [(0, "sky"), (7, "sk2")], 0)
    lake_finish(a, c, pe, pp)
    grass_patch(a, c, -10, -4, 12, .9, ("g0", "g1", "g2"), 4, .3)
    grass_patch(a, c, 6.5, 9.5, 11.0, .8, ("g0", "g1", "g2"), 6, -.2)
    a.night.update(sky="1c2c58", sk2="2c4474", white="c4d0ec", w0="1c3060", w1="34548c")
    return a


def tw_lake_rasa():
    """Mesprit's lake at first light: a pink sky over still lilac water, low green hills, blossom on the bank."""
    pal = dict(sky="f4c0d0", sk2="fcdcd4", white="fffff4", w0="8c90d0", w1="ecb8d0",
               g0="5c9474", g1="88b878", g2="b8d48c", sand="f0d8a8", sd="d4b888", s3="fcecd0",
               r0="946870", r1="b48484", r2="d4a8a0", r3="f0d0c0", c0="50486c", p0="e48ca8")
    a, c, pe, pp = lake_scene(pal, 1.5, (2.4, 2.4, .2), [(x + 4, z, h, s + 20) for x, z, h, s in FAR_PINES], [(0, "sky"), (9, "sk2")], 2, .4, 7.0)
    sun(a, sx(214), 7, 5, "white", "sk2")
    for x, z, sd in ((12.5, 15, 5), (15.5, 19, 3)):              # blossom on the near bank
        tree(c, x, z, 5.0, ["r1", "p0", "white"], ["r0", "r0", "r1"], sd, 0, "round")
    lake_finish(a, c, pe, pp)
    grass_patch(a, c, -10, -5, 12, .8, ("g0", "g1", "g2"), 4, .3)
    a.night.update(sky="1c2450", sk2="2c3866", white="d0d4f0", w0="1c2c5c", w1="3c4c84", p0="8c6c94")
    return a


def tw_lake_tekad():
    """Azelf's lake out on the point, walled in by high grey-violet cliffs, boulders on the shore."""
    pal = dict(sky="8c9cd8", sk2="b4bce8", white="fffff4", w0="5870b4", w1="98acdc",
               g0="4c8484", g1="6ca48c", g2="98c49c", sand="d8ccc0", sd="b8aca4", s3="ece4dc",
               r0="78688c", r1="9484a0", r2="b4a4b8", r3="d8c8d4", c0="444468")
    a, c, pe, pp = lake_scene(pal, 26, (8.5, 14.0, 1.2), [(-24, 68, 5.4, 41), (35, 67, 5.6, 42)], [(0, "sky"), (5, "sk2")], 4)
    rocks = [(14.5, 18.5, 1.2), (16.4, 21.0, .8), (12.8, 21.5, .5)]
    R3.render(c, R3.union(*[R3.ball(x, .2 * r, z, r * 1.2, r * .9, r) for x, z, r in rocks]), ["r0", "r0", "r1", "r1", "r2", "r3"],
              (2.4, 2.0, 2.4), 5, (-.6, .6, -.5), .2, far=40, near=5, ambient=.1, shadows=False)
    lake_finish(a, c, pe, pp)
    grass_patch(a, c, -10, -4, 12, .9, ("g0", "g1", "g2"), 6, -.2)
    a.night.update(sky="181c48", sk2="282c5c", white="c8d0e8", w0="182858", w1="2c4480")
    return a


# ------------------------------------------------------------------ North Tosa Reserve
def tw_north_tosa_reserve():
    """The long sandy road north through the reserve: tall grass either side, a stone-edged pond, and the
    gatehouse to Timah at the far end of the road. Map: data/maps/NorthTosaReserve."""
    a = BArt(dict(sky="84bcf0", sk2="b4d8f8", white="ffffff",
                  g0="3c8058", g1="5ca060", g2="8cc46c", g3="b4dc84",
                  p0="d8bc84", p1="ecd49c", p2="b89c6c",
                  t0="5c4c44", t1="846a54",
                  w0="5c94d8", w1="9cccf0", k0="8c8494", k1="b8b0b8",
                  h0="c8a858", h1="ecd078", hw="e8e8e0", hb="7c90b8"))
    hz = 30
    a.bands([(0, "sky"), (18, "sk2")])
    cumulus(a, sx(196), 24, 40, 11, ["sk2", "white", "white"], 3)
    cumulus(a, sx(40), 17, 30, 7, ["sk2", "white", "white"], 9)
    c = B.cam(a, 2.6, hz, 150, x=-1.5)
    pe, pp = B.pads(c)
    road = lambda x, z: abs(x - 5.5 - .04 * z) / 1.7
    pond = lambda x, z: 11.5 < x < 17.5 and 28 < z < 33
    rim = lambda x, z: 11.1 < x < 17.9 and 27.6 < z < 33.4

    def extra(x, z, px):
        if pond(x, z):
            return None
        if rim(x, z):
            return "k1" if (x + z) % 1.0 < .8 else "k0"
        return False
    c.ground(0, meadow_floor(("g1", "g2", "g3"), road, ("p1", "p0", "p2"), extra), 160)
    water(a, c, hz, ("w0", "w1", "white"), dict(white="w1", sk2="w1", sky="w1"), .8, 6)
    # the gatehouse at the road's end: pale walls, a long golden roof, the doorway
    gx, gz = 5.5 + .04 * 56, 56.0
    c.quad((gx - 7, 0, gz), (14, 0, 0), (0, 3.2, 0), lambda s, t, px: "t0" if abs(s - 7) < .9 and t < 2.2 else "hb" if 1.2 < t < 2.2 and (s % 2.4) < 1.0 else "hw")
    c.quad((gx + 7, 0, gz), (0, 0, 6), (0, 3.2, 0), lambda s, t, px: "k1")
    hip(c, gx, gz + 3, 15.6, 7.4, 3.1, 11, 1.2, 6.0, lambda s, t, px, e, v: "h0" if (s % .7) < .22 else "h1",
        lambda s, t, px, e, v: "h0")
    # the woods: a wall of trees along the back, single trees nearer
    gr, tr = ("g0", "g1", "g2"), ("t0", "t0", "t1")
    tree_row(c, 26, -50, 60, 62, 70, 8.5, gr, tr, 3, skip=lambda x, z: abs(x - gx) < 9.5)
    for x, z, h, sd in ((-14, 34, 7.5, 21), (-9.5, 40, 7, 22), (-4, 46, 6.6, 28), (20, 40, 7.8, 23), (24.5, 34, 8.4, 24), (-21, 28, 8, 25), (17, 48, 7, 26)):
        tree(c, x, z, h, gr, tr, sd, 0, "tall")
    B.draw_pads(a, c, ("g0", "g1", "g2", "g3", "white"))
    B.pad_rims(a, "g0", "g1")
    for x0, x1, z, sd in ((-16, -6, 20, 1), (-12, -3, 13, 2), (-8, 1, 31, 3), (8.5, 12, 33, 4), (17, 24, 22, 5), (-2, 3, 42, 6)):
        grass_patch(a, c, x0, x1, z, 1.2, ("g0", "g1", "g2"), sd, .2)
    flowers(a, c, 10.5, 30, ("hw", "h1"), 2, 6, .7)
    a.night.update(sky="1c2c58", sk2="2c4474", white="c0cce8", hb="f0d888")
    a.glow |= {"hb"}
    return a


# ------------------------------------------------------------------ East Tosa Reserve
def tw_east_tosa_reserve():
    """The sunken meadow in the east of the reserve: a ring of low, rough stone walls with jump-down ledges,
    tall grass and flowers inside, pines over the wall. Maps: data/maps/EastTosaReserve, 2 and 3."""
    a = BArt(dict(sky="90c0ec", sk2="c0dcf4", white="ffffff",
                  g0="3c7c60", g1="58986c", g2="84bc74", g3="acd48c",
                  k0="5c5468", k1="7c7084", k2="9c90a0", k3="c0b4c0",
                  t0="54443c", t1="7c6450", e0="7c5c50", e1="a07c64",
                  f0="e0645c", f1="f8c0a0"))
    hz = 29
    a.bands([(0, "sky"), (16, "sk2")])
    cumulus(a, sx(150), 15, 34, 8, ["sk2", "white", "white"], 6)
    c = B.cam(a, 2.4, hz, 150)
    pe, pp = B.pads(c)
    c.ground(0, meadow_floor(("g1", "g2", "g3")), 160)
    # the wall: across the back, then swinging forward along the right
    zf = lambda x: 31 + 1.0 * math.sin(x / 3.3) + .5 * noise(x, 2, 5) - max(0, x - 16) * 1.3
    top = lambda x, z: 1.5 + .35 * math.sin(x / 1.7) + .25 * noise(x * 2, z, 4)
    mossy = lambda x, y, z, lit: ("g2" if noise(x * 2, z * 2, 5) > .5 else "g1") if lit else "g0"
    R3.render(c, R3.wall(zf, top), ["k0", "k0", "k1", "k1", "k2", "k3"], (1.4, 1.0, 1.4), 4, (-.6, .6, -.5), .3, mossy, .6, .3,
              far=90, near=12, rows=(0, 70), ambient=.12)
    # beyond the wall: the higher meadow and its pines
    gr, tr = ("g0", "g1", "g2"), ("t0", "t0", "t1")
    for k in range(22):
        x = -30 + 62 * k / 21 + 1.6 * (_h(k, 1, 3) - .5)
        z = 34.5 + 5 * _h(k, 2, 3) - max(0, x - 18) * 1.1
        tree(c, x, z, 7.5 + 3 * _h(k, 3, 3), gr, tr, k + 1, 0, "tall")
    tree_row(c, 20, -40, 50, 48, 54, 9, gr, tr, 8)
    # ledges: low earth banks across the meadow, inside the ring
    for x0, x1, z in ((-14, -6, 22), (14.5, 20.5, 25)):
        c.quad((x0, 0, z), (x1 - x0, 0, 0), (0, .4, 0), lambda s, t, px: "e1" if t > .26 else "e0")
        c.quad((x0, .4, z), (x1 - x0, 0, 0), (0, 0, .5), lambda s, t, px: "g2")
    B.draw_pads(a, c, ("g0", "g1", "g2", "g3", "white"))
    B.pad_rims(a, "g0", "g1")
    for x0, x1, z, sd in ((-14, -5, 16, 1), (-9, -2, 27, 2), (11.5, 16, 27.5, 3), (13, 17, 17, 4), (-16, -10, 26, 5)):
        grass_patch(a, c, x0, x1, z, 1.2, ("g0", "g1", "g2"), sd, .2)
    flowers(a, c, 6, 27.5, ("f0", "f1"), 3, 7, .8)
    flowers(a, c, -4, 19, ("f0", "f1"), 5, 5, .6)
    a.night.update(sky="1c2c58", sk2="2c4474", white="c0cce8")
    return a


# ------------------------------------------------------------------ South Tosa Reserve
def mesa_shape(x, y, z, steps):
    """A terraced rock hill: rounded blocks standing on one another (steps = [(cx, cz, rx, rz, top)])."""
    out = 9.0
    for cx, cz, rx, rz, tp in steps:
        d = math.hypot((x - cx) / rx, (z - cz) / rz) + .18 * (noise(x / 2.2, z / 2.2, int(tp * 7)) - .5)
        out = min(out, max((d - 1) * min(rx, rz) * .7, y - tp))
    return out


def tw_south_tosa_reserve_1():
    """The west of the South Reserve: the great sandstone hill in tiers on the right, stone cones on the grass,
    the river along the west side. Map: data/maps/SouthTosaReserve."""
    a = BArt(dict(sky="88c0f0", sk2="bcdcf8", white="ffffff",
                  g0="3c8058", g1="5ca064", g2="8cc470", g3="b4dc8c",
                  r0="8c5c5c", r1="b47c6c", r2="d49c84", r3="ecc0a4", r4="f8dcc4",
                  q0="7c5450", q1="a87868",
                  w0="4c7cc8", w1="84b4e8", t0="5c4c44", t1="846a54", st="f0ece4"))
    hz = 30
    a.bands([(0, "sky"), (18, "sk2")])
    cumulus(a, sx(60), 18, 40, 9, ["sk2", "white", "white"], 2)
    c = B.cam(a, 2.4, hz, 150)
    pe, pp = B.pads(c)
    river = lambda x, z: abs(x + 22 + .16 * z + 1.2 * math.sin(z / 4)) < 2.6
    track = lambda x, z: abs(x - 1.5 + .25 * (z - 14)) / .9 if z > 14 else 9

    def extra(x, z, px):
        if river(x, z):
            return None
        return False
    c.ground(0, meadow_floor(("g1", "g2", "g3"), track, ("g3", "g3", "g2"), extra), 160)
    water(a, c, hz, ("w0", "w1", "white"), dict(white="w1", sk2="w1"), .78, 5)
    # the hill: terraces climbing to the right and away
    steps = [(25, 47, 15, 12, 3.2), (28, 51, 12, 9, 6.4), (31, 55, 8.5, 6, 9.6), (33, 57, 4.5, 3.4, 12.0), (10, 52, 6, 5, 2.2)]
    grassy = lambda x, y, z, lit: ("r4" if noise(x * 1.4, z * 1.4, 3) > .55 else "r3") if lit else "r2"
    R3.render(c, lambda x, y, z: mesa_shape(x, y, z, steps), ["r0", "r0", "r1", "r1", "r2", "r3"], (2.6, 1.0, 2.6), 3, (-.6, .6, -.5), .25, grassy, .62, .2,
              far=110, near=14, rows=(0, 60), ambient=.12)

    # stone cones on the grass
    cones = [(7.5, 31, 1.0, 2.3), (-3, 36, .9, 2.0), (13.0, 29, .8, 1.7), (-8.5, 30, 1.0, 2.2), (3.5, 42, .8, 1.8)]
    R3.render(c, R3.union(*[R3.spire(x, z, r, h, 0, 1.4) for x, z, r, h in cones]), ["q0", "q0", "q0", "q1", "r1", "r2"],
              (1.2, 1.0, 1.2), 7, (-.6, .6, -.5), .15, far=70, near=10, small=0, ambient=.1, shadows=False)
    gr, tr = ("g0", "g1", "g2"), ("t0", "t0", "t1")
    tree_row(c, 22, -50, 12, 52, 58, 8.5, gr, tr, 4)
    for x, z, h, sd in ((-15, 30, 7.4, 31), (-11, 37, 7, 32), (-26, 40, 7.6, 33), (-4, 47, 7, 34)):
        tree(c, x, z, h, gr, tr, sd, 0, "tall")
    B.draw_pads(a, c, ("g0", "g1", "g2", "g3", "white"))
    B.pad_rims(a, "g0", "g1")
    for x0, x1, z, sd in ((-22, -11, 18, 1), (-8, -3, 25, 2), (14, 20, 17, 3)):
        grass_patch(a, c, x0, x1, z, .9, ("g0", "g1", "g2"), sd, .2)
    a.night.update(sky="1c2c58", sk2="2c4474", white="c0cce8", w0="1c3060", w1="34548c")
    return a


def wild_pond(cx, cz, rx, rz, seed):
    return lambda x, z: math.hypot((x - cx) / rx, (z - cz) / rz) + .3 * (noise(x / 1.6, z / 1.6, seed) - .5) < 1


def tw_south_tosa_reserve_2():
    """The long middle of the South Reserve: a worn green path running east and west across open meadow, wild
    ponds in the grass, and a wide sky. Map: data/maps/SouthTosaReserve2."""
    a = BArt(dict(sky="7cb8f0", sk2="a8d0f8", sk3="d0e8fc", white="ffffff",
                  g0="3c8058", g1="5aa062", g2="88c46e", g3="b0dc88",
                  w0="3c64b8", w1="6c9ce0", w2="a4d0f4", e0="5c7c58",
                  t0="5c4c44", t1="846a54", f0="f0d070"))
    hz = 25
    a.bands([(0, "sky"), (9, "sk2"), (19, "sk3")])
    cumulus(a, sx(196), 19, 46, 14, ["sk2", "sk3", "white"], 7)
    cumulus(a, sx(56), 20, 34, 8, ["sk2", "sk3", "white"], 11)
    c = B.cam(a, 3.4, hz, 150)
    pe, pp = B.pads(c)
    path = lambda x, z: abs(z - 25.5 - .05 * x - .4 * math.sin(x / 5)) / 1.3
    ponds = [wild_pond(26, 39, 20, 9.5, 3), wild_pond(-14, 40, 8, 3, 5)]

    def extra(x, z, px):
        for i, p in enumerate(ponds):
            if p(x, z):
                return None
        return False
    c.ground(0, meadow_floor(("g1", "g2", "g3"), path, ("g3", "g3", "g2"), extra), 200)
    water(a, c, hz, ("w0", "w1", "w2"), dict(white="w2", sk3="w2", sk2="w1", g3="w1"), .8, 5)
    for y in range(hz + 1, H):                                    # the ponds' near banks, a dark lip of earth
        for x in range(W):
            if a.get(x, y) in ("w0", "w1", "w2") and a.get(x, y + 1) in ("g1", "g2", "g3"):
                a.set(x, y, "e0")
    gr, tr = ("g0", "g1", "g2"), ("t0", "t0", "t1")
    tree_row(c, 30, -70, 80, 74, 84, 8, gr, tr, 5)
    for x, z, h, sd in ((31, 38, 7.2, 41), (-24, 34, 7.6, 42), (6, 56, 7, 43), (44, 60, 7.4, 44), (-6, 44, 6.4, 45)):
        tree(c, x, z, h, gr, tr, sd, 0, "tall")
    B.draw_pads(a, c, ("g0", "g1", "g2", "g3", "white"))
    B.pad_rims(a, "g0", "g1")
    for x0, x1, z, sd in ((-14, -5, 16, 1), (-10, 0, 29, 2), (13, 17, 15, 3), (-18, -10, 26, 6), (2, 6, 33, 7)):
        grass_patch(a, c, x0, x1, z, 1.2, ("g0", "g1", "g2"), sd, .2)
    flowers(a, c, -3, 21, ("f0", "white"), 9, 5, .6)
    a.night.update(sky="182850", sk2="203460", sk3="2c4470", white="b8c4e4", w0="14244c", w1="243c70", w2="34548c")
    return a


def tw_south_tosa_reserve_3():
    """The south-east of the Reserve on the way to Moongrove: two worn paths crossing in the grass, a pond in
    the corner of the cross, and the wood closing in. Maps: data/maps/SouthTosaReserve3 and 4."""
    a = BArt(dict(sky="98c4ec", sk2="c8dcf0", sk3="f4e4cc", white="fffcf4",
                  g0="4c7858", g1="70985a", g2="a0bc64", g3="ccd888",
                  w0="4470b8", w1="7ca8e0", w2="b4d8f0", e0="6c6c4c", p0="c4d498", p1="d8e4b0",
                  t0="5c4c44", t1="846a54", f0="f0a060", f1="fce0a0"))
    hz = 26
    a.bands([(0, "sky"), (10, "sk2"), (20, "sk3")])
    c = B.cam(a, 3.2, hz, 150, yaw=.12)
    pe, pp = B.pads(c)
    ns = lambda x, z: abs(x - 13.5 - .08 * z) / 1.1
    ew = lambda x, z: abs(z - 30 - .03 * x) / 1.1
    pond = wild_pond(4, 38, 5.6, 2.6, 9)

    def extra(x, z, px):
        if pond(x, z):
            return None
        return False
    c.ground(0, meadow_floor(("g1", "g2", "g3"), lambda x, z: min(ns(x, z), ew(x, z)) if z > 10 else 9, ("p0", "p1", "g3"), extra), 200)
    water(a, c, hz, ("w0", "w1", "w2"), dict(white="w2", sk3="w2", sk2="w1", g3="w1", g2="w1"), .8, 5)
    for y in range(hz + 1, H):
        for x in range(W):
            if a.get(x, y) in ("w0", "w1", "w2") and a.get(x, y + 1) in ("g1", "g2", "g3"):
                a.set(x, y, "e0")
    gr, tr = ("g0", "g1", "g2"), ("t0", "t0", "t1")
    # the wood: a wall of pines across the back, nearer to the left
    tree_row(c, 30, -50, 60, 44, 50, 8.5, gr, tr, 6, skip=lambda x, z: abs(x - 13.5 - .08 * z) < 2.6)
    for x, z, h, sd in ((-6, 40, 7.4, 51), (-14, 35, 8, 52), (23, 38, 7.4, 53), (30, 33, 7.8, 54), (-20, 30, 8, 55)):
        tree(c, x, z, h, gr, tr, sd, 0, "tall")
    B.draw_pads(a, c, ("g0", "g1", "g2", "g3", "white"))
    B.pad_rims(a, "g0", "g1")
    for x0, x1, z, sd in ((-14, -6, 18, 1), (-4, 4, 33, 2), (18, 24, 24, 3), (20, 26, 34, 4), (-12, -6, 28, 6)):
        grass_patch(a, c, x0, x1, z, 1.2, ("g0", "g1", "g2"), sd, .2)
    flowers(a, c, 9.5, 26, ("f0", "f1"), 13, 6, .7)
    a.night.update(sky="182850", sk2="203460", sk3="2c4470", white="b8c4e4", w0="14244c", w1="243c70", w2="34548c")
    return a


# ------------------------------------------------------------------ Kantu Falls
def cascade(a, c, x, z0, z1, w, y0, y1, seed, tones=("w0", "w1", "w2", "white")):
    """Water falling from a lip at (x, y1, z1) to a pool at (x, y0, z0): ropes of water, foam at the foot."""
    X0, Ya, Za = c.to((x - w / 2, y1, z1))
    X1 = c.to((x + w / 2, y1, z1))[0]
    Yb = c.to((x, y0, z0))[1]
    Z = (Za + c.to((x, y0, z0))[2]) / 2
    for y in range(int(Ya), int(Yb) + 1):
        t = max(0, (y - Ya) / max(1, Yb - Ya))
        l, r = X0 - 1.5 * t ** 1.5 + 1.4 * (noise(y / 5, 1, seed) - .5), X1 + 1.5 * t ** 1.5 + 1.4 * (noise(y / 5, 9, seed) - .5)
        for xx in range(int(l), int(r) + 1):
            u = (xx - l) / max(1, r - l)
            n = noise(u * (X1 - X0) / 2.2 + noise(y / 12, 2, seed), y / 30 + seed, seed) * .75 + noise(xx / 1.4, y / 7, seed + 4) * .25
            k = tones[3] if n > .58 else tones[2] if n > .40 else tones[1]
            if y < Ya + 2:
                k = tones[3]
            if u > .9 and t > .1:
                k = tones[1] if n > .45 else tones[0]
            c.put(xx, y, Z - 1, k)
    for i in range(int((X1 - X0) / 1.6) + 2):                     # foam where it lands
        px_ = X0 - 2 + (X1 - X0 + 4) * _h(i, 1, seed)
        rr = 1.4 + 2.2 * _h(i, 2, seed)
        for q in a.ell(px_, Yb - rr * .3, rr, rr * .7):
            c.put(q[0], q[1], Z - 1.2, tones[3] if _h(*q, seed) > .3 else tones[2])


def temple(c, cx, cz, s=1.0):
    """The blue-roofed temple on its islet, after the map preview: a stone platform, white walls, red doors,
    red pillars and lanterns, two hipped roofs with swept corners and a pale ridge."""
    P = lambda x, y, z: (cx + x * s, y * s, cz + z * s)
    stone = lambda s_, t, px: "white" if t > .42 * s else "sk2" if t > .1 * s else "w1"
    c.box(*P(-2.9, 0, -2.4), *P(2.9, .5, 2.4), stone, None, lambda s_, t, px: "w1" if t < .42 * s else "sk2", lambda s_, t, px: "sk2")

    def hall(s_, t, px):
        u = s_ / s
        if 1.35 < u < 2.65:
            return "r0" if abs(u - 2) < .06 else "red"
        if t / s > 1.25:
            return "pw2"
        return "pw"
    c.box(*P(-2, .5, -1.4), *P(2, 2.05, 1.5), hall, None, lambda s_, t, px: "pw2")
    for x in (-2.35, -1.05, 1.05, 2.35):
        c.cyl(*P(x, 0, -2.05)[::2], .14 * s, .5 * s, 2.05 * s, lambda q, y, px: "red" if q < .3 else "r0")
    for x in (-1.75, 1.72):
        c.sphere(P(x, 1.45, -2.2), .24 * s, ["red", "red", "lan", "lan"])

    def tiles(lit, mid, dk, n=.46):
        def p(s_, t, px, edge, v):
            if edge < px * 1.2 or t < px * .9:
                return "white"
            k = (s_ / s % n) / n
            return dk if k < .3 or t < px * 2 else lit if k > .72 else mid
        return p
    fr, sd = tiles("u2", "u1", "u0"), tiles("u1", "u1", "u0", .5)
    hip(c, cx, cz, 5.9 * s, 4.9 * s, 1.95 * s, 3.3 * s, 2.5 * s, 2.85 * s, fr, sd)
    c.box(*P(-1.6, 2.8, -1.2), *P(1.6, 3.15, 1.2), lambda s_, t, px: "r0" if .1 < (s_ / s % .55) < .42 else "white", None, lambda s_, t, px: "u0")
    hip(c, cx, cz, 4.2 * s, 3.3 * s, 3.1 * s, 2.3 * s, .5 * s, 4.25 * s, fr, sd)
    for w, d, y in ((5.9, 4.9, 1.95), (4.2, 3.3, 3.1)):
        for sx_ in (-1, 1):
            for sz in (-1, 1):
                if (sx_, sz) != (-1, 1):
                    c.path([P(sx_ * (w / 2 + .24), y + .3, sz * (d / 2 + .16)), P(sx_ * (w / 2 + .12), y + .1, sz * (d / 2 + .1)), P(sx_ * w / 2 * .93, y + .08, sz * d / 2 * .93)], "white")
    c.path([P(-1.5, 4.75, 0), P(-1.15, 4.36, 0), P(0, 4.28, 0), P(1.15, 4.36, 0), P(1.5, 4.75, 0)], "white", 2)


def tw_kantu_falls():
    """Kantu Falls from the meadow by the great pool: the cascade stepping down the red-brown terraces into the
    pool, the blue-roofed temple on its islet, green on every ledge. Map: data/maps/KantuFalls."""
    a = BArt(dict(sky="a4d0f8", sk2="d0e8fc", white="ffffff", w0="4c78c0", w1="6ca0e0", w2="a4d0f4",
                  r0="7c5c58", r1="9c7c70", r2="c09c88", r3="e0c4a4",
                  g0="3c8460", g1="62a462", g2="98cc70", g3="c0e090",
                  u0="3c5c9c", u1="5c80c4", u2="8cb0e4", pw="f4f0e4", pw2="d0ccc4",
                  red="cc4c44", lan="f08c5c"))
    hz = 24
    a.bands([(0, "sky"), (10, "sk2")])
    c = B.cam(a, 3.0, hz, 150)
    pe, pp = B.pads(c)
    near = lambda x: 23.5 + 1.3 * math.sin(x / 3 + 1) + .6 * noise(x / 2, 2, 4)
    IX, IZ = 21.0, 32.5
    isle = lambda x, z: math.hypot((x - IX) / 4.6, (z - IZ) / 2.4) + .1 * (noise(x, z, 5) - .5) < 1

    def land(x, z, px):
        if isle(x, z):
            return "g2" if noise(x, z, 3) > .5 else "g1"
        e = z - near(x)
        if e > 0:
            return None
        if e > -.5 - px:
            return "g0"
        k = 1.0 + 7 * px
        n = fbm(x / k, z / (k * .7), 6)
        return "g3" if n > .74 else "g2" if n > .22 else "g1"
    c.ground(0, land, 120)
    # the terraces: tiers of red-brown rock, the bay of the falls set back in each
    FX = 8.0
    bay = lambda x, d: d * math.exp(-((x - FX) / 5) ** 2)
    z1 = lambda x: 43 + 1.4 * math.sin(x / 2.6) + .8 * noise(x / 1.6, 1, 4) + bay(x, 1.6)
    z2 = lambda x: 50 + 1.6 * math.sin(x / 3.0 + 1) + bay(x, 2.0)
    z3 = lambda x: 58 + 1.8 * math.sin(x / 3.4 + 2) + bay(x, 2.2)
    t1, t2, t3 = (lambda x, z: 6.0 + .5 * math.sin(x / 2.1)), (lambda x, z: 11.5 + .6 * math.sin(x / 2.6 + 1)), (lambda x, z: 17.5 + .9 * math.sin(x / 2.2))
    grassy = lambda x, y, z, lit: ("g3" if noise(x * 1.5, z * .9, 5) > .5 else "g2") if lit else "g1"
    R3.render(c, R3.union(R3.wall(z1, t1), R3.wall(z2, t2), R3.wall(z3, t3)), ["r0", "r0", "r1", "r1", "r2", "r3"], (3.6, 2.6, 3.6), 6,
              (-.62, .62, -.48), .45, grassy, .55, .30, far=110, near=20, rows=(0, hz + 14), ambient=.14)
    gr, tr = ("g0", "g1", "g2"), ("r0", "r0", "r1")
    for zf, tp, n, sd in ((z2, t2, 9, 2), (z1, t1, 11, 3)):        # trees along each brow
        for k in range(n):
            x = -26 + 56 * k / n + 3 * _h(k, sd, 4)
            if abs(x - FX) < 5.5 or _h(k, sd, 9) < .35:
                continue
            z = zf(x) + 1.0
            tree(c, x, z, 3.6 + 1.4 * _h(k, sd, 6), gr, tr, k + sd * 20, tp(x, z) - .2, "tall")
    # the falls: the long drop into the pool, and the steps above it
    cascade(a, c, FX + .4, z3(FX) - .8, z3(FX) - .8, 2.0, t2(FX, 0), t3(FX, 0), 5)
    cascade(a, c, FX - .3, z2(FX) - .8, z2(FX) - .8, 3.0, t1(FX, 0), t2(FX, 0), 3)
    cascade(a, c, FX, z1(FX) - .9, z1(FX) - .9, 6.6, 0, t1(FX, 0), 8)
    water(a, c, hz, ("w0", "w1", "w2"), dict(white="w2", r2="w1", r3="w1", g2="w1", g3="w2", pw="w2", u2="w2"), .78, 8)
    X = c.to((FX, 0, z1(FX)))
    for y in range(hz, H):                                        # foam spreading on the pool from the foot of the falls
        for x in range(W):
            if a.get(x, y) in ("w0", "w1", "w2") and c.z[y][x] > 1e8:
                d = math.hypot((x - X[0]) / 30, (y - X[1]) / 4.0)
                if d < 1 and noise(x / 5, y / 1.3, 7) > .3 + d * .5:
                    a.set(x, y, "white" if d < .5 else "w2")
    temple(c, IX, IZ, 1.0)
    B.draw_pads(a, c, ("g0", "g1", "g2", "g3", "white"))
    B.pad_rims(a, "g0", "g1")
    grass_patch(a, c, -10, -4, 12, 1.0, ("g0", "g1", "g2"), 4, .3)
    grass_patch(a, c, 7.5, 10, 11.5, .9, ("g0", "g1", "g2"), 6, -.2)
    a.glow |= {"lan"}
    a.night.update(sky="1c2c58", sk2="2c4474", white="c4d0ec", w0="1c3060", w1="2c4880", w2="4c6ca4", lan="f8b070")
    return a


# ------------------------------------------------------------------ Moongrove Marsh
def mangrove(c, x, z, s, seed, tr, lv):
    """A mangrove on its stilt roots, standing in the water (after the Moongrove Marsh preview)."""
    R = lambda k: _h(k, 3, seed)
    lean = (R(1) - .5) * .8 * s
    base = 1.2 * s
    c.tube((x, base * .8, z), (x + lean * .5, 2.6 * s, z), .17 * s, .14 * s, tr)
    c.tube((x + lean * .5, 2.6 * s, z), (x + lean, 4.4 * s, z), .14 * s, .10 * s, tr)
    for k in range(9):                                            # stilt roots: out, over and down into the water
        side = -1 if k % 2 else 1
        reach = side * (.35 + 1.4 * R(k + 10)) * s
        y0 = base * (.75 + .75 * R(k + 30))
        dz = (R(k + 50) - .6) * .9 * s
        r = (.05 + .03 * R(k + 70)) * s
        pts = [(x + reach * math.sin(q / 7 * math.pi / 2) ** .8, (y0 + .1) * math.cos(q / 7 * math.pi / 2) ** .9 - .1, z + dz * q / 7) for q in range(8)]
        for p, q in zip(pts, pts[1:]):
            c.tube(p, q, r, r, tr)
    for k in range(8):
        t = (k - 3.5) / 3.5
        puff(c, (x + lean + t * 2.2 * s, (4.5 - .9 * t * t + .5 * R(k + 140)) * s, z - .03 * k), (.62 + .25 * R(k + 150)) * s, lv, seed + k, 1.4)


def tw_moongrove_marsh():
    """The marsh outside Moongrove: a grassy bank with tall grass, the still water behind it, mangroves on their
    stilt roots standing in it, mist drifting, light at the end of the channel. Map: data/maps/MoongroveMarsh."""
    a = BArt(dict(l0="fcfcec", l1="e8ecd0", ha="d0d8c0", hb="b0c0ac", hc="8ea498",
                  g0="4c6c58", g1="6a8a64", g2="90ac74", g3="b4c88c",
                  t0="5e5852", t1="80766a", t2="a89c88",
                  w0="4e6c68", w1="6c8c84", w2="98b0a2", m0="7c7458", m1="a09878"))
    hz = 30
    vx = sx(150)
    for y in range(H):                                            # the glow at the end of the channel
        for x in range(W):
            d = math.hypot((x - vx) / 1.4, (y - 24) * 1.1) + 8 * (noise(x / 13, y / 8, 3) - .5)
            for lim, k in ((12, "l0"), (26, "l1"), (50, "ha"), (999, "hb")):
                if d < lim or (d < lim + 3 and (x + y) % 2 and lim < 30):
                    a.set(x, y, k)
                    break
    c = B.cam(a, 2.2, hz, 150)
    pe, pp = B.pads(c)
    bank = lambda x: 24.5 + 1.2 * math.sin(x / 2.7) + .6 * noise(x / 2, 3, 3) - max(0, -x - 14) * .5

    def land(x, z, px):
        e = z - bank(x)
        if e > 0:
            return None
        if e > -.4 - px:
            return "m0"
        if e > -1.0 - px and noise(x * 2, z, 4) > .4:
            return "m1"
        k = 1.0 + 7 * px
        n = fbm(x / k, z / (k * .7), 6)
        return "g3" if n > .74 else "g2" if n > .22 else "g1"
    c.ground(0, land, 100)

    def tones(z):
        if z > 46:
            return ["hb", "hb", "ha"], ["hb", "hb", "ha"]
        if z > 36:
            return ["hc", "hc", "hb"], ["hc", "hc", "hb"]
        return ["g0", "g1", "g2"], ["t0", "t1", "t2"]
    lane = lambda z: 7 + .06 * z
    for i, z in enumerate((58, 51, 45, 40, 35.5, 31.5, 28)):
        for side in (-1, 1):
            j = _h(i, side + 4, 6)
            for k, off in enumerate((2.8 + 1.2 * j + .06 * z, 8.5 + 2.4 * j + .07 * z, 15 + 2 * j)):
                if side > 0 and k == 2:
                    continue
                lv, tr = tones(z)
                mangrove(c, lane(z) + side * off, z + .7 * k * side * j, 1.75 + .15 * _h(i, k, 2), i * 7 + side + k * 31 + 2, tr, lv)
    snap = [row[:] for row in a.b]
    water(a, c, hz, ("w0", "w1", "w2"), dict(l0="w2", l1="w2", ha="w2", hb="w1", hc="w1", g0="w0", g1="w0", g2="w1", t0="w0", t1="w0", t2="w1"), .82, 9)
    for y in range(hz, hz + 16):                                  # the bright path on the water, towards the light
        for x in range(W):
            if c.z[y][x] > 1e8 and abs(x - vx - 6 * (noise(1, y / 3, 5) - .5)) < 6 + (y - hz) * .9 and (x + y) % 2 == 0:
                a.set(x, y, "w2" if a.get(x, y) != "w2" else "ha")
    for cx, cy, rx, ry, sd in ((sx(40), 34, 50, 5, 1), (sx(150), 31, 40, 3.5, 2), (sx(230), 34, 44, 5, 3)):   # banks of mist on the water
        for y in range(int(cy - ry * 2), int(cy + ry * 2)):
            for x in range(int(cx - rx * 1.5), int(cx + rx * 1.5)):
                v = 1 - math.hypot((x - cx) / rx, (y - cy) / ry) + 1.4 * (noise(x / 13, y / 4.5, sd + 20) - .5)
                if (v > .6 or (v > .45 and (x + y) % 2)) and 0 <= x < W and c.z[min(H - 1, max(0, y))][x] > 30:
                    a.set(x, y, "ha")
    for k, (x, y, r) in enumerate(((sx(-6), -4, 16), (sx(20), -8, 14), (sx(232), -6, 15), (sx(250), 8, 11))):      # leaves close overhead
        puff(c, ((x - c.vx) * 2.5 / c.f, c.pos[1] - (y - c.vy) * 2.5 / c.f, 2.5), r * 2.5 / c.f, ("g0", "g1", "g2"), k + 60, 1.3)
    for x, y0, ln in ((sx(24), 4, 22), (sx(226), 6, 26), (sx(232), 8, 14)):
        for q in range(ln):
            a.set(x + round(1.3 * math.sin(q / 6 + x)), y0 + q, "g0" if q % 5 else "g1")
    B.draw_pads(a, c, ("g0", "g1", "g2", "g3", "l1"))
    B.pad_rims(a, "g0", "m0")
    for x0, x1, z, sd in ((-11, -4, 13, 1), (-9, -3, 21, 2), (10, 13.5, 20, 3), (8.5, 11, 12, 4)):
        grass_patch(a, c, x0, x1, z, 1.1, ("g0", "g1", "g2"), sd, .2)
    a.night.update(l0="c8d0d8", l1="a4b0bc", ha="7c8c9c", hb="5c6c80", hc="4c5c70", w2="5c7080")
    return a


# ------------------------------------------------------------------ Quiet Cove
def tw_quiet_cove():
    """The hidden beach: golden sand with beach towels laid out, purple-brown cliffs behind with the sea cave's
    mouth, autumn-gold trees along the cliff top, the sea opening to the right. Map: data/maps/QuietCove."""
    a = BArt(dict(sky="80bcf0", sk2="b4dcf8", white="ffffff",
                  w0="3c68c4", w1="6c9ce0", w2="a8d4f4",
                  s0="c8a464", s1="e0c080", s2="f0d89c", s3="fcecc0",
                  k0="54404c", k1="74586a", k2="987880", k3="c09ca0",
                  y0="9c8030", y1="c8ac40", y2="ecd468", t0="6c5040",
                  rd="d85c54", rd2="a8443c", c0="3c3444"))
    hz = 27
    a.bands([(0, "sky"), (14, "sk2")])
    cumulus(a, sx(224), 22, 30, 9, ["sk2", "white", "white"], 5)
    c = B.cam(a, 2.6, hz, 150)
    pe, pp = B.pads(c)
    shore = lambda z: 17 + .25 * z + 1.4 * math.sin(z / 3.1) + .6 * noise(z, 2, 3)
    cliff_z = lambda x: 34 + 1.2 * math.sin(x / 2.8) + .6 * noise(x / 1.4, 1, 5) + max(0, x - 10) ** 1.6 * .9

    def land(x, z, px):
        e = x - shore(z)
        if e > .3:
            return None
        if e > -.4 and noise(z * 1.6, x * .7, 4) > .3:
            return "white"
        if e > -1.3:
            return "s1" if noise(x * 1.4, z, 9) > .55 else "s0"
        k = 1.5 + 10 * px
        n = fbm(x / k, z / k, 7)
        return "s3" if n > .72 else "s2"
    c.ground(0, land, 120)
    cave = R3.tunnel(3.2, cliff_z(3.2) - 1.0, 1.2, 2.5, 0, 6)
    top = lambda x, z: 4.6 + .7 * math.sin(x / 2.3) + .4 * noise(x, z, 3) + max(0, -x - 8) * .25
    goldtop = lambda x, y, z, lit: ("s2" if noise(x, z, 5) > .5 else "s1") if lit else "s0"
    R3.render(c, R3.cut(R3.wall(cliff_z, top), cave), ["k0", "k0", "k1", "k1", "k2", "k3"], (2.6, 2.2, 2.6), 4, (-.6, .6, -.5), .35, goldtop, .6, .3,
              far=90, near=12, rows=(0, 60), ambient=.12, dark=lambda x, y, z: "c0" if cave(x, y, z) < .25 and z > cliff_z(3.2) - 1.2 else None)
    for k in range(15):                                           # golden trees along the cliff top
        x = -26 + 38 * k / 14 + 1.5 * _h(k, 1, 8)
        z = cliff_z(x) + 2 + 3 * _h(k, 2, 8)
        tree(c, x, z, 4.6 + 1.6 * _h(k, 3, 8), ("y0", "y1", "y2"), ("t0", "t0", "k1"), k + 4, top(x, z) - .3, "tall")
    rocks = [(30, 44, 1.2), (16, 52, 1.0), (40, 34, .9)]
    R3.render(c, R3.union(*[R3.spire(x, z, r, 2.2 * r, 0, 1.2) for x, z, r in rocks]), ["k0", "k0", "k1", "k1", "k2", "k3"],
              (1.4, 1.2, 1.4), 6, (-.6, .6, -.5), .15, far=90, near=10, small=0, ambient=.1, shadows=False)
    water(a, c, hz, ("w0", "w1", "w2"), dict(white="w2", sk2="w2", k2="w1", k3="w1"), .78, 8)
    for y in range(hz, hz + 2):                                   # the far line of the sea, hazy
        for x in range(W):
            if a.get(x, y) in ("w0", "w1") and c.z[y][x] > 1e8:
                a.set(x, y, "w2" if (x + y) % 3 else "w1")
    for x, z in ((14.5, 19), (-4.8, 22), (5.5, 29)):            # towels on the sand, pillows at the top
        if keep_off(pe, pp, x + .6, z + 1, .3):
            continue
        c.quad((x, .02, z), (1.8, 0, 0), (0, 0, 2.6), lambda s_, t, px: "white" if t > 2.0 and .15 < s_ < 1.55 else "rd2" if s_ > 1.6 or t < .14 else "rd")
    B.draw_pads(a, c, ("s0", "s1", "s2", "s3", "white"))
    B.pad_rims(a, "s0", "s1")
    a.night.update(sky="1c2c58", sk2="2c4474", white="c4d0ec", w0="102448", w1="1c3864", w2="34548c")
    return a


def tw_quiet_cove_sea_cave():
    """The sea cave behind Quiet Cove: a sandy floor between ledges of layered rock, a still sea pool, and
    daylight on the water through the way out. Map: data/maps/QuietCove_SeaCave. No night."""
    a = BArt(dict(k="4c4458", r0="6c6070", r1="8c7c84", r2="ac9c98", r3="ccbcac",
                  f0="9c8464", f1="b89c78", f2="d0b48c", f3="e4cca4",
                  w0="2c6c8c", w1="4c94b0", w2="8cc8d4", l0="c8ecf4", l1="f4fcff"))
    c = B.cam(a, 1.9, 46 - 11, 140)
    pe, pp = B.pads(c)

    def shape(x, y, z):
        n = noise(x * .7 + z * .5, y * 1.6 + z * .3, 5)          # layered rock: bands along y
        hall = (math.hypot((x - 2.5) / (16 - .1 * z), max(0, y - .6) / 5.2) - 1) * 2.4 + .45 * (n - .5)
        inner = max(hall, z - 46)
        return -max(inner, .1 * noise(x, z, 3) - y) * .6

    pools = [(-4.5, 30, 5.0, 2.4), (9.0, 41, 6.0, 3.6)]

    def flo(x, y, z, lit):
        if y > .7:
            return None
        if pe.inside(x, z, .05) or pp.inside(x, z, .05):
            return "f2"
        for px_, pz, rx, rz in pools:
            q = math.hypot((x - px_) / rx, (z - pz) / rz) + .2 * (noise(x * 1.5, z * 1.5, 5) - .5)
            if q < 1:
                s_ = noise(x * 2, z * 3, 4)
                return "w2" if s_ > .78 else "w1" if s_ > .45 else "w0"
            if q < 1.1:
                return "r1"
        n = fbm(x / 1.4, z / 1.4, 4)
        return "f3" if n > .68 else "f2" if n > .40 else "f1" if lit else "f0"
    dim = {"r3": "r2", "r2": "r1", "r1": "r0", "f3": "f2", "f2": "f1", "f1": "f0"}

    def hz_(col, t, x, y):
        if t > 48:
            return dim.get(col, col)
        return col
    R3.render(c, shape, ["r0", "r0", "r1", "r1", "r2", "r3"], (5.0, 1.3, 5.0), 8, (-.45, .4, -.8), .2, flo, .70, .30,
              far=90, near=1.2, floor=-3, shadows=False, ambient=.2, haze=hz_, crack=.05)
    mx, my = sx(172), 36                                          # the way out to the sea, in the back wall behind the enemy
    arch = lambda x, y: ((x - mx) / 30, (my - y) / 20)
    for y in range(H):
        for x in range(W):
            u, v = arch(x, y)
            r = math.hypot(u, max(0, v)) + .16 * (noise(x / 4, y / 4, 3) - .5)
            wall = a.get(x, y) in ("r0", "r1", "r2", "r3", "k")
            if v > -.02 and r < 1 and wall:
                a.set(x, y, "l1" if v > .38 else "l0" if v > .24 else "w2" if noise(x / 6, y * 1.7, 4) > .4 else "w1")
                c.z[y][x] = 200
            elif v > -.1 and r < 1.12 and wall and a.get(x, y) != "r3":
                a.set(x, y, "r3" if r < 1.06 or (x + y) % 2 else "r2")    # daylight catching the rim
    spots = [(-9.5, 17, .9), (15.5, 12, .8), (-8.5, 40, 1.1), (17, 30, 1.0)]
    f = R3.union(*[R3.ball(x, .25 * r, z, r * 1.2, r * .8, r) for x, z, r in spots if not keep_off(pe, pp, x, z)])
    R3.render(c, f, ["r0", "r0", "r1", "r1", "r2", "r3"], (2.6, 1.0, 2.6), 4, (-.4, .6, -.6), .12, far=60, near=3, small=.2, ambient=.1, shadows=False)
    B.draw_pads(a, c, ("r0", "f1", "f2", "f3", "l1"))
    B.pad_rims(a, "r0", "f0")
    a.floor_names = {"f0", "f1", "f2", "f3", "w0", "w1", "w2"}
    a.no_night = True
    return a


# ------------------------------------------------------------------ Desalination Plant
def tw_desalination_plant():
    """On the forecourt of the Desalination Plant: the brick boiler house with its two striped chimneys, the glass
    offices with the wave sign, the ribbed filter hall, pipes and the yellow truck. Map: data/maps/DesalinationPlant
    (the approved map preview's look)."""
    from scenes_sevii import plume
    a = BArt(dict(s1="8cbcec", s2="c0dcf4", white="fcfcf4", k="384060", c0="5c6480", c1="7c84a0", c2="a0a8c0", c3="d4d8e4",
                  b0="7c4440", b1="b46850", u0="5890c8", red="d04c4c", y="f0c850", lit="f8e090",
                  g0="3c7850", g1="6cb468", g2="a8dc84"))
    hz = 30
    a.bands([(0, "s1"), (20, "s2")])
    cumulus(a, sx(222), 20, 30, 9, ["s2", "white", "white"], 12)
    c = B.cam(a, 2.0, hz, 150, x=-2.5, z=-4)
    pe, pp = B.pads(c)
    Z = 30.0

    def ground(x, z, px):
        if z > Z + 4:
            return "g1"
        if x < -20.5 or x > 21.5:
            n = noise(x * 1.1, z * .7, 8)
            return "g2" if n > .62 else "g1" if n > .3 else "g0"
        if abs(x) < .14 and 4 < z < 22:                           # the line up the drive, and its arrows
            return "y"
        for az in (6.0, 14.0):
            t = (z - az) / 2.6
            if 0 < t < 1 and abs(x - 4.5) < (.17 if t < .52 else .62 * (1 - t) / .48):
                return "y"
        if -14.4 < x < -9.6 and Z - 4.2 < z < Z - .3 and (x + z * .7) % 1.1 < .5:      # keep clear, before the boiler house door
            return "y"
        if abs(x + 20.3) < .1 or abs(x - 21.3) < .1:
            return "c3"
        k = .5 + 4 * px                                           # worn patches, small near us
        return "c2" if noise(x / k, z / (k * .6), 3) > .80 else "c1"
    c.ground(0, ground, 120)
    for k in range(9):                                            # the wood beyond the fence
        for sg in (-1, 1):
            tree(c, sg * (23.5 + 2.6 * k) - 1.5, 30 + (k % 3) * 2.5, 8.0 + 1.5 * _h(k, sg, 4), ("g0", "g1", "g2"), ("k", "b0", "b0"), k + 20 * sg, 0, "tall")
    for sg in (-1, 1):                                            # the side fences
        for k in range(14):
            z = 4 + 2.2 * k
            x = -20.6 if sg < 0 else 21.6
            c.box(x - .06, 0, z, x + .06, 1.05, z + .1, lambda s_, t, px: "white" if t > .9 else "c2", None, lambda s_, t, px: "c2")
            c.path([(x, .95, z), (x, .95, z + 2.2)], "white")

    def brick(s_, t, px):
        if t > 5.35:
            return "c3" if t > 5.6 else "b0"
        x = s_ - 18
        if abs(x + 12.0) < .85 and t < 2.4:
            return "k"
        for wx in (-13.5, -10.5):
            if abs(x - wx) < .5 and 2.9 < t < 3.9:
                return "b0" if abs(x - wx) > .36 or t > 3.75 else "lit"
        if t % .74 < max(.16, px):
            return "b0"
        return "red" if t % .74 > .60 and noise(s_ * .7, int(t / .74), 4) > .45 else "b1"
    c.quad((-18, 0, Z), (11, 0, 0), (0, 5.9, 0), brick)
    c.quad((-18.2, 5.8, Z - .2), (11.3, 0, 0), (0, 4.6, 12), lambda s_, t, px: "b0" if s_ % .62 < .2 or t < .3 or t % 4.4 < .25 else "b1")

    def steel(s_, t, px):
        if t > 4.9:
            return "k" if t < 5.2 and s_ % 1.5 < .9 else "c1" if t < 5.3 else "u0"
        if 2.2 < s_ < 6.4 and t < 2.9:
            if t > 2.6:
                return "k" if s_ % .8 < .5 else "c2"
            if abs(s_ - 4.3) < .10 or s_ < 2.35 or s_ > 6.25:
                return "k"
            return "y" if t < .3 and (s_ + t) % .6 < .3 else "c1" if t % .6 < .14 else "white"
        return "c2" if s_ % .46 < .17 else "c3"
    c.quad((7.5, 0, Z), (12.2, 0, 0), (0, 5.6, 0), steel)
    c.quad((7.4, 5.5, Z - .25), (12.5, 0, 0), (0, 4.4, 12), lambda s_, t, px: "u0" if s_ % .9 < .42 or t < .25 else "s2" if s_ % .9 > .74 else "s1")
    c.quad((19.7, 0, Z), (0, 0, 12), (0, 5.6, 0), lambda s_, t, px: "c2" if s_ % .46 < .17 else "c1")
    X0, X1, F = -7.4, 7.4, Z - 2.2

    def base(s_, t, px):
        x = s_ - 7.4
        if t > 3.0:
            return "c3"
        if abs(x) < 1.0 and t < 2.5:
            if t > 2.1:
                return "y"
            return "c3" if abs(x) > .84 else "k" if abs(x) < .06 or t > 2.0 else "s2" if (x + t) % 1.1 < .4 else "u0"
        u = (abs(x) - 1.7) % 1.95
        if 1.7 < abs(x) < 7.3 and u < 1.35:
            if 1.95 < t < 2.3:
                return "y"
            if .95 < t < 1.95:
                return "k" if u < .1 or u > 1.25 or t < 1.05 else "lit" if (u + t) % .9 < .34 else "u0"
        return "y" if .5 < t < .75 else "c1"

    def glass(s_, t, px):
        x = s_ - 7.0
        if t > 6.15:
            return "white" if t > 6.4 else "c3"
        if abs(abs(x) - 2.45) < .22 or abs(x) > 6.8:
            return "c3" if (x + .22) % 4.9 < .25 else "c2"
        f = t % 2.05
        if f > 1.72:
            return "c3" if f > 1.84 else "c1"
        if (x + .1) % 1.08 < max(.11, px * .8):
            return "k"
        g = (x * .9 + t * .9 + 20) % 7.2
        return "white" if g < .8 else "s2" if g < 2.6 or f < .34 else "lit" if (int(x + 9) * 3 + int(t / 2.05)) % 5 == 0 else "u0"
    c.box(X0, 0, F, X1, 3.2, Z + 6, base, None, lambda s_, t, px: "c2" if t > 3 else "c1")
    c.quad((-7.0, 3.2, F + .35), (14.0, 0, 0), (0, 6.7, 0), glass)
    c.quad((7.0, 3.2, F + .35), (0, 0, Z + 6 - F), (0, 6.7, 0), lambda s_, t, px: "c3" if t > 6.15 else "c2" if t % 2.05 > 1.72 or s_ < .4 else "k" if s_ % 1.08 < .12 else "u0")
    for x in (-3.6, 3.6):                                         # dishes on the roof
        c.tube((x, 9.9, F + 3), (x, 10.8, F + 3), .12, .1, ["c1", "c2"])
        X, Y, d = c.to((x, 11.2, F + 3))
        a.fill(a.ell(X, Y, 4.4, 2.9), "c1"); a.fill(a.ell(X - .5, Y - .6, 3.6, 2.2), "c3")

    def sign(s_, t, px):                                          # two waves and a drop (a picture, no writing)
        if min(s_, 6.4 - s_, t, 2.0 - t) < .17:
            return "c2"
        x, y = s_ - 3.2, t - .78
        if abs(x) < .62:
            return "white" if math.hypot(x * .95, y) < .40 or (0 < y < .86 and abs(x) < .40 * (1 - y / .86)) else "k"
        if .85 < abs(x) < 2.85:
            for o in (-.18, .56):
                if abs(y - o - .16 * math.sin(abs(x) * 6.3)) < .15:
                    return "s2"
        return "k"
    c.quad((-3.2, 3.3, F - .45), (6.4, 0, 0), (0, 2.0, 0), sign)
    c.quad((-1.5, 2.5, F - .9), (3.0, 0, 0), (0, .45, 0), lambda s_, t, px: "y" if t > .12 else "b1")
    for x, top in ((-15.6, 12.6), (-9.2, 12.6)):                  # the chimneys
        c.cyl(x, Z - 2.0, 1.05, 0, .5, lambda q, y, px: "white" if y > .35 else "c2" if q < .4 else "c1", "c3")

        def stack(q, y, px):
            band = y % 4.4 > 2.2
            if y > 12.1:
                return "white" if q < -.2 else "c2" if q < .5 else "c1"
            return ("red" if q < .42 else "b0") if band else ("white" if q < .05 else "c3" if q < .5 else "c2" if q < .82 else "c1")
        c.cyl(x, Z - 2.0, .78, .5, top, stack)
        X, Y, _ = c.to((x, top, Z - 2.0))
        plume(a, X, Y - 1, 16, 2.0, .2, ("c2", "c3", "white"), int(-x) + 3)
    for x in (13.6, 15.6):                                        # pipes from the hall, along the forecourt's edge
        c.tube((x, .55, Z - .3), (x + 1.4, .55, 6), .42, .42, ["k", "c1", "c2", "c3", "white", "white"])
    tx, tz = 9.0, 26.0                                            # the yellow truck by the hall's shutters
    c.box(tx, .5, tz, tx + 5.2, 1.15, tz + 1.8, lambda s_, t, px: "b1" if t < .14 else "y", lambda s_, t, px: "y", None)
    c.box(tx + 1.8, 1.15, tz, tx + 5.2, 2.3, tz + 1.8, lambda s_, t, px: "c3" if t > .98 or s_ < .12 or s_ > 3.28 else "c1" if s_ % .5 < .14 else "k", lambda s_, t, px: "c3")
    c.box(tx, 1.15, tz, tx + 1.6, 2.5, tz + 1.8, lambda s_, t, px: "s2" if .2 < t < .95 and .2 < s_ < 1.4 else "white", lambda s_, t, px: "s1" if .2 < t < .95 else "white")
    for x in (tx + 1.0, tx + 4.1):
        X, Y, d = c.to((x, .48, tz - .05)); a.fill(a.ell(X, Y, 2.4, 2.4), "k"); a.fill(a.ell(X, Y, .9, .9), "c2")
    for x, z, k in ((-7.6, 25.6, "u0"), (-7.6, 24.3, "u0"), (-7.5, 23.0, "red"), (6.6, 26.4, "red")):     # drums
        c.cyl(x, z, .5, 0, 1.25, lambda q, y, px, k=k: "k" if abs(y % .45 - .04) < .05 or q > .8 else "white" if abs(q + .45) < .14 else k, k)
    B.draw_pads(a, c, ("k", "c1", "c2", "c3", "white"))
    B.pad_rims(a, "c0", "k")
    blades(a, sx(-8), sx(30), 114, 12, lambda x: .4 - x / 80, ["g0", "g1", "g2"], 5, 26)
    a.glow |= {"lit"}
    a.night.update(s1="1c2c58", s2="2c4474", white="c4d0ec", lit="f8d880")
    return a


# ------------------------------------------------------------------ Power Plant
def anemometer(c, x, z, h):
    """A weather mast: a white pole, three cups spinning on top, a vane with its red tail."""
    c.tube((x, 0, z), (x, h, z), .07, .06, ["t1", "t2", "white"])
    c.box(x - .18, h * .55, z - .1, x + .18, h * .55 + .32, z + .1, lambda s_, t, px: "red" if .1 < t < .2 else "white", None, lambda s_, t, px: "t2")
    for k in range(3):
        an = k * 2.1 + .4
        p = (x + .42 * math.cos(an), h + .05, z + .42 * math.sin(an))
        c.path([(x, h + .05, z), p], "k")
        c.sphere(p, .1, ["red", "red", "white"])
    c.path([(x - .7, h + .38, z), (x + .45, h + .38, z)], "k")
    c.quad((x - .78, h + .22, z), (.3, 0, 0), (0, .3, 0), lambda s_, t, px: "red")


def tw_power_plant():
    """In the Senoko Power Plant's yard: the striped towers, tanks and transformers, an anemometer mast by the
    quay, a wind turbine on the headland and more out at sea. Map: data/maps/PowerPlant."""
    a = BArt(dict(s1="8cc0f0", s2="bce0f8", white="fcfcf8", t2="ccd4e4", t1="8c98b4", t0="6c7490", k="3c4464",
                  sea="4c74c4", sea2="78a8e0", sea3="b0d4f4", g0="3c7850", g1="70b860", g2="b0dc78",
                  red="e0644c", y="f4cc48", b1="a87c68", lit="f8e098"))
    hz = 29
    a.bands([(0, "s1"), (18, "s2")])
    cumulus(a, sx(70), 20, 40, 10, ["s2", "white", "white"], 11)
    c = B.cam(a, 2.2, hz, 150)
    pe, pp = B.pads(c)
    Q = lambda z: 13.5 + .12 * z                                  # the quay's edge on the right
    cape = lambda x, z: x > 22 and z > 34 + .3 * (x - 22) and z < 52

    def land(x, z, px):
        if cape(x, z):
            n = noise(x * 1.2, z * .8, 8)
            return "g2" if n > .6 else "g1" if n > .3 else "g0"
        if x > Q(z):
            return None
        if x > Q(z) - .35:
            return "white"
        if z > 52:
            return "g1"
        if abs(z - 30.5) < .12 and x < Q(z) - 1:
            return "y"
        if 4 < x < 8 and 18 < z < 24 and (x + z * .7) % 1.1 < .5:
            return "y"
        k = .5 + 4 * px
        return "t0" if noise(x / k, z / (k * .6), 3) > .80 else "t1"
    c.ground(0, land, 140)

    def towers(cx, cz, s):
        def skin(hh):
            def p(q, y, px):
                if y > hh - .42 * s:
                    return "white" if q < .35 else "t2"
                lit = int((q + 1) * 1.5) < 2
                v = (y / s) % 2.3
                if v < .55:
                    return "t1" if lit else "k"
                if v < .62 or 1.36 < v < 1.44:
                    return "k"
                if v < 1.36:
                    return "y" if lit else "b1"
                if v < 1.80:
                    return "sea" if lit else "k"
                return "sea2" if v < 1.98 else "t1" if lit else "k"
            return p
        for dx, dz, r, hh in ((-2.9, .9, 1.75, 4.9), (2.9, .9, 1.75, 4.9), (0, 0, 1.85, 7.2)):
            c.cyl(cx + dx * s, cz + dz * s, r * s, 0, hh * s, skin(hh * s))
            c.cyl(cx + dx * s, cz + dz * s, .75 * s, hh * s, (hh + .42) * s, lambda q, y, px: "white" if q < -.2 else "t2" if q < .5 else "t1")
        c.quad((cx - .6 * s, 0, cz - 1.9 * s), (1.2 * s, 0, 0), (0, 2.3 * s, 0), lambda u, t, px: "k" if t > 1.5 * s or min(u, 1.2 * s - u) < .14 * s else "lit" if t > .5 * s else "white")
    towers(1.5, 46, 1.25)
    for x, z, n in ((-17.5, 42, 0), (-13.2, 39.5, 1), (-21.5, 47, 0)):    # storage tanks
        def tank(q, y, px, n=n):
            if y > 5.1:
                return "white" if q < .3 else "t2"
            if 3.2 < y < 4.2:
                return ("sea2" if n else "red") if q < .5 else ("sea" if n else "b1")
            return "t1" if y % 1.3 < px * 1.1 and y > .4 else "white" if q < -.2 else "t2" if q < .55 else "t1"
        c.cyl(x, z, 2.0, 0, 5.4, tank)
    x0, z0 = -9.0, 33.0                                           # a shed
    c.quad((x0, 0, z0), (5.0, 0, 0), (0, 2.3, 0), lambda s_, t, px: "k" if 1.6 < s_ < 2.8 and t < 1.6 else "k" if t > 2.2 else "t1" if t % .42 < .14 else "t2")
    c.quad((x0 - .2, 2.2, z0 - .2), (5.4, 0, 0), (0, 1.5, 3), lambda s_, t, px: "white" if t > 2.5 else "k" if t < .12 else "t1" if s_ % .5 < .18 else "t2")
    c.quad((x0 + 5.0, 0, z0), (0, 0, 4), (0, 2.3, 0), lambda s_, t, px: "t1")
    caps = []
    for x, z in ((8.5, 34.5), (11.2, 34.5)):                      # transformers with their orange insulators
        c.cyl(x, z, .95, 0, 1.75, lambda q, y, px: "k" if y < .2 else "y" if abs(q) < .22 and .4 < y < .95 else "white" if q < -.1 else "t2" if q < .6 else "t1", "white")
        for dx in (-.55, 0, .55):
            c.cyl(x + dx, z, .20, 1.75, 3.3, lambda q, y, px: "b1" if y % .42 < .14 or q > .5 else "red", "red")
            caps.append((x + dx, 3.3, z))
    for p, q in zip(caps[:3], caps[3:]):
        c.path([(p[0] + (q[0] - p[0]) * t / 6, p[1] - .5 * math.sin(math.pi * t / 6), p[2]) for t in range(7)], "k")

    def turbine(x, z, h, phase, blade, sea=False, s=1.0, ax=(-.50, -.866)):
        far = z > 60
        gy = 0
        if sea:
            c.cyl(x, z, .62 * s, 0, 1.6 * s, lambda q, y, px: "y" if q < .4 else "b1")
            gy = 1.6 * s
        else:
            c.cyl(x, z, 1.15 * s, 0, .45, lambda q, y, px: "white" if q < -.3 else "t2" if q < .4 else "t1", "t2")
        X, _, zz = c.to((x, 0, z))
        for y in range(H):
            wy = c.pos[1] - (y + .5 - c.vy) / c.f * z - gy
            if 0 <= wy <= h:
                hw = (.62 + (.30 - .62) * wy / h) * s / z * c.f
                if hw < 1:
                    c.put(X, y, z, "white"); c.put(X + 1, y, z, "t1")
                    continue
                for xx in range(int(X - hw), int(X + hw) + 1):
                    q = (xx + .5 - X) / hw
                    c.put(xx, y, z, "t1" if q > .62 else "white" if q < .0 else "t2")
        hy = gy + h + .2 * s
        hub = (x + ax[0] * .95 * s, hy, z + ax[1] * .95 * s)
        c.tube((x - ax[0] * 1.5 * s, hy + .1 * s, z - ax[1] * 1.5 * s), hub, .52 * s, .48 * s, ["t1", "t1", "t2", "white", "white"])
        e1 = (-ax[1], ax[0])
        for k in range(3):
            an = phase + k * 2 * math.pi / 3
            up, sd = math.cos(an), math.sin(an)
            n = int(blade / z * c.f * 2.2) + 2
            for i in range(n):
                t = i / n
                ch = s * (.26 + .70 * min(1, t * 7)) * (1 - t) ** .75 + .03
                m = int(ch / z * c.f * 2.2) + 1
                for j in range(m + 1):
                    q = j / m
                    off = (q - .3) * ch
                    u_, v_ = t * blade * sd + off * up, t * blade * up - off * sd
                    Xb, Yb, Zb = c.to((hub[0] + e1[0] * u_, hub[1] + v_, hub[2] + e1[1] * u_))
                    shade = (sd < -.1) == (q > .5)
                    col = "white" if not shade else "t2" if .14 < q < .86 else "t1"
                    if .62 < t < .74 or t > .88:
                        col = "red" if not shade or far else "b1"
                    c.put(Xb, Yb, Zb - .2, col)
        c.tube(hub, (hub[0] + ax[0] * .6 * s, hy, hub[2] + ax[1] * .6 * s), .46 * s, .12 * s, ["t1", "t2", "white", "white"])
    for x, z, ph in ((40, 90, .2), (52, 70, 1.25), (30, 110, .7)):
        turbine(x, z, 8.6, ph, 5.6, True, 1.25)
    turbine(27, 44, 8.0, .62, 6.0, False, 1.15)
    for x, z in ((25, 39), (30, 47), (23.5, 47)):                 # scrub on the headland
        puff(c, (x, .3, z), .7, ("g0", "g1", "g2"), int(x * 5), 1.4)
    for k in range(9):                                            # woods behind the yard
        tree(c, -30 + 5 * k, 58, 7.6 + 1.5 * _h(k, 2, 4), ("g0", "g1", "g2"), ("k", "k", "b1"), k + 7, 0, "tall")
    water(a, c, hz, ("sea", "sea2", "sea3"), {"white": "sea2", "t2": "sea2", "s2": "sea3"}, .76, 8)
    for x in range(W):                                            # the quay's face, where the yard meets the sea
        for y in range(hz, H):
            if a.get(x, y) == "white" and a.get(x, y + 1) in ("sea", "sea2", "sea3"):
                a.set(x, y + 1, "k"); a.set(x, y + 2, "t0")
                break
    anemometer(c, 13.2, 26.0, 3.4)
    anemometer(c, 14.6, 33.0, 3.0)
    B.draw_pads(a, c, ("k", "t0", "t1", "t2", "white"))
    B.pad_rims(a, "k", "t0")
    a.glow |= {"lit"}
    a.night.update(s1="1c2c58", s2="2c4474", white="c4d0ec", sea="102448", sea2="1c3864", sea3="34548c", lit="f8d880")
    return a


PLACES = [("tw_lake_ingat", "Lake Ingat", tw_lake_ingat), ("tw_lake_rasa", "Lake Rasa", tw_lake_rasa),
          ("tw_lake_tekad", "Lake Tekad", tw_lake_tekad), ("tw_north_tosa_reserve", "North Tosa Reserve", tw_north_tosa_reserve),
          ("tw_east_tosa_reserve", "East Tosa Reserve", tw_east_tosa_reserve),
          ("tw_south_tosa_reserve_1", "South Tosa Reserve 1", tw_south_tosa_reserve_1),
          ("tw_south_tosa_reserve_2", "South Tosa Reserve 2", tw_south_tosa_reserve_2),
          ("tw_south_tosa_reserve_3", "South Tosa Reserve 3", tw_south_tosa_reserve_3),
          ("tw_kantu_falls", "Kantu Falls", tw_kantu_falls), ("tw_moongrove_marsh", "Moongrove Marsh", tw_moongrove_marsh),
          ("tw_quiet_cove", "Quiet Cove", tw_quiet_cove), ("tw_quiet_cove_sea_cave", "Quiet Cove Sea Cave", tw_quiet_cove_sea_cave),
          ("tw_desalination_plant", "Desalination Plant", tw_desalination_plant), ("tw_power_plant", "Senoko Power Plant", tw_power_plant)]

WHERE = dict(tw_lake_ingat=["MAPSEC_LAKE_INGAT"], tw_lake_rasa=["MAPSEC_LAKE_RASA"], tw_lake_tekad=["MAPSEC_LAKE_TEKAD"],
             tw_north_tosa_reserve=["MAPSEC_NORTH_TOSA_RESERVE"], tw_east_tosa_reserve=["MAPSEC_EAST_TOSA_RESERVE"],
             tw_south_tosa_reserve_1=["MAPSEC_SOUTH_TOSA_RESERVE_1"], tw_south_tosa_reserve_2=["MAPSEC_SOUTH_TOSA_RESERVE_2"],
             tw_south_tosa_reserve_3=["MAPSEC_SOUTH_TOSA_RESERVE_3"], tw_kantu_falls=["MAPSEC_KANTU_FALLS"],
             tw_moongrove_marsh=["MAPSEC_MOONGROVE_MARSH"], tw_quiet_cove=["MAPSEC_QUIET_COVE"],
             tw_quiet_cove_sea_cave=["MAP_QUIET_COVE_SEA_CAVE"], tw_desalination_plant=["MAPSEC_DESALINATION_PLANT"],
             tw_power_plant=["MAPSEC_TOSA_POWER_PLANT"])
