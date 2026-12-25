#!/usr/bin/env python3
"""B frames (the second front frame) for the Orchid species, so they animate when sent out.

Reads graphics/pokemon/<name>/front.png (frame A, the source of truth) and writes
graphics/pokemon/<name>/anim_front.png: 64x128, frame A on top, frame B below, same palette.
B poses are built from a few pixel operations (see POSES), none of which add colours
(or, with `image`, taken from a B frame rendered from the 3D model):
  lift      everything in columns x0..x1 above a cut row moves up k px, the gap filled by
            repeating the cut row (necks, mantles, wings)
  bend      a limb curls while staying attached: columns (or rows) shift more the farther
            they are from the joint (flippers, tails, tentacles)
  recolour  repaint indices inside a box (closing mouths)
  close     an upper shell drops over a gaping mouth (Mawlusc)
  rotate / set  free rotation of a limb, single-pixel touch-ups
Re-run after redrawing any front.png.

    .venv/bin/python dev_scripts/new_species/anim_frames.py [--preview OUT.png]
"""
import os
import sys

from PIL import Image, ImageDraw

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))

# name -> list of ops, applied in order: (cut, k, x0, x1) is a lift; ("close", ...) is close_jaws


POSES = {
    # flaps both flippers up (owner, 2026-12-11)
    "pinguin":    [("bend", (17, 22, 33, 43), "v", 23, -5, 1.0),
                   ("bend", (41, 47, 33, 45), "v", 40, -5, 1.0)],
    "iyepure":    [(27, 2, 12, 52)],                       # rears up, sprouts bounce
    # closes its mouth and curls its tentacles (owner, 2026-12-11)
    "torpesquid": [("recolour", (25, 31, 22, 25), {10: 2, 8: 2, 9: 4}),
                   ("recolour", (25, 31, 26, 28), {10: 4, 8: 4, 9: 6}),
                   ("bend", (6, 17, 41, 52), "v", 18, -4, 1.3),       # left tentacle curls up
                   ("bend", (45, 59, 38, 50), "v", 44, 3, 1.3),       # right tentacle droops
                   ("bend", (6, 18, 53, 62), "h", 52, -3, 1.0),       # lower ones splay out
                   ("bend", (40, 52, 53, 60), "h", 52, 3, 1.0)],
    # wags its tail (owner, 2026-12-11)
    "purrchi":    [("bend", [(4, 22, 14, 28), (4, 17, 29, 33)], "h", 34, -6, 1.0)],
    # closes its mouth (owner, 2026-12-11): tongue becomes fur, the dark lip line stays
    "laomeow":    [("recolour", (34, 37, 28, 31), {6: 1})],
    "mayfleye":   [(30, 3, 8, 58)],                        # wings lift
    # jaws snap shut (owner, 2026-12-11): upper shell drops 10 px over the mouth
    "mawlusc":    [("close", 30, 10, (13, 46, 17, 45), {5, 10, 11, 12})],
    # opens its mouth and lashes its poisoned tongue out along its face, towards the viewer;
    # rendered from the 3D model (dev_scripts/new_species/lumewt/lumewt.py writes front_b.png)
    "lumewt":     [("image", "graphics/pokemon/lumewt/front_b.png")],
    # tosses its snout up while its horns flare brighter (they glow in the dark)
    "gyrewt":     [("bend", (0, 13, 24, 37), "v", 14, -2, 1.2),
                   ("recolour", (11, 30, 12, 32), {10: 11, 9: 10})],
    # rears up to roar: head, mane and paws rise 2 px over the tail (stand-in sprite, 2026-12-25)
    "merapura":    [(44, 2, 0, 63)],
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


def rotate(px, box, pivot, deg, outline=None, edge=None):
    """Swing a limb about its joint. The limb is every opaque pixel inside box (x0, x1, y0, y1);
    it is cut out, rotated `deg` degrees about pivot (positive turns clockwise on screen) and
    drawn back on top. `edge` (list of (x, y)) are pixels on the body that the limb used to
    cover and now form its silhouette: they get the `outline` colour."""
    import math
    x0, x1, y0, y1 = box
    src = {(x, y): px[y][x] for y in range(y0, y1 + 1) for x in range(x0, x1 + 1) if px[y][x]}
    out = [row[:] for row in px]
    for (x, y) in src:
        out[y][x] = 0
    for (x, y) in edge or []:
        if out[y][x]:
            out[y][x] = outline
    t = math.radians(deg)
    c, s_ = math.cos(t), math.sin(t)
    px0, py0 = pivot
    r = max(abs(x - px0) + abs(y - py0) for (x, y) in src) + 2
    for ty in range(max(0, py0 - r), min(64, py0 + r + 1)):
        for tx in range(max(0, px0 - r), min(64, px0 + r + 1)):
            dx, dy = tx - px0, ty - py0           # inverse rotation: target -> source
            sx = round(px0 + dx * c + dy * s_)
            sy = round(py0 - dx * s_ + dy * c)
            v = src.get((sx, sy))
            if v:
                out[ty][tx] = v
    return out


def bend(px, box, axis, base, amount, power=1.0):
    """Curl a limb while keeping it attached. box is one (x0, x1, y0, y1) or a list of them. axis "v": each column x in the box moves
    vertically by amount * (|x - base| / L) ** power (positive = down); axis "h": each row y
    moves horizontally by amount * (|y - base| / L) ** power (positive = right). L is the far
    edge of the box, so the joint stays put and the tip moves by `amount`."""
    boxes = box if isinstance(box, list) else [box]
    x0 = min(b[0] for b in boxes); x1 = max(b[1] for b in boxes)
    y0 = min(b[2] for b in boxes); y1 = max(b[3] for b in boxes)
    out = [row[:] for row in px]
    moved = []
    for bx0, bx1, by0, by1 in boxes:
        for y in range(by0, by1 + 1):
            for x in range(bx0, bx1 + 1):
                if px[y][x] and out[y][x]:
                    moved.append((x, y, px[y][x]))
                    out[y][x] = 0
    if axis == "v":
        L = max(abs(x0 - base), abs(x1 - base)) or 1
        sh = lambda x, y: (0, round(amount * (abs(x - base) / L) ** power))
    else:
        L = max(abs(y0 - base), abs(y1 - base)) or 1
        sh = lambda x, y: (round(amount * (abs(y - base) / L) ** power), 0)
    for x, y, v in moved:
        dx, dy = sh(x, y)
        if 0 <= x + dx < 64 and 0 <= y + dy < 64:
            out[y + dy][x + dx] = v
    return out


def recolour(px, box, mapping):
    x0, x1, y0, y1 = box
    out = [row[:] for row in px]
    for y in range(y0, y1 + 1):
        for x in range(x0, x1 + 1):
            if out[y][x] in mapping:
                out[y][x] = mapping[out[y][x]]
    return out


def image(px, path):
    """Replace the frame with a ready-made B frame (a 64x64 PNG on the same palette), for
    species whose B pose is rendered from their 3D model rather than edited from the A frame."""
    im = Image.open(os.path.join(ROOT, path))
    assert im.mode == "P" and im.size == (64, 64), (path, im.mode, im.size)
    return [[im.getpixel((x, y)) for x in range(64)] for y in range(64)]


def setpx(px, pixels):
    out = [row[:] for row in px]
    for x, y, v in pixels:
        out[y][x] = v
    return out


OPS = {"close": close_jaws, "rotate": rotate, "bend": bend, "recolour": recolour, "set": setpx,
       "image": image}


def make(name):
    path = os.path.join(ROOT, "graphics", "pokemon", name)
    src = Image.open(os.path.join(path, "front.png"))
    assert src.mode == "P" and src.size == (64, 64), (name, src.mode, src.size)
    a = [[src.getpixel((x, y)) for x in range(64)] for y in range(64)]
    b = a
    for op in POSES[name]:
        b = OPS[op[0]](b, *op[1:]) if isinstance(op[0], str) else lift(b, *op)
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
