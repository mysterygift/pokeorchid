"""Phase G2 (docs/orchid/story_plan.md, section 2) played headless: Palm's aide and Surf, Captain Hassan, the Gym licences, the
rock Pokémon on Mt. Batok's east side and Strength's hiker, Mt. Drake 3F, the angler's Old Rod, Cut at the casino and Uncle Seng.

Build a harness ROM in an APFS clone (dev_scripts/mgba_headless/harness_build.sh), then, with the Pillow venv:
  G2_RUNNER=<runner patched to a private port> G2_PORT=<port> <venv python> dev_scripts/g2_moves/play.py <dir>/h [test ...]
Screenshots go to shots/ beside this file (ignored by git).
"""
import json, os, re, struct, sys
from collections import deque

WT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '../..'))
sys.path.insert(0, WT + '/dev_scripts/voyages/sevii'); sys.path.insert(0, WT + '/dev_scripts/mgba_headless')
import gba                                                                                    # noqa: E402
gba.RUNNER = os.environ.get('G2_RUNNER', gba.RUNNER)
import emu_sevii as ES                                                                        # noqa: E402

OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'shots') + '/'; os.makedirs(OUT, exist_ok=True)
G = json.load(open(WT + '/data/maps/map_groups.json'))
WHERE = {f: (gi, G[g].index(f)) for gi, g in enumerate(G['group_order']) for f in G[g]}

# SaveBlock offsets and constants (compiled from the headers with offsetof, 25 December 2026)
FLAGS, VARS, CAUGHT, SEEN = 0x1270, 0x139C, 13861, 13720
B_ITEMS, B_KEY, B_TM, ENC, COINS = 1376, 1496, 1680, 172, 1172
LESSON, LESSONS_DONE, CASINO = 751, 752, 807                                                  # CASINO: bits 1-3
MOVE_SURF, MOVE_DIVE, MOVE_CUT = 57, 291, 15
ITEM_HM01, ITEM_HM03, ITEM_HM04, ITEM_HM08, ITEM_OLD_ROD, ITEM_LUCKY_EGG, ITEM_COIN_CASE = 682, 684, 685, 689, 709, 470, 718
F = dict(STRENGTH_ON=2185, BADGE05=2155, BADGE06=2156, HM_SURF=122, HM_STRENGTH=106, HM_DIVE=0x7B)
SUB1 = [1, 1, 2, 3, 2, 3, 0, 0, 0, 0, 0, 0, 2, 3, 1, 1, 3, 2, 2, 3, 1, 1, 3, 2]                 # where the moves' substruct sits


class Game(ES.Game):
    def __init__(self, rom, port):
        self.e = gba.Emu(rom + '.gba', rom + '.elf', port=port)

    def setflag(self, fid, on=True):
        a = self.sb1() + FLAGS + fid // 8; v = self.e.read(a, 1)[0]
        self.e.write(a, bytes([v | 1 << fid % 8 if on else v & ~(1 << fid % 8)]))

    def warpto(self, folder, warp=0):
        g, n = WHERE[folder]; e = self.e
        e.press('R', 'START', after=60); e.press('A', after=30); e.press('DOWN'); e.press('A', after=30)
        for _ in range(g): e.press('UP', after=4)
        e.press('A', after=20)
        for _ in range(n): e.press('UP', after=4)
        e.press('A', after=20)
        for _ in range(warp): e.press('UP', after=4)
        e.press('A', after=260); self.idle(); self.e.frames(60); self.idle()
        self.e.write(self.sb1() + VARS + 2 * 0x21, struct.pack('<H', 999))                  # VAR_REPEL_STEP_COUNT: no wild battles
        return self.pos()

    def warp_at(self, folder, at):
        """the debug warp, landing on the square `at` (sWarpDestination, warp id -1)"""
        g, n = WHERE[folder]; e = self.e
        e.press('R', 'START', after=60); e.press('A', after=30); e.press('DOWN'); e.press('A', after=30)
        for _ in range(g): e.press('UP', after=4)
        e.press('A', after=20)
        for _ in range(n): e.press('UP', after=4)
        e.press('A', after=20); e.press('A', after=2)
        e.write(e.sym('sWarpDestination'), struct.pack('<bbbxhh', g, n, -1, at[0], at[1]))
        e.frames(240); self.idle()
        self.e.write(self.sb1() + VARS + 2 * 0x21, struct.pack('<H', 999))

    def cb2(self):
        return self.e.r32(self.e.sym('gMain') + 4) & ~1

    def on(self, fn):
        return self.cb2() == self.e.sym(fn) & ~1

    def club_party(self):
        e = self.e; e.press('R', 'START', after=60); e.press('DOWN', after=6); e.press('DOWN', after=6); e.press('A', after=30)
        for _ in range(10): e.press('DOWN', after=6)
        e.press('A', after=120); self.idle()
        for i in range(6): e.write(e.sym('gParties') + i * 100 + 84, bytes([100]))          # Lv 100 in name, so Repel keeps every wild one off

    def text(self):
        out = ''
        for c in self.e.read(self.e.sym('gStringVar4'), 0x400):
            if c == 0xFF: break
            out += ES.CHARS.get(c, '?')
        return out.replace('\n', ' ')

    def at(self, folder):
        return self.pos()[2:] == WHERE[folder]

    def objects(self):
        """[(graphicsId, x, y)] of the object events on screen, in map squares"""
        base = self.e.sym('gObjectEvents'); out = []
        for i in range(16):
            b = self.e.read(base + i * 0x24, 0x24)
            if b[0] & 1:
                x, y = struct.unpack('<hh', b[0x10:0x14])
                if b[8] not in (0xFE, 0xFF): out.append((struct.unpack('<H', b[4:6])[0], x - 7, y - 7))   # not the follower or the player
        return out

    def talk(self, presses=40):
        """press A at what's in front, and gather every page of text it shows"""
        seen = []; self.press('A', after=30)
        for _ in range(presses):
            t = self.text()
            if t and (not seen or seen[-1] != t): seen.append(t)
            if not self.busy(): break
            self.press('A', after=30)
        self.idle()
        return ' / '.join(seen)

    def go(self, folder, goal, surf=False):
        return ES.walk_to(self, folder, goal, surf)

    def caught(self, n):
        """register the first n national species as caught (and seen)"""
        sb1 = self.sb1(); full, rest = divmod(n, 8)
        for base in (CAUGHT, SEEN):
            self.e.write(sb1 + base, bytes([0xFF] * full + ([(1 << rest) - 1] if rest else [])))

    def party_moves(self, slot, moves):
        """overwrite a party Pokémon's first moves (decrypt, set, checksum, encrypt)"""
        a = self.e.sym('gParties') + slot * 100; b = bytearray(self.e.read(a, 80))
        pid, ot = struct.unpack_from('<II', b, 0); key = pid ^ ot
        sec = [struct.unpack_from('<I', b, 32 + 4 * i)[0] ^ key for i in range(12)]
        raw = bytearray(b''.join(struct.pack('<I', w) for w in sec)); o = SUB1[pid % 24] * 12
        for i, m in enumerate(moves):
            v = struct.unpack_from('<H', raw, o + 2 * i)[0]; struct.pack_into('<H', raw, o + 2 * i, (v & ~0x7FF) | m)
            raw[o + 8 + i] = (raw[o + 8 + i] & 0x80) | 15                                    # some PP
        sec = [struct.unpack_from('<I', raw, 4 * i)[0] for i in range(12)]
        struct.pack_into('<H', b, 28, sum(w + (w >> 16) for w in sec) & 0xFFFF)
        for i, w in enumerate(sec): struct.pack_into('<I', b, 32 + 4 * i, w ^ key)
        self.e.write(a, bytes(b))

    def key(self):
        return struct.unpack('<H', self.e.read(self.e.r32('gSaveBlock2Ptr') + ENC, 2))[0]

    def pocket(self, off, n):
        k = self.key(); d = self.e.read(self.sb1() + off, 4 * n)
        return [(struct.unpack_from('<H', d, 4 * i)[0], struct.unpack_from('<H', d, 4 * i + 2)[0] ^ k) for i in range(n)]

    def has(self, item):
        return any(i == item and q for off, n in ((B_ITEMS, 30), (B_KEY, 30), (B_TM, 64)) for i, q in self.pocket(off, n))

    def give(self, off, item, qty=1):
        """into the first empty slot of a pocket"""
        k = self.key(); a = self.sb1() + off
        for i, (it, q) in enumerate(self.pocket(off, 30)):
            if it == 0:
                self.e.write(a + 4 * i, struct.pack('<HH', item, qty ^ k)); return

    def take(self, off, item):
        """empties the pocket slot holding item"""
        for i, (it, q) in enumerate(self.pocket(off, 64 if off == B_TM else 30)):
            if it == item: self.e.write(self.sb1() + off + 4 * i, struct.pack('<HH', 0, self.key()))

    def answer(self, word, key, presses=40):
        """press A until the question with `word` is up, answer it with `key` (A yes, B no), then read the rest"""
        seen = []; self.press('A', after=30)
        for _ in range(presses):
            t = self.text()
            if t and (not seen or seen[-1] != t): seen.append(t)
            if word in t: break
            self.press('A', after=30)
        self.e.frames(40); self.press(key, after=30)
        for _ in range(presses):
            t = self.text()
            if t and (not seen or seen[-1] != t): seen.append(t)
            if not self.busy(): break
            self.press('A', after=30)
        self.idle()
        return ' / '.join(seen)

    def coins(self, n=None):
        a = self.sb1() + COINS
        if n is not None: self.e.write(a, struct.pack('<H', n ^ self.key()))
        return struct.unpack('<H', self.e.read(a, 2))[0] ^ self.key()


def log(ok, what): ES.log(ok, what)
def shot(g, n): g.e.shot(OUT + n + '.png')


# ---------------------------------------------------------------- the tests

def t_aide(g):
    p = g.warpto('SenokoCity_EastTosaReserve3_Gateway', 0)
    log(g.go('SenokoCity_EastTosaReserve3_Gateway', (4, 5)), f'gatehouse: beside the aide {g.pos()}')
    g.face('UP'); g.caught(12); t = g.talk(); shot(g, 'aide_1_short')
    n = int(re.search(r'registered (\d+) kinds', t).group(1)) if re.search(r'registered (\d+) kinds', t) else -1
    log(0 < n < 30 and not g.flag(F['HM_SURF']), f'{n} species: no Surf yet: {t[:110]!r}')
    g.caught(30); g.face('UP'); t = g.talk(); shot(g, 'aide_2_surf')
    log(g.flag(F['HM_SURF']) and g.has(ITEM_HM03), f'30 species: HM03 Surf given: {t[:160]!r}')
    t = g.talk(); log('Mo' in t, f'after: points at Mo {t[:100]!r}')


def t_hassan(g):
    g.warpto('SenokoCity', 0)
    m = json.load(open(WT + '/data/maps/SenokoCity/map.json'))
    h = next(o for o in m['object_events'] if o['script'] == 'SenokoCity_EventScript_CaptainHassan')
    for d, (dx, dy) in (('UP', (0, 1)), ('DOWN', (0, -1)), ('LEFT', (1, 0)), ('RIGHT', (-1, 0))):
        if g.go('SenokoCity', (h['x'] + dx, h['y'] + dy)): break
    g.face(d); had = g.has(ITEM_HM03); t = g.talk(); shot(g, 'hassan')
    log('ferry' in t and g.has(ITEM_HM03) == had, f'Captain Hassan: no HM, keeps his lines: {t[:120]!r}')


def t_batok(g):
    ROCKS = lambda: [(x, y) for gid, x, y in g.objects() if gid & 0x4000]   # species objects (OBJ_EVENT_MON)
    for folder, warp, door in (('MtBatok_East_1F', 0, (33, 29)), ('MtBatok_East_2F', 0, (6, 27))):
        p = g.warpto(folder, warp); r = ROCKS(); shot(g, f'batok_{folder[-2:]}_shut')
        log(door in r and len(r) == 3, f'{folder}: from outside, rock Pokémon in the doorway {r}')
        p0 = g.pos(); g.step('UP'); g.idle(); log(g.pos() == p0, f'{folder}: can\'t step in {g.pos()}')
        g.face('UP'); t = g.talk(); log('budge' in t, f'{folder}: their line {t[:90]!r}')
        g.step('DOWN'); g.idle(); g.wait(120); log(not g.at(folder), f'{folder}: and you can walk back out {g.pos()}')
    p = g.warpto('MtBatok_East_1F', 1); r = ROCKS()
    log(not r, f'East 1F from inside (an old save): no rock Pokémon {r}')
    g.setflag(F['BADGE05'])
    for folder in ('MtBatok_East_1F', 'MtBatok_East_2F'):
        p = g.warpto(folder, 0); r = ROCKS(); g.step('UP'); g.idle()
        log(not r and g.pos()[1] == p[1] - 1, f'{folder}: fifth Badge, doorway open {r} {g.pos()}')
    g.warpto('MtBatok_East_1F', 1)
    log(g.go('MtBatok_East_1F', (21, 14)), f'to the hiker {g.pos()}'); g.face('UP'); t = g.talk(); shot(g, 'batok_hiker')
    log(g.flag(F['HM_STRENGTH']) and g.has(ITEM_HM04), f'Strength hiker gives HM04: {t[:120]!r}')
    g.setflag(F['BADGE05'], False)


def t_drake(g):
    for t in (1986, 1987, 1988): g.setflag(t)                                             # the floor's three grunts, beaten
    p = g.warpto('MtDrake_3F', 1); shot(g, 'drake_3f')
    log(g.flag(F['STRENGTH_ON']), f'3F: boulders roll without Strength (flag on) at {p}')
    log(g.go('MtDrake_3F', (18, 22)), f'3F: by the old gap {g.pos()}')
    g.step('RIGHT'); g.idle(); log(g.pos()[:2] == (18, 22), f'3F: the gap is shut by the ledge {g.pos()}')
    g.go('MtDrake_3F', (12, 22)); g.idle()
    g.go('MtDrake_3F', (8, 17)); g.step('LEFT'); g.step('UP'); g.idle()
    log(g.pos()[:2] == (7, 16), f'3F: beside the first boulder {g.pos()}')
    before = sorted(o[1:] for o in g.objects() if o[1:] == (8, 16))
    g.step('RIGHT'); g.wait(60); g.idle(); after = [o[1:] for o in g.objects() if o[1:] in ((9, 16), (8, 16))]
    shot(g, 'drake_push'); log(before == [(8, 16)] and after == [(9, 16)], f'3F: pushed without Strength {before} -> {after}')


def t_licences(g):
    g.party_moves(0, [MOVE_SURF, MOVE_DIVE])
    g.warpto('CorralCity_Gym', 0); g.wait(60)
    log(g.go('CorralCity_Gym', (19, 41)), f'Corral Gym: above the guide {g.pos()}'); g.face('DOWN'); t = g.talk(); shot(g, 'guide_no_badge5')
    log("Mo's Badge" in t, f'guide checks for Mo\'s Badge: {t[-110:]!r}')
    g.setflag(F['BADGE05']); t = g.talk(); log('licence' in t, f'guide with Badge 5: {t[-150:]!r}')
    # surf onto the first pool, then dive where it's deep, with Badge 5 and not 6
    m = json.load(open(WT + '/data/maps/CorralCity_Gym/map.json')); L = ES.MA.Layout(m['layout'])
    W, H = 33, 44; water = {(x, y) for y in range(H) for x in range(W) if ES.C.is_water(L.beh(x, y))}
    best = None
    for (x, y) in sorted(water, key=lambda c: -c[1]):
        for dx, dy, d in ((0, 1, 'UP'), (0, -1, 'DOWN'), (1, 0, 'LEFT'), (-1, 0, 'RIGHT')):
            s = (x + dx, y + dy)
            if s not in water and ES.path('CorralCity_Gym', g.pos()[:2], s) is not None: best = (s, d, (x, y)); break
        if best: break
    g.go('CorralCity_Gym', best[0]); g.face(best[1]); g.press('A', after=40); g.press('A', after=200); g.idle(key='A')
    log(g.e.r8('gPlayerAvatar') & 8, f'Surfed in the Gym with Badge 5 (avatar flags {g.e.r8("gPlayerAvatar"):#x}) at {g.pos()}')
    deep = [(x, y) for (x, y) in water if ES.MA.mb()[1].get(L.beh(x, y)) == 'MB_DEEP_WATER']
    ok = False
    for c in sorted(deep, key=lambda c: abs(c[0] - g.pos()[0]) + abs(c[1] - g.pos()[1])):
        p = ES.path('CorralCity_Gym', g.pos()[:2], c, surf=True)
        if p is None: continue
        for d in p: g.step1(d)
        g.press('A', after=40); shot(g, 'dive_prompt'); g.press('A', after=300); g.idle(key='A'); ok = g.at('Underwater_CorralCity_Gym'); break
    shot(g, 'dive_down'); log(ok, f'Dived in Marina\'s Gym without her Badge: now at {g.pos()}')
    g.setflag(F['BADGE05'], False)


def t_angler(g):
    g.warpto('TimahCity', 0)
    log(g.go('TimahCity', (22, 35)), f'Timah: beside the angler {g.pos()}'); g.face('RIGHT'); t = g.talk(); shot(g, 'angler')
    log(g.has(ITEM_OLD_ROD), f'angler gives the Old Rod: {t[:140]!r}')
    t = g.talk(); log('Any water' in t, f'and after: {t[:80]!r}')


def t_casino(g):
    g.give(B_KEY, ITEM_COIN_CASE); g.coins(1200); g.setflag(0x102)                           # FLAG_RECEIVED_COIN_CASE: the old man has been
    a = g.e.r32('gSaveBlock3Ptr') + CASINO; v = g.e.read(a, 1)[0]; g.e.write(a, bytes([(v & ~0x0E) | 6 << 1]))   # JURAN_CASINO_REOPENED
    m = json.load(open(WT + '/data/maps/JuranCasino/map.json'))
    clerk = next(o for o in m['object_events'] if o['script'] == 'Casino_EventScript_PrizeClerk')
    g.warpto('JuranCasino', 0); g.wait(120); g.idle(); d = 'UP'
    log(g.go('JuranCasino', (clerk['x'], clerk['y'] + 2)), f'casino: at the prize window {g.pos()}')
    def until(word, n=8):
        for _ in range(n):
            if word in g.text(): return True
            g.press('A', after=50)
        return word in g.text()
    g.wait(30); g.face(d); g.wait(10)
    until('COINS', 12); g.wait(40); shot(g, 'casino_menu')                                   # the coins box comes up with the menu
    g.press('DOWN', after=10); g.press('A', after=90); log('Shall I fetch it' in g.text() and 'HM01' in g.text(), f'casino: the window offers Cut first {g.text()[:70]!r}')
    g.wait(60); shot(g, 'casino_cut_offer'); g.press('A', after=200); g.idle(key='A'); shot(g, 'casino_after')
    log(g.has(ITEM_HM01) and g.coins() == 200, f'HM01 Cut bought for 1,000 coins: has {g.has(ITEM_HM01)}, coins {g.coins()}')
    g.wait(30); g.face(d); g.wait(10); until('COINS', 12); g.wait(40); shot(g, 'casino_menu_after')
    g.press('B', after=60); t = g.text(); g.idle(key='B'); log('Mr. Mime' not in t, f'with Cut owned, straight to the Pokémon (B backs out): {t[:50]!r}')


def t_seng(g):
    sb3 = g.e.r32('gSaveBlock3Ptr'); g.e.write(sb3 + 416, bytes([2]))                         # ALLOTMENT_STATE_STARTED: the farm is the player's
    g.e.write(sb3 + LESSON, bytes([5])); g.e.write(sb3 + LESSONS_DONE, bytes([0x3E]))      # the market lesson, done
    m = json.load(open(WT + '/data/maps/PinestampAllotments/map.json'))
    seng = next(o for o in m['object_events'] if o['script'] == 'PinestampAllotments_EventScript_Seng')
    g.warpto('PinestampAllotments', 0); g.wait(60); g.idle()
    log(g.go('PinestampAllotments', (seng['x'] + 1, seng['y'])), f'Seng: beside him {g.pos()}')
    g.face('LEFT'); t = g.talk(30); shot(g, 'seng')
    log(g.has(ITEM_LUCKY_EGG) and not g.has(ITEM_HM01), f'Seng: a Lucky Egg, no HM01: {t[:200]!r}')


def t_sea(g):
    """Routes 312 to 314 run by sea from Wavebreak Town round to the Inka Seawall: no walking in at either end, Surf in at both"""
    g.party_moves(0, [MOVE_SURF]); surfing = lambda: bool(g.e.r8('gPlayerAvatar') & 8)
    for town, edge, face, sea in (('WavebreakTown', (11, 33), 'DOWN', 'Route312'), ('InkaSeawall', (8, 14), 'LEFT', 'Route314')):
        if town == 'WavebreakTown': g.warpto(town, 0)
        else:
            for t in range(10, 18): g.setflag(0x500 + t)                                   # the Seawall's Trainers, beaten
            g.warpto('InkaCity', 2); g.go('InkaCity', (0, 18)); g.step('LEFT'); g.idle()
        log(g.at(town) and g.go(town, edge), f'{town}: on the last square of land {g.pos()}')
        g.setflag(F['BADGE05'], False); g.step(face); g.step(face); g.idle(); g.press('A', after=60); g.idle(key='B')
        log(g.at(town) and g.pos()[:2] == edge and not surfing(), f'{town}: no way on foot or without Mo\'s Badge, still at {g.pos()}')
        g.setflag(F['BADGE05']); g.face(face); g.press('A', after=60); t = g.text(); g.press('A', after=200); g.idle(key='A')
        shot(g, 'sea_' + town)
        log(surfing(), f'{town}: Surf with Mo\'s Badge ({t[-60:]!r})')
        for _ in range(12):
            if g.at(sea): break
            g.step1(face)
        g.idle(); log(g.at(sea) and surfing(), f'{town}: surfed out onto {sea} {g.pos()}'); shot(g, 'sea_' + sea)
    g.setflag(F['BADGE05'], False)


def t_stamp(g, skip=False):
    """Hana's badge script opens the Permit on its stamp page and stamps Cut; frames into shots/stamp_*.png. With
    skip, A is pressed as the stamper falls and the page must close at once, stamped. Puts the Badges and Hana's flag
    back as they were, so the tests after it see the same game"""
    keep = [F['BADGE05'] - 4 + b for b in range(8)] + [0x500 + 265]                             # Badges 1-8, Hana beaten
    was = [g.flag(f) for f in keep]
    try:
        _stamp(g, skip)
    finally:
        for f, v in zip(keep, was): g.setflag(f, bool(v))


def _stamp(g, skip):
    for b in range(1, 8): g.setflag(F['BADGE05'] - 4 + b)                                      # Badges 2-8, so Lv 100s obey
    g.setflag(F['BADGE05'] - 4, False); g.setflag(0x500 + 265, False)
    g.warp_at('TimahCity_Gym', (7, 4)); g.face('UP'); g.press('A', after=60)
    for _ in range(60):                                                                         # through her lines
        if g.on('BattleMainCB2'): break
        g.press('A', after=30)
    log(g.on('BattleMainCB2'), 'Hana: battle started')
    for _ in range(600):                                                                        # win it
        if not (g.on('BattleMainCB2') or g.on('CB2_UpdatePartyMenu')): break
        if g.on('CB2_UpdatePartyMenu'):
            g.e.press('B', after=20)
            if g.on('CB2_UpdatePartyMenu'): g.e.press('DOWN', after=10); g.e.press('A', after=20); g.e.press('A', after=20)
        else:
            g.e.press('A', after=20)
    log(not g.on('BattleMainCB2'), f'Hana beaten (cb2 {g.cb2():#x})')
    card = False
    for _ in range(40):                                                                         # the badge line, then the card
        for _ in range(40):
            if g.on('CB2_TrainerCard'): card = True; break
            g.e.frames(2)
        if card: break
        g.e.press('A', after=2)
    log(card, 'the Permit opened by itself after the badge line')
    n = 0
    for i in range(160):
        if not g.on('CB2_TrainerCard'): break
        if skip and i == 34:
            g.e.press('A', hold=2, after=0)
        else:
            if i % 2 == 0 and not skip: g.e.shot(OUT + 'stamp_%03d.png' % n); n += 1
            g.e.frames(1)
        if skip: n = i
    if skip:
        log(n < 70, f'A as the stamper fell skipped to the end: the page closed {n} frames in, not 102')
    else:
        log(4 < n < 75, f'the certification ran {n * 2} frames, under two seconds, and closed by itself')
    for _ in range(120):
        if g.on('CB2_Overworld'): break
        g.e.frames(2)
    g.e.frames(60); g.idle(); shot(g, 'stamp_after')
    log(g.on('CB2_Overworld') and not g.busy() and g.flag(F['BADGE05'] - 4), f'back in the Gym with the Orchid Badge, script finished (cb2 {g.cb2():#x})')


def t_permit(g):
    """the Permit from the start menu: front, A to the back, A to the stamp page, B back, A on the page closes it"""
    e = g.e; e.press('START', after=40)
    acts = list(e.read(e.sym('sCurrentStartMenuActions'), e.r8('sNumStartMenuActions')))
    cur = e.r8('sStartMenuCursorPos')
    for _ in range((acts.index(4) - cur) % len(acts)): e.press('DOWN', after=8)
    e.press('A', after=10)
    for _ in range(90):
        if g.on('CB2_TrainerCard'): break
        e.frames(2)
    e.frames(60); shot(g, 'permit_front')
    e.press('A', after=70); shot(g, 'permit_back')
    e.press('A', after=70); shot(g, 'permit_stamps')
    from PIL import Image, ImageChops
    im = {k: Image.open(OUT + 'permit_%s.png' % k).convert('RGB') for k in ('front', 'back', 'stamps')}
    log(g.on('CB2_TrainerCard') and ImageChops.difference(im['back'], im['stamps']).getbbox() is not None
        and ImageChops.difference(im['front'], im['stamps']).getbbox() is not None, 'Permit: A on the back turned to a third face')
    e.press('B', after=70); shot(g, 'permit_back_again')
    card = (10 * 2, 10 * 2, 230 * 2, 150 * 2)                                                   # the grid behind it scrolls
    log(ImageChops.difference(im['back'].crop(card), Image.open(OUT + 'permit_back_again.png').convert('RGB').crop(card)).getbbox() is None,
        'Permit: B on the stamp page went back to the back')
    e.press('A', after=70); e.press('A', after=60)
    for _ in range(90):
        if not g.on('CB2_TrainerCard'): break
        e.frames(2)
    log(not g.on('CB2_TrainerCard'), 'Permit: A on the stamp page closed it')
    for _ in range(4): e.press('B', after=30)
    g.idle()


def t_diver(g):
    """Uncle Raj no longer gives Dive and sends you to the grey house; you can walk there from Corral City; the diver
    gives HM08 Dive whether you say Yes or No"""
    g.setflag(F['HM_DIVE'], False); g.take(B_TM, ITEM_HM08)
    g.warpto('CorralCity', 4)                                                                  # the Gym door, by Raj
    ok = g.go('CorralCity', (32, 16)); g.face('RIGHT'); t = g.talk(); shot(g, 'diver_1_raj')
    log(ok and 'grey house' in t and not g.has(ITEM_HM08) and not g.flag(F['HM_DIVE']),
        f'Uncle Raj: no HM, points at the grey house: {t[:200]!r}')
    edge = next(((0, y) for y in range(42) if g.go('CorralCity', (0, y))), None)
    g.step('LEFT'); g.e.frames(30)
    log(edge and g.at('PoketopiaCoastRoad'), f'walked to the west edge {edge} and onto the coast road {g.pos()}')
    ok = g.go('PoketopiaCoastRoad', (31, 39)); shot(g, 'diver_2_house')
    g.step('UP'); g.e.frames(120); g.idle()
    log(ok and g.at('PoketopiaCoastRoad_DiverHouse'), f'through the grey house door: {g.pos()}')
    log(g.go('PoketopiaCoastRoad_DiverHouse', (3, 6)), f'in front of the diver {g.pos()}')
    g.e.frames(30); g.face('UP'); g.e.frames(10); t = g.answer('love the sea', 'A'); shot(g, 'diver_3_yes')
    log("you'll love this" in t and g.has(ITEM_HM08) and g.flag(F['HM_DIVE']), f'Yes: HM08 Dive: {t[:200]!r}')
    t = g.talk(); log('every morning' in t and 'love the sea' not in t, f'after: {t[:120]!r}')
    g.setflag(F['HM_DIVE'], False); g.take(B_TM, ITEM_HM08)
    g.face('UP'); t = g.answer('love the sea', 'B'); shot(g, 'diver_4_no')
    log("come to love it" in t and g.has(ITEM_HM08) and g.flag(F['HM_DIVE']), f'No: HM08 Dive all the same: {t[:200]!r}')
    t = g.talk(); g.warpto('CorralCity', 4); g.go('CorralCity', (32, 16)); g.face('RIGHT'); t = g.talk()
    log('grey house' not in t and 'licence' in t, f'Uncle Raj once you have it: {t[:140]!r}')


TESTS = dict(aide=t_aide, hassan=t_hassan, batok=t_batok, drake=t_drake, angler=t_angler, seng=t_seng, casino=t_casino, sea=t_sea, stamp=t_stamp, stampskip=lambda g: t_stamp(g, True), permit=t_permit, diver=t_diver, licences=t_licences)   # licences last: it ends under water

if __name__ == '__main__':
    g = Game(sys.argv[1], int(os.environ.get('G2_PORT', 2345)))
    g.e.frames(400); g.e.press('START', after=120); g.e.press('SELECT', after=500); g.idle(); g.club_party()
    for name in sys.argv[2:] or TESTS:
        try:
            TESTS[name](g)
        except Exception as ex:
            log(False, f'{name}: {type(ex).__name__} {ex}')
    g.e.close() if hasattr(g.e, 'close') else g.e.stop()
    bad = [w for ok, w in ES.RESULTS if not ok]
    print(f'{len(ES.RESULTS) - len(bad)} passed, {len(bad)} failed')
    sys.exit(1 if bad else 0)
