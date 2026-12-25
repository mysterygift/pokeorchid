"""Previews for the special places added on dev after the Sevii previews: the Battle Garden, Resort Gorgeous, Navel Rock,
Faba's laboratory, the Abyssal Ruins and Kantu Cave. Each is drawn from its finished map.

No Lugia, Ho-Oh, Kyogre, Groudon or Maxie in any of these, and no Regis in the ruins. They're surprises.
"""
import math

from kit import Art, H, W, _h, noise
from persp import Cam
import rock3d as R3
from scenes_home import Tilt, sheet, tri
from scenes_sevii import BAYER, Spot, low, mist, plume, wisp
from scenes_sevii_old import dim, edges, script
from scenes_v2 import cumulus
from world import fbm, poly3, puff, tree, water


def hip_roof(c, cx, z0, hw, hd, y0, h, up, tones, ridge, rib, tails=True, inx=None):
    """A Chinese hipped roof with a hollow curve and corners that lift. tones = dark, mid, light tiles; the ridge curls up at both ends."""
    inx = hw * .55 if inx is None else inx
    inz = hd / 2
    rise = lambda v: h * (.40 * v + .60 * v * v)
    lift = lambda e, v: up * abs(e) ** 4 * (1 - v) ** 2

    def tiles(lit):
        def p(x, y, z, px, lit=lit):
            q = ((x - cx) / .34 if lit != 0 else (z - z0) / .34) % 1
            k = (1, 2, 0)[lit + 1] if lit != 1 else 2
            if px > .05 and q < .3:
                return tones[max(0, k - 1)]
            return tones[max(0, k - 1)] if q < .28 else tones[k]
        return p
    front = lambda u, v: (cx + (2 * u - 1) * (hw - inx * v), y0 + rise(v) + lift(2 * u - 1, v), z0 + inz * v)
    sheet(c, front, 18, 6, tiles(0))
    for sg in (-1, 1):
        side = lambda u, v, sg=sg: (cx + sg * (hw - inx * v), y0 + rise(v) + lift(2 * u - 1, v), z0 + inz * v + u * (hd - 2 * inz * v))
        sheet(c, side, 10, 6, tiles(sg))
    sheet(c, lambda u, v: (front(u, 0)[0], front(u, 0)[1] - .18 * (1 - v), z0 - .01), 18, 1, lambda *_: tones[0])        # the eave's edge
    for sg in (-1, 1):                                            # the pale rib down each front corner, curling up at the tip
        pts = [front((sg + 1) / 2, v / 8) for v in range(9)]
        x, y, z = pts[0]
        pts = [(x + sg * .28, y + .38, z - .12)] + [(p[0], p[1] + .06, p[2] - .02) for p in pts]
        for p, q in zip(pts, pts[1:]):
            c.tube(p, q, .07, .07, rib)
    if tails:
        top = y0 + h + .08
        xr, zr = hw - inx, z0 + inz
        pts = [(cx - xr + .02, top, zr), (cx + xr - .02, top, zr)]
        c.tube(pts[0], pts[1], .12, .12, ridge)
        for sg in (-1, 1):                                        # the swallowtails
            x0 = cx + sg * xr
            curl = [(x0, top, zr), (x0 + sg * .26, top + .05, zr), (x0 + sg * .46, top + .18, zr), (x0 + sg * .58, top + .36, zr)]
            for k, (p, q) in enumerate(zip(curl, curl[1:])):
                c.tube(p, q, .14 - .02 * k, .12 - .02 * k, ridge)


def lantern(c, x, z, s, tones, glow=None):
    """A stone lantern: foot, post, lamp box with its window, and a little roof. tones = dark, mid, light."""
    d, m, l = tones
    side = lambda *_: d
    c.box(x - .34 * s, 0, z - .34 * s, x + .34 * s, .22 * s, z + .34 * s, lambda *_: m, side, side, lambda *_: l)
    c.box(x - .13 * s, .22 * s, z - .13 * s, x + .13 * s, 1.0 * s, z + .13 * s, lambda u, t, px: l if u < .07 * s else m, side, side, lambda *_: l)
    c.box(x - .36 * s, 1.0 * s, z - .36 * s, x + .36 * s, 1.1 * s, z + .36 * s, lambda *_: m, side, side, lambda *_: l)
    win = lambda u, t, px: (glow or d) if .2 * s < u < .52 * s and .1 * s < t < .38 * s else l if u < .08 * s else m
    c.box(x - .30 * s, 1.1 * s, z - .30 * s, x + .30 * s, 1.58 * s, z + .30 * s, win, side, lambda u, t, px: d, lambda *_: l)
    tip = (x, 2.0 * s, z)
    for k, (a, b) in enumerate((((-1, -1), (1, -1)), ((-1, 1), (-1, -1)), ((1, -1), (1, 1)))):
        p0 = (x + a[0] * .5 * s, 1.58 * s, z + a[1] * .5 * s); p1 = (x + b[0] * .5 * s, 1.58 * s, z + b[1] * .5 * s)
        tri(c, (p0, p1, tip), lambda *_, k=k: (m, l, d)[k])
    c.sphere((x, 2.08 * s, z), .09 * s, [d, m, l])


# ------------------------------------------------------------------ the Battle Garden
def battle_garden():
    """The Pavilion garden: the green-roofed pavilion between its lanterns, the willow over its pond, and a moon gate in the white wall
    through to the next garden."""
    a = Art(dict(s1="8cc0ec", s2="c8e4f4", white="fcfcf4", k0="707880", k1="b0b4b0", r0="2c6c58", r1="3c9070", r2="70bc90",
                 p0="8c3830", p1="d05c44", g0="3c7444", g1="64a454", g2="a0d070", t1="e0cc94", w0="4c80c4"))
    c = Cam(a, (-7.0, 1.75, -15.0), .23, 214, 120, 54)
    a.bands([(0, "s1"), (30, "s2")])
    cumulus(a, 40, 34, 46, 12, ["s2", "white", "white"], 4); cumulus(a, 196, 30, 40, 11, ["s2", "white", "white"], 9)
    GX, GY, GR, WZ = 8.4, 1.55, 1.42, 6.0                        # the moon gate in the back wall

    def path(x, z):
        return abs(x + 1.9 - .06 * z) < .95 and z < -1.2 or (-3.4 < z < -1.6 and -1 < x < GX) or (abs(x - GX) < .85 and -3 < z < 14)

    def pond(x, z, cx=-7.8, cz=-1.4, rx=3.0, rz=2.2):
        return ((x - cx) / rx) ** 2 + ((z - cz) / rz) ** 2

    def bed(x, z):
        return 1.2 < x < 4.6 and -5.6 < z < -3.0 or -9.4 < x < -5.4 and -10.2 < z < -7.6

    def ground(x, z, px):
        q = pond(x, z)
        if q < 1:
            v = noise(x * 1.6, z * 3.2, 3)
            return "s2" if v > .70 else "w0" if q < .78 else "k1"
        if q < 1.18:
            return "k1" if _h(int(x * 4), int(z * 4), 2) > .3 else "k0"
        lq = ((x - 9.9) / 2.2) ** 2 + ((z - 10.8) / 1.5) ** 2   # the lotus pond in the next garden, seen through the gate
        if z > WZ and lq < 1:
            return "p1" if _h(int(x * 3), int(z * 3), 4) > .82 else "g1" if _h(int(x * 3), int(z * 3), 5) > .72 else "w0"
        if bed(x, z):
            return "g0"
        if path(x, z):
            return "k1" if _h(int(x * 6), int(z * 6), 7) > .86 else "t1"
        v = fbm(x * .5, z * .5, 6)
        return "g2" if v > .58 else "g1" if v > .30 else "g0"
    c.ground(0, ground, 90)

    def wall(s, t, px):                                           # the long white wall; s runs from x = -40
        x = s - 40
        d = math.hypot(x - GX, t - GY)
        if d < GR:
            return None
        if d < GR + .2:
            return "k1"
        if t < .34:
            return "k1" if t > .06 else "k0"
        return "k1" if t > 3.0 and noise(x, 1, 3) > .4 else "white"
    c.quad((-40, 0, WZ), (80, 0, 0), (0, 3.2, 0), wall)
    for k in range(32):                                           # the round reveal through the wall's thickness
        a0, a1 = 2 * math.pi * k / 32, 2 * math.pi * (k + 1) / 32
        am = (a0 + a1) / 2
        lit = .6 * math.cos(am) - .62 * math.sin(am)
        pts = [(GX + GR * math.cos(q), GY + GR * math.sin(q), z) for q, z in ((a0, WZ), (a1, WZ), (a1, WZ + .5), (a0, WZ + .5))]
        poly3(c, pts, "white" if lit > .25 else "k1" if lit > -.4 else "k0")
    for k in range(2):                                            # the green tiled coping along the top
        z0 = WZ - .28 + k * .78
        poly3(c, [(-40, 3.2, z0), (40, 3.2, z0), (40, 3.55, WZ + .25), (-40, 3.55, WZ + .25)], lambda s, t, px: "r0" if s % .3 < .1 else "r1" if k else "r2")
    c.tube((-40, 3.58, WZ + .25), (40, 3.58, WZ + .25), .09, .09, ["r0", "r1", "r2"])
    c.quad((-40, 3.02, WZ - .29), (80, 0, 0), (0, .18, 0), lambda s, t, px: "r0")
    for k, (x, z, h) in enumerate(((-14, 9.5, 6.4), (-9.6, 10.5, 7.2), (-5.4, 9.2, 5.8), (-1.6, 10.8, 6.6), (2.8, 9.6, 6.0), (9.6, 9.0, 6.4), (13.0, 10.6, 7.0),
                                   (6.8, 13.6, 5.2), (16.4, 9.4, 6.0), (-18, 10, 6.2))):
        tree(c, x, z, h, ("g0", "g1", "g2"), ("k0", "k0", "k1"), 30 + k)

    # the pavilion: white stone base, red posts, a green roof with swallowtail ridges
    PX, PZ, PW, PD = -2.2, -.8, 2.5, 3.8
    c.box(PX - PW - .2, 0, PZ, PX + PW + .2, .55, PZ + PD, lambda u, t, px: "k1" if t < .12 else "white", lambda *_: "k1", lambda *_: "k1", lambda *_: "white")
    for k in range(3):                                            # steps up to it
        c.box(PX - .9, 0, PZ - .32 * (3 - k), PX + .9, .18 * (k + 1), PZ, lambda u, t, px: "k1" if t < .05 else "white", lambda *_: "k1", lambda *_: "k1", lambda *_: "white")
    c.box(PX - PW + .25, .55, PZ + PD - .32, PX + PW - .25, 2.25, PZ + PD - .3, lambda u, t, px: "p0" if (u * 3.4) % 1 < .22 or (t * 3.4) % 1 < .22 else "k0")       # lattice screen at the back
    for x, z in ((PX - PW + .25, PZ + .3), (PX + PW - .25, PZ + .3), (PX - PW + .25, PZ + PD - .5), (PX + PW - .25, PZ + PD - .5)):
        c.tube((x, .55, z), (x, 2.45, z), .13, .13, ["p0", "p1", "p1"])
    c.box(PX - PW + .1, 2.15, PZ + .2, PX + PW - .1, 2.45, PZ + .4, lambda u, t, px: "p0" if t < .08 else "p1", lambda *_: "p0", lambda *_: "p0", lambda *_: "p1")       # the beam
    c.box(PX - 1.0, .55, PZ + 1.4, PX + 1.0, 1.05, PZ + 2.2, lambda *_: "k1", lambda *_: "k0", lambda *_: "k0", lambda *_: "white")       # a stone table inside
    hip_roof(c, PX, PZ - .55, PW + .95, PD + 1.1, 2.4, 1.75, .7, ("r0", "r1", "r2"), ["r0", "r1", "r2"], ["k1", "white", "white"])

    lantern(c, -5.6, -2.2, 1.0, ("k0", "k1", "white"))
    lantern(c, .6, -2.2, 1.0, ("k0", "k1", "white"))

    # the willow over the pond
    wx, wz = -8.6, .2
    c.tube((wx + .3, 0, wz), (wx - .1, 2.0, wz), .22, .15, ["k0", "k0", "k1"])
    c.tube((wx - .1, 1.8, wz), (wx - 1.2, 3.0, wz - .2), .1, .07, ["k0", "k0", "k1"])
    c.tube((wx - .1, 1.9, wz), (wx + 1.0, 3.2, wz - .2), .1, .07, ["k0", "k0", "k1"])
    for k, (dx, dy, r) in enumerate(((0, 3.5, 1.3), (-1.4, 3.1, 1.0), (1.4, 3.2, 1.0), (-.6, 3.9, .9), (.7, 3.9, .9))):
        puff(c, (wx + dx, dy, wz - .1 * k), r, ("g0", "g1", "g2"), 60 + k, 1.3)
    for k in range(46):                                           # strands hanging almost to the water
        u = (k + .5) / 46
        x0 = wx - 2.5 + 5.0 * u + .2 * (_h(k, 1, 8) - .5)
        top = 3.3 - 1.0 * abs(u - .5) ** 1.4
        low_ = .5 + 1.6 * abs(u - .5) ** 1.3 + .9 * _h(k, 2, 8)
        zz = wz - 1.1 * math.sin(math.pi * u) - .1
        sway = .3 * (u - .5)
        col = ("g1", "g2", "g0")[int(_h(k, 3, 8) * 3)]
        c.path([(x0, top, zz), (x0 + sway * .5, (top + low_) / 2, zz), (x0 + sway, low_, zz)], col)

    for k in range(70):                                           # flowers in the beds
        x, z = (1.4 + 3.0 * _h(k, 1, 11), -5.4 + 2.2 * _h(k, 2, 11)) if k < 40 else (-9.2 + 3.6 * _h(k, 1, 11), -10.0 + 2.2 * _h(k, 2, 11))
        puff(c, (x, .28, z), .34, ("g0", "g1", "g2"), 80 + k, 1.4)
    for k in range(200):
        x, z = (1.4 + 3.0 * _h(k, 3, 12), -5.4 + 2.2 * _h(k, 4, 12)) if k < 110 else (-9.2 + 3.6 * _h(k, 3, 12), -10.0 + 2.2 * _h(k, 4, 12))
        sx, sy, zz = c.to((x, .52, z))
        col = ("p1", "white", "t1")[k % 3] if k < 110 else ("p1", "t1")[k % 2]
        c.put(sx, sy, zz - .3, col)
        if zz < 9:
            c.put(sx + 1, sy, zz - .3, col)
    for k, (x, z, h) in enumerate(((-16.0, -6.0, 5.6), (-15.0, -1.0, 6.0), (-14.2, 3.4, 5.8), (12.4, -4.0, 5.6), (13.2, .8, 6.2), (11.4, 4.2, 5.4))):
        tree(c, x, z, h, ("g0", "g1", "g2"), ("k0", "k0", "k1"), 90 + k)
    return a


# ------------------------------------------------------------------ Resort Gorgeous
def resort_gorgeous():
    """From the water, coming in on Surf: the grand hotel on its islet, every lounger empty, and the rock with Lost Cave in it off to the right."""
    a = Art(dict(s1="94c4f0", white="fcfcf4", w0="4c78c8", w1="7cacec", t0="c0a070", t1="ecdca8", y0="8c5c38", y1="c08c48", y2="ecc470",
                 k0="545870", k1="a8a4a0", g0="3c7c50", g1="68b060", g2="a8d878", p="d86048"))
    c = Cam(a, (-3.0, 5.8, -36.0), .04, 286, 120, 46)
    a.bands([(0, "s1"), (42, "white")])
    cumulus(a, 30, 40, 50, 14, ["s1", "white", "white"], 7); cumulus(a, 214, 40, 44, 13, ["s1", "white", "white"], 12)
    LIT = (-.6, .62, -.5)

    def isle(x, z):
        """How far inside the land: > 0 is land. The resort's islet and the two small ones."""
        main = 1 - max(abs(x) / (13.5 + 1.2 * math.sin(z / 2.3) + .6 * noise(z / 1.7, 2, 3)), abs(z - 5.5) / (11.0 + .8 * math.sin(x / 2.7)))
        left = 1 - math.hypot((x + 19.5) / 3.0, (z - 15) / 2.8)
        right = 1 - math.hypot((x - 17.6) / 3.8, (z - 16) / 3.4)
        return max(main, left, right)
    lawn = lambda x, z: abs(x) < 10.2 and .6 < z < 15

    def path(x, z):
        return abs(x) < .9 and z < 6 or abs(x) < 1.6 and z < 5.2 and z > 3.6

    def land(x, z, px):
        q = isle(x, z)
        if q < 0:
            return None
        if lawn(x, z) and not path(x, z):
            if 2.8 < z < 4.8 and 1.8 < abs(x) < 7.6:              # flower beds before the doors
                return "p" if _h(int(x * 5), int(z * 5), 3) > .6 else "y2" if _h(int(x * 5), int(z * 5), 4) > .7 else "g0"
            v = fbm(x * .6, z * .6, 4)
            return "g2" if v > .62 else "g1" if (int(x / .9) + int(z / .9)) % 2 or v > .4 else "g0"
        if q < .06:
            return "t0"
        return "t1" if _h(int(x * 4), int(z * 4), 5) > .08 else "t0"
    c.ground(.25, land, 120)

    # the hotel
    X0, X1, Z0, Z1, Y0, HT = -8.2, 8.2, 6.4, 12.4, .25, 4.7
    BAY = 1.16

    def facade(s, t, px, x0=X0, n=0):
        x = x0 + s
        if t < .3:
            return "k1"
        if 2.35 < t < 2.6 or t > HT - .3:
            return "white" if t > 2.5 or t > HT - .3 else "k1"
        fl = 0 if t < 2.35 else 1
        u = (x - X0) % BAY
        lo, hi = (.75, 2.05) if fl == 0 else (2.95, 4.05)
        if .32 < u < .84 and lo < t < hi:
            if fl == 1 and t < lo + .18:
                return "k1"                                       # a balcony rail
            return "w1" if t > hi - .25 or u < .42 else "k0"
        return "white" if u < .16 else "t1"
    c.quad((X0, Y0, Z0), (X1 - X0, 0, 0), (0, HT, 0), facade)
    c.quad((X0, Y0, Z1), (0, 0, Z0 - Z1), (0, HT, 0), lambda s, t, px: facade(s * BAY / 1.16, t, px) if t > .3 and s % BAY > .3 else "t1" if t > .3 else "k1")
    for x0, x1 in ((X0 - .3, X0 + 2.5), (X1 - 2.5, X1 + .3)):    # the two end pavilions stand a little forward and higher
        c.box(x0, Y0, Z0 - .8, x1, Y0 + HT + .5, Z0 + 1.0, lambda s, t, px, x0=x0: facade(s + .5, t * .95, px, x0) if t < HT + .2 else "white",
              lambda s, t, px: "t1" if t > .3 else "k1", lambda s, t, px: "k1", lambda *_: "white")
        cx, top = (x0 + x1) / 2, Y0 + HT + .5
        for k, (p0, p1) in enumerate((((x0 - .25, Z0 - 1.05), (x1 + .25, Z0 - 1.05)), ((x0 - .25, Z0 + 1.25), (x0 - .25, Z0 - 1.05)), ((x1 + .25, Z0 - 1.05), (x1 + .25, Z0 + 1.25)))):
            tri(c, ((p0[0], top, p0[1]), (p1[0], top, p1[1]), (cx, top + 1.9, Z0 + .1)), lambda x, y, z, px, k=k: ("y0" if (x * 3) % 1 < .3 else "y1", "y2" if (z * 3) % 1 > .3 else "y1", "y0")[k])

    def roofpaint(lit):
        return lambda s, t, px: ("y0" if s % .42 < .14 else ("y1", "y2", "y0")[lit]) if lit != 2 else ("y0" if s % .42 < .2 else "y1")
    E = .5
    poly3(c, [(X0 - E, Y0 + HT, Z0 - E), (X1 + E, Y0 + HT, Z0 - E), (X1 - 4.0, Y0 + HT + 3.0, (Z0 + Z1) / 2), (X0 + 4.0, Y0 + HT + 3.0, (Z0 + Z1) / 2)], roofpaint(0))
    poly3(c, [(X0 - E, Y0 + HT, Z1 + E), (X0 - E, Y0 + HT, Z0 - E), (X0 + 4.0, Y0 + HT + 3.0, (Z0 + Z1) / 2)], roofpaint(1))
    poly3(c, [(X1 + E, Y0 + HT, Z0 - E), (X1 + E, Y0 + HT, Z1 + E), (X1 - 4.0, Y0 + HT + 3.0, (Z0 + Z1) / 2)], roofpaint(2))
    c.quad((X0 - E, Y0 + HT - .2, Z0 - E), (X1 - X0 + 2 * E, 0, 0), (0, .2, 0), lambda *_: "y0")

    # the porch over the doors: four columns and a gold pediment
    c.box(-2.2, Y0, Z0 - 1.6, 2.2, Y0 + .25, Z0, lambda *_: "k1", lambda *_: "k1", lambda *_: "k1", lambda *_: "white")
    for x in (-1.9, -.65, .65, 1.9):
        c.tube((x, Y0 + .25, Z0 - 1.35), (x, Y0 + 2.9, Z0 - 1.35), .16, .16, ["k1", "white", "white"])
    c.box(-2.3, Y0 + 2.9, Z0 - 1.65, 2.3, Y0 + 3.35, Z0, lambda s, t, px: "y1" if t > .1 else "y0", lambda *_: "y0", lambda *_: "y0", lambda *_: "y2")
    poly3(c, [(-2.4, Y0 + 3.35, Z0 - 1.65), (2.4, Y0 + 3.35, Z0 - 1.65), (0, Y0 + 4.25, Z0 - 1.65)], lambda s, t, px: "y2" if t > .12 else "y1")
    c.quad((-1.1, Y0 + .25, Z0 - .02), (2.2, 0, 0), (0, 2.2, 0), lambda s, t, px: "y1" if s < .12 or s > 2.08 or t > 2.08 else "w1" if (s + t * .5) % .7 < .16 else "k0")

    # the railing round the lawn, with a gap for the path
    for sg in (-1, 1):
        c.tube((sg * 1.2, Y0 + .7, .6), (sg * 10.2, Y0 + .7, .6), .06, .06, ["k1", "white"])
        for k in range(10):
            x = sg * (1.2 + k * 1.0)
            c.tube((x, Y0, .6), (x, Y0 + .75, .6), .08, .08, ["k1", "white"])
    for k, (x, z, h) in enumerate(((-11.4, 4.6, 4.2), (-10.6, 9.2, 4.6), (-12.0, 12.6, 4.4), (11.2, 4.4, 4.0), (10.6, 8.6, 4.8), (12.0, 12.4, 4.2), (-9.2, 14.6, 4.0), (9.0, 14.8, 4.2))):
        tree(c, x, z, h, ("g0", "g1", "g2"), ("y0", "y0", "y1"), 40 + k, Y0)

    # empty loungers and shut parasols on the sand
    for k, x in enumerate((-8.4, -6.2, -4.0, 4.0, 6.2, 8.4)):
        z = -1.8 + .3 * (k % 2)
        poly3(c, [(x - .45, Y0 + .32, z - .9), (x + .45, Y0 + .32, z - .9), (x + .45, Y0 + .32, z + .5), (x - .45, Y0 + .32, z + .5)], lambda s, t, px: "white" if int(t / .3) % 2 else "y2")
        poly3(c, [(x - .45, Y0 + .32, z + .5), (x + .45, Y0 + .32, z + .5), (x + .45, Y0 + .95, z + .95), (x - .45, Y0 + .95, z + .95)], lambda s, t, px: "white" if int(t / .3) % 2 else "y2")
        c.box(x - .45, Y0, z - .9, x + .45, Y0 + .3, z + .5, None, lambda *_: "k1", lambda *_: "k1")
        if k % 2 == 0:
            px_ = x + .9
            c.tube((px_, Y0, z), (px_, Y0 + 2.2, z), .05, .05, ["k1", "white"])
            c.tube((px_, Y0 + .9, z), (px_, Y0 + 2.35, z), .3, .1, ["y0", "p", "y2"])

    # the two small islets: a bare mound, and the bigger rock with Lost Cave
    rk = ["y0", "y0", "t0", "t0", "t1", "t1"]
    R3.render(c, R3.ball(-19.5, .2, 15.2, 2.2, 2.4, 2.0), rk, (1.3, 1.0, 1.3), 6, LIT, .25, far=110, near=20, small=.3)
    hole = R3.tunnel(17.0, 13.2, .75, 1.6, -.25, 6, .2)
    R3.render(c, R3.cut(R3.ball(17.7, .2, 16.4, 3.0, 3.4, 2.6), hole), rk, (1.4, 1.0, 1.4), 9, LIT, .25, far=110, near=20, small=.3,
              dark=lambda x, y, z: "k0" if abs(x - 17.0) < 1.1 and y < 2.0 and z > 13.6 else None)
    for k in range(28):                                           # rocks breaking the water all round
        an = _h(k, 1, 30) * 2 * math.pi
        x, z = -26 + 52 * _h(k, 2, 30), -18 + 40 * _h(k, 3, 30)
        if isle(x, z) > -.25 or abs(x) < 12 and z < 1:
            continue
        R3.render(c, R3.spire(x, z, .7 + .3 * _h(k, 4, 30), .9 + .4 * _h(k, 5, 30)), ["k0", "k0", "y0", "k1", "k1", "white"], (.8, .6, .8), 4 + k, LIT, .1, far=110, near=10, shadows=False, small=.1)
    water(a, c, 46, ("w0", "w1", "white"), {"white": "w1", "t1": "w1", "k1": "w1", "y2": "w1", "g1": "w0", "g2": "w1", "s1": "w1"}, .80, 7)
    for y in range(48, H):                                        # foam along every shore
        for x in range(1, W - 1):
            if a.get(x, y) in ("w0", "w1") and any(a.get(x + i, y + j) in ("t0", "t1", "y0", "k0") for i, j in ((1, 0), (-1, 0), (0, -1), (2, 0), (-2, 0))):
                a.set(x, y, "white")
    return a


# ------------------------------------------------------------------ Navel Rock
def navel_rock():
    """From the knoll at the very top, where Ho-Oh used to wait (the owner's idea): the sandy spur below us running south, the olive terraces
    stepping down on both sides through the drifting cloud, the village at the foot, and the sea out to the other islands. The nest is empty."""
    a = Art(dict(s1="88c0f0", s2="c8e4f8", white="fffcf4", w0="4c78c8", w1="7cacec", r0="8c7c48", r1="b4a464", r2="d8cc88", r3="f0e8b0",
                 g0="4c6830", g1="748c40", g2="a0b458", p="c86450"))
    PITCH, F = 15, 112
    c = Tilt(a, (0, 67.0, -3.0), 0, F, 120, 56, math.radians(-PITCH))
    hz = int(56 - F * math.tan(math.radians(PITCH)))
    a.bands([(0, "s1"), (hz - 6, "s2")])
    cumulus(a, 40, hz - 1, 44, 8, ["s2", "white", "white"], 5); cumulus(a, 204, hz - 2, 50, 9, ["s2", "white", "white"], 13)

    def spur(x, z):
        w = 3.4 + .35 * noise(z / 1.3, 1, 3)
        return 60.0 if abs(x) < w and -4 < z < 21 + 1.2 * noise(x, 2, 5) else -99

    def ho(x, z):
        """The olive terraces: highest beside the spur, stepping down outwards and southwards to the sea."""
        sd = .80 * abs(x) + .36 * max(0, z) + 4.0 * noise(x / 9, z / 9, 7)
        q = 57.0 - .50 * sd                                       # no steeper than our line of sight, or it would hide itself
        if q < 1.0:
            return -2 if q < -1.5 else .6                         # the beach, then the sea
        return math.floor(q / 3.0) * 3.0 + .8
    hgt = lambda x, z: max(spur(x, z), ho(x, z))
    f = lambda x, y, z: (y - hgt(x, z)) * .62

    def olive(x, y, z):
        h = ho(x, z)
        if spur(x, z) > h and y > h + .4:
            return None                                           # the spur's own sandstone
        if h < 1:
            return "r3" if _h(int(x * 2), int(z * 2), 3) > .25 else "r2"
        if y > h - .15:
            sg = 1 if x > 0 else -1
            if ho(x + sg * 1.1, z + .6) < h - 1:                  # the edge of the step, where it drops to the next
                return "g0"
            if ho(x - sg * .7, z - .3) > h + 1:                   # the foot of the one above
                return "g2"
            v = fbm(x * .18, z * .18, 5)
            return "g2" if v > .62 else "g1"
        return "g1" if x < 0 and _h(int(z * 2), int(y * 3), 2) > .3 else "g0"
    top = lambda x, y, z, lit: ("r3" if _h(int(x * 3), int(z * 3), 4) > .1 else "r2") if lit else "r2"
    R3.render(c, f, ["r0", "r0", "r1", "r2", "r3", "r3"], (1.4, .8, 1.4), 8, (-.6, .62, -.5), .20, top, .7, .3, olive, far=600, near=.3, floor=-1, shadows=False, ambient=.10)
    lip = R3.union(*[R3.ball(sg * (3.5 + .3 * _h(k, 1, 7)), 60.1, -1.5 + 1.25 * k, .75, .55, .7) for k in range(18) for sg in (-1, 1)])      # the rounded stones along the spur's edges
    R3.render(c, lip, ["r0", "r0", "r1", "r2", "r3", "r3"], (.8, .5, .8), 3, (-.6, .62, -.5), .12, top, .75, .3, far=40, near=.3, floor=50, shadows=False, ambient=.12)

    def sea(x, z, px):
        v = fbm(x * .05 + z * .01, z * .09, 4)
        return "white" if v > .78 and px < 2.5 else "w1" if v > .56 or px > 6 else "w0"
    c.ground(0, sea, 3000)
    for x, z, w, h in ((-480, 1500, 80, 14), (560, 1700, 120, 20), (110, 2300, 50, 8)):      # the other islands on the horizon
        sx, sy, d = c.to((x, 0, z))
        hw, hh = w / d * c.f, h / d * c.f
        a.fill({(px, py) for px, py in a.ell(sx, sy, hw, hh) if py <= sy}, "w1")
        a.fill({(px, py) for px, py in a.ell(sx - hw * .2, sy, hw * .6, hh * .8) if py <= sy}, "s2")
    for k in range(18):                                           # the village on the lowest steps
        x, z = (-1) ** k * (18 + 22 * _h(k, 1, 40)), 120 + 50 * _h(k, 2, 40)
        y = ho(x, z)
        if y < 1:
            continue
        c.box(x - 1.6, y, z - 1.2, x + 1.6, y + 1.6, z + 1.2, lambda *_: "white", lambda *_: "r2", lambda *_: "r2", lambda *_: "p")
        tri(c, ((x - 1.9, y + 1.6, z - 1.3), (x + 1.9, y + 1.6, z - 1.3), (x, y + 2.8, z)), lambda *_: "p")
    for k in range(22):                                           # cloud drifting below us, in wisps
        x, z = (-1) ** k * (14 + 60 * _h(k, 1, 21)), 40 + 120 * _h(k, 2, 21)
        for q in range(4):
            mist(c, (x + 7 * q * (_h(k, q, 22) - .3), 40 + 8 * _h(k, 3, 21) + .6 * q, z + 3 * q), 7 + 4 * _h(k, 4, 21), 1.6 + .6 * _h(k, 5, 21), ("w1", "s2", "white"))
    return a


# ------------------------------------------------------------------ the Abyssal Ruins
def abyssal_ruins():
    """The Gate Hall from the hatch: teal stonework whose dotted fronts read as Braille, pillars along the back, the shut Deep Door with its
    three cold lamps, weed in the corners, and light coming down from the hatch through the blue."""
    a = Art(dict(k="142450", k1="203c78", b0="2c5ca8", b1="4880c8", b2="78a8e0", t0="285c74", t1="3c8c9c", t2="68bcc0", t3="a8e4dc",
                 white="e8f8fc", p0="5c3480", p1="9058ac", y="c8b468"))
    c = Tilt(a, (0, 2.4, -3.4), 0, 150, 120, 56, math.radians(2))
    BZ, SX = 13.0, 8.0                                            # back wall, side walls

    def floor(x, z, px):
        v = math.sin(x * 1.2 + 1.4 * noise(x / 3, z / 3, 2) * 3 + z * .3)
        if abs(x) < 2.0 and 3 < z < BZ:                           # the worn way to the door
            return "b2" if v > .7 else "b1"
        return "b2" if v > .82 else "b1" if v > -.2 else "b0"
    c.ground(0, floor, 60)

    def stone(u, t, px, lit=1, course=.55, seed=1):
        row = int(t / course)
        joint = t % course < max(.05, px * .9) or (u / 1.1 + row % 2 * .5) % 1 < max(.04, px * 1.1)
        if joint:
            return "t0"
        v = (_h(int(u / 1.1 + row % 2 * .5), row, seed) - .5) * .5 + (.15 if t % course > course * .7 else 0)
        return ("t1", "t2", "t3")[min(2, max(0, int((v + .25) * 3) + lit - 1))]
    c.quad((-SX, 0, BZ), (2 * SX, 0, 0), (0, 7, 0), lambda u, t, px: stone(u, t, px, 0, .55, 2))
    c.quad((-SX, 0, -3), (0, 0, BZ + 3), (0, 7, 0), lambda u, t, px: stone(u, t, px, 1, .55, 3))
    c.quad((SX, 0, BZ), (0, 0, -BZ - 3), (0, 7, 0), lambda u, t, px: stone(u, t, px, 0, .55, 4))
    for x in (-6.4, -4.2, 4.2, 6.4):                              # the pillars along the back
        c.box(x - .42, 0, BZ - .9, x + .42, 5.2, BZ, lambda u, t, px: "t3" if u < .1 else "t1" if t % 1.3 < .1 else "t2", lambda *_: "t2", lambda *_: "t0", lambda *_: "t3")
        c.box(x - .55, 5.2, BZ - 1.05, x + .55, 5.6, BZ, lambda *_: "t3", lambda *_: "t2", lambda *_: "t0", lambda *_: "t3")
        c.box(x - .55, 0, BZ - 1.05, x + .55, .35, BZ, lambda *_: "t2", lambda *_: "t2", lambda *_: "t0", lambda *_: "t3")
    c.box(-SX, 5.6, BZ - 1.1, SX, 6.2, BZ, lambda u, t, px: "t0" if t < .1 else "t2", None, None, lambda *_: "t3")      # the lintel along them

    # the Deep Door: a round-headed stone shut in its frame, three lamp sockets over it, and a Braille line
    def door(u, t, px):
        x, y = u - 1.5, t
        if y < 2.2 or math.hypot(x, y - 2.2) < 1.5:
            if math.hypot(x, y - 2.2) > 1.32 and y > 2.2 or abs(x) > 1.32:
                return "t3"
            return "k1" if abs(x) < .06 else "t0" if (x > .3) else "t1"
        return None
    c.quad((-1.5, 0, BZ - .3), (3, 0, 0), (0, 3.7, 0), door)
    c.box(-2.0, 0, BZ - .5, -1.5, 3.9, BZ, lambda *_: "t2", None, lambda *_: "t1", lambda *_: "t3")
    c.box(1.5, 0, BZ - .5, 2.0, 3.9, BZ, lambda *_: "t1", lambda *_: "t2", None, lambda *_: "t3")
    for x, y in ((-2.6, 4.3), (0, 4.75), (2.6, 4.3)):
        c.box(x - .32, y - .3, BZ - .5, x + .32, y + .3, BZ, lambda u, t, px: "k1" if .14 < u < .5 and .14 < t < .46 else "t3", lambda *_: "t2", lambda *_: "t0", lambda *_: "t3")
    for k, d in enumerate((1, 0, 1, 1, 0, 0, 1, 0, 1, 1, 1, 0, 0, 1, 1, 0, 1, 0)):
        if d:
            x, y, zz = c.to((-2.2 + .26 * k, 5.25 + .14 * (k % 2), BZ - .02))
            a.rect(round(x), round(y), 2, 2, "t0")

    # the low stone tanks in the hall, Braille along their fronts
    for x0, z0, w, d in ((-6.2, 5.0, 3.6, 1.4), (2.6, 5.0, 3.6, 1.4), (-6.0, 9.0, 3.2, 1.2), (2.8, 9.0, 3.2, 1.2)):
        def front(u, t, px, x0=x0):
            if t > .78:
                return "t3"
            q = (u / .22, t / .22)
            if .12 < t < .66 and _h(int(q[0]), int(q[1]), int(x0 * 3)) > .52 and (q[0] % 1) < .55 and (q[1] % 1) < .55:
                return "t0"
            return "t2"
        c.box(x0, 0, z0, x0 + w, .9, z0 + d, front, lambda *_: "t2", lambda *_: "t1", lambda u, t, px: "t3" if u < .12 or t < .12 or u > w - .12 or t > d - .12 else "b1")

    # weed in the corners, where the Chinchou hide
    for k in range(40):
        side = -1 if k < 20 else 1
        x, z = side * (3.6 + 2.6 * _h(k, 1, 50)), 1.4 + 2.4 * _h(k, 2, 50)
        h = 1.4 + 1.6 * _h(k, 3, 50)
        pts = [(x + .25 * math.sin(q * 1.7 + k), h * q / 5, z) for q in range(6)]
        c.path(pts, ("p0", "p1")[k % 2], 2)

    # down from the hatch: the light, the gloom at the edges, and bubbles going up
    hx, hy, _ = c.to((0, 7.5, 1.0))
    beam = lambda x, y: max(0, 1 - abs(x - hx - (y - hy) * .12) / (22 + (y - hy) * .35)) if y > hy else 0
    down = {"white": "t3", "t3": "t2", "t2": "t1", "t1": "t0", "t0": "k1", "b2": "b1", "b1": "b0", "b0": "k1", "k1": "k", "p1": "p0", "y": "t2"}
    for y in range(H):                                            # open water over the walls
        for x in range(W):
            if c.z[y][x] > 1e8:
                a.set(x, y, "b0" if y > 12 + 6 * noise(x / 20, 1, 3) else "k1")
                c.z[y][x] = 30
    dim(a, down, lambda x, y: max(0, (1 if c.z[y][x] > 12.5 else 0) + edges(x, y, 50, 16, 20, 1.3) - .9 - 1.6 * beam(x, y)))
    up = {"b0": "b1", "b1": "b2", "t1": "t2", "t2": "t3", "t0": "t1", "k1": "b0"}
    for y in range(H):
        for x in range(W):
            if beam(x, y) > .62 and c.z[y][x] < 13 and a.get(x, y) in ("b1", "b0"):
                a.set(x, y, up.get(a.get(x, y), a.get(x, y)))
    for k in range(26):
        x, y = 20 + 200 * _h(k, 1, 60), 6 + 100 * _h(k, 2, 60)
        r = .7 + 1.8 * _h(k, 3, 60) ** 2
        if r < 1.1:
            a.set(x, y, "white")
        else:
            for px_, py_ in a.ell(x, y, r, r):
                if math.hypot(px_ - x, py_ - y) > r - 1:
                    a.set(px_, py_, "b2")
            a.set(x - r * .4, y - r * .4, "white")
    return a


# ------------------------------------------------------------------ the laboratory under the strait
def sevii_lab():
    """Faba's machine room: Emerald's Weather Institute pieces set down in a cave that was never meant to hold them. Three red domes on white
    plinths, banks of screens, cables across the floor, and lamps strung from the raw rock."""
    a = Art(dict(m0="342c40", m1="54486a", m2="7c7094", f0="8890a0", f1="b4bcc8", white="f4f8f8", d0="8c2c38", d1="d04c4c", d2="f49088",
                 y="e8c040", k="303040", g="60c8a0", b="a8d8f0"))
    c = Cam(a, (0, 3.0, -5.5), 0, 150, 120, 40)
    BZ, SX, TOP = 9.0, 7.0, 3.4

    def room(x, y, z):                                            # the cave the lab was put in: bigger than the lab, and rough
        w = SX + 1.4 + .8 * noise(z / 1.5, y / 1.5, 3)
        roof = 6.4 + .9 * noise(x / 1.6, z / 1.6, 5) - .02 * x * x
        return max(abs(x) - w, y - roof, z - BZ - 2.2 - .8 * noise(x / 1.4, y / 1.4, 7))
    R3.render(c, lambda x, y, z: -room(x, y, z) * .6, ["m0", "m0", "m0", "m1", "m2", "m2"], (2.2, 1.6, 2.2), 6, (-.3, .5, -.8), .3,
              far=30, near=.6, floor=-1, shadows=False, ambient=-.05)

    def tiles(x, z, px):
        if abs(x) > SX or z > BZ:
            return None
        return "f0" if (x % 1.0) < max(.06, px) or (z % 1.0) < max(.06, px * 2) else "f1"
    c.ground(0, tiles, 40)

    def bank(u, t, px, n=0):                                      # a wall of cabinets and screens, as at the Weather Institute
        if t > TOP - .25:
            return "white"
        q = u % 1.6
        if .25 < t < .5 or q < .06:
            return "f0"
        if 1.5 < t < 2.5 and .2 < q < 1.4:
            return "g" if (t * 6) % 1 < .3 and _h(int(u / 1.6), int(t * 6), n) > .3 else "k"
        if .8 < t < 1.2 and .2 < q < 1.4:
            return "y" if _h(int(u * 5), 1, n) > .7 else "f0"
        return "f1" if q < .2 else "white"
    c.quad((-SX, 0, BZ), (2 * SX, 0, 0), (0, TOP, 0), bank)
    c.quad((-SX, 0, -6), (0, 0, BZ + 6), (0, TOP, 0), lambda u, t, px: bank(u, t, px, 3) if t < TOP - .25 else "f1")
    c.quad((SX, 0, BZ), (0, 0, -BZ - 6), (0, TOP, 0), lambda u, t, px: "f0" if bank(u, t, px, 5) in ("white", "f1") else bank(u, t, px, 5))

    for k, (x, z) in enumerate(((-3.2, 5.2), (0, 6.2), (3.2, 5.2))):     # the three domes
        c.cyl(x, z, 1.05, 0, 1.25, lambda s_, y, px: "f0" if s_ > .45 else "f1" if s_ > -.2 or y < .15 else "white", "white")
        c.cyl(x, z, .9, 1.25, 1.45, lambda s_, y, px: "f0" if s_ > .5 else "f1", "f1")
        c.sphere((x, 1.45, z), .88, ["d0", "d0", "d1", "d1", "d2"])
        c.box(x - .55, 0, z - 1.75, x + .55, .42, z - 1.25, lambda u, t, px: "k" if (u + t) % .36 < .15 else "y", lambda *_: "y", lambda *_: "k", lambda *_: "y")
        for q in range(3):                                        # cables from each to the bank behind
            pts = [(x + .3 * (q - 1), .02, z + .8), (x + .5 * (q - 1) + .4 * math.sin(k + q), .02, z + 2.2), (x * .6 + q - 1, .02, BZ - .05), (x * .6 + q - 1, 1.2, BZ - .05)]
            c.path(pts, "k", 1)
    for x, z in ((-5.6, 1.2), (5.6, 1.2)):                        # two desks with their chairs
        c.box(x - .9, .8, z - .5, x + .9, 1.0, z + .5, lambda *_: "f0", lambda *_: "f0", lambda *_: "f0", lambda *_: "white")
        c.box(x - .8, 0, z - .45, x - .6, .8, z + .45, lambda *_: "f0", lambda *_: "f0", lambda *_: "f0", lambda *_: "f0")
        c.box(x + .6, 0, z - .45, x + .8, .8, z + .45, lambda *_: "f0", lambda *_: "f0", lambda *_: "f0", lambda *_: "f0")
        c.box(x - .55, 1.0, z, x + .55, 1.65, z + .1, lambda u, t, px: "g" if .1 < u < 1.0 and .1 < t < .55 else "k")
        c.box(x - .4, 0, z - 1.3, x + .4, .55, z - .7, lambda *_: "g", lambda *_: "g", lambda *_: "k", lambda *_: "g")
    for x, z in ((-3.6, 2.0), (0, 2.6), (3.6, 2.0), (-1.8, 7.6), (1.8, 7.6)):    # lamps strung from the rock
        sx, sy, d = c.to((x, 4.1, z))
        c.path([(x, 7.5, z), (x, 4.4, z)], "m2")
        c.box(x - .45, 4.1, z - .2, x + .45, 4.4, z + .2, lambda *_: "white", lambda *_: "f1", lambda *_: "f0", lambda *_: "f1")
    down = {"white": "f1", "f1": "f0", "f0": "m1", "m2": "m1", "m1": "m0", "d2": "d1", "d1": "d0", "y": "f0", "g": "k", "b": "f1"}
    dim(a, down, lambda x, y: max(0, edges(x, y, 46, 14, 22, 1.2) - .55), ())
    return a


# ------------------------------------------------------------------ Kantu Cave
def kantu_cave():
    """Under the ice caps, and it's melting: blue ice walls running with water, frozen falls at the back, a warm pool steaming in the middle,
    puddles, icicles, and the red light of a heater someone has left on."""
    a = Art(dict(k="1c2850", i0="2c4484", i1="4068b0", i2="6898d8", i3="a0c8f0", i4="d4ecfc", white="fafeff", p0="2c8890", p1="5cbcb4",
                 r0="b83c3c", r1="f08870", f0="70788c", f1="b0b8c4"))
    c = Cam(a, (-.4, 1.6, 0), .06, 150, 120, 54)

    def room(x, y, z):
        w = 6.6 + .6 * math.sin(z / 2.0) + .9 * noise(z / 1.5, y / 2, 5)
        roof = 6.0 + .8 * noise(x / 1.6, z / 1.6, 8)
        return max(abs(x) - w + .06 * y * y, y - roof, z - 15.0 - .4 * math.sin(x * 1.1))
    pool = lambda x, z: ((x - 1.0) / 3.6) ** 2 + ((z - 8.4) / 2.2) ** 2
    puddles = lambda x, z: noise(x * .7, z * .7, 13) > .70

    def floor(x, y, z, lit):
        if y > .5:
            return None
        q = pool(x, z)
        if q < 1:
            return "p1" if noise(x * 2, z * 4, 3) > .62 or q > .82 else "p0"
        if puddles(x, z):
            return "i2" if noise(x * 3, z * 3, 4) > .5 else "i3"
        return "i4" if noise(x * 1.3, z, 4) > .55 else "i3"
    floor_f = lambda x, y, z: (y - .06 * noise(x, z, 3)) * .85
    R3.render(c, R3.union(lambda x, y, z: -room(x, y, z) * .6, floor_f), ["i0", "i0", "i1", "i2", "i3", "i4"], (2.2, 1.8, 2.2), 9, (-.2, .55, -.8), .26,
              floor, .7, .28, far=30, near=1.2, floor=-2, shadows=False, ambient=.06)
    for y in range(H):
        for x in range(W):
            if c.z[y][x] > 1e8:
                a.set(x, y, "k")
                c.z[y][x] = 40
    for k, (x0, w) in enumerate(((-3.4, 1.3), (.4, 1.6), (4.0, 1.2))):     # three frozen falls down the back wall, as in the Spring
        def fall(u, t, px, k=k, w=w):
            if t > 5.6 - .5 * noise(u * 2, k, 3):
                return None
            q = (u / w * 5 + .3 * noise(t * 2, u, k)) % 1
            if t < .5 + .3 * noise(u * 3, 5, k):
                return "white"
            return "white" if q < .18 else "i4" if q < .55 else "i3"
        c.quad((x0 - w / 2, 0, 14.2 - .2 * k % 2), (w, 0, 0), (0, 5.6, 0), fall)
    hx, hz_ = -4.0, 10.4                                           # the heater, left running
    c.box(hx - .55, 0, hz_ - .4, hx + .55, 1.5, hz_ + .4, lambda u, t, px: "r0" if .7 < t < 1.0 and .2 < u < .9 else "f1" if u < .12 else "white",
          lambda *_: "f1", lambda *_: "f0", lambda *_: "white")
    c.box(hx - .4, 1.5, hz_ - .25, hx + .4, 1.7, hz_ + .25, lambda *_: "f0", lambda *_: "f0", lambda *_: "f0", lambda *_: "f1")
    c.path([(hx + .5, .04, hz_), (hx + 1.4, .04, hz_ - 1.0), (-2.4, .04, 8.0)], "f0")
    gx, gy, _ = c.to((hx, 1.0, hz_ - .4))
    for y in range(H):                                            # its red light on the ice nearby
        for x in range(W):
            d = math.hypot((x - gx) / 30, (y - gy) / 16)
            if d < 1 and a.get(x, y) in ("i3", "i2") and BAYER[y % 4][x % 4] / 16 < (1 - d) * .9 - .1:
                a.set(x, y, "r1")
    for k in range(18):                                           # icicles along the roof
        x = 4 + 232 * _h(k, 1, 70)
        if c.z[0][int(x)] > 20:
            continue
        ln = 6 + 14 * _h(k, 2, 70)
        for j in range(int(ln)):
            hw = max(0, 2.2 * (1 - j / ln))
            for i in range(int(-hw), int(hw) + 1):
                a.set(x + i, j, "white" if i < 0 else "i4" if i == 0 else "i3")
    px_, py_, _ = c.to((1.0, .2, 8.4))
    for k in range(3):                                            # steam off the warm pool
        wisp(a, px_ - 30 + 30 * k, py_ + 4, 40 + 8 * k, 11, ("i4", "white"), k + 3)
    down = {"white": "i4", "i4": "i3", "i3": "i2", "i2": "i1", "i1": "i0", "i0": "k", "p1": "p0", "p0": "i0", "r1": "r0", "f1": "f0", "f0": "i0"}
    dim(a, down, lambda x, y: max(0, edges(x, y, 60, 18, 26, 1.6) - .45), ("k",))
    for k in range(30):                                           # drips
        x, y = int(10 + 220 * _h(k, 1, 80)), int(6 + 70 * _h(k, 2, 80))
        if a.get(x, y) in ("i1", "i2", "i0"):
            a.set(x, y, "i4"); a.set(x, y + 1, "i3")
    return a


# ------------------------------------------------------------------ the Battle Park and its attractions
def park(drop=(), **more):
    """The park's shared colours, less those a picture doesn't use, plus its own."""
    return {k: v for k, v in dict(PARK, **more).items() if k not in drop}


PARK = dict(s1="88c0f0", s2="c4e0f8", white="fcfcf8", w0="3c5ca8", w1="5c88d0", w2="9cc4f0", c0="9c9ca4", c1="d4d4d0", r0="8c3c34", r1="c85c48",
            k="4c4c64", g0="3c7c48", g1="6cb460", g2="a8d878", y="f0c848")


def woods(c, z0, x0, x1, seed=1, rows=3, h=(5.5, 8.5), gap=None):
    """The park's tree belt behind a building: staggered rows of round trees, the far ones taller so the canopy closes up.
    gap = (x0, x1) leaves a clearing, e.g. where the building stands in front anyway."""
    x = x0
    while x < x1:                                                 # undergrowth along the foot, so no trunk stands on its own
        q = _h(int(x * 7), 9, seed)
        puff(c, (x, 1.3 + .8 * q, z0 - 1.0 + .8 * q), 1.5 + .5 * q, ("g0", "g1", "g2"), seed * 37 + int(x * 3), 1.3)
        x += 1.2
    for r in range(rows):                                         # and a dark mass behind, where the far trees' crowns meet
        x = x0
        while x < x1:
            q = _h(int(x * 5), r, seed + 1)
            puff(c, (x, 3.2 + 1.2 * r + 1.4 * q, z0 + 4 + 3.4 * r), 2.4 + .6 * q, ("g0", "g0", "g1"), seed * 53 + int(x * 2) + r, 1.2)
            x += 2.0
    k = 0
    for r in range(rows):
        x = x0 + (r % 2) * 1.6
        while x < x1:
            k += 1
            jx, jz = 1.0 * (_h(k, 1, seed) - .5), 1.6 * (_h(k, 2, seed) - .5)
            if not (gap and gap[0] < x < gap[1] and r == 0):
                hh = h[0] + (h[1] - h[0]) * _h(k, 3, seed) + .8 * r
                tree(c, x + jx, z0 + 3.4 * r + jz, hh, ("g0", "g1", "g2"), ("r0", "r0", "r1"), seed * 100 + k)
            x += 3.0 + .8 * _h(k, 4, seed)


def lawn(x, z):
    return "g1" if fbm(x * .4, z * .4, 3) > .45 else "g0"


def spire_tower(c, cx, z0, h, d=8.0):
    """The Battle Spire: a glass curtain between stone piers, red brick wings either side, and a slate canopy over the doors."""
    W2 = 5.2

    def front(u, t, px):
        x = u - W2
        ax = abs(x)
        if t < 3.0:                                               # the lobby's glass
            if ax < 1.2:
                return "w2" if t > 2.6 else "k" if abs(x) < .06 else "w0"
            return "w1" if (u * 1.4) % 1 > .12 and t > .3 else "c0"
        if t < 3.9:
            return "k"
        if ax > 3.6:                                              # the brick wings
            return "r0" if t % .55 < max(.08, px) else "r1"
        if ax > 3.0:
            return "c1" if t % 2.2 > .12 else "c0"
        if 1.6 < ax < 2.2:
            return "c1" if x < 0 else "c0"
        q, r = (u * 1.3) % 1, (t / 1.4) % 1
        if q < .12 or r < .12:
            return "w0"
        return "w2" if (u * .8 + t * .35) % 3.0 < .5 else "w1"
    c.quad((cx - W2, 0, z0), (2 * W2, 0, 0), (0, h, 0), front)
    c.quad((cx - W2, 0, z0 + d), (0, 0, -d), (0, h, 0), lambda u, t, px: "k" if t < 3.9 and t > 3.0 else "r0" if t % .55 < max(.08, px) or u < .2 else "r1")
    c.quad((cx + W2, 0, z0), (0, 0, d), (0, h, 0), lambda u, t, px: "r0")
    c.box(cx - 3.4, 3.0, z0 - 1.6, cx + 3.4, 3.5, z0, lambda u, t, px: "k", lambda *_: "k", lambda *_: "k", lambda *_: "c0")      # the canopy
    for k in range(3):
        c.box(cx - 1.8 - .3 * k, 0, z0 - .4 - .35 * (2 - k), cx + 1.8 + .3 * k, .14 * (3 - k), z0, lambda *_: "c1", lambda *_: "c0", lambda *_: "c0", lambda *_: "white")


def paving(c, P=("c1", "white"), check=None):
    def g(x, z, px):
        if check and check(x, z):
            return P[(int(math.floor(x / 1.6)) + int(math.floor(z / 1.6))) % 2]
        if px > .045:                                             # too far off to see the joints
            return P[1] if (x % 2.0) > px * 2.5 or px > .09 else "c1"
        return "c0" if (x % 1.0) < max(.04, px) or (z % 1.0) < max(.04, px) else P[1]
    return g


def battle_spire():
    """The Spire from the foot of its steps, on a long lens: the glass going up and up between its brick wings."""
    a = Art(dict(PARK))
    c = Tilt(a, (-5.5, 1.2, -19.0), .25, 150, 120, 56, math.radians(16))
    a.bands([(0, "s1"), (40, "s2")])
    cumulus(a, 30, 46, 40, 12, ["s2", "white", "white"], 3); cumulus(a, 214, 34, 36, 11, ["s2", "white", "white"], 8)
    c.ground(0, lambda x, z, px: lawn(x, z) if z > 9.5 or abs(x) > 14 else paving(c)(x, z, px), 200)
    spire_tower(c, 0, 0, 60)
    woods(c, 11.0, -34, 34, 3, 3, (6, 9))
    for k, (x, z, h) in enumerate(((-12.5, 2.0, 5.4), (-15.5, 6.0, 6.2), (12.0, 1.4, 5.2), (15.0, 5.6, 6.0))):
        tree(c, x, z, h, ("g0", "g1", "g2"), ("r0", "r0", "r1"), 140 + k)
    for sg in (-1, 1):                                            # hedges and flowerbeds along its foot
        c.box(sg * 5.6 - (1.6 if sg > 0 else 0), 0, -1.4, sg * 5.6 + (0 if sg > 0 else 1.6) + sg * 5, .8, -.2,
              lambda u, t, px: "g1" if t > .55 else "g0", lambda *_: "g0", lambda *_: "g0", lambda u, t, px: "r1" if _h(int(u * 4), int(t * 4), 5) > .7 else "g1")
    for x in (-4.0, 4.0):                                         # flags either side of the steps
        c.tube((x, 0, -2.6), (x, 4.2, -2.6), .06, .06, ["c0", "white"])
        poly3(c, [(x, 4.1, -2.6), (x + 1.2, 3.9, -2.6), (x + 1.2, 3.3, -2.6), (x, 3.4, -2.6)], lambda s_, t, px: "y" if .3 < s_ < .8 and .15 < t < .5 else "white")
    return a


def battle_park():
    """In under the arch at the foot of the main street: flags and striped stalls, the chequered hub, the Spire standing over it like a castle and
    the coral and white Ferris wheel turning beside it."""
    a = Art(dict(PARK))
    c = Tilt(a, (0, 1.6, -41.0), 0, 150, 120, 56, math.radians(8))
    a.bands([(0, "s1"), (46, "s2")])
    cumulus(a, 36, 42, 44, 13, ["s2", "white", "white"], 4); cumulus(a, 206, 38, 40, 12, ["s2", "white", "white"], 10)
    grass = lambda x, z: abs(x) > 16 or (abs(x) > 4.2 and z < -2)

    def ground(x, z, px):
        if grass(x, z):
            return "g1" if fbm(x * .4, z * .4, 3) > .45 else "g0"
        return paving(c, ("c1", "white"), lambda x, z: z > -2)(x, z, px)
    c.ground(0, ground, 200)
    spire_tower(c, -1.0, 10.0, 34)
    woods(c, 21.0, -46, 46, 4, 3, (6, 9))
    woods(c, -6.0, -40, -15, 5, 2, (5, 7)); woods(c, -6.0, 15, 40, 6, 2, (5, 7))
    for k, (x, z, h) in enumerate(((-18, 6, 5), (-21, 12, 6), (18, 4, 5), (22, 12, 6), (-14, 18, 6), (16, 18, 6))):
        tree(c, x, z, h, ("g0", "g1", "g2"), ("r0", "r0", "r1"), 20 + k)

    # the Ferris wheel by the Spire: a white rim and spokes, coral cars, on a white platform
    WX, WY, WZ, WR = 8.6, 5.6, 6.0, 4.6
    c.box(WX - 2.8, 0, WZ - 1.6, WX + 2.8, .7, WZ + 1.6, lambda u, t, px: "r1" if t > .5 else "c1", lambda *_: "c0", lambda *_: "c0", lambda *_: "white")
    for sg in (-1, 1):
        c.tube((WX + sg * 1.8, .7, WZ), (WX, WY, WZ), .12, .12, ["c0", "c1", "white"])
    ring = [(WX + WR * math.cos(2 * math.pi * k / 40), WY + WR * math.sin(2 * math.pi * k / 40), WZ) for k in range(41)]
    for p0, p1 in zip(ring, ring[1:]):
        c.tube(p0, p1, .1, .1, ["c0", "white", "white"])
    for k in range(12):
        an = 2 * math.pi * k / 12 + .2
        q = (WX + WR * math.cos(an), WY + WR * math.sin(an), WZ)
        c.tube((WX, WY, WZ), q, .04, .04, ["c0", "white"])
        c.box(q[0] - .42, q[1] - 1.0, WZ - .5, q[0] + .42, q[1] - .2, WZ + .1, lambda u, t, px: "white" if t > .62 else "w2" if .2 < t < .5 and .15 < u < .7 else "r1",
              lambda *_: "r0", lambda *_: "r0", lambda *_: "white")
    c.sphere((WX, WY, WZ - .1), .35, ["r0", "r1", "white"])

    # the main street: flags on poles, and striped stalls down both sides
    for z in (-24, -19, -14, -9):
        for sg in (-1, 1):
            x = sg * 4.0
            c.tube((x, 0, z), (x, 3.4, z), .06, .06, ["c0", "white"])
            poly3(c, [(x, 3.3, z), (x - sg * 1.1, 3.1, z), (x - sg * 1.1, 2.5, z), (x, 2.6, z)], lambda s_, t, px: "y" if .3 < s_ < .8 and .1 < t < .45 else "white")
    for k, z in enumerate((-27, -21, -15)):
        for sg in (-1, 1):
            x0 = sg * 6.6
            stripe = ("r1", "w1", "r1")[k] if sg < 0 else ("w1", "r1", "w1")[k]
            c.box(x0 - 1.3, 0, z - 1.2, x0 + 1.3, 1.0, z + 1.2, lambda u, t, px: "r0" if t > .85 else "c1", lambda *_: "r0", lambda *_: "r0", lambda *_: "c1")
            for q in range(6):
                poly3(c, [(x0 - 1.5, 2.0, z - 1.5 + .5 * q), (x0 + 1.5, 2.0, z - 1.5 + .5 * q), (x0 + 1.5, 2.0, z - 1.0 + .5 * q), (x0 - 1.5, 2.0, z - 1.0 + .5 * q)], stripe if q % 2 else "white")
            poly3(c, [(x0 - sg * 1.5, 2.0, z - 1.5), (x0 - sg * 1.5, 2.0, z + 1.5), (x0 - sg * 1.5, 1.5, z + 1.5), (x0 - sg * 1.5, 1.5, z - 1.5)], lambda s_, t, px, st=stripe: st if int(s_ / .5) % 2 else "white")
            for sx in (-1.3, 1.3):
                c.tube((x0 + sx, 0, z - 1.2 * sg), (x0 + sx, 2.0, z - 1.2 * sg), .05, .05, ["c0", "white"])
    for z in (-19.0, -9.0):                                       # the round flower beds in the street
        c.cyl(0, z, 1.3, 0, .45, lambda s_, y, px: "r0" if s_ > .4 else "r1", None)
        for k in range(40):
            an = 2 * math.pi * _h(k, 1, int(z)); rr = 1.2 * math.sqrt(_h(k, 2, int(z)))
            sx, sy, d = c.to((rr * math.cos(an), .5, z + rr * math.sin(an)))
            c.put(sx, sy, d - .1, ("r1", "g1", "white")[k % 3])

    # the arch we've just come under, framing it all
    def arch(u, t, px):
        return "w1" if t > .3 else "w0"
    for sg in (-1, 1):
        c.box(sg * 3.6 - .45, 0, -31.0, sg * 3.6 + .45, 4.4, -30.4, lambda u, t, px: "c1" if u > .1 else "white", lambda *_: "c0", lambda *_: "c0", lambda *_: "white")
    pts = [(3.6 * math.cos(math.pi * k / 16), 4.4 + 1.3 * math.sin(math.pi * k / 16), -30.7) for k in range(17)]
    for p0, p1 in zip(pts, pts[1:]):
        c.tube(p0, p1, .32, .32, ["w0", "w1", "w2"])
    c.sphere((0, 5.9, -30.9), .55, ["r0", "r1", "white"])
    return a



def turned_dome(c, cx, cz, r, y0, h, paint):
    from scenes_sevii_old import turned
    turned(c, cx, cz, r, y0, 0, paint, h)


def battle_club():
    """The old Battle Dome, now a concert hall: white shell fins fanning up over a coral base and its band of blue glass."""
    a = Art(park(("k", "w0"), p0="d0685c", p1="f0a08c"))
    c = Tilt(a, (-2.6, 1.2, -16.5), .08, 160, 120, 56, math.radians(14))
    a.bands([(0, "s1"), (44, "s2")])
    cumulus(a, 34, 44, 40, 12, ["s2", "white", "white"], 6); cumulus(a, 210, 40, 40, 12, ["s2", "white", "white"], 9)
    c.ground(0, lambda x, z, px: ("g1" if fbm(x * .4, z * .4, 3) > .45 else "g0") if abs(x) > 3 and z < -4 or abs(x) > 12 else paving(c)(x, z, px), 200)
    CX, CZ = 0, 6.0
    woods(c, 17.0, -36, 36, 7, 3, (6.5, 9.5))

    def shell(an, h, px):                                         # ribbed white shell: fins that catch the light on the left
        rib = (an * 9 / math.pi + 20) % 1
        if rib < .12:
            return "c0"
        return "white" if an < .3 and rib < .6 else "c1" if an < 1.0 else "c0"
    turned_dome(c, CX, CZ, 8.0, 3.2, 9.0, shell)
    for k in range(5):                                            # the five tall fins at the middle
        x = (k - 2) * 1.0
        hh = 13.0 - abs(k - 2) * 1.4
        poly3(c, [(x - .42, 3.0, CZ - 6.4), (x + .42, 3.0, CZ - 6.4), (x + .42, hh, CZ - 2.6 + abs(k - 2) * .6), (x - .42, hh - .6, CZ - 2.8 + abs(k - 2) * .6)],
              lambda s_, t, px: "white" if s_ < .5 else "c1")
    def base(an, h, px):
        if h > 2.7:
            return "p0" if h > 2.95 else "p1"
        if .9 < h < 2.2:
            return "w2" if (an * 14 / math.pi) % 1 < .14 else "w1"
        return "p1" if an < .2 else "p0"
    from scenes_sevii_old import turned
    turned(c, CX, CZ, 8.4, 0, 3.2, base)
    c.box(-1.6, 0, CZ - 8.9, 1.6, 2.6, CZ - 8.0, lambda u, t, px: "w1" if .3 < u < 2.9 and t < 2.0 else "p1", lambda *_: "p0", lambda *_: "p0", lambda *_: "p1")
    for sg in (-1, 1):                                            # the old chains on posts either side
        for k in range(4):
            x = sg * (9.4 + 1.2 * k)
            c.tube((x, 0, CZ - 6 + k * 1.6), (x, 1.2, CZ - 6 + k * 1.6), .07, .07, ["c0", "c1"])
    for k, (x, z, h) in enumerate(((-13, 4, 5), (-14.5, 10, 6), (13, 3, 5), (15, 10, 6))):
        tree(c, x, z, h, ("g0", "g1", "g2"), ("r0", "r0", "r1"), 50 + k)
    return a


def battle_dungeon():
    """The Battle Dungeon (the owner's new look, standing in for the old Pike's Seviper): a cave mouth in a rocky knoll in the park's woods,
    a stone arch over the way in, and a torch burning on a post either side."""
    a = Art(dict(s1="88c0f0", s2="c4e0f8", white="fcfcf8", r0="5c5450", r1="847a70", r2="aca094", r3="d4cabc", k="28243a", g0="3c7c48", g1="6cb460",
                 g2="a8d878", t0="8c6038", t1="c8a070", o="e86830", y="f8c848"))
    c = Tilt(a, (-1.8, 1.25, -15.0), .1, 160, 120, 56, math.radians(9))
    a.bands([(0, "s1"), (44, "s2")])
    cumulus(a, 36, 42, 40, 12, ["s2", "white", "white"], 2); cumulus(a, 210, 38, 40, 12, ["s2", "white", "white"], 7)

    def ground(x, z, px):
        if abs(x + .08 * z) < 1.3 - .03 * z and z < 4:            # the trodden way in
            return "t1" if _h(int(x * 5), int(z * 5), 3) > .15 else "t0"
        return lawn(x, z)
    c.ground(0, ground, 200)
    woods(c, 12.0, -36, 36, 11, 3, (6, 9))
    LIT = (-.6, .62, -.5)
    knoll = R3.union(R3.ball(0, -.8, 6.2, 6.0, 7.4, 4.6), R3.ball(-5.0, -.8, 7.0, 4.2, 5.2, 3.6), R3.ball(5.2, -.8, 6.8, 4.2, 4.6, 3.6), R3.ball(1.2, 4.0, 8.2, 3.6, 3.4, 3.0))
    mouth = R3.tunnel(0, 1.6, 1.55, 3.0, 0, 3.2)
    R3.render(c, R3.cut(knoll, mouth), ["r0", "r0", "r1", "r2", "r3", "r3"], (1.8, 1.3, 1.8), 6, LIT, .3,
              lambda x, y, z, lit: ("g2" if noise(x, z, 4) > .55 else "g1") if lit else "g0", .62, .3,
              lambda x, y, z: "k" if z > 1.9 and (abs(x) < 1.7 and y < 1.9 or math.hypot(x, (y - 1.9) * 1.1) < 1.7) else None, far=60, near=2, floor=-1, ambient=.06)

    # the arch over the way in: two square piers and a ring of wedge stones, a little in front of the mouth
    AZ, AR, AY = .2, 2.5, 3.0
    stone = lambda lit: (lambda u, t, px: "r3" if lit and u < .12 else "r2" if lit else "r1")
    for sg in (-1, 1):
        x = sg * AR
        c.box(x - .38, 0, AZ - .38, x + .38, AY, AZ + .38, lambda u, t, px: "r1" if t % 1.0 < .08 else "r2" if u > .1 else "r3", stone(sg < 0), stone(False), lambda *_: "r3")
        c.box(x - .5, 0, AZ - .5, x + .5, .35, AZ + .5, lambda *_: "r2", lambda *_: "r1", lambda *_: "r1", lambda *_: "r3")
    for k in range(9):                                            # the wedge stones, with dark joints between them
        a0, a1 = math.pi * k / 9 + .03, math.pi * (k + 1) / 9 - .03
        ro, ri = AR + .42, AR - .38
        p = [(ro * math.cos(a0), AY + ro * math.sin(a0), AZ - .4), (ro * math.cos(a1), AY + ro * math.sin(a1), AZ - .4),
             (ri * math.cos(a1), AY + ri * math.sin(a1), AZ - .4), (ri * math.cos(a0), AY + ri * math.sin(a0), AZ - .4)]
        poly3(c, p, "r3" if k == 4 else "r2" if k > 3 else "r2")
        poly3(c, [(q[0], q[1], AZ - .4) for q in (p[0], p[1])] + [(p[1][0], p[1][1], AZ + .4), (p[0][0], p[0][1], AZ + .4)], "r1" if k < 4 else "r3")
    poly3(c, [(-.42, AY + AR + .5, AZ - .45), (.42, AY + AR + .5, AZ - .45), (.42, AY + AR - .45, AZ - .45), (-.42, AY + AR - .45, AZ - .45)], "r3")       # the keystone

    # the torches: a post, an iron bowl, and the flame
    for sg in (-1, 1):
        x, z = sg * 3.9, -2.2
        c.tube((x, 0, z), (x, 2.3, z), .1, .09, ["t0", "t0", "t1"])
        c.box(x - .32, 2.3, z - .32, x + .32, 2.6, z + .32, lambda *_: "k", lambda *_: "k", lambda *_: "k", lambda *_: "r0")
        fx, fy, d = c.to((x, 2.6, z))
        r = .62 * c.f / d
        for yy in range(int(fy - r * 2.6), int(fy) + 1):
            for xx in range(int(fx - r) - 1, int(fx + r) + 2):
                t = min(1.0, max(0.0, (fy - yy) / (r * 2.6)))
                half = r * (1 - t) ** .8 * (1 + .25 * math.sin(t * 9 + sg))
                u = abs(xx + .5 - fx - .25 * r * math.sin(t * 6)) / max(.5, half)
                if u < 1:
                    a.set(xx, yy, "white" if u < .3 and t < .45 else "y" if u < .65 else "o")
        for yy in range(H):                                       # warm light on the ground and the arch near it
            for xx in range(W):
                q = math.hypot((xx - fx) / (r * 7), (yy - fy) / (r * 5))
                if q < 1 and a.get(xx, yy) in ("r2", "t1", "g1", "r1") and BAYER[yy % 4][xx % 4] / 16 < (1 - q) * .8:
                    a.set(xx, yy, {"r2": "t1", "t1": "y", "g1": "g2", "r1": "t0"}[a.get(xx, yy)])
    return a


def battle_factory():
    """The old golden Battle Factory: stacked yellow and orange bands under white rounded caps, the tallest block in the middle."""
    a = Art(park(("k", "w2"), o0="c87838", o1="f0a050"))
    c = Tilt(a, (-5.0, 1.2, -17.0), .2, 160, 120, 56, math.radians(10))
    a.bands([(0, "s1"), (44, "s2")])
    cumulus(a, 30, 42, 40, 12, ["s2", "white", "white"], 5); cumulus(a, 200, 36, 44, 13, ["s2", "white", "white"], 1)
    c.ground(0, lambda x, z, px: lawn(x, z) if abs(x) > 2 and z < -1 or z > 9 else paving(c)(x, z, px), 200)
    woods(c, 11.5, -34, 34, 8, 3, (6, 9))

    def band(u, t, px, lit):
        q = t % 1.6
        if q < .55:
            return "y" if lit else "o1"
        if q < .75:
            return "o0"
        if q < 1.2:
            return "w1" if (u * 1.6) % 1 > .15 else "c0"
        return "c1" if lit else "c0"
    for x0, w, h, z0 in ((-9.0, 5.4, 5.2, 2.0), (3.6, 5.4, 5.2, 2.0), (-3.2, 6.4, 6.8, .6)):
        c.box(x0, 0, z0, x0 + w, h, z0 + 6, lambda u, t, px: band(u, t, px, 1), lambda u, t, px: band(u, t, px, 1), lambda u, t, px: band(u, t, px, 0), None)
        c.box(x0 + .1, h, z0 + .4, x0 + w - .1, h + .9, z0 + 5.6, lambda u, t, px: "white" if t > .3 else "c1", lambda *_: "c1", lambda *_: "c0", lambda *_: "white")
        c.tube((x0 + .3, h + .55, z0 + .45), (x0 + w - .3, h + .55, z0 + .45), .38, .38, ["c0", "c1", "white", "white"])      # the rounded white cap
        c.box(x0 - .1, h - .15, z0 - .1, x0 + w + .1, h + .05, z0 + 6.1, lambda *_: "c0", lambda *_: "c0", lambda *_: "c0", lambda *_: "c1")
    c.box(-.7, 0, .5, .7, 1.8, .6, lambda u, t, px: "y" if u < .1 or u > 1.3 or t > 1.7 else "w0")
    for k, (x, z, h) in enumerate(((-12, 1, 4.6), (9.6, .4, 4.4), (-13, 8, 5.2), (11, 7, 5.0))):
        tree(c, x, z, h, ("g0", "g1", "g2"), ("r0", "r0", "r1"), 70 + k)
    return a


def battle_market():
    """A big top in coral and white with food stalls round it and parasol tables in front: the Battle Market."""
    a = Art(park(("k", "w0", "w2"), p0="c85448", p1="f08c78"))
    c = Tilt(a, (-1.6, 1.3, -14.0), .06, 160, 120, 56, math.radians(10))
    a.bands([(0, "s1"), (44, "s2")])
    cumulus(a, 34, 42, 44, 12, ["s2", "white", "white"], 8); cumulus(a, 210, 40, 40, 12, ["s2", "white", "white"], 3)
    c.ground(0, lambda x, z, px: lawn(x, z) if z > 15 else paving(c)(x, z, px), 200)
    from scenes_sevii_old import turned
    CX, CZ = 0, 8.0
    woods(c, 17.0, -34, 34, 9, 3, (6, 9))
    turned(c, CX, CZ, 6.0, 0, 2.6, lambda an, h, px: ("w1" if abs(an) < .25 and h < 2.1 else "p0" if (an * 8 / math.pi) % 1 < .5 else "white") if h > .3 else "c0")
    turned(c, CX, CZ, 6.4, 2.6, 0, lambda an, h, px: ("p1" if an < -.2 else "p0") if (an * 8 / math.pi + 20) % 1 < .5 else ("white" if an < .4 else "c1"), 4.0)
    c.tube((CX, 6.4, CZ - .2), (CX, 8.0, CZ - .2), .07, .07, ["c0", "white"])
    poly3(c, [(CX, 8.0, CZ - .2), (CX + 1.3, 7.7, CZ - .2), (CX, 7.3, CZ - .2)], "y")
    for k, (x, z, col) in enumerate(((-6.4, 1.2, "w1"), (-3.4, -.2, "p0"), (3.4, -.2, "w1"), (6.4, 1.2, "p0"))):     # food stalls
        c.box(x - 1.2, 0, z - .8, x + 1.2, 1.0, z + .8, lambda u, t, px: "r0" if t > .85 else "c1" if t > .4 else "y", lambda *_: "r0", lambda *_: "r0", lambda *_: "c1")
        for q in range(5):
            poly3(c, [(x - 1.4 + .56 * q, 2.0, z - 1.1), (x - 1.4 + .56 * (q + 1), 2.0, z - 1.1), (x - 1.4 + .56 * (q + 1), 2.0, z + .9), (x - 1.4 + .56 * q, 2.0, z + .9)], col if q % 2 else "white")
            poly3(c, [(x - 1.4 + .56 * q, 2.0, z - 1.1), (x - 1.4 + .56 * (q + 1), 2.0, z - 1.1), (x - 1.4 + .56 * (q + 1), 1.6, z - 1.1), (x - 1.4 + .56 * q, 1.6, z - 1.1)], col if q % 2 else "white")
        for sx in (-1.2, 1.2):
            c.tube((x + sx, 0, z - .8), (x + sx, 2.0, z - .8), .05, .05, ["c0", "white"])
    for k, (x, z) in enumerate(((-5.0, -5.0), (-1.6, -6.6), (2.0, -5.4), (5.4, -6.8), (-7.6, -8.4), (8.0, -4.0))):    # parasol tables
        col = ("p0", "w1")[k % 2]
        c.box(x - .5, .7, z - .5, x + .5, .8, z + .5, lambda *_: "c1", lambda *_: "c1", lambda *_: "c0", lambda *_: "white")
        c.tube((x, .1, z), (x, .7, z), .07, .07, ["c0", "c1"])
        c.tube((x, .8, z), (x, 2.2, z), .04, .04, ["c0", "white"])
        for q in range(8):
            a0, a1 = 2 * math.pi * q / 8, 2 * math.pi * (q + 1) / 8
            tri(c, ((x + 1.3 * math.cos(a0), 1.9, z + 1.3 * math.sin(a0)), (x + 1.3 * math.cos(a1), 1.9, z + 1.3 * math.sin(a1)), (x, 2.45, z)),
                lambda *_, q=q, col=col: col if q % 2 else "white")
    for k, (x, z, h) in enumerate(((-12, 6, 5), (12, 5, 5), (-10, 12, 6), (10.5, 13, 6))):
        tree(c, x, z, h, ("g0", "g1", "g2"), ("r0", "r0", "r1"), 80 + k)
    return a


PLACES = [("resort_gorgeous", "Resort Gorgeous"), ("navel_rock", "Navel Rock"), ("sevii_lab", "Laboratory"), ("abyssal_ruins", "Abyssal Ruins"), ("kantu_cave", "Kantu Cave"), ("battle_garden", "Battle Garden"), ("battle_park", "Battle Park"), ("battle_spire", "Battle Spire"), ("battle_club", "Battle Club"), ("battle_dungeon", "Battle Dungeon"), ("battle_factory", "Battle Factory"), ("battle_market", "Battle Market"), ("battle_resort", "Battle Resort"), ("resort_boardwalk", "Resort Boardwalk"), ("night_safari", "Night Safari"), ("night_safari_day", "Night Safari")]


# ------------------------------------------------------------------ Battle Resort and its boardwalk
RES = dict(s1="94c4f0", white="fcfcf4", w0="4870c8", w1="88b8f0", t0="d0b078", t1="f0dca0", g0="3c7c50", g1="68b060", g2="a8d878",
           r0="7c4c40", r1="b07858", k0="585c70", k1="a8acb8", y="e8c050", p="d05840")


def cliff(u, t, px, seed=1):
    """A rock ledge's face, as the resort's terraces: brown strata, lit at the lip."""
    if t > .0 and _h(int(u * 2.5), int(t * 3), seed) > .8:
        return "r0"
    return "r1" if (t * 2.2 + .4 * noise(u * .7, seed, 2)) % 1 > .35 else "r0"


def resort_house(c, x0, z0, y0, w=4.2, d=3.2, grey=False, seed=1):
    """One of the resort's two holiday houses: white or grey walls, a big window band, a dark gabled roof with its ridge across."""
    h = 2.6
    wall, shade = ("k1", "k0") if grey else ("white", "k1")

    def front(s, t, px):
        if t < .25:
            return shade
        if .7 < s < 1.5 and t < 1.7:                            # the door
            return "r1" if s > .8 and s < 1.4 else shade
        if 1.9 < s < w - .4 and .9 < t < 1.9:                    # the window band
            return "w1" if (s * 2) % 1 > .2 and t < 1.8 else shade
        return wall
    c.box(x0, y0, z0, x0 + w, y0 + h, z0 + d, front, None, lambda s, t, px: shade if t < .25 or (s > .8 and 1.0 < t < 1.8 and s % 1 > .3) else ("k1" if not grey else "k0"))
    E, top, mid = .35, y0 + h + 1.5, z0 + d / 2
    poly3(c, [(x0 - E, y0 + h, z0 - E), (x0 + w + E, y0 + h, z0 - E), (x0 + w + E, top, mid), (x0 - E, top, mid)], lambda s, t, px: "k1" if t % .45 < .09 else "k0")
    tri(c, ((x0 + w + E, y0 + h, z0 - E), (x0 + w + E, y0 + h, z0 + d + E), (x0 + w + E, top, mid)), lambda *_: "k0")
    c.quad((x0 - E, y0 + h - .14, z0 - E), (w + 2 * E, 0, 0), (0, .14, 0), lambda *_: "k0")


def stone_lantern(c, x, z, y0, s=1.0):
    c.box(x - .18 * s, y0, z - .18 * s, x + .18 * s, y0 + .9 * s, z + .18 * s, lambda *_: "k1", lambda *_: "k0", lambda *_: "k0", lambda *_: "white")
    c.box(x - .3 * s, y0 + .9 * s, z - .3 * s, x + .3 * s, y0 + 1.25 * s, z + .3 * s, lambda u, t, px: "y" if .2 * s < u < .4 * s else "k1", lambda *_: "k0", lambda *_: "k0", lambda *_: "k1")
    tri(c, ((x - .45 * s, y0 + 1.25 * s, z - .4 * s), (x + .45 * s, y0 + 1.25 * s, z - .4 * s), (x, y0 + 1.7 * s, z)), lambda *_: "k0")


def parasol(c, x, z, y0, cols=("p", "white")):
    c.tube((x, y0, z), (x, y0 + 1.9, z), .05, .05, ["k0", "white"])
    for k in range(8):
        a0, a1 = k * math.pi / 4, (k + 1) * math.pi / 4
        tri(c, ((x, y0 + 2.25, z), (x + 1.1 * math.cos(a0), y0 + 1.7, z + 1.1 * math.sin(a0)), (x + 1.1 * math.cos(a1), y0 + 1.7, z + 1.1 * math.sin(a1))),
            lambda *_, k=k: cols[k % 2])


def battle_resort():
    """From the end of the boardwalk, looking up the cove: the villa alone on its headland with its pool, the stream falling between,
    and the white and grey houses stepping up in terraces on the right to the old palace's gold roof. Quiet: nobody on the beach."""
    a = Art(dict(RES))
    c = Tilt(a, (0.5, 7.5, -15.5), 0, 150, 120, 40, math.radians(-12))
    a.bands([(0, "s1"), (30, "white")])
    cumulus(a, 40, 16, 44, 12, ["s1", "white", "white"], 4); cumulus(a, 200, 12, 40, 11, ["s1", "white", "white"], 9)

    def sea(x, z, px):
        v = fbm(x * .45, z * 1.5, 3)
        return "w1" if v > .62 or (px < .02 and v > .52) else "w0"
    c.ground(0, sea, 300)
    # the boardwalk we've come along, running in to the beach, with its rail and a lantern
    BX0, BX1, BY = 3.2, 6.6, .9
    c.box(BX0, BY - .25, -12.5, BX1, BY, .4, lambda *_: "r0", lambda *_: "r0", None, lambda u, t, px: "r0" if u % .5 < .07 else "r1")
    for z in range(-12, 1, 2):
        for x in (BX0 + .2, BX1 - .2):
            c.tube((x, 0, z), (x, BY - .25, z), .09, .09, ["r0", "r0", "r1"])
    for x in (BX0 + .05, BX1 - .05):
        c.tube((x, BY + .75, -12.5), (x, BY + .75, .4), .05, .05, ["r0", "r1"])
        for z in range(-12, 1, 2):
            c.tube((x, BY, z), (x, BY + .78, z), .05, .05, ["r0", "r1"])
    stone_lantern(c, BX1 - .3, -3.0, BY, .8)
    # the trees along the north shore, behind everything
    for k in range(34):
        x = -30 + 1.85 * k + .8 * (_h(k, 1, 3) - .5)
        yy = 4.0 if x < -3 else 5.4 if x > 14 else 3.2 if x > 3 else 0
        if -3 < x < 3:
            continue
        tree(c, x, 31.5 + 1.5 * _h(k, 2, 3), 3.6 + 1.2 * _h(k, 3, 3), ("g0", "g1", "g2"), ("r0", "r0", "r1"), 300 + k, yy)

    # the right-hand town: beach, then three terraces
    T = [(5.0, 13.0, 1.0), (13.0, 21.0, 3.2), (21.0, 30.5, 5.4)]
    for z0, z1, y1 in reversed(T):
        c.box(3.4, 0, z0, 30, y1, z1 + 3, lambda u, t, px, z0=z0: cliff(u, t, px, int(z0)), lambda u, t, px: cliff(u, t, px, 7),
              None, lambda u, t, px: "g2" if fbm(u * .5, t * .5, 3) > .62 else "g1")
    c.box(3.0, 0, 0.0, 30, .3, 5.0, lambda *_: "t0", lambda *_: "t0", None, lambda u, t, px: "t1" if _h(int(u * 3), int(t * 3), 2) > .1 else "t0")
    # the left-hand headland: beach, lawn, and the villa's plateau
    for z0, z1, y1 in ((15.0, 33.0, 4.2), (5.0, 15.0, 1.0)):
        c.box(-30, 0, z0, -3.4, y1, z1, lambda u, t, px, z0=z0: cliff(u, t, px, int(z0) + 3), None, lambda u, t, px: cliff(u, t, px, 9),
              lambda u, t, px: "g2" if fbm(u * .5, t * .5, 3) > .62 else "g1")
    c.box(-30, 0, 0.0, -3.0, .3, 5.0, lambda *_: "t0", None, lambda *_: "t0", lambda u, t, px: "t1" if _h(int(u * 3), int(t * 3), 2) > .1 else "t0")

    # the stairs up the right-hand terraces, beside the cobbled lane
    for z0, y0, y1 in ((13.0, 1.0, 3.2), (21.0, 3.2, 5.4)):
        c.box(11.2, y0, z0 - 1.6, 12.6, y1, z0, lambda u, t, px: "white" if t % .36 < .12 else "k1", None, lambda *_: "k0", lambda *_: "k1")

    # the stream: a fall between the two at the back, and its channel down to the cove
    c.quad((-2.6, 0, 27.0), (5.2, 0, 0), (0, 6.2, 0), lambda s, t, px: "white" if (s * 3.1 + .3 * math.sin(t * 2)) % 1 < .45 else "w1")
    c.quad((-2.6, 6.2, 27.0), (5.2, 0, 0), (0, 0, 6.0), lambda s, t, px: "w1" if (t * 2 + s) % 1 < .7 else "w0")
    for k in range(9):                                            # spray at its foot
        puff(c, (-2.2 + .55 * k, .4 + .3 * _h(k, 1, 6), 26.4), .6 + .2 * _h(k, 2, 6), ("w1", "white", "white"), 60 + k, 1.4)
    # the little bridge over the stream's mouth, with the guard's post empty
    c.box(-3.6, .75, 2.4, 3.6, .95, 4.0, lambda u, t, px: "r0", None, None, lambda u, t, px: "r1" if u % .5 > .08 else "r0")
    for x in (-3.0, -1.0, 1.0, 3.0):
        c.tube((x, 0, 2.6), (x, .8, 2.6), .1, .1, ["r0", "r0", "r1"])
        c.tube((x, .95, 2.45), (x, 1.6, 2.45), .06, .06, ["r0", "r1"])
    c.tube((-3.0, 1.55, 2.45), (3.0, 1.55, 2.45), .05, .05, ["r0", "r1"])

    # Villa de Pula: long, low and sleek, white over dark glass, with its pool and deck on the stream's edge
    VY = 4.2

    def villa(s, t, px):
        if t < .2:
            return "k1"
        if .5 < t < 1.8 or 2.5 < t < 3.6:
            return "w1" if (s * 1.4) % 1 > .12 and t not in () and not (1.6 < t < 1.8 or 3.4 < t < 3.6) else "k0"
        return "white"
    c.box(-19.0, VY, 19.0, -9.0, VY + 2.1, 24.0, villa, None, lambda u, t, px: "k1" if t > .2 else "k0", None)
    c.box(-17.5, VY + 2.1, 20.0, -11.0, VY + 3.9, 24.0, lambda s, t, px: villa(s, t + 2.0, px), None, lambda *_: "k1", None)
    for (x0, x1, z0, z1, y) in ((-19.6, -8.4, 18.4, 24.6, VY + 2.1), (-18.1, -10.4, 19.4, 24.6, VY + 3.9)):
        c.box(x0, y, z0, x1, y + .3, z1, lambda *_: "k0", None, lambda *_: "k0", lambda *_: "k1")
    c.box(-13.0, VY + 4.2, 21.0, -12.4, VY + 5.0, 21.6, lambda *_: "white", None, lambda *_: "k1", lambda *_: "k0")
    c.box(-8.4, VY, 18.0, -3.4, VY + .25, 24.0, lambda *_: "r0", None, lambda *_: "r0",
          lambda u, t, px: ("w1" if (u * 2 + t) % 1.2 > .3 else "white") if .6 < u < 4.4 and 1.0 < t < 5.0 else ("r1" if u % .45 > .08 else "r0"))
    for k, x in enumerate((-17.0, -14.0, -11.0)):               # the raked gravel garden in front
        c.quad((x - 1.2, VY + .02, 15.6), (2.4, 0, 0), (0, 0, 2.6), lambda s, t, px: "k1" if t % .35 < .1 else "white")
        R3.render(c, R3.ball(x, VY, 16.9, .55, .45, .5), ["k0", "k0", "k1", "k1", "white", "white"], (.6, .5, .6), 20 + k, (-.6, .62, -.5), .1, far=80, near=10, shadows=False, small=.1)

    # the right-hand houses, the inn and the old palace with its gold roof
    for k, (x, z, y, g) in enumerate(((5.0, 9.0, 1.0, False), (13.6, 8.6, 1.0, True), (19.0, 9.2, 1.0, False), (5.6, 17.2, 3.2, True), (9.0, 26.0, 5.4, False))):
        resort_house(c, x, z, y, grey=g, seed=k)
    PX, PZ, PY = 15.0, 16.0, 3.2
    c.box(PX, PY, PZ, PX + 7.0, PY + 2.0, PZ + 3.6, lambda s, t, px: "r0" if t < .2 or (s % 1.2 < .25) else "p" if not (3.0 < s < 4.0 and t < 1.6) else "k0",
          None, lambda *_: "r0", None)
    for (x0, x1, y0, rise) in ((PX - .6, PX + 7.6, PY + 2.0, 1.4), (PX + 1.6, PX + 5.4, PY + 3.2, 1.2)):
        poly3(c, [(x0, y0, PZ - .6), (x1, y0, PZ - .6), (x1 - .8, y0 + rise, PZ + 1.8), (x0 + .8, y0 + rise, PZ + 1.8)], lambda s, t, px: "r1" if s % .4 < .1 else "y")
        if x0 > PX:
            c.box(x0 + .3, PY + 2.0, PZ + .4, x1 - .3, y0, PZ + 3.0, lambda *_: "p", None, lambda *_: "r0", None)
    # lanterns, red maples, trees, and parasols left shut
    for x, z, y in ((-6.0, 6.0, 1.0), (-4.4, 15.0, 4.2), (4.6, 6.2, 1.0), (10.4, 12.0, 1.0), (10.6, 20.4, 3.2), (4.2, 1.2, .3)):
        stone_lantern(c, x, z, y, .9)
    for k, (x, z, y, h, red) in enumerate(((-24.0, 18.0, 4.2, 3.2, True), (-20.0, 8.0, 1.0, 3.6, False), (-15.0, 10.0, 1.0, 3.2, False), (-10.0, 7.4, 1.0, 3.4, False),
                                           (-26.0, 11.0, 1.0, 3.8, False), (-7.0, 12.6, 1.0, 2.8, True), (24.0, 10.0, 1.0, 3.4, False), (13.0, 19.6, 3.2, 2.6, True), (25.0, 18.0, 3.2, 3.6, False))):
        tree(c, x, z, h, ("r0", "p", "y") if red else ("g0", "g1", "g2"), ("r0", "r0", "r1"), 400 + k, y)
    parasol(c, -12.0, 2.4, .3, ("p", "white")); parasol(c, 6.0, 2.6, .3, ("w1", "white"))
    # one yacht moored off the left
    poly3(c, [(-21.0, .05, 1.0), (-17.0, .05, 1.0), (-17.5, .5, 1.3), (-20.6, .5, 1.3)], lambda *_: "white")
    tri(c, ((-19.4, .55, 1.15), (-19.4, 3.6, 1.15), (-17.8, .8, 1.15)), lambda x, y, z, px: "white" if y > 1.1 else "k1")
    return a


def deck(c, x0, z0, x1, z1, y=.9, rails=(), seed=1):
    """A stretch of the boardwalk: planks running along it, piles below, and rails on the sides named in rails ('l', 'r', 'f', 'b')."""
    along = (z1 - z0) >= (x1 - x0)
    c.box(x0, y - .25, z0, x1, y, z1, lambda *_: "r0", lambda *_: "r0", lambda *_: "r0",
          lambda u, t, px: "r0" if ((u if along else t) % .5) < max(.07, px * 1.2) else "r1")
    xs = [x0 + .2, x1 - .2]
    for x in xs:
        z = z0 + .2
        while z < z1:
            c.tube((x, 0, z), (x, y - .25, z), .09, .09, ["r0", "r0", "r1"])
            z += 2.0
    for side in rails:
        if side in "lr":
            x = x0 + .06 if side == "l" else x1 - .06
            c.tube((x, y + .75, z0), (x, y + .75, z1), .05, .05, ["r0", "r1"])
            z = z0
            while z <= z1 + 1e-6:
                c.tube((x, y, z), (x, y + .78, z), .05, .05, ["r0", "r1"]); z += 1.5
        else:
            z = z0 + .06 if side == "f" else z1 - .06
            c.tube((x0, y + .75, z), (x1, y + .75, z), .05, .05, ["r0", "r1"])
            x = x0
            while x <= x1 + 1e-6:
                c.tube((x, y, z), (x, y + .78, z), .05, .05, ["r0", "r1"]); x += 1.5


def stall(c, x, z, y, stripe, facing=1):
    """A snack stall: a counter, four poles and a striped awning tipped towards the walkway."""
    w, d = 2.4, 1.6
    c.box(x - w / 2, y, z, x + w / 2, y + 1.0, z + d, lambda u, t, px: "white" if t > .8 else "r0" if t < .15 else stripe if u % .6 < .3 else "white",
          lambda *_: "k1", lambda *_: "k1", lambda u, t, px: "t1" if (u * 3) % 1 > .5 else "y")
    for px_ in (x - w / 2 + .1, x + w / 2 - .1):
        c.tube((px_, y + 1.0, z + .1), (px_, y + 2.3, z + .1), .05, .05, ["k0", "white"])
    poly3(c, [(x - w / 2 - .2, y + 2.0, z - .5), (x + w / 2 + .2, y + 2.0, z - .5), (x + w / 2 + .2, y + 2.6, z + d), (x - w / 2 - .2, y + 2.6, z + d)],
          lambda s, t, px: stripe if (s / .4) % 2 < 1 else "white")
    c.quad((x - w / 2 - .2, y + 1.82, z - .5), (w + .4, 0, 0), (0, .18, 0), lambda s, t, px: stripe if (s / .4) % 2 < 1 else "white")


def resort_boardwalk():
    """On the boardwalk at the snack stalls, looking north: the decking running away over the sea between its lanterns, the long way
    round the lagoon off to the right, yachts at their moorings, and the resort's island waiting at the far end."""
    a = Art(dict(RES))
    c = Tilt(a, (-.6, 2.5, -9.0), .06, 168, 120, 48, math.radians(-4))
    a.bands([(0, "s1"), (44, "white")])
    cumulus(a, 30, 30, 50, 13, ["s1", "white", "white"], 5); cumulus(a, 196, 24, 44, 12, ["s1", "white", "white"], 11)

    def sea(x, z, px):
        v = fbm(x * .45, z * 1.5, 3)
        return "w1" if v > .62 or (px < .02 and v > .52) else "w0"
    c.ground(0, sea, 400)
    # the resort's island at the far end: a green hill, white houses stepping up it, the villa on the left
    IX, IZ, IW, IH, ID = 4.0, 112.0, 30.0, 13.0, 12.0
    R3.render(c, R3.union(R3.ball(IX, -2, IZ, IW, IH, ID), R3.ball(-26, -2, IZ + 4, 12, 7, 8)), ["g0", "g0", "g1", "g1", "g2", "g2"], (4, 3, 4), 31, (-.6, .62, -.5), .3, far=400, near=60, shadows=False, small=1.5)
    hill = lambda x, z: -2 + IH * math.sqrt(max(0, 1 - ((x - IX) / IW) ** 2 - ((z - IZ) / ID) ** 2))
    for k, (x, z) in enumerate(((-8, 102.5), (-1, 104.5), (6, 103.0), (13, 104.0), (19, 102.5), (3, 106.5), (10, 107.0))):
        y = hill(x, z) - .4
        c.box(x - 1.6, y, z, x + 1.6, y + 2.2, z + 2, lambda s_, t, px, k=k: "w1" if 1.0 < t < 1.7 and (s_ * 1.5) % 1 > .4 else ("white" if k % 3 else "k1"), None, lambda *_: "k1", None)
        tri(c, ((x - 1.9, y + 2.2, z - .2), (x + 1.9, y + 2.2, z - .2), (x, y + 3.3, z + 1)), lambda *_: "k0")
    y = hill(-17, 103.0) - .4
    c.box(-22, y, 103.0, -12, y + 2.4, 106, lambda s_, t, px: "w1" if .6 < t < 1.6 and (s_ * 1.4) % 1 > .15 else "white", None, None, None)
    c.box(-22.4, y + 2.4, 102.6, -11.6, y + 2.75, 106, lambda *_: "k0", None, None, lambda *_: "k1")
    c.ground(.02, lambda x, z, px: "t1" if 96.5 < z < 100.5 and abs(x - IX) < 26 and fbm(x * .3, 1, 2) > .25 else None, 400)

    # the main walk straight ahead, and the big deck at its end
    deck(c, -2.2, -8.0, 2.2, 6.0, rails="l")                          # the stalls' plaza we stand on
    deck(c, -6.0, -8.0, -2.2, 5.0, rails="lf")
    deck(c, -1.4, 6.0, 1.4, 40.0, rails="lr")
    deck(c, -6.0, 40.0, 7.0, 54.0, rails="lrb")
    c.quad((-1.6, .91, 44.0), (3.2, 0, 0), (0, 0, 4.0), lambda s, t, px: "k1" if t % .4 < .1 else "white")
    # the long way round: east along the lagoon's south side, then north
    deck(c, 2.2, 1.6, 22.0, 4.8, rails="fb")
    deck(c, 19.0, 4.8, 22.0, 40.0, rails="lr")
    deck(c, 7.0, 40.0, 22.0, 43.0, rails="fb")
    # lanterns in pairs along the walk
    for z in (8.0, 20.0, 32.0):
        for x in (-1.1, 1.1):
            stone_lantern(c, x, z, .9, 1.0)
    for x in (8.0, 14.0):
        stone_lantern(c, x, 2.0, .9, 1.0)
    # the snack stalls and the parasol tables round them
    stall(c, -4.4, -.8, .9, "p"); stall(c, -4.4, 2.0, .9, "g1")
    parasol(c, 5.0, 3.2, .9, ("w1", "white")); parasol(c, 11.0, 3.4, .9, ("p", "white"))
    # yachts at their moorings, and rocks breaking the water
    for k, (x, z, s) in enumerate(((-16.0, 18.0, 1.0), (12.0, 22.0, .9), (30.0, 34.0, 1.1), (-24.0, 50.0, 1.0), (32.0, 70.0, 1.2))):
        poly3(c, [(x - 2 * s, .05, z), (x + 2 * s, .05, z), (x + 1.6 * s, .5 * s, z + .3), (x - 1.6 * s, .5 * s, z + .3)], lambda *_: "white")
        c.quad((x - 2 * s, 0, z), (4 * s, 0, 0), (0, .06, 0), lambda *_: "k1")
        tri(c, ((x, .55 * s, z + .15), (x, 4.0 * s, z + .15), (x + 1.7 * s, .8 * s, z + .15)), lambda xx, y, zz, px: "white" if (y - .4) % 1.3 > .15 else "k1")
    for k, (x, z) in enumerate(((-9.0, 10.0), (6.0, 14.0), (14.0, 30.0), (-12.0, 34.0), (9.0, 52.0))):
        R3.render(c, R3.ball(x, -.2, z, .7, .55, .6), ["r0", "r0", "r1", "r1", "t1", "t1"], (.6, .5, .6), 40 + k, (-.6, .62, -.5), .2, far=120, near=4, shadows=False, small=.1)
    return a


# ------------------------------------------------------------------ Night Safari
NIGHT = dict(n0="343c68", n1="4c5890", n2="8088b8", m="f4f0d0", k="242c48", g0="26443e", g1="34604c", g2="52885c",
             d0="4a4858", d1="726e80", y="f8dc80", y2="c8a068", r0="5c4038", r1="906450", p="d85c70")
DAY = dict(n0="80b4ec", n1="a4ccf0", n2="d4e4f0", m="fcfcf0", k="284838", g0="3c7448", g1="5ca058", g2="98cc6c",
           d0="7c7468", d1="b0a890", y="f0dca0", y2="c8a070", r0="6c4834", r1="a87850", p="d85c70")


def _safari(night):
    """The tram road at the Night Safari: the road curving off into thick jungle under its lamps, a rope bridge slung between two rocky
    mounds overhead, a berry feeder in the long grass. At night: the moon, lamps lit, fireflies and eyes, dark but never black."""
    a = Art(dict(NIGHT if night else DAY))
    c = Tilt(a, (.4, 1.7, -10.0), -.08, 168, 120, 60, math.radians(6))
    a.bands([(0, "n0"), (30, "n1"), (52, "n2")])
    if night:
        for k in range(40):                                      # stars
            x, y = int(_h(k, 1, 77) * W), int(_h(k, 2, 77) * 46)
            if a.get(x, y) in ("n0", "n1"):
                a.set(x, y, "n2" if k % 3 else "m")
        for yy in range(14, 30):                                 # the moon, low on the right
            for xx in range(178, 200):
                if math.hypot(xx - 189, yy - 21) < 7.5:
                    a.set(xx, yy, "m" if math.hypot(xx - 187, yy - 19) < 6 or (xx + yy) % 2 else "n2")
        cumulus(a, 150, 30, 70, 10, ["n1", "n2", "n2"], 6)
    else:
        cumulus(a, 40, 26, 56, 13, ["n1", "m", "m"], 6); cumulus(a, 170, 20, 50, 12, ["n1", "m", "m"], 2)
    LIT = (.7, .55, -.4) if night else (-.6, .62, -.5)          # moonlight from the right, sun from the left
    LEAF, TRUNK = ("k", "g0", "g1") if night else ("g0", "g1", "g2"), ("k", "r0", "r0") if night else ("r0", "r0", "r1")

    def cx(z):                                                   # the road's middle, curving off to the left
        return -.4 - 3.4 * max(0, z - 2) ** 1.25 / 18

    def ground(x, z, px):
        r = abs(x - cx(z))
        if r < 1.55:                                             # dark asphalt, speckled
            return "d1" if _h(int(x * 5), int(z * 5), 2) > .94 else "d0"
        if r < 1.85:                                             # the light stone kerb
            return "n2" if (z % 1.0) > .08 or px > .05 else "d1"
        if x > 2.0 and z < 9:                                    # the long grass by the feeder
            return "g2" if (int(x * 6) + int(z * 2)) % 3 == 0 else "g1"
        return "g1" if fbm(x * .5, z * .5, 3) > .55 else "g0"
    c.ground(0, ground, 200)
    SX, SZ = cx(6.0) - 3.3, 6.0                                  # where the tram stop stands, kept clear

    # the ridge behind, the two rocky mounds, and the jungle on the ridge
    MOUNDS = [(-7.6, -1.0, 27.0, 5.0, 12.0, 4.8), (7.0, -1.0, 27.6, 4.8, 12.8, 4.6)]
    R3.render(c, R3.ball(-1.0, -2.0, 44.0, 30.0, 7.0, 8.0), [LEAF[0], LEAF[0], LEAF[1], LEAF[1], LEAF[2], LEAF[2]], (2.4, 1.8, 2.4), 51, LIT, .45, far=200, near=10, shadows=False, small=.6)
    R3.render(c, R3.union(*[R3.ball(*m) for m in MOUNDS]), ["k", "d0", "d0", "d1", "d1", "n2"] if night else ["r0", "d0", "d0", "d1", "d1", "y"], (1.6, 1.2, 1.6), 52, LIT, .35,
              lambda x, y, z, lit: "g2" if lit else "g1", .7, .35, far=200, near=10, shadows=False)

    rock = ("k", "d0", "d1", "n2", "r0", "y", "g1", "g2")
    for _ in range(2):                                           # plug the odd ray that slipped between the mounds' rocks
        for yy in range(1, H - 1):
            for xx in range(1, W - 1):
                if a.get(xx, yy) in ("n0", "n1", "n2") and all(a.get(xx + i, yy + j) in rock for i, j in ((1, 0), (-1, 0), (0, 1), (0, -1))) \
                        and sum(a.get(xx + i, yy + j) in ("n0", "n1", "n2") for i in (-2, -1, 0, 1, 2) for j in (-2, -1, 0, 1, 2)) < 6:
                    a.set(xx, yy, "d0")

    def mound_y(x, z):
        return max(m[1] + m[4] * math.sqrt(max(0, 1 - ((x - m[0]) / m[3]) ** 2 - ((z - m[2]) / m[5]) ** 2)) for m in MOUNDS)
    for k in range(46):                                          # a solid belt of treetops along the ridge
        x = -26 + 1.15 * k + .5 * (_h(k, 0, 5) - .5)
        tree(c, x, 33 + 3 * _h(k, 1, 5), 3.4 + 1.6 * _h(k, 2, 5), LEAF, TRUNK, 500 + k, 2.4)

    # the bridge: its ends sit on landings on the two mounds' tops, its posts sunk into the rock
    BZ, BY, SAG = 26.4, 9.8, 1.3
    L = MOUNDS[0][0]
    while mound_y(L, BZ) > BY:
        L += .05
    R = MOUNDS[1][0]
    while mound_y(R, BZ) > BY:
        R -= .05
    L, R = L - .4, R + .4                                        # a little way into the slope, so they bite
    for x0, x1 in ((L - 1.8, L + .2), (R - .2, R + 1.8)):        # the landings
        c.box(x0, BY - .3, BZ - .7, x1, BY, BZ + .7, lambda *_: "r0", lambda *_: "r0", lambda *_: "r0", lambda u, t, px: "r1" if u % .4 > .07 else "r0")
    pts = []
    for i in range(25):
        t = i / 24
        pts.append((L + (R - L) * t, BY - SAG * 4 * t * (1 - t)))
    for i in range(24):                                          # planks, seen from below and the side
        (x0, y0), (x1, y1) = pts[i], pts[i + 1]
        poly3(c, [(x0 + .04, y0, BZ - .45), (x1 - .04, y1, BZ - .45), (x1 - .04, y1 - .16, BZ - .45), (x0 + .04, y0 - .16, BZ - .45)], lambda *_, i=i: "r1" if i % 2 else "r0")
    for dz in (-.5, .5):                                         # hand ropes, and the hangers down to the planks
        c.tube((L, BY + 1.3, BZ + dz), (pts[1][0], pts[1][1] + 1.0, BZ + dz), .05, .05, ["r0", "r1"])
        c.tube((pts[-2][0], pts[-2][1] + 1.0, BZ + dz), (R, BY + 1.3, BZ + dz), .05, .05, ["r0", "r1"])
        for i in range(1, 23):
            (x0, y0), (x1, y1) = pts[i], pts[i + 1]
            c.tube((x0, y0 + 1.0, BZ + dz), (x1, y1 + 1.0, BZ + dz), .05, .05, ["r0", "r1"])
            if i % 3 == 0:
                c.tube((x0, y0, BZ + dz), (x0, y0 + 1.0, BZ + dz), .03, .03, ["r0", "r1"])
        for x in (L, R):
            c.tube((x, BY - 1.6, BZ + dz), (x, BY + 1.5, BZ + dz), .12, .12, ["r0", "r0", "r1"])
    for k, (x, dz) in enumerate(((-2.2, .6), (-.4, 1.2), (2.0, .4))):     # trees on the mounds, behind the landings
        m = MOUNDS[k % 2]
        tx = m[0] + x * (1 if k % 2 == 0 else -1)
        tree(c, tx, m[2] + dz, 2.4, LEAF, TRUNK, 520 + k, mound_y(tx, m[2] + dz) - .6)

    # the jungle: rows of trees all the way along both sides, and low canopy filling the gap under the bridge
    k = 0
    for row in range(14):
        z = 2.0 + 2.3 * row
        for sg in (-1, 1):
            x = cx(z) + sg * (2.9 + .7 * _h(row, sg, 12))
            while abs(x - cx(z)) < 26:
                k += 1
                tz = z + 1.0 * (_h(k, 1, 13) - .5)
                if sg > 0 and x < 6.0 and tz < 4.5 or math.hypot(x - SX, tz - SZ) < 2.8:   # leave the feeder and the stop their space
                    x += sg * 2.6
                    continue
                under = 17 < tz < 31 and L - 1 < x < R + 1        # under the bridge: lower crowns, so it hangs over the canopy
                if any(((x - m[0]) / m[3]) ** 2 + ((tz - m[2]) / m[5]) ** 2 < 1.1 for m in MOUNDS):
                    x += sg * 2.6
                    continue
                clear = abs(x + .5) < 6.0 + .45 * tz                # the view up the middle to the mounds stays open
                if under:
                    h = 2.6 + 1.0 * _h(k, 2, 13)
                elif clear:
                    h = 1.6 + .2 * tz * _h(k, 2, 13) if tz < 17 else 2.8 + .8 * _h(k, 2, 13)
                else:
                    h = 4.8 + 2.4 * _h(k, 2, 13)
                tree(c, x, tz, h, LEAF, TRUNK, 700 + k)
                x += sg * (2.2 + .8 * _h(k, 3, 13))
    for j in range(18):                                          # undergrowth along the road's edges
        z = 1.6 + 1.2 * j
        for sg in (-1, 1):
            x = cx(z) + sg * (2.1 + .5 * _h(j, sg + 3, 8))
            if sg > 0 and z < 5 or math.hypot(x - SX, z - SZ) < 2.4:
                continue
            puff(c, (x, .45, z), .75 + .3 * _h(j, sg + 5, 8), LEAF, 600 + j * 2 + sg, 1.3)

    # the lamps along the road; at night each throws a pool of warm light
    glows = []
    for j, z in enumerate((1.5, 7.0, 13.0, 19.5)):             # green iron posts with lantern heads
        x = cx(z) + (2.2 if j % 2 == 0 else -2.2)
        c.tube((x, 0, z), (x, .25, z), .14, .14, ["k", "g0", "g0"])
        c.tube((x, .25, z), (x, 2.7, z), .06, .06, ["k", "g0", "g1"])
        glass = (lambda *_: "y") if night else (lambda u, t, px: "m" if u < .15 else "n2")
        c.box(x - .2, 2.7, z - .2, x + .2, 3.2, z + .2, glass, (lambda *_: "y2") if night else (lambda *_: "d1"), lambda *_: "g0", None)
        c.box(x - .26, 3.2, z - .26, x + .26, 3.32, z + .26, lambda *_: "k", lambda *_: "k", lambda *_: "k", lambda *_: "g0")
        tri(c, ((x - .26, 3.32, z - .26), (x + .26, 3.32, z - .26), (x, 3.6, z)), lambda *_: "g0")
        glows.append(c.to((x, 2.9, z)) + (c.to((x, 0, z)),))
    # the tram stop: a thatched shelter on the road's left, with its bench
    for dx in (-1.1, 1.1):
        for dz in (-.6, .6):
            c.tube((SX + dx, 0, SZ + dz), (SX + dx, 1.9, SZ + dz), .07, .07, ["r0", "r0", "r1"])
    c.box(SX - .9, .5, SZ + .2, SX + .9, .62, SZ + .6, lambda *_: "r1", None, lambda *_: "r0", lambda *_: "r1")
    thatch = (lambda s_, t, px: "y2" if (s_ * 5 + t * 2) % 1 < .5 else "r1") if night else (lambda s_, t, px: "y" if (s_ * 5 + t * 2) % 1 < .5 else "y2")
    poly3(c, [(SX - 1.6, 1.8, SZ - 1.1), (SX + 1.6, 1.8, SZ - 1.1), (SX + 1.0, 2.9, SZ), (SX - 1.0, 2.9, SZ)], thatch)
    tri(c, ((SX + 1.6, 1.8, SZ - 1.1), (SX + 1.6, 1.8, SZ + 1.1), (SX + 1.0, 2.9, SZ)), lambda *_: "r1" if night else "y2")
    c.quad((SX - 1.6, 1.68, SZ - 1.1), (3.2, 0, 0), (0, .12, 0), lambda *_: "r0")

    if night:
        lift = {"d1": "y2", "d0": "d1", "g0": "g1", "g1": "g2", "k": "g0", "y2": "y"}
        for (fx, fy, d, (gx, gy, _)) in glows:
            r = 30.0 / max(d, 1)
            for yy in range(max(0, int(fy - r * 3)), min(H, int(gy + r * 2))):
                for xx in range(max(0, int(gx - r * 9)), min(W, int(gx + r * 9))):
                    q = min(math.hypot((xx - gx) / (r * 8), (yy - gy) / (r * 3.2)), math.hypot((xx - fx) / (r * 3), (yy - fy) / (r * 3)))
                    v = a.get(xx, yy)
                    if q < 1 and v in lift and BAYER[yy % 4][xx % 4] / 16 < (1 - q) * .9:
                        a.set(xx, yy, lift[v])

    # the berry feeder in the long grass: a post, a little roof, a tray of berries
    FX, FZ = 3.0, 1.2
    c.tube((FX, 0, FZ), (FX, 1.2, FZ), .09, .09, ["r0", "r0", "r1"])
    c.box(FX - .55, 1.2, FZ - .4, FX + .55, 1.42, FZ + .4, lambda u, t, px: "r1" if t > .1 else "r0", lambda *_: "r0", lambda *_: "r0", lambda *_: "r1")
    for j in range(9):                                           # the berries heaped in the tray
        bx, bz = FX - .38 + .38 * (j % 3), FZ - .25 + .25 * (j // 3)
        R3.render(c, R3.ball(bx, 1.42, bz, .15, .13, .15), ["r0", "p", "p", "p", "m", "m"] if j % 4 else ["r0", "y2", "y2", "y", "m", "m"], (.2, .2, .2), 70 + j, LIT, .05, far=40, near=1, shadows=False, small=.02)
    for sg in (-1, 1):
        c.tube((FX + sg * .4, 1.42, FZ - .3), (FX + sg * .4, 1.9, FZ - .3), .03, .03, ["r0", "r1"])
    poly3(c, [(FX - .6, 1.85, FZ - .55), (FX + .6, 1.85, FZ - .55), (FX + .6, 2.15, FZ + .45), (FX - .6, 2.15, FZ + .45)], lambda s, t, px: "r1" if s % .3 > .06 else "r0")
    for j in range(10):                                          # long grass blades in front of it
        x = 2.6 + .25 * j
        c.tube((x, 0, 1.4 + .2 * _h(j, 1, 9)), (x + .1 * (_h(j, 2, 9) - .5), .55 + .3 * _h(j, 3, 9), 1.4), .05, .01, [LEAF[0], LEAF[1], LEAF[2]])

    if night:                                                    # eyes in the dark, and fireflies
        placed = 0
        for j in range(600):
            x, y = 8 + int(_h(j, 1, 33) * (W - 20)), 70 + int(_h(j, 2, 33) * 34)
            if all(a.get(x + i, y + q) == "k" for i in range(-2, 5) for q in (-1, 0, 1)):
                a.set(x, y, "y"); a.set(x + 2, y, "y")
                placed += 1
                if placed == 3:
                    break
        for j in range(30):
            x, y = int(_h(j, 1, 91) * W), 60 + int(_h(j, 2, 91) * 46)
            if a.get(x, y) in ("k", "g0", "g1"):
                a.set(x, y, "y")
    return a


def night_safari():
    return _safari(True)


def night_safari_day():
    return _safari(False)
