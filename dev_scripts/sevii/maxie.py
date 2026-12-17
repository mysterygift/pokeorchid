"""Maxie years later: the same face and hair, and a near-black uniform with the red only in its folds.

Only the uniform's pixels change, and only to colours his palette (npc_2) already has.
usage: .venv/bin/python -B dev_scripts/sevii/maxie.py [--write]
"""
import os, sys
from PIL import Image
P = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'graphics/object_events/pics/people/team_magma/maxie.png')
TOP = (21, 21, 23, 22, 22, 22, 22, 24, 24)                            # the uniform's first row in each frame: front, back, side, then two steps of each
DARK = {8: 10, 9: 13, 10: 15}                                         # pink, red and maroon: maroon, near black and black
MAROON = {8: 9, 9: 10, 10: 13}                                        # the other try: one step darker


def uniform(im, to):
    o = im.copy()
    for f, top in enumerate(TOP):
        for y in range(top, 32):
            for x in range(f * 16, f * 16 + 16): o.putpixel((x, y), to.get(im.getpixel((x, y)), im.getpixel((x, y))))
    return o


if __name__ == '__main__':
    im = Image.open(P)
    if '--write' in sys.argv:
        if 9 not in {im.getpixel((x, y)) for x in range(16) for y in range(TOP[0], 32)}: sys.exit('already dark')
        uniform(im, DARK).save(P, bits=4); print('written')
    else:
        o = Image.new('RGB', (144 * 7, 32 * 7 * 3))
        for i, a in enumerate((im, uniform(im, MAROON), uniform(im, DARK))): o.paste(a.convert('RGB').resize((144 * 7, 32 * 7), 0), (0, i * 32 * 7))
        o.save(sys.argv[1] if len(sys.argv) > 1 else 'maxie.png')
