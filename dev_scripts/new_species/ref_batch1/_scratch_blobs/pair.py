import sys
from PIL import Image
ref, front, out, h = sys.argv[1], sys.argv[2], sys.argv[3], int(sys.argv[4])
a = Image.open(ref).convert("RGBA"); a = a.resize((round(a.width * h / a.height), h), Image.NEAREST)
b = Image.open(front)
t = b.copy(); b = b.convert("RGBA"); px = b.load(); ip = t.load()
for y in range(64):
    for x in range(64):
        if ip[x, y] == 0: px[x, y] = (0, 0, 0, 0)
b = b.crop(b.getbbox())
W = Image.new("RGBA", (a.width + b.width + 6, max(a.height, b.height) + 2), (240, 240, 230, 255))
W.paste(a, (1, W.height - 1 - a.height), a); W.paste(b, (a.width + 5, W.height - 1 - b.height), b)
W.resize((W.width * 10, W.height * 10), Image.NEAREST).save(out)
