"""G18 mockups: the one new piece for the Faraway Forest, in V1 (first pass) and V2 (perspective, colour and shading pass),
and a packer that adds them to a copy of gTileset_Holon the way an install would, so the sheets count real tiles.

Read only: nothing here writes a tileset. Colours are only those already in gTileset_Holon's palettes 06 and 07.

  slab   flat rock breaking through the grass, three sizes (1 metatile each, walkable): "ground studded with rock" (the cards)
  (A tree fern was drawn too, and dropped on the owner's word, 26 Dec: "don't use the ferns use the normal holon trees instead".)
"""
import copy, math, os, sys
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..', '..', '..'))
sys.path.insert(0, os.path.join(ROOT, 'dev_scripts', 'g15_holon', 'mockups'))
sys.path.insert(0, os.path.join(ROOT, 'dev_scripts', 'tile_depth'))
import hr                                                                       # noqa: E402
import depth                                                                    # noqa: E402

H = hr.holon_pair()
P6 = [tuple(c[:3]) for c in H.s.pals[6]]          # Holon 06: rock blue-greys + the grass greens

# Holon 06, by role
R_HI, R_1, R_2, R_3, R_4, R_5, R_INK = P6[9], P6[10], P6[11], P6[12], P6[13], P6[14], P6[8]
R_EDGE = P6[2]                                     # a pale neutral grey for the lit lip
G_LT, G_MID, G_DK = P6[7], P6[15], P6[6]           # the grass's own three greens (the same as General_Holon's palette 2)

class Art:
    def __init__(self, w, h):
        self.w, self.h = w, h; self.px = [[None] * w for _ in range(h)]

    def put(self, x, y, c):
        if c is not None and 0 <= x < self.w and 0 <= y < self.h: self.px[y][x] = tuple(c)

    def get(self, x, y):
        return self.px[y][x] if 0 <= x < self.w and 0 <= y < self.h else None

    def rgba(self):
        im = Image.new('RGBA', (self.w, self.h), (0, 0, 0, 0)); p = im.load()
        for y in range(self.h):
            for x in range(self.w):
                if self.px[y][x] is not None: p[x, y] = self.px[y][x] + (255,)
        return im


def grass_under(w, h):
    """the grass (metatile 0x001's bottom layer) as rows of colours, tiled to w x h"""
    g = H.metatile_img(0x001).convert('RGB'); out = [[None] * w for _ in range(h)]
    for y in range(h):
        for x in range(w): out[y][x] = g.getpixel((x % 16, y % 16))
    return out


DARKER_GRASS = {G_LT: G_MID, G_MID: G_DK, G_DK: G_DK}


def shade_grass(a, cells, darker=DARKER_GRASS):
    """a ground shadow drawn into the top layer: the grass under it, one step darker (empty pixels only)"""
    g = grass_under(a.w, a.h)
    for x, y in cells:
        if 0 <= x < a.w and 0 <= y < a.h and a.px[y][x] is None: a.px[y][x] = darker.get(g[y][x], G_DK)


# ---------------------------------------------------------------- the rock slabs
SLABS = {  # footprint as seen from above (x0, y0, w, h, corner cut), then a few loose stones
    1: dict(plan=[(2, 4, 11, 7, 2)], stones=[(13, 12, 2)]),
    2: dict(plan=[(1, 2, 7, 5, 1), (8, 8, 7, 5, 1)], stones=[(3, 11, 2)]),
    3: dict(plan=[(3, 3, 9, 4, 1), (1, 8, 12, 6, 2)], stones=[(13, 4, 2), (12, 2, 1)]),
}


def _plan(x0, y0, w, h, cut):
    return {(x0 + x, y0 + y) for x, y in depth.slab(w, h, cut)}


def slab(v, k):
    """one 16 x 16 piece of rocky ground, in the top layer over the grass"""
    a = Art(16, 16); s = SLABS[k]
    if v == 1:                                      # first pass: a flat grey shape, one outline colour all round
        for x0, y0, w, h, c in s['plan']:
            m = _plan(x0, y0, w, h, c)
            for x, y in m: a.put(x, y, R_2)
            for x, y in depth.ring(m): a.put(x, y, R_4)
        for x, y, r in s['stones']:
            for i in range(r):
                for j in range(r): a.put(x + i, y + j, R_3)
        return a
    # V2: each slab's whole top face, lifted 2 px, lit top-left; its side below; coloured outline; a shadow on the grass right and down
    sh = set()
    for x0, y0, w, h, c in s['plan']:
        sh |= {(x + 1, y + 2) for x, y in _plan(x0, y0, w, h, c)} | {(x + 2, y + 3) for x, y in _plan(x0, y0, w, h, c)}
    for x, y, r in s['stones']: sh |= {(x + i + 1, y + j + 1) for i in range(r) for j in range(r)}
    for x0, y0, w, h, c in sorted(s['plan'], key=lambda p: p[1]):
        m = {(x, y) for x, y in depth.slab(w, h - 2, c)}
        depth.extrude(a, x0, y0, m, 2, [R_HI, R_1, R_2], [R_3, R_4], R_1, R_5, lip=R_EDGE)
        cx = x0 + w // 2 + (1 if k == 1 else 0)             # one crack across the bigger tops
        if w >= 9:
            for i, (dx, dy) in enumerate(((0, 1), (1, 1), (1, 2), (2, 2))): a.put(cx + dx - 2, y0 + dy, R_3)
    for x, y, r in s['stones']:
        if r == 1: a.put(x, y, R_3); continue
        a.put(x, y, R_1); a.put(x + 1, y, R_2); a.put(x, y + 1, R_3); a.put(x + 1, y + 1, R_5)
    shade_grass(a, sh)
    return a


# ---------------------------------------------------------------- packing into a copy of gTileset_Holon
def _flips(t):
    out = []
    for f in range(4):
        rows = t[::-1] if f & 2 else t
        out.append(tuple(tuple(r[::-1]) if f & 1 else tuple(r) for r in rows))
    return out


class Pack:
    """gTileset_Holon (as installed) with pieces added. Tiles go into blank slots below 496 that nothing points at; every new 8x8
    tile is merged with any equal one already there (flips included). Metatiles go after the last one."""
    GRASS = 0x001

    def __init__(self):
        b = hr.holon_pair()
        self.s = copy.copy(b.s); self.s.tiles = list(b.s.tiles); self.s.meta = [list(m) for m in b.s.meta]; self.s.attr = list(b.s.attr)
        self.pair = hr.Pair(b.p, self.s)
        used = {e & 1023 for m in b.s.meta for e in m if e & 1023 >= 512}
        self.free = [i for i in range(1, 496) if not any(any(r) for r in b.s.tiles[i]) and 512 + i not in used]
        self.free0 = len(self.free); self.meta0 = len(self.s.meta)
        self.known = {}
        for i, t in enumerate(b.s.tiles):
            if any(any(r) for r in t):
                for f, k in enumerate(_flips(t)): self.known.setdefault((k), (i, f))
        self.new = {}; self.pieces = {}; self.off_palette = 0; self.groups = {}; self.reuse = []; self.reused = 0; self.released = 0

    def release(self, metas):
        """metatiles a new piece replaces (ids 0x2xx): their ids are reused first, and the tiles only they use go back to the free list"""
        ids = [m - 512 for m in metas]; use = {}
        for i, m in enumerate(self.s.meta):
            for e in m:
                if e & 1023 >= 512: use.setdefault((e & 1023) - 512, set()).add(i)
        only = sorted(t for t, ms in use.items() if ms <= set(ids) and 0 < t < 496)
        for t in only: self.s.tiles[t] = ((0,) * 8,) * 8
        self.free = only + self.free; self.free0 += len(only); self.released = len(only)
        self.known = {}
        for i, t in enumerate(self.s.tiles):
            if any(any(r) for r in t):
                for f, k in enumerate(_flips(t)): self.known.setdefault(k, (i, f))
        self.reuse = sorted(ids); self.metas_released = len(ids)
        return only

    def _tile(self, t, group):
        if not any(any(r) for r in t): return 0
        if t in self.known:
            i, f = self.known[t]
            return (512 + i) | (f & 1) << 10 | (f >> 1) << 11
        i = self.free.pop(0); self.s.tiles[i] = t
        for f, k in enumerate(_flips(t)): self.known.setdefault(k, (i, f))
        self.groups.setdefault(group, [0, 0])[0] += 1
        return 512 + i

    def add(self, name, img, pal, covered, behaviour=0, group=None, under=GRASS):
        """img: RGBA, a multiple of 16 each way -> rows of metatile ids"""
        group = group or name; colours = [tuple(c[:3]) for c in self.pair.pal(pal)]     # 0-5 are General_Holon's
        rows = []
        for my in range(img.height // 16):
            row = []
            for mx in range(img.width // 16):
                top = []
                for q in range(4):
                    t = []
                    for y in range(8):
                        r = []
                        for x in range(8):
                            p = img.getpixel((mx * 16 + (q & 1) * 8 + x, my * 16 + (q >> 1) * 8 + y))
                            if p[3] == 0: r.append(0); continue
                            if tuple(p[:3]) in colours[1:]: r.append(colours.index(tuple(p[:3]), 1))
                            else: self.off_palette += 1; r.append(min(range(1, 16), key=lambda k: sum((a - b) ** 2 for a, b in zip(colours[k], p[:3]))))
                        t.append(tuple(r))
                    t = tuple(t); n = self._tile(t, group)
                    top.append(n | pal << 12 if n else 0)
                cov = covered[my][mx] if isinstance(covered, list) else covered
                m = list(self.pair.meta(under)[:4]) + top; at = behaviour | (1 if cov else 0) << 12
                if self.reuse:                                              # an id the old piece gave back
                    i = self.reuse.pop(0); self.s.meta[i] = m; self.s.attr[i] = at; self.reused += 1
                else:
                    self.s.meta.append(m); self.s.attr.append(at); i = len(self.s.meta) - 1
                    self.groups.setdefault(group, [0, 0])[1] += 1
                row.append(512 + i)
            rows.append(row)
        self.pieces[name] = rows
        return rows

    def report(self):
        return dict(tiles_new=self.free0 - len(self.free), tiles_free_before=self.free0, tiles_free_after=len(self.free),
                    metas_new=len(self.s.meta) - self.meta0, metas_free_before=512 - self.meta0, metas_free_after=512 - len(self.s.meta),
                    off_palette=self.off_palette, groups=self.groups)


def build(v=2):
    """the Faraway Forest's pieces in version v -> Pack"""
    pk = Pack()
    for k in (1, 2, 3): pk.add('slab%d' % k, slab(v, k).rgba(), 6, covered=True, group='rock slabs')
    return pk


if __name__ == '__main__':
    for v in (1, 2): print('V%d' % v, build(v).report())
