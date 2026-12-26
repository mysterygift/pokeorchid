"""Zoomed before/after of a Holon sheet: vanilla base on top, the repaint under it."""
import sys, os
sys.path.insert(0, os.path.join(os.path.dirname(__file__), '..'))
from kit import load_ow, Pic
from PIL import Image
base, new, out = sys.argv[1], sys.argv[2], sys.argv[3]
S = int(sys.argv[4]) if len(sys.argv) > 4 else 10
a = load_ow(base).render(1, (232, 232, 232))
b = Pic.from_png(new).render(1, (232, 232, 232))
img = Image.new('RGBA', (144, 66), (180, 180, 180, 255))
img.paste(a, (0, 0)); img.paste(b, (0, 34))
img.resize((144 * S, 66 * S), Image.NEAREST).save(out)
