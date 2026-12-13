#!/usr/bin/env python3
"""Add the freestanding GYM sign (gym_sign_src.png, 16x32) to gTileset_General: metatile 0x0EC is the top half,
0x0F4 (the cell below it in Porymap's picker) the bottom half, on grass.

- Sign pixels -> General palette 1 (existing colours only). The translucent shadow -> palette 2's dark grass, in
  the bottom half's bottom layer.
- The ten tiles are the last leftovers of the pre-ekat99 trees. No placed, labelled, kit or prefab metatile uses
  them. A few unplaced secondary metatiles (Petalburg, Lavaridge, Rustboro, SeviiIslands, UbeCity) still point at
  them and were already broken trees.
- The top half is LAYER_NORMAL and walkable, so the player passes behind the sign; the bottom half is
  LAYER_COVERED and solid.

Run dev_scripts/snow_tileset/general_snow.py afterwards: General_Snow shares these metatiles.

Usage: .venv/bin/python dev_scripts/gym_sign/install_general.py
"""
import json
import os
import struct

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
TS = os.path.join(ROOT, "data/tilesets/primary/general")
TOP, BOTTOM = 0x0EC, 0x0F4
TILES = [40, 41, 56, 57, 416, 417, 418, 419, 420, 421]     # 8 sign tiles, then 2 grass + shadow
SIGN_PAL, GRASS_PAL, SHADOW_IDX = 1, 2, 14
GRASS = [2 | GRASS_PAL << 12, 3 | GRASS_PAL << 12, 3 | GRASS_PAL << 12, 2 | GRASS_PAL << 12]
COLOURS = {  # source rgb -> General pal 1 index
    (240, 240, 248): 1,   # 255,255,255
    (200, 216, 232): 3,   # 189,205,230
    (144, 160, 176): 4,   # 156,180,222
    (103, 124, 146): 5,   # 131,131,139
    (64, 72, 104): 7,     # 65,74,106
    (216, 104, 96): 13,   # 222,106,98
    (200, 80, 72): 14,    # 205,65,82
}
SHADOW_SRC = (61, 61, 65)
LAYER_COVERED = 1 << 12


def main():
    src = Image.open(os.path.join(HERE, "gym_sign_src.png")).convert("RGBA")
    assert src.size == (16, 32)
    sign = [[0] * 16 for _ in range(32)]
    shadow = set()
    for y in range(32):
        for x in range(16):
            r, g, b, a = src.getpixel((x, y))
            if a and (r, g, b) == SHADOW_SRC:
                shadow.add((x, y))
            elif a:
                sign[y][x] = COLOURS[(r, g, b)]
    assert min(y for _, y in shadow) >= 24

    path = os.path.join(TS, "tiles.png")
    img = Image.open(path)
    assert img.mode == "P" and img.width == 128
    px = img.load()
    tiles = [[row[x:x + 8] for row in sign[y:y + 8]] for y in range(0, 32, 8) for x in (0, 8)]
    for q, grass in ((0, 3), (1, 2)):
        tiles.append([[SHADOW_IDX if (q * 8 + x, 24 + y) in shadow else
                       px[grass % 16 * 8 + x, grass // 16 * 8 + y] & 15 for x in range(8)] for y in range(8)])
    for slot, t in zip(TILES, tiles):
        for y in range(8):
            for x in range(8):
                px[slot % 16 * 8 + x, slot // 16 * 8 + y] = t[y][x]

    s = [t | SIGN_PAL << 12 for t in TILES[:8]]
    ents = {TOP: GRASS + s[:4],
            BOTTOM: GRASS[:2] + [t | GRASS_PAL << 12 for t in TILES[8:]] + s[4:]}
    mpath, apath = os.path.join(TS, "metatiles.bin"), os.path.join(TS, "metatile_attributes.bin")
    meta, attr = bytearray(open(mpath, "rb").read()), bytearray(open(apath, "rb").read())
    for m, e in ents.items():
        new = struct.pack("<8H", *e)
        assert meta[m * 16:m * 16 + 16] in (bytes(16), new), "metatile 0x%03X is taken" % m
        meta[m * 16:m * 16 + 16] = new
        attr[m * 2:m * 2 + 2] = struct.pack("<H", LAYER_COVERED if m == BOTTOM else 0)
    img.save(path, bits=4)
    open(mpath, "wb").write(meta)
    open(apath, "wb").write(attr)

    path = os.path.join(ROOT, "prefabs.json")
    data = json.load(open(path))
    entry = {"name": "Gym Sign", "width": 1, "height": 2, "primary_tileset": "gTileset_General",
             "secondary_tileset": "", "metatiles": [
                 {"x": 0, "y": 0, "metatile_id": TOP, "collision": 0, "elevation": 3},
                 {"x": 0, "y": 1, "metatile_id": BOTTOM, "collision": 1, "elevation": 0}]}
    data = [p for p in data if p["name"] != "Gym Sign"] + [entry]
    json.dump(data, open(path, "w"), indent=2)
    print("installed: top 0x%03X, bottom 0x%03X" % (TOP, BOTTOM))


if __name__ == "__main__":
    main()
