"""Juran City, larger: the old town kept cell for cell, with streets, paving, flats and a skyline round it. Draws the plan and the close-ups, and
counts the tiles, palettes and layers a tileset for it needs."""
import os
import struct
import sys

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.append(os.path.join(HERE, "..", "juran_casino"))
import kit  # noqa: E402
import casino  # noqa: E402
import towers  # noqa: E402
from depth import turned  # noqa: E402
from kit import ROOT, Canvas, Stage, chamfer  # noqa: E402
from scene import sprite  # noqa: E402

TOSA = kit.Pair("primary/general", "secondary/tosa_port")
RUST = kit.Pair("primary/general", "secondary/rustboro")
OLD = struct.unpack("<2760H", open(os.path.join(HERE, "ref", "JuranCity_60x46.bin"), "rb").read())
W, H = 76, 52
FOUNTAIN = False
GRASS = 1
PAVE = dict(a=(230, 230, 238), b=(205, 205, 222), c=(164, 164, 189), d=(123, 131, 156))        # palette 6: light, joint, and their shade
COBBLE = [520, 521, 522, 528, 529, 530, 536, 537, 538]


def old(x, y):
    return OLD[y * 60 + x] & 0x3FF


class City:
    def __init__(self, which):
        self.m = [[GRASS] * W for _ in range(H)]
        self.pave, self.things, self.people = set(), [], []
        m = self.m
        for y in range(46):
            for x in range(56):
                m[y][x] = old(x, y)
        for y in range(H):                                       # the tree wall, east side moved out, both sides run on south
            for i in range(4):
                m[y][72 + i] = GRASS if y < 7 else old(56 + i, y) if y < 20 else old(56 + i, 30 + (y - 20)) if y < 30 else GRASS if i < 2 else old(56 + i, 20 + y % 2)
            if y > 45:
                m[y][0], m[y][1] = old(0, y % 2), old(1, y % 2)
        for y in range(4, 7):
            for x in range(56, W):
                m[y][x] = old(40 + x % 2, y)
        for y in range(7):
            m[y][74], m[y][75] = (old(58, y), old(59, y)) if y > 6 else (m[y][74], m[y][75])
        for y, r in ((H - 3, 4), (H - 2, 5), (H - 1, 6)):
            for x in range(2, W - 2):
                m[y][x] = old(40 + x % 2, r)
        for x in range(42, W):                                   # past Route 310's corner the trees outside the map stand on this row
            m[0][x] = old(40 + x % 2, 6)
        self.clear(72, 28, 73, 29)                               # half a tree where the old wall ended
        self.clear(2, 20, 5, 20), self.clear(16, 29, 19, 32), self.clear(2, 21, 17, 45), self.clear(18, 37, 55, 45), self.clear(32, 35, 55, 45)
        self.paved(37, 21, 39, 21), self.paved(37, 8, 71, 20)    # downtown: round behind the towers and down both sides
        self.paved(40, 21, 71, 46), self.paved(34, 29, 39, 46), self.paved(32, 45, 33, 46)
        self.street(18, 21, 19, 47), self.street(18, 45, 19, 46)
        self.paved(2, 21, 17, 22), self.paved(2, 33, 17, 34), self.paved(11, 23, 11, 32), self.paved(17, 23, 17, 46), self.paved(2, 45, 17, 46), self.paved(11, 35, 11, 44), self.paved(20, 45, 29, 46), self.paved(29, 37, 29, 44)
        self.street(30, 21, 31, 46)
        self.relay()
        self.build(which)

    def clear(self, x0, y0, x1, y1):
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                self.m[y][x] = GRASS

    def street(self, x0, y0, x1, y1):
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                if self.m[y][x] == GRASS:
                    self.m[y][x] = 529

    def relay(self):
        def p(x, y):
            return not (0 <= x < W and 0 <= y < H) or (x, y) in self.pave or self.m[y][x] in COBBLE or self.m[y][x] in range(520, 539)
        new = {}
        for y in range(H):
            for x in range(W):
                if self.m[y][x] in COBBLE:
                    c = 0 if not p(x - 1, y) else 2 if not p(x + 1, y) else 1
                    r = 0 if not p(x, y - 1) else 2 if not p(x, y + 1) else 1
                    new[x, y] = COBBLE[r * 3 + c]
        for (x, y), v in new.items():
            self.m[y][x] = v

    def paved(self, x0, y0, x1, y1):
        self.pave |= {(x, y) for x in range(x0, x1 + 1) for y in range(y0, y1 + 1)}

    def put(self, cv, x, bottom, z=0):
        """x: left cell; bottom: the last row it stands on"""
        self.things.append((bottom * 16 + 15 + z, "cv", cv, x * 16, (bottom + 1) * 16 - cv.h))

    def tree(self, x, y):
        for j, r in enumerate((10, 11, 12)):
            for i in (0, 1):
                self.m[y + j][x + i] = old(16 + i, r)

    def person(self, name, frame, x, y, flip=False):
        self.things.append((y * 16 + 15, "man", sprite(name, frame, flip), x * 16, y * 16))

    def lamp(self, x, y):
        self.things.append((y * 16 + 15, "lamp", None, x * 16, (y - 1) * 16))

    def build(self, which):
        t = towers
        # downtown: one paved quarter from the station square to the east trees
        hall = casino.ALL[which]()
        self.hall = hall
        cx = 49 if hall.cw == 13 else 50
        # the casino's block: tower, lane, casino, tower. Their feet are on row 24, the forecourt in front
        self.things.append((0, "alley", None, 47, 18))
        self.put(casino.wing("velvet" if which == "C" else "casino"), 46, 17, -200)
        self.put(t.office(7, 7), 40, 24)
        self.put(hall, cx, 25)
        pr = casino.props()
        self.put(pr["crate"], 47, 18), self.put(pr["bin"], 47, 20), self.put(pr["crate"], 48, 22)
        self.put(t.stepped(7, 3, 2), 64, 24)
        # south side of the forecourt
        self.put(t.stepped(7, 4, 3), 34, 43), self.put(t.point_block(5, 6), 43, 43), self.put(t.office(7, 5), 51, 43)
        self.put(t.stepped(7, 4, 2), 60, 43)
        # flats to the west, with lawns
        self.put(t.slab_block(9, 5, "64"), 2, 32), self.put(t.point_block(5, 6), 12, 32)
        self.put(t.slab_block(9, 5, ""), 2, 44), self.put(t.point_block(5, 6), 12, 44), self.put(t.slab_block(9, 4, ""), 20, 44)
        if FOUNTAIN:
            self.put(fountain(), 54, 30)
        for x, y in ((43, 28), (48, 28), (61, 28), (66, 28), (41, 45), (49, 45), (58, 45), (18, 24), (38, 12), (62, 12)):
            self.lamp(x, y)
        for x, y in ((70, 9), (40, 9), (44, 9), (66, 9), (54, 29), (44, 29), (64, 29)):
            self.pave -= {(x + i, y + j) for i in range(2) for j in range(1, 3)}
            self.tree(x, y)

        pot, bush, bed = old(27, 22), old(25, 13), old(16, 30)      # pieces the town has already
        for x, y in ((50, 26), (60, 26), (47, 26), (63, 26)):
            self.pave.discard((x, y))
            self.m[y][x] = pot if y < 40 else GRASS
        for x0 in (51, 56):
            for x in range(x0, x0 + 3):
                for y in (30, 31):
                    self.pave.discard((x, y))
                    self.m[y][x] = bed

    def crowd(self):
        for n, f, x, y, fl in (("gentleman", 0, 53, 28, 0), ("woman_2", 2, 58, 28, 0), ("boy_1", 0, 45, 27, 0), ("woman_5", 0, 69, 27, 0), ("man_3", 2, 37, 14, 0), ("little_girl", 0, 8, 34, 0),
                               ("old_woman", 0, 15, 34, 0), ("girl_1", 1, 34, 45, 0), ("expert_m", 2, 50, 46, 1)):
            self.person("people/" + n, f, x, y, bool(fl))

    def ground(self):
        im = Image.new("RGB", (W * 16, H * 16))
        for y in range(H):
            for x in range(W):
                TOSA.render_meta(im, self.m[y][x], x * 16, y * 16)
        px = im.load()
        lay = {(x, y) for x, y in self.pave if self.m[y][x] in (GRASS,)}
        for x, y in lay:
            for j in range(16):
                for i in range(16):
                    joint = j % 8 == 7 or i == (7 if j < 8 else 15)
                    c = "b" if joint else "a"
                    edge = j == 15 and (x, y + 1) not in lay and self.m[min(y + 1, H - 1)][x] == GRASS or \
                        j == 0 and (x, y - 1) not in lay and self.m[y - 1][x] == GRASS
                    px[x * 16 + i, y * 16 + j] = PAVE["d" if edge else c]
        return im

    def render(self):
        im = self.ground()
        px = im.load()
        dark = {PAVE["a"]: PAVE["b"], PAVE["b"]: PAVE["c"], (115, 197, 164): (65, 180, 131), (164, 213, 197): (115, 197, 164), (65, 180, 131): (24, 164, 106)}
        cells = set()
        for _, kind, a, x, y in self.things:
            if kind == "cv":
                cells |= {(x + i, y + j) for i, j in a.shade}
            if kind == "alley":
                cells |= {(x * 16 + i, y * 16 + j) for i in range(64) for j in range(16 * 7)}
        for x, y in cells:
            if (x // 16, y // 16) in self.pave and self.m[y // 16][x // 16] == GRASS:
                px[x, y] = dark.get(px[x, y], px[x, y])
        self.floor = im.copy()
        for _, kind, a, x, y in sorted(self.things, key=lambda t: t[0]):
            if kind == "cv":
                i = a.image()
                im.paste(i, (x, y), i)
            elif kind == "man":
                im.paste(a, (x + 8 - a.width // 2, y + 16 - a.height), a)
            elif kind == "lamp":
                for j, n in enumerate((0x212, 0x21A)):
                    RUST_top(im, n, x, y + j * 16)
        return im


def RUST_top(im, n, x, y):
    """Rustboro's lamp, its own layer only"""
    m = RUST.meta(n)
    for li in (0, 1):
        for i in range(4):
            if m[li * 4 + i] >> 12 == 5:
                RUST.render_entry(im, m[li * 4 + i], x + i % 2 * 8, y + i // 2 * 8, True)


def fountain():
    cv = Canvas(5, 4, "glass")
    st = Stage(cv, 22)
    m = chamfer(2, 77, 2, 38, 11)
    inner = {(x, y) for x, y in m if all((x + i, y + j) in m for i, j in ((5, 0), (-5, 0), (0, 4), (0, -4), (3, 3), (-3, 3), (3, -3), (-3, -3)))}
    st.block(m, 0, 7, lambda x, y: ("W" if (x, y - 1) not in m or (x - 1, y) not in m else "E") if (x, y) not in inner else
             "K" if (x, y - 3) not in inner else "k" if (x - 2, y) not in inner else "c", lambda x, z, f: "s" if z == 0 else {"l": "E", "f": "L", "r": "g"}[f])
    for x, y, n in ((14, 14, 6), (56, 12, 7), (18, 28, 8), (52, 29, 7), (34, 33, 9)):
        for i in range(n):
            st.dot(x + i, y, 7, "C")
    turned(st, 40, 20, [7, 6, 4, 4, 4, 5, 9, 14, 15, 15], 7, ["W", "E", "L", "g", "s"])
    for x in range(27, 54):
        for y in range(12, 29):
            if ((x - 39.5) / 13) ** 2 + ((y - 20) / 8) ** 2 <= 1:
                st.dot(x, y, 17, "C" if (x + y) % 9 == 0 else "c")
    turned(st, 40, 20, [4, 3, 3, 3, 5, 7, 7], 17, ["W", "E", "L", "g", "s"])
    for z in range(24, 33):
        for dx in (-1, 0, 1):
            st.dot(40 + dx, 21, z, "W" if dx < 1 else "C")
    for k in range(1, 9):
        for s in (-1, 1):
            st.dot(40 + s * k, 21, 32 - k * k // 7, "C" if k % 3 else "W"), st.dot(40 + s * k, 21, 31 - k * k // 7, "C")
    return cv.edge()


def count(c):
    """what a tileset for this map must hold beyond gTileset_General: the town's old pieces, and everything drawn here as it lies on the ground"""
    def key(t):
        return min((t, tuple(r[::-1] for r in t), t[::-1], tuple(r[::-1] for r in t[::-1])), key=repr)
    here = {v for r in c.m for v in r}
    keep = {e & 0x3FF for m in here if m >= 512 for e in TOSA.meta(m) if e & 0x3FF >= 512}
    plain = c.ground().load()
    ims = c.render(), c.floor
    g = ims[1].load()
    stacks = {}
    for _, kind, a, x, y in sorted((t for t in c.things if t[1] == "cv"), key=lambda t: t[0]):
        for ty in range(a.h // 8):
            for tx in range(a.w // 8):
                t = tuple(tuple(a.px[ty * 8 + j][tx * 8 + i] or 0 for i in range(8)) for j in range(8))
                if any(any(r) for r in t):
                    stacks.setdefault((x // 8 + tx, y // 8 + ty), []).append((a.name, t))
    new, blocks, deep = set(), set(), 0
    sig = {}
    for ty in range(H * 2):
        for tx in range(W * 2):
            s = stacks.get((tx, ty), [])
            solid = [i for i, (_, t) in enumerate(s) if all(all(r) for r in t)]
            if solid:
                s = s[solid[-1]:]
            else:
                f = tuple(tuple(g[tx * 8 + i, ty * 8 + j] for i in range(8)) for j in range(8))
                o = tuple(tuple(plain[tx * 8 + i, ty * 8 + j] for i in range(8)) for j in range(8))
                if f != o or (tx // 2, ty // 2) in c.pave and c.m[ty // 2][tx // 2] == GRASS:
                    new.add(("floor", key(f)))
                s = [("floor", f)] + s
            names = [n for n, _ in s]
            deep += len(names) > 2 and len(set(names[1:])) > 1
            new |= {(n, key(t)) for n, t in s if n != "floor"}
            sig[tx, ty] = tuple(s)
    touched = {(x // 2, y // 2) for x, y in stacks}
    for y in range(H):
        for x in range(W):
            b = tuple(sig[x * 2 + i, y * 2 + j] for j in (0, 1) for i in (0, 1))
            if (x, y) in touched or (x, y) in c.pave:
                blocks.add(b)
    return dict(old=len(keep), new=len(new), floor=sum(n == "floor" for n, _ in new), total=len(keep) + len(new) + 1, room=512 - 16, blocks=len(blocks) + len([m for m in here if m >= 512]), deep=deep)
