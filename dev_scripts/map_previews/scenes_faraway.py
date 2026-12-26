"""G18's Faraway Forest preview, drawn from G18's map mockups (the map isn't built yet). V1, waiting for the owner.

    .venv/bin/python -B dev_scripts/map_previews/scenes_faraway.py [OUT_DIR]

From the way in at the foot of the map, looking north into the gathering clearing: flat grey slabs breaking through the grass,
the one big grey boulder in the middle, a dead tree, and Holon's tall tiered trees and round ones closing in on every side, so only
a scrap of sky shows. Holon's greens greyed as in scenes_holon. No Pokémon: Mew is the surprise.
"""
import math
import os
import sys

from PIL import Image

import kit
from kit import Art, H, W, _h, noise
from persp import Cam, blades
import rock3d as R3
from scenes_holon import GREEN, check, dead_tree
import world
from world import fbm, puff, tree

PLACES = [("faraway_forest", "Faraway Forest")]
SAT = dict(faraway_forest=.20)

# the slabs: (x, z, half-width, half-depth), lying in the clearing's grass as on the map
SLABS = [(-4.6, 9.2, .55, .30), (-3.7, 9.9, .32, .2), (-1.4, 8.0, .42, .24), (2.3, 8.6, .5, .28), (3.2, 9.4, .3, .2), (5.4, 10.8, .45, .26),
         (-6.2, 12.6, .5, .28), (-2.6, 12.0, .36, .22), (-1.9, 12.7, .28, .18), (2.8, 12.4, .4, .24), (3.6, 13.1, .3, .2), (6.4, 14.5, .42, .24),
         (-5.0, 16.4, .44, .26), (-3.3, 17.6, .3, .2), (4.0, 17.0, .42, .26), (5.0, 17.9, .3, .18), (-1.8, 20.4, .4, .24), (2.6, 20.8, .36, .22),
         (.4, 6.6, .36, .2), (-.6, 23.4, .4, .24), (4.6, 23.0, .34, .2), (-4.4, 22.4, .34, .2), (1.2, 11.0, .26, .16), (-7.4, 19.5, .36, .22)]


def faraway_forest():
    a = Art(dict(s1="a8c4d0", s2="d4e2e4", white="f4f8f0", k="34403c", d0="3c5e56", r0="5c4c54", r1="8c6c68",
                 c0="606878", c1="8c94a4", c2="b8c0cc", c3="dce0e8", g3="bcd8c8", **GREEN))
    hz = 22
    a.bands([(0, "s1"), (12, "s2")])
    c = Cam(a, (0, 3.4, 0), 0, 118, 120, hz)
    gr, deep, far_ = ("d0", "g0", "g2"), ("d0", "g0", "g1"), ("k", "d0", "g0")
    trunk = ("k", "r0", "r1")
    rock = ["c0", "c0", "c0", "c1", "c1", "c2"]

    clear = lambda x, z: math.hypot(x / (7.6 + .03 * z * z / 10), (z - 15) / 10.5) + .08 * noise(x / 2, z / 2, 3)   # the clearing, < 1 inside

    def slab_at(x, z):
        for sx, sz, w, d in SLABS:
            u, v = (x - sx) / w, (z - sz) / d
            q = u * u + v * v + .12 * noise(x * 3, z * 3, 7)
            if q < 1.35:
                return u, v, q
        return None

    def ground(x, z, px):
        s = slab_at(x, z)
        if s and s[2] > 1.0 and s[0] > -.3 and s[1] < .1:
            return "g0"                                           # a slab's shadow on the grass, right and towards us
        n = fbm(x / 1.1, z / 1.3, 6)
        if clear(x, z) < 1:
            return "g3" if n > .70 else "g2" if n > .34 else "g1"
        return "g2" if n > .62 else "g1" if n > .3 else "g0"
    c.ground(0, ground, 120)

    # the slabs: low, rounded, a lit top and a dark side, as G18's V2 piece
    flat = [R3.ball(sx, -.08, sz, w * 1.25, .2, d * 1.6) for sx, sz, w, d in SLABS]
    R3.render(c, R3.union(*flat), ["c0", "c0", "c0", "c1", "c2", "c2"], (.9, .6, .9), 13, (-.6, .7, -.4), .04, far=30, near=3, small=0,
              shadows=False, ambient=.1)

    # the big grey boulder the Pokémon gather round, a little left of the middle, a smaller one by it
    R3.render(c, R3.union(R3.ball(-.4, -.3, 15.2, 2.1, 2.2, 1.7), R3.ball(-.3, 1.2, 15.3, 1.1, 1.6, .9), R3.ball(1.4, -.3, 14.4, .8, .9, .7)), rock, (2.4, 2.0, 2.4), 5,
              (-.6, .62, -.5), .10, far=24, near=10, small=0, shadows=False, ambient=.08)
    R3.render(c, R3.union(R3.ball(-6.6, -.1, 13.0, .7, .62, .6), R3.ball(6.0, -.1, 9.6, .55, .5, .5)), rock, (.6, .5, .6), 9,
              (-.6, .62, -.5), .1, far=16, near=6, small=0, shadows=False, ambient=.08)

    # the forest beyond, row on row, and the canopy over it, so only a scrap of sky shows in the middle
    for r in range(4):
        z = 40 + 6 * r
        x = -z * 1.0
        while x < z * 1.0:
            q = _h(int(x), r, 21)
            puff(c, (x, 3.6 + 1.2 * q + .5 * r + 4.0 * min(1, abs(x) / 24) ** 2, z), 2.6 + .7 * q, far_, 300 + r * 97 + int(x), 1.25)
            x += 3.0
    k = 0
    for z in (34.0, 30.5, 27.0, 24.5):                            # the trees ringing the far side of the clearing
        x = -26.0
        while x < 26:
            k += 1
            xx, zz = x + 1.2 * (_h(k, 1, 5) - .5), z + 1.4 * (_h(k, 2, 5) - .5)
            if clear(xx, zz) > 1.05:
                tall = _h(k, 4, 5) > .35
                tree(c, xx, zz, 5.6 + 1.8 * _h(k, 3, 5) + (1.4 if tall else 0), gr if zz < 26 else far_, trunk, k, 0, "tall" if tall else "round")
            x += 2.6 + .9 * _h(k, 5, 5)
    for j, (x, z, h, kind) in enumerate(((-9.6, 21.0, 7.0, "tall"), (-8.8, 16.5, 5.6, "round"), (-10.2, 12.0, 7.4, "tall"), (-8.6, 8.0, 6.0, "tall"),
                                         (9.4, 21.5, 6.8, "tall"), (8.8, 17.4, 5.4, "round"), (10.4, 13.0, 7.6, "tall"), (8.8, 8.6, 6.0, "round"),
                                         (-12.5, 17.0, 7.8, "tall"), (12.8, 17.6, 7.6, "tall"), (-6.8, 24.0, 5.8, "round"), (6.6, 25.0, 6.4, "tall"),
                                         (2.0, 26.5, 7.0, "tall"), (-2.6, 27.5, 6.4, "round"))):
        tree(c, x, z, h, gr, trunk, 700 + j, 0, kind)                 # the clearing's own edge, tall tiered trees among round ones
    dead_tree(c, 4.6, 19.6, 3.8, ["k", "r0", "r0", "r1"], 61)       # Mirage Forest's dead trees, one in the clearing
    for j, (x, z, h, kind) in enumerate(((-6.4, 5.0, 7.6, "tall"), (6.6, 4.8, 7.8, "tall"), (-5.4, 3.0, 6.4, "round"), (5.2, 2.8, 6.2, "round"))):
        tree(c, x, z, h, ("k", "d0", "g0"), trunk, 800 + j, 0, kind)              # the two trees either side of the way in, framing it
    for j in range(16):                                           # the canopy closing overhead at the top corners
        sg = -1 if j % 2 else 1
        x = sg * (5.0 + 7.0 * _h(j, 1, 61))
        puff(c, (x, 6.4 + 1.6 * _h(j, 2, 61), 6.0 + 9 * _h(j, 3, 61)), 2.0 + .9 * _h(j, 4, 61), ("k", "d0", "g0"), 900 + j, 1.3)

    blades(a, 160, 212, 80, 12, -.25, ("g0", "g1", "g3"), 6, 22)                   # a patch of tall grass at the clearing's edge, only scenery
    blades(a, -8, 40, 114, 16, .35, ("d0", "g0", "g1"), 4, 30); blades(a, 200, 248, 114, 16, -.35, ("d0", "g0", "g1"), 8, 30)
    for j in range(18):                                           # motes in the still air, where light gets through
        x, y = int(80 + 80 * _h(j, 1, 71)), int(20 + 40 * _h(j, 2, 71))
        if a.get(x, y) in ("g0", "d0"):
            a.set(x, y, "g2")
    return a


if __name__ == "__main__":
    out = sys.argv[1] if len(sys.argv) > 1 else os.path.join(os.path.dirname(os.path.abspath(__file__)), "mockups", "faraway")
    os.makedirs(out, exist_ok=True)
    R3.DITHER, kit.SOFT_BANDS = .05, True
    for key, name in PLACES:
        art = globals()[key]()
        world.finish(art, SAT[key])
        shot = kit.frame(art, name)
        path = os.path.join(out, key + ".png")
        shot.save(path)
        n, t, ok = check(path)
        print("%-14s %2d colours, %3d tiles (limit %d), checker %.1f%%  %s" % (key, n, t, 0x1C2, kit.stats(art)[2], "ok" if ok else "OVER"))
        shot.resize((720, 480), Image.NEAREST).save(os.path.join(out, key + "_3x.png"))
