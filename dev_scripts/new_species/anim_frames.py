#!/usr/bin/env python3
"""B frames (the second front frame) for the Orchid species, so they animate when sent out.

Reads graphics/pokemon/<name>/front.png (frame A, the source of truth) and writes
graphics/pokemon/<name>/anim_front.png: 64x128, frame A on top, frame B below, same palette.
Each B pose is made with `lift`: everything inside columns x0..x1 above row `cut` moves up `k`
pixels and the gap is filled by repeating row `cut`, so outlines stay joined and no new colours
appear. Re-run after redrawing any front.png.

    .venv/bin/python dev_scripts/new_species/anim_frames.py [--preview OUT.png]
"""
import os
import sys

from PIL import Image, ImageDraw

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))

# name -> list of ops, applied in order: (cut, k, x0, x1) is a lift; ("close", ...) is close_jaws
POSES = {
    "pinguin":    [(27, 2, 20, 44)],                       # cranes its neck to crow
    "iyepure":    [(27, 2, 12, 52)],                       # rears up, sprouts bounce
    "torpesquid": [(34, 3, 8, 58)],                        # mantle lifts off the tentacles
    "purrchi":    [(30, 2, 31, 52), (28, 2, 8, 20)],       # head and tail up
    "laomeow":    [(34, 2, 17, 27), (36, 2, 8, 16)],       # kicks its paws and tail
    "mayfleye":   [(30, 3, 8, 58)],                        # wings lift
    # jaws snap shut (owner, 2026-12-11): upper shell drops 10 px over the mouth
    "mawlusc":    [("close", 30, 10, (13, 46, 17, 45), {5, 10, 11, 12})],
}


def lift(px, cut, k, x0, x1):
    out = [row[:] for row in px]
    for x in range(x0, x1 + 1):
        for y in range(cut):
            ny = y - k
            if ny >= 0:
                out[ny][x] = px[y][x]
        for y in range(max(0, cut - k), cut):
            out[y][x] = px[cut][x]
    # anything that moved off the top is lost; make sure nothing was there
    for x in range(x0, x1 + 1):
        assert all(px[y][x] == 0 for y in range(k)), "lift pushes pixels off the canvas"
    return out


def close_jaws(px, split, k, box, interior):
    """Shut a gaping mouth. Everything above row `split` except the mouth interior (palette
    indices `interior` inside box x0..x1, y0..y1) drops `k` px onto the lower jaw. The mouth
    interior below is painted with the darkest interior colour, so the gaps between the
    interlocking teeth read as a closed seam, and the creature inside disappears."""
    x0, x1, y0, y1 = box
    seam = min(interior)
    inside = lambda x, y: x0 <= x <= x1 and y0 <= y <= y1
    base = [[0] * 64 for _ in range(64)]
    for y in range(split, 64):
        for x in range(64):
            v = px[y][x]
            base[y][x] = seam if (v in interior and inside(x, y)) else v
    for y in range(split):
        for x in range(64):
            v = px[y][x]
            if v and not (v in interior and inside(x, y)) and y + k < 64:
                base[y + k][x] = v
    # plug holes left inside the mouth (interior pixels of the upper shell that were dropped)
    for y in range(y0, y1 + 1):
        for x in range(x0, x1 + 1):
            if base[y][x] == 0 and any(base[y][xx] for xx in range(x0 - 1, x)) \
                    and any(base[y][xx] for xx in range(x + 1, x1 + 2)) \
                    and any(base[yy][x] for yy in range(0, y)) and any(base[yy][x] for yy in range(y + 1, 64)):
                base[y][x] = seam
    # stray specks (the creature's eye shine) left floating in the seam
    for y in range(y0, y1 + 1):
        for x in range(x0, x1 + 1):
            if base[y][x] and base[y][x] != seam and base[y][x] not in interior:
                n = sum(base[y + dy][x + dx] == seam for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)))
                if n >= 3:
                    base[y][x] = seam
    return base


def make(name):
    path = os.path.join(ROOT, "graphics", "pokemon", name)
    src = Image.open(os.path.join(path, "front.png"))
    assert src.mode == "P" and src.size == (64, 64), (name, src.mode, src.size)
    a = [[src.getpixel((x, y)) for x in range(64)] for y in range(64)]
    b = a
    for op in POSES[name]:
        b = close_jaws(b, *op[1:]) if op[0] == "close" else lift(b, *op)
    sheet = Image.new("P", (64, 128))
    sheet.putpalette(src.getpalette())
    if "transparency" in src.info:
        sheet.info["transparency"] = src.info["transparency"]
    sheet.putdata([v for row in a + b for v in row])
    sheet.save(os.path.join(path, "anim_front.png"))
    return src, a, b


def preview(out, frames, scale=4):
    w = 64 * scale
    im = Image.new("RGB", (len(frames) * (w + 8), 2 * w + 30), (236, 236, 228))
    d = ImageDraw.Draw(im)
    for i, (name, src, a, b) in enumerate(frames):
        pal = src.getpalette()
        for j, fr in enumerate((a, b)):
            x0, y0 = i * (w + 8), 14 + j * (w + 4)
            d.rectangle([x0, y0, x0 + w - 1, y0 + w - 1], fill=(248, 248, 240))
            for y in range(64):
                for x in range(64):
                    v = fr[y][x]
                    if v:
                        c = tuple(pal[v * 3:v * 3 + 3])
                        d.rectangle([x0 + x * scale, y0 + y * scale, x0 + x * scale + scale - 1,
                                     y0 + y * scale + scale - 1], fill=c)
        d.text((i * (w + 8), 1), name, fill=(0, 0, 0))
    im.save(out)


def main():
    frames = [(n,) + make(n) for n in POSES]
    if "--preview" in sys.argv:
        preview(sys.argv[sys.argv.index("--preview") + 1], frames)
    print("wrote anim_front.png for", ", ".join(POSES))


if __name__ == "__main__":
    main()
