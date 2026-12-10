#!/usr/bin/env python3
"""Orchid snow: build gTileset_General_Snow from gTileset_General.

General_Snow keeps General's metatiles, attributes and animations (headers.h points at General's), so any
General map turns wintry by swapping its primary tileset. This script writes only its own tiles.png and
palettes, from General's current files, so re-run it whenever General's art changes:

    python3 dev_scripts/snow_tileset/general_snow.py

Palettes: snow_colors.remap_general (grass -> snow, leaves -> cold teal,
sand paths -> trodden snow, pale rock tops -> dusted).
Tiles, edited in place (General has no free tiles; the tile indices stay General's):
  - the plain grass tiles become snow with drift waves instead of dots
  - tall grass: teal fronds with snow-light tips
  - snow piles on everything facing the sky: tree crowns and each tier of leaves, rock (ledges, cliffs,
    caves, boulders) and the tops of signs (pile_snow)
Needs Pillow.
"""
import os
import struct
import sys

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import snow_colors as sc  # noqa: E402

ROOT = os.path.abspath(os.path.join(HERE, '..', '..'))
SRC = os.path.join(ROOT, 'data/tilesets/primary/general')
DST = os.path.join(ROOT, 'data/tilesets/primary/general_snow')

# Palette 02 slots
LEAF_HI, LEAF_LIGHT, LEAF_MID, LEAF_DARK = 1, 2, 3, 4
GROUND_LIGHT, GROUND, GROUND_DOT, GROUND_DARK = 12, 13, 14, 15

GRASS_TILES = (0x002, 0x003)
TALL_GRASS_TILES = (0x010, 0x011, 0x020, 0x021)

# Metatile 001 is 002 003 / 003 002, so a 16x16 wave pattern only needs these two 8x8 tiles.
# '.' snow, 'L' sunlit crest, 'D' drift shadow (same letters as palette 02's grass slots).
WAVES = {
    0x002: [
        "........",
        "........",
        "..LLL...",
        ".L...DD.",
        "D.......",
        "........",
        "........",
        "........",
    ],
    0x003: [
        "........",
        "........",
        "........",
        "........",
        "......LL",
        "L...DD..",
        ".DDD....",
        "........",
    ],
}
WAVE_INDEX = {'.': GROUND, 'L': GROUND_LIGHT, 'D': GROUND_DOT}


def read_pal(path):
    lines = open(path).read().split('\n')[3:19]
    return [tuple(int(v) for v in l.split()) for l in lines if l.strip()]


def write_pal(path, pal):
    with open(path, 'w', newline='\r\n') as f:
        f.write('JASC-PAL\n0100\n16\n')
        for c in pal:
            f.write('%d %d %d\n' % tuple(c))


class Tiles:
    def __init__(self, img):
        self.img = img
        self.px = img.load()
        self.cols = img.width // 8

    def get(self, t):
        ox, oy = (t % self.cols) * 8, (t // self.cols) * 8
        return [[self.px[ox + x, oy + y] for x in range(8)] for y in range(8)]

    def put(self, t, rows):
        ox, oy = (t % self.cols) * 8, (t // self.cols) * 8
        for y in range(8):
            for x in range(8):
                self.px[ox + x, oy + y] = rows[y][x]


def edit_ground(tiles):
    for t, art in WAVES.items():
        tiles.put(t, [[WAVE_INDEX[c] for c in row] for row in art])


def is_tree_tile(rows):
    flat = [c for r in rows for c in r]
    return flat.count(LEAF_HI) + flat.count(LEAF_LIGHT) >= 6 and LEAF_DARK in flat


def edit_tall_grass(tiles):
    for t in TALL_GRASS_TILES:
        rows = tiles.get(t)
        out = [[LEAF_MID if c == GROUND_DARK else c for c in r] for r in rows]
        tiles.put(t, out)


# Snow piles up on whatever faces the sky: tree crowns and every tier of leaves, rock (ledges, cliffs, caves,
# boulders: all of palette 03) and the tops of signs. Pixels are judged in context: each metatile is stacked
# under the metatile most often drawn above it on General's maps, so a pile can sit on a tile's top row.
SIGN_METATILES = (0x003, 0x01B)
# Secret base holes and indents and the cave mouth: their rims are hollows, not tops
NO_PILE_METATILES = set(range(0x1A0, 0x1C0)) | {0x09F, 0x0A7}
NEVER_PILE_WEIGHT = 1 << 30
# Palette 03 slots that are not rock: its grass greens (6, 7, 15) and the black of cave mouths (8)
ROCK_NOT_SOLID = (6, 7, 8, 15)
# A metatile drawn this often on General's maps is judged against its real neighbour above.
CONTEXT_MIN_USES = 40
# A pixel takes snow only where the metatiles showing it as a top outweigh, this many times over, those
# showing it with rock above (a bar of snow across a cliff face is worse than a missing pile).
PILE_MAJORITY = 3
# Per palette: (white, light, rim) slots. 02: the snow ground ramp (12, 13, 14); 03: white and the
# two greys snow_colors.ROCK turns cold; 00/01: white and the two pale blue-greys.
PILE_COLORS = {0: (1, 2, 3), 1: (1, 2, 3), 2: (GROUND_LIGHT, GROUND, GROUND_DOT), 3: (1, 2, 3)}


def read_metatiles():
    data = open(os.path.join(SRC, 'metatiles.bin'), 'rb').read()
    return [struct.unpack('<8H', data[i:i + 16]) for i in range(0, len(data), 16)]


def above_context(n_metatiles):
    """Most common primary metatile drawn directly above each primary metatile, over General's layouts."""
    import json
    from collections import Counter, defaultdict
    layouts = json.load(open(os.path.join(ROOT, 'data/layouts/layouts.json')))['layouts']
    seen = defaultdict(Counter)
    for l in layouts:
        if l.get('primary_tileset') != 'gTileset_General':
            continue
        try:
            data = open(os.path.join(ROOT, l['blockdata_filepath']), 'rb').read()
        except OSError:
            continue
        w = l['width']
        cells = [struct.unpack('<H', data[i:i + 2])[0] & 0x3FF for i in range(0, len(data), 2)]
        for i in range(w, len(cells)):
            m, a = cells[i], cells[i - w]
            if m < n_metatiles and a < n_metatiles:
                seen[m][a] += 1
    usage = Counter()
    for m, c in seen.items():
        usage[m] = sum(c.values())
    return {m: c.most_common(1)[0][0] for m, c in seen.items()}, usage


def pile_snow(tiles, metatiles, palette_of):
    orig = {}

    n_tiles = (tiles.img.width // 8) * (tiles.img.height // 8)

    def pix(t, x, y):
        if t >= n_tiles:
            return 0  # a secondary tileset's tile: unknown here, treat as empty
        if t not in orig:
            orig[t] = tiles.get(t)
        return orig[t][y][x]

    candidates = set()
    for t, pal in palette_of.items():
        if t == 0 or t >= n_tiles or t in GRASS_TILES or t in TALL_GRASS_TILES:
            continue
        rows = tiles.get(t)
        if len({c for r in rows for c in r}) < 3:
            continue  # flat fills (the black void, plain walls) hold no snow
        if pal == 3 or (pal == 2 and is_tree_tile(rows)):
            candidates.add(t)
    for m in SIGN_METATILES:
        for e in metatiles[m]:
            if e & 0x3FF:
                candidates.add(e & 0x3FF)

    def source(m, x, y):
        """Topmost opaque (tile, pal, tx, ty, colour) at pixel x, y of metatile m."""
        ents = metatiles[m]
        q = (y // 8) * 2 + (x // 8)
        for layer in (1, 0):
            e = ents[layer * 4 + q]
            t = e & 0x3FF
            hf, vf, pal = (e >> 10) & 1, (e >> 11) & 1, e >> 12
            tx, ty = x % 8, y % 8
            if hf:
                tx = 7 - tx
            if vf:
                ty = 7 - ty
            c = pix(t, tx, ty)
            if c or layer == 0:
                return (t, pal, tx, ty, c)

    def solid(src):
        t, pal, _, _, c = src
        if t not in candidates or c == 0:
            return False
        if pal == 2:
            return c not in (GROUND_LIGHT, GROUND, GROUND_DOT, GROUND_DARK)
        if pal == 3:
            return c not in ROCK_NOT_SOLID
        return c != 15

    above, usage = above_context(len(metatiles))
    edits = {}
    SKY = (0, 0, 0, 0, 0)

    def has_candidates(m):
        return any((e & 0x3FF) in candidates for e in metatiles[m])

    def context_for(m):
        """What sits above m: its real neighbour on maps if m is common, else the metatile above it in
        General's 8-wide grid when that is part of the same object, else open sky."""
        if usage.get(m, 0) >= CONTEXT_MIN_USES:
            return above[m]
        if m >= 8 and has_candidates(m - 8):
            return m - 8
        return above.get(m)

    def put(src, slot):
        t, pal, tx, ty, _ = src
        if t in candidates and pal in PILE_COLORS:
            edits.setdefault((t, tx, ty), PILE_COLORS[pal][slot])

    # General shares tiles between metatiles (a mound's top row is another mound's middle), so each pixel is
    # voted on by every metatile that shows it, weighted by how often that metatile is drawn on maps; snow
    # goes where the piles win.
    from collections import Counter
    votes_pile, votes_keep = Counter(), Counter()
    for m in sorted(range(len(metatiles)), key=lambda k: -usage.get(k, 0)):
        if not any((e & 0x3FF) in candidates for e in metatiles[m]):
            continue
        ctx = context_for(m)
        col = []
        for x in range(16):
            stack = [source(ctx, x, y) if ctx is not None else SKY for y in range(16)] + [source(m, x, y) for y in range(16)]
            col.append(stack)
        piled = {}

        def pile(x, y, slot):
            piled.setdefault((x, y), slot)

        for x in range(16):
            for y in range(16, 32):
                src = col[x][y]
                if not solid(src):
                    continue
                up = col[x][y - 1]
                leaf = src[1] == 2 and src[4] in (LEAF_HI, LEAF_LIGHT, LEAF_MID)
                if not solid(up):
                    # the object's outline against the sky: a pile, with a soft rim above it where it can go
                    pile(x, y, 0)
                    if y + 1 < 32 and solid(col[x][y + 1]):
                        pile(x, y + 1, 0)
                        if y + 2 < 32 and solid(col[x][y + 2]):
                            pile(x, y + 2, 1)
                    flat = all(not solid(col[k][y - 1]) and solid(col[k][y]) for k in (x - 1, x + 1) if 0 <= k < 16)
                    if flat and up[0] in candidates and y - 1 >= 16:
                        pile(x, y - 1, 2)
                elif leaf and up[1] == 2 and up[4] == LEAF_DARK:
                    # top of a tier of leaves, under the dark edge of the tier above
                    pile(x, y, 0)
                    below = col[x][y + 1] if y + 1 < 32 else None
                    if below and below[1] == 2 and below[4] in (LEAF_LIGHT, LEAF_MID):
                        pile(x, y + 1, 0)
        weight = NEVER_PILE_WEIGHT if m in NO_PILE_METATILES else 1 + usage.get(m, 0)
        for x in range(16):
            for y in range(16, 32):
                src = col[x][y]
                key = (src[0], src[2], src[3])
                if (x, y) in piled and weight != NEVER_PILE_WEIGHT:
                    put(src, piled[(x, y)])
                    votes_pile[key] += weight
                elif solid(src):
                    votes_keep[key] += weight

    edits = {k: c for k, c in edits.items() if votes_pile[k] >= PILE_MAJORITY * votes_keep[k]}
    for (t, tx, ty), c in edits.items():
        rows = tiles.get(t)
        rows[ty][tx] = c
        tiles.put(t, rows)
    return len({t for t, _, _ in edits})


def tile_palettes():
    """Palette each General tile is drawn with (first use in metatiles.bin)."""
    data = open(os.path.join(SRC, 'metatiles.bin'), 'rb').read()
    pal = {}
    for i in range(0, len(data), 2):
        e = struct.unpack('<H', data[i:i + 2])[0]
        pal.setdefault(e & 0x3FF, e >> 12)
    return pal


def main():
    img = Image.open(os.path.join(SRC, 'tiles.png'))
    img.load()
    img = img.copy()
    tiles = Tiles(img)
    edit_ground(tiles)
    palette_of = tile_palettes()
    metatiles = read_metatiles()
    piled = pile_snow(tiles, metatiles, palette_of)
    edit_tall_grass(tiles)

    pals = [read_pal(os.path.join(SRC, 'palettes', '%02d.pal' % i)) for i in range(16)]
    snow = sc.remap_general(pals)
    os.makedirs(os.path.join(DST, 'palettes'), exist_ok=True)
    img.save(os.path.join(DST, 'tiles.png'))
    for i, pal in enumerate(snow):
        write_pal(os.path.join(DST, 'palettes', '%02d.pal' % i), pal)

    # field-effect OBJ palettes for snowy maps (Snow_GetFieldEffectPalette)
    fx = os.path.join(ROOT, 'graphics/field_effects/palettes')
    write_pal(os.path.join(fx, 'general_0_snow.pal'), sc.remap(read_pal(os.path.join(fx, 'general_0.pal')), sc.FLDEFF_0))
    write_pal(os.path.join(fx, 'general_1_snow.pal'), sc.remap(read_pal(os.path.join(fx, 'general_1.pal')), sc.FLDEFF_1))
    print('general_snow: snow piled on %d tiles' % piled)


if __name__ == '__main__':
    main()
