"""Rooms and sheets from Mauville's blocks and the new pieces, with the tile, palette and clash counts."""
import os
import struct
import subprocess
import sys

from PIL import Image, ImageDraw, ImageFont

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
sys.path[:0] = [HERE, os.path.join(ROOT, "dev_scripts", "rail_tileset")]
from tsio import Pair  # noqa: E402
import art  # noqa: E402
import art_depth  # noqa: E402

ART = [art]                                           # which version the rooms are drawn with: V1, or art_depth (V2)

BASE = Pair("primary/building", "secondary/mauville_game_corner")
DAY = list(BASE.pal(6))
NIGHT = list(DAY)                                     # the same blocks after hours: palette 6 alone changes
NIGHT[5:13] = [(57, 49, 98), (82, 74, 139), (148, 131, 197), (222, 205, 238), (139, 32, 65), (164, 57, 74), (98, 24, 57), (115, 41, 57)]


def use(look):
    BASE.s.pals[6] = NIGHT if look == "night" else DAY


def block(n):
    i = Image.new("RGB", (16, 16))
    BASE.render_meta(i, n, 0, 0)
    return i


class Room:
    def __init__(self, w, h, look, steel=False):
        use(look)
        self.look, self.w, self.h = look, w, h
        self.im = Image.new("RGB", (w * 16, h * 16))
        for y in range(h):
            for x in range(w):
                self.im.paste(block(0x202 if y else 0x212), (x * 16, y * 16))
        self.later, self.shade, self.wall = [], set(), set()
        for x in range(w):
            self.put(0x212, x, 0), self.put(0x21A, x, 1)
            if steel:
                self.lay("pipe" if x % 7 < 4 else "panel", x, 0)
                for y in range(2, h):
                    self.lay("concrete", x, y)
            self.shade |= {(x * 16 + i, 32 + j) for i in range(16) for j in range(8)}
        self.shade |= {(i, j) for i in range(8) for j in range(32, h * 16)}

    def put(self, n, x, y):
        self.im.paste(block(n), (x * 16, y * 16))

    def vanilla(self, rows, x, y):
        """Mauville's own blocks, rows of ids"""
        for j, r in enumerate(rows):
            for i, n in enumerate(r):
                if n:
                    self.later.append(("block", n, x + i, y + j))

    def lay(self, name, x, y, **k):
        """under everything, so it takes shadows"""
        a = ART[0].PIECES[name](**k)
        for j in range(a.h):
            for i in range(a.w):
                if a.px[j][i]:
                    self.im.putpixel((x * 16 + i, y * 16 + j), a.px[j][i])

    def add(self, name, x, y, **k):
        a = ART[0].PIECES[name](**k)
        self.shade |= {(x * 16 + i, y * 16 + j) for i, j in a.shade}
        self.wall |= {(x * 16 + i, y * 16 + j) for i, j in getattr(a, "wall", ())}
        self.later.append(("art", a, x, y))

    def person(self, name, frame, x, y, flip=False):
        self.later.append(("person", (name, frame, flip), x, y))

    def done(self, scale=3):
        use(self.look)
        p = BASE.pal(6)
        v, u = art.VELVET, art.VAULT
        dark = {p[9]: p[11], p[10]: p[12], v["v"]: v["u"], v["V"]: v["v"], v["G"]: v["g"], u["d"]: u["K"], u["K"]: u["n"]}
        px = self.im.load()
        for x, y in self.shade:
            if 0 <= x < self.im.width and 32 <= y < self.im.height:
                px[x, y] = dark.get(px[x, y], px[x, y])
        onwall = {p[8]: p[7], p[7]: p[6], p[6]: p[5], p[4]: p[3], p[3]: p[2], u["l"]: u["m"], u["m"]: u["d"], u["d"]: u["K"], u["c"]: u["b"], u["b"]: u["a"]}
        for x, y in self.wall:
            if 0 <= x < self.im.width and 0 <= y < 32:
                px[x, y] = onwall.get(px[x, y], px[x, y])
        for kind, a, x, y in self.later:
            if kind == "block":
                self.put(a, x, y)
        self.ground = self.im.copy()
        order = [i for i in self.later if i[0] != "block"]
        order.sort(key=lambda i: (i[3] * 16 + (i[1].h + getattr(i[1], "z", 0) if i[0] == "art" else 17)) if not (i[0] == "art" and getattr(i[1], "flat", 0)) else -1)
        for kind, a, x, y in order:
            if kind == "art":
                for j in range(a.h):
                    for i in range(a.w):
                        c = a.px[j][i]
                        if c and 0 <= x * 16 + i < self.im.width and 0 <= y * 16 + j < self.im.height:
                            px[x * 16 + i, y * 16 + j] = c
            else:
                s = sprite(*a)
                self.im.paste(s, (x * 16 + 8 - s.width // 2, y * 16 + 16 - s.height), s)
        return self.im.resize((self.im.width * scale, self.im.height * scale), Image.NEAREST)


def sprite(name, frame, flip):
    i = Image.open(os.path.join(ROOT, name + ".png" if name.startswith("graphics/") else "graphics/object_events/pics/" + name + ".png"))
    h = i.height
    w = 16 if h == 32 and "pokemon/" not in name else h
    c = i.crop((frame * w, 0, frame * w + w, h))
    rgba = Image.new("RGBA", c.size)
    pal = i.getpalette()
    for y in range(h):
        for x in range(w):
            v = c.getpixel((x, y))
            if v:
                rgba.putpixel((x, y), tuple(pal[v * 3:v * 3 + 3]) + (255,))
    return rgba.transpose(Image.FLIP_LEFT_RIGHT) if flip else rgba


def font(n, bold=False):
    for p in ("/System/Library/Fonts/Supplemental/Arial%s.ttf" % (" Bold" if bold else ""),):
        if os.path.exists(p):
            return ImageFont.truetype(p, n)
    return ImageFont.load_default()


# ------------------------------------------------------------------ what it costs
def cost(names=None):
    """unique 8x8 tiles (flips merged) per palette, colours a tile has outside its palette, and the pieces' blocks"""
    seen, clashes, blocks = {}, 0, set()
    for name in names or ART[0].PIECES:
        variants = [ART[0].PIECES[name](to=t) for t in ("l", "r", "lr", "d", "u", "-", "|")] if name == "rope" else [ART[0].PIECES[name]()]
        for a in variants:
            back = {c: i + 1 for i, c in enumerate(a.c.values())}
            assert len(a.c) <= 15
            ids = {}
            for ty in range(a.h // 8):
                for tx in range(a.w // 8):
                    t = [[a.px[ty * 8 + y][tx * 8 + x] for x in range(8)] for y in range(8)]
                    clashes += any(c and c not in back for r in t for c in r)
                    t = tuple(tuple(back.get(c, 0) for c in r) for r in t)
                    flips = (t, tuple(r[::-1] for r in t), t[::-1], tuple(r[::-1] for r in t[::-1]))
                    k = min(flips)
                    ids[tx, ty] = (k, flips.index(k))
                    if any(any(r) for r in k):
                        seen[k] = seen.get(k, set()) | {name}
            for ty in range(a.h // 16):
                for tx in range(a.w // 16):
                    blocks.add((a.pal,) + tuple(ids[tx * 2 + i, ty * 2 + j] for j in (0, 1) for i in (0, 1)))
    return len(seen), clashes, len(blocks)


def room_cost(rooms):
    """what a tileset for these rooms holds: floor and wall tiles with their shadows, the pieces' tiles, different blocks, and how
    many 8x8 squares have more than one piece on them (a block has only two layers)"""
    def key(t):
        return min(t, tuple(q[::-1] for q in t), t[::-1], tuple(q[::-1] for q in t[::-1]))
    under, over, blocks, deep = set(), set(), set(), 0
    for r in rooms:
        r.done(1)
        W, H, g = r.w * 2, r.h * 2, r.ground.load()
        low = {(x, y): tuple(tuple(g[x * 8 + i, y * 8 + j] for i in range(8)) for j in range(8)) for x in range(W) for y in range(H)}
        high = {}
        for kind, a, x, y in sorted((i for i in r.later if i[0] == "art"), key=lambda i: i[3] * 16 + i[1].h + getattr(i[1], "z", 0)):
            if kind != "art":
                continue
            for ty in range(a.h // 8):
                for tx in range(a.w // 8):
                    t = tuple(tuple(a.px[ty * 8 + j][tx * 8 + i] or () for i in range(8)) for j in range(8))
                    if any(any(q) for q in t):
                        high.setdefault((x * 2 + tx, y * 2 + ty), []).append((a.pal, t))
        full = {k for k, v in high.items() if any(all(all(q) for q in t[1]) for t in v)}
        for v in high.values():                                  # a piece with no gaps hides all that's under it
            solid = max((i for i, t in enumerate(v) if all(all(q) for q in t[1])), default=-1)
            deep += len(v) - max(solid, 0) > (2 if solid >= 0 else 1)
        under |= {key(t) for k, t in low.items() if k not in full}
        over |= {key(t[1]) for v in high.values() for t in v}
        for x in range(r.w):
            for y in range(r.h):
                q = [(x * 2 + i, y * 2 + j) for j in (0, 1) for i in (0, 1)]
                blocks.add(tuple((None if k in full else low[k], tuple(high.get(k, ()))) for k in q))
    return dict(floor=len(under), pieces=len(over), total=len(under | over), blocks=len(blocks), squares_too_deep=deep)
