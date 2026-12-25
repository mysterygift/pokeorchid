"""G19 headless proof: walk Mt. Batok all the way up in the built game (mGBA, dev_scripts/mgba_headless).

Build a harness ROM first (src/main.c's gHarnessKeys patch, in an APFS clone; see the mgba-headless notes), then:

    G19_RUNNER=<runner on a free port> G19_PORT=<port> <venv python> -B dev_scripts/g19_batok/plan_a/play.py <dir>/h

A quickstart new game, with every Badge, Strength in use (FLAG_SYS_USE_STRENGTH) and all 34 Trainers marked beaten so they
don't stop the walk; wild Pokemon are switched off while walking (sWildEncountersDisabled) and back on for one grass check.
  west   Faber's side: 1F, 2F and 3F's ways through, warp to warp
  east   East 1F (no Strength), East 2F to its new ladder (pushing the boulders), then East 3F, the Lower Face, East 4F, the
         Upper Face by both Crevice tunnels and up over the edge onto the Summit
  rock   the White Rock in the Upper Face's nook
  meru   Meru talks and starts the battle; after a win, a Black Belt once, then the pools
  trainer  one Trainer (Bala, East 3F) spots the player and starts the right battle
  wild   grass on the Lower Face gives a Lv 35-39 Pokemon from its table
Screenshots go to $G19_SHOTS (default: shots/ beside this file; don't commit them).
"""
import json
import os
import re
import struct
import sys
from collections import deque

HERE = os.path.dirname(os.path.abspath(__file__))
WT = os.path.abspath(os.path.join(HERE, '..', '..', '..'))
sys.path.insert(0, os.path.join(WT, 'dev_scripts', 'voyages', 'sevii'))
sys.path.insert(0, os.path.join(WT, 'dev_scripts', 'mgba_headless'))
import gba  # noqa: E402
import emu_sevii as ES  # noqa: E402

if os.environ.get('G19_RUNNER'):
    gba.RUNNER = os.environ['G19_RUNNER']
if os.environ.get('G19_PORT'):
    gba.Emu.__init__.__defaults__ = (int(os.environ['G19_PORT']), None)
ES.SHOTS = os.environ.get('G19_SHOTS', os.path.join(HERE, 'shots'))
log = ES.log

G = json.load(open(os.path.join(WT, 'data/maps/map_groups.json')))
GROUP_OF = {}
for gi, name in enumerate(G['group_order']):
    for ni, f in enumerate(G[name]):
        GROUP_OF[f] = (gi, ni)
LAYOUTS = {l['id']: l for l in json.load(open(os.path.join(WT, 'data/layouts/layouts.json')))['layouts'] if l}


def attrs(p):
    d = open(os.path.join(WT, p), 'rb').read()
    return struct.unpack('<%dH' % (len(d) // 2), d)


ATTR = {'gTileset_General': attrs('data/tilesets/primary/general/metatile_attributes.bin'),
        'gTileset_Cave': attrs('data/tilesets/secondary/cave/metatile_attributes.bin')}
WATER = {0x10, 0x11, 0x12, 0x13, 0x15}
JUMP = {0x38: (1, 0), 0x39: (-1, 0), 0x3A: (0, -1), 0x3B: (0, 1)}
SOUTH_ARROW = 0x65
D = {(0, -1): 'UP', (0, 1): 'DOWN', (-1, 0): 'LEFT', (1, 0): 'RIGHT'}
BLOCKS = {'N': {0x32, 0x34, 0x35, 0xC0, 0xD7, 0xD8}, 'S': {0x33, 0x36, 0x37, 0xC0, 0xD7, 0xD8},
          'E': {0x30, 0x34, 0x36, 0xC1, 0xD9, 0xBE}, 'W': {0x31, 0x35, 0x37, 0xC1, 0xD9, 0xBE}}
SIDE = {(0, 1): ('S', 'N'), (0, -1): ('N', 'S'), (1, 0): ('E', 'W'), (-1, 0): ('W', 'E')}


def edge_blocked(b_from, b_to, d):
    """one-way walls, as the game's IsMetatileDirectionallyImpassable"""
    out, into = SIDE[d]
    return b_from in BLOCKS[out] or b_to in BLOCKS[into]


def defines():
    src = open(os.path.join(WT, 'include/constants/flags.h')).read() + open(os.path.join(WT, 'include/constants/opponents.h')).read()
    defs = dict(re.findall(r'#define\s+(\w+)\s+([^\n/]+)', src))
    defs['SYSTEM_FLAGS'] = '0x860'

    def ev(n):
        v = re.sub(r'\b([A-Z_][A-Z0-9_]+)\b', lambda m: str(ev(m.group(1))), defs[n].strip())
        return eval(v)
    return ev


DEF = defines()


class Map:
    def __init__(self, folder):
        self.folder = folder
        self.j = json.load(open(os.path.join(WT, 'data/maps', folder, 'map.json')))
        L = LAYOUTS[self.j['layout']]
        self.w, self.h = L['width'], L['height']
        d = open(os.path.join(WT, L['blockdata_filepath']), 'rb').read()
        self.c = struct.unpack('<%dH' % (self.w * self.h), d)
        self.a1, self.a2 = ATTR[L['primary_tileset']], ATTR[L['secondary_tileset']]

    def cell(self, x, y):
        return self.c[y * self.w + x]

    def beh(self, x, y):
        t = self.cell(x, y) & 1023
        return (self.a1[t] if t < 0x200 else self.a2[t - 0x200]) & 0xFF

    def coll(self, x, y):
        return (self.cell(x, y) >> 10) & 3

    def elev(self, x, y):
        return self.cell(x, y) >> 12

    def inside(self, x, y):
        return 0 <= x < self.w and 0 <= y < self.h

    def solid_objects(self):
        out, boulders = set(), set()
        for o in self.j['object_events']:
            if o['flag'] == 'FLAG_TEMP_1':                # G2's rock Pokemon: gone with Badge 5
                continue
            if 'BOULDER' in o['graphics_id']:
                boulders.add((o['x'], o['y']))
            else:
                out.add((o['x'], o['y']))
        return out, boulders


def bfs(m, start, goal, boulders=frozenset(), edge=None):
    """moves from start to goal (or off the edge 'N'): ledges, elevation, objects; Strength pushes boulders one square"""
    solid, _ = m.solid_objects()
    z0 = m.elev(*start)
    s0 = (start, z0 if z0 not in (0, 15) else 3, frozenset(boulders))
    prev = {s0: None}
    q = deque([s0])
    end = None
    while q:
        st = q.popleft()
        (x, y), z, bl = st
        if (x, y) == goal or (edge == 'N' and y == 0):
            end = st
            break
        for (dx, dy), name in D.items():
            a, b = x + dx, y + dy
            if not m.inside(a, b) or (a, b) in solid:
                continue
            beh = m.beh(a, b)
            nbl = bl
            if edge_blocked(m.beh(x, y), beh, (dx, dy)):
                continue
            if (a, b) in bl:                              # push it, if the square beyond is open floor
                c2 = (a + dx, b + dy)
                if not m.inside(*c2) or m.coll(*c2) or c2 in solid or c2 in bl or m.beh(*c2) in WATER or m.beh(*c2) in JUMP:
                    continue
                nbl = (bl - {(a, b)}) | {c2}
                nxt = ((x, y), z, nbl, 'push')            # Gen 3: the boulder moves, the player stays
            elif beh in JUMP:
                if JUMP[beh] != (dx, dy):
                    continue
                a2, b2 = a + dx, b + dy
                if not m.inside(a2, b2) or m.coll(a2, b2) or (a2, b2) in solid:
                    continue
                e2 = m.elev(a2, b2)
                nxt = ((a2, b2), e2 if e2 not in (0, 15) else z, bl, 'jump')
            elif m.coll(a, b) or beh in WATER:
                continue
            else:
                e = m.elev(a, b)
                if e not in (0, 15) and z not in (0, 15) and e != z:
                    continue
                nxt = ((a, b), e if e not in (0, 15) else z, bl, 'step')
            key = nxt[:3]
            if key in prev:
                continue
            prev[key] = (st, name, nxt[3])
            q.append(key)
    if end is None:
        return None
    out, st = [], end
    while prev[st]:
        p, name, kind = prev[st]
        out.append((name, st[0], kind))
        st = p
    return out[::-1]


class Game(ES.Game):
    def boot(self):
        e = self.e
        e.frames(400)
        e.press('START', after=120)
        e.press('SELECT', after=400)
        self.idle()

    def setflag(self, fid, on=True):
        a = self.sb1() + 0x1270 + fid // 8
        v = self.e.r8(a)
        self.e.w8(a, v | 1 << (fid % 8) if on else v & ~(1 << (fid % 8)))

    def where(self):
        x, y, g, n = self.pos()
        return x, y, (g, n)

    def go(self, folder, warp=0):
        ES.GROUP, n = GROUP_OF[folder]
        ES.NUM = {folder: n}
        self.warp(folder, warp)
        self.wait(30)
        return self.where()

    def walk(self, folder, goal, edge=None, boulders=None, tries=5):
        """walk to goal (a square, or off the north edge); True on arrival, or on leaving the map"""
        m = Map(folder)
        here = GROUP_OF[folder]
        self.setflag(DEF('FLAG_SYS_USE_STRENGTH'))       # every warp clears it (Overworld_ResetStateAfterWarp)
        bl = frozenset(boulders if boulders is not None else m.solid_objects()[1])
        for _ in range(tries):
            x, y, mp = self.where()
            if mp != here:
                return True
            if (x, y) == goal:
                return True
            path = bfs(m, (x, y), goal, bl, edge)
            if path is None:
                log(False, '%s: no way from %s to %s' % (folder, (x, y), goal or edge))
                return False
            for name, sq, kind in path:
                if kind == 'push':                        # the game moves the boulder on: so does our model
                    dx, dy = {v: k for k, v in D.items()}[name]
                    b0 = (sq[0] + dx, sq[1] + dy)
                    self.e.press(name, hold=10, after=90)
                    self.idle()
                    bl = (bl - {b0}) | {(b0[0] + dx, b0[1] + dy)}
                    continue
                for _t in range(6):
                    self.e.press(name, hold=16 if kind == 'step' else 10, after=8 if kind == 'step' else 40)
                    x, y, mp = self.where()
                    if mp != here or (x, y) == sq:
                        break
                    self.wait(24)
                if mp != here:
                    return True
                if (x, y) != sq:
                    break                                 # something stood in the way: plan again from here
            else:
                if self.where()[:2] == goal:
                    return True
        return self.where()[:2] == goal or self.where()[2] != here

    def take_warp(self, folder, sq, dest):
        """walk onto a warp square (pressing DOWN on an exit arrow) and arrive in dest"""
        m = Map(folder)
        ok = self.walk(folder, sq)
        if self.where()[2] == GROUP_OF[folder] and m.beh(*sq) == SOUTH_ARROW:
            self.e.press('DOWN', hold=16, after=20)
        self.wait(150)
        self.idle()
        arrived = self.where()[2] == GROUP_OF[dest]
        log(arrived, '%s %s -> %s (now at %s)' % (folder, sq, dest, self.where()))
        return arrived

    def over_the_top(self):
        """from anywhere on the Upper Face's top, up over the edge onto the Summit"""
        self.walk('MtBatok_UpperFace', None, edge='N')
        for _ in range(4):
            if self.where()[2] == GROUP_OF['MtBatok_Summit']:
                break
            self.e.press('UP', hold=16, after=30)
        self.wait(40)
        return self.where()[2] == GROUP_OF['MtBatok_Summit']

    def text_after_a(self, presses=12):
        self.press('A', after=40)
        seen = []
        for _ in range(presses):
            seen.append(self.text())
            if not self.busy():
                break
            self.press('A', after=40)
        return ' | '.join(dict.fromkeys(s.replace('\n', ' ') for s in seen if s))

    def in_battle(self):
        return self.e.r32(self.e.sym('gMain') + 4) & ~1 == self.e.sym('BattleMainCB2') & ~1     # gMain.callback2


def setup(g):
    g.boot()
    for i in range(1, 9):
        g.setflag(DEF('FLAG_BADGE0%d_GET' % i))
    g.setflag(DEF('FLAG_SYS_USE_STRENGTH'))
    for t in json.load(open(os.path.join(HERE, 'staged', 'trainers.json'))):
        g.setflag(DEF('TRAINER_FLAGS_START') + DEF(t['define']))
    g.e.w8('sWildEncountersDisabled', 1)


def t_west(g):
    g.go('MtBatok_1F', 0)
    g.take_warp('MtBatok_1F', (32, 11), 'MtBatok_2F')
    g.take_warp('MtBatok_2F', (10, 20), 'MtBatok_3F')
    g.take_warp('MtBatok_3F', (29, 26), 'FaberTown')
    g.shot('west_faber')


def t_east(g):
    g.go('MtBatok_East_1F', 0)
    g.take_warp('MtBatok_East_1F', (12, 11), 'MtBatok_East_2F')
    g.shot('east_2f_in')
    ok = g.take_warp('MtBatok_East_2F', (35, 3), 'MtBatok_East_3F')
    if not ok:
        g.shot('east_2f_stuck')
        return
    g.shot('east_3f_in')
    if not g.take_warp('MtBatok_East_3F', (8, 9), 'MtBatok_LowerFace'):
        return
    g.shot('lower_face_in')
    if not g.take_warp('MtBatok_LowerFace', (20, 4), 'MtBatok_East_4F'):
        return
    if not g.take_warp('MtBatok_East_4F', (5, 2), 'MtBatok_UpperFace'):
        return
    g.shot('upper_face_in')
    g.take_warp('MtBatok_UpperFace', (8, 22), 'MtBatok_Crevice')
    g.take_warp('MtBatok_Crevice', (6, 5), 'MtBatok_UpperFace')
    g.take_warp('MtBatok_UpperFace', (24, 16), 'MtBatok_Crevice')
    g.take_warp('MtBatok_Crevice', (21, 5), 'MtBatok_UpperFace')
    g.shot('upper_face_top')
    on = g.over_the_top()
    log(on, 'over the Upper Face\'s top edge onto the Summit (now at %s)' % (g.where(),))
    g.shot('summit')


def t_rock(g):
    g.go('MtBatok_UpperFace', 4)
    g.walk('MtBatok_UpperFace', (30, 11))
    g.e.press('UP', hold=2, after=10)
    t = g.text_after_a()
    log('white rock' in t.lower(), 'the White Rock: "%s"' % t)
    g.shot('white_rock')


def t_meru(g):
    tid = DEF('TRAINER_FLAGS_START') + DEF('TRAINER_MERU_SUMMIT')
    g.setflag(tid, False)
    g.go('MtBatok_UpperFace', 4)
    g.over_the_top()
    g.walk('MtBatok_Summit', (14, 7))
    g.e.press('UP', hold=2, after=10)
    g.press('A', after=40)
    seen = []
    for _ in range(40):
        seen.append(g.text().replace('\n', ' '))
        if g.in_battle():
            break
        g.press('A', after=40)
    for _ in range(20):
        if g.in_battle():
            break
        g.wait(30)
    g.wait(200)
    raw = g.e.read(g.e.sym('gTrainerBattleParameter'), 8)
    ids = [struct.unpack_from('<H', raw, i)[0] for i in (2, 4, 6)]
    log(DEF('TRAINER_MERU_SUMMIT') in ids, 'the battle is TRAINER_MERU_SUMMIT (%s)' % ids)
    log(g.in_battle(), 'Meru talks, then battles: %s' % ' | '.join(dict.fromkeys(s for s in seen if s))[:200])
    g.shot('meru_battle')


def t_meru_after(g):
    g.go('MtBatok_UpperFace', 4)
    g.over_the_top()
    g.walk('MtBatok_Summit', (14, 7))
    g.e.press('UP', hold=2, after=10)
    t = g.text_after_a(20)
    got = g.flag(DEF('FLAG_RECEIVED_BLACK_BELT_BATOK'))
    log(got and 'Black Belt' in t, 'after the battle: the Black Belt (flag %s): %s' % (got, t[:200]))
    g.e.press('UP', hold=2, after=10)
    t2 = g.text_after_a(10)
    log('pools' in t2 and 'Black Belt' not in t2, 'then only the pools: %s' % t2[:160])


def t_trainer(g):
    tid = DEF('TRAINER_BALA_BATOK')
    g.setflag(DEF('TRAINER_FLAGS_START') + tid, False)
    g.go('MtBatok_East_3F', 1)
    m = Map('MtBatok_East_3F')
    o = next(o for o in m.j['object_events'] if o['script'].endswith('Bala'))
    n = int(o['trainer_sight_or_berry_tree_id'])
    dx, dy = {'DOWN': (0, 1), 'UP': (0, -1), 'LEFT': (-1, 0), 'RIGHT': (1, 0)}[o['movement_type'].split('_')[-1]]
    spot = (o['x'] + dx * n, o['y'] + dy * n)
    g.walk('MtBatok_East_3F', spot)
    for _ in range(30):
        if g.in_battle():
            break
        g.press('A', after=30)
    g.wait(120)
    raw = g.e.read(g.e.sym('gTrainerBattleParameter'), 8)
    ids = [struct.unpack_from('<H', raw, i)[0] for i in (2, 4, 6)]
    log(g.in_battle() and tid in ids, 'Bala sees the player from %s and battles (trainer %d in %s)' % (spot, tid, ids))
    g.shot('bala')


def t_wild(g):
    g.go('MtBatok_LowerFace', 0)
    g.e.w8('sWildEncountersDisabled', 0)
    m = Map('MtBatok_LowerFace')
    grass = [(x, y) for y in range(m.h) for x in range(m.w) if m.beh(x, y) == 0x02]
    x0, y0, _ = g.where()
    spot = min(grass, key=lambda p: abs(p[0] - x0) + abs(p[1] - y0))
    g.walk('MtBatok_LowerFace', spot)
    for i in range(80):
        if g.in_battle():
            break
        g.e.press('LEFT' if i % 2 else 'RIGHT', hold=16, after=8)
    g.wait(300)
    log(g.in_battle(), 'grass on the Lower Face: a wild battle starts')
    g.shot('wild')


TESTS = dict(west=t_west, east=t_east, rock=t_rock, meru=t_meru, trainer=t_trainer, wild=t_wild)


def main():
    rom = sys.argv[1]
    names = sys.argv[2:] or ['west', 'east', 'rock', 'meru_after', 'meru', 'trainer', 'wild']
    for n in names:
        g = Game(rom)
        try:
            setup(g)
            if n == 'meru_after':
                t_meru_after(g)
            else:
                TESTS[n](g)
        finally:
            g.e.close()
    bad = [w for ok, w in ES.RESULTS if not ok]
    print('%d checks, %d failed' % (len(ES.RESULTS), len(bad)))
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
