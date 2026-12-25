"""Round 2: B_TRANSITION_AQUA with marks F and G (see transition.py for how
the frames follow src/battle_transition.c). The grunt on the map wears the
same mark.

    .venv/bin/python dev_scripts/team_torrent_logo/transition2.py

Writes 06_transition_f.gif, 06_transition_g.gif and 06_transition_strip.png.
"""
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from PIL import Image, ImageDraw
import sprites2  # adds the F/G sprite marks
from gbalogo import OUT
from shapes import to_indices
from concepts2 import CONCEPTS2
from transition import frames


def main(step=3):
    seqs = {}
    for key, _, fn in CONCEPTS2:
        if key not in 'FG':
            continue
        g = to_indices(fn(2).coverage(), 2)
        seq = list(frames(g, key + '2'))
        shots = [im for n, (_, im) in enumerate(seq) if n % step == 0]
        name = '06_transition_%s.gif' % key.lower()
        shots[0].save(os.path.join(OUT, name), save_all=True, append_images=shots[1:],
                      duration=step * 1000 // 60, loop=0)
        print(name, len(seq), 'game frames')
        seqs[key] = seq
    picks = [(k, p) for k in 'FG' for p in (36, 56, 66, 90, 130, 170)]
    cols, w, h = 6, 240 * 2, 160 * 2
    strip = Image.new('RGB', (cols * (w + 8) + 8, 2 * (h + 24) + 8), (24, 28, 36))
    d = ImageDraw.Draw(strip)
    for n, (k, p) in enumerate(picks):
        state, im = seqs[k][p]
        x, y = 8 + (n % cols) * (w + 8), 8 + (n // cols) * (h + 24)
        d.text((x, y), '%s  frame %d (%s)' % (k, p - 20, state), fill=(255, 255, 255))
        strip.paste(im.resize((w, h), Image.NEAREST), (x, y + 14))
    strip.save(os.path.join(OUT, '06_transition_strip.png'))


if __name__ == '__main__':
    main()
