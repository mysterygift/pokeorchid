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
        ('Maps and joins', 'Mirage Forest grows from 44 x 48 to 90 x 60 ((90+15) x (60+14) = 7770, under 10240). The village (72 x 72) and the lake (72 x 52) keep '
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
    out.append(('head', 'Still open'))
    out.append(('cols', [
        ('1. When the way north can be reached', 'The gap is behind the Power Tree, so you reach it in rain (Surf up the gully). Fine, or should it be reachable in any weather?'),
        ('2. The lagoon in hail', 'You slide straight across from shore to shore. Leave it like that, or put a few rocks in the ice so the slide becomes a small puzzle?'),
        ('3. The volcano', 'A backdrop you can\'t climb. Leave it like that, or open a path up for a later phase?'),
    ], 15))
    return out
