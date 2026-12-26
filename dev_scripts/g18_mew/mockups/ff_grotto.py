"""G18: a Hidden Grotto, the way into the Faraway Forest. Read only: nothing here writes a tileset or a map.

The owner (26 Dec): "for the hidden entryway just have slightly darker shadows between the two trees so that it hints at the hidden
passage way. when the player is adjacent and facing those tiles and they press A, you can trigger a script that brings up a message box
saying "There's a pathway between the two trees...should you press through it?" and with a yes no box appearing you can then be
triggered to warp to that map. This functionaltiy should be abstracted for a Hidden Grottos feature".

The two trees are the tree feet at HolonMirageForest_East (22,0) and (23,0), G15's spot behind the Power Tree. Every Holon tree is one
square wide, so the seam between them is the line x = 22 | 23. Only the pixels near the seam change; the trees stay solid.

  V1  the tree feet's own colours one step darker, 4 px either side of the seam, from the canopy's underside down
  V2  the perspective and shading pass: darkest in the middle of the seam (two steps), fading out over 5 px, and a faint wedge of shade
      on the grass in front, as if the gap ran back under the canopy
"""
import os, sys
from PIL import Image
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import ff_art as A                                                              # noqa: E402

P2 = [tuple(c[:3]) for c in A.H.p.pals[2]]
DARKER = {P2[1]: P2[2], P2[2]: P2[3], P2[3]: P2[4], P2[4]: P2[8], P2[6]: P2[8], P2[8]: P2[8],
          P2[12]: P2[13], P2[13]: P2[14], P2[14]: P2[15], P2[15]: P2[15]}
LEFT, RIGHT = (22, 0), (23, 0)                  # the two trees (HolonMirageForest_East)
TEXT = "There's a pathway between the two trees...should you press through it?"      # the owner's words


def pair_image(top_ids=(0x016, 0x017), under=(0x001, 0x001)):
    """the two tree feet side by side (32 x 16) and the grass squares in front of them (32 x 16)"""
    im = Image.new('RGBA', (32, 32))
    for i, m in enumerate(top_ids): A.H.draw(im, m, i * 16, 0)
    for i, m in enumerate(under): A.H.draw(im, m, i * 16, 16)
    return im


def darken(im, cells):
    p = im.load()
    for (x, y), k in cells.items():
        c = p[x, y][:3]
        for _ in range(k): c = DARKER.get(c, c)
        p[x, y] = c + (255,)
    return im


def seam(v):
    """-> 32 x 32: the two feet (top row) and the grass in front (bottom row), in version v"""
    im = pair_image(); cells = {}
    if v == 1:
        for y in range(5, 16):
            for x in range(12, 20): cells[x, y] = 1
    else:
        for y in range(3, 16):
            for x in range(11, 21):
                d = abs(x - 15.5)                                  # 0.5 at the seam's middle, 5.5 at its edge
                k = 2 if d < 1.6 and y >= 6 else 1 if d < 3.6 + (y - 3) * .15 else 0
                if k: cells[x, y] = k
        for y in range(16, 19):                                   # the shade spilling onto the grass in front, narrowing
            w = 3 - (y - 16)
            for x in range(16 - w, 16 + w): cells[x, y] = 1
    return darken(im, cells)


def build(v, pk=None):
    """the changed squares as metatiles; quadrants that didn't change keep the tree's or the grass's own tiles"""
    pk = pk or A.Pack(); im = seam(v); base = pair_image(); ids = {}
    for j, (row, unders) in enumerate((((0x016, 0x017), None), ((0x001, 0x001), None))):
        for i, m in enumerate(row):
            box = (i * 16, j * 16, i * 16 + 16, j * 16 + 16)
            if im.crop(box).tobytes() == base.crop(box).tobytes(): continue
            ids[(LEFT[0] + i, LEFT[1] + j)] = patch(pk, m, im.crop(box), 'hidden grotto')
    return pk, ids, im


def patch(pk, m, img, group):
    """a copy of metatile m whose changed 8x8 quadrants get new tiles (in the quadrant's own palette); the rest keep m's entries"""
    meta = list(pk.pair.meta(m)); base = Image.new('RGBA', (16, 16)); pk.pair.draw(base, m, 0, 0)
    for q in range(4):
        box = ((q & 1) * 8, (q >> 1) * 8, (q & 1) * 8 + 8, (q >> 1) * 8 + 8)
        if img.crop(box).tobytes() == base.crop(box).tobytes(): continue
        pal = meta[q] >> 12; colours = [tuple(c[:3]) for c in pk.pair.pal(pal)]
        t = tuple(tuple(colours.index(img.getpixel((box[0] + x, box[1] + y))[:3], 1) for x in range(8)) for y in range(8))
        meta[q] = pk._tile(t, group) | pal << 12
        if any(meta[4:]) and q < 4: pass
    pk.s.meta.append(meta); pk.s.attr.append(pk.pair.attr(m)); pk.groups.setdefault(group, [0, 0])[1] += 1
    return 512 + len(pk.s.meta) - 1


if __name__ == '__main__':
    for v in (1, 2):
        pk, ids, im = build(v); print('V%d' % v, {k: hex(m) for k, m in ids.items()}, pk.report())
