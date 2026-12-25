"""S13: three people who could take Lucy's place at the Battle Pike, for the owner to pick from (docs/orchid/sevii.md, "Still open" 1).

Each is a vanilla body (battle picture and walking sprite) recoloured into the Pike's Seviper colours: charcoal, gold and a little
purple. The pose, face and shading are vanilla. The one picked gets its own details drawn on top, as the Leaders did
(league_sprites.py). Writes mockups/pike_brain.png; nothing in graphics/ is touched.

    .venv/bin/python -B dev_scripts/sevii/pike_brain.py
"""
import os
from PIL import Image, ImageDraw

HERE = os.path.dirname(os.path.abspath(__file__))
G = os.path.join(HERE, '..', '..', 'graphics')
FRONT, OW = os.path.join(G, 'trainers/front_pics/'), os.path.join(G, 'object_events/pics/people/')

# palette index -> new colour, for the battle picture and for the walking sprite (which uses a shared NPC palette, so other indices)
LOOKS = [
    ('A', 'Cassia, Pike Mistress', 'hex_maniac',
     'A fortune-teller who deals the three curtains like cards. Soft-spoken, teasing, never says which one is lucky.',
     {5: '8b839c', 6: '5a526a', 7: '39314a', 8: '201829', 12: 'a47b20', 13: 'e6bd41'},
     {8: '7b738b', 9: '4a4a5a', 10: '20202c'}),
    ('B', 'Silas, Pike Keeper', 'gentleman',
     'A retired croupier. Polite, unhurried, and he has seen every kind of luck there is. A gold tie, a cane with a Seviper head.',
     {5: '8b8b94', 6: '62626a', 7: '41414a', 8: '202029', 12: 'e6bd41', 13: 'a47b20'},
     {8: '8b8b94', 9: '62626a', 10: '313139', 11: '5a5a62', 12: '39394a', 13: '181820'}),
    ('C', 'Vera, Pike Warden', 'expert_f',
     'An old Trainer who kneels by the door with a gold fan. Blunt and funny. "Lucky? Nobody\'s lucky in here, dear."',
     {6: '9c62a4', 7: '6a3973', 12: 'e6bd41', 13: 'b48320'},
     {8: 'b47bbd', 9: '7b4a8b', 10: '41204a'}),
]


def recolour(path, change):
    im = Image.open(path); p = im.getpalette()[:48] + [0] * 0
    for i, c in change.items(): p[3 * i:3 * i + 3] = [int(c[k:k + 2], 16) for k in (0, 2, 4)]
    im = im.copy(); im.putpalette(p + im.getpalette()[48:]); return im.convert('RGB')


def sheet():
    W = 3 * 320 + 16; o = Image.new('RGB', (W, 470), (40, 40, 48)); d = ImageDraw.Draw(o)
    for k, (tag, name, base, about, fc, oc) in enumerate(LOOKS):
        x = 16 + k * 320
        d.text((x, 10), f'{tag}  {name}', fill=(240, 230, 200))
        vf = Image.open(FRONT + base + '.png').convert('RGB').resize((96, 96), Image.NEAREST)
        f = recolour(FRONT + base + '.png', fc).resize((192, 192), Image.NEAREST)
        o.paste(f, (x, 30)); o.paste(vf, (x + 200, 30)); d.text((x + 200, 130), 'vanilla', fill=(150, 150, 160))
        w = recolour(OW + base + '.png', oc)
        for j in range(3): o.paste(w.crop((j * 16, 0, j * 16 + 16, 32)).resize((48, 96), Image.NEAREST), (x + j * 56, 236))
        words, line, y = about.split(), '', 344
        for wd in words:
            if len(line) + len(wd) > 46: d.text((x, y), line, fill=(220, 220, 225)); y += 14; line = ''
            line += wd + ' '
        d.text((x, y), line, fill=(220, 220, 225))
    out = os.path.join(HERE, 'mockups', 'pike_brain.png'); o.save(out); print(out)


if __name__ == '__main__':
    sheet()
