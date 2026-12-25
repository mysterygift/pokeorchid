"""Round 2 marks F ('Bone T, three streams') and G ('Two Waves') on the same
eight sprites, 1x and 4x, each sprite in its own palette.

    .venv/bin/python dev_scripts/team_torrent_logo/sprites2.py

Reuses sprites.py's 'clear' blocks (Aqua's mark removed) and drawing code.
Writes 05_on_sprites_round2.png and out/sprites/<key>_<sprite>.png.
At 4 px every mark is a T first: F's bone knobs and streams and G's sloping
waves only show as one-pixel hints in the bandana's own tones.
"""
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from PIL import Image, ImageDraw
import sprites
from sprites import OW_BANDANA, OW_COURTNEY, TP, OW_FRAMES, G, FLOOR, edited, rgb
from gbalogo import OUT

# --- overworld bandana (grunts, Matt): light 5, dark 6, white e, grey b ----
OW_BANDANA.update({
    'F1': (6, 14, ['eeee', '5ee5', '6ee6']),
    # V2: stem steps into grey where the bandana falls into shadow
    'F2': (6, 14, ['eeee', '5ee5', '6bb6']),
    'G1': (6, 14, ['eeee', '5ee5', '6ee6']),
    # V2: the waves' tips dim to grey (they slope away), the spike to grey
    'G2': (6, 14, ['beeb', '5ee5', '6bb6']),
})
# Courtney's hood: white on 9, light 8 above.
OW_COURTNEY.update({
    'F1': (6, 15, ['eeee', '.ee.']),
    'F2': (6, 15, ['eeee', '.ee.', '.88.']),
    'G1': (6, 15, ['eeee', '.ee.']),
    'G2': (6, 15, ['eeee', '.ee.', '.88.']),  # light tips vanished into the hood
})
# --- trainer pictures -------------------------------------------------------
TP['aqua_grunt_m'].update({
    'F1': (26, 10, ['eeee', '6ee6', '6ee6']),
    # bar one pixel longer each side in the light tone: the bone knobs
    'F2': (25, 10, ['5eeee5', '66ee66', '66ee66', '665566']),
    'G1': (25, 10, ['6eeee6', 'e6ee6e', '66ee66', '666e66']),
    'G2': (25, 9, ['665566', '6eeee6', '56ee65', '66ee66', '666566']),
})
TP['aqua_grunt_f'].update({
    'F1': (35, 7, ['eeee', '6ee7', '6ee7']),
    'F2': (34, 7, ['5eeee5', '66ee77', '66ee77', '776577']),
    'G1': (34, 7, ['6eeee7', 'e6ee7e', '66ee77', '777e77']),
    'G2': (34, 6, ['665567', '6eeee7', '56ee75', '66ee77', '777577']),
})
TP['aqua_admin_m'].update({
    'F1': (27, 4, ['eeee', '5ee5', '5ee5']),
    'F2': (26, 4, ['9eeee9', '55ee55', '55ee56', '555956']),
    'G1': (26, 4, ['5eeee6', 'e5ee5e', '55ee56', '555e56']),
    'G2': (26, 3, ['559955', '5eeee6', '95ee59', '55ee56', '555956']),
})
TP['courtney'].update({
    'F1': (35, 22, ['eeee', 'deed', 'deed']),
    'F2': (34, 22, ['ceeeec', 'ddeedd', 'ddeedd', 'dddcdd']),
    'G2': (34, 21, ['ddccdd', 'deeeed', 'cdeedc', 'ddeedd', 'dddcdd']),
    'G1': (34, 22, ['deeeed', 'edeede', 'ddeedd', 'dddedd']),
})

COLS = [('orig', 'Aqua (now)'), ('F1', 'F Bone T V1'), ('F2', 'F Bone T V2'),
        ('G1', 'G Two Waves V1'), ('G2', 'G Two Waves V2')]


def main():
    sprites.COLS = COLS
    os.makedirs(os.path.join(OUT, 'out', 'sprites'), exist_ok=True)
    sprites.main('05_on_sprites_round2.png')


if __name__ == '__main__':
    main()
