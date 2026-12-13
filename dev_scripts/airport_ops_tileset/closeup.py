"""named pieces, large: closeup.py out.png set scale name,name,..."""
import sys
from PIL import Image
import sets
from preview import piece_img
p, ps = getattr(sets, sys.argv[2])()
sc, names = int(sys.argv[3]), sys.argv[4].split(";")
ims = [piece_img(p, p.pieces[n]) for n in names]
W, x, y, rh, pos = 1600, 0, 0, 0, []
for im in ims:
    if x + im.width * sc > W:
        x, y, rh = 0, y + rh + 12, 0
    pos.append((x, y)); x += im.width * sc + 12; rh = max(rh, im.height * sc)
out = Image.new("RGB", (W, y + rh), (28, 28, 38))
for im, q in zip(ims, pos):
    out.paste(im.resize((im.width * sc, im.height * sc), 0), q)
out.save(sys.argv[1])
