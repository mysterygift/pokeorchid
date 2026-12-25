"""Read and write a secondary tileset's files (tiles.png, metatiles.bin, metatile_attributes.bin, palettes), and the map
files, for the G3 install. Paths are relative to the repo root."""
import json
import os
import struct

from PIL import Image

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
H, V = 1 << 10, 1 << 11


def p(*a):
    return os.path.join(ROOT, *a)


def read_tiles(d):
    im = Image.open(p(d, "tiles.png"))
    assert im.mode == "P", d
    px = im.load()
    n = im.width // 8 * (im.height // 8)
    out = []
    for i in range(n):
        tx, ty = i % (im.width // 8) * 8, i // (im.width // 8) * 8
        out.append(tuple(px[tx + x, ty + y] & 15 for y in range(8) for x in range(8)))
    return out


def read_metas(d):
    raw = open(p(d, "metatiles.bin"), "rb").read()
    return [tuple(struct.unpack("<8H", raw[i:i + 16])) for i in range(0, len(raw), 16)]


def read_attrs(d):
    raw = open(p(d, "metatile_attributes.bin"), "rb").read()
    return list(struct.unpack("<%dH" % (len(raw) // 2), raw))


def read_pal(path):
    lines = open(p(path)).read().split()
    vals = list(map(int, lines[3:3 + 48]))
    return [tuple(vals[i:i + 3]) for i in range(0, 48, 3)]


def read_pals(d):
    return [read_pal(os.path.join(d, "palettes", "%02d.pal" % n)) for n in range(16)]


def flips(t):
    rows = [t[i * 8:i * 8 + 8] for i in range(8)]
    h = tuple(v for r in rows for v in r[::-1])
    v = tuple(v for r in rows[::-1] for v in r)
    hv = tuple(v for r in rows[::-1] for v in r[::-1])
    return (t, h, v, hv)


FLIPBITS = (0, H, V, H | V)


def write_tileset(d, tiles, metas, attrs, pals, pla=()):
    """tiles: 512 tuples (or None); metas/attrs: lists of 512 (secondary ids 0x200..0x3FF)"""
    os.makedirs(p(d, "palettes"), exist_ok=True)
    n = 512
    while n > 16 and tiles[n - 1] is None:
        n -= 1
    rows = (n + 15) // 16
    im = Image.new("P", (128, rows * 8), 0)
    im.putpalette([v for i in range(16) for v in (i * 17,) * 3])
    dot = im.load()
    for i in range(n):
        t = tiles[i]
        if not t:
            continue
        for j in range(8):
            for k in range(8):
                dot[i % 16 * 8 + k, i // 16 * 8 + j] = t[j * 8 + k]
    im.save(p(d, "tiles.png"), bits=4)
    last = max([i for i, m in enumerate(metas) if m and any(m)] + [0]) + 1
    open(p(d, "metatiles.bin"), "wb").write(b"".join(struct.pack("<8H", *(metas[i] or (0,) * 8)) for i in range(last)))
    open(p(d, "metatile_attributes.bin"), "wb").write(struct.pack("<%dH" % last, *(attrs[i] or 0 for i in range(last))))
    for k in range(16):
        open(p(d, "palettes", "%02d.pal" % k), "w", newline="").write(
            "JASC-PAL\r\n0100\r\n16\r\n" + "".join("%d %d %d\r\n" % tuple(c) for c in pals[k]))
    for f in os.listdir(p(d, "palettes")):
        if f.endswith(".pla"):
            os.remove(p(d, "palettes", f))
    for src, name in pla:
        open(p(d, "palettes", name), "w").write(open(p(src)).read())


LAYER_COVERED = 1


def cover_people(metas, attrs, grids, first=0):
    """Blocks from slot `first` on whose top layer would be drawn over somebody: on a cell people stand on, or on the
    cell above one (where a standing sprite's head is). In these rooms nothing should ever be in front of a person, so
    they become COVERED (both layers under the sprites). metas/attrs: the secondary's lists (index = id - 512); grids:
    (w, h, cells) with collision in the cells. Returns the ids changed."""
    done = set()
    for w, h, cells in grids:
        for y in range(h):
            for x in range(w):
                v = cells[y * w + x]
                i = (v & 0x3FF) - 512
                if i < first or i in done or not metas[i] or not any(e & 0x3FF for e in metas[i][4:]):
                    continue
                walk = not v >> 10 & 3
                below = y + 1 < h and not cells[(y + 1) * w + x] >> 10 & 3
                if (walk or below) and attrs[i] >> 12 != LAYER_COVERED:
                    attrs[i] = attrs[i] & 0x0FFF | LAYER_COVERED << 12
                    done.add(i)
    return sorted(512 + i for i in done)


def layout_of(mapname):
    m = json.load(open(p("data/maps", mapname, "map.json")))
    L = next(l for l in json.load(open(p("data/layouts/layouts.json")))["layouts"] if l.get("id") == m["layout"])
    w, h = L["width"], L["height"]
    raw = list(struct.unpack("<%dH" % (w * h), open(p(L["blockdata_filepath"]), "rb").read()[:w * h * 2]))
    border = list(struct.unpack("<4H", open(p(L["border_filepath"]), "rb").read()[:8]))
    return m, L, w, h, raw, border


def write_layout_bin(name, w, h, cells, border):
    d = p("data", "layouts", name)
    os.makedirs(d, exist_ok=True)
    open(os.path.join(d, "map.bin"), "wb").write(struct.pack("<%dH" % (w * h), *cells))
    open(os.path.join(d, "border.bin"), "wb").write(struct.pack("<4H", *border))


def dump_json(path, obj):
    open(p(path), "w").write(json.dumps(obj, indent=2, ensure_ascii=False) + "\n")
