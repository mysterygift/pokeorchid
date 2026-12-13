"""Render the installed furniture back out of the tileset files -> mockups/installed.png."""

import json
import os

from PIL import Image

import art
from tsio import Pair

K = {n: int(v, 16) for n, v in json.load(open(os.path.join(art.HERE, "kit.json")))["metatiles"].items()}


def show(name, height):
    pair = Pair("primary/building", "secondary/" + name)
    im = Image.new("RGB", (18 * 16, height * 16))
    for y in range(height):
        for x in range(18):
            pair.render_meta(im, art.PAVING["AB"[y % 2]], x * 16, y * 16)

    def put(x, y, n):
        pair.render_meta(im, K[n], x * 16, y * 16)
    for y, x0 in ((2, 1), (3, 10)):                     # an even-row set and an odd-row set
        v = "AB"[y % 2]
        put(x0, y - 1, "VendingMachine_Top_" + v)
        put(x0, y, "VendingMachine_Base_" + v)
        put(x0 + 1, y, "Bin_" + v)
        for i, k in enumerate("LMR"):
            put(x0 + 2 + i, y, "MetalBench_%s_%s" % (k, v))
        put(x0 + 5, y, "MetalSeat_FaceLeft_" + v)
        put(x0 + 6, y, "MetalSeat_FaceRight_" + v)
    return im


ims = [show(n, 5) for n in ("urban_interior", "urban_platform")]
out = Image.new("RGB", (ims[0].width, ims[0].height * 2 + 4))
out.paste(ims[0], (0, 0))
out.paste(ims[1], (0, ims[0].height + 4))
out.resize((out.width * 4, out.height * 4), 0).save(os.path.join(art.HERE, "mockups", "installed.png"))
