import sys
from PIL import Image
ref, dd, out = sys.argv[1:4]
def ld(p):
    im = Image.open(p)
    if im.mode == "P":
        t = im.copy(); im = im.convert("RGBA"); px = im.load(); ip = t.load()
        for y in range(64):
            for x in range(64):
                if ip[x, y] == 0: px[x, y] = (0, 0, 0, 0)
    return im.convert("RGBA")
a = Image.open(ref).convert("RGBA"); b = ld(dd + "/front.png"); c = ld(dd + "/back.png")
W = Image.new("RGBA", (max(64, a.width) + 136, max(64, a.height)), (240, 240, 230, 255))
W.paste(a, (0, W.height - a.height), a); x = max(64, a.width) + 4
W.paste(b, (x, W.height - 64), b); W.paste(c, (x + 68, W.height - 64), c)
W.resize((W.width * 6, W.height * 6), Image.NEAREST).save(out)
