"""Edit a secondary tileset's files in a tree (tiles.png, metatiles.bin, metatile_attributes.bin, palettes) in place.

Reads the files as they are on disk (the owner edits art in Porymap), changes only what it is told to, and writes them
back keeping tiles.png's own palette and width. Tile ids in metatile entries are global (512+ for a secondary).
"""
import os
import struct

from PIL import Image

H, V = 1 << 10, 1 << 11
SECONDARY_TILE_LIMIT = 496          # 496-511 hold opening doors: never used


def flips(t):
    rows = [t[i * 8:i * 8 + 8] for i in range(8)]
    h = tuple(v for r in rows for v in r[::-1])
    v = tuple(v for r in rows[::-1] for v in r)
    hv = tuple(v for r in rows[::-1] for v in r[::-1])
    return ((t, 0), (h, H), (v, V), (hv, H | V))


def load_pal(path):
    if not os.path.exists(path):
        return [(0, 0, 0)] * 16
    v = open(path).read().split()
    vals = list(map(int, v[3:3 + 48]))
    return [tuple(vals[j * 3:j * 3 + 3]) for j in range(16)]


class Ed:
    def __init__(self, tree, name):
        self.name = name
        info = tree.sets[name]
        assert info["sec"], name
        self.dir = info["dir"]
        self.png, self.meta_p = info["png"], info["meta"]
        self.attr_p = os.path.join(self.dir, "metatile_attributes.bin")
        im = Image.open(self.png)
        assert im.mode == "P", (name, im.mode)
        self.im = im
        self.cols = im.width // 8
        px = im.load()
        self.tiles = [tuple(px[tx * 8 + x, ty * 8 + y] & 15 for y in range(8) for x in range(8))
                      for ty in range(im.height // 8) for tx in range(self.cols)]
        raw = open(self.meta_p, "rb").read()
        self.metas = [list(struct.unpack_from("<8H", raw, i)) for i in range(0, len(raw), 16)]
        araw = open(self.attr_p, "rb").read()
        self.attrs = list(struct.unpack(f"<{len(araw) // 2}H", araw))
        assert len(self.attrs) == len(self.metas), name
        self.pals = [load_pal(os.path.join(self.dir, "palettes", f"{i:02d}.pal")) for i in range(16)]
        self.pla = {}
        for i in range(16):
            p = os.path.join(self.dir, "palettes", f"{i:02d}.pla")
            if os.path.exists(p):
                self.pla[i] = [int(x.split("#")[0]) for x in open(p).read().split("\n") if x.split("#")[0].strip()]
        self.pla_dirty = set()
        self.pal_dirty = set()
        self.new_tiles = 0
        self.reserved = set()        # tile slots taken during this run

    # ---- tiles
    def used(self):
        u = set()
        for m in self.metas:
            for e in m:
                if e & 0x3FF >= 512:
                    u.add((e & 0x3FF) - 512)
        return u | self.reserved

    def free_slots(self):
        u = self.used()
        return [j for j in range(1, SECONDARY_TILE_LIMIT) if j not in u and (j >= len(self.tiles) or True)]

    def tile_entry(self, pixels, pal):
        """Entry bits (tile id | flips | palette) for 8x8 pixels: reuse an identical tile (any flip), else a free slot."""
        if not any(pixels):
            return 0 | pal << 12 if False else 0
        u = self.used()
        for t, fb in flips(tuple(pixels)):
            for j in u:
                if j < len(self.tiles) and self.tiles[j] == t:
                    return (512 + j) | fb | pal << 12
        free = self.free_slots()
        if not free:
            self.overflow = getattr(self, "overflow", 0) + 1     # counted, so a dry run says how many are missing
            j = 1000 + self.overflow
            while j >= len(self.tiles):
                self.tiles.append((0,) * 64)
            self.tiles[j] = tuple(pixels)
            self.reserved.add(j)
            self.new_tiles += 1
            return (512 + 0) | pal << 12
        j = free[0]
        while j >= len(self.tiles):
            self.tiles.append((0,) * 64)
        self.tiles[j] = tuple(pixels)
        self.reserved.add(j)
        self.new_tiles += 1
        return (512 + j) | pal << 12

    def tile_pixels(self, e, primary=None):
        """The 8x8 indices an entry draws, flips applied. Primary tiles (< 512) read from `primary` (a ts.Tileset)."""
        idx = e & 0x3FF
        if idx < 512:
            t = primary.tiles[idx] if primary and idx < len(primary.tiles) else (0,) * 64
        else:
            t = self.tiles[idx - 512] if idx - 512 < len(self.tiles) else (0,) * 64
        hf, vf = e & H, e & V
        return tuple(t[(7 - y if vf else y) * 8 + (7 - x if hf else x)] for y in range(8) for x in range(8))

    # ---- palettes
    def set_colour(self, pal, idx, rgb):
        if self.pals[pal][idx] != tuple(rgb):
            self.pals[pal][idx] = tuple(rgb)
            self.pal_dirty.add(pal)

    def add_lights(self, pal, idxs):
        cur = list(self.pla.get(pal, []))
        for i in idxs:
            if i not in cur:
                cur.append(i)
        if cur != self.pla.get(pal):
            self.pla[pal] = cur
            self.pla_dirty.add(pal)

    # ---- write
    def write(self):
        n = max([j for j in self.used()] + [len(self.tiles) - 1]) + 1
        rows = (n + self.cols - 1) // self.cols
        im = Image.new("P", (self.cols * 8, max(rows * 8, self.im.height)), 0)
        im.putpalette(self.im.getpalette())
        px = im.load()
        for j, t in enumerate(self.tiles):
            ox, oy = (j % self.cols) * 8, (j // self.cols) * 8
            if oy >= im.height:
                break
            for y in range(8):
                for x in range(8):
                    px[ox + x, oy + y] = t[y * 8 + x]
        im.save(self.png, bits=4) if len(self.im.getpalette()) <= 48 else im.save(self.png)
        open(self.meta_p, "wb").write(b"".join(struct.pack("<8H", *m) for m in self.metas))
        open(self.attr_p, "wb").write(struct.pack(f"<{len(self.attrs)}H", *self.attrs))
        for p in self.pal_dirty:
            with open(os.path.join(self.dir, "palettes", f"{p:02d}.pal"), "w", newline="") as f:
                f.write("JASC-PAL\r\n0100\r\n16\r\n" + "".join("%d %d %d\r\n" % c for c in self.pals[p]))
        for p in self.pla_dirty:
            with open(os.path.join(self.dir, "palettes", f"{p:02d}.pla"), "w") as f:
                f.write("# lights (street_lamps/install.py and earlier)\n" + "".join(f"{i}\n" for i in self.pla[p]))


def _anim_ok(j, anim):
    return not any(a <= j <= b for a, b in anim)


def merge_duplicates(ed, primary=None, anim=(), primary_anim=()):
    """Repoint metatile entries from duplicate tiles (any flip) to one copy, and from tiles identical to a primary
    tile to that primary tile. Animated slots are never touched. Returns the number of tile slots freed."""
    used = sorted(ed.used())
    canon = {}
    target = {}                                          # local tile -> (global id, flip bits)
    if primary is not None:
        for j, t in enumerate(primary.tiles):
            if not _anim_ok(j, primary_anim):
                continue
            for tt, fb in flips(t):
                canon.setdefault(tt, (j, fb))
    for j in used:
        if j >= len(ed.tiles) or not _anim_ok(j, anim):
            continue
        t = ed.tiles[j]
        if t in canon:
            target[j] = canon[t]
        else:
            for tt, fb in flips(t):
                canon.setdefault(tt, (512 + j, fb))
    for m in ed.metas:
        for k, e in enumerate(m):
            i = e & 0x3FF
            if i >= 512 and (i - 512) in target:
                g, fb = target[i - 512]
                m[k] = g | ((e & (H | V)) ^ fb) | (e & 0xF000)
    return len(target)


def free_blocks(ed, ids):
    """Blank whole metatiles (their tiles become free if nothing else draws them)."""
    for mid in ids:
        ed.metas[mid - 512] = [0] * 8
