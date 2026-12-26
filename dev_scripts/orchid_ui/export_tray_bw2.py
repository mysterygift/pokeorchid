"""
U1b: export the approved battle tray in the BW2 language (look V3, menu A, message box T2) to game assets.
Replaces round 3's export_battle.py (tray, menus, lineups).

Writes (repo root):
  graphics/battle_interface/orchid_tray.png / .bin / .pal   BG0 static tiles, the 32x64 tilemap (pages 0 message,
                                                            1 action, 2 moves) and BG palette 0
  graphics/battle_interface/orchid_tray_ext.pal             BG palettes 10..15 (buttons, selected move strip)
  graphics/battle_interface/orchid_tray_pool.png            tile pool for the windows that change (buttons, YES/NO,
                                                            move strips, Move Info, level-up grid), 4bpp, no dedupe
                                                            of flips; each window lists its cells as
                                                            pool index | palette << 12
  graphics/battle_interface/orchid_lineup_bars.png / orchid_lineup_balls.png   party lineups (one palette)
  src/data/battle_orchid_ui.h                               generated layout constants

The game fills its text windows with solid white and starts two lines at the window's top row, so the T2 box is
drawn in its build geometry (mock_msgbox_bw2.T2_BUILD). Every element is rendered with the mockup's own drawing
code and the packed tiles are rebuilt and compared pixel for pixel with it.

usage: export_tray_bw2.py [--check OUT_DIR]
"""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mock_battle_bw2 as M  # noqa: E402
import mock_msgbox_bw2 as T  # noqa: E402
from mock_battle_bw2 import (L, W, H, INK, WHITE, PANEL, SHADE, DARK, NAVY, NAVY_DARK, NAVY_LIGHT, GOLD,  # noqa: E402
                             GOLD_DARK, GOLD_LIGHT, INK_SOFT, TRAY, TRAY_IN, ACT_ROWS, MOVE_H, BTN, poly_mask,
                             fill, edge_of, centre_y, caps_y, caps_rows, digits_y, twidth, text, grab, chk, apart,
                             FONT_BOX, DIGIT_BOX, c)
import kit_ext as K  # noqa: E402
from kit import write_jasc  # noqa: E402
from PIL import Image  # noqa: E402

T.LOOK = "T2"
T.BUILD = True
ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
P = lambda *p: os.path.join(ROOT, *p)  # noqa: E731
GI = P("graphics", "battle_interface")

# ------------------------------------------------------------------ palettes
PP_Y, PP_O, PP_R = c(200, 152, 0), c(248, 128, 0), c(232, 24, 0)
# BG palette 0. INK appears three times: plain ink (text, the tray rule, box outlines), the move strips' outline
# (gold when the strip is selected) and the upper strips' bottom outline row, which shares tile row 17 with the
# lower strips (gold only when that upper strip is selected).
PAL0 = [(0, 0, 0), INK, INK, INK, WHITE, PANEL, SHADE, NAVY, NAVY_DARK, NAVY_LIGHT, GOLD, GOLD_DARK, INK_SOFT,
        PP_Y, PP_O, PP_R]
I_INK, I_OUTLINE, I_OUTLINE_A, I_WHITE, I_PANEL, I_SHADE, I_NAVY = 1, 2, 3, 4, 5, 6, 7
I_GOLD, I_GOLD_DARK, I_INK_SOFT, I_PP_Y, I_PP_O, I_PP_R = 10, 11, 12, 13, 14, 15
PAL_SEL = list(PAL0)
PAL_SEL[I_WHITE], PAL_SEL[I_PANEL], PAL_SEL[I_SHADE], PAL_SEL[I_OUTLINE] = GOLD_LIGHT, GOLD, GOLD, GOLD_DARK
PAL_UPSEL = list(PAL0)
PAL_UPSEL[I_OUTLINE_A] = GOLD_DARK
# BG palettes 8..11 hold each battler's colours (BattleLoadMonSpriteGfx), 6 the link VS frame,
# 15 the Battle Arena judge and debug menu; 7 is the Pokédude box, which only FRLG builds show
SEL_PAL, UPSEL_PAL = 12, 13
BTN_SLOTS = [7, 14]              # palettes the button solver may use
EXT_SLOTS = sorted(BTN_SLOTS + [SEL_PAL, UPSEL_PAL])   # orchid_tray_ext.pal, one palette per slot

# BG0 tiles 0x10..0x2F stay free: LoadBattleMenuWindowGfx puts the user's window frame at 0x12 and 0x22
TRAY_HOLE = (0x10, 0x30)

# ------------------------------------------------------------------ geometry
COLS, ROWS = 30, 20
MSG_ROWS = (15, 18)              # the text windows' tile rows (y 120..151)
STRIPS = [(2, 118, TRAY_IN), (121, 237, TRAY_IN), (2, 118, TRAY_IN + MOVE_H + 1), (121, 237, TRAY_IN + MOVE_H + 1)]
STRIP_SEAM = 41                  # cap width (mock move_strip: seam = x0 + 41)
HINT_Y = TRAY - 14
MI_TAB = (-1, 106, TRAY - 19, TRAY - 2)
LV = dict(x0=100, x1=237, y0=39, row=T.LV_ROW)
LV["y1"] = LV["y0"] + 1 + 1 + 3 * LV["row"] + 1
ARROW_FRAMES = [None, (GOLD, GOLD_DARK), (GOLD_DARK, GOLD_DARK)]


def snapshot(lay):
    """RGBA layer -> {(x, y): colour} of opaque pixels."""
    px = lay.im.load()
    return {(x, y): px[x, y][:3] for y in range(lay.h) for x in range(lay.w) if px[x, y][3]}


# ------------------------------------------------------------------ art (text-free; labels that never change are baked)
def tray_layer():
    lay = L()
    M.tray(lay)
    return lay


def box(lay, x0, x1, more=None):
    """T2 box in its build geometry, no text; more = arrow colours or None."""
    T.msg_box(lay, x0, x1, TRAY_IN + 1, H - 2, [], "tray box")
    if more:
        g = T.T2_BUILD
        whole = poly_mask(x0, x1, g["top"], H - 2, right=6, right_dir="/")
        lower = {p for p in whole if p[1] >= g["seam"]}
        inner = lower - edge_of(lower)
        xs = [x for (x, y) in inner]
        ah = g["arrow_h"]
        aw = len(T.ARROWS[ah][0])
        ay = centre_y(g["seam"] + 1, H - 3, 0, ah - 1)
        with grab() as pa:
            T.arrow(lay, max(xs) - 6 - aw + 1, ay, more[0], more[1], ah)
        chk("tray arrow in rail", lower, pa)


def page0(more=None):
    lay = tray_layer()
    box(lay, 2, 237, more)
    return lay


def page1_base():
    lay = tray_layer()
    box(lay, 2, 113)
    return lay


ACTION_ROW = [(118, 151, "BAG", "yellow", 1), (153, 186, "RUN", "blue", 3), (188, 237, "POKéMON", "green", 2)]


def action(cursor):
    lay = page1_base()
    M.button(lay, 118, ACT_ROWS[0], 237, ACT_ROWS[1], "red", "FIGHT", cursor == 0, who="A FIGHT")
    for a, b, lab, col, idx in ACTION_ROW:
        M.button(lay, a, ACT_ROWS[2], b, ACT_ROWS[3], col, lab, cursor == idx, chamfer=4, font="small", who="A " + lab)
    return lay


SAFARI = [("BALL", "red"), ("POKéBLOCK", "yellow"), ("GO NEAR", "green"), ("RUN", "blue")]
SAFARI_CELLS = [(118, 176, 0), (178, 237, 0), (118, 176, 1), (178, 237, 1)]


def safari(cursor):
    lay = page1_base()
    for i, (lab, col) in enumerate(SAFARI):
        x0, x1, r = SAFARI_CELLS[i]
        M.button(lay, x0, ACT_ROWS[r * 2], x1, ACT_ROWS[r * 2 + 1], col, lab, cursor == i,
                 font="small" if lab == "POKéBLOCK" else "normal", who="safari " + lab)
    return lay


def yesno(cursor):
    lay = tray_layer()
    box(lay, 2, 175)
    M.button(lay, 180, ACT_ROWS[0], 237, ACT_ROWS[1], "green", "YES", cursor == 0, who="dock YES")
    M.button(lay, 180, ACT_ROWS[2], 237, ACT_ROWS[3], "red", "NO", cursor == 1, who="dock NO")
    return lay


def strip_masks(x0, x1, y0):
    y1 = y0 + MOVE_H - 1
    m = poly_mask(x0, x1, y0, y1, left=5, right=5, left_dir="<", right_dir=">")
    cap = {p for p in m if p[0] <= x0 + STRIP_SEAM}
    return m, cap


def strip(lay, x0, x1, y0, selected):
    """mock move_strip without the name, PP or type icon."""
    m, cap = strip_masks(x0, x1, y0)
    face, sh, ink = (GOLD_LIGHT, GOLD, GOLD_DARK) if selected else (WHITE, PANEL, INK)
    fill(lay, m, face, ink, GOLD_LIGHT if selected else WHITE, sh)
    fill(lay, cap, NAVY, ink, NAVY_LIGHT, NAVY_DARK)
    return m


def hints(lay):
    m = M.hint_tab(lay, 1, HINT_Y, "B", "BACK", who="B BACK")
    M.hint_tab(lay, max(p[0] for p in m) + 3, HINT_Y, "L", "INFO", who="L INFO")


def page2(sel=-1, with_hints=True):
    lay = tray_layer()
    if with_hints:
        hints(lay)
    for i, (x0, x1, y0) in enumerate(STRIPS):
        strip(lay, x0, x1, y0, i == sel)
    return lay


def strip_override(x0, x1, y0, upper):
    """PAL0 index overrides for one strip: its outline -> OUTLINE (or OUTLINE_A on an upper strip's bottom row)."""
    m, cap = strip_masks(x0, x1, y0)
    ov = {}
    for p in edge_of(m) | edge_of(cap):
        ov[p] = I_OUTLINE_A if (upper and p[1] == y0 + MOVE_H - 1) else I_OUTLINE
    return ov


def mi_tab(lay):
    """Move Info header tab (navy cap for the type icon, white face for the name): mock move_info_panel."""
    x0, x1, y0, y1 = MI_TAB
    tab = poly_mask(x0, x1, y0, y1, right=5, right_dir=">")
    fill(lay, tab, WHITE, INK, WHITE, PANEL, open_edges="l")
    cap = {p for p in tab if p[0] <= 37}
    fill(lay, cap, NAVY, INK, NAVY_LIGHT, NAVY_DARK, open_edges="l")
    return tab, cap


MI_LAB = (26, 68)                 # POWER / ACC. caps


def mi_panel(lay):
    tray_m = poly_mask(2, 237, TRAY_IN + 1, H - 2)
    fill(lay, tray_m, WHITE, INK, WHITE, PANEL)
    it, ib = TRAY_IN + 2, H - 3
    lab_y0 = centre_y(it, ib, 0, 13 + 2 + 13 - 1)
    labs = []
    for k, lab in enumerate(("POWER", "ACC.")):
        y = lab_y0 + k * 15
        lab_m = poly_mask(MI_LAB[0], MI_LAB[1], y, y + 12, right=4, right_dir=">")
        fill(lay, lab_m, NAVY, INK, NAVY_LIGHT, NAVY_DARK)
        lty = caps_y(y + 1, y + 11)
        with grab() as pt:
            text(lay, M.centred_x(lab, lab_m, lty), lty, lab, WHITE, INK)
        chk("move info: label " + lab, lab_m, pt, caps_rows(lty))
        labs.append((lty, lab_m))
    return tray_m, labs


def page2_mi():
    lay = tray_layer()
    mi_tab(lay)
    mi_panel(lay)
    return lay


def levelup(lay):
    """Level-up grid: labels baked, the values are printed by the game."""
    x0, x1, y0, y1 = LV["x0"], LV["x1"], LV["y0"], LV["y1"]
    m = poly_mask(x0, x1, y0, y1, left=6, left_dir="\\")
    fill(lay, m, WHITE, INK, WHITE, PANEL)
    inner = m - edge_of(m)
    ix0 = min(x for (x, y) in inner if y == y0 + 2 + LV["row"])
    col_w = (x1 - 1 - ix0) // 2
    cells = []
    for i, (name, _) in enumerate(T.STATS):
        cc, r = i // 3, i % 3
        top = y0 + 2 + r * LV["row"]
        cx0 = ix0 + cc * col_w
        yl = caps_y(top, top + LV["row"] - 1, "small")
        with grab() as pl:
            text(lay, cx0 + 6, yl, name, NAVY, None, font="small")
        chk("level-up %s label" % name, m, pl, (top, top + LV["row"] - 1), centre=False)
        cells.append(dict(right=cx0 + col_w - 6, top=top, label=pl))
    return m, cells


# ------------------------------------------------------------------ packing
class Packer:
    def __init__(self):
        self.static = [tuple([0] * 64)]
        self.static_ix = {self.static[0]: 0}
        self.pool = []
        self.pool_ix = {}

    @staticmethod
    def cell(snap, cx, cy, pal, override=None):
        out = []
        for y in range(cy * 8, cy * 8 + 8):
            for x in range(cx * 8, cx * 8 + 8):
                col = snap.get((x, y))
                if col is None:
                    out.append(0)
                elif override and (x, y) in override and pal[override[(x, y)]] == col:
                    out.append(override[(x, y)])
                else:
                    try:
                        out.append(pal.index(col, 1))
                    except ValueError:
                        return None
        return tuple(out)

    def add_static(self, t):
        if t not in self.static_ix:
            if len(self.static) == TRAY_HOLE[0]:
                self.static += [None] * (TRAY_HOLE[1] - TRAY_HOLE[0])
            self.static_ix[t] = len(self.static)
            self.static.append(t)
        return self.static_ix[t]

    def add_pool(self, t):
        if t not in self.pool_ix:
            self.pool_ix[t] = len(self.pool)
            self.pool.append(t)
        return self.pool_ix[t]


def colour_sets(snap, rect):
    x, y, w, h = rect
    out = {}
    for cy in range(y, y + h):
        for cx in range(x, x + w):
            s = {snap[(px, py)] for py in range(cy * 8, cy * 8 + 8) for px in range(cx * 8, cx * 8 + 8) if (px, py) in snap}
            out[(cx, cy)] = frozenset(s)
    return out


def solve_button_palettes(sets, slots):
    """Bin the colour sets that palette 0 can't show into at most len(slots) palettes of 15 colours."""
    need = sorted({s for s in sets if not s <= set(PAL0)}, key=lambda s: (-len(s), sorted(s)))
    import itertools
    import random
    for attempt in range(400):
        order = list(need)
        if attempt:
            random.Random(attempt).shuffle(order)
        pals = []
        ok = True
        for s in order:
            if any(s <= p for p in pals):
                continue
            best = None
            for i, p in enumerate(pals):
                u = p | s
                if len(u) <= 15 and (best is None or len(u) - len(p) < best[0]):
                    best = (len(u) - len(p), i)
            if best:
                pals[best[1]] = pals[best[1]] | s
            elif len(pals) < len(slots):
                pals.append(set(s))
            else:
                ok = False
                break
        if ok:
            return [sorted(p) for p in pals]
    raise SystemExit("button palettes: no packing into %d palettes" % len(slots))


def pack_window(pk, snap, rect, pals, override=None):
    """Window cells -> [pool index | palette << 12]; pals = [(bg palette number, colours)]."""
    x, y, w, h = rect
    out = []
    for cy in range(y, y + h):
        for cx in range(x, x + w):
            for num, pal in pals:
                t = Packer.cell(snap, cx, cy, pal, override)
                if t is not None:
                    out.append(pk.add_pool(t) | (num << 12))
                    break
            else:
                raise SystemExit("window cell %d,%d: no palette fits" % (cx, cy))
    return out


def pack_static(pk, snap, rect, page_row=0, override=None):
    x, y, w, h = rect
    out = []
    for cy in range(y, y + h):
        for cx in range(x, x + w):
            t = Packer.cell(snap, cx, cy, PAL0, override)
            if t is None:
                raise SystemExit("static cell %d,%d (page row %d): not in palette 0" % (cx, cy, page_row))
            out.append(pk.add_static(t))
    return out


# ------------------------------------------------------------------ rebuild + compare
def render(tiles_of, entries, rect, pal_of, canvas):
    x, y, w, h = rect
    for i, e in enumerate(entries):
        cx, cy = x + i % w, y + i // w
        t = tiles_of(e)
        pal = pal_of(e)
        for j, v in enumerate(t):
            px, py = cx * 8 + j % 8, cy * 8 + j // 8
            if v:
                canvas[(px, py)] = pal[v]
            else:
                canvas.pop((px, py), None)


def same(name, got, want, rect=None):
    keys = set(got) | set(want)
    if rect:
        x, y, w, h = rect
        keys = {k for k in keys if x * 8 <= k[0] < (x + w) * 8 and y * 8 <= k[1] < (y + h) * 8}
    bad = [k for k in keys if got.get(k) != want.get(k)]
    if bad:
        raise SystemExit("%s: %d pixels differ, first %s got %s want %s" % (name, len(bad), bad[0], got.get(bad[0]), want.get(bad[0])))


def text_cells_ok(snap, rect):
    """A text window's cells: white, with the box's PANEL shade along the window's bottom pixel row (the game
    fills the window white and redraws that row after every fill and scroll: OrchidRestoreTextShade)."""
    x, y, w, h = rect
    last = (y + h) * 8 - 1
    return all(snap.get((px, py)) == (PANEL if py == last else WHITE)
               for py in range(y * 8, (y + h) * 8) for px in range(x * 8, (x + w) * 8))


def widest_white(snap, rows, c_from):
    """Widest run of text-window cells in tile rows rows[0]..rows[1], starting at column c_from."""
    hgt = rows[1] - rows[0] + 1
    assert text_cells_ok(snap, (c_from, rows[0], 1, hgt)), "text window: column %d is not white" % c_from
    c1 = c_from
    while c1 + 1 < COLS and text_cells_ok(snap, (c1 + 1, rows[0], 1, hgt)):
        c1 += 1
    return c1


def text_right_limit(mask, rows):
    """Rightmost x text may reach in rows (1 px clear of the outline, 8-neighbour)."""
    edge = edge_of(mask)
    inner = mask - edge
    lim = 999
    for y in range(rows[0], rows[1] + 1):
        xs = [x for (x, yy) in inner if yy == y and not any((x + dx, y + dy) in edge for dx in (-1, 0, 1) for dy in (-1, 0, 1))]
        lim = min(lim, max(xs))
    return lim


def save_tiles(tiles, path, pal, per_row=16):
    rows = (len(tiles) + per_row - 1) // per_row
    im = Image.new("P", (per_row * 8, max(1, rows) * 8), 0)
    flat = [v for rgb in pal for v in rgb]
    im.putpalette(flat + [0] * (768 - len(flat)))
    px = im.load()
    for i, t in enumerate(tiles):
        ox, oy = (i % per_row) * 8, (i // per_row) * 8
        for j, v in enumerate(t):
            px[ox + j % 8, oy + j // 8] = v
    im.save(path, transparency=0)


def save_sheet(im_rgba, path, pal):
    """RGBA sprite sheet -> indexed PNG on pal (colour 0 transparent)."""
    out = Image.new("P", im_rgba.size, 0)
    flat = [v for rgb in pal for v in rgb]
    out.putpalette(flat + [0] * (768 - len(flat)))
    src, dst = im_rgba.load(), out.load()
    for y in range(im_rgba.size[1]):
        for x in range(im_rgba.size[0]):
            p = src[x, y]
            if p[3]:
                dst[x, y] = pal.index(p[:3], 1)
    out.save(path, transparency=0)


# ------------------------------------------------------------------ lineups (OBJ)
LINEUP_PAL = [(0, 0, 0), INK, WHITE, PANEL, SHADE, DARK] + sorted({v for k in ("ok", "status", "fnt") for v in M.LINEUP_BALL[k]} - {INK, WHITE, PANEL, SHADE, DARK})
LINEUP_FRAMES = ["ok", "empty", "fnt", "status"]
LU = dict(opp_y=30, plr_y=90, opp_x=-5, plr_x=148)


def lineup_bare(lay, side, y0, dx=0):
    """mock lineup_strip (look V3) without the balls; runs well past the screen edge so the sprite has art
    for its off-screen end. dx shifts it into a wider layer."""
    opp = side == "opp"
    y1 = y0 + 12
    pt = 11
    if opp:
        m = poly_mask(-12 + dx, 90 + dx, y0, y1, right=pt, right_dir=">")
    else:
        m = poly_mask(149 + dx, W + 12 + dx, y0, y1, left=pt, left_dir="<")
    fill(lay, m, WHITE, INK, None, PANEL, open_edges="l" if opp else "r")


def export_lineups():
    assert len(LINEUP_PAL) <= 16, LINEUP_PAL
    sheet = L(96, 48)
    wide = L(W + 32, H)
    lineup_bare(wide, "plr", LU["plr_y"])
    sheet.im.alpha_composite(wide.im.crop((LU["plr_x"], LU["plr_y"], LU["plr_x"] + 96, LU["plr_y"] + 16)), (0, 0))
    # socket-free filler for the exit drift: a middle piece of the player's strip
    sheet.im.alpha_composite(wide.im.crop((LU["plr_x"] + 40, LU["plr_y"], LU["plr_x"] + 72, LU["plr_y"] + 16)), (0, 32))
    wide = L(W + 32, H)
    lineup_bare(wide, "opp", LU["opp_y"], dx=16)
    sheet.im.alpha_composite(wide.im.crop((LU["opp_x"] + 16, LU["opp_y"], LU["opp_x"] + 16 + 96, LU["opp_y"] + 16)), (0, 16))
    save_sheet(sheet.im, os.path.join(GI, "orchid_lineup_bars.png"), LINEUP_PAL)
    balls = L(16, 16 * len(LINEUP_FRAMES))
    for i, st in enumerate(LINEUP_FRAMES):
        M.lineup_ball(balls, 0, i * 16, st)
    save_sheet(balls.im, os.path.join(GI, "orchid_lineup_balls.png"), LINEUP_PAL)
    # ball sockets (mock lineup_strip): row of 6, pitch 11, centred between the strip's ends
    pt = 11

    def row_x(opp):
        a, b = (0, 90 - pt - 1) if opp else (149 + pt + 1, W - 1)
        return a + (b - a + 1 - (6 * 7 + 5 * 4)) // 2
    by_p = centre_y(LU["plr_y"] + 1, LU["plr_y"] + 11, 0, 6)
    by_o = centre_y(LU["opp_y"] + 1, LU["opp_y"] + 11, 0, 6)
    assert by_p - LU["plr_y"] == by_o - LU["opp_y"]
    # the mockup's own strips with balls pass its checks (lineup_frame), so check the same layout here
    M.lineup_strip("V3", "opp", LU["opp_y"], ["ok", "ok", "ok", "ok", "empty", "empty"], "build lineup opp")
    M.lineup_strip("V3", "plr", LU["plr_y"], ["ok", "status", "ok", "ok", "fnt", "status"], "build lineup plr")
    return dict(plr_socket0=row_x(False) - LU["plr_x"], opp_socket0=row_x(True) + 5 * 11 - LU["opp_x"],
                pitch=11, socket_dy=by_p - LU["plr_y"])


# ------------------------------------------------------------------ main export
def main(argv):
    check_dir = argv[argv.index("--check") + 1] if "--check" in argv else None
    pk = Packer()
    hdr = {}

    # ---- static pages (palette 0 only)
    p0 = snapshot(page0())
    p1 = snapshot(page1_base())
    p2 = snapshot(page2(with_hints=True))
    tray_only = snapshot(tray_layer())
    under_action = (14, 14, 16, 6)
    p1s = dict(p1)
    for k in [k for k in p1s if 14 * 8 <= k[0] and 14 * 8 <= k[1]]:
        del p1s[k]
    for k, v in tray_only.items():
        if 14 * 8 <= k[0] and 14 * 8 <= k[1]:
            p1s[k] = v
    p2s = {k: v for k, v in p2.items() if k[1] < 14 * 8}
    p2s.update({k: v for k, v in tray_only.items() if k[1] >= 14 * 8})
    pages = [p0, p1s, p2s]
    tilemap = [0] * (32 * 64)
    for pg, snap in enumerate(pages):
        cells = pack_static(pk, snap, (0, 0, COLS, ROWS), pg)
        for i, t in enumerate(cells):
            tilemap[(pg * 20 + i // COLS) * 32 + i % COLS] = t

    # ---- text windows (solid white)
    msg_c1 = widest_white(p0, MSG_ROWS, 1)
    prompt_c1 = widest_white(p1, MSG_ROWS, 1)
    g = T.T2_BUILD
    whole = poly_mask(2, 237, g["top"], H - 2, right=6, right_dir="/")
    upper = {p for p in whole if p[1] <= g["seam"]}
    t_, b_, d_ = FONT_BOX[("normal", False)]
    rows_txt = (120 + t_, 120 + g["pitch"] + d_)
    hdr["msg"] = dict(x=1, y=MSG_ROWS[0], w=msg_c1, h=4, text_x=10 - 8, text_y=0, pitch=g["pitch"],
                      width=min(text_right_limit(upper, rows_txt), (msg_c1 + 1) * 8 - 1) - 10 + 1)
    dock = {p for p in poly_mask(2, 175, g["top"], H - 2, right=6, right_dir="/") if p[1] <= g["seam"]}
    hdr["yesno_msg_width"] = min(text_right_limit(dock, rows_txt), 21 * 8 - 1) - 10 + 1
    hdr["prompt"] = dict(x=1, y=MSG_ROWS[0], w=prompt_c1, h=4, text_x=2, text_y=0)
    # sample text in the build geometry (checks the 13 px pitch and both widths)
    lay = page0()
    T.msg_box(lay, 2, 237, TRAY_IN + 1, H - 2, ["The wild Zigzagoon", "used Quick Attack!"], "build: message", more=True)
    lay = page1_base()
    T.msg_box(lay, 2, 113, TRAY_IN + 1, H - 2, ["What will", "Grovyle do?"], "build: action prompt")

    # ---- buttons: action, safari, YES/NO (pool windows, solved palettes)
    act_rect, dock_rect = (14, 14, 16, 6), (21, 14, 9, 6)
    acts = [snapshot(action(k)) for k in range(4)]
    safs = [snapshot(safari(k)) for k in range(4)]
    yns = [snapshot(yesno(k)) for k in range(2)]
    sets = []
    for s in acts + safs:
        sets += colour_sets(s, act_rect).values()
    for s in yns:
        sets += colour_sets(s, dock_rect).values()
    btn = solve_button_palettes(sets, BTN_SLOTS)
    btn_pals = []
    for i, cols in enumerate(btn):
        pal = [(0, 0, 0)] + cols
        btn_pals.append((BTN_SLOTS[i], pal + [(0, 0, 0)] * (16 - len(pal))))
    pals_btn = [(0, PAL0)] + btn_pals
    hdr["action_cells"] = [pack_window(pk, s, act_rect, pals_btn) for s in acts]
    hdr["safari_cells"] = [pack_window(pk, s, act_rect, pals_btn) for s in safs]
    hdr["yesno_cells"] = [pack_window(pk, s, dock_rect, pals_btn) for s in yns]
    hdr["dock_base"] = [tilemap[(cy) * 32 + cx] for cy in range(14, 20) for cx in range(21, 30)]

    # ---- move strips: one window per strip with the unselected art; selection = palette swap on its cells
    ov = {}
    for i, (x0, x1, y0) in enumerate(STRIPS):
        ov.update(strip_override(x0, x1, y0, upper=i < 2))
    p2n = snapshot(page2(-1, with_hints=False))
    move_rects = [(0, 14, 15, 3), (15, 14, 15, 3), (0, 17, 15, 3), (15, 17, 15, 3)]
    hdr["move_cells"] = [pack_window(pk, p2n, r, [(0, PAL0)], ov) for r in move_rects]
    hdr["move_rects"] = move_rects
    sel_rects, upsel_rects = [], []
    for i, (x0, x1, y0) in enumerate(STRIPS):
        c0, c1 = x0 // 8, x1 // 8
        sel_rects.append((c0, move_rects[i][1], c1 - c0 + 1, 3))
        upsel_rects.append((c0, 17, c1 - c0 + 1, 1) if i < 2 else (0, 0, 0, 0))

    # rebuild every selection and compare with the mock
    pal_by_num = dict([(0, PAL0), (SEL_PAL, PAL_SEL), (UPSEL_PAL, PAL_UPSEL)] + btn_pals)
    pool_of = lambda e: pk.pool[e & 0xFFF]  # noqa: E731
    for k in range(-1, 4):
        canvas = dict(tray_only)
        for i, r in enumerate(move_rects):
            ents = list(hdr["move_cells"][i])
            if k >= 0:
                for j in range(len(ents)):
                    cx, cy = r[0] + j % r[2], r[1] + j // r[2]
                    sx, sy, sw, sh = sel_rects[k]
                    ux, uy, uw, uh = upsel_rects[k]
                    if sx <= cx < sx + sw and sy <= cy < sy + sh:
                        ents[j] = (ents[j] & 0xFFF) | (SEL_PAL << 12)
                    elif ux <= cx < ux + uw and uy <= cy < uy + uh:
                        ents[j] = (ents[j] & 0xFFF) | (UPSEL_PAL << 12)
            render(pool_of, ents, r, lambda e: pal_by_num[e >> 12], canvas)
        same("moves sel %d" % k, canvas, snapshot(page2(k, with_hints=False)), (0, 14, 30, 6))
    for name, snaps, rect, key in (("action", acts, act_rect, "action_cells"), ("safari", safs, act_rect, "safari_cells"),
                                   ("yesno", yns, dock_rect, "yesno_cells")):
        for k, s in enumerate(snaps):
            canvas = {}
            render(pool_of, hdr[key][k], rect, lambda e: pal_by_num[e >> 12], canvas)
            same("%s %d" % (name, k), canvas, s, rect)

    # ---- Move Info: header tab swaps with the hint tabs (static), panel + name are pool windows
    mi = snapshot(page2_mi())
    tab_rect = (0, 11, 14, 3)
    hdr["mi_tab"] = [[tilemap[(40 + cy) * 32 + cx] for cy in range(11, 14) for cx in range(14)],
                     pack_static(pk, mi, tab_rect)]
    hdr["mi_cells"] = pack_window(pk, mi, (0, 14, 30, 6), [(0, PAL0)])
    hdr["mi_name_rect"] = (5, 11, 9, 3)
    hdr["mi_name_cells"] = pack_window(pk, mi, hdr["mi_name_rect"], [(0, PAL0)])
    tab, cap = mi_tab(L())
    face = {p for p in tab if p[0] >= 37}
    hdr["mi_name"] = dict(x=37 + 4 - 5 * 8, y=caps_y(MI_TAB[2] + 1, MI_TAB[3] - 1) - 11 * 8,
                          width=text_right_limit(face, caps_rows(caps_y(MI_TAB[2] + 1, MI_TAB[3] - 1))) - 41 + 1)
    # type icon in the cap: the middle of the positions that keep 1 px clear (mock move_info_panel)
    icon = K.type_icon("normal")
    ia = icon.split()[3].load()
    ipx = [(i, j) for i in range(icon.size[0]) for j in range(icon.size[1]) if ia[i, j]]
    bx0, by0, bx1, by1 = icon.getbbox()
    iy = centre_y(MI_TAB[2] + 1, MI_TAB[3] - 1, by0, by1 - 1)
    cedge = edge_of(cap, "l")
    fits = [x for x in range(0, 37) if all((x + i + dx, iy + j + dy) in cap and (x + i + dx, iy + j + dy) not in cedge
                                            for (i, j) in ipx for dx in (-1, 0, 1) for dy in (-1, 0, 1))]
    hdr["mi_type"] = (fits[len(fits) // 2], iy)
    tray_m, labs = mi_panel(L())
    it, ib = TRAY_IN + 2, H - 3
    tag = M.category_tag("physical")
    _, ty0, _, ty1 = tag.getbbox()
    hdr["mi_cat"] = (6, centre_y(it, ib, ty0, ty1 - 1))
    hdr["mi_values"] = dict(right=89, ys=[lty for (lty, _) in labs])
    t, b, d = FONT_BOX[("normal", False)]
    dy = centre_y(it, ib, t, 16 + d)
    hdr["mi_desc"] = dict(x=95, y=dy - 14 * 8, width=138, pitch=16, y3=centre_y(it, ib, t, 26 + d) - 14 * 8)
    assert centre_y(it, ib, t, 26 + d) + t >= it + 1 and centre_y(it, ib, t, 26 + d) + 26 + d <= ib - 1

    # ---- level-up grid (BG1 window)
    lay = L()
    lvm, lvcells = levelup(lay)
    lvs = snapshot(lay)
    lv_rect = (LV["x0"] // 8, LV["y0"] // 8, (LV["x1"] // 8) - (LV["x0"] // 8) + 1, (LV["y1"] // 8) - (LV["y0"] // 8) + 1)
    hdr["lv_rect"] = lv_rect
    hdr["lv_cells"] = pack_window(pk, lvs, lv_rect, [(0, PAL0)])
    dt, db = DIGIT_BOX[("small", False)]
    hdr["lv_values"] = [(cl["right"] - lv_rect[0] * 8, digits_y(cl["top"], cl["top"] + LV["row"] - 1, "small") - lv_rect[1] * 8)
                        for cl in lvcells]
    # sample values: right-aligned, clear of the labels and the outline
    for i, (name, v) in enumerate(T.STATS):
        for s in ("+%d" % v, "999"):
            lay2 = L()
            with grab() as pv:
                text(lay2, lvcells[i]["right"] - twidth(s), hdr["lv_values"][i][1] + lv_rect[1] * 8, s, INK, SHADE)
            chk("level-up %s value %s" % (name, s), lvm, pv, (lvcells[i]["top"], lvcells[i]["top"] + LV["row"] - 1), centre=False)
            apart("level-up %s %s" % (name, s), lvcells[i]["label"], pv)

    # ---- "more text" arrow frames (static swaps on page 0)
    frames = [snapshot(page0(more=f)) for f in ARROW_FRAMES]
    diff = {k for f in frames[1:] for k in set(f) | set(frames[0]) if f.get(k) != frames[0].get(k)}
    xs, ys = [k[0] for k in diff], [k[1] for k in diff]
    arrow_rect = (min(xs) // 8, min(ys) // 8, max(xs) // 8 - min(xs) // 8 + 1, max(ys) // 8 - min(ys) // 8 + 1)
    hdr["arrow_rect"] = arrow_rect
    hdr["arrow"] = [pack_static(pk, f, arrow_rect) for f in frames]

    # ---- 3x3 box frame for the BG0 windows HandleBattleWindow still frames (Arena judge, catch prompt):
    # the message box's white face, ink outline and panel shade
    fl = L(24, 24)
    fill(fl, poly_mask(0, 23, 0, 23), WHITE, INK, WHITE, PANEL)
    fs = snapshot(fl)
    hdr["frame"] = pack_static(pk, fs, (0, 0, 3, 3))

    # ---- move strip text positions (mock move_strip)
    t, b, d = FONT_BOX[("small", False)]
    dt, db = DIGIT_BOX[("small", False)]
    moves = []
    for i, (x0, x1, y0) in enumerate(STRIPS):
        y1 = y0 + MOVE_H - 1
        seam = x0 + STRIP_SEAM
        gh = (d - t + 1) + (db - dt + 1)
        gy = centre_y(y0 + 1, y1 - 1, 0, gh - 1)
        wx, wy = move_rects[i][0] * 8, move_rects[i][1] * 8
        bx0, by0, bx1, by1 = icon.getbbox()
        ix = (x0 + 1 + seam) // 2 - (bx1 - bx0) // 2 + 2 - bx0
        iyy = centre_y(y0 + 1, y1 - 1, by0, by1 - 1)
        moves.append(dict(name_x=seam + 4 - wx, name_y=gy - t - wy, pp_right=x1 - 8 - wx,
                          pp_y=gy + (d - t + 1) - dt - wy, name_max=x1 - seam - 12, icon=(ix, iyy)))
    hdr["moves"] = moves

    # ---- lineups
    hdr["lineup"] = export_lineups()

    # ---- write
    assert len(pk.static) <= 0x90, "static tiles %d > 0x90" % len(pk.static)
    save_tiles([t or tuple([0] * 64) for t in pk.static], os.path.join(GI, "orchid_tray.png"), PAL0)
    import struct
    with open(os.path.join(GI, "orchid_tray.bin"), "wb") as f:
        f.write(b"".join(struct.pack("<H", e) for e in tilemap))
    write_jasc(os.path.join(GI, "orchid_tray.pal"), PAL0)
    ext = []
    for num in EXT_SLOTS:
        ext += pal_by_num.get(num, [(0, 0, 0)] * 16)
    write_jasc(os.path.join(GI, "orchid_tray_ext.pal"), ext)
    save_tiles(pk.pool, os.path.join(GI, "orchid_tray_pool.png"), PAL0)
    hdr["n_static"], hdr["n_pool"] = len(pk.static), len(pk.pool)
    hdr["btn_pals"] = [n for n, _ in btn_pals]
    write_header(hdr)

    fails = [c_ for c_ in M.CHECKS if not c_["ok"]]
    print("static tiles %d, pool tiles %d (%d bytes), button palettes %s, spacing checks %d, failing %d" % (
        len(pk.static), len(pk.pool), len(pk.pool) * 32, hdr["btn_pals"], len(M.CHECKS), len(fails)))
    for f_ in fails:
        print("  FAIL", f_)
    if fails:
        raise SystemExit(1)
    if check_dir:
        preview(check_dir, hdr)


def preview(out, hdr):
    os.makedirs(out, exist_ok=True)
    for name, lay in (("page0", page0(ARROW_FRAMES[1])), ("action0", action(0)), ("action3", action(3)),
                      ("safari0", safari(0)), ("yesno0", yesno(0)), ("moves1", page2(1)), ("moveinfo", page2_mi())):
        M.up(lay.im).save(os.path.join(out, name + ".png"))


# ------------------------------------------------------------------ header
def arr(name, vals, per=16, typ="u16", fmt="0x%04X"):
    L_ = ["UNUSED static const %s %s = {" % (typ, name)]
    for i in range(0, len(vals), per):
        L_.append("    " + ", ".join(fmt % v for v in vals[i:i + per]) + ",")
    L_.append("};")
    return L_


def arr2(name, rows, per=16):
    L_ = ["UNUSED static const u16 %s[%d][%d] = {" % (name, len(rows), len(rows[0]))]
    for r in rows:
        L_.append("    {")
        for i in range(0, len(r), per):
            L_.append("        " + ", ".join("0x%04X" % v for v in r[i:i + per]) + ",")
        L_.append("    },")
    L_.append("};")
    return L_


def write_header(h):
    m, pr = h["msg"], h["prompt"]
    lu = h["lineup"]
    L_ = ["// GENERATED by dev_scripts/orchid_ui/export_tray_bw2.py — do not edit by hand.",
          "// Orchid battle tray, U1b (BW2 look V3, menu A, message box T2; mock_battle_bw2.py / mock_msgbox_bw2.py).",
          "#ifndef GUARD_DATA_BATTLE_ORCHID_UI_H",
          "#define GUARD_DATA_BATTLE_ORCHID_UI_H", "",
          "// healthboxes: src/data/battle_orchid_hb.h (export_battle_bw2.py, U1a)", "",
          "// ---- BG0 tray: static tiles, 32x64 tilemap (pages: 0 message, 1 action menu, 2 move select)",
          "#define ORCHID_TRAY_NUM_TILES  %d" % h["n_static"],
          "#define ORCHID_TRAY_POOL_TILES %d" % h["n_pool"],
          "#define ORCHID_TRAY_BG_PAL     0   // tray, message box, move strips, Move Info, level-up grid",
          "// orchid_tray_ext.pal: one palette for each of these BG slots, in order (8..11 are the battlers')",
          "static const u8 sOrchidTrayExtSlots[] = {%s};" % ", ".join(str(n) for n in EXT_SLOTS),
          "#define ORCHID_SEL_BG_PAL      %d  // the selected move strip (gold)" % SEL_PAL,
          "#define ORCHID_UPSEL_BG_PAL    %d  // row 17 under a selected upper strip" % UPSEL_PAL,
          "// palette 0 colour ids (text colours)",
          "#define ORCHID_COL_INK        %d" % I_INK,
          "#define ORCHID_COL_WHITE      %d" % I_WHITE,
          "#define ORCHID_COL_PANEL      %d" % I_PANEL,
          "#define ORCHID_COL_SHADE      %d" % I_SHADE,
          "#define ORCHID_COL_NAVY       %d" % I_NAVY,
          "#define ORCHID_COL_GOLD       %d" % I_GOLD,
          "#define ORCHID_COL_GOLD_DARK  %d" % I_GOLD_DARK,
          "#define ORCHID_COL_INK_SOFT   %d" % I_INK_SOFT,
          "#define ORCHID_COL_PP_YELLOW  %d" % I_PP_Y,
          "#define ORCHID_COL_PP_ORANGE  %d" % I_PP_O,
          "#define ORCHID_COL_PP_RED     %d" % I_PP_R, ""]
    L_ += ["// ---- windows (tiles; y = row within the page)"]
    rects = [("MSG", (m["x"], m["y"], m["w"], m["h"])), ("PROMPT", (pr["x"], pr["y"], pr["w"], pr["h"])),
             ("ACTION", (14, 14, 16, 6)), ("YESNO", (21, 14, 9, 6))]
    rects += [("MOVE%d" % (i + 1), r) for i, r in enumerate(h["move_rects"])]
    rects += [("MOVEINFO", (0, 14, 30, 6)), ("MI_NAME", h["mi_name_rect"]), ("LEVELUP", h["lv_rect"])]
    for nm, (x, y, w, hh) in rects:
        L_.append("#define ORCHID_%s_WIN_X %d" % (nm, x))
        L_.append("#define ORCHID_%s_WIN_Y %d" % (nm, y))
        L_.append("#define ORCHID_%s_WIN_W %d" % (nm, w))
        L_.append("#define ORCHID_%s_WIN_H %d" % (nm, hh))
    # BG0 tile numbers for the windows, packed after the static tiles. BG0 tiles 0x200+ share VRAM with
    # BG1/BG2 (the level-up box at BG1 0x100 = BG0 0x300, battle animations): only windows that are never
    # on screen with those go there (moves, Move Info), as in vanilla.
    # Tiles that must stay blank: after the intro (BattleIntroSlideEnd) BG1 and BG2 share BG0's char base,
    # and `monbg` (MoveBattlerSpriteToBG) fills BG1's whole map with tile 0xFF: a window there paints the
    # screen over the battle background in every move that starts with monbg (Tackle, Leer...).
    # Before the intro they sit on char base 1, where their tile 0 is BG0 tile 0x200.
    BLANK = (0x0FF, 0x200)
    base = (h["n_static"] + 0xF) & ~0xF
    assert base <= 0x0FF, "static tray tiles reach BG0 tile 0xFF, BG1's blank fill tile"
    L_ += ["", "// BG0 window tiles (0xFF and 0x200 stay blank: BG1/BG2's empty tiles)"]
    for nm, (x, y, w, hh) in rects:
        if nm == "LEVELUP":
            continue
        for t in BLANK:
            if base <= t < base + w * hh:
                base = t + 1
        L_.append("#define ORCHID_BASE_%-9s 0x%03X" % (nm, base))
        base += w * hh
    assert base <= 0x3BC, "BG0 windows run into B_WIN_OAK_OLD_MAN (0x3BC): 0x%X" % base
    L_.append("#define ORCHID_BASE_END       0x%03X" % base)
    L_ += ["",
           "// message text (window px): two lines from the window's top row, %d px apart" % m["pitch"],
           "#define ORCHID_MSG_TEXT_X        %d" % m["text_x"],
           "#define ORCHID_MSG_TEXT_Y        %d" % m["text_y"],
           "#define ORCHID_MSG_LINE_SPACING  %d   // added to FONT_NORMAL's 16 (u8: the sum wraps)" % ((m["pitch"] - 16) & 0xFF),
           "#define ORCHID_MSG_WIDTH         %d   // wrap width" % m["width"],
           "#define ORCHID_YESNO_MSG_WIDTH   %d   // wrap width while the YES/NO is docked" % h["yesno_msg_width"],
           "#define ORCHID_PROMPT_TEXT_X     %d" % pr["text_x"],
           "#define ORCHID_PROMPT_TEXT_Y     %d" % pr["text_y"], ""]
    L_ += ["// ---- pool windows: cells = pool tile | BG palette << 12 (OrchidDrawPoolWindow)",
           "// action menu A: cursor 0 FIGHT, 1 BAG, 2 POKéMON, 3 RUN (row: BAG, RUN, POKéMON); Safari 2x2"]
    L_ += arr2("sOrchidActionCells", h["action_cells"])
    L_ += arr2("sOrchidSafariCells", h["safari_cells"])
    L_ += ["// YES/NO dock: 0 YES, 1 NO; sOrchidDockBaseTiles puts page 0 back (then B_WIN_MSG's own cells)"]
    L_ += arr2("sOrchidYesNoCells", h["yesno_cells"])
    L_ += arr("sOrchidDockBaseTiles[]", h["dock_base"], per=9)
    L_ += ["// move strips: unselected art; the selected strip's cells take ORCHID_SEL_BG_PAL and, for an upper",
           "// strip, its row-17 cells ORCHID_UPSEL_BG_PAL. Rects are {x, y, w, h} in tiles (page 2)."]
    L_ += arr2("sOrchidMoveCells", h["move_cells"])
    sel, up = [], []
    for i, (x0, x1, y0) in enumerate(STRIPS):
        c0, c1 = x0 // 8, x1 // 8
        sel.append((c0, h["move_rects"][i][1], c1 - c0 + 1, 3))
        up.append((c0, 17, c1 - c0 + 1, 1) if i < 2 else (0, 0, 0, 0))
    L_.append("UNUSED static const u8 sOrchidMoveSelRect[4][4] = {%s};" % ", ".join("{%d, %d, %d, %d}" % r for r in sel))
    L_.append("UNUSED static const u8 sOrchidMoveUpSelRect[4][4] = {%s};" % ", ".join("{%d, %d, %d, %d}" % r for r in up))
    mv = h["moves"]
    L_ += ["// strip text (window px, FONT_SMALL): name, then PP right-aligned under it; wider names use FONT_NARROW",
           "UNUSED static const u8 sOrchidMoveNameXY[4][2] = {%s};" % ", ".join("{%d, %d}" % (q["name_x"], q["name_y"]) for q in mv),
           "UNUSED static const u8 sOrchidMovePPRightY[4][2] = {%s};" % ", ".join("{%d, %d}" % (q["pp_right"], q["pp_y"]) for q in mv),
           "#define ORCHID_MOVE_NAME_MAX %d" % mv[0]["name_max"],
           "// type icon top-left (screen), 32x16",
           "UNUSED static const u8 sOrchidMoveIconXY[4][2] = {%s};" % ", ".join("{%d, %d}" % q["icon"] for q in mv), ""]
    L_ += ["// ---- Move Info: header tab (page 2 rows 11-13, cols 0-13): 0 hint tabs, 1 tab"]
    L_ += arr2("sOrchidMiTabTiles", h["mi_tab"], per=14)
    L_ += arr("sOrchidMoveInfoCells[]", h["mi_cells"], per=30)
    L_ += arr("sOrchidMiNameCells[]", h["mi_name_cells"], per=9)
    mi = h["mi_name"]
    L_ += ["#define ORCHID_MI_NAME_X      %d   // MI_NAME window px, FONT_SMALL" % mi["x"],
           "#define ORCHID_MI_NAME_Y      %d" % mi["y"],
           "#define ORCHID_MI_NAME_MAX    %d   // wider names use FONT_NARROW" % mi["width"],
           "#define ORCHID_MI_TYPE_X      %d   // type icon top-left, screen" % h["mi_type"][0],
           "#define ORCHID_MI_TYPE_Y      %d" % h["mi_type"][1],
           "#define ORCHID_MI_CAT_X       %d   // category tag top-left, screen (16x16)" % h["mi_cat"][0],
           "#define ORCHID_MI_CAT_Y       %d" % h["mi_cat"][1],
           "#define ORCHID_MI_VALUE_RIGHT %d   // POWER / ACC. values right edge (MOVEINFO window px = screen x)" % h["mi_values"]["right"],
           "#define ORCHID_MI_POWER_Y     %d   // FONT_SMALL, window px" % (h["mi_values"]["ys"][0] - 14 * 8),
           "#define ORCHID_MI_ACC_Y       %d" % (h["mi_values"]["ys"][1] - 14 * 8),
           "#define ORCHID_MI_DESC_X      %d   // description, FONT_NORMAL, two lines %d px apart" % (h["mi_desc"]["x"], h["mi_desc"]["pitch"]),
           "#define ORCHID_MI_DESC_Y      %d" % h["mi_desc"]["y"],
           "#define ORCHID_MI_DESC_W      %d   // a wider line uses FONT_NARROW" % h["mi_desc"]["width"],
           "#define ORCHID_MI_DESC3_Y     %d   // the few that need three narrow lines, 13 px apart" % h["mi_desc"]["y3"], ""]
    L_ += ["// ---- level-up grid (BG1 window, labels in the art): values right-aligned, FONT_SMALL, window px",
           "// order: MAX. HP, ATTACK, DEFENSE, SP. ATK, SP. DEF, SPEED"]
    L_ += arr("sOrchidLevelUpCells[]", h["lv_cells"], per=h["lv_rect"][2])
    L_.append("UNUSED static const u8 sOrchidLevelUpValueXY[6][2] = {%s};" % ", ".join("{%d, %d}" % v for v in h["lv_values"]))
    L_ += ["", "// 3x3 frame (corners, edges, face) for HandleBattleWindow's framed BG0 windows",
           "UNUSED static const u16 sOrchidFrameTiles[9] = {%s};" % ", ".join("0x%03X" % e for e in h["frame"])]
    L_ += ["", "// ---- \"more text\" arrow in the message box's rail: 0 none, 1 and 2 alternate (page 0 tiles)"]
    ax, ay, aw, ah = h["arrow_rect"]
    L_ += ["#define ORCHID_ARROW_X %d" % ax, "#define ORCHID_ARROW_Y %d" % ay,
           "#define ORCHID_ARROW_W %d" % aw, "#define ORCHID_ARROW_H %d" % ah]
    L_ += arr2("sOrchidArrowTiles", h["arrow"])
    L_ += ["", "// ---- party lineup (trainer battles): bar = 3x 32x16 OBJ, balls = 16x16 OBJ (socket top-left)",
           "#define ORCHID_LINEUP_PLR_X       %d   // bar sprite left / top (singles)" % LU["plr_x"],
           "#define ORCHID_LINEUP_OPP_X       %d" % LU["opp_x"],
           "#define ORCHID_LINEUP_PLR_DY      %d   // bar top = vanilla bar_Y + this (one player)" % (LU["plr_y"] - 96),
           "#define ORCHID_LINEUP_MULTI_DY    -12  // two player trainers: keeps both strips above the tray",
           "#define ORCHID_LINEUP_OPP_DY      %d" % (LU["opp_y"] - 40),
           "#define ORCHID_LINEUP_PLR_SOCKET0 %d   // player: ball 0 (leftmost) x from the bar left" % lu["plr_socket0"],
           "#define ORCHID_LINEUP_OPP_SOCKET0 %d   // opponent: ball 5 (rightmost)" % lu["opp_socket0"],
           "#define ORCHID_LINEUP_PITCH       %d" % lu["pitch"],
           "#define ORCHID_LINEUP_SOCKET_DY   %d" % lu["socket_dy"]]
    for i, f in enumerate(LINEUP_FRAMES):
        L_.append("#define ORCHID_BALL_%-6s %d" % (f.upper(), i))
    L_ += ["", "#endif // GUARD_DATA_BATTLE_ORCHID_UI_H"]
    with open(P("src", "data", "battle_orchid_ui.h"), "w") as f:
        f.write("\n".join(L_) + "\n")


if __name__ == "__main__":
    main(sys.argv[1:])
