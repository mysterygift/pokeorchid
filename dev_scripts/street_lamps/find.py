#!/usr/bin/env python3
"""Find every tileset holding street-lamp or traffic-cone art.

Reference objects come from the named prefabs and metatile labels. Every 8x8 tile they draw (by colour index, with
flips) is searched for in every tileset's tiles.png; a metatile counts as a hit when it draws two or more of one
object's distinctive tiles. Then every layout is checked for placed hits.
"""
import json, os, re, struct, sys
from collections import defaultdict
from PIL import Image

T = sys.argv[1]
OUT = sys.argv[2]
hdr = open(f"{T}/src/data/tilesets/headers.h").read()
gfx = open(f"{T}/src/data/tilesets/graphics.h").read()
mts = open(f"{T}/src/data/tilesets/metatiles.h").read()

# gTileset_X -> (tiles folder png, metatiles.bin, is_secondary)
sets = {}
for m in re.finditer(r"const struct Tileset (gTileset_\w+) =\s*\{(.*?)\};", hdr, re.S):
    name, body = m.group(1), m.group(2)
    tsym = re.search(r"\.tiles = (\w+)", body).group(1)
    msym = re.search(r"\.metatiles = (\w+)", body).group(1)
    sec = "isSecondary = TRUE" in body
    tp = re.search(rf"{tsym}\[\] = INCGFX_U32\(\"([^\"]+)\"", gfx)
    mp = re.search(rf"{msym}\[\] = INCBIN_U16\(\"([^\"]+)\"", mts)
    if not tp or not mp:
        continue
    png = tp.group(1)
    if png.endswith(".4bpp.lz") or png.endswith(".4bpp"):
        png = png.rsplit(".4bpp", 1)[0] + ".png"
    sets[name] = (f"{T}/{png}", f"{T}/{mp.group(1)}", sec)

tile_cache = {}


def tiles_of(path):
    if path in tile_cache:
        return tile_cache[path]
    out = []
    if os.path.exists(path):
        im = Image.open(path)
        if im.mode != "P":
            im = im.convert("P")
        w, h = im.size
        px = im.load()
        for ty in range(h // 8):
            for tx in range(w // 8):
                out.append(tuple(px[tx * 8 + x, ty * 8 + y] & 15 for y in range(8) for x in range(8)))
    tile_cache[path] = out
    return out


def metas(path):
    b = open(path, "rb").read()
    n = len(b) // 16
    return [struct.unpack_from("<8H", b, i * 16) for i in range(n)]


def flips(t):
    rows = [t[i * 8:i * 8 + 8] for i in range(8)]
    h = tuple(v for r in rows for v in r[::-1])
    v = tuple(v for r in rows[::-1] for v in r)
    hv = tuple(v for r in rows[::-1] for v in r[::-1])
    return {t, h, v, hv}


def tile_at(primary, secondary, idx):
    """Tile pixels for a metatile entry's tile index, as the game resolves it."""
    if idx < 512:
        lst = tiles_of(sets[primary][0]) if primary else []
        return lst[idx] if idx < len(lst) else None
    lst = tiles_of(sets[secondary][0])
    j = idx - 512
    return lst[j] if j < len(lst) else None


def entry_tiles(primary, secondary, mid, own_only=False):
    """The eight 8x8 tiles of metatile mid (shape only)."""
    if mid < 512:
        ms = metas(sets[primary][1])
        if mid >= len(ms):
            return []
        ent = ms[mid]
    else:
        ms = metas(sets[secondary][1])
        if mid - 512 >= len(ms):
            return []
        ent = ms[mid - 512]
    out = []
    for e in ent:
        if own_only and (e & 0x3FF) < 512:
            continue
        t = tile_at(primary, secondary, e & 0x3FF)
        if t:
            if e & 0x400:
                t = tuple(v for i in range(8) for v in t[i * 8:i * 8 + 8][::-1])
            if e & 0x800:
                t = tuple(v for i in range(7, -1, -1) for v in t[i * 8:i * 8 + 8])
            out.append(t)
    return out


def distinctive(t):
    nz = sum(1 for v in t if v)
    return nz >= 10 and len(set(t)) >= 3


# reference objects
refs = defaultdict(list)   # object name -> [(primary, secondary, metatile)]
pre = json.load(open(f"{T}/prefabs.json"))
pre = pre if isinstance(pre, list) else pre["prefabs"]
for p in pre:
    n = p["name"].lower()
    kind = "lamp" if ("lamp" in n and "lantern" not in n) else "cone" if "cone" in n else None
    if not kind:
        continue
    for c in p["metatiles"]:
        refs[f"{kind}: {p['name']} ({p['secondary_tileset']})"].append(
            (p.get("primary_tileset") or "gTileset_General", p["secondary_tileset"], c["metatile_id"]))
labels = open(f"{T}/include/constants/metatile_labels.h").read()
for name, val in re.findall(r"#define METATILE_(\w*(?:Cone|Lamp|StreetLight)\w*)\s+(0x[0-9A-Fa-f]+)", labels):
    ts = "gTileset_" + name.split("_")[0]
    if ts in sets:
        kind = "cone" if "Cone" in name else "lamp"
        refs[f"{kind}: METATILE_{name}"].append(("gTileset_General", ts, int(val, 16)))
# Tosa Port jetty lamps (dev_scripts/orchid_dns/lamps.py)
for mid in (0x3BE, 0x3BF, 0x3C4, 0x3C6, 0x3C9, 0x3CA, 0x3CB, 0x3C0):
    refs["lamp: Tosa Port jetty streetlamp"].append(("gTileset_General", "gTileset_TosaPort", mid))

for mid in (0x211, 0x212, 0x219, 0x21A):
    refs["lamp: Ube City (Rustboro-style) street lamp"].append(("gTileset_General", "gTileset_UbeCity", mid))
for mid in (0x203, 0x204, 0x20E, 0x20F):
    refs["lamp: Night Safari lamp"].append(("gTileset_General", "gTileset_NightSafari", mid))
ref_tiles = {}   # object -> set of distinctive tile shapes (all flips)
for obj, cells in refs.items():
    s = set()
    for pr, se, mid in cells:
        if se not in sets or (pr and pr not in sets):
            continue
        for t in entry_tiles(pr, se, mid, own_only=True):
            if distinctive(t):
                s |= flips(t)
    if s:
        ref_tiles[obj] = s

# a common shape that appears in a lot of objects is not distinctive: drop shapes found in > 40 tilesets' metatiles
# (grass, cobble etc.) after a first count
shape_sets = defaultdict(set)
for name, (png, mb, sec) in sets.items():
    for t in tiles_of(png):
        shape_sets[t].add(name)
common = {t for t, s in shape_sets.items() if len(s) > 40}
for obj in ref_tiles:
    ref_tiles[obj] -= common

# shapes used by many metatiles of one tileset are ground or walls, not lamps
local_count = {}
for name, (png, mb, sec) in sets.items():
    own = tiles_of(png)
    c = defaultdict(int)
    for ent in metas(mb):
        seen = set()
        for e in ent:
            idx = e & 0x3FF
            j = idx - 512 if sec else idx
            if (idx >= 512) == bool(sec) and 0 <= j < len(own):
                seen.add(own[j])
        for t in seen:
            c[t] += 1
    local_count[name] = c

# hits: per tileset, metatiles drawing >= 2 distinctive tiles of one object
hits = defaultdict(dict)   # tileset -> {metatile: set(objects)}
for name, (png, mb, sec) in sets.items():
    own = tiles_of(png)
    ms = metas(mb)
    base = 512 if sec else 0
    for i, ent in enumerate(ms):
        mid = base + i
        shapes = []
        for e in ent:
            idx = e & 0x3FF
            if sec and idx >= 512:
                j = idx - 512
                t = own[j] if j < len(own) else None
            elif not sec and idx < 512:
                t = own[idx] if idx < len(own) else None
            else:
                t = None   # a secondary pointing at primary tiles: counted under the primary
            if t:
                shapes.append(t)
        rare = [t for t in shapes if local_count[name].get(t, 0) <= 3 and sum(1 for v in t if v) >= 20]
        shapes = [t for t in shapes if local_count[name].get(t, 0) <= 6]
        for obj, rs in ref_tiles.items():
            if sum(1 for t in set(shapes) if t in rs) >= 2 or any(t in rs for t in rare):
                hits[name].setdefault(mid, set()).add(obj)

# placed: layouts using each tileset, and cells placing hit metatiles
lay = json.load(open(f"{T}/data/layouts/layouts.json"))["layouts"]
placed = defaultdict(lambda: defaultdict(int))   # tileset -> layout -> count
for L in lay:
    if "blockdata_filepath" not in L:
        continue
    p = f"{T}/{L['blockdata_filepath']}"
    if not os.path.exists(p):
        continue
    b = open(p, "rb").read()
    cells = [struct.unpack_from("<H", b, i)[0] & 0x3FF for i in range(0, len(b), 2)]
    for ts in (L.get("primary_tileset"), L.get("secondary_tileset")):
        if ts in hits:
            hs = hits[ts]
            n = sum(1 for c in cells if c in hs)
            if n:
                placed[ts][L["name"]] += n

res = {}
for ts in sorted(hits):
    objs = sorted({o for s in hits[ts].values() for o in s})
    res[ts] = {"objects": objs, "metatiles": sorted(hex(m) for m in hits[ts]),
               "layouts": dict(sorted(placed[ts].items()))}
json.dump(res, open(OUT, "w"), indent=1)
for ts, r in res.items():
    kinds = sorted({o.split(':')[0] for o in r['objects']})
    print(f"{ts}: {'/'.join(kinds)}  {len(r['metatiles'])} metatiles, placed on {len(r['layouts'])} layouts")
print("refs:", {k: len(v) for k, v in ref_tiles.items()})
