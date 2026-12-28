"""Route 312 (40 x 140): the sea south of Wavebreak Town. The rocks down both sides, and the people, are the owner's. Read only.

  1 Wavebreak strand   the town's own beach, which the path from the Mart runs down to
  2 the fishing isle   the owner's fisherman, on a grassy islet, with sandbars to wade between
  3 the painter's isle woods on cliffs, long grass, and a beach where somebody is painting the sea
  4 the running sand   one long bar in the shallows, and a girl who runs laps of it
  5 the teeth          rock islets close together: swim between them
  6 the picnic cove    a crescent of sand with a couple on it
  7 the last bars      swimmers, and a bit of sand with something left on it
"""
from tosasea import *
W, H = 40, 140


def build():
    r = Sea(W, H, 'gTileset_TosaPort', 'owner312.bin')
    # 1 the strand
    r.land(rect(12, 0, 23, 3) - rect(20, 0, 2, 3)); r.beach(rect(10, 0, 26, 5) | oval(18, 5, 8, 2.8) | oval(31, 4.4, 5, 3) | rect(20, 0, 2, 3))
    for x in (12, 14, 24, 26, 30, 32): r.tree(x, 0)
    r.shallows(poly([(12, 9), (17, 10), (23, 9)], 1.8))
    # 2 the fishing isle, and bars to it
    r.beach(oval(29, 14.6, 6, 4.4)); r.land(oval(30, 14.4, 3.2, 2.6)); r.tree(30, 12)
    r.shallows(poly([(7, 17), (13, 20), (18, 18), (23, 21), (27, 24), (24, 29), (17, 31)], 2.1)); r.sandbar(poly([(9, 18), (13, 20)], 1.2) | poly([(22, 21), (26, 23.5)], 1.2) | oval(18, 31, 2.4, 1.2)); r.shoal(oval(18, 18.5, 1.3, 1.1))
    # 3 the painter's isle
    isle = oval(14, 46, 9, 7.4) | oval(20, 41, 5, 3.4) | oval(10, 52, 4, 3.4)
    r.land(isle); r.beach(oval(22, 48.5, 4, 4.6), True)
    r.wood(9, 41, 3, 2, [0, 1, (0, -1)]); r.wood(10, 49, 2, 1); r.tree(20, 39); r.tall(oval(14.5, 45.5, 4, 2) | oval(20, 43, 2.4, 1.2) | oval(8, 48, 1.6, 2))
    r.shallows(poly([(27, 52), (29, 58), (25, 62)], 1.8))
    # 4 the running sand
    r.sandbar(oval(24, 77.6, 5.6, 3.6) | oval(20, 70, 2.2, 1.6)); r.shallows(poly([(20, 70), (17, 73), (20, 77)], 1.7) | poly([(24, 78), (17, 82), (12, 83)], 2))
    # 5 the teeth
    for x, y, a, b in ((11, 88, 3, 2), (22, 87, 3, 2.2), (30, 91, 2.6, 1.8), (16, 94, 3.4, 2), (25, 97, 3, 2), (8, 98, 2.4, 1.8)): r.islet(oval(x, y, a, b) | oval(x + 1.4, y + 1, a - .8, b - .4))
    # 6 the picnic cove
    r.beach(oval(15.5, 105, 7.4, 5) | oval(21, 110.5, 4, 3)); r.land(oval(14.5, 103, 4.6, 1.8)); r.tree(12, 102); r.tree(16, 102); r.shallows(poly([(24, 113), (28, 112), (30, 107)], 1.7))
    # 7 the last bars
    r.shallows(poly([(8, 122), (12, 126), (10, 131)], 2)); r.sandbar(oval(11, 127, 2, 1.6)); r.sandbar(oval(28, 131.6, 2.6, 1.8)); r.drop(rect(35, 121, 3, 5))
    r.wall([(8, 62), (18, 64)], 3); r.wall([(24, 34), (32, 34)], 2); r.wall([(6, 114), (12, 116)], 2); r.wall([(20, 126), (22, 136)], 2); r.wall([(22, 66), (32, 64)], 0)
    return r.finish()


NAME = 'Route312'; START = (4, 2); IV = 10; STORY = True; WANT = [(20, 0), (20, 139), (27, 15), (20, 48), (20, 70), (15, 106), (28, 132), (36, 123), (15, 45), (0, 3)]
N_ = lambda k, h=3: {'script': 'Route312_EventScript_' + k, 'elevation': h}
KEEP = {(27, 15): None, (18, 129): None, (20, 70): None, (28, 132): None, (22, 76): N_('Laps'), (14, 106): N_('Beauty'), (18, 106): N_('Influencer'), (23, 119): N_('Ducking', 1), (24, 119): N_('BigSister', 1), (36, 123): N_('QuietSwimmer', 1), (20, 48): N_('Artist')}
TR = [
    ('Beng Huat', 'fisherman', 27, 15, 'W', 3, [('Wailmer', 33), ('Kingler', 33), ('Qwilfish', 34)], "Shh. They can hear you coming from miles off.", "Well, they've all gone now.",
     "This is the best spot south of Wavebreak. Don't tell the lot on the pier."),
    ('Isaac', 'swimmer_m', 18, 129, 'W', 3, [('Floatzel', 34), ('Golduck', 35)], "I've been out here since breakfast. Race me, or battle me!", "I should have had more breakfast.",
     "There's a mountain out there, under the water. You can swim right into the middle of it."),
]
BALLS = [(20, 70, 'WATER_STONE'), (28, 132, 'BIG_PEARL'), (9, 47, 'SHELL_BELL')]
SCRIPTS = '''
script Route312_EventScript_Laps {
    msgbox(format("Forty-one! Forty-two!\\pI'm running round this sandbar until the tide comes in. Then I'm going to swim round it."), MSGBOX_NPC)
}

script Route312_EventScript_Beauty {
    msgbox(format("He said it'd be quiet out here, just the two of us and the sea.\\pHe's been on his phone since we arrived."), MSGBOX_NPC)
}

script Route312_EventScript_Influencer {
    msgbox(format("Hold on, the light's perfect. One more. One more!\\pIsn't it lovely, getting away from everything?"), MSGBOX_NPC)
}

script Route312_EventScript_Ducking {
    msgbox(format("I can swim! Look! I'm swimming!\\pDon't let go!"), MSGBOX_NPC)
}

script Route312_EventScript_BigSister {
    msgbox(format("I let go ages ago. Don't tell him."), MSGBOX_NPC)
}

script Route312_EventScript_Artist {
    msgbox(format("I've painted this same bit of sea every day for a month. It's never once been the same colour."), MSGBOX_NPC)
}

script Route312_EventScript_QuietSwimmer {
    lock
    faceplayer
    if (flag(FLAG_RECEIVED_MYSTIC_WATER_ROUTE_312)) {
        msgbox(format("Listen to that. Nothing at all."), MSGBOX_DEFAULT)
        release
        end
    }
    msgbox(format("Oh! Nobody ever finds me in here, behind the rocks.\\pI picked this up off the bottom. You look as if you're out on the water a lot, so you have it."), MSGBOX_DEFAULT)
    giveitem(ITEM_MYSTIC_WATER)
    if (var(VAR_RESULT) == FALSE) {
        msgbox(format("Your Bag's full. I'll be here. I'm always here."), MSGBOX_DEFAULT)
        release
        end
    }
    setflag(FLAG_RECEIVED_MYSTIC_WATER_ROUTE_312)
    release
}
'''
FLAGS = [('FLAG_RECEIVED_MYSTIC_WATER_ROUTE_312', "the quiet swimmer's gift, Route 312")]
WILD = {'day': [('land_mons', 20, [(a, 30, 34) for a in ('WINGULL', 'KRABBY', 'WATTREL', 'PIDGEOTTO', 'EXEGGCUTE', 'KRABBY', 'WINGULL', 'DODRIO')] + [(a, 32, 35) for a in ('KINGLER', 'PELIPPER', 'TROPIUS', 'TROPIUS')])],
        'night': [('land_mons', 20, [(a, 30, 34) for a in ('NOCTOWL', 'KRABBY', 'RATICATE', 'HAUNTER', 'EXEGGCUTE', 'KRABBY', 'NOCTOWL', 'SANDYGAST')] + [(a, 32, 35) for a in ('KINGLER', 'SANDYGAST', 'TROPIUS', 'PALOSSAND')])]}


if __name__ == '__main__':
    m = build(); print(m.prove(START, [('w', q) for q in WANT])); m.picture(ruler=True).convert('RGB').save(sys.argv[1])
