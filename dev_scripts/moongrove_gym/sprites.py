"""Moongrove City Gym: the rowboat and its crews as overworld sprites, from the art the mockups were drawn with (art.py).

  graphics/object_events/pics/misc/rowboat_back.png, rowboat_front.png   6 frames of 32x32 each (south, north, west; oars out, oars
                                                                         in): the player's boat, behind and in front of them
  graphics/object_events/pics/misc/rowboat_moored.png                    3 frames of 32x40 (south, north, west), nobody in it
  graphics/object_events/pics/people/rower_*.png                         the Gym's trainers in their boats, 9 frames of 32x40
  graphics/object_events/palettes/rowboat.pal, rower_*.pal

A 32x40 frame is a person's own 32 rows and the 8 rows the boat sits below them (sOamTables_Rowboat puts those under the tile).
One sprite has one palette of 15, and a trainer and a boat together have up to 23 colours, so the closest pairs are joined,
weighing how many pixels each covers. The player's boat is a sprite of its own and loses nothing.
"""
import os

from PIL import Image

import art
import mockups as mk

OUT = os.path.join(art.ROOT, "graphics", "object_events")
KEY = (115, 197, 164)
CREW = {"fisherman": "people/fisherman.png", "hiker": "people/hiker.png", "ranger_f": "people/pokemon_ranger_f.png",
        "camper": "people/camper.png"}


def count(arts):
    n = {}
    for a in arts:
        for r in a.px:
            for c in r:
                if c:
                    n[c] = n.get(c, 0) + 1
    return n


def dist(a, b):
    """how different two colours look: redmean"""
    m = (a[0] + b[0]) / 2
    return (2 + m / 256) * (a[0] - b[0]) ** 2 + 4 * (a[1] - b[1]) ** 2 + (2 + (255 - m) / 256) * (a[2] - b[2]) ** 2


def join(n, keep, limit=15):
    """{colour: the colour it becomes}: the pair that costs least goes first, the rarer colour giving way. keep: the person's own
    colours, which count five times over, so faces stay the colour they are and the boat does most of the giving"""
    to = {c: c for c in n}
    n = dict(n)
    while len(n) > limit:
        a, b = min(((a, b) for a in n for b in n if a != b), key=lambda p: dist(*p) * n[p[0]] * (5 if p[0] in keep else 1))
        n[b] += n.pop(a)
        to = {c: b if d == a else d for c, d in to.items()}
    return to


def sheet(path, arts, to=None, pal=None):
    """arts side by side on one palette -> the png and its colours"""
    to = to or {c: c for c in count(arts)}
    pal = pal or sorted(set(to.values()), key=lambda c: -sum(c))
    assert len(pal) <= 15, len(pal)
    im = Image.new("P", (sum(a.w for a in arts), arts[0].h), 0)
    im.putpalette([v for c in ([KEY] + pal + [(0, 0, 0)] * (15 - len(pal))) for v in c])
    x0, px = 0, im.load()
    for a in arts:
        for y in range(a.h):
            for x in range(a.w):
                if a.px[y][x]:
                    px[x0 + x, y] = 1 + pal.index(to[a.px[y][x]])
        x0 += a.w
    im.save(os.path.join(OUT, "pics", path), bits=4)
    return pal


def write_pal(name, pal):
    cols = [KEY] + pal + [(0, 0, 0)] * (15 - len(pal))
    open(os.path.join(OUT, "palettes", name), "w", newline="").write("JASC-PAL\r\n0100\r\n16\r\n" + "".join("%d %d %d\r\n" % c for c in cols))


def moored(face):
    a = art.Art(32, 40)
    for b in art.boat(face):
        a.paste(b, 0, 8)
    return a


if __name__ == "__main__":
    boats = [art.boat(f, b) for f in "snw" for b in (0, 1)]
    pal = sorted(count([a for b in boats for a in b]), key=lambda c: -sum(c))
    sheet("misc/rowboat_back.png", [b[0] for b in boats], pal=pal)
    sheet("misc/rowboat_front.png", [b[1] for b in boats], pal=pal)
    sheet("misc/rowboat_moored.png", [moored(f) for f in "snw"], pal=pal)
    write_pal("rowboat.pal", pal)
    show = []
    for name, who in CREW.items():
        fr = [art.rower(f, b, who) for f, b in (("s", 0), ("n", 0), ("w", 0), ("s", 0), ("s", 1), ("n", 0), ("n", 1), ("w", 0), ("w", 1))]
        n = count(fr)
        to = join(n, set(count([art.sprite(who, f) for f in range(3)])))
        write_pal("rower_%s.pal" % name, sheet("people/rower_%s.png" % name, fr, to))
        print(name, len(n), "colours ->", len(set(to.values())))
        show.append((fr[:3], to))
    z = 5
    im = Image.new("RGB", (6 * 40 * z, len(show) * 42 * z), art.SEA)
    for j, (fr, to) in enumerate(show):
        for i, a in enumerate(fr):
            for k in (0, 1):
                p = a.image() if not k else Image.new("RGBA", (32, 40))
                if k:
                    p.putdata([(to[c] + (255,)) if c else (0, 0, 0, 0) for r in a.px for c in r])
                p = p.resize((32 * z, 40 * z), Image.NEAREST)
                im.paste(p, ((i * 2 + k) * 40 * z, j * 42 * z), p)
    im.save(os.path.join(mk.OUT, "08_rowers_15_colours.png"))
