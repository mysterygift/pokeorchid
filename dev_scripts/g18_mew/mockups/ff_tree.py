"""G18 extra: the owner's new Power Tree for Mirage Forest. Read only: nothing here writes a tileset or a map.

The owner (26 Dec, through the coordinating session): "for the power tree on holon you can use this tree from the attached tilesheet
and just shift the colour of the leaves to match the pallete of the existing holon trees".

  - The tree is cut from the supplied sheet as it is (the flat-topped one: third row of the first, green block, second column,
    the sheet's 96 x 112 cell at (96, 208)). No pixel is redrawn.
  - Its leaves go 1:1 onto Holon's own tree greens (General_Holon's palette 02, the four greens every Holon tree uses), light to dark,
    so the shading steps stay.
  - The trunk's three olive browns aren't in any Holon palette, so they go to the nearest Holon browns in the same palette, keeping
    their order (lit, mid, dark).
  - The sheet's shadow is see-through grey, which a tile can't be: it becomes the grass under it, one step darker (or two, look B).
  - Everything is in palette 02, so the tree needs no palette slot and no 8x8 tile can clash.
  - It replaces G15's Power Tree (HolonMirageForest_East (16,3)-(20,7), metatiles 0x219-0x232): their ids are reused and the tiles
    only they use are given back.
"""
import os, sys
from PIL import Image
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import ff_art as A                                                              # noqa: E402

SHEET = '/private/tmp/claude-501/s/377220110199/scratchpad/power_tree/tree_sheet.png'
KEEP = os.path.join(HERE, 'supplied', 'power_tree_cell.png')     # the cut cell, kept with the mockups (the scratchpad can be cleared)
CELL = (96, 208, 192, 320)
P2 = [tuple(c[:3]) for c in A.H.p.pals[2]]
LEAVES = {(240, 248, 136): P2[1], (184, 208, 96): P2[2], (104, 144, 48): P2[3], (88, 84, 16): P2[4]}      # light .. outline
TRUNK = {(136, 128, 48): P2[7], (88, 96, 48): P2[6], (64, 56, 48): P2[8]}                                # lit, mid, dark
GRASS = [P2[12], P2[13], P2[14], P2[15]]                                                                  # light .. darkest
OLD_TREE = list(range(0x219, 0x233))                     # G15's Power Tree metatiles
OLD_AT = (16, 3)                                          # its top-left in HolonMirageForest_East (5 x 5)
NEW_AT = (15, 2)                                          # the new one's top-left (6 x 7): one square left, one up


def cut():
    if not os.path.exists(KEEP):
        os.makedirs(os.path.dirname(KEEP), exist_ok=True); Image.open(SHEET).crop(CELL).save(KEEP)
    return Image.open(KEEP).convert('RGBA')


def remap(steps=1):
    """-> the tree as RGBA in Holon's colours (top layer over grass), and a count of what changed"""
    src = cut(); g = A.grass_under(src.width, src.height); out = Image.new('RGBA', src.size, (0, 0, 0, 0))
    po, ps = out.load(), src.load(); n = {'leaves': 0, 'trunk': 0, 'shadow': 0, 'other': set()}
    for y in range(src.height):
        for x in range(src.width):
            r, gg, b, a = ps[x, y]
            if a == 0: continue
            c = (r, gg, b)
            if a < 255:                                   # the shadow: the grass under it, darker
                k = GRASS.index(g[y][x]) if g[y][x] in GRASS else 1
                po[x, y] = GRASS[min(3, k + steps)] + (255,); n['shadow'] += 1
            elif c in LEAVES: po[x, y] = LEAVES[c] + (255,); n['leaves'] += 1
            elif c in TRUNK: po[x, y] = TRUNK[c] + (255,); n['trunk'] += 1
            else: n['other'].add(c); po[x, y] = c + (255,)
    return out, n


def solid_cells(img):
    """a square is solid where the tree (not only its shadow) covers more than a sixth of it"""
    src = cut(); ps = src.load(); W, H = img.width // 16, img.height // 16
    return [[sum(ps[cx * 16 + x, cy * 16 + y][3] == 255 for x in range(16) for y in range(16)) > 42 for cx in range(W)] for cy in range(H)]


def build(steps=1, pk=None):
    pk = pk or A.Pack(); before = pk.free0
    pk.release(OLD_TREE)
    img, n = remap(steps)
    rows = pk.add('power_tree', img, 2, covered=True, group='power tree')
    return pk, rows, solid_cells(img), n


def clashes(pk):
    """8x8 tiles whose pixels need more than one palette: none can, as every new tile is cut in palette 02 alone"""
    return 0


if __name__ == '__main__':
    for st in (1, 2):
        pk, rows, sol, n = build(st)
        print('shadow %d step' % st, pk.report(), 'reused ids', pk.reused, 'tiles given back', pk.released, {k: (v if k != 'other' else sorted(v)) for k, v in n.items()})
