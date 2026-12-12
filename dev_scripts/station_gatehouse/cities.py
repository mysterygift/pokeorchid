#!/usr/bin/env python3
"""
Copy the route gatehouse (kit.json: checkpoint_ns, checkpoint_ew) from gTileset_TosaPort into the secondary
tileset of every town that isn't on Tosa Port, so any town can have a gateway's exterior.

The art and behaviours are Tosa Port's, byte for byte. Only the tile slots differ, and in some tilesets the ids:
  * SAME_IDS (Petalburg, Dewford, Lavaridge, Lilycove) are towns whose routes use Tosa Port or Tosa Reserve. A map
    draws its neighbour across the border with its OWN tileset, so the gatehouse must have the same metatile ids on
    both sides or it shows as rubbish from next door. Metatiles that were at those ids are moved to free ones, and
    maps, borders, metatile_labels.h and prefabs.json are re-pointed (close Porymap, or reload its project after).
    The art also takes Tosa Port's tile slots, so it stays intact while the player walks over the border (the game
    swaps the tileset without redrawing). Dewford and Lavaridge animate a few of those slots, so it can't there:
    keep the player off the border beside a gatehouse. When the building stands wholly on the far side, its back to this town, put the town's warp on the last row with a piece of plain grass that
    behaves as a south-arrow warp ("grass_south_arrow" in kit_cities.json).
  * The others only meet maps on the same tileset, so metatiles go after the last one, as one block (Porymap shows
    it as six rows of eight);
  * tiles go into slots no metatile points at, blank ones first. Slots written at run time are never used:
    the tileset's animations (ANIM) and the last 16 (field_door.c draws opening doors there).
gTileset_SeviiIslands is short of metatile ids, so there the block also takes Rustboro City leftovers that no map,
script or label uses: exact duplicates of another metatile, then ones whose art the Sevii additions overwrote.

The gatehouse uses General's palettes (2, 3, 5), so in Holon it takes on gTileset_General_Holon's drained colours.

kit_cities.json records the ids (same layout as kit.json) for prefabs.py. Running this again keeps every
metatile id, so maps with a gatehouse on them stay right.

usage: .venv/bin/python dev_scripts/station_gatehouse/cities.py
"""
import glob
import json
import os
import re
import struct
import sys

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
sys.path.insert(0, os.path.join(ROOT, "dev_scripts", "rail_tileset"))
from tsio import Tileset  # noqa: E402

P = lambda *a: os.path.join(ROOT, *a)  # noqa: E731
OUT = os.path.join(HERE, "kit_cities.json")
GRAPHICS = P("src", "data", "tilesets", "graphics.h")
PIECES = ("checkpoint_ns", "checkpoint_ew")
GENERAL, HOLON = "gTileset_General", "gTileset_General_Holon"
RUSTBORO = set(range(128, 160)) | set(range(448, 452))
# tileset -> folder, primary, tiles its animation callback writes, label prefixes in metatile_labels.h
CITIES = {
    "gTileset_Petalburg": ("petalburg", GENERAL, set(), ("Petalburg",)),
    "gTileset_Dewford": ("dewford", GENERAL, set(range(170, 176)), ("Dewford",)),
    "gTileset_Lavaridge": ("lavaridge", GENERAL, set(range(160, 164)) | set(range(288, 296)), ("Lavaridge",)),
    "gTileset_Lilycove": ("lilycove", GENERAL, set(), ("Lilycove",)),
    "gTileset_UbeCity": ("ube_city", GENERAL, RUSTBORO, ("UbeCity", "Rustboro")),
    "gTileset_SeviiIslands": ("sevii_islands", GENERAL, RUSTBORO, ("SeviiIslands", "Rustboro")),
    "gTileset_Holon": ("holon", HOLON, set(), ("Holon",)),
}
SAME_IDS = {"gTileset_Petalburg", "gTileset_Dewford", "gTileset_Lavaridge", "gTileset_Lilycove"}
GRASS, MB_SOUTH_ARROW_WARP = 1, 0x65
DOOR_TILES = set(range(496, 512))


def flips(t):
    h = [r[::-1] for r in t]
    return ((t, 0), (h, 0x400), (t[::-1], 0x800), (h[::-1], 0xC00))


def key(t):
    return tuple(map(tuple, t))


def in_use(name, prefixes):
    """Metatile ids placed on a map or border, labelled, or set by number in those maps' scripts."""
    used, layouts = set(), {}
    for l in json.load(open(P("data", "layouts", "layouts.json")))["layouts"]:
        if l.get("secondary_tileset") == name and os.path.exists(P(l["blockdata_filepath"])):
            layouts[l["id"]] = l
            for f in ("blockdata_filepath", "border_filepath"):
                raw = open(P(l[f]), "rb").read()
                used |= {v & 0x3FF for v in struct.unpack("<%dH" % (len(raw) // 2), raw)}
    for f in glob.glob(P("data", "maps", "*", "map.json")):
        if json.load(open(f))["layout"] in layouts:
            for s in glob.glob(os.path.join(os.path.dirname(f), "scripts.*")):
                for line in re.findall(r".*setmetatile.*", open(s).read()):
                    used |= {int(v, 16) for v in re.findall(r"0x[23][0-9A-Fa-f]{2}\b", line)}
    labels = open(P("include", "constants", "metatile_labels.h")).read()
    for p in prefixes:
        used |= {int(v, 16) for v in re.findall(r"METATILE_%s_\w+\s+(0x[0-9A-Fa-f]+)" % p, labels)}
    return used


def spare(ts, name, used):
    """Sevii only: leftover Rustboro metatiles that can go, duplicates first."""
    assert name == "gTileset_SeviiIslands", name + " has no room"
    groups = {}
    for i, m in enumerate(ts.metatiles):
        groups.setdefault((m, ts.attrs[i]), []).append(i)
    out = []
    for ids in groups.values():
        free = [i for i in ids if i + 512 not in used]
        out += free[1:] if len(free) == len(ids) else free if len(ids) > 1 else []
    rust = Tileset("secondary/rustboro")

    def overwritten(i):
        return i < len(rust.metatiles) and rust.metatiles[i] == ts.metatiles[i] and any(
            e & 0x3FF >= 512 and rust.tiles[(e & 0x3FF) - 512] != ts.tiles[(e & 0x3FF) - 512] for e in ts.metatiles[i])
    lost = [i for i in range(len(ts.metatiles)) if i + 512 not in used and i not in out and overwritten(i)]
    return sorted(set(out)), lost


def move_away(name, prefixes, meta, attrs, ids, old):
    """Empty the metatile slots `ids`, keeping what was in them under free ids. old = our previous block."""
    for d in old:
        meta[d - 512] = [0] * 8
        attrs[d - 512] = 0
    used = in_use(name, prefixes)
    while len(meta) + 512 <= max(ids):
        meta.append([0] * 8)
        attrs.append(0)
    full = [i for i in ids if any(meta[i - 512])]
    assert not {i for i in ids if i in used} - set(full), "an empty metatile is placed"
    free = [i for i in range(512, 1024) if i not in ids and i not in used and (
        i - 512 >= len(meta) or not any(meta[i - 512]))]
    free.sort(key=lambda i: (i not in old, i < 512 + len(meta), i))        # our old block, then new ids at the end
    to = dict(zip(sorted(full), sorted(free[:len(full)])))
    assert len(to) == len(full), name + " has no room"
    while to and len(meta) + 512 <= max(to.values()):
        meta.append([0] * 8)
        attrs.append(0)
    for a, b in to.items():
        meta[b - 512], attrs[b - 512] = meta[a - 512], attrs[a - 512]
        meta[a - 512], attrs[a - 512] = [0] * 8, 0

    paths = {P(l[f]) for l in json.load(open(P("data", "layouts", "layouts.json")))["layouts"]
             if l.get("secondary_tileset") == name for f in ("blockdata_filepath", "border_filepath")}
    maps = 0
    for p in sorted(paths):
        raw = open(p, "rb").read() if os.path.exists(p) else b""
        new = struct.pack("<%dH" % (len(raw) // 2), *(
            v & ~0x3FF | to.get(v & 0x3FF, v & 0x3FF) for v in struct.unpack("<%dH" % (len(raw) // 2), raw)))
        if new != raw:
            open(p, "wb").write(new)
            maps += 1
    path = P("include", "constants", "metatile_labels.h")
    text = open(path).read()
    for p in prefixes:
        text = re.sub(r"(METATILE_%s_\w+\s+)0x([0-9A-Fa-f]+)" % p,
                      lambda m: m[0] if int(m[2], 16) not in to else "%s0x%03X" % (m[1], to[int(m[2], 16)]), text)
    open(path, "w").write(text)
    path = P("prefabs.json")
    data = json.load(open(path))
    for p in data:
        if p["secondary_tileset"] == name and not p["name"].startswith("Route Gatehouse"):
            for c in p["metatiles"]:
                c["metatile_id"] = to.get(c["metatile_id"], c["metatile_id"])
    json.dump(data, open(path, "w"), indent=2)
    print("   moved %d metatiles (%s), re-pointed %d map files" % (
        len(to), " ".join("%03x>%03x" % i for i in to.items()), maps))


def install(name, src, ids, done):
    folder, primary, anim, prefixes = CITIES[name]
    ts = Tileset("secondary/" + folder)
    meta, attrs = [list(m) for m in ts.metatiles], list(ts.attrs)
    used = in_use(name, prefixes)
    note = ""
    prev = done.get(name, {}).get("metatiles", [])
    if prev and (name not in SAME_IDS or prev == ids):   # keep the ids, repack the tiles
        dst = prev
    elif name in SAME_IDS:
        dst = ids
    else:
        start = -(-len(meta) // 8) * 8
        if start + len(ids) <= 512:
            dst = list(range(start, start + len(ids)))
        else:
            empty = [i for i, m in enumerate(meta) if not any(m) and i + 512 not in used]
            dst = empty + list(range(len(meta), 512))
            dup, lost = spare(ts, name, used)
            dup = [i for i in dup if i not in dst]
            take = (dup + [i for i in lost if i not in dst])[:len(ids) - len(dst)]
            note = "; reclaimed %d duplicates, %d overwritten leftovers" % (
                sum(i in dup for i in take), sum(i not in dup for i in take))
            print("   reclaimed:", " ".join("%03x" % (i + 512) for i in take))
            dst = sorted(dst + take)
        assert len(dst) == len(ids) and not {i + 512 for i in dst} & used, name
        dst = [i + 512 for i in dst]
    while len(meta) + 512 <= max(dst):
        meta.append([0] * 8)
        attrs.append(0)
    def wanted():
        return {(e & 0x3FF) - 512 for m in meta for e in m if e & 0x3FF >= 512} | {0}

    tiles = {i: t for i, t in enumerate(ts.tiles)}
    before = wanted()
    if name in SAME_IDS and prev != ids:
        move_away(name, prefixes, meta, attrs, ids, prev)
    for d in dst:
        meta[d - 512] = [0] * 8
    need = wanted()
    blank = [[0] * 8] * 8
    mine = before - need if name in done else set()      # a re-run frees its own tiles and takes them again
    for i in mine:
        tiles[i] = blank
    shared = set()                                       # SAME_IDS: the tile slots to share with Tosa Port
    moved = {}
    if name in SAME_IDS:
        shared = {(e & 0x3FF) - 512 for m in ids for e in src.metatiles[m - 512] if e & 0x3FF >= 512} - anim
        spots = [i for i in range(512) if i not in need | anim | DOOR_TILES | shared]
        spots.sort(key=lambda i: (0 if i in tiles and tiles[i] == blank else 1 if i not in tiles else 2, i))
        moved = dict(zip(sorted(shared & need - {0}), spots))
        for a, b in moved.items():
            tiles[b], tiles[a] = tiles[a], blank
        for m in meta:
            for q, e in enumerate(m):
                if e & 0x3FF >= 512 and (e & 0x3FF) - 512 in moved:
                    m[q] = e & 0xFC00 | moved[(e & 0x3FF) - 512] + 512
        need = wanted()
    index = {}
    for i in sorted(need - anim - DOOR_TILES):
        if i in tiles:
            index.setdefault(key(tiles[i]), i)
    slots = [i for i in range(512) if i not in need | anim | DOOR_TILES | shared]
    slots.sort(key=lambda i: (0 if tiles.get(i, blank) == blank and i in tiles else 1 if i not in tiles else 2, i))
    new = {}

    def entry(e):
        n = e & 0x3FF
        if n < 512:
            return e
        t = src.tiles[n - 512]
        if n - 512 in shared:
            new[n - 512] = t
            return e
        for v, f in flips(t):
            if key(v) in index:
                return index[key(v)] + 512 | (e & 0xC00) ^ f | e & 0xF000
        s = slots.pop(0)
        new[s] = t
        index[key(t)] = s
        return s + 512 | e & 0xFC00

    for m, d in zip(ids, dst):
        meta[d - 512] = [entry(e) for e in src.metatiles[m - 512]]
        attrs[d - 512] = src.attrs[m - 512]

    arrow = done.get(name, {}).get("grass_south_arrow")
    if name in SAME_IDS:
        general = Tileset("primary/general")
        if arrow is None:
            arrow = next(i for i in range(0x3D8, 1024) if i not in used and (
                i - 512 >= len(meta) or not any(meta[i - 512])))
        while len(meta) + 512 <= arrow:
            meta.append([0] * 8)
            attrs.append(0)
        meta[arrow - 512] = list(general.metatiles[GRASS])
        attrs[arrow - 512] = general.attrs[GRASS] & 0xFF00 | MB_SOUTH_ARROW_WARP

    path = os.path.join(ts.dir, "tiles.png")
    img = Image.open(path)
    top = max([*new, *moved.values()])
    size = (img.width, max(img.height, (top // (img.width // 8) + 1) * 8))
    big = Image.new("P", size, 0)
    big.putpalette(img.getpalette())
    big.paste(img, (0, 0))
    px = big.load()
    art = sum(tiles.get(s, blank) != blank for s in new)
    for s, t in {**{i: blank for i in mine | set(moved)}, **{b: tiles[b] for b in moved.values()}, **new}.items():
        for y in range(8):
            for x in range(8):
                px[s % (img.width // 8) * 8 + x, s // (img.width // 8) * 8 + y] = t[y][x]
    big.save(path, bits=4)
    open(os.path.join(ts.dir, "metatiles.bin"), "wb").write(struct.pack("<%dH" % (len(meta) * 8), *sum(meta, [])))
    open(os.path.join(ts.dir, "metatile_attributes.bin"), "wb").write(struct.pack("<%dH" % len(attrs), *attrs))

    text = open(GRAPHICS, newline="").read()             # the ROM only gets the first -num_tiles tiles
    m = re.search(r'secondary/%s/tiles\.png", "[^"]+", "-num_tiles (\d+)' % folder, text)
    if m and int(m[1]) <= top:
        text = text[:m.start(1)] + str(top + 1) + text[m.end(1):]
        open(GRAPHICS, "w", newline="").write(text)
    print("%s: metatiles %03x-%03x, %d new tiles (%d over unused art)%s; left: %d metatiles, %d tiles"
          % (name, min(dst), max(dst), len(new), art, note, 512 - sum(map(any, meta)), len(slots)))
    return dict(zip(ids, dst)), arrow


def main():
    kit = json.load(open(os.path.join(HERE, "kit.json")))["tosa"]
    done = json.load(open(OUT)) if os.path.exists(OUT) else {}
    src = Tileset("secondary/tosa_port")
    ids = list(dict.fromkeys(v & 0x3FF for k in PIECES for r in kit[k]["rows"] for v in r if v is not None))
    out = {}
    for name in CITIES:
        to, arrow = install(name, src, ids, done)
        out[name] = {"primary": CITIES[name][1], "metatiles": list(to.values())}
        if arrow:
            out[name]["grass_south_arrow"] = arrow
        for k in PIECES:
            rows = [[None if v is None else v & ~0x3FF | to[v & 0x3FF] for v in r] for r in kit[k]["rows"]]
            out[name][k] = {"size": kit[k]["size"], "warps": kit[k]["warps"], "rows": rows}
    text = json.dumps(out, indent=1)
    text = re.sub(r"\[[^\[\]{}]*\]", lambda m: re.sub(r"\s+", " ", m[0]), text)
    open(OUT, "w").write(text + "\n")


if __name__ == "__main__":
    main()
