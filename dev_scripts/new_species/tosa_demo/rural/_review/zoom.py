import sys
from PIL import Image
im = Image.open(sys.argv[1])
x0,y0,x1,y1 = [int(v) for v in sys.argv[2].split(",")]
s = float(sys.argv[3])
c = im.crop((x0,y0,x1,y1)); c = c.resize((int(c.width*s), int(c.height*s)), Image.NEAREST)
c.save(sys.argv[4])
