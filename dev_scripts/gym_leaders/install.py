"""Puts the six Leaders into graphics/: battle sprite, overworld sheet and its palette. Run leaders.py first."""
import os

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
G = os.path.join(HERE, "..", "..", "graphics")
for n in ("hana", "meru", "tork", "mo", "larry", "frea"):
    ow = Image.open(os.path.join(HERE, "out", n + "_ow.png"))
    Image.open(os.path.join(HERE, "out", n + "_front.png")).save(os.path.join(G, "trainers/front_pics", n + ".png"), bits=4)
    ow.save(os.path.join(G, "object_events/pics/people", n + ".png"), bits=4)
    p = (ow.getpalette() + [0] * 48)[:48]
    with open(os.path.join(G, "object_events/palettes", n + ".pal"), "w", newline="") as f:
        f.write("JASC-PAL\r\n0100\r\n16\r\n" + "".join("%d %d %d\r\n" % tuple(p[i:i + 3]) for i in range(0, 48, 3)))
