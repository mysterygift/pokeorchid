"""The wind you can see on the sea turbine's beam: a streak in three frames (coming, full, going), 16 x 32, in the splash's palette.

Run from the repo root: gust_art.py SHEET.png [--write]. The sheet shows the first pass over the second, on the sea; --write puts the second in
graphics/field_effects/pics/gust_streak.png.
"""
import sys
from math import sin, pi
from PIL import Image

OUT = "graphics/field_effects/pics/gust_streak.png"
PAL = [tuple(map(int, l.split())) for l in open("graphics/field_effects/palettes/general_0.pal").read().split("\n")[3:19]]
W, PALE, MID, DEEP = 4, 5, 6, 7                         # white, then three steps into the sea's blue


def first():
    """a plain line, one tone, the same width all the way"""
    fs = []
    for a, b in ((0, 14), (4, 31), (18, 31)):
        q = {}
        for y in range(a, b + 1): q[4 + y // 5, y] = W; q[5 + y // 5, y] = W
        fs.append(q)
    return fs


def second():
    """the streak bends like the air round the tower, is thin and blue where it has been, thick and white at the front, and ends in a curl that opens
    towards the camera; a second, shorter thread runs beside it, farther off and so paler"""
    xs = [2] * 2 + [3] * 3 + [4] * 4 + [5] * 6 + [6] * 7 + [7] * 4                    # a smooth bow: the runs lengthen, then shorten
    path = [(x, y) for y, x in enumerate(xs)] + [(8, 26), (9, 27), (10, 27), (11, 27), (12, 26), (12, 25), (11, 24), (10, 24)]
    far = [(x, y + 5) for y, x in enumerate([10] * 3 + [11] * 5 + [12] * 6)]
    fs = []
    for a, b in ((0, .5), (.08, 1.0), (.55, 1.0)):
        q = {}
        n = len(far)
        for i, (x, y) in enumerate(far):
            t = i / (n - 1)
            if a <= t * .8 + .1 <= b: q[round(x), y] = DEEP if t < .45 else MID
        n = len(path)
        for i, (x, y) in enumerate(path):
            t = i / (n - 1)
            if not a <= t <= b: continue
            u = (t - a) / (b - a)                         # 0 at the tail, 1 at the front
            q[round(x), y] = DEEP if u < .18 else MID if u < .38 else PALE if u < .58 else W
            if .5 < u < .9 and y < 26: q[round(x) + 1, y] = MID if u < .62 else PALE       # the side away from the light
        fs.append(q)
    return fs


def strip(fs):
    im = Image.new("P", (16 * len(fs), 32), 0); im.putpalette([c for p in PAL for c in p] + [0] * (768 - 48))
    for i, q in enumerate(fs):
        for (x, y), v in q.items():
            assert 0 <= x < 16 and 0 <= y < 32, (x, y)
            im.putpixel((i * 16 + x, y), v)
    return im


if __name__ == "__main__":
    sea = Image.open("dev_scripts/power_plant/mockups/map_outside_before.png").convert("RGB").crop((600, 800, 660, 840))
    out = Image.new("RGB", (60, 84), (30, 34, 44))
    for r, fs in enumerate((first(), second())):
        out.paste(sea, (0, r * 42)); im = strip(fs)
        m = Image.frombytes("L", im.size, bytes(255 if v else 0 for v in im.tobytes())); out.paste(im.convert("RGB"), (6, r * 42 + 4), m)
    out.resize((60 * 10, 84 * 10), 0).save(sys.argv[1])
    if "--write" in sys.argv: strip(second()).save(OUT, bits=4)
