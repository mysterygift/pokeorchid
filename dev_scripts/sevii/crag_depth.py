"""Crag's Gym (S6): the few tiles the caves don't have, as solids seen from above and in front. The rest of the Boulder Floors is the cave
tileset as it stands: its rock, its hole, its ladders. old_*() is the first pass, drawn flat as in the mockup.

usage: .venv/bin/python -B dev_scripts/sevii/crag_depth.py sheet.png       before and after
"""
import sys
from PIL import Image, ImageDraw
from depth_kit import *

# dressed stone, matte and a little warm, in the free half of the cave's own grey-brown palette
S0, S1, S2, S3, S4, S5, S6 = (238, 230, 213), (213, 205, 180), (189, 180, 156), (156, 148, 131), (123, 115, 106), (90, 82, 82), (57, 49, 57)
SH = (139, 106, 82)                                                     # the cave floor in shade
CAVE = [(115, 197, 164), (255, 230, 156), (230, 197, 139), (205, 172, 123), (164, 139, 115), (131, 106, 106), (90, 74, 82), (65, 41, 65)]
STONE = CAVE + [S0, S1, S2, S3, S4, S5, S6, SH]


# ---------------------------------------------------------------- the first pass, flat
def old_switch():
    im = Image.new('RGBA', (16, 16)); d = ImageDraw.Draw(im)
    d.rounded_rectangle((1, 2, 14, 14), 2, fill=(96, 72, 64), outline=(64, 48, 48)); d.rounded_rectangle((3, 3, 12, 11), 2, fill=(200, 184, 160), outline=(136, 104, 80)); d.line((4, 4, 11, 4), fill=(232, 224, 200)); return im


def old_door():
    im = Image.new('RGBA', (16, 32)); d = ImageDraw.Draw(im); d.rectangle((0, 6, 15, 31), fill=S2, outline=S5); d.line((1, 7, 14, 7), fill=S0)
    for y in (13, 21): d.ellipse((5, y, 10, y + 5), outline=S4)
    return im


def old_obelisk():
    im = Image.new('RGBA', (16, 32)); d = ImageDraw.Draw(im); d.polygon(((5, 6), (8, 1), (10, 6), (12, 27), (3, 27)), fill=S2, outline=S5); d.rectangle((1, 27, 14, 30), fill=S3, outline=S5); return im


def old_block():
    im = Image.new('RGBA', (16, 16)); d = ImageDraw.Draw(im); d.rectangle((1, 3, 14, 14), fill=S2, outline=S5); d.line((2, 4, 13, 4), fill=S0); return im


# ---------------------------------------------------------------- the second pass, solid
def switch():
    """a round-cornered plate standing 3 proud of a dark slot in a stone collar"""
    a = Art()
    for x, y in slab(16, 14, 2): a.put(x, 1 + y, S4 if y < 12 and x < 14 else S5)                      # the collar, flush with the floor
    for x, y in slab(14, 12, 2): a.put(1 + x, 2 + y, S1 if y == 0 or x == 0 else S3)
    for x, y in slab(12, 10, 2): a.put(2 + x, 3 + y, S6)                                               # the slot round the plate
    extrude(a, 3, 3, slab(10, 7, 2), 2, lambda x, y: S0 if x + y < 5 else S1, [S3, S4], S1, S6, lip=S0)
    for x, y in ((6, 6), (7, 6), (8, 6), (9, 6), (7, 7), (8, 7)): a.put(x, y, S2)                      # worn hollow where boulders have sat
    return a.img()


def door(shut=True):
    """a slab across the way through, 18 high and 6 deep: its whole top shows. Opened, it has sunk until its top is the sill"""
    a = Art(16, 32); st = Stage(a, 16)
    if not shut:
        for x in range(16):
            for y in range(8, 15): a.put(x, 16 + y, S5 if y == 8 else S6 if y == 14 else S3 if x in (0, 15) else S1 if y == 9 else S2)
        return a.img()
    def front(x, z, f):
        if z == 0 or x == 15: return S6
        if x == 0: return S4
        if z == 17: return S1
        for zc in (12, 5):                                                                             # two rings cut into it, one for each boulder
            r = (x - 7.5) ** 2 + (z - zc + .5) ** 2
            if 4.2 < r < 9.6: return S5 if x - z < 8 - zc else S1                                      # the cut's upper left is in shade, its lower right catches the light
        return S2 if x < 6 else S3 if x < 12 else S4
    st.block({(x, y) for x in range(16) for y in range(8, 15)}, 0, 18, lambda x, y: S4 if y == 8 or x == 0 else S5 if x == 15 else S0 if y < 11 else S1, front)
    for x in range(16): a.under(x, 31, SH)
    return a.img()


def obelisk():
    """a monolith on a square plinth, like the Badge. Its edge faces us, so two of its four sides show, and the point's two as well"""
    a = Art(16, 32); st = Stage(a, 16)
    st.block({(x, y) for x in range(1, 14) for y in range(5, 14)}, 0, 3, lambda x, y: S4 if y == 5 else S5 if x == 13 else S0 if x == 1 or y == 6 else S1,
             lambda x, z, f: S6 if z == 0 or x == 13 else S4 if x == 1 else S2 if z == 2 else S3)
    for x, y in ((11, 9), (12, 9), (11, 10), (12, 10), (10, 11), (11, 11), (12, 11), (9, 12), (10, 12)): st.dot(x, y, 3, S3)       # its shade on the plinth
    half = [1, 2, 4, 4, 4, 4, 4, 4, 4, 4, 3, 3, 3, 3, 3, 3, 3, 3, 3, 2, 1, 0]                          # how wide each side is, from the near corner of its foot to the point
    for n, w in enumerate(half):
        y, tip = 25 - n, n > 18
        for k in range(-w, w + 1):
            a.put(7 + k, y, (S5 if k < 0 else S6) if n < 2 and abs(k) == w or n == 2 and abs(k) > 2 or abs(k) == w and not tip else S4 if tip and k == -w else S5 if tip and k == w else S0 if tip and k <= 0 else S3 if tip
                  else S0 if k == -w + 1 else S1 if k < 0 else S2 if k == 0 else S4)
    for x, y in ((5, 18), (6, 18), (5, 13)): a.put(x, y, S3)
    a.shade(1, 22, 13, 29, SH, 2); return a.img()


def block(kind=0):
    """dressed blocks from the canyon: one alone, or two with a third on top"""
    a = Art(16, 32); st = Stage(a, 16); lit = lambda x0: lambda x, y: S0 if x == x0 + 1 or y < 6 else S1            # noqa: E731
    def one(x0, x1, y0, y1, z0, z1):
        st.block({(x, y) for x in range(x0, x1 + 1) for y in range(y0, y1 + 1)}, z0, z1, lambda x, y: S4 if y == y0 or x == x0 else S5 if x == x1 else S0 if y == y0 + 1 or x == x0 + 1 else S1,
                 lambda x, z, f: S6 if z == z0 or x == x1 else S4 if x == x0 else S1 if z == z1 - 1 else S3 if x < (x0 + x1) // 2 + 1 else S4)
    if kind == 0:
        one(1, 13, 4, 13, 0, 7)
        for x, y in ((4, 8), (5, 8), (6, 8), (7, 8), (8, 8), (9, 8), (10, 8)): st.dot(x, y, 7, S3)                  # a line marked for the next cut
        for x, z in ((4, 4), (6, 3), (9, 5), (11, 3)): st.dot(x, 13, z, S5)                                         # chisel marks
    else:
        one(0, 7, 5, 13, 0, 7); one(7, 14, 5, 13, 0, 7); one(3, 11, 6, 12, 7, 14)
        for x, z in ((2, 3), (4, 4), (10, 3), (12, 4)): st.dot(x, 13, z, S5)
    a.shade(1, 20, 14, 29, SH, 1); return a.img()


def paving(k=0):
    """dressed flags laid flush with the floor: two courses to a square, broken joints"""
    a = Art(); a.rect(0, 0, 15, 15, S2)
    for y in (0, 8): a.rect(0, y, 15, y, S4); a.rect(0, y + 1, 15, y + 1, S1)
    for x, y in (((5, 0), (12, 8)), ((11, 0), (3, 8)))[k]: a.rect(x, y, x, y + 7, S4); a.rect(x + 1, y + 1, x + 1, y + 6, S1)
    for x, y in (((2, 4), (9, 5), (10, 5), (14, 12), (6, 13)), ((7, 5), (14, 4), (8, 12), (9, 12), (1, 13)))[k]: a.put(x, y, S3)
    return a.img()


def plug(hole, boulder):
    """the cave's own hole with a boulder at the bottom of it: the boulder's top, low down and in the dark"""
    im = hole.convert('RGBA').copy(); p, b = im.load(), boulder.convert('RGBA').load()
    for y in range(6, 14):
        for x in range(2, 14):
            v = b[x, y - 5]
            if v[3] and p[x, y][:3] == (0, 0, 0): p[x, y] = tuple(int(c * (.72 if y < 10 else .5)) for c in v[:3]) + (255,)
    return im


if __name__ == '__main__':
    F = (172, 139, 106)
    def on(*ims):
        o = Image.new('RGB', (18 * len(ims), max(i.height for i in ims)), F)
        for k, i in enumerate(ims): o.paste(i, (18 * k + 1, o.height - i.height), i)
        return o
    sheet = depth.sheet("Crag's Gym: the new tiles", 'First pass on the left, perspective and shading pass on the right', [
        ('Switch', [on(old_switch()), on(switch())]), ('Stone door: shut, and sunk into the floor once both switches are down', [on(old_door()), on(door(), door(False))]),
        ('Monolith', [on(old_obelisk()), on(obelisk())]), ('Cut stone from the canyon', [on(old_block()), on(block(0), block(1))]), ('Paving (a floor, so it stays flat)', [on(paving(0)), on(paving(0), paving(1))])], 6)
    sheet.save(sys.argv[1]); print(sheet.size)
