"""SAGE and SAGE LEADER: supplied art from Pokémon Heart and Soul 2.0, pixels unchanged.

Run from dev_scripts/trainer_classes/:  python classes/sage.py   (then install.py sage sage_leader)

Copies sheets/*.png to out/ as 16-colour indexed PNGs. Front pics keep their own palette with the background in
slot 0. Every overworld colour is already in a shared NPC palette, so the pixels are only re-indexed to it.
"""
import os
import sys

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
from kit import OUT, NPC_PAL_DIR, read_jasc, rgb555  # noqa: E402

SHEETS = os.path.join(HERE, '..', 'sheets')
OW_PAL = {'sage': 'npc_pink', 'sage_leader': 'npc_white'}


def load(name, size):
    im = Image.open(os.path.join(SHEETS, name + '.png'))
    assert im.size == size, (name, im.size)
    rgba = im.convert('RGBA')
    back = rgba.getpixel((0, 0))                    # background colour, drawn opaque in some sheets
    return [None if c[3] == 0 or c == back else rgb555(c[:3]) for c in rgba.get_flattened_data()], rgb555(back[:3])


def save(name, size, px, pal):
    im = Image.new('P', size)
    im.putdata([0 if c is None else pal.index(c, 1) for c in px])
    im.putpalette([v for c in pal for v in c])
    im.save(os.path.join(OUT, name + '.png'))


for sid, npc in OW_PAL.items():
    px, back = load(sid + '_front', (64, 64))
    cols = sorted({c for c in px if c}, key=sum, reverse=True)
    assert len(cols) <= 15, (sid, len(cols))
    save(sid + '_front', (64, 64), px, [back] + cols + [(0, 0, 0)] * (15 - len(cols)))
    px, _ = load(sid + '_ow', (144, 32))
    save(sid + '_ow', (144, 32), px, [rgb555(c) for c in read_jasc(os.path.join(NPC_PAL_DIR, npc + '.pal'))])
    print(sid, 'front', len(cols), 'colours; overworld on', npc)
