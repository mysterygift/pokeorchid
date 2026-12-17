"""Previews for the end of Tosa's road and the player's own corner of it: Challenger's Trail, the Pokémon League and the allotments."""
import math
import os

from kit import Art, H, W, _h, noise
from persp import Cam, blades
import rock3d as R3
from scenes_v2 import cumulus
from world import fbm, poly3, puff, sprite, tree

MON = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "..", "graphics", "pokemon")


class Tilt(Cam):
    """A camera that also looks up (pitch > 0), so tall things lean away overhead."""
    def __init__(self, art, pos, yaw, f, vx, vy, pitch):
        super().__init__(art, pos, yaw, f, vx, vy)
        self.cp, self.sp = math.cos(pitch), math.sin(pitch)

    def ray(self, x, y):
        X, Y = (x + .5 - self.vx) / self.f, -(y + .5 - self.vy) / self.f
        Y, Z = Y * self.cp + self.sp, self.cp - Y * self.sp
        c, s = math.cos(self.yaw), math.sin(self.yaw)
        return X * c + Z * s, Y, Z * c - X * s

    def view(self, p):
        X, Y, Z = super().view(p)
        return X, Y * self.cp - Z * self.sp, Y * self.sp + Z * self.cp


def tri(c, p, paint, bias=0.0):
    """A triangle whose paint gets world coordinates: paint(x, y, z, px)."""
    u, v = [p[1][i] - p[0][i] for i in range(3)], [p[2][i] - p[0][i] for i in range(3)]
    n = (u[1] * v[2] - u[2] * v[1], u[2] * v[0] - u[0] * v[2], u[0] * v[1] - u[1] * v[0])
    num = sum(n[i] * (p[0][i] - c.pos[i]) for i in range(3))
    uu, vv, uv = sum(k * k for k in u), sum(k * k for k in v), sum(u[i] * v[i] for i in range(3))
    den = uu * vv - uv * uv
    if den < 1e-9:
        return
    s = [c.to(q) for q in p]
    for y in range(max(0, int(min(q[1] for q in s)) - 1), min(H, int(max(q[1] for q in s)) + 2)):
        for x in range(max(0, int(min(q[0] for q in s)) - 1), min(W, int(max(q[0] for q in s)) + 2)):
            d = c.ray(x, y)
            k = sum(n[i] * d[i] for i in range(3))
            if abs(k) < 1e-9:
                continue
            t = num / k
            if t < .1 or t + bias >= c.z[y][x]:
                continue
            w = [c.pos[i] + d[i] * t for i in range(3)]
            q = [w[i] - p[0][i] for i in range(3)]
            a, b = sum(q[i] * u[i] for i in range(3)), sum(q[i] * v[i] for i in range(3))
            a, b = (a * vv - b * uv) / den, (b * uu - a * uv) / den
            if a >= -.003 and b >= -.003 and a + b <= 1.003:
                col = paint(*w, t / c.f)
                if col:
                    c.a.set(x, y, col)
                    c.z[y][x] = t + bias


def sheet(c, f, nu, nv, paint, bias=0.0):
    """A curved surface f(u, v) -> point, u and v from 0 to 1."""
    g = [[f(i / nu, j / nv) for i in range(nu + 1)] for j in range(nv + 1)]
    for j in range(nv):
        for i in range(nu):
            a, b, d, e = g[j][i], g[j][i + 1], g[j + 1][i], g[j + 1][i + 1]
            tri(c, (a, b, e), paint, bias); tri(c, (a, e, d), paint, bias)


def roof(c, hw, z0, depth, y0, h, inx, inz, up=1.6):
    """A hipped roof with a hollow curve and lifted corners. hw = half width at the eave, inx/inz = how far it draws in."""
    z1 = z0 + depth
    rise = lambda v: h * (.52 * v + .48 * v * v)
    lift = lambda e, v: up * abs(e) ** 5 * (1 - v) ** 2          # e = -1..1 along the eave

    def tiles(k, shade):
        def p(x, y, z, px):
            s = (x if k == "x" else z) / .78
            q = s % 1
            if px > .34:                                          # too far off to count the tiles
                return "r2" if int(s) % 2 else "r1"
            return (("r0", "r1", "r2", "r3"), ("r0", "r0", "r1", "r2"))[shade][0 if q < .22 else 1 if q < .46 else 3 if q > .80 else 2]
        return p
    front = lambda u, v: ((2 * u - 1) * (hw - inx * v), y0 + rise(v) + lift(2 * u - 1, v), z0 + inz * v)
    sheet(c, front, 20, 7, tiles("x", 0))
    for sg in (-1, 1):
        side = lambda u, v: (sg * (hw - inx * v), y0 + rise(v) + lift(2 * u - 1, v), z0 + inz * v + u * (depth - 2 * inz * v))
        sheet(c, side, 12, 7, tiles("z", sg > 0))
        hip = [front((sg + 1) / 2, v / 14) for v in range(15)]   # the pale rib down each corner, curling up at the tip
        x, y, z = hip[0]
        hip = [(x + sg * .9, y + 1.5, z - .5), (x + sg * .5, y + .6, z - .3)] + [(a, b + .18, d - .05) for a, b, d in hip]
        for a, b in zip(hip, hip[1:]):
            c.tube(a, b, .30, .30, ["w0", "w1", "white"])
    edge = lambda u, v: (front(u, 0)[0], front(u, 0)[1] - .62 * (1 - v), z0 - .02)
    sheet(c, edge, 20, 1, lambda x, y, z, px: "r0" if (x / .78) % 1 < .34 else "y")      # tile ends along the eave
    for sg in (-1, 1):
        sheet(c, lambda u, v: (sg * hw, y0 + lift(2 * u - 1, 0) - .62 * (1 - v), z0 + u * depth), 12, 1, lambda x, y, z, px: "r0" if (z / .78) % 1 < .34 else "y" if sg < 0 else "r2")
    under = lambda u, v: ((2 * u - 1) * (hw - 5.2 * v), y0 - .62 + lift(2 * u - 1, v) + .5 * v, z0 + (5.2 * v))
    sheet(c, under, 20, 4, lambda x, y, z, px: "r1" if (x / 1.25) % 1 < .42 else "r0")      # rafters seen from below
    for sg in (-1, 1):
        sheet(c, lambda u, v: (sg * (hw - 5.2 * v), y0 - .62 + .5 * v + lift(2 * u - 1, v), z0 + 5.2 * v + u * (depth - 10.4 * v)), 12, 4, lambda x, y, z, px: "r1" if (z / 1.25) % 1 < .42 else "r0")


def pokemon_league():
    """At the foot of the summit palace, looking up."""
    a = Art(dict(sky="78b4f0", sk2="b4dcf8", white="fffcf0", r0="6c2434", r1="a83830", r2="d05838", r3="ec8850", w0="c8b09c", w1="ecdcc4",
                 st0="a8a890", st1="d4d4b4", k="4c4c6c", y="f0c45c", t="408860", g1="78c468"))
    a.bands([(0, "sky"), (78, "sk2")])
    cumulus(a, 34, 92, 60, 24, ["sk2", "white", "white"], 5); cumulus(a, 214, 88, 62, 26, ["sk2", "white", "white"], 9); cumulus(a, 22, 40, 34, 9, ["sk2", "white", "white"], 3)
    P = (-2.3, 1.5, 0)
    c = Tilt(a, P, .058, 105, 119, 60, math.radians(19))
    Z = 27.0

    def court(x, z, px):
        if abs(x) < 2.7:                                          # the paved way in
            if abs(x) > 2.35:
                return "k"
            return "w0" if z % 1.2 < px * 1.3 or (x / 1.5 + int(z / 1.2) % 2 * .5) % 1 < px * .8 else "w1"
        for rx, rz in ((-11.5, 13.5), (12, 14)):                   # raked rings round the garden's stones
            d = math.hypot(x - rx, z - rz)
            if d < 3.4:
                return "st0" if d % .62 < .22 else "st1"
        return "st0" if z % .62 < .2 else "st1"
    c.ground(0, court, 60)
    for x, z in ((-11.5, 13.5), (12, 14)):
        R3.render(c, R3.ball(x, .1, z, 1.5, .95, 1.2), ["st0", "st0", "st0", "w0", "st1", "white"], (4, 4, 4), 3, (-.6, .6, -.5), .05, far=20, near=4, small=0, shadows=False)
    for k in range(11):                                           # the summit's trees behind the sand
        for sg in (-1, 1):
            x, z = sg * (25 + 1.6 * (k % 2) + k * .5), 36 - k * 2.1
            tree(c, x, z, 8 + 2.2 * _h(k, sg, 4), ("t", "t", "g1"), ("k", "k", "r0"), k + 20 * sg, 0, "tall")

    # the stone terrace and its steps
    stone = lambda s, t, px: "white" if t > 1.78 else "st0" if t % .9 < .11 or (s / 2.1 + int(t / .9) % 2 * .5) % 1 < .05 else "st1"
    shade = lambda s, t, px: "st1" if t > 1.78 else "k" if t % .9 < .10 else "st0"
    c.box(-19.5, 0, Z - 6.4, 19.5, 2.0, Z + 14, stone, stone, shade)
    for k in range(7):
        y, z = 2.0 * k / 7, Z - 9.2 + k * .4
        c.box(-4.8, 0, z, 4.8, y + 2.0 / 7, Z - 6.3, lambda s, t, px, y=y: "white" if t > y + .16 else "st0" if t > y else None, None, None, lambda s, t, px: "st1")
    for x in (-5.3, 4.8):
        c.box(x, 0, Z - 9.3, x + .5, 1.2, Z - 6.4, lambda s, t, px: "w1", lambda s, t, px: "w1", lambda s, t, px: "st0", lambda s, t, px: "white")

    # ground floor: pale wall, round windows, the red door
    def lower(s, t, px):
        x, y = s - 15.5, t + 2.0
        if abs(x) < 3.3:
            if y > 6.3 or abs(x) > 2.7:
                return "r2" if abs(x) > 2.95 else "r1"
            if abs(x) < .12:
                return "r0"
            if abs(y - 3.9) < .28 and abs(x) < .75:
                return "y"
            return "y" if (abs(x) - .55) % .72 < .20 and y % .95 < .24 else "r2" if abs(x) < 2.45 else "r0"
        if y < 2.5:
            return "st0"
        for wx in (-12.1, -6.9, 6.9, 12.1):
            d = math.hypot(x - wx, y - 4.6)
            if d < 1.45:
                return "white" if d > 1.12 else "w1" if min(abs(x - wx), abs(y - 4.6)) < .13 else "k"
        return "w0" if y > 6.2 else "w1"
    c.quad((-15.5, 2.0, Z), (31, 0, 0), (0, 5.4, 0), lower)
    for sg, q in ((-1, "w1"), (1, "w0")):
        c.quad((sg * 15.5, 2.0, Z), (0, 0, 13), (0, 13.6, 0), lambda s, t, px, q=q: "w0" if t > 9.6 else q)

    # upper floor: lattice doors, gold behind
    def upper(s, t, px):
        x = s - 15.5
        if abs(x) > 13.4:
            return "w0" if t > 4.0 else "w1"
        if t > 5.1:
            return "r0"
        u = (x + 13.4) % 2.68 - 1.34
        if abs(u) > 1.12:
            return "r0" if abs(u) > 1.25 else "r1"
        if t < 2.0:
            return "y" if abs(u) < .22 and abs(t - 1.25) < .2 else "r1" if abs(u) > .85 or t > 1.8 or t < .7 else "r2"
        return "y" if (int((x + 40) / .3) + int(t / .3)) % 2 else "r0"
    c.quad((-15.5, 7.4, Z), (31, 0, 0), (0, 8.4, 0), upper)

    # the balcony
    fret = lambda s, t, px: "r2" if t > 1.55 or t < .10 else "t" if s % 1.5 < .24 or (abs(t - .8) < .13 and s % 3 < 1.5) else "w1"
    c.quad((-16.4, 7.0, Z - 3.5), (32.8, 0, 0), (0, 1.0, 0), lambda s, t, px: "y" if t > .74 else "r2" if t > .3 else "r1")
    c.quad((-16.4, 8.0, Z - 3.5), (32.8, 0, 0), (0, 1.7, 0), fret)
    c.quad((-16.4, 7.0, Z + 12), (0, 0, -15.5), (0, 1.0, 0), lambda s, t, px: "y" if t > .74 else "r2")
    c.quad((-16.4, 8.0, Z + 12), (0, 0, -15.5), (0, 1.7, 0), fret)
    c.quad((-16.4, 7.0, Z - 3.5), (32.8, 0, 0), (0, 0, 3.5), lambda s, t, px: "r1" if s % 1.6 < .5 else "r0")
    red = ["r0", "r1", "r2", "r2", "r3"]
    for x in (-15.6, -12.0, -8.3, -4.5, 4.5, 8.3, 12.0, 15.6):   # columns on white feet
        c.tube((x, 2.2, Z - 3.0), (x, 7.0, Z - 3.0), .52, .52, red); c.tube((x, 2.1, Z - 3.0), (x, 2.35, Z - 3.0), .82, .74, ["st0", "w1", "white"])
        c.tube((x, 8.0, Z - 2.4), (x, 13.6, Z - 2.4), .48, .48, red)

    def plaque(s, t, px):
        u, v = s - 3.1, t - 1.5
        if abs(u) > 2.8 or abs(v) > 1.22:
            return "y"
        d = math.hypot(u, v)
        if d < .98:
            return "k" if d < .20 or (abs(v) < .13 and d > .34) else "white" if d < .34 or v < 0 else "r2"
        w = max(abs(abs(u) - 1.95), abs(v))
        return "y" if abs(u) > 1.2 and (.58 < w < .82 or w < .2) else "r0"
    c.quad((-3.1, 6.7, Z - 3.75), (6.2, 0, 0), (0, 3.0, 0), plaque)

    # two roofs with a dark clerestory between
    roof(c, 20.8, Z - 6.2, 26, 13.9, 6.6, 6.2, 7.0)
    c.quad((-14.2, 20.2, Z + 1.0), (28.4, 0, 0), (0, 2.6, 0), lambda s, t, px: "t" if s % 2.03 < .5 else "r0" if s % .75 < .5 else "k")
    roof(c, 17.6, Z - 2.6, 19, 22.4, 6.8, 5.2, 6.8, 1.5)
    ridge = lambda u, v: ((2 * u - 1) * 13.0, 29.0 + 1.5 * v + 1.9 * abs(2 * u - 1) ** 4, Z + 4.2)
    sheet(c, ridge, 18, 2, lambda x, y, z, px: (lambda q: "white" if q > 1.0 else "r2" if q > .38 and (x / 1.1) % 1 < .42 else "y")(y - 29.0 - 1.9 * abs(x / 13.0) ** 4))
    for sg in (-1, 1):                                            # dragons, facing the pearl
        pts = [(sg * (8.4 + .9 * math.sin(k / 2.1) * (1 - k / 16)), 30.6 + k * .23, Z + 4.1) for k in range(13)]
        for p, q in zip(pts, pts[1:]):
            c.tube(p, q, .34, .30, ["r1", "y", "y"])
        x, y, z = pts[-1]
        c.tube((x, y, z), (x - sg * 1.3, y + .1, z), .42, .28, ["r2", "y", "white"])
    c.sphere((0, 31.0, Z + 3.9), .70, ["k", "sk2", "white"])

    for x in (-19.6, 19.6):                                       # rain chains and their pots
        for k in range(int(13.6 / .5)):
            c.tube((x, .9 + k * .5, Z - 6.8), (x, 1.15 + k * .5, Z - 6.8), .07, .07, ["k", "k", "st0"])
        c.sphere((x, .65, Z - 6.8), .75, ["k", "k", "st0", "white"])

    sp = sprite(os.path.join(MON, "arcanine", "anim_front.png"), os.path.join(MON, "arcanine", "normal.pal"), 64)     # the guardians, cut from stone
    for sg, gx, gz, wd in ((1, -7.0, 12.6, 4.2), (-1, 7.0, 12.6, 4.2)):
        plinth = lambda s, t, px: "white" if t > 1.28 else "k" if t < .10 else "st0" if .3 < t < 1.1 and .35 < s < 2.95 and not (.45 < t < .95 and .5 < s < 2.8) else "w1"
        c.box(gx - 1.65, 0, gz - .9, gx + 1.65, 1.45, gz + .9, plinth, lambda s, t, px: "w1" if t < 1.28 else "white", lambda s, t, px: "st0", lambda s, t, px: "white")

        def statue(s, t, px, sg=sg, wd=wd):
            u, v = s / wd * 64, 62 - t / wd * 64
            if sg < 0:
                u = 64 - u
            e = max(.5, px / wd * 32)
            got = [sp[int(v + q)][int(u + r)] for q in (-e / 2, e / 2) for r in (-e / 2, e / 2) if 0 <= v + q < 64 and 0 <= u + r < 64]
            got = [sum(g) / 3 for g in got if g]
            if len(got) < 2:
                return None
            m = sum(got) / len(got)
            return "k" if m < 88 else "st0" if m < 158 else "st1" if m < 204 else "white"
        c.quad((gx - wd / 2, 1.45, gz - .3), (wd, 0, 0), (0, wd, 0), statue)
    return a


def challengers_trail():
    """The last climb before the League: a track doubling back up the cliffs, past cave mouths, to the red roofs on the skyline."""
    a = Art(dict(sky="8cc4f4", sk2="c4e4f8", white="fffcf0", c0="54465c", r0="8c6c68", r1="ac8880", r2="d0aca0", r3="ecd4c4", s0="d4b880", s1="f0dca4",
                 g0="4c8c64", g1="80c070", g2="bce48c", p="c8503c"))
    rk, gr, tr = ["r0", "r0", "r1", "r1", "r2", "r3"], ("g0", "g1", "g2"), ("r0", "r0", "r1")
    a.bands([(0, "sky"), (30, "sk2")])
    cumulus(a, 52, 52, 56, 20, ["sk2", "white", "white"], 6); cumulus(a, 222, 40, 50, 18, ["sk2", "white", "white"], 11)
    c = Cam(a, (0, 4.7, 0), 0, 118, 120, 46)
    l1 = lambda x: 14.6 + .50 * x + 1.0 * math.sin(x / 1.9 + .6)         # each face runs across the last, as the climb doubles back
    l2 = lambda x: 23.0 - .42 * x + 1.2 * math.sin(x / 2.3 + 2.2)
    l3 = lambda x: 30.0 + .30 * x + 1.2 * math.sin(x / 2.6 + .8)
    t1 = lambda x, z: 3.1 + .3 * math.sin(x / 1.8)
    t2 = lambda x, z: 7.2 + .5 * math.sin(x / 2.6 + 1) + max(0, x - 5) * .16
    t3 = lambda x, z: 12.0 + .9 * math.sin(x / 3.4 + 2.6) - abs(x - 3) * .16 + (z - 26) * .04
    way = lambda z: -1.0 - 3.0 * math.sin((z - 2) / 8.4) - .10 * z

    def ground(x, z, px):
        if abs(x - 4.2) < 2.4 and z > l1(4.2) + .2:               # the cave's floor, out of the sun
            return "c0"
        fork = 9.4 + (x + 2.8) * .88                               # a second track runs off to the cave
        e = min(abs(x - way(z)), abs(z - fork) * .62 if -2.8 < x < 5.4 else 9) + .4 * (noise(z * 1.4, 2, 3) - .5)
        if e < 1.15:
            return "s0" if noise(x * 1.6, z * 1.1, 9) > .66 or e > 1.15 - px * 1.5 else "s1"
        n = fbm(x / 2.2, z / 2.4, 8)
        return "g2" if n > .52 else "g1" if n > .24 else "g0"
    c.ground(0, ground, 40)

    def ledge(x, y, z, lit):                                      # trodden sand at the lip, grass against the wall
        back = l2(x) if y < 6 else l3(x) if y < 10 else 99
        if y < 10 and back - z > .9 + .7 * noise(x, 3, 5):
            return ("s1" if noise(x * 1.4, z, 4) > .3 else "s0") if lit else "s0"
        return ("g2" if noise(x * 1.3, z * .9, 5) > .5 else "g1") if lit else "g0"
    holes = [(4.2, l1(4.2), -.9), (-5.4, l2(-5.4), 2.8)]
    hill = R3.union(R3.wall(l1, t1), R3.wall(l2, t2), R3.wall(l3, t3))
    for x, z, y in holes:
        hill = R3.cut(hill, R3.tunnel(x, z - 3.2, 1.35, 3.4 if y < 0 else 3.0, 0, 9, y))
    inside = lambda x, y, z: "c0" if any(abs(x - hx) < 2.4 and z > hz + .5 and hy - .2 < y < hy + 3.4 for hx, hz, hy in holes) else None
    R3.render(c, hill, rk, (2.7, 2.1, 2.7), 9, (-.55, .62, -.55), .34, ledge, .6, .30, inside, far=54, near=7, rows=(0, H), ambient=.13)
    for x, zf, y0, rise in ((-2.6, l1, 0, 3.2), (4.4, l2, 3.0, 4.2)):      # steps cut up each face
        n = 9 if rise < 4 else 12
        for k in range(n):
            h0, h1 = rise * k / n, rise * (k + 1) / n
            c.box(x - 1.05, y0, zf(x) - 2.2 + k * 2.6 / n, x + 1.05, y0 + h1, zf(x) + 2.0,
                  lambda s, t, px, h0=h0, h1=h1: "r3" if t > h1 - .16 else "r1" if t > h0 else None, lambda s, t, px: "r2", lambda s, t, px: "r0", lambda s, t, px: "r3", )

    # the League on the skyline, above it all
    X, Y, D = -4.0, t3(-4.0, 34) + .1, 36.0
    c.quad((X - 2.3, Y - 1, D), (4.6, 0, 0), (0, 2.7, 0), lambda s, t, px: "c0" if (s % 1.15) < .34 and t < 2.3 else "p" if s % 1.15 > .9 else "white")
    for hw, top, y, h in ((3.7, 2.2, 1.5, 1.35), (2.9, 1.5, 3.1, 1.3)):
        sheet(c, lambda u, v: ((2 * u - 1) * (hw - (hw - top) * v) + X, Y + y + h * (.5 * v + .5 * v * v) + .55 * abs(2 * u - 1) ** 5 * (1 - v), D - .6 + v), 14, 4, lambda x, y, z, px: "p" if (x / .5) % 1 < .62 else "r0")
        sheet(c, lambda u, v: ((2 * u - 1) * hw + X, Y + y + .55 * abs(2 * u - 1) ** 5 - .22 * (1 - v), D - .7), 14, 1, lambda *_: "c0")
    sheet(c, lambda u, v: ((2 * u - 1) * 1.8 + X, Y + 4.35 + .34 * v + .5 * abs(2 * u - 1) ** 3, D + .3), 10, 1, lambda *_: "s1")
    for k, (x, z, h) in enumerate(((-10.4, 34, 3.2), (-8.8, 35, 3.5), (.8, 35, 3.4), (2.6, 35, 3.0), (6.4, 36, 3.4), (9.6, 37, 3.2))):
        tree(c, x, z, h, gr, tr, k + 4, t3(x, z) - .2, "tall")
    for k, (x, z, h, y) in enumerate(((-10.4, 18, 3.0, 3.0), (8.8, 12.4, 3.6, 0), (10.6, 11, 3.8, 0), (7.4, 14.6, 3.2, 0), (-8.6, 21, 2.8, 3.0), (-1.0, 21, 2.6, 3.0))):
        tree(c, x, z, h, gr, tr, k + 2, y, "tall")
    R3.render(c, R3.union(*[R3.ball(x, .12, z, r, r * .8, r * .9) for x, z, r in ((2.6, 9.4, .62), (3.5, 9.9, .4), (6.9, 10.4, .7))]), rk, (3.2, 2.6, 3.2), 3, (-.6, .6, -.5), .1, far=14, near=5, small=0, shadows=False)
    blades(a, -6, 44, 114, 16, lambda x: .35 - x / 110, ("g0", "g1", "g2"), 4, 30); blades(a, 196, 246, 114, 17, -.2, ("g0", "g1", "g2"), 6, 28)
    return a


def allotments():
    """Your patch in Pinestamp: rows of cabbages and carrots, the pond, the cottage and the pines."""
    a = Art(dict(sky="90c8f8", sk2="cce8fc", white="fffcf0", g0="3c8058", g1="6cb868", g2="a8e088", e0="80585c", e1="a87c74", e2="c8a090", b0="985c44", b1="cc8c58", s1="f0d898",
                 w="78b4f0", o="f08c48", k="54505c"))
    gr, tr, wood = ("g0", "g1", "g2"), ("e0", "e0", "b0"), ["e0", "b0", "b1"]
    hz = 34
    a.bands([(0, "sky"), (16, "sk2")])
    cumulus(a, 60, 26, 48, 14, ["sk2", "white", "white"], 5); cumulus(a, 196, 18, 36, 10, ["sk2", "white", "white"], 8)
    c = Cam(a, (.4, 3.1, 0), .05, 150, 120, hz)
    X0, X1, Z0, Z1 = -4.6, 4.8, 4.6, 14.6                          # the fenced plot
    BED, N = 1.56, 6

    def ground(x, z, px):
        if X0 < x < X1 and Z0 - 2 < z < Z1:
            q = ((x - X0) % BED) / BED
            if q > .70:                                           # the trodden row between beds
                return "e2" if noise(x * 2.2, z * 1.4, 4) > .36 else "e1"
            if q < .07 or q > .64:
                return "e0"
            return "e0" if noise(x * 3.4, z * 3.0, 7) > .74 else "e1" if q > .30 else "e2" if q < .18 else "e1"
        if 17.2 < z + .25 * noise(x * 1.2, 1, 3) < 19.4 or (abs(x - 5.6) < .95 and 19 < z < 24):
            return "s1" if noise(x * 1.5, z, 6) > .24 else "b1"
        d = math.hypot((x + 5.4) / 3.6, (z - 23.4) / 2.5)
        if d < 1 + .06 * math.sin(math.atan2(z - 23.4, x + 5.4) * 7):
            if d > .93 or z > 25.4:
                return "e0"
            return "white" if noise(x * .9, z * 4, 5) > .76 else "w"
        n = fbm(x / 2.0, z / 2.2, 8)
        return "g2" if n > .50 else "g1" if n > .22 else "g0"
    c.ground(0, ground, 70)

    for k in range(56):                                           # pines shut the place in
        x = -22 + k * 1.02 + .8 * _h(k, 1, 3)
        tree(c, x, 34 + 5 * _h(k, 2, 3) + (k % 2) * 2, 6.2 + 1.8 * _h(k, 3, 3), gr, tr, k, 0, "tall")
    for k, (x, z, h) in enumerate(((-13.6, 27, 5.6), (-12, 23.5, 5.4), (-11.4, 20.4, 5.0), (14.2, 27, 5.8), (13.2, 23, 5.4), (12.6, 19.6, 5.2), (-10.8, 16.6, 4.8))):
        tree(c, x, z, h, gr, tr, k + 60, 0, "tall")

    # the cottage: logs, a green tiled roof, a gabled porch
    log = lambda s, t, px: "b0" if t % .52 < .13 or s < .16 else "b1"
    dim = lambda s, t, px: "e0" if t % .52 < .13 else "b0"
    x0, x1, z0, z1 = 2.2, 8.6, 24.0, 28.0

    def front(s, t, px):
        if 3.0 < s < 4.2 and t < 2.15:                            # the door
            return "e0" if s < 3.14 or s > 4.06 or t > 2.0 else "w" if 1.0 < t < 1.75 else "b0"
        if 4.8 < s < 5.8 and 1.0 < t < 1.9:
            return "white" if s < 4.92 or s > 5.68 or t < 1.1 or t > 1.8 or abs(s - 5.3) < .06 else "w"
        return log(s, t, px)
    c.quad((x0, 0, z0), (x1 - x0, 0, 0), (0, 2.7, 0), front)
    c.quad((x0, 0, z1), (0, 0, z0 - z1), (0, 2.7, 0), dim)
    tiles = lambda s, t, px: "k" if s % .62 < .12 or t % .66 < .14 else "g0"
    poly3(c, [(x0 - .4, 2.5, z0 - .6), (x1 + .4, 2.5, z0 - .6), (x1 + .4, 5.1, 26.2), (x0 - .4, 5.1, 26.2)], tiles)
    c.tube((x0 - .5, 5.15, 26.1), (x1 + .5, 5.15, 26.1), .17, .17, wood); c.tube((x0 - .4, 2.45, z0 - .65), (x1 + .4, 2.45, z0 - .65), .09, .09, wood)
    px0, px1, pz = 2.0, 4.9, 22.3                                 # the porch wing
    poly3(c, [(px0, 0, pz), (px1, 0, pz), (px1, 2.2, pz), ((px0 + px1) / 2, 3.9, pz), (px0, 2.2, pz)],
          lambda s, t, px: ("white" if s < 1.02 or s > 1.88 or t < 1.0 or t > 1.75 or abs(s - 1.45) < .06 else "w") if .92 < s < 1.98 and .9 < t < 1.85 else log(s, t, px))
    c.quad((px1, 0, pz), (0, 0, 2), (0, 2.2, 0), dim); c.quad((px0, 0, z0 + .4), (0, 0, pz - z0 - .4), (0, 2.2, 0), dim)
    m = (px0 + px1) / 2
    for sg in (-1, 1):
        e = m + sg * 1.85
        poly3(c, [(e, 1.85, pz - .35), (e, 1.85, 25.6), (m, 4.05, 25.6), (m, 4.05, pz - .35)], tiles, -.05)
        c.tube((e, 1.85, pz - .4), (m, 4.05, pz - .4), .11, .11, wood)
    c.box(7.2, 4.0, 25.4, 8.0, 6.0, 26.2, lambda s, t, px: "e1" if t % .5 > .12 else "e0", lambda s, t, px: "e2", lambda s, t, px: "e0", lambda s, t, px: "k")
    for k in range(5):
        puff(c, (7.7 + .35 * k, 6.5 + .62 * k, 25.8), .26 + .10 * k, ("sk2", "white", "white"), k)

    def rail(p, q, n, sd):
        pts = [(p[0] + (q[0] - p[0]) * k / n, p[1] + (q[1] - p[1]) * k / n) for k in range(n + 1)]
        for k, (x, z) in enumerate(pts):
            c.tube((x, 0, z), (x, 1.12, z), .085, .08, wood)
            if k < n:
                for h in (.50, .88):
                    c.tube((x, h, z), (pts[k + 1][0], h, pts[k + 1][1]), .05, .05, wood)
    rail((X0 - .5, Z1 + .5), (2.2, Z1 + .5), 5, 1); rail((4.0, Z1 + .5), (X1 + .5, Z1 + .5), 1, 2)
    rail((X0 - .5, Z1 + .5), (X0 - .5, 5.6), 6, 3); rail((X1 + .5, Z1 + .5), (X1 + .5, 5.6), 6, 4)

    # what is growing, bed by bed
    for b in range(N):
        x = X0 + (b + .36) * BED
        n = 0
        z = Z1 - .5
        while z > 3.6:
            kind = ("cab", "car", "sprout", "cab", "car", "cab")[b]
            j = _h(b, n, 3)
            if kind == "cab":
                r = .40 + .06 * j
                puff(c, (x, r * .5, z), r, ("g0", "g0", "g1"), n + b, 1.3)
                c.sphere((x, r * .72, z - .16), r * .62, ["g0", "g1", "g2", "g2", "white"])
                c.path([(x - r * .2, r * 1.25, z - .5), (x + r * .06, r * .5, z - .62)], "g1")
                z -= 1.02
            elif kind == "car":
                for q in (-.20, .20):
                    c.sphere((x + q, .07, z), .12, ["b0", "o", "o"])
                    for w in range(5):
                        an = (w - 2) * .36 + (_h(n, w, b) - .5) * .2
                        c.path([(x + q, .12, z), (x + q + .20 * math.sin(an), .34, z), (x + q + .40 * math.sin(an), .54 + .08 * j, z)], ("g0", "g1", "g2", "g1", "g0")[w], 1)
                z -= .62
            else:
                for q in (-.2, .2):
                    c.path([(x + q, 0, z), (x + q - .14, .22, z)], "g2"); c.path([(x + q, 0, z), (x + q + .14, .22, z)], "g1")
                z -= .55
            n += 1

    # the scarecrow, straw hat and all
    sx, sz = X0 + 2.86 * BED, 10.4
    c.tube((sx, 0, sz), (sx, 2.0, sz), .07, .07, wood); c.tube((sx - 1.05, 1.52, sz), (sx + 1.05, 1.52, sz), .06, .06, wood)
    for k in range(8):                                            # the coat, with loose cuffs
        c.tube((sx - .80 + k * .2, 1.50, sz - .05), (sx - .72 + k * .18, 1.50, sz - .05), .17, .17, ["b0", "o", "o"])
    c.tube((sx, 1.50, sz - .06), (sx, .86, sz - .06), .27, .36, ["b0", "o", "o", "s1"])
    for sg in (-1, 1):
        c.path([(sx + sg * .86, 1.5, sz - .2), (sx + sg * 1.14, 1.36, sz - .2)], "s1"); c.path([(sx + sg * .86, 1.48, sz - .2), (sx + sg * 1.12, 1.56, sz - .2)], "s1")
    c.sphere((sx, 1.96, sz - .1), .26, ["b1", "s1", "s1", "white"])
    c.tube((sx - .50, 2.14, sz - .12), (sx + .50, 2.14, sz - .12), .06, .06, ["b0", "b1", "s1"]); c.tube((sx, 2.2, sz - .12), (sx, 2.42, sz - .12), .25, .16, ["b0", "b1", "s1"])
    blades(a, -6, 20, 114, 16, .25, gr, 4, 18); blades(a, 222, 246, 114, 15, -.2, gr, 6, 16)
    return a
