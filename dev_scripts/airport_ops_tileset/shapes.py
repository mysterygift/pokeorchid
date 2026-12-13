"""Shapes both rooms share. Everything is a footprint seen from above, pulled upwards (tile_depth/depth.py): whole top
face first, then the front. Light from the top left; outlines are darker shades of the thing's own colour."""
from kit import Art, C, depth

extrude, oval, slab = depth.extrude, depth.oval, depth.slab


def box(a, x, y, w, d, h, top, side, lit, dark, lip=None, r=1):
    """w wide, d deep (the top face's height on screen), h tall: covers y .. y+d+h-1"""
    return extrude(a, x, y, slab(w, d, r), h - 1, top, side, lit, dark, lip=lip)


def hbox(a, x, y, w, d, h, top, front, lit, dark, lip):
    """the same, square-cornered, with the front in bands from the top: front = [(rows, colour), ...]"""
    a.rect(x, y, x + w - 1, y + d + h - 1, dark)
    a.rect(x, y, x + w - 2, y, lit).rect(x, y, x, y + d + h - 2, lit)
    a.rect(x + 1, y + 1, x + w - 2, y + d - 2, top).rect(x + 1, y + d - 1, x + w - 2, y + d - 1, lip)
    yy = y + d
    for n, c in front:
        a.rect(x + 1, yy, x + w - 2, yy + n - 1, c)
        yy += n
    return a


def shade(a, x0, y0, x1, y1, c, reach=2):
    """shadow on the floor to the right of and below a solid standing on x0..x1, y0..y1 (call before drawing it)"""
    for x, y in depth.ground_shadow(x0, y0, x1, y1, reach):
        a.put(x, y, c)
    return a


def rows(a, x, y, text, cols):
    """little drawings: one letter a pixel"""
    for j, r in enumerate(text.split()):
        for i, ch in enumerate(r):
            if ch != ".":
                a.put(x + i, y + j, cols[ch])
    return a
