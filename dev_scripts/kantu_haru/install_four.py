"""Route 303 (with the sages and Kantu Falls' gatehouse), Route 316 (the training route), Route 307 and Faber Town, as mocked up.
One-shot: python -B install_four.py [--write]      never again with --write after editing these maps in Porymap (it refuses anyway)

  bridges   Faber's decks are drawn on the upper layer, so somebody on the ground (height 3) goes under them and somebody on the tops
            (height 4) goes over. The last square of each deck and any deck over rock is 4, deck over the valley floor is 15 (both), and
            the square of rock beyond each end is 0, where the height changes
  gate      the gatehouse's 30 pieces and two arrow squares are added, at the same ids, to every tileset Kantu Falls uses, since from
            its south edge you can see over into Route 303
"""
from lib import *
import re, tslib, faber, route303, batok_fork, route307
WRITE = '--write' in sys.argv; P = lambda *a: os.path.join(ROOT, *a); MB = tslib.MB
if os.path.exists(P('data/maps/Route316')): raise SystemExit('already installed')
FACE = {'N': 'UP', 'S': 'DOWN', 'E': 'RIGHT', 'W': 'LEFT'}; DIR = {'N': (0, -1), 'S': (0, 1), 'E': (1, 0), 'W': (-1, 0)}
KANTU = [('LAYOUT_KANTU_FALLS' + s) for s in ('', '_PEGS', '_DIGGING', '_BUILDING', '_WARM_RIVER', '_STOPPED', '_CENTRE')]
OUT = []                                            # (path, text or rows)
R = lambda x0, y0, x1, y1: [(x, y) for y in range(y0, y1 + 1) for x in range(x0, x1 + 1)]
load_json = lambda p: json.load(open(P(p)))
def dump(p, j): OUT.append((p, json.dumps(j, indent=2, ensure_ascii=False) + '\n'))
def words(m): return [[v | 1 << 12 if v in WET else v | (1 << 10 if m.solid[y][x] else 3 << 12) for x, v in enumerate(r)] for y, r in enumerate(m.g)]

# ---- the maps ------------------------------------------------------------------------------------------------------------------
m3, m6, m7, fb = route303.build(), batok_fork.build(), route307.build(), faber.build()
for m in (m3, m6, m7, fb): assert not m.check(), m.check()[:4]
m3.bush((19, 0), (19, 5)); m3.one(17, 15, 0x003); assert not m3.err, m3.err                      # no way round the gatehouse; the signpost by the road
grids = {'Route303': m3, 'Route316': m6, 'Route307': m7, 'FaberTown': fb}; w = {n: words(m) for n, m in grids.items()}
valley = {c for o in faber.OPEN for c in R(*o)} - {c for o in faber.WOODS for c in R(*o)}
F = w['FaberTown']; H = lambda x, y, h: F[y].__setitem__(x, F[y][x] & 0xFFF | h << 12); decks = []
for x0, x1, y in faber.WE: decks.append((R(x0, y, x1, y + 1), [(x, j) for x in (x0 - 1, x1 + 1) for j in (y, y + 1)], [(x, j) for x in (x0 - 2, x1 + 2) for j in (y, y + 1)]))
for x, y0, y1 in faber.NS: decks.append((R(x, y0, x + 1, y1), [(i, y) for y in (y0 - 1, y1 + 1) for i in (x, x + 1)], [(i, y) for y in (y0 - 2, y1 + 2) for i in (x, x + 1)]))
under = set()
for mid, end, step in decks:
    for c in mid:
        u = c in valley and c not in fb.top
        H(*c, 15 if u else 4); under |= {c} if u else set()
    for c in end: H(*c, 4)
    for c in step: assert not fb.solid[c[1]][c[0]], c; H(*c, 0)
print('squares you can walk under', len(under))
for n, m in grids.items(): print(n, m.W, m.H)

# Route 302's road carries on to the mountain and the fork
_, l2, g2, s2 = load('Route302'); m2 = Map(g2, s2); raw2 = tslib.read_bin(l2['blockdata_filepath'], l2['width']); was = [r[:] for r in g2]
m2.patch({(x, y) for y in range(30) for x in range(90) if g2[y][x] in range(0x118, 0x12B)} | set(R(46, 11, 61, 12)) | set(R(60, 11, 61, 29)) | set(R(60, 17, 80, 18)) | set(R(79, 15, 80, 18)), 'sand'); assert not m2.err
w['Route302'] = [[raw2[y][x] if was[y][x] == m2.g[y][x] else m2.g[y][x] | 3 << 12 for x in range(90)] for y in range(30)]

# ---- the gatehouse in Kantu Falls' tilesets ---------------------------------------------------------------------------------------
sh = tslib.Set('secondary/tosa_reserve_shrines'); others = [tslib.Set('secondary/kantu_falls_' + n) for n in ('digging', 'building', 'river', 'centre')]
ids = sorted({m3.g[y][x] for y in range(7) for x in range(30) if m3.g[y][x] >= 512})
used = {v & 1023 for i in KR.L.values() if i['secondary_tileset'] in ('gTileset_TosaReserveShrines', 'gTileset_KantuFallsDigging', 'gTileset_KantuFallsBuilding', 'gTileset_KantuFallsRiver', 'gTileset_KantuFallsCentre')
        for v in struct.unpack('<%dH' % (os.path.getsize(P(i['blockdata_filepath'])) // 2), open(P(i['blockdata_filepath']), 'rb').read())}
for i in (sh, *others): assert len(i.mt) == 512, i.rel
free = [i for i in range(1023, 511, -1) if i not in used and not any(any(s.mt[i - 512]) or s.at[i - 512] for s in (sh, *others))]
new = {v: free[k] for k, v in enumerate(ids)}; ARROW = [free[len(ids)], free[len(ids) + 1]]; g_ = tslib.general()
print('gatehouse ids', hex(min(new.values())), 'to', hex(max(new.values())), 'arrows', [hex(a) for a in ARROW])
for s in (sh, *others):
    slot = {}; busy = {e & 1023 for mt in s.mt for e in mt}; blank = [512 + i for i in range(511, 0, -1) if 512 + i not in busy]; have = {}
    for i, t in enumerate(s.tiles):
        if 512 + i in busy: have.setdefault(t, 512 + i)
    def tile(n):
        t = sh.tiles[n - 512]
        if s is sh: return n, 0
        for f, k in tslib.flips(t):
            if f in have: return have[f], k
        n = blank.pop(0)
        while len(s.tiles) <= n - 512: s.tiles.append(tuple(tuple([0] * 8) for _ in range(8)))
        s.tiles[n - 512] = t; have[t] = n; return n, 0
    for v, n in new.items():
        e, a = sh.meta(v); o = []
        for q in e:
            if q & 1023 >= 512: k, f = tile(q & 1023); assert q >> 12 < 6; o.append(k | ((q >> 10 & 3) ^ f) << 10 | (q >> 12) << 12)
            else: o.append(q)
        s.mt[n - 512] = o; s.at[n - 512] = a
    for n, v in zip(ARROW, (0x120, 0x122)): s.mt[n - 512] = list(g_.mt[v]); s.at[n - 512] = MB['MB_SOUTH_ARROW_WARP'] | g_.at[v] & 0xF000
for y in range(7):
    for x in range(30):
        v = w['Route303'][y][x]
        if v & 1023 in new: w['Route303'][y][x] = v & ~1023 | new[v & 1023]

# ---- layouts and joins --------------------------------------------------------------------------------------------------------------
L = load_json('data/layouts/layouts.json')
def lay(i): return next(l for l in L['layouts'] if l and l['id'] == i)
L['layouts'].append({**lay('LAYOUT_ROUTE303'), 'id': 'LAYOUT_ROUTE316', 'name': 'Route316_Layout', 'border_filepath': 'data/layouts/Route316/border.bin', 'blockdata_filepath': 'data/layouts/Route316/map.bin'})
for n, i, ts in (('Route303', 'LAYOUT_ROUTE303', 'gTileset_TosaReserveShrines'), ('Route316', 'LAYOUT_ROUTE316', 'gTileset_TosaReserveShrines'), ('Route307', 'LAYOUT_ROUTE307', route307.TS), ('FaberTown', 'LAYOUT_FABER_TOWN', 'gTileset_TosaPort')):
    l = lay(i); l['width'], l['height'], l['secondary_tileset'] = grids[n].W, grids[n].H, ts; OUT.append((l['blockdata_filepath'], w[n]))
OUT.append((lay('LAYOUT_ROUTE302')['blockdata_filepath'], w['Route302'])); OUT.append(('data/layouts/Route316/border.bin', tslib.read_bin(lay('LAYOUT_ROUTE303')['border_filepath'], 2)))
for i in KANTU:
    l = lay(i); b = tslib.read_bin(l['blockdata_filepath'], 65); assert [b[83][x] & 1023 for x in (16, 17)] == [0x120, 0x122], i
    for x, a in zip((16, 17), ARROW): b[83][x] = a | 3 << 12
    OUT.append((l['blockdata_filepath'], b))
dump('data/layouts/layouts.json', L)
J = {n: load_json('data/maps/%s/map.json' % n) for n in ('FaberTown', 'Route302', 'Route303', 'Route307', 'KantuFalls', 'PinestampTown')}
con = lambda n, *c: J[n].__setitem__('connections', [{'map': 'MAP_' + a, 'offset': o, 'direction': d} for a, o, d in c])
con('FaberTown', ('ROUTE302', 0, 'left'), ('ROUTE303', 15, 'up')); con('Route303', ('FABER_TOWN', -15, 'down'), ('KANTU_FALLS', -2, 'up'))
con('Route302', ('TIMAH_CITY', -4, 'left'), ('FABER_TOWN', 0, 'right'), ('ROUTE316', 50, 'down')); con('Route307', ('PINESTAMP_TOWN', 4, 'down'))
for c in J['PinestampTown']['connections']:
    if c['map'] == 'MAP_ROUTE307': c['offset'] = -4
J['Route316'] = {**J['Route302'], 'id': 'MAP_ROUTE316', 'name': 'Route316', 'layout': 'LAYOUT_ROUTE316', 'region_map_section': 'MAPSEC_ROUTE_316', 'object_events': [], 'warp_events': [], 'coord_events': [], 'bg_events': []}
con('Route316', ('ROUTE302', -50, 'up'))
gate = load_json('data/maps/TimahCity_NorthTosaReserve_Gateway/map.json'); gate['object_events'] = [o for o in gate['object_events'] if 'RECEPTIONIST' in o['graphics_id']]
gate.update(id='MAP_KANTU_FALLS_ROUTE303_GATEWAY', name='KantuFalls_Route303_Gateway', region_map_section='MAPSEC_KANTU_FALLS')
warp = lambda x, y, d, i, e=0: {'x': x, 'y': y, 'elevation': e, 'dest_map': 'MAP_' + d, 'dest_warp_id': str(i)}
gate['warp_events'] = [warp(4, 9, 'ROUTE303', 0, 3), warp(4, 1, 'KANTU_FALLS', 1, 3)]
for o in gate['object_events']: o['script'] = 'KantuFalls_Route303_Gateway_EventScript_Attendant'
J['KantuFalls_Route303_Gateway'] = gate
J['KantuFalls']['warp_events'] += [warp(16, 83, 'KANTU_FALLS_ROUTE303_GATEWAY', 1), warp(17, 83, 'KANTU_FALLS_ROUTE303_GATEWAY', 1)]
J['Route303']['warp_events'] = [warp(14, 5, 'KANTU_FALLS_ROUTE303_GATEWAY', 0)]; J['Route307']['warp_events'][0].update(x=22, y=6)
for i, c in enumerate([(43, 16), (42, 16), (3, 23), (56, 25), (13, 15), (19, 17), (14, 36), (47, 36), (42, 38), (44, 16)]): J['FaberTown']['warp_events'][i].update(x=c[0], y=c[1])

# ---- people ---------------------------------------------------------------------------------------------------------------------------
opp = open(P('include/constants/opponents.h')).read(); flags = open(P('include/constants/flags.h')).read(); party = open(P('src/data/trainers.party')).read()
CLS = {'fisherman': ('Fisherman', 'Male', 'Hiker'), 'camper': ('Camper', 'Male', 'Male'), 'picnicker': ('Picnicker', 'Female', 'Girl'), 'bug_catcher': ('Bug Catcher', 'Male', 'Male'), 'youngster': ('Youngster', 'Male', 'Male'),
       'lass': ('Lass', 'Female', 'Girl'), 'hiker': ('Hiker', 'Male', 'Hiker'), 'black_belt': ('Black Belt', 'Male', 'Intense'), 'pokemon_breeder_f': ('Pkmn Breeder', 'Female', 'Female'), 'farmer_f': ('Farmer', 'Female', 'Female'),
       'beauty': ('Aroma Lady', 'Female', 'Female'), 'woman_2': ('Aroma Lady', 'Female', 'Female'), 'school_kid_f': ('School Kid', 'Female', 'Female')}
PIC = {'pokemon_breeder_f': 'Pokemon Breeder F', 'farmer_f': 'Farmer F', 'school_kid_f': 'School Kid F'}
A, B, C = 'Route303', 'Route316', 'Route307'
TR = [  # map, name, sprite, x, y, facing, sight, team, intro, defeat, after
    (A, 'Goh', 'hiker', 19, 75, 'W', 3, [('Geodude', 20), ('Roggenrola', 20), ('Machop', 21)], "Mind the steps! It's a long way down to the falls.", "I've gone and slipped.",
     "Going down's the easy part. It's coming home to Faber Town that gets my knees."),
    (A, 'Hakim', 'black_belt', 27, 58, 'W', 3, [('Mankey', 21), ('Hawlucha', 22)], "I train up here so nobody sees me fall over.", "And now somebody has.",
     "There's a set of steps down to the woods from here. Not everybody spots them."),
    (A, 'Danish', 'camper', 7, 54, 'E', 3, [('Skiddo', 20), ('Ponyta', 21)], "This is my glade! Well, I got here first.", "All right, you can share it.",
     "The road's just over that ledge. You'd never know, would you?"),
    (A, 'Kai Jie', 'bug_catcher', 24, 48, 'S', 3, [('Ledian', 20), ('Heracross', 21)], "Shh. I'm being a tree. …You saw me, didn't you?", "I need better leaves.",
     "I've stood here since breakfast, and a Hoppip landed on my head. Best day ever."),
    (A, 'Nur Aini', 'picnicker', 5, 23, 'S', 3, [('Swablu', 21), ('Hoppip', 20), ('Skiddo', 21)], "Everybody up at the gate's queueing. I brought lunch instead.", "You can have a sandwich.",
     "Those sages haven't moved since I sat down. I admire it, really."),
    (B, 'Rizwan', 'camper', 22, 19, 'W', 3, [('Rockruff', 12), ('Lillipup', 12)], "Are you here to train for Mt. Batok too?", "Back to the warm-ups.",
     "Everybody stops here before the climb. Nobody wants to be tired by the first cave."),
    (B, 'Uncle Bok', 'fisherman', 28, 33, 'E', 3, [('Poliwag', 13), ('Barboach', 13)], "I came to get fit for the mountain. Then I found the pond.", "Ah well. Back to fishing.",
     "Climbing can wait. The mountain's not going anywhere."),
    (B, 'Jayden', 'youngster', 43, 23, 'W', 3, [('Taillow', 13), ('Skwovet', 12), ('Mankey', 13)], "Fifty laps! I've done fifty laps! Fight me!", "Can't… breathe…",
     "OK, it was twelve laps. But they were big ones."),
    (B, 'Prakash', 'hiker', 45, 13, 'W', 3, [('Geodude', 13), ('Onix', 14)], "Rule one of climbing: know the rock. Meet the rock!", "The rock has met you.",
     "Mt. Batok's full of Rock types. Practise on mine, and theirs won't surprise you."),
    (B, 'Mei Fen', 'picnicker', 66, 32, 'N', 3, [('Riolu', 14), ('Hoppip', 13)], "My Riolu's been copying the Black Belt all week.", "It's still learning.",
     "He punches a tree. My Riolu punches a tree. I hold the towels."),
    (B, 'Suhaimi', 'hiker', 50, 25, 'N', 3, [('Roggenrola', 14), ('Dwebble', 14)], "I turned back at the second cave last year. Not this time!", "Maybe next year.",
     "If you get stuck up there, come back down here. There's no shame in it."),
    (B, 'Sensei Koh', 'black_belt', 72, 21, 'N', 3, [('Machop', 14), ('Makuhita', 14), ('Hawlucha', 15)], "You've come to the end of the road. So this is your last lesson.", "The student is ready.",
     "What's behind me took me ten years to learn. Take it. I know it by heart."),
    (C, 'Ong', 'hiker', 25, 9, 'W', 3, [('Graveler', 21), ('Roggenrola', 21), ('Machop', 22)], "The mountain comes out just here. Took me all day!", "I should have sat down first.",
     "Follow the road down, and it turns into farms before you know it."),
    (C, 'Firdaus', 'camper', 30, 17, 'W', 3, [('Staravia', 22), ('Ponyta', 22)], "No road, no signs, no people. Perfect! …Oh. Hello.", "It's still nearly perfect.",
     "It gets tidier the further down you go. I like this end."),
    (C, 'Shu Fen', 'picnicker', 6, 33, 'E', 3, [('Deerling', 22), ('Buneary', 22)], "I followed a Deerling here, and now I don't know where I am.", "At least I've got company.",
     "The Deerling knows the way. I just have to ask it nicely."),
    (C, 'Aidil', 'bug_catcher', 34, 37, 'W', 3, [('Pineco', 21), ('Spinarak', 21), ('Ledian', 23)], "Look under that log! No, not now, I'm busy. Battle!", "The log was better.",
     "Farmers don't like Bugs in their crops. Up here, nobody minds them."),
    (C, 'Kavitha', 'pokemon_breeder_f', 29, 78, 'E', 3, [('Mareep', 22), ('Ponyta', 23), ('Miltank', 23)], "These Pokémon have never been in a hurry in their lives. Watch!", "They're still not in a hurry.",
     "It's quiet out here. The Pokémon grow up calm, and so did I."),
    (C, 'Mdm. Yap', 'farmer_f', 22, 95, 'E', 3, [('Seedot', 22), ('Skiddo', 23), ('Tauros', 23)], "You're not standing on my seedlings, are you?", "Mind the rows on your way out.",
     "Up at four, in bed by eight. I wouldn't swap it for all of Changu City."),
    (C, 'Rosalind', 'beauty', 30, 111, 'W', 3, [('Roselia', 23), ('Gloom', 23), ('Comfey', 24)], "Breathe in. That's jasmine. Breathe out. That's a battle.", "Such a fresh scent of defeat.",
     "I pick the flowers before sunrise, when they smell strongest."),
    (C, 'Xiu Ling', 'lass', 13, 111, 'E', 3, [('Flabébé', 23), ('Skiploom', 23)], "I'm making a flower crown. You can have it if you win!", "I ran out of daisies anyway.",
     "You have to go in and out of all the gardens. That's how they get you to look at them."),
    (C, 'Hui Min', 'school_kid_f', 8, 117, 'N', 3, [('Vulpix', 23), ('Dedenne', 24)], "Our teacher said to draw a flower. I've got… ah… ah-CHOO!", "By dose is all blocked.",
     "It's hay fever. I love flowers. They just don't love me back."),
    (C, 'Jasmine', 'woman_2', 37, 121, 'W', 3, [('Sunflora', 24), ('Bellossom', 24)], "Every flower in my shop comes from this field. Come and see!", "I'll put you together a bunch.",
     "The shop's in Changu City, but I'd much rather be out here."),
]
TALK = {  # map: (sprite, x, y, facing, key, text)
    A: [('expert_m', 13, 10, 'S', 'OldPilgrim', "I used to queue. Now I stand by the bench and let the shrine come to me.")],
    C: [('old_woman', 8, 53, 'S', 'Cottage', "The last house before the mountain, that's mine. The Teddiursa come to the window at night."),
        ('farmer_m', 36, 77, 'S', 'Rancher', "Everything here was wild once. We only put the fences up so they'd know where dinner is."),
        ('farmer_m', 7, 98, 'E', 'FarmerWest', "Rain, sun, rain, sun. That's all the news we get out here, and it's all I want."),
        ('expert_f', 34, 97, 'S', 'FarmerEast', "My grandmother planted the first row, and I'll plant the next. There's no hurry."),
        ('farmer_m', 29, 98, 'W', 'Scarecrow', "That scarecrow does a terrible job. The Murkrow perch on it while they pick out which of my crops to eat!"),
        ('little_girl', 21, 111, 'S', 'SniffingGirl', "Sniff, sniff. This one smells like soap! Sniff. This one smells like Mum!"),
        ('little_boy', 17, 121, 'N', 'SneezingBoy', "Ah… ah… ah-CHOO! …I did that on purpose. The petals go everywhere!"),
        ('girl_1', 24, 120, 'W', 'GardenVisitor', "Pinestamp Town's just down the road. I've been saying I'll go for an hour now.")],
    'FaberTown': [('expert_f', 34, 27, 'W', 'Stall', "Buns, bandages and bootlaces! Everything a climber forgets."),
                  ('girl_1', 26, 29, 'E', 'BridgeGirl', "I've counted the bridges twice. There are six of them, and I've waved from every one.")]}
SAGES = ["Sage: The gate is just there. We are nearly in.\\pSage: We have been nearly in for some time.", "Sage: We have come on a pilgrimage to Kantu Shrine. Patience is a virtue.",
         "Sage: A young Trainer once asked me how long the queue takes.\\pSage: They came back with four Badges, and we had all gone in.", "Sage: The one in front of me is humming. Patience is a virtue.", "Sage: Is this the end of the queue? Good. I should like to be at the end of something."]
BALLS = {A: [(15, 75, 'SUPER_POTION'), (28, 57, 'PP_UP'), (3, 52, 'BIG_MUSHROOM'), (3, 34, 'GREAT_BALL'), (27, 32, 'DUSK_BALL')], B: [(55, 15, 'SUPER_POTION'), (12, 34, 'EXP_CANDY_S'), (73, 32, 'MUSCLE_BAND'), (73, 19, 'TM_BULK_UP')],
         C: [(36, 20, 'ETHER'), (4, 30, 'REVIVE'), (8, 38, 'SUPER_POTION'), (38, 46, 'NEST_BALL'), (35, 53, 'MOOMOO_MILK'), (35, 82, 'HONEY'), (37, 111, 'SUN_STONE'), (12, 120, 'ROSE_INCENSE')], 'FaberTown': [(1, 39, 'NUGGET')]}
SIGNS = {A: [(17, 15, 'RouteSign', "Route 303\\nNorth: Kantu Falls\\lSouth: Faber Town")], B: [(13, 12, 'RouteSign', "Route 316\\nThe foot of Mt. Batok. There is no way through.")],
         C: [(24, 14, 'RouteSign', "Route 307\\nNorth: Mt. Batok\\lSouth: Pinestamp Town"), (23, 68, 'FarmSign', "Please shut the gate behind you.\\nIf there is no gate, please think about shutting it."), (7, 52, 'CottageDoor', "Nobody's in. There's a smell of baking.")]}


def obj(m, gfx, x, y, move, script, flag='0', tt='TRAINER_TYPE_NONE', sight='0', h=3, **k):
    assert m not in grids or not grids[m].solid[y][x], (m, gfx, x, y)
    return {**k, 'graphics_id': 'OBJ_EVENT_GFX_' + gfx.upper(), 'x': x, 'y': y, 'elevation': h, 'movement_type': 'MOVEMENT_TYPE_' + move, 'movement_range_x': 0, 'movement_range_y': 0, 'trainer_type': tt, 'trainer_sight_or_berry_tree_id': str(sight), 'script': script, 'flag': flag}


slots = [int(x) for x in re.findall(r'^#define TRAINER_\w+\s+(\d+)\s+// FREE', opp, re.M)]; hides = [x for x in re.findall(r'^#define (FLAG_HIDE_\w+)\s+0x\w+\s+// FREE', flags, re.M)]; story = re.findall(r'^#define (FLAG_\w+)\s+(0x\w+)\s+// FREE', flags, re.M)
def claim(name, where):
    global opp
    n = slots.pop(0); q = re.search(r'^#define (TRAINER_\w+)(\s+)%d\s+// FREE.*$' % n, opp, re.M); opp = opp.replace(q.group(0), '#define %-43s %d  // %s (was %s)' % (name, n, where, q.group(1))); return q.group(1)
def entry(old, name, shown, cls, pic, gender, music, team, iv):
    global party
    i = party.index('=== %s ===' % old); j = party.index('\n=== ', i) + 1; v = ' / '.join('%d %s' % (iv, s) for s in ('HP', 'Atk', 'Def', 'SpA', 'SpD', 'Spe'))
    party = party[:i] + '=== %s ===\nName: %s\nClass: %s\nPic: %s\nGender: %s\nMusic: %s\nDouble Battle: No\nAI: Basic Trainer\n\n' % (name, shown, cls, pic, gender, music) + ''.join('%s\nLevel: %d\nIVs: %s\n\n' % (s, l, v) for s, l in team) + party[j:]
def flag(name, old, note):
    global flags
    q = re.search(r'^#define %s\s+(0x\w+)\s+// FREE.*$' % old, flags, re.M); flags = flags.replace(q.group(0), '#define %-59s %s // Orchid: %s (was %s)' % (name, q.group(1), note, old))


ev = {n: [] for n in grids}; sc = {n: '' for n in grids}; NPC = '\nscript %s_EventScript_%s {\n    msgbox(format("%s"), %s)\n}\n'
for m, name, gfx, x, y, f, sight, team, intro, defeat, after in TR:
    k = re.sub(r'\W', '', name.title()); t = 'TRAINER_%s_%s' % (re.sub(r'\W+', '_', name).strip('_').upper(), m.upper()); c, gender, music = CLS[gfx]
    assert max(map(len, (name,))) <= 10, name
    entry(claim(t, m.replace('Route', 'Route ')), t, name, c, PIC.get(gfx, c), gender, music, team, {A: 8, B: 4, C: 8}[m])
    for i in range(1, sight + 1):
        a, b = x + DIR[f][0] * i, y + DIR[f][1] * i
        if grids[m].solid[b][a]: print('  sight of', name, 'stops at', i); break
    ev[m].append(obj(m, gfx, x, y, 'FACE_' + FACE[f], '%s_EventScript_%s' % (m, k), tt='TRAINER_TYPE_NORMAL', sight=sight))
    sc[m] += '\nscript %s_EventScript_%s {\n    trainerbattle_single(%s, %s_Text_%sIntro, %s_Text_%sDefeat)\n    msgbox(format("%s"), MSGBOX_AUTOCLOSE)\n    end\n}\n\ntext %s_Text_%sIntro {\n    format("%s")\n}\n\ntext %s_Text_%sDefeat {\n    format("%s")\n}\n' % (m, k, t, m, k, m, k, after, m, k, intro, m, k, defeat)
for m, ts in TALK.items():
    for gfx, x, y, f, k, text in ts: ev[m].append(obj(m, gfx, x, y, 'FACE_' + FACE[f], '%s_EventScript_%s' % (m, k))); sc[m] += NPC % (m, k, text, 'MSGBOX_NPC')
for i, (x, y) in enumerate(route303.SAGES):
    ev[A].append(obj(A, 'sage', x, y, 'FACE_UP', 'Route303_EventScript_Sage%d' % (i + 1), 'FLAG_TEMP_ROUTE303_HIDE_SAGES')); sc[A] += NPC % (A, 'Sage%d' % (i + 1), SAGES[i], 'MSGBOX_NPC')
for m, bs in BALLS.items():
    for x, y, item in bs:
        n = 'FLAG_ITEM_%s_%s' % ({'FaberTown': 'FABER_TOWN'}.get(m, m.upper()), item); flag(n, hides.pop(0), 'item ball'); ev[m].append(obj(m, 'item_ball', x, y, 'NONE', 'Common_EventScript_FindItem', n, sight='ITEM_' + item))
sign = lambda x, y, s, f='ANY': {'type': 'sign', 'x': x, 'y': y, 'elevation': 0, 'player_facing_dir': 'BG_EVENT_PLAYER_FACING_' + f, 'script': s}
for m, ss in SIGNS.items():
    J[m]['bg_events'] = [sign(x, y, '%s_EventScript_%s' % (m, k)) for x, y, k, _ in ss]; sc[m] += ''.join(NPC % (m, k, t, 'MSGBOX_SIGN') for _, _, k, t in ss)
for m in (A, B, C): J[m]['object_events'] = ev[m]
T = J['FaberTown']; O = T['object_events']
# the petition's stall on the square: the table is 27 to 29, 26 (src/water_plant.c)
for i, (x, y) in enumerate([(27, 18), (5, 27), (44, 41), (41, 18), (57, 38), (28, 25), (26, 27), (29, 28), (28, 26), (27, 25)]):
    assert not fb.solid[y][x], (x, y); O[i].update(x=x, y=y)
O[0]['elevation'] = 4                       # up on the bridge
O[4].update(movement_type='MOVEMENT_TYPE_FACE_LEFT'); O[2].update(movement_type='MOVEMENT_TYPE_LOOK_AROUND'); O += ev['FaberTown']
N = 'NORTH'; FS = 'FaberTown_EventScript_'
T['bg_events'] = [sign(28, 10, FS + 'TownSign'), sign(14, 15, 'Common_EventScript_ShowPokemonCenterSign', N), sign(15, 15, 'Common_EventScript_ShowPokemonCenterSign', N), sign(20, 17, 'Common_EventScript_ShowPokemartSign', N), sign(21, 17, 'Common_EventScript_ShowPokemartSign', N),
                  sign(34, 48, FS + 'GymSign'), sign(27, 26, 'WaterPetition_EventScript_Table'), sign(29, 26, 'WaterPetition_EventScript_Table'), sign(24, 24, FS + 'WaySign'), sign(33, 36, FS + 'LanternSign')]
sc['FaberTown'] += NPC % ('FaberTown', 'WaySign', "West: Mt. Batok, and down to Route 302\\nEast: Mt. Batok, and down to Route 307\\lNorth: Route 303", 'MSGBOX_SIGN') + NPC % ('FaberTown', 'LanternSign', "The stonecutters' lantern. It was cut from the first rock they moved.", 'MSGBOX_SIGN')
for m, j in J.items():
    s = [(o['x'], o['y']) for o in j['object_events']]; assert len(set(s)) == len(s) or m in ('KantuFalls', 'Route302', 'PinestampTown'), (m, [c for c in s if s.count(c) > 1]); assert len(s) <= 64
    dump('data/maps/%s/map.json' % m, j)

# ---- scripts ----------------------------------------------------------------------------------------------------------------------------
flag('FLAG_FABER_RELAID_SEEN', story[0][0], 'a save made since Faber Town, Route 303 and Route 307 were laid again')
a = '#define FLAG_TEMP_KANTU_HIDE_HARU_BATTLE'; i = flags.index('\n', flags.index(a)) + 1
flags = flags[:i] + '#define FLAG_TEMP_ROUTE303_HIDE_SAGES           FLAG_TEMP_1 // Orchid: the sages queueing at Kantu Falls\' gatehouse have gone in\n' + flags[i:]
SEEN = '        setflag(FLAG_FABER_RELAID_SEEN) // src/overworld.c\n'
f = open(P('data/maps/FaberTown/scripts.pory')).read(); h = '        setflag(FLAG_VISITED_FABER_TOWN) // Fly\n'; assert h in f
f = f.replace(h, h + SEEN); old = 'Faber Town Pokémon Gym\\nLeader: Meru. Fighting-type Pokémon.'; assert old in f
f = f.replace(old, 'West: Faber Town Pokémon Gym\\nLeader: Meru. Fighting-type Pokémon.'); OUT.append(('data/maps/FaberTown/scripts.pory', f.rstrip('\n') + '\n' + sc['FaberTown']))
HEAD = {A: '''mapscripts Route303_MapScripts {
    MAP_SCRIPT_ON_TRANSITION {
%s        // The sages queue at the gatehouse until Tork's Badge. Anybody who comes out of it from the falls finds the way clear
        getplayerxy(VAR_TEMP_0, VAR_TEMP_1)
        if (flag(FLAG_BADGE04_GET) || var(VAR_TEMP_1) <= 6) {
            setflag(FLAG_TEMP_ROUTE303_HIDE_SAGES)
        }
    }
}
''' % SEEN, B: 'mapscripts Route316_MapScripts {}\n', C: '''mapscripts Route307_MapScripts {
    MAP_SCRIPT_ON_LOAD {
        callnative(RanchTown_DrawEdge) // what can be seen of Pinestamp from here
    }
    MAP_SCRIPT_ON_TRANSITION {
%s    }
}
''' % SEEN}
for m in (A, B, C): OUT.append(('data/maps/%s/scripts.pory' % m, HEAD[m] + sc[m]))
OUT.append(('data/maps/KantuFalls_Route303_Gateway/scripts.pory', 'mapscripts KantuFalls_Route303_Gateway_MapScripts {}\n' + NPC % ('KantuFalls_Route303_Gateway', 'Attendant', "Kantu Falls is just through here. Please leave the pools as you found them.", 'MSGBOX_NPC')))

# ---- tables -----------------------------------------------------------------------------------------------------------------------------------
G_ = load_json('data/maps/map_groups.json'); G_['gMapGroup_MtBatok'].append('Route316'); G_['gMapGroup_Gateways'].append('KantuFalls_Route303_Gateway'); dump('data/maps/map_groups.json', G_)
def sub(p, a, b, n=1):
    for i, (q, t) in enumerate(OUT):
        if q == p: assert t.count(a) == n, (p, a, t.count(a)); OUT[i] = (q, t.replace(a, b)); return
    t = open(P(p)).read(); assert t.count(a) == n, (p, a, t.count(a)); OUT.append((p, t.replace(a, b)))
inc = lambda n: '\t.include "data/maps/%s/scripts.inc"\n' % n
sub('data/event_scripts.s', inc('MtBatok_Summit'), inc('MtBatok_Summit') + inc('Route316') + inc('KantuFalls_Route303_Gateway'))
E = load_json('src/data/wild_encounters.json'); en = E['wild_encounter_groups'][0]['encounters']; i = max(k for k, e in enumerate(en) if e['map'] == 'MAP_ROUTE302') + 1
DAY = 'TAILLOW MACHOP GEODUDE MANKEY SKWOVET MAKUHITA ROCKRUFF LILLIPUP RIOLU DUNSPARCE HAWLUCHA TIMBURR'; NIGHT = 'HOOTHOOT MACHOP GEODUDE MANKEY SKWOVET MAKUHITA ROCKRUFF MURKROW RIOLU MEOWTH HAWLUCHA TIMBURR'
en[i:i] = [{'map': 'MAP_ROUTE316', 'base_label': 'gRoute316' + s, 'land_mons': {'encounter_rate': 20, 'mons': [{'min_level': 11 + (k > 7), 'max_level': 14 + (k > 7), 'species': 'SPECIES_' + n} for k, n in enumerate(t.split())]}} for s, t in (('', DAY), ('_Night', NIGHT))]
dump('src/data/wild_encounters.json', E)
S_ = load_json('src/data/region_map/region_map_sections.json'); S_['map_sections'].append({'id': 'MAPSEC_ROUTE_316', 'name': 'Route 316', 'x': 12, 'y': 5, 'width': 1, 'height': 1}); dump('src/data/region_map/region_map_sections.json', S_)
p = 'src/data/region_map/region_map_layout.h'; t = open(P(p)).read(); row = [r for r in t.split('\n') if r.startswith('    {MAPSEC')][5]; c = row.strip(' {},').split(', '); assert len(c) == 28 and c[12] == 'MAPSEC_NONE' and c[17] == 'MAPSEC_ROUTE_307', c
c[12] = 'MAPSEC_ROUTE_316'; OUT.append((p, t.replace(row, '    {' + ', '.join(c) + '},')))
HB = 'src/data/pokedex_habitats.h'; sub(HB, '{23, 8}, {14, 14},\n};', '{23, 8}, {14, 14}, {12, 5},\n};'); sub(HB, '    {MAPSEC_INKA_SEAWALL, 0, 14, 14, 97, 1}, // Inka Seawall\n', '    {MAPSEC_INKA_SEAWALL, 0, 14, 14, 97, 1}, // Inka Seawall\n    {MAPSEC_ROUTE_316, 1, 12, 5, 98, 1}, // Route 316\n')
sub('src/data/battle_backdrops.h', '    { MAPSEC_ROUTE_315, &sBattleBackdrop_Route315 },\n', '    { MAPSEC_ROUTE_315, &sBattleBackdrop_Route315 },\n    { MAPSEC_ROUTE_316, &sBattleBackdrop_TrRoute302 },\n')
sub('src/water_plant.c', '{MAP_FABER_TOWN, MAP_FABER_TOWN_GYM, FLAG_BADGE02_GET, 24, 9}', '{MAP_FABER_TOWN, MAP_FABER_TOWN_GYM, FLAG_BADGE02_GET, 28, 26}')
HL = load_json('src/data/heal_locations.json'); [h.update(x=13, y=16) for v in HL.values() if isinstance(v, list) for h in v if h.get('id') == 'HEAL_LOCATION_FABER_TOWN']; dump('src/data/heal_locations.json', HL)
D = 'dev_scripts/townmap_previews/descriptions.md'
sub(D, 'A town carved from the cliffs, with houses built into the rock. Mt. Batok rises above it to the west.', 'A town in a dip in Mt. Batok, ringed by rock. Its houses stand on separate hilltops, joined by wooden bridges.')
sub(D, 'A grassy route that leads north from Faber Town up to Kantu Falls.', 'A path down from the mountains around Faber Town, across a wooded plain to the gatehouse at Kantu Falls.')
sub(D, 'A road from Faber Town south to Pinestamp Town. The east side of Mt. Batok comes out just north of it.', "A quiet road from Mt. Batok's east foot to Pinestamp Town. It starts out wild, and ends among farms and flower gardens.")
sub(D, '### Mt. Batok (MAPSEC_MT_BATOK)', "### Route 316 (MAPSEC_ROUTE_316)\nWoods and clearings at Mt. Batok's west foot. Trainers come here to practise before the climb. There is no way through.\n\n### Mt. Batok (MAPSEC_MT_BATOK)")
q = 'src/overworld.c'
sub(q, 'void CB2_ContinueSavedGame(void)\n{', '''// The same for Faber Town, Route 303 and Route 307, which were laid again on 27 December 2026. Each sets the flag on entry
static void Faber_RescueOldSave(void)
{
    static const u16 sRelaid[] = {MAP_FABER_TOWN, MAP_ROUTE303, MAP_ROUTE307};
    u16 here = (gSaveBlock1Ptr->location.mapGroup << 8) | gSaveBlock1Ptr->location.mapNum;
    u32 i;

    if (FlagGet(FLAG_FABER_RELAID_SEEN))
        return;
    for (i = 0; i < ARRAY_COUNT(sRelaid); i++)
    {
        if (here == sRelaid[i])
        {
            SetWarpData(&gSaveBlock1Ptr->continueGameWarp, sRelaid[i] >> 8, sRelaid[i] & 0xFF, 0, -1, -1);
            SetContinueGameWarpStatus();
            FlagSet(FLAG_FABER_RELAID_SEEN);
            return;
        }
    }
}

void CB2_ContinueSavedGame(void)
{'''); sub(q, '    MtBatok_RescueOldSave();\n', '    MtBatok_RescueOldSave();\n    Faber_RescueOldSave();\n')
t = load_json('dev_scripts/region_map_tagger/tags.json')
t['areas'].append({'key': 'MAPSEC_ROUTE_316', 'id': 'MAPSEC_ROUTE_316', 'originalId': 'MAPSEC_ROUTE_316', 'name': 'Route 316', 'origName': 'Route 316', 'kind': 'route', 'notes': "Off Route 302, at Mt. Batok's west foot. A dead end.", 'kanto': False, 'habitat': 'NORTH'})
assert t['grid'][5][12] is None; t['grid'][5][12] = 'MAPSEC_ROUTE_316'; t['mapAssign']['Route316'] = 'MAPSEC_ROUTE_316'; dump('dev_scripts/region_map_tagger/tags.json', t)
OUT += [('include/constants/opponents.h', opp), ('include/constants/flags.h', flags), ('src/data/trainers.party', party)]

# ---- proof: walked with the game's own height rules -------------------------------------------------------------------------------------------
def flood(n, start, h=3, block=()):
    g = w[n]; m = grids[n]; e = lambda x, y: g[y][x] >> 12; seen = {(*start, h)}; q = [(*start, h)]
    while q:
        x, y, k = q.pop()
        for d, (dx, dy) in DIR.items():
            a, b = x + dx, y + dy
            if not (0 <= a < m.W and 0 <= b < m.H): continue
            if LEDGES.get(m.g[b][a]) == d: a, b = a + dx, b + dy
            if not (0 <= a < m.W and 0 <= b < m.H) or m.solid[b][a] or (a, b) in block: continue
            z = e(a, b)
            if k and z not in (0, 15) and z != k: continue
            s = (a, b, k if z == 15 or e(x, y) == 15 else z)
            if s not in seen: seen.add(s); q.append(s)
    return seen
def reach(n, start, h=3, extra=()):
    s = flood(n, start, h); at = {c[:2] for c in s}; want = [(o['x'], o['y']) for o in J[n]['object_events']] + list(extra); print(n, len(at), 'missed', [c for c in want if c not in at]); return s
reach('Route303', (14, 99)); reach('Route316', (10, 0)); reach('Route307', (22, 7), extra=[(20, 131)]); assert (14, 5) not in {c[:2] for c in flood('Route303', (14, 99), block=route303.SAGES)}
s = reach('FaberTown', (43, 17), extra=[(29, 0), (3, 24), (56, 26), (13, 16), (19, 18), (14, 37), (47, 37), (42, 39)])
print('bridge squares walked both under and over', sum((*c, 3) in s and (*c, 4) in s for c in under), 'of', len(under)); print('on the deck at ground height', [c for c in s if c[2] == 3 and F[c[1]][c[0]] >> 12 == 4][:3])
print('free: trainers', len(slots), 'hide flags', len(hides), 'story', len(story) - 1)
if WRITE:
    for s_ in (sh, *others): s_.save()
    for p, t in OUT:
        os.makedirs(os.path.dirname(P(p)), exist_ok=True)
        if isinstance(t, str): open(P(p), 'w').write(t)
        else: tslib.write_bin(p, t)
    print('wrote', len(OUT), 'files')
