"""W7: the Industrial Park's raised shutter (sheet 19, look C, as the owner picked it): Unit 2's way in, and Unit 1's way out at the end.

usage, from the repo root: .venv/bin/python -B dev_scripts/water_plant/w7_park.py [--dry]

Two new blocks in gTileset_TosaPort, for an opening two squares wide and two high (the owner, 25 December 2026: "the exterior shutters
should be an extra tile taller"). The upper row: the dark doorway's own dark (0x276's upper tile, plain dark) with the shutter's lip rolled up at the top (the top row
of tiles of the shutter's rib, 0x2A1, on the layer above); it stays solid. The lower row: plain dark, the doorway's upper tile in all four
quarters, a door (0x276's behaviour), so walking into it warps. The park's scripts lay them over the shutter's last two rows when the unit is
open; the map keeps the shutter shut. No new tile: the set has none to spare.
Run again after anything repacks gTileset_TosaPort: it finds its block by its tiles and adds it only once."""
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, os.path.join(HERE, "..", "desalination_plant")]
import falls  # noqa: E402,F401
import kit  # noqa: E402
from PIL import Image  # noqa: E402

D = kit.ROOT + "/data/tilesets/secondary/tosa_port/"
DARK, RIB = 0x276, 0x2A1
UNIT2 = (8, 9), (16, 17)                       # columns and rows of the opening: Unit 2 (x 6 to 11) and Unit 1 (x 4 to 9)
UNIT1 = (6, 7), (8, 9)


def load():
    m = open(D + "metatiles.bin", "rb").read()
    a = open(D + "metatile_attributes.bin", "rb").read()
    return list(struct.unpack("<%dH" % (len(m) // 2), m)), list(struct.unpack("<%dH" % (len(a) // 2), a)), Image.open(D + "tiles.png")


def main(dry):
    meta, attr, tiles = load()
    rib = meta[(RIB - 512) * 8 + 4:(RIB - 512) * 8 + 6]          # the rib's own top tiles, upper layer: no new tile (the set has none spare)
    dark = meta[(DARK - 512) * 8:(DARK - 512) * 8 + 4]

    def find_or_add(want):
        b = next((0x200 + i for i in range(len(meta) // 8) if meta[i * 8:i * 8 + 8] == want), None)
        if b is None:
            b = next(0x200 + i for i in range(len(meta) // 8) if not any(meta[i * 8:i * 8 + 8]) and i > 0)
            meta[(b - 512) * 8:(b - 512) * 8 + 8] = want
            attr[b - 512] = attr[DARK - 512]
        return b
    block = find_or_add([dark[0]] * 4 + rib + [0, 0])
    lower = find_or_add([dark[0]] * 4 + [0] * 4)                     # the doorway's upper tile: plain dark (its lower one has a line)
    print("raised shutter: top %#x, bottom %#x, behaviour %#x" % (block, lower, attr[lower - 512]))
    if not dry:
        open(D + "metatiles.bin", "wb").write(struct.pack("<%dH" % len(meta), *meta))
        open(D + "metatile_attributes.bin", "wb").write(struct.pack("<%dH" % len(attr), *attr))
    pr = kit.tsio.Pair("primary/general", "secondary/tosa_port")
    im = Image.new("RGBA", (64, 16))
    im = Image.new("RGBA", (64, 32))
    for y, b in enumerate((block, lower)):
        pr.render_meta(im, 0x2B1, 0, y * 16)
        pr.render_meta(im, b, 16, y * 16)
        pr.render_meta(im, b, 32, y * 16)
        pr.render_meta(im, 0x2B1, 48, y * 16)
    im.resize((256, 128), Image.NEAREST).save(os.path.join(os.environ.get("TMPDIR", "/tmp"), "w7_shutter.png"))
    return block, lower


if __name__ == "__main__":
    main("--dry" in sys.argv)
