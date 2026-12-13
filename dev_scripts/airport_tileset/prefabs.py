"""Add gTileset_ChanguAirport's multi-tile pieces to Porymap's prefabs: everything in kit.json worth stamping whole,
and the buildings it shares with TosaPort and Slateport.

Entries with the same name and tileset are replaced, the rest of prefabs.json is kept. Run it after build.py, then
reopen the project in Porymap: it reads the file only on opening, and writes its own copy when you make a prefab.

usage: .venv/bin/python dev_scripts/airport_tileset/prefabs.py [path/to/prefabs.json]
"""
import json, os, sys

HERE = os.path.dirname(os.path.abspath(__file__))
SECONDARY = "gTileset_ChanguAirport"
SKIP = ("wall and floors", "numbers", "lines", "signs", "lights", "crates", "concrete", "fence", "luggage", "baggage belt", "corners")
OUTSIDE = ("control tower", "runway", "tarmac", "helipad", "windsock", "belt truck", "cone and barrier")
BUILDINGS = {  # map.bin values; None = ground left alone
    "Warehouse": ["3290 3291 3291 3291 3291 3292", "698 699 699 699 699 69A", "6A0 6A1 6A1 6A1 6A1 6A2",
                  "6A8 6A9 6A9 6A9 6A9 6AA", "6B0 6B1 6B1 6B1 6B1 6B2"],
    "Station": ["60B 61C 61C 61C 61C 61C 624 626 -", "628 629 62A 62C 629 62A 62C 62D 626",
                "628 62C 62C 62C 62C 62C 62C 62C 632", "633 637 637 637 637 637 63A 63B 660",
                "661 662 663 664 66B 66C 670 671 672", "673 674 675 276 277 276 678 679 67A"],
    "House": ["32C0 32C1 32C1 32C1 32C1 32C2", "6C8 6C9 6C9 6C9 6C9 6CA", "6D0 6CB 6D4 6D1 6CB 6D2",
              "420 414 6DC 64D 414 422"],
    "Shipyard": ["3290 3293 3291 3291 3291 3291 3293 3292", "698 69B 699 699 699 699 69B 69A",
                 "700 701 701 701 701 701 701 702", "700 701 701 701 701 701 701 702",
                 "6A0 6A1 6A1 6A1 6AB 6A1 6AB 6A2", "6A8 6A9 32AC 6A9 6A9 6A9 6A9 6AA",
                 "6B0 6B1 2B4 6B1 6B1 6B1 6B1 6B2"],
}

path = sys.argv[1] if len(sys.argv) > 1 else os.path.join(HERE, "..", "..", "prefabs.json")
kit = json.load(open(os.path.join(HERE, "kit.json")))
orchard = json.load(open(os.path.join(HERE, "../orchard_avenue/terminal_kit.json")))
BUILDINGS["Orchard Avenue"] = [" ".join("%X" % (i | (0x3000 if i == 0x3AA else 0x400)) for i in r) for r in orchard]
jobs = [(n, "gTileset_General", [[None if v == "-" else int(v, 16) for v in r.split()] for r in rows])
        for n, rows in BUILDINGS.items()]
for n, rows in kit.items():
    if not any(s in n for s in SKIP):
        jobs.append(("Airport: " + n, "gTileset_General" if n.startswith(OUTSIDE) else "", rows))
data = json.load(open(path))
data = [p for p in data if (p["name"], p["secondary_tileset"]) != ("Cold Storage", SECONDARY)]       # gone from here
for name, primary, rows in jobs:
    entry = {"name": name, "width": max(map(len, rows)), "height": len(rows), "primary_tileset": primary,
             "secondary_tileset": SECONDARY,
             "metatiles": [{"x": x, "y": y, "metatile_id": v & 0x3FF, "collision": v >> 10 & 3, "elevation": v >> 12}
                           for y, row in enumerate(rows) for x, v in enumerate(row) if v is not None]}
    same = [i for i, p in enumerate(data) if (p["name"], p["secondary_tileset"]) == (name, SECONDARY)]
    if same:
        data[same[0]] = entry
    else:
        data.append(entry)
json.dump(data, open(path, "w"), indent=2)
print(len(jobs), "prefabs for", SECONDARY)
