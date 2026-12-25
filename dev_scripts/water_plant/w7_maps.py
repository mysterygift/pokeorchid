"""W7's maps: each warehouse unit's map.json (people, pallets, warps, signs) and their map group, gMapGroup_MarlinCo.

usage, from the repo root: .venv/bin/python -B dev_scripts/water_plant/w7_maps.py [Unit2 ...]
Writes data/maps/IndustrialPark_<unit>/map.json: not after editing them in Porymap. The scripts are each map's scripts.pory, by hand."""
import json
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE]
import w7_units as U  # noqa: E402

ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
GROUP = "gMapGroup_MarlinCo"
FACE = {"up": "MOVEMENT_TYPE_FACE_UP", "down": "MOVEMENT_TYPE_FACE_DOWN", "left": "MOVEMENT_TYPE_FACE_LEFT", "right": "MOVEMENT_TYPE_FACE_RIGHT"}
N = "BG_EVENT_PLAYER_FACING_NORTH"
BUILT = set()                                                     # maps written so far; a warp to one not yet built goes back to the park


def built(name, fallback="MAP_INDUSTRIAL_PARK"):
    return name if name in BUILT or os.path.exists(os.path.join(ROOT, "data/maps", name.title().replace("_", "").replace("MapIndustrialParkUnit", "IndustrialPark_Unit"), "map.json")) else fallback


def obj(gfx, x, y, script="NULL", facing="down", local=None, trainer=None, sight=0, flag="0", movement=None):
    o = {}
    if local:
        o["local_id"] = local
    o.update({"graphics_id": gfx, "x": x, "y": y, "elevation": 3, "movement_type": movement or FACE[facing], "movement_range_x": 0,
              "movement_range_y": 0, "trainer_type": "TRAINER_TYPE_NORMAL" if trainer else "TRAINER_TYPE_NONE",
              "trainer_sight_or_berry_tree_id": str(sight), "script": script, "flag": flag})
    return o


def warp(x, y, dest, wid):
    return {"x": x, "y": y, "elevation": 3, "dest_map": dest, "dest_warp_id": str(wid)}


def sign(x, y, script, facing=N):
    return {"type": "sign", "x": x, "y": y, "elevation": 0, "player_facing_dir": facing, "script": script}


def header(name, layout, music="MUS_AQUA_MAGMA_HIDEOUT", flash=False):
    return {"id": "MAP_" + U.snake(name) if hasattr(U, "snake") else None, "name": name, "layout": layout, "music": music,
            "region_map_section": "MAPSEC_INDUSTRIAL_PARK", "requires_flash": flash, "weather": "WEATHER_NONE", "map_type": "MAP_TYPE_INDOOR",
            "allow_cycling": False, "allow_escaping": False, "allow_running": True, "show_map_name": False,
            "battle_scene": "MAP_BATTLE_SCENE_NORMAL", "connections": None}


def unit2():
    m = U.unit_2()
    s = "IndustrialPark_Unit2_EventScript_"
    objs = []
    for i, (g, x, y) in enumerate(t for t in m.things if t[0] == "OBJ_EVENT_GFX_PALLET"):
        objs.append(obj("OBJ_EVENT_GFX_MARLIN_PALLET", x, y, s + "Pallet", movement="MOVEMENT_TYPE_NONE"))
    objs.append(obj("OBJ_EVENT_GFX_FORKLIFT", 18, 13, facing="right"))
    sight = {"grunt_bay": (s + "GruntBay", 3), "grunt_office": (s + "GruntOffice", 2)}
    for who, gfx, x, y, facing, kind in m.people:
        objs.append(obj(gfx, x, y, sight[who][0], facing, trainer=kind == "trainer", sight=sight[who][1]))
    UNIT4 = built("MAP_INDUSTRIAL_PARK_UNIT4")
    warps = [warp(14, 19, "MAP_INDUSTRIAL_PARK", 0), warp(15, 19, "MAP_INDUSTRIAL_PARK", 1), warp(26, 1, UNIT4, 0)]
    bgs = [sign(25, 1, s + "Keypad"), sign(26, 1, s + "Keypad")] + [sign(x, 4, s + "Clipboard") for x in (26, 27, 28)]
    return "IndustrialPark_Unit2", objs, warps, bgs, {}


def unit4():
    m = U.unit_4()
    s = "IndustrialPark_Unit4_EventScript_"
    who = {"grunt_north": (s + "GruntNorth", 2), "grunt_south": (s + "GruntSouth", 2), "worker": (s + "Worker", 0)}
    objs = [obj(g, x, y, who[n][0], f, trainer=k == "trainer", sight=who[n][1]) for n, g, x, y, f, k in m.people]
    warps = [warp(2, 1, "MAP_INDUSTRIAL_PARK_UNIT2", 2), warp(24, 1, built("MAP_INDUSTRIAL_PARK_UNIT3"), 0)]
    bgs = [sign(23, 1, s + "Keypad"), sign(24, 1, s + "Keypad"), sign(6, 15, s + "Lever", "BG_EVENT_PLAYER_FACING_WEST"),
           sign(13, 6, s + "Crate", "BG_EVENT_PLAYER_FACING_ANY")]
    return "IndustrialPark_Unit4", objs, warps, bgs, {}


def unit3():
    m = U.unit_3()
    s = "IndustrialPark_Unit3_EventScript_"
    who = {"grunt_dark": (s + "GruntDark", 2), "grunt_mezz": (s + "GruntMezz", 2)}
    objs = [obj(g, x, y, who[n][0], f, trainer=k == "trainer", sight=who[n][1]) for n, g, x, y, f, k in m.people]
    unit1 = built("MAP_INDUSTRIAL_PARK_UNIT1")
    warps = [warp(12, 17, "MAP_INDUSTRIAL_PARK_UNIT4", 1), warp(13, 17, "MAP_INDUSTRIAL_PARK_UNIT4", 1),
             warp(1, 1, unit1, 2 if unit1 != "MAP_INDUSTRIAL_PARK" else 0), warp(2, 1, unit1, 3 if unit1 != "MAP_INDUSTRIAL_PARK" else 0)]
    bgs = [sign(x, 8, s + "Panel") for x, _ in m.panel]
    bgs += [sign(x, 1, s + "LiftUp") for x, _ in m.lift[0]]
    bgs += [sign(11, y, s + "LiftDown", "BG_EVENT_PLAYER_FACING_WEST") for _, y in m.lift_down[0]]
    bgs += [sign(x, 1, s + "Whiteboard") for x, _ in m.board]
    bgs += [sign(24, 7, s + "LadderTop", "BG_EVENT_PLAYER_FACING_SOUTH"), sign(24, 9, s + "LadderFoot")]
    bgs += [sign(x, 1, s + "Keypad") for x in (1, 2, 3)]
    return "IndustrialPark_Unit3", objs, warps, bgs, {}


def unit1():
    m = U.unit_1()
    s = "IndustrialPark_Unit1_EventScript_"
    who = {"grunt_floor": (s + "GruntFloor", 2), "grunt_way": (s + "GruntWay", 2)}
    objs = [obj(g, x, y, who[n][0], f, trainer=k == "trainer", sight=who[n][1]) for n, g, x, y, f, k in m.people]
    warps = [warp(4, 19, "MAP_INDUSTRIAL_PARK", 2), warp(5, 19, "MAP_INDUSTRIAL_PARK", 3),          # 0, 1: the front shutter
             warp(26, 1, "MAP_INDUSTRIAL_PARK_UNIT3", 2), warp(27, 1, "MAP_INDUSTRIAL_PARK_UNIT3", 3),  # 2, 3: from Unit 3
             warp(13, 1, "MAP_INDUSTRIAL_PARK_UNIT1_OFFICE", 0), warp(14, 1, "MAP_INDUSTRIAL_PARK_UNIT1_OFFICE", 1)]   # 4, 5: the office
    bgs = []
    for c, sq in m.panels.items():
        bgs += [sign(x, y, s + "Crane" + c) for x, y in sq]
    bgs += [sign(x, 19, s + "Front", "BG_EVENT_PLAYER_FACING_SOUTH") for x in (4, 5)]
    return "IndustrialPark_Unit1", objs, warps, bgs, {}


def office():
    m = U.office()
    s = "IndustrialPark_Unit1_Office_EventScript_"
    objs = [obj(g, x, y, s + "Foreman", f, trainer=True, sight=0) for n, g, x, y, f, k in m.people]
    warps = [warp(5, 8, "MAP_INDUSTRIAL_PARK_UNIT1", 4), warp(6, 8, "MAP_INDUSTRIAL_PARK_UNIT1", 5)]
    bgs = [sign(x, 4, s + "Papers") for x in (5, 6, 7)] + [sign(9, 1, s + "Switch")]
    return "IndustrialPark_Unit1_Office", objs, warps, bgs, {}


MAPS = {"Unit2": unit2, "Unit4": unit4, "Unit3": unit3, "Unit1": unit1, "Office": office}


def write(key):
    name, objs, warps, bgs, extra = MAPS[key]()
    d = os.path.join(ROOT, "data/maps", name)
    os.makedirs(d, exist_ok=True)
    snake = "".join("_" + c if c.isupper() and i and name[i - 1].islower() else c for i, c in enumerate(name)).upper()
    h = header(name, "LAYOUT_" + snake)
    h["id"] = "MAP_" + snake
    h.update(extra)
    h.update({"warp_events": warps, "coord_events": [], "bg_events": bgs, "object_events": objs})
    order = ["id", "name", "layout", "music", "region_map_section", "requires_flash", "weather", "map_type", "allow_cycling", "allow_escaping",
             "allow_running", "show_map_name", "battle_scene", "connections", "object_events", "warp_events", "coord_events", "bg_events"]
    open(os.path.join(d, "map.json"), "w").write(json.dumps({k: h[k] for k in order}, indent=2) + "\n")
    p = os.path.join(ROOT, "data/maps/map_groups.json")
    g = json.load(open(p))
    if GROUP not in g:
        g["group_order"].append(GROUP)
        g[GROUP] = []
    if name not in g[GROUP]:
        g[GROUP].append(name)
    open(p, "w").write(json.dumps(g, indent=2) + "\n")
    print(name, len(objs), "objects", len(warps), "warps", len(bgs), "signs")


if __name__ == "__main__":
    for k in sys.argv[1:] or MAPS:
        write(k)
