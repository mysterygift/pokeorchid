"""G17: the meteorite in the crater off Ruin Valley, V1 and V2. Read only; install.py packs the picked one into gTileset_SeviiIslands.

Drawn in palette indices of General's palette 5, the palette of the crater's sand (0x124): its blue-greys are an iron meteorite's, and
its sand ramp gives the ground shadow and the scorch, so every 8 x 8 tile needs that one palette and no clash is possible.
The canvas is 4 x 4 metatiles (64 x 64 px) round the meteorite's 2 x 2 squares; V1 changes only those four, V2 scorches the ring.

  V1  a flat boulder: one shaded oval top with three pits, ink only right and below, a 2 px shadow on the sand.
  V2  the depth pass (SKILL.md): the oval top extruded 7 px, lit top-left and dark right, pits you look down into, sand pushed up
      round its foot, and the sand round it scorched in the sand's own darker steps with a few grey flecks of ash (flat, no dither).
"""
import os, struct, sys
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, os.path.join(ROOT, 'dev_scripts', 'tile_depth'))
import depth                                                     # noqa: E402

PAL = 5
# palette 5's indices by use
WHITE, GLINT, LIT, LIT2, MAIN, SHADE, DARK, INK = 1, 2, 3, 4, 5, 6, 7, 8
SAND, SAND2, SAND3, SAND4 = 11, 12, 13, 14          # light to dark
DARKER = {SAND: SAND2, SAND2: SAND3, SAND3: SAND4, SAND4: SAND4}


def general_tiles():
    im = Image.open(os.path.join(ROOT, 'data/tilesets/primary/general/tiles.png'))
    w = im.width // 8
    px = im.load()
    return lambda t: [[px[(t % w) * 8 + x, (t // w) * 8 + y] & 15 for x in range(8)] for y in range(8)]


def metatile_px(mid):
    """the bottom layer of a General metatile, as 16 x 16 palette indices"""
    tile = general_tiles()
    e = struct.unpack_from('<8H', open(os.path.join(ROOT, 'data/tilesets/primary/general/metatiles.bin'), 'rb').read(), mid * 16)
    out = [[0] * 16 for _ in range(16)]
    for q in range(4):
        v = e[q]
        t, hf, vf = v & 0x3FF, (v >> 10) & 1, (v >> 11) & 1
        p = tile(t)
        for y in range(8):
            for x in range(8):
                out[(q // 2) * 8 + y][(q % 2) * 8 + x] = p[7 - y if vf else y][7 - x if hf else x]
    return out


class Art:
    def __init__(self, w, h, fill):
        self.w, self.h = w, h
        self.px = [[fill(x, y) for x in range(w)] for y in range(h)]

    def put(self, x, y, c):
        if 0 <= x < self.w and 0 <= y < self.h:
            self.px[y][x] = c


def sand_canvas():
    s = metatile_px(0x124)
    return Art(64, 64, lambda x, y: s[y % 16][x % 16])


def pit(a, cx, cy, w, h):
    """a pit seen from above: dark far (upper) inside, lit near lip, so you look down into it"""
    for x, y in depth.oval(w, h):
        c = DARK if y < h / 2 else SHADE
        a.put(cx + x, cy + y, c)
    for x, y in depth.ring(depth.oval(w, h)):
        if y >= h - 1:
            a.put(cx + x, cy + y, LIT)


def v1():
    a = sand_canvas()
    top = depth.oval(26, 22)
    ox, oy = 19, 20
    depth.darken(a, ox, oy, {(x + 2, y + 2) for x, y in top} - top, DARKER)
    for x, y in top:
        v = 0.5 * x / 26 + 0.5 * y / 22
        c = LIT if v < .3 else MAIN if v < .62 else SHADE
        a.put(ox + x, oy + y, c)
    for x, y in depth.ring(top):
        if (x + 1, y) not in top or (x, y + 1) not in top:
            a.put(ox + x, oy + y, DARK)
    pit(a, ox + 6, oy + 5, 5, 4)
    pit(a, ox + 15, oy + 8, 6, 5)
    pit(a, ox + 9, oy + 13, 4, 3)
    a.put(ox + 6, oy + 3, GLINT)
    return a


def boulder(a, cx, cy, prof, squash=.6):
    """a rounded rock in 3/4 view: depth.turned() slices (one per pixel of height, radius prof[k]), so its shoulders and top are
    seen from above and it is lit from the top-left. Then knocked out of round: a bite off the right shoulder and a flat facet
    on the left, so it reads as rock and not a pot. Returns the pixels drawn."""
    class Grab:
        def __init__(s): s.px = {}
        def put(s, x, y, c): s.px[x, y] = c
    g = Grab()
    st = depth.Stage(g, cy)
    depth.turned(st, cx, 0, prof, 0, [LIT2, MAIN, MAIN, SHADE, DARK], squash=squash)
    out = dict(g.px)
    top = min(y for _, y in out)
    for (x, y) in list(out):
        if x > cx + 6 and y < top + 6 and (x - cx - 6) + (top + 6 - y) > 6:   # the bite
            del out[x, y]
    for (x, y), c in list(out.items()):                                      # a flat facet: one tone, lit
        if cx - 11 < x < cx - 5 and top + 5 < y < top + 11 and c != INK:
            out[x, y] = LIT
    for (x, y) in list(out):
        if (x, y + 1) not in out:
            out[x, y] = INK
        elif (x + 1, y) not in out:
            out[x, y] = DARK
    for (x, y), c in out.items():
        a.put(x, y, c)
    return out


def v2():
    a = sand_canvas()
    # scorch: sand two steps darker right round the rock, one step further out; kept to the four squares and a little past
    cx, cy = 32, 37
    burn1, burn2 = set(), set()
    for y in range(64):
        for x in range(64):
            r = ((x - cx) / 21) ** 2 + ((y - cy) / 17) ** 2
            jag = ((x * 7 + y * 13) % 11) / 50
            if r < .62 + jag:
                burn2.add((x, y))
            elif r < 1.0 + jag:
                burn1.add((x, y))
    depth.darken(a, 0, 0, burn1 | burn2, DARKER)
    depth.darken(a, 0, 0, burn2, DARKER)
    for x, y in ((14, 30), (49, 26), (47, 50), (19, 47), (30, 54), (40, 20), (24, 22)):
        a.put(x, y, MAIN)
        a.put(x + 1, y, SHADE)
    bx, by = 32, 44                   # the middle of its foot
    # its shadow on the sand, right and below
    sh = {(bx - 12 + x + 3, by - 4 + y + 1) for x, y in depth.oval(26, 10)}
    depth.darken(a, 0, 0, sh, DARKER)
    drawn = boulder(a, bx, by, [13, 13.5, 13.5, 13.2, 12.8, 12.2, 11.5, 10.6, 9.5, 8, 6, 3.5])
    top = min(y for _, y in drawn)
    # pits you look down into, on the lit top
    pit(a, bx - 6, top + 3, 5, 3)
    pit(a, bx + 2, top + 7, 6, 3)
    pit(a, bx - 2, top + 13, 4, 2)
    a.put(bx - 5, top + 1, GLINT)
    # sand pushed up along its foot, in front
    for x in range(bx - 11, bx + 12):
        ys = [y for (xx, y) in drawn if xx == x]
        if ys:
            y = max(ys) + 1
            a.put(x, y, SAND)
            if x % 4: a.put(x, y + 1, SAND3)
    return a


def rgb(a, pal=None):
    pal = pal or palette()
    im = Image.new('RGB', (a.w, a.h))
    im.putdata([pal[a.px[y][x]] for y in range(a.h) for x in range(a.w)])
    return im


def palette():
    v = list(map(int, open(os.path.join(ROOT, 'data/tilesets/primary/general/palettes/05.pal')).read().split()[3:]))
    return [tuple(v[i * 3:i * 3 + 3]) for i in range(16)]


def tiles(a, cells):
    """unique 8 x 8 tiles (flips merged) in the given metatile cells of the canvas (cx, cy in 0..3)"""
    seen = {}
    for cx, cy in cells:
        for q in range(4):
            x0, y0 = cx * 16 + (q % 2) * 8, cy * 16 + (q // 2) * 8
            t = tuple(tuple(a.px[y0 + y][x0 + x] for x in range(8)) for y in range(8))
            forms = [t, tuple(r[::-1] for r in t), t[::-1], tuple(r[::-1] for r in t[::-1])]
            key = min(forms)
            seen.setdefault(key, (x0, y0))
    return seen


CENTRE = [(1, 1), (2, 1), (1, 2), (2, 2)]
RING = [(x, y) for y in range(4) for x in range(4)]

if __name__ == '__main__':
    for n, f in (('v1', v1), ('v2', v2)):
        a = f()
        print(n, 'tiles', len(tiles(a, CENTRE if n == 'v1' else RING)))
