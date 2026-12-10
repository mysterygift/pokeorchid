#!/usr/bin/env python3
# Orchid snow: Snow drift field-effect sprite: 6 frames of 16x16, HEIGHTS px of snow over an object's legs.
# Levels 2/4/6 are where shallow/deep/very deep settle: ankles, knees, waist.
# The body takes the colour of the field it stands in (levels 2/4/6 = shallow/deep/very deep in the snow
# tileset), so only the surface line round the legs shows.
#   python3 dev_scripts/snow_tileset/snow_drift.py   (needs Pillow)
import os
from PIL import Image
ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
# palette: 0 transparent, then the snow ramp (shared with the snow tileset)
PAL = [(0, 0, 0), (248, 248, 248), (232, 240, 248), (216, 224, 240), (192, 200, 232), (160, 168, 216), (120, 128, 184)]
PAL += [(0, 0, 0)] * (16 - len(PAL))
WHITE, LIGHT, BASE, DRIFT, SHADE = 1, 2, 3, 4, 5
W, H = 16, 16
img = Image.new('P', (W, H * 6), 0)
img.putpalette([c for rgb in PAL for c in rgb])
px = img.load()
# field interiors: shallow BASE, deep LIGHT, very deep WHITE; the crust is a step lighter, the rim a step darker
BODY = {1: BASE, 2: BASE, 3: LIGHT, 4: LIGHT, 5: WHITE, 6: WHITE}
CRUST = {BASE: LIGHT, LIGHT: WHITE, WHITE: WHITE}
# surface profile: the snow heaps a little against the legs (columns 4-11) and is level further out
heap = [0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 0, 0]
HEIGHTS = [1, 2, 3, 4, 5, 7]
for f in range(6):
    level = f + 1
    depth = HEIGHTS[f]
    body = BODY[level]
    for x in range(1, W - 1):
        lift = min(heap[x], level)
        start = H - depth - lift
        for y in range(max(start, 0), H):
            r = y - start
            if r == 0:
                c = DRIFT if 3 <= x <= 12 else body
            elif r == 1 and 3 <= x <= 12:
                c = CRUST[body]
            else:
                c = body
            px[x, f * H + y] = c
img.save(ROOT + '/graphics/field_effects/pics/snow_drift.png')
with open(ROOT + '/graphics/field_effects/palettes/snow_drift.pal', 'w', newline='\r\n') as fh:
    fh.write('JASC-PAL\n0100\n16\n' + ''.join('%d %d %d\n' % c for c in PAL))
