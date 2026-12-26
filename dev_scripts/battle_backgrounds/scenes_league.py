"""The Pokemon League: the Elite Four's four rooms and the Champion's room, each drawn from its finished map.

The four rooms share one plan (data/maps/EverGrandeCity_*Room, gTileset_EliteFour): the blue back wall with its
panel seams, red lights and the row of cyan lamps along its foot, the League emblem over the far door, a darker row of
floor tiles along the wall, the tiled floor in the room's own colour with the cream court lines and the half-coloured
ring in the middle, and the two tall eight-sided pillars either side of the court, each room's in its own finish.
The camera stands at the challenger's end of the court and looks north at the door, which is moved right of the
enemy so that it shows. Only the floor colours, the ring and the pillars change from room to room:

  Room 1 (Siya)   tan floor, navy pillars full of yellow light slats      (EverGrandeCity_SidneysRoom)
  Room 2 (Fue)    mauve floor, dark pillars of mossy stone                 (EverGrandeCity_PhoebesRoom)
  Room 3 (Stern)  pale lilac floor, pillars of glass panes                 (EverGrandeCity_GlaciasRoom)
  Room 4 (Mawray) orange floor, pillars of grey spikes rimmed in red       (EverGrandeCity_DrakesRoom)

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

# The League's blue wall, lamps and emblem door: the same in every room (gTileset_EliteFour)
WALL = dict(wl="417ba4", wd="414a6a", wm="316a7b", lc="4ab4d5", ll="7bc5f6", lw="ffffff", lg="cddeee",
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


def back_wall(a, c, wall_h=4.8):
    """The blue wall: two-square panels, a dark seam with red lights between each, a column of dark slots in each
    panel, the light-blue trim with its red line at the top, and the ceiling above."""
    def wall(s_, t, px):
        x = s_ - 60.0
        u = (x + 100 * S) % (2 * S)
        if t > wall_h - .35:
            return "rd" if t < wall_h - .27 else "ll"
        if t > wall_h - .5:
            return "wd"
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
    """The row of cyan lamps at the wall's foot, one a square, each throwing its light up the wall."""
    for k in range(-14, 16):
        x = k * S + S / 2
        if any(abs(x - q) < r for q, r in skip):
            continue
        z = WZ - .25
        # the light on the wall behind
        c.quad((x - .55, 1.0, WZ - .01), (1.1, 0, 0), (0, .75, 0),
               lambda s_, t, px: "lg" if abs(s_ - .55) < .55 * (1 - t / .75) + .12 else None)
        # the shade: a little dome on a white foot
        c.box(x - .2, 0, z - .12, x + .2, .55, z + .12, lambda *_: "lw", lambda *_: "lg", lambda *_: "lg", lambda *_: "lw")
        for i in range(8):
            y = .55 + i * .06
            r = .6 * math.cos(i / 8 * math.pi / 2) + .06
            c.cyl(x, z, r, y, y + .07, lambda s_, yy, px: "wm" if s_ > .55 else "lc" if s_ > -.35 else "ll")


def emblem_door(a, c, x0, w=2.6, h=3.6, y0=0.0, z=WZ - .05):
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
    c.box(x0 - w / 2 - .25, y0, z - .3, x0 - w / 2, y0 + h - .3, z, lambda *_: "lc", None, lambda *_: "wm", lambda *_: "ll")
    c.box(x0 + w / 2, y0, z - .3, x0 + w / 2 + .25, y0 + h - .3, z, lambda *_: "wm", lambda *_: "lc", None, lambda *_: "ll")
    c.box(x0 - w / 2 + .3, y0 + h, z - .3, x0 + w / 2 - .3, y0 + h + .25, z, lambda *_: "lc", None, None, lambda *_: "ll")


def room_floor(a, c, court, ring):
    """The tiled floor: each half square a pale cell with a darker outline; the darker row along the wall; the cream
    court lines and the half-coloured ring at the court's middle (court = x0, x1, z0, z1; ring = (x, z, r))."""
    cx, cz, R = ring

    def floor(x, z, px):
        if z > WZ - S:                                            # the darker row along the wall's foot
            u, v = (x + 100) % (S / 2), (z + 100) % (S / 2)
            if min(u, v, S / 2 - u, S / 2 - v) < max(.07, px * 1.2):
                return "t0"
            return "t1" if (u > .2 and v > .2 and u < .6 and v < .6) else "t0"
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
        if px < .08 and min(u, v, S / 2 - u, S / 2 - v) < max(.05, px):
            return "t1"
        if px < .06 and .26 < u < .54 and .26 < v < .54 and min(abs(u - .26), abs(u - .54), abs(v - .26), abs(v - .54)) < max(.05, px):
            return "t3"
        return "t2"
    c.ground(0, floor, 200)


def octo_pillar(a, c, x0, z0, wid, dep, hgt, face, cap, ch=.5):
    """One of the tall eight-sided pillars: a front face, two chamfers and the sides (all painted by face(s, t, px, side)),
    a navy outline, and the cap (cap = band, bevel, highlight colours)."""
    x1, z1 = x0 + wid, z0 + dep
    pts = [(x0 + ch, z0), (x1 - ch, z0), (x1, z0 + ch), (x1, z1 - ch), (x1 - ch, z1), (x0 + ch, z1), (x0, z1 - ch), (x0, z0 + ch)]
    for side, (p, q) in enumerate(zip(pts, pts[1:] + pts[:1])):
        if side in (4, 5, 6):                                     # the back faces never show
            continue
        L = math.hypot(q[0] - p[0], q[1] - p[1])

        def paint(s_, t, px, side=side, L=L):
            if s_ < max(.06, px) or L - s_ < max(.06, px) or t < max(.08, px):
                return "wd"
            if t > hgt - .7:
                if t > hgt - .1:
                    return "wd"
                return cap[0] if t > hgt - .38 else (cap[2] if side in (0, 7) and t > hgt - .5 else cap[1])
            return face(s_ if side != 7 else s_ - L, t, px, side)
        c.quad((p[0], 0, p[1]), (q[0] - p[0], 0, q[1] - p[1]), (0, hgt, 0), paint)
    # the cap seen from above
    def top(s_, t, px):
        X, Z = x0 + s_, z0 + t
        if (X - x0) + (Z - z0) < ch or (x1 - X) + (Z - z0) < ch or (X - x0) + (z1 - Z) < ch or (x1 - X) + (z1 - Z) < ch:
            return None
        if min(X - x0, x1 - X, Z - z0, z1 - Z) < max(.08, px):
            return "wd"
        return cap[1]
    c.quad((x0, hgt, z0), (wid, 0, 0), (0, 0, dep), top)


# ------------------------------------------------------------------ the pillars' finishes
def slats(s_, t, px, side):
    """Room 1: navy, packed with yellow light slats in columns, some lit."""
    col = int((s_ + 10) / .32)
    if (s_ + 10) % .32 < max(.08, px):
        return "pk"
    row = int(t / .16)
    if t % .16 < max(.06, px * .8):
        return "pk"
    q = _h(col, row, 5)
    lvl = _h(col, 0, 9) * 2.2 + .4
    if t < lvl:
        return "py" if q > .55 and side == 0 else "pd"
    return "pk"


def mossy(s_, t, px, side):
    """Room 2: dark stone blocks, mossy at the joints, with dark hollows."""
    row = int(t / .42)
    off = .45 if row % 2 else 0
    col = int((s_ + 10 + off) / .9)
    u, v = (s_ + 10 + off) % .9, t % .42
    hole = _h(col, row, 3) > .78
    if u < max(.07, px) or v < max(.07, px):
        return "pm" if _h(col, row, 8) > .55 else "pk"
    if hole:
        return "pk"
    if v > .3 and _h(col * 3 + int(u * 8), row, 11) > .6:
        return "pm"
    return "ps" if side == 0 else "pd"


def glass(s_, t, px, side):
    """Room 3: panes of pale glass in a teal frame, with diagonal shine."""
    u, v = (s_ + 10) % .8, t % .75
    if u < max(.08, px) or v < max(.08, px):
        return "pf"
    d = (u + v) % .5
    if d < .07:
        return "pg"
    if .14 < d < .18:
        return "pd" if side else "pt"
    return "ps" if side == 0 else "pd"


def spikes(s_, t, px, side):
    """Room 4: overlapping grey spikes, like scales, each rimmed in red at the foot, on navy."""
    row = int(t / .55)
    off = .35 if row % 2 else 0
    u = (s_ + 10 + off) % .7 - .35
    v = (t % .55) / .55                                           # 0 at the foot of a spike, 1 at its tip
    w = .33 * (1 - v)
    if abs(u) < w:
        if v < .12:
            return "pr"
        if u < -w * .3:
            return "pg" if side == 0 else "ps"
        return "ps" if u < w * .4 else "pd"
    return "pk"


ROOMS = dict(
    sidney=dict(floor=dict(t0="8b6241", t1="a48352", t2="c59462", t3="cda473", ln="eeeebd", cg="a4a4a4",
                           rf0="949c9c", rf1="a4a4a4"),
                pill=dict(pk="31314a", pd="7b7b31", py="d5d531"), face=slats,
                cap=("8b6241", "949c9c", "e6eeee"), sat=.30),
    phoebe=dict(floor=dict(t0="835a62", t1="94737b", t2="a47bac", t3="b48bbd", ln="eeeebd", cg="d5836a",
                           rf0="bd836a", rf1="d5836a"),
                pill=dict(pk="31314a", pd="5a5a41", ps="7b7b62", pm="73a429"), face=mossy,
                cap=("835a62", "bd836a", "e6ded5"), sat=.28),
    glacia=dict(floor=dict(t0="94a4bd", t1="a4acd5", t2="bdc5ff", t3="cdd5ff", ln="eeffff", cg="73a4ac",
                           rf0="629c9c", rf1="73a4ac"),
                pill=dict(pf="629c9c", pd="a4acd5", ps="bdd5ee", pg="eeffff", pt="41a4b4"), face=glass,
                cap=("94a4bd", "629c9c", "bdd5ee"), sat=.24),
    drake=dict(floor=dict(t0="a45252", t1="b4625a", t2="e67341", t3="ff7341", ln="6a7b8b", cg="94a441",
                          rf0="c5cd00", rf1="dede00"),
               pill=dict(pk="414a6a", pd="6a7b8b", ps="a4a49c", pg="d5d5cd", pr="e67341"), face=spikes,
               cap=("a45252", "c5cd00", "d5d5cd"), sat=.34, pad_hi="t3"),   # its court lines are grey
)


def elite_room(key, name):
    R = ROOMS[key]
    pal = dict(WALL, **R["floor"], **R["pill"], cp0=R["cap"][0], cp1=R["cap"][1], cp2=R["cap"][2])
    a = BArt(pal)
    c = B.cam(a, CAM_H, HZ, 150)
    a.cam = c
    back_wall(a, c)
    emblem_door(a, c, DOOR_X)
    lamps(a, c, skip=((DOOR_X, 1.8),))
    # the court: its far line just in front of the enemy, its middle between the two pads
    ex, ez = ground_at(c, sx(176), 63)
    px_, pz = ground_at(c, sx(66), 117)
    mx, mz = (ex + px_) / 2, (ez + pz) / 2
    court = (mx - 7.6, mx + 7.6, pz - 2.0, ez + 2.4)
    room_floor(a, c, court, (mx, mz, 1.9))
    # the two pillars either side of the court, the right one half off the picture
    # the two pillars either side of the court; only the left one shows (the right one is past the picture's edge)
    for x0 in (-8.0, 11.0):
        octo_pillar(a, c, x0, 9.0, 2.6, 4.2, 4.4, R["face"], ("cp0", "cp1", "cp2"))
    fl = R["floor"]
    B.draw_pads(a, c, ("t0", "t1", "t2", "t3", R.get("pad_hi", "ln")))
    B.pad_rims(a, "t0", "t0")
    a.floor_names = set(fl)
    a.no_night = True
    print("  floor above pads:", clearance(a))
    autofit(a, "lg_" + key, must=("wd",))
    return a


def sidney_room():
    """Room 1, Siya's: the tan floor and the navy pillars full of yellow light. Map: EverGrandeCity_SidneysRoom."""
    return elite_room("sidney", "Room 1")


def phoebe_room():
    """Room 2, Fue's: the mauve floor and the mossy stone pillars. Map: EverGrandeCity_PhoebesRoom."""
    return elite_room("phoebe", "Room 2")


def glacia_room():
    """Room 3, Stern's: the pale lilac floor and the glass pillars. Map: EverGrandeCity_GlaciasRoom."""
    return elite_room("glacia", "Room 3")


def drake_room():
    """Room 4, Mawray's: the orange floor and the pillars of grey spikes. Map: EverGrandeCity_DrakesRoom."""
    return elite_room("drake", "Room 4")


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
    HALF = 15.0                                                   # half the back wall's width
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
    # the door at the back, up four white steps between navy posts
    STX = DOOR_X - .6
    SW = 2.6
    for i in range(4):
        y0, y1 = i * .4, (i + 1) * .4
        z0 = BZ - 3.0 + i * .7
        c.box(STX - SW, y0, z0, STX + SW, y1, BZ, lambda s_, t, px: "st1" if t < .1 else "st0", None, None,
              lambda s_, t, px: "rim" if t < .14 else "lw")
    for x in (STX - SW - .25, STX + SW):
        c.box(x, 0, BZ - 3.1, x + .25, 1.9, BZ, lambda *_: "wd", lambda *_: "wm", lambda *_: "wm", lambda *_: "wm")
    emblem_door(a, c, STX, 3.4, 4.4, 1.6, BZ - .05)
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
    ("lg_room1", "League: Room 1 (Siya)", sidney_room),
    ("lg_room2", "League: Room 2 (Fue)", phoebe_room),
    ("lg_room3", "League: Room 3 (Stern)", glacia_room),
    ("lg_room4", "League: Room 4 (Mawray)", drake_room),
    ("lg_champion", "League: Champion's room (Haru)", champion_room),
]

SAT = dict(lg_room1=.36, lg_room2=.34, lg_room3=.30, lg_room4=.46, lg_champion=.26)

# The rooms are indoor maps, so only map entries work for them (checked before the sections, indoor or not).
WHERE = dict(
    lg_room1=["MAP_EVER_GRANDE_CITY_SIDNEYS_ROOM"],
    lg_room2=["MAP_EVER_GRANDE_CITY_PHOEBES_ROOM"],
    lg_room3=["MAP_EVER_GRANDE_CITY_GLACIAS_ROOM"],
    lg_room4=["MAP_EVER_GRANDE_CITY_DRAKES_ROOM"],
    lg_champion=["MAP_EVER_GRANDE_CITY_CHAMPIONS_ROOM"],
)
