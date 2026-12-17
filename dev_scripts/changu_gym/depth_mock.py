"""The Changu Gym's six floors now and with the control tower's second look (airport_ops_tileset/tower_depth.py), drawn by the code
that built the Gym, walls in its cream. Reads only. usage: .venv/bin/python -B dev_scripts/changu_gym/depth_mock.py OUT_DIR ATLAS.png
ATLAS comes from airport_ops_tileset/tower_depth_mock.py: one row of 16 x 16 pictures, metatile 512 first, magenta where unchanged."""
import os
import sys

from PIL import Image

import install
import kit

atlas = Image.open(sys.argv[2]).convert("RGB")
now = {f: kit.render(fl) for f, fl in install.building().items()}
draw = kit.TOWER.render_meta


def new_meta(im, m, x, y, *a, **k):
    i = (m & 1023) - 512
    if 0 <= i < atlas.width // 16:
        t = atlas.crop((i * 16, 0, i * 16 + 16, 16))
        if t.getpixel((0, 0)) != (255, 0, 255):
            return im.paste(t, (x, y))
    return draw(im, m, x, y, *a, **k)


def rim(im, left, right):
    """the end of a wall beside a way through: its outline runs up the open side to the top"""
    im = im.copy()
    for x, go in ((0, left), (15, right)):
        for y in range(32 if go else 0):
            im.putpixel((x, y), (64, 72, 104, 255))
    for y in range(1, 32 if left else 0):                                        # with its lit edge just inside
        im.putpixel((1, y), (160, 168, 192, 255))
    return im


kit.TOWER.render_meta = new_meta
kit.PLAIN_WALL = kit._plain_wall()
for f, fl in install.building().items():
    now[f].save(os.path.join(sys.argv[1], "gym%d_now.png" % f))
    ends = {(x * 16, y * 16): ((x - 1, y) in fl.cells, (x + 1, y) in fl.cells) for x, y in fl.ends}
    fl.over = [(rim(a, *ends[px, py]) if (px, py) in ends and a.size == (16, 32) else a, px, py, front) for a, px, py, front in fl.over]
    kit.render(fl).save(os.path.join(sys.argv[1], "gym%d_new.png" % f))
