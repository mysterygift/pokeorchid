#!/usr/bin/env python3
"""Install the owner's pick for Mt. Drake West Face: V2 of drake_edge.py (Emerald's sand-patch edge in Tiksi sand, with
grass tufts). Five new metatiles go into blank ids 0x3D4-0x3D8 of gTileset_Tiksi (no map on the tileset uses them; above
0x2C0, so the copies of Tiksi's lower numbers in other tilesets are not involved), layer type COVERED, behaviour copied
from the cell each replaces. LAYOUT_MT_DRAKE_WEST_FACE's 9 cells are repointed, keeping collision and elevation. The
entries come from drake_edge.build(), the code that drew the sheet. Every other layout on gTileset_Tiksi is checked too.

    python install_drake.py            dry run; saves the reference renders in refs/
    python install_drake.py --write    writes once (guarded)
    python install_drake.py --check    renders the Tiksi layouts from disk and compares them with refs/
"""
import json, os, sys
import numpy as np
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import ts, inst, drake_edge as D

GUARD = json.load(open(os.path.join(HERE, "guard.json")))
WEST = "LAYOUT_MT_DRAKE_WEST_FACE"
IDS = [0x3D4, 0x3D5, 0x3D6, 0x3D7, 0x3D8]
TIKSI = [l["id"] for l in json.load(open(os.path.join(ts.ROOT, "data/layouts/layouts.json")))["layouts"]
         if l.get("secondary_tileset") == "gTileset_Tiksi"]
COVERED = 1 << 12


def pair():
    return ts.Pair(ts.Set("primary", "general_tiksi", tiles_from="general"), ts.Set("secondary", "tiksi"))


def disk():
    P = pair()
    return {lid[7:]: ts.render_map(P, ts.layout(lid)[0]) for lid in TIKSI}


def plans(check_only=False):
    p = inst.Plan("drake", "tiksi", GUARD["drake"])
    p.render = disk
    if check_only:
        return [p]
    P = pair(); grid, _ = ts.layout(WEST)
    for n in IDS:
        assert not any(P.meta(n)) and P.s.attrs[n - 512] == 0, "0x%X is not blank" % n
        assert all(not (ts.layout(l)[0] == n).any() for l in TIKSI), "0x%X is used" % n
    arts, st = D.build(P, "V2", grid)
    assert st["clashes"] == 0
    pieces = {}
    for cell, (shape, base, ents) in sorted(st["cells"].items()):
        key = (shape, base)
        if key not in pieces:
            pieces[key] = (IDS[len(pieces)], ents)
        else:
            assert [e and (e[0], e[1]) for e in ents] == [e and (e[0], e[1]) for e in pieces[key][1]], key
        n = pieces[key][0]
        p.cells.setdefault(WEST, {})[cell] = n
    for (shape, base), (n, ents) in pieces.items():
        p.metas[n] = ents
        p.attrs[n] = (P.s.attrs[base - 512] & 0x0FFF) | COVERED
        print("  0x%03X = %s edge on 0x%03X" % (n, shape, base))
    p.refs = disk()
    g2 = grid.astype(int).copy(); over = {}
    for k, (cell, a) in enumerate(arts.items()):
        g2[cell[1], cell[0]] = 5000 + k; over[5000 + k] = a
    p.refs[WEST[7:]] = ts.render_map(P, g2, override=over)
    return [p]


if __name__ == "__main__":
    inst.run(plans, sys.argv[1:])
