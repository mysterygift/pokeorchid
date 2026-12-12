"""Side by side at 6x: reference (native) | front | back.  usage: sbs.py NN_slug slug"""
import os
import sys
from PIL import Image

B = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ref = Image.open(os.path.join(B, "refs", sys.argv[1] + ".png")).convert("RGBA")
fr = Image.open(os.path.join(B, sys.argv[2], "front.png")).convert("RGBA")
bk = Image.open(os.path.join(B, sys.argv[2], "back.png")).convert("RGBA")
k = 6
W = (ref.width + 64 + 64 + 4) * k
out = Image.new("RGBA", (W, 76 * k), (140, 200, 150, 255))
x = 0
for im in (ref, fr, bk):
    big = im.resize((im.width * k, im.height * k), Image.NEAREST)
    out.alpha_composite(big, (x, 0))
    x += big.width + 2 * k
out.save(os.path.join(B, "_tools", "sbs_%s.png" % sys.argv[2]))
