"""Challenger's Trail as picked (26 December 2026): the cliff (40 x 76, one switchback, chains V3) and its three caves.

gTileset_ChallengersCliff (secondary to General): the chain V3 over each rock face it hangs on, every one an opaque picture in
General's palette 3, behaviour MB_CLIMB_CHAIN (climbed up or down by ChallengersTrail_EventScript_Chain). The rest of the cliff is
General's own rock, stairs, scree and cave mouths.
The caves keep gTileset_Cave and their sizes; they are built by dev_scripts/tiksi/cavern.py's Room in the brown rock (read only:
this never writes Tiksi's log). Ways out: a doorway in the north wall (up to the cliff), a mat on the south edge (down).

usage: .venv/bin/python -B dev_scripts/galangal/install_trail.py [--write]
Without --write it renders the four maps back to mockups/check_trail_*.png from the files as they would be, and writes nothing.
Don't rerun with --write after editing these maps in Porymap: it rewrites the whole layouts.
"""
import os, sys, json
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
import tslib
from tslib import MB, COVERED
import art, trail_cliffs as TC, trail_caves as CV
sys.path.insert(0, os.path.join(tslib.ROOT, 'dev_scripts', 'tiksi'))
import cavern

REL = 'secondary/challengers_cliff'
CLIFF_BIN = 'data/layouts/ChallengersTrail_Cliffs/map.bin'


def cliff():
    art.make(2)
    c = TC.Cliff().build(); g = c.grid(3)
    s = tslib.Sec(); G = tslib.general()
    lo = TC.reach(c, (5, TC.FOOT)); hi = TC.reach(c, c.route[1][0]); walk = lo | hi
    chain = {(x, y) for x, a, b in c.chains for y in range(a, b + 1)}
    out = [[None] * TC.W for _ in range(TC.H)]
    for y in range(TC.H):
        for x in range(TC.W):
            v = g[y][x]
            if isinstance(v, tuple) and v[0] == 'over':
                from kit import cell_img
                m = s.picture(('chain', v[1], v[2][1]), cell_img(v), 3, behaviour=MB['MB_CLIMB_CHAIN'], layer=COVERED)
                out[y][x] = [m, 1, 0]; continue
            assert isinstance(v, int), v
            if v == TC.MOUTH: out[y][x] = [v, 0, 0]
            elif (x, y) in walk and (x, y) not in chain: out[y][x] = [v, 0, 3]
            else: out[y][x] = [v, 1, 0]
    warps = [(x, y) for x, y, _ in c.mouths]                 # 0 foot (1F), 1 L3 (into 2F), 2 L4 (out of 2F), 3 L7 (into 3F)
    return c, s, out, warps


def cave_rows(fn):
    """my floor's rows as cavern.Room text, with the ways out marked; returns room, doors [(x, y)], mats [(x, y)]"""
    r = fn(); rows = [list(x) for x in r.rows()]; doors, mats = [], []
    for y in range(len(rows)):
        for x in range(len(rows[0])):
            if rows[y][x] != 'e': continue
            rows[y][x] = '#'
            below = rows[y + 1][x] if y + 1 < len(rows) else '#'
            if y + 1 < len(rows) and below != '#':                      # in the north wall: a doorway, floor below it three wide
                if y == 2 and rows[1][x] == '#' and rows[3][x] != '#' and rows[2][x - 1] != '#':
                    rows[y][x] = '.'; doors.append((x, 1))             # 'e' drawn on the floor's top row: the doorway is the wall above
                else:
                    for i in (-1, 0, 1):
                        if rows[y + 1][x + i] == '#': rows[y + 1][x + i] = rows[y + 1][x]
                    doors.append((x, y))
            else:
                mats.append((x, y - 1))
    room = cavern.Room('\n'.join(''.join(r) for r in rows), cavern.SKIN['brown'])
    for x, y in doors: room.door(x, y)
    for x, y in mats: room.mat(x, y)
    objs = [(x, y, ch) for y, r in enumerate(rows) for x, ch in enumerate(r) if ch in 'Rr']
    return r, room, doors, mats, objs


CAVES = (('ChallengersTrail_1F', CV.floor1), ('ChallengersTrail_2F', CV.floor2), ('ChallengersTrail_3F', CV.floor3))


def caves():
    out = {}
    for name, fn in CAVES:
        r, room, doors, mats, objs = cave_rows(fn)
        ids, col = room.cells()
        for x, y, ch in objs: col[y][x] = (0, col[y][x][1] or 3)          # boulders and rocks are people: the ground under them is floor
        out[name] = (r, room, ids, col, doors, mats, objs)
    return out


def render(rel_or_name, ids, path, sec):
    sys.path.insert(0, os.path.join(tslib.ROOT, 'dev_scripts', 'kantu_falls'))
    import render as KR
    from PIL import Image
    t = KR.TS(sec); H, W = len(ids), len(ids[0]); im = Image.new('RGBA', (W * 16, H * 16)); cache = {}
    for y in range(H):
        for x in range(W):
            m = ids[y][x] & 1023
            if m not in cache: cache[m] = t.img(m).convert('RGBA')
            im.paste(cache[m], (x * 16, y * 16))
    im.save(path)


def write_layout(lid, rows, secondary=None, border=None):
    L = tslib.layouts()
    for l in L['layouts']:
        if l and l['id'] == lid:
            l['width'], l['height'] = len(rows[0]), len(rows)
            if secondary: l['secondary_tileset'] = secondary
            path = l['blockdata_filepath']; bpath = l['border_filepath']
    open(os.path.join(tslib.ROOT, 'data', 'layouts', 'layouts.json'), 'w').write(json.dumps(L, indent=2) + '\n')
    tslib.write_bin(path, [[m | c << 10 | e << 12 for m, c, e in r] for r in rows])
    if border: tslib.write_bin(bpath, border)


CAVE_DOOR = 0x20C                                  # the middle of the brown doorway in the north wall


def cave_door():
    """gTileset_Cave's doorway was only drawn: nothing walked into it (the Tiksi caves make it a door in their own copies, cavern.py).
    The Trail's three ways north go through it, so it becomes MB_NON_ANIMATED_DOOR here too. No other map has a warp on it"""
    f = os.path.join(tslib.ROOT, 'data/tilesets/secondary/cave/metatile_attributes.bin'); b = bytearray(open(f, 'rb').read())
    i = (CAVE_DOOR - 512) * 2; v = b[i] | b[i + 1] << 8; n = v & 0xff00 | tslib.MB['MB_NON_ANIMATED_DOOR']
    if n != v: b[i], b[i + 1] = n & 0xff, n >> 8; open(f, 'wb').write(b); print('gTileset_Cave %#x: behaviour %#x -> %#x' % (CAVE_DOOR, v & 0xff, n & 0xff))


def game_reach(ids, col, start, solid=()):
    """the squares the player can walk to from start by the game's rules: collision, the cave's one-way edges"""
    P, S = tslib.general(), tslib.Set('secondary/cave'); beh = lambda m: (P if m < 512 else S).meta(m)[1] & 0xFF
    H, W = len(ids), len(ids[0]); seen = {start}; q = [start]
    while q:
        x, y = q.pop()
        for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            a, b = x + dx, y + dy
            if not (0 <= a < W and 0 <= b < H) or (a, b) in seen or col[b][a][0] or (a, b) in solid: continue
            if tslib.blocked(dx, dy, beh(ids[y][x] & 1023), beh(ids[b][a] & 1023)): continue
            seen.add((a, b)); q.append((a, b))
    return seen


if __name__ == '__main__':
    c, s, out, warps = cliff()
    print('cliff: tiles %d, metatiles %d, mouths %s' % (len(s.tiles), len(s.mt), warps))
    cv = caves()
    for n, (r, room, ids, col, doors, mats, objs) in cv.items():
        rocks = {(x, y) for x, y, _ in objs}
        up = game_reach(ids, col, mats[0]); down = game_reach(ids, col, doors[0])
        near = lambda S, x, y: any(p in S for p in ((x, y), (x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)))
        print(n, 'door from the mat:', doors[0] in up, ' mat from the door:', mats[0] in down,
              ' without moving rocks:', doors[0] in game_reach(ids, col, mats[0], rocks),
              ' pins unreached:', [p[3] for p in r.pins if not near(up, p[0], p[1])],
              ' behind rocks:', [p[3] for p in r.pins if not near(game_reach(ids, col, mats[0], rocks), p[0], p[1])])
    if '--write' in sys.argv:
        s.write(REL)
        tslib.register('ChallengersCliff', REL, "Challenger's Trail's cliff: chains V3 down General's rock faces, climbed by ChallengersTrail_EventScript_Chain. "
                       'Written by dev_scripts/galangal/install_trail.py')
        write_layout('LAYOUT_CHALLENGERS_TRAIL_CLIFFS', out, 'gTileset_ChallengersCliff', [[TC.ROCK | 1 << 10] * 2] * 2)
        for n, (r, room, ids, col, doors, mats, objs) in cv.items():
            lid = 'LAYOUT_' + n.upper().replace('CHALLENGERSTRAIL', 'CHALLENGERS_TRAIL')
            write_layout(lid, [[[ids[y][x], col[y][x][0], col[y][x][1]] for x in range(len(ids[0]))] for y in range(len(ids))])
            render(n, ids, os.path.join(HERE, 'mockups', 'check_trail_%s.png' % n[-2:]), 'gTileset_Cave')
        render('cliff', [[m for m, _, _ in r] for r in out], os.path.join(HERE, 'mockups', 'check_trail_cliff.png'), 'gTileset_ChallengersCliff')
        cave_door()
        print('wrote')
