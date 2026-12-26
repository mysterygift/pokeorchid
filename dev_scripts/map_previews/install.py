"""Turn the approved pictures into the game's map previews.

    .venv/bin/python -B dev_scripts/map_previews/install.py [--originals]

Writes graphics/map_preview/<name>/tiles.png and tilemap.bin from mockups/. The name box and black bars come from
an original preview. Palette bank 0 is the picture (colour 0 unused), bank 1 the name box, as the game loads them.
With --originals it draws graphics/map_preview/frlg_originals/<name>/preview.png instead: the whole screen, for reference.
"""
import os
import struct
import sys

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, "..", "..", "graphics", "map_preview")
OLD = os.path.join(OUT, "frlg_originals")
PICKS = dict(tiksi_temple="", abandoned_house="v2", railway_tunnels="v2", power_plant="plants", kantu_falls="v3", mt_batok="v3", mt_drake="v3", frigo_cave="v3",
             eight_island="eight_island")
LIMIT = 0x1C2                                                     # the name's window starts at this tile


def load(folder):
    im = Image.open(os.path.join(folder, "tiles.png"))
    raw = open(os.path.join(folder, "tilemap.bin"), "rb").read()
    return im, im.getpalette(), struct.unpack("<%dH" % (len(raw) // 2), raw)


def tile(im, n):
    cols = im.width // 8
    x, y = n % cols * 8, n // cols * 8
    return tuple(v % 16 for v in im.crop((x, y, x + 8, y + 8)).tobytes())


def flips(t):
    rows = [t[i * 8:i * 8 + 8] for i in range(8)]
    h = [r[::-1] for r in rows]
    for f, r in ((0, rows), (0x400, h), (0x800, rows[::-1]), (0xC00, h[::-1])):
        yield f, tuple(v for q in r for v in q)


def convert(key, src):
    art = Image.open(src).convert("RGB").crop((0, 24, 240, 136))
    px = art.load()
    cols = sorted({tuple(v >> 3 for v in px[x, y]) for y in range(112) for x in range(240)}, key=lambda c: (sum(c), c))
    assert len(cols) <= 15, (key, len(cols))
    num = {c: i + 1 for i, c in enumerate(cols)}
    box, boxpal, boxmap = load(os.path.join(OLD, "rocket_hideout"))
    tiles, where = [(0,) * 64], {(0,) * 64: 0}

    def add(t):
        for f, q in flips(t):
            if q in where:
                return where[q] | f
        where[t] = len(tiles)
        tiles.append(t)
        return where[t]
    tm = []
    for y in range(20):
        for x in range(32):
            if x >= 30:
                tm.append(0)
            elif 3 <= y < 17:
                tm.append(0xD000 | add(tuple(num[tuple(v >> 3 for v in px[x * 8 + i, (y - 3) * 8 + j])] for j in range(8) for i in range(8))))
            else:
                e = boxmap[y * 32 + x]
                tm.append(0xE000 | add(dict(flips(tile(box, e & 0x3FF)))[e & 0xC00]))
    assert len(tiles) < LIMIT, (key, len(tiles))
    sheet = Image.new("P", (128, (len(tiles) + 15) // 16 * 8), 0)
    for n, t in enumerate(tiles):
        sheet.paste(Image.frombytes("P", (8, 8), bytes(t)), (n % 16 * 8, n // 16 * 8))
    pal = [0, 0, 0] + [v << 3 | v >> 2 for c in cols for v in c]
    pal += [0] * (48 - len(pal)) + list(boxpal[48:96]) + [0] * 48
    sheet.putpalette(pal)
    d = os.path.join(OUT, key)
    os.makedirs(d, exist_ok=True)
    sheet.save(os.path.join(d, "tiles.png"), bits=8)
    open(os.path.join(d, "tilemap.bin"), "wb").write(struct.pack("<640H", *tm))
    print("%-20s %2d colours %3d tiles" % (key, len(cols), len(tiles)))


def screen(folder):
    im, pal, tm = load(folder)
    out = Image.new("RGB", (240, 160))
    px = out.load()
    for y in range(20):
        for x in range(30):
            e = tm[y * 32 + x]
            b = ((e >> 12) - 13) * 16
            for i, v in enumerate(dict(flips(tile(im, e & 0x3FF)))[e & 0xC00]):
                px[x * 8 + i % 8, y * 8 + i // 8] = tuple(pal[(b + v) * 3:(b + v) * 3 + 3])
    return out


if __name__ == "__main__":
    if "--originals" in sys.argv:
        for n in sorted(os.listdir(OLD)):
            if os.path.isdir(os.path.join(OLD, n)):
                screen(os.path.join(OLD, n)).save(os.path.join(OLD, n, "preview.png"))
        sys.exit()
    jobs = [(k, os.path.join(HERE, "mockups", v, k + ".png")) for k, v in PICKS.items()]
    for new in (os.path.join(HERE, "mockups", v) for v in ("new", "sevii", "sevii_old", "plants", "special", "holon")):
        jobs += [(f[:-4], os.path.join(new, f)) for f in sorted(os.listdir(new)) if f.endswith(".png") and not f.startswith(("sheet", "v1_"))]
    for k, f in dict(jobs).items():                               # plants last: its Desalination Plant replaces the one in new
        convert(k, f)
