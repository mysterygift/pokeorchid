#!/usr/bin/env python3
"""Orchid snow: the BATTLE_ENVIRONMENT_SNOW background, graphics/battle_environment/orchid_snow/.

Same layout as the other flat Orchid environments (orchid_grass, orchid_beach ...): a 256x256 picture in one
16-colour palette (BG palette row 2), the opponent's platform top-right and the player's bottom-left, cut into
8x8 tiles (flips deduplicated) for a 32x32 map that is written twice (map.bin is 64x32). Rows 3-4 of
palette.pal are the Building rows, for the intro "entry" art the environment borrows.

Overcast sky, far snowy hills, a frosted pine line, a snowfield with drifts, and two packed-snow platforms.

    python3 dev_scripts/snow_tileset/snow_battle_bg.py   (needs Pillow)
"""
import math
import os
import random
import struct

from PIL import Image

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
OUT = os.path.join(ROOT, 'graphics/battle_environment/orchid_snow')
ENTRY_PALETTE = os.path.join(ROOT, 'graphics/battle_environment/orchid_void_deck/palette.pal')

(SKY, SKY_LOW, HILL, HILL_SNOW, PINE_DARK, PINE, PINE_FROST, SNOW, SNOW_SHADE, SNOW_DEEP, SNOW_WHITE, RIM,
 SPARKLE, ROCK, ROCK_LIGHT) = range(1, 16)

DAY = {
    SKY: (200, 212, 232), SKY_LOW: (216, 226, 242), HILL: (168, 182, 214), HILL_SNOW: (232, 238, 250),
    PINE_DARK: (48, 96, 104), PINE: (80, 136, 136), PINE_FROST: (152, 200, 196),
    SNOW: (226, 234, 248), SNOW_SHADE: (196, 208, 236), SNOW_DEEP: (160, 174, 216), SNOW_WHITE: (248, 250, 255),
    RIM: (120, 136, 192), SPARKLE: (176, 214, 240), ROCK: (104, 100, 120), ROCK_LIGHT: (152, 148, 168),
}
NIGHT = {
    SKY: (40, 48, 88), SKY_LOW: (56, 66, 108), HILL: (64, 76, 120), HILL_SNOW: (112, 128, 176),
    PINE_DARK: (16, 40, 56), PINE: (32, 64, 80), PINE_FROST: (80, 112, 136),
    SNOW: (128, 144, 192), SNOW_SHADE: (104, 120, 172), SNOW_DEEP: (80, 94, 148), SNOW_WHITE: (160, 176, 220),
    RIM: (56, 64, 112), SPARKLE: (184, 208, 248), ROCK: (48, 48, 72), ROCK_LIGHT: (80, 80, 108),
}

W = H = 256
OPPONENT = (176, 65, 62, 17)   # centre x, centre y, radius x, radius y (as orchid_grass)
PLAYER = (66, 118, 66, 21)
HORIZON = 40                   # first row of the snowfield


def draw():
    px = [[SNOW] * W for _ in range(H)]

    def put(x, y, c):
        if 0 <= y < H:
            px[y][x % W] = c

    # sky: two bands with a dithered seam, like the vanilla flat backgrounds
    for y in range(HORIZON):
        for x in range(W):
            px[y][x] = SKY if y < 12 or (y < 16 and (x + y) % 2) else SKY_LOW

    # far hills, a sum of sines whose periods divide 256 so the strip wraps
    def hill(x):
        return 24 - 6 * math.sin(2 * math.pi * x / 128 + 1) - 3 * math.sin(2 * math.pi * x / 64 + 0.4) \
            - 2 * math.sin(2 * math.pi * x / 32)
    for x in range(W):
        top = round(hill(x))
        for y in range(top, HORIZON):
            px[y][x] = HILL_SNOW if y < top + 2 else HILL

    # a frosted pine line: a dark back row every 8 px, a taller front row every 16 px between them
    def pine(xc, base, h, half_max, back):
        top = base - h
        for y in range(top, base):
            half = 1 + (y - top) * half_max // h
            tier = (y - top) % 4
            for dx in range(-half, half + 1):
                if back:
                    c = PINE_FROST if tier == 0 and abs(dx) < half - 1 else PINE_DARK
                else:
                    c = PINE_FROST if tier == 0 and abs(dx) < half else PINE if dx < 0 else PINE_DARK
                    if abs(dx) == half and tier >= 2:
                        c = PINE_FROST   # snow on the tips of each tier
                put(xc + dx, y, c)
        put(xc, top - 1, SNOW_WHITE if not back else PINE_FROST)
    for x0 in range(0, W, 8):
        pine(x0 + 4, HORIZON - 3, 9 + (x0 // 8) % 2 * 2, 4, True)
    for i, x0 in enumerate(range(0, W, 16)):
        pine(x0 + 8, HORIZON - 1, 16 if i % 2 == 0 else 13, 6, False)
    for x in range(W):
        bump = 1 if (x // 8) % 3 == 0 else 0
        for y in range(HORIZON - 3 - bump, HORIZON):
            px[y][x] = SNOW_WHITE if y == HORIZON - 3 - bump else SNOW
        px[HORIZON][x] = SNOW_SHADE if x % 4 else SNOW

    # the field: soft drift streaks and sparkles on a fixed tile grid (few unique tiles)
    rnd = random.Random(5)
    streak = [(0, 0, SNOW_SHADE), (1, 0, SNOW_SHADE), (2, 0, SNOW_SHADE), (3, -1, SNOW_WHITE), (4, -1, SNOW_WHITE)]
    small = [(0, 0, SNOW_SHADE), (1, 0, SNOW_SHADE), (2, -1, SNOW_WHITE)]
    glint = [(0, 0, SPARKLE)]
    for ty in range(HORIZON // 8 + 1, H // 8):
        for tx in range(W // 8):
            r = rnd.random()
            shape = streak if r < 0.10 else small if r < 0.22 else glint if r < 0.30 else None
            if shape:
                for dx, dy, c in shape:
                    put(tx * 8 + 2 + dx, ty * 8 + 4 + dy, c)

    def platform(cx, cy, rx, ry, seed):
        rnd = random.Random(seed)
        # shadowed lip under the mound
        for y in range(cy - ry - 2, cy + ry + 4):
            for x in range(cx - rx - 2, cx + rx + 3):
                e = ((x - cx) / (rx + 1.5)) ** 2 + ((y - cy - 2) / (ry + 1.5)) ** 2
                if e <= 1 and y > cy:
                    put(x, y, SNOW_DEEP)
        for y in range(cy - ry, cy + ry + 1):
            for x in range(cx - rx, cx + rx + 1):
                e = ((x - cx) / rx) ** 2 + ((y - cy) / ry) ** 2
                if e > 1:
                    continue
                # light from the upper left: bright cap, then base snow, then the shaded front
                d = ((x - cx + rx * 0.25) / rx) ** 2 + ((y - cy + ry * 0.35) / ry) ** 2
                c = SNOW_WHITE if d < 0.30 else SNOW if d < 0.75 else SNOW_SHADE
                if e > 0.86:
                    c = RIM if y > cy else SNOW_WHITE if y < cy - ry * 0.5 else SNOW_SHADE
                put(x, y, c)
        # rocks and frosted tufts poking out of the rim
        for k in range(10):
            a = rnd.uniform(0.15, math.pi - 0.15) if k < 6 else rnd.uniform(math.pi + 0.3, 2 * math.pi - 0.3)
            x = round(cx + rx * math.cos(a))
            y = round(cy + ry * math.sin(a))
            if k % 3 == 0:
                for dx, dy, c in ((0, 0, ROCK), (1, 0, ROCK), (-1, 0, ROCK), (0, -1, ROCK_LIGHT), (1, -1, ROCK_LIGHT),
                                  (-1, -1, SNOW_WHITE), (0, -2, SNOW_WHITE)):
                    put(x + dx, y + dy, c)
            else:
                for dx, dy, c in ((0, 0, PINE), (0, -1, PINE_FROST), (-1, -1, PINE_FROST), (1, -2, PINE_FROST),
                                  (-1, 0, PINE_DARK)):
                    put(x + dx, y + dy, c)

    platform(*OPPONENT, seed=1)
    platform(*PLAYER, seed=2)
    return px


def tileize(px):
    tiles, index, tilemap = [], {}, []
    for ty in range(32):
        for tx in range(32):
            t = tuple(tuple(px[ty * 8 + y][tx * 8 + x] for x in range(8)) for y in range(8))
            for hf in (0, 1):
                for vf in (0, 1):
                    v = t[::-1] if vf else t
                    v = tuple(r[::-1] for r in v) if hf else v
                    if v in index:
                        tilemap.append(index[v] | hf << 10 | vf << 11 | 2 << 12)
                        break
                else:
                    continue
                break
            else:
                index[t] = len(tiles)
                tiles.append(t)
                tilemap.append(index[t] | 2 << 12)
    return tiles, tilemap


def write_palette(path, colours):
    entry = open(ENTRY_PALETTE).read().splitlines()[3:3 + 48]
    rows = ['0 0 0'] + ['%d %d %d' % colours[i] for i in range(1, 16)] + entry[16:48]
    open(path, 'w', newline='\r\n').write('JASC-PAL\n0100\n48\n' + '\n'.join(rows) + '\n')


def main():
    px = draw()
    tiles, tilemap = tileize(px)
    cols = 16
    sheet = Image.new('P', (cols * 8, -(-len(tiles) // cols) * 8), 0)
    sheet.putpalette([v for i in range(16) for v in (DAY[i] if i else (0, 0, 0))])
    sp = sheet.load()
    for n, t in enumerate(tiles):
        for y in range(8):
            for x in range(8):
                sp[(n % cols) * 8 + x, (n // cols) * 8 + y] = t[y][x]
    os.makedirs(OUT, exist_ok=True)
    sheet.save(os.path.join(OUT, 'tiles.png'))
    # 64x32 map = two identical 32x32 screenblocks
    open(os.path.join(OUT, 'map.bin'), 'wb').write(struct.pack('<2048H', *(tilemap + tilemap)))
    write_palette(os.path.join(OUT, 'palette.pal'), DAY)
    write_palette(os.path.join(OUT, 'palette_night.pal'), NIGHT)
    print('orchid_snow: %d tiles' % len(tiles))


if __name__ == '__main__':
    main()
