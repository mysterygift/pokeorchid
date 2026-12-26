"""G6: rematches for Tosa's eight Gym Leaders, the Elite Four and Haru (docs/orchid/story_plan.md). Run again whenever: each
step puts its piece in once, and a second run changes nothing.

The Leaders use Sevii's S12 scheme (dev_scripts/sevii/phase12.py): once the player is Champion, each Leader whose Badge
they have asks for a battle, YES/NO, once a day, with a stronger team. Their teams go in the old Hoenn Leaders' second
slots (TRAINER_ROXANNE_2 and so on, which were kept for this); the "beaten again today" flags are vanilla unused flags
inside the daily block, so the day change clears them with the rest.

The League changes after the first Hall of Fame: with FLAG_IS_CHAMPION set, the Elite Four and Haru say a shorter
welcome and use their second teams (free slots 430 to 433 and 437). The League itself is the limit, so there's no daily
flag for it.

    python3 dev_scripts/g6_rematches/install.py
"""
import os
import re

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))


def rd(f): return open(os.path.join(ROOT, f), encoding='utf-8', newline='').read()


def wr(f, t):
    with open(os.path.join(ROOT, f), 'w', encoding='utf-8', newline='') as h: h.write(t)


IVS = 'IVs: 31 HP / 31 Atk / 31 Def / 31 SpA / 31 SpD / 31 Spe'


def mon(head, level, ability, moves):
    return f'{head}\nLevel: {level}\nAbility: {ability}\n{IVS}\n' + ''.join(f'- {m}\n' for m in moves)


# ---------------------------------------------------------------- the Leaders
# name, Badge, map, the script that talks to them, old Hoenn slot, Pic/Gender/Music, double battle, team
LEADERS = [
    ('HANA', 1, 'TimahCity_Gym', 'TimahCity_Gym_EventScript_Leader', 'ROXANNE', ('Hana', 'Female'), False, [
        mon('Ludicolo', 67, 'Swift Swim', ['Giga Drain', 'Surf', 'Ice Beam', 'Fake Out']),
        mon('Vileplume', 67, 'Chlorophyll', ['Giga Drain', 'Sludge Bomb', 'Moonblast', 'Sleep Powder']),
        mon('Breloom', 68, 'Technician', ['Mach Punch', 'Bullet Seed', 'Spore', 'Rock Tomb']),
        mon('Sawsbuck', 67, 'Sap Sipper', ['Horn Leech', 'Double-Edge', 'Jump Kick', 'Swords Dance']),
        mon('Roserade', 68, 'Natural Cure', ['Leaf Storm', 'Sludge Bomb', 'Shadow Ball', 'Spikes']),
        mon('Iyepure @ Miracle Seed', 70, 'Leaf Guard', ['Leaf Blade', 'Extreme Speed', 'Double-Edge', 'Synthesis']),
    ]),
    ('MERU', 2, 'FaberTown_Gym', 'FaberTown_Gym_EventScript_Meru', 'BRAWLY', ('Meru', 'Male'), False, [
        mon('Medicham', 67, 'Pure Power', ['High Jump Kick', 'Zen Headbutt', 'Ice Punch', 'Bullet Punch']),
        mon('Hitmonlee', 67, 'Reckless', ['High Jump Kick', 'Knock Off', 'Blaze Kick', 'Fake Out']),
        mon('Hitmonchan', 67, 'Iron Fist', ['Drain Punch', 'Ice Punch', 'Thunder Punch', 'Mach Punch']),
        mon('Hitmontop', 68, 'Intimidate', ['Triple Axel', 'Close Combat', 'Sucker Punch', 'Rapid Spin']),
        mon('Sawk', 68, 'Sturdy', ['Close Combat', 'Stone Edge', 'Knock Off', 'Bulk Up']),
        mon('Toxicroak @ Black Belt', 70, 'Poison Touch', ['Drain Punch', 'Gunk Shot', 'Sucker Punch', 'Swords Dance']),
    ]),
    ('MARIA', 3, 'BuraCity_Gym', 'BuraCity_Gym_EventScript_Maria', 'FLANNERY', ('Maria', 'Female'), False, [
        mon('Delcatty', 67, 'Wonder Skin', ['Fake Out', 'Double-Edge', 'Sucker Punch', 'Sing']),
        mon('Persian', 67, 'Technician', ['Fake Out', 'Bite', 'Aerial Ace', 'Hypnosis']),
        mon('Espeon', 68, 'Magic Bounce', ['Psychic', 'Dazzling Gleam', 'Shadow Ball', 'Morning Sun']),
        mon('Meowstic-F', 67, 'Competitive', ['Psychic', 'Shadow Ball', 'Thunderbolt', 'Calm Mind']),
        mon('Laomeow @ Throat Spray\nShiny: Yes', 68, 'Punk Rock', ['Hyper Voice', 'Psychic', 'Shadow Ball', 'Sing']),
        mon('Purrchi @ Mystic Water', 70, 'Water Veil', ['Liquidation', 'Crunch', 'Aqua Jet', 'Hone Claws']),
    ]),
    ('TORK', 4, 'MoongroveCity_Gym', 'MoongroveCity_Gym_EventScript_Leader', 'TATE_AND_LIZA', ('Tork', 'Male'), True, [
        mon('Gliscor', 67, 'Hyper Cutter', ['High Horsepower', 'Knock Off', 'Acrobatics', 'Protect']),
        mon('Quagsire', 67, 'Water Absorb', ['Muddy Water', 'Yawn', 'Recover', 'Protect']),
        mon('Stunfisk', 67, 'Static', ['Discharge', 'Earth Power', 'Foul Play', 'Protect']),
        mon('Krookodile', 68, 'Moxie', ['Crunch', 'High Horsepower', 'Rock Slide', 'Protect']),
        mon('Gastrodon', 68, 'Storm Drain', ['Muddy Water', 'Earth Power', 'Ice Beam', 'Recover']),
        mon('Whiscash @ Soft Sand', 70, 'Oblivious', ['Earthquake', 'Waterfall', 'Zen Headbutt', 'Dragon Dance']),
    ]),
    ('MO', 5, 'SenokoCity_Gym', 'SenokoCity_Gym_EventScript_Leader', 'WATTSON', ('Mo', 'Male'), False, [
        mon('Manectric', 67, 'Lightning Rod', ['Thunderbolt', 'Flamethrower', 'Volt Switch', 'Snarl']),
        mon('Electivire', 67, 'Motor Drive', ['Wild Charge', 'Ice Punch', 'Cross Chop', 'Earthquake']),
        mon('Raichu', 68, 'Lightning Rod', ['Thunderbolt', 'Focus Blast', 'Grass Knot', 'Nasty Plot']),
        mon('Rotom-Fan', 67, 'Levitate', ['Air Slash', 'Thunderbolt', 'Will-O-Wisp', 'Volt Switch']),
        mon('Rotom-Frost', 68, 'Levitate', ['Blizzard', 'Thunderbolt', 'Shadow Ball', 'Thunder Wave']),
        mon('Magnezone @ Magnet', 70, 'Sturdy', ['Thunderbolt', 'Flash Cannon', 'Tri Attack', 'Thunder Wave']),
    ]),
    ('MARINA', 6, 'CorralCity_Gym', 'CorralCity_Gym_EventScript_Marina', 'WINONA', ('Marina', 'Female'), False, [
        mon('Pelipper', 67, 'Drizzle', ['Hurricane', 'Surf', 'Ice Beam', 'Tailwind']),
        mon('Azumarill', 67, 'Huge Power', ['Aqua Jet', 'Play Rough', 'Liquidation', 'Belly Drum']),
        mon('Tentacruel', 67, 'Clear Body', ['Sludge Bomb', 'Surf', 'Toxic Spikes', 'Rapid Spin']),
        mon('Palafin', 68, 'Zero to Hero', ['Jet Punch', 'Liquidation', 'Close Combat', 'Bulk Up']),
        mon('Torpesquid', 68, 'Swift Swim', ['Liquidation', 'Close Combat', 'Aqua Jet', 'Bulk Up']),
        mon('Wishiwashi @ Mystic Water', 70, 'Schooling', ['Hydro Pump', 'Liquidation', 'Ice Beam', 'Earthquake']),
    ]),
    ('LARRY', 7, 'ChanguCity_Gym', 'ChanguCity_Gym_EventScript_Larry', 'NORMAN', ('Larry', 'Male'), False, [
        mon('Linoone', 67, 'Gluttony', ['Belly Drum', 'Extreme Speed', 'Shadow Claw', 'Stomping Tantrum']),
        mon('Slaking', 68, 'Truant', ['Double-Edge', 'Earthquake', 'Knock Off', 'Slack Off']),
        mon('Oinkologne', 67, 'Thick Fat', ['Body Slam', 'High Horsepower', 'Yawn', 'Play Rough']),
        mon('Dudunsparce', 68, 'Serene Grace', ['Hyper Drill', 'Glare', 'Roost', 'Earthquake']),
        mon('Komala @ Sitrus Berry', 68, 'Comatose', ['Wood Hammer', 'Yawn', 'Sucker Punch', 'Body Slam']),
        mon('Swellow @ Silk Scarf', 70, 'Guts', ['Facade', 'Brave Bird', 'Quick Attack', 'U-turn']),
    ]),
    ('FREA', 8, 'InkaCity_Gym', 'InkaCity_Gym_EventScript_Leader', 'JUAN', ('Frea', 'Female'), False, [
        mon('Froslass', 67, 'Snow Cloak', ['Ice Beam', 'Shadow Ball', 'Spikes', 'Thunderbolt']),
        mon('Weavile', 68, 'Pressure', ['Triple Axel', 'Knock Off', 'Ice Shard', 'Low Kick']),
        mon('Vanilluxe', 67, 'Snow Warning', ['Blizzard', 'Freeze-Dry', 'Flash Cannon', 'Aurora Veil']),
        mon('Pinguin', 67, 'Snow Cloak', ['Icicle Crash', 'Brave Bird', 'Ice Shard', 'Roost']),
        mon('Walrein', 68, 'Thick Fat', ['Ice Beam', 'Surf', 'Earthquake', 'Yawn']),
        mon('Avalugg @ Never-Melt Ice', 70, 'Sturdy', ['Avalanche', 'Body Press', 'Iron Defense', 'Recover']),
    ]),
]

# asked, said no, beaten (the battle's own text), after, and already today. \\p is a new page in the game
LINES = {
    'HANA': ("Back in my garden? Everything has grown since you were here, my Pokémon most of all.\\pShall I show you?",
             "Then stop and smell the orchids on your way out.",
             "Pruned right back again! They'll grow thicker for it.",
             "Come again tomorrow. A garden needs a day to recover.",
             "We've battled once today. Let the soil rest, and come back tomorrow."),
    'MERU': ("Meru: No rounds this time, Champion. Straight to the Title Fight. Gloves on?",
             "Then go and skip some rope. I'll be here.",
             "Down again! And I got up slower.",
             "Same time tomorrow. I'll be fitter. You'd better be too.",
             "One fight a day. Even I have to ice my shins. Tomorrow!"),
    'MARIA': ("Maria: Hello again, dear! No gachapon today. My kitties want to meet your own Pokémon. Shall we?",
              "Take your time, dear. The cats do.",
              "My poor kitties! Noodles are on me again, then.",
              "Come back tomorrow, dear. I'm feeling lucky. I always am.",
              "The cats are having their nap, dear. Come back tomorrow."),
    'TORK': ("Tork: Back for another cast? My Pokémon have been biting all week. Fish in pairs again?",
             "Patience. The fish aren't going anywhere.",
             "Got away from me again. The big ones always do.",
             "Come back tomorrow. The tide'll be different.",
             "I've fished enough for one day. The tide's out. Tomorrow."),
    'MO': ("Wahahah! The Champion! The turbines are flat out today. Want the full voltage again?",
           "Fine, fine. I'll keep it on standby.",
           "Wahahah! Short-circuited twice!",
           "Come back tomorrow. I'll have the grid charged up again.",
           "My team's recharging. The overnight rate's cheaper. Tomorrow!"),
    'MARINA': ("Marina: The Champion, back in the deep end! The current's strong today. Dive in again?",
               "The sea will still be here.",
               "You read the tide again. I'll have to swim further out.",
               "Come back tomorrow. It's a different sea every day.",
               "We've been under once today. Tomorrow, when the water's clear."),
    'LARRY': ("Larry: Oh. You again. The League says I have to offer you a rematch. So. Rematch?",
              "Good. I'll get back to my nap.",
              "…Well. That's that, then. Again.",
              "Tomorrow, if you must. I'll be here. Unfortunately.",
              "One battle a day. That's normal. Come back tomorrow."),
    'FREA': ("You're back on my list, Champion. I have one slot free today. Shall I book you in?",
             "Noted. I'll pencil you in for another day.",
             "Hm. That's two entries in the losses column.",
             "Same slot tomorrow, then. Don't be late.",
             "Today's slot is taken. Come back tomorrow. On time."),
}

# ---------------------------------------------------------------- the League
# name, slot to take (FREE), room, the script, the line it battles on, Pic/Gender/Music/Mugshot, items, team
LEAGUE = [
    ('SIYA', 'CYNDY_2', 'SidneysRoom', 'Sidney', 'Sage Leader', 'Male', 'Purple', 2, [
        mon('Sableye', 69, 'Prankster', ['Will-O-Wisp', 'Foul Play', 'Recover', 'Knock Off']),
        mon('Trevenant', 69, 'Natural Cure', ['Horn Leech', 'Poltergeist', 'Leech Seed', 'Will-O-Wisp']),
        mon('Golurk', 70, 'Iron Fist', ['Earthquake', 'Shadow Punch', 'Ice Punch', 'Drain Punch']),
        mon('Chandelure', 70, 'Flash Fire', ['Flamethrower', 'Shadow Ball', 'Energy Ball', 'Confuse Ray']),
        mon('Mismagius', 70, 'Levitate', ['Shadow Ball', 'Dazzling Gleam', 'Thunderbolt', 'Nasty Plot']),
        mon('Dusknoir @ Leftovers', 73, 'Pressure', ['Poltergeist', 'Ice Punch', 'Earthquake', 'Pain Split']),
    ]),
    ('FUE', 'CYNDY_3', 'PhoebesRoom', 'Phoebe', 'Leader Flannery', 'Female', 'Pink', 2, [
        mon('Torkoal', 69, 'Drought', ['Eruption', 'Solar Beam', 'Body Press', 'Yawn']),
        mon('Talonflame @ Sitrus Berry', 69, 'Gale Wings', ['Brave Bird', 'Flare Blitz', 'U-turn', 'Roost']),
        mon('Arcanine', 70, 'Intimidate', ['Flare Blitz', 'Extreme Speed', 'Wild Charge', 'Play Rough']),
        mon('Ninetales', 70, 'Flash Fire', ['Nasty Plot', 'Fire Blast', 'Solar Beam', 'Extrasensory']),
        mon('Houndoom', 70, 'Flash Fire', ['Flamethrower', 'Dark Pulse', 'Sludge Bomb', 'Nasty Plot']),
        mon('Volcarona @ Charcoal', 73, 'Flame Body', ['Quiver Dance', 'Fiery Dance', 'Bug Buzz', 'Giga Drain']),
    ]),
    ('STERN', 'CYNDY_4', 'GlaciasRoom', 'Glacia', 'Elite Four Drake', 'Male', 'Blue', 2, [
        mon('Skarmory', 69, 'Sturdy', ['Spikes', 'Steel Wing', 'Drill Peck', 'Roost']),
        mon('Dhelmise', 70, 'Steelworker', ['Anchor Shot', 'Phantom Force', 'Power Whip', 'Earthquake']),
        mon('Empoleon', 69, 'Torrent', ['Surf', 'Flash Cannon', 'Ice Beam', 'Knock Off']),
        mon('SPECIES_KINGLER_DELTA', 70, 'Shell Armor', ['Crabhammer', 'Flare Blitz', 'Iron Head', 'Swords Dance']),
        mon('SPECIES_GYARADOS_DELTA', 70, 'Intimidate', ['Dragon Dance', 'Iron Head', 'Wild Charge', 'Crunch']),
        mon('SPECIES_MAWLUSC @ Leftovers', 73, 'Strong Jaw', ['Crunch', 'Iron Head', 'Liquidation', 'Ice Fang']),
    ]),
    ('MAWRAY', 'CYNDY_5', 'DrakesRoom', 'Drake', 'Elite Four Glacia', 'Female', 'Green', 2, [
        mon('Altaria', 69, 'Natural Cure', ['Dragon Dance', 'Dragon Claw', 'Earthquake', 'Roost']),
        mon('Dragalge', 69, 'Poison Touch', ['Sludge Bomb', 'Dragon Pulse', 'Scald', 'Toxic Spikes']),
        mon('Dracovish', 70, 'Strong Jaw', ['Fishious Rend', 'Dragon Rush', 'Crunch', 'Psychic Fangs']),
        mon('Kingdra @ Scope Lens', 70, 'Sniper', ['Dragon Pulse', 'Hydro Pump', 'Ice Beam', 'Focus Energy']),
        mon('Goodra', 70, 'Sap Sipper', ['Dragon Pulse', 'Muddy Water', 'Flamethrower', 'Thunderbolt']),
        mon('Dragapult @ Sitrus Berry', 73, 'Clear Body', ['Dragon Darts', 'Phantom Force', 'U-turn', 'Flamethrower']),
    ]),
    ('HARU_CHAMPION', 'MADELINE_2', 'ChampionsRoom', 'Haru', 'Wally', 'Male', 'Yellow', 4, [
        mon('Torpesquid', 72, 'Reckless', ['Liquidation', 'Close Combat', 'Aqua Jet', 'Bulk Up']),
        mon('Gengar', 72, 'Cursed Body', ['Shadow Ball', 'Sludge Bomb', 'Thunderbolt', 'Hypnosis']),
        mon('Typhlosion', 72, 'Blaze', ['Eruption', 'Flamethrower', 'Focus Blast', 'Extrasensory']),
        mon('Togekiss', 73, 'Serene Grace', ['Air Slash', 'Dazzling Gleam', 'Aura Sphere', 'Roost']),
        mon('Metagross', 73, 'Clear Body', ['Meteor Mash', 'Zen Headbutt', 'Earthquake', 'Bullet Punch']),
        mon('Haxorus (M) @ Sitrus Berry', 75, 'Mold Breaker', ['Dragon Dance', 'Dragon Claw', 'Earthquake', 'Crunch']),
    ]),
]

# the welcome when the player is already Champion; Haru also gets a defeat line and an after line
LEAGUE_LINES = {
    'SIYA': "Welcome back, Champion. I swept this floor again this morning.\\pMy Ghost-type Pokémon swept it last night, a good deal harder than before.",
    'FUE': "The Champion's back! I've kept the fire going since your last visit.\\pLet's find out which of us burns brighter now!",
    'STERN': "Welcome back aboard, Champion. I have taken on more crew since you last sailed with us.\\pBrace yourself.",
    'MAWRAY': "You came down again. Good.\\pSince your last visit, mine have been diving even deeper.",
    'HARU_CHAMPION': "Haru: {PLAYER}! You came back up!\\pThe title's yours, but I've trained every single day since. I'm still looking for the ultimate Pokémon.\\pLet's look again!",
}
HARU_DEFEAT = "Beaten again, and I'm still smiling. Great work, Haxorus."
HARU_POST = "Haru: You're still the Champion, {PLAYER}. I'll keep looking, and you keep coming back. Deal?"


# ---------------------------------------------------------------- the slots and flags
def slots():
    f = 'include/constants/opponents.h'; t = rd(f)
    for n, _b, _m, _s, old, *_ in LEADERS:
        t = re.sub(rf'^#define TRAINER_{old}_2\s+(\d+)\s*$', lambda m: f'#define {"TRAINER_LEADER_" + n + "_2":<35} {m[1]} // G6 rematch (was TRAINER_{old}_2)', t, flags=re.M)
    for n, old, *_ in LEAGUE:
        t = re.sub(rf'^#define TRAINER_{old}\s+(\d+) // FREE$', lambda m: f'#define {"TRAINER_" + n + "_2":<35} {m[1]} // G6 League rematch (was TRAINER_{old})', t, flags=re.M)
    wr(f, t)
    f = 'src/battle_setup.c'; t = rd(f)
    for n, _b, _m, _s, old, *_ in LEADERS:
        t = t.replace(f'TRAINER_{old}_1, TRAINER_{old}_2,', f'TRAINER_{old}_1, TRAINER_LEADER_{n}_2,')
    wr(f, t)


def teams():
    f = 'src/data/trainers.party'; t = rd(f)

    def put(old, new, body):
        nonlocal t
        head = f'=== TRAINER_{old} ===\n'
        if head not in t:
            head = f'=== TRAINER_{new} ===\n'
        i = t.index(head); j = t.find('\n=== ', i + 1); j = len(t) if j < 0 else j + 1
        t = t[:i] + f'=== TRAINER_{new} ===\n' + body + t[j:]

    for n, _b, _m, _s, old, (pic, gender), double, team in LEADERS:
        body = (f'Name: {pic}\nClass: Leader\nPic: {pic}\nGender: {gender}\nMusic: {gender}\nItems: Full Restore / Full Restore\n'
                f'Double Battle: {"Yes" if double else "No"}\nAI: Basic Trainer / Smart Trainer / Ace Pokemon\n\n' + '\n'.join(team) + '\n')
        put(f'{old}_2', f'LEADER_{n}_2', body)
    for n, old, _room, _s, pic, gender, mug, items, team in LEAGUE:
        name = 'Haru' if n == 'HARU_CHAMPION' else n.title()
        cls = 'Champion' if n == 'HARU_CHAMPION' else 'Elite Four'
        music = gender if n == 'HARU_CHAMPION' else 'Elite Four'
        body = (f'Name: {name}\nClass: {cls}\nPic: {pic}\nGender: {gender}\nMusic: {music}\nItems: {" / ".join(["Full Restore"] * items)}\n'
                f'Double Battle: No\nAI: Basic Trainer / Smart Trainer / Smart Switching / Ace Pokemon\nMugshot: {mug}\n\n' + '\n'.join(team) + '\n')
        put(old, f'{n}_2', body)
    wr(f, t)


def flags():
    f = 'include/constants/flags.h'; t = rd(f)
    for k, (n, *_) in enumerate(LEADERS):
        num = 0x949 + k
        t = re.sub(rf'^#define FLAG_UNUSED_0x{num:03X}\s+\(DAILY_FLAGS_START \+ 0x{num - 0x920:02X}\) // Unused Flag$',
                   f'#define {"FLAG_DAILY_REMATCH_" + n:<43} (DAILY_FLAGS_START + 0x{num - 0x920:02X}) // G6: beaten {n.title()} again today (was FLAG_UNUSED_0x{num:03X})',
                   t, flags=re.M)
    wr(f, t)


# ---------------------------------------------------------------- the scripts
START, END = '// ------------------------------------------------------------------ G6: rematch\n', '// ------------------------------------------------------------------ end of G6\n'


def block(f, text):
    t = rd(f)
    if START in t: t = t[:t.index(START)] + t[t.index(END) + len(END):]
    wr(f, t.rstrip('\n') + '\n\n' + START + text + END)


def hook(f, script, line):
    t = rd(f); head = f'script {script} {{\n'; i = t.index(head) + len(head)
    if not t[i:].startswith(line): t = t[:i] + line + t[i:]
    wr(f, t)


def leaders():
    for n, badge, m, script, *_ in LEADERS:
        ask, no, beat, after, today = LINES[n]
        f = f'data/maps/{m}/scripts.pory'
        block(f, f'''// Once the player is Champion, once a day, with TRAINER_LEADER_{n}_2 (dev_scripts/g6_rematches/install.py)
script {m}_EventScript_Rematch {{
    lock
    faceplayer
    if (flag(FLAG_DAILY_REMATCH_{n})) {{
        msgbox(format("{today}"))
        release
        end
    }}
    msgbox(format("{ask}"), MSGBOX_YESNO)
    if (var(VAR_RESULT) == NO) {{
        msgbox(format("{no}"))
        release
        end
    }}
    closemessage
    trainerbattle_no_intro(TRAINER_LEADER_{n}_2, {m}_Text_RematchDefeat)
    setflag(FLAG_DAILY_REMATCH_{n})
    msgbox(format("{after}"))
    release
    end
}}

text {m}_Text_RematchDefeat {{
    format("{beat}")
}}
''')
        hook(f, script, f'    if (flag(FLAG_IS_CHAMPION) && flag(FLAG_BADGE0{badge}_GET)) {{\n        goto({m}_EventScript_Rematch)\n    }}\n')


def league():
    for n, _old, room, *_ in LEAGUE:
        m = f'EverGrandeCity_{room}'
        f = f'data/maps/{m}/scripts.pory'; t = rd(f)
        i = t.index(f'\ttrainerbattle_no_intro TRAINER_{n}, ')
        at = t.rindex('\tmsgbox', 0, i)                          # the welcome, just before the battle
        hookline = f'\tgoto_if_set FLAG_IS_CHAMPION, {m}_EventScript_Rematch\n'
        if hookline not in t:
            t = t[:at] + hookline + t[at:]
        haru = n == 'HARU_CHAMPION'
        if haru:                                                  # Haru's after line is first-time only: a shorter one on a rematch
            old = f'\tmsgbox {m}_Text_PostBattleSpeech, MSGBOX_DEFAULT\n'
            if f'{m}_EventScript_RematchPost\n' not in t:
                t = t.replace(old, f'\tgoto_if_set FLAG_IS_CHAMPION, {m}_EventScript_RematchPost\n' + old + f'{m}_EventScript_ComeWithMe:\n', 1)
        wr(f, t)
        defeat = f'{m}_Text_RematchDefeat' if haru else f'{m}_Text_Defeat'
        text = f'''// Once the player is Champion: a shorter welcome and the second team (dev_scripts/g6_rematches/install.py)
raw `
{m}_EventScript_Rematch::
\tmsgbox {m}_Text_RematchIntro, MSGBOX_DEFAULT
\ttrainerbattle_no_intro TRAINER_{n}_2, {defeat}
\tgoto {m}_EventScript_Defeated
\tend
'''
        if haru:
            text += f'''
{m}_EventScript_RematchPost::
\tmsgbox {m}_Text_RematchPost, MSGBOX_DEFAULT
\tgoto {m}_EventScript_ComeWithMe
'''
        text += f'''`

text {m}_Text_RematchIntro {{
    format("{LEAGUE_LINES[n]}")
}}
'''
        if haru:
            text += f'''
text {m}_Text_RematchDefeat {{
    format("{HARU_DEFEAT}")
}}

text {m}_Text_RematchPost {{
    format("{HARU_POST}")
}}
'''
        block(f, text)


if __name__ == '__main__':
    slots(); teams(); flags(); leaders(); league()
