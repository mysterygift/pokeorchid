"""Shared pieces for the new intro mockups: the game's own message box and font, Palm's picture, the title scene."""
import os
import sys
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, os.path.join(ROOT, 'dev_scripts', 'orchid_ui'))
import gamefont  # noqa: E402

REF = os.path.join(HERE, 'ref')
W, H = 240, 160
INK = (40, 40, 64)
SHADE = (192, 192, 184)
WHITE = (248, 248, 248)


class _RGB:
    """gamefont.draw_text wants a canvas with set(x, y, c); here c is an RGB(A) tuple."""
    def __init__(self, im):
        self.im, self.px = im, im.load()

    def set(self, x, y, c):
        if c is not None and 0 <= x < self.im.width and 0 <= y < self.im.height:
            self.px[x, y] = c if len(c) == 4 or self.im.mode == 'RGB' else c + (255,)


def text(im, x, y, s, fg=INK, sh=SHADE, font='normal'):
    return gamefont.draw_text(_RGB(im), x, y, s, fg, sh, font=font)


def width(s, font='normal'):
    return gamefont.text_width(s, font)


def msgbox(im, lines, arrow=False):
    """The field message box as the game draws it (x 2-237, y 114-157), text from (16, 121) on a 16px pitch."""
    box = Image.open(os.path.join(REF, 'msgbox.png')).convert('RGBA')
    im.alpha_composite(box, (0, 112))
    for i, s in enumerate(lines):
        text(im, 16, 120 + 16 * i, s)
    if arrow:
        ax, ay = 16 + width(lines[-1]) + 2, 121 + 16 * (len(lines) - 1) + 4
        for r, (a, b) in enumerate(((0, 4), (1, 3), (2, 2))):
            for x in range(a, b + 1):
                im.putpixel((ax + x, ay + r), (224, 8, 8, 255))
    return im


def palm(flip=False):
    im = Image.open(os.path.join(ROOT, 'graphics', 'orchid_intro', 'palm.png')).convert('RGBA')
    px = im.load()
    for y in range(64):
        for x in range(64):
            if px[x, y][:3] == (115, 197, 164):
                px[x, y] = (0, 0, 0, 0)
    return im.transpose(Image.FLIP_LEFT_RIGHT) if flip else im


def keyed(path, key=None):
    """A game PNG with its index-0 colour made transparent."""
    p = Image.open(path)
    im = p.convert('RGBA')
    if p.mode == 'P':
        k = tuple(p.getpalette()[:3])
        px = im.load()
        for y in range(im.height):
            for x in range(im.width):
                if px[x, y][:3] == k:
                    px[x, y] = (0, 0, 0, 0)
    return im


def player(gender):
    return keyed(os.path.join(ROOT, 'graphics', 'trainers', 'front_pics', ('brendan' if gender == 0 else 'may') + '.png')).crop((0, 0, 64, 64))


def title_scene(lift=34):
    """The title's BG0, raised so its sea shows above the message box (BG0 scrolls; the sea's bottom rows repeat)."""
    src = Image.open(os.path.join(REF, 'title_bg0.png')).convert('RGBA')
    im = Image.new('RGBA', (W, H))
    im.paste(src.crop((0, lift, W, H)), (0, 0))
    sea = src.crop((0, H - 8, W, H))
    for y in range(H - lift, H, 8):
        im.paste(sea, (0, y))
    return im


def up(im, s=3):
    return im.convert('RGB').resize((im.width * s, im.height * s), Image.NEAREST)
