#!/usr/bin/env python3
"""Copy the two Tosa Port jetty streetlamps into gTileset_Lilycove, standing on grass.

The pixels and colours are Tosa Port's. There the head is drawn with palette 12 and the post with palette 6; here
both go in Lilycove's palette 6, which nothing used. The bulb's two colours are listed in 06.pla, so it turns yellow
at night as on the jetty (see dev_scripts/orchid_dns/lamps.py).

Metatiles, as two 2x2 blocks in Porymap's picker:
    3B8 post top  3B9 head    |  3BA head   3BB post top
    3C0 post base 3C1 grass   |  3C2 grass  3C3 post base
The top rows are LAYER_NORMAL and walkable, so the lamp draws over the player; the bases are solid. "Street Lamp"
prefabs leave the grass cells out. Running this again gives the same result. Reload Porymap's project after.

usage: .venv/bin/python dev_scripts/ferry_jetty/lamp_lilycove.py
"""
import json
import os
import struct
import sys

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
sys.path.insert(0, os.path.join(ROOT, "dev_scripts", "rail_tileset"))
from tsio import Pair, Tileset  # noqa: E402

PAL, GRASS, LAYER_COVERED = 6, 1, 1 << 12
DOOR_TILES = set(range(496, 512))                   # field_door.c draws opening doors here
BLANK = [[0] * 8] * 8
NIGHT = (248, 200, 40)                              # colour 0: what the bulb blends toward
BULB = [(255, 255, 255), (205, 205, 148)]
# new id -> (Tosa Port metatile, left / right half it uses, the same metatile without the post or None for a head)
PARTS = {
    0x3B8: (0x3BE, 1, None), 0x3B9: (0x3C4, 0, None), 0x3C0: (0x3BF, 1, 0x3C0),      # head to the right
    0x3BA: (0x3C6, 1, None), 0x3BB: (0x3C9, 0, None), 0x3C3: (0x3CA, 0, 0x3CB),      # head to the left
}
GRASS_IDS = (0x3C1, 0x3C2)
PREFABS = {"Street Lamp (head right)": ((0x3B8, 0x3B9), (0x3C0, None)),
           "Street Lamp (head left)": ((0x3BA, 0x3BB), (None, 0x3C3))}


def flips(t):
    h = [r[::-1] for r in t]
    return ((t, 0), (h, 0x400), (t[::-1], 0x800), (h[::-1], 0xC00))


def key(t):
    return tuple(map(tuple, t))


def colours(pair, e):
    """8x8 of RGB (None = transparent) for one metatile entry."""
    t, pal = pair.tile(e & 0x3FF), pair.pal(e >> 12)
    t = [r[::-1] for r in t] if e & 0x400 else t
    t = t[::-1] if e & 0x800 else t
    return [[pal[v] if v else None for v in r] for r in t]


def main():
    tosa = Pair("primary/general", "secondary/tosa_port")
    ts = Tileset("secondary/lilycove")
    general = Tileset("primary/general")
    meta, attrs = [list(m) for m in ts.metatiles], list(ts.attrs)
    ours = [*PARTS, *GRASS_IDS]
    assert max(ours) - 512 < len(meta)
    others = [e for i, m in enumerate(meta) if i + 512 not in ours for e in m if e & 0x3FF]
    assert not any(e >> 12 == PAL for e in others), "palette 6 is in use"
    need = {(e & 0x3FF) - 512 for e in others if e & 0x3FF >= 512} | {0}
    before = {(e & 0x3FF) - 512 for i in ours for e in meta[i - 512] if e & 0x3FF >= 512}
    if any(any(meta[i - 512]) for i in ours):
        assert all(e >> 12 == PAL for i in PARTS for e in meta[i - 512][4:] if e), "a target metatile is taken"
    tiles = {i: BLANK if i in before - need else t for i, t in enumerate(ts.tiles)}
    slots = [i for i in range(512) if i not in need | DOOR_TILES and tiles.get(i, BLANK) == BLANK]

    pal, new, index = [NIGHT] + BULB, {}, {}
    grass = list(general.metatiles[GRASS])[:4]
    for mid, (src, half, bare) in PARTS.items():
        top = [0] * 4
        for q in (half, half + 2):
            if bare is None:
                art = colours(tosa, tosa.meta(src)[4 + q])
            else:
                a, b = colours(tosa, tosa.meta(src)[q]), colours(tosa, tosa.meta(bare)[q])
                art = [[c if c != d else None for c, d in zip(r, s)] for r, s in zip(a, b)]
            for c in (c for r in art for c in r if c and c not in pal):
                pal.append(c)
            t = [[0 if c is None else pal.index(c, 1) for c in r] for r in art]
            if not any(map(any, t)):
                continue
            hit = next((index[key(v)] | f for v, f in flips(t) if key(v) in index), None)
            if hit is None:
                hit = slots.pop(0)
                new[hit], index[key(t)] = t, hit
            top[q] = hit + 512 | PAL << 12
        meta[mid - 512] = grass + top
        attrs[mid - 512] = LAYER_COVERED if bare else 0
    for mid in GRASS_IDS:
        meta[mid - 512], attrs[mid - 512] = list(general.metatiles[GRASS]), general.attrs[GRASS]
    assert len(pal) <= 16

    path = os.path.join(ts.dir, "tiles.png")
    img = Image.open(path)
    big = Image.new("P", (img.width, max(img.height, (max(new) // 16 + 1) * 8)), 0)
    big.putpalette(img.getpalette())
    big.paste(img, (0, 0))
    px = big.load()
    for s, t in {**{i: BLANK for i in before - need}, **new}.items():
        for y in range(8):
            for x in range(8):
                px[s % 16 * 8 + x, s // 16 * 8 + y] = t[y][x]
    big.save(path, bits=4)
    open(os.path.join(ts.dir, "metatiles.bin"), "wb").write(struct.pack("<%dH" % (len(meta) * 8), *sum(meta, [])))
    open(os.path.join(ts.dir, "metatile_attributes.bin"), "wb").write(struct.pack("<%dH" % len(attrs), *attrs))
    n = len(pal)
    path = os.path.join(ts.dir, "palettes", "%02d" % PAL)
    with open(path + ".pal", "w", newline="\r\n") as f:
        f.write("JASC-PAL\n0100\n16\n" + "".join("%d %d %d\n" % c for c in pal + [(0, 0, 0)] * (16 - n)))
    with open(path + ".pla", "w") as f:
        f.write("# lamp bulbs (ferry_jetty/lamp_lilycove.py)\n0\n1\n2\n")

    path = os.path.join(ROOT, "prefabs.json")
    data = json.load(open(path))
    for name, rows in PREFABS.items():
        e = {"name": name, "width": 2, "height": 2, "primary_tileset": "gTileset_General",
             "secondary_tileset": "gTileset_Lilycove", "metatiles": [
                 {"x": x, "y": y, "metatile_id": m, "collision": y, "elevation": 0 if y else 3}
                 for y, r in enumerate(rows) for x, m in enumerate(r) if m]}
        data = [p for p in data if p["name"] != name] + [e]
    json.dump(data, open(path, "w"), indent=2)
    print("%d tiles, %d colours, %d empty slots left" % (len(new), n, len(slots)))


if __name__ == "__main__":
    main()
