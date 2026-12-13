"""Digger and forklift overworld sprites, cut from the supplied art (sheets/digger.png, sheets/forklift.png: the
originals at half size, as they were saved at 2x).

Each sheet is two 64x32 frames, facing left then right, with the 48 px vehicle centred; the forklift's right frame is
its left one mirrored. Colours are reduced to 15, and the forklift's near-black outline becomes shades of whatever it
borders (soften). The digger's translucent ground shadow becomes its tyre grey, as the
GBA cannot blend it.

Installed art is the master copy, so this refuses to overwrite it without --force.
usage: .venv/bin/python dev_scripts/airport_tileset/vehicles.py [digger|forklift] [--force]
"""
import collections, os, sys
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
SHADOW = (76, 76, 89)
LIGHTS = {(211, 95, 0): (255, 158, 79)}        # the digger's two oranges become one, which is always kept


def reduce(count, n):
    """merge the pair that costs least until n colours are left: {colour: colour kept}"""
    groups = {c: [c] for c in count}
    weight = dict(count)
    while len(groups) > n:
        cost = lambda a, b: weight[b] * sum((x - y) ** 2 * k for x, y, k in zip(a, b, (3, 5, 2)))  # noqa: E731,B023
        keep, drop = min(((a, b) for a in groups for b in groups if a != b and weight[a] >= weight[b]),
                         key=lambda p: cost(*p))
        groups[keep] += groups.pop(drop)
        weight[keep] += weight.pop(drop)
    return {c: k for k, g in groups.items() for c in g}


# the forklift's colours after softening: (top and left edges, the rest) for each material an outline can border
BLUE, ORANGE, METAL = (((72, 88, 144), (56, 64, 112)), ((144, 88, 40), (112, 64, 40)), ((80, 88, 112), (64, 64, 88)))
TYRE = ((56, 56, 72), (72, 72, 88), (88, 88, 104))
MATERIAL = {(102, 119, 175): BLUE, (112, 136, 176): BLUE, (178, 124, 36): ORANGE, (250, 181, 64): ORANGE,
            (216, 216, 216): METAL, (136, 144, 160): METAL, (69, 69, 69): METAL, (64, 72, 104): METAL}
FLAT = {(69, 69, 69): (88, 88, 104), (64, 72, 104): (80, 88, 112)}       # mast, and the forks' far edges


def soften(px, w=128, h=32):
    """Recolour the forklift's five near-blacks. In the wheels they become three tyre greys. Elsewhere each pixel takes
    a shade of the colour it touches most: the lighter one if the sprite ends above it or to its left."""
    at = lambda x, y: px[y * w + x] if 0 <= x < w and 0 <= y < h and x // 64 == cx // 64 else None  # noqa: E731
    out = list(px)
    for i, c in enumerate(px):
        cx, cy = i % w, i // w
        if c is None:
            continue
        if c in MATERIAL:
            out[i] = FLAT.get(c, c); continue
        fx = cx % 64 if cx < 64 else 127 - cx                      # both frames measured from the left one's front
        wheel = next((d for x, y, r in ((28, 26.5, 5.4), (49, 26.5, 5.4))
                      for d in [((fx - x) ** 2 + (cy - y) ** 2) ** .5] if d < r), None)
        if wheel is not None:
            out[i] = TYRE[0 if wheel > 4.2 or wheel < 1 else 2 if wheel < 2.2 or (cy < 25 and (cx + cy) % 2) else 1]
            continue
        votes = collections.Counter()
        for dy in range(-2, 3):
            for dx in range(-2, 3):
                m = MATERIAL.get(at(cx + dx, cy + dy))
                if m:
                    votes[m] += 12 // (dx * dx + dy * dy)
        edge = at(cx, cy - 1) is None or at(cx - 1, cy) is None
        out[i] = votes.most_common(1)[0][0][0 if edge else 1] if votes else TYRE[1 if edge else 0]
    return out


def frame(im):
    out = Image.new("RGBA", (64, 32))
    out.paste(im, (8, 32 - im.height))
    return out


names = [a for a in sys.argv[1:] if a[0] != "-"] or ("digger", "forklift")
for name in names:
    png = os.path.join(ROOT, "graphics/object_events/pics/misc/%s.png" % name)
    pal = os.path.join(ROOT, "graphics/object_events/palettes/%s.pal" % name)
    if os.path.exists(png) and "--force" not in sys.argv:
        sys.exit("%s exists; --force overwrites it" % os.path.relpath(png, ROOT))
    src = Image.open(os.path.join(HERE, "sheets/%s.png" % name)).convert("RGBA")
    left = frame(src.crop((0, 0, 48, min(32, src.height))))
    right = frame(src.crop((0, 32, 48, 64))) if src.height == 64 else left.transpose(Image.FLIP_LEFT_RIGHT)
    sheet = Image.new("RGBA", (128, 32))
    sheet.paste(left, (0, 0)); sheet.paste(right, (64, 0))
    px = [None if a == 0 else SHADOW if a < 255 else LIGHTS.get((r, g, b), (r, g, b)) for r, g, b, a in sheet.get_flattened_data()]
    count = collections.Counter(c for c in px if c)
    count.update({c: 10000 for c in LIGHTS.values() if c in count})
    to = reduce(count, 15)
    px = [c and to[c] for c in px]
    if name == "forklift":
        px = soften(px)
    cols = sorted({c for c in px if c}, key=sum)
    assert len(cols) <= 15, cols
    table = [(115, 197, 164)] + cols + [(0, 0, 0)] * (15 - len(cols))
    out = Image.new("P", sheet.size)
    out.putpalette([v for c in table for v in c])
    out.putdata([0 if c is None else 1 + cols.index(c) for c in px])
    out.save(png, bits=4)
    with open(pal, "w", newline="") as f:
        f.write("JASC-PAL\r\n0100\r\n16\r\n" + "".join("%d %d %d\r\n" % c for c in table))
    print(name, len(to), "->", len(cols), "colours;", {c: k for c, k in to.items() if c != k} if name == "digger" else "")
