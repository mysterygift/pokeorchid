"""Long grass roots and the mangroves' middle row, left out when the trails were built.

- Long grass (0x015) needs Fortree's root block (0x208) under its south edge, as on Route 119. The root goes in the
  ground cell below; where a tip, lamp, log or sign stands there, it goes behind it. Above a road, the lowest row of
  grass itself becomes the root. Grass that runs into trees needs none.
- The mangrove is the Battle Garden's 3 x 3 willow; only its top and bottom rows were copied. The top row moves up
  a cell and the middle goes in its place.

Usage: restore_pieces.py [--write]      one-shot
"""
import json, os, struct, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "small_trees"))
import install as I

T = lambda n: os.path.join(I.ROOT, "data/tilesets/secondary", n)
MAPS = ["Plaza", "RiverbankTrail", "RainforestTrail", "GrasslandTrail", "RidgeTrail"]
LONG, EDGE = 3, 9            # MB_LONG_GRASS, MB_LONG_GRASS_SOUTH_EDGE
ROAD = {0x210}
TREES = {0xC6, 0xC7}


def main(write):
    img = I.read_tiles(T("night_safari") + "/tiles.png")
    m, a = I.read_blocks(T("night_safari"))
    gm, ga = I.read_blocks(os.path.join(I.ROOT, "data/tilesets/primary/general"))
    free_t = iter(n for n in range(1, 512) if not any(map(any, I.get_tile(img, n))))
    free_b = iter(n for n in range(0xB3, 512) if not any(m[n * 8:n * 8 + 8]))
    tiles, moved = {}, {}

    def bring(src, simg, e):
        t = e & 1023
        if t < 512:
            return e
        if (src, t) not in moved:
            moved[src, t] = next(free_t)
            tiles[moved[src, t]] = I.get_tile(simg, t - 512)
        return e & ~1023 | moved[src, t] + 512

    def block(entries, attr):
        n = next(free_b)
        m[n * 8:n * 8 + 8], a[n] = entries, attr
        return n + 512

    f, fimg = I.read_blocks(T("fortree")), I.read_tiles(T("fortree") + "/tiles.png")
    root_b = [bring("fortree", fimg, e) for e in f[0][8 * 8:8 * 8 + 4]]
    root = block(root_b + [0] * 4, f[1][8])
    assert f[1][8] & 0xFF == EDGE
    w, wimg = I.read_blocks(T("battle_garden")), I.read_tiles(T("battle_garden") + "/tiles.png")
    mid = [block(gm[0xA1 * 8:0xA1 * 8 + 4] + [bring("garden", wimg, e) for e in w[0][n * 8 + 4:n * 8 + 8]], w[1][n])
           for n in (0x47, 0x48, 0x49)]
    for n in (0x64, 0x65):      # solid canopy tiles were on the bottom layer, under the player's reflection in the water
        for q in range(4):
            if m[n * 8 + q] & 1023 >= 512:
                m[n * 8 + 4 + q], m[n * 8 + q] = m[n * 8 + q], gm[0xA1 * 8 + q]
    print("root %X, mangrove middle %s" % (root, [hex(v) for v in mid]))

    get = lambda v: (gm[v * 8:v * 8 + 8], ga[v]) if v < 512 else (m[(v - 512) * 8:(v - 512) * 8 + 8], a[v - 512])
    behind = {}

    def rooted(v):
        """block v with the root behind it"""
        if v in (1, 2):
            return root
        if v not in behind:
            es, at = get(v)
            assert any(es[4:]), hex(v)
            walk = v == 0xFD
            behind[v] = block(root_b + es[4:], at & ~0xFF | EDGE if walk else at)
            print("  root behind %X -> %X" % (v, behind[v]))
        return behind[v]

    layouts = {l["name"]: l for l in json.load(open(I.ROOT + "/data/layouts/layouts.json"))["layouts"] if "name" in l}
    for name in MAPS:
        l = layouts["NightSafari_%s_Layout" % name]
        W, p = l["width"], os.path.join(I.ROOT, l["blockdata_filepath"])
        b = list(struct.unpack("<%dH" % (os.path.getsize(p) // 2), open(p, "rb").read()))
        old = b[:]
        for i, v in enumerate(old):
            if v & 1023 == 0x263:
                assert all(old[i - W + k] & 1023 == 0xA1 for k in range(3)), (name, i % W, i // W)
                for k in range(3):
                    b[i - W + k] = old[i] & ~1023 | 0x263 + k
                    b[i + k] = old[i] & ~1023 | mid[k]
                    if old[i + W + k] & 1023 != 0x267 + k:
                        print("  foot covered by %X at" % (old[i + W + k] & 1023), i % W + k, i // W + 1)
                        b[i + W + k] = old[i] & ~1023 | 0x267 + k
        isl = lambda v: get(v & 1023)[1] & 0xFF == LONG
        for i in range(len(old) - W):
            if isl(old[i]) and not isl(old[i + W]):
                v = old[i + W] & 1023
                if v in TREES:
                    continue
                j = i if v in ROAD else i + W
                b[j] = old[j] & ~1023 | (root if j == i else rooted(v))
        if name == "RiverbankTrail":
            # the third mangrove hung over the shore: one cell left, with a bank and rim round the corner behind it
            for y, row in ((25, [0x3663, 0x3664, 0x3665, 0x10A1]), (26, [0x3400 | v for v in mid] + [0x10BA]),
                           (27, [0x3667, 0x3668, 0x3669, 0x10BA])):
                b[y * W + 20:y * W + 24] = row
            b[28 * W + 22:28 * W + 24] = [0x3002, 0x30D4]
        print(name, sum(x != y for x, y in zip(b, old)), "cells")
        if write:
            open(p, "wb").write(struct.pack("<%dH" % len(b), *b))
    if write:
        I.put_tiles(img, tiles).save(T("night_safari") + "/tiles.png")
        open(T("night_safari") + "/metatiles.bin", "wb").write(struct.pack("<%dH" % len(m), *m))
        open(T("night_safari") + "/metatile_attributes.bin", "wb").write(struct.pack("<%dH" % len(a), *a))


main("--write" in sys.argv)
