"""Turns a drawn map (ground blocks plus pieces laid on them) into a secondary tileset and a map.bin. Used by install_resort.py.

Ground is General's or Tosa Port's own blocks, at their own numbers, so moving water keeps moving and maps that touch agree. A piece is a picture with
the palette it belongs in. Each 8 x 8 corner of a square has two layers in the game: the ground goes in one and the pieces in the other, and where three
things meet, two that share a palette are painted together."""
import os
import struct
from collections import Counter

import mockups as m
from PIL import Image

GRASS = {(115, 197, 164): (65, 180, 131), (164, 213, 197): (115, 197, 164), (65, 180, 131): (24, 164, 106)}     # and its shade
PAVE = {(230, 230, 238): (205, 205, 222), (205, 205, 222): (156, 164, 189), (255, 255, 255): (205, 205, 222)}
SAND = {(238, 230, 164): (222, 205, 131), (222, 205, 131): (213, 180, 106), (213, 180, 106): (205, 156, 82)}
SHADE = {**GRASS, **PAVE, **SAND}
ANIMATED = {*range(432, 462), *range(464, 474), *range(480, 490), *range(496, 502), *range(508, 512), 167, 168}
TOSA = m.pair("gTileset_TosaPort")
BLANK = ((0,) * 8,) * 8
COVERED, DOOR = 0x1000, 0x60


def flips(t):
    h = tuple(r[::-1] for r in t)
    return (t, 0), (h, 0x400), (t[::-1], 0x800), (h[::-1], 0xC00)


def full(p):
    return all(map(all, p))


def some(p):
    return any(map(any, p))


def merge(ps):
    out = [[0] * 8 for _ in range(8)]
    for p in ps:
        for j in range(8):
            for i in range(8):
                out[j][i] = p[j][i] or out[j][i]
    return out


def near(c, cols):
    return min(cols, key=lambda k: 3 * (c[0] - k[0]) ** 2 + 6 * (c[1] - k[1]) ** 2 + (c[2] - k[2]) ** 2)


def usual():
    """how each of General's blocks is nearly always laid: its collision and height"""
    n = {}
    for l in m.LAY.values():
        if l["primary_tileset"] == "gTileset_General" and os.path.exists(l["blockdata_filepath"]):
            b = open(l["blockdata_filepath"], "rb").read()
            for v in struct.unpack("<%dH" % (len(b) // 2), b):
                if v & 1023 < 512:
                    n.setdefault(v & 1023, Counter())[v >> 10] += 1
    return {k: c.most_common(1)[0][0] << 10 for k, c in n.items()}


USUAL = usual()


class Piece:
    """cells: what each square of it does: '#' solid, '^' drawn over people, who can stand there, '.' flat on the ground, 'D' a door, ' ' nothing"""

    def __init__(self, name, im, cells, pals, shade=()):
        self.name, self.im, self.cells, self.pals, self.shade = name, im.convert("RGBA"), cells, pals, shade
        self.px = self.im.load()


class Pack:
    def __init__(self, pals, keep=()):
        """pals: {slot: 15 colours}. keep: Tosa Port's blocks to carry over at their own numbers"""
        self.pals = [list(map(tuple, TOSA.pal(n))) for n in range(16)]
        for n, (zero, cols) in pals.items():
            self.pals[n] = [zero] + [tuple(c) for c in cols] + [(0, 0, 0)] * (15 - len(cols))
        self.tiles, self.meta, self.attr, self.index, self.ids = {512: BLANK}, {}, {}, {}, {}
        for i in range(1, 512):
            t = tuple(map(tuple, TOSA.tile(i)))
            if i not in ANIMATED and some(t):
                self.index.setdefault(t, i)
        for i in sorted(keep):
            self.meta[i], self.attr[i] = tuple(TOSA.meta(i)), TOSA.attr(i) | COVERED          # under people's feet, not over their heads
            for e in self.meta[i]:
                if e & 1023 >= 512:
                    assert e >> 12 < 6, i
                    self.tiles[e & 1023] = t = tuple(map(tuple, TOSA.tile(e & 1023)))
                    self.index.setdefault(t, e & 1023)
        self.by, self.bent, self.log, self.where = Counter(), Counter(), [], None

    def colours(self, e):
        t, p = self.tiles.get(e & 1023) or TOSA.tile(e & 1023), self.pals[e >> 12]
        return [[p[c] if (c := t[7 - j if e & 0x800 else j][7 - i if e & 0x400 else i]) else 0 for i in range(8)] for j in range(8)]

    def entry(self, px, pals, who, bend=False):
        cols = {c for r in px for c in r if c}
        fit = [n for n in pals if cols <= set(self.pals[n][1:])]
        if not fit:
            if not bend:
                return None
            n = min(pals, key=lambda n: sum(sum(abs(a - b) for a, b in zip(c, near(c, self.pals[n][1:]))) for c in cols))
            px, fit = [[c and near(c, self.pals[n][1:]) for c in r] for r in px], [n]
            self.bent[who, self.where] += 1
        p = self.pals[fit[0]]
        t = tuple(tuple(p.index(c, 1) if c else 0 for c in r) for r in px)
        for v, f in flips(t):
            if v in self.index:
                return self.index[v] | f | fit[0] << 12
        i = next((i for i in range(513, 1008) if i not in self.tiles), None)
        if i is None:
            self.by["NO ROOM"] += 1
            return fit[0] << 12
        self.tiles[i], self.index[t] = t, i
        self.by[who] += 1
        self.log.append((who, self.where))
        return i | fit[0] << 12

    def block(self, es, attr):
        k = tuple(es), attr
        if k not in self.ids:
            i = next(i for i in range(513, 1024) if i not in self.meta)
            self.ids[k], self.meta[i], self.attr[i] = i, k[0], attr
        return self.ids[k]

    def corner(self, stack, over):
        """stack: (pixels, entry or None, palettes, who, over), lowest first -> the two layers' entries"""
        for i in range(len(stack) - 1, 0, -1):                    # nothing shows under a solid one
            if full(stack[i][0]) and not (over and stack[i][4]):
                stack = stack[i:]
                break
        stack = [s for i, s in enumerate(stack) if i == 0 or some(s[0])]
        if len(stack) == 1:
            p, e, pals, who, _ = stack[0]
            return (e if e is not None else self.entry(p, pals, who, True)), 0

        def lay(ss, bend=False):
            if len(ss) == 1 and ss[0][1] is not None:
                return ss[0][1]
            pals = [n for n in ss[0][2] if all(n in s[2] for s in ss)] or sorted({n for s in ss for n in s[2]})
            return self.entry(merge([s[0] for s in ss]), pals, ss[-1][3], bend)
        low = next((i for i, s in enumerate(stack) if s[4]), len(stack)) if over else len(stack)
        for bend in (False, True):
            for k in range(1, len(stack)):
                if k > low:
                    continue
                a = lay(stack[:k], bend)
                b = lay(stack[k:], bend) if a is not None else None
                if b is not None:
                    return a, b
        raise AssertionError(stack)

    def compile(self, g, pieces):
        """g: rows of ground block numbers, or (number, collision and height). pieces: (Piece, x, y) in 8 px steps, lowest first -> map.bin's rows"""
        h, w = len(g), len(g[0])
        shade = {}
        for p, x, y in pieces:
            for i, j in p.shade:
                shade.setdefault(((x + i) // 8, (y + j) // 8), set()).add(((x + i) % 8, (y + j) % 8))
        on = {}
        for p, x, y in pieces:
            for cy in range(y // 16, -(-(y + p.im.height) // 16)):
                for cx in range(x // 16, -(-(x + p.im.width) // 16)):
                    on.setdefault((cx, cy), []).append((p, x, y))
        out = [[0] * w for _ in range(h)]
        for y in range(h):
            for x in range(w):
                v, self.where = g[y][x], (x, y)
                v, how = v if isinstance(v, tuple) else (v, USUAL.get(v, 3 << 12))
                here = [q for q in on.get((x, y), ())]
                cells = [p.cells[y - py // 16][x - px // 16] if py % 16 == 0 and px % 16 == 0 else p.cells[min(len(p.cells) - 1, (y * 16 + 8 - py) // 16)][min(len(p.cells[0]) - 1, max(0, (x * 16 + 8 - px) // 16))] for p, px, py in here]
                over = "^" in cells
                base = self.meta.get(v) or TOSA.meta(v)
                ba = self.attr.get(v, TOSA.attr(v) if v < 512 else 0)
                es, hit = [], False
                for q in range(4):
                    X, Y = x * 16 + q % 2 * 8, y * 16 + q // 2 * 8
                    st = [(self.colours(base[q]), base[q], (base[q] >> 12,), "ground", False)]
                    if base[q + 4] & 1023:
                        st.append((self.colours(base[q + 4]), base[q + 4], (base[q + 4] >> 12,), "ground", False))
                    dark = shade.get((X // 8, Y // 8))
                    for (p, px, py), c in zip(here, cells):
                        t = [[p.px[X + i - px, Y + j - py][:3] if 0 <= X + i - px < p.im.width and 0 <= Y + j - py < p.im.height and p.px[X + i - px, Y + j - py][3] else 0 for i in range(8)] for j in range(8)]
                        if some(t):
                            st.append((t, None, p.pals, p.name, c == "^"))
                    if dark and v not in range(368, 412):         # the ground and what lies flat on it
                        for k, (t, e, pals, who, o) in enumerate(st):
                            if who in ("ground", "cobble"):
                                d = [[SHADE.get(c, c) if c and (i, j) in dark else c for i, c in enumerate(r)] for j, r in enumerate(t)]
                                if d != t:
                                    st[k] = d, None, (pals if who == "cobble" else (2, 5, 3)), who, o
                    n = len([s for s in st if s[1] is None])
                    hit |= n > 0
                    es.append(self.corner(st, over) if n else (base[q], base[q + 4]))
                if not hit:
                    out[y][x] = v | how
                    continue
                solid = "#" in cells
                door = "D" in cells
                beh = DOOR if door else 0 if solid or ba & 0xFF in range(0x10, 0x22) and not any(c in " ^" for c in cells) else ba & 0xFF
                for p, px, py in here:
                    beh = getattr(p, "beh", {}).get((x - px // 16, y - py // 16), beh)
                i = self.block([a for a, _ in es] + [b for _, b in es], beh | (0 if over else COVERED))
                out[y][x] = i | (0 if door else how & 0xF000 | 1 << 10 if solid else how)
        return out

    def write(self, out, glow=()):
        """glow: {palette: indexes that stay lit at night}"""
        os.makedirs(out + "/palettes", exist_ok=True)
        im = Image.new("P", (128, 256), 0)
        im.putpalette([v for i in range(16) for v in (i * 17,) * 3])
        px = im.load()
        for n, t in self.tiles.items():
            n -= 512
            for j in range(8):
                for i in range(8):
                    px[n % 16 * 8 + i, n // 16 * 8 + j] = t[j][i]
        im.save(out + "/tiles.png", bits=4)
        ids = range(512, 1024)
        open(out + "/metatiles.bin", "wb").write(struct.pack("<4096H", *(e for i in ids for e in self.meta.get(i, (0,) * 8))))
        open(out + "/metatile_attributes.bin", "wb").write(struct.pack("<512H", *(self.attr.get(i, 0) for i in ids)))
        for n in range(16):
            open(out + "/palettes/%02d.pal" % n, "w", newline="").write("JASC-PAL\r\n0100\r\n16\r\n" + "".join("%d %d %d\r\n" % c for c in self.pals[n]))
        for n, (why, idx) in dict(glow).items():
            open(out + "/palettes/%02d.pla" % n, "w").write("# %s: lit at night\n0\n" % why + "".join("%d\n" % i for i in idx))

    def picture(self, rows):
        im = Image.new("RGB", (len(rows[0]) * 16, len(rows) * 16))
        px, seen = im.load(), {}
        for y, r in enumerate(rows):
            for x, v in enumerate(r):
                i = v & 1023
                if i not in seen:
                    es = self.meta.get(i) or TOSA.meta(i)
                    seen[i] = [merge([self.colours(es[q]), self.colours(es[q + 4])]) for q in range(4)]
                for q in range(4):
                    for j in range(8):
                        for k in range(8):
                            px[x * 16 + q % 2 * 8 + k, y * 16 + q // 2 * 8 + j] = seen[i][q][j][k] or (255, 0, 255)
        return im
