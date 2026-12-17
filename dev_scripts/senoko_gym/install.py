"""Install the Senoko City Gym (Mo): option C, "Lights across Tosa", from the same code that drew the approved sheets (tosa.py).

  data/tilesets/secondary/senoko_gym/      the Gym's tileset, used with gTileset_General
  data/layouts/SenokoCity_Gym/             map.bin (every light on, as after Mo) and border.bin
  src/data/senoko_gym.h                    the board as data for src/senoko_gym.c
  data/maps/SenokoCity_Gym/map.json        only with --maps: don't use it after editing the map's events in Porymap

Registration (layouts.json, tileset headers, the turbines' animation) is added once and left alone after that.
The map is painted from map.bin and sDark/sSpecial, so a tile changed in Porymap keeps its old dark picture: run this again, from new art, instead.
usage: GRID=<solver> .venv/bin/python -B dev_scripts/senoko_gym/install.py [--maps]   (close Porymap first)

Since the tower was redrawn (17 December 2026) this stops with "a tile on no palette": it borrows the old tower's walls. See
docs/orchid/changu_restyle_install.md, "If you run the scripts again"."""
import json
import os
import struct
import sys

import kit
import switch_depth
import tosa
from kit import T

from PIL import Image

ROOT = kit.ROOT
TS, LAY = os.path.join(ROOT, "data/tilesets/secondary/senoko_gym"), os.path.join(ROOT, "data/layouts/SenokoCity_Gym")
COVERED, NORMAL, WARP = 0x1000, 0, 0x65
tosa.cabinet = switch_depth.v2                             # the owner's pick, 17 December 2026
t = tosa.Tosa()
if t.check():
    raise SystemExit(t.check())
SCRIPT = {"pokemon_ranger_m": "Nizam", "picnicker": "HuiMin", "port_worker": "Velu", "man_5": "Danial", "executive": "KokWai", "mo": "Leader"}
ALL = set(range(12))
W, H = tosa.W, tosa.H
PALS = [(i + 1, p) for i, p in enumerate(tosa.DISTRICT)]
HALL = [(11, tosa.HALL[0]), (12, tosa.HALL[1])]


# ------------------------------------------------------------------ tiles
GEN = {}                                                   # grass and sea are General's own tiles, so the sea moves
for n in (1, 368):
    for k, e in enumerate(kit.PAIRS["port"].p.metatiles[n][:8]):
        m = kit.meta("port", n)
        if k < 4 or e & 0x3FF:
            q = m.crop((k % 2 * 8, k % 4 // 2 * 8, k % 2 * 8 + 8, k % 4 // 2 * 8 + 8))
            GEN.setdefault(q.tobytes(), e)


def index(q):
    """(palette, rows of slot numbers) of an RGBA tile; a lights-out tile is its lit tile five palettes on"""
    up = 0
    if q.tobytes() in tosa.UNDIM:
        q, up = tosa.UNDIM[q.tobytes()], 5
    cols = {c[:3] for _, c in q.getcolors() if c[3]}
    for n, p in PALS + HALL:
        if cols <= set(p):
            d = [p.index(c[:3]) + 1 if c[3] else 0 for c in q.get_flattened_data()]
            return q, n + up if n < 6 else n, tuple(tuple(d[i:i + 8]) for i in range(0, 64, 8))
    raise SystemExit("a tile on no palette: %s" % cols)


def flip(a, h, v):
    a = a[::-1] if v else a
    return tuple(r[::-1] for r in a) if h else a


still, anim = {((0,) * 8,) * 8: 0}, {}


def entry(quads):
    """one quadrant in its four frames -> a tile entry; slots are numbered at the end"""
    if not any(q.getextrema()[3][1] for q in quads):
        return 0
    if len({q.tobytes() for q in quads}) == 1:
        q, n, a = index(quads[0])
        g = GEN.get(q.tobytes())
        if g is not None:
            return g + (n - (g >> 12) << 12)
        best = min((flip(a, h, v), h, v) for h in (0, 1) for v in (0, 1))
        return ("s", still.setdefault(best[0], len(still)), best[1], best[2], n)
    ix = [index(q) if q.getextrema()[3][1] else None for q in quads]
    n = next(i[1] for i in ix if i)
    pal = dict(PALS + HALL)[n - 5 if 6 <= n <= 10 else n]
    a = []
    for q, i in zip(quads, ix):                            # the frames of one slot share a palette
        src = i[0] if i else q
        d = [min(range(15), key=lambda k: sum((u - v) ** 2 for u, v in zip(pal[k], c[:3]))) + 1 if c[3] else 0 for c in src.get_flattened_data()]
        a.append(tuple(tuple(d[k:k + 8]) for k in range(0, 64, 8)))
    return ("a", anim.setdefault(tuple(a), len(anim)), 0, 0, n)


metas, ids = [], {}
state = {}


def look(lit, on):
    k = (tuple(sorted(lit)), tuple(sorted(on)))
    if k not in state:
        state[k] = [t.layers(set(lit), on, f) for f in range(4)]
    return state[k]


def cell(x, y, lit, on=()):
    """the metatile for a map cell in a state of the board"""
    fr = look(lit, on)
    box = (x * T, y * T, x * T + T, y * T + T)
    top = 2 if any(f[2].crop(box).getextrema()[3][1] for f in fr) else 1
    e = []
    for l in (0, top):
        for k in range(4):
            e.append(entry([f[l].crop((box[0] + k % 2 * 8, box[1] + k // 2 * 8, box[0] + k % 2 * 8 + 8, box[1] + k // 2 * 8 + 8)) for f in fr]))
    a = NORMAL if top == 2 else COVERED
    if y == tosa.DESK[3] and x in (5, 6):
        a |= WARP
    k = (tuple(e), a)
    if k not in ids:
        ids[k] = 512 + len(metas)
        metas.append(k)
    return ids[k]


lit_id = [[cell(x, y, ALL) for x in range(W)] for y in range(H)]
dark = {}
for y in range(H):
    for x in range(W):
        if t.owner[x, y] is not None:
            d = cell(x, y, ())
            if dark.setdefault(lit_id[y][x], d) != d:
                dark[lit_id[y][x]] = None
special = []                                               # x, y, kind, a, b, ids by (owner lit) + 2 * (condition)
wheel = sorted(t.wheel)
for (x, y), (a, b, way) in t.gates.items():
    op, cl = cell(x, y, ALL), cell(x, y, ())
    special.append((x, y, 0, a, b, (cl, cl, op, op)))
    o = t.owner[x, y - 1]
    special.append((x, y - 1, 1, a, b, (cell(x, y - 1, ()), cell(x, y - 1, {o}) if o is not None else cell(x, y - 1, ()), cell(x, y - 1, ALL), cell(x, y - 1, ALL))))
for (x, y), (n, m) in t.cab.items():
    special.append((x, y, 2, m, 0, (cell(x, y, ()), cell(x, y, {n}), cell(x, y, ()), cell(x, y, ALL))))
for k, n in enumerate(wheel):
    for i in (-1, 0, 1):
        for j in range(5):
            x, y = t.wheel[n][0] + i, t.wheel[n][1] - j
            v = (cell(x, y, ()), cell(x, y, ALL), cell(x, y, (), (n,)), cell(x, y, ALL, (n,)))
            if v[0] != v[2] or v[1] != v[3]:
                special.append((x, y, 3, k, 0, v))
at = {(s[0], s[1]) for s in special}
bad = [(x, y) for y in range(H) for x in range(W) if t.owner[x, y] is not None and (x, y) not in at and dark[lit_id[y][x]] is None]
if bad or len(at) != len(special):
    raise SystemExit("cells that need care: %s, %d specials on %d cells" % (bad, len(special), len(at)))
n_anim, n_still = len(anim), len(still)
print("tiles: %d still + %d animated = %d of 512; metatiles %d of 512; special cells %d" % (n_still, n_anim, n_still + n_anim, len(metas), len(special)))


def number(e):
    if isinstance(e, int):
        return e
    k, n, h, v, p = e
    return 512 + (1 + n if k == "a" else n + n_anim if n else 0) | h << 10 | v << 11 | p << 12


# ------------------------------------------------------------------ files
def png(path, tiles, across=16):
    n = len(tiles)
    im = Image.new("P", (across * 8, (n + across - 1) // across * 8), 0)
    im.putpalette([v for i in range(16) for v in (i * 17,) * 3] + [0] * 720)
    for i, a in enumerate(tiles):
        for y in range(8):
            for x in range(8):
                im.putpixel((i % across * 8 + x, i // across * 8 + y), a[y][x])
    im.save(path, bits=4)


for d in (TS + "/palettes", TS + "/anim/blades", LAY):
    os.makedirs(d, exist_ok=True)
tiles = [((0,) * 8,) * 8] + [a[0] for a in anim] + list(still)[1:]
if len(tiles) > 512 or len(metas) > 512:
    raise SystemExit("too many")
png(TS + "/tiles.png", tiles)
for f in range(4):
    png(TS + "/anim/blades/%d.png" % f, [a[f] for a in anim], len(anim))
P6 = {i + 6: p for i, p in enumerate(tosa.DARKS)} | dict(HALL)
for i in range(16):
    cols = ([(0, 0, 0)] + list(P6[i]) + [(0, 0, 0)] * 16)[:16] if i in P6 else kit.PAIRS["port"].p.pals[i] if i < 6 else [(0, 0, 0)] * 16
    open(TS + "/palettes/%02d.pal" % i, "w", newline="").write("JASC-PAL\r\n0100\r\n16\r\n" + "".join("%d %d %d\r\n" % tuple(c) for c in cols))
open(TS + "/metatiles.bin", "wb").write(b"".join(struct.pack("<8H", *map(number, e)) for e, a in metas))
open(TS + "/metatile_attributes.bin", "wb").write(b"".join(struct.pack("<H", a) for e, a in metas))
wall = lambda x, y: (x, y) not in t.walk
open(LAY + "/map.bin", "wb").write(b"".join(struct.pack("<H", lit_id[y][x] | wall(x, y) << 10 | 3 << 12) for y in range(H) for x in range(W)))
open(LAY + "/border.bin", "wb").write(struct.pack("<4H", *[lit_id[H - 1][W - 1] | 0xC00] * 4))

rows = lambda v, n: "".join("    " + ", ".join(map(str, v[i:i + n])) + ",\n" for i in range(0, len(v), n))      # noqa: E731
people = [(n, s, tosa.AT[n][0] + i, tosa.AT[n][1] + j, d) for n, s, i, j, d in tosa.TRAINERS] + [(3, "mo", *t.mo, "down")]
open(os.path.join(ROOT, "src/data/senoko_gym.h"), "w").write(
    "// Written by dev_scripts/senoko_gym/install.py: don't edit by hand.\n"
    "// Districts 0-11: " + ", ".join(tosa.NAME) + ".\n"
    "#define BOARD_WIDTH %d\n#define BOARD_HEIGHT %d\n#define SUPPLY_AT_SEA %d      // MW from the four turbines offshore\n#define NOWHERE 15            // a cell of the hall itself, always lit\n\n" % (W, H, t.sup) +
    "// which district's lights each cell is under\nstatic const u8 sOwner[BOARD_HEIGHT][BOARD_WIDTH] = {\n" +
    "".join("    {" + ", ".join(str(15 if t.owner[x, y] is None else t.owner[x, y]) for x in range(W)) + "},\n" for y in range(H)) + "};\n\n"
    "// the same metatile with the lights out, by metatile id - NUM_METATILES_IN_PRIMARY; 0 = it never goes dark\nstatic const u16 sDark[] = {\n" + rows([dark.get(512 + i) or 0 for i in range(len(metas))], 20) + "};\n\n"
    "// cells that show more than light and dark. a, b: the gate's two districts, or the switch's target, or the turbine\n"
    "// metatiles: dark, lit, then the same two while the gate is open / the target has power / the turbine turns\n"
    "static const struct { u8 x, y, kind, a, b; u16 metatiles[4]; } sSpecial[] = {\n" +
    "".join("    {%d, %d, %s, %d, %d, {%d, %d, %d, %d}},\n" % (s[0], s[1], ("CELL_GATE", "CELL_GATE_TOP", "CELL_SWITCH", "CELL_TURBINE")[s[2]], s[3], s[4], *s[5]) for s in special) + "};\n\n"
    "static const u8 sDemand[DISTRICTS] = {" + ", ".join(str(t.rooms[i]["mw"]) for i in range(12)) + "};      // MW\n"
    "static const u8 *const sNames[DISTRICTS] = {\n" + "".join('    COMPOUND_STRING("%s"),\n' % n for n in tosa.NAME) + "};\n"
    "static const struct Coords8 sPlazas[DISTRICTS] = {" + ", ".join("{%d, %d}" % (tosa.AT[i][0] + 3, tosa.AT[i][1] + 1) for i in range(12)) + "};      // where the camera looks\n"
    "static const struct { u8 x, y, district; } sSwitches[] = {" + ", ".join("{%d, %d, %d}" % (*c, m) for c, (n, m) in t.cab.items()) + "};\n"
    "static const struct Coords8 sTurbines[] = {" + ", ".join("{%d, %d}" % t.wheel[n] for n in wheel) + "};\n"
    "static const u8 sPeople[] = {" + ", ".join(str(p[0]) for p in people) + "};      // where object events 1, 2, ... stand: out of sight while it's dark\n")


# ------------------------------------------------------------------ hooking it up
def patch(path, mark, text, before=None):
    p = os.path.join(ROOT, path)
    s = open(p).read()
    if mark in s:
        return                                             # registered already
    if before:
        assert before in s, (path, before)
        s = s.replace(before, text + before, 1)
    else:
        s += text
    open(p, "w").write(s)


patch("src/data/tilesets/graphics.h", "SenokoGym", '\nconst u32 gTilesetTiles_SenokoGym[] = INCGFX_U32("data/tilesets/secondary/senoko_gym/tiles.png", ".4bpp.fastSmol");\nconst u16 gTilesetPalettes_SenokoGym[][16] =\n{\n' +
      "".join('    INCGFX_U16("data/tilesets/secondary/senoko_gym/palettes/%02d.pal", ".gbapal"),\n' % i for i in range(16)) + "};\n")
patch("src/data/tilesets/metatiles.h", "SenokoGym", '\nconst u16 gMetatiles_SenokoGym[] = INCBIN_U16("data/tilesets/secondary/senoko_gym/metatiles.bin");\nconst u16 gMetatileAttributes_SenokoGym[] = INCBIN_U16("data/tilesets/secondary/senoko_gym/metatile_attributes.bin");\n')
patch("src/data/tilesets/headers.h", "SenokoGym", "\nconst struct Tileset gTileset_SenokoGym =\n{\n    .isCompressed = TRUE,\n    .isSecondary = TRUE,\n    .tiles = gTilesetTiles_SenokoGym,\n    .palettes = gTilesetPalettes_SenokoGym,\n"
      "    .metatiles = gMetatiles_SenokoGym,\n    .metatileAttributes = gMetatileAttributes_SenokoGym,\n    .callback = InitTilesetAnim_SenokoGym,\n};\n")
patch("include/tilesets.h", "SenokoGym", "extern const struct Tileset gTileset_SenokoGym;\n", "extern const struct Tileset gTileset_TimahGym;")
patch("include/tileset_anims.h", "SenokoGym", "void InitTilesetAnim_SenokoGym(void);\n", "void InitTilesetAnim_TimahGym(void);")
patch("src/tileset_anims.c", "SenokoGym", "".join('static const u16 sSenokoGymBlades%d[] = INCGFX_U16("data/tilesets/secondary/senoko_gym/anim/blades/%d.png", ".4bpp");\n' % (i, i) for i in range(4)) +
      "static const u16 *const sSenokoGymBlades[] = {sSenokoGymBlades0, sSenokoGymBlades1, sSenokoGymBlades2, sSenokoGymBlades3};\n"
      "static void TilesetAnim_SenokoGym(u16 timer)\n{\n    if (timer % 8 == 0)\n        AppendTilesetAnimToBuffer(sSenokoGymBlades[timer / 8 % 4], (u16 *)(BG_VRAM + TILE_OFFSET_4BPP(NUM_TILES_IN_PRIMARY + 1)), sizeof(sSenokoGymBlades0));\n}\n\n"
      "void InitTilesetAnim_SenokoGym(void)\n{\n    sSecondaryTilesetAnimCounter = 0;\n    sSecondaryTilesetAnimCounterMax = 256;\n    sSecondaryTilesetAnimCallback = TilesetAnim_SenokoGym;\n}\n\n", "void InitTilesetAnim_TimahGym(void)")
p = os.path.join(ROOT, "data/layouts/layouts.json")
L = json.load(open(p))
if not any(l.get("id") == "LAYOUT_SENOKO_CITY_GYM" for l in L["layouts"]):
    L["layouts"].append(dict(id="LAYOUT_SENOKO_CITY_GYM", name="SenokoCity_Gym_Layout", layout_version="emerald", width=W, height=H, primary_tileset="gTileset_General", secondary_tileset="gTileset_SenokoGym",
                             border_filepath="data/layouts/SenokoCity_Gym/border.bin", blockdata_filepath="data/layouts/SenokoCity_Gym/map.bin"))
    open(p, "w").write(json.dumps(L, indent=2) + "\n")

if "--maps" in sys.argv:
    p = os.path.join(ROOT, "data/maps/SenokoCity_Gym/map.json")
    M = json.load(open(p))
    M["layout"] = "LAYOUT_SENOKO_CITY_GYM"

    def person(gfx, x, y, d, script, flag, trainer=False):
        return dict(graphics_id="OBJ_EVENT_GFX_" + gfx, x=x, y=y, elevation=3, movement_type="MOVEMENT_TYPE_FACE_" + d.upper(), movement_range_x=0, movement_range_y=0,
                    trainer_type="TRAINER_TYPE_NORMAL" if trainer else "TRAINER_TYPE_NONE", trainer_sight_or_berry_tree_id="1" if trainer else "0", script="SenokoCity_Gym_EventScript_" + script, flag=flag)
    # the order counts: src/senoko_gym.c hides object events 1-6 (sPeople) with FLAG_TEMP_11-16 while their district is dark
    M["object_events"] = [person(s.upper(), x, y, d, SCRIPT[s], "FLAG_TEMP_%X" % (0x11 + i), s != "mo") for i, (n, s, x, y, d) in enumerate(people)]
    M["object_events"].append(person("GYM_GUY", tosa.DESK[0] + 4, tosa.DESK[1] + 1, "left", "Guide", "0"))
    M["warp_events"] = [dict(x=x, y=tosa.DESK[3], elevation=3, dest_map="MAP_SENOKO_CITY", dest_warp_id="4") for x in (5, 6)]
    bg = lambda x, y, s: dict(type="sign", x=x, y=y, elevation=0, player_facing_dir="BG_EVENT_PLAYER_FACING_ANY", script="SenokoCity_Gym_EventScript_" + s)      # noqa: E731
    M["bg_events"] = [bg(*c, "Switch") for c in t.cab] + [bg(*t.wheel[n], "Turbine") for n in wheel]
    open(p, "w").write(json.dumps(M, indent=2) + "\n")


# ------------------------------------------------------------------ check: the files, drawn again, against the sheets
import tsio  # noqa: E402
pair, bad = tsio.Pair("primary/general", "secondary/senoko_gym"), 0
raw = struct.unpack("<%dH" % (W * H), open(LAY + "/map.bin", "rb").read())
for lit in (ALL, {8}):
    im = Image.new("RGB", (W * T, H * T))
    for y in range(H):
        for x in range(W):
            m = raw[x + y * W] & 0x3FF
            pair.render_meta(im, m if lit == ALL or t.owner[x, y] in (None, 8) else dark[m] or m, x * T, y * T)
    g, u, o = t.layers(set(lit), ())
    g.alpha_composite(u), g.alpha_composite(o)
    a, b = im.load(), g.convert("RGB").load()
    diff = {(x // T, y // T) for y in range(H * T) for x in range(W * T) if any(i >> 3 != j >> 3 for i, j in zip(a[x, y], b[x, y]))}
    diff -= {(s[0], s[1]) for s in special} if lit != ALL else set()      # gates and switches: play.py checks those in the game
    bad += len(diff)
    if os.environ.get("OUT"):
        im.save(os.path.join(os.environ["OUT"], "installed_%d.png" % len(lit)))
print("installed files match the approved drawing" if not bad else "installed files DIFFER in %d cells" % bad)
