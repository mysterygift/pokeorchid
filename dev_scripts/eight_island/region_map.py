"""Eight Island on the Sevii region map, as Orchid's MAP v2 screen would draw it (dev_scripts/voyages/regionmap/rm_common.py).
Read only. Two spots:
  A, east of Six Island (the owner's words): REGION_MAP_SEVII67, Eight Island at cell (21, 5), the Abyssal Ruins at (20, 5). The
    island's picture is FireRed's own: the four tiles of the unused island on the Sevii 4-5 map, copied into the 6-7 sheet;
  B, the island in the owner's picture: REGION_MAP_SEVII45, where FireRed already drew an island that no map section uses, at
    cell (10, 8), right beside the Four-Five Strait (SeviiSeaRouteC). Nothing to draw: one cell for the island, one for the ruins.

usage: .venv/bin/python -B dev_scripts/eight_island/region_map.py   -> mockups/region_map.png
"""
import os, sys, types
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..', '..'))
RMDIR = os.path.join(ROOT, 'dev_scripts', 'voyages', 'regionmap')
sys.path.insert(0, RMDIR)
# rm_common loads the player's head from a .gbapal the build makes; a mock doesn't need the build, so it borrows the cursor's palette
_src = open(os.path.join(RMDIR, 'rm_common.py')).read().replace('_gbapal(os.path.join(RM, "brendan_icon.gbapal"))', 'CURSOR_PAL')
C = types.ModuleType('rm_common'); C.__file__ = os.path.join(RMDIR, 'rm_common.py'); sys.modules['rm_common'] = C
exec(compile(_src, C.__file__, 'exec'), C.__dict__)
from PIL import Image, ImageDraw, ImageFont  # noqa: E402

OUT = os.path.join(HERE, 'mockups')
K = 3
BG, INK, SOFT, GOLD = (24, 26, 34), (240, 240, 240), (190, 196, 210), (255, 204, 80)
ISLE_TILES = (80, 72, 104, 88)          # the unused island on the 4-5 map: tiles x 10-12, y 9-10 (cell (10, 8))


def font(n, bold=False):
    for p in ('/System/Library/Fonts/Supplemental/Arial Bold.ttf' if bold else '/System/Library/Fonts/Supplemental/Arial.ttf',):
        if os.path.exists(p): return ImageFont.truetype(p, n)
    return ImageFont.load_default()


def terrain(key):
    return C.bg2(os.path.join(C.RM, 'map_sevii_%s.png' % key), os.path.join(C.RM, 'map_sevii_%s.bin' % key)).convert('RGB')


def spot_a():
    t = terrain('67'); isle = terrain('45').crop(ISLE_TILES)
    t.paste(isle, (ISLE_TILES[0] + (21 - 10) * 8, ISLE_TILES[1] + (5 - 8) * 8))
    nodes = [((17, 5), False, True), ((5, 8), False, True), ((18, 13), False, True), ((21, 5), False, True), ((20, 5), True, True)]
    return C.screen(t, 'SEVII ISLANDS', 'EIGHT ISLAND', nodes=nodes, cursor=(21, 5)), C.screen(t, 'SEVII ISLANDS', 'ABYSSAL RUINS', nodes=nodes, cursor=(20, 5))


def spot_b():
    t = terrain('45')
    nodes = [((3, 4), False, True), ((16, 11), False, True), ((10, 8), False, True), ((11, 8), True, True)]
    return C.screen(t, 'SEVII ISLANDS', 'EIGHT ISLAND', nodes=nodes, cursor=(10, 8)), C.screen(t, 'SEVII ISLANDS', 'ABYSSAL RUINS', nodes=nodes, cursor=(11, 8))


def cells(key, new, isle=False):
    """the region map grid at 3x: every section's cells outlined, the new ones in gold"""
    import re
    rows = [re.findall(r'MAPSEC_\w+', r) for r in open(os.path.join(ROOT, 'src', 'data', 'region_map', 'region_map_layout_sevii%s.h' % key)).read().split('\n') if r.strip().startswith('{MAPSEC')]
    t = spot_a()[0] if isle else None
    im = (terrain(key) if t is None else terrain('67')).copy()
    if isle: im.paste(terrain('45').crop(ISLE_TILES), (ISLE_TILES[0] + 88, ISLE_TILES[1] - 24))
    im = im.resize((im.width * K, im.height * K), 0); d = ImageDraw.Draw(im)
    for y, r in enumerate(rows):
        for x, s in enumerate(r):
            if s != 'MAPSEC_NONE':
                px, py = (8 + x * 8) * K, (16 + y * 8) * K
                d.rectangle((px, py, px + 8 * K - 1, py + 8 * K - 1), outline=(255, 255, 255))
    for i, ((x, y), name) in enumerate(new.items()):
        px, py = (8 + x * 8) * K, (16 + y * 8) * K
        d.rectangle((px, py, px + 8 * K - 1, py + 8 * K - 1), outline=GOLD, width=3)
        f = font(18, True); tw = d.textlength(name, font=f)
        d.text((px + 4 * K - tw / 2, py + 8 * K + 4 if i == 0 else py - 24), name, font=f, fill=GOLD)
    return im


def main():
    os.makedirs(OUT, exist_ok=True)
    up = lambda im: im.convert('RGB').resize((im.width * K, im.height * K), 0)  # noqa: E731
    owner = Image.open(os.path.join(HERE, 'ref', 'owner_region_map.png')).convert('RGB')
    owner = owner.resize((owner.width * K, owner.height * K), 0)
    a1, a2 = spot_a(); b1, b2 = spot_b()
    ca = cells('67', {(21, 5): 'EIGHT', (20, 5): 'RUINS'}, isle=True); cb = cells('45', {(10, 8): 'EIGHT', (11, 8): 'RUINS'})
    cw = 240 * K; pad = 40; gap = 40
    W = pad * 2 + cw * 3 + gap * 2; H = 160 + (160 * K + 90) * 3 + 40
    o = Image.new('RGB', (W, H), BG); d = ImageDraw.Draw(o)
    d.text((pad, 24), 'Eight Island on the Sevii region map', font=font(50, True), fill=INK)
    d.text((pad, 92), 'Orchid\'s MAP v2 screen at 3x. Spot A follows the words "to the right of 6 island"; spot B is the island in the picture. Pick one.', font=font(24), fill=SOFT)
    y = 150
    d.text((pad, y), 'Your picture', font=font(28, True), fill=GOLD); o.paste(owner, (pad, y + 44))
    tx = pad + owner.width + gap
    for i, line in enumerate((
            'It is FireRed\'s Sevii 4-5 map (map_sevii_45.png): Five Island\'s cluster at the bottom right, Four Island under the',
            'red name box at the top left. The green island in the middle is drawn in FireRed\'s own art, but no map section uses',
            'it: in Orchid\'s grid it is cell (10, 8), one square east of the Four-Five Strait (Sevii Sea Route C).',
            '',
            'Six Island is on the other Sevii map (6-7), so the words and the picture point to two places: both are drawn below.',
            '',
            'Your first picture (Sevii Isle 8) is not a sea map in Orchid: it is FireRed\'s unused prototype layout,',
            'LAYOUT_PROTOTYPE_SEVII_ISLE_8 (84 x 20), deleted in 8ee39561d7. It is Eight Island\'s own map in this plan.')):
        d.text((tx, y + 50 + i * 34), line, font=font(22), fill=SOFT)
    y += 160 * K + 90
    for row, (cap, ims) in enumerate((('A: east of Six Island (Sevii 6-7 map)', (a1, a2, ca)), ('B: the island in your picture (Sevii 4-5 map)', (b1, b2, cb)))):
        d.text((pad, y), cap, font=font(28, True), fill=GOLD)
        for i, im in enumerate(ims):
            im = up(im) if im.width == 240 else im
            o.paste(im, (pad + i * (cw + gap), y + 44))
        y += 160 * K + 90
    o = o.crop((0, 0, W, y - 40))
    o.save(os.path.join(OUT, 'region_map.png')); print('region_map.png', o.size)


if __name__ == '__main__':
    main()
