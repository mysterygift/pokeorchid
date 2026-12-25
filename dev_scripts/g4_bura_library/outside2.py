"""G4 round 2: four grand red-brick libraries in Bura's north-west corner. Writes mockups/04_outside_grand.png (each
on the map, V2) and 05_grand_v1_v2.png (each building V1 against V2).

The owner, on round 1: red brick, different building shapes, "a sense of a more grand library". The buildings are in
grand.py. Each is an odd number of metatiles wide with its door, one metatile, in the middle of the bottom row at
(8, 6), so the path keeps to x 8-9 between the stall and the Gym as in round 1.

    python3 dev_scripts/g4_bura_library/outside2.py
"""
import os
import sys

HERE = os.path.dirname(__file__)
sys.path.insert(0, os.path.join(HERE, "..", "g3_city_hall"))
from common import *  # noqa
import grand

OUT = os.path.join(HERE, "mockups")
BURA = Layout("BuraCity")
VIEW = (0, 0, 19, 14)
DOOR = (8, 6)
TV = (2, 10, 20, 27)                 # the TV studio, x 2-10, y 20-27
# trees standing in the corner: (x, y) of the top-left cell, and the rows they take
TREES = [((2, 2), 2), ((6, 2), 2), ((8, 2), 2), ((10, 2), 2), ((14, 3), 3)]


def place(kind):
    W, H = grand.SIZES[kind]
    return DOOR[0] - W // 2, DOOR[1] - H + 1, W, H


def scene(kind=None, v=2):
    grid = [row[:] for row in BURA.cells]
    removed, covered = [], []
    if kind:
        bx, by, W, H = place(kind)
        foot = {(x, y) for x in range(bx, bx + W) for y in range(by, by + H)}
        for (tx, ty), rows in TREES:
            cells = {(tx + i, ty + j) for i in (0, 1) for j in range(rows)}
            if cells & foot:
                removed.append((tx, ty))
                for x, y in cells:
                    grid[y][x] = 0x001
        for y in range(BURA.h):
            for x in range(BURA.w):
                m = grid[y][x] & 0x3FF
                below = grid[y + 1][x] & 0x3FF if y + 1 < BURA.h else None
                if m in (0x1E4, 0x1E5) and below not in (0x1D4, 0x1D5):
                    grid[y][x] = 0x1DC + (m - 0x1E4)      # a trunk with grass under it, the tree below gone
        for x, y in sorted(foot):
            covered.append((x, y))
            if y >= 2:
                grid[y][x] = 0x001
        for y in range(7, 12):                            # the path, as round 1
            grid[y][8] = 0x208 if y == 7 else 0x210
            grid[y][9] = 0x20A if y == 7 else 0x212
        grid[12][8] = grid[12][9] = 0x211
        grid[11][9] = 0x001 if grid[11][9] & 0x3FF == 0x003 else grid[11][9]
        grid[11][16] = 0x003                              # the Gym sign moves from (9, 11) to (16, 11)
    x0, y0, x1, y1 = VIEW
    im = Image.new("RGBA", ((x1 - x0) * 16, (y1 - y0) * 16))
    for y in range(y0, y1):
        for x in range(x0, x1):
            im.alpha_composite(BURA.ts.metatile(grid[y][x] & 0x3FF), ((x - x0) * 16, (y - y0) * 16))
    b = None
    if kind:
        b = grand.build(kind, v)
        im.alpha_composite(b, ((bx - x0) * 16, (by - y0) * 16))
    return im, b, covered, removed


def bura_budget(b):
    ts = BURA.ts
    pals, used = set(), set()
    for m in ts.s.metas:
        for e in m:
            if (e & 0x3FF) >= 512:
                used.add(e & 0x3FF)
            if (e & 0x3FF) and e >> 12 >= 6:
                pals.add(e >> 12)
    free_slots = [p for p in range(6, 13) if p not in pals]
    r = budget(b, ts, free_slots)
    return r, free_slots, 495 - len(used)


def partly(b):
    """cells of the building image that are part transparent (they keep the ground in their bottom layer)"""
    a = b.load()
    out = []
    for cy in range(b.height // 16):
        for cx in range(b.width // 16):
            al = [a[x, y][3] for y in range(cy * 16, cy * 16 + 16) for x in range(cx * 16, cx * 16 + 16)]
            if 0 < sum(1 for q in al if q) < 256:
                out.append((cx, cy))
            elif not any(al):
                out.append((cx, cy, "empty"))
    return out


PITCH = dict(
    A="A  portico, 11 x 6: four columns and a pediment over wide steps, a copper roof behind; the name on the frieze",
    B="B  dome, 13 x 7: a brick drum with a ring of windows and a copper dome over the reading room, a gabled porch",
    C="C  pavilions, 13 x 6: a long hall of tall arched windows between two taller corner pavilions; Stamford Road's "
      "library",
    D="D  clock tower, 11 x 7: a tower with the town clock and a copper cupola over the door, a wing each side",
)


def main():
    panels, notes = [], []
    im, _, _, _ = scene()
    panels.append(("Now: Bura's north-west corner", Scene(im).put(player(0), 8, 6).out()))
    for k in "ABCD":
        im, b, covered, removed = scene(k)
        panels.append((PITCH[k].split(":")[0], Scene(im).put(player(1), 8, 7).out()))
        r, slots, free = bura_budget(b)
        bx, by, W, H = place(k)
        tv_clear = by + H - 1 < TV[2]
        notes.append(
            "%s. %d new tiles (flips merged), %d new palettes (all in the set's palette 9), clashes %d; gTileset_BuraCity "
            "has %d tiles free, %d after this. Covers x %d-%d, y %d-%d (%d cells; door (8, 6)); trees removed: %s; "
            "clears the TV studio (x 2-10, y 20-27): %s." % (
                PITCH[k], r["new_tiles"], r["new_palettes"], r["clashes"], free, free - r["new_tiles"], bx,
                bx + W - 1, by, by + H - 1, W * H, ", ".join("x %d-%d y %d-%d" % (x, x + 1, y, y + dict(TREES)[(x, y)] - 1) for x, y in removed)
                or "none", "yes, by %d rows" % (TV[2] - (by + H - 1) - 1) if tv_clear else "NO"))
    notes += [
        "All four: the path x 8-9, y 7-11 to the road (its y 12 cells become plain centres), and the Gym sign moves "
        "from (9, 11) to (16, 11), as in round 1. Where the roof meets the top row of trees, those trees' trunks stay "
        "(1DC/1DD) and the building's part-transparent cells keep the ground in their bottom layer.",
        "My pick: B, the dome. It's the one shape nothing else in Tosa has, it reads as a library (a reading room under a "
        "dome) from across the map, and it keeps Bura's skyline low but for one landmark. C is the closest to the real "
        "Stamford Road library, if the owner would rather have that.",
    ]
    compose(panels, "G4  Bura City's library, round 2: four grand red-brick libraries (V2, 3x, player for scale)",
            notes, os.path.join(OUT, "04_outside_grand.png"), cols=3)
    # V1 against V2, close
    vs = []
    for k in "ABCD":
        for v in (1, 2):
            g = Image.new("RGBA", (grand.SIZES[k][0] * 16 + 16, grand.SIZES[k][1] * 16 + 16))
            grass = BURA.ts.metatile(0x001)
            for y in range(0, g.height, 16):
                for x in range(0, g.width, 16):
                    g.alpha_composite(grass, (x, y))
            g.alpha_composite(grand.build(k, v), (8, 8))
            vs.append(("%s %s, V%d" % (k, grand.NAMES[k], v), up(g, 3)))
    compose(vs, "G4  Round 2, first pass (V1) against the perspective, shading and colour pass (V2), 3x", [
        "V1: the solids with flat colours per face, so the shapes can be judged on their own. V2: brick courses (4 px, "
        "joints staggered every 8) with a shadow under every eave; stone coping lit and the foot dark; copper roofs with "
        "rolls on the front slope, lit hips, a cream cornice with a shadow line; glass set back in its reveal with a pale "
        "upper pane, mullion, transom and a glint; the columns turned and shaded; the wall darker behind the portico; "
        "coloured outlines (never black) round every part.",
        "Every colour is from Bura's palette 9 (Tosa Port's terracotta, creams, sage copper and glass), so no option "
        "needs a palette. The name over the door is in the invented letters.",
    ], os.path.join(OUT, "05_grand_v1_v2.png"), cols=2)
    print("\n".join(notes))


if __name__ == "__main__":
    main()
