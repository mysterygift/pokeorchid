"""05: round 2 of the inside. The liked newsroom (inside B) grown into three rooms on one map, 21 x 18, the Gen 3 way
(the Weather Institute's partitions: a wall across the map with an opening, a wall down it with a gap at the foot).

  studio   rows 0-8, the whole width: weather corner (green screen and wall map), news desk in front of a video wall,
           interview set on the red rug; three pedestal cameras, four lights on stands
  lobby    bottom left: reception desk under the station's emblem, the live picture on a TV, a sofa for guests,
           the way out at the foot; an opening (x7-8) through the wall into the studio
  gallery  bottom right, dim: a window onto the studio, the monitor bank, the vision mixer with the crew behind it;
           reached through the gap at the foot of the wall between it and the lobby (x11, row 17)

Battle Dome walls, floors and furniture as in inside B; Record Corner green screen and video wall; Pokemon Center wall
map; the Weather Institute's partition caps and posts recoloured 1:1 onto the Dome's wall palette. New: new_tiles.py.
"""
import sys

from kit import *
import inside
import new_tiles as N
from camera import camera_tiles2

V = 2
W, H = 21, 18
D = Source("building", "battle_dome", "Battle Dome")
RC = Source("building", "cable_club", "Record Corner")
LAB = Source("building", "lab", "Weather Institute")
PAL = dict(dome10=D.p.pal(10), dome7=D.p.pal(7), bld2=D.p.pal(2))
DARKER = {11: 10, 10: 9, 8: 7, 7: 6}           # floor shade, blue-grey and mint, in the Dome's palette 7


def blue(x, y):
    return 0x346 if (x + y) % 2 else 0x345


def mint(x, y):
    return 0x341 if (x + y) % 2 else 0x340


def near_map(frm, to):
    return {k: min(range(1, 16), key=lambda j: sum((a - b_) ** 2 for a, b_ in zip(frm[k], to[j]))) for k in range(16)}


def put_rc(b, src, m, x, y, to=None, under=None):
    """a vanilla piece in another tileset's palette: each colour index goes to the nearest colour of `to` (Dome 7)"""
    to = to or D.p.pal(7)
    b.put(src, m, x, y, under=under)
    for q in range(4):
        st = b.q[x, y, q]
        for i, l in enumerate(st):
            if l.pal != tuple(to) and (not under or i > 0):
                mp = near_map(l.pal, to)
                st[i] = Layer(tuple(mp[v] if v else 0 for v in l.t), to, l.src, "recoloured")


def stamp(b, art, x, y, pal, name, how="new"):
    """a drawing laid over the cells from (x, y), one 8 x 8 tile at a time, in the top layer"""
    for (tx, ty), t in N.tiles(art).items():
        if any(t):
            b.over(x + tx // 2, y + ty // 2, (ty % 2) * 2 + tx % 2, Layer(t, pal, name, how))


def shade(b, x, y, mask):
    """darken the floor (bottom layer) under a mask of pixels counted from cell (x, y)"""
    hit = {}
    for px, py in mask:
        hit.setdefault((x + px // 16, y + py // 16, (py % 16) // 8 * 2 + (px % 16) // 8), []).append((px % 8, py % 8))
    for k, pts in hit.items():
        if k not in b.q:
            continue
        fl = b.q[k][0]
        t = list(fl.t)
        for i, j in pts:
            t[j * 8 + i] = DARKER.get(t[j * 8 + i], t[j * 8 + i])
        b.q[k][0] = Layer(t, fl.pal, "floor shadow", "cut out")


def piece(name):
    p = next(p for p in N.PIECES if p[0] == name)
    return (p[2] if V == 2 else p[1]), PAL[p[3]]


def place(b, name, x, y, flip=False, **kw):
    f, pal = piece(name)
    a = f(**kw) if kw else f()
    if flip:
        a.px = [r[::-1] for r in a.px]
    stamp(b, a, x, y, pal, name + " (new)")
    if name == "vision mixer" and V == 2:
        shade(b, x, y, N.mixer_shadow())


def light(b, x, y, face):
    if V == 2:
        a = N.light_v2(face)
    else:
        a = N.light_v1()
    stamp(b, a, x, y, PAL["bld2"], "studio light (new)")


def cam(b, x, y, flip=False):
    """the studio camera from round 1 (already given its perspective pass), Building primary palette 2"""
    for (cx, cy), t in camera_tiles2().items():
        if flip:
            cx, t = 1 - cx, flips(t)[1]
        if any(t):
            b.over(x, y + cy // 2, (cy % 2) * 2 + cx, Layer(t, PAL["bld2"], "camera (round 1)", "new"))


def plant(b, x, y, floor):
    b.put(D, 0x2E8, x, y, under=(D, floor(x, y)))
    b.put(D, 0x2F0, x, y + 1, under=(D, floor(x, y + 1)))


def rooms():
    b = Board(W, H)
    # ---------------------------------------------------------------- floors
    for y in range(3, 9):
        for x in range(W):
            b.put(D, 0x34C if y == 3 and x % 2 == 0 else 0x34D if y == 3 else blue(x, y), x, y)
    for y in range(13, H):
        for x in range(W):
            if x < 11:
                b.put(D, (0x342 if x % 2 else 0x343) if y == 13 else mint(x, y), x, y)
            else:
                b.put(D, (0x34C if x % 2 == 0 else 0x34D) if y == 13 else blue(x, y), x, y)
    # ---------------------------------------------------------------- studio back wall
    for x in range(W):
        b.put(D, 0x350, x, 0), b.put(D, 0x20C, x, 1), b.put(D, 0x214, x, 2)
    for i, (t, m, f) in enumerate(zip((0x294, 0x295, 0x295, 0x296), (0x29C, 0x29D, 0x29D, 0x29E), (0x2A4, 0x2A5, 0x2A5, 0x2A6))):
        b.put(RC, t, 1 + i, 0), b.put(RC, m, 1 + i, 1)              # green screen
        b.put(RC, f, 1 + i, 2, quads=(0, 1)), b.put(D, 0x214, 1 + i, 2, quads=(2, 3))
    inside.wall_map(b, 5, 1)                                         # the weather map beside it
    for i in range(3):                                               # video wall behind the news desk
        b.put(RC, 0x297, 8 + i, 0), b.put(RC, 0x29F, 8 + i, 1)
        b.put(RC, 0x2A7, 8 + i, 2, quads=(0, 1)), b.put(D, 0x214, 8 + i, 2, quads=(2, 3))
    b.put(D, 0x23D, 15, 1), b.put(D, 0x23E, 16, 1)                   # the station's emblem over the interview set
    # ---------------------------------------------------------------- studio sets
    for i, (t, f) in enumerate(zip((0x374, 0x375, 0x376, 0x360, 0x361, 0x362), (0x37C, 0x37D, 0x37E, 0x368, 0x369, 0x36A))):
        b.put(D, t, 6 + i, 4, under=(D, blue(6 + i, 4)))            # news desk: laptop counter and board counter
        b.put(D, f, 6 + i, 5, under=(D, blue(6 + i, 5)))
    b.put(D, 0x364, 15, 4, under=(D, blue(15, 4)))                   # interview: two armchairs facing each other
    b.put(D, 0x364, 17, 4, under=(D, blue(17, 4)), flip=True)
    b.put(D, 0x356, 16, 4, under=(D, blue(16, 4)))                   # a little plant between them
    plant(b, 13, 3, blue)
    plant(b, 19, 3, blue)
    light(b, 0, 3, 1)
    light(b, 5, 3, -1)
    light(b, 14, 5, 1)
    light(b, 20, 5, -1)
    cam(b, 3, 6)
    cam(b, 9, 6)
    cam(b, 16, 6, flip=True)
    # ---------------------------------------------------------------- the wall across: cap, faces, skirting
    for x in range(W):
        if x in (7, 8):
            b.put(D, blue(x, 9), x, 9)
            for y in (10, 11, 12):
                b.put(D, mint(x, y), x, y)
            continue
        if x in (6, 9):
            for y, m in ((9, 0x270), (10, 0x278), (11, 0x278), (12, 0x280)):
                put_rc(b, LAB, m, x, y, under=(D, blue(x, y) if y == 9 else mint(x, y)))
            continue
        if x == 11:
            for y in range(9, 13):
                put_rc(b, LAB, 0x26B, x, y)
            continue
        put_rc(b, LAB, 0x25F, x, 9)
        b.put(D, 0x20C, x, 10), b.put(D, 0x20C, x, 11), b.put(D, 0x214, x, 12)
    # the wall down the middle, its foot a post, then the gap
    put_rc(b, LAB, 0x26B, 11, 13)
    for y, m in ((14, 0x270), (15, 0x278), (16, 0x280)):
        put_rc(b, LAB, m, 11, y, under=(D, mint(11, y)))
    b.put(D, mint(11, 17), 11, 17)
    # ---------------------------------------------------------------- lobby
    b.put(D, 0x23D, 2, 11), b.put(D, 0x23E, 3, 11)                   # emblem behind reception
    inside.tv(b, 5, 11)                                              # the live picture
    for i, (t, f) in enumerate(zip((0x374, 0x375, 0x376), (0x37C, 0x37D, 0x37E))):
        b.put(D, t, 1 + i, 14, under=(D, mint(1 + i, 14)))
        b.put(D, f, 1 + i, 15, under=(D, mint(1 + i, 15)))
    for y, (t, c) in enumerate(((0x35F, 0x35D), (0x367, 0x365), (0x36F, 0x36D))):
        b.put(D, t, 9, 14 + y, under=(D, mint(9, 14 + y)))
        b.put(D, c, 10, 14 + y, under=(D, mint(10, 14 + y)))
    plant(b, 0, 16, mint)
    b.put(D, 0x23D, 4, 17), b.put(D, 0x23E, 5, 17)                   # the Dome lobby's own exit mat (warp at 4, 17)
    # ---------------------------------------------------------------- gallery
    place(b, "gallery window", 12, 10)
    place(b, "monitor bank", 15, 10)
    place(b, "vision mixer", 15, 13)
    b.put(D, 0x373, 20, 13, under=(D, blue(20, 13))), b.put(D, 0x37B, 20, 14, under=(D, blue(20, 14)))
    plant(b, 12, 16, blue)
    # ---------------------------------------------------------------- people
    for args in (("reporter_m", 7, 3, 0), ("teachy_tv_host", 10, 3, 0),     # news presenters behind the desk
                 ("reporter_f", 4, 3, 0),                                  # weather, at the green screen
                 ("singer", 15, 4, 2, True), ("gentleman", 17, 4, 2),      # interview: host and guest
                 ("cameraman", 3, 8, 1), ("cameraman", 9, 8, 1),           # camera operators
                 ("man_2", 13, 7, 2),                                      # floor manager
                 ("cable_club_receptionist", 2, 13, 0),                    # receptionist
                 ("rich_boy", 10, 15, 2),                                  # guest waiting on the sofa
                 ("mg_deliveryman", 7, 14, 1),                             # runner, heading into the studio
                 ("scientist_1", 16, 15, 1), ("woman_2", 17, 15, 1),       # director and vision mixer
                 ("devon_employee", 19, 14, 2, True),                      # producer at the side terminal
                 ("brendan/walking", 5, 16, 1)):
        b.who(*args)
    return b


if __name__ == "__main__":
    for V in (1, 2):
        b = rooms()
        c = b.count()
        print(V, c["tiles"], c["by"], "palettes", c["palettes"], "clashes", c["clashes"])
        sheet("05_inside_rooms_v%d.png" % V,
              "TV studio inside, round 2 (%s)" % ("V1: new pieces, first pass" if V == 1 else "V2: after the depth pass"),
              [("21 x 18, one map. Studio on top; lobby (left) and gallery (right) below.", b.render())], 3,
              "Battle Dome rooms as liked in round 1. New: monitor bank, vision mixer, studio lights, gallery window.")
