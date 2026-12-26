"""First pass (V1): six places, each drawn from its finished map.

Every scene keeps the floor open where the two pads sit, puts its landmark up and to the right (around the
enemy, clear of the enemy's healthbox on the left), and stays quieter than a map preview so the Pokemon read.
"""
import math

import bbkit as B
from bbkit import BArt, H, W, _h, noise, sx
import rock3d as R3
from persp import blades
from scenes_v2 import cumulus, mountain
from world import cavern, fbm, haze, poly3, puff, slab, sun, tree, water
from scenes_home import roof, sheet


def far_range(a, hz, tones, peaks, light=(.8, .34), cam=1.0, y1=None):
    """Distant mountains, as in the Tiksi previews, centred on the battle picture."""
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
    mountain(a, hf, tones, hz, 110, cam, 6, 24, sx(120), y1 or hz + 2, light=light, step=.03, keep=lambda x, y: y < hz + 1)


def dunes(c, hf, paint, far=70, near=2.5, rows=(0, H), keep=None):
    """Smooth sand: paint(x, y, z, shade) where shade runs 0 (lee) to 1 (facing the sun)."""
    def top(x, y, z, lit):
        if keep and not keep(x, z):
            return None
        e = .12
        gx, gz = (hf(x + e, z) - hf(x - e, z)) / (2 * e), (hf(x, z + e) - hf(x, z - e)) / (2 * e)
        v = (.62 * gx + .62 - .35 * gz) / math.sqrt(1 + gx * gx + gz * gz)
        return paint(x, y, z, v if lit else v * .5)
    return R3.render(c, lambda x, y, z: (y - hf(x, z)) * .62, ["s0"] * 6, (9, 9, 9), 1, (-.7, .5, -.4), .0, top, -2, 0,
                     far=far, near=near, rows=rows, floor=-9, shadows=False)


# ------------------------------------------------------------------ Route 403
def route403():
    """Tiksi's desert in a sandstorm: the open sand between the terraces, the ruined round tower and the
    half-buried walls on the far shelf, the cliff of the next terrace behind. Map: data/maps/Route403."""
    a = BArt(dict(sky="e4c89c", haze="f4e0b8", white="fff8e0",
                  s0="b88c58", s1="d4ac70", s2="ecc888", s3="fce4ac",
                  r0="80504c", r1="a46a5c", r2="c88c74", r3="e4b494",
                  b0="9c7450", b1="c49c6c", b2="e4c490",
                  g0="6c6440", g1="988c54", c0="54465c"))
    hz = 38 - 5                                                   # lifted so the pads sit on the open sand, below the cliff's foot
    a.bands([(0, "sky"), (22 - 5, "haze")])
    sun(a, sx(196), 11, 7, "white", "haze")
    far_range(a, hz + 1, ["s1", "r2", "s2", "s2"], [(-9, 15, 4.6, 2.6, 7, 3), (2, 18, 5, 2.0, 7, 6), (12, 16, 4, 2.4, 6, 8)])
    c = B.cam(a, 2.2, hz)
    pe, pp = B.pads(c)

    # the next terrace: a long cliff behind everything, its top a shelf of sand
    cliff = lambda x: 30 + 1.6 * math.sin(x / 2.4) + .9 * noise(x / 1.5, 2, 4) - max(0, x - 9) * .6
    top = lambda x, z: 4.6 + .6 * math.sin(x / 2.1) + .5 * noise(x, 1, 3)
    R3.render(c, R3.wall(cliff, top), ["r0", "r1", "r1", "r2", "r2", "r3"], (2.8, 2.0, 2.8), 6, (-.6, .6, -.5), .35,
              lambda x, y, z, lit: "s2" if lit else "s1", .6, .3, far=60, near=14, rows=(0, 60), floor=-2, ambient=.08)

    # ruins on the shelf: the round tower (left of centre, between the healthboxes) and a broken wall
    def brick(topf, sd, lit="b1"):
        def p(s, t, px):
            if t > topf(s):
                return None
            if t > topf(s) - .12 - px:
                return "b2"
            row = int(t / .42)
            if t % .42 < max(.06, px * .8) or (s + row % 2 * .4) % .8 < max(.05, px * .8):
                return "b0"
            return lit if _h(int((s + row % 2 * .4) / .8), row, sd) > .3 else "b2" if lit == "b1" else "b1"
        return p
    ruin = lambda sd, h, f: lambda s: max(.3, h * (1 - f * s) + .9 * (round(noise(s * .8, 1, sd) * 4) / 4 - .5))
    tx, tz = .6, 29.0
    c.cyl(tx, tz, 1.5, top(tx, tz) - .4, lambda s: top(tx, tz) + 3.6 + .9 * (round(noise(s * 3, 1, 5) * 4) / 4) - .8 * s,
          lambda s, y, px: "b0" if y % .5 < px or (math.asin(max(-1, min(1, s))) * 2.2 + int(y / .5) % 2 * .5) % 1 < px * 1.6
          else "b2" if s < -.4 else "b1" if s < .5 else "b0")
    for x, z, w, d, h, sd in ((9.5, 27.5, 4.2, 2.4, 2.4, 9), (4.2, 28.6, 2.2, 1.6, 1.3, 7)):
        y = top(x, z) - .3
        c.quad((x, y, z), (w, 0, 0), (0, h + 1.2, 0), brick(ruin(sd, h, .16), sd))
        c.quad((x + w, y, z), (0, 0, d), (0, h + 1.2, 0), brick(ruin(sd + 1, h * .7, .2), sd, "b0"))
        c.quad((x, y, z + d), (0, 0, -d), (0, h + 1.2, 0), brick(ruin(sd + 2, h, .2), sd, "b2"))

    # the near sand: low dunes either side, flat where the battle is
    def hf(x, z):
        u = x * .55 + z * .30 + 1.2 * noise(x / 5, z / 5, 2)
        k = (u / 3.3) % 1
        ridge = (k / .74 if k < .74 else (1 - k) / .26) ** 1.4
        flat = 1 if pe.inside(x, z, .45) or pp.inside(x, z, .35) else 0
        lift = min(1, max(0, (z - 6) / 10))
        return (ridge * (.7 + .03 * z) * lift + .35 * noise(x / 3, z / 3, 7)) * (1 - max(0, flat)) - .06

    def paint(x, y, z, v):
        rip = math.sin((x * .9 + z * 2.1 + 1.6 * noise(x, z, 4)) * 4.2)
        if z < 16 and rip > .84 and v > .45:
            return "s1"
        return "s3" if v > .76 else "s2" if v > .50 else "s1" if v > .12 else "s0"

    def floor(x, z, px):
        n = fbm(x / 2.4, z / 2.4, 4)
        rip = math.sin((x * .7 + z * 1.9 + 1.4 * noise(x, z, 4)) * 3.6)
        if rip > .86 and z < 20:
            return "s1"
        return "s2" if n > .66 else "s3"
    c.ground(0, floor, 80)
    dunes(c, hf, paint, near=3)                                   # only where they rise above the flat
    B.draw_pads(a, c, ("s0", "s1", "s2", "s3", "white"))

    # dry bushes from the map, kept off the pads
    for x, z, s in ((-7.5, 12, 1), (12.5, 13, 3), (-4.2, 20, 5), (16, 22, 6), (2.4, 9.5, 8)):
        if pe.inside(x, z, .3) or pp.inside(x, z, .3):
            continue
        X, Y, Z = c.to((x, 0, z))
        blades(a, X - 6, X + 7, Y - 1, 9 + 30 / Z, lambda q, X=X: (q - X) / 6 + .25, ["g0", "g1", "b1"], s, 12, 1.3)

    # the storm: long streaks of dust in the distance and blown grains near, never over the pads
    keep = {q: a.get(*q) for m in a.pads.values() for q in m}
    haze(a, 14 - 5, 46 - 5, ("haze",), 7, .70, 48, 4)
    haze(a, 70, 92, ("s3",), 13, .74, 60, 4)
    for k in range(30):
        x, y = int(W * _h(k, 1, 5)), int(10 + 84 * _h(k, 2, 5))
        a.rect(x, y, 2 + int(4 * _h(k, 3, 5)), 1, "white" if k % 3 else "s3")
    for q, k in keep.items():
        a.set(*q, k)
    B.pad_rims(a, "s0", "s1")
    a.night.update(sky="20284c", haze="384068", white="c8d0e8")
    return a




def falls(c, x, z, w, y0, y1, seed=1, tones=("w0", "w1", "white")):
    """A curtain of water with foam at its foot (the Tiksi previews' falls)."""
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


def palm(c, x, z, h, lean, leaf, trunk, seed=1, y=0.0, n=12):
    """A coconut palm: a ringed, gently curving trunk and a full crown of drooping fronds. leaf = dark, mid, light."""
    a = c.a
    pts = [(x + lean * h * (k / 12) ** 2, y + h * k / 12, z + .1 * h * (k / 12) ** 2) for k in range(13)]
    for i, (p, q) in enumerate(zip(pts, pts[1:])):
        c.tube(p, q, h * .045, h * .038, trunk if i % 2 else (trunk[0], trunk[0], trunk[1]))
    top = pts[-1]
    fronds = []
    for k in range(n):
        an = 2 * math.pi * k / n + seed * .7 + .25 * (_h(k, 1, seed) - .5)
        fronds.append((math.sin(an), an))
    for _, an in sorted(fronds, key=lambda f: -f[0]):            # the far ones first
        ln = h * (.46 + .14 * _h(int(an * 9), 2, seed))
        dx, dz = math.cos(an), math.sin(an)
        droop = .55 + .25 * _h(int(an * 7), 3, seed)
        for i in range(22):
            t = i / 21
            p = (top[0] + dx * ln * t, top[1] + ln * (.30 * t - droop * t * t), top[2] + dz * ln * t * .8)
            X, Y, Z = c.to(p)
            w = ln * c.f / Z * .17 * math.sin(math.pi * min(1, .12 + t * .95))
            lit = dz < 0 and dx < .3
            for j in range(int(w) + 1):                           # leaflets hang from the rib on both sides
                col = leaf[2] if lit and j < w * .5 else leaf[1] if j < w * .75 else leaf[0]
                c.put(X + j * .55 * (1 if dx >= 0 else -1), Y + j * .7, Z - .02, col)
                c.put(X - j * .35 * (1 if dx >= 0 else -1), Y + j * .9, Z - .01, leaf[1] if j < w * .6 else leaf[0])
            c.put(X, Y, Z - .03, leaf[0] if not lit else leaf[1])
    for k in range(3):                                            # coconuts under the crown
        c.sphere((top[0] + .25 * math.cos(k * 2.1), top[1] - .3, top[2] + .22 * math.sin(k * 2.1) - .25), h * .035, [trunk[0], trunk[1], leaf[0]])


def snowfall(a, n, cols, seed=1, keep=()):
    for k in range(n):
        x, y = int(W * _h(k, 1, seed)), int(H * _h(k, 2, seed))
        if (x, y) in keep:
            continue
        big = _h(k, 3, seed) > .7
        a.set(x, y, cols[0])
        if big:
            a.set(x + 1, y, cols[1]); a.set(x, y + 1, cols[1])


# ------------------------------------------------------------------ Route 315
def route315():
    """Tosa's south coast east of Inka: the beach with its rocks, the forest behind it, and the plant's two big
    intake pipes running out on their legs into the sea. Map: data/maps/Route315."""
    a = BArt(dict(sky="78bcf0", sk2="b0dcfa", white="ffffff",
                  w0="3878c0", w1="5c9cdc", w2="94ccf0",
                  s0="c0a070", s1="dcc08c", s2="f0dcac", s3="fcf0cc",
                  g0="286c48", g1="3c9058", g2="70b860", g3="a4d878",
                  t0="6c5040", t1="9c7454",
                  p0="8c94a8", p1="c4ccd8", p2="eef2f8",
                  k0="907c78", k1="c0aca0"))
    hz = 34 - 8                                                   # lifted so the enemy's pad sits on the sand, short of the water
    a.bands([(0, "sky"), (22 - 8, "sk2")])
    cumulus(a, sx(40), 33 - 8, 44, 12, ["sk2", "white", "white"], 5)
    cumulus(a, sx(206), 30 - 8, 30, 9, ["sk2", "white", "white"], 8)
    cumulus(a, sx(128), 12, 18, 5, ["sk2", "white", "white"], 3)
    c = B.cam(a, 3.4, hz)
    pe, pp = B.pads(c)
    shore = lambda z: min(15 + .32 * z, -2 - (z - 30) * 1.1 if z > 30 else 99) + 1.3 * math.sin(z / 3.1) + .6 * noise(z, 2, 3)

    def land(x, z, px):
        e = x - shore(z)
        if e > .4:
            return None                                           # the sea is drawn after
        if e > -.35 and noise(z * 1.6, x * .7, 4) > .32:
            return "white"
        if e > -1.4:
            return "s1" if noise(x * 1.4, z, 9) > .55 else "s0"   # wet sand
        if x < -14 - .15 * z + 2 * noise(z / 4, 1, 6):
            return None                                           # the forest's floor, under the trees
        n = fbm(x / 2.6, z / 2.6, 7)
        return "s2" if n > .60 else "s3"
    c.ground(0, land, 120)

    # the forest along the back of the beach, on the left, with palms in front of it
    for k in range(26):
        x, z = -16 - 4 * _h(k, 1, 3) - .18 * (k * 3.2), 14 + k * 3.2
        tree(c, x, z, 6 + 2.5 * _h(k, 2, 3), ("g0", "g1", "g2"), ("t0", "t0", "t1"), k + 3, 0, "round")
    for x, z, h, l, sd in ((-9.5, 19, 5.6, .10, 1), (-13, 25, 6.2, -.06, 2), (-8.6, 31, 5.2, .16, 4), (21, 27, 5.8, -.14, 6)):
        palm(c, x, z, h, l, ("g0", "g1", "g3"), ("t0", "t1", "s1"), sd)
    # the sea, mirroring the sky
    water(a, c, hz, ("w0", "w1", "w2"), {"white": "w2", "sk2": "w2", "p2": "w2", "p1": "w1"}, .78, 9)
    for y in range(hz, hz + 2):                                   # the far line of the sea, hazy
        for x in range(W):
            if c.z[y][x] > 1e8 or a.get(x, y) in ("w0", "w1"):
                a.set(x, y, "w2" if (x + y) % 3 else "w1")

    # the intake pipes on their legs, out from the plant on the right into the sea
    an = math.radians(52)                                         # out of the trees on the left, across the beach, into the sea
    d = (math.sin(an), 0, math.cos(an))
    for off in (0, 1.6):
        o = (-24 - off * math.cos(an), 2.2, 22 + off * math.sin(an))
        pipe = [(o[0] + d[0] * t, o[1], o[2] + d[2] * t) for t in range(0, 150, 2)]
        for p, q in zip(pipe, pipe[1:]):
            c.tube(p, q, .55, .55, ["p0", "p1", "p2"])
        for t in range(2, 150, 5):
            p = (o[0] + d[0] * t, 0, o[2] + d[2] * t)
            c.tube((p[0], -.8, p[2]), (p[0], 1.8, p[2]), .16, .16, ["p0", "p0", "p1"])

    rocks_at = [(-3.5, 10.5, .55), (-6, 18, .8), (8.5, 30, .6), (-1.5, 24, .45)]
    f = R3.union(*[R3.ball(x, .15 * r, z, r * 1.2, r * .8, r) for x, z, r in rocks_at if not (pe.inside(x, z, .2) or pp.inside(x, z, .2))])
    R3.render(c, f, ["k0", "k0", "k0", "k0", "k1", "s3"], (3, 2.6, 3), 3, (-.6, .6, -.5), .1, far=40, near=3, small=0, ambient=.04, shadows=False)
    B.draw_pads(a, c, ("s0", "s1", "s2", "s3", "white"))
    B.pad_rims(a, "s0", "s1")
    a.night.update(sky="1c2c58", sk2="2c4474", white="b4c4e4", w0="102448", w1="1c3864", w2="34548c")
    return a


# ------------------------------------------------------------------ Damp Path
def damp_path():
    """The low, wet cave between Wavebreak and Telok: a brown floor dotted with boulders, the roof dripping into
    pools, the passage running on into the dark. Map: data/maps/DampPath."""
    a = BArt(dict(k="4c4054", r0="7c5c50", r1="9c7860", r2="bc9874", r3="dcbc94",
                  f0="886850", f1="a4846a", f2="c0a080", f3="d8bc98",
                  w0="5c74a8", w1="88a4d4", w2="c4d8f4"))
    c = B.cam(a, 1.8, 46 - 9, 138)                                # lifted so the pads sit on the floor, short of the walls
    pe, pp = B.pads(c)

    def shape(x, y, z):
        n = noise(x * .8 + z * .5, y * .8 + z * .3, 5)
        hall = (math.hypot((x - 3.5) / (15.5 - .1 * z), max(0, y - .8) / 4.8) - 1) * 2.4 + .4 * (n - .5)
        on = (math.hypot((x - 1.0 - .1 * z) / 2.8, max(0, y - .6) / 3.1) - 1) * 2.0 + .35 * (n - .5)
        inner = min(max(hall, z - 44), max(on, 38 - z, z - 80))
        return -max(inner, .1 * noise(x, z, 3) - y) * .6

    pools = [(-5.5, 10.5, 1.8, 1.0), (10.5, 46, 3.0, 1.4), (-3.2, 30, 1.8, .9)]

    def flo(x, y, z, lit):
        if y > .7:
            return None
        if pe.inside(x, z, .05) or pp.inside(x, z, .05):
            return "f2"
        for px_, pz, rx, rz in pools:
            q = math.hypot((x - px_) / rx, (z - pz) / rz) + .2 * (noise(x * 1.5, z * 1.5, 5) - .5)
            if q < 1:
                s = noise(x * 2, z * 3, 4)
                return "w2" if s > .76 else "w1" if s > .45 else "w0"
            if q < 1.12:
                return "r0"
        n = fbm(x / 1.2, z / 1.2, 4)
        return "f3" if n > .64 else "f2" if n > .46 else "f1" if lit else "f0"
    dim = {"r3": "r2", "r2": "r1", "r1": "r0", "f3": "f2", "f2": "f1", "f1": "f0"}

    def hz_(col, t, x, y):
        if t > 56:
            return "k"
        if t > 44 or (t > 40 and (x + y) % 2):
            return dim.get(dim.get(col, col), col)
        return col
    R3.render(c, shape, ["r0", "r0", "r1", "r1", "r2", "r3"], (2.2, 1.7, 2.2), 8, (-.45, .4, -.8), .2, flo, .70, .30,
              far=90, near=1.2, floor=-3, shadows=False, ambient=.12, haze=hz_)
    for y in range(H):
        for x in range(W):
            if c.z[y][x] > 56:
                a.set(x, y, "k")
    spots = [(-8.5, 15, .9), (14.5, 10, .8), (6.2, 50, 1.0), (-7.5, 36, 1.1), (16.5, 28, .9)]
    f = R3.union(*[R3.ball(x, .25 * r, z, r * 1.1, r * .9, r) for x, z, r in spots if not (pe.inside(x, z, .25) or pp.inside(x, z, .25))])
    R3.render(c, f, ["r0", "r0", "r1", "r1", "r2", "r3"], (2.6, 2.0, 2.6), 4, (-.4, .6, -.6), .12, far=60, near=3, small=.2, ambient=.08, shadows=False)
    B.draw_pads(a, c, ("r0", "f1", "f2", "f3", "r3"))
    B.pad_rims(a, "r0", "f0")
    for k in range(18):                                           # drips from the roof
        x, y = int(sx(10) + 220 * _h(k, 1, 7)), int(4 + 40 * _h(k, 2, 7))
        if a.get(x, y) in ("r0", "r1", "r2", "r3"):
            a.set(x, y + 2, "w2"); a.set(x, y + 3, "w1")
    a.floor_names = {"f0", "f1", "f2", "f3", "w0", "w1", "w2"}   # the cave's floor is rock, not a flat plane
    a.night.update()                                              # underground: the night is the same as the day
    a.no_night = True
    return a


# ------------------------------------------------------------------ Kantu Peak
def kantu_peak():
    """Above Kantu Falls in the snow: a white shelf beside one of the pools, the cascade falling into it from the
    red rock terraces, snowy firs on the ledges, the peak behind. Map: data/maps/KantuPeak."""
    a = BArt(dict(sky="a8bcd8", sk2="d0dcec", white="ffffff",
                  n0="9cacd0", n1="bccce8", n2="dce6f6",
                  r0="704854", r1="925c60", r2="b47c74", r3="d4a094",
                  w0="4c70b8", w1="7ca4e0", w2="b4d4f4",
                  t0="2c5c58", t1="4c8478"))
    hz = 44 - 10                                                  # lifted so the pads sit on the snow shelf, below the cliff's foot
    a.bands([(0, "sky"), (26 - 10, "sk2")])
    far_range(a, hz - 6, ["r2", "n1", "n2", "white"], [(-3, 17, 5.5, 5.6, 6, 2), (8, 19, 4.6, 4.4, 6, 5)], cam=1.4)
    c = B.cam(a, 2.2, hz)
    pe, pp = B.pads(c)
    l1 = lambda x: 33 + 1.4 * math.sin(x / 2.2) + .6 * noise(x, 3, 2)
    l2 = lambda x: 42 + 1.6 * math.sin(x / 2.6 + 1.4)
    t1, t2 = (lambda x, z: 2.8 + .4 * math.sin(x / 1.9)), (lambda x, z: 5.6 + .5 * math.sin(x / 2.4) + .04 * x)
    pool = lambda x, z: math.hypot((x + .6) / 4.2, (z - 30.2) / 2.2) + .15 * (noise(x, z, 3) - .5) < 1

    def snow(x, z, px):
        if pool(x, z):
            return None
        n = fbm(x / 2.2, z / 2.2, 5)
        return "n2" if n > .38 else "n1" if n > .26 else "white" if n < .14 else "n2"
    c.ground(0, snow, 70)
    snowy = lambda x, y, z, lit: ("white" if noise(x, z, 4) > .4 else "n2") if lit else "n1"
    R3.render(c, R3.union(R3.wall(l1, t1), R3.wall(l2, t2)), ["r0", "r0", "r1", "r1", "r2", "r3"], (2.7, 2.0, 2.7), 9, (-.55, .66, -.5), .34,
              snowy, .55, .32, far=60, near=8, rows=(0, 96), ambient=.12)
    fx = 1.2
    falls(c, fx, l2(fx) - .9, 2.0, t1(fx, 0), t2(fx, 0) + .1, 3, ("w0", "w1", "white"))
    falls(c, fx + .3, l1(fx) - 1.0, 2.6, 0, t1(fx, 0) + .1, 8, ("w0", "w1", "white"))
    water(a, c, hz, ("w0", "w1", "w2"), {"r0": "w0", "r1": "w0", "r2": "w1", "white": "w2", "n2": "w2", "n1": "w1"}, .76, 7)
    for x, z, h, sd, y in ((-7.5, 34.5, 2.6, 2, 2.8), (-5.6, 34, 2.2, 3, 2.8), (13.5, 43, 2.8, 5, 5.6), (15.2, 43.5, 2.4, 6, 5.6), (-9, 14, 2.6, 7, 0), (21, 17, 2.4, 8, 0)):
        tree(c, x, z, h, ("t0", "t1", "n1"), ("r0", "r0", "r1"), sd, y, "tall")
    B.draw_pads(a, c, ("n0", "n1", "n2", "white", "white"))
    B.pad_rims(a, "n0", "n1")
    keep = {q for m in a.pads.values() for q in m}
    snowfall(a, 140, ("white", "n2"), 4, keep)
    a.night.update(sky="1c2448", sk2="2c3860")
    return a


# ------------------------------------------------------------------ Galangal Forest
def galangal_forest():
    """Deep in Galangal Forest where the sandy path crosses: tall grass, ginger in flower, round trees close in
    under a heavy canopy, light coming through. Map: data/maps/GalangalForest."""
    a = BArt(dict(sk="d4ecb0", l0="245038", l1="356c40", l2="4c8c48", l3="78b058", l4="a8d074",
                  t0="4c3c34", t1="6c5444", t2="947458",
                  p0="b89c64", p1="d4bc84", p2="ecd8a4",
                  f0="d0506c", f1="f4a0b0"))
    a.bands([(0, "sk")])
    hz = 42 - 8                                                   # lifted so the pads sit in the clearing, in front of the trunks
    c = B.cam(a, 2.0, hz, 145)
    pe, pp = B.pads(c)
    path = lambda z: 2.5 + 3.0 * math.sin(z / 9.0 + .6)

    def flo(x, z, px):
        e = abs(x - path(z)) + .5 * (noise(z * 1.2, 3, 3) - .5)
        if e < 1.6 + .03 * z:
            return "p2" if noise(x * 1.5, z, 9) > .62 else "p1"
        if e < 1.9 + .03 * z:
            return "p0"
        n = fbm(x / 2, z / 2, 6)
        return "l3" if n > .55 else "l2"
    c.ground(0, flo, 70)
    # the trees: a wall of them behind, a few nearer at the sides, all off the pads
    for k in range(40):
        x = -26 + 52 * _h(k, 1, 9)
        z = 26 + 22 * _h(k, 2, 9)
        if abs(x - path(z)) < 2.4:
            continue
        tree(c, x, z, 7 + 3 * _h(k, 3, 9), ("l1", "l2", "l3"), ("t0", "t1", "t2"), k, 0, "round")
    for x, z, h, sd in ((-11, 13, 8, 41), (-15, 19, 9, 42), (15.5, 12, 8.5, 43), (19, 20, 9.5, 44), (-7.5, 20, 7, 45), (12, 24, 7.5, 46)):
        if pe.inside(x, z, .2) or pp.inside(x, z, .2):
            continue
        tree(c, x, z, h, ("l1", "l2", "l3"), ("t0", "t1", "t2"), sd, 0, "round")
    # the canopy overhead: dark leaves across the top, with gaps
    for k in range(70):
        x, y = sx(-20) + 280 * _h(k, 1, 4), -6 + 16 * _h(k, 2, 4)
        r = 8 + 9 * _h(k, 3, 4)
        for q in a.ell(x, y, r * 1.2, r):
            if a.get(*q) is not None and noise(q[0] / 3, q[1] / 2, k) > .25:
                a.set(*q, "l0" if q[1] < y + r * .3 else "l1")
    # shafts of light through the gaps
    for x0, w in ((sx(100), 10), (sx(150), 7), (sx(60), 6)):
        for y in range(8, hz + 30):
            for x in range(int(x0 + (y - 8) * .45), int(x0 + (y - 8) * .45 + w)):
                col = a.get(x, y)
                up = {"l1": "l2", "l2": "l3", "l3": "l4", "p1": "p2", "t1": "t2"}
                if col in up and (x + y) % 2 == 0:
                    a.set(x, y, up[col])
    B.draw_pads(a, c, ("l1", "l2", "l3", "l4", "l4"))
    B.pad_rims(a, "l1", "l0")
    # tall grass and flowering ginger in front, kept to the edges
    blades(a, sx(-8), sx(40), 70, 14, .25, ("l1", "l2", "l3"), 3, 30)
    blades(a, sx(206), sx(250), 104, 16, -.3, ("l1", "l2", "l3"), 5, 30)
    blades(a, sx(108), sx(132), 66, 9, .1, ("l1", "l2", "l3"), 7, 14)
    for x, y, sd in ((sx(14), 70, 2), (sx(226), 92, 5)):
        a.tuft(x, y, ("l1", "l2", "l3"), 7, 20, 1.0, sd, 3.0)
        a.rect(x - 1, y - 14, 3, 5, "f0"); a.set(x, y - 15, "f1"); a.set(x, y - 13, "f1")
    a.night.update(sk="1c2c40")
    return a


# ------------------------------------------------------------------ Victory Village
class Shift:
    """Hands roof() (which draws round x = 0) a camera moved sideways, so it can sit anywhere."""

    def __init__(self, cam, dx):
        self.c, self.dx, self.a, self.f = cam, dx, cam.a, cam.f

    def to(self, p):
        return self.c.to((p[0] + self.dx, p[1], p[2]))

    def ray(self, x, y):
        return self.c.ray(x, y)

    def tube(self, p, q, *k, **kw):
        return self.c.tube((p[0] + self.dx, p[1], p[2]), (q[0] + self.dx, q[1], q[2]), *k, **kw)

    @property
    def pos(self):
        return (self.c.pos[0] - self.dx, self.c.pos[1], self.c.pos[2])

    @property
    def z(self):
        return self.c.z


def palace(c, X0, Y0, Z0, S):
    """The League's summit palace, after the map preview: terrace, red columns, two hipped roofs."""
    P = lambda x, y, z: (X0 + x * S, Y0 + y * S, Z0 + z * S)
    sh = Shift(c, X0)
    stone = lambda s, t, px: "white" if t > 1.7 * S else "st0" if (t / S) % .9 < .12 else "st1"
    c.box(*P(-19.5, 0, -6.4), *P(19.5, 2.0, 14), stone, stone, lambda s, t, px: "st0", lambda s, t, px: "st1")
    for k in range(7):
        y, z = 2.0 * k / 7, -9.2 + k * .4
        c.box(*P(-4.8, 0, z), *P(4.8, y + 2.0 / 7, -6.3), lambda s, t, px, y=y: "white" if t > (y + .16) * S else "st0", None, None, lambda s, t, px: "st1")

    def lower(s, t, px):
        x, y = s / S - 15.5, t / S + 2.0
        if abs(x) < 3.0:
            return "y" if abs(x) < .12 or (abs(x) - .5) % .8 < .2 and y % 1 < .3 else "r1" if y < 6.3 else "r2"
        return "w0" if y > 6.2 else "w1"
    c.quad(P(-15.5, 2.0, 0), (31 * S, 0, 0), (0, 5.4 * S, 0), lower)
    c.quad(P(15.5, 2.0, 0), (0, 0, 13 * S), (0, 13.6 * S, 0), lambda s, t, px: "w0")

    def upper(s, t, px):
        x = s / S - 15.5
        if t / S > 5.1:
            return "r0"
        u = (x + 13.4) % 2.68 - 1.34
        return "r0" if abs(u) > 1.12 else "y" if (int((x + 40) / .45) + int(t / S / .45)) % 2 else "r1"
    c.quad(P(-15.5, 7.4, 0), (31 * S, 0, 0), (0, 8.4 * S, 0), upper)
    c.quad(P(-16.4, 7.0, -3.5), (32.8 * S, 0, 0), (0, 1.0 * S, 0), lambda s, t, px: "y" if t > .7 * S else "r2")
    red = ["r0", "r1", "r2", "r2", "r3"]
    for x in (-15.6, -12.0, -8.3, -4.5, 4.5, 8.3, 12.0, 15.6):
        c.tube(P(x, 2.2, -3.0), P(x, 7.0, -3.0), .52 * S, .52 * S, red)
    roof(sh, 20.8 * S, Z0 - 6.2 * S, 26 * S, Y0 + 13.9 * S, 6.6 * S, 6.2 * S, 7.0 * S, 1.6 * S)
    c.quad(P(-14.2, 20.2, 1.0), (28.4 * S, 0, 0), (0, 2.6 * S, 0), lambda s, t, px: "r0" if (s / S) % 2.03 < .5 else "y")
    roof(sh, 17.6 * S, Z0 - 2.6 * S, 19 * S, Y0 + 22.4 * S, 6.8 * S, 5.2 * S, 6.8 * S, 1.5 * S)
    ridge = lambda u, v: (X0 - 13 * S + 26 * S * u, Y0 + (29.0 + 1.5 * v + 1.9 * abs(2 * u - 1) ** 4) * S, Z0 + 4.2 * S)
    sheet(c, ridge, 18, 2, lambda x, y, z, px: "y")


def victory_village():
    """The Pokemon League's village: the battle court at its foot, low hedges and stone lanterns round it, a
    red-roofed house, and the League's palace up on the summit beyond the trees. Map: data/maps/PokemonLeague."""
    a = BArt(dict(sky="80b8f0", sk2="b8dcf8", white="fffcf0",
                  r0="6c2c34", r1="a83c34", r2="cc5c3c", r3="ec8c58",
                  w0="c8b4a0", w1="ecdcc8", y="f0c460",
                  st0="a8a494", st1="d0ccb8",
                  c0="c89c6c", c1="e0bc88", c2="f0d4a4",
                  g0="2c7048", g1="4c9450", g2="80bc60"))
    hz = 42 - 9                                                   # lifted so the pads sit on the court, in front of the hedge
    a.bands([(0, "sky"), (28 - 9, "sk2")])
    cumulus(a, sx(120), 30 - 9, 40, 11, ["sk2", "white", "white"], 4)
    cumulus(a, sx(30), 22 - 9, 26, 7, ["sk2", "white", "white"], 7)
    c = B.cam(a, 2.4, hz)
    pe, pp = B.pads(c)

    def court(x, z, px):
        if z > 31:
            return "g1" if fbm(x / 2, z / 2, 3) > .5 else "g2"
        lw = max(.09, px * 1.1)
        if abs(z - 30.4) < lw * 1.6 or abs(abs(x - 1) - 15) < lw * 1.6:
            return "white"
        if abs(x - 1) > 15:
            return "st1" if (x * .8 + int(z / .9) % 2 * .4) % 1.6 > .12 and z % .9 > .1 else "st0"
        n = fbm(x / 2.4, z / 2.4, 5)
        return "c2" if n > .62 else "c1"
    c.ground(0, court, 200)
    # the summit to the right, the palace on it
    hill = lambda x, z: 15 * max(0, 1 - ((x - 46) / 44) ** 2) * max(0, min(1, (z - 68) / 30)) + 2.5 * max(0, 1 - (x / 70) ** 2)
    mountain(a, hill, ["g0", "g1", "g1", "g2"], hz, c.f, 2.4, 60, 160, sx(120), hz + 2, light=(-.7, .45), step=.04, keep=lambda x, y: c.z[y][x] > 1e8)
    palace(c, 50, 13.6, 104, .62)
    for k in range(44):                                           # trees along the hill's foot and up its side
        x, z = -60 + 130 * _h(k, 1, 7), 56 + 26 * _h(k, 2, 7)
        y = hill(x, z) * .9
        if c.to((x, y + 5, z))[0] > sx(190) and z > 70:
            continue                                              # keep the palace clear
        tree(c, x, z, 5 + 2.4 * _h(k, 3, 7), ("g0", "g1", "g2"), ("r0", "r0", "r1"), k, y, "tall")
    # the stair up from the village, a pale stripe through the trees
    for k in range(30):
        z = 60 + k * 1.5
        x = 28 + k * .55
        c.box(x - .9, hill(x, z) - .2, z, x + .9, hill(x, z) + .1, z + 1.4, None, None, None, lambda s, t, px: "st1" if t > .3 else "st0")

    # nearer: the hedge behind the court, a house on the left, two stone lanterns
    for k in range(44):
        x = -34 + k * 1.6
        puff(c, (x, .6, 33), 1.0, ("g0", "g1", "g2"), k, 1.6)

    def wall_(s, t, px):
        if t < .5:
            return "st0"
        if 1.4 < t < 3.0 and 1.0 < (s % 3.4) < 2.6:
            return "r0" if (s * 5) % 1 < .25 or (t * 5) % 1 < .25 else "r2"
        return "w1"
    hx, hz0, hw2 = -21.0, 40.0, 7.5
    c.quad((hx - hw2, 0, hz0), (2 * hw2, 0, 0), (0, 4.4, 0), wall_)
    c.quad((hx + hw2, 0, hz0), (0, 0, 7), (0, 4.4, 0), lambda s, t, px: "w0")
    c.quad((hx - 1.2, 0, hz0 - .02), (2.4, 0, 0), (0, 3.0, 0), lambda s, t, px: "r1" if abs(s - 1.2) > .1 else "r0")
    for x in (hx - hw2 + .6, hx + hw2 - .6):
        c.tube((x, 0, hz0 - .3), (x, 4.4, hz0 - .3), .26, .26, ["r0", "r1", "r2"])
    roof(Shift(c, hx), hw2 + 1.6, hz0 - 1.6, 9.8, 4.4, 2.8, 2.0, 2.2, 1.1)
    for x in (-13.5, 15.5):                                       # stone lanterns at the court's corners
        z = 31.8
        c.box(x - .35, 0, z - .35, x + .35, 1.5, z + .35, lambda s, t, px: "st1", lambda s, t, px: "st1", lambda s, t, px: "st0", None)
        c.box(x - .6, 1.5, z - .6, x + .6, 2.3, z + .6, lambda s, t, px: "y" if .2 < s < 1.0 and .15 < t < .62 else "st0", None, lambda s, t, px: "st0", None)
        poly3(c, [(x - .95, 2.3, z - .95), (x + .95, 2.3, z - .95), (x, 3.1, z)], lambda s, t, px: "r1")
    B.draw_pads(a, c, ("c0", "c1", "c2", "w1", "white"))
    B.pad_rims(a, "c0", "c0")
    for key in ("enemy", "player"):                               # the court's painted ring round each pad
        m = a.pads[key]
        for x, y in list(m):
            for dx, dy in ((0, -2), (-2, 0), (2, 0)):
                if (x + dx, y + dy) not in m and a.get(x + dx, y + dy) in ("c1", "c2"):
                    a.set(x + dx, y + dy, "white")
    a.glow |= {"y"}
    a.night.update(sky="182850", sk2="283c6c", white="c8d0e4", y="ffd880")
    return a


PLACES = [("route403", "Route 403", route403), ("route315", "Route 315", route315), ("damp_path", "Damp Path", damp_path),
          ("kantu_peak", "Kantu Peak", kantu_peak), ("galangal_forest", "Galangal Forest", galangal_forest),
          ("victory_village", "Victory Village", victory_village)]

# Where each picture is used: region map sections (every outdoor or underground map in them) or single maps.
WHERE = dict(route403=["MAPSEC_ROUTE_403"], route315=["MAPSEC_ROUTE_315"], damp_path=["MAPSEC_DAMP_PATH"],
             kantu_peak=["MAPSEC_KANTU_PEAK"], galangal_forest=["MAPSEC_GALANGAL_FOREST"],
             victory_village=["MAP_POKEMON_LEAGUE"])

# Maps that keep their environment's own background although their region map section has a picture
# (a cave inside an outdoor section, a test map). Collected from every scene file's KEEP by install.py --game.
KEEP = ["MAP_LAKE_INGAT_CAVE", "MAP_LAKE_RASA_CAVE", "MAP_LAKE_TEKAD_CAVE", "MAP_CHALLENGERS_TRAIL_CLIFFS",
        "MAP_SNOW_TEST"]
