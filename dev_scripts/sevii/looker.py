"""Looker's walking sprite (S10): Emerald's Executive, with his white suit turned into a tan trench coat. Nothing else is drawn.

usage: .venv/bin/python -B dev_scripts/sevii/looker.py      writes graphics/object_events/pics/people/looker.png and palettes/looker.pal
"""
import os
from PIL import Image
G = os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', 'graphics', 'object_events')
COAT = {14: (232, 208, 152), 11: (208, 168, 104), 12: (152, 112, 64), 13: (48, 48, 56)}    # light, middle and dark tan; 13 is his black hair and dark trousers


def main():
    im = Image.open(os.path.join(G, 'pics', 'people', 'executive.png')); p = im.getpalette()[:48]
    for i, c in COAT.items(): p[i * 3:i * 3 + 3] = c
    p = [v // 8 * 8 for v in p]; im.putpalette(p); im.save(os.path.join(G, 'pics', 'people', 'looker.png'))
    with open(os.path.join(G, 'palettes', 'looker.pal'), 'w', newline='\r\n') as f:
        f.write('JASC-PAL\n0100\n16\n' + ''.join('%d %d %d\n' % tuple(p[i:i + 3]) for i in range(0, 48, 3)))


if __name__ == '__main__': main()
