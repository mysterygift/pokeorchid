"""Battle backgrounds for Mt. Drake, Frigo Cave, Tiksi's shrines and tunnels, Tanoby Delta and Holon.

Each is drawn from its finished map (data/maps/...) and the approved map preview of the place where there is
one (dev_scripts/map_previews/mockups/). Tiksi is dry and brutal; only Route 409 and Frigo Cave are frozen; the
shrines are ancient and have nothing man-made in them. Caves and chambers have no night.
"""
import math

import bbkit as B
from bbkit import BArt, H, W, _h, noise, sx
import rock3d as R3
from persp import blades
from scenes_v2 import cumulus, mountain
from world import crystals, fbm, haze, poly3, puff, sun, tree, water
from scenes_v1 import far_range, palm, snowfall


class SameNight(dict):
    """For underground places: the night colour of every name is its (finished) day colour, so the packing and
    the stats see one colour per name, as install.py does when there is no night picture."""

    def __init__(self, a):
        super().__init__()
        self.a = a

    def __contains__(self, k):
        return k in self.a.pal

    def __getitem__(self, k):
        return "%02x%02x%02x" % self.a.pal[k]

    def update(self, *args, **kw):
        pass


def underground(a, floor_names):
    a.floor_names = set(floor_names)
    a.night = SameNight(a)
    a.no_night = True
    return a


def rocks(c, spots, ramp, seed=3, light=(-.6, .6, -.5), small=0.0):
    """Loose boulders: (x, z, radius)."""
    if not spots:
        return
    z0, z1 = min(z - r for _, z, r in spots), max(z + r for _, z, r in spots)
    f = R3.union(*[R3.ball(x, .15 * r, z, r, r * (.75 + .2 * _h(i, 1, seed)), r * .9) for i, (x, z, r) in enumerate(spots)])
    R3.render(c, f, ramp, (3.2, 2.6, 3.2), seed, light, .1, far=z1 + 3, near=max(1.5, z0 - 1), small=small, ambient=.04, shadows=False)


def off_pads(pe, pp, spots, grow=.3):
    return [s for s in spots if not (pe.inside(s[0], s[1], grow) or pp.inside(s[0], s[1], grow))]


def hall_shape(width, back, roof=4.8, way=None, wobble=.4, seed=5, cx=2.5):
    """A cave hall like Damp Path's: a wide arched space ending at a back wall at z = back, and maybe a passage
    on (way = (x, w, h, z_end)) running on into the dark."""
    def shape(x, y, z):
        n = noise(x * .8 + z * .5, y * .8 + z * .3, seed)
        hall = (math.hypot((x - cx) / (width - .1 * z), max(0, y - .8) / roof) - 1) * 2.4 + wobble * (n - .5)
        inner = max(hall, z - back)
        if way:
            wx, ww, wh, wz = way
            on = (math.hypot((x - wx - .1 * z) / ww, max(0, y - .6) / wh) - 1) * 2.0 + .35 * (n - .5)
            inner = min(inner, max(on, back - 6 - z, z - wz))
        return -max(inner, .1 * noise(x, z, 3) - y) * .6
    return shape


def darken_far(c, a, t, col):
    for y in range(H):
        for x in range(W):
            if c.z[y][x] > t:
                a.set(x, y, col)


def dim_haze(dim, t0, t1, deep="k"):
    def hz_(col, t, x, y):
        if t > t1:
            return deep
        if t > t0 or (t > t0 - 4 and (x + y) % 2):
            return dim.get(dim.get(col, col), col)
        return col
    return hz_


def column(c, x, z, r, h, ramp, broken=0.0, seed=1):
    """An old stone column: base, fluted shaft, capital. ramp = dark, mid, light, highlight. broken: how much of
    the top is gone (a ragged end instead of a capital)."""
    d, m, l, hi = ramp
    flute = lambda s, y, px: d if s > .55 else hi if s < -.55 else (l if s < -.1 else m) if (math.asin(max(-1, min(1, s))) * 3.2) % 1 > .22 else d
    c.cyl(x, z, r * 1.35, -.05, .35, lambda s, y, px: d if s > .5 or y < .1 else l if s < -.3 else m)
    top = h - broken
    if broken:
        c.cyl(x, z, r, .3, lambda s: top + .5 * broken * (noise(s * 3, 1, seed) - .5) - .2 * s, flute)
    else:
        c.cyl(x, z, r, .3, top - .45, flute)
        c.cyl(x, z, r * 1.2, top - .5, top - .3, lambda s, y, px: d if s > .5 else l if s < -.2 else m)
        c.cyl(x, z, r * 1.45, top - .3, top, lambda s, y, px: d if s > .6 else hi if s < -.4 else l, hi)


# ------------------------------------------------------------------ Mt. Drake, inside
def km_drake_cave():
    """Inside Mt. Drake, in the violet rock of Mt. Coronet: a pale floor, the still lake of the first floor on
    the left, and the old stone columns that stand round it on the right. Maps: MtDrake_1F to 4F, B1F, the
    summit's approach."""
    a = BArt(dict(k="4c4460", r0="76668e", r1="8e7ea6", r2="a898bc", r3="c8b8d6",
                  f0="8e88a2", f1="a49eb6", f2="bab4ca", f3="d2cedc",
                  w0="4c5ca4", w1="6c84c4", w2="a4b8e4",
                  p0="7c8aa4", p1="a0aec6", p2="c4d0e2", p3="e4ecf4"))
    c = B.cam(a, 2.6, 33, 138)
    pe, pp = B.pads(c)
    lake = lambda x, z: math.hypot((x + 4.6) / 5.4, (z - 27) / 4.6) + .12 * (noise(x / 2, z / 2, 5) - .5)
    shape = hall_shape(16.0, 44, 5.6, (0.5, 2.8, 3.3, 80), .4, 6, 4.0)

    def flo(x, y, z, lit):
        if y > .7:
            return None
        if pe.inside(x, z, .05) or pp.inside(x, z, .05):
            return "f2"
        q = lake(x, z)
        if q < 1:
            s = noise(x * 1.2, z * 2.4, 4)
            return "w2" if s > .78 else "w1" if s > .44 else "w0"
        if q < 1.07:
            return "r0"
        n = fbm(x / 2.4, z / 2.4, 4)
        return "f3" if n > .68 else "f2" if n > .42 else "f1" if lit else "f0"
    dim = {"r3": "r2", "r2": "r1", "r1": "r0", "f3": "f2", "f2": "f1", "f1": "f0", "p3": "p2", "p2": "p1", "p1": "p0"}
    R3.render(c, shape, ["r0", "r0", "r1", "r1", "r2", "r3"], (2.6, 1.8, 2.6), 11, (-.45, .4, -.8), .18, flo, .70, .30,
              far=90, near=1.2, floor=-3, shadows=False, ambient=.12, haze=dim_haze(dim, 46, 58))
    darken_far(c, a, 58, "k")
    # the old columns on the right, one fallen short
    for x, z, h, br, sd in ((12.0, 35.5, 7.5, 0, 2), (4.6, 40.0, 4.2, 1.0, 4)):
        column(c, x, z, 1.15, h, ("p0", "p1", "p2", "p3"), br, sd)
    rocks(c, [(6.8, 38.6, .7), (8.0, 39.4, .5)], ["p0", "p0", "p0", "p1", "p2", "p3"], 7)      # the broken top
    spots = off_pads(pe, pp, [(-14, 16, .9), (16.5, 14, .8), (-4.5, 40, .7), (-11, 30, 1.0)], .25)
    rocks(c, spots, ["r0", "r0", "r1", "r1", "r2", "r3"], 4, (-.4, .6, -.6), .2)
    B.draw_pads(a, c, ("r0", "f1", "f2", "f3", "p3"))
    B.pad_rims(a, "r0", "f0")
    return underground(a, {"f0", "f1", "f2", "f3", "w0", "w1", "w2"})


# ------------------------------------------------------------------ Mt. Drake, outside
def drake_spire(x, z):
    """Mt. Drake's summit: ridges running out from the top, so its outline steps back."""
    out = 0
    for cx, cz, R_, hh, ar, sd in ((24, 64, 14, 27, 6, 4), (8, 74, 10, 13, 4, 7), (37, 72, 10, 15, 5, 9), (27, 58, 5, 7, 7, 11)):
        dx, dz = x - cx, z - cz
        d = math.hypot(dx, dz)
        if d >= R_ * 1.3:
            continue
        an = math.atan2(dz, dx) + .5 * (noise(d * .5, sd, sd) - .5) * 2
        rib = 1 - abs(((an * ar / (2 * math.pi) + sd * .13) % 1) * 2 - 1)
        rr = R_ * (.70 + .52 * rib)
        if d < rr:
            out = max(out, hh * (1 - d / rr) ** 1.12)
    return out


def km_drake_side():
    """Mt. Drake's open faces under the hard sun: a sand ledge between terraces of mauve rock, the stone stair up
    and a cave mouth with its two guardian stones, the violet summit standing over it all. Maps: MtDrake_NorthFace,
    WestFace, SouthFace and Peak."""
    a = BArt(dict(sky="f4dcb0", sk2="fcecc8", white="fffff4",
                  m0="9c84ac", m1="bca0bc", m2="dcc0c8", m3="f4e4dc",
                  r0="94685a", r1="b48062", r2="d09c74", r3="e8c094",
                  s0="c89c64", s1="e0bc80", s2="f0d498", s3="fce8bc",
                  g0="8c7c44", g1="b0a058", p0="687898", p1="98a8c0", c0="4c4458"))
    hz = 34 - 2
    a.bands([(0, "sky"), (20, "sk2")])
    sun(a, sx(214), 12, 7, "white", "sk2")
    c = B.cam(a, 2.2, hz)
    mountain(a, drake_spire, ["m0", "m1", "m2", "m3"], hz, c.f, 2.2, 30, 110, sx(120), hz + 2, light=(.85, .34), step=.02,
             keep=lambda x, y: y < hz + 1)
    for x in range(W):                                            # heat haze round its foot
        for y in range(hz - 8, hz + 1):
            if (x + y) % 2 and noise(x / 30, y / 4, 3) < (y - hz + 10) / 12 and a.get(x, y) in ("m0", "m1", "m2"):
                a.set(x, y, "m3")
    pe, pp = B.pads(c)
    rk = ["r0", "r0", "r1", "r1", "r2", "r3"]
    sandy = lambda x, y, z, lit: ("s2" if noise(x, z, 4) > .4 else "s1") if lit else "s0"
    # the terrace behind, and a higher one behind that on the left
    l1 = lambda x: 31 + 1.4 * math.sin(x / 2.3) + .8 * noise(x / 1.5, 2, 4) + max(0, -x - 14) * .4
    l2 = lambda x: 44 + 1.8 * math.sin(x / 2.9 + 1.2) - max(0, x - 6) * .2
    t2 = lambda x, z: 5.4 + .8 * math.sin(x / 2.6) - max(0, x - 2) * .40
    t1 = lambda x, z: 4.6 + .5 * math.sin(x / 2.0) + .4 * noise(x, 1, 3)
    adit = R3.tunnel(5.5, l1(5.5) - .6, 1.5, 3.1, 0, 6)
    depth = lambda x, z: z - l1(x)
    R3.render(c, R3.cut(R3.union(R3.wall(l1, t1), R3.wall(l2, t2)), adit), rk, (2.6, 1.9, 2.6), 6, (-.6, .6, -.5), .32, sandy, .62, .3,
              far=70, near=14, rows=(0, 70), floor=-2, ambient=.08,
              dark=lambda x, y, z: None if adit(x, y, z) > .4 or depth(x, z) < .5 else "c0" if depth(x, z) > 1.3 + .6 * noise(x * 2, y * 2, 3) else "r0")
    # the guardian stones either side of the mouth: blue-grey slabs with their marks
    for gx in (3.1, 7.9):
        gz, h, w = l1(gx) - 1.6, 2.6, .46

        def face(s, t, px, h=h):
            if t > h - .14:
                return "m3"
            for k in range(3):
                yy = h * .78 - k * .48
                if math.hypot(s - w, t - yy) < .09:
                    return "p0"
            return "p1"
        c.box(gx - w, 0, gz, gx + w, h, gz + .5, face, lambda s, t, px: "p0", lambda s, t, px: "p0", lambda s, t, px: "m3")

    def floor(x, z, px):
        n = fbm(x / 2.4, z / 2.4, 4)
        rip = math.sin((x * .5 + z * 2.0 + 1.4 * noise(x, z, 4)) * 3.4)
        if rip > .88 and z < 22:
            return "s1"
        return "s2" if n > .64 else "s3"
    c.ground(0, floor, 80)
    B.draw_pads(a, c, ("s0", "s1", "s2", "s3", "white"))
    spots = off_pads(pe, pp, [(-10.5, 18, .7), (13.5, 23, .55), (-3.5, 27, .45), (20, 14, .8)], .3)
    rocks(c, spots, rk, 5, (-.6, .6, -.5))
    for x, z, s in ((-7.5, 12, 1), (14.5, 15, 3), (-5.0, 24, 5), (17, 26, 6), (2.4, 10.5, 8), (-14, 27, 9)):
        if pe.inside(x, z, .3) or pp.inside(x, z, .3):
            continue
        X, Y, Z = c.to((x, 0, z))
        blades(a, X - 6, X + 7, Y - 1, 8 + 30 / Z, lambda q, X=X: (q - X) / 6 + .25, ["g0", "g1", "s3"], s, 12, 1.3)
    B.pad_rims(a, "s0", "s1")
    a.night.update(sky="20284c", sk2="303c68", white="c8d0e8")
    return a


# ------------------------------------------------------------------ Frigo Cave, inside
def km_frigo_cave():
    """Inside Frigo Cave: walls of blue ice, a floor of sheet ice with long pale streaks, white ice boulders, and
    icicles hanging from the roof. Maps: FrigoCave, its three rooms and the two floors below."""
    a = BArt(dict(k="34406c", i0="5a78b0", i1="7896c8", i2="98b4dc", i3="bcd4ee", white="f4fcff",
                  f0="9cb8dc", f1="b8d0ec", f2="d4e4f6", f3="ecf4fc", mint="dcfaf8"))
    c = B.cam(a, 2.4, 34, 138)
    pe, pp = B.pads(c)
    W_, CX, ROOF = 16.0, 3.5, 5.4
    shape = hall_shape(W_, 42, ROOF, (1.5, 2.6, 3.2, 80), .35, 9, CX)

    def flo(x, y, z, lit):
        if y > .7:
            return None
        if pe.inside(x, z, .05) or pp.inside(x, z, .05):
            return "f2"
        u = x * .62 + z * .78 + .5 * noise(x / 3, z / 3, 6)
        k = (u / 3.1) % 1
        if k < .05 + .02 * noise(x, z, 2) and noise(x / 5, z / 5, 8) > .35:
            return "white"
        if k < .14:
            return "f3"
        n = fbm(x / 2.2, z / 2.2, 4)
        return "f2" if n > .52 else "f1" if lit or n > .3 else "f0"
    dim = {"white": "i3", "i3": "i2", "i2": "i1", "i1": "i0", "f3": "f2", "f2": "f1", "f1": "f0"}
    R3.render(c, shape, ["i0", "i0", "i1", "i2", "i3", "white"], (2.8, 2.2, 2.8), 13, (-.45, .5, -.75), .22, flo, .70, .30,
              far=90, near=1.2, floor=-3, shadows=False, ambient=.16, haze=dim_haze(dim, 42, 54), crack=.05)
    darken_far(c, a, 54, "k")
    spots = off_pads(pe, pp, [(-12.5, 15, .9), (-11.0, 16.4, .6), (15.5, 16, .8), (-6.5, 33, .8), (13.5, 33, .9), (14.8, 34, .6)], .25)
    rocks(c, spots, ["i1", "i1", "i2", "i3", "white", "white"], 4, (-.4, .7, -.6), .3)
    for k in range(46):                                           # icicles from the roof
        z = 17 + 9 * _h(k, 1, 21)
        u = -.96 + 1.92 * _h(k, 2, 21)
        w = W_ - .1 * z
        x = CX + u * w
        ry = .8 + ROOF * math.sqrt(max(0, 1 - u * u)) - .3
        ln = .35 + 1.1 * _h(k, 3, 21) ** 1.6
        bx, by, _ = c.to((x, ry - ln, z))
        if by > 16 and not (bx > sx(132) or bx < sx(0)):
            continue                                              # keep them off the healthbox
        c.tube((x, ry + .2, z), (x, ry - ln, z), .13, .015, ["i2", "i3", "mint"])
    B.draw_pads(a, c, ("i1", "f1", "f2", "f3", "white"))
    B.pad_rims(a, "i1", "f0")
    return underground(a, {"f0", "f1", "f2", "f3", "white"})


# ------------------------------------------------------------------ Frigo Cave, outside
def km_frigo_outside():
    """Outside Frigo Cave on Tiksi's cold coast: a snowfield running down to the frozen sea, floes and a berg out
    on it, the frosted rock the cave is named for on the shore, gold trees bowed under snow. Map: FrigoCave_Exterior."""
    a = BArt(dict(sky="b4bde6", sk2="d5def6", pink="f2dce6", white="ffffff",
                  n0="9caad0", n1="bccbe8", n2="dce6f6",
                  sea="5a8cc0", w0="46669e", i2="9cc5e6", i3="c5eeff", mint="e4fcfc",
                  r0="70505c", r1="926870", t0="8c7448", t1="b8a060"))
    hz = 33
    a.bands([(0, "sky"), (16, "sk2"), (28, "pink")])
    far_range(a, hz - 2, ["n1", "n1", "n2", "white"], [(9, 19, 4.6, 4.0, 5, 3), (2, 21, 4, 2.6, 6, 6), (-8, 18, 5, 3.0, 5, 8)], light=(.8, .34), cam=1.2)
    c = B.cam(a, 2.2, hz)
    pe, pp = B.pads(c)
    shore = lambda x: 33 + 1.6 * math.sin(x / 3.2) + .8 * noise(x / 2, 1, 4) - max(0, -x - 10) * .35

    def snow(x, z, px):
        e = z - shore(x)
        if e > 0:
            return None                                           # the sea
        if e > -.5 - .3 * noise(x, z, 3):
            return "n0"
        n = fbm(x / 2.4, z / 2.4, 5)
        return "n2" if n > .40 else "n1" if n > .28 else "white" if n < .15 else "n2"
    c.ground(0, snow, 70)

    def sea(x, z, px):
        n = noise(x / (1.4 + .1 * z), z / (.6 + .02 * z), 5)
        return "w0" if n < .26 else "sea" if n < .52 else "i2" if n < .70 else "i3"
    c.ground(-.15, sea, 140)
    for k, (fx, fz, rx, rz) in enumerate(((-3, 46, 3.2, 1.4), (7, 52, 4.0, 1.6), (-14, 41, 2.6, 1.2), (16, 44, 2.2, 1.0), (-8, 60, 4.6, 2.0), (2, 40, 1.6, .7))):
        c.ground(.05, lambda x, z, px, fx=fx, fz=fz, rx=rx, rz=rz, k=k: None if math.hypot((x - fx) / rx, (z - fz) / rz) + .25 * (noise(x, z, k) - .5) > 1
                 else "white" if noise(x / 1.4, z, k + 4) > .35 else "mint", 140)
    # a berg far out on the left
    berg = lambda x, y, z: max(R3.ball(31, 0, 86, 9.0, 9.5, 5.0)(x, y, z), (y - 7.2 - .8 * noise(x / 2, z / 2, 3)) * .8)
    R3.render(c, R3.union(berg, R3.ball(42, 0, 88, 4.0, 4.6, 3.0)), ["i2", "i2", "i2", "i3", "mint", "white"],
              (4, 3.0, 4), 6, (-.6, .6, -.5), .3, lambda x, y, z, lit: "white" if lit else "mint", .6, .3, far=120, near=60, ambient=.1, shadows=False)
    # the frosted rock on the shore, right of the enemy
    ice = R3.union(R3.ball(5.0, .6, 36.5, 2.0, 3.0, 1.8), R3.ball(3.2, .2, 36.0, 1.3, 1.6, 1.2), R3.ball(6.7, .3, 37.5, 1.1, 1.9, 1.2))
    R3.render(c, ice, ["r0", "i2", "i2", "i3", "mint", "white"], (1.6, 1.4, 1.6), 9, (-.6, .6, -.5), .22,
              lambda x, y, z, lit: ("white" if noise(x, z, 4) > .3 else "n2") if lit else "n1", .55, .3, far=48, near=30, ambient=.06, shadows=False)
    for x, z, h, sd in ((-11.5, 30, 4.0, 2), (-15.5, 29, 3.4, 3), (21.5, 27.5, 5.6, 5), (25.5, 30, 4.6, 7)):
        tree(c, x, z, h, ("t0", "t1", "n2"), ("r0", "r0", "r1"), sd, 0, "tall")
        X, Y, Z = c.to((x, h * .9, z))
        for q in range(-3, 4):                                    # snow lying on the crown
            a.set(X + q, Y - 1 + abs(q) // 2, "white")
    B.draw_pads(a, c, ("n0", "n1", "n2", "white", "white"))
    spots = off_pads(pe, pp, [(-9.5, 12, .7), (-8.4, 12.6, .45), (13.5, 14, .6), (-4, 24, .5)], .3)
    rocks(c, spots, ["r0", "r0", "r1", "n1", "n2", "white"], 8, (-.5, .8, -.5))
    B.pad_rims(a, "n0", "n1")
    keep = {q for m in a.pads.values() for q in m}
    snowfall(a, 70, ("white", "n2"), 6, keep)
    a.night.update(sky="1c2448", sk2="2c3860", pink="3c4470")
    return a


# ------------------------------------------------------------------ Gavani Path
def km_gavani():
    """Gavani Path, the thunder cave: pink rock, red and blue crystals grown out of it, a little charge jumping
    between the far ones. Maps: GavaniPath and its three rooms."""
    a = BArt(dict(k="54465c", r0="907074", r1="ac8c8c", r2="ccaca8", r3="ecd4cc",
                  f0="a88a8c", f1="c0a4a0", f2="d6bcb4", f3="eacfc4",
                  a0="b84454", a1="e0707c", a2="ffb4b4", b0="4468c8", b1="6ca0f0", b2="b8dcff",
                  white="ffffff", sp="fff08c"))
    c = B.cam(a, 2.4, 34, 138)
    pe, pp = B.pads(c)
    shape = hall_shape(17.5, 42, 5.4, (-1.0, 2.4, 3.0, 80), .45, 14, 3.0)

    def flo(x, y, z, lit):
        if y > .7:
            return None
        if pe.inside(x, z, .05) or pp.inside(x, z, .05):
            return "f2"
        n = fbm(x / 1.3, z / 1.3, 7)
        return "f3" if n > .58 else "f2" if n > .36 else "f1" if lit else "f0"
    dim = {"r3": "r2", "r2": "r1", "r1": "r0", "f3": "f2", "f2": "f1", "f1": "f0"}
    R3.render(c, shape, ["r0", "r0", "r1", "r1", "r2", "r3"], (2.4, 1.8, 2.4), 15, (-.5, .42, -.75), .24, flo, .70, .30,
              far=90, near=1.2, floor=-3, shadows=False, ambient=.12, haze=dim_haze(dim, 42, 54))
    darken_far(c, a, 54, "k")
    red, blu = ["a0", "a1", "a2", "white"], ["b0", "b1", "b2", "white"]
    crystals(c, -8.4, 12.5, 3.4, red, 7, 3, .1); crystals(c, -6.4, 13.6, 1.4, red, 4, 5, .1)
    crystals(c, 16.6, 20.5, 3.4, blu, 7, 6, .2); crystals(c, 14.6, 20.0, 1.4, blu, 4, 2, .1)
    crystals(c, 6.0, 39.0, 2.6, red, 5, 8, .3); crystals(c, 10.6, 37.0, 3.0, blu, 5, 9, .3)
    spots = off_pads(pe, pp, [(-9.8, 11.8, .45), (-7.0, 11.6, .3), (17.8, 19.6, .4), (-5.5, 33, .7), (4.2, 39.4, .5)], .25)
    rocks(c, spots, ["r0", "r0", "r1", "r1", "r2", "r3"], 4)
    B.draw_pads(a, c, ("r0", "f1", "f2", "f3", "white"))
    B.pad_rims(a, "r0", "f0")
    # the charge between the two far clusters, small and up out of the way
    p0, p1 = c.to((6.2, 2.6, 39.0)), c.to((10.4, 3.0, 37.0))
    pts = [(p0[0], p0[1])]
    for k in range(1, 6):
        t = k / 6
        pts.append((p0[0] + (p1[0] - p0[0]) * t + (3 if k % 2 else -2), p0[1] + (p1[1] - p0[1]) * t - 9 * math.sin(math.pi * t) + (2 if k % 2 else -2)))
    pts.append((p1[0], p1[1]))
    for (x0, y0), (x1, y1) in zip(pts, pts[1:]):
        a.line(x0 + 1, y0, x1 + 1, y1, "sp")
    for (x0, y0), (x1, y1) in zip(pts, pts[1:]):
        a.line(x0, y0, x1, y1, "white")
    a.glow |= {"sp"}
    return underground(a, {"f0", "f1", "f2", "f3"})


# ------------------------------------------------------------------ Ferrum Shrine
def km_ferrum():
    """Ferrum Shrine: raw iron and lodestone in grey-violet rock, iron boulders on a tan floor, a few veins of blue
    ore in the far wall and daylight down a split in the roof. Nothing made by hands. Maps: FerrumShrine and its rooms."""
    a = BArt(dict(k="4c4860", r0="7c7084", r1="988a98", r2="b8a8a8", r3="dccfc4",
                  f0="a08460", f1="bca07a", f2="d4bc96", f3="e8d8b4",
                  b0="48609c", b1="7494d0", b2="b0ccf0", i0="6c788c", i1="98a4b8", i2="d4dce8"))
    c = B.cam(a, 2.4, 34, 138)
    pe, pp = B.pads(c)
    shape = hall_shape(16.5, 42, 5.6, (5.5, 2.4, 3.2, 80), .4, 21, 3.0)

    def seam(x, y, z, *_):
        q = noise(x * .9 + y * .5, z * .9 - y * .8, 21)
        e = abs(q - .5) / (.6 + 8 / z)
        if y > .9 and e < .022 and noise(x * .5, z * .5 + y * .4, 33) > .56:
            return "b1" if e < .009 else "b0"
        return None

    def flo(x, y, z, lit):
        if y > .7:
            return None
        if pe.inside(x, z, .05) or pp.inside(x, z, .05):
            return "f2"
        if noise(x * 1.6, z * 1.6, 12) > .86 and fbm(x / 3, z / 3, 4) > .56:
            return "b0"                                           # flecks of ore in the floor
        n = fbm(x / 2.6, z / 2.6, 9)
        return "f3" if n > .70 else "f2" if n > .40 else "f1" if lit else "f0"
    dim = {"r3": "r2", "r2": "r1", "r1": "r0", "f3": "f2", "f2": "f1", "f1": "f0", "b1": "b0"}
    R3.render(c, shape, ["r0", "r0", "r1", "r1", "r2", "r3"], (2.7, 1.8, 2.7), 22, (-.5, .40, -.75), .24, flo, .70, .30,
              far=90, near=1.2, floor=-3, shadows=False, ambient=.10, haze=dim_haze(dim, 40, 52), dark=lambda x, y, z: seam(x, y, z) if 2.4 < y < 4.2 and z > 30 else None)
    darken_far(c, a, 52, "k")
    iron = ["i0", "i0", "i0", "i1", "i1", "i2"]
    for x, z, r, sd in ((-8.6, 13.0, 1.3, 2), (13.0, 33.0, 1.1, 5), (14.8, 34.2, .6, 7), (-6.0, 34, .8, 8)):
        if pe.inside(x, z, .25) or pp.inside(x, z, .25):
            continue
        R3.render(c, R3.ball(x, r * .8, z, r, r * .95, r), iron, (1.5, 1.3, 1.5), sd, (-.45, .75, -.5), .10, far=z + 3, near=z - 3,
                  small=.2, shadows=False, ambient=.08)
    for x0, w in ((sx(146), 8), (sx(164), 5)):                    # daylight down a split in the roof
        for y in range(0, 60):
            for q in range(w + y // 10):
                x = int(x0 + q + y * .30)
                if (x + y) % 2 and a.get(x, y) in ("r0", "r1", "r2", "i0", "i1") and (y < 24 or (y // 2) % 2):
                    up = {"r0": "r1", "r1": "r2", "r2": "r3", "f1": "f2", "f2": "f3", "i0": "i1", "i1": "i2"}
                    a.set(x, y, up[a.get(x, y)])
    B.draw_pads(a, c, ("r0", "f1", "f2", "f3", "i2"))
    B.pad_rims(a, "r0", "f0")
    return underground(a, {"f0", "f1", "f2", "f3", "b0", "b1"})


# ------------------------------------------------------------------ Regolis Shrine
def km_regolis():
    """Regolis Shrine, under the desert: orange rock, sand pouring through cracks in the roof and settling in
    heaps on a sandy floor. Nothing made by hands. Maps: RegolisShrine and its rooms."""
    a = BArt(dict(k="54404c", r0="986048", r1="b87c54", r2="d8a070", r3="f0c898",
                  f0="a87850", f1="c49464", f2="d8ac7c", s0="d0a460", s1="ecc87c", s2="fce8a8", white="fffce4"))
    c = B.cam(a, 2.4, 34, 138)
    pe, pp = B.pads(c)
    ROOF = 5.4
    shape = hall_shape(15.0, 44, ROOF, (-2.0, 2.6, 3.2, 80), .4, 31, 3.0)
    pours = [(1.0, 40.0, 3.2, 2.0), (12.5, 34.5, 3.0, 2.0), (14.2, 19.0, 2.0, 1.1)]

    def heap(x, z):
        h = 0
        for px_, pz, r, hh in pours:
            d = math.hypot(x - px_, (z - pz)) / r
            h = max(h, hh * max(0, 1 - d) ** 1.15)
        return h

    def flo(x, y, z, lit):
        if y > .7:
            return None
        if pe.inside(x, z, .05) or pp.inside(x, z, .05):
            return "s1"
        n = fbm(x * .8, z * .7, 4)
        return ("s1" if n > .62 else "s0") if heap(x * .8, z) > 0 else "f2" if n > .55 else "f1" if lit or n > .38 else "f0"
    dim = {"r3": "r2", "r2": "r1", "r1": "r0", "f2": "f1", "f1": "f0", "s1": "s0", "s2": "s1"}
    R3.render(c, shape, ["r0", "r0", "r1", "r1", "r2", "r3"], (2.8, 1.9, 2.8), 32, (-.52, .40, -.75), .26, flo, .70, .30,
              far=90, near=1.2, floor=-3, shadows=False, ambient=.10, haze=dim_haze(dim, 44, 56))
    darken_far(c, a, 56, "k")
    hf = lambda x, z: heap(x, z) + .08 * noise(x * 1.4, z * 1.4, 6) - .1

    def top(x, y, z, lit):
        e = .1
        gx, gz = (hf(x + e, z) - hf(x - e, z)) / (2 * e), (hf(x, z + e) - hf(x, z - e)) / (2 * e)
        v = (.62 * gx + .60 - .30 * gz) / math.sqrt(1 + gx * gx + gz * gz)
        return "white" if v > .82 else "s2" if v > .60 else "s1" if v > .30 else "s0"
    R3.render(c, lambda x, y, z: (y - hf(x, z)) * .6, ["r0"] * 6, (9, 9, 9), 1, (-.6, .6, -.5), 0, top, -2, 0, far=60, near=2, floor=.04, shadows=False)
    for i, (px_, pz, r, hh) in enumerate(pours):                  # the falls, from a bright crack in the roof
        X, y1, d = c.to((px_, hh * .9, pz))
        ry = .8 + ROOF * math.sqrt(max(0, 1 - ((px_ - 3.0) / (15.0 - .1 * pz)) ** 2))
        _, y0, _ = c.to((px_, ry, pz))
        w = .55 * c.f / d
        for y in range(max(0, int(y0)), int(y1) + 2):
            t = (y - y0) / max(1, y1 - y0)
            ww = w * (.7 + .9 * t ** 2)
            for q in range(int(-ww - 2), int(ww) + 3):
                v = noise((X + q) / 1.3, y / 7 - i * 3, 5)
                if abs(q) <= ww * (.75 + .4 * noise(y / 3, i, 9)):
                    a.set(X + q, y, "white" if v > .66 else "s2" if v > .36 else "s1")
                elif (int(X + q) + y) % 2 and abs(q) <= ww + 1.5:
                    a.set(X + q, y, "s2" if v > .4 else "s1")
        for q in range(int(-w * 2.5), int(w * 2.5) + 1):             # the crack it pours from
            yy = max(0, y0) - 1 + 1.4 * noise(q / 2, i, 4) - abs(q) * .12
            a.set(X + q, yy, "k" if abs(q) < w * 1.6 else "r0")
        for p in a.ell(X, y1 - 2, w * 3.4, w * 1.4 + 1):           # dust thrown up where it lands
            if sum(p) % 2 and p[1] % 2:
                a.set(*p, "s2")
    spots = off_pads(pe, pp, [(-6.5, 30, .7), (-5.6, 31, .45), (9.5, 14.5, .55), (-15.5, 22, .9)], .3)
    rocks(c, spots, ["r0", "r0", "r0", "r1", "r2", "r3"], 4, (-.4, .75, -.55))
    B.draw_pads(a, c, ("f0", "f1", "f2", "s1", "s2"))
    B.pad_rims(a, "r0", "f0")
    return underground(a, {"f0", "f1", "f2", "s0", "s1", "s2", "white"})


# ------------------------------------------------------------------ the old tunnels
def km_tunnels():
    """The old tunnels under Tiksi, dug long ago so people could cross unseen: a wide brown chamber, the way on
    shored up with timber and lit by a lamp on its frame, crates left by the wall and a pool. Map: TiksiTunnels."""
    a = BArt(dict(k="50444c", r0="8c6854", r1="a88468", r2="c8a484", r3="e6caa8",
                  f0="a08060", f1="bc9c78", f2="d6ba94", f3="e8d4b0", w0="5478bc", w1="84b0e4",
                  wd0="745040", wd1="a07454", wd2="c8a072", lamp="ffe48c", white="fffff0"))
    c = B.cam(a, 2.4, 34, 138)
    pe, pp = B.pads(c)
    WX = 2.8                                                      # the way on, just right of the enemy's healthbox
    shape = hall_shape(16.0, 32, 4.6, (WX, 3.0, 3.6, 80), .35, 41, 3.5)
    pool = lambda x, z: math.hypot((x + 4.5) / 3.6, (z - 24) / 2.4) + .16 * (noise(x * 1.4, z * 1.4, 5) - .5)

    def flo(x, y, z, lit):
        if y > .7:
            return None
        if pe.inside(x, z, .05) or pp.inside(x, z, .05):
            return "f2"
        q = pool(x, z)
        if q < 1:
            s_ = noise(x * 1.8, 11 * math.log(z), 4)
            return "white" if s_ > .80 else "w1" if s_ > .5 else "w0"
        if q < 1.09:
            return "r0"
        n = fbm(x / 1.3, z / 1.3, 4)
        return "f3" if n > .66 else "f2" if n > .44 else "f1" if lit or n > .3 else "f0"
    dim = {"r3": "r2", "r2": "r1", "r1": "r0", "f3": "f2", "f2": "f1", "f1": "f0", "wd2": "wd1", "wd1": "wd0"}
    R3.render(c, shape, ["r0", "r0", "r1", "r1", "r2", "r3"], (2.2, 1.6, 2.2), 42, (-.42, .38, -.82), .2, flo, .70, .30,
              far=90, near=1.2, floor=-3, shadows=False, ambient=.12, haze=dim_haze(dim, 38, 46))
    darken_far(c, a, 46, "k")
    wood = lambda u, t, px: "wd2" if u < .09 else "wd1" if noise(u * 9, t, 3) < .7 else "wd0"

    def frame(x, z, w, h):
        """Two props and a cap, set into the passage's mouth."""
        for s_ in (-1, 1):
            c.box(x + s_ * w - .2, -.05, z, x + s_ * w + .2, h, z + .36, wood, lambda u, t, px: "wd1", lambda u, t, px: "wd0")
        c.box(x - w - .45, h, z - .05, x + w + .45, h + .42, z + .4, lambda u, t, px: "wd2" if t > .3 else "wd1" if t > .1 else "wd0",
              None, None, lambda u, t, px: "wd2")
    FZ = 31.6
    frame(WX + .1 * FZ, FZ, 3.1, 3.5)
    frame(WX + .1 * 38, 38, 2.9, 3.4)
    L = (WX + .1 * FZ - 1.3, 2.5, FZ - .1)                        # the lamp on its hook
    X, Y, d = c.to(L)
    for p in a.ell(X, Y, 7, 6):                                   # its light on the props and the rock
        up = {"r0": "r1", "r1": "r2", "r2": "r3", "wd0": "wd1", "wd1": "wd2", "k": "r0", "f1": "f2"}
        if sum(p) % 2 and a.get(*p) in up:
            a.set(*p, up[a.get(*p)])
    a.line(X, Y - 3, X, c.to((L[0], 3.1, L[2]))[1], "wd0")
    a.rect(X - 1, Y - 2, 3, 4, "lamp"); a.set(X, Y - 1, "white"); a.rect(X - 1, Y + 2, 3, 1, "wd0")
    from world import crate
    crate(c, -6.4, 22.0, .9, 0, "wd1", "wd2", "wd0"); crate(c, -5.2, 22.8, .8, 0, "wd1", "wd2", "wd0"); crate(c, -6.2, 22.2, .7, .9, "wd1", "wd2", "wd0")
    spots = off_pads(pe, pp, [(-11.5, 14, .8), (11.5, 13, .55), (-3.5, 36, .6), (-10.0, 33, .5)], .25)
    rocks(c, spots, ["r0", "r0", "r1", "r1", "r2", "r3"], 4, (-.3, .7, -.65))
    B.draw_pads(a, c, ("r0", "f1", "f2", "f3", "white"))
    B.pad_rims(a, "r0", "f0")
    return underground(a, {"f0", "f1", "f2", "f3", "w0", "w1", "white"})


# ------------------------------------------------------------------ Tanoby Delta
def stone_slab(c, x, z, w, h, d, seed, gold=("y0", "y1", "y2"), rim=("p0", "p1"), mark=None):
    """One of the Delta's pillars as the art pass left it in the game: a gold slab in a navy border, its face
    carved into three raised square panels, the top face showing. Plain stone here: no letters on the panels."""
    y0, y1, y2 = gold

    def face(s, t, px):
        u, v = s / w, t / h
        e = max(.04, px * .9 / w)                                 # one pixel, as a fraction of the face
        if v > .965:
            return y2
        if u < .10 or u > .90 or v < .04 or v > .935:
            return rim[1] if u < .5 and v > .04 else rim[0]
        k = (.935 - v) / .30                                      # the three panels, from the top
        g = k - int(k)
        if int(k) > 2 or g < .10 or g > .92 or u < .20 or u > .80:
            return y0 if g > .92 or u > .80 else y1               # the frame round the panels
        if g < .10 + e * 1.6 or u < .20 + e:
            return y2                                             # lit top and left edge of a panel
        if g > .92 - e * 1.6 or u > .80 - e:
            return y0
        return y1 if noise(u * 3, v * 5, seed) > .25 else y2
    c.quad((x, -.05, z), (w, 0, 0), (0, h, 0), face)
    c.quad((x + w, -.05, z), (0, 0, d), (0, h, 0), lambda s, t, px: rim[0] if t > h * .93 or t < h * .05 else y0)
    c.quad((x, -.05, z + d), (0, 0, -d), (0, h, 0), lambda s, t, px: rim[1] if t > h * .93 or t < h * .05 else y2)
    c.quad((x, h - .05, z), (w, 0, 0), (0, 0, d), lambda s, t, px: y2)


def time_stone(c, x, z, h, gold, ramp):
    """The TIME stone: a pale crystal obelisk with a pointed top on a low gold base."""
    c.box(x - .75, 0, z - .55, x + .75, .45, z + .55, lambda s_, t, px: gold[1] if t > .3 else gold[0], lambda s_, t, px: gold[2],
          lambda s_, t, px: gold[0], lambda s_, t, px: gold[2])
    shade = lambda s_, y, px: ramp[0] if s_ > .55 else ramp[3] if s_ < -.45 else ramp[2] if s_ < .05 else ramp[1]
    c.cyl(x, z, .48, .44, lambda s_: .44 + h - .9 * abs(s_) ** .8 * h * .26, shade)


def space_stone(c, x, z, r, gold, ramp):
    """The SPACE stone: a round pearl on a gold base."""
    c.cyl(x, z, r * .82, 0, r * .55, lambda s_, y, px: gold[0] if s_ > .5 else gold[2] if s_ < -.4 else gold[1], gold[2])
    c.sphere((x, r * .55 + r * .86, z), r, ramp)


def void_stone(c, x, z, w, h, d, hole, dark):
    """The VOID stone: a dark slab with an oval hole through it near the top."""
    def front(s, t, px):
        if math.hypot((s - w / 2) / (w * .16), (t - h * .70) / (h * .12)) < 1:
            return hole
        if s < max(.05, px) or t > h - max(.05, px):
            return dark[2]
        return dark[1] if s < w * .55 else dark[0]
    c.box(x, 0, z, x + w, h, z + d, front, lambda s_, t, px: dark[2], lambda s_, t, px: dark[0], lambda s_, t, px: dark[2])


def km_tanoby_chamber():
    """Inside one of Tanoby Delta's chambers, as the art pass left them in the game: walls of rough sandstone
    blocks, a sand floor with worn squares, the gold door with its eye and the line cut over it, a gold pillar
    of plain carved panels by the door, and the middle chamber's three stones (TIME's crystal, SPACE's pearl,
    VOID's holed slab). No letters anywhere. Maps: the TanobyDelta_* chambers."""
    a = BArt(dict(k="4c4048", r0="8c6c48", r1="ac8a5c", r2="c8a874", r3="e4c892",
                  f0="c2a266", f1="d8bc80", f2="eacf98", f3="f8e4b4",
                  y0="b89c50", y1="e0c878", y2="f8ecb4", p0="4c5ca0", p1="7c8cc8", g="5c4834",
                  c0="6c7890", c1="a4b4cc", c2="d4e0ec", v0="3c4060", v1="545a7c", v2="70789c"))
    c = B.cam(a, 2.4, 34, 138)
    pe, pp = B.pads(c)
    BZ, XL, XR = 33.5, -15.0, 24.0

    def room(x, y, z):
        inner = max(x - XR + .03 * z, XL - x - .1 * (z - 20), z - BZ)
        return -max(inner, -y) * .7

    def flo(x, y, z, lit):
        if y > .6:
            return None
        if pe.inside(x, z, .05) or pp.inside(x, z, .05):
            return "f2"
        for qx, qz in ((-6.5, 26.0), (-2.5, 30.5), (9.0, 30.5)):     # worn squares in the sand
            if max(abs(x - qx), abs(z - qz) * 1.2) < 1.5 and max(abs(x - qx), abs(z - qz) * 1.2) > 1.5 - max(.12, 2.5 / c.f * z * .5):
                return "f0"
        n = fbm(x / 1.6, z / 1.6, 5)
        return "f3" if n > .64 else "f2" if n > .40 else "f1" if lit or n > .3 else "f0"
    dim = {"r3": "r2", "r2": "r1", "r1": "r0"}
    R3.render(c, room, ["r0", "r0", "r1", "r1", "r2", "r3"], (1.9, 1.2, 1.9), 51, (-.5, .45, -.75), .16, flo, .70, .30,
              far=90, near=1.2, floor=-3, shadows=False, ambient=.10, crack=.10, haze=dim_haze(dim, 80, 90))
    # the door as in the game: a gold slab in a navy frame with the eye on it, gold posts with small navy
    # panels either side, and the lintel with the line cut across it
    DX, DW, DH = 3.4, 3.8, 4.2
    zf = BZ - .45

    def door(s, t, px):
        e = max(.05, px * .9)
        if s < e or s > DW - e or t > DH - e:
            return "p0"
        post = s < .75 or s > DW - .75
        if post:
            q = s if s < .75 else DW - s
            if abs(t - DH * .55) < .45 and .2 < q < .55:
                return "p1" if (int(t / max(.12, px)) + int(q / max(.12, px))) % 2 else "p0"
            return "y2" if q < .2 else "y1"
        if abs(s - .75) < e or abs(s - DW + .75) < e:
            return "p0"
        q = math.hypot((s - DW / 2) / .95, (t - DH * .50) / .52)
        if q < .38:
            return "p0"
        if abs(q - 1) < .2:
            return "p0"
        return "y1" if t > DH * .2 or noise(s * 3, t * 3, 4) > .2 else "y0"
    c.quad((DX, -.05, zf), (DW, 0, 0), (0, DH, 0), door)

    def lintel(s, t, px):
        if abs(t - .45) < max(.05, px * .6):
            return "r0"                                           # the line cut over the door
        if t > 1.1:
            return "y2"
        return "y1" if t > .62 else "y0" if t < .2 else "r3"
    c.quad((DX - .3, DH - .05, zf), (DW + .6, 0, 0), (0, 1.3, 0), lintel)
    stone_slab(c, 9.2, BZ - 1.0, 1.7, 4.8, .6, 3)                 # the pillar by the door
    stone_slab(c, 19.6, BZ - 1.0, 1.7, 4.8, .6, 5)
    time_stone(c, -10.6, 17.0, 3.4, ("y0", "y1", "y2"), ("c0", "c1", "c2", "f3"))
    void_stone(c, -5.4, 27.0, 1.5, 3.0, .5, "k", ("v0", "v1", "v2"))
    space_stone(c, 16.4, 25.0, .95, ("y0", "y1", "y2"), ["c0", "c1", "c2", "f3"])
    B.draw_pads(a, c, ("r0", "f1", "f2", "f3", "y2"))
    B.pad_rims(a, "r0", "f0")
    return underground(a, {"f0", "f1", "f2", "f3"})


def km_tanoby():
    """Tanoby Delta from the beach: the sealed chambers on their islets out in the bright water, domes of pale
    brick, a pillar of Unown writing on the sand. Map: TanobyDelta."""
    a = BArt(dict(sky="b0b8ec", sk2="d8d0f4", haze="f6e4ec", white="ffffff",
                  w0="5c80cc", w1="90b4ec", w2="c4dcf8",
                  s0="d8b878", s1="ecd498", s2="f8ecc0",
                  b0="a08858", b1="d0b878", b2="ecdca0", r1="b88474", r2="d8a890", c0="484860",
                  p0="4c5ca0", p1="7c8cc8", g="5c4834", g0="a08c40", g1="ccb454"))
    hz = 33
    a.bands([(0, "sky"), (14, "sk2"), (27, "haze")])
    sun(a, sx(150), 9, 7, "white", "haze")
    cumulus(a, sx(214), 26, 30, 9, ["sk2", "haze", "white"], 9); cumulus(a, sx(40), 25, 36, 10, ["sk2", "haze", "white"], 5)
    c = B.cam(a, 2.4, hz)
    pe, pp = B.pads(c)
    isles = [(2.4, 43, 7.0, 4.2, 2.1), (22, 40, 5.0, 3.2, 1.5), (-17, 41, 4.6, 3.0, 1.4), (36, 64, 4.4, 3.0, 1.3), (-34, 66, 4.4, 3.0, 1.3)]
    shore = lambda x: 30.5 + 1.4 * math.sin(x / 3.0) + .6 * noise(x / 2, 2, 3)

    def land(x, z, px):
        e = z - shore(x)
        if e < 0:
            n = fbm(x / 2.4, z / 2.4, 4)
            return "s0" if e > -.5 else "s2" if n > .62 else "s1"
        if e < .35:
            return "white"
        for cx, cz, rx, rz, _ in isles:
            q = math.hypot((x - cx) / rx, (z - cz) / rz) + .10 * (noise(x, z, 3) - .5)
            if q < 1:
                return "s1" if q < .88 and noise(x, z, 5) < .66 else "s0"
            if q < 1.07 + px * .5:
                return "white"
        return None
    c.ground(0, land, 120)
    for i, (cx, cz, rx, rz, k) in enumerate(isles):
        R3.render(c, R3.union(R3.ball(cx - .4 * k, 0, cz + 1.4 * k, 2.6 * k, 2.2 * k, 1.3 * k), R3.ball(cx + 1.8 * k, 0, cz + 1.2 * k, 1.6 * k, 1.5 * k, 1.1 * k)),
                  ["r1", "r1", "r1", "r2", "r2", "s1"], (2.2 * k, 1.7 * k, 2.2 * k), 4 + i, (-.6, .6, -.5), .22 * k, lambda x, y, z, lit: "s1" if lit else "s0", .75, .3,
                  far=cz + 8, near=cz - 4, ambient=.08, shadows=False)

        def brick(s_, y, px, k=k):
            if abs(s_) < .36 and y < 1.10 * k:
                return "c0" if abs(s_) < .27 and y < .98 * k else "b0"
            an = math.asin(max(-1, min(1, s_)))
            if y % (.40 * k) < max(.05, px * .9) or (an * 2.4 + int(y / (.40 * k)) % 2 * .5) % 1 < px * 1.1:
                return "b0"
            return "b2" if s_ < -.1 else "b1" if s_ < .7 else "b0"
        for j in range(9):                                        # the dome, in courses
            t = j / 9
            y0, y1 = 1.25 * k + .95 * k * t, 1.25 * k + .95 * k * (t + 1 / 9)
            c.cyl(cx, cz, 1.35 * k * math.sqrt(1 - (t + .02) ** 2), y0, y1 + .02, brick, "b2")
        c.cyl(cx, cz, 1.35 * k, 0, 1.27 * k, brick)
    water(a, c, hz, ("w0", "w1", "w2"), {"r1": "w0", "r2": "w1", "b0": "w0", "b1": "w1", "b2": "w2", "s1": "w1", "s0": "w1", "white": "w2", "haze": "w2"}, .78, 8)
    for y in range(hz, hz + 2):                                   # the far line of the sea, hazy
        for x in range(W):
            if a.get(x, y) in ("w0", "w1"):
                a.set(x, y, "w2" if (x + y) % 3 else "w1")
    stone_slab(c, 21.4, 30.2, 1.7, 5.2, .7, 3, ("b0", "b1", "b2"), ("p0", "p1"))
    B.draw_pads(a, c, ("s0", "s1", "s2", "s2", "white"))
    B.pad_rims(a, "s0", "s1")
    for x, z, sd in ((-11, 13, 2), (13.5, 12, 4), (-7, 24, 6), (17.5, 22, 8)):    # dry gold grass from the shore's edge
        if pe.inside(x, z, .3) or pp.inside(x, z, .3):
            continue
        X, Y, Z = c.to((x, 0, z))
        blades(a, X - 6, X + 7, Y - 1, 7 + 30 / Z, lambda q, X=X: (q - X) / 6, ["g0", "g1", "s2"], sd, 12, 1.3)
    a.night.update(sky="1c2450", sk2="2c3466", haze="40487a", white="d0d4ec", w0="14244c", w1="243c70", w2="3c5890")
    return a


# ------------------------------------------------------------------ Holon
# Which Holon to draw. "game": the three maps as they are in the game today (red-roofed houses, the forest's
# posts and fence, the lake's dark pillars and flat plinth). "g15": the owner's G15 picks (grey stone houses,
# paving and lamps, the volcano and dead trees, the tuned pillars and sphere). Flip this to "g15" when Holon is
# rebuilt to the G15 picks, then rebuild km_holon_lake, km_holon_village and km_mirage_forest. Keys stay the same.
HOLON_LOOK = "game"


def km_holon_lake():
    return km_holon_lake_game() if HOLON_LOOK == "game" else km_holon_lake_g15()


def km_holon_village():
    return km_holon_village_game() if HOLON_LOOK == "game" else km_holon_village_g15()


def km_mirage_forest():
    return km_mirage_forest_game() if HOLON_LOOK == "game" else km_mirage_forest_g15()

def holon_meadow(pe, pp, seed=8, shore=None, edge="g0"):
    def p(x, z, px):
        if shore and shore(x, z) > 0:
            return None
        if shore and shore(x, z) > -.35 - px:
            return edge
        n = fbm(x / 3.2, z / 3.2, seed)
        return "g3" if n > .62 else "g2" if n > .30 else "g1"
    return p


def forest_band(c, z0, z1, x0, x1, n, h, ramp, trunk, seed, keep=None, shape="round"):
    for k in range(n):
        x, z = x0 + (x1 - x0) * _h(k, 1, seed), z0 + (z1 - z0) * _h(k, 2, seed)
        if keep and not keep(x, z):
            continue
        tree(c, x, z, h * (.8 + .4 * _h(k, 3, seed)), ramp, trunk, k + seed, 0, shape)


def km_holon_lake_g15():
    """Holon Lake in the G15 look: the three pillars tuned (their light bands showing) and the sphere up on its
    plinth, with the mint bank, the crystal ridge and the forest as today. Map: HolonLake."""
    a = BArt(dict(sky="84c0f0", sk2="b8dcf8", white="ffffff",
                  g0="4c8c6c", g1="68b088", g2="90c8a8", g3="b8dcc0",
                  t0="3c5c30", t1="588850", t2="a0c888",
                  w0="4a73ac", w1="73bdf6", w2="b8e0fa",
                  p0="404868", p1="586488", p2="8c98b8", p3="c8d4e8"))
    hz = 26
    a.bands([(0, "sky"), (14, "sk2")])
    cumulus(a, sx(60), 14, 40, 9, ["sk2", "white", "white"], 4); cumulus(a, sx(150), 9, 20, 5, ["sk2", "white", "white"], 7)
    c = B.cam(a, 3.4, hz)
    pe, pp = B.pads(c)
    shore = lambda x, z: z - (29.0 + 1.0 * math.sin(x / 2.6) + .5 * noise(x / 2, 1, 3))
    isle = lambda x, z: math.hypot((x + 3) / 6.5, (z - 50) / 3.6) + .08 * (noise(x, z, 3) - .5) - 1
    far = lambda x, z: z - (70 - .05 * abs(x))

    def land(x, z, px):
        if isle(x, z) < 0:
            return "g0" if isle(x, z) > -.1 else "g2" if noise(x, z, 6) > .45 else "g3"
        if far(x, z) > 0:
            return "g1" if noise(x, z, 4) > .5 else "g2"
        return holon_meadow(pe, pp, 8, shore)(x, z, px)
    c.ground(0, land, 140)
    green = ("t0", "t1", "t2")
    forest_band(c, 72, 92, -90, 90, 120, 9, green, ("t0", "t0", "t1"), 3, shape="tall")
    # the jagged ridge of crystal rock along the right
    spires = [R3.spire(16.5 + .3 * k + 1.4 * _h(k, 1, 4), 33 + 3.0 * k, .8 + .4 * _h(k, 2, 4), 4.2 + 4.0 * _h(k, 3, 4) + .3 * k, .06, .9, 1) for k in range(12)]
    R3.render(c, R3.union(*spires), ["p0", "p0", "p1", "p1", "p2", "p3"], (1.0, 1.8, 1.0), 12, (-.6, .5, -.6), .10, far=80, near=25,
              small=.3, ambient=.0, shadows=False, crack=.06)
    # the islet's plinth and sphere, and a pillar in the water
    c.box(-4.2, 0, 49.0, -1.8, 1.0, 50.6, lambda s_, t, px: "p3" if t > .78 else "p2", lambda s_, t, px: "p2", lambda s_, t, px: "p1", lambda s_, t, px: "white")
    c.sphere((-3.0, 1.75, 49.7), .8, ["p1", "p2", "p3", "white"])
    for x, z, h in ((6.0, 36.0, 4.8), (-14.0, 42.0, 4.4), (12.5, 55, 4.4)):
        ring = lambda s_, y, px, h=h: "p0" if s_ > .55 else "p3" if s_ < -.45 else "p2" if s_ < .1 else "p1"
        c.cyl(x, z, .62, -.4, h - .6, lambda s_, y, px, h=h: "p3" if abs(y - h * .55) < .14 else ring(s_, y, px))
        c.cyl(x, z, .82, h - .6, h, ring, "white")
        c.cyl(x, z, .82, -.4, .3, ring)
    water(a, c, hz, ("w0", "w1", "w2"), {"t0": "w0", "t1": "w0", "t2": "w1", "p0": "w0", "p1": "w0", "p2": "w1", "p3": "w2", "white": "w2",
                                         "g1": "w1", "g2": "w1", "g3": "w2", "sk2": "w2"}, .8, 8)
    B.draw_pads(a, c, ("g0", "g1", "g2", "g3", "white"))
    B.pad_rims(a, "g0", "g1")
    blades(a, sx(-8), sx(44), 112, 14, .3, ("g0", "g1", "g2"), 3, 30)
    blades(a, sx(212), sx(250), 104, 12, -.3, ("g0", "g1", "g2"), 5, 22)
    a.night.update(sky="182c54", sk2="284474", white="c8d4ec", w0="14284c", w1="244a7c", w2="3c6494")
    return a


def km_holon_village_g15():
    """Holon Village: the paved ring round the Research Tower, the canal and a wooden bridge over it, street
    lamps, grey stone houses, and the tower with its glass drum and two domes beyond. Map: HolonVillage, with the
    owner's picks for it (grey stone houses, paving, lamps)."""
    a = BArt(dict(sky="84c0f0", sk2="b8dcf8", white="ffffff",
                  g1="68b088", g2="90c8a8", g3="b8dcc0", t0="3c5c30", t1="588850",
                  w0="4a73ac", w1="73bdf6", pv0="bcb498", pv1="d8d0b4", pv2="ece6d0",
                  st0="7c8494", st1="a4acb8", st2="cdd2d8",
                  wd0="845a40", wd1="b08458", gl0="4c7cb4", gl1="9cc8ec", lamp="ffe890"))
    hz = 29
    a.bands([(0, "sky"), (16, "sk2")])
    cumulus(a, sx(70), 19, 44, 10, ["sk2", "white", "white"], 6)
    c = B.cam(a, 2.9, hz)
    pe, pp = B.pads(c)
    c0, c1 = 29.0, 33.4                                           # the canal, near and far bank

    def land(x, z, px):
        if c0 < z < c1:
            return None
        if c0 - .3 < z <= c0 or c1 <= z < c1 + .3:
            return "st0"
        if z < c0:
            n = fbm(x / 2.6, z / 2.6, 5)
            if (z % 1.6) < max(.05, px * 1.2) or ((x + (int(z / 1.6) % 2) * .8) % 1.6) < max(.05, px * 1.2):
                return "pv0" if z > 8 else ("pv1" if n > .4 else "pv0")
            return "pv2" if n > .55 else "pv1"
        if 40 < z < 43 and x > 4:
            return "pv1" if noise(x, z, 3) > .3 else "pv0"        # the ring path beyond the canal
        n = fbm(x / 2.2, z / 2.2, 7)
        return "g3" if n > .58 else "g2" if n > .3 else "g1"
    c.ground(0, land, 160)
    forest_band(c, 74, 96, -80, 90, 110, 8, ("t0", "t1", "g3"), ("t0", "t0", "t1"), 5, shape="tall")
    # the Research Tower: a glass drum round a stone core, columns at the door, two domes on top
    TX, TZ = 22.5, 47.0
    core = lambda s_, y, px: "pv1" if s_ < .3 else "pv0"
    glass = lambda s_, y, px: "st0" if y % 1.6 < px * 1.5 or y > 5.6 else ("gl1" if s_ < -.4 or (s_ < .3 and (int(y / 1.6) % 2)) else "gl0") if (math.asin(max(-1, min(1, s_))) * 4) % 1 > .12 else "st1"
    c.cyl(TX, TZ, 5.4, 0, 6.0, glass, "st1")
    c.cyl(TX, TZ - .8, 4.4, 0, 7.6, core, "pv2")
    for dx in (-2.4, 2.4):
        for j in range(8):
            t = j / 8
            c.cyl(TX + dx, TZ - .6, 1.7 * math.sqrt(1 - (t + .02) ** 2), 7.6 + 1.7 * t, 7.6 + 1.7 * (t + 1 / 8) + .02,
                  lambda s_, y, px: "white" if s_ < -.3 else "pv2" if s_ < .5 else "pv1", "pv2")
    c.box(TX - 1.6, 0, TZ - 5.9, TX + 1.6, 3.4, TZ - 5.4, lambda s_, t, px: "gl0" if .5 < s_ < 2.7 and t < 2.6 else "pv1" if t > 3.0 else "pv2",
          None, None, lambda s_, t, px: "pv2")
    # grey stone houses with slate roofs, left and right of the tower
    def house(x, z, w, d, h):
        brick = lambda s_, t, px: "st0" if t % .5 < px * 1.2 or (s_ + int(t / .5) % 2 * .5) % 1.0 < px * 1.2 else "st2" if t < .2 else "st1"
        win = lambda s_, t, px: ("lamp" if 1.0 < t < 1.9 and abs((s_ % 2.2) - 1.1) < .45 else brick(s_, t, px))
        c.box(x, 0, z, x + w, h, z + d, win, lambda s_, t, px: "st0", lambda s_, t, px: "st0")
        poly3(c, [(x - .3, h, z - .3), (x + w + .3, h, z - .3), (x + w * .5, h + 1.6, z + d * .5)], lambda s_, t, px: "st0" if (t * 3) % 1 > .2 else "st0")
        poly3(c, [(x + w + .3, h, z - .3), (x + w + .3, h, z + d + .3), (x + w * .5, h + 1.6, z + d * .5)], "st0")
    house(9.0, 52.0, 4.4, 3.4, 2.6)
    house(-16.0, 42.0, 4.6, 3.4, 2.6)
    house(-6.5, 48.0, 4.4, 3.4, 2.6)
    house(33.0, 40.0, 4.6, 3.4, 2.6)
    # the canal and a bridge over it
    water(a, c, hz, ("w0", "w1", "white"), {"st0": "w0", "st1": "w1", "st2": "w1", "g2": "w1", "g3": "w1", "pv1": "w1"}, .8, 7)
    c.quad((-60, -.7, c1), (120, 0, 0), (0, .7, 0), lambda s_, t, px: "st2" if t > .55 else "st0" if (s_ % 1.1) < max(.05, px) or t < .12 else "st1")
    plank = lambda s_, t, px: "wd0" if (s_ % .45) < max(.06, px) else "wd1"
    c.quad((7.0, .25, c0 - .5), (2.6, 0, 0), (0, 0, c1 - c0 + 1.0), plank)
    for x in (7.0, 9.6):
        c.box(x - .08, .25, c0 - .5, x + .08, .95, c1 + .5, lambda s_, t, px: "wd1", lambda s_, t, px: "wd0", lambda s_, t, px: "wd0", lambda s_, t, px: "wd1")
    # street lamps along the near bank
    for x in (-3.0, 11.5, 24.0):
        z = c0 - .9
        c.tube((x, 0, z), (x, 2.6, z), .07, .06, ["t0", "st0", "st1"])
        c.box(x - .22, 2.6, z - .22, x + .22, 3.05, z + .22, lambda s_, t, px: "lamp", None, lambda s_, t, px: "st1", lambda s_, t, px: "t0")
    B.draw_pads(a, c, ("pv0", "pv1", "pv2", "pv2", "white"))
    B.pad_rims(a, "pv0", "pv0")
    blades(a, sx(-8), sx(30), 112, 12, .3, ("t1", "g1", "g2"), 3, 22)
    a.glow |= {"lamp"}
    a.night.update(sky="182c54", sk2="284474", white="c8d4ec", w0="14284c", w1="244a7c", gl1="ffe890")
    return a


def km_mirage_forest_g15():
    """Mirage Forest: a clearing in the dense, ancient forest, the ground studded with blue-grey rock, tree ferns
    at the edge, a stand of dead trees and the Giant Stump on the right, and the volcano rising beyond. Map:
    HolonMirageForest, with the owner's picks for it (dead trees, the big volcano after Mt. Chimney)."""
    a = BArt(dict(sk="b4dcd8", sk2="dcf0e8", white="f8fcf8",
                  g1="68b088", g2="90c8a8", g3="b8dcc0",
                  l0="34502c", l1="588850", l2="88b870", l3="c0e0a0",
                  t0="5c4838", t1="806048", t2="a88466",
                  k0="404868", k1="586488", k2="9ca8c4",
                  v0="5c4448", v1="7c5858", v2="9c7c74", v3="c4a498", sm="e4e4e0"))
    hz = 33
    a.bands([(0, "sk"), (20, "sk2")])
    c = B.cam(a, 2.2, hz)
    pe, pp = B.pads(c)

    def volcano(x, z):
        d = math.hypot((x - 46) * .9, z - 120)
        an = math.atan2(z - 120, x - 46)
        rib = .06 * math.sin(an * 9 + 1.3) + .04 * noise(an * 3, d / 6, 5)
        h = 27 * max(0, 1 - d / (62 * (1 + rib))) ** 1.25
        rc = 7.5
        if d < rc:
            h = min(h, 27 * (1 - rc / 62) ** 1.25 - 3.0 * (1 - (d / rc) ** 2))
        return h + .5 * noise(x / 4, z / 4, 7)
    mountain(a, volcano, ["v0", "v1", "v2", "v3"], hz, c.f, 2.2, 50, 200, sx(120), hz + 1, light=(-.7, .45), step=.02, keep=lambda x, y: y < hz + 1)
    peak = 27 * (1 - 7.5 / 62) ** 1.25 - 1.0
    X0, Y0, _ = c.to((46, peak, 120))
    for k in range(30):                                           # a thin plume off the crater, drifting east
        t = k / 29
        px_, py_ = X0 + 2 + 34 * t ** 1.3, Y0 - 1 - 13 * t
        for q in a.ell(px_, py_, 1.6 + 5 * t, 1.2 + 2.6 * t):
            if noise(q[0] / 4, q[1] / 3, 3) > .30 + .35 * t and a.get(*q) in ("sk", "sk2", "white"):
                a.set(*q, "sm" if (q[0] + q[1]) % 2 or t < .5 else "sk2")
    # bare rocky slopes up to it on the right
    l1, l2 = (lambda x: 41 + 2.4 * math.sin(x / 3) - max(0, x - 10) * .15), (lambda x: 52 + 2.6 * math.sin(x / 3.4 + 1))
    t1, t2 = (lambda x, z: 1.3 + max(0, x - 2) * .07 + .4 * math.sin(x / 2.2)), (lambda x, z: 2.8 + max(0, x - 2) * .13 + .6 * math.sin(x / 2.6))
    R3.render(c, R3.union(R3.wall(l1, t1), R3.wall(l2, t2)), ["v0", "v0", "v1", "v1", "v2", "v3"], (2.6, 1.8, 2.6), 9, (-.6, .6, -.5), .28,
              lambda x, y, z, lit: ("g2" if noise(x, z, 4) > .4 else "g1") if lit else "g1", .6, .3, far=90, near=30, rows=(0, 60), ambient=.08)

    def ground(x, z, px):
        n = fbm(x / 3.4, z / 3.4, 8)
        return "g3" if n > .64 else "g2" if n > .3 else "g1"
    c.ground(0, ground, 120)
    leaf, trunk = ("l0", "l1", "l2"), ("t0", "t0", "t1")
    forest_band(c, 34, 60, -70, 2, 70, 9.5, leaf, trunk, 7)               # the deep forest on the left
    for x, z, h, sd in ((-14, 22, 9.0, 31), (-17, 28, 10, 32), (-6, 40, 8.0, 34), (27.5, 27, 8.5, 33)):
        tree(c, x, z, h, leaf, trunk, sd, 0, "round")
    # the stand of dead trees on the slope, and the Giant Stump
    for x, z, h, sd in ((26.0, 34.0, 4.8, 3), (31.0, 38.0, 5.2, 5), (9.5, 38.5, 3.8, 7)):
        c.tube((x, 0, z), (x + .2, h, z), .22, .08, ["k1", "k2", "g3"])
        for k in range(4):
            an = (k / 4 - .4) * 2.2 + _h(k, 1, sd) * .6
            y = h * (.45 + .14 * k)
            c.tube((x + .1, y, z), (x + 1.4 * math.sin(an), y + .9 + .4 * _h(k, 2, sd), z - .2), .08, .03, ["k1", "k2", "g3"])
    ring = lambda s_, y, px: "t0" if s_ > .5 else "t2" if s_ < -.4 else "t1" if (math.asin(max(-1, min(1, s_))) * 5) % 1 > .25 else "t0"
    c.cyl(16.0, 34.0, 2.3, 0, 1.7, ring, "t2")
    X, Y, Z = c.to((16.0, 1.7, 34.0))
    for q in a.ell(X, Y, 2.3 * c.f / Z * .6, 2.3 * c.f / Z * .14):
        a.set(*q, "t1")
    spots = off_pads(pe, pp, [(-6.5, 27, .7), (-5.4, 27.8, .45), (9.5, 14, .6), (-11, 15, .8), (3.0, 29, .5), (16.5, 21, .55)], .3)
    rocks(c, spots, ["k0", "k0", "k1", "k1", "k2", "g3"], 6)
    B.draw_pads(a, c, ("g1", "g1", "g2", "g3", "white"))
    B.pad_rims(a, "g1", "l1")
    for x, z, h, sd in ((-8.6, 12, 1.9, 2), (10.8, 13, 1.8, 5)):      # tree ferns at the clearing's edge
        palm(c, x, z, h, .05, ("l0", "l1", "l2"), ("t0", "t1", "t2"), sd, 0, 14)
    blades(a, sx(-8), sx(40), 112, 14, .3, ("l1", "g1", "g2"), 3, 30)
    a.night.update(sk="1c2c40", sk2="2c4058", white="c0ccd8")
    return a


# ---- Holon as it is in the game today (HOLON_LOOK = "game")
def holon_pillar(c, x, z, h, ramp):
    """A lake pillar as the game has it today: a grey stone column with a cap and a foot and a diamond carved on its
    front, standing dark in the water."""
    p0, p1, p2, p3 = ramp
    ring = lambda s_, y, px: p0 if s_ > .55 else p3 if s_ < -.55 else p2 if s_ < .05 else p1

    def shaft(s_, y, px):
        q = abs(s_) / .55 + abs(y - h * .52) / .50
        if q < 1:                                                 # the carved diamond
            return p0 if q > .55 else p2 if s_ < 0 else p1
        return ring(s_, y, px)
    c.cyl(x, z, .55, -.4, h - .55, shaft)
    c.cyl(x, z, .74, h - .55, h, ring, p3)
    c.cyl(x, z, .70, -.4, .30, ring)


def stone_dome(c, x, z, r, ramp, seed, door=True):
    """One of Holon's rocky domes: a heap of grey rock with a small sealed door in its foot."""
    p0, p1, p2, p3 = ramp
    R3.render(c, R3.union(R3.ball(x, 0, z, r, r * .82, r * .8), R3.ball(x - r * .55, 0, z + .3, r * .55, r * .5, r * .5),
                          R3.ball(x + r * .6, 0, z + .2, r * .5, r * .45, r * .5)),
              [p0, p0, p1, p1, p2, p3], (r * .8, r * .6, r * .8), seed, (-.6, .6, -.5), .20 * r, lambda X, Y, Z, lit: p2 if lit else p1, .7, .3,
              far=z + r + 4, near=z - r - 2, ambient=.08, shadows=False)
    if door:
        def d(s_, t, px):
            q = abs(s_ - .55) / .22 + abs(t - .55) / .22
            if q < 1:
                return p2
            return p0 if s_ < max(.05, px) or s_ > 1.1 - max(.05, px) or t > 1.3 - max(.05, px) else p1
        c.quad((x - .55, -.05, z - r * .8 - .05), (1.1, 0, 0), (0, 1.3, 0), d)


def km_holon_lake_game():
    """Holon Lake as it is in the game today: the mint bank, the wide pale lake with its three dark stone pillars,
    the grassy islet with the flat stone plinth, the jagged crystal ridge on the right, a rocky dome with its
    sealed door and the sand path on the far left, and the forest all round. Map: HolonLake."""
    a = BArt(dict(sky="84c0f0", sk2="b8dcf8", white="ffffff",
                  g0="4c8c6c", g1="68b088", g2="90c8a8", g3="b8dcc0",
                  t0="3c5c30", t1="588850", t2="a0c888",
                  w0="4a73ac", w1="73bdf6", w2="b8e0fa", sd0="d5b46a", sd1="decd83",
                  p0="404868", p1="586488", p2="8c98b8", p3="c8d4e8"))
    hz = 26
    a.bands([(0, "sky"), (14, "sk2")])
    cumulus(a, sx(60), 14, 40, 9, ["sk2", "white", "white"], 4); cumulus(a, sx(150), 9, 20, 5, ["sk2", "white", "white"], 7)
    c = B.cam(a, 3.4, hz)
    pe, pp = B.pads(c)
    shore = lambda x, z: z - (29.0 + 1.0 * math.sin(x / 2.6) + .5 * noise(x / 2, 1, 3))
    isle = lambda x, z: max(abs(x + 3) / 6.4, abs(z - 50) / 3.6) + .05 * (noise(x, z, 3) - .5) - 1     # the islet is square, as on the map
    far = lambda x, z: z - (70 - .05 * abs(x))
    west = lambda x, z: -15.5 - 1.2 * math.sin(z / 4.0) - x                                          # the far-left bank

    def land(x, z, px):
        if isle(x, z) < 0:
            return "g0" if isle(x, z) > -.08 else "g2" if noise(x, z, 6) > .45 else "g3"
        if far(x, z) > 0:
            return "g1" if noise(x, z, 4) > .5 else "g2"
        if shore(x, z) > 0 and west(x, z) > 0:
            if west(x, z) < .3 + px:
                return "g0"
            if abs(x + 21.0) < .8 and z < 48:
                return "sd0" if abs(x + 21.0) > .62 else "sd1"                                # the sand path to the dome
            return "g2" if noise(x / 2, z / 2, 9) > .45 else "g1"
        return holon_meadow(pe, pp, 8, shore)(x, z, px)
    c.ground(0, land, 140)
    green = ("t0", "t1", "t2")
    forest_band(c, 72, 92, -90, 90, 120, 9, green, ("t0", "t0", "t1"), 3, shape="tall")
    stone_dome(c, -22.0, 51.0, 3.0, ("p0", "p1", "p2", "p3"), 17)
    # the jagged ridge of crystal rock along the right
    spires = [R3.spire(16.5 + .3 * k + 1.4 * _h(k, 1, 4), 33 + 3.0 * k, .8 + .4 * _h(k, 2, 4), 4.2 + 4.0 * _h(k, 3, 4) + .3 * k, .06, .9, 1) for k in range(12)]
    R3.render(c, R3.union(*spires), ["p0", "p0", "p1", "p1", "p2", "p3"], (1.0, 1.8, 1.0), 12, (-.6, .5, -.6), .10, far=80, near=25,
              small=.3, ambient=.0, shadows=False, crack=.06)
    # the islet's flat plinth, a hollow in its top and two diamonds on its front
    PX, PZ = -3.0, 49.8

    def front(s_, t, px):
        for dx in (.85, 2.35):
            if abs(s_ - dx) / .30 + abs(t - .36) / .22 < 1:
                return "p1"
        return "p3" if t > .66 else "p2"
    c.box(PX - 1.6, 0, PZ - .8, PX + 1.6, .85, PZ + .8, front, lambda s_, t, px: "p2", lambda s_, t, px: "p1",
          lambda s_, t, px: "p1" if math.hypot((s_ - 1.6) / .95, (t - .85) / .45) < 1 else "white" if t < .25 else "p3")
    for x, z, h in ((6.0, 36.0, 4.4), (-14.0, 42.0, 4.0), (12.5, 55, 4.0)):
        holon_pillar(c, x, z, h, ("p0", "p1", "p2", "p3"))
    water(a, c, hz, ("w0", "w1", "w2"), {"t0": "w0", "t1": "w0", "t2": "w1", "p0": "w0", "p1": "w0", "p2": "w1", "p3": "w2", "white": "w2",
                                         "g1": "w1", "g2": "w1", "g3": "w2", "sk2": "w2"}, .8, 8)
    B.draw_pads(a, c, ("g0", "g1", "g2", "g3", "white"))
    B.pad_rims(a, "g0", "g1")
    blades(a, sx(-8), sx(44), 112, 14, .3, ("g0", "g1", "g2"), 3, 30)
    blades(a, sx(212), sx(250), 104, 12, -.3, ("g0", "g1", "g2"), 5, 22)
    a.night.update(sky="182c54", sk2="284474", white="c8d4ec", w0="14284c", w1="244a7c", w2="3c6494")
    return a


def red_house(c, x, z, w, d, h, seed=1):
    """A Holon house as the game has them today: cream walls with tan corner posts, a red door with a small
    window, a blue window, and a red roof of scalloped tiles with a pale ridge."""
    def wall(s_, t, px):
        e = max(.05, px)
        if s_ < .28 or s_ > w - .28:
            return "wl0"                                          # the corner posts
        if t > h - .22:
            return "st0"                                          # the shadow under the eaves
        dx = w * .34
        if abs(s_ - dx) < .42 and t < 1.55:                       # the red door, its little window
            if abs(s_ - dx) < .24 and 1.0 < t < 1.3:
                return "gl1"
            return "rf0" if abs(s_ - dx) > .42 - e else "rf1"
        if abs(s_ - w * .68) < .55 and .75 < t < 1.55:            # the window
            if abs(s_ - w * .68) > .55 - e or t < .75 + e or t > 1.55 - e:
                return "st0"
            return "st1" if abs(t - 1.15) < e * .6 or abs(s_ - w * .68) < e * .5 else "gl1"
        return "wl1"
    c.box(x, 0, z, x + w, h, z + d, wall, None, lambda s_, t, px: "wl0" if t < h - .22 else "st0", None)
    L = math.hypot(1.45, d * .5 + .35)

    def roof(s_, t, px):
        if t > L - max(.18, px * 1.5):
            return "wl1"                                          # the pale ridge
        if t < max(.06, px):
            return "rf0"
        row = t / .42
        g = row - int(row)
        q = ((s_ + (int(row) % 2) * .3) % .6) / .6
        return "rf0" if g > .78 - .5 * (q - .5) ** 2 * 2.5 else "rf1"
    c.quad((x - .25, h, z - .35), (w + .5, 0, 0), (0, 1.45, d * .5 + .35), roof)
    poly3(c, [(x + w + .25, h, z - .35), (x + w + .25, h, z + d + .35), (x + w + .25, h + 1.45, z + d * .5)], lambda s_, t, px: "rf0")


def km_holon_village_game():
    """Holon Village as it is in the game today: a sand path through the mint grass, a canal with dark rock banks
    and a flat grey stone bridge, red-roofed cream houses and a white fence beyond, the Research Tower on the
    right (tan stone, blue glass at both ends, two cream domes) and the forest behind. Map: HolonVillage."""
    a = BArt(dict(sky="84c0f0", sk2="b8dcf8", white="ffffff",
                  g1="68b088", g2="90c8a8", g3="b8dcc0", t0="405020", t1="588850", t2="a0c888",
                  w0="4a73ac", w1="73bdf6", bk="624152",
                  st0="7b7b8c", st1="bdbdbd", rf0="a43c4c", rf1="cd4152",
                  wl0="cca45c", wl1="e4d088", gl0="4c7cb4", gl1="9cc8ec"))
    hz = 29
    a.bands([(0, "sky"), (16, "sk2")])
    cumulus(a, sx(70), 19, 44, 10, ["sk2", "white", "white"], 6)
    c = B.cam(a, 2.9, hz)
    pe, pp = B.pads(c)
    c0, c1 = 26.8, 32.0                                           # the canal, near and far bank

    def land(x, z, px):
        if c0 < z < c1:
            return None
        if c0 - .25 < z <= c0 or c1 <= z < c1 + max(.25, px * 1.2):
            return "bk"                                           # the dark rock edge of the canal
        e = abs(z - 12.6 - .3 * math.sin(x / 5))
        if e < 1.2:                                               # the sand path
            return "wl0" if e > 1.2 - max(.10, px * 1.2) or (e < .7 and noise(x * 1.5, z * 1.5, 3) > .80) else "wl1"
        n = fbm(x / 2.4, z / 2.4, 7)
        return "g3" if n > .62 else "g2" if n > .3 else "g1"
    c.ground(0, land, 160)
    forest_band(c, 50, 78, -80, 90, 130, 8.5, ("t0", "t1", "t2"), ("t0", "t0", "t1"), 5, shape="tall")
    for x, z, h, sd in ((-22.5, 38, 7, 2), (-20.5, 42, 7.5, 3), (16.0, 44, 7, 4), (18.5, 41, 6.5, 6), (40, 44, 8, 7)):
        tree(c, x, z, h, ("t0", "t1", "t2"), ("t0", "t0", "t1"), sd, 0, "tall")
    # the Research Tower: a long tan front with columns and glass, a glass drum at each end, two domes on top
    TX, TZ = 28.5, 40.5
    glass = lambda s_, y, px: "wl0" if abs(y - 2.3) < .16 or y > 4.3 else ("gl1" if s_ < -.35 else "gl0") if (math.asin(max(-1, min(1, s_))) * 3.2) % 1 > .14 else "st0"
    for dx in (-4.6, 4.6):
        c.cyl(TX + dx, TZ + 1.4, 1.7, 0, 4.6, glass, "wl1")

    def front(s_, t, px):
        e = max(.05, px)
        if t > 4.1:
            return "wl1" if t < 4.55 else "wl0"
        k = (s_ + .2) % 1.6
        if k < .5:
            return "wl1" if k > e else "wl0"                      # the columns
        if abs(s_ - 4.6) < .55 and t < 1.7:
            return "st0" if t < 1.6 else "wl0"                    # the door
        if 2.6 < t < 3.6 or .5 < t < 1.6:
            return "gl1" if (t > 3.3 or (1.3 < t < 1.6)) else "gl0"
        return "wl0"
    c.box(TX - 4.6, 0, TZ, TX + 4.6, 4.7, TZ + 2.8, front, None, None,
          lambda s_, t, px: "wl0" if (t % .5) < max(.06, px) else "wl1")
    for dx in (-3.6, 3.6):
        c.sphere((TX + dx, 5.5, TZ + 2.0), 1.25, ["wl0", "wl1", "white", "white"])
        c.sphere((TX + dx + (1.3 if dx > 0 else -1.3), 4.95, TZ + 1.0), .45, ["wl0", "wl1", "white", "white"])
    # red-roofed houses and a white fence beyond the canal
    for x, z, w, sd in ((-16.0, 35.5, 4.0, 1), (-6.0, 39.0, 4.0, 2), (10.0, 36.0, 4.0, 3), (-29.5, 39.0, 4.0, 4)):
        red_house(c, x, z, w, 3.0, 2.2, sd)
    for k in range(13):                                           # the fence, a rail and pickets
        x = -10.5 + k * .55
        c.box(x, 0, 34.0, x + .16, .85, 34.1, lambda s_, t, px: "white" if t > .7 else "st1", None, lambda s_, t, px: "st0", None)
    c.quad((-10.5, .45, 33.98), (7.0, 0, 0), (0, .14, 0), lambda s_, t, px: "st0")
    # the canal and the grey stone bridge over it
    water(a, c, hz, ("w0", "w1", "white"), {"st0": "w0", "st1": "w1", "g2": "w1", "g3": "w1", "rf1": "w0", "wl1": "w1", "bk": "w0", "wl1": "w1"}, .8, 7)

    def deck(s_, t, px):
        return "st0" if abs(s_ - 1.5) < max(.05, px * .7) else "st1"
    c.quad((.5, .2, c0 - .6), (3.0, 0, 0), (0, 0, c1 - c0 + 1.2), deck)
    c.quad((.5, -.6, c0 - .6), (3.0, 0, 0), (0, .8, 0), lambda s_, t, px: "st0" if (s_ % .5) < max(.06, px) else "st1")
    for x in (.5, 3.34):
        c.box(x, .2, c0 - .6, x + .16, .62, c1 + .6, lambda s_, t, px: "white", lambda s_, t, px: "st0", lambda s_, t, px: "st0", lambda s_, t, px: "white")
    B.draw_pads(a, c, ("g1", "g1", "g2", "g3", "white"))
    B.pad_rims(a, "g1", "t1")
    blades(a, sx(-8), sx(30), 112, 12, .3, ("t1", "g1", "g2"), 3, 22)
    a.night.update(sky="182c54", sk2="284474", white="c8d4ec", w0="14284c", w1="244a7c", gl1="ffe890")
    return a


def km_mirage_forest_game():
    """Mirage Forest as it is in the game today: a mint clearing walled in by the dense forest, the four grey
    stone posts and the rail fence between them, two big rock mounds at the back, boulders and red flowers, a
    patch of tall grass, and slate crystal spikes on the right. Map: HolonMirageForest."""
    a = BArt(dict(sk="a8d8e8", sk2="d4ecf0", white="ffffff",
                  g1="68b088", g2="90c8a8", g3="b8dcc0", t0="405020", t1="588850", t2="a0c888",
                  k0="404868", k1="586488", k2="8c98b8", k3="c8d4e8",
                  f0="624152", f1="9c7373", rd="cd4152", rp="f0a8a0"))
    hz = 33
    a.bands([(0, "sk"), (20, "sk2")])
    c = B.cam(a, 2.2, hz)
    pe, pp = B.pads(c)

    def ground(x, z, px):
        n = fbm(x / 3.0, z / 3.0, 8)
        if noise(x * 2.4, z * 2.4, 13) > .87:
            return "g3"
        return "g3" if n > .64 else "g2" if n > .3 else "g1"
    c.ground(0, ground, 120)
    leaf, trunk = ("t0", "t1", "t2"), ("t0", "t0", "t1")
    forest_band(c, 44, 66, -70, 70, 110, 9.0, leaf, trunk, 7, shape="tall")              # the forest round the back
    forest_band(c, 20, 44, -60, -13, 40, 9.0, leaf, trunk, 9, shape="tall")              # and down the left
    forest_band(c, 22, 44, 29, 60, 34, 9.0, leaf, trunk, 11, shape="tall")               # and the right
    # two big rock mounds at the back of the clearing
    for x, z, r, sd in ((-8.0, 37.0, 2.8, 3), (18.5, 38.5, 3.0, 5)):
        R3.render(c, R3.union(R3.ball(x, 0, z, r, r * 1.05, r * .9), R3.ball(x + r * .5, 0, z + .3, r * .6, r * .6, r * .6)),
                  ["k0", "k0", "k1", "k1", "k2", "k3"], (r * .7, r * .6, r * .7), sd, (-.6, .6, -.5), .22 * r, lambda X, Y, Z, lit: "k2" if lit else "k1",
                  .7, .3, far=z + r + 4, near=z - r - 2, ambient=.08, shadows=False)
    # the four stone posts, square, a lit top and a glint down the front
    def post(x, z, h=2.2):
        e = .62

        def f(s_, t, px):
            if t > h - max(.12, px * 1.2):
                return "k3"
            if abs((s_ - .1) - (t - .4) * .35) < max(.06, px * .7) and .5 < t < 1.4:
                return "k3"
            return "k2" if s_ < max(.06, px) else "k1"
        c.box(x, 0, z, x + e, h, z + e, f, None, lambda s_, t, px: "k0", lambda s_, t, px: "k3")
    for x, z in ((-3.6, 32.5), (13.2, 32.5), (-5.0, 24.0), (15.5, 24.0)):
        post(x, z)
    # the rail fence across the clearing, between the two pairs
    FZ = 28.0
    for k in range(25):
        x = -3.9 + k * .7
        c.box(x, 0, FZ, x + .24, .85, FZ + .1, lambda s_, t, px: "f1" if s_ < .07 else "f0", None, lambda s_, t, px: "f0", None)
    for y in (.2, .66):
        c.quad((-4.2, y, FZ - .02), (17.8, 0, 0), (0, .12, 0), lambda s_, t, px: "k3" if t > .06 else "k1")
    for x in (-4.3, 13.4):
        c.box(x, 0, FZ - .05, x + .2, 1.0, FZ + .12, lambda s_, t, px: "white", None, lambda s_, t, px: "k1", lambda s_, t, px: "white")
    # slate crystal spikes standing in the grass on the right
    for x, z, h, lean, sd in ((22.5, 28.5, 2.6, .25, 1), (26.0, 33.0, 3.0, .3, 2), (23.5, 35.5, 2.4, .2, 3)):
        R3.render(c, R3.spire(x, z, .55, h, lean, .9, .7), ["k0", "k0", "k1", "k1", "k2", "k3"], (.7, 1.2, .7), sd, (-.6, .5, -.6), .08,
                  far=z + 3, near=z - 3, small=.3, ambient=.0, shadows=False, crack=.05)
    spots = off_pads(pe, pp, [(4.5, 35.5, .55), (-9.0, 21.0, .5), (19.5, 21.0, .5), (-12.5, 30.0, .45)], .3)
    rocks(c, spots, ["k0", "k0", "k1", "k1", "k2", "k3"], 6)
    for x, z, sd in ((-8.0, 26.0, 1), (-6.8, 26.2, 2), (9.0, 31.0, 3), (10.2, 31.3, 4)):         # red flowers
        X, Y, Z = c.to((x, 0, z))
        for k in range(3):
            q = (X + (k - 1) * 1.6, Y - 1 - (k % 2))
            a.set(int(q[0]), int(q[1]), "rd")
            if k == 1:
                a.set(int(q[0]), int(q[1]) - 1, "rp")
    B.draw_pads(a, c, ("g1", "g1", "g2", "g3", "white"))
    B.pad_rims(a, "g1", "t1")
    X0, X1 = c.to((-12.0, 0, 16.0))[0], c.to((-6.5, 0, 16.0))[0]                         # the tall grass patch, near left
    blades(a, X0, X1, c.to((-9, 0, 16.0))[1] + 1, 9, .25, ("t1", "g1", "t2"), 7, 22)
    blades(a, sx(-8), sx(40), 112, 14, .3, ("t1", "g1", "g2"), 3, 30)
    a.night.update(sk="1c2c40", sk2="2c4058", white="c0ccd8")
    return a


PLACES = [("km_drake_cave", "Mt. Drake (inside)", km_drake_cave), ("km_drake_side", "Mt. Drake (faces)", km_drake_side),
          ("km_frigo_cave", "Frigo Cave", km_frigo_cave), ("km_frigo_outside", "Frigo Cave (outside)", km_frigo_outside),
          ("km_gavani", "Gavani Path", km_gavani), ("km_ferrum", "Ferrum Shrine", km_ferrum), ("km_regolis", "Regolis Shrine", km_regolis),
          ("km_tunnels", "Old Tunnels", km_tunnels), ("km_tanoby_chamber", "Tanoby Delta (chambers)", km_tanoby_chamber),
          ("km_tanoby", "Tanoby Delta", km_tanoby), ("km_holon_lake", "Holon Lake", km_holon_lake),
          ("km_holon_village", "Holon Village", km_holon_village), ("km_mirage_forest", "Mirage Forest", km_mirage_forest)]

WHERE = dict(km_drake_cave=["MAPSEC_MT_DRAKE"],
             km_drake_side=["MAP_MT_DRAKE_NORTH_FACE", "MAP_MT_DRAKE_WEST_FACE", "MAP_MT_DRAKE_SOUTH_FACE", "MAP_MT_DRAKE_PEAK"],
             km_frigo_cave=["MAPSEC_FRIGO_CAVE"], km_frigo_outside=["MAP_FRIGO_CAVE_EXTERIOR"],
             km_gavani=["MAPSEC_GAVANI_PATH"], km_ferrum=["MAPSEC_FERRUM_SHRINE"], km_regolis=["MAPSEC_REGOLIS_SHRINE"],
             km_tunnels=["MAPSEC_OLD_TUNNELS"], km_tanoby_chamber=["MAPSEC_TANOBY_DELTA"], km_tanoby=["MAP_TANOBY_DELTA"],
             km_holon_lake=["MAPSEC_HOLON_LAKE"], km_holon_village=["MAPSEC_HOLON_VILLAGE"], km_mirage_forest=["MAPSEC_MIRAGE_FOREST"])
SAT = dict(km_regolis=.30)
