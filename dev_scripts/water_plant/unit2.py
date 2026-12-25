"""Marlin Co.'s Unit 2 at the Industrial Park (W7, docs/orchid/water_plant.md "Unit 2"). Mockups only: nothing here changes the game.

usage, from the repo root: .venv/bin/python -B dev_scripts/water_plant/unit2.py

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


if __name__ == "__main__":
    main()
