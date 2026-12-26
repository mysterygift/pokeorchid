"""
Orchid battle UI, round 4: Black 2 / White 2 style info strips (mockups only).

Owner's brief (2026-12-26): rebuild the healthboxes in the BW2 style, keep the
gender-coloured names, find a place for status (small pill tags or compact icons
next to each Pokémon's info), and offer matching FIGHT / BAG / POKéMON / RUN and
move-select designs.

Healthbox looks
  V1 Strip     name + Lv float above a long white strip (ink-outlined text), HP tag + bar
               on the strip, the player's HP numbers on a dark slanted band, EXP under it.
  V2 Plate     name + Lv sit on a dark navy plate docked on the strip (readable on any
               scene); the player's HP numbers share the plate.
  V3 Two-tier  one pointed strip, white upper tier (name in today's exact gender colours)
               over a navy rail carrying the HP tag + bar (and the player's numbers).

Status placements (shown on every look)
  S1 Pill      a small 3-letter pill in the status colour right after the name.
  S2 Chip      a 10x10 pictogram chip at the strip's pointed end.
  S3 Tag       the gold HP tag itself turns into the status tag (colour + 3 letters).

Menus
  A  BW2 row   FIGHT across the top, BAG / RUN / POKéMON in a row under it (BW2's own
               arrangement), chamfered buttons with the strips' pointed ends.
  B  2x2       four chamfered buttons, FIGHT top-left.
  Moves: 2x2 chamfered move strips, type cap on the left, PP on a dark slanted band.

usage: mock_battle_bw2.py OUT_DIR
"""
import json
import os
import sys
from PIL import Image

import kit_ext as K
import battle_ext as BX
from gamefont import _font, _charmap, text_width
import gamefont as _GF
_GF._FONTS.setdefault("small_narrower", ("latin_small_narrower.png", "gFontSmallNarrowerLatinGlyphWidths"))
from kit import snap

W, H = 240, 160
TRAY = 112


# ================================================================== colours (BGR555-snapped)
def c(*rgb):
    return snap(rgb)


INK = c(40, 40, 64)
WHITE = c(248, 248, 248)
PANEL = c(232, 232, 224)
SHADE = c(192, 192, 184)
DARK = c(144, 144, 152)
NAVY = c(40, 48, 88)
NAVY_DARK = c(24, 32, 56)
NAVY_LIGHT = c(80, 96, 144)
GOLD_DARK, GOLD, GOLD_LIGHT = c(216, 128, 32), c(248, 208, 88), c(248, 240, 168)
TROUGH, TROUGH_HI = c(144, 144, 152), c(120, 120, 136)
HP = {"g": (c(112, 248, 168), c(88, 208, 128)), "y": (c(248, 224, 56), c(200, 168, 8)),
      "r": (c(248, 88, 56), c(168, 64, 72))}
EXP1, EXP2 = c(64, 200, 248), c(40, 128, 208)

# gender name colours: today's pair for light faces, a lighter shade of the same hue for
# dark plates / outlined text
NAME_LIGHT_BG = {"M": (c(40, 80, 184), c(168, 192, 232)), "F": (c(184, 48, 72), c(232, 176, 184)),
                 None: (INK, SHADE)}
NAME_DARK_BG = {"M": c(120, 176, 248), "F": c(248, 136, 168), None: WHITE}

STATUS = {  # face, dark  (status_icons.py ramps)
    "psn": (c(192, 96, 192), c(128, 48, 136)), "tox": (c(144, 56, 160), c(88, 24, 104)),
    "par": (c(184, 176, 24), c(128, 112, 8)), "slp": (c(160, 160, 136), c(104, 104, 88)),
    "frz": (c(120, 168, 224), c(64, 104, 168)), "frb": (c(120, 168, 224), c(64, 104, 168)),
    "brn": (c(232, 112, 80), c(168, 56, 40)), "fnt": (c(184, 40, 40), c(112, 16, 32)),
}
CODE = {"psn": "PSN", "tox": "TOX", "par": "PAR", "slp": "SLP", "frz": "FRZ", "frb": "FRB",
        "brn": "BRN", "fnt": "FNT"}

BTN = {  # light, face, dark
    "red": (c(248, 160, 136), c(224, 80, 64), c(152, 32, 48)),
    "yellow": (c(248, 224, 120), c(224, 168, 32), c(152, 96, 16)),
    "green": (c(160, 224, 120), c(80, 168, 72), c(32, 104, 56)),
    "blue": (c(152, 192, 248), c(72, 128, 216), c(40, 72, 152)),
}
TYPE_RAMP = {  # cap colours for the move strips (Gen 3 type-icon hues)
    "grass": (c(144, 216, 104), c(88, 168, 72), c(40, 104, 48)),
    "normal": (c(216, 216, 184), c(168, 160, 128), c(112, 104, 80)),
    "dark": (c(160, 136, 120), c(112, 88, 72), c(64, 48, 40)),
    "bug": (c(200, 216, 72), c(160, 176, 32), c(104, 112, 16)),
}


# ================================================================== tiny 3x5 caps (tags)
MINI = {
    "A": ["XXX", "X.X", "XXX", "X.X", "X.X"], "B": ["XX.", "X.X", "XX.", "X.X", "XX."],
    "F": ["XXX", "X..", "XX.", "X..", "X.."], "H": ["X.X", "X.X", "XXX", "X.X", "X.X"],
    "L": ["X..", "X..", "X..", "X..", "XXX"], "N": ["X..X", "XX.X", "X.XX", "X..X", "X..X"],
    "O": ["XXX", "X.X", "X.X", "X.X", "XXX"], "P": ["XX.", "X.X", "XX.", "X..", "X.."],
    "R": ["XX.", "X.X", "XX.", "X.X", "X.X"], "S": [".XX", "X..", ".X.", "..X", "XX."],
    "T": ["XXX", ".X.", ".X.", ".X.", ".X."], "X": ["X.X", "X.X", ".X.", "X.X", "X.X"],
    "Z": ["XXX", "..X", ".X.", "X..", "XXX"],
    "E": ["XXX", "X..", "XX.", "X..", "XXX"], "W": ["X...X", "X...X", "X.X.X", "X.X.X", ".X.X."],
}

PICTO6 = {  # 6x6 pictograms for the S2 chip
    "psn": ["..X...", ".XXX..", ".XXX..", "XXXXX.", "XXXXX.", ".XXX.."],
    "tox": [".XXXX.", "X.XX.X", "XXXXXX", ".X..X.", ".XXXX.", "......"],
    "par": ["...XX.", "..XX..", ".XXXX.", "..XX..", ".XX...", "XX...."],
    "slp": ["XXXXX.", "...X..", "..X...", ".X....", "XXXXX.", "......"],
    "brn": ["..X...", "..XX..", ".XXXX.", "XXXXXX", "XXXXXX", ".XXXX."],
    "frz": ["X.XX.X", ".XXXX.", "XXXXXX", "XXXXXX", ".XXXX.", "X.XX.X"],
    "frb": ["..XX..", ".XXXX.", "XX..XX", "XX..XX", ".XXXX.", "..XX.."],
    "fnt": ["X....X", ".X..X.", "..XX..", "..XX..", ".X..X.", "X....X"],
}


# ================================================================== canvas
CAPTURE = []          # stack of point sets: every pixel drawn while one is open is recorded
class L:
    """RGBA layer with pixel helpers; every element is drawn on its own layer so the
    colour count of each OBJ / BG palette can be checked."""

    def __init__(self, w=W, h=H):
        self.im = Image.new("RGBA", (w, h), (0, 0, 0, 0))
        self.px = self.im.load()
        self.w, self.h = w, h

    def set(self, x, y, col):
        if col is not None and 0 <= x < self.w and 0 <= y < self.h:
            self.px[x, y] = col + (255,)
            if CAPTURE:
                CAPTURE[-1].add((x, y))

    def get(self, x, y):
        if 0 <= x < self.w and 0 <= y < self.h:
            p = self.px[x, y]
            return p[:3] if p[3] else None
        return None

    def rect(self, x0, y0, x1, y1, col):
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                self.set(x, y, col)

    def hline(self, x0, x1, y, col):
        self.rect(min(x0, x1), y, max(x0, x1), y, col)

    def colours(self):
        return {p[:3] for p in self.im.getdata() if p[3]}


def text(lay, x, y, s, fg, shadow=None, font="small", outline=None):
    """ROM glyphs. outline = ink ring around every glyph pixel (for text on the scene)."""
    px, widths = _font(font)
    cm = _charmap()
    pts, cx = [], x
    for ch in s:
        code = 0x34 if ch == "\x01" else cm.get(ch, 0)      # \x01 = the ROM's Lv ligature
        ox, oy = (code % 16) * 16, (code // 16) * 16
        w = widths[code]
        for gy in range(16):
            for gx in range(min(w, 16)):
                v = px[ox + gx, oy + gy]
                if v == 1:
                    pts.append((cx + gx, y + gy, 1))
                elif v == 2 and shadow is not None and outline is None:
                    pts.append((cx + gx, y + gy, 2))
        cx += w
    if outline is not None:
        fgs = {(a, b) for a, b, k in pts if k == 1}
        for a, b in fgs:
            for dx in (-1, 0, 1):
                for dy in (-1, 0, 1):
                    if (a + dx, b + dy) not in fgs:
                        lay.set(a + dx, b + dy, outline)
    for a, b, k in pts:
        lay.set(a, b, fg if k == 1 else shadow)
    return cx


def twidth(s, font="small"):
    _, widths = _font(font)
    return sum(widths[0x34] if ch == "\x01" else widths[_charmap().get(ch, 0)] for ch in s)


def mini(lay, x, y, s, col):
    for ch in s:
        for r, row in enumerate(MINI[ch]):
            for k, v in enumerate(row):
                if v == "X":
                    lay.set(x + k, y + r, col)
        x += len(MINI[ch][0]) + 1
    return x


def mini_w(s):
    return sum(len(MINI[ch][0]) + 1 for ch in s) - 1


def stamp(lay, x, y, rows, col):
    for r, row in enumerate(rows):
        for k, v in enumerate(row):
            if v == "X":
                lay.set(x + k, y + r, col)


# ================================================================== shapes
def poly_mask(x0, x1, y0, y1, left=0, right=0, left_dir="/", right_dir="\\"):
    """Rows y0..y1 between x0..x1 whose ends are slanted by `left` / `right` px over the
    height. '/' = the end leans right as it goes up, '\\' = leans left as it goes up,
    '<' / '>' = a point at the middle row."""
    m = set()
    h = y1 - y0
    for y in range(y0, y1 + 1):
        r = y - y0
        a, b = x0, x1
        if left:
            t = {"/": left * (h - r) / max(h, 1), "\\": left * r / max(h, 1),
                 "<": left * abs(2 * r - h) / max(h, 1)}[left_dir]
            a = x0 + int(round(t))
        if right:
            t = {"\\": right * (h - r) / max(h, 1), "/": right * r / max(h, 1),
                 ">": right * abs(2 * r - h) / max(h, 1)}[right_dir]
            b = x1 - int(round(t))
        for x in range(a, b + 1):
            m.add((x, y))
    return m


def fill(lay, mask, face, outline=INK, light=None, shade=None, open_edges=()):
    """Gen 3 shading for a mask: ink edge, light inner top/left, shade inner bottom/right.
    open_edges: 'l' / 'r' = that side runs off-screen (no outline)."""
    def is_edge(x, y):
        for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            if (x + dx, y + dy) not in mask:
                if dx == -1 and "l" in open_edges and x <= 0:
                    continue
                if dx == 1 and "r" in open_edges and x >= W - 1:
                    continue
                return True
        return False
    edge = {p for p in mask if is_edge(*p)}
    for (x, y) in mask:
        col = face
        if (x, y) in edge:
            col = outline
        elif light and ((x, y - 1) in edge or (x - 1, y) in edge):
            col = light
        elif shade and ((x, y + 1) in edge or (x + 1, y) in edge):
            col = shade
        lay.set(x, y, col)
    return edge




def edge_of(mask, open_edges=""):
    out = set()
    for (x, y) in mask:
        for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            if (x + dx, y + dy) not in mask:
                if dx == -1 and "l" in open_edges and x <= 0:
                    continue
                if dx == 1 and "r" in open_edges and x >= W - 1:
                    continue
                out.add((x, y))
                break
    return out


# ================================================================== spacing rules + checker
# Owner (2026-12-26): text and graphics never touch a container's border, and sit centred
# vertically in their container. Every placement below is computed from the measured glyph
# boxes, then checked from the pixels actually drawn.
#
# Vertical boxes of the ROM fonts (rows from the text origin, shadow / outline included):
FONT_BOX = {  # caps (what we centre on), lowest row incl. descenders
    ("small", False): (4, 11, 12), ("small", True): (3, 12, 13),
    ("normal", False): (3, 12, 14), ("normal", True): (2, 13, 15),
    ("narrow", False): (3, 12, 14),
}
DIGIT_BOX = {("small", False): (3, 11), ("normal", False): (2, 12)}
CHECKS = []
N8 = [(dx, dy) for dx in (-1, 0, 1) for dy in (-1, 0, 1) if dx or dy]


class grab:
    """with grab() as pts: ...draw...  -> pts = pixels drawn inside the block."""

    def __enter__(self):
        CAPTURE.append(set())
        return CAPTURE[-1]

    def __exit__(self, *a):
        pts = CAPTURE.pop()
        if CAPTURE:
            CAPTURE[-1].update(pts)


def chk(name, mask, pts, box=None, open_edges="", centre=True):
    """box = (top, bottom) rows to centre (defaults to the drawn pixels). Fails if any drawn
    pixel is outside the container's interior or 8-touches its outline, or if the gaps
    above and below differ by more than 1."""
    if not pts:
        return
    edge = edge_of(mask, open_edges)
    inner = mask - edge
    bad = [p for p in pts if p not in inner or any((p[0] + dx, p[1] + dy) in edge for dx, dy in N8)]
    xs = sorted(p[0] for p in pts)
    cx = (xs[0] + xs[-1]) // 2
    col = [y for (x, y) in inner if x == cx]
    it, ib = min(col), max(col)
    et, eb = box if box else (min(p[1] for p in pts), max(p[1] for p in pts))
    top, bot = et - it, ib - eb
    ok = not bad and (not centre or abs(top - bot) <= 1)
    CHECKS.append(dict(name=name, ok=ok, touching=len(bad), gap_top=top, gap_bottom=bot,
                       centred=not centre or abs(top - bot) <= 1))


def apart(name, *sets):
    """Elements sharing a container must not touch each other (8-neighbour, 1 px clear)."""
    sets = [x for x in sets if x]
    bad = 0
    for i in range(len(sets)):
        for j in range(i + 1, len(sets)):
            b = sets[j]
            bad += sum(1 for (x, y) in sets[i] if any((x + dx, y + dy) in b for dx, dy in N8 + [(0, 0)]))
    CHECKS.append(dict(name=name + " (apart)", ok=bad == 0, touching=bad, gap_top=None, gap_bottom=None, centred=True))


def centre_y(inner_top, inner_bot, box_top, box_bot):
    """Origin y that centres rows box_top..box_bot (relative) in inner_top..inner_bot."""
    h = box_bot - box_top + 1
    return inner_top + (inner_bot - inner_top + 1 - h) // 2 - box_top


def caps_y(inner_top, inner_bot, font="small", outline=False):
    t, b, _ = FONT_BOX[(font, outline)]
    return centre_y(inner_top, inner_bot, t, b)


def digits_y(inner_top, inner_bot, font="small"):
    t, b = DIGIT_BOX[(font, False)]
    return centre_y(inner_top, inner_bot, t, b)


def caps_rows(y, font="small", outline=False):
    t, b, _ = FONT_BOX[(font, outline)]
    return (y + t, y + b)


def interior_rows(mask, x, open_edges=""):
    inner = mask - edge_of(mask, open_edges)
    col = [yy for (xx, yy) in inner if xx == x]
    return min(col), max(col)


# ================================================================== HP pieces
def hp_level(hp, maxhp, pixels=48):
    px = 0 if hp <= 0 else max(1, hp * pixels // maxhp)
    return ("g" if px * 48 > 24 * pixels else "y" if px * 48 > 9 * pixels else "r"), px   # vanilla 50% / 20%


BAR_H, TAG_H, PILL_H, CHIP = 5, 7, 9, 10


def hp_bar(lay, x, y, mon, w=48):
    """Vanilla 48 px bar, 5 rows incl. ink (outer width w + 2)."""
    lay.rect(x, y, x + w + 1, y + 4, INK)
    lay.rect(x + 1, y + 1, x + w, y + 3, TROUGH)
    lay.hline(x + 1, x + w, y + 1, TROUGH_HI)
    lvl, _ = hp_level(mon.hp, mon.maxhp)          # colour from the 48-px scale (GetHPBarLevel)
    _, n = hp_level(mon.hp, mon.maxhp, w)
    if n:
        lay.rect(x + 1, y + 1, x + n, y + 3, HP[lvl][1])
        lay.hline(x + 1, x + n, y + 1, HP[lvl][0])


def tag_w(status=None, style="gold"):
    return mini_w(CODE[status]) + 4 if status and style == "status" else 11


def hp_tag(lay, xr, y, status=None, style="gold"):
    """7-row tag ending at column xr: face rows 0-5, darker row 6, 5-row caps at rows 1-5
    (1 px clear above and below, 2 px each side). S3: a status turns it into the status tag."""
    if status and style == "status":
        face, dark = STATUS[status]
        s, fg = CODE[status], WHITE
    else:
        face, dark, s, fg = GOLD, GOLD_DARK, "HP", INK
    w = tag_w(status, style)
    x = xr - w + 1
    lay.rect(x, y, xr, y + 5, face)
    lay.hline(x, xr, y + 6, dark)
    mini(lay, x + 2, y + 1, s, fg)
    return x


def pill_w(status):
    return mini_w(CODE[status]) + 6


def status_pill(lay, x, y, status):
    """S1: 9-row pill, ink rim, status face, white caps at rows 2-6 (1 px clear inside)."""
    face, dark = STATUS[status]
    s = CODE[status]
    w = pill_w(status)
    lay.hline(x + 1, x + w - 2, y, INK)
    lay.hline(x + 1, x + w - 2, y + 8, INK)
    for yy in range(1, 8):
        lay.set(x, y + yy, INK)
        lay.set(x + w - 1, y + yy, INK)
        lay.hline(x + 1, x + w - 2, y + yy, face)
    lay.hline(x + 1, x + w - 2, y + 7, dark)
    mini(lay, x + 3, y + 2, s, WHITE)
    return w


def status_chip(lay, x, y, status):
    """S2: 10x10 round chip, 6x6 white pictogram with 1 px clear inside the face."""
    face, dark = STATUS[status]
    for yy in range(10):
        ins = {0: 2, 1: 1, 8: 1, 9: 2}.get(yy, 0)
        lay.hline(x + ins, x + 9 - ins, y + yy, INK)
    for yy in range(1, 9):
        ins = {1: 2, 2: 1, 7: 1, 8: 2}.get(yy, 1)
        lay.hline(x + ins, x + 9 - ins, y + yy, face)
    lay.hline(x + 3, x + 6, y + 8, dark)
    stamp(lay, x + 2, y + 2, PICTO6[status], WHITE)


def name_text(lay, x, y, mon, dark_bg, outline=None):
    if dark_bg:
        return text(lay, x, y, mon.name, NAME_DARK_BG[mon.gender], None if outline else INK, outline=outline)
    fg, sh = NAME_LIGHT_BG[mon.gender]
    return text(lay, x, y, mon.name, fg, sh)


def lv_str(mon):
    return "\x01" + str(mon.lv)


def caught(lay, x, y):
    rows = ["..III..", ".IRRRI.", "IRRRRRI", "IIIWIII", "IWWWWWI", ".IWWWI.", "..III.."]
    m = {"I": INK, "R": c(184, 48, 72), "W": WHITE}
    for r, row in enumerate(rows):
        for k, v in enumerate(row):
            if v in m:
                lay.set(x + k, y + r, m[v])


def exp_bar(lay, x0, y, mon):
    """Own 4-row ink-framed EXP bar (fill is the bar's own content)."""
    lay.rect(x0, y, W - 1, y + 3, INK)
    lay.rect(x0 + 1, y + 1, W - 1, y + 2, NAVY_DARK)
    n = int((W - 2 - x0) * mon.exp)
    lay.hline(x0 + 1, x0 + n, y + 1, EXP1)
    lay.hline(x0 + 1, x0 + n, y + 2, EXP2)


def strip_contents(box, bar, stl, mask, y, xr, mon, st, status_style, open_edges, who):
    """HP tag + bar centred in an 11-row strip (9 interior rows): tag rows 2-8, bar rows 3-7.
    The bar ends at xr."""
    bar_x = xr - 49
    with grab() as pb:
        hp_bar(bar, bar_x, y + 3, mon)
    chk(who + ": HP bar in strip", mask, pb, open_edges=open_edges)
    with grab() as pt:
        hp_tag(stl if st and status_style == "S3" else bar, bar_x - 3, y + 2, st,
               "status" if status_style == "S3" else "gold")
    chk(who + ": HP tag in strip", mask, pt, open_edges=open_edges)
    apart(who + ": tag / bar", pt, pb)


def float_row(txt, stl, x, y, mon, st, status_style, lv_xr, dark_bg, outline, who, mask=None, open_edges=""):
    """Name + optional S1 pill + Lv (+ caught ball) on one row with origin y; centred on the
    caps box. If mask is given they must sit inside it."""
    ct, cb = caps_rows(y, "small", bool(outline))
    with grab() as pn:
        end = name_text(txt, x, y, mon, dark_bg, outline=outline)
    with grab() as pl:
        lvx = lv_xr - twidth(lv_str(mon)) - (1 if outline else 0)
        if dark_bg:
            text(txt, lvx, y, lv_str(mon), GOLD, None if outline else INK, outline=outline)
        else:
            text(txt, lvx, y, lv_str(mon), INK, SHADE)
    pp = set()
    if st and status_style == "S1":
        py = (ct + cb + 1) // 2 - PILL_H // 2
        with grab() as pp:
            status_pill(stl, end + 3, py, st)
    pc = set()
    if mon.caught:
        with grab() as pc:
            caught(txt, lvx - 10, (ct + cb + 1) // 2 - 3)
    apart(who + ": name / pill / Lv / ball", pn, pl, pp, pc)
    if mask is not None:
        chk(who + ": name", mask, pn, (ct, cb), open_edges)
        chk(who + ": Lv", mask, pl, (ct, cb), open_edges)
        if pp:
            chk(who + ": status pill", mask, pp, open_edges=open_edges)
        if pc:
            chk(who + ": caught ball", mask, pc, open_edges=open_edges)
    return end, lvx


def chip_beyond(stl, mask, side, y_mid, st, who):
    """S2: chip just past the strip's pointed end, 2 px clear, centred on the strip."""
    xs = [p[0] for p in mask if abs(p[1] - y_mid) <= 0]
    x = (max(xs) + 3) if side == "opp" else (min(xs) - 3 - CHIP)
    status_chip(stl, x, y_mid - CHIP // 2 + 1 if CHIP % 2 == 0 else y_mid - CHIP // 2, st)


# ================================================================== V1 Strip
def v1(mon, side, status_style):
    """Name + Lv float over the scene (ink outline); white 11-row strip with HP tag + bar;
    the player's big numbers on a 15-row navy band; EXP on its own bar under that."""
    box, txt, bar, stl = L(), L(), L(), L()
    st = mon.status or ("fnt" if mon.hp <= 0 else None)
    if side == "opp":
        ny = 9                                   # name origin: outline rows 12..22
        sy = ny + FONT_BOX[("small", True)][2] + 2          # strip top ink, 1 row clear of the descenders
        x1 = 132
        strip = poly_mask(-1, x1, sy, sy + 10, right=8, right_dir=">")
        fill(box, strip, WHITE, INK, None, PANEL, open_edges="l")
        for p in poly_mask(-1, x1 - 10, sy + 11, sy + 12, right=2, right_dir="\\"):
            box.set(*p, NAVY)
        float_row(txt, stl, 6, ny, mon, st, status_style, x1 - 14, True, INK, "V1 opp")
        strip_contents(box, bar, stl, strip, sy, x1 - 12, mon, st, status_style, "l", "V1 opp")
        if st and status_style == "S2":
            chip_beyond(stl, strip, "opp", sy + 5, st, "V1 opp")
    else:
        ny = 64
        sy = ny + FONT_BOX[("small", True)][2] + 2
        x0 = 110
        strip = poly_mask(x0, W, sy, sy + 10, left=8, left_dir="<")
        fill(box, strip, WHITE, INK, None, PANEL, open_edges="r")
        band = poly_mask(x0 + 22, W, sy + 11, sy + 25, left=12, left_dir="\\")
        fill(box, band, NAVY, INK, NAVY_LIGHT, NAVY_DARK, open_edges="r")
        float_row(txt, stl, x0 + 16, ny, mon, st, status_style, W - 6, True, INK, "V1 plr")
        strip_contents(box, bar, stl, strip, sy, W - 8, mon, st, status_style, "r", "V1 plr")
        s = "%d/%d" % (mon.hp, mon.maxhp)
        it, ib = interior_rows(band, W - 20, "r")
        with grab() as pn:
            text(txt, W - 9 - twidth(s, "normal"), digits_y(it, ib, "normal"), s, WHITE, INK, font="normal")
        chk("V1 plr: HP numbers in band", band, pn, open_edges="r")
        exp_bar(bar, x0 + 36, sy + 27, mon)
        if st and status_style == "S2":
            chip_beyond(stl, strip, "plr", sy + 5, st, "V1 plr")
    return [box, txt, bar, stl]


# ================================================================== V2 Plate
def v2(mon, side, status_style):
    """Name + Lv on a 14-row navy plate docked on the 11-row strip; the player's numbers on a
    13-row navy lip under the strip, EXP on its own bar."""
    box, txt, bar, stl = L(), L(), L(), L()
    st = mon.status or ("fnt" if mon.hp <= 0 else None)
    if side == "opp":
        top, x1 = 11, 132
        plate = poly_mask(-1, x1 - 18, top, top + 13, right=7, right_dir="/")
        fill(box, plate, NAVY, INK, NAVY_LIGHT, NAVY_DARK, open_edges="l")
        sy = top + 14
        strip = poly_mask(-1, x1, sy, sy + 10, right=8, right_dir=">")
        fill(box, strip, WHITE, INK, None, PANEL, open_edges="l")
        it, ib = interior_rows(plate, 40, "l")
        float_row(txt, stl, 6, caps_y(it, ib), mon, st, status_style, x1 - 30, True, None, "V2 opp", plate, "l")
        strip_contents(box, bar, stl, strip, sy, x1 - 12, mon, st, status_style, "l", "V2 opp")
        if st and status_style == "S2":
            chip_beyond(stl, strip, "opp", sy + 5, st, "V2 opp")
    else:
        x0 = 110
        top = 111 - 4 - 1 - 13 - 11 - 14 + 1
        plate = poly_mask(x0 + 16, W, top, top + 13, left=7, left_dir="\\")
        fill(box, plate, NAVY, INK, NAVY_LIGHT, NAVY_DARK, open_edges="r")
        sy = top + 14
        strip = poly_mask(x0, W, sy, sy + 10, left=8, left_dir="<")
        fill(box, strip, WHITE, INK, None, PANEL, open_edges="r")
        it, ib = interior_rows(plate, 200, "r")
        float_row(txt, stl, x0 + 28, caps_y(it, ib), mon, st, status_style, W - 6, True, None, "V2 plr", plate, "r")
        strip_contents(box, bar, stl, strip, sy, W - 8, mon, st, status_style, "r", "V2 plr")
        lip = poly_mask(x0 + 44, W, sy + 11, sy + 23, left=7, left_dir="\\")
        fill(box, lip, NAVY, INK, NAVY_LIGHT, NAVY_DARK, open_edges="r")
        s = "%d/%d" % (mon.hp, mon.maxhp)
        it, ib = interior_rows(lip, 220, "r")
        with grab() as pn:
            text(txt, W - 8 - twidth(s), digits_y(it, ib), s, WHITE, INK)
        chk("V2 plr: HP numbers in lip", lip, pn, open_edges="r")
        exp_bar(bar, x0 + 56, sy + 25, mon)
        if st and status_style == "S2":
            chip_beyond(stl, strip, "plr", sy + 5, st, "V2 plr")
    return [box, txt, bar, stl]


# ================================================================== V3 Two-tier
def v3(mon, side, status_style):
    """One pointed 26-row strip: white tier (12 interior rows, today's exact name colours)
    over a navy rail (11 interior rows: HP tag + bar, the player's numbers)."""
    box, txt, bar, stl = L(), L(), L(), L()
    st = mon.status or ("fnt" if mon.hp <= 0 else None)
    if side == "opp":
        top, x1 = 11, 134
        whole = poly_mask(-1, x1, top, top + 25, right=11, right_dir=">")
        oe = "l"
    else:
        top, x0 = 111 - 4 - 1 - 26 + 1, 106
        whole = poly_mask(x0, W, top, top + 25, left=11, left_dir="<")
        oe = "r"
    upper = {p for p in whole if p[1] <= top + 13}
    lower = {p for p in whole if p[1] >= top + 13}
    fill(box, upper, WHITE, INK, None, PANEL, open_edges=oe)
    fill(box, lower, NAVY, INK, NAVY_LIGHT, NAVY_DARK, open_edges=oe)
    for (x, y) in whole:
        if y == top + 13:
            box.set(x, y, INK)                    # shared seam
    ny = caps_y(top + 1, top + 12)
    if side == "opp":
        float_row(txt, stl, 6, ny, mon, st, status_style, x1 - 18, False, None, "V3 opp", upper, oe)
        xr = x1 - 16
    else:
        float_row(txt, stl, x0 + 18, ny, mon, st, status_style, W - 6, False, None, "V3 plr", upper, oe)
        xr = W - 8
    bar_x = xr - 49
    with grab() as pb:
        hp_bar(bar, bar_x, centre_y(top + 14, top + 24, 0, BAR_H - 1), mon)
    chk("V3 %s: HP bar in rail" % side, lower, pb, open_edges=oe)
    with grab() as pt:
        hp_tag(stl if st and status_style == "S3" else bar, bar_x - 3, centre_y(top + 14, top + 24, 0, TAG_H - 1),
               st, "status" if status_style == "S3" else "gold")
    chk("V3 %s: HP tag in rail" % side, lower, pt, open_edges=oe)
    if side == "plr":
        s = "%d/%d" % (mon.hp, mon.maxhp)
        tx = bar_x - 3 - tag_w(st, "status" if status_style == "S3" else "gold") - 4 - twidth(s)
        with grab() as pn:
            text(txt, tx, digits_y(top + 14, top + 24), s, WHITE, INK)
        chk("V3 plr: HP numbers in rail", lower, pn, open_edges=oe)
        apart("V3 plr: numbers / tag / bar", pn, pt, pb)
        exp_bar(bar, x0 + 26, top + 27, mon)
    if st and status_style == "S2":
        chip_beyond(stl, whole, side, top + 12, st, "V3 " + side)
    return [box, txt, bar, stl]



# ================================================================== V4 Rounded (V2's layout, round caps)
def round_mask(x0, x1, y0, y1, left=False, right=False):
    """Rows y0..y1 between x0..x1; a rounded end is a half-disc of the full height
    (pixel circle, chunky Gen 3 corners)."""
    import math
    h = y1 - y0 + 1
    r = h / 2
    m = set()
    for y in range(y0, y1 + 1):
        dy = (y + 0.5) - (y0 + r)
        ins = int(round(r - math.sqrt(max(0.0, r * r - dy * dy))))
        a = x0 + ins if left else x0
        b = x1 - ins if right else x1
        for x in range(a, b + 1):
            m.add((x, y))
    return m


def v4(mon, side, status_style):
    """V2's layout with rounded caps: name + Lv on a 14-row navy plate, the 11-row white strip
    under it, the player's numbers on a 13-row navy lip; every inner end is a half-disc."""
    box, txt, bar, stl = L(), L(), L(), L()
    st = mon.status or ("fnt" if mon.hp <= 0 else None)
    if side == "opp":
        top, x1 = 11, 130
        plate = round_mask(-1, x1 - 16, top, top + 13, right=True)
        fill(box, plate, NAVY, INK, NAVY_LIGHT, NAVY_DARK, open_edges="l")
        sy = top + 14
        strip = round_mask(-1, x1, sy, sy + 10, right=True)
        fill(box, strip, WHITE, INK, None, PANEL, open_edges="l")
        it, ib = interior_rows(plate, 40, "l")
        float_row(txt, stl, 6, caps_y(it, ib), mon, st, status_style, x1 - 26, True, None, "V4 opp", plate, "l")
        strip_contents(box, bar, stl, strip, sy, x1 - 8, mon, st, status_style, "l", "V4 opp")
        if st and status_style == "S2":
            chip_beyond(stl, strip, "opp", sy + 5, st, "V4 opp")
    else:
        x0 = 110
        top = 111 - 4 - 1 - 13 - 11 - 14 + 1
        plate = round_mask(x0 + 14, W, top, top + 13, left=True)
        fill(box, plate, NAVY, INK, NAVY_LIGHT, NAVY_DARK, open_edges="r")
        sy = top + 14
        strip = round_mask(x0, W, sy, sy + 10, left=True)
        fill(box, strip, WHITE, INK, None, PANEL, open_edges="r")
        it, ib = interior_rows(plate, 200, "r")
        float_row(txt, stl, x0 + 26, caps_y(it, ib), mon, st, status_style, W - 6, True, None, "V4 plr", plate, "r")
        strip_contents(box, bar, stl, strip, sy, W - 8, mon, st, status_style, "r", "V4 plr")
        lip = round_mask(x0 + 44, W, sy + 11, sy + 23, left=True)
        fill(box, lip, NAVY, INK, NAVY_LIGHT, NAVY_DARK, open_edges="r")
        s = "%d/%d" % (mon.hp, mon.maxhp)
        it, ib = interior_rows(lip, 220, "r")
        with grab() as pn:
            text(txt, W - 8 - twidth(s), digits_y(it, ib), s, WHITE, INK)
        chk("V4 plr: HP numbers in lip", lip, pn, open_edges="r")
        exp_bar(bar, x0 + 56, sy + 25, mon)
        if st and status_style == "S2":
            chip_beyond(stl, strip, "plr", sy + 5, st, "V4 plr")
    return [box, txt, bar, stl]


LOOKS = {"V1": v1, "V2": v2, "V3": v3, "V4": v4}


# ================================================================== tray + menus
TRAY_IN = TRAY + 3          # first row under the gold rule


def tray(lay):
    """Navy tray with a gold rule along the top, matching the strips' navy."""
    lay.rect(0, TRAY, W - 1, H - 1, NAVY_DARK)
    lay.hline(0, W - 1, TRAY, INK)
    lay.hline(0, W - 1, TRAY + 1, GOLD)
    lay.hline(0, W - 1, TRAY + 2, GOLD_DARK)
    for y in range(TRAY + 6, H, 4):                 # faint dot weave
        for x in range((y // 4) % 2 * 2, W, 4):
            lay.set(x, y, NAVY)


def msg_box(lay, x0, x1, y0, y1, lines, who="message"):
    """White box; the lines (normal font, 16 px pitch) are centred as a group."""
    m = poly_mask(x0, x1, y0, y1)
    fill(lay, m, WHITE, INK, WHITE, PANEL)
    t, b, d = FONT_BOX[("normal", False)]
    n = len(lines)
    it, ib = y0 + 1, y1 - 1
    y = centre_y(it, ib, t, (n - 1) * 16 + d)
    with grab() as pts:
        for i, line in enumerate(lines):
            text(lay, x0 + 8, y + i * 16, line, INK, SHADE, font="normal")
    chk(who + " text", m, pts, (y + t, y + (n - 1) * 16 + d))
    return m


def button(lay, x0, y0, x1, y1, colour, label, selected, chamfer=5, font="normal", who="button"):
    """Chamfered button. Unselected: navy face, coloured rim + coloured label.
    Selected: colour face with its bevel, gold rim, white label. Label centred on its caps."""
    lt, face, dk = BTN[colour]
    if ROUND_UI:
        m = round_mask(x0, x1, y0, y1, left=True, right=True)
    else:
        m = poly_mask(x0, x1, y0, y1, left=chamfer, right=chamfer, left_dir="<", right_dir=">")
    nb = ((1, 0), (-1, 0), (0, 1), (0, -1))
    edge = {p for p in m if any((p[0] + dx, p[1] + dy) not in m for dx, dy in nb)}
    rim = {p for p in m - edge if any((p[0] + dx, p[1] + dy) in edge for dx, dy in nb)}
    if selected:
        fill(lay, m - edge - rim, face, face, lt, dk)
        rc, ec = GOLD, GOLD_DARK
    else:
        fill(lay, m - edge - rim, NAVY, NAVY, NAVY_LIGHT, NAVY_DARK)
        rc, ec = dk, INK
    for p in rim:
        lay.set(*p, rc)
    for p in edge:
        lay.set(*p, ec)
    inner = m - edge - rim
    tw = twidth(label, font) + 2
    ys = [p[1] for p in inner]
    y = caps_y(min(ys), max(ys), font, True)
    with grab() as pts:
        text(lay, (x0 + x1 + 1) // 2 - tw // 2 + 1, y, label, WHITE if selected else lt, outline=INK, font=font)
    rim_mask = m - edge          # the label must clear the rim too
    chk(who, rim_mask, pts, caps_rows(y, font, True))


ACT_ROWS = (TRAY_IN + 1, TRAY_IN + 21, TRAY_IN + 23, H - 2)     # 116..136, 138..158


def action_A(lay, cursor, player):
    """BW2 row: FIGHT across the top, BAG / RUN / POKéMON in a row underneath."""
    msg_box(lay, 2, 113, ACT_ROWS[0], ACT_ROWS[3], ["What will", "%s do?" % player.name], "action prompt")
    button(lay, 118, ACT_ROWS[0], 237, ACT_ROWS[1], "red", "FIGHT", cursor == 0, who="A FIGHT")
    row = [(118, 151, "BAG", "yellow", 1), (153, 186, "RUN", "blue", 3), (188, 237, "POKéMON", "green", 2)]
    for a, b, lab, col, idx in row:
        button(lay, a, ACT_ROWS[2], b, ACT_ROWS[3], col, lab, cursor == idx, chamfer=4, font="small", who="A " + lab)


def action_B(lay, cursor, player):
    """2x2 chamfered buttons, FIGHT top-left."""
    msg_box(lay, 2, 113, ACT_ROWS[0], ACT_ROWS[3], ["What will", "%s do?" % player.name], "action prompt")
    cells = [(118, 176, 0), (178, 237, 0), (118, 176, 1), (178, 237, 1)]
    for i, (lab, col) in enumerate((("FIGHT", "red"), ("BAG", "yellow"), ("POKéMON", "green"), ("RUN", "blue"))):
        x0, x1, r = cells[i]
        y0, y1 = ACT_ROWS[r * 2], ACT_ROWS[r * 2 + 1]
        button(lay, x0, y0, x1, y1, col, lab, cursor == i, who="B " + lab)


MOVE_H = 22


def pp_colour(pp, maxpp):
    if pp == 0:
        return c(232, 24, 0)
    if pp <= maxpp // 4:
        return c(248, 128, 0)
    if pp <= maxpp // 2:
        return c(200, 152, 0)
    return INK


MOVE_FACE, MOVE_SH = c(208, 224, 248), c(160, 184, 232)   # picked up (as the party's moving slot)


def new_w():
    return mini_w("NEW") + 4


def new_tag(lay, xr, y):
    """The learn screen's NEW tag: hp_tag's 7-row gold tag, ending at column xr."""
    x = xr - new_w() + 1
    lay.rect(x, y, xr, y + 5, GOLD)
    lay.hline(x, xr, y + 6, GOLD_DARK)
    mini(lay, x + 2, y + 1, "NEW", INK)
    return x


def move_strip(lay, x0, x1, y0, move, selected, who="move", new=False):
    """22-row strip (20 interior rows). Navy cap with the Gen 3 type icon, centred; name (small)
    over PP (small, right) as a group centred in the white face, 1 px clear of every edge."""
    name, typ, pp, maxpp = move
    y1 = y0 + MOVE_H - 1
    if ROUND_UI:
        m = round_mask(x0, x1, y0, y1, left=True, right=True)
    else:
        m = poly_mask(x0, x1, y0, y1, left=5, right=5, left_dir="<", right_dir=">")
    moving = selected == "moving"
    if moving:
        face, sh, ink, light, tsh = MOVE_FACE, MOVE_SH, INK, MOVE_FACE, MOVE_SH
        selected = False
    else:
        face, sh, ink = (GOLD_LIGHT, GOLD, GOLD_DARK) if selected else (WHITE, PANEL, INK)
        light, tsh = (WHITE if not selected else GOLD_LIGHT), (SHADE if not selected else GOLD)
    fill(lay, m, face, ink, light, sh)
    seam = x0 + 41
    cap = {p for p in m if p[0] <= seam}
    fill(lay, cap, NAVY, ink, NAVY_LIGHT, NAVY_DARK)
    icon = K.type_icon(typ)
    bx0, by0, bx1, by1 = icon.getbbox()
    ix = (x0 + 1 + seam) // 2 - (bx1 - bx0) // 2 + 2 - bx0
    iy = centre_y(y0 + 1, y1 - 1, by0, by1 - 1)
    lay.im.alpha_composite(icon, (ix, iy))
    ip = {(ix + x, iy + y) for x in range(bx0, bx1) for y in range(by0, by1)}
    chk(who + ": type icon in cap", cap, ip)
    face_m = {p for p in m if p[0] >= seam}
    t, b, d = FONT_BOX[("small", False)]
    dt, db = DIGIT_BOX[("small", False)]
    # group: name caps (8) + descender row, then PP digits (9) starting 1 row below the descender
    gh = (d - t + 1) + (db - dt + 1)
    gy = centre_y(y0 + 1, y1 - 1, 0, gh - 1)
    ny = gy - t
    py = gy + (d - t + 1) - dt
    fnt = "small" if twidth(name, "small") <= x1 - seam - 12 - (new_w() + 3 if new else 0) else "narrow"
    with grab() as pn:
        text(lay, seam + 4, ny, name, INK, tsh, font=fnt)
    if new:
        ct, cb = caps_rows(ny)
        with grab() as pnew:
            new_tag(lay, x1 - 8, (ct + cb + 1) // 2 - 3)
        chk(who + ": NEW tag", face_m, pnew, (gy, gy + gh - 1))
        apart(who + ": name / NEW", pn, pnew)
    s = "%d/%d" % (pp, maxpp)
    with grab() as ppp:
        mini_lbl = text(lay, x1 - 8 - twidth(s), py, s, pp_colour(pp, maxpp), tsh)
        text(lay, x1 - 8 - twidth(s) - 4 - twidth("PP"), py, "PP", INK_SOFT, None)
    chk(who + ": name + PP", face_m, pn | ppp, (gy, gy + gh - 1))
    apart(who + ": name / PP", pn, ppp)


INK_SOFT = c(112, 112, 136)


def hint_tab(lay, x0, y0, key, label, x1=None, who="hint"):
    """Button hint: 12-row navy chamfered tab, white key disc + label, both centred."""
    kw = max(9, mini_w(key) + 6)              # key box: 9 px for one letter, wider for START / SELECT
    x1 = x1 or x0 + 9 + kw + twidth(label) + 8
    if ROUND_UI:
        m = round_mask(x0, x1, y0, y0 + 11, left=True, right=True)
    else:
        m = poly_mask(x0, x1, y0, y0 + 11, left=4, right=4, left_dir="<", right_dir=">")
    fill(lay, m, NAVY, INK, NAVY_LIGHT, NAVY_DARK)
    it, ib = y0 + 1, y0 + 10
    with grab() as pk:
        dy = centre_y(it, ib, 0, 7)
        lay.rect(x0 + 6, dy, x0 + 5 + kw, dy + 7, WHITE)
        for cx, cy in ((x0 + 6, dy), (x0 + 5 + kw, dy), (x0 + 6, dy + 7), (x0 + 5 + kw, dy + 7)):
            lay.set(cx, cy, NAVY)
        mini(lay, x0 + 6 + (kw - mini_w(key)) // 2, dy + 1, key, INK)
    chk(who + ": key disc", m, pk)
    ty = caps_y(it, ib)
    with grab() as pt:
        text(lay, x0 + 9 + kw, ty, label, WHITE, INK)
    chk(who + ": label", m, pt, caps_rows(ty))
    apart(who + ": key / label", pk, pt)
    return m


def moves_menu(lay, moves, cursor):
    rows = (TRAY_IN, TRAY_IN + MOVE_H + 1)
    cells = [(2, 118, rows[0]), (121, 237, rows[0]), (2, 118, rows[1]), (121, 237, rows[1])]
    for i, mv in enumerate(moves):
        move_strip(lay, *cells[i], mv, cursor == i, who="move %d" % (i + 1))
    m = hint_tab(lay, 1, TRAY - 14, "B", "BACK", who="B BACK")
    hint_tab(lay, max(p[0] for p in m) + 3, TRAY - 14, "L", "INFO", who="L INFO")


# ================================================================== frames
class Mon:
    def __init__(self, species, name, lv, hp, maxhp, gender=None, status=None, exp=0.0, caught=False):
        self.species, self.name, self.lv, self.hp, self.maxhp = species, name, lv, hp, maxhp
        self.gender, self.status, self.exp, self.caught = gender, status, exp, caught

    def but(self, **kw):
        m = Mon(self.species, self.name, self.lv, self.hp, self.maxhp, self.gender, self.status,
                self.exp, self.caught)
        m.__dict__.update(kw)
        return m


PLAYER = Mon("grovyle", "Grovyle", 18, 48, 52, "M", exp=0.62)
ENEMY = Mon("zigzagoon", "Zigzagoon", 7, 22, 24, "F", caught=True)
MOVES = [("Absorb", "grass", 23, 25), ("Quick Attack", "normal", 6, 30),
         ("Pursuit", "dark", 9, 20), ("Fury Cutter", "bug", 20, 20)]


ROUND_UI = False


def frame(look="V1", status="S1", player=PLAYER, enemy=ENEMY, mode="msg", menu="A", cursor=0,
          msg=("What will", "Grovyle do?"), env="tall_grass", stats=None):
    global ROUND_UI
    ROUND_UI = look == "V4"
    out = BX.scene(player.species, enemy.species, env)
    pal_counts = {}
    for side, mon in (("opp", enemy), ("plr", player)):
        layers = LOOKS[look](mon, side, status)
        for lay in layers:
            out.alpha_composite(lay.im)
        pal_counts[side] = {"frame+text": len(layers[0].colours() | layers[1].colours()),
                            "bar": len(layers[2].colours()), "status": len(layers[3].colours())}
    ui = L()
    tray(ui)
    if mode == "msg":
        msg_box(ui, 2, 237, TRAY_IN + 1, H - 2, list(msg), "battle message")
    elif mode == "action":
        (action_A if menu == "A" else action_B)(ui, cursor, player)
    elif mode == "moves":
        moves_menu(ui, MOVES, cursor)
    out.alpha_composite(ui.im)
    if stats is not None:
        stats.update(pal_counts)
    return out.convert("RGB")


def up(im, k=3):
    return im.resize((im.size[0] * k, im.size[1] * k), Image.NEAREST)


def status_sheet(look, style):
    """Every status on both boxes for one look + placement."""
    rows = [("psn", "brn"), ("tox", "frz"), ("par", "frb"), ("slp", None), ("fnt", "par")]
    crops = []
    for so, sp in rows:
        e = ENEMY.but(status=so if so != "fnt" else None, hp=0 if so == "fnt" else 9, caught=so == "psn")
        p = PLAYER.but(status=sp, hp=7 if sp == "brn" else 30, gender="F" if sp == "frz" else "M" if sp else None)
        im = frame(look, style, p, e, mode="none")
        crops.append(im.crop((0, 4, 240, 112)))
    sheet = Image.new("RGB", (240, len(crops) * 110 - 2), (40, 40, 40))
    for i, cimg in enumerate(crops):
        sheet.paste(cimg, (0, i * 110))
    return sheet


def pm(x0, x1, y0, y1, left=0, right=0, left_dir="/", right_dir="\\"):
    """poly_mask, or half-disc ends when the round style (V4) is on."""
    if ROUND_UI:
        return round_mask(x0, x1, y0, y1, left=bool(left), right=bool(right))
    return poly_mask(x0, x1, y0, y1, left, right, left_dir, right_dir)


def rrect(x0, x1, y0, y1, r):
    return {(x0 + x, y0 + y) for (x, y) in BX.round_mask(x1 - x0 + 1, y1 - y0 + 1, r)}


def hchk(name, mask, pts, open_edges=""):
    """Horizontal centring: the gaps left and right of the drawn pixels, on their middle row,
    differ by at most 1."""
    inner = mask - edge_of(mask, open_edges)
    ys = sorted(p[1] for p in pts)
    cy = (ys[0] + ys[-1]) // 2
    row = [x for (x, y) in inner if y == cy]
    l = min(p[0] for p in pts) - min(row)
    r = max(row) - max(p[0] for p in pts)
    CHECKS.append(dict(name=name + " (horizontal)", ok=abs(l - r) <= 1, touching=0, gap_top=l, gap_bottom=r,
                       centred=abs(l - r) <= 1))


TABS = ("INFO", "SKILLS", "MOVES")
TAB_W, TAB_GAP, RAIL_H = 62, 6, 22
CHEVRON = ["...X", "..XX", ".XXX", "XXXX", ".XXX", "..XX", "...X"]


def summary_tabs(ui, page, who="summary tabs", labels=TABS, lone=False):
    """INFO / SKILLS / MOVES selector on a navy rail: three equal tabs, evenly spaced and
    centred on the screen. Unselected = dark navy face with a light label; selected = gold
    face, ink label. Labels centred both ways; page chevrons centred on the tabs in the side
    margins, dimmed where there is no page that way."""
    ui.rect(0, 0, W - 1, RAIL_H - 3, NAVY)
    ui.hline(0, W - 1, RAIL_H - 2, GOLD_DARK)
    ui.hline(0, W - 1, RAIL_H - 1, INK)
    ty0, ty1 = 3, 17
    total = 3 * TAB_W + 2 * TAB_GAP
    x_start = (W - total) // 2
    for i, lab in enumerate(labels):
        if lab is None:
            continue
        x0 = x_start + i * (TAB_W + TAB_GAP)
        x1 = x0 + TAB_W - 1
        sel = i == page
        m = pm(x0, x1, ty0, ty1, left=4, right=4, left_dir="<", right_dir=">")
        if sel:
            fill(ui, m, GOLD, GOLD_DARK, GOLD_LIGHT, GOLD_DARK)
        else:
            fill(ui, m, NAVY_DARK, INK, NAVY, NAVY_DARK)
        y = caps_y(ty0 + 1, ty1 - 1, "normal")
        tw = twidth(lab, "normal")
        with grab() as pt:
            text(ui, (x0 + x1 + 1) // 2 - tw // 2, y, lab, INK if sel else PANEL, SHADE if sel else INK, font="normal")
        chk(who + ": " + lab, m, pt, caps_rows(y, "normal"))
        hchk(who + ": " + lab, m, pt)
    zones = ((0, x_start - 1), (x_start + total, W - 1))
    cy = centre_y(ty0, ty1, 0, len(CHEVRON) - 1)
    for k, (a, b) in enumerate(zones):
        rows = CHEVRON if k == 0 else [r[::-1] for r in CHEVRON]
        live = not lone and ((page > 0) if k == 0 else (page < len(TABS) - 1))
        oe = "l" if k == 0 else "r"                  # the margin runs off the screen on its outer side
        zone = poly_mask(a, b, ty0, ty1)
        lo, hi = (a, b - 1) if k == 0 else (a + 1, b)
        cx = lo + (hi - lo + 1 - len(CHEVRON[0])) // 2
        with grab() as pa:
            stamp(ui, cx, cy, rows, GOLD if live else NAVY_LIGHT)
        chk(who + ": chevron %s" % ("left" if k == 0 else "right"), zone, pa, open_edges=oe)
        hchk(who + ": chevron %s" % ("left" if k == 0 else "right"), zone, pa, open_edges=oe)


def tab_sheet():
    """All three pages' tab bars, pointed (left) and round (right)."""
    global ROUND_UI
    rows = []
    for rnd in (False, True):
        for page in range(3):
            ROUND_UI = rnd
            lay = L(W, RAIL_H)
            summary_tabs(lay, page, "tab sheet %s %d" % ("round" if rnd else "pointed", page))
            im = Image.new("RGBA", (W, RAIL_H), (0, 0, 0, 255))
            im.alpha_composite(lay.im)
            rows.append(im.convert("RGB"))
    ROUND_UI = False
    out = Image.new("RGB", (W * 2 + 6, RAIL_H * 3 + 8), (30, 30, 30))
    for i, im in enumerate(rows):
        out.paste(im, ((i // 3) * (W + 6), (i % 3) * (RAIL_H + 4)))
    return out


# ================================================================== party + summary in the same language
PARTY = [Mon("grovyle", "Grovyle", 18, 52, 52, "M"), Mon("taillow", "Taillow", 12, 29, 35, "F", "psn"),
         Mon("ralts", "Ralts", 10, 24, 29, "F"), Mon("zigzagoon", "Zigzagoon", 9, 5, 31, "M"),
         Mon("poochyena", "Poochyena", 8, 0, 27, "M"), Mon("wingull", "Wingull", 11, 30, 31, "F", "slp")]
ICON_PAL = {"grovyle": 1, "taillow": 2, "ralts": 1, "zigzagoon": 2, "poochyena": 2, "wingull": 0}


def weave(lay, y0=0, y1=H - 1):
    lay.rect(0, y0, W - 1, y1, NAVY_DARK)
    for y in range(y0 + 2, y1 + 1, 4):
        for x in range((y // 4) % 2 * 2, W, 4):
            lay.set(x, y, NAVY)


def place_icon(out, mon, x_left, it, ib, mask, who, open_edges="", centre=True):
    """Party icon placed by its visible pixels: left edge at x_left, centred in rows it..ib."""
    ic = K.mon_icon(mon.species, 0, ICON_PAL[mon.species])
    bx0, by0, bx1, by1 = ic.getbbox()
    x = x_left - bx0
    y = centre_y(it, ib, by0, by1 - 1)
    out.alpha_composite(ic, (x, y))
    a = ic.split()[3].load()
    pts = {(x + i, y + j) for i in range(32) for j in range(32) if a[i, j]}
    chk(who + ": icon", mask, pts, open_edges=open_edges, centre=centre)
    if CAPTURE:
        CAPTURE[-1].update(pts)
    return x + bx1


PARTY_ROW_BAR_W = 38   # narrower than the battle bar so "999/999" clears it (U1c)
HP_WORST = "999/999"


def party_row(out, lay, y0, mon, selected, status_style, i):
    """A party row = the player's battle strip: 26 rows, pointed left end, open on the right,
    icon inside, name / pill / Lv over HP tag / bar / numbers, centred as a group."""
    x0, x1, h = 104, W, 26
    y1 = y0 + h - 1
    m = pm(x0, x1, y0, y1, left=7, left_dir="<")
    face, sh, ink = (GOLD_LIGHT, GOLD, GOLD_DARK) if selected else (WHITE, PANEL, INK)
    fill(lay, m, face, ink, WHITE, sh, open_edges="r")
    who = "party row %d" % i
    st = mon.status or ("fnt" if mon.hp <= 0 else None)
    place_icon(out, mon, x0 + 10, y0 + 1, y1 - 1, m, who, "r")
    t, b, d = FONT_BOX[("small", False)]
    dt, db = DIGIT_BOX[("small", False)]
    top_h = max(PILL_H, d - t + 2)          # pill, or caps + descender with the pill's centre
    gh = top_h + 1 + (db - dt + 1)
    gy = centre_y(y0 + 1, y1 - 1, 0, gh - 1)
    ny = gy + (PILL_H - (b - t + 1)) // 2 + 1 - t       # caps centred on the pill rows
    nx = x0 + 40
    with grab() as pname:
        end = name_text(lay, nx, ny, mon, False)
    with grab() as plv:
        lvx = W - 5 - twidth(lv_str(mon))
        text(lay, lvx, ny, lv_str(mon), INK, SHADE)
    ppill = set()
    if st and status_style == "S1":
        with grab() as ppill:
            status_pill(lay, end + 3, gy, st)
    ry = gy + top_h + 1                     # second row: numbers' digit box starts here
    s = "%d/%d" % (mon.hp, mon.maxhp)
    with grab() as pnum:
        text(lay, W - 5 - twidth(s), ry - dt, s, INK, SHADE)
    bar_x = nx + 13
    with grab() as pbar:
        hp_bar(lay, bar_x, ry + ((db - dt + 1) - BAR_H) // 2, mon, PARTY_ROW_BAR_W)
    # the widest numbers a mon can show must clear the bar too, not just this mon's
    wx = W - 5 - twidth(HP_WORST)
    pworst = {(x, y) for x in range(wx, W - 5) for y in range(ry, ry + db - dt + 1)}
    apart(who + ": bar / widest numbers", pbar, pworst)
    with grab() as ptag:
        hp_tag(lay, bar_x - 3, ry + ((db - dt + 1) - TAG_H) // 2, st, "status" if status_style == "S3" else "gold")
    grp = pname | plv | ppill | pnum | pbar | ptag
    chk(who + ": text group", m, grp, (gy, gy + gh - 1), "r")
    apart(who + ": name / pill / Lv / numbers / bar / tag", pname, plv, ppill, pnum, pbar, ptag)
    if st and status_style == "S2":
        status_chip(lay, x0 - CHIP - 1, (y0 + y1) // 2 - CHIP // 2 + 1, st)


def party_lead(out, lay, mon, selected, status_style):
    """The lead's big slot: an upper zone (icon, name over Lv), the HP row, and the numbers on
    a navy lip inside the slot, stacked and centred as one group."""
    x0, y0, x1, y1 = 2, 18, 98, 76
    m = rrect(x0, x1, y0, y1, 8) if ROUND_UI else poly_mask(x0, x1, y0, y1, right=7, right_dir=">")
    face, sh, ink = (GOLD_LIGHT, GOLD, GOLD_DARK) if selected else (WHITE, PANEL, INK)
    fill(lay, m, face, ink, WHITE, sh)
    who = "party lead"
    st = mon.status or ("fnt" if mon.hp <= 0 else None)
    Z1, G, LIP = 24, 3, 13
    gh = Z1 + G + TAG_H + G + LIP
    g0 = centre_y(y0 + 1, y1 - 1, 0, gh - 1)
    allp = set()
    with grab() as pi:
        place_icon(out, mon, x0 + 5, g0, g0 + Z1 - 1, m, who, centre=False)
    allp |= pi
    t, b, d = FONT_BOX[("small", False)]
    th = 2 * (d - t + 1) + 1
    ty0 = centre_y(g0, g0 + Z1 - 1, 0, th - 1)
    with grab() as g1:
        end = name_text(lay, x0 + 39, ty0 - t, mon, False)
        text(lay, x0 + 39, ty0 + (d - t + 2) - t, lv_str(mon), INK, SHADE)
        if st and status_style == "S1":
            status_pill(lay, end + 3, ty0 - 1, st)
    chk(who + ": name + Lv in its zone", m, g1, centre=False)
    ry = g0 + Z1 + G
    with grab() as g2:
        hp_bar(lay, x0 + 30, ry + 1, mon)
        hp_tag(lay, x0 + 27, ry, st, "status" if status_style == "S3" else "gold")
    chk(who + ": HP row", m, g2, centre=False)
    ly = ry + TAG_H + G
    lip = pm(x0 + 34, x1 - 10, ly, ly + LIP - 1, left=5, left_dir="\\")
    fill(lay, lip, NAVY, INK, NAVY_LIGHT, NAVY_DARK)
    s = "%d/%d" % (mon.hp, mon.maxhp)
    it, ib = interior_rows(lip, x1 - 20)
    with grab() as pn:
        text(lay, x1 - 15 - twidth(s), digits_y(it, ib), s, WHITE, INK)
    chk(who + ": numbers in lip", lip, pn)
    chk(who + ": whole group centred", m, allp | g1 | g2 | lip, (g0, g0 + gh - 1))
    apart(who + ": icon / name / HP row / lip", pi, g1, g2, lip)


def party_screen(cursor=0, status_style="S1", rnd=False):
    global ROUND_UI
    ROUND_UI = rnd
    out = Image.new("RGBA", (W, H), (0, 0, 0, 255))
    bg = L()
    weave(bg)
    out.alpha_composite(bg.im)
    ui = L()
    icons = Image.new("RGBA", (W, H), (0, 0, 0, 0))
    party_lead(icons, ui, PARTY[0], cursor == 0, status_style)
    for i, mon in enumerate(PARTY[1:]):
        party_row(icons, ui, 1 + i * 27, mon, cursor == i + 1, status_style, i + 1)
    mb = msg_box(ui, 2, 174, 137, 158, ["Choose a POKéMON."], "party prompt")
    hint_tab(ui, 180, 142, "B", "CANCEL", 237, who="party CANCEL")
    out.alpha_composite(ui.im)
    out.alpha_composite(icons)
    return out.convert("RGB")


MOVE_INFO = {  # category, power, accuracy, description (two lines)
    "Absorb": ("special", "20", "100", ("An attack that absorbs", "half the damage inflicted.")),
    "Quick Attack": ("physical", "40", "100", ("An extremely fast attack", "that always strikes first.")),
    "Pursuit": ("physical", "40", "100", ("Inflicts bad damage if", "used on a foe switching out.")),
    "Fury Cutter": ("physical", "40", "95", ("An attack that intensifies", "on each successive hit.")),
}
CATEGORIES = ("physical", "special", "status")


def category_tag(cat):
    """The Orchid summary's own 16x16 category tags (graphics/summary_screen/orchid/category_tags.png)."""
    im = Image.open(K.G("summary_screen", "orchid", "category_tags.png")).convert("RGBA")
    i = CATEGORIES.index(cat)
    return im.crop((0, i * 16, 16, i * 16 + 16))


def move_tray(ui, move, x0=2, x1=237, y0=121, y1=158, who="summary"):
    """Move info tray: category tag, POWER / ACC. navy tags with their values, the description."""
    tray_m = rrect(x0, x1, y0, y1, 4) if ROUND_UI else poly_mask(x0, x1, y0, y1)
    fill(ui, tray_m, WHITE, INK, WHITE, PANEL)
    cat, power, acc, desc = MOVE_INFO[move[0]]
    tag = category_tag(cat)
    tx0, ty0_, tx1, ty1 = tag.getbbox()
    cy = centre_y(y0 + 1, y1 - 1, ty0_, ty1 - 1)
    ui.im.alpha_composite(tag, (x0 + 4, cy))
    ta = tag.split()[3].load()
    pcat = {(x0 + 4 + i, cy + j) for i in range(16) for j in range(16) if ta[i, j]}
    chk(who + " category tag in tray", tray_m, pcat)
    lab_y0 = centre_y(y0 + 1, y1 - 1, 0, 13 + 2 + 13 - 1)
    allp, vals, labs = set(), set(), set()
    for k, (lab, val) in enumerate((("POWER", power), ("ACC.", acc))):
        y = lab_y0 + k * 15
        lab_m = pm(x0 + 24, x0 + 66, y, y + 12, right=4, right_dir=">")
        fill(ui, lab_m, NAVY, INK, NAVY_LIGHT, NAVY_DARK)
        allp |= lab_m
        ty = caps_y(y + 1, y + 11)
        with grab() as pt:
            text(ui, x0 + 28, ty, lab, WHITE, INK)
        chk(who + " label " + lab, lab_m, pt, caps_rows(ty))
        with grab() as pv:
            text(ui, x0 + 87 - twidth(val), ty, val, INK, SHADE)
        vals |= pv
        labs |= lab_m
    chk(who + " labels + values in tray", tray_m, allp | vals, (lab_y0, lab_y0 + 27))
    with grab() as pd:
        t, b, d = FONT_BOX[("normal", False)]
        y = centre_y(y0 + 1, y1 - 1, t, 16 + d)
        for k, line in enumerate(desc):
            text(ui, x0 + 93, y + k * 16, line, INK, SHADE, font="normal" if text_width(line, "normal") <= 138 else "narrow")
    chk(who + " description", tray_m, pd, (y + t, y + 16 + d))
    apart(who + " tray", pcat, labs, vals, pd)


def hint_w(key, label):
    return 9 + max(9, mini_w(key) + 6) + twidth(label) + 8


def rail_title(ui, title, scroll=None, who="learn rail"):
    """The learn screen's rail: the question in place of the tabs (normal font, white, centred both ways).
    scroll = list offset (Learn A): up / down marks in the right margin, dim where the list can't go."""
    ui.rect(0, 0, W - 1, RAIL_H - 3, NAVY)
    ui.hline(0, W - 1, RAIL_H - 2, GOLD_DARK)
    ui.hline(0, W - 1, RAIL_H - 1, INK)
    band = poly_mask(0, W - 1, 0, RAIL_H - 3)
    y = caps_y(1, RAIL_H - 4, "normal")
    with grab() as pt:
        text(ui, W // 2 - twidth(title, "normal") // 2, y, title, WHITE, INK, font="normal")
    chk(who + ": title", band, pt, caps_rows(y, "normal"), open_edges="lr")
    if scroll is not None:
        total = 3 * TAB_W + 2 * TAB_GAP
        a = (W + total) // 2
        cx = a + (W - a - 5) // 2
        with grab() as pa:
            tri(ui, cx, 5, True, GOLD if scroll > 0 else NAVY_LIGHT)
            tri(ui, cx, 12, False, GOLD if scroll == 0 else NAVY_LIGHT)
        chk(who + ": scroll marks", band, pa, open_edges="lr")
        apart(who + ": title / marks", pt, pa)


LEARN_MOVE = ("Mega Drain", "grass", 15, 15)
MOVE_INFO["Mega Drain"] = ("special", "40", "100", ("An attack that absorbs", "half the damage inflicted."))


def summary_moves(cursor=1, mon=None, rnd=False, view="select", moving=None, scroll=0, relearn=True):
    """view: 'view' = no cursor (ITEM row and hints, no tray); 'select' = cursor + tray (approved);
    'swap' = moving is the picked-up move, cursor where it goes; 'learnA' = five moves, four shown,
    the list scrolled by `scroll`; 'learnB' = all five shown, move info in the left column."""
    global ROUND_UI
    ROUND_UI = rnd
    mon = mon or PLAYER.but(hp=48)
    who = "summary moves %s" % view
    out = Image.new("RGBA", (W, H), (0, 0, 0, 255))
    ui = L()
    weave(ui)
    learn = view.startswith("learn")
    moves = MOVES + [LEARN_MOVE] if learn else MOVES
    if learn:
        rail_title(ui, "Forget which move?", scroll if view == "learnA" else None, who + " rail")
    else:
        summary_tabs(ui, 2)
    if view == "learnB":
        dais = rrect(4, 100, 23, 86, 6) if ROUND_UI else poly_mask(4, 100, 23, 86, right=6, right_dir="/")
        fill(ui, dais, NAVY, INK, NAVY_LIGHT, NAVY_DARK)
        for y in range(27, 84, 4):
            for x in range(9 + (y // 4) % 2 * 2, 94, 4):
                ui.set(x, y, NAVY_LIGHT)
        pic = K.mon_front(mon.species)
        bx0, by0, bx1, by1 = pic.getbbox()
        pxy = ((5 + 96) // 2 - (bx1 - bx0) // 2 - bx0, centre_y(24, 85, by0, by1 - 1))
    else:
        pic, pxy = summary_left(ui, mon, "summary", item=view == "view")
    if view == "learnB":
        ys = [22 + i * 23 for i in range(5)]
        shown = list(range(5))
    elif view == "learnA":
        ys = [22 + i * 24 for i in range(4)]
        shown = list(range(scroll, scroll + 4))
    else:
        ys = [22 + i * 24 for i in range(4)]
        shown = list(range(4))
    for y, i in zip(ys, shown):
        st = "moving" if i == moving else (cursor == i and view != "view")
        move_strip(ui, 106, 237, y, moves[i], st, who="summary move %d" % (i + 1), new=learn and i == 4)
    if view == "view":
        hint_tab(ui, 2, 143, "A", "INFO", 100, who=who + " hint")
        if relearn:
            w = hint_w("START", "RELEARN")
            hint_tab(ui, 237 - w, 143, "START", "RELEARN", who=who + " relearn hint")
    elif view == "learnB":
        move_info_left(ui, moves[cursor], who)
    else:
        move_tray(ui, moves[cursor])
    out.alpha_composite(ui.im)
    out.alpha_composite(pic, pxy)
    return out.convert("RGB")


def move_info_left(ui, move, who, x0=2, x1=100, y0=89, y1=158):
    """Learn B: the move info stacked in the left column under the dais: category tag beside the
    POWER / ACC. tags, then the description re-broken into three small-font lines."""
    m = rrect(x0, x1, y0, y1, 4) if ROUND_UI else poly_mask(x0, x1, y0, y1, right=6, right_dir="/")
    fill(ui, m, WHITE, INK, WHITE, PANEL)
    cat, power, acc, desc = MOVE_INFO[move[0]]
    tag = category_tag(cat)
    t, b, d = FONT_BOX[("small", False)]
    words, lines, cur = " ".join(desc).split(), [], ""
    for wd in words:
        trial = (cur + " " + wd).strip()
        if twidth(trial) <= x1 - x0 - 15:
            cur = trial
        else:
            lines.append(cur)
            cur = wd
    lines.append(cur)
    dh = (len(lines) - 1) * 10 + (d - t + 1)
    gh = 28 + 4 + dh
    gy = centre_y(y0 + 1, y1 - 1, 0, gh - 1)
    tx0, ty0_, tx1, ty1 = tag.getbbox()
    cy = centre_y(gy, gy + 27, ty0_, ty1 - 1)
    ui.im.alpha_composite(tag, (x0 + 4, cy))
    ta = tag.split()[3].load()
    pcat = {(x0 + 4 + i, cy + j) for i in range(16) for j in range(16) if ta[i, j]}
    grp = (gy, gy + gh - 1)
    chk(who + ": category tag", m, pcat, grp)
    labs, vals = set(), set()
    for k, (lab, val) in enumerate((("POWER", power), ("ACC.", acc))):
        y = gy + k * 15
        lab_m = pm(x0 + 24, x0 + 66, y, y + 12, right=4, right_dir=">")
        fill(ui, lab_m, NAVY, INK, NAVY_LIGHT, NAVY_DARK)
        labs |= lab_m
        ty = caps_y(y + 1, y + 11)
        with grab() as pt:
            text(ui, x0 + 28, ty, lab, WHITE, INK)
        chk(who + ": label " + lab, lab_m, pt, caps_rows(ty))
        with grab() as pv:
            text(ui, x0 + 87 - twidth(val), ty, val, INK, SHADE)
        chk(who + ": " + lab + " value", m, pv, grp)
        vals |= pv
    with grab() as pd:
        for k, line in enumerate(lines):
            text(ui, x0 + 7, gy + 32 - t + k * 10, line, INK, SHADE)
    chk(who + ": description", m, pd, grp)
    apart(who + ": left info", pcat, labs, vals, pd)


# ================================================================== doubles / multi: compact boxes
# Vanilla doubles keep the boxes' content but drop the EXP bar; two boxes stack on each side.
# Every look keeps its own shapes: one name row + one 11-row strip. The player's HP numbers
# sit in a navy cap at the screen end of the strip (V3: in its rail, as in singles).
DBL_OPP_TOPS = (2, 30)
DBL_PLR_TOPS = (54, 83)          # player strips are 13 rows (numbers need 1 px clear); box 2 ends on row 110
DBL_OPP_X1, DBL_PLR_X0 = 128, 112
NUM_CAP = 36


def _cap_shape(look, x0, x1, y0, y1, side, point):
    """A strip/plate shape with the look's inner end: point, slant or half-disc."""
    if look == "V4":
        return round_mask(x0, x1, y0, y1, left=side == "plr", right=side == "opp")
    if side == "opp":
        return poly_mask(x0, x1, y0, y1, right=point[0], right_dir=point[1])
    return poly_mask(x0, x1, y0, y1, left=point[0], left_dir={">": "<", "/": "\\"}.get(point[1], point[1]))


def _numbers_cap(box, txt, strip, sy, mon, who):
    """Navy cap on the player's strip from W - NUM_CAP to the screen edge, with the numbers
    centred in it. Returns the white part's mask (closed by the cap's ink seam)."""
    cx0 = W - NUM_CAP
    cap = {p for p in strip if p[0] >= cx0}
    fill(box, cap, NAVY, INK, NAVY_LIGHT, NAVY_DARK, open_edges="r")
    s = "%d/%d" % (mon.hp, mon.maxhp)
    it, ib = interior_rows(cap, W - 10, "r")
    tw = twidth(s)
    with grab() as pn:
        text(txt, (cx0 + 1 + W - 1 + 1) // 2 - tw // 2, digits_y(it, ib), s, WHITE, INK)
    chk(who + ": numbers in cap", cap, pn, open_edges="r")
    xs = [p[0] for p in pn]
    l, r = min(xs) - (cx0 + 1), (W - 1) - max(xs)
    CHECKS.append(dict(name=who + ": numbers in cap (horizontal)", ok=abs(l - r) <= 1, touching=0,
                       gap_top=l, gap_bottom=r, centred=abs(l - r) <= 1))
    return {p for p in strip if p[0] <= cx0}, cx0


def compact(look, mon, side, top, status_style, who):
    box, txt, bar, stl = L(), L(), L(), L()
    st = mon.status or ("fnt" if mon.hp <= 0 else None)
    opp = side == "opp"
    oe = "l" if opp else "r"
    x_lo, x_hi = (-1, DBL_OPP_X1) if opp else (DBL_PLR_X0, W)
    if look == "V3":
        whole = _cap_shape(look, x_lo, x_hi, top, top + 25, side, (11, ">"))
        upper = {p for p in whole if p[1] <= top + 13}
        lower = {p for p in whole if p[1] >= top + 13}
        fill(box, upper, WHITE, INK, None, PANEL, open_edges=oe)
        fill(box, lower, NAVY, INK, NAVY_LIGHT, NAVY_DARK, open_edges=oe)
        for (x, y) in whole:
            if y == top + 13:
                box.set(x, y, INK)
        ny = caps_y(top + 1, top + 12)
        nx, lv_xr = (6, x_hi - 18) if opp else (x_lo + 18, W - 6)
        float_row(txt, stl, nx, ny, mon, st, status_style, lv_xr, False, None, who, upper, oe)
        xr = x_hi - 16 if opp else W - 8
        bar_x = xr - 49
        with grab() as pb:
            hp_bar(bar, bar_x, centre_y(top + 14, top + 24, 0, BAR_H - 1), mon)
        chk(who + ": HP bar in rail", lower, pb, open_edges=oe)
        with grab() as pt:
            hp_tag(stl if st and status_style == "S3" else bar, bar_x - 3,
                   centre_y(top + 14, top + 24, 0, TAG_H - 1), st, "status" if status_style == "S3" else "gold")
        chk(who + ": HP tag in rail", lower, pt, open_edges=oe)
        pn = set()
        if not opp:
            s = "%d/%d" % (mon.hp, mon.maxhp)
            tx = bar_x - 3 - tag_w(st, "status" if status_style == "S3" else "gold") - 4 - twidth(s)
            with grab() as pn:
                text(txt, tx, digits_y(top + 14, top + 24), s, WHITE, INK)
            chk(who + ": HP numbers in rail", lower, pn, open_edges=oe)
        apart(who + ": numbers / tag / bar", pn, pt, pb)
        if st and status_style == "S2":
            chip_beyond(stl, whole, side, top + 12, st, who)
        return [box, txt, bar, stl]
    if look == "V1":
        ny = top
        sy = ny + FONT_BOX[("small", True)][2] + 2
        strip = _cap_shape(look, x_lo, x_hi, sy, sy + (10 if opp else 12), side, (8, ">"))
        fill(box, strip, WHITE, INK, None, PANEL, open_edges=oe)
        nx, lv_xr = (6, x_hi - 14) if opp else (x_lo + 16, W - 6)
        float_row(txt, stl, nx, ny, mon, st, status_style, lv_xr, True, INK, who)
    else:                                   # V2 plate / V4 rounded plate
        inset = 18 if look == "V2" else 16
        if opp:
            plate = _cap_shape(look, -1, x_hi - inset, top, top + 13, side, (7, "/"))
            nx, lv_xr = 6, x_hi - inset - (12 if look == "V2" else 10)
        else:
            plate = _cap_shape(look, x_lo + inset - 2, W, top, top + 13, side, (7, "/"))
            nx, lv_xr = x_lo + inset + 10, W - 6
        fill(box, plate, NAVY, INK, NAVY_LIGHT, NAVY_DARK, open_edges=oe)
        sy = top + 14
        strip = _cap_shape(look, x_lo, x_hi, sy, sy + (10 if opp else 12), side, (8, ">"))
        fill(box, strip, WHITE, INK, None, PANEL, open_edges=oe)
        it, ib = interior_rows(plate, 40 if opp else 200, oe)
        float_row(txt, stl, nx, caps_y(it, ib), mon, st, status_style, lv_xr, True, None, who, plate, oe)
    if opp:
        strip_contents(box, bar, stl, strip, sy, x_hi - (8 if look == "V4" else 12), mon, st, status_style, oe, who)
    else:
        white, cx0 = _numbers_cap(box, txt, strip, sy, mon, who)
        strip_contents(box, bar, stl, white, sy + 1, cx0 - 4, mon, st, status_style, "", who)
    if st and status_style == "S2":
        chip_beyond(stl, strip, side, sy + (5 if opp else 6), st, who)
    return [box, txt, bar, stl]


DBL_OPP = [Mon("zigzagoon", "Zigzagoon", 7, 22, 24, "F", "psn", caught=True), Mon("poochyena", "Poochyena", 8, 9, 27, "M")]
DBL_PLR = [Mon("grovyle", "Grovyle", 18, 48, 52, "M"), Mon("treecko", "Treecko", 9, 30, 30, "F", "par")]
# vanilla doubles sprite centres (sBattlerCoords): opponent left/right, player left/right
DBL_SPR = {"opp": ((200, 40), (152, 32)), "plr": ((32, 80), (90, 88))}


def opaque(lay):
    a = lay.im.split()[3].load()
    return {(x, y) for y in range(lay.im.size[1]) for x in range(lay.im.size[0]) if a[x, y]}


def dbl_scene(opp, plr, env="tall_grass"):
    out = BX.environment(env)
    for k in (1, 0):                         # back row first
        m = opp[k]
        cx, cy = DBL_SPR["opp"][k]
        K.place(out, K.mon_front(m.species), cx, cy + BX.SPECIES[m.species]["front_y"])
    for k in (0, 1):
        m = plr[k]
        cx, cy = DBL_SPR["plr"][k]
        K.place(out, K.mon_back(m.species), cx, cy + BX.SPECIES[m.species]["back_y"])
    return out


def doubles_frame(look, status_style, opp=None, plr=None, msg=("Wild Zigzagoon and", "Poochyena appeared!")):
    global ROUND_UI
    ROUND_UI = look == "V4"
    opp, plr = opp or DBL_OPP, plr or DBL_PLR
    out = dbl_scene(opp, plr)
    boxes = []
    for k in range(2):
        boxes.append(compact(look, opp[k], "opp", DBL_OPP_TOPS[k], status_style, "dbl %s opp %d" % (look, k + 1)))
        boxes.append(compact(look, plr[k], "plr", DBL_PLR_TOPS[k], status_style, "dbl %s plr %d" % (look, k + 1)))
    pts = []
    for layers in boxes:
        for lay in layers:
            out.alpha_composite(lay.im)
        pts.append(set().union(*(opaque(lay) for lay in layers)))
    apart("dbl %s: opponent boxes" % look, pts[0], pts[2])
    apart("dbl %s: player boxes" % look, pts[1], pts[3])
    ui = L()
    tray(ui)
    msg_box(ui, 2, 237, TRAY_IN + 1, H - 2, list(msg), "doubles message")
    out.alpha_composite(ui.im)
    return out.convert("RGB")



# ================================================================== Safari / Battle Garden (Park Balls)
# The player's side has no Pokémon: the box holds the ball label (where the name goes) and
# "Left: n" with a ball icon in the strip. One box, docked low (no EXP, no numbers).
BALL_TOP = {"safari": (c(88, 152, 64), c(48, 104, 40)), "park": (c(248, 176, 40), c(216, 128, 32))}


def ball_icon(lay, x, y, kind):
    rows = ["..III..", ".ITTTI.", "ITTDTTI", "IIIWIII", "IWWWWWI", ".IWWWI.", "..III.."]
    top, dot = BALL_TOP[kind]
    m = {"I": INK, "T": top, "D": dot, "W": WHITE}
    for r, row in enumerate(rows):
        for k, v in enumerate(row):
            if v in m:
                lay.set(x + k, y + r, m[v])


def safari_box(look, kind, left):
    box, txt = L(), L()
    label = "SAFARI BALLS" if kind == "safari" else "PARK BALLS"
    who = "%s %s box" % (look, kind)
    cnt = "Left: %d" % left
    if look == "V3":
        x0, top = 106, 85
        whole = poly_mask(x0, W, top, top + 25, left=11, left_dir="<")
        upper = {p for p in whole if p[1] <= top + 13}
        lower = {p for p in whole if p[1] >= top + 13}
        fill(box, upper, WHITE, INK, None, PANEL, open_edges="r")
        fill(box, lower, NAVY, INK, NAVY_LIGHT, NAVY_DARK, open_edges="r")
        for (x, y) in whole:
            if y == top + 13:
                box.set(x, y, INK)
        ty = caps_y(top + 1, top + 12)
        with grab() as pl:
            text(txt, x0 + 18, ty, label, INK, SHADE)
        chk(who + ": label", upper, pl, caps_rows(ty), "r")
        rail, rt, rb, light = lower, top + 14, top + 24, True
        bx = x0 + 22
    else:
        x0 = 110
        if look == "V1":
            sy = 98
            ny = sy - FONT_BOX[("small", True)][2] - 2
            strip = poly_mask(x0, W, sy, sy + 12, left=8, left_dir="<")
            fill(box, strip, WHITE, INK, None, PANEL, open_edges="r")
            with grab() as pl:
                text(txt, x0 + 16, ny, label, WHITE, None, outline=INK)
        else:
            top = 84
            if look == "V2":
                plate = poly_mask(x0 + 16, W, top, top + 13, left=7, left_dir="\\")
                nx = x0 + 28
            else:
                plate = round_mask(x0 + 14, W, top, top + 13, left=True)
                nx = x0 + 26
            fill(box, plate, NAVY, INK, NAVY_LIGHT, NAVY_DARK, open_edges="r")
            sy = top + 14
            strip = (poly_mask(x0, W, sy, sy + 12, left=8, left_dir="<") if look == "V2"
                     else round_mask(x0, W, sy, sy + 12, left=True))
            fill(box, strip, WHITE, INK, None, PANEL, open_edges="r")
            it, ib = interior_rows(plate, 200, "r")
            ty = caps_y(it, ib)
            with grab() as pl:
                text(txt, nx, ty, label, WHITE, INK)
            chk(who + ": label", plate, pl, caps_rows(ty), "r")
        rail, rt, rb, light = strip, sy + 1, sy + 11, False
        bx = x0 + 16
    with grab() as pb:
        ball_icon(txt, bx, centre_y(rt, rb, 0, 6), kind)
    ty = digits_y(rt, rb)                   # "Left: 30": the digits are the tallest glyphs
    with grab() as pc:
        text(txt, W - 8 - twidth(cnt), ty, cnt, WHITE if light else INK, INK if light else SHADE)
    chk(who + ": ball", rail, pb, open_edges="r")
    chk(who + ": count", rail, pc, open_edges="r")
    apart(who + ": ball / count", pb, pc)
    return [box, txt]


def trainer_back(name="brendan"):
    im = Image.open(K.G("trainers", "back_pics", name + ".png"))
    fr = im.crop((0, 0, 64, 64))
    pal = fr.getpalette()
    rgba = Image.new("RGBA", (64, 64), (0, 0, 0, 0))
    src = fr.load()
    px = rgba.load()
    for y in range(64):
        for x in range(64):
            i = src[x, y]
            if i:
                px[x, y] = tuple(pal[i * 3:i * 3 + 3]) + (255,)
    return rgba


def safari_menu(lay, cursor):
    msg_box(lay, 2, 113, ACT_ROWS[0], ACT_ROWS[3], ["What will", "you do?"], "safari prompt")
    cells = [(118, 176, 0), (178, 237, 0), (118, 176, 1), (178, 237, 1)]
    for i, (lab, col) in enumerate((("BALL", "red"), ("POKéBLOCK", "yellow"), ("GO NEAR", "green"), ("RUN", "blue"))):
        x0, x1, r = cells[i]
        button(lay, x0, ACT_ROWS[r * 2], x1, ACT_ROWS[r * 2 + 1], col, lab, cursor == i,
               font="small" if lab == "POKéBLOCK" else "normal", who="safari " + lab)


def safari_frame(look, kind, status_style="S1"):
    global ROUND_UI
    ROUND_UI = look == "V4"
    wild = Mon("poochyena", "Poochyena", 14, 40, 40, "M") if kind == "safari" else Mon("zigzagoon", "Zigzagoon", 16, 44, 44, "F", caught=True)
    out = BX.scene("grovyle", wild.species, "tall_grass", show_player=False)
    K.place(out, trainer_back(), BX.PLAYER_C[0], 80)
    for lay in LOOKS[look](wild, "opp", status_style):
        out.alpha_composite(lay.im)
    for lay in safari_box(look, kind, 30 if kind == "safari" else 5):
        out.alpha_composite(lay.im)
    ui = L()
    tray(ui)
    safari_menu(ui, 0)
    out.alpha_composite(ui.im)
    return out.convert("RGB")



# ================================================================== trainer party lineups + YES/NO dock
# The intro lineup: six ball slots on a 13-row white strip in the look's shape (11 interior rows,
# 7-row balls 2 px clear). Opponent's from the left edge, the player's from the right.
LINEUP_BALL = {  # top, top-shade, bottom
    "ok": (c(232, 72, 64), c(184, 48, 72), WHITE),
    "status": (c(248, 176, 40), c(216, 128, 32), WHITE),
    "fnt": (DARK, c(112, 112, 136), SHADE),
}


def lineup_ball(lay, x, y, state):
    if state == "empty":
        rows = ["..III..", ".I...I.", "I.....I", "I.....I", "I.....I", ".I...I.", "..III.."]
        for r, row in enumerate(rows):
            for k, v in enumerate(row):
                if v == "I":
                    lay.set(x + k, y + r, DARK)
        return
    top, sh, bot = LINEUP_BALL[state]
    rows = ["..III..", ".ITTTI.", "ITTTTSI", "IIIWIII", "IBBBBBI", ".IBBBI.", "..III.."]
    m = {"I": INK, "T": top, "S": sh, "W": WHITE, "B": bot}
    for r, row in enumerate(rows):
        for k, v in enumerate(row):
            if v in m:
                lay.set(x + k, y + r, m[v])


def lineup_strip(look, side, y0, states, who):
    box = L()
    opp = side == "opp"
    oe = "l" if opp else "r"
    x_lo, x_hi = (-1, 90) if opp else (149, W)
    y1 = y0 + 12
    if look == "V4":
        m = round_mask(x_lo, x_hi, y0, y1, left=not opp, right=opp)
        pt = 7
    else:
        pt = {"V1": 8, "V2": 8, "V3": 11}[look]
        m = (poly_mask(x_lo, x_hi, y0, y1, right=pt, right_dir=">") if opp
             else poly_mask(x_lo, x_hi, y0, y1, left=pt, left_dir="<"))
    fill(box, m, WHITE, INK, None, PANEL, open_edges=oe)
    if opp and look == "V1":
        for p in poly_mask(-1, x_hi - 10, y1 + 1, y1 + 2, right=2, right_dir="\\"):
            box.set(*p, NAVY)
    n = len(states)
    row_w = n * 7 + (n - 1) * 4
    a, b = (0, x_hi - pt - 1) if opp else (x_lo + pt + 1, W - 1)
    bx = a + (b - a + 1 - row_w) // 2
    by = centre_y(y0 + 1, y1 - 1, 0, 6)
    sets = []
    for i, stt in enumerate(states if not opp else states):
        with grab() as pb:
            lineup_ball(box, bx + i * 11, by, stt)
        sets.append(pb)
        chk(who + ": ball %d" % (i + 1), m, pb, open_edges=oe)
    apart(who + ": balls", *sets)
    allp = set().union(*sets)
    xs = [p[0] for p in allp]
    l, r = min(xs) - a, b - max(xs)
    CHECKS.append(dict(name=who + ": balls (horizontal)", ok=abs(l - r) <= 1, touching=0, gap_top=l,
                       gap_bottom=r, centred=abs(l - r) <= 1))
    return box


def pic_rgba(path, frame=0):
    im = Image.open(path)
    fr = im.crop((0, frame * 64, 64, frame * 64 + 64))
    pal = fr.getpalette()
    out = Image.new("RGBA", (64, 64), (0, 0, 0, 0))
    src, px = fr.load(), out.load()
    for y in range(64):
        for x in range(64):
            if src[x, y]:
                px[x, y] = tuple(pal[src[x, y] * 3:src[x, y] * 3 + 3]) + (255,)
    return out


def lineup_frame(look):
    global ROUND_UI
    ROUND_UI = look == "V4"
    out = BX.scene("grovyle", "zigzagoon", "tall_grass", show_player=False, show_enemy=False)
    K.place(out, pic_rgba(K.G("trainers", "front_pics", "youngster.png")), BX.ENEMY_C[0], BX.ENEMY_C[1] + 2)
    K.place(out, trainer_back(), BX.PLAYER_C[0], 80)
    opp = ["ok", "ok", "ok", "ok", "empty", "empty"]
    plr = ["ok", "status", "ok", "ok", "fnt", "status"]
    out.alpha_composite(lineup_strip(look, "opp", 30, opp, "lineup %s opp" % look).im)
    out.alpha_composite(lineup_strip(look, "plr", 90, plr, "lineup %s plr" % look).im)
    ui = L()
    tray(ui)
    msg_box(ui, 2, 237, TRAY_IN + 1, H - 2, ["You are challenged by", "Youngster Calvin!"], "lineup message")
    out.alpha_composite(ui.im)
    return out.convert("RGB")


def yesno_frame(look, cursor=0):
    """The battle YES/NO dock: two buttons stacked at the tray's right, the question beside them."""
    global ROUND_UI
    ROUND_UI = look == "V4"
    out = BX.scene("grovyle", "poochyena", "tall_grass", show_player=True)
    enemy = Mon("poochyena", "Poochyena", 8, 27, 27, "M")
    for side, mon in (("opp", enemy), ("plr", PLAYER)):
        for lay in LOOKS[look](mon, side, "S1"):
            out.alpha_composite(lay.im)
    ui = L()
    tray(ui)
    msg_box(ui, 2, 175, ACT_ROWS[0], ACT_ROWS[3], ["Will you change", "your Pokémon?"], "yes/no question")
    button(ui, 180, ACT_ROWS[0], 237, ACT_ROWS[1], "green", "YES", cursor == 0, who="dock YES")
    button(ui, 180, ACT_ROWS[2], 237, ACT_ROWS[3], "red", "NO", cursor == 1, who="dock NO")
    out.alpha_composite(ui.im)
    return out.convert("RGB")



# ================================================================== summary INFO + SKILLS
# Same left column as MOVES (dais, name strip, HP plate) plus ITEM and the A hint under it.
# Right column: 14-row label rows, a navy cap with the label (small, white, centred both
# ways) and a white face with the value (small font: caps + its descender fit 1 px clear).
ROW_H, CAP_W = 14, 44
NAT_UP, NAT_DOWN = NAME_LIGHT_BG["F"], NAME_LIGHT_BG["M"]
SUM_MON = dict(ot="MEI", ot_gender="F", id_no="04821", types=("grass",), nature="Hasty", up="spe", down="def_",
               ability="Overgrow", ability_desc=("Powers up Grass-type", "moves in a pinch."),
               met_lv=5, met_place="Pinestamp Town", item="Oran Berry",
               stats=dict(atk=30, def_=22, spa=32, spd=27, spe=41), exp=4064, exp_next=4567, exp_frac=0.55)


def summary_left(ui, mon, who, egg=False, item=True):
    dais = rrect(4, 100, 23, 86, 6) if ROUND_UI else poly_mask(4, 100, 23, 86, right=6, right_dir="/")
    fill(ui, dais, NAVY, INK, NAVY_LIGHT, NAVY_DARK)
    for y in range(27, 84, 4):
        for x in range(9 + (y // 4) % 2 * 2, 94, 4):
            ui.set(x, y, NAVY_LIGHT)
    pic = K.mon_front(mon.species)
    bx0, by0, bx1, by1 = pic.getbbox()
    px_ = (5 + 96) // 2 - (bx1 - bx0) // 2 - bx0
    py_ = centre_y(24, 85, by0, by1 - 1)
    pa = pic.split()[3].load()
    chk(who + ": picture in dais", dais, {(px_ + i, py_ + j) for i in range(64) for j in range(64) if pa[i, j]})
    strip = pm(-1, 100, 89, 102, right=7, right_dir=">")
    fill(ui, strip, WHITE, INK, None, PANEL, open_edges="l")
    if egg:
        with grab() as pn:
            text(ui, 6, caps_y(90, 101), mon.name, INK, SHADE)
        chk(who + ": egg name", strip, pn, caps_rows(caps_y(90, 101)), "l")
        return pic, (px_, py_)
    float_row(ui, ui, 6, caps_y(90, 101), mon, mon.status, "S1", 88, False, None, who + " name", strip, "l")
    plate = pm(-1, 100, 105, 117, right=6, right_dir="/")
    fill(ui, plate, NAVY, INK, NAVY_LIGHT, NAVY_DARK, open_edges="l")
    with grab() as ptag:
        hp_tag(ui, 13, centre_y(106, 116, 0, TAG_H - 1))
    with grab() as pbar:
        hp_bar(ui, 16, centre_y(106, 116, 0, BAR_H - 1), mon, PARTY_ROW_BAR_W)   # as the party rows: "999/999" clears it
    hs = "%d/%d" % (mon.hp, mon.maxhp)
    with grab() as pnum:
        text(ui, 92 - twidth(hs), digits_y(106, 116), hs, WHITE, INK)
    for nm, pts in (("tag", ptag), ("bar", pbar), ("numbers", pnum)):
        chk(who + ": HP plate " + nm, plate, pts, open_edges="l")
    apart(who + ": HP plate", ptag, pbar, pnum)
    if not item:
        return pic, (px_, py_)
    face = info_row(ui, 2, 100, 121, "ITEM", who + " item", cap_w=28)
    with grab() as pv:
        text(ui, 2 + 28 + 5, caps_y(122, 121 + ROW_H - 2), SUM_MON["item"], INK, SHADE)
    chk(who + ": item", face, pv, caps_rows(caps_y(122, 121 + ROW_H - 2)))
    return pic, (px_, py_)


def centred_x(label, mask, ty, font="small", shadow=INK):
    """x origin that centres the label's actual pixels inside mask's interior, on the caps' middle row."""
    saved = CAPTURE[:]
    del CAPTURE[:]
    probe = L()
    with grab() as pp:
        text(probe, 60, ty, label, WHITE, shadow, font=font)
    CAPTURE.extend(saved)
    off = min(p[0] for p in pp) - 60
    wpx = max(p[0] for p in pp) - min(p[0] for p in pp) + 1
    ct, cb = caps_rows(ty, font)
    mid = (ct + cb) // 2
    inner = mask - edge_of(mask)
    row = [x for (x, y) in inner if y == mid]
    lo, hi = min(row), max(row)
    return lo + (hi - lo + 1 - wpx) // 2 - off


def info_row(lay, x0, x1, y0, label, who, h=ROW_H, cap_w=CAP_W):
    y1 = y0 + h - 1
    m = pm(x0, x1, y0, y1, left=4, right=4, left_dir="<", right_dir=">")
    fill(lay, m, WHITE, INK, WHITE, PANEL)
    seam = x0 + cap_w
    cap = {p for p in m if p[0] <= seam}
    fill(lay, cap, NAVY, INK, NAVY_LIGHT, NAVY_DARK)
    ty = caps_y(y0 + 1, y1 - 1)
    tx = centred_x(label, cap, ty)
    with grab() as pt:
        text(lay, tx, ty, label, WHITE, INK)
    chk(who + ": label", cap, pt, caps_rows(ty))
    hchk(who + ": label", cap, pt)
    return {p for p in m if p[0] >= seam}


def tri(lay, x, y, up, col):
    rows = ["..X..", ".XXX.", "XXXXX"] if up else ["XXXXX", ".XXX.", "..X.."]
    stamp(lay, x, y, rows, col)


def panel(lay, x0, x1, y0, lines, who):
    """White text panel for the ability description / met place: small font lines (pitch 10),
    centred as a group."""
    t, b, d = FONT_BOX[("small", False)]
    pitch = 10
    gh = (len(lines) - 1) * pitch + (d - t + 1)
    y1 = y0 + gh + 5
    m = rrect(x0, x1, y0, y1, 3) if ROUND_UI else poly_mask(x0, x1, y0, y1, left=3, right=3, left_dir="<", right_dir=">")
    fill(lay, m, WHITE, INK, WHITE, PANEL)
    gy = centre_y(y0 + 1, y1 - 1, 0, gh - 1)
    with grab() as pt:
        for k, line in enumerate(lines):
            text(lay, x0 + 7, gy - t + k * pitch, line, INK, SHADE)
    chk(who + ": text", m, pt, (gy, gy + gh - 1))
    return y1


def iv_bar(lay, x, y, v, top):
    """IV / EV bar: the HP bar's frame and trough, a gold fill (light top row) scaled to 48 px."""
    lay.rect(x, y, x + 49, y + 4, INK)
    lay.rect(x + 1, y + 1, x + 48, y + 3, TROUGH)
    lay.hline(x + 1, x + 48, y + 1, TROUGH_HI)
    n = int(round(48 * v / top))
    if v and not n:
        n = 1
    if n:
        lay.rect(x + 1, y + 1, x + n, y + 3, GOLD)
        lay.hline(x + 1, x + n, y + 1, GOLD_LIGHT)


def nav_tag(lay, x0, x1, y, label, who):
    """Navy label tag (as the tray's POWER / ACC.): 13 rows, pointed right end, white caps."""
    m = pm(x0, x1, y, y + 12, right=4, right_dir=">")
    fill(lay, m, NAVY, INK, NAVY_LIGHT, NAVY_DARK)
    ty = caps_y(y + 1, y + 11)
    with grab() as pt:
        text(lay, x0 + 4, ty, label, WHITE, INK)
    chk(who + ": label", m, pt, caps_rows(ty))
    return m


SUM_IVS = dict(hp=24, atk=31, def_=9, spa=27, spd=18, spe=31)
SUM_EVS = dict(hp=4, atk=0, def_=0, spa=252, spd=0, spe=252)
EGG = Mon("egg", "EGG", 1, 1, 1, None)
EGG_TEXT = (("It looks like this EGG will", "take a long time to hatch."),
            ("A POKéMON EGG received", "in Pinestamp Town."))


def panel3(lay, x0, x1, y0, lines, who):
    """Egg text panel: room for three small-font lines (pitch 10); the lines given are centred as a group."""
    t, b, d = FONT_BOX[("small", False)]
    y1 = y0 + 2 * 10 + (d - t + 1) + 5
    m = rrect(x0, x1, y0, y1, 3) if ROUND_UI else poly_mask(x0, x1, y0, y1, left=3, right=3, left_dir="<", right_dir=">")
    fill(lay, m, WHITE, INK, WHITE, PANEL)
    gh = (len(lines) - 1) * 10 + (d - t + 1)
    gy = centre_y(y0 + 1, y1 - 1, 0, gh - 1)
    with grab() as pt:
        for k, line in enumerate(lines):
            text(lay, x0 + 7, gy - t + k * 10, line, INK, SHADE, font="small" if twidth(line) <= x1 - x0 - 15 else "narrow")
    chk(who + ": text", m, pt, (gy, gy + gh - 1))
    return y1


def summary_page(page, mon=None, rnd=False, mode="stats", egg=False):
    """page INFO / SKILLS. mode (SKILLS): stats (approved), ivs, evs. egg: the EGG's INFO page."""
    global ROUND_UI
    ROUND_UI = rnd
    mon = EGG if egg else (mon or PLAYER.but(hp=48))
    who = "summary %s%s%s%s" % (page, " round" if rnd else "", "" if mode == "stats" else " " + mode, " egg" if egg else "")
    out = Image.new("RGBA", (W, H), (0, 0, 0, 255))
    ui = L()
    weave(ui)
    if egg:
        summary_tabs(ui, 1, who + " tabs", labels=(None, "INFO", None), lone=True)
    else:
        labels = ("INFO", {"stats": "SKILLS", "ivs": "IVs", "evs": "EVs"}[mode], "MOVES")
        summary_tabs(ui, {"INFO": 0, "SKILLS": 1}[page], who + " tabs", labels=labels)
    pic, pxy = summary_left(ui, mon, who, egg=egg)
    X0, X1 = 106, 237
    sm = SUM_MON
    icons = []
    if egg:
        y = 22
        half = (X1 - X0 - 3) // 2
        f = info_row(ui, X0, X0 + half, y, "OT", who + " OT", cap_w=26)
        fg, sh = NAME_LIGHT_BG[sm["ot_gender"]]
        ty = caps_y(y + 1, y + ROW_H - 2)
        with grab() as pv:
            text(ui, X0 + half - 7 - twidth(sm["ot"]), ty, sm["ot"], fg, sh)
        chk(who + ": OT", f, pv, caps_rows(ty))
        f = info_row(ui, X1 - half, X1, y, "ID", who + " ID", cap_w=26)
        with grab() as pv:
            text(ui, X1 - 7 - twidth(sm["id_no"]), digits_y(y + 1, y + ROW_H - 2), sm["id_no"], INK, SHADE)
        chk(who + ": ID", f, pv)
        y += ROW_H + 3
        for lab, lines in zip(("WATCH", "MEMO"), EGG_TEXT):
            nav_tag(ui, X0, X0 + 44, y, lab, who + " " + lab)
            y = panel3(ui, X0, X1, y + 14, lines, who + " " + lab + " text") + 4
    elif page == "INFO":
        y = 22
        half = (X1 - X0 - 3) // 2
        f = info_row(ui, X0, X0 + half, y, "OT", who + " OT", cap_w=26)
        fg, sh = NAME_LIGHT_BG[sm["ot_gender"]]
        ty = caps_y(y + 1, y + ROW_H - 2)
        with grab() as pv:
            text(ui, X0 + half - 7 - twidth(sm["ot"]), ty, sm["ot"], fg, sh)
        chk(who + ": OT", f, pv, caps_rows(ty))
        f = info_row(ui, X1 - half, X1, y, "ID", who + " ID", cap_w=26)
        with grab() as pv:
            text(ui, X1 - 7 - twidth(sm["id_no"]), digits_y(y + 1, y + ROW_H - 2), sm["id_no"], INK, SHADE)
        chk(who + ": ID", f, pv)
        y += ROW_H + 3
        ic = K.type_icon(sm["types"][0])
        ibx = ic.getbbox()
        th = (ibx[3] - ibx[1]) + 4
        f = info_row(ui, X0, X1, y, "TYPE", who + " type", h=th)
        for k, ty_ in enumerate(sm["types"]):
            ic = K.type_icon(ty_)
            bx0, by0, bx1, by1 = ic.getbbox()
            ix, iy = X0 + CAP_W + 5 + 36 * k - bx0, centre_y(y + 1, y + th - 2, by0, by1 - 1)
            icons.append((ic, (ix, iy)))
            pa = ic.split()[3].load()
            chk(who + ": type icon", f, {(ix + i, iy + j) for i in range(ic.size[0]) for j in range(ic.size[1]) if pa[i, j]})
        y += th + 3
        f = info_row(ui, X0, X1, y, "NATURE", who + " nature")
        ty = caps_y(y + 1, y + ROW_H - 2)
        names = dict(atk="ATK", def_="DEF", spa="SPA", spd="SPD", spe="SPE")
        # a long name ("Naughty") and both marks only fit in the small-narrower font (OSum_NatureMarks)
        marks_w = lambda f: twidth(names[sm["down"]], f) + 7 + 5 + twidth(names[sm["up"]], f) + 7
        nf = "small" if X0 + CAP_W + 5 + twidth(sm["nature"]) + 1 <= X1 - 7 - marks_w("small") else "small_narrower"
        with grab() as pv:
            text(ui, X0 + CAP_W + 5, ty, sm["nature"], INK, SHADE, font=nf)
        xr = X1 - 7
        with grab() as pm_:
            for up, key, col in ((False, sm["down"], NAT_DOWN), (True, sm["up"], NAT_UP)):
                s = names[key]
                xr -= twidth(s, nf)
                text(ui, xr, ty, s, col[0], col[1], font=nf)
                xr -= 7
                tri(ui, xr, (ct := caps_rows(ty))[0] + (ct[1] - ct[0] + 1) // 2 - 2, up, col[0])
                xr -= 5
        chk(who + ": nature", f, pv, caps_rows(ty))
        chk(who + ": nature marks", f, pm_)
        apart(who + ": nature / marks", pv, pm_)
        y += ROW_H + 3
        f = info_row(ui, X0, X1, y, "ABILITY", who + " ability")
        ty = caps_y(y + 1, y + ROW_H - 2)
        with grab() as pv:
            text(ui, X0 + CAP_W + 5, ty, sm["ability"], INK, SHADE)
        chk(who + ": ability", f, pv, caps_rows(ty))
        y = panel(ui, X0 + 4, X1 - 4, y + ROW_H + 1, sm["ability_desc"], who + " ability text") + 3
        f = info_row(ui, X0, X1, y, "MET", who + " met")
        with grab() as pv:
            text(ui, X0 + CAP_W + 5, caps_y(y + 1, y + ROW_H - 2), lv_str(Mon("x", "x", sm["met_lv"], 1, 1)), INK, SHADE)
        chk(who + ": met Lv", f, pv)
        y = panel(ui, X0 + 4, X1 - 4, y + ROW_H + 1, (sm["met_place"],), who + " met place")
        hint_tab(ui, 2, 143, "A", "RENAME", 100, who=who + " hint")
    elif mode != "stats":
        vals_ = SUM_IVS if mode == "ivs" else SUM_EVS
        top = 31 if mode == "ivs" else 252
        y = 22
        for lab, key, cw in [("HP", "hp", 24)] + [(l_, k_, CAP_W) for l_, k_ in STAT_ROWS]:
            f = info_row(ui, X0, X1, y, lab, who + " " + lab, cap_w=cw)
            with grab() as pb:
                iv_bar(ui, X0 + cw + 5, centre_y(y + 1, y + ROW_H - 2, 0, BAR_H - 1), vals_[key], top)
            v = str(vals_[key])
            with grab() as pv:
                text(ui, X1 - 7 - twidth(v), digits_y(y + 1, y + ROW_H - 2), v, INK, SHADE)
            chk(who + ": " + lab + " bar", f, pb)
            chk(who + ": " + lab, f, pv)
            apart(who + ": " + lab + " bar / value", pb, pv)
            y += ROW_H + (4 if key == "hp" else 2)
        y += 2
        f = info_row(ui, X0, X1, y, "EXP", who + " EXP")
        s = "{:,}".format(sm["exp"])
        with grab() as pv:
            text(ui, X1 - 7 - twidth(s), digits_y(y + 1, y + ROW_H - 2), s, INK, SHADE)
        chk(who + ": EXP", f, pv)
        y += ROW_H + 2
        f = info_row(ui, X0, X1, y, "NEXT", who + " NEXT")
        bx, by = X0 + CAP_W + 5, centre_y(y + 1, y + ROW_H - 2, 0, BAR_H - 1)
        with grab() as pb:
            ui.rect(bx, by, bx + 49, by + 4, INK)
            ui.rect(bx + 1, by + 1, bx + 48, by + 3, NAVY_DARK)
            n = int(48 * sm["exp_frac"])
            if n:
                ui.hline(bx + 1, bx + n, by + 1, EXP1)
                ui.rect(bx + 1, by + 2, bx + n, by + 3, EXP2)
        s = str(sm["exp_next"] - sm["exp"])
        with grab() as pv:
            text(ui, X1 - 7 - twidth(s), digits_y(y + 1, y + ROW_H - 2), s, INK, SHADE)
        chk(who + ": EXP bar", f, pb)
        chk(who + ": NEXT", f, pv)
        hint_tab(ui, 2, 143, "A", "EVs" if mode == "ivs" else "STATS", 100, who=who + " hint")
    else:
        y = 22
        f = info_row(ui, X0, X1, y, "HP", who + " HP", cap_w=24)
        with grab() as pb:
            hp_bar(ui, X0 + 24 + 5, centre_y(y + 1, y + ROW_H - 2, 0, BAR_H - 1), mon)
        s = "%d/%d" % (mon.hp, mon.maxhp)
        with grab() as pv:
            text(ui, X1 - 7 - twidth(s), digits_y(y + 1, y + ROW_H - 2), s, INK, SHADE)
        chk(who + ": HP bar", f, pb)
        chk(who + ": HP numbers", f, pv)
        apart(who + ": HP bar / numbers", pb, pv)
        y += ROW_H + 4
        for lab, key in STAT_ROWS:
            f = info_row(ui, X0, X1, y, lab, who + " " + lab)
            v = str(sm["stats"][key])
            col = NAT_UP if key == sm["up"] else NAT_DOWN if key == sm["down"] else (INK, SHADE)
            with grab() as pv:
                text(ui, X1 - 7 - twidth(v), digits_y(y + 1, y + ROW_H - 2), v, col[0], col[1])
            pm_ = set()
            if key in (sm["up"], sm["down"]):
                with grab() as pm_:
                    tri(ui, X0 + CAP_W + 5, y + ROW_H // 2 - 2, key == sm["up"], col[0])
            chk(who + ": " + lab, f, pv)
            if pm_:
                chk(who + ": " + lab + " mark", f, pm_)
            y += ROW_H + 2
        y += 2
        f = info_row(ui, X0, X1, y, "EXP", who + " EXP")
        s = "{:,}".format(sm["exp"])
        with grab() as pv:
            text(ui, X1 - 7 - twidth(s), digits_y(y + 1, y + ROW_H - 2), s, INK, SHADE)
        chk(who + ": EXP", f, pv)
        y += ROW_H + 2
        f = info_row(ui, X0, X1, y, "NEXT", who + " NEXT")
        bx, by = X0 + CAP_W + 5, centre_y(y + 1, y + ROW_H - 2, 0, BAR_H - 1)
        with grab() as pb:
            ui.rect(bx, by, bx + 49, by + 4, INK)
            ui.rect(bx + 1, by + 1, bx + 48, by + 3, NAVY_DARK)
            n = int(48 * sm["exp_frac"])
            if n:
                ui.hline(bx + 1, bx + n, by + 1, EXP1)
                ui.rect(bx + 1, by + 2, bx + n, by + 3, EXP2)
        s = str(sm["exp_next"] - sm["exp"])
        with grab() as pv:
            text(ui, X1 - 7 - twidth(s), digits_y(y + 1, y + ROW_H - 2), s, INK, SHADE)
        chk(who + ": EXP bar", f, pb)
        chk(who + ": NEXT", f, pv)
        apart(who + ": EXP bar / NEXT", pb, pv)
        hint_tab(ui, 2, 143, "A", "IVs", 100, who=who + " hint")
    out.alpha_composite(ui.im)
    out.alpha_composite(pic, pxy)
    for ic, xy in icons:
        out.alpha_composite(ic, xy)
    return out.convert("RGB")


STAT_ROWS = [("ATTACK", "atk"), ("DEFENSE", "def_"), ("SP. ATK", "spa"), ("SP. DEF", "spd"), ("SPEED", "spe")]



# ================================================================== battle Move Info (L)
# L in move select opens it (L, A or B close it). The tray becomes one white panel laid out
# like the summary's move info tray: category tag, POWER / ACC. labels and values, then the
# description in two normal-font lines. The move's type and name ride on an 18-row tab just
# above the tray, where B BACK sits, so the panel keeps its full height for the description.
MOVE_INFO["Leer"] = ("status", "-", "100", ("Lowers the foe's Defense", "with an intimidating leer."))
INFO_MOVES = [("Absorb", "grass", 23, 25), ("Quick Attack", "normal", 6, 30), ("Leer", "normal", 30, 30)]


def move_info_panel(lay, move, who):
    name, typ, pp, maxpp = move
    cat, power, acc, desc = MOVE_INFO[name]
    icons = []
    # header tab over the tray rule: navy cap with the type icon, white face with the name
    y0, y1 = TRAY - 19, TRAY - 2
    tab = pm(-1, 106, y0, y1, right=5, right_dir=">")      # runs off the left edge, like the strips
    fill(lay, tab, WHITE, INK, WHITE, PANEL, open_edges="l")
    seam = 37
    cap = {p for p in tab if p[0] <= seam}
    fill(lay, cap, NAVY, INK, NAVY_LIGHT, NAVY_DARK, open_edges="l")
    icon = K.type_icon(typ)
    bx0, by0, bx1, by1 = icon.getbbox()
    iy = centre_y(y0 + 1, y1 - 1, by0, by1 - 1)
    ia = icon.split()[3].load()
    ipx = [(i, j) for i in range(icon.size[0]) for j in range(icon.size[1]) if ia[i, j]]
    edge = edge_of(cap, "l")
    fits = [x for x in range(0, seam) if all((x + i + dx, iy + j + dy) in cap and (x + i + dx, iy + j + dy) not in edge
                                               for (i, j) in ipx for dx in (-1, 0, 1) for dy in (-1, 0, 1))]
    ix = fits[len(fits) // 2]                 # middle of the positions that keep 1 px clear
    icons.append((icon, (ix, iy)))
    chk(who + ": type icon in cap", cap, {(ix + i, iy + j) for i in range(icon.size[0]) for j in range(icon.size[1]) if ia[i, j]}, open_edges="l")
    face = {p for p in tab if p[0] >= seam}
    ty = caps_y(y0 + 1, y1 - 1)               # small, as on the move strips
    with grab() as pn:
        text(lay, seam + 4, ty, name, INK, SHADE)
    chk(who + ": name", face, pn, caps_rows(ty))
    # the panel
    tray_m = rrect(2, 237, TRAY_IN + 1, H - 2, 4) if ROUND_UI else poly_mask(2, 237, TRAY_IN + 1, H - 2)
    fill(lay, tray_m, WHITE, INK, WHITE, PANEL)
    it, ib = TRAY_IN + 2, H - 3
    tag = category_tag(cat)
    tx0, ty0_, tx1, ty1_ = tag.getbbox()
    cy = centre_y(it, ib, ty0_, ty1_ - 1)
    icons.append((tag, (6, cy)))
    ta = tag.split()[3].load()
    pcat = {(6 + i, cy + j) for i in range(16) for j in range(16) if ta[i, j]}
    chk(who + ": category tag", tray_m, pcat)
    lab_y0 = centre_y(it, ib, 0, 13 + 2 + 13 - 1)
    allp, vals, labs = set(), set(), set()
    for k, (lab, val) in enumerate((("POWER", power), ("ACC.", acc))):
        y = lab_y0 + k * 15
        lab_m = pm(26, 68, y, y + 12, right=4, right_dir=">") if not ROUND_UI else round_mask(26, 68, y, y + 12, left=True, right=True)
        fill(lay, lab_m, NAVY, INK, NAVY_LIGHT, NAVY_DARK)
        allp |= lab_m
        lty = caps_y(y + 1, y + 11)
        with grab() as pt:
            text(lay, centred_x(lab, lab_m, lty), lty, lab, WHITE, INK)
        chk(who + ": label " + lab, lab_m, pt, caps_rows(lty))
        hchk(who + ": label " + lab, lab_m, pt)
        with grab() as pv:
            text(lay, 89 - twidth(val), lty, val, INK, SHADE)
        vals |= pv
        labs |= lab_m
    chk(who + ": labels + values", tray_m, allp | vals, (lab_y0, lab_y0 + 27))
    t, b, d = FONT_BOX[("normal", False)]
    y = centre_y(it, ib, t, 16 + d)
    with grab() as pd:
        for k, line in enumerate(desc):
            text(lay, 95, y + k * 16, line, INK, SHADE, font="normal" if twidth(line, "normal") <= 138 else "narrow")
    chk(who + ": description", tray_m, pd, (y + t, y + 16 + d))
    apart(who + ": panel", pcat, labs, vals, pd)
    return icons


def moveinfo_frame(look, k):
    global ROUND_UI
    ROUND_UI = look == "V4"
    out = BX.scene(PLAYER.species, ENEMY.species, "tall_grass")
    for side, mon in (("opp", ENEMY), ("plr", PLAYER)):
        for lay in LOOKS[look](mon, side, "S1"):
            out.alpha_composite(lay.im)
    ui = L()
    tray(ui)
    icons = move_info_panel(ui, INFO_MOVES[k], "move info %s %s" % (look, INFO_MOVES[k][0]))
    box = set().union(*(opaque(lay) for lay in LOOKS[look](PLAYER, "plr", "S1")))
    tabp = {p for p in opaque(ui) if p[1] < TRAY - 1}
    apart("move info %s: tab / player box" % look, tabp, box)
    out.alpha_composite(ui.im)
    for im, xy in icons:
        out.alpha_composite(im, xy)
    return out.convert("RGB")


def main(out):
    os.makedirs(out, exist_ok=True)
    notes = {"palette_colours": {}}
    for look in LOOKS:
        for st in ("S1", "S2", "S3"):
            stats = {}
            e = ENEMY.but(status="psn")
            p = PLAYER.but(status="brn" if st != "S3" else "par", hp=19)
            im = frame(look, st, p, e, mode="msg", msg=("The wild Zigzagoon is", "hurt by poison!"), stats=stats)
            fn = "hb_%s_%s.png" % (look, st)
            up(im).save(os.path.join(out, fn))
            notes["palette_colours"][fn] = stats
            up(status_sheet(look, st), 2).save(os.path.join(out, "status_%s_%s.png" % (look, st)))
        up(frame(look, "S1", mode="action", menu="A")).save(os.path.join(out, "clean_%s.png" % look))
    for menu in ("A", "B"):
        for cur in (0, 2):
            up(frame("V1", "S1", mode="action", menu=menu, cursor=cur)).save(
                os.path.join(out, "menu_%s_%d.png" % (menu, cur)))
    for cur in (0, 1):
        up(frame("V1", "S1", mode="moves", cursor=cur)).save(os.path.join(out, "moves_%d.png" % cur))
    up(frame("V4", "S1", mode="action", menu="A", cursor=2)).save(os.path.join(out, "v4_menu_A_2.png"))
    up(frame("V4", "S1", mode="action", menu="B", cursor=0)).save(os.path.join(out, "v4_menu_B_0.png"))
    up(frame("V4", "S1", mode="moves", cursor=1)).save(os.path.join(out, "v4_moves_1.png"))
    for st in ("S1", "S2", "S3"):
        up(party_screen(1, st)).save(os.path.join(out, "party_%s.png" % st))
    up(summary_moves(1)).save(os.path.join(out, "summary_moves.png"))
    up(summary_moves(0)).save(os.path.join(out, "summary_moves_special.png"))
    up(party_screen(1, "S1", rnd=True)).save(os.path.join(out, "v4_party_S1.png"))
    up(summary_moves(1, rnd=True)).save(os.path.join(out, "v4_summary_moves.png"))
    up(tab_sheet(), 4).save(os.path.join(out, "tabs.png"))
    for pg in ("INFO", "SKILLS"):
        for rnd in (False, True):
            up(summary_page(pg, rnd=rnd)).save(os.path.join(out, "summary_%s%s.png" % (pg.lower(), "_round" if rnd else "")))
    for look in LOOKS:
        for st in ("S1", "S2", "S3"):
            up(doubles_frame(look, st)).save(os.path.join(out, "doubles_%s_%s.png" % (look, st)))
        for kind in ("safari", "park"):
            up(safari_frame(look, kind)).save(os.path.join(out, "%s_%s.png" % (kind, look)))
        up(lineup_frame(look)).save(os.path.join(out, "lineup_%s.png" % look))
        up(yesno_frame(look, 0)).save(os.path.join(out, "yesno_%s.png" % look))
        for k in range(len(INFO_MOVES)):
            up(moveinfo_frame(look, k)).save(os.path.join(out, "moveinfo_%s_%d.png" % (look, k)))
        up(doubles_frame(look, "S1", msg=("Your partner sent", "out Treecko!"))).save(os.path.join(out, "multi_%s.png" % look))
    seen, fails = {}, []
    for ch in CHECKS:
        seen.setdefault(ch["name"], ch)
        if not ch["ok"]:
            fails.append(ch)
    uniq_fails = {f["name"]: f for f in fails}
    notes["spacing"] = dict(checks=len(CHECKS), distinct=len(seen), failures=list(uniq_fails.values()))
    json.dump(notes, open(os.path.join(out, "notes.json"), "w"), indent=1)
    print("ok", out, "| spacing checks:", len(CHECKS), "distinct:", len(seen), "failing:", len(uniq_fails))
    for f in uniq_fails.values():
        print("  FAIL", f)


if __name__ == "__main__":
    main(sys.argv[1])
