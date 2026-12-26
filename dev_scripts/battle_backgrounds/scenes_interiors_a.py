"""Story interiors (1 of 3): Torrent's base under Changu Airport, the airport's control tower, the Holon Research Tower's
lab, the Sevii Lab and Silph Co. in Ube City, each drawn from its finished map.

All five are indoor maps (the tower is MAP_TYPE_NONE, and its section has no picture), so they go in the per-map table
(src/battle_bg.c checks it before the sections). Like the League's rooms the camera stands at the challenger's end and
looks at the back wall, a little above a person's head, with the props set back along the wall and down the left side
so that both pads keep clear floor.

  in_changu_base   Torrent's base, 1F: slate floor tiles, grey panel wall with small blue windows and the hazard-striped
                   door, blue lockers with hard hats on top, a chain-link fence, crates on pallets, blue and orange
                   drums (ChanguAirport_HiddenBase, also its B1F and B2F, which share the tileset)
  in_changu_tower  the control tower's cab: eight-sided, glass all round onto the runway, the console row with its
                   screens, the radar table and red chairs, on the blue carpet (ChanguAirport_Tower; the office floors
                   below, ChanguAirport_TowerFloors, are the same building). The only one with a night: the sky and the
                   fields go dark and the runway lights come on; the room keeps its lights.
  in_holon_lab     Holon Research Tower 2F as it is on dev (gTileset_HolonLab, gTileset_Lab's tiles): grey grid floor,
                   the row of bookcases, the big white pipes, two red-domed machines and the orange tank. The G16
                   rebuild of the tower is on another branch: redraw this when it lands.
  in_sevii_lab     the Sevii Lab's machine room: the olive grid floor, three red-domed machines, bookcases and desks
  in_silph         Silph Co.'s Ube office: grey grid floor, bookcases, the mountain painting, yellow desks with green
                   chairs, cardboard boxes and potted palms

The Lab-tileset rooms (Holon, Sevii, Silph) share their furniture code, as the maps share gTileset_Lab's tiles.
render_map.py draws those three black (gTileset_HolonLab and gTileset_SilphCoTiksi keep only metatiles and borrow
gTileset_Lab's tiles and palettes); load gTileset_Lab's tiles.png and palettes with their metatiles to see them.
"""
import math

import bbkit as B
from bbkit import BArt, _h, noise, sx
from scenes_tosa_more import clearance
from scenes_tosa_towns import autofit, cumulus

CAM_H = 2.4                                                       # a little above a person's head
HZ = 16
F = 150.0
S = 1.6                                                           # one map square
WZ = 13.5                                                         # the back wall: the rooms are about 15 squares across


def X(v, z):
    """The world x that shows at visible-screen x v, at depth z (to lay props out where they'll be seen)."""
    return (v - 120) / F * z


def const(k):
    return lambda s, t, px: k


def row_dz(z):
    return z * z / (CAM_H * F)


def zcell(z, base):
    """Cross lines on the floor: base apart near, wider far, so they never run into each other."""
    for cell in (base, 2 * base, 4 * base):
        if cell >= 2.4 * row_dz(z):
            return cell
    return 4 * base


def shadow(feet, x, z, side=.35, front=.28):
    """Building-style shadow: along each footprint's front and up its right side (the light is top left)."""
    for x0, z0, x1, z1 in feet:
        if x0 - .02 <= x <= x1 + side and z0 - front <= z <= z1 - .05 and (x > x1 or z < z0):
            return True
    return False


def room(pal):
    a = BArt(pal)
    c = B.cam(a, CAM_H, HZ, F)
    a.cam = c
    return a, c


def finish_room(a, c, key, ramp, floor_names, must=("ink",)):
    B.draw_pads(a, c, ramp)
    B.pad_rims(a, ramp[0], ramp[0])
    a.floor_names = set(floor_names)
    a.no_night = True
    print("  floor above pads:", clearance(a))
    autofit(a, key, must=must)
    return a


# ------------------------------------------------------------------ shared pieces
def crate(c, x0, z0, w, d, h, y0=0.0, ramp=("cb0", "cb1", "cb2", "cb3")):
    """A cardboard box: lit top, mid front, dark right side, a tape line over the top and down the front."""
    dk, md, lt, hi = ramp

    def front(s_, t, px):
        if t > h - max(.06, px):
            return lt
        if abs(s_ - w / 2) < max(.05, px * .6) and t > h * .55:
            return dk
        if t < max(.05, px):
            return dk
        return md

    def top(s_, t, px):
        if abs(s_ - w / 2) < max(.06, px * .6):
            return lt
        return hi if t > d - max(.05, px) or t < max(.05, px) else lt
    c.box(x0, y0, z0, x0 + w, y0 + h, z0 + d, front, const(md), const(dk), top)


def pallet(c, x0, z0, w, d, ramp=("pl0", "pl1", "pl2")):
    """A low wooden pallet: slats on the front, a lit top."""
    dk, md, lt = ramp

    def front(s_, t, px):
        if (s_ % (w / 3)) < max(.14, px):
            return md
        return dk
    c.box(x0, 0, z0, x0 + w, .18, z0 + d, front, const(md), const(dk), lambda s_, t, px: lt if (t % .3) > .08 else md)


def barrel(c, x, z, r, h, ramp, y0=0.0):
    """An upright drum: shaded round, with two hoops, its lid a little lighter."""
    dk, md, lt, hi = ramp

    def side(s_, y, px):
        q = y - y0
        if abs(q - h * .3) < max(.05, px * .7) or abs(q - h * .7) < max(.05, px * .7):
            return dk
        if s_ < -.45:
            return lt
        if s_ > .55:
            return dk
        return md
    c.cyl(x, z, r, y0, y0 + h, side, hi)


def chair(c, x, z, ramp, face=1):
    """An office chair seen from behind or the side: seat, back and a dark stalk."""
    dk, md, lt = ramp
    c.box(x - .28, 0, z - .28, x + .28, .12, z + .28, const("ink"), const("ink"), const("ink"), const("ink"))
    c.box(x - .05, .12, z - .05, x + .05, .42, z + .05, const("ink"), const("ink"), const("ink"), None)
    c.box(x - .3, .42, z - .3, x + .3, .56, z + .3, const(md), const(md), const(dk), const(lt))
    bz = z + .2 if face > 0 else z - .3
    c.box(x - .3, .56, bz, x + .3, 1.05, bz + .1, const(md), const(md), const(dk), const(lt))


def palm(c, x, z, pot=("pt0", "pt1"), leaf=("lv0", "lv1", "lv2")):
    """A potted palm: a round pot and a fan of fronds."""
    c.cyl(x, z, .3, 0, .42, lambda s_, y, px: pot[1] if s_ < .3 else pot[0], pot[0])
    for i in range(9):
        ang = i / 9 * math.pi * 2 + .3
        L = .55 + .12 * (i % 3)
        p = (x, .55, z)
        q = (x + math.cos(ang) * L, .62 + .35 * (i % 2), z + math.sin(ang) * L * .7)
        c.tube(p, q, .09, .05, leaf)
    c.tube((x, .4, z), (x, .9, z), .1, .06, leaf)


# ------------------------------------------------------------------ Torrent's base
BASE = dict(fl0="484860", fl1="585870", fl2="686880", fl3="7c7c94",          # slate floor: joint, tile, speck, lit
            wl0="6a7b7b", wl1="8b94a4", wl2="acb4bd", wl3="dedede", wh="ffffff",   # grey wall panels
            ce="505068", ink="414a6a",
            gl0="4a73ac", gl1="528bc5", gl2="73bdf6", gl3="d5def6",           # blue: lockers and windows
            hz="f6c55a", hy="f6e67b", ho="e69c62", hr="c55a41",               # hazard yellow, hard hats
            cb0="a46a31", cb1="d59c4a", cb2="f6c55a", cb3="ffe6a4",           # cardboard (the map's tan boxes)
            pl0="7b5231", pl1="a4734a", pl2="c59c62",
            ms="8b94a4")


def changu_base():
    """Torrent's base under Changu Airport, 1F: the slate-tiled floor, the grey panel wall with its small blue windows and
    the hazard-striped steel door, blue lockers with hard hats along the wall, a chain-link fence down the left, crates on
    pallets and a stack of blue and orange drums by the enemy. Maps: ChanguAirport_HiddenBase (and B1F, B2F)."""
    a, c = room(BASE)
    WH = 3.6
    DOOR = X(104, WZ)

    def wall(s_, t, px):
        x = s_ - 40.0
        if t > WH - .3:
            return "wh" if t > WH - .12 else "wl3"
        if t < .18:
            return "ink"
        if t < .3:
            return "wl0"
        u = (x + 100) % (2 * S)
        if u < max(.1, px):
            return "wl0"
        if abs(t - 1.75) < max(.05, px * .6):
            return "gl1"                                          # the blue line along the panels
        wu = (x + 100) % (4 * S)                                  # the small windows, every other panel, high up
        if 2.0 < wu < 3.0 and 2.05 < t < 2.75:
            if wu < 2.0 + max(.08, px) or wu > 3.0 - max(.08, px) or t < 2.05 + max(.08, px) or t > 2.75 - max(.08, px):
                return "ink"
            if t > 2.52 and wu < 2.45:
                return "gl3"
            return "gl2" if t > 2.4 else "gl1"
        if t > WH - .7:
            return "wl2"
        return "wl1"
    c.quad((-40.0, 0, WZ), (80.0, 0, 0), (0, WH, 0), wall)
    c.quad((-40.0, WH, WZ), (80.0, 0, 0), (0, 0, -WZ + 2), lambda s_, t, px: "ce" if (WZ - t) % (2 * S) > max(.1, px) else "ink")

    # the steel door, hazard stripes across its foot, a blue lamp over it
    DW, DH = 2.3, 2.5

    def door(s_, t, px):
        if s_ < max(.12, px) or DW - s_ < max(.12, px) or t > DH - max(.12, px):
            return "ink"
        if abs(s_ - DW / 2) < max(.04, px * .6):
            return "wl0"
        if t < .55:
            return "hz" if ((s_ + t) % .44) < .22 else "ink"
        if 1.4 < t < 1.9 and (.3 < s_ < .9 or 1.4 < s_ < 2.0):
            return "gl1" if t > 1.9 else "gl0"                    # its two little windows
        return "wl2" if s_ < DW / 2 else "wl1"
    c.quad((DOOR - DW / 2, 0, WZ - .04), (DW, 0, 0), (0, DH, 0), door)
    c.box(DOOR - DW / 2 - .25, 0, WZ - .35, DOOR - DW / 2, DH + .25, WZ, const("wl2"), const("wl2"), const("wl0"), const("wl3"))
    c.box(DOOR + DW / 2, 0, WZ - .35, DOOR + DW / 2 + .25, DH + .25, WZ, const("wl1"), const("wl2"), const("wl0"), const("wl3"))
    c.box(DOOR - DW / 2 - .25, DH, WZ - .35, DOOR + DW / 2 + .25, DH + .25, WZ, const("wl2"), None, None, const("wl3"))
    c.box(DOOR - .3, DH + .25, WZ - .2, DOOR + .3, DH + .45, WZ, const("gl2"), None, None, const("gl3"))

    feet = []

    def lockers(x0, z0, n, d=.62, h=1.55):
        """A row of blue lockers, white-topped, a yellow or orange hard hat on each."""
        w = .78 * n

        def front(s_, t, px):
            u = s_ % .78
            if u < max(.06, px) or t < max(.08, px):
                return "ink"
            if t > h - max(.08, px):
                return "gl2"
            if .52 < u < .62 and .7 < t < 1.0:
                return "wh"                                       # the handle
            if 1.15 < t < 1.25 and .15 < u < .65 and px < .08:
                return "gl0"                                      # its vents
            return "gl1"
        c.box(x0, 0, z0, x0 + w, h, z0 + d, front, const("gl1"), const("gl0"), const("wh"))
        c.box(x0 - .02, h, z0 - .02, x0 + w + .02, h + .06, z0 + d + .02, const("wl3"), const("wl3"), const("wl2"), const("wh"))
        for i in range(n):
            hx = x0 + .39 + i * .78
            ramp = ("hz", "hy") if i % 2 == 0 else ("hr", "ho")

            def hat(s_, y, px, ramp=ramp):
                return ramp[1] if s_ < .2 else ramp[0]
            c.cyl(hx, z0 + d / 2, .26, h + .06, h + .12, hat, ramp[0])       # the brim
            for k in range(4):
                r = .2 * math.cos(k / 4 * math.pi / 2) ** .5
                c.cyl(hx, z0 + d / 2, r, h + .12 + k * .05, h + .17 + k * .05, hat, ramp[1])
        feet.append((x0, z0, x0 + w, z0 + d))
    lockers(X(6, WZ - .7), WZ - .7, 4)
    lockers(X(64, WZ - .7), WZ - .7, 2)

    # the chain-link fence on the left, orange-railed, on yellow posts, round the warp panel
    FZ, FX0, FX1, FH = 9.6, X(-14, 9.6), X(66, 9.6), 1.15

    def mesh(s_, t, px):
        if t > FH - max(.08, px):
            return "hr"
        if t < max(.05, px):
            return "wl0"
        u, v = (s_ + t) % .26, (s_ - t + 100) % .26
        return "ms" if u < max(.04, px * .9) or v < max(.04, px * .9) else None
    c.quad((FX0, 0, FZ), (FX1 - FX0, 0, 0), (0, FH, 0), mesh)
    c.quad((FX1, 0, FZ), (0, 0, 2.6), (0, FH, 0), mesh)
    for x, z in ((FX0 + .1, FZ), ((FX0 + FX1) / 2, FZ), (FX1, FZ), (FX1, FZ + 2.6)):
        c.cyl(x, z, .06, 0, FH + .2, lambda s_, y, px: "hy" if s_ < .2 else "hz", "hy")

    # crates on a pallet right of the door, and the drums, all against the wall (they stand behind the enemy)
    PZ = WZ - .72
    pallet(c, X(146, PZ), PZ, 2.2, .66)
    crate(c, X(146, PZ) + .1, PZ + .04, .95, .58, .72, .18)
    crate(c, X(146, PZ) + 1.1, PZ + .04, .95, .58, .72, .18)
    crate(c, X(146, PZ) + .6, PZ + .06, .85, .55, .6, .9)
    feet.append((X(146, PZ), PZ, X(146, PZ) + 2.2, WZ))
    crate(c, X(190, PZ), PZ + .04, 1.0, .6, .85)
    feet.append((X(190, PZ), PZ, X(190, PZ) + 1.0, WZ))
    for v, y0, ramp in ((214, 0, ("gl0", "gl1", "gl2", "gl3")), (232, 0, ("hr", "ho", "hz", "hy")),
                        (214, .82, ("gl0", "gl1", "gl2", "gl3"))):
        barrel(c, X(v, WZ - .4), WZ - .4, .34, .8, ramp, y0)
    feet.append((X(214, WZ - .4) - .34, WZ - .75, X(232, WZ - .4) + .34, WZ))
    # crates left out on the floor between the fence and the door
    CZ = 8.4
    crate(c, X(84, CZ), CZ, .95, .85, .72)
    crate(c, X(84, CZ) + .12, CZ + .1, .72, .66, .5, .72)
    crate(c, X(84, CZ) + 1.05, CZ + .25, .8, .7, .55)
    feet.append((X(84, CZ), CZ, X(84, CZ) + 1.85, CZ + .95))

    def floor(x, z, px):
        cell = zcell(z, S)
        u, v = (x + 100) % S, (z + 100) % cell
        if u < max(.07, px * .9) or v < max(.07, row_dz(z) * .9):
            return "fl0"
        if shadow(feet, x, z) or z > WZ - .5:
            return "fl0"
        if px < .07 and _h(int((x + 100) / .3), int((z + 100) / .3), 5) > .86:
            return "fl2"                                          # the specks in the tiles
        if u < max(.12, px * 1.6) or v < max(.12, row_dz(z) * 1.8):
            return "fl2"                                          # each tile's lit edge
        return "fl1"
    c.ground(0, floor, 200)
    return finish_room(a, c, "in_changu_base", ("fl0", "fl1", "fl2", "fl3", "wl2"), ("fl0", "fl1", "fl2", "fl3"))


# ------------------------------------------------------------------ the control tower's cab
TOWER = dict(cp0="385070", cp1="487088", cp2="588898", cp3="78a0b0",          # the blue carpet
             tw0="404868", tw1="707898", tw2="a0a8c0", tw3="c8d0e0", tw4="e8f0f8",   # wall and frames
             sk0="70b0f0", sk1="98d0f8", sk2="d0e8f8", cl="f8f8f8",                  # the sky
             gr0="58a068", gr1="78c078", gr2="3c7c58", rw="8890a0", rw1="a0a8b4",     # grass, runway
             dk0="d5def6", dk1="a4acde", dk2="62627b", scr="31314a", sg="4ab462", sg2="398352", sb="528bc5",
             ch="d85850", chd="983840", ink="31314a", ly="f8d870", lr="e05038")
OUTSIDE = ("sk0", "sk1", "sk2", "cl", "gr0", "gr1", "gr2", "rw", "rw1")


def tower_cab():
    """The airport's control tower cab: eight-sided, glass from waist height up to the roof on every side, showing the sky,
    the grass and the runway far below; the console row with its screens along the back, red chairs, the round radar table
    with its green sweep, racks against the right-hand glass, on the blue speckled carpet. By night the sky and the fields
    go dark and the runway's lights come on; the room keeps its lights. Map: ChanguAirport_Tower (and its floors below)."""
    a, c = room(TOWER)
    # the view: first the sky and the fields far below, through a camera as high as the tower
    a.bands([(0, "sk0"), (7, "sk1"), (14, "sk2")])
    cumulus(a, sx(70), 10, 24, 5, ["sk2", "cl", "cl"], 4)
    cumulus(a, sx(200), 7, 18, 4, ["sk2", "cl", "cl"], 9)
    out = B.cam(a, 25.0, HZ, F)

    def fields(x, z, px):
        if z > 1300:
            return "gr2"                                          # the far tree line
        if 380 < z < 520:
            if abs(z - 450) < 6 and (x + 1000) % 50 < 25:
                return "cl"                                       # the centre line
            if abs(z - 384) < 5 or abs(z - 515) < 6:
                return "ly" if (x + 1000) % 36 < 6 else "rw1"     # its edge lights
            return "rw"
        if 250 < z < 275:
            return "rw1"                                          # the taxiway
        band = int(z / 140 + noise(x / 300, z / 200, 3) * 1.5)
        return "gr1" if band % 2 else "gr0"
    out.ground(0, fields, 6000)

    WH = 3.75
    SILL = .85

    def glass(s_, t, px, mull):
        if t > WH - .3:
            return "tw1" if t > WH - .14 else "tw0"
        if t < .12:
            return "tw0"
        if t < SILL - .14:
            return "tw3" if t > SILL - .4 else "tw2"
        if t < SILL:
            return "tw4" if t > SILL - .08 else "tw1"
        if (s_ % mull) < max(.12, px * 1.2):
            return "tw0" if (s_ % mull) < max(.06, px * .6) else "tw1"
        return None                                               # glass: the view shows through
    HALF, DIAG = 6.6, 6.0
    c.quad((-HALF, 0, WZ), (2 * HALF, 0, 0), (0, WH, 0), lambda s_, t, px: glass(s_ + .06, t, px, 2 * HALF / 4))
    for sgn in (-1, 1):
        p = (sgn * HALF, 0, WZ)
        q = (sgn * (HALF + DIAG), 0, WZ - DIAG)
        c.quad(p, (q[0] - p[0], 0, q[2] - p[2]), (0, WH, 0), lambda s_, t, px: glass(s_, t, px, DIAG * 1.4142 / 3))
    c.quad((-40.0, WH, WZ), (80.0, 0, 0), (0, 0, -WZ + 2), lambda s_, t, px: "tw2" if (WZ - t) % 3 > max(.12, px) else "tw1")
    feet = []

    # the lift in the back wall, between the panes
    def lift(s_, t, px):
        if s_ < max(.1, px) or 1.7 - s_ < max(.1, px) or t > 2.2 - max(.1, px):
            return "tw0"
        if t > 1.9:
            return "ly" if abs(s_ - .85) < .1 else "tw1"
        if abs(s_ - .85) < max(.04, px * .6):
            return "tw1"
        return "tw3" if s_ < .85 else "tw2"
    LX = 3.4
    c.box(LX, 0, WZ - .3, LX + 1.9, 2.4, WZ, lambda s_, t, px: "tw3" if t < 2.28 else "tw2", None, None, const("tw4"))
    c.quad((LX + .1, 0, WZ - .32), (1.7, 0, 0), (0, 2.2, 0), lift)
    feet.append((LX, WZ - .3, LX + 1.9, WZ))

    def console(x0, z0, x1, z1, h=1.0):
        """The console row: lavender front with drawers, white top, a screen every metre."""
        def front(s_, t, px):
            if t > h - max(.08, px):
                return "dk0"
            if t < max(.06, px):
                return "dk2"
            u = s_ % 1.0
            if .25 < u < .75 and abs(t - .62) < max(.05, px * .7):
                return "dk2"                                      # the drawer pulls
            if u < max(.05, px * .6):
                return "dk2"
            return "dk1"
        c.box(x0, 0, z0, x1, h, z1, front, const("dk1"), const("dk2"), const("dk0"))
        feet.append((x0, z0, x1, z1))
        n = int((x1 - x0) / 1.05)
        for i in range(n):
            mx = x0 + .4 + i * (x1 - x0 - .8) / max(1, n - 1)
            kind = i % 3

            def scr(s_, t, px, kind=kind, i=i):
                if s_ < max(.06, px) or .62 - s_ < max(.06, px) or t < max(.06, px) or .5 - t < max(.06, px):
                    return "tw3"
                if kind == 0:
                    return "sg" if abs(math.hypot(s_ - .31, t - .25) - .14) < max(.04, px * .6) else "scr"
                if kind == 1:
                    return "sb" if (t * 10) % 1 < .45 and s_ < .2 + .3 * _h(int(t * 10), i, 2) else "scr"
                return "sg2" if (s_ * 8 + t * 3) % 1 < .3 else "scr"
            c.box(mx - .31, h, z0 + .2, mx + .31, h + .5, z0 + .4, scr, const("tw2"), const("tw1"), const("tw3"))
    console(-5.8, WZ - .72, 2.6, WZ - .1, .9)
    for v in (48, 70, 92):
        chair(c, X(v, WZ - 1.35), WZ - 1.35, ("chd", "ch", "ch"))
    # the racks against the right-hand glass
    for i, (x, z) in enumerate(((LX + 2.0, WZ - .7),)):
        def rack(s_, t, px, i=i):
            if t > 1.85 - max(.08, px) or s_ < max(.06, px):
                return "tw4"
            if (t * 5) % 1 < .2:
                return "tw1"
            if s_ > .7 and (t * 5) % 1 > .55:
                return "sg" if (int(t * 5) + i) % 3 else "lr"
            return "tw3"
        c.box(x, 0, z, x + 1.0, 1.9, z + .6, rack, rack, const("tw1"), const("tw4"))
        feet.append((x, z, x + 1.0, z + .7))
    # the radar table on the left, its screen sweeping green, chairs either side
    RZ = 9.4
    RX, RR, RH = X(36, RZ), 1.05, .85

    def table(s_, y, px):
        if y > RH - .12:
            return "dk0"
        if abs(y - .45) < max(.05, px * .6):
            return "lr" if abs(s_ + .2) < .06 else "ly" if abs(s_) < .06 else "dk2"
        if s_ < -.4:
            return "dk0"
        return "dk1" if s_ < .5 else "dk2"
    c.cyl(RX, RZ, RR, .12, RH, table)
    c.cyl(RX, RZ, RR * .75, 0, .12, lambda s_, y, px: "dk2")

    def radar(x, z, px):
        r = math.hypot(x - RX, z - RZ)
        if r > RR:
            return None
        if r > RR - .18:
            return "dk0"
        ang = math.atan2(z - RZ, x - RX)
        if abs(r - RR * .5) < max(.04, px * .6) or abs(r - RR * .25) < max(.04, px * .6):
            return "sg2"
        if 0.2 < ang < 0.95:
            return "sg" if r < RR - .25 else "sg2"
        return "scr"
    c.ground(RH, radar, 200)
    for x, z in ((RX - 1.55, RZ + .3), (RX + 1.55, RZ + .3)):
        chair(c, x, z, ("chd", "ch", "ch"), face=-1)
    round_feet = [(RX, RZ, RR)]
    c.cyl(X(104, 10.6), 10.6, .26, 0, .5, lambda s_, y, px: "tw3" if s_ < .3 else "tw2", "tw1")   # a bin

    def carpet(x, z, px):
        if abs(x) - HALF > WZ - z:
            return None
        if shadow(feet, x, z, .4, .3) or any(0 < (x - rx) * .4 + (rz - z) and math.hypot(x - rx - .2, z - rz) < rr + .25
                                             for rx, rz, rr in round_feet):
            return "cp0"
        if z > WZ - .45 or abs(x) - HALF > WZ - z - .45:
            return "cp0"                                          # the darker run along the glass
        q = max(px * 1.6, .045)
        if _h(int((x + 100) / q), int((z + 100) / q), 9) > .9:
            return "cp2" if _h(int(x * 9), int(z * 9), 3) > .4 else "cp0"
        return "cp1"
    c.ground(0, carpet, 200)
    a.glow = {k for k in TOWER if k not in OUTSIDE}
    a.night.update(sk0="182040", sk1="202c58", sk2="2c3c68", cl="384870", gr0="18302c", gr1="203c34", gr2="142420",
                   rw="303844", rw1="3c4450")
    B.draw_pads(a, c, ("cp0", "cp1", "cp2", "cp3", "tw3"))
    B.pad_rims(a, "cp0", "cp0")
    a.floor_names = {"cp0", "cp1", "cp2", "cp3"}
    print("  floor above pads:", clearance(a))
    autofit(a, "in_changu_tower", must=("ink",))
    return a


# ------------------------------------------------------------------ the Lab rooms (gTileset_Lab)
LAB = dict(lf0="9c9ca4", lf1="acacb4", lf2="d5d5d5", lf3="e6e6ea",           # grey grid floor
           lw0="8b8b94", lw1="b4b4bc", lw2="d5d5d5", lw3="ffffff",           # white walls
           ink="414152", lg="6a6a73",
           bk0="6262c5", bk1="5283bd", bk2="52b441", bk3="ac4139", bk4="d5b46a",   # books
           dy0="d5b46a", dy1="fff67b", dyl="94735a",                          # yellow desks
           ch0="52b441", ch1="8be673",                                       # green chairs
           pt0="94735a", pt1="b48c6a", lv0="3c8c3c", lv1="52b441", lv2="8be673",
           pc0="bdbda4", pc1="e6e6d5")


LAB_MUST = ("ink", "lw1", "lw2", "lw3")                          # the walls and the floor's lines show in every tile


def lab_wall(a, c, WH=3.5, paint=None):
    def wall(s_, t, px):
        x = s_ - 40.0
        if paint:
            k = paint(x, t, px)
            if k:
                return k
        if t > WH - .25:
            return "lw3"
        if t < .14:
            return "lw0"
        if t < .5:
            return "lw1"
        return "lw2" if (x + 100) % (4 * S) > max(.08, px) else "lw1"
    c.quad((-40.0, 0, WZ), (80.0, 0, 0), (0, WH, 0), wall)
    c.quad((-40.0, WH, WZ), (80.0, 0, 0), (0, 0, -WZ + 2), lambda s_, t, px: "lw2" if (WZ - t) % (2 * S) > max(.1, px) else "lw1")


def bookcase(c, x0, z0, w=2.6, d=.55, h=1.85, seed=1):
    """gTileset_Lab's bookcase: white frame, three shelves of coloured books on a dark back, a closed cupboard below."""
    books = ("bk0", "bk1", "bk2", "bk3", "bk4", "bk1")

    def front(s_, t, px):
        if s_ < max(.1, px) or w - s_ < max(.1, px) or t > h - max(.12, px):
            return "lw3"
        if t < .5:
            if t > .45 or abs(s_ - w / 2) < max(.04, px * .6):
                return "lw1"
            return "lw2" if t > .1 else "lw1"
        sh = (t - .5) / ((h - .62) / 3)
        k = int(sh)
        if sh % 1 < .14:
            return "lw3"
        n = int((s_ + 100) / .14)
        top = .55 + .4 * _h(n, k, seed)
        if sh % 1 > top + .12 or _h(n, k, seed + 3) > .9:
            return "ink"
        return books[int(_h(n, k, seed + 1) * 6) % 6]
    c.box(x0, 0, z0, x0 + w, h, z0 + d, front, const("lw2"), const("lw1"), const("lw3"))


def yellow_desk(c, x0, z0, w, d, h=.9):
    """The Lab's yellow-topped desks, papers on them, on dark legs."""
    def top(s_, t, px):
        if s_ < max(.06, px) or t < max(.06, px) or abs(s_ - w / 2) < max(.04, px * .6):
            return "dy0"
        if (.2 < s_ % 1.1 < .55) and (.15 < t % .9 < .45):
            return "lw3"                                          # a sheet of paper
        return "dy1"

    def legs(s_, t, px):
        if t > h - .14:
            return "dy0"
        if s_ < .14 or (w if s_ <= w else d) - s_ < .14:
            return "lg"
        return None
    c.box(x0, 0, z0, x0 + w, h, z0 + d, legs, legs, legs, top)


def green_chair(c, x, z, face=1):
    chair(c, x, z, ("ch0", "ch1", "ch1"), face)


def lab_pc(c, x, z):
    """A beige computer: the monitor and the tower on a tan desk."""
    c.box(x - .7, 0, z - .35, x + .7, .85, z + .35, lambda s_, t, px: "dyl" if t < .7 and .1 < s_ < 1.3 else "dy0",
          const("dyl"), const("dyl"), const("dy0"))
    c.box(x - .45, .85, z - .05, x + .25, 1.45, z + .25,
          lambda s_, t, px: "ink" if .08 < s_ < .62 and .1 < t < .52 else "pc1", const("pc1"), const("pc0"), const("pc1"))
    c.box(x + .35, .85, z - .2, x + .6, 1.3, z + .2, const("pc1"), const("pc1"), const("pc0"), const("pc1"))


def red_machine(c, x, z, r=1.05):
    """The Lab's red-domed machine: a round grey base with dark vents, a white collar and the red dome."""
    def base(s_, y, px):
        if y > .6:
            return "lw3"
        if abs(y - .32) < max(.035, px * .55) and abs(s_) < .6:
            return "lw0"
        return "lw1" if s_ < -.3 else "lw0" if s_ > .5 else "lw2"
    c.cyl(x, z, r, 0, .72, base, "lw3")
    c.cyl(x, z, r * .8, .72, .82, lambda s_, y, px: "lw1" if s_ > .4 else "lw3", "lw2")
    n = 9
    for k in range(n):
        rr = r * .6 * math.sqrt(max(0, 1 - (k / n) ** 2))
        c.cyl(x, z, rr, .82 + k * .055, .88 + k * .055,
              lambda s_, y, px, k=k: "rd2" if s_ < -.2 and k > 2 else "rd0" if s_ > .45 else "rd1", "rd2" if k > 5 else "rd1")


def pipe(c, x, z, r=.45, y1=6.0):
    c.cyl(x, z, r, 0, y1, lambda s_, y, px: "lw3" if -.6 < s_ < -.1 else "lw1" if s_ > .55 else "lw2")
    for y in (.15, 3.0):
        c.cyl(x, z, r + .08, y, y + .3, lambda s_, yy, px: "lw2" if s_ < -.2 else "lw0" if s_ > .5 else "lw1", "lw3")


def lab_floor(c, feet, names=("lf0", "lf1", "lf2", "lf3")):
    dk, ln, md, lt = names

    def floor(x, z, px):
        cell = zcell(z, S / 2)
        u, v = (x + 100) % (S / 2), (z + 100) % cell
        line = u < max(.05, px * .7) or v < max(.05, row_dz(z) * .9)
        if shadow(feet, x, z):
            return dk if line else ln
        if z > WZ - .5 or line:
            return ln
        return md
    c.ground(0, floor, 200)


def lab_stairs(c, x0):
    """The stairs up, a dark opening in the back wall with a white frame."""
    def stairs(s_, t, px):
        return "lw0" if (t * 4) % 1 < .3 else "ink"
    c.quad((x0, 0, WZ - .02), (1.8, 0, 0), (0, 2.3, 0), stairs)
    c.box(x0 - .22, 0, WZ - .35, x0, 2.52, WZ, const("lw2"), const("lw3"), const("lw1"), const("lw3"))
    c.box(x0 + 1.8, 0, WZ - .35, x0 + 2.02, 2.52, WZ, const("lw1"), const("lw3"), const("lw1"), const("lw3"))
    c.box(x0 - .22, 2.3, WZ - .35, x0 + 2.02, 2.52, WZ, const("lw2"), None, None, const("lw3"))


def holon_lab():
    """Holon Research Tower 2F as it is on dev: the grey grid floor, the bookcases along the back wall, the big white pipes
    rising through the room, two red-domed machines, the orange tank and a yellow desk, with the stairs at the back.
    Map: HolonResearchTower_2F (and 1F). The G16 rebuild of the tower is on another branch: redraw this when it lands."""
    a, c = room(dict(LAB, rd0="ac4139", rd1="cd6a6a", rd2="f69c94", or0="c54a41", or1="e67b41", or2="ffc54a"))
    lab_wall(a, c)
    feet = []
    lab_stairs(c, X(220, WZ))
    for i, v in enumerate((94, 126, 158, 190)):
        x0 = X(v, WZ - .55)
        bookcase(c, x0, WZ - .55, seed=i + 1)
        feet.append((x0, WZ - .55, x0 + 2.6, WZ))
    PZ = WZ - .45
    lab_pc(c, X(30, PZ), PZ)
    feet.append((X(30, PZ) - .7, PZ - .35, X(30, PZ) + .7, PZ + .35))
    pipe(c, X(62, 11.4), 11.4, .4)                                # rising through the room, its partner by the wall
    pipe(c, X(62, WZ - .5), WZ - .5, .4)
    MZ = 8.6
    red_machine(c, X(24, MZ), MZ, .85)
    red_machine(c, X(88, 10.8), 10.8, .8)
    TZ = 9.6
    TX = X(58, TZ)
    c.cyl(TX, TZ, .6, .1, 1.0, lambda s_, y, px: "or2" if s_ < -.35 else "or0" if s_ > .5 else "or1")
    for k in range(4):
        rr = .6 * math.cos(k / 4 * math.pi / 2) ** .5
        c.cyl(TX, TZ, rr, 1.0 + k * .06, 1.06 + k * .06, lambda s_, y, px: "or1" if s_ > .3 else "or2", "or2")
    c.box(TX - .72, 0, TZ - .72, TX + .72, .1, TZ + .72, const("lw0"), const("lw1"), const("lw0"), const("lw1"))
    DZ = 11.6
    yellow_desk(c, X(4, DZ), DZ, 2.2, 1.0)
    green_chair(c, X(4, DZ) + 1.1, DZ - .5, -1)
    feet += [(X(24, MZ) - .85, MZ - .85, X(24, MZ) + .85, MZ + .85), (X(88, 10.8) - .8, 10.0, X(88, 10.8) + .8, 11.6),
             (TX - .72, TZ - .72, TX + .72, TZ + .72), (X(4, DZ), DZ, X(4, DZ) + 2.2, DZ + 1.0),
             (X(62, 11.4) - .4, 11.0, X(62, 11.4) + .4, 11.8)]
    lab_floor(c, feet)
    return finish_room(a, c, "in_holon_lab", ("lf0", "lf1", "lf2", "lf3", "lw3"), ("lf0", "lf1", "lf2", "lf3"), LAB_MUST)


def sevii_lab():
    """The Sevii Lab's machine room: the olive grid floor, three red-domed machines in a row along the back, bookcases
    either side of them and yellow desks with green chairs down the left. Maps: SeviiLab_Machine and SeviiLab."""
    a, c = room(dict(LAB, lf0="7b7b6a", lf1="949494", lf2="b4b4a4", lf3="c5c5b4", rd0="ac4139", rd1="cd6a6a", rd2="f69c94"))
    lab_wall(a, c)
    feet = []
    for i, v in enumerate((120, 152, 196)):
        x0 = X(v, WZ - .55)
        bookcase(c, x0, WZ - .55, seed=i + 7)
        feet.append((x0, WZ - .55, x0 + 2.6, WZ))
    # the three machines down the left, in a row back towards the wall
    for v, z in ((22, 8.4), (56, 10.0), (88, 11.8)):
        x = X(v, z)
        red_machine(c, x, z, .82)
        feet.append((x - .82, z - .82, x + .82, z + .82))
    DZ = WZ - 1.1
    yellow_desk(c, X(4, DZ), DZ, 2.4, .9)
    green_chair(c, X(4, DZ) + .6, DZ - .5, -1)
    green_chair(c, X(4, DZ) + 1.8, DZ - .5, -1)
    feet.append((X(4, DZ), DZ, X(4, DZ) + 2.4, DZ + .9))
    palm(c, X(104, WZ - .5), WZ - .5)
    lab_floor(c, feet)
    return finish_room(a, c, "in_sevii_lab", ("lf0", "lf1", "lf2", "lf3", "lw3"), ("lf0", "lf1", "lf2", "lf3"), LAB_MUST)


def silph():
    """Silph Co.'s office in Ube City: the grey grid floor, bookcases and the PC along the back wall, the framed mountain
    painting, yellow desks with green chairs down the left, a stack of cardboard boxes right of the enemy and potted palms.
    Maps: UbeCity_SilphCo_1F, 2F and 3F."""
    a, c = room(dict(LAB, sb0="6294c5", sb1="bdbdf6", mt0="7b7b9c", mt1="e6def6", cb0="736229", cb1="ac9429",
                     cb2="e6d54a", cb3="eee67b"))

    def painting(x, t, px):
        x0, x1, t0, t1 = X(150, WZ), X(196, WZ), 1.25, 2.6
        if not (x0 <= x <= x1 and t0 <= t <= t1):
            return None
        e = min(x - x0, x1 - x, t - t0, t1 - t)
        if e < max(.14, px * 1.2):
            return "dy0" if e > max(.06, px * .6) else "dyl"
        u, v = (x - x0) / (x1 - x0), (t - t0) / (t1 - t0)
        ridge = .62 - abs(u - .45) * 1.1
        if v < ridge:
            return "mt1" if v > ridge - .12 else "mt0"
        if v < .22:
            return "bk2"
        return "sb1" if v < .45 else "sb0"
    lab_wall(a, c, paint=painting)
    feet = []
    for i, v in enumerate((-4, 28, 206)):
        x0 = X(v, WZ - .55)
        bookcase(c, x0, WZ - .55, seed=i + 13)
        feet.append((x0, WZ - .55, x0 + 2.6, WZ))
    PZ = WZ - .45
    lab_pc(c, X(84, PZ), PZ)
    feet.append((X(84, PZ) - .7, PZ - .35, X(84, PZ) + .7, PZ + .35))
    # two desks end to end, chairs at their sides
    DZ = 9.2
    x0 = X(12, DZ)
    yellow_desk(c, x0, DZ, 1.1, 1.9)
    yellow_desk(c, x0 + 1.1, DZ, 1.1, 1.9)
    green_chair(c, x0 - .5, DZ + .6)
    green_chair(c, x0 - .5, DZ + 1.4)
    green_chair(c, x0 + 2.7, DZ + .6)
    green_chair(c, x0 + 2.7, DZ + 1.4)
    feet.append((x0, DZ, x0 + 2.2, DZ + 1.9))
    ramp = ("cb0", "cb1", "cb2", "cb3")                           # boxes by the right-hand bookcase
    BZ = WZ - .62
    crate(c, X(232, BZ), BZ, .8, .55, .55, 0, ramp)
    crate(c, X(232, BZ) + .82, BZ, .8, .55, .55, 0, ramp)
    crate(c, X(232, BZ) + .4, BZ + .02, .78, .52, .48, .55, ramp)
    feet.append((X(232, BZ), BZ, X(232, BZ) + 1.62, WZ))
    for v, z in ((104, 11.6), (130, WZ - .45)):
        palm(c, X(v, z), z)
        feet.append((X(v, z) - .3, z - .3, X(v, z) + .3, z + .3))
    lab_floor(c, feet)
    return finish_room(a, c, "in_silph", ("lf0", "lf1", "lf2", "lf3", "lw3"), ("lf0", "lf1", "lf2", "lf3"), LAB_MUST)


PLACES = [
    ("in_changu_base", "Torrent's base (under Changu Airport)", changu_base),
    ("in_changu_tower", "Changu Airport control tower", tower_cab),
    ("in_holon_lab", "Holon Research Tower 2F (as on dev)", holon_lab),
    ("in_sevii_lab", "Sevii Lab", sevii_lab),
    ("in_silph", "Silph Co. (Ube City)", silph),
]

SAT = dict(in_changu_base=.22, in_changu_tower=.30, in_holon_lab=.16, in_sevii_lab=.16, in_silph=.18)

# Indoor maps (and the tower, MAP_TYPE_NONE with no section picture): map entries only.
WHERE = dict(
    in_changu_base=["MAP_CHANGU_AIRPORT_HIDDEN_BASE", "MAP_CHANGU_AIRPORT_HIDDEN_BASE_B1F", "MAP_CHANGU_AIRPORT_HIDDEN_BASE_B2F"],
    in_changu_tower=["MAP_CHANGU_AIRPORT_TOWER", "MAP_CHANGU_AIRPORT_TOWER_FLOORS"],
    in_holon_lab=["MAP_HOLON_RESEARCH_TOWER_1F", "MAP_HOLON_RESEARCH_TOWER_2F"],
    in_sevii_lab=["MAP_SEVII_LAB", "MAP_SEVII_LAB_MACHINE"],
    in_silph=["MAP_UBE_CITY_SILPH_CO_1F", "MAP_UBE_CITY_SILPH_CO_2F", "MAP_UBE_CITY_SILPH_CO_3F"],
)
