"""Install Team Torrent mark F ('Bone T, three streams', V2), the owner's pick.

    .venv/bin/python dev_scripts/team_torrent_logo/install.py          # dry run
    .venv/bin/python dev_scripts/team_torrent_logo/install.py --write  # edit graphics/

Every sprite is edited IN PLACE as it stands in graphics/ (the owner edits art
by hand): Aqua's mark is cleared and F stamped, pixel indices only, so each
file keeps its own palette, size, bit depth and transparency. Before writing,
each target is checked: Aqua's mark must still be where the mockups found it
(so a hand edit since then stops the install instead of being overwritten).

The battle transition (team_aqua.png/.bin) is rebuilt from concept F V2 and
padded to the original 64x96 tileset. B_TRANSITION_AQUA and its code are
unchanged.

Then 07_installed_check.png: original | mockup | installed for each file,
plus the frames the mockups didn't cover (side views, Shelly).
"""
import os, sys, struct, zlib
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from PIL import Image, ImageDraw
import sprites2  # noqa: F401  (adds the F marks to the specs)
from sprites import OW_BANDANA, OW_COURTNEY, TP, OW_FRAMES, G, stamp, rgb, edited
from gbalogo import TRANS, OUT, pack, load_logo, grid_to_image, EVIL
from shapes import to_indices
from concepts2 import concept_f

KEY = 'F2'
# Side views (frames 2, 7, 8; 7 and 8 one pixel lower): Aqua's mark shows
# edge-on as a grey zigzag at x3-4, y14-17. F edge-on: the bar's end on top,
# the stem straight down the bandana's front edge.
OW_SIDE_FRAMES = [(2, 0), (7, 1), (8, 1)]
OW_SIDE = {
    'expect': (3, 14, ['b6', '6b', 'b6', '6b']),
    'F2': (3, 14, ['bb', 'b6', 'b6', '66']),
}
# Shelly (aqua_admin_f, used by four trainers): Aqua's mark shows only as a
# pale (9) sliver round the side of her head: a bar at x37-38, y2, then a
# diagonal down the bandana's edge (x37 y3, x38 y4, x39 y5). F edge-on: the
# bar stays, and the stem drops straight from its outer end before following
# the edge.
SHELLY = {
    'expect': (37, 2, ['99', '96', '59']),
    'F2': (37, 2, ['99', '69', '59']),
}

OW_TARGETS = [
    ('object_events/pics/people/team_aqua/aqua_member_m.png', OW_BANDANA, True),
    ('object_events/pics/people/team_aqua/aqua_member_f.png', OW_BANDANA, True),
    ('object_events/pics/people/matt.png', OW_BANDANA, True),
    ('object_events/pics/people/courtney.png', OW_COURTNEY, False),
]
TP_TARGETS = ['aqua_grunt_m', 'aqua_grunt_f', 'aqua_admin_m', 'courtney']

# What Aqua's mark looks like where each 'clear' block goes (checked before
# writing). Overworld front frames: the ring-and-legs mark in e and b.
OW_EXPECT = {
    id(OW_BANDANA): (6, 14, ['5ee5', 'e55e', '6bb6', 'b66b']),
    id(OW_COURTNEY): (6, 15, ['ffff', '.ff.']),
}
TP_EXPECT = {
    'aqua_grunt_m': (26, 9, ['..e.', '.ee.', 'e..e', '.ee.', 'e..e']),
    'aqua_grunt_f': (35, 6, ['.e..', '.ee.', 'e..e', '.ee.', 'e..e']),
    'aqua_admin_m': (27, 4, ['..e.', 'e..e', '.ee.', 'e..e']),
    'courtney': (34, 22, ['.ee.', 'e..e', 'e.ee']),
}


def check(px, block, ox=0, oy=0, loose=False):
    """True if every non-'.' char of block matches the image. For the Aqua
    'expect' patterns only the mark's own pixels (e, f, b, 9) are compared
    unless loose is False."""
    x0, y0, rows = block
    for dy, row in enumerate(rows):
        for dx, ch in enumerate(row):
            if ch == '.':
                continue
            if loose and ch not in 'efb9':
                continue
            if px[ox + x0 + dx, oy + y0 + dy] != int(ch, 16):
                return False
    return True


def png_meta(path):
    """IHDR, PLTE and tRNS bytes, to prove the format didn't change."""
    data = open(path, 'rb').read()
    i, out = 8, {}
    while i < len(data):
        n, = struct.unpack('>I', data[i:i + 4])
        t = data[i + 4:i + 8].decode()
        if t in ('IHDR', 'PLTE', 'tRNS'):
            out[t] = data[i + 8:i + 8 + n]
        i += 12 + n
    return out


def edit_overworld(path, spec, side):
    im = Image.open(path)
    im.load()
    px = im.load()
    for fx, dy in OW_FRAMES:
        if not check(px, OW_EXPECT[id(spec)], fx * 16, dy, loose=True):
            raise SystemExit('%s frame %d: Aqua mark not where expected (hand-edited?)' % (path, fx))
        stamp(px, spec['clear'], fx * 16, dy)
        stamp(px, spec[KEY], fx * 16, dy)
    if side:
        for fx, dy in OW_SIDE_FRAMES:
            if not check(px, OW_SIDE['expect'], fx * 16, dy):
                raise SystemExit('%s side frame %d: Aqua mark not where expected' % (path, fx))
            stamp(px, OW_SIDE[KEY], fx * 16, dy)
    return im


def edit_tp(path, name):
    im = Image.open(path)
    im.load()
    px = im.load()
    if name == 'aqua_admin_f':
        if not check(px, SHELLY['expect']):
            raise SystemExit('%s: mark not where expected' % path)
        stamp(px, SHELLY[KEY])
        return im
    if not check(px, TP_EXPECT[name], loose=True):
        raise SystemExit('%s: Aqua mark not where expected (hand-edited?)' % path)
    stamp(px, TP[name]['clear'])
    stamp(px, TP[name][KEY])
    return im


def transition():
    g = to_indices(concept_f(2).coverage(), 2)
    tiles, ent = pack(g)
    assert len(tiles) <= 96, len(tiles)
    tiles += [tuple([0] * 64)] * (96 - len(tiles))   # pad to the original 64x96
    ts = Image.new('P', (64, 96), 0)
    ts.putpalette([c for rgb_ in EVIL for c in rgb_])
    p = ts.load()
    for n, t in enumerate(tiles):
        for i, v in enumerate(t):
            p[(n % 8) * 8 + i % 8, (n // 8) * 8 + i // 8] = v
    return g, ts, struct.pack('<1024H', *ent)


def main():
    write = '--write' in sys.argv
    jobs = []  # (dest path, new image or bytes)
    for rel, spec, side in OW_TARGETS:
        path = os.path.join(G, rel)
        jobs.append((path, edit_overworld(path, spec, side)))
    for name in TP_TARGETS + ['aqua_admin_f']:
        path = os.path.join(G, 'trainers', 'front_pics', name + '.png')
        jobs.append((path, edit_tp(path, name)))
    grid, ts, tm = transition()
    jobs.append((os.path.join(TRANS, 'team_aqua.png'), ts))
    jobs.append((os.path.join(TRANS, 'team_aqua.bin'), tm))
    originals = {p: (Image.open(p).copy() if p.endswith('.png') else open(p, 'rb').read()) for p, _ in jobs}
    metas = {p: png_meta(p) for p, _ in jobs if p.endswith('.png')}
    if not write:
        for p, _ in jobs:
            print('would write', os.path.relpath(p, G))
        return
    for p, new in jobs:
        if isinstance(new, bytes):
            open(p, 'wb').write(new)
        else:
            new.save(p)
        print('wrote', os.path.relpath(p, G))
    # read back: format unchanged, pixels as intended, transition decodes to F
    for p, new in jobs:
        if p.endswith('.png'):
            m = png_meta(p)
            ihdr_old, ihdr_new = metas[p]['IHDR'], m['IHDR']
            assert ihdr_old[:10] == ihdr_new[:10], (p, 'IHDR changed')   # size, depth, colour type
            if 'team_aqua' not in p:
                assert metas[p].get('PLTE') == m.get('PLTE'), (p, 'palette changed')
                assert metas[p].get('tRNS') == m.get('tRNS'), (p, 'tRNS changed')
            back = Image.open(p)
            assert list(back.getdata()) == list(new.getdata()), p
        else:
            assert open(p, 'rb').read() == new
    assert load_logo('team_aqua') == grid, 'transition does not decode to F'
    check_sheet(originals)
    print('read back OK')


def decode(ts, data):
    """240x160 index grid from a tileset image and tilemap bytes."""
    tpx, ent = ts.load(), struct.unpack('<1024H', data)
    g = [[0] * 240 for _ in range(160)]
    for ty in range(20):
        for tx in range(30):
            e = ent[ty * 32 + tx]
            t, hf, vf = e & 0x3FF, (e >> 10) & 1, (e >> 11) & 1
            sx, sy = (t % 8) * 8, (t // 8) * 8
            for y in range(8):
                for x in range(8):
                    g[ty * 8 + y][tx * 8 + x] = tpx[sx + (7 - x if hf else x), sy + (7 - y if vf else y)]
    return g


def check_sheet(originals):
    """Original | mockup (sprites2 / concepts2) | installed, at 4x."""
    rows = []
    mock_dir = os.path.join(OUT, 'out', 'sprites')
    mock_names = {
        'aqua_member_m.png': 'F2_Grunt_M_overworld.png', 'aqua_member_f.png': 'F2_Grunt_F_overworld.png',
        'matt.png': 'F2_Matt_overworld_new.png', 'courtney.png': None,
    }
    for rel, _, _ in OW_TARGETS:
        p = os.path.join(G, rel)
        base = os.path.basename(p)
        mock = mock_names.get(base) or 'F2_Courtney_overworld.png'
        rows.append((rel.split('/')[-1] + ' (all 9 frames)', originals[p], Image.open(os.path.join(mock_dir, mock)), Image.open(p)))
    tpm = {'aqua_grunt_m': 'F2_Grunt_M_trainer_pic.png', 'aqua_grunt_f': 'F2_Grunt_F_trainer_pic.png',
           'aqua_admin_m': 'F2_Matt_trainer_pic.png', 'courtney': 'F2_Courtney_trainer_pic.png', 'aqua_admin_f': None}
    for name in TP_TARGETS + ['aqua_admin_f']:
        p = os.path.join(G, 'trainers', 'front_pics', name + '.png')
        mock = Image.open(os.path.join(mock_dir, tpm[name])) if tpm[name] else None
        rows.append((name + '.png' + ('' if mock else ' (not mocked: edge-on sliver)'), originals[p], mock, Image.open(p)))
    s = 4
    colw = 144 * s + 16
    H = sum((im[1].height * s + 30) for im in rows) + 60 + 160 * 2 + 40
    sheet = Image.new('RGB', (16 + 3 * colw, H), (24, 28, 36))
    d = ImageDraw.Draw(sheet)
    for i, t in enumerate(('before (graphics/ at HEAD)', 'mockup (05_on_sprites_round2)', 'installed (read back from graphics/)')):
        d.text((16 + i * colw, 8), t, fill=(255, 220, 120))
    y = 28
    for label, a, m, b in rows:
        d.text((16, y), label, fill=(220, 220, 220))
        for i, im in enumerate((a, m, b)):
            if im is None:
                continue
            sheet.paste(rgb(im).resize((im.width * s, im.height * s), Image.NEAREST), (16 + i * colw, y + 14))
        if m is not None:
            # does the installed file match the mockup in the frames it covered?
            frames = OW_FRAMES if b.width == 144 else [(0, 0)]
            same = all(b.crop((fx * 16, 0, fx * 16 + 16, 32)).tobytes() == m.crop((fx * 16, 0, fx * 16 + 16, 32)).tobytes()
                       for fx, _ in frames) if b.width == 144 else b.tobytes() == m.tobytes()
            d.text((16 + 2 * colw, y), 'matches mockup' + (' (frames 0, 3, 4; side frames 2, 7, 8 new)' if b.width == 144 else '') if same else 'DIFFERS from mockup',
                   fill=(120, 230, 120) if same else (255, 90, 90))
        y += a.height * s + 30
    d.text((16, y), 'team_aqua.png/.bin: before | installed (decoded from the tilemap, 2x)', fill=(220, 220, 220))
    bg = (49, 82, 140)
    before = decode(originals[os.path.join(TRANS, 'team_aqua.png')], originals[os.path.join(TRANS, 'team_aqua.bin')])
    sheet.paste(grid_to_image(before, bg=bg).resize((480, 320), Image.NEAREST), (16, y + 14))
    sheet.paste(grid_to_image(load_logo('team_aqua'), bg=bg).resize((480, 320), Image.NEAREST), (16 + 2 * colw, y + 14))
    sheet.save(os.path.join(OUT, '07_installed_check.png'))


if __name__ == '__main__':
    main()
