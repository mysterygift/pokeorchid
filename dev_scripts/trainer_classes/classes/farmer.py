"""FARMER: the owner's pick from farmers/ (V3, 2026-12-16). Farmer B is the man, farmer A the woman.

Run from dev_scripts/trainer_classes/:  python classes/farmer.py   (then install.py farmer_m farmer_f)

Copies farmers/out/farmer_*_v3_*.png (drawn by farmers/v3.py) to out/, and writes the overworld palette the two share.
"""
import os
import shutil
import sys

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.dirname(HERE))
from kit import OUT, rgb555  # noqa: E402

SRC = os.path.join(HERE, '..', 'farmers', 'out')
pals = []
for sid, letter in (('farmer_m', 'b'), ('farmer_f', 'a')):
    for kind in ('front', 'ow'):
        shutil.copyfile(os.path.join(SRC, f'farmer_{letter}_v3_{kind}.png'), os.path.join(OUT, f'{sid}_{kind}.png'))
    flat = Image.open(os.path.join(OUT, sid + '_ow.png')).getpalette()
    pals.append([rgb555(tuple(flat[i * 3:i * 3 + 3])) for i in range(16)])
assert pals[0] == pals[1], 'the two overworld sheets must share one palette'
with open(os.path.join(OUT, 'npc_farmer.pal'), 'w', newline='') as f:
    f.write('JASC-PAL\r\n0100\r\n16\r\n' + ''.join('%d %d %d\r\n' % c for c in pals[0]))
print('farmer_m, farmer_f and npc_farmer.pal -> out/')
