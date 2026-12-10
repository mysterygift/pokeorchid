#!/usr/bin/env python3
"""Battle Spire floors: ASCII layouts -> layouts, maps, scripts and the floor table.

Every floor is 20x20 on the Trainer Hill tileset (gTileset_Building + gTileset_TrainerHill):
  rows 0-1   wall band: arrival door at x=2 (decor, you arrive below it), exit stairs at x=17
  rows 2-18  the puzzle (17 rows x 19 columns, given below)
  row 19 / column 19  black void, as on the Trainer Hill
The guard stands at (17,2) in front of the stairs, so the stairs open once he is beaten.

Puzzle legend
  .  floor            #  cube (blocked)         o  music-note floor (decor)
  j  bar: blocked, but walking south into it hops you over it (one-way)
  ^ v < >  slide arrows: they carry you until you leave the arrows
  1-9      teleport pads: stepping on one sends you to the other pad with the same digit
  A  arrival (must be (2,2))     T  guard (must be (17,2))
  a b      climbers: extra trainers who spot you down their line of sight (CLIMBERS gives the
           direction they face). Beating one gives nothing but the way past; only the guard
           clears the floor and scores the trial.

Each floor is checked with a solver that walks the rules above; a floor whose guard can't be
reached from the arrival tile is an error.

    python3 dev_scripts/battle_facilities/spire_floors.py            # write everything
    python3 dev_scripts/battle_facilities/spire_floors.py --check    # solve only
"""
import json
import os
import struct
import sys
from collections import deque

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
W, H = 20, 20
TOP = 2  # first puzzle row
PW, PH = 19, 17
ARRIVAL = (2, 2)
GUARD = (17, 2)
STAIRS = (17, 1)

FLOORS = {
    # Bars only let you down, so the way to the guard is a long zigzag to the bottom and back up
    # the open right-hand lane.
    "Floor01": [
        "..A.....#......#.T.",
        "........#......#...",
        "jjjjjj..#..jjjj#...",
        "........#......#...",
        ".############j.#...",
        "............#..#...",
        "jjjjjjjjjj..#..#...",
        "b...........#..#...",
        "..######....#..#...",
        "..#....#jjjj#..#...",
        "..#.oo.#....#..#...",
        "..#....#....#jj#...",
        "..##.###.####..#..a",
        "...........#.......",
        "jjjj.jjjj..#.......",
        "...........#.......",
        "...................",
    ],
    # Slide-arrow rows: each row carries you sideways, the gaps let you drop down.
    "Floor02": [
        "..A.......#######T.",
        "...........#####...",
        ">>>>>>>>>>>>>>>v...",
        "...............v..a",
        "#.<<<<<<<<<<<<<<...",
        "#..................",
        "#>>>>>>>>>>>>>>>>v.",
        "#................v.",
        "#.<<<<<<<<<<<<<<<<.",
        "#.................b",
        "#>>>>>>>>>>>>>>>>>v",
        "#.................v",
        "#.^^^^^^^^^^^^^^^^<",
        "#.#################",
        "#.#.....#.....#....",
        "#.#..o..#..o..#....",
        "#..................",
    ],
    # Nine sealed cells joined only by pads: 1 -> 2 -> 4 -> 5 -> 6 reaches the guard; 3 and 7 are dead ends.
    "Floor03": [
        "..A...#.....#....T.",
        "......#..4..#......",
        "..1...#.....#..6...",
        "......#..5..#......",
        "......#.....#......",
        "###################",
        "......#.....#......",
        "..7...#.2.4.#..5...",
        "......#.....#b.....",
        "......#..7..#..6...",
        "......#.....#......",
        "###################",
        "......#.....#..a...",
        "..3...#..o..#.1.2..",
        "......#.....#......",
        "......#.....#..3...",
        "......#.....#......",
    ],
    # Bars, arrows and pads together.
    "Floor04": [
        "..A....#.......#.T.",
        ".......#.......#...",
        "jjjj...#..>>>>v#...",
        ".......#......v#...",
        "....1..#..^<<<<#.2.",
        ".......#.......#...",
        "########.......####",
        "......#..jjjjj.#...",
        "..2...#........#...",
        "......#..>>>>>>>>v.",
        "jjj.jj#..........v.",
        "......#..<<<<<<<<<.",
        "a..o..#............",
        "......########.####",
        "......#....3.......",
        "..3...#.........1..",
        "......#.....b......",
    ],
}

# Climbers: the direction each one faces (it watches SIGHT tiles of plain floor that way)
CLIMBERS = {
    "Floor01": {"a": "<", "b": ">"},
    "Floor02": {"a": "<", "b": "<"},
    "Floor03": {"a": "v", "b": ">"},
    "Floor04": {"a": ">", "b": "^"},
}
SIGHT = 4
CLIMBER_IDS = {"a": 2, "b": 3}          # object local ids (the guard is 1)
CLIMBER_VARS = {"a": "VAR_TEMP_2", "b": "VAR_TEMP_3"}   # 0 = still waiting, 1 = beaten
FACE = {"^": "Down", "v": "Up", "<": "Right", ">": "Left"}  # the player turns to face the climber
MOVE = {"^": "UP", "v": "DOWN", "<": "LEFT", ">": "RIGHT"}

# The battle field on each floor (PLAN.md §13, Spire altitude): the puzzle sets the field.
# SPIRE_FIELD_* in include/orchid_spire.h.
FIELDS = {
    "Floor01": "SPIRE_FIELD_PSYCHIC",   # bars: the floor hums with psychic energy
    "Floor02": "SPIRE_FIELD_TAILWIND",  # slide arrows: the draft carries the guard
    "Floor03": "SPIRE_FIELD_TRICK_ROOM",  # pads: space is twisted
    "Floor04": "SPIRE_FIELD_MIXED",     # bars, arrows and pads: one of the three, seeded per floor
}

# Trainer Hill metatiles (secondary ids, +0x200 in the map)
M_WALL_HI, M_WALL_LO, M_VOID = 0x201, 0x209, 0x208
M_DOOR_FRAME = ((0x210, 0x211, 0x212), (0x218, 0x219, 0x21A))
M_STAIRS_FRAME = ((0x210, 0x216, 0x212), (0x218, 0x21E, 0x21A))
M_FLOOR, M_FLOOR_LEFT, M_FLOOR_UNDER_WALL, M_FLOOR_UNDER_WALL_LEFT, M_FLOOR_SHADOW = 0x23B, 0x231, 0x239, 0x238, 0x235
M_CUBE = 0x22C
M_BAR_L, M_BAR_M, M_BAR_R = 0x232, 0x221, 0x230
M_ARROW = {"^": 0x240, "v": 0x241, "<": 0x242, ">": 0x243}
M_PAD = 0x244  # plain square tile; 0x23E is a secret-base spin mat, which turns you and blocks the trigger
M_NOTE = 0x279

DIRS = {"^": (0, -1), "v": (0, 1), "<": (-1, 0), ">": (1, 0)}
COLLIDE = 1 << 10
ELEV = 3 << 12


def puzzle_cell(rows, x, y):
    if 0 <= y < PH and 0 <= x < PW:
        return rows[y][x]
    return "#"


def validate(name, rows):
    assert len(rows) == PH, f"{name}: {len(rows)} rows, want {PH}"
    for i, r in enumerate(rows):
        assert len(r) == PW, f"{name} row {i}: {len(r)} cols, want {PW}: {r!r}"
    assert rows[ARRIVAL[1] - TOP][ARRIVAL[0]] == "A", f"{name}: A must be at {ARRIVAL}"
    assert rows[GUARD[1] - TOP][GUARD[0]] == "T", f"{name}: T must be at {GUARD}"
    pads = {}
    for y, r in enumerate(rows):
        for x, c in enumerate(r):
            if c.isdigit():
                pads.setdefault(c, []).append((x, y))
    for d, ps in pads.items():
        assert len(ps) == 2, f"{name}: pad {d} appears {len(ps)} times"
    return pads


def solve(rows, pads):
    """BFS over player positions. Returns {tile: moves from the arrival} for every reachable tile."""
    def blocked(c):
        return c in "#jTab"

    def land(x, y, depth=0):
        """Resolve where the player ends up after stepping onto (x, y)."""
        c = puzzle_cell(rows, x, y)
        if c.isdigit():
            a, b = pads[c]
            return b if (x, y) == a else a
        if c in DIRS and depth < 400:
            dx, dy = DIRS[c]
            nx, ny = x + dx, y + dy
            if blocked(puzzle_cell(rows, nx, ny)):
                return (x, y)  # carried into a wall: you stop on the arrow and walk off
            return land(nx, ny, depth + 1)
        return (x, y)

    start = (ARRIVAL[0], ARRIVAL[1] - TOP)
    seen, q = {start: 0}, deque([start])
    while q:
        x, y = q.popleft()
        for dx, dy in DIRS.values():
            nx, ny = x + dx, y + dy
            c = puzzle_cell(rows, nx, ny)
            if c == "j" and dy == 1:
                nx, ny = x, y + 2  # hop over the bar
                if blocked(puzzle_cell(rows, nx, ny)):
                    continue
            elif blocked(c):
                continue
            p = land(nx, ny)
            if p not in seen:
                seen[p] = seen[(x, y)] + 1
                q.append(p)
    return seen


def sight_tiles(rows, x, y, d):
    dx, dy = DIRS[d]
    out = []
    for k in range(1, SIGHT + 1):
        c = puzzle_cell(rows, x + dx * k, y + dy * k)
        if c not in ".o":
            break
        out.append((x + dx * k, y + dy * k))
    return out


def guard_steps(seen):
    gx, gy = GUARD[0], GUARD[1] - TOP
    steps = [seen[(gx + dx, gy + dy)] for dx, dy in DIRS.values() if (gx + dx, gy + dy) in seen]
    return min(steps) if steps else None


def build_blocks(rows):
    grid = [[M_VOID | COLLIDE for _ in range(W)] for _ in range(H)]
    for x in range(W - 1):
        grid[0][x] = M_WALL_HI | COLLIDE
        grid[1][x] = M_WALL_LO | COLLIDE
    for frame, x0 in ((M_DOOR_FRAME, ARRIVAL[0] - 1), (M_STAIRS_FRAME, STAIRS[0] - 1)):
        for dy in range(2):
            for dx in range(3):
                grid[dy][x0 + dx] = frame[dy][dx] | COLLIDE
    grid[STAIRS[1]][STAIRS[0]] = M_STAIRS_FRAME[1][1] | ELEV  # walk up into the stairs
    for y in range(PH):
        for x in range(PW):
            c = rows[y][x]
            gy = y + TOP
            if c == "#":
                v = M_CUBE | COLLIDE
            elif c == "j":
                left = puzzle_cell(rows, x - 1, y) == "j"
                right = puzzle_cell(rows, x + 1, y) == "j"
                v = (M_BAR_M if left and right or not (left or right) else M_BAR_R if left else M_BAR_L) | COLLIDE
            elif c in M_ARROW:
                v = M_ARROW[c]
            elif c.isdigit():
                v = M_PAD
            elif c == "o":
                v = M_NOTE
            elif y == 0:
                v = M_FLOOR_UNDER_WALL_LEFT if x == 0 else M_FLOOR_UNDER_WALL
            elif x == 0:
                v = M_FLOOR_LEFT
            elif puzzle_cell(rows, x, y - 1) in "#j":
                v = M_FLOOR_SHADOW
            else:
                v = M_FLOOR
            grid[gy][x] = v | ELEV
    return grid


def map_id(name):
    import re
    return "MAP_BATTLE_SPIRE_" + re.sub(r"(?<=[a-z])(?=[A-Z0-9])", "_", name).upper()


def layout_id(name):
    return map_id(name).replace("MAP_", "LAYOUT_", 1)


def write_bin(path, grid):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, "wb") as f:
        for row in grid:
            for v in row:
                f.write(struct.pack("<H", v))


def base_map(name, objects, warps, coords, bgs):
    return {
        "id": map_id(name),
        "name": "BattleSpire_" + name,
        "layout": layout_id(name),
        "music": "MUS_B_TOWER",
        "region": "REGION_HOENN",
        "region_map_section": "MAPSEC_BATTLE_FRONTIER",
        "requires_flash": False,
        "weather": "WEATHER_NONE",
        "map_type": "MAP_TYPE_INDOOR",
        "allow_cycling": False,
        "allow_escaping": False,
        "allow_running": True,
        "show_map_name": False,
        "battle_scene": "MAP_BATTLE_SCENE_FRONTIER",
        "connections": None,
        "object_events": objects,
        "warp_events": warps,
        "coord_events": coords,
        "bg_events": bgs,
    }


def obj(gfx, x, y, move, script, flag="0", local_id=None):
    o = {"graphics_id": gfx, "x": x, "y": y, "elevation": 3, "movement_type": move,
         "movement_range_x": 0, "movement_range_y": 0, "trainer_type": "TRAINER_TYPE_NONE",
         "trainer_sight_or_berry_tree_id": "0", "script": script, "flag": flag}
    if local_id:
        o = {"local_id": local_id, **o}
    return o


def warp(x, y, dest, dest_id):
    return {"x": x, "y": y, "elevation": 0, "dest_map": dest, "dest_warp_id": str(dest_id)}


def puzzle_map(name, rows, pads):
    objects = [obj("OBJ_EVENT_GFX_VAR_0", GUARD[0], GUARD[1], "MOVEMENT_TYPE_FACE_DOWN",
                   "BattleSpire_EventScript_Guard", "FLAG_TEMP_1")]
    warps = [warp(ARRIVAL[0], ARRIVAL[1], "MAP_DYNAMIC", 0),
             warp(STAIRS[0], STAIRS[1], "MAP_DYNAMIC", "WARP_ID_DYNAMIC")]
    coords, scripts = [], []
    for d, (a, b) in sorted(pads.items()):
        for (x, y), (tx, ty) in ((a, b), (b, a)):
            label = f"BattleSpire_{name}_EventScript_Pad{d}_{x}_{y + TOP}"
            coords.append({"type": "trigger", "x": x, "y": y + TOP, "elevation": 3,
                           "var": "VAR_TEMP_1", "var_value": "0", "script": label})
            scripts.append(f"script {label} {{\n    call(BattleSpire_EventScript_PadOut)\n"
                           f"    warpteleport({map_id(name)}, {tx}, {ty + TOP})\n}}\n")
    for c in "ab":
        spots = [(x, y) for y, r in enumerate(rows) for x, ch in enumerate(r) if ch == c]
        if not spots:
            continue
        (x, y), d = spots[0], CLIMBERS[name][c]
        objects.append(obj("OBJ_EVENT_GFX_VAR_%d" % (CLIMBER_IDS[c] - 1), x, y + TOP,
                           "MOVEMENT_TYPE_FACE_" + MOVE[d], "BattleSpire_EventScript_Climber" + c.upper()))
        label = f"BattleSpire_{name}_EventScript_Spot{c.upper()}"
        for tx, ty in sight_tiles(rows, x, y, d):
            coords.append({"type": "trigger", "x": tx, "y": ty + TOP, "elevation": 3,
                           "var": CLIMBER_VARS[c], "var_value": "0", "script": label})
        scripts.append(f"script {label} {{\n    lockall\n    setvar(VAR_0x8004, {CLIMBER_IDS[c] - 2})\n"
                       f"    applymovement({CLIMBER_IDS[c]}, Common_Movement_ExclamationMark)\n    waitmovement(0)\n"
                       f"    applymovement(LOCALID_PLAYER, Common_Movement_Face{FACE[d]})\n    waitmovement(0)\n"
                       f"    goto(BattleSpire_EventScript_ClimberBattle)\n}}\n")
    m = base_map(name, objects, warps, coords, [])
    pory = (f"mapscripts BattleSpire_{name}_MapScripts {{\n"
            f"    MAP_SCRIPT_ON_TRANSITION: BattleSpire_EventScript_FloorOnTransition\n}}\n\n" + "\n".join(scripts))
    return m, pory


def room_grid(height, tycoon=False):
    rows = [["." for _ in range(PW)] for _ in range(PH)]
    for y in range(height - TOP, PH):
        rows[y] = ["#"] * PW
    rows[ARRIVAL[1] - TOP][ARRIVAL[0]] = "A"
    grid = build_blocks(["".join(r).replace("#", "#") for r in rows])
    for y in range(height, H):
        for x in range(W):
            grid[y][x] = M_VOID | COLLIDE
    if tycoon:  # no stairs out of the top floor
        for dx in range(3):
            grid[0][STAIRS[0] - 1 + dx] = M_WALL_HI | COLLIDE
            grid[1][STAIRS[0] - 1 + dx] = M_WALL_LO | COLLIDE
    return grid


def special_maps():
    rest = base_map("Rest",
                    [obj("OBJ_EVENT_GFX_NURSE", 9, 4, "MOVEMENT_TYPE_FACE_DOWN", "BattleSpire_EventScript_RestNurse")],
                    [warp(ARRIVAL[0], ARRIVAL[1], "MAP_DYNAMIC", 0),
                     warp(STAIRS[0], STAIRS[1], "MAP_DYNAMIC", "WARP_ID_DYNAMIC")], [], [])
    rest_pory = ("mapscripts BattleSpire_Rest_MapScripts {\n"
                 "    MAP_SCRIPT_ON_TRANSITION: BattleSpire_EventScript_RestOnTransition\n}\n")
    top = base_map("Top",
                   [obj("OBJ_EVENT_GFX_VAR_0", 9, 4, "MOVEMENT_TYPE_FACE_DOWN", "BattleSpire_EventScript_Tycoon",
                        "FLAG_TEMP_1")],
                   [warp(ARRIVAL[0], ARRIVAL[1], "MAP_DYNAMIC", 0)], [], [])
    top_pory = ("mapscripts BattleSpire_Top_MapScripts {\n"
                "    MAP_SCRIPT_ON_TRANSITION: BattleSpire_EventScript_TopOnTransition\n}\n")
    return [("Rest", room_grid(9), rest, rest_pory), ("Top", room_grid(10, tycoon=True), top, top_pory)]


def write_json(path, data):
    with open(path, "w") as f:
        json.dump(data, f, indent=2, ensure_ascii=False)
        f.write("\n")


def main():
    ok = True
    built = []
    for name, rows in FLOORS.items():
        pads = validate(name, rows)
        seen = solve(rows, pads)
        steps = guard_steps(seen)
        print(f"{name}: {len(seen)} tiles reachable, " + (f"guard in {steps} moves" if steps else "guard NOT REACHABLE"))
        ok &= steps is not None
        built.append((name, build_blocks(rows), *puzzle_map(name, rows, pads)))
    if not ok:
        sys.exit(1)
    if "--check" in sys.argv:
        return
    built += special_maps()

    layouts_path = os.path.join(ROOT, "data/layouts/layouts.json")
    layouts = json.load(open(layouts_path))
    groups_path = os.path.join(ROOT, "data/maps/map_groups.json")
    groups = json.load(open(groups_path))
    group = "gMapGroup_BattleSpire"
    if group not in groups:
        groups["group_order"].append(group)
        groups[group] = []
    for name, grid, mapjson, pory in built:
        folder = "BattleSpire_" + name
        write_bin(os.path.join(ROOT, "data/layouts", folder, "map.bin"), grid)
        write_bin(os.path.join(ROOT, "data/layouts", folder, "border.bin"), [[M_VOID | COLLIDE] * 2] * 2)
        entry = {"id": layout_id(name), "name": folder + "_Layout", "width": W, "height": H,
                 "primary_tileset": "gTileset_Building", "secondary_tileset": "gTileset_TrainerHill",
                 "border_filepath": f"data/layouts/{folder}/border.bin",
                 "blockdata_filepath": f"data/layouts/{folder}/map.bin", "layout_version": "emerald"}
        layouts["layouts"] = [l for l in layouts["layouts"] if l.get("id") != entry["id"]] + [entry]
        os.makedirs(os.path.join(ROOT, "data/maps", folder), exist_ok=True)
        write_json(os.path.join(ROOT, "data/maps", folder, "map.json"), mapjson)
        with open(os.path.join(ROOT, "data/maps", folder, "scripts.pory"), "w") as f:
            f.write("// Generated by dev_scripts/battle_facilities/spire_floors.py. Do not edit.\n" + pory)
        if folder not in groups[group]:
            groups[group].append(folder)
    write_json(layouts_path, layouts)
    write_json(groups_path, groups)

    events_path = os.path.join(ROOT, "data/event_scripts.s")
    events = open(events_path).read()
    anchor = '\t.include "data/scripts/battle_spire.inc"\n'
    assert anchor in events, "battle_spire.inc must be included in data/event_scripts.s"
    for name, *_ in built:
        line = f'\t.include "data/maps/BattleSpire_{name}/scripts.inc"\n'
        if line not in events:
            events = events.replace(anchor, anchor + line)
            anchor = line
    open(events_path, "w").write(events)

    with open(os.path.join(ROOT, "src/data/orchid_spire_floors.h"), "w") as f:
        f.write("// Generated by dev_scripts/battle_facilities/spire_floors.py. Do not edit.\n")
        f.write("static const u16 sSpireFloorMaps[] =\n{\n")
        for name in FLOORS:
            f.write(f"    {map_id(name)},\n")
        f.write("};\n\n")
        f.write("static const u8 sSpireFloorFields[] =\n{\n")
        for name in FLOORS:
            f.write(f"    {FIELDS[name]},\n")
        f.write("};\n")
    print(f"wrote {len(built)} maps")


if __name__ == "__main__":
    main()
