"""Builds the Inka Gym prototype into a THROWAWAY copy of the repo: install_proto.py <clone> <world.txt>
Writes the tileset, one yard as the Gym's map, crane sprites, the C engine and its hooks. Never run it on the real tree."""
import json
import os
import re
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
import art  # noqa: E402
import crane  # noqa: E402
import kit  # noqa: E402
import paint  # noqa: E402
from PIL import Image  # noqa: E402

CL, WORLD = os.path.abspath(sys.argv[1]), sys.argv[2]
assert "scratchpad" in CL, "prototype only"
p = lambda *a: os.path.join(CL, *a)                                   # noqa: E731


def sub(path, old, new, once=True):
    s = open(p(path)).read()
    if new in s:
        return
    assert old in s, (path, old[:60])
    open(p(path), "w").write(s.replace(old, new, 1 if once else -1))


# ---- tileset
ts = p("data/tilesets/secondary/inka_gym")
os.makedirs(ts + "/palettes", exist_ok=True)
pk = paint.PK
n = max(pk.bank.tiles) + 1
im = Image.new("P", (128, (n + 15) // 16 * 8), 0)
im.putpalette([v for c in list(pk.palettes[6]) + [(0, 0, 0)] * (16 - len(pk.palettes[6])) for v in c])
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
g = open(p("src/data/tilesets/graphics.h")).read()
if "InkaGym" not in g:
    i = g.index("const u16 gTilesetPalettes_ColdStorage[][16]")
    blk = g[i:g.index("};", i) + 3]
    g = g.replace(blk, blk + "\n" + 'const u32 gTilesetTiles_InkaGym[] = INCGFX_U32("data/tilesets/secondary/inka_gym/tiles.png", ".4bpp.fastSmol");\n' + blk.replace("ColdStorage", "InkaGym").replace("cold_storage", "inka_gym"))
    open(p("src/data/tilesets/graphics.h"), "w").write(g)
for f, a in (("metatiles.h", "const u16 gMetatiles_PokemonFanClub"), ("headers.h", "const struct Tileset gTileset_PokemonFanClub")):
    m = open(p("src/data/tilesets/" + f)).read()
    if "InkaGym" not in m:
        i = m.index("gMetatiles_ColdStorage[]" if f == "metatiles.h" else "const struct Tileset gTileset_ColdStorage")
        i = m.rindex("\n", 0, i) + 1
        j = m.index(a)
        m = m[:j] + m[i:j].replace("ColdStorage", "InkaGym").replace("cold_storage", "inka_gym") + m[j:]
        open(p("src/data/tilesets/" + f), "w").write(m)
for f in ("include/tilesets.h", "src/data/tilesets/headers.h"):
    if os.path.exists(p(f)) and "extern const struct Tileset gTileset_ColdStorage" in open(p(f)).read():
        sub(f, "extern const struct Tileset gTileset_ColdStorage;", "extern const struct Tileset gTileset_ColdStorage;\nextern const struct Tileset gTileset_InkaGym;")

# ---- map
w = paint.World(WORLD)
st = w.state()
cells = paint.cells(w, st)
MT = {lab: 0x200 + i for lab, i in paint.ID.items()}
H = w.d + paint.SKY
blocks = []
for y in range(H):
    for x in range(w.w):
        lab = cells[x, y - paint.SKY]
        wall = lab.startswith(("Cap", "Wall", "Void", "Panel", "Mast", "Pit", "Pool", "Track", "Side"))
        blocks.append(MT[lab] | (0x0400 if wall else 0x3000))
ex = w.start[0]
blocks[(H - 1) * w.w + ex] = MT["Exit"] | 0x3000
os.makedirs(p("data/layouts/InkaCity_Gym"), exist_ok=True)
open(p("data/layouts/InkaCity_Gym/map.bin"), "wb").write(struct.pack("<%dH" % len(blocks), *blocks))
open(p("data/layouts/InkaCity_Gym/border.bin"), "wb").write(struct.pack("<4H", *[MT["Void"] | 0x400] * 4))
lj = json.load(open(p("data/layouts/layouts.json")))
lj["layouts"] = [a for a in lj["layouts"] if a.get("id") != "LAYOUT_INKA_CITY_GYM"]
lj["layouts"].append({"id": "LAYOUT_INKA_CITY_GYM", "name": "InkaCity_Gym_Layout", "width": w.w, "height": H, "primary_tileset": "gTileset_Building",
                      "secondary_tileset": "gTileset_InkaGym", "border_filepath": "data/layouts/InkaCity_Gym/border.bin",
                      "blockdata_filepath": "data/layouts/InkaCity_Gym/map.bin", "layout_version": "emerald"})
json.dump(lj, open(p("data/layouts/layouts.json"), "w"), indent=2)
mj = json.load(open(p("data/maps/InkaCity_Gym/map.json")))
mj["layout"] = "LAYOUT_INKA_CITY_GYM"
mj["warp_events"] = [dict(a, x=ex, y=H - 1) for a in mj["warp_events"]]
mj["object_events"][0].update(x=12, y=14 + 5, trainer_type="TRAINER_TYPE_NORMAL", trainer_sight_or_berry_tree_id="3")
mj["object_events"][1].update(x=15, y=14 + 5)
for ob, q in zip(mj["object_events"], w.npc):              # a real hall: its own people, who only stand there so the solution can be replayed
    ob.update(x=q[0], y=q[1] - q[2] + paint.SKY, elevation=(3, 4, 6, 8)[q[2]], trainer_type="TRAINER_TYPE_NONE", trainer_sight_or_berry_tree_id="0")
mj["bg_events"] = [{"type": "sign", "x": c[0], "y": c[1] - c[2] + paint.SKY, "elevation": 0, "player_facing_dir": "BG_EVENT_PLAYER_FACING_NORTH",
                    "script": f"InkaCity_Gym_EventScript_Panel{i}"} for i, c in enumerate(w.con)]
json.dump(mj, open(p("data/maps/InkaCity_Gym/map.json"), "w"), indent=2)
s = open(p("data/maps/InkaCity_Gym/scripts.pory")).read()
s = s.replace("mapscripts InkaCity_Gym_MapScripts {}", "mapscripts InkaCity_Gym_MapScripts {\n    MAP_SCRIPT_ON_TRANSITION { callnative(InkaGym_Init) }\n    MAP_SCRIPT_ON_LOAD { callnative(InkaGym_Paint) }\n    MAP_SCRIPT_ON_RESUME { callnative(InkaGym_SpawnCranes) }\n}\n")
s = s.split("\nscript InkaCity_Gym_EventScript_Panel0")[0]               # written afresh: halls have different numbers of control tiles
if True:
    for i, c in enumerate(w.con):
        s += f"\nscript InkaCity_Gym_EventScript_Panel{i} {{\n    lockall\n    setvar(VAR_0x8004, {i})\n    goto(InkaCity_Gym_EventScript_Switch)\n}}\n"
    s += """
raw `
InkaCity_Gym_EventScript_Switch::
	callnative InkaGym_Press
	goto_if_eq VAR_RESULT, 0, InkaCity_Gym_EventScript_SwitchDone
	call_if_eq VAR_0x8005, 1, InkaCity_Gym_EventScript_LookThere
	callnative InkaGym_Animate
	waitstate
	call_if_eq VAR_0x8005, 1, InkaCity_Gym_EventScript_LookBack
InkaCity_Gym_EventScript_SwitchDone::
	releaseall
	end

InkaCity_Gym_EventScript_LookThere::
	special SpawnCameraObject
	applymovement LOCALID_CAMERA, gInkaGymPanThere
	waitmovement 0
	return

InkaCity_Gym_EventScript_LookBack::
	applymovement LOCALID_CAMERA, gInkaGymPanBack
	waitmovement 0
	special RemoveCameraObject
	return

InkaCity_Gym_EventScript_Ride::
	lockall
	callnative InkaGym_Ride
	waitstate
	releaseall
	end

`
"""
open(p("data/maps/InkaCity_Gym/scripts.pory"), "w").write(s)

# ---- crane sprites
gd = p("graphics/inka_gym")
os.makedirs(gd, exist_ok=True)


def four(im, pal, name):
    """RGBA picture -> raw .4bpp in 1D tile order, with the palette it uses"""
    out = bytearray()
    q = im.load()
    for ty in range(0, im.height, 8):
        for tx in range(0, im.width, 8):
            for y in range(8):
                for x in range(0, 8, 2):
                    a, b = (pal.index(q[tx + x + k, ty + y][:3], 1) if q[tx + x + k, ty + y][3] else 0 for k in (0, 1))
                    out.append(a | b << 4)
    open(f"{gd}/{name}.4bpp", "wb").write(out)


def gbapal(pal, name):
    pal = list(pal) + [(0, 0, 0)] * (16 - len(pal))
    open(f"{gd}/{name}.gbapal", "wb").write(struct.pack("<16H", *[(c[0] >> 3) | (c[1] >> 3) << 5 | (c[2] >> 3) << 10 for c in pal]))


AMB = [(0, 0, 0)] + list(art.A.C_AMBER.values())
new = lambda a, b: Image.new("RGBA", (a, b), (0, 0, 0, 0))            # noqa: E731
i = new(64, 32); crane.girder(i, 0, 16, 1, 0, 62); four(i, AMB, "jib_e")
i = new(32, 64); crane.girder(i, 16, 63, 0, -1, 60); four(i, AMB, "jib_n")
i = new(32, 64); crane.girder(i, 16, 0, 0, 1, 56); four(i, AMB, "jib_s")
i = new(32, 32); crane.cab(i, 16, 8); four(i, AMB, "cab")
i = new(16, 32); q = i.load()
for y in range(20):
    q[5, y] = q[10, y] = AMB[art.A.C_AMBER and 1 + list(art.A.C_AMBER).index("n")] + (255,)
for yy, c in ((20, "l"), (21, "M"), (22, "d"), (23, "K")):
    for x in range(2, 14):
        q[x, yy] = art.A.C_AMBER[c] + (255,)
four(i, AMB, "hook")
gbapal(AMB, "crane")


def rgba(a, ww, hh, ox, oy):
    im = new(ww, hh); q = im.load()
    for y in range(a.h):
        for x in range(a.w):
            if a.px[y][x]:
                q[ox + x, oy + y] = a.px[y][x] + (255,)
    return im


for k, kind in art.KINDS.items():
    pal = [(0, 0, 0)] + list(art.LEG[kind].values())
    four(rgba(art.box_h(kind), 64, 32, 8, 0), pal, f"box{k}_h"), four(rgba(art.box_v(kind), 32, 64, 8, 0), pal, f"box{k}_v"), gbapal(pal, f"box{k}")
FP = [(0, 0, 0)] + list(art.F.values())
i = new(16, 64)
for k, d in enumerate("NESW"):
    i.alpha_composite(rgba(art.platform(d), 16, 16, 0, 0), (0, k * 16))
four(i, FP, "platform"), gbapal(FP, "platform")

# ---- yard data for the C engine
first = lambda lab: f"0x{MT[lab]:X}"                                   # noqa: E731
DIRS = dict(nLad=w.lad, nCr=w.cr)
h = ["// generated by dev_scripts/inka_gym/prototype/install_proto.py", f"#define YARD_OY {paint.SKY}"]
for name, lab in dict(FLOOR="Floor", FLOOR_UNDER="Floor_Under", ICE="Ice", ICE_B="Ice_B", TRACK="Track_", PIT="Pit_", POOL="Pool_", BOX="Long_H_Top_L", MAST_FOOT="Mast_Foot",
                      MAST_SHAFT="Mast_Shaft", MAST_TOP="Mast_Top", SIDE_MID="SideMid_", SIDE_FOOT="SideFoot_", DECK="Deck1_", PLATFORM="Platform_N", BELT="Belt_N").items():
    h.append(f"#define MT_{name} {first(lab)}")
br = lambda a: "{" + ", ".join(map(str, a)) + "}"                      # noqa: E731
h.append("static const struct YWorld sYard = {\n    .w = %d, .d = %d,\n    .t = {%s}," % (w.w, w.d, ",\n          ".join('"%s"' % r for r in w.t)))
h.append("    .nLad = %d, .lad = %s," % (len(w.lad), br(map(br, w.lad))))
h.append("    .nCr = %d, .cr = %s," % (len(w.cr), br(br((c["x"], c["y"], len(c["p"]), c["kind"], br(map(br, c["p"])))) for c in w.cr)))
h.append("    .nLo = %d, .looseKind = %s," % (len(w.loose), br(q[0] for q in w.loose)))
h.append("    .nPl = %d, .pl = %s," % (len(w.pl), br(br(q[:2]) for q in w.pl)))
h.append("    .nCon = %d, .con = %s," % (len(w.con), br(map(br, w.con))))
h.append("    .beltDir = %s,\n};" % br(w.belt))
h.append("static const struct YState sYardInit = {\n    .pose = %s, .loose = %s, .pl = %s,\n};" % (br(c["at"] for c in w.cr), br(br(q[1:]) for q in w.loose), br(br(q[2:]) for q in w.pl)))
open(p("src/data/inka_yard.h"), "w").write("\n".join(h) + "\n")
for f, d in (("prototype/inka_gym.c", "src/inka_gym.c"), ("yard.h", "include/yard.h")):
    t = open(os.path.join(HERE, "..", f)).read()
    if d.endswith("yard.h"):
        t = t.replace("static int ", "static UNUSED int ").replace("static void ", "static UNUSED void ").replace("typedef unsigned char u8y;", "typedef u8 u8y;").replace("typedef signed char s8y;", "typedef s8 s8y;").replace("#include <string.h>\n", "")
    open(p(d), "w").write(t)

# ---- hooks
E = "src/event_object_movement.c"
decl = "extern u32 InkaGym_Collision(struct ObjectEvent *, s16, s16);\nextern bool32 InkaGym_Elevation(struct ObjectEvent *);\nextern u32 InkaGym_Behavior(struct ObjectEvent *, s16, s16, u32);\n"
sub(E, "static void ObjectEventUpdateMetatileBehaviors(struct ObjectEvent *);", decl + "static void ObjectEventUpdateMetatileBehaviors(struct ObjectEvent *);")
sub(E, "static enum Collision GetVanillaCollision(struct ObjectEvent *objectEvent, s16 x, s16 y, enum Direction direction)\n{\n",
    "static enum Collision GetVanillaCollision(struct ObjectEvent *objectEvent, s16 x, s16 y, enum Direction direction)\n{\n    u32 yard = InkaGym_Collision(objectEvent, x, y);\n    if (yard == 2)\n        return COLLISION_IMPASSABLE;\n    if (yard == 1)\n        return DoesObjectCollideWithObjectAt(objectEvent, x, y) ? COLLISION_OBJECT_EVENT : COLLISION_NONE;\n")
sub(E, "void ObjectEventUpdateElevation(struct ObjectEvent *objEvent, struct Sprite *sprite)\n{\n",
    "void ObjectEventUpdateElevation(struct ObjectEvent *objEvent, struct Sprite *sprite)\n{\n    if (InkaGym_Elevation(objEvent))\n        return;\n{\n")
s = open(p(E)).read()
i = s.index("    if (InkaGym_Elevation(objEvent))")
j = s.index("\n}\n", i)
if s[j:j + 5] != "\n}\n}\n":
    s = s[:j] + "\n}" + s[j:]
    s = s.replace("objEvent->currentMetatileBehavior = MapGridGetMetatileBehaviorAt(objEvent->currentCoords.x, objEvent->currentCoords.y);\n}",
                  "objEvent->currentMetatileBehavior = InkaGym_Behavior(objEvent, objEvent->currentCoords.x, objEvent->currentCoords.y, MapGridGetMetatileBehaviorAt(objEvent->currentCoords.x, objEvent->currentCoords.y));\n}")
    open(p(E), "w").write(s)
sub("src/field_control_avatar.c", "    if (input->tookStep)\n    {", "    if (input->tookStep && InkaGym_TryRide())\n        return TRUE;\n    if (input->tookStep)\n    {")
sub("src/field_control_avatar.c", '#include "constants/songs.h"', '#include "constants/songs.h"\nextern bool32 InkaGym_TryRide(void);')
print("prototype written:", n, "tiles", len(paint.DATA), "metatiles", os.path.getsize(p("src/data/inka_yard.h")), "bytes of yard data")
