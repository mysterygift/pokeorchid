"""02: the studio's one room, 16 x 12, in two looks made of vanilla interiors.

A: a stage show set from the Contest Hall and its lobby (curtains, stage, footlights, green desk, armchairs).
B: a newsroom from the Battle Dome (lamp strip, make-up mirror, curved desks, laptops, rope barrier).
Shared: the Pokemon Center's wall map as the weather map, the Building primary's TV switched on as monitors.
The studio camera on its pedestal is the only new drawing (camera.py).
"""
from kit import *
from camera import camera_tiles, camera_tiles2

V = 2          # 1: first pass (camera drawn flat, rooms as first laid out); 2: after the perspective pass

W, H = 16, 12
C = Source("building", "contest", "Contest")
D = Source("building", "battle_dome", "Battle Dome")
PC = Source("building", "pokemon_center", "Pokemon Center")


def fill(b, src, m, x0, y0, x1, y1, **kw):
    for y in range(y0, y1):
        for x in range(x0, x1):
            b.put(src, m, x, y, **kw)


def row(b, src, ids, x, y, **kw):
    for i, m in enumerate(ids):
        if m is not None:
            b.put(src, m, x + i, y, **kw)


def wall_map(b, x, y):
    """The Pokemon Center's wall map (top layer only), its top half in the lower half of row y."""
    for i, (top, bot) in enumerate(((0x20D, 0x215), (0x20E, 0x216))):
        for q in (2, 3):
            b.over(x + i, y, q, PC.quad(top, 1, q))
        for q in (0, 1):
            b.over(x + i, y + 1, q, PC.quad(bot, 1, q))


def tv(b, x, y, on=True):
    """The Building primary's TV hung on the wall: its own tiles in the top layer (index 0 is clear)."""
    m = 0x003 if on else 0x002
    for q in range(4):
        b.over(x, y, q, C.quad(m, 0, q))


def cam(b, x, y, pal, roles, flip=False):
    """Studio camera. V2: 16 x 32 over rows y and y + 1, in Building primary palette 2 (both rooms share the tiles).
    V1: 16 x 24, the lower half of row y and all of row y + 1, in the room's own palette."""
    if V == 1:
        tiles, rows = camera_tiles(roles), 3
        place = lambda cx, cy: (y, 2 + cx) if cy == 0 else (y + 1, (cy - 1) * 2 + cx)
    else:
        tiles, pal = camera_tiles2(), C.p.pal(2)
        place = lambda cx, cy: (y + cy // 2, (cy % 2) * 2 + cx)
    for (cx, cy), t in tiles.items():
        if flip:
            cx = 1 - cx
            t = flips(t)[1]
        yy, q = place(cx, cy)
        if any(t):
            b.over(x, yy, q, Layer(t, pal, "camera (new)", "new"))


RC = Source("building", "cable_club", "Record Corner")


def room_a():
    """Stage show: curtains, the Contest emblem as the show's sign, a stage with footlights, the lobby's U desk."""
    b = Board(W, H)
    fill(b, C, 0x260, 0, 2, W, H)
    row(b, C, [0x2CA] * W, 0, 0)
    row(b, C, [0x262] * W, 0, 1)
    row(b, C, [0x25B, 0x25C, 0x25D], 12, 0)                  # backstage door
    row(b, C, [0x263, 0x264, 0x265], 12, 1)
    row(b, C, [0x23A, 0x23B], 7, 0)                          # the Contest emblem as the show's sign
    row(b, C, [0x242, 0x243], 7, 1)
    row(b, C, [0x24D], 2, 0)                                 # the lobby's terminal: the sound desk
    b.put(C, 0x004, 2, 1, layers=(0,))
    row(b, C, [0x220] + [0x221] * (W - 2) + [0x222], 0, 2)
    b.put(C, 0x255, 2, 2)
    for y in range(3, H):
        b.put(C, 0x228, 0, y)
        b.put(C, 0x22A, W - 1, y)
    # the stage, 12 x 5, footlights and steps
    row(b, C, [0x20C] + [0x20D] * 10 + [0x20E], 2, 3)
    for y in (4, 5):
        row(b, C, [0x224] + [0x225] * 10 + [0x226], 2, y)
    row(b, C, [0x214] + [0x215] * 3 + [0x273, 0x274, 0x274, 0x275] + [0x215] * 3 + [0x216], 2, 6)
    row(b, C, [0x21C, 0x21D, 0x219, 0x21D, 0x273, 0x274, 0x274, 0x275, 0x21D, 0x219, 0x21D, 0x21E], 2, 7)
    row(b, C, [0x2C6] + [0x25F] * 10 + [0x267], 2, 8)
    # talk-show set on the stage: the hall's armchairs, host facing the guest, a plant table between
    under = (C, 0x225)
    for x, f in ((5, False), (10, True)):
        b.put(C, 0x248, x, 4, under=under, flip=f)
        b.put(C, 0x250, x, 5, under=under, flip=f)
    for x in (7, 8):
        b.put(C, 0x24A, x, 4, under=under)
        b.put(C, 0x252, x, 5, under=under)
    # audience armchairs along the side walls, facing in
    for y in (5, 8):
        b.put(C, 0x238, 0, y)
        b.put(C, 0x240, 0, y + 1)
        b.put(C, 0x239, W - 1, y)
        b.put(C, 0x241, W - 1, y + 1)
    for x in (1, 14):
        b.put(C, 0x24A, x, 3)
        b.put(C, 0x252, x, 4)
    row(b, C, [0x204, 0x205], 7, 11)
    roles = dict(K=1, M=13, L=14, W=15, R=12, G=1, D=13)
    cam(b, 4, 9 if V == 1 else 9, C.p.pal(9), roles)
    cam(b, 11, 9, C.p.pal(9), roles, flip=True)
    b.who("gentleman", 5, 5, 2, flip=True)
    b.who("singer", 10, 5, 2)
    b.who("cameraman", 5, 10, 1)
    b.who("pokefan_f", 1, 6, 3, flip=True)
    b.who("old_man", 14, 9, 2)
    b.who("man_2", 2, 3, 1)
    return b


def base(b, ids, x, y):
    """Record Corner wall foot (top quadrants) over the Battle Dome's red skirting (bottom quadrants)."""
    for i, m in enumerate(ids):
        b.put(RC, m, x + i, y, quads=(0, 1))
        b.put(D, 0x214, x + i, y, quads=(2, 3))


def room_b():
    """Newsroom and weather: lamp strip, the Record Corner's green screen and monitor bank set into the wall."""
    b = Board(W, H)
    floor = lambda x, y: 0x346 if (x + y) % 2 else 0x345
    for y in range(3, H):
        for x in range(W):
            b.put(D, floor(x, y), x, y)
    U = lambda x, y: (D, floor(x, y))
    row(b, D, [0x350] * W, 0, 0)
    row(b, D, [0x20C] * W, 0, 1)
    row(b, D, [0x214] * W, 0, 2)
    row(b, D, [0x34C, 0x34D] * (W // 2), 0, 3)
    row(b, D, [0x233, 0x201, 0x234], 12, 1)                  # door to the gallery
    row(b, D, [0x23B, 0x209, 0x23C], 12, 2)
    row(b, RC, [0x294, 0x295, 0x295, 0x296], 6, 0)           # green screen
    row(b, RC, [0x29C, 0x29D, 0x29D, 0x29E], 6, 1)
    base(b, [0x2A4, 0x2A5, 0x2A5, 0x2A6], 6, 2)
    row(b, RC, [0x297, 0x297, 0x297], 1, 0)                  # monitor bank
    row(b, RC, [0x29F, 0x29F, 0x29F], 1, 1)
    base(b, [0x2A7, 0x2A7, 0x2A7], 1, 2)
    wall_map(b, 10, 1)
    # control desk under the monitors: the lobby's left-hand L
    for (x, y, m) in ((1, 3, 0x390), (2, 3, 0x391), (1, 4, 0x398), (2, 4, 0x399), (1, 5, 0x3A0), (2, 5, 0x3A1),
                      (3, 5, 0x392), (1, 6, 0x3A8), (2, 6, 0x3A9), (3, 6, 0x39A)):
        b.put(D, m, x, y, under=U(x, y))
    # presenters' desk: the laptop counter and the board counter side by side
    for i, (t, f) in enumerate(zip((0x374, 0x375, 0x376, 0x360, 0x361, 0x362), (0x37C, 0x37D, 0x37E, 0x368, 0x369, 0x36A))):
        b.put(D, t, 5 + i, 5, under=U(5 + i, 5))
        b.put(D, f, 5 + i, 6, under=U(5 + i, 6))
    # guests' corner from the pre-battle room
    for y, (t, c) in enumerate(((0x35F, 0x35D), (0x367, 0x365), (0x36F, 0x36D))):
        b.put(D, t, 13, 5 + y)
        b.put(D, c, 14, 5 + y)
    b.put(D, 0x364, 12, 6)
    # rope barrier for the audience
    for i, m in enumerate((0x2DD, 0x2DE, 0x2DB, 0x2DC)):
        b.put(D, m, 1 + i, 9, under=U(1 + i, 9))
    for x, (t, bt) in ((0, (0x2E8, 0x2F0)), (1, (0x2F8, 0x300)), (14, (0x2E8, 0x2F0)), (15, (0x2F8, 0x300))):
        b.put(D, t, x, 10)
        b.put(D, bt, x, 11)
    row(b, D, [0x3A4, 0x3A5, 0x3A6], 6, 11)                  # the pre-battle room's mat, centred on the room
    roles = dict(K=1, M=2, L=3, W=4, R=12, G=6, D=2)
    cam(b, 5, 8, D.p.pal(7), roles)
    cam(b, 10, 8, D.p.pal(7), roles, flip=True)
    b.who("reporter_m", 6, 4, 0)
    b.who("reporter_f", 9, 4, 0)
    b.who("cameraman", 6, 10, 1)
    b.who("scientist_1", 2, 4, 0)
    b.who("rich_boy", 12, 6, 3, flip=True)
    b.who("lass", 2, 10, 1)
    b.who("fat_man", 3, 10, 1)
    return b


if __name__ == "__main__":
    import camera as _c
    for V in (1, 2):
        cells = []
        for name, f in (("A  Stage show (Contest Hall)", room_a), ("B  Newsroom and weather (Battle Dome)", room_b)):
            b = f()
            c = b.count()
            print(V, name, c["tiles"], c["by"], "palettes", c["palettes"], "clashes", c["clashes"])
            cells.append((name, b.render()))
        sheet("02_inside_v%d.png" % V, "TV studio: inside (%s)" % ("first pass" if V == 1 else "after the perspective pass"),
              cells, 3, "16 x 12. Vanilla pieces; the pedestal camera is the only new drawing.", cols=2)
