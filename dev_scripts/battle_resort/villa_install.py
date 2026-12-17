"""Puts Villa de Pula's rooms and the furniture dealer's showroom into the game: gTileset_VillaDePula, nine layouts (each of the villa's rooms twice,
once under dust sheets), and the labels src/cottage.c finds the fixtures by. The drawings are villa_rooms.py's.

Run:   .venv/bin/python -B dev_scripts/battle_resort/villa_install.py [--force] [--dry]
       then rm build/emerald/data/maps.o before make. Close Porymap first.

Built the way the farm cottage was (dev_scripts/pinestamp_allotments/cottage_install.py): blocks 0x200 to 0x343 are the secret base's, because
decorations are drawn from them, and the ones after are the villa's own. The wool rug is a decoration too, and stays at the cottage's numbers.
Once installed, the files in data/ are the ones to edit, so this won't write over a tileset or layout that has changed unless it's told to.
"""
import json
import os
import re
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
sys.path[:0] = [HERE, os.path.join(ROOT, "dev_scripts/pinestamp_allotments"), os.path.join(ROOT, "dev_scripts/rail_tileset")]
import cottage_art as C                                                 # noqa: E402
import tsio                                                             # noqa: E402
import villa_rooms as V                                                 # noqa: E402
from PIL import Image                                                   # noqa: E402

SET = "data/tilesets/secondary/villa_de_pula"
RUG = range(0x377, 0x37D)                                               # METATILE_PinestampCottage_WoolRug_*
FIRST = 0x344
COVERED = 1 << 12
MB = ("MB_SECRET_BASE_WALL", "MB_SECRET_BASE_NORTH_WALL", "MB_SECRET_BASE_PC", "MB_SOUTH_ARROW_WARP", "MB_NON_ANIMATED_DOOR")
# role -> (behaviour, collision, elevation), in the order the blocks are numbered. Walls are a step up, as in the cottage
W = ("MB_SECRET_BASE_WALL", 1, 1)
DOORWAY = ("MB_NON_ANIMATED_DOOR", 0, 0)
ROLES = {"floor": (0, 0, 3), "door": ("MB_SOUTH_ARROW_WARP", 0, 3), "wall": ("MB_SECRET_BASE_NORTH_WALL", 1, 1), "solid": W, "doorside": DOORWAY,
         "Catalogue": ("MB_SECRET_BASE_PC", 1, 1), "Bed": W, "DoorLeft": DOORWAY, "DoorMiddle": DOORWAY, "DoorRight": DOORWAY,
         "Sheets": W, "Window": W, "Books": W, "Ribbons": W, "Prizes": W}
FIXTURES = [r for r in ROLES if r[0].isupper()]
NAMES = {"hall": "BattleResort_VillaHall", "lounge": "BattleResort_VillaLounge", "bedroom": "BattleResort_VillaBedroom", "trophy": "BattleResort_VillaTrophyRoom",
         "showroom": "BattleResort_FurnitureDealer"}
# what's on show at the dealer's: a decoration, and where its bottom left corner stands
SHOW = [("PRETTY_DESK", 1, 4), ("PRETTY_CHAIR", 0, 3), ("COMFORT_DESK", 9, 4), ("COMFORT_CHAIR", 8, 4), ("COMFORT_CHAIR", 12, 4), ("PRETTY_CHAIR", 4, 3), ("SURF_MAT", 1, 8),
        ("CUTE_TV", 9, 7), ("ROUND_TV", 10, 7), ("TV", 11, 7), ("BIG_PLANT", 4, 2), ("GORGEOUS_PLANT", 8, 2)]


class Layer:
    """one of a room's two drawings, as the packer reads it"""

    def __init__(self, im):
        self.px, self.w, self.h = im.load(), im.width, im.height

    def get(self, x, y):
        c = self.px[x, y]
        return c[:3] if c[3] else None


def palettes():
    """the rooms' own, and what the furniture is drawn over: boards and plaster, in the secret base's palette. Its 11 and 12 shade the inside of a tent"""
    p = {6: [V.F1, V.F2, V.F3, V.W1, V.W2, V.C2, V.BLACK, V.C3, V.C4, V.F4, (82, 82, 82), (115, 115, 115)]}
    p.update({n: V.PALS[n] for n in (12, 7, 8, 9, 10)})
    return p


def base_tiles():
    """the tiles furniture blocks have behind them, redrawn as this house's floor and wall"""
    r = V.Room(2, 4, True)
    r.plaster(0, 1)
    b = Image.new("RGBA", (16, 16))
    for y in range(16):
        for x in range(16):
            b.putpixel((x, y), {0: V.F1, 7: V.F3}.get(y % 8, V.F2) + (255,))
    floor, wall = Layer(b), Layer(r.back.crop((0, 16, 16, 32)))
    return {t: C.quant(a, i % 2 * 8, i // 2 * 8)[1] for k, a in (("wall", wall), ("poster", wall), ("floor", floor)) for i, t in enumerate(C.BASE[k])}


def role(room, places, dusty, x, y):
    for n, rects in places.items():
        if any(x0 <= x <= x1 and y0 <= y <= y1 for x0, y0, x1, y1 in rects) and (n != "Sheets" or dusty):
            return n
    if y >= 2:
        return "floor"
    plaster = y == 1 and all(room.b[x * 16 + i, 16 + 4][:3] == V.W2 or room.b[x * 16 + i, 16 + 4][:3] == V.W1 for i in range(16))
    return "wall" if plaster and not any(room.f[x * 16 + i, 16 + j][3] for i in range(16) for j in range(16)) else "solid"


def rug(pk):
    """the cottage's wool rug in the nearest of palette 8's colours. Three extra greys weren't worth a palette"""
    c = tsio.Pair("primary/secret_base", "secondary/pinestamp_cottage")
    src, dst, out = c.s.pals[8], [None] + V.PALS[8], []
    near = [0] + [min(range(1, len(dst)), key=lambda i: sum((a - b) ** 2 for a, b in zip(dst[i], s))) for s in src[1:]]
    for n in RUG:
        e = []
        for v in c.meta(n):
            t, f = v & 1023, v & 0xC00
            if v >> 12 == 6:                                            # the boards under it
                e.append(v)
                continue
            q = tuple(tuple(near[i] for i in r) for r in c.tile(t))
            if q not in pk.tiles:
                pk.used[pk.free[0]] = q
                pk.learn(pk.free.pop(0), q)
            e.append(pk.tiles[q] ^ f | 8 << 12)
        out.append(tuple(e))
    return out, [c.s.attrs[n - 512] for n in RUG]


def build():
    C.PALS.clear()
    C.PALS.update(palettes())
    pk = C.Packer(range(C.FIRST_FREE, 1008), keep=base_tiles())         # the last 16 are where the game draws opening doors
    drawn = {}
    for k, f in (("hall", V.hall), ("lounge", V.lounge), ("bedroom", V.bedroom), ("trophy", V.trophy)):
        drawn[NAMES[k]], drawn[NAMES[k] + "_Sheets"] = (k, f(True), False), (k, f(True, True), True)
    drawn[NAMES["showroom"]] = ("showroom", V.showroom(True), False)
    cells = {}
    for n, (k, r, dusty) in drawn.items():
        b, f = Layer(r.back), Layer(r.front)
        cells[n] = [[(role(r, V.PLACES[k], dusty, x, y),) + tuple(pk.entry(a, x * 16 + i % 2 * 8, y * 16 + i // 2 * 8) for a in (b, f) for i in range(4))
                     for x in range(r.w)] for y in range(r.h)]
    assert not pk.clash, pk.clash
    void = Image.new("RGBA", (16, 16), V.BLACK + (255,))
    dark = ("solid",) + tuple(pk.entry(Layer(void), i % 2 * 8, i // 2 * 8) for i in range(4)) + (0,) * 4
    rugs, rugattr = rug(pk)
    order = list(ROLES)
    # the floor goes round the rug's numbers; everything with a name comes after them
    blocks = sorted({c for g in cells.values() for row in g for c in row} | {dark}, key=lambda c: (order.index(c[0]), c[1:]))
    free = [i for i in range(FIRST, 1024) if i not in RUG]
    assert len(blocks) <= len(free), len(blocks)
    ids = dict(zip(blocks, free))
    last = max(ids.values()) + 1
    meta, attr = [(0,) * 8] * (last - FIRST), [0] * (last - FIRST)
    for c, i in ids.items():
        meta[i - FIRST] = c[1:]
        b = ROLES[c[0]][0]
        attr[i - FIRST] = (b and BEHAVIOUR[b]) | COVERED
    for i, e, a in zip(RUG, rugs, rugattr):
        meta[i - FIRST], attr[i - FIRST] = e, a
    maps = {n: [[ids[c] | ROLES[c[0]][1] << 10 | ROLES[c[0]][2] << 12 for c in row] for row in g] for n, g in cells.items()}
    labels = {}
    for f in FIXTURES:
        own = [i for b, i in ids.items() if b[0] == f]
        assert max(own) - min(own) + 1 == len(own), f
        labels[f + "_First"], labels[f + "_Last"] = min(own), max(own)
    return pk, meta, attr, maps, labels, ids[dark], drawn


def behaviours():
    """from the compiler's side: the enum has no gaps but for the ones it names"""
    out, v = {}, 0
    for l in open(os.path.join(ROOT, "include/constants/metatile_behaviors.h")):
        m = re.match(r"\s+(MB_\w+)(?:\s*=\s*(\w+))?,", l)
        if m:
            v = int(m[2], 0) if m[2] and m[2][0].isdigit() else out[m[2]] if m[2] else v
            out[m[1]] = v
            v += 1
    return out


BEHAVIOUR = behaviours()


def decorations():
    """(name -> rows of blocks), and the blocks' own behaviours say whether they're in the way"""
    return C.decor_table()


def furnish(g):
    """the dealer's stock, drawn and made solid the way the game puts a decoration down (ShowDecorationOnMap_)"""
    table = decorations()
    attrs = C.CaveSet().attrs
    pas = {n for n, p in re.findall(r"\.id = DECOR_(\w+),.*?\.permission = DECORPERM_(\w+)", open(os.path.join(ROOT, "src/data/decoration/header.h")).read(), re.S) if p == "PASS_FLOOR"}
    for n, x, y in SHOW:
        rows = table[n]
        for j, r in enumerate(rows):
            cy = y - len(rows) + 1 + j
            for i, m in enumerate(r):
                wall = cy < 2
                solid = n not in pas and attrs[m - 512] >> 12          # leaves are drawn over the player, so they can stand behind them
                g[cy][x + i] = (m + (1 if wall else 0)) | bool(solid) << 10 | (1 if wall else 3) << 12


def tiles_png(pk):
    cave = C.CaveSet().tiles
    n = max(pk.used) - 512 + 1
    tiles = [cave[i] for i in range(n)]
    for t, q in list(base_tiles().items()) + list(pk.used.items()):
        tiles[t - 512] = q
    im = Image.new("P", (128, (n + 15) // 16 * 8))
    im.putpalette([v for i in range(16) for v in (i * 17,) * 3])
    for i, t in enumerate(tiles):
        for y in range(8):
            for x in range(8):
                im.putpixel((i % 16 * 8 + x, i // 16 * 8 + y), t[y][x])
    return im


def once(path, marker, where, text, after=False):
    s = open(path).read()
    if marker in s:
        return
    assert s.count(where) == 1, (path, where, s.count(where))
    open(path, "w").write(s.replace(where, where + text if after else text + where))


def main():
    pk, meta, attr, maps, labels, void, drawn = build()
    furnish(maps[NAMES["showroom"]])
    print("%d new tiles of %d, %d blocks of %d" % (len(pk.used), 1008 - C.FIRST_FREE, len(meta), 1024 - FIRST), {k: hex(v) for k, v in labels.items()})
    base = os.path.join(ROOT, "data/tilesets/secondary/secret_base")
    files = {SET + "/metatiles.bin": open(base + "/metatiles.bin", "rb").read() + b"".join(struct.pack("<8H", *b) for b in meta),
             SET + "/metatile_attributes.bin": open(base + "/metatile_attributes.bin", "rb").read() + struct.pack("<%dH" % len(attr), *attr)}
    assert len(files[SET + "/metatiles.bin"]) == (FIRST - 512 + len(meta)) * 16
    for i in range(16):
        cols = tsio.load_pal(base + "/red_cave/palettes/%02d.pal" % i)
        if i in C.PALS:
            cols = ([(0, 0, 0)] + [c or (0, 0, 0) for c in C.PALS[i]] + [(0, 0, 0)] * 16)[:16]
        files[SET + "/palettes/%02d.pal" % i] = ("JASC-PAL\r\n0100\r\n16\r\n" + "".join("%d %d %d\r\n" % c for c in cols)).encode()
    for n, g in maps.items():
        files["data/layouts/%s/map.bin" % n] = b"".join(struct.pack("<%dH" % len(r), *r) for r in g)
        files["data/layouts/%s/border.bin" % n] = struct.pack("<4H", *[void | 1 << 10] * 4)
    if "--dry" in sys.argv:
        return
    for n, b in files.items():
        p = os.path.join(ROOT, n)
        if os.path.exists(p) and open(p, "rb").read() != b and "--force" not in sys.argv:
            sys.exit("%s isn't what this would write. If it's been edited since, leave it alone" % p)
    for n, b in files.items():
        os.makedirs(os.path.dirname(os.path.join(ROOT, n)), exist_ok=True)
        open(os.path.join(ROOT, n), "wb").write(b)
    tiles_png(pk).save(os.path.join(ROOT, SET, "tiles.png"), bits=4)

    p = os.path.join(ROOT, "data/layouts/layouts.json")
    s = open(p).read()
    for n, g in maps.items():
        lid = "LAYOUT_" + re.sub(r"(?<=[a-z])(?=[A-Z])", "_", n).upper()
        if '"%s"' % lid in s:
            continue
        new = json.dumps({"id": lid, "name": n + "_Layout", "width": len(g[0]), "height": len(g), "primary_tileset": "gTileset_SecretBase", "secondary_tileset": "gTileset_VillaDePula",
                          "border_filepath": "data/layouts/%s/border.bin" % n, "blockdata_filepath": "data/layouts/%s/map.bin" % n, "layout_version": "emerald"}, indent=2)
        k = s.rindex("}", 0, s.rindex("]")) + 1
        s = s[:k] + ",\n    " + new.replace("\n", "\n    ") + s[k:]
    json.loads(s)
    open(p, "w").write(s)

    src = os.path.join(ROOT, "src/data/tilesets")
    once(src + "/graphics.h", "gTilesetTiles_VillaDePula", "const u32 gTilesetTiles_PinestampAllotments[]",
         'const u32 gTilesetTiles_VillaDePula[] = INCGFX_U32("%s/tiles.png", ".4bpp.fastSmol");\n\nconst u16 gTilesetPalettes_VillaDePula[][16] =\n{\n' % SET
         + "".join('    INCGFX_U16("%s/palettes/%02d.pal", ".gbapal"),\n' % (SET, i) for i in range(16)) + "};\n\n")
    once(src + "/metatiles.h", "gMetatiles_VillaDePula", "const u16 gMetatiles_PinestampAllotments[]",
         'const u16 gMetatiles_VillaDePula[] = INCBIN_U16("%s/metatiles.bin");\nconst u16 gMetatileAttributes_VillaDePula[] = INCBIN_U16("%s/metatile_attributes.bin");\n\n' % (SET, SET))
    once(src + "/headers.h", "gTileset_VillaDePula", "const struct Tileset gTileset_PinestampAllotments =",
         "// Inside Villa de Pula and the furniture dealer's: the secret base's blocks, for the furniture, and the villa's own walls\n"
         "const struct Tileset gTileset_VillaDePula =\n{\n    .isCompressed = TRUE,\n    .isSecondary = TRUE,\n    .tiles = gTilesetTiles_VillaDePula,\n"
         "    .palettes = gTilesetPalettes_VillaDePula,\n    .metatiles = gMetatiles_VillaDePula,\n    .metatileAttributes = gMetatileAttributes_VillaDePula,\n    .callback = NULL,\n};\n\n")
    once(os.path.join(ROOT, "include/tilesets.h"), "gTileset_VillaDePula", "extern const struct Tileset gTileset_PinestampAllotments;\n", "extern const struct Tileset gTileset_VillaDePula;\n", after=True)
    p = os.path.join(ROOT, "include/constants/metatile_labels.h")
    lines = [l for l in open(p).read().split("\n") if "METATILE_VillaDePula_" not in l and l != "// gTileset_VillaDePula"]
    i = lines.index("// end of gTileset_Pinestamp*")
    lines[i + 1:i + 1] = ["// gTileset_VillaDePula"] + ["#define METATILE_VillaDePula_%-24s0x%x" % (n, v) for n, v in labels.items()]
    open(p, "w").write("\n".join(lines))

    # what's on disk must draw the rooms as they were drawn
    pair = tsio.Pair("primary/secret_base", "secondary/villa_de_pula")
    shots = []
    for n, (k, r, dusty) in drawn.items():
        raw = struct.unpack("<%dH" % (r.w * r.h), open(os.path.join(ROOT, "data/layouts", n, "map.bin"), "rb").read())
        im = Image.new("RGB", (r.w * 16, r.h * 16))
        for i, v in enumerate(raw):
            pair.render_meta(im, v & 1023, i % r.w * 16, i // r.w * 16)
        if k != "showroom":
            print(n, "draws back the same" if im.tobytes() == r.image().convert("RGB").tobytes() else "IS DIFFERENT")
        shots.append((n, im.convert("RGBA")))
        if not dusty:
            for y in range(r.h):
                print("   ", "".join("#" if raw[y * r.w + x] >> 10 & 3 else "D" if raw[y * r.w + x] >> 12 == 0 else "." for x in range(r.w)))
    V.sheet("installed_villa.png", "VILLA DE PULA AND THE FURNITURE DEALER'S, as installed", shots, 3)


if __name__ == "__main__":
    main()
