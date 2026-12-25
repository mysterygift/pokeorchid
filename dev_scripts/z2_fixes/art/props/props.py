"""Z2 props: the shared bits of the three depth-pass mockups (crates, lockers, shelves). A prop is drawn as one RGB picture over
its cells, split into what goes on the floor (`under`, the bottom layer) and the prop itself (`over`, the top layer), then packed
into 8x8 tiles exactly as an install would, and rendered back from those tiles for the sheets.

    pk = Packer(pair, tiles_png, redrawn_ids, prefer=[7, 5])
    pk.add(metatile, under_img_16x16_or_None, over_img_16x16, keep_bottom=None)
    pk.report()                      # new tiles, palettes, clashes, room left
"""
import os, sys
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import ts  # noqa: E402
sys.path.insert(0, os.path.join(ts.ROOT, "dev_scripts", "tile_depth"))
import depth  # noqa: E402,F401


class Art:
    """px[y][x] = (r, g, b) or None; what depth.py draws on"""

    def __init__(self, w, h):
        self.w, self.h = w, h
        self.px = [[None] * w for _ in range(h)]

    def put(self, x, y, c):
        if 0 <= x < self.w and 0 <= y < self.h and c is not None:
            self.px[y][x] = c

    def get(self, x, y):
        return self.px[y][x] if 0 <= x < self.w and 0 <= y < self.h else None

    def rect(self, x0, y0, x1, y1, c):
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                self.put(x, y, c)

    def hline(self, x0, x1, y, c):
        self.rect(x0, y, x1, y, c)

    def vline(self, x, y0, y1, c):
        self.rect(x, y0, x, y1, c)

    def cell(self, cx, cy):
        a = Art(16, 16)
        for y in range(16):
            for x in range(16):
                a.px[y][x] = self.get(cx * 16 + x, cy * 16 + y)
        return a

    def image(self, bg=None):
        im = Image.new("RGBA", (self.w, self.h), (0, 0, 0, 0))
        for y in range(self.h):
            for x in range(self.w):
                if self.px[y][x] is not None:
                    im.putpixel((x, y), self.px[y][x] + (255,))
        return im

    def recolour(self, m):
        for row in self.px:
            for x, c in enumerate(row):
                if c in m:
                    row[x] = m[c]
        return self


def flips(g):
    return [(tuple(map(tuple, g)), 0, 0), (tuple(tuple(r[::-1]) for r in g), 1, 0),
            (tuple(map(tuple, g[::-1])), 0, 1), (tuple(tuple(r[::-1]) for r in g[::-1]), 1, 1)]


class Packer:
    def __init__(self, pair, redrawn, prefer=()):
        self.pair, self.redrawn, self.prefer = pair, set(redrawn), list(prefer)
        self.out, self.new, self.clashes, self.pals = {}, {}, [], set()
        self.existing = {}
        for slot, t in enumerate(pair.s.tiles):
            for key, hf, vf in flips(t):
                self.existing.setdefault(key, (slot, hf, vf))

    def _pal_for(self, cols):
        order = self.prefer + [p for p in range(13) if p not in self.prefer]
        for p in order:
            pal = self.pair.pal(p)
            if all(c in pal[1:] for c in cols):
                return p, 0
        best = max(order, key=lambda p: sum(c in self.pair.pal(p)[1:] for c in cols))
        return best, len([c for c in cols if c not in self.pair.pal(best)[1:]])

    def _tile(self, q, where):
        cols = {c for r in q for c in r if c is not None}
        p, miss = self._pal_for(cols)
        pal = self.pair.pal(p)
        if miss:
            self.clashes.append((where, miss))

        def idx(c):
            if c is None:
                return 0
            if c in pal[1:]:
                return pal.index(c, 1)
            return min(range(1, 16), key=lambda i: sum((a - b) ** 2 for a, b in zip(pal[i], c)))
        g = [[idx(c) for c in r] for r in q]
        self.pals.add(p)
        return g, p

    def _entry(self, g, p):
        """(grid, hf, vf, pal, slot-or-None); new tiles are counted once with flips merged"""
        if all(v == 0 for r in g for v in r):
            return (g, 0, 0, 0, "blank")
        for key, hf, vf in flips(g):
            if key in self.existing:
                return (g, 0, 0, p, "old")
        key = min(k for k, _, _ in flips(g))
        self.new.setdefault(key, g)
        return (g, 0, 0, p, "new")

    def add(self, m, under, over, bottom=None, key=None):
        """under: Art 16x16 of the floor as it should look (None = keep the bottom layer); over: Art 16x16 of the prop;
        bottom: 4 entries to put in the bottom layer instead of the metatile's own (an existing floor metatile's)"""
        old = list(bottom or self.pair.meta(m)[:4]) + list(self.pair.meta(m)[4:])
        ents = []
        for i in range(4):
            qx, qy = (i % 2) * 8, (i // 2) * 8
            if under is None:
                ents.append(("raw", old[i]))
                continue
            q = [[under.px[qy + y][qx + x] for x in range(8)] for y in range(8)]
            cur = self._render_raw(old[i])
            if q == cur:
                ents.append(("raw", old[i]))
            else:
                g, p = self._tile(q, (m, "bottom", i))
                ents.append(self._entry(g, p))
        for i in range(4):
            qx, qy = (i % 2) * 8, (i // 2) * 8
            q = [[over.px[qy + y][qx + x] for x in range(8)] for y in range(8)]
            g, p = self._tile(q, (m, "top", i))
            ents.append(self._entry(g, p))
        self.out[m if key is None else key] = ents

    def _render_raw(self, e):
        t, hf, vf, cols = self.pair.tile(e & 0x3FF), e >> 10 & 1, e >> 11 & 1, self.pair.pal(e >> 12)
        return [[cols[t[7 - y if vf else y][7 - x if hf else x]] for x in range(8)] for y in range(8)]

    def draw(self, img, m, ox, oy):
        px = img.load()
        for li, e in enumerate(self.out[m]):
            i = li % 4
            x0, y0 = ox + (i % 2) * 8, oy + (i // 2) * 8
            if e[0] == "raw":
                t, hf, vf, cols = self.pair.tile(e[1] & 0x3FF), e[1] >> 10 & 1, e[1] >> 11 & 1, self.pair.pal(e[1] >> 12)
                g = [[t[7 - y if vf else y][7 - x if hf else x] for x in range(8)] for y in range(8)]
            else:
                g, cols = e[0], self.pair.pal(e[3])
            for y in range(8):
                for x in range(8):
                    if li >= 4 and g[y][x] == 0:
                        continue
                    if 0 <= x0 + x < img.width and 0 <= y0 + y < img.height:
                        px[x0 + x, y0 + y] = cols[g[y][x]]

    def room(self, tiles_path):
        """free slots once the redrawn metatiles stop pointing at their old tiles, then minus the new tiles"""
        used = set()
        for n in ts.sharers(tiles_path):
            r = ts.REG[n]
            t = ts.TS(n)
            for i, mt in enumerate(t.meta):
                if n == self.pair.s.name and i + 512 in self.redrawn:
                    continue
                for e in mt:
                    if e & 0x3FF >= 512:
                        used.add((e & 0x3FF) - 512)
        # the bottom layers kept as they are still count
        for m, ents in self.out.items():
            for e in ents:
                if e[0] == "raw" and e[1] & 0x3FF >= 512:
                    used.add((e[1] & 0x3FF) - 512)
                if e[0] != "raw" and e[4] == "old":
                    for key, hf, vf in flips(e[0]):
                        if key in self.existing:
                            used.add(self.existing[key][0])
                            break
        _, lim, _ = ts.free_slots(tiles_path)
        free = [i for i in range(1, lim) if i not in used and not 496 <= i <= 511]
        return len(free), len(free) - len(self.new)

    def report(self, tiles_path, label):
        free, left = self.room(tiles_path)
        s = "%s: %d new tiles, palettes %s, %d clashes; %d slots free after freeing the old art, %d left" % (
            label, len(self.new), sorted(self.pals), len(self.clashes), free, left)
        return s


def render_map(lay, x0, y0, w, h, packer=None, pair=None, swap=None):
    """swap: {(x, y): packer key} to draw another packed version of the cell (a twin on other ground)"""
    pair = pair or (packer.pair if packer else ts.Pair(lay["primary_tileset"], lay["secondary_tileset"]))
    c, W = ts.cells(lay), lay["width"]
    img = Image.new("RGB", (w * 16, h * 16), (0, 0, 0))
    for y in range(h):
        for x in range(w):
            X, Y = x0 + x, y0 + y
            if 0 <= X < W and 0 <= Y < lay["height"]:
                m = c[Y * W + X] & 0x3FF
                k = (swap or {}).get((X, Y), m) if packer else m
                if packer and k in packer.out:
                    packer.draw(img, k, x * 16, y * 16)
                else:
                    pair.draw_meta(img, m, x * 16, y * 16)
    return img


def label(im, text, scale=1):
    from PIL import ImageDraw, ImageFont
    out = Image.new("RGB", (im.width, im.height + 14), (32, 32, 44))
    out.paste(im, (0, 14))
    ImageDraw.Draw(out).text((2, 1), text, fill=(232, 232, 232), font=ImageFont.load_default(size=11))
    return out


def shade_map(pal, step=0.82):
    """each colour of a palette -> the palette colour nearest to it one step darker (for floor shadows)"""
    cols = [c for c in pal[1:] if c != (0, 0, 0)]
    lum = lambda c: .3 * c[0] + .59 * c[1] + .11 * c[2]
    out = {}
    for c in cols:
        want = tuple(v * step for v in c)
        cand = [d for d in cols if lum(d) < lum(c) - 4]
        if cand:
            out[c] = min(cand, key=lambda d: sum((a - b) ** 2 for a, b in zip(d, want)))
    return out


def floor_art(pair, metas, bottoms_only=True):
    """an Art of the given metatile rows, bottom layers only (what a prop stands on)"""
    rows, cols = len(metas), len(metas[0])
    a = Art(cols * 16, rows * 16)
    for j, r in enumerate(metas):
        for i, m in enumerate(r):
            im = Image.new("RGB", (16, 16))
            pair.draw_meta(im, m, 0, 0, entries=list(pair.meta(m)[:4]) + [0] * 4)
            for y in range(16):
                for x in range(16):
                    a.px[j * 16 + y][i * 16 + x] = im.getpixel((x, y))
    return a
