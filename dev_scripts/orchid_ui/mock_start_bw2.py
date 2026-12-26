"""
Round 4 follow-up: the start menu and the field pills in the owner's picks (2026-12-26):
look V3 Two-tier, status S1 pill, command menu A (BW2 row).

  Start A  today's right-edge banner, restyled: navy rail column, the selected entry a gold
           pointed tab with its name (as variant B). Pills as two boxes (H2).
  Start B  a BW2 dock in the battle tray: one row of icon buttons (menu A's buttons), the
           selected entry's name and a one-line hint under them. Pills as one box (H1).
  H1       one two-tier box top-left: place name in the white tier, weather pill + time pill +
           clock in the navy rail (the bottom-left clock pill goes away).
  H2       two two-tier boxes: place / weather top-left, clock / time of day bottom-left.
  Toast    the radio's "now playing" in the same box: station name in its colour with a
           frequency pill, the song in the rail.

Every element goes through mock_battle_bw2's spacing checks (UI spacing rule).
usage: mock_start_bw2.py OUT_DIR
"""
import json
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mock_battle_bw2 as B  # noqa: E402
from mock_battle_bw2 import (L, W, H, INK, WHITE, PANEL, SHADE, NAVY, NAVY_DARK, NAVY_LIGHT, GOLD, GOLD_DARK,  # noqa: E402
                             GOLD_LIGHT, TRAY, TRAY_IN, c, text, twidth, mini, mini_w, poly_mask, fill, chk,
                             apart, hchk, centre_y, caps_y, caps_rows, digits_y, grab, edge_of, CHECKS, up, stamp,
                             centred_x)
from PIL import Image  # noqa: E402
import kit_ext as K  # noqa: E402
import system_ext as X  # noqa: E402
import mock_weather_pill as WP  # noqa: E402
import mock_radio as R  # noqa: E402

# ------------------------------------------------------------------ the pill font, completed
B.MINI.update({
    "C": ["XXX", "X..", "X..", "X..", "XXX"], "D": ["XX.", "X.X", "X.X", "X.X", "XX."],
    "E": ["XXX", "X..", "XX.", "X..", "XXX"], "G": ["XXX", "X..", "X.X", "X.X", "XXX"],
    "I": ["XXX", ".X.", ".X.", ".X.", "XXX"], "M": ["X...X", "XX.XX", "X.X.X", "X...X", "X...X"],
    "U": ["X.X", "X.X", "X.X", "X.X", "XXX"], "V": ["X.X", "X.X", "X.X", "X.X", ".X."],
    "W": ["X...X", "X...X", "X.X.X", "XX.XX", "X...X"], "Y": ["X.X", "X.X", ".X.", ".X.", ".X."],
    "0": ["XXX", "X.X", "X.X", "X.X", "XXX"], "1": [".X.", "XX.", ".X.", ".X.", "XXX"],
    "2": ["XX.", "..X", ".X.", "X..", "XXX"], "3": ["XX.", "..X", ".X.", "..X", "XX."],
    "4": ["X.X", "X.X", "XXX", "..X", "..X"], "5": ["XXX", "X..", "XX.", "..X", "XX."],
    "6": [".XX", "X..", "XXX", "X.X", "XXX"], "7": ["XXX", "..X", ".X.", ".X.", ".X."],
    "8": ["XXX", "X.X", "XXX", "X.X", "XXX"], "9": ["XXX", "X.X", "XXX", "..X", "XX."],
    ".": [".", ".", ".", ".", "X"],
})

# weather (approved cap ramps, mock_weather_pill.STYLES) -> pill label
WEATHER = {"clear": "CLEAR", "sun": "SUN", "rain": "RAIN", "storm": "STORM", "snow": "SNOW", "fog": "FOG",
           "smog": "SMOG", "sand": "SAND", "ash": "ASH", "cloud": "CLOUD", "water": "DIVE"}
WEATHER_NAME = {k: WP.STYLES[k][0] for k in WEATHER}
TIMES = {"clock_morning": "MORN", "clock_day": "DAY", "clock_evening": "EVE", "clock_night": "NIGHT"}


def ramp(key):
    dark, face, light = WP.STYLES[key][1]
    return c(*dark), c(*face), c(*light)


def pill(lay, x, y, label, face, dark):
    """S1 pill: 9 rows, ink rim, coloured face with its dark bottom row, white 3x5 caps
    with 1 px clear inside. Returns its width."""
    w = mini_w(label) + 6
    lay.hline(x + 1, x + w - 2, y, INK)
    lay.hline(x + 1, x + w - 2, y + 8, INK)
    for yy in range(1, 8):
        lay.set(x, y + yy, INK)
        lay.set(x + w - 1, y + yy, INK)
        lay.hline(x + 1, x + w - 2, y + yy, face)
    lay.hline(x + 1, x + w - 2, y + 7, dark)
    mini(lay, x + 3, y + 2, label, WHITE)
    return w


def pill_w(label):
    return mini_w(label) + 6


# ------------------------------------------------------------------ V3 two-tier box
TOP_ROWS, ALL_ROWS, POINT = 14, 26, 11      # white tier top..top+13, seam top+13, rail to top+25


def two_tier(lay, x1, top, who, right=True):
    """V3's block docked to the left screen edge (open), pointed at x1. Returns (upper, lower)."""
    whole = poly_mask(-1, x1, top, top + ALL_ROWS - 1, right=POINT, right_dir=">")
    upper = {p for p in whole if p[1] <= top + TOP_ROWS - 1}
    lower = {p for p in whole if p[1] >= top + TOP_ROWS - 1}
    fill(lay, upper, WHITE, INK, None, PANEL, open_edges="l")
    fill(lay, lower, NAVY, INK, NAVY_LIGHT, NAVY_DARK, open_edges="l")
    for (x, y) in whole:
        if y == top + TOP_ROWS - 1:
            lay.set(x, y, INK)
    return whole, upper, lower


def box_width(upper_w, lower_w):
    """x1 so both tiers' contents clear the slant by 4 px (contents start at x 6)."""
    return 6 + max(upper_w, lower_w) + 4 + POINT


def upper_text(lay, top, s, fg, sh, upper, who, font="small"):
    ty = caps_y(top + 1, top + TOP_ROWS - 2, font)
    with grab() as pt:
        text(lay, 6, ty, s, fg, sh, font=font)
    chk(who, upper, pt, caps_rows(ty, font), "l")
    return pt, ty


def rail_row(lay, top, parts, lower, who):
    """Rail contents left to right: ('pill', label, face, dark) | ('text', s) | ('digits', s) |
    ('icon', rows); 3 px between parts, each centred on the rail."""
    it, ib = top + TOP_ROWS, top + ALL_ROWS - 2
    x = 6
    sets = []
    for part in parts:
        with grab() as pp:
            if part[0] == "pill":
                x += pill(lay, x, centre_y(it, ib, 0, 8), part[1], part[2], part[3])
            elif part[0] == "text":
                text(lay, x, caps_y(it, ib), part[1], WHITE, INK)
                x += twidth(part[1])
            elif part[0] == "digits":
                text(lay, x, digits_y(it, ib), part[1], WHITE, INK)
                x += twidth(part[1])
            elif part[0] == "icon":
                rows = part[1]
                stamp(lay, x, centre_y(it, ib, 0, len(rows) - 1), rows, part[2] if len(part) > 2 else WHITE)
                x += len(rows[0])
        chk(who + ": " + str(part[1] if part[0] != "icon" else "icon"), lower, pp, open_edges="l")
        sets.append(pp)
        x += 4
    apart(who + ": rail parts", *sets)
    return x - 4


def rail_width(parts):
    w = 0
    for part in parts:
        if part[0] == "pill":
            w += pill_w(part[1])
        elif part[0] in ("text", "digits"):
            w += twidth(part[1])
        elif part[0] == "icon":
            w += len(part[1][0])
        w += 4
    return w - 4


def place_box(lay, top, place, weather, time_key, clock, who, one_box=True):
    """H1 (one_box): name over [weather pill][time pill] clock. H2: name over [weather pill] Weather."""
    parts = []
    if weather:
        d, f, l = ramp(weather)
        parts.append(("pill", WEATHER[weather], f, d))
    if one_box:
        d, f, l = ramp(time_key)
        parts += [("pill", TIMES[time_key], f, d), ("digits", clock)]

    if not parts:                            # H2 indoors: nothing for the rail, so the white tier alone
        x1 = 6 + twidth(place) + 4 + 7
        whole = poly_mask(-1, x1, top, top + TOP_ROWS - 1, right=7, right_dir=">")
        fill(lay, whole, WHITE, INK, None, PANEL, open_edges="l")
        upper_text(lay, top, place, INK, SHADE, whole, who + ": place")
        return whole
    x1 = box_width(twidth(place), rail_width(parts))
    whole, upper, lower = two_tier(lay, x1, top, who)
    pn, _ = upper_text(lay, top, place, INK, SHADE, upper, who + ": place")
    rail_row(lay, top, parts, lower, who)
    return whole


def clock_box(lay, top, time_key, clock, who):
    """H2's second box, bottom-left: the time over its time-of-day pill and name."""
    d, f, l = ramp(time_key)
    parts = [("pill", TIMES[time_key], f, d)]
    x1 = box_width(twidth(clock), rail_width(parts))
    whole, upper, lower = two_tier(lay, x1, top, who)
    ty = caps_y(top + 1, top + TOP_ROWS - 2)
    with grab() as pt:
        text(lay, 6, digits_y(top + 1, top + TOP_ROWS - 2), clock, INK, SHADE)
    chk(who + ": clock", upper, pt, open_edges="l")
    rail_row(lay, top, parts, lower, who)
    return whole


NOTE = ["..XXX", "..X.X", "..X.X", "..X..", "XXX..", "XXX..", ".X..."]   # 5x7 quaver


def toast_box(lay, top, station, who):
    name, freq, region, rmp, tag, song, unlocked = station
    dark, face, light = c(*rmp[0]), c(*rmp[1]), c(*rmp[2])
    fstr = "%.1f" % freq
    parts = [("icon", NOTE), ("text", song)]
    up_w = twidth(name) + 3 + pill_w(fstr)
    x1 = box_width(up_w, rail_width(parts))
    whole, upper, lower = two_tier(lay, x1, top, who)
    pn, ty = upper_text(lay, top, name, dark, light, upper, who + ": station")
    ct, cb = caps_rows(ty)
    with grab() as pp:
        pill(lay, 6 + twidth(name) + 3, (ct + cb + 1) // 2 - 4, fstr, face, dark)
    chk(who + ": frequency pill", upper, pp, open_edges="l")
    apart(who + ": station / pill", pn, pp)
    rail_row(lay, top, parts, lower, who)
    return whole


# ------------------------------------------------------------------ menu icons
ICON_NAMES = ["POKéDEX", "POKéMON", "BAG", "PHONE", "PLAYER", "SAVE", "OPTION", "EXIT", "RETIRE", "REST",
              "DEXNAV", "DEBUG", "PASS"]
_ICON_SHEET = None


def menu_icon(name):
    global _ICON_SHEET
    if _ICON_SHEET is None:
        _ICON_SHEET = K.sheet_rgba(Image.open(K.G("start_menu", "menu_icons.png")))
    i = ICON_NAMES.index(name)
    return _ICON_SHEET.crop((0, i * 16, 16, i * 16 + 16))


ENTRIES = ["POKéDEX", "POKéMON", "BAG", "PHONE", "PLAYER", "PASS", "SAVE", "OPTION", "EXIT"]
HINTS = {"POKéDEX": "Look up the Pokémon you've seen.", "POKéMON": "Check and arrange your team.",
         "BAG": "Check the items you're carrying.", "PHONE": "Use your Rotom Phone's apps.",
         "PLAYER": "Look at your Trainer Card.", "PASS": "Open your Pokétopia Pass.",
         "SAVE": "Save your progress.", "OPTION": "Change the game's settings.", "EXIT": "Close this menu."}


def icon_pts(icon, x, y):
    a = icon.split()[3].load()
    return {(x + i, y + j) for i in range(16) for j in range(16) if a[i, j]}


def centred_icon_xy(icon, mask, open_edges=""):
    """Place the icon so its visible pixels sit centred in mask's interior, both ways."""
    bx0, by0, bx1, by1 = icon.getbbox()
    inner = mask - edge_of(mask, open_edges)
    ys = [p[1] for p in inner]
    iy = (min(ys) + max(ys) + 1) // 2 - (by1 - by0) // 2 - by0
    mid = iy + (by0 + by1) // 2
    row = [p[0] for p in inner if p[1] == mid]
    lo, hi = min(row), max(row)
    ix = lo + (hi - lo + 1 - (bx1 - bx0)) // 2 - bx0
    return ix, iy


def fit_icon(icon, mask, y, x_lo, x_hi):
    """Middle of the x positions where the icon keeps 1 px clear of mask's outline."""
    edge = edge_of(mask)
    a = icon.split()[3].load()
    px = [(i, j) for i in range(16) for j in range(16) if a[i, j]]
    ok = [x for x in range(x_lo, x_hi) if all((x + i + dx, y + j + dy) in mask and (x + i + dx, y + j + dy) not in edge
                                             for (i, j) in px for dx in (-1, 0, 1) for dy in (-1, 0, 1))]
    return ok[len(ok) // 2] if ok else None


# ------------------------------------------------------------------ Start A: banner, restyled
PITCH = 17                                   # 9 rows: 9 * 17 + 6 = 159 (approved tight pitch)
BAN_W = 25


def start_a(out, cursor, who="start A"):
    lay = L()
    n = len(ENTRIES)
    h = n * PITCH + 6
    y0 = (H - h) // 2
    x0 = W - BAN_W
    body = poly_mask(x0, W, y0, y0 + h - 1)
    fill(lay, body, NAVY, INK, NAVY_LIGHT, NAVY_DARK, open_edges="r")
    icons = []
    for i, e in enumerate(ENTRIES):
        iy = y0 + 3 + i * PITCH
        if i == cursor:
            continue
        ic = menu_icon(e)
        slot = poly_mask(x0, W, iy - 2, iy + PITCH - 1)        # the row's share of the banner
        ix, iy2 = centred_icon_xy(ic, slot & body, "r")
        icons.append((ic, (ix, iy2)))
        chk(who + ": icon " + e, body, icon_pts(ic, ix, iy2), open_edges="r", centre=False)
    # selected: gold pointed tab that pokes out left with the name
    e = ENTRIES[cursor]
    ty0 = y0 + 3 + cursor * PITCH - 2
    ty1 = ty0 + 19
    lw = twidth(e)
    tx0 = x0 - lw - 16
    tab = poly_mask(tx0, W, ty0, ty1, left=9, left_dir="<")
    fill(lay, tab, GOLD, GOLD_DARK, GOLD_LIGHT, GOLD_DARK, open_edges="r")
    ic = menu_icon(e)
    ix, iy = centred_icon_xy(ic, poly_mask(x0, W, ty0, ty1), "r")
    icons.append((ic, (ix, iy)))
    pi = icon_pts(ic, ix, iy)
    chk(who + ": selected icon", tab, pi, open_edges="r")
    ty = caps_y(ty0 + 1, ty1 - 1)
    with grab() as pt:
        text(lay, ix - 4 - lw, ty, e, INK, GOLD_DARK)
    chk(who + ": selected name", tab, pt, caps_rows(ty), "r")
    apart(who + ": name / icon", pt, pi)
    out.alpha_composite(lay.im)
    for im, xy in icons:
        out.alpha_composite(im, xy)


# ------------------------------------------------------------------ Start B: BW2 dock
def start_b(out, cursor, who="start B"):
    lay = L()
    B.tray(lay)
    n = len(ENTRIES)
    bw, gap = 24, 2
    total = n * bw + (n - 1) * gap
    bx0 = (W - total) // 2
    r0, r1 = B.ACT_ROWS[0], B.ACT_ROWS[1]
    icons = []
    for i, e in enumerate(ENTRIES):
        x0 = bx0 + i * (bw + gap)
        x1 = x0 + bw - 1
        m = poly_mask(x0, x1, r0, r1, left=3, right=3, left_dir="<", right_dir=">")
        if i == cursor:
            fill(lay, m, GOLD, GOLD_DARK, GOLD_LIGHT, GOLD_DARK)
        else:
            fill(lay, m, NAVY, INK, NAVY_LIGHT, NAVY_DARK)
        ic = menu_icon(e)
        ix, iy = centred_icon_xy(ic, m)
        icons.append((ic, (ix, iy)))
        pi = icon_pts(ic, ix, iy)
        chk(who + ": icon " + e, m, pi)
        hchk(who + ": icon " + e, m, pi)
    # name + hint row: navy cap with the name, white face with the hint
    e = ENTRIES[cursor]
    y0, y1 = B.ACT_ROWS[2], B.ACT_ROWS[3]
    m = poly_mask(2, 237, y0, y1, left=4, right=4, left_dir="<", right_dir=">")
    fill(lay, m, WHITE, INK, WHITE, PANEL)
    seam = 2 + 52
    cap = {p for p in m if p[0] <= seam}
    fill(lay, cap, NAVY, INK, NAVY_LIGHT, NAVY_DARK)
    ty = caps_y(y0 + 1, y1 - 1)
    with grab() as pn:
        text(lay, centred_x(e, cap, ty), ty, e, WHITE, INK)
    chk(who + ": name", cap, pn, caps_rows(ty))
    hchk(who + ": name", cap, pn)
    face = {p for p in m if p[0] >= seam}
    hint = HINTS[e]
    f = "normal" if twidth(hint, "normal") <= 237 - seam - 12 else "narrow"
    hy = caps_y(y0 + 1, y1 - 1, "normal")
    with grab() as ph:
        text(lay, seam + 5, hy, hint, INK, SHADE, font=f)
    chk(who + ": hint", face, ph, caps_rows(hy, "normal"))
    out.alpha_composite(lay.im)
    for im, xy in icons:
        out.alpha_composite(im, xy)


# ------------------------------------------------------------------ frames
def field(place="Tosa Port", weather="rain", time_key="clock_day", clock="14:05", hud="H1"):
    out = X.field_scene("brendan")
    lay = L()
    if hud == "H1":
        place_box(lay, 4, place, weather, time_key, clock, "H1 %s" % (weather or "indoor"), one_box=True)
    else:
        place_box(lay, 4, place, weather, time_key, clock, "H2 %s" % (weather or "indoor"), one_box=False)
        clock_box(lay, H - 4 - ALL_ROWS, time_key, clock, "H2 clock %s" % time_key)
    out.alpha_composite(lay.im)
    return out


def frame_start(variant, cursor=2, **kw):
    out = field(hud="H2" if variant == "A" else "H1", **kw)
    (start_a if variant == "A" else start_b)(out, cursor)
    return out.convert("RGB")


def hud_sheet(hud):
    """Every weather (and indoors), then every time of day, for one pill layout."""
    rows = []
    for wx in list(WEATHER) + [None]:
        lay = L(W, 36)
        place_box(lay, 4, "Tosa Port" if wx else "Bura Library", wx, "clock_day", "14:05",
                  "%s sheet %s" % (hud, wx or "indoor"), one_box=hud == "H1")
        rows.append(lay)
    for tk, clk in (("clock_morning", "7:20"), ("clock_day", "14:05"), ("clock_evening", "18:40"),
                    ("clock_night", "23:15")):
        lay = L(W, 36)
        if hud == "H1":
            place_box(lay, 4, "Tosa Port", "clear", tk, clk, "%s sheet %s" % (hud, tk), one_box=True)
        else:
            clock_box(lay, 4, tk, clk, "%s sheet %s" % (hud, tk))
        rows.append(lay)
    cols = 2
    per = (len(rows) + 1) // cols
    sheet = Image.new("RGB", (cols * 150 + 6, per * 36), (112, 176, 96))
    for i, lay in enumerate(rows):
        bg = Image.new("RGBA", (150, 36), (112, 176, 96, 255))
        bg.alpha_composite(lay.im.crop((0, 0, 150, 36)))
        sheet.paste(bg.convert("RGB"), ((i // per) * 156, (i % per) * 36))
    return sheet


def toast_frame(k):
    out = X.field_scene("brendan")
    lay = L()
    toast_box(lay, 4, R.STATIONS[k], "toast %s" % R.STATIONS[k][0])
    out.alpha_composite(lay.im)
    return out.convert("RGB")


def main(out):
    os.makedirs(out, exist_ok=True)
    for v in ("A", "B"):
        for cur in (0, 2, 5):
            up(frame_start(v, cur)).save(os.path.join(out, "start_%s_%d.png" % (v, cur)))
    up(frame_start("B", 6, weather=None, place="Bura Library")).save(os.path.join(out, "start_B_indoor.png"))
    for hud in ("H1", "H2"):
        up(hud_sheet(hud)).save(os.path.join(out, "hud_%s.png" % hud))
    for k in (0, 3):
        up(toast_frame(k)).save(os.path.join(out, "toast_%d.png" % k))
    bad = [ck for ck in CHECKS if not ck["ok"]]
    names = {ck["name"] for ck in CHECKS}
    json.dump({"checks": len(CHECKS), "distinct": len(names), "failing": bad},
              open(os.path.join(out, "start_notes.json"), "w"), indent=1)
    print("ok", out, "| spacing checks:", len(CHECKS), "distinct:", len(names), "failing:", len(bad))
    for f in bad:
        print("  FAIL", f)


if __name__ == "__main__":
    main(sys.argv[1])
