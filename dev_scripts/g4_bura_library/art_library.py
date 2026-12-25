"""New art for G4 (Bura's library), V1 then V2: the front-page stand in the newspaper corner and the Unown book in the
glass case. Colours: the Pokémon School's palette 7 (the stand) and the Lilycove Museum's palette 8 (the book, inside
the museum's case), vanilla colours only."""
import os
import sys

sys.path.insert(0, os.path.join(os.path.dirname(__file__), "..", "g3_city_hall"))
from PIL import Image  # noqa: E402

import art  # noqa: E402
from art import grid_art, letters  # noqa: E402

SC = dict(wood_hi=(230, 180, 41), wood=(197, 148, 8), wood_dk=(180, 115, 32), paper=(246, 246, 230),
          paper2=(238, 238, 180), ink=(65, 74, 106), ink2=(115, 115, 131), grey=(197, 197, 197),
          green=(115, 164, 98), green2=(139, 189, 115), white=(255, 255, 255), sand=(222, 222, 131))
LM8 = dict(white=(255, 255, 255), g1=(230, 230, 230), g2=(197, 197, 197), g3=(139, 139, 139), g4=(82, 82, 82),
           gold=(156, 139, 0), gold_hi=(255, 238, 90), red=(230, 74, 24))


def front_page(version, floor2x2):
    """Today's front page pinned to a stand on two legs, 2 cells wide and 2 tall, standing on the floor. The masthead
    is in the invented alphabet; the picture changes after each big event (one picture is drawn here)."""
    im = floor2x2.copy()
    W, H = 26, 22
    page = Image.new("RGBA", (W, H), (0, 0, 0, 0))
    px = page.load()
    if version == 1:
        rows = ["w" * W] + ["w" + "p" * (W - 2) + "w"] * (H - 2) + ["w" * W]
        page = grid_art(rows, {"w": SC["wood"], "p": SC["paper"]})
        px = page.load()
        letters(px, 3, 2, "nvs", SC["ink"])
        for y in range(11, 18):
            for x in range(3, 12):
                px[x, y] = SC["green"] + (255,)
        for y in (11, 13, 15, 17):
            for x in range(14, 23):
                px[x, y] = SC["ink2"] + (255,)
        im.alpha_composite(page, (3, 0))
        for x in (7, 23):
            for y in range(22, 30):
                im.load()[x, y] = SC["wood_dk"] + (255,)
        return im
    # V2: the board leans back on its legs, so the top rail is lit and the foot rail dark; the page is a shade darker
    # at its foot; the legs are lit on the left and stand on short floor shadows (foot and right side)
    rows = ["L" * W] + ["l" + "p" * (W - 3) + "dD"] * (H - 3) + ["l" + "q" * (W - 3) + "dD"] + ["D" * W]
    page = grid_art(rows, {"L": SC["wood_hi"], "l": SC["wood"], "d": SC["wood"], "D": SC["wood_dk"],
                           "p": SC["paper"], "q": SC["paper2"]})
    px = page.load()
    letters(px, 3, 2, "nvs", SC["ink"])
    for x in range(3, W - 3):
        px[x, 10] = SC["ink"] + (255,)          # the rule under the masthead
    for y in range(12, 19):                     # the photograph: sky and a shape, lit at the top
        for x in range(3, 12):
            px[x, y] = (SC["green2"] if y < 14 else SC["green"]) + (255,)
    for x, y in ((6, 15), (7, 14), (8, 15), (7, 16), (6, 16), (8, 16)):
        px[x, y] = SC["ink2"] + (255,)
    for y in (12, 14, 16, 18):
        for x in range(14, 23):
            px[x, y] = SC["ink2"] + (255,)
    o = im.load()
    for x in (6, 7, 22, 23):                    # legs
        for y in range(22, 30):
            o[x, y] = (SC["wood"] if x in (6, 22) else SC["wood_dk"]) + (255,)
    for x in (8, 24):                           # leg shadows, right side and foot
        for y in range(24, 31):
            r, g, b, a = o[x, y]
            o[x, y] = SC["grey"] + (255,)
    for x in range(5, 26):
        r, g, b, a = o[x, 30]
        o[x, 30] = SC["grey"] + (255,) if x in (5, 6, 7, 8, 21, 22, 23, 24) else o[x, 30]
    im.alpha_composite(page, (3, 0))
    return im


UNOWN = ["#.#..##.", ".#..#..#", "#.#..##.", "........", ".##.#.#.", "#..#.#..", ".##.#.#."]


def unown_book(version, case_top):
    """The Unown book, open under the glass on the case's top (a 16x16 cell of the case)."""
    im = case_top.copy()
    if version == 1:
        b = grid_art(["kkkkkkkkkkkk"] + ["kwwwwwkwwwwk"] * 6 + ["kkkkkkkkkkkk"], {"k": LM8["gold"], "w": LM8["white"]})
    else:
        # V2: an open book lying flat, seen from above: pages curve down to the spine (a grey fold), the cover shows
        # a sliver below, and the page edges at the foot
        b = grid_art(["............", ".wwwww.wwww.", "wwwwwwGwwwwW", "wwwwwwGwwwwW", "wwwwwwGwwwwW",
                      "wwwwwwGwwwwW", "wwwwwwGwwwwW", "GGGGGGkGGGGG", "kkkkkkkkkkkk"],
                     {"w": LM8["white"], "W": LM8["g1"], "G": LM8["g2"], "k": LM8["gold"]})
    px = b.load()
    for gy, line in enumerate(UNOWN[:5]):
        for gx, c in enumerate(line[:5]):
            if c == "#":
                px[1 + gx, 2 + gy] = LM8["g4"] + (255,)
        for gx, c in enumerate(line[3:8]):
            if c == "#":
                px[7 + gx, 2 + gy] = LM8["g4"] + (255,)
    im.alpha_composite(b, (2, 3))
    return im
