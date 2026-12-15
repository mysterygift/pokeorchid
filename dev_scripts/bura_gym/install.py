"""Install the Bura City Gym (Maria): the giant cat tower, cut from the same code that drew the mockups (giant.py).

  data/tilesets/primary/bura_gym/, secondary/bura_gym/   the room's own pair: nothing shared, so 1,024 tiles and 13 palettes are its own
  data/layouts/BuraCity_Gym/                             map.bin, border.bin

Layers. Each 8x8 quadrant is the floor and decks, the things on them, and whatever hangs over the player (giant.PARTS):
  - cells with something overhead are NORMAL: everything under people flattened into the bottom layer, the overhang in the top one;
  - all others are COVERED: floor and furniture, split over the two layers wherever one palette can't hold both.
Pixels of furniture hidden by its own overhang are dropped, so more tiles come out the same.

usage: .venv/bin/python dev_scripts/bura_gym/install.py   (close Porymap first)
"""
import json
import os
import struct
import sys

from PIL import Image, ImageDraw

import giant as G
import mockups as M

K = G.K
ROOT = K.ROOT
PRI = os.path.join(ROOT, "data", "tilesets", "primary", "bura_gym")
SEC = os.path.join(ROOT, "data", "tilesets", "secondary", "bura_gym")
LAYOUT = os.path.join(ROOT, "data", "layouts", "BuraCity_Gym")
KIT = os.path.join(K.HERE, "kit.json")
W, H = G.W, G.H
NORMAL, COVERED, SOUTH_ARROW_WARP = 0x0000, 0x1000, 0x65
DOOR = (9, 40)
ELEV, ANY_ELEV = 3, 15
CATS = {"meowth": (1, 3), "persian": (17, 3), "espurr": (17, 11), "shinx": (17, 22), "glameow": (5, 30), "skitty": (10, 32)}   # up on things
PLUSH = [K.INK, *K.SISAL, *K.PINK, *K.GREEN, *K.WHITE]
SWAPPED = [M.SWAP.get(c, c) for c in PLUSH]
FIXED = [PLUSH, SWAPPED, sorted(M.PAL_MACHINE), sorted(G.PAL_WOOD2), sorted(G.PAL_BOWL)]


# ------------------------------------------------------------------ where you can walk
def blocked(x, y):
    if y < 2:
        return True                                                         # the wall
    if y in (10, 11, 12):
        return x not in (8, 9, 10)                                          # the decks' edges, and the stairs through them
    if y in (20, 21, 22):
        return x not in (1, 2, 3)
    if y in (29, 30, 31):
        return not (x in (15, 16, 17) or 7 <= x <= 11)
    if 4 <= x <= 14 and 3 <= y <= 8:                                        # Maria's bed: in by the dip in its rim
        return not (5 <= x <= 13 and 4 <= y <= 7 or (x, y) == (9, 8))
    if y in (5, 6):
        return x <= 2 or x >= 16                                            # the scratching posts
    if 15 <= y <= 18:
        return 8 <= x <= 10 and y < 18 or y > 15 and 11 <= x <= 17          # gachapon, cat tree
    if 23 <= y <= 28:
        if x in (6, 12):
            return y != 26                                                  # the decks' sides
        if 7 <= x <= 11:
            return y not in (26, 28)                                        # inside the tunnel; the floor underneath it
        if y in (25, 27) and 4 <= x <= 14:
            return True                                                     # the tunnel's ends
        return y in (24, 25) and x >= 16
    if 35 <= y <= 37 and x <= 6:
        return True                                                         # the cat tree by the door
    if y in (35, 36) and 8 <= x <= 10 or y in (36, 37) and x in (12, 13):
        return True                                                         # the wool, the bridge's stand
    return 35 <= y <= 37 and x >= 14 or y == 38 and 15 <= x <= 17           # the berries


# ------------------------------------------------------------------ packing
def flips(t):
    h = tuple(r[::-1] for r in t)
    return [(t, 0, 0), (h, 1, 0), (t[::-1], 0, 1), (h[::-1], 1, 1)]


def quad(im, x, y):
    raw = im.crop((x, y, x + 8, y + 8)).tobytes()
    return [tuple(raw[i:i + 3]) if raw[i + 3] else None for i in range(0, 256, 4)]


def over(*layers):
    """later layers on top"""
    out = [None] * 64
    for l in layers:
        out = [b or a for a, b in zip(out, l)]
    return out


cols = lambda q: frozenset(c for c in q if c)


class Pack:
    def __init__(self):
        self.pals = [list(p) for p in FIXED]
        self.tiles = [tuple([(0,) * 8] * 8)]
        self.known = {self.tiles[0]: (0, 0, 0)}

    def fits(self, cs):
        return [i for i, p in enumerate(self.pals) if cs <= set(p)]

    def make_palettes(self, sets):
        """palettes for the colour sets the fixed ones don't hold: biggest first, each into the one it adds least to"""
        groups = []
        for s in sorted(set(sets), key=lambda s: (-len(s), sorted(s))):
            if self.fits(s) or any(s <= g for g in groups):
                continue
            g = min((g for g in groups if len(g | s) <= 15), key=lambda g: len(g | s) - len(g), default=None)
            if g is None:
                groups.append(set(s))
            else:
                g |= s
        self.pals += [sorted(g, key=lambda c: -sum(c)) for g in groups]
        assert len(self.pals) <= 13, "%d palettes" % len(self.pals)

    def indexed(self, q, p):
        ix = {c: i + 1 for i, c in enumerate(self.pals[p])}
        v = [ix[c] if c else 0 for c in q]
        return tuple(tuple(v[i:i + 8]) for i in range(0, 64, 8))

    def cost(self, q):
        """0 if blank or already drawn, 1 if it needs a new tile, None if no palette holds it"""
        cs = cols(q)
        if not cs:
            return 0
        f = self.fits(cs)
        return None if not f else 0 if any(self.indexed(q, p) in self.known for p in f) else 1

    def entry(self, q):
        cs = cols(q)
        if not cs:
            return 0
        f = self.fits(cs)
        p = next((p for p in f if self.indexed(q, p) in self.known), f[0])
        t = self.indexed(q, p)
        if t not in self.known:
            for v, h, fl in flips(t):
                self.known.setdefault(v, (len(self.tiles), h, fl))
            self.tiles.append(t)
        n, h, v = self.known[t]
        return n | h << 10 | v << 11 | p << 12


def build():
    want = G.tower()
    floor = M.LAST["floor"].convert("RGBA")
    deck, things, top = (G.PARTS[k] for k in ("deck", "things", "over"))
    cells = {}
    for y in range(H):
        for x in range(W):
            qs = []
            for qy in (0, 8):
                for qx in (0, 8):
                    a, d, t, o = (quad(l, x * 16 + qx, y * 16 + qy) for l in (floor, deck, things, top))
                    qs.append((a, d, [None if u else c for c, u in zip(t, o)], o))
            cells[x, y] = qs
    pack, sets = Pack(), []
    options = {}
    for (x, y), qs in cells.items():
        up = any(any(q[3]) for q in qs)
        for i, (a, d, t, o) in enumerate(qs):
            if up:
                flat = over(a, d, t)
                options[x, y, i] = [([None] * 64 if all(o) else flat, o)]
            else:
                opts = [(over(a, d, t), [None] * 64), (over(a, d), t), (a, over(d, t))]
                options[x, y, i] = [(b, u) for b, u in opts if len(cols(b)) <= 15 and len(cols(u)) <= 15]
    for opts in options.values():                                             # where there is only one way to split it, its colours must fit
        if len(opts) == 1:
            sets += [cols(q) for q in opts[0]]
        elif not any(all(pack.fits(cols(q)) or not cols(q) for q in o) for o in opts):
            sets += [cols(q) for q in min(opts, key=lambda o: max(len(cols(q)) for q in o))]
    pack.make_palettes([s for s in sets if s])
    metas, attrs, ids, grid = [[0] * 8], [COVERED], {}, [[0] * W for _ in range(H)]
    black = [(0, 0, 0)] * 64
    metas.append([pack.entry(black)] * 4 + [0] * 4), attrs.append(COVERED)      # 1: the border
    for (x, y), qs in cells.items():
        ent = [0] * 8
        for i in range(4):
            best = None
            for o in options[x, y, i]:
                c = [pack.cost(q) for q in o]
                if None not in c and (best is None or sum(c) < best[0]):
                    best = sum(c), o
            assert best, (x, y, i)
            ent[i], ent[i + 4] = pack.entry(best[1][0]), pack.entry(best[1][1])
        a = (NORMAL if any(any(q[3]) for q in qs) else COVERED) | (SOUTH_ARROW_WARP if (x, y) == DOOR else 0)
        key = tuple(ent), a
        if key not in ids:
            ids[key] = len(metas)
            metas.append(ent), attrs.append(a)
        grid[y][x] = ids[key]
    room = floor.copy()
    for l in (deck, things, top):
        room.alpha_composite(l)
    return dict(grid=grid, metas=metas, attrs=attrs, tiles=pack.tiles, pals=pack.pals, room=room.convert("RGB"))


# ------------------------------------------------------------------ files
def write_pal(path, cs):
    cs = ([(0, 0, 0)] + [tuple(c) for c in cs] + [(0, 0, 0)] * 16)[:16]
    open(path, "w", newline="").write("JASC-PAL\r\n0100\r\n16\r\n" + "".join("%d %d %d\r\n" % c for c in cs))


def write_set(d, k, t0, m0):
    os.makedirs(os.path.join(d, "palettes"), exist_ok=True)
    for i in range(16):
        write_pal(os.path.join(d, "palettes", "%02d.pal" % i), k["pals"][i] if i < len(k["pals"]) else [])
    tiles = k["tiles"][t0:t0 + 512]
    img = Image.new("P", (128, (len(tiles) + 15) // 16 * 8), 0)
    img.putpalette([v for c in ([(0, 0, 0)] + list(k["pals"][0]) + [(0, 0, 0)] * 240) for v in c])
    px = img.load()
    for i, t in enumerate(tiles):
        for y in range(8):
            for x in range(8):
                px[i % 16 * 8 + x, i // 16 * 8 + y] = t[y][x]
    img.save(os.path.join(d, "tiles.png"), bits=4)
    ms, at = k["metas"][m0:m0 + 512] or [[0] * 8], k["attrs"][m0:m0 + 512] or [COVERED]      # the secondary has tiles but no metatiles yet
    open(os.path.join(d, "metatiles.bin"), "wb").write(struct.pack("<%dH" % (8 * len(ms)), *(e for m in ms for e in m)))
    open(os.path.join(d, "metatile_attributes.bin"), "wb").write(struct.pack("<%dH" % len(at), *at))


def write(k):
    write_set(PRI, k, 0, 0), write_set(SEC, k, 512, 512)
    os.makedirs(LAYOUT, exist_ok=True)
    out = []
    for y in range(H):
        for x in range(W):
            b = blocked(x, y)
            up = (x, y) in CATS.values() or y == 32 and 8 <= x <= 12             # Skitty wanders on the bridge
            e = ANY_ELEV if up else 0 if b else ELEV                            # 15 lets a cat keep its own height above the cell
            out.append(k["grid"][y][x] | b << 10 | e << 12)
    open(os.path.join(LAYOUT, "map.bin"), "wb").write(struct.pack("<%dH" % len(out), *out))
    open(os.path.join(LAYOUT, "border.bin"), "wb").write(struct.pack("<4H", 1, 1, 1, 1))
    json.dump(dict(tiles=len(k["tiles"]), metatiles=len(k["metas"]), palettes=len(k["pals"])), open(KIT, "w"))


def render(layers=(0, 1)):
    p = K.tsio.Pair("primary/bura_gym", "secondary/bura_gym")
    raw = open(os.path.join(LAYOUT, "map.bin"), "rb").read()
    im = Image.new("RGB", (W * 16, H * 16))
    for i, c in enumerate(struct.unpack("<%dH" % (len(raw) // 2), raw)):
        p.render_meta(im, c & 0x3FF, i % W * 16, i // W * 16, layers=layers)
    return im


def reach(start=DOOR, stops=()):
    seen, todo = {start}, [start]
    while todo:
        x, y = todo.pop()
        for n in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
            if 0 <= n[0] < W and 0 <= n[1] < H and n not in seen and n not in stops and not blocked(*n):
                seen.add(n), todo.append(n)
    return seen


if __name__ == "__main__":
    k = build()
    print("tiles %d | metatiles %d | palettes %d %s" % (len(k["tiles"]), len(k["metas"]), len(k["pals"]), [len(p) for p in k["pals"]]))
    assert len(k["tiles"]) <= 1008 and len(k["metas"]) <= 1024
    write(k)
    got = render()
    diff = sum(a != b for a, b in zip(*(list(zip(*[iter(i.tobytes())] * 3)) for i in (got, k["room"]))))
    print("installed render matches the mockup room" if not diff else "installed render DIFFERS in %d px" % diff)
    r = reach()
    print("reachable cells", len(r), "| unreached open cells", sorted((x, y) for y in range(H) for x in range(W) if not blocked(x, y) and (x, y) not in r))
    if "--walk" in sys.argv:                                                  # where you can stand, over the art
        im = got.resize((W * 32, H * 32), 0).convert("RGBA")
        ov = Image.new("RGBA", im.size)
        d = ImageDraw.Draw(ov)
        for y in range(H):
            for x in range(W):
                if blocked(x, y):
                    d.rectangle((x * 32, y * 32, x * 32 + 31, y * 32 + 31), fill=(220, 0, 0, 90))
                d.text((x * 32 + 2, y * 32 + 2), "%d,%d" % (x, y), fill=(0, 0, 0, 255))
        im.alpha_composite(ov)
        im.save(sys.argv[-1])
