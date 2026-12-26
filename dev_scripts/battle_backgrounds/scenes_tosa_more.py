"""More of Tosa: three caves (Mt. Batok, the Railway Tunnels, Challenger's Trail), the Battle Resort side (the resort
town, its boardwalk, the Pokétopia coast road) and the Night Safari's five trails, each drawn from its finished map.

Same rules as scenes_v1: the floor open where the pads sit (at least 5 px of it above each pad before the first wall,
water or tree; each scene prints its own count with water counted as the end of the floor), the landmark up and to the
right round the enemy, quieter than a map preview. Underground places have no night.

The Night Safari's day palette is a late-afternoon one, warm and a little low: the trails are open to walk by day
but the Safari is a night place, and the evening uses the day palette too. Its night is the picture people will see
most (wild Pokémon only come out at night there), so the park lamps light up and warm the grass round them, and
fireflies come out.
A few colours exist only at night: they are painted with their day twin's colour (fireflies are leaves by day, the
moon is sky), so the tiles never change.
"""
import math

import bbkit as B
from bbkit import BArt, H, W, _h, noise, sx
import rock3d as R3
from persp import blades
from scenes_v2 import cumulus
from world import fbm, poly3, puff, tree, water
from scenes_home import tri


# ------------------------------------------------------------------ shared helpers
def clearance(a, wet=()):
    """pad_clearance, but water and the other names in wet count as the end of the floor too."""
    c = a.cam
    floor_names = getattr(a, "floor_names", set())
    out = {}
    for key, m in a.pads.items():
        top = {}
        for x, y in m:
            top[x] = min(top.get(x, H), y)
        worst = None
        for x, y0 in top.items():
            y = y0 - 1
            while y >= 0 and a.get(x, y) not in wet and (B.is_floor(c, x, y) or a.get(x, y) in floor_names):
                y -= 1
            gap = y0 - 1 - y
            worst = gap if worst is None else min(worst, gap)
        out[key] = worst
    return out


def off_pads(pe, pp, x, z, grow=.3):
    return not (pe.inside(x, z, grow) or pp.inside(x, z, grow))


def night_only(a, name, day_twin, night_hex):
    """A colour that shows only at night: by day it is exactly day_twin's colour."""
    a.pal[name] = a.pal[day_twin]
    a.night[name] = night_hex


# ------------------------------------------------------------------ Mt. Batok
def mt_batok():
    """Inside Mt. Batok: the sandy floor with its tufts of cave grass, the underground lake on the left with its rock islet,
    a ledge behind on the right with its wooden ladder, the wall rising into the dark. Map: data/maps/MtBatok_1F (2F, 3F and
    the east side are the same cave)."""
    a = BArt(dict(k="4c3034", r0="64403c", r1="86584a", r2="a87656", r3="cca076",
                  f0="a07a58", f1="b48c64", f2="c8a274", f3="e0c08c",
                  w0="3858b0", w1="5878d4", w2="98b8f0", wd="34488c",
                  y0="8c643c", y1="c89c5c"))
    c = B.cam(a, 3.0, 26, 140)
    pe, pp = B.pads(c)
    LX, LZ, LRX, LRZ = -5.8, 12.0, 4.6, 3.2                      # the lake, out to the left of the enemy
    islet = (-5.4, 11.2, 1.3, .6)
    lake = lambda x, z, g=0: math.hypot((x - LX) / LRX, (z - LZ) / LRZ) + .16 * (noise(x / 2, z / 2, 5) - .5) < 1 + g

    def shape(x, y, z):
        n = noise(x * .6 + z * .4, y * .7 + z * .3, 5)
        hall = (math.hypot((x - 1.0) / (22.0 - .05 * z), max(0, y - .8) / 5.6) - 1) * 2.4 + .45 * (n - .5)
        back = z - 44 - 2.5 * noise(x / 5, 1, 2)
        inner = max(hall, back)
        solid = -max(inner, .06 * noise(x, z, 3) - y)
        ledge = max(6.5 - x, x - 30, y - 1.9 - .25 * noise(x / 2, z / 2, 9), 29.0 - z + .5 * noise(x / 1.5, 1, 4))
        isl = math.hypot((x - islet[0]) / islet[2], (z - islet[1]) / islet[3]) - 1 + max(0, y - .3) * .9
        return min(solid, ledge * .8, isl * 1.2) * .6

    def flo(x, y, z, lit):
        if y > 2.8:
            return None
        on_isl = math.hypot((x - islet[0]) / islet[2], (z - islet[1]) / islet[3]) < 1.1
        if y < .35 and lake(x, z) and not on_isl:
            s = noise(x / 1.6, z * 3.0, 4)
            if math.hypot((x - LX) / LRX, (z - LZ - .5) / LRZ) > .86 and z > LZ:
                return "w0"                                       # the far bank's shadow
            return "w2" if s > .80 else "w1"
        if y < .35 and lake(x, z, .1) and not on_isl:
            return "r1"                                           # the lake's wet lip
        if pe.inside(x, z, .05) or pp.inside(x, z, .05):
            return "f2"
        n = fbm(x / 3.2, z / 3.2, 4)
        if y > 1.2:
            return "f3" if lit else "f2"                          # the ledge's top
        return "f3" if n > .72 else "f1" if n < .30 or not lit else "f2"
    dim = {"r3": "r2", "r2": "r1", "r1": "r0", "r0": "k", "f3": "f2", "f2": "f1", "f1": "f0"}

    def hz_(col, t, x, y):
        if t > 60:
            return "k"
        if t > 37:
            return dim.get(col, col)
        return col
    R3.render(c, shape, ["r0", "r0", "r1", "r1", "r2", "r3"], (3.0, 1.6, 3.0), 12, (-.55, .5, -.7), .24, flo, .70, .30,
              far=90, near=1.2, floor=-3, shadows=False, ambient=.14, haze=hz_)
    for y in range(H):                                            # the roof fades into the dark
        for x in range(W):
            e = 12 - 4 * noise(x / 9, 1, 3)
            if y < e and a.get(x, y) in ("r0", "r1", "r2", "r3"):
                if y < e - 2 or (x + y) % 2:
                    a.set(x, y, dim[a.get(x, y)])
    # the wooden ladder up the ledge's front, as on the map
    lx, lz = 15.0, 28.6
    for dx in (-.5, .5):
        c.box(lx + dx - .12, 0, lz - .12, lx + dx + .12, 2.6, lz, lambda *_: "y1", None, lambda *_: "y0", None)
    for k in range(5):
        c.box(lx - .5, .35 + k * .5, lz - .14, lx + .5, .52 + k * .5, lz - .02, lambda *_: "y1", None, None, lambda *_: "y1")
    # a few boulders on the floor, off the pads
    spots = [(-11.5, 17.5, 1.0), (17.0, 9.5, .8), (1.0, 27.0, .8), (-19.0, 28.0, 1.3), (-5.4, 11.3, .7), (-4.5, 11.0, .4)]
    f = R3.union(*[R3.ball(x, .25 * r, z, r * 1.1, r * .9, r) for x, z, r in spots if off_pads(pe, pp, x, z, .3)])
    R3.render(c, f, ["r0", "r0", "r1", "r1", "r2", "r3"], (2.6, 2.0, 2.6), 4, (-.4, .6, -.6), .12, far=60, near=3, small=.2, ambient=.1, shadows=False)
    B.draw_pads(a, c, ("r1", "f1", "f2", "f3", "r3"))
    B.pad_rims(a, "r1", "f0")
    # tufts of cave grass in patches, as on the map, kept off the pads and out of the lake
    for k, (x, z) in enumerate(((-1.5, 9.0), (-10.5, 17.0), (2.5, 21.0), (11.0, 24.0), (-2.5, 18.0), (-12.5, 8.5), (21.0, 25.5), (-7.0, 24.5))):
        if not off_pads(pe, pp, x, z, .45) or lake(x, z, .4):
            continue
        X, Y, Z = c.to((x, 0, z))
        blades(a, X - 70 / Z, X + 70 / Z, Y, 3 + 30 / Z, lambda q, X=X: (q - X) / 9, ["r1", "f0", "f1"], k + 3, int(5 + 50 / Z), 1.3)
    a.floor_names = {"f0", "f1", "f2", "f3"}
    a.no_night = True
    a.wet = {"w0", "w1", "w2", "wd", "r1"}
    print("  dry floor above pads:", clearance(a, a.wet))
    return a


# ------------------------------------------------------------------ Railway Tunnels
def ceiling(c, y, paint, far=80.0):
    """A level roof overhead (persp only draws floors): paint(x, z, px)."""
    for yy in range(H):
        for xx in range(W):
            d = c.ray(xx, yy)
            if d[1] <= 1e-6:
                continue
            t = (y - c.pos[1]) / d[1]
            if 0 < t < far and t < c.z[yy][xx]:
                col = paint(c.pos[0] + d[0] * t, c.pos[2] + d[2] * t, t / c.f)
                if col:
                    c.a.set(xx, yy, col)
                    c.z[yy][xx] = t


def railway_tunnels():
    """Under the railway: the grey stone walkway, a dark green channel running in from the left to the culvert it pours from,
    the old wall with its little lamps, and the iron stair up to the platform on the right. Map: data/maps/RailwayTunnels_B1F."""
    a = BArt(dict(k="242830", c0="383c48", c1="4c505c",
                  f0="5c5c68", f1="74747e", f2="8a8a94", f3="a4a4ac",
                  s0="686874", s1="8c8c98", s2="b0b0b8", s3="d0cec8",
                  v0="1e3634", v1="2c4a46", v2="4c6c64",
                  m0="4c4440", m1="7c6c5c", y="e8c468", yd="b08850"))
    c = B.cam(a, 3.0, 26, 140)
    pe, pp = B.pads(c)
    WZ, WT = 31.0, 4.6                                            # the back wall's foot and its height
    CH = (-9.4, -5.6)                                             # the channel's two kerbs, running back to the wall

    def slabs(x, z, px):
        lw = max(.05, px * .9)
        if z > WZ:
            return None
        if CH[0] < x < CH[1]:
            return None                                           # the channel is cut into the floor
        if abs(x - CH[1] - .2) < .2 or abs(x - CH[0] + .2) < .2:
            return "f3" if px < .08 else "f2"                    # the kerb stones
        u, v = (x + 40) / 1.6, z / 1.6
        if u % 1 < lw / 1.6 or v % 1 < lw / 1.6:
            return "f0"
        q = _h(int(u), int(v), 3)
        return "f2" if q > .72 else "f1"
    c.ground(0, slabs, 80)
    c.ground(-.7, lambda x, z, px: ("v2" if noise(x * 1.5, z / 1.3, 5) > .74 else "v1" if noise(x * .9, z / 2.4, 6) > .45 else "v0")
             if CH[0] - .1 < x < CH[1] + .1 and z < WZ + .1 else None, 80)
    for x0 in CH:                                                 # the channel's inner faces
        sgn = 1 if x0 == CH[0] else -1
        c.quad((x0, -.7, 0), (0, 0, WZ), (0, .7, 0), lambda s_, t, px: "f0" if t > .55 else "v0" if t < .12 else "c1")

    # the wall: dressed stone in courses, a lighter band at its top, the culvert arch over the channel
    def wall(s_, t, px):
        X = s_ - 40
        if t > WT - .35:
            return "s3" if t < WT - .1 else "s1"
        ac = (CH[0] + CH[1]) / 2
        r = math.hypot((X - ac) / 2.3, max(0, t - .4) / 2.3)
        if r < 1:
            if r > .82:
                return "s3" if t > 1.2 else "s2"                   # the arch's stones
            return ("m0" if (X - ac) % .5 < .1 or t % .7 < .1 else "k") if t > -.6 else "k"
        row = int(t / .55)
        if t % .55 < max(.05, px) or (X + row % 2 * .6) % 1.2 < max(.05, px):
            return "s0"
        return "s2" if _h(int((X + row % 2 * .6) / 1.2), row, 9) > .7 else "s1"
    c.quad((-40, -.7, WZ), (80, 0, 0), (0, WT + .7, 0), wall)
    ceiling(c, WT + 2.2, lambda x, z, px: "k" if z > WZ + 1 else "c0" if (z % 3.4) < 2.6 else "c1", 90)
    for x in (-40, 40):                                           # the vault springs from the wall top
        pass
    c.quad((-40, WT, WZ - .02), (80, 0, 0), (0, 0, 1.0), lambda *_: "c1")
    poly3(c, [(-40, WT + 2.2, WZ - 1.5), (40, WT + 2.2, WZ - 1.5), (40, WT, WZ), (-40, WT, WZ)], lambda s_, t, px: "c1" if s_ % 3.4 < .4 else "c0")
    # little lamps along the wall, as on the map
    for x in (-16.0, -1.0, 6.5, 22.0):
        c.box(x - .22, 3.3, WZ - .3, x + .22, 3.75, WZ, lambda *_: "y", lambda *_: "yd", lambda *_: "yd", lambda *_: "s2")
        c.box(x - .3, 3.75, WZ - .38, x + .3, 3.86, WZ, lambda *_: "m0", lambda *_: "m0", lambda *_: "m0", lambda *_: "m1")
    # the iron stair up to the platform on the right, with its rail, and the doorway at the top
    SX0, SZ = 10.0, WZ - 1.6
    for k in range(9):
        x0 = SX0 + k * .55
        y1 = .32 * (k + 1)
        c.box(x0, 0, SZ, x0 + .55, y1, WZ, lambda s_, t, px, y1=y1: "s3" if t > y1 - .08 else "m0", None,
              lambda *_: "c1", lambda s_, t, px: "s2" if t < .18 else "s1")
    c.box(SX0 + 4.95, 0, SZ, SX0 + 8.5, 2.88, WZ, lambda s_, t, px: "s3" if t > 2.78 else "s0" if t % .55 < .05 else "s1", None, lambda *_: "c1",
          lambda s_, t, px: "s2")
    c.quad((SX0 + 5.6, 2.88, WZ - .01), (2.2, 0, 0), (0, 1.6, 0), lambda s_, t, px: "k" if t < 1.45 else "m0")
    rail = [(SX0 + k * .55, .32 * k + 1.1, SZ + .05) for k in range(10)] + [(SX0 + 8.5, 3.98, SZ + .05)]
    for p_, q in zip(rail, rail[1:]):
        c.tube(p_, q, .05, .05, ["m0", "m1"])
    for k in range(0, 10, 3):
        c.tube((SX0 + k * .55, .32 * k, SZ + .05), (SX0 + k * .55, .32 * k + 1.1, SZ + .05), .04, .04, ["m0", "m1"])
    # a drain grate or two in the floor, off the pads
    for x, z in ((-2.5, 12.0), (5.0, 26.0), (-14.0, 22.0)):
        if off_pads(pe, pp, x, z, .3):
            c.quad((x - .5, .01, z - .5), (1.0, 0, 0), (0, 0, 1.0), lambda s_, t, px: "c0" if s_ % .25 < .12 or t < .08 or t > .92 else "f0", -.02)
    B.draw_pads(a, c, ("f0", "f1", "f2", "f3", "s3"))
    B.pad_rims(a, "f0", "c1")
    a.no_night = True
    a.wet = {"v0", "v1", "v2"}
    print("  dry floor above pads:", clearance(a, a.wet))
    return a


# ------------------------------------------------------------------ Challenger's Trail
def challengers_trail():
    """Challenger's Trail, the last cave before the League: one huge hall of rugged, cracked rock, low rock blocks standing
    about the floor as on the map, the walls towering into the dark, and daylight falling through a crack in the roof
    behind the enemy. Map: data/maps/ChallengersTrail_1F (2F and 3F the same halls)."""
    a = BArt(dict(k="402a2c", r0="603a30", r1="844e3c", r2="a66a48", r3="c88c5c", r4="e4b07c",
                  f0="946446", f1="aa7850", f2="bc8c5c", f3="d4a670",
                  l0="e8d0a8", l1="fff0d0"))
    c = B.cam(a, 3.0, 25, 140)
    pe, pp = B.pads(c)
    BZ = 40.0

    def shape(x, y, z):
        n = noise(x * .5 + z * .4, y * .5 + z * .3, 7)
        hall = (math.hypot((x - 2.0) / (30.0 - .1 * z), max(0, y - 1.0) / 11.0) - 1) * 2.6 + .5 * (n - .5)
        back = z - BZ - 2.5 * noise(x / 4, 1, 4) - 1.5 * max(0, y - 4) * .2
        return -max(hall, back, -y) * .6

    def rugged(x, z, lit):
        e, b = R3.cells(x, 0, z, (1.15, 1, .95), 21)
        if e < .06:
            return "r1"                                           # the cracks between the plates
        q = R3.h3(b[3], b[4], b[5], 22)
        if e < .13 and b[2] < -.1:
            return "f3" if lit else "f2"                          # the lit near lip of each plate
        return ("f1" if q > .78 else "f2") if lit else "f1"

    def flo(x, y, z, lit):
        if y > 1.4:
            return "f3" if lit else "f2"
        if pe.inside(x, z, .06) or pp.inside(x, z, .06):
            return "f2"
        return rugged(x, z, lit)
    dim = {"r4": "r3", "r3": "r2", "r2": "r1", "r1": "r0", "r0": "k", "f3": "f2", "f2": "f1", "f1": "f0"}

    def hz_(col, t, x, y):
        if t > 58:
            return "k"
        if t > 44:
            return dim.get(dim.get(col, col), col)
        if t > 34:
            return dim.get(col, col)
        return col
    R3.render(c, shape, ["r0", "r0", "r1", "r2", "r3", "r4"], (3.4, 2.6, 3.4), 23, (.5, .55, -.65), .32, flo, .70, .30,
              far=90, near=1.2, floor=-3, shadows=False, ambient=.10, haze=hz_)
    for y in range(H):                                            # the roof fades into the dark
        for x in range(W):
            e = 15 - 5 * noise(x / 11, 1, 3)
            if y < e and a.get(x, y) in dim:
                if y < e - 3 or (x + y) % 2:
                    a.set(x, y, dim[a.get(x, y)])
    # the low rock blocks standing about the floor, as on the map
    blocks = [(-6.0, 10.5, 1.3, .7, 1.2), (-2.6, 19.0, 1.2, .7, 1.1), (-12.0, 29.0, 1.6, .9, 1.7), (7.0, 35.0, 1.8, 1.0, 1.8),
              (21.0, 37.0, 1.6, .9, 1.7), (-20.0, 20.0, 1.5, .9, 1.6)]
    keep = [q for q in blocks if off_pads(pe, pp, q[0], q[1], .35)]

    def box_(cx, cz, w, d, h):
        return lambda x, y, z: max(abs(x - cx) - w, abs(z - cz) - d, y - h, -y - 1) * .8
    got = R3.render(c, R3.union(*[box_(*q) for q in keep]), ["r0", "r0", "r1", "r2", "r3", "r4"], (1.2, .8, 1.2), 24, (.5, .55, -.65), .12,
              lambda x, y, z, lit: "r4" if lit else "r3", .7, .2, far=70, near=3, ambient=.18, shadows=False)
    # daylight through a crack in the roof, falling behind the enemy onto the floor
    X0, X1, Y1 = sx(196), sx(214), 44
    up = {"r0": "r1", "r1": "r2", "r2": "r3", "r3": "r4", "r4": "l0", "f0": "f1", "f1": "f2", "f2": "f3", "f3": "l0", "k": "r0"}
    for y in range(0, Y1):
        w = 10 + y * .36
        cx = X0 + (X1 - X0) * y / Y1
        for x in range(int(cx - w / 2), int(cx + w / 2) + 1):
            col = a.get(x, y)
            e = (x - cx) / (w / 2)
            if col in up and (abs(e) < .8 or (x + y) % 2 == 0):
                streak = abs(e) < .7 and int((e + 1) * 6.5) % 3 == 1
                a.set(x, y, "l0" if streak and y > 3 else up[col])
    for x, y in a.ell(X1, Y1 - 1, 14, 3.2):                       # where it lands
        if a.get(x, y) in up and (math.hypot((x - X1) / 14, (y - Y1 + 1) / 3.2) < .7 or (x + y) % 2 == 0):
            a.set(x, y, up.get(up[a.get(x, y)], "l0") if math.hypot((x - X1) / 14, (y - Y1 + 1) / 3.2) < .4 else up[a.get(x, y)])
    for k in range(9):                                            # the crack itself, a jagged slit of sky
        x = X0 - 6 + k * 1.5
        for y in range(0, 2 + int(2 * _h(k, 1, 5))):
            a.set(x, y, "l1"); a.set(x + 1, y, "l0")
    B.draw_pads(a, c, ("r1", "f1", "f2", "f3", "r4"))
    B.pad_rims(a, "r1", "f0")
    a.floor_names = {"f0", "f1", "f2", "f3", "r1", "l0"}
    a.no_night = True
    print("  dry floor above pads:", clearance(a))
    return a


# ------------------------------------------------------------------ the Battle Resort side
# Pieces after the resort's map preview (dev_scripts/map_previews/scenes_special.py on dev), copied so this file stands alone.
def cliff_face(u, t, px, seed=1):
    """A rock ledge's face, as the resort's terraces: brown strata, lit at the lip."""
    q = (t * 2.2 + .4 * noise(u * .7, seed, 2)) % 1
    if q < .14 or _h(int(u * 2.5), int(t * 3), seed) > .9:
        return "r0"
    return "r2" if q > .78 else "r1"


def resort_house(c, x0, z0, y0, w=4.2, d=3.2, grey=False, win="win"):
    """One of the resort's holiday houses: white or grey walls, a big window band, a dark gabled roof with its ridge across."""
    h = 2.6
    wall, shade = ("k1", "k0") if grey else ("white", "k1")

    def front(s_, t, px):
        if t < .25:
            return shade
        if .7 < s_ < 1.5 and t < 1.7:                            # the door
            return "r1" if .8 < s_ < 1.4 else shade
        if 1.9 < s_ < w - .4 and .9 < t < 1.9:                   # the window band
            return win if (s_ * 2) % 1 > .2 and t < 1.8 else shade
        return wall
    c.box(x0, y0, z0, x0 + w, y0 + h, z0 + d, front, None,
          lambda s_, t, px: shade if t < .25 or (s_ > .8 and 1.0 < t < 1.8 and s_ % 1 > .3) else ("k1" if not grey else "k0"))
    E, top, mid = .35, y0 + h + 1.5, z0 + d / 2
    poly3(c, [(x0 - E, y0 + h, z0 - E), (x0 + w + E, y0 + h, z0 - E), (x0 + w + E, top, mid), (x0 - E, top, mid)],
          lambda s_, t, px: "rf1" if t % .45 < .09 else "rf0")
    tri(c, ((x0 + w + E, y0 + h, z0 - E), (x0 + w + E, y0 + h, z0 + d + E), (x0 + w + E, top, mid)), lambda *_: "rf0")
    c.quad((x0 - E, y0 + h - .14, z0 - E), (w + 2 * E, 0, 0), (0, .14, 0), lambda *_: "rf0")


def stone_lantern(c, x, z, y0, s=1.0, lamp="lamp"):
    c.box(x - .18 * s, y0, z - .18 * s, x + .18 * s, y0 + .9 * s, z + .18 * s, lambda *_: "k1", lambda *_: "k0", lambda *_: "k0", lambda *_: "white")
    c.box(x - .3 * s, y0 + .9 * s, z - .3 * s, x + .3 * s, y0 + 1.25 * s, z + .3 * s, lambda u, t, px: lamp if .2 * s < u < .4 * s else "k1",
          lambda *_: "k0", lambda *_: "k0", lambda *_: "k1")
    tri(c, ((x - .45 * s, y0 + 1.25 * s, z - .4 * s), (x + .45 * s, y0 + 1.25 * s, z - .4 * s), (x, y0 + 1.7 * s, z)), lambda *_: "k0")


def parasol(c, x, z, y0, cols=("p", "white"), pole=("k0", "white")):
    c.tube((x, y0, z), (x, y0 + 1.9, z), .05, .05, list(pole))
    for k in range(8):
        a0, a1 = k * math.pi / 4, (k + 1) * math.pi / 4
        tri(c, ((x, y0 + 2.25, z), (x + 1.1 * math.cos(a0), y0 + 1.7, z + 1.1 * math.sin(a0)), (x + 1.1 * math.cos(a1), y0 + 1.7, z + 1.1 * math.sin(a1))),
            lambda *_, k=k: cols[k % 2])


def battle_resort():
    """The Battle Resort from its lawn: the cobbled lane running up to the stairs, the brown terraces with the white and grey
    holiday houses on them, the old palace's gold roof at the top on the right, the stream falling between the town and the
    villa's headland on the left. Map: data/maps/BattleResort."""
    a = BArt(dict(sky="8cc0f0", sk2="bcdcf8", white="fcfcf4",
                  w0="4870c8", w1="88b8f0",
                  g0="3c7c50", g1="60a858", g2="94cc6c", g3="b8e088",
                  r0="7c4c40", r1="a07058", r2="c08c68", t1="ecd8a0",
                  k0="5c6074", k1="a8acbc", rf0="4c5064", rf1="7c8094",
                  y="e4bc50", p="cc5840", pd="94403c", win="80b0e0", lamp="f0e0a0"))
    hz = 30
    a.bands([(0, "sky"), (20, "sk2")])
    cumulus(a, sx(50), 22, 46, 12, ["sk2", "white", "white"], 4)
    cumulus(a, sx(212), 16, 34, 9, ["sk2", "white", "white"], 9)
    c = B.cam(a, 2.4, hz, 150)
    pe, pp = B.pads(c)
    lane = lambda z: 3.5 + .30 * (z - 10) - .006 * (z - 10) ** 2

    def lawn(x, z, px):
        e = abs(x - lane(z))
        if e < 1.5:
            if e > 1.32:
                return "k1"
            u, v = (x - lane(z)) / .55, z / .55
            return "k1" if (u % 1 < max(.08, px * 1.5) or (v + int(u) % 2 * .5) % 1 < max(.08, px * 1.5)) and px < .05 else "white"
        n = fbm(x / 2.6, z / 2.6, 6)
        return "g3" if n > .70 else "g2" if n > .40 else "g1"
    c.ground(0, lawn, 120)
    # the far side: the headland on the left with its trees and the villa's white end, the stream falling between
    top = lambda u, t, px: "g2" if fbm(u * .5, t * .5, 3) > .62 else "g1"
    SL, SR = -6.4, -2.6                                           # the stream between the headland and the town
    for z0, y1 in ((47.0, 3.6), (39.0, 2.4)):
        c.box(SR, 0, z0, 40, y1, z0 + 9, lambda u, t, px, z0=z0: cliff_face(u, t, px, int(z0)), lambda u, t, px: cliff_face(u, t, px, 7), None, top)
    c.box(-40, 0, 46.0, SL, 4.2, 70, lambda u, t, px: cliff_face(u, t, px, 3), None, lambda u, t, px: cliff_face(u, t, px, 9), top)
    c.box(-40, 0, 31.0, 40, 1.2, 39.0, lambda u, t, px: cliff_face(u, t, px, 31), None, None,
          lambda u, t, px: (("w1" if fbm(u, t * 2, 2) > .55 else "w0") if SL < u - 40 < SR else top(u, t, px)))
    c.box(-40, 1.2, 39.0, SR, 1.2, 46.0, None, None, None, lambda u, t, px: ("w1" if fbm(u, t * 2, 2) > .55 else "w0") if SL < u - 40 < SR else top(u, t, px))
    c.quad((SL, 1.2, 47.0), (SR - SL, 0, 0), (0, 3.0, 0), lambda s_, t, px: "white" if (s_ * 3.1 + .3 * math.sin(t * 2)) % 1 < .4 else "w1")
    c.quad((SL, 0, 31.0 - .02), (SR - SL, 0, 0), (0, 1.2, 0), lambda s_, t, px: "white" if t < .3 or t > 1.0 else "w1" if (s_ * 2.2 + t) % 1 < .6 else "w0")
    c.ground(.02, lambda x, z, px: ("w1" if fbm(x, z * 2, 2) > .55 else "w0") if SL < x < SR and 22 < z < 31 else None, 120)
    for k in range(6):                                            # spray at the fall's foot
        puff(c, (SL + .4 + .6 * k, 2.4 + .3 * _h(k, 1, 6), 48.6), .5 + .2 * _h(k, 2, 6), ("w1", "white", "white"), 60 + k, 1.4)
    # the villa on the headland: long, low, white over dark glass
    VY = 6.0

    def villa(s_, t, px):
        if t < .2:
            return "k1"
        if .5 < t < 1.7:
            return "win" if (s_ * 1.4) % 1 > .14 else "k0"
        return "white"
    c.box(-24.0, VY, 50.0, -12.0, VY + 2.3, 56.0, villa, None, lambda u, t, px: "k1" if t > .2 else "k0", None)
    c.box(-24.5, VY + 2.3, 49.6, -11.5, VY + 2.6, 56.0, lambda *_: "k0", None, lambda *_: "k0", lambda *_: "k1")
    for k in range(16):                                           # trees along the headland and the town's top
        x = -38 + 2.4 * k + .8 * (_h(k, 1, 3) - .5)
        if -26 < x < -10:
            continue
        tree(c, x, 52 + 4 * _h(k, 2, 3), 3.4 + 1.4 * _h(k, 3, 3), ("g0", "g1", "g2"), ("r0", "r0", "r1"), 300 + k, VY)
    for k in range(10):
        x = 2 + 3.4 * k
        if 10 < x < 26:
            continue
        tree(c, x, 52.5 + 1.5 * _h(k, 2, 4), 3.6 + 1.2 * _h(k, 3, 4), ("g0", "g1", "g2"), ("r0", "r0", "r1"), 330 + k, 3.6)
    # the stairs up the terraces beside the lane, and the houses
    for z0, y0, y1 in ((31.0, 0, 1.2), (39.0, 1.2, 2.4)):
        c.box(lane(31) - .9, y0, z0 - 1.6, lane(31) + .9, y1, z0, lambda u, t, px: "white" if t % .36 < .12 else "k1", None, lambda *_: "k0", lambda *_: "k1")
    for x, z, y, g in ((-1.4, 34.0, 1.2, False), (5.2, 34.4, 1.2, True), (-.4, 41.5, 2.4, True), (28.0, 41.0, 2.4, False), (-30.0, 34.0, 1.2, False)):
        resort_house(c, x, z, y, grey=g)
    # the old palace on the top terrace, red walls under a gold hipped roof: the landmark, up on the right
    PX, PZ, PY, S = 12.5, 49.0, 3.6, 1.35
    c.box(PX, PY, PZ, PX + 8.0 * S, PY + 2.2 * S, PZ + 4.0 * S,
          lambda s_, t, px: "pd" if t < .25 or (s_ % 1.3 < .28) else "k0" if 3.4 * S < s_ < 4.6 * S and t < 1.7 * S else "p", None, lambda *_: "pd", None)
    for (x0, x1, y0, rise, zf) in ((PX - .7, PX + 8.7 * S, PY + 2.2 * S, 1.6 * S, PZ - .7), (PX + 1.8 * S, PX + 6.2 * S, PY + 3.5 * S, 1.4 * S, PZ + .2)):
        zm = PZ + 2.0 * S
        poly3(c, [(x0, y0, zf), (x1, y0, zf), (x1 - .9 * S, y0 + rise, zm), (x0 + .9 * S, y0 + rise, zm)], lambda s_, t, px: "r1" if s_ % .45 < .1 else "y")
        tri(c, ((x1, y0, zf), (x1, y0, PZ + 4.7 * S), (x1 - .9 * S, y0 + rise, zm)), lambda *_: "r1")
        c.quad((x0, y0 - .14, zf), (x1 - x0, 0, 0), (0, .14, 0), lambda *_: "r1")
        if x0 > PX:
            c.box(x0 + .3, PY + 2.2 * S, PZ + .5, x1 - .3, y0, PZ + 3.2 * S, lambda *_: "p", None, lambda *_: "pd", None)
    # nearer: stone lanterns by the lane, a red maple and a tree on the lawn's edges
    for x, z, y in ((lane(26) - 2.2, 26.0, 0), (lane(28) + 2.2, 28.0, 0), (11.5, 32.0, 1.2), (24.0, 32.0, 1.2)):
        stone_lantern(c, x, z, y, .9)
    tree(c, -13.5, 15.0, 4.4, ("pd", "p", "y"), ("r0", "r0", "r1"), 41)
    tree(c, -18.0, 25.0, 4.8, ("g0", "g1", "g2"), ("r0", "r0", "r1"), 42)
    parasol(c, -9.0, 22.0, 0, ("p", "white"))
    B.draw_pads(a, c, ("g0", "g1", "g2", "g3", "t1"))
    B.pad_rims(a, "g0", "g1")
    a.glow |= {"win", "lamp"}
    a.night.update(sky="1c2c58", sk2="2c4474", white="b8c4e0", w0="102448", w1="34548c", win="f0d488", lamp="ffe8a0",
                   g0="1c3834", g1="284a40", g2="34584a", g3="446854")
    a.wet = {"w0", "w1"}
    print("  dry floor above pads:", clearance(a, a.wet))
    return a


def deck(c, x0, z0, x1, z1, y=.9, rails=(), planks=("d1", "d2"), joint="d0", rail=("rl", "rl2")):
    """A stretch of boardwalk: planks running along it, piles below, rails on the sides named in rails ('l', 'r', 'f', 'b')."""
    along = (z1 - z0) >= (x1 - x0)

    def top(u, t, px):
        q = u if along else t
        if q % .5 < max(.06, px * 1.1):
            return joint
        return planks[0] if _h(int(q / .5), int((t if along else u) / 3.0), 7) > .82 else planks[1]
    c.box(x0, y - .25, z0, x1, y, z1, lambda *_: rail[0], lambda *_: rail[0], lambda *_: rail[0], top)
    for x in (x0 + .2, x1 - .2):
        z = max(z0 + .2, 2.0)                                     # nothing behind or right under the camera
        while z < z1:
            c.tube((x, -.4, z), (x, y - .25, z), .09, .09, [rail[0], rail[0], rail[1]])
            z += 2.0
    for side in rails:
        if side in "lr":
            x = x0 + .06 if side == "l" else x1 - .06
            c.tube((x, y + .75, max(z0, 2.0)), (x, y + .75, z1), .05, .05, list(rail))
            z = max(z0, 2.0)
            while z <= z1 + 1e-6:
                c.tube((x, y, z), (x, y + .78, z), .05, .05, list(rail)); z += 1.5
        else:
            z = z0 + .06 if side == "f" else z1 - .06
            c.tube((x0, y + .75, z), (x1, y + .75, z), .05, .05, list(rail))
            x = x0
            while x <= x1 + 1e-6:
                c.tube((x, y, z), (x, y + .78, z), .05, .05, list(rail)); x += 1.5


def stall(c, x, z, y, stripe, w=2.4, d=1.6):
    """A snack stall: a counter, poles and a striped awning tipped towards the walk."""
    c.box(x - w / 2, y, z, x + w / 2, y + 1.0, z + d, lambda u, t, px: "white" if t > .8 else "d0" if t < .15 else stripe if u % .6 < .3 else "white",
          lambda *_: "k1", lambda *_: "k1", lambda u, t, px: "t1")
    for px_ in (x - w / 2 + .1, x + w / 2 - .1):
        c.tube((px_, y + 1.0, z + .1), (px_, y + 2.3, z + .1), .05, .05, ["k0", "white"])
    poly3(c, [(x - w / 2 - .2, y + 2.0, z - .5), (x + w / 2 + .2, y + 2.0, z - .5), (x + w / 2 + .2, y + 2.6, z + d), (x - w / 2 - .2, y + 2.6, z + d)],
          lambda s_, t, px: stripe if (s_ / .4) % 2 < 1 else "white")
    c.quad((x - w / 2 - .2, y + 1.82, z - .5), (w + .4, 0, 0), (0, .18, 0), lambda s_, t, px: stripe if (s_ / .4) % 2 < 1 else "white")


def resort_boardwalk():
    """Out on the Resort Boardwalk at the stalls' plaza: the decking under the pads, the striped snack stalls on the left, stone
    lanterns along the walk running away over the sea, yachts at their moorings, and the resort's green island waiting at the
    far end, up on the right. Map: data/maps/ResortBoardwalk."""
    a = BArt(dict(sky="8cc0f0", sk2="bcdcf8", white="fcfcf4",
                  w0="3c68c0", w1="5c88d8", w2="98c4f0",
                  d0="8c5444", d1="bc7a5c", d2="dc9a74", d3="f4c49c", rl="6c4034", rl2="a06448",
                  g0="3c7c50", g1="60a858", g2="94cc6c",
                  k0="5c6074", k1="a8acbc", t1="ecd8a0", p="cc5840", b="5c8cd0", gr="58a060", lamp="f0e0a0"))
    hz = 30
    a.bands([(0, "sky"), (22, "sk2")])
    cumulus(a, sx(40), 24, 50, 12, ["sk2", "white", "white"], 5)
    cumulus(a, sx(150), 18, 30, 8, ["sk2", "white", "white"], 11)
    c = B.cam(a, 2.6, hz, 150)
    c.pos = (c.pos[0], c.pos[1] + .9, c.pos[2])                  # we stand on the deck
    pe, pp = B.pads(c)
    c.ground(0, lambda x, z, px: "w0", 400)                       # the sea, painted properly further down
    # the resort's island at the far end, a green hill with white houses stepping up it
    IX, IZ = 44.0, 150.0
    R3.render(c, R3.union(R3.ball(IX, -2, IZ, 30, 13, 12), R3.ball(IX - 26, -2, IZ + 4, 12, 7, 8)), ["g0", "g0", "g1", "g1", "g2", "g2"],
              (4, 3, 4), 31, (-.6, .62, -.5), .3, far=400, near=60, shadows=False, small=1.5)
    hill = lambda x, z: -2 + 13 * math.sqrt(max(0, 1 - ((x - IX) / 30) ** 2 - ((z - IZ) / 12) ** 2))
    for k, (x, z) in enumerate(((-12, 140.5), (-5, 142.5), (2, 141.0), (9, 142.0), (15, 140.5), (-1, 144.5), (6, 145.0))):
        x += IX
        y = hill(x, z) - .4
        c.box(x - 1.6, y, z, x + 1.6, y + 2.2, z + 2, lambda s_, t, px, k=k: "lamp" if 1.0 < t < 1.7 and (s_ * 1.5) % 1 > .4 else ("white" if k % 3 else "k1"),
              None, lambda *_: "k1", None)
        tri(c, ((x - 1.9, y + 2.2, z - .2), (x + 1.9, y + 2.2, z - .2), (x, y + 3.3, z + 1)), lambda *_: "k0")
    c.ground(.02, lambda x, z, px: "t1" if 135.5 < z < 139.5 and abs(x - IX) < 26 and fbm(x * .3, 1, 2) > .25 else None, 400)
    # the plaza we stand on, the walk on to the island, the long way round on the right
    deck(c, -13.0, .5, 26.0, 33.0, rails="l")
    deck(c, -1.6, 33.0, 1.6, 136.0, rails="lr")
    deck(c, 26.0, 26.0, 60.0, 30.0, rails="fb")
    deck(c, -13.0, 33.0, -1.6, 36.0, rails="lb")
    deck(c, 1.6, 33.0, 26.0, 36.0, rails="rb")
    for z in (40.0, 56.0, 72.0, 92.0):                            # stone lanterns in pairs along the walk
        for x in (-1.2, 1.2):
            stone_lantern(c, x, z, .9, 1.0)
    for x, z in ((-12.2, 34.5), (25.2, 34.5)):
        stone_lantern(c, x, z, .9, 1.1)
    # the snack stalls on the left, as on the map
    stall(c, -10.8, 15.0, .9, "p"); stall(c, -10.8, 20.0, .9, "gr"); stall(c, -10.8, 25.0, .9, "b")
    # yachts at their moorings
    for k, (x, z, sc) in enumerate(((-28.0, 46.0, 1.0), (30.0, 52.0, 1.1), (44.0, 90.0, 1.2), (-40.0, 96.0, 1.2), (60.0, 70.0, 1.0))):
        poly3(c, [(x - 2 * sc, .05, z), (x + 2 * sc, .05, z), (x + 1.6 * sc, .5 * sc, z + .3), (x - 1.6 * sc, .5 * sc, z + .3)], lambda *_: "white")
        c.quad((x - 2 * sc, 0, z), (4 * sc, 0, 0), (0, .06, 0), lambda *_: "k1")
        tri(c, ((x, .55 * sc, z + .15), (x, 4.0 * sc, z + .15), (x + 1.7 * sc, .8 * sc, z + .15)), lambda xx, y, zz, px: "white" if (y - .4) % 1.3 > .15 else "k1")
    # the sea, mirroring the sky and the island
    for y in range(H):
        for x in range(W):
            if a.get(x, y) == "w0":
                c.z[y][x] = 1e9
    water(a, c, hz, ("w0", "w1", "w2"), {"white": "w2", "sk2": "w2", "g1": "w0", "g2": "w1"}, .78, 9)
    B.draw_pads(a, c, ("d0", "d1", "d2", "d3", "white"))
    B.pad_rims(a, "d0", "d1")
    a.floor_names = {"d0", "d1", "d2", "d3"}
    a.glow |= {"lamp"}
    a.night.update(sky="1c2c58", sk2="2c4474", white="b8c4e0", w0="102448", w1="1c3864", w2="34548c", lamp="ffe8a0")
    a.wet = {"w0", "w1", "w2"}
    print("  dry floor above pads:", clearance(a, a.wet))
    return a


def poketopia_coast_road():
    """The Pokétopia coast road: the long grass by the cobbled road, pines all round, and up the stone stairs on the brown
    ledge the Gate's big hall with its yellow roof, up on the right. Map: data/maps/PoketopiaCoastRoad (and PoketopiaGate)."""
    a = BArt(dict(sky="8cc0f0", sk2="bcdcf8", white="fcfcf4",
                  g0="2c6c48", g1="4c9450", g2="78b860", g3="a8d478",
                  t0="5c4434", t1="8c6448",
                  r0="7c4c40", r1="a07058", r2="c08c68",
                  k0="8c94a8", k1="c0c8d4",
                  h0="7c8ca8", h1="a8b8cc", h2="d0dce8",
                  y0="b88c48", y1="dcb060", y2="f4d888", win="5c7cb4", dk="3c3c50", f="e06850"))
    hz = 30
    a.bands([(0, "sky"), (20, "sk2")])
    cumulus(a, sx(40), 22, 44, 11, ["sk2", "white", "white"], 3)
    cumulus(a, sx(130), 13, 24, 6, ["sk2", "white", "white"], 8)
    c = B.cam(a, 2.4, hz, 150)
    pe, pp = B.pads(c)
    road = lambda x, z: abs(z - 20.0 - .12 * x) < 1.4                # the road crossing behind the enemy, as on the map

    def floor(x, z, px):
        if road(x, z):
            u, v = x / .6, (z - .12 * x) / .6
            return "k0" if (u + int(v) % 2 * .5) % 1 < max(.1, px * 2) or v % 1 < max(.1, px * 2) else "k1"
        n = fbm(x / 2.4, z / 2.4, 5)
        return "g3" if n > .70 else "g2" if n > .38 else "g1"
    c.ground(0, floor, 120)
    # the ledge, the stairs up it and the Gate's hall on top
    LZ, LH = 32.0, 1.8
    SX0, SX1 = 9.0, 13.0
    c.box(-60, 0, LZ, 60, LH, LZ + 30, lambda u, t, px: cliff_face(u, t, px, 4), None, None,
          lambda u, t, px: "g2" if fbm(u * .5, t * .5, 3) > .6 else "g1")
    for k in range(6):
        z0 = LZ - 1.8 + k * .3
        c.box(SX0, 0, z0, SX1, (k + 1) * LH / 6, LZ, lambda s_, t, px: "white" if t > (k + 1) * LH / 6 - .1 else "k0", None,
              lambda *_: "k0", lambda *_: "k1")
    c.ground(LH + .01, lambda x, z, px: "k1" if SX0 < x < SX1 and LZ < z < 41 else None, 120)
    GX0, GX1, GZ, GH = 4.0, 18.0, 41.0, 3.4

    def hall(s_, t, px):
        if t < .3:
            return "h0"
        X = s_ + GX0
        if abs(X - 11.0) < 1.0 and t < 2.1:
            return "dk"                                           # the wide door
        if t > GH - .35:
            return "h2"
        if 1.2 < t < 2.4 and (abs(X - 7.0) < .6 or abs(X - 8.8) < .6 or abs(X - 13.2) < .6 or abs(X - 15.0) < .6):
            return "win"
        return "h1"
    c.box(GX0, LH, GZ, GX1, LH + GH, GZ + 6, hall, None, lambda *_: "h0", None)
    rz, rr = GZ + 3.0, 2.2                                        # the big hipped roof, its tiles in courses
    roof_ = lambda s_, t, px: "y0" if t % .5 < .12 else "y1" if t < 1.6 else "y2"
    poly3(c, [(GX0 - .5, LH + GH, GZ - .5), (GX1 + .5, LH + GH, GZ - .5), (GX1 - 2.0, LH + GH + rr, rz), (GX0 + 2.0, LH + GH + rr, rz)], roof_)
    tri(c, ((GX1 + .5, LH + GH, GZ - .5), (GX1 + .5, LH + GH, GZ + 6.5), (GX1 - 2.0, LH + GH + rr, rz)), lambda *_: "y0")
    c.quad((GX0 - .5, LH + GH - .16, GZ - .5), (GX1 - GX0 + 1, 0, 0), (0, .16, 0), lambda *_: "y0")
    c.box(10.0, LH + GH + rr - .1, rz - .4, 12.0, LH + GH + rr + .6, rz + .4, lambda *_: "y2", None, lambda *_: "y0", lambda *_: "y2")
    # hedges either side of the stairs, flowers at its foot
    for x in (SX0 - .9, SX1 + .9):
        for k in range(2):
            puff(c, (x + (k - .5) * .9 * (1 if x > 10 else -1), LH + .5, LZ + .7 + k * .2), .6, ("g0", "g1", "g2"), 70 + k, 1.4)
    for x in (SX0 - 1.2, SX0 - 2.0, SX1 + 1.2, SX1 + 2.0):
        X, Y, Z = c.to((x, 0, LZ - .6))
        a.set(X, Y - 1, "f"); a.set(X + 1, Y - 1, "y2"); a.set(X - 1, Y - 2, "f")
    # the pines: belts along the ledge top and round the meadow, kept off the pads and the stairs
    pine = ("g0", "g1", "g2")
    for k in range(30):
        x = -50 + 3.4 * k + 1.0 * (_h(k, 1, 5) - .5)
        if 1.0 < x < 21.0:
            continue
        tree(c, x, LZ + 3 + 4 * _h(k, 2, 5), 4.4 + 1.4 * _h(k, 3, 5), pine, ("t0", "t0", "t1"), 200 + k, LH, "tall")
    for k in range(16):
        x = -40 + 5.2 * k
        tree(c, x, GZ + 10 + 3 * _h(k, 2, 6), 5.0 + 1.2 * _h(k, 3, 6), pine, ("t0", "t0", "t1"), 240 + k, LH, "tall")
    for x, z, h in ((-15.0, 13.0, 4.6), (-20.0, 22.0, 5.0), (-9.0, 26.5, 4.0), (24.0, 30.5, 4.4), (5.5, 30.0, 3.8), (-24.0, 9.0, 4.8)):
        if off_pads(pe, pp, x, z, .35):
            tree(c, x, z, h, pine, ("t0", "t0", "t1"), int(x * 7 + z), 0, "tall")
    B.draw_pads(a, c, ("g0", "g1", "g2", "g3", "white"))
    B.pad_rims(a, "g0", "g1")
    # long grass at the edges, as by the road on the map
    blades(a, sx(-8), sx(34), 74, 13, .25, ("g0", "g1", "g2"), 4, 26)
    blades(a, sx(206), sx(250), 102, 15, -.3, ("g0", "g1", "g2"), 6, 26)
    a.glow |= {"win"}
    a.night.update(sky="1c2c58", sk2="2c4474", white="b8c4e0", win="f0d488",
                   g0="1c3834", g1="284a40", g2="34584a", g3="446854")
    print("  dry floor above pads:", clearance(a))
    return a


# ------------------------------------------------------------------ the Night Safari
# Day: late afternoon, warm and low (the trails are open by day, the Safari itself from 8 PM). Night: moonlit blue, never
# black, the park lamps and lit glass glowing, fireflies. Colours from the trails' map (gTileset_NightSafari on General).
SAFARI = dict(sky="88acd8", sk3="ecd0ac", white="fcf4e4",
              g0="2c5c40", g1="3c7c48", g2="5c9c54", g3="8cc068",
              t0="4c3828", t1="7c5838",
              r1="8c5858", r2="b47c74", r3="d8aa94",
              a0="585862", kb="b4b4ac",
              k="243c34", lt="d0d4c8",
              w0="7c5034", w1="b07848", y0="c09450", y1="e4c47c")
SAFARI_NIGHT = dict(sky="182040", sk3="34406c", white="b4bcd8",
                    g0="14302c", g1="1c4034", g2="28503c", g3="38604a",
                    t0="1c2028", t1="303440",
                    r1="403a58", r2="5c5474", r3="7c7490",
                    a0="2c3040", kb="687088",
                    k="101c20", lt="f8dc80",
                    w0="3c3034", w1="5c4c48", y0="6c5c50", y1="988468")


def safari_art(more=None, more_night=None):
    pal = dict(SAFARI)
    pal.update(more or {})
    a = BArt(pal)
    a.night.update(SAFARI_NIGHT)
    a.night.update(more_night or {})
    night_only(a, "moon", "sky", "f0ecd0")                        # sky by day
    night_only(a, "star", "sky", "8c98c8")
    night_only(a, "ff", "g1", "d8e070")                           # fireflies: leaves by day
    night_only(a, "gL", "g2", "4c6c48")                           # the grass under a lamp
    return a


def safari_sky(a, hz, moon=(196, 12)):
    a.bands([(0, "sky"), (hz - 9, "sk3")])
    for k in range(34):                                           # stars, only at night
        x, y = int(W * _h(k, 1, 77)), int((hz - 16) * _h(k, 2, 77))
        if a.get(x, y) == "sky":
            a.set(x, y, "star")
    mx, my = sx(moon[0]), moon[1]
    for x, y in a.ell(mx, my, 5.5, 5.5):
        a.set(x, y, "moon")


def fireflies(a, n, region, on=("g0", "g1", "k", "t0"), seed=91):
    x0, y0, x1, y1 = region
    placed = 0
    for j in range(n * 20):
        x, y = int(x0 + (x1 - x0) * _h(j, 1, seed)), int(y0 + (y1 - y0) * _h(j, 2, seed))
        if a.get(x, y) in on and all(a.get(x + i, y + q) != "ff" for i in (-2, -1, 0, 1, 2) for q in (-2, -1, 0, 1, 2)):
            a.set(x, y, "ff")
            placed += 1
            if placed >= n:
                break


def lamp_light(a, c, at, foot, keep=()):
    """At night, the grass and road round a lamp's foot a step warmer (night-only names, so the day is untouched)."""
    fx, fy, fz = foot
    r = 70.0 / max(fz, 1)
    lift = {"g2": "gL", "g1": "gL"}
    for yy in range(max(0, int(fy - r * .9)), min(H, int(fy + r * .7))):
        for xx in range(max(0, int(fx - r * 2.4)), min(W, int(fx + r * 2.4))):
            q = math.hypot((xx - fx) / (r * 2.4), (yy - fy) / (r * .8))
            v = a.get(xx, yy)
            if q < 1 and v in lift and (xx, yy) not in keep and (q < .6 or (xx + yy) % 2 == 0):
                if v == "g1" and q > .6:
                    continue
                a.set(xx, yy, lift[v])


def park_lamp(c, x, z, y0=0.0):
    """The Night Safari's lamp (V2 on the review page): dark green iron post, lantern head with pale glass that lights up."""
    c.tube((x, y0, z), (x, y0 + .25, z), .14, .14, ["k", "g0", "g0"])
    c.tube((x, y0 + .25, z), (x, y0 + 2.7, z), .06, .06, ["k", "g0", "g1"])
    c.box(x - .2, y0 + 2.7, z - .2, x + .2, y0 + 3.2, z + .2, lambda *_: "lt", lambda *_: "lt", lambda *_: "g0", None)
    c.box(x - .26, y0 + 3.2, z - .26, x + .26, y0 + 3.32, z + .26, lambda *_: "k", lambda *_: "k", lambda *_: "k", lambda *_: "g0")
    tri(c, ((x - .26, y0 + 3.32, z - .26), (x + .26, y0 + 3.32, z - .26), (x, y0 + 3.6, z)), lambda *_: "g0")
    return c.to((x, y0, z))


def tram_stop(c, X, Z, y0=0.0, thatch=("y0", "y1"), wood=("t0", "t1")):
    """A thatched Tosa Reserve shelter, the trails' tram stop, with its bench."""
    for dx in (-1.1, 1.1):
        for dz in (-.6, .6):
            c.tube((X + dx, y0, Z + dz), (X + dx, y0 + 1.9, Z + dz), .07, .07, [wood[0], wood[0], wood[1]])
    c.box(X - .9, y0 + .5, Z + .2, X + .9, y0 + .62, Z + .6, lambda *_: "w1", None, lambda *_: "w0", lambda *_: "w1")
    poly3(c, [(X - 1.6, y0 + 1.8, Z - 1.1), (X + 1.6, y0 + 1.8, Z - 1.1), (X + 1.0, y0 + 2.9, Z), (X - 1.0, y0 + 2.9, Z)],
          lambda s_, t, px: thatch[1] if (s_ * 5 + t * 2) % 1 < .5 else thatch[0])
    tri(c, ((X + 1.6, y0 + 1.8, Z - 1.1), (X + 1.6, y0 + 1.8, Z + 1.1), (X + 1.0, y0 + 2.9, Z)), lambda *_: thatch[0])
    c.quad((X - 1.6, y0 + 1.68, Z - 1.1), (3.2, 0, 0), (0, .12, 0), lambda *_: "w0")


def feeder(c, X, Z, y0=0.0, berries=("r1", "y1")):
    """A berry feeder: a post with a small shingle-roofed tray, berries heaped in it."""
    c.tube((X, y0, Z), (X, y0 + 1.2, Z), .09, .09, ["w0", "w0", "w1"])
    c.box(X - .55, y0 + 1.2, Z - .4, X + .55, y0 + 1.42, Z + .4, lambda u, t, px: "w1" if t > .1 else "w0", lambda *_: "w0", lambda *_: "w0", lambda *_: "w1")
    for j in range(6):
        c.sphere((X - .35 + .35 * (j % 3), y0 + 1.5, Z - .2 + .25 * (j // 3)), .14, [berries[j % 2], berries[j % 2], "white"])
    for sg in (-1, 1):
        c.tube((X + sg * .4, y0 + 1.42, Z - .3), (X + sg * .4, y0 + 1.9, Z - .3), .03, .03, ["w0", "w1"])
    poly3(c, [(X - .6, y0 + 1.85, Z - .55), (X + .6, y0 + 1.85, Z - .55), (X + .6, y0 + 2.15, Z + .45), (X - .6, y0 + 2.15, Z + .45)],
          lambda s_, t, px: "w1" if s_ % .3 > .06 else "w0")


def mesa(c, x0, x1, z0, z1, h, seed=1, stairs=None, trunk=("t0", "t0", "t1")):
    """One of the trails' flat-topped rock hills: pink-brown rock in courses, grass on top, stone stairs up its front."""
    def f(x, y, z):
        e = max(x0 - x, x - x1, z0 - z, z - z1) + 1.6 * noise(x / 3.0, z / 3.0 + y * .2, seed) - .8
        return max(e + max(0, y) * .28, y - h - .4 * noise(x / 3, z / 3, seed + 1)) * .7
    R3.render(c, f, ["r1", "r1", "r1", "r2", "r2", "r3"], (3.2, 1.5, 3.2), seed, (-.6, .6, -.5), .3,
              lambda x, y, z, lit: ("g2" if noise(x, z, 4) > .4 else "g1") if lit else "g1", .72, .3, far=120, near=4, shadows=False, ambient=.08)
    for k in range(int((x1 - x0) / 4)):                          # trees along the top
        tx = x0 + 2 + 4 * k + 1.2 * (_h(k, 1, seed) - .5)
        tree(c, tx, z0 + 4 + 3 * _h(k, 2, seed), 3.0 + 1.2 * _h(k, 3, seed), ("g0", "g1", "g2"), trunk, seed * 50 + k, h - .2)
    if stairs is not None:
        sx_, w = stairs
        n = 6
        for k in range(n):
            zf = z0 - .9 + k * (1.2 / n) - .4
            c.box(sx_ - w / 2, 0, zf, sx_ + w / 2, (k + 1) * h / n, z0 + .4, lambda s_, t, px, k=k: "white" if t > (k + 1) * h / n - .12 else "kb",
                  None, lambda *_: "a0", lambda *_: "kb")


def safari_grassland():
    """The Night Safari's Grassland Trail: long grass round the pads, the paddock's wooden rail fence behind with its pond and
    boulder, the flat-topped rock hill beyond with its stairs, park lamps along the tram road and the thatched tram stop on
    the left. Map: data/maps/NightSafari_GrasslandTrail. Also used for the rest of the Safari (the Plaza)."""
    a = safari_art()
    TR = ("t0", "t0", "w0")
    hz = 31
    safari_sky(a, hz, (206, 10))
    cumulus(a, sx(60), 20, 46, 9, ["sk3", "white", "white"], 6)
    c = B.cam(a, 2.4, hz, 150)
    pe, pp = B.pads(c)
    road = lambda z: -11.5 - .06 * z                              # the tram road, off to the left

    def floor(x, z, px):
        e = x - road(z)
        if abs(e) < 1.6:
            return "a0" if z < 52 else None
        if abs(e) < 1.9:
            return "kb" if z < 52 else None
        n = fbm(x / 2.4, z / 2.4, 5)
        return "g3" if n > .72 else "g2" if n > .36 else "g1"
    c.ground(0, floor, 140)
    mesa(c, 12.0, 40.0, 54.0, 70.0, 6.0, 5, (22.0, 1.8), TR)
    mesa(c, -44.0, -8.0, 62.0, 80.0, 6.5, 6, None, TR)
    # the paddock: two long rails on posts, its pond and a boulder inside
    FZ0, FZ1 = 32.0, 50.0
    for z in (FZ0, FZ1):
        x = -3.0
        while x <= 27.0:
            c.tube((x, 0, z), (x, 1.1, z), .1, .1, ["w0", "w0", "w1"])
            x += 2.5
        for y in (.5, .95):
            c.tube((-3.0, y, z), (27.0, y, z), .06, .06, ["w0", "w1"])
    R3.render(c, R3.ball(16.0, .3, 44.0, 1.4, 1.2, 1.2), ["r1", "r1", "r1", "r2", "r2", "r3"], (1.2, 1.0, 1.2), 8, (-.6, .6, -.5), .1, far=80, near=4,
              shadows=False, small=.1)
    # trees round the edges, thicker behind
    for k in range(34):
        x, z = -46 + 92 * _h(k, 1, 21), 52 + 26 * _h(k, 2, 21)
        if -6 < x < 46 and z < 74:
            continue
        tree(c, x, z, 4.4 + 2 * _h(k, 3, 21), ("g0", "g1", "g2"), TR, 400 + k)
    for x, z, h in ((30.0, 30.0, 5.0), (36.0, 40.0, 5.6), (-22.0, 26.0, 5.4), (-28.0, 16.0, 5.8), (-4.0, 60.0, 4.6)):
        tree(c, x, z, h, ("g0", "g1", "g2"), TR, int(x * 3 + z))
    # the tram stop and the lamps along the road
    tram_stop(c, road(15.0) + 3.4, 15.0, thatch=("w1", "y1"), wood=("t0", "w0"))
    feet = [park_lamp(c, road(z) + 2.2, z) for z in (9.0, 22.0, 35.0)] + [park_lamp(c, 19.0, 30.5)]
    B.draw_pads(a, c, ("g0", "g1", "g2", "g3", "white"))
    B.pad_rims(a, "g0", "g1")
    keep = {q for m in a.pads.values() for q in m}
    for f in feet:
        lamp_light(a, c, None, f, keep)
    blades(a, sx(-8), sx(30), 76, 13, .25, ("g0", "g1", "g2"), 4, 24)
    blades(a, sx(210), sx(252), 104, 15, -.3, ("g0", "g1", "g2"), 6, 24)
    blades(a, sx(96), sx(116), 64, 8, .1, ("g0", "g1", "g2"), 9, 10)
    fireflies(a, 14, (0, 30, W, 100))
    print("  dry floor above pads:", clearance(a))
    return a


def rope_bridge(c, L, R, BZ, BY, sag=1.0, posts=1.6):
    """The swaying plank-and-rope bridge (V1, as picked): planks on a sagging curve, hand ropes and hangers, posts at each end."""
    pts = [(L + (R - L) * i / 24, BY - sag * 4 * (i / 24) * (1 - i / 24)) for i in range(25)]
    for i in range(24):
        (x0, y0), (x1, y1) = pts[i], pts[i + 1]
        poly3(c, [(x0 + .04, y0, BZ - .45), (x1 - .04, y1, BZ - .45), (x1 - .04, y1 - .16, BZ - .45), (x0 + .04, y0 - .16, BZ - .45)],
              lambda *_, i=i: "w1" if i % 2 else "w0")
    for dz in (-.5, .5):
        for i in range(24):
            (x0, y0), (x1, y1) = pts[i], pts[i + 1]
            c.tube((x0, y0 + 1.0, BZ + dz), (x1, y1 + 1.0, BZ + dz), .05, .05, ["w0", "w1"])
            if i % 3 == 0:
                c.tube((x0, y0, BZ + dz), (x0, y0 + 1.0, BZ + dz), .03, .03, ["w0", "w1"])
        for x in (L, R):
            c.tube((x, BY - posts, BZ + dz), (x, BY + 1.4, BZ + dz), .12, .12, ["t0", "w0", "w1"])


def safari_ridge():
    """The Night Safari's Ridge Trail: the sandy path between the two great rock ridges, terraced pink-brown stone with trees
    on their shoulders, and the rope bridge slung high between them above the enemy; a berry feeder by the path.
    Map: data/maps/NightSafari_RidgeTrail."""
    a = safari_art(dict(p0="c4a468", p1="e0c890", p2="f4e4b8"), dict(p0="4c4c58", p1="646474", p2="7c7c8c"))
    hz = 31
    safari_sky(a, hz, (150, 5))
    c = B.cam(a, 2.4, hz, 150)
    pe, pp = B.pads(c)
    TR = ("t0", "t0", "w0")
    path = lambda z: 4.5 + .22 * z

    def floor(x, z, px):
        e = abs(x - path(z)) + .5 * (noise(z / 2, 3, 4) - .5)
        if e < 2.6 + .05 * z:
            return "p1" if noise(x * 1.2, z * 1.2, 9) > .25 else "p0"
        if e < 2.9 + .05 * z:
            return "p0"
        n = fbm(x / 2.4, z / 2.4, 5)
        return "g3" if n > .72 else "g2" if n > .36 else "g1"
    c.ground(0, floor, 140)
    BZ, BY = 46.0, 9.0
    # the two ridges, each in two tiers, the gap between them where the path runs on
    for (x0, x1, z0, h, sd) in ((-44.0, 9.0, 40.0, 5.0, 11), (-40.0, 6.0, 46.0, 9.6, 12), (24.0, 52.0, 38.0, 5.4, 13), (21.0, 50.0, 44.0, 10.0, 14)):
        mesa(c, x0, x1, z0, z0 + 14, h, sd, None, TR)
    rope_bridge(c, 7.4, 22.8, BZ, BY, 1.2, 2.0)
    for k in range(10):                                           # trees in the gap, far off, under the bridge
        x = 9.0 + 1.5 * k
        tree(c, x, 62 + 4 * _h(k, 1, 8), 4.2 + 1.5 * _h(k, 2, 8), ("g0", "g1", "g2"), TR, 600 + k)
    for x, z, h in ((-14.0, 20.0, 5.4), (-20.0, 30.0, 6.0), (30.0, 28.0, 5.6), (36.0, 22.0, 6.2), (-9.0, 33.0, 4.6)):
        if off_pads(pe, pp, x, z, .35):
            tree(c, x, z, h, ("g0", "g1", "g2"), TR, int(x * 5 + z))
    feeder(c, 17.5, 31.5, 0, ("r1", "y1"))
    foot = park_lamp(c, -6.5, 15.0)
    B.draw_pads(a, c, ("p0", "p0", "p1", "p2", "p2"))
    B.pad_rims(a, "p0", "g1")
    keep = {q for m in a.pads.values() for q in m}
    lamp_light(a, c, None, foot, keep)
    blades(a, sx(-8), sx(30), 78, 13, .25, ("g0", "g1", "g2"), 4, 24)
    blades(a, sx(212), sx(252), 104, 15, -.3, ("g0", "g1", "g2"), 6, 24)
    fireflies(a, 12, (0, 30, W, 100))
    print("  dry floor above pads:", clearance(a))
    return a


def safari_rainforest():
    """The Night Safari's Rainforest Trail: a clearing on the worn path deep in the jungle, tall trunks and a heavy canopy with
    vines hanging, the narrow stream on the right with its plank footbridge, red-capped mushrooms and a fallen log, a park lamp
    by the tram road on the left. Map: data/maps/NightSafari_RainforestTrail."""
    a = safari_art(dict(pa0="80b48c", pa1="a4ccac", b0="3c6cb8", b1="6c9ce0", l0="1c4434"),
                   dict(pa0="2c4c48", pa1="3c5c58", b0="18284c", b1="2c4474", l0="0c2420"))
    hz = 33
    a.bands([(0, "l0")])                                          # no sky: the jungle's depths behind the trunks
    c = B.cam(a, 2.2, hz, 145)
    pe, pp = B.pads(c)
    TR = ("t0", "t0", "w0")
    path = lambda z: 1.0 + 2.6 * math.sin(z / 10.0 + .4)
    SX = lambda z: 19.0 + .08 * z                                  # the stream, running away on the right

    def floor(x, z, px):
        if abs(x - SX(z)) < .9:
            return "b1" if noise(x * 2, z / 1.4, 3) > .55 else "b0"
        if abs(x - SX(z)) < 1.1:
            return "g0"
        e = abs(x - path(z)) + .5 * (noise(z * 1.1, 3, 3) - .5)
        if e < 1.8 + .04 * z:
            return "pa1" if noise(x * 1.4, z, 9) > .45 else "pa0"
        n = fbm(x / 2, z / 2, 6)
        return "g2" if n > .56 else "g1"
    c.ground(0, floor, 90)
    # the jungle: a wall of tall trees behind, more crowding in at the sides, all off the pads and the stream
    for k in range(46):
        x = -30 + 62 * _h(k, 1, 31)
        z = 34 + 20 * _h(k, 2, 31)
        if abs(x - path(z)) < 2.2 or abs(x - SX(z)) < 1.6:
            continue
        tree(c, x, z, 8 + 4 * _h(k, 3, 31), ("g0", "g1", "g2"), TR, 700 + k)
    for x, z, h in ((-12.0, 14.0, 9.0), (-17.0, 22.0, 10.0), (-9.0, 27.0, 8.5), (26.0, 24.0, 10.5), (23.0, 31.0, 9.0), (-23.0, 12.0, 10.0)):
        if off_pads(pe, pp, x, z, .3):
            tree(c, x, z, h, ("g0", "g1", "g2"), TR, int(x * 9 + z))
    # the plank footbridge over the stream
    bz = 34.0
    c.box(SX(bz) - 1.6, .25, bz - .7, SX(bz) + 1.6, .4, bz + .7, lambda *_: "w0", lambda *_: "w0", lambda *_: "w0",
          lambda u, t, px: "w1" if u % .4 > .08 else "w0")
    # a fallen log on the left, mushrooms by the path
    c.tube((-9.0, .45, 17.0), (-4.2, .45, 19.6), .45, .45, ["t0", "w0", "w1"])
    c.cyl(-4.1, 19.65, .45, 0, .9, lambda s_, y, px: "y1" if abs(s_) < .5 and abs(y - .45) < .25 else "w1")
    for x, z, r in ((-3.4, 11.5, .42), (-2.5, 12.3, .3), (-6.4, 13.0, .36), (12.5, 27.0, .4), (-7.5, 22.5, .4)):
        if off_pads(pe, pp, x, z, .2):
            c.tube((x, 0, z), (x, r * .9, z), r * .3, r * .3, ["y1", "y1", "white"])
            R3.render(c, R3.ball(x, r * .9, z, r, r * .55, r), ["r1", "r1", "r1", "r1", "r2", "y1"], (.3, .3, .3), 40, (-.6, .7, -.5), .02,
                      far=40, near=2, shadows=False, small=.0)
    feet = [park_lamp(c, -7.5, 9.0)]
    # the canopy overhead: dark leaves across the top, with gaps, and vines hanging from it
    for k in range(80):
        x, y = sx(-20) + 290 * _h(k, 1, 6), -8 + 12 * _h(k, 2, 6)
        r = 6 + 7 * _h(k, 3, 6)
        for q in a.ell(x, y, r * 1.25, r):
            if a.get(*q) is not None and noise(q[0] / 3, q[1] / 2, k) > .22:
                a.set(*q, "l0" if q[1] < y + r * .25 else "g0")
    for k in range(16):
        x = int(sx(-8) + 256 * _h(k, 1, 12))
        if sx(112) < x < sx(240):
            continue                                              # none in front of the enemy
        y0 = 6 + int(8 * _h(k, 2, 12))
        for y in range(y0, y0 + 10 + int(16 * _h(k, 3, 12))):
            if a.get(x, y) not in (None,):
                a.set(x + (1 if (y // 5) % 2 else 0), y, "g1" if y % 4 else "g2")
    B.draw_pads(a, c, ("g0", "pa0", "pa1", "g3", "g3"))
    B.pad_rims(a, "g0", "g1")
    keep = {q for m in a.pads.values() for q in m}
    for f in feet:
        lamp_light(a, c, None, f, keep)
    blades(a, sx(-8), sx(36), 74, 15, .25, ("g0", "g1", "g2"), 3, 30)
    blades(a, sx(208), sx(252), 104, 16, -.3, ("g0", "g1", "g2"), 5, 30)
    fireflies(a, 22, (0, 14, W, 104), ("g0", "g1", "l0", "t0"))
    a.wet = {"b0", "b1"}
    print("  dry floor above pads:", clearance(a, a.wet))
    return a


def willow(c, x, z, h, y=0.0, seed=1):
    """One of the river's little willows standing in the water: a short trunk, a round head and its strands hanging down."""
    c.tube((x, y - .3, z), (x, y + h * .45, z), h * .06, h * .05, ["t0", "t0", "w0"])
    for k, (dx, dy, r) in enumerate(((0, .62, .30), (-.22, .52, .22), (.22, .54, .21), (0, .78, .2))):
        puff(c, (x + dx * h, y + dy * h, z - .04 * k), h * r, ("g1", "g2", "g3"), seed + k, 1.3)
    for k in range(9):                                            # the strands
        u = (k - 4) / 4
        top = (x + u * h * .42, y + h * (.55 - .1 * abs(u)), z - .3 - .2 * (1 - abs(u)))
        c.tube(top, (top[0] + .05 * u, y + h * (.12 + .12 * _h(k, 1, seed)), top[2]), .05, .04, ["g1", "g2", "g2"])


def safari_riverbank():
    """The Night Safari's Riverbank Trail: the pads on the grassy bank, the wide slow river behind with lily pads and little
    willows standing in it, the plank jetty running out on the left, the rock hills and trees of the far bank. At night the
    moon lies in the water. Map: data/maps/NightSafari_RiverbankTrail."""
    a = safari_art(dict(b0="3c6cb8", b1="5c8cd8", b2="94c0ec"), dict(b0="141c3c", b1="1c2c54", b2="34487c"))
    hz = 30
    safari_sky(a, hz, (206, 9))
    cumulus(a, sx(40), 19, 40, 8, ["sk3", "white", "white"], 4)
    c = B.cam(a, 2.4, hz, 150)
    pe, pp = B.pads(c)
    TR = ("t0", "t0", "w0")
    bank = lambda x: 32.0 + 1.0 * math.sin(x / 4.0) + .8 * noise(x / 2, 1, 5) - min(22.0, max(0, -x - .5) * 2.4)   # the river swings in on the left
    far = lambda x: 58.0 + 2.0 * math.sin(x / 6.0)

    def floor(x, z, px):
        if z > bank(x) and z < far(x):
            return None                                           # the river, painted after
        if abs(z - bank(x)) < .5 or abs(z - far(x)) < .6:
            return "g0"                                           # the wet lip of each bank
        n = fbm(x / 2.4, z / 2.4, 5)
        return "g3" if n > .72 else "g2" if n > .36 else "g1"
    c.ground(0, floor, 160)
    mesa(c, -40.0, -6.0, 66.0, 80.0, 6.5, 21, (-14.0, 1.8), TR)
    mesa(c, 16.0, 50.0, 68.0, 82.0, 7.5, 22, None, TR)
    for k in range(30):                                           # the far bank's trees
        x = -50 + 3.4 * k + 1.0 * (_h(k, 1, 23) - .5)
        tree(c, x, far(x) + 2 + 4 * _h(k, 2, 23), 4.2 + 1.8 * _h(k, 3, 23), ("g0", "g1", "g2"), TR, 800 + k)
    # the plank jetty out on the left, an L as on the map
    deck(c, -9.5, 23.0, -.5, 24.6, .35, (), ("w0", "w1"), "t0", ("t0", "w0"))
    deck(c, -9.5, 24.6, -8.0, 30.0, .35, (), ("w0", "w1"), "t0", ("t0", "w0"))
    for x, z, h, sd in ((-6.0, 15.5, 3.0, 1), (-11.5, 27.0, 3.4, 2), (6.0, 44.0, 3.0, 3), (17.0, 47.0, 3.2, 4), (-3.0, 36.0, 2.8, 5)):
        willow(c, x, z, h, 0, sd)
    # the river: still water mirroring the far bank and the sky, lily pads on it
    water(a, c, hz, ("b0", "b1", "b2"), {"white": "b2", "sk3": "b2", "moon": "moon", "g2": "b1", "g3": "b1", "r3": "b2", "r2": "b1"}, .80, 8)
    for k in range(26):
        x, z = -14 + 40 * _h(k, 1, 41), 10 + 44 * _h(k, 2, 41)
        if not (bank(x) + .8 < z < far(x) - .8):
            continue
        X, Y, Z = c.to((x, 0, z))
        rx = max(1, int(.6 * 150 / Z))
        for q in a.ell(X, Y, rx, max(1, rx * .4)):
            if a.get(*q) in ("b0", "b1", "b2"):
                a.set(*q, "g2" if q[1] < Y else "g1")
    B.draw_pads(a, c, ("g0", "g1", "g2", "g3", "white"))
    B.pad_rims(a, "g0", "g1")
    blades(a, sx(-8), sx(30), 76, 13, .25, ("g0", "g1", "g2"), 4, 24)
    blades(a, sx(212), sx(252), 104, 15, -.3, ("g0", "g1", "g2"), 6, 24)
    fireflies(a, 14, (0, 20, W, 100))
    a.wet = {"b0", "b1", "b2"}
    print("  dry floor above pads:", clearance(a, a.wet))
    return a


def stash_crate(c, x, z, s, y=0.0, turn=0.0):
    """One of the smugglers' crates, as at the Grove: slatted wood with a green stencilled band."""
    ct, st = math.cos(turn), math.sin(turn)
    P = lambda u, v, w: (x + u * ct - w * st, y + v, z + u * st + w * ct)

    def side(base, edge, band):
        def p(u, t, px):
            e = s * .1
            if u < e or u > s - e or t < e or t > s - e:
                return edge
            if abs(t - s * .5) < s * .14:
                return band
            return edge if (t / s * 4) % 1 < max(.1, px * 4 / s) else base
        return p
    c.quad(P(0, 0, 0), (s * ct, 0, s * st), (0, s, 0), side("c1", "c0", "lb"))
    if c.view(P(0, 0, 0))[0] > 0:                                # right of us: we see its left side
        c.quad(P(0, 0, s), (s * st, 0, -s * ct), (0, s, 0), side("c0", "t0", "ld"))
    else:
        c.quad(P(s, 0, 0), (-s * st, 0, s * ct), (0, s, 0), side("c0", "t0", "ld"))
    c.quad(P(0, s, 0), (s * ct, 0, s * st), (-s * st, 0, s * ct), lambda u, t, px: "c2" if min(u, t, s - u, s - t) > s * .1 else "c1")


def safari_grove():
    """Smugglers' Grove at the Night Safari's edge: the sandy track through close-packed trees, opening behind the enemy onto
    the clearing where the smugglers' crates still stand stacked among the orange flowers. No lamps: the Grove was left as
    the game has it. Map: data/maps/NightSafari_SmugglersGrove."""
    a = safari_art(dict(p0="c4a060", p1="dcc480", p2="ecdca4", c0="7c5838", c1="a87c50", c2="c89c68", lb="4c8c58", ld="386c48", fl="e08848"),
                   dict(p0="484858", p1="5c5c6c", p2="707084", c0="3c3438", c1="584c4c", c2="706060", lb="2c4c40", ld="203c34", fl="6c4c48"))
    hz = 31
    safari_sky(a, hz, (60, 6))
    c = B.cam(a, 2.4, hz, 150)
    pe, pp = B.pads(c)
    TR = ("t0", "t0", "w0")
    clearing = lambda x, z: math.hypot((x - 15.0) / 15.0, (z - 40.0) / 7.0) < 1
    track = lambda z: 2.0 + .12 * z

    def floor(x, z, px):
        e = abs(x - track(z)) + .6 * (noise(z / 2, 4, 4) - .5)
        if clearing(x, z):
            n = fbm(x / 2.4, z / 2.4, 5)
            if e < 3.0:
                return "p1"
            return "g3" if n > .66 else "g2"
        if e < 3.4 + .04 * z:
            return "p2" if noise(x * 1.2, z * 1.2, 9) > .62 else "p1"
        if e < 3.7 + .04 * z:
            return "p0"
        n = fbm(x / 2.4, z / 2.4, 5)
        return "g2" if n > .5 else "g1"
    c.ground(0, floor, 140)
    # the woods, close-packed all round, leaving the track and the clearing
    for k in range(120):
        x, z = -46 + 92 * _h(k, 1, 51), 16 + 50 * _h(k, 2, 51)
        if clearing(x, z - 2.5) or abs(x - track(z)) < 4.4 or not off_pads(pe, pp, x, z, .5):
            continue
        if z < 50 and sx(140) < c.to((x, 0, z))[0] < sx(250):
            continue                                              # keep the view open to the stash
        tree(c, x, z, 4.8 + 2.2 * _h(k, 3, 51), ("g0", "g1", "g2"), TR, 900 + k, 0, "tall")
    for k in range(26):
        x = -40 + 3.2 * k
        tree(c, x, 57 + 3 * _h(k, 2, 52), 5.6 + 1.6 * _h(k, 3, 52), ("g0", "g1", "g2"), TR, 960 + k, 0, "tall")
    # the stash: crates stacked two and three high, as on the map, and a few on their own
    S = 2.1
    for (x, z, n, tn) in ((16.0, 37.5, 3, 0), (18.1, 37.5, 2, 0), (21.8, 38.6, 2, .25), (9.0, 37.0, 1, -.3), (26.2, 39.5, 1, .4), (24.2, 38.7, 1, .25),
                          (12.0, 39.5, 2, 0)):
        for k in range(n):
            stash_crate(c, x, z, S, k * S, tn if k == n - 1 else 0)
    for x, z in ((7.0, 35.5), (9.5, 35.0), (19.5, 36.5), (24.0, 37.5), (3.5, 36.0), (14.5, 35.8)):
        X, Y, Z = c.to((x, 0, z))
        for i, j in ((0, 0), (1, 0), (-1, 0), (0, -1)):
            a.set(X + i, Y + j - 1, "fl")
        a.set(X, Y - 2, "y1")
    B.draw_pads(a, c, ("p0", "p0", "p1", "p2", "p2"))
    B.pad_rims(a, "p0", "g1")
    blades(a, sx(-8), sx(30), 76, 13, .25, ("g0", "g1", "g2"), 4, 24)
    blades(a, sx(212), sx(252), 104, 15, -.3, ("g0", "g1", "g2"), 6, 24)
    fireflies(a, 16, (0, 14, W, 100))
    print("  dry floor above pads:", clearance(a))
    return a


PLACES = [
    ("tm_mt_batok", "Mt. Batok", mt_batok),
    ("tm_railway_tunnels", "Railway Tunnels", railway_tunnels),
    ("tm_challengers_trail", "Challenger's Trail", challengers_trail),
    ("tm_battle_resort", "Battle Resort", battle_resort),
    ("tm_resort_boardwalk", "Resort Boardwalk", resort_boardwalk),
    ("tm_poketopia_coast_road", "Poketopia Coast Road", poketopia_coast_road),
    ("tm_safari_grassland", "Night Safari: Grassland Trail", safari_grassland),
    ("tm_safari_ridge", "Night Safari: Ridge Trail", safari_ridge),
    ("tm_safari_rainforest", "Night Safari: Rainforest Trail", safari_rainforest),
    ("tm_safari_riverbank", "Night Safari: Riverbank Trail", safari_riverbank),
    ("tm_safari_grove", "Night Safari: Smugglers' Grove", safari_grove),
]

SAT = dict(tm_challengers_trail=.34, tm_safari_rainforest=.30)

# Where each picture is used. MAP_ entries are checked before the map sections.
WHERE = dict(
    tm_mt_batok=["MAPSEC_MT_BATOK"],
    tm_railway_tunnels=["MAPSEC_RAILWAY_TUNNELS"],
    tm_challengers_trail=["MAPSEC_CHALLENGERS_TRAIL"],
    tm_battle_resort=["MAPSEC_BATTLE_RESORT"],
    tm_resort_boardwalk=["MAPSEC_RESORT_BOARDWALK"],
    tm_poketopia_coast_road=["MAPSEC_POKETOPIA_GATE"],
    tm_safari_grassland=["MAP_NIGHT_SAFARI_GRASSLAND_TRAIL", "MAPSEC_NIGHT_SAFARI"],
    tm_safari_ridge=["MAP_NIGHT_SAFARI_RIDGE_TRAIL"],
    tm_safari_rainforest=["MAP_NIGHT_SAFARI_RAINFOREST_TRAIL"],
    tm_safari_riverbank=["MAP_NIGHT_SAFARI_RIVERBANK_TRAIL"],
    tm_safari_grove=["MAP_NIGHT_SAFARI_SMUGGLERS_GROVE"],
)
