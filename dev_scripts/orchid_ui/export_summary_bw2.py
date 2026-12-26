"""
U1c part 2: export the approved BW2 summary screen (mock_battle_bw2.summary_page / summary_moves, look V3,
status S1) to game assets. Replaces round 3's export_summary.py.

Every layer is drawn by the mockup's own functions with the runtime pieces stubbed out (text that changes per
Pokemon, the picture, type icons, the category tag, the status pill, the NEW tag, nature marks, bar fills), so
the ROM art is the mockup art pixel for pixel. The stubbed calls are recorded, and their positions become the
OSUM_* constants the C code prints and places sprites at.

Layers (same split as round 3, so the slide and the cursor code stay):
  BG3   the navy weave (one tile)
  BG1   rail (rows 0-2: tabs or the learn question, plus the dais's top row), body (rows 3-19: the left column,
        and the move tray when it shows), button hints patched into rows 17-19
  BG2   the page art right of x 104 (cols 13-29, rows 2-19); the moves page is cut into tile rows, each with nine
        variants (state of the strip above x state of the strip below: normal / cursor / picked up)
  BG0   the text windows (pokemon_summary_screen.c)
The HP, IV / EV and EXP bars keep their own tiles; the C code repaints their fill.

Writes (repo root):
  graphics/summary_screen/orchid/tiles.png    BG1-3 tile sheet (tile 0 blank, 1 the weave)
  graphics/summary_screen/orchid/bars.png     pristine copies of the bar tiles (also in tiles.png)
  graphics/summary_screen/orchid/screen.pal   BG palettes: 0 art, 1 bars, 2 text
  src/data/pokemon_summary_orchid.h           tilemaps, bars, the text palette roles, layout constants

usage: export_summary_bw2.py [--check OUT_DIR]
"""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from PIL import Image  # noqa: E402
import mock_battle_bw2 as B  # noqa: E402
from mock_battle_bw2 import (W, H, INK, WHITE, PANEL, SHADE, DARK, NAVY, NAVY_DARK, NAVY_LIGHT, GOLD,  # noqa: E402
                             GOLD_DARK, GOLD_LIGHT, TROUGH, TROUGH_HI, HP, EXP1, EXP2, NAME_LIGHT_BG, MOVE_FACE,
                             MOVE_SH, INK_SOFT, FONT_BOX, DIGIT_BOX, ROW_H, CAP_W, MOVE_H, PILL_H, c, twidth,
                             centre_y, caps_y, caps_rows, digits_y)
import kit_ext as K  # noqa: E402
from kit import write_jasc  # noqa: E402

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
OUT = os.path.join(ROOT, "graphics", "summary_screen", "orchid")
HEADER = os.path.join(ROOT, "src", "data", "pokemon_summary_orchid.h")
COLS, ROWS = 30, 20
PAGE_COL0, PAGE_ROW0 = 13, 2          # page art: x >= 104, y >= 16 (its first row only holds the strips' tops)
PAGE_COLS, PAGE_ROWS = COLS - PAGE_COL0, ROWS - PAGE_ROW0
CLIP_X = PAGE_COL0 * 8
RAIL_ROWS = 3                         # BG1 rows 0-2; the body is rows 3-19
HINT_ROW0, HINT_ROWS = 17, 3
TRAY_ROW0 = 15                        # the tray (y 121-158) sits in rows 15-19
SLIDE_FRAMES = 12
SLIDE_DIST = PAGE_COLS * 8            # 136 px: a page's own width

PP_HALF, PP_QUARTER, PP_EMPTY = c(200, 152, 0), c(248, 128, 0), c(232, 24, 0)
M_FG, M_SH = NAME_LIGHT_BG["M"]
F_FG, F_SH = NAME_LIGHT_BG["F"]

# ------------------------------------------------------------------ palettes
BLACK = (0, 0, 0)
ART = [BLACK, INK, WHITE, PANEL, SHADE, NAVY, NAVY_DARK, NAVY_LIGHT, GOLD_DARK, GOLD, GOLD_LIGHT, TROUGH,
       TROUGH_HI, MOVE_FACE, MOVE_SH, DARK]
BAR_ROLES = ["TRANSPARENT", "INK", "WHITE", "PANEL", "NAVY", "NAVY_LIGHT", "NAVY_DARK", "TROUGH", "TROUGH_HI",
             "EXP_LIGHT", "EXP_DARK", "IV_LIGHT", "IV_DARK", "HP_LIGHT", "HP_DARK", "SHADE"]
BARS = [BLACK, INK, WHITE, PANEL, NAVY, NAVY_LIGHT, NAVY_DARK, TROUGH, TROUGH_HI, EXP1, EXP2, GOLD_LIGHT, GOLD,
        HP["g"][0], HP["g"][1], SHADE]
TEXT_ROLES = ["TRANSPARENT", "INK", "WHITE", "SHADE", "MALE", "MALE_SH", "FEMALE", "FEMALE_SH", "INK_SOFT",
              "PP_HALF", "PP_QUARTER", "PP_EMPTY", "GOLD", "MOVE_SH", "GOLD_DARK", "SPARE"]
TEXT = [BLACK, INK, WHITE, SHADE, M_FG, M_SH, F_FG, F_SH, INK_SOFT, PP_HALF, PP_QUARTER, PP_EMPTY, GOLD, MOVE_SH,
        GOLD_DARK, BLACK]
PAL_ART, PAL_BARS, PAL_TEXT = 0, 1, 2
PALS = [ART, BARS, TEXT]
for p in PALS:
    assert len(p) == 16 and len(set(p[1:15])) == 14, p


# ------------------------------------------------------------------ drawing the mockup with the runtime parts stubbed
STATIC_TEXT = {"info_row", "summary_tabs", "hint_tab", "nav_tag", "rail_title", "centred_x"}
STATIC_WORDS = {"POWER", "ACC."}


class Rec:
    def __init__(self):
        self.text, self.comp, self.pill, self.new, self.tri, self.bars = [], [], [], [], [], []
        self.layers = []


def render(fn, *a, hints=False, **k):
    """Run a mock screen function; returns (ui layer pixels [y][x] -> rgb or None, Rec)."""
    rec = Rec()
    orig = {n: getattr(B, n) for n in ("text", "tri", "new_tag", "status_pill", "weave", "hint_tab", "L",
                                       "category_tag", "hp_bar", "iv_bar")}
    orig_icon = K.type_icon
    orig_comp = Image.Image.alpha_composite

    def text(lay, x, y, s, fg, shadow=None, font="small", outline=None):
        caller = sys._getframe(1).f_code.co_name
        if caller in STATIC_TEXT or (caller in ("move_tray", "move_info_left") and s in STATIC_WORDS):
            return orig["text"](lay, x, y, s, fg, shadow, font, outline)
        rec.text.append((caller, x, y, s, fg, shadow, font))
        return x + twidth(s, font)

    def tri(lay, x, y, up, col):
        if sys._getframe(1).f_code.co_name == "summary_page":
            rec.tri.append((x, y, up, col))
            return
        orig["tri"](lay, x, y, up, col)

    def new_tag(lay, xr, y):
        rec.new.append((xr, y))
        return xr - B.new_w() + 1

    def status_pill(lay, x, y, status):
        rec.pill.append((x, y, status))
        return B.pill_w(status)

    def hint_tab(lay, *a, **k):
        if hints:
            return orig["hint_tab"](lay, *a, **k)
        return B.poly_mask(0, 0, 0, 0)

    def mk_L(*a, **k):
        lay = orig["L"](*a, **k)
        rec.layers.append(lay)
        return lay

    def flagged(im, kind):
        im.info["skip"] = kind
        return im

    def comp(self, im, dest=(0, 0), source=(0, 0)):
        if im.info.get("skip"):
            rec.comp.append((im.info["skip"], dest, im.getbbox()))
            return
        return orig_comp(self, im, dest, source)

    def hp_bar(lay, x, y, mon, w=48):
        rec.bars.append(("hp", x, y, w))
        return orig["hp_bar"](lay, x, y, mon, w)

    def iv_bar(lay, x, y, v, top):
        rec.bars.append(("iv", x, y, 48))
        return orig["iv_bar"](lay, x, y, v, top)

    B.text, B.tri, B.new_tag, B.status_pill, B.hint_tab, B.L = text, tri, new_tag, status_pill, hint_tab, mk_L
    B.weave = lambda lay, *a, **k: None
    B.category_tag = lambda cat: flagged(orig["category_tag"](cat), "category")
    B.hp_bar, B.iv_bar = hp_bar, iv_bar
    K.type_icon = lambda t: flagged(orig_icon(t), "type")
    Image.Image.alpha_composite = comp
    try:
        fn(*a, **k)
    finally:
        for n, f in orig.items():
            setattr(B, n, f)
        K.type_icon = orig_icon
        Image.Image.alpha_composite = orig_comp
    ui = next(l for l in rec.layers if l.im.size == (W, H))
    px = ui.im.load()
    pix = [[(px[x, y][:3] if px[x, y][3] else None) for x in range(W)] for y in range(H)]
    return pix, rec


# zero the runtime fills: empty HP bar, IV / EV 0, no EXP
EMPTY = B.PLAYER.but(hp=0)
B.SUM_MON = dict(B.SUM_MON, exp_frac=0)
B.SUM_IVS = {k_: 0 for k_ in B.SUM_IVS}
B.SUM_EVS = {k_: 0 for k_ in B.SUM_EVS}


def blank():
    return [[None] * W for _ in range(H)]


def take(dst, src, keep):
    for y in range(H):
        for x in range(W):
            if src[y][x] is not None and keep(x, y):
                dst[y][x] = src[y][x]
    return dst


def is_bg1(x, y, tray=False):
    return y < 22 or x < CLIP_X or (tray and y >= TRAY_ROW0 * 8)


# ------------------------------------------------------------------ tiler
def weave_tile():
    lay = B.L()
    B.weave(lay)
    px = lay.im.load()
    t = tuple(ART.index(px[x, y][:3]) for y in range(8) for x in range(8))
    for y in range(H):                       # it repeats every 8 px both ways
        for x in range(W):
            assert px[x, y][:3] == ART[t[(y % 8) * 8 + x % 8]]
    return t


class Tiler:
    def __init__(self):
        self.tiles = [tuple([0] * 64), weave_tile()]
        self.lookup = {t: i for i, t in enumerate(self.tiles)}
        self.dedicated = {}

    def _find(self, t):
        if t in self.lookup:
            return self.lookup[t], 0, 0
        for hf, vf in ((1, 0), (0, 1), (1, 1)):
            f = tuple(t[(7 - y if vf else y) * 8 + (7 - x if hf else x)] for y in range(8) for x in range(8))
            if f in self.lookup:
                return self.lookup[f], hf, vf
        return None

    def cell(self, pix, cx, cy, key=None):
        syms = [pix[cy * 8 + y][cx * 8 + x] for y in range(8) for x in range(8)]
        if all(s is None for s in syms):
            return 0
        options = []
        for p in (PAL_ART, PAL_BARS):
            pal = PALS[p]
            idx = [0 if s is None else (pal.index(s) if s in pal[1:] else None) for s in syms]
            if None not in idx:
                options.append((p, tuple(idx)))
        assert options, "cell (%d,%d): no palette holds %s" % (cx, cy, set(syms) - set(ART) - set(BARS) - {None})
        if key is not None:                  # a bar cell: its own tile, in the bar palette
            p, t = next(o for o in options if o[0] == PAL_BARS)
            if key in self.dedicated:
                assert self.dedicated[key][1:] == (p, t), key
                return self.dedicated[key][0] | (p << 12)
            i = len(self.tiles)
            self.tiles.append(t)
            self.dedicated[key] = (i, p, t)
            return i | (p << 12)
        for p, t in options:
            f = self._find(t)
            if f:
                i, hf, vf = f
                return i | (hf << 10) | (vf << 11) | (p << 12)
        p, t = options[0]
        i = len(self.tiles)
        self.tiles.append(t)
        self.lookup[t] = i
        return i | (p << 12)

    def tilemap(self, pix, rows, cols, keys=None):
        """Bar cells first, in each bar's own order, so every bar's tiles are one run."""
        keys = keys or {}
        done = {}
        for cc, key in keys.items():          # keys are built bar by bar, row-major inside each bar
            if cc[1] in rows and cc[0] in cols:
                done[cc] = self.cell(pix, cc[0], cc[1], key)
        return [[done[(cx, cy)] if (cx, cy) in done else self.cell(pix, cx, cy) for cx in cols] for cy in rows]


T = Tiler()


def draw_tiles(tm, rows, cols, out=None):
    """Rebuild pixels from a tilemap (for the pixel-for-pixel check)."""
    out = out or blank()
    for r, cy in enumerate(rows):
        for k, cx in enumerate(cols):
            e = tm[r][k]
            i, hf, vf, p = e & 0x3FF, (e >> 10) & 1, (e >> 11) & 1, e >> 12
            t = T.tiles[i]
            for y in range(8):
                for x in range(8):
                    v = t[(7 - y if vf else y) * 8 + (7 - x if hf else x)]
                    if v:
                        out[cy * 8 + y][cx * 8 + x] = PALS[p][v]
    return out


# ------------------------------------------------------------------ the screens
SCREENS = {  # what each BG1 rail / body / BG2 page is cut from
    "INFO": lambda: B.summary_page("INFO", mon=EMPTY),
    "SKILLS": lambda: B.summary_page("SKILLS", mon=EMPTY),
    "IVS": lambda: B.summary_page("SKILLS", mon=EMPTY, mode="ivs"),
    "EVS": lambda: B.summary_page("SKILLS", mon=EMPTY, mode="evs"),
    "EGG": lambda: B.summary_page("INFO", egg=True),
    "MOVES": lambda: B.summary_moves(mon=EMPTY, view="view"),
    "MOVES_TRAY": lambda: B.summary_moves(mon=EMPTY, view="select", cursor=1),
    "LEARN_TOP": lambda: B.summary_moves(mon=EMPTY, view="learnA", cursor=0, scroll=0),
    "LEARN_BOTTOM": lambda: B.summary_moves(mon=EMPTY, view="learnA", cursor=4, scroll=1),
}
RAILS = ["INFO", "SKILLS", "IVS", "EVS", "MOVES", "EGG", "LEARN_TOP", "LEARN_BOTTOM"]
BODIES = [("NORMAL", "INFO"), ("TRAY", "MOVES_TRAY"), ("EGG", "EGG")]
BODY_SAME = {"NORMAL": ["SKILLS", "IVS", "EVS", "MOVES"], "TRAY": ["LEARN_TOP", "LEARN_BOTTOM"]}
PAGES = [("INFO", "INFO"), ("EGG", "EGG"), ("SKILLS", "SKILLS"), ("SKILLS_IVEV", "IVS")]
HINTS = [("NONE", []), ("A_RENAME", [("A", "RENAME")]), ("A_CANCEL", [("A", "CANCEL")]), ("A_IVS", [("A", "IVs")]),
         ("A_EVS", [("A", "EVs")]), ("A_STATS", [("A", "STATS")]), ("A_INFO", [("A", "INFO")]),
         ("A_INFO_RELEARN", [("A", "INFO"), ("START", "RELEARN")])]
STRIP_X0, STRIP_X1, STRIP_Y0, STRIP_PITCH = 106, 237, 22, 24
STRIP_SEAM = STRIP_X0 + 41
MOVE_ROW0, MOVE_ROW1 = STRIP_Y0 // 8, (STRIP_Y0 + 3 * STRIP_PITCH + MOVE_H - 1) // 8

R = {n: render(f) for n, f in SCREENS.items()}


def bars_of(rec_name):
    return R[rec_name][1].bars


# bars: (name, outline x, y) with the outline 50 x 5 px
(_, PLATE_X, PLATE_Y, PLATE_W), = [b for b in bars_of("INFO") if b[0] == "hp"]
SK = [b for b in bars_of("SKILLS") if b[0] == "hp" and b[1] >= CLIP_X]
(_, SKHP_X, SKHP_Y, _), = SK
IVB = [b for b in bars_of("IVS") if b[0] == "iv"]
assert IVB[0][1:3] == (SKHP_X, SKHP_Y), IVB[0]
NEXT_Y = STRIP_Y0 + (ROW_H + 4) + 5 * (ROW_H + 2) + 2 + (ROW_H + 2)          # the NEXT row (summary_page)
EXP_X, EXP_Y = 106 + CAP_W + 5, centre_y(NEXT_Y + 1, NEXT_Y + ROW_H - 2, 0, B.BAR_H - 1)
BAR_W = 48
BARS_ = [("PLATE", PLATE_X, PLATE_Y, PLATE_W), ("HP", SKHP_X, SKHP_Y, BAR_W)] + \
        [("IV_" + k_, x, y, BAR_W) for k_, (_, x, y, _) in zip(("ATK", "DEF", "SPA", "SPD", "SPE"), IVB[1:])] + \
        [("EXP", EXP_X, EXP_Y, BAR_W)]


def bar_cells(x, y, w):
    return [(cx, cy) for cy in range(y // 8, (y + 4) // 8 + 1) for cx in range(x // 8, (x + w + 1) // 8 + 1)]


def bar_keys(names):
    keys = {}
    for name, x, y, w in BARS_:
        if name in names:
            for cc in bar_cells(x, y, w):
                keys[cc] = (name,) + cc
    return keys


def rails():
    out = []
    for n in RAILS:
        pix = take(blank(), R[n][0], lambda x, y: y < RAIL_ROWS * 8 and is_bg1(x, y))
        out.append(T.tilemap(pix, range(RAIL_ROWS), range(COLS)))
    return out


def body_pix(n, tray):
    return take(blank(), R[n][0], lambda x, y: y >= RAIL_ROWS * 8 and is_bg1(x, y, tray))


def bodies():
    out = []
    for name, src in BODIES:
        tray = name == "TRAY"
        pix = body_pix(src, tray)
        for other in BODY_SAME.get(name, []):
            assert body_pix(other, tray) == pix, (name, other)
        if name == "NORMAL":
            assert all(pix[y][x] is None for y in range(HINT_ROW0 * 8, H) for x in range(W)), "hint rows not free"
        out.append(T.tilemap(pix, range(RAIL_ROWS, ROWS), range(COLS), bar_keys({"PLATE"})))
    return out


def hints():
    out = []
    for name, items in HINTS:
        lay = B.L()
        if items:
            key, lab = items[0]
            B.hint_tab(lay, 2, 143, key, lab, 100, who="hint " + name)
        if len(items) > 1:
            key, lab = items[1]
            B.hint_tab(lay, 237 - B.hint_w(key, lab), 143, key, lab, who="hint " + name)
        px = lay.im.load()
        pix = [[(px[x, y][:3] if px[x, y][3] else None) for x in range(W)] for y in range(H)]
        assert all(pix[y][x] is None for y in range(HINT_ROW0 * 8) for x in range(W)), name
        out.append(T.tilemap(pix, range(HINT_ROW0, ROWS), range(COLS)))
    return out


def page_pix(n):
    return take(blank(), R[n][0], lambda x, y: not is_bg1(x, y, n in ("MOVES_TRAY", "LEARN_TOP", "LEARN_BOTTOM")))


def pages():
    out = []
    for name, src in PAGES:
        keys = bar_keys({"HP", "EXP"} | ({"IV_ATK", "IV_DEF", "IV_SPA", "IV_SPD", "IV_SPE"} if name == "SKILLS_IVEV" else set()))
        if name in ("INFO", "EGG"):
            keys = {}
        out.append(T.tilemap(page_pix(src), range(PAGE_ROW0, ROWS), range(PAGE_COL0, COLS), keys))
    return out


def strip_y(i):
    return STRIP_Y0 + i * STRIP_PITCH


ST_STATE = [False, True, "moving"]       # normal / cursor / picked up


def strips_pix(states):
    lay = B.L()
    for i, st in enumerate(states):
        B.move_strip(lay, STRIP_X0, STRIP_X1, strip_y(i), B.MOVES[i], ST_STATE[st], who="export strip")
    px = lay.im.load()
    return [[(px[x, y][:3] if px[x, y][3] else None) for x in range(W)] for y in range(H)]


def strips_in_row(r):
    return [i for i in range(4) if strip_y(i) // 8 <= r <= (strip_y(i) + MOVE_H - 1) // 8]


def move_rows():
    out = []
    for r in range(MOVE_ROW0, MOVE_ROW1 + 1):
        ss = strips_in_row(r)
        vs = []
        for v in range(9):
            states = [0] * 4
            if ss:
                states[ss[0]] = v // 3
            if len(ss) > 1:
                states[ss[1]] = v % 3
            pix, _ = render(strips_pix, states)
            vs.append(T.tilemap(pix, [r], range(PAGE_COL0, COLS))[0])
        out.append((ss, vs))
    return out


# ------------------------------------------------------------------ positions from the recorded calls
def texts(n, caller=None):
    return [t for t in R[n][1].text if caller is None or t[0] == caller]


def right(t):
    return t[1] + twidth(t[3], t[6])


def layout():
    L_ = {}
    name, lv, plate_num, item = texts("INFO")[:4]
    L_.update(NAME_X=name[1], NAME_Y=name[2], LV_R=right(lv), LV_Y=lv[2], PLATE_NUM_R=right(plate_num),
              PLATE_NUM_Y=plate_num[2], ITEM_X=item[1], ITEM_Y=item[2], ITEM_W=100 - 4 - 2 - item[1])
    ct, cb = caps_rows(name[2])
    L_.update(PILL_DX=3, PILL_Y=(ct + cb + 1) // 2 - PILL_H // 2, PILL_W=max(B.pill_w(s_) for s_ in B.CODE))
    egg = texts("EGG")[0]
    assert (egg[1], egg[2]) == (name[1], name[2])
    info = texts("INFO", "summary_page")
    ot, idn, nature, down, up, ability, metlv = info
    L_.update(OT_R=right(ot), OT_Y=ot[2], ID_R=right(idn), ID_Y=idn[2], NATURE_X=nature[1], NATURE_Y=nature[2],
              MARKS_R=right(down), ABILITY_X=ability[1], ABILITY_Y=ability[2], METLV_X=metlv[1], METLV_Y=metlv[2])
    L_["OT_W"] = right(ot) - (106 + 26 + 4)
    (tx, ty), = [cc[1] for cc in R["INFO"][1].comp if cc[0] == "type"]
    L_.update(TYPE_X=tx, TYPE_Y=ty, TYPE_PITCH=36)
    t, b, d = FONT_BOX[("small", False)]
    L_.update(SMALL_T=t, SMALL_H=d - t + 1, PANEL_PITCH=10)
    # ability panel: under the ABILITY row; the met-place panel under MET (both summary_page / panel)
    y_ab = [y for y in range(0, H) if caps_y(y + 1, y + ROW_H - 2) == ability[2]][0]
    p0 = y_ab + ROW_H + 1
    p1 = p0 + 10 + (d - t + 1) + 5
    L_.update(ABIL_PANEL_X=106 + 4 + 7, ABIL_PANEL_TOP=p0 + 1, ABIL_PANEL_BOT=p1 - 1,
              PANEL_TEXT_W=(237 - 4) - (106 + 4) - 15)
    pl = texts("INFO", "panel")
    assert pl[0][2] == centre_y(p0 + 1, p1 - 1, 0, 10 + d - t) - t and pl[0][1] == 117
    y_met = [y for y in range(0, H) if caps_y(y + 1, y + ROW_H - 2) == metlv[2]][0]
    m0 = y_met + ROW_H + 1
    m1 = m0 + (d - t + 1) + 5
    assert pl[2][2] == centre_y(m0 + 1, m1 - 1, 0, d - t) - t
    L_.update(MET_PANEL_TOP=m0 + 1, MET_PANEL_BOT=m1 - 1)
    eg = texts("EGG", "panel3")
    L_.update(EGG_TEXT_X=eg[0][1], EGG_TEXT_W=237 - 106 - 15)
    # egg panels: WATCH and MEMO (panel3: room for three lines)
    e0 = 22 + ROW_H + 3 + 14
    e1 = e0 + 2 * 10 + (d - t + 1) + 5
    f0 = e1 + 4 + 14
    f1 = f0 + 2 * 10 + (d - t + 1) + 5
    assert eg[0][2] == centre_y(e0 + 1, e1 - 1, 0, 10 + d - t) - t, (eg[0], e0)
    assert eg[2][2] == centre_y(f0 + 1, f1 - 1, 0, 10 + d - t) - t
    L_.update(WATCH_TOP=e0 + 1, WATCH_BOT=e1 - 1, MEMO_TOP=f0 + 1, MEMO_BOT=f1 - 1)
    sk = texts("SKILLS", "summary_page")
    L_.update(VALUE_R=right(sk[0]), HP_Y=sk[0][2], STAT_Y0=sk[1][2], STAT_PITCH=sk[2][2] - sk[1][2],
              EXP_Y=sk[6][2], NEXT_Y=sk[7][2])
    assert all(right(x) == L_["VALUE_R"] for x in sk)
    assert [x[2] for x in texts("IVS", "summary_page")] == [x[2] for x in sk]
    tri_down = [x for x in R["SKILLS"][1].tri]
    k_def = [k_ for k_, (_, key) in enumerate(B.STAT_ROWS) if key == B.SUM_MON["down"]][0]
    L_.update(MARK_X=tri_down[0][0], MARK_Y0=tri_down[0][1] - k_def * L_["STAT_PITCH"])   # the ATTACK row's mark
    L_["NATURE_MARK_Y"] = R["INFO"][1].tri[0][1]
    mv = texts("MOVES", "move_strip")
    L_.update(STRIP_Y0=STRIP_Y0, STRIP_PITCH=STRIP_PITCH, MOVE_NAME_X=mv[0][1], MOVE_NAME_DY=mv[0][2] - STRIP_Y0,
              MOVE_PP_R=right(mv[1]), MOVE_PP_DY=mv[1][2] - STRIP_Y0, MOVE_PP_GAP=4,
              MOVE_NAME_W=STRIP_X1 - STRIP_SEAM - 12)
    (ix, iy) = [cc[1] for cc in R["MOVES"][1].comp if cc[0] == "type"][0]
    L_.update(MOVE_ICON_X=ix, MOVE_ICON_DY=iy - STRIP_Y0)
    (nx, ny), = R["LEARN_BOTTOM"][1].new
    L_.update(NEW_R=nx, NEW_DY=ny - strip_y(3), NEW_W=B.new_w())
    tr = texts("MOVES_TRAY", "move_tray")
    (cx_, cy_), = [cc[1] for cc in R["MOVES_TRAY"][1].comp if cc[0] == "category"]
    L_.update(TRAY_VALUE_R=right(tr[0]), TRAY_POWER_Y=tr[0][2], TRAY_ACC_Y=tr[1][2], DESC_X=tr[2][1],
              DESC_Y=tr[2][2], DESC_PITCH=tr[3][2] - tr[2][2], DESC_W=138, CATEGORY_X=cx_, CATEGORY_Y=cy_)
    # the picture: centred on the dais's visible box (x 5-96, y 24-85: summary_left)
    L_.update(DAIS_X0=5, DAIS_X1=96, DAIS_Y0=24, DAIS_Y1=85, STAR_X=9, STAR_Y=27)
    for k_, v in list(L_.items()):
        assert isinstance(v, int), k_
    return L_


# ------------------------------------------------------------------ writers
def save_tiles(tiles, path, pal):
    per = 16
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


def new_tag_tiles():
    """The NEW tag as 4bpp tiles in the text palette (24 x 8), for BlitBitmapRectToWindow."""
    lay = B.L(24, 8)
    B.new_tag(lay, B.new_w() - 1, 0)
    px = lay.im.load()
    words = []
    for tx in range(3):
        for y in range(8):
            v = 0
            for x in range(8):
                p = px[tx * 8 + x, y]
                ix = TEXT.index(p[:3]) if p[3] else 0
                assert not p[3] or ix, p
                v |= ix << (4 * x)
            words.append(v)
    return words


def arr(name, ctype, data, dims):
    out = ["static const %s %s%s = {" % (ctype, name, "".join("[%s]" % d_ for d_ in dims))]

    def emit(d_, ind):
        if d_ and isinstance(d_[0], (list, tuple)):
            for x in d_:
                out.append(ind + "{")
                emit(x, ind + "    ")
                out.append(ind + "},")
        else:
            for i in range(0, len(d_), 16):
                out.append(ind + ", ".join("0x%04X" % v for v in d_[i:i + 16]) + ",")
    emit(data, "    ")
    out.append("};")
    return out


def alloc_bars():
    """All bar tiles first, as one block (bars.png holds only them)."""
    src = {"PLATE": body_pix("INFO", False), "HP": page_pix("SKILLS"), "EXP": page_pix("SKILLS")}
    for name, x, y, w in BARS_:
        pix = src.get(name) or page_pix("IVS")
        for cx, cy in bar_cells(x, y, w):
            T.cell(pix, cx, cy, (name, cx, cy))


def main(check_dir=None):
    alloc_bars()
    rails_ = rails()
    bodies_ = bodies()
    hints_ = hints()
    pages_ = pages()
    rows_ = move_rows()
    n_tiles = len(T.tiles)
    assert n_tiles <= 704, n_tiles
    bars = []
    for name, x, y, w in BARS_:
        cells = bar_cells(x, y, w)
        idx = [T.dedicated[(name,) + cc][0] for cc in cells]
        assert idx == list(range(idx[0], idx[0] + len(idx))), name
        bars.append((name, idx[0], len(idx), cells[0][0], cells[0][1], len({cc[0] for cc in cells}), x, y, w))
    first_bar = min(b[1] for b in bars)
    last_bar = max(b[1] + b[2] for b in bars)
    lay = layout()

    if check_dir:
        rebuild_check(rails_, bodies_, hints_, pages_, rows_, check_dir)
        return
    os.makedirs(OUT, exist_ok=True)
    save_tiles(T.tiles, os.path.join(OUT, "tiles.png"), ART)
    save_tiles(T.tiles[first_bar:last_bar], os.path.join(OUT, "bars.png"), BARS)
    write_jasc(os.path.join(OUT, "screen.pal"), [v for p in PALS for v in p])
    ease = [int(round(SLIDE_DIST * (1 - (1 - (f + 1) / SLIDE_FRAMES) ** 2))) for f in range(SLIDE_FRAMES)]

    a = []
    A = a.append
    A("// GENERATED by dev_scripts/orchid_ui/export_summary_bw2.py - do not edit by hand.")
    A("// Orchid BW2 summary screen (mockups: dev_scripts/orchid_ui/mock_battle_bw2.py summary_page / summary_moves).")
    A("// Tilemap entries index graphics/summary_screen/orchid/tiles.png and carry their own BG palette.")
    A("#ifndef GUARD_DATA_POKEMON_SUMMARY_ORCHID_H")
    A("#define GUARD_DATA_POKEMON_SUMMARY_ORCHID_H")
    A("")
    A("#define OSUM_NUM_TILES        %d" % n_tiles)
    A("#define OSUM_WEAVE_TILE       1")
    A("#define OSUM_PAL_ART          %d" % PAL_ART)
    A("#define OSUM_PAL_BARS         %d" % PAL_BARS)
    A("#define OSUM_PAL_TEXT         %d" % PAL_TEXT)
    A("#define OSUM_NUM_PALS         %d" % len(PALS))
    A("// text palette roles (BG palette %d)" % PAL_TEXT)
    A("enum {%s};" % ", ".join("OSUM_C_" + r for r in TEXT_ROLES))
    A("// bar palette roles (BG palette %d); HP_LIGHT / HP_DARK are rewritten for the HP level" % PAL_BARS)
    A("enum {%s};" % ", ".join("OSUM_B_" + r for r in BAR_ROLES))
    A("static const u16 sOSumHpRamps[3][2] = {  // green, yellow, red (RGB555)")
    for k_ in ("g", "y", "r"):
        A("    {%s}," % ", ".join("RGB(%d, %d, %d)" % tuple(v // 8 for v in col) for col in HP[k_]))
    A("};")
    A("#define OSUM_PAGE_COL0        %d   // page art: tile columns %d..29 (BG2, clipped at x %d)" % (PAGE_COL0, PAGE_COL0, CLIP_X))
    A("#define OSUM_PAGE_ROW0        %d" % PAGE_ROW0)
    A("#define OSUM_PAGE_COLS        %d" % PAGE_COLS)
    A("#define OSUM_PAGE_ROWS        %d" % PAGE_ROWS)
    A("#define OSUM_PAGE_CLIP_X      %d" % CLIP_X)
    A("#define OSUM_RAIL_ROWS        %d" % RAIL_ROWS)
    A("#define OSUM_SLIDE_FRAMES     %d" % SLIDE_FRAMES)
    A("#define OSUM_SLIDE_TILES      %d   // page spacing during a slide (%d px)" % (SLIDE_DIST // 8, SLIDE_DIST))
    A("static const u8 sOSumSlideOffsets[OSUM_SLIDE_FRAMES] = {%s};" % ", ".join(map(str, ease)))
    A("")
    A("// ---- layout (screen px; text y = the glyph cell's top, as AddTextPrinter)")
    for k_, v in lay.items():
        A("#define OSUM_%-20s %d" % (k_, v))
    A("")
    A("// ---- BG1 rails (rows 0-%d: tabs or the learn question, and the dais's top edge)" % (RAIL_ROWS - 1))
    A("enum {%s, OSUM_RAIL_COUNT};" % ", ".join("OSUM_RAIL_" + n for n in RAILS))
    a += arr("sOSumRails", "u16", rails_, ["OSUM_RAIL_COUNT", RAIL_ROWS, COLS])
    A("// ---- BG1 bodies (rows %d-19: the left column [+ the move tray])" % RAIL_ROWS)
    A("enum {%s, OSUM_BODY_COUNT};" % ", ".join("OSUM_BODY_" + n for n, _ in BODIES))
    a += arr("sOSumBodies", "u16", bodies_, ["OSUM_BODY_COUNT", ROWS - RAIL_ROWS, COLS])
    A("// ---- BG1 button hints, patched over rows %d-19" % HINT_ROW0)
    A("#define OSUM_HINT_ROW0        %d" % HINT_ROW0)
    A("#define OSUM_HINT_ROWS        %d" % HINT_ROWS)
    A("enum {%s, OSUM_HINT_COUNT};" % ", ".join("OSUM_HINT_" + n for n, _ in HINTS))
    a += arr("sOSumHints", "u16", hints_, ["OSUM_HINT_COUNT", HINT_ROWS, COLS])
    A("// ---- BG2 pages (rows %d-19, columns %d-29)" % (PAGE_ROW0, PAGE_COL0))
    A("enum {%s, OSUM_PAGEART_COUNT};" % ", ".join("OSUM_PAGEART_" + n for n, _ in PAGES))
    a += arr("sOSumPages", "u16", pages_, ["OSUM_PAGEART_COUNT", PAGE_ROWS, PAGE_COLS])
    A("// ---- BG2 move strips: rows %d..%d, columns %d-29. Variant = state(upper strip) * 3 + state(lower strip)," % (MOVE_ROW0, MOVE_ROW1, PAGE_COL0))
    A("// state 0 normal / 1 cursor (gold) / 2 picked up. sOSumMoveRowStrips: the strips (screen slots) crossing each row.")
    A("#define OSUM_MOVE_ROW0        %d" % MOVE_ROW0)
    A("#define OSUM_MOVE_ROWS        %d" % (MOVE_ROW1 - MOVE_ROW0 + 1))
    A("#define OSUM_MOVE_SLOTS       4")
    A("static const u8 sOSumMoveRowStrips[OSUM_MOVE_ROWS][2] = {")
    for ss, _ in rows_:
        A("    {%s}," % ", ".join("0x%02X" % v for v in (ss + [0xFF, 0xFF])[:2]))
    A("};")
    a += arr("sOSumMoveRows", "u16", [vs for _, vs in rows_], ["OSUM_MOVE_ROWS", 9, PAGE_COLS])
    A("")
    A("// ---- NEW tag (learn screen): 24 x 8 4bpp tiles, text palette")
    A("static const u32 sOSumNewTag[%d] = {%s};" % (len(new_tag_tiles()), ", ".join("0x%08X" % v for v in new_tag_tiles())))
    A("")
    A("// ---- runtime bars (outline w + 2 x 5 px; fill rows y+1..y+3, the top one light)")
    A("#define OSUM_BAR_W            %d   // HP colour scale (GetHPBarLevel) and the page bars" % BAR_W)
    A("#define OSUM_BAR_TILES_FIRST  %d   // bars.png = tiles %d..%d of tiles.png" % (first_bar, first_bar, last_bar - 1))
    A("#define OSUM_BAR_TILES_COUNT  %d" % (last_bar - first_bar))
    A("enum {%s, OSUM_BAR_COUNT};" % ", ".join("OSUM_BAR_" + b[0] for b in bars))
    A("struct OSumBar { u16 tile; u8 count, col0, row0, cols, x, y, w; };")
    A("static const struct OSumBar sOSumBars[OSUM_BAR_COUNT] = {")
    for name, first, cnt, c0, r0, ncols, x, y, w in bars:
        A("    [OSUM_BAR_%s] = {%d, %d, %d, %d, %d, %d, %d, %d}," % (name, first, cnt, c0, r0, ncols, x, y, w))
    A("};")
    A("")
    A("#endif // GUARD_DATA_POKEMON_SUMMARY_ORCHID_H")
    with open(HEADER, "w") as f:
        f.write("\n".join(a) + "\n")
    size = 2 * (len(RAILS) * RAIL_ROWS * COLS + len(BODIES) * (ROWS - RAIL_ROWS) * COLS + len(HINTS) * HINT_ROWS * COLS
                + len(PAGES) * PAGE_ROWS * PAGE_COLS + len(rows_) * 9 * PAGE_COLS)
    print("tiles %d (bars %d..%d), tilemaps %d bytes, header %s" % (n_tiles, first_bar, last_bar - 1, size,
                                                                 os.path.relpath(HEADER, ROOT)))


def rebuild_check(rails_, bodies_, hints_, pages_, rows_, out_dir):
    """Every screen rebuilt from the exported tilemaps must equal the stubbed mockup art, pixel for pixel."""
    os.makedirs(out_dir, exist_ok=True)
    rail_of = {"INFO": "INFO", "SKILLS": "SKILLS", "IVS": "IVS", "EVS": "EVS", "EGG": "EGG", "MOVES": "MOVES",
               "MOVES_TRAY": "MOVES", "LEARN_TOP": "LEARN_TOP", "LEARN_BOTTOM": "LEARN_BOTTOM"}
    body_of = {"EGG": "EGG", "MOVES_TRAY": "TRAY", "LEARN_TOP": "TRAY", "LEARN_BOTTOM": "TRAY"}
    page_of = {"INFO": "INFO", "EGG": "EGG", "SKILLS": "SKILLS", "IVS": "SKILLS_IVEV", "EVS": "SKILLS_IVEV"}
    cursor = {"MOVES_TRAY": [0, 1, 0, 0], "LEARN_TOP": [1, 0, 0, 0], "LEARN_BOTTOM": [0, 0, 0, 1]}
    bad = 0
    for n, (pix, _) in R.items():
        out = blank()
        draw_tiles(rails_[RAILS.index(rail_of[n])], range(RAIL_ROWS), range(COLS), out)
        bi = [b[0] for b in BODIES].index(body_of.get(n, "NORMAL"))
        draw_tiles(bodies_[bi], range(RAIL_ROWS, ROWS), range(COLS), out)
        if n in page_of:
            pi = [p[0] for p in PAGES].index(page_of[n])
            draw_tiles(pages_[pi], range(PAGE_ROW0, ROWS), range(PAGE_COL0, COLS), out)
        else:
            states = cursor.get(n, [0, 0, 0, 0])
            for r, (ss, vs) in enumerate(rows_):
                v = (states[ss[0]] * 3 if ss else 0) + (states[ss[1]] if len(ss) > 1 else 0)
                draw_tiles([vs[v]], [MOVE_ROW0 + r], range(PAGE_COL0, COLS), out)
        diff = [(x, y) for y in range(H) for x in range(W) if out[y][x] != pix[y][x]
                and not (y >= HINT_ROW0 * 8 and pix[y][x] is not None and out[y][x] is None)]
        im = Image.new("RGB", (W, H))
        im.putdata([out[y][x] or (255, 0, 255) for y in range(H) for x in range(W)])
        im.save(os.path.join(out_dir, n.lower() + ".png"))
        print("%-13s %s" % (n, "matches" if not diff else "%d px differ, first %s" % (len(diff), diff[:4])))
        bad += bool(diff)
    print("tiles %d, %s" % (len(T.tiles), "all screens match the mockup" if not bad else "%d screens differ" % bad))


if __name__ == "__main__":
    main(sys.argv[2] if len(sys.argv) > 2 and sys.argv[1] == "--check" else None)
