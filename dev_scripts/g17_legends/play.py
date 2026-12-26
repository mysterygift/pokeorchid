"""G17 headless proof (mGBA, dev_scripts/mgba_headless), on top of G19's walker (dev_scripts/g19_batok/plan_a/play.py).

Build a harness ROM in an APFS clone with two harness-only patches: src/main.c's gHarnessKeys (key input), and NewGameInitData
giving a Lv 100 Lapras and 20 Master Balls. Then:

    G19_RUNNER=<runner on a free port> G19_PORT=<port> G17_BUILT=<the clone> <venv python> -B dev_scripts/g17_legends/play.py <dir>/h [tests]

  tag       the Boardwalk's old woman: the gravel line until Lee, Choi and Pak are beaten, then the Wish Tag once, then the rock
  jirachi   the Tag, then the White Rock: the white flash, Jirachi floating down slowly, the battle; run, and it comes back;
            then a Master Ball catches it, and the rock is only a rock after
  fall      after the Sevii arc, arriving on Six Island: the meteorite comes down; Ruin Valley's notch is open and leads to the crater
  fall_rv   the same, arriving straight in Ruin Valley: the scene plays there and the rock splits
  crater    the puzzle (one wrong long walk sends it back, then the eleven touches the short way), the triangle breaks, Attack Form:
            Balls refused (R does nothing, FLAG_WILD_NO_CATCHING set), beaten -> Defense; run from Defense -> still Defense; leave
            and come back -> Defense waits; beaten -> Speed, refused, beaten -> Normal; a Master Ball catches it
Battles are won quickly: the foe's HP is set to 1 and Lapras's first move to Tackle. Screenshots go to $G17_SHOTS
(default: shots/ beside this file; don't commit them).
"""
import os
import struct
import sys
from collections import deque

HERE = os.path.dirname(os.path.abspath(__file__))
WT = os.path.abspath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, HERE)
import crater_map as C                # noqa: E402  (the triangle's squares and the mouth)
import crater2 as K                   # noqa: E402  (the crater as built: its collision)
import importlib.util                 # noqa: E402
_spec = importlib.util.spec_from_file_location('play19', os.path.join(WT, 'dev_scripts', 'g19_batok', 'plan_a', 'play.py'))
P19 = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(P19)

ES = P19.ES
ES.SHOTS = os.environ.get('G17_SHOTS', os.path.join(HERE, 'shots'))
log = ES.log
DEF = P19.DEF
GROUP_OF = P19.GROUP_OF
SYS = 0x860
OBJ_SIZE = 0x24
B_OUTCOME_WON, B_OUTCOME_RAN, B_OUTCOME_CAUGHT = 1, 4, 7
SPECIES = dict(JIRACHI=385, DEOXYS_NORMAL=386, DEOXYS_ATTACK=1054, DEOXYS_DEFENSE=1055, DEOXYS_SPEED=1056)
MOVE_TACKLE = 33
HP_OFF, MOVES_OFF, PP_OFF, MON_SIZE = 42, 12, 37, 0x8C


class LiveMap(P19.Map):
    """G19's map, with the squares the scripts change at run time (Ruin Valley's notch opens after the fall)"""
    LIVE = {'SixIsland_RuinValley': {(42, 29): (0x09F, 1), (42, 30): (0x0A7, 0)}}

    def __init__(self, folder):
        super().__init__(folder)
        self.c = list(self.c)
        if folder in self.LIVE and P19_LIVE_ON[0]:
            for (x, y), (block, coll) in self.LIVE[folder].items():
                i = y * self.w + x
                self.c[i] = block | coll << 10 | (self.c[i] & 0xF000)


P19_LIVE_ON = [False]          # set once the meteorite has fallen
P19.Map = LiveMap              # G19's walker plans with this


class Game(P19.Game):
    def var(self, vid):
        return struct.unpack('<H', self.e.read(self.sb1() + 0x139C + (vid - 0x4000) * 2, 2))[0]

    def objects(self):
        raw = self.e.read(self.e.sym('gObjectEvents'), OBJ_SIZE * 16)
        out = {}
        for i in range(16):
            o = raw[i * OBJ_SIZE:(i + 1) * OBJ_SIZE]
            if o[0] & 1:
                x, y = struct.unpack_from('<hh', o, 0x10)
                out[o[8]] = (x - 7, y - 7, struct.unpack_from('<H', o, 4)[0], o[1] & 0x20)
        return out

    def task_on(self, name):
        raw = self.e.read(self.e.sym('gTasks'), 0x28 * 16)
        f = self.e.sym(name) & ~1
        return any(raw[i * 0x28 + 4] and struct.unpack_from('<I', raw, i * 0x28)[0] & ~1 == f for i in range(16))

    def yes(self, n=60):
        """A through the text until the YES/NO box is up, then YES"""
        for _ in range(n):
            if self.task_on('Task_HandleYesNoInput'):
                self.wait(10)
                self.press('A', after=4)
                return True
            self.press('A', after=30)
        return False

    def outcome(self):
        return self.e.r8('gBattleOutcome')

    def enemy_species(self):
        return struct.unpack('<H', self.e.read(self.e.sym('gBattleMons') + MON_SIZE, 2))[0]

    def wait_battle(self, n=40):
        for _ in range(n):
            if self.in_battle():
                return True
            self.press('A', after=30)
        return self.in_battle()

    def action_menu(self):
        """the player's action menu is up (FIGHT/BAG/POKEMON/RUN): the player controller's HandleInputChooseAction, the one
        right after OrchidActionCursorMove (three functions share the name), as dev_scripts/g7_palm_quests/play.py does"""
        return self.e.r32('gBattlerControllerFuncs') & ~1 == self.e.sym('OrchidActionCursorMove') + 0x3C

    def move_menu(self):
        return self.e.r32('gBattlerControllerFuncs') & ~1 == self.e.sym('HandleInputChooseMove') & ~1

    def to_menu(self, tries=200):
        for _ in range(tries):
            if self.action_menu():
                self.wait(10)
                return True
            if not self.in_battle():
                return False
            self.press('B', after=20)
        return False

    def weaken(self):
        b = self.e.sym('gBattleMons')
        self.e.w16(b + MON_SIZE + HP_OFF, 1)
        self.e.w16(b + MOVES_OFF, MOVE_TACKLE)
        self.e.w8(b + PP_OFF, 30)

    def end_battle(self, tries=200):
        """B through the closing text until the field is back"""
        for _ in range(tries):
            if not self.in_battle():
                break
            self.press('B', after=20)
        self.wait(120)

    def win(self):
        """foe at 1 HP, Lapras's first move Tackle, FIGHT, the first move"""
        for _ in range(4):
            if not self.to_menu():
                break
            self.weaken()
            self.e.w8('gActionSelectionCursor', 0)
            self.wait(4)
            self.press('A', after=40)
            for _ in range(20):
                if self.move_menu():
                    break
                self.wait(10)
            self.e.w8('gMoveSelectionCursor', 0)
            self.wait(4)
            self.press('A', after=60)
            for _ in range(60):
                if self.action_menu() or not self.in_battle():
                    break
                self.press('B', after=20)
            if not self.in_battle():
                break
        self.end_battle()

    def throw_r(self):
        """R at the action menu throws the last used Ball, when the game allows a throw"""
        self.to_menu()
        self.press('R', after=60)

    def run(self, tries=200):
        """Run, as dev_scripts/g7_palm_quests/play.py flees: whenever the action menu is up, cursor on Run and A; else B.
        The text seen on the way back to the field."""
        seen = []
        for _ in range(tries):
            if not self.in_battle():
                seen.append(self.text().replace('\n', ' '))
                if not self.busy():
                    break
            if self.action_menu():
                self.e.w8('gActionSelectionCursor', 3)
                self.wait(4)
                self.press('A', after=60)
            else:
                self.press('B', after=20)
        self.wait(60)
        return ' | '.join(dict.fromkeys(seen))

    def talk(self, folder, target, presses=20):
        """walk next to target, face it, A; the text seen"""
        m = P19.Map(folder)
        x0, y0, _ = self.where()
        best = None
        for (dx, dy), name in P19.D.items():
            sq = (target[0] - dx, target[1] - dy)
            if m.inside(*sq) and not m.coll(*sq):
                d = abs(sq[0] - x0) + abs(sq[1] - y0)
                if best is None or d < best[0]:
                    best = (d, sq, name)
        _, sq, name = best
        self.walk(folder, sq)
        self.e.press(name, hold=2, after=12)
        return self.text_after_a(presses)


def setup(g):
    P19.setup(g)


def save3_offset(expr):
    """a compile-time offset from the headers, as dev_scripts/g8_tycoons/play.py finds them"""
    import subprocess
    import tempfile
    src = '#include "global.h"\nchar a[(%s) + 1];\n' % expr
    with tempfile.TemporaryDirectory() as d:
        open(d + '/c.c', 'w').write(src)
        subprocess.run(('arm-none-eabi-gcc -iquote include -iquote . -Wno-trigraphs -DMODERN=1 -DTESTING=0 -DIS_FRLG=0 -DEMERALD '
                        '-std=gnu17 -mthumb -mabi=apcs-gnu -mtune=arm7tdmi -march=armv4t -fcommon -S -o %s/c.s %s/c.c' % (d, d)).split(),
                       cwd=os.environ.get('G17_BUILT', WT), check=True, capture_output=True)   # a built tree: generated headers
        for line in open(d + '/c.s'):
            if '.comm' in line:
                return int(line.split('.comm')[1].split(',')[1]) - 1


def set_casino(g, state):
    """the Juran casino's state (JURAN_CASINO_*): bits 25-27 of the allotment's u32 of bitfields after opinionsHeard"""
    a = g.e.r32('gSaveBlock3Ptr') + ((save3_offset('offsetof(struct SaveBlock3, allotment.opinionsHeard)') + 1 + 3) & ~3)
    v = g.e.r32(a)
    g.e.write(a, struct.pack('<I', (v & ~(7 << 25)) | state << 25))


def give_tycoons(g, lee=True, choi=True, pak=True):
    """G8's checks for each Tycoon gone for good: Lee flown (casino GONE), Choi finished, Pak's last battle won"""
    if lee:
        set_casino(g, 5)                                  # JURAN_CASINO_GONE (include/constants/juran_casino.h)
    if pak:
        g.setflag(DEF('TRAINER_FLAGS_START') + DEF('TRAINER_PAK_LAST'))
    if choi:
        g.setflag(DEF('FLAG_TYCOON_CHOI_FINISHED'))


def get_tag(g, check=True):
    g.go('ResortBoardwalk', 0)
    if check:
        t = g.talk('ResortBoardwalk', (41, 27))
        log('gravel' in t and not g.flag(DEF('FLAG_RECEIVED_WISH_TAG')), 'before the Tycoons are beaten: "%s"' % t[:90])
        give_tycoons(g, lee=False)
        g.setflag(DEF('TRAINER_FLAGS_START') + DEF('TRAINER_TYCOON_LEE'))   # beaten at Resort Gorgeous, but not yet flown
        t = g.talk('ResortBoardwalk', (41, 27))
        log('gravel' in t, 'Choi and Pak done, Lee beaten but the casino not yet gone: still the gravel line')
    give_tycoons(g)
    t = g.talk('ResortBoardwalk', (41, 27), 30)
    log(g.flag(DEF('FLAG_RECEIVED_WISH_TAG')) and 'Wish Tag' in t, 'all three beaten: the Wish Tag: "%s"' % t[:200])
    g.shot('g17_tag')
    if check:
        t = g.talk('ResortBoardwalk', (41, 27))
        log('white rock' in t and 'Take it' not in t, 'then only the rock: "%s"' % t[:90])


def white_rock(g, answer='A'):
    """at the rock: A, and yes; returns (white seen, Jirachi's path, in battle)"""
    g.go('MtBatok_UpperFace', 4)
    g.walk('MtBatok_UpperFace', (30, 11))
    g.e.press('UP', hold=2, after=10)
    g.press('A', after=40)
    said = [g.text().replace('\n', ' ')]
    asked = g.yes()
    said.append(g.text().replace('\n', ' ') if asked else '(no YES/NO box)')
    white, ys, shot_down = False, [], False
    g.most_white = 0
    for i in range(400):
        g.wait(2)
        io = g.e.read(g.e.sym('sGpuRegBuffer') + 0x50, 6)     # the field's fades are hardware ones: BLDCNT lighten, BLDY
                                                              # (BLDY can't be read back from the registers themselves)
        bldcnt, bldy = struct.unpack_from('<H', io, 0)[0], struct.unpack_from('<H', io, 4)[0] & 0x1F
        n = bldy if (bldcnt >> 6) & 3 == 2 else 0
        g.most_white = max(g.most_white, n)
        if n >= 16:
            if not white:
                g.shot('g17_jirachi_flash')
            white = True
        o = g.objects().get(9)
        if o:
            if not ys or ys[-1] != o[1]:
                ys.append(o[1])
            if o[1] == 7 and not shot_down:
                g.shot('g17_jirachi_down')
                shot_down = True
        if g.in_battle():
            break
    return ' | '.join(dict.fromkeys(said)), white, ys


def t_tag(g):
    get_tag(g)


def t_jirachi(g):
    get_tag(g, check=False)
    said, white, ys = white_rock(g)
    log('Tie it' in said, 'the rock asks about the Tag: "%s"' % said[:140])
    log(white, 'the screen flashes white (brightness %d of 16 at most)' % g.most_white)
    log(ys and ys[0] <= 4 and ys[-1] == 9 and len(ys) >= 5, 'Jirachi floats down, square by square: %s' % ys)
    g.wait_battle()
    g.wait(300)
    log(g.in_battle() and g.enemy_species() == SPECIES['JIRACHI'], 'the battle is with Jirachi (%d)' % g.enemy_species())
    g.shot('g17_jirachi_battle')
    t = g.run()
    log('floated up' in t and not g.flag(DEF('FLAG_CAUGHT_JIRACHI')) and 9 not in g.objects(),
        'ran: not caught, Jirachi gone for now ("%s")' % t[-100:])
    said, white, ys = white_rock(g)
    g.wait_battle()
    g.wait(300)
    log(white and ys and ys[-1] == 9 and g.enemy_species() == SPECIES['JIRACHI'], 'it comes back when the Tag is shown again (%s %s %d)' %
        (white, ys, g.enemy_species()))
    g.throw_r()
    g.end_battle()
    g.idle(60)
    log(g.flag(DEF('FLAG_CAUGHT_JIRACHI')), 'a Master Ball catches it (FLAG_CAUGHT_JIRACHI)')
    g.idle(60)
    g.e.press('UP', hold=2, after=10)
    t = g.text_after_a(6)
    log('warm' in t and 'Tie it' not in t, 'after the catch the rock is only a rock: "%s"' % t[:80])


def to_ruin_valley(g):
    """into Ruin Valley by the crack (warp 1; warp 0 is the Dotted Hole, with the scientist in front), and a step down
    into the Sun Stone corner. The corner is behind Strength boulders, as in FRLG; reach.py covers the way there."""
    g.go('SixIsland_RuinValley', 1)
    g.idle()
    g.e.press('DOWN', hold=16, after=30)
    g.idle()


def open_crack(g):
    lay = g.e.sym('gBackupMapLayout')
    w = g.e.r32(lay)
    ptr = g.e.r32(lay + 8)
    v = lambda x, y: struct.unpack('<H', g.e.read(ptr + ((x + 7) + (y + 7) * w) * 2, 2))[0]
    return v(42, 29) & 0x3FF, v(42, 30) & 0x3FF, (v(42, 30) >> 10) & 3


def t_fall(g):
    g.go('SixIsland_RuinValley', 0)                         # (on the Dotted Hole: just to look)
    log(open_crack(g)[1] == 0x0A9 and open_crack(g)[2], 'before: the notch is shut %s' % (open_crack(g),))
    g.setflag(SYS + 0x9C)                                    # FLAG_SEVII_ARC_FINISHED
    g.go('SixIsland', 0)
    said = []
    for _ in range(40):
        said.append(g.text().replace('\n', ' '))
        if not g.busy() and g.flag(DEF('FLAG_METEORITE_FELL')):
            break
        g.press('A', after=30)
    log(g.flag(DEF('FLAG_METEORITE_FELL')) and any('Ruin Valley' in s for s in said),
        'arriving on Six Island: the meteorite comes down: "%s"' % [s for s in said if 'Ruin' in s][:1])
    P19_LIVE_ON[0] = True
    to_ruin_valley(g)
    log(open_crack(g) == (0x09F, 0x0A7, 0), 'Ruin Valley: the notch is open %s' % (open_crack(g),))
    g.shot('g17_ruin_valley_open')
    ok = g.take_warp('SixIsland_RuinValley', (42, 30), 'SixIsland_MeteorCrater')
    x, y, mp = g.where()
    log(ok and (x, y) == (C.MOUTH[0], C.MOUTH[1] + 1), 'through the crack into the crater, at %s' % ((x, y),))
    g.shot('g17_crater_arrive')
    ok = g.take_warp('SixIsland_MeteorCrater', C.MOUTH, 'SixIsland_RuinValley')
    log(ok and g.where()[:2] in ((42, 30), (42, 31)), 'and back out to Ruin Valley at %s' % (g.where()[:2],))


def t_fall_rv(g):
    g.setflag(SYS + 0x9C)
    g.go('SixIsland_RuinValley', 0)
    said = []
    for _ in range(40):
        said.append(g.text().replace('\n', ' '))
        if not g.busy() and g.flag(DEF('FLAG_METEORITE_FELL')):
            break
        g.press('A', after=30)
    P19_LIVE_ON[0] = True
    log(g.flag(DEF('FLAG_METEORITE_FELL')) and any('south-east' in s for s in said), 'arriving in Ruin Valley first: "%s"' %
        [s for s in said if 'south' in s][:1])
    log(open_crack(g) == (0x09F, 0x0A7, 0), 'the rock splits there and then %s' % (open_crack(g),))


# ------------------------------------------------------------------ the puzzle
def route(start, goal, rock):
    """shortest walk on the crater's floor round the triangle"""
    solid = K.solid() | {rock}
    q, seen = deque([(start, [])]), {start}
    while q:
        (x, y), p = q.popleft()
        if (x, y) == goal:
            return p
        for (dx, dy), name in P19.D.items():
            n = (x + dx, y + dy)
            if n not in seen and n not in solid:
                seen.add(n)
                q.append((n, p + [name]))


LIMITS = [4, 8, 8, 8, 4, 4, 4, 6, 3, 3]        # sStoneMaxStepCounts: the steps allowed to reach each next square


def sides(rock):
    return [((rock[0] - dx, rock[1] - dy), name) for (dx, dy), name in P19.D.items()]


def plan(start):
    """the side to touch each square from: the shortest walk that keeps every step limit (start: where you stand)"""
    S = C.SPOTS
    best = {sq: (len(p), [sq]) for sq, _ in sides(S[0]) for p in [route(start, sq, S[0])] if p is not None}
    for i in range(1, len(S)):
        nxt = {}
        for here, (cost, path) in best.items():
            for sq, _ in sides(S[i]):
                p = route(here, sq, S[i])
                if p is not None and len(p) <= LIMITS[i - 1] and (sq not in nxt or cost + len(p) < nxt[sq][0]):
                    nxt[sq] = (cost + len(p), path + [sq])
        best = nxt
    return min(best.values())[1]


def touch(g, rock, side, long_way=False):
    """walk to side (a square next to the triangle), face it, A; the steps walked"""
    x, y, _ = g.where()
    p = route((x, y), side, rock)
    face = P19.D[(rock[0] - side[0], rock[1] - side[1])]
    if long_way:                                             # out to a corner and back: far over any step limit
        p = route((x, y), (6, 7), rock) + route((6, 7), (x, y), rock) + p
    for d in p:
        g.e.press(d, hold=16, after=8)
        g.wait(4)
    g.e.press(face, hold=2, after=12)
    g.press('A', after=30)
    for _ in range(40):
        if not g.busy():
            break
        g.wait(20)
    return len(p)


def form_battle(g, name, expect_refused):
    g.wait_battle()
    g.wait(300)
    log(g.in_battle() and g.enemy_species() == SPECIES[name], '%s: the battle starts (%d)' % (name, g.enemy_species()))
    if expect_refused:
        log(g.flag(DEF('FLAG_WILD_NO_CATCHING')), '%s: FLAG_WILD_NO_CATCHING is set in the battle' % name)
        g.throw_r()
        g.wait(240)
        log(g.in_battle() and g.outcome() == 0 and g.action_menu(), '%s: R (last used Ball) throws nothing: still battling, outcome %d' % (name, g.outcome()))
        g.shot('g17_%s_refused' % name.lower())


def t_crater(g):
    P19_LIVE_ON[0] = True
    g.setflag(SYS + 0x9C)
    g.setflag(DEF('FLAG_METEORITE_FELL'))
    to_ruin_valley(g)
    g.take_warp('SixIsland_RuinValley', (42, 30), 'SixIsland_MeteorCrater')
    g.idle()
    o = g.objects()
    log(o.get(1, (0, 0))[:2] == C.SPOTS[0] and not any(k in o for k in (2, 3, 4, 5)), 'the triangle waits at %s, no Deoxys' % (C.SPOTS[0],))
    VAR_LEVEL = 0x4035
    sides_ = plan(g.where()[:2])
    touch(g, C.SPOTS[0], sides_[0])
    log(g.var(VAR_LEVEL) == 1 and g.objects()[1][:2] == C.SPOTS[1], 'first touch: it moves to %s' % (g.objects()[1][:2],))
    n = touch(g, C.SPOTS[1], sides(C.SPOTS[1])[0][0], long_way=True)
    log(g.var(VAR_LEVEL) == 0, 'the long way round (%d steps): it goes back to the start (level %d)' % (n, g.var(VAR_LEVEL)))
    g.wait(200)
    sides_ = plan(g.where()[:2])
    for i in range(10):
        n = touch(g, C.SPOTS[i], sides_[i])
        lvl = g.var(VAR_LEVEL)
        if i < 9:
            ok = lvl == i + 1 and g.objects()[1][:2] == C.SPOTS[i + 1] and (i == 0 or n <= LIMITS[i - 1])
            log(ok, 'touch %d (%d steps, %s allowed): level %d, at %s' % (i + 1, n, LIMITS[i - 1] if i else 'any', lvl,
                                                                          g.objects()[1][:2]))
            if not ok:
                g.shot('g17_puzzle_fail')
                return
    n = touch(g, C.SPOTS[10], sides_[10])
    g.shot('g17_puzzle_broken')
    log(g.flag(SYS + 0x74), 'the eleventh touch breaks it (FLAG_DEOXYS_ROCK_COMPLETE)')
    form_battle(g, 'DEOXYS_ATTACK', True)
    g.win()
    t = g.text_after_a(6)
    log(g.flag(DEF('FLAG_DEOXYS_BEAT_ATTACK')) and 3 in g.objects(), 'Attack beaten: it changes shape, the Defense Form waits ("%s")' % t[:60])
    g.shot('g17_defense_waits')
    g.idle()
    # run from Defense: it stays Defense
    g.talk('SixIsland_MeteorCrater', C.SPOTS[-1], 2)
    form_battle(g, 'DEOXYS_DEFENSE', True)
    t = g.run()
    log('watching' in t, 'ran from Defense: "%s"' % t[-70:])
    g.idle()
    log(not g.flag(DEF('FLAG_DEOXYS_BEAT_DEFENSE')) and 3 in g.objects(), 'ran from Defense: Defense still waits')
    # leave and come back: still Defense
    g.take_warp('SixIsland_MeteorCrater', C.MOUTH, 'SixIsland_RuinValley')
    g.take_warp('SixIsland_RuinValley', (42, 30), 'SixIsland_MeteorCrater')
    g.idle()
    o = g.objects()
    log(3 in o and 1 not in o and o[3][:2] == C.SPOTS[-1], 'out and back in: Defense waits at %s, no triangle' % (o.get(3, ())[:2],))
    g.talk('SixIsland_MeteorCrater', C.SPOTS[-1], 2)
    form_battle(g, 'DEOXYS_DEFENSE', True)
    g.win()
    g.text_after_a(6)
    g.idle()
    log(g.flag(DEF('FLAG_DEOXYS_BEAT_DEFENSE')) and 4 in g.objects(), 'Defense beaten: Speed waits')
    g.talk('SixIsland_MeteorCrater', C.SPOTS[-1], 2)
    form_battle(g, 'DEOXYS_SPEED', True)
    g.win()
    g.text_after_a(6)
    g.idle()
    log(g.flag(DEF('FLAG_DEOXYS_BEAT_SPEED')) and 5 in g.objects(), 'Speed beaten: the Normal Form waits')
    g.talk('SixIsland_MeteorCrater', C.SPOTS[-1], 2)
    form_battle(g, 'DEOXYS_NORMAL', False)
    log(not g.flag(DEF('FLAG_WILD_NO_CATCHING')), 'Normal Form: Balls allowed (flag clear)')
    g.throw_r()
    g.end_battle()
    g.idle(60)
    log(g.flag(DEF('FLAG_CAUGHT_DEOXYS')) and 5 not in g.objects(), 'a Master Ball catches the Normal Form (FLAG_CAUGHT_DEOXYS)')
    g.take_warp('SixIsland_MeteorCrater', C.MOUTH, 'SixIsland_RuinValley')
    g.take_warp('SixIsland_RuinValley', (42, 30), 'SixIsland_MeteorCrater')
    g.idle()
    log(not any(k in g.objects() for k in (1, 2, 3, 4, 5)), 'afterwards the crater is empty but for the meteorite')
    g.shot('g17_crater_after')


def t_look(g):
    """the second pass (crater2.py): walk down to the pit's lip, look, and find the pit and a piece solid"""
    P19_LIVE_ON[0] = True
    g.setflag(SYS + 0x9C)
    g.setflag(DEF('FLAG_METEORITE_FELL'))
    to_ruin_valley(g)
    g.take_warp('SixIsland_RuinValley', (42, 30), 'SixIsland_MeteorCrater')
    g.idle()
    for d in route(g.where()[:2], (13, 16), C.SPOTS[0]):
        g.e.press(d, hold=16, after=8)
        g.wait(4)
    g.idle()
    log(g.where()[:2] == (13, 16), 'walked to the pit\'s lip, at %s' % (g.where()[:2],))
    g.shot('g17_crater_pit')
    g.e.press('DOWN', hold=16, after=8)
    g.wait(20)
    log(g.where()[:2] == (13, 16), 'the pit is solid: still at %s' % (g.where()[:2],))
    for d in route(g.where()[:2], (6, 13), C.SPOTS[0]):
        g.e.press(d, hold=16, after=8)
        g.wait(4)
    g.idle()
    g.e.press('UP', hold=16, after=8)
    g.wait(20)
    log(g.where()[:2] == (6, 13), 'the piece at (6, 12) is solid: still at %s' % (g.where()[:2],))
    g.shot('g17_crater_piece')


TESTS = dict(tag=t_tag, jirachi=t_jirachi, fall=t_fall, fall_rv=t_fall_rv, crater=t_crater, look=t_look)


def main():
    rom = sys.argv[1]
    names = sys.argv[2:] or list(TESTS)
    for n in names:
        g = Game(rom)
        try:
            setup(g)
            TESTS[n](g)
        finally:
            g.e.close()
    bad = [w for ok, w in ES.RESULTS if not ok]
    print('%d checks, %d failed' % (len(ES.RESULTS), len(bad)))
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
