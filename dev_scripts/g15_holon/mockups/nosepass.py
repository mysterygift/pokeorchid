"""G15 round 6: Nosepass statues in the Dragons' Hollow, in place of the lodestones (owner, 26 Dec).

    .venv/bin/python -B dev_scripts/g15_holon/mockups/nosepass.py

Talking to one turns it round, and every Nosepass in the hollow turns with it: their noses point where the field points, and every
band reverses (the owner picked a half turn for all of them together, so the puzzle and its solution stay as they are).
The statue is the Nosepass overworld sprite (graphics/pokemon/nosepass/overworld.png) in a stone palette, so no new tiles:
  V1  the sprite's own pixels, recoloured to stone, with a rust nose
  V2  a second pass: a low round plinth under its feet, a contact shadow on the floor, the light from the top left, and the
      nose in the lodestone's red so it still reads as the magnet
State A (as found): the noses point north, so you see their backs. State B: they point south, faces towards you.
Writes mockups/g15_8_nosepass.png.
"""
import os

from PIL import Image, ImageDraw

HERE = os.path.dirname(os.path.abspath(__file__))
WT = os.path.abspath(os.path.join(HERE, "..", "..", ".."))
SHOT = os.path.join(HERE, "..", "shots", "hollow_flipped.png")
SRC = Image.open(os.path.join(WT, "graphics/pokemon/nosepass/overworld.png"))
FRAMES = {"south": 0, "north": 2, "west": 4}

# Nosepass's own palette, by index: 1 outline blue, 2 black, 3-5 blues light to dark, 6-7 greys, 8-10 reds, 11 darkest blue
STONE = {1: (72, 64, 64), 2: (40, 32, 32), 3: (192, 184, 168), 4: (152, 144, 128), 5: (112, 104, 96), 6: (96, 88, 80),
         7: (64, 56, 56), 11: (48, 40, 40)}
V1 = {**STONE, 8: (136, 80, 64), 9: (176, 104, 80), 10: (96, 56, 48)}
V2 = {**STONE, 3: (200, 192, 176), 8: (176, 48, 48), 9: (216, 72, 64), 10: (120, 32, 40)}
PLINTH = [(168, 160, 144), (128, 120, 112), (88, 80, 72)]


def frame(name, pal, flip=False):
    i = FRAMES["west" if name == "east" else name]
    f = SRC.crop((i * 32, 0, i * 32 + 32, 32))
    out = Image.new("RGBA", (32, 32), (0, 0, 0, 0))
    px, src = out.load(), f.load()
    for y in range(32):
        for x in range(32):
            v = src[x, y]
            if v:
                px[x, y] = pal.get(v, (255, 0, 255)) + (255,)
    if name == "east" or flip:
        out = out.transpose(Image.FLIP_LEFT_RIGHT)
    return out


def v2_frame(name):
    """the sprite raised 3 px onto a plinth 18 wide and 5 tall, at the foot of the 32 x 32 frame"""
    body = frame(name, V2)
    out = Image.new("RGBA", (32, 32), (0, 0, 0, 0))
    d = ImageDraw.Draw(out)
    d.ellipse((7, 25, 24, 31), fill=PLINTH[2] + (255,))            # the side, in shade
    d.ellipse((7, 24, 24, 29), fill=PLINTH[1] + (255,))            # the top
    d.ellipse((9, 24, 20, 27), fill=PLINTH[0] + (255,))            # lit from the top left
    out.alpha_composite(body, (0, -3))
    return out


def floor_patch(base):
    return base.crop((96, 104, 112, 120))


def scene(base, statue, shadow):
    im = base.copy()
    im.paste(floor_patch(base), (96, 72))                         # the lodestone's square back to floor
    if shadow:
        sh = Image.new("RGBA", im.size, (0, 0, 0, 0))
        ImageDraw.Draw(sh).ellipse((97, 82, 113, 89), fill=(40, 24, 24, 110))
        im = Image.alpha_composite(im.convert("RGBA"), sh)
    im = im.convert("RGBA")
    im.alpha_composite(statue, (88, 56))                          # a 32 x 32 object stands on (96, 72)'s tile
    # the player stands east of it, in front: draw them again over the statue's edge
    pl = base.convert("RGBA").crop((112, 56, 128, 88))
    im.alpha_composite(pl, (112, 56))
    return im


def label(im, text):
    out = Image.new("RGB", (im.width, im.height + 14), (40, 44, 52))
    out.paste(im, (0, 14))
    ImageDraw.Draw(out).text((4, 2), text, fill=(230, 230, 230))
    return out


def main():
    base = Image.open(SHOT).convert("RGB").resize((240, 160), Image.NEAREST)
    crop = (40, 8, 200, 136)
    tiles = []
    for ver, make, shadow in (("V1", lambda n: frame(n, V1), False), ("V2", v2_frame, True)):
        row = []
        for st, n in (("A: nose north", "north"), ("B: nose south", "south")):
            row.append(label(scene(base, make(n), shadow).crop(crop).resize((320, 256), Image.NEAREST), "%s  %s" % (ver, st)))
        turn = Image.new("RGBA", (5 * 40, 40), (0, 0, 0, 0))
        for i, n in enumerate(("north", "east", "south", "west", "north")):
            turn.alpha_composite(make(n), (i * 40 + 4, 4))
        bg = Image.new("RGB", turn.size, (152, 112, 88))
        bg.paste(turn, (0, 0), turn)
        row.append(label(bg.resize((320, 64), Image.NEAREST), "%s  turning: a half turn, through the side" % ver))
        tiles.append(row)
    W = 320 * 2 + 320 + 4 * 8
    sheet = Image.new("RGB", (W, 2 * 270 + 3 * 8 + 24), (40, 44, 52))
    ImageDraw.Draw(sheet).text((8, 6), "G15 round 6: Nosepass statues in the Dragons' Hollow (talk to one: they all turn round, every band reverses)",
                               fill=(240, 240, 240))
    for r, row in enumerate(tiles):
        y = 24 + r * (270 + 8)
        x = 8
        for t in row:
            sheet.paste(t, (x, y))
            x += t.width + 8
    out = os.path.join(HERE, "g15_8_nosepass.png")
    sheet.save(out)
    print(out)


if __name__ == "__main__":
    main()
