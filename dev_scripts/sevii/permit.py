"""Where the Sevii Badges could show on the Trainer's Permit. The spots are blank: the icons are another session's (dev_scripts/gym_badges/).

usage: .venv/bin/python -B dev_scripts/sevii/permit.py
"""
from sv import *
sys.path.insert(0, os.path.join(ROOT, 'dev_scripts', 'orchid_ui'))
import mock_permit as MP                                              # noqa: E402
import mock_card as MC                                                # noqa: E402
from kit import *                                                     # noqa: E402,F403
from gamefont import draw_text, text_width                            # noqa: E402
import card_ext as CX, kit_ext as KX                                  # noqa: E402


def row(cv, tc, x0, y, pitch=MP.BADGE_P, won=0):
    for k, n in enumerate((1, 2, 3, 4, 5, 6, 7, 9)):
        MP.disc(cv, x0 + k * pitch + 8, y + 8, 7, ACCENT_LIGHT if k < won else PANEL_SHADE, None)
        draw_text(tc, x0 + k * pitch + 8 - text_width(str(n), 'small') // 2, y + 2, str(n), WHITE if k < won else PANEL_DARK, None, font='small')


def card(d, kind):
    theme = MP.M.theme_of(d); pal = CX.card_palette(theme, d['stars']); out = KX.grid_frame(0); base = KX.blank()
    art, txt = CX.card_sheet(MP.W, MP.H, theme, d['stars']), CX.card_sheet(MP.W, MP.H, theme, d['stars']); cv, tc = MP.Canvas(art), MP.Canvas(txt)
    if kind == 'front':
        MP.draw_front_art(cv, dict(d, badges=8)); MP.draw_front_text(tc, d); row(cv, tc, MP.BADGE_X0, MP.BADGE_Y, won=3)
        s = 'SEVII ISLANDS'; w = text_width(s, 'small'); x, y = 120 - w // 2, MP.BADGE_Y + 17
        MP.label(tc, x, y, s); MP.label(tc, x - 16, y, '<'); MP.label(tc, x + w + 10, y, '>')
    else:
        MP.draw_back_art(cv, d)
        MP.draw_title_text(tc); rows = MP.back_rows(d)[:4]
        for k, (_, lab, val) in enumerate(rows):
            y = MP.BACK_Y0 + k * MP.BACK_P; draw_text(tc, MP.BACK_X0, y, lab, INK, PANEL_SHADE); draw_text(tc, MP.BACK_X1 - text_width(val), y, val, INK, PANEL_SHADE)
        draw_text(tc, MP.SIG_NAME[0], MP.SIG_NAME[1], d['name'], MP.NAME_FG, MP.NAME_SH); MP.label(tc, MP.SIG_CAPTION[0], MP.SIG_CAPTION[1], 'SIGNATURE')
        row(cv, tc, 16, 100, 17, won=3)
    base.alpha_composite(KX.sheet_rgba(art, pal))
    if kind == 'front':
        pic, _ = CX.trainer_pic(d['gender']); px, py, pw, ph = MP.PHOTO; base.alpha_composite(pic, (px, py + ph - 64))
    base.alpha_composite(KX.sheet_rgba(txt, pal)); out.alpha_composite(base); return out.convert('RGB')


if __name__ == '__main__':
    d = dict(MC.CHAMP, stars=2); K = 3; a, b = (card(d, k) for k in ('front', 'back')); o = Image.new('RGB', (a.width * K * 2 + 100, a.height * K + 330), BG); g = ImageDraw.Draw(o)
    g.text((30, 22), "Sevii's Badges on the Trainer's Permit", font=font(40, True), fill=(255, 255, 255))
    g.text((30, 76), 'Blank spots with the island numbers. The icons are being drawn in another session. Three are won here.', font=font(22), fill=SOFT)
    for n, (im, t, p) in enumerate(((a, 'A. The same row, turned over (recommended)', "Left and right on the front swap Tosa's eight for Sevii's. Every Badge keeps its full size and its place, and nobody sees a second set until they've won the first Sevii Badge."),
                                    (b, 'B. A row of their own on the back', 'Nothing to press beyond turning the Permit over, as now. The eight are closer together, and the back loses two of its six lines for records.'))):
        x = 30 + n * (a.width * K + 40); g.text((x, 122), t, font=font(26, True), fill=GOLD); o.paste(im.resize((im.width * K, im.height * K), 0), (x, 162)); paragraph(g, x, 162 + im.height * K + 16, p, font(21), im.width * K, SOFT)
    o.save(os.path.join(OUT, 'permit_badges.png')); print(o.size)
