#!/usr/bin/env python3
"""
Underground station dungeon tiles: round 3.

Round 2 approved as is, except the stairs: they now stand out from the wall (FRLG style) instead
of being painted into the wall's face.  The flight is a concrete block 3 cells wide that projects
one cell from the back wall onto the floor row.  It rises left to right into a dark opening in the
wall; its front face (the stringer) sits on the floor and casts a shadow down and to the right.

Footprint (cells, from the block's top-left): rows 0-1 are the back wall's face cells (the opening
and the upper treads), row 2 is the floor row the block stands on.  In the map, the right cell of
row 2 is the stair warp (walked onto from the south); the other two floor cells are collision.

usage: .venv/bin/python dev_scripts/station_dungeon/round3.py
writes dev_scripts/station_dungeon/mockups/round3.png and round3_stairs.png
"""
import os
import sys

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import round1 as d1  # noqa: E402
import round2 as r2  # noqa: E402
from round1 import C2, C3, C4, C5, C6, C7, RU, LA  # noqa: E402

BLACK = r2.BLACK
X0, Y0 = 12, 2                       # the block's top-left cell in the room
W, STEP, RISE = 48, 6, 3             # 8 steps 6 px wide, 3 px rise each (24 px at the top)


def stair_block():
    """48 x 48 art over the wall face (rows 0-1) and the floor row (row 2); None = keep the base."""
    a = [[None] * W for _ in range(48)]
    # dark opening in the wall at the top of the flight
    for y in range(3, 32):
        for x in range(29, 48):
            a[y][x] = BLACK
    for y in range(3, 32):
        a[y][28] = C3                                # left jamb, shaded
        a[y][29] = C2
    for x in range(28, 48):
        a[3][x] = C3                                 # lintel
        a[4][x] = C2
    # treads and the front face, column by column
    for x in range(W):
        k = x // STEP
        h = RISE * (k + 1)
        for y in range(32 - h, 48 - h):              # tread (top surface), 16 px deep
            a[y][x] = C6
        a[32 - h][x] = C5                            # back edge, against the wall
        a[47 - h][x] = C7                            # lit nose
        for y in range(48 - h, 48):                  # front face (stringer): south face, in shade
            a[y][x] = C3
        a[48 - h][x] = C4                            # catches a little light under the nose
        a[47][x] = C2                                # ground contact
        if x % STEP == 0:                            # step edge: the riser faces west, lit
            for y in range(32 - h, 47 - h):
                a[y][x] = C7
        if x % 16 == 15:                             # panel seam in the stringer
            for y in range(49 - h, 47):
                a[y][x] = C4 if x < 47 else C2
    # handrail along the open (front) edge, on posts
    for x in range(1, W - 3):
        hs = RISE + x * RISE / STEP
        ry = round(47 - hs - 9)
        a[ry][x] = LA
        a[ry + 1][x] = RU
        if x % 8 == 2:
            for y in range(ry + 2, round(47 - hs)):
                if a[y][x] is not None:
                    a[y][x] = C3
    return a


def place_stairs(cells, tags):
    art = stair_block()
    for cx in range(3):
        for r in range(3):
            base = cells[(X0 + cx, Y0 + r)]
            for yy in range(16):
                for xx in range(16):
                    v = art[r * 16 + yy][cx * 16 + xx]
                    if v is not None:
                        base[yy][xx] = v
            tags[(X0 + cx, Y0 + r)].add(5)
    # cast shadow (light from the top-left): a strip along the floor right and below the block
    right = cells[(X0 + 3, Y0 + 2)]
    for yy in range(16):
        right[yy][0] = C3
        right[yy][1] = C3
    for cx in range(3):
        below = cells[(X0 + cx, Y0 + 3)]
        for xx in range(16):
            below[0][xx] = C3
        tags[(X0 + cx, Y0 + 3)].add(5)
    below = cells[(X0 + 3, Y0 + 3)]
    below[0][0] = C3
    tags[(X0 + 3, Y0 + 2)].add(5)


def main():
    r2.place_stairs = place_stairs
    r2.STAIR_FOOT.update((X0 + cx, Y0 + 2) for cx in range(3))
    img, cells, tags = r2.room()
    stats, clashes, total = d1.tile_stats(cells, tags, "A")
    print("round 3 tiles per item", stats, "clashes", clashes)
    lines = ["5 stairwell: concrete block standing out from the back wall (3 wide x 1 deep), "
             "rising left to right into a dark opening; amber handrail on posts  (%d tiles)" % stats[5],
             "the right cell of the floor row is the stair warp; the other two are solid",
             "everything else as round 2.  palette clashes: %d" % clashes]
    d1.sheet("Underground station dungeon  -  round 3 (stairs)", [("Room", img, lines)], 1, 3) \
        .save(os.path.join(d1.OUT, "round3.png"))
    crop = img.crop(((X0 - 2) * 16, (Y0 - 1) * 16, (X0 + 4) * 16, (Y0 + 5) * 16))
    d1.m4.blit(crop, d1.m4.PLAYER, 4 * 16, 4 * 16 - 16)      # player about to step onto the warp
    d1.sheet("Stairs close-up (6x)", [("Stairs", crop, ["player standing below the warp cell"])], 1, 6) \
        .save(os.path.join(d1.OUT, "round3_stairs.png"))


if __name__ == "__main__":
    main()
