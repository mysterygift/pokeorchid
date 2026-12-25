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
    r = Route(1, 1); d = json.load(open(os.path.join(ROOT, 'data', 'maps', name, 'map.json')))
    for o in d['object_events']:
        g = o['graphics_id'].replace('OBJ_EVENT_GFX_', '').lower()
        r.who('ITEM' if g == 'item_ball' else g, o['x'], o['y'])
    return r


def render(g, r=None, mark=True):
    im = draw(g, T).convert('RGBA')
    for n, x, y in getattr(r, 'arts', []):
        a = supplied.remap(n)[0]; im.alpha_composite(a, (x * 16, y * 16))
        if mark: ImageDraw.Draw(im).rectangle((x * 16, y * 16, x * 16 + a.width - 1, y * 16 + a.height - 1), outline=(120, 220, 255, 255))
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
ENC = {
    'A': dict(where='Driftwood Key and Gull Isle', lv='55 to 59',
              land=('Fearow', 'Persian', 'Tangela', 'Exeggcute', 'Pelipper', 'Dodrio', 'Exeggutor', 'Farfetch\'d', 'Chansey', 'Kangaskhan', 'Tauros', 'Tangrowth'),
              surf=('Tentacruel', 'Pelipper', 'Mantine', 'Lapras', 'Dewgong'), fish='as today'),
    'B': dict(where='Kin Isle and the shelf under Two Island\'s cliffs', lv='56 to 60',
              land=('Nidorino', 'Nidorina', 'Pidgeot', 'Marowak', 'Sandslash', 'Dodrio', 'Rhyhorn', 'Primeape', 'Nidoking', 'Nidoqueen', 'Rhydon', 'Skarmory'),
              surf=('Tentacruel', 'Pelipper', 'Golduck', 'Seaking', 'Lapras'), fish='route A\'s table (B has none today)'),
    'C': dict(where='Hoppip Isle and Four Island\'s shelf', lv='55 to 59',
              land=('Skiploom', 'Gloom', 'Sunflora', 'Jumpluff', 'Butterfree', 'Venomoth', 'Ledian', 'Ariados', 'Bellossom', 'Vileplume', 'Beautifly', 'Dustox'),
              surf=('Tentacruel', 'Skiploom', 'Golduck', 'Azumarill', 'Politoed'), fish='as today'),
    'D': dict(where='Raven Isle', lv='60 to 64',
              land=('Murkrow', 'Noctowl', 'Misdreavus', 'Houndour', 'Sneasel', 'Persian', 'Honchkrow', 'Mismagius', 'Houndoom', 'Absol', 'Weavile', 'Gengar'),
              surf=('Tentacruel', 'Lanturn', 'Mantine', 'Sharpedo', 'Dewgong'), fish='as today'),
}


def today_tables(k):
    d = json.load(open(os.path.join(ROOT, 'src', 'data', 'wild_encounters.json'))); out = {}
    for grp in d['wild_encounter_groups']:
        for e in grp['encounters']:
            if e.get('map') == 'MAP_SEVII_SEA_ROUTE_' + k:
                for t in ('land_mons', 'water_mons', 'fishing_mons'):
                    if t in e: out[t] = [m['species'].replace('SPECIES_', '').title() for m in e[t]['mons']]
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
          'The flats off Five Island. Braided shallows to walk, channels between to swim. Five Island now joins at the east edge, low down.'],
    'D': ['Rookery Rocks. Dark rock islets and spires off Seven Island.',
          'Raven Isle. A dark wood on a high islet, one way through it, tall grass in the clearing, steps down to the east beach.',
          'The slack water. Shallows strung along the south, a sandbar and rock standing in them.',
          'The narrows. Two reef lines leave one gap to swim, then S7\'s water and Soval Trench, untouched, with Whirl Sea to the north.'],
}
JOINS = {
    'A': 'Joins: Kindle Road on the west, rows 0 to 16, and Two Island on the east, rows 0 to 16. Neither offset changes. The sea floor keeps S7\'s map at the same place, rock all round it.',
    'B': 'Joins: Two Island on top, x 0 to 45, as today. Three Isle Port on the east, rows 44 to 63 (offset 2 becomes 44). The sea floor keeps S7\'s map at the same place, rock all round it.',
    'C': 'Joins: Four Island on top, x 0 to 37, as today. Five Island on the east, rows 52 to 71 (offset 6 becomes 52). The sea floor keeps S7\'s map at the same place, rock all round it.',
    'D': 'Joins: Seven Island on the west as today. S7\'s map moves 80 squares east, so Six Island keeps its offset and Whirl Sea\'s goes from 0 to 80. The sea floor, Soval Trench and its cave mouth move the same 80 squares.',
}


def sheet(k):
    name, m, f = ROUTES[k]; r, west, east = f(); r.finish()
    a = [c for c in west if r.open(*c)]; b = [c for c in east if r.open(*c)]; seen = r.reach(a); ok = any(c in seen for c in b)
    kinds = pockets(r, seen); walk = len(r.walkable() & seen)
    now = render(grid(m), old_people(m), False); new = render(r.g, r); pins(new, r)
    W = max(new.width, now.width) + 120; f1, f2, f3 = font(64, True), font(38), font(34)
    tab = today_tables(k); e = ENC[k]
    o = Image.new('RGB', (W, 400 + now.height + new.height + 1500), BG); d = ImageDraw.Draw(o)
    ow, oh = len(grid(m)[0]), len(grid(m))
    d.text((60, 40), f'Sea route {k}: {name}', font=f1, fill=INK)
    d.text((60, 130), f'Today {ow} by {oh}. Proposed {r.w} by {r.h}: about {r.w * r.h // (ow * oh)} times the water. Every square is one the game already has; no new tiles.', font=f2, fill=SOFT)
    y = 220; d.text((60, y), 'Today', font=font(44, True), fill=GOLD); y += 64; o.paste(now.convert('RGB'), (60, y)); y += now.height + 50
    d.text((60, y), f'Proposed, {r.w} by {r.h}. S7\'s map is kept whole, top left' + (' (east end)' if k == 'D' else '') + '. Ringed in gold: new Trainers and items. Boxed in blue: pieces from the owner\'s sheets.', font=font(44, True), fill=GOLD); y += 64
    o.paste(new.convert('RGB'), (60, y)); y += new.height + 50
    col = (W - 180) // 2
    y1 = notes(d, 60, y, col, [(i + 1, '', t) for i, t in enumerate(NOTES[k])], 34)
    y1 = paragraph(d, 60, y1 + 10, JOINS[k], f3, col, SOFT, 1.3)
    lag = sum(1 for t, _ in kinds if t == 'lagoon'); edge = sum(len(c) for t, c in kinds if t == 'edge'); nook = sum(len(c) for t, c in kinds if t == 'nook')
    chk = (f'Checked on the mockup: {"you can get across, surfing and walking" if ok else "NO WAY ACROSS"}. {walk} squares to walk on. '
           f'Out of reach from the sea: {lag} lagoon you dive into (S7\'s, kept), {edge} squares of water outside the closed sides, {nook} squares in nooks to tidy before it\'s built.')
    y1 = paragraph(d, 60, y1 + 10, chk, f3, col, SOFT, 1.3)
    x2 = 60 + col + 60; y2 = y
    d.text((x2, y2), 'Wild Pokémon', font=font(44, True), fill=GOLD); y2 += 64
    rows = [('Today, surfing', ', '.join(tab.get('water_mons', ['none']))), ('Today, fishing', ', '.join(tab.get('fishing_mons', ['none']))),
            (f'Proposed, tall grass on {e["where"]} (new), Lv. {e["lv"]}', ', '.join(f'{s} {p}%' for s, p in zip(e['land'], LAND))),
            ('Proposed, surfing', ', '.join(f'{s} {p}%' for s, p in zip(e['surf'], WATER5))), ('Proposed, fishing', e['fish']),
            ('The shallows', 'No Pokémon of their own: in Gen 3 wading never starts a battle. You can fish from them.')]
    for h, t in rows:
        d.text((x2, y2), h, font=font(34, True), fill=INK); y2 = paragraph(d, x2, y2 + 46, t, f3, col, SOFT, 1.3) + 22
    o = o.crop((0, 0, W, max(y1, y2) + 60)); o.save(os.path.join(MOCK, f'route_{k.lower()}.png')); print(k, o.size, 'through' if ok else 'BLOCKED', [(t, len(c)) for t, c in kinds])
    return r, ok


def overview(done):
    """all four at 1x, today beside proposed"""
    ims = []
    for k in 'ABCD':
        name, m, f = ROUTES[k]; r = done[k]
        ims.append((k, name, draw(grid(m), T).convert('RGB'), draw(r.g, T).convert('RGB'), r))
    W = max(a.width + b.width for _, _, a, b, _ in ims) + 140; H = sum(max(a.height, b.height) + 110 for _, _, a, b, _ in ims) + 160
    o = Image.new('RGB', (W, H), BG); d = ImageDraw.Draw(o)
    d.text((40, 30), 'The Sevii sea routes, lengthened: today (left) and proposed (right), 1x', font=font(40, True), fill=INK); y = 110
    for k, name, a, b, r in ims:
        d.text((40, y), f'{k}. {name}: {a.width // 16} by {a.height // 16} becomes {r.w} by {r.h}', font=font(28, True), fill=GOLD); y += 44
        o.paste(a, (40, y)); o.paste(b, (40 + a.width + 60, y)); y += max(a.height, b.height) + 66
    o.save(os.path.join(MOCK, 'overview.png')); print('overview', o.size)


if __name__ == '__main__':
    os.makedirs(MOCK, exist_ok=True); done = {}
    for k in sys.argv[1:] or 'ABCD': done[k] = sheet(k)[0]
    if len(done) == 4: overview(done)
