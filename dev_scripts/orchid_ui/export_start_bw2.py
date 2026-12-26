"""
U1d: start menu banner A, field boxes H2 and the radio toast in the BW2 look (mock_start_bw2.py).

Everything changing (the gold tab, the place / clock boxes, the toast) is drawn at runtime from pieces: each
shape is a fixed end piece plus one repeating column (mock_battle_bw2.fill only looks at neighbours), the
pills are pre-drawn labels recoloured by the palette's accent ramp. This script writes the pieces and the
layout numbers, then rebuilds every mockup frame the way the game composes it and compares them pixel for
pixel (`--check DIR` also saves the rebuilt frames).

Writes:
  graphics/start_menu/banner.png    navy rail for 1..9 entries (32x64 OBJs, sOsmBannerLayout)
  graphics/start_menu/hud_pieces.png tab end, box ends, note, weather / time pills, frequency pills
  graphics/start_menu/start_obj.pal  shared palette (OBJ: banner, tab, boxes; BG: the radio toast)
  src/data/start_menu_bw2.h          layout numbers, columns, icon boxes, ramps
usage: export_start_bw2.py [--check DIR]
"""
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mock_start_bw2 as S  # noqa: E402
import mock_battle_bw2 as B  # noqa: E402
from mock_battle_bw2 import (L, W, H, INK, WHITE, PANEL, SHADE, NAVY, NAVY_DARK, NAVY_LIGHT, GOLD, GOLD_DARK,  # noqa: E402
                             GOLD_LIGHT, text, twidth, poly_mask, fill, caps_y, caps_rows, digits_y, centre_y, stamp)
import mock_radio as R  # noqa: E402
from kit import write_jasc  # noqa: E402
from PIL import Image, ImageChops  # noqa: E402

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
OUT = os.path.join(ROOT, "graphics", "start_menu")
HEADER = os.path.join(ROOT, "src", "data", "start_menu_bw2.h")

# accent placeholders: a ramp no other role uses, so pieces index cleanly (the game loads the real ramp)
ACC_D, ACC_F, ACC_L = (8, 248, 8), (16, 240, 16), (24, 232, 24)
SPARE_A, SPARE_B = (248, 8, 248), (240, 16, 240)
PAL = [(0, 0, 0), INK, WHITE, PANEL, SHADE, NAVY, NAVY_LIGHT, NAVY_DARK, GOLD, GOLD_LIGHT, GOLD_DARK,
       ACC_D, ACC_F, ACC_L, SPARE_A, SPARE_B]
ROLE = ["TRANSPARENT", "INK", "WHITE", "PANEL", "SHADE", "NAVY", "NAVY_LIGHT", "NAVY_DARK", "GOLD", "GOLD_LIGHT",
        "GOLD_DARK", "ACCENT_DARK", "ACCENT", "ACCENT_LIGHT", "SPARE_A", "SPARE_B"]
IDX = {c: i for i, c in enumerate(PAL) if i}

# ---- geometry (mock_start_bw2)
PITCH, PITCH_TIGHT, TIGHT_FROM, MAX_ENTRIES = 18, S.PITCH, 9, 9
BW = S.BAN_W
X0 = W - BW
TAB_H = 20
END_W = 16
BOX_TOP = 4                                      # place box / toast top (screen)
CLOCK_TOP = H - 4 - S.ALL_ROWS
PILL_ORDER = ["clear", "sun", "rain", "storm", "snow", "fog", "smog", "sand", "ash", "cloud", "water", None,
              "clock_morning", "clock_day", "clock_evening", "clock_night"]      # enum OrchidWeatherCap
CAP_NAMES = ["CLEAR", "SUN", "RAIN", "STORM", "SNOW", "FOG", "SMOG", "SAND", "ASH", "CLOUD", "WATER", "INDOOR",
             "CLOCK_MORNING", "CLOCK_DAY", "CLOCK_EVENING", "CLOCK_NIGHT"]


def pitch(n):
    return PITCH_TIGHT if n >= TIGHT_FROM else PITCH


def pill_label(key):
    return S.WEATHER.get(key) or S.TIMES.get(key)


def index(im):
    """RGBA layer -> 'P' image in PAL (alpha 0 = 0)."""
    out = Image.new("P", im.size, 0)
    src, dst = im.load(), out.load()
    for y in range(im.size[1]):
        for x in range(im.size[0]):
            r, g, b, a = src[x, y]
            if a:
                assert (r, g, b) in IDX, ((r, g, b), x, y)
                dst[x, y] = IDX[(r, g, b)]
    return out


# ------------------------------------------------------------------ pieces
def tab_layer(tx0, ty0=0):
    lay = L()
    tab = poly_mask(tx0, W, ty0, ty0 + TAB_H - 1, left=9, left_dir="<")
    fill(lay, tab, GOLD, GOLD_DARK, GOLD_LIGHT, GOLD_DARK, open_edges="r")
    return lay


def box2_layer(x1, top=0):
    lay = L()
    S.two_tier(lay, x1, top, "piece")
    return lay


def box1_layer(x1, top=0):
    lay = L()
    whole = poly_mask(-1, x1, top, top + S.TOP_ROWS - 1, right=7, right_dir=">")
    fill(lay, whole, WHITE, INK, None, PANEL, open_edges="l")
    return lay


def column(im, x, rows):
    px = im.load()
    return [px[x, y] for y in range(rows)]


def pieces():
    """hud_pieces.png (32 wide) and the piece table. The 16-wide ends sit two abreast: tab end over the
    one-tier end on the left, the two-tier end over the note on the right; then a 9-row pill per row."""
    rows = {}
    sheet = Image.new("P", (32, 512), 0)
    at = {"TAB_END": (0, 0), "BOX2_END": (16, 0), "BOX1_END": (0, TAB_H), "NOTE": (16, S.ALL_ROWS)}

    def put(name, im, w, h):
        x, yy = at[name]
        sheet.paste(im.crop((0, 0, w, h)), (x, yy))
        rows[name] = (x, yy, w, h)

    # tab: left end (point 9) then a column to the right edge
    t = index(tab_layer(100).im)
    col = column(t, 100 + END_W, TAB_H)
    for x in range(100 + END_W, W - 1):
        assert column(t, x, TAB_H) == col, ("tab column", x)
    put("TAB_END", t.crop((100, 0, 100 + END_W, TAB_H)), END_W, TAB_H)
    cols = {"TAB": col}
    # two-tier box: column from x 0, end piece = the last 16 columns
    b = index(box2_layer(100).im)
    col = column(b, 0, S.ALL_ROWS)
    for x in range(0, 100 - END_W + 1):
        assert column(b, x, S.ALL_ROWS) == col, ("box2 column", x)
    put("BOX2_END", b.crop((100 - END_W + 1, 0, 101, S.ALL_ROWS)), END_W, S.ALL_ROWS)
    cols["BOX2"] = col
    b = index(box1_layer(100).im)
    col = column(b, 0, S.TOP_ROWS)
    for x in range(0, 100 - END_W + 1):
        assert column(b, x, S.TOP_ROWS) == col, ("box1 column", x)
    put("BOX1_END", b.crop((100 - END_W + 1, 0, 101, S.TOP_ROWS)), END_W, S.TOP_ROWS)
    cols["BOX1"] = col
    lay = L()
    stamp(lay, 0, 0, S.NOTE, WHITE)
    put("NOTE", index(lay.im), len(S.NOTE[0]), len(S.NOTE))
    y = max(yy + rows[k][3] for k, (x, yy) in at.items())
    # weather / time pills (enum order; INDOOR has none), then the stations' frequencies
    widths = []
    pill_y = y
    for key in PILL_ORDER:
        lay = L()
        if key:
            w = S.pill(lay, 0, 0, pill_label(key), ACC_F, ACC_D)
        else:
            w = 0
        assert w <= 32
        sheet.paste(index(lay.im).crop((0, 0, 32, 9)), (0, y))
        widths.append(w)
        y += 9
    freq_y = y
    fwidths = []
    for st in R.STATIONS:
        lay = L()
        w = S.pill(lay, 0, 0, "%.1f" % st[1], ACC_F, ACC_D)
        sheet.paste(index(lay.im).crop((0, 0, 32, 9)), (0, y))
        fwidths.append(w)
        y += 9
    y = (y + 7) // 8 * 8
    return sheet.crop((0, 0, 32, y)), rows, cols, (pill_y, widths), (freq_y, fwidths)


def check_stations():
    src = open(os.path.join(ROOT, "src", "data", "radio_stations.h")).read()
    got = [(n, int(f)) for n, f in re.findall(r'\.name = COMPOUND_STRING\("([^"]+)"\), \.freqTenths = (\d+)', src)]
    want = [(st[0], int(round(st[1] * 10))) for st in R.STATIONS]
    assert got == want, (got, want)


# ------------------------------------------------------------------ banner
def banner_sheet():
    """One navy rail per entry count, each padded to whole 32x64 OBJs."""
    imgs, layout, tile = [], [], 0
    for n in range(1, MAX_ENTRIES + 1):
        h = n * pitch(n) + 6
        lay = L()
        body = poly_mask(X0, W, 0, h - 1)
        fill(lay, body, NAVY, INK, NAVY_LIGHT, NAVY_DARK, open_edges="r")
        im = index(lay.im).crop((X0, 0, W, h))
        k = (h + 63) // 64
        out = Image.new("P", (32, 64 * k), 0)
        out.paste(im, (0, 0))
        px = out.load()
        for yy in range(h):                       # open right: carry the last column on
            for xx in range(BW, 32):
                px[xx, yy] = px[BW - 1, yy]
        imgs.append(out)
        layout.append((tile, k))
        tile += 32 * k
    sheet = Image.new("P", (32, sum(i.size[1] for i in imgs)), 0)
    y = 0
    for im in imgs:
        sheet.paste(im, (0, y))
        y += im.size[1]
    return sheet, layout


def icon_boxes():
    out = []
    for name in S.ICON_NAMES:
        bx0, by0, bx1, by1 = S.menu_icon(name).getbbox()
        out.append((bx0, by0, bx1 - bx0, by1 - by0))
    return out


# ------------------------------------------------------------------ layout numbers (the game's formulas)
def tab_text_dy():
    return caps_y(1, TAB_H - 2)


def place_text_dy():
    return caps_y(1, S.TOP_ROWS - 2)


def clock_text_dy():
    return digits_y(1, S.TOP_ROWS - 2)


def rail_pill_dy():
    return centre_y(S.TOP_ROWS, S.ALL_ROWS - 2, 0, 8)


def rail_text_dy():
    return caps_y(S.TOP_ROWS, S.ALL_ROWS - 2)


def note_dy():
    return centre_y(S.TOP_ROWS, S.ALL_ROWS - 2, 0, len(S.NOTE) - 1)


def toast_pill_dy():
    ct, cb = caps_rows(place_text_dy())
    return (ct + cb + 1) // 2 - 4


def icon_xy(box, n, row, sel):
    """Screen top-left of a 16x16 icon (mock_start_bw2.centred_icon_xy for the banner rows / the tab)."""
    bx0, by0, bw, bh = box
    p = pitch(n)
    y0 = (H - (n * p + 6)) // 2
    s = y0 + 1 + row * p
    ix = X0 + 1 + (W - X0 - bw) // 2 - bx0
    iy = s + (TAB_H // 2 if sel else (p + 2) // 2) - bh // 2 - by0
    return ix, iy


# ------------------------------------------------------------------ the game's composition, for the check
class Game:
    def __init__(self, sheet, rows, cols, pills, freqs, banner, layout):
        self.p = sheet.convert("RGBA")
        self.ppx = sheet.load()
        self.rows, self.cols, self.pills, self.freqs = rows, cols, pills, freqs
        self.banner, self.layout = banner, layout

    def rgb(self, i, ramp=None):
        if i in (11, 12, 13) and ramp:
            return ramp[i - 11]
        return PAL[i]

    def blit(self, lay, sx, sy, w, h, dx, dy, ramp=None, src=None):
        px = (src or self.ppx)
        for y in range(h):
            for x in range(w):
                i = px[sx + x, sy + y]
                if i and 0 <= dx + x < W and 0 <= dy + y < H:
                    lay.set(dx + x, dy + y, self.rgb(i, ramp))

    def col(self, lay, name, x0, x1, top, ramp=None):
        for y, i in enumerate(self.cols[name]):
            if i:
                for x in range(max(x0, 0), min(x1, W - 1) + 1):
                    lay.set(x, top + y, self.rgb(i, ramp))

    def piece(self, lay, name, dx, dy, ramp=None):
        x, y, w, h = self.rows[name]
        self.blit(lay, x, y, w, h, dx, dy, ramp)

    def pill(self, lay, k, dx, dy, ramp, freq=False):
        y0, widths = self.freqs if freq else self.pills
        self.blit(lay, 0, y0 + 9 * k, widths[k], 9, dx, dy, ramp)

    def box2(self, lay, x1, top, ramp=None):
        self.col(lay, "BOX2", 0, x1 - END_W, top, ramp)
        self.piece(lay, "BOX2_END", x1 - END_W + 1, top, ramp)

    def place_box(self, lay, place, cap, ramp):
        if PILL_ORDER[cap] is None:
            x1 = 6 + twidth(place) + 4 + 7
            self.col(lay, "BOX1", 0, x1 - END_W, BOX_TOP)
            self.piece(lay, "BOX1_END", x1 - END_W + 1, BOX_TOP)
        else:
            x1 = 6 + max(twidth(place), self.pills[1][cap]) + 4 + S.POINT
            self.box2(lay, x1, BOX_TOP, ramp)
            self.pill(lay, cap, 6, BOX_TOP + rail_pill_dy(), ramp)
        text(lay, 6, BOX_TOP + place_text_dy(), place, INK, SHADE)

    def clock_box(self, lay, clock, cap, ramp):
        x1 = 6 + max(twidth(clock), self.pills[1][cap]) + 4 + S.POINT
        self.box2(lay, x1, CLOCK_TOP, ramp)
        self.pill(lay, cap, 6, CLOCK_TOP + rail_pill_dy(), ramp)
        text(lay, 6, CLOCK_TOP + clock_text_dy(), clock, INK, SHADE)

    def toast(self, lay, k):
        st = R.STATIONS[k]
        name, song = st[0], st[5]
        ramp = [B.c(*v) for v in st[3]]
        fw = self.freqs[1][k]
        up_w = twidth(name) + 3 + fw
        rail_w = len(S.NOTE[0]) + 4 + twidth(song)
        x1 = 6 + max(up_w, rail_w) + 4 + S.POINT
        self.box2(lay, x1, BOX_TOP, ramp)
        text(lay, 6, BOX_TOP + place_text_dy(), name, ramp[0], ramp[2])
        self.pill(lay, k, 6 + twidth(name) + 3, BOX_TOP + toast_pill_dy(), ramp, freq=True)
        self.piece(lay, "NOTE", 6, BOX_TOP + note_dy())
        text(lay, 6 + len(S.NOTE[0]) + 4, BOX_TOP + rail_text_dy(), song, WHITE, INK)

    def start(self, out, entries, cursor, boxes):
        lay = L()
        n = len(entries)
        p = pitch(n)
        h = n * p + 6
        y0 = (H - h) // 2
        off, k = self.layout[n - 1]
        bp = self.banner.load()
        top = sum(self.layout[j][1] for j in range(n - 1)) * 64
        for y in range(h):
            for x in range(BW):
                i = bp[x, top + y]
                if i:
                    lay.set(X0 + x, y0 + y, PAL[i])
        boxes(lay)
        e = entries[cursor]
        box = icon_boxes()[S.ICON_NAMES.index(e)]
        s = y0 + 1 + cursor * p
        lw = twidth(e)
        tx0 = X0 - lw - 16
        self.piece(lay, "TAB_END", tx0, s)
        self.col(lay, "TAB", tx0 + END_W, W - 1, s)
        ix, iy = icon_xy(box, n, cursor, True)
        text(lay, ix - 4 - lw, s + tab_text_dy(), e, INK, GOLD_DARK)
        out.alpha_composite(lay.im)
        for i, name in enumerate(entries):
            ix, iy = icon_xy(icon_boxes()[S.ICON_NAMES.index(name)], n, i, i == cursor)
            out.alpha_composite(S.menu_icon(name), (ix, iy))


def compare(name, game, mock, check_dir):
    d = ImageChops.difference(game.convert("RGB"), mock.convert("RGB")).getbbox()
    if check_dir:
        B.up(game.convert("RGB")).save(os.path.join(check_dir, name + ".png"))
    print("%-24s %s" % (name, "matches" if d is None else "DIFFERS %s" % (d,)))
    return d is None


def checks(g, check_dir):
    import system_ext as X
    ok = True
    caps = {k: i for i, k in enumerate(PILL_ORDER) if k}
    for cur in (0, 2, 5):
        mock = S.frame_start("A", cur)
        out = X.field_scene("brendan")

        def boxes(lay):
            g.place_box(lay, "Tosa Port", caps["rain"], S.ramp("rain"))
            g.clock_box(lay, "14:05", caps["clock_day"], S.ramp("clock_day"))
        g.start(out, S.ENTRIES, cur, boxes)
        ok &= compare("start_A_%d" % cur, out, mock, check_dir)
    for wx in list(S.WEATHER) + [None]:
        mock = L(W, 36)
        S.place_box(mock, 4, "Tosa Port" if wx else "Bura Library", wx, "clock_day", "14:05", "chk", one_box=False)
        lay = L(W, 36)
        if wx:
            g.place_box(lay, "Tosa Port", caps[wx], S.ramp(wx))
        else:
            g.place_box(lay, "Bura Library", PILL_ORDER.index(None), None)
        ok &= compare("place_%s" % (wx or "indoor"), lay.im, mock.im, check_dir)
    for tk, clk in (("clock_morning", "7:20"), ("clock_day", "14:05"), ("clock_evening", "18:40"),
                    ("clock_night", "23:15")):
        mock = L()
        S.clock_box(mock, CLOCK_TOP, tk, clk, "chk")
        lay = L()
        g.clock_box(lay, clk, caps[tk], S.ramp(tk))
        ok &= compare("clock_%s" % tk[6:], lay.im, mock.im, check_dir)
    for k in range(len(R.STATIONS)):
        mock = L()
        S.toast_box(mock, BOX_TOP, R.STATIONS[k], "chk")
        lay = L()
        g.toast(lay, k)
        ok &= compare("toast_%d" % k, lay.im, mock.im, check_dir)
    for n in range(1, MAX_ENTRIES + 1):                     # every entry count, cursor on each row
        ents = S.ENTRIES[:n]
        for cur in range(n):
            mock = Image.new("RGBA", (W, H), (112, 176, 96, 255))
            frame_a(mock, ents, cur)
            lay = Image.new("RGBA", (W, H), (112, 176, 96, 255))
            g.start(lay, ents, cur, lambda l: None)
            d = ImageChops.difference(lay.convert("RGB"), mock.convert("RGB")).getbbox()
            if d is not None:
                ok = False
                print("banner n=%d cursor %d DIFFERS %s" % (n, cur, d))
    print("all banners (1..9 entries, every cursor) checked")
    return ok


def frame_a(out, entries, cursor):
    """mock_start_bw2.start_a for any entry list and pitch."""
    saved = (S.ENTRIES, S.PITCH)
    S.ENTRIES, S.PITCH = entries, pitch(len(entries))
    try:
        S.start_a(out, cursor)
    finally:
        S.ENTRIES, S.PITCH = saved


# ------------------------------------------------------------------ header
def rgb555(c):
    return "RGB(%d, %d, %d)" % (c[0] // 8, c[1] // 8, c[2] // 8)


def write_header(rows, cols, pills, freqs, layout):
    a = []
    A = a.append
    A("// GENERATED by dev_scripts/orchid_ui/export_start_bw2.py - do not edit by hand.")
    A("// U1d: start menu banner A, place / clock boxes H2 and the radio toast (mock_start_bw2.py).")
    A("#ifndef GUARD_DATA_START_MENU_BW2_H")
    A("#define GUARD_DATA_START_MENU_BW2_H")
    A("")
    A("// start_obj.pal roles")
    for i, r in enumerate(ROLE):
        if i:
            A("#define OSM_C_%-14s %d" % (r, i))
    A("")
    A("// banner (mock_start_bw2.start_a): navy rail flush right, rows %d px (%d from %d entries)" % (PITCH, PITCH_TIGHT, TIGHT_FROM))
    A("#define OSM_PITCH          %d" % PITCH)
    A("#define OSM_PITCH_TIGHT    %d" % PITCH_TIGHT)
    A("#define OSM_TIGHT_FROM     %d" % TIGHT_FROM)
    A("#define OSM_BW             %d" % BW)
    A("#define OSM_X0             %d  // banner left edge when docked" % X0)
    A("#define OSM_MAX_ENTRIES    %d" % MAX_ENTRIES)
    A("#ifdef OSM_START_MENU")
    A("// banner.png: [entries - 1] = {tile offset, number of 32x64 OBJs}")
    A("static const u16 sOsmBannerLayout[OSM_MAX_ENTRIES][2] = {%s};" % ", ".join("{%d, %d}" % t for t in layout))
    A("#endif")
    A("// row r's slot starts at banner top + 1 + r * pitch; the gold tab covers its slot, %d rows" % TAB_H)
    A("#define OSM_TAB_H          %d" % TAB_H)
    A("#define OSM_TAB_TEXT_DY    %d  // small font, from the tab top" % tab_text_dy())
    A("#define OSM_TAB_PAD        16  // tab left = banner x - name width - this")
    A("#define OSM_NAME_GAP       4   // name right edge = selected icon x - this")
    A("// menu icons' drawn boxes (menu_icons.png frames): x0, y0, w, h; centred in the rail (and on the tab)")
    A("#ifdef OSM_START_MENU")
    A("static const u8 sOsmIconBoxes[%d][4] = {%s};" % (len(S.ICON_NAMES), ", ".join("{%d, %d, %d, %d}" % b for b in icon_boxes())))
    A("#endif")
    A("")
    A("// boxes (mock_start_bw2.two_tier): white tier rows 0..%d, ink seam, navy rail to row %d, open left" % (S.TOP_ROWS - 2, S.ALL_ROWS - 1))
    A("#define OSM_BOX_TOP        %d" % BOX_TOP)
    A("#define OSM_CLOCK_TOP      %d" % CLOCK_TOP)
    A("#define OSM_BOX2_ROWS      %d" % S.ALL_ROWS)
    A("#define OSM_BOX1_ROWS      %d  // white tier alone (indoors)" % S.TOP_ROWS)
    A("#define OSM_END_W          %d  // end pieces' width" % END_W)
    A("#define OSM_TEXT_X         6")
    A("#define OSM_BOX2_PAD       %d  // right end = text x + widest content + this" % (4 + S.POINT))
    A("#define OSM_BOX1_PAD       %d" % (4 + 7))
    A("#define OSM_PART_GAP       4   // between rail parts")
    A("#define OSM_NAME_PILL_GAP  3   // toast: station name to its frequency pill")
    A("#define OSM_PLACE_TEXT_DY  %d" % place_text_dy())
    A("#define OSM_CLOCK_TEXT_DY  %d" % clock_text_dy())
    A("#define OSM_RAIL_PILL_DY   %d" % rail_pill_dy())
    A("#define OSM_RAIL_TEXT_DY   %d" % rail_text_dy())
    A("#define OSM_NOTE_DY        %d" % note_dy())
    A("#define OSM_TOAST_PILL_DY  %d" % toast_pill_dy())
    A("")
    A("// hud_pieces.png (32 px wide): x, y, w, h")
    for name in ("TAB_END", "BOX2_END", "BOX1_END", "NOTE"):
        x, y, w, h = rows[name]
        A("#define OSM_%s_X %d" % (name, x))
        A("#define OSM_%s_Y %d" % (name, y))
        A("#define OSM_%s_W %d" % (name, w))
        A("#define OSM_%s_H %d" % (name, h))
    A("#define OSM_PIECES_H       %d" % PIECES_H[0])
    A("#define OSM_PILLS_Y        %d  // one 9-row pill per enum OrchidWeatherCap" % pills[0])
    A("#define OSM_FREQ_PILLS_Y   %d  // one per radio station" % freqs[0])
    A("#define OSM_PILL_ROWS      9")
    A("#ifdef OSM_HUD_PIECES")
    A("static const u8 sOsmPillWidths[] = {%s};" % ", ".join(map(str, pills[1])))
    A("static const u8 sOsmFreqPillWidths[] = {%s};" % ", ".join(map(str, freqs[1])))
    A("// repeating columns (palette roles, top to bottom)")
    for name, col in cols.items():
        A("static const u8 sOsm%sColumn[%d] = {%s};" % (name.title().replace("_", ""), len(col), ", ".join(map(str, col))))
    A("#endif // OSM_HUD_PIECES")
    A("")
    A("// weather / time-of-day pills: ACCENT ramp (dark, face, light) per enum OrchidWeatherCap")
    A("enum OrchidWeatherCap")
    A("{")
    for n in CAP_NAMES:
        A("    ORCHID_WXCAP_%s," % n)
    A("    ORCHID_WXCAP_COUNT,")
    A("};")
    A("// slide: banner + tab pushed right / boxes pushed left, per frame (round 3's ease, scaled to clear the")
    A("// tab (%d px from the right edge) and the 128 px box canvas)" % SLIDE_BANNER)
    A("#define OSM_OPEN_FRAMES  %d" % (len(OPEN) - 1))
    A("#define OSM_CLOSE_FRAMES %d" % (len(CLOSE) - 1))
    A("#ifdef OSM_START_MENU")
    A("static const u8 sOsmSlideOpen[%d][2] = {%s};" % (len(OPEN), ", ".join("{%d, %d}" % t for t in slide(OPEN))))
    A("static const u8 sOsmSlideClose[%d][2] = {%s};" % (len(CLOSE), ", ".join("{%d, %d}" % t for t in slide(CLOSE))))
    A("#endif")
    A("")
    A("#ifdef OSM_START_MENU")
    A("static const u16 sOrchidWeatherCapRamps[ORCHID_WXCAP_COUNT][3] = {")
    for n, key in zip(CAP_NAMES, PILL_ORDER):
        ramp = S.ramp(key) if key else (INK, INK, INK)
        A("    [ORCHID_WXCAP_%s] = {%s}," % (n, ", ".join(rgb555(v) for v in ramp)))
    A("};")
    A("#endif")
    A("")
    A("#endif // GUARD_DATA_START_MENU_BW2_H")
    with open(HEADER, "w") as f:
        f.write("\n".join(a) + "\n")


PIECES_H = [0]

# round 3's slide (export_system.py): banner 73 px, pill 104 px at the far end
OPEN = [(73, 104), (56, 80), (42, 60), (31, 44), (22, 31), (14, 21), (9, 13), (5, 8), (3, 4), (1, 2), (0, 0), (0, 0), (0, 0)]
CLOSE = [(0, 0), (1, 2), (5, 6), (10, 15), (18, 26), (29, 41), (41, 58), (56, 80), (73, 104)]
SLIDE_BANNER = 112        # clears a tab whose label is up to 112 - BW - 16 = 71 px wide (names are 7 characters)
SLIDE_BOX = 128


def slide(table):
    return [(int(round(b * SLIDE_BANNER / 73)), int(round(p * SLIDE_BOX / 104))) for b, p in table]


def save_indexed(im, path):
    flat = [v for rgb in PAL for v in rgb]
    out = im.copy()
    out.putpalette(flat + [0] * (768 - len(flat)))
    out.save(path, transparency=0)


def main(check_dir=None):
    check_stations()
    sheet, rows, cols, pills, freqs = pieces()
    PIECES_H[0] = sheet.size[1]
    banner, layout = banner_sheet()
    g = Game(sheet, rows, cols, pills, freqs, banner, layout)
    if check_dir:
        os.makedirs(check_dir, exist_ok=True)
    ok = checks(g, check_dir)
    if not ok:
        print("NOT WRITTEN: the rebuilt frames differ from the mockup")
        sys.exit(1)
    if check_dir:
        return
    save_indexed(sheet, os.path.join(OUT, "hud_pieces.png"))
    save_indexed(banner, os.path.join(OUT, "banner.png"))
    write_jasc(os.path.join(OUT, "start_obj.pal"), PAL)
    write_header(rows, cols, pills, freqs, layout)
    print("pieces %dx%d, banner %dx%d (%d tiles), header %s" % (sheet.size + banner.size + (sum(k for _, k in layout) * 32,
                                                                   os.path.relpath(HEADER, ROOT))))


if __name__ == "__main__":
    if len(sys.argv) > 2 and sys.argv[1] == "--check":
        main(sys.argv[2])
    else:
        main()
