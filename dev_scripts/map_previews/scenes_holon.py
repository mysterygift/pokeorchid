"""G15's three Holon previews, drawn from the finished maps: Mirage Forest, Holon Lake and Ashfall Cave. V1, waiting for the owner.

    .venv/bin/python -B dev_scripts/map_previews/scenes_holon.py [OUT_DIR]

Holon's greens are washed out and grey on purpose. No Pokémon in any of them: Heatran is a surprise. The volcano doesn't smoke.
Writes each picture as the game shows it (240x160) and a 2x review sheet, and checks the install limits (15 colours, < 0x1C2 tiles)
the way install.py's convert() does, without writing anything to graphics/.
"""
import math
import os
import sys

from PIL import Image

import kit
from kit import Art, H, W, _h, noise
from persp import Cam, blades
import rock3d as R3
from scenes_sevii import BAYER
from scenes_sevii_old import dim, edges
from scenes_v2 import cumulus
import world
from world import fbm, puff, tree, water

PLACES = [("mirage_forest", "Mirage Forest"), ("holon_lake", "Holon Lake"), ("ashfall_cave", "Ashfall Cave")]
SAT = dict(mirage_forest=.20, holon_lake=.19, ashfall_cave=.40)       # Holon's greens greyer than anywhere else; the lava keeps its heat
GREEN = dict(g0="4c7868", g1="6c9a86", g2="9cbeaa")                     # gTileset_General_Holon's mint, greyed


def dead_tree(c, x, z, h, ramp, seed=1):
    """A bare grey tree: a leaning trunk, four limbs, a twig or two on each."""
    lean = .12 * h * (_h(1, 1, seed) - .5)
    top = (x + lean, h * .52, z)
    c.tube((x, -.05, z), top, h * .07, h * .045, ramp)
    for k in range(4):
        an = -1.15 + 2.3 * k / 3 + .35 * (_h(k, 2, seed) - .5)
        ln = h * (.34 + .16 * _h(k, 3, seed))
        st = (top[0], top[1] - h * .14 * abs(k - 1.5) / 1.5, z)
        q = (st[0] + math.sin(an) * ln, st[1] + math.cos(an) * ln * .9, z - .02 * k)
        c.tube(st, q, h * .032, h * .012, ramp)
        for j in (-1, 1):
            m = [st[i] + (q[i] - st[i]) * (.55 + .15 * j) for i in range(3)]
            a2 = an + .65 * j
            c.tube(tuple(m), (m[0] + math.sin(a2) * ln * .34, m[1] + math.cos(a2) * ln * .34, z), h * .016, h * .007, ramp)


def coral(c, x, z, s, ramp, seed=1):
    """A low clump of pale branching coral."""
    for k in range(5):
        an = -1.0 + .5 * k + .3 * (_h(k, 1, seed) - .5)
        ln = s * (.6 + .5 * _h(k, 2, seed))
        q = (x + math.sin(an) * ln * .7, math.cos(an) * ln, z + .05 * k)
        c.tube((x, 0, z), q, s * .16, s * .09, ramp)
        c.tube(q, (q[0] + math.sin(an * 1.6) * ln * .35, q[1] + ln * .3, q[2]), s * .09, s * .06, ramp)


# ------------------------------------------------------------------ Mirage Forest
def mirage_forest():
    """From the beach on the south coast: the lagoon's shallows and pale coral, a trail winding into a forest that runs on and on,
    the old Power Tree standing over it, dead grey trees in the clearing on the right, and the volcano's terraces climbing to its crater."""
    a = Art(dict(s1="94bcd8", s2="c8dce4", white="f4f8f0", r0="5c4c54", r1="8c6c68", r2="b48c80", r3="d8b4a0", t1="e4d8b0",
                 w0="5c8cb4", w1="98c0d4", c0="a0a0a4", p="ecb8b0", **GREEN))
    hz = 40
    a.bands([(0, "s1"), (28, "s2")])
    cumulus(a, 40, 20, 36, 10, ["s2", "white", "white"], 4)
    c = Cam(a, (0, 5.0, 0), 0, 150, 120, hz)
    gr, trunk, bare = ("g0", "g1", "g2"), ("r0", "r0", "r1"), ["r0", "c0", "c0", "white"]

    # the volcano, far off behind the forest: Mt. Chimney's terraces and a crater lip, no smoke
    VX, VZ = 30.0, 82.0

    def vh(x, z):
        an = math.atan2(z - VZ, x - VX)
        d = math.hypot((x - VX) / 52, (z - VZ) / 30) * (1 + .08 * math.sin(an * 5 + 1) + .05 * math.sin(an * 11))
        h = 33 * max(0, 1 - d) ** 1.15
        h = h - 1.4 * ((h / 4.0) % 1)                             # shelves, as the map's terraces climb
        lip = 24.0 + 1.4 * noise(an * 2.2 + 3, 1, 7) + 4.0 * (z - VZ) / 9      # the near lip lower, so the crater's far wall shows
        h = min(h, lip)
        q = math.hypot((x - VX) / 11.0, (z - VZ) / 8.0)
        if q < 1:
            h = min(h, lip - 9 * (1 - q ** 4))                   # the crater, steep inside
        return h
    def crater(x, y, z):
        if math.hypot((x - VX) / 11.3, (z - VZ) / 8.3) < 1 and z > VZ - 2:
            return "r0" if (y % 1.6) < .4 or y < 20.5 else "r1"
        q = (y + .6 * noise(x * .4, z * .4, 2)) / 4.0 % 1          # the terraces: a lit lip on each shelf, a shadow under it
        return "r3" if q < .16 else "r0" if q > .90 else None
    R3.render(c, lambda x, y, z: (y - vh(x, z)) * .38, ["r0", "r0", "r1", "r2", "r3", "r3"], (4.8, 3.4, 4.8), 4, (-.66, .50, -.5), .45,
              lambda x, y, z, lit: ("r3" if noise(x * .6, z * .6, 3) > .4 else "r2") if lit else "r1", .72, .25, crater, far=150, near=40, rows=(0, hz + 4),
              ambient=.10, shadows=False, haze=lambda col, t, x, y: "r1" if col == "r0" and y > 14 else col)

    cx = lambda z: 2.2 + 2.4 * math.sin(z / 4.5 - 2.6)          # the trail's middle as it winds in
    fe = lambda x: 16.5 + 1.3 * math.sin(x / 3.1 + 1) + .8 * noise(x / 2, 3, 5)      # where the forest starts
    shore = lambda x: 11.6 + .7 * math.sin(x / 2.3) + .5 * noise(x / 1.5, 1, 9) + max(0, -x - 2.5) * .45      # the lagoon reaches in on the left
    glade = lambda x, z: 8.0 < x < 19 and z < 25.5 + 1.2 * math.sin(x)

    def ground(x, z, px):
        if z < shore(x):
            return None
        if z < shore(x) + .25 + px:
            return "white" if noise(x * 2, z, 4) > .4 else "t1"
        if z < fe(x) or (abs(x - cx(z)) < 1.05 + .25 * noise(z, 2, 3) and z < 36):
            return "r3" if noise(x * 1.4, z * 1.2, 8) > .70 else "t1"
        n = fbm(x / 1.6, z / 1.9, 6)
        if glade(x, z):
            return "g2" if n > .44 else "g1"
        return "g1" if n > .46 else "g0"
    c.ground(0, ground, 200)

    for r in range(4):                                            # the canopy rolling away to the volcano's foot
        z = 50 + 7 * r
        x = -z * .9
        while x < z * .9:
            q = _h(int(x), r, 21)
            puff(c, (x, 4.6 + 1.4 * q + .6 * r + .8 * math.sin(x / 9 + r), z), 3.0 + .8 * q, ("g0", "g1", "g2"), 300 + r * 97 + int(x), 1.3)
            x += 3.2
    k = 0
    z = 46.0
    while z > fe(0) - .5:                                         # rows of trees, far to near, with the trail's gap and the glade left open
        x = -z * .95 - 4
        while x < z * .95 + 4:
            k += 1
            jx, jz = 1.2 * (_h(k, 1, 5) - .5), 1.4 * (_h(k, 2, 5) - .5)
            xx, zz = x + jx, z + jz
            if zz > fe(xx) + .4 and not (abs(xx - cx(zz)) < 1.9 and zz < 36) and not glade(xx, zz - 1.5):
                hh = 5.0 + 1.8 * _h(k, 3, 5) + .02 * zz
                tree(c, xx, zz, hh, gr, trunk, k, 0, "tall" if _h(k, 4, 5) > .25 else "round")
            x += 2.3 + .6 * _h(k, 5, 5)
        z -= 2.2

    PX, PZ = -9.0, 27.0                                           # the Power Tree, standing over everything
    c.tube((PX, -.1, PZ), (PX + .2, 7.0, PZ), .66, .46, ["r0", "r0", "r1"])
    for sg in (-1, 1):
        c.tube((PX + .1, 6.0, PZ), (PX + sg * 2.8, 8.0, PZ - .3), .28, .14, ["r0", "r0", "r1"])
    for j, (dx, dy, r) in enumerate(((0, 8.6, 2.5), (-2.6, 7.8, 1.9), (2.6, 8.0, 2.0), (-1.3, 9.6, 1.8), (1.4, 9.5, 1.7), (-3.8, 7.0, 1.3), (3.9, 7.2, 1.3))):
        puff(c, (PX + dx, dy, PZ - .1 * j), r, gr, 400 + j, 1.25)
    sx, sy, _ = c.to((PX, 8.4, PZ))
    for j in range(46):                                           # its pale blossom, as on the map
        x, y = int(sx - 34 + 68 * _h(j, 1, 41)), int(sy - 22 + 36 * _h(j, 2, 41))
        if a.get(x, y) in ("g1", "g2") and c.z[y][x] < PZ + 3:
            a.set(x, y, "white")

    for j, (x, z, h) in enumerate(((10.4, 21.0, 4.4), (13.6, 23.6, 3.9), (16.2, 20.0, 4.6), (12.0, 18.2, 3.4), (18.0, 23.8, 3.8))):
        dead_tree(c, x, z, h, bare, 60 + j)
    R3.render(c, R3.union(R3.ball(14.2, .2, 21.6, .8, .62, .7), R3.ball(9.2, .15, 23.6, .5, .42, .45)), ["r0", "r0", "c0", "c0", "white", "white"], (.6, .5, .6), 3,
              (-.6, .6, -.5), .08, far=28, near=14, small=0, shadows=False, ambient=.06)

    for j in range(14):                                           # pale coral along the shore and out in the shallows
        x = -13 + 28 * _h(j, 1, 13)
        z = shore(x) + (-1.0 if j % 3 == 0 else .3) + .5 * _h(j, 2, 13)
        coral(c, x, z, .34 + .14 * _h(j, 4, 13), ["r2", "p", "p", "white"], j)
    water(a, c, hz, ("w0", "w1", "white"), {"t1": "w1", "r3": "w1", "white": "w1", "p": "w1", "g0": "w0", "g1": "w0", "g2": "w1", "r0": "w0", "r1": "w0", "c0": "w1"}, .80, 6)
    return a


# ------------------------------------------------------------------ Holon Lake
def holon_lake():
    """From the south shore: three tall carved pillars standing out of the still water, the island with its great stone sphere on a plinth,
    a stone dome on the shore either side, and the trees closing it in."""
    a = Art(dict(s1="9cc0dc", s2="cadce6", white="f8fcf8", w0="5a8cb8", w1="98c0dc", c0="5c5e6c", c1="9ca0ac", c2="c8ccd0", k="3c4050",
                 t0="7c6458", p="dca474", **GREEN))
    hz = 44
    a.bands([(0, "s1"), (30, "s2")])
    cumulus(a, 186, 16, 36, 10, ["s2", "white", "white"], 7); cumulus(a, 40, 20, 26, 8, ["s2", "white", "white"], 3)
    c = Cam(a, (0, 3.4, 0), 0, 135, 120, hz)
    gr, trunk, stone = ("g0", "g1", "g2"), ("t0", "t0", "k"), ["k", "k", "c0", "c0", "c1", "c2"]
    E = lambda x, z: math.hypot((x - 14.0) / 4.6, (z - 18.5) / 4.6) < 1 + .1 * noise(x, z, 2)      # the east dome's bit of shore
    R = lambda x, z: 2.0 if E(x, z) else math.hypot(x / 16.0, (z - 23) / 13.0) + .07 * (noise(x / 2.5, z / 2.5, 5) - .5)
    IX, IZ = .8, 18.6
    PILLARS = ((-7.0, 14.0), (5.4, 13.2), (-4.6, 27.0))
    isle = lambda x, z: math.hypot((x - IX) / 4.6, (z - IZ) / 2.6) + .06 * (noise(x, z, 3) - .5)

    def land(x, z, px):
        q = isle(x, z)
        if q < 1:
            if q > .955 - px * 1.5:
                return "t0"
            return "p" if _h(int(x * 3), int(z * 3), 7) > .93 else "g2" if noise(x, z, 6) > .45 else "g1"
        if R(x, z) < 1:
            return None
        if R(x, z) < 1.012 + px * .5 or (E(x, z) and not E(x - .3 - px, z - .3 - px)):
            return "t0"
        n = fbm(x / 2, z / 2.2, 6)
        return "p" if _h(int(x * 2), int(z * 2), 9) > .985 else "g2" if n > .50 else "g1" if n > .28 else "g0"
    c.ground(0, land, 90)

    for r in range(3):                                            # the trees closing round the far shore
        z0 = 37 + 3.2 * r
        x = -36.0 + 1.4 * r
        while x < 36:
            q = _h(int(x * 3), r, 31)
            puff(c, (x, 3.4 + 1.2 * r + q, z0 + 4), 2.6 + .5 * q, ("g0", "g0", "g1"), 500 + int(x * 2) + r * 71, 1.25)
            x += 2.2
    for j in range(40):
        x = -34 + 68 * j / 39 + 1.2 * (_h(j, 1, 33) - .5)
        z = 36.5 + 6 * _h(j, 2, 33)
        tree(c, x, z, 5.4 + 1.6 * _h(j, 3, 33), gr, trunk, 600 + j, 0, "tall")
    for j, (x, z, h) in enumerate(((-15.5, 11.5, 5.4), (-18, 14.5, 6.0), (17.5, 15.6, 5.8), (20, 19, 6.2))):
        tree(c, x, z, h, gr, trunk, 700 + j, 0, "tall")

    def dome(x, z, r, seed):
        """A low stone dome with a dark doorway facing us."""
        door = R3.tunnel(x - .1 * r, z - r * .55, .32 * r, .78 * r, 0, r * .8)
        shape = R3.cut(R3.union(R3.ball(x, 0, z, r, r * .95, r * .8), R3.ball(x + .6 * r, 0, z + .2, r * .6, r * .62, r * .55), R3.ball(x - .7 * r, 0, z + .3, r * .5, r * .5, r * .5)), door)
        R3.render(c, shape, stone, (.9 * r / 1.6, .7 * r / 1.6, .9 * r / 1.6), seed, (-.6, .6, -.5), .14 * r, far=z + 3 * r, near=z - 2 * r, ambient=.06, shadows=False,
                  dark=lambda px, py, pz: "k" if door(px, py, pz) < .15 and pz > z - r * .65 else None)
    dome(-14.5, 31.5, 2.8, 4)
    dome(11.2, 18.8, 2.0, 8)

    c.box(IX - 1.0, 0, IZ - .8, IX + 1.0, .45, IZ + .8, lambda u, t, px: "c1" if t > .32 else "c0", lambda *_: "c1", lambda *_: "k", lambda *_: "c2")      # the plinth
    c.box(IX - .62, .45, IZ - .48, IX + .62, .72, IZ + .48, lambda u, t, px: "c0", lambda *_: "c1", lambda *_: "k", lambda *_: "c1")
    c.sphere((IX, 1.82, IZ), 1.15, ["c0", "c1", "c1", "c1", "c2", "c2", "white"])

    def pillar(x, z, h=4.6, r=.42):
        ym, dh, dw = h * .55, .62, .50

        def shaft(s, y, px):
            q = abs(s) / dw + abs(y - ym) / dh
            if q < 1:                                             # the carved diamond: a groove round a sunk face
                return "k" if q > .70 or (s > .1 and q > .55) else "c0" if s > -.2 else "c1"
            if abs(y - h * .86) < .06 or abs(y - h * .16) < .06:
                return "c0"
            return "c2" if s < -.38 else "c1" if s < .42 else "c0"
        c.cyl(x, z, r, -.2, h, shaft)
        rim = lambda s, y, px: "c2" if s < -.3 else "c1" if s < .45 else "c0"
        c.cyl(x, z, r * 1.32, h, h + .32, rim, "c2")
        c.cyl(x, z, r * 1.14, h + .32, h + .44, rim, "c2")
        c.cyl(x, z, r * 1.3, -.2, .28, rim)
    for x, z in PILLARS:
        pillar(x, z)
    ref = dict(g0="w0", g1="w0", g2="w0", t0="w0", p="w0", c0="w0", c1="w1", c2="w1", white="w1", k="w0")
    water(a, c, hz, ("w0", "w1", "white"), ref, .80, 9)
    for x, z in PILLARS:                                          # a ring of ripples round each pillar's foot
        for j in range(48):
            an = 2 * math.pi * j / 48
            sx, sy, _ = c.to((x + .75 * math.cos(an), 0, z + .5 * math.sin(an)))
            if a.get(int(sx), int(sy)) in ("w0", "w1") and math.sin(an) < .2:
                a.set(sx, sy, "white")
    blades(a, -6, 62, 114, 18, lambda x: .4 - x / 90, gr, 4, 40); blades(a, 196, 246, 114, 16, -.3, gr, 6, 26)
    return a


# ------------------------------------------------------------------ Ashfall Cave
def ashfall_cave():
    """Inside the volcano: a brown-rock cave winding away into the dark, two rivers of lava lying level with the floor, and a Strength boulder
    sunk in the nearer one with its top showing, a stepping stone across."""
    a = Art(dict(k="140c10", r0="3c2424", r1="643c34", r2="8c5c48", r3="b48060", r4="e0a46c", l0="b02814", l1="e0501c", l2="f8902c", l3="ffe090",
                 b0="4c4c24", b1="7c7838", b2="aca85c"))
    c = Cam(a, (0, 3.0, 0), -.05, 140, 120, 36)
    cx = lambda z: 3.0 * math.sin(z / 5.0 - .3)                   # the cave's middle as it winds

    def room(x, y, z):
        w = 5.6 + .8 * noise(z / 1.6, y / 2, 5)
        roof = 5.6 + .9 * noise(x / 1.6, z / 1.6, 8)
        return max(abs(x - cx(z)) - w + .07 * y * y, y - roof)
    near_r = lambda x, z: (7.6 + .35 * math.sin(x * .9) + .2 * noise(x, 2, 4), 9.0 + .3 * math.sin(x * .7 + 1) + .2 * noise(x, 5, 4))
    far_r = lambda x, z: (13.4 + .3 * math.sin(x * 1.1 + 2), 14.5 + .25 * math.sin(x * .8))

    def floor(x, y, z, lit):
        if y > .5:
            return None
        for z0, z1 in (near_r(x, z), far_r(x, z)):
            if z0 <= z <= z1:
                if z > z1 - .14:
                    return "r0"                                   # the dark crust on the far bank
                v = noise(x * .7 + z * .2, z * 3.2, 4) * .65 + noise(x * 2.2, z * 6, 5) * .35
                if z < z0 + .16:
                    return "l3" if v > .4 else "l2"
                return "l3" if v > .78 else "l2" if v > .58 else "l1" if v > .36 else "l0"
            if z1 <= z < z1 + .3:
                return "r1"
        n = noise(x * 1.1, z * 1.1, 4)
        if _h(int(x * 7), int(z * 7), 3) > .94:
            return "r1"                                           # ash and grit
        return "r3" if n > .56 else "r2"
    floor_f = lambda x, y, z: (y - .05 * noise(x, z, 3)) * .85
    lumps = [R3.ball(x, 0, z, r, r * .8, r) for x, z, r in ((-3.2, 11.2, .55), (5.0, 11.8, .45), (-1.8, 17.5, .5), (1.2, 6.2, .32), (-4.0, 6.6, .4))]
    R3.render(c, R3.union(lambda x, y, z: -room(x, y, z) * .6, floor_f, *lumps), ["r0", "r0", "r1", "r2", "r3", "r3"], (2.2, 1.7, 2.2), 9, (-.10, .42, -.75), .26,
              floor, .7, .28, far=40, near=1.2, floor=-2, shadows=False, ambient=.06)
    BX, BZ = 1.4, 8.3                                             # the sunk boulder: only its top above the lava
    boulder = set()
    before = {(x, y): a.get(x, y) for y in range(H) for x in range(W)}
    R3.render(c, R3.ball(BX, -.30, BZ, .95, .80, .85), ["b0", "b0", "b0", "b1", "b2", "b2"], (.5, .5, .5), 11, (-.5, .6, -.6), .06, far=14, near=3, small=0,
              shadows=False, ambient=.05, floor=0.0)
    for y in range(H):
        for x in range(W):
            if a.get(x, y) in ("b0", "b1", "b2") and before[x, y] != a.get(x, y):
                boulder.add((x, y))
    for y in range(H):
        for x in range(W):
            if c.z[y][x] > 1e8:
                a.set(x, y, "k")
                c.z[y][x] = 40
    lava = {(x, y) for y in range(H) for x in range(W) if a.get(x, y) in ("l0", "l1", "l2", "l3")}
    for x, y in boulder:                                          # it darkens with the heat just above the line, and crust gathers round it
        if any((x, y + j) in lava for j in (1, 2)):
            a.set(x, y, "b0")
        for i, j in ((-1, 0), (1, 0), (0, 1), (-1, 1), (1, 1)):
            if (x + i, y + j) in lava and (x + i, y + j) not in boulder:
                a.set(x + i, y + j, "r0")
    for j in range(16):                                           # bits of crust drifting
        x, y = int(W * _h(j, 1, 51)), int(60 + 52 * _h(j, 2, 51))
        if all((x + i, y) in lava for i in range(4)):
            a.rect(x, y, 3 if j % 2 else 2, 1, "r0")
    glow = {}                                                     # the lava's light on the rock above it
    for x, y in lava:
        for j in range(1, 16):
            if (x, y - j) not in lava:
                glow[x, y - j] = max(glow.get((x, y - j), 0), 1 - j / 16)
    up = {"r1": "r2", "r2": "r3", "r3": "r4", "r0": "r1"}
    for (x, y), v in glow.items():
        k = a.get(x, y)
        if k in up and (x, y) not in boulder and BAYER[y % 4][x % 4] / 16 < v * .85 - .1:
            a.set(x, y, up[k])
    down = {"r4": "r3", "r3": "r2", "r2": "r1", "r1": "r0", "r0": "k", "l3": "l2", "l2": "l1", "l1": "l0", "l0": "r0", "b2": "b1", "b1": "b0", "b0": "r0"}
    dim(a, down, lambda x, y: max(0, edges(x, y, 62, 16, 30, 1.8) - .35) + max(0, (c.z[y][x] - 16) / 5.5), ("k",))
    for j in range(26):                                           # sparks on the hot air
        x, y = int(W * _h(j, 1, 9)), int(4 + 76 * _h(j, 2, 9))
        if a.get(x, y) in ("k", "r0", "r1"):
            a.set(x, y, "l2" if j % 3 else "l1")
    return a


# ------------------------------------------------------------------ checks and output
def check(png):
    """The install limits, as install.py's convert() counts them: colours in the picture band, and 8x8 tiles with the name box's."""
    import install
    art = Image.open(png).convert("RGB").crop((0, 24, 240, 136))
    px = art.load()
    cols = sorted({tuple(v >> 3 for v in px[x, y]) for y in range(112) for x in range(240)}, key=lambda c: (sum(c), c))
    num = {c: i + 1 for i, c in enumerate(cols)}
    box, _, boxmap = install.load(os.path.join(install.OLD, "rocket_hideout"))
    tiles, where = [(0,) * 64], {(0,) * 64: 0}

    def add(t):
        for f, q in install.flips(t):
            if q in where:
                return
        where[t] = len(tiles)
        tiles.append(t)
    for y in range(20):
        for x in range(30):
            if 3 <= y < 17:
                add(tuple(num[tuple(v >> 3 for v in px[x * 8 + i, (y - 3) * 8 + j])] for j in range(8) for i in range(8)))
            else:
                e = boxmap[y * 32 + x]
                add(dict(install.flips(install.tile(box, e & 0x3FF)))[e & 0xC00])
    return len(cols), len(tiles), len(cols) <= 15 and len(tiles) < install.LIMIT


if __name__ == "__main__":
    out = sys.argv[1] if len(sys.argv) > 1 else os.path.join(os.path.dirname(os.path.abspath(__file__)), "mockups", "holon")
    os.makedirs(out, exist_ok=True)
    R3.DITHER, kit.SOFT_BANDS = .05, True                          # as for the other newer scenes
    shots = []
    for key, name in PLACES:
        art = globals()[key]()
        world.finish(art, SAT[key])
        shot = kit.frame(art, name)
        path = os.path.join(out, key + ".png")
        shot.save(path)
        shots.append(shot)
        n, t, ok = check(path)
        print("%-14s %2d colours, %3d tiles (limit %d), checker %.1f%%  %s" % (key, n, t, 0x1C2, kit.stats(art)[2], "ok" if ok else "OVER"))
    sheet = Image.new("RGB", (2 * 480 + 36, (len(shots) + 1) // 2 * 332 + 12), (52, 56, 66))
    for i, im in enumerate(shots):
        sheet.paste(im.resize((480, 320), Image.NEAREST), (12 + i % 2 * 492, 12 + i // 2 * 332))
    sheet.save(os.path.join(out, "sheet.png"))
