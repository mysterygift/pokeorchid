#!/usr/bin/env python3
"""
Pokétopia Battle Park (placeholder): one plaza with the doors of every Battle Park facility, the
Battle Frontier Pokémon Center, the Night Safari lodge and the way back to the Pokétopia Gateway.

  Pokétopia Gateway --(gate house)--> BattleFrontier_ReceptionGate --(north door)--> PoketopiaPark

The park is drawn on the Battle Frontier east tileset (gTileset_General + gTileset_BattleFrontierOutsideEast),
by copying building fronts out of BattleFrontier_OutsideEast: the Spire (Tower), Club (Arena), Market
(Palace) and Dungeon (Pyramid) keep their own buildings. The Factory and Garden lobbies are on the west
tileset, so here they stand in the Ranking Hall and Exchange Corner buildings; the gateway and the Night
Safari lodge are lounge houses. Signs name every door.

Every facility lobby's exit, the Pokémon Center's exit and the reception gate's north door are pointed
at the park. The Night Safari gate returns to whichever door the player came in by (Corral City or the
park): see NightSafari_RememberEntrance and night_safari.py.

Since battle_resort/install_coast.py (16 December 2026) the Night Safari lodge is gone and the gatehouse leads to the avenue:
running this again would undo that. usage: python3 dev_scripts/battle_facilities/poketopia_park.py
"""
import json
import os
import sys
from collections import OrderedDict

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
sys.path.insert(0, os.path.join(ROOT, "dev_scripts", "tosa_maps"))
import placeholders as PH   # noqa: E402

P = PH.P
NAME, CONST = "PoketopiaPark", "MAP_POKETOPIA_PARK"
LAYOUT = "LAYOUT_POKETOPIA_PARK"
GROUP = "gMapGroup_BattlePark"
W, H = 56, 44
PAVE = {(0, 0): 0x33B6, (1, 0): 0x33B5, (0, 1): 0x33BE, (1, 1): 0x33BD}   # Frontier paving, 2x2 phase
REPAVE = {0x3001, 0x3101} | set(PAVE.values())                      # copied ground: re-laid in phase
SIGN = 0x0403
EAST = "BattleFrontier_OutsideEast"

# key: (source door x, y), (rect relative to the door: x0, x1, y0, y1), park door, warp target, sign text
BUILDINGS = OrderedDict([
    ("factory", ((35, 12), (-3, 4, -3, 1), (8, 16), ("MAP_BATTLE_FRONTIER_BATTLE_FACTORY_LOBBY", 0),
                 "BATTLE FACTORY\\nBattle with rented Pokémon.")),
    ("spire",   ((16, 14), (-8, 8, -14, 1), (28, 16), ("MAP_BATTLE_FRONTIER_BATTLE_TOWER_LOBBY", 0),
                 "BATTLE SPIRE\\nClimb 100 floors to the Spire Tycoon.")),
    ("dungeon", ((58, 14), (-8, 8, -10, 1), (45, 16), ("MAP_BATTLE_FRONTIER_BATTLE_PYRAMID_LOBBY", 0),
                 "BATTLE DUNGEON\\nThirty floors down, relics on every stair.")),
    ("club",    ((39, 29), (-6, 5, -5, 1), (9, 29), ("MAP_BATTLE_FRONTIER_BATTLE_ARENA_LOBBY", 0),
                 "BATTLE CLUB\\nBattle to the beat of the night.")),
    ("market",  ((45, 56), (-7, 6, -7, 1), (27, 29), ("MAP_BATTLE_FRONTIER_BATTLE_PALACE_LOBBY", 0),
                 "BATTLE MARKET\\nKeep the customers happy as you battle.")),
    ("garden",  ((10, 28), (-3, 3, -3, 1), (44, 29), ("MAP_BATTLE_FRONTIER_BATTLE_PIKE_LOBBY", 0),
                 "BATTLE GARDEN\\nCatch your team with Park Balls.")),
    ("centre",  ((3, 50), (-3, 3, -4, 1), (10, 39), ("MAP_BATTLE_FRONTIER_POKEMON_CENTER_1F", 0), None)),
    ("gateway", ((65, 31), (-2, 1, -3, 1), (28, 40), ("MAP_BATTLE_FRONTIER_RECEPTION_GATE", 1),
                 "POKéTOPIA GATEWAY\\nTrains to the rest of Tosa.")),
    ("safari",  ((5, 8), (-2, 2, -3, 1), (46, 39), ("MAP_NIGHT_SAFARI_GATE", 2),
                 "NIGHT SAFARI LODGE\\nTours after dark.")),
])
WARP = {k: i for i, k in enumerate(BUILDINGS)}

# maps whose doors lead out into the park: map -> park warp (every exit warp of the map goes there)
EXITS = {
    "BattleFrontier_BattleFactoryLobby": "factory",
    "BattleFrontier_BattleTowerLobby": "spire",
    "BattleFrontier_BattlePyramidLobby": "dungeon",
    "BattleFrontier_BattleArenaLobby": "club",
    "BattleFrontier_BattlePalaceLobby": "market",
    "BattleFrontier_BattlePikeLobby": "garden",
    "BattleFrontier_PokemonCenter_1F": "centre",
    "BattleFrontier_ReceptionGate": "gateway",
}
OLD_OUTSIDE = ("MAP_BATTLE_FRONTIER_OUTSIDE_EAST", "MAP_BATTLE_FRONTIER_OUTSIDE_WEST")

PEOPLE = [
    ("OBJ_EVENT_GFX_MAN_2", 31, 41, "MOVEMENT_TYPE_FACE_LEFT", "Guide",
     "Welcome to the Battle Park! Every facility on Pokétopia is right here, so pick a door."),
    ("OBJ_EVENT_GFX_BLACK_BELT", 19, 22, "MOVEMENT_TYPE_WANDER_AROUND", "Fan",
     "The Spire's guards change the battle on every floor. Listen to what they tell you!"),
    ("OBJ_EVENT_GFX_LASS", 38, 33, "MOVEMENT_TYPE_LOOK_AROUND", "Lass",
     "The Night Safari lodge only runs tours after dark. The Pokémon there are like nothing else in Tosa."),
]


def write_json(path, data):
    PH.write_json(path, data)


def build_blocks():
    t = [[PAVE[(x % 2, y % 2)] for x in range(W)] for y in range(H)]
    # a ring of General trees (2x2) around the plaza
    for by in range(H // 2):
        for bx in range(W // 2):
            if bx in (0, W // 2 - 1) or by in (0, H // 2 - 1):
                for i in (0, 1):
                    for j in (0, 1):
                        t[by * 2 + j][bx * 2 + i] = PH.TREE[(i, j)]
    for key, ((sx, sy), (x0, x1, y0, y1), (dx, dy), _, sign) in BUILDINGS.items():
        rows = PH.block_from(EAST, sx + x0, sy + y0, x1 - x0 + 1, y1 - y0 + 1)
        for j, row in enumerate(rows):
            for i, v in enumerate(row):
                x, y = dx + x0 + i, dy + y0 + j
                assert 2 <= x < W - 2 and 2 <= y < H - 2, (key, x, y)
                if v in REPAVE or (v & 0x3FF) == (SIGN & 0x3FF):   # old signs have no event here
                    v = PAVE[(x % 2, y % 2)]
                t[y][x] = v
    for key, (_, _, (dx, dy), _, sign) in BUILDINGS.items():
        if sign:
            t[dy + 1][dx - 2] = SIGN
    return [v for row in t for v in row]


def events():
    warps, bgs, objs = [], [], []
    for key, (_, _, (dx, dy), (dest, wid), sign) in BUILDINGS.items():
        warps.append(OrderedDict([("x", dx), ("y", dy), ("elevation", 0), ("dest_map", dest),
                                  ("dest_warp_id", str(wid))]))
        if sign:
            bgs.append(OrderedDict([("type", "sign"), ("x", dx - 2), ("y", dy + 1), ("elevation", 0),
                                    ("player_facing_dir", "BG_EVENT_PLAYER_FACING_NORTH"),
                                    ("script", "PoketopiaPark_EventScript_Sign_%s" % key.capitalize())]))
    for gfx, x, y, move, label, _ in PEOPLE:
        objs.append(OrderedDict([
            ("graphics_id", gfx), ("x", x), ("y", y), ("elevation", 3), ("movement_type", move),
            ("movement_range_x", 1 if "WANDER" in move else 0), ("movement_range_y", 1 if "WANDER" in move else 0),
            ("trainer_type", "TRAINER_TYPE_NONE"), ("trainer_sight_or_berry_tree_id", "0"),
            ("script", "PoketopiaPark_EventScript_%s" % label), ("flag", "0")]))
    return objs, warps, bgs


def pory():
    out = ["mapscripts PoketopiaPark_MapScripts {}\n"]
    for key, (_, _, _, _, sign) in BUILDINGS.items():
        if sign:
            out.append('script PoketopiaPark_EventScript_Sign_%s {\n    msgbox("%s$", MSGBOX_SIGN)\n}\n'
                       % (key.capitalize(), sign))
    for _, _, _, _, label, text in PEOPLE:
        out.append('script PoketopiaPark_EventScript_%s {\n    msgbox(format("%s"), MSGBOX_NPC)\n}\n'
                   % (label, text))
    return "\n".join(out)


def write_map():
    objs, warps, bgs = events()
    m = OrderedDict([
        ("id", CONST), ("name", NAME), ("layout", LAYOUT), ("music", "MUS_B_FRONTIER"),
        ("region", "REGION_HOENN"), ("region_map_section", "MAPSEC_BATTLE_FRONTIER"), ("requires_flash", False),
        ("weather", "WEATHER_SUNNY"), ("map_type", "MAP_TYPE_TOWN"), ("allow_cycling", True),
        ("allow_escaping", False), ("allow_running", True), ("show_map_name", True),
        ("battle_scene", "MAP_BATTLE_SCENE_NORMAL"), ("connections", None),
        ("object_events", objs), ("warp_events", warps), ("coord_events", []), ("bg_events", bgs)])
    write_json(P("data", "maps", NAME, "map.json"), m)
    open(P("data", "maps", NAME, "scripts.pory"), "w").write(pory())


def write_layout():
    PH.write_bin(P("data", "layouts", NAME, "map.bin"), build_blocks())
    PH.write_bin(P("data", "layouts", NAME, "border.bin"), PH.OUTDOOR[2])
    lj_path = P("data", "layouts", "layouts.json")
    lj = json.load(open(lj_path), object_pairs_hook=OrderedDict)
    entry = OrderedDict([
        ("id", LAYOUT), ("name", NAME + "_Layout"), ("width", W), ("height", H),
        ("primary_tileset", "gTileset_General"), ("secondary_tileset", "gTileset_BattleFrontierOutsideEast"),
        ("border_filepath", "data/layouts/%s/border.bin" % NAME),
        ("blockdata_filepath", "data/layouts/%s/map.bin" % NAME), ("layout_version", "emerald")])
    for i, l in enumerate(lj["layouts"]):
        if l.get("id") == LAYOUT:
            lj["layouts"][i] = entry
            break
    else:
        lj["layouts"].append(entry)
    write_json(lj_path, lj)


def register():
    mg_path = P("data", "maps", "map_groups.json")
    mg = json.load(open(mg_path), object_pairs_hook=OrderedDict)
    if NAME not in mg[GROUP]:
        mg[GROUP].append(NAME)
    assert len(mg[GROUP]) <= 128
    write_json(mg_path, mg)
    es_path = P("data", "event_scripts.s")
    es = open(es_path).read()
    line = '\t.include "data/maps/%s/scripts.inc"\n' % NAME
    if line not in es:
        anchor = '\t.include "data/maps/BattleFrontier_OutsideEast/scripts.inc"\n'
        assert anchor in es
        es = es.replace(anchor, anchor + line)
        open(es_path, "w").write(es)


def retarget_exits():
    for mp, key in EXITS.items():
        path = P("data", "maps", mp, "map.json")
        m = json.load(open(path), object_pairs_hook=OrderedDict)
        n = 0
        for w in m["warp_events"]:
            if w["dest_map"] in OLD_OUTSIDE + (CONST,):
                w["dest_map"], w["dest_warp_id"] = CONST, str(WARP[key])
                n += 1
        assert n, mp
        write_json(path, m)


def main():
    write_layout()
    write_map()
    register()
    retarget_exits()
    print("PoketopiaPark: %dx%d, %d doors" % (W, H, len(BUILDINGS)))


if __name__ == "__main__":
    main()
