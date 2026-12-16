"""Puts the three Grand Table men into graphics/: battle sprite, overworld sheet and its palette. Run tycoon.py first.
The owner wants all three in the game (16 December 2026): the hotelier is Tycoon Lee, the others are for subplots about who works with Team Torrent."""
import os

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
G = os.path.join(HERE, "..", "..", "graphics")
for letter, n in (("a", "hotelier"), ("b", "banker"), ("c", "big_boss")):
    src = os.path.join(HERE, "mockups", "tycoon_" + letter)
    ow = Image.open(src + "_ow.png")
    Image.open(src + "_front.png").save(os.path.join(G, "trainers/front_pics", n + ".png"), bits=4)
    ow.save(os.path.join(G, "object_events/pics/people", n + ".png"), bits=4)
    p = (ow.getpalette() + [0] * 48)[:48]
    with open(os.path.join(G, "object_events/palettes", n + ".pal"), "w", newline="") as f:
        f.write("JASC-PAL\r\n0100\r\n16\r\n" + "".join("%d %d %d\r\n" % tuple(p[i:i + 3]) for i in range(0, 48, 3)))
