#!/usr/bin/env python3
"""Install the owner's pick for Industrial Park Units 1 and 3: V2 of units.py (each prop on the room's own floor, a floor
shadow right and down, a lit top/left edge on the servers and sofa; Unit 3's servers 0x256/0x257/0x25A/0x25B included).
The metatiles change in place and keep their attributes; the packed entries come straight from units.run_unit(), the
code that drew the sheet. New tiles go only into slots no metatile uses (below 496; old tiles only the old art used count).

    python install_units.py            dry run: what would change; saves the reference renders in refs/
    python install_units.py --write    writes (once; refuses if the files changed since the mockup or if already installed)
    python install_units.py --check    renders both layouts from the files on disk and compares them with refs/
"""
import json, os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import ts, inst, units

GUARD = json.load(open(os.path.join(HERE, "guard.json")))


def disk(u):
    cfg = units.UNITS[u]
    pair = ts.Pair(ts.Set("primary", "general"), ts.Set("secondary", cfg["folder"]))
    grid, _ = ts.layout(cfg["layout"])
    return ts.render_map(pair, grid)


def plans(check_only=False):
    out = []
    for u, cfg in units.UNITS.items():
        p = inst.Plan("units%d" % u, cfg["folder"], GUARD["units%d" % u])
        p.render = lambda u=u: {"layout": disk(u)}
        if not check_only:
            pair, grid, over, st = units.run_unit(u, cfg)
            v2 = over["V2"]
            p.metas = {k[0]: v for k, v in v2.items() if isinstance(k, tuple)}
            p.refs = {"layout": ts.render_map(pair, grid, override={k: v for k, v in v2.items() if not isinstance(k, tuple)})}
        out.append(p)
    return out


if __name__ == "__main__":
    inst.run(plans, sys.argv[1:])
