"""Add the route gatehouse (kit.json: checkpoint_ns, checkpoint_ew) and the guardhouse to Porymap's prefabs.

The guardhouse is drawn entirely from gTileset_General, so it has no secondary and shows on every General map. Put
the guard NPC in the open cell, bottom row middle.

Porymap's prefabs.json is git-ignored, so this is how to recreate the entries in another checkout. Entries with
the same name and tilesets are replaced, everything else in the file is kept. Cells the building leaves open
(null in kit.json) are left out, so stamping it keeps the ground already on the map. Reload the project in
Porymap afterwards: it only reads the file on opening, and writes its own copy back when you create a prefab.

usage: .venv/bin/python dev_scripts/station_gatehouse/prefabs.py [path/to/prefabs.json]
"""
import json, os, sys

HERE = os.path.dirname(os.path.abspath(__file__))
PREFABS = {"Route Gatehouse (N-S)": "checkpoint_ns", "Route Gatehouse (E-W)": "checkpoint_ew"}
PRIMARY, SECONDARIES = "gTileset_General", ("gTileset_TosaPort", "gTileset_TosaReserve")  # same ids in both

path = sys.argv[1] if len(sys.argv) > 1 else os.path.join(HERE, "..", "..", "prefabs.json")
kit = json.load(open(os.path.join(HERE, "kit.json")))
data = json.load(open(path)) if os.path.exists(path) else []
jobs = [(name, kit["tosa"][key], sec) for sec in SECONDARIES for name, key in PREFABS.items()]
jobs.append(("Guardhouse", kit["general"]["guardhouse"], ""))
for name, piece, secondary in jobs:
    w, h = piece["size"]
    entry = {"name": name, "width": w, "height": h, "primary_tileset": PRIMARY, "secondary_tileset": secondary,
             "metatiles": [{"x": x, "y": y, "metatile_id": v & 0x3FF, "collision": v >> 10 & 3, "elevation": v >> 12}
                           for y, row in enumerate(piece["rows"]) for x, v in enumerate(row) if v is not None]}
    same = [i for i, p in enumerate(data)
            if (p["name"], p["primary_tileset"], p["secondary_tileset"]) == (name, PRIMARY, secondary)]
    if same:
        data[same[0]] = entry
    else:
        data.append(entry)
    print(secondary or "any secondary", name, "%dx%d" % (w, h), len(entry["metatiles"]), "cells",
          "replaced" if same else "added")
json.dump(data, open(path, "w"), indent=2)
