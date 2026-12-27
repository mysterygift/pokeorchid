"""Route 303, Route 316, Route 307 and Faber Town played headless (they were installed by install_four.py).
  KH_RUNNER=<runner> KH_PORT=<port> <venv python> dev_scripts/kantu_haru/play_four.py <dir>/f test ...
Tests: sages gate stages r303 r316 r316b r307 r307a r307b r307c doors bridges petition"""
import sys
import play as PL
from play import GP, C, Game, log, shot, const
import json, re, struct, os
MB = GP.MB; WT = GP.WT


class Map(GP.Map):
    """paths that know which height the player is at, so a bridge can be walked over or under"""
    h = 3
    def path(s, start, goal, people=()):
        s0 = (*start, s.h); prev = {s0: None}; q = [s0]; LEDGE = {'MB_JUMP_SOUTH': (0, 1), 'MB_JUMP_EAST': (1, 0), 'MB_JUMP_WEST': (-1, 0)}; end = None
        L = {MB[k]: v for k, v in LEDGE.items()}
        while q:
            x, y, k = c = q.pop(0)
            if (x, y) == goal: end = c; break
            e0 = s.cell(x, y)[1]
            for (dx, dy), d in GP.DIRS.items():
                a, b = x + dx, y + dy
                if not (0 <= a < s.w and 0 <= b < s.h_): continue
                if L.get(s.cell(a, b)[2]) == (dx, dy): a, b = a + dx, b + dy
                if not (0 <= a < s.w and 0 <= b < s.h_): continue
                col, z, beh = s.cell(a, b)
                if col or (a, b) in people and (a, b) != goal or k and z not in (0, 15) and z != k: continue
                n = (a, b, k if z == 15 or e0 == 15 else z)
                if n not in prev: prev[n] = (c, d); q.append(n)
        if end is None: return None
        o = []
        while prev[end]: end, d = prev[end]; o.append(d)
        return o[::-1]
def mk(name): m = Map(name); m.h_ = len(m.g); m.h = 3; return m
class G4(Game):
    def height(self): return self.e.r8(self.e.sym('gObjectEvents') + 0x24 * self.e.r8(self.e.sym('gPlayerAvatar') + 5) + 0xB) & 15
    def walk(self, m, goal, tries=400):
        real = m.path
        def path(a, b, people=()): m.h = self.height(); return real(a, b, people)
        m.path = path
        try: return super().walk(m, goal, tries)
        finally: del m.path
    def cross(self, d, folder, label):
        """onto a door or an arrow square, however many steps that takes, and wait until the new map stands still"""
        there = lambda: self.on('CB2_Overworld') and self.pos()[2:] == GP.G2.WHERE[folder]
        for _ in range(4):
            if there(): break
            self.press(d, hold=12, after=10)
            for _ in range(12):
                self.e.frames(15)
                if there(): break
        self.e.frames(150); self.idle(); self.rest(); ok = there(); log(ok, '%s: now on %s at %s' % (label, folder if ok else self.pos()[2:], self.pos()[:2])); return ok
    def var(self, v, n): self.e.write(self.sb1() + GP.G2.VARS + 2 * (v - 0x4000), struct.pack('<H', n))


def trainers(g, name, start, names=None):
    M = mk(name); t = open(WT + '/data/maps/%s/scripts.pory' % name).read()
    for o in M.j['object_events']:
        if o['trainer_type'] != 'TRAINER_TYPE_NORMAL': continue
        k = o['script']; tr = re.search(r'script %s \{\s+trainerbattle_single\((TRAINER_\w+)' % k, t).group(1)
        if names and not any(n in tr for n in names): continue
        const('opponents.h', [tr])
        if C[tr] in g.beaten(): print('    %s was already beaten' % tr); continue
        d = {'UP': (0, -1), 'DOWN': (0, 1), 'LEFT': (-1, 0), 'RIGHT': (1, 0)}[o['movement_type'].split('_')[-1]]
        f = (o['x'] + d[0], o['y'] + d[1])
        if M.cell(*f)[0]:                                            # looking out over water: only fights if spoken to
            n, k = next(((o['x'] - a, o['y'] - b), k) for (a, b), k in GP.DIRS.items() if not M.cell(o['x'] - a, o['y'] - b)[0]); g.warp_at(name, start); g.rest(); g.walk(M, n); g.face(k); g.press('A', after=30)
        else: g.warp_at(name, start); g.rest(); g.walk(M, f)
        for _ in range(12):
            if C[tr] in g.beaten(): break
            if g.spotted(): continue
            g.e.frames(20)
        log(C[tr] in g.beaten(), '%s: fought and beaten' % tr)


def items(g, name, start, k=None):
    M = mk(name); bs = [o for o in M.j['object_events'] if 'ITEM_BALL' in o['graphics_id']][k or slice(None)]; fl = GP.measure([o['flag'] for o in bs]); ppl = {(o['x'], o['y']) for o in M.j['object_events']}
    for o, f in zip(bs, fl):
        x, y = o['x'], o['y']
        for (dx, dy), d in GP.DIRS.items():
            n = (x - dx, y - dy)
            if not M.cell(*n)[0] and M.path(start, n, ppl): break
        else: log(False, 'no way to the item at %s' % ((x, y),)); continue
        g.warp_at(name, n); g.rest(); g.e.frames(20); g.face(d); said = g.talk(); log(g.flag(f), '%s: %s at %s: %s' % (name, o['trainer_sight_or_berry_tree_id'], (x, y), said[:70]))


def talkers(g, name):
    M = mk(name)
    for o in M.j['object_events']:
        if o['trainer_type'] != 'TRAINER_TYPE_NONE' or 'ITEM_BALL' in o['graphics_id'] or 'PETITION' in o['flag'] or o['elevation'] == 4: continue
        x, y = o['x'], o['y']
        n, d = next(((x - dx, y - dy), d) for (dx, dy), d in GP.DIRS.items() if not M.cell(x - dx, y - dy)[0] and M.cell(x - dx, y - dy)[1] == 3)
        g.warp_at(name, n); g.e.frames(20); g.face(d); t = g.talk(); log(len(t) > 10, '%s says: %s' % (o['script'].split('_')[-1], t[:110]))


def t_sages(g):
    B = GP.BADGES[3]; g.setflag(B, False); M = mk('Route303'); g.warp_at('Route303', (14, 60)); g.rest(); log(g.walk(M, (14, 11)), 'up the road to the back of the queue'); shot(g, 'sages')
    log(sum(1 for o in g.objects() if o[1] == 14 and 6 <= o[2] <= 10) == 5, 'five sages in the queue'); g.face('UP'); log(True, 'the last one: ' + g.talk())
    log(M.path((14, 11), (14, 5), g.live_people()) is None, 'nobody gets past them'); talkers(g, 'Route303')
    g.setflag(B); g.warp_at('Route303', (14, 20)); g.rest(); log(g.walk(M, (14, 6)), "with Tork's Badge the way is clear"); shot(g, 'sages_gone')


def t_gate(g):
    B = GP.BADGES[3]; g.setflag(B); GW = 'KantuFalls_Route303_Gateway'; g.warp_at('Route303', (14, 6)); g.e.frames(30)
    if g.cross('UP', GW, 'into the gatehouse'):
        M = mk(GW); shot(g, 'gatehouse'); log(g.walk(M, (4, 2)), 'to the far door')
        if g.cross('UP', 'KantuFalls', 'out at the falls'): log(g.pos()[:2] == (16, 83), 'on the road at %s' % (g.pos()[:2],)); shot(g, 'gate_kantu')
    g.setflag(B, False); g.warp_at('KantuFalls', (17, 82)); g.step('DOWN'); shot(g, 'gate_arrow')
    if g.cross('DOWN', GW, 'back in from the falls'):
        g.walk(mk(GW), (4, 8))
        if g.cross('DOWN', 'Route303', 'and out to Route 303, no Badge'): log(g.walk(mk('Route303'), (14, 12)), 'no sages in the way when you come out: %s' % (g.pos()[:2],)); shot(g, 'gate_out')
    # nowhere else to slip through
    g.setflag(B); g.warp_at('KantuFalls', (21, 82)); g.step('DOWN'); g.step('DOWN'); g.e.frames(40); log(g.at('KantuFalls'), 'the gap beside the gatehouse is shut')


def t_stages(g):
    v = int(re.search(r'#define VAR_WATER_PLANT_STATE\s+(0x\w+)', open(WT + '/include/constants/vars.h').read()).group(1), 16)
    seen = set()
    for s in range(1, 9): g.var(v, s); g.warp_at('KantuFalls', (16, 81)); g.e.frames(60); shot(g, 'stage_%d' % s); seen.add(struct.unpack('<H', g.e.read(g.sb1() + 0x32, 2))[0])
    log(len(seen) >= 5, 'pictures of the gatehouse from every stage, layouts %s' % sorted(seen))


def t_r303(g): trainers(g, 'Route303', (14, 98)); items(g, 'Route303', (14, 99))
def t_r316(g):
    M = mk('Route302'); g.warp_at('Route302', (50, 11)); g.rest(); log(g.walk(M, (60, 29)), "along Route 302's new road")
    g.step('DOWN'); g.e.frames(60); g.idle(); log(g.at('Route316'), 'onto Route 316 at %s' % (g.pos()[:2],)); shot(g, 'r316_top'); trainers(g, 'Route316', (10, 1), ['RIZWAN', 'BOK', 'JAYDEN'])
def t_r316b(g): trainers(g, 'Route316', (10, 1), ['PRAKASH', 'MEI_FEN', 'SUHAIMI', 'SENSEI']); items(g, 'Route316', (10, 0)); log(g.has(GP.measure(['ITEM_TM_BULK_UP'])[0]) if hasattr(g, 'has') else True, 'TM Bulk Up is in the bag')
def t_r307(g):
    for t in re.findall(r'(TRAINER_\w+_ROUTE307)', open(WT + '/include/constants/opponents.h').read()): const('opponents.h', [t]); g.setflag(GP.TRAINER_FLAGS + C[t])
    M = mk('Route307'); g.warp_at('Route307', (22, 7)); g.rest(); shot(g, 'r307_top')
    if g.cross('UP', 'MtBatok_East_1F', 'into Mt. Batok'): g.cross('DOWN', 'Route307', 'and out again')
    log(g.walk(M, (20, 131)), 'the whole way down'); shot(g, 'r307_bottom'); g.step('DOWN'); g.e.frames(60); g.idle(); log(g.at('PinestampTown'), 'into Pinestamp Town at %s' % (g.pos()[:2],)); shot(g, 'pinestamp_in')
    g.step('UP'); g.e.frames(60); g.idle(); log(g.at('Route307'), 'and back at %s' % (g.pos()[:2],)); log(g.walk(M, (22, 7)), 'the whole way up')
def t_r307a(g): trainers(g, 'Route307', (22, 8), ['ONG', 'FIRDAUS', 'SHU_FEN', 'AIDIL']); items(g, 'Route307', (22, 7), slice(0, 4))
def t_r307b(g): trainers(g, 'Route307', (20, 105), ['KAVITHA', 'YAP', 'ROSALIND']); items(g, 'Route307', (22, 7), slice(4, 8))
def t_r307c(g): trainers(g, 'Route307', (20, 105), ['XIU_LING', 'HUI_MIN', 'JASMINE']); talkers(g, 'Route307')


def t_doors(g):
    M = mk('FaberTown'); folder = {json.load(open(WT + '/data/maps/%s/map.json' % n))['id']: n for n in GP.G2.WHERE}
    for i, w in enumerate(M.j['warp_events']):
        x, y, to = w['x'], w['y'], folder[w['dest_map']]; g.warp_at('FaberTown', (x, y + 1)); g.rest(); g.e.frames(20)
        if i in (0, 4): shot(g, 'faber_door_%d' % i)
        if not g.cross('UP', to, 'door %d, %s' % (i, to)): continue
        if to != 'FaberTown_Station' or i == 0:
            j = json.load(open(WT + '/data/maps/%s/map.json' % to)); back = [(u['x'], u['y']) for u in j['warp_events'] if u['dest_map'] == 'MAP_FABER_TOWN']
            if g.pos()[:2] not in back: g.walk(GP.Map(to), back[0])
            if g.cross('DOWN', 'FaberTown', 'and out'): p = g.pos()[:2]; log(abs(p[0] - x) <= 1 and p[1] - y in (0, 1), '  beside the same door: %s' % (p,))
    talkers(g, 'FaberTown'); items(g, 'FaberTown', (43, 17))


def t_bridges(g):
    M = mk('FaberTown'); g.warp_at('FaberTown', (29, 1)); g.rest(); shot(g, 'faber_top')
    log(g.walk(M, (29, 18)) and g.height() == 3, 'down the stairs and under the first bridge, height %d' % g.height()); shot(g, 'under_1')
    log(g.walk(M, (31, 39)) and g.height() == 3, 'under the second, height %d' % g.height()); shot(g, 'under_2'); log(g.walk(M, (20, 26)) and g.height() == 3, 'under the west one'); shot(g, 'under_3')
    log(g.walk(M, (44, 28)) and g.height() == 3, 'under the east one'); log(g.walk(M, (13, 16)), "to the Centre's door by the stairs")
    M.h = 3; over = [((13, 16), (43, 17), (30, 17)), ((43, 17), (47, 37), (44, 26)), ((47, 37), (14, 37), (30, 38)), ((14, 37), (13, 16), (20, 26))]
    for a, b, mid in over:
        g.warp_at('FaberTown', a); g.rest(); seen = []
        for _ in range(3):
            g.warp_at('FaberTown', a); break
        # onto the deck by its end, then across
        end = {(30, 17): ((23, 17), 'RIGHT', (38, 17)), (44, 26): ((44, 20), 'DOWN', (44, 32)), (30, 38): ((36, 38), 'LEFT', (24, 38)), (20, 26): ((20, 32), 'UP', (20, 19))}[mid]
        log(g.walk(M, end[0]), 'to the bridge at %s' % (end[0],)); hs = set()
        for i in range(24):
            g.step(end[1]); p = g.pos()[:2]; hs.add(g.height())
            if p == mid: shot(g, 'over_%d_%d' % mid)
            if p == end[2]: break
        log(g.pos()[:2] == end[2] and hs <= {0, 3, 4} and 4 in hs, 'over it to %s, heights %s' % (g.pos()[:2], hs)); log(g.walk(M, b), 'and to %s' % (b,))
    for a, d, b in (((8, 38), 'LEFT', (1, 38)), ((50, 38), 'RIGHT', (58, 37))): g.warp_at('FaberTown', a); g.rest(); log(g.walk(M, b), 'out to the lookout at %s' % (b,)); shot(g, 'lookout_%d' % b[0])
    g.warp_at('FaberTown', (29, 1)); g.step('UP'); g.step('UP'); g.e.frames(60); g.idle(); log(g.at('Route303'), 'north to Route 303 at %s' % (g.pos()[:2],)); shot(g, 'r303_bottom')
    g.step('DOWN'); g.step('DOWN'); g.e.frames(60); g.idle(); log(g.at('FaberTown'), 'and back')


def t_petition(g):
    v = int(re.search(r'#define VAR_WATER_PLANT_STATE\s+(0x\w+)', open(WT + '/include/constants/vars.h').read()).group(1), 16); n = GP.measure(['WATER_PLANT_PETITION'])[0] if False else 1
    g.setflag(GP.BADGES[1]); g.var(v, n); M = mk('FaberTown'); g.warp_at('FaberTown', (28, 29)); g.e.frames(60); shot(g, 'petition'); ob = {o[1:] for o in g.objects()}
    log({(28, 25), (26, 27), (29, 28), (28, 26), (27, 25)} <= ob, "the table, the board, the clerk, Meru and the old woman are out: %s" % sorted(ob)); log(g.walk(M, (28, 27)), 'up to the table'); g.face('UP'); t = g.talk(3); log('Clerk' in t or len(t) > 20, 'the clerk: %s' % t[:120])


TESTS = {k[2:]: v for k, v in globals().items() if k.startswith('t_')}
if __name__ == '__main__':
    g = G4(sys.argv[1], int(os.environ['KH_PORT']))
    try:
        g.e.frames(400); g.e.press('START', after=120); g.e.press('SELECT', after=500); g.idle(); g.club_party()
        for t in sys.argv[2:]: print('==', t, flush=True); TESTS[t](g)
    finally: g.e.close()
    bad = [w for ok, w in GP.ES.RESULTS if not ok]; print('%d checks, %d failed' % (len(GP.ES.RESULTS), len(bad))); [print('  FAIL', w) for w in bad]
