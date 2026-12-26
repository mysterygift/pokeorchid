"""Review sheet for the Holon overworld mockups: each card beside its 9 frames (+ right) at 5x,
a 1x/2x line-up, and one walk GIF of all four.  Card pictures are passed on the command line."""
import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(__file__), '..'))
from kit import Pic
from PIL import Image, ImageDraw

HERE = os.path.dirname(os.path.abspath(__file__))
OUT = os.path.join(HERE, 'out')
NAMES = ['holon_farmer', 'holon_mentor', 'holon_fieldworker', 'holon_adventurer']
LABELS = ['Holon Farmer  (base: Mart Employee)', 'Holon Mentor  (base: Old Man 2)',
          'Holon Fieldworker  (base: Ranger F)', 'Holon Adventurer  (base: Ranger M)']
BG = (232, 232, 232)
S, CH = 5, 200
cards = sys.argv[1:5]


def frames(name):
    p = Pic.from_png(os.path.join(OUT, name + '.png'))
    fr = [p.frame(i).render(1, BG) for i in range(9)]
    fr.append(fr[2].transpose(Image.FLIP_LEFT_RIGHT))
    return fr


W = 160 + 20 + 10 * (16 * S + 6) + 20
H = 40 + 4 * (CH + 20) + 150
img = Image.new('RGB', (W, H), (250, 250, 250))
d = ImageDraw.Draw(img)
d.text((20, 12), 'Holon overworld people, V1 mockups (one shared palette, npc_holon).  Frames: down, up, left, walk down x2, walk up x2, walk left x2, right', fill=(0, 0, 0))
for r, n in enumerate(NAMES):
    y = 40 + r * (CH + 20)
    if cards and os.path.exists(cards[r]):
        c = Image.open(cards[r]).convert('RGB')
        c.thumbnail((160, CH))
        img.paste(c, (20, y))
    d.text((200, y + 8), LABELS[r], fill=(0, 0, 0))
    for i, f in enumerate(frames(n)):
        img.paste(f.resize((16 * S, 32 * S), Image.NEAREST), (200 + i * (16 * S + 6), y + 30))
# line-up at 2x and 4x on grass
y = 40 + 4 * (CH + 20)
d.text((20, y), 'Standing on grass at 2x and 4x:', fill=(0, 0, 0))
grass = (123, 189, 98)
for k, sc in enumerate((1, 2)):
    strip = Image.new('RGBA', (4 * 24, 32), grass + (255,))
    for i, n in enumerate(NAMES):
        p = Pic.from_png(os.path.join(OUT, n + '.png'))
        strip.alpha_composite(p.frame(0).render(1, None).convert('RGBA'), (i * 24 + 4, 0))
    img.paste(strip.resize((strip.width * sc * 2, 64 * sc), Image.NEAREST).convert('RGB'), (20 + k * 230, y + 20))
img.save(os.path.join(OUT, 'holon_ow_v1_review.png'))

# one GIF, all four walking: stand, A, stand, B in each direction
seqs = [(0, 3, 0, 4), (1, 5, 1, 6), (2, 7, 2, 8)]
pics = [Pic.from_png(os.path.join(OUT, n + '.png')) for n in NAMES]
gif = []
for step in range(12):
    view, k = divmod(step, 4)
    view %= 3
    fr = Image.new('RGB', (4 * 22 + 4, 36), BG)
    for i, p in enumerate(pics):
        t = p.frame(seqs[view][k]).render(1, BG).convert('RGB')
        fr.paste(t, (4 + i * 22, 2))
    gif.append(fr.resize((fr.width * 5, fr.height * 5), Image.NEAREST))
gif[0].save(os.path.join(OUT, 'holon_ow_v1_walk.gif'), save_all=True, append_images=gif[1:], duration=180, loop=0)
