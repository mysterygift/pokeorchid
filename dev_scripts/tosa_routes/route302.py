"""Route 302 (90 x 30): from Timah City's gate, up over a hill, to the foot of Mt. Batok. Read only.

  1 gate meadow  flowers and first tall grass, a clearing hidden behind the gatehouse
  2 the hill     up the steps, along its winding top, down the other side
  3 the low way  under the hill by the pond, through the long grass
  4 the fork     Mt. Batok's tunnel to the east, Route 316 to the south
  5 the shelf    above the tunnel, with a cave mouth of its own. No way up from the road (the owner's wish): it is there to be found from
                 inside Mt. Batok, which has no exit to it yet
"""
from land import *
W, H = 90, 30; TS = 'gTileset_TosaReserve'


def build():
    raw, g, s0 = was(); m = Land(W, H, TS, 302, own=True); m.exits = [(59, 29, 4), (0, 14, 2)]
    m.ground([('hill', 1, [(19, 5), (27, 2), (37, 3), (46, 5), (48, 11), (44, 15), (37, 13), (30, 16), (22, 15), (17, 11)]), ('top', 2, [(29, 3), (37, 3), (40, 7), (35, 8), (29, 8)]), ('crop', 1, [(64, 23), (66, 21), (69, 22), (70, 24), (68, 26), (64, 26)])])
    for y in range(H):                                       # the mountain and the gatehouse stay as they are
        for x in range(W):
            v = g[y][x]; keep = x >= 50 and (v in STONE or v in (0x064, 0x0A7, 0x077, 0x067) or 0x060 <= v < 0x0C0 or v == 0x3EB) or x < 7 and 11 <= y <= 18
            if keep: m.put(x, y, v, s0[y][x]); m.stone.add((x, y)); m.raw[x, y] = raw[y][x]
    a, b = m.steps(22, 15); c, d = m.steps(43, 14); m.water((27, 22, 5, 3.6), (32, 21, 4.4, 3))
    m.open([(7, 14, 1.6), (12, 13, 3), (17, 18, 3), (b[0], b[1] + 1, 2.4)], [(12, 12, 2), (11, 6, 3.6), (14, 4, 2.4)], [(14, 18, 3), (18, 24, 3), (28, 27, 1.5), (37, 25, 3), (41, 20, 2.6), (d[0] + 2, d[1] + 2, 2.6)], [(a[0], a[1], 3), (24, 7, 3), (34, 11, 2.4), (43, 9, 3.4), (c[0], c[1], 3)], [(34, 7, 4)],
           [(d[0], d[1] + 1, 2.4), (49, 19, 3), (53, 13, 3.6), (59, 14, 3), (63, 18, 2.6), (72, 17, 3), (78, 17, 3), (79, 15, 2)], [(53, 12, 3), (56, 8, 2.6), (65, 12, 3)], [(61, 17, 2.4), (57, 21, 2.6), (61, 25, 2.4), (59, 29, 2.4)], [(78, 18, 2.4), (77, 22, 3)], [(47, 20, 2.4), (50, 25, 3)])
    m.trail([(7, 14), (12, 13), (16, 17), b], [d, (48, 18), (52, 14), (58, 14), (63, 17), (71, 17), (77, 17), (79, 15)], [(61, 17), (57, 21), (60, 25), (59, 27), (59, 30)])
    m.trail([a, (23, 8), (27, 11), (34, 12), (42, 9), c], [(15, 17), (18, 23), (23, 26), (30, 28), (36, 25), (41, 20), (45, 18)], kind='pale')
    m.seat(29, 25)
    m.trunk(12, 22); m.items('log', [(8, 10, 0x31F), (52, 24, 0x317)])
    m.solids((63, 14), (70, 15), (75, 23), (50, 10), (68, 12), (38, 12), (20, 9), (45, 8), (56, 25)); m.shrubs((10, 11), (13, 16), (47, 15), (55, 17), (64, 25), (39, 23), (81, 21), (54, 10), (16, 26))
    m.one(18, 14, 0x003) if m.g[14][18] == G else m.one(14, 11, 0x003)
    m.tall((11, 6, 3.4, 2.6), (18, 23, 3, 2), (39, 23, 3, 2.4), (43, 9, 2.5, 2.4), (21, 9, 2, 2), (55, 10, 3, 2), (66, 12, 3, 1.6), (78, 21, 3, 2), (50, 24, 3, 2), (59, 24, 2, 2), (34, 7, 2.6, 1.6)); m.bloom((10, 16, 2, 1.5), (75, 15, 1.6, 1.2), (48, 21, 2, 1.4), (26, 6, 2, 1.4))
    m.lone((0, 20)); m.forest(); m.finish(); m.put(0, 19, 0x1E4, 1); m.put(1, 19, 0x1E5, 1); return m


def was(n='Route302', w=90, rev='a5e3530b65'):
    """a map as it was before this round: git's copy, so a script can be run again after installing"""
    import subprocess
    b = subprocess.run(['git', 'show', '%s:data/layouts/%s/map.bin' % (rev, n)], capture_output=True, cwd=ROOT, check=True).stdout; v = struct.unpack('<%dH' % (len(b) // 2), b)
    r = [list(v[i:i + w]) for i in range(0, len(v), w)]; return r, [[q & 1023 for q in x] for x in r], [[1 if q >> 10 & 3 else 0 for q in x] for x in r]


NAME = 'Route302'; START = (8, 14); IV = 4; WANT = [(7, 14), (59, 29), (60, 29), (80, 15), (34, 10), (12, 5), (38, 25), (43, 9)]
KEEP = {'Route302_EventScript_Route1': {'x': 16, 'y': 17}, (81, 9): {'elevation': 6, 'script': 'Route302_EventScript_ShelfHiker'},
        (85, 10): {'elevation': 6, 'script': 'Common_EventScript_FindItem', 'flag': 'FLAG_ITEM_ROUTE302_HARD_STONE', 'trainer_sight_or_berry_tree_id': 'ITEM_HARD_STONE'}}
TR = [
    ('Haziq', 'youngster', 24, 14, 'N', 2, [('Skwovet', 12), ('Taillow', 12)], "I've only just got out of Timah City, and I've already found a battle!", "And I've already lost one.",
     "Hana's Gym is hard, isn't it? This is the first time I've breathed out since."),
    ('Zhi Hao', 'bug_catcher', 11, 6, 'S', 3, [('Wurmple', 11), ('Ledyba', 12), ('Pineco', 12)], "You found my clearing! Nobody ever looks behind the gatehouse.", "It's still a good clearing.",
     "Everybody rushes off down the road. They don't know what they're missing."),
    ('Nadia', 'lass', 23, 8, 'S', 2, [('Pidgey', 12), ('Buneary', 13)], "I can see Mt. Batok from up here. I can see you, too!", "I didn't see that coming.",
     "It looks even bigger when you're standing next to it."),
    ('Uncle Seng', 'fisherman', 38, 20, 'E', 3, [('Poliwag', 12), ('Magikarp', 10), ('Goldeen', 13)], "Six hours, and not one bite. You'll do!", "Back to the pond, then.",
     "My wife thinks I come out here to fish. I come out here to sit down."),
    ('Priya', 'picnicker', 46, 12, 'S', 2, [('Skiddo', 13), ('Ponyta', 13)], "My Skiddo ate the sandwiches, so we've got time for a battle.", "It's having the cake now.",
     "There's a nice quiet spot by the pond, if yours has better manners."),
    ('Tan', 'hiker', 62, 15, 'S', 2, [('Geodude', 13), ('Rockruff', 13)], "Hold on! Nobody goes up Mt. Batok without warming up first.", "You're warm enough.",
     "There's a bit of ground south of here where people train for the climb. Good place to sort yourself out."),
    ('Ethan', 'camper', 66, 28, 'N', 2, [('Mankey', 13), ('Lillipup', 14)], "I pitched my tent, and the wind took it. Battle me while I wait for it to come back!", "Still no tent.",
     "It went over that rock. Or possibly over the mountain."),
]
TALK = [('old_man', 32, 16, 'S', 'PondMan', "I've sat by this pond every morning for thirty years. The mountain hasn't moved once.")]
BALLS = [(15, 23, 'GREAT_BALL'), (12, 3, 'POTION'), (36, 6, 'QUICK_BALL'), (76, 23, 'REPEL')]
SIGNS = [(27, 15, 'RouteSign', "Route 302\\nWest: Timah City\\lEast: Mt. Batok, for Faber Town\\lSouth: Route 316")]
SCRIPTS = '''
script Route302_EventScript_ShelfHiker {
    msgbox(format("I went into the tunnel down there, and I came out up here. There's more to that mountain than the way through."), MSGBOX_NPC)
}
'''
SUBS = [('data/maps/TimahCity_Route302_Gateway/map.json', '"dest_map": "MAP_ROUTE302",\n      "dest_warp_id": "0"', '"dest_map": "MAP_ROUTE302",\n      "dest_warp_id": "1"')]
WATER_ = [('water_mons', 4, [('POLIWAG', 10, 14), ('MARILL', 10, 14), ('LOTAD', 10, 14), ('GOLDEEN', 10, 14), ('WOOPER', 10, 14)]), ('fishing_mons', 30, [('MAGIKARP', 5, 10), ('GOLDEEN', 5, 10), ('MAGIKARP', 10, 25), ('GOLDEEN', 10, 25), ('BARBOACH', 10, 25), ('GOLDEEN', 20, 25), ('BARBOACH', 20, 25), ('CORPHISH', 20, 25), ('MAGIKARP', 20, 25), ('GOLDEEN', 20, 25)])]
WILD = {'day': WATER_, 'night': WATER_}


if __name__ == '__main__':
    m = build(); print(m.prove(START)); m.picture(ruler=True).convert('RGB').save(sys.argv[1])
