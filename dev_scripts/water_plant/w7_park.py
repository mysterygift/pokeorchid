"""W7: the Industrial Park's shutters: Unit 2's way in, and Unit 1's way out at the end.

usage, from the repo root: .venv/bin/python -B dev_scripts/water_plant/w7_park.py [--dry]      the door block (below)
                           .venv/bin/python -B dev_scripts/water_plant/w7_park.py --c2 [--dry] the shutters, look C2 (sheet 33)

Look C2, as the owner picked it (25 December 2026, "actually C2 is better than C3"): the new water plant's shutter, already in
gTileset_TosaPort (0x3AB, 0x3AC over 0x3AD, 0x3AE), two squares wide and two high in each opening, shut on the map. Raised by one
square, its bottom row with the yellow and black stripe stays in the opening's upper row (solid), and the dark doorway, 0x2DB, is
the lower row, a door. The park's script raises them; the code below is sheet 33's own, which drew it. Look A's rib row above the
opening (0x2A1) stays as it is, as on the sheet.

The door block, from the first install (look A):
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


# ------------------------------------------------------------------ look C2 (sheet 33): the code that drew it
SHUT = ((0x3AB, 0x3AC), (0x3AD, 0x3AE))         # the plant shutter, shut: its upper row, then its striped lower row
RAISED = ((0x3AD, 0x3AE), (0x2DB, 0x2DB))       # raised one square: its striped row in the opening's top, the dark door below
OPENINGS = {"Unit2": ((8, 9), 16), "Unit1": ((6, 7), 8)}       # columns, and the opening's upper row


def shut(w, v, y, xs):
    for i, x in enumerate(xs):
        v[y * w + x] = v[y * w + x] & ~0x3FF | SHUT[0][i]
        v[(y + 1) * w + x] = v[(y + 1) * w + x] & ~0x3FF | SHUT[1][i]


def c2(w, v, y, xs):
    for i, x in enumerate(xs):
        v[y * w + x] = v[y * w + x] & ~0x3FF | RAISED[0][i]
        v[(y + 1) * w + x] = v[(y + 1) * w + x] & ~0x3FF | RAISED[1][i]


def park_cells():
    import json
    layouts = {l["id"]: l for l in json.load(open(kit.ROOT + "/data/layouts/layouts.json"))["layouts"] if "id" in l}
    l = layouts[json.load(open(kit.ROOT + "/data/maps/IndustrialPark/map.json"))["layout"]]
    path = kit.ROOT + "/" + l["blockdata_filepath"]
    d = open(path, "rb").read()
    return path, l["width"], list(struct.unpack("<%dH" % (len(d) // 2), d))


def draw(w, v):
    """sheet 33's picture: the park from (2, 4) to (18, 20), the player below Unit 2"""
    pr = kit.tsio.Pair("primary/general", "secondary/tosa_port")
    im = Image.new("RGBA", (16 * 16, 16 * 16))
    for y in range(4, 20):
        for x in range(2, 18):
            pr.render_meta(im, v[y * w + x] & 1023, (x - 2) * 16, (y - 4) * 16)
    p = kit.person("brendan/walking", "up")
    im.alpha_composite(p, ((8 - 2) * 16, (18 - 4) * 16 - (p.height - 16)))
    return im


def install_c2(dry):
    path, w, v = park_cells()
    for xs, y in OPENINGS.values():
        shut(w, v, y, xs)                                            # the map keeps both shut; the script raises them
    if not dry:
        open(path, "wb").write(struct.pack("<%dH" % len(v), *v))
    # checked against the sheet: the installed map with Unit 2 raised, drawn as sheet 33 drew its C2 panel
    path, w, v = park_cells() if not dry else (path, w, v)
    xs, y = OPENINGS["Unit2"]
    c2(w, v, y, xs)
    mine = draw(w, v)
    sheet = Image.open(os.path.join(HERE, "mockups", "sheet33_plant_shutter.png")).convert("RGBA")
    panel = sheet.crop((0, 36, 512, 548)).resize((256, 256), Image.NEAREST)
    a, b = mine.convert("RGB").load(), panel.convert("RGB").load()
    diff = [(x, y) for y in range(256) for x in range(256) if a[x, y] != b[x, y]]
    print("C2: %d pixels differ from sheet 33's C2 panel" % len(diff))
    mine.resize((512, 512), Image.NEAREST).save(os.path.join(os.environ.get("TMPDIR", "/tmp"), "w7_c2.png"))
    return diff


if __name__ == "__main__":
    if "--c2" in sys.argv:
        install_c2("--dry" in sys.argv)
    else:
        main("--dry" in sys.argv)
