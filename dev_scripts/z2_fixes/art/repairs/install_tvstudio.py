#!/usr/bin/env python3
"""Install the owner's pick for the Bura TV Studio 1F long table: V2 of tvstudio.py (left outline and white rim, front
edge like the desk beside it). Metatiles 0x219, 0x221 and 0x228 change in place and keep their attributes; the entries
come from tvstudio.packed(), the code that drew the sheet. 2F, 3F and the lift share the tileset and are checked too.

    python install_tvstudio.py            dry run; saves the reference renders in refs/
    python install_tvstudio.py --write    writes once (guarded)
    python install_tvstudio.py --check    renders the four layouts from disk and compares them with refs/
"""
import json, os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import ts, inst, tvstudio as T

GUARD = json.load(open(os.path.join(HERE, "guard.json")))
LAYOUTS = ["LAYOUT_BURA_CITY_TV_STUDIO_1F", "LAYOUT_BURA_CITY_TV_STUDIO_2F", "LAYOUT_BURA_CITY_TV_STUDIO_3F",
           "LAYOUT_BURA_CITY_TV_STUDIO_LIFT"]


def pair():
    return ts.Pair(ts.Set("primary", "building"), ts.Set("secondary", "tv_studio"))


def disk():
    P = pair()
    return {lid[7:]: ts.render_map(P, ts.layout(lid)[0]) for lid in LAYOUTS}


def plans(check_only=False):
    p = inst.Plan("tvstudio", "tv_studio", GUARD["tvstudio"])
    p.render = disk
    if not check_only:
        P = pair(); grid, _ = ts.layout(LAYOUTS[0])
        rgb, top = T.strip(P, grid)
        lib, over, ents_by, clashes = T.packed(P, grid, rgb, top, T.v2(rgb))
        assert clashes == 0
        p.metas = ents_by
        p.refs = disk()
        p.refs[LAYOUTS[0][7:]] = ts.render_map(P, grid, override=over)
    return [p]


if __name__ == "__main__":
    inst.run(plans, sys.argv[1:])
