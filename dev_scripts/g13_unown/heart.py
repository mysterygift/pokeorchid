"""G13: the Heart, the room under Viapois Chamber, made from the chambers' own metatiles (no new art except the light),
and where the letter tablets go in each chamber. Shared by mockups.py and the installer.

The Heart is Viapois Chamber's outer walls with the maze taken out: its columns 0-2, 6-16 and 20-22 (so four niches,
symmetrical about the middle) and its rows 0-2, then plain floor, then the door row and the bottom wall.
"""
import os
import sys

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import art as A        # noqa: E402
import maprender as M  # noqa: E402

COLS = [0, 1, 2] + list(range(6, 17)) + [20, 21, 22]
W, H = len(COLS), 12
NICHES = [COLS.index(c) for c in (6, 9, 13, 16)]
LIGHT = (8, 6)                                     # middle of the 3 x 3 light
DOOR = (8, 10)                                     # warp back up to Viapois (the lit gap by the bottom wall)
# the ring, clockwise from the top; every leg is three steps
RING = [(8, 3), (10, 4), (11, 6), (10, 8), (8, 9), (6, 8), (5, 6), (6, 4)]
PLAIN = 0x3C9


def blocks():
    """the Heart's map.bin as a list of u16 (metatile | collision << 10 | elevation << 12)"""
    lay, w, h, b = M.layout("LAYOUT_SEVEN_ISLAND_TANOBY_RUINS_VIAPOIS_CHAMBER")
    src = lambda x, y: b[y * w + x]
    out = []
    for y in range(H):
        sy = y if y < 3 else 16 if y == H - 1 else 15
        for x in COLS:
            v = src(x, sy)
            if 3 <= y < H - 2 and x == 11:      # the light under the door only shows by the door
                v = src(10, 15)
            out.append(v)
    return out


def light_cells():
    return [(LIGHT[0] - 1 + i, LIGHT[1] - 1 + j) for j in range(3) for i in range(3)]


def render(v, lit=True):
    ts = M.Pair("gTileset_General", "gTileset_TanobyChamber")
    im = Image.new("RGB", (W * 16, H * 16))
    for i, c in enumerate(blocks()):
        im.paste(ts.metatile(c & 0x3FF), ((i % W) * 16, (i // W) * 16))
    for x in NICHES:                                # the Heart's niches are always lit
        im.paste(A.niche_top(v), (x * 16, 0))
        im.paste(A.niche("VIAPOIS", v), (x * 16, 16))
    if lit:
        im.paste(A.light(v), ((LIGHT[0] - 1) * 16, (LIGHT[1] - 1) * 16))
    return im


def tablet_cells(chamber):
    """plain wall faces (0x3D3, 0x3D4) in the eye slab's own wall, nearest the slab first, then the walls above and
    below it; as many as the chamber has letters"""
    lay, w, h, b = M.layout(f"LAYOUT_SEVEN_ISLAND_TANOBY_RUINS_{chamber}_CHAMBER")
    eye = [(i % w, i // w) for i, v in enumerate(b) if v & 0x3FF == A.EYE_SLAB]
    ex = sum(x for x, _ in eye) / len(eye)
    ey = eye[0][1]
    cand = [(i % w, i // w) for i, v in enumerate(b) if v & 0x3FF in (0x3D3, 0x3D4)]
    cand.sort(key=lambda c: (c[1] != ey, abs(c[1] - ey), abs(c[0] - ex), c[0]))
    picked = []
    for c in cand:
        if all(abs(c[0] - p[0]) > 1 or c[1] != p[1] for p in picked):   # never two side by side
            picked.append(c)
        if len(picked) == len(A.LETTERS[chamber]):
            break
    return sorted(picked, key=lambda c: (c[1], c[0]))
