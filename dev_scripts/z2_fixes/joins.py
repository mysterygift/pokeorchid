#!/usr/bin/env python3
"""Z2: map joins fixed with pieces the maps' tilesets already have. Every cell is checked against what it held
when Z2 found it (metatile, collision, elevation), so this refuses to run twice or over a later Porymap edit.
Close Porymap first.

    python joins.py           (dry run: lists the changes)
    python joins.py --write

Left as they are: Mt. Drake West Face (its last three columns are North Face's ground; a soft edge needs a sand to
dry-grass transition Tiksi doesn't have) and the North Tosa warm ponds (shaded top, rounded foot: as vanilla's ponds)."""
import json, os, struct, sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
SAND, GRASS = 0x121, 0x001
WALK = (0, 3)                                    # collision 0, elevation 3: open ground


def cell(m, c=None, e=None):
    return (m, c, e)                             # None: keep the cell's own collision / elevation


FIX = {}

# Kindle Road: the sand inside the cliff ring had sand-on-grass edges against rock
FIX["LAYOUT_ONE_ISLAND_KINDLE_ROAD"] = {
    (9, 7): (0x118, cell(SAND)), (10, 7): (0x119, cell(SAND)), (13, 7): (0x119, cell(SAND)), (14, 7): (0x11A, cell(SAND)),
    (10, 8): (0x120, cell(SAND)), (14, 8): (0x122, cell(SAND)), (9, 9): (0x118, cell(SAND)), (13, 9): (0x129, cell(SAND)),
    (14, 9): (0x12A, cell(SAND)), (10, 10): (0x128, cell(SAND)), (12, 10): (0x122, cell(SAND)), (11, 11): (0x120, cell(SAND)),
    (13, 11): (0x11A, cell(SAND))}

# Sevii Sea Route A: the islet's tree stood a row too high, its top on a grass square over the shallows
FIX["LAYOUT_SEVII_SEA_ROUTE_A"] = {
    (128, 8): (0x1CE, cell(0x1AE)), (129, 8): (0x1CF, cell(0x1AE)),
    (128, 9): (0x1D4, cell(0x1CE)), (129, 9): (0x1D5, cell(0x1CF))}

# East Tosa Reserve: two gaps in the line of rocks
FIX["LAYOUT_EAST_TOSA_RESERVE"] = {(40, 19): (GRASS, cell(0x16F)), (40, 21): (GRASS, cell(0x16F))}

# Challengers Trail Cliffs: a flat square of mountain ground in the sand
FIX["LAYOUT_CHALLENGERS_TRAIL_CLIFFS"] = {
    (8, 5): (0x129, cell(SAND)), (9, 5): (0x129, cell(SAND)), (7, 6): (0x122, cell(SAND)), (7, 7): (0x122, cell(SAND)),
    (10, 6): (0x120, cell(SAND)), (10, 7): (0x120, cell(SAND)), (8, 8): (0x119, cell(SAND)), (9, 8): (0x119, cell(SAND)),
    (8, 6): (0x06C, cell(SAND, *WALK)), (9, 6): (0x06C, cell(SAND, *WALK)),
    (8, 7): (0x071, cell(SAND, *WALK)), (9, 7): (0x071, cell(SAND, *WALK))}

# Route 408: a rock on the shoreline, on a square of sand; one row up, and the shore runs through
FIX["LAYOUT_ROUTE408"] = {(12, 35): (0x280, cell(0x12C, 0, 1)), (12, 34): (SAND, cell(0x280, 1, 0))}

# Bond Bridge: the ledge ran into a square of mountain ground; and a cliff's top corner was one too
FIX["LAYOUT_THREE_ISLAND_BOND_BRIDGE"] = {(69, 12): (0x071, cell(0x087)), (64, 16): (0x071, cell(0x073))}

# Three Island: a stray bit of cliff and water by the Mart
FIX["LAYOUT_THREE_ISLAND"] = {(16, 8): (0x0A9, cell(GRASS, *WALK)), (15, 9): (0x075, cell(GRASS, *WALK)),
                              (16, 9): (0x180, cell(GRASS, *WALK))}

# Challenger Gate: three tree tops with no trees under them
FIX["LAYOUT_CHALLENGER_GATE"] = {(x, 3): (0x1CE + (x % 2 == 1), cell(GRASS)) for x in range(10, 16)}

# Resort Boardwalk: a tree whose top stood on the sand; down a row onto its grass
FIX["LAYOUT_RESORT_BOARDWALK"] = {
    (18, 9): (0x1CE, cell(0x129)), (19, 9): (0x1CF, cell(0x129)),
    (18, 10): (0x1D4, cell(0x1CE, *WALK)), (19, 10): (0x1D5, cell(0x1CF, *WALK)),
    (18, 11): (0x1DC, cell(0x1D4)), (19, 11): (0x1DD, cell(0x1D5)),
    (18, 12): (GRASS, cell(0x1DC, 1, 0)), (19, 12): (GRASS, cell(0x1DD, 1, 0))}

# Three Island Port: the fences stood on grass squares in the sand; the sand beside them gets a grass edge
_tp = {}
for y in range(5, 11):
    _tp[(8, y)] = (0x124, cell(0x120))                     # fence on the left
for y in range(5, 10):
    _tp[(17, y)] = (0x124, cell(0x122))                    # fence on the right
_tp[(17, 10)] = (0x124, cell(0x12A))                       # right and below
for x in (9, 10, 14, 16):
    _tp[(x, 11 if x != 16 else 10)] = (0x124, cell(0x129))  # fence below
_tp[(8, 11)] = (0x124, cell(0x128))                        # left and below
_tp[(15, 11)] = (0x124, cell(0x12A))                       # right and below
_tp[(11, 12)] = (0x124, cell(0x120))                       # the way out to the quay
_tp[(13, 12)] = (0x124, cell(0x122))
FIX["LAYOUT_THREE_ISLAND_PORT"] = _tp


def main(write):
    lays = {l["id"]: l for l in json.load(open(os.path.join(ROOT, "data/layouts/layouts.json")))["layouts"] if l}
    for lid, fixes in FIX.items():
        lay = lays[lid]; w = lay["width"]; f = os.path.join(ROOT, lay["blockdata_filepath"])
        cells = list(struct.unpack("<%dH" % (w * lay["height"]), open(f, "rb").read()))
        n = 0
        for (x, y), (old, (m, c, e)) in sorted(fixes.items()):
            v = cells[y * w + x]
            assert v & 0x3FF == old, "%s (%d,%d) holds %03x, not %03x" % (lid, x, y, v & 0x3FF, old)
            c = (v >> 10) & 3 if c is None else c
            e = v >> 12 if e is None else e
            nv = m | c << 10 | e << 12
            if nv != v:
                cells[y * w + x] = nv; n += 1
        print("%-36s %2d cells" % (lid, n))
        if write:
            open(f, "wb").write(struct.pack("<%dH" % len(cells), *cells))


if __name__ == "__main__":
    main("--write" in sys.argv)
