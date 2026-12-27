"""Kantu Falls' islets and Route 304 played headless.
  KH_RUNNER=<runner> KH_PORT=<port> <venv python> dev_scripts/kantu_haru/play.py <dir>/h test ...
Tests: haru_middle haru_north haru_south haru_bridge haru_crossing (his whole scene from each square), gate (no Badge: he isn't there),
       kantu (the walk to Route 304), kantu_people (its Trainers and items), r304 (main way to the forest and back), r304opt (optional Trainers and items)"""
import importlib.util, json, os, re, struct, sys, subprocess
HERE = os.path.dirname(os.path.abspath(__file__)); WT = os.path.abspath(os.path.join(HERE, '../..'))
os.environ['GAL_RUNNER'] = os.environ['KH_RUNNER']; os.environ['G2_RUNNER'] = os.environ['KH_RUNNER']
spec = importlib.util.spec_from_file_location('galplay', WT + '/dev_scripts/galangal/play.py'); GP = importlib.util.module_from_spec(spec); spec.loader.exec_module(GP)
log = GP.log; OUT = HERE + '/shots/'; os.makedirs(OUT, exist_ok=True)
shot = lambda g, n: g.e.shot(OUT + n + '.png')
C = {}
def const(f, names):
    t = open(WT + '/include/constants/' + f).read()
    for n in names:
        v = re.search(r'#define %s\s+(\S+)' % n, t).group(1); C[n] = int(v, 0)
const('opponents.h', ['TRAINER_HARU_KANTU_FALLS'] + ['TRAINER_%s' % n for n in 'ROSLI_KANTU DARREN_KANTU AISHAH_KANTU JUN_WEI_KANTU FAIZAL_ROUTE304 RYAN_ROUTE304 BALA_ROUTE304 ASHWIN_ROUTE304 XIN_YI_ROUTE304 MR_LIM_ROUTE304'.split()])
def gfx(name):
    """an enum's value, from the compiler"""
    src = '#include "global.h"\n#include "constants/event_objects.h"\nchar a[%s + 1];\n' % name
    out = subprocess.run('arm-none-eabi-gcc -iquote include -iquote . -Wno-trigraphs -DMODERN=1 -DTESTING=0 -DIS_FRLG=0 -DEMERALD -std=gnu17 -mthumb -mabi=apcs-gnu -fcommon -S -x c - -o -'.split(), input=src, text=True, cwd=WT, check=True, capture_output=True).stdout
    return int(re.search(r'\.comm\s+a,(\d+)', out).group(1)) - 1
WALLY = gfx('OBJ_EVENT_GFX_WALLY')
K, R4 = 'KantuFalls', 'Route304'
ZEROED = [0]


class Game(GP.Game):
    look = None                                                      # called on every press of a fight, so a scene that follows it is seen
    def prop_up(self, low=1):
        if self.look and self.on('CB2_Overworld'): self.look()
        super().prop_up(low)
        if low or not self.inbattle(): return
        # a fight that drags on gets 0 HP in gBattleMons; the party must say the same, or the game looks for a Pokemon that isn't
        # there and stops on assertf(IsValidSwitchIn). Real play always writes both
        ZEROED[0] += 1; i = self.e.r16(self.e.sym('gBattlerPartyIndexes') + 2); self.e.write(self.e.sym('gParties') + 600 + i * 100 + 86, bytes(2))
haru = lambda g: [(x, y) for i, x, y in g.objects() if i == WALLY]


def scene(g, name, start, d, want_player, want_haru):
    g.setflag(GP.BADGES[3]); g.setflag(GP.TRAINER_FLAGS + C['TRAINER_HARU_KANTU_FALLS'], False)
    g.warp_at(K, start); g.rest(); g.e.frames(30)
    log(haru(g) == [(39, 63)], '%s: Haru stands at (39, 63): %s' % (name, haru(g))); shot(g, name + '_0')
    g.step(d); track, texts = [], []
    def look():
        h = haru(g)
        if h and (not track or track[-1] != h[0]): track.append(h[0])
        t = g.text()
        if t and (not texts or texts[-1] != t) and g.on('CB2_Overworld'): texts.append(t)
    for i in range(400):
        look()
        if g.inbattle(): break
        g.e.frames(6)
        if i == 4: shot(g, name + '_1_mark')
        if i % 6 == 5 and g.on('CB2_Overworld'):
            if len(track) > 1 and i < 80: shot(g, name + '_2_talk')
            g.press('A', after=4)
    if not g.inbattle(): log(False, '%s: no battle; track %s, text %s' % (name, track, texts[-2:])); shot(g, name + '_fail'); return
    log(g.pos()[:2] == want_player, '%s: player at %s' % (name, g.pos()[:2]))
    log(track[-1] == want_haru and (want_haru[0] - 1, want_haru[1]) in track, '%s: Haru walks up, steps left and comes back: %s' % (name, track))
    g.e.frames(120); n0 = len(track); g.look = look; ok = g.fight(); g.look = None
    for i in range(300):
        look()
        if not g.busy() and not haru(g): break
        g.e.frames(6)
        if i % 5 == 4 and g.on('CB2_Overworld') and g.text() and len(track) == n0: g.press('A', after=4)
        if len(track) == n0 + 4: shot(g, name + '_3_leaves')
    g.idle(); print('    walk off:', track[n0:]); print('    ' + ' / '.join(texts))
    log(not g.busy() and not haru(g) and C['TRAINER_HARU_KANTU_FALLS'] in g.beaten(), '%s: beaten, gone, and the player is free' % name)
    log(track[-1][1] <= 56, '%s: last seen going north at %s' % (name, track[-1]))
    x, y = g.pos()[:2]; g.warp_at(K, start); g.e.frames(30); log(not haru(g), '%s: he does not come back' % name)


def spots(g, m, name, who, balls, start):
    g.warp_at(name, start); g.rest(); M = GP.Map(name)
    for t, goal in who:
        if C[t] in g.beaten(): print('    %s was already beaten' % t); continue
        g.warp_at(name, start); g.rest(); g.walk(M, goal)
        for _ in range(12):
            if C[t] in g.beaten(): break
            if g.spotted(): continue
            g.e.frames(20)
        log(C[t] in g.beaten(), '%s: fought and beaten' % t)
    j = {(o['x'], o['y']): o for o in M.j['object_events'] if 'ITEM_BALL' in o['graphics_id']}
    fl = [] if not balls else GP.measure([j[b]['flag'] for b, _, _ in balls])
    for (b, at, d), f in zip(balls, fl):
        g.warp_at(name, at); g.rest(); g.e.frames(20); g.face(d); g.talk(); log(g.flag(f), '%s: picked up %s at %s' % (name, j[b]['trainer_sight_or_berry_tree_id'], b))


def t_gate(g):
    g.setflag(GP.BADGES[3], False); g.warp_at(K, (42, 64)); g.e.frames(30)
    log(not haru(g), 'no fourth Badge: Haru is not there'); g.step('LEFT'); g.e.frames(40); log(not g.busy() and g.pos()[:2] == (41, 64), 'and nothing stops you'); shot(g, 'gate')
    g.setflag(GP.BADGES[3])


def t_kantu(g):
    g.setflag(GP.TRAINER_FLAGS + C['TRAINER_HARU_KANTU_FALLS'])
    M = GP.Map(K); g.warp_at(K, (30, 80)); g.rest(); log(g.walk(M, (37, 57)), 'from the south road over every bridge to the far bank'); shot(g, 'kantu_far_bank')
    log(g.walk(M, (64, 41)), 'and on to the east edge'); g.step('RIGHT'); g.e.frames(60); log(g.pos()[2:] == GP.G2.WHERE[R4], 'which leads on to Route 304: %s' % (g.pos()[:2],)); shot(g, 'join_304')


def t_kantu_people(g, a=0, b=4, items=True):
    g.setflag(GP.TRAINER_FLAGS + C['TRAINER_HARU_KANTU_FALLS'])
    for t in ('ROSLI', 'DARREN', 'AISHAH')[:a]: g.setflag(GP.TRAINER_FLAGS + C['TRAINER_%s_KANTU' % t])      # they stand on the way; their fights are the other parts'
    spots(g, None, K, [('TRAINER_ROSLI_KANTU', (47, 77)), ('TRAINER_DARREN_KANTU', (49, 68)), ('TRAINER_AISHAH_KANTU', (50, 65)), ('TRAINER_JUN_WEI_KANTU', (59, 57))][a:b],
          [((47, 78), (47, 77), 'DOWN'), ((48, 64), (49, 64), 'LEFT'), ((58, 59), (58, 58), 'DOWN')] if items else [], (45, 75))


def t_r304(g):
    M = GP.Map(R4); g.warp_at(R4, (1, 14)); g.rest(); log(g.walk(M, (75, 14)), 'Route 304: west edge to the mouth'); shot(g, 'mouth')
    if g.cross('RIGHT', 'GalangalForest', 'east into the wood') and g.cross('LEFT', R4, 'and back out'): log(g.pos()[0] == 75, 'at the mouth again: %s' % (g.pos()[:2],))
    for t in ('ASHWIN', 'XIN_YI'): log(C['TRAINER_%s_ROUTE304' % t] in g.beaten(), '%s fought on the main way' % t)
    log(g.walk(M, (1, 14)), 'and all the way back west')


def t_r304opt(g, a=0, items=True):
    for t in ('FAIZAL', 'RYAN', 'BALA', 'ASHWIN', 'XIN_YI')[:5 if a else 0]: g.setflag(GP.TRAINER_FLAGS + C['TRAINER_%s_ROUTE304' % t])
    spots(g, None, R4, [('TRAINER_FAIZAL_ROUTE304', (33, 6)), ('TRAINER_RYAN_ROUTE304', (27, 22)), ('TRAINER_BALA_ROUTE304', (45, 23)), ('TRAINER_MR_LIM_ROUTE304', (59, 5))][a:],
          [((38, 5), (37, 5), 'RIGHT'), ((25, 3), (26, 3), 'LEFT'), ((52, 24), (51, 24), 'RIGHT'), ((64, 4), (63, 4), 'RIGHT')], (10, 14))
    for n, at in (('knoll', (6, 9)), ('shelf', (30, 9)), ('glade', (60, 11)), ('hollow', (30, 24))): g.warp_at(R4, at); g.e.frames(150); shot(g, 'r304_' + n)


TESTS = dict(haru_middle=lambda g: scene(g, 'haru_middle', (42, 63), 'LEFT', (41, 63), (40, 63)), haru_north=lambda g: scene(g, 'haru_north', (42, 61), 'LEFT', (41, 61), (40, 61)),
             haru_south=lambda g: scene(g, 'haru_south', (42, 64), 'LEFT', (41, 64), (40, 64)), haru_bridge=lambda g: scene(g, 'haru_bridge', (42, 65), 'LEFT', (41, 65), (41, 64)),
             haru_crossing=lambda g: scene(g, 'haru_crossing', (37, 60), 'DOWN', (38, 61), (38, 62)), gate=t_gate, kantu=t_kantu, kantu_people=t_kantu_people, kantu_p1=lambda g: t_kantu_people(g, 0, 2, False), kantu_p2=lambda g: t_kantu_people(g, 2, 3, False), kantu_p3=lambda g: t_kantu_people(g, 3, 4),  r304=t_r304, r304opt=t_r304opt, r304_p2=lambda g: t_r304opt(g, 3))
if __name__ == '__main__':
    g = Game(sys.argv[1], int(os.environ['KH_PORT']))
    try:
        g.e.frames(400); g.e.press('START', after=120); g.e.press('SELECT', after=500); g.idle(); g.club_party()
        for t in sys.argv[2:]: print('==', t, flush=True); TESTS[t](g)
    finally: g.e.close()
    print('fights ended by the 0 HP rule:', ZEROED[0]); bad = [w for ok, w in GP.ES.RESULTS if not ok]; print('%d checks, %d failed' % (len(GP.ES.RESULTS), len(bad))); [print('  FAIL', w) for w in bad]
