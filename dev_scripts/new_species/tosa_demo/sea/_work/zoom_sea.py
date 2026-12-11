import sys
from PIL import Image
d=sys.argv[1]; out=sys.argv[2]; s=int(sys.argv[3]) if len(sys.argv)>3 else 7
canvas=Image.new("RGBA",(64*s*2+8,64*s),(240,240,232,255))
for i,k in enumerate(("front","back")):
    src=Image.open(f"{d}/{k}.png"); rgba=src.convert("RGBA"); px=rgba.load()
    for y in range(64):
        for x in range(64):
            if src.getpixel((x,y))==0: px[x,y]=(0,0,0,0)
    big=rgba.resize((64*s,64*s),Image.NEAREST)
    canvas.paste(big,(i*(64*s+8),0),big)
canvas.save(out)
