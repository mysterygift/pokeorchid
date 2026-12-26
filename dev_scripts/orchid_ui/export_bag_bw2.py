"""
U1g: exports the Bag in its BW2 look (mock_bag_bw2 G1, the owner's pick) for src/item_menu.c.

  graphics/bag/bw2/bg.png    BG2 tiles: the screen art and the list's row pieces
  graphics/bag/bw2/bg.pal    BG palettes: UI, ROW, ROW_SEL (the gold row), DOCK
  graphics/bag/bw2/base.bin  BG2 map: the screen with the ITEMS tab and no rows. The art sits 1 px higher
                             than the screen (BG2VOFS = 255), so the list's 16 px rows, which start at
                             y 25, are whole tile rows and the gold row is a palette swap.
  graphics/bag/bw2/dock.png  dock pieces (DOCK palette indices): buttons, the counter, the money strip
  graphics/bag/bw2/sel.png   the registered item's SEL pill (UI palette indices)
  src/data/item_menu_bw2.h   tab and row maps, the dock's column, layout constants

The runtime draws (in item_menu.c, as below in recon()):
  BG2  the base map, the pocket's tab rows, a row piece per list row (white or gold palette)
  BG1  one window over the bottom 5 tile rows: the description, or the dock (frame, message box,
       buttons, counter) drawn from the pieces; a small window on the dais for the money strip
  BG0  the list's text, the scrollbar thumb, the SEL pill, the dock's message text

usage: export_bag_bw2.py [--check OUT_DIR]   (--check rebuilds every mock frame from the exported data and
                                             compares it with the mock, pixel for pixel, text positions too)
"""
import os
import sys
from contextlib import contextmanager

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from PIL import Image  # noqa: E402
import mock_battle_bw2 as B  # noqa: E402
from mock_battle_bw2 import (W, H, INK, WHITE, PANEL, SHADE, NAVY, NAVY_DARK, NAVY_LIGHT, GOLD, GOLD_DARK,  # noqa: E402
                             GOLD_LIGHT, BTN, FONT_BOX, DIGIT_BOX, poly_mask, fill, twidth, centre_y, caps_y,
                             digits_y)
import mock_start_bw2 as SB  # noqa: E402
import mock_pcdex_bw2 as PD  # noqa: E402
import mock_bag_bw2 as G  # noqa: E402
from kit import write_jasc  # noqa: E402

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
OUT = os.path.join(ROOT, "graphics", "bag", "bw2")
HEADER = os.path.join(ROOT, "src", "data", "item_menu_bw2.h")
BLACK = (0, 0, 0)
RECESS = PD.RECESS_DARK
BL, RD = BTN["blue"], BTN["red"]

# ------------------------------------------------------------------ palettes
UI = [BLACK, INK, WHITE, PANEL, SHADE, NAVY, NAVY_DARK, NAVY_LIGHT, GOLD_DARK, GOLD, GOLD_LIGHT, RECESS] + [BLACK] * 4
UI_ROLES = ["T", "INK", "WHITE", "PANEL", "SHADE", "NAVY", "NAVY_DARK", "NAVY_LIGHT", "GOLD_DARK", "GOLD",
            "GOLD_LIGHT", "RECESS"]
# a list row: its edge, face and shade swap between white and gold; the navy (TM cap, weave) and the
# scrollbar track's edge (col 28 holds one column of it) stay put
ROW_ROLES = ["T", "EDGE", "FACE", "SHADE", "NAVY", "NAVY_LIGHT", "NAVY_DARK", "TRACK"]
ROW = [BLACK, INK, WHITE, PANEL, NAVY, NAVY_LIGHT, NAVY_DARK, INK] + [BLACK] * 8
ROW_SEL = [BLACK, GOLD_DARK, GOLD_LIGHT, GOLD, NAVY, NAVY_LIGHT, NAVY_DARK, INK] + [BLACK] * 8
DOCK = [BLACK, INK, WHITE, PANEL, SHADE, NAVY, NAVY_DARK, NAVY_LIGHT, GOLD_DARK, GOLD, BL[0], BL[1], BL[2],
        RD[0], RD[1], RD[2]]
DOCK_ROLES = ["T", "INK", "WHITE", "PANEL", "SHADE", "NAVY", "NAVY_DARK", "NAVY_LIGHT", "GOLD_DARK", "GOLD",
              "BLUE_LIGHT", "BLUE_FACE", "BLUE_DARK", "RED_LIGHT", "RED_FACE", "RED_DARK"]
SLOT = {"UI": 0, "ROW": 1, "ROW_SEL": 2, "DOCK": 3}
assert UI[:10] == DOCK[:10]          # BG0 text (UI) and BG1 (DOCK) share their first ten colours

# ------------------------------------------------------------------ layout (from the mock)
LX0, LX1, LY0 = G.LIST1               # 82, 228, 25
ROW_H, ROW_GAP, ROWS = 14, 2, 6
PITCH = ROW_H + ROW_GAP
TM_CAP = 30
LIST_COL, LIST_COLS = LX0 // 8, (LX1 + 3) // 8 - LX0 // 8 + 1   # 10, 19: cols 10..28 (x 80..231)
ROW_TILE0 = (LY0 - 1) // 8           # 3: with the shift, screen y 25 is BG row 24
assert (LY0 - 1) % 8 == 0 and PITCH == 16
TRACK = (LX1 + 3, LX1 + 8, LY0, LY0 + ROWS * PITCH - ROW_GAP - 1)   # x0, x1, y0, y1
LIST_WIN = (LIST_COL, ROW_TILE0, LIST_COLS, 2 * ROWS)              # BG0 window: left, top, w, h (tiles)
THUMB_WIN = (29, ROW_TILE0, 1, 2 * ROWS)
DESC_Y0, DESC_Y1 = G.DESC_Y
CAP_W = 34
DOCK_WIN = (0, 15, 30, 5)            # BG1 (the description or the dock) and BG0 (the dock's text)
DOCK_TOP = DOCK_WIN[1] * 8           # 120
MONEY_X0, MONEY_X1, MONEY_H = G.MONEY


def unshift(px):
    """Screen rows -> BG2 rows (BG2VOFS = 255: screen y = BG y + 1). Rows never shown repeat their neighbour."""
    bg = [None] * 256
    for by in range(256):
        sy = (by + 1) % 256
        if sy >= H:
            sy = 0 if by >= 248 else H - 1
        bg[by] = px[sy]
    return bg


# ------------------------------------------------------------------ stubs
class Rec:
    def __init__(self):
        self.text, self.pills = [], []


@contextmanager
def stubs():
    """Dynamic text (everything but the tab labels) is recorded, not drawn."""
    rec = Rec()
    saved = dict(gt=G.text, pt=PD.text, bt=B.text, pill=SB.pill, gh=G.hchk, ph=PD.hchk, bh=B.hchk)

    def mk(orig):
        def text(lay, x, y, s, fg, shadow=None, font="small", outline=None):
            caller = sys._getframe(1).f_code.co_name
            if caller in ("small_tabs", "centred_x", "twidth"):
                return orig(lay, x, y, s, fg, shadow, font, outline)
            rec.text.append((caller, x, y, s, fg, shadow, font, outline))
            return x + twidth(s, font)
        return text

    def pill(lay, x, y, label, face, dark):
        rec.pills.append((x, y, label))
        return SB.pill_w(label)

    G.text, PD.text, B.text = mk(saved["gt"]), mk(saved["pt"]), mk(saved["bt"])
    G.hchk = PD.hchk = B.hchk = (lambda *a, **k: None)     # the text isn't drawn: nothing to centre
    try:
        yield rec
    finally:
        G.text, PD.text, B.text = saved["gt"], saved["pt"], saved["bt"]
        G.hchk, PD.hchk, B.hchk = saved["gh"], saved["ph"], saved["bh"]


def grid_of(*layers):
    out = [[None] * W for _ in range(H)]
    for lay in layers:
        if lay is None:
            continue
        p = lay.im.load()
        for y in range(H):
            for x in range(W):
                if p[x, y][3]:
                    out[y][x] = p[x, y][:3]
    return out


def capture(*a, **k):
    """A G1 frame's BG layers (text stubbed, no OBJ) + what was recorded + its icons."""
    got = {}
    orig = G.compose

    def compose(ui, icons, overlay=None, top_icons=()):
        got.update(ui=ui, ov=overlay, icons=list(icons), top=list(top_icons))
        return None

    G.compose = compose
    try:
        with stubs() as rec:
            G.g1(*a, **k)
    finally:
        G.compose = orig
    return grid_of(got["ui"], got["ov"]), rec, got["icons"], got["top"]


def layer_grid(fn):
    lay = B.L()
    with stubs() as rec:
        fn(lay)
    return grid_of(lay), rec


# ------------------------------------------------------------------ tiler
class Tiler:
    def __init__(self):
        self.tiles = [tuple([0] * 64)]
        self.lookup = {self.tiles[0]: 0}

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


def tile_at(bg, tx, ty):
    return [bg[ty * 8 + y][tx * 8 + x] for y in range(8) for x in range(8)]


def ui_entry(T, cols, where):
    bad = {c for c in cols if c is not None and c not in UI}
    assert not bad, ("colour outside UI", where, bad)
    return T.add(tuple(0 if c is None else UI.index(c) for c in cols)) | (SLOT["UI"] << 12)


SCREEN_ROWS = [31] + list(range(20))


def ui_map(T, bg, rows=SCREEN_ROWS):
    cells = [0] * 1024
    for ty in rows:
        for tx in range(30):
            cells[ty * 32 + tx] = ui_entry(T, tile_at(bg, tx, ty), (tx, ty))
    return cells


# ------------------------------------------------------------------ BG2 art
def track(ui):
    x0, x1, y0, y1 = TRACK
    fill(ui, poly_mask(x0, x1, y0, y1), RECESS, INK, RECESS, NAVY)


def base_layer(ui, pocket):
    """The screen without rows, text, thumb or pictures (mock g1 + list_rows' track)."""
    B.weave(ui)
    icons = []
    G.small_tabs(ui, G.TAB_LABELS, pocket, "base tabs")
    PD.dais(ui, 3, 78, 25, 117, "base dais")
    track(ui)
    G.desc_panel(ui, icons, DESC_Y0, DESC_Y1, None, [], "base description")


def rows_layer(ui, kind, selected):
    base_layer(ui, 0)
    for r in range(ROWS):
        PD.strip(ui, LX0, LX1, LY0 + r * PITCH, ROW_H, cap_w=TM_CAP if kind == "cap" else 0, selected=selected)


WHITE_ROLE = {INK: "EDGE", WHITE: "FACE", PANEL: "SHADE", NAVY: "NAVY", NAVY_LIGHT: "NAVY_LIGHT",
              NAVY_DARK: "NAVY_DARK"}
GOLD_ROLE = {GOLD_DARK: "EDGE", GOLD_LIGHT: "FACE", GOLD: "SHADE", NAVY: "NAVY", NAVY_LIGHT: "NAVY_LIGHT",
             NAVY_DARK: "NAVY_DARK"}


def row_pieces(T):
    """[kind][row][k][col] map entries (no palette bits for plain / cap: the runtime ORs ROW or ROW_SEL)."""
    out = {}
    base = unshift(layer_grid(lambda u: base_layer(u, 0))[0])
    out["blank"] = [[[ui_entry(T, tile_at(base, LIST_COL + c, ROW_TILE0 + 2 * r + k), "blank")
                      for c in range(LIST_COLS)] for k in range(2)] for r in range(ROWS)]
    for kind in ("plain", "cap"):
        w = unshift(layer_grid(lambda u: rows_layer(u, kind, False))[0])
        g = unshift(layer_grid(lambda u: rows_layer(u, kind, True))[0])
        rows = []
        for r in range(ROWS):
            ks = []
            for k in range(2):
                cs = []
                for c in range(LIST_COLS):
                    tx, ty = LIST_COL + c, ROW_TILE0 + 2 * r + k
                    t = []
                    for y in range(8):
                        for x in range(8):
                            sx = tx * 8 + x
                            a, b = w[ty * 8 + y][sx], g[ty * 8 + y][sx]
                            if sx >= TRACK[0]:
                                assert a == b, ("track differs", kind, r, sx)
                                role = "TRACK" if a == INK else WHITE_ROLE[a]
                            else:
                                role = WHITE_ROLE[a]
                                assert GOLD_ROLE[b] == role, ("row roles differ", kind, r, sx, a, b)
                            t.append(ROW_ROLES.index(role))
                    cs.append(T.add(tuple(t)))
                ks.append(cs)
            rows.append(ks)
        out[kind] = rows
    return out


def tab_rows(T):
    """Per pocket: BG rows 31, 0, 1, 2 (the rail); the rest of the screen must not change with the pocket."""
    base = unshift(layer_grid(lambda u: base_layer(u, 0))[0])
    out = []
    for p in range(5):
        bg = unshift(layer_grid(lambda u: base_layer(u, p))[0])
        for ty in SCREEN_ROWS[4:]:
            for y in range(8):
                assert bg[ty * 8 + y] == base[ty * 8 + y], ("pocket changes more than the rail", p, ty)
        out.append([[ui_entry(T, tile_at(bg, tx, ty), "tabs") for tx in range(30)] for ty in SCREEN_ROWS[:4]])
    return out


# ------------------------------------------------------------------ dock pieces
SHEET_W = 24
BTN_END = 8


def dock_index(c, where):
    assert c in DOCK, ("colour outside DOCK", where, c)
    return DOCK.index(c)


def stretched(px, w, h, end, where):
    mid = [px[r][w // 2] for r in range(h)]
    for x in range(end, w - end):
        assert [px[r][x] for r in range(h)] == mid, ("column not uniform", where, x)
    return [px[r][0:end] + [mid[r]] + px[r][w - end:w] for r in range(h)]


def dock_pieces():
    pieces, rows, y = {}, [], 0

    def put(name, grid):
        nonlocal y
        h, w = len(grid), len(grid[0])
        pieces[name] = (y, w, h)
        for r in range(h):
            rows.append([0 if v is None else dock_index(v, name) for v in grid[r]] + [0] * (SHEET_W - w))
        y += h

    bw, bh = G.BTN_W + 1, G.BTN_H + 1
    for colour in ("blue", "red"):
        for sel in (False, True):
            px, _ = layer_grid(lambda u: B.button(u, 0, 0, G.BTN_W, G.BTN_H, colour, "", sel, chamfer=4,
                                                  font="small", who="piece"))
            put("BTN_%s_%d" % (colour.upper(), sel), stretched(px, bw, bh, BTN_END, colour))
    cw, ch = G.COUNT_X1 - G.COUNT_X0 + 1, G.DOCK_BOX_Y1 - (G.DOCK_Y + 5) + 1
    px, _ = layer_grid(lambda u: fill(u, poly_mask(0, cw - 1, 0, ch - 1, left=4, right=4, left_dir="<",
                                                   right_dir=">"), NAVY, INK, NAVY_LIGHT, NAVY_DARK))
    put("COUNTER", stretched(px, cw, ch, BTN_END, "counter"))
    mw = MONEY_X1 - MONEY_X0 + 1
    px, _ = layer_grid(lambda u: PD.strip(u, 0, mw - 1, 0, MONEY_H))
    put("MONEY", stretched(px, mw, MONEY_H, BTN_END, "money"))
    while len(rows) % 8:
        rows.append([0] * SHEET_W)
    # the dock's frame: one column, the same across the screen
    px, _ = layer_grid(lambda u: G.dock_frame(u, G.DOCK_Y))
    col = [px[yy][120] for yy in range(DOCK_TOP, H)]
    for x in range(W):
        assert [px[yy][x] for yy in range(DOCK_TOP, H)] == col, ("dock frame not uniform", x)
    column = [0 if v is None else dock_index(v, "frame") for v in col]
    return pieces, rows, column


def sel_pill():
    lay = B.L(32, 16)
    w = SB.pill(lay, 0, 0, "SEL", NAVY, NAVY_DARK)
    p = lay.im.load()
    g = [[(UI.index(p[x, y][:3]) if p[x, y][3] else 0) for x in range(24)] for y in range(16)]
    return g, w


ARROW = ["...X...", "..XXX..", ".XXXXX.", "XXXXXXX"]


# ------------------------------------------------------------------ the runtime's arithmetic (item_menu.c)
def str_w(s, font):
    return twidth(s, font)


def drawn_w(s, font, shadow=True):
    """ODex_TextWidth + the shadow column (centred_x centres on the drawn pixels)."""
    w = str_w(s, font)
    return (w - 1 if w > 0 else 0) + (1 if shadow else 0)


def centre_in(s, font, lo, hi, shadow=True):
    return lo + (hi - lo + 1 - drawn_w(s, font, shadow)) // 2


T_SMALL = FONT_BOX[("small", False)]       # (4, 11, 12)
T_NORMAL = FONT_BOX[("normal", False)]     # (3, 12, 14)
ROW_TEXT_DY = caps_y(1, ROW_H - 2)         # a row's text y from its top (-1)
ROW_DIGIT_DY = digits_y(1, ROW_H - 2)
SEL_DY = centre_y(1, ROW_H - 2, 0, 8)
STRIP_LO, STRIP_HI = LX0 + 1, LX1 - 1      # the strip's interior on its middle rows (no chamfer there)
CAP_LO, CAP_HI = LX0 + 1, LX0 + TM_CAP - 1
NAME_X, TM_NAME_X, COUNT_RIGHT = LX0 + 7, LX0 + TM_CAP + 5, LX1 - 8
DESC_X = CAP_W + 7
DESC_W = W - CAP_W - 7 - 8                 # the mock's wrap width


def row_y(r):
    return LY0 + r * PITCH


def desc_first_y(n):
    t, b, d = T_NORMAL
    gh = (n - 1) * 14 + (d - t + 1)
    return centre_y(DESC_Y0 + 1, DESC_Y1 - 1, 0, gh - 1) - t


def dock_first_y(n):
    t, b = G.DOCK_TEXT_ROWS
    return centre_y(G.DOCK_Y + 6, G.DOCK_BOX_Y1 - 1, t, (n - 1) * G.DOCK_PITCH + b)


def btn_label(bx, by, bx1, s):
    """(x, y) of a button's label (mock B.button)."""
    tw = str_w(s, "small") + 2
    return (bx + bx1 + 1) // 2 - tw // 2 + 1, by + BTN_LABEL_DY


def _btn_label_dy():
    m = poly_mask(0, G.BTN_W, 0, G.BTN_H, left=4, right=4, left_dir="<", right_dir=">")
    nb = ((1, 0), (-1, 0), (0, 1), (0, -1))
    edge = {p for p in m if any((p[0] + dx, p[1] + dy) not in m for dx, dy in nb)}
    rim = {p for p in m - edge if any((p[0] + dx, p[1] + dy) in edge for dx, dy in nb)}
    ys = [p[1] for p in m - edge - rim]
    return caps_y(min(ys), max(ys), "small", True)


BTN_LABEL_DY = _btn_label_dy()
COUNT_ICON_CX = G.COUNT_X0 + 18
COUNT_TEXT_X = G.COUNT_X0 + 34
COUNT_TEXT_Y = digits_y(G.DOCK_Y + 6, G.DOCK_BOX_Y1 - 1, "normal")
COUNT_ARROW_GAP = 6
COUNT_ARROW_Y = centre_y(G.DOCK_Y + 6, G.DOCK_BOX_Y1 - 1, 0, 10)
SATCHEL_BOX = (5, 5, 59, 58)               # every frame's visible box (checked below)


def satchel_pos(money):
    bx0, by0, bx1, by1 = SATCHEL_BOX
    x = 38 - (bx1 - bx0) // 2 - bx0
    if not money:
        return x, centre_y(26, 116, by0, by1 - 1)
    top = centre_y(26, 116, 0, (by1 - by0) + G.MONEY_GAP + MONEY_H - 1)
    return x, top - by0


def money_strip_y():
    bx0, by0, bx1, by1 = SATCHEL_BOX
    top = centre_y(26, 116, 0, (by1 - by0) + G.MONEY_GAP + MONEY_H - 1)
    return top + (by1 - by0) + G.MONEY_GAP


MONEY_Y = money_strip_y()
MONEY_WIN = (MONEY_X0 // 8, MONEY_Y // 8, (MONEY_X1 // 8) - (MONEY_X0 // 8) + 1,
             (MONEY_Y + MONEY_H - 1) // 8 - MONEY_Y // 8 + 1)


def thumb(n, top):
    """The scrollbar thumb's rows (mock list_rows): (t0, th)."""
    ty0, ty1 = TRACK[2], TRACK[3]
    th = max(10, (ty1 - ty0 - 1) * 6 // max(6, n))
    t0 = ty0 + 1 + (ty1 - ty0 - 1 - th) * top // max(1, n - 6)
    return t0, th


# ------------------------------------------------------------------ build
def build():
    T = Tiler()
    base = unshift(layer_grid(lambda u: base_layer(u, 0))[0])
    base_cells = ui_map(T, base)
    rows = row_pieces(T)
    tabs = tab_rows(T)
    pieces, sheet, column = dock_pieces()
    pill, pill_w = sel_pill()
    for f in range(6):
        for fe in (False, True):
            assert G.satchel(f, fe).getbbox() == SATCHEL_BOX, ("satchel frame box", f, fe)
    return dict(T=T, base=base_cells, rows=rows, tabs=tabs, pieces=pieces, sheet=sheet, column=column,
                pill=pill, pill_w=pill_w)


# ------------------------------------------------------------------ recon (what item_menu.c draws)
def bg_render(T, cells, pals):
    out = [[None] * W for _ in range(H)]
    for sy in range(H):
        by = (sy - 1) % 256
        ty, j = by // 8, by % 8
        for sx in range(W):
            e = cells[ty * 32 + sx // 8]
            t = T.tiles[e & 0x3FF]
            hf, vf, p = e >> 10 & 1, e >> 11 & 1, e >> 12
            v = t[(7 - j if vf else j) * 8 + (7 - (sx % 8) if hf else sx % 8)]
            if v:
                out[sy][sx] = pals[p][v]
    return out


PALS = {0: UI, 1: ROW, 2: ROW_SEL, 3: DOCK}


def sheet_px(d, x, y):
    return d["sheet"][y][x]


def draw_stretched(d, cv, name, x0, x1, y0):
    py, w, h = d["pieces"][name]
    end = BTN_END
    for r in range(h):
        mid = sheet_px(d, end, py + r)
        for x in range(end):
            lft, rgt = sheet_px(d, x, py + r), sheet_px(d, w - end + x, py + r)
            if lft:
                cv[(x0 + x, y0 + r)] = lft
            if rgt:
                cv[(x1 - end + 1 + x, y0 + r)] = rgt
        if mid:
            for x in range(x0 + end, x1 - end + 1):
                cv[(x, y0 + r)] = mid


def msg_box(cv, x0, x1):
    y0, y1 = G.DOCK_Y + 5, G.DOCK_BOX_Y1
    ink, white, panel = DOCK.index(INK), DOCK.index(WHITE), DOCK.index(PANEL)
    for y in range(y0, y1 + 1):
        for x in range(x0, x1 + 1):
            cv[(x, y)] = ink
    for y in range(y0 + 1, y1):
        for x in range(x0 + 1, x1):
            cv[(x, y)] = white
    for x in range(x0 + 2, x1):
        cv[(x, y1 - 1)] = panel
    for y in range(y0 + 2, y1):
        cv[(x1 - 1, y)] = panel


def dock_canvas(d, mode, n_items=4, sel=0):
    cv = {}
    for i, v in enumerate(d["column"]):
        if v:
            for x in range(W):
                cv[(x, DOCK_TOP + i)] = v
    by0 = G.DOCK_Y + 5
    if mode == "menu":
        by0 += G.menu_row_offset(n_items)
    if mode == "menu" and n_items > 4:
        for i in range(n_items):
            bx, by = G.WIDE_X0 + (i % 3) * G.WIDE_DX, by0 + (i // 3) * G.BTN_DY
            draw_stretched(d, cv, "BTN_BLUE_%d" % (i == sel), bx, bx + G.WIDE_W, by)
    elif mode == "menu":
        msg_box(cv, 3, G.MENU_MSG_X1)
        for i in range(n_items):
            bx, by = G.MENU_BTN_X + (i % 2) * G.MENU_BTN_DX, by0 + (i // 2) * G.BTN_DY
            draw_stretched(d, cv, "BTN_BLUE_%d" % (i == sel), bx, bx + G.BTN_W, by)
    elif mode == "yesno":
        msg_box(cv, 3, G.YESNO_MSG_X1)
        draw_stretched(d, cv, "BTN_BLUE_%d" % (sel == 0), G.YESNO_BTN_X, G.YESNO_BTN_X + G.BTN_W, by0)
        draw_stretched(d, cv, "BTN_RED_%d" % (sel == 1), G.YESNO_BTN_X, G.YESNO_BTN_X + G.BTN_W, by0 + G.BTN_DY)
    elif mode == "message":
        msg_box(cv, 3, G.FULL_MSG_X1)
    elif mode == "count":
        msg_box(cv, 3, G.COUNT_MSG_X1)
        draw_stretched(d, cv, "COUNTER", G.COUNT_X0, G.COUNT_X1, by0)
    return cv


def recon(d, pocket, cursor, kind, n, registered=(), dock=None, money=False, count_text=None):
    cells = list(d["base"])
    for k, ty in enumerate(SCREEN_ROWS[:4]):
        cells[ty * 32:ty * 32 + 30] = d["tabs"][pocket][k]
    for r in range(ROWS):
        piece = "blank" if r >= min(n, ROWS) else kind
        pal = 0 if piece == "blank" else (SLOT["ROW_SEL"] if r == cursor else SLOT["ROW"])
        for k in range(2):
            for c in range(LIST_COLS):
                e = d["rows"][piece][r][k][c]
                cells[(ROW_TILE0 + 2 * r + k) * 32 + LIST_COL + c] = e if piece == "blank" else e | (pal << 12)
    out = bg_render(d["T"], cells, PALS)
    # BG1: money strip, dock
    if money:
        cv = {}
        draw_stretched(d, cv, "MONEY", MONEY_X0, MONEY_X1, MONEY_Y)
        for (x, y), v in cv.items():
            out[y][x] = DOCK[v]
    if dock is not None:
        for (x, y), v in dock_canvas(d, *dock).items():
            if 0 <= x < W and 0 <= y < H:
                out[y][x] = DOCK[v]
        if dock[0] == "count" and count_text is not None:
            ax = COUNT_TEXT_X + str_w(count_text, "normal") + COUNT_ARROW_GAP
            for r, row in enumerate(ARROW):
                for k, v in enumerate(row):
                    if v == "X":
                        out[COUNT_ARROW_Y + r][ax + k] = GOLD
                        out[COUNT_ARROW_Y + 7 + (3 - r)][ax + k] = GOLD
    # BG0: thumb, SEL pills
    t0, th = thumb(n, 0)
    for y in range(t0, t0 + th):
        for x in range(TRACK[0] + 1, TRACK[0] + 5):
            out[y][x] = GOLD_LIGHT if y == t0 else GOLD_DARK if y == t0 + th - 1 else GOLD
    for r in registered:
        x0, y0 = COUNT_RIGHT - d["pill_w"], row_y(r) + SEL_DY
        for y in range(9):
            for x in range(d["pill_w"]):
                v = d["pill"][y][x]
                if v:
                    out[y0 + y][x0 + x] = UI[v]
    return out


# ------------------------------------------------------------------ header
def c_array(name, ctype, vals, per=16):
    s = "static const %s %s[] = {\n" % (ctype, name)
    for i in range(0, len(vals), per):
        s += "    " + ", ".join("0x%04X" % v if ctype == "u16" else "%d" % v for v in vals[i:i + per]) + ",\n"
    return s + "};\n"


def header(d):
    p = d["pieces"]
    L_ = []
    a = L_.append
    a("// Generated by dev_scripts/orchid_ui/export_bag_bw2.py (U1g Bag, mock_bag_bw2 G1). Do not edit.")
    a("#ifndef GUARD_DATA_ITEM_MENU_BW2_H")
    a("#define GUARD_DATA_ITEM_MENU_BW2_H")
    a("")
    a("// BG palettes (graphics/bag/bw2/bg.pal)")
    for k, v in SLOT.items():
        a("#define OBAG_PAL_%-14s %d" % (k, v))
    a("// UI palette indices (BG2 art, BG0 text); DOCK shares the first ten")
    for i, r in enumerate(UI_ROLES[1:], 1):
        a("#define OBAG_C_%-16s %d" % (r, i))
    for i, r in enumerate(DOCK_ROLES[10:], 10):
        a("#define OBAG_C_%-16s %d" % (r, i))
    a("")
    a("// BG2 sits 1 px higher than the screen: BG2VOFS = 255")
    a("#define OBAG_BG2_VOFS          255")
    a("#define OBAG_LIST_ROWS         %d" % ROWS)
    a("#define OBAG_ROW_TILE0         %d   // BG2 tile row of list row 0 (2 per row)" % ROW_TILE0)
    a("#define OBAG_LIST_COL          %d" % LIST_COL)
    a("#define OBAG_LIST_COLS         %d" % LIST_COLS)
    a("#define OBAG_ROW_PIECE_BLANK   0")
    a("#define OBAG_ROW_PIECE_PLAIN   1")
    a("#define OBAG_ROW_PIECE_CAP     2   // TM / HM rows")
    a("#define OBAG_TAB_ROWS          4   // BG2 rows 31, 0, 1, 2")
    a("")
    a("// BG0 windows (tiles): the list, the thumb; BG1 + BG0: the dock; BG1: the money strip")
    for nm, w in (("LIST", LIST_WIN), ("THUMB", THUMB_WIN), ("DOCK", DOCK_WIN), ("MONEY", MONEY_WIN)):
        a("#define OBAG_%s_WIN_L %d\n#define OBAG_%s_WIN_T %d\n#define OBAG_%s_WIN_W %d\n#define OBAG_%s_WIN_H %d"
          % (nm, w[0], nm, w[1], nm, w[2], nm, w[3]))
    lx, ly = LIST_WIN[0] * 8, LIST_WIN[1] * 8
    a("")
    a("// list text, in the list window's pixels (row r's text at r * 16 + these)")
    a("#define OBAG_ROW_PITCH         %d" % PITCH)
    a("#define OBAG_ROW_TEXT_Y        %d" % (LY0 + ROW_TEXT_DY - ly))
    a("#define OBAG_ROW_DIGIT_Y       %d" % (LY0 + ROW_DIGIT_DY - ly))
    a("#define OBAG_NAME_X            %d" % (NAME_X - lx))
    a("#define OBAG_TM_NAME_X         %d" % (TM_NAME_X - lx))
    a("#define OBAG_COUNT_RIGHT       %d   // the first column after the count" % (COUNT_RIGHT - lx))
    a("#define OBAG_NAME_MAX_W        %d   // wider names switch to the narrow font" % (COUNT_RIGHT - 24 - NAME_X))
    a("#define OBAG_TM_NAME_MAX_W     %d" % (COUNT_RIGHT - TM_NAME_X))
    a("#define OBAG_CAP_X0            %d   // the TM number's cap interior" % (CAP_LO - lx))
    a("#define OBAG_CAP_X1            %d" % (CAP_HI - lx))
    a("#define OBAG_STRIP_X0          %d   // CLOSE BAG is centred in the strip" % (STRIP_LO - lx))
    a("#define OBAG_STRIP_X1          %d" % (STRIP_HI - lx))
    a("#define OBAG_SEL_W             %d" % d["pill_w"])
    a("#define OBAG_SEL_Y             %d" % (LY0 + SEL_DY - ly))
    a("// the scrollbar (screen y; the thumb window's x 0 is screen x %d)" % (THUMB_WIN[0] * 8))
    a("#define OBAG_TRACK_Y0          %d" % TRACK[2])
    a("#define OBAG_TRACK_Y1          %d" % TRACK[3])
    a("#define OBAG_THUMB_X0          %d" % (TRACK[0] + 1 - THUMB_WIN[0] * 8))
    a("#define OBAG_THUMB_X1          %d" % (TRACK[0] + 4 - THUMB_WIN[0] * 8))
    a("")
    a("// the description panel (screen px)")
    a("#define OBAG_DESC_X            %d" % DESC_X)
    a("#define OBAG_DESC_W            %d" % DESC_W)
    a("#define OBAG_DESC_IN_Y0        %d" % (DESC_Y0 + 1))
    a("#define OBAG_DESC_IN_Y1        %d" % (DESC_Y1 - 1))
    a("#define OBAG_DESC_PITCH        14")
    a("#define OBAG_ICON_CX           %d   // the item's icon, centred by its pixels in the navy cap" % (CAP_W // 2))
    a("#define OBAG_ICON_Y0           %d" % (DESC_Y0 + 1))
    a("#define OBAG_ICON_Y1           %d" % (DESC_Y1 - 1))
    a("#define OBAG_FONT_NORMAL_T     %d" % T_NORMAL[0])
    a("#define OBAG_FONT_NORMAL_D     %d" % T_NORMAL[2])
    a("")
    a("// the satchel (sprite top-left; every frame's pixels are %s) and the money strip" % (SATCHEL_BOX,))
    sx, sy = satchel_pos(False)
    a("#define OBAG_SATCHEL_X         %d" % sx)
    a("#define OBAG_SATCHEL_Y         %d" % sy)
    a("#define OBAG_SATCHEL_Y_MONEY   %d" % satchel_pos(True)[1])
    a("#define OBAG_MONEY_X0          %d" % MONEY_X0)
    a("#define OBAG_MONEY_X1          %d" % MONEY_X1)
    a("#define OBAG_MONEY_Y           %d" % MONEY_Y)
    a("#define OBAG_MONEY_TEXT_Y      %d" % (MONEY_Y + ROW_DIGIT_DY))
    a("")
    a("// the dock (screen px)")
    a("#define OBAG_DOCK_SHEET_W      %d" % SHEET_W)
    for nm, (py, w, h) in p.items():
        a("#define OBAG_DP_%-14s %d   // %d x %d" % (nm + "_Y", py, w, h))
    a("#define OBAG_DP_END            %d   // end pieces' width; the column after them repeats" % BTN_END)
    a("#define OBAG_DP_BTN_W          %d" % p["BTN_BLUE_0"][1])
    a("#define OBAG_DP_BTN_H          %d" % p["BTN_BLUE_0"][2])
    a("#define OBAG_DP_COUNTER_W      %d" % p["COUNTER"][1])
    a("#define OBAG_DP_COUNTER_H      %d" % p["COUNTER"][2])
    a("#define OBAG_DP_MONEY_W        %d" % p["MONEY"][1])
    a("#define OBAG_DP_MONEY_H        %d" % p["MONEY"][2])
    a("#define OBAG_DOCK_BOX_Y0       %d" % (G.DOCK_Y + 5))
    a("#define OBAG_DOCK_BOX_Y1       %d" % G.DOCK_BOX_Y1)
    a("#define OBAG_BTN_W             %d   // a button spans x0..x0 + W" % G.BTN_W)
    a("#define OBAG_BTN_DY            %d" % G.BTN_DY)
    a("#define OBAG_BTN_LABEL_DY      %d" % BTN_LABEL_DY)
    a("#define OBAG_MENU_MSG_X1       %d" % G.MENU_MSG_X1)
    a("#define OBAG_MENU_BTN_X        %d" % G.MENU_BTN_X)
    a("#define OBAG_MENU_BTN_DX       %d" % G.MENU_BTN_DX)
    a("#define OBAG_WIDE_X0           %d   // five or six actions: three columns, no message" % G.WIDE_X0)
    a("#define OBAG_WIDE_W            %d" % G.WIDE_W)
    a("#define OBAG_WIDE_DX           %d" % G.WIDE_DX)
    a("#define OBAG_YESNO_MSG_X1      %d" % G.YESNO_MSG_X1)
    a("#define OBAG_YESNO_BTN_X       %d" % G.YESNO_BTN_X)
    a("#define OBAG_FULL_MSG_X1       %d" % G.FULL_MSG_X1)
    a("#define OBAG_COUNT_MSG_X1      %d" % G.COUNT_MSG_X1)
    a("#define OBAG_COUNT_X0          %d" % G.COUNT_X0)
    a("#define OBAG_COUNT_X1          %d" % G.COUNT_X1)
    a("#define OBAG_COUNT_ICON_CX     %d" % COUNT_ICON_CX)
    a("#define OBAG_COUNT_TEXT_X      %d" % COUNT_TEXT_X)
    a("#define OBAG_COUNT_TEXT_Y      %d" % COUNT_TEXT_Y)
    a("#define OBAG_COUNT_ARROW_GAP   %d" % COUNT_ARROW_GAP)
    a("#define OBAG_COUNT_ARROW_Y     %d" % COUNT_ARROW_Y)
    a("#define OBAG_COUNT_ARROW_DY    7")
    a("#define OBAG_MSG_TEXT_DX       8")
    a("#define OBAG_MSG_PITCH         %d" % G.DOCK_PITCH)
    a("#define OBAG_MSG_ROWS_T        %d   // a line's rows from the apostrophe" % G.DOCK_TEXT_ROWS[0])
    a("#define OBAG_MSG_ROWS_B        %d   // to the descender's shadow" % G.DOCK_TEXT_ROWS[1])
    a("")
    a(c_array("sObagDockColumn", "u8", d["column"]))
    a("// the count's up arrow, a row per entry (bit 6 = leftmost of 7); the down arrow is it upside down")
    a(c_array("sObagArrow", "u8", [int(r.replace("X", "1").replace(".", "0"), 2) for r in ARROW]))
    vals = []
    for kind in ("blank", "plain", "cap"):
        for r in range(ROWS):
            for k in range(2):
                vals += d["rows"][kind][r][k]
    a("// flat [piece][row][2][OBAG_LIST_COLS]: blank (UI palette bits set), plain and cap (OR in ROW or ROW_SEL)")
    a(c_array("sObagRowMaps", "u16", vals, per=19))
    vals = [e for p_ in d["tabs"] for row in p_ for e in row]
    a("// flat [pocket][4][30]: BG2 rows 31, 0, 1, 2")
    a(c_array("sObagTabMaps", "u16", vals, per=15))
    a("#endif // GUARD_DATA_ITEM_MENU_BW2_H")
    s = "\n".join(L_) + "\n"
    with open(HEADER, "w", newline="\n") as f:
        f.write(s)


# ------------------------------------------------------------------ export / check
def write_sheet(path, tiles, pal, per_row=16):
    rows = (len(tiles) + per_row - 1) // per_row
    im = Image.new("P", (per_row * 8, rows * 8), 0)
    flat = [v for rgb in pal for v in rgb]
    im.putpalette(flat + [0] * (768 - len(flat)))
    for i, t in enumerate(tiles):
        for y in range(8):
            for x in range(8):
                im.putpixel(((i % per_row) * 8 + x, (i // per_row) * 8 + y), t[y * 8 + x])
    im.save(path, transparency=0)


def write_indexed(path, grid, pal):
    h, w = len(grid), len(grid[0])
    im = Image.new("P", (w, h), 0)
    flat = [v for rgb in pal for v in rgb]
    im.putpalette(flat + [0] * (768 - len(flat)))
    for y in range(h):
        for x in range(w):
            im.putpixel((x, y), grid[y][x])
    im.save(path, transparency=0)


def write_bin(path, cells):
    with open(path, "wb") as f:
        for e in cells:
            f.write(bytes((e & 0xFF, e >> 8)))


def export(check_dir=None):
    d = build()
    os.makedirs(OUT, exist_ok=True)
    assert len(d["T"].tiles) <= 832, len(d["T"].tiles)
    write_jasc(os.path.join(OUT, "bg.pal"), UI + ROW + ROW_SEL + DOCK)
    write_sheet(os.path.join(OUT, "bg.png"), d["T"].tiles, UI)
    write_bin(os.path.join(OUT, "base.bin"), d["base"])
    write_indexed(os.path.join(OUT, "dock.png"), d["sheet"], DOCK)
    write_indexed(os.path.join(OUT, "sel.png"), d["pill"], UI)
    header(d)
    print("BG2 tiles: %d, dock sheet %d rows" % (len(d["T"].tiles), len(d["sheet"])))
    if check_dir:
        check(d, check_dir)


KINDS = {0: "plain", 2: "cap", 4: "plain"}
CASES = [  # name, g1 args, kwargs, recon dock
    ("items", (0, 0), {}, None),
    ("tms", (2, 1), {}, None),
    ("keys", (4, 0), {}, None),
    ("menu", (0, 0), dict(menu=(["USE", "GIVE", "TOSS", "CANCEL"], 0, ["Potion is", "selected."])), ("menu", 4, 0)),
    ("toss", (0, 0), dict(toss=("Potion", 3, 12)), ("count",)),
] + [(nm, a, k, None) for nm, a, k in G.EXTRA]


def dock_of(k):
    if "menu" in k:
        return ("menu", len(k["menu"][0]), k["menu"][1])
    if "toss" in k:
        return ("count",)
    if "yesno" in k:
        return ("yesno", 4, k["yesno"][1])
    if "message" in k:
        return ("message",)
    return None


def expected_text(pocket, cursor, k, rows):
    """Where item_menu.c prints each string (screen px), in the mock's order."""
    exp = []
    kind = KINDS[pocket]
    for r, row in enumerate(rows[:ROWS]):
        y = row_y(r)
        if row is None:
            exp.append(("list_rows", centre_in("CLOSE BAG", "small", STRIP_LO, STRIP_HI), y + ROW_TEXT_DY, "CLOSE BAG"))
            continue
        if kind == "cap":
            exp.append(("cap_label", centre_in(row[1], "small", CAP_LO, CAP_HI), y + ROW_DIGIT_DY, row[1]))
            exp.append(("face_text", TM_NAME_X, y + ROW_TEXT_DY, row[2]))
            continue
        exp.append(("face_text", NAME_X, y + ROW_TEXT_DY, row[1]))
        if pocket == 0:
            s = G.count_text(row[2])
            exp.append(("face_text", COUNT_RIGHT - str_w(s, "small"), y + ROW_DIGIT_DY, s))
    dock = dock_of(k)
    if dock is None:
        key = {0: G.ITEMS[cursor][0], 2: "tm02", 4: G.KEYS[cursor][0]}[pocket]
        lines = G.item_desc(key)
        y0 = desc_first_y(len(lines))
        for i, ln in enumerate(lines):
            exp.append(("desc_panel", DESC_X, y0 + 14 * i, ln))
    if "money" in k and k["money"] is not None:
        s = "¥%d" % k["money"]
        exp.append(("g1_left", centre_in(s, "small", MONEY_X0 + 1, MONEY_X1 - 1), MONEY_Y + ROW_DIGIT_DY, s))
    if dock is None:
        return exp

    def box(lines):
        y0 = dock_first_y(len(lines))
        for i, ln in enumerate(lines):
            exp.append(("dock_box", 3 + 8, y0 + G.DOCK_PITCH * i, ln))

    by0 = G.DOCK_Y + 5
    if dock[0] == "menu":
        items, cur, msg = k["menu"]
        by0 += G.menu_row_offset(len(items))
        if len(items) > 4:
            for i, lab in enumerate(items):
                bx, by = G.WIDE_X0 + (i % 3) * G.WIDE_DX, by0 + (i // 3) * G.BTN_DY
                exp.append(("button",) + btn_label(bx, by, bx + G.WIDE_W, lab) + (lab,))
        else:
            box(msg)
            for i, lab in enumerate(items):
                bx, by = G.MENU_BTN_X + (i % 2) * G.MENU_BTN_DX, by0 + (i // 2) * G.BTN_DY
                exp.append(("button",) + btn_label(bx, by, bx + G.BTN_W, lab) + (lab,))
    elif dock[0] == "yesno":
        box(k["yesno"][0])
        for i, lab in enumerate(("YES", "NO")):
            exp.append(("button",) + btn_label(G.YESNO_BTN_X, by0 + i * G.BTN_DY, G.YESNO_BTN_X + G.BTN_W, lab) + (lab,))
    elif dock[0] == "message":
        box(k["message"])
    elif dock[0] == "count":
        t = k["toss"]
        box(t[3] if len(t) > 3 else ["Toss how many", "%ss?" % t[0]])
        exp.append(("dock_toss", COUNT_TEXT_X, COUNT_TEXT_Y, "×%02d" % t[1]))
    return exp


def check(d, out):
    os.makedirs(out, exist_ok=True)
    bad = 0
    for name, a, k, _ in CASES:
        pocket, cursor = a
        mock, rec, icons, top = capture(*a, **k)
        rows = {0: G.ITEMS, 2: G.TMS, 4: G.KEYS}[pocket] + [None]
        reg = [r for r, row in enumerate(rows) if pocket == 4 and row is not None and row[2]]
        dock = dock_of(k)
        ct = ("×%02d" % k["toss"][1]) if "toss" in k else None
        got = recon(d, pocket, cursor, KINDS[pocket], len(rows), reg, dock, bool(k.get("money")), ct)
        diff = [(x, y) for y in range(H) for x in range(W) if got[y][x] != mock[y][x]]
        texts = [(t[0], t[1], t[2], t[3]) for t in rec.text]
        exp = expected_text(pocket, cursor, k, rows)
        tbad = [e for e in exp if e not in texts] + [t for t in texts if t not in exp]
        # pictures: the satchel and the icons
        sx, sy = satchel_pos(bool(k.get("money")))
        pbad = [] if any(xy == (sx, sy) for _, xy in icons) else ["satchel"]
        im = Image.new("RGB", (W, H), (255, 0, 255))
        for y in range(H):
            for x in range(W):
                if got[y][x] is not None:
                    im.putpixel((x, y), got[y][x])
        im.resize((W * 2, H * 2), Image.NEAREST).save(os.path.join(out, name + ".png"))
        ok = not diff and not tbad and not pbad
        print("  %-10s %s" % (name, "PASS" if ok else "FAIL %d px %s %s" % (len(diff), diff[:4], (tbad[:6], pbad))))
        bad += not ok
    print("check:", "all PASS" if not bad else "%d FAIL" % bad)
    return bad


if __name__ == "__main__":
    if len(sys.argv) > 2 and sys.argv[1] == "--check":
        export(sys.argv[2])
    else:
        export()
