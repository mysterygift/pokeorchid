"""Install G9's office: Silph Co. Ube 3F (option B after the detail pass, inside_v2.floor_3f_b2) and 2F's stair up, from the
code that drew the approved sheets. Close Porymap first.

  gTileset_SilphCoTiksi   its metatiles gain the new pieces (window, chart, orders, tea, boxes, cable drums): each cell is
                          the office's own block with the piece over it in the top layer (or flattened into the bottom
                          layer where one palette can't hold both). Their tiles go into free slots of the Lab's
                          tiles.png, which gTileset_Lab, gTileset_HolonLab and gTileset_SilphCoTiksi all draw from: a slot
                          is free only if none of the three uses it. Palettes are the Lab's, untouched.
  layouts                 UbeCity_SilphCo_3F (new), UbeCity_SilphCo_2F (stair up at x 1-3, shelves one cell east)

Don't rerun dev_scripts/tiksi/ube.py --install silph afterwards: it rebuilds the set's metatiles from the Lab's and would
drop these pieces (it refuses anyway, as 2F's map has changed since it wrote it).

    .venv/bin/python -B dev_scripts/g9_silph_office/install.py           write
    .venv/bin/python -B dev_scripts/g9_silph_office/install.py --check   render back from the files and compare
"""
import os
import struct
import sys
from collections import Counter

HERE = os.path.dirname(os.path.abspath(__file__))
G3 = os.path.join(HERE, "..", "g3_city_hall")
sys.path.insert(0, G3)
sys.path.insert(0, HERE)            # first, so `inside` is G9's
from PIL import Image  # noqa: E402

import tsfiles as T  # noqa: E402
import common as C  # noqa: E402

LAB = "data/tilesets/secondary/lab"
HOLON = "data/tilesets/secondary/holon_lab"
SIL = "data/tilesets/secondary/silph_co_tiksi"
BLOCK = 0x0400
CAND = (7, 8, 6, 9, 10, 11, 12, 0, 1, 2, 3, 4, 5)
STAIR_WARP_3F = (13, 1)             # the stair down, as on 2F
STAIR_WARP_2F = (2, 1)              # the new stair up
SHELF_FROM = [(x, y) for x in range(1, 5) for y in (1, 2)]
# the set, 2F and the Lab's tiles as they were before this install, so a rerun starts from the same place
REF = os.path.join(HERE, "ref")


def ref_metas():
    raw = open(os.path.join(REF, "silph_metatiles.bin"), "rb").read()
    return [tuple(struct.unpack("<8H", raw[i:i + 16])) for i in range(0, len(raw), 16)]


def ref_attrs():
    raw = open(os.path.join(REF, "silph_metatile_attributes.bin"), "rb").read()
    return list(struct.unpack("<%dH" % (len(raw) // 2), raw))


def ref_2f(w, h):
    return list(struct.unpack("<%dH" % (w * h), open(os.path.join(REF, "UbeCity_SilphCo_2F.bin"), "rb").read()[:w * h * 2]))


def ref_lab_tiles():
    im = Image.open(os.path.join(REF, "lab_tiles.png"))
    px = im.load()
    return [tuple(px[i % 16 * 8 + x, i // 16 * 8 + y] & 15 for y in range(8) for x in range(8))
            for i in range(im.width // 8 * (im.height // 8))]


def record():
    """Build 3F as inside_v2 does, recording each cell's own block; fit the piece layer as the sheets did."""
    orig = C.Room._place

    def _place(self, cell, x, y, piece, src=None, mid=None):
        if not hasattr(self, "cells_at"):
            self.cells_at, self.people = {}, []
        if not piece:
            self.cells_at[(int(x), int(y))] = (src, mid)
        return orig(self, cell, x, y, piece, src, mid)
    C.Room._place = _place
    orig_npc = C.Room.npc

    def npc(self, name, x, y, d="S"):
        self.people.append((name, x, y, d))
        return orig_npc(self, name, x, y, d)
    C.Room.npc = npc
    import inside_v2 as V2
    r = V2.floor_3f_b2()
    ts = C.tset(V2.SIL)
    pals = [[c for c in ts.pals[p][1:] if c != (0, 0, 0)] for p in range(6, 11)]
    r.layer, n = C.fit_tiles(r.layer, pals, keep_prim=ts.pals[:6])
    return r, ts, V2


def usual_bits():
    """each Silph block's most common collision and elevation on the floors already built"""
    use = {}
    for name in ("UbeCity_SilphCo_1F", "UbeCity_SilphCo_2F"):
        m, L, w, h, raw, b = T.layout_of(name)
        if name.endswith("2F"):
            raw = ref_2f(w, h)
        for v in raw:
            use.setdefault(v & 0x3FF, Counter())[v >> 10] += 1
    return {k: c.most_common(1)[0][0] << 10 for k, c in use.items()}


def used_slots():
    out = set()
    for ms in (T.read_metas(LAB), T.read_metas(HOLON), ref_metas()):
        for m in ms:
            for e in m:
                if e & 0x3FF >= 512:
                    out.add((e & 0x3FF) - 512)
    return out


def quads(im16):
    return [tuple(im16.crop(((q & 1) * 8, (q >> 1) * 8, (q & 1) * 8 + 8, (q >> 1) * 8 + 8)).getdata()) for q in range(4)]


def quantise(rgba, pal):
    out = []
    for c in rgba:
        if c[3] == 0:
            out.append(0)
            continue
        try:
            out.append(pal.index(c[:3], 1))
        except ValueError:
            return None
    return tuple(out)


def entry_rgba(ts, e, opaque=False):
    t = ts.tile(e & 0x3FF)
    im = Image.new("RGBA", (8, 8), (0, 0, 0, 0))
    if t is None:
        return im
    px = im.load()
    hf, vf, pal = e >> 10 & 1, e >> 11 & 1, e >> 12
    for y in range(8):
        for x in range(8):
            c = t[7 - y if vf else y][7 - x if hf else x]
            if c or opaque:
                px[x, y] = ts.pals[pal][c] + (255,)
    return im


class Tiles:
    """the Lab's 512 tile slots, with new tiles going into slots none of the three sets uses (below 496)"""

    def __init__(self):
        self.tiles = ref_lab_tiles()
        self.used = used_slots()
        self.free = [i for i in range(1, 496) if i not in self.used]
        self.index = {}
        for i in sorted(self.used | {0}):
            for v, fb in zip(T.flips(self.tiles[i]), T.FLIPBITS):
                self.index.setdefault(v, (i, fb))
        self.new = {}

    def get(self, t):
        if t in self.index:
            i, fb = self.index[t]
            return 512 + i | fb
        i = self.free.pop(0)
        self.tiles[i] = t
        self.new[i] = t
        for v, fb in zip(T.flips(t), T.FLIPBITS):
            self.index.setdefault(v, (i, fb))
        return 512 + i


def build():
    r, ts, V2 = record()
    metas, attrs = ref_metas(), ref_attrs()
    first_new = len(metas)
    tiles = Tiles()
    bits = usual_bits()
    cache, stats = {}, Counter()
    w, h = r.w, r.h
    grid = []
    for y in range(h):
        for x in range(w):
            src, mid = r.cells_at[(x, y)]
            assert src == V2.SIL, (x, y, src)
            van = metas[mid - 512] if mid >= 512 else ts.p.metas[mid]
            pq = quads(r.layer.crop((x * 16, y * 16, x * 16 + 16, y * 16 + 16)))
            npx = sum(1 for q in pq for c in q if c[3])
            cb = bits.get(mid, BLOCK)
            if not npx:
                grid.append(mid | cb)
                continue
            low, high = list(van[:4]), list(van[4:])
            for q in range(4):
                if all(c[3] == 0 for c in pq[q]):
                    continue
                top = Image.new("RGBA", (8, 8), (0, 0, 0, 0))
                if van[4 + q] & 0x3FF:
                    top.paste(entry_rgba(ts, van[4 + q]), (0, 0))
                pim = Image.new("RGBA", (8, 8))
                pim.putdata(list(pq[q]))
                top.alpha_composite(pim)
                done = False
                for n in CAND:
                    t = quantise(list(top.getdata()), ts.pals[n])
                    if t is not None:
                        high[q] = tiles.get(t) | n << 12
                        stats["top"] += 1
                        done = True
                        break
                if done:
                    continue
                flat = entry_rgba(ts, van[q], opaque=True)
                flat.alpha_composite(top)
                for n in CAND:
                    t = quantise(list(flat.getdata()), ts.pals[n])
                    if t is not None:
                        low[q], high[q] = tiles.get(t) | n << 12, 0
                        stats["flattened"] += 1
                        done = True
                        break
                assert done, ("no palette holds", x, y, q)
            key = (tuple(low + high), attrs[mid - 512] if mid >= 512 else 0)
            if key not in cache:
                metas.append(key[0])
                attrs.append(key[1])
                cache[key] = 512 + len(metas) - 1
            # pieces on the floor (boxes, drums) stand in the way; on the walls and desks the block already does
            if npx > 40:
                cb = BLOCK
            grid.append(cache[key] | cb)
    gx, gy = STAIR_WARP_3F
    grid[gy * w + gx] &= 0x3FF          # the stair's warp cell: walkable, elevation 0, as on 2F
    return dict(r=r, ts=ts, V2=V2, metas=metas, attrs=attrs, first_new=first_new, tiles=tiles, grid=grid, stats=stats)


def floor_2f():
    """2F's map with the stair up at x 1-3 (the same blocks as its stair down) and the two shelves one cell east"""
    import inside as V1
    m, L, w, h, raw, border = T.layout_of("UbeCity_SilphCo_2F")
    raw = ref_2f(w, h)
    g = list(raw)
    stair = {(12 + i, j): raw[j * w + 12 + i] for j in range(3) for i in range(3)}
    shelf = {(1 + i, 1 + j): raw[(1 + j) * w + 1 + i] for j in range(2) for i in range(4)}
    for (x, y), v in shelf.items():
        g[y * w + x + 3] = v
    for (x, y), v in stair.items():
        g[y * w + x - 11] = v
    assert all((g[j * w + i + 1] & 0x3FF) == V1.STAIRS[j][i] for j in range(3) for i in range(3))
    assert all((g[(1 + j) * w + 4 + i] & 0x3FF) == V1.SHELF[j][i % 2] for j in range(2) for i in range(4))
    return L, w, h, g, border


def install():
    b = build()
    t = b["tiles"]
    # the Lab's tiles.png, with the new tiles in their slots; its palette and every other pixel as they were
    im = Image.open(os.path.join(REF, "lab_tiles.png"))
    pal = im.getpalette()
    px = im.load()
    for i, tile in t.new.items():
        for j in range(8):
            for k in range(8):
                px[i % 16 * 8 + k, i // 16 * 8 + j] = tile[j * 8 + k]
    im.putpalette(pal)
    im.save(T.p(LAB, "tiles.png"), bits=4)
    open(T.p(SIL, "metatiles.bin"), "wb").write(b"".join(struct.pack("<8H", *m) for m in b["metas"]))
    open(T.p(SIL, "metatile_attributes.bin"), "wb").write(struct.pack("<%dH" % len(b["attrs"]), *b["attrs"]))
    # the new pieces under the people (an index-512 list of the set's own blocks; the older ones as they were)
    T.cover_people(b["metas"], b["attrs"], [(b["r"].w, b["r"].h, b["grid"])], first=b["first_new"] - 0)
    open(T.p(SIL, "metatile_attributes.bin"), "wb").write(struct.pack("<%dH" % len(b["attrs"]), *b["attrs"]))
    T.write_layout_bin("UbeCity_SilphCo_3F", b["r"].w, b["r"].h, b["grid"], [0x201] * 4)
    L, w, h, g, border = floor_2f()
    open(T.p(L["blockdata_filepath"]), "wb").write(struct.pack("<%dH" % (w * h), *g))
    print("new tiles %d (free slots left %d), new blocks %d (set now %d of 512), quadrants %s" % (
        len(t.new), len(t.free), len(b["metas"]) - b["first_new"], len(b["metas"]), dict(b["stats"])))
    return b


def check():
    """render 3F back from the installed files and compare with the approved sheet's floor"""
    import importlib
    m, L, w, h, raw, border = T.layout_of("UbeCity_SilphCo_3F")
    C._SETS.clear()
    ts = C.Tilesets("gTileset_Building", "gTileset_SilphCoTiksi")
    out = Image.new("RGBA", (w * 16, h * 16))
    for y in range(h):
        for x in range(w):
            out.alpha_composite(ts.metatile(raw[y * w + x] & 0x3FF), (x * 16, y * 16))
    import inside_v2 as V2
    importlib.reload(V2)
    want = V2.floor_3f_b2().im
    diff = sum(1 for a, c in zip(out.getdata(), want.convert("RGBA").getdata()) if a[:3] != c[:3])
    os.makedirs(os.path.join(HERE, "mockups", "installed"), exist_ok=True)
    out.save(os.path.join(HERE, "mockups", "installed", "UbeCity_SilphCo_3F.png"))
    print("UbeCity_SilphCo_3F pixels differing from the sheet's floor:", diff)
    m2, L2, w2, h2, raw2, b2 = T.layout_of("UbeCity_SilphCo_2F")
    o2 = Image.new("RGBA", (w2 * 16, h2 * 16))
    for y in range(h2):
        for x in range(w2):
            o2.alpha_composite(ts.metatile(raw2[y * w2 + x] & 0x3FF), (x * 16, y * 16))
    o2.save(os.path.join(HERE, "mockups", "installed", "UbeCity_SilphCo_2F.png"))
    return diff


if __name__ == "__main__":
    if "--check" in sys.argv:
        check()
    else:
        install()
