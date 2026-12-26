"""Previews for the Sevii arc: the Bronze and Tin Shrines, Soval Trench, Magma Pass and Nine Island.

The shrines are small: the waterfall spirit house and the volcano shrine in bronze and tin, never a temple.
No Lugia, Ho-Oh, Kyogre, Groudon or Maxie in any of these. They're surprises.
"""
import math

from kit import Art, H, W, _h, noise
from persp import Cam, blades
import rock3d as R3
from scenes_home import Tilt, sheet, tri
from scenes_tiksi import mesa
from scenes_v2 import cumulus
from world import drum, fbm, gable, poly3, puff, tree, water


BAYER = ((0, 8, 2, 10), (12, 4, 14, 6), (3, 11, 1, 9), (15, 7, 13, 5))


def low(a, pos, yaw, f, vx, up):
    """A long lens held near the ground and tipped up by so many degrees. Gives the camera and the skyline's row."""
    t = math.radians(up)
    c = Tilt(a, pos, yaw, f, vx, 56, t)
    return c, int(56 + f * math.tan(t))


def mist(c, p, rx, ry, tones):
    """One soft ball of cloud at a world point, hidden by whatever is nearer. tones = shade, body, light."""
    x0, y0, z = c.to(p)
    rx, ry = rx * c.f / z, ry * c.f / z
    for y in range(int(y0 - ry), int(y0 + ry) + 1):
        for x in range(int(x0 - rx), int(x0 + rx) + 1):
            u, v = (x + .5 - x0) / rx, (y + .5 - y0) / ry
            d = math.hypot(u, v)
            if d > 1 or (d > .84 and (x + y) % 2):
                continue
            q = -(u * .4 + v) + ((x + y) % 2) * .16
            c.put(x, y, z - 1.2 * math.sqrt(1 - d * d), tones[2] if q > .05 else tones[1] if q > -.55 else tones[0])


def climb(c, x, half, zf, n, tread, riser, side):
    """Steps up to the shelf (y = 0) from where we stand below it."""
    for k in range(n):
        y1, z = -.27 * k, zf + .1 - .36 * k
        c.box(x - half, y1 - .27, z - .36, x + half, y1, z, lambda s, t, px: riser if t < .15 else tread, lambda *_: side, lambda *_: side, lambda *_: tread)


class Spot:
    """Local coordinates for a small building: x across its front, z away from us, turned a little."""
    def __init__(self, c, x, z, turn=0.0, y=0.0):
        self.c, self.x, self.y, self.z, self.cs, self.sn = c, x, y, z, math.cos(turn), math.sin(turn)

    def p(self, x, y, z):
        return self.x + x * self.cs - z * self.sn, self.y + y, self.z + x * self.sn + z * self.cs

    def back(self, x, y, z):
        x, z = x - self.x, z - self.z
        return x * self.cs + z * self.sn, y - self.y, z * self.cs - x * self.sn

    def poly(self, pts, paint, bias=0.0):
        poly3(self.c, [self.p(*q) for q in pts], paint, bias)

    def box(self, x0, y0, z0, x1, y1, z1, front, left, right, top):
        self.poly([(x0, y0, z0), (x1, y0, z0), (x1, y1, z0), (x0, y1, z0)], front)
        self.poly([(x0, y0, z1), (x0, y0, z0), (x0, y1, z0), (x0, y1, z1)], left)
        self.poly([(x1, y0, z0), (x1, y0, z1), (x1, y1, z1), (x1, y1, z0)], right)
        self.poly([(x0, y1, z0), (x1, y1, z0), (x1, y1, z1), (x0, y1, z1)], top)

    def sheet(self, f, nu, nv, paint, bias=0.0):
        sheet(self.c, lambda u, v: self.p(*f(u, v)), nu, nv, lambda x, y, z, px: paint(*self.back(x, y, z), px), bias)

    def tube(self, a, b, r0, r1, ramp):
        self.c.tube(self.p(*a), self.p(*b), r0, r1, ramp)


def plume(a, x0, y0, rise, r0, spread, tones, seed=1):
    """A leaning column of steam, billowing wider as it climbs. tones = shaded side, body, lit side."""
    blobs = []
    n = int(rise / 4)
    for k in range(n):
        t = k / n
        r = r0 + rise * spread * t * (.75 + .5 * _h(k, 1, seed))
        blobs.append((x0 + rise * .42 * t ** 1.4 + (_h(k, 2, seed) - .5) * r * 1.3, y0 - rise * t, r))
    for bx, by, r in blobs[::-1]:
        for y in range(max(0, int(by - r)), min(H, int(by + r) + 1)):
            for x in range(max(0, int(bx - r)), min(W, int(bx + r) + 1)):
                u, v = (x + .5 - bx) / r, (y + .5 - by) / r
                d = math.hypot(u, v)
                if d > 1 or (d > .88 and (x + y) % 2):
                    continue
                q = -(u * .45 + v) + ((x + y) % 2) * .12
                a.set(x, y, tones[2] if q > .52 else tones[1] if q > -.12 else tones[0])


def wisp(a, x0, y0, rise, w, tones, seed=1):
    """Thin steam: it sways, spreads and breaks up as it climbs. tones = body, light."""
    for k in range(int(rise)):
        t, y = k / rise, int(y0 - k)
        mid = x0 + rise * .10 * math.sin(t * 5.2 + seed) * (.3 + t) + rise * .12 * t
        half = w * (.45 + 1.5 * t) * (.8 + .5 * noise(k / 5, seed, 3))
        for x in range(int(mid - half) - 1, int(mid + half) + 2):
            u = (x + .5 - mid) / half
            if not (0 <= x < W and 0 <= y < H) or abs(u) > 1:
                continue
            v = (1 - u * u) * (1.25 - 1.0 * t) + .7 * (noise(x / 3.2, y / 5, seed + 8) - .5)
            if v > .12 + (BAYER[y % 4][x % 4] + .5) / 16 * .62:
                a.set(x, y, tones[1] if u < .1 and v > .55 else tones[0])


# ------------------------------------------------------------------ the shrines
def bronze_shrine():
    """Whirl Sea: the spirit house in a green hollow in the middle of its island, with rock walls all round and a square spring."""
    a = Art(dict(s1="98b8dc", haze="d8e4ec", white="f8f8f0", w0="5880b8", st0="a8a8a0", st1="dcdcc4", k="484c70", b1="b4784c", b2="e0a868",
                 r0="806468", r1="a88888", r2="ccb0a8", g0="487c68", g1="74ac80", g2="a8d098"))
    rk, gr, tr = ["r0", "r0", "r1", "r1", "r2", "st1"], ("g0", "g1", "g2"), ("r0", "r0", "r1")
    c, hz = low(a, (-.75, .80, -5.6), .035, 318, 120, 5.6)         # from the grass at its foot, on a long lens
    a.bands([(0, "s1"), (40, "haze")])
    cumulus(a, 150, 34, 54, 15, ["haze", "white", "white"], 6)
    LIT = (.55, .62, -.55)
    spring = lambda x, z: 2.15 < x < 4.6 and 4.1 < z < 7.4

    def grass(x, z, px):
        if spring(x, z):
            return "w0" if z > 7.4 - .6 else "s1" if noise(x * 1.5, z * 1.2, 5) < .72 else "haze"
        if 1.99 < x < 4.76 and 3.8 < z < 7.7:
            return "r2" if noise(x * 5, z * 4, 3) > .4 else "r1"
        n = fbm(x / 1.3, z / 1.9, 6)
        return "g2" if n > .50 else "g1" if n > .27 else "g0"
    c.ground(0, grass, 40)
    ring = lambda x: 13.0 + .6 * math.sin(x / 1.3 + .6) - max(0, abs(x) - 3.2) * 1.25      # the wall bends round towards us on both sides
    step = lambda x: ring(x) + 2.6 + .5 * math.sin(x + 2)
    top = lambda x, y, z, lit: ("g2" if noise(x * 1.3, z, 5) > .6 else "st1") if lit else "r1"
    body = R3.union(R3.wall(ring, lambda x, z: 2.1 + .35 * math.sin(x * 1.1) + .35 * noise(x, 2, 4) + max(0, abs(x) - 3.5) * .12), R3.wall(step, lambda x, z: 4.0 + .5 * math.sin(x * .8 + 1) + .6 * noise(x / 1.3, 3, 7) + max(0, abs(x) - 2.5) * .22))
    R3.render(c, body, rk, (2.2, 1.7, 2.2), 9, LIT, .28, top, .62, .30, far=40, near=8, ambient=.10)

    # the spirit house: cream frame, dark windows with the sky in them, a bronze gable and crossed horns
    s = Spot(c, .15, 8.2, -.30)
    cream, shade = lambda *_: "st1", lambda *_: "st0"
    s.box(-1.12, .0, -.75, 1.12, .16, 1.3, lambda u, t, px: "k" if .5 < u < 1.74 else "st0", shade, shade, cream)
    s.box(-1.2, .16, -.85, 1.2, .38, 1.35, lambda u, t, px: "st0" if t < .08 else "white", shade, shade, cream)

    def front(u, t, px):
        x = u - .86
        if abs(x) > .74 or abs(x) < .07 or t < .07 or .52 < t < .61:
            return "st1"
        if t > 1.08:
            return "b1"
        return "s1" if t > .61 and -.1 < (abs(x) - .40) < .14 and t < .86 else "k"
    s.poly([(-.86, .38, -.55), (.86, .38, -.55), (.86, 1.42, -.55), (0, 2.28, -.55), (-.86, 1.42, -.55)], front)
    for sg in (-1, 1):
        s.poly([(sg * .86, .38, -.55), (sg * .86, .38, 1.1), (sg * .86, 1.42, 1.1), (sg * .86, 1.42, -.55)], lambda u, t, px: "st1" if u % .8 < .10 or t < .08 else "st0" if u % .8 < .2 else "k")
        rib = (lambda u, t, px: "b1" if u % .34 < .11 else "b2") if sg > 0 else (lambda u, t, px: "r0" if u % .34 < .11 else "b1")
        s.poly([(sg * 1.30, 1.04, -.95), (sg * 1.30, 1.04, 1.45), (0, 2.50, 1.45), (0, 2.50, -.95)], rib, -.02)
        s.tube((sg * 1.36, .98, -.98), (0, 2.50, -.98), .075, .075, ["st0", "st1", "white"])
        s.tube((sg * .12, 2.36, -1.0), (sg * -.34, 2.98, -1.0), .06, .05, ["st0", "st1", "white"])
    s.tube((0, 2.54, -.9), (0, 2.54, 1.4), .07, .07, ["st0", "st1"])

    for x, z in ((-2.25, 8.6), (2.35, 7.8)):                      # stone lanterns with bronze caps
        stone = lambda k, j, u, t, px: "white" if k > .45 else "st1" if k > -.35 else "st0"
        drum(c, x, z, [(0, .48), (.22, .50), (.34, .26), (.40, .15), (.80, .15), (.90, .42), (1.04, .42), (1.04, .28)], stone, 8)
        drum(c, x, z, [(1.04, .27), (1.46, .27)], lambda k, j, u, t, px: ("s1" if .08 < t < .34 and .05 < u < .16 else "k") if abs(k) < .95 else "st0", 8)
        drum(c, x, z, [(1.44, .56), (1.56, .40), (1.80, .18), (1.98, .05)], lambda k, j, u, t, px: "b2" if k > .1 else "b1" if k > -.6 else "r0", 8)
        c.sphere((x, 2.04, z), .09, ["st0", "st1", "white"])
    for k, (x, z, h) in enumerate(((-4.2, 11.6, 3.3), (-5.0, 9.0, 3.7), (4.3, 11.8, 3.1), (5.6, 10.2, 3.5), (-4.9, 6.9, 3.6))):
        tree(c, x, z, h, gr, tr, k + 3)
    for x, z in ((-1.75, 6.9), (1.45, 7.0), (-2.6, 5.6)):           # the island's red flowers, gone bronze in this light
        for k in range(5):
            c.sphere((x + .22 * math.cos(k * 2.2), .16 + .05 * (k % 2), z + .2 * math.sin(k * 2.2)), .07, ["b2", "white"])
            c.sphere((x + .30 * math.cos(k * 2.2 + 1), .08, z + .2 * math.sin(k * 2.2 + 1)), .09, ["g0", "g1"])
    blades(a, -6, 66, 115, 12, lambda x: .3 - x / 170, gr, 4, 36)      # grass close to the lens
    return a


def tin_shrine():
    """A crater near the top of Mt. Ember at evening: the volcano shrine in tin between two roped fangs of stone, steam coming through the floor."""
    a = Art(dict(s1="e8a490", s2="f8cca4", haze="fce8cc", r0="5c2c30", r1="8c4238", r2="bc6c58", r3="dc9c80", r4="f4ccac", t0="707890", t1="a4acc0", t2="e0e4ec", y0="a87848", y1="e8bc64",
                 k="504860", p="cc5448"))
    rk, LIT = ["r0", "r0", "r1", "r1", "r2", "r3"], (-.66, .50, -.5)
    c, hz = low(a, (-.8, .80, -5.8), .035, 322, 121, 5.8)          # from the ash at its foot, on a long lens
    a.bands([(0, "s1"), (26, "s2")])

    def ash(x, z, px):
        n = fbm(x / 1.5, z / 2.2, 6)
        return "r4" if n > .60 else "r3" if n > .26 else "r2"
    c.ground(0, ash, 40)
    walls = []
    for k in range(4):                                            # the walls go up in four steps, as on the map
        zf = lambda x, k=k: 12.2 + 1.25 * k + .35 * math.sin(x * 1.2 + k * 2) - max(0, abs(x) - 3.0) * 1.15
        walls.append(R3.wall(zf, lambda x, z, k=k: 1.1 + 1.38 * k + .16 * math.sin(x * 1.7 + k) + .18 * noise(x * 1.4, k, 4)))
    R3.render(c, R3.union(*walls), rk, (1.5, 1.3, 1.5), 12, LIT, .20, lambda x, y, z, lit: "r4" if lit else "r3", .62, .16, far=40, near=5, ambient=.06)
    for x, z, rise in ((-2.2, 11.2, 66), (2.5, 11.6, 50), (-4.3, 11.4, 30), (4.0, 11.4, 34)):       # steam through the floor, climbing out of the crater
        sx, sy, _ = c.to((x, 0, z)); wisp(a, sx, sy, rise * 1.25, 4.5, ("haze", "t2"), int(x * 10) + 50)
    for k, (x, z, h) in enumerate(((-4.9, 10.8, 2.5), (5.0, 10.6, 2.6), (-5.0, 7.6, 2.5), (4.9, 7.2, 2.4))):      # trees under a coat of ash
        c.tube((x, 0, z), (x, h * .4, z), .07, .05, ["r0", "r0", "r1"])
        for q in range(5):
            from_top = q / 4
            puff(c, (x, h * (.30 + .60 * from_top), z - .04 * q), h * (.25 - .16 * from_top), ("r1", "r3", "r4"), k * 7 + q, 1.25)
    # the shrine: gold floor, tin posts, a light inside, and a curved tin roof edged with gold
    s = Spot(c, .0, 8.0, -.26)
    s.box(-1.45, 0, -1.0, 1.45, .20, 1.4, lambda u, t, px: "k" if t < .07 else "y0", lambda *_: "y0", lambda *_: "k", lambda *_: "y1")
    s.box(-1.3, .20, -.85, 1.3, .48, 1.3, lambda u, t, px: "y1" if t > .20 else "r0" if t > .14 else "y0", lambda *_: "y1", lambda *_: "y0", lambda *_: "y0")
    s.poly([(-1.05, .48, .55), (1.05, .48, .55), (1.05, 1.5, .55), (-1.05, 1.5, .55)], lambda u, t, px: "haze" if abs(u - 1.05) < .22 and .14 < t < .58 else "y1" if math.hypot(u - 1.05, t - .36) < .52 else "k")
    s.box(-.34, .48, .0, .34, .70, .4, lambda u, t, px: "t1" if t > .14 else "t0", lambda *_: "t1", lambda *_: "t0", lambda *_: "t2")
    s.poly([(1.05, .48, -.6), (1.05, .48, 1.1), (1.05, 1.5, 1.1), (1.05, 1.5, -.6)], lambda u, t, px: "y0" if t < .5 else "k")
    s.poly([(-1.05, .48, 1.1), (-1.05, .48, -.6), (-1.05, 1.5, -.6), (-1.05, 1.5, 1.1)], lambda u, t, px: "y1" if t < .5 else "k")
    for x, z in ((-1.05, -.65), (1.05, -.65), (-.62, -.65), (.62, -.65)):
        s.tube((x, .46, z), (x, 1.52, z), .075, .075, ["t0", "t1", "t2"])
    hw, dp, ix, iz, y0, hh = 1.62, 2.7, .62, 1.0, 1.36, 1.12
    rise, lift = (lambda v: hh * (.50 * v + .5 * v * v)), (lambda e, v: .26 * abs(e) ** 4 * (1 - v) ** 2)
    f = lambda u, v: ((2 * u - 1) * (hw - ix * v), y0 + rise(v) + lift(2 * u - 1, v), -1.25 + iz * v)
    s.sheet(f, 12, 6, lambda x, y, z, px: "t0" if (x / .30) % 1 < .34 else "t2" if (x / .30) % 1 > .72 else "t1")
    for sg in (-1, 1):
        s.sheet(lambda u, v: (sg * (hw - ix * v), y0 + rise(v) + lift(2 * u - 1, v), -1.25 + iz * v + u * (dp - 2 * iz * v)), 8, 6, lambda x, y, z, px: ("k" if (z / .30) % 1 < .36 else "t0") if sg > 0 else ("t0" if (z / .30) % 1 < .3 else "t2"))
        hip = [f((sg + 1) / 2, v / 8) for v in range(9)]
        for q0, q1 in zip([(hip[0][0] + sg * .12, hip[0][1] + .14, hip[0][2] - .06)] + hip, hip):
            s.tube((q0[0], q0[1] + .04, q0[2] - .02), (q1[0], q1[1] + .04, q1[2] - .02), .065, .065, ["y0", "y1", "y1"])
    s.sheet(lambda u, v: ((2 * u - 1) * (hw - .02), y0 - .10 + .26 * abs(2 * u - 1) ** 4 * abs(2 * v - 1) ** 4, -1.24 + v * (dp - .02)), 10, 8, lambda x, y, z, px: "y0" if (x / .30) % 1 < .30 else "r0", -.03)      # rafters underneath
    s.sheet(lambda u, v: (f(u, 0)[0], f(u, 0)[1] - .13 * (1 - v), -1.27), 12, 1, lambda x, y, z, px: "k" if (x / .30) % 1 < .34 else "t0")
    s.sheet(lambda u, v: ((2 * u - 1) * (hw - ix + .08), y0 + hh - .06 + .24 * v + .10 * abs(2 * u - 1) ** 3, -.30), 8, 1, lambda x, y, z, px: "y1" if y > y0 + hh + .02 else "y0")

    for x, z, h in ((-2.75, 8.7, 2.5), (2.85, 7.5, 2.4)):          # the fangs, with their ropes and paper streamers
        drum(c, x, z, [(0, .62), (.25, .60), (h * .5, .40), (h * .8, .18), (h, .02)], lambda k, j, u, t, px: "t2" if k < -.55 else "t1" if k < .15 else "t0" if k < .75 else "k", 7, .2)
        for q in range(26):
            an = math.pi + math.pi * q / 25
            c.sphere((x + .47 * math.cos(an), h * .44 + .05 * math.sin(q * 2), z + .47 * math.sin(an)), .085, ["p", "p", "s2"])
        for q in (-.26, .02, .28):
            c.quad((x + q - .08, h * .44 - .40, z - .52), (.17, 0, 0), (0, .34, 0), lambda u, t, px: "haze")
            c.quad((x + q - .02, h * .44 - .58, z - .53), (.15, 0, 0), (0, .20, 0), lambda u, t, px: "t2")
    f2 = R3.union(*[R3.ball(x, .12, z, r, r * .8, r * .9) for x, z, r in ((-3.9, 6.4, .34), (3.7, 6.6, .32), (-1.7, 5.4, .13), (1.75, 5.6, .15))])
    R3.render(c, f2, rk, (3, 2.6, 3), 3, (-.66, .46, -.5), .08, far=16, near=4, small=0, shadows=False)
    for x, z, rise in ((-4.2, 5.6, 22), (3.9, 5.4, 18)):           # and in front of it
        sx, sy, _ = c.to((x, 0, z)); wisp(a, sx, sy, rise * 1.7, 4.5, ("haze", "t2"), int(x * 10) + 60)
    return a


# ------------------------------------------------------------------ the caves
def soval_trench():
    """Under the sea between Six and Seven Island: a chasm between purple walls, lit from far above. build.py darkens it (DARK)."""
    a = Art(dict(k0="242050", k1="383074", p0="4c3c90", p1="6450b0", p2="8470cc", p3="a894e4", p4="d0c0f8", b0="5064bc", b1="7890dc", b2="a4bcf4", l1="d4e4ff", white="ecf4ff", g0="4c7898"))
    c = Cam(a, (-.2, 6.6, 0), -.04, 128, 122, 40)
    mid = lambda z: .9 * math.sin(z / 5.2 + .5) - .07 * z         # the line of the chasm
    END = 31.0

    def shape(x, y, z):
        d = x - mid(z) - .5 * math.sin(y * .7 + z * .4)
        w = 2.7 + .35 * math.sin(z / 2.1) + .7 * (noise(z / 1.5, 1 + (d > 0), 5) - .5) + max(0, 14 - z) * .10
        for lv, out in ((-3.4, .5), (0, 3.0), (4.4, 2.6), (8.4, 2.6)):      # the walls climb in shelves
            if y > lv + .5 * math.sin(z / 2.6 + lv):
                w += out + .6 * (noise(z / 2.0, lv + 9 + (d > 0), 3) - .5)
        walls = (w + max(0, y) * .10 - abs(d)) * .62
        end = (END - z + .8 * math.sin(x * .8)) * .8
        return min(walls, max(end, (y - 11.5 - .8 * math.sin(x / 2)) * .7))
    mouth = R3.tunnel(mid(END) + .1, END - 3.0, 1.9, 4.4, 0, 9, 2.3)
    ledge = lambda x, y, z: max((y - .4) * .8, (END - 4.6 - z) * .7)      # a sill to swim onto
    body = R3.cut(R3.union(shape, ledge), mouth)
    inside = lambda x, y, z: "k0" if z > END + .5 and 1.8 < y < 7.2 and abs(x - mid(END) - .1) < 1.9 else None
    R3.render(c, body, ["p0", "p0", "p1", "p2", "p3", "p4"], (2.5, 1.9, 2.5), 6, (.35, .86, -.40), .30,
              lambda x, y, z, lit: ("p4" if noise(x * 1.1, z * .9, 4) > .42 else "p3") if y > -1 else None, .66, .30, inside, far=46, near=1.2, floor=-16, shadows=False, ambient=.06)
    dim = {"p4": "p3", "p3": "p2", "p2": "p1", "p1": "p0", "p0": "k1", "k1": "k0"}
    for y in range(H):
        for x in range(W):
            z, d = c.z[y][x], c.ray(x, y)
            if z > 1e8 or a.get(x, y) is None:                                           # open water: bright where the surface is, deepening down
                v = math.hypot((x - 104) / 92, (y + 10) / 62) + .10 * (noise(x / 16, y / 9, 4) - .5)
                q = v * 4.2 + ((x + y) % 2) * .22
                if y > 44:
                    a.set(x, y, "k0")
                else:
                    a.set(x, y, ("white", "l1", "b2", "b1", "b0", "b0", "p0")[min(6, int(q))])
                continue
            wy, t, col = c.pos[1] + d[1] * z, z, a.get(x, y)
            n = max(0, (-wy + .2) / .36) + ((x + y) % 2) * .45 + .5 * (noise(x / 7, y / 7, 8) - .5)      # blacker the further down
            for _ in range(int(n)):
                col = dim.get(col, col)
            if t > 19 and col != "k0" and wy > -1:                # far walls sink into the blue
                col = {"p0": "b0", "p1": "b0", "p2": "b1", "p3": "b1", "p4": "b2"}.get(col, col) if t > 25 or (x + y) % 2 else col
            a.set(x, y, col)
    for y in range(45):                                           # no stray darks along the rim of the light
        for x in range(W):
            if a.get(x, y) in ("k0", "k1") and a.get(x, y + 2) not in ("k0", "k1"):
                a.set(x, y, "b1")
    up = {"k1": "p0", "p0": "p1", "p1": "p2", "p2": "p3", "p3": "p4", "p3": "p4", "b0": "b1", "b1": "b2"}
    for x0, w0, lean, ln in ((62, 9, .50, 92), (92, 13, .24, 104), (124, 8, .02, 78), (150, 12, -.26, 96), (184, 8, -.52, 74)):      # shafts of light
        for y in range(ln):
            wd = w0 * (1 + y / 70)
            for x in range(int(x0 - lean * y - wd / 2), int(x0 - lean * y + wd / 2)):
                fade = y / ln
                if (x + y) % 2 == 0 and (fade < .6 or (x // 2 + y // 2) % 2 == 0) and 0 <= x < W:
                    a.set(x, y, up.get(a.get(x, y), a.get(x, y)))
    for k in range(5):                                            # weed on the near shelves
        x0 = (14, 26, 206, 220, 233)[k]
        y0 = (104, 110, 108, 103, 112)[k]
        for i in range(30):
            t = i / 30
            xx = x0 + 3.4 * math.sin(i / 5 + k) * t
            for q in range(3 if t < .6 else 2):
                a.set(int(xx) + q, int(y0 - i), "g0" if q else "b1")
    for x, y, r in ((132, 66, 2), (137, 57, 1), (134, 49, 2), (140, 40, 1), (138, 31, 2), (58, 74, 1), (61, 66, 2), (59, 57, 1)):      # bubbles
        for p in a.ell(x, y, r + .5, r + .5):
            a.set(*p, "b2")
        a.set(x - 1 if r > 1 else x, y - 1 if r > 1 else y, "white")
    return a


def magma_pass():
    """Under Mt. Ember: a lake of lava against the back wall, steam over it, and the dark dithered in from the edges."""
    a = Art(dict(kk="20141c", k="381c24", r0="54242a", r1="782f2e", r2="9c4638", r3="c4684a", r4="dc8c60", l0="d03418", l1="f06420", l2="fca834", l3="fff0a8", m0="a0685c", m1="cc9484"))
    c = Cam(a, (-.3, 2.9, 0), .03, 138, 120, 50)
    shore = lambda x: 8.4 + .7 * math.sin(x * .9 + 1) + .5 * noise(x * 1.3, 1, 5) + max(0, abs(x) - 5.2) * .9      # where the rock stops and the lava starts
    back = lambda x, k: 20.5 + 1.7 * k + .6 * math.sin(x * .7 + 2 * k) - max(0, abs(x) - 7.5) * 1.5

    def void(x, y, z):
        w = 10.2 + 1.0 * math.sin(z / 2.6) + 1.0 * noise(z / 1.7, y / 2.0, 5)
        return (math.hypot(x / w, max(0, y) / (9.6 + .9 * noise(x / 1.8, z / 1.8, 8))) - 1) * 3.4

    def stal(x, y, z):
        v = 99
        for sx, sz, q, ln in ((-4.2, 11.0, .7, 3.0), (4.6, 10.2, .62, 2.6), (-1.6, 15.5, .6, 2.2), (6.2, 15.0, .8, 3.4), (2.2, 17.5, .6, 2.4)):
            t = 10.2
            v = min(v, math.hypot(x - sx, z - sz) - q * max(0, (y - (t - ln)) / ln) if y > t - ln else 9)
        return v * .5
    bank = lambda x, y, z: max((z - shore(x)) * .75, (y - .10 * noise(x, z, 3)) * .85)
    near = lambda x, y, z: max((6.4 + .5 * math.sin(z) - abs(x) - .2 * max(0, 6 - z)) * .7, (y - 1.15 - .4 * noise(x, z, 6)) * .8)      # shoulders of rock either side of us
    shape = R3.union(bank, near, lambda x, y, z: -void(x, y, z) * .5, stal, *[R3.wall(lambda x, k=k: back(x, k), lambda x, z, k=k: 1.9 + 1.9 * k + .3 * math.sin(x + k)) for k in range(4)])
    R3.render(c, shape, ["r0", "r0", "r1", "r2", "r3", "r4"], (2.4, 1.8, 2.4), 8, (-.10, .42, -.75), .24, lambda x, y, z, lit: ("r3" if noise(x * 1.1, z * .8, 4) > .46 else "r2") if y < 7.4 else None, .70, .32, far=46, near=1.4, floor=-.35, shadows=False, ambient=.02)
    lake = set()
    for y in range(51, H):                                        # the lava: slow bands, brightest where it wells up
        for x in range(W):
            if c.z[y][x] < 1e8:
                continue
            d = c.ray(x, y); t = 3.25 / -d[1]; wx, wz = c.pos[0] + d[0] * t, d[2] * t
            v = noise(wx * .55 + wz * .10, wz * 1.25, 4) * .62 + noise(wx * 1.5, wz * 2.8, 5) * .38 + ((x + y) % 2) * .035
            v += .16 * math.exp(-((wx - .6) / 3.2) ** 2 - ((wz - 13.5) / 3.0) ** 2)
            a.set(x, y, "l3" if v > .80 else "l2" if v > .64 else "l1" if v > .42 else "l0")
            lake.add((x, y))
    rim = [(x, y) for x, y in lake if any((x + i, y + j) not in lake and 0 <= x + i < W and y + j < H for i, j in ((1, 0), (-1, 0), (0, -1), (0, 1)))]
    for x, y in rim:
        a.set(x, y, "l3" if _h(x // 3, y // 2, 4) > .45 else "l2")
    for k in range(14):                                           # bubbles of gas on the surface
        x, y = int(60 + 120 * _h(k, 1, 17)), int(58 + 22 * _h(k, 2, 17))
        if (x, y) in lake and (x + 3, y) in lake:
            a.rect(x, y, 3, 1, "l3"); a.set(x + 1, y - 1, "l2")
    sx, sy = 122, 62
    hot = {"r0": "r1", "r1": "l0", "r2": "l0", "r3": "l1", "r4": "l2"}
    down = {"r4": "r3", "r3": "r2", "r2": "r1", "r1": "r0", "r0": "k", "k": "kk", "l3": "l2", "l2": "l1", "l1": "l0"}
    for y in range(H):
        for x in range(W):
            k = a.get(x, y); b = (BAYER[y % 4][x % 4] + .5) / 16
            edge = min(x, W - 1 - x) / 60, (H - 1 - y) / 30, (y + 12) / 34
            v = 2.2 * max(0, 1 - edge[0]) ** 1.5 + 1.9 * max(0, 1 - edge[1]) ** 1.6 + 1.5 * max(0, 1 - edge[2]) + .5 * (noise(x / 14, y / 11, 6) - .5)
            if (x, y) in lake:
                if v - .6 + b > 1.0:
                    a.set(x, y, down.get(k, k))
                continue
            d = math.hypot((x - sx) / 1.9, (y - sy) * 1.15)
            if k in hot and c.z[y][x] > 7.4 and b > .30 + (d - 12) / 46:      # the lava's light on the rock round it
                a.set(x, y, hot[k]); continue
            v += max(0, d - 34) / 46
            for _ in range(max(0, int(v + b))):
                k = down.get(k, k)
            a.set(x, y, k)
    for y in range(12, 100):                                      # steam, drifting across in long veils
        for x in range(W):
            t = math.sin(math.pi * (y - 12) / 88)
            v = noise(x / 34 + y * .05, y / 6.5, 15) * .68 + noise(x / 12, y / 3.5, 16) * .32
            b = (BAYER[y % 4][x % 4] + .5) / 16
            q = (v - .60) * 5.0 * t * min(1, 1.6 - abs(x - 126) / 95)
            if q > .12 + b * .95:
                a.set(x, y, "m1" if abs(x - sx) < 64 and 30 < y < 84 else "m0")
    for k in range(34):                                           # ash and sparks on the warm air
        x, y = int(W * _h(k, 1, 9)), int(96 * _h(k, 2, 9)) + 4
        a.set(x, y, "l2" if k % 3 else "l1")
    return a


# ------------------------------------------------------------------ Nine Island
def nine_island():
    """From the harbour: the village in three steps, and Navel Rock above it."""
    a = Art(dict(s1="84bcf0", s2="c0e0f8", white="fffcf4", w0="4c78c0", w1="7cacec", r0="845c5c", r1="ac8078", r2="d0a898", r3="ecccb4", g0="408860", g1="74bc74", g2="acdc8c",
                 t1="d4ac6c", k="4c4c6c", p="d46450"))
    rk, gr, tr = ["r0", "r0", "r1", "r1", "r2", "r3"], ("g0", "g1", "g2"), ("r0", "r0", "r1")
    c, hz = low(a, (1.0, 2.4, -32), -.006, 262, 121, 8.1)         # from a boat coming in, on a long lens
    a.bands([(0, "s1"), (66, "s2")])
    for y in range(H):                                            # the brightness behind the peak
        for x in range(W):
            d = math.hypot(x - 121, (y - 30) * 1.15) + 5 * (noise(x / 9, y / 7, 4) - .5)
            if d < 46 or (d < 56 and BAYER[y % 4][x % 4] > (d - 46) * 1.6):
                a.set(x, y, "s2")
    cumulus(a, 26, 80, 50, 14, ["s2", "white", "white"], 6); cumulus(a, 216, 76, 54, 16, ["s2", "white", "white"], 11)
    Y = (1.4, 4.7, 8.0)
    e1 = lambda x: 25.0 + .5 * math.sin(x / 1.7) + max(0, abs(x) - 11) * .9
    e2 = lambda x: 33.5 + .5 * math.sin(x / 2.1 + 1) + max(0, abs(x) - 12) * .5
    e3 = lambda x: 42.5 + .6 * math.sin(x / 1.9 + 2) + max(0, abs(x) - 11) * .5

    def step(e, h, half):
        return lambda x, y, z: max((e(x) - z + y * .06) * .7, (y - h - .12 * noise(x, z, 3)) * .85, (abs(x) - half - .8 * math.sin(z / 2)) * .7)
    path = lambda x, z: (abs(x + .2) < 1.0 and z < 31) or (abs(x + 4.6) < 1.0 and 29 < z < 40) or (abs(x - 4.2) < 1.0 and 38 < z < 47) or 28.2 < z < 30.2 and abs(x) < 10 or 37.0 < z < 39.2 and abs(x) < 10 or (abs(x - .4) < 1.1 and z > 45)
    top = lambda x, y, z, lit: ("t1" if path(x, z) else "g2" if noise(x * .9, z * .7, 5) > .45 else "g1") if lit else "g0"
    R3.render(c, R3.union(step(e1, Y[0], 17), step(e2, Y[1], 16), step(e3, Y[2], 14.5)), rk, (2.6, 2.0, 2.6), 7, (-.6, .62, -.5), .18, top, .62, .25, far=96, near=48, floor=0, ambient=.12)
    rock = R3.union(mesa(.6, 66, 18, 13, 14.5, 3), mesa(.2, 67, 14.4, 11, 20.5, 5), mesa(.8, 68, 11.0, 9, 26.5, 8), mesa(.2, 69, 7.8, 6.5, 32.0, 2), mesa(-.1, 69, 4.4, 4, 36.0, 6))      # Navel Rock, shelf on shelf
    hole = R3.tunnel(.4, 48.5, 1.5, 3.4, 0, 14, Y[2] - .1)
    R3.render(c, R3.cut(rock, hole), rk, (3.4, 6.4, 3.4), 9, (-.66, .52, -.5), .34, lambda x, y, z, lit: ("r3" if lit else "r1") if y > 17 or noise(x / 2, y, 4) > .6 else "g1" if lit else "g0", .66, .15,
              lambda x, y, z: "k" if abs(x - .4) < 2.2 and y < Y[2] + 4 and z > 53.4 else None, far=130, near=70, ambient=.10)

    for x, e, y0, y1 in ((-.2, e1, 0, Y[0]), (-4.6, e2, Y[0], Y[1]), (4.2, e3, Y[1], Y[2])):      # white steps between them
        n = 5
        for k in range(n):
            h0, h1 = (y1 - y0) * k / n, (y1 - y0) * (k + 1) / n
            c.box(x - 1.15, y0, e(x) - 1.5 + k * .38, x + 1.15, y0 + h1, e(x) + 1.2, lambda s, t, px, h0=h0, h1=h1: "white" if t > (h0 + h1) / 2 else "r2" if t > h0 else None, lambda *_: "r2", lambda *_: "r1", lambda *_: "white")

    def house(x, y, z, brown, w=4.9):
        hi, lo = ("r1", "r0") if brown else ("t1", "r1")

        def front(s, t, px):
            if t > 1.45:                                          # the striped awning
                return "white" if int(s / .45) % 2 else "w1"
            if s < .3 or s > w - .3:
                return "t1"
            return "k" if abs(s - w * .42) < .62 or t > 1.25 else "t1" if int(s / .3) % 2 else "g0" if t < .9 else "r1"
        rf = lambda s, t, px: lo if s % .9 < .24 or 1.28 < t < 1.50 else hi
        gable_shift(c, x - w / 2, z, x + w / 2, z + 3.4, y, 1.95, 2.0, front, lambda s, t, px: "r1", rf)

    def gable_shift(c, x0, z0, x1, z1, y0, h, rh, f, end, rf):
        gable(c, x0, z0, x1, z1, y0, h, rh, f, end, rf, .35)
        c.tube((x0 - .4, y0 + h + rh, (z0 + z1) / 2 - .1), (x1 + .4, y0 + h + rh, (z0 + z1) / 2 - .1), .13, .13, ["r0", "r1", "r2"])
    for x, b in ((3.6, 1), (9.4, 0)):
        house(x, Y[0] + .05, 31.0, b, 4.7)
    for x, b in ((-10.6, 0), (-1.2, 1), (4.2, 0), (9.9, 1)):
        house(x, Y[1] + .05, 40.2, b, 4.6)

    def civic(x, y, z, w, col, dark, sign):                       # the Center, the Mart and the Gym
        wall = lambda s, t, px: ("w1" if abs(s - w / 2) < .62 else "white") if t < 1.35 else "p" if sign and abs(s - w / 2) < .5 and t < 2.1 else "s2" if abs(s - w / 2) > 1.1 and t < 1.9 else "white"
        c.quad((x - w / 2, y, z), (w, 0, 0), (0, 2.3, 0), wall)
        c.quad((x - w / 2, y, z + 3), (0, 0, -3), (0, 2.3, 0), lambda *_: "r2"); c.quad((x + w / 2, y, z), (0, 0, 3), (0, 2.3, 0), lambda *_: "r2")
        rr = lambda s, t, px: dark if t < .22 or abs(s - w * .30) < .12 or abs(s - w * .70) < .12 else "white" if w * .07 < s < w * .24 and .5 < t < 1.5 or w * .76 < s < w * .93 and .5 < t < 1.5 else col
        c.quad((x - w / 2 - .15, y + 2.2, z - .25), (w + .3, 0, 0), (0, 1.5, 1.6), rr, -.1)
        c.quad((x - w / 2 - .15, y + 3.7, z + 1.35), (w + .3, 0, 0), (0, .25, 1.6), lambda *_: col, -.1)
    civic(-5.6, Y[0] + .05, 31.4, 4.8, "w0", "k", 0); civic(-6.4, Y[2] + .05, 48.6, 5.2, "p", "r0", 1); civic(7.6, Y[2] + .05, 48.6, 5.6, "t1", "r1", 0)

    spots = [(-14.5, 28.5, Y[0]), (-13, 30.6, Y[0]), (-11.2, 27.6, Y[0]), (13.4, 28.4, Y[0]), (15.2, 30.4, Y[0]), (12.6, 32, Y[0]), (-15, 37, Y[1]), (-13.8, 39.8, Y[1]), (14.2, 36.4, Y[1]), (13.2, 40, Y[1]),
             (-12.6, 46, Y[2]), (-11, 48.6, Y[2]), (12.6, 46, Y[2]), (11.8, 49.4, Y[2]), (-13.4, 51, Y[2]), (14, 52, Y[2]), (-2.6, 49.6, Y[2])]
    for k, (x, z, y) in enumerate(spots):
        tree(c, x, z, 4.2 + .9 * _h(k, 1, 3), gr, tr, k, y)
    c.box(-1.5, .55, 9, 1.1, .8, e1(0) - 1.2, lambda *_: "r1", lambda *_: "r0", lambda *_: "r0", lambda s, t, px: "r1" if t % .62 < max(.10, px * 1.1) else "t1")      # the pier
    for z in (19.0, 21.2, 23.2):
        for x in (-1.6, 1.2):
            c.tube((x, -.6, z), (x, 1.35, z), .15, .15, ["r0", "r1", "t1"])
    bx, bz = 5.6, 20.6                                            # a fishing boat tied up
    poly3(c, [(bx - 1.9, .1, bz), (bx + 1.5, .1, bz), (bx + 2.3, 1.0, bz), (bx - 2.1, 1.0, bz)], lambda s, t, px: "white" if t > .62 else "p" if t > .42 else "w0")
    c.box(bx - 1.2, .95, bz, bx + .1, 1.9, bz + .9, lambda s, t, px: "w1" if .25 < s < 1.05 and .35 < t < .7 else "white", lambda *_: "white", lambda *_: "r2", lambda *_: "p")
    c.tube((bx + .6, .9, bz + .1), (bx + .6, 3.0, bz + .1), .06, .05, ["r0", "r1"])
    for x, z, r, h in ((-14.5, 20.4, 1.0, 2.2), (16.8, 19.0, 1.1, 1.9)):      # rocks off the shore
        R3.render(c, R3.spire(x, z, r, h), rk, (1.6, 1.2, 1.6), 4, (-.6, .62, -.5), .15, far=60, near=40, floor=0, shadows=False, small=.2)
    ring = []                                                     # cloud lying round the summit like a halo
    for k in range(40):
        an = 2 * math.pi * k / 40
        rr = 1 + .10 * (_h(k, 1, 21) - .5)
        ring.append((.2 + 16.5 * rr * math.cos(an), 28.6 + .8 * (_h(k, 2, 21) - .5), 69 + 13 * rr * math.sin(an), 2.6 + 1.5 * _h(k, 3, 21)))
    for x, y, z, q in sorted(ring, key=lambda v: -v[2]):
        mist(c, (x, y, z), q * 1.25, q * .52, ("w1", "s2", "white"))
    water(a, c, hz, ("w0", "w1", "white"), {"r0": "w0", "r1": "w0", "r2": "w0", "r3": "w1", "g1": "w0", "g2": "w1", "white": "w1", "t1": "w1"}, .76, 8)
    return a


# ------------------------------------------------------------------ Eight Island
def palm(c, x, z, y0, h, ramp, trunk, seed=1, lean=None):
    """One of Billy's Alola palms: a ringed trunk that leans and curves, and a crown of broad drooping fronds. ramp = dark, mid, light."""
    lean = (_h(seed, 1, 81) - .5) * .5 if lean is None else lean
    pts = [(x + lean * h * t * t, y0 + h * t, z) for t in (k / 8 for k in range(9))]
    for k, (p, q) in enumerate(zip(pts, pts[1:])):                # rings: light and dark bands up the trunk
        c.tube(p, q, h * .05, h * .045, trunk if k % 2 else (trunk[0], trunk[0], trunk[1]))
    tx, ty, tz = c.to(pts[-1])
    sc = c.f / tz                                                 # pixels per world unit at the crown
    fr = []
    for k in range(7):                                            # fronds fanned across the crown, the back ones first
        an = math.pi * (k + .5) / 7 + .3 * (_h(k, 2, seed) - .5)
        fr.append((-math.cos(an), math.sin(an), k))
    fr += [(-.55, -.3, 7), (.6, -.3, 8)]                          # two hanging towards us
    for dx, dz, k in sorted(fr, key=lambda v: -v[1]):
        L = h * (.40 + .12 * _h(k, 4, seed)) * sc * (.8 if dz < 0 else 1)
        rise = (.30 + .25 * _h(k, 5, seed)) * (1 - .6 * abs(dx))
        n = max(4, int(L * 1.3))
        for i in range(n + 1):
            t = i / n
            px = tx + dx * L * t
            py = ty - L * (rise * t - (.55 + .3 * abs(dx)) * t * t) - (dz * L * .15 * t if dz < 0 else 0)
            w = L * .22 * math.sin(math.pi * min(1, .12 + t * .95)) * (1 - .35 * t)
            if i % 2 and t > .3:
                w *= .55                                          # leaflet tips: a sawtooth edge underneath
            for j in range(int(w) + 1):
                col = ramp[2] if j == 0 and dz >= 0 else ramp[1] if j < w * .6 else ramp[0]
                c.put(px, py + j, tz - .05 - .004 * (8 - k) * (dz < 0), col)
    c.ball(tx, ty + 1, max(1.0, h * .06 * sc), tz - .2, (trunk[0], trunk[0], trunk[1]))


def eight_island():
    """From the ferry coming round into the cove: the dark water over the ruins in front, Billy's beach with its two parasols, the steps up
    to the village, Billy's house over the bay on the left, the Sea-glass Lab under the crag in the middle, the Pokémon Center on the
    right, and Billy's palms everywhere behind. Drawn from the finished map (layout B); world x = map x - 46, z = 36 - map y."""
    a = Art(dict(s1="8cc4f0", s2="c8e4f8", white="fcfcf4", w0="4c78c8", w1="84b4ec", wd="2c4c8c", r0="7c5450", r1="a87c68", r2="d0a88c",
                 g0="3c7c58", g1="6cb468", g2="acd884", t1="ecd8a0", p="d86050", q="5cb8b0"))
    rk, gr, tr = ["r0", "r0", "r1", "r1", "r2", "t1"], ("g0", "g1", "g2"), ("r0", "r1", "r2")
    LIT = (-.6, .62, -.5)
    c = Tilt(a, (1.6, 5.6, -11.0), .0, 172, 120, 60, math.radians(-9.0))
    hz = int(60 - 172 * math.tan(math.radians(9.0))) + 1
    a.bands([(0, "s1"), (hz - 10, "s2")])
    cumulus(a, 34, hz - 3, 40, 12, ["s2", "white", "white"], 5); cumulus(a, 206, hz - 2, 46, 13, ["s2", "white", "white"], 9)

    # the land: the village shelf, its two arms round the bay, and the crag behind the Lab
    def box(x0, x1, z0, z1, h, seed):
        def f(x, y, z):
            w = .35 * (noise(x * .7, z * .7, seed) - .5)
            return max(x0 - x + w, x - x1 + w, z0 - z + w, z - z1, y - h) * .7
        return f
    shelf = R3.union(box(-17.5, 24, 12.0, 46, 1.1, 1), box(-15.5, -9.0, 4.2, 13, 1.1, 2), box(8.8, 11.6, 4.0, 13, 1.1, 3),
                     box(-17.5, -12.0, 11.0, 14, 1.1, 4), box(11.0, 19.0, 11.4, 14, 1.1, 5))
    crag = R3.union(mesa(5.0, 29.0, 7.6, 7.2, 4.6, 4), mesa(5.4, 30.0, 5.4, 5.4, 7.4, 6), mesa(5.8, 31.0, 3.4, 3.4, 9.2, 7), mesa(3.4, 23.2, 2.6, 1.6, 3.2, 8))
    road = lambda x, z: (13.0 < z < 15.2 and -9.5 < x < 15.5) or (-1.8 < x < .6 and 11.8 < z < 14) or (-13.4 < x < -12.4 and 4.6 < z < 13.4) \
        or (13.2 < x < 14.6 and 11.6 < z < 14) or (4.2 < x < 5.0 and 14.5 < z < 16.4) or (-6.0 < x < -5.2 and 14.5 < z < 16.6)

    def top(x, y, z, lit):
        if y > 2:
            return ("t1" if noise(x, z, 3) > .55 else "r2") if lit else "r1"
        if road(x, z):
            return "t1" if lit else "r2"
        if _h(int(x * 2.5), int(z * 2.5), 11) > .985:
            return "p"                                            # flowers along the road
        v = fbm(x * .55, z * .55, 5)
        return ("g2" if v > .6 else "g1") if lit else "g0"
    R3.render(c, R3.union(shelf, crag), rk, (2.2, 1.6, 2.2), 7, LIT, .16, top, .62, .25, far=120, near=8, floor=0, ambient=.10)

    # Billy's beach inside the bay: sand on a shallow shelf of pale water, and the white steps down to it
    def beach(x, z, px):
        if -6.6 < x < 4.4 and 7.4 < z < 10.4 + .3 * math.sin(x):
            return "t1" if _h(int(x * 3), int(z * 3), 2) > .1 else "r2"
        if math.hypot((x + 1.1) / 7.0, (z - 8.9) / 2.5) + .1 * noise(x * 1.5, z * 1.5, 4) < 1:
            return "s2" if fbm(x * 1.2, z * 3, 7) > .62 else "w1"     # the shallows round the sand
        return None
    c.ground(.08, beach, 60)
    for k in range(5):                                            # steps from the road down to the sand
        y1 = 1.1 - .2 * k
        c.box(-1.6, 0, 11.0 - .3 * k, .6, y1, 12.2, lambda s, t, px: "white" if t > 1.1 - .2 * k - .1 else "s2", None, lambda *_: "s2", lambda *_: "white")

    # Billy Billions' house: dark timber, its shutters yellow, over the bay at the west end of the road
    def timber(s, t, px, w):
        if t < .2:
            return "r0"
        if 1.6 < s < 2.4 and t < 1.3:
            return "wd"                                           # the door
        if .35 < t < 1.25 and (s < 1.3 or s > 2.7) and .3 < s < w - .3:
            return "t1" if (s * 3) % 1 > .25 else "r1"            # the slatted shutters
        return "r1" if (s * 2.2) % 1 > .2 else "r0"
    gable(c, -13.4, 15.8, -8.4, 18.8, 1.1, 1.7, 1.3, lambda s, t, px: timber(s, t, px, 5.0), lambda *_: "r0",
          lambda s, t, px: "r1" if s % .55 < .12 else "r0", .35)
    # the house for the islanders, its thatch pale
    gable(c, -7.0, 18.4, -2.8, 21.0, 1.1, 1.5, 1.2, lambda s, t, px: "wd" if 1.6 < s < 2.4 and t < 1.2 else "r0" if t < .2 else "w1" if .5 < t < 1.1 and (s < 1.2 or s > 3.0) and (s * 3) % 1 > .3 else "t1",
          lambda *_: "r1", lambda s, t, px: "r1" if s % .45 < .1 or t % .8 < .1 else "t1", .3)

    # the Sea-glass Lab: a white capsule, its walls rounding over at the top, ribbed, with a band of teal glass down the middle,
    # round portholes either side and the glass door at the band's foot
    LX0, LX1, LZ, LR, LH, RV, GX = 3.0, 7.0, 18.6, 1.5, 1.5, .7, 5.0
    nl = [v / math.sqrt(sum(q * q for q in LIT)) for v in LIT]

    def prof(v):
        if v < .6:
            return LR, 1.1 + LH * v / .6, 0.0
        f = (v - .6) / .4 * math.pi / 2
        return LR - RV + RV * math.cos(f), 1.1 + LH + RV * math.sin(f), f

    def shell(x, y, z, px):
        ax = min(LX1, max(LX0, x))
        hx, hz_ = x - ax, z - LZ
        r = math.hypot(hx, hz_) or 1
        f = math.asin(max(-1, min(1, (y - 1.1 - LH) / RV))) if y > 1.1 + LH else 0
        n = (hx / r * math.cos(f), math.sin(f), hz_ / r * math.cos(f))
        lit = sum(n[k] * nl[k] for k in range(3))
        if abs(x - GX) < .62:                                      # the glass
            if y < 1.1 + 1.05 and abs(x - GX) < .4 and hz_ < 0:
                return "wd" if abs(x - GX) > .05 else "q"
            return "white" if x - GX < -.42 else "q"
        if hz_ < 0 and y < 1.1 + LH:
            for hx_ in (LX0 + .45, LX1 - .45):
                if math.hypot(x - hx_, y - 1.1 - .9) < .36:
                    return "q" if math.hypot(x - hx_ + .07, y - 1.1 - .97) < .22 else "w1"
        if y < 1.1 + .16:
            return "s2"
        an = math.atan2(hz_, hx) if ax != x else None
        rib = (x - LX0) % .72 < max(.07, px * 1.1) if an is None else (an * LR) % .72 < max(.07, px * 1.1)
        if rib and abs(x - GX) > .8:
            return "s2" if lit > .2 else "w1"
        return "white" if lit > .25 else "s2" if lit > -.2 else "w1"

    sheet(c, lambda u, v: (lambda r, y, f: (LX0 - r * math.sin(math.pi * u), y, LZ + r * math.cos(math.pi * u)))(*prof(v)), 14, 8, shell)
    sheet(c, lambda u, v: (lambda r, y, f: (LX1 + r * math.sin(math.pi * u), y, LZ + r * math.cos(math.pi * u)))(*prof(v)), 14, 8, shell)
    sheet(c, lambda u, v: (lambda r, y, f: (LX0 + (LX1 - LX0) * u, y, LZ - r))(*prof(v)), 6, 8, shell)
    sheet(c, lambda u, v: (lambda r, y, f: (LX0 - (LR - RV) * math.sin(math.pi * u) * (1 - v), 1.1 + LH + RV, LZ + (LR - RV) * math.cos(math.pi * u) * (1 - v)))(*prof(1)), 8, 2, shell)
    sheet(c, lambda u, v: (lambda r, y, f: (LX1 + (LR - RV) * math.sin(math.pi * u) * (1 - v), 1.1 + LH + RV, LZ + (LR - RV) * math.cos(math.pi * u) * (1 - v)))(*prof(1)), 8, 2, shell)
    c.quad((LX0, 1.1 + LH + RV, LZ - LR + RV), (LX1 - LX0, 0, 0), (0, 0, 2 * (LR - RV)), lambda s_, t, px: "q" if abs(LX0 + s_ - GX) < .62 else "white")
    c.box(5.6, 1.1, 16.6, 7.4, 1.5, 17.1, lambda s, t, px: "r1" if t > .25 else "r0", None, lambda *_: "r0", lambda *_: "r2")      # the bench outside

    # the Pokémon Center: white walls under its red roof
    PX0, PX1, PZ = 10.8, 15.4, 15.8

    def centre(s, t, px):
        if abs(s - 2.3) < .45 and t < 1.15:
            return "wd" if abs(s - 2.3) < .38 else "white"
        if t < .2:
            return "s2"
        if 1.2 < t < 1.55:
            return "p"
        if .45 < t < 1.05 and (s < 1.3 or s > 3.3) and .3 < s < 4.3:
            return "w1" if (s * 2.5) % 1 > .2 else "s2"
        return "white"
    c.box(PX0, 1.1, PZ, PX1, 3.0, PZ + 2.6, centre, None, lambda s, t, px: "s2" if t > .2 else "w1", None)
    poly3(c, [(PX0 - .2, 3.0, PZ - .3), (PX1 + .2, 3.0, PZ - .3), (PX1 + .2, 4.3, PZ + 1.3), (PX0 - .2, 4.3, PZ + 1.3)],
          lambda s, t, px: "white" if (.6 < s < 1.5 or 3.2 < s < 4.1) and .3 < t < 1.3 else "r0" if t < .18 else "p")
    poly3(c, [(PX1 + .2, 3.0, PZ - .3), (PX1 + .2, 3.0, PZ + 2.9), (PX1 + .2, 4.3, PZ + 1.3)], lambda *_: "r0")
    c.quad((PX0 - .2, 4.3, PZ + 1.3), (PX1 - PX0 + .4, 0, 0), (0, 0, 1.4), lambda *_: "p", -.05)
    c.sphere((13.1, 2.25, PZ - .05), .26, ["p", "white", "white"])

    # Billy's palms: the groves behind the village on both sides, and a few along the road and on the arms
    k = 0
    for row, z in enumerate((40.0, 37.6, 35.2, 32.8, 30.4)):
        x = -20.0 + 1.0 * (row % 2)
        while x < 28:
            k += 1
            xx, zz = x + .6 * (_h(k, 1, 9) - .5), z + .8 * (_h(k, 2, 9) - .5)
            if not (-2.8 < xx < 12.8) and not (row == 4 and -12 < xx < -2):
                palm(c, xx, zz, 1.1, 4.4 + 1.0 * _h(k, 3, 9), gr, tr, 200 + k)
            x += 2.4
    for j, (x, z, h) in enumerate(((-9.8, 26.6, 3.4), (-14.6, 24.0, 3.2), (14.2, 25.8, 3.6), (18.4, 22.4, 3.4), (20.6, 18.6, 3.2), (10.0, 15.6, 3.0),
                                   (9.8, 10.8, 3.0), (-4.2, 9.6, 2.4), (-16.2, 20.4, 3.4), (-11.2, 22.2, 3.0))):
        palm(c, x, z, 1.1 if z > 11 else .1, h, gr, tr, 300 + j)

    # the two parasols on the sand, blue and green
    def brolly(x, z, col):
        c.tube((x, .1, z), (x, 1.5, z), .04, .04, ["s2", "white"])
        for j in range(8):
            a0, a1 = j * math.pi / 4, (j + 1) * math.pi / 4
            tri(c, ((x, 1.75, z), (x + .95 * math.cos(a0), 1.3, z + .95 * math.sin(a0)), (x + .95 * math.cos(a1), 1.3, z + .95 * math.sin(a1))),
                lambda *_, j=j: (col, "white")[j % 2])
    brolly(-5.4, 8.8, "w0"); brolly(3.4, 8.8, "g1")

    # the long pier on the east arm and the ferry terminal at its end, its roof striped
    c.box(14.6, .5, 4.0, 16.6, .8, 11.6, lambda *_: "r0", lambda *_: "r0", lambda *_: "r0", lambda s, t, px: "r0" if t % .5 < .09 else "r2")
    for z in (5.0, 7.0, 9.0, 11.0):
        for x in (14.8, 16.4):
            c.tube((x, -.4, z), (x, .5, z), .1, .1, ["r0", "r0", "r1"])
    c.box(12.8, .1, -.6, 18.6, 1.9, 3.4, lambda s, t, px: "wd" if 2.4 < s < 3.4 and t < 1.2 else "s2" if t < .25 else "white", None, lambda *_: "s2", None)
    poly3(c, [(12.5, 1.9, -.9), (18.9, 1.9, -.9), (18.9, 2.9, 1.4), (12.5, 2.9, 1.4)], lambda s, t, px: "white" if s % .7 < .14 else "p")
    poly3(c, [(12.5, 2.9, 1.4), (18.9, 2.9, 1.4), (18.9, 1.9, 3.7), (12.5, 1.9, 3.7)], lambda s, t, px: "r0" if s % .7 < .14 else "p")

    # rocks: the two pointed ones at the arms' feet, and the reef across the bay's mouth
    for x, z, r, h in ((-12.2, 2.6, .9, 1.6), (9.8, 2.4, .9, 1.7)):
        R3.render(c, R3.spire(x, z, r, h), rk, (1.2, 1.0, 1.2), 5, LIT, .12, far=40, near=8, floor=0, shadows=False, small=.2)
    reef = [(-9.2, .6), (-7.6, 1.0), (-6.0, .2), (4.2, .8), (5.8, .3), (7.2, 1.1), (-17.4, -1.0), (-19.0, 1.4), (20.4, .4), (22.2, 2.2), (-21, 6), (24, 7)]
    for j, (x, z) in enumerate(reef):
        R3.render(c, R3.ball(x, -.1, z, .55, .42, .45), ["wd", "wd", "r0", "r1", "r1", "r2"], (.6, .5, .6), 20 + j, LIT, .1, far=40, near=4, floor=0, shadows=False, small=.1)

    # the sea, the bay darker where it deepens over the ruins, and the stones of them showing faintly through
    sea = {(x, y) for y in range(hz, H) for x in range(W) if c.z[y][x] >= 1e8}
    water(a, c, hz, ("w0", "w1", "white"), {"r0": "w0", "r1": "w0", "r2": "w1", "t1": "w1", "g0": "w0", "g1": "w0", "g2": "w1", "white": "w1", "p": "w0", "s2": "w1"}, .78, 8)
    for x, y in sea:
        d = c.ray(x, y)
        if d[1] >= 0:
            continue
        t = -c.pos[1] / d[1]
        wx, wz = c.pos[0] + d[0] * t, c.pos[2] + d[2] * t
        deep = ((abs(wx + 2.0) / 5.8) ** 3 + (abs(wz - 3.4) / 2.1) ** 3) ** (1 / 3) + .35 * (noise(wx * .8, wz * 1.6, 6) - .5)
        if deep < 1 or (deep < 1.12 and (x + y) % 2):
            k = a.get(x, y)                                       # the bay deepens over the ruins
            a.set(x, y, "w0" if k in ("white", "w1") else "wd")
    for y in range(hz + 1, H):                                     # foam along every shore
        for x in range(1, W - 1):
            if (x, y) in sea and any(a.get(x + i, y + j) in ("r0", "r1", "r2", "t1") for i, j in ((1, 0), (-1, 0), (0, -1), (2, 0), (-2, 0))):
                a.set(x, y, "white")
    return a
