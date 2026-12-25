"""Phase G7 (docs/orchid/story_plan.md, section 1) played headless: Professor Palm's six quests, his calls, the evening in
the lab and his signature, the League's door guard, the Absol on Route 309 and the Stunfisk on the Damp Path, the findings
wall and Palm on Wavebreak's dock.

Build a harness ROM (dev_scripts/mgba_headless/harness_build.sh), then, with the Pillow venv:
  G7_RUNNER=<runner on a private port> G7_PORT=<port> <venv python> dev_scripts/g7_palm_quests/play.py <dir>/h
The tests run in order on one game (each builds on the last). Screenshots go to shots/ beside this file (ignored by git).
Flags, vars and save offsets were compiled from the headers (25 December 2026); rerun them if the save layout moves.
"""
import importlib.util, json, os, struct, sys

WT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '../..'))
spec = importlib.util.spec_from_file_location('g2play', WT + '/dev_scripts/g2_moves/play.py')
G2 = importlib.util.module_from_spec(spec); spec.loader.exec_module(G2)
gba, ES = G2.gba, G2.ES
gba.RUNNER = os.environ.get('G7_RUNNER', gba.RUNNER)

OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'shots') + '/'; os.makedirs(OUT, exist_ok=True)
VARS, CAUGHT, SEEN, B_ITEMS = G2.VARS, G2.CAUGHT, G2.SEEN, G2.B_ITEMS
QUEST_DATA, CLAIMED, NOTIFIED = 0xF2C, 0x108, 0x10C                    # SaveBlock2.questData, SaveBlock3.research*
FL = dict(BADGE01=2151, BADGE03=2153, BADGE04=2154, BADGE05=2155, BADGE07=2157, HM_SURF=122, MATT=624, SIGNED=228,
          MET_BOAT=229, GAME_CLEAR=2148, ENTERED_E4=263)
VAR = dict(RESEARCH=0x408B, NORTH_RESERVE=0x40A1, TELOK=0x4051)
IT = dict(LEAF=214, PRISM=234, SCOPE=471, SEED=429, MYSTIC=427, CAPSULE=79, KINGS_ROCK=465)
DEX = dict(KOFFING=109, RATTATA=19, TOXEL=848, WEEZING=110, POLITOED=186, ABSOL=359, TENTACOOL=72, WINGULL=278,
           FINIZEN=963, PELIPPER=279, TORPESQUID=1028, CHINCHOU=170, LANTURN=171, STUNFISK=618)
SPECIES_ABSOL, SPECIES_STUNFISK_GALAR = 359, 992
QUEST_FARM_SOW, QUEST_FARM_HARVEST = 3, 5
log = ES.log


class Game(G2.Game):
    def sb3(self): return self.e.r32('gSaveBlock3Ptr')
    def sb2(self): return self.e.r32('gSaveBlock2Ptr')

    def setvar(self, vid, val):
        self.e.write(self.sb1() + VARS + 2 * (vid - 0x4000), struct.pack('<H', val))

    def var(self, vid):
        return struct.unpack('<H', self.e.read(self.sb1() + VARS + 2 * (vid - 0x4000), 2))[0]

    def catch(self, *names, on=True):
        for n in names:
            d = DEX[n] - 1
            for base in (CAUGHT, SEEN):
                a = self.sb1() + base + d // 8; v = self.e.read(a, 1)[0]
                self.e.write(a, bytes([v | 1 << d % 8 if on else v & ~(1 << d % 8)]))

    def word(self, off):
        return struct.unpack('<I', self.e.read(self.sb3() + off, 4))[0]

    def setword(self, off, v):
        self.e.write(self.sb3() + off, struct.pack('<I', v))

    def quest_bit(self, quest, state, on=True):
        """questData: five bits per quest (0 unlocked, 1 active, 2 reward, 3 completed, 4 favourite)"""
        b = quest * 5 + state; a = self.sb2() + QUEST_DATA + b // 8; v = self.e.read(a, 1)[0]
        self.e.write(a, bytes([v | 1 << b % 8 if on else v & ~(1 << b % 8)]))

    def hour(self, h):
        self.e.write(self.sb3() + 4, bytes([h]))           # the fake clock: year, month, day, weekday, hour, ...

    def call(self, frames=1200):
        """wait for a call (Research_Update looks every 256 frames), then read every page of it"""
        for _ in range(frames // 20):
            if self.busy(): break
            self.e.frames(20)
        if not self.busy():
            return ''
        seen = []
        for _ in range(80):
            t = self.text()
            if t and (not seen or seen[-1] != t): seen.append(t)
            if not self.busy(): break
            self.press('A', after=30)
        self.idle()
        return ' / '.join(seen)

    def talk(self, presses=120):
        return G2.Game.talk(self, presses)

    def go_to(self, folder, warp=0):
        """the debug warp without pressing anything after it, so a call or scene on arrival can be read"""
        g, n = G2.WHERE[folder]; e = self.e
        e.press('R', 'START', after=60); e.press('A', after=30); e.press('DOWN'); e.press('A', after=30)
        for _ in range(g): e.press('UP', after=4)
        e.press('A', after=20)
        for _ in range(n): e.press('UP', after=4)
        e.press('A', after=20)
        for _ in range(warp): e.press('UP', after=4)
        e.press('A', after=200)
        self.e.write(self.sb1() + VARS + 2 * 0x21, struct.pack('<H', 999))

    def go_at(self, folder, at):
        g, n = G2.WHERE[folder]; e = self.e
        e.press('R', 'START', after=60); e.press('A', after=30); e.press('DOWN'); e.press('A', after=30)
        for _ in range(g): e.press('UP', after=4)
        e.press('A', after=20)
        for _ in range(n): e.press('UP', after=4)
        e.press('A', after=20); e.press('A', after=2)
        e.write(e.sym('sWarpDestination'), struct.pack('<bbbxhh', g, n, -1, at[0], at[1]))
        e.frames(200)
        self.e.write(self.sb1() + VARS + 2 * 0x21, struct.pack('<H', 999))

    def enemy(self):
        return struct.unpack('<H', self.e.read(self.e.sym('gBattleMons') + 0x8C, 2))[0]   # gBattleMons[1].species

    def objs_at(self, x, y):
        return [o for o in self.objects() if (o[1], o[2]) == (x, y)]

    def fight(self, presses=120):
        """mash A through a wild battle (Lv 100 Club party), back on the field after"""
        for _ in range(presses):
            if self.on('CB2_Overworld') and not self.busy(): break
            if self.on('CB2_UpdatePartyMenu'):
                for k in ('B', 'B', 'DOWN', 'A', 'A'): self.press(k, after=20)
            self.press('A', after=30)
        return self.on('CB2_Overworld')


def shot(g, n): g.e.shot(OUT + n + '.png')
def out(g): g.go_to('TimahCity', 0)       # out of doors, where Palm rings


def t_timah(g):
    """Palm's first call starts the tunnels; an old save's research bits are cleared once"""
    g.setword(CLAIMED, 0x3F); g.setword(NOTIFIED, 0x3F)        # the old 20 tasks' bits, no G7 marker
    g.setflag(FL['BADGE01']); g.setvar(VAR['RESEARCH'], 0)
    g.go_to('TimahCity', 0); t = g.call(); shot(g, 'timah_call')
    log('Railway Tunnels' in t and g.var(VAR['RESEARCH']) == 2, f'Timah: Palm rings after Hana, tunnels first: {t[:160]!r}')
    log(g.word(CLAIMED) == 1 << 31 and g.word(NOTIFIED) == 1, f'old bits cleared, tunnels started: {g.word(CLAIMED):#x} {g.word(NOTIFIED):#x}')
    t = g.call(900); log(t == '', f'no second call for the tunnels: {t[:80]!r}')


def t_seng(g):
    g.setflag(FL['BADGE07']); t = g.call(); shot(g, 'seng_call')
    log('Uncle Seng' in t and g.word(NOTIFIED) >> 8 & 1, f'7th Badge, no farm: Palm suggests Seng: {t[:120]!r}')
    t = g.call(900); log(t == '', 'only once')
    g.setflag(FL['BADGE07'], False)


def t_tunnels(g):
    g.go_at('RailwayTunnels_B1F', (5, 13)); g.catch('KOFFING', 'RATTATA', 'TOXEL', 'WEEZING')
    g.idle(); g.e.frames(900); g.idle()
    log(not g.word(CLAIMED) & 1, 'no call underground: Palm waits until you are out of doors')
    out(g); t = g.call(); shot(g, 'tunnels_find')
    log('stowed away' in t and g.has(IT['LEAF']) and g.word(CLAIMED) & 1, f'tunnels: the finding and a Leaf Stone: {t[:200]!r}')
    g.warp_at('RailwayTunnels_B1F', (5, 13)); g.face('LEFT'); t = g.talk()
    log('fans' in t, f'Tosa Rail worker afterwards: {t[:100]!r}')


def t_pond(g):
    out(g); g.setvar(VAR['NORTH_RESERVE'], 1); t = g.call(); shot(g, 'pond_intro')
    log("King's Rock" in t and g.has(IT['KINGS_ROCK']), f"pond: Palm sends a King's Rock: {t[:200]!r}")
    g.catch('POLITOED'); t = g.call()
    log('Elm' in t and g.has(IT['PRISM']) and g.word(CLAIMED) >> 1 & 1, f'pond: Politoed, Elm, a Prism Scale: {t[:200]!r}')


def t_farm(g):
    g.setflag(FL['BADGE03']); t = g.call()
    log('Pinestamp' in t and g.word(NOTIFIED) >> 3 & 1, f'farm: opens after Maria: {t[:120]!r}')
    g.quest_bit(QUEST_FARM_HARVEST, 0); g.quest_bit(QUEST_FARM_HARVEST, 3); t = g.call()
    log('market' in t and g.has(IT['SEED']), f'farm: first harvest, the finding: {t[:200]!r}')


def t_warning(g):
    g.setflag(FL['BADGE04']); t = g.call()
    log('Absol' in t and 'Route 309' in t, f'warning: opens after Tork: {t[:120]!r}')
    g.hour(12); g.warp_at('Route309', (109, 11)); shot(g, 'absol_day')
    log(not g.objs_at(109, 10), f'Route 309 by day: no Absol {g.objects()}')
    g.hour(22); g.warp_at('Route309', (109, 11)); shot(g, 'absol_night')
    log(g.objs_at(109, 10), f'Route 309 at night: the Absol stands there {g.objs_at(109, 10)}')
    g.face('UP'); g.press('A', after=30)
    for _ in range(30):
        if not g.on('CB2_Overworld'): break
        g.press('A', after=30)
    g.e.frames(300); shot(g, 'absol_battle')
    sp = g.enemy()
    log(not g.on('CB2_Overworld'), f'talking to it starts a battle (cb2 {g.cb2():#x})')
    back = g.fight(); g.idle(key='A'); shot(g, 'absol_after_ko')
    log(back and not g.objs_at(109, 10) and not g.flag(FL['SIGNED']), 'knocked out: it slips away')
    g.warp_at('Route309', (109, 11))
    log(g.objs_at(109, 10), 'next time at night it is back (cannot be missed)')
    g.catch('ABSOL'); g.go_at('Route309', (109, 11)); t = g.call(); shot(g, 'warning_find')
    log('omen' in t and g.has(IT['SCOPE']), f'warning: the finding and a Scope Lens: {t[:220]!r}')
    log('That makes four' in t, 'the fourth finding asks you to the lab')
    g.warp_at('Route309', (109, 11)); log(not g.objs_at(109, 10), 'caught: no Absol any more')
    g.hour(12)
    return sp


def t_league(g, signed):
    for b in range(2151, 2159): g.setflag(b)
    g.setflag(FL['ENTERED_E4'], False)
    g.warp_at('EverGrandeCity_PokemonLeague_1F', (9, 3)); g.face('UP'); t = g.talk(); shot(g, 'league_' + ('signed' if signed else 'nosig'))
    if signed:
        log(g.flag(FL['ENTERED_E4']) and 'go forth' in t, f'League: signed, the guards step aside: {t[-120:]!r}')
    else:
        log(not g.flag(FL['ENTERED_E4']) and 'Professor Palm' in t, f'League: eight Badges but no signature: {t[-160:]!r} at {g.pos()} {g.objects()}')
    g.setflag(FL['BADGE05'], False); g.setflag(FL['BADGE07'], False)


def t_lab(g):
    g.setvar(VAR['TELOK'], 4); g.go_to('TelokTown_PalmLabs', 0); t = g.call(600); shot(g, 'lab_evening')
    log('That evening' in t and g.flag(FL['SIGNED']), f'the evening in the lab, Palm signs: {t[:300]!r}')
    log('Route 309' in t and 'Railway Tunnels' in t and 'Corsola' not in t, 'he reads out only the findings he has')
    g.go_to('TelokTown_PalmLabs', 0); t = g.call(400); log(t == '', 'only once')


def t_sea(g):
    out(g); g.setflag(FL['BADGE05']); t = g.call(600); log(t == '', 'Mo\'s Badge but no Surf: not yet')
    g.setflag(FL['HM_SURF']); t = g.call()
    log('Route 312' in t, f'sea: opens after Mo, with Surf: {t[:120]!r}')
    saved = g.e.read(g.sb1() + B_ITEMS, 120); k = g.key()
    g.e.write(g.sb1() + B_ITEMS, b''.join(struct.pack('<HH', 300 + i, 1 ^ k) for i in range(30)))   # a full pocket
    g.catch('TENTACOOL', 'WINGULL', 'FINIZEN', 'PELIPPER', 'TORPESQUID', 'CHINCHOU', 'LANTURN'); t = g.call(); shot(g, 'sea_find')
    log('Corsola' in t and 'PC' in t and not g.has(IT['MYSTIC']), f'sea: the finding; full Bag, so the Mystic Water goes to the PC: {t[:260]!r}')
    g.e.write(g.sb1() + B_ITEMS, saved)
    g.setflag(FL['BADGE05'], False)


def t_loose(g):
    g.setflag(FL['MATT']); t = g.call()
    log('Stunfisk' in t, f'let loose: opens after Matt: {t[:120]!r}')
    g.warp_at('DampPath', (30, 14)); shot(g, 'stunfisk')
    log(g.objs_at(30, 13), f'Damp Path: the Stunfisk lies in the mud {g.objects()}')
    g.face('UP'); g.press('A', after=30)
    for _ in range(30):
        if not g.on('CB2_Overworld'): break
        g.press('A', after=30)
    g.e.frames(300)
    sp = g.enemy()
    log(not g.on('CB2_Overworld'), 'talking to it starts a battle')
    g.fight(); g.idle(key='A'); log(not g.objs_at(30, 13), 'knocked out: it wriggles off')
    g.warp_at('DampPath', (30, 14)); log(g.objs_at(30, 13), 'and it is back next time')
    g.catch('STUNFISK'); g.warp_at('DampPath', (30, 14)); log(not g.objs_at(30, 13), 'caught: gone')
    out(g); t = g.call()
    log('banned' in t and g.has(IT['CAPSULE']), f'let loose: the finding and an Ability Capsule: {t[:220]!r}')
    return sp


def t_after(g):
    prof = next(o for o in json.load(open(WT + '/data/maps/TelokTown_PalmLabs/map.json'))['object_events'] if o.get('local_id') == 'LOCALID_PALM_LABS_PROF')
    g.warp_at('TelokTown_PalmLabs', (prof['x'], prof['y'] + 1)); g.face('UP'); t = g.talk()
    log('All six' in t, f'Palm with all six: {t[:100]!r}')
    g.warp_at('KantuFalls_VisitorCentre', (16, 3)); g.face('UP'); t = g.talk(); shot(g, 'wall')
    log(all(w in t for w in ('Under the city', 'quiet pond', 'warning', 'farm', 'Out at sea', 'Let loose')), f'the findings wall: {t!r}')


def t_dock(g):
    g.setflag(FL['GAME_CLEAR'])
    g.go_at('WavebreakTown', (5, 29)); t = g.call(300)
    log(t == '' and not g.flag(FL['MET_BOAT']) and not g.objs_at(6, 29), f'Wavebreak from anywhere else: no Palm {t!r} {g.flag(FL["MET_BOAT"])} {g.objects()} {g.pos()}')
    g.warpto('FurongVillage', 0); log(g.at('FurongVillage'), f'in Furong Village {g.pos()}')
    g.go_at('WavebreakTown', (5, 29)); t = g.call(300); shot(g, 'dock')
    log('Tiksi' in t and 'visitor centre' in t and g.flag(FL['MET_BOAT']) and not g.objs_at(6, 29), f'off the boat from Tiksi: Palm: {t[:160]!r}')
    g.warpto('FurongVillage', 0); g.go_at('WavebreakTown', (5, 29)); t = g.call(300)
    log(t == '', 'only the first time')


def t_warning_absol(g):
    sp = t_warning(g); log(sp == SPECIES_ABSOL, f'the battle is with an Absol ({sp})')


def t_loose_stunfisk(g):
    sp = t_loose(g); log(sp == SPECIES_STUNFISK_GALAR, f'the battle is with a Galarian Stunfisk ({sp})')


STEPS = [t_timah, t_seng, t_tunnels, t_pond, t_farm, t_warning_absol, lambda g: t_league(g, False), t_lab,
         lambda g: t_league(g, True), t_sea, t_loose_stunfisk, t_after, t_dock]


def main():
    g = Game(sys.argv[1], int(os.environ.get('G7_PORT', 2345)))
    g.e.frames(400); g.e.press('START', after=120); g.e.press('SELECT', after=500); g.idle(); g.club_party()
    for f in ([t_dock] if sys.argv[2:] == ['dock'] else STEPS):
        try: f(g)
        except Exception as ex: log(False, f'{getattr(f, "__name__", "step")}: {type(ex).__name__} {ex}')
    g.e.close() if hasattr(g.e, 'close') else g.e.stop()
    bad = [w for ok, w in ES.RESULTS if not ok]
    print(f'{len(ES.RESULTS) - len(bad)} passed, {len(bad)} failed')
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
