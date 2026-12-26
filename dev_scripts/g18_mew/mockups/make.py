"""G18 (Mew in the Faraway Forest): the mockup sheets. Installs nothing.

  g18_1_map.png      the Faraway Forest, whole at 1x, and 3x close-ups with the player
  g18_2_way_in.png   where it joins Mirage Forest: HolonMirageForest_East at 1x, and the gap at 3x (today, look A, look B)
  g18_3_scene.png    the scene as a storyboard: the gathering, Mew's look, the change, the scatter, the tell, a wrong pick, the real one
  g18_4_art.png      the one new piece, rock slabs, V1 and V2 (the tree fern is dropped: the owner wants Holon's own trees)
  g18_5_notes.png    the proposals for the owner, the cost, the cells it changes in Mirage Forest, the questions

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


def sheet_way_in():
    d, w, h, cells = hr.load(NE)
    objs = [(o['x'], o['y'], K.sprite('ball') if 'ITEM_BALL' in o['graphics_id'] else hr.sprite(o['graphics_id'])) for o in d['object_events']]
    whole, _, _ = hr.render(cells=cells, w=w, objects=False, extra=[(y, x, s_) for x, y, s_ in objs if s_ is not None])
    t = whole.copy()
    K.outline(t, (22, 0, 23, 0), 1, col=(255, 90, 200), width=2)
    K.arrow(t, [(17, 23), (17, 12), (22, 11), (22, 1)], 1, col=(120, 170, 255), width=2)
    tags(t, [(22, 2, 'F', MEW_COL), (18, 5, 'P', SPOT_COL), (17, 24, 'R', (120, 170, 255))], 1, r=7)
    S = K.Sheet('G18  The way in, from Mirage Forest', 'HolonMirageForest_East (the forest\'s north-east map, G15, on dev at 85623e36a7): '
                'a gap in the north edge\'s trees behind the Power Tree, at (22,0)-(23,0), the spot G15 kept for G18.', width=2000)
    S.pic(K.frame(t, '1x: HolonMirageForest_East. F the gap, P the Power Tree, R the gully you Surf up in rain'),
          'The Power Tree\'s clearing is the forest\'s most hidden place: it is reached only in rain, by Surfing up the flooded gully '
          '(G15\'s weather paths), and its ledges take you back down in any weather. The gap leads north, off the map\'s top edge.')
    shots = []
    for look in ('now', 'A', 'B'):
        _, w, h, c = ne_cells(look)
        cc = with_border(c, w, h)
        ppl = [(x, y + 2, s_) for x, y, s_ in objs if s_ is not None] + [(22, 3, player('up'))]      # +2: the border rows on top
        im, _, _ = hr.render(cells=cc, w=w, objects=False, extra=[(y, x, s_) for x, y, s_ in ppl])
        crop = im.crop((13 * 16, 0, 25 * 16, 14 * 16)); crop = K.scale(crop, 3)
        if look == 'B': K.outline(crop, (22 - 13, 2, 23 - 13, 2), 3, col=(255, 90, 200), width=3, dash=True)
        shots.append(crop)
    S.row([K.frame(shots[0], 'today'), K.frame(shots[1], 'look A: an open gap (proposed)'), K.frame(shots[2], 'look B: no gap drawn, the trees can be walked through')],
          ['The clearing as built in G15. The top two rows are the map\'s border, drawn past its edge.',
           'One pair of tree feet becomes grass, a dark way into the canopy. You see it once you\'re there; nothing outside the '
           'clearing shows it. Changes two cells.',
           'The trees stay as they are, and (22,0)-(23,0) are made walkable: a true secret. The researcher\'s nudge would have to '
           'carry it, which is closer to a rule than a hint, so A is proposed.'], gap=24)
    S.text('Cells changed in HolonMirageForest_East (only at the build stage, after the g16-holon-tower session is done with Holon): '
           '(22,0) and (23,0), today metatiles 0x016 and 0x017 (tree feet), collision 1, become a grass metatile with a north arrow warp '
           '(a new metatile id that reuses grass\'s tiles), collision 0, elevation 3; plus two warp events there to the Faraway Forest. '
           'Nothing else in the four Mirage Forest maps moves. Its researcher at (20,10) gets the one nudge.', 16)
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
    S.row([K.frame(rows[0][0], 'V1'), K.frame(rows[1][0], 'V2 (proposed)')], caps)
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
           'clashes. Two more metatile ids reuse grass\'s tiles for the arrow warps (the gap in Mirage Forest, the way out here): 0 tiles.'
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
    S.pic(K.frame(K.scale(strip, 3), 'the group (proposed): ' + ', '.join(F.NAMES[k] for k in F.GROUP) + ', and Mew'))
    S.cols([
        ('The group (proposed)',
         'Seven of Mirage Forest\'s own Pokémon (its wild list): Tropius, Exeggutor, Treecko δ, Totodile δ, Charmander δ, Trapinch and '
         'Swablu δ, the most Jurassic-looking of the twelve. Swaps on the list: Spinda, Flaaffy δ, Altaria δ, Wingull δ. All are '
         'OBJ_EVENT_GFX_SPECIES(...) followers drawn from the species data (the Delta ones in their own overworld palettes), not named '
         'sprites, so none is in the #if IS_FRLG block of object_event_graphics_info_pointers.h; check_frlg_sprites.py runs at build.'),
        ('How the search is fair',
         'My reading of "Mew transforms into one of them": the Pokémon it copies runs off, so seven stay and all are different. If '
         'instead the copy joined the group, there would be two of one species and the player could see Mew is one of those two, '
         'which makes it a coin toss. The owner decides. Each scatter the game picks seven of nine glades, and which species Mew copies.'),
        ('The tell (one nudge)',
         'In the forest: the real six only turn their heads; Mew\'s copy wanders a step and back now and then (an ordinary movement '
         'type, no new code). Outside: Mirage Forest\'s researcher by the Power Tree says, once, "Through that gap is where Mew lives, '
         'they say. It can look like anything, but it never keeps still." Nothing else explains it.'),
        ('Mew',
         'Lv 70, as Jirachi, the other mythical one (Heatran, Merapura and Deoxys are 75, Regigigas 78). If it faints or you run, it is '
         'back at the gathering the next time you come in, until caught, as the other legends do. Caught: FLAG_CAUGHT_MEW. After '
         'that the seven still sit round the rock and cry if spoken to. A wrong pick costs nothing but the walk; the way out always works.'),
    ], 15)
    S.cols([
        ('When it opens (to settle)',
         'G15\'s sheets said the gap stays shut until Faba is beaten (G16), and it is reached only in rain, up the gully. Proposed: '
         'the gap is there from FLAG_HOLON_FABA_DEFEATED on; before that the two cells stay trees. Or open from the start: the owner '
         'picks.'),
        ('Saved state',
         'No new flags: FLAG_CAUGHT_MEW (0x1CA) and FLAG_HIDE_MEW (0x2CE) are vanilla Faraway Island\'s, whose maps are gone; only the '
         'Old Sea Map\'s Mystery Gift script still reads the first. '
         'Which glade each one is in, and which is Mew, live in temporary variables, so each visit starts at the gathering. The wrong '
         'pick moves you on the same map (a fadescreenswapbuffers fade, as every same-map fade here), not a warp, so the scatter holds.'),
        ('Name and previews (to ask)',
         'Name popup "FARAWAY FOREST" by renaming vanilla MAPSEC_FARAWAY_ISLAND, which nothing in Tosa uses: no new section, and no '
         'Town Map spot, as the place is hidden (the cursor stays on Mirage Forest). G15 already grew the preview save bits '
         '(mapPreviewsSeen2 has 29 spare): may it have a map preview? None is drawn until the owner says yes.'),
        ('Room',
         'The ROM is 96.96%% full, about 1,019,444 bytes free. This adds about: the map %d B (44 x 40 x 2), border, header and events '
         'about 0.4 KB, scripts and text about 2.5 KB, a small C special for the shuffle about 0.4 KB, %d new tiles %d B, %d metatiles '
         'and their attributes %d B. About 7 KB in all, under 0.03%% of the ROM.' % (blocks, r['tiles_new'], r['tiles_new'] * 32,
                                                                                   r['metas_new'] + 2, (r['metas_new'] + 2) * 18)),
    ], 15)
    S.cols([
        ('Cells changed in Mirage Forest',
         'HolonMirageForest_East only: (22,0) and (23,0), tree feet 0x016 / 0x017 with collision 1, become grass with a north arrow '
         'warp, collision 0, elevation 3; two warp events there; the researcher at (20,10) gets the nudge line. Done at the build '
         'stage, after g16-holon-tower is finished, without rerunning any g15_holon/inst_*.py.'),
        ('What a build would add',
         'Map HolonFaravayForest in gMapGroup_Holon on gTileset_General_Holon + gTileset_Holon; its scripts (gathering, change, '
         'scatter, picks, battle); the slabs and two arrow-warp metatiles in gTileset_Holon; the gap in HolonMirageForest_East; a '
         'headless play-through of the gathering, a wrong pick and a catch.'.replace('Faravay', 'Faraway')),
        ('Checks run on these mockups',
         'ff_map.py check: the map fits (3186 of 10240), every one of the 36 ways of placing the seven leaves all of them reachable '
         'and the way out open. ff_art.py: 0 pixels outside palette 06, one palette per tile.'),
        ('Questions for the owner',
         '1. Mew\'s copy replaces the one it copied (seven, all different): yes? 2. The group, the tell, Lv 70, comes back until '
         'caught. 3. Look A for the gap, opening after Faba? 4. Slabs V1 or V2? 5. A map preview, or none? (Settled by the owner: the '
         'real one says "Mew: Myuu!!" and the encounter starts.)'),
    ], 15)
    S.save(os.path.join(OUT, 'g18_5_notes.png'))


if __name__ == '__main__':
    F.check()
    sheet_map(); sheet_way_in(); sheet_scene(); sheet_art(); sheet_notes()
