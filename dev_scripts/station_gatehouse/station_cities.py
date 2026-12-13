#!/usr/bin/env python3
"""
Copy the S2 train station (kit.json: station, station_nocanopy) from gTileset_TosaPort into gTileset_Lilycove, and
add a "Train Station" prefab per version for both tilesets.

The art and behaviours are Tosa Port's, byte for byte (the station only uses General's palettes 1-3). The ids are
Lilycove's own: 38 metatiles from 0x390, in what was an empty block, so nothing already in the tileset moves and no
map file is touched. The tiles go in slots no metatile points at, never the last 16 (field_door.c draws opening
doors there). Keep a station at least 8 cells from a border with a map on another tileset: next door draws it with
its own tiles.

kit_station_cities.json records the ids. Running this again gives the same result. Reload Porymap's project after.

usage: .venv/bin/python dev_scripts/station_gatehouse/station_cities.py
"""
import json
import os
import struct

from PIL import Image

from cities import DOOR_TILES, P, Tileset, flips, in_use, key

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, "kit_station_cities.json")
NAME, FOLDER, FIRST = "gTileset_Lilycove", "lilycove", 0x390
PIECES = {"station_nocanopy": "Train Station", "station": "Train Station (rear canopy)"}
BLANK = [[0] * 8] * 8


def main():
    kit = json.load(open(os.path.join(HERE, "kit.json")))["tosa"]
    src, ts = Tileset("secondary/tosa_port"), Tileset("secondary/" + FOLDER)
    ids = list(dict.fromkeys(v & 0x3FF for k in PIECES for r in kit[k]["rows"] for v in r if v is not None))
    assert min(ids) >= 512
    to = {m: FIRST + i for i, m in enumerate(ids)}
    meta, attrs = [list(m) for m in ts.metatiles], list(ts.attrs)
    rerun = os.path.exists(OUT)
    if not rerun:
        used = in_use(NAME, ("Lilycove",))
        assert not [d for d in to.values() if d in used or any(meta[d - 512])], "a target metatile is taken"

    wanted = lambda: {(e & 0x3FF) - 512 for m in meta for e in m if e & 0x3FF >= 512} | {0}  # noqa: E731
    before = wanted()
    for d in to.values():
        meta[d - 512] = [0] * 8
    need = wanted()
    tiles = {i: BLANK if i in before - need else t for i, t in enumerate(ts.tiles)}     # a re-run frees its own
    index = {}
    for i in sorted(need - DOOR_TILES):
        if i in tiles:
            index.setdefault(key(tiles[i]), i)
    slots = [i for i in range(512) if i not in need | DOOR_TILES and tiles.get(i, BLANK) == BLANK]
    new = {}

    def entry(e):
        if e & 0x3FF < 512:
            return e
        t = src.tiles[(e & 0x3FF) - 512]
        for v, f in flips(t):
            if key(v) in index:
                return index[key(v)] + 512 | (e & 0xC00) ^ f | e & 0xF000
        s = slots.pop(0)
        new[s] = t
        index[key(t)] = s
        return s + 512 | e & 0xFC00

    for m, d in to.items():
        assert all(e >> 12 < 6 for e in src.metatiles[m - 512] if e & 0x3FF)
        meta[d - 512] = [entry(e) for e in src.metatiles[m - 512]]
        attrs[d - 512] = src.attrs[m - 512]

    path = os.path.join(ts.dir, "tiles.png")
    img = Image.open(path)
    big = Image.new("P", (img.width, max(img.height, (max(new) // 16 + 1) * 8)), 0)
    big.putpalette(img.getpalette())
    big.paste(img, (0, 0))
    px = big.load()
    for s, t in {**{i: BLANK for i in before - need}, **new}.items():
        for y in range(8):
            for x in range(8):
                px[s % 16 * 8 + x, s // 16 * 8 + y] = t[y][x]
    big.save(path, bits=4)
    open(os.path.join(ts.dir, "metatiles.bin"), "wb").write(struct.pack("<%dH" % (len(meta) * 8), *sum(meta, [])))
    open(os.path.join(ts.dir, "metatile_attributes.bin"), "wb").write(struct.pack("<%dH" % len(attrs), *attrs))

    out = {NAME: {"primary": "gTileset_General", "metatiles": list(to.values())}}
    for k in PIECES:
        out[NAME][k] = {**kit[k], "rows": [[None if v is None else v & ~0x3FF | to[v & 0x3FF] for v in r]
                                          for r in kit[k]["rows"]]}
    json.dump(out, open(OUT, "w"), indent=1)

    path = P("prefabs.json")
    data = json.load(open(path))
    for sec, pieces in (("gTileset_TosaPort", kit), (NAME, out[NAME])):
        for k, name in PIECES.items():
            w, h = pieces[k]["size"]
            e = {"name": name, "width": w, "height": h, "primary_tileset": "gTileset_General",
                 "secondary_tileset": sec, "metatiles": [
                     {"x": x, "y": y, "metatile_id": v & 0x3FF, "collision": v >> 10 & 3, "elevation": v >> 12}
                     for y, r in enumerate(pieces[k]["rows"]) for x, v in enumerate(r) if v is not None]}
            data = [p for p in data if (p["name"], p["secondary_tileset"]) != (name, sec)] + [e]
    json.dump(data, open(path, "w"), indent=2)
    print("%s: metatiles %03x-%03x, %d new tiles, %d empty slots left"
          % (NAME, FIRST, max(to.values()), len(new), len(slots)))


if __name__ == "__main__":
    main()
