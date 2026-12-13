#!/usr/bin/env python3
"""Install the depth pass (mart_depth.py, centre_depth.py) into gTileset_OrchidMart / gTileset_OrchidCentre and the
two shared layouts. Collision, elevation, behaviours and every cell's layer type stay as they are on disk.

The Mart is repainted whole. The Centre is edited as it stands: old pieces are lifted off, new ones put down, and only
cells that change get new metatiles, so it runs once: restore the files (below) before running it or mockup_depth.py again. The PC tablet keeps id 0x21D (src/field_specials.c redraws it by number).

    python install_depth.py                    # dry run: into a temp folder, prints budgets
    python install_depth.py --write [--dither]
    python install_depth.py --mart             # write the Mart only; can be run again after editing mart_depth.py
    git checkout data/tilesets/secondary/orchid_{mart,centre} data/layouts/{Mart,PokemonCenter_1F}    # to undo
"""
import os
import struct
import sys
import tempfile
from collections import Counter

from PIL import Image

import centre_depth as CD
import centre_interior as CI
import integrate_interior as ii
import mart_depth as MD
from mock import ROOT, Art, from_image

sys.path.insert(0, os.path.join(ROOT, "dev_scripts", "tile_depth"))
sys.path.insert(0, os.path.join(ROOT, "dev_scripts", "rail_tileset"))
import depth                                                           # noqa: E402
from tsio import Pair                                                  # noqa: E402

W, H, TABLET, COVERED = 14, 10, 0x21D, 0x1000
LAYOUTS = os.path.join(ROOT, "data", "layouts")
# the room's old baked shadows under the pieces that move
OLD_SHADOWS = ((160, 47, 175, 49), (48, 47, 63, 49), (178, 78, 190, 80), (210, 78, 222, 80), (17, 110, 49, 112),
               (51, 110, 62, 112))


def grid_of(folder, n):
    return list(struct.unpack("<%dH" % n, open(os.path.join(LAYOUTS, folder, "map.bin"), "rb").read()))


def mart(dither):
    art = MD.build(dither)
    ts = ii.Tileset("orchid_mart", list(art["palettes"].values()))
    rows = ts.paint(art["base"], art["top"], ii.MW, ii.MH, ii.mart_info)
    new, old = [c for r in rows for c in r], grid_of("Mart", ii.MW * ii.MH)
    assert [c >> 10 for c in new] == [c >> 10 for c in old], "collision or elevation would change"
    pair = Pair("primary/building", "secondary/orchid_mart")
    assert [ts.attr[(c & 0x3FF) - 512] for c in new] == [pair.attr(c & 0x3FF) for c in old], "behaviours would change"
    return art, ts, rows


# ------------------------------------------------------------------ Centre
def room_layers(pair, grid):
    """the room on disk -> (bottom, top) art"""
    out = []
    for k in (0, 4):
        im = Image.new("RGBA", (W * 16, H * 16))
        px = im.load()
        for i, c in enumerate(grid):
            for q, e in enumerate(pair.meta(c & 0x3FF)[k:k + 4]):
                t, pal = pair.tile(e & 0x3FF), pair.pal(e >> 12)
                for y in range(8):
                    for x in range(8):
                        v = t[7 - y if e >> 11 & 1 else y][7 - x if e >> 10 & 1 else x]
                        if v or k == 0:
                            px[i % W * 16 + q % 2 * 8 + x, i // W * 16 + q // 2 * 8 + y] = pal[v] + (255,)
        out.append(from_image(im))
    return out


def centre_art():
    pair = Pair("primary/building", "secondary/orchid_centre")
    grid = grid_of("PokemonCenter_1F", W * H)
    old = room_layers(pair, grid)
    base, top = Art(W * 16, H * 16), Art(W * 16, H * 16)
    base.px, top.px = [r[:] for r in old[0].px], [r[:] for r in old[1].px]
    missing = Counter()
    for name, a in CD.old_pieces().items():                                      # lift the old pieces off
        for y in range(H * 16):
            for x in range(W * 16):
                if a.px[y][x] is not None:
                    if top.px[y][x] == a.px[y][x]:
                        top.px[y][x] = None
                    else:
                        missing[name] += 1
    if missing:
        raise SystemExit("already installed, or the room was edited (%s): restore the Centre files first" % dict(missing))
    undo = {v: k for k, v in CI.SHADE.items()}
    lit = {(x, y) for x0, y0, x1, y1 in OLD_SHADOWS for x in range(x0, x1 + 1) for y in range(y0, y1 + 1)}
    depth.darken(base, 0, 0, lit, undo)
    wall, floor = CD.shadows()
    depth.darken(base, 0, 0, wall, CD.WALL_SHADE)
    depth.darken(base, 0, 0, {c for c in floor if c[1] > 35}, CI.SHADE)
    for name, a in CD.pieces().items():
        for y in range(H * 16):
            for x in range(W * 16):
                if a.px[y][x] is not None:
                    top.px[y][x] = a.px[y][x]
    return pair, grid, old, base, top


def centre():
    pair, grid, old, base, top = centre_art()
    ts = pair.s
    uses = Counter(c & 0x3FF for c in grid)
    assert grid[2 * W + 10] & 0x3FF == TABLET and uses[TABLET] == 1
    metas = [list(m) for m in ts.metatiles]
    raw = {}                                                                     # changed entries: pixels, palette

    def encode(px):
        cols = {c for r in px for c in r if c}
        if not cols:
            return 0
        fit = [p for p in range(6, 11) if cols <= set(pair.pal(p)[1:])]
        assert fit, ("no palette holds", sorted(cols))
        lut = pair.pal(fit[0])[1:]
        return ("new", tuple(tuple(lut.index(c) + 1 if c else 0 for c in r) for r in px), fit[0])

    attrs, made, errors = list(ts.attrs), {}, []
    for i, cell in enumerate(grid):
        mid, ents, changed = cell & 0x3FF, None, False
        ents = list(metas[mid - 512]) if mid >= 512 else list(pair.meta(mid))
        for k, (a, b) in enumerate(((old[0], base), (old[1], top))):
            for q in range(4):
                x, y = i % W * 16 + q % 2 * 8, i // W * 16 + q // 2 * 8
                was, now = ([r[x:x + 8] for r in s.px[y:y + 8]] for s in (a, b))
                if was != now:
                    try:
                        ents[k * 4 + q] = encode(now)
                    except AssertionError as e:
                        errors.append((i % W, i // W, "top" if k else "base", q, e.args[0][1]))
                    changed = True
        if not changed:
            continue
        key = (tuple(ents), attrs[mid - 512])
        if uses[mid] == 1:
            metas[mid - 512] = ents
        else:
            if key not in made:
                made[key] = 512 + len(metas)
                metas.append(ents), attrs.append(attrs[mid - 512])
            grid[i] = cell & ~0x3FF | made[key]
    for e in errors:
        print("PALETTE ERROR", e)
    assert not errors
    return pair, grid, metas, attrs


def pack_centre(pair, grid, metas, attrs):
    """repack the tiles from what the metatiles use, so dropped art frees its slots; unused ids become blank floor"""
    used = {c & 0x3FF for c in grid} | {TABLET} | {struct.unpack_from("<H", open(os.path.join(
        LAYOUTS, "PokemonCenter_1F", "border.bin"), "rb").read())[0] & 0x3FF}
    bank, tiles = {}, []

    def add(t):
        t = tuple(tuple(r) for r in t)
        for v, f in ((t, 0), (tuple(r[::-1] for r in t), 1), (t[::-1], 2), (tuple(r[::-1] for r in t[::-1]), 3)):
            if v in bank:
                return 512 + bank[v] | f << 10
        bank[t] = len(tiles)
        tiles.append(t)
        return 512 + bank[t]
    out = []
    for i, m in enumerate(metas):
        if 512 + i not in used:
            m, attrs[i] = pair.meta(0x221), pair.attr(0x221)
        row = []
        for e in m:
            if isinstance(e, tuple):
                row.append(add(e[1]) | e[2] << 12)
            elif (e & 0x3FF) >= 512:
                n = add(pair.tile(e & 0x3FF))
                row.append((n ^ (e & 0xC00)) | e & 0xF000)
            else:
                row.append(e)
        out.append(row)
    return out, tiles


def save_centre(ts, grid, metas, attrs, tiles, tsdir, mapfile):
    tw = 16
    im = Image.new("P", (tw * 8, (len(tiles) + tw - 1) // tw * 8), 0)
    im.putpalette(Image.open(os.path.join(ts.dir, "tiles.png")).getpalette())
    for s, t in enumerate(tiles):
        for y in range(8):
            for x in range(8):
                im.putpixel((s % tw * 8 + x, s // tw * 8 + y), t[y][x])
    im.save(os.path.join(tsdir, "tiles.png"), bits=4)
    open(os.path.join(tsdir, "metatiles.bin"), "wb").write(b"".join(struct.pack("<8H", *m) for m in metas))
    open(os.path.join(tsdir, "metatile_attributes.bin"), "wb").write(struct.pack("<%dH" % len(attrs), *attrs))
    open(mapfile, "wb").write(struct.pack("<%dH" % len(grid), *grid))


def render(pair, grid, w):
    im = Image.new("RGB", (w * 16, len(grid) // w * 16))
    for i, c in enumerate(grid):
        pair.render_meta(im, c & 0x3FF, i % w * 16, i // w * 16)
    return im


def main_mart(dither=False):
    _, ts, rows = mart(dither)
    cells = [c for r in rows for c in r]
    assert len(ts.bank.tiles) <= 496
    ts.save()
    open(os.path.join(LAYOUTS, "Mart", "map.bin"), "wb").write(struct.pack("<%dH" % len(cells), *cells))
    print("OrchidMart written: %d tiles of 512, %d metatiles" % (len(ts.bank.tiles), len(ts.meta)))


def main(write, dither=False, out=None):
    """-> (mart image, centre image), both rendered back from the files just written"""
    tmp = out or tempfile.mkdtemp()
    m_art, m_ts, m_rows = mart(dither)
    print("OrchidMart: %d tiles of 512, %d metatiles, %d palettes of 7" % (len(m_ts.bank.tiles), len(m_ts.meta), len(m_ts.pals)))
    pair, grid, metas, attrs = centre()
    metas, tiles = pack_centre(pair, grid, metas, attrs)
    print("OrchidCentre: %d tiles of 512 (was %d), %d metatiles (was %d), 5 palettes of 7"
          % (len(tiles), len(pair.s.tiles), len(metas), len(pair.s.metatiles)))
    assert len(tiles) <= 496 and len(m_ts.bank.tiles) <= 496
    import shutil
    if write:
        mdir, cdir, lay = m_ts.dir, pair.s.dir, LAYOUTS
    else:
        mdir, cdir, lay = (os.path.join(tmp, d) for d in ("orchid_mart", "orchid_centre", "layouts"))
        for d in ("orchid_mart", "orchid_centre"):
            shutil.copytree(os.path.join(ROOT, "data/tilesets/secondary", d), os.path.join(tmp, d), dirs_exist_ok=True)
        for d in ("Mart", "PokemonCenter_1F"):
            os.makedirs(os.path.join(lay, d), exist_ok=True)
    m_ts.dir = mdir
    m_ts.save()
    cells = [c for r in m_rows for c in r]
    open(os.path.join(lay, "Mart", "map.bin"), "wb").write(struct.pack("<%dH" % len(cells), *cells))
    open(os.path.join(lay, "Mart", "border.bin"), "wb").write(struct.pack("<4H", *([m_ts.void | ii.BLOCK] * 4)))
    save_centre(pair.s, grid, metas, attrs, tiles, cdir, os.path.join(lay, "PokemonCenter_1F", "map.bin"))
    print("written" if write else "dry run in " + tmp)
    ims = []
    for rel, g, w in ((mdir, cells, 14), (cdir, grid, 14)):                      # read it all back
        ims.append(render(Pair("primary/building", rel), g, w))
    return ims


if __name__ == "__main__":
    if "--mart" in sys.argv:
        main_mart("--dither" in sys.argv)
    else:
        main("--write" in sys.argv, "--dither" in sys.argv)
