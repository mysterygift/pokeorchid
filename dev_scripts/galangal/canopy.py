"""The canopy: the owner's Eterna Forest picture (supplied/eterna_canopy.png), cut as is and resampled to GBA pixels.

The supplied copy is scaled and compressed (5,878 colours), so every pixel goes to the nearest of its three colours: the shade, the
ring and the light. It is resampled to 0.69 of its size (371 x 270 -> 256 x 186), so its blobs are 20 to 50 GBA pixels across.

Two ways of putting it in the game, simulated here:
  A  the blobs (light and ring) are an OBJ window. Outside it the map and the people are shaded green (a palette tint); inside it
     the GBA's lighten effect (BLDY) brightens them. People walking through a patch light up. One edge only: the ring isn't drawn.
  B  the picture itself as semi-transparent sprites over the map, ring and all. People are drawn over it, untinted.
"""
import os
from PIL import Image
HERE = os.path.dirname(os.path.abspath(__file__))
SRC = os.path.join(HERE, 'supplied', 'eterna_canopy.png')
SHADE, LIGHT = (47, 105, 72), (203, 252, 231)


def classes(scale=0.69):
    im = Image.open(SRC).convert('RGB'); px = im.load()
    ring = None
    # the ring: the most common colour that is neither of the other two
    from collections import Counter
    c = Counter()
    for y in range(im.height):
        for x in range(im.width):
            p = px[x, y]
            if min(sum((a - b) ** 2 for a, b in zip(p, q)) for q in (SHADE, LIGHT)) > 2500: c[tuple(v // 8 * 8 for v in p)] += 1
    ring = c.most_common(1)[0][0]
    cols = (SHADE, ring, LIGHT)
    w, h = round(im.width * scale), round(im.height * scale)
    out = [[0] * w for _ in range(h)]
    for y in range(h):
        for x in range(w):
            p = px[min(im.width - 1, int((x + .5) / scale)), min(im.height - 1, int((y + .5) / scale))]
            out[y][x] = min(range(3), key=lambda k: sum((a - b) ** 2 for a, b in zip(p, cols[k])))
    return out, cols


def tint(c, k=(0.62, 0.78, 0.66)):
    """A's shade: the palette tint outside the patches"""
    return tuple(int(v * f) for v, f in zip(c, k))


def lighten(c, y=4):
    """BLDY lighten, as the GBA does it on 5-bit colour"""
    return tuple(min(255, ((v >> 3) + ((31 - (v >> 3)) * y >> 4)) << 3) for v in c)


def apply_a(im, ox=0, oy=0):
    """im: the map with people drawn on. ox, oy: where the camera is, in pixels, so the patches stay put on the ground"""
    cl, _ = classes(); h, w = len(cl), len(cl[0]); o = im.convert('RGB').copy(); p = o.load()
    for y in range(o.height):
        for x in range(o.width):
            k = cl[(y + oy) % h][(x + ox) % w]
            c = tint(p[x, y])
            p[x, y] = lighten(c) if k else c
    return o


def apply_b(im, people=None, alpha=(0.42, 0.5, 0.42), ox=0, oy=0):
    """semi-transparent picture over the map; people (an RGBA layer) go on top untouched"""
    cl, cols = classes(); h, w = len(cl), len(cl[0]); o = im.convert('RGB').copy(); p = o.load()
    for y in range(o.height):
        for x in range(o.width):
            k = cl[(y + oy) % h][(x + ox) % w]; a = alpha[k]; c = cols[k]
            p[x, y] = tuple(int(v * (1 - a) + q * a) for v, q in zip(p[x, y], c))
    o = o.convert('RGBA')
    if people: o.alpha_composite(people)
    return o
