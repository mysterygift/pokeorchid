"""Shared readers for the Z2 art repairs: a primary/secondary pair as the game sees it (palettes 0-5 primary, 6-12
secondary), map crops, packing of 16x16 RGB art back into 8x8 tiles with one palette each, and the free-slot count.
Reads only; nothing here writes into data/."""
import json, os, struct
import numpy as np
from PIL import Image

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", "..", "..", ".."))
TS = os.path.join(ROOT, "data", "tilesets")


def load_pal(path):
    v = open(path).read().split()
    return [tuple(int(x) for x in v[3 + i * 3:6 + i * 3]) for i in range(16)]


class Set:
    def __init__(self, kind, folder, tiles_from=None):
        d = os.path.join(TS, kind, folder)
        td = os.path.join(TS, kind, tiles_from or folder)
        im = Image.open(os.path.join(td, "tiles.png")); assert im.mode == "P"
        a = np.array(im) & 15
        self.cols = im.size[0] // 8
        self.tiles = [a[y:y + 8, x:x + 8].copy() for y in range(0, a.shape[0], 8) for x in range(0, a.shape[1], 8)]
        self.pals = [load_pal(os.path.join(d, "palettes", "%02d.pal" % i)) for i in range(16)]
        raw = open(os.path.join(td, "metatiles.bin"), "rb").read()
        self.metas = [list(struct.unpack_from("<8H", raw, i)) for i in range(0, len(raw), 16)]
        ar = open(os.path.join(td, "metatile_attributes.bin"), "rb").read()
        self.attrs = list(struct.unpack("<%dH" % (len(ar) // 2), ar))


class Pair:
    def __init__(self, pri, sec):
        self.p, self.s = pri, sec

    def tile(self, n):
        if n < 512:
            return self.p.tiles[n] if n < len(self.p.tiles) else np.zeros((8, 8), int)
        n -= 512
        return self.s.tiles[n] if n < len(self.s.tiles) else np.zeros((8, 8), int)

    def pal(self, p):
        return self.p.pals[p] if p < 6 else self.s.pals[p]

    def meta(self, n):
        return self.p.metas[n] if n < 512 else self.s.metas[n - 512]

    def entry(self, e):
        t = self.tile(e & 1023)
        if e >> 10 & 1: t = t[:, ::-1]
        if e >> 11 & 1: t = t[::-1]
        return t, e >> 12

    def render(self, n, layers=(0, 1), m=None):
        """16x16x3 RGB of metatile n (or entries m); layer 0 opaque, layer 1 over it"""
        m = m or self.meta(n)
        out = np.zeros((16, 16, 3), np.uint8)
        for li in layers:
            for q in range(4):
                t, p = self.entry(m[li * 4 + q])
                pal = self.pal(p)
                y0, x0 = q // 2 * 8, q % 2 * 8
                for y in range(8):
                    for x in range(8):
                        if t[y, x] or li == 0 and layers[0] == 0:
                            out[y0 + y, x0 + x] = pal[t[y, x]] if (t[y, x] or li == 0) else out[y0 + y, x0 + x]
        return out


def layout(lid):
    for l in json.load(open(os.path.join(ROOT, "data/layouts/layouts.json")))["layouts"]:
        if l.get("id") == lid:
            raw = open(os.path.join(ROOT, l["blockdata_filepath"]), "rb").read()
            g = np.array(struct.unpack("<%dH" % (len(raw) // 2), raw)).reshape(l["height"], l["width"])
            return g & 0x3FF, l
    raise KeyError(lid)


def render_map(pair, grid, x0=0, y0=0, x1=None, y1=None, override=None):
    """RGB image of grid[y0:y1, x0:x1]; override: {metatile id: 16x16x3} drawn instead"""
    x1 = grid.shape[1] if x1 is None else x1; y1 = grid.shape[0] if y1 is None else y1
    img = np.zeros(((y1 - y0) * 16, (x1 - x0) * 16, 3), np.uint8)
    cache = {}
    for y in range(y0, y1):
        for x in range(x0, x1):
            n = int(grid[y, x])
            if override and n in override:
                r = override[n]
            else:
                r = cache.get(n)
                if r is None:
                    r = cache[n] = pair.render(n)
            img[(y - y0) * 16:(y - y0 + 1) * 16, (x - x0) * 16:(x - x0 + 1) * 16] = r
    return Image.fromarray(img)


def used_tiles(sec):
    return {e & 1023 for m in sec.metas for e in m if e & 1023 >= 512}


def free_slots(sec):
    """secondary tile slots (0-495) that no metatile references"""
    used = used_tiles(sec)
    return [i for i in range(496) if 512 + i not in used]


def variants(t):
    t = np.asarray(t)
    return [(t, 0), (t[:, ::-1], 1), (t[::-1], 2), (t[::-1, ::-1], 3)]


def pack(art_rgb, pair, pals, transparent=None):
    """Fit each 8x8 quadrant of a 16x16 RGB (or RGBA with alpha 0 = index 0) to one palette from pals.
    Returns (indexed quadrants [(8x8 idx, pal)], clashes). A clash is a quadrant no single palette covers."""
    out, clashes = [], 0
    for q in range(4):
        y0, x0 = q // 2 * 8, q % 2 * 8
        blk = art_rgb[y0:y0 + 8, x0:x0 + 8]
        best = None
        for p in pals:
            pal = pair.pal(p)
            idx = np.zeros((8, 8), int); bad = 0
            for y in range(8):
                for x in range(8):
                    px = blk[y, x]
                    if blk.shape[2] == 4 and px[3] == 0:
                        idx[y, x] = 0; continue
                    c = tuple(int(v) for v in px[:3])
                    if c in pal[1:]:
                        idx[y, x] = pal.index(c, 1)
                    elif blk.shape[2] == 3 and c == pal[0]:
                        idx[y, x] = 0          # opaque bottom-layer index 0 draws the palette's colour 0
                    else:
                        bad += 1
            if best is None or bad < best[0]:
                best = (bad, idx, p)
        if best[0]:
            clashes += 1
        out.append((best[1], best[2]))
    return out, clashes


def find_tile(idx, sets_tiles, base=0):
    """slot of an existing tile equal to idx under some flip, or None. sets_tiles: list of 8x8 arrays"""
    for i, t in enumerate(sets_tiles):
        for v, f in variants(t):
            if np.array_equal(v, idx):
                return base + i, f
    return None


def count_new(quads, pair):
    """unique 8x8 tiles in quads not already in the pair (flips merged), as a list"""
    have = {}
    for base, tiles in ((0, pair.p.tiles), (512, pair.s.tiles)):
        for i, t in enumerate(tiles):
            for v, f in variants(t):
                have.setdefault(v.tobytes(), base + i)
    new = {}
    for idx, p in quads:
        idx = np.asarray(idx, dtype=np.int64)
        if any(v.astype(np.int64).tobytes() in have or v.astype(np.int64).tobytes() in new for v, _ in variants(idx)):
            continue
        new[idx.tobytes()] = idx
    return list(new.values())


def sheet(title, sub, rows, scale=3, names=("NOW", "V1", "V2")):
    """rows: [(caption, [image per name], [note per name or ''])] -> labelled now | V1 | V2 sheet"""
    from PIL import ImageDraw, ImageFont
    font = lambda n: ImageFont.load_default(size=n)
    gap = 18
    W = max(sum(i.width * scale for i in r[1]) + gap * (len(r[1]) + 1) for r in rows)
    W = max(W, 900)
    H = 70 + sum(max(i.height for i in r[1]) * scale + 60 for r in rows)
    out = Image.new("RGB", (W, H), (32, 32, 44)); d = ImageDraw.Draw(out)
    d.text((gap, 10), title, fill=(232, 232, 232), font=font(22))
    d.text((gap, 40), sub, fill=(160, 160, 176), font=font(13))
    y = 70
    for row in rows:
        cap, ims, notes = row[:3]
        x = gap
        for nm, im, note in zip(row[3] if len(row) > 3 else names, ims, notes):
            d.text((x, y), (cap + "  " if cap else "") + nm, fill=(248, 216, 120), font=font(14))
            if note:
                d.text((x, y + 17), note, fill=(200, 200, 210), font=font(12))
            out.paste(im.convert("RGB").resize((im.width * scale, im.height * scale), Image.NEAREST), (x, y + 36))
            x += im.width * scale + gap
        y += max(i.height for i in ims) * scale + 60
    return out
