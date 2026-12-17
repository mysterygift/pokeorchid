"""New previews for the Sevii places that came from FireRed and LeafGreen.

Landmarks are shot from low down on a long lens, and caves have their shadows dithered in from the edges, as in scenes_sevii.
"""
import math
import os

from kit import Art, H, W, _h, noise
from persp import Cam, blades, leaves
import rock3d as R3
from scenes_home import Tilt, sheet
from scenes_sevii import BAYER, Spot, climb, low, plume
from scenes_v2 import cumulus
from world import drum, fbm, poly3, puff, tree, water


def dim(a, down, f, skip=()):
    """Dither the picture darker: f(x, y) steps down the ramps in `down`."""
    for y in range(H):
        for x in range(W):
            k = a.get(x, y)
            if k in skip:
                continue
            for _ in range(max(0, int(f(x, y) + (BAYER[y % 4][x % 4] + .5) / 16))):
                k = down.get(k, k)
            a.set(x, y, k)


def edges(x, y, side=60, foot=34, head=30, amount=2.0):
    """How deep in the shadow at the picture's edge, for dim()."""
    return amount * (max(0, 1 - min(x, W - 1 - x) / side) ** 1.5 + .85 * max(0, 1 - (H - 1 - y) / foot) ** 1.6 + .6 * max(0, 1 - y / head)) + .4 * (noise(x / 14, y / 11, 6) - .5)


def turned(c, cx, cz, r, y0, y1, paint, dome=None):
    """An upright round wall for a tilted camera (Cam.cyl only works level), or a dome of height `dome` standing on y0.
    paint(angle, height above y0, px), angle 0 = facing us, negative to the left."""
    for y in range(H):
        for x in range(W):
            d = c.ray(x, y)
            q = (r / dome) if dome else 0
            o = (c.pos[0] - cx, (c.pos[1] - y0) * q, c.pos[2] - cz)
            e = (d[0], d[1] * q, d[2])
            A, B, C = sum(v * v for v in e), sum(u * v for u, v in zip(o, e)), sum(v * v for v in o) - r * r
            D = B * B - A * C
            if D < 0:
                continue
            t = (-B - math.sqrt(D)) / A
            h = c.pos[1] + d[1] * t - y0
            if t < .1 or h < 0 or (not dome and h > y1(math.atan2(o[0] + d[0] * t, -(o[2] + d[2] * t))) - y0 if callable(y1) else not dome and h > y1 - y0):
                continue
            col = paint(math.atan2(o[0] + d[0] * t, -(o[2] + d[2] * t)), h, t / c.f)
            if col:
                c.put(x, y, t, col)


# ------------------------------------------------------------------ open air
def mt_ember():
    """From the grass at its foot: plank ladders from shelf to shelf, a cave, steam, and the summit a long way up."""
    a = Art(dict(s1="88b8e8", s2="bcdcf4", haze="e4ecf0", white="fffcf4", r0="704858", r1="9c6468", r2="c88c80", r3="e4b4a0", r4="f8dcc4", g0="3c8068", g1="6cb890", g2="a4dcac",
                 y0="a87840", y1="ecc060", k="3c3048"))
    rk, gr = ["r0", "r0", "r1", "r2", "r3", "r4"], ("g0", "g1", "g2")
    c, hz = low(a, (-.6, 1.0, 0), .02, 290, 120, 9.4)
    a.bands([(0, "s1"), (52, "s2")])
    cumulus(a, 30, 56, 42, 13, ["s2", "white", "white"], 5); cumulus(a, 222, 64, 40, 14, ["s2", "white", "white"], 9)
    plume(a, 118, 26, 40, 5, .20, ("s2", "haze", "white"), 5)

    def height(x, z):
        d = math.hypot((x - .5) / 24, (z - 92) / 20)
        an = math.atan2(z - 92, x - .5)
        d *= 1 + .12 * math.sin(an * 5 + 1) + .08 * math.sin(an * 11)
        return min(29.5 + 1.2 * math.sin(x * .9), 39 * max(0, 1 - d) ** 1.1 + 3)
    LIT = (-.66, .50, -.5)
    R3.render(c, lambda x, y, z: (y - height(x, z)) * .5, ["r1", "r1", "r1", "r2", "r3", "r3"], (5.5, 6.5, 5.5), 4, LIT, .55, far=125, near=60, ambient=.14)
    H3 = (2.6, 6.4, 10.8)
    z1 = lambda x: 20.0 + .7 * math.sin(x * .8 + 1) + max(0, -x - 4) * .5
    z2 = lambda x: 29.0 + .9 * math.sin(x * .6 + 2) + max(0, x - 3) * .7
    z3 = lambda x: 41.0 + 1.0 * math.sin(x * .5) + max(0, abs(x) - 5) * .6
    top = lambda x, y, z, lit: (("g2" if noise(x * 1.3, z, 5) > .5 else "g1") if lit else "g0") if y < 4 and noise(x * .5, z * .5, 3) > .35 else ("r4" if lit else "r2")
    cave = R3.tunnel(4.7, 27.0, 1.35, 3.5, 0, 9, H3[0] - .1)
    body = R3.union(R3.wall(z1, lambda x, z: H3[0] + .3 * noise(x, z, 2)), R3.cut(R3.wall(z2, lambda x, z: H3[1] + .5 * noise(x, z, 4)), cave), R3.wall(z3, lambda x, z: H3[2] + 1.4 * noise(x / 2, z, 6)))
    R3.render(c, body, rk, (2.3, 1.8, 2.3), 8, LIT, .28, top, .62, .25, lambda x, y, z: "k" if z > z2(x) + 1.0 and abs(x - 4.7) < 1.8 and y < 6.4 and y > H3[0] else None, far=56, near=12, ambient=.08)

    def ladder(x, z, y0, y1, w=1.7):
        def plank(s, t, px):
            e = t % .46
            return "k" if abs(s - w / 2) < .06 else ("y0" if min(s, w - s) < .16 else "k") if e < .15 else "y1" if e > .25 else "y0"
        c.quad((x - w / 2, y0, z - .9), (w, 0, 0), (0, y1 - y0 + .15, .8), plank, -.6)
    ladder(-2.2, z1(-2.2), 0, H3[0]); ladder(.9, z2(.9), H3[0], H3[1]); ladder(-1.6, z3(-1.6), H3[1], H3[2], 1.9)

    def ground(x, z, px):
        q = abs(x + 2.1 + .5 * math.sin(z / 3)) + .5 * (noise(x, z / 2, 3) - .5)
        if q < 1.3:
            return "r3" if noise(x * 1.5, z * .7, 8) > .4 else "r2"
        n = fbm(x / 1.8, z / 3, 6)
        return "g2" if n > .52 else "g1" if n > .3 else "g0"
    c.ground(0, ground, 40)
    f2 = R3.union(*[R3.ball(x, y + .2, z, r, r * .85, r * .9) for x, y, z, r in ((-5.4, 0, 15.5, .75), (-4.4, 0, 14.6, .42), (3.0, 0, 17.0, .6), (6.0, 0, 15.5, .9), (4.9, 0, 14.4, .4), (-4.6, 2.7, 24.5, .7), (2.6, 2.7, 24.6, .5), (-5.2, 6.6, 35, 1.0), (4.6, 6.7, 36, 1.1))])
    R3.render(c, f2, rk, (3, 2.6, 3), 3, LIT, .1, far=40, near=10, small=0, shadows=False, ambient=.06)
    for k, (x, y, z, r) in enumerate(((7.6, 2.6, 23, 30), (-7.6, 2.6, 25, 34), (-5.0, 6.6, 34, 20), (3.6, 10.9, 46, 22))):      # steam from the cracks
        sx, sy, _ = c.to((x, y, z)); plume(a, sx, sy + 2, r, 2, .17, ("s2", "haze", "white"), k + 2)
    for x in (-6.2, -3.9, 1.2, 4.0, 6.8):                         # ferns
        sx, sy, _ = c.to((x, 0, 13.4)); a.tuft(sx, sy, gr, 8, 11, 1.3, int(x * 10) + 90, 2)
    blades(a, -6, 46, 115, 13, .2, gr, 4, 34); blades(a, 186, 246, 115, 15, -.2, gr, 6, 38)
    return a


def berries(a, x, y, r, dark, body, shine="white"):
    a.fill(a.ell(x, y, r + .4, r + .4), dark); a.fill(a.ell(x - .5, y - .6, r - .4, r - .4), body)
    a.set(x - r * .5, y - r * .6, shine)


def berry_forest():
    """Deep in the trees on Three Island: a still pool in the mist, and berries hanging close to us."""
    a = Art(dict(far="b4dcc4", mist="dcf4dc", g0="20585c", g1="387c68", g2="64a874", g3="a0d088", t0="54485c", t1="80686c", t2="b09888", p0="b83c6c", p1="f47c98", b0="4450a8", b1="7c98ec", w1="84c8d0", white="fcfff4"))
    gr, tr, hz = ("g0", "g1", "g2"), ["t0", "t0", "t1"], 62
    a.bands([(0, "far")])
    a.fill({p for p in a.ell(118, 38, 52, 46) if sum(p) % 2}, "mist"); a.fill(a.ell(118, 38, 40, 38), "mist")
    c = Cam(a, (0, 1.5, 0), 0, 190, 120, hz)
    pool = lambda x, z: math.hypot((x + .1) / 3.5, (z - 13.6) / 5.0) + .14 * (noise(x, z, 5) - .5) + .05 * math.sin(x * 2 + z)

    def floor(x, z, px):
        q = pool(x, z)
        if q < 1:
            return None
        if q < 1.06 + px:
            return "t1"
        n = fbm(x / 1.4, z / 1.8, 6) + (.18 if noise(x * .6 + 5, z * .35, 9) > .6 else 0)
        if z > 30:
            return "g3" if n > .4 else "g2"
        return "g3" if n > .72 else "g2" if n > .48 else "g1" if n > .28 else "g0"
    c.ground(0, floor, 70)
    for i in range(30):                                           # trunks fading into the mist
        x, z = -16 + 1.1 * i + .7 * _h(i, 1, 4), 38 + 12 * _h(i, 2, 4)
        if abs(x + .6) > 1.5:
            c.tube((x, 0, z), (x + .3, 16, z), .30, .26, ["far", "far", "mist"] if z > 44 else ["g2", "far", "far"])
    for i, (x, z) in enumerate(((-9.5, 27), (-6.4, 31), (-3.4, 29), (4.4, 30), (7.2, 27), (10.2, 29))):
        c.tube((x, -.1, z), (x + .2, 14, z), .46, .40, ["g1", "t1", "t2"])
        puff(c, (x - .7, .4, z - .5), .9, ["g1", "g2", "g3"], i, 1.6)

    def giant(x, z, r, seed):
        def bark(s, y, px):
            v = noise(s * 4.5, y * .5, seed) * .5 - s * .42 + .25
            return "g1" if s > .15 and noise(s * 5, y * 1.6, seed + 1) > .55 else "t2" if v > .62 else "t1" if v > .28 else "t0"
        c.cyl(x, z, r, -.1, 16, bark)
        for q in (-1.4, -.6, .5, 1.3):
            m = (x + q * r * .78, .45, z - r)
            c.tube((x + q * r * .5, 1.5, z - r * .8), m, r * .20, r * .28, tr); c.tube(m, (x + q * r * 1.6, -.1, z - r * 1.4), r * .28, r * .14, tr)
    giant(-5.7, 16.5, .85, 3); giant(6.0, 17.5, .9, 5); giant(-5.1, 9.6, .75, 8); giant(5.2, 10.4, .72, 7)
    for i, (x, y, z, r) in enumerate(((-9, 6.6, 20, 2.0), (-5.6, 7.4, 20, 2.0), (-2.4, 8.4, 22, 1.7), (3.2, 8.2, 22, 1.8), (6.6, 7.4, 20, 2.0), (9.6, 6.6, 20, 2.0), (-5.0, 4.6, 12, 1.2), (-3.2, 5.2, 13, 1.1), (3.5, 5.1, 13, 1.1), (5.2, 4.5, 12, 1.2))):
        puff(c, (x, y, z), r, gr, i + 20, 1.6)

    def bush(x, z, r, seed, dk, lt):                              # a round bush with fruit on it
        for k, (dx, dy, q) in enumerate(((-.7, .34, .62), (.7, .36, .60), (0, .55, .8), (-.2, .24, .7))):
            puff(c, (x + dx * r, dy * r, z - .06 * k), q * r, gr, seed + k, 1.3)
        for k in range(9):
            bx, by, d = c.to((x + (_h(k, 1, seed) - .5) * 2.1 * r, r * (.22 + .85 * _h(k, 2, seed)), z - r * .5))
            if d < c.z[int(min(H - 1, max(0, by)))][int(min(W - 1, max(0, bx)))] + 1.2:
                berries(a, bx, by, max(1.5, .13 * c.f / d), dk, lt)
    bush(-3.6, 11.0, .95, 3, "b0", "b1"); bush(3.8, 11.6, 1.0, 7, "p0", "p1"); bush(2.5, 21.5, 1.0, 12, "b0", "b1"); bush(-3.2, 21.0, 1.0, 15, "p0", "p1")
    water(a, c, hz + 12, ("g1", "w1", "white"), {"t0": "g0", "t1": "g0", "t2": "t1", "g3": "w1", "g2": "g1", "g1": "g0", "mist": "mist", "far": "far"}, .84, 8, wob=.6)
    up = {"g0": "g1", "g1": "g2", "g2": "g3", "far": "mist", "t0": "t1", "t1": "t2"}
    for x0, w in ((96, 8), (120, 12), (150, 7)):                  # light coming down through the leaves
        for y in range(0, 92):
            for q in range(w):
                x = int(x0 + q - y * .30)
                if (x + y) % 2 and 0 <= x < W and c.z[y][x] > 9:
                    a.set(x, y, up.get(a.get(x, y), a.get(x, y)))
    for y in range(70, 84):                                       # mist lying on the far side of the pool
        for x in range(W):
            v = noise(x / 24, y / 4, 8) + .3 * math.sin(math.pi * (y - 70) / 14) - .004 * abs(x - 118)
            if 17 < c.z[y][x] < 90 and v > .62 and (x + y) % 2:
                a.set(x, y, "mist")
    dim(a, {"g3": "g2", "g2": "g1", "g1": "g0", "t2": "t1", "t1": "t0", "far": "g2", "mist": "far"}, lambda x, y: edges(x, y, 56, 22, 34, 1.15))
    for side in (-1, 1):                                          # a bough across the top, with fruit
        bx = 0 if side < 0 else W - 1
        pts = [(bx - side * t * 78, 4 + 11 * t + 5 * math.sin(t * 5 + side)) for t in [i / 12 for i in range(13)]]
        for p, q in zip(pts, pts[1:]):
            a.line(*p, *q, "t0", 3); a.line(p[0], p[1] - 1, q[0], q[1] - 1, "t1", 1)
        lv = [(x + 3 * (_h(i, 3, 7) - .5), y + 1, (.4 + 2.2 * _h(i, k, 5 + side))) for i, (x, y) in enumerate(pts) for k in range(4)]
        leaves(a, lv, ("g0", "g1", "g3"), 4 + side, 9)
        for i, (x, y) in enumerate(pts[2::3]):
            for dx, dy in ((-2, 12), (3, 15), (0, 19)):
                a.line(x, y, x + dx, y + dy - 3, "g0"); berries(a, x + dx, y + dy, 3.2, *(("p0", "p1") if side < 0 else ("b0", "b1")))
    return a


PATTERN = ("################################################",
           "####...####...........####......################",
           "####.##############################........##.##",
           "####.###......................############.##.##",
           "#######################################.##.##.##",
           "##################.##.##.............##.##.#####",
           "##...#..........##.##.##.##############.##.#####",
           "##.###########.###.##....##..##.....###.##.#####",
           "##.###########.###.##.##.##############.##.#####",
           "##...###........#####.##.##############.##.##.##",
           "##.############.......##.............#####.##.##",
           "##.############.#####.####################....##",
           "##..........###.#####.##..##.....###.....#.##.##",
           "##.############.#####.##############.###.#.##.##",
           "##.##...........##..........########.###.#.#####",
           "###########################.#####..........#####",
           "###############....########.#####.#####.########",
           "##.########################.#####.#####.########",
           "##.........##...............#####.#####....#####",
           "################################################",
           "#.##.##.##.##.##.##.##.##.##.##.##.##.##.##.##.#")


def pattern_bush():
    """Six Island's tall grass, grown in patterns nobody planted. The rows are the map's own."""
    a = Art(dict(s1="a4d0f0", s2="dcf0f0", white="fffff0", g0="2c6850", g1="4c9460", g2="84c070", g3="c8e490", m0="a4c88c", m1="d0e0a0", m2="f0f0c0", f0="3c786c", f1="64a488", t0="6c5054", y="f4e078"))
    c = Tilt(a, (25.0, 12.5, -5.5), -.07, 190, 120, 56, math.radians(-31))      # from up in a tree, or the rows hide one another
    a.bands([(0, "s1"), (4, "s2")])
    cells = {(x, 20 - j) for j, row in enumerate(PATTERN) for x, v in enumerate(row) if v == "#"}
    HT = .62

    def ground(x, z, px):
        i, j = math.floor(x), math.floor(z)
        if (i, j) in cells:
            return "g0"
        if (i - 1, j) in cells and x - i < .42:                   # shade beside each row
            return "g1" if x - i < .2 else "m0"
        n = fbm(x / 1.2, z / 1.4, 5)
        return "m2" if n > .52 else "m1" if n > .24 else "m0"
    c.ground(0, ground, 60)
    for k in range(40):                                           # the wood behind, and down the far side
        tree(c, -20 + 2.2 * k, 23.4 + 1.8 * (k % 2), 5.2 + 1.4 * _h(k, 1, 3), ("f0", "f1", "g2"), ("t0", "t0", "t0"), k, 0, "tall")
    for (i, j) in sorted(cells, key=lambda q: -q[1]):              # each square: a dark front, a body of blades, pale tips along the top
        x0, y0, z0 = c.to((i + .5, 0, j + .5))
        if not -24 < x0 < W + 24 or y0 > H + 30:
            continue
        front, w = (i, j - 1) not in cells, c.f / z0
        if front:
            c.quad((i, 0, j + .02), (1, 0, 0), (0, HT, 0), lambda s, t, px, i=i, j=j: "g0" if t < .26 + .20 * _h(int((s + i) * 7), j, 5) else "g1" if t < .50 else "g2")

        def tips(s, t, px, i=i, j=j, front=front):
            u, v = i + s, j + t
            e = _h(int(u * 9), int(v * 2.4 + 2.2 * noise(u * 3.1, v, 7)), 6)
            k = (v * 2.4 + 2.2 * noise(u * 3.1, v, 7) + .5 * _h(int(u * 9), 3, 8)) % 1
            if (i + 1, j) not in cells and s > .86:
                return "g1"
            return "g3" if k < .30 and e > .52 else "g1" if k > .52 and e > .30 else "g2"
        c.quad((i, HT, j), (1, 0, 0), (0, 0, 1), tips, -.01)
        if front:                                                 # blades breaking the near edge
            for q in range(7):
                bx = i + (q + _h(i, q, j)) / 7
                c.path([(bx, HT - .1, j), (bx + .10 * (_h(q, i, 4) - .5), HT + .20 * _h(q, j, i + 2) + .04, j)], "g3" if q % 2 else "g2")
    for k in range(9):                                            # small white and yellow flowers in the gaps
        x, z = 18 + 18 * _h(k, 1, 12), 1 + 18 * _h(k, 2, 12)
        if (math.floor(x), math.floor(z)) not in cells:
            sx, sy, d = c.to((x, .05, z)); c.put(sx, sy, d - .1, "y"); c.put(sx + 1, sy, d - .1, "white"); c.put(sx, sy - 1, d - .1, "white")
    for side in (-1, 1):                                          # leaves of the tree we're in
        bx = 0 if side < 0 else W - 1
        pts = [(bx - side * t * 56, 3 + 16 * (1 - t) ** 2 * (1.5 if side < 0 else 1) + 3 * math.sin(t * 5 + side)) for t in [i / 10 for i in range(11)]]
        for p, q in zip(pts, pts[1:]):
            a.line(*p, *q, "t0", 2)
        leaves(a, [(x, y, .3 + 2.5 * _h(i, k, 5 + side)) for i, (x, y) in enumerate(pts) for k in range(4)], ("g0", "g0", "g1"), 4 + side, 10)
    return a


# ------------------------------------------------------------------ caves
def icefall_cave():
    """Four Island: the fall that comes down through the ice, from the edge of its pool."""
    a = Art(dict(k="243870", r0="2c5cb4", r1="4484d8", r2="70acf0", r3="a4d0fc", r4="d8f0ff", white="ffffff", w0="3c4ca8", w1="5c78d0", w2="98b0ec", k1="28489c"))
    c, hz = low(a, (0, 1.0, 0), 0, 175, 120, 9.0)
    LIT = (.15, .70, -.62)

    def void(x, y, z):
        w = 5.6 + 1.1 * math.sin(z / 2.6) + 1.2 * noise(z / 1.7, y / 2, 5) - max(0, z - 15) * .22
        roof = 10.5 + 1.0 * math.sin(z / 3.1 + 1) + .9 * noise(x / 1.8, z / 1.8, 8)
        return (math.hypot(x / w, max(0, y) / roof) - 1) * 3.4
    back = lambda x, y, z: max((24.0 + .7 * math.sin(x * 1.1) - (1.6 if abs(x) < 1.9 else 0) * 0 - z) * .8, (y - 7.9 - .6 * math.sin(x * 1.2) - .05 * x * x) * .8)
    bank = lambda x, y, z: max((y - .28 - .2 * noise(x, z, 4)) * .85, (3.5 + .6 * math.sin(z / 1.5) + .5 * noise(z, 2, 3) - max(0, 9 - z) * .12 - (x if x > 0 else -x * 1.12)) * .8)
    shape = R3.union(lambda x, y, z: -void(x, y, z) * .5, back, bank)
    top = lambda x, y, z, lit: "white" if noise(x * 1.6, z, 4) > .55 else "r4"
    R3.render(c, shape, ["r0", "r0", "r1", "r2", "r3", "r4"], (2.3, 2.5, 2.3), 6, LIT, .26, top, .62, .28, far=25.5, near=1.6, floor=-.2, shadows=False, ambient=.04)
    for y in range(H):                                            # daylight above the fall
        for x in range(W):
            if c.z[y][x] > 1e8 and y < hz - 14:
                d = math.hypot((x - 120) / 40, (y - 22) / 20) + .10 * (noise(x / 8, y / 6, 3) - .5) + ((x + y) % 2) * .14
                a.set(x, y, "white" if d < .75 else "r4" if d < 1.25 else "r3")

    def fall(s, t, px):
        v = noise(s * 4.2, t * .30, 3)
        if t < .5 + .5 * noise(s * 3, 1, 4):
            return "white"
        if t > 7.6:
            return "white" if v > .4 else "r4"
        return "white" if v > .66 else "r4" if v > .50 else "w2" if v > .30 else "w1"
    c.quad((-1.9, 0, 22.6), (3.8, 0, 0), (0, 8.1, 0), fall, -1.5)
    R3.render(c, R3.union(R3.ball(-2.2, .2, 21.2, .9, 1.5, .8), R3.ball(2.3, .2, 21.0, .8, 1.2, .8), R3.ball(.5, -.1, 20.8, .6, .6, .5)), ["r0", "r0", "r1", "r2", "r3", "r4"], (2, 1.6, 2), 3, LIT, .15, far=26, near=15, shadows=False, ambient=.1)
    for k in range(30):                                           # icicles, long enough to come down into the picture
        z = 6 + 11 * _h(k, 1, 4); x = (k - 14.5) / 14.5 * .60 * z + .5 * (_h(k, 2, 4) - .5)
        y1, ln = 1.0 + .52 * z, z * (.04 + .17 * _h(k, 3, 4) ** 1.6 * (.45 + abs(k - 14.5) / 14.5))
        for q in range(14):
            t = q / 14; w = .030 * z * (1 - t) * (.5 + ln / z * 4)
            c.tube((x, y1 - ln * t, z), (x, y1 - ln * (t + 1 / 14), z), w, w, ["r2", "r3", "white"])
    water(a, c, hz, ("w0", "w1", "w2"), {"white": "r4", "r4": "w2", "w2": "w2"}, .80, 8, wob=.7)
    sx, sy, _ = c.to((0, 0, 22))
    for k in range(260):                                          # spray
        an, r = math.pi * _h(k, 1, 9), 30 * _h(k, 2, 9)
        x, y = int(sx + r * 1.2 * math.cos(an)), int(sy - r * .5 * math.sin(an))
        if (x + y) % 2:
            a.set(x, y, "white" if r < 16 else "r4")
    dim(a, {"white": "r4", "r4": "r3", "r3": "r2", "r2": "r1", "r1": "r0", "r0": "k1", "k1": "k", "w2": "w1", "w1": "w0", "w0": "k1"}, lambda x, y: edges(x, y, 62, 12, 26, 1.6))
    return a


def lost_cave():
    """Every way on looks like the last one. Mist on the floor, and lights that don't stay put."""
    a = Art(dict(k="181420", k1="2c2438", r0="40344c", r1="5c4860", r2="806474", r3="a88c90", r4="ccb4ac", m0="6c7090", m1="98a4bc", m2="c8d8e0", b0="5078b8", b1="80c0e8", white="f0fcff"))
    c = Cam(a, (.3, 1.25, 0), .05, 150, 120, 62)

    def room(x, y, z):
        w = 6.4 + .5 * math.sin(z / 2.0) + .8 * noise(z / 1.5, y / 2, 5)
        roof = 6.2 + .8 * noise(x / 1.6, z / 1.6, 8) + .5 * math.sin(x)
        return max(abs(x) - w + .09 * y * y * .4, y - roof, z - 15.5 - .5 * math.sin(x * 1.1))
    holes = [R3.tunnel(q, 13.0, 1.02, 3.2, 0, 12) for q in (-3.45, .15, 3.75)]
    body = lambda x, y, z: max(-room(x, y, z) * .6, max(-h(x, y, z) for h in holes))
    floor = lambda x, y, z: (y - .10 * noise(x, z, 3)) * .85
    inside = lambda x, y, z: "k" if z > 16.9 and y < 4 else None
    R3.render(c, R3.union(body, floor), ["r0", "r0", "r1", "r2", "r3", "r4"], (2.4, 1.9, 2.4), 7, (-.1, .55, -.75), .26, lambda x, y, z, lit: ("r3" if noise(x * 1.2, z, 4) > .5 else "r2") if y < .5 else None, .7, .28, inside, far=30, near=1.5, floor=-2, shadows=False, ambient=.02)
    for y in range(H):
        for x in range(W):
            if c.z[y][x] > 17.5:
                a.set(x, y, "k")
    f2 = R3.union(*[R3.ball(x, .12, z, r, r * .85, r * .9) for x, z, r in ((-2.0, 9.4, .55), (2.4, 12.2, .55), (1.7, 7.6, .42), (-3.2, 7.2, .7), (3.7, 7.4, .62))])
    R3.render(c, f2, ["r0", "r0", "r1", "r2", "r3", "r4"], (3, 2.6, 3), 3, (-.1, .6, -.75), .1, far=16, near=4, small=0, shadows=False, ambient=.04)
    wisps = [(-1.7, 2.7, 11.0, 3.4), (3.7, 1.7, 15.4, 2.4), (1.9, 3.5, 12.0, 2.6), (-3.9, 1.3, 8.6, 3.0)]
    pts = [c.to(w[:3])[:2] + (w[3],) for w in wisps]
    down = {"r4": "r3", "r3": "r2", "r2": "r1", "r1": "r0", "r0": "k1", "k1": "k"}
    light = lambda x, y: max(0, max(1 - math.hypot((x - px), (y - py) * 1.1) / 46 for px, py, _ in pts))
    dim(a, down, lambda x, y: 1.8 + edges(x, y, 64, 20, 34, 1.5) - 2.2 * light(x, y))
    for y in range(H):                                            # blue on the rock nearest each light
        for x in range(W):
            q = light(x, y)
            if a.get(x, y) in ("r2", "r3", "r4") and q > .52 and BAYER[y % 4][x % 4] / 16 < (q - .52) * 2.6:
                a.set(x, y, {"r2": "b0", "r3": "m1", "r4": "m2"}[a.get(x, y)])
    for y in range(62, H):                                        # mist along the floor
        for x in range(W):
            t = (y - 62) / 50
            v = noise(x / 30 + y * .03, y / 5, 5) * .65 + noise(x / 11, y / 3, 6) * .35 + .16 * math.sin(math.pi * min(1, t * 1.25)) - .1
            q = v - .52 + (BAYER[y % 4][x % 4] / 16 - .5) * .22
            if q > 0 and c.z[y][x] > 3:
                a.set(x, y, "m2" if q > .16 and light(x, y) > .35 else "m1" if q > .07 else "m0")
    for (px, py, r), s in zip(pts, (1, -1, 1, -1)):               # the lights, each with a wandering tail
        for k in range(26):
            t = k / 26
            x, y = px + s * 20 * t ** 1.3, py - 2 + 9 * math.sin(t * 4 + s) * t + 3 * t
            if k % 2 == 0 or t < .4:
                a.fill(a.ell(x, y, max(.5, r * .5 * (1 - t)), max(.5, r * .5 * (1 - t))), "b1" if t < .5 else "b0")
        a.fill({p for p in a.ell(px, py, r * 2.3, r * 2.3) if sum(p) % 2}, "b0"); a.fill(a.ell(px, py, r * 1.35, r * 1.35), "b1"); a.fill(a.ell(px, py, r * .8, r * .8), "white")
    return a


def dotted_hole():
    """Ruin Valley's sealed cave: one hole above another, and the light falling through them."""
    a = Art(dict(k="2c2820", k1="4c4430", r0="6c6040", r1="908454", r2="b4a870", r3="d4c88c", r4="ece4b0", white="fffce0", s0="74706c", s1="9c988c", s2="c8c4b0"))
    c, hz = low(a, (0, 1.1, 0), 0, 150, 120, 14.0)

    def room(x, y, z):
        w = 5.4 + .6 * math.sin(z / 2.2) + 1.0 * noise(z / 1.6, y / 2, 5)
        roof = 7.4 + .5 * noise(x / 1.8, z / 1.8, 8)
        return max((math.hypot(x / w, max(0, y - 3.4) / (roof - 3.4)) - 1) * 3.2, (z - 15.6 - .6 * math.sin(x)) * .9)
    floor = lambda x, y, z: (y - .12 * noise(x, z, 3)) * .85
    R3.render(c, R3.union(lambda x, y, z: -room(x, y, z) * .6, floor), ["r0", "r0", "r1", "r2", "r3", "r4"], (2.6, 1.9, 2.6), 5, (.0, .60, -.70), .24,
              lambda x, y, z, lit: ("r4" if noise(x * 1.2, z, 4) > .5 else "r3") if y < .5 else None, .7, .28, far=30, near=1.5, floor=-2, shadows=False, ambient=.0)
    for k, (h, q) in enumerate(((6.7, 1.75), (10.2, 1.75), (14.2, 1.8), (19, 1.9))):      # the holes, one above the next, cut dead square
        zc = 10.6 * (h - 1.1) / 5.6 - .5 * k; xc = (0, .35, -.35, .2)[k]          # each a little out of line with the last
        for y in range(H):
            for x in range(W):
                d = c.ray(x, y)
                if d[1] < .02:
                    continue
                t = (h - c.pos[1]) / d[1]; wx, wz = d[0] * t - xc, d[2] * t - zc
                m = max(abs(wx), abs(wz))
                if m < q + .22 and (k == 0 or a.get(x, y) == "white"):
                    a.set(x, y, "white" if m < q else ("r4", "r3")[wz > 0 and k % 2] if m > q + .12 or wz > q else "r1")
                elif k and a.get(x, y) == "white":
                    a.set(x, y, "k1" if abs(wx) > q and wx * 1 > 0 else "r1" if abs(wx) > q else "r2" if wz > 0 else "r0")
                if m < q + .22 and k == 0:
                    c.z[y][x] = 60
    down = {"white": "r4", "r4": "r3", "r3": "r2", "r2": "r1", "r1": "r0", "r0": "k1", "k1": "k"}
    tx, ty, _ = c.to((0, 6.7, 10.6)); bx, by, _ = c.to((0, 0, 10.6))
    half = lambda y: 24 + (y - ty) * .30                           # the beam, widening a little on its way down
    beam = lambda x, y: y > ty - 6 and abs(x - tx) < half(y)
    dim(a, down, lambda x, y: 0 if c.z[y][x] == 60 else (0 if math.hypot((x - bx) / 50, (y - by) / 11) < 1 else 1.15 + edges(x, y, 70, 18, 30, 1.5)) - (.9 if beam(x, y) else 0), ("white",))
    up = {"k": "k1", "k1": "r0", "r0": "r1", "r1": "r2", "r2": "r3", "r3": "r4", "r4": "white"}
    for y in range(int(ty), H):
        for x in range(W):
            if y > ty + 9 and abs(x - tx) < half(y) - 2 and y < by + 5:
                e = 1 - abs(x - tx) / half(y)
                if (x + y) % 2 == 0 or e > .6 and BAYER[y % 4][x % 4] < 5:
                    a.set(x, y, up.get(a.get(x, y), a.get(x, y)))
            if math.hypot((x - bx) / 46, (y - by) / 9) < 1 and a.get(x, y)[0] == "r":
                a.set(x, y, "white" if math.hypot((x - bx) / 34, (y - by) / 6) < .9 + .2 * noise(x / 5, y / 2, 3) else "r4")
    # the stone with its dots: C, U, T, as on the door outside
    s = Spot(c, 0, 11.4, -.12)
    L = {"C": (1, 4), "U": (1, 3, 6), "T": (2, 3, 4, 5)}

    def slabface(u, t, px):
        if t > 2.62 - .12 * noise(u * 3, 1, 2) - .9 * max(0, u - 2.7):
            return None
        return "white" if u < .09 or t > 2.46 else "s1" if t < .2 + .5 * noise(u * 1.5, 2, 5) or u > 2.95 else "s2"
    s.poly([(-1.6, 0, -.2), (1.6, 0, -.2), (1.6, 2.7, -.10), (-1.6, 2.7, -.10)], slabface, -2)
    s.poly([(1.6, 0, -.2), (1.6, 0, .4), (1.6, 2.2, .4), (1.6, 2.2, -.12)], lambda u, t, px: "s0", -2)
    for n, ch in enumerate("CUT"):
        for d in L[ch]:
            x, y, _ = c.to(s.p(-1.02 + .86 * n + .34 * ((d - 1) // 3), 1.92 - .42 * ((d - 1) % 3), -.2))
            x, y = round(x), round(y)
            a.rect(x, y, 3, 3, "s0"); a.rect(x, y, 2, 2, "k")
    f2 = R3.union(*[R3.ball(x, .12, z, r, r * .85, r * .9) for x, z, r in ((-3.1, 9.0, .5), (3.4, 10.0, .6), (2.4, 8.0, .28), (-3.9, 11.5, .7), (-1.9, 8.1, .22))])
    R3.render(c, f2, ["k1", "k1", "r0", "r1", "r2", "r3"], (3, 2.6, 3), 3, (.0, .7, -.5), .08, far=16, near=4, small=0, shadows=False)
    for k in range(40):                                           # dust in the beam
        x, y = int(tx + 60 * (_h(k, 1, 3) - .5)), int(ty + 8 + (by - ty) * _h(k, 2, 3))
        if y < H and beam(x, y) and c.z[y][x] > 9.5 + (y > 72) * 4:
            a.set(x, y, "white")
    return a


# ------------------------------------------------------------------ built things
def tanoby_chambers():
    """One of the seven chambers on its islet, from the foot of the steps."""
    a = Art(dict(s1="8cb4ec", s2="c4dcf4", white="fffff4", w0="4c70c4", w1="8cb4ec", b0="8c7850", b1="b8a068", b2="dcc888", b3="f4e8b4", r0="806068", r1="a88480", r2="d0aca0", k="34345c", k1="585c88", g0="7c9058", g1="b0bc74"))
    c, hz = low(a, (-.9, -1.15, -7.2), .045, 318, 120, 8.5)
    a.bands([(0, "s1"), (60, "s2")])
    cumulus(a, 22, 72, 46, 17, ["s2", "white", "white"], 5); cumulus(a, 222, 66, 46, 16, ["s2", "white", "white"], 11)
    rk, LIT = ["r0", "r0", "r1", "r1", "r2", "r2"], (-.62, .55, -.55)
    behind = R3.union(R3.ball(-3.4, 0, 14.0, 3.0, 3.9, 2.4), R3.ball(3.6, 0, 14.4, 2.8, 3.2, 2.4), R3.ball(1.4, 0, 15.4, 3.0, 4.4, 2.4))
    R3.render(c, behind, rk, (2.2, 1.7, 2.2), 5, LIT, .34, lambda x, y, z, lit: "g1" if lit and noise(x, z, 5) > .5 else None, .72, .2, far=30, near=10, ambient=.08)
    bank = lambda x: 5.6 + .25 * math.sin(x * 1.5 + 1) + max(0, abs(x) - 3.7) * 1.9
    R3.render(c, R3.wall(bank, lambda x, z: 0.0), ["b0", "b0", "b1", "b1", "b2", "b3"], (1.7, 1.0, 1.7), 4, LIT, .14, lambda x, y, z, lit: "b3", .5, .1, far=13, near=5, floor=-5, shadows=False, ambient=.06)
    CX, CZ, RD = .1, 10.2, 2.3
    courses = .34

    def brick(an, h, px, up=0.0):
        row = int((h + up) / courses)
        if (h + up) % courses < max(.045, px * .9) or (an * 2.6 + row % 2 * .5 + 20) % 1 < max(.045, px * 1.1):
            return "b0"
        v = -math.sin(an) * .60 + (_h(int(an * 2.6 + row % 2 * .5 + 20), row, 4) - .5) * .42 + .16 + up * .10
        return "b3" if v > .42 else "b2" if v > .02 else "b1" if v > -.34 else "b0"
    turned(c, CX, CZ, RD, 0, 2.38, brick)
    turned(c, CX, CZ, RD, 2.38, 0, lambda an, h, px: brick(an, h, px, 2.38), 2.2)
    for k in range(7):                                            # grass in the joints
        an = -2.6 + .35 * k
        x, y, z = c.to((CX + RD * .8 * math.cos(an), 2.42, CZ + RD * .7 * math.sin(an)))
        for q in range(5):
            a.line(x + q - 2, y, x + (q - 2) * 2, y - 3 - 3 * _h(k, q, 5), ("g0", "g1")[q % 2])
    s = Spot(c, CX + .05, 7.5, -.06)
    s.poly([(-.86, 0, .25), (.86, 0, .25), (.86, 1.72, .25), (-.86, 1.72, .25)], lambda u, t, px: "k" if t < 1.5 or abs(u - .86) < .6 else "k1", -.6)
    s.poly([(-.86, 0, -.3), (-.86, 0, .25), (-.86, 1.72, .25), (-.86, 1.72, -.3)], lambda u, t, px: "k1", -.6)

    def mark(u, v, m):
        """An eye and a stroke or two, in the manner of the Unown."""
        q = math.hypot(u, v)
        return abs(q - .15) < .032 or q < .05 or (abs(u - (.13 if m % 2 else -.13)) < .03 and .13 < (v if m % 3 else -v) < .30) or (m % 3 == 2 and abs(v + .24) < .03 and abs(u) < .17)
    for sx, m in ((-1.14, 0), (1.14, 4)):                          # carved doorposts
        def post(u, t, px, m=m):
            if u < .05 or t > 1.80:
                return "white"
            for n in range(3):
                if mark(u - .28, t - .36 - .58 * n, m + n):
                    return "b0"
            return "b2" if u > .48 or noise(u * 5, t * 3, m) > .72 else "b3"
        s.box(sx - .28, 0, -.55, sx + .28, 1.86, .3, post, lambda u, t, px: "b2", lambda u, t, px: "b0" if t % .62 < .05 else "b1", lambda *_: "b3")

    def lintel(u, t, px):
        if t > .40:
            return "white"
        if t < .05:
            return "b0"
        return "b0" if abs(u - 1.6) < .9 and mark(((u - 1.6) % .6) - .3, (t - .22) * 1.2, int(u / .6)) else "b3" if noise(u * 3, t * 4, 6) < .66 else "b2"
    s.box(-1.6, 1.86, -.68, 1.6, 2.32, .4, lintel, lambda *_: "b2", lambda *_: "b1", lambda *_: "b3")
    c.box(-1.5, -.1, 6.35, 1.7, .16, 8, lambda u, t, px: "b1", lambda *_: "b1", lambda *_: "b0", lambda *_: "b3")      # the sill
    climb(c, .1, 1.05, 5.75, 9, "b3", "b0", "b1")
    for x, z, h in ((-3.1, 7.0, 1.5), (3.15, 6.7, 1.0)):           # broken pillars
        turned(c, x, z, .30, -.1, lambda an, h=h, x=x: h - .24 * noise(an * 2 + x, 1, 3), lambda an, y, px: "b0" if y % .42 < .05 or an > 1.0 else "b3" if an < -.3 else "b2" if an < .4 else "b1")
    for x, z in ((-4.3, 6.6), (4.4, 7.0), (-2.2, 5.9), (2.3, 5.9)):
        sx, sy, _ = c.to((x, 0, z)); a.tuft(sx, sy, ("g0", "g0", "g1"), 7, 13, 1.2, int(x * 9) + 70, 2)
    water(a, c, 84, ("w0", "w1", "white"), {"r1": "w0", "b1": "w0", "b2": "w1", "b3": "w1"}, .74, 8)
    for y in range(84, H):                                        # foam where the sea meets the sand
        for x in range(1, W - 1):
            if a.get(x, y) in ("w0", "w1") and any(a.get(x + i, y + j) in ("b0", "b1") for i, j in ((1, 0), (-1, 0), (0, -1), (2, 0), (-2, 0))):
                a.set(x, y, "white")
    return a


def script(_made={}):
    """The made-up script of the gateway boards (dev_scripts/gateways/sign_font.txt) as strokes, one unit tall: {letter: (width, strokes)}."""
    if not _made:
        path = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "gateways", "sign_font.txt")
        for part in open(path).read().split("\n:")[1:]:
            name, *rows = part.split()
            on = {(x, y) for y, r in enumerate(rows) for x, q in enumerate(r) if q == "#"}
            at = lambda x, y: (x * .18, 1 - y / 6)
            lines = [at(x, y) + at(x + i, y + j) for x, y in sorted(on) for i, j in ((1, 0), (0, 1), (1, 1), (-1, 1))
                     if (x + i, y + j) in on and not (i and j and ((x + i, y) in on or (x, y + j) in on))]
            _made[name] = (max(x for x, _ in on) * .18, lines)
    return _made


def rocket_warehouse():
    """Five Island's old warehouse: a den for the local punks, sprayed from floor to rafters, with a fire in a drum."""
    a = Art(dict(k="1c1828", k1="343048", g0="4c4c64", g1="707484", g2="989c9c", y0="64443c", y1="98683c", y2="c89850", p="ec5490", b="3cb8d8", l="98d848", r="d0403c", o="f88830", f="fce070", white="f4f4e8"))
    c, hz = low(a, (.2, 1.0, 0), .0, 132, 120, 9.5)
    WX, WY, WZ = 6.4, 6.6, 15.0

    # ---- spray paint, in the units of each wall
    def letters(u, v, word, h=1.0):
        """Sprayed letters of the invented script, u along and v up; 2 = fill, 1 = outline, 0 = nothing."""
        best, x0 = 9, .1 * h
        for n, ch in enumerate(word):
            w, strokes = script()[ch]
            if x0 - h * .2 < u < x0 + (w + .2) * h:
                b = .07 * h * math.sin(n * 2.1)
                for ax, ay, bx, by in strokes:
                    dx, dy, x, y = bx - ax, by - ay, (u - x0) / h - ax, (v - b) / h - ay
                    t = max(0, min(1, (x * dx + y * dy) / (dx * dx + dy * dy)))
                    best = min(best, math.hypot(x - dx * t, y - dy * t))
            x0 += (w + .27) * h
        return 2 if best < .082 else 1 if best < .15 else 0

    def emblem(u, v):
        """Team Rocket's R: a badge, so it stays one."""
        near = lambda ax, ay, bx, by: math.hypot(u - ax - (bx - ax) * (q := max(0, min(1, ((u - ax) * (bx - ax) + (v - ay) * (by - ay)) / ((bx - ax) ** 2 + (by - ay) ** 2)))), v - ay - (by - ay) * q)
        return min(near(*q) for q in ((.06, 0, .06, 1), (.06, 1, .56, .95), (.56, .95, .56, .55), (.56, .55, .06, .5), (.23, .5, .62, 0))) < .205

    def skull(u, v):
        """A grinning Koffing with its skull and crossbones; returns a colour."""
        d = math.hypot(u, v) + .05 * math.sin(math.atan2(v, u) * 5 + 1) + .03 * math.sin(math.atan2(v, u) * 9)
        if d > 1.06:
            return "b" if d < 1.22 else None
        if d > .95:
            return "k"
        if math.hypot(abs(u) - .36, v - .26) < .17:
            return "k" if math.hypot(abs(u) - .34, v - .24) < .08 else "white"
        if abs(v + .10 - .32 * u * u) < .10 and abs(u) < .58:
            return "k" if abs(u * 7 % 1) < .22 else "white"
        if math.hypot(u, v + .52) < .15 or abs(abs(u) - abs(v + .52) * 1.6) < .06 and abs(u) < .36:
            return "white"
        if any(math.hypot(u - q, v - w) < .12 for q, w in ((-.68, .46), (.74, .34), (.1, .74), (-.74, -.22), (.70, -.36))):
            return "r"
        return "p" if u + v * .8 > -.75 else "r"

    def drips(u, v, seed, top):
        return v < top and v > top - 1.1 * _h(int(u * 6), 1, seed) and u * 6 % 1 < .30 and _h(int(u * 6), 2, seed) > .45

    def scrawl(u, v, seed):
        """Quick loops of one colour."""
        for k in range(6):
            q = v - (.3 + .42 * k + .22 * math.sin(u * (4 + k) + seed * 2 + k) + .12 * math.sin(u * 11 + k))
            x0 = 4.2 * _h(k, seed, 3)
            if abs(q) < .060 and x0 < u % 6 < x0 + 1.7:
                return ("l", "p", "b", "r", "white")[(k + seed + int(u / 6)) % 5]
        return None

    def back(s, t, px):
        u = s - WX
        if 4.6 < t < 5.9 and abs(u) < 5.4 and (u + .1) % 1.9 < 1.5:      # high windows, half of them out
            n = int((u + 9.6) // 1.9)
            if (u + .1) % .5 < .06 or abs(t - 5.25) < .04:
                return "k1"
            crack = abs((u % 1.9) - .7 + .5 * math.sin(t * 5)) < .26 and n % 2
            return "k" if crack else "g2" if (u + t) % 1.6 < .5 else "g1"
        if abs(u - 1.0) < 2.4 and t < 4.4:                        # the roller door, with the biggest piece on it
            if abs(u - 1.0) > 2.25 or t > 4.25:
                return "k1"
            v = skull((u - 1.0) / 1.5, (t - 2.35) / 1.5)
            if v:
                return v
            return "g0" if t % .34 < .07 else "g2" if t % .34 > .24 else "g1"
        m = letters(u + 6.0, t - 2.55, "nahe", 1.25)
        if m:
            return "k" if m == 1 else "l" if t < 3.3 else "f"
        m = letters(u - 3.6, t - 2.95, "sof", 1.15)
        if m:
            return "k" if m == 1 else "r" if t < 3.45 else "o"
        m = letters(u + 5.6, t - .9, "tuk", 1.1) or letters(u - 3.7, t - .7, "dle", .95)
        if m:
            return "k" if m == 1 else "b" if u < 0 else "l"
        if drips(u, t, 4, 2.7):
            return "l" if u < 0 else "r"
        return scrawl(u + 6, t - .1, 2) if t < 2.1 and scrawl(u + 6, t - .1, 2) else "g0" if noise(u * 1.2, t * 1.2, 4) > .42 else "k1"
    c.quad((-WX, 0, WZ), (2 * WX, 0, 0), (0, WY, 0), back)

    def wall(side):
        def p(s, t, px):
            z = WZ - s if side < 0 else s + .3
            if z % 3.4 < .34:                                     # steel posts
                return "g1" if z % 3.4 < .12 else "k1"
            if side < 0:
                q = math.hypot(z - 8.4, t - 2.4)                  # the Rocket R, sprayed out and crowned
                if abs(z - 8.4) < 1.5 and abs(t - 2.5) < 1.5:
                    if abs((z - 8.4) - (t - 2.5)) < .20 or abs((z - 8.4) + (t - 2.5)) < .20:
                        return "l"
                    if emblem((z - 7.85) / 1.8, (t - 1.55) / 1.8):
                        return "r"
                m = letters(z - 10.4, t - 1.4, "skur", 1.3) if z > 10 else 0
                if m:
                    return "k" if m == 1 else "b"
                m = letters(z - 3.1, t - 1.6, "vat", 1.5)
            else:
                m = letters(8.9 - z, t - 1.4, "hats", 1.7)
                if m:
                    return "k" if m == 1 else "p" if t < 2.1 else "o"
                m = letters(14.4 - z, t - 1.5, "med", 1.5)
            if m:
                return "white" if m == 1 else "b" if side > 0 else "p"
            m = letters(z - 10.0, t - 3.5, "heka", 1.3) if side < 0 else letters(14.2 - z, t - 3.5, "funk", 1.35) or letters(8.3 - z, t - 3.7, "kl", 1.6)
            if m:
                return "k1" if m == 1 else ("f" if t < 4.2 else "o") if side < 0 else ("l" if t < 4.2 else "f")
            if drips(z, t, 7, 1.5):
                return "p" if side > 0 else "b"
            k = scrawl(z, t - .2 if t < 2 else t - 3.4, 5 + side)
            return k or ("g0" if noise(z * 1.2, t * 1.2, 4 + side) > .40 else "k1")
        return p
    c.quad((-WX, 0, WZ), (0, 0, -WZ + .3), (0, WY, 0), wall(-1)); c.quad((WX, 0, .3), (0, 0, WZ), (0, WY, 0), wall(1))
    c.quad((-WX, WY, .3), (2 * WX, 0, 0), (0, 0, WZ), lambda s, t, px: "g0" if t % 3.4 < .3 else "k1" if s % 1.6 < .2 else "k")

    def floor(x, z, px):
        n = noise(x * 1.1, z * .8, 3)
        for sx, sz, k in ((2.2, 8.6, "p"), (.3, 8.0, "l"), (-.2, 10.8, "b"), (3.2, 6.8, "b"), (-2.6, 6.7, "l")):      # splashes and an overspray or two
            q = math.hypot(x - sx, (z - sz) * .8) + .34 * (noise(x * 5, z * 5, 7) - .5)
            if q < .26 or (q < .62 and noise(x * 9, z * 7, 8) > .74):
                return k
        if x % 1.6 < px or z % 1.6 < px * 2.5:
            return "k1"
        return "g1" if n > .62 else "g0"
    c.ground(0, floor, 40)

    def carton(x, z, w, h, d, y=0.0, tag=None, turn=0.0):
        b = Spot(c, x, z, turn, y)

        def f(u, t, px):
            m = letters(u - w * .16, t - h * .20, tag, h * .64) if tag else 0
            if m:
                return "k" if m == 1 else "p"
            if abs(u - w / 2) < .07:
                return "y2"
            return "y0" if t < .06 or u < .05 else "y1"
        b.box(0, 0, 0, w, h, d, f, lambda u, t, px: "y0", lambda u, t, px: "y0", lambda u, t, px: "y2")
    for q in ((-6.0, 11.6, 1.5, 1.4, 1.4), (-4.4, 12.4, 1.3, 1.2, 1.2), (-5.7, 11.8, 1.3, 1.2, 1.2, 1.4), (4.2, 12.2, 1.4, 1.3, 1.3), (4.6, 12.4, 1.1, 1.0, 1.0, 1.3)):
        carton(*q)
    carton(-5.9, 8.3, 1.4, .55, 1.1); carton(3.0, 8.2, 1.4, .55, 1.0, 0, None, -.1); carton(5.2, 8.9, 1.2, 1.1, 1.1, 0, "v")

    # the fire in its drum
    FX, FZ = -2.5, 8.8
    turned(c, FX, FZ, .46, 0, 1.15, lambda an, y, px: "f" if abs(y - .52) < .13 and an * 2.6 % 1 < .5 and abs(an) < .9 else "y0" if abs(an) > 1.15 else "k" if abs(y - .26) < .04 or abs(y - .82) < .04 else "r" if an < .1 else "y0")
    fx, fy, fz = c.to((FX, 1.15, FZ))

    def punk(x, z, pose, hair, face=1):
        """Somebody against the light: a black shape with a warm edge on the fire's side and a dyed mohawk."""
        sx, sy, d = c.to((x, 0, z)); u = c.f / d
        P = lambda *q: [(sx + face * a0 * u, sy - b0 * u) for a0, b0 in q]
        low_ = .0 if pose == "stand" else -.42
        m = set()
        hy = 1.62 + low_ + (-.06 if pose == "stand" else .0)
        m |= a.ell(sx + face * .03 * u, sy - hy * u, .135 * u, .16 * u)                             # head
        m |= a.mask(P((-.24, 1.38 + low_), (.22, 1.38 + low_), (.19, .78 + low_), (-.19, .78 + low_)))      # jacket
        m |= a.mask(P((-.07, 1.5 + low_), (.08, 1.5 + low_), (.08, 1.36 + low_), (-.07, 1.36 + low_)))
        if pose == "stand":
            m |= a.mask(P((-.19, .80), (.0, .80), (-.06, .0), (-.22, .0))) | a.mask(P((.0, .80), (.19, .80), (.25, .0), (.09, .0))) | a.mask(P((.09, .07), (.33, .07), (.33, .0), (.09, .0)))
            m |= a.mask(P((.16, 1.36), (.24, 1.30), (.46, 1.02), (.40, .95))) | a.mask(P((.40, .95), (.46, 1.02), (.60, 1.16), (.54, 1.22)))      # a hand out to the fire
            m |= a.mask(P((-.24, 1.36), (-.15, 1.36), (-.24, .80), (-.33, .82)))
        else:
            m |= a.mask(P((-.19, .40), (-.15, .22), (.46, .26), (.46, .44), (.1, .50))) | a.mask(P((.32, .42), (.46, .42), (.44, .0), (.30, .0))) | a.mask(P((.30, .07), (.56, .07), (.56, .0), (.30, .0)))      # sitting, knees up
            m |= a.mask(P((.10, .94), (.20, .90), (.42, .50), (.32, .46))) | a.mask(P((-.22, .94), (-.14, .94), (-.26, .46), (-.36, .48)))
        a.fill(m, "k")
        side = 1 if fx > sx else -1
        for p in m:
            if (p[0] + side, p[1]) not in m and _h(p[0], p[1], 3) > .12:
                a.set(*p, "o")
        for k in range(6):                                        # the mohawk
            an = math.pi * (.12 + .15 * k); r0 = .13 * u
            x0, y0 = sx + face * .03 * u + math.cos(an) * r0, sy - hy * u - math.sin(an) * r0 * 1.15
            a.line(x0, y0, x0 + math.cos(an) * .13 * u, y0 - math.sin(an) * .17 * u, hair, 2)
        return m
    punk(-4.0, 9.0, "stand", "p", 1); punk(-1.0, 9.1, "stand", "l", -1); punk(-5.1, 8.0, "sit", "b", 1); punk(3.5, 7.9, "sit", "f", -1); punk(4.9, 9.4, "stand", "b", -1)
    hot = {"k": "k1", "k1": "g0", "g0": "g1", "y0": "y1", "y1": "y2", "g1": "y1"}
    down = {"white": "g2", "g2": "g1", "g1": "g0", "g0": "k1", "k1": "k", "y2": "y1", "y1": "y0", "y0": "k1", "f": "o", "o": "r"}
    dist = lambda x, y: math.hypot((x - fx) / 1.35, (y - fy) * (1.5 if y > fy + 12 else 1))
    for y in range(int(fy) + 14, H):                              # firelight on the floor
        for x in range(W):
            if dist(x, y) < 40 and BAYER[y % 4][x % 4] / 16 < 1.1 - dist(x, y) / 36:
                k = a.get(x, y); a.set(x, y, {"g0": "y1", "g1": "y2", "k1": "y0"}.get(k, k))
    dim(a, down, lambda x, y: edges(x, y, 50, 18, 20, 1.25) + min(.8, max(0, dist(x, y) - 70) / 70))
    for k in range(44):                                           # the flames
        t = _h(k, 1, 6); w = 9 * (1 - t) ** .8
        x, y = fx + (_h(k, 2, 6) - .5) * 2 * w + 2 * math.sin(t * 6), fy - 22 * t + 1
        a.fill(a.ell(x, y, 2.6 * (1 - t) + .6, 3.6 * (1 - t) + .8), "r" if t > .78 else "o")
    for k in range(26):
        t = _h(k, 4, 6); x, y = fx + (_h(k, 5, 6) - .5) * 9 * (1 - t), fy - 12 * t
        a.fill(a.ell(x, y, 1.9 * (1 - t) + .5, 2.8 * (1 - t) + .6), "f" if k % 4 else "white")
    for k in range(16):                                           # sparks
        a.set(fx + 34 * (_h(k, 1, 12) - .5), fy - 14 - 38 * _h(k, 2, 12), "f" if k % 2 else "o")
    for x, z, k in ((.6, 6.9, "l"), (.95, 7.1, "p"), (-3.3, 6.9, "b")):      # dropped spray cans
        sx, sy, d = c.to((x, 0, z)); a.rect(sx, sy - 5, 3, 5, k); a.rect(sx, sy - 6, 3, 1, "white"); a.set(sx + 1, sy - 7, "g2")
    return a


PLACES = [("mt_ember", "Mt. Ember"), ("berry_forest", "Berry Forest"), ("pattern_bush", "Pattern Bush"), ("icefall_cave", "Icefall Cave"), ("lost_cave", "Lost Cave"), ("dotted_hole", "Dotted Hole"),
          ("tanoby_chambers", "Tanoby Chambers"), ("rocket_warehouse", "Rocket Warehouse")]
