"""The studio camera on its pedestal, seen from behind and above: the only new drawing in the studio.

16 x 24 px: lens barrel going away from you, the body's top face, the back with its viewfinder and red tally light,
a pan handle, the column and a round dolly base. Roles are mapped to each room's own palette, so the same drawing
uses one palette per tile and no colours the room doesn't already have.
"""
ART = [
    "................",
    ".....KKKKKK.....",
    "....KLLLLLMK....",
    "....KMMMMMMK....",
    "...KKKKKKKKKK...",
    "..KLLLLLLLLLLK..",
    "..KLWLLLLLLLMK..",
    "..KLLLLLLLLLMK..",
    "..KMMMMMMMMMMK..",
    "..KMKKKKMMRMMKK.",
    "..KMKGGKMMMMMK.K",
    "..KMKKKKMMMMMK.K",
    "..KKKKKKKKKKKK.K",
    "......KLMK....KK",
    "......KLMK......",
    "......KLMK......",
    "......KLMK......",
    "....KKKLMKKK....",
    "..KKLLLLLLLMKK..",
    ".KLLLLLLLLLLLMK.",
    ".KMMMMMMMMMMMMK.",
    "..KKKKKKKKKKKK..",
    "..K..........K..",
    "................",
]


def camera_tiles(roles, art=ART):
    """{(col, row): 64 indices} for the 2 x 3 tiles of the drawing."""
    out = {}
    for ty in range(3):
        for tx in range(2):
            out[tx, ty] = tuple(roles.get(art[ty * 8 + j][tx * 8 + i], 0) if art[ty * 8 + j][tx * 8 + i] != "." else 0
                                for j in range(8) for i in range(8))
    return out


# ------------------------------------------------------------------ second pass: built as solids (depth.Stage)
import os as _os
import sys as _sys

_sys.path.insert(0, _os.path.join(_os.path.dirname(_os.path.abspath(__file__)), "..", "tile_depth"))
import depth  # noqa: E402

# Building primary palette 2 (loaded in every interior): 2 ink, 3 dark, 4 mid-dark, 5 mid, 6 light, 7 pale, 9 glass, 14 amber
PAL2 = dict(K=2, D=3, M=4, N=5, L=6, P=7, G=9, A=14, B=8)


class Art:
    def __init__(self, w, h):
        self.w, self.h = w, h
        self.px = [[None] * w for _ in range(h)]

    def put(self, x, y, c):
        if 0 <= x < self.w and 0 <= y < self.h:
            self.px[y][x] = c


def solid(face=True):
    """16 x 32: a dark camera body on a pan head, a lens and matte box going away from you, a round column, a
    three-wheeled dolly. Plan x across, y towards you, z up; Stage puts screen row = 28 + y - z."""
    a = Art(16, 32)
    st = depth.Stage(a, 28)
    # dolly: a low round base, two wheels peeping out at its sides
    depth.turned(st, 8, 0, [5.8, 5.8, 5.2], 1, ["P", "L", "N", "M"], squash=.55)
    for x in (2, 13):
        st.dot(x, 1, 0, "K")
    # short column and pan head
    depth.turned(st, 8, 0, [1.6] * 4, 4, ["L", "N", "M", "D"])
    depth.turned(st, 8, -1, [3.2, 3.2], 7, ["N", "M", "D", "K"])
    # body: wide box, corners cut so its sides show; lit top with a pale lip where it turns over, mid back, dark right
    body = depth.chamfer(1, 14, -3, 1, 1)
    st.block(body, 9, 16, lambda x, y: "P" if y == 1 else "L" if x < 6 else "N",
             lambda x, z, f: {"l": "N", "f": "M", "r": "D"}[f])
    # lens barrel going away, then the matte box at its far end
    depth.tube(st, 8, -3, 13, -90, 5, 2.4, ["L", "N", "M", "D"])
    st.block(depth.chamfer(3, 12, -8, -7, 1), 10, 17, lambda x, y: "N" if x < 8 else "M",
             lambda x, z, f: {"l": "M", "f": "D", "r": "D"}[f])
    if face:
        # viewfinder on the back, facing you, and the amber tally lamp on the top
        st.flat(3, 1, 15, "KKKKKK KGGGGK KGPGGK KKKKKK", dict(K="K", G="G", P="P"))
        st.dot(12, -2, 16, "A")
        st.dot(13, -2, 16, "A")
    # pan bars from both back corners, angled down towards you
    for i in range(3):
        for x0, d in ((1, -1), (14, 1)):
            st.dot(x0 + d * (i + 1), 1, 12 - i, "K")
    depth.sel_out(a, {c: "K" for c in "MDNLP"}, {"M": "N", "D": "M"}, thin=1)
    return a


def camera_tiles2(roles=PAL2):
    """{(col, row): 64 indices} for the 2 x 4 tiles of the solid camera."""
    a = solid()
    out = {}
    for ty in range(4):
        for tx in range(2):
            out[tx, ty] = tuple(roles[a.px[ty * 8 + j][tx * 8 + i]] if a.px[ty * 8 + j][tx * 8 + i] else 0
                                for j in range(8) for i in range(8))
    return out
