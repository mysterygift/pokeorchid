"""
Phase G2 (docs/orchid/story_plan.md, section 2): mockups of a stamp page for the Trainer's Permit. Not installed.

A stamp goes on when a Gym Leader certifies the player for a field move. Today's certifications (src/field_move.c):
    Cut        Hana's Badge (1)      Strength   Tork's Badge (4)     Surf   Mo's Badge (5)
    Dive       Marina's Badge (6)    Waterfall  Larry's Badge (7)   Rock Smash  Maria's Badge (3), added later
The page is a third face of the card, after the back, drawn on the same card face with the same palette, so the
stamps are in the card's own INK / INK_SOFT (the Pokétopia Pass's approved look B "slate ink"), and an uncertified
one is a faint dashed outline. City Hall shows this page; it doesn't give stamps.

    A  "passport"  six stamps (five at first, Rock Smash added later) of their own shapes on the page, the Leader's name and Gym under each
    B  "ledger"    one row a move: a small stamp, the move, who certified it

usage: mock_permit_stamps.py OUT_DIR
"""
import math
import os
import sys
from PIL import Image
from kit import *                                                                       # noqa: F403
from kit import Canvas, snap
import kit_ext as KX
import card_ext as C
import mock_card as M
import mock_permit as MP
import stamp_art as SA
from battle_ext import silhouette
from gamefont import draw_text, text_width

# (key, move, Leader, Gym town, shape, pictogram)
PICTS = {
    "cut": [".............XX",
            "...........XX.X",
            ".........XX..X.",
            ".......XX...X..",
            ".....XX....X...",
            "...XX.....X....",
            "..X.....XX.....",
            ".X..XXXX.......",
            "X.XX...........",
            "XX............."],
    "strength": ["....XXXXXX.....",
                 "..XX......XX...",
                 ".X...X......X..",
                 "X........X...X.",
                 "X..X..........X",
                 "X......X......X",
                 ".X............X",
                 "..X...X......X.",
                 "...XXXXXXXXXX.."],
    "surf": ["...XXX.......XXX",
             ".XX...X....XX...",
             "X......X..X.....",
             "........XX......",
             "...XXX.......XXX",
             ".XX...X....XX...",
             "X......X..X.....",
             "........XX......"],
    "dive": ["..........XX...",
             ".........X..X..",
             ".........X..X..",
             "..........XX...",
             "....XX.........",
             "...X..X...XX...",
             "...X..X..X..X..",
             "....XX....XX...",
             ".XXX...........",
             "X...X..........",
             ".XXX..........."],
    "waterfall": ["XXXXXXXXXXXXX",
                  ".X..X..X..X..",
                  ".X..X..X..X..",
                  ".X..X..X..X..",
                  ".X..X..X..X..",
                  ".X..X..X..X..",
                  ".............",
                  "X.X.XX.XX.X.X",
                  ".X.X..X..X.X."],
    "rocksmash": ["...XXXXX...X",     # a boulder with a crack down it, a chip flying off
                  "..X..X..X...",
                  ".X...X...X..",
                  "X...X.....X.",
                  "X....X....X.",
                  ".XXXXXXXXX.."],
}
MOVES = [("cut", "CUT", "HANA", "TIMAH", "ticket"),
         ("strength", "STRENGTH", "TORK", "MOONGROVE", "octagon"),
         ("surf", "SURF", "MO", "SENOKO", "circle"),
         ("dive", "DIVE", "MARINA", "CORRAL", "scallop"),
         ("waterfall", "WATERFALL", "LARRY", "CHANGU", "arch"),
         ("rocksmash", "ROCK SMASH", "MARIA", "BURA", "peak")]     # added after G2: the Machop boy's HM
INKS = {"D": INK, "L": INK_SOFT, "F": PANEL_SHADE}


def stamp_tones(key, shape, word, earned, w=44, h=34, label=True):
    """{(x, y): D/L/F} as stamp_art.tones does, with a move's pictogram and name"""
    ink = {}
    for inset in (0, 2):
        for (x, y) in SA._ring_mask(shape, w, h, inset):
            if not earned and ((x + y) // 2) % 2:
                continue
            ink[(x, y)] = 2
    im = Image.new("P", (w, h), 0); cv = Canvas(im); pic = PICTS[key]; pw, ph = len(pic[0]), len(pic)
    if label:
        lines = word.split(" ") if text_width(word, "small") > w - 8 else [word]   # a name too wide for one line takes two
        boxes = [SA._text_box(t) for t in lines]; lh = boxes[0][3] - boxes[0][1]; th = lh * len(lines) + (len(lines) - 1)
        top = {"arch": 8, "peak": 8}.get(shape, 5); gap = max(1, (h - 5 - top - ph - th) // 3); py = top + gap
        silhouette(cv, (w - pw) // 2, py, pic, 1, None)
        for i, (t, (bx0, by0, bx1, by1)) in enumerate(zip(lines, boxes)):
            draw_text(cv, (w - (bx1 - bx0)) // 2 - bx0, py + ph + gap + i * (lh + 1) - by0, t, 1, None, font="small")
    else:
        silhouette(cv, (w - pw) // 2, (h - ph) // 2 + (1 if shape == "arch" else 0), pic, 1, None)
    px = im.load()
    for y in range(h):
        for x in range(w):
            if px[x, y]: ink[(x, y)] = 1
    if not earned:
        return {k: "F" for k in ink}
    out = {}; seed = sum(map(ord, key))
    for (x, y), c in ink.items():
        r = SA._hash(x, y, seed) if c == 2 else 255
        if r < 8: continue
        out[(x, y)] = "L" if r < 48 else "D"
    return out


def put_stamp(cv, x0, y0, key, shape, word, earned, w=44, h=34, label=True):
    for (x, y), t in stamp_tones(key, shape, word, earned, w, h, label).items():
        cv.set(x0 + x, y0 + y, INKS[t])


NUDGE = {"cut": (0, 1), "strength": (1, 0), "surf": (-1, 1), "dive": (1, 1), "waterfall": (0, 0), "rocksmash": (0, 1)}
# look A's spots, one per MOVES entry: in Badge order on the page (Cut, Rock Smash, Strength / Surf, Dive, Waterfall)
SPOTS_A = [(18, 33), (170, 33), (18, 89), (94, 89), (170, 89), (94, 33)]


def draw_A(art, txt, earned):
    for (key, move, who, town, shape), (x, y) in zip(MOVES, SPOTS_A):
        nx, ny = NUDGE[key]
        put_stamp(art, x + nx, y + ny, key, shape, move, key in earned, w=52, h=38)
        s = who if key in earned else "???"
        draw_text(txt, x + 26 - text_width(s, "small") // 2, y + 39, s, ACCENT_DARK if key in earned else PANEL_DARK, None, font="small")


def draw_B(art, txt, earned):
    for k, (key, move, who, town, shape) in enumerate(MOVES):
        y = 32 + k * 23
        put_stamp(art, 18, y, key, shape, move, key in earned, w=24, h=20, label=False)
        draw_text(txt, 48, y + 2, move, INK if key in earned else PANEL_DARK, PANEL_SHADE if key in earned else None)
        s = f"{who}, {town} GYM" if key in earned else "-"
        draw_text(txt, MP.BACK_X1 - text_width(s, "small"), y + 6, s, ACCENT_DARK if key in earned else PANEL_DARK, None, font="small")
        if k < 4: art.hline(18, MP.BACK_X1, y + 21, PANEL_SHADE)


def page(d, look, earned):
    theme = M.theme_of(d); pal = C.card_palette(theme, d["stars"])
    art = C.card_sheet(MP.W, MP.H, theme, d["stars"]); txt = C.card_sheet(MP.W, MP.H, theme, d["stars"])
    a, t = Canvas(art), Canvas(txt)
    MP.card_face(a, d["stars"]); MP.draw_title_text(t)
    (draw_A if look == "A" else draw_B)(a, t, earned)
    out = KX.grid_frame(0); lay = KX.blank()
    lay.alpha_composite(KX.sheet_rgba(art, pal)); lay.alpha_composite(KX.sheet_rgba(txt, pal)); out.alpha_composite(lay)
    return out


def sheet(path, panels, k=3):
    """panels: [(caption, image)], two a row at k x, captions under each"""
    from PIL import ImageDraw
    w, h = panels[0][1].width * k, panels[0][1].height * k; cols = 2; rows = (len(panels) + 1) // 2
    S = Image.new("RGB", (cols * w + (cols + 1) * 16, rows * (h + 40) + 16), (250, 250, 246)); dr = ImageDraw.Draw(S)
    for i, (cap, im) in enumerate(panels):
        x, y = 16 + (i % cols) * (w + 16), 16 + (i // cols) * (h + 40)
        S.paste(im.convert("RGB").resize((w, h), Image.NEAREST), (x, y)); dr.text((x, y + h + 8), cap, fill=(40, 40, 40))
    S.save(path)


if __name__ == "__main__":
    out = sys.argv[1]; os.makedirs(out, exist_ok=True)
    mid = {"cut", "strength", "surf"}; full = set(PICTS)
    shots = [("A passport: after Mo's Badge (Cut, Strength, Surf)", page(M.HERO, "A", mid)),
             ("A passport: every stamp", page(M.HERO, "A", full)),
             ("B ledger: after Mo's Badge", page(M.HERO, "B", mid)),
             ("B ledger: every stamp", page(M.HERO, "B", full))]
    for i, (cap, im) in enumerate(shots, 1):
        M.save(im, os.path.join(out, "permit_stamps_%02d.png" % i))
    sheet(os.path.join(out, "permit_stamps_sheet.png"), shots)
    flow = [("Front (unchanged)", MP.render(M.HERO, "front")), ("Back (unchanged)", MP.render(M.HERO, "back")),
            ("Then the stamp page (A shown)", page(M.HERO, "A", mid))]
    sheet(os.path.join(out, "permit_stamps_flow.png"), flow)
    print("ok")
