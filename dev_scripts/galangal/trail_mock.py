"""Challenger's Trail mockups: the cliff at 1x with its Trainers, finds and the order you climb it; 3x close-ups with the player;
the three caves at 1x; and the new art (Galangal and Trail) at 3x, V1 against V2.
usage: .venv/bin/python -B dev_scripts/galangal/trail_mock.py
"""
import os, sys
from PIL import Image, ImageDraw
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from kit import *  # noqa
import art, trail_cliffs as TC, trail_caves as CV

COL = {'t': (210, 60, 60), 'o': (230, 160, 20), 'i': (150, 90, 210), 'w': (40, 140, 200)}


def text_block(lines, w=600):
    im = Image.new('RGBA', (w, 18 * len(lines) + 10), (24, 24, 28, 255)); d = ImageDraw.Draw(im)
    for i, l in enumerate(lines): d.text((8, 4 + 18 * i), l, font=font(13, not l.startswith('  ')), fill=(235, 235, 235))
    return im


def side(*ims, gap=12):
    o = Image.new('RGBA', (sum(i.width for i in ims) + gap * (len(ims) - 1), max(i.height for i in ims)), (24, 24, 28, 255)); x = 0
    for i in ims: o.alpha_composite(i, (x, 0)); x += i.width + gap
    return o


def stack(*ims, gap=10):
    o = Image.new('RGBA', (max(i.width for i in ims), sum(i.height for i in ims) + gap * (len(ims) - 1)), (24, 24, 28, 255)); y = 0
    for i in ims: o.alpha_composite(i, (0, y)); y += i.height + gap
    return o


def draw_route(im, c):
    """the way up as a yellow line, arrows on each leg; the jump through 2F dashed; the alcove's side way thin"""
    d = ImageDraw.Draw(im); P = lambda p: (p[0] * 16 + 8, p[1] * 16 + 8)
    def arrow(a, b, col, w):
        (x0, y0), (x1, y1) = P(a), P(b); d.line([(x0, y0), (x1, y1)], fill=col, width=w)
        mx, my = (x0 + x1) / 2, (y0 + y1) / 2; dx, dy = (x1 > x0) - (x1 < x0), (y1 > y0) - (y1 < y0)
        k = 7; d.polygon([(mx + dx * k, my + dy * k), (mx - dy * k - dx * 2, my + dx * k - dy * 2), (mx + dy * k - dx * 2, my - dx * k - dy * 2)], fill=col)
    def dashed(a, b, col):
        (x0, y0), (x1, y1) = P(a), P(b); n = 14
        for i in range(0, n, 2):
            t0, t1 = i / n, (i + 1) / n
            d.line([(x0 + (x1 - x0) * t0, y0 + (y1 - y0) * t0), (x0 + (x1 - x0) * t1, y0 + (y1 - y0) * t1)], fill=col, width=3)
    Y = (255, 214, 40)
    for leg in c.route:
        for a, b in zip(leg, leg[1:]): arrow(a, b, Y, 4)
    a, b = c.route[0][-1], c.route[1][0]; dashed((a[0], a[1] - 1), (b[0], b[1] - 1), (120, 200, 255))
    mx, my = (a[0] + b[0]) * 8 + 8, (a[1] + b[1]) * 8 - 8
    d.rectangle((mx - 52, my - 9, mx + 52, my + 9), fill=(24, 24, 28)); d.text((mx - 46, my - 7), 'inside, through 2F', font=font(12, True), fill=(120, 200, 255))
    for leg in c.side:
        for a, b in zip(leg, leg[1:]): arrow(a, b, (255, 240, 170), 2)


def cliff(v):
    art.make(min(v, 2)); c = TC.Cliff().build(); g = c.grid(v); im = render(g)
    for spr, x, y, face, _ in TC.TRAINERS: person(im, spr, x, y, face=face)
    return c, im


if __name__ == '__main__':
    c, im = cliff(3)
    plain = ruler(im.copy(), TC.W, TC.H).crop((22, 14, 22 + TC.W * 16, 14 + TC.H * 16))
    draw_route(im, c)
    pts = [(x, y - 1, str(i + 1), COL['t']) for i, (_, x, y, _, _) in enumerate(TC.TRAINERS)]
    pts += [(x, y, chr(65 + i), COL[k]) for i, (x, y, k, _) in enumerate(TC.FINDS)]
    pts += [(x, y + 1, 'w%d' % (i + 1), COL['w']) for i, (x, y, _) in enumerate(c.mouths)]
    whole = marks(ruler(im, TC.W, TC.H).crop((22, 14, 22 + TC.W * 16, 14 + TC.H * 16)), pts)
    lines = ['The way up (yellow): one switchback',
             '  w1  out of 1F onto the scree (Trainer 1)', '  steps up, the east side, to L1: walk west (Trainer 2)',
             '  chain up, the west side, to L2: walk east (Trainer 3)', '  steps up to L3: walk west (Trainer 4) to w2',
             '  w2  into 2F. Above L3 the face is sheer: no way up', '  w3  out of 2F onto L4: walk west (Trainer 5)',
             '  chain up to L5: walk east over the narrowest ledge (Trainer 6)', '  steps up to L6: walk west (Trainer 7)',
             '  chain up to L7: walk east to w4, 3F, then Victory Village',
             'Every leg runs the whole width; its way up is at the far end, so', 'you always walk past the Trainer. Steps on the east, chains on the',
             'west. Past each way up, a short spur with something on it.',
             'Side way (pale): a chain from L5 to the alcove (Rare Candy).',
             'Trainers (red): Lv 51 to 54']
    lines += ['  %d  %s' % (i + 1, t) for i, (*_, t) in enumerate(TC.TRAINERS)]
    lines += ['Finds (3 Poke Balls, 2 hidden)'] + ['  %s  %s' % (chr(65 + i), t) for i, (*_, t) in enumerate(TC.FINDS)]
    lines += ['Chains V3: hung down a strip of rock worn pale by climbers, in the', "ledges' colours, so each way up shows from across the map.",
              'You climb them yourself (Rock Climb\'s movement, no Pokemon), yes/no first.',
              'Every way up also goes down, so nothing traps you.',
              'The map: 40 x 76 (now 40 x 40), its own tileset; no join to the Gate.',
              'Badge guard: a policeman at the cave mouth in Challenger Gate.']
    label(side(ruler(plain, TC.W, TC.H), ruler(whole, TC.W, TC.H), text_block(lines, 560)), "Challenger's Trail: the cliff (1x, chains V3): as drawn, and with the way up",
          'Seven ledges climbed as one switchback, in two halves: L1-L3 below, L4-L7 above, with 2F between them.').save(os.path.join(OUT, 'trail_1_cliff_whole.png'))
    # close-ups at 3x with the player
    c, im = cliff(3)
    shots = []
    for (x0, y0, w, h, pl, name) in ((16, 55, 20, 15, (28, 67, 'E'), 'the foot: the hiker on the scree, the first steps, L1'),
                                   (0, 47, 20, 14, (8, 58, 'N'), 'the first chain, L1 to L2'),
                                   (2, 16, 24, 16, (8, 30, 'N'), 'a chain, L4 to L5, the narrow ledge and the alcove'),
                                   (0, 0, 24, 16, (8, 14, 'N'), 'the top: the chain to L7, and w4 far right')):
        a = im.copy(); person(a, 'brendan/walking', *pl[:2], face=pl[2])
        a = a.crop((x0 * 16, y0 * 16, (x0 + w) * 16, (y0 + h) * 16)); a = a.resize((a.width * 3, a.height * 3), Image.NEAREST)
        shots.append(label(a, name))
    label(stack(side(shots[0], shots[1]), side(shots[2], shots[3])), "Challenger's Trail: the cliff at 3x, chains V3").save(os.path.join(OUT, 'trail_2_cliff_close_v3.png'))
    # caves
    rows = []
    for n, f, sub in (('1F', CV.floor1, 'From Challenger Gate (bottom left) to the cliff foot (top right). Over the galleries past boulders, or round the pool by Surf.'),
                      ('2F', CV.floor2, 'From the cliff\'s L3 (bottom left) to its L4 (top right). Each gallery a step higher; smashable rocks, a boulder, a side room.'),
                      ('3F', CV.floor3, 'From the top of the cliff (bottom) to Victory Village (top right): round the pit, high way west and north.')):
        r = f(); im = CV.draw(r)
        marks(im, [(x, y, str(i + 1), COL[k]) for i, (x, y, k, _) in enumerate(r.pins)])
        leg = text_block(['%s' % n] + ['  %d  %s' % (i + 1, t) for i, (*_, t) in enumerate(r.pins)], 360)
        rows.append(label(side(im, leg), "Challenger's Trail %s (1x)" % n, sub))
    stack(*rows).save(os.path.join(OUT, 'trail_3_caves.png'))
    # the new art, V1 against V2, 3x
    cells = []
    for v in (1, 2):
        p = art.make(v); row = []
        for n in ('galangal', 'rack'):
            im = p[n]; bg = Image.new('RGBA', im.size)
            for yy in range(0, im.height, 16):
                for xx in range(0, im.width, 16): bg.paste(ts().img(1).convert('RGBA'), (xx, yy))
            bg.alpha_composite(im); row.append(label(bg.resize((bg.width * 3, bg.height * 3), Image.NEAREST), n))
        ch = Image.new('RGBA', (16, 64))
        for k, base in enumerate((0xA9, 0xA9, 0xA9, 0x79)): ch.paste(ts().img(base).convert('RGBA'), (0, k * 16))
        ch.alpha_composite(NEW['chain_top%d' % v], (0, 0))
        for k in (1, 2, 3): ch.alpha_composite(NEW['chain%d' % v], (0, k * 16))
        row.append(label(ch.resize((48, 192), Image.NEAREST), 'chain'))
        cells.append(label(side(*row, gap=24), 'V%d' % v))
    tent = Image.new('RGBA', (48, 48)); import forest_mock as FM
    for j in range(3):
        for i in range(3): tent.paste(cell_img(FM.TENT[j][i]), (i * 16, j * 16))
    mouth = Image.new('RGBA', (64, 32))
    for k in range(4):
        for y in (0, 16): mouth.paste(NEW['mouth%d' % k], (k * 16, y))
    extra = label(side(label(tent.resize((144, 144), Image.NEAREST), "tent (Drake Base Camp's, as is)"),
                       label(mouth.resize((192, 96), Image.NEAREST), "woods' mouth (road -> trees)"), gap=24), 'Reused / no pass needed')
    label(stack(*cells, extra), 'New art at 3x: V1 first pass, V2 perspective, shading and colour pass',
          'Galangal and rack in General palette 2; the chain in palette 3 over General rock. No new palette.').save(os.path.join(OUT, 'art_sheet.png'))
