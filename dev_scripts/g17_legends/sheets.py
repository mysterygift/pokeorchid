"""G17 mockup sheets for the owner (read only): writes dev_scripts/g17_legends/mockups/g17_*.png.

  g17_1_crater.png      the crater map off Ruin Valley, with the meteorite V1 and V2 side by side
  g17_2_puzzle.png      the triangle's eleven squares (Birth Island's, moved two squares west) and the four Deoxys
  g17_3_ruin_valley.png Ruin Valley's south-east corner before and after the crash: two squares change, nothing else
  g17_4_white_rock.png  Jirachi floating down to the White Rock on the Upper Face (no new art; the scene's frames)

usage: .venv/bin/python -B dev_scripts/g17_legends/sheets.py
"""
import os, struct, sys
from PIL import Image, ImageDraw, ImageFont

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(ROOT, 'dev_scripts', 'train_ui'))
import crater_map as C                     # noqa: E402
import meteor as M                         # noqa: E402
from render_layout import Tilesets         # noqa: E402

OUT = os.path.join(HERE, 'mockups')
S = 2
try:
    FONT = ImageFont.truetype('/System/Library/Fonts/Supplemental/Arial.ttf', 15)
    BIG = ImageFont.truetype('/System/Library/Fonts/Supplemental/Arial Bold.ttf', 20)
except OSError:
    FONT = BIG = ImageFont.load_default()


def pal_file(path):
    v = list(map(int, open(path).read().split()[3:]))
    return [tuple(v[i * 3:i * 3 + 3]) for i in range(16)]


def spr(png, pal=None, w=None, h=None, frame=0):
    b = Image.open(os.path.join(ROOT, png))
    w = w or b.width
    h = h or b.height
    cols = pal_file(os.path.join(ROOT, pal)) if pal else None
    im = Image.new('RGBA', (w, h))
    px = b.load()
    for y in range(h):
        for x in range(w):
            i = px[frame * w + x, y]
            if i:
                im.putpixel((x, y), cols[i] + (255,) if cols else b.convert('RGBA').getpixel((frame * w + x, y)))
    return im


def player():
    return spr('graphics/object_events/pics/people/brendan/walking.png', None, 16, 32, 0)


def triangle(level=0):
    return spr('graphics/object_events/pics/misc/birth_island_stone.png', 'graphics/field_effects/palettes/deoxys_rock_%d.pal' % (level + 1))


def mon(path, frame=0):
    d = os.path.dirname(path)
    return spr(path, os.path.join(d, 'overworld_normal.pal'), 32, 32, frame)


def place(im, s, x, y, scale=S):
    """an object sprite standing on square (x, y): bottom centred on the square's bottom"""
    s = s.resize((s.width * scale, s.height * scale), Image.NEAREST)
    im.paste(s, (x * 16 * scale + 8 * scale - s.width // 2, (y + 1) * 16 * scale - s.height), s)


def render(grid, ts, overrides=None):
    h, w = len(grid), len(grid[0])
    im = Image.new('RGB', (w * 16, h * 16))
    for y in range(h):
        for x in range(w):
            im.paste(ts.metatile(grid[y][x]), (x * 16, y * 16))
    for (x, y), tile in (overrides or {}).items():
        im.paste(tile, (x * 16, y * 16))
    return im


def meteor_cells(a, cells):
    pal = M.palette()
    out = {}
    for cx, cy in cells:
        sub = Image.new('RGB', (16, 16))
        sub.putdata([pal[a.px[cy * 16 + y][cx * 16 + x]] for y in range(16) for x in range(16)])
        out[C.METEOR[0] - 1 + cx, C.METEOR[1] - 1 + cy] = sub
    return out


def title(im, text, sub=None):
    d = ImageDraw.Draw(im)
    d.text((16, 10), text, font=BIG, fill=(255, 255, 255))
    if sub:
        d.text((16, 38), sub, font=FONT, fill=(220, 220, 220))


def panel(img, label):
    p = Image.new('RGB', (img.width, img.height + 30), (30, 30, 34))
    p.paste(img, (0, 30))
    ImageDraw.Draw(p).text((6, 6), label, font=FONT, fill=(255, 235, 120))
    return p


def sheet(panels, head, sub, gap=16):
    w = sum(p.width for p in panels) + gap * (len(panels) + 1)
    h = max(p.height for p in panels) + 80 + gap
    im = Image.new('RGB', (w, h), (20, 20, 24))
    title(im, head, sub)
    x = gap
    for p in panels:
        im.paste(p, (x, 70))
        x += p.width + gap
    return im


def crater(v, ts):
    a = M.v1() if v == 1 else M.v2()
    cells = M.CENTRE if v == 1 else M.RING
    im = render(C.grid(), ts, meteor_cells(a, cells)).convert('RGBA')
    im = im.resize((im.width * S, im.height * S), Image.NEAREST)
    place(im, triangle(), *C.SPOTS[0])
    place(im, player(), C.MOUTH[0], C.MOUTH[1] + 1)
    return im.convert('RGB'), len(M.tiles(a, cells))


def main():
    os.makedirs(OUT, exist_ok=True)
    ts = Tilesets('gTileset_General', 'gTileset_SeviiIslands')

    # 1. the crater, V1 and V2
    (c1, n1), (c2, n2) = crater(1, ts), crater(2, ts)
    sheet([panel(c1, 'V1  flat boulder, plain sand: %d new 8x8 tiles' % n1), panel(c2, 'V2  rounded, sand pushed up, scorched ring: %d new tiles' % n2)],
          'G17  The crater off Ruin Valley (26 x 24, General + Sevii Islands)',
          'Every square but the meteorite is an existing piece (Ruin Valley\'s rock and walls, Outcast Island\'s face, Altering Cave\'s mouth, '
          'sand 0x124). The triangle stands where Birth Island\'s did. Palette 5 only, 0 clashes. Sevii Islands has 55 blank tiles.') \
        .save(os.path.join(OUT, 'g17_1_crater.png'))

    # 2. the puzzle: eleven squares, numbered, and the four forms
    im = render(C.grid(), ts, meteor_cells(M.v2(), M.RING)).convert('RGBA').resize((C.W * 16 * S, C.H * 16 * S), Image.NEAREST)
    d = ImageDraw.Draw(im)
    for i, (x, y) in enumerate(C.SPOTS):
        if i < 10:
            place(im, triangle(i), x, y)
    seen = {}
    for i, (x, y) in enumerate(C.SPOTS):
        k = seen.setdefault((x, y), [])
        k.append(str(i + 1))
    for (x, y), ns in seen.items():
        d.rectangle((x * 32, y * 32, x * 32 + 31, y * 32 + 31), outline=(255, 80, 80), width=2)
        d.text((x * 32 + 3, y * 32 + 2), ','.join(ns), font=FONT, fill=(255, 255, 255), stroke_width=2, stroke_fill=(0, 0, 0))
    p1 = panel(im.convert('RGB'), 'The triangle moves through these squares in order (1 to 11); 2/8 and 4/9 repeat')
    forms = Image.new('RGBA', (4 * 80, 150), (30, 30, 34, 255))
    dd = ImageDraw.Draw(forms)
    for i, (f, name) in enumerate((('attack', 'Attack'), ('defense', 'Defense'), ('speed', 'Speed'), ('', 'Normal'))):
        path = 'graphics/pokemon/deoxys/%soverworld.png' % (f + '/' if f else '')
        s = mon(path).resize((64, 64), Image.NEAREST)
        forms.paste(s, (i * 80 + 8, 30), s)
        dd.text((i * 80 + 8, 100), name, font=FONT, fill=(255, 255, 255))
        dd.text((i * 80 + 8, 120), 'no catching' if f else 'catchable', font=FONT, fill=(255, 150, 150) if f else (150, 255, 150))
    p2 = panel(forms.convert('RGB'), 'Four battles, in this order (existing sprites)')
    sheet([p1, p2], 'G17  The triangle puzzle and the four Deoxys',
          'Birth Island\'s code as it was: touch it and it moves; a long way round to the next square sends it back to 1. The eleventh touch '
          'breaks it.').save(os.path.join(OUT, 'g17_2_puzzle.png'))

    # 3. Ruin Valley's south-east corner, before and after
    L = 'data/layouts/SixIsland_RuinValley/map.bin'
    d0 = open(os.path.join(ROOT, L), 'rb').read()
    rv = [[struct.unpack_from('<H', d0, (y * 48 + x) * 2)[0] & 0x3FF for x in range(48)] for y in range(40)]
    x0, y0, x1, y1 = 34, 22, 48, 37
    crop = [row[x0:x1] for row in rv[y0:y1]]
    after = [r[:] for r in crop]
    for (x, y), v in RV_CHANGES.items():
        after[y - y0][x - x0] = v

    def rvp(g, crack):
        im = render(g, ts).convert('RGBA').resize(((x1 - x0) * 32, (y1 - y0) * 32), Image.NEAREST)
        place(im, player(), RV_MOUTH[0] - x0, RV_MOUTH[1] + 1 - y0)
        if crack:
            dd = ImageDraw.Draw(im)
            x, y = RV_MOUTH[0] - x0, RV_MOUTH[1] - y0
            dd.rectangle((x * 32, (y - 1) * 32, x * 32 + 31, y * 32 + 31), outline=(255, 80, 80), width=2)
        return im.convert('RGB')
    sheet([panel(rvp(crop, False), 'Before: a dead-end notch (map.bin is not changed)'),
           panel(rvp(after, True), 'After the crash: Altering Cave\'s mouth, set by the map script')],
          'G17  Ruin Valley, south-east: where the way to the crater opens',
          'Two squares change, at (42, 29) and (42, 30), only once the meteorite has fallen. The Dotted Hole (24, 24) and everything else '
          'are untouched.').save(os.path.join(OUT, 'g17_3_ruin_valley.png'))

    # 4. the White Rock scene
    L = [l for l in __import__('json').load(open(os.path.join(ROOT, 'data/layouts/layouts.json')))['layouts']
         if l.get('id') == 'LAYOUT_MT_BATOK_UPPER_FACE'][0]
    tsb = Tilesets(L['primary_tileset'], L['secondary_tileset'])
    db = open(os.path.join(ROOT, L['blockdata_filepath']), 'rb').read()
    W = L['width']
    bx0, by0, bx1, by1 = 24, 3, 32, 14
    g = [[struct.unpack_from('<H', db, (y * W + x) * 2)[0] & 0x3FF for x in range(bx0, bx1)] for y in range(by0, by1)]
    frames = []
    jir = mon('graphics/pokemon/jirachi/overworld.png')
    for k, (jy, label, white) in enumerate(((None, '1. Show the Wish Tag', 0), (None, '2. White flash', 1), (5, '3. Jirachi floats down', 0),
                                             (9, '4. ...to the rock: battle', 0))):
        im = render(g, tsb).convert('RGBA').resize(((bx1 - bx0) * 32, (by1 - by0) * 32), Image.NEAREST)
        place(im, spr('graphics/object_events/pics/people/brendan/walking.png', None, 16, 32, 1), 30 - bx0, 11 - by0)
        if jy is not None:
            place(im, jir, 30 - bx0, jy - by0)
        if white:
            im = Image.blend(im, Image.new('RGBA', im.size, (255, 255, 255, 255)), .8)
        frames.append(panel(im.convert('RGB'), label))
    sheet(frames, 'G17  Jirachi at the White Rock (Upper Face, nook at (30, 10))',
          'No new art: Jirachi\'s own overworld sprite, the rock G19 drew. It comes down slowly from above the screen\'s top edge.') \
        .save(os.path.join(OUT, 'g17_4_white_rock.png'))
    print('wrote', OUT)


RV_MOUTH = (42, 30)                          # the cave mouth's square in Ruin Valley (the warp)
RV_CHANGES = {(42, 29): 0x09F, (42, 30): 0x0A7}

if __name__ == '__main__':
    main()
