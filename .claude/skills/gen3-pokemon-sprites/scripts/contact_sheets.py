#!/usr/bin/env python3
"""Contact sheets of the Gen 1-3 GBA sprites (front | back, 2x) for studying the style.

    .venv/bin/python .claude/skills/gen3-pokemon-sprites/scripts/contact_sheets.py OUTDIR
        [--per 24] [--scale 2] [--only 1-151 | --names pikachu,geodude,...]

Each cell shows front frame 0 and the back sprite on a light grey card, with the dex number.
"""
import argparse
import os

from PIL import Image, ImageDraw

from corpus import load_species_sprites

BG = (236, 236, 228)
CARD = (250, 250, 244)


def to_rgba(s, scale):
    im = Image.new("RGBA", (64, 64))
    for y in range(64):
        for x in range(64):
            i = s.px[y][x]
            if i:
                im.putpixel((x, y), s.pal[i] + (255,))
    return im.resize((64 * scale, 64 * scale), Image.NEAREST)


def sheet(items, scale, cols):
    cw, ch = 64 * scale * 2 + 12, 64 * scale + 16
    rows = (len(items) + cols - 1) // cols
    out = Image.new("RGB", (cols * cw + 4, rows * ch + 4), BG)
    d = ImageDraw.Draw(out)
    for k, (num, folder, fr, _f2, bk) in enumerate(items):
        x, y = 4 + (k % cols) * cw, 4 + (k // cols) * ch
        d.rectangle([x, y, x + cw - 6, y + ch - 6], fill=CARD)
        out.paste(to_rgba(fr, scale), (x + 2, y + 12), to_rgba(fr, scale))
        b = to_rgba(bk, scale)
        out.paste(b, (x + 4 + 64 * scale, y + 12), b)
        d.text((x + 3, y + 1), "%03d %s" % (num, folder), fill=(60, 60, 60))
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("out")
    ap.add_argument("--per", type=int, default=24)
    ap.add_argument("--cols", type=int, default=4)
    ap.add_argument("--scale", type=int, default=2)
    ap.add_argument("--only")
    ap.add_argument("--names")
    a = ap.parse_args()
    items = load_species_sprites()
    if a.only:
        lo, hi = map(int, a.only.split("-"))
        items = [i for i in items if lo <= i[0] <= hi]
    if a.names:
        want = a.names.split(",")
        items = sorted([i for i in items if i[1] in want], key=lambda i: want.index(i[1]))
    os.makedirs(a.out, exist_ok=True)
    for n in range(0, len(items), a.per):
        chunk = items[n:n + a.per]
        p = os.path.join(a.out, "sheet_%03d-%03d.png" % (chunk[0][0], chunk[-1][0]))
        sheet(chunk, a.scale, a.cols).save(p)
        print(p)


if __name__ == "__main__":
    main()
