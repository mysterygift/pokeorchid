"""The crane's moving parts, drawn as sprites over the map: cab, jib in any direction, trolley, cable and spreader.

The column is three blocks high, the cab sits on it and the jib runs out four cells at 64 px above the floor, so it clears a
container raised to the top. Matte amber and steel from the Cold Storage container palette."""
import math

from PIL import Image

import art

C = art.A.C_AMBER
REACH, HIGH = 64, 66                                      # px: jib length, height of its top above the floor


def girder(im, x0, y0, dx, dy, n):
    """a box girder seen from above: n px from (x0, y0) along (dx, dy), 8 px wide, with its near side below when it runs across"""
    px = im.load()

    def put(x, y, c):
        if 0 <= x < im.width and 0 <= y < im.height:
            px[x, y] = C[c] + (255,)
    if dy == 0:
        for i in range(n):
            x = x0 + dx * i
            for k, c in enumerate("25432"):
                put(x, y0 - 4 + k, c)
            for k in range(5):                            # the lattice side
                put(x, y0 + 1 + k, "K" if k == 4 else "4" if k == 3 else "1" if (i + k) % 6 in (0, 1) or (i - k) % 6 == 0 else "3")
        put(x0 + dx * n, y0, "K")
    else:
        for i in range(n):
            y = y0 + dy * i
            for k, c in enumerate("25433332K"):
                put(x0 - 4 + k, y, c)
            if i % 6 < 2:
                for k in range(3, 7):
                    put(x0 - 4 + k, y, "1" if i % 6 else "2")
        if dy > 0:
            for k in range(4):
                for x in range(-4, 5):
                    put(x0 + x, y0 + n + k, "K" if k == 3 or x in (-4, 4) else "2")


def cab(im, cx, cy):
    """turntable and cab on the column's head"""
    px = im.load()
    rows = ["....222222222222....", "...25555555555552...", "..2555444444444442K.", "..254444444444443K..", "..25444444444444 3K.", "..2544dddddddd4443K.",
            "..254dWllllllid443K.", "..254dlllllliid443K.", "..254diiiiiiiid443K.", "..2544dddddddd4443K.", "..2333333333333332K.", "..1111111111111111K.", "...KKKKKKKKKKKKKK..."]
    for j, r in enumerate(rows):
        for i, ch in enumerate(r.replace(" ", "4")):
            if ch != ".":
                x, y = cx - 10 + i, cy + j
                if 0 <= x < im.width and 0 <= y < im.height:
                    px[x, y] = C[ch] + (255,)


def draw(im, w, s, i, sky, angle=None):
    c = w.cr[i]
    mx, my, (bx, by, lv, _) = c["x"], c["y"], c["p"][s["pose"][i]]
    head = 0 if by < my else 2 if by > my else 1 if bx > mx else 3
    x, y = mx * 16 + 8, (my + sky) * 16 + 8 - HIGH + 16 - 8        # the jib's root
    dx, dy = ((0, -1), (1, 0), (0, 1), (-1, 0))[head]
    parts = []
    if dy <= 0:
        parts.append(lambda: girder(im, x, y, dx, dy, REACH + 6))
    parts.append(lambda: girder(im, x, y, -dx, -dy, 16))
    parts.append(lambda: cab(im, x, y - 10))
    if dy > 0:
        parts = [parts[0], parts[1], lambda: girder(im, x, y + 2, dx, dy, REACH + 4)]
    for p in parts:
        p()
    hx, hy = x + dx * REACH, y + dy * REACH
    bottom = (by + sky) * 16 - (lv + 1) * 16 + 8                     # the spreader grips the roof's middle
    px = im.load()
    for yy in range(hy + (6 if dy <= 0 else 10), max(bottom, hy + 8)):  # two cables
        for xx in (hx - 3, hx + 2):
            if 0 <= xx < im.width and 0 <= yy < im.height:
                px[xx, yy] = C["n"] + (255,)
    for yy, c in ((0, "l"), (1, "M"), (2, "d"), (3, "K")):              # the spreader
        for xx in range(-6, 7):
            if 0 <= hx + xx < im.width and 0 <= bottom + yy < im.height:
                px[hx + xx, bottom + yy] = C[c if abs(xx) < 6 else "K"] + (255,)
