"""Install the Inka City Gym (Frea): the four halls of design A, from the same code that drew the approved sheets (paint.py, crane.py).

  data/tilesets/secondary/inka_gym/        the Gym's tileset, used with gTileset_Building; Cold Storage's palettes, no new ones
  data/layouts/InkaCity_Gym*/              map.bin and border.bin of each hall, machines at their first positions
  graphics/inka_gym/                       crane, container and platform sprites for what moves
  src/data/inka_gym.h                      the halls as data for src/inka_gym.c, and its metatile ids
  data/maps/InkaCity_Gym*/map.json         only with --maps: don't use it after editing them in Porymap

Registration (layouts, tileset headers, map group, script includes) is added once and left alone after that.
usage: YARD=<solver> .venv/bin/python -B dev_scripts/inka_gym/install.py [--maps]   (close Porymap first)"""
import json
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
import art  # noqa: E402
import crane  # noqa: E402
import kit  # noqa: E402
import paint  # noqa: E402
from PIL import Image  # noqa: E402

ROOT = kit.ROOT
sys.path.insert(0, os.path.join(ROOT, "dev_scripts", "rail_tileset"))
import tsio  # noqa: E402
HALLS = (1, 2, 3, 4)
SKY = paint.SKY
ELEV = (3, 4, 6, 8)                                       # heights 0-3, as sElevOfHeight in src/inka_gym.c
MT = {lab: 0x200 + i for lab, i in paint.ID.items()}
name = lambda i: "InkaCity_Gym" + ("" if i == 1 else f"_Hall{i}")      # noqa: E731
ident = lambda i: "INKA_CITY_GYM" + ("" if i == 1 else f"_HALL{i}")    # noqa: E731
p = lambda *a: os.path.join(ROOT, *a)                                  # noqa: E731
# who stands where, in the order of the hall files' npc lines
PEOPLE = {1: [("PORT_WORKER", "KokLeong")], 2: [("SCIENTIST_1", "Anand"), ("EXECUTIVE", "Terence")],
          3: [("SAILOR", "Iskandar"), ("PORT_WORKER", "Muthu")], 4: [("FREA", "Leader"), ("SCIENTIST_1", "YongSheng"), ("EXECUTIVE", "Farid")]}
GUIDE = (4, 15)                                           # Hall 1, floor, out of the way


def world(i):
    w = paint.World(os.path.join(HERE, "halls", f"a{i}.txt"))
    mark = {}
    for c in w.cr:                                        # yellow corners of the set-down bays, as on the sheets
        for x, y, lv, _ in c["p"]:
            if lv == 0:
                for n, dx, dy in (("NW", -1, -1), ("NE", 1, -1), ("SW", -1, 1), ("SE", 1, 1)):
                    if 0 < x + dx < w.w - 1 and 0 < y + dy < w.d - 1 and w.t[y + dy][x + dx] == ".":
                        mark[x + dx, y + dy] = n
    w.marks = mark
    return w


def installed(w):
    """map.bin's cells: the first positions, but plain wall where a load stands in front of it, as the game repaints walls from map.bin"""
    cells = paint.cells(w, w.state())
    v = object.__new__(paint.World)
    v.__dict__.update(w.__dict__, cr=[], loose=[], kinds=[])
    empty = paint.cells(v, dict(w.state(), pose=[], loose=[]))
    return {q: empty[q] if empty[q].startswith(("Wall", "Door", "Cap")) else lab for q, lab in cells.items()}


def once(path, marker, edit):
    s = open(p(path)).read()
    if marker not in s:
        open(p(path), "w").write(edit(s))


def tileset():
    ts = p("data/tilesets/secondary/inka_gym")
    os.makedirs(ts + "/palettes", exist_ok=True)
    pk = paint.PK
    n = max(pk.bank.tiles) + 1
    im = Image.new("P", (128, (n + 15) // 16 * 8), 0)
    im.putpalette([v for c in (list(pk.palettes[6]) + [(0, 0, 0)] * 16)[:16] for v in c])
    px = im.load()
    for i, t in pk.bank.tiles.items():
        for y in range(8):
            for x in range(8):
                px[i % 16 * 8 + x, i // 16 * 8 + y] = t[y][x]
    im.save(ts + "/tiles.png", bits=4)
    open(ts + "/metatiles.bin", "wb").write(b"".join(struct.pack("<8H", *m) for m in paint.DATA))
    open(ts + "/metatile_attributes.bin", "wb").write(struct.pack("<%dH" % len(paint.ATTRS), *paint.ATTRS))
    for s in range(16):
        kit.write_pal(f"{ts}/palettes/{s:02d}.pal", pk.palettes.get(s, [(0, 0, 0)]))
    assert n <= 512 and len(paint.DATA) <= 512

    ren = lambda s: s.replace("ColdStorage", "InkaGym").replace("cold_storage", "inka_gym")     # noqa: E731

    def graphics(g):
        i = g.index("const u16 gTilesetPalettes_ColdStorage[][16]")
        blk = g[i:g.index("};", i) + 3]
        return g.replace(blk, blk + '\n// Inka City Gym: dev_scripts/inka_gym/install.py\nconst u32 gTilesetTiles_InkaGym[] = INCGFX_U32("data/tilesets/secondary/inka_gym/tiles.png", ".4bpp.fastSmol");\n\n' + ren(blk))

    def after(first, nxt):
        def f(m):
            i = m.rindex("\n", 0, m.index(first)) + 1
            j = m.index(nxt)
            return m[:j] + ren(m[i:j]) + m[j:]
        return f
    once("src/data/tilesets/graphics.h", "InkaGym", graphics)
    once("src/data/tilesets/metatiles.h", "InkaGym", after("gMetatiles_ColdStorage[]", "const u16 gMetatiles_PokemonFanClub"))
    once("src/data/tilesets/headers.h", "InkaGym", after("const struct Tileset gTileset_ColdStorage", "const struct Tileset gTileset_PokemonFanClub"))
    print("tileset:", n, "tiles,", len(paint.DATA), "metatiles")


def layouts(ws):
    for i, w in ws.items():
        cells = installed(w)
        out = []
        for y in range(w.d + SKY):
            for x in range(w.w):
                lab = cells[x, y - SKY]
                solid = lab != "Door_Lower" and lab.startswith(("Cap", "Wall", "Void", "Panel", "Mast", "Pit", "Pool", "Track", "Side", "Door"))
                out.append(MT[lab] | (0x0400 if solid else 0x0000 if lab == "Door_Lower" else 0x3000))      # src/inka_gym.c decides inside the yard
        d = p("data/layouts", name(i))
        os.makedirs(d, exist_ok=True)
        open(d + "/map.bin", "wb").write(struct.pack("<%dH" % len(out), *out))
        open(d + "/border.bin", "wb").write(struct.pack("<4H", *[MT["Void"] | 0x400] * 4))
    f = p("data/layouts/layouts.json")
    lj = json.load(open(f))
    have = {a.get("id") for a in lj["layouts"]}
    for i, w in ws.items():
        if "LAYOUT_" + ident(i) not in have:
            lj["layouts"].append({"id": "LAYOUT_" + ident(i), "name": name(i) + "_Layout", "layout_version": "emerald", "width": w.w, "height": w.d + SKY,
                                  "primary_tileset": "gTileset_Building", "secondary_tileset": "gTileset_InkaGym",
                                  "border_filepath": f"data/layouts/{name(i)}/border.bin", "blockdata_filepath": f"data/layouts/{name(i)}/map.bin"})
    open(f, "w").write(json.dumps(lj, indent=2) + "\n")


def sprites():
    gd = p("graphics/inka_gym")
    os.makedirs(gd, exist_ok=True)

    def save(im, pal, nm):
        pal = (list(pal) + [(0, 0, 0)] * 16)[:16]
        o = Image.new("P", im.size, 0)
        o.putpalette([v for c in pal for v in c])
        a, b = im.load(), o.load()
        for y in range(im.height):
            for x in range(im.width):
                if a[x, y][3]:
                    b[x, y] = pal.index(a[x, y][:3], 1)
        o.save(f"{gd}/{nm}.png", bits=4)

    def rgba(a, ww, hh, ox, oy):
        im = new(ww, hh)
        q = im.load()
        for y in range(a.h):
            for x in range(a.w):
                if a.px[y][x]:
                    q[ox + x, oy + y] = a.px[y][x] + (255,)
        return im
    new = lambda a, b: Image.new("RGBA", (a, b), (0, 0, 0, 0))            # noqa: E731
    amb = [(0, 0, 0)] + list(art.A.C_AMBER.values())
    for nm, size, a in (("jib_e", (64, 32), (0, 16, 1, 0, 62)), ("jib_n", (32, 64), (16, 63, 0, -1, 60)), ("jib_s", (32, 64), (16, 0, 0, 1, 56))):
        i = new(*size)
        crane.girder(i, *a)
        save(i, amb, nm)
    i = new(32, 32)
    crane.cab(i, 16, 8)
    save(i, amb, "cab")
    i = new(16, 32)
    q = i.load()
    for y in range(20):
        q[5, y] = q[10, y] = art.A.C_AMBER["n"] + (255,)
    for yy, c in ((20, "l"), (21, "M"), (22, "d"), (23, "K")):
        for x in range(2, 14):
            q[x, yy] = art.A.C_AMBER[c] + (255,)
    save(i, amb, "hook")
    for k, kind in art.KINDS.items():
        pal = [(0, 0, 0)] + list(art.LEG[kind].values())
        save(rgba(art.box_h(kind), 64, 32, 8, 0), pal, f"box{k}_h"), save(rgba(art.box_v(kind), 32, 64, 8, 0), pal, f"box{k}_v")
    i = new(16, 64)
    for k, d in enumerate("NESW"):
        i.alpha_composite(rgba(art.platform(d), 16, 16, 0, 0), (0, k * 16))
    save(i, [(0, 0, 0)] + list(art.F.values()), "platform")


def header(ws):
    br = lambda a: "{" + ", ".join(map(str, a)) + "}"                      # noqa: E731
    h = ["// Written by dev_scripts/inka_gym/install.py: don't edit by hand.", "", f"#define YARD_OY {SKY}                                          // map rows of wall above the yard"]
    for nm, lab in dict(FLOOR="Floor", FLOOR_UNDER="Floor_Under", ICE="Ice", ICE_B="Ice_B", BAY="Bay_NW", TRACK="Track_", PIT="Pit_", POOL="Pool_", BOX="Long_H_Top_L",
                        MAST_FOOT="Mast_Foot", MAST_SHAFT="Mast_Shaft", MAST_TOP="Mast_Top", SIDE_MID="SideMid_", SIDE_FOOT="SideFoot_", DECK="Deck1_",
                        PLATFORM="Platform_N", BELT="Belt_N").items():
        h.append(f"#define MT_{nm} 0x{MT[lab]:X}")
    h += ["", "static const struct InkaHall", "{", "    u16 map;", "    bool8 door;                                             // a doorway on from here, in the wall behind (gx, gy)",
          "    struct YWorld yard;", "    struct YState init;", "} sHalls[] =", "{"]
    for i, w in ws.items():
        (gx, gy, gh), (sx, sy, sh) = w.goal, w.start
        h += ["    {", f"        .map = MAP_{ident(i)},", f"        .door = {'TRUE' if gy == 1 else 'FALSE'},", "        .yard =", "        {",
              f"            .w = {w.w}, .d = {w.d},", "            .t =", "            {"] + [f'                "{r}",' for r in w.t] + ["            },",
              f"            .nLad = {len(w.lad)}, .lad = {br(map(br, w.lad))}," if w.lad else "",
              f"            .nCr = {len(w.cr)}, .cr =", "            {"] + \
             ["                " + br((c["x"], c["y"], len(c["p"]), c["kind"], br(map(br, c["p"])))) + "," for c in w.cr] + ["            },",
              f"            .nLo = {len(w.loose)}, .looseKind = {br(q[0] for q in w.loose)}," if w.loose else "",
              f"            .nPl = {len(w.pl)}, .pl = {br(br(q[:2]) for q in w.pl)}," if w.pl else "",
              f"            .nCon = {len(w.con)}, .con = {br(map(br, w.con))},",
              f"            .nNpc = 1, .npc = {{{{{w.term[0][0]}, {w.term[0][1]}, 0}}}},                        // the terminal",
              f"            .beltDir = {br(w.belt)},", f"            .sx = {sx}, .sy = {sy}, .sh = {sh}, .gx = {gx}, .gy = {gy}, .gh = {gh},", "        },",
              "        .init = {.pose = %s%s%s}," % (br(c["at"] for c in w.cr), ", .loose = " + br(br(q[1:]) for q in w.loose) if w.loose else "",
                                                     ", .pl = " + br(br(q[2:]) for q in w.pl) if w.pl else ""), "    },"]
    h += ["};", ""]
    open(p("src/data/inka_gym.h"), "w").write("\n".join(a for a in h if a != "" or True).replace("\n\n            .n", "\n            .n").replace("\n\n        .init", "\n        .init"))


def maps(ws):
    for i, w in ws.items():
        row = lambda y, h: y - h + SKY                                    # noqa: E731
        dirs, sight, obs = dict(w.face), dict(w.sight), []
        for k, ((x, y, h), (gfx, who)) in enumerate(zip(w.npc, PEOPLE[i])):
            obs.append(dict(graphics_id="OBJ_EVENT_GFX_" + gfx, x=x, y=row(y, h), elevation=ELEV[h], movement_type="MOVEMENT_TYPE_FACE_" + ("UP", "RIGHT", "DOWN", "LEFT")[dirs[k]],
                            movement_range_x=0, movement_range_y=0, trainer_type="TRAINER_TYPE_NORMAL" if k in sight else "TRAINER_TYPE_NONE",
                            trainer_sight_or_berry_tree_id=str(sight.get(k, 0)), script="InkaCity_Gym_EventScript_" + who, flag="0"))
        warps = [dict(x=w.start[0], y=w.d - 1 + SKY, elevation=0, dest_map="MAP_INKA_CITY" if i == 1 else "MAP_" + ident(i - 1), dest_warp_id="4" if i == 1 else "1")]
        if i < 4:
            warps.append(dict(x=w.goal[0], y=SKY - w.goal[2], elevation=0, dest_map="MAP_" + ident(i + 1), dest_warp_id="0"))
        sign = lambda x, y, s: dict(type="sign", x=x, y=y, elevation=0, player_facing_dir="BG_EVENT_PLAYER_FACING_NORTH", script="InkaCity_Gym_EventScript_" + s)   # noqa: E731
        signs = [sign(c[0], row(c[1], c[2]), f"Control{k}") for k, c in enumerate(w.con)] + [sign(*w.term[0][:1], row(w.term[0][1], 0), f"Terminal{i}")]
        if i == 1:
            obs.append(dict(obs[0], graphics_id="OBJ_EVENT_GFX_GYM_GUY", x=GUIDE[0], y=row(GUIDE[1], 0), elevation=3, movement_type="MOVEMENT_TYPE_FACE_LEFT",
                            trainer_type="TRAINER_TYPE_NONE", trainer_sight_or_berry_tree_id="0", script="InkaCity_Gym_EventScript_Guide"))
        d = dict(id="MAP_" + ident(i), name=name(i), layout="LAYOUT_" + ident(i), music="MUS_GYM", region="REGION_HOENN", region_map_section="MAPSEC_INKA_CITY",
                 requires_flash=False, weather="WEATHER_NONE", map_type="MAP_TYPE_INDOOR", allow_cycling=False, allow_escaping=False, allow_running=False,
                 show_map_name=False, battle_scene="MAP_BATTLE_SCENE_GYM", connections=None, object_events=obs, warp_events=warps, coord_events=[], bg_events=signs)
        os.makedirs(p("data/maps", name(i)), exist_ok=True)
        open(p("data/maps", name(i), "map.json"), "w").write(json.dumps(d, indent=2) + "\n")


def register():
    f = p("data/maps/map_groups.json")
    g = json.load(open(f))
    if "gMapGroup_InkaGym" not in g:                      # last, so no other map's number changes
        g["group_order"].append("gMapGroup_InkaGym")
        g["gMapGroup_InkaGym"] = [name(i) for i in HALLS[1:]]
        open(f, "w").write(json.dumps(g, indent=2) + "\n")
    last = '\t.include "data/maps/ChanguCity_Gym_6F/scripts.inc"\n'
    once("data/event_scripts.s", "InkaCity_Gym_Hall2", lambda s: s.replace(last, last + "".join(f'\n\t.include "data/maps/{name(i)}/scripts.inc"\n' for i in HALLS[1:])))


def check(ws):
    """renders the installed files back and compares them with the sheets' own drawing"""
    pair = tsio.Pair("primary/building", "secondary/inka_gym")
    bad = 0
    for i, w in ws.items():
        raw = open(p("data/layouts", name(i), "map.bin"), "rb").read()
        im = Image.new("RGB", (w.w * 16, (w.d + SKY) * 16))
        for k, c in enumerate(struct.unpack("<%dH" % (len(raw) // 2), raw)):
            pair.render_meta(im, c & 0x3FF, k % w.w * 16, k // w.w * 16)
        want = paint.render(w, w.state(), cranes=False).convert("RGB")
        bare = installed(w)
        for (x, y), lab in paint.cells(w, w.state()).items():
            if bare[x, y] != lab:                 # a load in front of the wall: the game draws it when the map loads
                im.paste(want.crop((x * 16, (y + SKY) * 16, x * 16 + 16, (y + SKY) * 16 + 16)), (x * 16, (y + SKY) * 16))
        bad += sum(any(a >> 3 != b >> 3 for a, b in zip(q, r)) for q, r in zip(im.get_flattened_data(), want.get_flattened_data()))
        if os.environ.get("OUT"):
            im.save(os.path.join(os.environ["OUT"], f"installed_{i}.png"))
    print("installed files match the approved drawing" if not bad else f"installed files DIFFER in {bad} pixels")


if __name__ == "__main__":
    W = {i: world(i) for i in HALLS}
    tileset(), layouts(W), sprites(), header(W), register()
    if "--maps" in sys.argv:
        maps(W)
    check(W)
