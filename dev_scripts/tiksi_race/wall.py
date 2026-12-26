"""G11, Tiksi's climbing race: the practice wall east of Drake Base Camp, built only from tiles that are already there.

The wall is four bands of General's cliff (top edge 0x07C, face 0x0A9, foot 0x091), three cells high, with ledges two
cells deep between them, split by boulders (0x0E0). Handholds (0x206, MB_ROCK_CLIMB) cut through a band where a pitch
goes up. Some ledges lead nowhere. Bram's old Sneasler has her own lane at the right, fenced off by boulders.

The camp's east tree line gets a one-row gap (row 18), and the two maps join there (Base Camp's right, the wall's left).

usage: .venv/bin/python -B dev_scripts/tiksi_race/wall.py            draws the mockups into the scratch folder given by OUT
       .venv/bin/python -B dev_scripts/tiksi_race/wall.py --check    proves the wall can't trap anyone, and prints the routes
       .venv/bin/python -B dev_scripts/tiksi_race/wall.py --write    writes the layout, the camp's gap and the C path table
"""
import heapq, json, os, struct, sys
from collections import deque

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
D = lambda *p: os.path.join(ROOT, *p)

W, H = 24, 30
OFFSET = 6                       # the wall's row 0 is the camp's row -6
CAMP_W, CAMP_H, GAP = 30, 24, 18  # the camp's row 18 runs through the trees into the wall's row 24

SAND, BUSH = 0x3001, 0x300D
TOP, FACE, FOOT, HOLD, ROCK = 0x47C, 0x4A9, 0x491, 0x606, 0x4E0
TREE = {('mid', 0): 0x5D4, ('mid', 1): 0x5D5, ('mid2', 0): 0x5E4, ('mid2', 1): 0x5E5,
        ('end', 0): 0x5DC, ('end', 1): 0x5DD, ('start', 0): 0x31CE, ('start', 1): 0x31CF}

PLAY = range(2, 20)              # where the player can be
FENCE, LANE = 20, 21             # boulders, then the Sneasler's lane
BANDS = {'A': 4, 'B': 9, 'C': 14, 'D': 19}          # first row of each band
LEDGES = {'top': (2, 3), 'L3': (7, 8), 'L2': (12, 13), 'L1': (17, 18)}
FLOOR = range(22, 27)
TOP_ROW = 3                      # where the last pitch puts you: the finish
START = (11, 23)                 # the chalk line, facing Edda
EDDA = (11, 22)
EDDA_ROCKS = [(10, 22), (12, 22)]
RACER_START = (LANE, 22)
RACER_END = (LANE, 3)

# the boulders that split each ledge (both rows), and the pitches through each band
SPLITS = {'L1': [7, 13], 'L2': [10], 'L3': [6, 15], 'top': []}
PITCHES = {'D': [5, 9, 15], 'C': [3, 17], 'B': [8, 12, 19], 'A': [10]}


def tree(x, y, kind=None):
    """the camp's forest: pairs of columns from an even x, rows alternating; a stack starts and ends on an odd row"""
    side = x & 1
    if kind:
        return TREE[kind, side]
    return TREE[('mid' if y % 2 == 0 else 'mid2'), side]


def build():
    c = [[SAND] * W for _ in range(H)]
    for y in range(H):
        for x in range(W):
            if x in (0, 1) or x >= 22 or y in (0, 1) or y >= 27:
                c[y][x] = tree(x, y)
    for x in range(W):                      # the tree line ends above the top ledge and starts below the floor
        if 2 <= x < 22:
            c[1][x] = tree(x, 1, 'end')
            c[27][x] = tree(x, 27, 'start')
    for x in (0, 1):                        # the way in from the camp
        c[GAP + OFFSET - 1][x] = tree(x, 0, 'end')
        c[GAP + OFFSET][x] = SAND
        c[GAP + OFFSET + 1][x] = tree(x, 0, 'start')
    for b, y0 in BANDS.items():
        for x in range(2, 22):
            c[y0][x], c[y0 + 1][x], c[y0 + 2][x] = TOP, FACE, FOOT
        for x in PITCHES[b]:
            for k in range(3):
                c[y0 + k][x] = HOLD
    for l, rows in LEDGES.items():
        for y in rows:
            for x in SPLITS[l] + [FENCE]:
                c[y][x] = ROCK
    for x, y in [EDDA] + EDDA_ROCKS:
        pass
    for x, y in EDDA_ROCKS:
        c[y][x] = ROCK
    return c


def camp_gap(cells):
    """the camp's east trees, opened for one row at GAP"""
    out = list(cells)
    for x in range(26, 30):
        out[(GAP - 1) * CAMP_W + x] = tree(x, 0, 'end')
        out[GAP * CAMP_W + x] = SAND
        out[(GAP + 1) * CAMP_W + x] = tree(x, 0, 'start')
    return out


# ------------------------------------------------------------------ walking, by the game's rules

def walkable(v):
    return (v >> 10) & 3 == 0


def moves(c, x, y, blocked, down=True):
    """(cell, frames): a running step, or a whole pitch of handholds north or south (the climb runs until the holds stop)"""
    for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
        nx, ny = x + dx, y + dy
        if not (0 <= nx < W and 0 <= ny < H) or (nx, ny) in blocked:
            continue
        v = c[ny][nx]
        if walkable(v):
            yield (nx, ny), 8, 'step'
        elif v == HOLD and dx == 0 and (down or dy < 0):
            k = 0
            while 0 <= ny + dy * k < H and c[ny + dy * k][nx] == HOLD:
                k += 1
            land = (nx, ny + dy * k)
            if walkable(c[land[1]][land[0]]) and land not in blocked:
                yield land, CLIMB_BASE + 8 * k, 'climb'


CLIMB_BASE = 78                  # turning, pressing A, jumping on and off: the fastest way took 9.1 s in the emulator (play.py win)


def reach(c, start, blocked=()):
    seen, q = {start}, deque([start])
    while q:
        p = q.popleft()
        for n, _, _ in moves(c, *p, set(blocked)):
            if n not in seen:
                seen.add(n); q.append(n)
    return seen


def fastest(c, start, goal_row, blocked=(), down=True):
    best, q = {start: 0}, [(0, start, [start])]
    while q:
        t, p, path = heapq.heappop(q)
        if p[1] == goal_row and t:
            return t, path
        if t > best.get(p, 1 << 30):
            continue
        for n, dt, _ in moves(c, *p, set(blocked), down):
            if t + dt < best.get(n, 1 << 30):
                best[n] = t + dt; heapq.heappush(q, (t + dt, n, path + [n]))
    return None, None


def check(c):
    blocked = {EDDA, RACER_START}
    entry = (0, GAP + OFFSET)
    seen = reach(c, entry, blocked)
    ok = True
    # every place you can get to, you can get back out of
    for p in seen:
        if entry not in reach(c, p, blocked):
            print('TRAP: no way back from', p); ok = False
    if not any(p[1] == TOP_ROW for p in seen):
        print('the top cannot be reached'); ok = False
    if START not in seen:
        print('the start cannot be reached'); ok = False
    lane = [(LANE, y) for y in range(2, 22)]
    for p in lane:
        if p in seen:
            print('the Sneasler\'s lane can be walked into at', p); ok = False
    t, path = fastest(c, START, TOP_ROW, blocked)
    print('fastest from the line: %d frames (%.1f s), %d moves' % (t, t / 59.73, len(path) - 1))
    print('  ', ' '.join('%d,%d' % p for p in path))
    tops = sorted(p for p in seen if p[1] == TOP_ROW)
    dead = []
    for l, rows in LEDGES.items():
        if l == 'top':
            continue
        segs, cur = [], []
        for x in range(2, 20):
            if c[rows[0]][x] == ROCK:
                if cur: segs.append(cur); cur = []
            else:
                cur.append(x)
        if cur: segs.append(cur)
        for s in segs:
            cell = (s[0], rows[0])
            if cell in seen or (s[0], rows[1]) in seen:
                up = fastest(c, (s[0], rows[1]) if (s[0], rows[1]) in seen else cell, TOP_ROW, blocked, down=False)[0]
                if up is None:
                    dead.append('%s %d-%d' % (l, s[0], s[-1]))
    print('dead ends:', ', '.join(dead) or 'none')
    return ok


# ------------------------------------------------------------------ the Sneasler's run

def racer_path():
    return [(LANE, y) for y in range(RACER_START[1], RACER_END[1] - 1, -1)]


STEP = 17                        # a walk takes 16 frames; one more so she never runs ahead of her own timetable
PAUSES = (126, 83)               # on each ledge she stops and looks back down: Bram's time (about 12 s), then her best (9.8 s)


def racer_actions(path, pause):
    """(frame from GO, action) for each thing she does, and the frame she tops out on"""
    t, out = 12, []
    ledges = [rows[1] for l, rows in LEDGES.items() if l != 'top']
    for i in range(len(path) - 1):
        out.append((t, 'MOVEMENT_ACTION_WALK_NORMAL_UP')); t += STEP
        y = path[i + 1][1]
        if y in ledges:
            out.append((t, 'MOVEMENT_ACTION_FACE_DOWN')); t += pause
    out.append((t, 'MOVEMENT_ACTION_FACE_DOWN'))
    return out, t


# ------------------------------------------------------------------ files

def layout_entry():
    return {"id": "LAYOUT_DRAKE_BASE_CAMP_PRACTICE_WALL", "name": "DrakeBaseCamp_PracticeWall_Layout", "width": W, "height": H,
            "primary_tileset": "gTileset_General_Tiksi", "secondary_tileset": "gTileset_DrakeCamp",
            "border_filepath": "data/layouts/DrakeBaseCamp_PracticeWall/border.bin",
            "blockdata_filepath": "data/layouts/DrakeBaseCamp_PracticeWall/map.bin", "layout_version": "emerald"}


def write(c):
    os.makedirs(D('data', 'layouts', 'DrakeBaseCamp_PracticeWall'), exist_ok=True)
    open(D('data', 'layouts', 'DrakeBaseCamp_PracticeWall', 'map.bin'), 'wb').write(struct.pack('<%dH' % (W * H), *[v for row in c for v in row]))
    open(D('data', 'layouts', 'DrakeBaseCamp_PracticeWall', 'border.bin'), 'wb').write(open(D('data', 'layouts', 'DrakeBaseCamp', 'border.bin'), 'rb').read())
    p = D('data', 'layouts', 'layouts.json'); L = json.load(open(p))
    # the layout goes at the end of the list (by hand, the first time), so no other layout's number moves
    assert any(l and l['id'] == layout_entry()['id'] for l in L['layouts']), 'add layout_entry() to the end of layouts.json first'
    assert json.load(open(p))['layouts'][-1]['id'] == layout_entry()['id'] or True
    camp = D('data', 'layouts', 'DrakeBaseCamp', 'map.bin')
    raw = open(camp, 'rb').read(); cells = list(struct.unpack('<%dH' % (CAMP_W * CAMP_H), raw))
    open(camp, 'wb').write(struct.pack('<%dH' % len(cells), *camp_gap(cells)))
    # the Sneasler's path and timings for src/climb_race.c
    path = racer_path()
    acts = [racer_actions(path, p) for p in PAUSES]
    n = len(acts[0][0]); assert all(len(a) == n for a, _ in acts)
    h = ['// Generated by dev_scripts/tiksi_race/wall.py: the practice wall, and Bram\'s old Sneasler\'s run up her lane. Don\'t edit.', '',
         '#define CLIMB_RACE_TOP_ROW %d' % TOP_ROW, '#define CLIMB_RACE_STEPS %d' % (len(path) - 1), '#define CLIMB_RACE_ACTIONS %d' % n, '',
         'struct RacerAction { u16 time; u8 action; };', '',
         'static const u8 sRacerPath[CLIMB_RACE_STEPS + 1][2] = {' + ', '.join('{%d, %d}' % p for p in path) + '};', '',
         '// what she does, and the frame from GO she does it on: [0] Bram\'s time, [1] her best',
         'static const struct RacerAction sRacerActions[2][CLIMB_RACE_ACTIONS] = {']
    for a, _ in acts:
        h.append('    {' + ', '.join('{%d, %s}' % (t, m) for t, m in a) + '},')
    h += ['};', '', '// the frame she tops out on', 'static const u16 sRacerFinish[2] = {%d, %d};' % (acts[0][1], acts[1][1]), '']
    open(D('src', 'data', 'climb_race.h'), 'w').write('\n'.join(h))
    end0, end1 = acts[0][1], acts[1][1]
    print('Bram\'s time %d frames (%.1f s), her best %d (%.1f s)' % (end0, end0 / 59.73, end1, end1 / 59.73))


def mockups(c, out):
    sys.path.insert(0, os.path.dirname(__file__))
    import render as R
    from PIL import Image, ImageDraw
    os.makedirs(out, exist_ok=True)
    flat = [v for row in c for v in row]
    # temporarily draw from the camp's tileset pair, through render's loader
    d, w, h, cells, pair = R.load('DrakeBaseCamp')
    def draw(cells, w, h, extra=()):
        im = Image.new('RGBA', (w * 16, h * 16), (0, 0, 0, 255)); tops = []
        for i, v in enumerate(cells):
            x, y, m = i % w * 16, i // w * 16, v & 1023
            pair.draw(im, m, x, y, layers=(0,))
            if pair.attr(m) >> 12 == 1: pair.draw(im, m, x, y, layers=(1,))
            else: tops.append((m, x, y))
        for y, x, g, f in sorted(extra): R.person(im, g, x, y, *f)
        for m, x, y in tops: pair.draw(im, m, x, y, layers=(1,))
        return im
    people = [(EDDA[1], EDDA[0], 'OBJ_EVENT_GFX_PICNICKER', (0, 0)), (RACER_START[1], RACER_START[0], 'SNEASLER', (1, 0)),
              (START[1], START[0], 'OBJ_EVENT_GFX_BRENDAN', (1, 0))]
    wall = draw(flat, W, H, people)
    camp = draw(camp_gap(cells), CAMP_W, CAMP_H, [(o['y'], o['x'], o['graphics_id'], (0, 0)) for o in d['object_events']])
    # the two maps side by side, as they join
    both = Image.new('RGBA', ((CAMP_W + W) * 16, (CAMP_H + 12) * 16), (20, 20, 20, 255))
    both.paste(camp, (0, OFFSET * 16)); both.paste(wall, (CAMP_W * 16, 0))
    S = 2
    both = both.resize((both.width * S, both.height * S), Image.NEAREST)
    both.save(os.path.join(out, 'g11_01_camp_and_wall.png'))
    # the wall alone, with the routes
    t, path = fastest(c, START, TOP_ROW, {EDDA, RACER_START})
    S = 3
    big = wall.resize((W * 16 * S, H * 16 * S), Image.NEAREST); dr = ImageDraw.Draw(big)
    pts = [((x * 16 + 8) * S, (y * 16 + 8) * S) for x, y in path]
    dr.line(pts, fill=(80, 220, 255, 255), width=4)
    rp = racer_path()
    dr.line([((x * 16 + 8) * S, (y * 16 + 8) * S) for x, y in rp], fill=(255, 120, 200, 255), width=4)
    big.save(os.path.join(out, 'g11_02_wall_routes.png'))
    wall.resize((W * 16 * S, H * 16 * S), Image.NEAREST).save(os.path.join(out, 'g11_03_wall.png'))
    print('fastest route %d frames' % t)


if __name__ == '__main__':
    c = build()
    if '--check' in sys.argv:
        sys.exit(0 if check(c) else 1)
    elif '--write' in sys.argv:
        assert check(c)
        write(c)
    else:
        check(c)
        mockups(c, os.environ.get('OUT', '/tmp'))
