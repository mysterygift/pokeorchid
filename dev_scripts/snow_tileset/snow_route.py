#!/usr/bin/env python3
"""Orchid snow: build gTileset_SnowRoute, the secondary that goes with gTileset_General_Snow.

It holds deep snow at three depths, like the Gen 4 snow routes (Route 216/217). Each depth is a raised field
of powder over the snowy ground: the deeper it is, the whiter and smoother the powder and the taller the bank
along its south edge. Every depth comes as a 9-slice (centre, 4 edges, 4 outer corners, 4 inner corners)
plus two centre variants. Metatiles are COVERED: the bottom layer is what lies round the field (General_Snow's
snowy ground, or the next depth out for a nested field) and the top layer is the field with transparency.

Behaviours: MB_SNOW_SHALLOW / MB_SNOW_DEEP / MB_SNOW_VERY_DEEP (an edge cell counts as the field's depth).

    python3 dev_scripts/snow_tileset/snow_route.py      # writes data/tilesets/secondary/snow_route/
                                                         # and src/data/tilesets/snow_route_metatiles.h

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
DST = os.path.join(ROOT, 'data/tilesets/secondary/snow_route')

MB_SNOW = {'shallow': 0x04, 'deep': 0x05, 'very_deep': 0x2E}
LAYER_COVERED = 1

# Secondary palette 06: the snow ramp
PAL = 6
WHITE, LIGHT, BASE, DRIFT, SHADE, DEEP = 1, 2, 3, 4, 5, 6
PALETTE = [(0, 0, 0), sc.SNOW_WHITE, sc.SNOW_LIGHT, sc.SNOW_BASE, sc.SNOW_DRIFT, sc.SNOW_SHADE, sc.SNOW_DEEP]
PALETTE += [(0, 0, 0)] * (16 - len(PALETTE))

# General_Snow's ground metatile 001: tiles 002 003 / 003 002, palette 02
GROUND_TILES = [(0x002, 0, 2), (0x003, 0, 2), (0x003, 0, 2), (0x002, 0, 2)]

# Interiors (16x16, tile seamlessly). Letters: W white, L light, B base, D drift, S shade.
INTERIOR = {
    'shallow': [
        [
            "BBBBBBBBBBBBBBBB",
            "BBBLLBBBBBBBBBBB",
            "BBLDDBBBBBBBLBBB",
            "BBBBBBBBBBBLDDBB",
            "BBBBBBBBBBBBBBBB",
            "BBBBBBBBBBBBBBBB",
            "BBBBBBLLBBBBBBBB",
            "BBBBBLDDBBBBBBBB",
            "BBBBBBBBBBBBBBBB",
            "BLBBBBBBBBBBBBBB",
            "LDDBBBBBBBBBBLLB",
            "BBBBBBBBBBBBLDDB",
            "BBBBBBBBBBBBBBBB",
            "BBBBBBBBLBBBBBBB",
            "BBBBBBBLDDBBBBBB",
            "BBBBBBBBBBBBBBBB",
        ],
    ],
    'deep': [
        [
            "LLLLLLLLLLLLLLLL",
            "LLLLLLLLLLLLWLLL",
            "LLWWLLLLLLLLLLLL",
            "LLLLLLLLLLLLLLLL",
            "LLLLLLLLBBLLLLLL",
            "LLLLLLLLLLLLLLLL",
            "LLLLLLLLLLLLLLWL",
            "LWLLLLLLLLLLLLLL",
            "LLLLLLLLLLLLLLLL",
            "LLLLLLWWLLLLLLLL",
            "LLLLLLLLLLLLLLLL",
            "LLLLLLLLLLLLBBLL",
            "LLBBLLLLLLLLLLLL",
            "LLLLLLLLLLLLLLLL",
            "LLLLLLLLLWLLLLLL",
            "LLLLLLLLLLLLLLLL",
        ],
    ],
    'very_deep': [
        [
            "WWWWWWWWWWWWWWWW",
            "WWWWWWWWWWWWWWWW",
            "WWWWLLLLWWWWWWWW",
            "WWWLLWWWWWWWWWWW",
            "WWWWWWWWWWWWWWWW",
            "WWWWWWWWWWWWLLLW",
            "WWWWWWWWWWWLLWWW",
            "WWWWWWWWWWWWWWWW",
            "WWWWWWWWWWWWWWWW",
            "WWWWWWWWWWWWWWWW",
            "WLLLWWWWWWWWWWWW",
            "LLWWWWWWWWWWWWWW",
            "WWWWWWWLLLLWWWWW",
            "WWWWWWLLWWWWWWWW",
            "WWWWWWWWWWWWWWWW",
            "WWWWWWWWWWWWWWWW",
        ],
    ],
}
LETTER = {'W': WHITE, 'L': LIGHT, 'B': BASE, 'D': DRIFT, 'S': SHADE}

# Edge styling: corner rounding radius, bank (south edge) colours bottom-up, rim highlight colour
STYLE = {
    'shallow': dict(radius=3, bank=[SHADE, DRIFT], rim=DRIFT, hilite=LIGHT),
    'deep': dict(radius=4, bank=[DEEP, SHADE, DRIFT], rim=DRIFT, hilite=WHITE),
    'very_deep': dict(radius=5, bank=[DEEP, DEEP, SHADE, DRIFT], rim=SHADE, hilite=LIGHT),
}

# 3x3 neighbourhoods: which of the 8 neighbours are in the field (the cell itself always is).
# Keys: N S E W NE NW SE SW
ALL = dict(N=1, S=1, E=1, W=1, NE=1, NW=1, SE=1, SW=1)
def _hood(**out):
    h = dict(ALL)
    for k in out:
        h[k] = 0
    return h

PIECES = [
    ('centre', _hood()),
    ('n', _hood(N=0, NE=0, NW=0)),
    ('s', _hood(S=0, SE=0, SW=0)),
    ('e', _hood(E=0, NE=0, SE=0)),
    ('w', _hood(W=0, NW=0, SW=0)),
    ('nw', _hood(N=0, W=0, NW=0, NE=0, SW=0)),
    ('ne', _hood(N=0, E=0, NE=0, NW=0, SE=0)),
    ('sw', _hood(S=0, W=0, SW=0, SE=0, NW=0)),
    ('se', _hood(S=0, E=0, SE=0, SW=0, NE=0)),
    ('inner_nw', _hood(NW=0)),
    ('inner_ne', _hood(NE=0)),
    ('inner_sw', _hood(SW=0)),
    ('inner_se', _hood(SE=0)),
]
DEPTHS = ['shallow', 'deep', 'very_deep']
# (field depth, what lies round it): plain fields on the ground, and each depth nested in the one before
FIELDS = [('shallow', None), ('deep', None), ('very_deep', None), ('deep', 'shallow'), ('very_deep', 'deep')]


def field_mask(hood, radius):
    """48x48 bitmap of the 3x3 neighbourhood (the piece is the centre 16x16) with its convex corners rounded.
    Inner corners stay square, as in Gen 3's own raised fields."""
    cells = {(0, 0): 1, (0, -1): hood['N'], (0, 1): hood['S'], (1, 0): hood['E'], (-1, 0): hood['W'],
             (1, -1): hood['NE'], (-1, -1): hood['NW'], (1, 1): hood['SE'], (-1, 1): hood['SW']}
    m = [[0] * 48 for _ in range(48)]
    for (cx, cy), v in cells.items():
        if v:
            for y in range(16):
                for x in range(16):
                    m[(cy + 1) * 16 + y][(cx + 1) * 16 + x] = 1
    for dx in (-1, 1):
        for dy in (-1, 1):
            if cells[(dx, 0)] or cells[(0, dy)]:
                continue
            for ly in range(16):
                for lx in range(16):
                    ux = lx if dx < 0 else 15 - lx
                    uy = ly if dy < 0 else 15 - ly
                    if ux < radius and uy < radius:
                        ex, ey = radius - ux - 0.5, radius - uy - 0.5
                        if ex * ex + ey * ey > radius * radius:
                            m[16 + ly][16 + lx] = 0
    return m


def draw_piece(depth, hood, variant=0):
    st = STYLE[depth]
    m = field_mask(hood, st['radius'])
    interior = INTERIOR[depth][variant % len(INTERIOR[depth])]
    bank = st['bank']
    px = [[0] * 16 for _ in range(16)]
    for y in range(16):
        for x in range(16):
            X, Y = x + 16, y + 16
            if not m[Y][X]:
                continue
            # pixels of field straight below before the outside
            below = next((k for k in range(1, 6) if not m[Y + k][X]), 99)
            near = min(
                next((k for k in range(1, 6) if not m[Y - k][X]), 99),
                next((k for k in range(1, 6) if not m[Y][X + k]), 99),
                next((k for k in range(1, 6) if not m[Y][X - k]), 99),
            )
            if below <= len(bank):
                c = bank[below - 1]
            elif near == 1 or below == len(bank) + 1 and near <= 1:
                c = st['rim']
            elif near == 2 and st['hilite']:
                c = st['hilite']
            else:
                c = LETTER[interior[y][x]]
            px[y][x] = c
    return px


class TileBank:
    def __init__(self):
        self.tiles = [tuple([0] * 64)]
        self.index = {self.tiles[0]: (0, 0, 0)}

    def add(self, rows):
        flat = tuple(c for r in rows for c in r)
        if flat in self.index:
            return self.index[flat]
        for hf in (0, 1):
            for vf in (0, 1):
                rr = [r[::-1] if hf else r for r in (rows[::-1] if vf else rows)]
                key = tuple(c for r in rr for c in r)
                if key in self.index:
                    t, h0, v0 = self.index[key]
                    return (t, h0 ^ hf, v0 ^ vf)
        self.tiles.append(flat)
        self.index[flat] = (len(self.tiles) - 1, 0, 0)
        return self.index[flat]


def quadrants(px):
    return [[row[qx * 8:qx * 8 + 8] for row in px[qy * 8:qy * 8 + 8]] for qy in (0, 1) for qx in (0, 1)]


def entry(tile, hf, vf, pal):
    return (tile & 0x3FF) | (hf << 10) | (vf << 11) | (pal << 12)


def build():
    bank = TileBank()
    metatiles = []   # (8 entries, attr, label)
    centre_bottom = {}
    for depth, outside in FIELDS:
        for name, hood in PIECES:
            variants = 1
            for v in range(variants):
                px = draw_piece(depth, hood, v)
                top = []
                for q in quadrants(px):
                    t, hf, vf = bank.add(q)
                    top.append(entry(512 + t if t else 0, hf, vf, PAL) if t else 0)
                if outside is None:
                    bottom = [entry(t, 0, 0, p) for t, _, p in GROUND_TILES]
                else:
                    bottom = centre_bottom[outside]
                attr = MB_SNOW[depth] | (LAYER_COVERED << 12)
                label = '%s%s_%s' % (depth.upper(), '_IN_' + outside.upper() if outside else '', name.upper())
                metatiles.append((bottom + top, attr, label))
                if outside is None and name == 'centre':
                    # opaque copy of the field centre, used as the ground of a nested field
                    centre_bottom[depth] = top
    return bank, metatiles


def write(bank, metatiles):
    os.makedirs(os.path.join(DST, 'palettes'), exist_ok=True)
    n = len(bank.tiles)
    rows = (n + 15) // 16
    img = Image.new('P', (128, max(rows, 1) * 8), 0)
    img.putpalette([v for c in PALETTE for v in c])
    px = img.load()
    for i, t in enumerate(bank.tiles):
        ox, oy = (i % 16) * 8, (i // 16) * 8
        for k, c in enumerate(t):
            px[ox + k % 8, oy + k // 8] = c
    img.save(os.path.join(DST, 'tiles.png'))
    with open(os.path.join(DST, 'metatiles.bin'), 'wb') as f:
        for ents, _, _ in metatiles:
            f.write(struct.pack('<8H', *ents))
    with open(os.path.join(DST, 'metatile_attributes.bin'), 'wb') as f:
        for _, attr, _ in metatiles:
            f.write(struct.pack('<H', attr))
    blank = [(0, 0, 0)] * 16
    for i in range(16):
        pal = PALETTE if i == PAL else blank
        with open(os.path.join(DST, 'palettes', '%02d.pal' % i), 'w', newline='\r\n') as f:
            f.write('JASC-PAL\n0100\n16\n' + ''.join('%d %d %d\n' % c for c in pal))
    with open(os.path.join(ROOT, 'include/constants/metatile_labels_snow.h'), 'w') as f:
        f.write('// Generated by dev_scripts/snow_tileset/snow_route.py: gTileset_SnowRoute metatiles\n')
        f.write('#ifndef GUARD_METATILE_LABELS_SNOW_H\n#define GUARD_METATILE_LABELS_SNOW_H\n\n')
        for i, (_, _, label) in enumerate(metatiles):
            f.write('#define METATILE_SnowRoute_%-36s 0x%03X\n' % (label, 0x200 + i))
        f.write('\n#endif // GUARD_METATILE_LABELS_SNOW_H\n')
    print('snow_route: %d tiles, %d metatiles' % (n, len(metatiles)))


if __name__ == '__main__':
    b, m = build()
    write(b, m)
