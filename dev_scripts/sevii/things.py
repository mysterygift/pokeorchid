"""Sevii's small objects. usage: .venv/bin/python -B dev_scripts/sevii/things.py [sheet.png]

counter: what Tycoon Lee gave every Gym, and Ember Spa: a Grand Table box with a dial. Its needle goes to the red after a strong battle.
"""
import os, sys
from PIL import Image
import kit as K

COUNTER = {'x': '182030', 'd': '3d4a63', 'm': '5d708c', 'l': '8fa4bd', 'p': 'c5d5e0', 'w': 'f8f8f8', 'g': 'e8c45a', 'G': 'a97f2c', 'r': 'e04a42', 'R': '98303c', 'n': '73c58b', 'c': 'a9e4ea'}
COUNTER_ROWS = '''
................
................
................
................
................
................
................
................
......gg........
.....gGGg.......
......gg........
.xxxxxxxxxxxxxx.
xgggggggggggggGx
xpppppppppppppmx
xlxxxxxxxxxxxxmx
xlxwwwwwwwwwrxmx
xlxwnnnwwwwrrxmx
xlxnwwwwwxwwrxmx
xlxwwwwwxwwwwxmx
xlxwwwwxxwwwwxmx
xlxxxxxxxxxxxxmx
xllllllllllllldx
xlmmmmmmmmmmmmdx
xlmcxmgGGgmrxmdx
xlmmmmGggGmmmmdx
xlmcxmgGGgmRxmdx
xlmmmmmmmmmmmmdx
xddddddddddddddx
.xxxxxxxxxxxxxx.
.xdx........xdx.
.xxx........xxx.
................
'''.split()


def save(name):
    """the picture from its second pass (gyms_depth.py and after), with a palette of its own"""
    import gyms_depth as D2
    rgba = {'grand_table_counter': D2.counter}[name](); cols = sorted({p[:3] for p in rgba.getdata() if p[3]}, key=sum); assert len(cols) <= 15, (name, len(cols))
    im = Image.new('P', rgba.size); p = [0x73, 0xC5, 0xA4] + [v for c in cols for v in c]; im.putpalette(p + [0] * (768 - len(p)))
    im.putdata([cols.index(c[:3]) + 1 if c[3] else 0 for c in rgba.getdata()]); im.save(K.P('graphics/object_events/pics/misc', name + '.png'), bits=4); p = (p + [0] * 48)[:48]
    K.wr('graphics/object_events/palettes/%s.pal' % name, 'JASC-PAL\r\n0100\r\n16\r\n' + ''.join('%d %d %d\r\n' % tuple(p[i:i + 3]) for i in range(0, 48, 3))); return im


THINGS = ('grand_table_counter',)


def old_counter():
    """the first pass, for comparison"""
    pal = {k: tuple(int(v[i:i + 2], 16) for i in (0, 2, 4)) for k, v in COUNTER.items()}; im = Image.new('RGBA', (16, 32)); im.putdata([(*pal[v], 255) if v != '.' else (0, 0, 0, 0) for r in COUNTER_ROWS for v in r]); return im


if __name__ == '__main__':
    ims = [save(n) for n in THINGS]
    if len(sys.argv) > 1:
        o = Image.new('RGB', (140 * len(ims), 256), (150, 190, 180))
        for i, im in enumerate(ims):
            a = im.convert('RGBA'); a.putdata([(*c[:3], 255 if v else 0) for c, v in zip(a.getdata(), im.getdata())]); a = a.resize((im.width * 8, im.height * 8), 0); o.paste(a, (i * 140, 0), a)
        o.save(sys.argv[1])
