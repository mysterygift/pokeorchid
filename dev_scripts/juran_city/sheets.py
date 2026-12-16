"""The mockup sheets for Juran City and the casino's building: python sheets.py [folder]"""
import os
import sys

from PIL import Image, ImageDraw

import casino
import kit
from city import GRASS, PAVE, City, count  # noqa: F401
from kit import HERE, Canvas
from scene import font, sprite

YOU = "people/brendan/walking"


def night(im, lit):
    """about what the game's own night tint does, with the windows' colours left alight"""
    out = im.copy()
    px = out.load()
    for y in range(out.height):
        for x in range(out.width):
            c = px[x, y]
            px[x, y] = lit[c] if c in lit else (int(c[0] * .50), int(c[1] * .54), int(c[2] * .80))
    return out


def label(d, x, y, t, n=18, c=(236, 236, 244), bold=True):
    d.text((x, y), t, fill=c, font=font(n, bold))


def sheet(title, sub, rows, gap=22):
    """rows of (caption, image at its final size)"""
    w = max(max(sum(i.width + gap for _, i in r) for r in rows) + gap, 900)
    h = 96 + sum(max(i.height for _, i in r) + 44 for r in rows)
    im = Image.new("RGB", (w, h), (30, 28, 44))
    d = ImageDraw.Draw(im)
    label(d, gap, 14, title, 30), label(d, gap, 54, sub, 17, (184, 180, 208), False)
    y = 92
    for r in rows:
        x = gap
        for t, i in r:
            label(d, x, y, t, 17)
            im.paste(i, (x, y + 26))
            x += i.width + gap
        y += max(i.height for _, i in r) + 44
    return im


def big(i, n=3):
    return i.resize((i.width * n, i.height * n), Image.NEAREST)


def screen(c, x, y, face=1):
    """the 240x160 the game shows with the player on cell x, y. face: 0 down, 1 up, 2 left"""
    im = c.im.copy()
    s = sprite(YOU, face, False)
    im.paste(s, (x * 16 + 8 - s.width // 2, y * 16 + 16 - s.height), s)
    return im.crop((x * 16 - 112, y * 16 - 72, x * 16 + 128, y * 16 + 88))


def on_paving(cv, pad=20):
    w = (cv.w + 2 * pad + 15) // 16
    i = Image.new("RGB", (w * 16, 17 * 16 + 40), PAVE["a"])
    oy = i.height - 24 - cv.h
    for y in range(i.height):
        for x in range(i.width):
            if y % 8 == 7 or x % 16 == (7 if y % 16 < 8 else 15):
                i.putpixel((x, y), PAVE["b"])
    for a, b in cv.shade:
        p = (pad + a, oy + b)
        if 0 <= p[0] < i.width and 0 <= p[1] < i.height:
            i.putpixel(p, {PAVE["a"]: PAVE["b"], PAVE["b"]: PAVE["c"]}.get(i.getpixel(p), i.getpixel(p)))
    p = cv.image()
    i.paste(p, (pad, oy), p)
    s = sprite(YOU, 1, False)
    i.paste(s, (pad + cv.w // 2 - s.width // 2, i.height - s.height - 2), s)
    return i


def main(out):
    os.makedirs(out, exist_ok=True)
    cities = {}
    for k in "C":
        c = cities[k] = City(k)
        c.crowd()
        c.im = c.render()
        print(k, count(c))
    b = cities["C"]
    gc = Canvas(7, 5, "casino")
    for y, r in enumerate(kit.game_corner()):
        for x, v in enumerate(r):
            gc.px[y][x] = v
    sheet("The casino", "Version C, as picked. The front keeps Mauville's Game Corner pixel for pixel, with more bays. The player is at each door",
          [[("Mauville's Game Corner", big(on_paving(gc))), ("Juran's: red and gold, stepped, with a dome, GIMMIGHOUL's chest and rolling dice", big(on_paving(casino.crown())))]]).save(
        os.path.join(out, "1_casino.png"))
    sheet("Juran City, larger: 76 by 52 tiles, from 60 by 46", "Every building in the town now stays where it is. New: downtown round the casino, flats to the west and south. ",
          [[("", big(b.im, 2))]]).save(os.path.join(out, "2_city.png"))
    lit = {kit.PALS["velvet"]["C"]: (255, 236, 160), kit.PALS["velvet"]["m"]: (255, 222, 140), kit.PALS["velvet"]["Y"]: (255, 210, 96), kit.PALS["velvet"]["W"]: (255, 246, 206),
           kit.GLASS["c"]: (238, 205, 120)}
    rows = [[("At the front door", big(screen(b, 55, 26))), ("The lane to the side door, from the street", big(screen(b, 48, 25))),
             ("Down the lane: the staff door at its end", big(screen(b, 48, 19)))],
            [("The street behind, where the roofs show", big(screen(b, 55, 8, 2))), ("The flats, west side", big(screen(b, 10, 34, 0))),
             ("At night, with the windows lit (roughly)", big(night(screen(b, 55, 26), lit)))]]
    sheet("What the screen shows", "240 by 160, as in the game", rows).save(os.path.join(out, "3_screens.png"))


if __name__ == "__main__":
    main(sys.argv[1] if len(sys.argv) > 1 else os.path.join(HERE, "mockups"))
