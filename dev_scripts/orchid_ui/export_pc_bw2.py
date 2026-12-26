"""
U1e: export the approved BW2 PC boxes (mock_pcdex_bw2.pc_frame and its docks) to game assets. Replaces round
3's export_pc.py.

Every layer is drawn by the mockup's own functions with the runtime pieces stubbed out (names, Lv, markings,
the item, the box name and its count pill, HP bar fills, icons, the picture), so the ROM art is the mockup art
pixel for pixel. The stubbed calls are recorded and become the OPC_* constants the C code draws at.

Layers (pokemon_storage_system.c):
  BG0  the dock along the bottom (message, menu, YES/NO, jump to box, box colour), drawn at runtime from the
       pieces in dock.png; the party slots' Lv and HP fill (transparent windows); the multi-move icon layer
                                                                                            charblocks 0-1
  BG1  everything but the box's inside: the left column, header buttons, title strip, box panel frame, weave;
       the party panel (cells per slot state, slides in by tile rows); the info and title windows, whose
       tiles start as a copy of the art under them                                          charblock 2
  BG2  the box's inside (navy floor + 30 spots), 512 px wide for the box slide; seen only through BG1's hole;
       its tiles follow BG1's in the same charblock                                         charblock 2
  OBJ  the gold cursor ring, the lift shadow, the held-item marker; icons, the picture, type icons
The gold cursor art (buttons, title, party slots, CANCEL) is tile variants, not palette swaps.

Writes (repo root):
  graphics/pokemon_storage/bw2/bg1.png   BG1 tiles (tile 0 blank), uncompressed: the C reads them for windows
  graphics/pokemon_storage/bw2/box.png   BG2 tiles
  graphics/pokemon_storage/bw2/dock.png  dock pieces (4bpp, dock palette indices), read pixel by pixel
  graphics/pokemon_storage/bw2/bg.pal    BG palettes (OPC_PAL_*)
  graphics/pokemon_storage/bw2/obj.png   OBJ sheet with its palette (OPC_OBJ_*)
  src/data/pokemon_storage_bw2.h         maps, variants, layout constants

usage: export_pc_bw2.py [--check OUT_DIR]   (--check rebuilds frames from the exported data and compares them
                                             with the mock, writing the frames to OUT_DIR)
"""
import os
import sys
from contextlib import contextmanager

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from PIL import Image  # noqa: E402
import mock_battle_bw2 as B  # noqa: E402
from mock_battle_bw2 import (W, H, INK, WHITE, PANEL, SHADE, NAVY, NAVY_DARK, NAVY_LIGHT, GOLD, GOLD_DARK,  # noqa: E402
                             GOLD_LIGHT, TROUGH, TROUGH_HI, HP, INK_SOFT, NAME_LIGHT_BG, BTN, FONT_BOX, c,
                             poly_mask, edge_of, twidth)
import mock_start_bw2 as SB  # noqa: E402
import mock_pcdex_bw2 as M  # noqa: E402
import pc_ext as P  # noqa: E402
import kit_ext as K  # noqa: E402
from kit import write_jasc  # noqa: E402

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
OUT = os.path.join(ROOT, "graphics", "pokemon_storage", "bw2")
HEADER = os.path.join(ROOT, "src", "data", "pokemon_storage_bw2.h")
COLS, ROWS = 30, 20
RECESS = M.RECESS_DARK
BLACK = (0, 0, 0)

# ------------------------------------------------------------------ palettes
M_FG, M_SH = NAME_LIGHT_BG["M"]
GR, BL, RD = BTN["green"], BTN["blue"], BTN["red"]
UI = [BLACK, INK, WHITE, PANEL, SHADE, NAVY, NAVY_DARK, NAVY_LIGHT, GOLD_DARK, GOLD, GOLD_LIGHT, RECESS, TROUGH,
      TROUGH_HI, BLACK, BLACK]
UI_ROLES = ["T", "INK", "WHITE", "PANEL", "SHADE", "NAVY", "NAVY_DARK", "NAVY_LIGHT", "GOLD_DARK", "GOLD",
            "GOLD_LIGHT", "RECESS", "TROUGH", "TROUGH_HI"]
# the left column and the title strip, where the info / title windows copy the art and print over it
LEFT = [BLACK, INK, WHITE, PANEL, SHADE, NAVY, NAVY_DARK, NAVY_LIGHT, GOLD_DARK, GOLD, GOLD_LIGHT, INK_SOFT, M_FG,
        M_SH, BLACK, BLACK]
LEFT_ROLES = ["T", "INK", "WHITE", "PANEL", "SHADE", "NAVY", "NAVY_DARK", "NAVY_LIGHT", "GOLD_DARK", "GOLD",
              "GOLD_LIGHT", "INK_SOFT", "NAME_FG", "NAME_SH"]
# BG0 text over the party panel (Lv, HP fill): transparent windows
TEXT = [BLACK, INK, WHITE, SHADE, GOLD, NAVY_LIGHT, INK_SOFT, M_FG, M_SH, HP["g"][0], HP["g"][1], HP["y"][0],
        HP["y"][1], HP["r"][0], HP["r"][1], BLACK]
TEXT_ROLES = ["T", "INK", "WHITE", "SHADE", "GOLD", "NAVY_LIGHT", "INK_SOFT", "NAME_FG", "NAME_SH", "HP_G_LIGHT",
              "HP_G_DARK", "HP_Y_LIGHT", "HP_Y_DARK", "HP_R_LIGHT", "HP_R_DARK"]
BTNP = [BLACK, INK, WHITE, NAVY, NAVY_DARK, NAVY_LIGHT, GOLD_DARK, GOLD, GOLD_LIGHT, GR[0], GR[1], GR[2], BL[0],
        BL[1], BL[2], PANEL]


def box_pal(rec):
    """The box (BG2): its floor in the box colour (index 5) and the white wells."""
    return [BLACK, INK, NAVY, NAVY_DARK, NAVY_LIGHT, rec, PANEL, SHADE, WHITE] + [BLACK] * 7


DOCK = [BLACK, INK, WHITE, PANEL, SHADE, NAVY, NAVY_DARK, NAVY_LIGHT, GOLD_DARK, GOLD, BL[0], BL[1], BL[2],
        RD[0], RD[1], RD[2]]
DOCK_ROLES = ["T", "INK", "WHITE", "PANEL", "SHADE", "NAVY", "NAVY_DARK", "NAVY_LIGHT", "GOLD_DARK", "GOLD",
              "BTN_LIGHT", "BTN_FACE", "BTN_DARK", "RED_LIGHT", "RED_FACE", "RED_DARK"]
DOCK_YESNO = DOCK[:10] + [GR[0], GR[1], GR[2]] + DOCK[13:]          # YES: the blue pieces in green
DOCK_COLOUR = DOCK[:10] + list(M.BOX_RECESS)                          # swatch k: index 10 + k
assert len(DOCK_COLOUR) == 16

PALS = [("UI", UI), ("BTN", BTNP), ("LEFT", LEFT), ("TEXT", TEXT), ("DOCK", DOCK), ("DOCK_YESNO", DOCK_YESNO), ("DOCK_COLOUR", DOCK_COLOUR)] + \
       [("BOX_%d" % k, box_pal(r)) for k, r in enumerate(M.BOX_RECESS)]
PAL = {n: p for n, p in PALS}
PAL_ID = {n: i for i, (n, _) in enumerate(PALS)}
for n, p in PALS:
    assert len(p) == 16, n
    used = [x for x in p[1:] if x != BLACK]
    assert len(set(used)) == len(used), (n, "duplicate colour")
# BG palette slots in VRAM (C): the art palettes keep their order; box colours load into two slots
BG_SLOT = {"UI": 0, "BTN": 1, "LEFT": 2, "ICONS": 3, "BOX": 9, "TEXT": 12, "DOCK": 13}   # ICONS: 3-8, multi-move


# ------------------------------------------------------------------ rendering the mock with the runtime parts stubbed
class Rec:
    def __init__(self):
        self.text, self.pill, self.bars = [], [], []


@contextmanager
def stubs():
    rec = Rec()
    o_text, o_pill, o_bar, o_hchk = M.text, SB.pill, M.hp_bar, M.hchk

    def text(lay, x, y, s, fg, shadow=None, font="small", outline=None):
        rec.text.append((sys._getframe(1).f_code.co_name, x, y, s, fg, shadow, font))
        return x + twidth(s, font)

    def pill(lay, x, y, label, face, dark):
        rec.pill.append((x, y, label, face, dark))
        return SB.pill_w(label)

    def hp_bar(lay, x, y, mon, w=48):
        rec.bars.append((x, y, w))
        return o_bar(lay, x, y, type("M", (), {"hp": 0, "maxhp": 1}), w)

    M.text, SB.pill, M.hp_bar, M.hchk = text, pill, hp_bar, (lambda *a, **k: None)
    try:
        yield rec
    finally:
        M.text, SB.pill, M.hp_bar, M.hchk = o_text, o_pill, o_bar, o_hchk


def pixels(lay):
    """[y][x] -> rgb or None"""
    px = lay.im.load()
    return [[(px[x, y][:3] if px[x, y][3] else None) for x in range(lay.w)] for y in range(lay.h)]


def panel_masks():
    bp = poly_mask(*M.BOX_PANEL, left=4, right=4, left_dir="<", right_dir=">")
    e = edge_of(bp)
    inner = bp - e
    hole = inner - edge_of(inner)
    return bp, hole


BOX_MASK, HOLE = panel_masks()


def static_render(state):
    """BG1 static art for a cursor state (None, 'party', 'close', 'title'); the hole cut out."""
    ui = B.L()
    B.weave(ui)
    with stubs() as rec:
        M.pc_left(ui, [], None)
        M.pc_header(ui, state, 1, 18)
        M.pc_box(ui, [], {}, None)
    px = pixels(ui)
    for (x, y) in HOLE:
        px[y][x] = None
    return px, rec


def box_render(recess=RECESS):
    ui = B.L()
    with stubs():
        M.pc_box(ui, [], {}, None, recess=recess)
    px = pixels(ui)
    return [[(px[y][x] if (x, y) in HOLE else NAVY) for x in range(W)] for y in range(H)]


DUMMY = dict(folder="mudkip", pal=0, lv=100, hp=1, maxhp=1, name="X", sex="m", marks=set(), types=["water"])


def panel_render(filled, cursor):
    ui = B.L()
    saved = P.PARTY
    P.PARTY = [dict(DUMMY) if filled >> k & 1 else None for k in range(6)]
    try:
        with stubs() as rec:
            M.party_panel(ui, [], cursor)
    finally:
        P.PARTY = saved
    return pixels(ui), rec


# ------------------------------------------------------------------ tiler (palette-index tiles, flips allowed)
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


def cell_colours(px, cx, cy):
    return {px[cy * 8 + y][cx * 8 + x] for y in range(8) for x in range(8)} - {None}


def pick_pal(cols, prefer, where):
    for n in prefer:
        if cols <= set(PAL[n][1:]):
            return n
    raise AssertionError("no palette for %s: %s" % (where, sorted(cols - set(PAL[prefer[0]][1:]))))


def entry(T, px, cx, cy, prefer, where=""):
    """Tilemap entry for cell (cx, cy) of a full-screen pixel grid (tile 0 when empty)."""
    cols = cell_colours(px, cx, cy)
    if not cols:
        return 0
    n = pick_pal(cols, prefer, where or (cx, cy))
    pal = PAL[n]
    t = tuple(0 if px[cy * 8 + y][cx * 8 + x] is None else pal.index(px[cy * 8 + y][cx * 8 + x])
              for y in range(8) for x in range(8))
    return T.add(t) | (BG_SLOT[n] << 12)


def over(top, under):
    return [[top[y][x] if top[y][x] is not None else under[y][x] for x in range(W)] for y in range(H)]


# ------------------------------------------------------------------ layout from the mock
INFO_WIN = (0, 10, 10, 9)               # BG1 art copy, left, top, width, height (tiles): name block, plate, item
TITLE_WIN = (12, 3, 16, 2)              # BG1 art copy, between the chevrons; the text and the pill in rows 3-4
BG1_MAX_TILES = 704                     # charblock 2 + charblock 3 up to BG2's screens (screenblock 27)
PANEL_COL0, PANEL_ROW0, PANEL_COLS, PANEL_ROWS = 10, 5, 20, 15      # x 80-239, y 40-159
BOX_COL0, BOX_ROW0, BOX_COLS, BOX_ROWS = 10, 4, 20, 16              # x 80-239, y 32-159
OWN_NONE, OWN_PARTY, OWN_CLOSE, OWN_TITLE = range(4)
STATES = {OWN_PARTY: "party", OWN_CLOSE: "close", OWN_TITLE: "title"}


def slot_rect(k):
    sx, sy = M.party_slot_xy(k)
    return sx, sy, sx + M.SLOT_W - 1, sy + M.SLOT_H - 1


CANCEL_RECT = (128, M.PARTY_PANEL[3] - 19, 191, M.PARTY_PANEL[3] - 3)


def cell_owner(cx, cy):
    """Party panel cell owner: slot 0-5, 6 = CANCEL, None."""
    x0, y0 = cx * 8, cy * 8
    hits = []
    for k in range(7):
        a, b, cc, d = slot_rect(k) if k < 6 else CANCEL_RECT
        if a <= x0 + 7 and cc >= x0 and b <= y0 + 7 and d >= y0:
            hits.append(k)
    assert len(hits) <= 1, ("cell with two owners", cx, cy, hits)
    return hits[0] if hits else None


def slot_window(k, rec):
    """Window over slot k's Lv + bar (from the recorded Lv text and bar)."""
    (x, y, w) = rec.bars[0]
    t = [r for r in rec.text if r[0] == "party_panel"][0]
    tx, ty = t[1], t[2]
    fb = FONT_BOX[("small", False)]
    x0, y0 = tx, ty + fb[0]
    x1, y1 = max(x + w + 1, tx + twidth("\x01100") - 1), y + 4
    c0, r0, c1, r1 = x0 // 8, y0 // 8, x1 // 8, y1 // 8
    return (c0, r0, c1 - c0 + 1, max(3, r1 - r0 + 1)), (tx, ty, x, y, w)


# ------------------------------------------------------------------ dock pieces
DOCK_W = 240
SHEET_W = 40                              # dock.png width (tiles: 5)
BTN_END = 8                               # end pieces: x 0-7 and 57-64 of a 65 px button
STRIP_END = 16                            # jump strip ends: chevrons inside
JUMP_W = M.JUMP_X1 - M.JUMP_X0 + 1


def dock_pieces():
    """Pieces sheet (dock palette indices): button ends (blue / red x normal / selected) + their middle column,
    the jump strip's ends + column, a swatch spot (recess = index 15, recoloured at runtime)."""
    pieces, y = {}, 0
    rows = []

    def put(name, grid, w, h):
        nonlocal y
        pieces[name] = (0, y, w, h)
        for r in range(h):
            rows.append([(DOCK.index(grid[r][x]) if grid[r][x] is not None else 0) for x in range(w)] + [0] * (SHEET_W - w))
        y += h

    bw = M.BTN_W + 1
    for colour in ("blue", "red"):
        for sel in (False, True):
            ui = B.L()
            B.button(ui, 0, 0, M.BTN_W, M.BTN_H, colour, "", sel, chamfer=4, font="small", who="piece")
            px = pixels(ui)
            mid = [px[r][bw // 2] for r in range(M.BTN_H + 1)]
            for x in range(BTN_END, bw - BTN_END):
                assert [px[r][x] for r in range(M.BTN_H + 1)] == mid, ("button column not uniform", colour, x)
            g = [px[r][0:BTN_END] + [mid[r]] + px[r][bw - BTN_END:bw] for r in range(M.BTN_H + 1)]
            put("BTN_%s_%d" % (colour.upper(), sel), g, 2 * BTN_END + 1, M.BTN_H + 1)
    ui = B.L()
    with stubs():
        M.title_strip(ui, 0, JUMP_W - 1, 0, 1, 18, False, "piece")
    px = pixels(ui)
    mid = [px[r][JUMP_W // 2] for r in range(14)]
    for x in range(STRIP_END, JUMP_W - STRIP_END):
        assert [px[r][x] for r in range(14)] == mid, ("strip column not uniform", x)
    put("STRIP", [px[r][0:STRIP_END] + [mid[r]] + px[r][JUMP_W - STRIP_END:JUMP_W] for r in range(14)],
        2 * STRIP_END + 1, 14)
    ui = B.L()
    M.spot(ui, 0, 0, False, (1, 2, 3), chip=True)
    px = pixels(ui)
    g = [[(None if v is None else (DOCK[15] if v == (1, 2, 3) else v)) for v in row[:M.SPOT]] for row in px[:M.SPOT]]
    put("SPOT", g, M.SPOT, M.SPOT)
    return pieces, rows


# ------------------------------------------------------------------ OBJ
def obj_sheet():
    frames = []
    # RING: the cursor in the box, the gold well's inside (the white well under it has the same ink rim);
    # RING_FLASH: one step lighter. CHIP_RING: a gold ring round a colour swatch (the colour picker).
    lighter = {GOLD_DARK: GOLD, GOLD: GOLD_LIGHT, GOLD_LIGHT: WHITE}
    for flash in (False, True):
        im = Image.new("RGBA", (32, 32), (0, 0, 0, 0))
        ui = B.L(32, 32)
        M.spot(ui, 5, 5, True, RECESS)
        px = pixels(ui)
        for y in range(32):
            for x in range(32):
                if px[y][x] in lighter:
                    im.putpixel((x, y), (lighter[px[y][x]] if flash else px[y][x]) + (255,))
        frames.append(("RING_FLASH" if flash else "RING", im, 32, 32))
    im = Image.new("RGBA", (32, 32), (0, 0, 0, 0))
    ui = B.L(32, 32)
    M.spot(ui, 5, 5, True, RECESS, chip=True)
    px = pixels(ui)
    for y in range(32):
        for x in range(32):
            if px[y][x] in (GOLD, GOLD_DARK):
                im.putpixel((x, y), px[y][x] + (255,))
    frames.append(("CHIP_RING", im, 32, 32))
    sh = Image.new("RGBA", (16, 8), (0, 0, 0, 0))
    for j in range(4):
        for k in range(14):
            if ((k - 6.5) / 7) ** 2 + ((j - 1.5) / 2) ** 2 <= 1:
                sh.putpixel((1 + k, 2 + j), INK + (255,))
    frames.append(("SHADOW", sh, 16, 8))
    hold = Image.open(K.G("party_menu", "hold_icons.png")).convert("RGBA").crop((0, 0, 8, 8))
    frames.append(("HOLD_TAG", hold, 8, 8))
    cols = []
    for _, im, _, _ in frames:
        for p in im.getdata():
            if p[3] and p[:3] not in cols:
                cols.append(p[:3])
    assert len(cols) <= 15, cols
    pal = [BLACK] + cols + [BLACK] * (15 - len(cols))
    tiles, offs = [], {}
    for name, im, w, h in frames:
        offs[name] = len(tiles)
        px = im.load()
        for ty in range(h // 8):
            for tx in range(w // 8):
                tiles.append(tuple(pal.index(px[tx * 8 + x, ty * 8 + y][:3]) if px[tx * 8 + x, ty * 8 + y][3] else 0
                                   for y in range(8) for x in range(8)))
    return tiles, offs, pal


# ------------------------------------------------------------------ writers
def save_tiles(tiles, path, pal, per=16):
    rows = (len(tiles) + per - 1) // per
    im = Image.new("P", (per * 8, rows * 8), 0)
    flat = [v for rgb in pal for v in rgb]
    im.putpalette(flat + [0] * (768 - len(flat)))
    px = im.load()
    for i, t in enumerate(tiles):
        ox, oy = (i % per) * 8, (i // per) * 8
        for j, v in enumerate(t):
            px[ox + j % 8, oy + j // 8] = v
    im.save(path, transparency=0)


def save_indexed(rows, path, pal):
    h, w = len(rows), len(rows[0])
    im = Image.new("P", (w, (h + 7) // 8 * 8), 0)
    flat = [v for rgb in pal for v in rgb]
    im.putpalette(flat + [0] * (768 - len(flat)))
    px = im.load()
    for y, row in enumerate(rows):
        for x, v in enumerate(row):
            px[x, y] = v
    im.save(path, transparency=0)


def c_array(L, decl, rows, fmt="0x%04X"):
    L.append(decl + " = {")
    for row in rows:
        L.append("    {" + ", ".join(fmt % v for v in row) + "},")
    L.append("};")


def rgb555(col):
    r, g, b = col
    return (r >> 3) | ((g >> 3) << 5) | ((b >> 3) << 10)


# ------------------------------------------------------------------ build
def build():
    T = Tiler()
    forced = {}
    for (l, t, w, h) in (INFO_WIN, TITLE_WIN):
        for r in range(t, t + h):
            for cc in range(l, l + w):
                forced[(cc, r)] = ["LEFT"]

    # ---- static art + gold variants
    base, rec0 = static_render(None)
    static_map = [[entry(T, base, cx, cy, forced.get((cx, cy), ["UI", "BTN", "LEFT"])) for cx in range(COLS)]
                  for cy in range(ROWS)]
    gold = []
    for own, st in STATES.items():
        px, _ = static_render(st)
        for cy in range(ROWS):
            for cx in range(COLS):
                same = all(px[cy * 8 + y][cx * 8 + x] == base[cy * 8 + y][cx * 8 + x] for y in range(8) for x in range(8))
                if not same:
                    gold.append((cy, cx, own, entry(T, px, cx, cy, forced.get((cx, cy), ["UI", "BTN", "LEFT"]))))
    for (cy, cx, own, _) in gold:
        if (cx, cy) in forced and own != OWN_TITLE:
            raise AssertionError(("a button's gold art in a text window", cx, cy))

    # ---- party panel: per cell, its owner's states (slide = the panel alone; open = over the static art)
    p_base = [[0] * PANEL_COLS for _ in range(PANEL_ROWS)]
    p_info = [[0] * PANEL_COLS for _ in range(PANEL_ROWS)]
    variants = []
    renders = {}

    def prender(f, cur):
        if (f, cur) not in renders:
            renders[(f, cur)] = panel_render(f, cur)
        return renders[(f, cur)]

    slot_wins, slot_text = [], []
    for k in range(6):
        _, rec = prender(1 << k, 0)
        win, pos = slot_window(k, rec)
        slot_wins.append(win)
        slot_text.append(pos)

    def states(own):
        if own is None:
            return [(0, 0)]
        if own == 6:
            return [(0, 0), (0, 7)]
        return [(0, 0), (0, own + 1), (1 << own, 0), (1 << own, own + 1)]   # empty, empty+cursor, filled, filled+cursor

    for r in range(PANEL_ROWS):
        for cc in range(PANEL_COLS):
            cx, cy = PANEL_COL0 + cc, PANEL_ROW0 + r
            own = cell_owner(cx, cy)
            prefer = ["BTN", "UI"] if own == 6 else ["UI", "BTN"]
            slide, opened = [], []
            for f, cur in states(own):
                px, _ = prender(f, cur)
                slide.append(entry(T, px, cx, cy, prefer, ("panel", cx, cy)))
                opened.append(entry(T, over(px, base), cx, cy, prefer, ("panel open", cx, cy)))
            p_base[r][cc] = len(variants)
            has_open = opened != slide
            variants += slide + (opened if has_open else [])
            p_info[r][cc] = (0 if own is None else own + 1) | (8 if has_open else 0)
    for k, (l, t, w, h) in enumerate(slot_wins):
        for rr in range(t, t + h):
            for cc in range(l, l + w):
                info = p_info[rr - PANEL_ROW0][cc - PANEL_COL0]
                assert info & 7 == k + 1 and not info & 8, ("slot window cell", k, cc, rr, info)
    n_art = len(T.tiles)
    win_tiles = TITLE_WIN[2] * TITLE_WIN[3] + INFO_WIN[2] * INFO_WIN[3]
    assert all((w, h) == slot_wins[0][2:] for (_, _, w, h) in slot_wins)
    box_base = n_art + win_tiles

    # ---- BG2: the box's inside
    TB = Tiler()
    bpx = box_render()
    box_map = []
    for r in range(BOX_ROWS):
        row = []
        for cc in range(BOX_COLS):
            cx, cy = BOX_COL0 + cc, BOX_ROW0 + r
            cols = cell_colours(bpx, cx, cy)
            pal = PAL["BOX_0"]
            t = tuple(pal.index(bpx[cy * 8 + y][cx * 8 + x]) for y in range(8) for x in range(8))
            assert cols <= set(pal[1:9])
            row.append(TB.add(t) + box_base)
        box_map.append(row)
    for k, rec_ in enumerate(M.BOX_RECESS):          # the box colours change the floor only
        alt = box_render(rec_)
        for (x, y) in HOLE:
            a, b = alt[y][x], bpx[y][x]
            assert (a == rec_) == (b == RECESS) and (a == b or b == RECESS), (k, x, y)
    navy_tile = TB.add(tuple([PAL["BOX_0"].index(NAVY)] * 64)) + box_base
    assert box_base + len(TB.tiles) <= BG1_MAX_TILES, (n_art, win_tiles, len(TB.tiles))

    # ---- text positions (recorded)
    rec_static = rec0
    title_rec = [t for t in rec_static.text if t[0] == "title_strip"][0]
    pill_rec = rec_static.pill[0]
    pieces, dock_rows = dock_pieces()
    return dict(T=T, box_base=box_base, static_map=static_map, gold=gold, p_base=p_base, p_info=p_info, variants=variants,
                n_art=n_art, win_tiles=win_tiles, slot_wins=slot_wins, slot_text=slot_text, TB=TB, box_map=box_map,
                navy_tile=navy_tile, title_rec=title_rec, pill_rec=pill_rec, pieces=pieces, dock_rows=dock_rows,
                base=base)


def left_layout():
    """Positions the C code prints the left column at (pc_left with a mon)."""
    m = dict(P.BOX1[7])
    ui = B.L()
    icons = []
    with stubs() as rec:
        M.pc_left(ui, icons, m)
    name = [t for t in rec.text if t[3] == m["name"]][0]
    lv = [t for t in rec.text if t[3].startswith("\x01")][0]
    item = [t for t in rec.text if t[3] == m["item"]][0]
    types = [xy for im, xy in icons if im.size == (32, 16)]
    hold = [xy for im, xy in icons if im.size == (8, 8)][0]
    t = M.caps_y(M.DOCK_IN[0], M.DOCK_IN[1])
    return dict(name=name, lv=lv, item=item, types=types, hold=hold)


def main(check_dir=None):
    os.makedirs(OUT, exist_ok=True)
    d = build()
    T, TB = d["T"], d["TB"]
    lay = left_layout()

    save_tiles(T.tiles, os.path.join(OUT, "bg1.png"), UI)
    save_tiles(TB.tiles, os.path.join(OUT, "box.png"), PAL["BOX_0"])
    save_indexed(d["dock_rows"], os.path.join(OUT, "dock.png"), DOCK)
    write_jasc(os.path.join(OUT, "bg.pal"), [col for _, p in PALS for col in p])
    otiles, ooffs, opal = obj_sheet()
    save_tiles(otiles, os.path.join(OUT, "obj.png"), opal)

    L = []
    a = L.append
    a("// GENERATED by dev_scripts/orchid_ui/export_pc_bw2.py - do not edit by hand.")
    a("// U1e: the PC boxes in the BW2 look (mockup: dev_scripts/orchid_ui/mock_pcdex_bw2.py).")
    a("#ifndef GUARD_DATA_POKEMON_STORAGE_BW2_H")
    a("#define GUARD_DATA_POKEMON_STORAGE_BW2_H")
    a("")
    a("// ---- palettes in bg.pal (16 colours each); OPC_BG_* = the BG palette slot each loads into")
    for i, (n, _) in enumerate(PALS):
        a("#define OPC_PAL_%-14s %d" % (n, i))
    a("#define OPC_PAL_COUNT          %d" % len(PALS))
    a("#define OPC_BOX_COLOURS        %d" % len(M.BOX_RECESS))
    for n, v in BG_SLOT.items():
        a("#define OPC_BG_%-15s %d" % (n, v))
    a("// left palette roles (BG1 info and title windows)")
    for i, n in enumerate(LEFT_ROLES[1:], 1):
        a("#define OPC_C_%-16s %d" % (n, i))
    a("// text palette roles (BG0 party slot windows)")
    for i, n in enumerate(TEXT_ROLES[1:], 1):
        a("#define OPC_T_%-16s %d" % (n, i))
    a("// dock palette roles (BG0 dock)")
    for i, n in enumerate(DOCK_ROLES[1:], 1):
        a("#define OPC_D_%-16s %d" % (n, i))
    a("#define OPC_D_SWATCH           10   // + colour, in the DOCK_COLOUR palette")
    a("#define OPC_D_RECESS_KEY       15   // the swatch piece's recess pixels")
    a("")
    a("// ---- BG1 + BG2 (both charblock 2): BG1 art tiles, the info and title windows, then BG2's tiles")
    a("#define OPC_BG1_ART_TILES      %d" % d["n_art"])
    a("#define OPC_BG1_WIN_TILES      %d" % d["win_tiles"])
    for nm, w in (("INFO", INFO_WIN), ("TITLE", TITLE_WIN)):
        a("#define OPC_%s_WIN_LEFT %s%d" % (nm, " " * (6 - len(nm)), w[0]))
        a("#define OPC_%s_WIN_TOP  %s%d" % (nm, " " * (6 - len(nm)), w[1]))
        a("#define OPC_%s_WIN_W    %s%d" % (nm, " " * (6 - len(nm)), w[2]))
        a("#define OPC_%s_WIN_H    %s%d" % (nm, " " * (6 - len(nm)), w[3]))
    sw = d["slot_wins"]
    a("#define OPC_SLOT_WIN_W         %d" % sw[0][2])
    a("#define OPC_SLOT_WIN_H         %d" % sw[0][3])
    cols = sorted({w[0] for w in sw})
    rows = sorted({w[1] for w in sw})
    assert len(cols) == 2 and len(rows) == 3 and rows[2] - rows[1] == rows[1] - rows[0]
    assert all(w[:2] == (cols[k % 2], rows[k // 2]) for k, w in enumerate(sw))
    a("#define OPC_SLOT_WIN_COL0      %d   // slots 0, 2, 4 (tiles, panel open)" % cols[0])
    a("#define OPC_SLOT_WIN_COL1      %d   // slots 1, 3, 5" % cols[1])
    a("#define OPC_SLOT_WIN_ROW0      %d" % rows[0])
    a("#define OPC_SLOT_WIN_DROW      %d" % (rows[1] - rows[0]))
    a("enum {OPC_OWN_NONE, OPC_OWN_PARTY, OPC_OWN_CLOSE, OPC_OWN_TITLE};")
    c_array(L, "static const u16 sOPcStaticMap[%d][%d]" % (ROWS, COLS), d["static_map"])
    a("// gold cursor cells: row, column, owner, entry")
    a("#define OPC_GOLD_CELLS         %d" % len(d["gold"]))
    a("static const struct {u8 row, col, owner; u16 entry;} sOPcGoldCells[OPC_GOLD_CELLS] = {")
    for (cy, cx, own, e) in d["gold"]:
        a("    {%d, %d, %d, 0x%04X}," % (cy, cx, own, e))
    a("};")
    a("")
    a("// ---- party panel: tile columns %d..%d, rows %d..%d when open; slides in by whole rows" % (
        PANEL_COL0, PANEL_COL0 + PANEL_COLS - 1, PANEL_ROW0, PANEL_ROW0 + PANEL_ROWS - 1))
    a("// info = owner + 1 (1-6 slot, 7 CANCEL, 0 none) | 8 when the open panel has its own cells (over the frame).")
    a("// entry = sOPcPanelVariants[base + (open && (info & 8) ? states : 0) + state]; states: none 1, CANCEL 2")
    a("// (normal, cursor), slot 4 (empty, empty + cursor, filled, filled + cursor).")
    a("#define OPC_PANEL_COL0         %d" % PANEL_COL0)
    a("#define OPC_PANEL_ROW0         %d" % PANEL_ROW0)
    a("#define OPC_PANEL_COLS         %d" % PANEL_COLS)
    a("#define OPC_PANEL_ROWS         %d" % PANEL_ROWS)
    a("#define OPC_PANEL_SLIDE        %d" % (ROWS - PANEL_ROW0))
    c_array(L, "static const u16 sOPcPanelBase[%d][%d]" % (PANEL_ROWS, PANEL_COLS), d["p_base"], "%d")
    c_array(L, "static const u8 sOPcPanelInfo[%d][%d]" % (PANEL_ROWS, PANEL_COLS), d["p_info"], "%d")
    v = d["variants"]
    a("static const u16 sOPcPanelVariants[%d] = {" % len(v))
    for i in range(0, len(v), 16):
        a("    " + ", ".join("0x%04X" % x for x in v[i:i + 16]) + ",")
    a("};")
    a("")
    a("// ---- BG2 (charblock 2, after BG1's tiles): the box's inside, %d x %d tiles from column %d, row %d" % (BOX_COLS, BOX_ROWS, BOX_COL0, BOX_ROW0))
    a("#define OPC_BOX_TILES          %d" % len(TB.tiles))
    a("#define OPC_BOX_TILE_BASE      %d   // sOPcBoxMap entries include it" % d["box_base"])
    a("#define OPC_BOX_NAVY_TILE      %d" % d["navy_tile"])
    a("#define OPC_BOX_COL0           %d" % BOX_COL0)
    a("#define OPC_BOX_ROW0           %d" % BOX_ROW0)
    a("#define OPC_BOX_COLS           %d" % BOX_COLS)
    a("#define OPC_BOX_ROWS           %d" % BOX_ROWS)
    c_array(L, "static const u16 sOPcBoxMap[%d][%d]" % (BOX_ROWS, BOX_COLS), d["box_map"])
    a("")
    a("// ---- OBJ sheet obj.png (tile offsets, 1D mapping)")
    for n, o in ooffs.items():
        a("#define OPC_OBJ_%-14s %d" % (n, o))
    a("#define OPC_OBJ_TILES          %d" % len(otiles))
    a("")
    a("// ---- dock pieces in dock.png (left-aligned, one under another): their top rows")
    a("#define OPC_DOCK_SHEET_W       %d" % SHEET_W)
    a("#define OPC_DOCK_SHEET_H       %d" % ((len(d["dock_rows"]) + 7) // 8 * 8))
    for n, (x, y, w, h) in d["pieces"].items():
        a("#define OPC_DP_%-14s %d   // %d x %d" % (n + "_Y", y, w, h))
    a("#define OPC_DP_BTN_END         %d   // end pieces' width; the column after them repeats" % BTN_END)
    a("#define OPC_DP_STRIP_END       %d" % STRIP_END)
    a("")
    # ---- geometry
    name, lv, item = lay["name"], lay["lv"], lay["item"]
    fb = FONT_BOX
    tt = d["title_rec"]
    pr = d["pill_rec"]
    tx, ty, bx, by, bw = d["slot_text"][0]
    sx0, sy0 = M.party_slot_xy(0)
    sx1, sy1 = M.party_slot_xy(3)
    hp = sum(1 for _ in [0])
    consts = dict(
        GRID_X=M.GRID_X, GRID_Y=M.GRID_Y, PITCH_X=M.PITCH_X, PITCH_Y=M.PITCH_Y, SPOT=M.SPOT,
        # slot centre = the ring sprite's centre = spot top-left + (11, 11); the mock's icon top-left is
        # spot + (-5, -7), so the icon's centre is the slot centre + (0, -2); the lift shadow's centre + (0, 6)
        SLOT_X0=M.GRID_X + 11, SLOT_Y0=M.GRID_Y + 11, ICON_DY=-2, SHADOW_DY=6,
        LIFT=14, LIFT_FRAMES=8, FLASH_FRAMES=4, BOB_PERIOD=16,
        DAIS_X0=3, DAIS_X1=72, DAIS_Y0=3, DAIS_Y1=78,
        NAME_X=name[1], NAME_Y=name[2], NAME_W=78 - 11 - name[1] - 2,
        LV_X=lv[1], LV_Y=lv[2], MARK_GAP=5, MARK_PITCH=7,
        MARK_Y=M.centre_y(82 + 14, 82 + 24, 0, 4),
        TYPE_X=lay["types"][0][0], TYPE_PITCH=34, TYPE_Y=lay["types"][0][1],
        HOLD_X=lay["hold"][0], HOLD_Y=lay["hold"][1],
        ITEM_X=item[1], ITEM_Y=item[2], ITEM_X1=78 - 4 - 2,
        TITLE_X0=82, TITLE_X1=237, TITLE_Y0=21, TITLE_TEXT_Y=tt[2], PILL_RIGHT=pr[0] + SB.pill_w(pr[2]), PILL_Y=pr[1],
        PSLOT_X0=sx0, PSLOT_Y0=sy0, PSLOT_DX=sx1 - sx0, PSLOT_DY=M.SLOT_H + M.SLOT_GY, PSLOT_CAP=M.SLOT_CAP,
        PSLOT_H=M.SLOT_H,
        PICON_DX=19, PICON_DY=15,                 # party "slot centre" (cursor) = slot + this; icon centre + (0, -2)
        PLV_DX=tx - sx0, PLV_DY=ty - sy0, PBAR_DX=bx - sx0, PBAR_DY=by - sy0, PBAR_W=bw,
        PCANCEL_X=(CANCEL_RECT[0] + CANCEL_RECT[2] + 1) // 2, PCANCEL_Y=(CANCEL_RECT[1] + CANCEL_RECT[3] + 1) // 2,
        HOLD_TAG_DX=6, HOLD_TAG_DY=6,             # MOVE ITEMS hold tag centre = slot centre + this
        BOX_SLIDE_TILES=24,
        DOCK_Y=M.DOCK_Y, DOCK_IN_Y0=M.DOCK_IN[0], DOCK_IN_Y1=M.DOCK_IN[1],
        BTN_W=M.BTN_W, BTN_H=M.BTN_H, BTN_DX=M.BTN_DX, BTN_DY=M.BTN_DY,
        MSG_X0=M.MSG_X0, MSG_X1_MENU=M.MSG_X1_MENU, MSG_X1_YESNO=M.MSG_X1_YESNO, MSG_X1_FULL=M.MSG_X1_FULL,
        BTN_X_MENU=M.BTN_X_MENU, BTN_X_YESNO=M.BTN_X_YESNO, JUMP_X0=M.JUMP_X0, JUMP_X1=M.JUMP_X1,
        SWATCH_X0=M.swatch_xy(0)[0], SWATCH_Y0=M.swatch_xy(0)[1], SWATCH_COLS=M.SWATCH_COLS,
        CAPS_SMALL=fb[("small", False)][0], CAPS_SMALL_OUTLINE=fb[("small", True)][0],
        CAPS_NORMAL=fb[("normal", False)][0], DESC_NORMAL=fb[("normal", False)][2],
        CAPS_SMALL_H=fb[("small", False)][1] - fb[("small", False)][0] + 1,
        CAPS_SMALL_OUTLINE_H=fb[("small", True)][1] - fb[("small", True)][0] + 1,
    )
    for k, val in consts.items():
        a("#define OPC_%-20s %d" % (k, val))
    a("")
    ease = lambda t: 1 - (1 - t) ** 2  # noqa: E731
    up = [int(round(14 * ease(t / 8))) for t in range(1, 9)]
    down = [int(round(14 * (1 - ease(t / 8)))) for t in range(8)]
    a("static const u8 sOPcLiftUp[OPC_LIFT_FRAMES] = {%s};" % ", ".join(map(str, up)))
    a("static const u8 sOPcLiftDown[OPC_LIFT_FRAMES] = {%s};" % ", ".join(map(str, down)))
    a("")
    a("// ---- 5x5 marking glyphs (circle, square, triangle, heart), bit 4 = left")
    a("static const u8 sOPcMarks[4][5] = {%s};" % ", ".join(
        "{" + ", ".join("0x%02X" % sum(1 << (4 - i) for i, ch in enumerate(r) if ch == "X") for r in g) + "}"
        for g in M.MARK_GLYPHS))
    a("// ---- the pill font (3x5; '1' etc. 3 wide, bit 2 = left): digits then '/'")
    a("static const u8 sOPcMini[11][5] = {%s};" % ", ".join(
        "{" + ", ".join("0x%02X" % sum(1 << (2 - i) for i, ch in enumerate(r) if ch == "X") for r in B.MINI[ch]) + "}"
        for ch in "0123456789/"))
    a("// ---- the title chevron (4x7, bit 3 = left), pointing left")
    a("static const u8 sOPcChevron[7] = {%s};" % ", ".join(
        "0x%02X" % sum(1 << (3 - i) for i, ch in enumerate(r) if ch == "X") for r in B.CHEVRON))
    a("static const u16 sOPcBoxRecess[OPC_BOX_COLOURS] = {%s};" % ", ".join("0x%04X" % rgb555(x) for x in M.BOX_RECESS))
    a("")
    a("#endif // GUARD_DATA_POKEMON_STORAGE_BW2_H")
    with open(HEADER, "w") as f:
        f.write("\n".join(L) + "\n")
    print("BG1 art tiles %d (+%d window tiles), gold cells %d, panel variants %d, box tiles %d, obj tiles %d, dock rows %d"
          % (d["n_art"], d["win_tiles"], len(d["gold"]), len(d["variants"]), len(TB.tiles), len(otiles),
             len(d["dock_rows"])))
    if check_dir:
        check(d, check_dir)


# ------------------------------------------------------------------ check: rebuild frames from the exported data
def decode(T, e):
    t = T.tiles[e & 0x3FF]
    hf, vf = e >> 10 & 1, e >> 11 & 1
    return [[t[(7 - y if vf else y) * 8 + (7 - x if hf else x)] for x in range(8)] for y in range(8)]


def paint(dst, T, e, cx, cy, pals):
    if (e & 0x3FF) == 0:
        return
    pal = pals[e >> 12]
    g = decode(T, e)
    for y in range(8):
        for x in range(8):
            if g[y][x]:
                dst[cy * 8 + y][cx * 8 + x] = pal[g[y][x]]


def check(d, out):
    os.makedirs(out, exist_ok=True)
    slotpal = {BG_SLOT[n]: PAL[n] for n in ("UI", "BTN", "LEFT")}
    fails = 0

    def compare(name, mine, ref):
        nonlocal fails
        bad = [(x, y) for y in range(H) for x in range(W) if mine[y][x] != ref[y][x]]
        im = Image.new("RGB", (W, H))
        im.putdata([mine[y][x] or (255, 0, 255) for y in range(H) for x in range(W)])
        im.save(os.path.join(out, name + ".png"))
        print("  %-22s %s" % (name, "PASS" if not bad else "FAIL %d px, first %s" % (len(bad), bad[:4])))
        fails += bool(bad)

    def bg1(gold_owner=None, panel=None):
        g = [[None] * W for _ in range(H)]
        for cy in range(ROWS):
            for cx in range(COLS):
                paint(g, d["T"], d["static_map"][cy][cx], cx, cy, slotpal)
        for (cy, cx, own, e) in d["gold"]:
            if own == gold_owner:
                for y in range(8):
                    for x in range(8):
                        g[cy * 8 + y][cx * 8 + x] = None
                paint(g, d["T"], e, cx, cy, slotpal)
        if panel is not None:
            filled, cur = panel
            for r in range(PANEL_ROWS):
                for cc in range(PANEL_COLS):
                    info = d["p_info"][r][cc]
                    own = (info & 7) - 1
                    if own < 0:
                        st, n = 0, 1
                    elif own == 6:
                        st, n = int(cur == 7), 2
                    else:
                        st, n = (2 if filled >> own & 1 else 0) + int(cur == own + 1), 4
                    e = d["variants"][d["p_base"][r][cc] + (n if info & 8 else 0) + st]
                    cx, cy = PANEL_COL0 + cc, PANEL_ROW0 + r
                    for y in range(8):
                        for x in range(8):
                            g[cy * 8 + y][cx * 8 + x] = None
                    paint(g, d["T"], e, cx, cy, slotpal)
        bpal = {0: PAL["BOX_0"]}
        for cy in range(ROWS):
            for cx in range(COLS):
                if cx < BOX_COL0 or cy < BOX_ROW0:
                    continue
                e = d["box_map"][cy - BOX_ROW0][cx - BOX_COL0] - d["box_base"]
                gg = decode(d["TB"], e)
                for y in range(8):
                    for x in range(8):
                        if g[cy * 8 + y][cx * 8 + x] is None and gg[y][x]:
                            g[cy * 8 + y][cx * 8 + x] = bpal[0][gg[y][x]]
        return g

    def ref(state=None, panel=None):
        ui = B.L()
        B.weave(ui)
        with stubs():
            M.pc_left(ui, [], None)
            M.pc_header(ui, state, 1, 18)
            M.pc_box(ui, [], {}, None)
        px = pixels(ui)
        if panel is not None:
            pp, _ = panel_render(*panel)
            px = over(pp, px)
        return px

    print("check: frames rebuilt from the exported tiles vs the mock (runtime parts stubbed in both)")
    compare("static", bg1(), ref())
    for own, st in STATES.items():
        compare("gold_" + st, bg1(own), ref(st))
    for f, cur in ((0b011111, 3), (0b111111, 7), (0, 1), (0b000101, 0), (0b111111, 6)):
        compare("panel_%02x_%d" % (f, cur), bg1(None, (f, cur)), ref(None, (f, cur)))
    print("check:", "all PASS" if not fails else "%d FAIL" % fails)
    return fails


if __name__ == "__main__":
    if len(sys.argv) > 2 and sys.argv[1] == "--check":
        main(sys.argv[2])
    else:
        main()
