"""ASCII overlay of ref vs front, aligned like refmatch: '#' both, 'R' ref only, 'b' front only."""
import os
import sys
sys.path.insert(0, "/Users/arandavies/Documents/pokedev/.claude/skills/gen3-pokemon-sprites/scripts")
from PIL import Image
import refmatch

B = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ref = refmatch._load(os.path.join(B, "refs", sys.argv[1] + ".png"))
fr = refmatch._load(os.path.join(B, sys.argv[2], "front.png"))


def mask(im):
    a = im.getchannel("A")
    px = im.load()
    bg = px[0, 0]
    w, h = im.size
    return [[(px[x, y][3] > 0 and px[x, y][:3] != bg[:3]) for x in range(w)] for y in range(h)]


def bbox(m):
    ys = [y for y, r in enumerate(m) if any(r)]
    xs = [x for r in m for x, v in enumerate(r) if v]
    return min(xs), min(ys), max(xs), max(ys)


fm = mask(fr)
fx0, fy0, fx1, fy1 = bbox(fm)
rm0 = mask(ref)
rx0, ry0, rx1, ry1 = bbox(rm0)
H = fy1 - fy0 + 1
k = H / (ry1 - ry0 + 1)
rw = round((rx1 - rx0 + 1) * k)
rim = ref.crop((rx0, ry0, rx1 + 1, ry1 + 1)).resize((rw, H), Image.NEAREST)
rm = mask(rim) if False else [[rim.getpixel((x, y))[3] > 0 for x in range(rw)] for y in range(H)]
fcx = (fx0 + fx1) / 2
ox = round(fcx - rw / 2)
W0, W1 = min(fx0, ox), max(fx1, ox + rw - 1)
for y in range(H):
    row = ""
    for x in range(W0, W1 + 1):
        f = fm[fy0 + y][x]
        r = 0 <= x - ox < rw and rm[y][x - ox]
        row += "#" if f and r else ("b" if f else ("R" if r else "."))
    print(row)
