"""New art for G3 (City Hall) and G4 (the library), each drawn twice: V1 (first pass) and V2 (perspective, colour and
shading pass). Everything else on the sheets is vanilla or already in the game.

Light comes from the top left. No black outlines: the darkest tone of each piece's own ramp, on the right and the foot.
"""
from PIL import Image, ImageDraw

from common import sign_letters

# Rustboro palette 11, the stone of the Devon building (vanilla colours only)
ST = dict(white=(255, 255, 255), hi=(238, 230, 189), stone=(213, 213, 189), mid=(180, 180, 148), dk=(156, 156, 123),
          g1=(131, 131, 139), g2=(98, 98, 123), g3=(65, 74, 106), ink=(41, 49, 90), tan=(222, 213, 172),
          tan2=(189, 172, 106), tan3=(172, 148, 98))


def _px(im):
    return im.load()


def _set(px, pts, c):
    for x, y in pts:
        px[x, y] = c + (255,)


# ------------------------------------------------------------------------------------------- the orchid crest
# Vanda Miss Joaquim, Singapore's national flower: a dorsal petal, two petals each side and a long lip, on a medallion.
_ORCHID = [
    # Vanda Miss Joaquim, 8 px wide so it sits on the disc's centre (7.5): the top sepal, two petals, the lip (tan)
    # and the two lower sepals
    "..WWWW..",
    "WW.WW.WW",
    "WWWWWWWW",
    ".WWttWW.",
    "WW.tt.WW",
    "W..tt..W",
]


def _disc(cx, cy, rx, ry, x, y):
    return ((x - cx) / rx) ** 2 + ((y - cy) / ry) ** 2


def crest(base, version):
    """The City Hall crest on the 16x16 cell `base` (Devon's roof lip with the statue taken off). version 1 or 2."""
    im = base.copy()
    px = im.load()
    cx, cy, rx, ry = 7.5, 7.0, 6.0, 5.2
    face = [(x, y) for y in range(16) for x in range(16) if _disc(cx, cy, rx, ry, x, y) <= 1]
    fx, fy = 4, 4
    flower = {(fx + i, fy + j): ch for j, row in enumerate(_ORCHID) for i, ch in enumerate(row) if ch != "."}
    if version == 1:
        for x, y in face:
            px[x, y] = ST["dk"] + (255,)
        for x, y in face:
            if _disc(cx, cy, rx, ry, x, y) > 0.72:
                px[x, y] = ST["g3"] + (255,)
        for (x, y), ch in flower.items():
            px[x, y] = (ST["white"] if ch == "W" else ST["tan2"]) + (255,)
        return im
    # V2: a raised disc seen a little from above. Its thickness shows below (darkest at the foot), the rim is lit on
    # the top left and dark on the bottom right, it throws a 1 px shadow on the wall along its foot and right side,
    # and the flower is carved in relief: lit tops, a shade step on its lower right, a shadow on the disc.
    side = [(x, y) for y in range(16) for x in range(16)
            if _disc(cx, cy + 1.2, rx, ry, x, y) <= 1 and (x, y) not in face]
    wall_sh = [(x, y) for y in range(16) for x in range(16)
               if _disc(cx + 1, cy + 1.6, rx, ry, x, y) <= 1 and (x, y) not in face and (x, y) not in side]
    for x, y in wall_sh:
        r, g, b, _ = px[x, y]
        px[x, y] = (ST["g2"] if r + g + b < 420 else ST["mid"]) + (255,)
    for x, y in side:
        px[x, y] = (ST["g2"] if x <= cx + 2 else ST["g3"]) + (255,)
    for x, y in face:
        px[x, y] = ST["dk"] + (255,)
    for x, y in face:
        d = _disc(cx, cy, rx, ry, x, y)
        if d > 0.68:
            lit = (x - cx) * 0.8 + (y - cy) < 0
            px[x, y] = (ST["mid"] if lit else ST["g1"]) + (255,)
    for (x, y) in flower:
        sx, sy = x + 1, y + 1
        if (sx, sy) not in flower and (sx, sy) in face:
            px[sx, sy] = ST["g1"] + (255,)
    for (x, y), ch in flower.items():
        below, right = (x, y + 1) in flower, (x + 1, y) in flower
        if ch == "t":
            c = ST["tan2"] if below else ST["tan3"]
        else:
            # petals white; only the lowest pixel of a petal with nothing to its right takes the shade step, so the
            # flower stays whole and centred and the light still reads from the top left
            c = ST["stone"] if (not below and not right) else ST["white"]
        px[x, y] = c + (255,)
    return im


# ------------------------------------------------------------------------------------------- white stone (option C)
WHITE_STONE = {
    # Rustboro pal 11 stone and tan, onto the whites and greys of Rustboro pal 10 (vanilla), for Singapore's white
    # colonial City Hall. Navy and glass stay.
    (213, 213, 189): (255, 255, 255),
    (180, 180, 148): (222, 222, 222),
    (156, 156, 123): (172, 180, 189),
    (238, 230, 189): (255, 255, 255),
    (222, 213, 172): (222, 222, 222),
    (189, 172, 106): (172, 180, 189),
    (172, 148, 98): (139, 148, 156),
}

RED_BRICK = {
    # Rustboro pal 11 stone onto the terracotta ramp of Tosa Port pal 9 (already in Bura's tileset), for the red brick of
    # Singapore's old National Library on Stamford Road. Trims go to the same palette's creams.
    (213, 213, 189): (230, 139, 98),
    (180, 180, 148): (189, 106, 82),
    (156, 156, 123): (123, 98, 65),
    (238, 230, 189): (246, 230, 172),
    (222, 213, 172): (246, 230, 172),
    (189, 172, 106): (222, 180, 115),
    (172, 148, 98): (197, 131, 65),
}


def recolour(im, mapping, box=None):
    out = im.copy()
    px = out.load()
    x0, y0, x1, y1 = box or (0, 0, out.width, out.height)
    for y in range(y0, y1):
        for x in range(x0, x1):
            c = px[x, y]
            if c[3] and c[:3] in mapping:
                px[x, y] = mapping[c[:3]] + (c[3],)
    return out


# =========================================================================================== City Hall, inside
# Colours are the Lilycove Museum's own (palettes 6-8, vanilla), so the pieces sit in its frames and walls.
LM = dict(
    gold_hi=(255, 238, 90), gold=(197, 189, 57), gold_dk=(115, 98, 0), gold_md=(156, 139, 0),
    white=(255, 255, 255), cream=(255, 238, 197), paper=(255, 255, 238), grey1=(230, 230, 230), grey2=(197, 197, 197),
    grey3=(139, 139, 139), grey4=(82, 82, 82), red=(230, 74, 24), navy=(65, 74, 106),
    skin=(255, 205, 213), skin2=(255, 180, 172), skin3=(255, 156, 131), green=(90, 148, 74), green2=(139, 197, 131),
    green3=(205, 230, 180), blue=(74, 90, 197), blue2=(148, 164, 238), blue3=(197, 205, 246), brown=(115, 98, 0),
    orange=(255, 139, 90), sage=(156, 189, 172), sage2=(115, 148, 131), sage3=(74, 106, 90),
    wall=(230, 230, 139), wall_dk=(205, 180, 98), wall_dk2=(123, 98, 41),
)


def grid_art(rows, cmap, w=None, h=None):
    """Pixel art from strings: each character a key of cmap ('.' and ' ' transparent)."""
    h = h or len(rows)
    w = w or max(len(r) for r in rows)
    im = Image.new("RGBA", (w, h), (0, 0, 0, 0))
    px = im.load()
    for y, row in enumerate(rows):
        for x, ch in enumerate(row):
            if ch in cmap and x < w and y < h:
                px[x, y] = cmap[ch] + (255,)
    return im


GLYPHS = [  # the small sign letters (dev_scripts/station_dungeon/round2.py)
    ["111", "1..", "11.", "..1", "11."], ["1.1", "1.1", "111", "..1", "..1"],
    ["111", "..1", ".1.", "1..", "1.1"], ["11.", "1.1", "111", "1..", "1.."],
    [".1.", "1.1", "1.1", ".11", "..1"], ["1..", "11.", "1.1", "1.1", "111"],
]


def glyphs(px, x, y, word, col, step=4):
    for gi in word:
        for gy, line in enumerate(GLYPHS[gi % 6]):
            for gx, ch in enumerate(line):
                if ch == "1":
                    px[x + gx, y + gy] = col + (255,)
        x += step
    return x


def letters(px, x, y, word, col):
    """Writes letters of the invented alphabet (5 x 7, sign_font.txt) at 1 px; returns the x after the last."""
    font = sign_letters()
    for ch in word:
        g = font[ch]
        for gy, line in enumerate(g):
            for gx, c in enumerate(line):
                if c == "#":
                    px[x + gx, y + gy] = col + (255,)
        x += len(g[0]) + 1
    return x


def _shadow(im, base, col, dx=1, dy=1):
    """A 1 px wall shadow: where the piece is opaque, darken the base 1 px down and right of it."""
    out = base.copy()
    a = im.load()
    o = out.load()
    for y in range(im.height):
        for x in range(im.width):
            if a[x, y][3] and 0 <= x + dx < im.width and 0 <= y + dy < im.height and not a[x + dx, y + dy][3]:
                o[x + dx, y + dy] = col + (255,)
    out.alpha_composite(im)
    return out


# ------------------------------------------------------------------ portraits (single frame on the wall, 16 x 16)
PORTRAITS = [  # hair, suit, background, sash
    (LM["grey2"], LM["navy"], LM["green"], None),
    (LM["brown"], LM["blue"], LM["sage2"], LM["red"]),
    (LM["grey4"], LM["grey4"], LM["green"], None),
    (LM["white"], LM["navy"], LM["sage2"], LM["gold"]),
    (LM["gold_dk"], LM["red"], LM["green"], None),
]


def portrait(i, version, wall):
    """A past mayor in Lilycove's single gold frame. `wall` is the 16x16 wall cell it hangs on."""
    hair, suit, bg, sash = PORTRAITS[i]
    frame = [
        "dddddddddddddd",
        "dllllllllllllw",
        "dl..........lw",
        "dl..........lw",
        "dl..........lw",
        "dl..........lw",
        "dl..........lw",
        "dl..........lw",
        "dl..........lw",
        "dl..........lw",
        "dl..........lw",
        "dllllllllllllw",
        "dwwwwwwwwwwwww",
    ]
    f = grid_art(frame, {"d": LM["gold_dk"], "l": LM["gold_hi"], "w": LM["white"]})
    pic = Image.new("RGBA", (10, 9), bg + (255,))
    if version == 1:
        bust = [
            "...hhhh...",
            "..hffffh..",
            "..hffffh..",
            "...ffff...",
            "....ff....",
            ".ssssssss.",
            "ssssssssss",
            "ssssssssss",
            "ssssssssss",
        ]
        cm = {"h": hair, "f": LM["skin"], "s": suit}
    else:
        # V2: lit from the left: hair with a light top, face with a shade on the right and under the chin,
        # shoulders round with a dark right side, a white collar and the sash if any
        bust = [
            "...HHhh...",
            "..hFfffh..",
            "..hFffeh..",
            "...ffee...",
            "....ee....",
            ".SscWcsss.",
            "SSsscWsssk",
            "SsssWsssskk",
            "Sssssssskk",
        ]
        dark = tuple(max(0, c - 40) for c in suit)
        lite = tuple(min(255, c + 40) for c in suit)
        cm = {"h": hair, "H": tuple(min(255, c + 50) for c in hair), "f": LM["skin"], "F": LM["white"],
              "e": LM["skin2"], "s": suit, "S": _nearest(lite), "k": _nearest(dark), "c": LM["white"],
              "W": sash or LM["white"]}
    b = grid_art(bust, cm, 10, 9)
    pic.alpha_composite(b, (0, 0))
    f.alpha_composite(pic, (2, 2))
    cell = wall.copy()
    if version == 2:
        return _place(cell, f, 1, 1, shadow=LM["wall_dk"])
    cell.alpha_composite(f, (1, 1))
    return cell


def _nearest(c):
    """Snap a colour to the nearest one in the museum's palettes, so shading never adds colours."""
    pool = list(LM.values())
    return min(pool, key=lambda p: sum((a - b) ** 2 for a, b in zip(p, c)))


def _place(cell, piece, x, y, shadow=None):
    if shadow:
        a = piece.load()
        o = cell.load()
        for yy in range(piece.height):
            for xx in range(piece.width):
                if a[xx, yy][3]:
                    for sx, sy in ((xx + 1, yy + 1),):
                        tx, ty = x + sx, y + sy
                        if 0 <= tx < cell.width and 0 <= ty < cell.height and \
                                not (0 <= sx < piece.width and 0 <= sy < piece.height and a[sx, sy][3]):
                            o[tx, ty] = shadow + (255,)
    cell.alpha_composite(piece, (x, y))
    return cell


# ------------------------------------------------------------------ the petition's result (2 x 2 cells on the wall)
def certificate(version, wall2x2):
    """The petition's result, framed: a page of writing in the invented script, two signatures and the city's red
    seal, in the gold frame of Lilycove's big paintings. wall2x2: the 32x32 wall it hangs on."""
    cell = wall2x2.copy()
    W, H = 26, 22
    f = Image.new("RGBA", (W, H), (0, 0, 0, 0))
    d = ImageDraw.Draw(f)
    d.rectangle([0, 0, W - 1, H - 1], fill=LM["gold_dk"] + (255,))
    d.rectangle([1, 1, W - 2, H - 2], fill=LM["gold_hi"] + (255,))
    d.rectangle([2, 2, W - 3, H - 3], fill=LM["gold"] + (255,) if version == 2 else LM["gold_hi"] + (255,))
    d.rectangle([3, 3, W - 4, H - 4], fill=LM["paper"] + (255,))
    px = f.load()
    if version == 2:
        # lit frame: light top and left, darker right and foot; the page a shade darker at its foot
        for x in range(1, W - 1):
            px[x, 1] = LM["white"] + (255,)
            px[x, H - 2] = LM["gold_md"] + (255,)
        for y in range(1, H - 1):
            px[1, y] = LM["white"] + (255,)
            px[W - 2, y] = LM["gold_md"] + (255,)
        for x in range(3, W - 3):
            px[x, H - 4] = LM["cream"] + (255,)
        for y in range(3, H - 3):
            px[W - 4, y] = LM["cream"] + (255,)
    ink = LM["grey4"] if version == 2 else LM["grey3"]
    letters(px, 5, 4, "kvo", ink)                # the heading, in the invented alphabet
    for row, word in ((13, (2, 4, 0, 1)), (16, (5, 1, 2))):
        x = 5
        for gi in word:
            for gx in range(3):
                px[x + gx, row] = LM["grey3"] + (255,)   # lines of small writing, too small for letters
            x += 4
    # two signatures and the seal
    for x, y in ((6, 18), (7, 17), (8, 18), (9, 17), (11, 18), (12, 17)):
        px[x, y] = LM["blue"] + (255,)
    seal = ["..rr..", ".rRRr.", "rRrrRr", ".rRRr.", "..rr.."] if version == 2 else \
        ["..rr..", ".rrrr.", "rrrrrr", ".rrrr.", "..rr.."]
    sm = grid_art(seal, {"r": LM["red"], "R": LM["orange"]})
    f.alpha_composite(sm, (17, 13))
    if version == 2:
        return _place(cell, f, 3, 3, shadow=LM["wall_dk"])
    cell.alpha_composite(f, (3, 3))
    return cell


# ------------------------------------------------------------------ the Permit desk's placard (1 cell, on a counter)
def placard(version, counter):
    """A little stand on the counter top with two letters of the invented alphabet (it means 'Permits')."""
    cell = counter.copy()
    if version == 1:
        p = grid_art(["dddddddddddddd"] + ["dwwwwwwwwwwwwd"] * 9 + ["dddddddddddddd"],
                     {"d": LM["navy"], "w": LM["white"]})
        letters(p.load(), 2, 2, "kt", LM["blue"])
        cell.alpha_composite(p, (1, 3))
        return cell
    # V2: an angled plate on a foot, seen from above: the face leans back, so its top edge is lit and thin, its foot
    # is a darker strip, and it throws a short shadow on the counter
    p = grid_art([".wwwwwwwwwwww."] + ["wBBBBBBBBBBBBn"] * 9 + ["nnnnnnnnnnnnnn", ".kkkkkkkkkkkk."],
                 {"w": LM["white"], "B": LM["blue3"], "n": LM["navy"], "k": LM["grey3"]})
    letters(p.load(), 2, 2, "kt", LM["blue"])
    return _place(cell, p, 1, 3, shadow=LM["grey2"])


# ------------------------------------------------------------------ the washroom
def _toilet(version):
    """A toilet seen from the front and a little above, inside an open cubicle (12 px wide)."""
    if version == 1:
        rows = ["..gggggggg..", "..gwwwwwwg..", "..gggggggg..", "...gwwwwg...", "..gwwwwwwg..",
                "..gwggggwg..", "..gwwwwwwg..", "...gggggg...", "....gwwg....", "....gggg...."]
        return grid_art(rows, {"g": LM["grey3"], "w": LM["white"]})
    # V2: cistern lit on top, bowl an oval you look into (dark far rim), the pedestal darker on the right
    rows = ["..wwwwwwww..", "..WwwwwwwG..", "..GGGGGGGG..", "...wwwwww...", "..wWWWWWWw..",
            "..wGkkkkGw..", "..wwwwwwwG..", "...GwwwwG...", "....wwwG....", "....GGGG...."]
    return grid_art(rows, {"w": LM["white"], "W": LM["grey1"], "G": LM["grey2"], "k": LM["grey3"]})


def cubicle(version, wall_top, wall_bot, floor, open_=False):
    """One toilet cubicle seen from the front: a door 1 cell wide and 2 tall standing on the floor, partitions to each
    side. Returns a 16x48 image: the wall cell above, the door's top half on the wall foot, the door's foot on the floor."""
    im = Image.new("RGBA", (16, 48))
    im.alpha_composite(wall_top, (0, 0))
    im.alpha_composite(wall_bot, (0, 16))
    im.alpha_composite(floor, (0, 32))
    if version == 1:
        door = grid_art(
            ["kkkkkkkkkkkkkkkk"] + ["kddddddddddddddk"] * 24 + ["k..............k"] * 3,
            {"k": LM["sage3"], "d": LM["sage"]})
        px = door.load()
        if open_:
            for y in range(1, 25):
                for x in range(1, 15):
                    px[x, y] = LM["sage2"] + (255,)
            door.alpha_composite(_toilet(1), (2, 15))
        else:
            px[12, 13] = LM["red"] + (255,)
        im.alpha_composite(door, (0, 14))
        return im
    # V2: the partitions' top edges catch the light; the door face is lit at the left, dark at the right; a gap at
    # the foot shows the floor, with the shadow under the door; the lock shows red (engaged) or green (free)
    rows = ["wwwwwwwwwwwwwwww", "PsssssssssssssPk"]
    for y in range(22):
        rows.append("PdLdddddddddddDk" if y not in (0,) else "PDDDDDDDDDDDDDDk")
    rows += ["Pk............Pk", "Pk............Pk", "Pk............Pk", "kk............kk"]
    door = grid_art(rows, {"w": LM["white"], "s": LM["sage"], "P": LM["sage2"], "d": LM["sage"],
                           "L": LM["green3"], "D": LM["sage2"], "k": LM["sage3"]})
    px = door.load()
    if open_:
        # the door swung inwards: the back of the cubicle (shadowed at the top), the door seen edge-on at the right,
        # and the toilet against the back wall
        for y in range(2, 24):
            for x in range(1, 15):
                px[x, y] = (LM["sage3"] if y < 6 else LM["sage2"]) + (255,)
        for y in range(2, 26):
            px[13, y] = LM["green3"] + (255,)
            px[14, y] = LM["sage"] + (255,)
        door.alpha_composite(_toilet(2), (1, 14))
    else:
        for x, c in ((11, LM["grey3"]), (12, LM["red"])):
            px[x, 13] = c + (255,)
        px[11, 12] = LM["grey2"] + (255,)
    im.alpha_composite(door, (0, 12))
    o = im.load()
    for x in range(2, 14):                       # the shadow under the door, on the floor
        for y in (12 + 25, 12 + 26):
            r, g, b, a = o[x, y]
            o[x, y] = LM["grey2"] + (255,) if (r + g + b) > 600 else LM["grey3"] + (255,)
    return im


def vanity(version, wall_bot, floor):
    """A washroom counter with two basins, 2 cells wide: the counter top on the wall foot row, its front on the floor."""
    im = Image.new("RGBA", (32, 32))
    for x in (0, 16):
        im.alpha_composite(wall_bot, (x, 0))
        im.alpha_composite(floor, (x, 16))
    if version == 1:
        top = grid_art(["kkkkkkkkkkkkkkkkkkkkkkkkkkkkkkkk"] + ["kwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwk"] * 8 +
                       ["kggggggggggggggggggggggggggggggk"] * 7 + ["kkkkkkkkkkkkkkkkkkkkkkkkkkkkkkkk"],
                       {"k": LM["grey3"], "w": LM["white"], "g": LM["grey2"]})
        d = ImageDraw.Draw(top)
        for cx in (8, 24):
            d.ellipse([cx - 5, 2, cx + 5, 7], fill=LM["grey2"] + (255,), outline=LM["grey3"] + (255,))
        im.alpha_composite(top, (0, 8))
        return im
    # V2: a slab with its whole top seen (lit edge at the back, white top), a front face with a lip, dark at the
    # right and the foot; basins are ovals you look down into (dark far rim, lit near rim), taps at the back
    rows = ["gwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwg"]
    rows += ["gWWWWWWWWWWWWWWWWWWWWWWWWWWWWWWk"] * 8
    rows += ["wwwwwwwwwwwwwwwwwwwwwwwwwwwwwwwk"]
    rows += ["ggggggggggggggggggggggggggggggKk"] * 5
    rows += ["kkkkkkkkkkkkkkkkkkkkkkkkkkkkkkkk"]
    top = grid_art(rows, {"g": LM["grey2"], "w": LM["white"], "W": LM["grey1"], "k": LM["grey3"],
                          "K": LM["grey3"]})
    px = top.load()
    for cx in (8, 24):
        for y in range(1, 9):
            for x in range(cx - 6, cx + 7):
                d = ((x - cx) / 5.6) ** 2 + ((y - 4.6) / 3.4) ** 2
                if d <= 1:
                    far = y < 4.6
                    px[x, y] = (LM["grey2"] if d < 0.55 else (LM["grey3"] if far else LM["white"])) + (255,)
                    if d < 0.55 and far and d > 0.25:
                        px[x, y] = LM["grey3"] + (255,)
        for y in (0, 1):
            px[cx, y] = LM["grey3"] + (255,)
        px[cx, 2] = LM["grey4"] + (255,)
        px[cx - 1, 0] = LM["white"] + (255,)
    im.alpha_composite(top, (0, 6))
    o = im.load()
    for x in range(1, 33):                       # shadow along the foot and up the right side
        for y in (22,):
            if x < 32:
                r, g, b, a = o[x, y]
                o[x, y] = LM["grey2"] + (255,)
    return im


def mirror(version, wall2):
    """A mirror over the basins, 2 cells wide, on the wall (16 px tall)."""
    im = wall2.copy()
    if version == 1:
        m = grid_art(["kkkkkkkkkkkkkkkkkkkkkkkkkkkk"] + ["kbbbbbbbbbbbbbbbbbbbbbbbbbbk"] * 9 +
                     ["kkkkkkkkkkkkkkkkkkkkkkkkkkkk"], {"k": LM["grey3"], "b": LM["blue3"]})
        im.alpha_composite(m, (2, 3))
        return im
    rows = ["wwwwwwwwwwwwwwwwwwwwwwwwwwwk"]
    for y in range(9):
        r = list("wbbbbbbbbbbbbbbbbbbbbbbbbbBk")
        for gx in (5 + y // 2, 6 + y // 2, 16 + y // 2):  # one glint, two diagonal strokes
            if gx < 26:
                r[gx] = "W"
        rows.append("".join(r))
    rows.append("kkkkkkkkkkkkkkkkkkkkkkkkkkkk")
    m = grid_art(rows, {"w": LM["white"], "b": LM["blue3"], "B": LM["blue2"], "W": LM["white"], "k": LM["grey3"]})
    return _place(im, m, 2, 3, shadow=LM["sage2"])
