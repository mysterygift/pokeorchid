"""
Pixel-accurate mockups of the Trainer's Permit (replaces the Orchid Trainer Card).
Approved 2026-12-10 ("That looks really nice. I like that new permit" -> "Yes, build it").

Brief: the card had "borders for everything"; then "a little too flat"; then "anti-forgery
detailing like a passport or driver's licence". So: the card's own edge is the ONLY outline, and
the detail is security print, all palette-only so gender / tier still switch by palette:

    header      flat ACCENT band (light top, dark lip), fine guilloche weave, white title,
                4 tier stars, tier-METAL microprint line under it
    face        braided guilloche weave in ACCENT_PALE over PANEL
    front       photo on a flat ACCENT_PALE block, holographic tier seal on its corner,
                guilloche rosette behind the fields (cleared disc of the weave),
                small-font labels + right-aligned values (NAME, ID No., MONEY, POKeDEX, TIME),
                flat badge row (empty spot = PANEL_SHADE disc)
    link front  profile phrase + BADGES count instead of the badge row
    back        label / value rows, half-tone ghost portrait, signature line + caption,
                faint TP<TOSA<nnnnn serial

Layers as in the game (trainer_card.c, export_permit.py):
    BG0  art (this module's draw_*_art)      BG3  badges + trainer pic      BG1  text
Same card palette as mock_card / card_ext (kit roles, METAL 11-13 = tier, NAME 14-15).

usage: mock_permit.py OUT_DIR
"""
import os
import sys
import math
from kit import *
import kit_ext as KX
import card_ext as C
from card_ext import METAL_DARK, METAL, METAL_LIGHT, NAME_FG, NAME_SH
from gamefont import draw_text, text_width
import mock_card as M

W, H = 240, 160
CARD = (8, 8, 224, 144)            # x, y, w, h
HEAD = 20                          # header band: card top .. y 27; microprint at y 28
TITLE = (16, 10)
STARS = (194, 15)                  # 4 stars, 8 px pitch
PHOTO = (18, 34, 64, 72)           # ACCENT_PALE block behind the 64x64 front pic (bottom-aligned)
SEAL_C = (PHOTO[0] + PHOTO[2] - 3, PHOTO[1] + PHOTO[3] - 3)
ROSETTE_C = (160, 70)
FX0, FX1 = 92, 222                 # front field column: label left, value right-aligned
ROW_Y0, ROW_P = 34, 15             # front value rows (labels 2 px lower, small font)
LABEL_DY = 2
BADGE_Y, BADGE_X0, BADGE_P = 121, 18, 26   # badge row: 16x16 icons, top-left
BACK_X0, BACK_X1 = 18, 222
BACK_Y0, BACK_P = 33, 14           # back rows (up to 6) above the signature
BACK_MAX_ROWS = 6
GHOST = (152, 70)                  # back: ghost portrait top-left (64x64)
SIG_Y = 136                        # signature: name at SIG_Y - 13, line at SIG_Y + 2, caption at SIG_Y + 1
SIG_NAME = (BACK_X0 + 4, SIG_Y - 13)
SIG_LINE = (BACK_X0, 130, SIG_Y + 2)
SIG_CAPTION = (BACK_X0, SIG_Y + 1)
SERIAL_RIGHT, SERIAL_Y = BACK_X1, SIG_Y + 1
# link / Union Room front
LINK_LABEL = (BADGE_X0, BADGE_Y - 4)
LINK_COUNT_Y = BADGE_Y + 8
PHRASE_X, PHRASE_GAP = 64, 6
PHRASE_Y = (BADGE_Y - 6, BADGE_Y + 8)

STAR = ["..X..", ".XXX.", "XXXXX", ".XXX.", ".X.X."]
TEXT_TITLE = "TRAINER'S PERMIT"
LABELS = {"name": "NAME", "id": "ID No.", "money": "MONEY", "dex": "POKéDEX", "time": "TIME"}


# ------------------------------------------------------------------ security print
def on_face(cv, x, y, c, ground=PANEL):
    if cv.get(x, y) == ground:
        cv.set(x, y, c)


def guilloche(cv, x0, y0, x1, y1, c, ground, pitch=8, amp=2.0, period=32):
    """Two families of sine lines half a period apart, so they braid."""
    for ph in (0.0, math.pi):
        for base in range(y0 - pitch, y1 + pitch, pitch):
            for x in range(x0, x1):
                y = base + int(round(amp * math.sin(2 * math.pi * x / period + ph)))
                if y0 <= y < y1:
                    on_face(cv, x, y, c, ground)


def rosette(cv, cx, cy, r, a, petals, copies, c, ground=PANEL):
    """Rotated copies of r(t) = r + a sin(petals t)."""
    for k in range(copies):
        rot = 2 * math.pi * k / (copies * petals)
        for i in range(1600):
            t = 2 * math.pi * i / 1600
            rr = r + a * math.sin(petals * t)
            on_face(cv, int(round(cx + rr * math.cos(t + rot))), int(round(cy + rr * math.sin(t + rot))), c, ground)


def microprint(cv, x0, x1, y, c):
    """1px line of 'microtext': dashes that read as a line until you look closely."""
    pat = "XX.X.XXX.X.XX..X.XX.X..XXX.X..."
    for x in range(x0, x1):
        if pat[(x - x0) % len(pat)] == "X":
            cv.set(x, y, c)


def seal(cv, cx, cy):
    """Holographic tier seal: metal disc, fine rings, a star, glints (all tier palette)."""
    disc(cv, cx, cy, 9, METAL, METAL_DARK, METAL_LIGHT, METAL_DARK)
    ring(cv, cx, cy, 6.5, METAL_LIGHT)
    ring(cv, cx, cy, 4.5, METAL_DARK)
    stamp(cv, cx - 2, cy - 2, STAR, {"X": METAL_LIGHT})
    for dx, dy in ((-6, -3), (5, -6), (6, 4), (-3, 6)):
        cv.set(cx + dx, cy + dy, WHITE)


def stars(cv, n):
    x, y = STARS
    for k in range(4):
        lit = k < n
        stamp(cv, x + k * 8, y, STAR, {"X": METAL if lit else ACCENT_DARK})
        if lit:
            cv.set(x + k * 8 + 2, y, METAL_LIGHT)
            cv.set(x + k * 8 + 2, y + 1, METAL_LIGHT)


def card_face(cv, stars_n):
    """One edge only (the card's own, Gen 3 bevel inside it); the rest is print, not boxes."""
    x, y, w, h = CARD
    rounded_box(cv, x, y, w, h, 4, PANEL, INK, WHITE, PANEL_SHADE)
    top = y + HEAD
    for yy in range(y + 1, top):
        for xx in range(x + 1, x + w - 1):
            if cv.get(xx, yy) in (PANEL, WHITE, PANEL_SHADE):
                cv.set(xx, yy, ACCENT_LIGHT if yy == y + 1 or cv.get(xx - 1, yy) == INK else ACCENT)
    guilloche(cv, x + 2, y + 3, x + w - 2, top - 1, ACCENT_LIGHT, ACCENT, pitch=8, amp=1.0, period=48)
    cv.hline(x + 1, x + w - 2, top - 1, ACCENT_DARK)
    microprint(cv, x + 1, x + w - 1, top, METAL)
    guilloche(cv, x + 2, top + 1, x + w - 3, y + h - 3, ACCENT_PALE, PANEL)
    stars(cv, stars_n)


# ------------------------------------------------------------------ art (BG0)
def draw_front_art(cv, d, link=False):
    card_face(cv, d["stars"])
    cx, cy = ROSETTE_C
    for yy in range(cy - 40, cy + 41):
        for xx in range(cx - 40, cx + 41):
            if (xx - cx) ** 2 + (yy - cy) ** 2 <= 38 ** 2:
                on_face(cv, xx, yy, PANEL, ACCENT_PALE)
    rosette(cv, cx, cy, 30, 4, 12, 2, ACCENT_PALE, PANEL)
    rosette(cv, cx, cy, 18, 3, 8, 2, ACCENT_PALE, PANEL)
    px, py, pw, ph = PHOTO
    for yy in range(py, py + ph):
        for xx in range(px, px + pw):
            cv.set(xx, yy, ACCENT_PALE)
    seal(cv, *SEAL_C)
    if link:
        return
    for k in range(d["badges"], 8):
        disc(cv, BADGE_X0 + k * BADGE_P + 8, BADGE_Y + 8, 7, PANEL_SHADE, None)


def draw_back_art(cv, d):
    card_face(cv, d["stars"])
    pic, _ = C.trainer_pic(d["gender"])
    a = pic.load()
    gx, gy = GHOST
    for yy in range(64):
        for xx in range(64):
            if a[xx, yy][3] and (xx + yy) % 2 == 0:
                if cv.get(gx + xx, gy + yy) in (PANEL, ACCENT_PALE):
                    cv.set(gx + xx, gy + yy, ACCENT_LIGHT)
    x0, x1, y = SIG_LINE
    cv.hline(x0, x1, y, INK_SOFT)


# ------------------------------------------------------------------ text (BG1)
def front_rows(d):
    """(label, value, colour) top-down; no POKeDEX row before the player has one (vanilla rule)."""
    h, m = d["time"]
    rows = [("name", d["name"], "name"), ("id", "%05d" % d["id"], "ink"), ("money", "¥%d" % d["money"], "ink")]
    if d["has_dex"]:
        rows.append(("dex", str(d["dex"]), "ink"))
    rows.append(("time", "%d:%02d" % (h, m), "ink"))
    return rows


def label(tc, x, y, s):
    draw_text(tc, x, y, s, ACCENT_DARK, ACCENT_PALE, font="small")


def draw_title_text(tc):
    draw_text(tc, TITLE[0], TITLE[1], TEXT_TITLE, WHITE, ACCENT_DARK)


def draw_front_text(tc, d, link=False):
    draw_title_text(tc)
    for k, (key, val, col) in enumerate(front_rows(d)):
        y = ROW_Y0 + k * ROW_P
        label(tc, FX0, y + LABEL_DY, LABELS[key])
        fg, sh = (NAME_FG, NAME_SH) if col == "name" else (INK, PANEL_SHADE)
        draw_text(tc, FX1 - text_width(val), y, val, fg, sh)
    if link:
        label(tc, LINK_LABEL[0], LINK_LABEL[1], "BADGES")
        s = str(d["badges"])
        lw = text_width("BADGES", "small")
        draw_text(tc, LINK_LABEL[0] + (lw - text_width(s)) // 2, LINK_COUNT_Y, s, INK, PANEL_SHADE)
        for (w0, w1), y in zip(d.get("phrase", M.PHRASE), PHRASE_Y):
            draw_text(tc, PHRASE_X, y, w0, INK, PANEL_SHADE)
            draw_text(tc, PHRASE_X + text_width(w0) + PHRASE_GAP, y, w1, INK, PANEL_SHADE)


def back_rows(d):
    return M.back_rows(d)[:BACK_MAX_ROWS]


def draw_back_text(tc, d):
    draw_title_text(tc)
    for k, (_, lab, val) in enumerate(back_rows(d)):
        y = BACK_Y0 + k * BACK_P
        draw_text(tc, BACK_X0, y, lab, INK, PANEL_SHADE)
        draw_text(tc, BACK_X1 - text_width(val), y, val, INK, PANEL_SHADE)
    draw_text(tc, SIG_NAME[0], SIG_NAME[1], d["name"], NAME_FG, NAME_SH)
    label(tc, SIG_CAPTION[0], SIG_CAPTION[1], "SIGNATURE")
    s = "TP<TOSA<%05d" % d["id"]
    draw_text(tc, SERIAL_RIGHT - text_width(s, "small"), SERIAL_Y, s, PANEL_DARK, None, font="small")


# ------------------------------------------------------------------ compositing
def layers(d, side, link=False):
    theme = M.theme_of(d)
    pal = C.card_palette(theme, d["stars"])
    out = KX.blank()
    art = C.card_sheet(W, H, theme, d["stars"])
    txt = C.card_sheet(W, H, theme, d["stars"])
    if side == "front":
        draw_front_art(Canvas(art), d, link)
        draw_front_text(Canvas(txt), d, link)
    else:
        draw_back_art(Canvas(art), d)
        draw_back_text(Canvas(txt), d)
    out.alpha_composite(KX.sheet_rgba(art, pal))
    if side == "front":
        if not link:
            for k in range(d["badges"]):
                out.alpha_composite(C.badge_rgba(k), (BADGE_X0 + k * BADGE_P, BADGE_Y))
        pic, _ = C.trainer_pic(d["gender"])
        px, py, pw, ph = PHOTO
        out.alpha_composite(pic, (px, py + ph - 64))
    out.alpha_composite(KX.sheet_rgba(txt, pal))
    return out


def render(d, side="front", link=False):
    out = KX.grid_frame(0)
    out.alpha_composite(layers(d, side, link))
    return out


if __name__ == "__main__":
    out = sys.argv[1]
    os.makedirs(out, exist_ok=True)
    CH = dict(M.CHAMP, stars=2)
    shots = [render(M.HERO, "front"), render(M.HERO, "back"),
             render(M.HEROINE, "front"), render(CH, "front"),
             render(M.FRESH, "front"), render(M.HERO, "front", link=True),
             render(dict(M.CHAMP), "back")]
    for i, im in enumerate(shots, 1):
        M.save(im, os.path.join(out, "permit_A_%02d.png" % i))
    M.save(M.render_front(M.HERO), os.path.join(out, "card_before_front.png"))
    M.save(M.render_back(M.HERO), os.path.join(out, "card_before_back.png"))
    print("ok")
