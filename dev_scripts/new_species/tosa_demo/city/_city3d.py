"""Helpers for the city 3D designs (kept in this biome folder)."""
import os
import sys

from PIL import Image

REPO = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), *[".."] * 4))
sys.path.insert(0, os.path.join(REPO, ".claude/skills/gen3-pokemon-sprites/scripts"))


def report(d, out, head_parts=("head",)):
    """Print front height and head-height ratio (skull part rows / total rows); write a 4x zoom."""
    owner = d._front.geometry()[0]
    rows = [y for y in range(64) if any(owner[y])]
    hrows = [y for y in range(64) if any(o is not None and (o.clip or o.name) in head_parts for o in owner[y])]
    h = rows[-1] - rows[0] + 1
    hh = (hrows[-1] - hrows[0] + 1) if hrows else 0
    print("front height %d, head %d px, ratio %.2f" % (h, hh, hh / h))
    im = Image.open(os.path.join(out, "preview.png"))
    crop = im.crop((736, 8, 736 + 256 * 2 + 8, 8 + 256))
    zd = os.path.join(os.path.dirname(os.path.abspath(__file__)), "_review")
    os.makedirs(zd, exist_ok=True)
    crop.resize((crop.width * 2, crop.height * 2), Image.NEAREST).save(os.path.join(zd, os.path.basename(out) + ".png"))

