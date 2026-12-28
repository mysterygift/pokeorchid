"""The six routes played headless. KH_RUNNER=<runner> KH_PORT=<port> <venv python> dev_scripts/tosa_routes/play.py <dir>/f test ...
Tests: walk302 walk305 walk306 walk308 walk309 walk310 (every way through on foot, over the joins and back), fight302... (every Trainer), things302... (every item, everybody's words)"""
import sys, os
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'kantu_haru'))
import play_four as P4
from play_four import *
import play as PL
PL.OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'shots') + '/'; os.makedirs(PL.OUT, exist_ok=True)
START = {'302': (8, 14), '305': (9, 16), '306': (12, 1), '308': (52, 1), '309': (1, 20), '310': (20, 1)}
# route: legs, each from a square to squares walked to in turn, then a step over the join and the map it leads to
LEGS = {'302': [((8, 14), [(34, 10), (59, 29)], 'DOWN', 'Route316')],
        '305': [((9, 16), [(50, 10), (70, 37), (96, 63)], 'DOWN', 'ChallengerGate'), ((96, 62), [(103, 30), (44, 58), (5, 16)], None, None)],
        '306': [((12, 1), [(26, 13), (22, 45)], 'DOWN', 'ChanguAirport'), ((22, 44), [(5, 28), (11, 0)], 'UP', 'ChanguCity')],
        '308': [((52, 1), [(26, 14), (0, 50)], 'LEFT', 'ChanguCity'), ((1, 50), [(69, 50)], 'RIGHT', 'Route309'), ((68, 50), [(17, 92), (52, 99)], 'DOWN', 'IndustrialPark'), ((52, 98), [(55, 68), (52, 0)], 'UP', 'PinestampTown')],
        '309': [((1, 20), [(52, 18), (119, 20)], 'RIGHT', 'BuraCity'), ((118, 20), [(69, 10), (0, 20)], 'LEFT', 'Route308')],
        '310': [((20, 1), [(10, 24), (20, 119)], 'DOWN', 'JuranCity'), ((20, 118), [(12, 82), (8, 55), (20, 0)], 'UP', 'EastTosaReserve2')]}


def walks(n):
    def t(g):
        badges(g, 8)                                                        # or the story's guards turn it back
        for tr in re.findall(r'(TRAINER_\w+_ROUTE_*%s)\s' % n, open(WT + '/include/constants/opponents.h').read()): const('opponents.h', [tr]); g.setflag(GP.TRAINER_FLAGS + C[tr])
        N = 'Route' + n; M = mk(N)
        for i, (start, stops, d, to) in enumerate(LEGS[n]):
            g.warp_at(N, start); g.rest()
            for j, s in enumerate(stops):
                ok = g.walk(M, s); log(ok, '%s: %s to %s' % (N, start, s))
                if not ok: shot(g, 'r%s_%d_%d_stuck' % (n, i, j)); break
                shot(g, 'r%s_%d_%d' % (n, i, j)); start = s
            if to:
                g.step(d); g.e.frames(60); g.idle(); log(g.at(to), '  on to %s, at %s' % (to, g.pos()[:2])); shot(g, 'r%s_%d_over' % (n, i))
                back = {'UP': 'DOWN', 'DOWN': 'UP', 'LEFT': 'RIGHT', 'RIGHT': 'LEFT'}[d]; g.step(back); g.e.frames(60); g.idle(); log(g.at(N), '  and back')
        if n == '302':
            g.warp_at(N, (7, 15)); g.rest(); g.cross('LEFT', 'TimahCity_Route302_Gateway', 'into the gatehouse'); g.warp_at(N, (80, 15)); g.rest(); g.cross('UP', 'MtBatok_1F', "into Mt. Batok"); g.cross('DOWN', N, 'and out')
        if n == '305':
            g.warp_at(N, (2, 16)); g.rest(); g.walk(M, (0, 16)); g.cross('LEFT', 'GalangalForest', 'into the forest'); g.cross('RIGHT', N, 'and out')
    return t
def fights(n): return lambda g: (badges(g, 8), trainers(g, 'Route' + n, START[n]))
def things(n): return lambda g: (badges(g, 8), items(g, 'Route' + n, START[n]), talkers(g, 'Route' + n))
for n in START: globals()['t_walk' + n], globals()['t_fight' + n], globals()['t_things' + n] = walks(n), fights(n), things(n)


# ---- Damp Path ----
RAILWAY = int(re.search(r'#define VAR_RAILWAY_TUNNELS_STATE\s+(0x\w+)', open(WT + '/include/constants/vars.h').read()).group(1), 16)
def damp_trainers(): return dict(re.findall(r'#define (TRAINER_\w+_DAMP_PATH)\s+(\d+)', open(WT + '/include/constants/opponents.h').read()))
def damp_reset(g, state=3, beaten=()):
    g.var(RAILWAY, state)
    for t, n in damp_trainers().items(): g.setflag(GP.TRAINER_FLAGS + int(n), any(b in t for b in beaten))
def gang(g): return sum(1 for o in g.objects() if (o[1], o[2]) in ((11, 42), (13, 37), (31, 28), (37, 42), (15, 21), (50, 20), (55, 42), (30, 18)))
def money(g): return struct.unpack('<I', g.e.read(g.sb1() + 0x490, 4))[0] ^ struct.unpack('<I', g.e.read(g.sb2() + 0xAC, 4))[0] if hasattr(g, 'sb2') else None
def t_dampwalk(g):
    M = mk('DampPath'); damp_reset(g, 2); g.warp_at('DampPath', (11, 43)); g.rest(); log(gang(g) == 0, "before Torrent's raid there's no gang"); shot(g, 'damp_quiet')
    log(g.walk(M, (55, 43)), 'west to east'); shot(g, 'damp_east'); g.cross('DOWN', 'Route311_East', 'out onto Route 311 East'); g.cross('UP', 'DampPath', 'and back in'); log(g.walk(M, (11, 43)), 'east to west'); g.cross('DOWN', 'Route311_West', 'out onto Route 311 West')
def t_damptoll(g):
    names = damp_trainers()
    for end, x, who in (('west', 12, 'KUMAR'), ('east', 56, 'HAFIZ')):
        damp_reset(g); g.warp_at('DampPath', (x, 43)); g.rest(); g.e.frames(30); log(gang(g) >= 1, 'the %s toll man is there' % end); g.step('UP'); g.e.frames(30); shot(g, 'damp_toll_' + end); t = g.answer('paying', 'A'); g.idle(); g.e.frames(30)
        log(g.pos()[1] <= 42 and int(names['TRAINER_%s_DAMP_PATH' % who]) not in g.beaten(), 'paid at the %s end: %s' % (end, str(t)[-120:])); g.step('UP'); log(g.pos()[1] < 42, '  and through, at %s' % (g.pos()[:2],))
        damp_reset(g); g.warp_at('DampPath', (x, 43)); g.rest(); g.e.frames(30); g.step('UP'); g.e.frames(30)
        for _ in range(9):                                                                 # B turns the pages, then says no
            if g.inbattle(): break
            g.press('B', after=50)
        shot(g, 'damp_no_' + end)
        for _ in range(12):
            if int(names['TRAINER_%s_DAMP_PATH' % who]) in g.beaten(): break
            if not g.spotted(): g.press('A', after=30)
        g.idle(); log(int(names['TRAINER_%s_DAMP_PATH' % who]) in g.beaten(), 'refused at the %s end: battled him and won' % end); g.warp_at('DampPath', (x, 43)); g.step('UP'); g.e.frames(20); log(not g.busy(), '  no toll after that')
def t_dampgang(g): damp_reset(g, beaten=('KUMAR', 'HAFIZ')); trainers(g, 'DampPath', (11, 41), ['JAMAL', 'DESMOND', 'BIG_TAN', 'MARCUS', 'RICKY'])
def t_dampzul(g):
    damp_reset(g, beaten=('KUMAR', 'HAFIZ')); M = mk('DampPath'); o = next(o for o in M.j['object_events'] if o['script'].endswith('_Zul')); z = (o['x'], o['y'])
    n, k = next(((z[0] - a, z[1] - b), k) for (a, b), k in GP.DIRS.items() if not M.cell(z[0] - a, z[1] - b)[0]); g.warp_at('DampPath', (11, 41)); g.rest(); log(g.walk(M, n), 'up to Zul at %s' % (n,)); g.face(k); g.press('A', after=30)
    for _ in range(14):
        if int(damp_trainers()['TRAINER_ZUL_DAMP_PATH']) in g.beaten(): break
        if not g.spotted(): g.press('A', after=30)
    for _ in range(14):
        if not g.busy(): break
        g.press('A', after=40)
    g.idle(); log(all(int(n) in g.beaten() for n in damp_trainers().values()), 'beating Zul sends all eight straight'); shot(g, 'damp_zul')
    items(g, 'DampPath', (12, 40)); talkers(g, 'DampPath')


# ---- the Reserve's shut woods and Hidden Grottos ----
MV = {'CUT': 15, 'ROCK_SMASH': 249, 'STRENGTH': 70, 'SURF': 57}
WOODS = {'cut': ('SouthTosaReserve2', (56, 16), 'UP', (82, 7), 'CUT', 0, (60, 21)), 'smash': ('NorthTosaReserve', (24, 64), 'RIGHT', (30, 87), 'ROCK_SMASH', 2, (20, 60)),
         'strength': ('SouthTosaReserve3', (34, 54), 'RIGHT', (52, 73), 'STRENGTH', 3, (11, 60)), 'cuteast': ('EastTosaReserve', (62, 28), 'UP', (64, 8), 'CUT', 0, (50, 30)), 'surf': ('EastTosaReserve3', (81, 19), 'DOWN', (35, 39), 'SURF', 4, (60, 13))}
def woods(k):
    def t(g):
        N, at, d, far, mv, badge, road = WOODS[k]; M = mk(N); g.var(int(re.search(r'#define VAR_NORTH_TOSA_RESERVE_STATE\s+(0x\w+)', open(WT + '/include/constants/vars.h').read()).group(1), 16), 1)
        g.party_moves(0, [MV[mv]]); g.setflag(GP.BADGES[badge], False); g.warp_at(N, road); g.rest(); log(g.walk(M, at), '%s: up to the way in at %s' % (N, at)); shot(g, 'wood_%s_shut' % k)
        gate = {(o['x'], o['y']) for o in M.j['object_events'] if any(w in o['graphics_id'] for w in ('CUTTABLE', 'BREAKABLE', 'BOULDER'))}; dd = {'UP': (0, -1), 'DOWN': (0, 1), 'RIGHT': (1, 0)}[d]
        log(M.path(at, (far[0], far[1] + 1), gate) is None, '  shut without %s' % mv); g.face(d); said = g.talk(); g.idle(); g.step(d); log(g.pos()[:2] == at, '  no Badge, no way in: %s' % said[:90])
        g.setflag(GP.BADGES[badge]); g.face(d); g.press('A', after=60)
        for _ in range(14):
            if not g.busy(): break
            g.press('A', after=60)
        g.idle(); shot(g, 'wood_%s_open' % k)
        if mv == 'SURF':
            log(bool(g.e.r8('gPlayerAvatar') & 8), '  out on the pond')
            for _ in range(20):
                if not g.e.r8('gPlayerAvatar') & 8: break
                g.step('DOWN')
                if g.inbattle(): g.spotted()
            g.idle(); g.e.frames(30); log(not g.e.r8('gPlayerAvatar') & 8, '  ashore on the far side at %s' % (g.pos()[:2],))
        elif mv == 'STRENGTH':
            for _ in range(6): g.step(d); g.e.frames(30)
            log(g.pos()[0] > at[0] + 1, '  pushed the boulder in, at %s' % (g.pos()[:2],))
        else: g.step(d); g.step(d); log(g.pos()[:2] != at, '  through at %s' % (g.pos()[:2],))
        n = next((far[0] + a, far[1] + b) for a, b in ((0, 1), (0, -1), (1, 0), (-1, 0)) if not M.cell(far[0] + a, far[1] + b)[0]); log(g.walk(M, n), '  to the far end, %s' % (n,)); shot(g, 'wood_%s_far' % k)
        fl = GP.measure([next(o['flag'] for o in M.j['object_events'] if (o['x'], o['y']) == far)])[0]; g.setflag(fl, False); g.face({(0, 1): 'UP', (0, -1): 'DOWN', (1, 0): 'LEFT', (-1, 0): 'RIGHT'}[n[0] - far[0], n[1] - far[1]]); said = g.talk(); log(g.flag(fl), '  ' + said[:80])
        if mv != 'SURF': log(g.walk(M, (at[0] + 0, at[1])), '  and out again')
    return t
for k in WOODS: globals()['t_wood' + k] = woods(k)


def t_grottos(g, only=None):
    rows = re.findall(r'\{MAP_(\w+_TOSA_RESERVE\d?), (\d+), (\d+), \d+, \d+, \w+, (\d+), (\d+), 0, NULL, (SPECIES_\w+), (\d+), (FLAG_\w+)\}', open(WT + '/src/hidden_grotto.c').read()); log(len(rows) == 6, 'six rows')
    ids = {json.load(open(WT + '/data/maps/%s/map.json' % n))['id'][4:]: n for n in ('SouthTosaReserve2', 'NorthTosaReserve', 'SouthTosaReserve3', 'EastTosaReserve', 'EastTosaReserve2', 'EastTosaReserve3')}
    AB, OUTC, SP = GP.measure(['offsetof(struct BattlePokemon, ability)', 'B_OUTCOME_CAUGHT', 'offsetof(struct BattlePokemon, level)'])
    for i, (m, x, y, dx, dy, sp, lv, fl) in enumerate(rows):
        if only is not None and i != only: continue
        N = ids[m]; F = N + '_Grotto'; x, y = int(x), int(y); spn, flag, *ha = GP.measure([sp, fl]); g.setflag(flag, False)
        def go(k=0):
            g.warp_at(N, (x + k, y + 1)); g.rest(); g.e.frames(20); g.face('UP'); g.press('A', after=60); q = g.text()
            for _ in range(6):
                if g.pos()[2:] == GP.G2.WHERE[F]: break
                g.press('A', after=80)
            g.e.frames(60); g.idle(); return q
        q = go(); log(g.pos()[2:] == GP.G2.WHERE[F], '%s: "%s" and through, at %s' % (N, q[:50], g.pos()[:2])); shot(g, 'grotto_%s' % N)
        M = mk(F); log(g.walk(M, (12, 10)), '  up to the %s' % sp[8:]); g.face('UP'); g.press('A', after=120)
        for _ in range(40):
            if g.inbattle(): break
            g.e.frames(20)
        g.e.frames(240); b = g.e.sym('gBattleMons') + GP.BMON; ab = struct.unpack('<H', g.e.read(b + AB, 2))[0]; lvl = g.e.r8(b + SP); shot(g, 'grotto_%s_battle' % sp[8:].lower())
        log(g.lead() == spn and lvl == int(lv), '  species %d, Lv %d, ability %d' % (g.lead(), lvl, ab)); log(ab == HA[sp[8:]], '  that is its Hidden Ability')
        for _ in range(60):
            if g.on('CB2_Overworld'): break
            g.prop_up(); g.press('B', after=20); g.e.write(g.e.sym('gActionSelectionCursor'), bytes([3])); g.press('A', after=20); g.e.frames(30)
        g.idle(); g.e.frames(60); g.idle(); log(len([o for o in g.objects() if o[1:] == (12, 9)]) == 0 and not g.flag(flag), '  ran: gone for now, not marked as caught')
        log(g.walk(M, (11, 20)), '  back down'); g.step('DOWN'); g.e.frames(150); g.idle(); log(g.pos() [2:] == GP.G2.WHERE[N] and g.pos()[:2] == (x, y + 1), '  out in front of the trees at %s' % (g.pos()[:2],))
        go(1); g.walk(M, (12, 11)); g.e.frames(20); log(any(o[1:] == (12, 9) for o in g.objects()), '  it is back on the next visit (through the other tree)')
        if i == 0:                                                                        # as if the ball had held
            g.walk(M, (12, 10)); g.face('UP'); g.press('A', after=120)
            for _ in range(40):
                if g.inbattle(): break
                g.e.frames(20)
            g.e.frames(240)
            for _ in range(200):
                if g.on('CB2_Overworld'): break
                g.press('B', after=2); g.e.write(g.e.sym('gActionSelectionCursor'), bytes([3])); g.press('A', after=2)
                for _ in range(20): g.e.frames(1); g.e.write(g.e.sym('gBattleOutcome'), bytes([OUTC])) if not g.inbattle() else None
            g.idle(); g.e.frames(60); g.idle(); log(g.flag(flag), '  caught: remembered')
        g.setflag(flag); go(); log(g.walk(M, (12, 9)), '  and its square can be walked on'); log(not any(o[1:] == (12, 9) for o in g.objects()), '  once caught, the glade is empty'); g.setflag(flag, False)
HA = dict(zip(('EEVEE', 'RIOLU', 'ABSOL', 'LARVITAR', 'HAWLUCHA', 'SLIGGOO'), GP.measure(['ABILITY_' + a for a in ('ANTICIPATION', 'PRANKSTER', 'JUSTIFIED', 'SAND_VEIL', 'MOLD_BREAKER', 'GOOEY')])))

for n in range(6): globals()['t_grotto%d' % n] = lambda g, n=n: t_grottos(g, n)

# ---- the tunnel and the story gates ----
def badges(g, n):
    for i, f in enumerate(GP.BADGES): g.setflag(f, i < n)
VIS = GP.measure(['FLAG_VISITED_MAUVILLE_CITY', 'FLAG_VISITED_LILYCOVE_CITY'])
def unvisit(g): [g.setflag(f, False) for f in VIS]
def t_tunnel(g):
    M = mk('MtBatok_Tunnel'); F = mk('FaberTown'); badges(g, 1); unvisit(g)
    g.warp_at('FaberTown', (50, 27)); g.rest(); log(any(o[1:] == (56, 26) for o in g.objects()), "one Badge: somebody stands at Faber's cave mouth"); shot(g, 'gate_faber')
    badges(g, 2); g.warp_at('FaberTown', (50, 27)); g.rest(); log(not any(o[1:] == (56, 26) for o in g.objects()), 'two Badges: gone'); log(g.walk(F, (56, 26)), 'up to the mouth'); g.cross('UP', 'MtBatok_Tunnel', 'into the tunnel'); shot(g, 'tunnel_west')
    for t in re.findall(r'TRAINER_\w+_BATOK_TUNNEL', open(WT + '/include/constants/opponents.h').read()): const('opponents.h', [t]); g.setflag(GP.TRAINER_FLAGS + C[t])
    log(g.walk(M, (13, 12)), '  up the steps'); shot(g, 'tunnel_rocks'); r = [o for o in g.objects() if o[1:] in ((12, 8), (13, 9), (14, 8))]; log(len(r) == 3, '  three rock Pokemon before the west doorway'); g.walk(M, (13, 10)); g.step('UP'); log(g.pos()[1] == 10, '  and nobody gets by')
    log(g.walk(M, (48, 26)), '  on to the far end'); shot(g, 'tunnel_east'); g.walk(M, (48, 27)); g.cross('DOWN', 'Route307', 'out on Route 307'); shot(g, 'tunnel_307'); g.cross('UP', 'MtBatok_Tunnel', 'and back in'); g.walk(M, (10, 27)); g.cross('DOWN', 'FaberTown', 'back to Faber Town')
    badges(g, 1); g.warp_at('MtBatok_Tunnel', (10, 26)); g.rest(); g.walk(M, (10, 27)); g.cross('DOWN', 'FaberTown', 'one Badge, coming home through the tunnel'); g.step('DOWN'); g.step('DOWN'); log(g.pos()[1] >= 27, '  nobody in the way, at %s' % (g.pos()[:2],))
def t_tunneldoors(g):
    M = mk('MtBatok_Tunnel'); badges(g, 5); unvisit(g)
    for x, n in ((13, 'MtBatok_East_2F'), (43, 'MtBatok_East_1F')):
        g.warp_at('MtBatok_Tunnel', (x, 10)); g.rest(); g.step('UP'); g.step('UP'); g.cross('UP', n, 'five Badges: into %s' % n); g.cross('DOWN', 'MtBatok_Tunnel', '  and out')
    badges(g, 3)
    for x, n, c in ((13, 'MtBatok_East_2F', (12, 45)), (43, 'MtBatok_East_1F', (44, 46))):
        g.warp_at(n, c); g.rest(); g.cross('DOWN', 'MtBatok_Tunnel', 'three Badges, an old save inside %s: out' % n); log(g.walk(M, (x, 14)), '  and not shut in, at %s' % (g.pos()[:2],))
def t_fighttunnel(g): badges(g, 5); trainers(g, 'MtBatok_Tunnel', (10, 26)); talkers(g, 'MtBatok_Tunnel')
def t_gatedoors(g):
    unvisit(g); badges(g, 0); g.warp_at('TimahCity_Route302_Gateway', (2, 5)); g.rest(); g.walk(mk('TimahCity_Route302_Gateway'), (10, 5)); shot(g, 'gate_timah'); g.step('RIGHT'); g.step('RIGHT'); log(g.at('TimahCity_Route302_Gateway') and g.pos()[0] == 10, 'no Badge: Route 302 is shut')
    badges(g, 1); g.warp_at('TimahCity_Route302_Gateway', (2, 5)); g.rest(); g.walk(mk('TimahCity_Route302_Gateway'), (11, 5)); g.cross('RIGHT', 'Route302', "Hana's Badge: open"); badges(g, 0); g.warp_at('Route302', (7, 15)); g.rest(); g.cross('LEFT', 'TimahCity_Route302_Gateway', 'and with none, back in from Route 302'); log(g.walk(mk('TimahCity_Route302_Gateway'), (2, 5)), '  and through')
    badges(g, 5); g.warp_at('ChanguCity', (15, 16)); g.rest(); g.step('UP'); g.step('UP'); g.step('UP'); shot(g, 'gate_changu'); log(g.at('ChanguCity') and g.pos()[1] == 15, "five Badges: Larry's diary is full")
    badges(g, 6); g.warp_at('ChanguCity', (15, 16)); g.rest(); g.step('UP'); g.step('UP'); g.cross('UP', 'ChanguCity_Gym', 'six: in to see Larry'); badges(g, 5); g.cross('DOWN', 'ChanguCity', 'and out again with five'); g.step('DOWN'); g.step('DOWN'); log(g.pos()[1] >= 14, '  nobody in the way')
def t_gateroads(g):
    for n, at, d, need, to in (('EastTosaReserve3', (95, 14), 'RIGHT', 4, 'SenokoCity'), ('Route310', (18, 0), 'DOWN', 5, None), ('Route305', (95, 63), 'UP', 4, None)):
        back = {'RIGHT': 'LEFT', 'DOWN': 'UP', 'UP': 'DOWN'}[d]; ax = 0 if d == 'RIGHT' else 1; s = -1 if d == 'UP' else 1
        for b in (need - 1, need):
            unvisit(g); badges(g, b); g.warp_at(n, at); g.rest()
            for _ in range(4):
                g.step(d); g.e.frames(20)
                for _ in range(12):
                    if not g.busy(): break
                    g.press('A', after=40)
                g.idle()
                if to and g.at(to): break
            shot(g, 'gate_%s_%d' % (n, b)); gone = (to and g.at(to)) or (g.pos()[ax] - at[ax]) * s >= 3; log(bool(gone) == (b == need), '%s with %d Badges: %s at %s' % (n, b, 'through' if gone else 'turned back', g.pos()[:2]))
        far = {'EastTosaReserve3': (99, 14), 'Route310': (18, 4), 'Route305': (95, 60)}[n]; unvisit(g); badges(g, need - 1); g.warp_at(n, far); g.rest()
        for _ in range(4): g.step(back)
        g.idle(); log(not g.busy() and (not g.at(n) or (g.pos()[ax] - far[ax]) * s <= -3), '  and coming back with %d, nobody stops you: %s' % (need - 1, g.pos()[:2]))
def t_surfaide(g): talkers(g, 'SenokoCity')

# Route 302's upper shelf is reached through Mt. Batok 1F, by Surf (t_shelf); here the TM and the hiker are tried from the shelf itself
def t_things302(g):
    n = len([o for o in mk('Route302').j['object_events'] if 'ITEM_BALL' in o['graphics_id'] and (o['x'], o['y']) != (85, 10)]); O = P4.GP.DIRS
    keep = P4.mk
    def mk_(name):
        M = keep(name); M.j = dict(M.j, object_events=[o for o in M.j['object_events'] if (o['x'], o['y']) not in ((85, 10), (81, 9))]); return M
    P4.mk = mk_
    try: items(g, 'Route302', START['302']); talkers(g, 'Route302')
    finally: P4.mk = keep
    for x, y, w in ((85, 10, 'TM'), (81, 9, 'hiker')):
        M = mk('Route302'); (dx, dy), d = next(((a, b), d) for (a, b), d in O.items() if not M.cell(x - a, y - b)[0]); g.warp_at('Route302', (x - dx, y - dy)); g.rest(); g.e.frames(20); g.face(d); said = g.talk(); log(bool(said), 'on the shelf, the %s: %s' % (w, said[:80])); g.idle()

def t_shelf(g):
    """Mt. Batok 1F's top-left chamber, over the upper lake, and out on Route 302's shelf; and back the same way"""
    A = 'MtBatok_1F'; M = mk(A); g.party_moves(0, [MV['SURF']])
    badges(g, 4); g.warp_at(A, (33, 11)); g.rest(); g.walk(M, (31, 11)); g.face('LEFT'); g.press('A', after=60); g.idle(); g.step('LEFT'); log(g.pos()[0] == 31, 'four Badges: the lake stops you, at %s' % (g.pos()[:2],)); badges(g, 8)
    g.warp_at(A, (33, 11)); g.rest(); log(g.walk(M, (31, 11)), 'to the upper lake'); g.face('LEFT'); g.press('A', after=60)
    for _ in range(20):
        if not g.busy(): break
        g.press('A', after=40)
    g.e.frames(60)
    for _ in range(14):
        if g.pos()[0] <= 20: break
        g.step('LEFT')
    log(g.pos()[0] <= 21, '  over it by Surf, at %s' % (g.pos()[:2],)); log(g.walk(M, (15, 13)), '  to the way out'); shot(g, 'shelf_in')
    g.step('DOWN'); g.cross('DOWN', 'Route302', '  out on the shelf'); shot(g, 'shelf_out'); N = mk('Route302')
    log(g.walk(N, (84, 10)), '  beside the TM'); g.face('RIGHT'); said = g.talk(); log('TM' in said and g.flag(GP.measure(['FLAG_ITEM_ROUTE302_TM_EARTHQUAKE'])[0]), '  %s' % said[:60]); g.idle()
    log(g.walk(N, (82, 9)), '  beside the hiker'); g.face('LEFT'); log(bool(g.talk()), '  who has something to say'); g.idle()
    log(g.walk(N, (84, 9)), '  back to the hole'); g.cross('UP', A, '  and in'); log(g.walk(M, (18, 11)), '  and not shut in, at %s' % (g.pos()[:2],))



TESTS = {k[2:]: v for k, v in globals().items() if k.startswith('t_')}
if __name__ == '__main__':
    sys.modules['play'] = sys.modules['__main__']; import play_sea; TESTS.update({k[2:]: v for k, v in vars(play_sea).items() if k.startswith('t_')})
    g = G4(sys.argv[1], int(os.environ['KH_PORT']))
    try:
        g.e.frames(400); g.e.press('START', after=120); g.e.press('SELECT', after=500); g.idle(); g.club_party()
        for t in sys.argv[2:]: print('==', t, flush=True); TESTS[t](g)
    finally: g.e.close()
    bad = [w for ok, w in GP.ES.RESULTS if not ok]; print('%d checks, %d failed' % (len(GP.ES.RESULTS), len(bad))); [print('  FAIL', w) for w in bad]
