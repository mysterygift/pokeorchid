"""Mockup, round 2: the plain rail roundel (no Poke Ball, no lettering) on the side of Lo8jd's train,
in dark grey and in the blue of the nose stripe. Round 1 (with the ball) is mockups/logo_r1.png.
Chosen: blue, above the windows; export_lo8jd.py now draws it. Uses only colours already in the train's palette.

usage: python mockup_logo.py out.png
"""
import os
import struct
import sys

from PIL import Image, ImageDraw

import export_lo8jd as T

sys.path.insert(0, os.path.join(T.HERE, "..", "rail_tileset"))
from tsio import Pair  # noqa: E402

GREY, BLUE = (87, 87, 111), (96, 160, 215)
LOGO = T.LOGO


def stamp(im, x0, y0, c):
    for y, row in enumerate(LOGO.split()):
        for x, ch in enumerate(row):
            if ch == "#":
                im.putpixel((x0 + x, y0 + y), c + (255,))


CABS = ((21, 33), (154, 33))
SHOULDER = ((56, 32), (119, 32))


def scene(st, pair, cells):
    im = Image.new("RGB", (208, 96))
    for y in range(1, 8):
        for x in range(2, 17):
            pair.render_meta(im, cells[y * 20 + x] & 0x3FF, (x - 2) * 16 - 16, (y - 1) * 16 - 8)
    im.paste(st, (8, -8), st)
    return im


def main(out):
    pair = Pair("primary/building", "secondary/urban_platform")
    cells = struct.unpack("<240H", open(os.path.join(T.ROOT, "data/layouts/TosaPort_StationPlatform/map.bin"), "rb").read())
    assert LOGO.split() == [r[::-1] for r in LOGO.split()[::-1]]
    s, lab = 4, 26
    w, h = 208 * s, 64 * s
    sheet = Image.new("RGB", (w * 2 + 12, (h + lab) * 2 + 200), (32, 32, 40))
    d = ImageDraw.Draw(sheet)
    for i, (cname, c) in enumerate((("dark grey", GREY), ("stripe blue", BLUE))):
        for j, (pname, spots) in enumerate((("behind each cab", CABS), ("above the windows", SHOULDER))):
            st = T.strip(logo=False)
            for x, y in spots:
                stamp(st, x, y, c)
            x, y = i * (w + 12), j * (h + lab)
            d.text((x + 8, y + 7), "%s, %s" % (cname.capitalize(), pname), fill=(255, 255, 255))
            sheet.paste(scene(st, pair, cells).crop((0, 8, 208, 72)).resize((w, h), 0), (x, y + lab))
        im = Image.new("RGBA", (19, 15), (248, 248, 248, 255))
        stamp(im, 1, 1, c)
        sheet.paste(im.convert("RGB").resize((19 * 12, 15 * 12), 0), (i * (w + 12) + 8, (h + lab) * 2 + 10))
    sheet.save(out)


if __name__ == "__main__":
    main(sys.argv[1])
