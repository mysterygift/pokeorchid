"""The intro's "Three days later": looking out of the Seagallop-20's front windows over its bow, the ferry bobbing,
Tosa growing on the horizon. Built with the map preview / battle background kit (dev_scripts/map_previews): the
perspective ray-caster (persp.Cam) for the deck, bulwarks and rail, scenes_v2.mountain for the island, cumulus clouds.

Two layers, as the game would have them:
  back   sky, sea and island (a BG that scrolls up and down for the bob; the island swaps through a few sizes)
  front  the bow, its rail and the window frame (a still BG over it)
Colours are the title scene's own (sky 160,200,224, sea 48,96,128, the island's teal, green and browns) and the
Seagallop sprite's white, grey and red.

usage: .venv/bin/python -B dev_scripts/new_intro/bow.py     writes out/bow_*.png and out/bow.gif"""
import math
import os
import sys
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..', '..'))
_other = sys.modules.pop('kit', None)                            # mock.py has the UI kit loaded under the same name
sys.path.insert(0, os.path.join(ROOT, 'dev_scripts', 'map_previews'))
import kit  # noqa: E402
kit.W, kit.H = 240, 160                                           # full screen, before the kit's modules copy W, H
import persp  # noqa: E402
import scenes_v2 as V2  # noqa: E402
from kit import noise  # noqa: E402
sys.path.pop(0)
if _other is not None:
    sys.modules['kit'] = _other

W, H = 240, 160
OUT = os.path.join(HERE, 'out')
HZ = 58                                                           # the horizon at rest
CAM = 2.6                                                         # eye above the deck
SEA = -1.1                                                        # the sea below the deck

BACK = dict(sky='a0c8e0', sk2='b8d8f0', cl0='a0c8e0', cl1='d8e8f8', cl2='f8f8f8',
            se0='285070', se1='306080', se2='4878a0', se3='a0c8e0',
            i0='283840', i1='304860', i2='306080', i3='487878', i4='60a078', ib='886830', it='d8a060', surf='f8f8f8')
# the Seagallop's own palette (graphics/seagallop/ferry_sprite.png), index by index
FRONT = dict(key='ff00ff', s1='eef6ff', s2='dee6ee', s3='bdcde6', s4='9ca4bd', s5='8b8b9c', s6='62627b', s7='39396a',
             s9='ac416a', sa='204a9c', sb='c59400', sc='f6d518', sd='deeeff', se='ffffff')


class Art(kit.Art):
    def __init__(self, pal):                                      # two BG layers' worth of colours, checked per layer
        self.pal = {k: tuple(int(v[i:i + 2], 16) for i in (0, 2, 4)) for k, v in pal.items()}
        self.b = [[next(iter(pal))] * W for _ in range(H)]


TITLE = os.path.join(HERE, 'ref', 'title_bg0.png')
_ISLE = []


def title_island():
    """The island cut from the title screen (sky, clouds and sea removed, its surf kept). It runs off the title's
    right edge, so its right flank is carried on down to the sea from its last columns."""
    if _ISLE:
        return _ISLE[0]
    t = Image.open(TITLE).convert('RGB')
    px = t.load()
    SKY, CLOUD, SEA_ = (160, 200, 224), (248, 248, 248), (48, 96, 128)
    hz = next(y for y in range(t.height) if px[5, y] == SEA_)
    X0, Y0, X1, Y1 = 54, 40, t.width, hz + 2
    out = set()                                                   # sky and clouds, flooded in from the edges
    todo = [(x, Y0) for x in range(X0, X1)] + [(X0, y) for y in range(Y0, hz)]
    while todo:
        x, y = todo.pop()
        if (x, y) in out or not (X0 <= x < X1 and Y0 <= y < hz) or px[x, y] not in (SKY, CLOUD):
            continue
        out.add((x, y))
        todo += [(x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)]
    tops = {x: next(y for y in range(Y0, hz + 1) if (x, y) not in out and y < hz and px[x, y] not in (SKY,)) for x in range(X1 - 8, X1)}
    ext = 10
    im = Image.new('RGBA', (X1 - X0 + ext, Y1 - Y0), (0, 0, 0, 0))
    q = im.load()
    for y in range(Y0, Y1):
        for x in range(X0, X1):
            c = px[x, y]
            if (x, y) in out or (y >= hz and c in (SEA_, SKY)):
                continue
            q[x - X0, y - Y0] = c + (255,)
    for k in range(ext):                                          # the flank, on down to the water
        sx = X1 - 8 + (k % 8)
        top = tops[X1 - 1] + (k + 1) * (hz - tops[X1 - 1]) / (ext + 1)
        for y in range(int(top), Y1):
            c = px[sx, y]
            if y >= hz and c in (SEA_, SKY):
                continue
            q[X1 - X0 + k, y - Y0] = c + (255,)
    _ISLE.append((im, hz - Y0))
    return _ISLE[0]


def island_at(scale):
    """The title island shrunk for distance and snapped back onto its own colours, as a pre-cut size would be."""
    im, foot = title_island()
    w, h = max(1, round(im.width * scale)), max(1, round(im.height * scale))
    small = im.resize((w, h), Image.BOX)
    cols = sorted({c for c in im.get_flattened_data() if c[3]})
    sp = small.load()
    for y in range(h):
        for x in range(w):
            r, g, b, al = sp[x, y]
            if al < 140:
                sp[x, y] = (0, 0, 0, 0)
                continue
            r, g, b = r * 255 // max(al, 1), g * 255 // max(al, 1), b * 255 // max(al, 1)
            sp[x, y] = min(cols, key=lambda c: (c[0] - r) ** 2 + (c[1] - g) ** 2 + (c[2] - b) ** 2)
    return small, round(foot * scale)


WD, GAP, GZ, TIP = 3.6, 1.75, 5.2, 13.5                            # the bow: half-width, gap, gap starts, prong tips
SPEED = .45                                                       # sea travelled per frame


def wake(x, z, t, dip):
    """The bow waves: a V of whitewater peeling out from each prong's tip and spreading towards us, crests
    running along it as the ferry moves, fuller each time the bow dips."""
    ax = abs(x)
    back_ = TIP - 1.0 - z                                          # how far behind the tips
    if back_ < 0:
        return None
    line = WD - .3 + back_ * .85                                  # the wave's crest line, opening outward
    wid = .40 + back_ * .14 + .6 * dip
    d = ax - line
    if d > wid * 1.6:
        return None
    along = back_ + t * SPEED * 1.2                               # crests run back along the wave
    n = noise(x * 1.4, (z + t * SPEED) * 1.1, 21)
    m = noise(x * 3.1, (z + t * SPEED) * 2.6, 22)
    crest = (along % 1.6) < 1.0
    if abs(d) < wid * .5:                                         # the breaking crest
        return 'surf' if (crest and m > .3) or m > .6 else 'se3'
    if d < 0:                                                     # churned water along the hull
        return 'surf' if m > .78 - .2 * dip else ('se3' if n > .45 else None)
    if d < wid and n + .2 * dip > .5:                             # spray thinning outward
        return 'se3' if m < .75 else 'surf'
    return None


def back(bob, cz, t=0, dip=0.0):
    a = Art(BACK)
    hz = HZ + bob
    for y in range(H):
        for x in range(W):
            a.set(x, y, 'sky' if y < hz - 22 else 'sk2')
    V2.cumulus(a, 46, hz - 30, 34, 12, ['cl0', 'cl1', 'cl2'], 4)
    V2.cumulus(a, 200, hz - 36, 26, 9, ['cl0', 'cl1', 'cl2'], 9)
    V2.cumulus(a, 128, hz - 48, 18, 6, ['cl1', 'cl2', 'cl2'], 2)
    c = persp.Cam(a, (0, CAM - SEA, 0), 0, 150, 120, hz)

    def sea(x, z, px):
        w = wake(x, z, t, dip)
        if w:
            return w
        z = z + t * SPEED                                         # the sea comes towards us
        u = noise(x / 3.0, z / 1.1, 7)
        if px > .5:
            return 'se3' if (int(x * 2) + int(z)) % 11 == 0 else 'se2'
        if u > .74 and (int(x * 3) % 3):
            return 'se3'
        return 'se2' if u > .48 else 'se1' if u > .22 else 'se0'
    c.ground(0, sea, 900)
    return a


def front(t=0, dip=0.0, foam=True):
    """The Seagallop's bow as the sprite draws it, seen from its cabin roof looking forward: two white prongs with a
    pale-blue rim and navy outline, the sea showing between them, the circle with two yellow bars on the deck, and
    the hull's grey, red and blue bands on the prongs' inner sides down to the water, where the bow cuts foam."""
    a = Art(FRONT)
    c = persp.Cam(a, (0, CAM, 0), 0, 150, 120, HZ)
    # WD, GAP, GZ, TIP at the top of the file                         # half-width, gap half-width, gap starts, prong tips

    def tip(ax):                                                  # the prongs' fronts: the outer corners cut back
        return TIP - max(0.0, ax - (WD - 1.1)) * .9 - max(0.0, (GAP + .35) - ax) * .6

    def on_deck(x, z):
        ax = abs(x)
        if ax > WD or z > tip(ax):
            return False
        return not (ax < GAP and z > GZ)

    def deck(x, z, px):
        if not on_deck(x, z):
            return None
        ax = abs(x)
        edge = min(WD - ax, tip(ax) - z, (ax - GAP) if z > GZ else 9, (GZ - z) if ax < GAP else 9)
        if edge < max(.07, px * 1.1):
            return 's7'
        if edge < .3:
            return 's3'
        r = math.hypot(x, (z - 4.1) * 1.0)                         # the circle and its two yellow bars
        if abs(r - .95) < max(.07, px):
            return 's7'
        if r < .9 and abs(abs(x) - .38) < max(.08, px):
            return 'sc' if abs(abs(x) - .42) < max(.05, px * .6) else 'sb'
        if (z % 1.4) < max(.04, px * .8) and r > 1.15:
            return 's2'
        return 'se' if ax < WD - .7 else 's1'
    c.ground(0, deck, 40)
    # the prongs' inner sides, down to the water: grey, a red band, the blue skirt (as the hull's side in the sprite)
    for side in (-1, 1):
        def inner(s_, t, px):
            h = t
            if h < .28:
                return 'sa'
            if h < .62:
                return 's9'
            if h > SEA * -1 - .12:
                return 's6'
            return 's4' if h < 1.15 else 's5'
        z1 = tip(GAP + .01)
        c.quad((side * GAP, SEA, GZ), (0, 0, z1 - GZ), (0, -SEA, 0), inner)
    # foam where the bow meets the water: between the prongs and round their tips
    def foam_paint(x, z, px):
        ax = abs(x)
        g = .7 + .5 * dip                                         # more spray as the bow dips
        near_gap = ax < GAP and GZ < z < tip(GAP) + .6 + .4 * dip and (GAP - ax < g or z - GZ < g + .2)
        near_tip = z > tip(ax) - .1 and z < tip(ax) + .7 + .5 * dip and ax < WD + .3 + .3 * dip
        if not (near_gap or near_tip):
            return None
        n = noise(x * 2.0, (z + t * SPEED) * 1.4, 5)
        return 'se' if n > .5 - .15 * dip else ('sd' if n > .32 - .1 * dip else None)
    if foam:
        c.ground(SEA + .01, foam_paint, 40)
    return a


def frame(bob, cz, t=0, dip=0.0):
    b = back(bob, cz, t, dip).image().convert('RGBA')
    isle, foot = island_at(.30 + .20 * (74 - cz) / 22)          # cz runs 74 -> 52 over the clip: the island grows
    b.alpha_composite(isle, (128 - isle.width // 2, HZ + bob + 1 - foot))
    f = front(t, dip).image().convert('RGBA')
    key = tuple(int(FRONT['key'][i:i + 2], 16) for i in (0, 2, 4))
    px = f.load()
    for y in range(H):
        for x in range(W):
            if px[x, y][:3] == key:
                px[x, y] = (0, 0, 0, 0)
    b.alpha_composite(f)
    return b


def main():
    os.makedirs(OUT, exist_ok=True)
    frames = []
    n = 48
    for i in range(n):
        ph = i / n * 2 * math.pi * 3                              # three bobs over the clip
        bob = round(2.5 * math.sin(ph))
        dip = max(0.0, math.sin(ph))                              # horizon low = bow down: the water heaps up
        cz = 74 - 22 * i / (n - 1)
        frames.append(frame(bob, cz, i, dip))
    for i in (0, n // 2, n - 1):
        frames[i].save(os.path.join(OUT, 'bow_%02d.png' % i))
    big = [f.convert('RGB').resize((W * 2, H * 2), Image.NEAREST) for f in frames]
    fade = []
    for k in range(1, 7):
        fade.append(Image.blend(big[-1], Image.new('RGB', big[-1].size), k / 6))
    import arrive                                                 # fade in at Tosa Port, hop off onto the dock
    tail = arrive.scene()
    seq = big + fade + [im.convert('RGB').resize((W * 2, H * 2), Image.NEAREST) for im, _ in tail]
    seq[0].save(os.path.join(OUT, 'bow.gif'), save_all=True, append_images=seq[1:],
                duration=[100] * n + [100] * 6 + [ms for _, ms in tail], loop=0)


if __name__ == '__main__':
    main()
