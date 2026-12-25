"""Marlin Co.'s Unit 2 at the Industrial Park (W7, docs/orchid/water_plant.md "Unit 2"). Mockups only: nothing here changes the game.

usage, from the repo root: .venv/bin/python -B dev_scripts/water_plant/unit2.py [warehouse]

Sheet 19: three ways into Unit 2, the south-west shed, all from blocks Tosa Port already has or the shed's own tiles:
A, the grey sliding door Tosa Port uses elsewhere (0x3AA, under its frame 0x3A2); B, a dark open doorway (0x276), as Torrent's other bases;
C, the shed's own shutter raised over two squares, with the dark warehouse showing under it."""
import json
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, os.path.join(HERE, "..", "desalination_plant")]
import falls  # noqa: E402,F401    points kit's sheets at this folder
import kit  # noqa: E402
from PIL import Image  # noqa: E402

SEC = "tosa_port"
X0, Y0, X1, Y1 = 3, 10, 15, 21                                       # the corner of the park round Unit 2
SHED = (6, 13, 11, 17)                                               # Unit 2: x 6 to 11, y 13 to 17, its shutter on rows 15 to 17
DOOR_X = 8                                                           # six squares wide, so a door can't be in the middle: left of it, by the sign


def park():
    layouts = {l["id"]: l for l in json.load(open(kit.ROOT + "/data/layouts/layouts.json"))["layouts"] if "id" in l}
    l = layouts[json.load(open(kit.ROOT + "/data/maps/IndustrialPark/map.json"))["layout"]]
    d = open(kit.ROOT + "/" + l["blockdata_filepath"], "rb").read()
    return l["width"], list(struct.unpack("<%dH" % (len(d) // 2), d))


def draw(cells, w, over=None):
    pr = kit.tsio.Pair("primary/general", "secondary/" + SEC)
    im = Image.new("RGBA", ((X1 - X0) * 16, (Y1 - Y0) * 16))
    for y in range(Y0, Y1):
        for x in range(X0, X1):
            pr.render_meta(im, cells[y * w + x] & 1023, (x - X0) * 16, (y - Y0) * 16)
    if over:
        over(im)
    return im


def who(im, name, x, y, facing="down"):
    p = kit.person(name, facing)
    im.alpha_composite(p, ((x - X0) * 16, (y - Y0) * 16 - (p.height - 16)))


def shutter_up(im):
    """C: the bottom rib rows of the shutter lifted over two squares, the warehouse dark under it"""
    pr = kit.tsio.Pair("primary/general", "secondary/" + SEC)
    dark = kit.meta(SEC, 0x276).getpixel((8, 12))[:3]
    x0 = (DOOR_X - X0) * 16
    y_top = (SHED[3] - Y0) * 16                                      # the shutter's last row
    rib = Image.new("RGBA", (16, 16))
    pr.render_meta(rib, 0x2A1, 0, 0)
    for i in range(2):
        sq = Image.new("RGBA", (16, 16), dark + (255,))
        sq.alpha_composite(rib.crop((0, 0, 16, 5)), (0, 0))         # the shutter's lip, rolled up to the top of the opening
        im.alpha_composite(sq, (x0 + 16 * i, y_top))


def main():
    w, v = park()
    looks = {}
    a = list(v)
    a[(SHED[3] - 1) * w + DOOR_X] = 0x3A2 | a[(SHED[3] - 1) * w + DOOR_X] & 0xFC00
    a[SHED[3] * w + DOOR_X] = 0x3AA | a[SHED[3] * w + DOOR_X] & 0xFC00
    looks["A  grey sliding door (0x3AA)"] = a
    b = list(v)
    b[SHED[3] * w + DOOR_X] = 0x276 | b[SHED[3] * w + DOOR_X] & 0xFC00
    looks["B  dark open doorway (0x276)"] = b
    looks["C  the shutter raised"] = list(v)
    cells = [("Today: no door", draw(v, w))]
    for k, c in looks.items():
        im = draw(c, w, shutter_up if k.startswith("C") else None)
        cells.append((k, im))
    for _, im in cells:
        who(im, "brendan/walking", DOOR_X, SHED[3] + 1, "up")
        who(im, "woman_4", 9, 19)
    kit.sheet("19_unit2_door.png", "W7: Marlin Co.'s Unit 2 at the Industrial Park, three ways in", cells, scale=3, cols=2,
              notes=("All from blocks the game has: Tosa Port's own door and doorway, and the shed's own shutter for C.",
                     "Unit 2 is six squares wide, so the door sits left of the middle, over the sign. The warehouse inside is the next sheet."))




# ------------------------------------------------------------------ sheet 21: the warehouse inside, from the cargo room's pieces
WALL, BASE, FLOOR, STRIPE, BOARD = 0x200, 0x208, 0x241, 0x29F, (0x232, 0x233, 0x23A, 0x23B)
BLUE_DRUM, ORANGE_DRUM, MAT = 0x285, 0x286, (0x3CE, 0x3CF)
SHELF = (0x24E, 0x24F, 0x256, 0x25E)                                 # the cargo room's crate stacks, in its own mix
DESK = ((0x2A3, 0x2A4, 0x2A5), (0x2AB, 0x2AC, 0x2AD))                # an office desk with its computer, 3 x 2
CRATES = (0x250, 0x251, 0x258, 0x259)                                 # a 2 x 2 pile of boxes
RW, RH = 15, 12


def room(kind):
    g = [[FLOOR] * RW for _ in range(RH)]
    g[0] = [WALL] * RW
    g[1] = [BASE] * RW
    g[0][3], g[0][4], g[1][3], g[1][4] = BOARD                       # the notice board
    g[RH - 1][7], g[RH - 1][8] = MAT                                  # the way out, under the raised shutter
    for x in (5, 6, 9, 10):
        g[RH - 1][x] = STRIPE                                         # the loading bay
    for x in range(5, 11):
        g[RH - 2][x] = STRIPE
    if kind == "A":                                                   # full: water stacked to the walls, the office at the back
        for y in range(2, 9):
            for x in (0, 1, 3, 4):
                g[y][x] = BLUE_DRUM if (x + y) % 5 else ORANGE_DRUM if y == 6 else BLUE_DRUM
        for y in range(2, 7):
            for x in (6, 7):
                g[y][x] = SHELF[(x * 3 + y) % 4]
        for j, row in enumerate(DESK):
            for i, m in enumerate(row):
                g[2 + j][11 + i] = m
        for y in range(5, 9):
            for x in (10, 11, 13, 14):
                g[y][x] = BLUE_DRUM
        g[9][0], g[9][1], g[10][0], g[10][1] = CRATES
    else:                                                             # half packed up: gaps where pallets have gone, boxes by the door
        for y in range(2, 9):
            for x in (0, 1):
                g[y][x] = BLUE_DRUM if y not in (4, 5) else STRIPE
        for y in (2, 3, 7, 8):
            for x in (3, 4):
                g[y][x] = BLUE_DRUM
        for j, row in enumerate(DESK):
            for i, m in enumerate(row):
                g[2 + j][1 + i if False else 6 + i] = m
        for y in range(2, 6):
            for x in (11, 13):
                g[y][x] = SHELF[(x + y) % 4] if y < 4 else STRIPE
        g[8][11], g[8][12], g[9][11], g[9][12] = CRATES
        g[8][2], g[8][3], g[9][2], g[9][3] = CRATES
    return g


def fork():
    im = Image.open(os.path.join(kit.PICS, "misc", "forklift.png"))
    cols = kit.tsio.load_pal(os.path.join(kit.ROOT, "graphics", "object_events", "palettes", "forklift.pal"))
    out = Image.new("RGBA", (64, 32))
    for y in range(32):
        for x in range(64):
            v = im.getpixel((x, y)) & 15
            if v:
                out.putpixel((x, y), tuple(cols[v]) + (255,))
    return out


def draw_room(g, people, forklift=None):
    pr = kit.tsio.Pair("primary/general", "secondary/changu_cargo")
    im = Image.new("RGBA", (RW * 16, RH * 16), (0, 0, 0, 255))
    for y in range(RH):
        for x in range(RW):
            pr.render_meta(im, g[y][x], x * 16, y * 16)
    if forklift:
        f = fork()
        im.alpha_composite(f, (forklift[0] * 16 - 24, forklift[1] * 16 - 16))
    for n, x, y, f in sorted(people, key=lambda p: p[2]):
        p = kit.person(n, f)
        im.alpha_composite(p, (x * 16, y * 16 - (p.height - 16)))
    return im


def warehouse():
    a = draw_room(room("A"), [("team_aqua/aqua_member_m", 2, 9, "left"), ("team_aqua/aqua_member_f", 9, 6, "up"),
                              ("brendan/walking", 7, 10, "up")])
    b = draw_room(room("B"), [("team_aqua/aqua_member_m", 4, 9, "left"), ("team_aqua/aqua_member_f", 12, 7, "up"),
                              ("brendan/walking", 7, 10, "up")], forklift=(12, 6))
    kit.sheet("21_unit2_warehouse.png", "W7: inside Unit 2, Marlin Co.'s warehouse, two ways", [
        ("A  full: water to the walls, the office at the back", a),
        ("B  half packed up: pallets gone, boxes by the door", b)], scale=3, cols=2,
        notes=("Both are 15 x 12, from the cargo room's own pieces (gTileset_ChanguCargo, as restyled): no new art.",
               "Blue drums are the water. The papers for the ship are on the desk. In through the raised shutter (sheet 19, C), at the bottom."))


if __name__ == "__main__":
    warehouse() if sys.argv[1:] == ["warehouse"] else main()
