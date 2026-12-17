"""The Power Plant's buildings, from interior.py into the game: a tileset, the maps' blocks, and the cells that change with each load
(src/data/power_plant_inside.h, for src/power_plant.c). It doesn't write map.json or scripts. Don't run it after editing these maps in Porymap.
usage: .venv/bin/python -B dev_scripts/power_plant/install_inside.py [--write]"""
import json, os, struct, sys
import interior as I, packer, ppkit as K
from PIL import Image

ROOT = K.ROOT; WRITE = "--write" in sys.argv; T = 16
ident = lambda n: n.upper().replace(" ", "_")
# map, its layout, how to draw it, what can be switched in it, what has power when nothing has been touched
MAPS = [("PowerPlant_SwitchingStation", "POWER_PLANT_SWITCHING_STATION", lambda on: I.station(on, False), I.STATION_LOADS, ("fans",)),
        ("PowerPlant_StationCellar", "POWER_PLANT_STATION_CELLAR", lambda on: I.cellar(False), (), ()),
        ("PowerPlant_Hall_1F", "POWER_PLANT_HALL_1F", lambda on: I.main1(on, False), I.HALL_LOADS, ()),
        ("PowerPlant_Hall_2F", "POWER_PLANT_HALL_2F", lambda on: I.main2(on, False), I.HALL_LOADS, ())]
FRAMES = 2                                                    # New Mauville's lamps: nine of BikeShop's tiles
LAMPS = 496


def frame(n):
    """the same drawings with the lamps in frame n"""
    ts = K.P("gTileset_BikeShop", "gTileset_Building").s; im = Image.open(os.path.join(ts.dir, "anim/blinking_lights/%d.png" % n)); px = im.load(); w = im.width // 8
    for i in range(9): ts.tiles[LAMPS + i] = [[px[i % w * 8 + x, i // w * 8 + y] & 15 for x in range(8)] for y in range(8)]
    I._two.clear(); K._cache.clear()


def toggled(base, n): return tuple(x for x in base if x != n) if n in base else base + (n,)


def collect(pk, maps, frames):
    """-> {map: (size, {cell: key, block bits}, {load: {cell: ...}})}"""
    drawn = {}
    for n in range(frames):
        if frames > 1: frame(n)
        for name, _, draw, loads, base in maps:
            for s in [None, *loads]: f = draw(base if s is None else toggled(base, s)); drawn[name, s, n] = f, (packer.quads(f.low), packer.quads(f.top))
    out = {}
    for name, _, draw, loads, base in maps:
        def state(s):
            q = [drawn[name, s, n] for n in range(frames)]; f = q[0][0]
            return f, {(x, y): (pk.cell([z[0] for z in q], x, y, [z[1] for z in q]), (0 if (x, y) in f.walk else 1) << 10 | (3 if (x, y) in f.walk and not warps(f, x, y) else 0) << 12) for y in range(f.h) for x in range(f.w)}
        f, b = state(None); out[name] = f, b, {s: {c: v for c, v in state(s)[1].items() if v != b[c]} for s in loads}
        seen = {}
        for s, ch in out[name][2].items():
            for c in ch: assert c not in seen, (name, s, seen[c], c, "change the same cell"); seen[c] = s
    return out


def warps(f, x, y): return "DOOR" in f.beh.get((x, y), "") or "ARROW" in f.beh.get((x, y), "")


def register(name, d, secondary, callback):
    """a tileset's lines in the C tables, once"""
    H = os.path.join(ROOT, "src/data/tilesets/"); half = "secondary" if secondary else "primary"
    def add(p, mark, text):
        s = open(p).read()
        if mark not in s: open(p, "w").write(s.rstrip("\n") + "\n\n" + text if not p.endswith("tilesets.h") else s.replace("\n#endif", text + "\n#endif", 1) if "\n#endif" in s else s + text)
    add(H + "graphics.h", "gTilesetTiles_%s[" % name, 'const u32 gTilesetTiles_%s[] = INCGFX_U32("data/tilesets/%s/%s/tiles.png", ".4bpp.fastSmol");\n\nconst u16 gTilesetPalettes_%s[][16] =\n{\n%s};\n' % (name, half, d, name, "".join('    INCGFX_U16("data/tilesets/%s/%s/palettes/%02d.pal", ".gbapal"),\n' % (half, d, n) for n in range(16))))
    add(H + "metatiles.h", "gMetatiles_%s[" % name, 'const u16 gMetatiles_%s[] = INCBIN_U16("data/tilesets/%s/%s/metatiles.bin");\nconst u16 gMetatileAttributes_%s[] = INCBIN_U16("data/tilesets/%s/%s/metatile_attributes.bin");\n' % (name, half, d, name, half, d))
    add(H + "headers.h", "gTileset_%s " % name, "const struct Tileset gTileset_%s =\n{\n    .isCompressed = TRUE,\n    .isSecondary = %s,\n    .tiles = gTilesetTiles_%s,\n    .palettes = gTilesetPalettes_%s,\n    .metatiles = gMetatiles_%s,\n    .metatileAttributes = gMetatileAttributes_%s,\n    .callback = %s,\n};\n" % (name, "TRUE" if secondary else "FALSE", name, name, name, name, callback))
    add(os.path.join(ROOT, "include/tilesets.h"), "gTileset_%s;" % name, "extern const struct Tileset gTileset_%s;\n" % name)


def layouts(maps, got, ids, primary, secondary, void):
    p = os.path.join(ROOT, "data/layouts/layouts.json"); s = open(p).read(); L = json.loads(s)
    for name, lid, *_ in maps:
        f, cells, _ = got[name]; d = os.path.join(ROOT, "data/layouts", name); os.makedirs(d, exist_ok=True)
        open(d + "/map.bin", "wb").write(b"".join(struct.pack("<H", ids[cells[x, y][0]] | cells[x, y][1]) for y in range(f.h) for x in range(f.w)))
        open(d + "/border.bin", "wb").write(struct.pack("<4H", *[void | 1 << 10] * 4))
        e = dict(id="LAYOUT_" + lid, name=name + "_Layout", width=f.w, height=f.h, primary_tileset="gTileset_" + primary, secondary_tileset="gTileset_" + secondary, border_filepath="data/layouts/%s/border.bin" % name, blockdata_filepath="data/layouts/%s/map.bin" % name, layout_version="emerald")
        q = [i for i, l in enumerate(L["layouts"]) if l.get("id") == e["id"]]
        if q: L["layouts"][q[0]] = e
        else: L["layouts"].append(e)
    open(p, "w").write(json.dumps(L, indent=2, ensure_ascii=False) + ("\n" if s.endswith("\n") else ""))


def check(pk, got):
    """every cell drawn back out of the packed tiles, against the drawing"""
    bad = 0; tone = lambda c: pk.folded.get(packer.five(c), packer.five(c))
    for name, (f, cells, ch) in got.items():
        for (x, y), (m, _) in cells.items():
            for k, e in enumerate(m[0]):
                if e is None: continue
                n, frames = pk.data[e[0]]
                for want, have in zip(e[0], frames): bad += sum(1 for c, i in zip(want, have) if (c is None) != (i == 0) or c and packer.five(pk.pal[n][i]) not in (packer.five(c), tone(c)))
    return bad


def render(pk, got, name, on=()):
    """a map as the packed tiles show it, frame 0"""
    f, cells, ch = got[name]; cells = dict(cells)
    for s in on: cells.update(ch[s])
    im = Image.new("RGB", (f.w * T, f.h * T)); px = im.load()
    for (x, y), (m, _) in cells.items():
        for k, e in enumerate(m[0]):
            if e is None: continue
            n, fr = pk.data[e[0]]
            for j in range(8):
                for i in range(8):
                    c = fr[0][(7 - j if e[1] & 2 else j) * 8 + (7 - i if e[1] & 1 else i)]
                    if c: px[x * T + k % 2 * 8 + i, y * T + k % 4 // 2 * 8 + j] = tuple(pk.pal[n][c])
    return im


def changes(got, ids, gates):
    """C: the cells each load changes, as they are when it's toggled from how the map is stored"""
    out = ""
    for name, (f, cells, ch) in got.items():
        if not ch: continue
        rows = [(x, y, ids[m] | b & 0xC00, s) for s, q in ch.items() for (x, y), (m, b) in sorted(q.items(), key=lambda z: z[0][::-1])]
        if rows: out += "static const struct PlantCell s%s_Changes[] =\n{\n" % name.split("_", 1)[1].replace("_", "") + "".join("    {%d, %d, 0x%03X%s, %s},\n" % (x, y, v & 1023, " | MAPGRID_COLLISION_MASK" if v >> 10 else "", gates[s]) for x, y, v, s in rows) + "};\n\n"
    return out


dim = lambda p: [tuple(int(v * .46) for v in c) for c in p]                  # the floor below, seen from the gantries: main2()
# tileset, its folder, its maps, the palettes to start from (New Mauville's own), how its animation is called in tileset_anims.c
SETS = [("PowerPlantInside", "power_plant_inside", MAPS[:3], lambda p: p[6:12]), ("PowerPlantGantry", "power_plant_gantry", MAPS[3:], lambda p: p[6:12] + [dim(q) for q in p[6:12]])]


if __name__ == "__main__":
    prim = K.P("gTileset_BikeShop", "gTileset_Building"); G = {n: "LOAD_" + ident(n) for n in I.STATION_LOADS + I.HALL_LOADS}; tables = boards = ""; maps = []; anims = []
    for ts, d, part, seeds in SETS:
        pk = packer.Packer(list(range(513, 1024 - 16)), list(range(6, 13)), {n: prim.p.pals[n] for n in range(6)})
        got = collect(pk, part, FRAMES); pk.finish(seeds=seeds(prim.s.pals)); ids = {m: 513 + i for i, m in enumerate(pk.metas)}; assert len(ids) <= 511
        print("%s: tiles %d of %d, %d of them animated; palettes %s; metatiles %d; colours folded %d; pixels that differ: %d" % (ts, len(pk.tiles), len(pk.free), len(pk.moving), pk.used, len(pk.metas), len(pk.folded), check(pk, got)))
        if "--look" in sys.argv:
            for name, *_ in part: render(pk, got, name, ("North bridge",) if "2F" in name else ()).save(sys.argv[-1] + "/packed_%s.png" % name)
        anims.append((ts, d, len(pk.moving))); tables += changes(got, ids, G)
        for name, lid, _, loads, base in part:
            f, _, ch = got[name]; print("   ", name, f.w, f.h, {s: len(q) for s, q in ch.items()}, "way out", [c for c, b in f.beh.items() if warps(f, *c)])
            if any(ch.values()): maps.append((lid, "s%s_Changes" % name.split("_", 1)[1].replace("_", "")))
            for x, y, n in getattr(f, "boards", []): boards += "    {MAP_NUM(MAP_%s), %d, %d, %s},\n" % (lid, x, y, G[n])
        if not WRITE: continue
        q = os.path.join(ROOT, "data/tilesets/secondary", d); pk.write(q, 512, ids); os.makedirs(q + "/anim", exist_ok=True)
        for n in range(FRAMES): pk.strip(n).save(q + "/anim/%d.png" % n, bits=4)
        register(ts, d, True, "InitTilesetAnim_" + ts); layouts(part, got, ids, "Building", ts, ids[got[part[0][0]][1][0, 0][0]])
    print("animated tiles:", anims)
    if WRITE:
        out = "// Written by dev_scripts/power_plant/install_inside.py\n\n" + tables
        out += "static const struct { const struct PlantCell *changes; u8 map, count; } sInsideMaps[] =\n{\n" + "".join("    {%s, MAP_NUM(MAP_%s), ARRAY_COUNT(%s)},\n" % (t, lid, t) for lid, t in maps) + "};\n\n"
        out += "// the boards: where they stand, and what each one switches\nstatic const struct { u8 map, x, y, load; } sInsideBoards[] =\n{\n" + boards + "};\n"
        open(os.path.join(ROOT, "src/data/power_plant_inside.h"), "w").write(out); print("written")
