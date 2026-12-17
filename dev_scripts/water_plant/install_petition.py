"""Writes the petition's table and board (look C) as sprites, from the same drawing as the mockups, in the people's own first palette (npc_1).

usage, from the repo root: .venv/bin/python -B dev_scripts/water_plant/install_petition.py"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(1, os.path.join(HERE, "..", "desalination_plant"))
from PIL import Image  # noqa: E402
import kit  # noqa: E402
import petition_art as A  # noqa: E402

COLS = [tuple(c) for c in kit.tsio.load_pal("graphics/object_events/palettes/npc_1.pal")]

for name, im in (("petition_table", A.table()), ("petition_board", A.board())):
    out = Image.new("P", im.size, 0)
    out.putpalette([v for c in COLS for v in c])
    for y in range(im.height):
        for x in range(im.width):
            r, g, b, a = im.getpixel((x, y))
            if a:
                out.putpixel((x, y), COLS.index((r, g, b), 1))          # a colour that isn't in the palette stops it here
    out.save("graphics/object_events/pics/misc/%s.png" % name, bits=4)
    print(name, im.size, "colours", len(out.getcolors()) - 1)
