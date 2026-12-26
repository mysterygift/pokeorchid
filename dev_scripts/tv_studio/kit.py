"""TV studio mockups: lay out rooms and buildings from quadrants of tilesets the game already has.

Nothing here writes to data/. A cell is four 8x8 quadrants and each quadrant is a stack of layers; a layer is
(64 colour indices, 16 colours, source). The hardware draws two layers a cell, so check() wants stacks of two at most,
one palette a layer by construction, and no more palettes than the pair of tilesets can hold.
"""
import json
import os
import struct
import sys

from PIL import Image, ImageDraw, ImageFont

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
sys.path.insert(0, os.path.join(ROOT, "dev_scripts", "rail_tileset"))
from tsio import Pair  # noqa: E402

OUT = os.path.join(HERE, "mockups")
CLEAR = (0,) * 64
_pairs = {}


def pair(prim, sec):
    if (prim, sec) not in _pairs:
        _pairs[prim, sec] = Pair("primary/" + prim, "secondary/" + sec)
    return _pairs[prim, sec]


def flips(t):
    rows = [t[i * 8:i * 8 + 8] for i in range(8)]
    h = [r[::-1] for r in rows]
    f = lambda rr: tuple(v for r in rr for v in r)
    return f(rows), f(h), f(rows[::-1]), f(h[::-1])


def canon(t):
    return min(flips(t))


class Layer:
    """One 8x8 tile in one palette. how: 'as is', 'cut out' (same drawing, background removed or recoloured), 'new'."""

    def __init__(self, t, pal, src, how="as is"):
        self.t, self.pal, self.src, self.how = tuple(t), tuple(pal), src, how

    def flip(self):
        return Layer(flips(self.t)[1], self.pal, self.src, self.how)


class Source:
    def __init__(self, prim, sec, name):
        self.p, self.prim, self.sec, self.name = pair(prim, sec), prim, sec, name

    def quad(self, meta, layer, q):
        e = self.p.meta(meta)[layer * 4 + q]
        t = tuple(v for r in self.p.tile(e & 1023) for v in r)
        if e >> 10 & 1:
            t = flips(t)[1]
        if e >> 11 & 1:
            t = flips(t)[2]
        if t == CLEAR and layer:
            return None
        own = self.prim if (e & 1023) < 512 else self.sec
        return Layer(t, self.p.pal(e >> 12), own)


class Board:
    def __init__(self, w, h):
        self.w, self.h = w, h
        self.q = {}
        self.sprites = []

    def put(self, src, meta, x, y, under=None, flip=False, quads=range(4), layers=(0, 1)):
        """Place a metatile. under=(src, meta) swaps the floor below it for another one's bottom layer."""
        for q in quads:
            s = (q ^ 1) if flip else q
            st = []
            if under:
                st.append(under[0].quad(under[1], 0, q))
            else:
                if 0 in layers:
                    st.append(src.quad(meta, 0, s))
            if 1 in layers:
                top = src.quad(meta, 1, s)
                if top:
                    st.append(top.flip() if flip else top)
            if flip and not under and st:
                st[0] = st[0].flip()
            self.q[x, y, q] = st

    def over(self, x, y, q, layer):
        """Lay one more layer on a quadrant."""
        self.q[x, y, q].append(layer)

    def settle(self):
        """Drop whatever a fully opaque layer hides."""
        for k, st in self.q.items():
            for i in range(len(st) - 1, -1, -1):
                if 0 not in st[i].t:
                    self.q[k] = st[i:]
                    break

    def who(self, name, x, y, frame=0, flip=False):
        self.sprites.append((y, x, name, frame, flip))

    def render(self, base=None, ox=0, oy=0):
        img = base or Image.new("RGB", (self.w * 16, self.h * 16))
        px = img.load()
        for (x, y, q), st in self.q.items():
            X, Y = ox + x * 16 + (q & 1) * 8, oy + y * 16 + (q >> 1) * 8
            for i, l in enumerate(st):
                for k, v in enumerate(l.t):
                    if (v or i == 0) and 0 <= X + k % 8 < img.width and 0 <= Y + k // 8 < img.height:
                        px[X + k % 8, Y + k // 8] = l.pal[v]
        for y, x, name, frame, flip in sorted(self.sprites, key=lambda s: s[:2]):
            person(img, name, ox + x * 16, oy + y * 16 - 16, frame, flip)
        return img

    def count(self, skip=()):
        """Unique 8x8 tiles (flips merged) by where they come from, and the palettes."""
        self.settle()
        seen, pals, deep, over = {}, {}, 0, 0
        for k, st in self.q.items():
            deep += len(st) > 2
            for l in st:
                if l.src in skip and l.how == "as is":
                    continue
                if l.t == CLEAR:
                    continue
                seen.setdefault((canon(l.t)), (l.how, l.src))
                pals.setdefault(tuple(l.pal), set()).add(l.src)
                over += max(l.t) > 15
        by = {}
        for how, src in seen.values():
            by[how, src] = by.get((how, src), 0) + 1
        return dict(tiles=len(seen), by=by, palettes=len(pals), pals={k: sorted(v) for k, v in pals.items()},
                    clashes=deep + over)


_pics = {}


def person(img, name, X, Y, frame, flip):
    if name not in _pics:
        im = Image.open(os.path.join(ROOT, "graphics", "object_events", "pics", "people", name + ".png"))
        _pics[name] = im
    im = _pics[name]
    idx = im.load()
    pal = im.getpalette()
    h = im.height
    px = img.load()
    for j in range(h):
        for i in range(16):
            v = idx[frame * 16 + (15 - i if flip else i), j] & 15
            X1, Y1 = X + i, Y + j + 32 - h
            if v and 0 <= X1 < img.width and 0 <= Y1 < img.height:
                px[X1, Y1] = tuple(pal[v * 3:v * 3 + 3])


def city(name):
    """The map as it stands: a Board of its cells."""
    m = json.load(open(os.path.join(ROOT, "data/maps", name, "map.json")))
    L = next(l for l in json.load(open(os.path.join(ROOT, "data/layouts/layouts.json")))["layouts"] if l.get("id") == m["layout"])
    w, h = L["width"], L["height"]
    raw = struct.unpack("<%dH" % (w * h), open(os.path.join(ROOT, L["blockdata_filepath"]), "rb").read()[:w * h * 2])
    src = Source("general", "tosa_port", "Bura")
    b = Board(w, h)
    for i, v in enumerate(raw):
        b.put(src, v & 1023, i % w, i // w)
    return b, src, m


def font(n):
    for f in ("/System/Library/Fonts/Supplemental/Arial.ttf", "/System/Library/Fonts/Helvetica.ttc"):
        if os.path.exists(f):
            return ImageFont.truetype(f, n)
    return ImageFont.load_default()


def sheet(path, title, cells, scale=3, note="", cols=1):
    """cells: (label, image). Labels are for the owner; they are not part of the game art."""
    pad = 24
    ims = [(l, i.resize((i.width * scale, i.height * scale), Image.NEAREST)) for l, i in cells]
    cw = max(i.width for _, i in ims)
    rows = [ims[i:i + cols] for i in range(0, len(ims), cols)]
    W = max(cols * cw + (cols + 1) * pad, 900)
    H = 86 + sum(max(i.height for _, i in r) + 50 for r in rows)
    o = Image.new("RGB", (W, H), (245, 243, 238))
    d = ImageDraw.Draw(o)
    d.text((pad, 16), title, font=font(28), fill=(40, 40, 48))
    d.text((pad, 52), note, font=font(16), fill=(90, 90, 100))
    y = 86
    for r in rows:
        for c, (l, i) in enumerate(r):
            x = pad + c * (cw + pad)
            d.text((x, y), l, font=font(20), fill=(40, 40, 48))
            o.paste(i, (x, y + 28))
        y += max(i.height for _, i in r) + 50
    os.makedirs(OUT, exist_ok=True)
    o.save(os.path.join(OUT, path))
    print(path, o.size)
