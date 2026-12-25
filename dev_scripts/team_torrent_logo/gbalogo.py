"""Shared helpers for the Team Torrent logo mockups.

Reads and writes battle-transition logos the way src/battle_transition.c uses
them: a 64-px-wide 4bpp tileset PNG (palette = evil_team.pal, loaded into BG
palette 15) plus a 32x32 tilemap .bin (u16 entries: tile | hflip<<10 |
vflip<<11 | pal<<12). Only the top 30x20 entries are on screen (240x160).
Mockups only: nothing here writes into graphics/.
"""
import os, struct
from PIL import Image

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
TRANS = os.path.join(ROOT, 'graphics', 'battle_transitions')
OUT = os.path.dirname(os.path.abspath(__file__))
PY = '/Users/arandavies/Documents/pokedev/.venv/bin/python'


def read_jasc(path):
    lines = open(path).read().split('\n')
    n = int(lines[2])
    return [tuple(int(v) for v in lines[3 + i].split()) for i in range(n)]


EVIL = read_jasc(os.path.join(TRANS, 'evil_team.pal'))


def load_logo(name):
    """Return a 240x160 index grid (list of lists) of the logo as shown."""
    ts = Image.open(os.path.join(TRANS, name + '.png'))
    w, h = ts.size
    tpx = ts.load()
    data = open(os.path.join(TRANS, name + '.bin'), 'rb').read()
    ent = struct.unpack('<1024H', data)
    grid = [[0] * 240 for _ in range(160)]
    for ty in range(20):
        for tx in range(30):
            e = ent[ty * 32 + tx]
            t = e & 0x3FF
            hf = (e >> 10) & 1
            vf = (e >> 11) & 1
            sx, sy = (t % (w // 8)) * 8, (t // (w // 8)) * 8
            for y in range(8):
                for x in range(8):
                    xx = 7 - x if hf else x
                    yy = 7 - y if vf else y
                    grid[ty * 8 + y][tx * 8 + x] = tpx[sx + xx, sy + yy]
    return grid


def grid_to_image(grid, pal=EVIL, bg=None):
    h, w = len(grid), len(grid[0])
    im = Image.new('RGB', (w, h))
    p = im.load()
    for y in range(h):
        for x in range(w):
            i = grid[y][x]
            if i == 0 and bg is not None:
                p[x, y] = bg
            else:
                p[x, y] = pal[i]
    return im


def pack(grid):
    """Pack a 240x160 index grid into (tiles, tilemap entries) with h/v flip
    dedup, tile 0 blank, palette 15, the way team_aqua.bin is built."""
    tiles = [tuple([0] * 64)]
    index = {tiles[0]: (0, 0, 0)}

    def variants(t):
        rows = [t[i * 8:(i + 1) * 8] for i in range(8)]
        hf = tuple(v for r in rows for v in r[::-1])
        vf = tuple(v for r in rows[::-1] for v in r)
        hvf = tuple(v for r in rows[::-1] for v in r[::-1])
        return [(t, 0, 0), (hf, 1, 0), (vf, 0, 1), (hvf, 1, 1)]

    ent = [0] * 1024
    for ty in range(20):
        for tx in range(30):
            t = tuple(grid[ty * 8 + y][tx * 8 + x] for y in range(8) for x in range(8))
            if t in index:
                i, h, v = index[t]
            else:
                i = len(tiles)
                tiles.append(t)
                for vt, h2, v2 in variants(t):
                    index.setdefault(vt, (i, h2, v2))
                h = v = 0
            ent[ty * 32 + tx] = i | (h << 10) | (v << 11) | (15 << 12)
    return tiles, ent


def write_tileset(tiles, path, pal=EVIL):
    rows = (len(tiles) + 7) // 8
    im = Image.new('P', (64, rows * 8), 0)
    im.putpalette([c for rgb in pal for c in rgb])
    p = im.load()
    for n, t in enumerate(tiles):
        sx, sy = (n % 8) * 8, (n // 8) * 8
        for i, v in enumerate(t):
            p[sx + i % 8, sy + i // 8] = v
    im.save(path)


def write_bin(ent, path):
    open(path, 'wb').write(struct.pack('<1024H', *ent))
