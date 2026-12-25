"""G19: the 34 Trainers of Mt. Batok, one on every spot the mockups drew ("All 34", the owner, 25 Dec). Nothing is installed.

Writes, under staged/:
  trainers.party      the 34 entries, ready to replace FREE slots' entries in src/data/trainers.party
  trainers.json       per Trainer: map, square, define, proposed FREE slot, class, battle and overworld sprite, lines
  TRAINERS.md         the roster as a table, for reading
and checks every species, class, picture and sprite against the game's own files, the names against TRAINER_NAME_LENGTH, and
the overworld sprites against the IS_FRLG block (FRLG-only sprites crash maps: no Cooltrainer sprites, Emerald's MAN_3 and
WOMAN_5 instead, as vanilla Route 111).

Levels: west side Lv 12-16 (between Hana, Lv 12-14, and Meru's Fighting Gym, Lv 18-20, so its Black Belts warm the player up);
east side Lv 32-35 (open after Mo, Lv 33-35); the climb Lv 34 at East 3F rising to 39 on the Upper Face (Marina is Lv 38-40).
At the summit, Meru (the owner's pick), Lv 40-42: see MERU below.
Ordinary Trainers: no rematches. Default moves, as Orchid's other route Trainers.

usage: .venv/bin/python -B dev_scripts/g19_batok/plan_a/trainers.py
"""
import json, os, re, sys

BUILD = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(BUILD, '..', '..', '..'))
OUT = os.path.join(BUILD, 'staged')

# class -> (Class, Pic by sex, Music, overworld sprite by sex)
CLASSES = {
    'hiker':       ('Hiker', {'m': 'Hiker'}, 'Hiker', {'m': 'OBJ_EVENT_GFX_HIKER'}),
    'ruin_maniac': ('Ruin Maniac', {'m': 'Ruin Maniac'}, 'Hiker', {'m': 'OBJ_EVENT_GFX_HIKER'}),
    'kindler':     ('Kindler', {'m': 'Kindler'}, 'Cool', {'m': 'OBJ_EVENT_GFX_MAN_5'}),
    'camper':      ('Camper', {'m': 'Camper'}, 'Male', {'m': 'OBJ_EVENT_GFX_CAMPER'}),
    'picnicker':   ('Picnicker', {'f': 'Picnicker'}, 'Girl', {'f': 'OBJ_EVENT_GFX_PICNICKER'}),
    'black_belt':  ('Black Belt', {'m': 'Black Belt'}, 'Intense', {'m': 'OBJ_EVENT_GFX_BLACK_BELT'}),
    'expert':      ('Expert', {'m': 'Expert M', 'f': 'Expert F'}, 'Intense', {'m': 'OBJ_EVENT_GFX_EXPERT_M', 'f': 'OBJ_EVENT_GFX_EXPERT_F'}),
    'cooltrainer': ('Cooltrainer', {'m': 'Cooltrainer M', 'f': 'Cooltrainer F'}, 'Cool', {'m': 'OBJ_EVENT_GFX_MAN_3', 'f': 'OBJ_EVENT_GFX_WOMAN_5'}),
    'ranger':      ('Pkmn Ranger', {'m': 'Pokemon Ranger M', 'f': 'Pokemon Ranger F'}, 'Cool',
                    {'m': 'OBJ_EVENT_GFX_POKEMON_RANGER_M', 'f': 'OBJ_EVENT_GFX_POKEMON_RANGER_F'}),
}

# (map, square, class, sex, name, IVs, [(species, level)], intro, defeat, after)
# squares are the mockups' Trainer spots (staged/<Map>/spots.json); a few hikers and campers became Ruin Maniacs and Kindlers
ROSTER = [
    # ---- west side, before Meru: Lv 12-16, IVs 6
    ('MtBatok_1F', (12, 6), 'hiker', 'm', 'Rahim', 6, [('Geodude', 12), ('Roggenrola', 13)],
     "Mind your step! Batok's floor is all loose stones.",
     "Steady on, you've got good footing.",
     "Faber Town's up the ladders. Three floors."),
    ('MtBatok_1F', (28, 5), 'camper', 'm', 'Darren', 6, [('Spoink', 12), ('Sandshrew', 13)],
     "I camp up here every school holiday!",
     "Aiyoh, my tent pegs are shaking.",
     "Cave air is nice and cool, right?"),
    ('MtBatok_1F', (24, 28), 'picnicker', 'f', 'Mei Ling', 6, [('Hoppip', 12), ('Rockruff', 13)],
     "Packed my lunch, now I need a battle!",
     "Okay, okay, you win. Want a curry puff?",
     "The lake's so pretty. Shame I can't swim it."),
    ('MtBatok_2F', (26, 12), 'kindler', 'm', 'Ravi', 6, [('Slugma', 14), ('Numel', 14)],
     "It's warm in here. My Pokémon like it warm!",
     "Fizzled out...",
     "Deep inside, the rock is warmer still."),
    ('MtBatok_2F', (34, 18), 'ruin_maniac', 'm', 'Hock Seng', 6, [('Baltoy', 14), ('Diglett', 14)],
     "Old marks on these walls! Don't step on my notes!",
     "My notes! Never mind, I'll redo them.",
     "Somebody climbed this mountain long before us."),
    ('MtBatok_2F', (24, 24), 'black_belt', 'm', 'Azman', 6, [('Makuhita', 14), ('Mankey', 15)],
     "Meru's students train on these slopes. Hup!",
     "Hup... ow.",
     "If you're going to Meru's Gym, punch harder than me."),
    ('MtBatok_2F', (6, 25), 'picnicker', 'f', 'Priya', 6, [('Swablu', 14), ('Hoppip', 14)],
     "The waterfall's so loud! Let's battle over it!",
     "You win! I couldn't hear myself think.",
     "There's a little room above the falls. No way up for me."),
    ('MtBatok_3F', (30, 6), 'hiker', 'm', 'Gopal', 6, [('Machop', 15), ('Geodude', 15), ('Onix', 16)],
     "Nearly out! One more battle for the road.",
     "Ha! Strong legs, strong Pokémon.",
     "Faber Town's just down the slope."),
    ('MtBatok_3F', (6, 20), 'camper', 'm', 'Jun Hao', 6, [('Sandshrew', 15), ('Rockruff', 16)],
     "Found a quiet corner, now you found me!",
     "Quiet corner, loud loss.",
     "This room's a dead end, but I like it."),
    ('MtBatok_3F', (24, 23), 'black_belt', 'm', 'Faizal', 6, [('Timburr', 15), ('Meditite', 16)],
     "Meru climbs past here every morning. Every morning!",
     "Hmph. Meru would have won.",
     "Meru's Pokémon hit hard. Bring something that flies."),
    # ---- east side, after Mo: Lv 32-35, IVs 12-16
    ('MtBatok_East_1F', (21, 4), 'black_belt', 'm', 'Arif', 14, [('Machoke', 33), ('Hariyama', 34)],
     "You moved those boulders? Then you're worth a fight!",
     "Strong arms AND strong Pokémon.",
     "The hiker by the river taught me to push rocks."),
    ('MtBatok_East_1F', (6, 15), 'expert', 'm', 'Lim', 16, [('Lucario', 34), ('Pangoro', 34)],
     "I've walked this mountain fifty years. Show me your stride.",
     "Your stride is longer than mine now.",
     "The way up is long. Rest when you need to."),
    ('MtBatok_East_1F', (12, 22), 'expert', 'f', 'Siti', 16, [('Lairon', 33), ('Gurdurr', 33), ('Mienfoo', 34)],
     "The river down here is my favourite spot. Battle?",
     "Well fought. The river agrees.",
     "Surf the river and you'll find more of the cave."),
    ('MtBatok_East_1F', (36, 24), 'hiker', 'm', 'Muthu', 12, [('Graveler', 32), ('Boldore', 33)],
     "Rock Pokémon sleep by the door. Did you wake them?",
     "You're tougher than a Gigalith!",
     "Past here the mountain only goes up."),
    ('MtBatok_East_2F', (33, 12), 'ruin_maniac', 'm', 'Teo', 14, [('Bronzong', 35), ('Sandslash', 34)],
     "These tunnels are ancient! Let's see if you are too!",
     "Not ancient. Just good.",
     "Behind the boulders up there, the cave keeps climbing."),
    ('MtBatok_East_2F', (30, 20), 'black_belt', 'm', 'Ismail', 14, [('Throh', 34), ('Breloom', 34)],
     "I came from Faber Town to train. Face me!",
     "Back to Meru for more lessons...",
     "Meru says the summit has the best air in Tosa."),
    ('MtBatok_East_2F', (12, 22), 'kindler', 'm', 'Vijay', 14, [('Camerupt', 34), ('Torkoal', 35)],
     "Hot rocks, hot Pokémon! You'll feel the heat!",
     "Cooled right down.",
     "Ever seen a Torkoal sneeze? Smoke everywhere."),
    # ---- the climb: Lv 34-39, IVs 14-20
    ('MtBatok_East_3F', (12, 4), 'hiker', 'm', 'Bala', 14, [('Graveler', 35), ('Rhyhorn', 35), ('Boldore', 36)],
     "You found the way out? Not past me you won't!",
     "Fine, fine, past me you go.",
     "Outside it's windy. Hold on to your hat."),
    ('MtBatok_East_3F', (17, 9), 'camper', 'm', 'Wei Ming', 14, [('Lycanroc', 35), ('Sandslash', 35)],
     "I set up camp by the spring! Battle me here!",
     "My camp, my loss...",
     "The spring falls from somewhere up top."),
    ('MtBatok_East_3F', (19, 23), 'expert', 'm', 'Tan', 18, [('Hariyama', 36), ('Primeape', 36)],
     "The long way round the lake. Good. Patience!",
     "Patience and strength, both.",
     "With Surf you could cut across. I like the walk."),
    ('MtBatok_East_3F', (7, 24), 'cooltrainer', 'f', 'Nadia', 18, [('Altaria', 35), ('Lairon', 35), ('Gardevoir', 36)],
     "I'm climbing to the top. Are you? Prove it!",
     "You'll get there before me.",
     "Save some of the view for me, okay?"),
    ('MtBatok_East_3F', (31, 24), 'expert', 'f', 'Rosnah', 18, [('Probopass', 36), ('Gurdurr', 35)],
     "Fresh from East 2F? Let's see how fresh.",
     "Very fresh indeed.",
     "Up the west hall, then the light."),
    ('MtBatok_LowerFace', (20, 35), 'hiker', 'm', 'Samy', 14, [('Boldore', 35), ('Graveler', 35), ('Torkoal', 36)],
     "Daylight! First time out of the rock? Battle me!",
     "Sun in my eyes. That's my excuse.",
     "Switchbacks all the way up. Mind the edges."),
    ('MtBatok_LowerFace', (18, 29), 'camper', 'm', 'Irfan', 14, [('Skarmory', 36), ('Gligar', 36)],
     "From up here you can see Faber Town! Battle!",
     "And now Faber Town saw me lose.",
     "The stream on the left falls all the way down."),
    ('MtBatok_LowerFace', (16, 19), 'ranger', 'f', 'Joanne', 16, [('Altaria', 36), ('Swellow', 36)],
     "Rangers keep an eye on this slope. And on you!",
     "You can look after yourself.",
     "Don't feed the wild Pokémon, they get bold."),
    ('MtBatok_LowerFace', (24, 9), 'cooltrainer', 'm', 'Daniel', 18, [('Lycanroc', 37), ('Vibrava', 37), ('Magneton', 37)],
     "The cave above is the next stop. Through me first!",
     "Through you go.",
     "It's darker inside. Your eyes will adjust."),
    ('MtBatok_East_4F', (24, 5), 'kindler', 'm', 'Suresh', 16, [('Magcargo', 38), ('Houndoom', 37)],
     "Warm stone, warm heart, hot battle!",
     "Burnt out.",
     "Almost back outside. Cold up there."),
    ('MtBatok_East_4F', (6, 6), 'hiker', 'm', 'Ah Kow', 16, [('Steelix', 38), ('Graveler', 37)],
     "My Steelix dug half these tunnels. Ha!",
     "The other half, you can have.",
     "Not far to the top now. Not far at all."),
    ('MtBatok_UpperFace', (18, 31), 'hiker', 'm', 'Rajan', 16, [('Onix', 38), ('Boldore', 37)],
     "Thin air up here! Breathe deep and battle!",
     "Out of breath. You?",
     "The path ducks into the rock twice more."),
    ('MtBatok_UpperFace', (16, 25), 'ranger', 'm', 'Zainal', 16, [('Staraptor', 38), ('Gogoat', 38)],
     "Rangers patrol all the way to the summit. Ready?",
     "Ready, and then some.",
     "There's a quiet spot at the east end of the top shelf."),
    ('MtBatok_UpperFace', (19, 17), 'expert', 'm', 'Goh', 20, [('Gurdurr', 38), ('Hariyama', 39)],
     "Few people make it this high. Show me why you did.",
     "Now I know why.",
     "The summit is just past the last stairs."),
    ('MtBatok_UpperFace', (15, 9), 'cooltrainer', 'f', 'Shanti', 20, [('Shelgon', 38), ('Gardevoir', 39), ('Aerodactyl', 39)],
     "Last shelf before the top. Last chance to stop you!",
     "No stopping you, then.",
     "Have you seen the white rock? People make wishes there."),
    ('MtBatok_UpperFace', (20, 3), 'expert', 'f', 'Faridah', 20, [('Medicham', 39), ('Probopass', 39), ('Bastiodon', 39)],
     "The top of Batok! Almost. One more battle.",
     "You've earned the view.",
     "Go on, the summit's just ahead."),
]
SUMMIT = ('MtBatok_Summit', (14, 6))
# The owner picked Meru for the summit (25 Dec). Meru "trains in those mountains" (docs/orchid/water_plant.md), and 3F's hiker
# already says Meru climbs Batok every morning. A one-off sparring battle with a mountain team: no species from Meru's Gym teams
# (Meditite/Medicham, the three Hitmons, Sawk, Croagunk/Toxicroak), so the Gym and its G6 rematch stay Meru's own.
# Suggestions from the coordinating session, for the owner to change: Meru speaks before the battle; after winning, gives a
# Black Belt once; after that, talks about Faber's pools.
MERU = dict(
    define='TRAINER_MERU_SUMMIT', name='Meru', trainer_class='Leader', pic='Meru', gender='Male', music='Male',
    graphics_id='OBJ_EVENT_GFX_MERU', iv=24, ai='Basic Trainer / Ace Pokemon',
    party=[('Hawlucha', 40), ('Passimian', 40), ('Gallade', 41), ('Hariyama', 41), ('Hakamo-o', 42)],
    before=["{PLAYER}? You climbed all of Batok? Every step?",
            "This is where I train. Rock Pokémon to spar with, and all of Tosa below.",
            "Up here I use my mountain team. They don't go easy. Neither should you!"],
    defeat="Ha! The wind was on your side today.",
    gift=["That was a real climb, and a real battle.",
          "Take this Black Belt. My first teacher gave it to me on this very spot."],
    gift_item='ITEM_BLACK_BELT', gift_flag='a free flag (dev_scripts/flag_slots/check_free.py): FLAG_RECEIVED_BLACK_BELT_BATOK',
    after=["See those pools down there? Faber's, all in a row.",
           "I count them from up here every morning. Then I run back down for a soak."],
    note='Gender: Male is the game\'s own data for Meru (src/data/trainers.party); the prose never gives a pronoun.',
)


def pre_install(rel):
    """a file as it was before G19 was installed (the parent of the commit that added East 3F), or as it is if not installed yet"""
    import subprocess
    run = lambda *a: subprocess.run(['git', '-C', ROOT] + list(a), capture_output=True, text=True).stdout.strip()
    added = run('log', '--diff-filter=A', '--format=%H', '--', 'data/maps/MtBatok_East_3F/map.json').split('\n')[-1]
    if not added:
        return open(os.path.join(ROOT, rel)).read()
    return run('show', '%s~1:%s' % (added, rel)) + '\n'


def define(name):
    return 'TRAINER_' + re.sub(r'[^A-Z0-9]+', '_', name.upper()).strip('_')


def main():
    party = open(os.path.join(ROOT, 'src', 'data', 'trainers.party')).read()
    opp = pre_install(os.path.join('include', 'constants', 'opponents.h'))   # the slots as they were, once G19 is in
    species_h = open(os.path.join(ROOT, 'include', 'constants', 'species.h')).read()
    pointers = open(os.path.join(ROOT, 'src', 'data', 'object_events', 'object_event_graphics_info_pointers.h')).read()
    a, b = pointers.index('#if IS_FRLG'), pointers.index('#endif // IS_FRLG')
    frlg_only = set(re.findall(r'\[(OBJ_EVENT_GFX_\w+)\]', pointers[a:b]))
    used_classes = set(re.findall(r'^Class: (.+)$', party, re.M))
    used_pics = set(re.findall(r'^Pic: (.+)$', party, re.M))
    used_music = set(re.findall(r'^Music: (.+)$', party, re.M))
    defines = set(re.findall(r'^#define\s+(TRAINER_\w+)', opp, re.M))
    free = [n for n, rest in re.findall(r'^#define\s+(TRAINER_\w+)\s+\d+(.*)$', opp, re.M) if '// FREE' in rest and '(Sevii)' not in rest]

    # the lowest level each species can be reached at by levelling (EVO_LEVEL and its day/night/gender kinds), from the game's data
    evo_at = {}
    import glob
    for f in glob.glob(os.path.join(ROOT, 'src', 'data', 'pokemon', 'species_info', '*.h')):
        for lv, tgt in re.findall(r'EVO_LEVEL\w*,\s*(\d+),\s*(SPECIES_\w+)', open(f).read()):
            evo_at[tgt] = min(evo_at.get(tgt, 999), int(lv))

    def species_const(sp):
        c = 'SPECIES_' + re.sub(r'[^A-Z0-9]+', '_', sp.upper().replace(' M', '_M').replace(' F', '_F')).strip('_')
        assert re.search(r'^\s*%s\s*=' % c, species_h, re.M), (sp, c, 'no such species')
        return c

    # every spot covered, once
    spots = {}
    for f in os.listdir(OUT):
        p = os.path.join(OUT, f, 'spots.json')
        if os.path.exists(p):
            for t in json.load(open(p))['trainers']:
                spots[(f, (t['x'], t['y']))] = t['sprite']
    have = [(m, sq) for m, sq, *_ in ROSTER] + [SUMMIT]
    assert sorted(have) == sorted(spots), ('roster and spots differ', set(have) ^ set(spots))
    assert len(have) == 34 == len(set(have))

    names, blocks, rows, out = set(), [], [], []
    assert len(free) >= len(ROSTER) + 1, 'not enough FREE slots'
    # from the middle of the plain FREE list, not the lowest, so parallel branches taking the lowest don't collide
    # (memory: free-trainer-slots). install.py takes these, after checking each is still marked FREE.
    mid = len(free) // 2 - (len(ROSTER) + 1) // 2
    free = free[mid:mid + len(ROSTER) + 1]
    for i, (m, sq, cls, sex, name, iv, mons, intro, defeat, after) in enumerate(ROSTER):
        C, pics, music, gfx = CLASSES[cls]
        assert C in used_classes and pics[sex] in used_pics and music in used_music, (name, C, pics[sex], music)
        assert gfx[sex] not in frlg_only, (name, gfx[sex], 'FRLG-only sprite')
        assert len(name) <= 10, name
        d = define(name)
        if d in defines:
            d = define(name + ' Batok')
        assert d not in defines and d not in names, d
        names.add(d)
        for sp, lv in mons:
            c = species_const(sp)
            assert lv >= evo_at.get(c, 0), (name, sp, lv, 'evolves at', evo_at[c])
        for line in (intro, defeat, after):
            assert len(line) <= 80 and '\n' not in line, line
        lvls = [lv for _, lv in mons]
        blk = ['=== %s ===' % d, 'Name: %s' % name, 'Class: %s' % C, 'Pic: %s' % pics[sex], 'Gender: %s' % ('Male' if sex == 'm' else 'Female'),
               'Music: %s' % music, 'Double Battle: No', 'AI: Basic Trainer', '']
        for sp, lv in mons:
            blk += [sp, 'Level: %d' % lv, 'IVs: %d HP / %d Atk / %d Def / %d SpA / %d SpD / %d Spe' % ((iv,) * 6), '']
        blocks.append('\n'.join(blk))
        out.append(dict(map=m, x=sq[0], y=sq[1], define=d, proposed_slot=free[i], name=name, trainer_class=C, pic=pics[sex],
                        graphics_id=gfx[sex], party=[dict(species=species_const(sp), level=lv) for sp, lv in mons],
                        intro=intro, defeat=defeat, after=after, rematch=False))
        rows.append('| %s | (%d, %d) | %s %s | %s | %s | %s |' % (m.replace('MtBatok_', ''), sq[0], sq[1], C, name,
                    ', '.join('%s %d' % (sp, lv) for sp, lv in mons), gfx[sex][14:].lower(), free[i][8:].lower()))
    # Meru, at the summit
    M = MERU
    assert M['trainer_class'] in used_classes and M['pic'] in used_pics and M['music'] in used_music
    assert M['graphics_id'] not in frlg_only and re.search(r'\b%s\b' % M['graphics_id'], open(os.path.join(ROOT, 'include', 'constants', 'event_objects.h')).read())
    assert M['define'] not in defines and M['gift_item'] in open(os.path.join(ROOT, 'include', 'constants', 'items.h')).read()
    gym = {'Meditite', 'Medicham', 'Hitmonlee', 'Hitmonchan', 'Hitmontop', 'Sawk', 'Croagunk', 'Toxicroak'}
    for sp, lv in M['party']:
        c = species_const(sp)
        assert lv >= evo_at.get(c, 0), ('Meru', sp, lv)
        assert sp not in gym, ('Meru', sp, 'is in the Gym team')
    for line in M['before'] + [M['defeat']] + M['gift'] + M['after']:
        assert len(line) <= 80, line
    climb_top = max(lv for m, sq, *rest in ROSTER for _, lv in rest[4])
    assert min(lv for _, lv in M['party']) >= climb_top, 'Meru should sit above the climb'
    blk = ['=== %s ===' % M['define'], 'Name: Meru', 'Class: Leader', 'Pic: Meru', 'Gender: Male', 'Music: Male', 'Double Battle: No',
           'AI: %s' % M['ai'], '']
    for sp, lv in M['party']:
        blk += [sp, 'Level: %d' % lv, 'IVs: %d HP / %d Atk / %d Def / %d SpA / %d SpD / %d Spe' % ((M['iv'],) * 6), '']
    blocks.append('\n'.join(blk))
    out.append(dict(map=SUMMIT[0], x=SUMMIT[1][0], y=SUMMIT[1][1], define=M['define'], proposed_slot=free[len(ROSTER)], name='Meru',
                    trainer_class='Leader', pic='Meru', graphics_id=M['graphics_id'],
                    party=[dict(species=species_const(sp), level=lv) for sp, lv in M['party']],
                    before=M['before'], defeat=M['defeat'], gift=M['gift'], gift_item=M['gift_item'], gift_flag=M['gift_flag'],
                    after=M['after'], rematch=False, suggested_by='the coordinating session: the lines, the Black Belt and the pools talk are '
                    'suggestions for the owner to change', note=M['note']))
    rows.append('| Summit | (14, 6) | Leader Meru (one-off sparring) | %s | meru | %s |' % (
        ', '.join('%s %d' % (sp, lv) for sp, lv in M['party']), free[len(ROSTER)][8:].lower()))

    # Meru's summit script, a sketch for install: Meru talks first, battles once, gives a Black Belt once, then talks of the pools.
    # FLAG_MERU_SUMMIT and FLAG_RECEIVED_BLACK_BELT_BATOK are names to claim from the FREE flags at install.
    j = lambda lines: '\\p'.join(lines)
    pory = '''// G19 sketch, not installed: Meru at Mt. Batok's summit (14, 6). Written by plan_a/trainers.py.
// Lines, the Black Belt and the pools talk are suggestions for the owner to change.
script MtBatok_Summit_EventScript_Meru {
    lock
    faceplayer
    if (flag(FLAG_RECEIVED_BLACK_BELT_BATOK)) {
        msgbox(format("%s"))
        release
        end
    }
    if (!defeated(%s)) {
        msgbox(format("%s"))
        trainerbattle_no_intro(%s, MtBatok_Summit_Text_MeruDefeat)
    }
    msgbox(format("%s"))
    giveitem(%s)
    if (var(VAR_RESULT) == FALSE) {
        call(Common_EventScript_ShowBagIsFull)
        release
        end
    }
    setflag(FLAG_RECEIVED_BLACK_BELT_BATOK)
    msgbox(format("%s"))
    release
    end
}

text MtBatok_Summit_Text_MeruDefeat {
    format("%s")
}
''' % (j(M['after']), M['define'], j(M['before']), M['define'], j(M['gift']), M['gift_item'], j(M['after']), M['defeat'])
    os.makedirs(os.path.join(OUT, 'MtBatok_Summit'), exist_ok=True)
    with open(os.path.join(OUT, 'MtBatok_Summit', 'meru.pory'), 'w') as fh:
        fh.write(pory)

    with open(os.path.join(OUT, 'trainers.party'), 'w') as fh:
        fh.write('\n'.join(blocks) + '\n')
    with open(os.path.join(OUT, 'trainers.json'), 'w') as fh:
        fh.write(json.dumps(out, indent=2) + '\n')
    lv_by = {}
    for t in out:
        lv_by.setdefault(t['map'], []).extend(p['level'] for p in t['party'])
    md = ['# Mt. Batok\'s 34 Trainers (G19, staged, not installed)', '',
          'One on every spot the mockups drew, as the owner asked ("All 34"). Written by `trainers.py`; the slots come from the middle of the plain',
          '`// FREE` ones today and get picked again at install time (`dev_scripts/trainer_slots/check_free.py`). No rematches.',
          'Overworld sprites are Emerald\'s only: Cooltrainers use MAN_3 and WOMAN_5, as vanilla Route 111, because the Cooltrainer',
          'sprites are FRLG-only and crash a map.', '',
          'Levels by map: ' + '; '.join('%s Lv %d-%d' % (k.replace('MtBatok_', ''), min(v), max(v)) for k, v in lv_by.items()) + '.', '',
          '**At the summit: Meru** (the owner\'s pick). A one-off sparring battle with a mountain team, none of the Gym\'s species, '
          'Lv 40-42, just above the Upper Face. Meru\'s Gym and daily rematch (G6) stay in Faber. Suggested, for the owner to change: '
          'Meru speaks first; after the win, a Black Belt once; after that, talk of Faber\'s pools:', '',
          *['> Meru: ' + l for l in MERU['before']], '', '> (after the battle) Meru: ' + MERU['defeat'], '',
          *['> Meru: ' + l for l in MERU['gift']], '> {PLAYER} received a Black Belt.', '',
          *['> (later) Meru: ' + l for l in MERU['after']], '',
          'A thought for the owner: 3F\'s hiker says Meru climbs Batok every morning, so the summit Meru could appear only in the '
          'mornings. As staged, Meru is always there.', '',
          '| Map | Square | Trainer | Team | Sprite | Slot |', '|---|---|---|---|---|---|'] + rows
    with open(os.path.join(OUT, 'TRAINERS.md'), 'w') as fh:
        fh.write('\n'.join(md) + '\n')
    print('\n'.join(md))


if __name__ == '__main__':
    main()
