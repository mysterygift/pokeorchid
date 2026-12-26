"""G19 headless proof: walk Mt. Batok all the way up in the built game (mGBA, dev_scripts/mgba_headless).

Build a harness ROM first in an APFS clone, with four harness-only patches:
  - src/main.c's gHarnessKeys (key input);
  - MonKnowsMove says yes to MOVE_SURF and MOVE_WATERFALL;
  - NewGameInitData gives a Lv 50 Lapras;
  - ReadFlash reads a save embedded at 0x09FDF010 when 0x09FDF000 holds 'VRAH'.
Then:

    G19_RUNNER=<runner on a free port> G19_PORT=<port> <venv python> -B dev_scripts/g19_batok/plan_a/play.py <dir>/h [tests]

A quickstart new game, with every Badge, Strength in use (FLAG_SYS_USE_STRENGTH) and all 34 Trainers marked beaten so they
don't stop the walk. Wild Pokemon are switched off while walking (sWildEncountersDisabled) and back on for one grass check.
  west     Faber's side: 1F, 2F and 3F's ways through, warp to warp
  east     East 1F (no Strength), East 2F to its new ladder (pushing the boulders), then East 3F, the Lower Face, East 4F,
           the Upper Face by both Crevice tunnels and up over the edge onto the Summit
  r302     Route 302's cave mouth, the west side, across Faber Town to East 2F's door, and up to the Summit
  r307     Route 307 into East 1F, and up to the Summit
  faber    Faber Town to the Summit
  side     every piece of land only Surf or Waterfall reaches (side_rooms), in and back out by warp 0; side:<map> for one
  rock     the White Rock in the Upper Face's nook
  meru, meru_after   Meru talks and starts the battle; after a win, a Black Belt once, then the pools
  trainer, TRAINER_<NAME>   a Trainer spots the player and starts the right battle
  wild     grass on the Lower Face starts a wild battle
  newsave  a save made since G19 inside 1F continues where it was made
  oldsave=<bank-0 dump>,<map>,<x>,<y>   a save made in the old ROM: Continue loads it, the rescue in CB2_ContinueSavedGame
           stands the player on open floor at the cave's warp 0, and the walk goes on (make the dump by saving twice in
           the old ROM and reading 0x0E000000, 64 KB: slot A)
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


_TS = {}
for _f in open(os.path.join(WT, 'src/data/tilesets/headers.h')).read().split('const struct Tileset ')[1:]:
    _m = re.search(r'\.metatileAttributes = (\w+)', _f)
    _TS[_f.split(' ')[0]] = _m.group(1) if _m else None
_ATTRS = dict(re.findall(r'const u16 (gMetatileAttributes_\w+)\[\] = INCBIN_U16\("([^"]+)"\)',
                         open(os.path.join(WT, 'src/data/tilesets/metatiles.h')).read()))


class _Attr(dict):
    def __missing__(self, ts):                            # any tileset's attributes, from the game's own headers
        self[ts] = attrs(_ATTRS[_TS[ts]])
        return self[ts]


ATTR = _Attr()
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
        return (self.a1[t] if t < 0x200 else self.a2[t - 0x200] if t - 0x200 < len(self.a2) else 0) & 0xFF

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


FISHABLE = {0x10, 0x11, 0x12, 0x15}                     # Surf starts only on these (MetatileBehavior_IsSurfableFishableWater)
FALL = 0x13


def bfs(m, start, goal, boulders=frozenset(), edge=None, water=False, surfing=False, explore=False, fixed=frozenset()):
    """moves from start to goal (or off the edge 'N'): ledges, heights, one-way walls, objects; Strength pushes boulders one
    square (the player stays). water: Surf on from height 3 onto pond/deep/ocean water, off onto a height-3 square,
    waterfalls push you down, A at one's foot climbs it (Waterfall). Steps: (direction, square after, kind), kind one of
    step, jump, push, surf (A to get on), fall (A to climb). explore: the dict of every state reached instead. fixed:
    more solid squares (boulders left where they stand)."""
    solid = m.solid_objects()[0] | set(fixed)
    z0 = m.elev(*start)
    s0 = (start, z0 if z0 not in (0, 15) else (1 if surfing else 3), surfing, frozenset(boulders))
    prev = {s0: None}
    q = deque([s0])
    end = None

    def slide(a, b):                                      # a waterfall carries you down to its foot
        while m.inside(a, b + 1) and m.beh(a, b) == FALL:
            b += 1
        return a, b

    while q:
        st = q.popleft()
        (x, y), z, sf, bl = st
        if not explore and ((x, y) == goal or (edge == 'N' and y == 0)):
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
            e = m.elev(a, b)
            mismatch = e not in (0, 15) and z not in (0, 15) and e != z
            if sf:
                if m.coll(a, b):
                    continue
                if beh in WATER and not mismatch:
                    if beh == FALL and dy == -1:
                        top = (a, b)
                        while m.inside(top[0], top[1] - 1) and m.beh(*top) == FALL:
                            top = (top[0], top[1] - 1)
                        if m.beh(*top) == FALL or m.coll(*top):
                            continue
                        nxt = (top, z, True, bl, 'fall')
                    elif beh == FALL:
                        nxt = (slide(a, b), z, True, bl, 'step')
                    else:
                        nxt = ((a, b), z, True, bl, 'step')
                elif beh not in WATER and mismatch and e == 3:
                    nxt = ((a, b), 3, False, bl, 'step')  # off onto the shore
                elif beh not in WATER and not mismatch and beh not in JUMP:
                    nxt = ((a, b), z, False, bl, 'step')
                else:
                    continue
            elif (a, b) in bl:                            # push it, if the square beyond is open floor
                c2 = (a + dx, b + dy)
                if not m.inside(*c2) or m.coll(*c2) or c2 in solid or c2 in bl or m.beh(*c2) in WATER or m.beh(*c2) in JUMP:
                    continue
                nbl = (bl - {(a, b)}) | {c2}
                nxt = ((x, y), z, False, nbl, 'push')     # Gen 3: the boulder moves, the player stays
            elif beh in JUMP:
                if JUMP[beh] != (dx, dy):
                    continue
                a2, b2 = a + dx, b + dy
                if not m.inside(a2, b2) or m.coll(a2, b2) or (a2, b2) in solid:
                    continue
                e2 = m.elev(a2, b2)
                nxt = ((a2, b2), e2 if e2 not in (0, 15) else z, False, bl, 'jump')
            elif beh in WATER:
                if not (water and beh in FISHABLE and z == 3 and mismatch and not m.coll(a, b)):
                    continue
                nxt = ((a, b), e, True, bl, 'surf')
            elif m.coll(a, b):
                continue
            else:
                if mismatch:
                    continue
                nxt = ((a, b), e if e not in (0, 15) else z, False, bl, 'step')
            key = nxt[:4]
            if key in prev:
                continue
            prev[key] = (st, name, nxt[4])
            q.append(key)
    if explore:
        return prev
    if end is None:
        return None
    out, st = [], end
    while prev[st]:
        p, name, kind = prev[st]
        out.append((name, st[0], kind))
        st = p
    return out[::-1]


def side_rooms(folder):
    """land a player reaches from the map's joins only with Surf or Waterfall (boulders left where they stand), as
    connected pieces: [(squares, items beside them)]"""
    m = Map(folder)
    fixed = m.solid_objects()[1]
    starts = [(w['x'], w['y']) for w in m.j['warp_events']]
    if not starts:
        starts = [(x, m.h - 1) for x in range(m.w) if not m.coll(x, m.h - 1)][:1]

    def land(water):
        out = set()
        for s0 in starts:
            out |= {st[0] for st in bfs(m, s0, None, water=water, explore=True, fixed=fixed) if not st[2]}
        return out
    left = land(True) - land(False)
    items = [(o['x'], o['y']) for o in m.j['object_events'] if 'ITEM' in o['graphics_id']]
    out = []
    while left:
        s0 = min(left)
        left.remove(s0)
        piece, q = {s0}, deque([s0])
        while q:
            x, y = q.popleft()
            for dx, dy in D:
                t = (x + dx, y + dy)
                if t in left:
                    left.remove(t)
                    piece.add(t)
                    q.append(t)
        out.append((sorted(piece), [i for i in items if any(abs(i[0] - x) + abs(i[1] - y) == 1 for x, y in piece)]))
    return out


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

    def surfing(self):
        return bool(self.e.r8('gPlayerAvatar') & 8)       # PLAYER_AVATAR_FLAG_SURFING

    def walk(self, folder, goal, edge=None, boulders=None, tries=5, water=False):
        """walk to goal (a square, or off the north edge); True on arrival, or on leaving the map. water: Surf and
        Waterfall too"""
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
            warps = {(w['x'], w['y']) for w in m.j['warp_events']} - {goal, (x, y)}     # never step on another warp
            path = bfs(m, (x, y), goal, bl, edge, water=water, surfing=self.surfing(), fixed=warps)
            if path is None:
                log(False, '%s: no way from %s to %s' % (folder, (x, y), goal or edge))
                return False
            for name, sq, kind in path:
                if kind == 'push':                        # the game moves the boulder on: so does our model
                    dx, dy = {v: k for k, v in D.items()}[name]
                    b0 = (sq[0] + dx, sq[1] + dy)
                    self.setflag(DEF('FLAG_SYS_USE_STRENGTH'))   # the warp's reset can land after we first set it
                    self.e.press(name, hold=10, after=90)
                    self.idle()
                    bl = (bl - {b0}) | {(b0[0] + dx, b0[1] + dy)}
                    continue
                if kind in ('surf', 'fall'):                  # face it, A, then yes to "Want to use ...?"
                    self.e.press(name, hold=2, after=12)
                    for _t in range(12):
                        self.e.press('A', after=50)
                        if self.where()[:2] == sq or (kind == 'surf' and self.surfing() and self.where()[:2] != (x, y)):
                            break
                    for _t in range(40):
                        if self.where()[:2] == sq and not self.busy():
                            break
                        self.wait(20)
                    self.idle()
                    x, y, mp = self.where()
                    if (x, y) != sq:
                        break
                    continue
                for _t in range(6):
                    if kind == 'step' and self.surfing():         # twice walking speed: a short press is one square
                        self.e.press(name, hold=4, after=14)
                    else:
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

    def take_warp(self, folder, sq, dest, water=False):
        """walk onto a warp square (pressing DOWN on an exit arrow) and arrive in dest"""
        m = Map(folder)
        if self.where()[:2] == sq and self.where()[2] == GROUP_OF[folder]:   # standing on it: step off first
            for (dx, dy), name in D.items():
                a, b = sq[0] + dx, sq[1] + dy
                if m.inside(a, b) and not m.coll(a, b) and m.beh(a, b) not in WATER and m.beh(a, b) not in JUMP:
                    self.e.press(name, hold=16, after=20)
                    self.wait(20)
                    if self.where()[:2] != sq:
                        break
        ok = self.walk(folder, sq, water=water)
        if self.where()[2] == GROUP_OF[folder] and m.beh(*sq) == SOUTH_ARROW:
            self.e.press('DOWN', hold=16, after=20)
        self.wait(150)
        self.idle()
        arrived = self.where()[2] == GROUP_OF[dest]
        log(arrived, '%s %s -> %s (now at %s)' % (folder, sq, dest, self.where()))
        return arrived

    def save_game(self):
        """Start menu > SAVE > yes (and yes to overwrite); True once the game says it saved"""
        self.e.press('START', after=40)
        for _ in range(10):
            n = self.e.r8('sNumStartMenuActions')
            acts = self.e.read(self.e.sym('sCurrentStartMenuActions'), n)
            if acts[self.e.r8('sStartMenuCursorPos')] == 5:        # MENU_ACTION_SAVE
                break
            self.e.press('DOWN', after=10)
        self.e.press('A', after=60)
        said = ''
        for _ in range(40):
            said += ' ' + self.text().replace('\n', ' ')
            if 'saved the game' in said.lower():
                break
            self.e.press('A', after=60)
        self.idle()
        return 'saved the game' in said.lower()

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
    setup_flags(g)


def setup_flags(g):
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


def climb(g):
    """from anywhere in East 2F, up to the Summit: the boulders, the new floors, both Faces and Crevice tunnels"""
    ok = g.take_warp('MtBatok_East_2F', (35, 3), 'MtBatok_East_3F')
    if not ok:
        g.shot('east_2f_stuck')
        return False
    g.shot('east_3f_in')
    if not g.take_warp('MtBatok_East_3F', (8, 9), 'MtBatok_LowerFace'):
        return False
    g.shot('lower_face_in')
    if not g.take_warp('MtBatok_LowerFace', (20, 4), 'MtBatok_East_4F'):
        return False
    if not g.take_warp('MtBatok_East_4F', (5, 2), 'MtBatok_UpperFace'):
        return False
    g.shot('upper_face_in')
    g.take_warp('MtBatok_UpperFace', (8, 22), 'MtBatok_Crevice')
    g.take_warp('MtBatok_Crevice', (6, 5), 'MtBatok_UpperFace')
    g.take_warp('MtBatok_UpperFace', (24, 16), 'MtBatok_Crevice')
    g.take_warp('MtBatok_Crevice', (21, 5), 'MtBatok_UpperFace')
    g.shot('upper_face_top')
    on = g.over_the_top()
    log(on, 'over the Upper Face\'s top edge onto the Summit (now at %s)' % (g.where(),))
    g.shot('summit')
    return on


def t_east(g):
    g.go('MtBatok_East_1F', 0)
    g.take_warp('MtBatok_East_1F', (12, 11), 'MtBatok_East_2F')
    g.shot('east_2f_in')
    climb(g)


def t_r302(g):
    """Route 302's cave mouth, the west side's three floors to Faber Town, across town to East 2F's door, and up"""
    g.go('Route302', 0)
    log(g.take_warp('Route302', (80, 14), 'MtBatok_1F'), 'from Route 302 into 1F')
    g.take_warp('MtBatok_1F', (32, 11), 'MtBatok_2F')
    g.take_warp('MtBatok_2F', (10, 20), 'MtBatok_3F')
    g.take_warp('MtBatok_3F', (29, 26), 'FaberTown')
    if g.take_warp('FaberTown', (33, 20), 'MtBatok_East_2F'):
        log(climb(g), 'Route 302 to the Summit')


def t_r307(g):
    g.go('Route307', 0)
    log(g.take_warp('Route307', (18, 5), 'MtBatok_East_1F'), 'from Route 307 into East 1F')
    g.take_warp('MtBatok_East_1F', (12, 11), 'MtBatok_East_2F')
    log(climb(g), 'Route 307 to the Summit')


def t_faber(g):
    g.go('FaberTown', 0)
    if g.take_warp('FaberTown', (33, 20), 'MtBatok_East_2F'):
        log(climb(g), 'Faber Town to the Summit')


MAPS_BY_ID = {}
for _f in GROUP_OF:
    _p = os.path.join(WT, 'data/maps', _f, 'map.json')
    if os.path.exists(_p):
        MAPS_BY_ID[json.load(open(_p))['id']] = _f


def t_side(g, only=None):
    """every piece of land only Surf or Waterfall reaches: in (beside its item, if it has one), then back out by warp 0"""
    for folder in only or ['MtBatok_1F', 'MtBatok_2F', 'MtBatok_3F', 'MtBatok_East_1F', 'MtBatok_East_2F', 'MtBatok_East_3F',
                           'MtBatok_LowerFace', 'MtBatok_UpperFace']:
        m = Map(folder)
        w0 = m.j['warp_events'][0]
        out = MAPS_BY_ID[w0['dest_map']]
        for piece, items in side_rooms(folder):
            target = next((sq for sq in piece if items and any(abs(sq[0] - i[0]) + abs(sq[1] - i[1]) == 1 for i in items)),
                          piece[len(piece) // 2])
            g.go(folder, 0)
            g.walk(folder, target, water=True)
            there = g.where()[:2] == target and g.where()[2] == GROUP_OF[folder]
            log(there, '%s: into the side room at %s (%d squares%s) by Surf/Waterfall'
                % (folder, target, len(piece), ', item at %s' % (items[0],) if items else ''))
            g.shot('side_%s_%d_%d' % (folder, target[0], target[1]))
            if there:
                log(g.take_warp(folder, (w0['x'], w0['y']), out, water=True), '%s: and back out from %s' % (folder, target))


def trainer_battle(g, define):
    """walk into one Trainer's sight; the right battle starts"""
    t = next(t for t in json.load(open(os.path.join(HERE, 'staged', 'trainers.json'))) if t['define'] == define)
    tid = DEF(define)
    g.setflag(DEF('TRAINER_FLAGS_START') + tid, False)
    folder = t['map']
    m = Map(folder)
    o = next(o for o in m.j['object_events'] if (o['x'], o['y']) == (t['x'], t['y']))
    n = int(o['trainer_sight_or_berry_tree_id'])
    dx, dy = {'DOWN': (0, 1), 'UP': (0, -1), 'LEFT': (-1, 0), 'RIGHT': (1, 0)}[o['movement_type'].split('_')[-1]]
    spot = next(sq for sq in ((o['x'] + dx * k, o['y'] + dy * k) for k in range(n, 0, -1))
                if m.inside(*sq) and not m.coll(*sq))
    ws = [(w['x'], w['y']) for w in m.j['warp_events']]
    start = next(i for i, w in enumerate(ws) if bfs(m, w, spot, m.solid_objects()[1], fixed=set(ws) - {w}) is not None)
    g.go(folder, start)
    g.walk(folder, spot)
    for _ in range(30):
        if g.in_battle():
            break
        g.press('A', after=30)
    g.wait(120)
    raw = g.e.read(g.e.sym('gTrainerBattleParameter'), 8)
    ids = [struct.unpack_from('<H', raw, i)[0] for i in (2, 4, 6)]
    log(g.in_battle() and tid in ids, '%s (%s, %s) sees the player from %s and battles' % (t['name'], t['trainer_class'], folder, spot))
    g.shot('trainer_%s' % t['name'])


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
    trainer_battle(g, 'TRAINER_BALA_BATOK')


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


def oldsave_rom(rom, bank0, out):
    """a copy of the harness ROM <rom>.gba with a save embedded for the harness ReadFlash (magic 'VRAH' at 0x1FDF000, the
    save from 0x1FDF010, as harness_build.sh). bank0: the first 64 KB of flash dumped from the old ROM; only slot A (sectors 0-13) is kept, so
    the game sees one whole save and no broken second one"""
    data = bytearray(open(rom + '.gba', 'rb').read())
    sav = open(bank0, 'rb').read()[:14 * 0x1000] + b'\xff' * (0x20000 - 14 * 0x1000)
    off = 0x1FDF000
    assert all(b in (0x00, 0xFF) for b in data[off:off + 0x20010]), 'the save would overwrite the game'
    data[off:off + 4] = (0x48415256).to_bytes(4, 'little')
    data[off + 0x10:off + 0x10 + len(sav)] = sav
    open(out + '.gba', 'wb').write(data)
    if not os.path.exists(out + '.elf'):
        os.symlink(rom + '.elf', out + '.elf')


def t_oldsave(rom, bank0, folder, sq):
    """an old save, made in the cave before G19 with the player on sq, loads: Continue, the cave, open floor, a way out"""
    out = os.path.splitext(bank0)[0] + '_rom'
    oldsave_rom(rom, bank0, out)
    g = Game(out)
    try:
        e = g.e
        e.frames(400)
        e.press('START', after=120)                        # the title needs two
        e.press('START', after=300)
        e.press('A', after=300)                            # CONTINUE
        ow = e.sym('CB2_Overworld') & ~1
        for _ in range(60):
            if e.r32(e.sym('gMain') + 4) & ~1 == ow and not g.busy():
                break
            e.frames(30)
        x, y, mp = g.where()
        m = Map(folder)
        log(mp == GROUP_OF[folder], 'old save from %s %s: Continue loads it, in %s (now at %s)' % (folder, sq, folder, (x, y)))
        w0 = m.j['warp_events'][0]
        moved = (x, y) != sq
        log(not m.coll(x, y) and m.beh(x, y) not in WATER,
            '  the player stands on open floor%s' % (' (moved from %s to the cave\'s first warp)' % (sq,) if moved else ''))
        log(g.flag(DEF('FLAG_BATOK_RELAID_SEEN')) == 1, '  and the save is marked as seen the re-laid cave')
        g.shot('oldsave_%s' % folder)
        tgt = (m.j['warp_events'][1]['x'], m.j['warp_events'][1]['y'])
        dest = MAPS_BY_ID[m.j['warp_events'][1]['dest_map']]
        setup_flags(g)
        log(g.take_warp(folder, tgt, dest), '  and walks on to the next warp')
    finally:
        g.e.close()


SQ_NEWSAVE = (17, 24)                    # open floor in the middle of 1F


def t_newsave(g):
    """a save made inside a re-laid cave since G19 continues where it was made (the old-save rescue leaves it alone)"""
    g.go('MtBatok_1F', 0)
    g.walk('MtBatok_1F', SQ_NEWSAVE)
    here = g.where()
    log(g.save_game(), 'saved in 1F at %s' % (here[:2],))
    g.e.press('A', 'B', 'START', 'SELECT', hold=10, after=400)    # soft reset
    g.e.press('START', after=120)
    g.e.press('START', after=300)
    g.e.press('A', after=300)
    for _ in range(40):
        if g.e.r32(g.e.sym('gMain') + 4) & ~1 == g.e.sym('CB2_Overworld') & ~1 and not g.busy():
            break
        g.e.frames(30)
    log(g.where() == here, 'after a reset, Continue puts the player back on %s (now at %s)' % (here[:2], g.where()))


TESTS = dict(newsave=t_newsave, west=t_west, east=t_east, rock=t_rock, meru=t_meru, trainer=t_trainer, wild=t_wild, r302=t_r302, r307=t_r307,
             faber=t_faber, side=t_side)
TRAINER_TESTS = ['TRAINER_RAHIM', 'TRAINER_BALA_BATOK', 'TRAINER_DANIEL', 'TRAINER_GOH_BATOK']


def main():
    rom = sys.argv[1]
    names = sys.argv[2:] or (['west', 'east', 'r302', 'r307', 'faber', 'side', 'rock', 'meru_after', 'meru', 'wild', 'newsave']
                             + TRAINER_TESTS)
    for n in names:
        if n.startswith('oldsave='):                      # oldsave=<bank0 dump>,<folder>,<x>,<y>
            bank0, folder, x, y = n[8:].split(',')
            t_oldsave(rom, bank0, folder, (int(x), int(y)))
            continue
        g = Game(rom)
        try:
            setup(g)
            if n == 'meru_after':
                t_meru_after(g)
            elif n.startswith('TRAINER_'):
                trainer_battle(g, n)
            elif n.startswith('side:'):
                t_side(g, [n[5:]])
            else:
                TESTS[n](g)
        finally:
            g.e.close()
    bad = [w for ok, w in ES.RESULTS if not ok]
    print('%d checks, %d failed' % (len(ES.RESULTS), len(bad)))
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
