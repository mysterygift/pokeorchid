"""Mt. Batok played headless after install_batok.py.
  KH_RUNNER=<runner> KH_PORT=<port> <venv python> dev_scripts/kantu_haru/play_batok.py <dir>/f test ...
Tests: doors west east summit bridges surf strength rocks jirachi rescue, and people:<Map> things:<Map>"""
import play_four as F, sys, json, re, os, struct
from play_four import GP, C, G4, log, shot, WT, MB
A = 'MtBatok_'; WHERE = GP.G2.WHERE; FOLDER = {json.load(open(WT + '/data/maps/%s/map.json' % n))['id']: n for n in WHERE}
NEAR = GP.DIRS; STR = GP.STRENGTH


class Map(F.Map):
    def path(s, start, goal, people=()):
        return super().path(start, goal, set(people) | {(w['x'], w['y']) for w in s.j['warp_events']} - {goal, start})
def mk(n): m = Map(n); m.h_ = len(m.g); m.h = 3; return m
F.mk = mk
def warps(n): return [(w['x'], w['y'], FOLDER[w['dest_map']], int(w['dest_warp_id'])) for w in json.load(open(WT + '/data/maps/%s/map.json' % n))['warp_events']]


class G(G4):
    def surfing(self): return bool(self.e.r8(self.e.sym('gPlayerAvatar')) & 8)
    def through(self, n, i, label=''):
        """walk to way i of map n and through it"""
        x, y, to, k = warps(n)[i]; M = mk(n); b = M.cell(x, y)[2]; ok = True
        if b == MB['MB_NON_ANIMATED_DOOR']: ok = self.walk(M, (x, y + 1)); d = 'UP'
        elif b == MB['MB_SOUTH_ARROW_WARP']: ok = self.walk(M, (x, y)); d = 'DOWN'
        else:
            c = next(((x + dx, y + dy), d) for (dx, dy), d in {(0, 1): 'UP', (1, 0): 'LEFT', (-1, 0): 'RIGHT', (0, -1): 'DOWN'}.items() if not M.cell(x + dx, y + dy)[0]); ok = self.walk(M, c[0]); d = c[1]
        if not ok: return log(False, '%s: could not reach way %d' % (n, i))
        if self.cross(d, to, '%s%s way %d' % (label, n, i)):
            wx, wy = warps(to)[k][:2]; p = self.pos()[:2]; log(abs(p[0] - wx) + abs(p[1] - wy) <= 1, '   beside the matching way: %s' % (p,)); return True


def t_doors(g):
    """each way once from beside it, both directions"""
    for b in GP.BADGES: g.setflag(b)
    for n in '1F 2F 3F East_1F East_2F East_3F East_4F Crevice LowerFace UpperFace'.split():
        for i, (x, y, to, k) in enumerate(warps(A + n)):
            M = mk(A + n); s = next((x + dx, y + dy) for (dx, dy) in ((0, 1), (0, -1), (1, 0), (-1, 0)) if 0 <= y + dy < M.h_ and not M.cell(x + dx, y + dy)[0])
            g.warp_at(A + n, s); g.rest(); g.e.frames(20); shot(g, 'bt_%s_%d' % (n, i)); g.through(A + n, i)
def beat_all(g):
    t = open(WT + '/include/constants/opponents.h').read()
    for n in os.listdir(WT + '/data/maps'):
        if n.startswith(A):
            for k in re.findall(r'trainerbattle_single\((TRAINER_\w+)', open(WT + '/data/maps/%s/scripts.pory' % n).read()): F.const('opponents.h', [k]); g.setflag(GP.TRAINER_FLAGS + C[k])
def t_west(g):
    beat_all(g); g.warp_at('Route302', (45, 12)); x, y, *_ = warps(A + '1F')[0]; g.warp_at(A + '1F', (x, y)); g.rest(); shot(g, 'bt_west_in')
    g.through(A + '1F', 1); shot(g, 'bt_2f_in'); g.through(A + '2F', 1); shot(g, 'bt_3f_in'); g.through(A + '3F', 0); shot(g, 'bt_faber')
    g.cross('UP', A + '3F', 'back in from Faber Town'); g.through(A + '3F', 1); g.through(A + '2F', 0); g.through(A + '1F', 0)
def t_east(g):
    for b in GP.BADGES: g.setflag(b)
    beat_all(g); x, y, *_ = warps(A + 'East_1F')[0]; g.warp_at(A + 'East_1F', (x, y)); g.rest(); log(g.through(A + 'East_1F', 1), 'Route 307 to East 2F without Strength'); g.through(A + 'East_2F', 0)
    x, y, *_ = warps(A + 'East_3F')[0]; g.warp_at(A + 'East_3F', (x + 1, y)); g.rest(); g.through(A + 'East_3F', 1); shot(g, 'bt_lower_in'); g.through(A + 'LowerFace', 1); g.through(A + 'East_4F', 1); shot(g, 'bt_upper_in')
    g.through(A + 'UpperFace', 1); g.through(A + 'Crevice', 1); shot(g, 'bt_tarn')
    log(g.walk(mk(A + 'UpperFace'), (26, 28)), 'over the first bridge to the stack'); g.through(A + 'UpperFace', 3, 'over the second bridge, '); g.through(A + 'Crevice', 3); shot(g, 'bt_high')
    log(g.walk(mk(A + 'UpperFace'), (40, 15)), 'over the bridge to the White Rock'); shot(g, 'bt_rock'); g.face('RIGHT'); t = g.talk(); log('white rock' in t.lower(), t[:80])
    summit(g)
def summit(g):
    M = mk(A + 'UpperFace'); log(g.walk(M, (22, 0)), 'up to the top edge'); shot(g, 'bt_brow'); g.step('UP'); g.e.frames(60); g.idle(); log(g.at(A + 'Summit'), 'onto the Summit at %s' % (g.pos()[:2],)); shot(g, 'bt_summit_edge')
    log(g.walk(mk(A + 'Summit'), (22, 12)), 'up to Meru'); shot(g, 'bt_summit'); return True
def t_summit(g):
    beat_all(g); F.const('opponents.h', ['TRAINER_MERU_SUMMIT']); g.setflag(GP.TRAINER_FLAGS + C['TRAINER_MERU_SUMMIT'], False); g.warp_at(A + 'UpperFace', (22, 1)); g.rest(); summit(g); g.face('UP'); g.press('A', after=40)
    for _ in range(40):
        if g.inbattle(): break
        g.press('A', after=30)
    log(g.inbattle(), 'Meru battles'); g.e.frames(150); shot(g, 'bt_meru'); g.fight(); t = ''
    for _ in range(20): t += ' ' + g.text(); g.press('A', after=30); g.e.frames(10)
    g.idle(); f = GP.measure(['FLAG_RECEIVED_BLACK_BELT_BATOK'])[0]; log(g.flag(f), 'and gives the Black Belt'); log(g.walk(mk(A + 'Summit'), (17, 24)), 'down to the Hiker'); F.talkers(g, A + 'Summit'); F.items(g, A + 'Summit', (22, 33))
    g.warp_at(A + 'Summit', (22, 33)); g.step('DOWN'); g.step('DOWN'); g.e.frames(60); g.idle(); log(g.at(A + 'UpperFace'), 'down onto the Upper Face again at %s' % (g.pos()[:2],))
SPANS = {'1F': 26, '2F': 27, '3F': 15, 'East_2F': 28, 'East_3F': 30, 'East_4F': 29}
def t_bridges(g):
    """over every deck in the caves, there and back; and under the ones with floor below"""
    beat_all(g)
    for b in GP.BADGES: g.setflag(b)
    for n, y in SPANS.items():
        M = mk(A + n); row = M.g[y]; deck = [x for x, v in enumerate(row) if 0x39F <= v & 1023 <= 0x3A4]; a, b = deck[0], deck[-1]
        for s, e, d in ((a - 2, b + 2, 'RIGHT'), (b + 2, a - 2, 'LEFT')):
            for r in (y, y + 1):
                if M.cell(s, r)[0] or M.cell(e, r)[0]: continue
                g.warp_at(A + n, (s, r)); g.rest(); hs = []
                for i in range(40):
                    g.step(d); g.e.frames(3); hs.append(g.height())
                    if i == 5 and d == 'RIGHT' and r == y: shot(g, 'bt_over_%s' % n)
                    if g.pos()[0] == e: break
                log(g.pos()[:2] == (e, r) and 4 in hs and g.height() == 3, '%s: over the bridge %s on row %d, heights %s' % (n, d, r, sorted(set(hs)))); break
        low = [x for x in deck if row[x] >> 12 == 15 and all(not M.cell(x, k)[0] and M.cell(x, k)[1] == 3 for k in (y - 1, y + 2))]
        if low:
            x = low[len(low) // 2]; g.warp_at(A + n, (x, y - 1)); g.rest(); g.step('DOWN'); g.step('DOWN'); g.e.frames(5); shot(g, 'bt_under_%s' % n); h = g.height(); g.step('DOWN'); log(g.pos()[:2] == (x, y + 2) and h == 3 == g.height(), '%s: under the bridge on foot, height %d' % (n, h))
def afloat(g, n, land, d):
    g.warp_at(A + n, land); g.rest(); g.face(d)
    for _ in range(10):
        g.press('A', after=50)
        if g.surfing(): break
    g.e.frames(120); g.idle(); return g.surfing()
def swimmer(g):
    """the lead learns Surf and Waterfall (the encrypted moves block of its data)"""
    P = g.e.sym('gParties'); b = bytearray(g.e.read(P, 100)); pers, ot = struct.unpack('<II', b[:8]); key = pers ^ ot; w = [k ^ key for k in struct.unpack('<12I', b[32:80])]
    at = 'GAEM GAME GEAM GEMA GMAE GMEA AGEM AGME AEGM AEMG AMGE AMEG EGAM EGMA EAGM EAMG EMGA EMAG MGAE MGEA MAGE MAEG MEGA MEAG'.split()[pers % 24].index('A') * 3
    w[at] = w[at] & ~0x07FF07FF | 57 | 127 << 16; b[28:30] = struct.pack('<H', sum(v & 0xFFFF for v in w) + sum(v >> 16 for v in w) & 0xFFFF); b[32:80] = struct.pack('<12I', *[v ^ key for v in w]); g.e.write(P, bytes(b))
def surf(g, only):
    """under the bridges on the water and up the waterfalls"""
    beat_all(g)
    for b in GP.BADGES: g.setflag(b)
    swimmer(g)
    for n in (only,):
        M = mk(A + n); WF = MB['MB_WATERFALL']; w = lambda x, y: 0 <= x < len(M.g[0]) and 0 <= y < M.h_ and M.cell(x, y)[1] in (1, 15) and not M.cell(x, y)[0]
        top = min(y for y in range(M.h_) for x in range(len(M.g[0])) if M.cell(x, y)[2] == WF); xs = [x for x in range(len(M.g[0])) if M.cell(x, top)[2] == WF]; foot = next(y for y in range(top, M.h_) if M.cell(xs[1], y)[2] != WF); X = xs[1]
        pool = {(X, foot)}; q = [(X, foot)]; shore = []
        while q:
            x, y = q.pop(0)
            for (dx, dy), d in NEAR.items():
                c = (x + dx, y + dy)
                if c in pool or not (0 <= c[0] < len(M.g[0]) and 0 <= c[1] < M.h_) or M.cell(*c)[0] or M.cell(*c)[2] == WF: continue
                if M.cell(*c)[1] in (1, 15): pool.add(c); q.append(c)
                elif M.cell(*c)[1] == 3: shore.append((c, {'UP': 'DOWN', 'DOWN': 'UP', 'LEFT': 'RIGHT', 'RIGHT': 'LEFT'}[d], (x, y)))
        if not shore: print('   %s: nowhere to get in' % n); continue
        land, d, wet = max(shore, key=lambda s: s[0][1])
        if not afloat(g, n, land, d): log(False, '%s: Surf from %s %s: %s' % (n, land, d, g.pos()[:2])); shot(g, 'bt_surf_fail_%s' % n); continue
        # over the water to the foot of the falls: only water squares
        par = {g.pos()[:2]: None}; q = [g.pos()[:2]]
        while q:
            u = q.pop(0)
            for (dx, dy), k in NEAR.items():
                c = (u[0] + dx, u[1] + dy)
                if c in pool and c not in par: par[c] = (u, k); q.append(c)
        o = []; c = (X, foot)
        while par.get(c): c, k = par[c]; o.append(k)
        under = 0
        for k in o[::-1]:
            p = g.pos()[:2]; dx, dy = {v: k for k, v in NEAR.items()}[k]; want = (p[0] + dx, p[1] + dy)
            for _ in range(8):
                g.e.press(k, hold=4, after=14)
                if g.pos()[:2] != p: break
            if M.cell(*g.pos()[:2])[1] == 15:
                under += 1
                if under == 2: shot(g, 'bt_surf_under_%s' % n)
            if g.pos()[:2] != want: break
        log(g.pos()[:2] == (X, foot) and g.surfing(), '%s: surfed to the falls at %s%s' % (n, g.pos()[:2], ', under the bridge' if under else ''))
        facing = lambda: g.e.r8(g.e.sym('gObjectEvents') + 0x24 * g.e.r8(g.e.sym('gPlayerAvatar') + 5) + 0x18) & 15
        for _ in range(4):                                                # a push into the falls carries you back down, facing south: turn, then ask
            if facing() == 2: break
            g.e.press('UP', hold=2, after=90)
        for _ in range(12):
            g.press('A', after=50)
            if g.pos()[1] < foot: break
        g.e.frames(400); g.idle(); log(g.pos()[1] < top + 1 and g.surfing(), '%s: up the waterfall to %s' % (n, g.pos()[:2])); shot(g, 'bt_top_%s' % n)
def t_strength(g):
    beat_all(g); g.e.w8(g.e.sym('sWildEncountersDisabled'), 1) if 0 else None
    for b in GP.BADGES: g.setflag(b)
    for n in ('East_1F', 'East_2F', 'East_3F'):
        M = mk(A + n); B = [(o['x'], o['y']) for o in M.j['object_events'] if 'BOULDER' in o['graphics_id']]; groups = [B[i:i + 3] for i in range(0, len(B), 3)]
        for grp in groups:
            across = grp[0][1] == grp[1][1]; x, y = grp[1]; ways = ((x, y + 1), 'UP', (x, y - 3)) if across else ((x - 1, y), 'RIGHT', (x + 3, y)), ((x, y - 1), 'DOWN', (x, y + 3)) if across else ((x + 1, y), 'LEFT', (x - 3, y))
            for start, d, goal in ways:
                g.warp_at(A + n, start); g.rest(); g.step(d); log(g.pos()[:2] == start, '%s: boulders at %s shut the way without Strength' % (n, grp)); g.setflag(STR); dx, dy = {v: k for k, v in NEAR.items()}[d]
                for _ in range(2): g.e.press(d, hold=10, after=90); g.idle(); g.step(d); g.e.frames(20)
                shot(g, 'bt_push_%s_%d_%s' % (n, x, d)); goal = goal if not M.cell(*goal)[0] else next((goal[0] + k, goal[1]) for k in (-1, 1, -2, 2) if not M.cell(goal[0] + k, goal[1])[0]); ok = g.walk(M, goal); log(ok, '   pushed %s, and through to %s' % (d, goal))
    g.warp_at(A + 'East_2F', (49, 21)); g.rest(); g.setflag(STR)
    for _ in range(2): g.e.press('UP', hold=10, after=90); g.idle(); g.step('UP'); g.e.frames(20)
    g.through(A + 'East_2F', 2, 'past the boulders, '); g.through(A + 'East_3F', 0, 'and back, ')
def t_rocks(g):
    """without the fifth Badge the rock Pokemon shut both doors"""
    g.setflag(GP.BADGES[4], False)
    for n, out, sq in (('East_1F', 'Route307', (22, 7)), ('East_2F', 'FaberTown', None)):
        if not sq: sq = next((w[0], w[1] + 1) for w in warps(out) if w[2] == A + n)
        g.setflag(GP.BADGES[4], False); g.warp_at(out, sq); g.rest(); g.cross('UP', A + n, 'in from %s, four Badges' % out); shot(g, 'bt_shut_%s' % n); p = g.pos()[:2]
        for d in ('LEFT', 'UP', 'RIGHT'): g.step(d)
        log(g.pos()[:2] == p, 'shut in on every side at %s' % (p,)); g.face('UP'); t = g.talk(); log('dozing' in t, t[:70]); g.cross('DOWN', out, 'and out again')
        g.setflag(GP.BADGES[4]); g.cross('UP', A + n, 'with five'); g.step('UP'); log(g.pos()[:2] == (p[0], p[1] - 1), 'the way is clear')
def t_jirachi(g):
    tag = GP.measure(['ITEM_WISH_TAG'])[0]; sys.path.insert(0, WT + '/dev_scripts'); got = GP.measure(['SPECIES_JIRACHI'])[0]
    for sq, d in (((41, 14), 'DOWN'), ((41, 16), 'UP'), ((40, 15), 'RIGHT')):
        g.warp_at(A + 'UpperFace', sq); g.rest()
        if not getattr(g, 'tagged', 0): give(g, tag); g.tagged = 1
        g.face(d); ys = []
        for i in range(400):
            if g.inbattle(): break
            for a, x, y in g.objects():
                if x == 41 and 6 < y < 15 and (x, y) != g.pos()[:2] and (not ys or ys[-1] != y): ys.append(y); (shot(g, 'bt_jirachi_%s' % d) if y == 12 else 0)
            if g.on('CB2_Overworld') and (g.text() or i < 2 or g.menu_up()) and not ys: g.press('A', after=20)
            else: g.e.frames(6)
        g.e.frames(120); log(g.inbattle() and g.lead() == got and ys and ys[-1] == (13 if d == 'DOWN' else 14), 'from %s: Jirachi floats down %s and battles (species %d)' % (sq, ys, g.lead())); g.fight()
        for _ in range(12): g.press('A', after=30)
        g.idle()
def give(g, item):
    """into the first empty slot of whichever pocket the game reads it from: ask the game's own script by the bag"""
    k = GP.measure(['offsetof(struct SaveBlock1, bag.keyItems)'])[0]; key = struct.unpack('<I', g.e.read(g.e.r32(g.e.sym('gSaveBlock2Ptr')) + GP.measure(['offsetof(struct SaveBlock2, encryptionKey)'])[0], 4))[0] & 0xFFFF
    a = g.sb1() + k
    for i in range(30):
        if struct.unpack('<H', g.e.read(a + 4 * i, 2))[0] == 0: g.e.write(a + 4 * i, struct.pack('<HH', item, 1 ^ key)); return

def save(g):
    g.e.press('START', after=40)
    for _ in range(10):
        n = g.e.r8(g.e.sym('sNumStartMenuActions')); acts = g.e.read(g.e.sym('sCurrentStartMenuActions'), n)
        if acts[g.e.r8(g.e.sym('sStartMenuCursorPos'))] == 5: break
        g.e.press('DOWN', after=10)
    g.e.press('A', after=60); said = ''
    for _ in range(40):
        said += ' ' + g.text().replace('\n', ' ')
        if 'saved the game' in said.lower(): break
        g.e.press('A', after=60)
    g.idle(); return 'saved the game' in said.lower()
def reload(g):
    g.e.press('A', 'B', 'START', 'SELECT', hold=10, after=400); g.e.press('START', after=120); g.e.press('START', after=300); g.e.press('A', after=300)
    for _ in range(40):
        if g.on('CB2_Overworld') and not g.busy(): break
        g.e.frames(30)
    g.e.frames(60); g.idle()
def rescue(g, only):
    """a save without today's flag, standing in what is now rock, is moved to the way in; one with it is left alone"""
    f = GP.measure(['FLAG_BATOK_RELAID_SEEN'])[0]
    for n in (only,) if only != '1F' else ():
        M = mk(A + n); sq = next((x, y) for y in range(12, M.h_) for x in range(12, len(M.g[0])) if M.cell(x, y)[0] and M.cell(x + 1, y)[0]); g.warp_at(A + n, sq); g.e.frames(30)
        log(g.flag(f), '%s sets the flag on entry' % n); g.setflag(f, False); log(save(g), 'saved on rock at %s' % (g.pos()[:2],)); reload(g); p = g.pos()[:2]
        log(g.at(A + n) and not M.cell(*p)[0] and p != sq and g.flag(f), '%s: continues at %s' % (n, p)); shot(g, 'bt_rescue_%s' % n); a = [d for (dx, dy), d in NEAR.items() if M.cell(p[0] + dx, p[1] + dy)[0] == 0]; g.step(a[-1]); log(g.pos()[:2] != p or not g.at(A + n), '   and can walk')
    if only != '1F': return
    M = mk(A + '1F'); g.warp_at(A + '1F', (30, 47)); g.e.frames(30); g.setflag(f); p = g.pos()[:2]; log(save(g), 'saved in 1F'); reload(g); log(g.pos()[:2] == p and g.at(A + '1F'), 'a new save stays where it was, %s' % (p,))


def things(g, n):
    """everything to pick up, from a square beside it, and the hidden ones"""
    M = mk(A + n); bs = [o for o in M.j['object_events'] if 'ITEM_BALL' in o['graphics_id']]; hs = [b for b in M.j['bg_events'] if b['type'] == 'hidden_item']; fl = GP.measure([o['flag'] for o in bs + hs])
    for o, f in zip(bs + hs, fl):
        x, y = o['x'], o['y']; c, d = next(((x - dx, y - dy), d) for (dx, dy), d in NEAR.items() if not M.cell(x - dx, y - dy)[0] and M.cell(x - dx, y - dy)[1] == 3)
        g.setflag(f, False); g.warp_at(A + n, c); g.rest(); g.e.frames(20); g.face(d); t = g.talk(); log(g.flag(f), '%s: %s at %s: %s' % (n, o.get('item') or o['trainer_sight_or_berry_tree_id'], (x, y), t[:60]))
def people(g, n):
    w = warps(A + n)[0]; M = mk(A + n); s = (w[0], w[1] + 1) if M.cell(w[0], w[1])[2] == MB['MB_NON_ANIMATED_DOOR'] else (w[0], w[1] - 1) if M.cell(w[0], w[1])[2] == MB['MB_SOUTH_ARROW_WARP'] else (w[0] + 1, w[1])
    for o in M.j['object_events']:
        if o['trainer_type'] != 'TRAINER_TYPE_NORMAL': continue
        k = re.search(r'script %s \{\s+trainerbattle_single\((TRAINER_\w+)' % o['script'], open(WT + '/data/maps/%s/scripts.pory' % (A + n)).read()).group(1); F.const('opponents.h', [k])
        d = {'UP': (0, -1), 'DOWN': (0, 1), 'LEFT': (-1, 0), 'RIGHT': (1, 0)}[o['movement_type'].split('_')[-1]]; g.setflag(GP.TRAINER_FLAGS + C[k], False)
        sight = 0
        for i in range(1, 1 + int(o['trainer_sight_or_berry_tree_id'])):
            c = (o['x'] + d[0] * i, o['y'] + d[1] * i)
            if M.cell(*c)[0]: break
            sight = i
        g.warp_at(A + n, (o['x'] + d[0] * sight, o['y'] + d[1] * sight)) if sight else None; g.rest(); g.step([v for q, v in NEAR.items() if q == (-d[0], -d[1])][0]); g.e.frames(30)
        for _ in range(12):
            if C[k] in g.beaten(): break
            if not g.spotted(): g.e.frames(20)
        log(C[k] in g.beaten(), '%s: %s saw us from %d away, fought and beaten' % (n, k, sight))
    if any(o['trainer_type'] == 'TRAINER_TYPE_NONE' and 'ITEM' not in o['graphics_id'] and 'BOULDER' not in o['graphics_id'] and 'SPECIES' not in o['graphics_id'] for o in M.j['object_events']): talk(g, n)
def talk(g, n):
    M = mk(A + n)
    for o in M.j['object_events']:
        if o['trainer_type'] != 'TRAINER_TYPE_NONE' or any(k in o['graphics_id'] for k in ('ITEM_BALL', 'BOULDER', 'SPECIES')): continue
        for _ in range(6):                                            # some of them wander
            g.warp_at(A + n, (o['x'], o['y'] + 1) if not M.cell(o['x'], o['y'] + 1)[0] else (o['x'], o['y'] - 1)); g.face('UP'); t = g.talk()
            if len(t) > 10: break
        log(len(t) > 10, '%s says: %s' % (o['script'].split('_')[-1], t[:90]))


TESTS = {k[2:]: v for k, v in globals().items() if k.startswith('t_')}
if __name__ == '__main__':
    g = G(sys.argv[1], int(os.environ['KH_PORT']))
    try:
        g.e.frames(400); g.e.press('START', after=120); g.e.press('SELECT', after=500); g.idle(); g.club_party()
        g.warp_at(A + '1F', (20, 47)); g.e.frames(500); g.idle()                                                     # let the place's picture go by
        for t in sys.argv[2:]:
            print('==', t, flush=True); k = t.split(':')
            try: (globals()[k[0]](g, k[1]) if len(k) > 1 else TESTS[t](g))
            except Exception as e: import traceback; traceback.print_exc(); log(False, '%s stopped: %r' % (t, e))
    finally: g.e.close()
    bad = [w for ok, w in GP.ES.RESULTS if not ok]; print('%d checks, %d failed' % (len(GP.ES.RESULTS), len(bad))); [print('  FAIL', w) for w in bad]
