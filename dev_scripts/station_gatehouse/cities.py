#!/usr/bin/env python3
"""
Copy the route gatehouse (kit.json: checkpoint_ns, checkpoint_ew) from gTileset_TosaPort into the secondary
tileset of every town that isn't on Tosa Port, so any town can have a gateway's exterior.

The art and behaviours are Tosa Port's, byte for byte; only the tile slots and metatile ids differ. Nothing that
a map, script, door or metatile already uses is touched:
  * metatiles go after the tileset's last one, as one block (Porymap shows it as six rows of eight);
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


def install(name, src, ids, done):
    folder, primary, anim, prefixes = CITIES[name]
    ts = Tileset("secondary/" + folder)
    meta, attrs = [list(m) for m in ts.metatiles], list(ts.attrs)
    used = in_use(name, prefixes)
    note = ""
    if name in done:                                     # keep the ids, repack the tiles
        dst = done[name]["metatiles"]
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
    for d in dst:
        meta[d - 512] = [0] * 8
    need = wanted()
    blank = [[0] * 8] * 8
    mine = before - need if name in done else set()      # a re-run frees its own tiles and takes them again
    for i in mine:
        tiles[i] = blank
    index = {}
    for i in sorted(need - anim - DOOR_TILES):
        if i in tiles:
            index.setdefault(key(tiles[i]), i)
    slots = [i for i in range(512) if i not in need | anim | DOOR_TILES]
    slots.sort(key=lambda i: (0 if tiles.get(i, blank) == blank and i in tiles else 1 if i not in tiles else 2, i))
    new = {}

    def entry(e):
        n = e & 0x3FF
        if n < 512:
            return e
        t = src.tiles[n - 512]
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

    path = os.path.join(ts.dir, "tiles.png")
    img = Image.open(path)
    top = max(new)
    size = (img.width, max(img.height, (top // (img.width // 8) + 1) * 8))
    big = Image.new("P", size, 0)
    big.putpalette(img.getpalette())
    big.paste(img, (0, 0))
    px = big.load()
    art = sum(tiles.get(s, blank) != blank for s in new)
    for s, t in {**{i: blank for i in mine}, **new}.items():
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
    return dict(zip(ids, dst))


def main():
    kit = json.load(open(os.path.join(HERE, "kit.json")))["tosa"]
    done = json.load(open(OUT)) if os.path.exists(OUT) else {}
    src = Tileset("secondary/tosa_port")
    ids = list(dict.fromkeys(v & 0x3FF for k in PIECES for r in kit[k]["rows"] for v in r if v is not None))
    out = {}
    for name in CITIES:
        to = install(name, src, ids, done)
        out[name] = {"primary": CITIES[name][1], "metatiles": list(to.values())}
        for k in PIECES:
            rows = [[None if v is None else v & ~0x3FF | to[v & 0x3FF] for v in r] for r in kit[k]["rows"]]
            out[name][k] = {"size": kit[k]["size"], "warps": kit[k]["warps"], "rows": rows}
    text = json.dumps(out, indent=1)
    text = re.sub(r"\[[^\[\]{}]*\]", lambda m: re.sub(r"\s+", " ", m[0]), text)
    open(OUT, "w").write(text + "\n")


if __name__ == "__main__":
    main()
