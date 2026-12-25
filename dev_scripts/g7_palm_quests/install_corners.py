"""Install the two Ranger corners (V2 of corners.py, picked by the owner 25 December) into the reserves' map.bin files.

    .venv/bin/python dev_scripts/g7_palm_quests/install_corners.py           # check: what would change
    .venv/bin/python dev_scripts/g7_palm_quests/install_corners.py --write

Same drawing code as the mockup (corners.edit_a2 / edit_b2). Every layout North Tosa Reserve switches between (the water
plant's stages) gets the hollow. Each changed cell takes the collision and elevation its metatile already has on that map.
Before writing, the woods being cut must still be the woods the mockup was drawn on; if Porymap or another session changed
them, it stops. Don't rerun --write after Porymap edits there: it would stop anyway, but check by eye first.
"""
import json
import os
import struct
import sys
from collections import Counter

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE]
import corners  # noqa: E402

ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
LAYOUTS = {l["id"]: l for l in json.load(open(os.path.join(ROOT, "data/layouts/layouts.json")))["layouts"] if "id" in l}
JOBS = [
    (corners.edit_a2, (4, 89, 17, 97), ["LAYOUT_NORTH_TOSA_RESERVE", "LAYOUT_NORTH_TOSA_RESERVE_PEGS",
                                         "LAYOUT_NORTH_TOSA_RESERVE_DIGGING", "LAYOUT_NORTH_TOSA_RESERVE_WELLS",
                                         "LAYOUT_NORTH_TOSA_RESERVE_WARM_PONDS", "LAYOUT_NORTH_TOSA_RESERVE_FILLED_IN"]),
    (corners.edit_b2, (32, 37, 47, 47), ["LAYOUT_SOUTHTOSARESERVE"]),
]
# the crown row under each gap is walkable on these maps (tree tops are), so it would lead round the Ranger: made solid
BLOCK = {"LAYOUT_SOUTHTOSARESERVE": [(46, 45), (47, 45)]}
BLOCK.update({lid: [(16, 93), (17, 93)] for lid in JOBS[0][2]})
WOODS = {0x1D4, 0x1D5, 0x1D6, 0x1D7, 0x1E4, 0x1E5, 0x1CE, 0x1CF, 0x1C6, 0x1C7, 0x1DC, 0x1DD}


def load(lid):
    l = LAYOUTS[lid]
    p = os.path.join(ROOT, l["blockdata_filepath"])
    d = open(p, "rb").read()
    return p, l["width"], l["height"], list(struct.unpack("<%dH" % (len(d) // 2), d))


def main(write):
    changed_all = 0
    for edit, (x0, y0, x1, y1), lids in JOBS:
        for lid in lids:
            path, W, H, v = load(lid)
            grid = [[v[y * W + x] & 1023 for x in range(W)] for y in range(H)]
            for y in range(y0, y1 + 1):
                for x in range(x0, x1 + 1):
                    if grid[y][x] not in WOODS:
                        sys.exit("%s (%d,%d) is %03x, not woods: the map changed since the mockup" % (lid, x, y, grid[y][x]))
            new = [r[:] for r in grid]
            edit(new)
            bits = {}
            for m, b in Counter((c & 1023, c >> 10) for c in v).most_common()[::-1]:
                bits[m[0]] = m[1]
            n = 0
            for y in range(H):
                for x in range(W):
                    if new[y][x] != grid[y][x]:
                        if not (x0 <= x <= x1 and y0 <= y <= y1):
                            sys.exit("%s: the edit reaches (%d,%d), outside its box" % (lid, x, y))
                        if new[y][x] not in bits:
                            sys.exit("%s: metatile %03x isn't on this map, so its collision is unknown" % (lid, new[y][x]))
                        v[y * W + x] = new[y][x] | bits[new[y][x]] << 10
                        n += 1
            for x, y in BLOCK[lid]:
                v[y * W + x] |= 1 << 10
            print("%-40s %3d cells" % (lid, n))
            changed_all += n
            if write:
                open(path, "wb").write(struct.pack("<%dH" % len(v), *v))
    print("written" if write else "check only (--write to install)", changed_all)


if __name__ == "__main__":
    main("--write" in sys.argv)
