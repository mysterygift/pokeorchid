#!/usr/bin/env python3
"""Orchid snow: graphics/weather/snowstorm.png, the art of WEATHER_SNOW_HEAVY.

Laid out like graphics/weather/sandstorm.png, whose code heavy snow reuses: a 64x64 sheet of flakes that tiles
seamlessly (20 copies cover the screen and scroll with the wind), then a 32x32 flurry in tiles 64-79 (the
sand swirls' slot; as a 32x32 sprite its 4x4 tiles sit row-major in the 8-tile-wide sheet).

    python3 dev_scripts/snow_tileset/snowstorm.py   (needs Pillow)
"""
import math
import os
import random

from PIL import Image

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
PAL = [(0, 0, 0), (248, 248, 248), (224, 232, 248), (192, 200, 232), (160, 168, 208)]
PAL += [(0, 0, 0)] * (16 - len(PAL))
W, L, M, S = 1, 2, 3, 4  # white, light, mid, shade

# flake shapes: (dx, dy, colour)
BIG = [(0, 0, W), (-1, 0, L), (1, 0, L), (0, -1, L), (0, 1, L), (-1, -1, S), (1, 1, S)]   # a soft plus
MED = [(0, 0, W), (1, 0, L), (0, 1, L), (1, 1, M)]                                         # 2x2
STREAK = [(0, 0, W), (-1, 1, M)]                                                           # wind-blown speck
ROUND = [(0, 0, W), (1, 0, W), (0, 1, W), (1, 1, W), (-1, 0, L), (2, 0, L), (-1, 1, L), (2, 1, L),
         (0, -1, L), (1, -1, L), (0, 2, M), (1, 2, M)]                                     # a near flake, 4x4
DOT = [(0, 0, W)]
DIM = [(0, 0, L)]


def scatter(size, counts, seed, min_dist):
    rnd = random.Random(seed)
    placed = []
    for shape, n in counts:
        for _ in range(n):
            for _try in range(200):
                x, y = rnd.randrange(size), rnd.randrange(size)
                if all(min((x - px) % size, (px - x) % size) ** 2 + min((y - py) % size, (py - y) % size) ** 2
                       >= min_dist ** 2 for px, py in placed):
                    break
            placed.append((x, y))
            yield shape, x, y


def draw(px, ox, oy, size, flakes, wrap=True):
    for shape, x, y in flakes:
        for dx, dy, c in shape:
            X, Y = x + dx, y + dy
            if wrap:
                X, Y = X % size, Y % size
            elif not (0 <= X < size and 0 <= Y < size):
                continue
            if px[ox + X, oy + Y] in (0, S, M) or c == W:
                px[ox + X, oy + Y] = c


def main():
    img = Image.new('P', (64, 80), 0)
    img.putpalette([v for c in PAL for v in c])
    px = img.load()
    draw(px, 0, 0, 64, scatter(64, [(ROUND, 3), (BIG, 6), (MED, 12), (STREAK, 12), (DOT, 14), (DIM, 6)], 216, 7))

    # flurry: flakes round a loose spiral, drawn into a 32x32 buffer, then into tiles 64-79
    flurry = Image.new('P', (32, 32), 0)
    fpx = flurry.load()
    rnd = random.Random(217)
    flakes = []
    for i in range(14):
        a = i * 2.4
        r = 3 + i * 0.85
        x, y = int(16 + r * math.cos(a)), int(16 + r * math.sin(a))
        flakes.append((BIG if i % 5 == 0 else MED if i % 3 == 0 else rnd.choice([DOT, STREAK]), x, y))
    draw(fpx, 0, 0, 32, flakes, wrap=False)
    for k in range(16):
        sx, sy = (k % 4) * 8, (k // 4) * 8
        tx, ty = k % 8, 8 + k // 8
        for y in range(8):
            for x in range(8):
                px[tx * 8 + x, ty * 8 + y] = fpx[sx + x, sy + y]
    img.save(os.path.join(ROOT, 'graphics/weather/snowstorm.png'))


if __name__ == '__main__':
    main()
