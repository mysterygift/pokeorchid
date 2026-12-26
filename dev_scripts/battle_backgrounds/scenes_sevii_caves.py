"""Sevii's caves: the Lost Cave off Five Island, Magma Pass under Mt. Ember, and Navel Rock (inside, and the
summit where Faba's people took their readings).

Each is drawn from its finished map (data/maps/...) and the approved map preview of the place
(dev_scripts/map_previews/mockups/sevii/magma_pass.png, sevii_old/lost_cave.png, special/navel_rock.png), and
kept apart from the other caves: the Lost Cave is dark slate with mist on the floor and cold lights, the same
doorway again and again; Magma Pass is dark red rock round a lava lake, with a lava fall; Navel Rock is a tall
narrow corridor of pale khaki stone meeting a cross passage, light falling down the shaft to the top. No Lugia or Ho-Oh:
the nests are empty. All four maps are underground (map type), so none has a night.
"""
import math

import bbkit as B
from bbkit import BArt, H, W, _h, noise, sx
import rock3d as R3
from scenes_v2 import cumulus
from world import fbm

BAYER = ((0, 8, 2, 10), (12, 4, 14, 6), (3, 11, 1, 9), (15, 7, 13, 5))


class SameNight(dict):
    """Underground: the night colour of every name is its finished day colour, so the packing and the stats see
    one colour per name, as install.py does when the night picture is the day one."""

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


def off_pads(pe, pp, spots, grow=.3):
    return [s for s in spots if not (pe.inside(s[0], s[1], grow) or pp.inside(s[0], s[1], grow))]


def rocks(c, spots, ramp, seed=3, light=(-.6, .6, -.5), small=0.0, squash=.8):
    """Loose boulders: (x, z, radius)."""
    if not spots:
        return
    z0, z1 = min(z - r for _, z, r in spots), max(z + r for _, z, r in spots)
    f = R3.union(*[R3.ball(x, .15 * r, z, r * 1.1, r * (squash + .15 * _h(i, 1, seed)), r * .9) for i, (x, z, r) in enumerate(spots)])
    R3.render(c, f, ramp, (3.2, 2.6, 3.2), seed, light, .1, far=z1 + 3, near=max(1.5, z0 - 1), small=small, ambient=.04, shadows=False)


def keep_pads(a):
    return {q: a.get(*q) for m in a.pads.values() for q in m}


def put_back(a, keep):
    for q, k in keep.items():
        a.set(*q, k)


def grain(x, y, s=31):
    """A dither threshold in 0-1 that clumps a little, so a dithered edge reads as grain rather than a checker."""
    return .80 * noise(x / 2.3, y / 2.0, s) + .20 * (BAYER[y % 4][x % 4] + .5) / 16


def dim(a, down, f, skip=(), keep=()):
    """Dither the picture darker: f(x, y) is how many steps down the ramps in `down`."""
    for y in range(H):
        for x in range(W):
            k = a.get(x, y)
            if k in skip or (x, y) in keep:
                continue
            for _ in range(max(0, int(f(x, y) + grain(x, y)))):
                k = down.get(k, k)
            a.set(x, y, k)


def rim(x, y, side=58, head=26, foot=0, amount=1.0, seed=6):
    """How far into the shadow at the picture's edges (the visible ones: the 16 px margins count as edge)."""
    vx = min(x - B.MARGIN, B.MARGIN + B.VIS_W - 1 - x)
    v = max(0, 1 - vx / side) ** 1.5 + .7 * max(0, 1 - y / head) ** 1.4
    if foot:
        v += .8 * max(0, 1 - (H - 1 - y) / foot) ** 1.6
    return amount * v + .35 * (noise(x / 14, y / 11, seed) - .5)


# ------------------------------------------------------------------ the Lost Cave
def lost_cave():
    """The Lost Cave, the maze off Five Island where the lights wander: dark slate rock, mist lying on the
    floor, three doorways in the back wall that all look the same, and cold blue lights drifting round them.
    Maps: FiveIsland_LostCave_Entrance and Room1-14."""
    a = BArt(dict(k="1e1a2a", k1="322c40", r0="483e56", r1="5e5270", r2="786a88", r3="9888a4",
                  f0="4c465c", f1="5c566e", f2="6e6884", f3="847e98",
                  m0="646a88", m1="7e88a6", m2="a8b4cc",
                  b0="5480c0", b1="8cc4ec", white="f0fcff"))
    HZ = 34
    c = B.cam(a, 2.0, HZ, 140)
    pe, pp = B.pads(c)
    BZ = 33.0
    doors = [(4.2, BZ), (12.4, BZ - .2), (21.2, BZ + .2)]          # just right of the healthbox, behind the enemy, past it

    def room(x, y, z):
        n = noise(x * .7 + z * .4, y * .8 + z * .3, 5)
        w = 23.5 + .8 * math.sin(z / 2.3) - .08 * max(0, z - 20)
        side = max(x - 6.0 - w, -w - x + 6.0)
        roof = y - 7.6 - .9 * noise(x / 2.2, z / 2.2, 8) + .007 * (x - 6) ** 2
        back = z - BZ - .5 * math.sin(x * .7) - .4 * (n - .5)
        inner = max(side + .5 * (n - .5), roof, back)
        for dx, dz in doors:                                      # three arched doorways, the same size and shape
            q = max(math.hypot((x - dx) / 1.9, max(0, y - 3.0) / 1.9) - 1, -y, dz - 2.5 - z, z - dz - 9)
            inner = min(inner, q * 1.2)
        return -max(inner, -y) * .6

    def flo(x, y, z, lit):
        if y > .6:
            return None
        if pe.inside(x, z, .05) or pp.inside(x, z, .05):
            return "f2"
        n = fbm(x / 1.5, z / 1.5, 4)
        return "f3" if n > .68 else "f2" if n > .44 else "f1" if lit or n > .28 else "f0"

    def inside(x, y, z):
        return "k" if z > BZ + .8 and y < 5.0 else None
    R3.render(c, room, ["k1", "r0", "r0", "r1", "r2", "r3"], (2.4, 1.9, 2.4), 7, (-.2, .55, -.8), .26, flo, .7, .28, inside,
              far=90, near=1.2, floor=-3, shadows=False, ambient=.06)
    for y in range(H):
        for x in range(W):
            if c.z[y][x] > BZ + 3:
                a.set(x, y, "k")
    spots = off_pads(pe, pp, [(-11.5, 13, .8), (-9.4, 26, .7), (16.5, 13.5, .7), (11.5, 28.5, .6), (-4.0, 30.5, .5),
                              (-7.2, 6.5, .7), (-8.2, 7.4, .45), (9.0, 5.6, .6), (25.5, 22, .9), (-17, 19, 1.0)], .25)
    rocks(c, spots, ["k1", "r0", "r0", "r1", "r2", "r3"], 4, (-.2, .6, -.7))
    B.draw_pads(a, c, ("k1", "f1", "f2", "f3", "m1"))
    B.pad_rims(a, "k1", "f0")
    keep = keep_pads(a)

    # the lights, one before each doorway, and the blue they throw on the rock
    lights = [(5.8, 4.0, BZ - 3.0), (22.5, 4.6, BZ - 5.0), (-3.6, .9, 12.0)]
    pts = []
    for x, y, z in lights:
        X, Y, Z = c.to((x, y, z))
        pts.append((X, Y, 2.0 + 60 / Z))
    near = lambda x, y: max(0, max(1 - math.hypot(x - px, (y - py) * 1.2) / (r * 9) for px, py, r in pts))
    down = {"r3": "r2", "r2": "r1", "r1": "r0", "r0": "k1", "k1": "k", "f3": "f2", "f2": "f1", "f1": "f0", "f0": "k1"}
    dim(a, down, lambda x, y: rim(x, y, 52, 30, 26, 1.7) - 1.5 * near(x, y), keep=keep)
    blue = {"r1": "b0", "r2": "m1", "r3": "m2", "f3": "m1"}
    for y in range(H):
        for x in range(W):
            q = near(x, y)
            if a.get(x, y) in blue and (x, y) not in keep and q > .5 and grain(x, y, 7) < (q - .5) * 2.2:
                a.set(x, y, blue[a.get(x, y)])
    # mist lying along the floor at the back, thinning towards us, never over the pads
    for y in range(HZ + 2, 100):
        for x in range(W):
            if (x, y) in keep or c.z[y][x] < 3:
                continue
            t = (y - HZ - 2) / 40
            v = noise(x / 34 + y * .03, y / 4.0, 5) * .7 + noise(x / 12, y / 2.6, 6) * .3 + .12 * math.sin(math.pi * min(1, t * 1.4)) - .08 * t
            q = v - .60 + (grain(x, y, 9) - .5) * .12 - .25 * max(0, 1 - t / .22)
            if q > 0:
                a.set(x, y, "m2" if q > .12 and near(x, y) > .3 else "m1" if q > .05 else "m0")
    put_back(a, keep)
    # the lights themselves, each with a wandering tail
    for (px, py, r), s in zip(pts, (1, -1, 1)):
        for k in range(18):
            t = k / 18
            x, y = px + s * 3.2 * r * t ** 1.3, py - 1 + 2.4 * r * math.sin(t * 4 + s) * t + r * t
            if k % 2 == 0 or t < .4:
                a.fill(a.ell(x, y, max(.5, r * .4 * (1 - t)), max(.5, r * .4 * (1 - t))), "b1" if t < .5 else "b0")
        a.fill({p for p in a.ell(px, py, r * 1.5, r * 1.5) if sum(p) % 2}, "b0")
        a.fill(a.ell(px, py, r * .95, r * .95), "b1")
        a.fill(a.ell(px, py, r * .5, r * .5), "white")
    return underground(a, {"f0", "f1", "f2", "f3", "m0", "m1", "m2", "k1"})


# ------------------------------------------------------------------ Magma Pass
def magma_pass():
    """Magma Pass under Mt. Ember: a shelf of ash-dark crust with lava glowing in its cracks, the wide lava lake
    beyond it against a back wall of heaped rock, a tongue of lava running forward on the left, lava pouring down
    the wall on the right, heat haze and sparks, and the shadow dithered in from the edges.
    Maps: MtEmber_MagmaPass and its Depths."""
    a = BArt(dict(k="381c22", k1="4c242a", r0="5c2c30", r1="7a3a36", r2="9a4e40", r3="bc6a4e", r4="d88c62",
                  f0="5c3430", f1="70423a", f2="865446", f3="9c6852",
                  l0="c43818", l1="ec6420", l2="f8a434", l3="fcec9c",
                  m0="9c6c64", m1="c49484"))
    HZ = 20
    c = B.cam(a, 2.4, HZ, 138)
    pe, pp = B.pads(c)
    shore = lambda x: 17.6 + .7 * math.sin(x * .45 + 1) + .5 * noise(x * .8, 1, 5) - .22 * max(0, -x - 6)      # crust ends, lava begins
    tongue = lambda x, z: math.hypot((x + 8.6 + .5 * math.sin(z * .6)) / (1.5 + .10 * (z - 8)), (z - 15) / 7.5) < 1      # lava running forward on the left
    BZ, RW = 44.0, 21.0                                           # the back wall, the right-hand wall

    def shape(x, y, z):
        n = noise(x * .7 + z * .5, y * .7 + z * .3, 7)
        side = max(x - RW - .25 * max(0, z - 30) - .4 * math.sin(z / 2), -34 - x + .1 * z)
        roof = y - 10.5 - 1.2 * noise(x / 2, z / 2, 8)
        back = z - BZ - 1.4 * math.sin(x * .3) - 1.0 * (n - .5)
        inner = max(side + .6 * (n - .5), roof, back)
        lake = z > shore(x) or tongue(x, z)
        floor = y + (1.2 if lake else 0) - .06 * noise(x, z, 3)
        return -max(inner, -floor) * .6

    def flo(x, y, z, lit):
        if y > .6:
            return None
        if pe.inside(x, z, .05) or pp.inside(x, z, .05):
            return "f2"
        n = fbm(x / 2.8, z / 2.8, 4)
        if z > 8.5 and abs(math.sin(x * .55 + z * .35 + 2.0 * noise(x / 3, z / 3, 2))) < .03 + .0015 * z:
            return "l0" if noise(x, z, 6) > .35 else "k1"       # cracks in the crust, glowing
        return "f3" if n > .76 else "f2" if n > .36 else "f1" if lit or n > .18 else "f0"
    R3.render(c, shape, ["k", "k1", "r0", "r1", "r2", "r3"], (3.4, 2.4, 3.4), 8, (-.1, .42, -.75), .3, flo, .7, .3,
              far=90, near=1.2, floor=-.5, shadows=False, ambient=.04, crack=.035)
    # the lava, wherever the rays went down into the lake
    lake = set()
    for y in range(HZ + 1, H):
        for x in range(W):
            if c.z[y][x] < 1e8:
                continue
            d = c.ray(x, y)
            t = (-.6 - c.pos[1]) / d[1]
            wx, wz = c.pos[0] + d[0] * t, d[2] * t
            v = noise(wx * .55 + wz * .10, wz * 1.25, 4) * .62 + noise(wx * 1.5, wz * 2.8, 5) * .38
            v += .14 * math.exp(-((wx - 18) / 4) ** 2 - ((wz - 27) / 4.0) ** 2)
            a.set(x, y, "l3" if v > .80 else "l2" if v > .64 else "l1" if v > .40 else "l0")
            c.z[y][x] = t
            lake.add((x, y))
    for x, y in [q for q in lake if any((q[0] + i, q[1] + j) not in lake for i, j in ((1, 0), (-1, 0), (0, -1), (0, 1)))]:
        a.set(x, y, "l3" if _h(x // 3, y // 2, 4) > .45 else "l2")
    # the lava fall down the right-hand wall, into the lake
    FZ0, FZ1 = 24.0, 31.0

    def fall(s, t, px):
        w = FZ1 - FZ0
        e = min(s, w - s) - .3 * w * (noise(t * 1.2, 5 * (s > w / 2), 4) - .2)
        if e < 0:
            return None
        v = noise(s * 1.6, t * .45, 6)
        if e < .35:
            return "l1" if v > .4 else "l0"
        return "l3" if v > .74 else "l2" if v > .44 else "l1"
    for k in range(2):
        xw = RW - .3 - .2 * k
        c.quad((xw, -1.0, FZ0 + .6 * k), (0, 0, FZ1 - FZ0 - 1.2 * k), (0, 11.0, 0), fall, -.6)
    spots = off_pads(pe, pp, [(-7.4, 8.2, .7), (-6.3, 9.2, .45), (12.5, 15.8, .7), (-3.2, 16.9, .55), (16.0, 13.4, .9), (6.5, 17.2, .45), (-12.5, 19.5, .8)], .3)
    rocks(c, spots, ["k", "k", "k1", "r0", "r1", "r2"], 6, (-.1, .5, -.75))
    B.draw_pads(a, c, ("k1", "f1", "f2", "f3", "r4"))
    B.pad_rims(a, "k", "f0")
    keep = keep_pads(a)
    # the glow: lava light on the rock above and round the lake, then the dark dithered in from the edges
    glow_at = [c.to(p)[:2] + (r,) for p, r in (((-10, 0, 24), 30), ((0, 0, 22), 30), ((9, 0, 24), 30), ((17, 0, 22), 34), ((-8.6, 0, 16), 30),
                                              ((RW, 5, 27.5), 34), ((RW, 0, 27.5), 34))]
    hot = lambda x, y: max(0, max(1 - math.hypot((x - gx) / 1.9, (y - gy) * (1.9 if y < gy else 1.0)) / r for gx, gy, r in glow_at))
    up = {"k": "r0", "r0": "r1", "r1": "r2", "r2": "r3", "r3": "r4", "f0": "f1", "f1": "f2", "f2": "f3", "k1": "r1"}
    for y in range(H):
        for x in range(W):
            k = a.get(x, y)
            q = hot(x, y)
            if k in up and (x, y) not in lake and (x, y) not in keep and q > .3 and grain(x, y, 12) < (q - .3) * 1.7:
                a.set(x, y, up[k])
    down = {"r4": "r3", "r3": "r2", "r2": "r1", "r1": "r0", "r0": "k1", "k1": "k", "f3": "f2", "f2": "f1", "f1": "f0", "f0": "k1",
            "l3": "l2", "l2": "l1", "l1": "l0"}
    dim(a, down, lambda x, y: rim(x, y, 60, 22, 14, 1.55) - 1.5 * hot(x, y), keep=keep)
    # heat haze over the lake in long veils (off the healthbox), and sparks on the hot air
    for y in range(HZ - 12, HZ + 14):
        for x in range(W):
            if (x, y) in keep or (sx(0) < x < sx(134) and y < 46) or c.z[y][x] < 18 or a.get(x, y)[0] == "l":
                continue
            v = noise(x / 30 + y * .05, y / 5.5, 15) * .68 + noise(x / 11, y / 3.2, 16) * .32
            q = (v - .62) * 4.6 * math.sin(math.pi * (y - HZ + 12) / 26)
            if q > .14 + grain(x, y, 14) * .9 and hot(x, y) > .15:
                a.set(x, y, "m1" if hot(x, y) > .4 else "m0")
    for k in range(34):
        x, y = int(sx(136) + 110 * _h(k, 1, 9)), int(3 + 36 * _h(k, 2, 9))
        if (x, y) not in keep and c.z[y][x] > 18:
            a.set(x, y, "l2" if k % 3 else "l3")
    put_back(a, keep)
    return underground(a, {"f0", "f1", "f2", "f3", "k1", "l0"})


# ------------------------------------------------------------------ Navel Rock, inside
def navel_rock():
    """Inside Navel Rock, at the fork: we stand in a tall, narrow corridor of pale khaki stone heaped in rounded
    boulders, where it meets the cross passage. On the right a ladder climbs the shaft to the summit with daylight
    falling down it; on the left a ladder goes down a hole in the floor into the cold dark, towards the bottom.
    Maps: NavelRock_Fork and the ladder rooms."""
    a = BArt(dict(k="36363c", k1="58503e", r0="7c6e46", r1="a08f5c", r2="c0b07a", r3="dccf9e", r4="f0e8c6",
                  f0="b2a26a", f1="c6b682", f2="dacb9a", f3="eadfb6",
                  b0="3c4860", b1="5c6c88",
                  d0="6c5034", d1="9c7448", white="fffcec"))
    HZ = 33
    c = B.cam(a, 1.9, HZ, 140)
    pe, pp = B.pads(c)
    ZJ, BZ = 21.0, 30.0                                           # where the corridor meets the cross passage, and its far wall
    LX, RX = -10.5, 15.0
    SHX, SHZ = 17.2, 27.6                                         # the shaft up to the top
    HX, HZ_ = -5.4, 7.6                                           # the hole down

    def room(x, y, z):
        n = noise(x * .6 + z * .4, y * .6 + z * .3, 9)
        l = LX - .6 * math.sin(z / 2.6) + .5 * (n - .5)
        r = RX + .6 * math.sin(z / 2.3 + 1) + .5 * (n - .5)
        corridor = max(x - r, l - x, z - ZJ - 1.0, y - 12)
        cross = max(z - BZ - .6 * math.sin(x * .5) - .4 * (n - .5), ZJ - 1.5 - z, y - 6.2 - .6 * noise(x / 2, z / 2, 8), abs(x - 3) - 40)
        shaft = max(math.hypot(x - SHX, z - SHZ) - 1.8, 2.0 - y)
        inner = min(corridor, cross, shaft)
        return -max(inner, -y) * .6

    def flo(x, y, z, lit):
        if y > .6 or y < -.2:
            return None
        if pe.inside(x, z, .05) or pp.inside(x, z, .05):
            return "f2"
        n = fbm(x / 2.5, z / 2.5, 4)
        return "f3" if n > .66 else "f2" if n > .40 else "f1" if lit or n > .26 else "f0"

    R3.render(c, room, ["k1", "r0", "r1", "r2", "r2", "r3"], (3.0, 2.6, 3.0), 5, (-.35, .6, -.7), .3, flo, .7, .3,
              far=90, near=1.2, floor=-3, shadows=False, ambient=.12, crack=.045)
    # the hole down, cut into the floor: dark, with its far side lit a little
    for y in range(HZ + 1, H):
        for x in range(W):
            d = c.ray(x, y)
            t = -c.pos[1] / d[1]
            wx, wz = c.pos[0] + d[0] * t, d[2] * t
            q = math.hypot((wx - HX) / 1.3, (wz - HZ_) / 1.15) + .08 * (noise(wx * 3, wz * 3, 4) - .5)
            if c.z[y][x] < .85 * t:
                continue
            if q < 1:
                a.set(x, y, "r0" if wz > HZ_ + .35 and q > .62 else "k1" if wz > HZ_ and q > .5 else "k")
                c.z[y][x] = 1e9
            elif q < 1.14:
                a.set(x, y, "f0" if wz < HZ_ else "k1")
    # the cross passage runs off into the dark at both ends
    for y in range(H):
        for x in range(W):
            if c.z[y][x] > 60:
                a.set(x, y, "k")
    # the ladder up the shaft
    lx, lz = SHX - .1, SHZ + 1.4
    for s_ in (-.5, .5):
        c.tube((lx + s_, 0, lz), (lx + s_, 9.0, lz + .25), .09, .09, ["d0", "d0", "d1"])
    for k in range(1, 17):
        y = k * .55
        c.tube((lx - .5, y, lz + y * .028), (lx + .5, y, lz + y * .028), .06, .06, ["d0", "d1", "d1"])
    # the ladder's top showing out of the hole
    for s_ in (-.42, .42):
        c.tube((HX + s_, -2.0, HZ_ + .55), (HX + s_, .75, HZ_ + .7), .07, .07, ["d0", "d0", "d1"])
    for k in range(4):
        y = -1.4 + k * .5
        c.tube((HX - .42, y, HZ_ + .6 + y * .05), (HX + .42, y, HZ_ + .6 + y * .05), .05, .05, ["d0", "d1", "d1"])
    # daylight down the shaft
    top = c.to((SHX, 9, SHZ))
    foot = c.to((SHX, 0, SHZ))
    up = {"k": "k1", "k1": "r0", "r0": "r1", "r1": "r2", "r2": "r3", "r3": "r4", "r4": "white", "f0": "f1", "f1": "f2", "f2": "f3", "f3": "white", "d0": "d1"}
    hw0 = 1.8 * c.f / foot[2]
    for y in range(0, int(foot[1]) + 1):
        for x in range(int(foot[0] - hw0) - 1, int(foot[0] + hw0) + 2):
            e = 1 - abs(x - foot[0]) / hw0
            if 0 <= x < W and e > 0 and c.z[y][x] > foot[2] - 2 and a.get(x, y) in up:
                if e > .35 or grain(x, y, 17) < e * 2.6:
                    a.set(x, y, up[a.get(x, y)])
                if e > .55 and a.get(x, y) in up and a.get(x, y)[0] != "d":
                    a.set(x, y, up[a.get(x, y)])
    for p in a.ell(foot[0], foot[1] + 1, hw0 * 1.8, 3.2):
        if a.get(*p) in ("f0", "f1", "f2", "f3") and grain(p[0], p[1], 18) > .35:
            a.set(*p, up[a.get(*p)])
    spots = off_pads(pe, pp, [(-8.6, 18, .8), (12.6, 11.5, .7), (13.6, 19.5, .8), (-9.2, 12.0, .6), (2.0, 29.0, .5), (8.6, 29.2, .6)], .25)
    rocks(c, spots, ["k1", "r0", "r1", "r2", "r3", "r4"], 5, (-.35, .6, -.7))
    B.draw_pads(a, c, ("r0", "f1", "f2", "f3", "r4"))
    B.pad_rims(a, "r0", "f0")
    keep = keep_pads(a)
    # the cold from below: the rock round the hole goes blue-grey, and the near walls fall into shadow
    hx, hy, _ = c.to((HX, 0, HZ_))
    cold = {"f0": "b1", "f1": "b1", "r0": "b0", "r1": "b1", "k1": "b0"}
    for p in a.ell(hx, hy, 30, 9):
        if a.get(*p) in cold and grain(p[0], p[1], 19) > .3 + .7 * math.hypot((p[0] - hx) / 30, (p[1] - hy) / 9):
            a.set(*p, cold[a.get(*p)])
    down = {"white": "r4", "r4": "r3", "r3": "r2", "r2": "r1", "r1": "r0", "r0": "k1", "k1": "k", "f3": "f2", "f2": "f1", "f1": "f0", "f0": "k1"}
    dim(a, down, lambda x, y: rim(x, y, 62, 18, 0, 1.6) + (.5 if c.z[y][x] < 22 and y < HZ + 6 else 0) - (1.6 if abs(x - foot[0]) < hw0 * 1.4 else 0),
        skip=("white",), keep=keep)
    put_back(a, keep)
    for k in range(18):                                           # motes in the light
        y = int(top[1] + (foot[1] - top[1]) * _h(k, 1, 13))
        x = int(foot[0] + hw0 * 1.6 * (_h(k, 2, 13) - .5))
        if 0 <= y < H and a.get(x, y) not in ("white", None) and c.z[y][x] > 20:
            a.set(x, y, "white")
    return underground(a, {"f0", "f1", "f2", "f3", "white", "b1"})


# ------------------------------------------------------------------ Navel Rock, the summit
def navel_rock_top():
    """The top of Navel Rock, where Faba's two took their readings: the pale sandy summit we stand on, edged
    with rounded stones, the knoll with the stair up to the empty nest behind the enemy, the olive terraces
    dropping away on the left through a ring of cloud, and the sea far below. Map: NavelRock_Top. Underground on
    the map, so no night, but under the open sky."""
    a = BArt(dict(s1="8cc0ec", s2="c4e0f6", white="fffcf4", w0="5c88c8", w1="88b2e8",
                  r0="8a7a48", r1="ae9e62", r2="cec484", r3="e8e0a8", f0="c6ba7e", f1="d8ce96", f2="e8e2b4",
                  g0="4a6430", g1="6e883e", g2="96ae56", c0="a4bcd8", p0="687078", p1="a4acb4"))
    HZ = 30
    a.bands([(0, "s1"), (HZ - 12, "s2")])
    cumulus(a, sx(150), HZ - 13, 30, 6, ["s2", "white", "white"], 5)
    cumulus(a, sx(226), HZ - 9, 22, 5, ["s2", "white", "white"], 9)
    c = B.cam(a, 1.9, HZ, 140)
    pe, pp = B.pads(c)
    SEA = -70.0
    CX = 4.0                                                      # the summit's middle line
    half = lambda z: 7.2 + .6 * math.sin(z / 2.4) + .4 * noise(z / 1.3, 1, 3) - .12 * max(0, z - 14)
    KX, KZ = 9.5, 24.0                                            # the knoll

    def sea(x, z, px):
        v = fbm(x * .02 + z * .004, z * .03, 4)
        return "w1" if v > .52 or px > 8 else "w0"
    c.ground(SEA, sea, 9000)
    for x, z, w, h in ((-2200, 5200, 360, 40), (-700, 7000, 220, 26)):      # other islands on the horizon, left
        X, Y, d = c.to((x, SEA, z))
        hw, hh = w / d * c.f, h / d * c.f
        a.fill({(px, py) for px, py in a.ell(X, Y, hw, hh) if py <= Y}, "c0")

    def hgt(x, z):
        e = abs(x - CX) - half(z)
        if e < 0 and z < 40:
            return 0.0
        e = max(e, 0) + max(0, z - 40) * .5
        q = -1.2 - .16 * e - 1.4 * noise(x / 9, z / 9, 7)       # no steeper than our line of sight, or it would hide itself
        return max(SEA + 2, math.floor(q / 2.2) * 2.2)            # olive terraces stepping down
    f = lambda x, y, z: (y - hgt(x, z)) * .5

    def olive(x, y, z):
        h = hgt(x, z)
        if h > -.1:
            return None
        if y > h - .25:
            v = fbm(x * .2, z * .2, 5)
            return "g2" if v > .62 else "g1"
        return "g1" if _h(int(z * 2), int(y * 3), 2) > .55 else "g0"

    def top(x, y, z, lit):
        if hgt(x, z) < -.1:
            return None
        if pe.inside(x, z, .05) or pp.inside(x, z, .05):
            return "f1"
        n = fbm(x / 1.6, z / 1.6, 4)
        return "f2" if n > .62 else "f1" if lit or n > .3 else "f0"
    R3.render(c, f, ["r0", "r0", "r1", "r2", "r3", "r3"], (1.6, .9, 1.6), 8, (-.6, .62, -.5), .18, top, .7, .3, olive,
              far=600, near=1.0, floor=SEA + 1, shadows=False, ambient=.10)
    # a ring of cloud round the Rock, below us: a bank lying on the sea, its tops just under our eye line
    for x in range(W):
        vx = x - B.MARGIN
        if 140 < vx < 214:
            continue                                              # the knoll stands there
        fade = max(0, min(1, (140 - vx) / 30 if vx < 177 else (vx - 214) / 10))
        top_ = HZ + 2.2 + 2.6 * noise(x / 7.0, 1, 31) + 1.6 * noise(x / 2.6, 2, 32) + 4 * (1 - fade)
        foot_ = HZ + 12 + 5 * noise(x / 15, 3, 33) - 6 * (1 - fade)
        for y in range(int(top_), int(foot_) + 2):
            if c.z[y][x] < 45:
                continue
            u = (y - top_) / max(1, foot_ - top_)
            if u > .82 and grain(x, y, 34) < (u - .82) * 5:
                continue
            a.set(x, y, "white" if u < .22 + .2 * noise(x / 4, y / 2, 35) else "s2" if u < .66 else "c0")
    # the knoll: a heap of the same rounded stone, with a stair cut up its face
    knoll = R3.union(R3.ball(KX, -.5, KZ + 3, 5.5, 5.4, 3.8), R3.ball(KX - 3.6, -.5, KZ + 4.6, 3.4, 3.4, 2.6), R3.ball(KX + 4.4, -.5, KZ + 3.6, 3.0, 4.0, 2.8))
    R3.render(c, knoll, ["r0", "r0", "r1", "r2", "r3", "r3"], (1.7, 1.1, 1.7), 11, (-.6, .62, -.5), .30, top, .75, .3,
              far=60, near=8, floor=-1, shadows=False, ambient=.12)
    for k in range(8):                                            # the stair up to the nest
        y0, z0 = k * .6, KZ - 2.2 + k * .42
        hw = .95 - .02 * k
        c.box(KX - 1.2 - hw, y0 - .1, z0, KX - 1.2 + hw, y0 + .6, z0 + .45, lambda s, t, px: "r1" if t < .22 else "r2", None, None, lambda *_: "r3")
    # rounded stones along the summit's edges
    lip = R3.union(*[R3.ball(CX + sg * (half(z) - .2), .05, z, .7, .5, .65) for z in [2 + 1.3 * k for k in range(24)] for sg in (-1, 1)])
    R3.render(c, lip, ["r0", "r0", "r1", "r2", "r3", "r3"], (.8, .5, .8), 3, (-.6, .62, -.5), .10, top, .75, .3, far=40, near=1, floor=-1, shadows=False, ambient=.12)
    # one of the surveyors' tripods with its box of instruments, left by the knoll
    tx, tz = KX + 3.4, KZ - 3.0
    for dx, dz in ((-.4, -.3), (.4, -.3), (0, .45)):
        c.tube((tx + dx, 0, tz + dz), (tx, 1.4, tz), .05, .05, ["p0", "p0", "p1"])
    c.box(tx - .3, 1.4, tz - .22, tx + .3, 1.8, tz + .22, lambda s, t, px: "p1" if t > .3 else "p0", None, lambda *_: "p0", lambda *_: "p1")
    B.draw_pads(a, c, ("r0", "f0", "f1", "f2", "white"))
    B.pad_rims(a, "r0", "r1")
    return underground(a, {"f0", "f1", "f2"})


PLACES = [("sc_lost_cave", "Lost Cave", lost_cave), ("sc_magma_pass", "Magma Pass", magma_pass),
          ("sc_navel_rock", "Navel Rock (inside)", navel_rock), ("sc_navel_rock_top", "Navel Rock (summit)", navel_rock_top)]

WHERE = dict(sc_lost_cave=["MAPSEC_LOST_CAVE"], sc_magma_pass=["MAPSEC_MAGMA_PASS"], sc_navel_rock=["MAPSEC_NAVEL_ROCK"],
             sc_navel_rock_top=["MAP_NAVEL_ROCK_TOP"])
SAT = dict(sc_lost_cave=.18, sc_magma_pass=.34, sc_navel_rock=.25, sc_navel_rock_top=.24)
