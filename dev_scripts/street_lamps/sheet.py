#!/usr/bin/env python3
"""Render metatiles of the given tilesets into one contact sheet, hits outlined.

usage: sheet.py TREE HITS_JSON OUT.png [--all NAME ...]   (--all: render every metatile of those tilesets)
"""
import json, os, re, struct, sys
from PIL import Image, ImageDraw

T, HJ, OUT = sys.argv[1:4]
ALL = sys.argv[sys.argv.index("--all") + 1:] if "--all" in sys.argv else []
hdr = open(f"{T}/src/data/tilesets/headers.h").read()
gfx = open(f"{T}/src/data/tilesets/graphics.h").read()
mts = open(f"{T}/src/data/tilesets/metatiles.h").read()
sets = {}
for m in re.finditer(r"const struct Tileset (gTileset_\w+) =\s*\{(.*?)\};", hdr, re.S):
    name, body = m.group(1), m.group(2)
    tsym = re.search(r"\.tiles = (\w+)", body).group(1)
    msym = re.search(r"\.metatiles = (\w+)", body).group(1)
    tp = re.search(rf"{tsym}\[\] = INCGFX_U32\(\"([^\"]+)\"", gfx)
    mp = re.search(rf"{msym}\[\] = INCBIN_U16\(\"([^\"]+)\"", mts)
    if not tp or not mp:
        continue
    png = tp.group(1).rsplit(".4bpp", 1)[0] + ".png" if ".4bpp" in tp.group(1) else tp.group(1)
    sets[name] = (f"{T}/{png}", f"{T}/{mp.group(1)}", "isSecondary = TRUE" in body)

lay = json.load(open(f"{T}/data/layouts/layouts.json"))["layouts"]
pair = {}
for L in lay:
    s, p = L.get("secondary_tileset"), L.get("primary_tileset")
    if s and p:
        pair.setdefault(s, p)


def pal(name):
    d = os.path.join(os.path.dirname(sets[name][0]), "palettes")
    out = []
    for i in range(16):
        p = os.path.join(d, f"{i:02d}.pal")
        if os.path.exists(p):
            v = open(p).read().split()[3:3 + 48]
            out.append([tuple(map(int, v[j * 3:j * 3 + 3])) for j in range(16)])
        else:
            out.append([(255, 0, 255)] * 16)
    return out


def tiles(name):
    im = Image.open(sets[name][0])
    if im.mode != "P":
        im = im.convert("P")
    w, h = im.size
    return im, w // 8


def render(prim, sec, mid):
    pp, ps = pal(prim), pal(sec) if sec else None
    timg, tcols = tiles(prim)
    simg, scols = tiles(sec) if sec else (None, 1)
    ms = open(sets[sec if mid >= 512 and sec else prim][1], "rb").read()
    k = (mid - 512) if mid >= 512 else mid
    ent = struct.unpack_from("<8H", ms, k * 16)
    img = Image.new("RGB", (16, 16), (40, 40, 40))
    px = img.load()
    for layer in (0, 1):
        for q in range(4):
            e = ent[layer * 4 + q]
            idx, hf, vf, pn = e & 0x3FF, e & 0x400, e & 0x800, e >> 12
            src, cols, base = (timg, tcols, 0) if idx < 512 else (simg, scols, 512)
            if src is None:
                continue
            j = idx - base
            ox, oy = (j % cols) * 8, (j // cols) * 8
            if oy >= src.size[1]:
                continue
            palette = pp[pn] if pn < 6 or ps is None else ps[pn]
            for y in range(8):
                for x in range(8):
                    sx, sy = (7 - x if hf else x), (7 - y if vf else y)
                    c = src.getpixel((ox + sx, oy + sy)) & 15
                    if c == 0 and layer == 1:
                        continue
                    px[(q % 2) * 8 + x, (q // 2) * 8 + y] = palette[c] if c else (palette[0] if layer == 0 else px[0, 0])
    return img


hits = json.load(open(HJ))
rows = []
for name in list(hits) + ALL:
    sec = sets[name][2]
    prim = pair.get(name, "gTileset_General") if sec else name
    s = name if sec else None
    if name in ALL:
        n = os.path.getsize(sets[name][1]) // 16
        ids = [(512 if sec else 0) + i for i in range(n)]
        hit = set()
    else:
        ids = [int(h, 16) for h in hits[name]["metatiles"]][:64]
        hit = set(ids)
    rows.append((hits[name].get("label", name) if name in hits else name, [(m, render(prim, s, m)) for m in ids], hit))

SC, PER = 3, 32
H = sum(((len(c) + PER - 1) // PER) * (16 * SC + 4) + 14 for _, c, _ in rows)
out = Image.new("RGB", (PER * (16 * SC + 4) + 4, H), (255, 255, 255))
d = ImageDraw.Draw(out)
y = 0
for name, cells, hit in rows:
    d.text((4, y), name, fill=(0, 0, 0))
    y += 14
    for i, (m, im) in enumerate(cells):
        x = 4 + (i % PER) * (16 * SC + 4)
        yy = y + (i // PER) * (16 * SC + 4)
        out.paste(im.resize((16 * SC, 16 * SC), Image.NEAREST), (x, yy))
    y += ((len(cells) + PER - 1) // PER) * (16 * SC + 4)
out.save(OUT)
print(OUT, out.size)
