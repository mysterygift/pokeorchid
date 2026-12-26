"""Phase G7 (docs/orchid/story_plan.md, section 1) played headless: Professor Palm's six quests, his calls, the evening in
the lab and his signature, the League's door guard, the Absol on Route 309 and the Stunfisk on the Damp Path, the findings
wall and its photos, the two Ranger corners and their own Pokemon, and Palm on Wavebreak's dock.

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
          MET_BOAT=229, GAME_CLEAR=2148, ENTERED_E4=263, COURTNEY_GONE=0x2D8)
VAR = dict(RESEARCH=0x408B, NORTH_RESERVE=0x40A1, TELOK=0x4051)
IT = dict(LEAF=214, PRISM=234, SCOPE=471, SEED=429, MYSTIC=427, CAPSULE=79, KINGS_ROCK=465)
DEX = dict(KOFFING=109, RATTATA=19, TOXEL=848, WEEZING=110, POLITOED=186, ABSOL=359, TENTACOOL=72, WINGULL=278,
           FINIZEN=963, PELIPPER=279, TORPESQUID=1028, CHINCHOU=170, LANTURN=171, STUNFISK=618)
SPECIES_ABSOL, SPECIES_STUNFISK_GALAR = 359, 992
QUEST_FARM_SOW, QUEST_FARM_HARVEST = 3, 5
HOLLOW = {616, 588, 60, 315, 415, 420, 61, 548, 270, 194, 186}      # Shelmet, Karrablast, ... (src/data/wild_encounters.json)
MEADOW = {831, 832, 179, 1313, 734, 672, 180, 396, 241}             # Wooloo, Dubwool, ...
PHOTOS = ['koffing', 'politoed', 'absol', 'combee', 'corsola', 'stunfisk/galar']   # minis.FINDINGS order
SPRITE = 0x44                                                       # sizeof(struct Sprite)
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

    def flee(self, tries=200):
        """Run: wait for the action menu (slow battle text), put its cursor on Run, press A"""
        menu = self.e.sym('OrchidActionCursorMove') + 0x3C     # the player's HandleInputChooseAction (three share the name)
        for _ in range(tries):
            if self.on('CB2_Overworld') and not self.busy(): return True
            if self.e.r32('gBattlerControllerFuncs') & ~1 == menu:
                self.e.write(self.e.sym('gActionSelectionCursor'), bytes([3]))   # B_ACTION_RUN's corner
                self.e.frames(4); self.press('A', after=60)
            else:
                self.press('B', after=20)
        return self.on('CB2_Overworld')

    def fight(self, presses=120):
        """mash A through a wild battle (Lv 100 Club party), back on the field after"""
        for _ in range(presses):
            if self.on('CB2_Overworld') and not self.busy(): break
            if self.on('CB2_UpdatePartyMenu'):
                for k in ('B', 'B', 'DOWN', 'A', 'A'): self.press(k, after=20)
            self.press('A', after=30)
        return self.on('CB2_Overworld')


    def cell(self, x, y):
        L = self.e.sym('gBackupMapLayout'); w = self.e.r32(L); m = self.e.r32(L + 8)
        return self.e.r16(m + 2 * ((x + 7) + (y + 7) * w)) & 1023

    def wall_photos(self):
        """the findings wall's Pokemon sprites in use: their finding numbers"""
        base, cb = self.e.sym('gSprites'), self.e.sym('SpriteCB_WallPhoto') & ~1
        out = []
        for i in range(64):
            a = base + i * SPRITE
            if self.e.r16(a + 0x3E) & 1 and self.e.r32(a + 0x1C) & ~1 == cb:
                out.append(struct.unpack('<h', self.e.read(a + 0x2E, 2))[0])
        return sorted(out)

    def step(self, d):
        self.e.press(d, hold=6, after=20)

    def wild(self, xy_a, xy_b, n, steps=600):
        """walk between two cells in tall grass until n wild battles; their species (running from each)"""
        seen = []
        self.setvar(0x4021, 0)                   # the debug warp leaves a Repel running (VAR_REPEL_STEP_COUNT)
        for _ in range(steps):
            if len(seen) >= n: break
            x, y = self.pos()[:2]
            d = ('DOWN' if y < xy_b[1] else 'UP') if xy_a[0] == xy_b[0] else ('RIGHT' if x < xy_b[0] else 'LEFT')
            if (x, y) == xy_b: d = {'DOWN': 'UP', 'UP': 'DOWN', 'RIGHT': 'LEFT', 'LEFT': 'RIGHT'}[d]
            self.step(d)
            if not self.on('CB2_Overworld') or self.busy():
                self.e.frames(300); seen.append(self.enemy()); self.flee()
        return seen


def wall_table():
    """src/data/palm_wall.h: the wall's metatiles for each set of findings"""
    import re
    t = open(WT + '/src/data/palm_wall.h').read()
    rows = re.findall(r'\[(\d+)\] = \{(.*)\},', t)
    return {int(k): [[int(v, 16) for v in re.findall(r'0x[0-9A-F]+', r)] for r in re.findall(r'\{([^{}]*)\}', body)] for k, body in rows}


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
    log('meadow' in t and g.has(IT['SEED']), f'farm: first harvest, the finding, a nudge to the meadow: {t[:200]!r}')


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
    check_wall(g, list(range(6)), 'wall_six')
    log(open_bag_and_back(g) and g.wall_photos() == list(range(6)), f'back from the Bag, the photos are still there {g.wall_photos()}')
    g.face('UP'); t = g.talk(); shot(g, 'wall')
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


def check_wall(g, heard, name):
    g.warp_at('KantuFalls_VisitorCentre', (16, 3)); g.idle(); shot(g, name)
    tab = wall_table()[sum(1 << i for i in heard)]
    cells = [[g.cell(12 + c, r) for c in range(9)] for r in range(2)]
    log(cells == tab, f'findings wall, {len(heard)} heard: the cards are up {cells[0]}')
    log(g.wall_photos() == sorted(heard), f'and their Pokemon sprites: {g.wall_photos()}')


def t_wall_bare(g):
    check_wall(g, [], 'wall_bare')
    log(g.cell(13, 2) == g.cell(17, 2) and g.cell(20, 2) == g.cell(17, 2), 'the two pot plants have gone')
    out(g)


def t_corners_closed(g):
    g.warp_at('NorthTosaReserve', (18, 92)); shot(g, 'hollow_closed')
    log(g.objs_at(17, 92), f'North Reserve: a Ranger stands in the hollow\'s gap {g.objects()}')
    g.face('LEFT'); t = g.talk()
    log('shut' in t, f'he says it is shut: {t[:120]!r}')
    g.step('LEFT'); log(g.pos()[:2] == (18, 92), f'and you cannot pass {g.pos()}')
    g.warp_at('NorthTosaReserve', (18, 93)); g.step('LEFT'); g.step('LEFT')
    log(g.pos()[:2] == (18, 93), f'nor round him by the tree tops {g.pos()}')
    g.warp_at('SouthTosaReserve', (48, 44)); shot(g, 'meadow_closed')
    log(g.objs_at(47, 44), f'South Reserve: a Ranger in the meadow\'s gap {g.objects()}')
    g.face('LEFT'); t = g.talk()
    log('farm Pokémon' in t or 'farm Pok' in t, f'she says why: {t[:120]!r}')
    g.step('LEFT'); log(g.pos()[:2] == (48, 44), 'you cannot pass')
    g.warp_at('SouthTosaReserve', (48, 45)); g.step('LEFT'); g.step('LEFT')
    log(g.pos()[:2] == (48, 45), f'nor round her {g.pos()}')


def t_hollow(g):
    w = g.word(CLAIMED)
    g.setword(CLAIMED, w & ~2); g.warp_at('NorthTosaReserve', (18, 92))
    log(g.objs_at(17, 92), 'heard while you are there: he is still in the gap')
    g.setword(CLAIMED, w); g.face('LEFT'); t = g.talk(); g.idle(); shot(g, 'hollow_open')
    log('singing' in t and g.objs_at(18, 91) and not g.objs_at(17, 92), f'spoken to, he steps aside: {t[:100]!r} {g.objects()}')
    for _ in range(3): g.step('LEFT')
    log(4 <= g.pos()[0] <= 15 and g.pos()[1] == 92, f'into the hollow {g.pos()}')
    g.warp_at('NorthTosaReserve', (18, 92)); log(g.objs_at(18, 91) and not g.objs_at(17, 92), 'next time he stands aside already')
    g.warp_at('NorthTosaReserve', (5, 91)); seen = g.wild((5, 91), (5, 93), 6)
    log(seen and set(seen) <= HOLLOW and set(seen) & {616, 588}, f'the hollow has its own Pokemon (Shelmet, Karrablast): {seen}')


def t_meadow(g):
    g.warp_at('SouthTosaReserve', (48, 44)); shot(g, 'meadow_open')
    log(g.objs_at(48, 43) and not g.objs_at(47, 44), f'after the farm the Ranger stands aside {g.objects()}')
    g.face('UP'); t = g.talk(); log('Wooloo' in t, f'she says: {t[:100]!r}')
    for _ in range(4): g.step('LEFT')          # the first turns you round
    log(32 <= g.pos()[0] <= 45 and g.pos()[1] == 44, f'into the meadow {g.pos()}')
    g.warp_at('SouthTosaReserve', (35, 41)); seen = g.wild((35, 41), (35, 43), 8)
    log(seen and set(seen) <= MEADOW and set(seen) & {831, 832}, f'the meadow has its own Pokemon (Wooloo): {seen}')


def t_wall_three(g):
    check_wall(g, [0, 1, 3], 'wall_three')
    out(g)


def open_bag_and_back(g):
    g.press('START', after=40)
    acts = g.e.read(g.e.sym('sCurrentStartMenuActions'), 9); want = list(acts).index(2)    # MENU_ACTION_BAG
    for _ in range(12):
        if g.e.r8('sStartMenuCursorPos') == want: break
        g.press('DOWN', after=10)
    g.press('A', after=150); g.press('B', after=250); g.idle()
    return g.on('CB2_Overworld')


def pal_file(path):
    rows = open(WT + '/graphics/pokemon/' + path + '/overworld_normal.pal').read().split('\n')[3:19]
    return [(int(r) >> 3) | (int(gg) >> 3) << 5 | (int(b) >> 3) << 10 for r, gg, b in (x.split() for x in rows)]


def t_wall_all(g):
    """every set of findings: the cards, each photo in its own colours, and nobody in the room left without a palette"""
    tab = wall_table(); bad = []; most = 0
    base, cb = g.e.sym('gSprites'), g.e.sym('SpriteCB_WallPhoto') & ~1
    for subset in range(64):
        g.setword(CLAIMED, 1 << 31 | subset)
        g.warp_at('KantuFalls_VisitorCentre', (16, 3)); g.idle()
        cells = [[g.cell(12 + c, r) for c in range(9)] for r in range(2)]
        tags = struct.unpack('<16H', g.e.read(g.e.sym('sSpritePaletteTags'), 32))
        most = max(most, sum(t != 0xFFFF for t in tags))
        photos, homeless = {}, 0
        for i in range(64):
            a = base + i * SPRITE
            if not g.e.r16(a + 0x3E) & 1: continue
            pn = g.e.r8(a + 5) >> 4
            if tags[pn] == 0xFFFF: homeless += 1
            if g.e.r32(a + 0x1C) & ~1 == cb:
                photos[struct.unpack('<h', g.e.read(a + 0x2E, 2))[0]] = pn
        want = [i for i in range(6) if subset >> i & 1]
        colours = all(list(struct.unpack('<16H', g.e.read(g.e.sym('gPlttBufferUnfaded') + 0x200 + 32 * pn, 32)))[1:] ==
                      pal_file(PHOTOS[i])[1:] for i, pn in photos.items())
        if cells != tab[subset] or sorted(photos) != want or not colours or homeless:
            bad.append((subset, cells == tab[subset], sorted(photos), colours, homeless))
        if subset in (0b010101, 0b101010, 63): shot(g, 'wall_%02d' % subset)
    log(not bad, f'all 64 sets of findings: cards, photos in their own colours, every sprite has a palette (most palettes in use {most} of 16) {bad[:6]}')
    g.setword(CLAIMED, 1 << 31 | 63); g.setflag(FL['COURTNEY_GONE'], False)
    g.warp_at('KantuFalls_VisitorCentre', (9, 4)); g.idle()                # the carpet in the middle: everyone in the room loads
    for d in ('LEFT', 'LEFT', 'RIGHT', 'RIGHT', 'RIGHT'): g.step(d)
    g.e.frames(60); shot(g, 'wall_crowd')
    tags = struct.unpack('<16H', g.e.read(g.e.sym('sSpritePaletteTags'), 32)); used = sum(t != 0xFFFF for t in tags)
    homeless = sum(1 for i in range(64) if g.e.r16(base + i * SPRITE + 0x3E) & 1 and tags[g.e.r8(base + i * SPRITE + 5) >> 4] == 0xFFFF)
    n = len(g.objects())
    log(n == 14 and len(g.wall_photos()) == 6 and used <= 16 and not homeless,
        f'all 14 people, the follower and six photos at once: {used} of 16 palettes, {homeless} sprites without one ({n} people)')


def t_warning_absol(g):
    sp = t_warning(g); log(sp == SPECIES_ABSOL, f'the battle is with an Absol ({sp})')


def t_loose_stunfisk(g):
    sp = t_loose(g); log(sp == SPECIES_STUNFISK_GALAR, f'the battle is with a Galarian Stunfisk ({sp})')


STEPS = [t_timah, t_wall_bare, t_seng, t_tunnels, t_corners_closed, t_pond, t_hollow, t_farm, t_meadow, t_wall_three, t_warning_absol, lambda g: t_league(g, False), t_lab,
         lambda g: t_league(g, True), t_sea, t_loose_stunfisk, t_after, t_wall_all, t_dock]


def main():
    g = Game(sys.argv[1], int(os.environ.get('G7_PORT', 2345)))
    g.e.frames(400); g.e.press('START', after=120); g.e.press('SELECT', after=500); g.idle(); g.club_party()
    pick = {'dock': [t_dock], 'wall': [t_wall_all]}
    for f in (pick[sys.argv[2]] if sys.argv[2:] else STEPS):
        try: f(g)
        except Exception as ex: log(False, f'{getattr(f, "__name__", "step")}: {type(ex).__name__} {ex}')
    g.e.close() if hasattr(g.e, 'close') else g.e.stop()
    bad = [w for ok, w in ES.RESULTS if not ok]
    print(f'{len(ES.RESULTS) - len(bad)} passed, {len(bad)} failed')
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
