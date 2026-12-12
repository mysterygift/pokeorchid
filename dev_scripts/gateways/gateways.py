#!/usr/bin/env python3
"""Placeholder gateway maps (gMapGroup_Gateways), one for every map connection between a town or city and a route.

Reads the connections out of data/maps/*/map.json, so run it again after adding one: only gateways that don't exist
yet are made, at the end of the group, and maps you have edited are never touched. TOWN / CITY against anything
else counts; town-town connections (Changu City - Changu Airport) and route-route ones don't.

Every gateway shares one of two layouts (tileset.py): Gateway_NorthSouth or Gateway_EastWest.
In each map:
  warp 0   the exit to the town, warp 1 the exit to the route, on the side each really lies
  NPC      attendant behind the counter (shared script, data/scripts/gateways.pory)

Not done here: nothing outside leads in yet. Put a gatehouse on the outdoor map, give its door a warp to the
gateway (dest warp 0 on the town side, 1 on the route side), then set the gateway's dest_warp_id to that door.
Until then both exits use dest_warp_id 0: the town's first door, or the middle of a route that has no warps.

usage: python3 dev_scripts/gateways/gateways.py
"""
import json
import os
import re

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
P = lambda *p: os.path.join(ROOT, *p)
GROUP = "gMapGroup_Gateways"
TOWNS = ("MAP_TYPE_TOWN", "MAP_TYPE_CITY")
OPPOSITE = {"up": "down", "down": "up", "left": "right", "right": "left"}
COMPASS = {"up": "North", "down": "South", "left": "West", "right": "East"}   # for the printout
EXITS = {"up": (4, 1), "down": (4, 9), "left": (1, 5), "right": (11, 5)}
LAYOUTS = {     # name, size, attendant (x, y, facing)
    "NorthSouth": ("LAYOUT_GATEWAY_NORTH_SOUTH", 9, 10, (1, 5, "RIGHT")),
    "EastWest": ("LAYOUT_GATEWAY_EAST_WEST", 13, 9, (6, 2, "DOWN")),
}


def load(path):
    return json.load(open(path, encoding="utf-8"))


def save(path, data):
    with open(path, "w", encoding="utf-8") as f:
        f.write(json.dumps(data, indent=2, ensure_ascii=False) + "\n")


def gateway_name(town, route):
    if route.startswith(town + "_"):                        # OneIsland + OneIsland_KindleRoad
        route = route[len(town) + 1:]
    return "%s_%s_Gateway" % (town, route)


def constant(name):
    return "MAP_" + re.sub(r"(?<=[a-z0-9])(?=[A-Z])", "_", name).upper()


def connections(groups):
    """(town, route, direction of the route from the town), in map group order"""
    maps = {m: load(P("data/maps", m, "map.json")) for g in groups["group_order"] if g != GROUP for m in groups[g]}
    by_id = {d["id"]: m for m, d in maps.items()}
    found = []
    for m, d in maps.items():
        for c in d.get("connections") or []:
            o = by_id.get(c["map"])
            if o is None or c["direction"] not in OPPOSITE:
                continue
            a, b = d["map_type"] in TOWNS, maps[o]["map_type"] in TOWNS
            if a != b:
                edge = (m, o, c["direction"]) if a else (o, m, OPPOSITE[c["direction"]])
                if edge not in found:
                    found.append(edge)
    order = list(maps)
    found.sort(key=lambda e: (order.index(e[0]), list(OPPOSITE).index(e[2])))
    return maps, found


def build(name, town, route, direction):
    """map.json and scripts.pory; town / route are the two maps' map.json"""
    layout, _, _, (nx, ny, facing) = LAYOUTS["NorthSouth" if direction in ("up", "down") else "EastWest"]
    warps = [(OPPOSITE[direction], town), (direction, route)]
    data = {
        "id": constant(name), "name": name, "layout": layout,
        "music": town["music"],
        "region_map_section": route["region_map_section"],
        "requires_flash": False, "weather": "WEATHER_NONE", "map_type": "MAP_TYPE_INDOOR",
        "allow_cycling": True, "allow_escaping": False, "allow_running": True, "show_map_name": False,
        "battle_scene": "MAP_BATTLE_SCENE_NORMAL", "connections": None,
        "object_events": [{
            "graphics_id": "OBJ_EVENT_GFX_LINK_RECEPTIONIST", "x": nx, "y": ny, "elevation": 3,
            "movement_type": "MOVEMENT_TYPE_FACE_" + facing, "movement_range_x": 0, "movement_range_y": 0,
            "trainer_type": "TRAINER_TYPE_NONE", "trainer_sight_or_berry_tree_id": "0",
            "script": "Gateway_EventScript_Attendant", "flag": "0"}],
        "warp_events": [{"x": EXITS[side][0], "y": EXITS[side][1], "elevation": 3,
                         "dest_map": d["id"], "dest_warp_id": "0"} for side, d in warps],
        "coord_events": [],
        "bg_events": [],
    }
    if "region" in route:                                   # last, where Porymap writes it
        data["region"] = route["region"]
    script = "mapscripts %s_MapScripts {}\n" % name
    return data, script


def main():
    groups = load(P("data/maps/map_groups.json"))

    path = P("data/layouts/layouts.json")
    layouts = load(path)
    missing = [k for k, v in LAYOUTS.items() if not any(l.get("id") == v[0] for l in layouts["layouts"])]
    for key in missing:
        folder = "data/layouts/Gateway_%s/" % key
        layouts["layouts"].append({
            "id": LAYOUTS[key][0], "name": "Gateway_%s_Layout" % key, "width": LAYOUTS[key][1], "height": LAYOUTS[key][2],
            "primary_tileset": "gTileset_Building", "secondary_tileset": "gTileset_Gateway",
            "border_filepath": folder + "border.bin", "blockdata_filepath": folder + "map.bin",
            "layout_version": "emerald"})
    if missing:
        save(path, layouts)

    maps, found = connections(groups)
    ids = {d["id"] for d in maps.values()}
    if GROUP not in groups:
        groups["group_order"].append(GROUP)
        groups[GROUP] = []
    made = []
    for town, route, direction in found:
        name = gateway_name(town, route)
        if name in groups[GROUP]:
            continue
        assert name not in made and constant(name) not in ids, name
        data, script = build(name, maps[town], maps[route], direction)
        os.makedirs(P("data/maps", name), exist_ok=True)
        save(P("data/maps", name, "map.json"), data)
        open(P("data/maps", name, "scripts.pory"), "w").write(script)
        made.append(name)
        print("%-5s %s" % (COMPASS[direction], name))
    groups[GROUP] += made
    if made:
        save(P("data/maps/map_groups.json"), groups)
        path = P("data/event_scripts.s")
        text = open(path, encoding="utf-8").read().rstrip("\n") + "\n"
        shared = '\t.include "data/scripts/gateways.inc"\n'
        text += "" if shared in text else shared
        text += "".join('\t.include "data/maps/%s/scripts.inc"\n' % m for m in made)
        open(path, "w", encoding="utf-8").write(text)
    print("%d connections, %d gateways made" % (len(found), len(made)))


if __name__ == "__main__":
    main()
