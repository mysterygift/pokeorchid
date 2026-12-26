"""The owner's street furniture sheet (supplied_sheet.png, 2026-12-26), cut into metatile pieces.

The sheet is drawn at 2x (every pixel a 2x2 block): it is halved first, then it lines up on a 16 px metatile grid.
At 1x the kit is modular, one metatile per piece:

    T double:      [left end][junction][right end] / [post] / [base]        (3x3, five cells drawn)
    overhang left: [left end][elbow L] / [pole] / [pole foot]              (head and elbow from the T row)
    overhang right:[elbow R][right end] / [pole] / [pole foot]
    cone:          one cell

The red-crossed squares on the sheet are the empty cells under the elbows, where the pole goes. Pixels are used
as they are; only their placement in cells is ours. Shadows on the sheet are 50% black (alpha 128): they are
returned as SHADOW and drawn on the ground in the ground's own darker shade.
"""
import os

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
SHADOW = "shadow"

# 1x sheet cells (x, y of the 16x16 cell)
CELLS = {
    "t_left": (64, 112), "t_mid": (80, 112), "t_right": (96, 112), "t_post": (80, 128), "t_base": (80, 144),
    "elbow_l": (64, 128), "elbow_r": (96, 128),
    "pole_top": (48, 112), "pole": (48, 128), "pole_foot": (48, 144),
    "head1": (112, 112), "head2": (112, 128), "head3": (112, 144),
    "cone": (112, 192),
}

# lamp layouts: (col, row) -> cell name; the base (collision) cell is listed in BASE
LAMPS = {
    "T double": {(0, 0): "t_left", (1, 0): "t_mid", (2, 0): "t_right", (1, 1): "t_post", (1, 2): "t_base"},
    "overhang left": {(0, 0): "t_left", (1, 0): "elbow_l", (1, 1): "pole", (1, 2): "pole_foot"},
    "overhang right": {(0, 0): "elbow_r", (1, 0): "t_right", (0, 1): "pole", (0, 2): "pole_foot"},
}
BASE = {"T double": (1, 2), "overhang left": (1, 2), "overhang right": (0, 2)}

# supplied colours by role (luminance order within each group)
METAL = [(64, 72, 104), (88, 88, 112), (111, 112, 132), (160, 148, 167), (184, 174, 189)]
GLASS = [(144, 160, 176), (176, 200, 208), (248, 248, 248)]   # darkest is the rim; the other two light up
GLASS_LIT = [(176, 200, 208), (248, 248, 248)]
CONE = [(64, 72, 104), (200, 112, 72), (232, 168, 80), (232, 208, 80), (208, 200, 224), (240, 248, 248)]


def sheet_1x():
    big = Image.open(os.path.join(HERE, "supplied_sheet.png")).convert("RGBA")
    w, h = big.width // 2, big.height // 2
    small = Image.new("RGBA", (w, h))
    sp, bp = small.load(), big.load()
    for y in range(h):
        for x in range(w):
            sp[x, y] = bp[2 * x, 2 * y]
    return small


_SHEET = None


def cell(name):
    """16x16 grid of None / SHADOW / (r, g, b)."""
    global _SHEET
    if _SHEET is None:
        _SHEET = sheet_1x()
    x0, y0 = CELLS[name]
    px = _SHEET.load()
    out = []
    for y in range(16):
        row = []
        for x in range(16):
            r, g, b, a = px[x0 + x, y0 + y]
            if a == 0 or (r, g, b) in ((255, 0, 0), (255, 255, 255)):   # transparent or the sheet's red-cross squares
                row.append(None)
            elif a < 255:
                row.append(SHADOW)
            else:
                row.append((r, g, b))
        out.append(row)
    return out


def lamp(kind):
    """{(col, row): 16x16 grid} for one lamp."""
    return {pos: cell(name) for pos, name in LAMPS[kind].items()}


def colours(grids):
    s = set()
    for g in grids:
        for row in g:
            for c in row:
                if c not in (None, SHADOW):
                    s.add(c)
    return s
