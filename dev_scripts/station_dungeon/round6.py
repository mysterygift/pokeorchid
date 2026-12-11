#!/usr/bin/env python3
"""
Underground station dungeon tiles: round 6 (stairs, FRLG layout).

Round 6: UP's steps are two rows deep (bannister along the front edge, away from the wall);
DOWN has the same steepness as UP (4 px a step), so its stairwell is two rows of steps plus a
front row for the bannister.


Reference: gTileset_BuildingFrlg.  Down: metatiles 5, 6 (steps) over 13, 14 (bannister) with the
landing mat 7 beside them; up: 22, 23 / 30, 31 / 38, 39 with the mat 29 beside the bottom step.
Both are two tiles deep in front of the back wall: the back row holds the steps you walk on, the
front row the bannister.  The warp is the floor cell beside the flight's entry end, in the back
row (beside the bottom step going up, beside the top step going down).

UP:   the flight climbs left to right; its top steps rise over the wall face into the ceiling.
      The front row is the stair's side face (stringer) with the handrail along its top.
DOWN: a stairwell cut into the two floor rows.  The steps rise toward the landing, like an up
      flight seen from above, the lower floor showing above them; a side wall closes the low end
      and a railed curb runs along the front row.
Mirrored versions use the same tiles flipped.

usage: .venv/bin/python dev_scripts/station_dungeon/round6.py
writes dev_scripts/station_dungeon/mockups/round6.png and round6_stairs.png
"""
import os
import sys

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import round1 as d1  # noqa: E402
import round2 as r2  # noqa: E402
import round4 as r4  # noqa: E402
from round1 import C2, C3, C4, C5, C6, C7, RU, LA  # noqa: E402

W, STEP = 48, 6
CURB = 40                            # DOWN's front curb starts here (local y; 0 = top of the back row)
RISE = 4                             # px per step, both flights


def up_art():
    """48 x 64: the wall's two face rows (y 0-31) and two floor rows (32-63).  The steps are two
    rows deep (ground y 32-63), drawn raised by their height; the side face drops from the front
    edge to the floor.  High end on the right."""
    a = [[None] * W for _ in range(64)]
    for x in range(W):
        h = RISE * (x // STEP + 1)                   # 4 .. 32 px
        for y in range(max(0, 32 - h), 64 - h):      # tread, two rows deep
            a[y][x] = C6
        if 32 - h >= 0:
            a[32 - h][x] = C5                        # back edge against the wall
        a[63 - h][x] = C7                            # lit nose, at the front edge
        if x % STEP == 0:                            # riser, facing west into the light
            for y in range(max(0, 32 - h), 63 - h):
                a[y][x] = C7
        for y in range(64 - h, 64):                  # the side face, in shade
            a[y][x] = C3
        a[64 - h][x] = C4
        a[63][x] = C2
        if x % 16 == 15 and x < 47:                  # panel seams
            for y in range(65 - h, 63):
                a[y][x] = C4
    for x in range(W):
        if a[0][x] is not None:
            a[0][x] = C2                             # the ceiling cuts the flight off
    for x in range(1, W - 2):                        # bannister along the front edge, on posts
        hs = RISE + x * RISE / STEP
        ry = round(63 - hs - 9)
        a[ry][x] = LA
        a[ry + 1][x] = RU
        if x % 8 == 2:
            for y in range(ry + 2, round(63 - hs)):
                a[y][x] = C3
    return a


def down_art():
    """48 x 48 over three floor rows in front of the wall: two rows of steps, then the railed curb
    in the front row.  4 px a step, as UP.  High end (landing side) on the right."""
    a = [[None] * W for _ in range(48)]
    for x in range(W):
        for y in range(CURB):
            a[y][x] = C2                             # the lower floor, in shadow
        a[0][x] = C3                                 # back lip at the wall base
    for x in range(4, W):                            # the steps (x 0-3: the low end's side wall)
        k = min(7, (x - 4) * 8 // (W - 4))           # 0 lowest .. 7 next to the landing
        top = 1 + RISE * (7 - k)
        x_in = x - (4 + k * (W - 4) // 8)
        for y in range(top, CURB):
            a[y][x] = C6
        a[top][x] = C7                               # nose
        a[top + 1][x] = C7
        for y in range(max(top + 2, CURB - 6), CURB):
            a[y][x] = C5                             # step ends behind the bannister, in shade
        if x_in == 0:                                # riser between steps
            for y in range(top, CURB):
                a[y][x] = C4
    for y in range(CURB):                            # side wall at the low end, seen from above
        a[y][0], a[y][1], a[y][2], a[y][3] = C7, C6, C6, C4
    for x in range(W):                               # front curb: lit top, face in shade
        a[CURB][x] = C7
        a[CURB + 1][x] = C6
        for y in range(CURB + 2, 47):
            a[y][x] = C4
        a[47][x] = C3
        a[CURB - 8][x] = LA                          # the bannister rail
        a[CURB - 7][x] = RU
        if x % 8 == 3 or x == W - 1:
            for y in range(CURB - 6, CURB):
                a[y][x] = C3                         # posts
    return a


def stamp(cells, tags, x0, y0, art, rows):
    for cx in range(3):
        for r in range(rows):
            base = cells[(x0 + cx, y0 + r)]
            for yy in range(16):
                for xx in range(16):
                    v = art[r * 16 + yy][cx * 16 + xx]
                    if v is not None:
                        base[yy][xx] = v
            tags[(x0 + cx, y0 + r)].add(5)


# the room: UP against the back wall of the right-hand room (warp at its foot, x 11),
# DOWN mirrored in the left-hand room (landing / warp at x 4)
UP_AT, DOWN_AT = (12, 2), (5, 4)


def place_stairs(cells, tags):
    stamp(cells, tags, UP_AT[0], UP_AT[1], up_art(), 4)
    for yy in range(16):                             # cast shadow right of the block
        for r in (4, 5):
            cells[(15, r)][yy][0] = C3
            cells[(15, r)][yy][1] = C3
        tags[(15, 4)].add(5)
        tags[(15, 5)].add(5)
    for cx in range(4):
        cells[(UP_AT[0] + cx, 6)][0] = [C3] * 16 if cx < 3 else [C3] + cells[(15, 6)][0][1:]
        tags[(UP_AT[0] + cx, 6)].add(5)
    stamp(cells, tags, DOWN_AT[0], DOWN_AT[1], r4.mirror(down_art()), 3)


def mini(kind, flipped):
    """5 x 6: void, the wall's two face rows, the two stair rows, a floor row.  Stairs at x 1-3,
    the warp cell beside them in the back row."""
    cols, rows = 5, 7
    cells, tags = {}, {}
    for y in range(rows):
        for x in range(cols):
            if y == 0:
                t = r2.void(False, False, False)
            elif y in (1, 2):
                t = d1.face(y - 1, False, False, "A", x)
                if y == 2 and (kind == "DOWN" or x in (0, 4)):
                    d1.led_face(t, 1)
            else:
                t = d1.floor(x, y, "A")
            cells[(x, y)], tags[(x, y)] = t, {2}
    if kind == "UP":
        art = up_art()
        stamp(cells, tags, 1, 1, r4.mirror(art) if flipped else art, 4)
        sx = 0 if flipped else 4                     # shadow on the side away from the light
        for yy in range(16):
            for r in (3, 4):
                cells[(sx, r)][yy][15 if flipped else 0] = C3
                cells[(sx, r)][yy][14 if flipped else 1] = C3
        for cx in (1, 2, 3):
            cells[(cx, 5)][0] = [C3] * 16
            tags[(cx, 5)].add(5)
        warp = 4 if flipped else 0
    else:
        art = down_art()
        stamp(cells, tags, 1, 3, r4.mirror(art) if flipped else art, 3)
        warp = 0 if flipped else 4
    img = Image.new("RGB", (cols * 16, rows * 16))
    px = img.load()
    for (x, y), t in cells.items():
        for yy in range(16):
            for xx in range(16):
                px[x * 16 + xx, y * 16 + yy] = t[yy][xx]
    d1.m4.blit(img, d1.m4.PLAYER, warp * 16, 3 * 16 - 16)    # player on the warp cell
    return img, cells, tags


def main():
    r2.place_stairs = place_stairs
    r2.STAIR_FOOT.update((UP_AT[0] + cx, UP_AT[1] + 2) for cx in range(3))
    img, cells, tags = r2.room()
    stats, clashes, total = d1.tile_stats(cells, tags, "A")
    print("round 6 room tiles per item", stats, "clashes", clashes)

    def canon(q):
        f = [q, tuple(r[::-1] for r in q), q[::-1], tuple(r[::-1] for r in q[::-1])]
        return min(f, key=str)
    stair_q, base_q, panels = set(), set(), []
    for kind in ("UP", "DOWN"):
        for flipped in (False, True):
            im, cs, ts = mini(kind, flipped)
            _, cl, _ = d1.tile_stats(cs, ts, "A")
            clashes += cl
            for (x, y), t in cs.items():
                for ty in (0, 8):
                    for tx in (0, 8):
                        q = canon(tuple(tuple(t[ty + yy][tx:tx + 8]) for yy in range(8)))
                        (stair_q if 5 in ts[(x, y)] else base_q).add(q)
            side = ("right" if flipped else "left") if kind == "UP" else ("left" if flipped else "right")
            note = "warp: the floor cell %s of the %s step, back row; stair cells solid" % (
                side, "bottom" if kind == "UP" else "top")
            panels.append(("%s%s" % (kind, " (mirrored)" if flipped else ""), im, [note]))
    n = len(stair_q - base_q)
    print("stair tiles, all four pieces:", n, "clashes", clashes)
    d1.sheet("Stairs  -  round 6  (%d tiles for all four; mirrored = same tiles flipped)" % n,
             panels, 4, 5).save(os.path.join(d1.OUT, "round6_stairs.png"))
    lines = ["UP: steps two rows deep, bannister along the front edge.  DOWN: same 4 px rise per step, "
             "bannister along the front; the warp is the floor cell beside the entry end",
             "everything else as round 2.  palette clashes: %d" % clashes]
    d1.sheet("Underground station dungeon  -  round 6", [("Room", img, lines)], 1, 3) \
        .save(os.path.join(d1.OUT, "round6.png"))


if __name__ == "__main__":
    main()
