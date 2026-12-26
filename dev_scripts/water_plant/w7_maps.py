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
    bgs += [sign(x, 3, s + "Files") for x in (1, 2, 3)]    # G8: the loan from Pak's bank, in the files
    return "IndustrialPark_Unit1_Office", objs, warps, bgs, {}


# ------------------------------------------------------------------ Matt's ship (w7_ship.py)
def ship(name, fallback=("MAP_WAVEBREAK_TOWN", 0)):
    """a ship map's id, or until it's built (the deck is phase C) somewhere to go instead: (map, warp)"""
    folder = "MattShip_" + name
    if os.path.exists(os.path.join(ROOT, "data/maps", folder, "map.json")) or folder in BUILT:
        return "MAP_MATT_SHIP_" + "".join("_" + c if c.isupper() and i else c for i, c in enumerate(name)).upper(), None
    return fallback


def to(name, wid):
    m, w = ship(name)
    return m, (wid if w is None else w)


def ship_header(h):
    h["region_map_section"] = "MAPSEC_ROUTE_312"
    return h


def hold():
    import w7_ship as S
    s = "MattShip_Hold_EventScript_"
    objs = [obj(g, x, y, s + "Crate", movement="MOVEMENT_TYPE_NONE") for g, x, y in S.hold_room().things]
    objs.append(obj("OBJ_EVENT_GFX_AQUA_MEMBER_M", 10, 6, s + "Grunt", "down", local="LOCALID_HOLD_GRUNT"))
    warps = [warp(14, 2, *to("Deck", 2)),                                  # 0: the ladder up to the forward hatch
             warp(15, 2, *to("Deck", 3)),                                  # 1: the stairs up to the aft deck, the short cut
             warp(7, 12, *to("PumpRoom", 0)), warp(8, 12, *to("PumpRoom", 0))]   # 2, 3: the grating, down to the pump room
    return "MattShip_Hold", objs, warps, [], {}


def pump():
    import w7_ship as S
    s = "MattShip_PumpRoom_EventScript_"
    objs = [obj("OBJ_EVENT_GFX_AQUA_MEMBER_M", 20, 3, s + "Grunt1", "down", trainer=True, sight=3),
            obj("OBJ_EVENT_GFX_AQUA_MEMBER_F", 31, 12, s + "Grunt2", "left", trainer=True, sight=3),
            obj("OBJ_EVENT_GFX_WORKER_M", 5, 15, s + "Crewman", "right")]
    warps = [warp(29, 19, *to("Hold", 2)), warp(30, 19, *to("Hold", 3)),    # 0, 1: the ladder up to the hold
             warp(12, 1, *to("EngineRoom", 0))]                            # 2: the watertight door
    bgs = [sign(x, y, s + "Wheel%d" % v, "BG_EVENT_PLAYER_FACING_ANY") for (x, y), v in sorted(S.WHEELS.items(), key=lambda q: q[1])]
    for (x, y) in S.WHEELS:                                                # a handwheel can be worked from any side
        pass
    bgs.append(sign(12, 1, s + "Door"))
    return "MattShip_PumpRoom", objs, warps, bgs, {}


def engine():
    import w7_ship as S
    s = "MattShip_EngineRoom_EventScript_"
    objs = [obj("OBJ_EVENT_GFX_AQUA_MEMBER_M", 12, 7, s + "Grunt", "left", trainer=True, sight=3),
            obj("OBJ_EVENT_GFX_WORKER_M", 19, 6, s + "Engineer", "left")]
    warps = [warp(10, 14, *to("PumpRoom", 2)), warp(11, 14, *to("PumpRoom", 2)),   # 0, 1: down to the pump room's watertight door
             warp(0, 9, *to("Passage", 0))]                                         # 2: the stairs up to the passage (its warp 0)
    bgs = []
    for n, (x, y) in S.ENGINE_GENERATORS.items():
        bgs += [sign(x + i, y, s + "Generator%d" % n) for i in range(4)]
    bgs += [sign(x, y, s + "Switchboard") for x, y in S.ENGINE_SWITCHBOARD]
    bgs.append(sign(0, 9, s + "Shutter", "BG_EVENT_PLAYER_FACING_WEST"))
    return "MattShip_EngineRoom", objs, warps, bgs, {}


def passage():
    import w7_ship as S
    s = "MattShip_Passage_EventScript_"
    objs = [obj("OBJ_EVENT_GFX_AQUA_MEMBER_F", 16, 6, s + "Grunt1", "down", trainer=True, sight=3),
            obj("OBJ_EVENT_GFX_AQUA_MEMBER_M", 12, 11, s + "Grunt2", "left", trainer=True, sight=4),
            obj("OBJ_EVENT_GFX_AQUA_MEMBER_M", 6, 10, s + "Packer", "up")]
    warps = [warp(*S.PASSAGE_DOWN, *to("EngineRoom", 2)),                 # 0: the Tidal's stairs, down to the engine room
             warp(*S.PASSAGE_OUT, *to("Deck", 1))]                         # 1: up to the tower's door, out onto the deck
    warps += [warp(x, y, *to("Cabins", 2 * i)) for i, (x, y) in enumerate(S.PASSAGE_CABINS)]   # 2 to 4: the three cabins
    warps.append(warp(*S.PASSAGE_CANTEEN, *to("Canteen", 0)))              # 5: the canteen
    bgs = [sign(*S.PASSAGE_DOWN, s + "StairsDown", "BG_EVENT_PLAYER_FACING_EAST"),
           sign(*S.PASSAGE_OUT, s + "TowerDoor", "BG_EVENT_PLAYER_FACING_WEST")]
    return "MattShip_Passage", objs, warps, bgs, {}


def cabins():
    import w7_ship as S
    s = "MattShip_Cabins_EventScript_"
    objs = [obj("OBJ_EVENT_GFX_AQUA_MEMBER_M", 3, 5, s + "Packer", "left"),
            obj("OBJ_EVENT_GFX_AQUA_MEMBER_F", 14, 5, s + "Grunt", "left")]
    warps = []
    for i, mats in enumerate(S.CABIN_MATS):
        warps += [warp(x, y, *to("Passage", 2 + i)) for x, y in mats]
    bx, by = S.CABIN_BUNK
    cx, cy = S.CABIN_CHART
    bgs = [sign(bx, by, s + "Bunk", "BG_EVENT_PLAYER_FACING_ANY"), sign(bx, by + 1, s + "Bunk", "BG_EVENT_PLAYER_FACING_ANY")]
    bgs += [sign(cx + i, cy + j, s + "Chart", "BG_EVENT_PLAYER_FACING_ANY") for i in (0, 1) for j in (0, 1)]
    return "MattShip_Cabins", objs, warps, bgs, {}


def canteen():
    import w7_ship as S
    s = "MattShip_Canteen_EventScript_"
    objs = [obj("OBJ_EVENT_GFX_COOK", 5, 3, s + "Cook", "down"),
            obj("OBJ_EVENT_GFX_AQUA_MEMBER_M", 3, 7, s + "Grunt1", "right", trainer=True, sight=1),
            obj("OBJ_EVENT_GFX_AQUA_MEMBER_F", 14, 8, s + "Grunt2", "left", trainer=True, sight=1)]
    warps = [warp(x, y, *to("Passage", 5)) for x, y in S.CANTEEN_MAT]       # 0, 1: out to the passage
    warps.append(warp(*S.CANTEEN_BACK, *to("Bridge", 0)))                  # 2: the doorway at the back, the stairs up to the bridge
    bgs = [sign(x, 5, s + "Cook", "BG_EVENT_PLAYER_FACING_NORTH") for x in (4, 5, 6)]     # over the counter
    bgs.append(sign(*S.CANTEEN_BACK, s + "BackDoor", "BG_EVENT_PLAYER_FACING_NORTH"))
    return "MattShip_Canteen", objs, warps, bgs, {}


def bridge():
    import w7_ship as S
    s = "MattShip_Bridge_EventScript_"
    objs = [obj("OBJ_EVENT_GFX_AQUA_MEMBER_M", 6, 8, s + "FirstMate", "right", trainer=True, sight=5),
            obj("OBJ_EVENT_GFX_MATT", 13, 4, s + "Matt", "up", local="LOCALID_BRIDGE_MATT", flag="FLAG_HIDE_MATT_SHIP_MATT")]
    warps = [warp(x, y, *to("Canteen", 2)) for x, y in S.BRIDGE_MAT]         # 0, 1: down the stairs to the canteen
    bgs = [sign(x, y, s + "Wheel", "BG_EVENT_PLAYER_FACING_ANY") for x in (9, 10) for y in (3, 4)]
    bgs += [sign(x, 3, s + "Console") for x in (12, 14)]                                  # the ones with floor in front (Matt stands at 13)
    bgs += [sign(x, y, s + "Chart", "BG_EVENT_PLAYER_FACING_ANY") for x, y in ((2, 5), (5, 5), (2, 6), (3, 6), (4, 6), (5, 6))]
    return "MattShip_Bridge", objs, warps, bgs, {}


def deck():
    import w7_deck as D
    s = "MattShip_Deck_EventScript_"
    roof = obj("OBJ_EVENT_GFX_AQUA_MEMBER_F", *D.ROOF_GRUNT, s + "StacksGrunt", "down", trainer=True, sight=3)
    roof["elevation"] = D.ROOF
    objs = [obj("OBJ_EVENT_GFX_AQUA_MEMBER_M", *D.WATCH, s + "WatchGrunt", "left", trainer=True, sight=3), roof,
            obj("OBJ_EVENT_GFX_AQUA_MEMBER_M", *D.NUDGE, s + "CraneHand", "down")]
    warps = [warp(*D.ARRIVE, "MAP_ROUTE312_ANCHORAGE", 0),                    # 0: the ship's ladder, down to the anchorage's landing
             warp(*D.TOWER_DOOR, *to("Passage", 1)),                         # 1: the tower's door, into the passage
             warp(*D.HATCH, *to("Hold", 0)),                                 # 2: the forward hatch, down to the hold
             warp(*D.SHORTCUT, *to("Hold", 1))]                              # 3: the hatch at the stern, the hold's short cut
    S = "BG_EVENT_PLAYER_FACING_SOUTH"
    bgs = [sign(*D.CRANES[1][1][0], s + "Crane1", S)] + [sign(*q, s + "Crane2", S) for q in D.CRANES[2][1]]
    bgs += [sign(*q, s + "Gate", "BG_EVENT_PLAYER_FACING_ANY") for q in D.GATE]
    bgs.append(sign(*D.TOWER_DOOR, s + "TowerDoor"))
    extra = {"map_type": "MAP_TYPE_ROUTE", "weather": "WEATHER_RAIN", "music": "MUS_AQUA_MAGMA_HIDEOUT"}
    return "MattShip_Deck", objs, warps, bgs, extra


def anchorage():
    import w7_cove as C
    warps = [warp(*C.LANDING, "MAP_MATT_SHIP_DECK", 0)]                       # 0: the landing, up the ship's ladder to the deck
    extra = {"map_type": "MAP_TYPE_OCEAN_ROUTE", "weather": "WEATHER_RAIN", "music": "MUS_SURF", "region_map_section": "MAPSEC_ROUTE_312",
             "allow_cycling": False, "connections": [{"map": "MAP_ROUTE312", "offset": C.JOIN, "direction": "right"}]}
    return C.NAME, [], warps, [], extra


MAPS = {"Unit2": unit2, "Unit4": unit4, "Unit3": unit3, "Unit1": unit1, "Office": office,
        "Hold": hold, "PumpRoom": pump, "EngineRoom": engine, "Passage": passage, "Cabins": cabins, "Canteen": canteen, "Bridge": bridge,
        "Deck": deck, "Anchorage": anchorage}
SHIP = {"Hold", "PumpRoom", "EngineRoom", "Passage", "Cabins", "Canteen", "Bridge", "Deck"}


def write(key):
    name, objs, warps, bgs, extra = MAPS[key]()
    d = os.path.join(ROOT, "data/maps", name)
    os.makedirs(d, exist_ok=True)
    snake = "".join("_" + c if c.isupper() and i and name[i - 1].islower() else c for i, c in enumerate(name)).upper()
    h = header(name, "LAYOUT_" + snake)
    h["id"] = "MAP_" + snake
    h.update(extra)
    if key in SHIP:
        ship_header(h)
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
    keys = sys.argv[1:] or list(MAPS)
    BUILT.update("MattShip_" + k for k in keys if k in SHIP)
    for k in keys:
        write(k)
