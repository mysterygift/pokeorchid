"""G10: Silph's signal set, the machine Matt sets up in the Tiksi Temple hall (story_plan.md, Tiksi beat 15).

A 32 x 32 object sprite with two frames, running and dead. Silph built it for the mines, to send a call through solid
rock, so it's plain matte work metal: no shiny rims.

  V1  the signal set: a squat case on skids, two dials, a lamp, and a mast with three prongs. Its cable runs off to the pool.
  V2  a thumper: a frame over a striking plate, with a weight that beats on the rock.

usage, from the repo root:
  .venv/bin/python -B dev_scripts/g10_tiksi/machine.py mock <folder>     the mockup sheet, both versions in the hall
  .venv/bin/python -B dev_scripts/g10_tiksi/machine.py install V1|V2     writes the picked one (after the owner picks)
"""
import os
import sys
from PIL import Image, ImageDraw

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..', '..'))

K = (44, 36, 56)        # outline
D = (76, 76, 92)        # dark metal
M = (112, 116, 132)     # mid
L = (152, 156, 172)     # light
H = (192, 196, 208)     # top faces
Y = (248, 208, 96)      # lamp, lit
YD = (216, 152, 48)     # lamp, its dark side
R = (200, 64, 56)       # the red bands Silph paints on its work gear
C = (40, 40, 48)        # cable
CH = (80, 80, 96)       # cable's lit side
G = (224, 224, 200)     # dial faces
S = (130, 126, 158)     # floor shadow (the hall stone's own shade)
OFF = {Y: (120, 112, 104), YD: (88, 84, 80), G: (176, 176, 160)}   # the dead frame: lamp out, dials dull


class Pic:
    def __init__(s): s.im = Image.new('RGBA', (32, 32)); s.d = ImageDraw.Draw(s.im)
    def px(s, x, y, c):
        if 0 <= x < 32 and 0 <= y < 32: s.im.putpixel((x, y), c + (255,))
    def rect(s, x0, y0, x1, y1, c): s.d.rectangle((x0, y0, x1, y1), fill=c + (255,))
    def box(s, x0, y0, x1, y1, c): s.d.rectangle((x0, y0, x1, y1), outline=K + (255,), fill=c + (255,))
    def line(s, a, b, c): s.d.line((a, b), fill=c + (255,))


def shadow(p, x0, x1, y0, y1):
    """a flat oval on the floor, low and to the right"""
    cx, cy, rx, ry = (x0 + x1) / 2, (y0 + y1) / 2, (x1 - x0) / 2, (y1 - y0) / 2
    for y in range(y0, y1 + 1):
        for x in range(x0, x1 + 1):
            if ((x - cx) / rx) ** 2 + ((y - cy) / ry) ** 2 <= 1: p.px(x, y, S)


def cable(p, pts):
    for (x0, y0), (x1, y1) in zip(pts, pts[1:]):
        p.line((x0, y0 + 1), (x1, y1 + 1), K); p.line((x0, y0), (x1, y1), C); p.line((x0, y0 - 1), (x1, y1 - 1), CH)


def v1(on=True):
    p = Pic()
    shadow(p, 6, 30, 25, 31)
    # its cable, from the back of the case up over the lip and down into the pool
    cable(p, [(9, 16), (8, 11), (8, 5), (9, 0)])
    # the skids
    p.box(7, 27, 12, 29, D); p.box(19, 27, 24, 29, D)
    # the case: its top in light, its front in mid, a dark right side for depth
    p.box(6, 15, 25, 27, M)
    p.rect(7, 16, 24, 18, H)                      # top face
    p.line((7, 19), (24, 19), K)                  # the top's front edge
    p.rect(23, 20, 24, 26, D)                     # right side in shade
    p.rect(7, 25, 22, 26, D)                      # foot of the front, in its own shadow
    p.rect(7, 20, 22, 20, R)                      # Silph's red band
    p.box(8, 21, 15, 24, G)                       # a long meter, its needle over to one side
    p.line((13, 22), (14, 23), K) if on else p.line((9, 23), (10, 22), K)
    for x in (17, 19, 21):                        # three switches
        p.box(x, 21, x + 1, 24, D); p.px(x, 22 if on else 23, L)
    # the lamp on the top, front right
    p.box(20, 12, 23, 15, YD); p.rect(21, 13, 22, 14, Y)
    # the mast: a post through two coils, three prongs at the top
    p.box(14, 4, 16, 16, L); p.line((16, 5), (16, 15), D)
    for y in (7, 11):
        p.box(12, y, 18, y + 1, M); p.line((13, y), (17, y), H)
    for a, b in (((15, 4), (15, 1)), ((14, 4), (11, 1)), ((16, 4), (19, 1))):
        p.line(a, b, K)
    p.px(15, 0, K); p.px(10, 1, K); p.px(20, 1, K)
    return off(p.im) if not on else p.im


def v2(on=True):
    p = Pic()
    shadow(p, 4, 30, 24, 31)
    cable(p, [(26, 13), (27, 8), (27, 3), (26, 0)])
    # the striking plate on the rock
    p.box(8, 25, 23, 29, D); p.rect(9, 26, 22, 26, M)
    # two posts and a cross-beam
    p.box(8, 4, 10, 25, L); p.line((10, 5), (10, 24), D)
    p.box(21, 4, 23, 25, L); p.line((23, 5), (23, 24), D)
    p.box(7, 2, 24, 5, M); p.rect(8, 3, 23, 3, H)
    p.rect(8, 5, 23, 5, R)
    # the weight, raised when running, down on the plate when dead
    y = 9 if on else 18
    p.line((15, 6), (15, y), K); p.line((16, 6), (16, y), C)
    p.box(11, y, 20, y + 6, M); p.rect(12, y + 1, 19, y + 1, H); p.rect(19, y + 2, 19, y + 5, D)
    p.rect(12, y + 3, 18, y + 3, R)
    # a control box on the right post, with its lamp
    p.box(24, 13, 28, 19, M); p.rect(25, 14, 27, 14, H); p.box(25, 16, 27, 18, YD); p.px(26, 17, Y)
    return off(p.im) if not on else p.im


def off(im):
    px = im.load()
    for y in range(im.height):
        for x in range(im.width):
            c = px[x, y]
            if c[3] and c[:3] in OFF: px[x, y] = OFF[c[:3]] + (255,)
    return im


def sheet(folder):
    """each version running and dead, alone at x4, then in the hall at x2 beside Matt"""
    hall = os.path.join(folder, 'temple_hall.png')
    if not os.path.exists(hall):
        sys.path.insert(0, os.path.join(ROOT, 'dev_scripts', 'tiksi'))
        os.system(f'cd {ROOT} && "{sys.executable}" -B dev_scripts/tiksi/temple.py "{folder}"')
    base = Image.open(os.path.join(folder, 'temple_empty.png')).convert('RGBA')
    matt = Image.open(os.path.join(ROOT, 'graphics/object_events/pics/people/matt.png'))
    mattpal = [tuple(map(int, l.split())) for l in open(os.path.join(ROOT, 'graphics/object_events/palettes/matt.pal')).read().split('\n')[3:19]]
    m = Image.new('RGBA', (16, 32))
    for y in range(32):
        for x in range(16):
            i = matt.getpixel((16 * 1 + x, y))           # frame 1: facing up
            if i: m.putpixel((x, y), mattpal[i] + (255,))
    W = 32 * 4 * 2 + 40
    out = Image.new('RGBA', (2 * (W + 20) + 20, 4 * 32 + 30 + 16 * 2 * 9 + 60), (40, 40, 48, 255))
    d = ImageDraw.Draw(out)
    for k, (name, f) in enumerate((('V1  the signal set', v1), ('V2  the thumper', v2))):
        X = 20 + k * (W + 20)
        d.text((X, 6), name + '   (running, dead)', fill=(240, 240, 240))
        for j, on in enumerate((True, False)):
            out.alpha_composite(f(on).resize((128, 128), Image.NEAREST), (X + j * 136, 22))
        # in the hall: the upper terrace, rows 4 to 12, columns 5 to 20; the machine at (14,12), Matt at (12,12)
        crop = base.crop((7 * 16, 5 * 16, 19 * 16, 14 * 16)).copy()
        for (tx, ty, spr) in ((12, 12, m), (14, 12, f(True))):
            w = spr.width; crop.alpha_composite(spr, (tx * 16 + 8 - w // 2 - 7 * 16, ty * 16 + 16 - spr.height - 5 * 16))
        out.alpha_composite(crop.resize((crop.width * 3 // 2 * 1, crop.height * 3 // 2), Image.NEAREST), (X, 22 + 128 + 16))
    out.save(os.path.join(folder, 'g10_machine.png')); print(os.path.join(folder, 'g10_machine.png'))


def install(pick):
    """the picked version: two frames side by side, 64 x 32, with its own palette"""
    f = {'V1': v1, 'V2': v2}[pick]
    im = Image.new('RGBA', (64, 32)); im.alpha_composite(f(True), (0, 0)); im.alpha_composite(f(False), (32, 0))
    cols = sorted({im.getpixel((x, y))[:3] for y in range(32) for x in range(64) if im.getpixel((x, y))[3]}, key=sum)
    assert len(cols) <= 15, len(cols)
    pal = [(115, 197, 164)] + cols
    out = Image.new('P', im.size, 0); out.putpalette([v for c in pal + [(0, 0, 0)] * (16 - len(pal)) for v in c])
    for y in range(32):
        for x in range(64):
            c = im.getpixel((x, y))
            if c[3]: out.putpixel((x, y), pal.index(c[:3]))
    out.save(os.path.join(ROOT, 'graphics/object_events/pics/misc/signal_machine.png'), bits=4)
    open(os.path.join(ROOT, 'graphics/object_events/palettes/signal_machine.pal'), 'w', newline='').write(
        'JASC-PAL\r\n0100\r\n16\r\n' + ''.join('%d %d %d\r\n' % c for c in (pal + [(0, 0, 0)] * 16)[:16]))
    print(pick, len(cols), 'colours')


if __name__ == '__main__':
    if sys.argv[1] == 'mock': sheet(sys.argv[2])
    else: install(sys.argv[2])
