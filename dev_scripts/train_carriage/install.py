"""Install the train carriage (art.py) as gTileset_TrainCarriage and the layout TrainCarriage.

  data/tilesets/secondary/train_carriage/   tiles.png, palettes, metatiles.bin, metatile_attributes.bin, anim/0-15.png (the view)
  data/layouts/TrainCarriage/               map.bin, border.bin (black)

Primary is gTileset_Building, which nothing here uses. Secondary palettes: 6 the carriage, 7 the seats, 8 the floor, 9 the view. The view's
colours by day, in the evening and at night are palettes 9, 10 and 11, and InitTilesetAnim_TrainCarriage copies the right one over 9.
Tiles 1-8 of the set are the view's, 4 across and 2 down, and TilesetAnim_TrainCarriage copies the next frame into them.

usage: .venv/bin/python dev_scripts/train_carriage/install.py    (close Porymap first; overwrites the two folders)
"""
import os
import struct
import sys

from PIL import Image

import art
from mockup import ROOT

sys.path.insert(0, os.path.join(ROOT, "dev_scripts", "rail_tileset"))
TS = os.path.join(ROOT, "data", "tilesets", "secondary", "train_carriage")
LAYOUT = os.path.join(ROOT, "data", "layouts", "TrainCarriage")
COVERED, ELEV = 0x1000, 3
PALS = {6: art.SHELL, 7: art.SEATS, 8: art.FLOOR}
BLANK = ((0,) * 8,) * 8


def flips(t):
    h = tuple(r[::-1] for r in t)
    return [(t, 0), (h, 1), (t[::-1], 2), (h[::-1], 3)]


def view_pal(sky):
    return [art.BLACK] + list(art.SKIES[sky])


def view_tile(cx, cy, t):
    v = view_pal("day")
    return tuple(tuple(v.index(art.view(cx * 8 + x, cy * 8 + y, t, art.SKIES["day"]), 1) for x in range(8)) for y in range(8))


def main():
    assert len(set(art.SKIES["day"])) == 9 and all(len(p) <= 15 for p in PALS.values())
    r = art.room()
    frames = [[view_tile(cx, cy, t) for cy in range(2) for cx in range(4)] for t in range(art.FRAMES)]
    tiles, index = [BLANK] + frames[0], {}

    def static(t):
        if t == BLANK:
            return 0
        for f, bits in flips(t):
            if f in index:
                return 512 + index[f] | bits << 10
        index[t] = len(tiles)
        tiles.append(t)
        return 512 + index[t]

    def tile(cx, cy, get):
        """the 8x8 at (cx, cy): its tile and palette"""
        px = [[get(cx * 8 + x, cy * 8 + y) for x in range(8)] for y in range(8)]
        used = {c for row in px for c in row if c}
        for n, pal in PALS.items():
            if used <= set(pal):
                return static(tuple(tuple(pal.index(c) + 1 if c else 0 for c in row) for row in px)) | (n << 12 if used else 0)
        raise SystemExit("no palette has all of tile %d,%d: %s" % (cx, cy, used))

    x0, y0, w, h = art.CELLS
    metas, ids, cells = [(static(((1,) * 8,) * 8) | 6 << 12,) * 4 + (0,) * 4], {}, []       # the first is black, for the border
    for y in range(y0, y0 + h):
        for x in range(x0, x0 + w):
            m = []
            for q in range(4):
                cx, cy = x * 2 + q % 2, y * 2 + q // 2
                if (cx, cy) in r.glass:
                    m.append(513 + cx % 4 + (cy - art.GLASS_Y // 8) * 4 | 9 << 12)
                else:
                    m.append(tile(cx, cy, lambda a, b: r.px[b][a]))
            for q in range(4):
                m.append(tile(x * 2 + q % 2, y * 2 + q // 2, lambda a, b: r.poles.get((a, b))))
            m = tuple(m)
            if m not in ids:
                ids[m] = len(metas)
                metas.append(m)
            walk = y in (5, 6) and x0 < x < x0 + w - 1 and not (y == 5 and 80 <= x * 16 < 160)
            cells.append(512 + ids[m] | (0 if walk else 1) << 10 | (ELEV if walk else 0) << 12)

    os.makedirs(os.path.join(TS, "palettes"), exist_ok=True)
    os.makedirs(os.path.join(TS, "anim"), exist_ok=True)
    os.makedirs(LAYOUT, exist_ok=True)
    pals = {n: [art.BLACK] + p for n, p in PALS.items()}
    pals.update({9 + i: view_pal(s) for i, s in enumerate(art.SKIES)})
    for i in range(16):
        c = (pals.get(i, []) + [art.BLACK] * 16)[:16]
        with open(os.path.join(TS, "palettes", "%02d.pal" % i), "w", newline="") as f:
            f.write("JASC-PAL\r\n0100\r\n16\r\n" + "".join("%d %d %d\r\n" % k for k in c))

    def sheet(path, ts, pal, across):
        im = Image.new("P", (across * 8, (len(ts) + across - 1) // across * 8), 0)
        im.putpalette([v for c in (pal + [art.BLACK] * 256)[:256] for v in c])
        for i, t in enumerate(ts):
            for y in range(8):
                for x in range(8):
                    im.putpixel((i % across * 8 + x, i // across * 8 + y), t[y][x])
        im.save(path, bits=4)

    sheet(os.path.join(TS, "tiles.png"), tiles, pals[6], 16)
    for i, f in enumerate(frames):
        sheet(os.path.join(TS, "anim", "%d.png" % i), f, pals[9], 8)
    open(os.path.join(TS, "metatiles.bin"), "wb").write(b"".join(struct.pack("<8H", *m) for m in metas))
    open(os.path.join(TS, "metatile_attributes.bin"), "wb").write(struct.pack("<%dH" % len(metas), *[COVERED] * len(metas)))
    open(os.path.join(LAYOUT, "map.bin"), "wb").write(struct.pack("<%dH" % len(cells), *cells))
    open(os.path.join(LAYOUT, "border.bin"), "wb").write(struct.pack("<4H", *[512 | 1 << 10] * 4))

    # draw it back out of the files
    import tsio
    p = tsio.Pair("primary/building", "secondary/train_carriage")
    im = Image.new("RGB", (w * 16, h * 16))
    for i, c in enumerate(cells):
        p.render_meta(im, c & 0x3FF, i % w * 16, i // w * 16)
    want = art.flat(r)
    bad = sum(im.getpixel((x, y)) != want[y0 * 16 + y][x0 * 16 + x] for y in range(h * 16) for x in range(w * 16))
    print("%d tiles (8 of them the view, %d frames), %d metatiles, %d pixels differ from the drawing" % (len(tiles), art.FRAMES, len(metas), bad))


if __name__ == "__main__":
    main()
