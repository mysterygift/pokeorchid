"""G19: install Mt. Batok all the way up into the game (plan A, every choice the owner's; INSTALL.md has the steps).

Reads staged/ (stage.py, trainers.py, wild.py) and writes the game files:
  data/layouts/   the six new layouts, the five re-laid caves' map.bin, layouts.json
  data/maps/      the six new maps (map.json, scripts.pory), the five caves' map.json and scripts.pory, map_groups.json;
                  data/event_scripts.s includes the new maps' scripts
  data/tilesets/secondary/cave/   the White Rock: 4 tiles, palette 12, metatile 0x39E
  include/constants/opponents.h, src/data/trainers.party   34 FREE slots claimed
  include/constants/flags.h       41 FREE flags claimed (32 item balls, 8 hidden items, Meru's Black Belt)
  src/data/wild_encounters.json   22 tables replaced or added

Dry run by default (checks only, writes nothing); --write to install. Run it once, on a tree where nothing of G19 is in yet:
it refuses if any of its maps, flags or Trainers is already there. After Porymap edits to these maps, don't rerun it.

usage: .venv/bin/python -B dev_scripts/g19_batok/plan_a/install.py [--write]
"""
import json, os, re, shutil, struct, sys

BUILD = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(BUILD, '..', '..', '..'))
S = os.path.join(BUILD, 'staged')
WRITE = '--write' in sys.argv
NEW = ['MtBatok_East_3F', 'MtBatok_LowerFace', 'MtBatok_East_4F', 'MtBatok_UpperFace', 'MtBatok_Crevice', 'MtBatok_Summit']
OLD = ['MtBatok_1F', 'MtBatok_2F', 'MtBatok_3F', 'MtBatok_East_1F', 'MtBatok_East_2F']
GEN = ('// --- G19: dev_scripts/g19_batok/plan_a/install.py (generated) ---', '// --- end G19 ---')

# items, in each map's spots.json order: the west side (Lv 12-16) gets early things, the climb better ones
ITEMS = {
    'MtBatok_1F': ['POTION', 'GREAT_BALL', 'ESCAPE_ROPE', 'HARD_STONE'],
    'MtBatok_2F': ['SUPER_POTION', 'REPEL', 'X_ATTACK', 'EVERSTONE'],
    'MtBatok_3F': ['FULL_HEAL', 'SUPER_REPEL', 'MOON_STONE'],
    'MtBatok_East_1F': ['ULTRA_BALL', 'HYPER_POTION', 'PROTEIN'],
    'MtBatok_East_2F': ['REVIVE', 'MAX_REPEL', 'IRON'],
    'MtBatok_East_3F': ['ULTRA_BALL', 'DAWN_STONE', 'CARBOS', 'PP_UP', 'REVIVE'],
    'MtBatok_LowerFace': ['MAX_REPEL', 'SHARP_BEAK', 'HP_UP'],
    'MtBatok_East_4F': ['FIRE_STONE', 'MAX_POTION'],
    'MtBatok_UpperFace': ['FULL_RESTORE', 'CALCIUM', 'MAX_REVIVE'],
    'MtBatok_Crevice': ['MAX_ELIXIR'],
    'MtBatok_Summit': ['PP_MAX'],
}
HIDDEN = {
    'MtBatok_1F': ['STARDUST'], 'MtBatok_2F': ['SOFT_SAND'], 'MtBatok_3F': ['ETHER'], 'MtBatok_East_1F': ['NUGGET'],
    'MtBatok_East_2F': ['STAR_PIECE'], 'MtBatok_East_3F': ['RARE_CANDY'], 'MtBatok_East_4F': ['STAR_PIECE'], 'MtBatok_Crevice': ['NUGGET'],
}
# the talking people the mockups drew on the new maps (the caves' own people keep their scripts)
PEOPLE = {
    ('MtBatok_LowerFace', 15, 34): ("Out in the open at last! After all those tunnels, the wind feels wonderful.\\p"
                                    "From here it's switchbacks most of the way. Then back into the rock for a bit."),
    ('MtBatok_Summit', 20, 17): ("On a clear day you can see all of Tosa from up here.\\p"
                                 "Faber's pools, the falls, the port... I come up just to look."),
}
WHITE_ROCK = ('MtBatok_UpperFace', 30, 10, "A small white rock, smooth and oddly warm to the touch.")
BLACK_BELT_FLAG = 'FLAG_RECEIVED_BLACK_BELT_BATOK'
DIRS = {'down': (0, 1), 'left': (-1, 0), 'right': (1, 0), 'up': (0, -1)}


def rd(p):
    return open(os.path.join(ROOT, p), newline='').read()


def wr(p, s):
    if WRITE:
        os.makedirs(os.path.dirname(os.path.join(ROOT, p)), exist_ok=True)
        open(os.path.join(ROOT, p), 'w', newline='').write(s)


def jdump(d):
    return json.dumps(d, indent=2, ensure_ascii=False) + '\n'


def sj(*p):
    return json.load(open(os.path.join(S, *p)))


def camel(name):
    return re.sub(r'[^A-Za-z0-9]', '', name.title().replace("'", ''))


def mapconst(m):
    return 'MT_BATOK_' + re.sub(r'(?<=[a-z])(?=[A-Z])', '_', m[len('MtBatok_'):]).upper()


def pory_text(s):
    return s.replace('"', '\\"')


# ------------------------------------------------------------------------------------------------ map data, for elevations and sight
def attrs(p):
    d = open(os.path.join(ROOT, p), 'rb').read()
    return struct.unpack('<%dH' % (len(d) // 2), d)


GEN_ATTR = attrs('data/tilesets/primary/general/metatile_attributes.bin')
CAVE_ATTR = attrs('data/tilesets/secondary/cave/metatile_attributes.bin')


def behaviour(t):
    if t < 0x200:
        return GEN_ATTR[t] & 0xFF
    return CAVE_ATTR[t - 0x200] & 0xFF if t - 0x200 < len(CAVE_ATTR) else 0


def grid(m):
    lay = next(l for l in sj('layouts.json')['layouts'] if l['name'] == m + '_Layout') if m in NEW else \
        next(l for l in json.loads(rd('data/layouts/layouts.json'))['layouts'] if l and l.get('id') == json.loads(rd('data/maps/%s/map.json' % m))['layout'])
    w, h = lay['width'], lay['height']
    d = open(os.path.join(S, m, 'map.bin'), 'rb').read()
    v = struct.unpack('<%dH' % (w * h), d)
    return w, h, [[v[y * w + x] for x in range(w)] for y in range(h)]


def elev(cells, x, y):
    e = cells[y][x] >> 12
    return e if e not in (0, 15) else 3


def sight(m, cells, x, y, blocked, warps):
    """face the longest clear run of floor (up to 4 squares) at the Trainer's own height; never across a warp"""
    H, W = len(cells), len(cells[0])
    z = cells[y][x] >> 12
    best = None
    for name, (dx, dy) in DIRS.items():
        n = 0
        a, b = x + dx, y + dy
        while n < 4 and 0 <= a < W and 0 <= b < H:
            c = cells[b][a]
            e = c >> 12
            if (c >> 10) & 3 or behaviour(c & 1023) in (0x10, 0x11, 0x12, 0x13, 0x15) or (a, b) in blocked or (a, b) in warps:
                break
            if e not in (0, 15) and z not in (0, 15) and e != z:
                break
            n += 1
            a, b = a + dx, b + dy
        if best is None or n > best[1]:
            best = (name, n)
    return best[0], max(best[1], 1)


# ------------------------------------------------------------------------------------------------ claiming slots
def claim(text, old, new, note):
    """rename a '// FREE' define, keeping its number, and drop the mark"""
    pat = re.compile(r'^(#define\s+)%s(\s+)(\S+(?:\s*\+\s*0x[0-9A-Fa-f]+\))?)(\s*)// FREE\s*$' % re.escape(old), re.M)
    hits = pat.findall(text)
    assert len(hits) == 1, (old, 'is not a single // FREE define any more: pick again')
    def rep(mo):
        pad = ' ' * max(1, len(old) + len(mo.group(2)) - len(new))
        return '%s%s%s%s%s// %s (was %s)' % (mo.group(1), new, pad, mo.group(3), mo.group(4) or ' ', note, old)
    return pat.sub(rep, text, 1)


def main():
    log = []
    flags_h, opp_h, party = rd('include/constants/flags.h'), rd('include/constants/opponents.h'), rd('src/data/trainers.party')
    for m in NEW:
        assert not os.path.exists(os.path.join(ROOT, 'data', 'maps', m)), (m, 'is already in the game')
    assert 'MtBatok_East_3F' not in rd('data/maps/map_groups.json')
    assert BLACK_BELT_FLAG not in flags_h and 'TRAINER_MERU_SUMMIT' not in opp_h

    # ---- free flags: item balls and hidden items take FREE item-ball flags (0x400 up, above FLAG_HIDDEN_ITEMS_START, so both work)
    free_item = re.findall(r'^#define\s+(FLAG_ITEM_\w+)\s+0x[0-9A-Fa-f]+\s*// FREE\s*$', flags_h, re.M)
    free_story = [n for n in re.findall(r'^#define\s+(FLAG_\w+)\s+0x[0-9A-Fa-f]+\s*// FREE\s*$', flags_h, re.M)
                  if not n.startswith(('FLAG_ITEM_', 'FLAG_HIDE_'))]
    need = sum(len(v) for v in ITEMS.values()) + sum(len(v) for v in HIDDEN.values())
    assert len(free_item) >= need and free_story, 'not enough FREE flags'
    mid = len(free_item) // 2 - need // 2
    pool = free_item[mid:mid + need]
    story = free_story[len(free_story) // 2]
    flags_h = claim(flags_h, story, BLACK_BELT_FLAG, 'Mt. Batok: Meru gave the Black Belt at the summit')
    log.append('flag %s -> %s' % (story, BLACK_BELT_FLAG))

    # ---- Trainers
    roster = sj('trainers.json')
    staged_party = open(os.path.join(S, 'trainers.party')).read()
    blocks = {mo.group(1): mo.group(0).rstrip('\n') for mo in re.finditer(r'^=== (TRAINER_\w+) ===\n.*?(?=^=== |\Z)', staged_party, re.M | re.S)}
    assert len(blocks) == len(roster) == 34
    for t in roster:
        old = t['proposed_slot']
        opp_h = claim(opp_h, old, t['define'], 'Mt. Batok %s (G19)' % t['map'].replace('MtBatok_', ''))
        pat = re.compile(r'^=== %s ===\n.*?(?=^=== |\Z)' % re.escape(old), re.M | re.S)
        assert len(pat.findall(party)) == 1, (old, 'trainers.party entry')
        party = pat.sub(lambda mo: blocks[t['define']] + '\n\n', party, 1)
        log.append('trainer %s -> %s' % (old, t['define']))
    by_map = {}
    for t in roster:
        by_map.setdefault(t['map'], []).append(t)

    # ---- per map: objects, bg events, scripts
    groups = json.loads(rd('data/maps/map_groups.json'))
    layouts = json.loads(rd('data/layouts/layouts.json'))
    existing = sj('existing_maps.json')
    flag_i = 0
    for m in OLD + NEW:
        sp = sj(m, 'spots.json')
        w, h, cells = grid(m)
        if m in NEW:
            mj = sj(m, 'map.json')
            pory_head = ['// Mt. Batok (G19, plan A): %s. Built by dev_scripts/g19_batok/plan_a (stage.py draws the map, install.py the events).'
                         % m.replace('MtBatok_', ''), 'mapscripts %s_MapScripts {}' % m, '']
            pory = '\n'.join(pory_head) + '\n'
        else:
            mj = json.loads(rd('data/maps/%s/map.json' % m))
            ch = existing[m]
            for mv in ch['move_objects']:
                o = next(o for o in mj['object_events'] if o['script'] == mv['script'])
                assert [o['x'], o['y']] == mv['was'], (m, mv)
                o['x'], o['y'] = mv['x'], mv['y']
                o['elevation'] = elev(cells, mv['x'], mv['y'])
            for k in ch['keep_objects']:
                o = next(o for o in mj['object_events'] if o['script'] == k['script'] and (o['x'], o['y']) == (k['x'], k['y']))
                assert (cells[k['y']][k['x']] >> 10) & 3 == 0, (m, k)
            for b in ch['remove_bg_events']:
                n0 = len(mj['bg_events'])
                mj['bg_events'] = [e for e in mj['bg_events'] if not (e['x'] == b['x'] and e['y'] == b['y'] and e['script'] == b['script'])]
                assert len(mj['bg_events']) == n0 - 1, (m, b)
            for wv in mj['warp_events']:
                wv['elevation'] = elev(cells, wv['x'], wv['y'])
            if 'add_warp' in ch:
                a = ch['add_warp']
                assert len(mj['warp_events']) == a['becomes_warp_id']
                mj['warp_events'].append(dict(x=a['x'], y=a['y'], elevation=elev(cells, a['x'], a['y']), dest_map=a['dest_map'],
                                              dest_warp_id=a['dest_warp_id']))
            pory = rd('data/maps/%s/scripts.pory' % m)
            for b in ch['remove_bg_events']:
                pat = re.compile(r'\nscript %s \{\n.*?\n\}\n' % re.escape(b['script']), re.S)
                assert len(pat.findall(pory)) == 1, (m, b['script'], 'script')
                pory = pat.sub('\n', pory, 1)
            assert GEN[0] not in pory, (m, 'G19 is already in its scripts')
        objs = mj['object_events']
        warps = {(wv['x'], wv['y']) for wv in mj['warp_events']}
        blocked = {(o['x'], o['y']) for o in objs} | {(p['x'], p['y']) for k in ('items', 'trainers', 'people', 'strength_boulders') for p in sp[k]}
        out = []
        # item balls
        for p, it in zip(sp['items'], ITEMS.get(m, [])):
            fl = 'FLAG_ITEM_%s_%s' % (mapconst(m), it)
            while fl in flags_h:
                fl += '_2'
            flags_h = claim(flags_h, pool[flag_i], fl, '%s item ball' % m); flag_i += 1
            objs.append(dict(graphics_id='OBJ_EVENT_GFX_ITEM_BALL', x=p['x'], y=p['y'], elevation=elev(cells, p['x'], p['y']),
                             movement_type='MOVEMENT_TYPE_NONE', movement_range_x=0, movement_range_y=0, trainer_type='TRAINER_TYPE_NONE',
                             trainer_sight_or_berry_tree_id='ITEM_' + it, script='Common_EventScript_FindItem', flag=fl))
        assert len(sp['items']) == len(ITEMS.get(m, [])), (m, 'items', len(sp['items']))
        for p, it in zip(sp['hidden_items'], HIDDEN.get(m, [])):
            fl = 'FLAG_HIDDEN_ITEM_%s_%s' % (mapconst(m), it)
            flags_h = claim(flags_h, pool[flag_i], fl, '%s hidden item' % m); flag_i += 1
            mj['bg_events'].append(dict(type='hidden_item', x=p['x'], y=p['y'], elevation=elev(cells, p['x'], p['y']), item='ITEM_' + it, flag=fl))
        assert len(sp['hidden_items']) == len(HIDDEN.get(m, [])), (m, 'hidden')
        # Strength boulders
        for p in sp['strength_boulders']:
            objs.append(dict(graphics_id='OBJ_EVENT_GFX_PUSHABLE_BOULDER', x=p['x'], y=p['y'], elevation=elev(cells, p['x'], p['y']),
                             movement_type='MOVEMENT_TYPE_LOOK_AROUND', movement_range_x=0, movement_range_y=0, trainer_type='TRAINER_TYPE_NONE',
                             trainer_sight_or_berry_tree_id='0', script='EventScript_StrengthBoulder', flag='0'))
        # Trainers
        tr = {(t['x'], t['y']): t for t in by_map.get(m, [])}
        assert set(tr) == {(p['x'], p['y']) for p in sp['trainers']}, (m, 'trainer squares')
        for (x, y), t in sorted(tr.items(), key=lambda kv: (kv[0][1], kv[0][0])):
            lab = '%s_EventScript_%s' % (m, camel(t['name']))
            if t['define'] == 'TRAINER_MERU_SUMMIT':
                objs.append(dict(graphics_id=t['graphics_id'], x=x, y=y, elevation=elev(cells, x, y), movement_type='MOVEMENT_TYPE_FACE_DOWN',
                                 movement_range_x=0, movement_range_y=0, trainer_type='TRAINER_TYPE_NONE', trainer_sight_or_berry_tree_id='0',
                                 script='MtBatok_Summit_EventScript_Meru', flag='0'))
                meru = open(os.path.join(S, 'MtBatok_Summit', 'meru.pory')).read()
                meru = meru.split('\n', 2)[2] if meru.startswith('// G19 sketch') else meru
                meru = meru.replace('FLAG_RECEIVED_BLACK_BELT_BATOK', BLACK_BELT_FLAG)
                out.append('// Meru trains at the summit (the owner\'s pick): a one-off sparring battle, a Black Belt once, then talk of Faber\'s pools.\n'
                           '// The lines and the gift were suggestions; change them here.\n' + meru.rstrip('\n'))
                continue
            face, n = sight(m, cells, x, y, blocked - {(x, y)}, warps)
            objs.append(dict(graphics_id=t['graphics_id'], x=x, y=y, elevation=elev(cells, x, y), movement_type='MOVEMENT_TYPE_FACE_' + face.upper(),
                             movement_range_x=0, movement_range_y=0, trainer_type='TRAINER_TYPE_NORMAL', trainer_sight_or_berry_tree_id=str(n),
                             script=lab, flag='0'))
            tx = '%s_Text_%s' % (m, camel(t['name']))
            out.append('script %s {\n    trainerbattle_single(%s, %sIntro, %sDefeat)\n    msgbox(format("%s"), MSGBOX_AUTOCLOSE)\n    end\n}\n\n'
                       'text %sIntro {\n    format("%s")\n}\n\ntext %sDefeat {\n    format("%s")\n}'
                       % (lab, t['define'], tx, tx, pory_text(t['after']), tx, pory_text(t['intro']), tx, pory_text(t['defeat'])))
            log.append('%s %s at (%d, %d) facing %s, sight %d' % (m, t['define'], x, y, face, n))
        # people
        for p in sp['people']:
            key = (m, p['x'], p['y'])
            if m in OLD:
                continue                                      # the caves' own people, moved above
            lab = '%s_EventScript_Hiker' % m
            objs.append(dict(graphics_id='OBJ_EVENT_GFX_HIKER', x=p['x'], y=p['y'], elevation=elev(cells, p['x'], p['y']),
                             movement_type='MOVEMENT_TYPE_LOOK_AROUND', movement_range_x=0, movement_range_y=0, trainer_type='TRAINER_TYPE_NONE',
                             trainer_sight_or_berry_tree_id='0', script=lab, flag='0'))
            out.append('script %s {\n    msgbox(format("%s"), MSGBOX_NPC)\n}' % (lab, pory_text(PEOPLE[key])))
        if m == WHITE_ROCK[0]:
            x, y = WHITE_ROCK[1:3]
            assert (cells[y][x] & 1023) == 0x39E, 'the White Rock is not at its square'
            mj['bg_events'].append(dict(type='sign', x=x, y=y, elevation=0, player_facing_dir='BG_EVENT_PLAYER_FACING_ANY',
                                        script='MtBatok_UpperFace_EventScript_WhiteRock'))
            out.append('// The White Rock (G19). G17 puts its Wish Tag scene here.\nscript MtBatok_UpperFace_EventScript_WhiteRock {\n'
                       '    msgbox(format("%s"), MSGBOX_SIGN)\n}' % pory_text(WHITE_ROCK[3]))
        pory = pory.rstrip('\n') + '\n\n' + GEN[0] + '\n\n' + '\n\n'.join(out) + '\n' + GEN[1] + '\n'
        # files
        lay_dir = 'data/layouts/%s' % m
        if WRITE:
            os.makedirs(os.path.join(ROOT, lay_dir), exist_ok=True)
            shutil.copyfile(os.path.join(S, m, 'map.bin'), os.path.join(ROOT, lay_dir, 'map.bin'))
            if m in NEW:
                shutil.copyfile(os.path.join(S, m, 'border.bin'), os.path.join(ROOT, lay_dir, 'border.bin'))
        wr('data/maps/%s/map.json' % m, jdump(mj))
        wr('data/maps/%s/scripts.pory' % m, pory)
    assert flag_i == need

    # ---- layouts, map group
    for l in sj('layouts.json')['layouts']:
        assert all(x is None or x.get('id') != l['id'] for x in layouts['layouts']), l['id']
        layouts['layouts'].append(l)
    g = sj('map_groups.json')
    groups['group_order'].append(g['group_order_append'])
    groups.update(g['groups'])
    wr('data/layouts/layouts.json', jdump(layouts))
    wr('data/maps/map_groups.json', jdump(groups))

    # ---- the White Rock in gTileset_Cave
    from PIL import Image
    meta = sj('white_rock', 'metatile.json')
    T = 'data/tilesets/secondary/cave/'
    tiles = Image.open(os.path.join(ROOT, T, 'tiles.png'))
    n_tiles = tiles.width // 8 * (tiles.height // 8)
    assert os.path.getsize(os.path.join(ROOT, T, 'metatiles.bin')) // 16 == int(meta['metatile'], 16) - 0x200, 'metatile 0x39E is taken'
    mt = struct.unpack('<%dH' % (os.path.getsize(os.path.join(ROOT, T, 'metatiles.bin')) // 2), open(os.path.join(ROOT, T, 'metatiles.bin'), 'rb').read())
    assert not any(v >> 12 == meta['palette'] for v in mt), 'palette 12 is in use'
    rock = Image.open(os.path.join(S, 'white_rock', 'tiles.png'))
    assert rock.mode == 'P' and rock.size == (16, 16)
    new = Image.new('P', (tiles.width, tiles.height + 8), 0)
    new.putpalette(tiles.getpalette())
    new.paste(tiles, (0, 0))
    ids = []
    for i, (cx, cy) in enumerate(((0, 0), (8, 0), (0, 8), (8, 8))):
        new.paste(rock.crop((cx, cy, cx + 8, cy + 8)), (i * 8, tiles.height))
        ids.append(0x200 + n_tiles + i)
    assert n_tiles + 4 <= 512, 'gTileset_Cave is out of tiles'
    entry = [int(v, 16) for v in meta['bottom_layer']] + [(meta['palette'] << 12) | t for t in ids]
    if WRITE:
        new.save(os.path.join(ROOT, T, 'tiles.png'))
        with open(os.path.join(ROOT, T, 'metatiles.bin'), 'ab') as fh:
            fh.write(struct.pack('<8H', *entry))
        with open(os.path.join(ROOT, T, 'metatile_attributes.bin'), 'ab') as fh:
            fh.write(struct.pack('<H', int(meta['attributes'].split()[0], 16)))
        shutil.copyfile(os.path.join(S, 'white_rock', '12.pal'), os.path.join(ROOT, T, 'palettes', '12.pal'))
    log.append('White Rock: tiles %s, metatile %s %s' % ([hex(t) for t in ids], meta['metatile'], [hex(v) for v in entry]))

    # ---- wild tables
    wj = json.loads(rd('src/data/wild_encounters.json'))
    enc = wj['wild_encounter_groups'][0]['encounters']
    labels = [e['base_label'] for e in enc]
    last = max(i for i, l in enumerate(labels) if l.startswith('gMtBatok_'))
    for e in sj('wild_encounters.json'):
        if e['base_label'] in labels:
            enc[labels.index(e['base_label'])] = e
        else:
            last += 1
            enc.insert(last, e)
            labels.insert(last, e['base_label'])
    wr('src/data/wild_encounters.json', jdump(wj))

    # ---- the new maps' scripts go into data/event_scripts.s, after Batok's own
    ev = rd('data/event_scripts.s')
    anchor = '\t.include "data/maps/MtBatok_East_1F/scripts.inc"\n'
    assert ev.count(anchor) == 1
    ev = ev.replace(anchor, anchor + ''.join('\t.include "data/maps/%s/scripts.inc"\n' % m for m in NEW))
    wr('data/event_scripts.s', ev)

    wr('include/constants/flags.h', flags_h)
    wr('include/constants/opponents.h', opp_h)
    wr('src/data/trainers.party', party)
    print('\n'.join(log))
    print('%s: %d maps, %d Trainers, %d flags' % ('written' if WRITE else 'dry run, nothing written', len(OLD + NEW), len(roster), need + 1))


if __name__ == '__main__':
    main()
