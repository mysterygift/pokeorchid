"""The old seafarer: the vanilla Sailor, battle and overworld, forty years on. White hair and beard, a weathered face, and the same uniform gone soft.
The Sailor's own files aren't changed.

Run from the repo:   python3 dev_scripts/trainer_classes/old_sailor/old_sailor.py            both passes, and the sheets to look at, into out/
                     python3 dev_scripts/trainer_classes/old_sailor/old_sailor.py --install  copies the second pass into graphics/ (new files)
Once installed, graphics/ is the source of truth: don't install again over an edit.
"""
import os, sys
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.join(HERE, "../../.."); OUT = os.path.join(HERE, "out")
FRONT, WALK = "graphics/trainers/front_pics/sailor.png", "graphics/object_events/pics/people/sailor.png"
MINT = (115, 197, 164)
# battle: W and S are the beard's, in the slots the red's highlight and the cap's lightest blue had
W, S = 12, 11
FRONT_PAL = [MINT, (248, 216, 184), (232, 176, 136), (192, 136, 104), (104, 72, 72), (176, 168, 144), (104, 136, 176), (72, 96, 136), (56, 56, 56),
             (216, 208, 184), (136, 128, 112), (200, 208, 216), (255, 255, 255), (160, 72, 72), (248, 240, 216), (0, 0, 0)]
# overworld: the olive ramp the Sailor has for his hair and his trousers turns grey, and the blues fade
WALK_PAL = [MINT, (255, 213, 180), (246, 189, 139), (205, 139, 106), (115, 65, 65), (255, 164, 180), (197, 106, 115), (131, 65, 82), (164, 189, 222), (98, 131, 172),
            (41, 57, 90), (246, 246, 246), (205, 205, 205), (139, 139, 148), (255, 255, 255), (0, 0, 0)]
KEY = dict({c: int(c, 16) for c in "0123456789ABCDEF"}, W=W, S=S, K=10)


def load(path):
    im = Image.open(os.path.join(ROOT, path)); return [[im.getpixel((x, y)) for x in range(im.width)] for y in range(im.height)]


def patch(px, x, y, text, key=KEY):
    for i, c in enumerate(text):
        if c != ".":
            px[y][x + i] = key[c]


def save(px, pal, name):
    im = Image.new("P", (len(px[0]), len(px))); im.putpalette([v for c in pal for v in c] + [0] * 720); im.putdata([v for r in px for v in r])
    im.save(os.path.join(OUT, name), bits=4); return im


def front(second):
    px = load(FRONT)
    for y, r in enumerate(px):
        for x, v in enumerate(r):
            r[x] = {12: 13, 11: 6}.get(v, v)
            if v == 8 and 36 <= x <= 43 and 8 <= y <= 12:
                r[x] = S if x == 42 else W
    for x, y, t in ((38, 13, "SW"), (30, 14, "SWWWWWWSSWWS"), (29, 15, "SWWWSSWWWWWWSK"), (29, 16, "SWWS444SWWWWSK"), (29, 17, "KSWWSSWWWWWSK"), (30, 18, "KSWWWWWWWSK"), (30, 19, "KSWWWWWWSK"),
                    (31, 20, "KSWWWWSK"), (32, 21, "KSWWSK"), (33, 22, "KSSK"), (28, 9, ".WW"), (32, 8, "WWW"), (32, 9, "SWW")):
        patch(px, x, y, t)
    if second:
        FINISH(px)
    return px


def FINISH(px):
    """the second pass: light from the upper left, so the beard's lit on that side and falls into locks on the other, the moustache stands off it, and the years show"""
    for x, y, t in SECOND:
        patch(px, x, y, t)


SECOND = ((31, 8, "1331"), (29, 9, "5W13112WWS"), (30, 10, "WW"), (34, 10, "SW"), (39, 11, "3"), (33, 13, "3"),
          (30, 14, "WWWWWWWSWWSS"), (29, 15, "KWWWWWWWWSWWSK"), (29, 16, "KSWS444SSWWSSK"), (29, 17, "KWWSSSSWWWSSK"), (30, 18, "KWWWWSWWSSK"), (30, 19, "KSWWSWWSSK"),
          (31, 20, "KWWSWSSK"), (32, 21, "KWWSSK"), (33, 22, "KWSK"), (34, 23, "KK"))
BEARD = {"down": ((4, 18, "BB....BB"), (4, 20, "CBBBBBBC"), (4, 21, "CBBCCBBC"), (5, 22, "CBBBBC"), (6, 23, "CBBC")),
         "left": ((3, 18, "BB"), (2, 20, "CBBBB"), (2, 21, "CBBBBBC"), (3, 22, "CBBBC"), (4, 23, "CBC"))}


def walk():
    px = load(WALK)
    for f in range(9):
        side = ("down", None, "left", "down", "down", None, None, "left", "left")[f]
        for x, y, t in BEARD.get(side, ()):
            patch(px, 16 * f + x, y + (f > 2), t, {c: int(c, 16) for c in "BCD"})
    return px


def show(ims, name, scale):
    w, h = sum(i.width for i in ims) * scale + 10 * len(ims), max(i.height for i in ims) * scale
    o = Image.new("RGB", (w, h), (90, 130, 110)); x = 0
    for i in ims:
        o.paste(i.convert("RGB").resize((i.width * scale, i.height * scale), 0), (x, 0)); x += i.width * scale + 10
    o.save(os.path.join(OUT, name))


if __name__ == "__main__":
    os.makedirs(OUT, exist_ok=True)
    one, two, feet = save(front(False), FRONT_PAL, "front_v1.png"), save(front(True), FRONT_PAL, "front_v2.png"), save(walk(), WALK_PAL, "walk.png")
    show([Image.open(os.path.join(ROOT, FRONT)), one, two], "front_sheet.png", 8)
    both = Image.new("RGB", (144, 64)); both.paste(Image.open(os.path.join(ROOT, WALK)).convert("RGB"), (0, 0)); both.paste(feet.convert("RGB"), (0, 32)); show([both], "walk_sheet.png", 8)
    if "--install" in sys.argv:
        new = {"graphics/trainers/front_pics/old_sailor.png": two, "graphics/object_events/pics/people/old_sailor.png": feet}
        for path, im in new.items():
            assert not os.path.exists(os.path.join(ROOT, path)), path + " is there already, and may have been edited"
            im.save(os.path.join(ROOT, path), bits=4)
        with open(os.path.join(ROOT, "graphics/object_events/palettes/npc_old_sailor.pal"), "w", newline="") as f:
            f.write("JASC-PAL\r\n0100\r\n16\r\n" + "".join("%d %d %d\r\n" % c for c in WALK_PAL))
