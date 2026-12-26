"""G18 (Mew in the Faraway Forest): the mockup sheets. Installs nothing.

  g18_1_map.png      the Faraway Forest, whole at 1x, and 3x close-ups with the player
  g18_2_way_in.png   where it joins Mirage Forest: the Hidden Grotto between two trees (V1, V2), the A-press and YES / NO, the feature's design
  g18_3_scene.png    the scene as a storyboard: the gathering, Mew's look, the change, the scatter, the tell, a wrong pick, the real one
  g18_4_art.png      the one new piece, rock slabs, V1 and V2 (the tree fern is dropped: the owner wants Holon's own trees)
  g18_5_notes.png    the proposals for the owner, the cost, the cells it changes in Mirage Forest, the questions
  g18_6_power_tree.png  the owner's new Power Tree (cut from their sheet, leaves onto Holon's tree greens) next to today's

usage: .venv/bin/python -B dev_scripts/g18_mew/mockups/make.py
"""
import os, sys
from PIL import Image, ImageDraw
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import ff_art as A                                                               # noqa: E402
import ff_map as F                                                              # noqa: E402
import kit as K                                                                 # noqa: E402
import hr                                                                       # noqa: E402
import ff_tree as T                                                             # noqa: E402

OUT = HERE
MEW_AS = 'treecko_d'                         # whom Mew copies in the storyboard
SEED_A = next(k for k in range(200) if F.shuffle(k, MEW_AS)[0][MEW_AS] == F.SPOTS[3])   # first scatter: Mew's copy in glade 3
SEED_B = 12                                  # the scatter after a wrong pick (the game picks its own each time)


# ---------------------------------------------------------------- drawing helpers
def player(face='up'):
    return K.pic('people/brendan/walking', {'down': 0, 'up': 1, 'left': 2}[face]) if face != 'right' else \
        K.pic('people/brendan/walking', 2).transpose(Image.FLIP_LEFT_RIGHT)


def mon(k, face='down'):
    f = {'down': 0, 'up': 2, 'left': 4}.get(face, 4)
    im = F.mon(k, f)
    return im.transpose(Image.FLIP_LEFT_RIGHT) if face == 'right' else im


def flash(im, fill=(248, 248, 248), edge=(240, 168, 192)):
    """a sprite as a white shape with a pink rim: the moment Mew changes"""
    a = im.split()[3]; o = Image.new('RGBA', im.size, (0, 0, 0, 0)); p = o.load(); q = a.load()
    for y in range(im.height):
        for x in range(im.width):
            if q[x, y]:
                rim = any(not (0 <= x + i < im.width and 0 <= y + j < im.height) or not q[x + i, y + j] for i, j in ((1, 0), (-1, 0), (0, 1), (0, -1)))
                p[x, y] = (edge if rim else fill) + (255,)
    return o


def emote(name='exclamation'):
    b = Image.open(os.path.join(A.ROOT, 'graphics', 'field_effects', 'pics', 'emotion_%s.png' % name))
    z = Image.new('L', b.size); z.putdata([255 if v else 0 for v in b.get_flattened_data()]); a = b.convert('RGBA'); a.putalpha(z)
    return a


def sparkle(d, x, y, s, col=(255, 255, 255)):
    for k in range(-2 * s, 2 * s + 1, s): d.rectangle((x + k, y, x + k + s - 1, y + s - 1), fill=col); d.rectangle((x, y + k, x + s - 1, y + k + s - 1), fill=col)


def scene(ids, pair, people):
    """the whole map at 1x with people [(x, y, picture)], sorted so nearer ones overlap farther ones"""
    im, _, _ = hr.render(cells=[v for r in ids for v in r], w=len(ids[0]), pair=pair, objects=False, extra=[(y, x, s) for x, y, s in people])
    return im


def view(im, cx, cy, w=15, h=10):
    """a GBA screen's worth (15 x 10 squares) round (cx, cy), kept inside the map -> picture, its top-left square"""
    W, H = im.width // 16, im.height // 16
    x0 = min(max(cx - w // 2, 0), W - w); y0 = min(max(cy - h // 2, 0), H - h)
    return im.crop((x0 * 16, y0 * 16, (x0 + w) * 16, (y0 + h) * 16)), (x0, y0)


def textbox(im, lines, s):
    d = ImageDraw.Draw(im); f = K.font(11 * s, True); h = (10 + 15 * len(lines)) * s
    x0, y0, x1, y1 = 4 * s, im.height - h - 4 * s, im.width - 4 * s, im.height - 4 * s
    d.rounded_rectangle((x0, y0, x1, y1), 4 * s, fill=(248, 248, 248), outline=(56, 72, 96), width=2 * s)
    for i, t in enumerate(lines): d.text((x0 + 8 * s, y0 + 5 * s + i * 15 * s), t, font=f, fill=(56, 56, 64))
    return im


def tags(im, pins, s, r=8):
    return K.marks(im, [(x, y, l, c) for x, y, l, c in pins], s, r)


SPOT_COL, MEW_COL, EXIT_COL = (255, 214, 64), (255, 150, 210), (160, 255, 160)


def placed(seed, mew=None):
    where, mew = F.shuffle(seed, mew)
    return [(x, y, mon(k)) for k, (x, y) in where.items()], where, mew


# ---------------------------------------------------------------- 1. the map
def sheet_map():
    ids, col, pk = F.layout()
    gathered = [(x, y, mon(k)) for k, (x, y) in F.GATHER.items()]
    whole = scene(ids, pk.pair, gathered + [(F.ARRIVE[0], F.ARRIVE[1], player('up'))])
    ppl, where, mew = placed(SEED_A, MEW_AS)
    scattered = scene(ids, pk.pair, ppl + [(F.ARRIVE[0], F.ARRIVE[1], player('up'))])
    t = K.scale(scattered, 1)
    tags(t, [(x, y + 1, str(k), SPOT_COL) for k, (x, y) in F.SPOTS.items()] + [(23, 39, 'E', EXIT_COL)], 1, r=7)
    S = K.Sheet('G18  The Faraway Forest: the map', 'A new map deep in Mirage Forest, 44 x 40, on Mirage Forest\'s own tilesets (gTileset_General_Holon + '
                'gTileset_Holon). Mockup only: nothing is installed.', width=1800)
    S.row([K.frame(whole, '1x: the gathering, as you first walk in'), K.frame(t, '1x: after one scatter (1-9 the glades, E the way out)')],
          ['Dense Holon trees, glades joined in loops, boulders, Mirage Forest\'s dead trees, and ground studded with flat rock (the one '
           'new piece). No wild Pokémon here: the tall grass is only scenery.',
           'The seven stand in seven of the nine glades; the game picks the glades and which of the seven is Mew. Every one of the 36 '
           'ways of placing them leaves all of them reachable and the way out open (ff_map.py check).'])
    big = K.scale(whole, 3); d = ImageDraw.Draw(big)
    g, _ = view(K.scale(whole, 1), 22, 29); c1 = K.scale(g, 3)
    sc = K.scale(scattered, 1)
    g2, o2 = view(sc, 10, 6); c2 = K.scale(g2, 3)
    g3, o3 = view(sc, 38, 24); c3 = K.scale(g3, 3)
    S.row([K.frame(c1, '3x: the gathering clearing'), K.frame(c2, '3x: the north-west glade (3) and its dead trees')],
          ['Mew sits in front of the big rock, facing the way in, with the forest\'s seven round it.',
           'One of the scattered seven waits in a glade among slabs, boulders and Holon\'s dead trees.'])
    ent = scene(ids, pk.pair, ppl + [(22, 37, player('up'))]); g4, _ = view(ent, 22, 34)
    S.row([K.frame(c3, '3x: the east glade (6)'), K.frame(K.scale(g4, 3), '3x: the way in and out, at the bottom')],
          ['The east glade, with tall grass at its edge and single Holon trees standing in it.',
           'You arrive on (22,38) facing north. Walking south off (22,39) or (23,39) takes you back to Mirage Forest.'])
    S.save(os.path.join(OUT, 'g18_1_map.png'))


# ---------------------------------------------------------------- 2. the way in
NE = 'HolonMirageForest_East'
GAP = [(22, 0), (23, 0)]


def ne_cells(look):
    d, w, h, cells = hr.load(NE); cells = list(cells)
    if look == 'A':
        for x, y in GAP: cells[y * w + x] = 0x001 | (0 << 10) | (3 << 12)
    return d, w, h, cells


def with_border(cells, w, h, rows=2):
    """the map with `rows` of its border (C6 C7 / C7 C6) drawn above it, as the game shows past the top edge"""
    raw = open(os.path.join(A.ROOT, 'data', 'layouts', NE, 'border.bin'), 'rb').read()
    import struct
    b = struct.unpack('<4H', raw)
    top = [b[(y & 1) * 2 + (x & 1)] for y in range(rows) for x in range(w)]
    return top + cells


def yesno(im, s, pick=0):
    """the YES / NO box over the right of the message box"""
    d = ImageDraw.Draw(im); f = K.font(11 * s, True); w, h = 52 * s, 40 * s
    x1, y1 = im.width - 4 * s, im.height - 50 * s; x0, y0 = x1 - w, y1 - h
    d.rounded_rectangle((x0, y0, x1, y1), 4 * s, fill=(248, 248, 248), outline=(56, 72, 96), width=2 * s)
    for i, t in enumerate(('YES', 'NO')):
        d.text((x0 + 18 * s, y0 + 6 * s + i * 15 * s), t, font=f, fill=(56, 56, 64))
    tx, ty = x0 + 7 * s, y0 + 9 * s + pick * 15 * s
    d.polygon([(tx, ty), (tx, ty + 7 * s), (tx + 5 * s, ty + 3.5 * s)], fill=(56, 56, 64))
    return im


def sheet_way_in():
    import ff_grotto as Gr
    d, w, h, cells = hr.load(NE)
    objs = [(o['x'], o['y'], K.sprite('ball') if 'ITEM_BALL' in o['graphics_id'] else hr.sprite(o['graphics_id'])) for o in d['object_events']]
    objs = [o for o in objs if o[2] is not None]
    whole, _, _ = hr.render(cells=cells, w=w, objects=False, extra=[(y, x, s_) for x, y, s_ in objs])
    t = whole.copy()
    K.outline(t, (22, 0, 23, 0), 1, col=(255, 90, 200), width=2)
    K.arrow(t, [(17, 23), (17, 12), (22, 11), (22, 1)], 1, col=(120, 170, 255), width=2)
    tags(t, [(22, 2, 'F', MEW_COL), (18, 5, 'P', SPOT_COL), (17, 24, 'R', (120, 170, 255))], 1, r=7)
    S = K.Sheet('G18  The way in: a Hidden Grotto between two trees', 'HolonMirageForest_East (the forest\'s north-east map, G15, on dev at '
                '85623e36a7), at G15\'s spot behind the Power Tree: the seam between the trees at (22,0) and (23,0).', width=2000)
    S.pic(K.frame(t, '1x: HolonMirageForest_East. F the grotto, P the Power Tree, R the gully you Surf up in rain'),
          'The Power Tree\'s clearing is the forest\'s most hidden place: you reach it only in rain, by Surfing up the flooded gully (G15\'s '
          'weather paths), and its ledges take you back down in any weather.')

    def look(v, me, text=None, pick=None, tree=True):
        cc = list(cells)
        if v:
            pk, ids, _ = Gr.build(v); pair = pk.pair
            for (x, y), m in ids.items(): cc[y * w + x] = m | (cells[y * w + x] & ~1023)
        else: pair = hr.holon_pair()
        im, _, _ = hr.render(cells=with_border(cc, w, h), w=w, pair=pair, objects=False, extra=[(y + 2, x, s_) for x, y, s_ in objs + me])
        return im
    me = [(22, 1, player('up'))]; aside = [(22, 4, player('up'))]                  # aside: out of the way, so the seam shows
    reg = (16 * 16, 0, 28 * 16, 9 * 16)                                          # x 16-27, the border's two rows and map rows 0-6
    shots = [K.scale(look(v, aside).crop(reg), 3) for v in (0, 1, 2)]
    zo = []
    for v in (0, 1, 2):
        im = Gr.pair_image() if v == 0 else Gr.seam(v); zo.append(K.scale(im, 6))
    S.row([K.frame(shots[0], 'today, 3x'), K.frame(shots[1], 'V1: slightly darker between the two trees, 3x (picked)'),
           K.frame(shots[2], 'V2: the shading pass, 3x')],
          ['The two trees as they are. The seam is the line between (22,0) and (23,0).',
           'The trees\' own colours one step darker, 4 px either side of the seam, from under the canopy down. 2 new tiles (flips merged), '
           '2 metatiles.',
           'Darkest in the middle (two steps), fading out over 5 px, with a faint wedge of shade on the grass in front, as if a path ran back '
           'under the canopy. 4 new tiles, 4 metatiles. Both stay subtle: a hint, not a door.'], gap=24)
    S.row([K.frame(z, lab) for z, lab in zip(zo, ('today, 6x', 'V1, 6x', 'V2, 6x'))], gap=24)
    # the interaction, on V1 (picked), at 2x
    s2 = 2; reg2 = (15 * 16, 0, 30 * 16, 12 * 16)
    f1 = textbox(K.scale(look(1, me).crop(reg2), s2), ["There's a pathway between the two", 'trees...should you press through it?'], s2)
    f2 = yesno(textbox(K.scale(look(1, me).crop(reg2), s2), ["There's a pathway between the two", 'trees...should you press through it?'], s2), s2)
    ids, col, pk = F.layout(); arr = scene(ids, pk.pair, [(x, y, mon(k)) for k, (x, y) in F.GATHER.items()] + [(F.ARRIVE[0], F.ARRIVE[1], player('up'))])
    f3, _ = view(arr, 22, 34, 15, 12); f3 = K.scale(f3, s2)
    S.row([K.frame(f1), K.frame(f2), K.frame(f3)],
          ['1. Facing the seam from (22,1) or (23,1), press A. The owner\'s line comes up.',
           '2. YES / NO. NO (or B) closes it and nothing happens.',
           '3. YES: the screen fades and you arrive in the Faraway Forest at (22,38), facing north. Its way back is a plain arrow warp off the '
           'bottom edge, so leaving is always one step.'], gap=24)
    S.cols([
        ('Hidden Grottos (proposed design)',
         'One shared script and one table, so a new grotto is a table row and a metatile, nothing else. A new metatile behaviour, '
         'MB_HIDDEN_GROTTO, goes on the darker squares; pressing A while facing one runs EventScript_HiddenGrotto from '
         'GetInteractedMetatileScript (as PCs and bookshelves already do). A special finds the row for this map and square, shows the '
         'row\'s text (default: the owner\'s line), asks YES / NO, and on YES warps to the row\'s map and square with a fade.'),
        ('A row of the table',
         '{ map, x, y (the two squares, or a span), the map you arrive on, where you stand and face, the flag that must be set first '
         '(0 for none), the text (NULL for the default) }. The Faraway Forest is the first row: MAP_HOLON_MIRAGE_FOREST_EAST, (22,0) and '
         '(23,0), to MAP_HOLON_FARAWAY_FOREST (22,38) facing north. Before its flag is set, A at the seam does nothing, as at any tree.'),
        ('Changes to Mirage Forest',
         'HolonMirageForest_East only, at the build stage: (22,0) 0x016 and (23,0) 0x017 become the two grotto feet (collision 1 kept: '
         'they stay trees); the grass in front is untouched. No warp events, no new people. The '
         'researcher at (20,10) may get the one nudge.'),
        ('Cost',
         'V1 (the owner\'s pick): 2 tiles and 2 metatiles in gTileset_Holon, about 0.1 KB. The feature: one behaviour id, a small special and table (about '
         '0.4 KB), one script and its text (about 0.2 KB). It replaces the arrow-warp gap of the first round, so the two arrow-warp grass '
         'metatiles become one (the forest\'s way out).'),
    ], 15)
    S.save(os.path.join(OUT, 'g18_2_way_in.png'))


# ---------------------------------------------------------------- 3. the scene
def sheet_scene():
    ids, col, pk = F.layout(); s = 2
    G = dict(F.GATHER); P0 = (22, 33)
    ppl_g = lambda extra=(), skip=(): [(x, y, mon(k, 'down')) for k, (x, y) in G.items() if k not in skip] + list(extra)   # noqa: E731

    def frame(people, cx, cy, draw=None, text=None):
        im = scene(ids, pk.pair, people); v, (x0, y0) = view(im, cx, cy); v = K.scale(v, s)
        if draw: draw(v, x0, y0)
        if text: textbox(v, text, s)
        return v

    def at(x0, y0, x, y): return ((x - x0) * 16 + 8) * s, ((y - y0) * 16 + 8) * s
    frames, caps = [], []
    # 1 the gathering
    frames.append(frame(ppl_g([(P0[0], P0[1], player('up'))]), 22, 29))
    caps.append('1. You walk into the clearing. Mew sits in front of the big rock among seven of the forest\'s Pokémon.')

    # 2 Mew looks at you
    def d2(v, x0, y0):
        x, y = at(x0, y0, *G['mew']); v.alpha_composite(K.scale(emote(), s), (x - 8 * s, y - 40 * s))
    frames.append(frame(ppl_g([(P0[0], P0[1], player('up'))]), 22, 29, d2))
    caps.append('2. Mew looks straight at you (the ! over it), and everything goes quiet.')

    # 3 the change: Mew turns into Treecko δ; the real Treecko δ slips off into the trees
    mew_as = MEW_AS
    def d3(v, x0, y0):
        dr = ImageDraw.Draw(v); x, y = at(x0, y0, *G['mew'])
        for dx, dy in ((-14, -26), (13, -20), (-10, 2), (12, 4)): sparkle(dr, x + dx * s, y + dy * s, s)
        ax, ay = at(x0, y0, *G[mew_as]); bx, by = at(x0, y0, 16, 30)
        dr.line((ax, ay, bx, by), fill=(255, 214, 64), width=3 * s)
    people = ppl_g([(P0[0], P0[1], player('up')), (G['mew'][0], G['mew'][1], flash(mon(mew_as)))], skip=('mew',))
    frames.append(frame(people, 22, 29, d3))
    caps.append('3. In a flash Mew becomes one of them (here a Treecko δ). The real Treecko δ darts off into the trees, so there are '
                'still seven, all different, and one of them is Mew.')

    # 4 the scatter
    where, mew = F.shuffle(SEED_A, MEW_AS)
    def d4(v, x0, y0):
        dr = ImageDraw.Draw(v)
        for k, (x, y) in G.items():
            if k == 'mew': k2 = mew_as
            elif k == mew_as: continue
            else: k2 = k
            tx, ty = where.get(k2, (x, y)); ax, ay = at(x0, y0, x, y); bx, by = at(x0, y0, tx, ty)
            L = max(1, ((bx - ax) ** 2 + (by - ay) ** 2) ** .5); ex, ey = ax + (bx - ax) / L * 60 * s, ay + (by - ay) / L * 60 * s
            dr.line((ax, ay, ex, ey), fill=(255, 214, 64), width=3 * s)
            import math
            a = math.atan2(ey - ay, ex - ax); Lh = 7 * s
            dr.polygon([(ex, ey), (ex - Lh * math.cos(a - .5), ey - Lh * math.sin(a - .5)), (ex - Lh * math.cos(a + .5), ey - Lh * math.sin(a + .5))], fill=(255, 214, 64))
    people = [(x, y, mon(k)) for k, (x, y) in G.items() if k not in ('mew', mew_as)] + [(G['mew'][0], G['mew'][1], mon(mew_as)), (P0[0], P0[1], player('up'))]
    frames.append(frame(people, 22, 29, d4))
    caps.append('4. They all scatter, each into a different glade. The clearing is left empty, and the search begins.')

    # 5 the tell: the real Mew's copy can't keep still
    ppl, where, mew = placed(SEED_A, MEW_AS); mx, my = where[mew]
    def d5(v, x0, y0):
        dr = ImageDraw.Draw(v); x, y = at(x0, y0, mx, my)
        for k in range(3): dr.line((x + 6 * s, y - 6 * s + k * 5 * s, x + 12 * s, y - 6 * s + k * 5 * s), fill=(255, 255, 255), width=s)
    ghost = mon(mew).copy(); ghost.putalpha(ghost.split()[3].point(lambda v: v // 3))
    frames.append(frame(ppl + [(mx + 1, my, ghost), (mx, my + 3, player('up'))], mx, my + 1, d5))
    caps.append('5. The tell, never said as a rule: the real six only turn their heads, but Mew\'s copy can\'t keep still and '
                'shuffles a step every so often (here %s in glade %d).' % (F.NAMES[mew], [k for k, v in F.SPOTS.items() if v == (mx, my)][0]))

    # 6 a wrong pick
    wrong = next(k for k in F.GROUP if k != mew and where[k][1] > 15)
    wx, wy = where[wrong]
    frames.append(frame(ppl + [(wx, wy + 1, player('up'))], wx, wy + 2, None, ['%s stared at you, puzzled.' % F.NAMES[wrong],
                                                                               'Something giggled in the trees...']))
    caps.append('6. A wrong pick: press A at the wrong one and it only stares back, and somewhere Mew giggles.')

    # 7 the giggle, the fade, the reshuffle: back at the way in
    ppl2, where2, mew2 = placed(SEED_B)
    v = frame(ppl2 + [(F.ARRIVE[0], F.ARRIVE[1], player('up'))], 22, 35)
    frames.append(v)
    caps.append('7. The screen fades, and you\'re back where you came in, facing north. They have all changed places, and Mew may '
                'have picked a different one to copy.')

    # 8 the real one
    def d8(v, x0, y0):
        dr = ImageDraw.Draw(v); x, y = at(x0, y0, mx, my)
        for dx, dy in ((-14, -26), (13, -20), (-10, 2), (12, 4), (0, -34)): sparkle(dr, x + dx * s, y + dy * s, s, (255, 200, 230))
    frames.append(frame([p for p in ppl if (p[0], p[1]) != (mx, my)] + [(mx, my, mon('mew')), (mx, my + 1, player('up'))], mx, my + 1, d8,
                        ['Mew: Myuu!!']))
    caps.append('8. The real one: press A at it and it turns back into Mew, which says only "Mew: Myuu!!" (the owner\'s line), '
                'and the encounter starts (Emerald\'s own Mew battle music). Starting the battle here was an assumption; the owner\'s line confirms it.')

    S = K.Sheet('G18  The scene, as a storyboard', 'Each frame is one GBA screen (15 x 10 squares) at 2x, drawn on the map\'s real tiles. '
                'The text is a draft, for the owner to change.', width=2080)
    for i in range(0, 8, 4): S.row([K.frame(f) for f in frames[i:i + 4]], caps[i:i + 4], gap=20)
    S.save(os.path.join(OUT, 'g18_3_scene.png'))


# ---------------------------------------------------------------- 4. the new art
def sheet_art():
    S = K.Sheet('G18  New art: rock slabs, V1 and V2', 'The one new piece. "Its ground is studded with rock" (the cards\' Mirage Forest). '
                'Top layer over Holon\'s grass, walkable, in gTileset_Holon\'s palette 06 (its rock blue-greys and the grass\'s own greens).',
                width=1800)
    rows = []
    for v in (1, 2):
        pk = A.build(v)
        im = Image.new('RGBA', (3 * 16 + 8, 16), K.BG + (255,))
        for k in (1, 2, 3): pk.pair.draw(im, pk.pieces['slab%d' % k][0][0], (k - 1) * 20, 0)
        rows.append((K.scale(im, 8), pk.report()))
    caps = ['V1, first pass: flat grey shapes, one outline all round. %(tiles_new)d new tiles, %(metas_new)d metatiles.' % rows[0][1],
            'V2, perspective, colour and shading pass: each slab\'s whole top face lifted 2 px and lit from the top-left, its side below, '
            'a lit lip, a coloured outline only right and bottom, a crack across the big ones, and a shadow on the grass right and down in '
            'the grass\'s own darker green. %(tiles_new)d new tiles, %(metas_new)d metatiles.' % rows[1][1]]
    S.row([K.frame(rows[0][0], 'V1'), K.frame(rows[1][0], 'V2 (picked)')], caps)
    # in place, 3x: the same corner of the gathering clearing in V1 and V2
    shots = []
    for v in (1, 2):
        ids, col, pk = F.layout(v)
        im = scene(ids, pk.pair, [(x, y, mon(k)) for k, (x, y) in F.GATHER.items()] + [(22, 33, player('up'))])
        g, _ = view(im, 22, 29, 12, 8); shots.append(K.scale(g, 3))
    S.row([K.frame(shots[0], 'V1 in place, 3x'), K.frame(shots[1], 'V2 in place, 3x')])
    r = rows[1][1]
    S.text('Budget, gTileset_Holon as installed on dev: %d free tile slots below 496 and %d free metatile ids. V2 uses %d tiles and %d '
           'metatiles, leaving %d and %d. Every colour is already in palette 06 (%d pixels outside it); one palette per 8x8 tile, so no '
           'clashes. One more metatile id reuses grass\'s tiles for the arrow warp out: 0 tiles.'
           % (r['tiles_free_before'], r['metas_free_before'], r['tiles_new'], r['metas_new'], r['tiles_free_after'] , r['metas_free_after'] - 2, r['off_palette']), 16)
    S.text('Everything else is already in the tileset: Holon\'s trees, grass and tall grass, its boulders (big and small), and Mirage '
           'Forest\'s dead trees (G15, V3). A tree fern (cycad) was drawn as a second new piece and dropped on the owner\'s word: '
           '"don\'t use the ferns use the normal holon trees instead". Holon\'s small fern clumps are left out too.', 16)
    S.save(os.path.join(OUT, 'g18_4_art.png'))


# ---------------------------------------------------------------- 5. notes
def sheet_notes():
    ids, col, pk = F.layout(); r = pk.report()
    blocks = F.W * F.H * 2
    S = K.Sheet('G18  Mew in the Faraway Forest: proposals and numbers', 'For the owner to change. Nothing is installed.', width=1800)
    row = [(F.ARRIVE[0], 0, mon(k)) for k in F.GROUP] + [(0, 0, mon('mew'))]
    strip = Image.new('RGBA', (len(row) * 40, 36), (244, 243, 238, 255))
    for i, (_, _, im) in enumerate(row): strip.alpha_composite(im, (i * 40 + 4, 2))
    S.pic(K.frame(K.scale(strip, 3), 'the group: ' + ', '.join(F.NAMES[k] for k in F.GROUP) + ', and Mew'))
    S.cols([
        ('The group',
         'Seven of Mirage Forest\'s own Pokémon (its wild list): Tropius, Exeggutor, Treecko δ, Totodile δ, Charmander δ, Trapinch and '
         'Swablu δ, the most Jurassic-looking of the twelve. Swaps on the list: Spinda, Flaaffy δ, Altaria δ, Wingull δ. All are '
         'OBJ_EVENT_GFX_SPECIES(...) followers drawn from the species data (the Delta ones in their own overworld palettes), not named '
         'sprites, so none is in the #if IS_FRLG block of object_event_graphics_info_pointers.h; check_frlg_sprites.py runs at build.'),
        ('How the search is fair',
         'My reading of "Mew transforms into one of them": the Pokémon it copies runs off, so seven stay and all are different. If '
         'instead the copy joined the group, there would be two of one species and the player could see Mew is one of those two, '
         'which makes it a coin toss. The owner agreed (26 Dec). Each scatter the game picks seven of nine glades, and which species Mew copies.'),
        ('The tell (one nudge)',
         'In the forest: the real six only turn their heads; Mew\'s copy wanders a step and back now and then (an ordinary movement '
         'type, no new code). Outside: Mirage Forest\'s researcher by the Power Tree says, once, "Mew lives past those two trees, they '
         'say. It can look like anything, but it never keeps still." Nothing else explains it.'),
        ('Mew',
         'Lv 70, as Jirachi, the other mythical one (Heatran, Merapura and Deoxys are 75, Regigigas 78). If it faints or you run, it is '
         'back at the gathering the next time you come in, until caught, as the other legends do. Caught: FLAG_CAUGHT_MEW. After '
         'that the seven still sit round the rock and cry if spoken to. A wrong pick costs nothing but the walk; the way out always works.'),
    ], 15)
    S.cols([
        ('When it opens (settled)',
         'The way in is a Hidden Grotto: a darker seam between two trees behind the Power Tree, reached only in rain, up the gully. '
         'The grotto\'s row needs FLAG_HOLON_FABA_DEFEATED (G16); before that, A at the seam does nothing. The shade is drawn either '
         'way, as it is only a hint.'),
        ('Saved state',
         'No new flags: FLAG_CAUGHT_MEW (0x1CA) and FLAG_HIDE_MEW (0x2CE) are vanilla Faraway Island\'s, whose maps are gone; only the '
         'Old Sea Map\'s Mystery Gift script still reads the first. '
         'Which glade each one is in, and which is Mew, live in temporary variables, so each visit starts at the gathering. The wrong '
         'pick moves you on the same map (a fadescreenswapbuffers fade, as every same-map fade here), not a warp, so the scatter holds.'),
        ('Name and preview',
         'Name popup "FARAWAY FOREST" by renaming vanilla MAPSEC_FARAWAY_ISLAND, which nothing in Tosa uses: no new section, and no '
         'Town Map spot, as the place is hidden (the cursor stays on Mirage Forest). G15 already grew the preview save bits '
         '(mapPreviewsSeen2 has 29 spare): the owner said yes to a preview, which the map previews session draws.'),
        ('Room',
         'The ROM is 96.96%% full, about 1,019,444 bytes free. This adds about: the map %d B (44 x 40 x 2), border, header and events '
         'about 0.4 KB, scripts and text about 2.5 KB, a small C special for the shuffle about 0.4 KB, %d new tiles %d B, %d metatiles '
         'and their attributes %d B; the Hidden Grottos code and the grotto about 1 KB; the new Power Tree 65 more tiles (122 new, 57 '
         'freed), about 2.2 KB. About 10 KB in all, about 0.04%% of the ROM.' % (blocks, r['tiles_new'], r['tiles_new'] * 32,
                                                                                   r['metas_new'] + 1, (r['metas_new'] + 1) * 18)),
    ], 15)
    S.cols([
        ('Cells changed in Mirage Forest',
         'HolonMirageForest_East only. (22,0) and (23,0): tree feet 0x016 / 0x017 become the two grotto feet, collision 1 kept; the '
         'grass in front is untouched. No warp events. The Power Tree: its 5 x 5 at (16,3) becomes grass and '
         'the new 6 x 7 tree goes at (15,2), the gully and ledges untouched. The researcher at (20,10) gets the nudge line. At the '
         'build stage, after telling g16-holon-tower, without rerunning any g15_holon/inst_*.py.'),
        ('What a build would add',
         'Map HolonFaravayForest in gMapGroup_Holon on gTileset_General_Holon + gTileset_Holon; its scripts (gathering, change, '
         'scatter, picks, battle); the slabs, the grotto, the new Power Tree and one arrow-warp metatile (the way out) in gTileset_Holon; '
         'the Hidden Grottos feature (MB_HIDDEN_GROTTO, its table, EventScript_HiddenGrotto); a headless play-through of the grotto, '
         'the gathering, a wrong pick and a catch.'.replace('Faravay', 'Faraway')),
        ('Checks run on these mockups',
         'ff_map.py check: the map fits (3186 of 10240), every one of the 36 ways of placing the seven leaves all of them reachable '
         'and the way out open. ff_art.py: 0 pixels outside palette 06, one palette per tile.'),
        ('Settled by the owner (26 Dec)',
         'Mew\'s copy replaces the one it copied: yes. The group, the tell, Lv 70, back until caught: yes. The grotto opens after Faba: '
         'yes, look V1. Slabs: V2. Power Tree shadow: two steps. The real one says "Mew: Myuu!!" and the encounter starts. A map preview: '
         'yes, drawn by the map previews session. G15\'s unused metatiles stay for now (all of this fits, with 4 '
         'tiles to spare).'),
    ], 15)
    pv = Image.open(os.path.join(OUT, 'preview', 'faraway_forest_v1.png')).convert('RGBA')
    S.pic(K.frame(K.scale(pv, 2), 'the map preview, V1, 2x'),
          'By the map previews session (scenes_faraway.py). From the way in, looking north into the gathering clearing: slabs through the grass, the big grey rock, Holon trees closing in. '
          '13 colours, 393 of 450 tiles. Installed with an entry and one bit of mapPreviewsSeen2 once the owner OKs it and the map is built.')
    S.save(os.path.join(OUT, 'g18_5_notes.png'))


# ---------------------------------------------------------------- 6. the new Power Tree
def ne_with_tree(rows, solid, at=T.NEW_AT):
    """HolonMirageForest_East's cells with G15's Power Tree taken out and the new one in"""
    d, w, h, cells = hr.load(NE); cells = list(cells); ox, oy = T.OLD_AT
    for y in range(oy, oy + 5):
        for x in range(ox, ox + 5): cells[y * w + x] = 0x001 | 3 << 12
    x0, y0 = at
    for j, r in enumerate(rows):
        for i, m in enumerate(r):
            cells[(y0 + j) * w + x0 + i] = m | ((1 << 10) if solid[j][i] else (3 << 12))
    return d, w, h, cells


def sheet_tree():
    d, w, h, cells = hr.load(NE)
    objs = [(o['x'], o['y'], K.sprite('ball') if 'ITEM_BALL' in o['graphics_id'] else hr.sprite(o['graphics_id'])) for o in d['object_events']]
    objs = [o for o in objs if o[2] is not None]
    me = [(18, 10, player('up'))]
    shots, stats = [], []
    for look in ('today', 1, 2):
        if look == 'today':
            pair, cc = hr.holon_pair(), cells
        else:
            pk, rows, sol, n = T.build(look); pair = pk.pair; _, _, _, cc = ne_with_tree(rows, sol); stats.append((pk, n, sol))
        im, _, _ = hr.render(cells=with_border(cc, w, h), w=w, pair=pair, objects=False, extra=[(y + 2, x, s_) for x, y, s_ in objs + me])
        shots.append(im)
    reg = (10 * 16, 0, 28 * 16, 15 * 16)                                         # x 10-27, the border's two rows and map rows 0-12
    S = K.Sheet('G18  The new Power Tree (the owner\'s tree sheet)', 'Cut from the supplied sheet as it is, leaves moved 1:1 onto Holon\'s '
                'own tree greens. Mockup only: gTileset_Holon is not touched.', width=1860)
    S.row([K.frame(shots[0].crop(reg), 'today (G15), 1x'), K.frame(shots[1].crop(reg), 'new, shadow one step darker, 1x'),
           K.frame(shots[2].crop(reg), 'new, shadow two steps darker, 1x (picked)')], gap=24)
    reg3 = (12 * 16, 1 * 16, 26 * 16, 13 * 16)
    S.row([K.frame(K.scale(shots[0].crop(reg3), 3), 'today, 3x'), K.frame(K.scale(shots[2].crop(reg3), 3), 'new (shadow two steps, picked), 3x')],
          ['G15\'s Power Tree, 5 x 5 at (16,3)-(20,7).',
           'The new tree, 6 x 7 at (15,2)-(20,8). The researcher stays at (20,10); the grotto\'s two trees at (22,0)-(23,0) stay clear of it.'], gap=24)
    src = T.cut(); bg = Image.new('RGBA', src.size, (150, 200, 170, 255)); bg.alpha_composite(src)
    new1 = T.remap(1)[0]; g = Image.new('RGBA', src.size); A_ = __import__('ff_art')
    gr = Image.new('RGBA', src.size)
    for y in range(src.height):
        for x in range(src.width): gr.putpixel((x, y), A_.grass_under(16, 16)[y % 16][x % 16] + (255,))
    gr.alpha_composite(new1)
    sw = Image.new('RGBA', (7 * 34 + 2, 2 * 34 + 2), K.BG + (255,)); dd = ImageDraw.Draw(sw)
    for i, (a, b) in enumerate(list(T.LEAVES.items()) + list(T.TRUNK.items())):
        dd.rectangle((i * 34 + 2, 2, i * 34 + 30, 30), fill=a); dd.rectangle((i * 34 + 2, 36, i * 34 + 30, 64), fill=b)
    S.row([K.frame(K.scale(bg, 3), 'as supplied, 3x'), K.frame(K.scale(gr, 3), 'in Holon\'s colours, 3x'),
           K.frame(K.scale(sw, 2), 'colours: the sheet\'s (top), Holon\'s (bottom)')],
          ['Its cell on the sheet, 96 x 112 at (96,208), every pixel as supplied. The sheet\'s shadow is see-through grey, so in the game it has to be a real colour.',
           'Leaves 4 to 4 onto palette 02\'s tree greens, light to dark, outline included. Trunk 3 to 3 onto the nearest Holon browns '
           'in the same palette, in the same order. The shadow is the grass under it, two steps darker (picked).',
           'Leaves: 4 greens and the outline. Trunk: lit, mid, dark.'], gap=24)
    pk, n, sol = stats[0]; r = pk.report()
    pk2 = __import__('ff_art').Pack(); slab_free = 83
    S.text('Cost (shadow one step): %d new 8x8 tiles, all in palette 02 (General_Holon\'s, already loaded: no palette slot used), so 0 palette '
           'clashes per 8x8 tile and %d pixels outside the palette. Of its 42 squares, %d reuse the ids of G15\'s Power Tree (0x219-0x232) and '
           '%d are new metatiles. Taking G15\'s tree out gives back the %d tiles only it used. Two steps of shadow: %d tiles.'
           % (r['tiles_new'], r['off_palette'], pk.reused, r['metas_new'], pk.released, stats[1][0].report()['tiles_new']), 16)
    import ff_grotto as Gr
    allp = __import__('ff_art').build(2); T.build(2, allp); Gr.build(1, allp); ra = allp.report()
    S.text('Budget, gTileset_Holon: 83 tile slots and 96 metatile ids are free today. Everything picked, packed together (slabs V2, the '
           'tree with two steps of shadow, grotto V1), takes %d new tiles and gives back %d, leaving %d tiles and %d metatile ids free. '
           'It fits as is. G15 also left %d metatiles that no map, border, script, C table, kit or neighbouring map uses (mostly the '
           'Fortree pieces it started from); %d tiles are used only by them, so they are room for later if Holon needs it.'
           % (ra['tiles_new'], ra['tiles_free_before'] - 83, ra['tiles_free_after'], ra['metas_free_after'], 220, 84), 16)
    S.text('Solid squares: those the tree covers more than a sixth of; squares with only shadow can be walked on. All are COVERED, like G15\'s tree, '
           'so the player is drawn over it. The old tree\'s sparkles go with it.', 16)
    S.save(os.path.join(OUT, 'g18_6_power_tree.png'))


if __name__ == '__main__':
    F.check()
    sheet_map(); sheet_way_in(); sheet_scene(); sheet_art(); sheet_notes(); sheet_tree()
