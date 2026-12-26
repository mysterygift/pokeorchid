"""
U1i: export the P3 party screen (mock_save_party_bw2.card, style "P3": the owner's pick 2026-12-26) to game
assets. Replaces U1c's lead + strips (mock_battle_bw2.party_lead / party_row) in every layout.

Six cards, two columns, the right column half a card lower, both ends pointed. A card never shares a tile
column with the other column, but two cards in one column share a tile row, so card rows alternate between
BG0 and BG1. Each card is its own window with its own palette (state + name gender + HP ramp). Every layout
(singles, doubles, multi, showcase) uses the same six places: in doubles the top two are the battlers.

Writes (repo root):
  graphics/party_menu/orchid_bw2_slots.png   card art: with the HP row, then without (role indices, PAL_* below)
  graphics/party_menu/orchid_bw2_bg1.png     BG1 tiles: blank tile 0, the CANCEL / CONFIRM tabs
  graphics/party_menu/orchid_bw2_frame.png   the 9 popup frame tiles (BG0 0x4F, palette 13)
  graphics/party_menu/orchid_bw2_weave.png   BG3 backdrop tile
  src/data/party_menu_orchid.h               palettes, tab tilemaps, layout constants and the window template

Every card is rebuilt the way party_menu.c draws it (art, then text, bar and pill at the exported positions) and
compared pixel for pixel with the mockup; the no-HP card (ABLE / NOT ABLE ...) is spacing-checked here.

usage: export_party_bw2.py [--check OUT_DIR]
"""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mock_battle_bw2 as B  # noqa: E402
from mock_battle_bw2 import (L, W, H, INK, WHITE, PANEL, SHADE, NAVY, NAVY_DARK, NAVY_LIGHT, GOLD,  # noqa: E402
                             GOLD_DARK, GOLD_LIGHT, TROUGH, TROUGH_HI, HP, NAME_LIGHT_BG, poly_mask, fill, c,
                             twidth, Mon)
import mock_save_party_bw2 as M  # noqa: E402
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
# BG palettes
PAL_BUTTON, PAL_BUTTON_SEL, PAL_WEAVE, PAL_FRAME = 1, 2, 11, 13
SLOT_PAL0 = 3                        # slots use 3..8
FRAME_TILE = 0x4F
BG0_SLOT_BASE = 0x63                 # BG0 tiles up to 0x1DE are the slots' (WIN_MSG starts at 0x1DF)
BG0_SLOT_END = 0x1DF


# sentinel colours used while drawing the card art (they become the role indices)
S_FACE, S_SH, S_RIM = (1, 2, 3), (1, 2, 5), (1, 2, 7)
SENT = {S_FACE: I_FACE, S_SH: I_FACE_SH, S_RIM: I_RIM}

# ------------------------------------------------------------------ geometry (mock_save_party_bw2.p3_*)
CARD_W, CARD_H = M.P3_W, M.P3_H
G = M.p3_geom()
PLACES = [M.p3_xy(k) for k in range(6)]
TAB_X0, TAB_X1 = 185, 237
MSG_BOX = (2, 181, 133, 154)         # the default party message window (1, 17, 21 x 2) inside the frame
TAB_Y, TAB_CONFIRM_Y, TAB_CANCEL_LOW_Y = 138, 131, 145


TAB_ROLES = ["face", "rim", "hi", "sh", "label", "label_sh", "disc", "key"]
TAB_NORMAL = [NAVY, INK, NAVY_LIGHT, NAVY_DARK, WHITE, INK, WHITE, INK]
TAB_SELECTED = [GOLD, GOLD_DARK, GOLD_LIGHT, GOLD_DARK, INK, GOLD, WHITE, INK]


# ------------------------------------------------------------------ art
def card_art(hp_row, sentinel=True):
    """The static art of a card at (0, 0): the card, and the HP tag and empty bar."""
    lay = L()
    face, sh, rim = (S_FACE, S_SH, S_RIM) if sentinel else (WHITE, PANEL, INK)
    fill(lay, M.p3_mask(0, 0), face, rim, WHITE, sh)
    if hp_row:
        B.hp_tag(lay, G["tag_xr"], G["tag_y"])
        B.hp_bar(lay, G["bar_x"], G["bar_y"], Mon("x", "", 1, 0, 1), G["bar_w"])
    return lay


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


def load_pills():
    im = Image.open(P("graphics", "battle_interface", "orchid_status_pills.png"))
    pal = im.getpalette()
    PILL_PAL[:] = [tuple(pal[i * 3:i * 3 + 3]) for i in range(16)]
    px = im.load()
    return [[px[x, y] for x in range(32)] for y in range(im.size[1])]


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


# ------------------------------------------------------------------ windows
def windows():
    """One window per card: [(bg, left, top, w, h, pal, base, dx, dy)]. Card rows alternate BG0 / BG1."""
    slots = []
    b0, b1 = BG0_SLOT_BASE, BG1_BASE[0]
    for k, (x, y) in enumerate(PLACES):
        bg = (k // 2) % 2
        left, right = x // 8, (x + CARD_W - 1) // 8
        top, bot = y // 8, (y + CARD_H - 1) // 8
        w, h = right - left + 1, bot - top + 1
        if bg == 0:
            base, b0 = b0, b0 + w * h
        else:
            base, b1 = b1, b1 + w * h
        slots.append(dict(bg=bg, left=left, top=top, w=w, h=h, pal=SLOT_PAL0 + k, base=base,
                          dx=x - left * 8, dy=y - top * 8, x=x, y=y))
    if b0 > BG0_SLOT_END:
        raise SystemExit("BG0 card windows run past 0x%X (0x%X)" % (BG0_SLOT_END, b0))
    if b1 > BG1_END:
        raise SystemExit("BG1 card windows run past 0x%X (0x%X)" % (BG1_END, b1))
    for bg in (0, 1):                # no two windows on one BG may share a tile
        seen = set()
        for wnd in [s for s in slots if s["bg"] == bg]:
            for ty in range(wnd["top"], wnd["top"] + wnd["h"]):
                for tx in range(wnd["left"], wnd["left"] + wnd["w"]):
                    if (tx, ty) in seen:
                        raise SystemExit("windows overlap on BG%d at tile %d,%d" % (bg, tx, ty))
                    seen.add((tx, ty))
    # the cards clear the message box frame and the CANCEL tab
    for (x, y) in PLACES:
        if y + CARD_H - 1 > MSG_BOX[2] - 3:
            raise SystemExit("a card at y %d comes within 2 px of the message box (%d)" % (y, MSG_BOX[2]))
    return slots


BG1_BASE = [0]   # set once the BG1 tab tiles are packed
BG1_END = 0x200  # BG1 uses char base 2 (0x8000); BG3 sits at char base 3 (0xC000)


# ------------------------------------------------------------------ the game's drawing, for the check
def game_card(canvas, x, y, mon, state, arts, pill_sheet, desc=None):
    """Draw one card the way party_menu.c will: art in the card palette, then name, Lv, HP, bar, pill."""
    face, sh, rim = dict(STATES)[state]
    pal = list(BASE)
    pal[I_FACE], pal[I_FACE_SH], pal[I_RIM] = face, sh, rim
    fg, nsh = NAME_LIGHT_BG[mon.gender]
    pal[I_NAME_FG], pal[I_NAME_SH] = fg, nsh
    lvl, _ = B.hp_level(mon.hp, mon.maxhp)
    _, n = B.hp_level(mon.hp, mon.maxhp, G["bar_w"])
    pal[I_HP_L], pal[I_HP_D] = HP[lvl]
    for yy, row in enumerate(arts[desc is None]):
        for xx, v in enumerate(row):
            if v:
                canvas.set(x + xx, y + yy, pal[v])
    parts = {}
    with B.grab() as parts["name"]:
        end = B.text(canvas, x + G["name_x"], y + G["name_y"], mon.name, fg, nsh)
    with B.grab() as parts["lv"]:
        B.text(canvas, x + G["lv_x"], y + G["lv_y"], B.lv_str(mon), INK, SHADE)
    if desc is None:
        bx, by = x + G["bar_x"], y + G["bar_y"]
        if n:
            canvas.rect(bx + 1, by + 1, bx + n, by + 3, pal[I_HP_D])
            canvas.hline(bx + 1, bx + n, by + 1, pal[I_HP_L])
        s = "%d/%d" % (mon.hp, mon.maxhp)
        B.text(canvas, x + G["hp_r"] - twidth(s), y + G["hp_y"], s, INK, SHADE)
    else:
        # GetFontIdToFit(desc, FONT_SMALL, 0, room): narrower fonts until it clears the Lv by DESC_GAP
        room = G["desc_r"] - (x + G["lv_x"] + twidth(B.lv_str(mon)) + DESC_GAP - x)
        font = next((f for f in ("small", "small_narrow") if twidth(desc, f) <= room), "small_narrower")
        with B.grab() as parts["desc"]:
            B.text(canvas, x + G["desc_r"] - twidth(desc, font), y + G["desc_y"], desc, INK, SHADE, font=font)
    st = mon.status or ("fnt" if mon.hp <= 0 else None)
    parts["pill"] = set()
    if st:
        k = PILL_ORDER.index(st)
        px, py = end + G["pill_dx"], y + G["pill_y"]
        for yy in range(16):
            for xx in range(32):
                v = pill_sheet[k * 16 + yy][xx]
                if v:
                    canvas.set(px + xx, py + yy, PILL_PAL[v])
                    parts["pill"].add((px + xx, py + yy))
    return parts


DESC_GAP = 3                         # the description keeps this far from the Lv (else a narrower font)
# party_menu.h sDescriptionStringTable
DESC_WORDS = ["No use.", "ABLE", "FIRST", "SECOND", "THIRD", "FOURTH", "NOT ABLE", "ABLE!", "NOT ABLE!",
              "LEARNED", "HAVE", "DON'T HAVE"]
PILL_ORDER = ["psn", "tox", "par", "slp", "brn", "frz", "frb", "fnt", "pkrs"]   # enum OrchidStatusIcon
PILL_PAL = []


def mock_ui(cursor):
    """The P3 mockup's card layer (no icons, no backdrop)."""
    ui = L()
    icons = Image.new("RGBA", (W, H), (0, 0, 0, 0))
    for k, mon in enumerate(M.PARTY):
        M.card(icons, ui, k, mon, cursor == k, "P3")
    return ui


def check_party(arts, pills, out_dir=None):
    for cursor in (0, 3):
        ref = mock_ui(cursor)
        got = L()
        for k, ((x, y), mon) in enumerate(zip(PLACES, M.PARTY)):
            game_card(got, x, y, mon, "SELECTED" if k == cursor else "NORMAL", arts, pills)
        bad = [(x, y) for y in range(MSG_BOX[2]) for x in range(W) if got.get(x, y) != ref.get(x, y)]
        if bad:
            if out_dir:
                got.im.save(os.path.join(out_dir, "party_got.png"))
                ref.im.save(os.path.join(out_dir, "party_ref.png"))
            raise SystemExit("party cards differ from the mockup at %d pixels, first %s" % (len(bad), bad[:5]))
    print("party cards match the mockup (cursor 0 and 3)")
    # the no-HP card: the description word in place of the numbers, clear of the name, pill and Lv
    lv100 = Mon("x", "Poochyena", 100, 1, 1, "M", "fnt")
    for word in DESC_WORDS:
        for k, mon in enumerate(M.PARTY + [lv100]):
            x, y = PLACES[k % 6]
            lay = L()
            parts = game_card(lay, x, y, mon, "NORMAL", arts, pills, desc=word)
            m = M.p3_mask(x, y)
            who = "no-HP card %d %s" % (k, word)
            B.chk(who, m, parts["desc"], centre=False)
            B.apart(who + ": name / pill / description / Lv", parts["name"], parts["pill"], parts["desc"], parts["lv"])
    print("no-HP cards checked with every description word")


def main(argv):
    check_dir = argv[argv.index("--check") + 1] if "--check" in argv else None
    if check_dir:
        os.makedirs(check_dir, exist_ok=True)
    pills = load_pills()
    arts = {hp: index_layer(card_art(hp), 0, 0, CARD_W, CARD_H, BASE, SENT) for hp in (True, False)}
    check_party(arts, pills, check_dir)

    # BG1 tiles: blank, then the tabs
    tab_tiles, lut = [[[0] * 8 for _ in range(8)]], {}
    lut[tuple(map(tuple, tab_tiles[0]))] = 0
    tabs = {}
    for name, y0, label, key in (("Cancel", TAB_Y, "CANCEL", "B"), ("Confirm", TAB_CONFIRM_Y, "CONFIRM", None),
                                 ("CancelLow", TAB_CANCEL_LOW_Y, "CANCEL", "B")):
        lay, sentmap = tab_art(y0, key, label)
        tabs[name] = pack_tab(lay, sentmap, y0, tab_tiles, lut)
    BG1_BASE[0] = len(tab_tiles)
    wins = windows()

    # card art sheet: with the HP row, then without, each padded to whole tiles
    w8, h8 = pad8(CARD_W), pad8(CARD_H)
    sheet = []
    for hp in (True, False):
        a = arts[hp]
        for y in range(h8):
            sheet.append(((a[y] if y < len(a) else []) + [0] * w8)[:w8])
    if check_dir:
        preview(arts, pills, tab_tiles, check_dir)
        return
    write_png(sheet, os.path.join(GP, "orchid_bw2_slots.png"), BASE)
    tiles_png(tab_tiles, os.path.join(GP, "orchid_bw2_bg1.png"), [(0, 0, 0)] + TAB_NORMAL)
    ft, fpal = frame_tiles()
    tiles_png(ft, os.path.join(GP, "orchid_bw2_frame.png"), fpal)
    write_png(weave_tile(), os.path.join(GP, "orchid_bw2_weave.png"), [(0, 0, 0), NAVY_DARK, NAVY])
    write_header(wins, tabs, len(tab_tiles), w8, len(sheet), h8)


def name_limit():
    """Widest name that keeps 2 px clear of the card's right point, without and with the widest pill."""
    widest_pill = max(B.pill_w(s) for s in ("psn", "tox", "par", "slp", "brn", "frz", "frb", "fnt"))
    m = M.p3_mask(0, 0)
    inner = m - B.edge_of(m)
    rows = range(G["name_y"] + 4, G["name_y"] + 12)
    right = min(max(x for (x, y) in inner if y == r) for r in rows)
    free = right - 2 - G["name_x"]
    return free, free - G["pill_dx"] - widest_pill


def write_header(wins, tabs, n_bg1, sheet_w, sheet_h, slot_h8):
    L_ = []
    A = L_.append
    A("// Generated by dev_scripts/orchid_ui/export_party_bw2.py (U1i, P3 cards). Do not edit.")
    A("#ifndef GUARD_DATA_PARTY_MENU_ORCHID_H")
    A("#define GUARD_DATA_PARTY_MENU_ORCHID_H")
    A("")
    A("// Card window palette roles")
    for n, v in (("INK", I_INK), ("WHITE", I_WHITE), ("SHADE", I_SHADE), ("FACE", I_FACE), ("FACE_SH", I_FACE_SH),
                 ("RIM", I_RIM), ("GOLD", I_GOLD), ("GOLD_DARK", I_GOLD_DARK), ("TROUGH", I_TROUGH),
                 ("TROUGH_HI", I_TROUGH_HI), ("HP_LIGHT", I_HP_L), ("HP_DARK", I_HP_D), ("NAME_FG", I_NAME_FG),
                 ("NAME_SH", I_NAME_SH)):
        A("#define ORCHID_COL_%-10s %d" % (n, v))
    A("")
    A("// BG palettes")
    for n, v in (("BUTTON", PAL_BUTTON), ("BUTTON_SELECTED", PAL_BUTTON_SEL), ("GRID", PAL_WEAVE),
                 ("FRAME", PAL_FRAME)):
        A("#define ORCHID_PAL_%-16s %d" % (n, v))
    A("#define ORCHID_FRAME_TILE          0x%X" % FRAME_TILE)
    A("#define ORCHID_BG1_NUM_TILES       %d" % n_bg1)
    A("")
    A("// Card art (orchid_bw2_slots.png): with the HP row at the top, without it below")
    A("#define ORCHID_SHEET_W %d" % sheet_w)
    A("#define ORCHID_SHEET_H %d" % sheet_h)
    A("#define ORCHID_ART_CARD_Y      0")
    A("#define ORCHID_ART_CARD_NOHP_Y %d" % slot_h8)
    A("#define ORCHID_CARD_W %d" % CARD_W)
    A("#define ORCHID_CARD_H %d" % CARD_H)
    A("")
    A("// Positions inside a card (x from its left edge, y from its top row). *_R = right edge (exclusive).")
    for n in ("name_x", "name_y", "pill_dx", "pill_y", "lv_x", "lv_y", "hp_r", "hp_y", "bar_x", "bar_y", "bar_w",
              "desc_r", "desc_y"):
        A("#define ORCHID_CARD_%-8s %d" % (n.upper(), G[n]))
    A("#define ORCHID_CARD_DESC_GAP %d   // description to the Lv, else a narrower font" % DESC_GAP)
    # the icon: mon icons are 32x32 OBJs placed by their centre; typical icons fill rows 6..30 and start 4 px in,
    # so centre them on the mockup's icon area
    cx = G["icon_x"] - 4 + 16
    cy = (G["icon_t"] + G["icon_b"]) // 2 - 18 + 16
    A("#define ORCHID_CARD_ICON_X   %d" % cx)
    A("#define ORCHID_CARD_ICON_Y   %d" % cy)
    A("#define ORCHID_CARD_HOLD_X   %d" % (cx + 8))
    A("#define ORCHID_CARD_HOLD_Y   %d" % (cy + 9))
    nm = name_limit()
    A("#define ORCHID_CARD_NAME_MAX %d   // name width with no pill" % nm[0])
    A("#define ORCHID_CARD_NAME_MAX_PILL %d" % nm[1])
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
    A("// Card windows, the same in every layout. Card rows alternate BG0 / BG1, so cards in one column never")
    A("// share a tile on one BG; art offset = where the card starts inside its window.")
    A("struct OrchidSlotPlace { u8 dx, dy; };")
    A("static const struct WindowTemplate sPartyMenuWindowTemplate[] =")
    A("{")
    for k, s in enumerate(wins):
        A("    {.bg = %d, .tilemapLeft = %d, .tilemapTop = %d, .width = %d, .height = %d, .paletteNum = %d, "
          ".baseBlock = 0x%X}, // mon %d" % (s["bg"], s["left"], s["top"], s["w"], s["h"], s["pal"], s["base"], k + 1))
    A("    [WIN_MSG] = {.bg = 2, .tilemapLeft = 1, .tilemapTop = 15, .width = 28, .height = 4, .paletteNum = 14, "
      ".baseBlock = 0x1DF},")
    A("    DUMMY_WIN_TEMPLATE")
    A("};")
    A("static const struct OrchidSlotPlace sPartySlotPlaces[PARTY_SIZE] = {%s};" % (
        ", ".join("{%d, %d}" % (s["dx"], s["dy"]) for s in wins)))
    A("")
    A("#endif // GUARD_DATA_PARTY_MENU_ORCHID_H")
    path = P("src", "data", "party_menu_orchid.h")
    with open(path, "w") as f:
        f.write("\n".join(L_) + "\n")
    print("wrote", os.path.relpath(path, ROOT))


def preview(arts, pills, tab_tiles, out_dir):
    """The screen as the game will draw it (no icons), with and without the HP rows, for a look."""
    for desc, fn in ((None, "party_game.png"), ("DON'T HAVE", "party_game_nohp.png")):
        lay = L()
        B.weave(lay)
        for k, ((x, y), mon) in enumerate(zip(PLACES, M.PARTY)):
            game_card(lay, x, y, mon, "SELECTED" if k == 1 else "NORMAL", arts, pills, desc)
        x0, x1, y0, y1 = MSG_BOX
        fill(lay, poly_mask(x0, x1, y0, y1), WHITE, INK, WHITE, PANEL)
        B.text(lay, 8, 136 + 1, "Choose a POKéMON.", INK, SHADE, font="normal")
        B.hint_tab(lay, TAB_X0, TAB_Y, "B", "CANCEL", TAB_X1, who="preview tab")
        lay.im.resize((W * 3, H * 3), Image.NEAREST).save(os.path.join(out_dir, fn))
    print("previews in", out_dir)


if __name__ == "__main__":
    main(sys.argv)
    bad = [x for x in B.CHECKS if not x["ok"]]
    print("spacing checks:", len(B.CHECKS), "failing:", len(bad))
    for x in bad[:10]:
        print("  FAIL", x)
    if bad:
        sys.exit(1)
