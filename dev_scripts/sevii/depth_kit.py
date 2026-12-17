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


def ridge(a, cells, h, top, side):
    """whole map squares as one solid, h high and kept inside their own squares (hedges, ice): the top in full, the front below it, and the
    outside corners cut so that some side shows. top(x, y, edge) with edge 'lit', 'dark' or None; side(x, z, face) with face l, f or r"""
    plan = {(c * 16 + x, r * 16 + y) for c, r in cells for x in range(16) for y in range(0 if (c, r - 1) in cells else h, 16)}; st = Stage(a, 0)
    def corner(x, y, i, j): return any((x + i * k, y) not in plan for k in (1, 2)) and any((x, y + j * k) not in plan for k in (1, 2)) and not ((x + i, y) in plan and (x, y + j) in plan)
    plan -= {p for p in plan if any(corner(*p, i, j) for i in (1, -1) for j in (1, -1))}
    for x, y in plan:
        st.dot(x, y, h, top(x, y, 'lit' if (x, y - 1) not in plan or (x - 1, y) not in plan else 'dark' if (x + 1, y) not in plan or (x, y + 1) not in plan else None))
        if (x, y + 1) not in plan:
            for z in range(h): st.dot(x, y, z, side(x, z, 'l' if (x - 1, y) not in plan else 'r' if (x + 1, y) not in plan else 'f'))


def floor_shade(a, solid, reach=2):
    """the cells of floor in shade, right of and below what stands on it. solid: the pixels that are covered"""
    out = set()
    for x, y in solid: out |= {(x + i, y + j) for i, j in ((1, 0), (2, 0), (reach + 1, 0), (1, 1), (2, 1), (0, 1), (0, 2), (1, 2), (2, 2))}
    return {(x, y) for x, y in out - solid if 0 <= x < a.w and 0 <= y < a.h}
