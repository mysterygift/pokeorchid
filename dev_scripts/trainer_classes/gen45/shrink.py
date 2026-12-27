"""Mockup: the battle pictures shrunk to fit 64 x 64 whole, beside the cropped ones -> out/shrink_compare.png. Installs nothing.
The owner picked B on 2026-12-27.
A = cropped. B = plain nearest-pixel shrink, what convert.py installs. C = each new pixel takes the colour covering most of it, with dark
outline and small bright details weighted up so lines don't break. No new colours are made in either."""
import os

from PIL import Image, ImageDraw, ImageFont

import convert as cv

NAMES = ["road_hog", "rocker", "burglar", "cute_couple", "medium"]


def cover(g):
    w, h = cv.size(g)
    sx, sy = len(g[0]) / w, len(g) / h

    def pick(x, y):
        n = {}
        for j in range(int(y * sy), min(len(g), int((y + 1) * sy - 1e-9) + 1)):
            for i in range(int(x * sx), min(len(g[0]), int((x + 1) * sx - 1e-9) + 1)):
                a = (min(i + 1, (x + 1) * sx) - max(i, x * sx)) * (min(j + 1, (y + 1) * sy) - max(j, y * sy))
                c = g[j][i]
                k = 1.0 if c is None else 1.45 if sum(c) < 130 else 1.15 if sum(c) > 690 else 1.0
                n[c] = n.get(c, 0) + a * k
        return max(n, key=n.get)
    return cv.place([[pick(x, y) for x in range(w)] for y in range(h)])


def main():
    k, pad, left = 4, 12, 150
    im = Image.new("RGB", (left + len(NAMES) * (64 * k + pad), 3 * (64 * k + pad) + 34 + 90), (236, 236, 232))
    d = ImageDraw.Draw(im)
    f = ImageFont.load_default(18)
    for c, n in enumerate(NAMES):
        g = cv.art(n)
        w, h = cv.size(g)
        x = left + c * (64 * k + pad)
        d.text((x, 8), f"{n.replace('_', ' ').title()}  {len(g[0])}x{len(g)} > {w}x{h}", (20, 20, 20), f)
        for r, v in enumerate((cv.cropped(n), cv.front(n), cover(g))):
            (q,), pal = cv.palette(n, [v])
            p = cv.image(q, pal).convert("RGB")
            im.paste(p.resize((64 * k, 64 * k), 0), (x, 34 + r * (64 * k + pad)))
            im.paste(p, (x + r * 84, 34 + 3 * (64 * k + pad)))
    for r, t in enumerate(("A  Cropped", "B  Shrunk,\n    plain", "C  Shrunk,\n    outlines kept")):
        d.text((8, 34 + r * (64 * k + pad) + 110), t, (20, 20, 20), f)
    d.text((8, 34 + 3 * (64 * k + pad) + 20), "Actual size\nA, B, C", (20, 20, 20), f)
    im.save(os.path.join(cv.HERE, "out/shrink_compare.png"))


if __name__ == "__main__":
    main()
