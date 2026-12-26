"""Install the findings wall (V2 of wall.py, picked by the owner 25 December) in the Kantu Falls visitor centre.

    .venv/bin/python dev_scripts/g7_palm_quests/install_wall.py            # check: tiles, metatiles, what would change
    .venv/bin/python dev_scripts/g7_palm_quests/install_wall.py --write

Six pinned photographs over cells 12-20 of the back wall; the two pot plants there go. The room has no free palette, so the
cards are tiles in the wall's own palette (7) and each Pokemon is a still sprite in its own colours (src/research.c,
PalmQuests_ShowWallPhotos), drawn between the two tile layers: the cards are NORMAL metatiles whose top layer is the wall
and the card with the window left open, and whose bottom layer behind a window is the backdrop colour. So a sprite only
shows through its window. Every combination of findings heard (64) has its own metatiles for cells 12-20, rows 0-1;
src/data/palm_wall.h lists them, with each photo's sprite centre.

Writes: the tileset's tiles.png, metatiles.bin, metatile_attributes.bin (free slots only), the room's map.bin (the bare
wall and no pots), map.json (the wall's signs over cells 12-20) and src/data/palm_wall.h.
Don't rerun --write after editing the room in Porymap without checking: it rebuilds cells 12-20 of rows 0-1 and row 2's pots.
"""
import json
import os
import struct
import sys

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, os.path.join(HERE, "..", "water_plant")]
import layout_view  # noqa: E402
import minis  # noqa: E402

ROOT = layout_view.kit.ROOT
LID = "LAYOUT_KANTU_FALLS_VISITOR_CENTRE"
TS = os.path.join(ROOT, "data/tilesets/secondary/kantu_falls_visitor_centre")
MAPDIR = os.path.join(ROOT, "data/maps/KantuFalls_VisitorCentre")
HEADER = os.path.join(ROOT, "src/data/palm_wall.h")
PAL = 7
X0, X1, ROWS = 12, 20, 2           # cells redrawn: every sprite's drawing stays inside them (checked)
POTS = [(13, 2), (20, 2)]
BARE = (17, 2)                     # the skirting cell the pots become
SIGNS = range(12, 21)

FACE, EDGE, SHADOW, PIN, PIN_HI = (231, 231, 231), (198, 198, 198), (115, 148, 132), (140, 82, 82), (255, 198, 206)
BACKDROP = [(140, 82, 82), (132, 181, 255), (82, 82, 82), (206, 239, 173), (66, 115, 214), (231, 165, 74)]
LAYER_NORMAL = 0


def photo_box(i):
    """card top-left: 24 px apart from x 193, the odd ones 2 px lower"""
    return 193 + i * 24, 5 if i % 2 == 0 else 7


def window(i):
    x, y = photo_box(i)
    return x + 1, y + 1, x + 21, y + 21          # 20 x 20, exclusive


def draw(base, heard):
    """the wall with the cards of the heard findings: RGB image, and a mask of window pixels -> photo index"""
    im = base.copy()
    px = im.load()
    win = {}

    def rect(x0, y0, x1, y1, c):
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                px[x, y] = c
    for i in range(6):
        x, y = photo_box(i)
        if i not in heard:
            rect(x + 10, y + 1, x + 11, y + 2, SHADOW)          # the pin's hole, waiting
            continue
        rect(x + 1, y + 1, x + 22, y + 24, SHADOW)
        rect(x, y, x + 21, y + 23, FACE)
        rect(x + 21, y + 1, x + 21, y + 23, EDGE)
        rect(x + 1, y + 23, x + 21, y + 23, EDGE)
        wx0, wy0, wx1, wy1 = window(i)
        rect(wx0, wy0, wx1 - 1, wy1 - 1, BACKDROP[i])
        for yy in range(wy0, wy1):
            for xx in range(wx0, wx1):
                win[(xx, yy)] = i
        rect(x + 10, y - 1, x + 11, y, PIN)
        rect(x + 10, y - 1, x + 10, y - 1, PIN_HI)
    return im, win


def sprites():
    """each photo's sprite centre in room pixels: the Pokemon's frame-0 drawing centred on the window, feet on its sill"""
    out = []
    for i, (_, path, _, _) in enumerate(minis.FINDINGS):
        d = os.path.join(ROOT, "graphics/pokemon", path)
        im = Image.open(os.path.join(d, "overworld.png"))
        h = im.height
        f = im.crop((0, 0, h, h)).point(lambda v: 255 if v else 0)
        bx0, by0, bx1, by1 = f.getbbox()
        wx0, wy0, wx1, wy1 = window(i)
        fx = (wx0 + wx1) // 2 - (bx0 + bx1) // 2
        fy = wy1 - by1
        assert fy + by0 >= 0 and fy + by1 <= ROWS * 16 and fx + bx0 >= X0 * 16 and fx + bx1 <= (X1 + 1) * 16, path
        out.append((path, fx + h // 2, fy + h // 2))
    return out


def species_const(path):
    p = path.split("/")
    return "SPECIES_" + p[0].upper() + ("_" + p[1].upper() if len(p) > 1 else "")


def main(write):
    pr = layout_view.pair(LID)
    s = pr.s
    pal = s.pals[PAL]
    lay = layout_view.LAYOUTS[LID]
    mpath = os.path.join(ROOT, lay["blockdata_filepath"])
    raw = open(mpath, "rb").read()
    cells = list(struct.unpack("<%dH" % (len(raw) // 2), raw))
    W = lay["width"]

    # the wall as it stands, both layers, cells X0-X1 rows 0-1
    base = Image.new("RGB", ((X1 - X0 + 1) * 16, ROWS * 16))
    for r in range(ROWS):
        for c in range(X1 - X0 + 1):
            pr.render_meta(base, cells[r * W + X0 + c] & 1023, c * 16, r * 16)
    full = Image.new("RGB", (21 * 16, ROWS * 16))
    full.paste(base, (X0 * 16, 0))
    for col in set(full.crop((X0 * 16, 0, (X1 + 1) * 16, ROWS * 16)).getdata()) - {(0, 0, 0)}:
        if col not in pal:
            sys.exit("the wall has colour %s, not in palette %d" % (col, PAL))

    def index(c):
        return pal.index(c, 1)

    # free slots: tiles and metatiles nothing points at (doors' tiles 496-511 kept), and metatiles no cell uses
    used_tiles = {0}
    for m in s.metatiles:
        for e in m:
            if (e & 1023) >= 512:
                used_tiles.add((e & 1023) - 512)
    free_tiles = [t for t in range(496) if t not in used_tiles]
    used_meta = {v & 1023 for v in cells}
    free_meta = [512 + i for i, m in enumerate(s.metatiles) if not any(m) and 512 + i not in used_meta and i > 0]
    old_png = Image.open(os.path.join(TS, "tiles.png"))
    # earlier runs: our own tiles are reused, so reruns don't grow the set
    tiles = {}            # pattern -> (tile number, hflip, vflip)

    def key(t):
        return tuple(v for row in t for v in row)

    for n in range(len(s.tiles)):
        t = s.tiles[n]
        for hf in (0, 1):
            for vf in (0, 1):
                v = [row[::-1] if hf else row for row in (t[::-1] if vf else t)]
                tiles.setdefault(key(v), (n, hf, vf))
    new_tiles = []

    def tile_entry(pattern):
        k = key(pattern)
        if k not in tiles:
            if not free_tiles:
                sys.exit("no free tiles left")
            n = free_tiles.pop(0)
            new_tiles.append((n, pattern))
            tiles[k] = (n, 0, 0)
        n, hf, vf = tiles[k]
        return (512 + n) | hf << 10 | vf << 11 | PAL << 12

    metas = {}            # 8 entries -> metatile id
    new_metas = []
    attr_of = {}
    table = []
    for subset in range(64):
        heard = {i for i in range(6) if subset >> i & 1}
        im, win = draw(full, heard)
        px = im.load()
        rows = []
        for r in range(ROWS):
            row = []
            for c in range(X0, X1 + 1):
                top, bottom = [], []
                for q in range(4):
                    ox, oy = c * 16 + (q % 2) * 8, r * 16 + (q // 2) * 8
                    t = [[0 if (ox + x, oy + y) in win else index(px[ox + x, oy + y]) for x in range(8)] for y in range(8)]
                    ws = {win[(ox + x, oy + y)] for y in range(8) for x in range(8) if (ox + x, oy + y) in win}
                    assert len(ws) <= 1
                    te = tile_entry(t)
                    top.append(te)
                    if ws:
                        k = index(BACKDROP[ws.pop()])
                        bottom.append(tile_entry([[k] * 8 for _ in range(8)]))
                    else:
                        bottom.append(te)
                entry = tuple(bottom + top)
                if entry not in metas:
                    if not free_meta:
                        sys.exit("no free metatiles left")
                    m = free_meta.pop(0)
                    metas[entry] = m
                    new_metas.append((m, entry))
                    attr_of[m] = s.attrs[(cells[r * W + c] & 1023) - 512] if (cells[r * W + c] & 1023) >= 512 else 0
                row.append(metas[entry])
            rows.append(row)
        table.append(rows)
    sp = sprites()
    print("new tiles %d (free left %d), new metatiles %d (free left %d)" % (len(new_tiles), len(free_tiles), len(new_metas), len(free_meta)))
    for path, cx, cy in sp:
        print("  photo %-15s sprite centre (%d, %d)" % (path, cx, cy))
    if not write:
        print("check only (--write to install)")
        return

    # tiles.png
    png = old_png.copy()
    need = max(n for n, _ in new_tiles) + 1 if new_tiles else 0
    if need > png.width // 8 * (png.height // 8):
        sys.exit("tiles.png too small")
    p = png.load()
    for n, t in new_tiles:
        tx, ty = n % (png.width // 8), n // (png.width // 8)
        for y in range(8):
            for x in range(8):
                p[tx * 8 + x, ty * 8 + y] = t[y][x]
    png.save(os.path.join(TS, "tiles.png"))
    # metatiles and attributes
    mt = bytearray(open(os.path.join(TS, "metatiles.bin"), "rb").read())
    at = list(struct.unpack("<%dH" % (os.path.getsize(os.path.join(TS, "metatile_attributes.bin")) // 2),
                            open(os.path.join(TS, "metatile_attributes.bin"), "rb").read()))
    for m, entry in new_metas:
        struct.pack_into("<8H", mt, (m - 512) * 16, *entry)
        at[m - 512] = (attr_of[m] & 0x0FFF) | LAYER_NORMAL << 12
    open(os.path.join(TS, "metatiles.bin"), "wb").write(bytes(mt))
    open(os.path.join(TS, "metatile_attributes.bin"), "wb").write(struct.pack("<%dH" % len(at), *at))
    # map.bin: the bare wall (nothing heard) and no pots
    for r in range(ROWS):
        for c in range(X0, X1 + 1):
            cells[r * W + c] = (cells[r * W + c] & ~1023) | table[0][r][c - X0]
    for x, y in POTS:
        cells[y * W + x] = cells[BARE[1] * W + BARE[0]]
    open(mpath, "wb").write(struct.pack("<%dH" % len(cells), *cells))
    # map.json: the wall's signs over the photos
    jp = os.path.join(MAPDIR, "map.json")
    jraw = open(jp).read()
    d = json.loads(jraw)
    keep = [b for b in d["bg_events"] if b.get("script") != "PalmQuests_EventScript_FindingsWall"]
    for x in SIGNS:
        keep.append({"type": "sign", "x": x, "y": 2, "elevation": 0, "player_facing_dir": "BG_EVENT_PLAYER_FACING_NORTH",
                     "script": "PalmQuests_EventScript_FindingsWall"})
    d["bg_events"] = keep
    open(jp, "w").write(json.dumps(d, indent=2, ensure_ascii=False) + "\n")
    # the table
    out = ["// Generated by dev_scripts/g7_palm_quests/install_wall.py: the findings wall in the Kantu Falls visitor centre.",
           "// Cells %d-%d of rows 0-1 for every set of findings heard (bit = PALM_QUEST_*), and each photo's sprite." % (X0, X1),
           "#define PALM_WALL_X0 %d" % X0,
           "#define PALM_WALL_COLS %d" % (X1 - X0 + 1),
           "#define PALM_WALL_ROWS %d" % ROWS, "",
           "static const u16 sPalmWallMetatiles[64][PALM_WALL_ROWS][PALM_WALL_COLS] = {"]
    for subset, rows in enumerate(table):
        out.append("    [%d] = {%s}," % (subset, ", ".join("{" + ", ".join("0x%03X" % m for m in row) + "}" for row in rows)))
    out += ["};", "", "// species, centre of its 32 x 32 sprite in room pixels (from the room's top-left)",
            "static const struct { u16 species; s16 x, y; } sPalmWallPhotos[PALM_QUEST_COUNT] = {"]
    for path, cx, cy in sp:
        out.append("    { %s, %d, %d }," % (species_const(path), cx, cy))
    out.append("};")
    open(HEADER, "w").write("\n".join(out) + "\n")
    print("written")


if __name__ == "__main__":
    main("--write" in sys.argv)
