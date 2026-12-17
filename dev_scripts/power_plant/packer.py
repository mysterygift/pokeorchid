"""Packs drawn rooms (interior.Floor, two layers each) into a tileset: tiles with flips shared, palettes, animated tiles and metatiles."""
import os, random, struct
from collections import Counter
from PIL import Image
import ppkit as K

ROOT = K.ROOT; T = 16
five = lambda c: tuple(v >> 3 for v in c[:3])
lines = open(os.path.join(ROOT, "include/constants/metatile_behaviors.h")).read().split("enum")[1]
MB = [w.strip() for w in lines[lines.index("{") + 1:lines.index("}")].split("\n")]
MB = [n.split("//")[0].split("=")[0].strip().rstrip(",") for n in MB if n.startswith("MB_")]


def flips(t):
    r = [t[i:i + 8] for i in range(0, 64, 8)]; h = [q[::-1] for q in r]
    return [(sum(map(tuple, z), ()), n) for n, z in enumerate((r, h, r[::-1], h[::-1]))]


def quads(im):
    """{(x, y): [four 8x8 tiles]}, each a tuple of 64 colours (None where nothing is drawn)"""
    w, h = im.size; px = im.load(); rgba = im.mode == "RGBA"; out = {}
    for y in range(h // T):
        for x in range(w // T):
            q = []
            for k in range(4):
                x0, y0 = x * T + k % 2 * 8, y * T + k // 2 * 8
                q.append(tuple((px[x0 + i, y0 + j][:3] if not rgba or px[x0 + i, y0 + j][3] else None) for j in range(8) for i in range(8)))
            out[x, y] = q
    return out


class Packer:
    """free: tile slots to fill. palettes: the numbers to fill. fixed: {number: 16 colours} already there, used where they fit exactly"""
    def __init__(self, free, palettes, fixed):
        self.free, self.npal, self.fixed = free, palettes, fixed; self.tiles = Counter(); self.cells = {}; self.metas = {}

    def cell(self, floors, x, y, qs):
        """floors: the same room in each animation frame. qs: quads() of each one's two layers. -> a key for metatile()"""
        low = [tuple(q[0][x, y][k] for q in qs) for k in range(4)]; top = [tuple(q[1][x, y][k] for q in qs) for k in range(4)]
        f = floors[0]; entries = []
        for t in low + top:
            if all(c is None for q in t for c in q): entries.append(None); continue
            t = t[:1] if len(set(t)) == 1 else t; best = min(zip(*[flips(q) for q in t]), key=lambda z: repr([q[0] for q in z])); k = tuple(q[0] for q in best); entries.append((k, best[0][1])); self.tiles[k] += 1
        beh = f.beh.get((x, y), "MB_NORMAL"); m = tuple(entries), beh; self.metas.setdefault(m, len(self.metas)); return m

    def finish(self, seed=5, keep=(), seeds=()):
        """keep: pairs of colours (in 31sts) that mustn't become one. seeds: palettes known to work together (the game's own), to pack round"""
        need = len(self.npal); fixed = [set(map(five, p[1:])) for p in self.fixed.values()]
        sets = Counter()
        for t, n in self.tiles.items(): q = frozenset(five(c) for f in t for c in f if c); sets[q] += 0 if any(q <= p for p in fixed) else n
        sets = Counter({q: n for q, n in sets.items() if n}); fold = {}
        def to(c):
            while c in fold: c = fold[c]
            return c
        def pack(s, tries):
            best = None
            for n in range(tries):
                bins = [set(b) for b in start] if n % 2 == 0 else []
                for q in sorted(s, key=lambda q: -len(q) + random.random() * (1 + n % 7)):
                    fit = [b for b in bins if len(b | q) <= 15]
                    if fit: b = min(fit, key=lambda b: (len(b | q) - len(b) - len(b & q) * .3, random.random())); b |= q
                    else: bins.append(set(q))
                if best is None or len(bins) < len(best): best = bins
                if len(best) <= need: break
            return best
        tint = lambda a, b, i, j: (a[i] - a[j] - b[i] + b[j]) ** 2               # a change of hue shows more than one of brightness
        far = lambda a, b:  2 * (a[0] - b[0]) ** 2 + 4 * (a[1] - b[1]) ** 2 + 3 * (a[2] - b[2]) ** 2 + 6 * tint(a, b, 0, 1) + 6 * tint(a, b, 1, 2)
        start0 = []
        for p in seeds:
            b = {c for q in sets if q <= set(map(five, p)) for c in q}
            if b: start0.append(b)
        while True:
            start = []
            for b in start0:
                b = set(map(to, b))
                if not any(b <= r for r in start): start.append(b)
            now = {frozenset(map(to, q)) for q in sets}; now = [q for q in now if not any(q < r for r in now)]; random.seed(seed); best = pack(now, 200) if now else []
            if len(best) <= need and all(len(q) <= 15 for q in now): break
            count = Counter()
            for q, n in sets.items():
                for c in set(map(to, q)): count[c] += n                # rare colours give way before common ones
            a, b = min(((a, b) for a in count for b in count if a < b and (a, b) not in keep and (b, a) not in keep), key=lambda p: (1 + far(*p)) * min(count[p[0]], count[p[1]]) ** .7); a, b = sorted((a, b), key=lambda c: count[c]); fold[a] = b
        self.folded = {a: to(a) for a in fold}; exact = {}
        for t in self.tiles:
            for f in t:
                for c in f:
                    if c: exact.setdefault(five(c), c)
        self.pal = {n: [tuple(c) for c in p] for n, p in self.fixed.items()}
        for n, b in zip(self.npal, best): self.pal[n] = [(0, 0, 0)] + [exact[c] for c in sorted(b)] + [(0, 0, 0)] * (15 - len(b))
        self.used = {n: len(b) for n, b in zip(self.npal, best)}
        look = {n: {five(c): i for i, c in reversed(list(enumerate(p))) if i} for n, p in self.pal.items()}
        def paint(t):
            for g in (lambda c: c, to):
                for n, l in look.items():
                    if all(c is None or g(five(c)) in l for f in t for c in f): return n, [tuple(l[g(five(c))] if c else 0 for c in f) for f in t]
            raise SystemExit("a tile on no palette")
        moving = [t for t in self.tiles if len(t) > 1]; still = sorted((t for t in self.tiles if len(t) == 1), key=lambda t: -self.tiles[t])
        assert len(moving) + len(still) <= len(self.free), ("too many tiles", len(moving) + len(still), len(self.free))
        self.slot = dict(zip(moving + still, self.free)); self.moving = moving; self.data = {t: paint(t) for t in self.slot}
        return self

    def entries(self, m):
        return [0 if e is None else self.slot[e[0]] | e[1] << 10 | self.data[e[0]][0] << 12 for e in m[0]]

    def attr(self, m):
        return MB.index(m[1]) | (0 if any(m[0][4:]) else 1) << 12

    def write(self, path, base, ids):
        """tiles.png, palettes and metatiles for the half of the pair that starts at tile and metatile `base`. ids: {metatile key: its id}"""
        os.makedirs(path + "/palettes", exist_ok=True); im = Image.new("P", (128, 256), 0); im.putpalette([c for i in range(16) for c in self.pal[self.npal[0]][i]] + [0] * 720)
        for t, s in self.slot.items():
            if base <= s < base + 512: draw(im, self.data[t][1][0], s - base, 16)
        im.save(path + "/tiles.png", bits=4)
        for n in range(16): open(path + "/palettes/%02d.pal" % n, "w", newline="").write("JASC-PAL\r\n0100\r\n16\r\n" + "".join("%d %d %d\r\n" % tuple(c) for c in self.pal.get(n, [(0, 0, 0)] * 16)))
        by = {i: m for m, i in ids.items()}
        open(path + "/metatiles.bin", "wb").write(b"".join(struct.pack("<8H", *(self.entries(by[n]) if n in by else [0] * 8)) for n in range(base, base + 512)))
        open(path + "/metatile_attributes.bin", "wb").write(b"".join(struct.pack("<H", self.attr(by[n]) if n in by else 0) for n in range(base, base + 512)))

    def strip(self, frame):
        """the animated tiles of one frame, side by side"""
        im = Image.new("P", (8 * len(self.moving), 8), 0); im.putpalette([c for i in range(16) for c in self.pal[self.npal[0]][i]] + [0] * 720)
        for i, t in enumerate(self.moving): draw(im, self.data[t][1][frame], i, len(self.moving))
        return im


def draw(im, px, n, across):
    p = im.load()
    for j, c in enumerate(px): p[n % across * 8 + j % 8, n // across * 8 + j // 8] = c
