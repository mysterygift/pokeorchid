"""The hideout's floor shade: vanilla's half cell to the right of and below things that stand on the floor, and a whole cell under the walls.
install.py calls append() each time, so these metatiles always sit after the pieces, in this order. Add new ones at the end only: maps
use their ids.
usage: .venv/bin/python -B dev_scripts/airport_ops_tileset/shade.py    shades ChanguAirport_HiddenBase (done 17 December 2026). It only
changes lit cells, so cells placed since are left as they are; B1F and B2F aren't laid out yet and aren't touched."""
import json
import os
import struct

from kit import ROOT

TS = os.path.join(ROOT, "data/tilesets/secondary/changu_base")
FIRST, PLATES, SHADE = 0x2B0, 0x200, 0x280
# (metatile, its quarters in shade: 0 1 over 2 3)
CELLS = [(PLATES, tuple(q for q in range(4) if n >> q & 1)) for n in range(1, 15)] + [
    (0x247, (0, 1, 2, 3)), (0x248, (0, 1, 2, 3)), (0x253, (0, 1, 2, 3)), (0x25D, (2,)), (0x26E, (2,)), (0x26F, (2,)), (0x273, (2,)),
    (0x275, (0, 1)), (0x278, (0, 1)), (0x27A, (0, 2)), (0x281, (2,)), (0x2A2, (2, 3)), (0x2A3, (2, 3)), (0x2A4, (2, 3))]


def append():
    meta, attr = (open(os.path.join(TS, f), "rb").read() for f in ("metatiles.bin", "metatile_attributes.bin"))
    assert len(attr) // 2 == FIRST - 512, "the pieces' list has grown: the shaded cells' ids would move"
    e = [list(struct.unpack_from("<8H", meta, i * 16)) for i in range(len(attr) // 2)]
    for m, qs in CELLS:
        c = e[m - 512][:]
        for q in qs:
            assert c[q] == e[PLATES - 512][q], (hex(m), q)
            c[q] = e[SHADE - 512][q]
        meta, attr = meta + struct.pack("<8H", *c), attr + attr[(m - 512) * 2:(m - 512) * 2 + 2]
    open(os.path.join(TS, "metatiles.bin"), "wb").write(meta), open(os.path.join(TS, "metatile_attributes.bin"), "wb").write(attr)
    print("base   %d shaded cells, 0x%X to 0x%X" % (len(CELLS), FIRST, FIRST + len(CELLS) - 1))


def lay():
    import base_depth_mock as M
    import tsio
    L = next(x for x in json.load(open(os.path.join(ROOT, "data/layouts/layouts.json")))["layouts"] if x.get("name") == "ChanguAirport_HiddenBase_Layout")
    path, w, h = os.path.join(ROOT, L["blockdata_filepath"]), L["width"], L["height"]
    v, pair, at, P = list(struct.unpack("<%dH" % (w * h), open(path, "rb").read())), tsio.Pair("primary/general", "secondary/changu_base"), {}, M.pieces()
    for n, ids in M.KIT.items():
        for j, r in enumerate(ids):
            for i, m in enumerate(r):
                at.setdefault(m, (n.split(" | ")[0], i, j))
    shade = {(x, y) for x in range(w * 2) for y in (4, 5)}                                   # the cell under the back wall
    for k, c in enumerate(v):
        n, i, j = at.get(c & 1023, ("plates", 0, 0))
        if (i, j) == (0, 0) and n != "plates" and not n.startswith(M.FLAT) and (P[n].w, P[n].h) != (16, 16):
            shade |= M.shadow(k % w, k // w, P[n].w // 16, P[n].h // 16)
    lit, ids, n = pair.meta(PLATES)[:4], {c: FIRST + i for i, c in enumerate(CELLS)} | {(PLATES, (0, 1, 2, 3)): SHADE}, 0
    for k, c in enumerate(v):
        e = pair.meta(c & 1023)
        qs = tuple(q for q in range(4) if (k % w * 2 + q % 2, k // w * 2 + q // 2) in shade and e[q] == lit[q]
                   and (not e[4 + q] & 1023 or any(0 in r for r in pair.tile(e[4 + q] & 1023))))
        if qs:
            v[k], n = c & 0xFC00 | ids[c & 1023, qs], n + 1
    open(path, "wb").write(struct.pack("<%dH" % len(v), *v))
    print(n, "cells shaded")


if __name__ == "__main__":
    lay()
