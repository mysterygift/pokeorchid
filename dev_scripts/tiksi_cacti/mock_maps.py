"""Route 403 and Mt. Drake's West Face as they are now, beside the same maps with the cacti scattered on them. Mockups only.

Placement rules (checked, not just intended):
  - a cactus stands only on plain sand (0x211, walkable, elevation 3); a saguaro's top needs plain sand above its foot too
  - nothing within 8 columns / 7 rows of an edge that joins another map (the neighbour would draw it with its own tiles),
    and 2 cells from the other edges
  - nothing on or next to a person, item, sign, hidden item or warp, and nothing in a Trainer's line of sight (plus one cell)
  - cacti never touch each other (one walkable cell between any two)
  - walked by the game's own rules (dev_scripts/tiksi/walk.py's steps): every cell that could be reached before still can be,
    from every entrance, and the shortest walk between any two places that matter (entrances, map joins, people, items, signs)
    doesn't get one step longer

usage: .venv/bin/python -B dev_scripts/tiksi_cacti/mock_maps.py      writes 02_route403.png and 03_mt_drake_west_face.png
"""
import json, math, os, random, struct, sys
from collections import deque
from PIL import Image, ImageDraw
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import cacti as C

S = 3
E_, W_, N_, S_ = 0x30, 0x31, 0x32, 0x33
BLOCK = {(0, -1): {N_, 0x34, 0x35}, (0, 1): {S_, 0x36, 0x37}, (1, 0): {E_, 0x34, 0x36}, (-1, 0): {W_, 0x35, 0x37}}
JUMP = {0x38: (1, 0), 0x39: (-1, 0), 0x3A: (0, -1), 0x3B: (0, 1)}
FACING = {'FACE_DOWN': (0, 1), 'FACE_UP': (0, -1), 'FACE_LEFT': (-1, 0), 'FACE_RIGHT': (1, 0)}


class Map:
    def __init__(self, name, secondary):
        self.name = name
        self.d = json.load(open(C.D('data', 'maps', name, 'map.json')))
        lay = next(l for l in json.load(open(C.D('data', 'layouts', 'layouts.json')))['layouts'] if l and l['id'] == self.d['layout'])
        self.w, self.h = lay['width'], lay['height']
        raw = open(C.D(lay['blockdata_filepath']), 'rb').read()
        self.cells = list(struct.unpack('<%dH' % (self.w * self.h), raw[:2 * self.w * self.h]))
        assert lay['secondary_tileset'] == {'tiksi_desert': 'gTileset_TiksiDesert', 'tiksi': 'gTileset_Tiksi'}[secondary]
        self.secondary = secondary
        self.conn = {c['direction'] for c in self.d.get('connections') or []}

    def get(self, cells, x, y):
        v = cells[y * self.w + x]
        return v & 1023, v >> 10 & 3, v >> 12

    # ------------------------------------------------ walking, as walk.py does it

    def grid(self, pair, cells):
        g = {}
        for i, v in enumerate(cells):
            m = v & 1023
            g[i % self.w, i // self.w] = (v >> 10 & 3, v >> 12, pair.attr(m) & 0xFF)
        return g

    def steps(self, c, x, y):
        for k in BLOCK:
            a = (x + k[0], y + k[1])
            if a not in c:
                continue
            col, el, b = c[a]
            if b == 0xEF:                                                   # climbing handholds
                z = a
                while c.get(z, (0, 0, 0))[2] == 0xEF:
                    z = (z[0] + k[0], z[1] + k[1])
                if c.get(z, (1,))[0] == 0:
                    a = z; col, el, b = c[a]
                else:
                    continue
            if b in JUMP and JUMP[b] == k:
                a = (a[0] + k[0], a[1] + k[1]); col = 0
                if a not in c:
                    continue
                b = c[a][2]
            elif col:
                continue
            if b in BLOCK[-k[0], -k[1]] or c[x, y][2] in BLOCK[k]:
                continue
            e0 = c[x, y][1]
            if e0 not in (0, 15) and el not in (0, 15) and e0 != el and 1 not in (e0, el):
                continue
            yield a

    def bfs(self, c, start):
        dist = {start: 0}
        q = deque([start])
        while q:
            p = q.popleft()
            for a in self.steps(c, *p):
                if a not in dist:
                    dist[a] = dist[p] + 1
                    q.append(a)
        return dist

    # ------------------------------------------------ what must stay clear

    def events(self):
        for k in ('object_events', 'warp_events', 'bg_events', 'coord_events'):
            for o in self.d.get(k) or []:
                yield k, o

    def places(self, c):
        """cells that matter: warps, walkable cells on joined edges, and the cells beside people, items and signs"""
        pts = set()
        for k, o in self.events():
            p = (o['x'], o['y'])
            if k == 'warp_events':
                pts.add(p)
            elif k in ('object_events', 'bg_events'):
                for dx, dy in BLOCK:
                    q = (p[0] + dx, p[1] + dy)
                    if q in c and c[q][0] == 0:
                        pts.add(q)
        edge = {'up': [(x, 0) for x in range(self.w)], 'down': [(x, self.h - 1) for x in range(self.w)],
                'left': [(0, y) for y in range(self.h)], 'right': [(self.w - 1, y) for y in range(self.h)]}
        for dname in self.conn:
            run = [p for p in edge[dname] if c[p][0] == 0]
            pts |= set(run[::3])                                                   # every third cell of each joined edge
        return sorted(pts)

    def banned(self):
        """cells no cactus may cover"""
        ban = set()
        for k, o in self.events():
            x, y = o['x'], o['y']
            r = {'warp_events': 3, 'object_events': 2}.get(k, 1)
            for dx in range(-r, r + 1):
                for dy in range(-r, r + 1):
                    ban.add((x + dx, y + dy))
            if k == 'warp_events':                                               # the walk up to a cave mouth stays open
                for dx in (-1, 0, 1):
                    for dy in range(1, 8):
                        ban.add((x + dx, y + dy))
            if k == 'object_events':
                rx, ry = o.get('movement_range_x', 0), o.get('movement_range_y', 0)
                for dx in range(-rx - 1, rx + 2):
                    for dy in range(-ry - 1, ry + 2):
                        ban.add((x + dx, y + dy))
                if o['trainer_type'] != 'TRAINER_TYPE_NONE':
                    sight = int(o['trainer_sight_or_berry_tree_id'])
                    mt = o['movement_type'].replace('MOVEMENT_TYPE_', '')
                    dirs = [FACING[mt]] if mt in FACING else list(FACING.values())
                    for fx, fy in dirs:
                        for s in range(1, sight + 2):
                            for side in (-1, 0, 1):
                                ban.add((x + fx * s + (side if fy else 0), y + fy * s + (side if fx else 0)))
        for i, v in enumerate(self.cells):                                     # stairs, bridges and handholds: keep their landings open
            x, y = i % self.w, i // self.w                                     # (walkable main-tileset pieces are stairs here: the ground is all secondary)
            if (v >> 10 & 3) == 0 and ((v >> 12) in (0, 15) or (v & 1023) < 512) or self.attr_of(v) == 0xEF:
                for dx in range(-2, 3):
                    for dy in range(-2, 3):
                        ban.add((x + dx, y + dy))
        return ban

    def attr_of(self, v):
        return self.pair.attr(v & 1023) & 0xFF

    def margin_ok(self, x, y):
        l = 8 if 'left' in self.conn else 2
        r = 8 if 'right' in self.conn else 2
        t = 7 if 'up' in self.conn else 2
        b = 7 if 'down' in self.conn else 2
        return l <= x < self.w - r and t <= y < self.h - b

    # ------------------------------------------------ placing

    def scatter(self, kit, seed, clusters, per=(2, 4)):
        pair = self.pair = kit.pair
        cells = list(self.cells)
        c0 = self.grid(pair, cells)
        places = self.places(c0)
        base = {p: self.bfs(c0, p) for p in places}
        ban = self.banned()
        pieces = kit.place()
        rnd = random.Random(seed)

        def plain(x, y):
            if not (0 <= x < self.w and 0 <= y < self.h):
                return False
            m, col, el = self.get(cells, x, y)
            return m == C.GROUND and col == 0 and el == 3

        def footprint(kind, x, y):
            return [(x + dx, y + dy, mid, col) for dx, dy, mid, col in pieces[kind]]

        placed = []

        def try_put(kind, x, y):
            fp = footprint(kind, x, y)
            for X, Y, mid, col in fp:
                if not plain(X, Y) or (X, Y) in ban or not self.margin_ok(X, Y):
                    return False
            for px_, py_, _ in placed:                                        # one clear cell between cacti
                for X, Y, mid, col in fp:
                    for ox, oy in [(px_, py_)] + ([(px_, py_ - 1)] if _ != 'barrel' and _ != 'barrel_flower' else []):
                        dx, dy = abs(X - ox), abs(Y - oy)
                        if max(dx, dy) < 2 or max(dx, dy) == 2 and min(dx, dy) == 0:   # apart, and never lined up 2 apart (no grids)
                            return False
            new = list(cells)
            for X, Y, mid, col in fp:
                v = new[Y * self.w + X]
                el = v >> 12
                new[Y * self.w + X] = mid | col << 10 | (0 if col else el) << 12
            c1 = self.grid(pair, new)
            solid = {(X, Y) for X, Y, mid, col in fp if col}
            for p in places:
                d1 = self.bfs(c1, p)
                for q, v in base[p].items():
                    if q in solid:
                        continue
                    if q not in d1:
                        return False
                    if q in base and d1[q] > v:                               # a walk between two places got longer
                        return False
            cells[:] = new
            for p in places:
                base[p] = self.bfs(c1, p)
            placed.append((x, y, kind))
            return True

        # cluster centres: open sand, spread out, picked at random among the most open
        def openness(x, y):
            return sum(plain(x + dx, y + dy) for dx in range(-3, 4) for dy in range(-3, 4))
        cand = [(openness(x, y) + rnd.random() * 8, x, y) for y in range(self.h) for x in range(self.w)
                if plain(x, y) and self.margin_ok(x, y) and (x, y) not in ban]
        cand.sort(reverse=True)
        centres = []
        for o, x, y in cand:
            if o < 30:
                break
            if all(math.hypot(x - a, (y - b) * 0.9) >= 9 for a, b in centres):
                centres.append((x, y))
            if len(centres) >= clusters:
                break
        kinds = ['barrel'] * 4 + ['saguaro_small'] * 3 + ['saguaro_tall'] * 3
        flowers = 0
        for i, (cx, cy) in enumerate(centres):
            want = rnd.randint(*per)
            got = 0
            spots = [(cx + dx, cy + dy) for dx in range(-3, 4) for dy in range(-3, 4)]
            rnd.shuffle(spots)
            spots.sort(key=lambda p: math.hypot(p[0] - cx, p[1] - cy) + rnd.random() * 1.5)
            for x, y in spots:
                if got >= want:
                    break
                kind = rnd.choice(kinds)
                if kind == 'barrel' and (flowers == 0 and i % 3 == 1 or rnd.random() < 0.12):
                    kind = 'barrel_flower'
                if try_put(kind, x, y) or (kind.startswith('saguaro') and try_put('barrel', x, y)):
                    got += 1
                    flowers += placed[-1][2] == 'barrel_flower'
        self.after = cells
        self.placed = placed
        return placed

    def verify(self, kit):
        """walk both versions again from scratch"""
        pair = kit.pair
        c0, c1 = self.grid(pair, self.cells), self.grid(pair, self.after)
        solid = {(x, y) for x, y, k in self.placed}
        places = self.places(c0)
        lost = longer = 0
        for p in places:
            a, b = self.bfs(c0, p), self.bfs(c1, p)
            for q, v in a.items():
                if q in solid:
                    continue
                if q not in b:
                    lost += 1
                elif q in places and b[q] > v:
                    longer += 1
        reach0 = set().union(*[self.bfs(c0, p) for p in places])
        reach1 = set().union(*[self.bfs(c1, p) for p in places])
        return dict(places=len(places), lost=lost, longer=longer, reach_before=len(reach0), reach_after=len(reach1),
                    covered=len(reach0 - reach1), sight_clear=all((x, y) not in self.banned() for x, y, k in self.placed))

    # ------------------------------------------------ drawing

    def render(self, pair, cells, player=None, tag=False):
        im = Image.new('RGBA', (self.w * 16, self.h * 16), (0, 0, 0, 255))
        tops = []
        for i, v in enumerate(cells):
            x, y, m = i % self.w * 16, i // self.w * 16, v & 1023
            if pair.layer_type(m) == 1:
                pair.draw(im, m, x, y)
            else:
                pair.draw(im, m, x, y, layers=(0,))
                tops.append((m, x, y))
        sprites = []
        for k, o in self.events():
            if k == 'object_events':
                sprites.append((o['y'], o['x'], o['graphics_id'], o['movement_type']))
        if player:
            sprites.append((player[1], player[0], 'PLAYER', 'FACE_' + player[2]))
        for y, x, g, mv in sorted(sprites):
            person(im, g, x, y, mv)
        for m, x, y in tops:
            pair.draw(im, m, x, y, layers=(1,))
        return im


def person(im, gfx, x, y, mv):
    g = gfx.replace('OBJ_EVENT_GFX_', '').lower()
    if g == 'player':
        path = C.D('graphics', 'object_events', 'pics', 'people', 'brendan', 'walking.png')
    elif g == 'item_ball':
        path = C.D('graphics', 'object_events', 'pics', 'misc', 'ball_poke.png')
    else:
        path = C.D('graphics', 'object_events', 'pics', 'people', g + '.png')
    if not os.path.exists(path):
        ImageDraw.Draw(im).rectangle((x * 16 + 3, y * 16 - 10, x * 16 + 12, y * 16 + 14), fill=(200, 40, 40, 255))
        return
    s = Image.open(path)
    w = 16 if s.width % 16 == 0 and s.height <= 32 or 'ball' in path else 32
    if 'ball' in path:
        w, hgt = 16, 16
    else:
        hgt = 32 if s.height >= 32 else s.height
        w = 16 if hgt == 32 and s.width % 16 == 0 and s.width // 16 >= 3 and s.height == 32 else w
    mvn = mv.replace('MOVEMENT_TYPE_', '')
    frame, flip = {'FACE_DOWN': (0, 0), 'FACE_UP': (1, 0), 'FACE_LEFT': (2, 0), 'FACE_RIGHT': (2, 1)}.get(mvn, (0, 0))
    if frame * w + w > s.width:
        frame = 0
    sp = s.crop((frame * w, 0, frame * w + w, hgt))
    if flip:
        sp = sp.transpose(Image.FLIP_LEFT_RIGHT)
    a = sp.convert('RGBA')
    if sp.mode == 'P':
        mask = Image.new('L', sp.size)
        mask.putdata([255 if v else 0 for v in sp.getdata()])
        a.putalpha(mask)
    im.alpha_composite(a, (x * 16 + 8 - w // 2, y * 16 + 16 - hgt))


def panel(m, kit, title, sub, out, player=None, notes=(), inset=None):
    before = m.render(kit.pair, m.cells)
    after = m.render(kit.pair, m.after, player=player)
    W, H = m.w * 16 * S, m.h * 16 * S
    pad, head = 40, 80 + 26 * len(sub) + 50
    IS = 6
    ih = 5 * 16 * IS if inset else 0
    im = Image.new('RGB', (pad * 3 + W * 2, head + H + pad + 30 * (len(notes) + 1) + ih + 40), (250, 250, 247))
    d = ImageDraw.Draw(im)
    d.text((pad, 22), title, font=C.font(34, True), fill=(30, 30, 30))
    yy = 70
    for line in sub:
        d.text((pad, yy), line, font=C.font(19), fill=(60, 60, 60))
        yy += 26
    for i, (img, cap) in enumerate(((before, 'Now (origin/dev %s)' % C.REV[:10]), (after, 'With %d cacti' % len(m.placed)))):
        x = pad + i * (W + pad)
        d.text((x, head - 34), cap, font=C.font(24, True), fill=(30, 30, 30))
        im.paste(img.convert('RGB').resize((W, H), Image.NEAREST), (x, head))
    y = head + H + 20
    for t in notes:
        d.text((pad, y), t, font=C.font(19), fill=(60, 60, 60))
        y += 30
    if inset:
        x0, y0 = inset
        box = (max(0, x0 - 1), max(0, y0 - 3), min(m.w, x0 + 2), min(m.h, y0 + 2))
        xx = pad
        for cap, pp in (('in front', (x0, y0 + 1, 'UP')), ('behind', (x0, y0 - 1, 'DOWN'))):
            r = m.render(kit.pair, m.after, player=pp).crop((box[0] * 16, box[1] * 16, box[2] * 16, box[3] * 16))
            r = r.convert('RGB').resize((r.width * IS, r.height * IS), Image.NEAREST)
            im.paste(r, (xx, y + 10))
            d.text((xx, y + 14 + r.height), cap, font=C.font(19, True), fill=(30, 30, 30))
            xx += r.width + pad
        y += 10 + 5 * 16 * IS + 30
    im = im.crop((0, 0, im.width, y + 20))
    im.save(out)
    return before, after


def main():
    art = C.cut()
    m_, _ = C.remap(art, C.SAND_SHADE)
    out = []
    for name, sec, seed, clusters, player, fname, title in (
            ('Route403', 'tiksi_desert', 403, 11, None, '02_route403.png', 'Route 403, the desert'),
            ('MtDrake_WestFace', 'tiksi', 7, 4, None, '03_mt_drake_west_face.png', 'Mt. Drake, West Face')):
        kit = C.Kit(sec, art, m_)
        mp = Map(name, sec)
        placed = mp.scatter(kit, seed, clusters)
        # the player stands behind a saguaro's top, to show the walk-behind and the scale
        sag = [(x, y) for x, y, k in placed if k == 'saguaro_tall'] or [(x, y) for x, y, k in placed if k.startswith('saguaro')]
        pl = (sag[0][0] - 1, sag[0][1], 'RIGHT') if sag else None
        v = mp.verify(kit)
        counts = {k: sum(1 for _, _, kk in placed if kk == k) for k in ('barrel', 'barrel_flower', 'saguaro_small', 'saguaro_tall')}
        c = kit.counts()
        sub = ['%s, %d x %d, on gTileset_General_Tiksi + gTileset_%s. Joins: %s. Shown at %dx on its real tiles, with its people and items.'
               % (name, mp.w, mp.h, {'tiksi_desert': 'TiksiDesert', 'tiksi': 'Tiksi'}[sec], ', '.join(sorted(mp.conn)), S),
               '%d barrel, %d flowered, %d small saguaro, %d tall saguaro, in clusters on open sand. Every cactus foot is solid; a saguaro\'s top is walk-behind.'
               % (counts['barrel'], counts['barrel_flower'], counts['saguaro_small'], counts['saguaro_tall']),
               'Kept clear: 8 columns / 7 rows from joined edges, people, items, signs, hidden items, warps, and every Trainer\'s line of sight.',
               'Walked by the game\'s rules from %d places (entrances, joins, people, items): %d cells lost, %d walks made longer, all reachable cells still reached (%d of %d, less %d under cacti).'
               % (v['places'], v['lost'], v['longer'], v['reach_after'], v['reach_before'], v['covered'])]
        if pl:
            sub[-1] += ' The player stands beside a tall saguaro (%d, %d).' % sag[0]
        notes = ['Tiles: %d new 8x8 (to %d of 512 in the set); palette %02d indices %s; metatiles %s; clashes per 8x8: %d.'
                 % (c['new_tiles'], max(kit.pair.used_tiles()) + 1, c['slot'], ','.join(map(str, c['indices'])), ', '.join(c['ids']), c['clashes'])]
        notes.append('Inset (6x): in front of the foot, the player is drawn over the cactus; standing on the top cell, the top is drawn over the player.')
        notes.append('Mockups ignore the weather' + (' (hard sun on the West Face bleaches every colour in the game, cacti included).' if name == 'MtDrake_WestFace' else ' (403\'s sandstorm doesn\'t tint the palettes).'))
        panel(mp, kit, title, sub, os.path.join(C.HERE, fname), player=pl, notes=notes, inset=sag[0] if sag else None)
        out.append((name, counts, v, c, placed, pl))
        print(name, counts, v, c)
        print('  placed', placed, 'player', pl)
    return out


if __name__ == '__main__':
    main()
