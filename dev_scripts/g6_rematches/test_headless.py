"""G6 headless check: the Leaders' and the League's rematches start only once the player is Champion.

For each Leader: boot a quickstart game, give all eight Badges and mark the Leader beaten, warp into the Gym with the debug
menu, put the player under the Leader and talk. Before the Champion flag there must be no battle; with it, the YES/NO
offer and a battle against TRAINER_LEADER_<NAME>_2; with the day's flag set, the "tomorrow" line and no battle. Then Siya
(the first of the Elite Four) and Haru, before and after the Champion flag.

Needs a harness ROM (gHarnessKeys) and its .elf, and an offsets file made from the game's headers (see the G6 notes in
docs/orchid/story_plan.md). Run with the Pillow venv:

    python3 dev_scripts/g6_rematches/test_headless.py <rom.gba> <rom.elf> <offsets.json> [port] [runner]
"""
import json
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, '..', '..'))
sys.path.insert(0, os.path.join(ROOT, 'dev_scripts', 'mgba_headless'))
sys.path.insert(0, os.path.join(ROOT, 'dev_scripts', 'voyages', 'core'))
import gba                      # noqa: E402
from emu_lib import decode      # noqa: E402

ROM, ELF, OFF = sys.argv[1:4]
PORT = int(sys.argv[4]) if len(sys.argv) > 4 else 2345
if len(sys.argv) > 5:
    gba.RUNNER = sys.argv[5]
O = json.load(open(OFF))
ONLY = os.environ.get('ONLY')     # e.g. ONLY=HANA, or ONLY=LEAGUE

# name, the map the Leader stands on and its key in the offsets file, the talk script, the first battle's trainer id, the
# rematch slot, and a word from the offer
LEADERS = [
    ('HANA', 'TimahCity_Gym', 'm_timah', 'TimahCity_Gym_EventScript_Leader', 265, 770, 'garden'),
    ('MERU', 'FaberTown_Gym', 'm_faber', 'FaberTown_Gym_EventScript_Meru', 266, 774, 'Title Fight'),
    ('MARIA', 'BuraCity_Gym', 'm_bura', 'BuraCity_Gym_EventScript_Maria', 268, 782, 'gachapon'),
    ('TORK', 'MoongroveCity_Gym', 'm_moongrove', 'MoongroveCity_Gym_EventScript_Leader', 271, 794, 'cast'),
    ('MO', 'SenokoCity_Gym', 'm_senoko', 'SenokoCity_Gym_EventScript_Leader', 267, 778, 'voltage'),
    ('MARINA', 'CorralCity_Gym', 'm_corral', 'CorralCity_Gym_EventScript_Marina', 270, 790, 'deep end'),
    ('LARRY', 'ChanguCity_Gym_6F', 'm_changu6', 'ChanguCity_Gym_EventScript_Larry', 269, 786, 'rematch'),
    ('FREA', 'InkaCity_Gym_Hall4', 'm_inka4', 'InkaCity_Gym_EventScript_Leader', 272, 798, 'book you in'),
]
DAILY0 = O['f_daily_hana']          # the eight daily flags follow on in this order


class G:
    def __init__(self):
        self.e = gba.Emu(ROM, ELF, port=PORT)
        e = self.e
        e.frames(400); e.press('START', after=120); e.press('SELECT', after=400)
        self.idle()

    def sb1(self): return self.e.r32('gSaveBlock1Ptr')

    def flag(self, fid, v=None):
        a = self.sb1() + O['sb1_flags'] + fid // 8; b = self.e.read(a, 1)[0]
        if v is None: return (b >> (fid % 8)) & 1
        self.e.write(a, bytes([(b | (1 << (fid % 8))) if v else (b & ~(1 << (fid % 8)) & 0xFF)]))

    def text(self): return decode(self.e.read(self.e.sym('gStringVar4'), 0x180)).replace('\n', ' ').strip()

    def busy(self): return self.e.r8('sLockFieldControls') != 0

    def cb2(self): return self.e.r32(self.e.sym('gMain') + 4) & ~1

    def in_battle(self): return self.cb2() == self.e.sym('BattleMainCB2') & ~1

    def opponent(self): return self.e.r16(self.e.sym('gTrainerBattleParameter') + 2)

    def idle(self, n=40):
        for _ in range(n):
            if not self.busy(): return True
            self.e.press('B', after=20)
        return not self.busy()

    def warp(self, mid, at=None):
        """the debug menu's warp to the map's first warp; with at=(x, y), the destination is changed to that square
        before the map loads (sWarpDestination, warp id -1)"""
        e = self.e; group, num = mid >> 8, mid & 0xFF
        e.press('R', 'START', after=60); e.press('A', after=30); e.press('DOWN'); e.press('A', after=30)
        for _ in range(group): e.press('UP', after=4)
        e.press('A', after=20)
        for _ in range(num): e.press('UP', after=4)
        e.press('A', after=20)
        e.press('A', after=2)
        if at:
            e.write(e.sym('sWarpDestination'), struct.pack('<bbbxhh', group, num, -1, at[0], at[1]))
        e.frames(240)
        self.idle()

    def elevation(self, z):
        """puts the player at the given height (ObjectEvent.currentElevation, byte 0x0B), as if they had climbed there"""
        oid = self.e.r8(self.e.sym('gPlayerAvatar') + O['pa_id'])
        self.e.w8(self.e.sym('gObjectEvents') + oid * O['oe_size'] + 0x0B, z | z << 4)

    def talk_up(self):
        self.e.press('UP', hold=2, after=12); self.e.press('A', after=60)

    def until_battle(self, presses=40, key='A'):
        """presses A through the text; returns (battle started, every page seen)"""
        seen = []
        for _ in range(presses):
            if self.in_battle(): return True, seen
            t = self.text()
            if t and (not seen or seen[-1] != t): seen.append(t)
            if not self.busy(): return False, seen
            self.e.press(key, after=30)
        return self.in_battle(), seen

    def close(self): self.e.close()


def leader_pos(m, script):
    d = json.load(open(os.path.join(ROOT, 'data', 'maps', m, 'map.json')))
    return next((o['x'], o['y'], o['elevation']) for o in d['object_events'] if o['script'] == script)


results = []


def check(name, ok, note):
    results.append((name, ok, note)); print(('PASS ' if ok else 'FAIL ') + name + ': ' + note, flush=True)


def leader_case(i, m, key, script, first, champion, daily):
    g = G()
    try:
        for b in range(8): g.flag(O['f_badge1'] + b, 1)
        g.flag(O['f_trainer0'] + first, 1)               # beaten the first time
        g.flag(O['f_champ'], 1 if champion else 0)
        g.flag(DAILY0 + i, 1 if daily else 0)
        x, y, z = leader_pos(m, script)
        g.warp(O[key], (x, y + 1))
        g.elevation(z)                                   # Frea stands up on the containers
        g.talk_up()
        battle, seen = g.until_battle()
        opp = g.opponent() if battle else None
        double = bool(g.e.r32('gBattleTypeFlags') & 1) if battle else None
        return battle, opp, double, seen
    finally:
        g.close()


for i, (name, m, key, script, first, second, word) in enumerate(LEADERS):
    if ONLY and ONLY != name:
        continue
    battle, opp, _, seen = leader_case(i, m, key, script, first, champion=False, daily=False)
    check(f'{name} before Champion', not battle, 'no battle; said: ' + (seen[0][:70] if seen else '(nothing)'))
    battle, opp, double, seen = leader_case(i, m, key, script, first, champion=True, daily=False)
    offered = any(word.lower() in s.lower() for s in seen)
    check(f'{name} as Champion', battle and opp == second and offered,
          f'offer seen={offered}, battle={battle}, opponent={opp} (want {second}), double={double}')
    battle, opp, _, seen = leader_case(i, m, key, script, first, champion=True, daily=True)
    check(f'{name} again today', not battle and any('tomorrow' in s.lower() for s in seen),
          'no battle; said: ' + (seen[-1][:70] if seen else '(nothing)'))


def league_case(mid, champion, talk):
    g = G()
    try:
        for b in range(8): g.flag(O['f_badge1'] + b, 1)
        g.flag(O['f_champ'], 1 if champion else 0)
        g.warp(mid, (6, 12) if talk else None)       # Siya: the walk-in stops one square short
        if talk:                                         # Siya: walk in, then talk to him
            g.idle(); g.e.frames(60); g.talk_up()
        battle, seen = g.until_battle(80)
        return battle, (g.opponent() if battle else None), seen
    finally:
        g.close()


for champ in ((False, True) if not ONLY or ONLY == 'LEAGUE' else ()):
    want = 430 if champ else 261
    battle, opp, seen = league_case(O['m_siya'], champ, True)
    check(f'Siya, Champion={champ}', battle and opp == want, f'battle={battle}, opponent={opp} (want {want}); first page: {seen[0][:60] if seen else ""}')
    want = 437 if champ else 335
    battle, opp, seen = league_case(O['m_champ'], champ, False)
    check(f'Haru, Champion={champ}', battle and opp == want, f'battle={battle}, opponent={opp} (want {want}); first page: {seen[0][:60] if seen else ""}')

print(f'\n{sum(ok for _, ok, _ in results)} of {len(results)} passed')
sys.exit(0 if all(ok for _, ok, _ in results) else 1)
