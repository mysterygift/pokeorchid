"""
U1c: export the approved BW2 party screen (mock_battle_bw2.party_screen, look V3, status S1) to game assets.
Replaces round 3's export_party.py.

The strips are 26 rows on a 27-row pitch, so they don't sit on the 8 px tile grid: two strips can share a tile
row. Each slot is its own window with its own palette (state + name gender + HP ramp), and neighbouring slots
alternate between BG0 and BG1 so their windows never overlap. The leads sit on BG1; the lead's navy HP lip needs
colours the slot palette has no room for, so it is a small window of its own on BG0 (drawn over the lead).

Writes (repo root):
  graphics/party_menu/orchid_bw2_slots.png   slot art bitmaps, stacked: lead, lead without HP row, row, row
                                             without HP row (role indices, see PAL_* below), then the lip
  graphics/party_menu/orchid_bw2_bg1.png     BG1 tiles: blank tile 0, the CANCEL / CONFIRM tabs
  graphics/party_menu/orchid_bw2_frame.png   the 9 popup frame tiles (BG0 0x4F, palette 13)
  graphics/party_menu/orchid_bw2_weave.png   BG3 backdrop tile
  src/data/party_menu_orchid.h               palettes, tab tilemaps, layout constants and the window templates

Every slot is rebuilt the way party_menu.c draws it (art, then text, bar and pill at the exported positions) and
compared pixel for pixel with the mockup.

usage: export_party_bw2.py [--check OUT_DIR]
"""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mock_battle_bw2 as B  # noqa: E402
from mock_battle_bw2 import (L, W, H, INK, WHITE, PANEL, SHADE, NAVY, NAVY_DARK, NAVY_LIGHT, GOLD,  # noqa: E402
                             GOLD_DARK, GOLD_LIGHT, TROUGH, TROUGH_HI, HP, NAME_LIGHT_BG, poly_mask, fill, c,
                             twidth, Mon)
import kit as KT  # noqa: E402
from kit import snap  # noqa: E402
from PIL import Image  # noqa: E402

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
P = lambda *p: os.path.join(ROOT, *p)  # noqa: E731
GP = P("graphics", "party_menu")

# ------------------------------------------------------------------ slot palette (one per slot window)
# 4-6 are the state roles (face, face shade, outline), 11/12 the HP ramp, 13/14 the name's gender colours.
I_INK, I_WHITE, I_SHADE, I_FACE, I_FACE_SH, I_RIM, I_GOLD, I_GOLD_DARK = 1, 2, 3, 4, 5, 6, 7, 8
I_TROUGH, I_TROUGH_HI, I_HP_L, I_HP_D, I_NAME_FG, I_NAME_SH = 9, 10, 11, 12, 13, 14
BASE = [(0, 0, 0), INK, WHITE, SHADE, WHITE, PANEL, INK, GOLD, GOLD_DARK, TROUGH, TROUGH_HI,
        HP["g"][0], HP["g"][1], INK, SHADE, (0, 0, 0)]
MOVE_FACE, MOVE_SH = c(208, 224, 248), c(160, 184, 232)
PARTNER_FACE, PARTNER_SH = c(216, 216, 208), c(176, 176, 168)
STATES = [  # (face, face shade, outline), order = ORCHID_SLOT_* in party_menu.c
    ("NORMAL", (WHITE, PANEL, INK)),
    ("SELECTED", (GOLD_LIGHT, GOLD, GOLD_DARK)),
    ("MOVING", (MOVE_FACE, MOVE_SH, INK)),
    ("MOVING_SEL", (MOVE_FACE, MOVE_SH, GOLD_DARK)),
    ("FAINTED", (WHITE, PANEL, INK)),
    ("FAINTED_SEL", (GOLD_LIGHT, GOLD, GOLD_DARK)),
    ("PARTNER", (PARTNER_FACE, PARTNER_SH, INK)),
    ("PARTNER_SEL", (GOLD_LIGHT, GOLD, GOLD_DARK)),
]
GENDERS = [None, "M", "F"]           # ORCHID_NAME_NONE / MALE / FEMALE
# the lip's own palette (BG palette 9)
LIP_PAL = [(0, 0, 0), INK, WHITE, NAVY, NAVY_LIGHT, NAVY_DARK] + [(0, 0, 0)] * 10
# BG palettes
PAL_BUTTON, PAL_BUTTON_SEL, PAL_LIP, PAL_WEAVE, PAL_FRAME = 1, 2, 9, 11, 13
SLOT_PAL0 = 3                        # slots use 3..8
FRAME_TILE = 0x4F
BG0_SLOT_BASE = 0x63                 # BG0 tiles up to 0x1DE are the slots' (WIN_MSG starts at 0x1DF)
BG0_SLOT_END = 0x1DF

# sentinel colours used while drawing the slot art (they become the role indices)
S_FACE, S_SH, S_RIM = (1, 2, 3), (1, 2, 5), (1, 2, 7)

# ------------------------------------------------------------------ geometry (mock_battle_bw2.party_row / lead)
ROW_X0, ROW_H, ROW_PITCH = 104, 26, 27
LEAD_X0, LEAD_X1, LEAD_H = 2, 98, 59
ROW_W = W - ROW_X0                   # 136, open on the right
LEAD_W = LEAD_X1 - LEAD_X0 + 1       # 97
ROW_Y = [1 + ROW_PITCH * i for i in range(5)]
LAYOUTS = {  # slot -> (kind, x, y); rows alternate BG0 / BG1 in the order listed, leads go on BG1
    "SINGLE": [("lead", LEAD_X0, 18)] + [("row", ROW_X0, y) for y in ROW_Y],
    "DOUBLE": [("lead", LEAD_X0, 4), ("lead", LEAD_X0, 72)] + [("row", ROW_X0, y) for y in ROW_Y[:4]],
    "MULTI_SHOWCASE": [("lead", LEAD_X0, 4), ("row", ROW_X0, ROW_Y[0]), ("row", ROW_X0, ROW_Y[1]),
                       ("lead", LEAD_X0, 72), ("row", ROW_X0, 72), ("row", ROW_X0, 72 + ROW_PITCH)],
}
LAYOUTS["MULTI"] = LAYOUTS["DOUBLE"]
TAB_X0, TAB_X1 = 185, 237
MSG_BOX = (2, 181, 133, 154)         # the default party message window (1, 17, 21 x 2) inside the frame
TAB_Y, TAB_CONFIRM_Y, TAB_CANCEL_LOW_Y = 138, 131, 145


# ------------------------------------------------------------------ record what the mockup draws
def record(fn, *args):
    """Run a mock drawing function, logging the top-level calls to its pieces."""
    names = ["text", "name_text", "hp_bar", "hp_tag", "status_pill", "place_icon"]
    log, depth, orig = [], [0], {n: getattr(B, n) for n in names}

    def wrap(n):
        def g(*a, **k):
            top = depth[0] == 0
            depth[0] += 1
            try:
                r = orig[n](*a, **k)
            finally:
                depth[0] -= 1
            if top:
                log.append((n, a, k, r))
            return r
        return g
    for n in names:
        setattr(B, n, wrap(n))
    try:
        fn(*args)
    finally:
        for n in names:
            setattr(B, n, orig[n])
    return log


def calls(log, name):
    return [(a, k, r) for (n, a, k, r) in log if n == name]


def geometry():
    """Positions relative to the slot art's top-left, from the mockup's own calls."""
    mon = Mon("ralts", "Ralts", 12, 29, 35, "F", "psn")
    out = Image.new("RGBA", (W, H))
    g = {}
    lay = L()
    log = record(B.party_row, out, lay, 0, mon, False, "S1", 1)
    (nm,) = calls(log, "name_text")
    lv, num = calls(log, "text")
    (pill,) = calls(log, "status_pill")
    (bar,) = calls(log, "hp_bar")
    (tag,) = calls(log, "hp_tag")
    (icon,) = calls(log, "place_icon")
    g["row"] = dict(name_x=nm[0][1] - ROW_X0, name_y=nm[0][2], pill_dx=pill[0][1] - nm[2], pill_y=pill[0][2],
                    lv_r=lv[0][1] + twidth(lv[0][3]) - ROW_X0, lv_y=lv[0][2],
                    hp_r=num[0][1] + twidth(num[0][3]) - ROW_X0, hp_y=num[0][2],
                    bar_x=bar[0][1] - ROW_X0, bar_y=bar[0][2], tag_xr=tag[0][1] - ROW_X0, tag_y=tag[0][2],
                    icon_l=icon[0][2] - ROW_X0, icon_t=icon[0][3], icon_b=icon[0][4])
    lay = L()
    log = record(B.party_lead, out, lay, mon, False, "S1")
    (nm,) = calls(log, "name_text")
    lv, num = calls(log, "text")
    (pill,) = calls(log, "status_pill")
    (bar,) = calls(log, "hp_bar")
    (tag,) = calls(log, "hp_tag")
    (icon,) = calls(log, "place_icon")
    y0 = 18
    Z1, G, LIP = 24, 3, 13
    gh = Z1 + G + B.TAG_H + G + LIP
    g0 = B.centre_y(y0 + 1, y0 + LEAD_H - 2, 0, gh - 1)
    ly = g0 + Z1 + G + B.TAG_H + G
    g["lead"] = dict(name_x=nm[0][1] - LEAD_X0, name_y=nm[0][2] - y0, pill_dx=pill[0][1] - nm[2],
                     pill_y=pill[0][2] - y0, lv_x=lv[0][1] - LEAD_X0, lv_y=lv[0][2] - y0,
                     hp_r=num[0][1] + twidth(num[0][3]) - LEAD_X0, hp_y=num[0][2] - y0,
                     bar_x=bar[0][1] - LEAD_X0, bar_y=bar[0][2] - y0, tag_xr=tag[0][1] - LEAD_X0,
                     tag_y=tag[0][2] - y0, icon_l=icon[0][2] - LEAD_X0, icon_t=icon[0][3] - y0,
                     icon_b=icon[0][4] - y0, lip=(LEAD_X0 + 34 - LEAD_X0, LEAD_X1 - 10 - LEAD_X0, ly - y0, ly - y0 + LIP - 1))
    return g


def bar_w(kind):
    return 48 if kind == "lead" else B.PARTY_ROW_BAR_W


# ------------------------------------------------------------------ art
def row_mask(y0=0):
    return B.pm(ROW_X0, W, y0, y0 + ROW_H - 1, left=7, left_dir="<")


def lead_mask(y0=0):
    return poly_mask(LEAD_X0, LEAD_X1, y0, y0 + LEAD_H - 1, right=7, right_dir=">")


def lip_mask(gl, y0=0):
    x0, x1, t, b = gl["lip"]
    return B.pm(LEAD_X0 + x0, LEAD_X0 + x1, y0 + t, y0 + b, left=5, left_dir="\\")


def slot_art(kind, gm, hp_row, sentinel=True):
    """The static art of a slot at y0 = 0 (strip, HP tag, empty bar), in sentinel role colours."""
    lay = L()
    face, sh, rim = (S_FACE, S_SH, S_RIM) if sentinel else (WHITE, PANEL, INK)
    g = gm[kind]
    if kind == "row":
        fill(lay, row_mask(), face, rim, WHITE, sh, open_edges="r")
        x0 = ROW_X0
    else:
        fill(lay, lead_mask(), face, rim, WHITE, sh)
        x0 = LEAD_X0
    if hp_row:
        B.hp_tag(lay, x0 + g["tag_xr"], g["tag_y"])
        B.hp_bar(lay, x0 + g["bar_x"], g["bar_y"], Mon("x", "", 1, 0, 1), bar_w(kind))
    return lay


def lip_art(gm):
    lay = L()
    fill(lay, lip_mask(gm["lead"]), NAVY, INK, NAVY_LIGHT, NAVY_DARK)
    return lay


SENT = {S_FACE: I_FACE, S_SH: I_FACE_SH, S_RIM: I_RIM}


def index_layer(lay, x0, y0, w, h, pal, sent=None):
    """Crop (x0, y0, w, h) of a layer into indices of pal (sentinels first)."""
    lut = {}
    for i, col in enumerate(pal):
        if i and col not in lut:
            lut[col] = i
    if sent:
        lut.update(sent)
    out = []
    for y in range(h):
        row = []
        for x in range(w):
            p = lay.get(x0 + x, y0 + y)
            if p is None:
                row.append(0)
            elif p in lut:
                row.append(lut[p])
            else:
                raise SystemExit("colour %s at %d,%d is not in the palette" % (p, x0 + x, y0 + y))
        out.append(row)
    return out


def pad8(n):
    return (n + 7) // 8 * 8


# ------------------------------------------------------------------ the frame, tabs and weave
def frame_box(left, top, w, h):
    """The box drawn around a window at tiles (left, top, w x h)."""
    return (left * 8 - 6, (left + w) * 8 + 5, top * 8 - 3, (top + h) * 8 + 2)


def frame_tiles():
    """Cut the 9 std-frame tiles from a box drawn around a 3 x 3 window and prove it rebuilds other sizes."""
    def draw(left, top, w, h):
        lay = L()
        x0, x1, y0, y1 = frame_box(left, top, w, h)
        fill(lay, poly_mask(x0, x1, y0, y1), WHITE, INK, WHITE, PANEL)
        return lay
    lay = draw(1, 1, 3, 3)
    pal = [(0, 0, 0), INK, WHITE, PANEL]
    cells = {0: (0, 0), 1: (1, 0), 2: (4, 0), 3: (0, 1), 4: (1, 1), 5: (4, 1), 6: (0, 4), 7: (1, 4), 8: (4, 4)}
    tiles = [index_layer(lay, cx * 8, cy * 8, 8, 8, pal) for _, (cx, cy) in sorted(cells.items())]
    for (left, top, w, h) in ((1, 17, 21, 2), (1, 15, 28, 4), (23, 9, 5, 4)):
        ref = draw(left, top, w, h)
        for ty in range(top - 1, top + h + 1):
            for tx in range(left - 1, left + w + 1):
                k = (0 if tx < left else 2 if tx >= left + w else 1) + \
                    (0 if ty < top else 6 if ty >= top + h else 3)
                t = tiles[k] if k != 4 else [[2] * 8 for _ in range(8)]
                for y in range(8):
                    for x in range(8):
                        want = ref.get(tx * 8 + x, ty * 8 + y)
                        got = pal[t[y][x]] if t[y][x] else None
                        if k == 4 and want is None:
                            continue
                        if want != got:
                            raise SystemExit("frame tiles do not rebuild the %dx%d box at %d,%d" % (w, h, tx, ty))
    return tiles, pal


TAB_ROLES = ["face", "rim", "hi", "sh", "label", "label_sh", "disc", "key"]
TAB_NORMAL = [NAVY, INK, NAVY_LIGHT, NAVY_DARK, WHITE, INK, WHITE, INK]
TAB_SELECTED = [GOLD, GOLD_DARK, GOLD_LIGHT, GOLD_DARK, INK, GOLD, WHITE, INK]


def tab_art(y0, key, label):
    """hint_tab drawn with one sentinel colour per role."""
    sent = [(3, 9, k) for k in range(len(TAB_ROLES))]
    keep = (B.NAVY, B.INK, B.NAVY_LIGHT, B.NAVY_DARK, B.WHITE)
    lay = L()
    # draw each part in its role colour: the tab body, the key disc, the label
    B.NAVY, B.INK, B.NAVY_LIGHT, B.NAVY_DARK = sent[0], sent[1], sent[2], sent[3]
    try:
        m = poly_mask(TAB_X0, TAB_X1, y0, y0 + 11, left=4, right=4, left_dir="<", right_dir=">")
        fill(lay, m, sent[0], sent[1], sent[2], sent[3])
        it, ib = y0 + 1, y0 + 10
        dy = B.centre_y(it, ib, 0, 7)
        x0 = TAB_X0
        ty = B.caps_y(it, ib)
        if key:
            lay.rect(x0 + 6, dy, x0 + 14, dy + 7, sent[6])
            for cx, cy in ((x0 + 6, dy), (x0 + 14, dy), (x0 + 6, dy + 7), (x0 + 14, dy + 7)):
                lay.set(cx, cy, sent[0])
            B.mini(lay, x0 + 9, dy + 1, key, sent[7])
            B.text(lay, x0 + 18, ty, label, sent[4], sent[5])
        else:
            # no key disc (CONFIRM is a cursor target, not a button hint): the label centred
            with B.grab() as pt:
                B.text(lay, (TAB_X0 + TAB_X1 + 1) // 2 - (twidth(label) + 1) // 2, ty, label, sent[4], sent[5])
            B.chk("party tab %s: label" % label, m, pt, B.caps_rows(ty))
            B.hchk("party tab %s: label" % label, m, pt)
    finally:
        B.NAVY, B.INK, B.NAVY_LIGHT, B.NAVY_DARK, B.WHITE = keep
    if not key:
        return lay, {s: i + 1 for i, s in enumerate(sent)}
    # same pixels as the mockup's hint_tab (checks spacing too)
    ref = L()
    B.hint_tab(ref, TAB_X0, y0, key, label, TAB_X1, who="party tab " + label)
    for y in range(y0, y0 + 12):
        for x in range(TAB_X0, TAB_X1 + 1):
            p, q = lay.get(x, y), ref.get(x, y)
            want = TAB_NORMAL[sent.index(p)] if p else None
            if want != q:
                raise SystemExit("tab %s differs from hint_tab at %d,%d" % (label, x, y))
    return lay, {s: i + 1 for i, s in enumerate(sent)}


def weave_tile():
    lay = L()
    B.weave(lay)
    return index_layer(lay, 0, 0, 8, 8, [(0, 0, 0), NAVY_DARK, NAVY])


# ------------------------------------------------------------------ windows
def windows(kind_pos, gm):
    """Window templates for one layout: [(bg, left, top, w, h, pal, base, dx, dy)] per slot + the lips."""
    slots, lips = [], []
    b0, b1 = BG0_SLOT_BASE, BG1_BASE[0]
    flip = 0
    for i, (kind, x, y) in enumerate(kind_pos):
        if kind == "lead":
            bg = 1
            left, right = x // 8, (x + LEAD_W - 1) // 8
            top, bot = y // 8, (y + LEAD_H - 1) // 8
        else:
            bg = flip
            flip ^= 1
            left, right = x // 8, (x + ROW_W - 1) // 8
            top, bot = y // 8, (y + ROW_H - 1) // 8
        w, h = right - left + 1, bot - top + 1
        if bg == 0:
            base, b0 = b0, b0 + w * h
        else:
            base, b1 = b1, b1 + w * h
        slots.append(dict(bg=bg, left=left, top=top, w=w, h=h, pal=SLOT_PAL0 + i, base=base,
                          dx=x - left * 8, dy=y - top * 8, kind=kind, x=x, y=y))
        if kind == "lead":
            lx0, lx1, lt, lb = gm["lead"]["lip"]
            ax0, ax1, ay0, ay1 = x + lx0, x + lx1, y + lt, y + lb
            l2, r2, t2, b2 = ax0 // 8, ax1 // 8, ay0 // 8, ay1 // 8
            lw, lh = r2 - l2 + 1, b2 - t2 + 1
            lips.append(dict(slot=i, bg=0, left=l2, top=t2, w=lw, h=lh, pal=PAL_LIP, base=b0,
                             dx=x + lx0 - l2 * 8, dy=ay0 - t2 * 8))
            b0 += lw * lh
    if b0 > BG0_SLOT_END:
        raise SystemExit("BG0 slot windows run past 0x%X (0x%X)" % (BG0_SLOT_END, b0))
    if b1 > BG1_END:
        raise SystemExit("BG1 slot windows run past 0x%X (0x%X)" % (BG1_END, b1))
    # no two windows on one BG may share a tile
    for bg in (0, 1):
        seen = {}
        for wnd in [s for s in slots if s["bg"] == bg] + [p for p in lips if p["bg"] == bg]:
            for ty in range(wnd["top"], wnd["top"] + wnd["h"]):
                for tx in range(wnd["left"], wnd["left"] + wnd["w"]):
                    if (tx, ty) in seen:
                        raise SystemExit("windows overlap on BG%d at tile %d,%d" % (bg, tx, ty))
                    seen[(tx, ty)] = 1
    return slots, lips


BG1_BASE = [0]   # set once the BG1 tab tiles are packed
BG1_END = 0x200  # BG1 uses char base 2 (0x8000); BG3 sits at char base 3 (0xC000)


# ------------------------------------------------------------------ the game's drawing, for the check
def game_slot(canvas, kind, x, y, mon, state, gm, arts, pill_sheet):
    """Draw one slot the way party_menu.c will: art in the slot palette, then name, Lv, HP, bar, pill."""
    g = gm[kind]
    face, sh, rim = dict(STATES)[state]
    pal = list(BASE)
    pal[I_FACE], pal[I_FACE_SH], pal[I_RIM] = face, sh, rim
    fg, nsh = NAME_LIGHT_BG[mon.gender]
    pal[I_NAME_FG], pal[I_NAME_SH] = fg, nsh
    lvl, _ = B.hp_level(mon.hp, mon.maxhp)
    _, n = B.hp_level(mon.hp, mon.maxhp, bar_w(kind))
    pal[I_HP_L], pal[I_HP_D] = HP[lvl]
    art = arts[(kind, True)]
    for yy, row in enumerate(art):
        for xx, v in enumerate(row):
            if v:
                canvas.set(x + xx, y + yy, pal[v])
    nx, ny = x + g["name_x"], y + g["name_y"]
    end = B.text(canvas, nx, ny, mon.name, fg, nsh)
    lv = B.lv_str(mon)
    if kind == "row":
        B.text(canvas, x + g["lv_r"] - twidth(lv), y + g["lv_y"], lv, INK, SHADE)
    else:
        B.text(canvas, x + g["lv_x"], y + g["lv_y"], lv, INK, SHADE)
    s = "%d/%d" % (mon.hp, mon.maxhp)
    bx, by = x + g["bar_x"], y + g["bar_y"]
    if n:
        canvas.rect(bx + 1, by + 1, bx + n, by + 3, pal[I_HP_D])
        canvas.hline(bx + 1, bx + n, by + 1, pal[I_HP_L])
    if kind == "row":
        B.text(canvas, x + g["hp_r"] - twidth(s), y + g["hp_y"], s, INK, SHADE)
    else:
        lx0, lx1, lt, lb = g["lip"]
        lp = arts["lip"]
        for yy, row in enumerate(lp):
            for xx, v in enumerate(row):
                if v:
                    canvas.set(x + lx0 + xx, y + lt + yy, LIP_PAL[v])
        B.text(canvas, x + g["hp_r"] - twidth(s), y + g["hp_y"], s, WHITE, INK)
    st = mon.status or ("fnt" if mon.hp <= 0 else None)
    if st:
        k = PILL_ORDER.index(st)
        px, py = end + g["pill_dx"], y + g["pill_y"]
        for yy in range(16):
            for xx in range(32):
                v = pill_sheet[k * 16 + yy][xx]
                if v:
                    canvas.set(px + xx, py + yy, PILL_PAL[v])


PILL_ORDER = ["psn", "tox", "par", "slp", "brn", "frz", "frb", "fnt", "pkrs"]   # enum OrchidStatusIcon
PILL_PAL = []


def load_pills():
    im = Image.open(P("graphics", "battle_interface", "orchid_status_pills.png"))
    pal = im.getpalette()
    PILL_PAL[:] = [tuple(pal[i * 3:i * 3 + 3]) for i in range(16)]
    px = im.load()
    return [[px[x, y] for x in range(32)] for y in range(im.size[1])]


def mock_ui(cursor):
    """party_screen's ui layer (no icons, no backdrop)."""
    B.ROUND_UI = False
    ui = L()
    icons = Image.new("RGBA", (W, H), (0, 0, 0, 0))
    B.party_lead(icons, ui, B.PARTY[0], cursor == 0, "S1")
    for i, mon in enumerate(B.PARTY[1:]):
        B.party_row(icons, ui, 1 + i * 27, mon, cursor == i + 1, "S1", i + 1)
    return ui


def check_party(gm, arts, pills, out_dir=None):
    for cursor in (0, 2):
        ref = mock_ui(cursor)
        got = L()
        for i, ((kind, x, y), mon) in enumerate(zip(LAYOUTS["SINGLE"], B.PARTY)):
            game_slot(got, kind, x, y, mon, "SELECTED" if i == cursor else "NORMAL", gm, arts, pills)
        bad = [(x, y) for y in range(136) for x in range(W) if got.get(x, y) != ref.get(x, y)]
        if bad:
            if out_dir:
                got.im.save(os.path.join(out_dir, "party_got.png"))
                ref.im.save(os.path.join(out_dir, "party_ref.png"))
            raise SystemExit("party slots differ from the mockup at %d pixels, first %s" % (len(bad), bad[:5]))
    print("party slots match the mockup (cursor 0 and 2)")


# ------------------------------------------------------------------ files
def write_png(rows, path, pal):
    h, w = len(rows), len(rows[0])
    im = Image.new("P", (w, h), 0)
    px = im.load()
    for y in range(h):
        for x in range(w):
            px[x, y] = rows[y][x]
    flat = [v for col in pal for v in col]
    im.putpalette(flat + [0] * (768 - len(flat)))
    im.save(path, transparency=0)
    print("wrote", os.path.relpath(path, ROOT))


def tiles_png(tiles, path, pal, per_row=16):
    n = len(tiles)
    cols = min(per_row, n)
    rows = (n + cols - 1) // cols
    grid = [[0] * (cols * 8) for _ in range(rows * 8)]
    for i, t in enumerate(tiles):
        ox, oy = (i % cols) * 8, (i // cols) * 8
        for y in range(8):
            for x in range(8):
                grid[oy + y][ox + x] = t[y][x]
    write_png(grid, path, pal)


def rgb555(col):
    r, g, b = col
    return "RGB(%d, %d, %d)" % (r >> 3, g >> 3, b >> 3)


def c_pal(pal):
    return "{" + ", ".join(rgb555(x) for x in (list(pal) + [(0, 0, 0)] * 16)[:16]) + "}"


def menu_text_palette():
    """BG palette 14/15 for the std windows (message, action popup, yes/no, ...): the TEXT_COLOR_* slots the
    game prints with (1 white fill, 2 text, 3 shadow, 4/5 red, 6/7 green, 8/9 field moves) and the gold pill
    ramp (10-12) used by the popup cursor. (Moved here from round 3's export_party.py.)"""
    k = KT.palette("orchid")
    std = [(255, 255, 255), (255, 255, 255), (98, 98, 98), (213, 213, 205), (230, 8, 8), (255, 189, 115),
           (32, 156, 8), (148, 246, 148), (49, 82, 205), (164, 197, 246)]
    p = [snap(x) for x in std] + [(0, 0, 0)] * 6
    p[1], p[2], p[3] = k[KT.WHITE], k[KT.INK], k[KT.PANEL_SHADE]
    p[8], p[9] = k[KT.ACCENT_DARK], k[KT.ACCENT_LIGHT]
    p[10], p[11], p[12] = k[KT.SELECT_DARK], k[KT.SELECT], k[KT.SELECT_LIGHT]
    return p


def pack_tab(lay, sentmap, y0, tiles, lut):
    """Cut a tab's cells (tile-aligned rect around it) into BG1 tiles; returns (left, top, w, h, tilemap)."""
    left, right = TAB_X0 // 8, TAB_X1 // 8
    top, bot = y0 // 8, (y0 + 11) // 8
    pal = [(0, 0, 0)] + [None] * 8
    entries = []
    for ty in range(top, bot + 1):
        for tx in range(left, right + 1):
            t = []
            for y in range(8):
                row = []
                for x in range(8):
                    p = lay.get(tx * 8 + x, ty * 8 + y)
                    row.append(sentmap[p] if p else 0)
                t.append(row)
            key = tuple(map(tuple, t))
            if key not in lut:
                lut[key] = len(tiles)
                tiles.append(t)
            entries.append(lut[key])
    return dict(left=left, top=top, w=right - left + 1, h=bot - top + 1, map=entries)


def main(argv):
    check_dir = argv[argv.index("--check") + 1] if "--check" in argv else None
    gm = geometry()
    pills = load_pills()
    arts = {}
    for kind, w, h in (("lead", LEAD_W, LEAD_H), ("row", ROW_W, ROW_H)):
        x0 = LEAD_X0 if kind == "lead" else ROW_X0
        for hp_row in (True, False):
            arts[(kind, hp_row)] = index_layer(slot_art(kind, gm, hp_row), x0, 0, w, h, BASE, SENT)
    lx0, lx1, lt, lb = gm["lead"]["lip"]
    arts["lip"] = index_layer(lip_art(gm), LEAD_X0 + lx0, lt, lx1 - lx0 + 1, lb - lt + 1, LIP_PAL)
    check_party(gm, arts, pills, check_dir)

    # BG1 tiles: blank, then the tabs
    tab_tiles, lut = [[[0] * 8 for _ in range(8)]], {}
    lut[tuple(map(tuple, tab_tiles[0]))] = 0
    tabs = {}
    for name, y0, label, key in (("Cancel", TAB_Y, "CANCEL", "B"), ("Confirm", TAB_CONFIRM_Y, "CONFIRM", None),
                                 ("CancelLow", TAB_CANCEL_LOW_Y, "CANCEL", "B")):
        lay, sentmap = tab_art(y0, key, label)
        tabs[name] = pack_tab(lay, sentmap, y0, tab_tiles, lut)
    BG1_BASE[0] = len(tab_tiles)
    wins = {k: windows(v, gm) for k, v in LAYOUTS.items()}

    # slot art sheet: each bitmap padded to whole tiles, stacked
    sheet, offs = [], {}
    for key in (("lead", True), ("lead", False), ("row", True), ("row", False), "lip"):
        a = arts[key]
        w8, h8 = pad8(len(a[0])), pad8(len(a))
        offs[key] = (len(sheet) // 8 * (ROW_SHEET_W // 8), w8, h8)
        for y in range(h8):
            row = (a[y] if y < len(a) else []) + [0] * ROW_SHEET_W
            sheet.append(row[:ROW_SHEET_W])
    SHEET_H[0] = len(sheet)
    if CHECK_ONLY:
        return
    write_png(sheet, os.path.join(GP, "orchid_bw2_slots.png"), BASE)
    tiles_png(tab_tiles, os.path.join(GP, "orchid_bw2_bg1.png"), [(0, 0, 0)] + TAB_NORMAL)
    ft, fpal = frame_tiles()
    tiles_png(ft, os.path.join(GP, "orchid_bw2_frame.png"), fpal)
    write_png(weave_tile(), os.path.join(GP, "orchid_bw2_weave.png"), [(0, 0, 0), NAVY_DARK, NAVY])
    write_header(gm, wins, tabs, len(tab_tiles), offs)
    preview(gm, arts, pills, wins, tabs, tab_tiles, ft, check_dir)


ROW_SHEET_W = 136      # the sheet is as wide as the widest bitmap (a row: 17 tiles)
SHEET_H = [0]
CHECK_ONLY = False


def write_header(gm, wins, tabs, n_bg1, offs):
    L_ = []
    A = L_.append
    A("// Generated by dev_scripts/orchid_ui/export_party_bw2.py (U1c). Do not edit.")
    A("#ifndef GUARD_DATA_PARTY_MENU_ORCHID_H")
    A("#define GUARD_DATA_PARTY_MENU_ORCHID_H")
    A("")
    A("// Slot window palette roles")
    for n, v in (("INK", I_INK), ("WHITE", I_WHITE), ("SHADE", I_SHADE), ("FACE", I_FACE), ("FACE_SH", I_FACE_SH),
                 ("RIM", I_RIM), ("GOLD", I_GOLD), ("GOLD_DARK", I_GOLD_DARK), ("TROUGH", I_TROUGH),
                 ("TROUGH_HI", I_TROUGH_HI), ("HP_LIGHT", I_HP_L), ("HP_DARK", I_HP_D), ("NAME_FG", I_NAME_FG),
                 ("NAME_SH", I_NAME_SH)):
        A("#define ORCHID_COL_%-10s %d" % (n, v))
    A("#define ORCHID_LIP_COL_INK   1")
    A("#define ORCHID_LIP_COL_WHITE 2")
    A("")
    A("// BG palettes")
    for n, v in (("BUTTON", PAL_BUTTON), ("BUTTON_SELECTED", PAL_BUTTON_SEL), ("LIP", PAL_LIP), ("GRID", PAL_WEAVE),
                 ("FRAME", PAL_FRAME)):
        A("#define ORCHID_PAL_%-16s %d" % (n, v))
    A("#define ORCHID_FRAME_TILE          0x%X" % FRAME_TILE)
    A("#define ORCHID_BG1_NUM_TILES       %d" % n_bg1)
    A("")
    A("// Slot art (orchid_bw2_slots.png, %d px wide): tile offset, width and height of each bitmap" % ROW_SHEET_W)
    A("#define ORCHID_SHEET_W %d" % ROW_SHEET_W)
    A("#define ORCHID_SHEET_H %d" % SHEET_H[0])
    for key, n in ((("lead", True), "LEAD"), (("lead", False), "LEAD_NOHP"), (("row", True), "ROW"),
                   (("row", False), "ROW_NOHP"), ("lip", "LIP")):
        t, w8, h8 = offs[key]
        A("#define ORCHID_ART_%s_Y %d   // rows from the sheet top" % (n, t // (ROW_SHEET_W // 8) * 8))
    A("#define ORCHID_LEAD_W %d" % LEAD_W)
    A("#define ORCHID_LEAD_H %d" % LEAD_H)
    A("#define ORCHID_ROW_W  %d" % ROW_W)
    A("#define ORCHID_ROW_H  %d" % ROW_H)
    lx0, lx1, lt, lb = gm["lead"]["lip"]
    A("#define ORCHID_LIP_W  %d" % (lx1 - lx0 + 1))
    A("#define ORCHID_LIP_H  %d" % (lb - lt + 1))
    A("")
    A("// Positions inside a slot's art (x from its left edge, y from its top row). *_R = right edge (exclusive).")
    for kind, K in (("lead", "LEAD"), ("row", "ROW")):
        g = gm[kind]
        for n in ("name_x", "name_y", "pill_dx", "pill_y", "lv_x", "lv_r", "lv_y", "hp_r", "hp_y", "bar_x", "bar_y"):
            if n in g:
                A("#define ORCHID_%s_%-8s %d" % (K, n.upper(), g[n]))
        # the icon: mon icons are 32x32 OBJs placed by their centre; typical icons fill rows 6..30 and start
        # 4 px in, so centre them on the mockup's icon area
        cx = g["icon_l"] - 4 + 16
        cy = (g["icon_t"] + g["icon_b"]) // 2 - 18 + 16
        A("#define ORCHID_%s_ICON_X   %d" % (K, cx))
        A("#define ORCHID_%s_ICON_Y   %d" % (K, cy))
        A("#define ORCHID_%s_HOLD_X   %d" % (K, cx + 8))
        A("#define ORCHID_%s_HOLD_Y   %d" % (K, cy + 9))
        nm = name_limit(kind, g)
        A("#define ORCHID_%s_NAME_MAX %d   // name width with no pill" % (K, nm[0]))
        A("#define ORCHID_%s_NAME_MAX_PILL %d" % (K, nm[1]))
    dcx, dy = lead_desc(gm["lead"])
    A("#define ORCHID_LEAD_DESC_CX %d   // a lead's description word: centre x, text y" % dcx)
    A("#define ORCHID_LEAD_DESC_Y  %d" % dy)
    A("#define ORCHID_LIP_X %d   // lip's left edge in the lead art" % lx0)
    A("#define ORCHID_LIP_Y %d" % lt)
    A("#define ORCHID_LEAD_BAR_W %d" % bar_w("lead"))
    A("#define ORCHID_ROW_BAR_W  %d" % bar_w("row"))
    A("")
    A("enum { ORCHID_SLOT_%s, ORCHID_SLOT_STATE_COUNT };" % ", ORCHID_SLOT_".join(n for n, _ in STATES))
    A("enum { ORCHID_NAME_NONE, ORCHID_NAME_MALE, ORCHID_NAME_FEMALE };")
    A("")
    A("static const u16 sOrchidSlotBasePal[16] = %s;" % c_pal(BASE))
    A("// face, face shade, outline per ORCHID_SLOT_*")
    A("static const u16 sOrchidSlotStates[ORCHID_SLOT_STATE_COUNT][3] = {")
    for n, (f, s, r) in STATES:
        A("    {%s, %s, %s}, // %s" % (rgb555(f), rgb555(s), rgb555(r), n))
    A("};")
    A("// name colour, shadow per ORCHID_NAME_*")
    A("static const u16 sOrchidSlotNames[3][2] = {")
    for gnd in GENDERS:
        f, s = NAME_LIGHT_BG[gnd]
        A("    {%s, %s}," % (rgb555(f), rgb555(s)))
    A("};")
    A("// HP bar (light, dark): green / yellow / red")
    A("static const u16 sOrchidHpRamps[3][2] = {")
    for k in ("g", "y", "r"):
        A("    {%s, %s}," % (rgb555(HP[k][0]), rgb555(HP[k][1])))
    A("};")
    A("static const u16 sOrchidLipPal[16] = %s;" % c_pal(LIP_PAL))
    A("static const u16 sOrchidButtonPals[2][16] = {%s, %s};" % (c_pal([(0, 0, 0)] + TAB_NORMAL),
                                                                 c_pal([(0, 0, 0)] + TAB_SELECTED)))
    A("static const u16 sOrchidGridPal[16] = %s;" % c_pal([(0, 0, 0), NAVY_DARK, NAVY]))
    A("static const u16 sOrchidFramePal[16] = %s;" % c_pal([(0, 0, 0), INK, WHITE, PANEL]))
    A("")
    A("// BG1 tab tilemaps (tile numbers; palette set at runtime), left / top / width / height")
    for name, t in tabs.items():
        A("#define ORCHID_TAB_%s_LEFT %d" % (name.upper(), t["left"]))
        A("#define ORCHID_TAB_%s_TOP  %d" % (name.upper(), t["top"]))
        A("#define ORCHID_TAB_%s_W    %d" % (name.upper(), t["w"]))
        A("#define ORCHID_TAB_%s_H    %d" % (name.upper(), t["h"]))
        A("static const u16 sOrchidTab%s[%d] = {%s};" % (name, len(t["map"]), ", ".join("0x%04X" % v for v in t["map"])))
    A("")
    A("// Std window text palette (BG 14 / 15): TEXT_COLOR_* slots in Orchid colours + gold pill 10-12.")
    A("static const u16 sOrchidMenuTextPal[16] = %s;" % c_pal(menu_text_palette()))
    A("#define ORCHID_MENU_PILL_SHADE  10")
    A("#define ORCHID_MENU_PILL_FACE   11")
    A("#define ORCHID_MENU_PILL_LIGHT  12")
    A("")
    A("// Slot windows. Leads go on BG1, rows alternate BG0 / BG1, so neighbours never share a tile on one BG;")
    A("// art offset = where the slot's art starts inside its window. The lead's lip is a window of its own.")
    A("struct OrchidSlotPlace { u8 dx, dy; };")
    A("struct OrchidLipWindow { u8 slot; struct WindowTemplate tmpl; u8 dx, dy; };")
    names = {"SINGLE": "Single", "DOUBLE": "Double", "MULTI_SHOWCASE": "ShowcaseMulti"}
    for lay_name, (slots, lips) in wins.items():
        if lay_name == "MULTI":
            continue
        n = names[lay_name]
        A("static const struct WindowTemplate s%sPartyMenuWindowTemplate[] =" % n)
        A("{")
        for i, s in enumerate(slots):
            A("    {.bg = %d, .tilemapLeft = %d, .tilemapTop = %d, .width = %d, .height = %d, .paletteNum = %d, "
              ".baseBlock = 0x%X}, // mon %d (%s)" % (s["bg"], s["left"], s["top"], s["w"], s["h"], s["pal"],
                                                     s["base"], i + 1, s["kind"]))
        A("    [WIN_MSG] = {.bg = 2, .tilemapLeft = 1, .tilemapTop = 15, .width = 28, .height = 4, .paletteNum = 14, "
          ".baseBlock = 0x1DF},")
        A("    DUMMY_WIN_TEMPLATE")
        A("};")
        A("static const struct OrchidSlotPlace s%sPartySlotPlaces[PARTY_SIZE] = {%s};" % (
            n, ", ".join("{%d, %d}" % (s["dx"], s["dy"]) for s in slots)))
        A("static const struct OrchidLipWindow s%sPartyLips[] = {" % n)
        for p in lips:
            A("    {%d, {.bg = %d, .tilemapLeft = %d, .tilemapTop = %d, .width = %d, .height = %d, .paletteNum = %d, "
              ".baseBlock = 0x%X}, %d, %d}," % (p["slot"], p["bg"], p["left"], p["top"], p["w"], p["h"], p["pal"],
                                                p["base"], p["dx"], p["dy"]))
        A("};")
    A("")
    A("#endif // GUARD_DATA_PARTY_MENU_ORCHID_H")
    path = P("src", "data", "party_menu_orchid.h")
    with open(path, "w") as f:
        f.write("\n".join(L_) + "\n")
    print("wrote", os.path.relpath(path, ROOT))


def lead_desc(g):
    """Where a lead's description word goes (no HP row): centred in the rows the HP row and lip used."""
    lx0, lx1, lt, lb = g["lip"]
    top, bot = g["tag_y"], lb
    y = B.caps_y(top, bot)
    m = lead_mask()
    inner = m - B.edge_of(m)
    rows = range(y + 4, y + 12)
    left = max(min(x for (x, yy) in inner if yy == r) for r in rows) - LEAD_X0
    right = min(max(x for (x, yy) in inner if yy == r) for r in rows) - LEAD_X0
    return (left + right + 1) // 2, y


def name_limit(kind, g):
    """Widest name that keeps clear of the Lv (rows) / the slot's point (lead), without and with a pill."""
    widest_pill = max(B.pill_w(s) for s in ("psn", "tox", "par", "slp", "brn", "frz", "frb", "fnt"))
    if kind == "row":
        lv_left = g["lv_r"] - twidth("\x01" + "100")
        free = lv_left - 3 - g["name_x"]
    else:
        m = lead_mask()
        rows = range(g["name_y"] + 4, g["name_y"] + 12)
        inner = m - B.edge_of(m)
        right = min(max(x for (x, y) in inner if y == r) for r in rows) - LEAD_X0
        free = right - 2 - g["name_x"]
    return free, free - g["pill_dx"] - widest_pill


def preview(gm, arts, pills, wins, tabs, tab_tiles, ft, out_dir):
    """The singles screen as the game will draw it (no icons), for a look."""
    if not out_dir:
        return
    lay = L()
    B.weave(lay)
    for i, ((kind, x, y), mon) in enumerate(zip(LAYOUTS["SINGLE"], B.PARTY)):
        game_slot(lay, kind, x, y, mon, "SELECTED" if i == 0 else "NORMAL", gm, arts, pills)
    x0, x1, y0, y1 = MSG_BOX
    fill(lay, poly_mask(x0, x1, y0, y1), WHITE, INK, WHITE, PANEL)
    B.text(lay, 8, 136 + 1, "Choose a POKéMON.", INK, SHADE, font="normal")
    B.hint_tab(lay, TAB_X0, TAB_Y, "B", "CANCEL", TAB_X1, who="preview tab")
    lay.im.resize((W * 3, H * 3), Image.NEAREST).save(os.path.join(out_dir, "party_game.png"))
    for lname in ("DOUBLE", "MULTI_SHOWCASE"):
        d = L()
        B.weave(d)
        for i, (kind, x, y) in enumerate(LAYOUTS[lname]):
            game_slot(d, kind, x, y, B.PARTY[i], "NORMAL", gm, arts, pills)
        d.im.resize((W * 3, H * 3), Image.NEAREST).save(os.path.join(out_dir, "party_game_%s.png" % lname.lower()))
    print("previews in", out_dir)


if __name__ == "__main__":
    main(sys.argv)
    bad = [x for x in B.CHECKS if not x["ok"]]
    print("spacing checks:", len(B.CHECKS), "failing:", len(bad))
    for x in bad[:10]:
        print("  FAIL", x)
    if bad:
        sys.exit(1)
