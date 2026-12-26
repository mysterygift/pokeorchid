"""New art for G9 (the false President's office, Silph Co. Ube, 3F), V1 then V2. Every colour is from the Lab's
palette 7 (gTileset_SilphCoTiksi draws with the Lab's palettes), so all the pieces share one vanilla palette.

    window(v)       the window behind the desk, 4 cells wide on the wall, the right sash open and the curtain out
    sea_chart(v)    a Torrent sea chart of Tiksi pinned to the wall, five giants marked (2 x 2 cells)
    tea_tray(v)     three cups of tea, poured and cold (1 cell, on a table)
    cable_drum(v)   a drum of heavy cable (1 cell, on the floor)
    orders(v)       the orders on the desk, signed in the real President's hand (1 cell, on the desk)
"""
import os
import sys

sys.path.insert(0, os.path.join(os.path.dirname(__file__), "..", "g3_city_hall"))
from PIL import Image, ImageDraw  # noqa: E402

from art import grid_art  # noqa: E402

P7 = dict(ink=(65, 65, 82), grey=(106, 106, 115), stone=(189, 189, 164), white=(255, 255, 255), lilac=(230, 222, 246),
          sky=(98, 148, 197), sky2=(189, 189, 246), red=(197, 74, 65), orange=(230, 123, 65), gold=(255, 197, 74),
          blue=(98, 98, 197), pink=(255, 106, 98), brown=(148, 115, 90), tan=(213, 180, 106), yellow=(255, 246, 123))


def _px(im):
    return im.load()


def _rect(d, box, c):
    d.rectangle(box, fill=c + (255,))


def window(v):
    """64 x 32: two casements of two cells each. Drawn on a transparent ground: it goes in the top layer over the
    office's wall."""
    im = Image.new("RGBA", (64, 32), (0, 0, 0, 0))
    d = ImageDraw.Draw(im)
    _rect(d, (2, 3, 61, 27), P7["grey"])                 # the frame
    # glass, sky and the dry hills of Tiksi with Mt. Drake beyond
    for (x0, x1) in ((4, 30), (33, 59)):
        _rect(d, (x0, 5, x1, 25), P7["sky2"])
        if v == 2:
            _rect(d, (x0, 5, x1, 9), P7["lilac"])
    hills = [(4, 25), (9, 20), (14, 22), (20, 14), (24, 12), (28, 15), (33, 19), (40, 17), (46, 21), (52, 19), (59, 23),
             (59, 25)]
    poly = [(4, 25)] + hills + [(59, 25)]
    d.polygon(poly, fill=P7["tan"] + (255,))
    if v == 2:
        d.polygon([(20, 14), (24, 12), (28, 15), (33, 19), (26, 25), (20, 25)], fill=P7["brown"] + (255,))  # shade
        d.line([(9, 20), (14, 22)], fill=P7["brown"] + (255,))
        d.line([(24, 12), (20, 14), (14, 22)], fill=P7["yellow"] + (255,))                         # lit ridge
    _rect(d, (31, 3, 32, 27), P7["grey"])                # the mullion
    # the right casement is open: no glass in it (the plain sky), its sash swung out and seen edge-on at the right
    _rect(d, (33, 5, 59, 9), P7["sky2"] if v == 1 else P7["lilac"])
    if v == 1:
        _rect(d, (57, 4, 60, 26), P7["stone"])
        for y in range(6, 26):                            # the curtain, out through the gap
            d.line([(35, y), (39 + (y % 4 == 0), y)], fill=P7["red"] + (255,))
    else:
        d.polygon([(57, 2), (62, 0), (62, 30), (57, 28)], fill=P7["stone"] + (255,))   # the open sash, edge on
        d.line([(57, 2), (62, 0)], fill=P7["white"] + (255,))
        d.line([(62, 0), (62, 30)], fill=P7["ink"] + (255,))
        for y in range(5, 26):                            # the curtain blowing out: two tones, folds
            w = 3 + (y - 5) // 5
            x0 = 34 + (y // 3) % 2
            d.line([(x0, y), (x0 + w, y)], fill=P7["red"] + (255,))
            d.point((x0, y), fill=P7["pink"] + (255,))
            d.point((x0 + w, y), fill=P7["ink"] + (255,))
        # a glint on the closed glass
        for i in range(5):
            d.point((7 + i, 18 - i), fill=P7["white"] + (255,))
            d.point((9 + i, 18 - i), fill=P7["white"] + (255,))
    # the sill: lit top, dark foot, and (V2) a 1 px shadow on the wall below and right
    _rect(d, (0, 27, 63, 29), P7["stone"])
    d.line([(0, 27), (63, 27)], fill=P7["white"] + (255,))
    d.line([(0, 29), (63, 29)], fill=P7["grey"] + (255,))
    if v == 2:
        d.line([(1, 30), (63, 30)], fill=P7["ink"] + (255,))
        d.line([(62, 4), (62, 26)], fill=P7["ink"] + (255,))
        d.line([(2, 3), (61, 3)], fill=P7["stone"] + (255,))
        d.line([(2, 3), (2, 27)], fill=P7["stone"] + (255,))
    return im


def sea_chart(v):
    """30 x 26: a chart of Tiksi's coast pinned over Silph's poster. Five red marks are the giants' shrines."""
    im = Image.new("RGBA", (30, 26), (0, 0, 0, 0))
    d = ImageDraw.Draw(im)
    _rect(d, (0, 0, 29, 25), P7["tan"])
    _rect(d, (1, 1, 28, 24), P7["yellow"])
    # sea on the left and the bottom, land as a block (Tiksi) with Mt. Drake in the middle
    _rect(d, (2, 2, 8, 23), P7["sky"])
    _rect(d, (2, 19, 27, 23), P7["sky"])
    d.polygon([(9, 2), (27, 2), (27, 18), (12, 18), (8, 12)], fill=P7["tan"] + (255,))
    for (x, y) in ((12, 6), (22, 5), (24, 14), (14, 15), (18, 10)):
        d.point((x, y), fill=P7["red"] + (255,))
        if v == 2:
            d.point((x + 1, y), fill=P7["red"] + (255,))
            d.point((x, y + 1), fill=P7["red"] + (255,))
    if v == 2:
        # a ring drawn round the mountain in the middle, and the soundings out at sea; the paper curls at the foot,
        # it's pinned at the top corners, and a 1 px shadow falls on the wall
        d.ellipse((15, 7, 21, 13), outline=P7["blue"] + (255,))
        for (x, y) in ((4, 5), (6, 9), (4, 14), (10, 21), (18, 21)):
            d.point((x, y), fill=P7["white"] + (255,))
        d.line([(1, 24), (28, 24)], fill=P7["tan"] + (255,))
        d.point((1, 1), fill=P7["red"] + (255,))
        d.point((28, 1), fill=P7["red"] + (255,))
    return im


def tea_tray(v):
    """16 x 12: a tray with three cups, all poured, none touched (he can't remember how he takes it)."""
    if v == 1:
        rows = ["................", ".gggggggggggggg.", ".gsssssssssssssg", ".gswwsswwsswwssg", ".gswbsswbsswbssg",
                ".gswwsswwsswwssg", ".gssssssssssssg.", ".gggggggggggggg."]
    else:
        # V2: cups are short cylinders seen from above (lit rim at the back, tea inside, a dark side at the right
        # and foot), the tray's lip lit at the back and dark at the front, a shadow under each cup on the tray
        rows = ["................", ".wwwwwwwwwwwwwww.", ".wssssssssssssssg", ".swwLswwLswwLsssg", ".sWbbsWbbsWbbsssg",
                ".sWbbgWbbgWbbgssg", ".sgggsgggsgggsssg", ".ssssssssssssssg", ".ggggggggggggggg.", "..iiiiiiiiiiiii.."]
    return grid_art(rows, {"g": P7["grey"], "s": P7["stone"], "w": P7["white"], "W": P7["lilac"], "b": P7["brown"],
                           "L": P7["lilac"], "i": P7["ink"]})


def cable_drum(v):
    """14 x 15: a wooden drum of heavy cable, on its side so you see one flange and the cable wound round."""
    if v == 1:
        rows = ["..bbbbbbbbbb..", ".bttttttttttb.", "bttkkkkkkkkttb", "btkkkkkkkkkktb", "btkkkkttkkkktb",
                "btkkkkttkkkktb", "btkkkkkkkkkktb", "bttkkkkkkkkttb", ".bttttttttttb.", "..bbbbbbbbbb.."]
    else:
        # V2: the drum stands on its rim: its top flange an oval you look down on (lit tan, the dark hole in the
        # middle), the cable wound below it in bands (lit left, dark right), the bottom flange's edge, a shadow on
        # the floor along the foot and right side
        rows = ["...yyyyyyyy...", ".yttttttttttt.", "yttttbbbtttttb", "ytttbiibttttbb", ".bttttbbttttb.",
                "..bbbbbbbbbb..", ".gkkGkkGkkGkki", ".gkkGkkGkkGkki", ".gkkGkkGkkGkki", ".gkkGkkGkkGkki",
                ".ttttttttttttb", ".bbbbbbbbbbbbi", "..iiiiiiiiiiiii"]
    return grid_art(rows, {"b": P7["brown"], "t": P7["tan"], "y": P7["yellow"], "k": P7["ink"], "g": P7["grey"],
                           "G": P7["grey"], "i": P7["ink"]})


def orders(v):
    """12 x 10: two sheets on the desk, one signed in blue with a red stamp; a pen beside them."""
    if v == 1:
        rows = ["wwwwwwww....", "wggggggw....", "wwwwwwww....", "wggggggw..k.", "wwwwwwww..k.", "wwbbbwrw..k.",
                "wwwwwwww....", "............"]
    else:
        # V2: the top sheet lies over the second (its edge shows, shaded), lines of writing, the signature's loop, the
        # stamp, a pen with a lit side, and a 1 px shadow on the desk
        rows = ["Wwwwwwww....", "WggggggwL...", "Wwwwwwwwl.k.", "WggggggwlkK.", "WwwwwwwwlkK.", "WwbbbwrwlkK.",
                "Wwwwwwwwl.i.", ".lllllllll..", "............"]
    return grid_art(rows, {"w": P7["white"], "W": P7["lilac"], "g": P7["stone"], "b": P7["blue"], "r": P7["red"],
                           "k": P7["ink"], "K": P7["grey"], "l": P7["grey"], "L": P7["stone"], "i": P7["ink"]})
