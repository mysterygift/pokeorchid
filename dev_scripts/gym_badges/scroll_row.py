"""
The owner's choice (2026-12-17): both rows on the Permit's front, and the player scrolls between them. Mockup only.
One row shows at a time, at today's size and place. Left and Right swap it for the other (the Sevii plan's option A). Before the first Sevii Badge the
front is exactly as it is now: no caption, no arrows.

usage (repo root): .venv/bin/python -B dev_scripts/gym_badges/scroll_row.py
"""
import os
from PIL import Image
import sixteen as T
from sixteen import *  # noqa: F401,F403

STEP, FRAMES = 216, 12         # px between the rows, frames for one slide
WIN = (10, 230)                # the card's face, inside its edge
CAP_Y = P.BADGE_Y + 16
LEFT = ["...X", "..X.", ".X..", "X...", ".X..", "..X.", "...X"]


def front(sevii, pos=0.0, hint=True, bob=0):
    """pos 0 = Tosa's row, 1 = Sevii's; in between, both are part way through the window."""
    theme = M.theme_of(D)
    pal = C.card_palette(theme, D["stars"])
    out = KX.grid_frame(0)
    art, txt = C.card_sheet(240, 160, theme, D["stars"]), C.card_sheet(240, 160, theme, D["stars"])
    P.draw_front_art(Canvas(art), dict(D, badges=8))
    tc = Canvas(txt)
    P.draw_front_text(tc, D)
    if hint:
        s = "TOSA" if pos < 0.5 else "SEVII ISLANDS"
        x = 120 - text_width(s, "small") // 2
        P.label(tc, x, CAP_Y, s)
        stamp(tc, x - 14 - bob, CAP_Y + 4, LEFT, {"X": ACCENT_DARK})
        stamp(tc, x + text_width(s, "small") + 10 + bob, CAP_Y + 4, [q[::-1] for q in LEFT], {"X": ACCENT_DARK})
    pic, _ = C.trainer_pic(D["gender"])
    out.alpha_composite(KX.sheet_rgba(art, pal))
    out.alpha_composite(pic, (P.PHOTO[0], P.PHOTO[1] + P.PHOTO[3] - 64))
    layer = Image.new("RGBA", (240, 160))
    for r, (ic, have) in enumerate(((T.TOSA, 8), (T.SEVII, sevii))):
        for k in range(8):
            x, y = P.BADGE_X0 + k * P.BADGE_P + round((r - pos) * STEP), P.BADGE_Y
            if x <= WIN[0] - 16 or x >= WIN[1]:
                continue
            if k < have:
                layer.paste(ic[k], (x, y), ic[k])
            else:
                im = C.card_sheet(240, 160, theme, D["stars"])
                disc(Canvas(im), x + 8, y + 8, 7, PANEL_SHADE, None)
                layer.alpha_composite(KX.sheet_rgba(im, pal))
    out.alpha_composite(layer.crop((WIN[0], 0, WIN[1], 160)), (WIN[0], 0))
    out.alpha_composite(KX.sheet_rgba(txt, pal))
    return out


def film():
    fr, du = [], []

    def add(im, ms):
        fr.append(im.convert("RGB").resize((480, 320), 0))
        du.append(ms)
    for a, b in ((0, 1), (1, 0)):
        for i in range(4):
            add(front(3, a, bob=i % 2), 350)
        for f in range(1, FRAMES):
            t = f / FRAMES
            add(front(3, a + (b - a) * (3 * t * t - 2 * t ** 3)), 30)
    fr[0].save(os.path.join(T.OUT, "scroll_row.gif"), save_all=True, append_images=fr[1:], duration=du, loop=0)


if __name__ == "__main__":
    T.sheet([("Before Sevii: no change", front(0, hint=False)), ("Tosa's row, once a Sevii Badge is won", front(3, 0)),
             ("Press Right: part way", front(3, 0.5)), ("Sevii's row, three won", front(3, 1)),
             ], "scroll_row.png")
    film()
    print("ok")
