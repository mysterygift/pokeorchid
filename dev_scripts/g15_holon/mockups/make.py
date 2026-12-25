"""G15: every mockup sheet for Holon's places, written next to this file as g15_*.png. Nothing is installed.

    .venv/bin/python -B dev_scripts/g15_holon/mockups/make.py          (about a minute)

  g15_0_route.png        how the places join
  g15_1_forest.png       Mirage Forest, its four weathers
  g15_2_village.png      Holon Village, today and as a stone-brick town
  g15_3_lake.png         Holon Lake: dim, tuned, both domes open
  g15_4_caves.png        the crystal cave, the dragons' hollow, the Strange Cave
  g15_5_art.png          every new piece: V1, V2, and V3 (the detail pass) for the dead trees and the Power Tree
  g15_6_notes.png        tilesets, budgets, what the mockups lean on, and the owner's choices"""
import sys, os
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
from PIL import Image, ImageDraw
import hr, kit as K, pieces as PC, forest as F, village as V, lake as L, caves as C

OUT = lambda n: os.path.join(HERE, n)                                     # noqa: E731
W = 2400


def tiles(S, rows, bg=None):
    h, w = len(rows), len(rows[0]); im = Image.new('RGBA', (w * 16, h * 16), bg or (0, 0, 0, 0))
    for y, r in enumerate(rows):
        for x, m in enumerate(r): im.alpha_composite(S.img(m).convert('RGBA'), (x * 16, y * 16))
    return im


def crop(im, x0, y0, x1, y1, s):
    return im.crop((x0 * 16 * s, y0 * 16 * s, (x1 + 1) * 16 * s, (y1 + 1) * 16 * s))


# ---------------------------------------------------------------- 0. the route map
def route():
    fo = F.picture('clear', s=1)[0]; vi = V.picture(s=1)[0]; la = L.picture('tuned', s=1)
    th = lambda im, k: im.resize((im.width // k, im.height // k), Image.BILINEAR)        # noqa: E731
    fo, vi, la = th(fo, 3), th(vi, 3), th(la, 3)
    cw, ch = W - 80, 1160
    im = Image.new('RGB', (cw, ch), K.BG); d = ImageDraw.Draw(im); f = K.font(20, True); fs = K.font(16)
    fx, fy = 20, 60; vx, vy = fx + fo.width + 200, 20; lx, ly = vx, vy + vi.height + 150
    im.paste(fo, (fx, fy)); im.paste(vi, (vx, vy)); im.paste(la, (lx, ly))
    def lab(x, y, t, sub='', wd=520):
        d.text((x, y), t, font=f, fill=K.INK)
        if sub: K.paragraph(d, x, y + 26, sub, fs, wd, K.MUTED, 1.3)
    lab(fx, fy + fo.height + 16, 'Mirage Forest  90 x 60 (today 44 x 48)', "Stern's boat lands on the west jetty (L). The road east to the village's gatehouse (V) is open in every weather. "
        'The volcano (6) stands in the north-east corner.', fo.width)
    lab(vx + vi.width + 30, vy + 20, 'Holon Village  72 x 72, its own tileset', 'Stone-brick town round the Research Tower. A gatehouse on its west edge to the forest; the path off its south edge to the lake\'s gatehouse.')
    lab(lx + la.width + 30, ly + 20, 'Holon Lake  72 x 52', "Three pillars, the sphere, two domes. West dome: the crystal cave. East dome: the dragons' hollow.")
    def gate(x, y, t):
        d.rounded_rectangle((x, y, x + 150, y + 74), 8, fill=(255, 250, 230), outline=(200, 160, 80), width=3)
        K.paragraph(d, x + 10, y + 6, t, K.font(14), 135, K.INK, 1.2)
    def arr(a, b, col=(200, 120, 40)):
        import math
        d.line((a, b), fill=col, width=5); ang = math.atan2(b[1] - a[1], b[0] - a[0]); L_ = 16
        d.polygon([b, (b[0] - L_ * math.cos(ang - .5), b[1] - L_ * math.sin(ang - .5)), (b[0] - L_ * math.cos(ang + .5), b[1] - L_ * math.sin(ang + .5))], fill=col)
    gy1 = fy + 26 * 16 // 3 - 27; gate(fx + fo.width + 25, gy1, 'east-west gatehouse (its inside: an existing gateway map)')
    arr((fx + fo.width - 2, fy + 26 * 16 // 3), (fx + fo.width + 25, fy + 26 * 16 // 3)); arr((fx + fo.width + 175, fy + 26 * 16 // 3), (vx + 2, vy + 38 * 16 // 3))
    gy2 = vy + vi.height + 48; gate(vx + 30 * 16 // 3 - 75, gy2, 'north-south gatehouse (its inside: an existing gateway map)')
    arr((vx + 30 * 16 // 3, vy + vi.height - 2), (vx + 30 * 16 // 3, gy2)); arr((vx + 30 * 16 // 3, gy2 + 74), (lx + 25 * 16 // 3, ly + 6 * 16 // 3))
    bx = lx + la.width + 30; by = ly + 150
    boxes = [('crystal cave', 'under the west dome; opens when the three pillars are tuned', (120, 200, 255)),
             ("dragons' hollow", "under the east dome; opens when the crystal cave's beam crosses the lake", (255, 150, 120)),
             ('Strange Cave', "inside the forest: in at the Cursed Shrine (4), out by the Power Spot (7); reached by sliding over the frozen lagoon in hail", (240, 210, 90)),
             ('Faraway Forest (G18)', 'a hidden gap between the trees on the forest\'s north edge, behind the Power Tree (F); shut until G16 is done', (230, 140, 230))]
    for i, (t, s_, col) in enumerate(boxes):
        y = by + i * 92; d.rounded_rectangle((bx, y, bx + 560, y + 80), 10, fill=(255, 255, 255), outline=col, width=4)
        d.text((bx + 14, y + 8), t, font=f, fill=K.INK); K.paragraph(d, bx + 14, y + 36, s_, fs, 530, K.MUTED, 1.25)
    ky = fy + fo.height + 140
    for i, (t, s_) in enumerate([('clear', 'the camp, the coral beach, the village'), ('sun (S)', 'the mirage band of trees fades: the Giant Stump (3) and the dead trees'),
                                 ('rain (R)', 'the gully floods: Surf up it to the Power Tree (2) and the hidden way north (F)'),
                                 ('hail (H)', 'the lagoon freezes: slide to the Cursed Shrine (4), the Strange Cave and the Power Spot (5)')]):
        d.text((fx, ky + i * 48), t, font=K.font(17, True), fill=K.INK); K.paragraph(d, fx + 90, ky + i * 48, s_, fs, fo.width - 90, K.MUTED, 1.25)
    return im


# ---------------------------------------------------------------- the sheets
def sheet_route():
    s = K.Sheet('G15  Holon: how the places join', 'thumbnails at a third of game scale. The village is on its own tileset now, so it joins the forest and the lake through gatehouses', W)
    s.pic(route()); s.save(OUT('g15_0_route.png'))


def sheet_forest():
    FW = 2960
    s = K.Sheet('G15  Mirage Forest', '90 x 60, gTileset_General_Holon + gTileset_Holon. Game scale x2 (the player is the boy on the trail). The paths shift with the weather. '
                'Dead trees and the Power Tree in their detail pass (V3)', FW)
    pics = {w: F.picture(w, s=2)[0] for w in ('clear', 'sun', 'rain', 'hail')}
    s.pic(pics['clear'], '2 Power Tree  3 Giant Stump  4 Cursed Shrine  5 Power Spot  6 the volcano\'s crater  7 Strange Cave way out  '
          'A the Adventurer\'s camp (he and his Castform teach you the weather)  L the landing  V the gatehouse to the village  S R H where sun, rain and hail open a way  '
          'F the hidden way into the Faraway Forest (dashed). The Lasting Flame is gone; its clearing stays.')
    s.head('What each weather opens, the volcano and the hidden way (crops of the same map)')
    s.row([K.frame(crop(pics['sun'], 52, 8, 71, 27, 2), 'sun: the mirage band thins to grass'), K.frame(crop(pics['rain'], 34, 0, 52, 31, 2), 'rain: the gully floods, the way north'),
           K.frame(crop(pics['hail'], 4, 0, 23, 21, 2), 'hail: the lagoon freezes; you slide')],
          ['The trees at S are a mirage: in sun they are grass and the NE corner opens, with the Giant Stump and the dead trees.',
           'Dry, the gully is three ledges you can only jump down. In rain it fills and you Surf up it to the Power Tree. Behind the tree, '
           'one gap in the north edge\'s trees (dashed) is the way into the Faraway Forest: their tops are drawn over it, so it looks like the rest.',
           'The lagoon is pack ice you cannot cross. In hail it freezes to a sheet: step on and you slide until the far shore stops you.'], gap=30)
    s.row([K.frame(crop(pics['clear'], 56, 0, 89, 29, 2), 'the volcano, after Mt. Chimney')],
          ['General\'s mountain rock in terraces (free: primary tiles), climbing to the north-east corner, with Mt. Chimney\'s own crater of lava copied from vanilla '
           'Lavaridge on the summit. It runs off the map to the north and east, so it reads as one big mountain. No smoke. You can\'t climb it. '
           'The gatehouse to the village is Timah City\'s, its door in its west end on the road.'])
    s.text('Checked by forest.py check: in every weather the gatehouse is reached from the landing and nobody can be shut in anywhere (ice slid as the game slides it); '
           'each gate opens only in its own weather. Ledges are jumped south only. The Strange Cave joins the Cursed Shrine\'s door to the Power Spot\'s mound.', 16, col=K.MUTED)
    s.save(OUT('g15_1_forest.png'))


def sheet_village():
    s = K.Sheet('G15  Holon Village', '72 x 72, gTileset_General_Holon + gTileset_HolonVillage (its own, new). Game scale (today) and x2 (proposed)', W)
    s.row([V.today()], ['Today: red-roofed 4 x 4 houses, dirt paths.'])
    s.pic(V.picture(s=2)[0], 'Proposed: Rustboro\'s grey stone-brick houses on the same doors, paved paths, street lamps along the road, a fountain south of the tower (Q), '
          'and each field\'s strip nearest the tower drained grey. M the Mentor (the Power Spots legend)  K the Ruins keeper\'s house ("The Power Spots must never be tapped")  '
          'L the Lass (Delta trades)  F a Farmer  T the Research Tower  G the gatehouse to the forest (Route 302\'s, on the west edge) and the path off the south edge '
          'to the lake\'s gatehouse, as at Telok Town. The river runs on off both edges.')
    d, w, h, c = hr.load('HolonVillage')
    hs = V.houses(c, w)
    s.text('Each house grows one column west and one row north, keeping its door. ' + '; '.join('%s door (%d,%d): %s' % (n.replace('MAP_HOLON_VILLAGE_', '').title(), x, y,
           'covers ' + ', '.join(e) + ' (tree edge, trimmed)' if e else 'only grass') for n, x, y, e in hs), 15, col=K.MUTED)
    s.save(OUT('g15_2_village.png'))


def sheet_lake():
    s = K.Sheet('G15  Holon Lake', '72 x 52, gTileset_General_Holon + gTileset_Holon. Game scale. The three pillars, the sphere (S) and the two domes (W, E)', W)
    a, b, c = L.picture('dim', s=1), L.picture('tuned', s=1), L.picture('both', s=1)
    s.row([a, b], ['Today: the pillars dark, the sphere cold, both domes sealed.',
                   'Tuned strongest first (1, 2, 3): the bands light, the sphere glows (its glow palette is in the game already) and the west dome opens.'], gap=40)
    pil = L.pillars()
    s.row([c, K.frame(pil, 'a pillar dark and tuned, x4: V1, V2')],
          ['After the crystal cave: its beam crosses the lake (a cutscene) and the east dome opens.',
           'The band is three rings of the sphere\'s glow blues, kept clear of the carved diamond, with a hum rising off the top.'], gap=40)
    s.text('The gatehouse to the village (G) is South Tosa Reserve\'s, on the north edge; the old path up to the edge is grown over and a new one runs to its door. ', 16)
    s.text('The puzzle: Surf to a pillar and press A. The Holon Transceiver says how hard it hums: faint, steady or strong. Tune the strongest first, then the steady one, then the faint one. '
           'Tune one out of turn and all three go dark again; nothing else happens. The nudge, from the Researcher by the west dome: "The loudest one leads." '
           'Three pillars, as today, one for each of the Tower\'s three machines in the story.', 16)
    s.save(OUT('g15_3_lake.png'))


def sheet_caves():
    s = K.Sheet('G15  The caves', 'gTileset_General + its own gTileset_Cave copy each (the Tiksi cavern toolkit). Game scale x2', W)
    out, col, d, room, pz, goal = C.crystal_cave()
    st = K.scale(C.pic(out['start'][0], d, [(15, 22, 'player')]), 2); so = K.scale(C.pic(out['solved'][0], d, [(15, 22, 'player')]), 2)
    s.head('The crystal cave (under the west dome)  32 x 26')
    s.row([st, so], ['As you find it: the sphere\'s light comes in at the door and stops at the first crystal.',
                     'Solved: each crystal turned (press A, it turns a quarter) carries the light on, to the big crystal in the top chamber, the carving and the Holon Fossil.'], gap=40)
    s.text('Different from Gavani Path (touch a crystal, its wall sinks): here you aim light. A boulder sits where a beam would go wrong, so one crystal has a dead end. '
           'Crystal Pokémon live here. The nudge: "The light wants to go somewhere." Checked: every crystal can be reached and turned, and the way out is always open.', 16, col=K.MUTED)
    out, col, d, room, bands, stones = C.hollow()
    s.head("The dragons' hollow (under the east dome)  32 x 28")
    s.row([K.scale(C.pic(out[k][0], d, [(16, 24, 'player')]), 2) for k in ('A', 'B')],
          ['Field A: iron bands pull you along the way their grain runs. Lodestones (red up) stand on every island.',
           'Touch a lodestone and the field flips (blue up): every band pulls the other way. Ride, flip, ride. At the top: the carving and the cable running up to the tower.'], gap=40)
    s.text('Solution: up the left band, flip, across the middle band, flip back, up the top band. Checked: from every square in either field you can get back to the door; '
           'no band can stop you on it. The nudge: "The stones decide which way the iron pulls." Delta dragons live here.', 16, col=K.MUTED)
    ids, col, d, room = C.strange_cave()
    s.head('The Strange Cave (inside Mirage Forest)  30 x 14')
    s.row([K.scale(C.pic(ids, d, [(7, 11, 'player')]), 2)], ['Cave rock lit yellow (palettes only, no new tiles). In at the Cursed Shrine, out by the Power Spot.'])
    s.save(OUT('g15_4_caves.png'))


def sheet_art():
    s = K.Sheet('G15  New pieces: V1, V2 and the detail pass', 'x3. V1 is the first pass; V2 the perspective, shading and colour pass (3/4 tops, light from the top left, no black '
                'outlines); V3 the detail pass the owner asked for on the dead trees and the Power Tree. Reused pieces are shown as they are', W)
    S1, P1 = PC.build(1); S2, P2 = PC.build(2); S3, P3 = PC.build(3)
    BGc = (184, 216, 200, 255)
    def shape(P, k):
        p = P[k]
        if k == 'dead': return [p[0][0] + p[1][0], p[0][1] + p[1][1]]
        if k in ('coral_sand',): return [p + P['coral_sea']]
        if k in ('dome_door', 'pillar_lit'): return [[m] for m in p]
        return p
    def side(*ims):
        o = Image.new('RGB', (sum(i.width for i in ims) + 16 * (len(ims) - 1), max(i.height for i in ims)), K.BG); x = 0
        for i in ims: o.paste(i, (x, 0)); x += i.width + 16
        return o
    s.head('The detail pass: V1, V2, V3')
    s.row([K.frame(side(*[K.scale(tiles(S_, shape(P_, k), BGc), 3) for S_, P_ in ((S1, P1), (S2, P2), (S3, P3))]), n) for n, k in (('Power Tree', 'tree'), ('dead trees', 'dead'))],
          ['V3: leaf clusters lit on the left and shaded underneath, each clump shading the one behind, lumpy edges, bark and moss on the trunk, buttress roots, '
           'motes of light drifting off it, and its shadow on the grass.',
           'V3: bark grooves, a knot hole, a snapped crown showing pale wood, tapering forked branches with twig tips, splayed roots and a shadow. Two of them, mirrored in lean.'], gap=30)
    s.head('The other new pieces: V1, V2')
    ims = []
    for name, k in (('Giant Stump', 'stump'), ('coral', 'coral_sand'), ('dome doorway', 'dome_door'), ('tuned pillar', 'pillar_lit')):
        ims.append(K.frame(side(K.scale(tiles(S1, shape(P1, k), BGc), 3), K.scale(tiles(S2, shape(P2, k), BGc), 3)), name))
    s.row(ims, gap=30)
    SV, PV = PC.build_village(2)
    s.head('Reused as they are: Rustboro\'s house, lamp, paving and fountain (their greens taken down to Holon\'s), Tiksi\'s ice, Mt. Chimney\'s crater, Tosa\'s gatehouses')
    gn = [[m for m in r] for r in P2['gate_ns']]
    reuse = [tiles(SV, PV['house']), tiles(SV, [[m] for m in V.lamp(SV, PV)]), tiles(SV, PV['fountain']),
             tiles(S2, [[P2['ice']['sheet'], P2['ice']['floe'][0], P2['ice']['floe'][1], P2['ice']['small'], P2['ice']['pack'][0], P2['ice']['pack'][1]]]),
             tiles(S2, P2['crater'] + [P2['lava_floor'] * 5]), tiles(S2, [[m if m is not None else K.GRASS for m in r] for r in gn], BGc)]
    s.row([K.frame(K.scale(r, 3)) for r in reuse], gap=24)
    s.head('The caves\' pieces: crystals, the light, the targets; iron bands, lodestones, cable, carvings (V1 above, V2 below)')
    for v in (1, 2):
        row = []
        for fn in (lambda: C.crystal_cave(v)[2], lambda: C.hollow(v)[2]):
            d = fn(); vw = d.view(); names = list(d.names.values())
            strip = Image.new('RGBA', (len(names) * 18, 16), K.BG + (255,))
            for i, m in enumerate(names): strip.alpha_composite(vw.img(m).convert('RGBA'), (i * 18, 0))
            row.append(K.frame(K.scale(strip, 3)))
        s.row(row, ['V%d crystal cave' % v, "V%d dragons' hollow" % v], gap=30)
    s.save(OUT('g15_5_art.png'))


NOTES = None                                                     # filled in from notes.py


def sheet_notes():
    import notes
    s = K.Sheet('G15  Notes: tilesets, budgets and the owner\'s choices', 'nothing here is installed', W)
    for kind, *rest in notes.page():
        getattr(s, kind)(*rest)
    s.save(OUT('g15_6_notes.png'))


if __name__ == '__main__':
    which = sys.argv[1:] or ['route', 'forest', 'village', 'lake', 'caves', 'art', 'notes']
    for w in which: globals()['sheet_' + w]()
