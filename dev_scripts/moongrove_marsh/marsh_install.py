"""Writes what build.py made. Run it through build.py --write, and never after the maps have been edited in Porymap."""
import json
import os
import re
import struct

from PIL import Image

import __main__ as B
import marsh_maze as Z

ROOT = B.ROOT
TS = os.path.join(ROOT, "data/tilesets/secondary/moongrove_marsh")
GROUP = "gMapGroup_MoongroveMarsh"
FOG = "WEATHER_FOG_HORIZONTAL"


def path(*p):
    return os.path.join(ROOT, *p)


def put(p, text):
    os.makedirs(os.path.dirname(path(p)), exist_ok=True)
    open(path(p), "w").write(text)


def once(p, mark, old, new):
    """add new after old, unless mark's there already"""
    s = open(path(p)).read()
    if mark not in s:
        assert s.count(old) == 1, (p, old, s.count(old))
        open(path(p), "w").write(s.replace(old, old + new))


def const(name, k):
    return k + re.sub(r"(?<=[a-z0-9])(?=[A-Z])", "_", name).upper().replace("__", "_")


def tileset(P):
    os.makedirs(os.path.join(TS, "palettes"), exist_ok=True)
    for i in range(16):
        cols = [tuple(c) for c in P.pals.get(i, [])][:16]
        cols += [(0, 0, 0)] * (16 - len(cols))
        open(os.path.join(TS, "palettes", "%02d.pal" % i), "w", newline="").write("JASC-PAL\r\n0100\r\n16\r\n" + "".join("%d %d %d\r\n" % c for c in cols))
    cur = Image.open(path("data/tilesets/secondary/pacifidlog/anim/water_currents/0.png"))
    img = Image.new("P", (128, (B.TILES + 15) // 16 * 8), 0)
    img.putpalette([v for c in (list(P.pals[7]) + [(0, 0, 0)] * 16)[:16] for v in c] * 16)
    for n in range(B.TILES):
        k = n - B.CURRENT_SLOT
        t = P.tiles.get(n) if k < 0 else [[cur.getpixel((k % 2 * 8 + x, k // 2 * 8 + y)) & 15 for x in range(8)] for y in range(8)]
        if t:
            for y in range(8):
                for x in range(8):
                    img.putpixel((n % 16 * 8 + x, n // 16 * 8 + y), t[y][x])
    img.save(os.path.join(TS, "tiles.png"), bits=4)
    n = max(P.metas) + 1
    open(os.path.join(TS, "metatiles.bin"), "wb").write(b"".join(struct.pack("<8H", *P.metas.get(m, [0] * 8)) for m in range(0x200, n)))
    open(os.path.join(TS, "metatile_attributes.bin"), "wb").write(b"".join(struct.pack("<H", P.attrs.get(m, 0)) for m in range(0x200, n)))
    d = "data/tilesets/secondary/moongrove_marsh/"
    pals = "".join('    INCGFX_U16("%spalettes/%02d.pal", ".gbapal"),\n' % (d, i) for i in range(16))
    end = "extern const struct Tileset gTileset_MoongroveGym;\n"
    once("include/tilesets.h", "gTileset_MoongroveMarsh;", end, "extern const struct Tileset gTileset_MoongroveMarsh;\n")
    p = path("src/data/tilesets/graphics.h")
    s = open(p).read()
    if "MoongroveMarsh" not in s:
        style = re.search(r"const u16 gTilesetPalettes_MoongroveGym\[\]\[16\] =\n\{\n.*?\n\};\n", s, re.S).group(0)
        s = s.replace(style, style + '\nconst u32 gTilesetTiles_MoongroveMarsh[] = INCGFX_U32("%stiles.png", ".4bpp.fastSmol", "-num_tiles 504 -Wnum_tiles");\n\n' % d
                      + style.replace("MoongroveGym", "MoongroveMarsh").replace("moongrove_gym", "moongrove_marsh"), 1)
        open(p, "w").write(s)
    p = path("src/data/tilesets/headers.h")
    s = open(p).read()
    if "MoongroveMarsh" not in s:
        h = re.search(r"const struct Tileset gTileset_MoongroveGym =\n\{.*?\n\};\n", s, re.S).group(0)
        s = s.replace(h, h + "\n" + h.replace("MoongroveGym", "MoongroveMarsh").replace("InitTilesetAnim_MoongroveMarsh", "InitTilesetAnim_MoongroveGym"), 1)
        open(p, "w").write(s)
    once("src/data/tilesets/metatiles.h", "MoongroveMarsh", 'const u16 gMetatileAttributes_MoongroveGym[] = INCBIN_U16("data/tilesets/secondary/moongrove_gym/metatile_attributes.bin");\n',
         '\nconst u16 gMetatiles_MoongroveMarsh[] = INCBIN_U16("%smetatiles.bin");\nconst u16 gMetatileAttributes_MoongroveMarsh[] = INCBIN_U16("%smetatile_attributes.bin");\n' % (d, d))


def person(gfx, x, y, script, move="MOVEMENT_TYPE_FACE_DOWN", local=None, flag="0", elevation=3, sight=None, item="0"):
    o = {"local_id": local} if local else {}
    o.update(graphics_id=gfx, x=x, y=y, elevation=elevation, movement_type=move, movement_range_x=0, movement_range_y=0,
             trainer_type="TRAINER_TYPE_NORMAL" if sight else "TRAINER_TYPE_NONE", trainer_sight_or_berry_tree_id=str(sight) if sight else item, script=script, flag=flag)
    return o


def ball(x, y, item, flag):
    return person("OBJ_EVENT_GFX_ITEM_BALL", x, y, "Common_EventScript_FindItem", "MOVEMENT_TYPE_NONE", flag=flag, item=item)


def warp(x, y, dest, n):
    return dict(x=x, y=y, elevation=3, dest_map=dest, dest_warp_id=str(n))


def sign(x, y, script):
    return dict(type="sign", x=x, y=y, elevation=0, player_facing_dir="BG_EVENT_PLAYER_FACING_ANY", script=script)


ROWERS = [("FISHERMAN", "Kelvin"), ("RANGER_F", "Suria"), ("HIKER", "Bakar")]
ITEMS = {(2, 3): "DAMP_ROCK", (6, 9): "DUSK_STONE", (4, 7): "BLACK_SLUDGE", (5, 5): "PRISM_SCALE",
         (0, 9): "TOXIC_ORB", (11, 5): "ABILITY_CAPSULE", (0, 1): "SHINY_STONE", (9, 10): "PP_MAX"}


def rowers(m):
    """three boats in rooms on the way to the far finds, each looking down an open reach. Nobody's shut in or shut out by one"""
    out, taken = [], set()
    start = ("foot", None, Z.MOORING)
    cand = []
    for (x, y), c in sorted(m.cell.items()):
        if c != "." or (x - Z.OX) // 2 % 2 == 0 or Z.ROW_OF[y] % 2 == 0:
            continue
        for face, d in Z.STEP.items():
            see = [(x + d[0] * k, y + d[1] * k) for k in range(1, 5)]
            if all(m.cell.get(p) == "." for p in see):
                cand.append(((x, y), face, see))
    seen, _, bank = m.explore("high", lambda b: [("foot", b[Z.HOME], Z.MOORING)])
    for want in (45, 85, 140):
        for (p, face, see) in sorted(cand, key=lambda c: abs(seen.get(("boat", c[0]), 999) - want)):
            near = any(abs(p[0] - q[0]) + abs(p[1] - q[1]) < 16 for q in taken)
            if near or not m.sound(block=taken | {p}):
                continue
            taken.add(p)
            out.append((p, face))
            break
    assert len(out) == 3
    m.sound()
    return out


def write(scenes, P, border, labels):
    marsh = scenes[0]
    m = marsh.m
    tileset(P)
    L = json.load(open(path("data/layouts/layouts.json")))
    for s, name in zip(scenes, B.NAMES):
        d = "data/layouts/" + name
        os.makedirs(path(d), exist_ok=True)
        open(path(d, "map.bin"), "wb").write(struct.pack("<%dH" % len(s.cells), *s.cells))
        open(path(d, "border.bin"), "wb").write(struct.pack("<4H", *border))
        e = dict(id=const(name, "LAYOUT_"), name=name + "_Layout", width=s.w, height=s.h, primary_tileset="gTileset_General", secondary_tileset="gTileset_MoongroveMarsh",
                 border_filepath=d + "/border.bin", blockdata_filepath=d + "/map.bin", layout_version="emerald")
        old = [i for i, l in enumerate(L["layouts"]) if l.get("id") == e["id"]]
        if old:
            L["layouts"][old[0]] = e
        else:
            L["layouts"].append(e)
    put("data/layouts/layouts.json", json.dumps(L, indent=2, ensure_ascii=False) + "\n")
    G = json.load(open(path("data/maps/map_groups.json")))
    if GROUP not in G["group_order"]:
        G["group_order"].append(GROUP)
    G[GROUP] = B.NAMES[1:]
    put("data/maps/map_groups.json", json.dumps(G, indent=2, ensure_ascii=False) + "\n")

    # the way into each grove: (map, the square under the seam's left half, the boat's berth)
    ways = [(B.NAMES[1], (min(m.island())[0] + 2, min(m.island())[1]), m.berth(m.island()))]
    for n, k in ((2, "grove2"), (3, "grove3")):
        e = next(e for e in m.jobs if m.jobs[e] == k)
        ways.append((B.NAMES[n], min(m.banks()[e]), m.berth(m.banks()[e])))
    S = "MoongroveMarsh_EventScript_"
    people = [person("OBJ_EVENT_GFX_ROWBOAT", *Z.MOORING, S + "Boat", "MOVEMENT_TYPE_FACE_UP", "LOCALID_MOONGROVE_MARSH_BOAT", "FLAG_MOONGROVE_GYM_IN_BOAT", 1),
              person("OBJ_EVENT_GFX_FISHERMAN", 12, 23, S + "Route1", "MOVEMENT_TYPE_FACE_RIGHT"),
              person("OBJ_EVENT_GFX_HEX_MANIAC", 4, 18, S + "Route2", "MOVEMENT_TYPE_LOOK_AROUND")]
    for (p, face), (gfx, name) in zip(rowers(m), ROWERS):
        people.append(person("OBJ_EVENT_GFX_ROWER_" + gfx, *p, S + name, {"n": "MOVEMENT_TYPE_FACE_UP", "s": "MOVEMENT_TYPE_FACE_DOWN", "w": "MOVEMENT_TYPE_FACE_LEFT",
                                                                       "e": "MOVEMENT_TYPE_FACE_RIGHT"}[face], elevation=1, sight=4))
    for e, item in ITEMS.items():                                           # on the square furthest from the way in
        assert m.jobs[e] in ("open", "high", "low"), e
        (r,) = m.links[e]
        dx, dy = r[0] - e[0], r[1] - e[1]
        x, y = max(m.banks()[e], key=lambda p: -p[0] * dx - p[1] * dy)
        people.append(ball(x, y, "ITEM_" + item, "FLAG_ITEM_MOONGROVE_MARSH_" + item))
    j = json.load(open(path("data/maps/MoongroveMarsh/map.json")))
    j.update(weather=FOG, object_events=people, coord_events=[],
             warp_events=[warp(1, 20, "MAP_MOONGROVE_CITY_MOONGROVE_MARSH_GATEWAY", 1)] + [warp(*at, const(n, "MAP_"), 0) for n, at, _ in ways],
             bg_events=[sign(5, 19, S + "Sign"), sign(11, 19, S + "TideBoard")])
    put("data/maps/MoongroveMarsh/map.json", json.dumps(j, indent=2, ensure_ascii=False) + "\n")
    residents = [("SLIGGOO", (11, 8), (5, 6), "LEFTOVERS"), ("DHELMISE", (10, 6), (6, 7), "REAPER_CLOTH"), ("TREVENANT", (9, 5), (11, 3), "SWAMPERTITE")]
    for k, (n, _, _) in enumerate(ways):
        species, at, spot, item = residents[k]
        full = n + "_EventScript_"
        short = n.split("_")[1][:-5].upper()
        folk = [person("OBJ_EVENT_GFX_SPECIES(%s)" % species, *at, full + species.title(), local="LOCALID_%s_GROVE_%s" % (short, species), flag="FLAG_TEMP_11"),
                ball(*spot, "ITEM_" + item, "FLAG_ITEM_%s_GROVE_%s" % (short, item))]
        if species == "DHELMISE":
            folk.append(person("OBJ_EVENT_GFX_ROWBOAT", 12, 6, full + "Wreck", "MOVEMENT_TYPE_FACE_LEFT"))
        g = dict(j, id=const(n, "MAP_"), name=n, layout=const(n, "LAYOUT_"), show_map_name=False, connections=None, object_events=folk, bg_events=[],
                 warp_events=[warp(x, scenes[k + 1].h - 1, "MAP_MOONGROVE_MARSH", k + 1) for x in (9, 10)])
        put("data/maps/%s/map.json" % n, json.dumps(g, indent=2, ensure_ascii=False) + "\n")
        once("data/event_scripts.s", "data/maps/%s/" % n, '\t.include "data/maps/AbandonedManor_Attic/scripts.inc"\n', '\t.include "data/maps/%s/scripts.inc"\n' % n)

    cur = {">": "East", "<": "West", "^": "North", "v": "South"}
    put("src/data/moongrove_marsh.h", "// Made by dev_scripts/moongrove_marsh/build.py from marsh_maze.py\n\nstatic const struct MarshRace sMarshRaces[] =\n{\n"
        + "".join("    {%d, %d, METATILE_MoongroveMarsh_Current_%s},\n" % (x, y, cur[c]) for x, y, c in B.tide_table(marsh))
        + "};\n\nstatic const struct MarshBerth sMarshBerths[] =\n{\n"
        + "".join("    {%s, %d, %d},\n" % (const(n, "MAP_"), *b) for n, _, b in ways) + "};\n")
    p = path("include/constants/metatile_labels.h")
    s = re.sub(r"// gTileset_MoongroveMarsh\n(#define .*\n)*\n", "", open(p).read())
    s = s.replace("// gTileset_Mossdeep\n", "// gTileset_MoongroveMarsh\n" + "".join("#define METATILE_MoongroveMarsh_%-14s 0x%03X\n" % kv for kv in sorted(labels.items())) + "\n// gTileset_Mossdeep\n", 1)
    open(p, "w").write(s)
    p = path("src/hidden_grotto.c")
    s = open(p).read()
    if "MOONGROVE_MARSH" not in s:
        rows = "".join("    {MAP_MOONGROVE_MARSH, %d, %d, %d, %d, %s, 9, %d, 0, NULL},\n" % (x, y - 1, x + 1, y - 1, const(n, "MAP_"), scenes[1].h - 2) for n, (x, y), _ in ways)
        mark = "    {MAP_HOLON_MIRAGE_FOREST_EAST, 22, 0, 23, 0, MAP_HOLON_FARAWAY_FOREST, 22, 38, FLAG_HOLON_FABA_DEFEATED, NULL},\n"
        assert mark in s
        open(p, "w").write(s.replace(mark, mark + "    // Moongrove Marsh: three groves in the willows (dev_scripts/moongrove_marsh), always open\n" + rows))
    print("people:", [(o["graphics_id"], o["x"], o["y"], o["movement_type"]) for o in people])
