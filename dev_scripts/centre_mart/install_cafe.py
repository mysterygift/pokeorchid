#!/usr/bin/env python3
"""Install the approved counters and cafe (mockup_cafe.py, option B: the Centre's own red) into
gTileset_OrchidCentre and the shared LAYOUT_POKEMON_CENTER_1F.

Edits the room as it stands, so it runs once: to redo it, restore the tileset and map.bin first.
Cells whose metatile is used nowhere else keep their id; the others get new ids at the end.
The PC tablet (0x21D) must keep its id: src/field_specials.c redraws it by number.

    python install_cafe.py
"""
import os
import struct
from collections import Counter

from PIL import Image

import centre_interior as CI
import mockup_cafe as M
from mock import ROOT, Art
from tsio import Pair

W, H = 14, 10
TABLET = 0x21D
COVERED = 0x1000
MAP = os.path.join(ROOT, "data/layouts/PokemonCenter_1F/map.bin")
SOLID, WALK = 1 << 10, 3 << 12
SHADOWS = ((164, 174), (178, 206), (210, 220))      # x ranges, y 126-128, under the dining set


def main():
    pal = os.path.join(ROOT, "data/tilesets/secondary/orchid_centre/palettes/08.pal")
    raw = open(pal, "rb").read()                    # the chairs' two blues go in the two spare slots
    eol = b"\r\n" if b"\r\n" in raw else b"\n"
    lines = raw.split(eol)
    lines[17:19] = [b"%d %d %d" % M.F[k] for k in ("c1", "c2")]
    open(pal, "wb").write(eol.join(lines))

    pair = Pair("primary/building", "secondary/orchid_centre")
    ts = pair.s
    grid = list(struct.unpack("<%dH" % (W * H), open(MAP, "rb").read()))
    assert grid[2 * W + 10] & 0x3FF == TABLET
    assert len(ts.metatiles) == 0x4D, "already installed?"
    uses = Counter(c & 0x3FF for c in grid)

    counters, props = Art(W * 16, H * 16), M.props()
    M.counter(counters, M.RED, 64, 159, True)
    M.counter(counters, M.BROWN, 176, 223, False)

    base = [c & 0x3FF for c in grid]                # the room with the old table and urn cleared
    for x, y in [(x, y) for y in (6, 7) for x in (10, 11, 12, 13)] + [(10, 8), (11, 8), (12, 8)]:
        base[y * W + x] = M.FLOOR
    base[2 * W + 13] = M.FLOOR_BACK

    bank = {}
    for i, t in enumerate(ts.tiles):
        bank.setdefault(tuple(map(tuple, t)), i)
    tiles = []

    def encode(px, pals):
        """8x8 of colours / None -> tile entry, reusing tiles (flips too)."""
        cols = {c for r in px for c in r if c}
        pal = next(p for p in pals if cols <= set(pair.pal(p)[1:]))
        lut = pair.pal(pal)[1:]
        t = tuple(tuple(lut.index(c) + 1 if c else 0 for c in r) for r in px)
        for v, f in ((t, 0), (tuple(r[::-1] for r in t), 1), (t[::-1], 2), (tuple(r[::-1] for r in t[::-1]), 3)):
            if v in bank:
                return 512 + bank[v] | f << 10 | pal << 12
        bank[t] = len(ts.tiles) + len(tiles)
        tiles.append(t)
        return 512 + bank[t] | pal << 12

    def quad(art, x, y):
        return [art.px[y + j][x:x + 8] for j in range(8)]

    made = {}
    for i, old in enumerate(grid):
        mx, my = i % W, i // W
        ents = list(pair.meta(base[i]))
        for q in range(4):
            x, y = mx * 16 + q % 2 * 8, my * 16 + q // 2 * 8
            c, p = quad(counters, x, y), quad(props, x, y)
            n = sum(v is not None for r in c for v in r)
            assert n in (0, 64), (mx, my, q, n)
            if n:
                ents[q], ents[4 + q] = encode(c, (8, 9)), 0
            lit = {(a, b) for b in range(8) for a in range(8)
                   if 126 <= y + b <= 128 and any(x0 <= x + a <= x1 for x0, x1 in SHADOWS)}
            if lit:
                im = Image.new("RGB", (8, 8))
                pair.render_entry(im, ents[q], 0, 0, transparent=False)
                ents[q] = encode([[CI.SHADE.get(im.getpixel((a, b)), im.getpixel((a, b))) if (a, b) in lit
                                   else im.getpixel((a, b)) for a in range(8)] for b in range(8)], (6,))
            if any(v for r in p for v in r):
                assert not ents[4 + q] & 0x3FF, (mx, my, q, "top layer in use")
                ents[4 + q] = encode(p, (8, 9, 10))
        mid = old & 0x3FF
        if tuple(ents) == tuple(pair.meta(base[i])):
            new = base[i]
        elif uses[mid] == 1 and mid not in (M.FLOOR, M.FLOOR_BACK, TABLET):
            new = mid
            ts.metatiles[new - 512], ts.attrs[new - 512] = tuple(ents), pair.attr(mid) | COVERED
        else:
            attr = pair.attr(mid) | COVERED
            new = made.get((tuple(ents), attr))
            if new is None:
                new = made[tuple(ents), attr] = 512 + len(ts.metatiles)
                ts.metatiles.append(tuple(ents))
                ts.attrs.append(attr)
        grid[i] = old & ~0x3FF | new

    for x, y, v in ((11, 6, SOLID), (12, 6, SOLID), (11, 7, SOLID), (12, 7, SOLID),     # table
                    (10, 6, WALK), (13, 6, WALK), (10, 7, WALK), (13, 7, WALK)):       # chairs can be sat on
        grid[y * W + x] = grid[y * W + x] & 0x3FF | v

    path = os.path.join(ts.dir, "tiles.png")
    img = Image.open(path)
    tw, total = img.width // 8, len(ts.tiles) + len(tiles)
    assert total <= 496
    out = Image.new("P", (img.width, (total + tw - 1) // tw * 8), 0)
    out.putpalette(img.getpalette())
    out.paste(img, (0, 0))
    for i, t in enumerate(tiles):
        s = len(ts.tiles) + i
        for y in range(8):
            for x in range(8):
                out.putpixel((s % tw * 8 + x, s // tw * 8 + y), t[y][x])
    out.save(path, bits=4)
    with open(os.path.join(ts.dir, "metatiles.bin"), "wb") as f:
        f.write(b"".join(struct.pack("<8H", *m) for m in ts.metatiles))
    with open(os.path.join(ts.dir, "metatile_attributes.bin"), "wb") as f:
        f.write(struct.pack("<%dH" % len(ts.attrs), *ts.attrs))
    with open(MAP, "wb") as f:
        f.write(struct.pack("<%dH" % len(grid), *grid))
    print("%d new tiles (%d of 512 used), %d metatiles" % (len(tiles), total, len(ts.metatiles)))


if __name__ == "__main__":
    main()
