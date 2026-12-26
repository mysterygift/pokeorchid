"""Sevii's small objects. usage: .venv/bin/python -B dev_scripts/sevii/things.py [sheet.png]

wisp: the flames in Morty's Vault, four frames of 16x16. wisp_glow: the round hole in the dark it makes (an OBJ window, so only its shape counts).
big_counter: the one in the cellars under Resort Gorgeous, 64x64, running and then switched off.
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
    rgba = {'grand_table_counter': D2.counter, 'wisp': wisp, 'big_counter': big_counter}[name](); cols = sorted({p[:3] for p in rgba.getdata() if p[3]}, key=sum); assert len(cols) <= 15, (name, len(cols))
    im = Image.new('P', rgba.size); p = [0x73, 0xC5, 0xA4] + [v for c in cols for v in c]; im.putpalette(p + [0] * (768 - len(p)))
    im.putdata([cols.index(c[:3]) + 1 if c[3] else 0 for c in rgba.getdata()]); im.save(K.P('graphics/object_events/pics/misc', name + '.png'), bits=4); p = (p + [0] * 48)[:48]
    K.wr('graphics/object_events/palettes/%s.pal' % name, 'JASC-PAL\r\n0100\r\n16\r\n' + ''.join('%d %d %d\r\n' % tuple(p[i:i + 3]) for i in range(0, 48, 3))); return im


THINGS = ('grand_table_counter', 'wisp', 'big_counter')
FLAME = ((255, 255, 255), (222, 246, 255), (189, 205, 255), (172, 148, 255), (123, 98, 222), (82, 57, 164), (57, 41, 115))       # from the heart out


def wisp():
    """a ball of flame with its tail drawn up and to one side, then the other: lit from inside, so it's palest at the heart"""
    import math
    im = Image.new('RGBA', (64, 16)); px = im.load()
    for k in range(4):
        lean = (0, 1.6, 0, -1.6)[k]; tall = (8.0, 7.2, 8.8, 7.2)[k]
        for y in range(16):
            for x in range(16):
                up = max(0, 10.2 - y); cx = 8 + lean * (up / 8) ** 2; w = 5.4 if up == 0 else 5.4 * max(0, 1 - (up / tall) ** 1.5)
                d = math.hypot((x + .5 - 8) / 5.4, (y + .5 - 10.2) / 5.0) if up == 0 else abs(x + .5 - cx) / w if w > .5 else 9
                if d > 1: continue
                heart = math.hypot((x + .5 - 8 + .4) / 5.4, (y + .5 - 10.8) / (5.2 + up * .25)); v = max(d * .9, heart)
                px[k * 16 + x, y] = (*FLAME[min(6, int(v * 6.6))], 255)
        for x, y in ((12, 4), (3, 3), (11, 2), (4, 5))[k:k + 1]: px[k * 16 + x, y] = (*FLAME[3], 255)                      # a spark
    return im


def big_counter():
    """a Gym's counter made as big as a van: the same desk, dial and gold band, between two glass jars the spirits are drawn into"""
    from gyms_depth import COUNTER as c
    from depth_kit import Art, Stage, turned, depth
    from depth import chamfer
    DIAL = ['..kkkkkkkk..', '.kggwwwwwrk.', 'kggwwwwwwrrk', 'kgwwwwwwwwrk', 'kwwwwwwwwwwk', '.kwwwwwwwwk.', '..kkkkkkkk..']; key = {'k': c['ink'], 'g': c['grn'], 'w': c['w'], 'r': c['red']}; out = Image.new('RGBA', (128, 64))
    for k, on in enumerate((True, False)):
        a = Art(64, 64); st = Stage(a, 40)
        side = lambda x0, x1: lambda x, z, f: c['pale'] if f == 'l' else c['dk'] if f == 'r' or x >= x1 else c['ink'] if z == 1 else c['lt'] if x < x0 else c['md']        # noqa: E731
        st.block(chamfer(6, 57, 2, 21, 2), 0, 3, lambda x, y: c['lt'] if y > 3 else c['pale'], lambda x, z, f: c['dk'] if z else c['ink'])                                 # the plinth
        st.block(chamfer(20, 43, 4, 18, 2), 3, 14, lambda x, y: c['lit'] if x < 23 or y < 13 else c['pale'], side(24, 41))                                                 # the desk
        st.block(chamfer(21, 42, 3, 10, 2), 14, 32, lambda x, y: c['lit'] if y < 6 or x < 24 else c['pale'], side(25, 40))                                                 # the cabinet
        for x in range(22, 42): st.dot(x, 18, 12, c['gold']); st.dot(x, 18, 11, c['gdk'])
        for j, r in enumerate(DIAL):
            for i, v in enumerate(r):
                if v != '.': st.dot(26 + i, 10, 29 - j, key[v])
        for t in range(4): st.dot((36 - t, 28 + t)[not on], 10, 27 - t if on else 25 - min(t, 1), c['ink']); st.dot((35 - t, 29 + t)[not on], 10, (26 - t) if on else 25 - min(t, 1), c['ink'] if on else c['w'])
        for i, x in enumerate(range(25, 39, 3)):
            st.dot(x, 10, 20, c['ink']); st.dot(x + 1, 10, 20, c['ink']); st.dot(x, 10, 19, (c['red'], c['gold'], c['grn'], FLAME[2], c['red'])[i] if on else c['dk']); st.dot(x + 1, 10, 19, c['red'] if on and i in (0, 4) else c['gdk'] if on and i == 1 else c['dk'])
        for x in range(26, 38, 2): st.dot(x, 15, 14, c['ink']); st.dot(x, 13, 14, c['md'])                                                                                # keys on the desk
        for z in (8, 6, 4):
            for x in range(33, 40): st.dot(x, 18, z, c['ink']); st.dot(x, 18, z - 1, c['lt'])
        for j, r in enumerate(('.gggg.', 'gGGGGg', 'gG..Gg', 'gGGGGg', '.gggg.')):
            for i, v in enumerate(r):
                if v != '.': st.dot(24 + i, 18, 9 - j, c['gold'] if v == 'g' else c['gdk'])
        glass = [c['w'], FLAME[2], FLAME[3], FLAME[4]] if on else [c['pale'], c['lt'], c['md'], c['dk']]; metal = [c['lit'], c['pale'], c['lt'], c['md'], c['dk']]
        for cx in (13, 50):
            turned(st, cx, 12, [6.6, 6.6, 6.2], 3, metal)
            turned(st, cx, 12, [5.2] * 19, 6, glass, paint=lambda x, y, z, i, cx=cx: c['w'] if x == cx - 3 and 9 < z < 22 else None)
            turned(st, cx, 12, [6.4, 6.6, 6.2, 5.0, 3.0, 1.6, 1.6, 2.2, 1.4], 25, metal)
            for x in (range(15, 24) if cx == 13 else range(41, 49)): st.dot(x, 7, 33, c['pale']); st.dot(x, 7, 32, c['lt']); st.dot(x, 7, 31, c['dk'])                   # the pipe to the cabinet
        depth.sel_out(a, {c['lit']: c['md'], c['pale']: c['md'], c['lt']: c['dk'], c['md']: c['dk'], c['dk']: c['ink'], c['gold']: c['gdk']}, {c['lit']: c['lt'], c['pale']: c['lt']})
        a.shade(8, 52, 61, 62, c['sh'], 1); out.paste(a.img(), (k * 64, 0))
    return out


def glow():
    im = Image.new('P', (32, 32)); im.putpalette([0, 0, 0, 255, 255, 255] + [0] * 762)
    im.putdata([1 if (x - 15.5) ** 2 + (y - 15.5) ** 2 < 15.6 ** 2 else 0 for y in range(32) for x in range(32)]); im.save(K.P('graphics/misc/sevii_wisp_glow.png'), bits=4)


def old_counter():
    """the first pass, for comparison"""
    pal = {k: tuple(int(v[i:i + 2], 16) for i in (0, 2, 4)) for k, v in COUNTER.items()}; im = Image.new('RGBA', (16, 32)); im.putdata([(*pal[v], 255) if v != '.' else (0, 0, 0, 0) for r in COUNTER_ROWS for v in r]); return im


if __name__ == '__main__':
    ims = [save(n) for n in THINGS]; glow()
    if len(sys.argv) > 1:
        o = Image.new('RGB', (1100, 520), (150, 190, 180))
        for i, im in enumerate(ims):
            a = im.convert('RGBA'); a.putdata([(*c[:3], 255 if v else 0) for c, v in zip(a.getdata(), im.getdata())]); a = a.resize((im.width * 8, im.height * 8), 0); o.paste(a, ((0, 140, 60)[i], (0, 120, 0)[i]), a)
        o.save(sys.argv[1])
