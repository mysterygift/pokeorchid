"""G4: Bura City's library outside, in the empty north-west corner. Writes mockups/01_outside.png.

Both options are Rustboro's 7 x 5 stone hall (vanilla, gTileset_Rustboro is still in the project), at x 5-11, y 2-6,
door (8, 6), copied into gTileset_BuraCity (its own tileset since the TV studio; 317 tiles free):

    A  as it stood in Rustboro, tan stone;
    B  in red brick with cream trims, as Singapore's old National Library on Stamford Road (a recolour onto Tosa
       Port palette 9's terracotta, already in Bura's set).

The TV studio is in the south-west (x 2-10, y 20-27): nothing here comes near it.

    python3 dev_scripts/g4_bura_library/outside.py
"""
import os
import sys

HERE = os.path.dirname(__file__)
sys.path.insert(0, os.path.join(HERE, "..", "g3_city_hall"))
from common import *  # noqa
import art

OUT = os.path.join(HERE, "mockups")
os.makedirs(OUT, exist_ok=True)

RUST = OldLayout("data/layouts/RustboroCity/map.bin", 40, 60, "gTileset_General", "gTileset_Rustboro")
HALL7 = [[RUST.mid(x, y) for x in range(24, 31)] for y in range(30, 35)]
BURA = Layout("BuraCity")
VIEW = (0, 0, 20, 14)
BX, BY = 5, 2


def scene(recolour=None, after=True):
    grid = [row[:] for row in BURA.cells]
    covered = []
    if after:
        for y in range(BY, BY + 5):
            for x in range(BX, BX + 7):
                covered.append((x, y))
                grid[y][x] = 0x001
        for x in range(6, 12):                      # the second row of trees goes: their tops leave row 1
            grid[1][x] = 0x1DC if x % 2 == 0 else 0x1DD
        # the path, x 8-9, y 7-11, joining the road at y 12 (cobble: corners and edges outside, centres inside)
        for y in range(7, 12):
            grid[y][8] = 0x208 if y == 7 else 0x210
            grid[y][9] = 0x20A if y == 7 else 0x212
        grid[12][8] = grid[12][9] = 0x211
        grid[11][16] = 0x003                         # the Gym sign moves from (9, 11) to (16, 11)
    x0, y0, x1, y1 = VIEW
    im = Image.new("RGBA", ((x1 - x0) * 16, (y1 - y0) * 16))
    for y in range(y0, y1):
        for x in range(x0, x1):
            im.alpha_composite(BURA.ts.metatile(grid[y][x] & 0x3FF), ((x - x0) * 16, (y - y0) * 16))
    b = None
    if after:
        b = Image.new("RGBA", (7 * 16, 5 * 16))
        for j, row in enumerate(HALL7):
            for i, m in enumerate(row):
                b.alpha_composite(RUST.ts.metatile(m), (i * 16, j * 16))
        if recolour:
            b = art.recolour(b, recolour, box=(0, 37, b.width, b.height))  # the walls only: the roof stays stone
        im.alpha_composite(b, ((BX - x0) * 16, (BY - y0) * 16))
    return im, b, grid, covered


def bura_budget(b):
    ts = BURA.ts
    pals = set()
    used = set()
    for m in ts.s.metas:
        for e in m:
            if (e & 0x3FF) >= 512:
                used.add(e & 0x3FF)
            if (e & 0x3FF) and e >> 12 >= 6:
                pals.add(e >> 12)
    free_slots = [p for p in range(6, 13) if p not in pals]
    r = budget(b, ts, free_slots)
    free = 495 - len(used)
    return r, free_slots, free


def main():
    panels, notes = [], []
    im, _, _, _ = scene(after=False)
    panels.append(("Now: Bura's north-west corner", Scene(im).put(player(0), 8, 6).out()))
    for tag, rc, cap in (("A", None, "A  Rustboro's stone hall, 7 x 5"),
                         ("B", art.RED_BRICK, "B  the same in red brick, as Singapore's old National Library")):
        im, b, grid, covered = scene(rc)
        s = Scene(im).put(player(1), 8, 7)
        panels.append((cap, s.out()))
        r, slots, free = bura_budget(b)
        notes.append("%s: %d new tiles (flips merged), %d palette(s) in Bura's free slots %s, clashes %d; gTileset_BuraCity "
                     "has %d tiles free, %d after this." % (tag, r["new_tiles"], r["new_palettes"],
                                                           slots[:r["new_palettes"]], r["clashes"], free,
                                                           free - r["new_tiles"]))
    notes += [
        "Cells the library covers: x 5-11, y 2-6 (35 cells; building cells collision 1, the door (8, 6) collision 0 "
        "with MB_NON_ANIMATED_DOOR... Rustboro's wooden door has an opening animation of its own, to copy for Bura).",
        "Also changed: the three trees at x 6-11, y 2-3 go (they stood where the roof is), so row 1 x 6-11 becomes plain "
        "trunks (1DC/1DD); a path x 8-9, y 7-11 joins the road (its y 12 cells become plain centres); the Gym sign "
        "moves from (9, 11) to (16, 11), as the path takes its cell.",
        "Untouched: the open stall at x 4-7, y 7-11, the Gym (x 10-15), the tree at x 14-15, the TV studio (x 2-10, "
        "y 20-27) and everything south of the road.",
        "My pick: B. Red brick sets it apart from City Hall's stone and from Bura's houses, and it's a real Singapore "
        "landmark, gone since 2004.",
    ]
    compose(panels, "G4  Bura City's library, outside (3x, player for scale)", notes,
            os.path.join(OUT, "01_outside.png"), cols=3)
    print("\n".join(notes))


if __name__ == "__main__":
    main()
