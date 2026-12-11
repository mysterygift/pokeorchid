"""Add ekat99's two 3-wide trees to gTileset_SeviiIslands (secondary, paired with gTileset_General).

Each tree is 3x3 metatiles, appended after the tileset's last metatile:
  row 0  canopy top (sheet 0x10-0x12 / 0x13-0x15) in the top layer over General grass (walk-behind)
  row 1  canopy     (sheet 0x18-0x1A / 0x1B-0x1D) bottom layer, gaps filled with grass
  row 2  trunk      (sheet 0x20-0x22 / 0x23-0x25) bottom layer, gaps filled with grass
Colours map onto General palette 2 (used from the secondary). New tiles go into blank, unreferenced
secondary tile slots, avoiding the Rustboro animation slots Sevii borrows (128-159, 448-451).
Writes kit_wide_trees.json with the metatile ids.

Usage: .venv/bin/python dev_scripts/ekat99_tileset/install_wide_trees.py [--dry-run]
"""
import json, os, struct, sys
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
TS = os.path.join(ROOT, "data/tilesets/secondary/sevii_islands")
GEN = os.path.join(ROOT, "data/tilesets/primary/general")
SRC = os.path.join(HERE, "src/ekat99_exterior_1x.png")
PAL, GRASS = 2, 13
ANIM = set(range(128, 160)) | set(range(448, 452))
TREES = {"wide_tree_a": (0x10, 0x11, 0x12), "wide_tree_b": (0x13, 0x14, 0x15)}
GRASS_BOTTOM = None  # General metatile 0x001's bottom layer, read below


def load_pal(path):
    v = open(path).read().split(); n = int(v[2]); v = list(map(int, v[3:3 + n * 3]))
    return [tuple(v[i * 3:i * 3 + 3]) for i in range(n)]


def main(dry):
    pal = load_pal(os.path.join(GEN, "palettes/%02d.pal" % PAL))
    src = Image.open(SRC).convert("RGBA"); sp = src.load()

    def grid(n, fill):
        ox, oy = (n % 8) * 16, (n // 8) * 16
        return [[fill if sp[ox + x, oy + y][3] == 0 else
                 min(range(1, 16), key=lambda i: sum((a - b) ** 2 for a, b in zip(pal[i], sp[ox + x, oy + y][:3])))
                 for x in range(16)] for y in range(16)]

    gm = open(os.path.join(GEN, "metatiles.bin"), "rb").read()
    grass_bottom = list(struct.unpack_from("<4H", gm, 0x001 * 16))

    img = Image.open(os.path.join(TS, "tiles.png")); assert img.mode == "P"
    tw = img.size[0] // 8
    mpath, apath = os.path.join(TS, "metatiles.bin"), os.path.join(TS, "metatile_attributes.bin")
    meta = list(struct.unpack("<%dH" % (os.path.getsize(mpath) // 2), open(mpath, "rb").read()))
    attrs = list(struct.unpack("<%dH" % (os.path.getsize(apath) // 2), open(apath, "rb").read()))
    used = {e & 0x3FF for e in meta}
    px = img.load()
    ntiles = tw * (img.size[1] // 8)
    blank = lambda t: all(px[(t % tw) * 8 + x, (t // tw) * 8 + y] & 15 == 0 for y in range(8) for x in range(8))
    free = [t for t in range(1, ntiles) if t not in ANIM and blank(t) and (512 + t) not in used]

    variants = lambda q: {
        tuple(map(tuple, q)): 0,
        tuple(tuple(r[::-1]) for r in q): 1,
        tuple(map(tuple, q[::-1])): 2,
        tuple(tuple(r[::-1]) for r in q[::-1]): 3,
    }
    slots, new_tiles = {}, []

    def entry(q):
        if not any(v for r in q for v in r):
            return 0
        for key, f in variants(q).items():
            if key in slots:
                return (512 + slots[key]) | (f & 1) << 10 | (f >> 1) << 11 | PAL << 12
        t = free[len(new_tiles)]
        slots[tuple(map(tuple, q))] = t
        new_tiles.append((t, q))
        return (512 + t) | PAL << 12

    def quads(g):
        return [[r[qx:qx + 8] for r in g[qy:qy + 8]] for qy in (0, 8) for qx in (0, 8)]

    base = len(meta) // 8
    kit = {}
    for name, cols in TREES.items():
        ids = []
        for row, fill in ((0, 0), (8, GRASS), (16, GRASS)):
            line = []
            for c in cols:
                ents = [entry(q) for q in quads(grid(c + row, fill))]
                bottom, top = (grass_bottom, ents) if row == 0 else (ents, [0, 0, 0, 0])
                meta.extend(bottom + top)
                attrs.append(0)
                line.append(512 + base)
                base += 1
            ids.append(line)
        kit[name] = ids
    assert base <= 512, base
    print("new tiles:", len(new_tiles), "slots", [t for t, _ in new_tiles][:4], "...")
    print("metatiles:", json.dumps(kit))
    if dry:
        return
    for t, q in new_tiles:
        for y in range(8):
            for x in range(8):
                px[(t % tw) * 8 + x, (t // tw) * 8 + y] = q[y][x]
    img.save(os.path.join(TS, "tiles.png"))
    open(mpath, "wb").write(struct.pack("<%dH" % len(meta), *meta))
    open(apath, "wb").write(struct.pack("<%dH" % len(attrs), *attrs))
    json.dump(kit, open(os.path.join(HERE, "kit_wide_trees.json"), "w"), indent=1)


if __name__ == "__main__":
    main("--dry-run" in sys.argv)
