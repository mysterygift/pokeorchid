"""W7: put Marlin Co.'s warehouse units into the game, each in its own tileset, from w7_units.py.

usage, from the repo root: .venv/bin/python -B dev_scripts/water_plant/w7_install.py [Unit2 ...] [--dry] [--maps]
--maps also writes each unit's map.json (its people, pallets, warps and signs): not after editing them in Porymap.

Each room: its colours fitted into palettes 6 to 12 (w7_pal.py: near shades merged, the count printed), packed (pack.py), written, rendered back
from the files and compared with the drawing square by square, and registered (graphics.h, metatiles.h, headers.h, tilesets.h,
layouts.json)."""
import json
import os
import struct
from PIL import Image
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, os.path.join(HERE, "..", "desalination_plant")]
import pack  # noqa: E402    first: it teaches kit.Room to remember its blocks
import kit  # noqa: E402
import w7_pal  # noqa: E402
import w7_units as U  # noqa: E402
import register as REG  # noqa: E402

SOLID, FLOOR = 1 << 10, 3 << 12
MB_NON_ANIMATED_DOOR = 0x60


class Packed:
    """what pack.pack reads: the picture, its size, and the block each square was drawn from"""
    def __init__(self, m, im):
        self.im, self.w, self.h = im, m.w, m.h
        self.base = {(x, y): (U.SEC, m.g[y][x]) for y in range(m.h) for x in range(m.w)}


def tileset_name(key):
    return "industrial_park_" + key.lower()          # Unit2 -> industrial_park_unit2


def install(key, dry):
    m = U.UNITS[key]()
    sec, layout = tileset_name(key), "IndustrialPark_" + key
    vs = list(getattr(m, "variants", {}).values())
    base = m.image()
    whole = Image.new("RGBA", (base.width, base.height * (1 + len(vs))))   # every state fitted to the palettes together
    for i, pic in enumerate([base] + [v.im for v in vs]):
        whole.paste(pic, (0, i * base.height))
    whole, pals, merged = w7_pal.fit(whole)
    im = whole.crop((0, 0, base.width, base.height))
    for i, v in enumerate(vs):
        v.im = whole.crop((0, (i + 1) * base.height, base.width, (i + 2) * base.height))
    print("%s: %s" % (m.name, w7_pal.report(merged)))
    pk = pack.Pack(pals)
    pk.kept, pk.home = set(), None
    special = dict(m.special)
    for q in getattr(m, "doors", ()):
        special[q] = MB_NON_ANIMATED_DOOR
    room = Packed(m, im)
    grid = pack.pack(pk, room, m.name, special)
    for v in getattr(m, "variants", {}).values():                     # puzzle states: their squares packed into the same set
        vs = dict(special)
        vs.update(getattr(v, "special", {}))
        v.blocks = pack.pack(pk, Packed(m, v.im), m.name + " " + v.name, vs)
    print("%s: %d tiles of 496, %d blocks of 511, palettes %s" % (sec, sum(t is not None for t in pk.tiles), len(pk.meta), sorted(i for i in pk.pals if i > 5)))
    if pk.why:
        print("squares that don't fit:", pk.why[:8])
        return 1
    e = pk.quad(tuple([w7_pal.c5((0, 0, 0))] * 64))[0]
    dark = pk.add((e,) * 4 + (0,) * 4, pack.COVERED)
    height = getattr(m, "height", {})                                 # raised floors (Unit 3's mezzanine): elevation 4, the rest 3
    cells = [grid[y][x] | (SOLID if (x, y) in m.solid else 0) | height.get((x, y), 3) << 12 for y in range(m.h) for x in range(m.w)]
    m.cells = cells
    if dry:
        return 0
    pack.write(pk, kit.ROOT + "/data/tilesets/secondary/" + sec)
    d = kit.ROOT + "/data/layouts/" + layout
    os.makedirs(d, exist_ok=True)
    open(d + "/map.bin", "wb").write(struct.pack("<%dH" % len(cells), *cells))
    open(d + "/border.bin", "wb").write(struct.pack("<4H", *[dark | SOLID] * 4))
    bad = pack.same(room, grid, sec)[1]
    print("differs from the drawing at", bad)
    for v in getattr(m, "variants", {}).values():
        vb = pack.same(Packed(m, v.im), v.blocks, sec)[1]
        print("  %s differs from its drawing at" % v.name, vb)
        bad = bad + vb
    write_states(key, m, grid)
    register(sec, layout, m)
    return 1 if bad else 0


def write_states(key, m, grid):
    """every square a puzzle state repaints: src/data/marlin_co_<unit>.h, read by src/marlin_co.c"""
    vs = getattr(m, "variants", {})
    if not vs:
        return
    out = ["// Made by dev_scripts/water_plant/w7_install.py from w7_units.py: don't edit. %s's puzzle states, each the squares it repaints" % m.name,
           "// {x, y, block | collision}: each state's squares, then the same squares as the map has them (_Undo). Heights stay the map's."]
    for v in vs.values():
        cells = [(x, y, v.blocks[y][x] | (SOLID if (x, y) in getattr(v, "solid", m.solid) else 0)) for y in range(m.h) for x in range(m.w)
                 if v.blocks[y][x] != grid[y][x] or getattr(v, "solid", m.solid) != m.solid and ((x, y) in m.solid) != ((x, y) in v.solid)]
        back = [(x, y, grid[y][x] | (SOLID if (x, y) in m.solid else 0)) for x, y, _ in cells]
        for nm, cs in ((v.name, cells), (v.name + "_Undo", back)):
            out.append("static const struct MarlinSquare s%s_%s[] = {" % (key, nm))
            out += ["    {%d, %d, 0x%03X}," % c for c in cs]
            out.append("};")
    p = kit.ROOT + "/src/data/marlin_co_%s.h" % key.lower()
    open(p, "w").write("\n".join(out) + "\n")
    print("wrote", p)


def register(sec, layout, m):
    os.chdir(kit.ROOT)
    REG.SETS.clear()
    REG.SETS[sec] = "Marlin Co.'s %s at the Industrial Park, W7 (dev_scripts/water_plant/w7_install.py)" % m.name
    REG.MAPS.clear()
    REG.MAPS["IndustrialPark"] = (m.w, m.h, {layout.split("_", 1)[1]: sec})
    REG.main()


if __name__ == "__main__":
    keys = [a for a in sys.argv[1:] if not a.startswith("--")] or list(U.UNITS)
    sys.exit(max(install(k, "--dry" in sys.argv) for k in keys))
