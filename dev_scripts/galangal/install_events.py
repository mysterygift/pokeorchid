"""Galangal Forest and Challenger's Trail: people, Trainers, finds, warps and scripts (26 December 2026, as picked).

Writes the map.json events and scripts.pory of GalangalForest, ChallengersTrail_1F/2F/3F/Cliffs and adds the badge guard to
ChallengerGate; claims FREE flags (flags.h) and FREE Trainer slots (opponents.h + trainers.party); adds three berry trees
(berry.h). Every person, find and warp is checked against the installed collision before anything is written.
The Route 304 / 305 woods entrances are dev_scripts/galangal/install_routes.py.

usage: .venv/bin/python -B dev_scripts/galangal/install_events.py [--write]
Don't rerun with --write after editing these maps' events in Porymap: it rewrites their event lists.
"""
import os, re, sys, json
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
import tslib
ROOT = tslib.ROOT
WRITE = '--write' in sys.argv
FACE = {'N': 'MOVEMENT_TYPE_FACE_UP', 'S': 'MOVEMENT_TYPE_FACE_DOWN', 'E': 'MOVEMENT_TYPE_FACE_RIGHT', 'W': 'MOVEMENT_TYPE_FACE_LEFT',
        'L': 'MOVEMENT_TYPE_LOOK_AROUND', 'w': 'MOVEMENT_TYPE_WANDER_AROUND'}

# ---- flags: (new name, FREE flag it takes, comment) -------------------------------------------------------------------------------------
# Slots renumbered at the dev merge (G15/G16 had claimed 0x7C, 0x400-0x40E and trainers 69-104 first).
ITEM_FLAGS = [0x40D, 0x40E, 0x480, 0x481, 0x482, 0x483, 0x484, 0x485, 0x486, 0x487, 0x488, 0x489, 0x48A, 0x48B, 0x417, 0x418]
HIDE_FLAGS = [0x2EE, 0x2FC, 0x305, 0x30E, 0x30F, 0x313, 0x314, 0x320]
STORY = {'FLAG_GALANGAL_BERRIES_PLANTED': 0x83}
DAILY = ('FLAG_DAILY_GALANGAL_HEAL_POWDER', 'FLAG_UNUSED_0x923')
SLOTS = [139, 140, 141, 142, 147, 148, 149, 150, 175, 176, 110, 111, 112, 113, 120, 121, 122, 123, 132, 133, 134, 135]
BERRY_TREES = [('BERRY_TREE_GALANGAL_1', 106, 'RAWST'), ('BERRY_TREE_GALANGAL_2', 107, 'PECHA'), ('BERRY_TREE_GALANGAL_3', 108, 'CHESTO')]

# ---- Trainers: map, key, name, class, pic, music, gfx, x, y, facing, sight, IVs, team [(species, level)], intro, defeat, after ------------
CLASS = {'aroma': ('Aroma Lady', 'Aroma Lady', 'Female', 'Female'), 'picnicker': ('Picnicker', 'Picnicker', 'Female', 'Girl'),
         'ranger_f': ('Pkmn Ranger', 'Pokemon Ranger F', 'Female', 'Cool'), 'bug_maniac': ('Bug Maniac', 'Bug Maniac', 'Male', 'Suspicious'),
         'expert_f': ('Expert', 'Expert F', 'Female', 'Intense'), 'expert_m': ('Expert', 'Expert M', 'Male', 'Intense'),
         'hiker': ('Hiker', 'Hiker', 'Male', 'Hiker'), 'black_belt': ('Black Belt', 'Black Belt', 'Male', 'Intense'),
         'bird_keeper': ('Bird Keeper', 'Bird Keeper', 'Male', 'Cool'), 'ace_m': ('Cooltrainer', 'Cooltrainer M', 'Male', 'Cool'),
         'ace_f': ('Cooltrainer', 'Cooltrainer F', 'Female', 'Cool'), 'battle_girl': ('Battle Girl', 'Battle Girl', 'Female', 'Intense'),
         'psychic_m': ('Psychic', 'Psychic M', 'Male', 'Intense'), 'dragon_tamer': ('Dragon Tamer', 'Dragon Tamer', 'Male', 'Intense')}
GFX = {'aroma': 'WOMAN_2', 'picnicker': 'PICNICKER', 'ranger_f': 'POKEMON_RANGER_F', 'bug_maniac': 'MANIAC', 'expert_f': 'EXPERT_F',
       'expert_m': 'EXPERT_M', 'hiker': 'HIKER', 'black_belt': 'BLACK_BELT', 'bird_keeper': 'MAN_5', 'ace_m': 'MAN_4', 'ace_f': 'WOMAN_5',
       'battle_girl': 'GIRL_3', 'psychic_m': 'PSYCHIC_M', 'dragon_tamer': 'MAN_3'}

F, CL, C1, C2, C3 = 'GalangalForest', 'ChallengersTrail_Cliffs', 'ChallengersTrail_1F', 'ChallengersTrail_2F', 'ChallengersTrail_3F'
TRAINERS = [
    # Galangal Forest, Lv 34-37, Grass and Bug, the gatherers' and healers' Pokemon
    (F, 'MEI_LAN', 'Mei Lan', 'aroma', 36, 43, 'W', 3, 12, [('Roselia', 35), ('Comfey', 35), ('Bellossom', 35)],
     "Smell that? Galangal, crushed underfoot. It's the best smell in Tosa.", "Oh! You've knocked the scent right out of me.",
     "Galangal settles a Pokémon's stomach. My Roselia won't battle without a sniff of it first."),
    (F, 'SITI', 'Siti', 'picnicker', 42, 44, 'N', 3, 12, [('Petilil', 34), ('Steenee', 34)],
     "I came to pick roots for my nan, but a battle's more fun!", "Aiyoh, I should've stuck to the roots.",
     "Nan says the bitter roots are the ones that work. She's never wrong."),
    (F, 'PRIYA', 'Priya', 'aroma', 31, 23, 'W', 4, 12, [('Whimsicott', 36), ('Cherrim', 36), ('Comfey', 36)],
     "The Centre's nurse buys my flowers for her calming tea. Want to see why?", "Well, that was anything but calming.",
     "Comfey's flowers keep longer than any I pick. I've no idea how it does it."),
    (F, 'HANA', 'Hana', 'ranger_f', 39, 16, 'S', 4, 12, [('Breloom', 37), ('Arboliva', 37), ('Toedscool', 36)],
     "The Rangers keep an eye on this wood. Dig what you need, but leave the rest growing.", "You've a light touch. The wood likes that.",
     "Pull a root and leave its runners in the ground, and it's back by next season."),
    (F, 'WEI_JIE', 'Wei Jie', 'bug_maniac', 26, 3, 'E', 4, 12, [('Parasect', 36), ('Heracross', 36), ('Ariados', 36)],
     "Parasect's mushroom is medicine too, you know. Want a closer look?", "My Bugs need a lie-down.",
     "Old folk boil Parasect's cast-off mushroom caps into a tonic. Don't try it. Trust me."),
    (F, 'HALIMAH', 'Halimah', 'expert_f', 10, 5, 'W', 4, 12, [('Shiinotic', 37), ('Amoonguss', 37), ('Vileplume', 37)],
     "I learnt every remedy in this forest from my mother. Let me teach you one more lesson.", "Hah! The pupil teaches the teacher.",
     "Revival Herb tastes awful, but a fainted Pokémon wakes up for it. Bitterness is half the cure."),
    # the cliff, Lv 51-54, in the order you meet them
    (CL, 'BAKAR', 'Bakar', 'hiker', 18, 68, 'W', 4, 20, [('Gigalith', 51), ('Golem', 51)],
     "Up there is the League. Up here is me!", "Ho! You've legs for this climb.",
     "Take the steps on the right. The chains are for later, when the ledges run out."),
    (CL, 'RAZAK', 'Razak', 'black_belt', 20, 59, 'E', 4, 20, [('Hariyama', 52), ('Lucario', 52)],
     "I train on this ledge every morning. You're in my spot!", "Fine, fine. Share the ledge.",
     "Hand over hand on those chains. Never look down. That's my training."),
    (CL, 'YUSOF', 'Yusof', 'bird_keeper', 19, 51, 'W', 4, 20, [('Staraptor', 52), ('Braviary', 52), ('Noctowl', 51)],
     "My birds fly to the top in a minute. You'll take all day!", "Grounded, all of them.",
     "The cave on the next ledge goes right through the mountain. It's the only way past the overhang."),
    (CL, 'TEO', 'Teo', 'expert_m', 18, 43, 'E', 4, 20, [('Medicham', 53), ('Machamp', 53), ('Hawlucha', 53)],
     "Halfway up, and the wind starts to bite. Are you sure about this?", "Steady hands. Good.",
     "Plenty of Trainers turn back at this ledge. You're not one of them."),
    (CL, 'DARIUS', 'Darius', 'ace_m', 21, 31, 'E', 4, 20, [('Aggron', 53), ('Excadrill', 53), ('Druddigon', 53)],
     "You came through the mountain? Then you've earned a proper battle.", "That's the kind of team that reaches the top.",
     "The League bolted those chains in years ago. They're rusty, but they hold."),
    (CL, 'NUR', 'Nur', 'battle_girl', 22, 23, 'N', 2, 20, [('Lucario', 54), ('Hawlucha', 54)],
     "This ledge is barely a foot wide. One wrong step and you're off!", "I kept my footing, at least.",
     "Mind that little ledge over the chain. Someone dropped something up there."),
    (CL, 'CELESTE', 'Celeste', 'ace_f', 19, 14, 'E', 4, 20, [('Gardevoir', 54), ('Mawile', 54), ('Altaria', 54)],
     "Last ledge before the top. I won't let you past easily.", "Go on, then. The last cave is yours.",
     "The cave at the top comes out by Victory Village. Rest there before the League."),
    # the caves
    (C1, 'GOPAL', 'Gopal', 'hiker', 17, 39, 'W', 4, 20, [('Golem', 49), ('Steelix', 49)],
     "Every Badge in Tosa, eh? The Trail doesn't care!", "Ha! Maybe it does.",
     "Up on that bridge you can see the whole cave. Down here you just walk."),
    (C1, 'MARCUS', 'Marcus', 'ace_m', 16, 26, 'S', 4, 20, [('Aggron', 50), ('Gabite', 50), ('Klinklang', 50)],
     "Only the best get to the top. Prove it.", "All right, you've proved it.",
     "This is just the start. The cliff outside is worse."),
    (C1, 'HAFIZ', 'Hafiz', 'black_belt', 26, 13, 'W', 4, 20, [('Machamp', 50), ('Hariyama', 50)],
     "Hup! My Pokémon could move boulders!", "Hup... no...",
     "That boulder at the end of the hall wasn't always there. Something's behind it."),
    (C2, 'SHIRIN', 'Shirin', 'ace_f', 16, 35, 'W', 4, 20, [('Shelgon', 51), ('Fraxure', 51), ('Mawile', 51)],
     "Inside the mountain now. No turning back.", "You're tougher than you look.",
     "The way out is right at the top. Keep climbing."),
    (C2, 'ONG', 'Ong', 'expert_f', 28, 24, 'S', 4, 20, [('Medicham', 52), ('Dusclops', 52), ('Sableye', 52)],
     "I've walked this mountain for forty years. Have you a minute?", "Forty years, and still learning.",
     "Some of these walls crumble. A Pokémon could smash right through."),
    (C2, 'ARJUN', 'Arjun', 'psychic_m', 20, 12, 'E', 4, 20, [('Swoobat', 52), ('Gardevoir', 52), ('Bronzong', 52)],
     "I saw you coming. I saw you losing, too.", "I didn't see that.",
     "My visions aren't always right. Clearly."),
    (C3, 'ZHI_HAO', 'Zhi Hao', 'dragon_tamer', 10, 30, 'S', 4, 20, [('Druddigon', 53), ('Haxorus', 53), ('Garchomp', 53)],
     "Dragons live at the top of this mountain. So do I.", "My dragons bow to you.",
     "The way on goes round the pit. Don't fall in."),
    (C3, 'RIZAL', 'Rizal', 'ace_m', 6, 14, 'S', 4, 20, [('Excadrill', 54), ('Aggron', 54), ('Zweilous', 54)],
     "The League's close. Can you smell it?", "You'll do well up there.",
     "One more hall. Then it's Victory Village."),
    (C3, 'GHANI', 'Ghani', 'expert_m', 32, 5, 'W', 4, 20, [('Lucario', 55), ('Carbink', 55), ('Hariyama', 55)],
     "The last Trainer on the Trail. Nobody passes me without a fight.", "Nobody until now.",
     "Go on. Victory Village is through there, and the League after it."),
]

# ---- finds: map, x, y, kind (o ball, i hidden), item ------------------------------------------------------------------------------------
FINDS = [
    (F, 2, 31, 'o', 'BIG_ROOT'), (F, 3, 3, 'o', 'REVIVAL_HERB'), (F, 52, 6, 'o', 'ENERGY_ROOT'), (F, 27, 21, 'o', 'ENERGY_ROOT'),
    (F, 16, 44, 'o', 'HEAL_POWDER'), (F, 11, 10, 'o', 'REVIVAL_HERB'), (F, 46, 38, 'o', 'ENERGY_POWDER'),
    (CL, 20, 18, 'o', 'RARE_CANDY'), (CL, 35, 14, 'o', 'MAX_REVIVE'), (CL, 36, 43, 'o', 'FULL_RESTORE'),
    (C1, 4, 19, 'o', 'FULL_HEAL'), (C1, 30, 8, 'o', 'MAX_REPEL'), (C2, 41, 19, 'o', 'PP_UP'), (C2, 10, 7, 'o', 'FULL_RESTORE'),
    (C3, 25, 4, 'o', 'MAX_REVIVE'), (C3, 37, 13, 'o', 'RARE_CANDY'),
    (F, 14, 11, 'i', 'HEAL_POWDER'), (F, 6, 33, 'i', 'BIG_ROOT'), (F, 31, 26, 'i', 'ENERGY_ROOT'),
    (CL, 4, 59, 'i', 'MAX_ETHER'), (CL, 35, 31, 'i', 'REVIVE'),
    (C1, 45, 35, 'i', 'ULTRA_BALL'), (C2, 40, 27, 'i', 'MAX_ELIXIR'), (C3, 20, 31, 'i', 'FULL_RESTORE'),
]
FLAGNAME = {F: 'GALANGAL_FOREST', CL: 'CHALLENGERS_TRAIL_CLIFFS', C1: 'CHALLENGERS_TRAIL_1F', C2: 'CHALLENGERS_TRAIL_2F', C3: 'CHALLENGERS_TRAIL_3F'}
PLACE = {F: 'Galangal Forest', CL: "Challenger's Trail cliff", C1: "Challenger's Trail 1F", C2: "Challenger's Trail 2F", C3: "Challenger's Trail 3F"}

# ---- other people: map, gfx, x, y, facing, script name ------------------------------------------------------------------------------------
PEOPLE = [(F, 'OLD_WOMAN', 7, 19, 'S', 'Apothecary'), (F, 'NURSE', 28, 23, 'N', 'Nurse'), (F, 'FARMER_M', 14, 43, 'E', 'Gatherer'),
          (F, 'FARMER_F', 19, 43, 'W', 'Route1'), (F, 'BUG_CATCHER', 30, 34, 'L', 'Route2'),
          (C1, 'MAN_3', 5, 35, 'w', 'Route1'), (CL, 'EXPERT_F', 10, 70, 'w', 'Route1'), (C2, 'WOMAN_5', 8, 31, 'w', 'Route1'),
          (C3, 'MAN_3', 36, 5, 'w', 'Route1')]
BERRIES = [(F, 42, 7), (F, 42, 21), (F, 20, 5)]

# ---- warps: map -> [(x, y, dest map, dest warp)] in warp-id order -------------------------------------------------------------------------
WARPS = {F: [(55, 42, 'MAP_ROUTE305', 0), (55, 43, 'MAP_ROUTE305', 1), (0, 4, 'MAP_ROUTE304', 0), (0, 5, 'MAP_ROUTE304', 1)],
         C1: [(6, 41, 'MAP_CHALLENGER_GATE', 0), (41, 2, 'MAP_CHALLENGERS_TRAIL_CLIFFS', 0)],
         C2: [(6, 37, 'MAP_CHALLENGERS_TRAIL_CLIFFS', 1), (34, 1, 'MAP_CHALLENGERS_TRAIL_CLIFFS', 2)],
         C3: [(39, 1, 'MAP_POKEMON_LEAGUE', 2), (11, 37, 'MAP_CHALLENGERS_TRAIL_CLIFFS', 3)],
         CL: [(5, 66, 'MAP_CHALLENGERS_TRAIL_1F', 1), (5, 41, 'MAP_CHALLENGERS_TRAIL_2F', 0), (34, 29, 'MAP_CHALLENGERS_TRAIL_2F', 1),
              (33, 4, 'MAP_CHALLENGERS_TRAIL_3F', 1)]}
ROCKS = {C1: [(7, 14, 'R')], C2: [(36, 19, 'r'), (35, 34, 'r'), (35, 35, 'r')]}


def cells(m):
    j = json.load(open(os.path.join(ROOT, 'data', 'maps', m, 'map.json')))
    l = next(l for l in tslib.layouts()['layouts'] if l and l['id'] == j['layout'])
    return tslib.read_bin(l['blockdata_filepath'], l['width'])


def obj(gfx, x, y, el, move, script, flag='0', ttype='TRAINER_TYPE_NONE', sight='0'):
    return {'graphics_id': 'OBJ_EVENT_GFX_' + gfx, 'x': x, 'y': y, 'elevation': el, 'movement_type': move,
            'movement_range_x': 1 if move.endswith('WANDER_AROUND') else 0, 'movement_range_y': 1 if move.endswith('WANDER_AROUND') else 0,
            'trainer_type': ttype, 'trainer_sight_or_berry_tree_id': str(sight), 'script': script, 'flag': flag}


def plan():
    """-> events per map, claims, problems"""
    problems = []; ev = {m: {'object_events': [], 'bg_events': [], 'warp_events': []} for m in (F, CL, C1, C2, C3)}
    grid = {m: cells(m) for m in ev}
    def at(m, x, y, what, want=0):
        v = grid[m][y][x]; col, el = v >> 10 & 3, v >> 12
        if col != want: problems.append('%s (%d,%d) %s: collision %d' % (m, x, y, what, col))
        return el if el not in (0, 15) else 3
    claims = {'item': [], 'hide': [], 'slots': []}
    for m, gfx, x, y, f, name in PEOPLE:
        ev[m]['object_events'].append(obj(gfx, x, y, at(m, x, y, name), FACE[f], '%s_EventScript_%s' % (m, name)))
    for i, (m, key, name, cls, x, y, f, sight, ivs, team, *_t) in enumerate(TRAINERS):
        ev[m]['object_events'].append(obj(GFX[cls], x, y, at(m, x, y, name), FACE[f], '%s_EventScript_%s' % (m, key.title().replace('_', '')),
                                          ttype='TRAINER_TYPE_NORMAL', sight=sight))
        claims['slots'].append(('TRAINER_%s_%s' % (key, 'GALANGAL' if m == F else 'TRAIL'), SLOTS[i], PLACE[m]))
    for m, lst in ROCKS.items():
        for x, y, k in lst:
            ev[m]['object_events'].append(obj('PUSHABLE_BOULDER' if k == 'R' else 'BREAKABLE_ROCK', x, y, at(m, x, y, 'rock'), 'MOVEMENT_TYPE_NONE',
                                              'EventScript_StrengthBoulder' if k == 'R' else 'EventScript_RockSmash'))
    for (m, x, y), (bt, n, b) in zip(BERRIES, BERRY_TREES):
        ev[m]['object_events'].append(obj('BERRY_TREE', x, y, at(m, x, y, bt), 'MOVEMENT_TYPE_BERRY_TREE_GROWTH', 'BerryTreeScript', sight=bt))
    io, ih = iter(ITEM_FLAGS), iter(HIDE_FLAGS); seen = {}
    for m, x, y, k, item in FINDS:
        base = 'FLAG_%s_%s_%s' % ('ITEM' if k == 'o' else 'HIDDEN_ITEM', FLAGNAME[m], item)
        seen[base] = seen.get(base, 0) + 1
        name = base + ('_%d' % seen[base] if [f[4] for f in FINDS if f[0] == m and f[3] == k].count(item) > 1 else '')
        if k == 'o':
            claims['item'].append((name, next(io), PLACE[m]))
            ev[m]['object_events'].append(obj('ITEM_BALL', x, y, at(m, x, y, item), 'MOVEMENT_TYPE_NONE', 'Common_EventScript_FindItem', name, sight='ITEM_' + item))
        else:
            claims['hide'].append((name, next(ih), PLACE[m]))
            ev[m]['bg_events'].append({'type': 'hidden_item', 'x': x, 'y': y, 'elevation': at(m, x, y, item), 'item': 'ITEM_' + item, 'flag': name})
    for m, lst in WARPS.items():
        for x, y, dm, dw in lst:
            ev[m]['warp_events'].append({'x': x, 'y': y, 'elevation': 0, 'dest_map': dm, 'dest_warp_id': str(dw)})
    # nobody stands on anybody else
    for m in ev:
        pos = [(o['x'], o['y']) for o in ev[m]['object_events']] + [(b['x'], b['y']) for b in ev[m]['bg_events']] + [(w['x'], w['y']) for w in ev[m]['warp_events']]
        dup = {p for p in pos if pos.count(p) > 1}
        if dup: problems.append('%s: two things on %s' % (m, sorted(dup)))
    return ev, claims, problems


# ---- scripts ----------------------------------------------------------------------------------------------------------------------------
def esc(s): return s.replace('"', '\\"')


def trainer_scripts(m):
    out = []
    for m2, key, name, cls, x, y, f, sight, ivs, team, intro, defeat, after in TRAINERS:
        if m2 != m: continue
        k = key.title().replace('_', ''); t = 'TRAINER_%s_%s' % (key, 'GALANGAL' if m == F else 'TRAIL')
        out.append('script %s_EventScript_%s {\n    trainerbattle_single(%s, %s_Text_%sIntro, %s_Text_%sDefeat)\n'
                   '    msgbox(format("%s"), MSGBOX_AUTOCLOSE)\n    end\n}\n\ntext %s_Text_%sIntro {\n    format("%s")\n}\n\n'
                   'text %s_Text_%sDefeat {\n    format("%s")\n}\n' % (m, k, t, m, k, m, k, esc(after), m, k, esc(intro), m, k, esc(defeat)))
    return '\n'.join(out)


FOREST_SCRIPTS = r'''mapscripts GalangalForest_MapScripts {
    MAP_SCRIPT_ON_TRANSITION {
        if (!flag(FLAG_GALANGAL_BERRIES_PLANTED)) {
            setberrytree(BERRY_TREE_GALANGAL_1, BERRY_ID_RAWST, BERRY_STAGE_BERRIES)
            setberrytree(BERRY_TREE_GALANGAL_2, BERRY_ID_PECHA, BERRY_STAGE_BERRIES)
            setberrytree(BERRY_TREE_GALANGAL_3, BERRY_ID_CHESTO, BERRY_STAGE_BERRIES)
            setflag(FLAG_GALANGAL_BERRIES_PLANTED)
        }
    }
}

// Ama the apothecary turns the forest's roots into medicines (the owner's recipes, 26 Dec 2026)
script GalangalForest_EventScript_Apothecary {
    lock
    faceplayer
    msgbox(format("I'm Ama. I've made medicine from this forest's roots for fifty years.\pBring me a root and I'll make you something better. Which one have you got?"))
    dynmultichoice(0, 0, FALSE, 5, 0, DYN_MULTICHOICE_CB_NONE, "Energy Powder", "Energy Root", "Heal Powder", "Revival Herb", "Nothing today")
    switch (var(VAR_RESULT)) {
        case 0:
            setvar(VAR_0x8004, ITEM_ENERGY_POWDER)
            setvar(VAR_0x8005, ITEM_SUPER_POTION)
            setvar(VAR_0x8006, 1)
        case 1:
            setvar(VAR_0x8004, ITEM_ENERGY_ROOT)
            setvar(VAR_0x8005, ITEM_HYPER_POTION)
            setvar(VAR_0x8006, 1)
        case 2:
            setvar(VAR_0x8004, ITEM_HEAL_POWDER)
            setvar(VAR_0x8005, ITEM_FULL_HEAL)
            setvar(VAR_0x8006, 1)
        case 3:
            setvar(VAR_0x8004, ITEM_REVIVAL_HERB)
            setvar(VAR_0x8005, ITEM_REVIVE)
            setvar(VAR_0x8006, 2)
        default:
            msgbox(format("Come back when your Bag smells of roots, dear."))
            release
            end
    }
    checkitem(VAR_0x8004)
    if (var(VAR_RESULT) == FALSE) {
        bufferitemname(STR_VAR_1, VAR_0x8004)
        msgbox(format("You've no {STR_VAR_1} on you. They grow all over this forest, if you look."))
        release
        end
    }
    checkitemspace(VAR_0x8005, VAR_0x8006)
    if (var(VAR_RESULT) == FALSE) {
        msgbox(format("Your Bag's too full to carry it. Make some room first."))
        release
        end
    }
    removeitem(VAR_0x8004)
    msgbox(format("Grind it, steep it, strain it... There!"))
    giveitem(VAR_0x8005, VAR_0x8006)
    msgbox(format("Bitter roots make the best medicine. Always have."))
    release
}

script GalangalForest_EventScript_Nurse {
    msgbox(format("I'm from the Pokémon Centre at Challenger Gate. Before the League season we gather galangal for the Centre's tea.\pEvery Trainer on the Trail comes through us first, and they all arrive exhausted."), MSGBOX_NPC)
}

script GalangalForest_EventScript_Gatherer {
    lock
    faceplayer
    if (flag(FLAG_DAILY_GALANGAL_HEAL_POWDER)) {
        msgbox(format("That's all I've dried today. Come back tomorrow and there'll be more."))
        release
        end
    }
    msgbox(format("I dig roots here every morning and dry them by the tent. Here, take a bag of powder."))
    giveitem(ITEM_HEAL_POWDER)
    if (var(VAR_RESULT) == TRUE) {
        setflag(FLAG_DAILY_GALANGAL_HEAL_POWDER)
        msgbox(format("It's bitter, so your Pokémon won't thank you. But it'll cure what ails them."))
    }
    release
}

'''

CLIFF_HEAD = r'''mapscripts ChallengersTrail_Cliffs_MapScripts {}

// the chains on the cliff: field_control_avatar.c sends the player here when they face one (up or down)
script ChallengersTrail_EventScript_Chain {
    lockall
    msgbox(format("A chain is bolted into the rock. The League put these here for challengers.\pClimb it?"), MSGBOX_YESNO)
    if (var(VAR_RESULT) == NO) {
        releaseall
        end
    }
    closemessage
    setfieldeffectargument(0, ROCK_CLIMB_CHAIN)
    dofieldeffect(FLDEFF_USE_ROCK_CLIMB)
    waitstate
    releaseall
}

'''

GATE_GUARD = r'''
// --- Challenger's Trail badge guard (dev_scripts/galangal/install_events.py) ---
script ChallengerGate_EventScript_BadgeGuard {
    lock
    faceplayer
    if (flag(FLAG_BADGE01_GET) && flag(FLAG_BADGE02_GET) && flag(FLAG_BADGE03_GET) && flag(FLAG_BADGE04_GET) && flag(FLAG_BADGE05_GET) && flag(FLAG_BADGE06_GET) && flag(FLAG_BADGE07_GET) && flag(FLAG_BADGE08_GET)) {
        msgbox(format("All eight of Tosa's Badges. Go on through, and good luck on the Trail."))
    } else {
        msgbox(format("Only Trainers with all eight of Tosa's Badges may walk Challenger's Trail."))
    }
    release
}

script ChallengerGate_EventScript_BadgeCheck {
    if (flag(FLAG_BADGE01_GET) && flag(FLAG_BADGE02_GET) && flag(FLAG_BADGE03_GET) && flag(FLAG_BADGE04_GET) && flag(FLAG_BADGE05_GET) && flag(FLAG_BADGE06_GET) && flag(FLAG_BADGE07_GET) && flag(FLAG_BADGE08_GET)) {
        setvar(VAR_TEMP_1, 1)
        end
    }
    lockall
    applymovement(LOCALID_TRAIL_GUARD, Common_Movement_FaceLeft)
    waitmovement(0)
    msgbox(format("Hold on! Only Trainers with all eight of Tosa's Badges may walk Challenger's Trail."))
    closemessage
    applymovement(OBJ_EVENT_ID_PLAYER, ChallengerGate_Movement_StepBack)
    waitmovement(0)
    releaseall
}

movement ChallengerGate_Movement_StepBack {
    walk_down
}
// --- end badge guard ---
'''


def keep_generated(path):
    s = open(path).read()
    a = s.find('// --- route_people.py (generated) ---')
    return s[a:] if a >= 0 else ''


def write_scripts():
    for m in (F, CL, C1, C2, C3):
        p = os.path.join(ROOT, 'data', 'maps', m, 'scripts.pory'); gen = keep_generated(p)
        head = FOREST_SCRIPTS if m == F else CLIFF_HEAD if m == CL else 'mapscripts %s_MapScripts {}\n\n' % m
        open(p, 'w').write(head + trainer_scripts(m) + '\n' + gen)
    p = os.path.join(ROOT, 'data', 'maps', 'ChallengerGate', 'scripts.pory'); s = open(p).read()
    if 'BadgeGuard' not in s: open(p, 'w').write(s.rstrip('\n') + '\n' + GATE_GUARD)


def write_maps(ev):
    for m, e in ev.items():
        p = os.path.join(ROOT, 'data', 'maps', m, 'map.json'); j = json.load(open(p))
        j.update(e); j['coord_events'] = []
        if m in (F, CL): j['connections'] = None
        if m == F: j['canopy'] = True
        open(p, 'w').write(json.dumps(j, indent=2, ensure_ascii=False) + '\n')
    p = os.path.join(ROOT, 'data', 'maps', 'ChallengerGate', 'map.json'); j = json.load(open(p))
    j['connections'] = [c for c in j['connections'] if c['map'] != 'MAP_CHALLENGERS_TRAIL_CLIFFS']
    if not any(o.get('local_id') == 'LOCALID_TRAIL_GUARD' for o in j['object_events']):
        g = obj('POLICEMAN', 37, 21, 3, 'MOVEMENT_TYPE_FACE_LEFT', 'ChallengerGate_EventScript_BadgeGuard'); g = {'local_id': 'LOCALID_TRAIL_GUARD', **g}
        j['object_events'].append(g)
        j['coord_events'].append({'type': 'trigger', 'x': 36, 'y': 21, 'elevation': 3, 'var': 'VAR_TEMP_1', 'var_value': '0',
                                  'script': 'ChallengerGate_EventScript_BadgeCheck'})
    open(p, 'w').write(json.dumps(j, indent=2, ensure_ascii=False) + '\n')


def claim_flags(claims):
    p = os.path.join(ROOT, 'include', 'constants', 'flags.h'); s = open(p).read()
    todo = [(n, v, place) for n, v, place in claims['item'] + claims['hide']] + [(n, v, 'Galangal Forest: its three berry trees have had their first berries') for n, v in STORY.items()]
    for name, val, place in todo:
        m = re.search(r'^#define (FLAG_\w+)(\s+)0x0*%X(\s*)// FREE[^\n]*$' % val, s, re.M | re.I)
        if not m:
            if re.search(r'^#define %s\b' % name, s, re.M): continue
            sys.exit('flag 0x%X is not FREE' % val)
        new = '#define %s%s0x%03X // %s (was %s)' % (name, ' ' * max(1, 37 - len(name)), val, place, m.group(1))
        s = s[:m.start()] + new + s[m.end():]
    name, old = DAILY
    if old in s.split('flags.h')[0] or re.search(r'^#define %s\b' % old, s, re.M):
        s = re.sub(r'^#define %s(\s+)\(DAILY_FLAGS_START \+ 0x3\)\s*// Unused Flag' % old,
                   '#define %s     (DAILY_FLAGS_START + 0x3)  // Galangal Forest: the root gatherer\'s Heal Powder (was %s)' % (name, old), s, flags=re.M)
    open(p, 'w').write(s)


def claim_trainers(claims):
    p = os.path.join(ROOT, 'include', 'constants', 'opponents.h'); s = open(p).read()
    q = os.path.join(ROOT, 'src', 'data', 'trainers.party'); party = open(q).read()
    for (name, slot, place), t in zip(claims['slots'], TRAINERS):
        m = re.search(r'^#define (TRAINER_\w+)\s+%d\s*// FREE\s*$' % slot, s, re.M)
        if not m:
            if re.search(r'^#define %s\b' % name, s, re.M): continue
            sys.exit('slot %d is not FREE' % slot)
        old = m.group(1)
        s = s[:m.start()] + '#define %s%s%d // %s (was %s)' % (name, ' ' * max(1, 37 - len(name)), slot, place, old) + s[m.end():]
        _, key, tname, cls, x, y, f, sight, ivs, team, *_r = t
        c, pic, gender, music = CLASS[cls]
        iv = '%d HP / %d Atk / %d Def / %d SpA / %d SpD / %d Spe' % ((ivs,) * 6)
        block = '=== %s ===\nName: %s\nClass: %s\nPic: %s\nGender: %s\nMusic: %s\nDouble Battle: No\nAI: Basic Trainer\n\n' % (name, tname, c, pic, gender, music)
        block += '\n'.join('%s\nLevel: %d\nIVs: %s\n' % (sp, lv, iv) for sp, lv in team) + '\n'
        a = party.index('=== %s ===' % old); b = party.find('\n=== ', a + 1)
        party = party[:a] + block + (party[b + 1:] if b >= 0 else '')
    open(p, 'w').write(s); open(q, 'w').write(party)


def berry_trees():
    p = os.path.join(ROOT, 'include', 'constants', 'berry.h'); s = open(p).read()
    if 'BERRY_TREE_GALANGAL_1' in s: return
    add = '// Galangal Forest\n' + ''.join('#define %s %d\n' % (n, v) for n, v, _ in BERRY_TREES) + '\n'
    s = s.replace('// Remainder are unused', add + '// Remainder are unused'); open(p, 'w').write(s)


if __name__ == '__main__':
    ev, claims, problems = plan()
    for m, e in ev.items(): print(m, {k: len(v) for k, v in e.items()})
    print('item flags', len(claims['item']), 'hidden', len(claims['hide']), 'trainers', len(claims['slots']))
    for p in problems: print('PROBLEM', p)
    if WRITE:
        if problems: sys.exit('not written')
        write_maps(ev); write_scripts(); claim_flags(claims); claim_trainers(claims); berry_trees(); print('wrote')
