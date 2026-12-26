"""G8: Tycoon Choi's battle picture without the carrot (docs/orchid/story_plan.md, section 5: "the carrots go, everywhere").
Mockups only, for the owner to pick from; nothing here writes into graphics/. Works on the installed picture as it is, pixel by pixel.
  V1  the carrot's gone, and the hand is raised and empty, as if he's stopping somebody
  V2  he holds up a gold token with Meridian Lines' four-pointed star on it
Run from the repo root: <venv python> dev_scripts/g8_tycoons/choi_front.py

V2 was the owner's pick and is installed (26 Dec 2026), so big_boss.png has no carrot any more: don't rerun this, it would
work on the new picture. The carrot version is in git history, before the commit that installed V2."""
from PIL import Image, ImageDraw

SRC = "graphics/trainers/front_pics/big_boss.png"
OUT = "dev_scripts/g8_tycoons/mockups/"
BG, SKIN_L, SKIN, SKIN_D, SKIN_K, INK = 0, 1, 2, 3, 4, 5
GOLD_L, GOLD = 13, 14          # the palette's yellow and orange: the shirt's print and the carrot used them already


def load():
    return Image.open(SRC)


def put(im, x0, y0, rows):
    px = im.load()
    for dy, row in enumerate(rows):
        for dx, ch in enumerate(row):
            if ch != " ":
                px[x0 + dx, y0 + dy] = int(ch, 16) if ch != "." else BG


def no_carrot(im):
    px = im.load()
    for y in range(13, 23):
        for x in range(11, 20):
            px[x, y] = BG
    # the tops of the fingers, where the carrot stood in them: an outline, as on the rest of the hand
    put(im, 12, 22, [" 444 ",
                     "43324"])
    return im


def v1():
    im = no_carrot(load())
    return im


def v2():
    im = no_carrot(load())
    # a coin held up between finger and thumb, with the star stamped on it
    put(im, 12, 15, ["  555  ",
                     " 5ded5 ",
                     "5ddedd5",
                     "5eeeee5",
                     "5ddedd5",
                     " 5ded5 ",
                     "  555  "])
    return im


def sheet(pairs):
    s = 6
    w = 64 * s
    out = Image.new("RGB", (w * len(pairs) + 20 * (len(pairs) + 1), w + 60), (240, 240, 236))
    d = ImageDraw.Draw(out)
    for i, (name, im) in enumerate(pairs):
        big = im.convert("RGB").resize((w, w), Image.NEAREST)
        x = 20 + i * (w + 20)
        out.paste(big, (x, 40))
        d.text((x, 14), name, fill=(30, 30, 30))
    return out


if __name__ == "__main__":
    pics = [("Now (installed): with the carrot", load()), ("V1: no carrot, an empty raised hand", v1()),
            ("V2: a gold token with Meridian Lines' star", v2())]
    for name, im in pics[1:]:
        im.save(OUT + "choi_front_%s.png" % name.split(":")[0].lower())
    sheet(pics).save(OUT + "choi_front_sheet.png")
    print("wrote", OUT)
