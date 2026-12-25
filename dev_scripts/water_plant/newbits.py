"""W7's new small pieces, each as a first pass (v2=False) and a second (v2=True): perspective, coloured outlines, shading.
Mockups only. Nothing in the game had these, so they're drawn; everything else in the rooms is borrowed (dress.py).

wrapped(): a pallet of stock in shrink-wrap. grating(n): a steel floor grating n squares long. toolrack(): a pegboard of tools on a
wall. lockers(n): n steel lockers. captain(): the captain's chair on its post. chartrack(): a rack of rolled charts. trays(): stacked trays."""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, os.path.join(HERE, "..", "desalination_plant"), os.path.join(HERE, "..", "tile_depth")]
import depth  # noqa: E402
from depth import Stage, chamfer  # noqa: E402
from ship_out import Art, WHITE, PALE, PALE2, NAVY, RUST, GREY, RED, RED2, BLUE, SAND  # noqa: E402
from PIL import Image, ImageDraw  # noqa: E402

SHADE = (0, 0, 0, 70)
WOOD = [(222, 180, 115), (189, 139, 82), (148, 98, 57), (106, 65, 41)]


def _stage(w, h, ground, fn, outline=None):
    a = Art(w, h)
    st = Stage(a, ground)
    fn(st)
    if outline:
        depth.sel_out(a, *outline)
    return a.image()


def _flat_box(w, h, top, front, d=6):
    im = Image.new("RGBA", (w, h))
    g = ImageDraw.Draw(im)
    g.rectangle((0, h - 1 - (h - d), w - 1, h - 1), fill=front)
    g.rectangle((0, 0, w - 1, d), fill=top)
    return im


def wrapped(v2=True):
    """a pallet of boxes in clear shrink-wrap: a square plan, 22 px of stock on a wooden pallet. V2: the boxes' tops seen, film
    catching the light in two streaks, the pallet's slats and blocks, a floor shadow"""
    if not v2:
        im = _flat_box(16, 26, (205, 189, 156), (189, 156, 115), 8)
        ImageDraw.Draw(im).rectangle((0, 22, 15, 25), fill=WOOD[1])
        return im
    film = {(205, 189, 156): (230, 222, 205), (189, 156, 115): (213, 197, 172), (148, 115, 82): (172, 148, 123)}

    def go(st):
        st.block(chamfer(1, 14, 1, 13, 1), 0, 4, lambda x, y: WOOD[0] if y % 4 else WOOD[2],
                 lambda x, z, f: WOOD[3] if z == 1 or x % 5 == 0 else WOOD[1] if f != "r" else WOOD[2])

        def top(x, y):
            return (230, 222, 205) if x in (2, 8) or y in (2, 8) else (205, 189, 156)

        def side(x, z, f):
            if f == "l":
                return (230, 222, 205)
            if (x + z) % 9 in (0, 1) and z > 8:
                return WHITE                                           # the film's glint
            if z in (13, 14):
                return (148, 115, 82)                                  # the seam between two layers of boxes
            return (213, 197, 172) if f == "f" else (172, 148, 123)
        st.block(chamfer(2, 13, 2, 12, 1), 4, 24, top, side)
    im = Image.new("RGBA", (18, 40))
    ImageDraw.Draw(im).rectangle((3, 37, 17, 39), fill=SHADE)
    im.alpha_composite(_stage(18, 40, 26, go, ({c: (106, 82, 57) for c in ((230, 222, 205), (213, 197, 172), (172, 148, 123))},
                                              {(205, 189, 156): (213, 197, 172)})), (0, 0))
    return im


def grating(n, v2=True):
    """a steel floor grating over a channel, n squares long, one square deep. V2: a lit frame, the bars set into it with the dark
    below showing between them"""
    W = n * 16
    im = Image.new("RGBA", (W, 16))
    g = ImageDraw.Draw(im)
    if not v2:
        g.rectangle((0, 0, W - 1, 15), fill=GREY[1])
        for x in range(2, W, 4):
            g.line((x, 2, x, 13), fill=GREY[3])
        return im
    g.rectangle((0, 0, W - 1, 15), fill=NAVY[3])
    g.rectangle((0, 0, W - 1, 1), fill=PALE)
    g.rectangle((0, 14, W - 1, 15), fill=GREY[2])
    g.line((0, 0, 0, 15), fill=PALE)
    g.line((W - 1, 0, W - 1, 15), fill=GREY[3])
    for x in range(3, W - 2, 3):
        g.line((x, 2, x, 13), fill=GREY[0])
        g.point((x, 13), fill=GREY[2])
    for y in (5, 10):
        g.line((1, y, W - 2, y), fill=GREY[1])
    return im


def toolrack(v2=True):
    """a pegboard of tools on a wall, two squares wide: spanners, a hammer, a coil of hose, a saw. V2: the board lit at the top, the
    tools in their own two tones, small shadows to the right on the board"""
    im = Image.new("RGBA", (32, 24))
    g = ImageDraw.Draw(im)
    board, board2 = ((189, 156, 115), (148, 115, 82)) if v2 else ((189, 156, 115), (189, 156, 115))
    g.rectangle((0, 0, 31, 21), fill=board)
    if v2:
        g.line((0, 0, 31, 0), fill=(222, 197, 156))
        g.rectangle((0, 20, 31, 21), fill=board2)
        g.line((31, 0, 31, 21), fill=board2)
        for x in range(3, 31, 4):
            for y in range(3, 19, 4):
                g.point((x, y), fill=board2)
    tools = [((4, 3), [(0, 0), (0, 12)], GREY[0], GREY[2]), ((9, 3), [(0, 0), (0, 10)], GREY[0], GREY[2]),
             ((14, 4), [(0, 0), (0, 11)], WOOD[1], WOOD[3]), ((26, 3), [(0, 0), (0, 12)], GREY[0], GREY[2])]
    for (x, y), (a, b), lit, dark in tools:
        if v2:
            g.line((x + 1, y + 1 + a[1], x + 1, y + 1 + b[1]), fill=board2)
        g.line((x, y + a[1], x, y + b[1]), fill=lit)
        if v2:
            g.point((x, y + b[1]), fill=dark)
    g.rectangle((13, 3, 16, 5), fill=GREY[1] if v2 else GREY[0])       # the hammer's head
    g.ellipse((18, 6, 25, 15), outline=RED if v2 else RED2, width=2)    # a coil of hose
    if v2:
        g.arc((18, 6, 25, 15), 200, 320, fill=RED2, width=1)
        g.point((4, 2), fill=GREY[2]), g.point((9, 2), fill=GREY[2]), g.point((26, 2), fill=GREY[2])
    if v2:
        out = Image.new("RGBA", (33, 25))
        ImageDraw.Draw(out).rectangle((2, 22, 32, 23), fill=SHADE)
        out.alpha_composite(im)
        return out
    return im


def lockers(n, v2=True):
    """n steel lockers in a row, each 10 px wide, 28 tall. V2: a solid with its top seen, doors with vents and handles, lit left,
    one door open a crack"""
    W = n * 10 + 2
    if not v2:
        im = Image.new("RGBA", (W, 30))
        g = ImageDraw.Draw(im)
        g.rectangle((0, 2, W - 1, 29), fill=GREY[1])
        for i in range(n):
            g.line((i * 10, 2, i * 10, 29), fill=GREY[3])
        return im

    def side(x, z, f):
        if f == "l":
            return PALE
        if f == "r":
            return GREY[2]
        k = (x - 1) % 10
        if k == 0:
            return NAVY[2]                                             # the gap between two doors
        if z in (22, 24, 26) and 2 <= k <= 7:
            return GREY[2]                                             # vents
        if k == 7 and z in (13, 14):
            return SAND[0]                                             # the handle
        if x // 10 == 1 and k >= 8:
            return NAVY[3]                                             # open a crack
        return GREY[0] if k < 4 else GREY[1]
    im = Image.new("RGBA", (W + 2, 40))
    ImageDraw.Draw(im).rectangle((3, 37, W + 1, 39), fill=SHADE)
    im.alpha_composite(_stage(W + 2, 40, 34, lambda st: st.block(chamfer(0, W - 1, 0, 5, 1), 0, 28, lambda x, y: PALE if y < 2 else GREY[0], side),
                              ({c: NAVY[2] for c in (PALE, GREY[0], GREY[1], GREY[2])}, {PALE: GREY[0]})))
    return im


def captain(v2=True):
    """the captain's chair: a high seat on a post, arms, a padded back, facing the windows (seen from behind and above)"""
    if not v2:
        im = Image.new("RGBA", (18, 28))
        g = ImageDraw.Draw(im)
        g.rectangle((7, 16, 10, 27), fill=GREY[1])
        g.rectangle((2, 2, 15, 16), fill=NAVY[1])
        return im
    seat, seat2, seat3 = (98, 98, 123), (65, 74, 106), (41, 49, 90)

    def go(st):
        st.block(chamfer(7, 10, 9, 12, 1), 0, 12, GREY[0], lambda x, z, f: PALE if f == "l" else GREY[2] if f == "r" else GREY[1])
        st.block(chamfer(2, 15, 2, 13, 3), 12, 16, lambda x, y: (156, 180, 222) if y < 4 or x < 4 else seat,
                 lambda x, z, f: seat if f == "l" else seat3 if f == "r" else seat2)
        st.block(chamfer(2, 15, 12, 14, 1), 16, 30, lambda x, y: (156, 180, 222),
                 lambda x, z, f: seat if f == "l" else seat3 if f == "r" else (seat if z > 26 else seat2))
        for x in (1, 16):                                              # the arms
            st.block(chamfer(x, x + 1, 4, 12, 0), 16, 20, PALE, lambda X, z, f: GREY[1])
    im = Image.new("RGBA", (20, 40))
    ImageDraw.Draw(im).ellipse((3, 34, 17, 39), fill=SHADE)
    im.alpha_composite(_stage(20, 40, 24, go, ({c: seat3 for c in (seat, seat2, (156, 180, 222))}, {(156, 180, 222): (156, 180, 222)})))
    return im


def chartrack(v2=True):
    """a wall rack of rolled charts, two squares wide: pigeonholes, each with a roll's end showing"""
    im = Image.new("RGBA", (32, 22))
    g = ImageDraw.Draw(im)
    g.rectangle((0, 0, 31, 19), fill=WOOD[1])
    for i in range(4):
        for j in range(2):
            x, y = 2 + i * 7, 2 + j * 9
            g.rectangle((x, y, x + 5, y + 6), fill=WOOD[3] if v2 else WOOD[2])
            if v2:
                g.ellipse((x, y + 1, x + 5, y + 6), fill=(238, 230, 205))
                g.ellipse((x + 2, y + 3, x + 3, y + 4), fill=(189, 172, 139))
                g.point((x + 1, y + 2), fill=WHITE)
            else:
                g.rectangle((x + 1, y + 1, x + 4, y + 5), fill=(238, 230, 205))
    if v2:
        g.line((0, 0, 31, 0), fill=WOOD[0])
        g.line((0, 0, 0, 19), fill=WOOD[0])
        g.line((31, 0, 31, 19), fill=WOOD[3])
        g.line((0, 19, 31, 19), fill=WOOD[3])
        g.rectangle((2, 20, 31, 21), fill=SHADE)
    return im


def trays(v2=True):
    """a stack of canteen trays on the counter's end: eight trays, their rims seen from above"""
    im = Image.new("RGBA", (16, 18))
    g = ImageDraw.Draw(im)
    if not v2:
        g.rectangle((1, 6, 14, 15), fill=(205, 106, 98))
        return im
    g.rectangle((2, 15, 15, 17), fill=SHADE)
    for k in range(8):
        y = 14 - k
        g.line((1, y, 14, y), fill=(156, 65, 82) if k % 2 else (205, 106, 98))
    g.rectangle((1, 2, 14, 7), fill=(222, 139, 123))
    g.rectangle((3, 3, 12, 6), fill=(205, 106, 98))
    g.line((1, 2, 14, 2), fill=(238, 180, 164))
    g.line((14, 2, 14, 14), fill=(123, 49, 65))
    return im


ALL = [("shrink-wrapped stock", wrapped), ("grating", lambda v: grating(2, v)), ("tool rack", toolrack), ("lockers", lambda v: lockers(3, v)),
       ("captain's chair", captain), ("chart rack", chartrack), ("trays", trays)]
