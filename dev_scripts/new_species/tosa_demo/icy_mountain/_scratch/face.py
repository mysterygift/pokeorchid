"""Crop a region of a sprite PNG and enlarge it 12x (for judging faces)."""
import sys
from PIL import Image
im = Image.open(sys.argv[1]).convert("RGBA")
x0, y0, x1, y1 = map(int, sys.argv[2].split(","))
c = im.crop((x0, y0, x1, y1))
bg = Image.new("RGBA", c.size, (245, 245, 238, 255))
bg.alpha_composite(c)
bg.resize((c.width * 12, c.height * 12), Image.NEAREST).save(sys.argv[3])
