"""The G15 notes page (g15_6_notes.png), as items for kit.Sheet: (kind, args...)."""
import pieces as PC, village as V, caves as C


def page():
    S, P = PC.build(3); r = PC.costs(S); rep = S.report()
    SV, PV = PC.build_village(2); V.grey_soil(SV); V.lamp(SV, PV); rv = SV.report(); gv = PC.costs(SV)
    cave = {k: C.budget(d) for k, d in (('crystal cave', C.crystal_cave()[2]), ("dragons' hollow", C.hollow()[2]), ('Strange Cave', C.strange_cave()[2]))}
    pals = lambda rp: ', '.join('%02d %s' % kv for kv in sorted(rp['pals'].items())) + ('; free: ' + ', '.join('%02d' % p for p in rp['pals_free']) if rp['pals_free'] else '')  # noqa: E731
    out = []
    out.append(('head', 'Tilesets and budgets'))
    out.append(('cols', [
        ('Mirage Forest and Holon Lake: gTileset_General_Holon + gTileset_Holon',
         'gTileset_Holon keeps what these two maps place, Holon\'s own art and its gatehouse kit; the Fortree leftovers and the village\'s pieces go. '
         'With every piece here: %d new tiles (%d left below the door frames), %d new metatiles (%d left). Palettes: %s. Holon 06\'s two unused greys (3, 4) become '
         'the glow blues of the tuned pillars.' % (rep['tiles_new'], rep['tiles_free'], rep['metas_new'], rep['metas_free'], pals(rep))),
        ('Holon Village: gTileset_General_Holon + gTileset_HolonVillage (new)',
         'A copy of gTileset_Holon keeping only what the village places and the gatehouse kit, plus the stone-brick town: %d new tiles (%d left), %d new metatiles '
         '(%d left). Palettes: %s.' % (rv['tiles_new'], rv['tiles_free'], rv['metas_new'], rv['metas_free'], pals(rv))),
        ('Per piece (tiles / metatiles)', 'Forest and lake: ' + '; '.join('%s %d / %d' % g for g in r) + '. Village: ' + '; '.join('%s %d / %d' % g for g in gv) + '.'),
    ], 15))
    out.append(('cols', [
        ('The three caves (new maps)',
         'Each is gTileset_General + its own copy of gTileset_Cave in new colours (the Tiksi cavern toolkit): gTileset_HolonCrystal, gTileset_HolonHollow, '
         'gTileset_HolonStrange. ' + '; '.join('%s %d x %d: %d tiles (%d free), %d metatiles (%d free), %d new' % (
             k, *sz, b['tiles'], b['tiles_free'], b['metas'], b['metas_free'], b['new_metas']) for (k, b), sz in zip(cave.items(), ((32, 26), (32, 28), (30, 14)))) + '.'),
        ('Maps and joins', 'Mirage Forest becomes four maps of 80 x 56 ((80+15) x (56+14) = 6650 each, under 10240), joined at their edges: today\'s map '
         '(the landing, SW) and three new ones; about 35 KiB in all, no new tiles. The village (72 x 72) and the lake (72 x 52) keep '
         'their size. Their two connections go: the forest reaches the village through HolonVillage_HolonMirageForest_Gateway and the village the lake through '
         'HolonVillage_HolonLake_Gateway. Both exist already, and nothing warped to them before. The gatehouses outside are Timah City\'s, Route 302\'s and South '
         'Tosa Reserve\'s, cut from those maps.'),
        ('What the install has to check', 'Metatile behaviours written from the enum order: MB_ICE 32, MB_JUMP_SOUTH 59, MB_NON_ANIMATED_DOOR 96. The hidden way '
         'needs tree tops drawn over a walkable square (covered layer) and a flag after G16. The crater is copied from vanilla Lavaridge (read from git, as this game\'s '
         'Lavaridge has changed); its primary tiles that General no longer has are copied into gTileset_Holon. Stern\'s ship sprite is G14\'s.'),
    ], 15))
    out.append(('head', 'The owner\'s picks (25 December), as drawn'))
    out.append(('cols', [
        ('Mirage Forest', 'The Lasting Flame is gone; its clearing stays. The dead trees and the Power Tree have a detail pass (V3). The way into the Faraway '
         'Forest is a hidden gap between the trees on the north edge, behind the Power Tree. In hail you slide on the frozen lagoon. The volcano is a big Mt. Chimney '
         'with its crater, and there is no smoke.'),
        ('Holon Village', 'Grey stone-brick houses, V2 paving. Its own tileset, joined to the forest and the lake by gatehouses.'),
        ('Holon Lake and gTileset_Holon', 'Three pillars, tuned strongest first. The old Fortree tiles are dropped.'),
    ], 15))
    out.append(('head', 'The owner\'s answers (26 December), as drawn'))
    out.append(('cols', [
        ('1. The way north', 'Fine as it is: behind the Power Tree, reached in rain.'),
        ('2. The lagoon', 'Rocks in the ice make the slide a puzzle: six rocks, one landing under the shrine, seven slides. Its own solution, one nudge, '
         'and nobody can be stuck on the ice (forest.py check). The rocks are Holon\'s small rock over the ice sheet: no new tiles, the same square in every weather.'),
        ('3. The volcano', 'A path up to a dungeon: three flights of steps to a cave mouth under the summit (g15_7_volcano.png). Nothing named a dungeon there, '
         'so Ashfall Cave, its lava-and-boulder puzzle and its fossil dig are G15\'s suggestion.'),
    ], 15))
    out.append(('head', 'The owner\'s round 3 changes (26 December), as drawn in round 4'))
    out.append(('cols', [
        ('The lava rocks', '"The rocks in the lava should look like the strength boulders submerged in lava": the game\'s own Strength boulder, its top above '
         'the lava line, V1 and V2 (g15_7_volcano.png). Its colours go in palette 06\'s free slots, so it costs no palette.'),
        ('Mirage Forest', '"More sprawling and windy ... split it up into more maps": four maps, two long winding trails (a loop), glades, six dead ends. '
         'Every landmark, puzzle and weather path is round 3\'s, moved whole (g15_1_forest.png).'),
        ('Moved squares', 'Stern\'s landing SW (5,28), Stern (3,28), ship (1,28); the gatehouse NE (76,26); the way north NE (22,0); the volcano cave NE (77,8).'),
    ], 15))
    out.append(('head', 'Still open'))
    out.append(('cols', [
        ('1. The dungeon itself', 'Ashfall Cave, as suggested: its name, the Fossil Pokemon in it, and the fossil at the dig for Eight Island\'s Lab. Or something else inside the volcano?'),
        ('2. How big', 'One room is drawn. Should it be one room, or several floors (the puzzle growing a boulder at a time)?'),
        ('3. Building the boulders', 'Emerald has no tile that swallows a boulder: a boulder pushed onto lava needs a small script or a new behaviour. Fine to add?'),
    ], 15))
    out.append(('cols', [
        ('4. Heatran and the Magma Stone (the owner\'s picks, 26 Dec)', 'Heatran moves to Ashfall Cave B1F. The Magma Stone (ITEM_MAGMA_STONE, 740, was Key to Room 2) '
         'lies on Mt. Drake B1F where Heatran stands today; held at the B1F footprints it wakes Heatran (Lv 75). Caught once (FLAG_CAUGHT_HEATRAN), back each '
         'visit if beaten or run from. The stone only, no Faba wake. Stone art V2. G15 builds both sides in one commit.'),
        ('5. Settled and still to check', 'Settled (the owner): the stone is kept after Heatran, and its Bag text is the owner\'s, cut to fit: "Found deep in Mt. / Drake. Warm '
         'to the / touch, as if burning." (the full sentence is 101 letters; the box takes about 63). The new forest maps get no preview. Still to check: the '
         'item\'s name, its id (740, was Key to Room 2), the footprints\' nudge.'),
        ('', ''),
    ], 15))
    return out
