#!/usr/bin/env python3
"""
Battle Garden maps (PLAN.md section 5): the catch field and the court.

BattleGarden_Field is drawn below in ASCII with existing gTileset_General metatiles (the same grass,
tall grass, path, tree and sign blocks dev_scripts/tosa_maps/placeholders.py uses, General +
TosaPort), so no new tiles. Rows 0-9 are the inner beds (orchid_garden.h ORCHID_GARDEN_INNER_MAX_Y),
behind a hedge with one gap; the outer beds are below it. There is no exit: the gardener ends the
catch early, and the catch also ends at 6 Pokémon, no Safari Balls or no steps.
BattleGarden_Court reuses the Battle Tower battle room layout.

Writes the layout, both maps (map.json + scripts.pory), the wild encounter entry (placeholder species:
orchid_garden.c replaces every encounter), and registers them in gMapGroup_BattlePark and
data/event_scripts.s. Safe to re-run.

usage: python3 dev_scripts/battle_facilities/garden_maps.py
"""
import json
import os
import struct

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
GROUP = "gMapGroup_BattlePark"

# block values: metatile | collision << 10 | elevation << 12 (gTileset_General)
GRASS, TALL, PATH, SIGN = 0x3001, 0x300D, 0x31D9, 0x0403
TREE = {(0, 0): 0x05D4, (1, 0): 0x05D5, (0, 1): 0x05DC, (1, 1): 0x05DD}  # by (x % 2, y % 2)
BORDER = [[0x01D4, 0x01D5], [0x01DC, 0x01DD]]

FIELD = [
    "TTTTTTTTTTTTTTTTTTTTTTTTTTTTTT",
    "TTTTTTTTTTTTTTTTTTTTTTTTTTTTTT",
    "TT..........................TT",
    "TT.,,,,,,,,,,,..,,,,,,,,,,,.TT",
    "TT.,,,,,TT,,,,..,,,,TT,,,,,.TT",
    "TT.,,,,,TT,,,,..,,,,TT,,,,,.TT",
    "TT.,,,,,,,,,,,..,,,,,,,,,,,.TT",
    "TT.,,,,,,,,,,,..,,,,,,,,,,,.TT",
    "TT.,,,,,,,,,,,..,,,,,,,,,,,.TT",
    "TT............==............TT",
    "TTTTTTTTTTTTTT==TTTTTTTTTTTTTT",
    "TTTTTTTTTTTTTT==TTTTTTTTTTTTTT",
    "TT............==............TT",
    "TT.,,,,,,,,,..==..,,,,,,,,,.TT",
    "TT.,,,,,,,,,..==..,,,,,,,,,.TT",
    "TT.,,,,,,,,,..==..,,,,,,,,,.TT",
    "TT.,,,,,,,,,..==..,,,,,,,,,.TT",
    "TT.,,,,,,,,,..==..,,,,,,,,,.TT",
    "TT............==............TT",
    "TT............==............TT",
    "TT..........S.==............TT",
    "TT............==............TT",
    "TTTTTTTTTTTTTTTTTTTTTTTTTTTTTT",
    "TTTTTTTTTTTTTTTTTTTTTTTTTTTTTT",
]
ARRIVAL = (14, 20)   # BattleGarden_EventScript_Guide warps here
GARDENER = (17, 20)
SIGN_AT = (12, 20)


def blocks():
    grid = []
    for y, row in enumerate(FIELD):
        out = []
        for x, c in enumerate(row):
            if c == "T":
                out.append(TREE[(x % 2, y % 2)])
            else:
                out.append({".": GRASS, ",": TALL, "=": PATH, "S": SIGN}[c])
        grid.append(out)
    return grid


def check():
    w = len(FIELD[0])
    assert all(len(r) == w for r in FIELD), "ragged rows"
    for y, row in enumerate(FIELD):
        for x, c in enumerate(row):
            if c == "T":  # trees come in whole 2x2 blocks on even coordinates
                x0, y0 = x - x % 2, y - y % 2
                assert all(FIELD[y0 + dy][x0 + dx] == "T" for dx in (0, 1) for dy in (0, 1)), f"broken tree at {x},{y}"
    assert FIELD[ARRIVAL[1]][ARRIVAL[0]] in ".=" and FIELD[GARDENER[1]][GARDENER[0]] == "."
    assert "," in "".join(FIELD[:10]) and "," in "".join(FIELD[10:]), "both bed rings need tall grass"


def write_bin(path, grid):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "wb") as f:
        for row in grid:
            for v in row:
                f.write(struct.pack("<H", v))


def write_json(path, data):
    with open(path, "w") as f:
        json.dump(data, f, indent=2, ensure_ascii=False)
        f.write("\n")


def obj(gfx, x, y, move, script="0x0", flag="0", local_id=None):
    o = {"graphics_id": gfx, "x": x, "y": y, "elevation": 3, "movement_type": move,
         "movement_range_x": 0, "movement_range_y": 0, "trainer_type": "TRAINER_TYPE_NONE",
         "trainer_sight_or_berry_tree_id": "0", "script": script, "flag": flag}
    return {"local_id": local_id, **o} if local_id else o


def base_map(name, layout, music, map_type, objects, bgs):
    return {
        "id": "MAP_BATTLE_GARDEN_" + name.upper(), "name": "BattleGarden_" + name, "layout": layout,
        "music": music, "region": "REGION_HOENN", "region_map_section": "MAPSEC_BATTLE_FRONTIER",
        "requires_flash": False, "weather": "WEATHER_NONE", "map_type": map_type,
        "allow_cycling": False, "allow_escaping": False, "allow_running": True, "show_map_name": False,
        "battle_scene": "MAP_BATTLE_SCENE_NORMAL", "connections": None,
        "object_events": objects, "warp_events": [], "coord_events": [], "bg_events": bgs,
    }


MAPS = {
    "Field": (
        base_map("Field", "LAYOUT_BATTLE_GARDEN_FIELD", "MUS_SAFARI_ZONE", "MAP_TYPE_ROUTE",
                 [obj("OBJ_EVENT_GFX_EXPERT_F", *GARDENER, "MOVEMENT_TYPE_FACE_LEFT", "BattleGarden_EventScript_Gardener")],
                 [{"type": "sign", "x": SIGN_AT[0], "y": SIGN_AT[1], "elevation": 0, "player_facing_dir": "BG_EVENT_PLAYER_FACING_ANY",
                   "script": "BattleGarden_EventScript_FieldSign"}]),
        "mapscripts BattleGarden_Field_MapScripts {\n"
        "    MAP_SCRIPT_ON_TRANSITION: BattleGarden_EventScript_FieldOnTransition\n}\n",
    ),
    "Court": (
        base_map("Court", "LAYOUT_BATTLE_FRONTIER_BATTLE_TOWER_BATTLE_ROOM", "MUS_B_PIKE", "MAP_TYPE_INDOOR",
                 [obj("OBJ_EVENT_GFX_VAR_0", 5, 1, "MOVEMENT_TYPE_FACE_DOWN", flag="FLAG_TEMP_2", local_id="LOCALID_GARDEN_OPPONENT"),
                  obj("OBJ_EVENT_GFX_EXPERT_F", 1, 7, "MOVEMENT_TYPE_FACE_RIGHT")],
                 []),
        "mapscripts BattleGarden_Court_MapScripts {\n"
        "    MAP_SCRIPT_ON_TRANSITION: BattleGarden_EventScript_CourtOnTransition\n"
        "    MAP_SCRIPT_ON_FRAME_TABLE [\n        VAR_TEMP_0, 0: BattleGarden_EventScript_Court\n    ]\n}\n",
    ),
}


def main():
    check()
    write_bin(os.path.join(ROOT, "data/layouts/BattleGarden_Field/map.bin"), blocks())
    write_bin(os.path.join(ROOT, "data/layouts/BattleGarden_Field/border.bin"), BORDER)

    layouts_path = os.path.join(ROOT, "data/layouts/layouts.json")
    layouts = json.load(open(layouts_path))
    entry = {"id": "LAYOUT_BATTLE_GARDEN_FIELD", "name": "BattleGarden_Field_Layout",
             "width": len(FIELD[0]), "height": len(FIELD),
             "primary_tileset": "gTileset_General", "secondary_tileset": "gTileset_TosaPort",
             "border_filepath": "data/layouts/BattleGarden_Field/border.bin",
             "blockdata_filepath": "data/layouts/BattleGarden_Field/map.bin", "layout_version": "emerald"}
    layouts["layouts"] = [l for l in layouts["layouts"] if l.get("id") != entry["id"]] + [entry]
    write_json(layouts_path, layouts)

    groups_path = os.path.join(ROOT, "data/maps/map_groups.json")
    groups = json.load(open(groups_path))
    assert GROUP in groups, GROUP + " is created with the Battle Club"
    events_path = os.path.join(ROOT, "data/event_scripts.s")
    events = open(events_path).read()
    anchor = '\t.include "data/scripts/battle_garden.inc"\n'
    if anchor not in events:
        club = '\t.include "data/maps/BattleClub_Floor/scripts.inc"\n'
        assert club in events
        events = events.replace(club, club + anchor)
    for name, (mapjson, pory) in MAPS.items():
        folder = "BattleGarden_" + name
        os.makedirs(os.path.join(ROOT, "data/maps", folder), exist_ok=True)
        write_json(os.path.join(ROOT, "data/maps", folder, "map.json"), mapjson)
        with open(os.path.join(ROOT, "data/maps", folder, "scripts.pory"), "w") as f:
            f.write("// Generated by dev_scripts/battle_facilities/garden_maps.py. Do not edit.\n" + pory)
        if folder not in groups[GROUP]:
            groups[GROUP].append(folder)
        line = f'\t.include "data/maps/{folder}/scripts.inc"\n'
        if line not in events:
            events = events.replace(anchor, anchor + line)
            anchor = line
    write_json(groups_path, groups)
    open(events_path, "w").write(events)

    wild_path = os.path.join(ROOT, "src/data/wild_encounters.json")
    wild = json.load(open(wild_path))
    encs = wild["wild_encounter_groups"][0]["encounters"]
    encs[:] = [e for e in encs if e.get("map") != "MAP_BATTLE_GARDEN_FIELD"]
    encs.append({
        "map": "MAP_BATTLE_GARDEN_FIELD", "base_label": "gBattleGardenField",
        "land_mons": {"encounter_rate": 25, "mons": [{"min_level": 50, "max_level": 50, "species": "SPECIES_ODDISH"}] * 12},
    })
    write_json(wild_path, wild)
    print("wrote BattleGarden_Field (%dx%d) and BattleGarden_Court" % (len(FIELD[0]), len(FIELD)))


if __name__ == "__main__":
    main()
