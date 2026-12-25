"""G11: the climbing race, played in the headless emulator, button by button.

  win      race Bram's old Sneasler by the fastest way: beat Bram's time, get the Razor Claw
  lose     race her when she goes all out, dawdling on the floor first: she wins, nothing is given
  record   race her all out again by the fastest way: the Gold Bottle Cap
  dead     go up the dead end in front of the start, come back down, and still finish
  cancel   call a race off with Edda; walk out of a race into the camp; open the bag in a race
  save     save, reset and Continue: both wins are remembered and the camp's board says so
Each test starts from a new game (quickstart), with the Sneasler lent and the running shoes on.

usage (from the repo root, with a harness ROM: src/main.c's ReadKeys ORs in gHarnessKeys):
  RACE_PORT=2473 RACE_RUNNER=<patched runner> python3 -B dev_scripts/tiksi_race/play.py <rom without .gba> <pictures> all
"""
import os, struct, subprocess, sys, tempfile

ROOT = os.getcwd()
sys.path[:0] = [os.path.join(ROOT, 'dev_scripts', 'mgba_headless'), os.path.join(ROOT, 'dev_scripts', 'voyages', 'polish_content', 'headless'),
                os.path.join(ROOT, 'dev_scripts', 'tiksi_race')]
import gba  # noqa: E402
import boot  # noqa: E402
from emu_lib import decode  # noqa: E402
import wall  # noqa: E402

PORT = int(os.environ.get('RACE_PORT', 2345))
if os.environ.get('RACE_RUNNER'):
    gba.RUNNER = os.environ['RACE_RUNNER']


def constants(exprs):
    src = ''.join('#include "%s"\n' % h for h in ('global.h', 'constants/maps.h', 'constants/flags.h', 'constants/vars.h', 'constants/items.h'))
    src += ''.join('char a%d[(%s) + 1];\n' % (i, e) for i, e in enumerate(exprs))
    with tempfile.TemporaryDirectory() as d:
        open(d + '/c.c', 'w').write(src)
        subprocess.run(('arm-none-eabi-gcc -iquote include -iquote . -Wno-trigraphs -DMODERN=1 -DTESTING=0 -DIS_FRLG=0 -DEMERALD -std=gnu17 -mthumb -mabi=apcs-gnu '
                        '-mtune=arm7tdmi -march=armv4t -fcommon -S -o %s/c.s %s/c.c' % (d, d)).split(), cwd=ROOT, check=True, capture_output=True)
        out = {}
        for l in open(d + '/c.s'):
            if '.comm' in l:
                n, size = l.split('.comm')[1].split(',')[:2]
                out[int(n.strip()[1:])] = int(size) - 1
    return [out[i] for i in range(len(exprs))]


NAMES = ['MAP_DRAKE_BASE_CAMP', 'MAP_DRAKE_BASE_CAMP_PRACTICE_WALL', 'offsetof(struct SaveBlock1, flags)', 'FLAG_TIKSI_LENT_SNEASLER',
         'FLAG_TIKSI_RACE_WON', 'FLAG_TIKSI_RACE_RECORD', 'FLAG_SYS_B_DASH', 'ITEM_RAZOR_CLAW', 'ITEM_GOLD_BOTTLE_CAP',
         'sizeof(struct ObjectEvent)', 'offsetof(struct ObjectEvent, currentCoords)', 'offsetof(struct ObjectEvent, localId)', 'OBJECT_EVENTS_COUNT']
C = dict(zip(NAMES, constants(NAMES)))
CAMP, WALL = C['MAP_DRAKE_BASE_CAMP'], C['MAP_DRAKE_BASE_CAMP_PRACTICE_WALL']
DIRS = {'UP': (0, -1), 'DOWN': (0, 1), 'LEFT': (-1, 0), 'RIGHT': (1, 0)}


class Race:
    def __init__(self, rom, shots):
        self.shots, self.n, self.log = shots, 0, []
        e = self.e = gba.Emu(rom + '.gba', rom + '.elf', port=PORT)
        e.frames(400); e.press('START', after=120); e.press('SELECT', after=400)
        for _ in range(60):
            if self.overworld():
                break
            e.press('A', after=30)
        assert self.overworld(), 'never reached the overworld'
        for f in ('FLAG_TIKSI_LENT_SNEASLER', 'FLAG_SYS_B_DASH'):
            self.flag(C[f], 1)

    # ---- looking
    def overworld(self):
        return self.e.r32('gMain+4') & ~1 == self.e.sym('CB2_Overworld') & ~1

    def locked(self):
        return self.e.r8('sLockFieldControls')

    def where(self):
        x, y, g, n = struct.unpack('<hhBB', self.e.read(self.e.r32('gSaveBlock1Ptr'), 6))
        return n | g << 8, x, y

    def flag(self, f, value=None):
        a = self.e.r32('gSaveBlock1Ptr') + C['offsetof(struct SaveBlock1, flags)'] + f // 8
        b = self.e.r8(a)
        if value is not None:
            self.e.w8(a, b | 1 << f % 8 if value else b & ~(1 << f % 8))
        return self.e.r8(a) >> f % 8 & 1

    def object(self, local):
        size, co, lo = C['sizeof(struct ObjectEvent)'], C['offsetof(struct ObjectEvent, currentCoords)'], C['offsetof(struct ObjectEvent, localId)']
        raw = self.e.read(self.e.sym('gObjectEvents'), size * C['OBJECT_EVENTS_COUNT'])
        for i in range(C['OBJECT_EVENTS_COUNT']):
            o = raw[i * size:(i + 1) * size]
            if o[0] & 1 and o[lo] == local:
                x, y = struct.unpack('<hh', o[co:co + 4])
                return x - 7, y - 7
        return None

    def sneasler(self):
        return self.object(2)

    def text(self):
        return ' '.join(decode(self.e.read(self.e.sym('gStringVar4'), 0x180)).split())

    def shot(self, name):
        self.n += 1
        self.e.shot(os.path.join(self.shots, '%03d_%s.png' % (self.n, name)))

    def say(self, *a):
        s = ' '.join(str(x) for x in a)
        print(s, flush=True); self.log.append(s)

    # ---- doing
    def still(self, most=600):
        quiet = 0
        for _ in range(most // 2):
            quiet = quiet + 1 if self.overworld() and not self.locked() and self.e.r8('sGlobalScriptContextStatus') != 0 else 0
            if quiet > 2:
                return
            self.e.frames(2)
        self.shot('busy')
        raise SystemExit('still busy at %s' % (self.where(),))

    def talk(self, answers=(), key='A', pictures=None):
        """press A, page through; yes/no boxes are answered in turn from answers (A = yes, B = no)"""
        said, answers = [], list(answers)
        start = self.text()
        for _ in range(5):
            self.e.press(key, hold=2, after=0)
            for _ in range(30):
                self.e.frames(2)
                if self.e.r8('sGlobalScriptContextStatus') == 0 or self.locked():
                    break
            else:
                continue
            break
        else:
            raise SystemExit('nobody to talk to at %s' % (self.where(),))
        self.e.frames(20)
        for _ in range(400):
            t = self.text()
            if t and t not in said and t != start:
                said.append(t)
                if pictures:
                    self.shot(pictures)
            if self.overworld() and not self.locked() and self.e.r8('sGlobalScriptContextStatus') != 0:
                break
            if self.yesno():
                self.e.press('A' if (answers.pop(0) if answers else True) else 'B', after=30)
            else:
                self.e.press('A', after=20)
        return said

    def yesno(self):
        return self.task('Task_HandleYesNoInput')

    def task(self, name):
        f = self.e.sym(name) & ~1
        raw = self.e.read(self.e.sym('gTasks'), 16 * 40)
        for i in range(16):
            fn, active = struct.unpack_from('<I?', raw, i * 40)
            if active and fn & ~1 == f:
                return True
        return False

    def step(self, d):
        """one running step; returns once the player stands on the new square"""
        m, x, y = self.where()
        dx, dy = DIRS[d]
        for _ in range(3):
            self.e.press(d, 'B', hold=8, after=0)
            for _ in range(20):
                if self.where()[1:] == (x + dx, y + dy) or self.where()[0] != m:
                    return
                self.e.frames(1)
        raise SystemExit('could not step %s from %s' % (d, (x, y)))

    def face(self, d):
        self.e.press(d, hold=4, after=8)

    def climb(self, d):
        """face the handholds and take hold; returns when the climb is over (on the far side)"""
        m, x, y = self.where()
        self.face(d)
        self.e.press('A', hold=2, after=0)
        for _ in range(400):
            self.e.frames(2)
            _, nx, ny = self.where()
            if ny != y and not self.task('Task_UseRockClimb'):
                return
        raise SystemExit('the climb never ended, from %s' % ((x, y),))

    def go(self, path):
        """walk and climb a list of squares, as wall.fastest gives them"""
        for a, b in zip(path, path[1:]):
            dx, dy = b[0] - a[0], b[1] - a[1]
            d = {(0, -1): 'UP', (0, 1): 'DOWN', (-1, 0): 'LEFT', (1, 0): 'RIGHT'}[(dx and dx // abs(dx), dy and dy // abs(dy))]
            if abs(dx) + abs(dy) > 1:
                self.climb(d)
            else:
                self.step(d)
            assert self.where()[1:] == b, ('meant to be at', b, 'but at', self.where())

    def menu(self, action):
        """open the start menu on one of its lines (MENU_ACTION_*: 2 the bag, 5 save) and choose it"""
        self.e.press('START', after=40)
        for _ in range(10):
            if self.e.r8('sStartMenuCursorPos') == list(self.e.read(self.e.sym('sCurrentStartMenuActions'), 9)).index(action):
                break
            self.e.press('DOWN', after=12)
        self.e.press('A', after=90)

    def save_and_reload(self):
        """save, soft reset, Continue"""
        self.face('DOWN')
        self.menu(5)
        for _ in range(6):
            self.e.press('A', after=90)
        self.e.frames(200); self.still()
        self.e.press('A', 'B', 'START', 'SELECT', hold=10, after=500)
        for i in range(40):
            self.e.press('START' if i < 3 else 'A', after=90)
            if self.overworld():
                break
        self.still(); self.e.frames(60)

    def walk_to(self, x, y):
        """over open floor only (no climbing), by the map as wall.py builds it"""
        from collections import deque
        c = wall.build()
        start = self.where()[1:]
        seen, q = {start: None}, deque([start])
        busy = {wall.EDDA, wall.RACER_START}
        while q:
            p = q.popleft()
            if p == (x, y):
                break
            for d, (i, j) in DIRS.items():
                n = (p[0] + i, p[1] + j)
                if 0 <= n[0] < wall.W and 0 <= n[1] < wall.H and n not in seen and n not in busy and wall.walkable(c[n[1]][n[0]]):
                    seen[n] = (p, d); q.append(n)
        path, p = [], (x, y)
        while seen[p]:
            path.append(seen[p][1]); p = seen[p][0]
        for d in reversed(path):
            self.step(d)

    def to_wall(self):
        """from anywhere: the debug warp to Base Camp's Centre, then along the camp's row 18 and through the trees"""
        boot.warp(self.e, CAMP >> 8, CAMP & 255, 0)
        self.still()
        assert self.where()[0] == CAMP, self.where()
        m, x, y = self.where()
        while y < wall.GAP: self.step('DOWN'); y += 1
        while y > wall.GAP: self.step('UP'); y -= 1
        for _ in range(60):
            if self.where()[0] == WALL:
                break
            self.step('RIGHT')
        assert self.where()[0] == WALL, self.where()
        self.still()

    def to_start(self):
        if self.where()[0] != WALL:
            self.to_wall()
        self.walk_to(*wall.START)
        self.face('UP')

    def race(self, answers=(True,), pictures=None):
        """talk to Edda on the line and say yes; returns when GO is given and the player has the controls"""
        self.face('UP')
        said = self.talk(answers, pictures=pictures)
        self.say('  Edda:', ' / '.join(said))
        return said

    def finish(self):
        """the finish script's messages, up to the walk back down to the start"""
        said = []
        for _ in range(500):
            t = self.text()
            if t and t not in said:
                said.append(t)
                if len(said) == 1:
                    self.shot('finish')
            if self.where()[1:] == wall.START and self.overworld() and not self.locked() and self.e.r8('sGlobalScriptContextStatus') != 0:
                break
            self.e.press('A', after=20)
        self.say('  finish:', ' / '.join(said))
        return said


def fastest():
    c = wall.build()
    return wall.fastest(c, wall.START, wall.TOP_ROW, {wall.EDDA, wall.RACER_START})[1]


def t_win(R):
    R.to_wall(); R.shot('wall_entry'); R.to_start(); R.shot('start_line')
    said = R.race(pictures=None)
    assert any('Race her up it' in s for s in said), said
    t0 = R.e.frame_counter() if hasattr(R.e, 'frame_counter') else None
    path = fastest()
    # half way up, a picture of the race
    R.go(path[:12]); R.shot('racing'); R.say('  Sneasler at', R.sneasler(), 'when the player is at', R.where()[1:])
    R.go(path[11:])
    said = R.finish()
    assert any('You beat her' in s for s in said), said
    assert R.flag(C['FLAG_TIKSI_RACE_WON']) and not R.flag(C['FLAG_TIKSI_RACE_RECORD'])
    assert any('Razor Claw' in s.replace('RAZOR CLAW', 'Razor Claw') for s in said), said
    R.shot('back_at_start'); assert R.sneasler() == wall.RACER_START, R.sneasler()


def t_lose(R):
    R.to_start()
    said = R.race()
    assert any('go all out' in s for s in said), said
    R.e.frames(240)                                      # dawdle
    R.go(fastest())
    said = R.finish()
    assert any('sitting up there' in s for s in said), said
    assert not R.flag(C['FLAG_TIKSI_RACE_RECORD'])


def t_record(R):
    R.to_start()
    R.race()
    R.go(fastest())
    said = R.finish()
    assert any('You beat her' in s for s in said), said
    assert R.flag(C['FLAG_TIKSI_RACE_RECORD'])


def t_dead(R):
    """the middle pitch in front of the line goes nowhere: up it, nothing above, back down, and round"""
    R.to_start()
    R.race()
    R.go([wall.START, (10, 23), (9, 23), (9, 22), (9, 18), (9, 17)])
    R.shot('dead_end')
    R.face('UP'); R.e.press('A', after=40)               # no holds in the band above: nothing happens
    assert R.where()[1:] == (9, 17) and not R.task('Task_UseRockClimb') and not R.locked(), R.where()
    R.step('DOWN'); R.climb('DOWN'); assert R.where()[1:] == (9, 22), R.where()
    c = wall.build()
    t, path = wall.fastest(c, (9, 22), wall.TOP_ROW, {wall.EDDA, wall.RACER_START})
    R.go(path)
    said = R.finish()
    assert any('She took' in s for s in said), said


def t_cancel(R):
    R.to_start()
    R.race()
    R.step('LEFT'); R.step('RIGHT'); R.face('UP')
    said = R.race(answers=(True,))                       # "Call it off?" yes
    assert any('Call it off' in s for s in said), said
    R.still(); assert R.where()[1:] == wall.START and R.sneasler() == wall.RACER_START
    # into the camp in the middle of a race, and back: it's off, she's at the foot again
    R.race()
    R.e.frames(200)
    R.walk_to(0, wall.GAP + wall.OFFSET); R.step('LEFT')
    assert R.where()[0] == CAMP
    R.step('RIGHT'); R.still()
    assert R.where()[0] == WALL
    R.to_start(); R.e.frames(30)
    assert R.sneasler() == wall.RACER_START, R.sneasler()
    said = R.talk(answers=(False,))
    assert said and not any('Call it off' in s for s in said), said      # no race on any more
    # the start menu and the bag in the middle of a race: she keeps climbing, and is where her timetable says after
    R.race()
    R.e.frames(100)
    before = R.sneasler()
    R.menu(2); R.e.frames(100)                           # the bag
    R.shot('bag'); R.e.press('B', after=200); R.e.press('B', after=30); R.still()      # out of the bag, then the menu
    R.shot('after_bag'); after = R.sneasler()
    R.say('  Sneasler before the bag', before, 'after', after)
    assert after[1] < before[1], (before, after)
    R.go(fastest()); R.finish()


def t_save(R):
    """both wins outlast a save and a reset; a race saved half way up doesn't: after Continue there's none on"""
    assert R.flag(C['FLAG_TIKSI_RACE_WON']) and R.flag(C['FLAG_TIKSI_RACE_RECORD'])
    R.to_start(); R.race()
    R.e.frames(150)
    mid = R.sneasler(); R.say('  saving with the Sneasler at', mid)
    R.save_and_reload()
    R.shot('after_continue')
    assert R.where()[0] == WALL, R.where()
    assert R.flag(C['FLAG_TIKSI_RACE_WON']) and R.flag(C['FLAG_TIKSI_RACE_RECORD'])
    assert R.sneasler() == wall.RACER_START, R.sneasler()
    R.to_start(); said = R.talk(answers=(False,))
    R.say('  Edda after Continue:', ' / '.join(said))
    assert said and not any('Call it off' in s for s in said) and any('two of you again' in s for s in said), said
    # the camp's board
    R.walk_to(0, wall.GAP + wall.OFFSET); R.step('LEFT'); assert R.where()[0] == CAMP
    while R.where()[1] > 17: R.step('LEFT')
    R.step('UP'); R.step('UP'); R.step('UP'); R.step('UP')
    assert R.where()[1:] == (17, 14), R.where()
    R.face('UP'); said = R.talk()
    R.say('  board:', ' / '.join(said))
    assert any('twice over' in s for s in said), said


def t_left(R):
    """the left-hand way: far enough left that the game drops her from view. Back down and over to her lane in the
    same race: she is up it where her timetable says, not back at the foot where the game would put her"""
    R.to_start(); R.race()
    R.go([wall.START, (10, 23), (9, 23), (8, 23), (7, 23), (6, 23), (5, 23), (5, 22), (5, 18), (4, 18), (3, 18), (3, 17), (3, 13)])
    gone = R.sneasler()
    R.say('  on the left, the Sneasler is', gone)
    assert gone is None, gone
    R.climb('DOWN'); R.step('DOWN'); R.step('RIGHT'); R.step('RIGHT'); R.climb('DOWN')
    assert R.where()[1:] == (5, 22), R.where()
    R.walk_to(19, 23); R.e.frames(10)
    back = R.sneasler(); R.say('  back at her lane, she is at', back)
    R.shot('left_route_back')
    assert back is not None and back[1] < 18, back
    R.walk_to(*wall.START); said = R.race(answers=(True,))
    assert any('Call it off' in s for s in said), said
    R.still()


TESTS = dict(win=t_win, lose=t_lose, record=t_record, dead=t_dead, cancel=t_cancel, left=t_left, save=t_save)

if __name__ == '__main__':
    rom, shots, which = sys.argv[1], sys.argv[2], sys.argv[3]
    os.makedirs(shots, exist_ok=True)
    R = Race(rom, shots)
    try:
        for name in (TESTS if which == 'all' else which.split(',')):
            R.say('==', name)
            TESTS[name](R)
            R.say('   passed', name)
        print('PASSED', which)
    except BaseException:
        R.shot('stopped_here')
        raise
    finally:
        R.e.close()
