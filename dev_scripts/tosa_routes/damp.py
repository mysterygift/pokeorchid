"""The Damp Path (56 x 48, was 40 x 24): the flooded way under the hills between Route 311's two halves, and the gang who live off it. Read only.

  mouths      a narrow way in at each end, and somebody standing in it who wants two hundred for the use of it
  west hall   in from Wavebreak Town's side
  the sump    a flooded cave, with a dry bank along the north and a muddy one along the south
  the den     up the steps: the Drainpipes' camp, and Zul
  the store   higher still, where they keep what they've taken
  east hall   the mud where Palm's Stunfisk lies, and out towards Telok Town
"""
from wild import *
import hollow
from hollow import Hollow


class Cave(Map):
    """a Hollow in the shape install.py wants"""
    def __init__(s, h):
        super().__init__(h.g, h.solid); s.h_, s.ts, s.err, s.wood, s.stone, s.bridge = h, 'gTileset_Cave', h.err, set(), set(), set(); s.way = set(); s.room = 1; s.stand = (hollow.FL, hollow.RO)
        s.raw = {(x, y): v | (1 << 10 if h.solid[y][x] else 0) | h.el(x, y) << 12 for y, r in enumerate(h.g) for x, v in enumerate(r)}; s.z = {}
    def seek(s, start): return {c[:2] for c in s.h_.walk(start)[0]}
    def prove(s, start, want=(), stop=()): return s.h_.err + [('cannot reach', q) for q in want if q not in s.seek(start)]
    def odd_rock(s): return s.h_.odd()
    def picture(s, people=(), balls=(), ruler=False): im = ov.dress(draw(s.g, s.ts), people, balls); return kit.ruler(im, s.W, s.H) if ruler else im


def build():
    m = Hollow(66, 54, [
        ('west', 0, [(5, 33), (9, 28), (11, 22), (20, 22), (21, 33), (18, 39), (12, 42), (7, 39)]),
        ('neck', 0, [(17, 31), (27, 33), (27, 40), (16, 37)]),
        ('sump', 0, [(23, 33), (27, 27), (32, 24), (39, 26), (44, 32), (43, 39), (38, 45), (30, 46), (25, 43), (22, 38)]),
        ('neck2', 0, [(41, 34), (53, 33), (54, 40), (41, 41)]),
        ('east', 0, [(48, 36), (44, 31), (45, 25), (57, 25), (60, 29), (61, 35), (57, 41), (51, 41)]),
        ('mouth', 0, [(9, 36), (14, 36), (14, 48), (9, 48)]), ('mouth2', 0, [(53, 36), (58, 36), (58, 48), (53, 48)]),
        ('den', 2, [(11, 19), (15, 15), (22, 12), (28, 11), (40, 11), (48, 13), (55, 16), (57, 22), (55, 28), (45, 28), (42, 21), (36, 23), (30, 21), (25, 20), (22, 25), (19, 28), (12, 28), (9, 23)]),
        ('store', 4, [(25, 6), (29, 4), (38, 4), (41, 7), (42, 13), (34, 16), (27, 14)]),
    ])
    m.water([(28, 32), (32, 30), (38, 32), (40, 36), (36, 41), (30, 42), (27, 37)], [(52, 30), (56, 29), (57, 33), (55, 35), (52, 34)])
    m.grit(9, .5); m.lay()
    m.stair(14, 30); m.stair(49, 30); m.stair(33, 17); m.out(11); m.out(55)
    m.scatter(5, 26); c = Cave(m); c.scatter = m; return c


NAME = 'DampPath'; START = (11, 40); IV = 4; WANT = [(10, 34), (33, 8), (30, 19), (56, 36), (35, 43)]
KEEP = {'DampPath_EventScript_Route1': {'x': 19, 'y': 34}, 'PalmQuests_EventScript_Stunfisk': {'x': 52, 'y': 36}}
GOOD = "if (defeated(TRAINER_ZUL_DAMP_PATH)) {\n        msgbox(format(\"%s\"), MSGBOX_AUTOCLOSE)\n        end\n    }\n    msgbox(format(\"%s\"), MSGBOX_AUTOCLOSE)"
def after(now, then): return '{' + GOOD % (then, now) + '\n}'
CLS = {'biker': ('Biker Frlg', 'Male', 'Male'), 'punk': ('Punk', 'Male', 'Suspicious'), 'road_hog': ('Road Hog', 'Male', 'Intense'), 'rocker_dp': ('Rocker', 'Male', 'Intense')}
TR = [
    ('Kumar', 'biker', 11, 42, 'S', 0, [('Koffing', 11), ('Rattata-Alola', 11)], "No tresspassers! That's what it says on the sign I haven't made yet!", "I've stalled again!",
     after("The boss took my fuel money as well. Do you know how far I've had to push this bike?", "No toll. Not any more. Mind the step, it's slippery.")),
    ('Jamal', 'punk', 13, 37, 'N', 3, [('Scraggy', 11), ('Zubat', 11)], "This is Drainpipes' ground! I've got a badge that says so!", "I made the badge myself.",
     after("I joined up last week. Nobody told me it'd be this wet.", "Zul says we're going straight. I'd only just learnt to go crooked!")),
    ('Desmond', 'biker', 32, 28, 'S', 0, [('Grimer', 12), ('Grimer', 12)], "The water's ours, the bank's ours, and that puddle's ours!", "All right, have the puddle.",
     after("Grimer's having a lovely time. I'm the only one who minds.", "I'm carrying shopping through for people now. Grimer isn't allowed to help.")),
    ('Big Tan', 'road_hog', 38, 42, 'W', 3, [('Growlithe', 12), ('Makuhita', 13)], "Beep beep! You're in the fast lane!", "I'll have that on my licence.",
     after("I've got the biggest bike on the whole coast, and I can't get it up those steps.", "They want me to clear the rocks out, so people can get a pram through. Me! I said yes.")),
    ('Marcus', 'biker', 15, 21, 'E', 3, [('Trubbish', 13), ('Rattata-Alola', 12)], "Up the steps without knocking? That's how you meet Marcus!", "Spun out again.",
     after("The boss rode off from the tunnels with all the money. He waved, too.", "If the boss comes back, he can pay the toll. Just him.")),
    ('Ricky', 'rocker_dp', 50, 20, 'W', 3, [('Voltorb', 13), ('Noibat', 13)], "Hear that echo? Best stage in Tosa! And you're the crowd!", "Boo. That's what the crowd said.",
     after("I write songs about being let down. The boss gave me an album's worth.", "I'm playing in Wavebreak Town on Saturday. I've been told to keep it down.")),
    ('Hafiz', 'biker', 55, 42, 'S', 0, [('Stunky', 12), ('Koffing', 12)], "Two hundred, or you go home the long way. There isn't a long way!", "Fine. I hate it down here anyway.",
     after("The damp's got into my paint. I'll never get it out.", "I'm respraying the bike. White, so it looks honest.")),
    ('Zul', 'biker', 30, 19, 'S', 0, [('Koffing', 13), ('Stunky', 13), ('Houndour', 14)], "You again! We lost the tunnels because of you. Then the boss took the money and left us in a drain!\\pWe've got to eat somehow. So we take a toll. What are you going to do about it?", "That's it. We're finished.",
     '{msgbox(DampPath_Text_ZulStraight, MSGBOX_AUTOCLOSE)}'),
]
TALK = [('old_woman', 20, 36, 'E', 'Auntie', None), ('man_1', 46, 34, 'W', 'Hawker', None), ('punk', 24, 18, 'E', 'Nabil', None), ('road_hog', 36, 18, 'W', 'Fatty', None)]
BALLS = [(29, 7, 'BLACK_SLUDGE'), (37, 8, 'NUGGET'), (9, 35, 'SUPER_POTION')]
GANG = ['Kumar', 'Jamal', 'Desmond', 'BigTan', 'Marcus', 'Ricky', 'Hafiz', 'Zul', 'Auntie', 'Hawker', 'Nabil', 'Fatty']
SCRIPTS = r"""
// The Drainpipes: the bikers who lost the Railway Tunnels (VAR_RAILWAY_TUNNELS_STATE 3 and on), left here without their boss or their money.
// FLAG_TEMP_2 hides them until then. VAR_TEMP_A and VAR_TEMP_B are 1 while the toll is still to be paid at the west and the east mouth;
// it's asked again on every visit until that end's man has been beaten, or Zul has. Beating Zul sends the whole gang straight.
script DampPath_EventScript_PlaceGang {
    if (var(VAR_RAILWAY_TUNNELS_STATE) < 3) {
        setflag(FLAG_TEMP_2)
        return
    }
    if (defeated(TRAINER_ZUL_DAMP_PATH)) {
        return
    }
    if (!defeated(TRAINER_KUMAR_DAMP_PATH)) {
        setvar(VAR_TEMP_A, 1)
    }
    if (!defeated(TRAINER_HAFIZ_DAMP_PATH)) {
        setvar(VAR_TEMP_B, 1)
    }
    return
}

script DampPath_EventScript_TollWest {
    lockall
    setvar(VAR_TEMP_A, 0)
    if (!defeated(TRAINER_KUMAR_DAMP_PATH)) {
        call(DampPath_EventScript_AskToll)
        if (var(VAR_RESULT) == FALSE) {
            trainerbattle_no_intro(TRAINER_KUMAR_DAMP_PATH, DampPath_Text_KumarDefeat)
            msgbox(format("Go on, then. Go through. Don't tell Zul."))
        }
    }
    closemessage
    releaseall
    end
}

script DampPath_EventScript_TollEast {
    lockall
    setvar(VAR_TEMP_B, 0)
    if (!defeated(TRAINER_HAFIZ_DAMP_PATH)) {
        call(DampPath_EventScript_AskToll)
        if (var(VAR_RESULT) == FALSE) {
            trainerbattle_no_intro(TRAINER_HAFIZ_DAMP_PATH, DampPath_Text_HafizDefeat)
            msgbox(format("Go on, then. Go through. Don't tell Zul."))
        }
    }
    closemessage
    releaseall
    end
}

// VAR_RESULT: TRUE if the toll was paid
script(local) DampPath_EventScript_AskToll {
    playse(SE_PIN)
    showmoneybox(0, 0)
    msgbox(format("Oi! This is Drainpipes' ground. It's ¥200 to walk on it.\pAre you paying?"), MSGBOX_YESNO)
    if (var(VAR_RESULT) == YES) {
        checkmoney(200)
        if (var(VAR_RESULT) == TRUE) {
            removemoney(200)
            updatemoneybox
            playse(SE_SHOP)
            msgbox(format("Pleasure doing business. See you on the way back!"))
            hidemoneybox
            setvar(VAR_RESULT, TRUE)
            return
        }
        hidemoneybox
        msgbox(format("That's not two hundred! Are you having me on?"))
        setvar(VAR_RESULT, FALSE)
        return
    }
    hidemoneybox
    msgbox(format("Then we'll take it out of your Pokémon!"))
    setvar(VAR_RESULT, FALSE)
    return
}

script DampPath_EventScript_ZulBeaten {
    settrainerflag(TRAINER_KUMAR_DAMP_PATH)
    settrainerflag(TRAINER_JAMAL_DAMP_PATH)
    settrainerflag(TRAINER_DESMOND_DAMP_PATH)
    settrainerflag(TRAINER_BIG_TAN_DAMP_PATH)
    settrainerflag(TRAINER_MARCUS_DAMP_PATH)
    settrainerflag(TRAINER_RICKY_DAMP_PATH)
    settrainerflag(TRAINER_HAFIZ_DAMP_PATH)
    setvar(VAR_TEMP_A, 0)
    setvar(VAR_TEMP_B, 0)
    msgbox(format("ZUL: The boss used to say nobody gives people like us a job. We never asked. We just believed him.\pThere's a lady down there with no shopping, and a man with no takings. I did that.\pRight. Everybody! It all goes back, tonight. And no more tolls!"))
    closemessage
    release
    end
}

text DampPath_Text_ZulStraight {
    format("ZUL: Tosa Rail need people who know the tunnels. I went and asked. They said they'd think about it, which isn't no.\pThe boss once got paid to tip a crate out in the mud here, and not ask what was in it. If anybody asks you about that, tell them it wasn't us. It was him.")
}

script DampPath_EventScript_Auntie {
    lock
    faceplayer
    if (!defeated(TRAINER_ZUL_DAMP_PATH)) {
        msgbox(format("I only went to Telok Town for fish. They've had my purse, and they've had the fish.\pThe one in charge is up the steps. He looks hungrier than I am."), MSGBOX_NPC)
    } elif (!flag(FLAG_DAMP_PATH_AUNTIE_THANKS)) {
        msgbox(format("That big lad brought my purse back himself! He'd ironed the notes.\pI've been baking. Take some of these, and don't argue."))
        giveitem(ITEM_LAVA_COOKIE, 3)
        if (var(VAR_RESULT) == FALSE) {
            msgbox(format("Your Bag's full! Come back for them."))
        } else {
            setflag(FLAG_DAMP_PATH_AUNTIE_THANKS)
        }
    } else {
        msgbox(format("They carry my bags through now, both ways. I still count the fish."), MSGBOX_NPC)
    }
    release
    end
}

script DampPath_EventScript_Hawker {
    if (defeated(TRAINER_ZUL_DAMP_PATH)) {
        msgbox(format("I got every coin back, and an apology. One of them's asked me how you make a good laksa."), MSGBOX_NPC)
    } else {
        msgbox(format("I push my cart to Wavebreak Town every day. It's two hundred there, and two hundred back! I'm selling noodles to pay for selling noodles."), MSGBOX_NPC)
    }
    end
}

script DampPath_EventScript_Nabil {
    if (defeated(TRAINER_ZUL_DAMP_PATH)) {
        msgbox(format("I've been told to make the sign after all. It's going to say, Mind Your Head."), MSGBOX_NPC)
    } else {
        msgbox(format("I don't battle. I do the hair."), MSGBOX_NPC)
    }
    end
}

script DampPath_EventScript_Fatty {
    if (defeated(TRAINER_ZUL_DAMP_PATH)) {
        msgbox(format("That's the store up there. We're giving it all back, but nobody's come for the shiny things. Help yourself."), MSGBOX_NPC)
    } else {
        msgbox(format("I'm guarding the store. What store? There's no store. Don't look up those steps."), MSGBOX_NPC)
    }
    end
}
"""
WATER_ = [('water_mons', 4, [('TYMPOLE', 8, 12), ('SHELLOS', 8, 12), ('WOOPER', 8, 12), ('BARBOACH', 10, 14), ('GOLBAT', 22, 24)]), ('fishing_mons', 30, [('MAGIKARP', 5, 10), ('TYMPOLE', 5, 10), ('MAGIKARP', 10, 25), ('BARBOACH', 10, 25), ('WOOPER', 10, 25), ('BARBOACH', 20, 25), ('WHISCASH', 30, 34), ('QUAGSIRE', 20, 25), ('GRIMER', 20, 25), ('WHISCASH', 30, 34)])]
WILD = {'day': WATER_, 'night': WATER_}
SUBS = [('data/maps/DampPath/scripts.pory', 'DampPath_Text_ZulDefeat)', 'DampPath_Text_ZulDefeat, DampPath_EventScript_ZulBeaten)'),
        ('include/constants/flags.h', '#define FLAG_RECEIVED_HM_CUT                 0x89 // FREE', '#define FLAG_DAMP_PATH_AUNTIE_THANKS         0x89 // Orchid: Damp Path, the auntie\'s cakes (was FLAG_RECEIVED_HM_CUT)')]


def old(t):
    t = t[t.index('mapscripts'):]; k = 'call(PalmQuests_EventScript_PlaceStunfisk)\n'
    return t.replace(k, k + '        call(DampPath_EventScript_PlaceGang)\n')


def edit(J, m):
    for o in J['object_events']:
        if o['script'].split('_')[-1] in GANG: o['flag'] = 'FLAG_TEMP_2'
        if o['trainer_sight_or_berry_tree_id'] == '0': o['trainer_type'] = 'TRAINER_TYPE_NONE'
    (a, b), (c, d) = [w for w in m.h_.marks['warp']]; J['warp_events'][0].update(x=a, y=b); J['warp_events'][1].update(x=c, y=d)
    for x0, k, v in ((a, 'West', 'A'), (c, 'East', 'B')):
        y = next(o['y'] for o in J['object_events'] if o['script'].endswith({'West': 'Kumar', 'East': 'Hafiz'}[k]))
        J['coord_events'] += [{'type': 'trigger', 'x': x, 'y': y, 'elevation': 3, 'var': 'VAR_TEMP_' + v, 'var_value': '1', 'script': 'DampPath_EventScript_Toll' + k} for x in range(m.W) if abs(x - x0) < 5 and not m.solid[y][x] and x != next(o['x'] for o in J['object_events'] if o['script'].endswith({'West': 'Kumar', 'East': 'Hafiz'}[k]))]


if __name__ == '__main__':
    m = build(); print(m.err, m.prove(START, WANT), m.h_.marks, 'odd', m.odd_rock()[:8]); m.picture(ruler=True).convert('RGB').save(sys.argv[1])
