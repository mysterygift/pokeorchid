"""The two strongest Team Torrent marks (A 'Falling T', B 'Split Drop') at
sprite size, hand-placed pixel by pixel on copies of the real sprites.

    .venv/bin/python dev_scripts/team_torrent_logo/sprites.py

Reads graphics/ only (read-only) and writes 02_on_sprites.png and the edited
copies in out/sprites/. Every edit uses the sprite's own palette indices.

Edit blocks: (x, y, rows). Each row is a string of palette indices in hex;
'.' keeps the pixel underneath. 'clear' removes Aqua's mark (the bandana
colours it sat on), then the mark is stamped on top.
"""
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from PIL import Image, ImageDraw
from gbalogo import ROOT, OUT

G = os.path.join(ROOT, 'graphics')

# --- overworld (16x32 frames; the mark shows on frames 0, 3, 4, facing down;
# 3 and 4 are one pixel lower, the walk bob) -------------------------------
OW_FRAMES = [(0, 0), (3, 1), (4, 1)]

# Grunts and Matt share one layout: light bandana 5, dark 6, white e, grey b.
OW_BANDANA = {
    'clear': (6, 14, ['5555', '5555', '6666', '6666']),
    'A1': (6, 14, ['eeee', '5ee5', '6ee6']),
    # V2: the stem's lower half steps to grey b where the bandana turns into
    # shadow, as Aqua's mark does. (Bone knobs in grey were tried: at 4 px
    # they turn the T into a Y, so the small mark is a plain T.)
    'A2': (6, 14, ['eeee', '5ee5', '6bb6']),
    'B1': (6, 13, ['5ee5', 'eeee', 'eeee', '6bb6']),
    # V2: the drop's middle row is cut by the T bar in the bandana's own dark.
    # V2: the T bar shows in the light bandana colour, so the drop's outline
    # stays whole instead of turning into a ring.
    'B2': (6, 13, ['5ee5', 'eeee', 'e55e', '6bb6']),
}
# Courtney's hood: the black V (f) on its face becomes the mark, white on 9.
OW_COURTNEY = {
    'clear': (6, 15, ['8888', '.99.']),
    'A1': (6, 15, ['eeee', '.ee.']),
    'A2': (6, 15, ['eeee', '8ee8']),
    'B1': (6, 14, ['.ee.', 'eeee', '.ee.']),
    'B2': (6, 14, ['.ee.', 'eeee', 'e88e', '.ee.']),
}

# --- trainer pictures (64x64) --------------------------------------------
TP = {
    # Aqua's mark sits at x26-29, y9-13, on a bandana of 5 (light) and 6.
    'aqua_grunt_m': {
        'clear': (25, 9, ['555556', '555666', '666666', '666666', '666666']),
        'A1': (26, 10, ['eeee', '6ee6', '6ee6', '66e6']),
        'A2': (25, 10, ['5eeee6', '66ee66', '66e566', '666566']),
        'B1': (25, 8, ['..e...', '.eee5.', 'eeeee6', 'e666e6', 'ee6ee6', '6eee66']),
        'B2': (25, 8, ['..e...', '.eee5.', 'eeeee6', 'e555e6', 'ee5ee6', '6e5e66']),
    },
    # x35-38, y6-10, near the bandana's right edge; 5 light, 6, 7 dark.
    'aqua_grunt_f': {
        'clear': (35, 6, ['6666', '6665', '6677', '6677', '7777']),
        'A1': (35, 7, ['eeee', '6ee7', '6ee7', '77e7']),
        'A2': (35, 7, ['eeee', '6ee7', '6e97', '7757']),
        'B1': (34, 5, ['..e..', '.eee.', 'eeeee', 'e777e', 'ee7ee', '7eee7']),
        'B2': (34, 5, ['..e..', '.eee.', 'eeeee', 'e555e', 'ee5ee', '7e9e7']),
    },
    # Matt (aqua_admin_m.png as it is in the worktree): x27-30, y3-7, with a
    # pale 9 rim round Aqua's peak.
    'aqua_admin_m': {
        'clear': (27, 3, ['6555', '5555', '5555', '5555', '5556']),
        'A1': (27, 4, ['eeee', '5ee5', '5ee5', '55e6']),
        'A2': (27, 4, ['eeee', '5ee5', '5e95', '5595']),
        'B1': (26, 2, ['..e..', '.eee.', 'eeeee', 'e666e', 'ee6ee', '5eee6']),
        'B2': (26, 2, ['..e..', '.eee.', 'eeeee', 'e555e', 'ee5ee', '5e9e6']),
    },
    # Courtney: white mark on her shirt (d), x33-39, y22-25; hair 7/9 to the left.
    'courtney': {
        'clear': (33, 22, ['79ddddd', '7dddddd', '7dddddd', 'ddddddd']),
        'A1': (35, 22, ['eeee', 'deed', 'deed', 'ddedd'[:4]]),
        'A2': (35, 22, ['eeee', 'deed', 'dced', 'dcdd']),
        'B1': (34, 21, ['...e..', '..eee.', '.eeeee', '.eddde', '.eedee', '..eee.']),
        'B2': (34, 21, ['...e..', '..eee.', '.eeeee', '.ecdce', '.eedee', '..ece.']),
    },
}


def stamp(px, block, ox=0, oy=0):
    x0, y0, rows = block
    for dy, row in enumerate(rows):
        for dx, ch in enumerate(row):
            if ch != '.':
                px[ox + x0 + dx, oy + y0 + dy] = int(ch, 16)


def edited(path, spec, key, frames=None):
    im = Image.open(path).copy()
    px = im.load()
    if key != 'orig':
        for fx, dy in (frames or [(0, 0)]):
            stamp(px, spec['clear'], fx * 16, dy)
            stamp(px, spec[key], fx * 16, dy)
    return im


SPRITES = [
    ('Grunt M, overworld', 'object_events/pics/people/team_aqua/aqua_member_m.png', OW_BANDANA, OW_FRAMES),
    ('Grunt F, overworld', 'object_events/pics/people/team_aqua/aqua_member_f.png', OW_BANDANA, OW_FRAMES),
    ('Matt, overworld (new)', 'object_events/pics/people/matt.png', OW_BANDANA, OW_FRAMES),
    ('Courtney, overworld', 'object_events/pics/people/courtney.png', OW_COURTNEY, OW_FRAMES),
    ('Grunt M, trainer pic', 'trainers/front_pics/aqua_grunt_m.png', TP['aqua_grunt_m'], None),
    ('Grunt F, trainer pic', 'trainers/front_pics/aqua_grunt_f.png', TP['aqua_grunt_f'], None),
    ('Matt, trainer pic', 'trainers/front_pics/aqua_admin_m.png', TP['aqua_admin_m'], None),
    ('Courtney, trainer pic', 'trainers/front_pics/courtney.png', TP['courtney'], None),
]
COLS = [('orig', 'Aqua (now)'), ('A1', 'A Falling T V1'), ('A2', 'A Falling T V2'),
        ('B1', 'B Split Drop V1'), ('B2', 'B Split Drop V2')]
FLOOR = (90, 92, 110)  # hideout floor tone behind the 1x copies


def rgb(im, bg=None):
    """P image -> RGB, index 0 shown as bg (the sprite's transparent colour)."""
    pal = im.getpalette()
    out = Image.new('RGB', im.size)
    sp, op = im.load(), out.load()
    for y in range(im.height):
        for x in range(im.width):
            i = sp[x, y]
            op[x, y] = bg if (i == 0 and bg) else tuple(pal[i * 3:i * 3 + 3])
    return out


def main(out_name='02_on_sprites.png'):
    os.makedirs(os.path.join(OUT, 'out', 'sprites'), exist_ok=True)
    # one row per sprite; overworld rows show frame 0 at 1x and 4x plus the
    # three facing-down frames at 1x; trainer pics show 1x and 4x.
    cellw = 4 * 64 + 64 + 24
    pad = 10
    rows = []
    for name, rel, spec, frames in SPRITES:
        path = os.path.join(G, rel)
        rows.append((name, [(k, edited(path, spec, k, frames)) for k, _ in COLS], frames is not None))
    rowh = [4 * 32 + 40 if ow else 4 * 64 + 30 for _, _, ow in rows]
    sheet = Image.new('RGB', (pad + len(COLS) * cellw, 40 + sum(rowh) + pad * len(rows)), (24, 28, 36))
    d = ImageDraw.Draw(sheet)
    d.text((pad, 8), 'Team Torrent mark on sprites: each column is a copy of the sprite in its own palette. 1x on the left, 4x on the right.', fill=(255, 255, 255))
    for i, (_, label) in enumerate(COLS):
        d.text((pad + i * cellw, 24), label, fill=(255, 220, 120))
    y = 40
    for (name, ims, ow), h in zip(rows, rowh):
        d.text((pad, y), name, fill=(200, 200, 200))
        for i, (k, im) in enumerate(ims):
            x = pad + i * cellw
            if ow:
                f0 = im.crop((0, 0, 16, 32))
                sheet.paste(rgb(f0, FLOOR), (x, y + 14))
                for j, (fx, _) in enumerate(OW_FRAMES):
                    sheet.paste(rgb(im.crop((fx * 16, 0, fx * 16 + 16, 32)), FLOOR), (x + j * 18, y + 14 + 36))
                big = rgb(f0).resize((64, 128), Image.NEAREST)
                sheet.paste(big, (x + 64, y + 14))
                head = rgb(f0.crop((2, 8, 14, 20))).resize((96, 96), Image.NEAREST)
                sheet.paste(head, (x + 64 + 70, y + 14))
            else:
                sheet.paste(rgb(im, FLOOR), (x, y + 14))
                sheet.paste(rgb(im).resize((256, 256), Image.NEAREST), (x + 64 + 8, y + 14))
            if k != 'orig':
                im.save(os.path.join(OUT, 'out', 'sprites', '%s_%s' % (k, os.path.basename(name.replace(', ', '_').replace(' ', '_').replace('(', '').replace(')', '')) + '.png')))
        y += h + pad
    sheet.save(os.path.join(OUT, out_name))
    print('wrote', out_name, sheet.size)


if __name__ == '__main__':
    main()
