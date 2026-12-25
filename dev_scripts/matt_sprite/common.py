"""Shared bits for the Matt mockups: paths, palette-indexed pictures, sheets. Writes only into this folder."""
import os

from PIL import Image, ImageDraw, ImageFont

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
PICS = os.path.join(ROOT, "graphics/trainers/front_pics/")
PEOPLE = os.path.join(ROOT, "graphics/object_events/pics/people/")
PALS = os.path.join(ROOT, "graphics/object_events/palettes/")
BG = (115, 197, 164)          # the transparent colour every Gen 3 sprite sheet uses
PAPER = (248, 248, 240)
INK = (40, 40, 48)


def load_pal(path):
    lines = open(path).read().split()
    n = int(lines[2])
    v = list(map(int, lines[3:3 + n * 3]))
    return [tuple(v[i * 3:i * 3 + 3]) for i in range(n)]


def pal_of(im):
    p = im.getpalette()
    return [tuple(p[i * 3:i * 3 + 3]) for i in range(16)]


def grid(im):
    """an indexed picture as a list of rows of palette numbers"""
    return [[im.getpixel((x, y)) & 15 for x in range(im.width)] for y in range(im.height)]


def paint(g, pal, bg=None):
    h, w = len(g), len(g[0])
    out = Image.new("RGBA", (w, h), (bg + (255,)) if bg else (0, 0, 0, 0))
    px = out.load()
    for y in range(h):
        for x in range(w):
            if g[y][x]:
                px[x, y] = pal[g[y][x]] + (255,)
    return out


def used(g):
    return sorted({v for r in g for v in r})


def font(size=12):
    for f in ("/System/Library/Fonts/Supplemental/Arial.ttf", "/System/Library/Fonts/Helvetica.ttc"):
        if os.path.exists(f):
            return ImageFont.truetype(f, size)
    return ImageFont.load_default()


def sheet(path, title, panels, scale, notes=(), cols=None, pad=16):
    """panels: (label, RGBA image). Each is drawn at scale on the sprite background, labelled above, in rows of cols"""
    cols = cols or len(panels)
    ft, fb = font(18), font(13)
    rows = [panels[i:i + cols] for i in range(0, len(panels), cols)]
    cw = max(p.width for _, p in panels) * scale
    ch = max(p.height for _, p in panels) * scale
    W = pad + cols * (cw + pad)
    H = 44 + len(rows) * (ch + 24 + pad) + 18 * len(notes) + pad
    out = Image.new("RGBA", (max(W, 640), H), PAPER + (255,))
    d = ImageDraw.Draw(out)
    d.text((pad, 12), title, fill=INK, font=ft)
    y = 44
    for r in rows:
        x = pad
        for label, p in r:
            d.text((x, y), label, fill=INK, font=fb)
            tile = Image.new("RGBA", p.size, BG + (255,))
            tile.alpha_composite(p)
            out.alpha_composite(tile.resize((p.width * scale, p.height * scale), Image.NEAREST), (x, y + 20))
            x += cw + pad
        y += ch + 24 + pad
    for n in notes:
        d.text((pad, y), n, fill=INK, font=fb)
        y += 18
    out.save(os.path.join(HERE, path))
    return out


def stack(path, title, blocks, notes=(), pad=16):
    """blocks: (label, RGBA image, scale), one under another, each on the sprite background"""
    ft, fb = font(18), font(13)
    W = pad * 2 + max(im.width * s for _, im, s in blocks)
    H = 44 + sum(im.height * s + 20 + pad for _, im, s in blocks) + 18 * len(notes) + pad
    out = Image.new("RGBA", (max(W, 640), H), PAPER + (255,))
    d = ImageDraw.Draw(out)
    d.text((pad, 12), title, fill=INK, font=ft)
    y = 44
    for label, im, s in blocks:
        d.text((pad, y), label, fill=INK, font=fb)
        tile = Image.new("RGBA", im.size, BG + (255,))
        tile.alpha_composite(im)
        out.alpha_composite(tile.resize((im.width * s, im.height * s), Image.NEAREST), (pad, y + 20))
        y += im.height * s + 20 + pad
    for n in notes:
        d.text((pad, y), n, fill=INK, font=fb)
        y += 18
    out.save(os.path.join(HERE, path))
    return out
