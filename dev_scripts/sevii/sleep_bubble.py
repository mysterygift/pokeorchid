"""The bubble over a sleeping dragon in Lance's Gym (S9): the followers' own "..." bubble (graphics/misc/emotes.png, frame 10), with a Z and a z in it
instead of the dots, in its own colours. Two frames, the letters a pixel apart. Writes graphics/misc/sevii_sleep_bubble.png.
usage: .venv/bin/python -B dev_scripts/sevii/sleep_bubble.py
"""
from PIL import Image
import kit as K

src = Image.open(K.P('graphics/misc/emotes.png')); base = src.crop((160, 0, 176, 16)); px = base.load()
ink, fill = px[2, 6], px[3, 3]                                        # the dots' dark, and the bubble's white
inside = [(x, y) for y in (6, 7) for x in range(2, 13)]
BIG = ['####', '..#.', '.#..', '####']; SMALL = ['###', '.#.', '###']
out = Image.new('P', (16, 32)); out.putpalette(src.getpalette())
for f in range(2):
    im = base.copy(); p = im.load()
    for x, y in inside: p[x, y] = fill
    for rows, x0, y0 in ((BIG, 4, 3 + f), (SMALL, 9, 6 - f)):
        for j, r in enumerate(rows):
            for i, v in enumerate(r):
                if v == '#': p[x0 + i, y0 + j] = ink
    out.paste(im, (0, f * 16))
out.save(K.P('graphics/misc/sevii_sleep_bubble.png')); print('ink', ink, 'fill', fill, len(inside))
