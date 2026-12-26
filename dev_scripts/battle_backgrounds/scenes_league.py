"""The Pokemon League: the Elite Four's four rooms and the Champion's room, each drawn from its finished map.

The four rooms share one plan (data/maps/EverGrandeCity_*Room, gTileset_EliteFour): the blue back wall with its
panel seams, red lights and the row of cyan lamps along its foot, the League emblem over the far door, a darker row of
floor tiles along the wall, and the court: a platform in the room's own colour, with the cream court lines and the
half-coloured ring in the middle. Either side of the court an eight-sided hole in the platform shows the layer beneath,
each room's in its own finish (the map's hexagons are these holes, not pillars). The camera stands at the challenger's
end of the court and looks north at the door, which is moved right of the enemy so that it shows:

  Room 1 (Siya)   tan floor over rows of yellow light slats      (EverGrandeCity_SidneysRoom)
  Room 2 (Fue)    mauve floor over mossy stone                   (EverGrandeCity_PhoebesRoom)
  Room 3 (Stern)  pale lilac floor over blocks of ice            (EverGrandeCity_GlaciasRoom)
  Room 4 (Mawray) orange floor over grey spikes rimmed in red    (EverGrandeCity_DrakesRoom)

Rooms 1-3 are still Hoenn's (Dark, Ghost, Ice), so each also has a rethemed mockup for its member's type: Ghost
(dusk-violet floor over old slabs, mist and will-o'-wisps), Fire (warm basalt over lava) and Steel (riveted grey over
plates and girders). Room 4 is Dragon already.

The Champion's room (EverGrandeCity_ChampionsRoom) is the eight-sided glass hall: the raised pale teal platform
with its white rim, the glass walls in grey-green above and teal below on a navy grid, and the white steps up to
the emblem door at the back.

All five are indoors with no windows to the sky, so like the caves they have no night.
"""
import math

import bbkit as B
from bbkit import BArt, H, W, _h, noise, sx
from scenes_tosa_more import clearance
from scenes_tosa_towns import autofit, keep_pads, put_back
from world import fbm

# The League's blue wall, lamps and emblem door: the same in every room (gTileset_EliteFour)
WALL = dict(wl="417ba4", wd="414a6a", wm="316a7b", wb="5a98c4", wc="80bce0", ws="52688c", lc="4ab4d5", ll="7bc5f6", lw="ffffff", lg="cddeee",
            rd="f66231", em="94bdb4", ey="eee600", ep="ffac8b", eg="949c9c")

S = 1.6                                                           # one map square in world units
WZ = 22.0                                                         # the back wall
HZ = 20
CAM_H = 3.4
DOOR_X = 14.6                                                     # the emblem door, right of the enemy


def ground_at(c, X, Y):
    """Screen pixel -> world (x, z) on the floor."""
    d = c.ray(X, Y)
    t = (0 - c.pos[1]) / d[1]
    return c.pos[0] + d[0] * t, c.pos[2] + d[2] * t


LAMP_TOP = 1.0                                                    # where each uplighter's light leaves its cap


def lamp_xs(skip=()):
    return [k * S + S / 2 for k in range(-14, 16) if not any(abs(k * S + S / 2 - q) < r for q, r in skip)]


def cone(x, t, xs):
    """How an uplighter lights the wall at (x, t): 2 in the bright core just above the lamp, 1 in the cone widening up
    the wall, 0 outside."""
    if t < LAMP_TOP:
        return 0
    lx = min(xs, key=lambda q: abs(q - x))
    dx, h = abs(x - lx), t - LAMP_TOP
    w = .1 + .24 * h                                              # the cone opens as it climbs
    if h > 2.3 or dx > w:
        return 0
    return 2 if dx < w * .5 and h < 1.1 else 1


def back_wall(a, c, wall_h=4.8, lamps_at=()):
    """The blue wall: two-square panels, a dark seam with red lights between each, a column of dark slots in each
    panel, the light-blue trim with its red line at the top, and the ceiling above. Each uplighter (lamps_at) throws a
    cone of light up it: the panels go lighter inside it, and the seams a little lighter."""
    def wall(s_, t, px):
        k = base(s_, t, px)
        lit = cone(s_ - 60.0, t, lamps_at) if lamps_at else 0
        if lit and k == "wl":
            return "wc" if lit == 2 else "wb"
        if lit and k in ("wd", "wm") and t < wall_h - .5:
            return "ws" if lit == 2 or k == "wm" else k
        return k

    def base(s_, t, px):
        x = s_ - 60.0
        u = (x + 100 * S) % (2 * S)
        if t > wall_h - .35:
            return "rd" if t < wall_h - .27 else "ll"
        if t > wall_h - .5 or t < .3:
            return "wd"
        if t < .38:
            return "wm"
        if u < max(.16, px):
            if .55 < u / .16 < 1 or px > .1:
                return "wd"
            return "rd" if (t % .42) < .14 and 1.6 < t < wall_h - .8 else "wd"
        if u < .3:
            return "wm"
        if abs(u - S) < max(.06, px * .6) and 1.7 < t < wall_h - .8 and (t % .3) < .2:
            return "wd"
        return "wl"
    c.quad((-60.0, 0, WZ), (120.0, 0, 0), (0, wall_h, 0), wall)
    # the ceiling: light blue, with the seams of its panels
    def ceil(s_, t, px):
        z = WZ - t
        if (z % (2 * S)) < max(.12, px * 1.2):
            return "lc"
        return "ll"
    c.quad((-60.0, wall_h, WZ), (120.0, 0, 0), (0, 0, -WZ + 1), ceil)


def lamps(a, c, skip=()):
    """The row of uplighters along the wall's foot, one a square, as gTileset_EliteFour draws them: a little grey ring
    on the floor, a white glowing stem widening upwards, and a wide cyan cap over it, lit pale underneath by the stem."""
    for k in range(-14, 16):
        x = k * S + S / 2
        if any(abs(x - q) < r for q, r in skip):
            continue
        z = WZ - .55
        c.cyl(x, z, .3, 0, .1, lambda s_, y, px: "wd" if abs(s_) > .8 else "eg", "eg")          # the foot ring
        n = 7
        for i in range(n):                                        # the stem: white light, wider at the top
            y = .1 + i * .08
            r = .12 + .14 * i / (n - 1)
            c.cyl(x, z, r, y, y + .09, lambda s_, yy, px: "lg" if s_ > .5 else "lw")
        for i in range(8):                                        # the cap: pale underneath, cyan above, dark on the right
            y = .66 + i * .06
            r = .64 * math.cos(i / 8 * math.pi / 2) ** .6 + .05
            c.cyl(x, z, r, y, y + .07, lambda s_, yy, px, i=i: "ll" if i < 2 else "wm" if s_ > .6 else "lc")


def emblem_door(a, c, x0, w=2.6, h=3.6, y0=0.0, z=WZ - .05, fr=.25):
    """The far door with the League emblem in its glass: a navy frame with chamfered top corners, light-blue posts,
    the pale pane and the emblem (a ring, pink and white, with yellow points)."""

    def door(s_, t, px):
        if t > h - .5 and (s_ < .5 - (h - t) or s_ > w - .5 + (h - t)):
            return None                                           # the chamfered corners
        edge = min(s_, w - s_, h - t)
        if edge < max(.1, px):
            return "wd"
        if edge < .38:
            return "lc" if s_ < w / 2 else "wm"
        if t < .15:
            return "wd"
        cx, cy = w / 2, h * .55
        dx, dy = s_ - cx, t - cy
        r = math.hypot(dx, dy)
        if r < .62:
            if r > .5:
                return "wd"
            if r < .16:
                return "lw" if r < .1 else "wd"
            if abs(dy) < .05:
                return "wd"
            return "ep" if dy > 0 else "lw"
        if abs(abs(dx) - .78) < .12 and abs(abs(dy) - .78) < .12:
            return "ey"
        if abs(dx) < .04 or abs(dy) < .04:
            return "eg"
        return "lg" if t > h * .7 or (s_ + t) % 1.1 < .2 else "em"
    c.quad((x0 - w / 2, y0, z), (w, 0, 0), (0, h, 0), door)
    # the frame stands proud of the wall: light-blue faces on its sides and a cap
    # posts and lintel in one piece, the lintel's ends cut at 45 degrees like the map's arch
    def post(s_, t, px):
        return "ll" if s_ < max(.1, px) else "lc"
    c.box(x0 - w / 2 - fr, y0, z - .3, x0 - w / 2, y0 + h, z, post, None, lambda *_: "wm", lambda *_: "ll")
    c.box(x0 + w / 2, y0, z - .3, x0 + w / 2 + fr, y0 + h, z, lambda *_: "wm", lambda *_: "lc", None, lambda *_: "ll")
    L = w + 2 * fr

    def lintel(s_, t, px):
        if s_ < t or L - s_ < t:
            return None                                           # the cut ends
        return "ll" if t > fr - max(.1, px) else "lc"
    c.quad((x0 - L / 2, y0 + h, z - .3), (L, 0, 0), (0, fr, 0), lintel)
    c.quad((x0 - L / 2 + fr, y0 + h + fr, z - .3), (L - 2 * fr, 0, 0), (0, 0, .3), lambda *_: "ll")


def row_dz(z):
    """How much floor one screen row covers at distance z (the camera is level)."""
    return z * z / (CAM_H * 150)


def zcell(z):
    """The spacing of the floor's cross lines at distance z: half squares near, whole or double squares far, so that
    they stay at least two rows apart all the way back to the wall."""
    for cell in (S / 2, S, 2 * S):
        if cell >= 2.2 * row_dz(z):
            return cell
    return 2 * S


def room_floor(a, c, court, ring, holes=()):
    """The tiled floor: each half square a pale cell with a darker outline; the darker row along the wall; the cream
    court lines and the half-coloured ring at the court's middle (court = x0, x1, z0, z1; ring = (x, z, r))."""
    cx, cz, R = ring

    def floor(x, z, px):
        for P in holes:
            if P.inside(x, z):
                return None
            if P.inside(x, z, max(.1, px * 1.1)):
                return "wd"                                       # the navy rim round each hole
        u = (x + 100) % (S / 2)
        x_line = min(u, S / 2 - u) < max(.05, px * .6)            # the lines running back to the wall
        z_line = (z + 100) % zcell(z) < max(.05, row_dz(z) * .9)  # the lines across, every row they can be told apart
        if z > WZ - S:                                            # the darker row along the wall's foot
            return "t0" if x_line or z_line else "t1"
        lw_ = max(.1, px * 1.1)
        x0, x1, z0, z1 = court
        on_x = (abs(x - x0) < lw_ or abs(x - x1) < lw_) and z0 - lw_ < z < z1 + lw_
        on_z = (abs(z - z0) < lw_ or abs(z - z1) < lw_) and x0 - lw_ < x < x1 + lw_
        mid = abs(z - cz) < lw_ * .9 and x0 < x < x1
        r = math.hypot((x - cx), (z - cz))
        if on_x or on_z:
            corner = min(abs(x - x0), abs(x - x1)) < .3 and min(abs(z - z0), abs(z - z1)) < .3
            return "cg" if corner else "ln"
        if abs(r - R) < lw_ or abs(r - R * .3) < lw_ or (mid and (r > R or r < R * .3)):
            return "ln"
        if mid:
            return "ln"
        if R * .3 < r < R:
            far = z > cz
            u, v = (x + 100) % (S / 2), (z + 100) % (S / 2)
            edge = min(u, v, S / 2 - u, S / 2 - v) < max(.07, px * 1.2)
            if far:
                return "rf0" if edge else "rf1"
            return "t0" if edge else "t1"
        u, v = (x + 100) % (S / 2), (z + 100) % (S / 2)
        if x_line or z_line:
            return "t1"
        if zcell(z) == S / 2 and px < .07 and .26 < u < .54 and .26 < v < .54 and min(abs(u - .26), abs(u - .54), abs(v - .26), abs(v - .54)) < max(.05, px):
            return "t3"
        return "t2"
    c.ground(0, floor, 200)


class Pit:
    """One of the eight-sided holes either side of the court. The court is a platform; through each hole the layer
    beneath it shows (the spikes, the mossy bricks, the ice and so on), with the hole's own walls round it: a navy
    rim, then the floor slab's edge and the grey wall below (gTileset_EliteFour draws these as the hexagon's cap)."""

    def __init__(self, x0, z0, x1, z1, depth=1.6, ch=1.2):
        self.x0, self.z0, self.x1, self.z1, self.D, self.ch = x0, z0, x1, z1, depth, ch

    def inside(self, x, z, grow=0.0):
        x0, z0, x1, z1, ch = self.x0 - grow, self.z0 - grow, self.x1 + grow, self.z1 + grow, self.ch
        if not (x0 <= x <= x1 and z0 <= z <= z1):
            return False
        return min((x - x0) + (z - z0), (x1 - x) + (z - z0), (x - x0) + (z1 - z), (x1 - x) + (z1 - z)) >= ch

    def corners(self):
        x0, z0, x1, z1, ch = self.x0, self.z0, self.x1, self.z1, self.ch
        return [(x0 + ch, z0), (x1 - ch, z0), (x1, z0 + ch), (x1, z1 - ch), (x1 - ch, z1), (x0 + ch, z1), (x0, z1 - ch), (x0, z0 + ch)]


def pit(a, c, P, bottom, extras=None):
    """The hole's walls (seen from inside) and what lies at its bottom: bottom(x, z, px) paints the lower layer;
    extras(c, P) adds anything standing on it."""
    D = P.D
    pts = P.corners()
    for side, (p, q) in enumerate(zip(pts, pts[1:] + pts[:1])):
        lit = side in (5, 6, 7)                                   # the far and left walls catch the light

        def paint(s_, t, px, lit=lit):
            if t > D - max(.08, px):
                return "wd"
            if t > D - .3:
                return "cp0"
            if t < max(.06, px):
                return "wd"
            return "cp2" if lit and t > D - .42 else "cp1"
        c.quad((p[0], -D, p[1]), (q[0] - p[0], 0, q[1] - p[1]), (0, D, 0), paint)
    c.ground(-D, lambda x, z, px: bottom(x, z, px) if P.inside(x, z) else None, 200)
    if extras:
        extras(c, P)


def pit_spots(P, step, seed, jitter=.25, margin=.35):
    """Points on a grid across the bottom of a hole, a little shuffled."""
    out = []
    z = P.z0 + margin
    row = 0
    while z < P.z1 - margin:
        x = P.x0 + margin + (step / 2 if row % 2 else 0)
        while x < P.x1 - margin:
            jx, jz = (_h(int(x * 10), row, seed) - .5) * jitter, (_h(int(x * 10), row, seed + 1) - .5) * jitter
            if P.inside(x + jx, z + jz, -margin):
                out.append((x + jx, z + jz))
            x += step
        z += step * .8
        row += 1
    return out


# ------------------------------------------------------------------ what lies beneath (the rooms as they are)
def slats(x, z, px):
    """Room 1: navy, packed with rows of yellow light slats, some lit."""
    row = int((z + 100) / .32)
    if (z + 100) % .32 < max(.1, px * 1.2):
        return "pk"
    col = int((x + 100 + row % 3 * .3) / .9)
    u = (x + 100 + row % 3 * .3) % .9
    ln = .25 + .6 * _h(col, row, 5)
    if u < ln:
        return "py" if _h(col, row, 7) > .6 else "pd"
    return "pk"


def mossy(x, z, px):
    """Room 2: dark stone blocks, mossy at the joints, with dark hollows."""
    row = int((z + 100) / .5)
    off = .45 if row % 2 else 0
    col = int((x + 100 + off) / .9)
    u, v = (x + 100 + off) % .9, (z + 100) % .5
    if u < max(.08, px) or v < max(.08, px):
        return "pm" if _h(col, row, 8) > .5 else "pk"
    if _h(col, row, 3) > .8:
        return "pk"
    if v > .36 and _h(col * 3 + int(u * 8), row, 11) > .55:
        return "pm"
    return "ps" if _h(col, row, 4) > .4 else "pd"


def ice_floor(x, z, px):
    return "pf"


def ice_blocks(c, P):
    """Room 3: blocks of pale ice in a teal frame, with diagonal shine."""
    def face(s_, t, px, lit):
        if s_ < max(.06, px) or t < max(.06, px) or .86 - s_ < max(.06, px) or .6 - t < max(.06, px):
            return "pf"
        d = (s_ + t) % .5
        if d < .07:
            return "pg"
        if .14 < d < .18:
            return "pt"
        return "ps" if lit else "pd"
    for x, z in pit_spots(P, .95, 21, 0, .5):
        y0 = -P.D
        c.box(x - .43, y0, z - .43, x + .43, y0 + .6, z + .43,
              lambda s_, t, px: face(s_, t, px, True), lambda s_, t, px: face(s_, t, px, False),
              lambda s_, t, px: face(s_, t, px, False), lambda s_, t, px: "pg" if (s_ + t) % .6 < .08 else "ps")


def spike_floor(x, z, px):
    return "pk"


def spike_cones(c, P):
    """Room 4: rows of grey spikes, red at the foot, on navy."""
    for x, z in sorted(pit_spots(P, .8, 4), key=lambda q: -q[1]):
        y0 = -P.D
        c.tube((x, y0, z), (x, y0 + .15, z), .34, .3, ["pr", "pr", "pr"])
        c.tube((x, y0 + .15, z), (x, y0 + .8, z), .3, .02, ["pd", "ps", "pg"])


# ------------------------------------------------------------------ what lies beneath (the rooms rethemed)
def ghost_floor(x, z, px):
    """Ghost: old dark stone slabs, mist lying in the hollows."""
    u, v = (x + 100) % 1.1, (z + 100) % .8
    if u < max(.07, px) or v < max(.07, px):
        return "pk"
    if fbm(x * 1.3, z * 1.3, 5) > .58:
        return "pm"
    return "ps" if _h(int((x + 100) / 1.1), int((z + 100) / .8), 3) > .45 else "pd"


def ghost_fires(c, P):
    """Will-o'-wisps over the slabs, and a few leaning stone tablets."""
    spots = pit_spots(P, 1.3, 13, .6, .5)
    for k, (x, z) in enumerate(sorted(spots, key=lambda q: -q[1])):
        y0 = -P.D
        if k % 3 == 1:                                            # a stone tablet
            c.box(x - .25, y0, z - .08, x + .25, y0 + .6, z + .08, lambda s_, t, px: "py" if t > .62 else "pg",
                  lambda *_: "py", lambda *_: "py", lambda *_: "pg")
            continue
        h = .3 + .2 * _h(k, 1, 9)
        y = y0 + .3 + .25 * _h(k, 2, 9)
        c.tube((x, y, z), (x, y + h, z), .17, .02, ["gw0", "gw1", "gw2"])


def lava(x, z, px):
    """Fire: dark crust plates floating on glowing lava."""
    n = fbm(x * .9, z * 1.4, 8)
    if n > .56:
        return "pk" if n > .6 else "pd"
    if n > .52:
        return "fl1"
    if n > .44:
        return "fl2"
    return "fl3" if fbm(x * 2.2, z * 2.6, 9) > .5 else "fl2"


def steel_floor(x, z, px):
    """Steel: riveted plates."""
    u, v = (x + 100) % 1.2, (z + 100) % 1.2
    if u < max(.07, px) or v < max(.07, px):
        return "pk"
    if px < .07 and min(abs(u - .2), abs(u - 1.0)) < .07 and min(abs(v - .2), abs(v - 1.0)) < .07:
        return "pg"
    return "ps" if (int((x + 100) / 1.2) + int((z + 100) / 1.2)) % 2 else "pd"


def girders(c, P):
    """Steel: I-beams laid across the plates, and a few stacked blocks."""
    y0 = -P.D
    for k, z in enumerate((P.z0 + 1.4, P.z0 + 3.2, P.z1 - 1.0)):
        c.box(P.x0 - .2, y0, z - .22, P.x1 + .2, y0 + .4, z + .22,
              lambda s_, t, px: "pk" if .12 < t < .33 else "ps", lambda *_: "pd", lambda *_: "pd",
              lambda s_, t, px: "pg" if abs(t - .22) < max(.05, px) else "ps")
    for x, z in ((P.x0 + 2.4, P.z0 + 2.3), (P.x0 + 4.2, P.z1 - 2.0)):
        c.box(x - .45, y0, z - .45, x + .45, y0 + .7, z + .45,
              lambda s_, t, px: "pk" if min(s_, t, .9 - s_, .7 - t) < max(.06, px) else "ps",
              lambda *_: "pd", lambda *_: "pd", lambda s_, t, px: "pg" if min(s_, t, .9 - s_, .9 - t) < .14 else "ps")


ROOMS = dict(
    # as they are in the maps
    sidney=dict(floor=dict(t0="8b6241", t1="a48352", t2="c59462", t3="cda473", ln="eeeebd", cg="a4a4a4",
                           rf0="949c9c", rf1="a4a4a4"),
                pill=dict(pk="31314a", pd="7b7b31", py="d5d531"), bottom=slats,
                cap=("8b6241", "949c9c", "e6eeee")),
    phoebe=dict(floor=dict(t0="835a62", t1="94737b", t2="a47bac", t3="b48bbd", ln="eeeebd", cg="d5836a",
                           rf0="bd836a", rf1="d5836a"),
                pill=dict(pk="31314a", pd="5a5a41", ps="7b7b62", pm="73a429"), bottom=mossy,
                cap=("835a62", "bd836a", "e6ded5")),
    glacia=dict(floor=dict(t0="94a4bd", t1="a4acd5", t2="bdc5ff", t3="cdd5ff", ln="eeffff", cg="73a4ac",
                           rf0="629c9c", rf1="73a4ac"),
                pill=dict(pf="629c9c", pd="a4acd5", ps="bdd5ee", pg="eeffff", pt="41a4b4"), bottom=ice_floor,
                extras=ice_blocks, cap=("94a4bd", "629c9c", "bdd5ee")),
    drake=dict(floor=dict(t0="a45252", t1="b4625a", t2="e67341", t3="ff7341", ln="6a7b8b", cg="94a441",
                          rf0="c5cd00", rf1="dede00"),
               pill=dict(pk="414a6a", pd="6a7b8b", ps="a4a49c", pg="d5d5cd", pr="e67341"), bottom=spike_floor,
               extras=spike_cones, cap=("a45252", "c5cd00", "d5d5cd"), pad_hi="t3"),   # its court lines are grey
    # rethemed to the members' types
    # rethemed (dev_scripts/league_town/retheme_rooms.py uses the same colours; rf0 and the rims' middle band are one
    # palette slot in the rooms, and so are rf1 and the court's corner dots)
    ghost=dict(floor=dict(t0="4c4468", t1="5c547c", t2="746a94", t3="8478a4", ln="d8d0f0", cg="4c4468",
                          rf0="3c3858", rf1="4c4468"),
               pill=dict(pk="2c2c44", pd="44445c", ps="54546c", pm="7c7898", pg="8c8c9c", py="6c6c7c",
                         gw0="8c64c4", gw1="b494e8", gw2="e8e0fc"), bottom=ghost_floor, extras=ghost_fires,
               cap=("4c4468", "3c3858", "a4a4bc")),
    fire=dict(floor=dict(t0="5c4848", t1="6c5854", t2="8c7468", t3="a0887c", ln="f0cc94", cg="e0743c",
                         rf0="c44c30", rf1="e0743c"),
              pill=dict(pk="4c3434", pd="6c4038", fl1="c84c2c", fl2="ec8034", fl3="f8c45c"), bottom=lava,
              cap=("5c4848", "c44c30", "b4a49c")),
    steel=dict(floor=dict(t0="6c7484", t1="848c9c", t2="a4acb8", t3="bcc4cc", ln="eef2f6", cg="6c7c94",
                          rf0="6c7890", rf1="6c7c94"),
               pill=dict(pk="3c4454", pd="646c7c", ps="8c94a4", pg="c4ccd8"), bottom=steel_floor, extras=girders,
               cap=("6c7484", "6c7890", "d4dae2")),
)

LEFT_PIT = Pit(-11.5, 7.2, -3.4, 14.2, depth=.9, ch=1.5)
RIGHT_PIT = Pit(14.5, 7.2, 22.6, 14.2, depth=.9, ch=1.5)          # past the picture's right edge


def elite_room(key, name):
    R = ROOMS[key]
    pal = dict(WALL, **R["floor"], **R["pill"], cp0=R["cap"][0], cp1=R["cap"][1], cp2=R["cap"][2])
    a = BArt(pal)
    c = B.cam(a, CAM_H, HZ, 150)
    a.cam = c
    back_wall(a, c, lamps_at=lamp_xs(((DOOR_X, 1.8),)))
    emblem_door(a, c, DOOR_X)
    lamps(a, c, skip=((DOOR_X, 1.8),))
    # the court: its far line just in front of the enemy, its middle between the two pads
    ex, ez = ground_at(c, sx(176), 63)
    px_, pz = ground_at(c, sx(66), 117)
    mx, mz = (ex + px_) / 2, (ez + pz) / 2
    court = (LEFT_PIT.x1 + .9, mx + 7.6, pz - 2.0, ez + 2.4)
    room_floor(a, c, court, (mx, mz, 1.9), holes=(LEFT_PIT, RIGHT_PIT))
    for P in (LEFT_PIT, RIGHT_PIT):
        pit(a, c, P, R["bottom"], R.get("extras"))
    fl = R["floor"]
    B.draw_pads(a, c, ("t0", "t1", "t2", "t3", R.get("pad_hi", "ln")))
    B.pad_rims(a, "t0", "t0")
    a.floor_names = set(fl)
    a.no_night = True
    print("  floor above pads:", clearance(a))
    autofit(a, "lg_" + key, must=("wd",))
    return a


def sidney_room():
    """Room 1, Siya's, as it is: the tan floor, and rows of yellow light slats in the pits. Map: EverGrandeCity_SidneysRoom."""
    return elite_room("sidney", "Room 1")


def phoebe_room():
    """Room 2, Fue's, as it is: the mauve floor over mossy stone. Map: EverGrandeCity_PhoebesRoom."""
    return elite_room("phoebe", "Room 2")


def glacia_room():
    """Room 3, Stern's, as it is: the pale lilac floor over blocks of ice. Map: EverGrandeCity_GlaciasRoom."""
    return elite_room("glacia", "Room 3")


def drake_room():
    """Room 4, Mawray's: the orange floor over grey spikes. Map: EverGrandeCity_DrakesRoom. Already Dragon."""
    return elite_room("drake", "Room 4")


def ghost_room():
    """Room 1 rethemed for Siya (Ghost): a dusk-violet floor over old stone slabs, mist and will-o'-wisps."""
    return elite_room("ghost", "Room 1")


def fire_room():
    """Room 2 rethemed for Fue (Fire): a warm basalt floor with red court lines over lava."""
    return elite_room("fire", "Room 2")


def steel_room():
    """Room 3 rethemed for Stern (Steel): riveted steel-grey floor over plates, girders and blocks."""
    return elite_room("steel", "Room 3")


# ------------------------------------------------------------------ the Champion's room
def champion_room():
    """Haru's room: the raised pale teal platform with its white rim, the eight-sided glass hall round it (grey-green
    panes above, teal below, on a navy grid), and the white steps at the back up to the emblem door, moved right of the
    enemy. Map: EverGrandeCity_ChampionsRoom."""
    a = BArt(dict(WALL, f0="529494", f1="6abdbd", f2="9cd5d5", f3="cde6e6", rim="e6e6ee",
                  gg0="7b8373", gg1="a4a494", gt0="41acac", gt1="62a4a4", st0="cdcdd5", st1="c5c5c5"))
    c = B.cam(a, CAM_H, HZ, 150)
    a.cam = c
    BZ = WZ + 1.0                                                 # the back wall, a little further than the rooms'
    HALF = 19.0                                                   # half the back wall's width (past the door)
    D = 9.0                                                       # how far the diagonal walls come forward
    wall_h = 7.5

    def glass_wall(s_, t, px, dark=False):
        u, v = (s_ + 100) % 1.6, t % 1.2
        bar = u < max(.12, px * 1.1) or v < max(.12, px * 1.1)
        if bar:
            if u < max(.12, px * 1.1) and v < max(.12, px * 1.1) and px < .1:
                return "wm"                                       # the joints
            return "wd"
        if t < 2.6:
            k = "gt0" if dark else ("gt1" if v > .9 or u > 1.3 else "f1")
            return k
        if t < 3.0:
            return "lg"
        return "gg0" if dark else ("gg1" if (u + v) % 1.4 > .25 else "gg0")
    c.quad((-HALF, 0, BZ), (2 * HALF, 0, 0), (0, wall_h, 0), glass_wall)
    for sgn in (-1, 1):
        p = (sgn * HALF, 0, BZ)
        q = (sgn * (HALF + D), 0, BZ - D)
        c.quad(p, (q[0] - p[0], 0, q[2] - p[2]), (0, wall_h, 0), lambda s_, t, px, sg=sgn: glass_wall(s_, t, px, dark=sg > 0))
    # the door at the back: a raised white landing reaching forward to the platform, its front faced in white tiles
    # on a navy grid, and the door on it in a thick blue frame (gTileset_EliteFour's Champion door)
    STX = DOOR_X - .6
    LW, LH, LD = 2.6, 1.4, 3.3                                    # half width, height, depth of the landing

    def tiles(s_, t, px):
        u, v = s_ % 1.3, t % .7
        if u < max(.08, px) or v < max(.08, px):
            return "wd"
        return "lw" if v > .3 else "st0"
    c.box(STX - LW, 0, BZ - LD, STX + LW, LH, BZ, tiles, tiles, tiles,
          lambda s_, t, px: "lw" if t < max(.15, px) else "lg")
    emblem_door(a, c, STX, 3.0, 4.0, LH, BZ - .05, fr=.5)
    # the raised platform: pale teal, its white rim and its teal edge face; the lower floor round it
    PZ = BZ - 3.2                                                 # the platform's back edge
    def plat(x, z, px):
        cut = abs(x) - (HALF + D - 4.0) + (z - (PZ - 6.0))
        if z > PZ or cut > 0:
            return None
        edge = min(PZ - z, -cut)
        if edge < max(.15, px * 1.2):
            return "rim"
        u, v = (x + 100) % 3.2, (z + 100) % 3.2
        if px < .07 and (u < max(.04, px * .8) or v < max(.04, px * .8)):
            return "f1"
        return "f2" if edge > .6 or (int(x * 4) + int(z * 4)) % 2 else "f3"
    c.ground(.6, plat, 200)
    c.quad((-30.0, 0, PZ), (60.0, 0, 0), (0, .6, 0), lambda s_, t, px: "rim" if t > .5 else "f1" if t > .25 else "f0")
    c.ground(0, lambda x, z, px: "f0" if (int((x + 100) / 1.6) + int((z + 100) / 1.6)) % 2 else "gt1", 200)
    # the pads, on the platform
    c2 = B.cam(a, CAM_H - .6, HZ, 150)                            # pads lie on the platform, .6 up
    c2.z = c.z
    B.draw_pads(a, c2, ("f0", "f1", "f2", "f3", "rim"))
    B.pad_rims(a, "f0", "f0")
    a.cam = c2
    a.floor_names = {"f0", "f1", "f2", "f3", "rim"}
    a.no_night = True
    print("  floor above pads:", clearance(a))
    autofit(a, "lg_champion", must=("wd",))
    return a


PLACES = [
    ("lg_room1", "League: Room 1 (Siya) as it is", sidney_room),
    ("lg_room1_ghost", "Room 1 rethemed: Ghost", ghost_room),
    ("lg_room2", "League: Room 2 (Fue) as it is", phoebe_room),
    ("lg_room2_fire", "Room 2 rethemed: Fire", fire_room),
    ("lg_room3", "League: Room 3 (Stern) as it is", glacia_room),
    ("lg_room3_steel", "Room 3 rethemed: Steel", steel_room),
    ("lg_room4", "League: Room 4 (Mawray), already Dragon", drake_room),
    ("lg_champion", "League: Champion's room (Haru)", champion_room),
]

SAT = dict(lg_room1=.36, lg_room2=.34, lg_room3=.30, lg_room4=.46, lg_champion=.26,
           lg_room1_ghost=.30, lg_room2_fire=.38, lg_room3_steel=.16)

# The rooms are indoor maps, so only map entries work for them (checked before the sections, indoor or not).
# Rooms 1-3 were rethemed in the game (owner, 26 December 2026: dev_scripts/league_town/retheme_rooms.py), so they take
# the rethemed pictures; lg_room1-3 stay as mockups of the rooms as Hoenn left them.
WHERE = dict(
    lg_room1_ghost=["MAP_EVER_GRANDE_CITY_SIDNEYS_ROOM"],
    lg_room2_fire=["MAP_EVER_GRANDE_CITY_PHOEBES_ROOM"],
    lg_room3_steel=["MAP_EVER_GRANDE_CITY_GLACIAS_ROOM"],
    lg_room4=["MAP_EVER_GRANDE_CITY_DRAKES_ROOM"],
    lg_champion=["MAP_EVER_GRANDE_CITY_CHAMPIONS_ROOM"],
)
