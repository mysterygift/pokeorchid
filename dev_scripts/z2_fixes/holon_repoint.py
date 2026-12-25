#!/usr/bin/env python3
"""Z2 repair: gTileset_Holon's metatiles draw some of General's tiles, and General has since moved
or recycled those slots (cecdc2209e, a07d65aad6). Repoint every such entry at the slot (and flip)
where the same 8x8 tile lives in General now. Holon was drawn against General at aefdf200f4.

    python holon_repoint.py           # report
    python holon_repoint.py --write
"""
import io, struct, subprocess, sys, os
from PIL import Image

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
BASE = "aefdf200f4"
GEN = "data/tilesets/primary/general/tiles.png"
HOL = "data/tilesets/secondary/holon/metatiles.bin"
HOLT = "data/tilesets/secondary/holon/tiles.png"


def tiles(png_bytes):
    im = Image.open(io.BytesIO(png_bytes)); px = im.load(); w, h = im.size
    return [tuple(tuple(px[tx * 8 + x, ty * 8 + y] & 15 for x in range(8)) for y in range(8))
            for ty in range(h // 8) for tx in range(w // 8)]


def flips(t):
    h = tuple(r[::-1] for r in t); v = t[::-1]; hv = tuple(r[::-1] for r in v)
    return {0: t, 1: h, 2: v, 3: hv}


def main():
    old = tiles(subprocess.run(["git", "-C", ROOT, "show", "%s:%s" % (BASE, GEN)], capture_output=True, check=True).stdout)
    now = tiles(open(os.path.join(ROOT, GEN), "rb").read())
    where = {}
    for i, t in enumerate(now):
        for f, ft in flips(t).items():
            where.setdefault(ft, (i, f))
    raw = bytearray(open(os.path.join(ROOT, HOL), "rb").read())
    im = Image.open(os.path.join(ROOT, HOLT)); px = im.load(); cols = im.size[0] // 8
    own = tiles(open(os.path.join(ROOT, HOLT), "rb").read())
    refd = {struct.unpack_from("<H", raw, k)[0] & 1023 for k in range(0, len(raw), 2)}
    free = [i for i, t in enumerate(own) if i < 496 and not any(any(r) for r in t) and 512 + i not in refd and i]
    added = {}
    fixed = missing = 0
    for k in range(0, len(raw), 2):
        e = struct.unpack_from("<H", raw, k)[0]
        t = e & 1023
        if t >= 512 or t >= len(old) or old[t] == now[t] or not any(any(r) for r in old[t]):
            continue
        hit = where.get(old[t])
        if hit is None:
            if t not in added:
                slot = free.pop(0); added[t] = slot
                for y in range(8):
                    for x in range(8):
                        px[slot % cols * 8 + x, slot // cols * 8 + y] = old[t][y][x]
            i, f = 512 + added[t], 0
        else:
            i, f = hit                               # now[i] flipped by f == old[t]
        fl = ((e >> 10) & 3) ^ f
        struct.pack_into("<H", raw, k, (e & 0xF000) | (fl << 10) | i)
        fixed += 1
    print("repointed %d entries; copied tiles %s" % (fixed, added))
    if "--write" in sys.argv:
        open(os.path.join(ROOT, HOL), "wb").write(raw)
        im.save(os.path.join(ROOT, HOLT))


if __name__ == "__main__":
    main()
