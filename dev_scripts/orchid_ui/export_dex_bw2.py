"""
U1f: export the BW2 Pokédex (mock_pcdex_bw2's dex pages) to game assets. Replaces round 3's export_dex.py.

Every page is drawn by the mockup's own functions with the runtime parts stubbed out (text that changes, the
caught balls, the list rows, the scroll thumb, the footprint, the search chevrons), so the ROM art is the
mockup art pixel for pixel. Static labels (tabs, SEEN / OWN, HT / WT, the search labels and buttons, NEW and
the post-catch title, the cry hint) stay in the art.

Layers (pokedex.c):
  LIST    BG3 art (char 0, map 15), transparent where the list rows go;  BG2 the list window, a ring the rows
          are blitted into (scrolls with BG2VOFS);  BG1 the weave under the rows (one tile, char 0);  BG0 the
          SEEN / OWN values;  OBJ the picture, type icons, the scroll thumb
  ENTRY   BG3 art per tab (INFO / AREA share a sheet: the AREA map's 8bpp tiles follow it in char 0);
          BG2 WIN_INFO text;  BG0 the AREA map (8bpp, WIN0 = the well's hole) or the CRY waveform window
          (palette 8, seen through the scope well's hole);  OBJ picture, type icons, the needle, silhouettes
  SEARCH  BG3 art per cursor (rows / buttons go gold);  BG2 text;  OBJ type icons

Writes (repo root):
  graphics/pokedex/bw2/list.png, entry.png, other.png, search.png   tile sheets (UI / BTN palette indices)
  graphics/pokedex/bw2/*.bin                                         tilemaps (32 x 32 cells)
  graphics/pokedex/bw2/row.png        the list row, white and gold (128 x 16 each), blitted per row
  graphics/pokedex/bw2/ball.png       8 x 8 caught ball (UI indices)
  graphics/pokedex/bw2/chevron.png    8 x 8 search chevrons, left then right (UI indices)
  graphics/pokedex/bw2/thumb.png      8 x 32 scroll thumb OBJ (UI palette)
  graphics/pokedex/bw2/needle.png     64 x 64 affine VU needle OBJ
  graphics/pokedex/bw2/scope_bg.png   the waveform window's background tile + BG palette 8
  graphics/pokedex/bw2/bg.pal         BG palettes 0 UI, 1 BTN
  src/data/pokedex_bw2.h              layout constants

usage: export_dex_bw2.py [--check OUT_DIR]   (--check rebuilds every page from the exported tiles and maps and
                                             compares it with the stubbed mock render)
"""
import os
import sys
from contextlib import contextmanager

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from PIL import Image  # noqa: E402
import mock_battle_bw2 as B  # noqa: E402
from mock_battle_bw2 import (W, H, INK, WHITE, PANEL, SHADE, NAVY, NAVY_DARK, NAVY_LIGHT, GOLD, GOLD_DARK,  # noqa: E402
                             GOLD_LIGHT, INK_SOFT, BTN, FONT_BOX, DIGIT_BOX, c, poly_mask, edge_of, twidth, centre_y,
                             caps_y, digits_y)
import mock_pcdex_bw2 as M  # noqa: E402
import kit_ext as K  # noqa: E402
import dex_ext as D  # noqa: E402
from kit import write_jasc  # noqa: E402

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
OUT = os.path.join(ROOT, "graphics", "pokedex", "bw2")
HEADER = os.path.join(ROOT, "src", "data", "pokedex_bw2.h")
BLACK = (0, 0, 0)
RECESS = M.RECESS_DARK
BALL_RED = c(232, 72, 64)

# ------------------------------------------------------------------ palettes
UI = [BLACK, INK, WHITE, PANEL, SHADE, NAVY, NAVY_DARK, NAVY_LIGHT, GOLD_DARK, GOLD, GOLD_LIGHT, INK_SOFT, RECESS,
      BALL_RED, BLACK, GOLD_LIGHT]
UI_ROLES = ["T", "INK", "WHITE", "PANEL", "SHADE", "NAVY", "NAVY_DARK", "NAVY_LIGHT", "GOLD_DARK", "GOLD",
            "GOLD_LIGHT", "INK_SOFT", "RECESS", "RED", "SPARE", "SEL_FACE"]
SEL_FACE = 15                     # the gold list row's face (its own index, so A can flash it)
GR, BL = BTN["green"], BTN["blue"]
BTNP = [BLACK, INK, WHITE, NAVY, NAVY_DARK, NAVY_LIGHT, GOLD_DARK, GOLD, GOLD_LIGHT, GR[0], GR[1], GR[2], BL[0],
        BL[1], BL[2], PANEL]
PALS = [("UI", UI[:15]), ("BTN", BTNP)]          # SEL_FACE is assigned by hand (row piece only)
PAL = dict(PALS)
BG_SLOT = {"UI": 0, "BTN": 1}
for n, p in PALS:
    used = [x for x in p[1:] if x != BLACK]
    assert len(set(used)) == len(used), (n, "duplicate colour")

# ------------------------------------------------------------------ stubbing the mock
STATIC = {"TOSA", "NATIONAL", "RESULTS", "INFO", "AREA", "CRY", "SIZE", "SEEN", "OWN", "HT", "WT", "ORDER",
          "NAME", "TYPE", "MODE", "SEARCH", "CANCEL", "NEW", M.REG_TITLE, M.CRY_HINT}
TAB_ONLY = {"TOSA", "NATIONAL"}         # also the search page's MODE values, which change


class Rec:
    def __init__(self):
        self.text, self.balls, self.stamps = [], [], []


@contextmanager
def stubs(keep_rows=False):
    rec = Rec()
    saved = dict(mt=M.text, bt=B.text, ball=M.ball7, stamp=M.stamp, fp=D.footprint_mask, rows=M.LIST_ROWS,
                 hchk=M.hchk, bh=B.hchk)

    def mk(orig):
        def text(lay, x, y, s, fg, shadow=None, font="small", outline=None):
            caller = sys._getframe(1).f_code.co_name
            static = s in STATIC and (s not in TAB_ONLY or caller == "tabs_bar")
            if static or caller in ("centred_x", "twidth"):
                return orig(lay, x, y, s, fg, shadow, font, outline)
            rec.text.append((caller, x, y, s, fg, shadow, font))
            return x + twidth(s, font)
        return text

    def ball7(lay, x, y, colour=True):
        rec.balls.append((x, y))

    def stamp(lay, x, y, rows, col):
        if sys._getframe(1).f_code.co_name != "dex_search":
            return saved["stamp"](lay, x, y, rows, col)
        rec.stamps.append((x, y, rows, col))

    def footprint(folder):
        g = [[0] * 16 for _ in range(16)]
        g[15][15] = 1
        return g

    M.text, B.text, M.ball7, M.stamp, D.footprint_mask = mk(saved["mt"]), mk(saved["bt"]), ball7, stamp, footprint
    M.hchk = B.hchk = (lambda *a, **k: None)
    if not keep_rows:
        M.LIST_ROWS = 0
    try:
        yield rec
    finally:
        M.text, B.text, M.ball7, M.stamp, D.footprint_mask = saved["mt"], saved["bt"], saved["ball"], saved["stamp"], saved["fp"]
        M.LIST_ROWS, M.hchk, B.hchk = saved["rows"], saved["hchk"], saved["bh"]


def capture(fn, *a, **k):
    """Render a mock page's UI layer (no OBJ: picture, type icons) with the stubs; [y][x] rgb or None."""
    lay = {}
    orig_L = M.L

    def L(*aa, **kk):
        im = orig_L(*aa, **kk)
        lay.setdefault("ui", im)
        return im

    M.L = L
    try:
        with stubs() as rec:
            fn(*a, **k)
    finally:
        M.L = orig_L
    px = lay["ui"].im.load()
    return [[(px[x, y][:3] if px[x, y][3] else None) for x in range(W)] for y in range(H)], rec


# ------------------------------------------------------------------ tiler (palette-index tiles, flips allowed)
class Tiler:
    def __init__(self, base=()):
        self.tiles = [tuple([0] * 64)]
        self.lookup = {self.tiles[0]: 0}
        for t in base:
            self.add(t)

    def add(self, t):
        if t in self.lookup:
            return self.lookup[t]
        for hf, vf in ((1, 0), (0, 1), (1, 1)):
            f = tuple(t[(7 - y if vf else y) * 8 + (7 - x if hf else x)] for y in range(8) for x in range(8))
            if f in self.lookup:
                return self.lookup[f] | (hf << 10) | (vf << 11)
        self.tiles.append(t)
        self.lookup[t] = len(self.tiles) - 1
        return len(self.tiles) - 1


def pick_pal(cols, prefer, where):
    for n in prefer:
        if cols <= set(PAL[n][1:]):
            return n
    raise AssertionError("no palette for %s: %s" % (where, sorted(cols - set(PAL[prefer[0]][1:]))))


def tilemap(T, px, prefer=("UI",), where=""):
    cells = []
    for cy in range(32):
        for cx in range(32):
            if cx >= 30 or cy >= 20:
                cells.append(0)
                continue
            cols = {px[cy * 8 + y][cx * 8 + x] for y in range(8) for x in range(8)} - {None}
            if not cols:
                cells.append(0)
                continue
            n = pick_pal(cols, prefer, "%s %d,%d" % (where, cx, cy))
            pal = PAL[n]
            t = tuple(0 if px[cy * 8 + y][cx * 8 + x] is None else pal.index(px[cy * 8 + y][cx * 8 + x])
                      for y in range(8) for x in range(8))
            cells.append(T.add(t) | (BG_SLOT[n] << 12))
    return cells


def render_cells(T, cells, pal_of=None):
    """Rebuild a 240 x 160 rgb grid from tiles + a tilemap (the --check)."""
    out = [[None] * W for _ in range(H)]
    slot_pal = {v: PAL[k] for k, v in BG_SLOT.items()}
    for cy in range(20):
        for cx in range(30):
            e = cells[cy * 32 + cx]
            t = T.tiles[e & 0x3FF]
            hf, vf, p = e >> 10 & 1, e >> 11 & 1, e >> 12
            for y in range(8):
                for x in range(8):
                    v = t[(7 - y if vf else y) * 8 + (7 - x if hf else x)]
                    if v:
                        out[cy * 8 + y][cx * 8 + x] = slot_pal[p][v]
    return out


def write_sheet(path, tiles, per_row=16):
    rows = (len(tiles) + per_row - 1) // per_row
    im = Image.new("P", (per_row * 8, rows * 8), 0)
    flat = [v for rgb in UI for v in rgb]
    im.putpalette(flat + [0] * (768 - len(flat)))
    for i, t in enumerate(tiles):
        for y in range(8):
            for x in range(8):
                im.putpixel(((i % per_row) * 8 + x, (i // per_row) * 8 + y), t[y * 8 + x])
    im.save(path, transparency=0)


def write_bin(path, cells):
    with open(path, "wb") as f:
        for e in cells:
            f.write(bytes((e & 0xFF, e >> 8)))


def write_indexed(path, grid, pal):
    """grid [y][x] of palette indices."""
    h, w = len(grid), len(grid[0])
    im = Image.new("P", (w, h), 0)
    flat = [v for rgb in pal for v in rgb]
    im.putpalette(flat + [0] * (768 - len(flat)))
    for y in range(h):
        for x in range(w):
            im.putpixel((x, y), grid[y][x])
    im.save(path, transparency=0)


# ------------------------------------------------------------------ pages
LIST_X0, LIST_X1, LIST_Y0 = 104, 229, 24
ROW_H, ROW_PITCH = M.ROW_H2, M.ROW_H2 + M.ROW_GAP
LIST_WIN_COL = LIST_X0 // 8                     # 13
ROW_W = 128                                     # 16 tiles
assert LIST_X0 % 8 == 0
LIST_HOLE = (LIST_X0, LIST_X1, LIST_Y0, H - 1)  # BG3 transparent here (the weave comes from BG1)
WEAVE_PERIOD_OK = True


def weave_tile():
    ui = B.L()
    B.weave(ui)
    px = ui.im.load()
    return tuple(UI.index(px[x, y][:3]) for y in range(8) for x in range(8))


def list_art(tabs, page):
    px, rec = capture(M.dex_list, 16, 20, tabs=tabs, page=page)
    # the scroll thumb is an OBJ: repaint the track
    tr = poly_mask(232, 237, 24, 157)
    lay = B.L()
    M.fill(lay, tr, RECESS, INK, RECESS, NAVY)
    lp = lay.im.load()
    for (x, y) in tr:
        px[y][x] = lp[x, y][:3]
    x0, x1, y0, y1 = LIST_HOLE
    for y in range(y0, y1 + 1):
        for x in range(x0, x1 + 1):
            px[y][x] = None
    return px, rec


def row_piece(selected):
    ui = B.L()
    M.strip(ui, LIST_X0, LIST_X1, 0, ROW_H, cap_w=28, selected=selected)
    p = ui.im.load()
    g = []
    for y in range(16):
        row = []
        for x in range(ROW_W):
            v = p[LIST_X0 + x, y] if LIST_X0 + x < W else (0, 0, 0, 0)
            if not v[3] or y >= ROW_H:
                row.append(0)
            elif selected and v[:3] == GOLD_LIGHT:
                row.append(SEL_FACE)
            else:
                row.append(UI.index(v[:3]))
        g.append(row)
    return g


def ball_grid():
    ui = B.L(8, 8)
    saved = M.ball7
    saved(ui, 0, 0, True)
    p = ui.im.load()
    return [[(UI.index(p[x, y][:3]) if p[x, y][3] else 0) for x in range(8)] for y in range(8)]


def chevron_grid():
    g = [[0] * 16 for _ in range(8)]
    for r, row in enumerate(B.CHEVRON):
        for k, v in enumerate(row):
            if v == "X":
                g[r][k] = UI.index(GOLD_DARK)
                g[r][8 + 3 - k] = UI.index(GOLD_DARK)
    return g


def thumb_grid():
    g = [[0] * 8 for _ in range(32)]
    for y in range(1, 17):
        for x in range(4):
            g[y][x] = UI.index(GOLD)
    for x in range(4):
        g[0][x] = UI.index(GOLD_LIGHT)
        g[17][x] = UI.index(GOLD_DARK)
    return g


NEEDLE_PAL = [BLACK, INK, GOLD_DARK] + [BLACK] * 13


def needle_grid(length=30):
    """64 x 64 affine needle (vanilla geometry: base 24 px below the centre, pointing up)."""
    g = [[0] * 64 for _ in range(64)]
    base, tip = 32 + 24, 32 + 24 - length
    for y in range(tip, base + 1):
        g[y][31] = 1
        g[y][32] = 2 if y > tip + 1 else 1
        g[y][33] = 1
    g[tip][32] = 1
    return g


def scope_tile():
    im = Image.new("P", (8, 8), 1)
    flat = [v for rgb in M.SCOPE_PAL for v in rgb]
    im.putpalette(flat + [0] * (768 - len(flat)))
    im.putpixel((0, 0), 2)
    return im


def hole_of(well_mask):
    inner = well_mask - edge_of(well_mask)
    return inner - edge_of(inner)


def rect_of(pts):
    xs, ys = [p[0] for p in pts], [p[1] for p in pts]
    return min(xs), max(xs), min(ys), max(ys)


def cry_art():
    px, rec = capture(M.dex_cry, 0, wave=False)
    m = M.recess(B.L(), M.SCOPE[0], M.SCOPE[1], M.SCOPE[2], M.SCOPE[3], chamfer=0)
    hole = hole_of(m)
    for (x, y) in hole:
        px[y][x] = None
    # the needle is an OBJ: rebuild the dial plate without it
    return px, rec, rect_of(hole)


def strip_needle(px):
    """mock_pcdex_bw2.dex_cry draws a needle into the art; the game's is an OBJ. Redraw the plate and dial."""
    ui = B.L()
    x0, x1, y0, y1 = M.CRY_PLATE
    plate = poly_mask(x0, x1, y0, y1, left=4, right=4, left_dir="<", right_dir=">")
    M.fill(ui, plate, NAVY, INK, NAVY_LIGHT, NAVY_DARK)
    M.dial(ui, M.DIAL_C[0], M.DIAL_C[1], M.DIAL_R, "piece")
    p = ui.im.load()
    for (x, y) in plate:
        px[y][x] = p[x, y][:3]


def footprint_fix(px):
    """The stub footprint's one pixel (15, 15): paint the plate's face back."""
    fx = M.E_X1 - 8 - 16
    fy = centre_y(59, 76, 15, 15)
    px[fy + 15][fx + 15] = NAVY


PAGES = {}


def build():
    wt = weave_tile()
    # ---- list: one sheet, four tab variants
    TL = Tiler([wt])
    WEAVE = TL.lookup[wt]
    lists = {}
    recs = {}
    for name, tabs, page in (("list_tosa", ("TOSA", "NATIONAL"), 0), ("list_national", ("TOSA", "NATIONAL"), 1),
                             ("list_tosa_only", ("TOSA",), 0), ("list_results", ("RESULTS",), 0)):
        px, rec = list_art(tabs, page)
        lists[name] = (px, tilemap(TL, px, where=name))
        recs[name] = rec
    # ---- entry: INFO + AREA (+ the post-catch page) share a sheet (<= 256 tiles: the AREA map follows)
    TE = Tiler()
    entry = {}
    px, rec_info = capture(M.dex_entry, 0, True)
    footprint_fix(px)
    entry["info"] = (px, tilemap(TE, px, where="info"))
    px, rec_area = capture(M.dex_area, 25, lines=None)
    area_hole = rect_of(hole_of(M.recess(B.L(), *M.AREA_WELL, chamfer=0)))
    entry["area"] = (px, tilemap(TE, px, where="area"))
    px, rec_reg = capture(M.dex_registered, 0)
    footprint_fix(px)
    entry["registered"] = (px, tilemap(TE, px, where="registered"))
    # ---- CRY and SIZE: their own sheet
    TO = Tiler()
    other = {}
    px, rec_cry, scope_hole = cry_art()
    strip_needle(px)
    other["cry"] = (px, tilemap(TO, px, where="cry"))
    px, rec_size = capture_size()
    other["size"] = (px, tilemap(TO, px, where="size"))
    # ---- search: one sheet, a map per cursor (rows 0-3, SEARCH, CANCEL)
    TS = Tiler()
    search = {}
    rec_search = None
    for k in range(6):
        px, rec = capture(M.dex_search, k)
        search["search_%d" % k] = (px, tilemap(TS, px, prefer=("UI", "BTN"), where="search %d" % k))
        if k == 0:
            rec_search = rec
    return dict(TL=TL, WEAVE=WEAVE, lists=lists, recs=recs, TE=TE, entry=entry, rec_info=rec_info,
                rec_area=rec_area, rec_reg=rec_reg, area_hole=area_hole, TO=TO, other=other, rec_cry=rec_cry,
                scope_hole=scope_hole, rec_size=rec_size, TS=TS, search=search, rec_search=rec_search)


def capture_size():
    """SIZE without the silhouettes (OBJ): dex_size composites them after the UI layer, so capture() drops them."""
    return capture(M.dex_size, 0)


# ------------------------------------------------------------------ header
def type_bbox():
    ic = K.type_icon("grass")
    return ic.getbbox()


def find(rec, s, caller=None):
    hits = [t for t in rec.text if t[3] == s and (caller is None or t[0] == caller)]
    assert hits, (s, [t[3] for t in rec.text])
    return hits[0]


def header(d):
    L = []
    a = L.append

    def define(name, val, note=""):
        a("#define %-28s %s%s" % (name, val, ("  // " + note) if note else ""))

    a("// GENERATED by dev_scripts/orchid_ui/export_dex_bw2.py: do not edit by hand.")
    a("// Layout of the BW2 Pokédex (mock: dev_scripts/orchid_ui/mock_pcdex_bw2.py, U1f).")
    a("#ifndef GUARD_DATA_POKEDEX_BW2_H")
    a("#define GUARD_DATA_POKEDEX_BW2_H")
    a("")
    define("ODEX_LIST_NUM_TILES", len(d["TL"].tiles))
    define("ODEX_ENTRY_NUM_TILES", len(d["TE"].tiles), "INFO, AREA, post-catch")
    define("ODEX_OTHER_NUM_TILES", len(d["TO"].tiles), "CRY, SIZE")
    define("ODEX_SEARCH_NUM_TILES", len(d["TS"].tiles))
    define("ODEX_WEAVE_TILE", d["WEAVE"], "list sheet: the weave under the list rows (BG1)")
    a("")
    for i, r in enumerate(UI_ROLES):
        define("ODEX_C_" + r, i)
    define("ODEX_PAL_UI", 0)
    define("ODEX_PAL_BTN", 1)
    a("")
    tb = type_bbox()
    define("ODEX_TYPE_BX0", tb[0], "type icon bbox (32 x 16 OBJ)")
    define("ODEX_TYPE_BY0", tb[1])
    define("ODEX_TYPE_BY1", tb[3] - 1)
    a("")
    a("// ---- list")
    rec = d["recs"]["list_tosa"]
    define("ODEX_LIST_X0", LIST_X0)
    define("ODEX_LIST_Y0", LIST_Y0)
    define("ODEX_LIST_WIN_COL", LIST_WIN_COL)
    define("ODEX_LIST_WIN_W", ROW_W // 8)
    define("ODEX_ROW_H", ROW_H)
    define("ODEX_ROW_PITCH", ROW_PITCH)
    define("ODEX_LIST_ROWS", 8)
    define("ODEX_ROW_CAP_X0", 1, "cap interior, in-row x")
    define("ODEX_ROW_CAP_X1", 28 - 1)
    define("ODEX_ROW_NUM_Y", digits_y(1, ROW_H - 2), "in-row y of the number (small)")
    define("ODEX_ROW_NAME_X", 28 + 5)
    define("ODEX_ROW_NAME_Y", caps_y(1, ROW_H - 2))
    define("ODEX_ROW_NAME_MAX", (LIST_X1 - 4 - 7 - 2) - (LIST_X0 + 28 + 5) - 2, "name width that clears the ball")
    define("ODEX_ROW_BALL_X", LIST_X1 - 4 - 7 - 2 - LIST_X0)
    define("ODEX_ROW_BALL_Y", centre_y(1, ROW_H - 2, 0, 6))
    for k, lab in enumerate(("SEEN", "OWN")):
        y0 = 24 + k * 17
        define("ODEX_%s_Y" % lab, digits_y(y0 + 1, y0 + 12), "value: small digits, right edge ODEX_COUNT_RIGHT")
    define("ODEX_COUNT_RIGHT", 93)
    define("ODEX_DAIS_X0", 4, "list dais: the picture centres in x 4-94, y 60-133")
    define("ODEX_DAIS_X1", 94)
    define("ODEX_DAIS_Y0", 60)
    define("ODEX_DAIS_Y1", 133)
    define("ODEX_TYPES_X", 8)
    define("ODEX_TYPES_PITCH", 36)
    define("ODEX_TYPES_Y0", 139, "rows the icons centre in")
    define("ODEX_TYPES_Y1", 155)
    define("ODEX_THUMB_X", 233)
    define("ODEX_THUMB_Y0", 25)
    define("ODEX_THUMB_SPAN", 157 - 25 - 18)
    a("")
    a("// ---- entry")
    define("ODEX_E_DAIS_X0", 4)
    define("ODEX_E_DAIS_X1", 94)
    define("ODEX_E_DAIS_Y0", 25)
    define("ODEX_E_DAIS_Y1", 95)
    X0, X1 = M.E_X0, M.E_X1
    define("ODEX_E_X0", X0)
    define("ODEX_E_X1", X1)
    define("ODEX_E_NUM_Y", digits_y(25, 36))
    define("ODEX_E_NAME_X", X0 + 33)
    define("ODEX_E_NAME_Y", caps_y(25, 36))
    define("ODEX_E_BALL_X", X1 - 13)
    define("ODEX_E_BALL_Y", centre_y(25, 36, 0, 6))
    define("ODEX_E_CAT_Y", caps_y(42, 53), "small, centred on the strip's face x 105-236")
    define("ODEX_E_TYPES_Y0", 59)
    define("ODEX_E_TYPES_Y1", 76)
    define("ODEX_E_FOOT_RIGHT", X1 - 9, "rightmost footprint pixel; rows centred in 59-76")
    half = (X1 - X0 - 3) // 2
    define("ODEX_E_HW_W", half + 1)
    define("ODEX_E_HW_PITCH", half + 3)
    define("ODEX_E_HW_RIGHT", half - 6, "value right edge, from the strip's x")
    define("ODEX_E_HW_Y", digits_y(82, 93))
    t, b, dd = FONT_BOX[("normal", False)]
    define("ODEX_FONT_NORMAL_T", t, "normal font: caps top row, caps bottom, lowest descender")
    define("ODEX_FONT_NORMAL_B", b)
    define("ODEX_FONT_NORMAL_D", dd)
    define("ODEX_PANEL_Y0", 99, "the white panel; lines are centred as a group in 100-157")
    define("ODEX_PANEL_Y1", 158)
    define("ODEX_PANEL_TEXT_X", 9)
    define("ODEX_PANEL_PITCH", 14)
    define("ODEX_E_HINT_Y", caps_y(100, 157, "normal"), "seen only: 'Catch it to learn more.'")
    x0, x1, y0, y1 = d["area_hole"]
    define("ODEX_AREA_X0", x0, "the AREA well's hole (WIN0)")
    define("ODEX_AREA_X1", x1)
    define("ODEX_AREA_Y0", y0)
    define("ODEX_AREA_Y1", y1)
    define("ODEX_DIAL_X", M.DIAL_C[0], "needle pivot")
    define("ODEX_DIAL_Y", M.DIAL_C[1])
    sx0, sx1, sy0, sy1 = d["scope_hole"]
    define("ODEX_SCOPE_X0", sx0, "the scope well's hole (BG0 waveform window shows through)")
    define("ODEX_SCOPE_X1", sx1)
    define("ODEX_SCOPE_Y0", sy0)
    define("ODEX_SCOPE_Y1", sy1)
    define("ODEX_SCOPE_TILE_ROW", M.SCOPE_WIN_Y // 8 + 1, "waveform window (BG0) tile row")
    define("ODEX_SCOPE_VOFS", (M.SCOPE_WIN_Y // 8 + 1) * 8 - M.SCOPE_WIN_Y)
    define("ODEX_SCOPE_START", 29, "vanilla playStartPos")
    define("ODEX_SIZE_FLOOR", M.SIZE_FLOOR)
    # size caption + HT strip
    tl = [r for r in d["rec_size"].text if r[3].startswith("Size comparison")][0]
    define("ODEX_SIZE_CAP_Y", tl[2], "'Size comparison to X': normal, centred on the screen")
    hv = [r for r in d["rec_size"].text if r[3].endswith(" m")][0]
    define("ODEX_SIZE_HT_RIGHT", hv[1] + twidth(hv[3], "small"), "HT value right edge (small digits)")
    define("ODEX_SIZE_HT_Y", hv[2])
    a("")
    a("// ---- search")
    define("ODEX_S_ROW_Y0", 27)
    define("ODEX_S_ROW_PITCH", 21)
    define("ODEX_S_ROW_H", 18)
    define("ODEX_S_FACE_X0", 14 + 50 + 1, "value face (centred text)")
    define("ODEX_S_FACE_X1", 225 - 4 - 1)
    define("ODEX_S_VAL_DY", caps_y(1, 16, "normal"), "normal font, from the row's y")
    define("ODEX_S_CHEV_L", 14 + 50 + 6)
    define("ODEX_S_CHEV_R", 225 - 6 - 4 - 4)
    define("ODEX_S_CHEV_DY", centre_y(1, 16, 0, len(B.CHEVRON) - 1))
    define("ODEX_S_TYPE_X", 106)
    define("ODEX_S_TYPE_PITCH", 40)
    define("ODEX_S_TYPE_DY0", 1)
    define("ODEX_S_TYPE_DY1", 16)
    define("ODEX_S_ANY_DY", caps_y(1, 16), "'ANY' in an empty slot: small, from the row's y")
    define("ODEX_S_HINT_X", 2 + 8)
    define("ODEX_S_HINT_Y", centre_y(135, 157, FONT_BOX[("normal", False)][0], FONT_BOX[("normal", False)][2]))
    a("")
    a("#endif // GUARD_DATA_POKEDEX_BW2_H")
    open(HEADER, "w").write("\n".join(L) + "\n")


# ------------------------------------------------------------------ main
def export(check_dir=None):
    d = build()
    os.makedirs(OUT, exist_ok=True)
    write_jasc(os.path.join(OUT, "bg.pal"), UI + BTNP)
    assert len(d["TL"].tiles) <= 512, len(d["TL"].tiles)
    assert len(d["TE"].tiles) <= 256, ("entry sheet must leave char 0 + 0x2000 to the AREA map", len(d["TE"].tiles))
    assert len(d["TO"].tiles) <= 512 and len(d["TS"].tiles) <= 512
    write_sheet(os.path.join(OUT, "list.png"), d["TL"].tiles)
    write_sheet(os.path.join(OUT, "entry.png"), d["TE"].tiles)
    write_sheet(os.path.join(OUT, "other.png"), d["TO"].tiles)
    write_sheet(os.path.join(OUT, "search.png"), d["TS"].tiles)
    for group in ("lists", "entry", "other", "search"):
        for name, (px, cells) in d[group].items():
            write_bin(os.path.join(OUT, name + ".bin"), cells)
    write_indexed(os.path.join(OUT, "row.png"), row_piece(False) + row_piece(True), UI)
    write_indexed(os.path.join(OUT, "ball.png"), ball_grid(), UI)
    write_indexed(os.path.join(OUT, "chevron.png"), chevron_grid(), UI)
    write_indexed(os.path.join(OUT, "thumb.png"), thumb_grid(), UI)
    write_indexed(os.path.join(OUT, "needle.png"), needle_grid(), NEEDLE_PAL)
    scope_tile().save(os.path.join(OUT, "scope_bg.png"), transparency=0)
    header(d)
    print("tiles: list %d, entry %d, other %d, search %d" % (len(d["TL"].tiles), len(d["TE"].tiles),
                                                              len(d["TO"].tiles), len(d["TS"].tiles)))
    if check_dir:
        check(d, check_dir)


def check(d, out):
    os.makedirs(out, exist_ok=True)
    bad = 0
    for group, T in (("lists", d["TL"]), ("entry", d["TE"]), ("other", d["TO"]), ("search", d["TS"])):
        for name, (px, cells) in d[group].items():
            got = render_cells(T, cells)
            diff = sum(1 for y in range(H) for x in range(W) if got[y][x] != px[y][x])
            im = Image.new("RGB", (W, H), (255, 0, 255))
            for y in range(H):
                for x in range(W):
                    if got[y][x] is not None:
                        im.putpixel((x, y), got[y][x])
            im.resize((W * 2, H * 2), Image.NEAREST).save(os.path.join(out, name + ".png"))
            print("  %-22s %s" % (name, "PASS" if diff == 0 else "FAIL %d px" % diff))
            bad += diff != 0
    print("check:", "all PASS" if not bad else "%d FAIL" % bad)


if __name__ == "__main__":
    if len(sys.argv) > 2 and sys.argv[1] == "--check":
        export(sys.argv[2])
    else:
        export()
