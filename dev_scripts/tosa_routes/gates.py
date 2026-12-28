"""Walks the whole of Tosa with each number of Badges and prints what is newly reached, that the next Gym is among it, and that no step-on line can be walked round.
It treats a shut guard as a wall both ways; that nobody is stopped coming back is played in the emulator (play.py: gatedoors, gateroads, tunnel, tunneldoors)."""
from reach import *
def P(m, f=lambda o: True): return {(m, o['x'], o['y']) for o in M[m]['object_events'] if f(o)}
def C(m, k): return {(m, c['x'], c['y']) for c in M[m].get('coord_events') or [] if c.get('script', '').endswith(k)} | P(m, lambda o: o['script'].endswith('GatePerson'))
one = lambda m: P(m, lambda o: o['script'].endswith('GatePerson'))
GATES = [  # name, squares, the flags that open it
    ('Timah gatehouse', one('MAP_TIMAH_CITY_ROUTE302_GATEWAY'), 1), ("Faber's tunnel", one('MAP_FABER_TOWN'), 2),
    ('Reserve permit', P('MAP_TIMAH_CITY_NORTH_TOSA_RESERVE_GATEWAY') | {('MAP_SOUTH_TOSA_RESERVE2', 88, y) for y in range(18, 24)}, 3),
    ('Kantu sages', P('MAP_ROUTE303', lambda o: 'SAGES' in o['flag']), 4), ('Senoko road', C('MAP_EAST_TOSA_RESERVE3', '_Gate'), 4), ('Route 305', C('MAP_ROUTE305', '_Gate'), 4),
    ('Juran road', C('MAP_ROUTE310', '_Gate'), 5), ('Rock Pokemon', P('MAP_MT_BATOK_TUNNEL', lambda o: o['script'].endswith('RockPokemon')), 5), ('Changu Gym', one('MAP_CHANGU_CITY'), 6),
    ("Challenger's Trail", {('MAP_CHALLENGER_GATE', c['x'], c['y']) for c in M['MAP_CHALLENGER_GATE']['coord_events']}, 8)]
CLEAR = {o['script'] for o in M['MAP_INKA_CITY']['object_events'] if (o['x'], o['y']) == (31, 14)}                            # Matt's ship, beaten between the seventh and the eighth
GYM = ['TIMAH', 'FABER_TOWN', 'BURA', 'MOONGROVE', 'SENOKO', 'CORRAL', 'CHANGU', 'INKA']
STN = {m: next(((w['x'], w['y']) for w in M[m]['warp_events']), None) for m in M if m.endswith('_STATION_PLATFORM')}
IN = {(m, x, y, 0) for m, (x, y) in STN.items()}
if __name__ == '__main__':
    for m in M:                                                                                                 # a line of step-on squares must run from wall to wall
        L = {(x, y) for _, x, y in C(m, '_Gate')}; W, H, g = grid(m) if L else (0, 0, [])
        if not L: continue
        across = len({x for x, _ in L}) == 1; e = [(x, y) for x, y in ([(min(L)[0], min(L)[1] - 1), (max(L)[0], max(L)[1] + 1)] if across else [(min(L)[0] - 1, min(L)[1]), (max(L)[0] + 1, max(L)[1])])]
        if len(L) > 1: print('%s the line on %s has no way round its ends %s' % ('PASS' if all(not (0 <= x < W and 0 <= y < H) or g[y * W + x][0] for x, y in e) else 'FAIL', m[4:], e))
    old = set(); start = ('MAP_TIMAH_CITY', 20, 20, 0); every = None
    for b in range(9):
        shut = set().union(*(s for _, s, n in GATES if n > b)); st = [start] + ([('MAP_INKA_CITY', *next((w['x'], w['y'] + 1) for w in M['MAP_INKA_CITY']['warp_events'] if 'STATION' in w['dest_map']), 0), ('MAP_CORRAL_CITY', *next((w['x'], w['y'] + 1) for w in M['MAP_CORRAL_CITY']['warp_events'] if 'STATION' in w['dest_map']), 0)] if b >= 5 else [])
        r, _ = flood(st, RESET, surf=b >= 5, shut=shut, clear=CLEAR if b >= 7 else ()); now = {m[4:] for m, *_ in r}; new = sorted(m for m in now - old if M['MAP_' + m]['map_type'] in ('MAP_TYPE_TOWN', 'MAP_TYPE_CITY', 'MAP_TYPE_ROUTE', 'MAP_TYPE_OCEAN_ROUTE'))
        g = [i + 1 for i, k in enumerate(GYM) if any(m.startswith(k) and m.endswith('_GYM') for m in now)]; print('%d Badges: Gyms open %s; new: %s' % (b, g, ', '.join(new)))
        nxt = b + 1; ok = nxt > 8 or nxt in g; print('   %s the next Gym (%s)%s' % ('PASS' if ok else 'FAIL', nxt if nxt < 9 else '-', '' if not [i for i in g if i > nxt] else '; ahead: %s' % [i for i in g if i > nxt])); old |= now
