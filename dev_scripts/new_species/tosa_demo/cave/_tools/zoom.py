import sys, os
from PIL import Image, ImageDraw
d = sys.argv[1]; s = int(sys.argv[2]) if len(sys.argv) > 2 else 8
ims = [Image.open(f"{d}/{k}.png").convert("RGBA") for k in ("front", "back")]
out = Image.new("RGBA", (64*s*2+8, 64*s), (240,240,232,255))
dr = ImageDraw.Draw(out)
for i in range(2):
    for g in range(0, 64, 8):
        dr.line([(i*(64*s+8)+g*s, 0), (i*(64*s+8)+g*s, 64*s)], fill=(215,215,205,255))
        dr.line([(i*(64*s+8), g*s), (i*(64*s+8)+64*s, g*s)], fill=(215,215,205,255))
for i, im in enumerate(ims):
    im = im.resize((64*s, 64*s), Image.NEAREST)
    out.paste(im, (i*(64*s+8), 0), im)
out.save(os.path.join(os.path.dirname(os.path.abspath(__file__)), "zoom_")+os.path.basename(d.rstrip("/"))+".png")
