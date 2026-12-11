#!/usr/bin/env python3
"""
Round 8 up stairs in a corner: the flight's top end against a side wall, as it will sit in the
game.  Both ways round (the mirrored piece is the same tiles flipped).

usage: .venv/bin/python dev_scripts/station_dungeon/round8_corner.py
writes dev_scripts/station_dungeon/mockups/round8_corner.png
"""
import os
import sys

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import round1 as d1  # noqa: E402
import round2 as r2  # noqa: E402
import round8 as r8  # noqa: E402


def corner(flipped):
    """7 x 7 corner: back wall along the top, side wall on the right (left when flipped)."""
    cols, rows = 7, 7
    side = 0 if flipped else cols - 1
    isw = lambda x, y: not (0 <= x < cols and 0 <= y < rows) or y < 3 or x == side  # noqa: E731
    cells, tags = {}, {}
    for y in range(rows):
        for x in range(cols):
            if isw(x, y):
                if not isw(x, y + 1):
                    t = d1.face(1, not isw(x - 1, y), not isw(x + 1, y), "A", x)
                    d1.led_face(t, 1)
                elif not isw(x, y + 2):
                    t = d1.face(0, not isw(x - 1, y), not isw(x + 1, y), "A", x)
                else:
                    t = r2.void(not isw(x, y - 1), not isw(x - 1, y), not isw(x + 1, y))
            else:
                t = d1.floor(x, y, "A")
            cells[(x, y)], tags[(x, y)] = t, {2}
    x0 = 1 if flipped else cols - 3                  # the flight, against the side wall
    art = r8.up_art()
    r8.stamp(cells, tags, x0, 1, r8.mirror(art) if flipped else art, 4)
    mat = x0 + 2 if flipped else x0 - 1
    r8.stamp(cells, tags, mat, 3, r8.mat_art(), 1, 1)
    img = Image.new("RGB", (cols * 16, rows * 16))
    px = img.load()
    for (x, y), t in cells.items():
        for yy in range(16):
            for xx in range(16):
                px[x * 16 + xx, y * 16 + yy] = t[yy][xx]
    d1.m4.blit(img, d1.m4.PLAYER, mat * 16, 4 * 16 - 16)     # player just south of the mat
    return img, cells, tags


def main():
    panels, clashes = [], 0
    for flipped in (False, True):
        img, cells, tags = corner(flipped)
        _, cl, _ = d1.tile_stats(cells, tags, "A")
        clashes += cl
        panels.append(("Up stairs against the %s wall" % ("left" if flipped else "right"), img,
                       ["mirrored: same tiles flipped" if flipped else "the top step meets the side wall",
                        "palette clashes: %d" % cl]))
    print("clashes", clashes)
    d1.sheet("Round 8 up stairs in a corner (5x)", panels, 2, 5) \
        .save(os.path.join(d1.OUT, "round8_corner.png"))


if __name__ == "__main__":
    main()
