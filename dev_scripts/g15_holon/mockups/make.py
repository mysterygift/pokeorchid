"""G15: every mockup sheet for Holon's places, written next to this file as g15_*.png. Nothing is installed.

    .venv/bin/python -B dev_scripts/g15_holon/mockups/make.py          (about a minute)

  g15_0_route.png        how the places join
  g15_1_forest.png       Mirage Forest, its four weathers
  g15_2_village.png      Holon Village, today and as a stone-brick town
  g15_3_lake.png         Holon Lake: dim, tuned, both domes open
  g15_4_caves.png        the crystal cave, the dragons' hollow, the Strange Cave
  g15_5_art.png          every new piece: V1, V2, and V3 (the detail pass) for the dead trees and the Power Tree
  g15_6_notes.png        tilesets, budgets, what the mockups lean on, and the owner's choices
  g15_7_volcano.png      the way up the volcano, and the dungeon inside it (a suggestion)
  rounds/r1, rounds/r2   the earlier rounds' sheets, kept for comparison"""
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
    fo = F.picture('clear', s=1, maps=True)[0]; vi = V.picture(s=1)[0]; la = L.picture('tuned', s=1)
    th = lambda im, k: im.resize((im.width // k, im.height // k), Image.BILINEAR)        # noqa: E731
    fo, vi, la = th(fo, 3), th(vi, 3), th(la, 3)
    cw, ch = W - 80, 1260
    im = Image.new('RGB', (cw, ch), K.BG); d = ImageDraw.Draw(im); f = K.font(20, True); fs = K.font(16)
    fx, fy = 20, 60; vx, vy = fx + fo.width + 200, 20; lx, ly = vx, vy + vi.height + 150
    im.paste(fo, (fx, fy)); im.paste(vi, (vx, vy)); im.paste(la, (lx, ly))
    def lab(x, y, t, sub='', wd=520):
        d.text((x, y), t, font=f, fill=K.INK)
        if sub: K.paragraph(d, x, y + 26, sub, fs, wd, K.MUTED, 1.3)
    lab(fx, fy + fo.height + 16, 'Mirage Forest  four maps of 80 x 56, joined at their edges (today one, 44 x 48)', "Stern's boat lands on the west jetty (L). "
        'Two long trails wind to the village\'s gatehouse (V), north past the lagoon or south along the coral coast; both are open in every weather. '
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
             ('Ashfall Cave (a suggestion)', 'inside the volcano: up the steps on its face to the cave mouth (D); lava, boulders and an old fossil dig', (255, 140, 90)),
             ('Faraway Forest (G18)', 'a hidden gap between the trees on the forest\'s north edge, behind the Power Tree (F); shut until G16 is done', (230, 140, 230))]
    for i, (t, s_, col) in enumerate(boxes):
        y = by + i * 92; d.rounded_rectangle((bx, y, bx + 560, y + 80), 10, fill=(255, 255, 255), outline=col, width=4)
        d.text((bx + 14, y + 8), t, font=f, fill=K.INK); K.paragraph(d, bx + 14, y + 36, s_, fs, 530, K.MUTED, 1.25)
    ky = fy + fo.height + 140
    for i, (t, s_) in enumerate([('clear', 'the camp, the coral beach, the village'), ('sun (S)', 'the mirage band of trees fades: the Giant Stump (3) and the dead trees'),
                                 ('rain (R)', 'the gully floods: Surf up it to the Power Tree (2) and the hidden way north (F)'),
                                 ('hail (H)', 'the lagoon freezes: slide past its rocks to the Cursed Shrine (4), the Strange Cave and the Power Spot (5)')]):
        d.text((fx, ky + i * 48), t, font=K.font(17, True), fill=K.INK); K.paragraph(d, fx + 90, ky + i * 48, s_, fs, fo.width - 90, K.MUTED, 1.25)
    return im


# ---------------------------------------------------------------- the sheets
def sheet_route():
    s = K.Sheet('G15  Holon: how the places join', 'thumbnails at a third of game scale. The village is on its own tileset now, so it joins the forest and the lake through gatehouses', W)
    s.pic(route()); s.save(OUT('g15_0_route.png'))


def sheet_forest():
    FW = 2960
    s = K.Sheet('G15  Mirage Forest, sprawling (round 4)', 'the owner: "more sprawling and windy ... split it up into more maps". One forest of 160 x 112 cut into four '
                'maps of 80 x 56, all gTileset_General_Holon + gTileset_Holon. Whole at game scale, then crops at x2. Every landmark is round 3\'s, moved whole', FW)
    pics = {w: F.picture(w, s=2, maps=False)[0] for w in ('clear', 'sun', 'rain', 'hail')}
    hail_way = pics['hail'].copy(); K.arrow(hail_way, F.ICE_WAY, 2)
    s.pic(F.picture('clear', s=1)[0], 'Dashed white: the four maps\' edges. 2 Power Tree  3 Giant Stump  4 Cursed Shrine  5 Power Spot  6 the volcano\'s crater  '
          '7 Strange Cave way out  A the Adventurer\'s camp  L the landing  V the gatehouse to the village  S R H where sun, rain and hail open a way  '
          'F the hidden way into the Faraway Forest  D the way into the volcano\'s dungeon. "Windy" is read as winding: two trails, each about four times as long '
          'as round 3\'s, every other stretch between grassy verges, with glades off them and six dead-end clearings (an item, a pond, a Bug Catcher, a meadow).')
    sizes, joins, corner, _ = F.seams(); bl, ot = F.cost()
    J = {('SW', 'NW'): 'the north trail', ('SW', 'SE'): 'the south trail, a glade, and the sea by Surf', ('NW', 'NE'): 'the north trail and a glade',
         ('SE', 'NE'): 'the south trail and a glade'}
    s.cols([('The four maps', '; '.join('%s: %s, %d x %d, (w+15) x (h+14) = %d' % (k, F.MAP_NAMES[k], *sizes[k][0], sizes[k][1]) for k in ('SW', 'NW', 'NE', 'SE')) +
             '. Each fits under 10240. SW keeps today\'s map, so Stern still lands on it; the other three are new, in gMapGroup_Holon (15 maps today).'),
            ('The joins', 'Four connections, each drawn from one forest, so both sides of a join match square for square (the game loads 7 squares past an edge): '
             + '; '.join('%s to %s: %s' % (a, b, J[a, b]) for a, side, b, ax, v in joins) + '. The corner where all four meet is trees for 8 squares round (checked), '
             'as Gen 3 draws no map across a corner.'),
            ('What moves (for G14 and G18)', 'Stern lands at SW (5,28) (round 3: (5,44), today (5,36)); Stern stands at (3,28) and his ship at (1,28), the jetty on '
             'rows 28-29. The gatehouse door is NE (76,26); the hidden way to the Faraway Forest NE (22,0); the volcano\'s cave mouth NE (77,8). The Strange Cave '
             'joins NW (16,10) to NW (52,18).'),
            ('Cost', 'No new tiles or metatiles: every piece is round 3\'s, in gTileset_Holon. Block data %d bytes more than today\'s map, and about %d for three '
             'map headers, borders, events, scripts and the connections: about %.0f KiB in all, under 3%% of the 1.2 MiB left. The four maps share one map section; '
             'so one preview covers all four (the owner: Mirage Forest, Holon Lake and the volcano each get one once built). The weather var is read on all four; only NW (the lagoon) and NE (the gully, the mirage '
             'band) swap squares.' % (bl, ot, (bl + ot) / 1024))], 15)
    s.head('What each weather opens, the volcano and the hidden way (crops of the same forest)')
    s.row([K.frame(crop(pics['sun'], 122, 8, 141, 27, 2), 'sun: the mirage band thins to grass'), K.frame(crop(pics['rain'], 90, 0, 108, 31, 2), 'rain: the gully floods, the way north'),
           K.frame(crop(hail_way, 8, 6, 27, 27, 2), 'hail: slide past the rocks to the shrine')],
          ['The trees at S are a mirage: in sun they are grass and the hills open, with the Giant Stump and the dead trees.',
           'Dry, the gully is three ledges you can only jump down. In rain it fills and you Surf up it to the Power Tree. Behind the tree, '
           'one gap in the north edge\'s trees (dashed) is the way into the Faraway Forest: their tops are drawn over it, so it looks like the rest.',
           'In hail the lagoon freezes, with six rocks frozen into it. You slide until a rock, the trees or a shore stops you, and the north shore is trees '
           'but for one square under the shrine. The way (yellow) is seven slides: up, left, down, right, down, left, up. Nobody can be stuck on the ice. '
           'The nudge (the Adventurer, when you ask for hail): "Out on the ice, start from the shrine and work back."'], gap=30)
    s.row([K.frame(crop(pics['clear'], 126, 0, 159, 29, 2), 'the volcano, after Mt. Chimney, and the way up')],
          ['General\'s mountain rock in terraces climbing to the north-east corner, with Mt. Chimney\'s own crater on the summit. The way up: a gap in the trees '
           'at its foot, three flights of steps, and a cave mouth (D) under the summit, the way into Ashfall Cave (g15_7_volcano.png). '
           'The gatehouse to the village is Timah City\'s, its door in its west end on the road.'])
    s.text('Checked by forest.py check: in every weather the gatehouse is reached from the landing by both trails and nobody can be shut in anywhere (ice slid as '
           'the game slides it); each gate opens only in its own weather; every dead end is reached. Ledges are jumped south only. The Strange Cave joins the '
           'Cursed Shrine\'s door to the Power Spot\'s mound.', 16, col=K.MUTED)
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


def sheet_volcano():
    import volcano as VO
    s = K.Sheet('G15  The volcano\'s dungeon: Ashfall Cave, five floors, with Heatran at its heart', 'the owner asked for a path up the volcano to a dungeon, and Heatran in its '
                'depths (26 Dec), then for several floors with bigger winding rooms. Its name and the Trainers and wild Pokemon are proposals. Game scale x3', W)
    fo = F.picture('clear', s=2, maps=False)[0]
    s.row([K.frame(crop(fo, 136, 0, 159, 25, 2), 'the way up, from the road to the cave mouth (D)')],
          ['From the road below the volcano: through a gap in the trees, up three flights of steps, along the top terrace to the cave mouth. Checked by '
           'forest.py check: reached in every weather, and nobody is shut in.'])
    r = VO.solve(VO.ROWS, VO.BOULDERS, VO.ENTRANCE, VO.GOAL_ROW); dead = VO.solve.dead
    paths, filled = VO.trails(r[3]); cols = VO.columns()
    r1 = VO.solve(VO.B1F, VO.B1F_BOULDERS, VO.B1F_UP, VO.B1F_GOAL); dead1 = VO.solve.dead; p1, f1 = VO.trails(r1[3], VO.B1F)
    def fl(n, filled_=None, extra=(), arrows=()):
        ids_, col_, d_, room_, people_, w_ = VO.floor(n, filled=filled_); im_ = K.scale(VO.pic(ids_, d_, list(people_) + list(extra)), 3)
        for p_, c_ in arrows: K.arrow(im_, p_, 3, col=c_)
        return im_, room_
    sizes = {n: (fl(n)[1].w, fl(n)[1].h) for n, _ in VO.FLOORS}
    s.head('%s: five floors down to the volcano\'s heart (the owner, 26 Dec: several floors, bigger winding rooms, black round them; layout approved)' % VO.NAME)
    s.text('All on gTileset_General + one copy of gTileset_Cave (brown rock, the cave\'s own lava). ' + '; '.join('%s %d x %d, %s' % (n, *sizes[n], t) for n, t in VO.FLOORS) +
           '. Each room\'s rock fades into the cave\'s own black (vanilla\'s fill, no new tile), so the floors read as winding caves, not boxes. '
           'Wild Pokemon (proposed, no Fossil Pokemon, the owner): Slugma, Magcargo, Numel, Torkoal on the rough ground.', 16, col=K.MUTED)
    w1 = VO.floor_walk('1F'); w2 = VO.floor_walk('B2F')
    s.row([K.frame(fl('1F')[0], '1F: the mouth, a long winding cave')],
          ['In from the volcano at the foot (the white mat), round a pillar of rock to the ladder down in the far corner; a pocket off the south side has an item. '
           'A Hiker by the door gives the nudge for the boulders below: "Every boulder has one place it belongs." A Black Belt and a Camper (Trainers, proposed). '
           'Checked: the ladder and everyone reached from the door (%d squares).' % w1[2]])
    s.row([K.frame(fl('B2F')[0], 'B2F: bigger still, lava in its bends')],
          ['Down the ladder at the west end, the way winds east, south round a long tongue of rock and back up to the ladder down in the north-east. '
           'Three strips of lava sit in its bends (not a puzzle). An item in a nook up north; a Black Belt, a Hiker and a Picnicker. Checked: %d squares, the '
           'ladder and everyone reached.' % w2[2]])
    a1, _ = fl('B1F', arrows=[(p_, (255, 230, 90)) for p_ in p1], extra=[(VO.B1F_UP[0], VO.B1F_UP[1] - 1, 'player')])
    b1, _ = fl('B1F', filled_=f1, extra=[(VO.B1F_DOWN[0] + 1, VO.B1F_DOWN[1], 'player')])
    s.row([K.frame(a1, 'B1F as you find it: the first boulder, its way in yellow'), K.frame(b1, 'B1F solved: one stepping stone')],
          ['One boulder, one river. The far bank opens at one square, so the boulder must go in just there, and rocks on the floor mean it is worked round to it '
           '(%d pushes). Push it in anywhere else and it is gone: go up the ladder and down again and the floor is as it was (%d such dead ends; nobody is ever '
           'locked in).' % (r1[0], dead1), 'Across the stone, up to the ladder down to B2F.'], gap=40)
    st = K.scale(VO.pic(VO.build(2)[0], VO.build(2)[2], [(x, y, 'boulder') for x, y in VO.BOULDERS] + [(7, 12, 'player'), (VO.FOSSIL[0], VO.FOSSIL[1], 'ball')]), 3)
    for p, col in zip(paths, ((255, 230, 90), (120, 220, 255))): K.arrow(st, p, 3, col=col)
    bb = VO.build(2, filled=filled); so = K.scale(VO.pic(bb[0], bb[2], [(7, 3, 'player'), (VO.FOSSIL[0], VO.FOSSIL[1], 'ball')]), 3)
    s.row([K.frame(st, 'B3F as you find it: two boulders, yellow then blue'), K.frame(so, 'B3F solved: two stepping stones')],
          ['Round 3\'s room, now with a second boulder\'s worth of puzzle after B1F\'s one. Two rivers; only one square of the near river will do: the far west '
           'one, the only place from which the second boulder can still be worked up into the far river. %d pushes.' % r[0],
           'At the end, an old dig in the ash with a fossil for Eight Island\'s Lab (an item: no Fossil Pokemon live in the cave), and a hole in the floor down '
           'to Heatran\'s chamber (B4F).'], gap=40)
    s1 = VO.build(1, filled=filled); s2 = VO.build(2, filled=filled); fx, fy = filled[0]
    pair = Image.new('RGB', (16 * 6 * 2 + 24, 16 * 6), K.BG)
    for i, (ids_, d_) in enumerate(((s1[0], s1[2]), (s2[0], s2[2]))): pair.paste(K.scale(VO.pic([[ids_[fy][fx]]], d_), 6), (i * (16 * 6 + 24), 0))
    trio = Image.new('RGBA', (16 * 6 * 3 + 48, 16 * 6), K.BG); bs = K.scale(K.sprite('boulder'), 6); trio.paste(bs, (0, 0), bs)
    trio.paste(pair, (16 * 6 + 24, 0))
    s.row([K.frame(trio, 'boulder; sunk: V1, V2')], [''])
    s.text('The sunk boulder. The owner (26 Dec): the stepping stones look like the Strength boulders sunk in the lava. Left: the game\'s own boulder (misc/pushable_boulder), '
           'pixel for pixel. Its top shows above the lava line in its own colours (npc_1\'s, put in palette 06\'s free slots 12-14, so it costs no palette). '
           'V1 cuts it straight across. V2: it sits lower, the lava line curves round its front (3/4 view), it darkens with the heat just above the line, a dark '
           'crust where they meet, the lava glowing along it, and bits of crust drifting off.', 16, col=K.MUTED)
    # the deep chamber: Heatran, woken by the Magma Stone (the owner, 26 Dec)
    reach_h, _ = VO.deep_walk(); hx, hy = VO.HEATRAN_AT
    bare = VO.deep(2); bp = K.scale(VO.pic(bare[0], bare[2], [(hx, hy + 2, 'player')]), 3)
    risen = K.scale(VO.pic(bare[0], bare[2], [(hx, hy, 'heatran'), (hx, hy + 2, 'player')]), 3)
    s.head('Deep in the volcano: Heatran and the Magma Stone (the owner\'s picks, 26 Dec: stone V2, Lv 75, the stone only, comes back)  %s B4F, 20 x 17, the same tileset' % VO.NAME)
    s.row([K.frame(bp, 'B4F as you find it: two footprints on the island'), K.frame(risen, 'with the Magma Stone: Heatran rises onto them')],
          ['Past B3F\'s stepping stones, a hole in the dig\'s floor (left of the dig) drops to the volcano\'s heart: a lake of lava and a causeway '
           'out to an island with two great footprints sunk in it. Without the stone, A on them says: "%s" That is the one nudge.' % VO.FOOTPRINT_TEXT,
           'Holding the Magma Stone, A on the footprints: "%s" Heatran rises onto them and battles (Lv %d). Checked: the footprints can be faced from the square '
           'below them, and the ladder is always there to go back up.' % (VO.STONE_TEXT, VO.HEATRAN_LEVEL)])
    s.head('Mt. Drake B1F: the Magma Stone where Heatran stands today (gTileset_General + gTileset_DrakeVents, unchanged)')
    s.row([K.frame(K.scale(VO.drake(False), 3), 'today: Heatran on the top island'), K.frame(K.scale(VO.drake(True), 3), 'proposed: the Magma Stone in its place')],
          ['Today Heatran (Lv 72) stands at (19,4), asleep until Matt is beaten, as Tiksi phase 10 left it.',
           'Heatran leaves Mt. Drake; the Magma Stone lies at (19,4), taken with A (one flag, claimed from the free list). Hroar\'s line on the middle island, '
           '"something in the middle that the fire walks round", now points at it. Only the Heatran object and its script change; the vents, Trainers and items stay.'])
    st = Image.new('RGBA', (16 * 6 * 2 + 24, 16 * 6), K.BG)
    for i in (1, 2): st.paste(K.scale(VO.stone_ow(i), 6), ((i - 1) * (16 * 6 + 24), 0), K.scale(VO.stone_ow(i), 6))
    ic = Image.new('RGBA', (24 * 4 * 2 + 24, 24 * 4), K.BG)
    for i in (1, 2): ic.paste(K.scale(VO.stone_icon(i), 4), ((i - 1) * (24 * 4 + 24), 0), K.scale(VO.stone_icon(i), 4))
    fp = Image.new('RGBA', (16 * 6 * 2 + 24, 16 * 6), K.BG)
    for i in (1, 2):
        dd = VO.deep(i); fp.paste(K.scale(VO.pic([[dd[0][hy][hx]]], dd[2]), 6), ((i - 1) * (16 * 6 + 24), 0))
    s.row([K.frame(fp, 'footprints: V1, V2'), K.frame(st, 'stone: V1, V2 (picked)'), K.frame(ic, 'icon: V1, V2 (picked)')],
          ['One new metatile on B4F, in gTileset_Cave\'s palette 06: two clawed prints, the hollow\'s top in shadow, its far lip lit.',
           'An object 16 x 16 with its own palette, as the Holon sphere has: dark crust, the molten heart showing through its cracks.',
           'The Meteorite\'s own icon recoloured, its veins glowing (V2 adds a white-hot heart). No new drawing.'])
    s.cols([('The item (the owner: settled)', '%s, id %d (%s). Key item, kept after Heatran (not used up). Bag text, the owner\'s, in the Bag\'s three '
             'lines: "%s". G13\'s 739, G17\'s 737 and G8\'s 732 are untouched.' % (VO.STONE_ITEM[0], VO.STONE_ITEM[1], VO.STONE_ITEM[2], ' / '.join(VO.BAG_TEXT))),
            ('The battle (the owner: Lv 75, comes back)', 'Heatran Lv %d, as Merapura and Deoxys\'s Normal Form; a Legendary battle like the others. Caught: FLAG_CAUGHT_HEATRAN (carried over from Mt. Drake), and the island keeps only its '
             'footprints. Beaten or run from: it sinks back into the rock, and rises again the next time you hold the stone at the footprints. The stone is kept, '
             'not used up.' % VO.HEATRAN_LEVEL),
            ('The trigger (the owner: the stone only)', 'Holding the Magma Stone at the footprints is all it takes; no Faba condition. The stone itself waits on '
             'Matt (Mt. Drake B1F opens only after him). The cave, puzzle and fossil are open from your first day on Holon.'),
            ('Who builds it', 'G15 builds the volcano and, in the same commit, the Mt. Drake change: Heatran\'s object and script out, the stone and its flag in, '
             'the item added, so there is never a game with no Heatran or two of them. The G10/G14 session (it owns Tiksi) has been told.')], 15)
    bud = __import__('caves').budget(VO.tileset(2))
    assert cols == [5], cols
    s.text('Checked by volcano.py check: on B3F %d states the player can bring about; from %d of them the dig can no longer be reached (go up and down again and the '
           'floor is as it was), and on neither puzzle floor is the way back lost, even by pushing: a sunk boulder\'s top takes no other boulder, so a stepping stone is never blocked. '
           'Budget, the five floors\' one tileset: %d tiles (%d free), %d metatiles (%d free), %d new (the lava banks, the sunk boulders, the footprints). '
           'A boulder pushed onto lava needs a script that removes it and sets the stepping stone (Emerald has no such tile): the owner says fine to add.'
           % (r[1], dead, bud['tiles'], bud['tiles_free'], bud['metas'], bud['metas_free'], bud['new_metas']), 16, col=K.MUTED)
    s.save(OUT('g15_7_volcano.png'))


NOTES = None                                                     # filled in from notes.py


def sheet_notes():
    import notes
    s = K.Sheet('G15  Notes: tilesets, budgets and the owner\'s choices', 'nothing here is installed', W)
    for kind, *rest in notes.page():
        getattr(s, kind)(*rest)
    s.save(OUT('g15_6_notes.png'))


if __name__ == '__main__':
    which = sys.argv[1:] or ['route', 'forest', 'village', 'lake', 'caves', 'art', 'volcano', 'notes']
    for w in which: globals()['sheet_' + w]()
