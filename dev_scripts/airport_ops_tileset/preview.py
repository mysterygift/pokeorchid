"""contact sheet of every piece, from packed tiles: preview.py out.png cargo|tower"""
import sys
from PIL import Image, ImageDraw, ImageFont
import sets


def piece_img(p, x):
    im = Image.new("RGB", (x.w * 16, x.h * 16))
    for j, r in enumerate(x.ids):
        for i, m in enumerate(r):
            p.draw(im, m, i * 16, j * 16)
    return im


if __name__ == "__main__":
    p, ps = getattr(sets, sys.argv[2])()
    ps = [x for x in ps if x.group != 'carried over' and ' | wall' not in x.name]
    sc = 3
    f = ImageFont.load_default(size=11)
    W, x, y, rowh, put = 1000, 8, 8, 0, []
    for k in ps:
        im = piece_img(p, k)
        w = max(im.width * sc, 72)
        if x + w > W:
            x, y, rowh = 8, y + rowh + 22, 0
        put.append((x, y, im, k.name)); x += w + 8; rowh = max(rowh, im.height * sc)
    sh = Image.new("RGB", (W, y + rowh + 24), (28, 28, 38)); d = ImageDraw.Draw(sh)
    for x, y, im, n in put:
        sh.paste(im.resize((im.width * sc, im.height * sc), 0), (x, y)); d.text((x, y + im.height * sc + 2), n, fill=(220, 220, 220), font=f)
    sh.save(sys.argv[1])
    print(sys.argv[2], "tiles", len(p.tiles), "metatiles", len(p.metas))
    for c in p.clash:
        print("CLASH", c)
