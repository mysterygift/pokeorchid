"""A working copy of gTileset_TanobyChamber held in memory, so each option can add tiles, palettes and metatiles,
render maps from real metatile entries, and be counted. Nothing is written back to data/.

A metatile here is (8 entries, attribute), exactly as in metatiles.bin / metatile_attributes.bin:
entry = tile | hflip << 10 | vflip << 11 | palette << 12, bottom layer first; attribute = behaviour | layer type << 12.
"""
import copy
import os
import struct

from PIL import Image

import render as R

COVERED, NORMAL = 1, 0


def flips(t):
    """the four flips of an 8x8 tile, as tuples, with their (h, v) flags"""
    t = tuple(tuple(r) for r in t)
    h = tuple(tuple(reversed(r)) for r in t)
    return {(0, 0): t, (1, 0): h, (0, 1): tuple(reversed(t)), (1, 1): tuple(reversed(h))}


def ent(tile, pal, h=0, v=0):
    return tile | h << 10 | v << 11 | pal << 12


def e_tile(e):
    return e & 0x3FF


def e_pal(e):
    return e >> 12


def repal(e, pal):
    return (e & 0x0FFF) | pal << 12


class Kit:
    def __init__(self):
        ts = R.Tilesets("gTileset_General", "gTileset_TanobyChamber", rev=R.BASE_REV)
        self.ptiles = ts.ptiles
        self.stiles = [tuple(tuple(r) for r in t) for t in ts.stiles]
        self.ppals, self.spals = ts.ppals, [list(p) for p in ts.spals]
        self.pmeta = ts.pmeta
        self.metas = [list(m) for m in ts.smeta]          # secondary, id 0x200 + i
        self.attrs = list(ts.sattr)
        self.base_metas = len(self.metas)
        self.base_tiles = len(self.stiles)
        self.used_base_tiles = {e_tile(e) - 512 for m in self.metas for e in m if e_tile(e) >= 512}
        self.free_slots = [i for i in range(self.base_tiles) if i not in self.used_base_tiles and i]
        self.new_tiles = []                                 # slots written
        # metatiles no map can need: not placed in any of the 13 layouts that use this tileset, nor set by a script.
        # Only taken when the 512 ids run out (as an install would have to: overwrite unused Cave copies in place)
        self.keep = placed_metatiles()
        # only Cave's own copies (the first 414), highest first, never the Delta's additions after them
        cave = len(R.git_bytes("data/tilesets/secondary/cave/metatiles.bin")) // 16
        self.reclaimable = [m - 512 for m in range(512 + cave - 1, 511, -1) if m not in self.keep]
        self.reclaimed_metas, self.reclaimed_tiles = [], []
        self.new_pals = {}                                  # slot -> colours
        self._index = {}
        for i, t in enumerate(self.stiles):
            if i in self.used_base_tiles:
                for (h, v), f in flips(t).items():
                    self._index.setdefault(f, (512 + i, h, v))

    # ---- palettes
    @property
    def pals(self):
        return self.ppals[:6] + self.spals[6:13] + self.ppals[13:]

    def set_pal(self, slot, colours):
        cols = list(colours) + [(0, 0, 0)] * (16 - len(colours))
        self.spals[slot] = cols
        self.new_pals[slot] = cols

    # ---- tiles
    def tile(self, t):
        return self.ptiles[t] if t < 512 else self.stiles[t - 512]

    def add_tile(self, px):
        """px: 8x8 palette indices. Returns (tile id, h, v), reusing any tile already there under a flip."""
        key = tuple(tuple(r) for r in px)
        if key in self._index:
            return self._index[key]
        if self.free_slots:
            slot = self.free_slots.pop(0)
            self.stiles[slot] = key
        elif len(self.stiles) < 512:
            slot = len(self.stiles)
            self.stiles.append(key)
        else:
            slot = self.reclaim_tile()
            self.stiles[slot] = key
        self.new_tiles.append(slot)
        for (h, v), f in flips(key).items():
            self._index.setdefault(f, (512 + slot, h, v))
        return self._index[key]

    def add_tile_entry(self, px, pal):
        t, h, v = self.add_tile(px)
        return ent(t, pal, h, v)

    def quad_px(self, e):
        """an entry's 8x8 indices with its flips applied"""
        t = self.tile(e_tile(e))
        if e & 0x400:
            t = [list(reversed(r)) for r in t]
        if e & 0x800:
            t = list(reversed(t))
        return [list(r) for r in t]

    # ---- metatiles
    def entries(self, mid):
        return self.pmeta[mid] if mid < 512 else self.metas[mid - 512]

    def attr(self, mid):
        return 0 if mid < 512 else self.attrs[mid - 512]

    def add_meta(self, entries, attr, reuse=True):
        entries = list(entries)
        if reuse:
            for i, (m, a) in enumerate(zip(self.metas, self.attrs)):
                if m == entries and a == attr:
                    if i in self.reclaimable:
                        self.reclaimable.remove(i)
                        self.keep.add(512 + i)
                    return 512 + i
        if len(self.metas) >= 512:
            i = self.reclaimable.pop(0)
            self.metas[i], self.attrs[i] = entries, attr
            self.reclaimed_metas.append(i)
            self.keep.add(512 + i)
            return 512 + i
        self.metas.append(entries)
        self.attrs.append(attr)
        return 512 + len(self.metas) - 1

    def reclaim_tile(self):
        """a tile slot that no kept metatile (placed, approved or new) draws"""
        live = set(self.keep) | set(self.new_metas())
        used = {e_tile(e) - 512 for m in live if m >= 512 for e in self.metas[m - 512] if e_tile(e) >= 512}
        for s in range(1, 512):
            if s not in used and s not in self.new_tiles:
                for f in list(self._index):
                    if self._index[f][0] == 512 + s:
                        del self._index[f]
                self.reclaimed_tiles.append(s)
                return s
        raise SystemExit("no tile slot left")

    def new_metas(self):
        return list(range(512 + self.base_metas, 512 + len(self.metas))) + [512 + i for i in self.reclaimed_metas]

    # ---- drawing
    def metatile_img(self, mid, layer=None):
        ents = self.entries(mid)
        pals = self.pals
        im = Image.new("RGBA" if layer is not None else "RGB", (16, 16), (0, 0, 0, 0) if layer is not None else (255, 0, 255))
        px = im.load()
        for L in (range(2) if layer is None else [layer]):
            for q in range(4):
                e = ents[L * 4 + q]
                t = self.quad_px(e)
                ox, oy = (q & 1) * 8, (q >> 1) * 8
                for y in range(8):
                    for x in range(8):
                        c = t[y][x]
                        if c == 0 and (L == 1 or layer is not None):
                            continue
                        col = pals[e_pal(e)][c]
                        px[ox + x, oy + y] = col + ((255,) if layer is not None else ())
        return im

    def render(self, w, h, cells):
        im = Image.new("RGB", (w * 16, h * 16))
        cache = {}
        for i, c in enumerate(cells):
            m = c & 0x3FF
            if m not in cache:
                cache[m] = self.metatile_img(m)
            im.paste(cache[m], ((i % w) * 16, (i // w) * 16))
        return im

    # ---- counting
    def count(self, maps):
        """maps: list of cell lists. Unique tiles (flips merged), palettes, clashes, new pieces and whether it fits."""
        placed = sorted({c & 0x3FF for cells in maps for c in cells})
        tiles, pals, clashes = set(), set(), 0
        allpals = self.pals
        for m in placed:
            ents = self.entries(m)
            for L in range(2):
                for q in range(4):
                    e = ents[L * 4 + q]
                    px = self.quad_px(e)
                    if L == 1 and not any(any(r) for r in px):
                        continue
                    t = e_tile(e)
                    key = min(flips(self.tile(t)).values())
                    tiles.add((key, t < 512))
                    pals.add(e_pal(e))
                    # clash: the colours this quadrant shows must all come from one palette
                    cols = {allpals[e_pal(e)][c] for r in px for c in r if c or L == 0}
                    if not any(cols <= set(p) for p in allpals):
                        clashes += 1
        new_t = [s for s in self.new_tiles]
        return dict(
            placed_metatiles=len(placed),
            unique_tiles=len(tiles),
            primary_tiles=sum(1 for k, p in tiles if p),
            palettes=sorted(pals),
            clashes=clashes,
            new_tiles=len(new_t),
            new_palettes=sorted(self.new_pals),
            new_metatiles=len(self.new_metas()),
            tiles_total=len(self.stiles),
            free_tile_slots_left=len(self.free_slots) + max(0, 512 - len(self.stiles)),
            metatiles_total=len(self.metas),
            unused_metatiles_overwritten=len(self.reclaimed_metas),
            unused_tile_slots_overwritten=len(self.reclaimed_tiles),
            fits_as_is=not self.reclaimed_metas and not self.reclaimed_tiles,
        )


def placed_metatiles():
    """every metatile the 13 layouts on gTileset_TanobyChamber place (and their borders), plus those scripts set"""
    import json
    L = json.loads(R.git_bytes("data/layouts/layouts.json", R.BASE_REV))["layouts"]
    out = {0x3A3, 0x3A6}                                     # the Delta's doors, set by setmetatile
    for l in L:
        if l and l.get("secondary_tileset") == "gTileset_TanobyChamber":
            for f in ("blockdata_filepath", "border_filepath"):
                b = R.git_bytes(l[f], R.BASE_REV)
                out |= {c & 0x3FF for c in struct.unpack("<%dH" % (len(b) // 2), b)}
    return out


def player(facing=0):
    """Brendan's walking frame (0 = facing down) as an RGBA 16x32 sprite"""
    im = Image.open(os.path.join(R.ROOT, "graphics/object_events/pics/people/brendan/walking.png"))
    pal = im.getpalette()
    src = im.crop((facing * 16, 0, facing * 16 + 16, 32))
    out = Image.new("RGBA", (16, 32), (0, 0, 0, 0))
    sp, op = src.load(), out.load()
    for y in range(32):
        for x in range(16):
            i = sp[x, y]
            if i:
                op[x, y] = tuple(pal[i * 3:i * 3 + 3]) + (255,)
    return out


def put_player(im, cx, cy, facing=0, covered_by=None):
    """stand the player on cell (cx, cy): feet on the cell, head in the cell above. covered_by: RGBA image of top-layer
    art that draws over sprites (NORMAL layer cells), pasted after the player."""
    p = player(facing)
    im.paste(p, (cx * 16, cy * 16 - 16), p)
    if covered_by is not None:
        im.paste(covered_by, (0, 0), covered_by)
    return im
