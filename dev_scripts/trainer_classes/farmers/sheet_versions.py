"""One version beside the next for farmers A and B: battle sprite, palette, mock battle, walking frames, and the two on the terraces. -> sheets/v1_v2.png, sheets/v2_v3.png"""
import os
import sys

sys.dont_write_bytecode = True
from PIL import Image, ImageDraw


from sheet import BG, CARD, INK, OUT, PEOPLE, SHEETS, SUB, battle, colours, cut, font, paddy

NOTES = {("a", ""): "Even check on the hat reads as dithering. Busy plaid, flat trousers.",
         ("a", "_v2"): "Check only where light falls. Folds shaded, tan boots, warmer roots.",
         ("b", ""): "Speckled shirt, dots on the hat, flat stripes on the sheaf.",
         ("a", "_v3"): "Check over the whole hat and neck flap, with dithering between the tones.",
         ("b", "_v3"): "Farming hoe, woven hat with a ribbon. Overworld: shaded face, dark outline.",
         ("b", "_v2"): "Clean folds, three-tone hat, sheaf lit from above with brown below."}


def strip(path):
    im = Image.open(path)
    p, used = im.getpalette(), sorted(set(im.get_flattened_data()) - {0})
    out = Image.new("RGB", (len(used) * 26, 22))
    for i, u in enumerate(used):
        out.paste(tuple(p[u * 3:u * 3 + 3]), (i * 26, 0, i * 26 + 26, 22))
    return out


def half(i, v, land):
    out = Image.new("RGB", (930, 1010), BG)
    d = ImageDraw.Draw(out)
    f, o = os.path.join(OUT, "farmer_%s%s_front.png" % (i, v)), os.path.join(OUT, "farmer_%s%s_ow.png" % (i, v))
    d.text((20, 12), "%s  %s" % (i.upper(), v[1:].upper() or "V1"), font=font(40, True), fill=INK)
    d.text((170, 28), NOTES[i, v], font=font(20), fill=SUB)
    d.rounded_rectangle((20, 70, 20 + 464, 70 + 464), 10, CARD)
    im = cut(f, None, 7)
    out.paste(im, (28, 78), im)
    out.paste(battle(i + v, "Farmer").resize((240, 160), Image.NEAREST).resize((480, 320), Image.NEAREST).crop((60, 0, 480, 218)), (500, 130))
    out.paste(strip(f), (500, 410))
    d.text((500, 438), "Battle colours: %d" % colours(f), font=font(17), fill=SUB)
    out.paste(strip(o), (500, 472))
    d.text((500, 500), "Overworld colours: %d" % colours(o), font=font(17), fill=SUB)
    d.rounded_rectangle((20, 550, 20 + 890, 550 + 150), 8, CARD)
    for n in range(9):
        im = cut(o, (16 * n, 4, 16 * n + 16, 32), 5)
        out.paste(im, (32 + n * 98, 552), im)
    scene = land.crop((4 * 16, 15 * 16, 4 * 16 + 222, 15 * 16 + 72)).copy()
    for x, n, p in ((70, 0, o), (102, 2, o), (134, 1, o), (166, 0, PEOPLE + "brendan/walking.png")):
        scene.alpha_composite(cut(p, (16 * n, 0, 16 * n + 16, 32)), (x, 20))
    out.paste(scene.convert("RGB").resize((888, 288), Image.NEAREST), (20, 712))
    return out


def sides(pair, name, land):
    out = Image.new("RGB", (1870, 2030), (180, 180, 172))
    for r, i in enumerate("ab"):
        for k, v in enumerate(pair):
            out.paste(half(i, v, land), (k * 940, r * 1020))
    out.save(os.path.join(SHEETS, name))


if __name__ == "__main__":
    land = paddy()
    sides(("", "_v2"), "v1_v2.png", land)
    sides(("_v2", "_v3"), "v2_v3.png", land)
    for n in os.listdir(OUT):
        if n.startswith("battle_"):
            os.remove(os.path.join(OUT, n))
