"""G19 plan A: stage the six new Mt. Batok maps, ready to install. Touches nothing in data/, src/ or include/.

The owner picked plan A (25 Dec): East 3F, Lower Face, East 4F, Upper Face, Crevice and Summit, with the White Rock as a nook on
the Upper Face (Mossdeep's small white rock, recoloured: V2). Each map comes straight from the mockups in ../mockups, so what the
owner saw is what gets built.

Writes, under staged/ beside this file:
  <Map>/map.bin, border.bin    the layout (metatile | collision << 10 | elevation << 12), as data/layouts/ wants it
  <Map>/map.json               the map header: warps, connections, no events yet (scripts come with the install)
  <Map>/spots.json             where the mockup puts items, hidden items, Trainers, people and the White Rock
  layouts.json                 the six entries to append to data/layouts/layouts.json
  map_groups.json              the new group, gMapGroup_MtBatok (group 8 is full at 128 maps)
  <Old map>/map.bin            the five caves there today, re-laid as drawn (the owner approved them, 25 Dec); borders unchanged
  existing_maps.json           what changes in those five maps' map.json: East 2F's new ladder, people moved, placeholder signs out
  white_rock/                  the rock's 4 tiles (indexed PNG), palette 12 and its metatile, for gTileset_Cave
  check.txt                    every map walked by the game's own rules, read back from the staged files
  seams.png                    the Upper Face and the Summit side by side at their shared edge

usage: .venv/bin/python -B dev_scripts/g19_batok/plan_a/stage.py
"""
import json, os, struct, sys
from collections import deque

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', 'mockups'))
from common import *                     # noqa: E402  (ROOT, Tiles, Image, cavern ...)
import caves, outside, whiterock         # noqa: E402

BUILD = os.path.dirname(os.path.abspath(__file__))   # common's HERE is the mockups folder
OUT = os.path.join(BUILD, 'staged')
TILESET = Tiles('cave')                  # General + Cave, the pair every Batok map uses
ROCK_ID = 0x39E   # the White Rock: gTileset_Cave's next free metatile on 25 Dec, installed there (install.py)
GROUP = 'gMapGroup_MtBatok'

# map key -> (folder / map name, MAP_ id, LAYOUT_ id, kind)
MAPS = [
    ('east_3f', 'MtBatok_East_3F', 'MAP_MT_BATOK_EAST_3F', 'LAYOUT_MT_BATOK_EAST_3F', 'cave'),
    ('lower_face', 'MtBatok_LowerFace', 'MAP_MT_BATOK_LOWER_FACE', 'LAYOUT_MT_BATOK_LOWER_FACE', 'face'),
    ('east_4f', 'MtBatok_East_4F', 'MAP_MT_BATOK_EAST_4F', 'LAYOUT_MT_BATOK_EAST_4F', 'cave'),
    ('upper_face', 'MtBatok_UpperFace', 'MAP_MT_BATOK_UPPER_FACE', 'LAYOUT_MT_BATOK_UPPER_FACE', 'face'),
    ('crevice', 'MtBatok_Crevice', 'MAP_MT_BATOK_CREVICE', 'LAYOUT_MT_BATOK_CREVICE', 'cave'),
    ('summit', 'MtBatok_Summit', 'MAP_MT_BATOK_SUMMIT', 'LAYOUT_MT_BATOK_SUMMIT', 'face'),
]
ID = {k: mid for k, _, mid, _, _ in MAPS}
ID['east_2f'] = 'MAP_MT_BATOK_EAST_2F'

# warps, in id order per map: (square, (to map, to warp id)). Squares are checked against the metatiles below.
EAST_2F_NEW = (35, 3)                    # the ladder up in the re-laid East 2F (the caves sheet); its warp id there is 2
WARPS = {
    'east_3f':    [((34, 26), ('east_2f', 2)), ((8, 9), ('lower_face', 0))],
    'lower_face': [((12, 32), ('east_3f', 1)), ((20, 4), ('east_4f', 0))],
    'east_4f':    [((14, 22), ('lower_face', 1)), ((5, 2), ('upper_face', 0))],
    'upper_face': [((10, 29), ('east_4f', 1)), ((8, 22), ('crevice', 0)), ((12, 15), ('crevice', 1)),
                   ((24, 16), ('crevice', 2)), ((20, 7), ('crevice', 3))],
    'crevice':    [((5, 12), ('upper_face', 1)), ((6, 5), ('upper_face', 2)), ((20, 12), ('upper_face', 3)), ((21, 5), ('upper_face', 4))],
    'summit':     [],
}
CONNECT = {'upper_face': [('up', 'summit', 0)], 'summit': [('down', 'upper_face', 0)]}
# which warps must join on foot inside each map (Strength allowed): the main way up
MAIN = {'east_3f': [(0, 1)], 'lower_face': [(0, 1)], 'east_4f': [(0, 1)], 'upper_face': [(0, 1), (2, 3), (4, 'N')],
        'crevice': [(0, 1), (2, 3)], 'summit': [('S', 'top')]}

# header fields: caves as Batok's caves today, outside as a mountain route; outside weather and music as the owner picked
# (25 Dec, "yep those are fine" to wild.py's OUTSIDE)
CAVE_HEAD = dict(music='MUS_MT_PYRE', region='REGION_HOENN', region_map_section='MAPSEC_MT_BATOK', requires_flash=False,
                 weather='WEATHER_NONE', map_type='MAP_TYPE_UNDERGROUND', allow_cycling=True, allow_escaping=True, allow_running=True,
                 show_map_name=True, battle_scene='MAP_BATTLE_SCENE_NORMAL')
FACE_HEAD = dict(CAVE_HEAD, map_type='MAP_TYPE_ROUTE', allow_escaping=False)

# behaviours (include/constants/metatile_behaviors.h)
SURFABLE = {0x10, 0x11, 0x12, 0x13, 0x15}
WATERFALL, LADDER, SOUTH_WARP = 0x13, 0x61, 0x65
JUMP = {0x38: (1, 0), 0x39: (-1, 0), 0x3A: (0, -1), 0x3B: (0, 1)}
# one-way walls, as the game's IsMetatileDirectionallyImpassable (src/event_object_movement.c): a move is refused if the square it
# leaves blocks that side, or the square it enters blocks the side it comes in by (src/metatile_behavior.c's Is*Blocked)
BLOCKS = {'N': {0x32, 0x34, 0x35, 0xC0, 0xD7, 0xD8}, 'S': {0x33, 0x36, 0x37, 0xC0, 0xD7, 0xD8},
          'E': {0x30, 0x34, 0x36, 0xC1, 0xD9, 0xBE}, 'W': {0x31, 0x35, 0x37, 0xC1, 0xD9, 0xBE}}
SIDE = {(0, 1): ('S', 'N'), (0, -1): ('N', 'S'), (1, 0): ('E', 'W'), (-1, 0): ('W', 'E')}


def edge_blocked(b_from, b_to, d):
    out, into = SIDE[d]
    return b_from in BLOCKS[out] or b_to in BLOCKS[into]


def behaviour(m):
    if m == ROCK_ID:
        return 0
    return TILESET.p.attr(m) & 0xFF


# ------------------------------------------------------------------------------------------------ collision for the outside maps
def face_cells(f):
    """outside: walkable ground 0/3, water and falls 0/1, cave mouths 0/0 (as Kantu Falls), everything else solid 1/0"""
    falls = {(x, y) for a, b, c, d, _ in f.m.falls for x in range(a, b + 1) for y in range(c, d + 1)}
    col = [[(1, 0)] * f.w for _ in range(f.h)]
    for y in range(f.h):
        for x in range(f.w):
            v = f.ids[y][x]
            if v == 0xA7:
                col[y][x] = (0, 0)
            elif f.m.kind(x, y) == 'w' or (x, y) in falls or v == 0xC1 or behaviour(v) in SURFABLE:
                col[y][x] = (0, 1)
            elif f.can_stand(x, y):
                col[y][x] = (0, 3)
    return col


def make(key):
    m = (caves.MAPS.get(key) or outside.MAPS[key])()
    ids = [row[:] for row in m.ids]
    col = [row[:] for row in m.col] if hasattr(m, 'col') else face_cells(m)
    for x, y in m.marks.get('W', []):     # the White Rock: its own new metatile, solid
        ids[y][x], col[y][x] = ROCK_ID, (1, 0)
    return m, ids, col


# ------------------------------------------------------------------------------------------------ the game's rules, on the staged data
def walk(ids, col, solid, starts, surf=False, waterfall=False, boulders=(), strength=False):
    """squares reachable from starts. Ledges one way; water by Surf; falls down by Surf, up by Waterfall; elevation must match unless
    one side is 0 or 15; boulders block unless Strength (the boulder is pushed out of the way)."""
    H, W = len(ids), len(ids[0])
    bl = set(boulders)
    q = deque((s, col[s[1]][s[0]][1] or 3, False) for s in starts)
    seen = {(s, False) for s in starts}
    got = set(starts)
    while q:
        (x, y), z, swim = q.popleft()
        for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            a, b = x + dx, y + dy
            if not (0 <= a < W and 0 <= b < H) or (a, b) in solid:
                continue
            if (a, b) in bl and not strength:
                continue
            c, e = col[b][a]
            beh = behaviour(ids[b][a] & 1023)
            if edge_blocked(behaviour(ids[y][x] & 1023), beh, (dx, dy)):
                continue
            if beh in JUMP:                               # a ledge: only jumped, in its direction, landing one square on
                if JUMP[beh] != (dx, dy) or swim:
                    continue
                a2, b2 = a + dx, b + dy
                if not (0 <= a2 < W and 0 <= b2 < H) or col[b2][a2][0] or (a2, b2) in solid:
                    continue
                nxt = ((a2, b2), col[b2][a2][1] or z, False)
            elif c:
                continue
            elif beh in SURFABLE:
                if not surf:
                    continue
                if beh == WATERFALL and dy == -1 and not waterfall:
                    continue
                if beh == WATERFALL and dy != 1 and not (dy == -1 and waterfall):
                    continue
                nxt = ((a, b), 1, True)
            else:
                if not swim and e not in (0, 15) and z not in (0, 15) and e != z:
                    continue
                nxt = ((a, b), e if e not in (0, 15) else z, False)
            key = (nxt[0], nxt[2])
            if key in seen:
                continue
            seen.add(key); got.add(nxt[0]); q.append(nxt)
    return got


def check_map(key, m, ids, col):
    lines = []
    warps = [w for w, _ in WARPS[key]]
    for (x, y) in warps:
        v = ids[y][x] & 1023
        assert col[y][x][0] == 0, (key, 'warp on a solid square', x, y)
        kind = 'mouth' if v == 0xA7 else 'ladder' if behaviour(v) == LADDER else 'exit' if behaviour(v) == SOUTH_WARP else hex(behaviour(v))
        lines.append('  warp %-9s at %s: %s' % (len(lines), (x, y), kind))
    solid = {p for k in 'otnkWig' for p in m.marks.get(k, []) if k != 'i'}
    boulders = m.marks.get('b', [])
    H, W = len(ids), len(ids[0])
    edge_n = [(x, 0) for x in range(W) if col[0][x] == (0, 3)]
    edge_s = [(x, H - 1) for x in range(W) if col[H - 1][x] == (0, 3)]
    named = {i: [w] for i, w in enumerate(warps)}
    named['N'], named['S'] = edge_n, edge_s
    named['top'] = [p for p in m.marks.get('t', [])][:1]
    near = lambda p: {(p[0] + 1, p[1]), (p[0] - 1, p[1]), (p[0], p[1] + 1), (p[0], p[1] - 1), p}
    for a, b in MAIN[key]:
        A = named[a]
        got = walk(ids, col, solid, A, boulders=boulders, strength=True)
        ok = any(near(p) & got for p in named[b])
        back = walk(ids, col, solid, [p for p in named[b] if p not in solid] or
                    [q for p in named[b] for q in near(p) if q in got], boulders=boulders, strength=True)
        ok2 = any(near(p) & back for p in A)
        lines.append('  main way %s <-> %s on foot (Strength allowed): %s' % (a, b, 'yes' if ok and ok2 else 'NO'))
        assert ok and ok2, (key, a, b)
    starts = [w for w in warps] + edge_n + edge_s
    foot = walk(ids, col, solid, starts, boulders=boulders, strength=True)
    nostr = walk(ids, col, solid, starts, boulders=boulders, strength=False)
    surf = walk(ids, col, solid, starts, surf=True, boulders=boulders, strength=True)
    fall = walk(ids, col, solid, starts, surf=True, waterfall=True, boulders=boulders, strength=True)
    land = lambda S: {p for p in S if col[p[1]][p[0]][1] != 1}
    stuck = [p for p in land(fall) if not (walk(ids, col, solid, [p], surf=True, boulders=boulders, strength=True) & set(starts))]
    lines.append('  land: %d on foot, %d more with Strength, %d more by Surf, %d more by Waterfall; shut in: %d' % (
        len(land(nostr)), len(land(foot) - land(nostr)), len(land(surf) - land(foot)), len(land(fall) - land(surf)), len(stuck)))
    assert not stuck, (key, stuck[:5])
    items = [(k, p) for k in 'oi' for p in m.marks.get(k, [])]
    unreach = [p for k, p in items if not (near(p) & fall)]
    lines.append('  items: %d, all reachable: %s' % (len(items), 'yes' if not unreach else 'NO %s' % unreach))
    assert not unreach, (key, unreach)
    return lines


# ------------------------------------------------------------------------------------------------ files
def jsave(path, d):
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, 'w') as fh:
        fh.write(json.dumps(d, indent=2, ensure_ascii=False) + '\n')


def write_bin(path, ids, col):
    v = [ids[y][x] | col[y][x][0] << 10 | col[y][x][1] << 12 for y in range(len(ids)) for x in range(len(ids[0]))]
    os.makedirs(os.path.dirname(path), exist_ok=True)
    open(path, 'wb').write(struct.pack('<%dH' % len(v), *v))


def read_bin(path, w, h):
    v = struct.unpack('<%dH' % (w * h), open(path, 'rb').read())
    return ([[v[y * w + x] & 0x3FF for x in range(w)] for y in range(h)],
            [[((v[y * w + x] >> 10) & 3, v[y * w + x] >> 12) for x in range(w)] for y in range(h)])


BORDER = {'cave': [0x211] * 4, 'face': [0x071] * 4}      # cave rock as Batok's caves; outside: the mountain's rock top


def spots(m):
    def who(p):
        return getattr(m, 'people', {}).get(p)
    return dict(
        items=[dict(x=x, y=y) for x, y in m.marks.get('o', [])],
        hidden_items=[dict(x=x, y=y) for x, y in m.marks.get('i', [])],
        trainers=[dict(x=x, y=y, sprite=who((x, y))) for x, y in m.marks.get('t', [])],
        people=[dict(x=x, y=y, sprite=who((x, y))) for x, y in m.marks.get('n', [])],
        strength_boulders=[dict(x=x, y=y) for x, y in m.marks.get('b', [])],
        white_rock=[dict(x=x, y=y, metatile=hex(ROCK_ID), note='solid; a bg event here for G17\'s Wish Tag scene')
                    for x, y in m.marks.get('W', [])],
        note='Trainer count, who is at the summit, items and wild tables are still open with the owner: these are the mockup\'s spots.')


def white_rock_files():
    d = os.path.join(OUT, 'white_rock')
    os.makedirs(d, exist_ok=True)
    top = whiterock.v2()
    cols = []
    for y in range(16):
        for x in range(16):
            p = top.getpixel((x, y))
            if p[3] and p[:3] not in cols:
                cols.append(p[:3])
    assert len(cols) <= 15
    pal = [(0, 0, 0)] + cols + [(0, 0, 0)] * (15 - len(cols))
    im = Image.new('P', (16, 16), 0)
    im.putpalette([c for rgb in pal for c in rgb])
    for y in range(16):
        for x in range(16):
            p = top.getpixel((x, y))
            if p[3]:
                im.putpixel((x, y), cols.index(p[:3]) + 1)
    im.save(os.path.join(d, 'tiles.png'))
    with open(os.path.join(d, '12.pal'), 'w', newline='') as fh:
        fh.write('JASC-PAL\r\n0100\r\n16\r\n' + ''.join('%d %d %d\r\n' % c for c in pal))
    grass = TILESET.p.meta(0x001)
    jsave(os.path.join(d, 'metatile.json'), dict(
        metatile=hex(ROCK_ID), tileset='gTileset_Cave', palette=12,
        bottom_layer=[hex(e) for e in grass[:4]], bottom_layer_note='copied from General\'s grass, metatile 0x001, as Mossdeep\'s 0x300 does',
        top_layer='the four 8x8 tiles of tiles.png, left to right, top to bottom, in palette 12, no flips',
        attributes='0x1000 (behaviour 0, layer type covered), as Mossdeep 0x300',
        source='gTileset_Mossdeep metatile 0x300, recoloured (V2, picked 25 Dec): dev_scripts/g19_batok/mockups/whiterock.py'))


# ------------------------------------------------------------------------------------------------ the five caves there today
OLD = [('west_1f', 'MtBatok_1F'), ('west_2f', 'MtBatok_2F'), ('west_3f', 'MtBatok_3F'),
       ('east_1f', 'MtBatok_East_1F'), ('east_2f', 'MtBatok_East_2F')]
# the main way through each, square to square, and whether Strength may be used: East 1F's door, hiker and ladder must join
# without it (Strength is the hiker's), and East 2F's way up to East 3F is behind two boulders
OLD_MAIN = {
    'west_1f': [((6, 30), (32, 11), False)],
    'west_2f': [((29, 11), (10, 20), False)],
    'west_3f': [((9, 10), (29, 26), False)],
    'east_1f': [((33, 30), (12, 11), False), ((33, 30), (21, 13), False)],
    'east_2f': [((6, 28), (28, 11), False), ((28, 11), EAST_2F_NEW, True)],
}
WARP_MARKS = 'UHX'
# today's talking people move to these squares where the mockup has one for them
PERSON_SPOT = {('MtBatok_1F', 'MtBatok_1F_EventScript_Route1'): (9, 25)}


def pre_install(rel):
    """a file as it was before G19 was installed (the parent of the commit that added East 3F), or as it is if not installed yet"""
    import subprocess
    run = lambda *a: subprocess.run(['git', '-C', ROOT] + list(a), capture_output=True, text=True).stdout.strip()
    added = run('log', '--diff-filter=A', '--format=%H', '--', 'data/maps/MtBatok_East_3F/map.json').split('\n')[-1]
    if not added:
        return open(os.path.join(ROOT, rel)).read()
    return run('show', '%s~1:%s' % (added, rel)) + '\n'


def stage_existing(key, name):
    m = caves.MAPS[key]()
    ids, col = [r[:] for r in m.ids], [r[:] for r in m.col]
    mj = json.loads(pre_install(os.path.join('data', 'maps', name, 'map.json')))
    lay = next(l for l in json.load(open(os.path.join(ROOT, 'data', 'layouts', 'layouts.json')))['layouts'] if l and l.get('id') == mj['layout'])
    w, h = len(ids[0]), len(ids)
    assert (w, h) == (lay['width'], lay['height']), (name, 'size changed')
    lines = ['%s (%d x %d, re-laid, %d metatiles)' % (name, w, h, len({v & 1023 for r in ids for v in r}))]
    warps = [(e['x'], e['y']) for e in mj['warp_events']] + ([EAST_2F_NEW] if key == 'east_2f' else [])
    marked = {p for k in WARP_MARKS for p in m.marks.get(k, [])}
    for i, (x, y) in enumerate(warps):
        assert (x, y) in marked and col[y][x][0] == 0, (name, 'warp', i, (x, y), 'not on a way in or out')
        v = ids[y][x] & 1023
        lines.append('  warp %d at %s: %s%s' % (i, (x, y), 'ladder' if behaviour(v) == LADDER else 'exit' if behaviour(v) == SOUTH_WARP else hex(behaviour(v)),
                                              '  (NEW: up to East 3F)' if (x, y) == EAST_2F_NEW else ''))
    # the mockup's own things are solid; G2's rock Pokemon appear only for a player coming in from outside without Badge 5
    solid = {p for k in 'otk' for p in m.marks.get(k, [])}
    boulders = m.marks.get('b', [])
    moves, keep = [], []
    for o in mj['object_events']:
        g, sq = o['graphics_id'], (o['x'], o['y'])
        if 'SPECIES' in g or o['script'].endswith('StrengthHiker'):
            assert col[sq[1]][sq[0]][0] == 0, (name, o['script'], sq, 'not on floor')
            keep.append(dict(script=o['script'], graphics=g, at=sq))
            if 'SPECIES' not in g:
                solid.add(sq)
            continue
        moves.append(o)
    near = lambda p: {(p[0] + 1, p[1]), (p[0] - 1, p[1]), (p[0], p[1] + 1), (p[0], p[1] - 1), p}

    def main_ok(sol):
        for A, B, st in OLD_MAIN[key]:
            got = walk(ids, col, sol, [A], boulders=boulders, strength=st)
            if not near(B) & got:
                return False
            back = walk(ids, col, sol, [q for q in near(B) if q in got and q not in sol] or [B], boulders=boulders, strength=st)
            if A not in back:
                return False
        return True

    assert main_ok(solid), (name, 'main way broken by the mockup itself')
    moved = []
    foot = walk(ids, col, solid, [warps[0]], boulders=boulders, strength=False)
    for o in moves:
        old = (o['x'], o['y'])
        spot = PERSON_SPOT.get((name, o['script']))
        if spot is None:
            if old in foot and col[old[1]][old[0]] == (0, 3) and main_ok(solid | {old}) and all(abs(old[0] - a) + abs(old[1] - b) > 2 for a, b in warps):
                spot = old
            else:
                cands = sorted((p for p in foot if col[p[1]][p[0]] == (0, 3) and p not in solid and p not in m.marks.get('i', [])
                                and all(abs(p[0] - a) + abs(p[1] - b) > 2 for a, b in warps)
                                and all((q in foot or q in solid) for q in near(p))),
                               key=lambda p: (abs(p[0] - old[0]) + abs(p[1] - old[1]), p))
                spot = next(p for p in cands if main_ok(solid | {p}))
        assert main_ok(solid | {spot}), (name, o['script'], spot)
        solid.add(spot)
        moved.append(dict(script=o['script'], graphics=o['graphics_id'], from_=old, to=spot))
        lines.append('  %s (%s): %s -> %s' % (o['script'].split('_EventScript_')[-1], o['graphics_id'][14:].lower(), old, spot))
    for k in keep:
        lines.append('  %s (%s) stays at %s' % (k['script'].split('_EventScript_')[-1], k['graphics'][14:].lower(), k['at']))
    for A, B, st in OLD_MAIN[key]:
        lines.append('  main way %s <-> %s on foot%s: yes' % (A, B, ' with Strength' if st else ', no Strength'))
    starts = warps
    fall = walk(ids, col, solid, starts, surf=True, waterfall=True, boulders=boulders, strength=True)
    surf = walk(ids, col, solid, starts, surf=True, boulders=boulders, strength=True)
    foot2 = walk(ids, col, solid, starts, boulders=boulders, strength=True)
    land = lambda S: {p for p in S if col[p[1]][p[0]][1] != 1}
    stuck = [p for p in land(fall) if not (walk(ids, col, solid, [p], surf=True, boulders=boulders, strength=True) & set(starts))]
    items = [p for k in 'oi' for p in m.marks.get(k, [])]
    unreach = [p for p in items if not (near(p) & fall)]
    lines.append('  land: %d on foot, %d more by Surf, %d more by Waterfall; shut in: %d; items %d, all reachable: %s' % (
        len(land(foot2)), len(land(surf) - land(foot2)), len(land(fall) - land(surf)), len(stuck), len(items), 'yes' if not unreach else unreach))
    assert not stuck and not unreach, (name, stuck[:4], unreach)
    d = os.path.join(OUT, name)
    write_bin(os.path.join(d, 'map.bin'), ids, col)
    assert read_bin(os.path.join(d, 'map.bin'), w, h)[0] == [[v & 1023 for v in r] for r in ids]
    jsave(os.path.join(d, 'spots.json'), spots(m))
    signs = [dict(x=b['x'], y=b['y'], script=b['script']) for b in mj['bg_events'] if b['script'].endswith('PlaceholderSign')]
    ch = dict(layout='copy staged/%s/map.bin over %s (same size, border unchanged)' % (name, lay['blockdata_filepath']),
              warps_kept=[dict(x=x, y=y) for x, y in warps[:len(mj['warp_events'])]],
              move_objects=[dict(script=o['script'], x=o['to'][0], y=o['to'][1], was=list(o['from_'])) for o in moved],
              keep_objects=[dict(script=k['script'], x=k['at'][0], y=k['at'][1]) for k in keep],
              remove_bg_events=signs, remove_bg_events_note='the placeholder signs go, and their scripts in scripts.pory')
    if key == 'east_2f':
        ch['add_warp'] = dict(x=EAST_2F_NEW[0], y=EAST_2F_NEW[1], elevation=3, dest_map='MAP_MT_BATOK_EAST_3F', dest_warp_id='0', becomes_warp_id=2)
    return lines, ch


def main():
    os.makedirs(OUT, exist_ok=True)
    report = ['G19 plan A, staged maps checked by the game\'s rules (read back from staged/*/map.bin)', '']
    layouts, group = [], []
    built = {}
    for key, name, mid, lid, kind in MAPS:
        m, ids, col = make(key)
        w, h = len(ids[0]), len(ids)
        d = os.path.join(OUT, name)
        write_bin(os.path.join(d, 'map.bin'), ids, col)
        open(os.path.join(d, 'border.bin'), 'wb').write(struct.pack('<4H', *[v | 1 << 10 for v in BORDER[kind]]))
        ids2, col2 = read_bin(os.path.join(d, 'map.bin'), w, h)
        assert ids2 == [[v & 1023 for v in r] for r in ids]
        report.append('%s (%d x %d, %s, %d metatiles)' % (name, w, h, kind, len({v for r in ids2 for v in r})))
        report += check_map(key, m, ids2, col2)
        report.append('')
        head = dict(id=mid, name=name, layout=lid, **(CAVE_HEAD if kind == 'cave' else FACE_HEAD))
        if kind != 'cave':
            import wild
            head['weather'], head['music'] = wild.OUTSIDE[name][:2]
        head['connections'] = [dict(map=ID[t], offset=o, direction=dr) for dr, t, o in CONNECT.get(key, [])] or None
        head['object_events'] = []
        head['warp_events'] = [dict(x=x, y=y, elevation=col2[y][x][1] or 3, dest_map=ID[t], dest_warp_id=str(i))
                               for (x, y), (t, i) in WARPS[key]]
        head['coord_events'] = []
        head['bg_events'] = []
        jsave(os.path.join(d, 'map.json'), head)
        jsave(os.path.join(d, 'spots.json'), spots(m))
        layouts.append(dict(id=lid, name=name + '_Layout', width=w, height=h, primary_tileset='gTileset_General',
                            secondary_tileset='gTileset_Cave', border_filepath='data/layouts/%s/border.bin' % name,
                            blockdata_filepath='data/layouts/%s/map.bin' % name, layout_version='emerald'))
        group.append(name)
        built[key] = (m, ids2, col2)

    # every warp has a partner that points back
    for key, ws in WARPS.items():
        for i, (sq, (t, j)) in enumerate(ws):
            if t == 'east_2f':
                continue
            back = WARPS[t][j][1]
            assert back == (key, i), ('warp does not point back', key, i, t, j, back)
    report.append('Warps: every warp\'s destination points back to it (East 2F\'s new ladder is staged with the old caves below).')

    # the shared edge: walkable columns must meet
    u, s = built['upper_face'], built['summit']
    shared = min(len(u[1][0]), len(s[1][0]))
    top = [x for x in range(shared) if u[2][0][x][0] == 0]
    bot = [x for x in range(shared) if s[2][-1][x][0] == 0]
    assert top == bot, ('Upper Face and Summit edges do not meet', top, bot)
    extra = [x for x in range(shared, len(u[1][0])) if u[2][0][x][0] == 0]
    report.append('Edge: along the %d columns they share (offset 0), the Upper Face\'s north edge and the Summit\'s south edge are open on '
                  'the same squares. Upper Face columns %s run into the border (solid rock top), as at any map\'s side.' % (shared, extra))
    pu, ps = scaled(u[0].picture(), 2), scaled(s[0].picture(), 2)
    seam = Image.new('RGB', (max(pu.width, ps.width), pu.height // 3 + ps.height), (28, 30, 36))
    seam.paste(ps, (0, 0)); seam.paste(pu.crop((0, 0, pu.width, pu.height // 3)), (0, ps.height))
    seam.save(os.path.join(OUT, 'seams.png'))

    jsave(os.path.join(OUT, 'layouts.json'), dict(append_to='data/layouts/layouts.json', layouts=layouts))
    jsave(os.path.join(OUT, 'map_groups.json'), dict(note='group 8 (gMapGroup_TosaRoutesAndInteriors) is full at 128 maps; '
                                                         'a group of its own, as Kantu Peak has', group_order_append=GROUP, groups={GROUP: group}))
    report.append('')
    report.append('The five caves there today, re-laid as drawn (approved 25 Dec)')
    report.append('')
    changes = {}
    for key, name in OLD:
        lines, ch = stage_existing(key, name)
        report += lines + ['']
        changes[name] = ch
    jsave(os.path.join(OUT, 'existing_maps.json'), changes)
    white_rock_files()
    with open(os.path.join(OUT, 'check.txt'), 'w') as fh:
        fh.write('\n'.join(report) + '\n')
    print('\n'.join(report))


if __name__ == '__main__':
    main()
