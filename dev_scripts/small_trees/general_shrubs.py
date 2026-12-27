"""The supplied sheet's three one-tile shrubs, in General itself (bushes.py only put one in six secondaries).

General had no blank tiles, so they take the art of blocks no map uses: the open secret-base vines and caves
(no Orchid map on General has a secret base) and the Contest door. Those blocks become copies of their closed
versions; the Contest door goes blank. General_Snow gets the sheet's snowy shrubs in the same slots.

  0x0F2 round bush, 0x0F3 shrub with a trunk, 0x0F5 domed bush (the one the secondaries carry)

Usage: general_shrubs.py [--write]      one-shot
"""
import os, struct, sys
import install as I

SHRUBS = {0x0F2: ("round", 48, 160), 0x0F3: ("trunk", 80, 160), 0x0F5: ("dome", 48, 896)}
SNOW_DY = {"round": 224, "trunk": 224}
SLOTS = {"round": [0x2E, 0x2F, 0x3E, 0x3F], "trunk": [0x17B, 0x18B], "dome": [0x100, 0x101]}
CLOSED = {0x36: 0x26, 0x37: 0x27, 0x1A1: 0x1A0, 0x1A9: 0x1A8, 0x1B1: 0x1B0}
COVERED = 1 << 12


def art(name, x0, y0, snow):
    cmap = I.SNOW if snow else I.GREEN
    if snow:
        if name == "dome":
            x0 += 64
        else:
            y0 += SNOW_DY[name]
    a = I.sheet1x()[y0:y0 + 16, x0:x0 + 16]
    near = lambda c: cmap[c] if c in cmap else cmap[min(cmap, key=lambda k: sum((p - q) ** 2 for p, q in zip(k, c)))]
    return [[near(tuple(int(c) for c in p[:3])) if p[3] else 0 for p in row] for row in a]


def cut(spr, x, y):
    return [r[x:x + 8] for r in spr[y:y + 8]]


def main(write):
    for d, snow in (("general", False), ("general_snow", True)):
        p = os.path.join(I.ROOT, "data/tilesets/primary", d, "tiles.png")
        img, tiles = I.read_tiles(p), {}
        for name, x0, y0 in SHRUBS.values():
            s, sl = art(name, x0, y0, snow), SLOTS[name]
            if len(sl) == 4:
                parts = [cut(s, 0, 0), cut(s, 8, 0), cut(s, 0, 8), cut(s, 8, 8)]
            else:
                odd = sum(p != q for r in s for p, q in zip(r[:8], r[:7:-1]))   # the trunk's shadow is a pixel off
                assert odd <= 2, "%s is not symmetric (%d)" % (name, odd)
                parts = [cut(s, 0, 0), cut(s, 0, 8)]
            tiles.update(zip(sl, parts))
        if write:
            I.put_tiles(img, tiles).save(p)
    d = os.path.join(I.ROOT, "data/tilesets/primary/general")
    m, a = I.read_blocks(d)
    for o, c in CLOSED.items():
        m[o * 8:o * 8 + 8] = m[c * 8:c * 8 + 8]
    m[0x1DB * 8:0x1DB * 8 + 8] = [0] * 8
    for n, (name, _, _) in SHRUBS.items():
        assert not any(m[n * 8:n * 8 + 8]), hex(n)
        s = SLOTS[name]
        top = [I.E(t) for t in s] if len(s) == 4 else [I.E(s[0]), I.E(s[0], 1), I.E(s[1]), I.E(s[1], 1)]
        m[n * 8:n * 8 + 8] = m[8:12] + top
        a[n] = (a[0x0E] & 0x0FFF) | COVERED
    if write:
        open(d + "/metatiles.bin", "wb").write(struct.pack("<%dH" % len(m), *m))
        open(d + "/metatile_attributes.bin", "wb").write(struct.pack("<%dH" % len(a), *a))


main("--write" in sys.argv)
