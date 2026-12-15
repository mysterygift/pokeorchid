"""Install the Faber Town Gym (Meru): option A with the depth pass (ring_depth.py), cut from the same code that drew the mockups.

  data/tilesets/secondary/faber_gym/   Norman's gTileset_PetalburgGym copied whole (so its metatile ids stay valid), then
                                       every cell of the room that the new art touches as a new metatile after it
  data/layouts/FaberTown_Gym/          map.bin, border.bin

Layers. Each cell is the room (floor, plaque, mat, floor shadows) plus the art over it:
  - the ring's back half and the bags go in the bottom layer, under people;
  - what stands south of a person's feet goes in the top layer (NORMAL), over people: the ring's back ropes and post tops where
    they rise into rows 3-4 above the ring, and the front ropes and posts across the rows you stand on inside it (6-9);
  - the front ropes' lowest bit in row 10 goes in the bottom layer, so the Gym Guide's head in front of the ring stays on top.
Colours: every 8x8 tile goes in the first of Norman's palettes (6-8, then Building's 0-5) that holds all its colours; the rest
are grouped into new palettes 9-12.

usage: .venv/bin/python dev_scripts/faber_gym/install.py   (close Porymap first)
"""
import json
import os
import shutil
import struct
import sys

from PIL import Image

import mockups as M
import ring_depth as R

ROOT = M.ROOT
SRC = os.path.join(ROOT, "data", "tilesets", "secondary", "petalburg_gym")
TS = os.path.join(ROOT, "data", "tilesets", "secondary", "faber_gym")
LAYOUT = os.path.join(ROOT, "data", "layouts", "FaberTown_Gym")
KIT = os.path.join(M.HERE, "kit.json")
W, H = M.AW, M.AH
RX0, RY0, RX1, RY1 = M.A_RING
NORMAL, COVERED, SOUTH_ARROW_WARP = 0x0000, 0x1000, 0x65
DOOR = (7, H - 1)
BAG_X, BAG_ROWS = 13, range(2, 11)                # the bags hang in column 13; it is all blocked, so nobody stands behind one
NEW_PALS = (9, 10, 11, 12)
ELEV = 3


def grid():
    g = M.shell(W, H, windows=(2, 11), plaque=6)
    M.mat(g, "orange", 4, 12)
    return g


def art():
    """(room, back, front): room is the floor with the plaque, mat and shadows; back and front are RGBA layers"""
    g = grid()
    im = M.render(g)
    R.plaque(im, 6)
    M.door_mat(im, DOOR[0])
    back, front = R.ring(im.width, im.height, *M.A_RING, state="closed")
    bags = R.Layer(im.width, im.height)
    for y in (4, 7, 10):
        R.heavy_bag(bags, BAG_X, y)
    R.shade(im, [back, bags])
    under = bags.im.copy()                        # the bags are always under people
    return g, im, back.im, front.im, under


def split(x, y, room, back, front, bags):
    """the cell's (bottom RGB, top RGBA or None)"""
    box = (x * 16, y * 16, x * 16 + 16, y * 16 + 16)
    bottom = room.crop(box).convert("RGBA")
    bottom.alpha_composite(bags.crop(box))
    top = Image.new("RGBA", (16, 16), (0, 0, 0, 0))
    if y < RY0:
        top.alpha_composite(back.crop(box))       # rising above the ring: in front of anyone standing here
    else:
        bottom.alpha_composite(back.crop(box))
    if RY0 < y < RY1:
        top.alpha_composite(front.crop(box))      # the rows you stand on inside the ring
    else:
        bottom.alpha_composite(front.crop(box))
    if not any(a for *_, a in top.getdata()):
        top = None
    return bottom.convert("RGB"), top


def quads(im):
    return [im.crop((qx, qy, qx + 8, qy + 8)) for qy in (0, 8) for qx in (0, 8)]


def colours(q):
    if q.mode == "RGBA":
        return frozenset(c[:3] for c in q.getdata() if c[3])
    return frozenset(q.getdata())


def flips(t):
    h = tuple(r[::-1] for r in t)
    return [(t, 0, 0), (h, 1, 0), (t[::-1], 0, 1), (h[::-1], 1, 1)]


class Pack:
    def __init__(self, pair):
        self.pair = pair
        self.tiles = [tuple(tuple(r) for r in t) for t in pair.s.tiles]
        self.pals = {i: list(pair.pal(i)) for i in range(9)}
        self.known = {}
        for base, tiles in ((0, pair.p.tiles), (512, self.tiles)):
            for i, t in enumerate(tiles):
                for v, h, f in flips(tuple(tuple(r) for r in t)):
                    self.known.setdefault(v, (base + i, h, f))
        self.new = []                              # colour sets that fit no existing palette, grouped later

    def palette_for(self, cols):
        for i in (6, 7, 8, 0, 1, 2, 3, 4, 5) + NEW_PALS:
            p = self.pals.get(i)
            if p and cols <= set(p[1:16]):
                return i
        return None

    def group(self, sets):
        """first-fit-decreasing the colour sets no existing palette holds into palettes 9-12 of 15 colours each"""
        groups = []
        for s in sorted(set(sets), key=len, reverse=True):
            if self.palette_for(s) is not None:
                continue
            best = min((g for g in groups if len(g | s) <= 15), key=lambda g: len(g | s) - len(g), default=None)
            if best is None:
                assert len(groups) < len(NEW_PALS), "more than four new palettes needed"
                groups.append(set(s))
            else:
                best |= s
        for i, g in zip(NEW_PALS, groups):
            self.pals[i] = [(0, 0, 0)] + sorted(g, key=lambda c: -sum(c))

    def entry(self, q):
        cols = colours(q)
        if not cols:
            return 0
        p = self.palette_for(cols)
        assert p is not None, cols
        pal = self.pals[p]
        idx = {c: pal.index(c, 1) for c in cols}
        px = q.load()
        t = tuple(tuple((idx[px[x, y][:3]] if (q.mode != "RGBA" or px[x, y][3]) else 0) for x in range(8)) for y in range(8))
        if t not in self.known:
            n = 512 + len(self.tiles)
            self.tiles.append(t)
            for v, h, f in flips(t):
                self.known.setdefault(v, (n, h, f))
        n, h, v = self.known[t]
        return n | h << 10 | v << 11 | p << 12


def build():
    pair = M.PET
    g, room, back, front, bags = art()
    cells = {}
    for y in range(H):
        for x in range(W):
            cells[x, y] = split(x, y, room, back, front, bags)
    pack = Pack(pair)
    sets = []
    for b, t in cells.values():
        sets += [colours(q) for q in quads(b)] + ([colours(q) for q in quads(t)] if t else [])
    pack.group(sets)
    metas = [list(m) for m in pair.s.metatiles]
    attrs = list(pair.s.attrs)
    ids, out = {}, [[0] * W for _ in range(H)]
    for y in range(H):
        for x in range(W):
            b, t = cells[x, y]
            plain = Image.new("RGB", (16, 16))
            pair.render_meta(plain, g[y][x], 0, 0)
            if t is None and plain.tobytes() == b.tobytes() and (x, y) != DOOR:
                out[y][x] = g[y][x]                # untouched: Norman's own metatile
                continue
            ent = [pack.entry(q) for q in quads(b)] + ([pack.entry(q) for q in quads(t)] if t else [0] * 4)
            a = (NORMAL if t else COVERED) | (SOUTH_ARROW_WARP if (x, y) == DOOR else 0)
            key = tuple(ent), a
            if key not in ids:
                ids[key] = 0x200 + len(metas)
                metas.append(ent)
                attrs.append(a)
            out[y][x] = ids[key]
    return dict(grid=out, metas=metas, attrs=attrs, tiles=pack.tiles, pals=pack.pals, cells=cells, new=len(metas) - len(pair.s.metatiles))


def blocked(x, y):
    if y < 2:
        return True                                # the wall
    if x == BAG_X and y in BAG_ROWS:
        return True
    if RX0 <= x <= RX1 and RY0 <= y <= RY1:
        return not (RX0 < x < RX1 and RY0 < y < RY1)   # the ring's edge; inside it is the canvas
    return False


def write_pal(path, cols):
    cols = [tuple(c) for c in cols][:16]
    cols += [(0, 0, 0)] * (16 - len(cols))
    open(path, "w", newline="").write("JASC-PAL\r\n0100\r\n16\r\n" + "".join("%d %d %d\r\n" % c for c in cols))


def write(k):
    os.makedirs(os.path.join(TS, "palettes"), exist_ok=True)
    for i in range(16):
        if i in k["pals"] and i >= 9:
            write_pal(os.path.join(TS, "palettes", "%02d.pal" % i), k["pals"][i])
        else:
            shutil.copy(os.path.join(SRC, "palettes", "%02d.pal" % i), os.path.join(TS, "palettes", "%02d.pal" % i))
    tiles = k["tiles"]
    img = Image.new("P", (128, (len(tiles) + 15) // 16 * 8), 0)
    img.putpalette([v for c in (list(k["pals"][6]) + [(0, 0, 0)] * 240) for v in c])
    px = img.load()
    for i, t in enumerate(tiles):
        for y in range(8):
            for x in range(8):
                px[i % 16 * 8 + x, i // 16 * 8 + y] = t[y][x]
    img.save(os.path.join(TS, "tiles.png"), bits=4)
    open(os.path.join(TS, "metatiles.bin"), "wb").write(struct.pack("<%dH" % (8 * len(k["metas"])), *(e for m in k["metas"] for e in m)))
    open(os.path.join(TS, "metatile_attributes.bin"), "wb").write(struct.pack("<%dH" % len(k["attrs"]), *k["attrs"]))
    os.makedirs(LAYOUT, exist_ok=True)
    cells = []
    for y in range(H):
        for x in range(W):
            b = blocked(x, y)
            cells.append(k["grid"][y][x] | (1 if b else 0) << 10 | (0 if b else ELEV) << 12)
    open(os.path.join(LAYOUT, "map.bin"), "wb").write(struct.pack("<%dH" % len(cells), *cells))
    open(os.path.join(LAYOUT, "border.bin"), "wb").write(struct.pack("<4H", M.BLACK, M.BLACK, M.BLACK, M.BLACK))
    json.dump(dict(tiles=len(tiles), metatiles=len(k["metas"]), new_metatiles=k["new"], grid=k["grid"]),
              open(KIT, "w"), separators=(",", ":"))


def render(layers=(0, 1)):
    """the room drawn back out of the installed files"""
    sys.path.insert(0, os.path.join(ROOT, "dev_scripts", "rail_tileset"))
    import tsio
    p = tsio.Pair("primary/building", "secondary/faber_gym")
    raw = open(os.path.join(LAYOUT, "map.bin"), "rb").read()
    cells = struct.unpack("<%dH" % (len(raw) // 2), raw)
    im = Image.new("RGB", (W * 16, H * 16))
    for i, c in enumerate(cells):
        p.render_meta(im, c & 0x3FF, i % W * 16, i // W * 16, layers=layers)
    return im


if __name__ == "__main__":
    k = build()
    used = {e >> 12 for m in k["metas"][len(M.PET.s.metatiles):] for e in m if e}
    print("tiles %d (Norman's %d + %d new) | metatiles %d (+%d) | new palettes %s | palettes used by new cells %s"
          % (len(k["tiles"]), len(M.PET.s.tiles), len(k["tiles"]) - len(M.PET.s.tiles), len(k["metas"]), k["new"],
             sorted(i for i in k["pals"] if i >= 9), sorted(used)))
    assert len(k["tiles"]) <= 512 and len(k["metas"]) <= 512
    write(k)
    want = Image.new("RGB", (W * 16, H * 16))
    for (x, y), (b, t) in k["cells"].items():
        c = b.convert("RGBA")
        if t:
            c.alpha_composite(t)
        want.paste(c.convert("RGB"), (x * 16, y * 16))
    got = render()
    print("installed render matches the mockup room" if got.tobytes() == want.tobytes() else "installed render DIFFERS")
    got.resize((W * 32, H * 32), 0).save(os.path.join(M.OUT, "08_installed.png"))
