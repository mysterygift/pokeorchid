"""G13: puts the story's people and events into the maps, and makes the Heart (no new art: the Heart is the chambers'
own metatiles, see heart.py). Run once; it refuses to run twice. After Porymap edits to these maps, edit by hand.

    .venv/bin/python -B dev_scripts/g13_unown/install_maps.py [--write]

  * every Seven Island chamber: a Cynthia (FLAG_TEMP_12) and the map scripts that light and wake it
  * Viapois: warp 1 and a step trigger on the middle eye slab (11, 7), down to the Heart
  * Tanoby Ruins outside: the research team's researcher (FLAG_TEMP_12) and Cynthia by Monean's door (FLAG_TEMP_13)
  * the Heart: a new map at the end of gMapGroup_Sevii, its layout, the ring of eight Unown, Cynthia and the Key
"""
import json
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import heart as H      # noqa: E402

ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
WRITE = "--write" in sys.argv
CHAMBERS = ["Monean", "Liptoo", "Weepth", "Dilford", "Scufib", "Rixy", "Viapois"]
HEART = "SevenIsland_TanobyRuins_Heart"
RING_LETTERS = ["UNOWN", "UNOWN_L", "UNOWN_P", "UNOWN_H", "UNOWN_K", "UNOWN_E", "UNOWN_Y", "UNOWN_EXCLAMATION"]
LEGS = ["RRD", "RDD", "DDL", "DLL", "LLU", "LUU", "UUR", "URR"]   # ring leg k: RING[k] -> RING[k + 1]
STEP = {"R": "walk_right", "L": "walk_left", "U": "walk_up", "D": "walk_down"}

changed = {}


def path(*p):
    return os.path.join(ROOT, *p)


def load(p):
    return json.load(open(path(p)))


def put_json(p, obj):
    changed[p] = json.dumps(obj, indent=2, ensure_ascii=False) + "\n"


def put_text(p, text):
    changed[p] = text


def obj(local_id, gfx, x, y, script, flag, move="MOVEMENT_TYPE_FACE_DOWN", elev=3):
    return {"local_id": local_id, "graphics_id": gfx, "x": x, "y": y, "elevation": elev, "movement_type": move,
            "movement_range_x": 0, "movement_range_y": 0, "trainer_type": "TRAINER_TYPE_NONE",
            "trainer_sight_or_berry_tree_id": "0", "script": script, "flag": flag}


# ------------------------------------------------------------------ the chambers
for ch in CHAMBERS:
    name = f"SevenIsland_TanobyRuins_{ch}Chamber"
    mj = load(f"data/maps/{name}/map.json")
    if any(o.get("graphics_id") == "OBJ_EVENT_GFX_CYNTHIA" for o in mj["object_events"]):
        raise SystemExit(f"{name} already has Cynthia: this has been run")
    lid = f"LOCALID_{ch.upper()}_CYNTHIA"
    mj["object_events"].append(obj(lid, "OBJ_EVENT_GFX_CYNTHIA", 13, 14, f"{name}_EventScript_Cynthia", "FLAG_TEMP_12",
                                   "MOVEMENT_TYPE_FACE_LEFT"))
    if ch == "Viapois":
        mj["warp_events"].append({"x": 11, "y": 7, "elevation": 0, "dest_map": "MAP_SEVEN_ISLAND_TANOBY_RUINS_HEART",
                                  "dest_warp_id": "0"})
        mj["coord_events"].append({"type": "trigger", "x": 11, "y": 7, "elevation": 0, "var": "VAR_TEMP_1",
                                   "var_value": "0", "script": f"{name}_EventScript_WayDown"})
    put_json(f"data/maps/{name}/map.json", mj)

    pory = open(path(f"data/maps/{name}/scripts.pory")).read()
    head, rest = pory.split("\n", 1)
    if ch == "Viapois":
        old = rest[:rest.index("}\n}\n") + 4]
        assert "MAP_SCRIPT_ON_TRANSITION" in old, old
        rest = rest[len(old):]
        transition = """        if (var(VAR_SEVII_SEVEN) != SEVII_SEVEN_RUINS) {
            setflag(FLAG_TEMP_11)
        }
        call(UnownStory_EventScript_ChamberTransition)"""
    else:
        assert head.rstrip().endswith("{}"), head
        transition = "        call(UnownStory_EventScript_ChamberTransition)"
    new_head = f"""// G13: once Cynthia has come, a niche lights for each of this chamber's letters the player owns, and the chamber wakes
// when they own them all (src/tanoby_delta.c, data/scripts/unown_story.pory).
mapscripts {name}_MapScripts {{
    MAP_SCRIPT_ON_LOAD {{
        special(Tanoby_DrawChamber)
    }}
    MAP_SCRIPT_ON_TRANSITION {{
{transition}
    }}
    MAP_SCRIPT_ON_RESUME {{
        call(UnownStory_EventScript_ChamberResume)
    }}
    MAP_SCRIPT_ON_FRAME_TABLE [
        VAR_TEMP_1, 1: {name}_EventScript_Wake
    ]
}}
"""
    extra = f"""
script {name}_EventScript_Wake {{
    setvar(VAR_0x8004, {lid})
    setvar(VAR_0x8006, {"TRUE" if ch == "Viapois" else "FALSE"})
    goto(UnownStory_EventScript_Wake)
}}

script {name}_EventScript_Cynthia {{
    setvar(VAR_0x8004, {lid})
    goto(UnownStory_EventScript_ChamberCynthia)
}}
"""
    if ch == "Viapois":
        extra += f"""
// The middle eye slab has sunk once all seven are awake (Tanoby_DrawChamber): the steps go down to the Heart
script {name}_EventScript_WayDown {{
    special(Tanoby_CountAwake)
    if (var(VAR_RESULT) == 7) {{
        warp(MAP_SEVEN_ISLAND_TANOBY_RUINS_HEART, 0)
    }}
}}
"""
    put_text(f"data/maps/{name}/scripts.pory", new_head + "\n" + rest.lstrip("\n") + extra)

# ------------------------------------------------------------------ outside
name = "SevenIsland_TanobyRuins"
mj = load(f"data/maps/{name}/map.json")
mj["object_events"].append(obj("LOCALID_TANOBY_RESEARCHER", "OBJ_EVENT_GFX_SCIENTIST_1", 117, 14,
                               "UnownStory_EventScript_Researcher", "FLAG_TEMP_12", "MOVEMENT_TYPE_FACE_RIGHT"))
mj["object_events"].append(obj("LOCALID_TANOBY_CYNTHIA", "OBJ_EVENT_GFX_CYNTHIA", 119, 12,
                               "UnownStory_EventScript_RuinsCynthia", "FLAG_TEMP_13", "MOVEMENT_TYPE_FACE_RIGHT"))
for o in mj["object_events"][-2:]:
    o["elevation"] = 3
put_json(f"data/maps/{name}/map.json", mj)
pory = open(path(f"data/maps/{name}/scripts.pory")).read()
assert pory.startswith("mapscripts SevenIsland_TanobyRuins_MapScripts {\n    MAP_SCRIPT_ON_LOAD {")
pory = pory.replace("mapscripts SevenIsland_TanobyRuins_MapScripts {\n",
                    "mapscripts SevenIsland_TanobyRuins_MapScripts {\n    MAP_SCRIPT_ON_TRANSITION {\n"
                    "        call(UnownStory_EventScript_RuinsTransition)\n    }\n", 1)
put_text(f"data/maps/{name}/scripts.pory", pory)

# ------------------------------------------------------------------ the Heart
groups = load("data/maps/map_groups.json")
if HEART in groups["gMapGroup_Sevii"]:
    raise SystemExit("the Heart is already in gMapGroup_Sevii")
groups["gMapGroup_Sevii"].append(HEART)
put_json("data/maps/map_groups.json", groups)

lays = load("data/layouts/layouts.json")
lays["layouts"].append({
    "id": "LAYOUT_SEVEN_ISLAND_TANOBY_RUINS_HEART", "name": f"{HEART}_Layout", "width": H.W, "height": H.H,
    "primary_tileset": "gTileset_General", "secondary_tileset": "gTileset_TanobyChamber",
    "border_filepath": f"data/layouts/{HEART}/border.bin", "blockdata_filepath": f"data/layouts/{HEART}/map.bin",
    "layout_version": "emerald"})
put_json("data/layouts/layouts.json", lays)
blocks = H.blocks()
changed[f"data/layouts/{HEART}/map.bin"] = struct.pack(f"<{len(blocks)}H", *blocks)
changed[f"data/layouts/{HEART}/border.bin"] = open(path("data/layouts/SevenIsland_TanobyRuins_ViapoisChamber/border.bin"), "rb").read()

objs = []
for k, ((x, y), sp) in enumerate(zip(H.RING, RING_LETTERS)):
    objs.append(obj(f"LOCALID_HEART_UNOWN_{k + 1}", f"OBJ_EVENT_GFX_SPECIES({sp})", x, y, "0x0", "FLAG_RECEIVED_ALPH_KEY",
                    "MOVEMENT_TYPE_FACE_DOWN"))
objs.append(obj("LOCALID_HEART_CYNTHIA", "OBJ_EVENT_GFX_CYNTHIA", H.DOOR[0] + 1, H.DOOR[1], "0x0", "FLAG_TEMP_12",
                "MOVEMENT_TYPE_FACE_UP"))
objs.append(obj("LOCALID_HEART_KEY", "OBJ_EVENT_GFX_ITEM_BALL", H.LIGHT[0], H.LIGHT[1], "0x0", "FLAG_TEMP_13",
                "MOVEMENT_TYPE_NONE"))
via = load("data/maps/SevenIsland_TanobyRuins_ViapoisChamber/map.json")
heart = {
    "id": "MAP_SEVEN_ISLAND_TANOBY_RUINS_HEART", "name": HEART, "layout": "LAYOUT_SEVEN_ISLAND_TANOBY_RUINS_HEART",
    "music": via["music"], "region_map_section": via["region_map_section"], "requires_flash": False,
    "weather": "WEATHER_NONE", "map_type": "MAP_TYPE_UNDERGROUND", "allow_cycling": False, "allow_escaping": True,
    "allow_running": True, "show_map_name": False, "floor_number": 0, "battle_scene": via["battle_scene"],
    "connections": None, "object_events": objs,
    "warp_events": [{"x": H.DOOR[0], "y": H.DOOR[1], "elevation": 3,
                     "dest_map": "MAP_SEVEN_ISLAND_TANOBY_RUINS_VIAPOIS_CHAMBER", "dest_warp_id": "1"}],
    "coord_events": [], "bg_events": []}
put_json(f"data/maps/{HEART}/map.json", heart)

# the ring's lap: every Unown walks all eight legs, starting from its own
moves = []
for k in range(8):
    steps = [STEP[c] for j in range(8) for c in LEGS[(k + j) % 8]]
    moves.append(f"movement {HEART}_Movement_Lap{k + 1} {{\n    " + "\n    ".join(steps) + "\n}\n")
ring = open(os.path.join(HERE, "heart_ring.pory")).read()
walk = "\n    ".join(["walk_up"] * (H.DOOR[1] - H.LIGHT[1] - 1))
for token, text in (("@HEART@", HEART),
                    ("@CIRCLE@", "\n".join(f"    applymovement(LOCALID_HEART_UNOWN_{k + 1}, {HEART}_Movement_Lap{k + 1})"
                                           for k in range(8))),
                    ("@REMOVE@", "\n".join(f"    removeobject(LOCALID_HEART_UNOWN_{k + 1})" for k in range(8))),
                    ("@WALK@", walk), ("@MOVES@", "\n".join(moves))):
    ring = ring.replace(token, text)
put_text(f"data/maps/{HEART}/scripts.pory", ring)

# ------------------------------------------------------------------
for p, data in changed.items():
    print(("write " if WRITE else "would write ") + p)
    if WRITE:
        os.makedirs(os.path.dirname(path(p)), exist_ok=True)
        mode = "wb" if isinstance(data, bytes) else "w"
        with open(path(p), mode) as f:
            f.write(data)
