#!/usr/bin/env python3
"""Z2: the Changu Café (also the Battle Resort café: one layout) still had the old flat Pokémon Centre
counter. Copy the Centre's current café counter, coffee machine and stools (1362ab3abd, f4bc1bd8bd) into
gTileset_ChanguCafe and lay them in the café's corner, as option A of the Z2 sheet. The café's own
palettes match the Centre's slot for slot (palette 6 is its dark floor), so the pieces come out on
its floor; palette 8 takes the Centre's two blues in its empty slots 14 and 15. Collision and elevation stay as they were in each cell.

    python cafe.py --write     (runs once)
"""
import json, os, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import copymeta as C

SWAP = {(9, 2): 0x21E, (9, 3): 0x229, (10, 3): 0x22A, (11, 3): 0x22B,
        (9, 4): 0x259, (10, 4): 0x25A, (11, 4): 0x259, (9, 5): 0x25B, (11, 5): 0x25B}
OLD = {(9, 3): 0x229, (10, 3): 0x22A, (11, 3): 0x22B}          # the café's old counter, as found


def main(write):
    cen, cafe = C.Sec("orchid_centre"), C.Sec("changu_cafe")
    ids = sorted(set(SWAP.values()))
    print("palettes match:", C.check(cen, cafe, ids))
    assert cafe.pals[8][42:48] == ["0"] * 6, "café palette 8 slots 14-15 no longer empty"
    cafe.pals[8][42:48] = cen.pals[8][42:48]
    new = C.copy(cen, cafe, ids)
    lay = next(l for l in json.load(open(os.path.join(C.ROOT, "data/layouts/layouts.json")))["layouts"]
               if l and l["id"] == "LAYOUT_CHANGU_CITY_CAFE")
    f = os.path.join(C.ROOT, lay["blockdata_filepath"]); w = lay["width"]
    cells = list(struct.unpack("<%dH" % (lay["width"] * lay["height"]), open(f, "rb").read()))
    assert all(cells[y * w + x] & 0x3FF == v for (x, y), v in OLD.items()), "café counter not as found"
    for (x, y), sid in SWAP.items():
        cells[y * w + x] = (cells[y * w + x] & 0xFC00) | new[sid]
    print("new ids", {hex(k): hex(v) for k, v in new.items()}, "metatiles now", len(cafe.metas))
    if write:
        pal = os.path.join(cafe.d, "palettes/08.pal"); raw = open(pal, newline="").read(); nl = "\r\n" if "\r\n" in raw else "\n"
        lines = raw.split(nl)
        lines[3 + 14] = " ".join(cafe.pals[8][42:45]); lines[3 + 15] = " ".join(cafe.pals[8][45:48])
        open(pal, "w", newline="").write(nl.join(lines))
        cafe.save(); open(f, "wb").write(struct.pack("<%dH" % len(cells), *cells))


if __name__ == "__main__":
    main("--write" in sys.argv)
