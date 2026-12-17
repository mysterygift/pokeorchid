"""
Where 16 badges could go (mockups only): two rows on the Permit's front, a Sevii row on its back, or a page in the Pokétopia Pass.
Uses the Permit's and the Pass's own drawing code, so sizes and colours are the game's.

usage (repo root): .venv/bin/python -B dev_scripts/gym_badges/sixteen.py
"""
import os
import sys
from PIL import Image, ImageDraw, ImageFont

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, "mockups")
sys.path.insert(0, os.path.join(HERE, "..", "orchid_ui"))
import mock_permit as P  # noqa: E402
import mock_pass as Q  # noqa: E402  (changes directory)
import mock_card as M  # noqa: E402
import card_ext as C  # noqa: E402
import kit_ext as KX  # noqa: E402
import pass_art as PA  # noqa: E402
from kit import *  # noqa: E402,F401
from gamefont import draw_text, text_width  # noqa: E402


def icons(name):
    im = Image.open(os.path.join(OUT, name))
    pal = im.getpalette()
    res = []
    for k in range(8):
        t = im.crop((k * 16, 0, k * 16 + 16, 16))
        o = Image.new("RGBA", (16, 16))
        for y in range(16):
            for x in range(16):
                i = t.getpixel((x, y))
                if i:
                    o.putpixel((x, y), tuple(pal[i * 3:i * 3 + 3]) + (255,))
        res.append(o)
    return res


TOSA, SEVII = icons("badges_picks.png"), icons("badges_sevii.png")
NAMES = [["ORCHID", "TRIUMPH", "BELL", "TECTONIC", "LAMP", "PEARL", "PLAIN", "FROST"],
         ["ALLOY", "MIRAGE", "BRAMBLE", "TUNDRA", "WISP", "CHITIN", "MONOLITH", "APEX"]]
WHO = [[("Hana", "Timah City"), ("Meru", "Faber Town"), ("Maria", "Bura City"), ("Tork", "Moongrove City"), ("Mo", "Senoko City"),
        ("Marina", "Corral City"), ("Larry", "Changu City"), ("Frea", "Inka City")],
       [("Celio", "One Island"), ("Lostelle", "Two Island"), ("Janine", "Three Island"), ("Lorelei", "Four Island"),
        ("Morty", "Five Island"), ("Lucy", "Six Island"), ("Crag", "Seven Island"), ("Lance", "Navel Rock")]]
D = dict(M.CHAMP, stars=2)


# ---------------------------------------------------------------- A: two rows on the front
ROW_A = (112, 131)


def front_two_rows(sevii):
    pal = C.card_palette(M.theme_of(D), D["stars"])
    out = KX.grid_frame(0)
    art, txt = C.card_sheet(240, 160, M.theme_of(D), D["stars"]), C.card_sheet(240, 160, M.theme_of(D), D["stars"])
    old, P.SEAL_C = P.SEAL_C, (P.SEAL_C[0], P.SEAL_C[1] - 4)      # clear of the first row
    P.draw_front_art(Canvas(art), dict(D, badges=8))
    P.SEAL_C = old
    for k in range(sevii, 8):
        disc(Canvas(art), P.BADGE_X0 + k * P.BADGE_P + 8, ROW_A[1] + 8, 7, PANEL_SHADE, None)
    P.draw_front_text(Canvas(txt), D)
    pic, _ = C.trainer_pic(D["gender"])
    out.alpha_composite(KX.sheet_rgba(art, pal))
    out.alpha_composite(pic, (P.PHOTO[0], P.PHOTO[1] + P.PHOTO[3] - 64))
    for k in range(8):
        out.alpha_composite(TOSA[k], (P.BADGE_X0 + k * P.BADGE_P, ROW_A[0]))
        if k < sevii:
            out.alpha_composite(SEVII[k], (P.BADGE_X0 + k * P.BADGE_P, ROW_A[1]))
    out.alpha_composite(KX.sheet_rgba(txt, pal))
    return out


# ---------------------------------------------------------------- B: Tosa on the front as now, Sevii on the back
B_ROWS, B_Y = 4, 103


def front_now():
    C.badge_rgba = lambda i: TOSA[i]
    return P.render(D, "front")


def back_sevii(sevii):
    pal = C.card_palette(M.theme_of(D), D["stars"])
    out = KX.grid_frame(0)
    art, txt = C.card_sheet(240, 160, M.theme_of(D), D["stars"]), C.card_sheet(240, 160, M.theme_of(D), D["stars"])
    old, old_ghost = P.BACK_MAX_ROWS, P.GHOST
    P.BACK_MAX_ROWS, P.GHOST = B_ROWS, (152, 34)
    cv = Canvas(art)
    P.draw_back_art(cv, D)
    for k in range(sevii, 8):
        disc(cv, P.BADGE_X0 + k * P.BADGE_P + 8, B_Y + 8, 7, PANEL_SHADE, None)
    tc = Canvas(txt)
    P.draw_back_text(tc, D)
    P.label(tc, P.BACK_X0, B_Y - 13, "SEVII LEAGUE")
    P.BACK_MAX_ROWS, P.GHOST = old, old_ghost
    out.alpha_composite(KX.sheet_rgba(art, pal))
    for k in range(sevii):
        out.alpha_composite(SEVII[k], (P.BADGE_X0 + k * P.BADGE_P, B_Y))
    out.alpha_composite(KX.sheet_rgba(txt, pal))
    return out


# ---------------------------------------------------------------- C: a BADGES page in the Pokétopia Pass
PA.PICT["badge"] = ["...XXXXX...", "..X.....X..", ".X...X...X.", ".X..XXX..X.", ".X.XXXXX.X.", ".X..XXX..X.", ".X..X.X..X.",
                    "..X.....X..", "...XXXXX..."]


def spread_badges(cv, objs, d, cursor):
    lx0, lx1 = Q.LPAGE
    Q.header_pill(cv, lx0 + 3, 12, lx1 - lx0 - 7, "badge", Q.LEATHER, "BADGES")
    n = d["sevii"]
    for r, (t, y, ic, have) in enumerate((("TOSA", 28, TOSA, 8), ("SEVII", 86, SEVII, n))):
        Q.field_label(cv, lx0 + 6, y, t)
        s = "%d/8" % have
        Q.draw_text(cv, lx1 - 6 - text_width(s, "small"), y, s, Q.LEATHER, Q.PRINT, font="small")
        for k in range(8):
            x, yy = lx0 + 8 + (k % 4) * 24, y + 16 + (k // 4) * 20
            if k < have:
                objs.append(("icon", ic[k], x, yy))
            else:
                disc(cv, x + 8, yy + 8, 7, Q.PAPER_SHADE, None)
            if r * 8 + k == cursor:
                objs.append(("brackets", PA.brackets(22, 22), x - 3, yy - 3))
    rx0, rx1 = Q.RPAGE
    r, k = divmod(cursor, 8)
    Q.header_pill(cv, rx0 + 4, 12, rx1 - rx0 - 8, "badge", Q.LEATHER, NAMES[r][k])
    mid = (rx0 + rx1) // 2 + 1
    disc(cv, mid, 56, 23, Q.PRINT, Q.PAPER_SHADE)
    objs.append(("icon", (TOSA, SEVII)[r][k].resize((32, 32), 0), mid - 16, 40))
    who, where = WHO[r][k]
    Q.cap_pill(cv, rx0 + 6, 90, rx1 - rx0 - 11, 17, "brain")
    Q.draw_text(cv, rx0 + 30, 90, who, Q.INK, Q.PAPER_SHADE, font="narrow")
    Q.cap_pill(cv, rx0 + 6, 111, rx1 - rx0 - 11, 17, "city")
    Q.draw_text(cv, rx0 + 30, 111, where.replace(" City", "").replace(" Town", ""), Q.INK, Q.PAPER_SHADE, font="narrow")


def pass_badges(sevii, cursor):
    PA.TABS[:] = [t for t in PA.TABS if t[0] != "badge"] + [("badge", "BADGES", "purple")]
    Q.SPREADS["badge"] = spread_badges
    return Q.render("badge", cursor, dict(Q.SAVE, sevii=sevii))


def sheet(shots, path, cols=2):
    f = ImageFont.truetype("/System/Library/Fonts/Helvetica.ttc", 15, index=1)
    rows = (len(shots) + cols - 1) // cols
    im = Image.new("RGB", (8 + 488 * cols, 8 + 350 * rows), (232, 230, 220))
    d = ImageDraw.Draw(im)
    for i, (t, s) in enumerate(shots):
        x, y = 8 + (i % cols) * 488, 8 + (i // cols) * 350
        d.text((x + 2, y), t, fill=(24, 24, 40), font=f)
        im.paste(s.convert("RGB").resize((480, 320), 0), (x, y + 20))
    im.save(os.path.join(OUT, path))


if __name__ == "__main__":
    sheet([("A  Two rows on the front, all 16", front_two_rows(8)), ("A  Part way through Sevii", front_two_rows(3)),
           ("B  Front, as it is now", front_now()), ("B  Back, with the Sevii row", back_sevii(8)),
           ("C  A Badges page in the Pokétopia Pass", pass_badges(8, 15)), ("C  Part way through Sevii", pass_badges(3, 3))],
          "sixteen.png")
    print("ok")
