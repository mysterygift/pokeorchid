"""S12: the Navel Cup and the Leaders' rematches (docs/orchid/sevii.md). Run again whenever: each step puts its piece in once.

After the arc (FLAG_SEVII_ARC_FINISHED), every Leader whose Badge the player has will battle again once a day, with a stronger team
(TRAINER_LEADER_<NAME>_2). Lance runs the Navel Cup in his Gym, once a day: four of the other seven, drawn at random and never the same
four as last time, one after another with no healing, then Lance. The draw is SeviiCup_Draw in src/sevii_gyms.c.

    .venv/bin/python -B dev_scripts/sevii/phase12.py
"""
import re
import sys
import os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import kit as K     # noqa: E402

# name, Badge, map, the script that talks to them, how many levels up, and the new Pokémon
LEADERS = [
    ('CELIO', 1, 'OneIsland_Gym', 'OneIsland_Gym_EventScript_Celio', 'Celio', 15,
     'Metagross @ Assault Vest\nLevel: 77\nAbility: Clear Body\nIVs: 31 HP / 31 Atk / 31 Def / 31 SpA / 31 SpD / 31 Spe\n- Meteor Mash\n- Zen Headbutt\n- Bullet Punch\n- Earthquake\n'),
    ('LOSTELLE', 2, 'TwoIsland_Gym', 'TwoIsland_Gym_EventScript_Lostelle', 'Lostelle', 14,
     'Alakazam @ Focus Sash\nLevel: 77\nAbility: Magic Guard\nIVs: 31 HP / 31 Atk / 31 Def / 31 SpA / 31 SpD / 31 Spe\n- Psychic\n- Shadow Ball\n- Focus Blast\n- Calm Mind\n'),
    ('JANINE', 3, 'ThreeIsland_Gym', 'ThreeIsland_Gym_EventScript_Janine', 'Janine', 13,
     'Toxicroak @ Black Sludge\nLevel: 77\nAbility: Dry Skin\nIVs: 31 HP / 31 Atk / 31 Def / 31 SpA / 31 SpD / 31 Spe\n- Gunk Shot\n- Drain Punch\n- Sucker Punch\n- Swords Dance\n'),
    ('LORELEI', 4, 'FourIsland_Gym', 'FourIsland_Gym_EventScript_Lorelei', 'Lorelei', 11,
     'Mamoswine\nLevel: 77\nAbility: Thick Fat\nIVs: 31 HP / 31 Atk / 31 Def / 31 SpA / 31 SpD / 31 Spe\n- Icicle Crash\n- Earthquake\n- Ice Shard\n- Stone Edge\n'),
    ('MORTY', 5, 'FiveIsland_Gym_B1F', 'FiveIsland_Gym_B1F_EventScript_Morty', 'Morty', 10,
     'Chandelure\nLevel: 77\nAbility: Flash Fire\nIVs: 31 HP / 31 Atk / 31 Def / 31 SpA / 31 SpD / 31 Spe\n- Shadow Ball\n- Flamethrower\n- Energy Ball\n- Calm Mind\n'),
    ('LUCY', 6, 'SixIsland_Gym_Stage', 'SixIsland_Gym_Stage_EventScript_Lucy', 'Lucy', 8,
     'Scizor @ Life Orb\nLevel: 77\nAbility: Technician\nIVs: 31 HP / 31 Atk / 31 Def / 31 SpA / 31 SpD / 31 Spe\n- Bullet Punch\n- U-turn\n- Superpower\n- Swords Dance\n'),
    ('CRAG', 7, 'SevenIsland_Gym_B1F', 'SevenIsland_Gym_B1F_EventScript_Crag', 'Crag', 7,
     'Tyranitar @ Chople Berry\nLevel: 77\nAbility: Sand Stream\nIVs: 31 HP / 31 Atk / 31 Def / 31 SpA / 31 SpD / 31 Spe\n- Stone Edge\n- Crunch\n- Earthquake\n- Dragon Dance\n'),
    ('LANCE', 8, 'NineIsland_Gym', 'NineIsland_Gym_EventScript_Lance', 'Lance', 6, None),
]

# what each says: asked for a rematch, said no, before the battle, beaten (the battle's own text), after, and already today; then
# the Navel Cup: walking on, and beaten there
LINES = {  # \p is a new page in the game
    'CELIO': ("Another battle? Oh, yes please. I've rebuilt the whole team since last time. Well, retrained. Rebuilt sounds like I took them apart.\pShall we?",
              "Oh. Of course. Sorry, I'll stop asking. No, I won't, actually.",
              "Right! Here's everything I've got, to three decimal places.",
              "Beaten again, and by more than last time. I measured.",
              "Come back tomorrow? I'll have changed something. Probably the wrong thing, but something.",
              "Sorry, I'm still mending the team from earlier. Tomorrow, please? I'll be ready by nine. Nine-ish.",
              "Sorry, Lance asked me along! I'm the first one through the door, I think. Or the second. Shall we?",
              "That's me out. Good luck with the rest. Lance has been stretching."),
    'LOSTELLE': ("You came back! I knew you would. Well, I guessed. A battle?",
                 "Ah. I didn't see that coming. That's twice now.",
                 "I'll try not to read your mind. I can't promise.",
                 "I saw that one coming and I still couldn't stop it.",
                 "Same time tomorrow? I've a feeling you'll say yes.",
                 "Not today. My Pokémon have done their thinking for the day. Tomorrow!",
                 "Surprise! No, you knew. Everyone knows. Let's begin.",
                 "Off you go. Mind the next one. That's a real hint."),
    'JANINE': ("A rematch. Good. My team has trained every day since you left. Have yours?",
               "Then train. I'll be here.",
               "No tricks this time. Only poison.",
               "Clean and quick. I've nothing to say against it.",
               "Tomorrow, then. Bring the same nerve.",
               "Once a day is enough. Rest your team. Come back tomorrow.",
               "Lance called. I came. Begin.",
               "Go on. And don't drop anything on the stairs."),
    'LORELEI': ("You again. I wondered when you'd come back. A battle, then?",
                "As you like. The ice will keep.",
                "Don't expect me to go easy. I never have.",
                "Hm. You've got colder since last time. I mean that kindly.",
                "Come back tomorrow, if you want another. I'll be here. I'm always here.",
                "Not today. Tomorrow. Bring a coat.",
                "Lance asked me to come. I don't usually do what I'm asked. Shall we?",
                "Well done. Don't tell anyone I said so."),
    'MORTY': ("You're back. They told me you would be. A battle?",
              "Another time, then. They'll wait. They're good at waiting.",
              "Let's see what you've learned.",
              "They're pleased. I think they like you.",
              "Tomorrow, if you'd like. The pillar's quiet in the mornings.",
              "We've had our battle today. Tomorrow. Mind the dark on the way out.",
              "Hello. I came the long way, over the water. Shall we?",
              "Good luck with the others. They're all here, you know. Even the ones you can't see."),
    'LUCY': ("You. Again.\p…\pYes. Let's.",
             "Fine.",
             "Don't be boring.",
             "Not boring.",
             "Tomorrow.",
             "Tomorrow.",
             "…Lance asked.",
             "Go."),
    'CRAG': ("Back again. Good. Rock doesn't mind being beaten. It just wants to be asked. Battle?",
             "Fair enough. I'll be here. I'm not going anywhere quickly.",
             "Same as last time. Only heavier.",
             "That's granite you've got there. I'll give you that.",
             "Tomorrow, if you like. I'll have had a think.",
             "One a day. That's how granite likes it. Come back tomorrow.",
             "Lance said four of us. I said I'd come. I walked. Ready?",
             "On you go. Watch the step. There's always a step."),
    'LANCE': ("Just the two of us, then. A battle, with nothing riding on it but pride?",
              "Another day. The dragons will keep.",
              "Then come on! Everything you've got!",
              "The dragons saw that. They'll talk about it for weeks.",
              "Tomorrow, if you want another. The dragons will be waiting.",
              "We've battled today. The dragons are tired, and so am I. Tomorrow.",
              "", "The Cup is yours. That's how it should be."),
}


def flags():
    f = 'include/constants/sevii.h'; t = K.rd(f)
    rows = [('FLAG_SEVII_CUP', 'SEVII_FLAGS_CUP', [('FLAG_SEVII_CUP_WON', 'the Navel Cup won at least once')])]
    rows.append(('FLAG_SEVII_DAILY', 'SEVII_FLAGS_DAILY', [(f'FLAG_SEVII_DAILY_{n}', f'beaten {n.title()} again today') for n, *_ in LEADERS]
                 + [('FLAG_SEVII_DAILY_CUP', 'won the Navel Cup today')]))
    for _, block, fl in rows:
        for n, _ in fl: t = re.sub(r'#define %s +\(.*\n' % n, '', t)
        at = t.index('\n', t.index(f'#define {block} ')) + 1
        if block == 'SEVII_FLAGS_DAILY': at = t.index('\n', t.index('#define SEVII_FLAGS_DAILY_BYTES')) + 1
        t = t[:at] + ''.join(f'#define {n}'.ljust(35) + f' ({block} + 0x{i:02X}) // {c}\n' for i, (n, c) in enumerate(fl)) + t[at:]
    K.wr(f, t)


def teams():
    p = K.rd('src/data/trainers.party')
    for n, _, _, _, name, up, extra in LEADERS:
        i = p.index(f'=== TRAINER_LEADER_{n} ===\n'); j = p.index('\n', i) + 1; k = p.find('\n=== ', j); k = len(p) if k < 0 else k + 1
        body = re.sub(r'^Level: (\d+)$', lambda m: f'Level: {int(m[1]) + up}', p[j:k].rstrip('\n'), flags=re.M) + '\n'
        if n == 'LANCE':
            body = re.sub(r'Aerodactyl\nLevel: \d+\nAbility: Unnerve\n(IVs: .*\n)- Stone Edge\n- Earthquake\n- Dual Wingbeat\n- Ice Fang\n',
                          lambda m: 'Kingdra @ Mystic Water\nLevel: 78\nAbility: Sniper\n' + m[1] + '- Dragon Pulse\n- Surf\n- Ice Beam\n- Rain Dance\n', body)
            assert 'Kingdra' in body
        else:
            body = body.rstrip('\n') + '\n\n' + extra
        K.trainer(f'LEADER_{n}_2', f'Sevii: {name}\'s rematch and the Navel Cup', body); p = K.rd('src/data/trainers.party')


def c_code():
    f = 'src/sevii_gyms.c'; t = K.rd(f)
    if 'SeviiCup_Draw' not in t:
        t += '''
// ------------------------------------------------------------------ S12: the Navel Cup
// Four of the first seven Leaders, in VAR_SEVII_CUP three bits each, never the same four as last time. Lance is always fifth
static const u16 sSeviiCupGfx[7] = {
    OBJ_EVENT_GFX_CELIO, OBJ_EVENT_GFX_LOSTELLE, OBJ_EVENT_GFX_JANINE, OBJ_EVENT_GFX_LORELEI,
    OBJ_EVENT_GFX_MORTY, OBJ_EVENT_GFX_LUCY, OBJ_EVENT_GFX_CRAG,
};

static u32 SeviiCup_Set(u32 order)
{
    u32 i, set = 0;
    for (i = 0; i < 4; i++)
        set |= 1 << ((order >> (3 * i)) & 7);
    return set;
}

void SeviiCup_Draw(void)
{
    u32 last = SeviiCup_Set(VarGet(VAR_SEVII_CUP)), order, tries;
    for (tries = 0; tries < 50; tries++)
    {
        u32 used = 0, i, k;
        order = 0;
        for (i = 0; i < 4; i++)
        {
            do { k = Random() % 7; } while (used & (1 << k));
            used |= 1 << k;
            order |= k << (3 * i);
        }
        if (used != last)
            break;
    }
    VarSet(VAR_SEVII_CUP, order);
}

// VAR_0x8004: which of the four. Gives the Leader in VAR_RESULT (0 Celio .. 6 Crag) and their sprite in VAR_OBJ_GFX_ID_0
void SeviiCup_Get(void)
{
    u32 k = (VarGet(VAR_SEVII_CUP) >> (3 * (gSpecialVar_0x8004 & 3))) & 7;
    if (k > 6)
        k = 0;
    gSpecialVar_Result = k;
    VarSet(VAR_OBJ_GFX_ID_0, sSeviiCupGfx[k]);
}
'''
        K.wr(f, t)
    f = 'include/sevii_gyms.h'; t = K.rd(f)
    if 'SeviiCup_Draw' not in t: K.ins(f, '#endif', 'void SeviiCup_Draw(void);\nvoid SeviiCup_Get(void);\n\n', last=True)


START, END = '// ------------------------------------------------------------------ S12: rematches\n', '// ------------------------------------------------------------------ end of S12\n'


def block(f, text):
    t = K.rd(f)
    if START in t: t = t[:t.index(START)] + t[t.index(END) + len(END):]
    K.wr(f, t.rstrip('\n') + '\n\n' + START + text + END)


def hook(f, script, line):
    t = K.rd(f); head = f'script {script} {{\n'; i = t.index(head) + len(head)
    if not t[i:].startswith(line): t = t[:i] + line + t[i:]
    K.wr(f, t)


def rematch(n, badge, m, name):
    ask, no, go, beat, after, today, *_ = LINES[n]
    return f'''script {m}_EventScript_Rematch {{
    lock
    faceplayer
    if (flag(FLAG_SEVII_DAILY_{n})) {{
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
    msgbox(format("{go}"))
    closemessage
    trainerbattle_no_intro(TRAINER_LEADER_{n}_2, {m}_Text_RematchDefeat)
    setflag(FLAG_SEVII_DAILY_{n})
    msgbox(format("{after}"))
    release
    end
}}

text {m}_Text_RematchDefeat {{
    format("{beat}")
}}

'''


def gyms():
    for n, badge, m, script, name, *_ in LEADERS:
        f = f'data/maps/{m}/scripts.pory'
        if n == 'LANCE':
            continue
        block(f, '// After the arc, once a day, with TRAINER_LEADER_%s_2 (dev_scripts/sevii/phase12.py)\n' % n + rematch(n, badge, m, name))
        hook(f, script, f'    if (flag(FLAG_SEVII_ARC_FINISHED) && flag(FLAG_SEVII_BADGE0{badge}_GET)) {{\n        goto({m}_EventScript_Rematch)\n    }}\n')


def cup():
    m = 'NineIsland_Gym'; f = f'data/maps/{m}/scripts.pory'
    order = [n for n, *_ in LEADERS[:7]]
    cases = ''.join(f'''        case {k}:
            msgbox(format("{n.title()}: {LINES[n][6]}"))
            closemessage
            trainerbattle_no_intro(TRAINER_LEADER_{n}_2, {m}_Text_Cup{n.title()})
''' for k, n in enumerate(order))
    texts = ''.join(f'text {m}_Text_Cup{n.title()} {{\n    format("{LINES[n][7]}")\n}}\n\n' for n in order)
    ask, no, go, beat, after, today, _, cupbeat = LINES['LANCE']
    text = f'''// After the arc Lance runs the Navel Cup: four of the other Leaders, drawn by SeviiCup_Draw, then Lance, with no healing, once a
// day. A Leader stands where Lance stood (the LOCALID_NAVEL_CUP_LEADER object, whose sprite is VAR_OBJ_GFX_ID_0). Losing whites out
// as any battle does, and nothing is kept. dev_scripts/sevii/phase12.py
script {m}_EventScript_LanceAfter {{
    lock
    faceplayer
    msgbox(format("The Navel Cup's open. Four of the Leaders, one after another, and no rest between. Then me.\\pWill you take it on?"), MSGBOX_YESNO)
    if (var(VAR_RESULT) == YES) {{
        if (flag(FLAG_SEVII_DAILY_CUP)) {{
            msgbox(format("You've won it today already. The Leaders have gone home to rest, and they've earned it. Tomorrow."))
            release
            end
        }}
        goto({m}_EventScript_Cup)
    }}
    if (flag(FLAG_SEVII_DAILY_LANCE)) {{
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
    msgbox(format("{go}"))
    closemessage
    trainerbattle_no_intro(TRAINER_LEADER_LANCE_2, {m}_Text_RematchDefeat)
    setflag(FLAG_SEVII_DAILY_LANCE)
    msgbox(format("{after}"))
    release
    end
}}

text {m}_Text_RematchDefeat {{
    format("{beat}")
}}

script {m}_EventScript_Cup {{
    msgbox(format("Four Leaders, drawn by lot. Never the same four twice running.\\pYou may use what's in your Bag, but nobody will heal your team between battles. Lose once, and it's over for today's try.\\pReady?"), MSGBOX_YESNO)
    if (var(VAR_RESULT) == NO) {{
        msgbox(format("Take your time. The Cup isn't going anywhere."))
        release
        end
    }}
    callnative(SeviiCup_Draw)
    msgbox(format("Then I'll call the first of them."))
    closemessage
    fadescreenswapbuffers(FADE_TO_BLACK)
    removeobject(LOCALID_NINE_ISLAND_GYM_LANCE)
    setvar(VAR_0x8004, 0)
    while (var(VAR_0x8004) < 4) {{
        callnative(SeviiCup_Get)
        clearflag(FLAG_TEMP_12)
        addobject(LOCALID_NAVEL_CUP_LEADER)
        applymovement(LOCALID_NAVEL_CUP_LEADER, {m}_Movement_FacePlayer)
        waitmovement(0)
        fadescreenswapbuffers(FADE_FROM_BLACK)
        switch (var(VAR_RESULT)) {{
{cases}        }}
        fadescreenswapbuffers(FADE_TO_BLACK)
        removeobject(LOCALID_NAVEL_CUP_LEADER)
        addvar(VAR_0x8004, 1)
    }}
    addobject(LOCALID_NINE_ISLAND_GYM_LANCE)
    applymovement(LOCALID_NINE_ISLAND_GYM_LANCE, {m}_Movement_FacePlayer)
    waitmovement(0)
    fadescreenswapbuffers(FADE_FROM_BLACK)
    msgbox(format("Lance: Four down. Your team's tired, and so are you. Good. That's when we find out what a Trainer is.\\pDragons!"))
    closemessage
    trainerbattle_no_intro(TRAINER_LEADER_LANCE_2, {m}_Text_CupLance)
    setflag(FLAG_SEVII_DAILY_CUP)
    if (!flag(FLAG_SEVII_CUP_WON)) {{
        setflag(FLAG_SEVII_CUP_WON)
        msgbox(format("The first Navel Cup anybody's won. The Leaders asked me to give you this, from all eight of us."))
        giveitem(ITEM_GOLD_BOTTLE_CAP)
    }} else {{
        msgbox(format("Again. The Leaders will want a word with their teams. Here, for your trouble."))
        giveitem(ITEM_BOTTLE_CAP)
    }}
    msgbox(format("Come back tomorrow, and the lot will draw four more."))
    release
    end
}}

movement {m}_Movement_FacePlayer {{
    face_player
}}

text {m}_Text_CupLance {{
    format("{cupbeat}")
}}

{texts}'''
    block(f, text)
    hook(f, 'NineIsland_Gym_EventScript_Lance', f'    if (flag(FLAG_SEVII_ARC_FINISHED) && flag(FLAG_SEVII_BADGE08_GET)) {{\n        goto({m}_EventScript_LanceAfter)\n    }}\n')
    t = K.rd(f)
    if 'setflag(FLAG_TEMP_12)' not in t:
        t = t.replace('    MAP_SCRIPT_ON_TRANSITION {\n        callnative(SeviiQuietWalk_Reset)\n',
                      '    MAP_SCRIPT_ON_TRANSITION {\n        setflag(FLAG_TEMP_12)   // the Navel Cup\'s Leader stays out of sight until called\n        callnative(SeviiQuietWalk_Reset)\n', 1)
        assert 'setflag(FLAG_TEMP_12)' in t; K.wr(f, t)
    # the Leader who walks on: where Lance stands, hidden until called
    import json
    j = f'data/maps/{m}/map.json'; d = json.loads(K.rd(j))
    d['object_events'] = [o for o in d['object_events'] if o.get('local_id') != 'LOCALID_NAVEL_CUP_LEADER']
    d['object_events'].append(K.obj('VAR_0', 7, 5, flag='FLAG_TEMP_12', id='LOCALID_NAVEL_CUP_LEADER'))
    K.wr(j, json.dumps(d, indent=2, ensure_ascii=False) + '\n')


if __name__ == '__main__':
    flags(); teams(); c_code(); gyms(); cup()
    print('S12 in place')
