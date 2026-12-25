#!/usr/bin/env python3
"""Z2 repair: the hand-made staggered tree pieces were General 0x1D3 / 0x1E3 (08e83e1ff3); 8a418b7405
moved them to 0x1F3 / 0x1F2 and made 0x1D3 / 0x1E3 cliff corners for Timah City. South Tosa Reserve
and Oldale Town still pointed at the old ids, so cliff corners showed over their trees.
Repoint those cells (collision and elevation kept). Timah City's cliff corners are left alone.

    python tree_repoint.py --write
"""
import json, os, struct, sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
MOVE = {0x1D3: 0x1F3, 0x1E3: 0x1F2}
LAYOUTS = ("LAYOUT_SOUTHTOSARESERVE", "LAYOUT_OLDALE_TOWN")

for l in json.load(open(os.path.join(ROOT, "data/layouts/layouts.json")))["layouts"]:
    if not l or l["id"] not in LAYOUTS:
        continue
    f = os.path.join(ROOT, l["blockdata_filepath"]); raw = open(f, "rb").read()
    cells = list(struct.unpack("<%dH" % (len(raw) // 2), raw)); n = 0
    for i, c in enumerate(cells):
        if c & 0x3FF in MOVE:
            cells[i] = (c & 0xFC00) | MOVE[c & 0x3FF]; n += 1
    print(l["id"], n, "cells")
    if "--write" in sys.argv:
        open(f, "wb").write(struct.pack("<%dH" % len(cells), *cells))
