#!/usr/bin/env python3
"""
Give the Railway Tunnels their own escalator (gTileset_UrbanPlatform), drawn over the concrete floor.

The tunnels used the station platform's up escalator with a few pieces redrawn. Its steps have a column of cream
platform floor baked into their right edge (the lower rail had a speck of it too), and the two redrawn top pieces had one frame each, so they stood still
while the rest moved. This adds every frame on concrete; src/fldeff_escalator.c plays them (the
METATILE_UrbanPlatform_TunnelEscalator_* tables). Pixels come from the platform's own frames, nothing is redrawn.

    Tile0 Tile1    Tile0 and Tile1 are the top rail, Tile3 the steps the player stands on.
    Tile2 Tile3    Tile2 has no floor in it: the tunnels use the platform's, 0x288-0x28C.

Run it after install.py if that is ever re-run: install.py rewrites the end of the metatile list. Safe to repeat.

usage: .venv/bin/python dev_scripts/station_dungeon/escalator.py
"""
import json
import os
import struct
import sys

from PIL import Image

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
sys.path.insert(0, os.path.join(ROOT, "dev_scripts", "rail_tileset"))
from tsio import Tileset  # noqa: E402

CREAM = 15                                     # platform floor, in the escalator's palette
TILE0, TILE1 = (0x294, 0x338, 0x33A), (0x295, 0x339, 0x33B)           # frames 0-2
TILE3 = (0x33C, 0x33D, 0x33E)
PLATFORM0, PLATFORM1, PLATFORM3 = (0x280, 0x282, 0x284), (0x281, 0x283, 0x285), (0x289, 0x28B, 0x28D)
STEP_TILES = (104, 105, 106)                   # blank tile slots for the three step edges
FLOOR = 0x2B3                                  # the concrete slab under the steps
LOWER_RAIL, PLATFORM_LOWER_RAIL, LOWER_RAIL_TILE = 0x293, 0x291, 107  # under Tile3, doesn't move
LAYER_COVERED = 0x1000
LAYOUT = "LAYOUT_RAILWAY_TUNNELS_B1F"


def main():
    ts = Tileset("secondary/urban_platform")
    meta, attrs = [list(m) for m in ts.metatiles], list(ts.attrs)
    while len(meta) + 512 <= max(TILE3):
        meta.append([0] * 8)
        attrs.append(0)
    img = Image.open(os.path.join(ts.dir, "tiles.png"))
    px = img.load()

    def without_floor(entry, s):
        """Copy a tile into blank slot s with the cream made see-through."""
        new = [[0 if v == CREAM else v for v in r] for r in ts.tiles[(entry & 0x3FF) - 512]]
        assert ts.tiles[s] in ([[0] * 8] * 8, new), "tile slot %d is taken" % s
        for y in range(8):
            for x in range(8):
                px[s % 16 * 8 + x, s // 16 * 8 + y] = new[y][x]
        return entry & 0xFC00 | s + 512

    rail, end = meta[PLATFORM_LOWER_RAIL - 512][:2]
    meta[LOWER_RAIL - 512] = meta[FLOOR - 512][:4] + [rail, without_floor(end, LOWER_RAIL_TILE), 0, 0]
    attrs[LOWER_RAIL - 512] = LAYER_COVERED
    for f in range(3):
        for dst, src, first in ((TILE0[f], PLATFORM0[f], TILE0[0]), (TILE1[f], PLATFORM1[f], TILE1[0])):
            meta[dst - 512] = meta[first - 512][:4] + meta[src - 512][4:]     # our floor, the platform's rail
            attrs[dst - 512] = attrs[first - 512]
        left, right = meta[PLATFORM3[f] - 512][:2]
        right = without_floor(right, STEP_TILES[f])
        meta[TILE3[f] - 512] = meta[FLOOR - 512][:4] + [left, right, left, right]
        attrs[TILE3[f] - 512] = attrs[PLATFORM3[f] - 512] & 0xFFF | LAYER_COVERED
    img.save(os.path.join(ts.dir, "tiles.png"), bits=4)
    open(os.path.join(ts.dir, "metatiles.bin"), "wb").write(struct.pack("<%dH" % (len(meta) * 8), *sum(meta, [])))
    open(os.path.join(ts.dir, "metatile_attributes.bin"), "wb").write(struct.pack("<%dH" % len(attrs), *attrs))

    path = next(l for l in json.load(open(os.path.join(ROOT, "data", "layouts", "layouts.json")))["layouts"]
                if l.get("id") == LAYOUT)["blockdata_filepath"]
    path = os.path.join(ROOT, path)
    raw = open(path, "rb").read()
    cells = struct.unpack("<%dH" % (len(raw) // 2), raw)
    new = [v & ~0x3FF | TILE3[0] if v & 0x3FF == PLATFORM3[0] else v for v in cells]
    open(path, "wb").write(struct.pack("<%dH" % len(new), *new))
    print("%s: %d step cells re-pointed" % (LAYOUT, sum(a != b for a, b in zip(cells, new))))


if __name__ == "__main__":
    main()
