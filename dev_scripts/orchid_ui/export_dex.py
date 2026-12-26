"""
Round 3 Pokédex assets the Habitats pages (src/pokedex_habitats.c) still use, and the helpers
export_habitats.py shares. The Pokédex screens themselves moved to the BW2 look in U1f
(export_dex_bw2.py, graphics/pokedex/bw2/).

Writes (all under the repo root):
  graphics/pokedex/orchid/screen.pal      48 colours: pal 0 kit (+ ball red), pal 1 gold selected, pal 2 grid
  graphics/pokedex/orchid/ball.png        8x8 caught marker, kit roles (blitted into text windows)

usage: export_dex.py
"""
import os
from PIL import Image
from kit import *
import dex_ext as D
import mock_dex as M
from backdrop import GRID_PAL, grid_tile_image

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
P = lambda *p: os.path.join(ROOT, *p)
OUT = P("graphics", "pokedex", "orchid")


def save_indexed(im, path, pal):
    flat = [c for rgb in pal for c in rgb]
    out = im.copy()
    out.putpalette(flat + [0] * (768 - len(flat)))
    out.save(path, transparency=0)


def pad16(pal):
    return list(pal) + [(0, 0, 0)] * (16 - len(pal))


def grid_tiles():
    g = grid_tile_image()
    gpx = g.load()
    out = []
    for ty in range(2):
        for tx in range(2):
            out.append(tuple(gpx[tx * 8 + x, ty * 8 + y] for y in range(8) for x in range(8)))
    return out


BASE = [tuple([0] * 64)] + grid_tiles()


def cells(tm):
    """30x20 tilemap list -> 32x32 cell list."""
    c = [None] * (32 * 32)
    for i, item in enumerate(tm):
        c[(i // 30) * 32 + i % 30] = item
    return c


def export():
    os.makedirs(OUT, exist_ok=True)
    pal = D.dex_palette(D.HAB_THEME)
    sel = D.selected(pal)
    write_jasc(os.path.join(OUT, "screen.pal"), pad16(pal) + pad16(sel) + pad16(D.HAB_GRID_PAL))
    ball = M.sheet(D.HAB_THEME).crop((0, 0, 8, 8))
    D.caught_ball(Canvas(ball), 0, 0)
    save_indexed(ball, os.path.join(OUT, "ball.png"), pal)


if __name__ == "__main__":
    export()
