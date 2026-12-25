"""Copy metatiles between two secondaries that share a primary: their secondary tiles are added to the
target's tiles.png (reusing any tile already there, flips included), primary tile refs are kept as they
are, and the attributes come along. Palette numbers are kept, so the two tilesets must agree on the
palettes those metatiles use (check() says where they don't)."""
import os, struct
from PIL import Image

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))


class Sec:
    def __init__(self, folder):
        self.d = os.path.join(ROOT, "data/tilesets/secondary", folder)
        self.im = Image.open(os.path.join(self.d, "tiles.png")); self.im.load()
        self.cols = self.im.size[0] // 8
        raw = open(os.path.join(self.d, "metatiles.bin"), "rb").read()
        self.metas = [list(struct.unpack_from("<8H", raw, i)) for i in range(0, len(raw), 16)]
        a = open(os.path.join(self.d, "metatile_attributes.bin"), "rb").read()
        self.attrs = list(struct.unpack("<%dH" % (len(a) // 2), a))
        self.pals = [open(os.path.join(self.d, "palettes/%02d.pal" % i)).read().split()[3:51] for i in range(16)]

    def tile(self, i):
        px = self.im.load(); x0, y0 = i % self.cols * 8, i // self.cols * 8
        return tuple(tuple(px[x0 + x, y0 + y] & 15 for x in range(8)) for y in range(8))

    def ntiles(self):
        return self.cols * (self.im.size[1] // 8)

    def grow(self):
        """add a row of 8x8 blank tiles to the sheet; returns the new slots"""
        n0 = self.ntiles(); w, h = self.im.size
        big = Image.new("P", (w, h + 8), 0); big.putpalette(self.im.getpalette()); big.paste(self.im, (0, 0))
        self.im = big
        return [i for i in range(n0, self.ntiles()) if i < 496]

    def put(self, i, t):
        px = self.im.load(); x0, y0 = i % self.cols * 8, i // self.cols * 8
        for y in range(8):
            for x in range(8):
                px[x0 + x, y0 + y] = t[y][x]

    def save(self):
        self.im.save(os.path.join(self.d, "tiles.png"))
        open(os.path.join(self.d, "metatiles.bin"), "wb").write(b"".join(struct.pack("<8H", *m) for m in self.metas))
        open(os.path.join(self.d, "metatile_attributes.bin"), "wb").write(struct.pack("<%dH" % len(self.attrs), *self.attrs))


def variants(t):
    h = tuple(r[::-1] for r in t); v = t[::-1]; hv = tuple(r[::-1] for r in v)
    return ((t, 0), (h, 1), (v, 2), (hv, 3))


def copy(src, dst, ids):
    """Append src metatiles `ids` to dst; returns {src id: new dst id}."""
    used = {m[k] & 1023 for m in dst.metas for k in range(8)}
    have = {}
    for i in range(dst.ntiles()):
        for t, f in variants(dst.tile(i)):
            have.setdefault(t, (i, f))
    free = [i for i in range(1, min(dst.ntiles(), 496)) if 512 + i not in used and not any(any(r) for r in dst.tile(i))]
    out = {}
    for sid in ids:
        m = list(src.metas[sid - 512])
        for k, e in enumerate(m):
            t = e & 1023
            if t < 512:
                continue
            pix = src.tile(t - 512)
            if pix not in have:
                if not free:
                    free = dst.grow()
                    assert free, "no room below tile 496"
                slot = free.pop(0); dst.put(slot, pix)
                for vt, f in variants(pix):
                    have.setdefault(vt, (slot, f))
            i, f = have[pix]
            m[k] = (e & 0xF000) | ((((e >> 10) & 3) ^ f) << 10) | (512 + i)
        dst.metas.append(m); dst.attrs.append(src.attrs[sid - 512])
        out[sid] = 512 + len(dst.metas) - 1
    assert len(dst.metas) <= 512
    return out


def check(src, dst, ids):
    pals = sorted({e >> 12 for sid in ids for e in src.metas[sid - 512] if e & 1023})
    return {p: src.pals[p] == dst.pals[p] for p in pals if p >= 6}
