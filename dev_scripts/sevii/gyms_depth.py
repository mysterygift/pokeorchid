"""Second pass on S2's new tiles: the standing mirrors, the glass wall and its door, the switchboard, its pads, and Lee's counter, as solids seen
from above and in front. mirror_hall.py, switchboard.py and things.py take their pictures from here; the first pass stays in those files.

usage: .venv/bin/python -B dev_scripts/sevii/gyms_depth.py sheet.png       before and after
"""
import sys
from depth_kit import *

# ---------------------------------------------------------------- the Mirror Hall, in Mossdeep Gym's own orange and red
LIT, OR, MID, RED, DEEP, NAVY = (255, 197, 148), (255, 148, 98), (222, 115, 82), (197, 82, 74), (148, 74, 65), (65, 74, 106)
G0, G1, G2, G3, GE = (238, 246, 255), (197, 230, 246), (148, 197, 230), (106, 156, 205), (74, 115, 164)
SH, SHT = (156, 156, 172), (131, 148, 180)                             # the floor in shade, white and blue
PAL10 = [(123, 180, 189), LIT, OR, MID, RED, DEEP, NAVY, G0, G1, G2, G3, GE, SH, SHT, (255, 255, 255), (172, 164, 32)]


def mirror(shade=SH):
    """a cheval mirror on an oval foot, 16x32: its own square, then the part over the square behind"""
    a = Art(16, 32); st = Stage(a, 16)
    st.block({(x + 1, y + 8) for x, y in oval(14, 7)}, 0, 2, lambda x, y: LIT if y < 10 else OR, lambda x, z, f: DEEP if z == 0 else RED)
    arch = {4: 3, 5: 1, 6: 0, 7: 0, 8: 0, 9: 0, 10: 1, 11: 3}
    for x in (2, 13): st.block({(x, 11), (x, 12)}, 2, 17, LIT, MID if x == 2 else DEEP)               # the two uprights
    for x in (3, 12): st.block({(x, 12)}, 11, 13, OR, RED)                                             # what it swings on
    for x, d in arch.items():
        top = 23 - d
        def front(i, z, f, x=x, top=top):
            if z == top - 1: return OR
            if x in (4, 11) or z < 6: return OR if x == 4 else DEEP if x == 11 or z == 4 else MID
            if x == 5 or z >= top - 2: return GE if x == 5 else G3                                     # the glass is set back: shade under the frame
            v = (x - 5) + (z - 6) * .55; return G0 if 6.4 < v < 8.2 else G1 if 4.6 < v < 9.4 else G2
        st.block({(x, 10), (x, 11), (x, 12)}, 4, top, lambda i, y: LIT if y < 12 else OR, front)
    a.shade(2, 24, 14, 29, shade); im = a.img(); return im.crop((0, 16, 16, 32)), im.crop((0, 0, 16, 16))


def rail(post=True):
    """the glass wall runs away from us, so what shows is its top: two rails with the edge of the glass between them. 16 tall, repeats"""
    a = Art()
    for y in range(16):
        for x, c in zip(range(4, 12), (RED, LIT, G0, G1, G2, G3, MID, DEEP)): a.put(x, y, c)
        for x in (12, 13): a.put(x, y, SHT)
    for x in range(3, 13) if post else ():                             # a post every other square: its cap stands 1 proud, with a lit top and a dark front
        for y in range(5, 11): a.put(x, y, DEEP if x in (3, 12) or y == 10 else RED if y == 9 else LIT if y == 5 or x == 4 else OR)
    return a


def glass(end=False, start=False, post=True):
    a = rail(post)
    if start:                                                          # it starts at the room's wall, 14 up
        b = Art()
        for y in range(3, 16):
            for x in range(16): b.px[y][x] = a.px[(y + 3) % 16][x] if y > 5 else a.px[0][x]
        for x in range(4, 12): b.put(x, 3, DEEP)
        for y in range(16):
            for x in (12, 13): b.px[y][x] = None
        return b.img()
    if end:                                                            # and this end faces us: the whole panel, from the cap down to the floor
        b = Art(); b.rect(3, 0, 12, 13, DEEP); b.rect(4, 0, 11, 1, OR); b.rect(4, 0, 11, 0, LIT); b.rect(4, 2, 11, 12, MID); b.rect(4, 2, 4, 12, OR)
        for y in range(3, 12):
            for x in range(5, 11): v = x + y * .7; b.put(x, y, GE if y == 3 else G3 if x == 5 else G0 if 11.4 < v < 13 else G1 if 9.4 < v < 14.4 else G2)
        b.rect(3, 13, 12, 13, NAVY)
        for y in range(2, 15):
            for x in (13, 14): b.under(x, y, SHT)
        for x in range(5, 14): b.under(x, 14, SHT)
        return b.img()
    return a.img()


def doorway(shut):
    """the wall's lower half where a door is: posts either side, the lintel's shade, and the glass leaf set back between them"""
    a = Art()
    for y in range(16):
        for x, c in ((0, OR), (1, RED), (2, DEEP), (13, OR), (14, RED), (15, DEEP)): a.put(x, y, c)
    if shut:
        a.rect(3, 0, 12, 15, G2); a.rect(3, 0, 12, 2, GE); a.rect(3, 3, 3, 13, G3)
        for y in range(3, 14):
            for x in range(4, 13):
                v = x + y * .6; a.put(x, y, G0 if 11.5 < v < 13.2 else G1 if 9.5 < v < 14.6 else G2)
        a.rect(3, 13, 12, 13, GE); a.rect(3, 14, 12, 14, MID); a.rect(3, 15, 12, 15, DEEP); a.rect(7, 7, 8, 9, NAVY); a.put(7, 7, G0)
    else:
        a.rect(3, 0, 12, 3, SH); a.rect(11, 0, 12, 15, G3); a.rect(12, 0, 12, 15, GE); a.rect(11, 0, 11, 1, GE)       # the leaf, slid into its post
    return a.img()


def opening():
    a = Art()
    for y in range(16):
        for x, c in ((0, OR), (1, RED), (2, DEEP), (13, OR), (14, RED), (15, DEEP)): a.put(x, y, c)
    a.rect(3, 0, 12, 3, SH); return a.img()


# ---------------------------------------------------------------- the Switchboard
INK, DK, MD, LT, PALE, WHITE, YEL, YDK, RD, RDK, CY, CDK, CDD, STL, STP = [(40, 48, 72), (56, 72, 96), (80, 100, 128), (120, 140, 168), (176, 192, 212), (240, 246, 252), (248, 208, 72), (192, 140, 40), (232, 88, 80), (160, 48, 64), (144, 232, 248), (72, 176, 216), (40, 112, 168), (136, 152, 176), (208, 222, 234)]
PAL8 = [(123, 180, 189), INK, DK, MD, LT, PALE, WHITE, YEL, YDK, RD, RDK, CY, CDK, CDD, STL, STP]
FLAT = {7: (0, 1, 2, 3, 4, 5, 6)}                                            # the rows a shape keeps when it lies on the floor


def pad(shape, k, on):
    """a plate standing 3 proud of the floor, its shape lying on its top"""
    a = Art(); top = (lambda x, y: WHITE if y == 0 else CY) if on else (lambda x, y: WHITE if y == 0 else STP if x + y < 15 else PALE)
    extrude(a, 1, 1, slab(14, 11, 2), 3, top, [CDK, CDK, CDD] if on else [LT, STL, MD], CDD if on else STL, INK, lip=CY if on else PALE)
    for x, y in ground_shadow(1, 4, 14, 14, 1): a.under(x, y, STL)
    rows = [r for j, r in enumerate(shape) if j in FLAT.get(k, (0, 1, 2, 4, 5, 6))]; y0 = 3
    for j, r in enumerate(rows):
        for i, v in enumerate(r):
            if v == '#': a.put(4 + i, y0 + j, CDD if on else DK)
    return a.img()


def socket(shape, k):
    """the board stands 3 out from the wall: its top shows, then its face"""
    a = Art(); a.rect(0, 1, 15, 3, PALE); a.rect(0, 1, 15, 1, WHITE); a.rect(0, 4, 15, 4, LT); a.rect(0, 5, 15, 15, MD)
    if k == 0: a.rect(0, 1, 0, 15, STL); a.put(0, 1, None); a.rect(1, 5, 1, 15, LT)
    if k == 7: a.rect(15, 1, 15, 15, INK); a.put(15, 1, None); a.rect(14, 4, 14, 15, DK)
    a.rect(4, 5, 12, 13, WHITE); a.rect(12, 6, 12, 13, PALE); a.rect(4, 13, 12, 13, PALE); a.rect(5, 14, 13, 14, DK); a.rect(13, 6, 13, 14, DK)     # a plaque, and its shade on the face
    for j, r in enumerate(shape):
        for i, v in enumerate(r):
            if v == '#': a.put(5 + i, 6 + j, INK)
    a.rect(6, 15, 10, 15, DK); return a.img()


def plug(a, x):
    for y, r in enumerate(('khlsk', 'khlsk', 'khlsk', 'khlsk', '.kkk.')):
        for i, v in enumerate(r):
            if v != '.': a.put(x - 2 + i, y, {'k': INK, 'h': WHITE, 'l': PALE, 's': STL}[v])


def cord(a, x0, n):
    """a round cord: lit along its top, dark underneath, and its shade on the board"""
    p, q = x0 * 16 + 8, (x0 + n) * 16 + 8; c, s = (YEL, YDK) if n == 1 else (RD, RDK); deep = 5 if n == 1 else 7; at = {}
    for x in range(p, q + 1): t = (x - p) / (q - p); at[x] = round(3 + deep * (1 - (2 * t - 1) ** 4))
    cells = {}
    for x, y in at.items():
        y1 = max(y, at.get(x - 1, y), at.get(x + 1, y)) if x not in (p, q) else y
        for k in range(y, max(y, y1 - 1) + 1): cells[x, k] = c; cells.setdefault((x, k + 1), s)
    for x, y in cells: a.put(x + 1, y + 2, DK)
    for (x, y), v in cells.items(): a.put(x, y, v)
    plug(a, p); plug(a, q)


def board():
    def c(*what):
        a = Art(48, 16); a.rect(0, 0, 47, 12, MD); a.rect(0, 12, 47, 12, DK); a.rect(0, 13, 47, 13, INK)
        for x in (8, 24, 40): a.rect(x - 2, 0, x + 2, 2, DK); a.rect(x - 1, 0, x + 1, 1, INK); a.rect(x - 1, 2, x + 1, 2, LT)      # the empty holes
        for w in what: w(a)
        return a.img().crop((16, 0, 32, 16))
    def loose(a): a.rect(24, 4, 24, 8, RD); a.rect(25, 5, 25, 9, RDK); a.rect(26, 6, 26, 10, DK); a.put(24, 9, PALE); a.put(25, 10, STL); plug(a, 24)
    s = lambda p, n: lambda a: cord(a, p, n)                           # noqa: E731
    over = s(0, 2); return [c(), c(loose), c(s(1, 1)), c(s(0, 1)), c(s(1, 2)), c(s(-1, 2)), c(over), c(over, loose), c(over, s(1, 2)), c(over, s(-1, 2))]


def edge(im, side):
    im = im.copy(); p = im.load()
    for y in range(14):
        if side == 'l': p[0, y] = (*STL, 255); p[1, y] = (*(LT if y < 12 else DK), 255)
        if side == 'r': p[15, y] = (*INK, 255); p[14, y] = (*DK, 255)
    if side == 'l': p[0, 13] = (*INK, 255)
    return im


# ---------------------------------------------------------------- Lee's counter: a desk with the dial standing at its back
COUNTER = {'ink': (40, 48, 72), 'dk': (74, 88, 116), 'md': (106, 124, 152), 'lt': (148, 166, 190), 'pale': (190, 206, 220), 'lit': (228, 236, 244), 'w': (250, 250, 250), 'gold': (240, 204, 100), 'gdk': (180, 136, 52), 'red': (226, 80, 72), 'rdk': (160, 48, 64), 'grn': (116, 196, 140), 'cy': (150, 224, 232), 'sh': (112, 120, 140)}
DIAL = ['kkkkkkkkkk', 'kggwwwwrrk', 'kgwwwwkwrk', 'kwwwwkwwrk', 'kwwwkwwwwk', 'kkkkkkkkkk']


def counter():
    c = COUNTER; a = Art(16, 32); st = Stage(a, 17); key = {'k': c['ink'], 'g': c['grn'], 'w': c['w'], 'r': c['red']}
    side = lambda dark: lambda x, z, f: c['pale'] if f == 'l' else c['dk'] if f == 'r' else c['ink'] if z == dark else c['lt'] if x < 5 else c['md']        # noqa: E731
    for x in (2, 12): st.block({(x + i, y) for i in range(2) for y in (11, 12)}, 0, 2, c['dk'], c['ink'])
    st.block(chamfer(1, 14, 4, 13, 1), 2, 13, lambda x, y: c['lit'] if x < 3 or y < 9 else c['pale'], side(2))
    for x in range(2, 14): st.dot(x, 13, 12, c['gold']); st.dot(x, 13, 11, c['gdk'])                    # Grand Table's gold band
    for x in (4, 6, 8): st.dot(x, 11, 13, {4: c['cy'], 6: c['grn'], 8: c['rdk']}[x]); st.dot(x + 1, 11, 13, c['lt'])       # three lamps on the desk
    for z in (8, 6, 4):
        for x in range(9, 13): st.dot(x, 13, z, c['ink'])
        for x in range(9, 13): st.dot(x, 13, z - 1, c['lt'])
    for j, r in enumerate(('.gg.', 'gGGg', '.gg.')):                                                  # the crest
        for i, v in enumerate(r):
            if v != '.': st.dot(3 + i, 13, 8 - j, c['gold'] if v == 'g' else c['gdk'])
    st.block(chamfer(2, 13, 4, 7, 1), 13, 21, lambda x, y: c['lit'] if y < 6 else c['pale'], side(99))
    for j, r in enumerate(DIAL):
        for i, v in enumerate(r): st.dot(3 + i, 7, 19 - j, key[v])
    depth.sel_out(a, {c['lit']: c['md'], c['pale']: c['md'], c['lt']: c['dk'], c['md']: c['dk'], c['dk']: c['ink'], c['gold']: c['gdk']}, {c['lit']: c['lt'], c['pale']: c['lt']})
    a.shade(1, 24, 14, 29, c['sh'], 1); return a.img()


if __name__ == '__main__':
    import mirror_hall as M, switchboard as W, things
    from PIL import Image
    def on(floor, im, w=None):
        o = Image.new('RGB', im.size, floor)
        o.paste(im, (0, 0), im); return o
    def up(p): o = Image.new('RGBA', (16, 32)); o.paste(p[1], (0, 0)); o.paste(p[0], (0, 16)); return o
    def col(*ims): o = Image.new('RGBA', (16, 16 * len(ims))); [o.paste(i, (0, 16 * k)) for k, i in enumerate(ims)]; return o
    def row(*ims): o = Image.new('RGBA', (16 * len(ims), max(i.height for i in ims))); [o.paste(i, (16 * k, 0)) for k, i in enumerate(ims)]; return o
    F, B = (222, 213, 222), (208, 220, 232); bd = lambda m, x: col(row(*[m.socket(k) if x else socket(W.SHAPES[k], k) for k in range(4)]), row(*[(m.board() if x else board())[i] for i in (2, 3, 6, 1)])) if False else None     # noqa: E731
    def panel(f, g):
        o = Image.new('RGBA', (64, 32)); b = g(); [o.paste(f(k), (16 * k, 0)) for k in range(4)]; [o.paste(b[i], (16 * k, 16)) for k, i in enumerate((4, 0, 5, 1))]; return o
    t = things.old_counter()
    sheet = depth.sheet("Sevii's two new Gyms: the new tiles", 'First pass on the left, perspective and shading pass on the right', [
        ('Standing mirror, glass wall, end of the wall', [on(F, row(up(M.mirror()), col(M.glass(), M.glass(), M.glass(True)))), on(F, row(up(mirror()), col(glass(post=False), glass(), glass(True))))]),
        ('Glass door (shut), and the way through once it opens', [on(F, row(M.door(1))), on(F, row(doorway(True), doorway(False), opening()))]),
        ('The board', [on((164, 172, 222), panel(W.socket, W.board)), on((164, 172, 222), panel(lambda k: socket(W.SHAPES[k], k), board))]),
        ('Warp pads, off and on', [on(B, row(W.pad(0, 0), W.pad(3, 0), W.pad(7, 1), W.pad(1, 1))), on(B, row(pad(W.SHAPES[0], 0, 0), pad(W.SHAPES[3], 3, 0), pad(W.SHAPES[7], 7, 1), pad(W.SHAPES[1], 1, 1)))]),
        ("Grand Table's counter", [on(B, t), on(B, counter())])], 6)
    sheet.save(sys.argv[1]); print(sheet.size)
