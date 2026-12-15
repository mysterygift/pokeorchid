"""Puts look A (Scuba) into graphics/: battle sprite, overworld sheet and its palette. Run marina.py first."""
import os

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
G = os.path.join(HERE, "..", "..", "graphics")
OW = os.path.join(HERE, "marina", "A_ow.png")
for src, dst in ((os.path.join(HERE, "marina", "A_front.png"), "trainers/front_pics/marina.png"), (OW, "object_events/pics/people/marina.png")):
    Image.open(src).save(os.path.join(G, dst), bits=4)
p = Image.open(OW).getpalette()
with open(os.path.join(G, "object_events/palettes/marina.pal"), "w", newline="") as f:
    f.write("JASC-PAL\r\n0100\r\n16\r\n" + "".join("%d %d %d\r\n" % tuple((p + [0] * 48)[i * 3:i * 3 + 3]) for i in range(16)))
