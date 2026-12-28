"""Headless proof of the manor and its Rotom (mGBA, dev_scripts/mgba_headless), with G17's Game class.

Harness ROM: harness_build.sh, with NewGameInitData also giving a Lv 100 Lapras and 20 Master Balls (ScriptGiveMon, AddBagItem). Then:

    G19_RUNNER=<runner on a free port> G19_PORT=<port> G19_SHOTS=<folder> <venv python> -B .../play.py <dir>/h <part> ...

  doors0 doors1 doors2   every door, stair and side exit, both ways (a third each)
  lock      the front door: shut by day, open from 8 p.m. to 6 a.m., also when the hour turns with the player on the step; never shut from inside
  scares    the hall's guest, supper, the woman on the landing, the nursery and the telephone: once each, and never again
  drift     the figures: they move without turning or stepping, go when approached, and flagged ones stay gone
  rotom     off on the wrong nights, on from Thursday 8 p.m. to Friday 6 a.m.; run or win and it's back; caught and it never is
  forms     after catching it: each appliance changes its form and teaches the move, the television changes it back
The parts don't depend on each other: run them side by side, each on its own port.
"""
import importlib.util
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
WT = os.path.abspath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, os.path.join(WT, 'dev_scripts', 'g17_legends'))
_s = importlib.util.spec_from_file_location('play17', os.path.join(WT, 'dev_scripts', 'g17_legends', 'play.py'))
P17 = importlib.util.module_from_spec(_s)
_s.loader.exec_module(P17)
P19, ES, log, DEF = P17.P19, P17.ES, P17.log, P17.DEF
ES.SHOTS = os.environ.get('G19_SHOTS', os.path.join(HERE, 'shots'))
M, HALL = 'AbandonedManor_', 'AbandonedHouse_House1'
SCENES = ['FLAG_HIDE_MANOR_DINERS', 'FLAG_HIDE_MANOR_GALLERY_WOMAN']
ROTOM = 479
WED, THU, FRI = 3, 4, 5


P17.MOVE_TACKLE = 57                                                  # win() uses it: Surf, since Rotom is part Ghost


class Game(P17.Game):
    def on(self, *names):
        for n in names:
            self.setflag(DEF(n))

    def has(self, n):
        return bool(self.flag(DEF(n)))

    def clock(self, day, hour):
        """the 5th of January 2000 was a Wednesday"""
        a = self.e.r32('gSaveBlock3Ptr')
        c = bytearray(self.e.read(a, 7))
        c[0:7] = bytes([0, 1, 2 + day if day >= WED else 9 + day, day, hour, 0, 0])
        self.e.write(a, bytes(c))

    def action_menu(self):
        """three functions are called HandleInputChooseAction: the player's is the first one after OrchidActionCursorMove"""
        if not hasattr(self, 'choose'):
            nm = subprocess.run(['arm-none-eabi-nm', '-n', sys.argv[1] + '.elf'], capture_output=True, text=True).stdout.splitlines()
            at = next(i for i, l in enumerate(nm) if l.endswith(' OrchidActionCursorMove'))
            self.choose = int(next(l for l in nm[at:] if l.endswith(' HandleInputChooseAction')).split()[0], 16) & ~1
        return self.e.r32('gBattlerControllerFuncs') & ~1 == self.choose

    def people(self):
        """{local id: (x, y, facing, invisible, animation frame)}"""
        raw, out = self.e.read(self.e.sym('gObjectEvents'), 0x24 * 16), {}
        for i in range(16):
            o = raw[i * 0x24:i * 0x24 + 0x24]
            if o[0] & 1 and o[8] not in (0xFE, 0xFF):
                x, y = struct.unpack_from('<hh', o, 0x10)
                sp = self.e.sym('gSprites') + 0x44 * self.sprite_of(i)
                out[o[8]] = (x - 7, y - 7, o[0x18] & 15, bool(o[1] & 0x20), self.e.r8(sp + 0x2A), self.e.r8(sp + 0x2B))
        return out

    def sprite_of(self, i):
        return self.e.r8(self.e.sym("gObjectEvents") + i * 0x24 + SPRITE_ID)

    def tile(self, x, y):
        b = self.e.sym('gBackupMapLayout')
        w, _, p = struct.unpack('<iiI', self.e.read(b, 12))
        return self.e.r16(p + 2 * ((x + 7) + (y + 7) * w)) & 1023

    def party(self, n):
        return self.e.r32('gPlayerPartyPtr') if 'gPlayerPartyPtr' in self.e.syms else self.e.sym('gParties')

    def through(self, presses=30, key='A'):
        """press on until the field's free; the text on the way"""
        seen = []
        for _ in range(presses):
            seen.append(self.text().replace('\n', ' '))
            if not self.busy():
                break
            self.press(key, after=24)
        return ' | '.join(dict.fromkeys(seen))


import subprocess                                                       # noqa: E402
import tempfile                                                         # noqa: E402


def offset(field):
    src = '#include "global.h"\n#include "global.fieldmap.h"\nchar a[offsetof(struct ObjectEvent, %s) + 1];\n' % field
    with tempfile.TemporaryDirectory() as d:
        open(d + '/c.c', 'w').write(src)
        subprocess.run(('arm-none-eabi-gcc -iquote include -iquote . -Wno-trigraphs -DMODERN=1 -DTESTING=0 -DIS_FRLG=0 -DEMERALD -std=gnu17 '
                        '-mthumb -mabi=apcs-gnu -march=armv4t -fcommon -c -o %s/c.o %s/c.c' % (d, d)).split(), cwd=WT, check=True)
        t = subprocess.run(['arm-none-eabi-nm', '-S', d + '/c.o'], capture_output=True, text=True).stdout
        return int(next(l for l in t.splitlines() if l.endswith(' a')).split()[1 if len(t.split()) > 3 else 0], 16) - 1


SPRITE_ID = offset('spriteId')
ARROWS = {0x65: 'DOWN', 0x62: 'RIGHT', 0x63: 'LEFT'}


def lock(g):
    def shut():
        for _ in range(40):
            if not g.busy():
                return
            g.press('B', after=24)
        log(False, 'the message never closed')

    def step(hour):
        g.clock(WED, hour)
        g.wait(30)
        g.e.press('UP', hold=20, after=6)
        g.wait(110)
        t = g.text().replace('\n', ' ') if g.busy() else ''
        inside = g.where()[2] == P19.GROUP_OF[HALL]
        shut()
        return inside, t
    g.go('AbandonedHouse')
    g.walk('AbandonedHouse', (9, 11))
    for hour, opens in ((6, False), (12, False), (19, False), (20, True), (0, True), (5, True)):   # 19 to 20: nobody leaves the step
        inside, t = step(hour)
        log(inside == opens and (opens or 'locked' in t), '%02d:00: %s %r' % (hour, 'open' if inside else 'locked', t[:60]))
        if inside:
            g.clock(WED, 12)                                              # day breaks indoors: the way out still works
            g.walk(HALL, (8, 10))
            g.e.press('DOWN', hold=20, after=6)
            g.wait(110)
            x, y, mp = g.where()
            log(mp == P19.GROUP_OF['AbandonedHouse'], 'out again by day, at (%d,%d)' % (x, y))
            g.walk('AbandonedHouse', (9, 11))
    g.clock(WED, 12)
    g.walk('AbandonedHouse', (9, 13))                                     # and at a run-up, with UP held all the way
    g.e.press('UP', hold=90, after=6)
    g.wait(60)
    log(g.where()[2] == P19.GROUP_OF['AbandonedHouse'] and g.where()[1] == 11, 'a run at it by day: at %s' % (g.where()[:2],))
    g.shot('locked')
    shut()
    log('by day' in g.talk('AbandonedHouse', (15, 22)), 'the Hex Maniac by day')
    g.clock(WED, 21)
    g.wait(30)
    log('see lights' in g.talk('AbandonedHouse', (15, 22)), 'and by night')


def doors(g, part):
    g.clock(WED, 21)                                                      # the front door's locked by day
    g.on(*SCENES)
    n = 0
    for folder in [HALL] + P19.G['gMapGroup_AbandonedManor']:
        m = P19.Map(folder)
        for i, w in enumerate(m.j['warp_events']):
            n += 1
            if n % 3 != part:
                continue
            g.go(folder, 1 if i == 0 and len(m.j['warp_events']) > 1 else 0)
            g.walk(folder, (w['x'], w['y']))
            way = ARROWS.get(m.beh(w['x'], w['y']))
            if way:
                g.e.press(way, hold=20, after=6)
            g.wait(110)
            g.idle()
            dest = next(f for f in P19.GROUP_OF if ES_ID[f] == w['dest_map'])
            d = P19.Map(dest).j['warp_events'][int(w['dest_warp_id'])]
            x, y, mp = g.where()
            log(mp == P19.GROUP_OF[dest] and abs(x - d['x']) + abs(y - d['y']) <= 1, '%s (%d,%d) -> %s, standing at (%d,%d)' % (folder, w['x'], w['y'], dest, x, y))


ES_ID = {f: P19.json.load(open(os.path.join(WT, 'data/maps', f, 'map.json')))['id'] for f in P19.GROUP_OF}


def scares(g):
    g.go(HALL)
    t = g.talk(HALL, (5, 5))
    log('no upstairs' in t, 'the guest in the hall: %r' % t[:70])
    g.go(M + 'Kitchen'), g.go(HALL)
    log(1 not in g.people(), 'and she is never there again')
    g.clock(WED, 21)
    t = g.talk('AbandonedHouse', (15, 22)) if g.go('AbandonedHouse') else ''
    log('hour ago' in t, 'outside, nobody saw her: %r' % t[-60:])
    # supper
    g.go(M + 'DiningRoom')
    log(len(g.people()) == 4 and g.tile(5, 5) == 0x288, 'four at supper, clean cloth')
    g.walk(M + 'DiningRoom', (9, 6), tries=1)
    g.wait(90)
    faces = sorted(p[2] for p in g.people().values())
    g.shot('supper')
    g.wait(260)
    g.shot('supper_over')
    log(not g.people() and g.has('FLAG_HIDE_MANOR_DINERS') and g.tile(5, 5) != 0x288 and not g.busy(), 'they look up (facing %s), and are gone; the cloth is stained' % faces)
    t = g.talk(M + 'DiningRoom', (6, 8))
    log('fifth' in t.lower(), 'the fifth place: %r' % t[:90])
    g.go(M + 'Kitchen'), g.go(M + 'DiningRoom')
    log(not g.people() and g.tile(5, 5) != 0x288, 'still gone, still stained')
    # the landing
    g.go(M + 'Gallery')
    g.wait(420)
    log(not g.people() and g.has('FLAG_HIDE_MANOR_GALLERY_WOMAN') and not g.busy(), 'the woman on the landing has gone through the wall')
    g.shot('gallery_after')
    g.go(M + 'Gallery')
    log(not g.people() and not g.busy(), 'once only')
    # the nursery, then the telephone
    g.go(HALL)
    log(not g.busy() and 'ringing' not in g.text(), 'the telephone is quiet')
    g.go(M + 'Nursery')
    g.walk(M + 'Nursery', (8, 3))
    g.face('UP')
    g.press('A', after=60)
    g.shot('nursery')
    t = g.through(40)
    g.wait(60)
    t += g.through(40)
    log('hundred' in t and not g.people(), 'the girl counts to a hundred: %r' % t[-60:])
    g.go(HALL)
    g.wait(200)
    t = g.through()
    log('ringing' in g.text() or 'ringing' in t, 'the telephone rings')
    t = g.talk(HALL, (15, 2))
    log('your voice' in t, 'answered: %r' % t[:120])
    t = g.talk(HALL, (15, 2))
    log('your voice' not in t, 'and dead after')
    # diary, portraits
    g.go(M + 'Library')
    a = g.tile(9, 6)
    g.talk(M + 'Library', (7, 2))
    log(g.tile(9, 6) != a, 'the bookcase looks back after the diary')
    t = ''
    g.shot('library')


def drift(g):
    f = M + 'Ballroom'
    g.go(f)
    a, moved, bad = g.people(), set(), 0
    first = {k: v[4:] for k, v in a.items()}
    for _ in range(30):
        g.wait(12)
        for k, v in g.people().items():
            moved |= {k} if v[:2] != a[k][:2] else set()
            bad += v[2] != 1 or (v[4:] != first[k])
    g.shot('ballroom')
    log(len(moved) >= 2 and len(moved) == len(a) and not bad,   # the other two spawn as the player walks in
         '%d of %d dancers drift; frames that turned or stepped: %d' % (len(moved), len(a), bad))
    # chase one
    gone = False
    for _ in range(14):
        p = {k: v for k, v in g.people().items() if not v[3]}
        if len(p) < len(a):
            gone = True
            break
        x, y, _ = g.where()
        k = min(p, key=lambda k: abs(p[k][0] - x) + abs(p[k][1] - y))
        g.e.press('RIGHT' if p[k][0] > x else 'LEFT' if p[k][0] < x else 'DOWN' if p[k][1] > y else 'UP', hold=30, after=2)
    log(gone, 'one of them went when the player came close')
    g.go(M + 'Kitchen'), g.go(f)
    log(len([1 for v in g.people().values() if not v[3]]) == len(a), 'both are back next time')
    for room, flag, to, n in (('MasterBedroom', 'BEDROOM_PAIR', (5, 6), 2), ('DrawingRoom', 'DRAWING_ROOM_MAN', (9, 4), 1), ('LockedRoom', 'LOCKED_ROOM_FIGURE', (3, 3), 1)):
        g.go(M + room)
        before = len([1 for v in g.people().values() if not v[3]])
        g.walk(M + room, (g.where()[0], g.where()[1] - 1))
        g.shot(room + '_seen')
        g.walk(M + room, to)
        g.wait(10)
        now = len([1 for v in g.people().values() if not v[3]])
        g.go(M + room)
        log(before == n and now == 0 and not g.people() and g.has('FLAG_HIDE_MANOR_' + flag), '%s: %d there, %d when close, %d on coming back' % (room, before, now, len(g.people())))


def lit(g):
    return g.tile(5, 2) == TV_ON


TV_ON = int(P19.re.search(r'METATILE_AbandonedManor_Study_TV_On +(0x\w+)', open(os.path.join(WT, 'include/constants/metatile_labels.h')).read()).group(1), 16)


def study(g, day, hour):
    g.go(M + 'Kitchen')
    g.clock(day, hour)
    g.go(M + 'Study')
    return lit(g)


def fight(g):
    g.walk(M + 'Study', (5, 3))
    g.face('UP')
    g.press('A', after=40)
    ok = g.wait_battle(60)
    g.to_menu()
    return ok


def rotom(g):
    for day, hour, want in ((WED, 21, False), (THU, 2, False), (THU, 12, False), (THU, 21, True), (FRI, 2, True), (FRI, 5, True), (FRI, 6, False), (FRI, 21, False)):
        log(study(g, day, hour) == want, '%s %02d:00: the set is %s' % (['Sun', 'Mon', 'Tue', 'Wed', 'Thu', 'Fri', 'Sat'][day], hour, 'on' if lit(g) else 'off'))
    t = g.talk(M + 'Study', (5, 2))
    log('plugged in' in t and not g.in_battle(), 'on the wrong night it does nothing: %r' % t[:60])
    study(g, THU, 21)
    g.shot('study_on')
    ok = fight(g)
    lvl = g.e.r8(g.e.sym('gBattleMons') + P17.MON_SIZE + LEVEL)
    g.shot('rotom_battle')
    log(ok and g.enemy_species() == ROTOM, 'Thursday night: species %d, Lv %d' % (g.enemy_species(), lvl))
    g.run()
    log(not lit(g) and not g.has('FLAG_CAUGHT_ROTOM'), 'ran: the set goes off')
    log(study(g, THU, 22), 'and is on again the next time')
    log(fight(g), 'it fights again')
    g.win()
    g.through(20, 'B')
    log(g.outcome() == P17.B_OUTCOME_WON and not g.has('FLAG_CAUGHT_ROTOM'), 'beaten (outcome %d)' % g.outcome())
    log(study(g, THU, 23) and fight(g), 'back after being beaten')
    catch(g)
    log(g.has('FLAG_CAUGHT_ROTOM') and not lit(g), 'caught: outcome %d' % g.outcome())
    log(not study(g, THU, 21), 'the set never comes on again')


def catch(g):
    g.throw_r()
    for _ in range(120):
        if not g.in_battle() and not g.busy() and g.field():
            break
        g.press('B', after=24)
    g.wait(60)


def in_field(self):
    return self.e.r32(self.e.sym('gMain') + 4) & ~1 == self.e.sym('CB2_Overworld') & ~1


Game.field = in_field
LEVEL = None


def consts(*names):
    src = '#include "global.h"\n#include "pokemon.h"\n#include "battle.h"\n#include "constants/moves.h"\n#include "constants/species.h"\n' + 'const int v[] = {%s};' % ','.join(names)
    with tempfile.TemporaryDirectory() as d:
        open(d + '/c.c', 'w').write(src)
        subprocess.run(('arm-none-eabi-gcc -iquote include -iquote . -Wno-trigraphs -DMODERN=1 -DTESTING=0 -DIS_FRLG=0 -DEMERALD -std=gnu17 '
                        '-mthumb -mabi=apcs-gnu -march=armv4t -c -o %s/c.o %s/c.c' % (d, d)).split(), cwd=WT, check=True)
        subprocess.run(['arm-none-eabi-objcopy', '-O', 'binary', '-j', '.rodata', d + '/c.o', d + '/c.bin'], check=True)
        b = open(d + '/c.bin', 'rb').read()
        return struct.unpack('<%di' % len(names), b[:4 * len(names)])


LEVEL, SZ_MON, SP_HEAT, SP_WASH, SP_FROST, SP_FAN, SP_MOW, SP_BASE = consts(
    'offsetof(struct BattlePokemon, level)', 'sizeof(struct Pokemon)', 'SPECIES_ROTOM_HEAT', 'SPECIES_ROTOM_WASH', 'SPECIES_ROTOM_FROST', 'SPECIES_ROTOM_FAN',
    'SPECIES_ROTOM_MOW', 'SPECIES_ROTOM')
P17.MON_SIZE, P17.HP_OFF, P17.MOVES_OFF, P17.PP_OFF = consts('sizeof(struct BattlePokemon)', 'offsetof(struct BattlePokemon, hp)', 'offsetof(struct BattlePokemon, moves)',
                                                             'offsetof(struct BattlePokemon, pp)')


def second(g):
    """species of the second in the party: substructures are encrypted with personality ^ OT id and shuffled by personality % 24"""
    p = g.e.sym('gParties') + SZ_MON
    raw = g.e.read(p, 80)
    pid, ot = struct.unpack_from('<II', raw)
    key, order = pid ^ ot, ORDER[pid % 24]
    d = struct.unpack_from('<12I', raw, 32)
    growth = [w ^ key for w in d[order.index(0) * 3:order.index(0) * 3 + 3]]
    att = [w ^ key for w in d[order.index(1) * 3:order.index(1) * 3 + 3]]
    return growth[0] & 0x7FF, [att[0] & 0x7FF, att[0] >> 16 & 0x7FF, att[1] & 0x7FF, att[1] >> 16 & 0x7FF]


import itertools                                                        # noqa: E402
ORDER = list(itertools.permutations(range(4)))


def forms(g):
    study(g, THU, 21)
    fight(g)
    catch(g)
    log(second(g)[0] == SP_BASE, 'Rotom is in the party, moves %s' % second(g)[1])
    for room, at, want, name in (('Attic', (7, 2), SP_FAN, 'fan'), ('Kitchen', (1, 2), SP_FROST, 'fridge'), ('Kitchen', (4, 2), SP_HEAT, 'oven'), ('Scullery', (3, 2), SP_WASH, 'washer'),
                                 ('BootRoom', (5, 2), SP_MOW, 'mower'), ('Study', (5, 2), SP_BASE, 'television')):
        g.go(M + room)
        g.walk(M + room, (at[0], at[1] + 1))
        g.face('UP')
        for _ in range(60):                                               # text, YES, the party
            g.press('A', after=30)
            if not g.field():
                break
        asked = not g.field()
        g.wait(90)
        g.press('RIGHT', after=20)
        g.shot('party_' + name)
        g.press('A', after=200)
        for _ in range(60):
            if g.field() and not g.busy():
                break
            g.press('A', after=30)
        g.wait(40)
        sp, moves = second(g)
        log(asked and sp == want and g.field(), '%s: species %d (want %d), moves %s' % (name, sp, want, moves))


if __name__ == '__main__':
    g = Game(sys.argv[1])
    g.boot()
    g.e.w8('sWildEncountersDisabled', 1)
    g.on(*['FLAG_BADGE0%d_GET' % n for n in range(1, 9)])                 # or the Lv 100 Lapras won't obey
    for part in sys.argv[2:]:
        doors(g, int(part[-1])) if part.startswith('doors') else globals()[part](g)
    g.e.close()
    bad = [w for ok, w in ES.RESULTS if not ok]
    print('%d of %d passed' % (len(ES.RESULTS) - len(bad), len(ES.RESULTS)))
    sys.exit(bool(bad))
