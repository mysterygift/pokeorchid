"""G19 sheet for the owner: the water Pokémon (Surf and the rods), and weather and music on the outside maps, as suggested.
Reads its lists from plan_a/wild.py, so the sheet and the staged tables can't drift apart. Writes g19_5_water_weather.png.

usage: .venv/bin/python -B dev_scripts/g19_batok/mockups/water_weather.py
"""
import sys
from common import *
sys.path.insert(0, os.path.join(HERE, '..', 'plan_a'))
import wild

ICON = 64


def icon(name):
    d = name.lower().replace(' midnight', '/midnight')
    b = Image.open(os.path.join(ROOT, 'graphics', 'pokemon', d, 'icon.png'))
    z = Image.new('L', b.size)
    z.putdata([255 if v else 0 for v in b.getdata()])
    a = b.convert('RGBA')
    a.putalpha(z)
    return a.crop((0, 0, 32, 32)).resize((ICON, ICON), Image.NEAREST)


def main():
    W = 2000
    im = Image.new('RGB', (W, 3000), (24, 26, 32))
    d = ImageDraw.Draw(im)
    f1, fh, f2, fb, fs = font(40, True), font(28, True), font(22), font(22, True), font(17)
    grey, white = (210, 214, 224), (255, 255, 255)
    d.text((40, 30), 'Mt. Batok (G19): water, weather and music', font=f1, fill=white)
    y = paragraph(d, 40, 88, 'Suggested by this session, for the owner to say yes to or change line by line. Nothing is installed. The land '
                  'tables are staged too, at the approved Lv 32-42 rising with the climb (plan_a/staged/WILD.md).', f2, W - 80, (180, 186, 200)) + 30

    def row(y, label, names, rates, levels):
        d.text((60, y + 20), label, font=fb, fill=grey)
        x = 330
        for n, r in zip(names, rates):
            im.paste(icon(n), (x, y), icon(n))
            d.text((x + ICON // 2, y + ICON + 2), n, font=fs, fill=white, anchor='ma')
            d.text((x + ICON // 2, y + ICON + 22), '%d%%' % r, font=fs, fill=(150, 156, 170), anchor='ma')
            x += 132
        d.text((x + 10, y + 20), levels, font=f2, fill=grey)
        return y + ICON + 56

    groups = [
        ('West caves (1F, 2F, 3F)', wild.SURF_CAVE, 'Lv %d-%d' % wild.WEST_WATER, True,
         'Surf needs Mo\'s Badge, so these pools sit with Kantu Falls (Lv 28-34), not the caves\' own Lv 12-19. Golbat over the water, '
         'as Gen 3 caves; Wooper and Marill (Lotad at night), from the fresh water that feeds Faber\'s pools.'),
        ('East caves (East 1F to East 4F)', wild.SURF_CAVE_EAST, 'Lv 32-40 (each floor its own)', False,
         'The same water, grown up: Quagsire, Azumarill and Whiscash, with Lombre at night.'),
        ('Lower and Upper Face (outside)', wild.SURF_OUT, 'Lv 35-41', False,
         'Open-air streams like Kantu Falls: Golduck (Psyduck at night), Azumarill, Lombre, Poliwhirl (Politoed at night).'),
    ]
    rods_d, rods_n = wild.RODS[0], [wild.RODS[1].get(n, n) for n in wild.RODS[0]]
    for title, (surf, swaps), lv, west, why in groups:
        d.text((40, y), title, font=fh, fill=COLOURS['main'])
        y = paragraph(d, 40, y + 42, why, f2, W - 80, grey) + 14
        y = row(y, 'Surf, day', surf, [60, 30, 5, 4, 1], lv)
        y = row(y, 'Surf, night', [swaps.get(n, n) for n in surf], [60, 30, 5, 4, 1], lv)
        y += 10
    d.text((40, y), 'Fishing, every Batok water table', font=fh, fill=COLOURS['main'])
    y = paragraph(d, 40, y + 42, 'Old and Good Rods at Kantu Falls\' levels; the Super Rod at each map\'s own levels. On the west side and '
                  'East 1F, where the Super Rod starts below Lv 33, Goldeen stands in for Seaking.', f2, W - 80, grey) + 14
    for lab, rr, rates in (('Old Rod', slice(0, 2), [70, 30]), ('Good Rod', slice(2, 5), [60, 20, 20]), ('Super Rod', slice(5, 10), [40, 40, 15, 4, 1])):
        lv = 'Lv 12-17' if lab == 'Old Rod' else 'Lv 18-26' if lab == 'Good Rod' else 'the map\'s levels'
        y = row(y, lab + ', day', rods_d[rr], rates, lv)
        if rods_n[rr] != rods_d[rr]:
            y = row(y, lab + ', night', rods_n[rr], rates, lv)
    y += 16
    d.text((40, y), 'Weather and music outside (the caves keep Mt. Pyre\'s tune and no weather)', font=fh, fill=COLOURS['main'])
    y += 50
    for m, (w, s, why) in wild.OUTSIDE.items():
        d.text((60, y), m.replace('MtBatok_', '').replace('Face', ' Face'), font=fb, fill=white)
        d.text((330, y), '%s   %s' % (w, s), font=fb, fill=COLOURS['surf'])
        y = paragraph(d, 330, y + 32, why, f2, W - 400, grey) + 18
    y = paragraph(d, 40, y + 6, wild.OUTSIDE_OTHERS, f2, W - 80, (180, 186, 200)) + 30
    im = im.crop((0, 0, W, y))
    im.save(os.path.join(HERE, 'g19_5_water_weather.png'))


if __name__ == '__main__':
    main()
