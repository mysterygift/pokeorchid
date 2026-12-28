"""Routes 311 to 314 played headless; loaded by play.py. walk311 (both halves, the towns and the Damp Path), sail312 / 313 / 314 (every section by
Surf and on foot, over the joins and back), sthings and sfight for each (every item, everybody's words, every Trainer)."""
from play import *
import play as PLAY, collections
GO = {(1, 0): 'RIGHT', (-1, 0): 'LEFT', (0, 1): 'DOWN', (0, -1): 'UP'}; AT = {'311W': 'Route311_West', '311E': 'Route311_East', '312': 'Route312', '313': 'Route313', '314': 'Route314'}
LAND0 = {'311W': (1, 18), '311E': (30, 14), '312': (20, 3), '313': (13, 16), '314': (26, 19)}
wet = lambda M, q: M.cell(*q)[1] == 1


def route(M, a, b, ppl=()):
    ins = lambda q: 0 <= q[0] < len(M.g[0]) and 0 <= q[1] < M.h_
    was = {a: None}; q = collections.deque([a])
    while q:
        c = q.popleft()
        if c == b: break
        for d in GO:
            n = (c[0] + d[0], c[1] + d[1])
            if n in was or not ins(n) or M.cell(*n)[0] or n in ppl: continue
            u, v = M.cell(*c)[1], M.cell(*n)[1]
            if not wet(M, c) and not wet(M, n) and 0 not in (u, v) and u != v: continue
            was[n] = c; q.append(n)
    if b not in was: return None
    p = [b]
    while was[p[-1]] is not None: p.append(was[p[-1]])
    return p[::-1]


def swim(g): return bool(g.e.r8(g.e.sym('gPlayerAvatar')) & 8)
def sail(g, M, goal):
    """by land and sea to goal, taking to the water with A and stepping off on the shore"""
    for _ in range(600):
        a = g.pos()[:2]
        if a == goal: return True
        if g.spotted(): continue
        p = route(M, a, goal, g.live_people() - {goal, a})
        if not p: g.e.frames(30); p = route(M, a, goal, g.live_people() - {goal, a})
        if not p: print('    no way from', a, 'to', goal); return False
        n = p[1]; d = GO[(n[0] - a[0], n[1] - a[1])]
        if wet(M, n) and not swim(g):
            g.face(d); g.press('A', after=60)
            for _ in range(20):
                if not g.busy(): break
                g.press('A', after=40)
            g.e.frames(60); g.idle()
        else: g.step(d)
    return False


def ready(g): badges(g, 8); g.party_moves(0, [MV['SURF']])
def calm(g, n):
    for tr in re.findall(r'(TRAINER_\w+_ROUTE_*%s)\s' % {'311W': '311_WEST', '311E': '311_EAST'}.get(n, n), open(WT + '/include/constants/opponents.h').read()): const('opponents.h', [tr]); g.setflag(GP.TRAINER_FLAGS + C[tr])
def push(g, d, to):
    for _ in range(5):
        if g.at(to): break
        g.step(d); g.e.frames(60); g.idle()
def over(g, d, to, n):
    push(g, d, to); log(g.at(to), '  on to %s, at %s' % (to, g.pos()[:2])); shot(g, 's%s_over_%s' % (n, to)); return g.at(to)
BACK = {'UP': 'DOWN', 'DOWN': 'UP', 'LEFT': 'RIGHT', 'RIGHT': 'LEFT'}


def legs(n, start, stops):
    """stops: squares, or (direction, map) to go over a join and back"""
    def t(g):
        ready(g); calm(g, n); N = AT[n]; M = mk(N); g.warp_at(N, start); g.rest()
        for i, s in enumerate(stops):
            if isinstance(s[0], str):
                if over(g, *s, n): push(g, BACK[s[0]], N); log(g.at(N), '  and back')
                continue
            ok = sail(g, M, s); log(ok, '%s: to %s' % (N, s)); shot(g, 's%s_%d' % (n, i))
            if not ok: break
    return t


def t_walk311(g):
    ready(g); calm(g, '311W'); calm(g, '311E'); W, E = mk(AT['311W']), mk(AT['311E'])
    g.warp_at('WavebreakTown', (30, 18)); g.rest(); log(sail(g, mk('WavebreakTown'), (35, 18)), "along Wavebreak's road"); shot(g, 's311_town'); over(g, 'RIGHT', AT['311W'], '311W')
    for i, q in enumerate(((7, 25), (30, 11), (29, 3), (31, 27), (55, 27), (56, 11))): log(sail(g, W, q), 'west: to %s' % (q,)); shot(g, 's311w_%d' % i)
    if g.cross('UP', 'DampPath', 'into the Damp Path'): g.cross('DOWN', AT['311W'], 'and out'); log(g.pos()[:2] == (56, 11), 'in front of the cave: %s' % (g.pos()[:2],))
    g.warp_at(AT['311E'], (4, 9)); g.rest()
    for i, q in enumerate(((10, 25), (17, 10), (30, 25), (39, 21), (43, 4), (57, 15))): log(sail(g, E, q), 'east: to %s' % (q,)); shot(g, 's311e_%d' % i)
    if g.cross('RIGHT', 'TelokTown_Route311_East_Gateway', "Telok's gatehouse"): g.cross('LEFT', AT['311E'], 'and out')
    log(sail(g, E, (4, 9)), 'back to the cave'); g.cross('UP', 'DampPath', 'and in')


t_sail312 = legs('312', (20, 3), [(20, 1), ('UP', 'WavebreakTown'), (3, 3), ('LEFT', 'Route312_Anchorage'), (24, 14), (13, 19), (15, 45), (20, 71), (36, 122), (28, 130), (24, 136), ('DOWN', 'Route313')])
t_sail313 = legs('313', (13, 16), [(20, 3), ('UP', 'Route312'), (50, 16), (60, 29), (54, 40), (66, 41), (92, 50), (103, 10), (116, 12), ('RIGHT', 'Route314')])
t_sail314 = legs('314', (26, 19), [(3, 14), ('LEFT', 'Route313'), (34, 11), (78, 16), (107, 10), (148, 16), (173, 12), (196, 14), ('RIGHT', 'InkaSeawall')])


def beside(M, o, ppl):
    for (dx, dy), d in GP.DIRS.items():
        n = (o[0] - dx, o[1] - dy)
        if 0 <= n[0] < len(M.g[0]) and 0 <= n[1] < M.h_ and not M.cell(*n)[0] and n not in ppl and route(M, M.home, n, ppl): yield n, d


def sthings(n):
    def t(g):
        ready(g); calm(g, n); N = AT[n]; M = mk(N); M.home = LAND0[n]; ob = M.j['object_events']; ppl = {(o['x'], o['y']) for o in ob}
        for o in ob:
            q = (o['x'], o['y']); ball = 'ITEM_BALL' in o['graphics_id']; sides = sorted(beside(M, q, ppl), key=lambda k: wet(M, k[0]))
            if not sides: log(False, 'no way to stand by %s' % (q,)); continue
            m, d = sides[0]
            if not wet(M, m): g.warp_at(N, m); g.rest()
            else:
                g.warp_at(N, min(((x, y) for y in range(M.h_) for x in range(len(M.g[0])) if not M.cell(x, y)[0] and M.cell(x, y)[1] == 3 and (x, y) not in ppl and route(M, M.home, (x, y), ppl)), key=lambda c: abs(c[0] - m[0]) + abs(c[1] - m[1]))); g.rest(); sail(g, M, m)
            for _ in range(40):                                       # some of them walk about
                here = [(x[1], x[2]) for x in g.objects()]; p = g.pos()[:2]; D = {(p[0] + a, p[1] + b): k for (a, b), k in GP.DIRS.items()}; hit = [c for c in here if c in D]
                if q in hit or (hit and 'WANDER' in o['movement_type']) or (hit and 'WALK' in o['movement_type']): d = D[q if q in hit else hit[0]]; break
                g.e.frames(12)
            g.face(d); said = g.talk(); g.idle(); k = o['script'].split('_')[-1]
            log(g.flag(GP.measure([o['flag']])[0]) if ball else len(said) > 10, '%s %s: %s' % (o['trainer_sight_or_berry_tree_id'] if ball else k, q, said[:90]))
        if n == '312': log(g.flag(GP.measure(['FLAG_RECEIVED_MYSTIC_WATER_ROUTE_312'])[0]), "the quiet swimmer's gift is taken once")
        for b in M.j['bg_events']: g.warp_at(N, (b['x'], b['y'] + 1)); g.rest(); g.face('UP'); said = g.talk(); log(len(said) > 8, 'sign: %s' % said[:60])
    return t


def sfight(n):
    def t(g):
        ready(g); N = AT[n]; M = mk(N); src = open(WT + '/data/maps/%s/scripts.pory' % N).read()
        for o in M.j['object_events']:
            if o['trainer_type'] != 'TRAINER_TYPE_NORMAL': continue
            tr = re.search(r'script %s \{\s+trainerbattle_single\((TRAINER_\w+)' % o['script'], src).group(1); const('opponents.h', [tr]); g.setflag(GP.TRAINER_FLAGS + C[tr], False)
            d = {'UP': (0, -1), 'DOWN': (0, 1), 'LEFT': (-1, 0), 'RIGHT': (1, 0)}[o['movement_type'].split('_')[-1]]; f = (o['x'] + 2 * d[0], o['y'] + 2 * d[1]); g.warp_at(N, LAND0[n]); g.rest()
            for _ in range(500):
                if C[tr] in g.beaten() or g.pos()[:2] == f: break
                sail(g, M, f)
            for _ in range(12):
                if C[tr] in g.beaten(): break
                if not g.spotted(): g.e.frames(20)
            log(C[tr] in g.beaten(), '%s: fought and beaten' % tr)
    return t
for n in AT: globals()['t_sthings' + n], globals()['t_sfight' + n] = sthings(n), sfight(n)


def rescues(n):
    """a save on what is now rock or a tree goes back to the road; one from the old map on open ground or water stays, freshly drawn; a new save is left alone"""
    def t(g):
        import play_batok as PB
        ready(g); calm(g, n); N = AT[n]; M = mk(N); W = len(M.g[0]); road = {'311W': (2, 18), '311E': (55, 14), '312': (20, 4), '313': (13, 17), '314': (26, 20)}[n]; ppl = {(o['x'], o['y']) for o in M.j['object_events']}
        cells = [(x, y) for y in range(10, M.h_ - 10) for x in range(10, W - 10)]; solid = next(c for c in cells if M.cell(*c)[0] and M.cell(c[0] + 1, c[1])[0])
        spots = [('solid', solid, road, False), ('new save', LAND0[n], LAND0[n], False), ('old map, open ground', LAND0[n], LAND0[n], True)]
        if n[:2] == '31' and n in ('312', '313', '314'):
            sea = next(c for c in cells if c[0] > 20 and all(wet(M, (c[0] + a, c[1] + b)) and not M.cell(c[0] + a, c[1] + b)[0] and (c[0] + a, c[1] + b) not in ppl for a in range(-2, 3) for b in range(-2, 3)))
            spots += [('new save at sea', sea, sea, False), ('old map, at sea', sea, sea, True)]
        for what, q, want, old in spots:
            g.warp_at(N, q); g.rest(); g.e.frames(30)
            if old:                                                    # as if the ground round them had been something else
                b = g.e.sym('sBackupMapData'); w = W + 15
                for y in range(q[1], q[1] + 14):
                    for x in range(q[0], q[0] + 15): g.e.write(b + 2 * (w * y + x), struct.pack('<H', 0x3001))
            ok = PB.save(g); PB.reload(g); p = g.pos()[:2]; log(ok and g.at(N) and p == want, '%s, %s: saved at %s, continues at %s' % (N, what, q, p))
            log(swim(g) == wet(M, p), '   %s' % ('on the water' if swim(g) else 'on foot')); shot(g, 'rescue%s_%s' % (n, what.replace(' ', '_').replace(',', '')))
    return t
for n in AT: globals()['t_rescue' + n] = rescues(n)
