#!/usr/bin/env python3
"""
Install the approved station furniture into gTileset_UrbanInterior and gTileset_UrbanPlatform.

Approved (round 1): option B's perforated steel benches, option A's vending machine, Mauville
Game Corner's bin and the side-on seats. The art comes from art.py, the same code that drew the mockups.

The metatile ids are the same in both tilesets: two picker rows in the blank block at 0x240.
kit.json records them, and the tile range used in each tileset, so re-running rewrites the same slots.
export_tileset.py (concourse) and station_dungeon/install.py (platform) rewrite those tilesets
without this kit: run this again after either of them.

usage: .venv/bin/python dev_scripts/station_furniture/install.py
"""
import json
import os
import struct

from PIL import Image

import art
from art import ROOT, SHADOWS, paving
from tsio import Pair

KIT = os.path.join(art.HERE, "kit.json")
FIRST = 0x240
MB_NORMAL, MB_TRASH_CAN = 0x00, 0xE4
LAYER_NORMAL, LAYER_COVERED = 0, 1
EMPTY = [[0] * 16 for _ in range(16)]


def pieces():
    """Two picker rows: (name, top art, its palette, shadow name or None, behaviour, layer type).
    Row 0 is the version for even map rows (Paving_A), row 1 for odd rows (Paving_B); the two machine
    columns are whole 1x2 machines whose base stands on an even / an odd row."""
    up, lo = art.vending("A")
    b, side = art.bench_perforated(), art.bench_side()
    out = []
    for v in "AB":
        if v == "A":
            out += [("VendingMachine_Top_" + w, up, 10, None, MB_NORMAL, LAYER_NORMAL, None) for w in "AB"]
        else:
            out += [("VendingMachine_Base_" + w, lo, 10, "vend", MB_NORMAL, LAYER_COVERED, w) for w in "AB"]
        out.append(("Bin_" + v, art.bin_(), 10, "bin", MB_TRASH_CAN, LAYER_COVERED, v))
        out += [("MetalBench_%s_%s" % (k, v), b[k], 5, "perf_" + k, MB_NORMAL, LAYER_COVERED, v) for k in "LMR"]
        out += [("MetalSeat_FaceLeft_" + v, side, 5, "side_l", MB_NORMAL, LAYER_COVERED, v),
                ("MetalSeat_FaceRight_" + v, art.mirror(side), 5, "side_r", MB_NORMAL, LAYER_COVERED, v)]
    return out


def quad(g, q):
    qx, qy = q % 2 * 8, q // 2 * 8
    return tuple(tuple(g[qy + y][qx:qx + 8]) for y in range(8))


def flips(t):
    return [(t, 0), (tuple(r[::-1] for r in t), 1 << 10), (t[::-1], 2 << 10), (tuple(r[::-1] for r in t[::-1]), 3 << 10)]


def install(name, kit):
    pair = Pair("primary/building", "secondary/" + name)
    ts = pair.s
    path = os.path.join(ts.dir, "tiles.png")
    img = Image.open(path)
    assert img.mode == "P"
    tw = img.width // 8
    old = kit.get(name)
    count = len(ts.tiles)
    mine = range(old["tile_base"], old["tile_base"] + old["tiles"]) if old and old["tile_base"] < count else range(0)
    base = mine.start if mine else count
    bank = {}
    for i, t in enumerate(ts.tiles):
        if i not in mine:
            bank.setdefault(tuple(map(tuple, t)), i)
    tiles = []

    def entry(t, pal):
        if not any(map(any, t)):
            return 0
        for v, f in flips(t):
            if v in bank:
                return 512 + bank[v] | f | pal << 12
        bank[t] = base + len(tiles)
        tiles.append(t)
        return 512 + bank[t] | pal << 12

    cells = []
    for _, top, pal, shadow, mb, layer, v in pieces():
        bottom = paving(pair, v, SHADOWS[shadow]) if v else EMPTY
        ents = [0] * 8
        for q in range(4):
            t = quad(top, q)
            if layer == LAYER_COVERED and all(map(all, t)):        # opaque: nothing shows below it
                ents[q] = entry(t, pal)
            else:
                ents[q] = entry(quad(bottom, q), art.PAVE_PAL)
                ents[4 + q] = entry(t, pal)
        cells.append((ents, mb | layer << 12))

    if mine:
        assert len(tiles) <= len(mine) or mine.stop == count, "other tiles follow this kit"
    # 496-511 are where opening doors are drawn
    assert base + len(tiles) <= 496, "out of tiles"
    total = max(count, base + len(tiles))
    out = Image.new("P", (img.width, (total + tw - 1) // tw * 8), 0)
    out.putpalette(img.getpalette())
    out.paste(img, (0, 0))
    for i, t in enumerate(tiles):
        s = base + i
        for y in range(8):
            for x in range(8):
                out.putpixel((s % tw * 8 + x, s // tw * 8 + y), t[y][x])

    i0 = FIRST - 512
    for i in range(i0, i0 + len(cells)):
        # the blank block is filled with copies of 0x200, the plain black void
        assert old or (ts.metatiles[i] == ts.metatiles[0] and not ts.attrs[i]), "0x%03X is in use" % (512 + i)
    for i, (ents, attr) in enumerate(cells):
        ts.metatiles[i0 + i] = tuple(ents)
        ts.attrs[i0 + i] = attr
    out.save(path)
    with open(os.path.join(ts.dir, "metatiles.bin"), "wb") as f:
        f.write(b"".join(struct.pack("<8H", *m) for m in ts.metatiles))
    with open(os.path.join(ts.dir, "metatile_attributes.bin"), "wb") as f:
        f.write(struct.pack("<%dH" % len(ts.attrs), *ts.attrs))
    kit[name] = {"tile_base": base, "tiles": max(len(tiles), len(mine))}
    print("%s: %d new tiles at %d (%d of 512 slots used)" % (name, len(tiles), base, total))


def main():
    kit = json.load(open(KIT)) if os.path.exists(KIT) else {}
    for name in ("urban_interior", "urban_platform"):
        install(name, kit)
    kit["metatiles"] = {p[0]: "0x%03X" % (FIRST + i) for i, p in enumerate(pieces())}
    with open(KIT, "w") as f:
        json.dump(kit, f, indent=1)
        f.write("\n")


if __name__ == "__main__":
    main()
