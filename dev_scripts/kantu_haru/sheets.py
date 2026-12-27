"""Draw the mockup sheets into mockups/. usage: ../../.venv/bin/python -B sheets.py"""
from lib import *
import kantu, route304
OUT = os.path.join(HERE, 'mockups'); SH, GA = 'gTileset_TosaReserveShrines', 'gTileset_Galangal'
RED, ORANGE, BLUE, PURPLE = (214, 48, 49), (225, 112, 0), (30, 90, 200), (130, 60, 180)
k = kantu.build(); r = route304.build(); assert not k.check() and not r.check(), (k.check(), r.check())
for y in range(84):
    for x in range(65):
        if k.g[y][x] in WET: k.solid[y][x] = 1
ball = Image.open(ROOT + '/graphics/object_events/pics/misc/ball_poke.png')


def dress(im, people, balls):
    for b in balls:
        s = ball.crop((0, 0, 16, ball.height)); a = s.convert('RGBA'); z = Image.new('L', s.size); z.putdata([255 if v else 0 for v in s.getdata()]); a.putalpha(z)
        im.alpha_composite(a, (b[0] * 16, b[1] * 16 + 16 - ball.height))
    for p in sorted(people, key=lambda p: p[2]): kit.person(im, p[0], p[1], p[2], face=p[3])
    return im


ki = dress(draw(k.g, SH), [*kantu.PEOPLE, ('wally', *kantu.HARU, 'N'), ('brendan', 42, 64, 'W')], kantu.BALLS)
ri = dress(draw(r.g, GA), route304.PEOPLE, route304.BALLS)
_, _, k0, _ = load('KantuFalls'); _, _, r0, _ = load('Route304')


def line(im, pts, col, k=16, off=0):
    d = ImageDraw.Draw(im, 'RGBA'); p = [(x * k + k // 2 + off, y * k + k // 2 + off) for x, y in pts]
    d.line(p, fill=(255, 255, 255, 230), width=7, joint='curve'); d.line(p, fill=col + (255,), width=4, joint='curve')


def stack(ims, gap=12):
    o = Image.new('RGBA', (max(i.width for i in ims), sum(i.height for i in ims) + gap * (len(ims) - 1)), (24, 24, 28, 255)); y = 0
    for i in ims: o.alpha_composite(i, (0, y)); y += i.height + gap
    return o


def save(im, n): im.convert('RGB').save(os.path.join(OUT, n)); print(n, im.size)


box = (22 * 16, 40 * 16, 65 * 16, 84 * 16)
a = kit.label(draw(k0, SH).crop(box), 'NOW'); b = kit.label(ki.crop(box), 'MOCKUP')
o = Image.new('RGBA', (a.width + b.width + 12, a.height), (24, 24, 28, 255)); o.alpha_composite(a, (0, 0)); o.alpha_composite(b, (a.width + 12, 0))
save(kit.label(o, 'Kantu Waterfalls, east side', 'Haru looks out at the falls on the last islet, before the bridge everyone from the south has to cross.'), '1_kantu_before_after.png')
save(stack([kit.label(draw(r0, 'gTileset_TosaPort'), 'NOW: Route 304, 50 wide'), kit.label(ri, 'MOCKUP: Route 304, 76 wide', 'Open meadow by the falls, parkland in the middle, close woods by Galangal Forest.')]), '2_route304_before_after.png')

# both maps joined, with the ways drawn on
J = Image.new('RGBA', ((65 - 28 + 76) * 16, (84 - 26) * 16), (24, 24, 28, 255))
J.alpha_composite(ki.crop((28 * 16, 26 * 16, 65 * 16, 84 * 16)), (0, 0)); J.alpha_composite(ri, (37 * 16, 0)); jn = J.copy()
kt = lambda ps: [(x - 28, y - 26) for x, y in ps]; rt = lambda ps: [(x + 37, y) for x, y in ps]


def way(m, *pts, avoid=()):
    o = []
    for a, b in zip(pts, pts[1:]):
        s, p = m.walk(a, blocked=[c for c in avoid if c not in (a, b)]); assert b in s, (a, b); o += route(p, b)
    return o


grass = lambda m: [(x, y) for y in range(m.H) for x in range(m.W) if m.g[y][x] in (TALL, 0x1C6, 0x1C7, 0x12E)]
line(J, kt(way(k, (46, 68), (49, 67), (49, 64), (48, 63), (46, 63), (43, 61))), ORANGE)
line(J, kt(way(k, (37, 57), (58, 49), (64, 48))) + rt(way(r, (0, 22), (30, 24), (48, 23), (57, 19), (60, 15))), ORANGE)
line(J, rt(way(r, (20, 14), (22, 5), (30, 6), (38, 9), (38, 12), (38, 14))), BLUE)
line(J, rt(way(r, (57, 10), (56, 7), (60, 5), (65, 7), (65, 14))), PURPLE)
line(J, kt(way(k, (29, 79), (45, 74), (45, 67), (45, 64), (42, 61), (37, 57), (58, 41), (64, 41), avoid=grass(k))) + rt(way(r, (0, 15), (30, 14), (75, 14), avoid=grass(r))), RED)
save(kit.label(J, 'The whole walk, Kantu Waterfalls to Galangal Forest',
     'RED main way, no tall grass.   ORANGE optional: the right-hand bridge, and the southern way through the woods.\nBLUE northern shelf, back by a ledge.   PURPLE glade by the forest, back by a ledge.'), '3_whole_walk.png')


def close(im, x0, y0, w, h, t, s, n): c = im.crop((x0 * 16, y0 * 16, (x0 + w) * 16, (y0 + h) * 16)); save(kit.label(c.resize((c.width * 3, c.height * 3), 0), t, s), n)


close(ki, 34, 56, 21, 17, 'Haru on the last islet (3x)', 'The right-hand bridge comes up behind a ledge: grass, a Trainer and an item, then hop west to Haru.', '4_haru.png')
close(ri, 20, 2, 21, 15, 'Route 304, the shelf (3x)', 'The ledge turns a proper corner: hop off it south or west. Way up on the left.', '5_shelf.png')
close(ri, 40, 0, 36, 28, 'Route 304, the woods end (3x)', 'Two ledges, one down to the southern way and one down to the forest mouth.', '6_woods.png')
