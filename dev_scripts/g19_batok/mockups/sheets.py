"""G19 mockup sheets. Writes, beside this file:

  g19_1_route.png               the whole mountain: how the five old maps, the new floors and the outside maps join
  g19_2_<map>.png               each new map at game scale (3x), with the player
  g19_3_<map>.png               each existing cave: today, and the proposal, at 3x
  g19_4_notes.png               the summit, Trainers, and what is left to settle
  whiterock.png                 (whiterock.py) the White Rock, V1 and V2

usage: .venv/bin/python -B dev_scripts/g19_batok/mockups/sheets.py
"""
import json, struct
from common import *
import caves, outside, whiterock

OUT = HERE
PAIR = 'gTileset_General + gTileset_Cave'


# ------------------------------------------------------------------------------------------------ what each map is
INFO = {
    'west_1f': dict(title='MtBatok_1F (44 x 32), existing', joins={(6, 30): 'Route 302', (32, 11): 'up to 2F'}),
    'west_2f': dict(title='MtBatok_2F (40 x 32), existing', joins={(29, 11): 'down to 1F', (10, 20): 'up to 3F'}),
    'west_3f': dict(title='MtBatok_3F (36 x 28), existing', joins={(9, 10): 'down to 2F', (29, 26): 'Faber Town'}),
    'east_1f': dict(title='MtBatok_East_1F (40 x 32), existing', joins={(33, 30): 'Route 307', (12, 11): 'up to East 2F'}),
    'east_2f': dict(title='MtBatok_East_2F (40 x 30), existing', joins={(6, 28): 'Faber Town', (28, 11): 'down to East 1F', (35, 3): 'NEW: up to East 3F'}),
    'east_3f': dict(title='NEW  MtBatok_East_3F (40 x 30), cave', joins={(34, 26): 'down to East 2F', (8, 9): 'out: Lower Face'}),
    'lower_face': dict(title='NEW  MtBatok_LowerFace (36 x 44), outside', joins={(12, 32): 'East 3F', (20, 4): 'into East 4F'}),
    'east_4f': dict(title='NEW  MtBatok_East_4F (30 x 24), cave', joins={(14, 22): 'out: Lower Face', (5, 2): 'out: Upper Face'}),
    'upper_face': dict(title='NEW  MtBatok_UpperFace (32 x 40), outside', joins={(10, 29): 'East 4F', (8, 22): 'tunnel A in', (12, 15): 'tunnel A out',
                                                                               (24, 16): 'tunnel B in', (20, 7): 'tunnel B out', (14, 0): 'Summit (map edge)',
                                                                               (30, 10): 'White Rock (nook)'}),
    'crevice': dict(title='NEW  MtBatok_Crevice (28 x 14), cave: two short tunnels', joins={(5, 12): 'A: from shelf B', (6, 5): 'A: out to shelf C',
                                                                                          (20, 12): 'B: from shelf C', (21, 5): 'B: out to shelf D'}),
    'summit': dict(title='NEW  MtBatok_Summit (28 x 22), outside', joins={(14, 21): 'Upper Face (map edge)'}),
}


def annotate(im, joins, surf=(), fall=(), boulders=(), trainers=(), hidden=(), s=SCALE, items=()):
    """im is already scaled by s"""
    d = ImageDraw.Draw(im)
    near = lambda p, S: any((p[0] + a, p[1] + b) in S for a, b in ((1, 0), (-1, 0), (0, 1), (0, -1)))
    surf, fall = set(surf), set(fall)
    surf |= {p for p in items if near(p, surf)}
    fall |= {p for p in items if near(p, fall)}
    outline_cells(d, surf, COLOURS['surf'], s, 4)
    outline_cells(d, fall, COLOURS['fall'], s, 4)
    for x, y in boulders:
        d.rectangle((x * 16 * s + 2, y * 16 * s + 2, (x + 1) * 16 * s - 2, (y + 1) * 16 * s - 2), outline=COLOURS['strength'], width=4)
    for x, y in hidden:
        tag(d, x, y + .6, '?', COLOURS['item'], s)
    for x, y in trainers:
        d.rectangle((x * 16 * s, y * 16 * s - 16 * s + 4, (x + 1) * 16 * s, (y + 1) * 16 * s), outline=COLOURS['trainer'], width=3)
    f = font(22, True)
    for (x, y), text in joins.items():
        X, Y = x * 16 * s + 8 * s, y * 16 * s + 8 * s
        w = d.textlength(text, font=f)
        bx = min(max(X - w / 2 - 8, 4), im.width - w - 20)
        by = Y - 52 if y > 2 else Y + 30
        d.rounded_rectangle((bx, by, bx + w + 16, by + 32), 8, fill=COLOURS['warp'], outline=(10, 40, 20), width=2)
        d.text((bx + 8, by + 4), text, font=f, fill=(10, 30, 15))
        d.ellipse((X - 10, Y - 10, X + 10, Y + 10), outline=COLOURS['warp'], width=4)
    return im


LEGEND = [(COLOURS['warp'], 'Green: where the map joins the next one (warp or map edge).'),
          (COLOURS['surf'], 'Blue outline: ground you can only reach by Surf (Mo\'s Badge, the fifth). Always reached from a shore you can walk to, so you can '
                            'always Surf back; side rooms also have a ledge back to the main way on foot.'),
          (COLOURS['fall'], 'Light blue outline: only by Waterfall (Larry\'s stamp, later). Each has a ledge back down on foot.'),
          (COLOURS['strength'], 'Orange: Strength boulders (east side only; HM04 is the hiker\'s on East 1F).'),
          (COLOURS['trainer'], 'Red box: a Trainer spot. Hikers, campers, picnickers, Black Belts, Experts, Rangers and Ace Trainers: all Emerald sprites, none FRLG-only.'),
          (COLOURS['item'], 'Poke Balls are items; "?" is a hidden item.')]


def cave_pic(name):
    c, out, sx, fx, stuck = caves.check(name)
    im = scaled(c.picture())
    annotate(im, INFO[name]['joins'], sx, fx, c.marks.get('b', []), c.marks.get('t', []), c.marks.get('i', []), items=c.marks.get('o', []) + c.marks.get('i', []))
    return c, im, out


def face_pic(name):
    f, out = outside.check(name)
    foot, surf, fall = outside.zones(f, name)
    land = lambda S: {p for p in S if f.can_stand(*p)}
    sx, fx = land(surf) - land(foot), land(fall) - land(surf)
    im = scaled(f.picture())
    annotate(im, INFO[name]['joins'], sx, fx, (), f.marks.get('t', []), (), items=f.marks.get('o', []))
    return f, im, out


def count_ids(ids):
    return len({v & 1023 for r in ids for v in r})


# ------------------------------------------------------------------------------------------------ today's maps
GFX = {'OBJ_EVENT_GFX_HIKER': 'people/hiker', 'OBJ_EVENT_GFX_CAMPER': 'people/camper', 'OBJ_EVENT_GFX_BLACK_BELT': 'people/black_belt'}
TODAY = dict(west_1f='MtBatok_1F', west_2f='MtBatok_2F', west_3f='MtBatok_3F', east_1f='MtBatok_East_1F', east_2f='MtBatok_East_2F')


def before_g19(rel):
    """a file's bytes as they were before G19 was installed (the parent of the commit that added East 3F), or as they are now"""
    import subprocess
    run = lambda *a: subprocess.run(['git', '-C', ROOT] + list(a), capture_output=True).stdout
    added = run('log', '--diff-filter=A', '--format=%H', '--', 'data/maps/MtBatok_East_3F/map.json').decode().split()
    if not added:
        return open(os.path.join(ROOT, rel), 'rb').read()
    return run('show', '%s~1:%s' % (added[-1], rel))


def today_pic(name):
    m = TODAY[name]
    mj = json.loads(before_g19('data/maps/%s/map.json' % m))
    lay = next(l for l in json.load(open(os.path.join(ROOT, 'data', 'layouts', 'layouts.json')))['layouts'] if l and l.get('id') == mj['layout'])
    raw = before_g19(lay['blockdata_filepath'])
    w, h = lay['width'], lay['height']
    v = struct.unpack('<%dH' % (w * h), raw[:2 * w * h])
    ids = [[v[y * w + x] for x in range(w)] for y in range(h)]
    im = cavern.picture(Tiles('cave'), ids).convert('RGBA')
    for o in mj.get('object_events', []):
        g = o['graphics_id']
        spr = mon(g.split('(')[1].rstrip(')').lower()) if 'SPECIES' in g else sprite(GFX.get(g, 'people/hiker'), 0)
        paste_sprite(im, spr, o['x'], o['y'])
    im = scaled(im)
    d = ImageDraw.Draw(im)
    for wp in mj.get('warp_events', []):
        X, Y = wp['x'] * 48 + 24, wp['y'] * 48 + 24
        d.ellipse((X - 10, Y - 10, X + 10, Y + 10), outline=COLOURS['warp'], width=4)
    return im, mj


# ------------------------------------------------------------------------------------------------ sheets
def new_map_sheet(name, kind, blurb, extra_note=''):
    obj, im, out = (cave_pic(name) if kind == 'cave' else face_pic(name))
    n = count_ids(obj.ids)
    sub = '%s, at 3x. Tileset pair: %s. %d metatiles, every one already in the game%s.' % (
        'Cave' if kind == 'cave' else 'Outside', PAIR, n, '' if name != 'upper_face' else ', and the White Rock: 1 new')
    checks = 'Checked by walking the game\'s rules: ' + '; '.join(out) + '.'
    sh = panel(INFO[name]['title'], sub, im, LEGEND, note=blurb + ' ' + extra_note + ' ' + checks)
    p = os.path.join(OUT, 'g19_2_%s.png' % name)
    sh.save(p)
    return p, n


def existing_sheet(name, blurb):
    t, mj = today_pic(name)
    c, im, out = cave_pic(name)
    both = side_by_side(t, im, labels=('Today (as on dev)', 'Proposal, same size, every old warp on its old square'))
    sub = '3x. Tileset pair: %s, as today. %d metatiles, all in the game. G2\'s rock Pokemon and the Strength hiker stay where they are.' % (PAIR, count_ids(c.ids))
    checks = 'Checked: ' + '; '.join(out) + '.'
    sh = panel(INFO[name]['title'], sub, both, LEGEND, note=blurb + ' ' + checks)
    p = os.path.join(OUT, 'g19_3_%s.png' % name)
    sh.save(p)
    return p


NEW = [
    ('east_3f', 'cave', 'The first new floor, up the ladder from East 2F (past its two boulders). The long cave: on foot west along the south gallery, '
                       'round the lake, up the west hall and into the north-west room, whose way out is a mat on its south wall. A spring falls from the '
                       'north wall into a pool that runs down to the lake: Surf crosses straight from the south gallery to the spring room. The boulder '
                       'corridor north of arrival reaches the spring\'s far side; Waterfall climbs the spring to an alcove, which drops back on foot.'),
    ('lower_face', 'face', 'The first time outside. Four shelves of General\'s rock, as on Kantu Falls: switchbacks on foot (stairs at the east end, '
                           'then the west, then the east), tall grass on each shelf, and a stream falling down the west edge from pool to pool. Surf and '
                           'Waterfall climb it as a shortcut once the player has Larry\'s stamp. East 4F\'s mouth is high in the top cliff.'),
    ('east_4f', 'cave', 'Shorter: one climb up through the rock, on shelves and steps, past a stream that runs down the middle into a pool. Out at '
                       'the top through a mat in a nook.'),
    ('upper_face', 'face', 'Higher, and in and out of the rock more and more: shelf A, stairs, shelf B, tunnel A (Crevice), shelf C, tunnel B, '
                           'shelf D, stairs, the top, and the Summit beyond the north edge. The fork runs east along shelf D to a nook '
                           'under the top cliff: the White Rock, Mossdeep\'s small white rock recoloured (V2), both picked.' 
                           ' G17 adds the Wish Tag scene there. The west stream is climbable by Waterfall, which skips both tunnels.'),
    ('crevice', 'cave', 'One small map holding both short tunnels, as Mt. Ember\'s summit path does. Each goes in from the south and comes out to the '
                       'south again, a shelf higher. Kept short on purpose: the outside stretches between them are short too.'),
    ('summit', 'face', 'The top: a last short cliff and stairs up to a crown with a ring of stones and the view. Meru, Faber\'s Leader, training at the top '
                      '(the owner\'s pick: a one-off sparring battle) and a hiker resting below it.'),
]

OLD = [
    ('west_1f', 'Route 302 to 2F. On foot the long way: up the west side, along the north gallery and down to the ladder. A lake fills the middle: '
                'Surf crosses straight to the ladder room (a shortcut for later), reaches an islet item and a grotto, whose ledge drops you back to '
                'the corridor home. Today\'s placeholder sign goes.'),
    ('west_2f', 'From 1F to 3F, through three rooms and a shelf with steps. A stream falls into a pool in the west: an islet item by Surf, and '
                'Waterfall up to an alcove whose path ends in a ledge down into the arrival room, so you walk back.'),
    ('west_3f', 'Round a lake to the way out to Faber Town: east, down a shelf (hop the ledge, or take the steps back up), into the way-out hall. '
                'Surf cuts across the lake; a dead-end room in the south-west holds an item.'),
    ('east_1f', 'Route 307 to East 2F. The rock Pokemon at the door and the Strength hiker stay on their squares, and no boulder stands between the '
                'door, the hiker and the ladder. Boulders shut the south-west room and a north room; the underground river also reaches the '
                'south-west room by Surf.'),
    ('east_2f', 'Faber Town to East 1F, as today, plus the new way up: a corridor north of the hole room, shut by two Strength boulders, to the '
                'ladder up to East 3F. A player from Faber Town goes down to the hiker for Strength first. A pool by the entrance: Waterfall to an '
                'alcove that drops back on foot.'),
]


if __name__ == '__main__':
    made = []
    for name, kind, blurb in NEW:
        p, n = new_map_sheet(name, kind, blurb)
        made.append(p); print(p, n)
    for name, blurb in OLD:
        p = existing_sheet(name, blurb)
        made.append(p); print(p)
