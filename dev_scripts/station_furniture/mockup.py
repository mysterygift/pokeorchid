"""Mockup sheets for the station furniture, drawn on the real station maps (no tileset is touched)."""
import json
import os
import struct
import sys

from PIL import Image, ImageDraw

import art
from art import ROOT, SHADOWS, paving
from tsio import Pair

OUT = os.path.join(art.HERE, "mockups")
IN = Pair("primary/building", "secondary/urban_interior")
PL = Pair("primary/building", "secondary/urban_platform")
TILES = {}


def stamp(img, pair, cx, cy, g, pal, name=None, floor=True):
    """Draw a piece on a cell the way the metatile will: shadowed paving below, piece on top."""
    px = img.load()
    layers = []
    if floor:
        layers.append((paving(pair, "AB"[cy % 2], SHADOWS.get(name, ())), 8))
    layers.append((g, pal))
    for gg, p in layers:
        cols = pair.pal(p)
        for y in range(16):
            for x in range(16):
                if gg[y][x]:
                    px[cx * 16 + x, cy * 16 + y] = cols[gg[y][x]]
        for q in range(4):
            qx, qy = q % 2 * 8, q // 2 * 8
            t = tuple(tuple(gg[qy + y][qx:qx + 8]) for y in range(8))
            if any(map(any, t)):
                f = [t, tuple(r[::-1] for r in t), t[::-1], tuple(r[::-1] for r in t[::-1])]
                TILES.setdefault(CUR, set()).add(min(f))


def base(lid, pair):
    l = next(x for x in json.load(open(os.path.join(ROOT, "data/layouts/layouts.json")))["layouts"]
             if x and x["id"] == lid)
    w, h = l["width"], l["height"]
    cells = struct.unpack("<%dH" % (w * h), open(os.path.join(ROOT, l["blockdata_filepath"]), "rb").read())
    im = Image.new("RGB", (w * 16, h * 16))
    for i, c in enumerate(cells):
        pair.render_meta(im, c & 1023, i % w * 16, i // w * 16)
    return im


def npc(img, path, cx, cy, frame=0):
    """Overworld sprite standing on a cell (16x32, feet on the cell)."""
    im = Image.open(os.path.join(ROOT, "graphics/object_events/pics", path))
    pal = im.getpalette()
    for y in range(32):
        for x in range(16):
            c = im.getpixel((frame * 16 + x, y))
            X, Y = cx * 16 + x, cy * 16 - 16 + y
            if c and 0 <= X < img.width and 0 <= Y < img.height:
                img.putpixel((X, Y), tuple(pal[c * 3:c * 3 + 3]))


def bench(img, pair, kind, cx, cy, n):
    pcs = art.bench_slatted() if kind == "slat" else art.bench_perforated()
    for i in range(n):
        k = "L" if i == 0 else "R" if i == n - 1 else "M"
        stamp(img, pair, cx + i, cy, pcs[k], 5, kind + "_" + k)


def vend(img, pair, style, cx, cy):
    up, lo = art.vending(style)
    pal = 10 if style == "A" else 0
    stamp(img, pair, cx, cy - 1, up, pal, floor=False)
    stamp(img, pair, cx, cy, lo, pal, "vend")


def scene(opt):
    global CUR
    CUR = opt
    kind = "slat" if opt == "A" else "perf"
    c = base("LAYOUT_TOSA_PORT_STATION", IN)
    for x in (11, 12):
        vend(c, IN, opt, x, 2)
    stamp(c, IN, 13, 2, art.bin_(), 10, "bin")
    for y in (7, 9):                                  # clear the blue seats, then lay benches
        for x in (1, 2, 10, 11):
            stamp(c, IN, x, y, [[0] * 16] * 16, 5)
        bench(c, IN, kind, 1, y, 2)
        bench(c, IN, kind, 10, y, 3)
    npc(c, SPR[0], 11, 7)
    npc(c, SPR[1], 1, 9)
    npc(c, SPR[2], 11, 3, 1)
    p = base("LAYOUT_TOSA_PORT_STATION_PLATFORM", PL)
    bench(p, PL, kind, 5, 8, 4)
    stamp(p, PL, 9, 8, art.bin_(), 10, "bin")
    vend(p, PL, opt, 11, 8)
    vend(p, PL, opt, 12, 8)
    side = art.bench_side()
    stamp(p, PL, 15, 8, side, 5, "side_l")
    stamp(p, PL, 16, 8, art.mirror(side), 5, "side_r")
    stamp(p, PL, 15, 9, side, 5, "side_l")
    stamp(p, PL, 16, 9, art.mirror(side), 5, "side_r")
    npc(p, SPR[0], 6, 8)
    npc(p, SPR[1], 7, 8)
    npc(p, SPR[2], 12, 9, 1)
    return c, p.crop((64, 80, 304, 192))


SPR = sys.argv[1:4]
os.makedirs(OUT, exist_ok=True)
for opt in "AB":
    c, p = scene(opt)
    S = 3
    sheet = Image.new("RGB", ((c.width + p.width + 12) * S, (c.height + 14) * S), (32, 32, 40))
    d = ImageDraw.Draw(sheet)
    d.text((8, 12), "Option %s   concourse / platform" % opt, fill=(255, 255, 255), font_size=24)
    sheet.paste(c.resize((c.width * S, c.height * S), 0), (0, 14 * S))
    sheet.paste(p.resize((p.width * S, p.height * S), 0), ((c.width + 12) * S, 14 * S))
    sheet.save(os.path.join(OUT, "round1_%s.png" % opt))
    print(opt, "unique 8x8 tiles incl. shadowed paving:", len(TILES[opt]))
