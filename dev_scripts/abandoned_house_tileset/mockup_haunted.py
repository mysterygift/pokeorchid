"""Review sheets for the haunted pieces: before and after the depth pass, and a room. Installs nothing.

usage: .venv/bin/python dev_scripts/abandoned_house_tileset/mockup_haunted.py <folder>
"""
import os
import sys

from PIL import Image

import build as B
import haunted as FLAT
import haunted_depth as D

W, HGT = 15, 10
B.haunted_rows()                                                                  # fills in D.FLOOR


def blit(im, c, x, y):
    for q in range(4):
        for i, v in enumerate(c[q]):
            if v:
                im.putpixel((x + q % 2 * 8 + i % 8, y + q // 2 * 8 + i // 8), v)


def person(im, x, y, col=1):
    s = Image.open(os.path.join(B.ROOT, "graphics/object_events/pics/people/brendan/walking.png")).crop((col * 16, 0, col * 16 + 16, 32))
    pal = s.getpalette()
    for j in range(32):
        for i in range(16):
            v = s.getpixel((i, j))
            if v:
                im.putpixel((x + i, y - 16 + j), tuple(pal[v * 3:v * 3 + 3]))


def piece(im, mod, name, x, y):
    up, low = mod.cells(name)
    blit(im, up, x * 16, y * 16), blit(im, low, x * 16, y * 16 + 16)


def ground(w, h):
    """wall in rows 0-1, floor below"""
    im = Image.new("RGB", (w * 16, h * 16))
    for x in range(w):
        for y in range(h):
            blit(im, B.WOOD[y] if y < 2 else B.PLANKS, x * 16, y * 16)
    return im


def row(mod, names, hang=False):
    im = ground(len(names) * 2 + (not hang), 2 if hang else 4)
    for i, n in enumerate(names):
        piece(im, mod, n, i * 2 + (0 if hang else 1), 0 if hang or (mod is FLAT and "bookcase" in n) else 1)
    if not hang:
        person(im, 0, 48, 0)
    return im


def room(tv, flame):
    im = Image.new("RGB", (W * 16, HGT * 16))
    im.paste(ground(W, HGT - 1), (0, 16))
    for y in range(3):
        for x in range(3):
            blit(im, B.cell("house", 5 + x, 9 + y), (6 + x) * 16, (5 + y) * 16)      # torn rug
            blit(im, B.cell("house", 2 + x, 7 + y), (11 + x) * 16, (6 + y) * 16)     # red carpet
    for x in range(3):
        for y in range(2):
            blit(im, B.cell("house", 5 + x, 2 + y), (11 + x) * 16, (1 + y) * 16)     # doorway
    blit(im, B.cell("house", 0, 6), 0, 16), blit(im, B.cell("house", 0, 7), 0, 32)
    for y in (7, 8):                                                               # a hole in the boards
        blit(im, B.cell("house", 6, 0), 16, y * 16), blit(im, B.cell("house", 7, 0), 64, y * 16)
        blit(im, B.VOID, 32, y * 16), blit(im, B.VOID, 48, y * 16)
    for k in (0, 3):
        blit(im, [D.eyes() if q == k else (None,) * 64 for q in range(4)], (2 + k // 3) * 16, (7 + k // 3) * 16)
    candle = "candelabra 2" if flame else "candelabra"
    for name, x, y in (("bookcase", 1, 2), ("bookcase watching", 2, 2), ("portrait", 4, 1), ("portrait watching", 8, 1),
                       ("boarded window", 9, 1), (tv, 6, 2), (candle, 5, 2), (candle, 10, 2), ("armchair", 4, 4),
                       ("armchair watching", 10, 5)):
        piece(im, D, name, x, y)
    person(im, 7 * 16, 4 * 16, 0)
    return im


if __name__ == "__main__":
    OUT = sys.argv[1]
    CELLS = [("Television, off and on", [row(FLAT, ["tv off", "tv face"]), row(D, ["tv off", "tv on"])]),
             ("Bookcase", [row(m, ["bookcase", "bookcase watching"]) for m in (FLAT, D)]),
             ("Sheeted armchair", [row(m, ["armchair", "armchair watching"]) for m in (FLAT, D)]),
             ("Candelabra", [row(m, ["candelabra", "candelabra 2"]) for m in (FLAT, D)]),
             ("On the wall", [row(m, ["portrait", "portrait watching", "boarded window"], True) for m in (FLAT, D)])]
    D.depth.sheet("Haunted pieces", "perspective and shading pass, player for scale, 5x", CELLS, 5).save(
        os.path.join(OUT, "haunted_before_after.png"))
    for n in ("off", "on"):
        IM = room("tv " + n, 0)
        IM.resize((IM.width * 4, IM.height * 4), Image.NEAREST).save(os.path.join(OUT, "haunted_room_tv_%s.png" % n))
