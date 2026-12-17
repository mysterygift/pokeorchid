"""What Sevii's second passes share: a canvas for tile_depth's solids, and the way back to a picture. New tiles get a first pass, then a
perspective, shading and colour pass made of solids (the gen3-building-tiles skill, "Depth pass")."""
import os, sys
from PIL import Image
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'tile_depth'))
import depth                                                          # noqa: E402,F401
from depth import Stage, chamfer, oval, slab, extrude, ground_shadow, ramp, turned, tube        # noqa: E402,F401


class Art:
    def __init__(self, w=16, h=16): self.w, self.h = w, h; self.px = [[None] * w for _ in range(h)]

    def put(self, x, y, c):
        if 0 <= x < self.w and 0 <= y < self.h: self.px[y][x] = c

    def rect(self, x0, y0, x1, y1, c):
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1): self.put(x, y, c)

    def under(self, x, y, c):
        if 0 <= x < self.w and 0 <= y < self.h and self.px[y][x] is None: self.px[y][x] = c

    def shade(self, x0, y0, x1, y1, c, reach=2):
        """the floor's shade, right of and below a base"""
        for x, y in ground_shadow(x0, y0, x1, y1, reach): self.under(x, y, c)

    def img(self):
        im = Image.new('RGBA', (self.w, self.h)); im.putdata([(*c, 255) if c else (0, 0, 0, 0) for r in self.px for c in r]); return im
