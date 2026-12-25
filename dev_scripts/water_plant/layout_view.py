"""Render any layout from its own tilesets, for mockups that borrow rooms from other parts of the game.

    import layout_view; im = layout_view.render("LAYOUT_DESALINATION_PLANT_VALVE_HALL")
"""
import json
import os
import re
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, os.path.join(HERE, "..", "desalination_plant")]
import kit  # noqa: E402
from PIL import Image  # noqa: E402

_H = open(os.path.join(kit.ROOT, "src/data/tilesets/headers.h")).read()
_G = open(os.path.join(kit.ROOT, "src/data/tilesets/graphics.h")).read()
LAYOUTS = {l["id"]: l for l in json.load(open(os.path.join(kit.ROOT, "data/layouts/layouts.json")))["layouts"] if "id" in l}


def folder(ts):
    tiles = re.search(r"const struct Tileset %s =.*?\.tiles = (\w+)" % ts, _H, re.S).group(1)
    return re.search(r"%s\[\] = INCGFX_U32\(\"data/tilesets/([\w/]+)/tiles" % tiles, _G).group(1)


def cells(lid):
    l = LAYOUTS[lid]
    d = open(os.path.join(kit.ROOT, l["blockdata_filepath"]), "rb").read()
    return l["width"], l["height"], [v & 1023 for v in struct.unpack("<%dH" % (len(d) // 2), d)]


def pair(lid):
    l = LAYOUTS[lid]
    return kit.tsio.Pair(folder(l["primary_tileset"]), folder(l["secondary_tileset"]))


def render(lid, x0=0, y0=0, w=None, h=None, edit=None):
    """edit(grid) may change the cells (a list of rows of metatile ids) before drawing"""
    W, H, v = cells(lid)
    w, h = w or W - x0, h or H - y0
    g = [[v[(y0 + y) * W + x0 + x] for x in range(w)] for y in range(h)]
    if edit:
        edit(g)
    pr = pair(lid)
    im = Image.new("RGBA", (w * 16, h * 16), (0, 0, 0, 255))
    for y in range(h):
        for x in range(w):
            pr.render_meta(im, g[y][x], x * 16, y * 16)
    return im


if __name__ == "__main__":
    out = sys.argv[2] if len(sys.argv) > 2 else "/tmp/layout.png"
    render(sys.argv[1]).save(out)
    print(out)


class FrlgPair(kit.tsio.Pair):
    """FireRed's split: primary tiles and metatiles 0-639, secondary from 640; palettes 0-6 primary, 7-12 secondary"""

    def tile(self, n):
        if n < 640:
            return self.p.tiles[n] if n < len(self.p.tiles) else [[0] * 8] * 8
        n -= 640
        return self.s.tiles[n] if n < len(self.s.tiles) else [[0] * 8] * 8

    def pal(self, n):
        return self.p.pals[n] if n < 7 else self.s.pals[n]

    def meta(self, n):
        return self.p.metatiles[n] if n < 640 else self.s.metatiles[n - 640]

    def attr(self, n):
        return self.p.attrs[n] if n < 640 else self.s.attrs[n - 640]


def frlg_sheet(sec, path, cols=16):
    """every block of a FireRed secondary set, numbered, for picking pieces"""
    from PIL import ImageDraw
    pr = FrlgPair("primary/general_frlg", "secondary/" + sec)
    n = len(pr.s.metatiles)
    rows = (n + cols - 1) // cols
    im = Image.new("RGB", (cols * 17, rows * 17), (40, 40, 50))
    for i in range(n):
        pr.render_meta(im, 640 + i, (i % cols) * 17, (i // cols) * 17)
    im = im.resize((im.width * 2, im.height * 2), Image.NEAREST)
    d = ImageDraw.Draw(im)
    for i in range(0, n, cols):
        d.text((0, (i // cols) * 34), "%x" % (640 + i), fill=(255, 255, 0))
    im.save(path)
    return n
