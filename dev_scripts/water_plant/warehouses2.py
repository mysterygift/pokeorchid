"""Marlin Co.'s warehouses, Units 3 and 1 (W7, docs/orchid/water_plant_w7.md, part 1). Mockups only.

usage, from the repo root: .venv/bin/python -B dev_scripts/water_plant/warehouses2.py

Sheet 27: Unit 3, 26 x 18, lit and dark: the generator runs two of three things (lights, goods lift, Unit 1's shutter); the code
is on the whiteboard up on the mezzanine. Unit 1, 30 x 20: one overhead crane moves containers between three bays; two of them
stand in front of the stairs to the office. Everything is borrowed: the cargo room's floor, walls, bays, crates and shelves; the
Power Plant hall's turbine (the generator), panel, lift door and stairs; Inka Gym's raised floor (the mezzanine), its crane and its
containers. In the game those pieces get copied into the warehouses' own tileset. The ladder (new) is the hold's ladder's piece,
drawn in ship_bridge.py."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, os.path.join(HERE, "..", "desalination_plant"), os.path.join(HERE, "..", "tile_depth")]
import falls  # noqa: E402,F401
import kit  # noqa: E402
import layout_view as lv  # noqa: E402
from warehouses import grid, draw, who, bays, keypad, GOLD, WALL, BASE, FLOOR, STRIPE, MAT, SHELF, BOARD  # noqa: E402
from ship_bridge import ladder  # noqa: E402
from ship_v2 import container_stack  # noqa: E402
from ship_out import Art, SAND, RUST  # noqa: E402
from depth import Stage  # noqa: E402
from PIL import Image, ImageDraw  # noqa: E402

_cache = {}


def room(lid):
    if lid not in _cache:
        _cache[lid] = lv.render(lid).convert("RGBA")
    return _cache[lid]


def crop(lid, x0, y0, x1, y1):
    """squares x0..x1, y0..y1 (inclusive) of a borrowed room"""
    return room(lid).crop((x0 * 16, y0 * 16, (x1 + 1) * 16, (y1 + 1) * 16))


HALL = "LAYOUT_POWER_PLANT_HALL_1F"
INKA = "LAYOUT_INKA_CITY_GYM_HALL4"
GENERATOR = (HALL, 16, 11, 19, 14)
PANEL = (HALL, 30, 2, 31, 4)
LIFT = (HALL, 23, 1, 25, 2)
STAIRS = (HALL, 19, 1, 20, 2)
CRANE = (INKA, 9, 8, 11, 15)                 # the crane's head, its container hanging, and its arm
RAISED = {"tl": 0x270, "t": 0x268, "tr": 0x26A, "l": 0x26F, "m": 0x267, "r": 0x269, "bl": 0x273, "b": 0x26B, "br": 0x26D}
FACE = (0x2A3, 0x29F, 0x2A2)


def put(im, piece, x, y):
    im.alpha_composite(crop(*piece), (x * 16, y * 16))


def mezzanine(im, x0, y0, x1, y1):
    """Inka Gym's raised floor, with its front face, drawn over the room"""
    pr = kit.tsio.Pair("primary/building", "secondary/inka_gym")
    for y in range(y0, y1 + 2):
        for x in range(x0, x1 + 1):
            if y == y1 + 1:
                m = FACE[0] if x == x0 else FACE[2] if x == x1 else FACE[1]
            else:
                v = "t" if y == y0 else "b" if y == y1 else ""
                h = "l" if x == x0 else "r" if x == x1 else ""
                m = RAISED[(v + h) or "m"] if (v + h) in RAISED else RAISED[v or h or "m"]
            pr.render_meta(im, m, x * 16, y * 16)


def dark(im, cx, cy, r=40):
    """the lights off: black but for a circle round the player, as in a cave before Flash"""
    out = im.copy()
    px = out.load()
    for y in range(out.height):
        for x in range(out.width):
            d2 = (x - cx) ** 2 + (y - cy) ** 2
            if d2 > r * r:
                px[x, y] = (0, 0, 0, 255)
            elif d2 > (r - 8) ** 2:
                c = px[x, y]
                px[x, y] = (c[0] // 3, c[1] // 3, c[2] // 3, 255)
    return out


def unit_3():
    """26 x 18. In from Unit 4 at the foot. The generator and its panel by the west wall; the goods lift beside the mezzanine; the
    whiteboard on the mezzanine's wall; the shutter to Unit 1 in the west wall, behind a keypad. A ladder comes down off the mezzanine's
    east end, so the player can always get down without the lift"""
    W, H = 26, 18
    g = grid(W, H)
    g[H - 1][12], g[H - 1][13] = MAT
    for x in range(1, 4):
        g[2][x] = STRIPE                                                 # the shutter's sill, in the west
    for (x, y) in ((4, 12), (5, 12), (4, 13), (6, 14), (19, 13), (20, 13), (20, 14), (8, 9)):
        g[y][x] = 0x250 + (x + y) % 2                                    # crates
    for y in range(12, 16):
        for x in (22, 23, 24):
            g[y][x] = SHELF[(x + y) % 4]
    g[0][18], g[0][19], g[1][18], g[1][19] = BOARD                       # the whiteboard
    for y in (3, 4):
        for x in (10, 11):
            g[y][x] = STRIPE                                             # the goods lift's platform
    im = draw(g)
    mezzanine(im, 12, 2, 24, 6)
    put(im, LIFT, 9, 0)
    put(im, GENERATOR, 3, 6)
    put(im, PANEL, 8, 6)
    put(im, STAIRS, 1, 0)                                                # the shutter's frame stand-in: the way to Unit 1
    im.alpha_composite(keypad(), (3 * 16 + 2, 16 + 1))
    im.alpha_composite(ladder(3, True), (24 * 16 - 4, 7 * 16 - 8))
    for n, x, y, f in (("team_aqua/aqua_member_m", 15, 10, "left"), ("team_aqua/aqua_member_f", 20, 4, "down"),
                       ("brendan/walking", 12, 15, "up")):
        who(im, n, x, y, f)
    return im


def unit_1():
    """30 x 20. In from Unit 3 by the shutter in the east wall. The loading dock along the south, the front door at the foot (opens from
    inside), the overhead crane on a rail down the middle, three bays marked yellow, two containers in front of the office stairs"""
    W, H = 30, 20
    g = grid(W, H)
    g[H - 1][4], g[H - 1][5] = MAT                                       # the front door, out to the park
    for x in range(26, 29):
        g[2][x] = STRIPE                                                 # the shutter from Unit 3
    for x in range(8, 28):
        g[16][x] = STRIPE                                                # the dock's edge
    for y in range(17, 20):
        for x in range(8, 28):
            g[y][x] = 0x241 if (x + y) % 5 else 0x250
    for x0 in (4, 12, 20):                                               # three bays in a row, under the crane's rail
        bays(g, x0, 3, x0 + 3, 7)
    for y in range(3, 7):
        for x in (1, 2):
            g[y][x] = SHELF[(x + y) % 4]
    im = draw(g)
    put(im, STAIRS, 13, 0)                                               # up to the office
    d = ImageDraw.Draw(im)
    for x in range(3 * 16, 26 * 16):                                     # the crane's rail, high across the roof
        for y, c in ((44, SAND[0]), (45, SAND[1]), (46, RUST[3])):
            d.point((x, y), fill=c)
        if x % 16 == 0:
            d.line((x, 44, x + 6, 46), fill=SAND[1])
    a = Art(im.width, im.height)
    st = Stage(a, 0)
    container_stack(st, 13, 4, 2, 2, 2, "rust")                          # in front of the stairs
    container_stack(st, 5, 4, 2, 2, 1, "blue")                           # in the west bay
    im.alpha_composite(a.image())
    put(im, CRANE, 21, 0)                                                # the crane, over the east bay, with a box hanging
    im.alpha_composite(keypad(), (27 * 16 + 2, 16 + 1))
    for n, x, y, f in (("team_aqua/aqua_member_m", 10, 11, "right"), ("team_aqua/aqua_member_f", 24, 14, "up"),
                       ("brendan/walking", 27, 3, "down")):
        who(im, n, x, y, f)
    return im


def main():
    u3 = unit_3()
    kit.sheet("27_units_3_and_1.png", "W7: Marlin Co.'s Units 3 and 1", [
        ("Unit 3, 26 x 18, the lights on: generator, panel, goods lift, mezzanine and whiteboard, shutter to Unit 1", u3),
        ("Unit 3 with the lights off: you see a circle round you, as in a cave before Flash", dark(u3, 12 * 16 + 8, 15 * 16, 44)),
        ("Unit 1, 30 x 20: the crane, three bays, containers in front of the office stairs, the front door at the foot", unit_1())],
        scale=2, cols=2,
        notes=("Unit 3: the generator runs two of the three: lights, the goods lift, the shutter to Unit 1. The code is on the whiteboard, up on the",
               "mezzanine, and can only be read with the lights on. A ladder comes down the mezzanine's east end, so the lift is only ever needed to go up.",
               "Unit 1: Inka Gym's crane, one of it, between three bays. Borrowed pieces throughout; in the game they're copied into the warehouses' set."))


if __name__ == "__main__":
    main()
