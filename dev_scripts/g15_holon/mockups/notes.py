"""The G15 notes page (g15_6_notes.png), as items for kit.Sheet: (kind, args...)."""
import pieces as PC, village as V, caves as C


def page():
    S, P = PC.build(2)
    V.grey_soil(S); V.lamp(S, P)                                  # the village's two extras, so the count is the whole set
    r = S.report()
    groups = [(g, *S.cost(g)) for g in S.groups]
    cave = {k: C.budget(d) for k, d in (('crystal cave', C.crystal_cave()[2]), ("dragons' hollow", C.hollow()[2]), ('Strange Cave', C.strange_cave()[2]))}
    out = []
    out.append(('head', 'Tilesets and budgets'))
    out.append(('cols', [
        ('Mirage Forest, Holon Village, Holon Lake',
         'All three stay on gTileset_General_Holon + gTileset_Holon, as today. gTileset_Holon has 416 metatiles and 512 tile slots. Pruning the Fortree leftovers '
         'that no Holon map draws frees palettes 09-12 and about 300 tiles. With every V2 piece on these sheets added: %d new tiles (%d left below the door frames), '
         '%d new metatiles (%d left), palettes 09 town paving, 10 stone house, 11 the Lasting Flame, 12 pack ice + coral (none left). Holon 06\'s two unused greys '
         '(3, 4) become the glow blues of the tuned pillars.' % (r['tiles_new'], r['tiles_free'], r['metas_new'], r['metas_free'])),
        ('Per piece (tiles / metatiles)', '; '.join('%s %d / %d' % g for g in groups) + '.'),
        ('The three caves (new maps)',
         'Each is gTileset_General + its own copy of gTileset_Cave in new colours (the Tiksi cavern toolkit), new secondaries gTileset_HolonCrystal, '
         'gTileset_HolonHollow and gTileset_HolonStrange. ' + '; '.join('%s %d x %d: %d tiles (%d free), %d metatiles (%d free), %d new' % (
             k, *sz, b['tiles'], b['tiles_free'], b['metas'], b['metas_free'], b['new_metas']) for (k, b), sz in zip(cave.items(), ((32, 26), (32, 28), (30, 14)))) + '.'),
    ], 15))
    out.append(('cols', [
        ('Map sizes', 'Mirage Forest grows from 44 x 48 to 72 x 60 ((72+15) x (60+14) = 6438, under 10240). The village (72 x 72) and the lake (72 x 52) keep their size. '
         'The forest still joins the village on its east edge, its road on rows 25-26 meeting the village road on rows 37-38 (offset -12, as today).'),
        ('What the mockups lean on', 'The village Mart and the Holon rocks, posts and bridges are drawn from the Z2 repair (1353b6de6d), now on dev as aca27fd8d7; dev\'s Holon '
         'files match it. Metatile behaviours are written from the enum order and need checking with the compiler at install: MB_ICE 32, MB_JUMP_SOUTH 59, MB_WALK_* 64-67, '
         'MB_SLIDE_* 68-71, MB_NON_ANIMATED_DOOR 96. The volcano\'s smoke is an object with its own palette, not tiles. Stern\'s ship sprite is G14\'s.'),
        ('Rules kept', 'Reused first: Rustboro\'s house, lamp, paving and fountain, Tiksi\'s ice, the cave toolkit, Holon\'s own rocks and domes. Every new piece has a V1 and a V2. '
         'No black outlines. Every puzzle is checked so that nobody is ever shut in. Each nudge is one short line. Nothing is installed.'),
    ], 15))
    out.append(('head', 'The owner\'s choices'))
    out.append(('cols', [
        ('1. Dead trees', 'The 25 December brief asks for dead trees in Mirage Forest; an earlier Holon review (dev_scripts/voyages/build_review.py) said "no dead trees". '
         'The mockup has eight in the sunny NE corner, round the Giant Stump. Keep them, or swap them for Holon\'s drained trees?'),
        ('2. The way into the Faraway Forest (G18)', 'A: through the Giant Stump\'s hollow (one square, only reached in sun). B: a gap north of the Power Spot (hail). '
         'Either stays shut until after G16.'),
        ('3. The ice', 'Hail freezes the lagoon to a sheet you walk on (MB_ICE in the mockup, so you slide). Sliding, or plain walking?'),
        ('4. Village houses', 'Rustboro\'s grey stone-brick house (drawn), or its tan one. V2 or V1 colours on the paving (V2 takes its greens down to Holon\'s).'),
    ], 15))
    out.append(('cols', [
        ('5. The village\'s tileset', 'A (drawn): seamless, all on gTileset_Holon. B: the village gets its own secondary, joined to the forest and the lake through the two '
         'unused gateways (HolonVillage_HolonMirageForest_Gateway, HolonVillage_HolonLake_Gateway), which frees room in gTileset_Holon but adds two gatehouses.'),
        ('6. The lake puzzle', 'Three pillars tuned strongest first (drawn), one per Tower machine. Or five pillars round the sphere, which makes the order harder.'),
        ('7. Pruning', 'Free palettes 09-12 by dropping the Fortree leftovers no Holon map draws (needed for everything here). Any objection?'),
        ('8. Smoke', 'The volcano\'s smoke as a two-frame object (drawn), or no smoke.'),
    ], 15))
    return out
