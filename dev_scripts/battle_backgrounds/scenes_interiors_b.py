"""Story interiors, part B: the Power Plant's halls, the Desalination Plant's halls, Tosa Port's cold store and
Ashfall Cave. Each is drawn from its finished map, in the colours of its own tileset:

  in_power_plant  the turbine hall (PowerPlant_Hall_1F, gTileset_PowerPlantInside): pale grey-green tiles, the tan
                  panelled wall with its cream top and brown skirting, orange turbines in tiers on cream plinths with
                  green lights in their vents, blue-grey canisters and a control desk. One picture for every room
                  inside the plant.
  in_desal        the reverse-osmosis halls (DesalinationPlant_FilterHall and _ValveHall, gTileset_DesalinationInside):
                  the olive ribbed floor, the grey metal wall with its white trim and control cabinets, a railed tank
                  of water, and a row of white pressure vessels joined by a pipe, each with its pink panel. One
                  picture for all four halls.
  in_cold_store   Tosa Port's cold store (ColdStorageTest, gTileset_ColdStorage): the frosted back wall with its fan
                  units and blue pipes, grey steel plates and sheet ice on the floor, shipping containers in red,
                  blue and yellow with snow on their roofs and icicles on their lips, crates and a cone.
  in_ashfall      Ashfall Cave in Holon (AshfallCave_1F to B4F, gTileset_Ashfall): pale ash on the floor with darker
                  drifts, mauve-brown rock, and lava in slots at the foot of the rock as on B2F, a lava pool beyond.

All are indoors or underground, so none has a night. All four use fork A's camera (scenes_interiors_a.py: eye 2.4,
horizon 16, the back wall at 13.5), shared by every story interior; props behind the enemy stand flat against the wall.
"""
import math

import bbkit as B
import rock3d as R3
from bbkit import BArt, H, W, _h, noise, sx
from scenes_sevii_caves import dim, grain, keep_pads, off_pads, put_back, rim, rocks, underground
from scenes_tosa_more import clearance
from scenes_tosa_towns import autofit
from world import fbm

CAM_H, HZ, F = 2.4, 16, 150.0                                     # fork A's camera, shared by every story interior
S, WZ = 1.6, 13.5                                                 # one map square; the back wall (about 15 squares across)


def X(v, z):
    """The world x that shows at visible-screen x v, at depth z."""
    return (v - 120) / F * z


def tiles(x, z, px, size, grout, face, lit=None, shade=None):
    """Square floor tiles: a grout line on two sides (it fades out where a pixel is bigger than the line), a lit
    top-left corner and a shaded bottom-right one where they're big enough to show."""
    u, v = (x + 200) % size, (z + 200) % size
    gw = max(.05, px * .9)
    if px < size * .5 and (u < gw or v < gw):
        return grout
    if lit and px < size * .18 and u < size * .3 and v > size * .7:
        return lit
    if shade and px < size * .18 and u > size * .72 and v < size * .28:
        return shade
    return face


def shadow_on_floor(c, x0, z0, x1, z1, k, dx=.5, dz=-.35):
    """A flat shadow on the floor, thrown right and towards us."""
    c.quad((x0 + dx, .001, z0 + dz), (x1 - x0, 0, 0), (0, 0, z1 - z0), lambda s_, t, px: k)


# ------------------------------------------------------------------ the Power Plant
def power_plant():
    """The Power Plant's turbine hall, as PowerPlant_Hall_1F draws it: orange turbines in tiers on cream plinths
    along the back, green light in their vents, the tan panelled wall with its rows of rivets, cream top and brown
    skirting, blue-grey canisters with a red mark, a control desk with a green screen, and the pale grey-green tiled
    floor. Maps: every room inside the plant."""
    a = BArt(dict(n0="414a6a", n1="5a627b",
                  f0="83948b", f1="acbdac", f2="cdcdcd", f3="d5ded5",
                  w0="7b6a52", w1="947b6a", w2="acac8b", w3="c5c5a4", w4="dedec5", w5="f6f6de",
                  t0="7b5231", t1="b47341", t2="d58b41", t3="e69c41", t4="eebd8b", t5="f6d5ac",
                  g0="5a9c41", g1="9cd552", g2="d5eea4",
                  c0="6a7b94", c1="94a4bd", c2="bdcdde", rd="d55a41"))
    c = B.cam(a, CAM_H, HZ, F)
    a.cam = c
    WH = 3.6                                                      # the back wall's height: two squares and a bit

    def wall(s_, t, px):
        x = s_ - 60.0
        if t > WH - .3:
            return "w5" if t > WH - .12 else "w4"                 # the cream top
        if 2.1 < t < 2.4:
            return "w5" if t > 2.32 else "w4" if t > 2.2 else "w1"   # the ledge between the lower and upper panels
        if t < .35:
            return "w0" if t < .1 else "w1"                       # the brown skirting
        if t < .45:
            return "f1"
        u = (x + 200) % 1.6
        if abs(u - .8) < max(.07, px * .6) and (t * 5) % 1 < .5 and px < .12:
            return "w1"                                           # a row of rivets in each panel
        if u < max(.06, px * .5):
            return "w1"                                           # the seam between panels
        return "w3" if t > WH - .55 or 1.9 < t < 2.1 else "w2"
    c.quad((-40.0, 0, WZ), (80.0, 0, 0), (0, WH, 0), wall)
    c.quad((-40.0, WH, WZ), (80.0, 0, 0), (0, 0, -WZ + 2), lambda s_, t, px: "n1" if (WZ - t) % (2 * S) > max(.1, px) else "n0")

    def plinth(x0, z0, x1, z1, h=.22):
        def top(s_, t, px):
            w, d = x1 - x0, z1 - z0
            e = min(s_, w - s_, t, d - t)
            if e < max(.07, px * .8):
                return "w3"
            if px < .1 and min(s_, w - s_) < .45 and min(t, d - t) < .45 and abs(min(s_, w - s_) - min(t, d - t)) < .08:
                return "w2"                                       # the bolts in the corners, on the diagonal
            return "w5" if s_ < .4 or t > d - .4 else "w4"
        c.box(x0, 0, z0, x1, h, z1, lambda s_, t, px: "w2" if t > .08 else "w1", lambda s_, t, px: "w3",
              lambda s_, t, px: "w2", top)

    def turbine(x, z, r):
        """Tiers: the wide drum with its dark slots and green lights, a band of panels, a narrower drum, the dome
        rings and the dark hub on top. Lit from the left; each tier's lip is lit and each tier's foot, where it stands
        on the one below, is in shadow, so the tiers part."""
        k = .78 * min(1.0, r / 2.0)                              # the tiers' heights: kept below the eye so the tiers' tops show
        h0 = .22
        hs = lambda y: h0 + y * k
        side = lambda s_, y, y0, y1: ("t5" if y > y1 - .07 * k and s_ < .3 else "t0" if y < y0 + .06 * k and y0 > h0
                                      else "t4" if s_ < -.5 else "t0" if s_ > .82 else "t1" if s_ > .38 else "t3")
        tiers = [(1.0, 0, 1.0), (.88, 1.0, 1.42), (.66, 1.42, 1.74), (.46, 1.74, 1.96)]
        for n, (f, y0, y1) in enumerate(tiers):
            Y0, Y1 = hs(y0), hs(y1)

            def paint(s_, y, px, Y0=Y0, Y1=Y1, n=n):
                if n == 0 and abs((s_ * 7 + 7) % 1 - .5) < .16 and Y0 + .14 * k < y < Y0 + .78 * k:
                    return "g1" if y > Y0 + .56 * k else "n0"     # the vents: green light over dark slots
                if n == 1 and abs((s_ * 4 + 4) % 1 - .5) < .07 and y < Y1 - .07 * k:
                    return "t1"                                   # the joints between the band's panels
                if n == 1 and abs(y - (Y0 + Y1) / 2) < .045 * k and abs(s_) < .75:
                    return "g2"
                return side(s_, y, Y0, Y1)
            c.cyl(x, z, r * f, Y0, Y1, paint, "t4" if n < 3 else "t5")
        c.cyl(x, z, r * .26, hs(1.96), hs(2.04), lambda s_, y, px: "t0", "n0")     # the dark hub
    def canister(x, z, r=.55, h=2.0):
        def side(s_, y, px):
            if y > h - .12:
                return "c2" if s_ < .3 else "c1"
            if .75 < y < 1.3 and abs(s_) < .45:
                return "rd" if abs(s_ + .05 - (y - .75) * .4) < .1 else "n0"   # the dark label and its red flash
            return "c2" if s_ < -.4 else "c0" if s_ > .55 else "c1"
        c.cyl(x, z, r, 0, h, side, "c2")
        c.cyl(x, z, .08, h, h + .14, lambda s_, y, px: "rd", "rd")

    def desk(x0, z0, x1, z1, h=.95):
        """The control desk with its green screen, white and pale grey."""
        w = x1 - x0
        c.box(x0, 0, z0, x1, h, z1, lambda s_, t, px: "w4" if t > h - .2 else "w3" if (s_ % .5) > .08 else "w2",
              lambda s_, t, px: "w4", lambda s_, t, px: "w2",
              lambda s_, t, px: "g2" if .2 < s_ < w - .2 and t > .25 else "w5")
        c.box(x0 + .2, h, z1 - .35, x1 - .2, h + .75, z1 - .1,
              lambda s_, t, px: ("g0" if t < .1 or s_ < .1 or s_ > w - .5 else "g1" if (t * 6) % 1 > .35 else "g2"),
              lambda s_, t, px: "w3", lambda s_, t, px: "w2", lambda s_, t, px: "w5")

    c.ground(0, lambda x, z, px: tiles(x, z, px, .8, "f1", "f2", "f3", "f1") if z < WZ else None, 200)
    TU = [(-5.3, 8.3, 2.0), (-2.4, 11.3, 1.7)]                  # the turbines in a row, receding along the left
    PL = [(x - r - .5, z - r - .45, x + r + .5, z + r + .45) for x, z, r in TU]
    for p in PL:
        shadow_on_floor(c, *p, "f1", .35, -.3)
    # against the wall right of the turbines (behind the enemy): canisters and the control desk, backed to the wall
    for x in (2.2, 3.3):
        canister(x, WZ - .42, .4, 1.7)
    desk(4.6, WZ - .55, 7.2, WZ - .02)
    canister(8.3, WZ - .42, .4, 1.7)
    for p, (x, z, r) in sorted(zip(PL, TU), key=lambda q: -q[1][1]):
        plinth(*p)
        turbine(x, z, r)
    B.draw_pads(a, c, ("f0", "f1", "f2", "f3", "w5"))
    B.pad_rims(a, "f0", "f1")
    underground(a, {"f0", "f1", "f2", "f3"})
    print("  floor above pads:", clearance(a))
    autofit(a, "in_power_plant", must=("n0",))
    return a


# ------------------------------------------------------------------ the Desalination Plant
def desal():
    """The reverse-osmosis halls, as DesalinationPlant_FilterHall and _ValveHall draw them: the olive ribbed floor with
    its darker border along the wall, the grey metal wall with its white trim, a navy foot and a row of control
    cabinets, a railed tank of water on the left, and three white pressure vessels joined by a pipe, each with its
    pink panel. Maps: the plant's four halls."""
    a = BArt(dict(n0="414a6a", n1="62627b",
                  f0="6a7b41", f1="839473", f2="acb494", f3="c5cdac", f4="dedec5",
                  m0="6a7b7b", m1="8b94a4", m2="acb4bd", m3="dedede", m4="ffffff",
                  q0="29418b", q1="39529c", q2="6a83d5", q3="acc5e6",
                  v0="8b94bd", v1="a4acde", v2="d5def6",
                  p0="bd6252", p1="cd837b", p2="deaca4", p3="eed5cd", y0="e6c552"))
    c = B.cam(a, CAM_H, HZ, F)
    a.cam = c
    WH = 3.6

    def wall(s_, t, px):
        x = s_ - 40.0
        if t > WH - .45:
            return "m4" if t > WH - .2 else "m3"                  # the white trim along the top
        if t < .3:
            return "n0" if t < .12 else "n1"                      # the navy foot
        if t < 1.2:
            return "m0" if (x + 200) % 2.4 > max(.06, px * .5) else "n1"   # the darker lower band
        if 1.2 <= t < 1.32:
            return "m2"
        u = (x + 200) % 2.4
        if u < max(.06, px * .5):
            return "m0"                                           # the seams between the wall's sheets
        return "m2" if t > WH - .7 else "m1"
    c.quad((-40.0, 0, WZ), (80.0, 0, 0), (0, WH, 0), wall)
    c.quad((-40.0, WH, WZ), (80.0, 0, 0), (0, 0, -WZ + 2), lambda s_, t, px: "m2" if (WZ - t) % (2 * S) > max(.1, px) else "m0")

    def ribbed(x, z, px):
        if z > WZ - .5:
            return "f0" if z > WZ - .15 else "f1"                 # the darker border along the wall
        u, v = (x + 200) % .8, (z + 200) % .8
        if px < .4 and (u < max(.05, px * .9) or v < max(.05, px * .9)):
            return "f1"
        if px < .07 and int((x + 200) / .2) % 2 and int((z + 200) / .2) % 2 == 0:
            return "f3"                                           # the ribs: a fine pattern of raised dots
        return "f2"
    c.ground(0, lambda x, z, px: ribbed(x, z, px) if z < WZ else None, 200)

    # the control cabinets along the wall, right of the enemy
    def cabinet(x0, w, d=.45, h=2.0, n=0):
        z1 = WZ - .02
        def front(s_, t, px):
            if s_ < max(.05, px) or s_ > w - max(.05, px) or t > h - .1:
                return "n1"
            if t < .2:
                return "m0"
            if 1.15 < t < 1.75 and .15 < s_ < w - .15:            # the dials and lamps
                u = (s_ - .15) / (w - .3)
                if 1.45 < t < 1.7:
                    return ("p1", "y0", "q2")[int(u * 3) % 3] if (u * 9) % 1 < .55 else "v1"
                return "n1" if (u * 6) % 1 < .3 else "v2"
            if .35 < t < 1.0 and .2 < s_ < w - .2:
                return "v1" if (t * 8) % 1 > .3 else "v0"         # the vents below
            return "v2"
        c.box(x0, 0, z1 - d, x0 + w, h, z1, front, lambda s_, t, px: "v1", lambda s_, t, px: "v0", lambda s_, t, px: "m3")
    for k, x in enumerate((2.6, 3.75, 4.9, 8.0, 9.15)):
        cabinet(x, 1.1, n=k)

    # the railed tank of water on the left, sunk into the floor with a pale rim
    TX0, TX1, TZ0, TZ1 = -9.6, -2.8, 6.4, 9.6
    def water(x, z, px):
        if not (TX0 < x < TX1 and TZ0 < z < TZ1):
            return None
        e = min(x - TX0, TX1 - x, z - TZ0, TZ1 - z)
        if e < .35:
            return "m3" if e < .18 else "m2"
        w = (x * .9 + z * 1.6 + .6 * math.sin(z * 2.3)) % 1.3
        if w < .14:
            return "q3" if (x + z) % 2.6 < 1.3 else "q2"
        return "q1" if e > .9 else "q0"
    c.ground(.01, water, 200)
    for z in (TZ0, TZ1):                                          # the rails: posts and two bars, front and back
        c.box(TX0 - .05, .62, z - .05, TX1 + .05, .72, z + .05, lambda s_, t, px: "m2", None, None, lambda s_, t, px: "m3")
        c.box(TX0 - .05, .3, z - .04, TX1 + .05, .37, z + .04, lambda s_, t, px: "m1", None, None, lambda s_, t, px: "m2")
    for x in (TX1,):
        c.box(x - .05, .62, TZ0, x + .05, .72, TZ1, None, None, lambda s_, t, px: "m1", lambda s_, t, px: "m3")
        c.box(x - .04, .3, TZ0, x + .04, .37, TZ1, None, None, lambda s_, t, px: "m0", lambda s_, t, px: "m2")
    for z in [TZ0 + k * .8 for k in range(int((TZ1 - TZ0) / .8) + 1)]:
        c.box(TX1 - .06, 0, z - .06, TX1 + .06, .72, z + .06, lambda s_, t, px: "m1", None, lambda s_, t, px: "m0", lambda s_, t, px: "m3")
    for x in [TX0 + k * .8 for k in range(int((TX1 - TX0) / .8) + 1)]:
        for z in (TZ0, TZ1):
            c.box(x - .06, 0, z - .06, x + .06, .72, z + .06, lambda s_, t, px: "m1" if s_ > .06 else "m2", None, None,
                  lambda s_, t, px: "m3")

    # the pressure vessels: white upright drums with grey domed caps, a pipe joining them, a pink panel in front of each
    VZ = 12.2
    VX = (-7.2, -4.8, -2.4)
    shadow_on_floor(c, VX[0] - .8, VZ - .9, VX[-1] + .9, VZ + .7, "f1")
    def vessel(s_, y, px):
        if y > 2.0:
            return "v2" if s_ < -.2 else "v1"
        if abs(y - 1.75) < .05:
            return "n1"
        return "m4" if s_ < -.5 else "v0" if s_ > .6 else "v1" if s_ > .1 else "v2"
    for x in VX:
        c.cyl(x, VZ, .72, 0, 2.2, vessel, "v2")
        c.cyl(x, VZ, .44, 2.2, 2.36, lambda s_, y, px: "v1" if s_ < .2 else "v0", "m4")
    c.box(VX[0], 1.3, VZ - .16, VX[-1], 1.56, VZ + .16, lambda s_, t, px: "v1" if t > .13 else "v0", None, None,
          lambda s_, t, px: "v2")                                 # the pipe joining them
    for x in VX:
        def panel(s_, t, px):
            if s_ < max(.04, px) or s_ > .78 - max(.04, px) or t > .74:
                return "p0"
            if t > .45 and (s_ * 5) % 1 < .55:
                return "p1"                                       # the row of dials
            return "p3" if t > .3 else "p2"
        c.box(x + .1, 0, VZ - 1.0, x + .88, .82, VZ - .62, panel, None, lambda s_, t, px: "p1", lambda s_, t, px: "p3")
        def grille(s_, t, px):
            if s_ < max(.04, px) or s_ > .7 - max(.04, px) or t > .74:
                return "n1"
            return "m3" if (t * 9) % 1 > .4 else "m1"
        c.box(x - .82, 0, VZ - 1.0, x - .1, .82, VZ - .62, grille, lambda s_, t, px: "m2", None, lambda s_, t, px: "m4")

    B.draw_pads(a, c, ("f0", "f1", "f2", "f3", "f4"))
    B.pad_rims(a, "f0", "f1")
    underground(a, {"f0", "f1", "f2", "f3", "f4"})
    print("  floor above pads:", clearance(a))
    autofit(a, "in_desal", must=("n1",))
    return a


# ------------------------------------------------------------------ the cold store
def cold_store():
    """Tosa Port's cold store, as ColdStorageTest draws it: the frosted back wall with its white fan units and blue
    pipes, icicles along its ledge and the dark band over it; grey steel plates by the wall and sheet ice over the
    rest of the floor; a blue container on the left with snow on its roof and icicles under its lip, a red one behind
    it, a yellow one at the back right, crates by the wall and a cone on the ice. Map: ColdStorageTest."""
    a = BArt(dict(k0="282840", k1="384058", k2="505068",
                  w0="7888a8", w1="a8b8d0", w2="d0e0e8", w3="f0f8f8",
                  f0="788098", f1="9098b0", f2="a0a8b8", f3="b8c0d0",
                  i0="68a0d8", i1="90c8f0", i2="c0e0f8",
                  b0="384890", b1="5068b0", b2="7090d0",
                  r0="a03830", r1="c85038", r2="e87850",
                  y0="b88830", y1="e0b048", y2="f8d870",
                  o0="8b5a31", o1="c58b52", p0="4070a8", p1="60a0d8"))
    c = B.cam(a, CAM_H, HZ, F)
    a.cam = c
    WH = 3.6
    fans = (-5.6, 1.6, 8.0)

    def wall(s_, t, px):
        x = s_ - 60.0
        if t > WH - .5:
            return "k0" if t > WH - .3 else "k1"                  # the dark band over the wall
        if t < .25:
            return "k2"
        if 2.75 < t < 2.92:
            return "w3" if t > 2.84 else "w1"                     # the ledge
        if 2.45 < t < 2.75 and ((x * 5.3) % 1.7 < .3 or (x * 3.1) % 2.3 < .25) and (2.75 - t) < .22 * (1 + math.sin(x * 9)):
            return "w3"                                           # icicles under the ledge
        if 1.3 < t < 2.2 and not any(abs(x - f) < 1.6 for f in fans):
            if 1.45 < t < 1.62 or 1.8 < t < 1.97:                 # the blue pipes, with their clamps
                return "p0" if t < 1.5 or 1.8 < t < 1.85 else "p1"
            if (x + 200) % 2.6 < .25 and 1.38 < t < 2.08:
                return "w1"
        u = (x + 200) % 3.2
        if u < max(.06, px * .5):
            return "w1"
        return "w2" if t > 1.0 else "w1" if t < .45 else "w2"
    c.quad((-40.0, 0, WZ), (80.0, 0, 0), (0, WH, 0), wall)
    c.quad((-40.0, WH, WZ), (80.0, 0, 0), (0, 0, -WZ + 2), lambda s_, t, px: "k1" if (WZ - t) % (2 * S) > max(.1, px) else "k0")
    for fx in fans:                                               # the fan units: white boxes with two dark fans
        def unit(s_, t, px, fx=fx):
            w, h = 2.8, 1.2
            if s_ < max(.05, px) or s_ > w - max(.05, px) or t < max(.05, px) or t > h - max(.05, px):
                return "w0"
            for cx in (.75, 2.05):
                d = math.hypot(s_ - cx, t - .62)
                if d < .48:
                    return "k2" if d > .38 else "k1" if (math.atan2(t - .62, s_ - cx) * 3 / math.pi + d * 2) % 1 < .5 else "k2"
            return "w3" if t > h - .3 else "w2"
        c.box(fx - 1.4, 1.25, WZ - .35, fx + 1.4, 2.45, WZ - .02, unit, lambda s_, t, px: "w2", lambda s_, t, px: "w1",
              lambda s_, t, px: "w3")

    def floor(x, z, px):
        n = noise(x / 3.5, z / 3.5, 21)
        ice = z < WZ - 1.8 - 1.0 * n and not (x > 6.5 and z > 9.5 + 1.5 * n)
        if ice:
            d = (x * .8 + z * 1.9) % 1.6                          # long streaks across the ice
            if d < .1 + .05 * n:
                return "i2"
            if px < .08 and abs(math.sin(x * 1.3 + 3 * noise(x / 2, z / 2, 4)) - .5) < .02:
                return "i0"                                       # the cracks
            return "i1"
        u, v = (x + 200) % 1.6, (z + 200) % 1.6
        if u < max(.06, px) or v < max(.06, px):
            return "f0"
        if px < .1 and abs(u - .8) < .07 and abs(v - .8) < .07:
            return "f1"                                           # the rivet in each plate
        return "f2" if (int((x + 200) / 1.6) + int((z + 200) / 1.6)) % 2 else "f3"
    c.ground(0, lambda x, z, px: floor(x, z, px) if z < WZ else None, 200)

    def container(x0, z0, x1, z1, ramp, h=2.4, snow=True):
        k0, k1, k2 = ramp

        def side(s_, t, px):
            if t > h - .14:
                return k0                                         # the lip
            if h - .55 < t < h - .14 and ((s_ * 4.1) % 1.3 < .12 or (s_ * 2.9) % 1.7 < .1) and (h - .14 - t) < .16 * (1 + math.sin(s_ * 7)):
                return "w3"                                       # icicles hanging from the lip
            if t < .18:
                return k0
            return k1 if (s_ * 2.5) % 1 < .3 else k2              # the corrugations
        def end(s_, t, px):
            if s_ < .08 or t < .15 or t > h - .12:
                return k0
            return k1
        def roof(s_, t, px):
            if snow and math.hypot((s_ - (x1 - x0) * .4) / ((x1 - x0) * .32), (t - (z1 - z0) * .5) / ((z1 - z0) * .4)) < 1:
                return "w3"
            return k2 if s_ < .3 else k1
        shadow_on_floor(c, x0, z0, x1, z1, "i0" if z0 < WZ - 3 else "f0", .5, -.4)
        c.box(x0, 0, z0, x1, h, z1, side, end, lambda s_, t, px: k0, roof)

    container(-12.0, 10.4, -3.4, 12.6, ("r0", "r1", "r2"), 2.1)          # the red one at the back
    container(-11.0, 6.8, -4.4, 8.8, ("b0", "b1", "b2"), 2.1)            # the blue one near
    container(-1.6, 11.6, .2, 13.48, ("y0", "y1", "y2"), 2.1, False)     # a yellow one end-on against the wall
    def crate(x0, z0, s=.95, y0=0):
        def face(s_, t, px):
            if s_ < max(.06, px) or s_ > s - max(.06, px) or t < max(.06, px) or t > s - max(.06, px) or abs(s_ - t) < max(.05, px * .7):
                return "o0"
            return "o1"
        c.box(x0, y0, z0, x0 + s, y0 + s, z0 + s, face, lambda s_, t, px: "o1", lambda s_, t, px: "o0",
              lambda s_, t, px: "o1" if s_ < s - .15 else "o0")
    crate(4.4, WZ - .6, .58)
    crate(5.05, WZ - .6, .58)
    crate(4.7, WZ - .6, .58, y0=.58)
    # the cone on the ice: orange and white rings on a square foot
    cx, cz = -2.3, 9.2
    c.box(cx - .3, 0, cz - .3, cx + .3, .06, cz + .3, lambda s_, t, px: "r0", None, lambda s_, t, px: "r0", lambda s_, t, px: "r2")
    c.cyl(cx, cz, .2, .06, .62, lambda s_, y, px: "w3" if .25 < y < .35 or .45 < y < .52 else ("r2" if s_ < 0 else "r1"), "r2")

    B.draw_pads(a, c, ("f0", "f1", "f2", "f3", "w3"))
    B.pad_rims(a, "f0", "f0")
    underground(a, {"f0", "f1", "f2", "f3", "i0", "i1", "i2", "w3"})
    print("  floor above pads:", clearance(a))
    autofit(a, "in_cold_store", must=("k1",))
    return a


# ------------------------------------------------------------------ Ashfall Cave
def ashfall():
    """Ashfall Cave in Holon, as its maps draw it: pale ash over the floor in drifts, mauve-brown rock in heaps, and lava
    glowing in slots at the foot of the rock (as on B2F), with a lava pool along the back wall where the cave goes
    down (as round B4F's island). Lighter and browner than Magma Pass. Maps: AshfallCave_1F to B4F."""
    a = BArt(dict(k="3c2028", k1="4a2a2e", r0="5a3432", r1="734a39", r2="8b5e4a", r3="a47b62", r4="c49c7b",
                  f0="8b6a52", f1="9c7a5e", f2="ac8b6a", f3="c4a47b", f4="d5bd94",
                  l0="b42900", l1="cd3100", l2="f66a10", l3="f6a441", l4="fcdc8b",
                  h0="8b4a39", h1="b46a4a", h2="d5946a"))           # rock lit by the lava
    HZ2 = HZ
    c = B.cam(a, CAM_H, HZ2, F)
    pe, pp = B.pads(c)
    BZ, RW = 30.0, 18.0
    shore = lambda x: max(10.5, 16.0 + .8 * math.sin(x * .4 + 1) + .6 * noise(x * .7, 1, 5) - .5 * max(0, -x - 2))   # the ash ends, the lava begins

    def shape(x, y, z):
        n = noise(x * .6 + z * .5, y * .7 + z * .3, 7)
        side = max(x - RW - .3 * max(0, z - 14) - .5 * math.sin(z / 2.2), -30 - x + .15 * z)
        roof = y - 9.5 - 1.2 * noise(x / 2, z / 2, 8)
        back = z - BZ - 1.6 * math.sin(x * .28) - 1.1 * (n - .5)
        inner = max(side + .6 * (n - .5), roof, back)
        lake = z > shore(x)
        floor = y + (.3 if lake else 0) - .06 * noise(x, z, 3)
        return -max(inner, -floor) * .6

    def flo(x, y, z, lit):
        if y > .6:
            return None
        if z > shore(x) + .1 and y < .35:
            return "l1"                                           # the lake bed: painted over as lava below
        if pe.inside(x, z, .05) or pp.inside(x, z, .05):
            return "f2"
        n = fbm(x / 2.4, z / 2.4, 4)
        drift = noise(x / 1.1 + z * .3, z / .9, 9)                # the darker scuffs in the ash, as on the maps
        if drift > .72 and n < .7:
            return "f1" if drift < .82 else "f0"
        return "f4" if n > .8 else "f3" if n > .52 else "f2" if lit or n > .22 else "f1"
    R3.render(c, shape, ["k", "k1", "r0", "r1", "r2", "r3"], (3.4, 2.4, 3.4), 8, (-.2, .5, -.7), .3, flo, .7, .3,
              far=90, near=1.2, floor=-.5, shadows=False, ambient=.06, crack=.035)
    lake = set()
    for y in range(HZ2 + 1, H):
        for x in range(W):
            d = c.ray(x, y)
            t = (-.3 - c.pos[1]) / d[1]
            wx, wz = c.pos[0] + d[0] * t, d[2] * t
            if not (c.z[y][x] > 1e8 or a.get(x, y) == "l1"):
                continue
            v = noise(wx * .55 + wz * .10, wz * 1.25, 4) * .62 + noise(wx * 1.5, wz * 2.8, 5) * .38
            a.set(x, y, "l4" if v > .84 else "l3" if v > .68 else "l2" if v > .44 else "l1")
            c.z[y][x] = t
            lake.add((x, y))
    for x, y in [q for q in lake if any((q[0] + i, q[1] + j) not in lake for i, j in ((1, 0), (-1, 0), (0, -1), (0, 1)))]:
        a.set(x, y, "l2" if _h(x // 3, y // 2, 4) > .45 else "l1")
    # rock heaps on the ash, and a lava slot glowing at the foot of the near-left one, as on B2F
    spots = off_pads(pe, pp, [(-6.2, 7.0, 1.0), (-5.0, 8.0, .6), (11.0, 13.2, 1.2), (13.0, 11.6, .8),
                              (2.5, 21.0, .9), (-6.5, 19.5, 1.2), (8.5, 23.5, .8)], .3)
    rocks(c, spots, ["k", "k1", "r0", "r1", "r2", "r3"], 6, (-.2, .55, -.7))
    slot = []
    for (x0, x1, z) in ((-7.0, -4.4, 6.0), (9.9, 12.2, 12.2)):
        for k in range(40):
            xx = x0 + (x1 - x0) * k / 39
            X, Y, Z = c.to((xx, 0, z))
            for j in range(3):
                q = (int(X), int(Y) - j)
                if 0 <= q[0] < W and 0 <= q[1] < H and a.get(*q)[0] in "rk":
                    a.set(*q, "l3" if j == 1 else "l2" if j == 0 else "l1")
                    slot.append(q)
    B.draw_pads(a, c, ("r1", "f1", "f2", "f3", "f4"))
    B.pad_rims(a, "r0", "f0")
    keep = keep_pads(a)
    # the glow of the lava on the rock round it, then the dark at the picture's edges, gently
    glow_at = [c.to((x, 0, shore(x) + 1.2))[:2] + (30,) for x in range(-24, 26, 4)]       # all along the lava's edge
    glow_at += [c.to(p)[:2] + (r,) for p, r in (((-5.7, 0, 6.0), 20), ((11.0, 0, 12.2), 18))]
    hot = lambda x, y: max(0, max(1 - math.hypot((x - gx) / 1.9, (y - gy) * (1.9 if y < gy else 1.0)) / r for gx, gy, r in glow_at))
    up = {"k": "r0", "k1": "r1", "r0": "r1", "r1": "r2", "r2": "r3", "r3": "r4", "f1": "f2", "f2": "f3"}
    warm = {"r0": "h0", "r1": "h0", "r2": "h1", "r3": "h2", "r4": "h2", "k1": "r1"}
    for y in range(H):
        for x in range(W):
            k = a.get(x, y)
            q = hot(x, y)
            if (x, y) in lake or (x, y) in keep:
                continue
            if k in warm and q > .38 and grain(x, y, 13) < (q - .38) * 2.4:
                a.set(x, y, warm[k])
            elif k in up and q > .22 and grain(x, y, 12) < (q - .22) * 2.0:
                a.set(x, y, up[k])
    down = {"r4": "r3", "r3": "r2", "r2": "r1", "r1": "r0", "r0": "k1", "k1": "k", "f4": "f3", "f3": "f2", "f2": "f1", "f1": "f0",
            "l4": "l3", "l3": "l2", "l2": "l1", "h2": "h1", "h1": "h0", "h0": "r0"}
    dim(a, down, lambda x, y: rim(x, y, 50, 18, 10, .95) - 1.3 * hot(x, y), keep=keep)
    put_back(a, keep)
    underground(a, {"f0", "f1", "f2", "f3", "f4", "k1", "l0"})
    print("  floor above pads:", clearance(a))
    autofit(a, "in_ashfall", must=("r1",))
    return a


PLACES = [
    ("in_power_plant", "Power Plant (inside)", power_plant),
    ("in_desal", "Desalination Plant (inside)", desal),
    ("in_cold_store", "Cold store, Tosa Port", cold_store),
    ("in_ashfall", "Ashfall Cave", ashfall),
]

SAT = dict(in_power_plant=.30, in_desal=.26, in_cold_store=.30, in_ashfall=.46)

# Indoor maps: only map entries work for them (the area entries are for the plant's outside).
WHERE = dict(
    in_power_plant=["MAP_POWER_PLANT_HALL_1F", "MAP_POWER_PLANT_HALL_2F", "MAP_POWER_PLANT_BASEMENT",
                    "MAP_POWER_PLANT_SWITCHING_STATION", "MAP_POWER_PLANT_STATION_CELLAR"],
    in_desal=["MAP_DESALINATION_PLANT_FILTER_HALL", "MAP_DESALINATION_PLANT_VALVE_HALL", "MAP_DESALINATION_PLANT_BOILER_HALL",
              "MAP_DESALINATION_PLANT_MEMBRANE_HALL"],
    in_cold_store=["MAP_COLD_STORAGE_TEST"],
    # Ashfall Cave is underground, so its area entry would do; but MAPSEC_ASHFALL_CAVE has nothing else in it.
    in_ashfall=["MAPSEC_ASHFALL_CAVE"],
)
