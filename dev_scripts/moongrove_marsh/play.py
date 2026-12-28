"""Headless proof of Moongrove Marsh, with the manor's Game class (dev_scripts/abandoned_house_tileset/play.py; same harness ROM and use).

    G19_RUNNER=... G19_PORT=... G19_SHOTS=... <venv python> -B .../play.py <dir>/h <part> ...

  reach_low0-3 reach_high0-3   a quarter of the finds each: rows, by the solver's own route, to every find the tide allows: the boat goes where marsh_maze.py says it goes
  pockets                a race keeps the boat out at high tide; a low tide's flats stop short of the water behind them
  grove0-2               in through each seam, out again with the boat waiting; each resident battles, is caught, and is gone
  trainer0-2             each sees the boat, battles, loses, and leaves it afloat
  seam mud gym           the city line both ways; the flats' wild Pokémon; the Gym's own boat
  tide                   the flats and races change with the hour, and hold while the player's there
"""
import importlib.util
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import marsh_maze as Z  # noqa: E402
_s = importlib.util.spec_from_file_location('manor', os.path.join(HERE, '..', 'abandoned_house_tileset', 'play.py'))
Mn = importlib.util.module_from_spec(_s)
_s.loader.exec_module(Mn)
P19, log, DEF, ES = Mn.P19, Mn.log, Mn.DEF, Mn.ES
MARSH, KEY = 'MoongroveMarsh', {'n': 'UP', 's': 'DOWN', 'w': 'LEFT', 'e': 'RIGHT'}
MZ = Z.Marsh(Z.SEED)
MZ.sound()
OBJ = P19.Map(MARSH).j['object_events']
ROWERS = [(o['x'], o['y']) for o in OBJ if 'ROWER' in o['graphics_id']]
TRAINERS = ['TRAINER_%s_MARSH' % n for n in ('KELVIN', 'SURIA', 'BAKAR')]
BOAT, SURFING = 1, 8
SHOAL = int(re.search(r'MoongroveMarsh_Shoal\s+(0x\w+)', open(os.path.join(HERE, '../../include/constants/metatile_labels.h')).read()).group(1), 16)


def go(g, hour, folder=MARSH):
    g.go('MoongroveCity_Gym')
    g.clock(Mn.WED, hour)
    g.go(folder)
    g.wait(30)


def home(g, hour):
    go(g, hour)
    g.walk(MARSH, Z.HOME)
    g.face('RIGHT')
    board(g)


def board(g):
    """into the boat in front: YES at the question"""
    for _ in range(12):
        g.press('A', after=30)
        if afloat(g):
            break
    g.wait(60)


def afloat(g):
    return bool(g.e.r8('gPlayerAvatar') & SURFING)


def at(g):
    return g.where()[:2]


def settle(g):
    """until the current lets go"""
    last, still = None, 0
    for _ in range(200):
        g.wait(6)
        p = at(g)
        still = still + 1 if p == last else 0
        last = p
        if still >= 4:
            return p


def route(tide, start, goal):
    """keys from one boat square to a goal state, going round the other rowers"""
    ways, bank = MZ.graph(tide, set(ROWERS))
    kind = {}
    seen, todo = {start: None}, [start]
    while todo:
        s = todo.pop(0)
        if goal(s, bank):
            out = []
            while seen[s]:
                out.append(s)
                s = seen[s]
            return out[::-1], bank
        if s[0] == 'boat':
            for t in ways(s):
                if t not in seen:
                    seen[t] = s
                    todo.append(t)
    return None, bank


def stroke(g, tide, s, t, bank):
    """one push from s towards t; the key is the one the solver used"""
    for k, d in Z.STEP.items():
        q = (s[1][0] + d[0], s[1][1] + d[1])
        kind = MZ.kind(q, tide)
        if t[0] == 'foot':
            hit = kind == 'dry' and bank[q] == t[1]
        else:
            r, n = q, 0
            while MZ.kind(r, tide) in Z.STEP and n < 200:
                e = Z.STEP[MZ.kind(r, tide)]
                nxt = (r[0] + e[0], r[1] + e[1])
                if MZ.kind(nxt, tide) == 'solid':
                    break
                r, n = nxt, n + 1
            hit = kind not in ('dry', 'solid') and r == t[1]
        if hit:
            g.e.press(KEY[k], hold=4, after=8)
            return settle(g)
    raise AssertionError('no push from %s to %s' % (s, t))


def row(g, tide, goal, name):
    """follows the route; False where the game and the solver part company"""
    here = ('boat', at(g))
    path, bank = route(tide, here, goal)
    if path is None:
        log(False, '%s: no route from %s' % (name, here))
        return False
    for t in path:
        for _ in range(3):
            p = stroke(g, tide, here, t, bank)
            if g.in_battle():
                g.run()
                p = settle(g)
            if p != here[1]:
                break
        ok = (p == t[1] and afloat(g)) if t[0] == 'boat' else (bank.get(p) == t[1] and not afloat(g))
        if not ok:
            g.shot('lost')
            log(False, '%s: pushed from %s to %s, but stands at %s' % (name, here, t, p))
            return False
        here = t
    return len(path)


def beaten(g):
    for n in TRAINERS:
        g.setflag(0x500 + DEF(n))


def reach(g, tide, hour, part):
    beaten(g)
    home(g, hour)
    log(afloat(g) and at(g) == Z.MOORING, 'into the boat at the landing')
    names = sorted(MZ.jobs, key=lambda e: MZ.far.get((e, tide)) or 9999)
    names = [e for e in names if MZ.jobs[e] not in ('high', 'low') or MZ.jobs[e] == tide]
    for e in names[part::4]:
        sq = MZ.banks()[e]
        n = row(g, tide, lambda s, bank: s[0] == 'foot' and s[1] == bank[sq[0]], str(e))
        if not n:
            return
        item = next((o for o in OBJ if 'ITEM_BALL' in o['graphics_id'] and (o['x'], o['y']) in sq), None)
        if item:
            near(g, tide, (item['x'], item['y']))
            g.press('A', after=30)
            g.through(14, 'A')
            log(g.has(item['flag']), '%s tide, %d strokes: %s' % (tide, n, item['trainer_sight_or_berry_tree_id']))
        else:
            log(True, '%s tide, %d strokes: the bank by %s' % (tide, n, MZ.jobs[e]))
        # back to the boat, wherever it was left
        b = boat(g)
        near(g, tide, b)
        board(g)
        if not afloat(g):
            g.shot('ashore')
            return log(False, 'back into the boat at %s from %s' % (b, at(g)))


def boat(g):
    return g.people()[BOAT][:2]


def near(g, tide, p):
    """walk (mud and grass) to a square beside p, and face it"""
    solid = {(o['x'], o['y']) for o in OBJ if 'ITEM_BALL' in o['graphics_id'] and not g.has(o['flag'])}
    start = at(g)
    seen, todo = {start: None}, [start]
    while todo:
        s = todo.pop(0)
        for k, d in Z.STEP.items():
            q = (s[0] + d[0], s[1] + d[1])
            if q == p:
                keys = [k]
                while seen[s]:
                    s, kk = seen[s]
                    keys.append(kk)
                keys = keys[::-1]
                for kk in keys[:-1]:
                    before = at(g)
                    for _ in range(4):
                        g.e.press(KEY[kk], hold=10, after=26)
                        if g.in_battle():
                            g.run()
                        if at(g) != before:
                            break
                g.face(KEY[keys[-1]])
                return
            if q not in seen and q not in solid and MZ.kind(q, tide) == 'dry':
                seen[q] = (s, k)
                todo.append(q)
    raise AssertionError('no way on foot from %s to %s' % (start, p))


def reach_low0(g):
    reach(g, 'low', 4, 0)


def reach_low1(g):
    reach(g, 'low', 4, 1)


def reach_low2(g):
    reach(g, 'low', 4, 2)


def reach_low3(g):
    reach(g, 'low', 4, 3)


def reach_high0(g):
    reach(g, 'high', 10, 0)


def reach_high1(g):
    reach(g, 'high', 10, 1)


def reach_high2(g):
    reach(g, 'high', 10, 2)


def reach_high3(g):
    reach(g, 'high', 10, 3)


def tile(g, p):
    return g.tile(*p)


def tide(g):
    flat = next(p for p, c in MZ.cell.items() if c == 'M')
    race = next(p for p, c in MZ.cell.items() if c in Z.RACE)
    looks = {}
    for hour in (2, 3, 8, 9, 14, 15, 20, 21):
        go(g, hour)
        looks[hour] = tile(g, flat), tile(g, race)
    low, high = {looks[h] for h in (3, 8, 15, 20)}, {looks[h] for h in (2, 9, 14, 21)}
    log(len(low) == len(high) == 1 and low != high, 'low from 3 and 15, high from 9 and 21: %s %s' % (low, high))
    g.clock(Mn.WED, 4)
    g.wait(120)
    log(tile(g, flat) == looks[21][0], "the tide doesn't turn while the player's there")
    t = g.talk(MARSH, (11, 19))
    log('IN' in t, 'the board: %r' % t[-40:])
    g.walk(MARSH, Z.HOME)
    g.shot('landing')


GROVES = {'Spring': ('SLIGGOO', (11, 8), 'FLAG_ITEM_SPRING_GROVE_LEFTOVERS'), 'Wreck': ('DHELMISE', (10, 6), 'FLAG_ITEM_WRECK_GROVE_REAPER_CLOTH'),
          'Hollow': ('TREVENANT', (9, 5), 'FLAG_ITEM_HOLLOW_GROVE_SWAMPERTITE')}


def call(g):
    """speak to what's in front, and press on until its message has gone and it cries"""
    g.press('A', after=40)
    for _ in range(12):
        if g.in_battle() or not g.text():
            break
        g.press('A', after=40)


def grove(g, name):
    species, spot, item = GROVES[name]
    warps = P19.Map(MARSH).j['warp_events']
    k = 1 + list(GROVES).index(name)
    w = warps[k]
    g.go('MoongroveCity_Gym')
    g.clock(Mn.WED, 22)                                                   # high water, and night
    g.go(MARSH, k)
    g.walk(MARSH, (w['x'], w['y']))
    g.wait(24)                                                            # a step in mud is slow, and swallows a tap
    g.face('UP')
    g.shot('seam_' + name)
    for _ in range(10):
        g.press('A', after=40)
        if g.where()[2] != P19.GROUP_OF[MARSH]:
            break
    g.wait(120)
    full = 'MoongroveMarsh_%sGrove' % name
    log(g.where()[2] == P19.GROUP_OF[full], '%s: through the seam, at %s' % (name, at(g)))
    g.shot('grove_' + name)
    j = P19.Map(full).j['object_events']
    b = next(o for o in j if 'ITEM_BALL' in o['graphics_id'])
    g.talk(full, (b['x'], b['y']))
    g.through(14, 'B')
    log(g.has(item), '%s: %s' % (name, b['trainer_sight_or_berry_tree_id']))
    if name == 'Wreck':
        log('rope' in g.talk(full, (12, 6)), 'the wreck')
        g.through(8, 'B')
    g.walk(full, (spot[0], spot[1] + 1))
    log(1 in g.people(), '%s: %s is there' % (name, species))
    g.wait(24)                                                            # a step in mud is slow, and swallows a tap
    g.face('UP')
    call(g)
    ok = g.wait_battle(60)
    g.to_menu()
    g.shot('fight_' + name)
    sp = g.enemy_species()
    g.run()
    g.through(10, 'B')
    log(ok and 1 not in g.people(), '%s: battled species %d, ran, and it has gone' % (name, sp))
    # out by the south, to the boat
    h = P19.Map(full).h if hasattr(P19.Map(full), 'h') else 15
    g.walk(full, (9, 14))
    g.e.press('DOWN', hold=20, after=6)
    g.wait(130)
    x, y, mp = g.where()
    berth = MZ.berth(MZ.island() if name == 'Spring' else MZ.banks()[next(e for e in MZ.jobs if MZ.jobs[e] == 'grove%d' % k)])
    log(mp == P19.GROUP_OF[MARSH] and abs(x - w['x']) + abs(y - w['y']) <= 1 and boat(g) == berth, '%s: out again at %s, the boat at %s' % (name, (x, y), boat(g)))
    g.shot('out_' + name)
    near(g, 'high', berth)
    board(g)
    log(afloat(g), '%s: and into it' % name)
    # again, and caught
    g.go(full)
    g.walk(full, (spot[0], spot[1] + 1))
    log(1 in g.people(), '%s: back the next time' % name)
    g.wait(24)                                                            # a step in mud is slow, and swallows a tap
    g.face('UP')
    call(g)
    g.wait_battle(60)
    g.to_menu()
    Mn.catch(g)
    g.go('MoongroveCity_Gym')
    g.go(full)
    g.walk(full, (spot[0], spot[1] + 1))
    log(g.has('FLAG_CAUGHT_MARSH_' + species) and 1 not in g.people(), '%s: caught, and gone for good' % name)


def grove0(g):
    grove(g, 'Spring')


def grove1(g):
    grove(g, 'Wreck')


def grove2(g):
    grove(g, 'Hollow')


def trainer(g, only):
    Mn.P17.MOVE_TACKLE = 33                                                # not Surf: half of them soak it up
    face = {'UP': (0, -1), 'DOWN': (0, 1), 'LEFT': (-1, 0), 'RIGHT': (1, 0)}
    rows = [o for o in OBJ if 'ROWER' in o['graphics_id']]
    for i, (o, name) in enumerate(zip(rows, TRAINERS)):
        if i != only:
            continue
        beaten(g)
        g.setflag(0x500 + DEF(name), False)
        home(g, 10)
        d = face[o['movement_type'].split('_')[-1]]
        sight = [(o['x'] + d[0] * k, o['y'] + d[1] * k) for k in range(1, 5)]
        # up to the last square before the line of sight, then into it
        path, bank = route('high', ('boat', at(g)), lambda s, b: s[0] == 'boat' and s[1] in sight)
        here = ('boat', at(g))
        for t in path:
            for _ in range(3):
                p = stroke(g, 'high', here, t, bank)
                if p != here[1] or g.in_battle():
                    break
            here = t
        g.through(12, 'A')
        ok = g.wait_battle(60)
        g.to_menu()
        g.shot('fight_' + name)
        for _ in range(4):                                                 # each of its Pokémon; B at the offer to switch
            if not g.in_battle():
                break
            g.win()
            for _ in range(20):
                if not g.in_battle() or g.action_menu():
                    break
                g.press('B', after=30)
        g.wait(120)
        g.through(12, 'A')
        log(ok and g.flag(0x500 + DEF(name)) and afloat(g), '%s: saw the boat, battled, lost; still afloat at %s' % (name, at(g)))


def trainer0(g):
    trainer(g, 0)


def trainer1(g):
    trainer(g, 1)


def trainer2(g):
    trainer(g, 2)


def seam(g):
    city = 'MoongroveCity'
    g.go('MoongroveCity_Gym')
    g.clock(Mn.WED, 4)
    g.go(MARSH)
    g.walk(MARSH, (0, 20))
    g.shot('seam_marsh')
    g.e.press('LEFT', hold=30, after=30)
    log(g.where()[2] == P19.GROUP_OF[city], 'west into the city, at %s' % (at(g),))
    g.shot('seam_city')
    g.clock(Mn.WED, 10)
    for _ in range(6):
        g.e.press('RIGHT', hold=30, after=20)
        if g.where()[2] == P19.GROUP_OF[MARSH]:
            break
    log(g.where()[2] == P19.GROUP_OF[MARSH], 'and east again on foot, at %s' % (at(g),))
    flat = next(p for p, c in MZ.cell.items() if c == 'M')
    log(tile(g, flat) == SHOAL, 'the tide came in meanwhile')
    g.walk(MARSH, Z.HOME)
    g.face('RIGHT')
    board(g)
    log(afloat(g), 'and the boat is there')


def mud(g):
    beaten(g)
    home(g, 4)
    e = (0, 1)
    sq = MZ.banks()[e]
    row(g, 'low', lambda s, bank: s[0] == 'foot' and s[1] == bank[sq[0]], 'the mud')
    g.shot('mud')
    p = at(g)
    log(MZ.cell[p] in 'M' + ''.join(Z.RACE), 'on a mudflat at %s' % (p,))
    g.e.w8('sWildEncountersDisabled', 0)
    met = False
    for i in range(60):
        g.e.press(('UP', 'DOWN')[i % 2], hold=16, after=20)
        if g.in_battle():
            met = g.wait_battle(60)
            g.to_menu()
            g.shot('mud_wild')
            break
    log(met, 'something lives in it: species %d' % g.enemy_species())


def gym(g):
    """the Gym's own boat, now that the code's shared"""
    G = 'MoongroveCity_Gym'
    b = next(o for o in P19.Map(G).j['object_events'] if o.get('local_id') == 'LOCALID_MOONGROVE_GYM_BOAT')
    g.go(G)
    g.walk(G, (b['x'], b['y'] + 1))
    g.wait(24)                                                            # a step in mud is slow, and swallows a tap
    g.face('UP')
    board(g)
    log(afloat(g) and at(g) == (b['x'], b['y']), 'into the Gym boat at %s' % (at(g),))
    g.e.press('DOWN', hold=10, after=60)
    log(not afloat(g) and boat_at(g, b), 'and out, the boat left where it was')


def boat_at(g, b):
    return any(v[:2] == (b['x'], b['y']) for v in g.people().values())


def pockets(g):
    # a race at high tide pushes the boat back out; the last flat of a high pocket has open water after it
    for e in [e for e in MZ.jobs if MZ.jobs[e] in ('low', 'high')]:
        for tide_, hour in (('low', 4), ('high', 10)):
            ways = MZ.far.get((e, tide_))
            log((ways is None) == (MZ.jobs[e] != tide_), 'the solver on %s at %s tide: %s' % (e, tide_, ways))
    race = {p: Z.STEP[Z.FLOW[Z.RACE[c]]] for p, c in MZ.cell.items() if c in Z.RACE}
    go(g, 10)
    done = 0
    for p, d in race.items():
        q = (p[0] + d[0], p[1] + d[1])
        if MZ.kind(q, 'high') != 'wet' or done == 2:
            continue
        home(g, 10)
        if not row(g, 'high', lambda s, bank: s == ('boat', q), 'to the race'):
            return
        key = KEY[next(k for k, v in Z.STEP.items() if v == (-d[0], -d[1]))]
        g.e.press(key, hold=60, after=6)
        end = settle(g)
        log(end == q, 'into the race at %s with %s held: back at %s' % (p, key, end))
        g.shot('race')
        done += 1
        break


if __name__ == '__main__':
    g = Mn.Game(sys.argv[1])
    g.boot()
    g.e.w8('sWildEncountersDisabled', 1)
    g.on(*['FLAG_BADGE0%d_GET' % n for n in range(1, 9)])
    for part in sys.argv[2:]:
        globals()[part](g)
    g.e.close()
    bad = [w for ok, w in ES.RESULTS if not ok]
    print('%d of %d passed' % (len(ES.RESULTS) - len(bad), len(ES.RESULTS)))
    sys.exit(bool(bad))
