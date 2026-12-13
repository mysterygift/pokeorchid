"""Green Tea icon = fresh_water.png recoloured to green tea, with a leaf label instead of the mountain.
usage: make_green_tea.py REPO OUTDIR"""
import os
import sys

from PIL import Image

repo, out = sys.argv[1], sys.argv[2]
im = Image.open(os.path.join(repo, "graphics/items/icons/fresh_water.png")).copy()
pal = [tuple(int(v) for v in l.split())
       for l in open(os.path.join(repo, "graphics/items/icon_palettes/fresh_water.pal")).read().split("\n")[3:19]]
# water blues -> tea greens
pal[3] = (172, 213, 98)                                           # water, light
pal[11] = (131, 180, 65)                                          # water, shade
pal[4] = (230, 246, 197)                                          # glints
pal[7] = (82, 139, 65)                                            # cap and bottle shading
pal[8] = (41, 90, 49)
pal[12], pal[13] = (255, 246, 222), (222, 213, 172)               # label, label shade
# the old picture's remains become tea; then the label goes on (rows 12-16, cols 7-16)
px = im.load()
for y in range(11, 19):
    for x in range(7, 17):
        if px[x, y] in (3, 4, 9, 10, 11):
            px[x, y] = 11 if x in (7, 8, 15, 16) or y > 17 else 3
LABEL = ["cccccccccd",
         "cccccaa9cd",
         "cccaaa9ccd",
         "ccca99cccd",
         "cc9ccccccd"]
for j, row in enumerate(LABEL):
    for i, ch in enumerate(row):
        px[7 + i, 12 + j] = int(ch, 16)
os.makedirs(out, exist_ok=True)
im.putpalette([c for rgb in pal for c in rgb] + [0] * (768 - 48))
im.save(os.path.join(out, "green_tea.png"), transparency=0)
with open(os.path.join(out, "green_tea.pal"), "w", newline="\r\n") as f:
    f.write("JASC-PAL\n0100\n16\n" + "".join("%d %d %d\n" % c for c in pal))
