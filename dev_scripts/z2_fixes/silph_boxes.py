#!/usr/bin/env python3
"""Z2: Silph Co. Ube 2F still had FireRed's flat crates (gTileset_SilphCoTiksi 0x2A6 single, 0x2A7 over 0x2A8 stacked).
Swap them for G9's approved boxes from 3F: 0x2B8 single, 0x2B6 over 0x2B8 stacked. Collision and elevation stay.
Close Porymap first.

    python silph_boxes.py [--write]
"""
import json, os, struct, sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
SWAP = {0x2A6: 0x2B8, 0x2A7: 0x2B6, 0x2A8: 0x2B8}


def main(write):
    lay = next(l for l in json.load(open(os.path.join(ROOT, "data/layouts/layouts.json")))["layouts"]
               if l and l["id"] == "LAYOUT_UBE_CITY_SILPH_CO_2F")
    f = os.path.join(ROOT, lay["blockdata_filepath"]); w = lay["width"]
    cells = list(struct.unpack("<%dH" % (w * lay["height"]), open(f, "rb").read()))
    n = 0
    for i, v in enumerate(cells):
        if v & 0x3FF in SWAP:
            cells[i] = (v & 0xFC00) | SWAP[v & 0x3FF]; n += 1
            print("(%d,%d) %03x -> %03x" % (i % w, i // w, v & 0x3FF, SWAP[v & 0x3FF]))
    assert n, "no FireRed crates left on 2F"
    if write:
        open(f, "wb").write(struct.pack("<%dH" % len(cells), *cells))


if __name__ == "__main__":
    main("--write" in sys.argv)
