"""Moves the Night Safari trails' people, items, signs and warps to their places on the redrawn maps, and the Gate's tram to
the new stops. Run after install.py --write; safe to run again (it only sets coordinates, found by script, flag or warp).

    .venv/bin/python -B dev_scripts/night_safari/install_events.py            # check: every place reachable, nothing on a wall
    .venv/bin/python -B dev_scripts/night_safari/install_events.py --write

Never rerun after the maps have been edited in Porymap: it would put people back on these cells.
"""
import json
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import art_v2  # noqa: E402
import maps  # noqa: E402
import ns  # noqa: E402

ROOT = ns.ROOT
DIRS = {"Plaza": "NightSafari_Plaza", "Riverbank": "NightSafari_RiverbankTrail", "Rainforest": "NightSafari_RainforestTrail",
        "Grassland": "NightSafari_GrasslandTrail", "Ridge": "NightSafari_RidgeTrail"}

# objects by script (and graphics, where two share a script); berry trees in the order they appear
OBJECTS = {
    "Plaza": {"NightSafari_Plaza_EventScript_Gardener": (27, 6), "NightSafari_Plaza_EventScript_NightRanger": (25, 17),
              "NightSafari_Plaza_EventScript_Person1": (25, 17), "NightSafari_Plaza_EventScript_Person2": (23, 8),
              "NightSafari_Plaza_EventScript_Person3": (19, 15), "NightSafari_Plaza_EventScript_Person4": (7, 4),
              "BerryTreeScript": [(24, 5), (26, 5)]},
    "Riverbank": {"NightSafari_RiverbankTrail_EventScript_Person1": (21, 24),
                  "NightSafari_RiverbankTrail_EventScript_Person2": (31, 28),
                  "NightSafari_RiverbankTrail_EventScript_Person3": (40, 18),
                  "FLAG_ITEM_NIGHT_SAFARI_LUMINOUS_MOSS": (4, 3), "BerryTreeScript": [(39, 20), (41, 20)]},
    "Rainforest": {"NightSafari_RainforestTrail_EventScript_Person1": (8, 18),
                   "NightSafari_RainforestTrail_EventScript_Person2": (40, 20),
                   "NightSafari_RainforestTrail_EventScript_Person3": (28, 17),
                   "FLAG_ITEM_NIGHT_SAFARI_BIG_MUSHROOM": (36, 7), "BerryTreeScript": [(15, 18)]},
    "Grassland": {"NightSafari_GrasslandTrail_EventScript_Person1": (13, 9),
                  "NightSafari_GrasslandTrail_EventScript_Person2": (24, 14),
                  "NightSafari_GrasslandTrail_EventScript_Person3": (18, 25),
                  "FLAG_ITEM_NIGHT_SAFARI_MOON_STONE": (3, 26), "BerryTreeScript": [(7, 25)]},
    "Ridge": {"NightSafari_RidgeTrail_EventScript_Person1": (13, 18), "NightSafari_RidgeTrail_EventScript_Person2": (22, 31),
              "NightSafari_RidgeTrail_EventScript_Person3": (38, 18), "FLAG_ITEM_NIGHT_SAFARI_DUSK_STONE": (39, 7),
              "NightSafari_RidgeTrail_EventScript_Trader": (8, 5)},
}
# signs by script (a list where one script has two cells), hidden items by flag
BG = {
    "Plaza": {"NightSafari_Plaza_EventScript_PlazaBoard": [(20, 9), (21, 9)], "NightSafari_Plaza_EventScript_PlazaWest": (2, 11),
              "NightSafari_Plaza_EventScript_PlazaNorth": (19, 3), "NightSafari_Plaza_EventScript_PlazaEast": (34, 11)},
    "Riverbank": {"FLAG_HIDDEN_ITEM_NIGHT_SAFARI_STARDUST": (38, 30), "NightSafari_RiverbankTrail_EventScript_Sign": (34, 16)},
    "Rainforest": {"FLAG_HIDDEN_ITEM_NIGHT_SAFARI_TINY_MUSHROOM": (3, 20), "NightSafari_RainforestTrail_EventScript_Sign": (14, 23)},
    "Grassland": {"FLAG_HIDDEN_ITEM_NIGHT_SAFARI_HONEY": (45, 22), "NightSafari_GrasslandTrail_EventScript_Sign": (3, 19)},
    "Ridge": {"FLAG_HIDDEN_ITEM_NIGHT_SAFARI_STAR_PIECE": (20, 10), "NightSafari_RidgeTrail_EventScript_Sign": (5, 25)},
}
FEEDER = "NightSafari_EventScript_Feeder"
WARPS = {"Plaza": {"MAP_NIGHT_SAFARI_GATE": (17, 21), "MAP_NIGHT_SAFARI_REST_HOUSE": (5, 20)}}
TRAM = {"MAP_NIGHT_SAFARI_RIVERBANK_TRAIL": (37, 19), "MAP_NIGHT_SAFARI_RAINFOREST_TRAIL": (21, 25),
        "MAP_NIGHT_SAFARI_GRASSLAND_TRAIL": (6, 19), "MAP_NIGHT_SAFARI_RIDGE_TRAIL": (4, 28)}


def check(name, b, places):
    """people and items stand on open ground reachable from the map's way in; signs and hidden things are read from beside"""
    c = b.cells()
    r = ns.reach(c, b.starts[0], b)
    bad = []
    for kind, (x, y) in places:
        if kind == "obj" and (c[y][x][1] == ns.BLOCK or (x, y) not in r):
            bad.append((kind, x, y))
        if kind == "bg" and not any((x + i, y + j) in r for i, j in ((0, 1), (0, -1), (1, 0), (-1, 0))):
            bad.append((kind, x, y))
    return bad


def main():
    write = "--write" in sys.argv
    art_v2.chosen()
    ok = True
    for name, d in DIRS.items():
        b = maps.MAPS[name]()
        path = os.path.join(ROOT, "data", "maps", d, "map.json")
        j = json.load(open(path))
        places = []
        berries = list(OBJECTS[name].get("BerryTreeScript", []))
        for o in j["object_events"]:
            key = o["script"] if o["script"] != "Common_EventScript_FindItem" else o["flag"]
            if key == "BerryTreeScript":
                o["x"], o["y"] = berries.pop(0)
            elif key in OBJECTS[name]:
                o["x"], o["y"] = OBJECTS[name][key]
            elif name != "Rainforest" or "Lookout" not in key and "GapRanger" not in key:
                print("  %s: no place for %s" % (name, key)); ok = False
                continue
            places.append(("obj", (o["x"], o["y"])))
        bgs = []
        for e in j["bg_events"]:
            key = e.get("script") or e.get("flag")
            if key == FEEDER:
                bgs.append(e)
                continue
            at = BG[name].get(key)
            if at is None:
                print("  %s: no place for %s" % (name, key)); ok = False
                bgs.append(e)
                continue
            for k, (x, y) in enumerate(at if isinstance(at, list) else [at]):
                if any(f.get("script") == key and (f["x"], f["y"]) == (x, y) for f in bgs):
                    continue
                f = dict(e) if k else e
                f["x"], f["y"] = x, y
                bgs.append(f)
                places.append(("bg", (x, y)))
        bgs = [e for e in bgs if e.get("script") != FEEDER]
        for x, y in getattr(b, "feeders", []):
            bgs.append({"type": "sign", "x": x, "y": y, "elevation": 0, "player_facing_dir": "BG_EVENT_PLAYER_FACING_ANY",
                        "script": FEEDER})
            places.append(("bg", (x, y)))
        j["bg_events"] = bgs
        for w in j["warp_events"]:
            if w["dest_map"] in WARPS.get(name, {}):
                w["x"], w["y"] = WARPS[name][w["dest_map"]]
                places.append(("obj", (w["x"], w["y"])))
        bad = check(name, b, places)
        print("%-10s %d places, unreachable or on a wall: %s" % (name, len(places), bad))
        ok &= not bad
        if write:
            open(path, "w").write(json.dumps(j, indent=2, ensure_ascii=False) + "\n")
    gate = os.path.join(ROOT, "data", "maps", "NightSafari_Gate", "scripts.pory")
    s = open(gate).read()
    for m, (x, y) in TRAM.items():
        s, n = re.subn(r"warp\(%s, \d+, \d+\)" % m, "warp(%s, %d, %d)" % (m, x, y), s)
        ok &= n == 1
    if write:
        open(gate, "w").write(s)
    print("all placed" if ok else "SOMETHING IS WRONG")


if __name__ == "__main__":
    main()
