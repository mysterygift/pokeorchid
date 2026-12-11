#!/usr/bin/env python3
"""
Underground station dungeon tiles: round 4 (stairs).

Stairs always stand against plain wall (never in front of a door), and come in four pieces:
  * UP:    a concrete block 3 wide that projects one cell from the back wall and climbs left to
           right up the wall face into the ceiling (the top step meets the black void above);
  * DOWN:  a flight sunk into the floor row along the wall, descending left to right into the
           dark; a safety rail runs along its open front edge;
  * UP and DOWN mirrored (facing the other way): the same tiles with the H-flip bit, so they
    cost metatiles but no extra tiles.

Footprint: 3 cells wide; UP covers the wall's two face rows plus the floor row, DOWN only the
floor row.  In a map, the warp is the cell at the high end of the floor row for DOWN and the low
end for UP (walked onto from the south); the other two floor cells are solid.

usage: .venv/bin/python dev_scripts/station_dungeon/round4.py
writes dev_scripts/station_dungeon/mockups/round4.png and round4_stairs.png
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
W, STEP = 48, 6                      # 8 steps, 6 px wide


def up_art():
    """48 x 48 over the wall face (rows 0-1) and the floor row (row 2); None = keep the base."""
    rise = 4                                         # 4 px a step: the top step reaches the ceiling
    a = [[None] * W for _ in range(48)]
    for x in range(W):
        h = rise * (x // STEP + 1)
        for y in range(max(0, 32 - h), 48 - h):      # tread, 16 px deep
            a[y][x] = C6
        if 32 - h >= 0:
            a[32 - h][x] = C5                        # back edge against the wall
        a[47 - h][x] = C7                            # lit nose
        for y in range(48 - h, 48):                  # front face (stringer), in shade
            a[y][x] = C3
        a[48 - h][x] = C4
        a[47][x] = C2                                # ground contact
        if x % STEP == 0:                            # step edge: the riser faces west, lit
            for y in range(max(0, 32 - h), 47 - h):
                a[y][x] = C7
        if x % 16 == 15 and x < 47:                  # panel seams in the stringer
            for y in range(49 - h, 47):
                a[y][x] = C4
    for x in range(W):                               # the ceiling cuts the flight off at the top
        if a[0][x] is not None:
            a[0][x] = C2
    for x in range(1, W - 2):                        # handrail on posts along the open edge
        hs = rise + x * rise / STEP
        ry = round(47 - hs - 9)
        if ry < 1:
            break
        a[ry][x] = LA
        a[ry + 1][x] = RU
        if x % 8 == 2:
            for y in range(ry + 2, round(47 - hs)):
                a[y][x] = C3
    return a


def down_art():
    """48 x 16: the floor row only.  Steps drop away to the right: each one sits lower (its tread
    starts further down the cell, the dark below the floor showing above it) and darker."""
    shade = [C6, C5, C5, C4, C4, C3, C3, C2]
    a = [[None] * W for _ in range(16)]
    for x in range(W):
        k = x // STEP
        d = 2 + (3 * k) // 2                         # 2 .. 12
        for y in range(14):
            if y == 0:
                a[y][x] = C3                         # back lip of the hole, at the wall base
            elif y < d:
                a[y][x] = BLACK                      # the drop below the floor
            else:
                a[y][x] = shade[k]
        a[d][x] = shade[max(0, k - 1)] if k else C7  # lit nose
        if k and x % STEP == 0:                      # each drop: the riser faces away from the light
            for y in range(d, 14):
                a[y][x] = shade[min(7, k + 1)] if k < 7 else BLACK
    for y in range(14):                              # lips of the hole: west lit, east in shade
        a[y][0], a[y][1] = C6, C5
        a[y][47], a[y][46] = C2, C3
    for x in range(W):                               # front edge: safety line except at the entry
        a[14][x] = LA if x >= 16 else C6
        a[15][x] = RU if x >= 16 else C5
    return a


def mirror(a):
    return [row[::-1] for row in a]


def stamp(cells, tags, x0, y0, art, rows):
    """Paint art (rows x 16 tall) onto cells starting at cell (x0, y0)."""
    for cx in range(3):
        for r in range(rows):
            base = cells[(x0 + cx, y0 + r)]
            for yy in range(16):
                for xx in range(16):
                    v = art[r * 16 + yy][cx * 16 + xx]
                    if v is not None:
                        base[yy][xx] = v
            tags[(x0 + cx, y0 + r)].add(5)


def shadow(cells, tags, x0, y0, flipped):
    """Cast shadow for an UP block (light from the top-left).  Flipped blocks drop it on the
    left instead, mirroring the tiles."""
    side = cells.get((x0 - 1, y0 + 2) if flipped else (x0 + 3, y0 + 2))
    if side is not None:
        for yy in range(16):
            side[yy][15 if flipped else 0] = C3
            side[yy][14 if flipped else 1] = C3
        tags[(x0 - 1, y0 + 2) if flipped else (x0 + 3, y0 + 2)].add(5)
    for cx in range(3):
        below = cells[(x0 + cx, y0 + 3)]
        for xx in range(16):
            below[0][xx] = C3
        tags[(x0 + cx, y0 + 3)].add(5)


# room placements: UP climbing to the right at the back wall's right end, DOWN (mirrored,
# descending to the left) at the left end of the right-hand room
UP_AT, DOWN_AT = (12, 2), (9, 4)


def place_stairs(cells, tags):
    stamp(cells, tags, UP_AT[0], UP_AT[1], up_art(), 3)
    shadow(cells, tags, UP_AT[0], UP_AT[1], False)
    stamp(cells, tags, DOWN_AT[0], DOWN_AT[1], mirror(down_art()), 1)


def mini(kind, flipped):
    """A 5 x 5 wall-and-floor strip with one stair piece at cells 1-3."""
    cols, rows = 5, 5
    cells, tags = {}, {}
    for y in range(rows):
        for x in range(cols):
            if y == 0:
                t = r2.void(False, False, False)
            elif y in (1, 2):
                t = d1.face(y - 1, False, False, "A", x)
                if y == 2 and not (kind == "up"):
                    d1.led_face(t, 1)
                elif y == 2 and x in (0, 4):
                    d1.led_face(t, 1)
            else:
                t = d1.floor(x, y, "A")
            cells[(x, y)], tags[(x, y)] = t, {2}
    if kind == "up":
        art = up_art()
        stamp(cells, tags, 1, 1, mirror(art) if flipped else art, 3)
        shadow(cells, tags, 1, 1, flipped)
    else:
        art = down_art()
        stamp(cells, tags, 1, 3, mirror(art) if flipped else art, 1)
    img = Image.new("RGB", (cols * 16, rows * 16))
    px = img.load()
    for (x, y), t in cells.items():
        for yy in range(16):
            for xx in range(16):
                if t[yy][xx] is not None:
                    px[x * 16 + xx, y * 16 + yy] = t[yy][xx]
    # player on the floor just south of the warp cell
    warp_x = (3 if flipped else 1) if kind == "up" else (3 if flipped else 1)
    d1.m4.blit(img, d1.m4.PLAYER, warp_x * 16, 4 * 16 - 16)
    return img, cells, tags


def main():
    r2.place_stairs = place_stairs
    r2.STAIR_FOOT.update((UP_AT[0] + cx, UP_AT[1] + 2) for cx in range(3))
    img, cells, tags = r2.room()
    stats, clashes, total = d1.tile_stats(cells, tags, "A")
    print("round 4 room tiles per item", stats, "clashes", clashes)
    # stair-only tile count over all four pieces (flips merged)
    stair_q, base_q = set(), set()

    def canon(q):
        f = [q, tuple(r[::-1] for r in q), q[::-1], tuple(r[::-1] for r in q[::-1])]
        return min(f, key=str)
    panels = []
    for kind in ("up", "down"):
        for flipped in (False, True):
            im, cs, ts = mini(kind, flipped)
            _, cl, _ = d1.tile_stats(cs, ts, "A")
            clashes += cl
            for (x, y), t in cs.items():
                for ty in (0, 8):
                    for tx in (0, 8):
                        q = canon(tuple(tuple(t[ty + yy][tx:tx + 8]) for yy in range(8)))
                        (stair_q if 5 in ts[(x, y)] else base_q).add(q)
            warp = "low end" if kind == "up" else "high end"
            panels.append(("%s%s" % (kind.upper(), " (mirrored)" if flipped else ""), im,
                           ["warp: %s cell (%s), other two solid" %
                            (("right" if flipped else "left"), warp)]))
    n_stairs = len(stair_q - base_q)
    print("stair tiles, all four pieces:", n_stairs, "clashes", clashes)
    d1.sheet("Stairs  -  round 4  (%d tiles for all four; mirrored = same tiles flipped)" % n_stairs,
             panels, 4, 5).save(os.path.join(d1.OUT, "round4_stairs.png"))
    lines = ["UP climbs into the ceiling at the back wall (right); DOWN, mirrored, sinks into the floor "
             "beside the dividing wall (left of the right-hand room)",
             "everything else as round 2.  palette clashes: %d" % clashes]
    d1.sheet("Underground station dungeon  -  round 4", [("Room", img, lines)], 1, 3) \
        .save(os.path.join(d1.OUT, "round4.png"))


if __name__ == "__main__":
    main()
