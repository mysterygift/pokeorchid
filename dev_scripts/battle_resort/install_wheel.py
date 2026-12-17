#!/usr/bin/env python3
"""Put the Ferris wheel (wheel_depth.py) beside the Spire, turning. Run once, after install_park.py, with Porymap closed.

It works on the park's files as they stand. The tiles that change as it turns need to sit in one run, so they take the end of
gTileset_BattlePark (before the slots for opening doors) and the park's own tiles that were there move to free slots in
gTileset_BattleParkPrimary. Frames go to data/tilesets/secondary/battle_park/anim/wheel; src/tileset_anims.c copies one in every 8 frames.

usage: .venv/bin/python -B dev_scripts/battle_resort/install_wheel.py [--dry]"""
import os
import struct
import sys

import install_park as I
import mockups as m
import tsio
import wheel as V1
import wheel_depth as V2
from install_coast import layout, picture
from PIL import Image

FRAMES, STEP = 18, 4                                               # 18 steps of 4 degrees: two cabins on, and the colours repeat
X, Y = 632, 128                                                    # where the drawing's corner goes on the map, in pixels
CLEAR = (40, 3, 47, 17)                                            # squares put back to grass first
W = 64
BLANK = ((0,) * 8,) * 8
flips = lambda t: (t, tuple(r[::-1] for r in t), t[::-1], tuple(r[::-1] for r in t[::-1]))


def cut8(im, pal, x, y):
    p = im.load()
    return tuple(tuple(pal.index(p[x + i, y + j][:3], 1) if p[x + i, y + j][3] else 0 for i in range(8)) for j in range(8))


def main():
    pr = tsio.Pair("primary/battle_park", "secondary/battle_park")
    pals = [[tuple(c) for c in pr.pal(n)] for n in range(16)]
    tiles = {i: tuple(map(tuple, pr.tile(i))) for i in range(1024)}
    metas = {i: tuple(pr.meta(i)) for i in range(1024)}
    attrs = {i: pr.attr(i) for i in range(1024)}
    used = {e & 1023 for v in metas.values() for e in v}
    free = [i for i in range(1, 512) if i not in used and i not in I.ANIMATED and i not in (167, 168) and tiles[i] == BLANK]
    if os.path.exists(I.SEC + "/anim"):
        raise SystemExit("already installed")

    w = V2.Wheel3()
    frames = [w.draw(f * STEP) for f in range(FRAMES)]
    seq = {(x, y): tuple(cut8(f, pals[1], x * 8, y * 8) for f in frames) for y in range(w.h // 8) for x in range(w.w // 8)}
    seq = {k: v for k, v in seq.items() if any(t != BLANK for t in v)}
    moving, still = {}, {}
    for v in seq.values():
        kind = still if len(set(v)) == 1 else moving
        if not any(tuple(flips(t)[n] for t in v) in kind for n in range(4)):
            kind[v] = None

    # the ground: grass, with the platform's shadow where it can be seen
    lawn = V1.lawn(176, 176)
    plain = lawn.copy()
    V2.ground_shadow(lawn, X % 16, 0, w)
    low = {}
    for x, y in {(x, y) for x in range(-1, 20) for y in range(20)}:
        a, b = (im.convert("RGBA").crop((X % 16 + x * 8, y * 8, X % 16 + x * 8 + 8, y * 8 + 8)) for im in (lawn, plain))
        cover = seq.get((x, y), (BLANK,))
        seen = [(i, j) for j in range(8) for i in range(8) if a.getpixel((i, j)) != b.getpixel((i, j)) and any(not t[j][i] for t in cover)]
        if seen:
            low[x, y] = cut8(a, pals[2], 0, 0)
    for t in low.values():
        if not any((f,) * FRAMES in still for f in flips(t)):
            still[(t,) * FRAMES] = None

    # make a run for the moving tiles at the end of the secondary
    first = 1008 - len(moving)
    home = {}
    for i in range(first, 1008):
        if tiles[i] != BLANK:
            home[i] = free.pop(0)
            tiles[home[i]], tiles[i] = tiles[i], BLANK
    metas = {k: tuple(home.get(e & 1023, e & 1023) | e & 0xFC00 for e in v) for k, v in metas.items()}
    for n, v in enumerate(moving):
        moving[v] = first + n
        tiles[first + n] = v[0]
    have = {t: i for i, t in tiles.items() if t != BLANK and not first <= i < 1008 and i < 1008 and i not in I.ANIMATED and i not in (167, 168)}
    for v in still:
        i = next((have[f] | n << 10 for n, f in enumerate(flips(v[0])) if f in have), None)
        if i is None:
            i = free.pop(0)
            tiles[i] = v[0]
        still[v] = i
    print("moving tiles", len(moving), "still", len(still), "moved out of the way", len(home), "| free slots left", len(free))

    def entry(v, pal):
        for kind in (moving, still):
            for n in range(4):
                i = kind.get(tuple(flips(t)[n] for t in v))
                if i is not None:
                    return (i ^ n << 10) | pal << 12

    raw = list(struct.unpack("<%dH" % (W * 76), open("data/layouts/PoketopiaPark/map.bin", "rb").read()))
    x0, y0, x1, y1 = CLEAR
    for y in range(y0, y1 + 1):
        for x in range(x0, x1 + 1):
            raw[y * W + x] = 1 | I.GROUND
    only = V2.Wheel3()
    only.im, only.near = Image.new("RGBA", (w.w, w.h)), {}
    only.px = only.im.load()
    only.deck()
    grass, new, ids = metas[1], max(k for k, v in metas.items() if any(v)) + 1, {}
    for cy in range(Y // 16, (Y + w.h) // 16):
        for cx in range(X // 16, (X + w.w) // 16 + 1):
            q = [((cx * 16 - X) // 8 + i % 2, (cy * 16 - Y) // 8 + i // 2) for i in range(4)]
            if not any(p in seq or p in low for p in q):
                continue
            assert x0 <= cx <= x1 and y0 <= cy <= y1, (cx, cy)
            bottom = [entry((low[p],) * FRAMES, 2) if p in low else grass[i] for i, p in enumerate(q)]
            top = [entry(seq[p], 1) if p in seq else 0 for p in q]
            box = only.im.crop((cx * 16 - X, cy * 16 - Y, cx * 16 - X + 16, cy * 16 - Y + 16))
            solid = sum(1 for v in box.tobytes()[3::4] if v) > 12         # the platform; people can walk behind everything above it
            k = tuple(bottom + top), I.COVERED if solid else 0
            if k not in ids:
                ids[k], new = new, new + 1
                metas[ids[k]], attrs[ids[k]] = k
            raw[cy * W + cx] = ids[k] | (I.SOLID if solid else I.GROUND)
    assert new <= 1024
    print("new blocks", len(ids), "of", 1024 - new + len(ids), "| solid squares", [(x, y) for y in range(8, 18) for x in range(40, 48) if raw[y * W + x] >> 10 & 3])
    if "--dry" in sys.argv:
        return
    sec = [list(p) for p in tsio.Tileset("secondary/battle_park").pals]
    pri = [list(p) for p in tsio.Tileset("primary/battle_park").pals]
    I.tileset(I.PRI, [tiles[i] for i in range(512)], [metas[i] for i in range(512)], [attrs[i] for i in range(512)], pri)
    I.tileset(I.SEC, [tiles[i] for i in range(512, 1024)], [metas[i] for i in range(512, 1024)], [attrs[i] for i in range(512, 1024)], sec)
    os.makedirs(I.SEC + "/anim/wheel")
    rows = -(-len(moving) // 16)
    for f in range(FRAMES):
        im = Image.new("P", (128, rows * 8), 0)
        im.putpalette([v for i in range(16) for v in (i * 17,) * 3])
        px = im.load()
        for n, v in enumerate(moving):
            for j in range(8):
                for i in range(8):
                    px[n % 16 * 8 + i, n // 16 * 8 + j] = v[f][j][i]
        im.save(I.SEC + f"/anim/wheel/{f:02}.png", bits=4)
    g = [raw[y * W:y * W + W] for y in range(76)]
    layout("PoketopiaPark", g)
    picture(g, "secondary/battle_park", "primary/battle_park").save(m.OUT + "installed_PoketopiaPark.png")
    print("first moving tile", first - 512, "of the secondary, count", len(moving))


if __name__ == "__main__":
    main()
