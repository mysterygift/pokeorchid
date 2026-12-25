"""The mockup sheets: each route as it is and as proposed, at 3x on the game's own squares, with the player for scale.

usage: .venv/bin/python -B dev_scripts/sevii_sea_routes/compose.py [A B C D]
writes dev_scripts/sevii_sea_routes/mockups/route_<k>.png (3x) and overview.png (1x, all four)
"""
import json, os, sys
from routes import *                                                 # noqa: F403
import supplied

K = 3
MOCK = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'mockups')
MISC = os.path.join(ROOT, 'graphics', 'object_events', 'pics')
NEW = (255, 196, 64)


def sprite(path, frame, w):
    s = Image.open(path); s = s.crop((frame * w, 0, frame * w + w, s.height)); a = s.convert('RGBA')
    z = Image.new('L', s.size); z.putdata([255 if v else 0 for v in s.get_flattened_data()]); a.putalpha(z); return a


def put(im, a, x, y):
    """a sprite with its feet on square x, y (1x)"""
    im.alpha_composite(a, (x * 16 + 8 - a.width // 2, y * 16 + 16 - a.height))


def people(im, r, mark=True, g=None):
    d = ImageDraw.Draw(im); g = g or r.g
    for name, x, y, frame, note in r.people:
        if name == 'ITEM': a = sprite(os.path.join(MISC, 'misc', 'ball_poke.png'), 0, 16)
        else:
            a = sprite(os.path.join(MISC, 'people', name + '.png'), frame, 16)
            if name.startswith('swimmer') and surf(g[y][x]): a = sprite(os.path.join(MISC, 'people', name + '_water.png'), 0, 16)
        put(im, a, x, y)
        if mark and note == 'new': d.rectangle((x * 16 - 1, y * 16 - 17, x * 16 + 16, y * 16 + 16), outline=NEW + (255,), width=1)
    for x, y, how in getattr(r, 'player', []):
        if how == 'surf':
            put(im, sprite(os.path.join(ROOT, 'graphics', 'field_effects', 'pics', 'surf_blob.png'), 0, 32), x, y + 0)
            im.alpha_composite(sprite(os.path.join(MISC, 'people', 'brendan', 'surfing.png'), 0, 32), (x * 16 - 8, y * 16 - 20))
        else: put(im, sprite(os.path.join(MISC, 'people', 'brendan', 'walking.png'), 0, 16), x, y)


def old_people(name):
    r = Route(1, 1)
    for o in s7(name)[2]:
        g = o['graphics_id'].replace('OBJ_EVENT_GFX_', '').lower()
        r.who('ITEM' if g == 'item_ball' else g, o['x'], o['y'])
    return r


def render(g, r=None, mark=True):
    im = draw(g, T).convert('RGBA')
    for n, x, y in getattr(r, 'arts', []):
        a = supplied.remap(n)[0]; t = (y + 1) * 16 - a.height; im.alpha_composite(a, (x * 16, t))
        if mark: ImageDraw.Draw(im).rectangle((x * 16, t, x * 16 + a.width - 1, t + a.height - 1), outline=(120, 220, 255, 255))
    if r and mark:
        d = ImageDraw.Draw(im)
        for x, y in r.deep:
            for (i, j), (a, b, c, e) in (((0, -1), (0, 0, 15, 0)), ((0, 1), (0, 15, 15, 15)), ((-1, 0), (0, 0, 0, 15)), ((1, 0), (15, 0, 15, 15))):
                if (x + i, y + j) not in r.deep: d.line((x * 16 + a, y * 16 + b, x * 16 + c, y * 16 + e), fill=(140, 255, 200, 255), width=2)
    if r: people(im, r, mark, g)
    return im.resize((im.width * K, im.height * K), Image.NEAREST)


def pins(im, r):
    d = ImageDraw.Draw(im)
    for n, x, y in r.pins: pin(d, x * 16 * K + 24, y * 16 * K + 24, n, GOLD, 26)


def pockets(r, seen):
    """what can't be reached by swimming or walking from the joins, sorted into kinds"""
    lost = {(x, y) for y in range(r.h) for x in range(r.w) if r.open(x, y) and (x, y) not in seen}
    out = []
    while lost:
        s = lost.pop(); comp = {s}; q = [s]
        while q:
            x, y = q.pop()
            for c in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
                if c in lost: lost.discard(c); comp.add(c); q.append(c)
        lagoon = any(r.g[y][x] in SHALLOW_IN_SEA or r.g[y][x] in SAND_IN_SHALLOW or r.g[y][x] in (0x14E, 0x14F) for x, y in comp) and len(comp) > 20
        side = any(x in (0, r.w - 1) or y in (0, r.h - 1) for x, y in comp)
        out.append(('lagoon' if lagoon else 'edge' if side else 'nook', comp))
    return out


# what each route offers to the Pokémon tables; rates are the game's slot rates
LAND = (20, 20, 10, 10, 10, 10, 5, 5, 4, 4, 1, 1); WATER5 = (60, 30, 5, 4, 1)
ENC = {        # Kanto and Johto only (national dex 1 to 251), as the owner asked
    'A': dict(where='Driftwood Key and Gull Isle', lv='55 to 59',
              land=('Fearow', 'Persian', 'Tangela', 'Exeggcute', 'Pidgeot', 'Dodrio', 'Exeggutor', 'Farfetch\'d', 'Chansey', 'Kangaskhan', 'Tauros', 'Snorlax'),
              surf=('Tentacruel', 'Mantine', 'Dewgong', 'Lapras', 'Starmie'), fish='as today'),
    'B': dict(where='Kin Isle and the shelf under Two Island\'s cliffs', lv='56 to 60',
              land=('Nidorino', 'Nidorina', 'Pidgeot', 'Marowak', 'Sandslash', 'Dodrio', 'Rhyhorn', 'Primeape', 'Nidoking', 'Nidoqueen', 'Rhydon', 'Skarmory'),
              surf=('Tentacruel', 'Golduck', 'Seaking', 'Quagsire', 'Lapras'), fish='route A\'s table (B has none today)'),
    'C': dict(where='Hoppip Isle and Four Island\'s shelf', lv='55 to 59',
              land=('Skiploom', 'Gloom', 'Sunflora', 'Jumpluff', 'Butterfree', 'Venomoth', 'Ledian', 'Ariados', 'Bellossom', 'Vileplume', 'Yanma', 'Parasect'),
              surf=('Tentacruel', 'Skiploom', 'Golduck', 'Azumarill', 'Politoed'), fish='as today'),
    'C2': dict(where='the Twin Isles', lv='57 to 61',
              land=('Weepinbell', 'Ledian', 'Girafarig', 'Stantler', 'Venomoth', 'Fearow', 'Victreebel', 'Ariados', 'Scyther', 'Pinsir', 'Heracross', 'Snorlax'),
              surf=('Tentacruel', 'Golduck', 'Azumarill', 'Quagsire', 'Lapras'), fish='C\'s table'),
    'D2': dict(where='Tern Isle', lv='60 to 64',
              land=('Fearow', 'Xatu', 'Pidgeot', 'Gligar', 'Dodrio', 'Skarmory', 'Tauros', 'Miltank', 'Kangaskhan', 'Ursaring', 'Aerodactyl', 'Snorlax'),
              surf=('Tentacruel', 'Lanturn', 'Dewgong', 'Mantine', 'Lapras'), fish='D\'s table'),
    'D': dict(where='Raven Isle', lv='60 to 64',
              land=('Murkrow', 'Noctowl', 'Misdreavus', 'Houndour', 'Sneasel', 'Golbat', 'Haunter', 'Persian', 'Houndoom', 'Hypno', 'Crobat', 'Gengar'),
              surf=('Tentacruel', 'Lanturn', 'Mantine', 'Dewgong', 'Kingdra'), fish='as today'),
}
UNDER = {      # the new sea floors: Kanto and Johto only, and (as the owner asked) no species on two routes' dive tables, so diving
    # under each route finds something different. A to D's tables are the Sevii coordinator's (dev 7dd17be1ef); the first three are commoner
    'C2': ('Kingler', 'Seaking', 'Slowking', 'Kabutops', 'Dragonair'), 'D2': ('Poliwrath', 'Slowbro', 'Azumarill', 'Gyarados', 'Lapras'),
}


def today_tables(k):
    d = json.load(open(os.path.join(ROOT, 'src', 'data', 'wild_encounters.json'))); out = {}
    for grp in d['wild_encounter_groups']:
        for e in grp['encounters']:
            if e.get('map') == 'MAP_SEVII_SEA_ROUTE_' + k:
                for t in ('land_mons', 'water_mons', 'fishing_mons'):
                    if t in e: out[t] = [m['species'].replace('SPECIES_', '').title() for m in e[t]['mons']]
            if e.get('map') == 'MAP_UNDERWATER_SEVII_SEA_ROUTE_' + k:
                out['under'] = [m['species'].replace('SPECIES_', '').title() for m in e['water_mons']['mons']]
    return out


NOTES = {
    'A': ['Driftwood Key. Under S7\'s water, through a gap in its southern reefs: grass on cliffs, a beach facing north, a small wood and tall grass.',
          'The tide flats. Shallows wide enough to wade for twenty squares, sand and rock standing in them, two channels you have to swim.',
          'Gull Isle. Land on the west beach, walk the tall grass between two woods, take the steps down to the east beach. Or swim round by the north.',
          'The reef garden. Small rock islets and spires in a loose ring.',
          'The shallows by Two Island: a long sandbar to land on, and an islet with one tree.'],
    'B': ['The channel under the cliffs. Two Island\'s rock runs on east, then a grass shelf with steps down to a beach. Shallows along the foot.',
          'Kin Isle. A big island of grass on cliffs: three woods, tall grass between them, two beaches on the channel and steps down to the south.',
          'The turn south. Rock islets and spires to swim between.',
          'The flats before the port: a wide shallow with a sandbar and a rock in it. Three Isle Port now joins at the bottom of the east edge.'],
    'C': ['The long sand spit. A curve of sand with wide shallows round it, to walk most of the way east. Past Four Island the top is a coast of its own, a shelf with two woods and a beach to land on.',
          'Hoppip Isle. A meadow on cliffs, tall grass round two small woods, a beach on the north and the east, steps down to the south.',
          'The long reach south. Open water, small islets and a curve of reefs.',
          'The flats. Braided shallows to walk, channels between to swim, then the way on to C\'s second map, low on the east edge.'],
    'C2': ['The wades. Braided shallows with sandbars and rock standing in them, two channels to swim.',
           'The Twin Isles. Two islets on cliffs a channel apart: land on a beach, cross the grass and the wood, swim the channel.',
           'The kelp reach. Open water with reefs round two dark patches. Dive: a cave runs between them, with an item at its end.',
           'Five\'s rocks. Rock islets and spires, then a sandbar in shallows under Five Island\'s cliffs.',
           'Gannet Rocks. A ring of rock islets round shallows with a sandbar, and a reef line to swim round.'],
    'D2': ['Seven\'s lee. Shallows with a sandbar off Seven Island, a rock in them.',
           'Tern Isle. Grass on cliffs, a wood along the north, tall grass, beaches west and south.',
           'The sound. Three reef lines to swim round, two dark patches with caves under them.',
           'The driftwood flats. Wide shallows before D\'s map, a sandbar, an islet with one tree.',
           'The skerries. Rock in shallows south of Tern Isle, small islets and spires.'],
    'D': ['Rookery Rocks. Dark rock islets and spires, first thing after D\'s first map.',
          'Raven Isle. A dark wood on a high islet, one way through it, tall grass in the clearing, steps down to the east beach.',
          'The slack water. Shallows strung along the south, a sandbar and rock standing in them.',
          'The narrows. Two reef lines leave one gap to swim, then S7\'s water and Soval Trench, untouched, with Whirl Sea to the north.'],
}
JOINS = {
    'A': 'Joins: Kindle Road on the west, rows 0 to 16, and Two Island on the east, rows 0 to 16. Neither offset changes. The sea floor keeps S7\'s map at the same place, rock all round it.',
    'B': 'Joins: Two Island on top, x 0 to 45, as today. Three Isle Port on the east, rows 44 to 63 (offset 2 becomes 44). The sea floor keeps S7\'s map at the same place, rock all round it.',
    'C': 'Joins: Four Island on top, x 0 to 37, as today. C\'s second map on the east, rows 44 to 65 (offset 0). The sea floor keeps S7\'s map at the same place, rock all round it.',
    'C2': 'Joins: C on the west, rows 44 to 65 (offset 0). Five Island on the east, rows 20 to 37 (Five\'s join moves from C to here, offset 20; Five\'s own becomes -20). A new map, with a sea floor of its own.',
    'D2': 'Joins: Seven Island on the west, as D has it today (offset -6; Seven\'s join moves from D to here). D on the east, rows 10 to 43 (offset 0). A new map, with a sea floor of its own.',
    'D': 'Joins: D\'s first map on the west, rows 10 to 43 (offset 0). S7\'s map moves 80 squares east, so Six Island keeps its offset and Whirl Sea\'s goes from 0 to 80. The sea floor, Soval Trench and its cave mouth move the same 80 squares.',
}


def sheet(k):
    name, m, f = ROUTES[k]; r, west, east = build(k)
    a = [c for c in west if r.open(*c)]; b = [c for c in east if r.open(*c)]; seen = r.reach(a); ok = any(c in seen for c in b)
    kinds = pockets(r, seen); walk = len(r.walkable() & seen)
    fg, ff = floor(k, r); fok = check_floor(k, r, fg, ff)
    exists = k in 'ABCD'
    now = render(s7_grid(m), old_people(m), False) if exists else None
    new = render(r.g, r); pins(new, r)
    und = draw(fg, Tiles('underwater')).convert('RGBA')
    dd = ImageDraw.Draw(und)
    for x, y in getattr(r, 'floor_items', []): put(und, sprite(os.path.join(MISC, 'misc', 'ball_poke.png'), 0, 16), x, y); dd.rectangle((x * 16 - 1, y * 16 - 1, x * 16 + 16, y * 16 + 16), outline=NEW + (255,))
    und = und.resize((und.width * 2, und.height * 2), Image.NEAREST)
    W = max(new.width, now.width if now else 0) + 120; f1, f2, f3 = font(64, True), font(38), font(34)
    tab = today_tables(k) if exists else {}; e = ENC[k]
    o = Image.new('RGB', (W, 600 + (now.height if now else 0) + new.height + und.height + 1600), BG); d = ImageDraw.Draw(o)
    nt = sum(1 for p in r.people if p[4] == 'new' and p[0] != 'ITEM'); ni = sum(1 for p in r.people if p[4] == 'new' and p[0] == 'ITEM') + len(getattr(r, 'floor_items', []))
    d.text((60, 40), f'Sea route {k}: {name}', font=f1, fill=INK)
    if exists:
        ow, oh = len(s7_grid(m)[0]), len(s7_grid(m))
        d.text((60, 130), f'Today {ow} by {oh}. Proposed {r.w} by {r.h}. {nt} new Trainers, {ni} new items. Rock borders step in and out.', font=f2, fill=SOFT)
        y = 220; d.text((60, y), 'Today', font=font(44, True), fill=GOLD); y += 64; o.paste(now.convert('RGB'), (60, y)); y += now.height + 50
    else:
        d.text((60, 130), f'A new map, {r.w} by {r.h}. {nt} new Trainers, {ni} new items. Rock borders step in and out.', font=f2, fill=SOFT); y = 220
    d.text((60, y), 'Proposed. Gold: new Trainers and items. Blue boxes: pieces from the owner\'s sheets, at half size. Green outlines: dark water to dive in.', font=font(44, True), fill=GOLD); y += 64
    o.paste(new.convert('RGB'), (60, y)); y += new.height + 50
    d.text((60, y), f'The sea floor underneath, 2x: S7\'s kept where its water went, and a cave under every new dark patch. Gold: an item on the floor.', font=font(44, True), fill=GOLD); y += 64
    o.paste(und.convert('RGB'), (60, y)); y += und.height + 50
    col = (W - 180) // 2
    y1 = notes(d, 60, y, col, [(i + 1, '', t) for i, t in enumerate(NOTES[k])], 34)
    y1 = paragraph(d, 60, y1 + 10, JOINS[k], f3, col, SOFT, 1.3)
    lag = sum(1 for t, _ in kinds if t == 'lagoon'); edge = sum(len(c) for t, c in kinds if t == 'edge'); nook = sum(len(c) for t, c in kinds if t == 'nook')
    chk = (f'Checked on the mockup: {"you can get across, surfing and walking" if ok else "NO WAY ACROSS"}. {walk} squares to walk on. '
           f'Out of reach from the sea: {lag} lagoon{"s" if lag != 1 else ""} you dive into, {edge} squares of water behind the rock borders, {nook} squares in nooks. '
           f'Sea floor: {"every dark patch has floor under it, and you only come up under dark water" if fok else "A PROBLEM"}.')
    y1 = paragraph(d, 60, y1 + 10, chk, f3, col, SOFT, 1.3)
    x2 = 60 + col + 60; y2 = y
    d.text((x2, y2), 'Wild Pokémon (Kanto and Johto only)', font=font(44, True), fill=GOLD); y2 += 64
    rows = ([('Today, surfing', ', '.join(tab.get('water_mons', ['none']))), ('Today, fishing', ', '.join(tab.get('fishing_mons', ['none'])))] if exists else []) + [
            (f'Proposed, tall grass on {e["where"]} (new), Lv. {e["lv"]}', ', '.join(f'{s} {p}%' for s, p in zip(e['land'], LAND))),
            ('Proposed, surfing', ', '.join(f'{s} {p}%' for s, p in zip(e['surf'], WATER5))), ('Proposed, fishing', e['fish']),
            ('Under the sea', ', '.join(f'{s} {p}%' for s, p in zip(UNDER[k], WATER5)) + ' (new table)' if k in UNDER else ', '.join(tab.get('under', [])) + ' (S7\'s, kept)'),
            ('The shallows', 'No Pokémon of their own: in Gen 3 wading never starts a battle. You can fish from them.')]
    for h, t in rows:
        d.text((x2, y2), h, font=font(34, True), fill=INK); y2 = paragraph(d, x2, y2 + 46, t, f3, col, SOFT, 1.3) + 22
    o = o.crop((0, 0, W, max(y1, y2) + 60)); o.save(os.path.join(MOCK, f'route_{k.lower()}.png')); print(k, o.size, 'through' if ok else 'BLOCKED', 'floor ok' if fok else 'FLOOR', [(t, len(c)) for t, c in kinds])
    return r, ok


ORDER = ('A', 'B', 'C', 'C2', 'D2', 'D')


def overview(done):
    """all six at 1x, today beside proposed, the second maps of C and D beside their first"""
    W = 40 + 160 * 16 + 60 + 160 * 16 + 40; o = Image.new('RGB', (W, 4600), BG); d = ImageDraw.Draw(o)
    d.text((40, 30), 'The Sevii sea routes, lengthened: today (left) and proposed (right), 1x. C and D each get a second map.', font=font(40, True), fill=INK); y = 110
    for k, k2 in (('A', None), ('B', None), ('C', 'C2'), ('D2', 'D')):
        name, m, f = ROUTES[k]; r = done[k]
        if k2:
            r2 = done[k2]; first, second = (r, r2) if k == 'C' else (r, r2)
            old_m = ROUTES['C' if k == 'C' else 'D'][1]; a = draw(s7_grid(old_m), T).convert('RGB')
            b1, b2 = draw(first.g, T).convert('RGB'), draw(second.g, T).convert('RGB')
            title = 'C. Four Island to Five Island' if k == 'C' else 'D. Seven Island to Six Island'
            d.text((40, y), f'{title}: {a.width // 16} by {a.height // 16} becomes two maps, {first.w} by {first.h} and {second.w} by {second.h}', font=font(28, True), fill=GOLD); y += 44
            o.paste(a, (40, y)); x = 40 + a.width + 60; o.paste(b1, (x, y))
            if k == 'C': o.paste(b2, (x + b1.width + 4, y + 0))
            else: o.paste(b2, (x + b1.width + 4, y))
            y += max(a.height, b1.height, b2.height) + 66
        else:
            a = draw(s7_grid(m), T).convert('RGB'); b = draw(r.g, T).convert('RGB')
            d.text((40, y), f'{k}. {name}: {a.width // 16} by {a.height // 16} becomes {r.w} by {r.h}', font=font(28, True), fill=GOLD); y += 44
            o.paste(a, (40, y)); o.paste(b, (40 + a.width + 60, y)); y += max(a.height, b.height) + 66
    o = o.crop((0, 0, max(40 + 640 + 60 + 1600 + 4 + 1600 + 40, W), y)); o.save(os.path.join(MOCK, 'overview.png')); print('overview', o.size)


if __name__ == '__main__':
    os.makedirs(MOCK, exist_ok=True); done = {}
    for k in sys.argv[1:] or ORDER: done[k] = sheet(k)[0]
    if len(done) == 6: overview(done)
