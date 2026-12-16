"""Puts the cottage's room into the game: gTileset_PinestampCottage (a new secondary, so no other map changes), the two layouts, the map's
events, and the labels src/cottage.c finds the fixtures by.

Run:   .venv/bin/python -B dev_scripts/pinestamp_allotments/cottage_install.py [--root DIR] [--force]
       then rm build/emerald/data/maps.o before make. Close Porymap first.

The tileset is the secret base's red cave with logs and boards drawn over its rock. Its blocks 0x200 to 0x343 are copied as they are, because
decorations are drawn from them (DecorGfx_* in src/data/decoration/tiles.h). The cottage's own start at 0x344.
LAYOUT_PINESTAMP_COTTAGE is the room with everything built, and _START is it before any of it: src/cottage.c copies parts of the second over the
first. Once installed, the files in data/ are the ones to edit, so this won't write over a tileset that has changed unless it's told to (--force).
"""
import json
import os
import struct
import sys

import cottage_art as C
from cottage_art import PALS, Packer, base_tiles
from PIL import Image

ROOT = C.ROOT
W, H = 16, 12
MB = {"NORMAL": 0, "WALL": "MB_SECRET_BASE_WALL", "NORTH_WALL": "MB_SECRET_BASE_NORTH_WALL", "PC": "MB_SECRET_BASE_PC", "DOOR": "MB_SOUTH_ARROW_WARP"}
COVERED = 1 << 12
# in the order their blocks are numbered: role -> (behaviour, collision, elevation). Walls are a step up, like the secret base's, so a plant that
# leans over one doesn't let anybody in
ROLES = {"floor": ("NORMAL", 0, 3), "door": ("DOOR", 0, 3), "wall": ("NORTH_WALL", 1, 1), "solid": ("WALL", 1, 1),
         "Catalogue": ("PC", 1, 1), "Bed": ("WALL", 1, 1), "WorkTable": ("WALL", 1, 1), "Kitchen": ("WALL", 1, 1), "Firewood": ("WALL", 1, 1)}
FIXTURES = [r for r in ROLES if r[0].isupper()]
RECTS = {"Catalogue": (7, 0, 8, 2), "WorkTable": (14, 5, 15, 6), "door": (10, 8, 11, 8)}
WING = {"Bed": (0, 2, 1, 3), "solid": (5, 0, 5, 4)}                     # the extension, with its log wall
START = {"Bed": (14, 2, 15, 3)}
STOVE = (10, 0, 12, 2)


def behaviours():
    names, out = [l.split(",")[0].split("=")[0].strip() for l in open(os.path.join(ROOT, "include/constants/metatile_behaviors.h")) if l.startswith("    MB_")], {}
    for k, v in MB.items():
        out[k] = 0 if v == 0 else names.index(v)
    return out


def role(room, x, y, kitchen):              # the finished room has both the kitchen and the wing
    for r, (x0, y0, x1, y1) in list(RECTS.items()) + list((WING if kitchen else START).items()):
        if x0 <= x <= x1 and y0 <= y <= y1:
            return r
    if STOVE[0] <= x <= STOVE[2] and STOVE[1] <= y <= STOVE[3]:
        return "Kitchen" if kitchen else "Firewood"
    if room.plan[y][x] in ".,;":
        return "floor"
    plain = not any(room.front.get(x * 16 + i, y * 16 + j) for i in range(16) for j in range(16))
    return "wall" if room.plan[y][x] == "w" and y == 1 and plain else "solid"


def wide_start():
    """the start room on the same grid as the finished one, with nothing where the wing will be"""
    s, r = C.start(False), C.Room("\n".join("v" * 6 + (C.MAIN[y] if y < 9 else "v" * 10) for y in range(H)))
    r.front.blit(s.front, 96, 0)
    return r


def build():
    pk = Packer(range(C.FIRST_FREE, 1024), keep=base_tiles())
    rooms = {"PinestampCottage": (C.plan_b(True), True), "PinestampCottage_Start": (wide_start(), False)}
    cells = {}
    for n, (r, kitchen) in rooms.items():
        cells[n] = [[(role(r, x, y, kitchen),) + tuple(pk.entry(a, x * 16 + i % 2 * 8, y * 16 + i // 2 * 8) for a in (r.back, r.front) for i in range(4))
                     for x in range(W)] for y in range(H)]
    assert not pk.clash, pk.clash
    order = list(ROLES)
    blocks = sorted({c for g in cells.values() for row in g for c in row}, key=lambda c: order.index(c[0]))     # stable enough: tiles break ties below
    blocks = sorted(blocks, key=lambda c: (order.index(c[0]), c[1:]))
    ids = {b: 0x344 + i for i, b in enumerate(blocks)}
    void = next(b for b in blocks if b[0] == "solid" and len(set(b[1:5])) == 1 and not any(b[5:]))
    mb = behaviours()
    maps = {n: [[ids[c] | ROLES[c[0]][1] << 10 | ROLES[c[0]][2] << 12 for c in row] for row in g] for n, g in cells.items()}
    labels = {}
    for f in FIXTURES:
        own = [i for b, i in ids.items() if b[0] == f]
        assert max(own) - min(own) + 1 == len(own)
        labels[f + "_First"], labels[f + "_Last"] = min(own), max(own)
    return pk, blocks, [mb[ROLES[b[0]][0]] | COVERED for b in blocks], maps, labels, ids[void], rooms


def tiles_png(pk):
    cave = C.CaveSet().tiles
    n = max(pk.used) - 512 + 1
    tiles = [cave[i] for i in range(n)]
    for t, q in list(base_tiles().items()) + list(pk.used.items()):
        tiles[t - 512] = q
    rows = (n + 15) // 16
    im = Image.new("P", (128, rows * 8))
    im.putpalette([v for i in range(16) for v in (i * 17,) * 3])
    for i, t in enumerate(tiles):
        for y in range(8):
            for x in range(8):
                im.putpixel((i % 16 * 8 + x, i // 16 * 8 + y), t[y][x])
    return im


def once(path, marker, where, text, after=False):
    """adds `text` before (or after) the line `where`, unless `marker` is there already"""
    s = open(path).read()
    if marker in s:
        return
    assert s.count(where) == 1, (path, where, s.count(where))
    open(path, "w").write(s.replace(where, where + text if after else text + where))


def main():
    root = os.path.abspath(sys.argv[sys.argv.index("--root") + 1]) if "--root" in sys.argv else ROOT
    pk, blocks, attrs, maps, labels, void, rooms = build()
    d = os.path.join(root, "data/tilesets/secondary/pinestamp_cottage")
    base = os.path.join(root, "data/tilesets/secondary/secret_base")
    files = {
        "metatiles.bin": open(os.path.join(base, "metatiles.bin"), "rb").read() + b"".join(struct.pack("<8H", *b[1:]) for b in blocks),
        "metatile_attributes.bin": open(os.path.join(base, "metatile_attributes.bin"), "rb").read() + struct.pack("<%dH" % len(attrs), *attrs),
    }
    for i in range(16):
        rows = open(os.path.join(base, "red_cave/palettes/%02d.pal" % i)).read().split("\n")[3:19]
        cols = [tuple(map(int, r.split())) for r in rows]
        if i in PALS:
            cols = ([(0, 0, 0)] + [c or (0, 0, 0) for c in PALS[i]] + [(0, 0, 0)] * 16)[:16]
        files["palettes/%02d.pal" % i] = ("JASC-PAL\r\n0100\r\n16\r\n" + "".join("%d %d %d\r\n" % c for c in cols)).encode()
    assert len(files["metatiles.bin"]) == (0x144 + len(blocks)) * 16
    for n, b in files.items():
        p = os.path.join(d, n)
        if os.path.exists(p) and open(p, "rb").read() != b and "--force" not in sys.argv:
            sys.exit("%s isn't what this would write. If it's been edited since, leave it alone" % p)
    os.makedirs(os.path.join(d, "palettes"), exist_ok=True)
    for n, b in files.items():
        open(os.path.join(d, n), "wb").write(b)
    tiles_png(pk).save(os.path.join(d, "tiles.png"))

    for n, g in maps.items():
        p = os.path.join(root, "data/layouts", n)
        os.makedirs(p, exist_ok=True)
        open(os.path.join(p, "map.bin"), "wb").write(b"".join(struct.pack("<%dH" % W, *r) for r in g))
        open(os.path.join(p, "border.bin"), "wb").write(struct.pack("<4H", *[void | 1 << 10] * 4))
    p = os.path.join(root, "data/layouts/layouts.json")
    s = open(p).read()
    for l in json.loads(s)["layouts"]:
        if l.get("id") == "LAYOUT_PINESTAMP_COTTAGE" and (l["width"], l["height"]) != (W, H):
            i = s.index('"id": "LAYOUT_PINESTAMP_COTTAGE"'); j = s.index("}", i)
            e = s[i:j].replace('"width": %d' % l["width"], '"width": %d' % W).replace('"height": %d' % l["height"], '"height": %d' % H)
            e = e.replace(l["primary_tileset"], "gTileset_SecretBase").replace(l["secondary_tileset"], "gTileset_PinestampCottage")
            s = s[:i] + e + s[j:]
    if "LAYOUT_PINESTAMP_COTTAGE_START" not in s:
        i = s.index('"id": "LAYOUT_PINESTAMP_COTTAGE"'); i, j = s.rindex("{", 0, i), s.index("}", i) + 1
        new = s[i:j].replace("LAYOUT_PINESTAMP_COTTAGE", "LAYOUT_PINESTAMP_COTTAGE_START").replace("PinestampCottage_Layout", "PinestampCottage_Start_Layout")
        new = new.replace("layouts/PinestampCottage/", "layouts/PinestampCottage_Start/")
        k = s.rindex("}", 0, s.rindex("]")) + 1                          # at the end, so nothing else is renumbered
        s = s[:k] + ",\n    " + new + s[k:]
    json.loads(s)
    open(p, "w").write(s)

    src = os.path.join(root, "src/data/tilesets")
    once(os.path.join(src, "graphics.h"), "gTilesetTiles_PinestampCottage", "const u32 gTilesetTiles_PinestampAllotments[]",
         'const u32 gTilesetTiles_PinestampCottage[] = INCGFX_U32("data/tilesets/secondary/pinestamp_cottage/tiles.png", ".4bpp.fastSmol");\n\n'
         "const u16 gTilesetPalettes_PinestampCottage[][16] =\n{\n"
         + "".join('    INCGFX_U16("data/tilesets/secondary/pinestamp_cottage/palettes/%02d.pal", ".gbapal"),\n' % i for i in range(16)) + "};\n\n")
    once(os.path.join(src, "metatiles.h"), "gMetatiles_PinestampCottage", "const u16 gMetatiles_PinestampAllotments[]",
         'const u16 gMetatiles_PinestampCottage[] = INCBIN_U16("data/tilesets/secondary/pinestamp_cottage/metatiles.bin");\n'
         'const u16 gMetatileAttributes_PinestampCottage[] = INCBIN_U16("data/tilesets/secondary/pinestamp_cottage/metatile_attributes.bin");\n\n')
    once(os.path.join(src, "headers.h"), "gTileset_PinestampCottage", "const struct Tileset gTileset_PinestampAllotments =",
         "// Inside the cottage on the allotments: the secret base's blocks, for the furniture, and log walls, a bed and a kitchen\n"
         "const struct Tileset gTileset_PinestampCottage =\n{\n    .isCompressed = TRUE,\n    .isSecondary = TRUE,\n"
         "    .tiles = gTilesetTiles_PinestampCottage,\n    .palettes = gTilesetPalettes_PinestampCottage,\n    .metatiles = gMetatiles_PinestampCottage,\n"
         "    .metatileAttributes = gMetatileAttributes_PinestampCottage,\n    .callback = NULL,\n};\n\n")
    once(os.path.join(root, "include/tilesets.h"), "gTileset_PinestampCottage", "extern const struct Tileset gTileset_PinestampAllotments;\n",
         "extern const struct Tileset gTileset_PinestampCottage;\n", after=True)
    p = os.path.join(root, "include/constants/metatile_labels.h")
    lines = [l for l in open(p).read().split("\n") if "METATILE_PinestampCottage_" not in l and l != "// gTileset_PinestampCottage"]
    i = lines.index("// end of gTileset_Pinestamp*")
    lines[i:i] = ["// gTileset_PinestampCottage"] + ["#define METATILE_PinestampCottage_%-27s0x%x" % (n, v) for n, v in labels.items()]
    open(p, "w").write("\n".join(lines))

    # the doors move with the room, the dolls are copied from the secret bases, and the fixtures need no events
    p = os.path.join(root, "data/maps/PinestampCottage/map.json")
    m = json.load(open(p))
    dolls = json.load(open(os.path.join(root, "data/maps/SecretBase_RedCave1/map.json")))["object_events"]
    m["object_events"] = [o for o in dolls if o["flag"].startswith("FLAG_DECORATION_")]
    assert len(m["object_events"]) == 14 and len(m["warp_events"]) == 2
    for w, x in zip(m["warp_events"], (RECTS["door"][0], RECTS["door"][2])):
        w["x"], w["y"] = x, RECTS["door"][1]
    m["bg_events"] = []
    open(p, "w").write(json.dumps(m, indent=2, ensure_ascii=False) + "\n")

    # what's on disk must draw the rooms as they were drawn
    import tsio
    old, tsio.ROOT = tsio.ROOT, root
    pair = tsio.Pair("primary/secret_base", "secondary/pinestamp_cottage")
    tsio.ROOT = old
    for n, (r, _) in rooms.items():
        raw = struct.unpack("<%dH" % (W * H), open(os.path.join(root, "data/layouts", n, "map.bin"), "rb").read())
        im = Image.new("RGB", (W * 16, H * 16))
        for i, v in enumerate(raw):
            pair.render_meta(im, v & 1023, i % W * 16, i // W * 16)
        print(n, "draws back the same" if im.tobytes() == r.image().tobytes() else "IS DIFFERENT")
        for y in range(H):
            print(" ".join("%03x%s" % (raw[y * W + x] & 1023, "#" if raw[y * W + x] >> 10 & 3 else ".") for x in range(W)))
    print("%d new tiles of %d free, %d blocks, palettes 6 to 10" % (len(pk.used), 1024 - C.FIRST_FREE, len(blocks)), {k: hex(v) for k, v in labels.items()})


if __name__ == "__main__":
    main()
