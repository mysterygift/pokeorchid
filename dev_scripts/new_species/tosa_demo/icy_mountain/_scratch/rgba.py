"""Indexed sprite -> RGBA (transparent index 0)."""
import sys
from PIL import Image
im = Image.open(sys.argv[1]); p = im.getpalette()
o = Image.new("RGBA", im.size)
for y in range(im.height):
    for x in range(im.width):
        i = im.getpixel((x, y))
        if i:
            o.putpixel((x, y), tuple(p[i * 3:i * 3 + 3]) + (255,))
o.save(sys.argv[2])
