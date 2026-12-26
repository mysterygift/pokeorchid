"""Marlin Co.'s four warehouses at the Industrial Park, joined inside (W7, docs/orchid/water_plant_w7.md, part 1). Mockups only.

usage, from the repo root: .venv/bin/python -B dev_scripts/water_plant/warehouses.py

Sheet 25: the park with the four units and the way round them (2, 4, 3, 1); Unit 2 at 30 x 20 with its pallets, from the cargo room's
pieces; Unit 4's belts; and the two new pieces, a pallet of water drums (pushed like a Strength boulder) and a keypad, V1 beside V2."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, os.path.join(HERE, "..", "desalination_plant"), os.path.join(HERE, "..", "tile_depth")]
import falls  # noqa: E402,F401    points kit's sheets at this folder
import kit  # noqa: E402
import depth  # noqa: E402
from depth import Stage, chamfer  # noqa: E402
from ship_out import Art, WHITE, PALE, PALE2, NAVY, RUST, GREY, RED, BLUE, SAND  # noqa: E402
import unit2  # noqa: E402
from PIL import Image, ImageDraw  # noqa: E402

GOLD = (248, 216, 120)
WALL, BASE, FLOOR, STRIPE = 0x200, 0x208, 0x241, 0x29F
DRUM, MAT, DOOR = 0x285, (0x3CE, 0x3CF), 0x260
BAY = (0x244, 0x245, 0x246, 0x247)                                    # yellow corner marks, as the cargo room's bays
BELT = (0x3E4, 0x3E5, 0x3E6)                                           # a belt's left end, middle and right end
ARROW = {"up": 0x239, "down": 0x240, "left": 0x242, "right": 0x243}
SHELF = (0x24E, 0x24F, 0x256, 0x25E)
DESK = ((0x2A3, 0x2A4, 0x2A5), (0x2AB, 0x2AC, 0x2AD))
BOARD = (0x232, 0x233, 0x23A, 0x23B)


# ------------------------------------------------------------------ the new pieces
def pallet(v2=True):
    """a water drum strapped on a wooden pallet, one square: pushed like a Strength boulder"""
    a = Art(16, 24)
    st = Stage(a, 20)
    if not v2:                                                         # V1: the cargo room's drum on a strip of pallet
        drum = kit.meta("changu_cargo", DRUM)
        im = Image.new("RGBA", (16, 24))
        im.alpha_composite(drum, (0, 4))
        d = ImageDraw.Draw(im)
        d.rectangle((0, 20, 15, 21), fill=SAND[1])
        return im
    for x in range(16):                                                # the pallet, drawn under the drum: slats on top, blocks in front
        for y in (17, 18):
            a.put(x, y, SAND[0] if x % 5 != 4 else SAND[1])
        for y in (19, 20, 21):
            a.put(x, y, RUST[3] if x % 7 in (0, 1, 7, 8, 14, 15) else RUST[2] if y > 19 else SAND[1])
        a.put(x, 22, RUST[4])
    drum =kit.meta("changu_cargo", DRUM)                              # the cargo room's own drum, stood on it
    for y in range(16):
        for x in range(16):
            r, g, b_, al = drum.getpixel((x, y))
            if al and (r, g, b_) != drum.getpixel((0, 15))[:3]:
                if y + 2 < 19:
                    a.put(x, y + 2, (r, g, b_))
    for x in range(1, 15):                                             # a red strap round its middle
        if a.px[10][x]:
            a.put(x, 10, RED if x < 11 else (156, 65, 82))
    im = a.image()
    out = Image.new("RGBA", (18, 24))
    for y in range(24):                                                # its shadow on the floor, right and below
        for x in range(16):
            if im.getpixel((x, y))[3] and y >= 18:
                out.putpixel((x + 2, min(23, y + 1)), (0, 0, 0, 80))
    out.alpha_composite(im)
    return out


def keypad(v2=True):
    """a keypad beside a locked door, on the wall: twelve keys, a lamp, a card slot"""
    a = Art(12, 16)
    for y in range(16):
        for x in range(12):
            a.put(x, y, GREY[1])
    for y in range(2, 14):
        for x in range(2, 10):
            a.put(x, y, NAVY[2])
    for j in range(4):
        for i in range(3):
            a.put(3 + i * 2, 6 + j * 2, PALE if v2 else GREY[0])
    a.put(4, 3, RED)
    a.put(5, 3, RED)
    if v2:                                                             # lit frame top and left, dark right and bottom, a shadow on the wall
        for x in range(12):
            a.put(x, 0, PALE)
            a.put(x, 15, GREY[3])
        for y in range(16):
            a.put(0, y, PALE)
            a.put(11, y, GREY[3])
        for j in range(4):
            for i in range(3):
                a.put(4 + i * 2, 7 + j * 2, NAVY[3])
        a.put(7, 3, GREY[3])
        a.put(8, 3, GREY[3])
    im = a.image()
    out = Image.new("RGBA", (14, 17))
    if v2:
        ImageDraw.Draw(out).rectangle((2, 1, 13, 16), fill=(0, 0, 0, 70))
    out.alpha_composite(im)
    return out


# ------------------------------------------------------------------ the rooms
def grid(w, h):
    g = [[FLOOR] * w for _ in range(h)]
    g[0] = [WALL] * w
    g[1] = [BASE] * w
    return g


def draw(g, sec="changu_cargo"):
    pr = kit.tsio.Pair("primary/general", "secondary/" + sec)
    im = Image.new("RGBA", (len(g[0]) * 16, len(g) * 16), (0, 0, 0, 255))
    for y, row in enumerate(g):
        for x, m in enumerate(row):
            pr.render_meta(im, m, x * 16, y * 16)
    return im


def who(im, name, x, y, f="down"):
    p = kit.person(name, f)
    im.alpha_composite(p, (x * 16, y * 16 - (p.height - 16)))


def bays(g, x0, y0, x1, y1):
    g[y0][x0], g[y0][x1], g[y1][x0], g[y1][x1] = BAY


PALLETS2 = [(9, 6), (11, 6), (12, 8), (10, 9), (14, 7), (15, 10), (13, 11), (17, 8), (18, 6), (16, 12), (19, 11), (11, 12), (20, 9)]


def unit_2():
    """Unit 2, 30 x 20. In under the shutter at the bottom. The dispatch desk is in the far right corner, walled off by drums; the pallets
    stand in the bay between, and pushing them in the right order opens a way. The steel door to Unit 4 is on the right of the back wall"""
    W, H = 30, 20
    g = grid(W, H)
    g[0][4], g[0][5], g[1][4], g[1][5] = BOARD
    g[1][26] = DOOR                                                    # to Unit 4, behind its keypad
    g[H - 1][14], g[H - 1][15] = MAT
    for x in range(12, 18):
        g[H - 2][x] = STRIPE
    for y in range(2, 17):                                             # drums stacked to the roof along the left and right walls
        for x in (0, 1, 2):
            g[y][x] = DRUM
    for y in range(2, 9):
        for x in (22, 23):
            g[y][x] = DRUM
    for x in range(22, 30):
        g[9][x] = DRUM if x not in (24,) else FLOOR                    # one gap, the way to the desk, behind the pallets
    for j, row in enumerate(DESK):
        for i, m in enumerate(row):
            g[3 + j][26 + i] = m
    for y in range(11, 17):
        for x in (26, 27, 28, 29):
            g[y][x] = DRUM if (x + y) % 3 else SHELF[(x + y) % 4]
    for y in range(3, 15):
        for x in (5, 6):
            g[y][x] = SHELF[(x * 3 + y) % 4] if y % 5 else FLOOR
    bays(g, 8, 5, 21, 13)
    im = draw(g)
    for x, y in PALLETS2:
        im.alpha_composite(pallet(), (x * 16, y * 16 - 8))
    im.alpha_composite(keypad(), (25 * 16 + 2, 16 + 1))
    for n, x, y, f in (("team_aqua/aqua_member_m", 9, 15, "up"), ("team_aqua/aqua_member_f", 25, 5, "left"),
                       ("brendan/walking", 14, 17, "up")):
        who(im, n, x, y, f)
    return im


def unit_4():
    """Unit 4, 28 x 18: belts round the floor, a booth whose lever turns every belt round, the crate with the code on an island"""
    W, H = 28, 18
    g = grid(W, H)
    g[1][2] = DOOR                                                     # from Unit 2
    g[1][24] = DOOR                                                    # stairs to Unit 3, behind a keypad

    def belt(y, x0, x1, d):
        for x in range(x0, x1 + 1):
            g[y][x] = BELT[0] if x == x0 else BELT[2] if x == x1 else BELT[1]
        for x in range(x0 + 2, x1, 4):
            g[y][x] = ARROW[d]
    belt(4, 3, 20, "right")
    belt(8, 6, 25, "left")
    belt(12, 2, 22, "right")
    for y in range(4, 13):
        g[y][2] = ARROW["down"] if y % 2 else FLOOR
        g[y][25] = ARROW["up"] if y % 2 else FLOOR
    for y in (5, 6, 7):                                                # the island the code's crate stands on
        for x in (12, 13, 14):
            g[y][x] = STRIPE
    for j, row in enumerate(DESK):                                     # the booth
        for i, m in enumerate(row):
            g[14 + j][4 + i] = m
    for y in range(14, 17):
        for x in range(18, 27):
            g[y][x] = SHELF[(x + y) % 4]
    im = draw(g)
    crate = kit.meta("changu_cargo", 0x250)
    im.alpha_composite(crate, (13 * 16, 6 * 16))
    im.alpha_composite(keypad(), (23 * 16 + 2, 16 + 1))
    for n, x, y, f in (("worker_m" if os.path.exists(os.path.join(kit.PICS, "people", "worker_m.png")) else "team_aqua/aqua_member_m", 7, 15, "left"),
                       ("brendan/walking", 2, 3, "down")):
        who(im, n, x, y, f)
    return im


def park_plan():
    """the Industrial Park as it stands, with the four units numbered in the order you go through them, and the joins drawn in"""
    w, cells = unit2.park()
    im = unit2.draw(cells, w)
    full = Image.new("RGBA", (34 * 16, 28 * 16))
    pr = kit.tsio.Pair("primary/general", "secondary/tosa_port")
    for y in range(28):
        for x in range(34):
            pr.render_meta(full, cells[y * w + x] & 1023, x * 16, y * 16)
    d = ImageDraw.Draw(full)
    units = {"Unit 1": (4, 5, 9, 9), "Unit 3": (21, 5, 26, 9), "Unit 2": (6, 13, 11, 17), "Unit 4": (23, 13, 28, 17)}
    order = {"Unit 2": "1st", "Unit 4": "2nd", "Unit 3": "3rd", "Unit 1": "4th"}
    for k, (x0, y0, x1, y1) in units.items():
        d.rectangle((x0 * 16, y0 * 16, x1 * 16 + 15, y1 * 16 + 15), outline=GOLD, width=2)
        d.text((x0 * 16 + 4, y0 * 16 + 4), "%s  %s" % (order[k], k), fill=WHITE, font=kit.font(13), stroke_width=2, stroke_fill=(0, 0, 0))
    route = [(9, 18.6), (17, 18.6), (25, 18.6), (25.5, 12), (24, 10.4), (17, 10.4), (7, 10.4), (7, 11.2)]
    pts = [(x * 16, y * 16) for x, y in route]
    d.line(pts, fill=RED, width=3)
    d.text((8 * 16, 19.4 * 16), "in under the shutter", fill=WHITE, font=kit.font(12), stroke_width=2, stroke_fill=(0, 0, 0))
    d.text((4 * 16, 11.3 * 16), "out by Unit 1's front door", fill=WHITE, font=kit.font(12), stroke_width=2, stroke_fill=(0, 0, 0))
    for (x, y), lab in (((17, 18.6), "code 1"), ((25.6, 15.5), "code 2"), ((16, 10.4), "code 3")):
        d.text((x * 16 - 10, y * 16 - 16), lab, fill=GOLD, font=kit.font(12), stroke_width=2, stroke_fill=(0, 0, 0))
    return full


def main():
    def pair(a, b, gap=8):
        im = Image.new("RGBA", (a.width + b.width + gap, max(a.height, b.height)))
        im.alpha_composite(a, (0, im.height - a.height))
        im.alpha_composite(b, (a.width + gap, im.height - b.height))
        return im
    pieces = pair(pair(pallet(False), pallet()), pair(keypad(False), keypad()), 20)
    kit.sheet("25_warehouses.png", "W7: Marlin Co.'s four warehouses, joined inside", [
        ("The park: in by Unit 2's shutter, through 4 and 3, out of Unit 1 (the red line is the way inside)", park_plan()),
        ("New pieces: a pallet of drums V1 | V2, a keypad V1 | V2", pieces),
        ("Unit 2, 30 x 20: push the pallets to reach the dispatch desk, where code 1 is", unit_2()),
        ("Unit 4, 28 x 18: the belts carry you; the booth turns them round; code 2 is on the crate", unit_4())], scale=2, cols=2,
        notes=("Marlin Co. rents all four units under four names and has knocked them through. Each unit's lock takes the code found in the one before.",
               "Units 2 and 4 are drawn here from the cargo room's own pieces. Units 3 (the generator and the dark) and 1 (the crane, the office) come once",
               "the plan is agreed. Pushed pallets go back where they were when you leave the room, so nobody is ever boxed in."))


if __name__ == "__main__":
    main()
