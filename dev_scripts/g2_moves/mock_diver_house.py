"""Phase G2: where the diver's house could stand on the Pokétopia Coast Road, between Pokétopia Gate and Corral City.
Mockups only: the houses are Corral City's own (gTileset_TosaPort), pasted onto the coast road as it is.

usage: <venv python> -B dev_scripts/g2_moves/mock_diver_house.py      writes dev_scripts/g2_moves/mockups/diver_house.png
"""
import os, sys
from PIL import Image, ImageDraw
ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
sys.path.insert(0, os.path.join(ROOT, 'dev_scripts', 'train_ui'))
import render_layout as R
OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'mockups')
import tempfile; TMP = tempfile.mkdtemp(); os.makedirs(OUT, exist_ok=True)
for lay, f in (('LAYOUT_POKETOPIA_COAST_ROAD', 'coast'), ('LAYOUT_CORRAL_CITY', 'corral')):
    R.render_layout(lay, f'{TMP}/{f}.png')
coast, corral = Image.open(f'{TMP}/coast.png'), Image.open(f'{TMP}/corral.png')
cell = lambda im, x, y, w, h: im.crop((x * 16, y * 16, (x + w) * 16, (y + h) * 16))
RED = cell(corral, 18, 10, 4, 4)        # the red-roofed cottage
GREY = cell(corral, 8, 2, 6, 4)         # the grey-roofed house
grass = cell(coast, 1, 35, 1, 1)


def option(house, x, y, clear=()):
    im = coast.copy()
    for cx, cy in clear: im.paste(grass, (cx * 16, cy * 16))
    im.paste(house, (x * 16, y * 16)); return im


A = option(RED, 6, 34)                                          # west, on the grass above the beach, near Pokétopia Gate
B = option(GREY, 29, 35, clear=[(x, y) for x in range(27, 36) for y in range(34, 39)])   # east, by the beach, near Corral City
K = 2; view = (0, 24, 40, 18)                                   # the coast road's south half
crop = lambda im: im.crop((view[0] * 16, view[1] * 16, (view[0] + view[2]) * 16, (view[1] + view[3]) * 16)).resize((view[2] * 16 * K, view[3] * 16 * K), Image.NEAREST)
a, b = crop(A), crop(B)
S = Image.new('RGB', (a.width, a.height * 2 + 3 * 40), (250, 250, 246)); d = ImageDraw.Draw(S)
d.text((12, 12), "A  Corral City's red-roofed cottage, west end of the coast road, door facing the beach", fill=(30, 30, 30)); S.paste(a, (0, 40))
d.text((12, a.height + 52), "B  Corral City's grey-roofed house, east end by the beach, in place of a few squares of grass", fill=(30, 30, 30)); S.paste(b, (0, a.height + 80))
S.save(os.path.join(OUT, 'diver_house.png')); print('ok', S.size)
