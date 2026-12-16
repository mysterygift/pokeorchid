"""The owner's pick sheet: out/ sprites at 4x beside the vanilla sprites they came from, a mock battle each, and the walking
frames on the allotments' rice paddies next to the player. Writes sheets/farmers.png and one sheet per farmer."""
import os
import sys

from PIL import Image, ImageDraw, ImageFont

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", "..", ".."))
sys.dont_write_bytecode = True
PEOPLE = os.path.join(ROOT, "graphics/object_events/pics/people/")
FRONT = os.path.join(ROOT, "graphics/trainers/front_pics/")
OUT, SHEETS = os.path.join(HERE, "out"), os.path.join(HERE, "sheets")
BG, INK, CARD, SUB = (244, 241, 232), (44, 44, 52), (214, 224, 206), (104, 104, 112)
WHO = [("a", "A", "Teal checked hat, face wrap, plaid shirt, rice seedlings", ["tourist_f", "painter_frlg", "bug_catcher_frlg"], "picnicker"),
       ("b", "B", "Woven hat, light blue work shirt, green gloves, golden sheaf", ["bug_maniac", "bug_catcher"], "camper"),
       ("c", "C", "Navy checked hat, teal scarf, red shirt, raised sheaf", ["pyramid_king_brandon", "bug_catcher"], "picnicker")]


def font(n, bold=False):
    return ImageFont.truetype("/System/Library/Fonts/Supplemental/Arial%s.ttf" % (" Bold" if bold else ""), n)


def cut(path, box=None, k=1):
    im = Image.open(path)
    px = list(im.get_flattened_data())
    rgba = im.convert("RGBA")
    rgba.putdata([(0, 0, 0, 0) if v == 0 else p for v, p in zip(px, list(rgba.get_flattened_data()))])
    rgba = rgba.crop(box) if box else rgba
    return rgba.resize((rgba.width * k, rgba.height * k), Image.NEAREST)


def colours(path):
    return len(set(Image.open(path).get_flattened_data()) - {0})


def paddy():
    """a corner of the rice terraces, as the farm's own tools draw it"""
    d = os.path.join(ROOT, "dev_scripts/pinestamp_allotments")
    old = os.getcwd()
    os.chdir(d)
    sys.path.insert(0, d)
    import terraces as T
    im = T.terraces(4, {(0, 0): "Ripe", (1, 0): "Ripe", (2, 0): "Young", (3, 0): "Seedling", (3, 1): "Ripe", (2, 1): "Ripe"}).draw().convert("RGBA")
    os.chdir(old)
    return im


def battle(i, name):
    import subprocess
    p = os.path.join(OUT, "battle_%s.png" % i)
    subprocess.run([sys.executable, "-B", os.path.join(HERE, "..", "battle_mock.py"), os.path.join(OUT, "farmer_%s_front.png" % i), "orchid_grass", name, p],
                   check=True, stdout=subprocess.DEVNULL)
    return Image.open(p).convert("RGB").resize((720, 480), Image.NEAREST)


def panel(i, letter, what, bases, body, land):
    W = 1660
    out = Image.new("RGB", (W, 900), BG)
    d = ImageDraw.Draw(out)
    f, o = os.path.join(OUT, "farmer_%s_front.png" % i), os.path.join(OUT, "farmer_%s_ow.png" % i)
    d.text((24, 16), letter, font=font(44, True), fill=INK)
    d.text((70, 30), what, font=font(26, True), fill=INK)
    d.text((24, 74), "Battle sprite: %d colours (the limit is 15 and see-through).  Overworld: %d colours." % (colours(f), colours(o)), font=font(19), fill=SUB)
    d.rounded_rectangle((24, 110, 24 + 400, 110 + 400), 10, CARD)
    im = cut(f, None, 6)
    out.paste(im, (32, 118), im)
    x = 440
    for b in bases:
        d.rounded_rectangle((x, 110, x + 142, 110 + 166), 8, CARD)
        im = cut(FRONT + b + ".png", None, 2)
        out.paste(im, (x + 7, 114), im)
        d.text((x + 6, 250), b.replace("_frlg", " (FRLG)").replace("pyramid_king_", "").replace("_", " "), font=font(13), fill=SUB)
        x += 150
    d.text((440, 284), "Started from these sprites", font=font(17), fill=SUB)
    im = cut(f, None, 3)
    d.rounded_rectangle((440, 316, 440 + 208, 510), 8, CARD)
    out.paste(im, (448, 317), im)
    d.text((660, 400), "3x", font=font(17), fill=SUB)
    out.paste(battle(i, "Farmer"), (916, 30))
    # overworld: nine frames, with the sheet it came from above
    y = 540
    for j, (p, label) in enumerate(((PEOPLE + body + ".png", "Vanilla %s" % body), (o, "Farmer %s" % letter))):
        yy = y + j * 170
        d.text((24, yy), label, font=font(17), fill=SUB)
        d.rounded_rectangle((24, yy + 22, 24 + 9 * 92 + 8, yy + 162), 8, CARD)
        for n in range(9):
            im = cut(p, (16 * n, 4, 16 * n + 16, 32), 5)
            out.paste(im, (32 + n * 92, yy + 22), im)
    scene = land.crop((4 * 16, 15 * 16, 4 * 16 + 244, 15 * 16 + 100)).copy()
    feet = [(38, 0, "farmer"), (70, 2, "farmer"), (102, 1, "farmer"), (134, 0, "player")]
    for x, n, who in feet:
        im = cut(o if who == "farmer" else PEOPLE + "brendan/walking.png", (16 * n, 0, 16 * n + 16, 32))
        scene.alpha_composite(im, (x + 32, 20))
    scene = scene.convert("RGB").resize((732, 300), Image.NEAREST)
    out.paste(scene, (904, 562))
    d.text((904, 536), "On the rice terraces, next to the player, 3x", font=font(17), fill=SUB)
    return out


if __name__ == "__main__":
    os.makedirs(SHEETS, exist_ok=True)
    land = paddy()
    ps = [panel(*w, land) for w in WHO]
    for (i, *_), p in zip(WHO, ps):
        p.save(os.path.join(SHEETS, "farmer_%s.png" % i))
    out = Image.new("RGB", (ps[0].width, sum(p.height + 12 for p in ps)), (180, 180, 172))
    for n, p in enumerate(ps):
        out.paste(p, (0, n * (p.height + 12)))
    out.save(os.path.join(SHEETS, "farmers.png"))
