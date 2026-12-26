"""Kantu Cave's three new rooms (docs/orchid/water_plant.md, W5), from the same drawings as sheets 5, 6 and 9 (cave.py).

  KantuCave_Galleries   27 x 33   one heater, which teaches the rule
  KantuCave_MeltHall    35 x 33   four heaters: the puzzle that melt_hall.py proves
  KantuCave_Spring      23 x 26   Courtney's room, under the ice caps, with the heater she's using to melt them
  KantuCave_Opened      19 x 16   the first room from stage 5 (sheet 4 V2, picked): an opening melted in its back wall, and Torrent's machines

The first room keeps its own map and gTileset_Cave until stage 5; then data/maps/KantuCave/scripts.pory swaps in the Opened layout. That has a set of its
own, gTileset_KantuCaveOpened, packed the same way: its machines and their shadows need 102 tiles, and the three rooms' set has 83 left.

All three share gTileset_KantuCaveIce, a copy of the blocks of gTileset_Cave they use, with the new art in its spare palettes. Every room is drawn with
every heater on and off. Each map starts with them all on, and what a heater changes goes into src/data/kantu_cave.h, which src/kantu_cave.c reads.
The Spring's red is the game's room light, not tiles: its heater has a palette of its own, which the light leaves alone.

Then it reads the squares back: they must look like the drawings, and the puzzle is proved again on the squares the game will have.

usage, from the repo root: .venv/bin/python -B dev_scripts/water_plant/install_cave.py [--dry] [--look DIR]   (DIR: pictures of every room, as installed)
       .venv/bin/python -B dev_scripts/water_plant/install_cave.py events   the maps' warps, people, items and heaters, and their place in map_groups.json"""
import json
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, os.path.join(HERE, "..", "desalination_plant"), os.path.join(HERE, "..", "tiksi")]
import pack  # noqa: E402    first: it teaches kit.Room to remember its blocks
import kit  # noqa: E402
import cave as C  # noqa: E402
import melt_hall as M  # noqa: E402
import install_site as I  # noqa: E402

SOLID = 1 << 10
MB_DOOR, MB_SOUTH = 0x60, 0x65                                    # as dev_scripts/desalination_plant/install_inside.py
SET, SET_OPENED = "kantu_cave_ice", "kantu_cave_opened"
ROOMS = {"Galleries": "G", "MeltHall": "H", "Spring": "S"}
HEATER_BIT = {"G": (4,), "H": (0, 1, 2, 3), "S": (5,)}                  # which bit of VAR_KANTU_CAVE_HEATERS is which heater: 1 is off


def halls():
    return {"G": M.Galleries(M.GALLERY), "H": M.Hall(), "S": C.Spring()}


def draw(key, h, off):
    """one room, in one setting of its heaters, without people or items: they're sprites"""
    if key == "S":
        m, _ = C.spring(not off, scene=False, tinted=False)
    else:
        h.people, h.items, door = [], [], h.door
        m = C.paint(h, off, puddles=C.PUDDLES[key])
        h.door = door
    m.im.alpha_composite(m.topim)                                   # the steam: nobody can stand on a warm pool, so it can go under them
    m.topim = kit.Image.new("RGBA", m.topim.size)
    m.people = []
    return m


def special(h):
    sp = {h.mat: MB_SOUTH}
    if h.door:
        sp[h.door] = MB_DOOR
    return sp


def cells(h, m, g):
    """the map's squares: block, collision and height"""
    out = []
    for y in range(m.h):
        for x in range(m.w):
            if (x, y) == h.door:
                out.append(g[y][x])                                   # height 0, so that it works as a door
            else:
                out.append(g[y][x] | (SOLID if m.solid[y][x] else 3 << 12))
    return out


OPENING = (9, 1)                                                   # the hole in the first room's back wall: a door to the Galleries


def first_room():
    """the first room from stage 5, as sheet 4 V2 draws it, without the player"""
    m = C.first_room_v2()
    m.im.alpha_composite(m.topim)
    m.topim = kit.Image.new("RGBA", m.topim.size)
    m.people = []
    return m


def opened_set(first):
    """the first room's set: the blocks of gTileset_Cave it uses, with the opening and the machines in the spare palettes"""
    P = kit.pair("cave")
    used = {e >> 12 for y in range(first.h) for x in range(first.w) for e in P.meta(first.base[x, y][1]) if e & 1023 and first.base[x, y][0] == "cave"} - set(range(6))
    pals = {i: [tuple(c) for c in P.pal(i)] for i in used}
    free = [i for i in range(6, 13) if i not in used]
    pk = pack.Pack({**pals, **I.palettes(pack.Pack(pals), [first], free)})
    ids = sorted({first.base[x, y][1] for y in range(first.h) for x in range(first.w) if first.base[x, y][0] == "cave" and first.base[x, y][1] >= 512})
    pk.keep(P, ids)
    pk.kept, pk.home = set(ids), "cave"
    return pk


def first_cells(m, g):
    """the Opened layout's squares. Everything but the opening and the machines must be as the first room's own map has it"""
    old = kit.ROOT + "/data/layouts/KantuCave/map.bin"
    was = struct.unpack("<%dH" % (m.w * m.h), open(old, "rb").read())
    out = []
    for y in range(m.h):
        for x in range(m.w):
            if (x, y) == OPENING:
                out.append(g[y][x])                                   # height 0, so that it works as a door
            elif m.solid[y][x] and not was[y * m.w + x] & SOLID:
                out.append(g[y][x] | SOLID)                           # a machine
            else:
                out.append(g[y][x] | (was[y * m.w + x] & ~1023))     # the old map's wall and height
    return out


def main():
    hs = halls()
    rooms = {}
    for k, h in hs.items():
        bits = len(HEATER_BIT[k])
        for off in range(1 << bits):
            rooms[k, off] = draw(k, hs[k] if k == "S" else halls()[k], off)
    P = kit.pair("cave")
    first = first_room()
    every = list(rooms.values())
    used = {e >> 12 for m in every for y in range(m.h) for x in range(m.w) for e in P.meta(m.base[x, y][1]) if e & 1023 and m.base[x, y][0] == "cave"} - set(range(6))
    heat = [tuple(c) for c in [(0, 0, 0)] + sorted({p[:3] for on in (True, False) for p in C.A.heater(on).get_flattened_data() if p[3]})]
    assert len(heat) <= 16, len(heat)
    HEAT = max(i for i in range(6, 13) if i not in used)              # the heaters' own palette, which the Spring's light doesn't touch
    pals = {i: [tuple(c) for c in P.pal(i)] for i in used}
    pals[HEAT] = heat + [(0, 0, 0)] * (16 - len(heat))
    pk0 = pack.Pack(pals)
    free = [i for i in range(6, 13) if i not in used and i != HEAT]
    pk = pack.Pack({**pals, **I.palettes(pk0, every, free)})
    ids = sorted({m.base[x, y][1] for m in every for y in range(m.h) for x in range(m.w) if m.base[x, y][0] == "cave" and m.base[x, y][1] >= 512})
    pk.keep(P, ids)
    pk.kept, pk.home = set(ids), "cave"
    grids = {}
    for (k, off), m in rooms.items():
        h = hs[k]
        grids[k, off] = pack.pack(pk, m, "%s %d" % (k, off), special(h))
    pk1 = opened_set(first)
    opened = first_cells(first, pack.pack(pk1, first, "Opened", {OPENING: MB_DOOR}))
    print(SET_OPENED, "tiles", sum(t is not None for t in pk1.tiles), "of 496, blocks", len(pk1.meta), "of 511, palettes", sorted(i for i in pk1.pals if i > 5), "squares that don't fit", pk1.why[:8])
    print(SET, "tiles", sum(t is not None for t in pk.tiles), "of 496, blocks", len(pk.meta), "of 511, palettes", sorted(i for i in pk.pals if i > 5), "heaters' palette", HEAT, "squares that don't fit", pk.why[:8])
    if pk.why or pk1.why:
        return 1
    out = {(k, off): cells(hs[k], m, grids[k, off]) for (k, off), m in rooms.items()}
    bad = check(hs, rooms, out)
    if bad or "--dry" in sys.argv:
        return 1 if bad else 0
    pack.write(pk, kit.ROOT + "/data/tilesets/secondary/" + SET)
    pack.write(pk1, kit.ROOT + "/data/tilesets/secondary/" + SET_OPENED)
    for name, k in ROOMS.items():
        d = kit.ROOT + "/data/layouts/KantuCave_" + name
        os.makedirs(d, exist_ok=True)
        v = out[k, 0]
        open(d + "/map.bin", "wb").write(struct.pack("<%dH" % len(v), *v))
        open(d + "/border.bin", "wb").write(struct.pack("<4H", *[v[0] | SOLID] * 4))           # the rock in the corner
    d = kit.ROOT + "/data/layouts/KantuCave_Opened"
    os.makedirs(d, exist_ok=True)
    open(d + "/map.bin", "wb").write(struct.pack("<%dH" % len(opened), *opened))
    open(d + "/border.bin", "wb").write(struct.pack("<4H", *[opened[0] | SOLID] * 4))
    header(hs, rooms, out, HEAT)
    if "--look" in sys.argv:
        for (k, off), v in out.items():
            if off in (0, (1 << len(HEATER_BIT[k])) - 1):
                h = hs[k]
                I.render(v, h.w, h.h, SET).save(sys.argv[sys.argv.index("--look") + 1] + "/%s_%d.png" % (k, off))
        I.render(opened, first.w, first.h, SET_OPENED).save(sys.argv[sys.argv.index("--look") + 1] + "/Opened.png")
    return 0


def check(hs, rooms, out):
    """the squares, drawn from the new set's files once they're written, against the drawing; and the puzzle, on the squares"""
    bad = []
    for (k, off), v in out.items():
        h = hs[k]
        for y in range(h.h):
            for x in range(h.w):
                c = v[y * h.w + x]
                walk = not c & SOLID
                if k == "S" or (x, y) == h.door:
                    continue
                want = h.kind((x, y), off)
                if (x, y) in h.items or any((x, y) == (a, b) for _, a, b, _ in getattr(h, "people", [])):
                    continue
                # what the puzzle says a square is, against what the game will make of it
                if want is None and walk and (x, y) != h.mat:
                    bad.append((k, off, x, y, "should be a wall"))
                if want is not None and not walk:
                    bad.append((k, off, x, y, "should be open"))
    print("squares that disagree with the proof:", len(bad), bad[:8])
    return bad


def header(hs, rooms, out, heat):
    with open(kit.ROOT + "/src/data/kantu_cave.h", "w") as f:
        f.write("// Written by dev_scripts/water_plant/install_cave.py: what each heater changes in Kantu Cave's rooms. Bit n of VAR_KANTU_CAVE_HEATERS is 1 when that heater is off\n\n")
        f.write("#define KANTU_CAVE_HEATERS_PAL %d // the heaters' own palette\n\n" % heat)
        f.write("struct KantuCaveSquare\n{\n    u8 x, y;\n    u8 bit; // the heater, or KANTU_CAVE_ALL_OFF\n    u16 on, off;\n};\n\n#define KANTU_CAVE_ALL_OFF 0xFF // the Melt Hall's warm stream, which only freezes once all four are off\n\n")
        for name, k in ROOMS.items():
            h, bits = hs[k], HEATER_BIT[k]
            base = out[k, 0]
            f.write("static const struct KantuCaveSquare sKantuCave%s[] =\n{\n" % name)
            done = set()
            for i, bit in enumerate(bits):
                v = out[k, 1 << i]
                for j in range(len(base)):
                    if v[j] != base[j]:
                        assert j not in done, (name, j % h.w, j // h.w, "two heaters change one square")
                        done.add(j)
                        f.write("    {%d, %d, %d, 0x%04X, 0x%04X},\n" % (j % h.w, j // h.w, bit, base[j], v[j]))
            last = out[k, (1 << len(bits)) - 1]
            stand = {(x, y + 1) for x, y in h.heaters.values()} | {(x + 1, y + 1) for x, y in h.heaters.values()} | set(h.items) | {(x, y) for _, x, y, _ in h.people} | {h.mat}
            moves = {(x, y) for x, y in stand for off in range(1 << len(bits)) if (out[k, off][y * h.w + x] ^ base[y * h.w + x]) & SOLID or k != "S" and h.kind((x, y), off) != h.kind((x, y), 0)}
            assert not moves, (name, "a heater changes the ground under somebody who stands there", sorted(moves))     # the frost at a heater's foot is only paint
            for j in range(len(base)):
                if j not in done and last[j] != base[j]:
                    f.write("    {%d, %d, KANTU_CAVE_ALL_OFF, 0x%04X, 0x%04X},\n" % (j % h.w, j // h.w, base[j], last[j]))
            f.write("};\n\n")
            # every setting must come out as drawn from the squares above
            for off in range(1 << len(bits)):
                want = out[k, off]
                got = list(base)
                for i in range(len(bits)):
                    if off >> i & 1:
                        for j in range(len(base)):
                            if out[k, 1 << i][j] != base[j]:
                                got[j] = out[k, 1 << i][j]
                if off == (1 << len(bits)) - 1:
                    got = [last[j] if j not in done and last[j] != base[j] else got[j] for j in range(len(base))]
                assert got == want, (name, off, [(j % h.w, j // h.w) for j in range(len(base)) if got[j] != want[j]][:6])
    print("src/data/kantu_cave.h written")


if __name__ == "__main__" and sys.argv[1:2] != ["events"]:
    sys.exit(main())


# ------------------------------------------------------------------ the maps' own files: warps, people, items and heaters
# The Galleries' way in: the opening melted in the first room's back wall (sheet 4 V2), the first room's warp 1
WAY_IN = ("MAP_KANTU_CAVE", 1)
TRAINERS = {"G": ("TRAINER_GRUNT_KANTU_CAVE_1", "TRAINER_GRUNT_KANTU_CAVE_2"), "H": ("TRAINER_GRUNT_KANTU_CAVE_3", "TRAINER_GRUNT_KANTU_CAVE_4")}
ITEMS = {"G": (("ITEM_NEVER_MELT_ICE", "FLAG_ITEM_KANTU_CAVE_NEVER_MELT_ICE"), ("ITEM_MAX_REPEL", "FLAG_ITEM_KANTU_CAVE_MAX_REPEL")), "H": (("ITEM_FULL_RESTORE", "FLAG_ITEM_KANTU_CAVE_FULL_RESTORE"),)}


def events():
    hs = halls()
    order = list(ROOMS)
    for i, (name, k) in enumerate(ROOMS.items()):
        h, n = hs[k], "KantuCave_" + name
        below = WAY_IN if i == 0 else ("MAP_KANTU_CAVE_%s" % {"MeltHall": "MELT_HALL"}.get(order[i - 1], order[i - 1].upper()), 1)
        warps = [{"x": h.mat[0], "y": h.mat[1], "elevation": 3, "dest_map": below[0], "dest_warp_id": str(below[1])}]
        if h.door:
            up = order[i + 1]
            warps.append({"x": h.door[0], "y": h.door[1], "elevation": 0, "dest_map": "MAP_KANTU_CAVE_%s" % {"MeltHall": "MELT_HALL"}.get(up, up.upper()), "dest_warp_id": "0"})
        people = []
        for (sprite, x, y, face), t in zip(h.people, TRAINERS.get(k, ())):
            people.append({"graphics_id": "OBJ_EVENT_GFX_" + ("AQUA_MEMBER_M" if sprite.endswith("_m") else "AQUA_MEMBER_F"), "x": x, "y": y, "elevation": 3, "movement_type": "MOVEMENT_TYPE_FACE_" + face.upper(),
                           "movement_range_x": 0, "movement_range_y": 0, "trainer_type": "TRAINER_TYPE_NORMAL", "trainer_sight_or_berry_tree_id": "1",       # one square: a grunt who walked over would change the puzzle
                           "script": "%s_EventScript_Grunt%s" % (n, t[-1]), "flag": "0"})
        for (x, y), (item, flag) in zip(h.items, ITEMS.get(k, ())):
            people.append({"graphics_id": "OBJ_EVENT_GFX_ITEM_BALL", "x": x, "y": y, "elevation": 3, "movement_type": "MOVEMENT_TYPE_NONE", "movement_range_x": 0, "movement_range_y": 0,
                           "trainer_type": "TRAINER_TYPE_NONE", "trainer_sight_or_berry_tree_id": item, "script": "Common_EventScript_FindItem", "flag": flag})
        signs = []
        for j, (x, y) in h.heaters.items():
            for dx in (0, 1):
                signs.append({"type": "sign", "x": x + dx, "y": y, "elevation": 0, "player_facing_dir": "BG_EVENT_PLAYER_FACING_NORTH", "script": "%s_EventScript_Heater%d" % (n, HEATER_BIT[k][j])})
        j = {"id": "MAP_KANTU_CAVE_%s" % {"MeltHall": "MELT_HALL"}.get(name, name.upper()), "name": n, "layout": "LAYOUT_KANTU_CAVE_%s" % {"MeltHall": "MELT_HALL"}.get(name, name.upper()), "music": "MUS_SEALED_CHAMBER",
             "region_map_section": "MAPSEC_KANTU_CAVE", "requires_flash": False, "weather": "WEATHER_NONE", "map_type": "MAP_TYPE_UNDERGROUND", "allow_cycling": False, "allow_escaping": True,
             "allow_running": True, "show_map_name": False, "battle_scene": "MAP_BATTLE_SCENE_NORMAL", "connections": None, "object_events": people, "warp_events": warps, "coord_events": [],
             "bg_events": signs, "region": "REGION_HOENN"}
        os.makedirs(kit.ROOT + "/data/maps/" + n, exist_ok=True)
        open(kit.ROOT + "/data/maps/%s/map.json" % n, "w").write(json.dumps(j, indent=2) + "\n")
        print(n, j["id"], len(people), "people and items,", len(signs), "heater signs,", len(warps), "warps")
    p = kit.ROOT + "/data/maps/map_groups.json"
    g = json.load(open(p))
    for name in ROOMS:
        if "KantuCave_" + name not in g["gMapGroup_KantuPeak"]:
            g["gMapGroup_KantuPeak"].append("KantuCave_" + name)
    open(p, "w").write(json.dumps(g, indent=2) + "\n")


if __name__ == "__main__" and sys.argv[1:2] == ["events"]:
    events()
