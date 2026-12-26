"""Galangal Forest and Challenger's Trail played headless (26 December 2026).

Build a harness ROM in an APFS clone (dev_scripts/mgba_headless/harness_build.sh), then, with the Pillow venv:
  GAL_RUNNER=<runner on a private port> GAL_PORT=<port> <venv python> dev_scripts/galangal/play.py <dir>/h [test ...]
Quickstart, a Lv 100 Club party; everything else is set by writing the save. Screenshots go to shots/ beside this file.
Tests (in order, on one game):
  forest   Route 305 -> the forest's east mouth -> across -> Route 304, and back; the canopy is up; every Trainer met is battled
  ama      the apothecary turns an Energy Root into a Hyper Potion; the gatherer's Heal Powder, once a day
  guard    the badge guard turns you back with seven Badges and lets you in with eight
  up       Challenger Gate -> 1F -> the cliff (steps and chains) -> 2F -> the cliff -> 3F -> Victory Village, battling on the way
  down     the same, back down to Challenger Gate
"""
import importlib.util, json, os, re, struct, sys
from collections import deque

HERE = os.path.dirname(os.path.abspath(__file__)); WT = os.path.abspath(os.path.join(HERE, '../..'))
sys.path.insert(0, HERE)
spec = importlib.util.spec_from_file_location('g2play', WT + '/dev_scripts/g2_moves/play.py')
G2 = importlib.util.module_from_spec(spec); spec.loader.exec_module(G2)
gba, ES = G2.gba, G2.ES
gba.RUNNER = os.environ.get('GAL_RUNNER', gba.RUNNER)
import tslib
from tslib import MB

OUT = os.path.join(HERE, 'shots') + '/'; os.makedirs(OUT, exist_ok=True)
BADGES = list(range(0x867, 0x86F)); STRENGTH = 0x889; TRAINER_FLAGS = 0x500; BATTLE_TYPE_TRAINER = 1 << 3; WILD = []
DAILY_HEAL = 0x920 + 3
IT = dict(ENERGY_ROOT=40, HEAL_POWDER=41, HYPER_POTION=30)
log = ES.log
DIRS = {(0, -1): 'UP', (0, 1): 'DOWN', (-1, 0): 'LEFT', (1, 0): 'RIGHT'}
BATTLES = []


def measure(exprs):
    """C expressions -> their values, by the compiler (each one an array size), as dev_scripts/g10_tiksi/play.py does.
    Needs a built checkout (the harness does anyway)"""
    import subprocess, tempfile
    src = '#include "global.h"\n#include "battle.h"\n#include "pokemon.h"\n' + ''.join('char a%d[(%s) + 1];\n' % (i, x) for i, x in enumerate(exprs))
    with tempfile.TemporaryDirectory() as d:
        open(d + '/c.c', 'w').write(src)
        subprocess.run(('arm-none-eabi-gcc -iquote include -iquote . -Wno-trigraphs -DMODERN=1 -DTESTING=0 -DIS_FRLG=0 -DEMERALD '
                        '-std=gnu17 -mthumb -mabi=apcs-gnu -mtune=arm7tdmi -march=armv4t -fcommon -S -o %s/c.s %s/c.c' % (d, d)).split(),
                       cwd=WT, check=True, capture_output=True)
        out = {}
        for line in open(d + '/c.s'):
            if '.comm' in line:
                n, size = line.split('.comm')[1].split(',')[:2]; out[int(n.strip()[1:])] = int(size) - 1
    return [out[i] for i in range(len(exprs))]


BMON, B_HP, B_MAXHP, B_STATUS, B_PP, B_SPECIES = measure(['sizeof(struct BattlePokemon)'] + ['offsetof(struct BattlePokemon, %s)' % f for f in
                                                          ('hp', 'maxHP', 'status1', 'pp', 'species')])


class Map:
    """a map's cells as the game reads them: collision, elevation, behaviour"""
    def __init__(s, folder):
        s.folder = folder; j = json.load(open(os.path.join(WT, 'data', 'maps', folder, 'map.json')))
        l = next(l for l in tslib.layouts()['layouts'] if l and l['id'] == j['layout'])
        s.g = tslib.read_bin(l['blockdata_filepath'], l['width']); s.w, s.h = l['width'], len(s.g)
        gh = open(os.path.join(WT, 'src', 'data', 'tilesets', 'graphics.h')).read()
        rel = lambda name: re.search(r'gTilesetTiles_%s\[\] = INCGFX_U32\("data/tilesets/(.*?)/tiles.png"' % name[len('gTileset_'):], gh).group(1)
        P = tslib.Set(rel(l['primary_tileset'])); S = tslib.Set(rel(l['secondary_tileset']))
        s.beh = lambda m: (P if m < 512 else S).meta(m)[1] & 0xFF
        s.j = j

    def cell(s, x, y): v = s.g[y][x]; return v >> 10 & 3, v >> 12, s.beh(v & 1023)

    def path(s, start, goal, people=()):
        """BFS by the game's rules, plus the chains (one move from the square above a chain to the one below, and back)"""
        prev = {start: None}; q = deque([start]); CH = MB['MB_CLIMB_CHAIN']
        while q:
            c = q.popleft()
            if c == goal: break
            for (dx, dy), d in DIRS.items():
                n = (c[0] + dx, c[1] + dy)
                if not (0 <= n[0] < s.w and 0 <= n[1] < s.h) or n in prev: continue
                col, el, b = s.cell(*n)
                if b == CH and dx == 0:                                # ride the chain to its far end
                    z = n
                    while 0 <= z[1] < s.h and s.cell(*z)[2] == CH: z = (z[0], z[1] + dy)
                    if z not in prev and s.cell(*z)[0] == 0 and z not in people:
                        prev[z] = (c, 'CHAIN_' + d); q.append(z)
                    continue
                if col or n in people and n != goal: continue
                if tslib.blocked(dx, dy, s.cell(*c)[2], b): continue
                e0 = s.cell(*c)[1]
                if not (e0 == el or e0 in (0, 15) or el in (0, 15)): continue
                prev[n] = (c, d); q.append(n)
        if goal not in prev: return None
        out, c = [], goal
        while prev[c]: c, d = prev[c]; out.append(d)
        return out[::-1]


class Game(G2.Game):
    def prop_up(self, low=1):
        """in a battle: their Pokemon down to 1 HP, ours full with PP (dev_scripts/changu_gym/play.py does the same). The walk and the
        battles' hooks are under test here, not how hard they are"""
        if not self.inbattle(): return
        mons = self.e.sym('gBattleMons')
        for b in (1, 3):
            m = mons + b * BMON
            if struct.unpack('<H', self.e.read(m + B_HP, 2))[0] > low: self.e.write(m + B_HP, struct.pack('<H', low))
        for b in (0, 2):
            m = mons + b * BMON
            mx = self.e.read(m + B_MAXHP, 2)
            if mx != bytes(2): self.e.write(m + B_HP, mx); self.e.write(m + B_STATUS, bytes(4)); self.e.write(m + B_PP, bytes([5] * 4))

    def fight(self, presses=1200):
        for _ in range(presses):
            self.prop_up(1 if _ < 200 else 0)                     # past 200 presses our moves can't touch it (Ground on Flying): 0 HP
            if os.environ.get('GAL_DEBUG') and _ % 25 == 0:
                print('      press %d: cb2 %#x busy %s beaten +%s' % (_, self.cb2(), self.busy(), sorted(self.beaten() - getattr(self, 'b0', set()))), flush=True)
                if _ % 100 == 0: shot(self, 'dbg_fight_%04d' % _)
            if self.on('CB2_Overworld') and not self.busy(): return True
            if self.on('CB2_UpdatePartyMenu'): self.party_menu(); continue
            if self.inbattle(): self.e.write(self.e.sym('gActionSelectionCursor'), bytes([0, 0, 0, 0]))        # Fight
            self.press('A', after=30)
        return self.on('CB2_Overworld') and not self.busy()

    def party_menu(self):
        """the party screen in a battle: A said yes to "Will you switch?", so back out (B) and keep the one out; only when the
        lead has fainted does B not get out, and then the next one in the list goes in"""
        for _ in range(6):
            self.press('B', after=40)
            if not self.on('CB2_UpdatePartyMenu'): self.e.frames(60); return
        for i in range(1, 6):
            for k in ['DOWN'] * i + ['A']: self.press(k, after=20)
            self.press('A', after=60)                                # SHIFT
            if not self.on('CB2_UpdatePartyMenu'): self.e.frames(60); return
            for _ in range(3): self.press('B', after=20)

    def inbattle(self): return self.on('BattleMainCB2')

    def spotted(self):
        """a Trainer saw us: their walk and speech, then the battle; returns True if one was fought"""
        if not self.busy() and self.on('CB2_Overworld'): return False
        for _ in range(80):                                     # their walk and speech, or a map loading
            if self.inbattle(): break
            if self.on('CB2_Overworld') and not self.busy(): return False
            if self.on('CB2_Overworld') and self.text(): self.press('A', after=30)
            else: self.e.frames(15)
        if not self.inbattle(): self.idle(); return False
        before = self.beaten(); self.b0 = before; self.e.frames(120); sp = self.lead()
        trainer = bool(self.e.r32(self.e.sym('gBattleTypeFlags')) & BATTLE_TYPE_TRAINER)
        if not trainer:                                         # Repel can't stop wild Pokemon above the lead's level: run (bottom right)
            how = 'ran'
            for _ in range(30):
                if self.on('CB2_Overworld') and not self.busy(): break
                if self.on('CB2_UpdatePartyMenu'): self.party_menu(); continue
                self.prop_up(); self.press('B', after=20)
                self.e.write(self.e.sym('gActionSelectionCursor'), bytes([3])); self.press('A', after=20)   # Run (Orchid's menu isn't 2 x 2)
                self.e.frames(40)
            else:
                how = 'fought'; self.fight()                         # it won't let us go (or keeps us from the menu)
            self.idle(); where = self.pos(); ok = self.on('CB2_Overworld')
            WILD.append(sp); log(ok, 'a wild Pokemon (species %d): %s, back on the field at %s' % (sp, how, where[:2])); return True
        ok = self.fight(); self.idle(); self.e.frames(30); self.idle(); new = sorted(self.beaten() - before); where = self.pos()
        name = 'Trainer %s (their lead: species %d)' % ('/'.join(map(str, new)) or '?', sp); ok = ok and bool(new)
        BATTLES.append((where, name, ok)); log(ok, 'battled %s, won, and came back to the field at %s' % (name, where[:2]))
        return True

    def beaten(self):
        """the Trainers whose defeated flag is set"""
        b = self.e.read(self.sb1() + G2.FLAGS + TRAINER_FLAGS // 8, 160)
        return {i for i in range(160 * 8) if b[i // 8] >> (i & 7) & 1}

    def lead(self): return struct.unpack('<H', self.e.read(self.e.sym('gBattleMons') + BMON + B_SPECIES, 2))[0]   # gBattleMons[1].species

    def menu_up(self):
        f = {self.e.sym(n) & ~1 for n in ('Task_HandleMultichoiceInput', 'Task_HandleScrollingMultichoiceInput', 'Task_HandleYesNoInput')}
        base = self.e.sym('gTasks')
        return any(struct.unpack('<I', self.e.read(base + 40 * i, 4))[0] & ~1 in f and self.e.r8(base + 40 * i + 4) for i in range(16))

    def live_people(self): return {(x, y) for _, x, y in self.objects()}

    def climb(self, d):
        """face the chain, read its two pages, say yes in the yes/no box, ride it to the far end. A page-turning A can land as the
        box opens and say yes itself, so it counts as done when the player ends up somewhere else and is free again"""
        x0, y0, *_ = self.pos(); self.face(d); self.press('A', after=40)
        for _ in range(60):
            here = self.pos()[:2]
            if here != (x0, y0) and not self.busy(): break
            if self.menu_up():
                self.press('A', after=30)                         # YES
                if not getattr(self, 'chain_shot', 0): self.chain_shot = 1; self.e.frames(16); shot(self, 'chain_climb')
            elif self.busy() and not self.on_ride(): self.press('A', after=40)
            else: self.e.frames(30)
        else:
            log(False, 'the chain from %s: still at %s' % ((x0, y0), self.pos()[:2]))
        self.e.frames(20)

    def on_ride(self):
        base = self.e.sym('gTasks'); f = self.e.sym('Task_UseRockClimb') & ~1
        return any(struct.unpack('<I', self.e.read(base + 40 * k, 4))[0] & ~1 == f and self.e.r8(base + 40 * k + 4) for k in range(16))

    def walk(self, m, goal, tries=400):
        """walk to goal on map m, fighting whoever stops us; True when standing on goal"""
        for n in range(tries):
            x, y, *_ = self.pos()
            if (x, y) == goal: return True
            if os.environ.get('GAL_DEBUG') and n % 25 == 0:
                print('      walk %d: at %s, cb2 %#x, busy %s, text %r' % (n, (x, y), self.cb2(), self.busy(), self.text()[:60]), flush=True)
                shot(self, 'dbg_walk_%03d' % n)
            if self.spotted(): continue
            p = m.path((x, y), goal, self.live_people() - {goal})
            if p is None: p = m.path((x, y), goal)
            if p is None: log(False, '%s: no way from %s to %s' % (m.folder, (x, y), goal)); return False
            d = p[0]
            if d.startswith('CHAIN_'): self.climb(d[6:])
            else: self.step(d)
            self.e.frames(4)
            if self.pos()[:2] == (x, y) and not self.busy() and not self.inbattle():
                stuck = getattr(self, 'stuck', 0) + 1; self.stuck = stuck
                if stuck in (3, 10):
                    dx, dy = {v: k for k, v in DIRS.items()}.get(d, (0, 0)); n = (x + dx, y + dy)
                    print('    stuck at %s going %s onto %s: cell %s, player elevation %d, people %s' % ((x, y), d, n, m.cell(*n),
                          self.e.r8(self.e.sym('gObjectEvents') + 0x24 * self.e.r8(self.e.sym('gPlayerAvatar') + 5) + 0xB) & 15,
                          sorted(self.live_people())), flush=True)
            else: self.stuck = 0
        return False

    def cross(self, d, folder, label):
        """press d on a warp or into a door, and wait to arrive on folder"""
        self.press(d, hold=12, after=10)
        for _ in range(40):
            if self.pos()[2:] == G2.WHERE[folder] and not self.busy(): break
            self.e.frames(15)
        self.idle(); self.e.frames(30); self.idle()
        self.rest()
        ok = self.pos()[2:] == G2.WHERE[folder]; log(ok, '%s: now on %s at %s' % (label, folder, self.pos()[:2])); return ok

    def rest(self):
        self.e.write(self.sb1() + G2.VARS + 2 * 0x21, struct.pack('<H', 999))          # Repel (wild ones above the lead still come)
        for i in range(6):                                     # a rest between floors, and a party strong in more than name: every stat
            m = self.e.sym('gParties') + 100 * i              # 999 (struct Pokemon: status 80, hp 86, maxHP 88, then the five stats), so
            if struct.unpack('<H', self.e.read(m + 88, 2))[0]:  # it always gets away from wild ones and battles end; difficulty isn't tested here
                self.e.write(m + 80, bytes(4)); self.e.write(m + 86, struct.pack('<7H', *[999] * 7))

    def count(self, item): return sum(q for i, q in self.pocket(G2.B_ITEMS, 30) if i == item)


def shot(g, n): g.e.shot(OUT + n + '.png')


def t_forest(g):
    F, R4, R5 = Map('GalangalForest'), Map('Route304'), Map('Route305')
    g.warpto('Route305', 0); log(g.pos()[:2] == (0, 16), 'Route 305: standing in the woods\' mouth, %s' % (g.pos()[:2],))
    shot(g, 'route305_mouth')
    if not g.cross('LEFT', 'GalangalForest', 'west into the mouth'): return
    hdr = g.e.read(g.e.sym('gMapHeader') + 0x1A, 1)[0]
    log(hdr >> 6 & 1, 'the forest\'s header has canopy set')
    g.e.frames(300); bld = g.e.read(0x04000050, 4)              # after the map name's popup, which blends on its own
    log(struct.unpack('<HH', bld)[1] == 0x0A08, 'BLDALPHA is 8/10 under the canopy (%s)' % bld.hex())
    shot(g, 'forest_east_canopy')
    ok = g.walk(F, (0, 4)); log(ok, 'walked across the forest, east to west'); shot(g, 'forest_west_gate')
    if ok: g.cross('LEFT', 'Route304', 'out by the west gate')
    shot(g, 'route304_mouth')
    bld = struct.unpack('<HH', g.e.read(0x04000050, 4))
    log(True, 'Route 304: BLDCNT/BLDALPHA now %04x/%04x' % bld)
    if g.pos()[:2] == (49, 14) and g.cross('RIGHT', 'GalangalForest', 'back east into the wood'):
        ok = g.walk(F, (55, 42)); log(ok, 'walked back across, west to east')
        if ok: g.cross('RIGHT', 'Route305', 'out by the east mouth')


def t_ama(g):
    F = Map('GalangalForest'); g.warpto('Route305', 0); g.cross('LEFT', 'GalangalForest', 'into the wood')
    g.give(G2.B_ITEMS, IT['ENERGY_ROOT'], 2); hp0, er0 = g.count(IT['HYPER_POTION']), g.count(IT['ENERGY_ROOT'])
    g.walk(F, (7, 20)); g.face('UP')
    seen = []; g.press('A', after=30)
    for _ in range(20):
        t = g.text(); seen.append(t)
        if 'Which one' in t: break
        g.press('A', after=30)
    for _ in range(40):                                                    # wait for the list
        if g.menu_up(): break
        g.press('A', after=30) if g.text() == seen[-1] and not g.menu_up() and _ % 4 == 3 else g.e.frames(15)
    g.press('DOWN', after=20); g.press('A', after=30)                     # Energy Root
    for _ in range(30):
        t = g.text()
        if t and t != seen[-1]: seen.append(t)
        if not g.busy(): break
        g.press('A', after=30)
    g.idle()
    log(g.count(IT['HYPER_POTION']) == hp0 + 1 and g.count(IT['ENERGY_ROOT']) == er0 - 1,
        'Ama: Energy Root %d -> %d, Hyper Potion %d -> %d' % (er0, g.count(IT['ENERGY_ROOT']), hp0, g.count(IT['HYPER_POTION'])))
    print('   ', ' / '.join(dict.fromkeys(s for s in seen if s))[:400])
    g.walk(F, (15, 43)); g.face('LEFT'); h0 = g.count(IT['HEAL_POWDER'])
    t1 = g.talk(); h1 = g.count(IT['HEAL_POWDER']); t2 = g.talk(); h2 = g.count(IT['HEAL_POWDER'])
    log(h1 == h0 + 1 and h2 == h1 and g.flag(DAILY_HEAL), 'gatherer: Heal Powder %d -> %d, then %d the same day' % (h0, h1, h2))
    print('   ', t1[:200], '||', t2[:120])


def t_guard(g):
    G = Map('ChallengerGate')
    g.setflag(BADGES[-1], False); g.warpto('ChallengerGate', 0)            # arrive on the cave door; walk out
    g.walk(G, (36, 23)); g.step('UP'); g.e.frames(20)
    for _ in range(30):
        if not g.busy(): break
        g.press('A', after=30)
    g.idle(); log(g.pos()[:2] == (36, 22), 'seven Badges: the guard sends you back to %s' % (g.pos()[:2],))
    shot(g, 'gate_guard')
    g.setflag(BADGES[-1]); g.step('UP'); g.e.frames(10)
    log(g.pos()[:2] == (36, 21) and not g.busy(), 'eight Badges: past the guard to %s' % (g.pos()[:2],))
    g.cross('UP', 'ChallengersTrail_1F', 'into the cave')


ROUTE_UP = [('ChallengersTrail_1F', (41, 3), 'UP', 'ChallengersTrail_Cliffs'), ('ChallengersTrail_Cliffs', (5, 42), 'UP', 'ChallengersTrail_2F'),
            ('ChallengersTrail_2F', (34, 2), 'UP', 'ChallengersTrail_Cliffs'), ('ChallengersTrail_Cliffs', (33, 5), 'UP', 'ChallengersTrail_3F'),
            ('ChallengersTrail_3F', (39, 2), 'UP', 'PokemonLeague')]
ROUTE_DOWN = [('ChallengersTrail_3F', (11, 37), 'DOWN', 'ChallengersTrail_Cliffs'), ('ChallengersTrail_Cliffs', (34, 30), 'UP', 'ChallengersTrail_2F'),
              ('ChallengersTrail_2F', (6, 37), 'DOWN', 'ChallengersTrail_Cliffs'), ('ChallengersTrail_Cliffs', (5, 67), 'UP', 'ChallengersTrail_1F'),
              ('ChallengersTrail_1F', (6, 41), 'DOWN', 'ChallengerGate')]


def run(g, legs, name):
    for folder, goal, d, nxt in legs:
        if g.pos()[2:] != G2.WHERE[folder]: log(False, '%s: expected to be on %s' % (name, folder)); return
        m = Map(folder); ok = g.walk(m, goal); log(ok, '%s: across %s to %s' % (name, folder, goal))
        if not ok: shot(g, 'stuck_%s_%s' % (name, folder)); return
        if not g.cross(d, nxt, '%s: out of %s' % (name, folder)): shot(g, 'stuck_%s' % folder); return
        if folder == 'ChallengersTrail_Cliffs': shot(g, '%s_%s' % (name, nxt))


def t_up(g):
    if g.pos()[2:] != G2.WHERE['ChallengersTrail_1F']: g.warpto('ChallengersTrail_1F', 0)
    run(g, ROUTE_UP, 'up')


def t_down(g):
    g.warpto('ChallengersTrail_3F', 0)
    run(g, ROUTE_DOWN, 'down')


def t_dbg(g):
    """one leg on its own, for looking into a failure (GAL_DEBUG=1 logs each battle); not part of the proof"""
    g.warpto(os.environ.get('GAL_DBG_MAP', 'ChallengersTrail_2F'), int(os.environ.get('GAL_DBG_WARP', 1))); g.idle(); g.rest(); print('    at', g.pos())
    leg = os.environ.get('GAL_DBG_LEGS', 'down:2:'); r, a, b = leg.split(':'); R = ROUTE_UP if r == 'up' else ROUTE_DOWN
    run(g, R[int(a or 0):int(b) if b else None], 'dbg')


TESTS = dict(dbg=t_dbg, forest=t_forest, ama=t_ama, guard=t_guard, up=t_up, down=t_down)


def main():
    g = Game(sys.argv[1], int(os.environ.get('GAL_PORT', 2345)))
    try:
        g.e.frames(400); g.e.press('START', after=120); g.e.press('SELECT', after=500); g.idle(); g.club_party()
        for f in BADGES + [STRENGTH]: g.setflag(f)
        for t in sys.argv[2:] or [t for t in TESTS if t != 'dbg']:
            print('==', t, flush=True); TESTS[t](g)
    finally:
        g.e.close()
    print('\nbattles:', len(BATTLES), [b[1] for b in BATTLES], ' wild:', len(WILD))
    bad = [w for ok, w in ES.RESULTS if not ok]
    print('%d checks, %d failed' % (len(ES.RESULTS), len(bad)))
    for w in bad: print('  FAIL', w)


if __name__ == '__main__':
    main()
