"""More of Tosa: Mt. Batok's open mountainside (the Lower Face, the Upper Face and the Summit), Kantu Cave, the deck of
Matt's ship off Wavebreak, and the four catch gardens of the Battle Garden, each drawn from its finished map.

Same rules as scenes_v1: the floor open where the pads sit (at least 5 px of it above each pad before the first wall,
water or tree; water counts as the end of the floor), the landmark up and to the right round the enemy, quieter than a
map preview. Kantu Cave is underground, so it has no night.

The four gardens share the Battle Garden's pieces (the white wall with its blue-grey tiled coping, the dark moon gate,
the rows of round trees, the sandy path), and each keeps what its own map has: the Meadow its benches, lanterns and
flower beds, the Lotus Pond its lotus, willows and plank bridge, the Rainforest its tall grass, stream and falls, the
Orchid Garden its orchid beds and the orchid arch over the path.
"""
import math

import bbkit as B
from bbkit import BArt, H, W, _h, noise, sx
import rock3d as R3
from persp import blades
from scenes_v2 import cumulus
from world import crystals, fbm, puff, tree, water
from scenes_tosa_more import clearance, night_only, off_pads, stone_lantern
from scenes_tosa_towns import autofit, keep_pads, put_back, willow
from scenes_tosa_routes import arch, dist_poly
from scenes_v1 import falls

SKY = dict(sky="7cbcf0", sk2="b4dcf8", white="ffffff")
GRASS = dict(g0="2c7048", g1="44985c", g2="6cb878", g3="9cd09c")
TREES = dict(l0="2c5c34", l1="3c8a3c", l2="7cbc5c", b0="4c3c34", b1="7c5c48")
SAND = dict(s0="b89c64", s1="d4b46c", s2="e4cc88", s3="f0e2a8")


def pal(*parts, **extra):
    out = {}
    for p in parts:
        out.update(p)
    out.update(extra)
    return out


# ------------------------------------------------------------------ Mt. Batok, outside
def mt_batok_face():
    """High on Mt. Batok's open face, above Faber Town: a grass shelf with the sandy path, the pink-brown ledges stepping up
    on the right with a cave mouth in one of them and stone steps cut into another, the stream falling down the ledges in
    short drops, a few firs, and the lowlands and the sea far below on the left. Maps: data/maps/MtBatok_LowerFace,
    MtBatok_UpperFace and MtBatok_Summit (the same shelves, ledges, falls and paths)."""
    a = BArt(pal(SKY, GRASS, TREES, SAND,
                 r0="6c4854", r1="8c5c5c", r2="a87878", r3="c8988c", r4="e4bcac", k="3c3448",
                 w0="4c78c0", w1="6ca0e0", w2="a4d0f4",
                 m0="8cac98", m1="a4c0a8", m2="b0cce0",
                 st0="a8a8a0", st1="e0e0d8"))
    hz = 30
    a.bands([(0, "sky"), (18, "sk2")])
    cumulus(a, sx(48), 14, 36, 8, ["sk2", "white", "white"], 5)
    cumulus(a, sx(176), 10, 26, 6, ["sk2", "white", "white"], 9)
    c = B.cam(a, 2.4, hz, 150)
    pe, pp = B.pads(c)

    # the lowlands far below on the left: hazy fields running out to the sea at the horizon
    def low(x, z, px):
        if z > 900 + 120 * noise(x / 300, 1, 3):
            return "m2" if noise(x / 40, z / 60, 4) > .62 else "m1"
        return "m1" if fbm(x / 90, z / 70, 7) > .52 else "m0"
    c.ground(-60, low, 3000)
    night_only(a, "lt", "m1", "f0d890")                          # Faber Town's lights far below, only at night
    for k in range(26):
        x, y = int(sx(-4) + 70 * _h(k, 1, 21)), int(hz + 3 + 12 * _h(k, 2, 21) ** 1.6)
        if a.get(x, y) in ("m0", "m1"):
            a.set(x, y, "lt")
    for y in range(H):                                            # it's under everything nearer: forget its depth
        for x in range(W):
            if a.get(x, y) in ("m0", "m1", "m2"):
                c.z[y][x] = 1e9

    # the shelf we stand on: it ends in a drop on the left
    edge = lambda z: -4.5 - .4 * z + 1.0 * math.sin(z / 3.1) + .8 * noise(z / 2, 1, 4)
    path = [(-30, 4), (-6, 9), (6, 14), (11, 20), (12.5, 28)]
    STREAM = lambda x: 27.2 + .9 * math.sin(x / 2.3) + .4 * noise(x / 2, 3, 5)
    SX = 20.5                                                    # where the falls come down

    def shelf(x, z, px):
        if x < edge(z):
            return None
        if x < edge(z) + .35 + px:
            return "r1"                                           # the shelf's lip
        if x < edge(z) + .7 + px:
            return "r3"
        if x > SX - 1.6 and abs(z - STREAM(x)) < 1.0:
            return None                                           # the stream, painted after
        e = dist_poly(x, z, path) + .35 * (noise(z * 1.1, x * .3, 6) - .5)
        if e < 1.4:
            return "s3" if noise(x * 1.6, z * 1.2, 8) > .66 else "s2"
        if e < 1.62 + px * .6:
            return "s1"
        n = fbm(x / 2.6, z / 2.6, 6)
        if z > 40:
            return "g1" if n < .40 else "g2"
        return "g3" if n > .67 else "g1" if n < .25 else "g2"
    c.ground(0, shelf, 200)
    # the ledges above: pink-brown rock, grass on every shelf, rising to the right
    ramp = lambda x, x0, w: max(0, min(1, (x - x0) / w))
    l1 = lambda x: 30.5 + 1.0 * math.sin(x / 2.0) + .5 * noise(x, 2, 2)
    l2 = lambda x: 38.0 + 1.3 * math.sin(x / 2.6 + 1)
    l3 = lambda x: 46.0 + 1.6 * math.sin(x / 3.1 + 2)
    t1 = lambda x, z: 2.2 * ramp(x, -9, 5) + .25 * math.sin(x / 1.7)
    t2 = lambda x, z: 4.8 * ramp(x, -12, 9) + .35 * math.sin(x / 2.1)
    t3 = lambda x, z: 8.4 * ramp(x, -16, 14) + .5 * math.sin(x / 2.6)
    grassy = lambda x, y, z, lit: ("g3" if noise(x * 1.5, z * .9, 5) > .5 else "g2") if lit else "g1"
    ledges = R3.union(R3.wall(l1, t1), R3.wall(l2, t2), R3.wall(l3, t3))
    R3.render(c, lambda x, y, z: max(ledges(x, y, z), (edge(z) - x) * .6), ["r0", "r0", "r1", "r2", "r3", "r4"],
              (2.6, 1.8, 2.6), 4, (-.6, .6, -.5), .3, grassy, .55, .3, far=120, near=10, rows=(0, 64), ambient=.10)
    # the cave mouth in the second ledge and the stone steps up the first, as on the maps
    arch(a, c, 4.5, l2(4.5) - .4, t1(4.5, 0), 1.0, 1.7, "k", "r0")
    stx = 12.5
    for k in range(6):
        y0, z0 = k * t1(stx, 0) / 6, l1(stx) - 1.4 + k * .3
        c.box(stx - 1.0, y0, z0, stx + 1.0, y0 + t1(stx, 0) / 6, z0 + .3,
              lambda s, t, px: "st1" if t > .2 else "st0", None, lambda *_: "st0", lambda *_: "st1")
    # the stream: down the ledges in three short drops, then across the shelf and away to the right
    falls(c, SX + .2, l3(SX) - .8, 2.6, t2(SX, 0) - .1, t3(SX, 0) + .1, 5, ("w0", "w1", "w2"))
    falls(c, SX - .1, l2(SX) - .8, 3.0, t1(SX, 0) - .1, t2(SX, 0) + .1, 3, ("w0", "w1", "w2"))
    falls(c, SX, l1(SX) - .9, 3.4, -.05, t1(SX, 0) + .1, 8, ("w0", "w1", "w2"))

    def stream(x, z, px):
        if x > SX - 1.6 and abs(z - STREAM(x)) < 1.0:
            if abs(z - STREAM(x)) > .78:
                return "r1"
            return "w2" if noise(x * 1.4, z * 3, 4) > .68 else "w1" if noise(x, z * 2, 5) > .35 else "w0"
        return None
    c.ground(-.05, stream, 200)
    # firs on the ledges and along the shelf's back, a few boulders, all off the pads
    for x, z, y, h, sd in ((-6.0, 31.5, None, 3.6, 2), (-10.5, 33.0, None, 3.0, 3), (27.5, 40.0, None, 3.2, 4),
                           (24.0, 47.5, None, 3.4, 5), (-4.0, 47.0, None, 3.0, 6), (-9.0, 23.0, 0, 3.0, 7)):
        if y is None:
            y = t1(x, z) if z < 37 else t2(x, z) if z < 45 else t3(x, z)
        tree(c, x, z, h, ("l0", "l1", "l2"), ("b0", "b0", "b1"), sd, y - .1, "tall")
    spots = [(-6.5, 19.0, .55), (8.0, 25.0, .45), (-2.5, 28.0, .5), (16.0, 17.0, .5)]
    f = R3.union(*[R3.ball(x, .15 * r, z, r * 1.2, r * .85, r) for x, z, r in spots if off_pads(pe, pp, x, z, .3)])
    R3.render(c, f, ["r0", "r0", "r1", "r2", "r3", "r4"], (3, 2.6, 3), 3, (-.6, .6, -.5), .1, far=40, near=3, small=0, ambient=.06, shadows=False)
    B.draw_pads(a, c, ("g0", "g1", "g2", "g3", "g3"))
    B.pad_rims(a, "g0", "g1")
    # tall grass in the near corners, as the maps' beds come up to the path
    blades(a, sx(-10), sx(34), 76, 13, .28, ("g0", "g1", "g2"), 3, 26)
    blades(a, sx(208), sx(252), 108, 15, -.3, ("g0", "g1", "g2"), 5, 26)
    a.glow |= {"lt"}
    a.night.update(sky="1c2c58", sk2="2c4474", white="b4c4e4", w0="1c3060", w1="2c4880", w2="4c6ca4",
                   m0="1c2848", m1="24345c", m2="344874")
    a.wet = {"w0", "w1", "w2"}
    print("  dry floor above pads:", clearance(a, a.wet))
    autofit(a, "tx_mt_batok_face")
    return a


# ------------------------------------------------------------------ Kantu Cave
def kantu_cave():
    """Inside Kantu Cave, under the peak: the pale ice floor with a strip of the glassy sliding ice, the teal melt pool along
    the back with its floating ice, clusters of ice crystals at the sides, the bright blue ice walls and icicles on the roof.
    Maps: data/maps/KantuCave, KantuCave_MeltHall, KantuCave_Galleries and KantuCave_Spring (the same ice and pools)."""
    a = BArt(dict(k="204878", i0="2c64a8", i1="3c88cc", i2="64b0e8", i3="98d4f8", i4="d0f0ff",
                  f0="8cc4e8", f1="a8dcf4", f2="c4ecfa", f3="e4f8ff",
                  q0="2c7c8c", q1="4c9ca4", q2="7cc4c0", white="ffffff"))
    c = B.cam(a, 3.6, 22, 140)
    pe, pp = B.pads(c)
    PZ0, PZ1 = 25.0, 42.5                                         # the melt pool along the back wall
    pool = lambda x, z: PZ0 + .8 * math.sin(x / 2.6) + .5 * noise(x / 2, 1, 4) < z < PZ1 and -14 < x < 22 + 2 * noise(z / 3, 2, 5)

    def shape(x, y, z):
        n = noise(x * .7 + z * .4, y * .8 + z * .3, 7)
        hall = (math.hypot((x - 3.0) / (24.0 - .08 * z), max(0, y - .8) / 6.4) - 1) * 2.4 + .4 * (n - .5)
        back = z - 50.0 - 2.5 * noise(x / 4, 1, 3)
        inner = max(hall, back)
        return -max(inner, .05 * noise(x, z, 3) - y) * .6

    def flo(x, y, z, lit):
        if y > .7:
            return None
        if pool(x, z):
            q = noise(x * .45, z * .7, 6)
            if q > .74:
                return "white" if q > .80 else "f3"                # floes of ice on the water
            return "q2" if noise(x * 1.2, z * 3, 8) > .80 else "q1" if z < PZ1 - 6 else "q0"
        if pool(x, z - .45):
            return "i2"                                           # the pool's icy lip
        if pe.inside(x, z, .05) or pp.inside(x, z, .05):
            return "f2"
        n = fbm(x / 4.5, z / 4.5, 4)
        return "f3" if n > .68 else "f2" if n > .40 else "f1" if lit else "f0"
    dim = {"i4": "i3", "i3": "i2", "i2": "i1", "i1": "i0", "i0": "k", "f3": "f2", "f2": "f1", "f1": "f0"}

    def hz_(col, t, x, y):
        if t > 70:
            return "k"
        if t > 52:
            return dim.get(col, col)
        return col
    R3.render(c, shape, ["i0", "i0", "i1", "i1", "i2", "i3"], (3.4, 2.4, 3.4), 9, (-.45, .5, -.75), .25, flo, .70, .30,
              far=90, near=1.2, floor=-3, shadows=False, ambient=.16, haze=hz_)
    for y in range(H):                                            # the roof fades up into the dark
        for x in range(W):
            e = 10 - 4 * noise(x / 9, 1, 5)
            if y < e and a.get(x, y) in dim and a.get(x, y)[0] == "i":
                a.set(x, y, dim[a.get(x, y)])
    # the frozen fall on the back wall, over the pool, as in the Spring
    FX, FZ, FW = 12.0, 42.0, 7.0

    def frozen(s_, t, px):
        if min(s_, FW - s_) < .16 * FW * noise(t * .7, 5 * (s_ > FW / 2), 3) + .25 * (t / 3) ** 2:
            return None
        if min(s_, FW - s_) < .25 + px:
            return "i1"
        if t < .5 + .3 * noise(s_ * 2, 1, 6):
            return "white"                                        # where it froze into the pool
        v = noise(s_ * 2.2, t * .22, 4)
        return "white" if v > .70 else "i4" if v > .42 else "i3"
    c.quad((FX - FW / 2, -.2, FZ), (FW, 0, 0), (0, 9.0, 0), frozen)
    # ice crystals at the sides and by the pool, off the pads
    for x, z, h, sd in ((-11.5, 15.0, 1.6, 2), (16.5, 12.0, 1.4, 3), (-8.0, 25.5, 1.2, 4), (19.0, 25.0, 1.5, 5), (-17.0, 30.0, 2.0, 6)):
        if off_pads(pe, pp, x, z, .3):
            crystals(c, x, z, h, ("i1", "i2", "i3", "i4"), 6, sd)
    B.draw_pads(a, c, ("i1", "f1", "f2", "f3", "white"))
    B.pad_rims(a, "i1", "f0")
    # icicles hanging from the roof
    for k in range(16):
        x = int(sx(-8) + 256 * (k + .7 * _h(k, 1, 13)) / 16)
        top = int(5 * _h(k, 2, 13))
        if a.get(x, top) not in ("i0", "i1", "k"):
            continue
        ln = 4 + int(6 * _h(k, 3, 13))
        for j in range(ln):
            for dx in range(-1, 2):
                if abs(dx) <= (ln - j) / ln * 1.3:
                    a.set(x + dx, top + j, "i3" if dx < 0 else "i2" if dx == 0 else "i1")
    a.floor_names = {"f0", "f1", "f2", "f3"}
    a.wet = {"q0", "q1", "q2", "white"}
    a.no_night = True
    print("  dry floor above pads:", clearance(a, a.wet))
    autofit(a, "tx_kantu_cave")
    return a


# ------------------------------------------------------------------ Matt's ship
def container(c, x0, y0, z0, L, Hh, D, cols, ends=True):
    """A shipping container lying along x: ribbed sides, a darker frame, the doors' bars on the end we see."""
    dk, lt = cols

    def side(s_, t, px):
        if t < max(.12, px) or t > Hh - max(.12, px) or s_ < max(.12, px) or s_ > L - max(.12, px):
            return dk
        return dk if (s_ % .42) < max(.1, px * .9) and px < .14 else lt

    def end(s_, t, px):
        if t < max(.12, px) or t > Hh - max(.12, px) or s_ < max(.1, px) or s_ > D - max(.1, px):
            return dk
        return dk if abs(s_ - D * .3) < max(.05, px * .6) or abs(s_ - D * .7) < max(.05, px * .6) else lt
    c.box(x0, y0, z0, x0 + L, y0 + Hh, z0 + D, side, end if ends else None, end if ends else None,
          lambda s_, t, px: dk if (s_ % .42) < max(.08, px * .9) and px < .14 else lt)


def matt_ship_deck():
    """On the deck of Matt's container ship at anchor off Wavebreak, in the rain: the red-brown deck under the pads, the
    rail along the far side with the grey sea and the anchorage's ring of rocks beyond, the Marlin Co. containers stacked
    on the right, a yellow crane's leg among them, the white bridge with its window band and the blue funnel behind.
    Map: data/maps/MattShip_Deck (and Route312_Anchorage for the rocks round it)."""
    a = BArt(dict(sky="8c9cb4", sk2="aab6c6", white="e4e8f0",
                  w0="3c5474", w1="587494", w2="88a0b8",
                  d0="744440", d1="985c50", d2="a86a5c", d3="c08474",
                  rl="4c5468", rl2="8c94a8", hl="6c7484",
                  cb0="2c4884", cb1="4468ac", cg0="2c6448", cg1="44885c", cr0="843434", cr1="ac4c48",
                  cy0="a07c30", cy1="c8a448",
                  p0="9ca0ac", p1="c8ccd4", win="38405c", lamp="38405c",
                  fu0="34589c", fu1="5c88c8",
                  k0="5c4c4c", k1="8c7470", rn="c4ccd8"))
    hz = 24
    a.bands([(0, "sky"), (14, "sk2")])
    cumulus(a, sx(36), 16, 60, 8, ["sky", "sk2", "sk2"], 3)      # low rain cloud
    cumulus(a, sx(196), 9, 50, 6, ["sky", "sk2", "sk2"], 8)
    c = B.cam(a, 4.4, hz, 150)
    pe, pp = B.pads(c)
    RZ = 34.0                                                     # the far rail
    rail_z = lambda x: RZ if x > -16 else RZ - (x + 16) ** 2 * .05  # it curves in towards the bow on the left

    # the sea far below the deck, and the ring of small rocks round the anchorage
    c.ground(-8, lambda x, z, px: "w0", 4000)
    for y in range(H):
        for x in range(W):
            if a.get(x, y) == "w0":
                c.z[y][x] = 1e9
    rocks = []
    for k in range(18):
        an = -1.75 + 1.9 * k / 17
        x, z = 190 * math.sin(an) + 20, 190 * math.cos(an) * .5 + 70 + 14 * (_h(k, 2, 7) - .5)
        if z > 45:
            r = 2.6 + 1.8 * _h(k, 1, 7)
            rocks.append(R3.ball(x, -8 + .2 * r, z, r * 1.1, r, r))
    R3.render(c, R3.union(*rocks), ["k0", "k0", "k0", "k1", "k1", "k1"], (3, 2.4, 3), 7, (-.6, .6, -.5), .2,
              far=400, near=30, small=0, ambient=.06, shadows=False, floor=-9, rows=(hz - 4, hz + 10))

    # the deck: long planks along the ship, wet and a little glossy
    def deck_(x, z, px):
        if z > rail_z(x):
            return None
        row = int(z / .6)
        if px < .05 and (z % .6) < max(.05, px * 1.1):
            return "d0"
        q = _h(int((x + 300) / 5.0 + row % 4 * .25), row, 5)
        if q > .86 and px < .08:
            return "d3"
        return "d1" if q < .22 else "d2"
    c.ground(0, deck_, 200)
    # the bulwark and rail along the far side
    xs = [x * .5 for x in range(-60, 121)]                       # off the picture past the bow's curve
    for x0, x1 in zip(xs, xs[1:]):
        z0, z1 = rail_z(x0), rail_z(x1)
        c.quad((x0, 0, z0), (x1 - x0, 0, z1 - z0), (0, .45, 0), lambda s_, t, px: "rl" if t < .12 else "hl")
        c.quad((x0, .45, z0), (x1 - x0, 0, z1 - z0), (0, 0, .2), lambda *_: "rl2")
    for k in range(-20, 41):
        x = k * 1.5
        c.tube((x, .45, rail_z(x)), (x, 1.3, rail_z(x)), .04, .04, ["rl", "rl", "rl2"])
    for y in (.9, 1.3):
        pts = [(x, y, rail_z(x)) for x in xs]
        for p, q in zip(pts, pts[1:]):
            c.tube(p, q, .045, .045, ["rl", "rl2", "rl2"])

    # mooring bollards and a vent on the open deck, off the pads
    for x, z in ((-13.0, 31.0), (-11.6, 31.0)):
        c.cyl(x, z, .32, 0, .7, lambda s_, y, px: "rl2" if s_ < -.2 else "rl", "rl2")
    c.box(-8.0, 0, 31.6, -6.0, 1.0, 32.8, lambda s_, t, px: "rl" if t % .3 < max(.08, px) else "hl", lambda *_: "rl", None, lambda *_: "rl2")

    # the Marlin Co. containers on the right, stepping up away from the rail, and a crane among them
    CL, CH = 3.6, 1.6
    stacks = [(4.0, 35.0, 1, "cb"), (8.0, 35.0, 1, "cg"), (12.0, 35.0, 2, "cb"),
              (3.0, 37.4, 2, "cr"), (7.0, 37.4, 2, "cb"), (11.0, 37.4, 3, "cy"), (15.0, 37.4, 3, "cb"),
              (5.0, 39.8, 3, "cg"), (9.0, 39.8, 3, "cb"), (13.0, 39.8, 3, "cr"), (17.0, 39.8, 3, "cg")]
    order = ["cb", "cg", "cb", "cr", "cy"]
    for x0, z0, n, col in sorted(stacks, key=lambda q: -q[1]):
        for j in range(n):
            k = order[(order.index(col) + j) % len(order)]
            container(c, x0, j * CH, z0, CL - .2, CH, CH, (k + "0", k + "1"))
    for x in (9.6, 20.6):                                         # the crane's lattice legs, behind the stacks
        for dz in (0, 1.4):
            c.tube((x, 0, 43.0 + dz), (x, 11.0, 43.0 + dz), .12, .12, ["cy0", "cy1", "cy1"])
        for k in range(7):
            y = 1.55 * k
            c.tube((x, y, 43.0), (x, y + 1.55, 44.4), .05, .05, ["cy0", "cy1", "cy1"])
    for dz in (0, 1.4):
        c.tube((9.6, 11.0, 43.0 + dz), (20.6, 11.0, 43.0 + dz), .14, .14, ["cy0", "cy1", "cy1"])
    c.box(14.2, 9.6, 42.8, 16.0, 10.9, 44.6, lambda *_: "p1", lambda *_: "p0", None, lambda *_: "white")  # its cab

    # the bridge: a tall white block with its wings and window band, the blue funnel behind it
    BX0, BX1, BZ0, BZ1, BH = 22.0, 28.0, 37.0, 41.0, 8.4

    def front(s_, t, px):
        if BH - 1.4 < t < BH - .4:
            return "win" if (s_ % .9) > .16 else "p0"             # the bridge's windows
        if t < BH - 2.0 and .5 < (t % 1.5) < .95 and (s_ % 1.1) > .6:
            return "lamp" if _h(int(s_ / 1.1), int(t / 1.5), 4) > .55 else "win"   # cabin portholes
        return "p0" if t % 1.5 < max(.1, px) else "white"
    c.box(BX0, 0, BZ0, BX1, BH, BZ1, front, lambda s_, t, px: "p0" if t % 1.5 < max(.1, px) else "p1", None, lambda *_: "p1")
    c.box(BX0 - 1.6, BH - 1.5, BZ0 - .1, BX0, BH - 1.3, BZ0 + 2.0, lambda *_: "p0", lambda *_: "p0", None, lambda *_: "white")
    c.box(BX0 - .2, BH, BZ0 - .2, BX1 + .2, BH + .25, BZ1 + .2, lambda *_: "p0", lambda *_: "p0", None, lambda *_: "white")
    c.tube((BX0 + 2.4, BH + .25, BZ0 + 2), (BX0 + 2.4, BH + 3.0, BZ0 + 2), .06, .06, ["p0", "p1", "white"])   # the mast
    c.tube((BX0 + 1.4, BH + 2.4, BZ0 + 2), (BX0 + 3.4, BH + 2.4, BZ0 + 2), .05, .05, ["p0", "p1", "white"])
    c.cyl(BX1 + 1.6, BZ0 + 2.6, 1.1, 0, BH + 3.4, lambda s_, y, px: "cb0" if y > BH + 2.5 or abs(y - BH - .9) < .3 else
          "fu1" if s_ < -.1 else "fu0")
    B.draw_pads(a, c, ("d0", "d1", "d2", "d3", "d3"))
    B.pad_rims(a, "d0", "d0")
    # the sea: rain-dark, choppy, mirroring a little of the sky
    water(a, c, hz, ("w0", "w1", "w2"), {"sk2": "w1", "white": "w2"}, .80, 5)
    for y in range(hz, hz + 2):
        for x in range(W):
            if a.get(x, y) in ("w0", "w1") and c.z[y][x] > 1e8:
                a.set(x, y, "w2" if (x // 3 + y) % 2 else "w1")
    # the rain: thin slanting streaks, kept off the pads
    keep = keep_pads(a)
    for k in range(70):
        x, y = int(W * _h(k, 1, 31)), int((H + 20) * _h(k, 2, 31)) - 10
        ln = 3 + int(4 * _h(k, 3, 31))
        for i in range(ln):
            q = (x - i // 2, y + i)
            if q not in keep and 0 <= q[1] < H:
                a.set(*q, "rn")
    put_back(a, keep)
    a.glow |= {"lamp"}
    a.night.update(sky="1c2440", sk2="283450", white="98a4c0", w0="14203c", w1="24345c", w2="3c5078",
                   win="e8d080", lamp="f0d890", rn="6c7898")
    a.floor_names = {"d0", "d1", "d2", "d3"}
    a.wet = {"w0", "w1", "w2"}
    print("  dry floor above pads:", clearance(a, a.wet))
    autofit(a, "tx_matt_ship_deck", must=("rl", "rl2"))
    return a


# ------------------------------------------------------------------ the Battle Garden
# Every garden map is 26 x 22 squares inside the same walls: the north wall with the moon gate at x 13, the path
# down the middle (x 12-14), round trees down both sides (x 2 and x 24) and along the south. Each scene stands
# somewhere on its map and looks along a bearing; Garden.w() turns map squares into the camera's world.
GARDEN = dict(SKY, **GRASS, **TREES, **SAND,
              wl="f4f2e8", wl2="d4d2c8", c0="5c6480", c1="8890ac", c2="b4bcd0", gk="2c3048", gk2="444c68",
              k0="6c7088", k1="a8acbc", lamp="ecdca0")


class Garden:
    def __init__(self, a, at, yaw, S=1.6, height=3.0, hz=20, f=150.0):
        self.a, self.S, self.at = a, S, at
        self.c = B.cam(a, height, hz, f, yaw=math.radians(yaw))
        self.pe, self.pp = B.pads(self.c)

    def w(self, mx, my, y=0.0):
        """Map square (mx, my) -> world (x, y, z) for this camera, north into the picture."""
        return ((mx - self.at[0]) * self.S, y, (self.at[1] - my) * self.S)

    def m(self, x, z):
        """World (x, z) -> map square."""
        return self.at[0] + x / self.S, self.at[1] - z / self.S

    def off_pads(self, mx, my, grow=.3):
        x, _, z = self.w(mx, my)
        return off_pads(self.pe, self.pp, x, z, grow)


def garden_ground(g, extra=None, path_x=(12.1, 13.9), cross=None, beds=(), seed=6):
    """Mint grass, the sandy path to the moon gate, beds of tall grass (map rects); extra(mx, my, px) paints first."""
    def p(x, z, px):
        mx, my = g.m(x, z)
        if my < 3.7:
            return None                                           # under the north wall
        if mx < 1 or mx > 25:                                     # outside the side walls: the lawn round the gardens
            return "g1" if fbm(x / 3, z / 3, seed + 5) > .55 else "g2"
        if extra:
            k = extra(mx, my, px)
            if k:
                return k
        on = path_x[0] - .15 * noise(my, 1, seed) < mx < path_x[1] + .15 * noise(my, 2, seed)
        if cross and cross[0] < my < cross[1] and cross[2] < mx < cross[3]:
            on = True
        if on:
            e = min(mx - path_x[0], path_x[1] - mx) if not (cross and cross[0] < my < cross[1]) else min(my - cross[0], cross[1] - my, mx - cross[2], cross[3] - mx)
            if e < .14 + px / g.S:
                return "s1"
            return "s3" if noise(x * 1.6, z * 1.2, seed + 2) > .66 else "s2"
        for bx0, by0, bx1, by1 in beds:
            if bx0 < mx < bx1 and by0 < my < by1 and off_pads(g.pe, g.pp, x, z, .5):
                if px > .12:
                    return "g1" if (int(x / .5) + int(z / .7)) % 3 else "g0"
                row = int(z / .5)
                u, v = (x / .45 + row * .5) % 1, (z / .5) % 1
                if abs(u - .5) < .5 * (1 - v) + .05:
                    return "g2" if v > .55 and u < .5 else "g1"
                return "g0"
        n = fbm(x / 2.6, z / 2.6, seed)
        return "g3" if n > .67 else "g1" if n < .25 else "g2"
    g.c.ground(0, p, 200)


def garden_walls(g, H_=2.6, R=1.45, gate=True):
    """The white walls with their blue-grey tiled coping, and the moon gate in the north wall."""
    c, S = g.c, g.S
    x0, _, zn = g.w(0, 3.7)
    x1 = g.w(26, 3.7)[0]
    gx = g.w(13, 3.7)[0]
    h, r, cy = H_ * S, R * S, R * S * .92

    def north(s_, t, px):
        x = x0 + s_
        d = math.hypot(x - gx, t - cy)
        if gate and d < r:
            if d > r - .3 * S and (x - gx) - (t - cy) > .3 * r:
                return "wl2"                                      # the reveal inside the ring
            return "gk2" if t < .35 * S else "gk"
        if gate and d < r + .22 * S:
            return "c2" if (x - gx) + (t - cy) < -.4 * r else "c1" if (x - gx) + (t - cy) < .4 * r else "c0"
        if t < .18 * S:
            return "wl2"
        return "wl"
    c.quad((x0, 0, zn), (x1 - x0, 0, 0), (0, h, 0), north)
    far_s = g.at[1] + 12                                          # past the camera: the walls run on behind us
    for mx, my0, my1 in ((1.0, 3.7, far_s), (25.0, 3.7, far_s)):  # the side walls, their inner faces
        xa, _, za = g.w(mx, my0)
        _, _, zb = g.w(mx, my1)
        c.quad((xa, 0, za), (0, 0, zb - za), (0, h, 0), lambda s_, t, px: "wl2" if t < .18 * S else "wl")
    # the coping: a little roof of tiles along every wall, its top seen from above
    tile = lambda s_, t, px: "c0" if (s_ % (.32 * S)) < max(.07 * S, px * .9) else "c1"
    for (ax, az), (bx, bz) in ((g.w(0, 3.7)[::2], g.w(26, 3.7)[::2]),):
        c.quad((ax, h - .1 * S, az - .2 * S), (bx - ax, 0, 0), (0, .3 * S, -.05 * S), lambda *_: "c0")
        c.quad((ax, h + .2 * S, az - .25 * S), (bx - ax, 0, 0), (0, .05 * S, .5 * S), tile)
    for mx in (1.0, 25.0):
        xa, _, za = g.w(mx, 3.7)
        _, _, zb = g.w(mx, far_s)
        side = -1 if mx < 13 else 1
        c.quad((xa - side * .25 * S, h + .2 * S, za), (0, 0, zb - za), (side * .5 * S, .05 * S, 0),
               lambda s_, t, px: "c0" if (s_ % (.32 * S)) < max(.07 * S, px * .9) else "c2")
        c.quad((xa - side * .25 * S, h, za), (0, 0, zb - za), (0, .2 * S, 0), lambda *_: "c0")
    return gx, zn


def garden_trees(g, skip=(), beyond=True, seed=9, ramp=("l0", "l1", "l2"), trunk=("b0", "b0", "b1"), shape="tall", south=True, cols=(2.0, 24.0), near=6):
    """The round trees down both sides and along the south, as on every garden map, and the next garden's over the wall."""
    S = g.S
    spots = [(cx, y) for cx in cols for y in range(5, 21, 2)]
    if south:
        spots += [(x, 19.2) for x in (4, 6, 8, 10, 16, 18, 20, 22)]
    for k, (mx, my) in enumerate(spots):
        if (mx, my) in skip or not g.off_pads(mx, my, .35):
            continue
        x, _, z = g.w(mx, my)
        X, _, Z = g.c.to((x, 0, z))
        if g.c.view((x, 0, z))[2] < min(near, 6 if X < sx(4) else near) or not -60 < X < W + 60:
            continue                                              # beside or behind us, out of the picture
        tree(g.c, x, z, 2.6 * S * (.95 + .1 * _h(k, 1, seed)), ramp, trunk, k + seed, 0, shape)
    if beyond:
        for k in range(22):
            mx, my = 1 + 24 * (k + .5 * _h(k, 1, seed + 3)) / 22, -1.5 - 2.5 * _h(k, 2, seed + 3)
            x, _, z = g.w(mx, my)
            tree(g.c, x, z, 3.8 * S * (.9 + .25 * _h(k, 3, seed + 3)), ramp, trunk, 40 + k, 0, "round")


def garden_finish(a, g, name, wet=(), must=(), after=None):
    B.draw_pads(a, g.c, ("g0", "g1", "g2", "g3", "g3"))
    B.pad_rims(a, "g0", "g1")
    if after:
        after()
    if any(a.get(x, y) == "lamp" for y in range(H) for x in range(W)):
        a.glow |= {"lamp"}
        a.night["lamp"] = "ffe8a0"
    a.night.update(sky="1c2c58", sk2="2c4474", white="b4c4e4")
    a.wet = set(wet)
    print("  dry floor above pads:", clearance(a, a.wet))
    autofit(a, name, must=must)
    return a


def flower_clump(g, mx, my, cols, r=.5, seed=3):
    c, S = g.c, g.S
    for i in range(int(14 * r) + 6):
        x, _, z = g.w(mx + r * 2 * (_h(i, 1, seed) - .5), my + r * 1.4 * (_h(i, 2, seed) - .5))
        X, Y, Z = c.to((x, 0, z))
        if Z < 2:
            continue
        sz = min(1.6, max(1.0, .3 * c.f / Z))
        for dx in range(-int(sz), int(sz) + 1):
            c.put(X + dx, Y + 1, Z - .02, "g0")
        for dy in range(int(sz * .8) + 1):
            for dx in range(-int(sz * .7), int(sz * .7) + 1):
                c.put(X + dx, Y - dy, Z - .05, cols[1] if dy == int(sz * .8) and dx <= 0 else cols[0])


def garden_meadow():
    """The Battle Garden's Meadow, the first of the walled gardens: the sandy path and its crossing between beds of tall
    grass, orange flowers at the beds' corners, a wooden bench, the round trees down the sides, and the white wall with the
    dark moon gate on to the next garden up on the right. Map: data/maps/BattleGarden_Meadow."""
    a = BArt(dict(GARDEN, fr="e8784c", fp="fcc8a0"))
    a.bands([(0, "sky"), (12, "sk2")])
    cumulus(a, sx(60), 13, 40, 8, ["sk2", "white", "white"], 5)
    cumulus(a, sx(200), 9, 24, 5, ["sk2", "white", "white"], 2)
    g = Garden(a, (11.5, 24.0), -16, 1.55, 5.0, 18)
    beds = ((3, 4.2, 10, 8.4), (3, 12.6, 10, 17.4), (16, 4.2, 23, 8.4), (16, 12.6, 23, 17.4))
    garden_ground(g, cross=(10.9, 12.6, 8, 18), beds=beds)
    garden_walls(g)
    garden_trees(g)
    for k, (mx, my) in enumerate(((3.6, 7.0), (4.4, 7.8), (3.6, 16.2), (4.6, 17.0), (9.4, 16.8), (9.0, 12.9), (9.6, 7.9),
                                  (16.4, 7.9), (22.2, 7.2), (21.6, 16.4))):
        if g.off_pads(mx, my, .3):
            flower_clump(g, mx, my, ("fr", "fp"), .6, k + 3)
    return garden_finish(a, g, "tx_garden_meadow",
                         after=lambda: blades(a, sx(-10), sx(34), 80, 13, .28, ("g0", "g1", "g2"), 3, 26))   # the near bed's tall grass



def lotus_pond_shape(mx, my):
    """The pond on the Lotus Pond map: a wide basin with bays, as the map draws it."""
    if not (3.6 < mx < 22.2 and 5.4 < my < 13.6):
        return False
    if my > 12.0 and (mx < 5.0 or mx > 20.6):
        return False                                              # the near corners stay bank
    if my < 6.2 and (mx < 6.0 or mx > 19.8):
        return False
    return True


def garden_lotus_pond():
    """The Lotus Pond: the grass bank under the pads, the wide pond beyond it dotted with lotus leaves and pink flowers, the
    willows standing in the water, the plank bridge crossing it on the path, and the moon gate in the white wall beyond, up
    on the right. Map: data/maps/BattleGarden_LotusPond."""
    a = BArt(dict(GARDEN, w0="3c64b4", w1="5c88d4", w2="94bcec", e0="6c5444", d0="a86444", d1="d89060",
                  lp0="4c9450", lp1="80c46c", fl="f0a0b8"))
    a.bands([(0, "sky"), (5, "sk2")])
    g = Garden(a, (12.5, 25.2), -20, 2.0, 5.0, 8)
    c = g.c
    garden_ground(g, extra=lambda mx, my, px: "w0" if lotus_pond_shape(mx, my) else
                  "e0" if lotus_pond_shape(mx, my - .35) or lotus_pond_shape(mx + .3, my) or lotus_pond_shape(mx - .3, my) else None,
                  beds=((3, 4.2, 10, 5.4), (16, 4.2, 23, 5.4), (3, 13.8, 10, 17.4), (16, 13.8, 23, 17.4)))
    for y in range(H):                                            # the pond is painted last, with its reflections
        for x in range(W):
            if a.get(x, y) == "w0":
                c.z[y][x] = 1e9
    garden_walls(g)
    garden_trees(g, south=False)
    # the willows standing in the water
    for k, (mx, my, hh) in enumerate(((5.6, 7.6, 3.2), (8.6, 11.0, 2.6), (20.0, 7.6, 3.2))):
        x, _, z = g.w(mx, my)
        willow(c, x, z, hh * g.S, ("l0", "l1", "l2"), ("b0", "b0", "b1"), 60 + k)
    # the plank bridge on the path, across the pond
    x0, _, z0 = g.w(12.1, 14.6)
    x1, _, z1 = g.w(13.9, 5.0)
    c.box(x0, -.2, z1, x1, .18, z0, lambda s_, t, px: "e0", lambda *_: "e0", lambda *_: "e0",
          lambda s_, t, px: "d0" if (t % (.55 * g.S)) < max(.1 * g.S, px * 1.1) or s_ < px or s_ > (x1 - x0) - px else "d1")
    # lotus leaves and their flowers on the water
    pads_ = []
    for k in range(40):
        mx, my = 4 + 18 * _h(k, 1, 17), 5.8 + 7.6 * _h(k, 2, 17)
        if lotus_pond_shape(mx, my) and not 11.6 < mx < 14.4:
            pads_.append((mx, my, .6 + .4 * _h(k, 3, 17), _h(k, 4, 17) > .5))

    def lotus(x, z, px):
        mx, my = g.m(x, z)
        for qx, qy, r, fl in pads_:
            d = math.hypot((mx - qx) / r, (my - qy) / (r * .8))
            if d < 1:
                if fl and d < .42:
                    return "fl" if (mx - qx) < .05 else "white"
                return "lp1" if (mx - qx) + (my - qy) < 0 else "lp0"
        return None
    c.ground(.02, lotus, 200)
    water(a, c, 8, ("w0", "w1", "w2"), {"wl": "w2", "wl2": "w2", "l1": "w0", "l2": "w1", "sk2": "w2", "c1": "w1"}, .80, 7)
    return garden_finish(a, g, "tx_garden_lotus_pond", wet=("w0", "w1", "w2", "e0", "lp0", "lp1", "fl"))


def garden_rainforest():
    """The Rainforest: deep tall grass on both sides of the path, the stream across the garden with its plank bridge, the
    little falls coming down over the brown rock on the left into it, dense dark trees all round, the moon gate beyond, up
    on the right. Map: data/maps/BattleGarden_Rainforest."""
    a = BArt(dict(GARDEN, w0="3c64b4", w1="5c88d4", w2="94bcec", r0="6c4c48", r1="8c6458", r2="ac8068", r3="c8a080",
                  d0="a86444", d1="d89060", fr="e8784c", fp="fcc8a0",
                  l0="244c30", l1="346c38", l2="5c9c4c"))
    a.bands([(0, "sky"), (5, "sk2")])
    g = Garden(a, (6.5, 23.4), -14, 2.0, 5.0, 8)
    c = g.c
    stream = lambda mx, my: 2.6 < mx < 23.2 and 9.0 + .3 * math.sin(mx * .9) < my < 11.6 + .2 * math.sin(mx * .7 + 1)
    garden_ground(g, extra=lambda mx, my, px: "w0" if stream(mx, my) else "r1" if stream(mx, my - .3) else None,
                  beds=((2.4, 3.8, 11.8, 9.0), (14.2, 3.8, 23.6, 9.0), (2.4, 11.8, 11.8, 21.5), (14.2, 11.8, 23.6, 21.5)))
    for y in range(H):
        for x in range(W):
            if a.get(x, y) == "w0":
                c.z[y][x] = 1e9
    garden_walls(g)
    garden_trees(g, south=False, cols=(2.0, 3.6, 22.4, 24.0), shape="round", seed=12, near=17)
    # the falls: a block of brown rock against the wall, the water coming down its face into the stream
    rx0, _, rz1 = g.w(3.0, 5.0)
    rx1, _, rz0 = g.w(8.0, 8.6)
    rh = 2.4 * g.S
    rock = lambda s_, t, px: "r0" if (t * 1.8 + .5 * noise(s_ * .6, 2, 4)) % 1 < .16 else "r2" if t > rh - .3 else "r1"
    c.box(rx0, 0, rz0, rx1, rh, rz1, rock, rock, lambda s_, t, px: "r0", lambda s_, t, px: "g1" if noise(s_, t, 3) > .4 else "g2")
    fx0, _, _ = g.w(4.0, 8.6)
    fx1, _, _ = g.w(7.8, 8.6)
    falls(c, (fx0 + fx1) / 2, rz0 - .05, fx1 - fx0, -.1, rh + .05, 6, ("w0", "w1", "w2"))
    for k in range(7):                                            # the spray where it lands
        x = fx0 + (fx1 - fx0) * (k + .5) / 7
        puff(c, (x, .35, rz0 - .5), .45, ("w1", "w2", "white"), 70 + k, 1.4)
    # the plank bridge on the path, across the stream
    x0, _, z0 = g.w(12.0, 12.4)
    x1, _, z1 = g.w(13.4, 8.4)
    c.box(x0, -.2, z1, x1, .18, z0, lambda *_: "r0", lambda *_: "r0", lambda *_: "r0",
          lambda s_, t, px: "d0" if (t % (.55 * g.S)) < max(.1 * g.S, px * 1.1) or s_ < px or s_ > (x1 - x0) - px else "d1")
    for k, (mx, my) in enumerate(((17.6, 5.4), (18.4, 6.2), (8.6, 12.8), (9.4, 13.4), (17.6, 16.2), (7.8, 16.4))):
        if g.off_pads(mx, my, .3):
            flower_clump(g, mx, my, ("fr", "fp"), .5, k + 9)
    water(a, c, 8, ("w0", "w1", "w2"), {"wl": "w2", "wl2": "w2", "l1": "w0", "l2": "w1", "sk2": "w2", "c1": "w1"}, .80, 7)

    def grass():
        blades(a, sx(-10), sx(40), 82, 15, .28, ("l0", "l1", "l2"), 3, 30)
        blades(a, sx(204), sx(252), 108, 16, -.3, ("l0", "l1", "l2"), 5, 28)
    return garden_finish(a, g, "tx_garden_rainforest", wet=("w0", "w1", "w2", "r1", "white"), after=grass)


def orchid_arch(g, mx, my, cols=("o0", "o1")):
    """The orchid arch over the path: a white iron hoop with orchids hanging all along it."""
    c, S = g.c, g.S
    x0, _, z = g.w(mx - 1.1, my)
    x1 = g.w(mx + 1.1, my)[0]
    r, cx, base = (x1 - x0) / 2, (x0 + x1) / 2, 1.5 * S
    pts = [(cx - r * math.cos(math.pi * k / 16), base + r * .75 * math.sin(math.pi * k / 16), z) for k in range(17)]
    for zz in (z, z + .5 * S):
        c.tube((cx - r, 0, zz), (cx - r, base, zz), .06, .06, ["k1", "white", "white"])
        c.tube((cx + r, 0, zz), (cx + r, base, zz), .06, .06, ["k1", "white", "white"])
        q = [(p[0], p[1], zz) for p in pts]
        for p, p2 in zip(q, q[1:]):
            c.tube(p, p2, .06, .06, ["k1", "white", "white"])
    for k in range(40):                                           # the orchids, hanging in strings from the hoop
        t = k / 39
        p = (cx - r * math.cos(math.pi * t), base + r * .75 * math.sin(math.pi * t), z - .05 + .5 * S * _h(k, 1, 5))
        X, Y, Z = c.to(p)
        ln = int((1.2 + 1.4 * _h(k, 2, 5)) * c.f / Z * .25 * (1 - abs(t - .5)))
        for j in range(ln + 1):
            c.put(X, Y + j, Z - .1, cols[1] if j % 2 == 0 else cols[0])
            if j % 3 == 1:
                c.put(X + 1, Y + j, Z - .1, "l1")


def garden_orchid():
    """The Orchid Garden: beds of orchids in rows either side of the path and its crossing, the white arch hung with orchids
    over the path, two stone lanterns, round trees down the sides, the moon gate in the wall beyond. Map:
    data/maps/BattleGarden_OrchidGarden."""
    a = BArt(dict(GARDEN, o0="a050b0", o1="e09cdc", o2="f4d0f0"))
    a.bands([(0, "sky"), (5, "sk2")])
    g = Garden(a, (11.5, 25.0), -22, 2.0, 5.0, 8)
    c = g.c
    garden_ground(g, cross=(10.9, 12.4, 3.2, 22.8))
    garden_walls(g)
    garden_trees(g, south=False)
    # the orchid beds: rows of plants with their sprays of flowers, either side of the path
    for bx0, by0, bx1, by1 in ((4.2, 4.8, 11.2, 9.6), (14.8, 4.8, 21.8, 9.6), (4.2, 13.0, 11.2, 17.0), (14.8, 13.0, 21.8, 17.0)):
        my = by1 - .4
        while my > by0:
            mx = bx0 + .3
            while mx < bx1:
                if g.off_pads(mx, my, .35):
                    x, _, z = g.w(mx + .25 * (_h(int(mx * 5), int(my * 5), 4) - .5), my)
                    X, Y, Z = c.to((x, 0, z))
                    sz = max(1, int(.28 * c.f / Z))
                    for dx in (-1, 0, 1):                         # the leaves
                        c.put(X + dx, Y, Z - .01, "g0")
                    c.put(X - 1, Y - 1, Z - .01, "g1"); c.put(X + 1, Y - 1, Z - .01, "g0")
                    for j in range(1, sz + 1):                    # the stem
                        c.put(X, Y - j, Z - .01, "g0")
                    for dy in range(2):                           # the spray of flowers
                        for dx in range(-1, 2):
                            k = "o2" if (dx, dy) == (-1, 1) else "o0" if dx == 1 or dy == 0 else "o1"
                            c.put(X + dx, Y - sz - dy, Z - .02, k)
                mx += .5
            my -= .62
    orchid_arch(g, 13.0, 13.6)
    for mx in (11.4, 14.6):                                       # the stone lanterns by the crossing
        x, _, z = g.w(mx, 9.2)
        stone_lantern(c, x, z, 0, 1.1 * g.S, "lamp")
    return garden_finish(a, g, "tx_garden_orchid")


PLACES = [
    ("tx_mt_batok_face", "Mt. Batok (outside)", mt_batok_face),
    ("tx_kantu_cave", "Kantu Cave", kantu_cave),
    ("tx_matt_ship_deck", "Matt's ship: deck", matt_ship_deck),
    ("tx_garden_meadow", "Battle Garden: Meadow", garden_meadow),
    ("tx_garden_lotus_pond", "Battle Garden: Lotus Pond", garden_lotus_pond),
    ("tx_garden_rainforest", "Battle Garden: Rainforest", garden_rainforest),
    ("tx_garden_orchid", "Battle Garden: Orchid Garden", garden_orchid),
]

SAT = dict(tx_mt_batok_face=.28, tx_kantu_cave=.34)

# Where each picture is used. MAP_ entries are checked before the map sections (MAPSEC_MT_BATOK is the cave's).
WHERE = dict(
    tx_mt_batok_face=["MAP_MT_BATOK_LOWER_FACE", "MAP_MT_BATOK_UPPER_FACE", "MAP_MT_BATOK_SUMMIT"],
    tx_kantu_cave=["MAPSEC_KANTU_CAVE"],
    tx_matt_ship_deck=["MAP_MATT_SHIP_DECK"],
    tx_garden_meadow=["MAP_BATTLE_GARDEN_MEADOW"],
    tx_garden_lotus_pond=["MAP_BATTLE_GARDEN_LOTUS_POND"],
    tx_garden_rainforest=["MAP_BATTLE_GARDEN_RAINFOREST"],
    tx_garden_orchid=["MAP_BATTLE_GARDEN_ORCHID_GARDEN"],
)
