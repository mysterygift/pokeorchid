"""usage: .venv/bin/python -B dev_scripts/league_town/sheets.py   [--round1]   -> mockups/1 to 4"""
import os

from PIL import Image, ImageDraw, ImageFont

import building as B
import town as T

OUT = os.path.join(B.HERE, "mockups")
BG, FG, DIM = (32, 32, 44), (232, 232, 232), (160, 160, 176)
LOOKS = (("orange", "A. Hoenn's, as it was", "Ever Grande's orange, with a flat roof and a Poké Ball set into it"),
         ("copper", "B. Civic dome", "Pale stone and a copper dome, after Singapore's old Supreme Court"),
         ("red", "C. Red palace", "The same stone under two swept temple roofs, with dragons"),
         ("green", "D. Green palace", "As C, in green glaze"))


def font(n):
    return ImageFont.truetype("/System/Library/Fonts/Helvetica.ttc", n)


def stats(a):
    tiles, most = set(), 0
    for ty in range(a.h // 8):
        for tx in range(a.w // 8):
            t = tuple(tuple(a.px[ty * 8 + y][tx * 8 + x] or 0 for x in range(8)) for y in range(8))
            if any(map(any, t)):
                tiles.add(min(t, tuple(r[::-1] for r in t), t[::-1], tuple(r[::-1] for r in t[::-1]), key=repr))
                most = max(most, len({c for r in t for c in r if c}))
    return len(tiles), len({c for r in a.px for c in r if c})


def person():
    im = Image.open(os.path.join(B.ROOT, "graphics/object_events/pics/people/brendan/walking.png"))
    f = im.crop((0, 0, 16, 32)).convert("RGBA")
    z = im.getpixel((0, 0))
    for y in range(32):
        for x in range(16):
            if im.getpixel((x, y)) == z:
                f.putpixel((x, y), (0, 0, 0, 0))
    return f


def building():
    z, cw, ch = 3, 13 * 16, 13 * 16
    im = Image.new("RGB", (2 * cw * z + 60, 2 * (ch * z + 70) + 80), BG)
    d = ImageDraw.Draw(im)
    d.text((20, 14), "The League's building: pick one", fill=FG, font=font(30))
    d.text((20, 50), "The front, porch and sliding door are Ever Grande's own, 11 cells wide. The roofs are new.", fill=DIM, font=font(18))
    for i, (k, name, say) in enumerate(LOOKS):
        a = B.league(k)
        n, c = stats(a)
        g = Image.new("RGB", (cw, ch))
        for y in range(13):
            for x in range(13):
                B.EG.render_meta(g, 1, x * 16, y * 16)
        o = B.image(a)
        g.paste(o, (16, 0), o)
        p = person()
        g.paste(p, (5 * 16, 11 * 16), p)
        x, y = 20 + i % 2 * (cw * z + 20), 84 + i // 2 * (ch * z + 70)
        d.text((x, y), name, fill=(248, 216, 120), font=font(22))
        d.text((x, y + 26), "%s. %d tiles, %d colours." % (say, n, c), fill=DIM, font=font(15))
        im.paste(g.resize((cw * z, ch * z), 0), (x, y + 50))
        print(k, n, "tiles", c, "colours")
    im.save(os.path.join(OUT, "1_building.png"))


def townsheet():
    a, b = T.Pair("primary/general", "secondary/tosa_port"), T.raw()
    was = Image.new("RGB", (T.OW * 16, T.OH * 16))
    for y in range(T.OH):
        for x in range(T.OW):
            a.render_meta(was, b[y][x] & 0x3FF, x * 16, y * 16)
    now = T.Town("copper").render()
    z = 2
    im = Image.new("RGB", (was.width + now.width * z + 60, now.height * z + 110), BG)
    d = ImageDraw.Draw(im)
    d.text((20, 14), "Where it goes: at the head of a new avenue, above the town", fill=FG, font=font(30))
    d.text((20, 62), "Today", fill=(248, 216, 120), font=font(20)), im.paste(was, (20, 92))
    d.text((was.width + 40, 62), "With the League (drawn with look B): %d x %d cells, from %d x %d" % (T.W, T.H, T.OW, T.OH), fill=(248, 216, 120), font=font(20))
    im.paste(now.resize((now.width * z, now.height * z), 0), (was.width + 40, 92))
    for i, t in enumerate(("Only House 1 moves: 9 cells right.", "Everything else stays where it is", "next to its neighbours.",
                           "The gate is walked under.", "The cave from Challenger's Trail", "is still on the left.")):
        d.text((20, 110 + was.height + i * 24), t, fill=DIM, font=font(18))
    im.save(os.path.join(OUT, "2_town.png"))


def round3():
    import fronts as P
    import hill
    say = (("shrine", "1. Tall shrine", "One high hall: red columns, round windows, a painted beam"),
           ("galleries", "2. Two galleries", "Two storeys, with a balcony and gold lattice doors upstairs"),
           ("lattice", "3. Lattice hall", "White columns, and gold-on-red lattice doors from end to end"),
           ("ramparts", "4. Raised on terraces", "Two stone terraces with balustrades and a longer flight of steps"))
    x0, y0, cw, ch = 9, 0, 25, 25
    w, h = cw * 32, ch * 32
    im = Image.new("RGB", (2 * w + 60, 2 * (h + 64) + 90), BG)
    d = ImageDraw.Draw(im)
    d.text((20, 14), "The palace, round 3: which front?", fill=FG, font=font(30))
    d.text((20, 52), "A grander version of the Reserve's shrines, drawn as solids. Rain chains run from the four corners into water pots, and Arcanine guard the steps.", fill=DIM, font=font(18))
    for n, (k, name, text) in enumerate(say):
        g = hill.Map(k).render()
        p = person()
        g.paste(p, (hill.CX * 16, (hill.PAL[1] + P.CH + 1) * 16), p)
        g = g.crop((x0 * 16, y0 * 16, (x0 + cw) * 16, (y0 + ch) * 16)).resize((w, h), 0)
        x, y = 20 + n % 2 * (w + 20), 90 + n // 2 * (h + 64)
        d.text((x, y), name, fill=(248, 216, 120), font=font(22))
        d.text((x, y + 27), text, fill=DIM, font=font(17))
        im.paste(g, (x, y + 52))
    im.save(os.path.join(OUT, "5_fronts.png"))


if __name__ == "__main__":
    import sys
    if "--round1" in sys.argv:
        building()
        townsheet()
    round3()
