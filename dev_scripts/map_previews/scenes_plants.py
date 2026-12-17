"""The two plants, drawn again from their finished maps (data/maps/DesalinationPlant and PowerPlant).

One unit is one map tile across. The camera is level, so walls stay upright; the horizon sits low in the frame to look up.
"""
import math

from kit import Art, H, W, _h, noise
from persp import Cam, blades
from scenes_sevii import BAYER, plume
from scenes_v2 import cumulus
from world import poly3, puff, tree, water


def desalination_plant(rebuilt=False):
    """On the drive, looking up at the front: boiler house, offices with the wave sign, filter hall.

    Rebuilt (the map's look A2), from the other side of the drive: no chimneys, and both sides carry on the offices' front under blue roofs.
    """
    a = Art(dict(s1="8cbcec", s2="c0dcf4", white="fcfcf4", k="384060", c1="6c7490", c2="a0a8c0", c3="d4d8e4", b0="7c4440", b1="b46850", u0="5890c8",
                 red="d04c4c", y="f0c850", g0="3c7850", g1="6cb468", g2="a8dc84"))
    a.bands([(0, "s1"), (46, "s2")])
    cumulus(a, 34, 46, 44, 18, ["s2", "white", "white"], 5); cumulus(a, 196, 40, 50, 20, ["s2", "white", "white"], 12)
    hz = 84
    c = Cam(a, (-15.0, 1.9, 4.5), .30, 176, 120, hz) if rebuilt else Cam(a, (12.0, 1.9, -1.5), -.40, 206, 120, hz)
    Z = 30.0

    def ground(x, z, px):
        if z > Z + 4:
            return "g1"
        road = abs(x) < 2.6 or (abs(x) < 8.3 and z > 22.5) or (-18.2 < x < 19.5 and z > 26.5)
        if road:
            if abs(x) < 2.6 and z < 25:
                for az in (9.6, 14.2, 20.6):                      # the yellow arrows up the drive
                    t = (z - az) / 2.6
                    if 0 < t < 1 and abs(x) < (.17 if t < .52 else .62 * (1 - t) / .48):
                        return "y"
            if -14.6 < x < -9.8 and z > 27 and (x + z * .7) % 1.1 < .5:      # keep clear
                return "y"
            edge = min(abs(abs(x) - 2.6), 9) if z < 22.5 else 9
            if edge < .12:
                return "c3"
            return "c2" if noise(x * 1.7, z * .8, 3) > .78 else "c1"
        n = noise(x * 1.1, z * .7, 8) * .6 + noise(x * 2.7, z * 1.5, 5) * .4
        return "g2" if n > .60 else "g1" if n > .33 else "g0"
    c.ground(0, ground, 90)
    for k in range(9):                                            # the wood beyond the fence
        for sg in (-1, 1):
            tree(c, sg * (22.5 + 2.6 * k) + .6, 38 + (k % 3) * 2.5, 8.5 + 1.5 * _h(k, sg, 4), ("g0", "g1", "g2"), ("k", "b0", "b0"), k + 20 * sg, 0, "tall")

    if not rebuilt:
        # ---- the boiler house: brick, a long red roof, fire in the windows
        def brick(s, t, px):
            if t > 5.35:
                return "c3" if t > 5.6 else "b0"
            x = s - 18
            if abs(x + 12.0) < .85 and t < 2.4:
                return "k"
            for wx in (-13.5, -10.5):
                if abs(x - wx) < .5 and 2.9 < t < 3.9:
                    return "b0" if abs(x - wx) > .36 or t > 3.75 else "k" if abs(x - wx) < .06 else "y" if t < 3.45 else "red"
            if t % .74 < max(.16, px):
                return "b0"
            return "red" if t % .74 > .60 and noise(s * .7, int(t / .74), 4) > .45 else "b1"
        c.quad((-18, 0, Z), (11, 0, 0), (0, 5.9, 0), brick)
        c.quad((-18.2, 5.8, Z - .2), (11.3, 0, 0), (0, 4.6, 12), lambda s, t, px: "b0" if s % .62 < .2 or t < .3 or t % 4.4 < .25 else "b1")
        # ---- the filter hall: ribbed steel under a blue roof
        def steel(s, t, px):
            if t > 4.9:
                return "k" if t < 5.2 and s % 1.5 < .9 else "c1" if t < 5.3 else "u0"
            if 2.2 < s < 6.4 and t < 2.9:
                if t > 2.6:
                    return "k" if s % .8 < .5 else "c2"
                if abs(s - 4.3) < .10 or s < 2.35 or s > 6.25:
                    return "k"
                return "y" if t < .3 and (s + t) % .6 < .3 else "c1" if t % .6 < .14 else "white"
            return "c2" if s % .46 < .17 else "c3"
        c.quad((7.5, 0, Z), (12.2, 0, 0), (0, 5.6, 0), steel)
        c.quad((7.4, 5.5, Z - .25), (12.5, 0, 0), (0, 4.4, 12), lambda s, t, px: "u0" if s % .9 < .42 or t < .25 else "s2" if s % .9 > .74 else "s1")

    # ---- the offices stand forward of both
    X0, X1, F = -7.4, 7.4, Z - 2.2

    def base(s, t, px):
        x = s - 7.4
        if t > 3.0:
            return "c3"
        if abs(x) < 1.0 and t < 2.5:                              # the doors
            if t > 2.1:
                return "y"
            return "c3" if abs(x) > .84 else "k" if abs(x) < .06 or t > 2.0 else "s2" if (x + t) % 1.1 < .4 else "u0"
        u = (abs(x) - 1.7) % 1.95
        if abs(x) > 1.7 and abs(x) < 7.3 and u < 1.35:
            if 1.95 < t < 2.3:
                return "y"
            if .95 < t < 1.95:
                return "k" if u < .1 or u > 1.25 or t < 1.05 or abs(u - .67) < .05 else "s2" if (u + t) % .9 < .34 else "u0"
        return "y" if .5 < t < .75 else "c1"

    def glass(s, t, px):
        x = s - 7.0
        if t > 6.15:
            return "white" if t > 6.4 else "c3"
        if abs(abs(x) - 2.45) < .22 or abs(x) > 6.8:
            return "c3" if (x + .22) % 4.9 < .25 else "c2"
        f = t % 2.05
        if f > 1.72:
            return "c3" if f > 1.84 else "c1"
        if (x + .1) % 1.08 < max(.11, px * .8):
            return "k"
        g = (x * .9 + t * .9 + 20) % 7.2                          # the sky in the panes
        return "white" if g < .8 else "s2" if g < 2.6 or f < .34 else "s1" if f < 1.2 else "u0"
    if rebuilt:
        wings(a, c, Z, base, glass)
    c.box(X0, 0, F, X1, 3.2, Z + 6, base, None, lambda s, t, px: "c2" if t > 3 else "b1" if .5 < t < .75 else ("k" if 1.95 < t < 2.2 else "u0") if .95 < t < 2.2 and (s - .6) % 1.95 < 1.2 else "k")
    c.quad((-7.0, 3.2, F + .35), (14.0, 0, 0), (0, 6.7, 0), glass)
    c.quad((7.0, 3.2, F + .35), (0, 0, Z + 6 - F), (0, 6.7, 0), lambda s, t, px: "c3" if t > 6.15 else "c2" if t % 2.05 > 1.72 or s < .4 or abs(s - 4) < .2 else "k" if s % 1.08 < .12 else "s1" if (s + t) % 5 < .9 else "u0")
    for x in (-3.6, 3.6):                                         # dishes on the roof
        c.tube((x, 9.9, F + 3), (x, 11.0, F + 3), .12, .1, ["c1", "c2"]); sx, sy, d = c.to((x, 11.5, F + 3))
        a.fill(a.ell(sx, sy, 6.4, 4.2), "c1"); a.fill(a.ell(sx - .6, sy - .8, 5.4, 3.3), "c3"); a.line(sx, sy, sx + 2, sy - 5, "k")

    def sign(s, t, px):                                           # two waves and a drop
        if min(s, 6.4 - s, t, 2.0 - t) < .17:
            return "c2"
        x, y = s - 3.2, t - .78
        if abs(x) < .62:
            return "white" if math.hypot(x * .95, y) < .40 or (0 < y < .86 and abs(x) < .40 * (1 - y / .86)) else "k"
        if .85 < abs(x) < 2.85:
            for o in (-.18, .56):
                if abs(y - o - .16 * math.sin(abs(x) * 6.3)) < .15:
                    return "s2"
        return "k"
    c.quad((-3.2, 3.3, F - .45), (6.4, 0, 0), (0, 2.0, 0), sign)
    c.quad((-1.5, 2.5, F - .9), (3.0, 0, 0), (0, .45, 0), lambda s, t, px: "y" if t > .12 else "b1")      # the awning over the doors

    if not rebuilt:
        # ---- the two chimneys in front of the boiler house
        for x, top in ((-15.6, 12.2), (-9.2, 12.2)):
            c.cyl(x, Z - 2.0, 1.05, 0, .5, lambda q, y, px: "white" if y > .35 else "c2" if q < .4 else "c1", "c3")

            def stack(q, y, px):
                band = y % 4.4 > 2.2
                if y > 11.7:
                    return "white" if q < -.2 else "c2" if q < .5 else "c1"
                if abs(q + .05) < .10 and y % .5 < .25:               # rungs
                    return "k"
                return ("red" if q < .42 else "b0") if band else ("white" if q < .05 else "c3" if q < .5 else "c2" if q < .82 else "c1")
            c.cyl(x, Z - 2.0, .78, .5, top, stack)
            sx, sy, _ = c.to((x, top, Z - 2.0))
            plume(a, sx, sy - 1, 30, 2.6, .20, ("c2", "c3", "white"), int(-x) + 3)

    # ---- pipes from the hall, down the lawn and under our feet
    for x in (13.6, 15.6):
        c.tube((x, .55, Z - .3), (x - .4, .55, 7.5), .42, .42, ["k", "c1", "c2", "c3", "white", "white"])
        for z in (26, 21, 17, 13.6, 11):
            c.tube((x - .4 * (Z - z) / 21, .55, z), (x - .4 * (Z - z) / 21, .55, z - .35), .52, .52, ["k", "c1", "c1", "c2", "c3"])
    if rebuilt:
        transformer(a, c, -19.0, 22.8)
    else:
        # ---- the yellow truck by the hall's shutters
        tx, tz = 8.3, 26.3
        c.box(tx, .5, tz, tx + 5.2, 1.15, tz + 1.8, lambda s, t, px: "b1" if t < .14 else "y", lambda s, t, px: "y", None)
        c.box(tx + 1.8, 1.15, tz, tx + 5.2, 2.3, tz + 1.8, lambda s, t, px: "c3" if t > .98 or s < .12 or s > 3.28 else "c1" if s % .5 < .14 else "k", lambda s, t, px: "c3")
        c.box(tx, 1.15, tz, tx + 1.6, 2.5, tz + 1.8, lambda s, t, px: "k" if .2 < t < .95 and (abs(s - .75) < .06) else "s2" if .2 < t < .95 and .2 < s < 1.4 else "white", lambda s, t, px: "s1" if .2 < t < .95 else "white")
        for x in (tx + 1.0, tx + 4.1):
            sx, sy, d = c.to((x, .48, tz - .05)); a.fill(a.ell(sx, sy, 3.5, 3.5), "k"); a.fill(a.ell(sx, sy, 1.3, 1.3), "c2")
        # ---- drums, crates and lamps round the forecourt
        for x, z, k in ((-7.6, 25.6, "u0"), (-7.6, 24.3, "u0"), (-7.5, 23.0, "red"), (6.6, 26.4, "red"), (17.9, 25.5, "red")):
            c.cyl(x, z, .5, 0, 1.25, lambda q, y, px, k=k: "k" if abs(y % .45 - .04) < .05 or q > .8 else "white" if abs(q + .45) < .14 else k, k)
    for z in (23.2, 21.2):
        for x in (-3.9, 3.9):
            c.cyl(x, z, .12, 0, .55, lambda q, y, px: "c1"); c.cyl(x, z, .55, .55, .80, lambda q, y, px: "white" if q < .2 else "c2", "c3")
    # ---- lawns: hedges, flowers, trees, and the low fence
    for x, z, h in ((-22.5, 25.5, 4.2), (9.6, 23.6, 3.8), (12.0, 22.6, 3.6), (18.6, 23.5, 4.2)) if rebuilt else ((-17.0, 23.5, 4.0), (-13.4, 22.8, 3.8), (-10.2, 23.4, 3.6), (18.6, 23.5, 4.2)):
        tree(c, x, z, h, ("g0", "g1", "g2"), ("k", "b0", "b0"), int(x * 3) + 90, 0, "tall")
    for k in range(26):
        sg = -1 if k % 2 else 1
        x, z = sg * (3.5 + 9 * _h(k, 1, 7)), 12.6 + 7 * _h(k, 2, 7)
        if sg > 0 and x > 11.5:
            continue
        puff(c, (x, .28, z), .46, ("g0", "g1", "g2"), k + 3, 1.3)
        sx, sy, d = c.to((x, .55, z))
        if k % 3 and d > 4:
            for q in range(3):
                a.rect(int(sx + (q - 1) * 3), int(sy + q % 2), 2, 1, "red" if k % 2 else "white")
    for sg in (-1, 1):
        for k in range(9):
            x = sg * (3.1 + 2.2 * k)
            if sg > 0 and 11.6 < x < 16.4:
                continue
            c.box(x - .06, 0, 17.6, x + .06, 1.05, 17.7, lambda s, t, px: "white" if t > .9 else "c2")
            if k < 8 and not (sg > 0 and 9.5 < x < 16.4):
                c.path([(x, .95, 17.65), (x + sg * 2.2, .95, 17.65)], "white"); c.path([(x, .55, 17.65), (x + sg * 2.2, .55, 17.65)], "c2")
    blades(a, -4, 38, 114, 13, lambda x: .4 - x / 80, ["g0", "g1", "g2"], 5, 30)
    return a


def wings(a, c, Z, base, glass):
    """The rebuilt plant's two sides: the offices' own front carried on, with membrane tubes behind the glass on the left."""
    TOP = 7.6

    def foot(s, t, px):
        return base(9.1 + (s - .45) % 3.9, t, px)                 # past the doors: windows all the way

    def racks(s, t, px):
        if t > 4.0:
            return "u0" if t > 4.28 else "white" if t > 4.16 else "c3"
        u = s % 5.3
        if u < .42 or s > 10.6:
            return "c3" if u < .16 else "c2"
        if t < .34:
            return "c3" if t > .18 else "c2"
        x, y = (u - .48) % 1.6 - .8, (t - .46) % 1.76 - .88
        q = math.hypot(x, y)
        if q > .78 or u > 5.24:
            return "k"
        if q < .22:
            return "u0"
        if q < .40:
            return "s1"
        return "white" if y - x > -.25 else "s2" if y - x > -.75 else "u0"

    def panes(s, t, px):
        if t > 4.0:
            return "u0" if t > 4.28 else "white" if t > 4.16 else "c3"
        return glass(s + 2.4, t, px)
    roof = lambda s, t, px: "white" if t < .22 else "u0" if s % 1.2 < .78 else "s2" if s % 1.2 > 1.0 else "s1"
    # the two roofs run back behind the offices
    c.quad((-18.2, TOP - .1, Z - .2), (11.2, 0, 0), (0, 4.4, 13), roof)
    c.quad((7.2, TOP - .1, Z - .2), (12.5, 0, 0), (0, 4.4, 13), lambda s, t, px: "white" if t < .22 else "u0" if s % 2.4 < 1.6 else "s1")
    c.quad((-18, 0, Z), (11.2, 0, 0), (0, 3.2, 0), foot)
    c.quad((-18, 3.2, Z + .25), (11.2, 0, 0), (0, 4.4, 0), racks)

    def dock(s, t, px):                                           # the loading doors
        if 1.6 < s < 5.8 and t < 2.9:
            if t > 2.6:
                return "k" if s % .8 < .5 else "c2"
            if abs(s - 3.7) < .10 or s < 1.75 or s > 5.65:
                return "k"
            return "y" if t < .3 and (s + t) % .6 < .3 else "c1" if t % .6 < .14 else "white"
        return foot(s + .6, t, px)
    c.quad((7.4, 0, Z), (12.2, 0, 0), (0, 3.2, 0), dock)
    c.quad((7.4, 3.2, Z + .25), (12.2, 0, 0), (0, 4.4, 0), panes)

    # ---- two tanks on the left roof, and the pipe from them across to the other one
    for x in (-15.2, -10.6):
        def tank(q, y, px):
            t = y - 7.9
            if t > 3.3:
                return "white" if q < .35 else "c3"
            if abs(q + .30) < .08:
                return "k" if t % .5 < .26 else "c2"
            if 1.7 < t < 2.4:
                return "s1" if q < .45 else "u0"
            return "white" if q < -.15 else "c3" if q < .5 else "c2"
        c.cyl(x, Z + 5.5, 1.75, 7.9, 11.5, tank, "c3")
    pipe = ["k", "c1", "c2", "c3", "white", "white"]
    c.tube((-9.0, 8.9, Z + 5.5), (8.0, 8.9, Z + 5.5), .34, .34, pipe)
    c.tube((8.0, 8.9, Z + 5.5), (15.2, 8.9, Z + 5.5), .34, .34, pipe)
    c.tube((15.2, 9.0, Z + 5.5), (15.2, 10.4, Z + 13), .34, .34, pipe)
    for x in (9.4, 12.4, 14.9):
        c.tube((x, 8.9, Z + 5.45), (x + .35, 8.9, Z + 5.45), .46, .46, ["k", "c1", "c1", "c2", "c3"])


    # the offices' near side, which only shows from here
    side = lambda s, t, px: "c3" if t > 6.15 else "c2" if t % 2.05 > 1.72 or s < .3 or s > 2.0 else "k" if abs(s - 1.15) < .07 else "s1" if (s + t) % 5 < .9 else "u0"
    c.quad((-7.4, 0, Z), (0, 0, -2.2), (0, 3.2, 0), lambda s, t, px: "c2" if t > 3 else "b1" if .5 < t < .75 else "k")
    c.quad((-7.0, 3.2, Z + .25), (0, 0, -2.1), (0, 6.7, 0), side)


def transformer(a, c, x, z):
    """The power comes in here now, instead of from the boilers."""
    c.cyl(x, z, 1.15, 0, 2.5, lambda q, y, px: "k" if y < .2 else "y" if abs(q) < .24 and .5 < y < 1.2 else "k" if abs(q) < .74 and (q * 5) % 1 < .34 and .3 < y < 1.7 else "white" if q < -.1 else "c3" if q < .6 else "c2", "white")
    for dx in (-.66, 0, .66):
        c.cyl(x + dx, z, .17, 2.5, 4.5, lambda q, y, px: "b1")
        for k in range(5):                                        # its ribs
            c.cyl(x + dx, z - .1, .29 - .015 * k, 2.6 + .4 * k, 2.82 + .4 * k, lambda q, y, px: "b1" if q > .45 else "red", "red")


def desalination_rebuilt():
    return desalination_plant(True)


def power_plant():
    """From the pier: the quay and the striped plant behind it, a giant on the headland, and the rest out at sea."""
    a = Art(dict(s1="8cc0f0", s2="bce0f8", white="fcfcf8", t2="ccd4e4", t1="8c98b4", k="3c4464", sea="4c74c4", sea2="78a8e0", g0="3c7850", g1="70b860", g2="b0dc78",
                 red="e0644c", y="f4cc48", b1="a87c68", st="b8b4bc"))
    a.bands([(0, "s1"), (30, "s2")])
    cumulus(a, 44, 66, 60, 26, ["s2", "white", "white"], 11); cumulus(a, 214, 58, 52, 24, ["s2", "white", "white"], 4)
    hz = 76
    c = Cam(a, (0, 3.0, 0), 0, 190, 120, hz)
    Q, QX, QY = 21.0, 1.6, 1.5                                     # the quay's edge, its corner, its height above the water
    cape = lambda z: 5.2 + .7 * math.sin(z * .6) + max(0, 19 - z) * .35      # the headland's shore on our side

    def top(x, z):
        if x < QX and z > Q:
            return "quay"
        if z > 17 + .4 * math.sin(x * .9) + max(0, 9.5 - x) * 1.1 and cape(z) < x < 15.5 + .8 * math.sin(z * .8) and z < 33:
            return "grass"
        if z > 33 and x < 12:
            return "grass"
        return None

    def land(x, z, px):
        k = top(x, z)
        if k == "quay":
            if z < Q + 5:                                         # pale slabs, then asphalt
                return "t1" if (z - Q) % 1.7 < px * 3 or x % 1.7 < px * 1.1 else "t2"
            return "y" if abs(x + 5.5) < .16 and z < 33 else "t1"
        if k == "grass":
            n = noise(x * 1.2, z * .8, 8) * .6 + noise(x * 2.9, z * 1.7, 5) * .4
            return "g2" if n > .58 else "g1" if n > .32 else "g0"
        return None
    c.ground(QY, land, 70)

    # the quay's wall: coping, fenders, piles
    c.quad((-30, -.2, Q), (30 + QX, 0, 0), (0, QY + .2, 0), lambda s, t, px: "white" if t > 1.45 else "k" if s % 2.1 < .42 and t < 1.3 else "k" if t < .28 else "t1" if t < .9 else "st")
    c.quad((QX, -.2, Q), (0, 0, 12), (0, QY + .2, 0), lambda s, t, px: "white" if t > 1.45 else "k" if s % 2.1 < .5 else "t1")
    for x in (-12.4, -6.9, -2.2, .9):                              # bollards
        c.cyl(x, Q + .5, .20, QY, QY + .5, lambda q, y, px: "k"); c.cyl(x, Q + .5, .34, QY + .5, QY + .75, lambda q, y, px: "t1" if q < 0 else "k", "t2")
    # the headland's rim: turf over brown earth
    for x in range(W):
        for z10 in range(160, 340):
            z = z10 / 10; wx = (x + .5 - c.vx) / c.f * z
            if z < 33 and top(wx, z) == "grass":
                y0, y1 = c.to((wx, QY, z))[1], c.to((wx, 0, z))[1]
                for y in range(int(y0), int(y1) + 1):
                    f = (y - y0) / (y1 - y0)
                    c.put(x, y, z - .02, "g0" if f < .16 else "b1" if f < .78 + .2 * (noise(x / 3, y / 3, 4) - .5) else "k")
                break

    # ---- the striped plant: three towers, yellow, blue and steel
    def towers(cx, cz, s):
        def skin(hh):
            def p(q, y, px):
                t = y - QY
                if t > hh - .42 * s:
                    return "white" if q < .35 else "t2"
                face = int((q + 1) * 1.5)                          # three flat sides to us
                lit = face < 2
                edge = abs((q + 1) * 1.5 % 1 - .0) < .10
                v = (t / s) % 2.3
                if v < .55:
                    return "t1" if lit else "k"
                if v < .62 or 1.36 < v < 1.44:
                    return "k"
                if v < 1.36:
                    return "y" if lit and not edge else "b1" if not lit else "white"
                if v < 1.80:
                    return "sea" if lit else "k"
                return "sea2" if v < 1.98 else "t1" if lit else "k"
            return p
        for dx, dz, r, hh in ((-2.9, .9, 1.75, 4.9), (2.9, .9, 1.75, 4.9), (0, 0, 1.85, 7.2)):
            c.cyl(cx + dx * s, cz + dz * s, r * s, QY, QY + hh * s, skin(hh * s))
            c.cyl(cx + dx * s, cz + dz * s, .75 * s, QY + hh * s, QY + (hh + .42) * s, lambda q, y, px: "white" if q < -.2 else "t2" if q < .5 else "t1")      # fans on the roof
        c.quad((cx - .6 * s, QY, cz - 1.9 * s), (1.2 * s, 0, 0), (0, 2.3 * s, 0), lambda u, t, px: "k" if t > 1.5 * s or min(u, 1.2 * s - u) < .14 * s else "y" if t > .5 * s else "white")
    towers(-7.2, 37, 1.38)

    # ---- storage tanks
    for x, z, n in ((-20.2, 38, 0), (-16.2, 35.5, 1)):
        def tank(q, y, px, n=n):
            t = y - QY
            if t > 5.1:
                return "white" if q < .3 else "t2"
            if 3.2 < t < 4.2:
                return ("sea2" if n else "red") if q < .5 else ("sea" if n else "b1")
            if abs(q - .45) < .07:
                return "k"
            return "t1" if t % 1.3 < px * 1.1 and t > .4 else "white" if q < -.2 else "t2" if q < .55 else "t1"
        c.cyl(x, z, 2.0, QY, QY + 5.4, tank)
    # ---- a warehouse
    x0, z0 = -14.6, 29.0
    c.quad((x0, QY, z0), (5.0, 0, 0), (0, 2.3, 0), lambda s, t, px: "k" if 1.6 < s < 2.8 and t < 1.6 else "k" if t > 2.2 else "t1" if t % .42 < .14 else "st")
    c.quad((x0 - .2, QY + 2.2, z0 - .2), (5.4, 0, 0), (0, 1.5, 3), lambda s, t, px: "white" if t > 2.5 else "k" if t < .12 else "t1" if s % .5 < .18 else "st")
    c.quad((x0 + 5.0, QY, z0), (0, 0, 4), (0, 2.3, 0), lambda s, t, px: "t1")
    # ---- transformers with their orange insulators and slack wires
    caps = []
    for x, z in ((-3.0, 30.5), (-.1, 30.5)):
        c.cyl(x, z, .95, QY, QY + 1.75, lambda q, y, px: "k" if y < QY + .2 else "y" if abs(q) < .22 and QY + .4 < y < QY + .95 else "k" if abs(q) < .72 and (q * 5) % 1 < .34 and y < QY + 1.3 else "white" if q < -.1 else "t2" if q < .6 else "t1", "white")
        for dx in (-.55, 0, .55):
            c.cyl(x + dx, z, .20, QY + 1.75, QY + 3.3, lambda q, y, px: "b1" if y % .42 < .14 or q > .5 else "red", "red")
            caps.append((x + dx, QY + 3.3, z))
    for p, q in zip(caps[:3], caps[3:]):
        c.path([(p[0] + (q[0] - p[0]) * t / 6, p[1] - .5 * math.sin(math.pi * t / 6), p[2]) for t in range(7)], "k")
    # ---- cabinets along the quay
    for x, k in ((-11.2, "sea2"), (-9.2, "red"), (-5.6, "sea2")):
        c.box(x, QY, Q + 2.6, x + 1.3, QY + 1.5, Q + 3.6, lambda s, t, px, k=k: "white" if t > 1.36 else "k" if t < .16 else k if .5 < t < .95 and .14 < s < 1.16 and s % .36 > .08 else "t2", lambda s, t, px: "white", lambda s, t, px: "t1", lambda s, t, px: "white")

    # ---- turbines
    def turbine(x, z, h, phase, gy, blade, sea=False, s=1.0, ax=(-.50, -.866)):
        far = z > 45
        if sea:
            c.cyl(x, z, .62 * s, 0, 1.6 * s, lambda q, y, px: "y" if q < .4 else "b1")
            c.cyl(x, z, 1.0 * s, 1.6 * s, 1.95 * s, lambda q, y, px: "y" if q < .5 else "b1")
            gy = 1.95 * s
        else:
            c.cyl(x, z, 1.15 * s, gy, gy + .45, lambda q, y, px: "white" if q < -.3 else "t2" if q < .4 else "t1", "t2")
        sx, _, zz = c.to((x, 0, z))
        for y in range(H):
            wy = c.pos[1] - (y + .5 - c.vy) / c.f * z - gy
            if 0 <= wy <= h:
                hw = (.62 + (.30 - .62) * wy / h) * s / z * c.f
                if hw < 1:
                    c.put(sx, y, z, "white"); c.put(sx + 1, y, z, "t1")
                    continue
                for xx in range(int(sx - hw), int(sx + hw) + 1):
                    q = (xx + .5 - sx) / hw
                    ring = not sea and abs(wy % (h * .36) - .1) < z / c.f
                    door = not sea and abs(q + .2) < .26 and .5 < wy < 1.9
                    c.put(xx, y, z, "k" if door else "t1" if ring or q > .62 else "white" if q < .0 else "t2")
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
                    X, Y, Z_ = c.to((hub[0] + e1[0] * u_, hub[1] + v_, hub[2] + e1[1] * u_))
                    shade = (sd < -.1) == (q > .5)
                    col = "white" if not shade else "t2" if .14 < q < .86 else "t1"
                    if .62 < t < .74 or t > .88:                   # the red band and tip
                        col = "red" if not shade or far else "b1"
                    c.put(X, Y, Z_ - .2, col)
        c.tube(hub, (hub[0] + ax[0] * .6 * s, hy, hub[2] + ax[1] * .6 * s), .46 * s, .12 * s, ["t1", "t2", "white", "white"])
    for x, z, ph in ((25.5, 95, .2), (29.8, 52, 1.25), (10.6, 60, .4)):
        turbine(x, z, 8.6, ph, 0, 5.6, True, 1.25)
    turbine(9.4, 22.0, 7.5, .62, QY, 6.4, False, 1.12)
    # the steel beam out from the quay, marked in yellow
    c.box(QX - .1, QY - .42, Q + 2.0, 6.6, QY - .04, Q + 2.7, lambda s, t, px: "k" if t < .12 else "y" if s % 1.2 < .4 else "t2", None, None, lambda s, t, px: "y" if s % 1.2 < .4 else "white")
    for x, z in ((12.5, 24.5), (13.9, 27), (6.4, 26.5), (7.4, 29)):   # scrub on the headland
        puff(c, (x, QY + .3, z), .6, ("g0", "g1", "g2"), int(x * 5), 1.4)
    for k in range(7):                                            # woods behind the yard
        tree(c, -26 + 4.6 * k, 52, 7.6 + 1.5 * _h(k, 2, 4), ("g0", "g1", "g2"), ("k", "k", "b1"), k + 7, QY, "tall")
    water(a, c, hz, ("sea", "sea2", "white"), {"white": "sea2", "t2": "sea2"}, .76, 8)
    return a


PLACES = [("desalination_plant", "Desalination Plant"), ("desalination_rebuilt", "Desalination Plant"), ("power_plant", "Power Plant")]
