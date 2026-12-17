"""
Gym badge icon mockups for Tosa's eight Gyms. Nothing here writes to the game.

Same format as graphics/trainer_card/badges.png: 16x16 each, one shared 16-colour palette, black
outline, light from the top left. Fills are drawn on a 14x14 grid; the outline is added per layer.

usage (repo root): .venv/bin/python -B dev_scripts/gym_badges/badges.py
"""
import os, sys
from PIL import Image, ImageDraw, ImageFont

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, "mockups")

# index, letter, colour (GBA 5-bit steps)
PAL = [(".", (136, 96, 112)), ("K", (0, 0, 0)), ("W", (248, 248, 248)), ("L", (208, 208, 216)),
       ("M", (160, 160, 176)), ("y", (248, 216, 96)), ("Y", (224, 160, 48)), ("B", (144, 88, 40)),
       ("p", (240, 152, 208)), ("P", (184, 72, 152)), ("R", (216, 64, 56)), ("g", (112, 192, 88)),
       ("G", (40, 112, 72)), ("b", (128, 200, 248)), ("U", (56, 112, 192)), ("D", (104, 104, 128))]
IDX = {c: i for i, (c, _) in enumerate(PAL)}
# the same drawings in the five tones of the Hoenn badges
GREY = {"W": 248, "L": 208, "M": 176, "D": 120, "y": 248, "Y": 208, "B": 120, "p": 248, "P": 176,
        "R": 120, "g": 208, "G": 120, "b": 208, "U": 120, "K": 0, ".": 0}

DISC_BLUE = """
.....bbbb.....
...bbUUUUbb...
..bUUUUUUUUb..
.bUUUUUUUUUUU.
.bUUUUUUUUUUU.
bUUUUUUUUUUUUU
bUUUUUUUUUUUUU
bUUUUUUUUUUUUU
bUUUUUUUUUUUUU
.bUUUUUUUUUUU.
.bUUUUUUUUUUU.
..bUUUUUUUUU..
...UUUUUUUU...
.....UUUU.....
"""

A = {}   # first idea per Gym
B = {}   # second idea per Gym

A["Orchid"] = ["""
.....WppP.....
....WWpppP....
....WppppP....
.WWpPWppPPppP.
WWpppPppPppppP
WppppPyYPppppP
WpppPRyYRPpppP
.PPPPRRRRPPPP.
..WpPPRRPPpP..
.WppPPRRPPppP.
.WppP.RR.PppP.
.WpP......ppP.
..P........P..
"""]
B["Dew"] = ["""
...GGGG.......
..GG..GG...gg.
..G....G..WggG
.WggggggG..gGG
.WgggggGG.gGG.
.WggggggGgGG..
.WgggggGGGG...
.WggggggGG....
.WgggggGG.....
.WggggggG.....
.GGGGGGGG.....
"""]
A["Title"] = ["""
....yyyyyy....
...yRRRRRRY...
..yRRRWWRRRY..
RRyRRRWWRRRBRR
RRyWWWWWWWWBRR
RRyRWWWWWWRBRR
RRyRRWWWWRRBRR
RRyRWWWWWWRBRR
..yRWWRRWWRB..
...YRRRRRRB...
....YBBBBB....
"""]
B["Fist"] = ["""
..WyyWyyWyy...
.WyyYyyYyyYy..
.yyyYyyYyyYyY.
.yyYByYByYByY.
.yyyyyyyyYYyB.
.WyyyyyyyyYYB.
.yYYBByyyyYB..
..yyyyBBYYB...
..WLLLLLLMM...
..WWLLLLLMD...
..RRRRRRRRR...
..WLLLLLLMD...
...LLLLMMM....
"""]
A["Purr"] = ["""
.yy........yY.
.yWy......yYB.
.yWyyyyyyyYYB.
.yWyyyyyyyyYB.
yWyyBByyBByyYB
yWyyBByyBByyYB
yyBByyyyyyBBYB
yyBByBBBByBBYB
yyyyBBBBBByyYB
yyyyBBBBBByyYB
.yyyyBBBByyYB.
..YYyyyyyYYB..
...BYYYYYBB...
"""]
B["Bell"] = ["""
.....RRRR.....
....RR..RR....
..RRRRRRRRRR..
...yyyyyyyY...
..yWWyyyyyYY..
.yWWyyyyyyyYY.
.yWyyyyyyyyYB.
.BBBBBBBBBBBB.
.yyyyyyyyyyYB.
.yyyyyBByyyYB.
..yyyyBByyYB..
...YYYBBYYB...
....YYBBBB....
"""]
A["Mangrove"] = ["""
....ggggG.....
..ggWggggGG...
.ggWggggGgGGG.
gggggGggggggGG
gggGggggGggGGG
.GGGgGGGgGGGG.
...GGYYBGGG...
.....YYB......
....YYYBB.....
..YYBYYBYYB...
.YYB.YYB.YYBB.
.YB..YYB...YB.
bWbbbbbbbbbbbU
.UUUUUUUUUUUU.
"""]
B["Sampan"] = ["""
..........yY..
.........yYB..
........yY....
.......yY.....
Y.....yY.....Y
YY...yY.....YY
YYYYyYYYYYYYYB
WyyyyyyyyyyyYB
.YYYYYYYYYYYB.
..BBBBBBBBBB..
bWbbbbWbbbbbbU
UUbbUUUUbbUUUU
..UUUUUUUUUU..
"""]
A["Grid"] = [DISC_BLUE, """
.......Wyyy...
......Wyyy....
.....Wyyy.....
....Wyyy......
...Wyyyyyyy...
...yyyyyyY....
.....yyyY.....
.....yyY......
....yyY.......
....yY........
...yY.........
...Y..........
"""]
B["Lamp"] = ["""
....yyyyyy....
..yyWWyyyyYY..
..yWWyyyyyyY..
.yyWyyyyyyyYY.
.yyyBBBBBByYY.
.yyyyByyByyYY.
..yyyByyByYY..
..YyyByyByYY..
...YyByyBYY...
....LLLLMM....
....DDDDDD....
....LLLLMM....
.....DDDD.....
"""]
A["Fathom"] = ["""
.....yyyy.....
...yyWWyyYY...
..yWyBBBByYB..
..yyBWWbbBYB..
.YyBWWbbbUBYB.
.YyBWbbbbUBYB.
.YyBbbbbUUBYB.
..yyBbbUUBYB..
..yyYBBBBYYB..
...YYyyyYYB...
..yWyyyyyyYB..
.yWyBBBBBByYB.
.YYYYYYYYYBBB.
"""]
B["Pearl"] = ["""
....bbbbbU....
..bWbbUbbUbU..
.bWbUbbUbbUbU.
.WbbUbbUbbUbU.
WbbUbbbUbbbUbU
WbbUbbbUbbbUbU
WbbUbbbUbbbUbU
.WbbUbbUbbUbU.
.bbbUbbUbbUUU.
..bbbUbUbUUU..
..bbbbUUUUUU..
.bbbbUUUUUUUU.
.UUUUUUUUUUUU.
""", """
..............
..............
..............
..............
..............
..............
......WW......
.....WWWL.....
.....WWLL.....
......LM......
..............
..............
..............
"""]
A["Lunch"] = ["""
.....WWWL.....
....WWWWLL....
...WWWWWWLL...
...WLWWWWLL...
..WWWWWWWLLL..
..WWWWLWWWLL..
.WWWWWWWWWLLL.
.WWLWWWWWLWLL.
WWWWgGGGGGLLLM
WWWWgGGGGGLLLM
WLWWGGGGGGLLMM
LWWWGGGGGGLLMM
.LLLGGGGGGMMM.
"""]
B["Pass"] = ["""
......yY......
.....yYYB.....
......YB......
..WWWWDDWWWL..
..WUUUUUUUUL..
..WUUUUUUUUL..
..WWWWWWWWWL..
..WyyyWDDDWL..
..WyyyWWWWWL..
..WRRRWDDDWL..
..WRRRWWWWWM..
..LLLLLLLLLM..
"""]
A["Icebox"] = ["""
......WW......
....WWWWWW....
..WWWWbbWWWW..
WWWWbbWWbbWWWW
bbWWWWbbWWWWUU
bWbbWWWWWWUUbU
bWbWbbWWUUbUbU
bWbWbWbUbUbUbU
bWbWbWbUbUbUbU
bWbWbWbUbUbUbU
bbbWbWbUbUbUUU
..bbbWbUbUUU..
....bbbUUU....
......bU......
"""]
B["Frost"] = ["""
......Wb......
......Wb......
.....WWbb.....
WWWb.WWbb.WbbU
.WWWbWWbbWbbU.
..WWWWWbbbbU..
...WWWWWbbU...
...WbWWWUbU...
..WbbbbUUUUU..
.WbbUbbUUbUUU.
WbbU.bbUU.bUUU
.....bbUU.....
......bU......
......bU......
"""]

GYMS = [("1 Timah", "Hana, Grass"), ("2 Faber", "Meru, Fighting"), ("3 Bura", "Maria, Cats"), ("4 Moongrove", "Tork, Ground"),
        ("5 Senoko", "Mo, Electric"), ("6 Corral", "Marina, Water"), ("7 Changu", "Larry, Normal"), ("8 Inka", "Frea, Ice")]


def render(layers, name=""):
    im = Image.new("P", (16, 16), 0)
    im.putpalette([v for _, c in PAL for v in c])
    px = im.load()
    for L in layers:
        rows = L.strip("\n").split("\n")
        assert len(rows) <= 14 and all(len(r) == 14 for r in rows), (name, len(rows), [(i, len(r)) for i, r in enumerate(rows) if len(r) != 14])
        oy = 1 + (14 - len(rows)) // 2
        cells = {(x + 1, y + oy): IDX[c] for y, r in enumerate(rows) for x, c in enumerate(r) if c != "."}
        for (x, y) in cells:
            for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
                if (x + dx, y + dy) not in cells:
                    px[x + dx, y + dy] = 1
        for (x, y), v in cells.items():
            px[x, y] = v
    return im


def rgba(im, grey=False):
    out = Image.new("RGBA", im.size)
    o, p = out.load(), im.load()
    for y in range(im.height):
        for x in range(im.width):
            i = p[x, y]
            if i:
                c, col = PAL[i]
                o[x, y] = ((GREY[c],) * 3 if grey else col) + (255,)
    return out


def strip(S):
    im = Image.new("P", (128, 16), 0)
    im.putpalette([v for _, c in PAL for v in c])
    for k, (n, L) in enumerate(S.items()):
        im.paste(render(L, n), (k * 16, 0))
    return im


def font(s, bold=False):
    return ImageFont.truetype("/System/Library/Fonts/Helvetica.ttc", s, index=1 if bold else 0)


def sheet():
    Z, CW, X0 = 7, 148, 20
    rows = [("Idea A", A, False), ("Idea B", B, False)]
    W = X0 * 2 + CW * 8
    RH = 16 * Z + 78
    im = Image.new("RGB", (W, 70 + RH * 2 + 4), (232, 230, 220))
    d = ImageDraw.Draw(im)
    for k, (g, l) in enumerate(GYMS):
        cx = X0 + k * CW + CW // 2
        d.text((cx, 16), g, fill=(24, 24, 40), font=font(17, True), anchor="mt")
        d.text((cx, 38), l, fill=(90, 90, 110), font=font(14), anchor="mt")
    for r, (t, S, g) in enumerate(rows):
        y = 70 + r * RH
        d.line((X0, y, W - X0, y), fill=(190, 188, 178))
        for k, (n, L) in enumerate(S.items()):
            b = rgba(render(L, n), g)
            cx = X0 + k * CW + CW // 2
            big = b.resize((16 * Z, 16 * Z), 0)
            im.paste(big, (cx - 8 * Z, y + 14), big)
            d.text((cx, y + 14 + 16 * Z + 10), "%s  %s Badge" % (t[-1], n), fill=(24, 24, 40), font=font(14, True), anchor="mt")
            im.paste(b, (cx - 8, y + 14 + 16 * Z + 30), b)
    return im


def permit(S, grey=False):
    sys.path.insert(0, os.path.join(HERE, "..", "orchid_ui"))
    import mock_permit as P, mock_card as M, card_ext as C
    ims = [rgba(render(L, n), grey) for n, L in S.items()]
    C.badge_rgba = lambda i: ims[i]
    return P.render(dict(M.CHAMP, stars=2), "front").convert("RGB")


if __name__ == "__main__":
    os.makedirs(OUT, exist_ok=True)
    strip(A).save(os.path.join(OUT, "badges_a.png"))
    strip(B).save(os.path.join(OUT, "badges_b.png"))
    sheet().save(os.path.join(OUT, "sheet.png"))
    shots = [("A, colour", permit(A)), ("B, colour", permit(B)), ("A, silver", permit(A, True)), ("B, silver", permit(B, True))]
    im = Image.new("RGB", (984, 704), (232, 230, 220))
    d = ImageDraw.Draw(im)
    for i, (t, s) in enumerate(shots):
        x, y = 8 + (i % 2) * 488, 8 + (i // 2) * 350
        d.text((x + 2, y), t, fill=(24, 24, 40), font=font(15, True))
        im.paste(s.resize((480, 320), 0), (x, y + 20))
    im.save(os.path.join(OUT, "permits.png"))
    print("ok")
