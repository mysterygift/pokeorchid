"""
Export the Pokétopia Pass (mock_pass.py, approved 2026-12-09) to game assets.

Writes (under the repo root):
  graphics/poketopia_pass/book.png        BG2 tiles: open book (both tilemaps) + 4 grid tiles (BG3) at the end
  graphics/poketopia_pass/book.bin        BG2 tilemap 32x32: open book
  graphics/poketopia_pass/book_right.bin  BG2 tilemap: right half only (while the cover swings open / shut)
  graphics/poketopia_pass/book.pal        pass palette (BG pal 0 book, pal 1 page windows)
  graphics/poketopia_pass/grid.pal        grid palette (BG pal 3)
  graphics/poketopia_pass/map.png         BG1 tiles: the printed Pokétopia map + the photo background
  graphics/poketopia_pass/map.bin         BG1 tilemap: MAP spread
  graphics/poketopia_pass/photo.bin       BG1 tilemap: PASS spread: inner-cover border + crest (pal 1) and the pale
                                          blue behind the passport photo (pal 2)
  graphics/poketopia_pass/map.pal         map palette (BG pal 2)
  graphics/poketopia_pass/parts.png       4bpp parts sheet (pass palette) blitted into the page windows
  graphics/poketopia_pass/cover_front.png OBJ 2x3 sprites (64x64 x4, 64x32 x2, 1D order), cover / inside / leaf
  graphics/poketopia_pass/cover_inside.png
  graphics/poketopia_pass/leaf.png
  graphics/poketopia_pass/tabs.png        OBJ 32x32 x3 (PASS, MAP, SYMBOLS); tabs.pal = pal 0 normal, pal 1 gold
  graphics/poketopia_pass/cursor.png      OBJ 32x32 gold ring + 8x8 bracket corner (tabs.pal pal 1)
  graphics/poketopia_pass/markers.png     OBJ 16x16 x11 map markers; markers.pal = pal 0 (A) + pal 1 (B)
  graphics/poketopia_pass/medals.png      OBJ 32x32 x12 symbols (6 facilities x silver, gold)
  graphics/poketopia_pass/coins.png       OBJ 16x16 x2 plain coins (silver, gold)
  graphics/poketopia_pass/medals.pal      pal 0 metals, pal 1 the same with silver -> unearned slate
  src/data/poketopia_pass.h               generated constants (parts rects, geometry, nodes, cells)

usage: export_pass.py
"""
import math
import os
import sys

KIT = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, KIT)
os.chdir(KIT)
from PIL import Image  # noqa: E402
from kit import *  # noqa: E402,F401
from backdrop import GRID_PAL, grid_tile_image  # noqa: E402
import pass_art as P  # noqa: E402
import mock_pass as M  # noqa: E402
from pass_art import (PAPER, PAPER_SHADE, PAPER_DARK, LEATHER_DARK, LEATHER, LEATHER_LIGHT, PRINT,  # noqa: E402
                      GOLD_DARK, GOLD, GOLD_LIGHT, LPAGE, RPAGE, SPINE)
from battle_ext import big_round_box, silhouette  # noqa: E402

ROOT = os.path.abspath(os.path.join(KIT, "..", ".."))
OUT = os.path.join(ROOT, "graphics", "poketopia_pass")
HDR = os.path.join(ROOT, "src", "data", "poketopia_pass.h")
W, H = 240, 160
LWIN, RWIN, WIN_Y = 8, 112, 8      # page window origins (screen px)


def pad16(p):
    return [snap(tuple(c)) for c in p] + [(0, 0, 0)] * (16 - len(p))


def save(im, path, pal):
    flat = [c for rgb in pad16(pal) for c in rgb]
    out = im.copy()
    out.putpalette(flat + [0] * (768 - len(flat)))
    out.save(path, transparency=0)


def p_img(w, h, pal):
    im = Image.new("P", (w, h), 0)
    im.putpalette([c for rgb in pad16(pal) for c in rgb] + [0] * (768 - 48))
    return im


def tilemap_cells(tm, w_cells=30):
    cells = [None] * (32 * 32)
    for i, item in enumerate(tm):
        cells[(i // w_cells) * 32 + i % w_cells] = item
    return cells


PASS_PAL = P.pass_palette("M")     # name colours are patched at runtime from the save's gender
A = []                             # generated header lines


def define(name, val, comment=""):
    A.append("#define %-32s %s%s" % (name, val, ("  // " + comment) if comment else ""))


PHOTO = (RPAGE[0] + 7, 24, 42, 50)      # x, y, w, h of the passport photo hole


# ---------------------------------------------------------------- BG2 book + BG3 grid
def export_book():
    full = p_img(W, H, PASS_PAL)
    P.book_base(Canvas(full))
    right = p_img(W, H, PASS_PAL)
    P.book_base(Canvas(right), left=False, right=True)
    tiles, tm = to_tiles(full)
    tiles, tm_r = to_tiles(right, base=tiles)
    n_book = len(tiles)
    g = grid_tile_image().load()
    for ty in range(2):
        for tx in range(2):
            tiles.append(tuple(g[tx * 8 + x, ty * 8 + y] for y in range(8) for x in range(8)))
    assert len(tiles) <= 256, len(tiles)          # BG3 map at screenblock 28 sits in charblock 3 from tile 256
    save(tiles_to_image(tiles, full), os.path.join(OUT, "book.png"), PASS_PAL)
    write_tilemap(os.path.join(OUT, "book.bin"), tilemap_cells(tm))
    write_tilemap(os.path.join(OUT, "book_right.bin"), tilemap_cells(tm_r))
    write_jasc(os.path.join(OUT, "book.pal"), pad16(PASS_PAL))
    write_jasc(os.path.join(OUT, "grid.pal"), pad16(GRID_PAL))
    define("PASS_BOOK_TILES", len(tiles))
    define("PASS_GRID_TILE", n_book, "first of the 4 grid tiles (TL, TR, BL, BR)")
    print("book tiles", len(tiles))


# ---------------------------------------------------------------- BG1 map + photo background

def write_tilemap_pals(path, cells, pals):
    import struct
    out = bytearray()
    for item, pal in zip(cells, pals):
        if item is None:
            out += struct.pack("<H", 0)
        else:
            t, hf, vf = item
            out += struct.pack("<H", t | (hf << 10) | (vf << 11) | (pal << 12))
    open(path, "wb").write(out)


def export_map():
    im = p_img(W, H, P.MAP_PAL)
    M.draw_map(Canvas(im))
    ph = p_img(W, H, P.MAP_PAL)
    x, y, w, h = PHOTO
    Canvas(ph).rect(x, y, x + w - 1, y + h - 1, P.M_SEA_LT)
    decor = p_img(W, H, PASS_PAL)
    part = p_img(96, 116, PASS_PAL)
    part_decor(Canvas(part))
    decor.paste(part, (12, 28))
    tiles, tm = to_tiles(im)
    tiles, tm_p = to_tiles(ph, base=tiles)
    tiles, tm_d = to_tiles(decor, base=tiles)
    assert len(tiles) <= 512, len(tiles)
    save(tiles_to_image(tiles, im), os.path.join(OUT, "map.png"), P.MAP_PAL)
    write_tilemap(os.path.join(OUT, "map.bin"), tilemap_cells(tm), pal_num=2)
    cells, pals = [], []
    for c_p, c_d in zip(tm_p, tm_d):
        if c_d[0] != 0:
            cells.append(c_d)
            pals.append(1)
        else:
            cells.append(c_p)
            pals.append(2)
    write_tilemap_pals(os.path.join(OUT, "photo.bin"), tilemap_cells(cells), tilemap_cells(pals))
    write_jasc(os.path.join(OUT, "map.pal"), pad16(P.MAP_PAL))
    print("map tiles", len(tiles))


# ---------------------------------------------------------------- parts sheet (page windows)
PW = 128          # sheet width
PAGE_W = RPAGE[1] - RPAGE[0] - 11      # 93: standard pill width on a page


def part_hdr(w):
    """Header pill without pictogram or title (both are drawn on top in the game)."""
    def fn(cv):
        rounded_box(cv, 0, 0, w, 15, 4, LEATHER, INK, LEATHER_LIGHT, LEATHER_DARK)
        cv.vline(17, 1, 13, INK)
        for yy in range(1, 14):
            for xx in range(1, 17):
                if cv.get(xx, yy) in (LEATHER, LEATHER_LIGHT, LEATHER_DARK):
                    cv.set(xx, yy, LEATHER_DARK if yy == 13 or xx == 16 else (LEATHER if yy > 1 else LEATHER_LIGHT))
    return fn


def part_cap(h):
    """Cap pill without its pictogram."""
    def fn(cv):
        rounded_box(cv, 0, 0, PAGE_W, h, 4, PAPER, INK, WHITE, PAPER_SHADE)
        for py in range(1, h - 1):
            for px in range(1, 19):
                if cv.get(px, py) in (PAPER, WHITE, PAPER_SHADE):
                    cv.set(px, py, LEATHER_DARK if py == h - 2 else (LEATHER if py > 1 else LEATHER_LIGHT))
        cv.vline(19, 1, h - 2, INK)
    return fn


def part_btn(sel):
    def fn(cv):
        M.pill_button(cv, 0, 0, PAGE_W, "", sel)
    return fn


def part_pill(h, face, light, dark):
    return lambda cv: rounded_box(cv, 0, 0, PAGE_W, h, 4, face, INK, light, dark)


def part_pict(key):
    return lambda cv: P.pict(cv, 0, 0, key, WHITE, INK)


def part_decor(cv):
    """PASS left page: wave border + crest (window-local origin = (12, 28))."""
    ox, oy = 12, 28
    lx0, lx1 = LPAGE
    for (x0, y0, x1, y1, c) in ((lx0 + 4, 28, lx1 - 6, 143, LEATHER_LIGHT), (lx0 + 6, 30, lx1 - 8, 141, PRINT)):
        for x in range(x0, x1 + 1):
            cv.set(x - ox, y0 - oy, c)
            cv.set(x - ox, y1 - oy, c)
        for y in range(y0, y1 + 1):
            cv.set(x0 - ox, y - oy, c)
            cv.set(x1 - ox, y - oy, c)
    cx = (lx0 + lx1) // 2
    P.crest(cv, cx - 15 - ox, 40 - oy, LEATHER, LEATHER_DARK, GOLD, LEATHER_LIGHT, LEATHER, GOLD_DARK)


def part_stampbox(cv):
    M.stamped_box(cv, 0, 0, M.CELL_W, M.CELL_H)


def part_dashbox(cv):
    M.dashed_box(cv, 0, 0, M.CELL_W, M.CELL_H, PAPER_SHADE)


def part_slot(key):
    return lambda cv: M.empty_slot(cv, 11, 11, key)


def part_rosette(state, key=None):
    """Rosette on the SYMBOLS right page, origin = (mcx - 15, mcy - 15)."""
    def fn(cv):
        mcx, mcy = 15, 15
        for side in (-1, 1):
            for k in range(14):
                yy = mcy + 4 + k
                xx = mcx + side * (4 + k // 3)
                cv.hline(min(xx, xx + side * 5), max(xx, xx + side * 5), yy, LEATHER if k < 12 else LEATHER_DARK)
                cv.set(xx, yy, INK)
                cv.set(xx + side * 6, yy, INK)
            cv.hline(min(mcx + side * 8, mcx + side * 14), max(mcx + side * 8, mcx + side * 14), mcy + 18, INK)
        disc(cv, mcx, mcy, 15, GOLD if state == "gold" else (PAPER_SHADE if state == "none" else WHITE), INK)
        if state == "none":
            disc(cv, mcx, mcy, 12, PAPER, None)
    return fn


PARTS = [
    ("HDR_L", 97, 15, part_hdr(97)),
    ("HDR_R", 96, 15, part_hdr(96)),
    ("CAP15", PAGE_W, 15, part_cap(15)),
    ("CAP17", PAGE_W, 17, part_cap(17)),
    ("CAP30", PAGE_W, 30, part_cap(30)),
    ("BTN", PAGE_W, 15, part_btn(False)),
    ("BTN_SEL", PAGE_W, 15, part_btn(True)),
    ("GOLD15", PAGE_W, 15, part_pill(15, GOLD, GOLD_LIGHT, GOLD_DARK)),
    ("ROW17", PAGE_W, 17, part_pill(17, PAPER, WHITE, PAPER_SHADE)),
    ("STAMPBOX", M.CELL_W, M.CELL_H, part_stampbox),
    ("DASHBOX", M.CELL_W, M.CELL_H, part_dashbox),
    ("ROS_GOLD", 31, 34, part_rosette("gold")),
    ("ROS_SILVER", 31, 34, part_rosette("silver")),
    ("ROS_NONE", 31, 34, part_rosette("none")),
]
for f in P.FACILITIES:
    PARTS.append(("SLOT_" + f["key"].upper(), 23, 23, part_slot(f["key"])))
PICT_KEYS = ["spire", "club", "garden", "market", "factory", "dungeon", "rail", "city", "anchor", "moon",
             "map", "stamp", "bp", "brain"]
DIG = {"0": ["XXX", "X.X", "X.X", "X.X", "XXX"], "1": [".X.", "XX.", ".X.", ".X.", "XXX"],
       "2": ["XXX", "..X", "XXX", "X..", "XXX"], "3": ["XXX", "..X", ".XX", "..X", "XXX"],
       "4": ["X.X", "X.X", "XXX", "..X", "..X"], "5": ["XXX", "X..", "XXX", "..X", "XXX"],
       "6": ["XXX", "X..", "XXX", "X.X", "XXX"], "7": ["XXX", "..X", ".X.", ".X.", ".X."],
       "8": ["XXX", "X.X", "XXX", "X.X", "XXX"], "9": ["XXX", "X.X", "XXX", "..X", "XXX"]}


def part_digit(ch):
    """Perforated serial digit (punched holes, 2 px pitch)."""
    def fn(cv):
        for r, row in enumerate(DIG[ch]):
            for q, c in enumerate(row):
                if c == "X":
                    cv.set(q * 2, r * 2, PAPER_DARK)
    return fn


for ch in "0123456789":
    PARTS.append(("DIG_" + ch, 5, 9, part_digit(ch)))
for k in PICT_KEYS:
    w, h = P.pict_size(k)
    PARTS.append(("PICT_" + k.upper(), w, h, part_pict(k)))


def export_parts():
    # shelf-pack the parts into a 128 px wide sheet
    placed, x, y, row_h = [], 0, 0, 0
    for name, w, h, fn in PARTS:
        if x + w > PW:
            x, y, row_h = 0, y + row_h + 1, 0
        placed.append((name, x, y, w, h, fn))
        x += w + 1
        row_h = max(row_h, h)
    sheet_h = (y + row_h + 7) // 8 * 8
    sheet = p_img(PW, sheet_h, PASS_PAL)
    for name, x, y, w, h, fn in placed:
        part = p_img(w, h, PASS_PAL)
        fn(Canvas(part))
        sheet.paste(part, (x, y))
    save(sheet, os.path.join(OUT, "parts.png"), PASS_PAL)
    define("PASS_PARTS_W", PW)
    define("PASS_PARTS_H", sheet_h)
    A.append("enum PassPart\n{")
    for name, *_ in placed:
        A.append("    PART_%s," % name)
    A.append("    PART_COUNT,\n};")
    A.append("static const u16 sPassParts[PART_COUNT][4] = // x, y, w, h in parts.png")
    A.append("{")
    for name, x, y, w, h, _ in placed:
        A.append("    [PART_%s] = {%d, %d, %d, %d}," % (name, x, y, w, h))
    A.append("};")
    print("parts sheet", PW, "x", sheet_h)


# ---------------------------------------------------------------- OBJ: cover / leaf (2x3 sprites)
SPR_GRID = [(0, 0, 64, 64), (64, 0, 64, 64), (0, 64, 64, 64), (64, 64, 64, 64), (0, 128, 64, 32), (64, 128, 64, 32)]


def obj_strip(src):
    """Cut a <=128x160 image into the 6 sprites, stacked in a 64-wide strip in 1D tile order."""
    strip = Image.new("P", (64, 320), 0)
    strip.putpalette(src.getpalette())
    y = 0
    for (sx, sy, w, h) in SPR_GRID:
        strip.paste(src.crop((sx, sy, sx + w, sy + h)), (0, y))
        y += h
    return strip


def export_cover():
    for name, im in (("cover_front", P.cover_front("M")), ("cover_inside", P.cover_inside("M")),
                     ("leaf", P.leaf_image("M"))):
        save(obj_strip(im), os.path.join(OUT, name + ".png"), PASS_PAL)
    define("PASS_COVER_W", P.CLOSED_W)
    define("PASS_COVER_H", P.COVER[3])
    define("PASS_LEAF_W", RPAGE[1] - RPAGE[0] + 1)
    define("PASS_LEAF_H", P.PAGE_B - P.PAGE_T + 1)


# ---------------------------------------------------------------- OBJ: tabs + cursor
TAB_COLS = ["blue", "green", "red"]
GOLD_RAMP = ((248, 240, 168), (248, 208, 88), (216, 128, 32))
TAB_PAL = [(0, 0, 0), (40, 40, 64), (248, 248, 248)] + [c for k in TAB_COLS for c in P.RAMPS[k]]
TAB_GOLD = [(0, 0, 0), (40, 40, 64), (40, 40, 64)] + list(GOLD_RAMP) * 3


def export_tabs():
    sheet = p_img(32, 96, TAB_PAL)
    cv = Canvas(sheet)
    for i, (key, _, col) in enumerate(P.TABS):
        k = TAB_COLS.index(col)
        L, F, D = 3 + k * 3, 4 + k * 3, 5 + k * 3
        big_round_box(cv, -6, i * 32, P.TAB_W + 10, P.TAB_H, 4, F, 1, L, D)   # left 4 px tuck under the cover
        pw, ph = P.pict_size(key)
        P.pict(cv, 3 + (P.TAB_W - pw + 1) // 2, i * 32 + 1 + (P.TAB_H - 2 - ph + 1) // 2, key, 2, D)
    save(sheet, os.path.join(OUT, "tabs.png"), TAB_PAL)
    write_jasc(os.path.join(OUT, "tabs.pal"), pad16(TAB_PAL) + pad16(TAB_GOLD))
    # cursor: ring 32x32 (21 px ring centred at 16,16) + bracket corner 8x8, gold = tabs.pal pal 1 (3 L, 4 F, 5 D)
    cur = p_img(32, 40, TAB_GOLD)
    cc = Canvas(cur)
    r = 9.5
    c = 16
    ring(cc, c, c, r + 1, 1, 1.0)
    ring(cc, c, c, r, 4, 1.3)
    ring(cc, c, c, r - 1.3, 5, 0.7)
    for y in range(32):
        for x in range(32):
            d = math.hypot(x + 0.5 - c, y + 0.5 - c)
            if r - 1.2 < d <= r and (x + y) < 32 * 0.85 and cc.get(x, y) == 4:
                cc.set(x, y, 3)
    ring(cc, c, c, r - 2.0, 1, 0.7)
    stamp(cc, 0, 32, P.BRACKET, {"I": 1, "G": 4, "L": 3})
    save(cur, os.path.join(OUT, "cursor.png"), TAB_GOLD)
    define("PASS_TAB_X", P.TAB_X - 4, "screen x of a tab sprite's left edge (selected: + PASS_TAB_OUT)")
    define("PASS_TAB_OUT", P.TAB_OUT)
    define("PASS_TAB_Y0", P.TAB_Y0)
    define("PASS_TAB_PITCH", P.TAB_PITCH)


# ---------------------------------------------------------------- OBJ: map markers
MARK_A = ["blue", "purple", "green", "red"]
MARK_B = ["yellow", "orange", "slate"]
MPAL_A = [(0, 0, 0), (40, 40, 64), (248, 248, 248)] + [c for k in MARK_A for c in P.RAMPS[k]]
MPAL_B = [(0, 0, 0), (40, 40, 64), (248, 248, 248)] + [c for k in MARK_B for c in P.RAMPS[k]]
MARKERS = ["spire", "club", "garden", "market", "factory", "dungeon", "gate", "corral", "marina", "safari", "chevron"]


def marker_frame(cv, oy, key):
    places = {p["key"]: p for p in P.PLACES}
    if key == "chevron":
        k = MARK_A.index("red")
        stamp(cv, 3, oy + 3, ["...OO", "..OFO", ".OFFO", "OFFFO", ".OFFO", "..OFO", "...OO"],
              {"O": 1, "F": 4 + k * 3})
        return "A"
    if key in places:
        col, pk, rnd = "slate", places[key]["pict"], True
    else:
        col, pk, rnd = P.FAC[key]["col"], key, False
    pal = "A" if col in MARK_A else "B"
    ramps = MARK_A if pal == "A" else MARK_B
    k = ramps.index(col)
    L, F, D = 3 + k * 3, 4 + k * 3, 5 + k * 3
    if rnd:
        disc(cv, 7.5, oy + 7.5, 7.3, F, 1, L, D)
    else:
        big_round_box(cv, 0, oy, 15, 15, 4, F, 1, L, D)
    pw, ph = P.pict_size(pk)
    P.pict(cv, 1 + (13 - pw + 1) // 2, oy + 1 + (13 - ph + 1) // 2, pk, 2, D)
    return pal


def export_markers():
    sheet = p_img(16, 16 * len(MARKERS), MPAL_A)
    pals = []
    for i, key in enumerate(MARKERS):
        pals.append(marker_frame(Canvas(sheet), i * 16, key))
    save(sheet, os.path.join(OUT, "markers.png"), MPAL_A)
    write_jasc(os.path.join(OUT, "markers.pal"), pad16(MPAL_A) + pad16(MPAL_B))
    A.append("// map markers (markers.png frames): screen centre x, y; palette (0 = A, 1 = B); kind")
    A.append("enum { NODE_KIND_FACILITY, NODE_KIND_PLACE, NODE_KIND_EDGE };")
    A.append("static const u8 sPassNodes[PASS_NODE_COUNT][4] =")
    A.append("{")
    for key in M.ORDER:
        x, y, kind = M.NODES[key]
        frame = MARKERS.index(key)
        A.append("    {%d, %d, %d, %s}, // %s (frame %d)" % (x, y, 0 if pals[frame] == "A" else 1,
                                                          {"fac": "NODE_KIND_FACILITY", "place": "NODE_KIND_PLACE",
                                                           "edge": "NODE_KIND_EDGE"}[kind], key, frame))
    A.append("};")
    A.append("static const u8 sPassNodeFrame[PASS_NODE_COUNT] = {%s};" % ", ".join(str(MARKERS.index(k)) for k in M.ORDER))
    define("PASS_CHEVRON_FRAME", MARKERS.index("chevron"))
    define("PASS_CHEVRON_PAL", 0)


# ---------------------------------------------------------------- OBJ: symbols
MEDAL_PAL = [(0, 0, 0), (40, 40, 64)] + P.SILVER + P.GOLDM + [(0, 0, 0)] * 4
MEDAL_NONE = [(0, 0, 0), (40, 40, 64)] + P.SLATE + P.GOLDM + [(0, 0, 0)] * 4


def medal_into(cv, oy, fkey, metal, size=24, off=4):
    base = 2 if metal == "silver" else 7
    c = size / 2
    r = size / 2 - 0.5
    for y in range(size):
        for x in range(size):
            dx, dy = x + 0.5 - c, y + 0.5 - c
            d = math.hypot(dx, dy)
            if d > r:
                continue
            lit = -(dx + dy) / (r * 1.414)
            if d > r - 1:
                v = 1
            elif d > r - 3:
                v = base + (0 if lit > 0.35 else (1 if lit > -0.2 else (3 if lit > -0.6 else 4)))
            elif d > r - 4:
                v = base + (3 if lit > 0 else 1)
            else:
                v = base + (1 if lit > 0.2 else (2 if lit > -0.45 else 3))
            cv.set(off + x, oy + off + y, v)
    if fkey:
        pw, ph = P.pict_size(fkey)
        px, py = int(c - pw / 2 + 0.5), int(c - ph / 2 + 0.5)
        silhouette(cv, off + px, oy + off + py, P.PICT[fkey], base, base + 4)


def export_medals():
    sheet = p_img(32, 32 * 12, MEDAL_PAL)
    cv = Canvas(sheet)
    for i, f in enumerate(P.FACILITIES):
        medal_into(cv, (i * 2) * 32, f["key"], "silver")
        medal_into(cv, (i * 2 + 1) * 32, f["key"], "gold")
    save(sheet, os.path.join(OUT, "medals.png"), MEDAL_PAL)
    coins = p_img(16, 32, MEDAL_PAL)
    cc = Canvas(coins)
    for k, base in enumerate((2, 7)):
        for y in range(13):
            for x in range(13):
                dx, dy = x + 0.5 - 6.5, y + 0.5 - 6.5
                dd = math.hypot(dx, dy)
                if dd > 6.2:
                    continue
                lit = -(dx + dy) / 8.5
                v = 1 if dd > 5.3 else base + (0 if lit > 0.4 else (1 if lit > -0.1 else (2 if lit > -0.5 else 3)))
                cc.set(x, k * 16 + y, v)
        cc.set(4, k * 16 + 4, base)
    save(coins, os.path.join(OUT, "coins.png"), MEDAL_PAL)
    write_jasc(os.path.join(OUT, "medals.pal"), pad16(MEDAL_PAL) + pad16(MEDAL_NONE))


# ---------------------------------------------------------------- geometry header
def export_geometry():
    define("PASS_SPINE", SPINE)
    define("PASS_PAGE_T", P.PAGE_T)
    define("PASS_COVER_Y", P.COVER[1])
    define("PASS_LWIN_X", LWIN)
    define("PASS_RWIN_X", RWIN)
    define("PASS_WIN_Y", WIN_Y)
    define("PASS_LPAGE_X0", LPAGE[0])
    define("PASS_LPAGE_X1", LPAGE[1])
    define("PASS_RPAGE_X0", RPAGE[0])
    define("PASS_RPAGE_X1", RPAGE[1])
    x, y, w, h = PHOTO
    define("PASS_PHOTO_X", x)
    define("PASS_PHOTO_Y", y)
    define("PASS_PHOTO_W", w)
    define("PASS_PHOTO_H", h)
    define("PASS_CELL_W", M.CELL_W)
    define("PASS_CELL_H", M.CELL_H)
    A.append("static const u8 sPassCells[6][2] = {%s};" % ", ".join("{%d, %d}" % c for c in M.CELLS))
    define("PASS_MAP_X", M.MAP_FRAME[0])
    define("PASS_MAP_Y", M.MAP_FRAME[1])
    define("PASS_PAPER_RGB", "RGB(%d, %d, %d)" % tuple(v // 8 for v in PASS_PAL[PAPER]))
    for name, idx in (("INK", INK), ("INK_SOFT", INK_SOFT), ("WHITE", WHITE), ("PAPER", PAPER),
                      ("PAPER_SHADE", PAPER_SHADE), ("PAPER_DARK", PAPER_DARK), ("LEATHER_DARK", LEATHER_DARK),
                      ("LEATHER", LEATHER), ("LEATHER_LIGHT", LEATHER_LIGHT), ("PRINT", PRINT),
                      ("GOLD_DARK", GOLD_DARK), ("GOLD", GOLD), ("GOLD_LIGHT", GOLD_LIGHT),
                      ("NAME_FG", P.NAME_FG), ("NAME_SH", P.NAME_SH)):
        define("PC_" + name, idx, "pass palette index")


# ---------------------------------------------------------------- text tables (pass_art FACILITIES / PLACES)
MARKET_DESC = "Held off the island,\nat the food market\nin Bura City."


def cstr(t):
    return 'COMPOUND_STRING("%s")' % t.replace("\n", "\\n")


def export_text():
    A.append("struct PassFacility { const u8 *name; const u8 *shortName; const u8 *symbol; const u8 *brain;"
             " u16 silverFlag; u16 goldFlag; u8 pict; u8 slotPart; };")
    A.append("// FACILITIES order; vanilla symbol flags by slot (constants/orchid_facilities.h on battle-facilities)")
    A.append("static const struct PassFacility sPassFacilities[PASS_FACILITY_COUNT] =")
    A.append("{")
    for f in P.FACILITIES:
        A.append("    {%s, %s, %s, %s, FLAG_SYS_%s_SILVER, FLAG_SYS_%s_GOLD, PART_PICT_%s, PART_SLOT_%s}," % (
            cstr(f["name"]), cstr(f["short"]), cstr(f["symbol"]), cstr(f["brain"]), f["slot"], f["slot"],
            f["key"].upper(), f["key"].upper()))
    A.append("};")
    places = {p["key"]: p for p in P.PLACES}
    A.append("enum { PASS_PLACE_NONE, %s };" % ", ".join("PASS_PLACE_" + p["key"].upper() for p in P.PLACES))
    A.append("struct PassNodeInfo { const u8 *name; const u8 *desc; u8 pict; s8 facility; u8 place; };")
    A.append("static const struct PassNodeInfo sPassNodeInfo[PASS_NODE_COUNT] = // ORDER")
    A.append("{")
    keys = [f["key"] for f in P.FACILITIES]
    for key in M.ORDER:
        if key in P.FAC:
            f = P.FAC[key]
            desc = MARKET_DESC if key == "market" else f["desc"]
            A.append("    {%s, %s, PART_PICT_%s, %d, PASS_PLACE_NONE}, // %s" % (
                cstr(f["name"]), cstr(desc), key.upper(), keys.index(key), key))
        else:
            pl = places[key]
            A.append("    {%s, %s, PART_PICT_%s, -1, PASS_PLACE_%s}," % (
                cstr(pl["name"]), cstr(pl["desc"]), pl["pict"].upper(), key.upper()))
    A.append("};")


def main():
    os.makedirs(OUT, exist_ok=True)
    define("PASS_FACILITY_COUNT", len(P.FACILITIES))
    define("PASS_NODE_COUNT", len(M.ORDER))
    export_book()
    export_map()
    export_parts()
    export_cover()
    export_tabs()
    export_markers()
    export_medals()
    export_geometry()
    export_text()
    with open(HDR, "w") as f:
        f.write("// GENERATED by dev_scripts/orchid_ui/export_pass.py - do not edit by hand.\n")
        f.write("// Pokétopia Pass (mock_pass.py, approved 2026-12-09).\n")
        f.write("#ifndef GUARD_DATA_POKETOPIA_PASS_H\n#define GUARD_DATA_POKETOPIA_PASS_H\n\n")
        f.write("\n".join(A) + "\n\n#endif // GUARD_DATA_POKETOPIA_PASS_H\n")
    print("wrote", HDR)


if __name__ == "__main__":
    main()
