"""Three first looks for the Head Gardener, who leads the Battle Garden and the Tosa Reserve's Rangers. She came from Almia, where she
worked with Professor Hastings, to run the reserve. Each is a vanilla body recoloured, like the Pike Brain's looks
(dev_scripts/sevii/pike_brain.py); the one picked gets its own details drawn on top. Writes mockups/head_gardener.png.

    .venv/bin/python -B dev_scripts/battle_garden/head_gardener.py
"""
import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'sevii'))
from PIL import Image, ImageDraw
from pike_brain import FRONT, OW, recolour

HERE = os.path.dirname(os.path.abspath(__file__))
LOOKS = [
    ('A', 'Reserve green', 'pokemon_ranger_f',
     'The Ranger uniform in the Reserve\'s own colours: a forest-green jacket and cap, khaki shorts. She looks like the Rangers you\'ve met at the gates, only in charge.',
     {11: '94cd62', 12: '5a9c41', 13: '2f5f2c', 6: 'b4a47b', 7: '837350', 8: '4f4630'},
     {8: '73b44a', 9: '3f7b31', 10: '1f4218', 6: '8b7b4a', 7: '4a3f20'}),
    ('B', 'Almia veteran', 'pokemon_ranger_f_frlg',
     'She still wears the red jacket she had in Almia, with navy shorts and a Capture Styler on her wrist. The one the other Rangers all go to.',
     {6: '6a7bb4', 7: '41528b', 8: '202c52'},
     {11: '7b8bc5', 12: '4a5a94', 13: '202c5a'}),
    ('C', 'Scout leader', 'picnicker',
     'A neat khaki uniform with an orchid-pink neckerchief and a field cap, like the leader of a nature club. Friendly, brisk, always pointing at something.',
     {5: 'd5cd94', 6: 'a49c62', 9: '4a3121', 10: 'a4734a', 11: '6a4a31', 12: 'de73b4', 13: 'a4417b'},
     {5: 'd5cd94', 6: 'a49c62', 7: '5a5a31', 11: 'a4734a', 12: '6a4a31', 13: '3f2a1c'}),
]


def sheet():
    W = 3 * 320 + 16; o = Image.new('RGB', (W, 470), (40, 48, 40)); d = ImageDraw.Draw(o)
    for k, (tag, name, base, about, fc, oc) in enumerate(LOOKS):
        x = 16 + k * 320
        d.text((x, 10), f'{tag}  {name}', fill=(230, 240, 200))
        vf = Image.open(FRONT + base + '.png').convert('RGB').resize((96, 96), Image.NEAREST)
        o.paste(recolour(FRONT + base + '.png', fc).resize((192, 192), Image.NEAREST), (x, 30))
        o.paste(vf, (x + 200, 30)); d.text((x + 200, 130), 'vanilla', fill=(150, 160, 150))
        w = recolour(OW + base.replace('_frlg', '') + '.png', oc)   # FireRed's Ranger walks with Emerald's sprite
        for j in range(3): o.paste(w.crop((j * 16, 0, j * 16 + 16, 32)).resize((48, 96), Image.NEAREST), (x + j * 56, 236))
        words, line, y = about.split(), '', 344
        for wd in words:
            if len(line) + len(wd) > 46: d.text((x, y), line, fill=(220, 225, 220)); y += 14; line = ''
            line += wd + ' '
        d.text((x, y), line, fill=(220, 225, 220))
    out = os.path.join(HERE, 'mockups', 'head_gardener.png'); o.save(out); print(out)


if __name__ == '__main__':
    sheet()
