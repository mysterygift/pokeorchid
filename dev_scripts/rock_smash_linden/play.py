"""Rock Smash (the Machop boy on Corral City's beach, Maria's stamp) and Linden at the South Tosa Reserve, played headless.

Build a harness ROM (dev_scripts/mgba_headless/harness_build.sh), then, with the Pillow venv:
  RS_RUNNER=<runner on a private port> RS_PORT=<port> <venv python> dev_scripts/rock_smash_linden/play.py <dir>/h [test ...]
Tests: boy maria permit rocks linden (default all). Reuses dev_scripts/g2_moves/play.py's Game. Screenshots go to shots/
beside this file (ignored by git).
"""
import importlib.util, json, os, shutil, struct, sys

HERE = os.path.dirname(os.path.abspath(__file__)); WT = os.path.abspath(os.path.join(HERE, '../..'))
os.environ.setdefault('G2_RUNNER', os.environ.get('RS_RUNNER', ''))
if not os.environ['G2_RUNNER']: del os.environ['G2_RUNNER']
spec = importlib.util.spec_from_file_location('g2play', WT + '/dev_scripts/g2_moves/play.py'); G2 = importlib.util.module_from_spec(spec)
spec.loader.exec_module(G2)
ES = G2.ES; log = G2.log
OUT = os.path.join(HERE, 'shots') + '/'; os.makedirs(OUT, exist_ok=True)

ITEM_HM06, MOVE_ROCK_SMASH = 687, 249
FLAG_HM_ROCK_SMASH, BADGE01, BADGE03, PARK_OPEN, LAMP_RUBBLE = 0x85, 2151, 2153, 0x289, 0xFE


def shot(g, n): g.e.shot(OUT + n + '.png')


def mapobj(folder, script):
    return next(o for o in json.load(open(f'{WT}/data/maps/{folder}/map.json'))['object_events'] if o['script'] == script)


def hm06(g):
    return sum(q for i, q in g.pocket(G2.B_TM, 64) if i == ITEM_HM06)


def beside(g, folder, x, y):
    """walk next to (x, y) and face it"""
    for d, (dx, dy) in (('UP', (0, 1)), ('LEFT', (1, 0)), ('RIGHT', (-1, 0)), ('DOWN', (0, -1))):
        if g.go(folder, (x + dx, y + dy)):
            g.step(d); g.e.frames(10); return True          # into it: a tap doesn't always turn the player
    return False


def talk_shot(g, name, presses=40):
    """as Game.talk, with a screenshot of the first page once it has printed"""
    g.press('A', after=30); g.e.frames(90); shot(g, name); seen = []
    for _ in range(presses):
        t = g.text()
        if t and (not seen or seen[-1] != t): seen.append(t)
        if not g.busy(): break
        g.press('A', after=30)
    g.idle()
    return ' / '.join(seen)


def settle(g, folder, frames=300):
    """the map stays loaded: no reset to the title, still on the map after a few seconds and a few steps"""
    g.e.frames(frames); ok = g.at(folder) and g.on('CB2_Overworld')
    for d in ('LEFT', 'RIGHT', 'UP', 'DOWN'): g.step(d)
    g.e.frames(120); g.idle()
    return ok and g.at(folder) and g.on('CB2_Overworld')


# ---------------------------------------------------------------- the tests

def t_boy(g):
    g.setflag(FLAG_HM_ROCK_SMASH, False); g.setflag(BADGE03, False); g.take(G2.B_TM, ITEM_HM06)
    g.warpto('CorralCity', 0)
    boy = mapobj('CorralCity', 'CorralCity_EventScript_MachopBoy'); mon = mapobj('CorralCity', 'CorralCity_EventScript_MachopBoysMachop')
    log(g.go('CorralCity', (boy['x'] - 1, boy['y'])), f'Corral City: on the beach beside the boy {g.pos()}')
    objs = g.objects(); spots = {(x, y): gid for gid, x, y in objs}
    log((boy['x'], boy['y']) in spots and spots.get((mon['x'], mon['y']), 0) & 0x4000,
        f'the boy at {boy["x"], boy["y"]} and his Machop as a Pokémon object at {mon["x"], mon["y"]}: {objs}')
    g.step('RIGHT'); g.e.frames(10); t = talk_shot(g, 'boy_1_gives')
    log(g.flag(FLAG_HM_ROCK_SMASH) and hm06(g) == 1 and 'Maria' in t, f'no Bell Badge: HM06 given, points at Maria: {t[:260]!r}')
    t = g.talk(); shot(g, 'boy_2_again')
    log(hm06(g) == 1 and 'have this' not in t, f'again: no second HM06 (still {hm06(g)}): {t[:160]!r}')
    g.setflag(BADGE03); t = g.talk()
    log(hm06(g) == 1 and 'certified you' in t, f'with the Bell Badge: {t[:160]!r}')
    log(g.go('CorralCity', (mon['x'], mon['y'] - 1)), f'above the Machop {g.pos()}'); g.step('DOWN'); g.e.frames(10)
    t = talk_shot(g, 'boy_3_machop'); log('Machop' in t and 'muscles' in t, f'his Machop: {t[:100]!r}')
    log(settle(g, 'CorralCity'), f'Corral City stays loaded with them there {g.pos()}')


def t_maria(g):
    """Maria's Badge script, run without the battle (her template's script is pointed at it): Badge 3, her Rock Smash line,
    then the Permit opens on the stamp page and the stamper presses on stamp 5, Rock Smash"""
    for b in range(8): g.setflag(BADGE01 + b, b != 2)
    m = mapobj('BuraCity_Gym', 'BuraCity_Gym_EventScript_Maria')
    g.warp_at('BuraCity_Gym', (m['x'], m['y'] + 1)); g.e.frames(60); g.idle()
    sb1 = g.sb1(); blob = g.e.read(sb1, 0x3E00); want = struct.pack('<I', g.e.sym('BuraCity_Gym_EventScript_Maria'))
    at = blob.find(want)
    log(at >= 0, f'Maria\'s template in SaveBlock1 at +{at:#x}')
    g.e.write(sb1 + at, struct.pack('<I', g.e.sym('BuraCity_Gym_EventScript_Defeated')))
    g.step('UP'); g.e.frames(10)
    log(g.at('BuraCity_Gym') and g.pos()[:2] == (m['x'], m['y'] + 1), f'below Maria {g.pos()}')
    g.press('A', after=30); card = False; seen = []
    for _ in range(40):
        for _ in range(40):
            if g.on('CB2_TrainerCard'): card = True; break
            g.e.frames(2)
        if card: break
        t = g.text()
        if t and (not seen or seen[-1] != t): seen.append(t)
        g.e.press('A', after=2)
    log(card and any('Rock Smash' in s for s in seen) and g.flag(BADGE03), f'Bell Badge, Maria\'s line, the Permit opened: {" / ".join(seen)[:260]!r}')
    n = 0
    for i in range(200):
        if not g.on('CB2_TrainerCard'): break
        if i % 2 == 0: g.e.shot(OUT + 'maria_stamp_%03d.png' % n); n += 1
        g.e.frames(1)
    log(4 < n < 80, f'the certification ran {n * 2} frames and closed by itself')
    if n > 4: shutil.copy(OUT + 'maria_stamp_%03d.png' % (n * 7 // 10), OUT + 'maria_stamp_end.png')   # stamped, before the fade
    for _ in range(120):
        if g.on('CB2_Overworld'): break
        g.e.frames(2)
    g.e.frames(60); g.idle(key='A'); shot(g, 'maria_after')
    log(g.on('CB2_Overworld') and not g.busy(), f'back in the Gym, script finished (cb2 {g.cb2():#x})')
    for b in range(8): g.setflag(BADGE01 + b)


def t_permit(g):
    for b in range(8): g.setflag(BADGE01 + b)
    G2.t_permit(g)
    for k in ('front', 'back', 'stamps'):
        shutil.copy(G2.OUT + 'permit_%s.png' % k, OUT + 'permit_%s.png' % k)


def smash(g, folder, rock, yes_expected=True):
    """talk to the rock at `rock`; with yes_expected, answer Yes and check it's gone"""
    if not beside(g, folder, *rock): log(False, f'{folder}: could not reach the rock at {rock} from {g.pos()}'); return
    rocks = {gid for gid, x, y in g.objects() if (x, y) == rock}                         # the rock's own graphics, not a lamp put there after
    there = lambda: any((x, y) == rock and gid in rocks for gid, x, y in g.objects())
    before = bool(rocks)
    if not yes_expected:
        t = g.talk(); g.e.frames(30)
        log(before and there() and 'Would you like' not in t, f'{folder}: without the Bell Badge the rock stays: {t[:110]!r}')
        return
    t = g.answer('Would you like', 'A'); g.e.frames(90); g.idle(); shot(g, f'rock_{folder}_{rock[0]}_{rock[1]}')
    log(before and not there() and 'used' in t, f'{folder}: rock at {rock} smashed: {t[:150]!r}')


def beat_trainers(g, folder):
    """set the trainer flags of everyone in the map's script, so nobody stops the walk"""
    import re
    names = set(re.findall(r'TRAINER_[A-Z0-9_]+', open(f'{WT}/data/maps/{folder}/scripts.pory').read()))
    ids = dict(re.findall(r'#define\s+(TRAINER_\w+)\s+(\d+)', open(f'{WT}/include/constants/opponents.h').read()))
    for n in names:
        if n in ids: g.setflag(0x500 + int(ids[n]))


def t_rocks(g):
    g.party_moves(0, [MOVE_ROCK_SMASH]); g.setflag(BADGE03, False); beat_trainers(g, 'ChallengersTrail_2F')
    g.warpto('ChallengersTrail_2F', 0); log(settle(g, 'ChallengersTrail_2F', 60), f'Challengers Trail 2F loaded {g.pos()}')
    smash(g, 'ChallengersTrail_2F', (35, 35), yes_expected=False)
    g.setflag(BADGE03)
    smash(g, 'ChallengersTrail_2F', (35, 35)); smash(g, 'ChallengersTrail_2F', (35, 34))
    g.warp_at('ChallengersTrail_2F', (35, 19)); smash(g, 'ChallengersTrail_2F', (36, 19))   # a long walk round; landed beside it
    g.warpto('FourIsland', 0); smash(g, 'FourIsland', (5, 11))
    g.setflag(LAMP_RUBBLE, False)
    g.warpto('AbyssalRuins_RubbleHall', 0); log(g.at('AbyssalRuins_RubbleHall'), f'Rubble Hall, under water {g.pos()}')
    smash(g, 'AbyssalRuins_RubbleHall', (15, 8))
    smash(g, 'AbyssalRuins_RubbleHall', (11, 8))
    log(g.flag(LAMP_RUBBLE), 'Rubble Hall: the third stone from the door lit the lamp')


def t_linden(g):
    g.setflag(PARK_OPEN, False); beat_trainers(g, 'SouthTosaReserve')
    g.warpto('SouthTosaReserve', 0)
    lin = mapobj('SouthTosaReserve', 'SouthTosaReserve_EventScript_Linden')
    log(g.go('SouthTosaReserve', (lin['x'], lin['y'] + 1)), f'South Tosa Reserve: in front of Linden {g.pos()}')
    log(any((x, y) == (lin['x'], lin['y']) for gid, x, y in g.objects()), f'Linden stands at {lin["x"], lin["y"]}: {g.objects()}')
    g.face('UP'); g.e.frames(10); t = talk_shot(g, 'linden_1_before')
    log('Almia' in t and 'Hastings' in t and 'turning up' in t and 'Garden' not in t, f'before the Battle Park opens: {t!r}')
    g.setflag(PARK_OPEN); g.e.frames(10); t = talk_shot(g, 'linden_2_after')
    log('Hastings' in t and 'Battle Garden' in t and 'turning up' not in t, f'after: {t!r}')
    g.setflag(PARK_OPEN, False)
    for spot in ((10, 40), (5, 31), (20, 12), (8, 8)):                                          # walk till every NPC has spawned
        g.go('SouthTosaReserve', spot)
    log(settle(g, 'SouthTosaReserve'), f'South Tosa Reserve stays loaded {g.pos()}')


TESTS = dict(boy=t_boy, maria=t_maria, permit=t_permit, rocks=t_rocks, linden=t_linden)

if __name__ == '__main__':
    g = G2.Game(sys.argv[1], int(os.environ.get('RS_PORT', 2345)))
    g.e.frames(400); g.e.press('START', after=120); g.e.press('SELECT', after=500); g.idle(); g.club_party()
    for name in sys.argv[2:] or TESTS:
        try:
            TESTS[name](g)
        except Exception as ex:
            import traceback; traceback.print_exc()
            log(False, f'{name}: {type(ex).__name__} {ex}')
    g.e.close() if hasattr(g.e, 'close') else g.e.stop()
    bad = [w for ok, w in ES.RESULTS if not ok]
    print(f'{len(ES.RESULTS) - len(bad)} passed, {len(bad)} failed')
    sys.exit(1 if bad else 0)
