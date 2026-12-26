"""G19: Mt. Batok's wild Pokémon, weather and music, staged (nothing installed).

The owner approved the east side's levels, "Yes, 32 to 42", rising with the climb (25 Dec). The land tables keep the families
each cave has today, evolved where the levels have passed them. The water species, the west side's water levels, and the
weather and music were put to the owner on one sheet (mockups/g19_5_water_weather.png) and approved as drawn: "yep those
are fine" (25 Dec). stage.py writes OUTSIDE's weather and music into the outside maps' headers.

Writes, under staged/:
  wild_encounters.json   one entry per table (day and night), in src/data/wild_encounters.json's own shape; replace the
                         five old caves' entries and add the rest
  WILD.md                the same as text
and checks every species against include/constants/species.h and every level against the game's evolution data. Night tables
get Orchid's own +2 levels in the game (src/wild_encounter.c), so they carry the same levels as the day ones.

usage: .venv/bin/python -B dev_scripts/g19_batok/plan_a/wild.py
"""
import glob, json, os, re

BUILD = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(BUILD, '..', '..', '..'))
OUT = os.path.join(BUILD, 'staged')

# levels: (low, high) for the first ten land slots, the last two one higher, as Batok's tables today
LEVELS = {
    'MtBatok_East_1F': (32, 35), 'MtBatok_East_2F': (33, 36), 'MtBatok_East_3F': (34, 37), 'MtBatok_LowerFace': (35, 38),
    'MtBatok_East_4F': (36, 39), 'MtBatok_UpperFace': (37, 40), 'MtBatok_Crevice': (38, 41), 'MtBatok_Summit': (39, 41),
}
WEST_WATER = (30, 34)   # Surf needs Mo's Badge, so the west side's pools sit with Kantu Falls (Lv 28-34), not its own Lv 12-19

# twelve land slots, rarest last (rates 20 20 10 10 10 10 5 5 4 4 1 1); night: the same with a few swapped
LAND = {
    'MtBatok_East_1F': (['Golbat', 'Graveler', 'Machoke', 'Boldore', 'Dugtrio', 'Gurdurr', 'Carkol', 'Cufant', 'Dwebble', 'Onix', 'Krokorok', 'Gabite'],
                        {'Machoke': 'Swoobat', 'Cufant': 'Sableye'}),
    'MtBatok_East_2F': (['Golbat', 'Graveler', 'Lairon', 'Boldore', 'Magneton', 'Bronzong', 'Tinkatuff', 'Mawile', 'Excadrill', 'Naclstack', 'Metang', 'Varoom'],
                        {'Magneton': 'Swoobat', 'Mawile': 'Sableye', 'Varoom': 'Duskull'}),
    'MtBatok_East_3F': (['Golbat', 'Graveler', 'Boldore', 'Lairon', 'Machoke', 'Gurdurr', 'Carkol', 'Dugtrio', 'Krokorok', 'Onix', 'Gabite', 'Metang'],
                        {'Machoke': 'Swoobat', 'Dugtrio': 'Sableye', 'Metang': 'Duskull'}),
    'MtBatok_East_4F': (['Golbat', 'Boldore', 'Graveler', 'Lairon', 'Bronzong', 'Magneton', 'Carkol', 'Excadrill', 'Gabite', 'Metang', 'Coalossal', 'Pupitar'],
                        {'Magneton': 'Swoobat', 'Carkol': 'Sableye', 'Coalossal': 'Duskull'}),
    'MtBatok_Crevice': (['Golbat', 'Boldore', 'Lairon', 'Graveler', 'Gurdurr', 'Excadrill', 'Naclstack', 'Krokorok', 'Gabite', 'Metang', 'Pupitar', 'Garganacl'],
                        {'Gurdurr': 'Swoobat', 'Naclstack': 'Sableye', 'Garganacl': 'Dusclops'}),
    # outside: grass on the faces and the summit
    'MtBatok_LowerFace': (['Staravia', 'Gligar', 'Primeape', 'Graveler', 'Boldore', 'Swablu', 'Rockruff', 'Lairon', 'Skarmory', 'Hawlucha', 'Gogoat', 'Altaria'],
                          {'Staravia': 'Noctowl', 'Swablu': 'Murkrow', 'Rockruff': 'Absol'}),
    'MtBatok_UpperFace': (['Staraptor', 'Gligar', 'Primeape', 'Graveler', 'Altaria', 'Lairon', 'Lycanroc', 'Skarmory', 'Gogoat', 'Hawlucha', 'Absol', 'Aerodactyl'],
                          {'Staraptor': 'Noctowl', 'Altaria': 'Murkrow', 'Lycanroc': 'Lycanroc Midnight'}),
    'MtBatok_Summit': (['Staraptor', 'Altaria', 'Gogoat', 'Skarmory', 'Lycanroc', 'Primeape', 'Hawlucha', 'Absol', 'Graveler', 'Lairon', 'Aerodactyl', 'Shelgon'],
                       {'Staraptor': 'Noctowl', 'Primeape': 'Murkrow', 'Lycanroc': 'Lycanroc Midnight'}),
}

# water: Surf (rates 60 30 5 4 1) and the rods (old 70 30; good 60 20 20; super 40 40 15 4 1), day and night.
# Fresh mountain water: Kantu Falls' kind of river Pokemon, and the Lotad and Marill Meru speaks of in Faber's pools.
SURF_CAVE = (['Golbat', 'Wooper', 'Marill', 'Quagsire', 'Azumarill'], {'Marill': 'Lotad'})
SURF_CAVE_EAST = (['Golbat', 'Quagsire', 'Azumarill', 'Whiscash', 'Poliwhirl'], {'Azumarill': 'Lombre'})
SURF_OUT = (['Golduck', 'Azumarill', 'Lombre', 'Poliwhirl', 'Quagsire'], {'Golduck': 'Psyduck', 'Poliwhirl': 'Politoed'})
RODS = (['Magikarp', 'Goldeen', 'Barboach', 'Goldeen', 'Poliwag', 'Whiscash', 'Seaking', 'Poliwhirl', 'Basculin', 'Gyarados'],
        {'Goldeen': 'Poliwag', 'Seaking': 'Palpitoad', 'Basculin': 'Politoed'})
ROD_LEVELS = [(12, 17)] * 2 + [(18, 26)] * 3   # old and good rods as at Kantu Falls; super rod at the map's own levels
WATER = {   # which maps have surfable water (counted from the staged map.bin)
    'MtBatok_1F': SURF_CAVE, 'MtBatok_2F': SURF_CAVE, 'MtBatok_3F': SURF_CAVE,
    'MtBatok_East_1F': SURF_CAVE_EAST, 'MtBatok_East_2F': SURF_CAVE_EAST, 'MtBatok_East_3F': SURF_CAVE_EAST, 'MtBatok_East_4F': SURF_CAVE_EAST,
    'MtBatok_LowerFace': SURF_OUT, 'MtBatok_UpperFace': SURF_OUT,
}

# weather and music for the outside maps (the caves keep MUS_MT_PYRE and WEATHER_NONE, as Batok today)
OUTSIDE = {
    'MtBatok_LowerFace': ('WEATHER_SUNNY', 'MUS_MT_CHIMNEY',
                          'Sunny, as most of Tosa and Faber below. Mt. Chimney\'s climbing tune is nearly unused in Tosa (only Mt. Drake B1F), '
                          'so stepping out of the caves sounds like the climb has started.'),
    'MtBatok_UpperFace': ('WEATHER_SUNNY_CLOUDS', 'MUS_MT_CHIMNEY',
                          'Higher up, clouds drift across the slope (Gen 3\'s cloud weather; no map uses it yet). Same tune as the Lower Face.'),
    'MtBatok_Summit': ('WEATHER_SUNNY_CLOUDS', 'MUS_MT_CHIMNEY',
                       'The Summit joins the Upper Face at an open edge, so the same weather and tune carry on without a restart. Meru\'s battle '
                       'is a Leader\'s, so it plays the Gym Leader battle and victory music by itself.'),
}
OUTSIDE_OTHERS = ('Other tracks that would fit: MUS_ROUTE113 (Route 311 uses it), MUS_ROUTE119 (Kantu Falls and Kantu Peak, Tosa\'s other '
                  'mountain), MUS_MT_PYRE_EXTERIOR (Mt. Drake\'s faces in Tiksi). Gen 3 has no wind weather; WEATHER_FOG_HORIZONTAL (thin '
                  'drifting mist, as Mt. Ember\'s summit) could stand in for it at the top, but it brings Fog into battles (B_OVERWORLD_FOG is Gen 4).')


def const(sp):
    return 'SPECIES_' + re.sub(r'[^A-Z0-9]+', '_', sp.upper()).strip('_')


def main():
    species_h = open(os.path.join(ROOT, 'include', 'constants', 'species.h')).read()
    evo_at = {}
    for f in glob.glob(os.path.join(ROOT, 'src', 'data', 'pokemon', 'species_info', '*.h')):
        for lv, tgt in re.findall(r'EVO_LEVEL\w*,\s*(\d+),\s*(SPECIES_\w+)', open(f).read()):
            evo_at[tgt] = min(evo_at.get(tgt, 999), int(lv))
    game = json.load(open(os.path.join(ROOT, 'src', 'data', 'wild_encounters.json')))['wild_encounter_groups'][0]
    old = {e['base_label']: e for e in game['encounters']}

    def mon(sp, lo, hi):
        c = const(sp)
        assert re.search(r'^\s*%s\s*=' % c, species_h, re.M), (sp, c)
        assert lo >= evo_at.get(c, 0), (sp, lo, 'evolves at', evo_at[c])
        assert lo <= hi
        return dict(min_level=lo, max_level=hi, species=c)

    def night(names, swaps):
        return [swaps.get(n, n) for n in names]

    entries, md = [], ['# Mt. Batok wild Pokemon (G19, staged, not installed)', '',
                       'Written by `wild.py`. East side Lv 32-42 rising with the climb (the owner: "Yes, 32 to 42"). Water, the west '
                       'side\'s water levels, weather and music approved as on `mockups/g19_5_water_weather.png` ("yep those are fine").', '']
    for m in ['MtBatok_1F', 'MtBatok_2F', 'MtBatok_3F', 'MtBatok_East_1F', 'MtBatok_East_2F', 'MtBatok_East_3F', 'MtBatok_LowerFace',
              'MtBatok_East_4F', 'MtBatok_UpperFace', 'MtBatok_Crevice', 'MtBatok_Summit']:
        mj = os.path.join(OUT, m, 'map.json')
        mapc = json.load(open(mj if os.path.exists(mj) else os.path.join(ROOT, 'data', 'maps', m, 'map.json')))['id']
        md.append('## %s' % m.replace('MtBatok_', ''))
        for tod in ('', '_Night'):
            label = 'g' + m + tod
            e = dict(map=mapc, base_label=label)
            if m in LAND:
                lo, hi = LEVELS[m]
                names = LAND[m][0] if not tod else night(*LAND[m])
                assert len(names) == 12
                rate = 20 if m in OUTSIDE else 10
                e['land_mons'] = dict(encounter_rate=rate, mons=[mon(n, lo, hi) if i < 10 else mon(n, lo + 1, min(hi + 1, 42))
                                                                 for i, n in enumerate(names)])
                md.append('- %s land (%d%%): %s' % ('night' if tod else 'day', rate, ', '.join(names) + ' Lv %d-%d' % (lo, min(hi + 1, 42))))
            elif label in old and 'land_mons' in old[label]:
                e['land_mons'] = old[label]['land_mons']          # the west side keeps its land tables as they are
            if m in WATER:
                lo, hi = LEVELS.get(m, WEST_WATER)
                lo, hi = (lo, hi + 1) if m in LEVELS else (lo, hi)
                surf = WATER[m][0] if not tod else night(*WATER[m])
                rods = RODS[0] if not tod else night(*RODS)
                if lo < 33:   # the west side's and East 1F's super rod start below Seaking (Lv 33)
                    rods = [('Goldeen' if (i >= 5 and n == 'Seaking') else n) for i, n in enumerate(rods)]
                e['water_mons'] = dict(encounter_rate=4, mons=[mon(n, lo, hi) for n in surf])
                e['fishing_mons'] = dict(encounter_rate=30, mons=[mon(n, *ROD_LEVELS[i]) if i < 5 else mon(n, lo, hi)
                                                                  for i, n in enumerate(rods)])
                md.append('- %s Surf: %s Lv %d-%d; rods: old %s, good %s, super %s Lv %d-%d' % (
                    'night' if tod else 'day', ', '.join(surf), lo, hi, ', '.join(rods[:2]), ', '.join(rods[2:5]), ', '.join(rods[5:]), lo, hi))
            if old.get(label, {}).get('map', mapc) != mapc:
                raise SystemExit('map constant differs for %s: %s vs %s' % (label, old[label]['map'], mapc))
            entries.append(e)
        md.append('')
    md += ['## Weather and music outside', ''] + ['- %s: `%s`, `%s`. %s' % (m.replace('MtBatok_', ''), w, s, why)
                                                  for m, (w, s, why) in OUTSIDE.items()] + ['', OUTSIDE_OTHERS]
    songs = open(os.path.join(ROOT, 'include', 'constants', 'songs.h')).read()
    weathers = open(os.path.join(ROOT, 'include', 'constants', 'weather.h')).read()
    for w, s, _ in OUTSIDE.values():
        assert re.search(r'\b%s\b' % s, songs) and re.search(r'\b%s\b' % w, weathers), (w, s)
    with open(os.path.join(OUT, 'wild_encounters.json'), 'w') as fh:
        fh.write(json.dumps(entries, indent=2) + '\n')
    with open(os.path.join(OUT, 'WILD.md'), 'w') as fh:
        fh.write('\n'.join(md) + '\n')
    with open(os.path.join(OUT, 'outside_headers.json'), 'w') as fh:
        fh.write(json.dumps({m: dict(weather=w, music=s) for m, (w, s, _) in OUTSIDE.items()}, indent=2) + '\n')
    print('\n'.join(md))


if __name__ == '__main__':
    main()
