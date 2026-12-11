#!/usr/bin/env python3
"""
Underground station dungeon tiles: round 8: up stairs lowered to start at floor level, as FRLG (the bottom step 2 px above the wall base, 2 px more each step); down unchanged from round 7.

Measured from gTileset_BuildingFrlg (up: 22-23 / 30-31 / 38-39 with the mat on 29; down: 5-6 /
13-14 with the mat on 7):
  * 2 tiles wide; steps 4 px wide, 2 px rise each (8 steps up, 7 down + a side wall);
  * the steps run from just under the ceiling line down to the front edge, so the up flight
    climbs into the ceiling.  Our walls are two tiles tall (FRLG's one), so the steps are longer,
    which keeps the step depth asked for;
  * down: a stairwell two tiles deep with a side wall at the low end;
  * kept from round 6 at the owner's request: our grey colouring and the amber bannister on
    posts (over a kerb on the down stairs);
  * the warp is the cell beside the entry end, marked by a mat (ours: a ribbed rubber mat with
    amber ends).  This codebase has FRLG's MB_UP_/DOWN_ RIGHT/LEFT_STAIR_WARP behaviours for it.
Mirrored versions use the same tiles flipped.

usage: .venv/bin/python dev_scripts/station_dungeon/round8.py
writes dev_scripts/station_dungeon/mockups/round8.png, round8_stairs.png, round8_vs_frlg.png
"""
import os
import sys

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(ROOT, "dev_scripts", "rail_tileset"))
import round1 as d1  # noqa: E402
import round2 as r2  # noqa: E402
from round1 import C2, C3, C4, C5, C6, C7, RU, LA  # noqa: E402
from tsio import Pair  # noqa: E402

W = 32                               # 2 tiles
STEP, RISE = 4, 2


def mirror(a):
    return [row[::-1] for row in a]


def up_art():
    """32 x 64: the wall's two face rows (y 0-31) and two floor rows (32-63).  High end right.
    Round 6's colouring and bannister, at FRLG's size and slope."""
    a = [[None] * W for _ in range(64)]
    base = 52                                        # where the side face meets the floor
    for x in range(W):
        k = x // STEP                                # 0 (bottom) .. 7 (top)
        top = 30 - RISE * k                          # back of the step: starts at the wall base
        ny = round(48 - x / 2)                       # front edge (nose), following the flight
        for y in range(top, ny):                     # tread
            a[y][x] = C6
        a[top][x] = C4                               # back edge, in the ceiling's shadow
        a[top + 1][x] = C7                           # lit top, as FRLG
        a[top + 2][x] = C7
        if x % STEP == 0:                            # soft edge where the step drops to the next
            for y in range(top, ny):
                a[y][x] = C4
        a[ny][x] = C7                                # lit nose
        for y in range(ny + 1, base):                # side face, in shade
            a[y][x] = C3
        a[ny + 1][x] = C4
        if x == 15:
            for y in range(ny + 2, base):
                a[y][x] = C4
        a[base][x] = C2                              # ground contact
        a[base + 1][x] = C3                          # cast shadow on the floor
    for x in range(1, W - 1):                        # bannister along the front edge, on posts
        ny = round(48 - x / 2)
        ry = ny - 7
        a[ry][x] = LA
        a[ry + 1][x] = RU
        if x % 8 == 2:
            for y in range(ry + 2, ny):
                a[y][x] = C3
    return a


def down_art():
    """32 x 32 over the two floor rows in front of the wall.  High end (landing side) right.
    Round 6's colouring and bannister, at FRLG's size and slope."""
    curb = 24
    a = [[None] * W for _ in range(32)]
    for x in range(W):
        for y in range(curb):
            a[y][x] = C2                             # the lower floor, in shadow
        a[0][x] = C3                                 # back lip at the wall base
    for x in range(4, W):
        k = (x - 4) // STEP                          # 0 (lowest) .. 6 (next to the landing)
        top = 1 + RISE * (6 - k)
        for y in range(top, curb):
            a[y][x] = C6
        a[top][x] = C7                               # nose
        a[top + 1][x] = C7
        for y in range(max(top + 2, 20), curb):
            a[y][x] = C5                             # step ends behind the bannister, in shade
        if (x - 4) % STEP == 0:                      # riser between steps
            for y in range(top, curb):
                a[y][x] = C4
    for y in range(curb):                            # side wall at the low end, seen from above
        a[y][0], a[y][1], a[y][2], a[y][3] = C7, C6, C6, C4
    for x in range(W):                               # kerb: lit top, face in shade
        a[curb][x] = C7
        a[curb + 1][x] = C6
        for y in range(curb + 2, 31):
            a[y][x] = C4
        a[31][x] = C3
        a[curb - 6][x] = LA                          # bannister rail
        a[curb - 5][x] = RU
        if x % 8 == 3 or x == W - 1:
            for y in range(curb - 4, curb):
                a[y][x] = C3                         # posts
    return a


def mat_art():
    """The warp marker: a ribbed rubber mat with amber ends."""
    a = [[None] * 16 for _ in range(16)]
    for y in range(1, 15):
        for x in range(2, 14):
            a[y][x] = C2 if y % 2 else C3
        a[y][13] = C2
    for x in range(2, 14):
        a[1][x] = LA
        a[2][x] = RU
        a[13][x] = RU
        a[14][x] = LA
    return a


def stamp(cells, tags, x0, y0, art, rows, cols=2):
    for cx in range(cols):
        for r in range(rows):
            base = cells[(x0 + cx, y0 + r)]
            for yy in range(16):
                for xx in range(16):
                    v = art[r * 16 + yy][cx * 16 + xx]
                    if v is not None:
                        base[yy][xx] = v
            tags[(x0 + cx, y0 + r)].add(5)


def side_shadow(cells, tags, cell, flipped):
    t = cells[cell]
    for yy in range(16):
        t[yy][15 if flipped else 0] = C3
        t[yy][14 if flipped else 1] = C3
    tags[cell].add(5)


# room: UP at the back wall of the right-hand room (mat at x 12); DOWN mirrored in the left-hand
# room against the dividing wall (mat at x 5)
UP_AT, DOWN_AT = (13, 2), (6, 4)


def place_stairs(cells, tags):
    stamp(cells, tags, UP_AT[0], UP_AT[1], up_art(), 4)
    side_shadow(cells, tags, (15, 4), False)
    stamp(cells, tags, UP_AT[0] - 1, 4, mat_art(), 1, 1)
    stamp(cells, tags, DOWN_AT[0], DOWN_AT[1], mirror(down_art()), 2)
    stamp(cells, tags, DOWN_AT[0] - 1, 4, mat_art(), 1, 1)


def mini(kind, flipped):
    """4 x 7: void, the wall's two face rows, four floor rows.  Stairs at x 1-2, mat beside."""
    cols, rows = 4, 7
    cells, tags = {}, {}
    for y in range(rows):
        for x in range(cols):
            if y == 0:
                t = r2.void(False, False, False)
            elif y in (1, 2):
                t = d1.face(y - 1, False, False, "A", x)
                if y == 2 and (kind == "DOWN" or x in (0, 3)):
                    d1.led_face(t, 1)
            else:
                t = d1.floor(x, y, "A")
            cells[(x, y)], tags[(x, y)] = t, {2}
    if kind == "UP":
        art = up_art()
        stamp(cells, tags, 1, 1, mirror(art) if flipped else art, 4)
        side_shadow(cells, tags, (0 if flipped else 3, 3), flipped)
        mat = 3 if flipped else 0
    else:
        art = down_art()
        stamp(cells, tags, 1, 3, mirror(art) if flipped else art, 2)
        mat = 0 if flipped else 3
    stamp(cells, tags, mat, 3, mat_art(), 1, 1)
    img = Image.new("RGB", (cols * 16, rows * 16))
    px = img.load()
    for (x, y), t in cells.items():
        for yy in range(16):
            for xx in range(16):
                px[x * 16 + xx, y * 16 + yy] = t[yy][xx]
    d1.m4.blit(img, d1.m4.PLAYER, mat * 16, 4 * 16 - 16)     # player just south of the mat
    return img, cells, tags


def frlg(rows):
    p = Pair("primary/building_frlg", "secondary/generic_building_1_frlg")
    im = Image.new("RGB", (len(rows[0]) * 16, len(rows) * 16))
    for r, row in enumerate(rows):
        for c, n in enumerate(row):
            p.render_meta(im, n, c * 16, r * 16)
    return im


def main():
    r2.place_stairs = place_stairs
    r2.STAIR_FOOT.update((UP_AT[0] + cx, UP_AT[1] + 2) for cx in range(2))
    img, cells, tags = r2.room()
    stats, clashes, total = d1.tile_stats(cells, tags, "A")
    print("round 8 room tiles per item", stats, "clashes", clashes)

    def canon(q):
        f = [q, tuple(r[::-1] for r in q), q[::-1], tuple(r[::-1] for r in q[::-1])]
        return min(f, key=str)
    stair_q, base_q, panels, minis = set(), set(), [], {}
    for kind in ("UP", "DOWN"):
        for flipped in (False, True):
            im, cs, ts = mini(kind, flipped)
            minis[(kind, flipped)] = im
            _, cl, _ = d1.tile_stats(cs, ts, "A")
            clashes += cl
            for (x, y), t in cs.items():
                for ty in (0, 8):
                    for tx in (0, 8):
                        q = canon(tuple(tuple(t[ty + yy][tx:tx + 8]) for yy in range(8)))
                        (stair_q if 5 in ts[(x, y)] else base_q).add(q)
            panels.append(("%s%s" % (kind, " (mirrored)" if flipped else ""), im,
                           ["warp: the mat beside the %s step" % ("bottom" if kind == "UP" else "top")]))
    n = len(stair_q - base_q)
    print("stair tiles, all four pieces + mat:", n, "clashes", clashes)
    d1.sheet("Stairs  -  round 8  (%d tiles for all four + mat; mirrored = same tiles flipped)" % n,
             panels, 4, 5).save(os.path.join(d1.OUT, "round8_stairs.png"))
    cmp_ = [("FRLG up", frlg([[20, 21, 22, 23], [28, 29, 30, 31], [36, 37, 38, 39]]), []),
            ("Ours up", minis[("UP", False)].crop((0, 16, 64, 112)), []),
            ("FRLG down", frlg([[4, 5, 6, 7], [12, 13, 14, 15]]), []),
            ("Ours down", minis[("DOWN", False)].crop((0, 16, 64, 112)), [])]
    d1.sheet("Round 8 beside FRLG (same scale, 5x)", cmp_, 4, 5) \
        .save(os.path.join(d1.OUT, "round8_vs_frlg.png"))
    lines = ["stairs at FRLG's size and slope (2 wide, 4 px steps, 2 px rise), round 6's greys and bannisters; mats mark the warps",
             "everything else as round 2.  palette clashes: %d" % clashes]
    d1.sheet("Underground station dungeon  -  round 8", [("Room", img, lines)], 1, 3) \
        .save(os.path.join(d1.OUT, "round8.png"))


if __name__ == "__main__":
    main()
