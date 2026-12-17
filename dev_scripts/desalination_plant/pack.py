"""Pack drawn rooms (kit.Room) into a game tileset. Every square ends up as the mockup's own pixels.

A square is tried, in this order, as: one of General's blocks as it is; one of General's blocks in another palette (the burnt trees, the crater); another
tileset's block, layer by layer; and last as plain pixels, flat or laid over the ground it stands on. Tiles General already has are found by their colours, in
any palette and either way round, so nothing is stored twice."""
import os
import struct

import kit
from PIL import Image

COVERED = 0x1000
ANIMATED = {*range(432, 462), *range(464, 474), *range(480, 490), *range(496, 502), *range(508, 512)}        # General's: only whole blocks may use these
c5 = lambda c: (c[0] >> 3, c[1] >> 3, c[2] >> 3)

_block = kit.Room.block


def block(self, x, y, n, solid=None, sec=None):
    _block(self, x, y, n, solid, sec)
    if 0 <= x < self.w and 0 <= y < self.h:
        self.__dict__.setdefault("base", {})[x, y] = sec or self.sec, n


kit.Room.block = block                                              # rooms remember which block was laid last on each square


def flip(t, h, v):
    t = t[::-1] if v else t
    return tuple(r[::-1] for r in t) if h else tuple(t)


class Pack:
    def __init__(self, pals, primary="primary/general"):
        """pals: {slot: 16 colours}, slots 6 to 12"""
        self.pri = kit.tsio.Tileset(primary)
        self.pals = {i: [tuple(c) for c in self.pri.pals[i]] for i in range(6)}
        self.pals.update({i: ([tuple(c) for c in p] + [(0, 0, 0)] * 16)[:16] for i, p in pals.items()})
        self.tiles, self.look, self.meta, self.attr, self.ids = [None] * 512, {}, {}, {}, {}
        self.tiles[0] = tuple([(0,) * 8] * 8)
        self.index = {i: {} for i in self.pals}
        for i, p in self.pals.items():
            for k, c in enumerate(p[1:], 1):
                self.index[i].setdefault(c5(c), k)
        for n, t in enumerate(self.pri.tiles):
            if n < 512 and n not in ANIMATED:
                self.learn(n, t)
        self.why, self.held, self.limit = [], set(), 496               # held: block numbers and tile slots kept for a town next door

    def learn(self, n, t, pals=None):
        for i in pals or self.pals:
            p = [None] + [c5(c) for c in self.pals[i][1:]] + [None] * 16
            for h in (0, 1):
                for v in (0, 1):
                    self.look.setdefault(tuple(p[k] for r in flip(t, h, v) for k in r), n | h << 10 | v << 11 | i << 12)

    def keep(self, pair, ids):
        """blocks of a town next door, at their own ids and in their own tile slots"""
        for m in ids:
            self.meta[m], self.attr[m] = tuple(pair.meta(m)), pair.attr(m)
            for e in self.meta[m]:
                if e & 1023 >= 512:
                    assert [c5(c) for c in pair.pal(e >> 12)[1:]] == [c5(c) for c in self.pals[e >> 12][1:]], ("palette", hex(m), e >> 12)
                    t = tuple(map(tuple, pair.tile(e & 1023)))
                    self.tiles[(e & 1023) - 512] = t
                    self.learn(e & 1023, t)

    def quad(self, q, dry=False):
        """64 colours (None: see-through) -> (entry, tiles it costs), or None if no palette holds it"""
        if not any(q):
            return 0, 0
        if q in self.look:
            return self.look[q], 0
        cs = {c for c in q if c}
        for i in sorted(self.pals, reverse=True):
            if cs <= self.index[i].keys():
                if dry:
                    return -1, 1
                t = tuple(tuple(self.index[i][c] if c else 0 for c in q[j:j + 8]) for j in range(0, 64, 8))
                n = next(k for k in range(1, self.limit) if self.tiles[k] is None and 512 + k not in self.held)            # 496 on: opening doors are drawn there
                self.tiles[n] = t
                self.learn(512 + n, t)
                return self.look[q], 1
        return None

    def solve(self, layers):
        """eight quads -> entries, if every one can be had"""
        if any(self.quad(q, True) is None for q in layers):
            return None
        return tuple(self.quad(q)[0] for q in layers)

    def price(self, layers):
        got = [self.quad(q, True) for q in layers]
        return None if None in got else sum(g[1] for g in got)

    def add(self, entries, attr):
        k = entries, attr
        if k not in self.ids:
            n = next(i for i in range(513, 1024) if i not in self.meta and (i, 'block') not in self.held)
            self.meta[n], self.attr[n], self.ids[k] = entries, attr, n
        return self.ids[k]


quads = lambda im: [tuple(c5(c) if c[3] else None for c in im.crop((i % 2 * 8, i // 2 * 8, i % 2 * 8 + 8, i // 2 * 8 + 8)).get_flattened_data()) for i in range(4)]


def layers(sec, n):
    return quads(kit.meta(sec, n, False)) + quads(kit.meta(sec, n, True))


def repalette(pk, sec, n, want):
    """the same eight tiles in other palettes"""
    pr, out = kit.pair(sec), [0] * 8
    ents = pr.meta(n)
    if any(e & 1023 >= 512 for e in ents):
        return None
    for i in range(4):
        a, b = ents[i], ents[i + 4]
        ta, tb = [flip(tuple(map(tuple, pr.tile(e & 1023))), e >> 10 & 1, e >> 11 & 1) for e in (a, b)]
        hit = None
        for pa in pk.pals:
            for pb in pk.pals if any(map(any, tb)) else (0,):
                ca, cb = pk.pals[pa], pk.pals[pb]
                if all((c5(cb[tb[j][k]]) if tb[j][k] else c5(ca[ta[j][k]]) if ta[j][k] else None) == want[i][j * 8 + k] for j in range(8) for k in range(8)):
                    hit = pa, pb
                    break
            if hit:
                break
        if not hit:
            return None
        out[i], out[i + 4] = a & 0xFFF | hit[0] << 12, b & 0xFFF | hit[1] << 12 if any(map(any, tb)) else 0
    return tuple(out)


def pack(pk, m, name="", special={}):
    """a room -> its block numbers. special: {(x, y): behaviour}"""
    grid, count = [], {}
    cache = pk.__dict__.setdefault("cache", {})
    im = m.im.convert("RGBA")
    if getattr(m, "two", None):
        im.alpha_composite(m.two, (15 * 16, 0))
    for y in range(m.h):
        row = []
        for x in range(m.w):
            c = im.crop((x * 16, y * 16, x * 16 + 16, y * 16 + 16))
            sec, n = m.base[x, y]
            beh = special.get((x, y))
            key = c.tobytes(), sec, n, beh
            if key not in cache:
                cache[key] = square(pk, c, sec, n, beh)
            k, how = cache[key]
            if k is None:
                pk.why.append((name, x, y, sec, hex(n), how))
            count[how if k is not None else "FAILED"] = count.get(how if k is not None else "FAILED", 0) + 1
            row.append(k or 1)
        grid.append(row)
    print("%-28s" % name, dict(sorted(count.items())))
    return grid


def afloat(pk, want):
    """a square with water in it: General's own moving tiles underneath, and whatever isn't water on top. pk.waters: [(tile entry, its 64 colours)]"""
    out, wet = [0] * 8, False
    for i in range(4):
        best = None
        for e, t, where in pk.waters:
            if where != i:
                continue
            hit = sum(a == b for a, b in zip(want[i], t))
            if hit < 6 or not sum(a == b and b in pk.ripple for a, b in zip(want[i], t)):
                continue
            top = tuple(None if a == b else a for a, b in zip(want[i], t))
            q = pk.quad(top, True)
            if q and (best is None or (q[1], -hit) < best[0]):
                best = (q[1], -hit), e, top
        if best:
            out[i], out[i + 4], wet = best[1], pk.quad(best[2])[0], True
            continue
        q = pk.quad(want[i], True)
        if q:
            out[i] = pk.quad(want[i])[0]
            continue
        for p in pk.index.values():
            a = tuple(k if k in p else next(iter(p)) for k in want[i])
            b = tuple(None if k in p else k for k in want[i])
            if pk.quad(a, True) and pk.quad(b, True):
                out[i], out[i + 4] = pk.quad(a)[0], pk.quad(b)[0]
                break
        else:
            return None
    return tuple(out) if wet else None


def square(pk, c, sec, n, beh=None):
    want, same = quads(c), c.tobytes() == kit.meta(sec, n).tobytes()
    if getattr(pk, "waters", None) and n not in (0x14F,):
        got = afloat(pk, want)
        if got:
            return pk.add(got, COVERED | (beh or 0)), "on water"
    attr = kit.pair(sec).attr(n)
    if beh is not None:
        attr = attr & ~0xFF | beh
    if same and n < 512 and beh is None:
        return n, "General"
    if same and n in getattr(pk, "kept", ()) and beh is None:
        return n, "next door's"
    got = repalette(pk, sec, n, want)
    if got:
        return pk.add(got, attr), "General, other palette"
    if same:
        got = pk.solve(layers(sec, n))
        if got:
            return pk.add(got, attr), "another set's"
    none, best = tuple([None] * 64), None
    ground = layers(sec, n) if n < 512 or getattr(pk, "waters", None) else None
    ways = [[], [], [], []]
    for i in range(4):
        ways[i].append((want[i], none))
        g = ground and [a or b for a, b in zip(ground[i + 4], ground[i])]
        if g:
            ways[i].append((tuple(g), tuple(None if a == b else a for a, b in zip(want[i], g))))
        for p in pk.index.values():                                  # what one palette holds below, the rest on top
            ways[i].append((want[i] if set(want[i]) <= p.keys() else tuple(a if a in p else next(iter(p)) for a in want[i]), tuple(None if a in p else a for a in want[i])))
    out = [0] * 8
    wet = n < 512 and any(e & 1023 in ANIMATED for e in kit.pair(sec).meta(n))
    for i in range(4):
        if wet and ground:                                            # over moving water: the water goes on moving underneath
            top = ways[i][1][1]
            e = pk.quad(top)
            if e is None:
                return None, "palette"
            out[i], out[i + 4] = kit.pair(sec).meta(n)[i], e[0]
            if not any(top) and kit.pair(sec).meta(n)[i + 4] & 1023:
                out[i + 4] = kit.pair(sec).meta(n)[i + 4]
            continue
        costs = [(pk.price(w), k) for k, w in enumerate(ways[i])]
        costs = [q for q in costs if q[0] is not None]
        if not costs:
            return None, "palette %d: %s" % (i, sorted({q for q in want[i]}))
        w = ways[i][min(costs)[1]]
        out[i], out[i + 4] = pk.quad(w[0])[0], pk.quad(w[1])[0]
    return pk.add(tuple(out), COVERED | (beh or 0)), "drawn"


# ------------------------------------------------------------------ files
def write(pk, d):
    os.makedirs(d + "/palettes", exist_ok=True)
    im = Image.new("P", (128, 256), 0)
    im.putpalette([v for i in range(16) for v in (i * 17,) * 3])
    px = im.load()
    for n, t in enumerate(pk.tiles):
        for j in range(8):
            for i in range(8):
                px[n % 16 * 8 + i, n // 16 * 8 + j] = t[j][i] if t else 0
    im.save(d + "/tiles.png", bits=4)
    open(d + "/metatiles.bin", "wb").write(struct.pack("<4096H", *(e for i in range(512, 1024) for e in pk.meta.get(i, (0,) * 8))))
    open(d + "/metatile_attributes.bin", "wb").write(struct.pack("<512H", *(pk.attr.get(i, 0) for i in range(512, 1024))))
    for n in range(16):
        p = pk.pals.get(n, [(0, 0, 0)] * 16)
        open(d + "/palettes/%02d.pal" % n, "w", newline="").write("JASC-PAL\r\n0100\r\n16\r\n" + "".join("%d %d %d\r\n" % tuple(c) for c in (list(p) + [(0, 0, 0)] * 16)[:16]))


def same(m, grid, sec):
    """render the installed set's blocks and compare with the drawing, as the GBA shows colours"""
    pr = kit.tsio.Pair("primary/general", "secondary/" + sec)
    im = Image.new("RGBA", (m.w * 16, m.h * 16), (255, 0, 255, 255))
    for y, r in enumerate(grid):
        for x, n in enumerate(r):
            pr.render_meta(im, n, x * 16, y * 16)
    want = m.im.convert("RGBA")
    if getattr(m, "two", None):
        want.alpha_composite(m.two, (15 * 16, 0))
    a, b = im.convert("RGB").load(), want.convert("RGB").load()
    return im, sorted({(x // 16, y // 16) for y in range(im.height) for x in range(im.width) if c5(a[x, y]) != c5(b[x, y])})
