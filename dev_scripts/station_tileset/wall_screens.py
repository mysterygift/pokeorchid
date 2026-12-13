"""Departure boards for the stations: art, and a mockup sheet in the Tosa Port concourse and platform.

A board is 2 metatiles wide x 1 tall, drawn in the top layer over the plain wall / canopy tiles
(COVERED, so people and the train draw over it). No lettering: amber LED dashes, as in the
overworld everything that small is a pattern. Idea from Lo8jd's station map.

    concourse  palette 11 (navy panel, steel frame), upper wall row
    platform   palette 8 (dark panel, grey frame), hung in the canopy row, clear of the train's roof

usage: .venv/bin/python dev_scripts/station_tileset/wall_screens.py out.png
"""
import os
import struct
import sys

from PIL import Image, ImageDraw

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "..", "rail_tileset"))
from tsio import ROOT, Pair  # noqa: E402

W, H = 32, 16
# colour roles: edge, frame lit / mid / dark, panel, header, led, dim led
CONCOURSE = dict(pal=11, out=(40, 40, 56), hi=(208, 216, 224), mid=(160, 168, 184), lo=(96, 104, 120),
                 panel=(16, 24, 48), head=(40, 56, 112), led=(248, 200, 72), dim=(160, 168, 184), white=(248, 248, 248))
PLATFORM = dict(pal=8, out=(40, 40, 56), hi=(232, 232, 216), mid=(200, 200, 184), lo=(160, 160, 152),
                panel=(40, 40, 56), head=(104, 72, 136), led=(248, 216, 80), dim=(216, 168, 48), white=(248, 248, 232))


class Board:
    def __init__(self, c):
        self.c, self.px = c, [[None] * W for _ in range(H)]

    def rect(self, x0, y0, x1, y1, role):
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                self.px[y][x] = self.c[role]

    def row(self, y, runs, role="led"):
        """One line of the display, 2 px tall: solid runs with the odd gap below, so it reads as type."""
        for a, b in runs:
            for x in range(a, b + 1):
                self.px[y][x] = self.c[role]
                if (x - a) % 3 != 1:
                    self.px[y + 1][x] = self.c[role]

    def frame(self, hung):
        self.rect(2, 2, 29, 14, "out")
        self.rect(3, 2, 28, 2, "mid")                      # light top edge
        self.rect(3, 3, 28, 13, "mid")
        self.rect(3, 3, 28, 3, "hi")
        self.rect(3, 13, 28, 13, "lo")
        for x, y in ((2, 2), (29, 2), (2, 14), (29, 14)):
            self.px[y][x] = None
        if hung:
            for x in (7, 23):
                self.rect(x, 0, x + 1, 1, "lo")            # hangers from the canopy


def board_a(c, hung=False):
    """Three lines of amber LEDs: time, place, platform."""
    b = Board(c)
    b.frame(hung)
    b.rect(4, 4, 27, 12, "panel")
    b.row(5, [(6, 9), (12, 19), (24, 25)])
    b.row(8, [(6, 9), (12, 17), (24, 25)])
    b.row(11, [(6, 9), (12, 20), (24, 25)])
    for x in range(6, 26):                                 # last line touches the frame: one row only
        b.px[12][x] = c["panel"]
    return b


def board_b(c, hung=False):
    """Coloured header with a train-line dot, two LED lines below."""
    b = Board(c)
    b.frame(hung)
    b.rect(4, 4, 27, 12, "panel")
    b.rect(4, 4, 27, 6, "head")
    b.rect(5, 5, 13, 5, "white")
    b.rect(24, 5, 26, 5, "led")
    b.row(8, [(6, 9), (12, 19), (24, 25)])
    b.row(11, [(6, 9), (12, 17), (24, 25)], "dim")
    for x in range(6, 26):
        b.px[12][x] = c["panel"]
    return b


def scene(name, layout, w, box, places, art, c, hung):
    pair = Pair("primary/building", "secondary/" + name)
    cells = open(os.path.join(ROOT, "data/layouts", layout, "map.bin"), "rb").read()
    cells = struct.unpack("<%dH" % (len(cells) // 2), cells)
    x0, y0, x1, y1 = box
    im = Image.new("RGB", ((x1 - x0) * 16, (y1 - y0) * 16))
    for y in range(y0, y1):
        for x in range(x0, x1):
            pair.render_meta(im, cells[y * w + x] & 0x3FF, (x - x0) * 16, (y - y0) * 16)
    b = art(c, hung)
    pal = pair.pal(c["pal"])
    for mx, my in places:
        for y in range(H):
            for x in range(W):
                if b.px[y][x]:
                    assert b.px[y][x] in pal[1:], (name, b.px[y][x])
                    im.putpixel(((mx - x0) * 16 + x, (my - y0) * 16 + y), b.px[y][x])
    tiles = {tuple(tuple(r[qx:qx + 8]) for r in b.px[qy:qy + 8]) for qy in (0, 8) for qx in range(0, W, 8)}
    print(name, art.__name__, "%d tiles, palette %d, %d slots used" % (len(tiles), c["pal"], len(pair.s.tiles)))
    return im


def main(out):
    s, pad = 4, 30
    rows = []
    for art, label in ((board_a, "A: three lines of amber LEDs"), (board_b, "B: coloured header, two lines")):
        rows.append((label, [
            scene("urban_interior", "TosaPort_Station", 14, (0, 0, 14, 5), [(3, 0), (11, 0)], art, CONCOURSE, False),
            scene("urban_platform", "TosaPort_StationPlatform", 20, (0, 0, 14, 6), [(3, 1), (9, 1)], art, PLATFORM, True)]))
    w = sum(i.width for i in rows[0][1]) * s + 12
    h = 6 * 16 * s + pad
    sheet = Image.new("RGB", (w, h * len(rows)), (32, 32, 40))
    d = ImageDraw.Draw(sheet)
    for i, (label, ims) in enumerate(rows):
        x = 0
        for im, where in zip(ims, (" (concourse)", " (platform)")):
            d.text((x + 8, i * h + 9), label + where, fill=(255, 255, 255))
            sheet.paste(im.resize((im.width * s, im.height * s), 0), (x, i * h + pad))
            x += im.width * s + 12
    sheet.save(out)


if __name__ == "__main__":
    main(sys.argv[1])
