"""W7's new object sprites: the pallet of water drums in Unit 2 (sheet 25's V2, as approved), pushed like a Strength boulder.

usage, from the repo root: .venv/bin/python -B dev_scripts/water_plant/w7_sprites.py
Writes graphics/object_events/pics/misc/marlin_pallet.png (16 x 32, one frame) and graphics/object_events/palettes/marlin_pallet.pal."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, os.path.join(HERE, "..", "desalination_plant"), os.path.join(HERE, "..", "tile_depth")]
import falls  # noqa: E402,F401
import kit  # noqa: E402
import warehouses  # noqa: E402
from PIL import Image  # noqa: E402


def write(name, im, folder="misc"):
    """an RGBA picture -> an indexed sprite with its own 16-colour palette (index 0 clear)"""
    cols = []
    px = im.load()
    for y in range(im.height):
        for x in range(im.width):
            c = px[x, y]
            if c[3] >= 128:
                q = tuple(v >> 3 << 3 for v in c[:3])
                if q not in cols:
                    cols.append(q)
    assert len(cols) <= 15, (name, len(cols))
    pal = [(115, 197, 164)] + sorted(cols, key=lambda c: sum(c))
    out = Image.new("P", im.size, 0)
    out.putpalette([v for c in pal + [(0, 0, 0)] * (16 - len(pal)) for v in c])
    for y in range(im.height):
        for x in range(im.width):
            c = px[x, y]
            if c[3] >= 128:
                out.putpixel((x, y), pal.index(tuple(v >> 3 << 3 for v in c[:3])))
    out.save(os.path.join(kit.ROOT, "graphics/object_events/pics", folder, name + ".png"), bits=4)
    open(os.path.join(kit.ROOT, "graphics/object_events/palettes", name + ".pal"), "w", newline="").write(
        "JASC-PAL\r\n0100\r\n16\r\n" + "".join("%d %d %d\r\n" % c for c in (pal + [(0, 0, 0)] * 16)[:16]))
    print(name, len(cols), "colours")


def pallet():
    p = warehouses.pallet(True)                                 # 18 x 24: the drum on its pallet, its floor shadow to the right
    im = Image.new("RGBA", (16, 32))
    body = p.crop((0, 0, 16, 24))
    px = body.load()
    for y in range(24):                                          # the shadow is drawn by the game (none for a pallet), so keep only paint
        for x in range(16):
            if px[x, y][3] < 255:
                px[x, y] = (0, 0, 0, 0)
    im.alpha_composite(body, (0, 8))
    return im


if __name__ == "__main__":
    write("marlin_pallet", pallet())
