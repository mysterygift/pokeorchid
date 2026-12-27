"""Six trainer classes from the owner's "Gen 4-5 Trainers Gen3 OW" pack (supplied 2026-12-27): Office Lady, Road Hog (the
pack's "BW Biker"), Rocker, Burglar, Cute Couple (his and her walking sprites) and Medium. ref/ holds the files as supplied.

usage (repo root): python3 -B dev_scripts/trainer_classes/gen45/convert.py [--write]      (any Python with Pillow)
Without --write it only draws the sheet out/preview.png. With it, it also writes
  graphics/trainers/front_pics/<name>.png, graphics/object_events/pics/people/<name>.png and palettes/<name>.pal
graphics/ is the source of truth once installed: don't rerun --write over hand edits.

Every colour is a supplied one, and the walking sprites are at their own size.
- Battle pictures are 80 x 80 drawn at 2x, and the GBA's frame is 64 x 64. The five taller than that are shrunk to fit whole,
  each new pixel taking the nearest supplied one (the owner's pick, version B of out/shrink_compare.png, 2026-12-27; version A
  was cropped() below). Office Lady fits as she is.
- Walking sheets are 4 x 4 frames (down, left, right, up; stand, step, stand, step) at 2x, already RSE size. The game's
  nine frames are down, up, left standing, then the two steps of each; right is the left frame flipped, as for everyone.
- The Rocker's walking sprite is rocker_dp: people/rocker.png is FireRed's.
- Colours past 15 are merged, the rarest into its nearest neighbour. The couple share one palette."""
import os
import sys
from collections import Counter

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", "..", ".."))
BG = (115, 197, 164)
CLEAR = None
NAMES = ["office_lady", "road_hog", "rocker", "burglar", "cute_couple", "medium"]
WALKERS = {"office_lady": ["office_lady"], "road_hog": ["road_hog"], "rocker": ["rocker_dp"], "burglar": ["burglar"],
           "cute_couple": ["cute_couple_m", "cute_couple_f"], "medium": ["medium"]}
ORDER = [(0, 0), (3, 0), (1, 0), (0, 1), (0, 3), (3, 1), (3, 3), (1, 1), (1, 3)]    # (sheet row, column) of the nine frames


def load(name, oy=0):
    """the art at 1x. road_hog.png sits one row lower on its 2x grid than the rest (oy) and a few cells are half one colour,
    half another; the upper row wins there"""
    im = Image.open(os.path.join(HERE, "ref", name + ".png")).convert("RGBA")

    def at(x, y):
        if y >= im.height:
            return CLEAR
        p = im.getpixel((x, y))
        return tuple(v & 0xF8 for v in p[:3]) if p[3] else CLEAR
    return [[at(2 * x, 2 * y + oy) for x in range(im.width // 2)] for y in range(im.height // 2)]


def box(g):
    ys = [y for y, r in enumerate(g) if any(c is not CLEAR for c in r)]
    xs = [x for x in range(len(g[0])) if any(r[x] is not CLEAR for r in g)]
    return xs[0], ys[0], xs[-1] + 1, ys[-1] + 1


def cropped(name):
    """not used in the game: the battle picture at its own size, cut at the legs; the Road Hog's forearm loses five columns"""
    g = load(name, 1 if name == "road_hog" else 0)
    if name == "road_hog":
        g = [r[:57] + r[62:] + [CLEAR] * 5 if y < 34 else r for y, r in enumerate(g)]
    x0, y0, x1, y1 = box(g)
    w, h = x1 - x0, min(y1 - y0, 64)
    assert w <= 64, (name, w)
    out = [[CLEAR] * 64 for _ in range(64)]
    for y in range(h):
        for x in range(w):
            out[64 - h + y][(64 - w) // 2 + x] = g[y0 + y][x0 + x]
    return out


def art(name):
    g = load(name, 1 if name == "road_hog" else 0)
    x0, y0, x1, y1 = box(g)
    return [r[x0:x1] for r in g[y0:y1]]


def place(g):
    h, w = len(g), len(g[0])
    out = [[CLEAR] * 64 for _ in range(64)]
    for y in range(h):
        for x in range(w):
            out[64 - h + y][(64 - w) // 2 + x] = g[y][x]
    return out


def size(g):
    s = min(1, 64 / len(g), 64 / len(g[0]))
    return round(len(g[0]) * s), round(len(g) * s)


def front(name):
    """the battle picture, shrunk to fit the frame whole"""
    g = art(name)
    w, h = size(g)
    return place([[g[int((y + .5) * len(g) / h)][int((x + .5) * len(g[0]) / w)] for x in range(w)] for y in range(h)])


def walk(name):
    g = load(name + "_ow")
    cw = len(g[0]) // 4
    fw = 16 if cw == 16 else 32
    out = [[CLEAR] * (fw * 9) for _ in range(32)]
    for i, (row, col) in enumerate(ORDER):
        for y in range(24):
            for x in range(cw):
                out[8 + y][i * fw + (fw - cw) // 2 + x] = g[row * 24 + y][col * cw + x]
    return out


def dist(a, b):
    r = (a[0] + b[0]) / 2
    d = [a[i] - b[i] for i in range(3)]
    return (2 + r / 256) * d[0] ** 2 + 4 * d[1] ** 2 + (2 + (255 - r) / 256) * d[2] ** 2


def palette(name, grids):
    n = Counter(c for g in grids for r in g for c in r if c is not CLEAR)
    to = {c: c for c in n}
    while len(n) > 15:
        _, a, b = min((n[a] * dist(a, b), a, b) for a in n for b in n if a != b)
        print(f"  {name}: {a} ({n[a]} px) -> {b}")
        n[b] += n.pop(a)
        to = {k: b if v == a else v for k, v in to.items()}
    pal = [BG] + sorted(n, key=sum)
    idx = {c: i for i, c in enumerate(pal)}
    pal += [(0, 0, 0)] * (16 - len(pal))
    return [[[0 if c is CLEAR else idx[to[c]] for c in r] for r in g] for g in grids], pal


def image(g, pal):
    im = Image.new("P", (len(g[0]), len(g)), 0)
    im.putpalette([v for c in pal for v in c])
    im.putdata([v for r in g for v in r])
    return im


def main(write):
    sheet = Image.new("RGB", (64 * 6, 64 + 32 * 7), BG)
    y = 64
    for i, name in enumerate(NAMES):
        (f,), fp = palette(name + " battle", [front(name)])
        ows, op = palette(name + " walking", [walk(w) for w in WALKERS[name]])
        sheet.paste(image(f, fp).convert("RGB"), (64 * i, 0))
        for w, o in zip(WALKERS[name], ows):
            sheet.paste(image(o, op).convert("RGB"), (0, y))
            y += 32
            if write:
                image(o, op).save(os.path.join(ROOT, "graphics/object_events/pics/people", w + ".png"), bits=4)
        if write:
            image(f, fp).save(os.path.join(ROOT, "graphics/trainers/front_pics", name + ".png"), bits=4)
            with open(os.path.join(ROOT, "graphics/object_events/palettes", name + ".pal"), "w", newline="") as fh:
                fh.write("JASC-PAL\r\n0100\r\n16\r\n" + "".join("%d %d %d\r\n" % c for c in op))
    os.makedirs(os.path.join(HERE, "out"), exist_ok=True)
    sheet.resize((sheet.width * 4, sheet.height * 4), Image.NEAREST).save(os.path.join(HERE, "out/preview.png"))


if __name__ == "__main__":
    main("--write" in sys.argv)
