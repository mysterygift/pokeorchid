"""Build the abandoned house's two secondary tilesets from the supplied sheets in src/.

    gTileset_AbandonedHouse        outside: the ruined house, cobbles, weeds, graffiti (pairs with gTileset_General)
    gTileset_AbandonedHouseInside  every room: the wooden house, then the concrete basement (pairs with any primary)

Two sets, because the sheets hold about 620 different tiles and a secondary has room for 512. Each keeps the sheet's own
8-wide layout, so Porymap's metatile list looks like the sheet. Colours come from colours.py; the pixels are the sheets' own.

Pieces with see-through parts get a ground in the bottom layer (GROUND below). Porymap can swap that ground later without
new tiles. Re-running overwrites edits made to these tilesets in Porymap.

The inside set ends with the haunted furniture (haunted_depth.py), from metatile 0x328. The television's lower cell is
METATILE_AbandonedHouseInside_TV_Off / _TV_On. The set is full: 491 of 496 tiles, all 7 palettes. Shaded floorboards are the
lit ones in a darker palette.

usage: .venv/bin/python dev_scripts/abandoned_house_tileset/build.py [preview folder]
"""
import os
import random
import struct
import sys

from PIL import Image

import haunted_depth as haunted
from colours import HOUSE, STONE, check, recolour

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.join(HERE, "..", "..")
BLACK = (0, 0, 0)
BACKDROP = (115, 197, 164)                               # what vanilla palettes keep in slot 0
DOOR, COVERED, NORMAL = 0x60, 1, 0                       # MB_NON_ANIMATED_DOOR; METATILE_LAYER_TYPE_*
SOUTH_ARROW, EAST_ARROW, WEST_ARROW = 0x65, 0x62, 0x63   # MB_*_ARROW_WARP
DOOR_TILES = 496                                         # the game draws opening doors in the last tiles
SHADE = {(213, 189, 131): (180, 139, 90), (180, 139, 90): (148, 106, 57), (148, 106, 57): (123, 82, 49),
         (205, 131, 123): (164, 98, 90), (164, 98, 90): (131, 74, 65)}                    # floorboards and carpet in shadow
GRASS = (0x2002, 0x2003, 0x2003, 0x2002)                 # General's plain grass, metatile 0x001


def load(name, scale, table):
    src = Image.open(os.path.join(HERE, "src", name)).convert("RGBA")
    src = src.resize((src.width // scale, src.height // scale), Image.NEAREST)
    out = src.copy()
    recolour(out, table)
    bad = check(src, out, table)
    assert not bad, bad
    return out


SHEETS = {"house": load("house_2x.png", 2, HOUSE), "stone": load("outside_and_basement.png", 1, STONE)}


def quad(sheet, col, row, q):
    """one 8x8 tile of a sheet, as 64 colours (None = see-through). None for the red "unused" boxes"""
    px = SHEETS[sheet].load()
    if px[col * 16 + 8, row * 16 + 8][:3] == (255, 0, 0) or px[col * 16, row * 16][:3] == (255, 0, 0):
        return None
    x0, y0 = col * 16 + q % 2 * 8, row * 16 + q // 2 * 8
    return tuple(px[x0 + x, y0 + y][:3] if px[x0 + x, y0 + y][3] else None for y in range(8) for x in range(8))


def cell(sheet, col, row):
    c = [quad(sheet, col, row, q) for q in range(4)]
    return None if c[0] is None else c


VOID = [(BLACK,) * 64] * 4
PLANKS = cell("house", 3, 0)                             # light floorboards
FLOOR = cell("stone", 0, 3)                              # basement floor
WOOD = [cell("house", 2, 2), cell("house", 2, 3)]        # plain wooden wall, upper and lower
# plain concrete wall: the right half of the first wall cell, used twice
CONCRETE = [[cell("stone", 0, r)[q] for q in (1, 1, 3, 3)] for r in (0, 1)]
COBBLES = cell("stone", 1, 11)


def house_ground(col, row, c):
    if row == 1 and col in (0, 7):
        return VOID                                      # outer corners of the walls
    if row in (6, 7) and col < 2:
        return WOOD[row - 6]                             # cobwebs hang on the wall
    if row == 19 and col == 7:
        return WOOD[0]                                   # the clock's crest
    if row >= 14 and any(BLACK in t for t in c):
        return VOID                                      # rug ends over the pit
    return PLANKS


def stone_ground(col, row, c):
    if row < 2 and col == 7:
        return CONCRETE[row]                             # the ladder
    if row in (13, 14):
        return CONCRETE[row - 13]                        # graffiti
    if (row < 2 or row in (6, 7)) and col < 7 or row == 8 and col in (2, 4):
        return VOID                                      # behind the walls
    return FLOOR


def sheet_rows(sheet, rows, ground):
    """metatiles in sheet order: None = blank, else (bottom, top, behaviour, layer)"""
    out = []
    for row in rows:
        for col in range(8):
            c = cell(sheet, col, row)
            if c is None:
                out.append(None)
                continue
            way = DOOR if (sheet, col, row) in DOORS else 0
            if not any(None in t for t in c):
                out.append((c, None, way, COVERED))
                continue
            # the top of the tall post stands in front of anyone behind it
            layer = NORMAL if (sheet, row) == ("house", 12) and col in (3, 4) else COVERED
            out.append((ground(col, row, c), c, way, layer))
    return out


def over(sheet, col, row, ground):
    return ground, cell(sheet, col, row), 0, COVERED


# cells a person walks up into: fireplace-side doorway, ladder, hole in the basement wall, front door
DOORS = {("house", 6, 3), ("stone", 7, 1), ("stone", 4, 5), ("stone", 3, 21)}


def inside():
    """rows 0-22 the house sheet, 23-32 the basement, 33-34 graffiti with spare grounds beside it, 35-36 more of those"""
    m = sheet_rows("house", range(23), house_ground) + sheet_rows("stone", list(range(10)) + [13, 14], stone_ground)
    at = 33 * 8
    for r in (0, 1):
        m[at + 8 * r + 3] = (CONCRETE[r], None, 0, COVERED)                            # plain concrete wall
        for i in (0, 1):
            m[at + 8 * r + 4 + i] = over("house", i, 6 + r, CONCRETE[r])               # cobwebs on concrete
            m[at + 8 * r + 6 + i] = over("house", i, 6 + r, PLANKS)                    # cobwebs on the floorboards
    for r in (0, 1):
        m += [over("stone", i, 13 + r, FLOOR) for i in range(3)]                       # graffiti on the basement floor
        m += [over("stone", i, 13 + r, WOOD[r]) for i in range(3)]                     # and on the wooden wall
        m += [over("house", 7, 7 + r, FLOOR), over("stone", 7, 2 + r, PLANKS)]         # rubble; hammer and bones
    return m


def haunted_rows():
    """two-cell pieces, 8 wide. Rows 0-1 stand against the wooden wall; rows 2-3 hang on it, then the tops again for pieces out
    in a room (their lower cells are the ones in row 1), and eyes in the dark. The television: 0 off, 1 on"""
    for q in range(4):
        for i in range(64):
            haunted.FLOOR[q % 2 * 8 + i % 8, q // 2 * 8 + i // 8] = PLANKS[q][i]
    stand = [haunted.cells(n) for n in ("tv off", "tv on", "candelabra", "armchair", "armchair watching", "bookcase",
                                        "bookcase watching")]
    hang = [haunted.cells(n) for n in ("portrait", "portrait watching", "boarded window")]
    eyes = haunted.eyes()
    dark = [(VOID, [eyes if q == k else (None,) * 64 for q in range(4)], 0, COVERED) for k in (0, 3)]
    rows = [(WOOD[1], up, 0, COVERED) for up, _ in stand] + [dark[0]]
    rows += [(PLANKS, low, 0, COVERED) for _, low in stand] + [dark[1]]
    rows += [(WOOD[0], up, 0, COVERED) for up, _ in hang] + [(PLANKS, stand[k][0], 0, NORMAL) for k in (0, 2, 3, 4, 5)]
    return rows + [(WOOD[1], low, 0, COVERED) for _, low in hang]


def ways():
    """last of the inside set: basement floor that leads out at the foot of a room (the manor's cellar)"""
    return [(FLOOR, None, SOUTH_ARROW, COVERED)]


def outside():
    """rows 0-2 cobbles, weeds and stones, 3-4 graffiti, 5-11 the house; weeds on cobbles fill the sheet's unused boxes"""
    def ground(col, row, c):
        return COBBLES if row in (13, 14) else GRASS
    m = sheet_rows("stone", range(10, 22), ground)
    for r in (0, 1):
        for i in range(3):
            m[(3 + r) * 8 + 3 + i] = over("stone", 3 + i, 10 + r, COBBLES)
    return m


def flips(t):
    """the tile as drawn, then mirrored, upside down, both: (hflip, vflip) = bit 0, bit 1"""
    rows = [t[i * 8:i * 8 + 8] for i in range(8)]
    return [sum((r[::-1] if f & 1 else r for r in (rows[::-1] if f & 2 else rows)), ()) for f in range(4)]


def shade(t):
    return tuple(SHADE.get(c, c) for c in t)


def shaded(tiles):
    """{shaded tile: the lit tile it is one step down from}. They share pixels if the palettes line up, slot for slot"""
    known = {f: t for t in tiles for f in flips(t)}
    out = {}
    for t in sorted(tiles, key=str):
        d = shade(t)
        if d != t and {c for c in t if c} <= set(SHADE) | {BLACK} and t not in out.values() and d in known:
            out[d] = t
    return {d: t for d, t in out.items() if t not in out}


def palettes(tiles, together=()):
    """share the tiles' colours between as few 15-colour palettes as possible. Returns a list of colour lists.
    together: groups of colours, each of which gets a palette of its own to start from"""
    sets = {frozenset(c for c in t if c) for t in tiles}
    sets = sorted((s for s in sets if not any(s < o for o in sets)), key=lambda s: (-len(s), sorted(s)))
    best, rng = None, random.Random(1)
    for _ in range(400):
        bins = [set(g) for g in together if g]
        for s in sets:
            fit = [b for b in bins if len(b | s) <= 15]
            if fit:
                min(fit, key=lambda b: len(b | s) - len(b)).update(s)
            else:
                bins.append(set(s))
        if best is None or (len(bins), sum(map(len, bins))) < (len(best), sum(map(len, best))):
            best = bins
        rng.shuffle(sets)
    assert len(best) <= 7, len(best)
    return [sorted(b, key=lambda c: (-sum(c), c)) for b in best]


def pack(metas, share_shade=False):
    """metatiles -> (palettes, tiles, metatile entries, attributes)"""
    cells = [c for m in metas if m for c in m[:2] if c and c is not GRASS]
    every = {t for c in cells for t in c}
    dark = shaded(every) if share_shade else {}
    lit = {c for t in dark.values() for c in t if c}
    pals = palettes(every - set(dark), [lit] + [{haunted.C[c] for c in g} for g in haunted.PALETTES if share_shade])
    if dark:
        home = next(i for i, p in enumerate(pals) if lit <= set(p))
        pals.append([SHADE.get(c, c) for c in pals[home]])
        assert len(pals) <= 7
    tiles, index = [(0,) * 64], {}

    def entry(t):
        if not any(t):
            return 0
        if t in dark:
            return entry(dark[t]) & 0xFFF | (len(pals) + 5) << 12                         # the lit tile in the shade palette
        n = next(i for i, p in enumerate(pals) if {c for c in t if c} <= set(p))
        t = tuple(pals[n].index(c) + 1 if c else 0 for c in t)
        if t not in index:
            for f, v in enumerate(flips(t)):
                index.setdefault(v, (len(tiles), f))
            tiles.append(t)
        k, f = index[t]
        return (k + 512) | f << 10 | (n + 6) << 12

    data, attr = [], []
    for m in metas:
        low, top, way, layer = m or (None, None, 0, NORMAL)
        for c in (low, top):
            data += [0] * 4 if c is None else list(c) if c is GRASS else [entry(t) for t in c]
        attr.append(way | layer << 12)
    assert len(metas) <= 512
    return pals, tiles, data, attr


def write(folder, metas, share_shade=False):
    pals, tiles, data, attr = pack(metas, share_shade)
    assert len(tiles) <= DOOR_TILES, len(tiles)
    out = os.path.join(ROOT, "data/tilesets/secondary", folder)
    os.makedirs(os.path.join(out, "palettes"), exist_ok=True)
    for n in range(16):
        pal = [BACKDROP] + pals[n - 6] if 0 <= n - 6 < len(pals) else []
        with open(os.path.join(out, "palettes", "%02d.pal" % n), "w", newline="") as f:
            f.write("JASC-PAL\r\n0100\r\n16\r\n" + "".join("%d %d %d\r\n" % c for c in pal + [BLACK] * (16 - len(pal))))
    im = Image.new("P", (128, (len(tiles) + 15) // 16 * 8), 0)
    im.putpalette([17 * (15 - i // 3) for i in range(48)])
    for n, t in enumerate(tiles):
        for i, c in enumerate(t):
            im.putpixel((n % 16 * 8 + i % 8, n // 16 * 8 + i // 8), c)
    im.save(os.path.join(out, "tiles.png"), bits=4)
    with open(os.path.join(out, "metatiles.bin"), "wb") as f:
        f.write(struct.pack("<%dH" % len(data), *data))
    with open(os.path.join(out, "metatile_attributes.bin"), "wb") as f:
        f.write(struct.pack("<%dH" % len(attr), *attr))
    print("%-24s %d tiles, %d palettes %s, metatiles 0x200-0x%X" % (folder, len(tiles), len(pals), [len(p) for p in pals],
                                                                  511 + len(metas)))


def verify(folder, metas):
    """read the files back and compare every pixel with the recoloured sheets"""
    sys.path.insert(0, os.path.join(ROOT, "dev_scripts/rail_tileset"))
    import tsio
    pair = tsio.Pair("primary/general", "secondary/" + folder)
    sheet = Image.new("RGB", (128, (len(metas) + 7) // 8 * 16))
    for n, m in enumerate(metas):
        x0, y0 = n % 8 * 16, n // 8 * 16
        pair.render_meta(sheet, n + 512, x0, y0)
        if not m:
            continue
        for q in range(4):
            for i in range(64):
                want = (m[1] and m[1][q][i]) or (None if m[0] is GRASS else m[0][q][i])
                got = sheet.getpixel((x0 + q % 2 * 8 + i % 8, y0 + q // 2 * 8 + i // 8))
                assert want is None or got == want, (folder, hex(n + 512), q, i, got, want)
    print(folder, "reads back exactly")
    return sheet


if __name__ == "__main__":
    for NAME, METAS in (("abandoned_house", outside()), ("abandoned_house_inside", inside() + haunted_rows() + ways())):
        write(NAME, METAS, NAME.endswith("inside"))
        SHEET = verify(NAME, METAS)
        if len(sys.argv) > 1:
            SHEET.resize((SHEET.width * 4, SHEET.height * 4), Image.NEAREST).save(os.path.join(sys.argv[1], NAME + ".png"))
