"""G15: every piece Holon's outdoor maps would add, packed as an install would pack them, so the counts on the sheets are real.
  build(v)          gTileset_Holon, now only for Mirage Forest and Holon Lake
  build_village(v)  gTileset_HolonVillage, a pruned copy of gTileset_Holon for the village alone (the owner's pick, 25 Dec)
v=1 the first pass, v=2 the V2 art, v=3 the detail pass on the dead trees and the Power Tree.

gTileset_Holon's palettes: 06 Holon's blue-grey rock (its two unused greys become glow blues) and 07 its browns and drained greens stay;
09-12 held only Fortree leftovers no Holon map draws, and pruning those frees them:
  09  vanilla Lavaridge 06: the crater's lava      10  vanilla Lavaridge 10: the crater's rock
  11  (free)                                       12  Tiksi Snow's 08 (pack ice) with coral pinks in its four spare colours
gTileset_HolonVillage's: 09 Rustboro's 08 (paving, lamps), 10 Rustboro's 10 (the stone-brick house and the fountain).
"""
import copy
from PIL import Image
import hr, kit as K
import art as A
import gates as G

RUST = lambda: hr.pair_of('gTileset_General', 'gTileset_Rustboro')                    # noqa: E731
SNOW = lambda: hr.pair_of('gTileset_General_Tiksi', 'gTileset_TiksiSnow')              # noqa: E731

# Rustboro City's own pieces (vanilla, read from LAYOUT_RUSTBORO_CITY before the Hoenn maps were deleted)
HOUSE = [[0x224, 0x225, 0x225, 0x225, 0x226], [0x236, 0x23E, 0x23E, 0x23E, 0x237], [0x22C, 0x22D, 0x22D, 0x22D, 0x22E],
         [0x214, 0x242, 0x217, 0x242, 0x216], [0x21C, 0x21D, 0x21F, 0x21D, 0x21E]]                # 5 x 5, door (2, 4)
LAMP = [[0x212], [0x21A]]
PAVE = 0x2BB
WALK = dict(nw=0x2F8, n=0x2F9, ne=0x2FA, sw=0x308, s=0x309, se=0x30A, w=0x300, e=0x302)
FOUNTAIN = [[0x338, 0x339, 0x33A], [0x340, 0x341, 0x342], [0x348, 0x349, 0x34A]]
ICE = dict(sheet=0x391, floe=(0x39E, 0x39F), small=0x3A0, pack=(0x3A1, 0x3A2))
HOLON_GREENS = [(184, 216, 200), (144, 200, 168), (104, 176, 136), (72, 160, 112)]       # Holon's grass, palette 02 of General_Holon


def ice_palette():
    p = [tuple(c[:3]) for c in SNOW().s.pals[8]]
    p[5], p[6], p[14], p[15] = A.CORAL[0], A.CORAL[1], A.CORAL[2], A.CORAL[3]
    return p


CRATER_SRC = 'secondary/lavaridge'                         # vanilla Lavaridge (read from git), Mt. Chimney's crater
LAVA, LAVA_BUBBLE = 0x2BD, 0x21C


def crater(w=10, h=5):
    """Mt. Chimney's crater as a w x h block of vanilla Lavaridge metatiles: its north wall's foot along the top, the walls down the
    sides, lava inside, the lip of rock along the bottom"""
    rows = [[0x21B] + [0x279] * (w - 2) + [0x21D]]
    for j in range(h - 2): rows.append([0x31C] + [LAVA_BUBBLE if (i * 5 + j * 3) % 7 == 0 else LAVA for i in range(w - 2)] + [0x289])
    rows.append([0x215] + [0x3A3] * (w - 2) + [0x213])
    return rows


def build(v=3, greens=True):
    """gTileset_Holon for Mirage Forest and Holon Lake (the village has its own, build_village). v=3: the detail pass on the dead
    trees and the Power Tree; every other piece is V2 there"""
    S = K.holon_set(prune=True, maps=K.WILD); P = {}
    w = min(v, 2)
    S.palette(12, ice_palette(), 'pack ice (Tiksi Snow 08) + coral')
    sn = SNOW(); im = {8: 12}
    P['ice'] = {k: (tuple(S.copy(sn, m, im, 'ice') for m in vv) if isinstance(vv, tuple) else S.copy(sn, vv, im, 'ice')) for k, vv in ICE.items()}
    # a rock frozen into the lagoon: the ice sheet with Holon's small rock (its top layer) on it, no new tiles. The same square in
    # every weather, so the weather swap leaves the rocks alone
    sh, rk = S.pair.meta(P['ice']['sheet']), S.pair.meta(K.ROCKS['small'])
    P['ice_rock'] = S._meta(list(sh[:4]) + list(rk[4:]), 0x1000, 'ice', 'rock in the ice')
    P['stump'] = S.piece('stump', A.giant_stump(w).rgba(A.H7), 7, under=K.GRASS, group='Giant Stump')
    P['tree'] = S.piece('tree', A.power_tree(v).rgba(A.H7), 7, under=K.GRASS, group='Power Tree')
    P['dead'] = [S.piece('dead%d' % k, A.dead_tree(v, k).rgba(A.H7), 7, under=K.GRASS, group='dead trees') for k in (1, 2)]
    ip = ice_palette()
    P['coral_sand'] = [S.add_rgba('coral_s%d' % k, A.coral(w, k).rgba(ip), 12, under=K.SAND, group='coral', replace_top=True) for k in (1, 2)]
    P['coral_sea'] = [S.add_rgba('coral_w%d' % k, A.coral(w, k + 4, wet=True).rgba(ip), 12, under=K.SEA, group='coral') for k in (1, 2)]
    # the dome's way in: the plaque column (0x36D over 0x36E) redrawn with an opening
    dome = Image.new('RGBA', (16, 32)); dome.alpha_composite(S.img(0x36D), (0, 0)); dome.alpha_composite(S.img(0x36E), (0, 16))
    dome.alpha_composite(A.dome_door(w).rgba(A.H6), (0, 0))
    P['dome_door'] = [S.add_rgba('dome_door_%d' % k, dome.crop((0, k * 16, 16, k * 16 + 16)), 6, group='dome doorway') for k in (0, 1)]
    # a tuned pillar: Holon's pillar (0x35E-0x360, top layer, over the lake) with its band of light
    S.s.pals[6] = [tuple(c) for c in A.H6G]                            # Holon 06: its two unused greys become glow blues
    band = A.pillar_band(w).rgba(A.H6G)
    P['pillar_lit'] = []
    for k, m in enumerate((0x35E, 0x35F, 0x360)):
        t = S.top_rgba(m); t.alpha_composite(band.crop((0, k * 16, 16, k * 16 + 16)))
        P['pillar_lit'].append(S.add_rgba('pillar_lit_%d' % k, t, 6, under=m, replace_top=True, covered=S.pair.attr(m) >> 12 == 1, group='tuned pillar'))
    # the volcano's crater, Mt. Chimney's own (its slopes are General's mountain rock, which costs nothing)
    lav = hr.old_pair(CRATER_SRC)
    P['crater'] = S.copies(lav, crater(), {6: 9, 10: 10, 7: 11}, 'volcano crater')
    P['lava_floor'] = S.copies(lav, [[0x271, 0x27F]], {10: 10}, 'volcano crater')[0]
    # the gatehouse to the village (Timah City's, its door in its west end)
    P['gate'], P['gate_door'] = G.add(S, 'ew_west')
    P['gate_ns'], P['gate_ns_door'] = G.add(S, 'ns_front')
    return S, P


def build_village(v=2, greens=True):
    """gTileset_HolonVillage: a copy of gTileset_Holon keeping only what the village places, with the stone-brick town added"""
    S = K.Set(hr.holon_pair(), K.holon_keep(K.TOWN, art=False) | set(range(0x370, 0x3A0)), 'gTileset_HolonVillage'); P = {}   # + the gatehouse kit
    r = RUST()
    if greens and v >= 2:
        r8 = [tuple(c[:3]) for c in r.s.pals[8]]; r8[11:15] = HOLON_GREENS; S.palette(9, r8, 'town paving (Rustboro 08, Holon greens)')
        r = _repal(r, 8, r8)
    pm = {8: 9, 10: 10, 11: 9}
    P['house'] = S.copies(r, HOUSE, pm, 'stone house')
    P['lamp'] = S.copies(r, LAMP, pm, 'street lamp')
    P['pave'] = S.copies(r, [[PAVE]], pm, 'paving')[0][0]
    P['walk'] = {k: S.copies(r, [[m]], pm, 'paving')[0][0] for k, m in WALK.items()}
    P['fountain'] = S.copies(r, FOUNTAIN, pm, 'fountain', loose={11})      # its paving's few cream squares in the main paving colours
    P['gate'], P['gate_door'] = G.add(S, 'ew_east')
    return S, P


def _repal(pair, n, colours):
    """the same tileset pair with palette n swapped (for the colour pass)"""
    p = copy.copy(pair); s = copy.copy(pair.s); s.pals = list(pair.s.pals); s.pals[n] = colours; p.s = s
    return p


def costs(S):
    """[(piece, tiles, metatiles)] in the order they were added"""
    return [(g, *S.cost(g)) for g in S.groups]


if __name__ == '__main__':
    for v in (1, 2):
        S, P = build(v)
        print('V%d' % v, S.report())
        for g, t, m in costs(S): print('   %-18s %3d tiles %3d metatiles' % (g, t, m))
