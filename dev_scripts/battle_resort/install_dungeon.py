#!/usr/bin/env python3
"""Install the Battle Dungeon's new outside (V2, the owner's pick, 2026-12-25): the grey-stone cave in a knoll deep in the woods of the
Battle Park's north-east corner, reached by a winding trail. The drawing is dungeon.py (look B); this only packs it. Close Porymap first.

- The old Pike's Seviper goes. Its metatiles (0x283-0x2BB) hold the new cells, and its own tiles plus the pair's unused ones hold the new
  tiles: the secondary first, then the primary. Slots 299-495 of the secondary are left alone, as the Ferris wheel's animation is copied
  there every frame.
- Palette 6 (unused till now) is the stone's; its flame colours are listed in 06.pla, so they stay lit at night.
- The woods are the park's own tree pieces. Column 47 and everything west of it are untouched (the Ferris wheel reaches into 47).
- The door is still warp 2 (the Pyramid lobby's exit points at it), now at (55, 7).

Edits the installed files in place, so install_park.py must not be rerun after this (it would bring the Seviper back).

usage: .venv/bin/python -B dev_scripts/battle_resort/install_dungeon.py [--dry]"""
import json
import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import dungeon as D
from PIL import Image

LAYOUT = "data/layouts/PoketopiaPark/map.bin"
MAPJSON = "data/maps/PoketopiaPark/map.json"
TILES = {"p": "data/tilesets/primary/battle_park/tiles.png", "s": "data/tilesets/secondary/battle_park/tiles.png"}
SEC = "data/tilesets/secondary/battle_park/"
WHEEL_ANIM = range(512 + 299, 512 + 299 + 197)
COVERED = 0x1000
MB_NON_ANIMATED_DOOR = 0x60
SOLID, GROUND = 1 << 10, 3 << 12
FLAMES = (10, 11, 15)                               # pal 6: flame yellow, orange and the white core


def jasc(cols):
    return "JASC-PAL\r\n0100\r\n16\r\n" + "".join("%d %d %d\r\n" % tuple(c) for c in cols)


def main(dry):
    g = D.park_cells()
    assert g[18 * D.W + 52] & 1023 == 0x2AF, "the Seviper's door isn't at (52, 18): already installed?"
    free, sev = D.budget()
    free = [t for t in free if t not in WHEEL_ANIM]
    free = [t for t in free if t >= 512] + [t for t in free if t < 512]        # the secondary's first
    cv, cells, pk = D.build("B")
    assert len(pk.tiles) <= len(free), (len(pk.tiles), len(free))
    slot = {("new", k): free[k] for k in range(len(pk.tiles))}
    ids = sorted(sev)
    assert len(cells) <= len(ids), (len(cells), len(ids))
    print("%d tiles into %d free slots (%d in the primary), %d metatiles into the Seviper's %d" % (
        len(pk.tiles), len(free), sum(1 for k in range(len(pk.tiles)) if free[k] < 512), len(cells), len(ids)))

    # tiles: the Seviper's own are blanked first, then the new ones written
    ims = {k: Image.open(p) for k, p in TILES.items()}
    pxs = {k: im.load() for k, im in ims.items()}

    def put(n, t):
        im, base = ("s", 512) if n >= 512 else ("p", 0)
        n -= base
        for j in range(8):
            for i in range(8):
                pxs[im][n % 16 * 8 + i, n // 16 * 8 + j] = t[j][i] if t else 0
    for n in free:
        put(n, None)
    for k, t in enumerate(pk.tiles):
        put(free[k], t)

    def entry(e):
        (kind, n), hf, vf, pal = e
        n = slot[kind, n] if kind == "new" else n
        return n | hf << 10 | vf << 11 | pal << 12

    # metatiles
    raw = bytearray(open(SEC + "metatiles.bin", "rb").read())
    attr = bytearray(open(SEC + "metatile_attributes.bin", "rb").read())
    for v in ids:
        struct.pack_into("<8H", raw, (v - 512) * 16, *([0] * 8))
        struct.pack_into("<H", attr, (v - 512) * 2, 0)
    where = {}
    for v, (cell, (bottom, top)) in zip(ids, sorted(cells.items(), key=lambda c: (c[0][1], c[0][0]))):
        struct.pack_into("<8H", raw, (v - 512) * 16, *(entry(e) for e in bottom + top))
        struct.pack_into("<H", attr, (v - 512) * 2, COVERED | (MB_NON_ANIMATED_DOOR if cell == D.DOOR else 0))
        where[cell] = v

    # the map: the woods, then the drawing's cells. The knoll is solid but its door; the torch posts are solid; the rest is ground
    new = D.new_ground(g)
    ax, ay = D.WOODS_AT
    posts = {(D.DOOR[0] - 2, D.DOOR[1] + 1), (D.DOOR[0] + 2, D.DOOR[1] + 1)}
    for (x, y), v in where.items():
        knoll = D.WOODS[y - ay][x - ax] == "K" if 0 <= y - ay < len(D.WOODS) and 0 <= x - ax < len(D.WOODS[0]) else False
        new[y * D.W + x] = v | (0 if (x, y) == D.DOOR else SOLID if knoll or (x, y) in posts else GROUND)
    for x, y in posts:
        assert (x, y) in where, (x, y)

    # the door warp, still number 2
    m = json.load(open(MAPJSON))
    w = m["warp_events"][2]
    assert w["dest_map"] == "MAP_BATTLE_FRONTIER_BATTLE_PYRAMID_LOBBY", w
    w["x"], w["y"] = D.DOOR

    if dry:
        print("dry run: nothing written")
        return
    for k, im in ims.items():
        im.save(TILES[k])
    open(SEC + "metatiles.bin", "wb").write(raw)
    open(SEC + "metatile_attributes.bin", "wb").write(attr)
    pal = D.LOOKS["B"]["pal6"]
    open(SEC + "palettes/06.pal", "w", newline="").write(jasc(pal))
    open(SEC + "palettes/06.pla", "w").write("# Battle Dungeon torch flames, lit at night\n"  # no 0 line: colour 0 would be the lamp colour, and it is navy
                                            + "".join("%d\n" % i for i in FLAMES))
    open(LAYOUT, "wb").write(struct.pack("<%dH" % len(new), *new))
    open(MAPJSON, "w").write(json.dumps(m, indent=2, ensure_ascii=False) + "\n")
    print("written; door at", D.DOOR, "metatile 0x%x" % where[D.DOOR])


if __name__ == "__main__":
    main("--dry" in sys.argv)
