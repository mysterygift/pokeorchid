"""gTileset_WindPowerPlant: the approved wind turbines (dev_scripts/senoko_gym/turbines2.py), ready to place in Porymap. Used with gTileset_General.

  data/tilesets/secondary/wind_power_plant/   three sizes of turbine, on grass and on the sea, in four frames
  prefabs.json                                one "Wind turbine: ..." prefab each, with walls, heights and layers set
  data/layouts/layouts.json                   with --use: the PowerPlant map gets this tileset instead of gTileset_TosaPort

The pieces of gTileset_TosaPort that the PowerPlant map uses, and those of Senoko City you can see across the border, are kept here at the same
metatile ids, tile slots and palette (KEEP), so the map looks the same and the crossing is clean. Their slots are never handed out.
Free for the plant's own art: the rest, and palettes 7-12.

usage: .venv/bin/python -B dev_scripts/power_plant_tileset/install.py [--use] [--only medium-grass,big-sea]   (close Porymap first)
--only packs just those turbines and frees the tiles of the others. Every turbine keeps its metatile ids either way, so placed ones stay right.
It writes the whole tileset: run it before adding the plant's own art to these files, or add that art here.
The table it prints is what each turbine would free.

The blades of one size all turn together. Turbines stand on plain grass or open sea: their cells bring that ground with them."""
import json
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "..", "senoko_gym"))
import kit  # noqa: E402
import tsio  # noqa: E402
import turbines2 as t2  # noqa: E402
from PIL import Image  # noqa: E402

ROOT, T = kit.ROOT, 16
NAME, DIR = "WindPowerPlant", "wind_power_plant"
TS = os.path.join(ROOT, "data/tilesets/secondary", DIR)
PORT = kit.PAIRS["port"]
GRASS, SEA = 1, 368
NORMAL, COVERED = 0, 0x1000
FRAMES = t2.FRAMES
LAST = 496                                                 # opening doors are drawn over the last 16 tiles of a secondary set
ALL = [(s, sea) for sea in (False, True) for s in t2.SIZE]
label = lambda k: "%s-%s" % (k[0], "sea" if k[1] else "grass")      # noqa: E731
ONLY = sys.argv[sys.argv.index("--only") + 1].split(",") if "--only" in sys.argv else [label(k) for k in ALL]
assert set(ONLY) <= {label(k) for k in ALL}, "--only takes " + ", ".join(label(k) for k in ALL)
FOOT = {"small": [(1, 4)], "medium": [(2, 7)], "big": [(x, y) for y in (12, 13) for x in (3, 4, 5)]}      # the cells that block you


# ------------------------------------------------------------------ what stays from Tosa Port
def blocks(layout):
    l = next(q for q in json.load(open(os.path.join(ROOT, "data/layouts/layouts.json")))["layouts"] if q.get("id") == layout)
    raw = open(os.path.join(ROOT, l["blockdata_filepath"]), "rb").read()
    return l["width"], l["height"], [c & 0x3FF for c in struct.unpack("<%dH" % (len(raw) // 2), raw)]


_, _, plant = blocks("LAYOUT_POWER_PLANT")
w, h, city = blocks("LAYOUT_SENOKO_CITY")
COBBLE = {520, 521, 522, 528, 529, 530, 536, 537, 538}
WAREHOUSE = {579, 656, 657, 658, 664, 665, 666, 672, 673, 674, 680, 681, 682, 688, 689, 690}
KEEP = sorted(COBBLE | WAREHOUSE)
border = {c for c in city[(h - 8) * w:] if c >= 512}
if border - set(KEEP):
    raise SystemExit("Senoko City's south edge now shows Tosa Port metatiles that aren't kept here: %s" % sorted(border - set(KEEP)))
kept = {c: list(PORT.s.metatiles[c - 512]) for c in KEEP}
slots = {e & 0x3FF for m in kept.values() for e in m if e & 0x3FF >= 512}
assert {e >> 12 for m in kept.values() for e in m if e & 0x3FF >= 512} == {6}


# ------------------------------------------------------------------ packing
PALS = {n: [tuple(c) for c in PORT.pal(n)] for n in range(1, 6)}


def fit(quads):
    """the same 8x8 tile in its four frames, on the one General palette that suits them all"""
    n = {}
    for q in quads:
        for k, c in q.getcolors():
            if c[3]:
                n[c[:3]] = n.get(c[:3], 0) + k
    best = None
    for i, p in PALS.items():
        m = {c: min(range(1, 16), key=lambda v: sum((a - b) ** 2 for a, b in zip(p[v], c))) for c in n}
        e = sum(k * sum((a - b) ** 2 for a, b in zip(p[m[c]], c)) for c, k in n.items())
        if best is None or e < best[0]:
            best = e, i, m
    out = []
    for q in quads:
        d = [best[2][c[:3]] if c[3] else 0 for c in q.get_flattened_data()]
        out.append(tuple(tuple(d[i:i + 8]) for i in range(0, 64, 8)))
    return best[1], tuple(out)


def flip(a, h, v):
    a = a[::-1] if v else a
    return tuple(r[::-1] for r in a) if h else a


still, spin = {}, {s: {} for s in t2.SIZE}
needs = {k: set() for k in ALL}


def entry(size, sea, quads):
    if not any(q.getextrema()[3][1] for q in quads):
        return 0
    n, a = fit(quads)
    if len(set(a)) > 1:
        needs[size, sea].add((size, a))
        return "spin", size, spin[size].setdefault(a, len(spin[size])), 0, 0, n
    a, fh, fv = min((flip(a[0], i, j), i, j) for i in (0, 1) for j in (0, 1))
    needs[size, sea].add(("still", a))
    return "still", None, still.setdefault(a, len(still)), fh, fv, n


ground = {}
for sea, g in ((False, GRASS), (True, SEA)):
    m = PORT.p.metatiles[g]
    assert not any(e & 0x3FF for e in m[4:8]), "the ground has a top layer"
    ground[sea] = m[:4]

metas, pieces, pictures = [], {}, {}
for sea in (False, True):
    for size, z in t2.SIZE.items():
        fr = [t2.draw(size, f, sea) for f in range(FRAMES)]
        sh = t2.ground_shadow(size) if not sea else Image.new("RGBA", fr[0].size)
        g = Image.new("RGBA", fr[0].size)
        for y in range(0, g.height, T):
            for x in range(0, g.width, T):
                g.paste(kit.meta("port", SEA if sea else GRASS), (x, y))
        under = g.copy()
        under.alpha_composite(sh)
        pictures[size, sea] = []
        for f in fr:
            q = under.copy()
            q.alpha_composite(t2.v1.snapped(f))            # as on the approved sheets
            pictures[size, sea].append(q.convert("RGB"))
        mast = range((z["w"] * T // 2 - int(z["r0"]) - 2) // T, (z["w"] * T // 2 + int(z["r0"]) + 2) // T + 1)
        low = max(i for i in range(z["h"]) if any(len({f.crop((x * T, i * T, x * T + T, i * T + T)).tobytes() for f in fr}) > 1 for x in range(z["w"])))      # the lowest row the blades reach
        rows = []
        for y in range(z["h"]):
            rows.append([])
            for x in range(z["w"]):
                box = lambda k: (x * T + k % 2 * 8, y * T + k // 2 * 8, x * T + k % 2 * 8 + 8, y * T + k // 2 * 8 + 8)      # noqa: E731,B023
                if not any(f.crop((x * T, y * T, x * T + T, y * T + T)).getextrema()[3][1] for f in fr + [sh]):
                    rows[-1].append(None)
                    continue
                if label((size, sea)) not in ONLY:
                    metas.append(None)                     # its ids stay reserved
                    rows[-1].append(None)
                    continue
                top = [entry(size, sea, [f.crop(box(k)) for f in fr]) for k in range(4)]
                dark = [bool(sh.crop(box(k)).getextrema()[3][1]) for k in range(4)]
                bottom = [entry(size, sea, [under.crop(box(k))] * FRAMES) if dark[k] else ground[sea][k] for k in range(4)]
                foot = (x, y) in FOOT[size]
                flat = foot or (not sea and y > low and x not in mast)      # the pad lies on the ground: people walk over its rim
                m = (tuple(bottom + top), (COVERED if flat else NORMAL) | PORT.p.attrs[SEA if sea else GRASS] & 0xFF)
                metas.append(m)
                rows[-1].append((len(metas) - 1, 1 if foot else 0))
        pieces[size, sea] = rows

# tiles: medium and big spin in one run after the cobbles, small right after blank tile 0; everything else fills the gaps
n = {s: len(spin[s]) for s in spin}
start = {"small": 1, "medium": 67, "big": 67 + n["medium"]}
used = {0} | {e - 512 for e in slots}
spin = {s: v for s, v in spin.items() if v}
for s in spin:
    run = set(range(start[s], start[s] + n[s]))
    assert not run & used, "the %s blades run into something" % s
    used |= run
free = [i for i in range(LAST) if i not in used]
free = [i for i in free if i > start["big"]] + [i for i in free if i < start["big"]]      # leave the small gaps for last
place = {k: free[k] for k in range(len(still))}
used |= set(place.values())
ids = [i for i in range(512, 1024) if i not in KEEP][:len(metas)]


def number(e):
    if isinstance(e, int):
        return e
    kind, size, k, fh, fv, p = e
    return 512 + (start[size] + k if kind == "spin" else place[k]) | fh << 10 | fv << 11 | p << 12


sheet = {0: ((0,) * 8,) * 8}
for e in slots:
    sheet[e - 512] = tuple(tuple(r) for r in PORT.s.tiles[e - 512])
for s in spin:
    for a, k in spin[s].items():
        sheet[start[s] + k] = a[0]
for a, k in still.items():
    sheet[place[k]] = a


def png(path, tiles, across):
    top = max(tiles) + 1
    im = Image.new("P", (across * 8, (top + across - 1) // across * 8), 0)
    im.putpalette([v for c in PALS[1] for v in c] + [0] * 720)
    px = im.load()
    for i, a in tiles.items():
        for y in range(8):
            for x in range(8):
                px[i % across * 8 + x, i // across * 8 + y] = a[y][x]
    im.save(path, bits=4)


for d in ["palettes"] + ["anim/" + s for s in spin]:
    os.makedirs(os.path.join(TS, d), exist_ok=True)
png(TS + "/tiles.png", sheet, 16)
for s in spin:
    for f in range(FRAMES):
        png(TS + "/anim/%s/%d.png" % (s, f), {k: a[f] for a, k in spin[s].items()}, n[s])
for i in range(16):
    cols = [tuple(c) for c in PORT.pal(i)] if i < 7 else [(0, 0, 0)] * 16
    open(TS + "/palettes/%02d.pal" % i, "w", newline="").write("JASC-PAL\r\n0100\r\n16\r\n" + "".join("%d %d %d\r\n" % c for c in cols))
last = max(KEEP + ids)
blank = ((0,) * 8, 0)
attr = open(os.path.join(ROOT, "data/tilesets/secondary/tosa_port/metatile_attributes.bin"), "rb").read()
table = {c: (tuple(kept[c][:8]), struct.unpack_from("<H", attr, (c - 512) * 2)[0]) for c in KEEP}
table.update({i: (tuple(map(number, e)), a) for i, m in zip(ids, metas) if m for e, a in [m]})
open(TS + "/metatiles.bin", "wb").write(b"".join(struct.pack("<8H", *table.get(i, blank)[0]) for i in range(512, last + 1)))
open(TS + "/metatile_attributes.bin", "wb").write(b"".join(struct.pack("<H", table.get(i, blank)[1]) for i in range(512, last + 1)))


# ------------------------------------------------------------------ hooking it up
def patch(path, text, before=None):
    p = os.path.join(ROOT, path)
    s = open(p).read()
    if NAME in s:
        return                                             # registered already
    if before:
        assert before in s, (path, before)
        s = s.replace(before, text + before, 1)
    else:
        s += text
    open(p, "w").write(s)


D = "data/tilesets/secondary/" + DIR
patch("src/data/tilesets/graphics.h", '\nconst u32 gTilesetTiles_%s[] = INCGFX_U32("%s/tiles.png", ".4bpp.fastSmol");\nconst u16 gTilesetPalettes_%s[][16] =\n{\n' % (NAME, D, NAME) +
      "".join('    INCGFX_U16("%s/palettes/%02d.pal", ".gbapal"),\n' % (D, i) for i in range(16)) + "};\n")
patch("src/data/tilesets/metatiles.h", '\nconst u16 gMetatiles_%s[] = INCBIN_U16("%s/metatiles.bin");\nconst u16 gMetatileAttributes_%s[] = INCBIN_U16("%s/metatile_attributes.bin");\n' % (NAME, D, NAME, D))
patch("src/data/tilesets/headers.h", "\n// Wind turbines, and the gTileset_TosaPort pieces around the Power Plant at TosaPort's ids; see dev_scripts/power_plant_tileset/install.py\n"
      "const struct Tileset gTileset_%s =\n{\n    .isCompressed = TRUE,\n    .isSecondary = TRUE,\n    .tiles = gTilesetTiles_%s,\n    .palettes = gTilesetPalettes_%s,\n"
      "    .metatiles = gMetatiles_%s,\n    .metatileAttributes = gMetatileAttributes_%s,\n    .callback = InitTilesetAnim_%s,\n};\n" % ((NAME,) * 6))
patch("include/tilesets.h", "extern const struct Tileset gTileset_%s;\n" % NAME, "extern const struct Tileset gTileset_TimahGym;")
patch("include/tileset_anims.h", "void InitTilesetAnim_%s(void);\n" % NAME, "void InitTilesetAnim_TimahGym(void);")
head = "// Wind turbines: dev_scripts/power_plant_tileset/install.py. The sizes load on different frames, clear of General's animations.\n"
code = head
for s in spin:
    v = s.capitalize()
    code += "".join('static const u16 sWindTurbine%s%d[] = INCGFX_U16("%s/anim/%s/%d.png", ".4bpp");\n' % (v, f, D, s, f) for f in range(FRAMES))
    code += "static const u16 *const sWindTurbine%s[] = {%s};\n" % (v, ", ".join("sWindTurbine%s%d" % (v, f) for f in range(FRAMES)))
code += "\nstatic void TilesetAnim_%s(u16 timer)\n{\n    u32 frame = timer / 8 %% %d;\n\n    if (timer %% 8 == 6)\n    {\n" % (NAME, FRAMES)
line = "AppendTilesetAnimToBuffer(sWindTurbine%s[frame], (u16 *)(BG_VRAM + TILE_OFFSET_4BPP(NUM_TILES_IN_PRIMARY + %d)), sizeof(sWindTurbine%s0));\n"
code += "".join("        " + line % (s.capitalize(), start[s], s.capitalize()) for s in ("small", "medium") if s in spin)
code += "    }\n%s}\n\nvoid InitTilesetAnim_%s(void)\n{\n    sSecondaryTilesetAnimCounter = 0;\n    sSecondaryTilesetAnimCounterMax = 256;\n    sSecondaryTilesetAnimCallback = TilesetAnim_%s;\n}\n\n" % (
    "    if (timer % 8 == 7)\n        " + line % ("Big", start["big"], "Big") if "big" in spin else "", NAME, NAME)
p = os.path.join(ROOT, "src/tileset_anims.c")              # the one registration that depends on --only: written afresh
s = open(p).read()
if head in s:
    end = "TilesetAnimCallback = TilesetAnim_%s;\n}\n\n" % NAME
    s = s[:s.index(head)] + s[s.index(end) + len(end):]
    open(p, "w").write(s)
patch("src/tileset_anims.c", code, "void InitTilesetAnim_TimahGym(void)")

p = os.path.join(ROOT, "prefabs.json")
data = [q for q in json.load(open(p)) if q.get("secondary_tileset") != "gTileset_" + NAME]


def prefab(name, rows):
    cells = [dict(x=x, y=y, metatile_id=c[0], collision=c[1], elevation=c[2]) for y, r in enumerate(rows) for x, c in enumerate(r) if c]
    data.append(dict(name=name, width=len(rows[0]), height=len(rows), primary_tileset="gTileset_General", secondary_tileset="gTileset_" + NAME, metatiles=cells))


for size, sea in ALL:
    if label((size, sea)) in ONLY:
        prefab("Wind turbine: %s, on %s" % (size, "the sea" if sea else "grass"), [[c and (ids[c[0]], c[1], 0 if c[1] else 1 if sea else 3) for c in r] for r in pieces[size, sea]])
open(p, "w").write(json.dumps(data, indent=2))
if "--use" in sys.argv:
    p = os.path.join(ROOT, "data/layouts/layouts.json")
    L = json.load(open(p))
    next(q for q in L["layouts"] if q.get("id") == "LAYOUT_POWER_PLANT")["secondary_tileset"] = "gTileset_" + NAME
    open(p, "w").write(json.dumps(L, indent=2) + "\n")

print("tiles: %s spinning, %d still, %d kept from Tosa Port; %d of %d slots free" % (n, len(still), len(slots), LAST - len(used), LAST))
print("metatiles: %d turbine, %d kept; %d free" % (len(metas), len(KEEP), 512 - len(metas) - len(KEEP)))
for k in ALL:
    if label(k) in ONLY:
        rest = set().union(*[needs[q] for q in ALL if q != k])
        print("   without %-13s %3d more tiles free" % (label(k), len(needs[k] - rest)))
for s in spin:
    here, rest = [set().union(*[needs[q] for q in ALL if (q[0] == s) == same]) for same in (True, False)]
    print("   without any %-9s %3d more tiles free" % (s, len(here - rest)))

# ------------------------------------------------------------------ check: every frame drawn again from the files
pair, bad = tsio.Pair("primary/general", "secondary/" + DIR), 0
for (size, sea), want in pictures.items():
    if label((size, sea)) not in ONLY:
        continue
    for f in range(FRAMES):
        for s in spin:
            im = Image.open(TS + "/anim/%s/%d.png" % (s, f))
            for k in range(n[s]):
                pair.s.tiles[start[s] + k] = [[im.getpixel((k * 8 + x, y)) for x in range(8)] for y in range(8)]
        im = want[f].copy()
        for y, r in enumerate(pieces[size, sea]):
            for x, c in enumerate(r):
                if c:
                    pair.render_meta(im, ids[c[0]], x * T, y * T)
        bad += sum(any(a >> 3 != b >> 3 for a, b in zip(u, v)) for u, v in zip(im.get_flattened_data(), want[f].get_flattened_data()))
print("installed files against the approved sheets, all %d frames: %d pixels differ%s" % (FRAMES, bad, " (the four frames of a tile share one palette)" if bad else ""))
assert bad <= 32
same = all(list(pair.s.metatiles[c - 512][:8]) == kept[c] for c in KEEP)
for c in KEEP:
    a, b = Image.new("RGB", (T, T)), Image.new("RGB", (T, T))
    pair.render_meta(a, c, 0, 0), PORT.render_meta(b, c, 0, 0)
    same &= a.tobytes() == b.tobytes()
print("kept pieces look as in Tosa Port" if same else "kept pieces DIFFER")
