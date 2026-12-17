"""Gavani Path: three puzzle rooms before Regieleki's. Draws the mockups, and installs the rooms.

A room is a graph of chambers (found by a search that kept only layouts with no dead ends for the player). `grid()` turns it into squares,
`check()` proves the squares themselves: from every place you can get to, in either state, both ways out can still be reached.

usage: .venv/bin/python -B dev_scripts/tiksi/gavani.py            draws the mockups
       .venv/bin/python -B dev_scripts/tiksi/gavani.py --install  writes gTileset_GavaniPath and the three layouts, and stops if a layout was edited since
       .venv/bin/python -B dev_scripts/tiksi/gavani.py --check    proves the installed maps, all three rooms together. Run it after an edit in Porymap
"""
import heapq, random
from tk import *
import crystals as cr

# chambers are numbered left to right, top to bottom. o open, r red shards, b blue shards, v a ledge you can only jump down
ROOMS = {
    1: dict(size=(3, 3), start=7, goal=1, seed=59,
            links={(0, 1): 'b', (1, 2): 'b', (2, 5): 'b', (3, 4): 'r', (3, 6): 'r', (4, 5): 'r', (5, 8): 'o', (6, 7): 'r'}, hearts={8: 'b', 5: 'r', 7: 'r'},
            people={4: 'hiker'}, balls=[0]),
    2: dict(size=(4, 3), start=8, goal=3, seed=45,
            links={(0, 1): 'b', (0, 4): 'b', (1, 2): 'b', (2, 3): 'r', (2, 6): 'v', (4, 5): 'r', (5, 6): 'r', (6, 10): 'o', (6, 7): 'b', (7, 11): 'v',
                   (8, 9): 'b', (9, 10): 'b', (10, 11): 'r'}, hearts={11: 'r', 8: 'b', 4: 'b', 2: 'r'},
            people={6: 'black_belt'}, balls=[1, 10]),
    3: dict(size=(4, 4), start=13, goal=2, seed=133,
            links={(0, 1): 'r', (0, 4): 'r', (1, 5): 'r', (2, 3): 'b', (2, 6): 'v', (3, 7): 'r', (4, 8): 'r', (5, 6): 'b', (5, 9): 'b', (7, 11): 'b',
                   (8, 9): 'o', (8, 12): 'b', (9, 10): 'r', (9, 13): 'v', (10, 14): 'v', (11, 15): 'r', (12, 13): 'r', (14, 15): 'r'},
            hearts={12: 'b', 5: 'r', 11: 'b', 3: 'b', 7: 'r', 13: 'r'}, people={10: 'psychic_m', 4: 'expert_m'}, balls=[0, 6, 15]),
}
PX, PY, MX, MT, MB = 12, 11, 5, 6, 5          # pitch of the chambers, then the margins
FLOOR, ROUGH = 0x333, 0x31B


def grid(n):
    """-> dict(w, h, floor set, walls {(x, y): colour}, ledges set, hearts {(x, y): colour}, centres, door, mat, people, balls)"""
    q = ROOMS[n]; R = random.Random(q['seed']); CW, CH = q['size']
    w, h = MX * 2 + CW * PX - 3, MT + MB + CH * PY - 3
    floor, boxes = set(), {}
    used = {c for l in q['links'] for c in l}
    for c in sorted(used):
        cx, cy = c % CW, c // CW
        x0, y0 = MX + cx * PX, MT + cy * PY
        dx, dy = R.choice((-1, 0, 0, 1)), R.choice((0, 1, 2)) if cy else R.choice((0, 1))
        x0, y0 = x0 + dx, y0 + dy; x1, y1 = x0 + 8, y0 + R.choice((5, 6))
        boxes[c] = (x0, y0, x1, y1)
        def edge(n, far):                                         # a broken line: steps two squares long or more, deepest at its ends
            v, out = far, []
            while len(out) < n:
                out += [v] * R.choice((2, 2, 3)); v = max(0, min(2, v + R.choice((-1, 1, -1))))
            out = out[:n]; out[-2:] = [max(out[-2], R.choice((1, 2)))] * 2
            return out
        top, bot, lef, rig = edge(9, R.choice((1, 2))), edge(9, 1), edge(y1 - y0 + 1, 1), edge(y1 - y0 + 1, R.choice((0, 1)))
        for y in range(y0, y1 + 1):
            for x in range(x0, x1 + 1):
                i, j = x - x0, y - y0
                if j >= top[i] and y1 - y >= bot[i] // 2 and i >= lef[j] // 2 + (lef[j] > 1) * (j in (0, y1 - y0)) and x1 - x >= rig[j] // 2: floor.add((x, y))
    walls, ledges = {}, set()
    for (a, b), k in q['links'].items():
        x0, y0, x1, y1 = boxes[a]
        u0, v0, u1, v1 = boxes[b]
        if b == a + 1:
            r = R.randrange(max(y0, v0) + 1, min(y1, v1) - 2)
            m = (x1 + u0) // 2
            for x in range(x1 - 2, u0 + 3):
                for y in range(r, r + 3): floor.add((x, y))
            if k in 'rb': walls.update({(m, y): k for y in range(r, r + 3)})
        else:
            r = R.randrange(max(x0, u0) + 2, min(x1, u1) - 3)
            m = (y1 + v0) // 2
            for y in range(y1 - 2, v0 + 4):
                for x in range(r, r + 3): floor.add((x, y))
            if k in 'rb': walls.update({(x, m): k for x in range(r, r + 3)})
            if k == 'v': ledges |= {(x, m) for x in range(r, r + 3)}
    while True:                                                   # no slivers of rock
        bad = [(x, y) for y in range(1, h - 1) for x in range(1, w - 1) if (x, y) not in floor and
               ((x - 1, y) in floor and (x + 1, y) in floor or (x, y - 1) in floor and ((x, y + 1) in floor or (x, y + 2) in floor or (x, y + 3) in floor))]
        if not bad: break
        floor |= set(bad)
    mid = lambda c: ((boxes[c][0] + boxes[c][2]) // 2, (boxes[c][1] + boxes[c][3]) // 2)
    hearts = {}
    for c, k in q['hearts'].items():
        x, y = mid(c); hearts[x + R.choice((-1, 0, 1)), y] = k
    gx = mid(q['goal'])[0]; gy = min(y for x, y in floor if x == gx and boxes[q['goal']][1] <= y)
    sx = mid(q['start'])[0]; sy = max(y for x, y in floor if x == sx)
    balls = [(boxes[c][0] + 2 + R.randrange(5), boxes[c][1] + R.choice((1, 4))) for c in q['balls']]
    balls = [min((p for p in floor if boxes[c][0] <= p[0] <= boxes[c][2] and boxes[c][1] <= p[1] <= boxes[c][3]), key=lambda p: abs(p[0] - b[0]) + abs(p[1] - b[1]) * 2)
             for c, b in zip(q['balls'], balls)]
    people = {(boxes[c][0] + R.choice((2, 6)), boxes[c][1] + 3 + (p == 'psychic_m')): p for c, p in q['people'].items()}   # the psychic a step lower, to face the way through
    rocks, keep = {}, set(walls) | set(hearts) | set(people) | set(balls) | {(gx, gy), (sx, sy)}
    for x, y in sorted(floor):                                    # loose stones against the rock, well away from anything that matters
        wall = ((x - 1, y) not in floor) + ((x + 1, y) not in floor) + ((x, y - 1) not in floor) + ((x, y + 1) not in floor)
        ring = [(x + i, y + j) in floor for i, j in ((-1, -1), (0, -1), (1, -1), (1, 0), (1, 1), (0, 1), (-1, 1), (-1, 0))]
        if wall and sum(ring[i] != ring[i - 1] for i in range(8)) == 2 and all(abs(x - a) + abs(y - b) > 3 for a, b in keep | ledges | set(rocks)) and R.random() < .33:
            rocks[x, y] = R.choice((0x330, 0x330, 0x331))
    return dict(links=q['links'], rocks=rocks, w=w, h=h, floor=floor, walls=walls, ledges=ledges, hearts=hearts, boxes=boxes, door=(gx, gy - 1), mat=(sx, sy + 1), people=people, balls=balls)


def moves(g, s, solid):
    (x, y), o = s
    for dx, dy in ((0, -1), (0, 1), (-1, 0), (1, 0)):
        p = (x + dx, y + dy)
        if p in g['hearts']:
            if g['hearts'][p] != o: yield ((x, y), g['hearts'][p]), 1
        elif p in g['ledges']:
            if dy == 1: yield ((x, y + 2), o), 0
        elif p in g['floor'] and p not in solid and g['walls'].get(p, o) == o: yield (p, o), 0


def check(g, arrive='r'):
    """-> (touches, steps, route) from the mat to the door; raises if anybody could be trapped"""
    # the squares must join exactly the chambers the graph joins
    left, parts = g['floor'] - set(g['walls']) - g['ledges'], []
    while left:
        q, part = [left.pop()], set()
        while q:
            x, y = q.pop(); part.add((x, y))
            for p in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
                if p in left: left.remove(p); q.append(p)
        parts.append({c for c, (x0, y0, x1, y1) in g['boxes'].items() if ((x0 + x1) // 2, (y0 + y1) // 2) in part})
    assert all(p and (len(p) == 1 or all(g['links'].get((min(a, b), max(a, b))) == 'o' for a in p for b in p if a != b)) for p in parts), 'chambers run together'
    (dx, dy), (mx, my) = g['door'], g['mat']
    assert all((dx + i, dy + 1) in g['floor'] and (dx + i, dy - j) not in g['floor'] for i in (-1, 0, 1) for j in (0, 1)), 'no room for the way on'
    assert all((mx + i, my - 1) in g['floor'] and (mx + i, my) not in g['floor'] for i in (-2, -1, 0, 1, 2)), 'no room for the way back'
    solid = set(g['people']) | set(g['balls']) | set(g['rocks'])
    mat, door = (g['mat'][0], g['mat'][1] - 1), (g['door'][0], g['door'][1] + 1)
    def run(s0):
        d, q = {s0: (0, 0, None)}, [(0, 0, s0)]
        while q:
            t, n, s = heapq.heappop(q)
            if d[s][:2] < (t, n): continue
            for m, k in moves(g, s, solid):
                v = (t + k, n + 1 - k)
                if m not in d or v < d[m][:2]: d[m] = (*v, s); heapq.heappush(q, (*v, m))
        return d
    runs = {o: run((mat, o)) for o in 'rb'}
    seen = set(runs['r']) | set(runs['b'])
    back = {}
    for s in seen:
        for m, _ in moves(g, s, solid): back.setdefault(m, []).append(s)
    for goal in (mat, door):
        ok = [s for s in seen if s[0] == goal]; got = set(ok)
        while ok:
            for s in back.get(ok.pop(), ()):
                if s not in got: got.add(s); ok.append(s)
        assert got == seen, ('somebody can be trapped', goal, sorted(seen - got)[:5])
    assert {p for p, _ in seen} >= g['floor'] - g['ledges'] - solid - set(g['hearts']), ('out of reach', sorted(g['floor'] - {p for p, _ in seen})[:9])
    for x, y in g['hearts']:
        assert all(abs(x - a) + abs(y - b) > 2 for a, b in g['walls']), ('a crystal too near its wall', x, y)
    end = min((runs[arrive][s][:2], s) for s in runs[arrive] if s[0] == door)
    path, s = [], end[1]
    while s: path.append(s); s = runs[arrive][s][2]
    home = {}
    for o in 'rb':
        if (door, o) in seen:
            d = run((door, o)); home[o] = min(d[s][:2] for s in d if s[0] == mat)
    return end[0], path[::-1], home


def cells(g):
    """the metatile of every square, from the heights round it: rock rises in two steps above a floor to the south"""
    w, h = g['w'], g['h']; f = g['floor']
    ht = [[0] * w for _ in range(h + 1)]
    for x in range(w): ht[h][x] = 2
    for y in range(h - 1, -1, -1):
        for x in range(w): ht[y][x] = 0 if (x, y) in f else min(2, ht[y + 1][x] + 1)
    at = lambda x, y: ht[min(max(y, 0), h - 1)][min(max(x, 0), w - 1)]
    R = random.Random(w * h); out = {}
    spots = [(R.randrange(w), R.randrange(h), R.choice((2, 2, 3))) for _ in range(w * h // 45)]
    near = lambda x, y: min(g['hearts'].items(), key=lambda q: abs(q[0][0] - x) + abs(q[0][1] - y))[1]
    for y in range(h):
        for x in range(w):
            k = at(x, y); L = {d: at(x + i, y + j) < k for d, i, j in (('n', 0, -1), ('s', 0, 1), ('w', -1, 0), ('e', 1, 0), ('sw', -1, 1), ('se', 1, 1))}
            if L['s']: m = 0x328 if L['w'] else 0x32A if L['e'] else 0x329
            elif L['n']: m = 0x318 if L['w'] else 0x31A if L['e'] else 0x332
            elif L['w']: m = 0x320
            elif L['e']: m = 0x322
            elif L['sw']: m = 0x31D
            elif L['se']: m = 0x31C
            else: m = FLOOR if k or not any((x - a) ** 2 + (y - b) ** 2 * 1.6 <= r * r for a, b, r in spots) else ROUGH
            if m in (0x320, 0x322) and R.random() < .4:           # gems in the rock, the colour of the nearest crystal
                m = R.choice({(0x320, 'r'): (0x326, 0x327), (0x322, 'b'): (0x31E, 0x31F)}.get((m, near(x, y)), (m,)))
            out[x, y] = g['rocks'].get((x, y), m)
    return out


def ledge(t):
    """the cave's crumbling ledge (0x252), in the pale rock's palette: the two palettes share one order, so it costs no tiles"""
    im = Image.new('RGBA', (16, 16)); px = im.load()
    for i, e in enumerate(t.p.meta(0x252)[:4]):
        r = t.p.tile(e & 1023)
        for y in range(8):
            for x in range(8):
                v = r[7 - y if e & 2048 else y][7 - x if e & 1024 else x]
                px[(i & 1) * 8 + x, (i >> 1) * 8 + y] = tuple(t.pal(7)[v]) + (255,)
    return im


def draw(g, t, style, state, player=None, extras=True):
    """the room with one colour open"""
    w, h = g['w'], g['h']; pal = t.pal(7); rk = cr.rock(t); m = cells(g)
    dx, dy = g['door']; mx, my = g['mat']
    m.update({(dx - 1, dy): 0x32D, (dx, dy): 0x32E, (dx + 1, dy): 0x32F, (mx - 1, my): 0x338, (mx, my): 0x339, (mx + 1, my): 0x33A})
    im = Image.new('RGBA', (w * 16, h * 16))
    for (x, y), k in m.items(): a = t.img(k); im.paste(a, (x * 16, y * 16), a)
    for x, y in g['ledges']: im.paste(ledge(t), (x * 16, y * 16))
    for (x, y), k in sorted(g['walls'].items(), key=lambda q: q[0][1]):
        if k == state: cr.paste(im, cr.sunk(style, k, (x + y) % 2), x, y, pal)
    things = [(y, 0, (x, y), k) for (x, y), k in g['walls'].items() if k != state] + [(y, 1, (x, y), k) for (x, y), k in g['hearts'].items()]
    if extras: things += [(y, 2, (x, y), p) for (x, y), p in g['people'].items()] + [(y, 3, (x, y), 0) for x, y in g['balls']]
    if player: things.append((player[1], 4, player, 0))
    ball = Image.open(os.path.join(PEOPLE, '..', 'misc', 'ball_poke.png'))
    for y, kind, (x, _), k in sorted(things, key=lambda q: q[:2]):
        if kind == 0: cr.paste(im, cr.wall(style, k, (x + y) % 2), x, y, pal)
        if kind == 1: cr.paste(im, cr.heart(style, k, rk, k == state), x, y, pal)
        if kind == 2: person(im, k, x, y)
        if kind == 4: person(im, 'brendan/walking', x, y, 1)
        if kind == 3:
            b = ball.crop((0, ball.height - 16 if ball.height < 32 else 16, 16, ball.height if ball.height < 32 else 32)); z = Image.new('L', b.size); z.putdata([255 if v else 0 for v in b.getdata()])
            b = b.convert('RGBA'); b.putalpha(z); im.paste(b, (x * 16, y * 16), b)
    return im


def chain():
    """the three rooms as they're met: each starts with the colour the last one left open"""
    o = 'r'
    for n in ROOMS:
        g = grid(n); (t, st), path, home = check(g, o); g.update(arrive=o, touches=t, steps=st, path=path, home=home)
        yield n, g
        o = path[-1][1]


STORM = {1: (200, 208, 224), 2: (152, 160, 184), 3: (128, 136, 160), 4: (104, 112, 136), 5: (80, 80, 112), 6: (56, 56, 80), 7: (40, 32, 64)}
BACK, GOLD, GREY = (24, 26, 34), (255, 210, 90), (206, 212, 226)
NAMES = {'needles': ('A. Needles', 'Thin, straight shards packed close together.'),
         'clusters': ('B. Clusters', 'Fat shards that lean apart, like the gems already in the cave walls.'),
         'fangs': ('C. Fangs', 'Jagged spikes, all leaning one way.')}


def route(im, g, k):
    """the shortest way through, drawn on a room already enlarged k times: each stretch between touches in its own lane"""
    d = ImageDraw.Draw(im); leg, last, dots = 0, None, []
    for p, o in g['path']:
        off = (leg - g['touches'] / 2) * 2.4
        q = ((p[0] * 16 + 8 + off) * k, (p[1] * 16 + 8 + off) * k)
        if last and last[0] == p: dots.append(p); leg += 1; last = (p, o, None); continue
        if last and last[2]:
            for w, c in ((3 * k, (20, 16, 32)), (int(1.6 * k), (255, 120, 140) if o == 'r' else (130, 210, 255))): d.line((last[2], q), fill=c, width=w)
        last = (p, o, q)
    for i, p in enumerate(dots):
        x, y = min(g['hearts'], key=lambda a: abs(a[0] - p[0]) + abs(a[1] - p[1])); x, y = (x * 16 + 25) * k, (y * 16 - 12) * k
        d.ellipse((x - 9 * k, y - 9 * k, x + 9 * k, y + 9 * k), fill=GOLD, outline=(20, 16, 32), width=k)
        f = font(13 * k, True); d.text((x - d.textlength(str(i + 1), font=f) / 2, y - 7.5 * k), str(i + 1), font=f, fill=(20, 16, 32))


def sheets():
    t, pal = Tiles('cave'), None
    # 1. styles, then the rock
    dark = Tiles('cave').recolour(7, STORM); Z, cw, ch = 4, 13, 9
    o = Image.new('RGB', (60 + 3 * (cw * 16 * Z + 20) - 20, 150 + (ch * 16 * Z + 130) * 2), BACK); d = ImageDraw.Draw(o)
    d.text((30, 24), 'Gavani Path: which crystals, and which rock?', font=font(52, True), fill='white')
    for r, (tt, rock) in enumerate(((t, "Rock 1: as Regieleki's room is today"), (dark, 'Rock 2: darker, like a storm cloud, so the crystals stand out'))):
        for c, s in enumerate(NAMES):
            im = Image.new('RGBA', (cw * 16, ch * 16)); pal = tt.pal(7); rk = cr.rock(tt)
            for y in range(ch):
                for x in range(cw):
                    m = 0x329 if y in (0, 1) else ROUGH if (x * 5 + y * 3) % 11 < 3 else FLOOR
                    a = tt.img(m); im.paste(a, (x * 16, y * 16), a)
            for i in range(3):
                cr.paste(im, cr.sunk(s, 'r', i % 2), 9 + i, 4, pal)
            for i in range(4): cr.paste(im, cr.wall(s, 'b', i % 2), 2 + i, 4, pal)
            for i in range(3): cr.paste(im, cr.wall(s, 'r', i % 2), 1, 5 + i, pal)
            cr.paste(im, cr.heart(s, 'r', rk), 4, 7, pal); person(im, 'brendan/walking', 6, 7, 1); cr.paste(im, cr.heart(s, 'b', rk, False), 8, 7, pal); cr.paste(im, cr.heart(s, 'b', rk), 11, 7, pal)
            x, y = 30 + c * (cw * 16 * Z + 20), 110 + r * (ch * 16 * Z + 130)
            if c == 0: d.text((x, y), rock, font=font(34, True), fill=GOLD)
            d.text((x, y + 46), NAMES[s][0], font=font(30, True), fill='white'); d.text((x + 190, y + 52), NAMES[s][1], font=font(22), fill=GREY)
            o.paste(im.convert('RGB').resize((im.width * Z, im.height * Z), 0), (x, y + 90))
    d.text((30, o.height - 46), 'Each picture: standing walls, a sunken wall (top right), then the big crystals you touch. Bright means its walls are down, dark means they are up.', font=font(24), fill=GREY)
    o.save(os.path.join(OUT, 'gavani_crystals.png')); print(o.size)
    # 2. the rooms with the way through
    rooms = list(chain()); k = 2; text = {
        1: ('Room 1. Two colours', 'One touch. You walk past a blue wall, then find the blue crystal that opens it.'),
        2: ('Room 2. The long way round', 'Three touches. The ledges only go down, so a wrong turn costs you a walk.'),
        3: ("Room 3. Regieleki's door", 'Five touches. Afterwards the ledges take you straight back to the entrance.')}
    for n, g in rooms:
        im = draw(g, t, 'clusters', g['arrive'], (g['mat'][0], g['mat'][1] - 1)).convert('RGB').resize((g['w'] * 16 * k, g['h'] * 16 * k), 0)
        route(im, g, k)
        o = Image.new('RGB', (im.width + 60, im.height + 170), BACK); d = ImageDraw.Draw(o)
        d.text((30, 20), text[n][0], font=font(44, True), fill='white'); paragraph(d, 30, 76, text[n][1], font(24), im.width, GREY, 1.25)
        d.text((30, 112 if im.width > 1500 else 136), f"{g['steps']} steps by the shortest way. Gold numbers: the order to touch. Pink line: red walls are down. Blue line: blue walls are down.", font=font(20), fill=GOLD)
        o.paste(im, (30, 165)); o.save(os.path.join(OUT, f'gavani_room{n}.png')); print(n, o.size, g['arrive'], g['touches'], g['steps'], g['home'])
    # 3. one touch
    g = rooms[0][1]; (hx, hy) = next(p for p, c in g['hearts'].items() if c == 'b'); who = (hx, hy + 1)
    Z, bw, bh = 4, 17, 25; x0, y0 = g['w'] - bw, max(0, hy - 18)
    o = Image.new('RGB', (bw * 16 * Z * 2 + 80, 22 * 16 * Z + 110), BACK); d = ImageDraw.Draw(o)
    for i, (st, ti) in enumerate((('r', 'Before: red is down, blue is up'), ('b', 'You touch the blue crystal: they swap'))):
        im = draw(g, t, 'clusters', st, who).convert('RGB').crop((x0 * 16, y0 * 16, (x0 + bw) * 16, (y0 + 22) * 16)).resize((bw * 16 * Z, 22 * 16 * Z), 0)
        o.paste(im, (30 + i * (im.width + 20), 80)); d.text((30 + i * (im.width + 20), 22), ti, font=font(38, True), fill='white')
    o.save(os.path.join(OUT, 'gavani_touch.png')); print(o.size)


# ---- installing -------------------------------------------------------------------------------------------------------------------

STYLE = 'clusters'                                                 # picked by the owner, 17 December 2026, with the rock as it was
DOOR, EXIT, LEDGE = 'door', 'exit', 'ledge'                        # squares that do something
MAT = {0: 0x338, 1: 0x339, 2: 0x33A}


def pieces(g, state):
    """{(x, y): {pixel: index}} of everything a colour changes, cut up by map square, and which squares have something tall over them.
    state: r or b (that colour is down), or m for the moment in between"""
    cut, tall = {}, set()
    def add(p, x, y, up):
        for (i, j), v in p.items():
            a, b = x * 16 + 8 + i, y * 16 + 14 + j; c = (a // 16, b // 16)
            cut.setdefault(c, {})[a % 16, b % 16] = v
            if up and c != (x, y): tall.add(c)
    rk = cr.rock(Tiles('cave')); alt = lambda x, y: (x + y) % 2
    for (x, y), k in g['walls'].items():
        if k == state: add(cr.sunk(STYLE, k, alt(x, y)), x, y, False)
    stand = [(y, x, 0, k) for (x, y), k in g['walls'].items() if k != state] + [(y, x, 1, k) for (x, y), k in g['hearts'].items()]
    for y, x, kind, k in sorted(stand):
        if kind: add(cr.heart(STYLE, k, rk, state in (k, 'm')), x, y, True)
        else: add(cr.wall(STYLE, k, alt(x, y), 11 if state == 'm' else 0), x, y, True)
    return cut, tall


class Pack:
    """tiles and metatiles of one secondary tileset, all in palette 7"""
    def __init__(self):
        self.src = Tiles('cave').p; self.tiles, self.ids = [], {}; self.tile([[0] * 8] * 8); self.meta = []; self.known = {}

    def tile(self, t):
        t = tuple(map(tuple, t))
        for flip, u in ((0, t), (0x400, tuple(r[::-1] for r in t)), (0x800, t[::-1]), (0xC00, tuple(r[::-1] for r in t[::-1]))):
            if u in self.ids: return (self.ids[u] + 512) | flip | 0x7000
        self.ids[t] = len(self.tiles); self.tiles.append(t); return (self.ids[t] + 512) | 0x7000

    def layers(self, m):
        """a cave metatile as two 16 x 16 pictures"""
        out = []
        for li in (0, 1):
            px = [[0] * 16 for _ in range(16)]
            for i, e in enumerate(self.src.meta(m)[li * 4:li * 4 + 4]):
                t = self.src.tile(e & 1023)
                for y in range(8):
                    for x in range(8): px[(i >> 1) * 8 + y][(i & 1) * 8 + x] = t[7 - y if e & 2048 else y][7 - x if e & 1024 else x]
            out.append(px)
        return out

    def add(self, low, top, attr):
        four = lambda px: [0 if not any(v for r in px[y:y + 8] for v in r[x:x + 8]) else self.tile([r[x:x + 8] for r in px[y:y + 8]]) for y in (0, 8) for x in (0, 8)]
        self.meta.append((tuple(four(low) + four(top)), attr)); return 512 + len(self.meta) - 1

    def plain(self, m, behaviour=0, look=None):
        if (m, behaviour) not in self.known: self.known[m, behaviour] = self.add(*self.layers(m), behaviour | 0x1000 * any(self.src.meta(m)[4:]))
        return self.known[m, behaviour]


ACTS = dict(rough=8, door=0x60, exit=0x65, ledge=0x3B)               # MB_CAVE, MB_NON_ANIMATED_DOOR, MB_SOUTH_ARROW_WARP, MB_JUMP_SOUTH


def build():
    """-> (Pack, {room: [map.bin values]}, labels). A square the crystals change has three metatiles in a row: red down, moving, blue down.
    Feet of red walls come first, then feet of blue walls, then everything that is only looked at: the game code relies on that order."""
    k = Pack(); rooms = dict(chain()); ground, out = {}, {}
    for n, g in rooms.items():
        m = cells(g); dx, dy = g['door']; mx, my = g['mat']
        m.update({(dx - 1, dy): 0x32D, (dx, dy): DOOR, (dx + 1, dy): 0x32F, (mx - 1, my): 0x338, (mx, my): 0x339, (mx + 1, my): 0x33A, (mx, my - 1): EXIT})
        m.update({p: LEDGE for p in g['ledges']}); ground[n] = m
    real = {DOOR: 0x32E, EXIT: ROUGH, LEDGE: 0x252}
    k.plain(FLOOR)
    for m in ground.values():
        for c in sorted(set(m.values()), key=str): k.plain(real.get(c, c), ACTS['rough'] if c == ROUGH else ACTS.get(c, 0))
    plain = lambda c: k.plain(real.get(c, c), ACTS['rough'] if c == ROUGH else ACTS.get(c, 0))
    groups = {0: {}, 1: {}, 2: {}}; where = {}
    for n, g in rooms.items():
        st = {s: pieces(g, s) for s in 'rmb'}
        for c in sorted(set().union(*(set(p) for p, _ in st.values()))):
            base = ground[n][c]; assert base not in real, ('a crystal over a square that does something', n, c)
            kind = {'r': 0, 'b': 1}.get(g['walls'].get(c), 2)
            key = (base,) + tuple((tuple(sorted(p.get(c, {}).items())), c in t and c not in g['walls'] and c not in g['hearts']) for p, t in (st[s] for s in 'rmb'))
            groups[kind].setdefault(key, []).append((n, c))
    labels, at = {}, {}
    for kind in (0, 1, 2):
        labels[kind] = 512 + len(k.meta)
        for key, places in groups[kind].items():
            lo, hi = k.layers(key[0]); flat = [[hi[y][x] or lo[y][x] for x in range(16)] for y in range(16)]; first = 512 + len(k.meta)
            for px, over in key[1:]:
                top = [[0] * 16 for _ in range(16)]
                for (x, y), v in px: top[y][x] = v
                rough = ACTS['rough'] if key[0] == ROUGH and kind == 2 else 0
                if px: k.add(flat, top, rough | (0 if over else 0x1000))
                else: k.add(lo, hi, rough | 0x1000 * any(map(any, hi)))
            for p in places: at[p] = first
    labels[3] = 512 + len(k.meta)
    for n, g in rooms.items():
        v = []
        for y in range(g['h']):
            for x in range(g['w']):
                p = (x, y); c = ground[n][p]; i = at.get((n, p)) or plain(c)
                shut = p not in g['floor'] or p in g['ledges'] or p in g['hearts'] or p in g['rocks'] or g['walls'].get(p) == 'b'
                v.append(i if c == DOOR else i | 0x400 if shut and p not in g['walls'] else i | 0x400 * shut | 0x3000)
        out[n] = v
    return k, out, labels, rooms


def install():
    import hashlib, json, struct
    k, out, labels, rooms = build(); h = lambda b: hashlib.sha1(b).hexdigest()
    print(len(k.tiles), 'tiles of 512,', len(k.meta), 'metatiles of 512', labels); assert len(k.tiles) <= 512 and len(k.meta) <= 512
    log = os.path.join(ROOT, 'dev_scripts', 'tiksi', 'installed_maps.json'); had = json.load(open(log)); d = lambda n: os.path.join(ROOT, 'data', 'layouts', n)
    raw = {f'GavaniPath_Room{n}': struct.pack('<%dH' % len(v), *v) for n, v in out.items()}
    for n, b in raw.items():
        f = d(n) + '/map.bin'
        if os.path.exists(f) and h(open(f, 'rb').read()) not in (had.get(n), h(b)): sys.exit(n + ' was edited since it was last written, so nothing was changed')
    for n, b in raw.items():
        os.makedirs(d(n), exist_ok=True); open(d(n) + '/map.bin', 'wb').write(b); open(d(n) + '/border.bin', 'wb').write(struct.pack('<4H', *[0x600] * 4)); had[n] = h(b)
    json.dump(had, open(log, 'w'), indent=1)
    t = os.path.join(ROOT, 'data', 'tilesets', 'secondary', 'gavani_path'); cave = os.path.join(ROOT, 'data', 'tilesets', 'secondary', 'cave'); os.makedirs(t + '/palettes', exist_ok=True)
    for i in range(16): open(f'{t}/palettes/{i:02}.pal', 'wb').write(open(f'{cave}/palettes/{i:02}.pal', 'rb').read())
    rows = -(-len(k.tiles) // 16); im = Image.new('P', (128, rows * 8)); px = im.load()
    for i, q in enumerate(k.tiles):
        for y in range(8):
            for x in range(8): px[i % 16 * 8 + x, i // 16 * 8 + y] = q[y][x]
    im.putpalette([v for c in k.src.pal(7) for v in c]); im.save(t + '/tiles.png', bits=4)
    open(t + '/metatiles.bin', 'wb').write(b''.join(struct.pack('<8H', *m) for m, _ in k.meta)); open(t + '/metatile_attributes.bin', 'wb').write(struct.pack('<%dH' % len(k.meta), *(a for _, a in k.meta)))
    print('labels: red walls 0x%X, blue walls 0x%X, seen only 0x%X, end 0x%X' % tuple(labels[i] for i in range(4)))


def installed():
    """what the game sees: {room: dict(w, h, id, shut, act, hearts, warps, solid)} read from map.bin, map.json and the tileset"""
    import json, struct
    at = tsio.Tileset('secondary/gavani_path').attrs; out = {}
    for n in ROOMS:
        l, v = layout(f'GavaniPath_Room{n}'); m = maps(f'GavaniPath_Room{n}'); w = l['width']; q = {(i % w, i // w): c for i, c in enumerate(v)}
        out[n] = dict(w=w, h=l['height'], id={p: c & 1023 for p, c in q.items()}, shut={p for p, c in q.items() if c >> 10 & 3}, act={p: at[(c & 1023) - 512] & 255 for p, c in q.items()},
                      hearts={(b['x'], b['y']): 'r' if 'Red' in b['script'] else 'b' for b in m['bg_events'] if 'Crystal' in b.get('script', '')},
                      warps=[(a['x'], a['y']) for a in m['warp_events']], solid={(o['x'], o['y']) for o in m['object_events']})
    return out


def walk(q, labels=(0x21A, 0x250, 0x27A)):
    """moves between (room, square, colour down), as the game plays them"""
    def go(s):
        n, (x, y), o = s; g = q[n]
        for dx, dy in ((0, -1), (0, 1), (-1, 0), (1, 0)):
            p = (x + dx, y + dy)
            if (x, y) == g['warps'][0] and dy == 1:
                yield (n - 1, (g2 := q[n - 1]['warps'][1])[:1] + (g2[1] + 1,), o) if n > 1 else 'out', 0
                continue
            if p == g['warps'][1] and dy == -1: yield (n + 1, q[n + 1]['warps'][0], o) if n < 3 else 'Regieleki', 0; continue
            if p in g['hearts']:
                if g['hearts'][p] != o: yield (n, (x, y), g['hearts'][p]), 1
                continue
            if p not in g['id'] or p in g['solid']: continue
            if g['act'][p] == ACTS['ledge']:
                if dy == 1: yield (n, (x, y + 2), o), 0
                continue
            i = g['id'][p]; wall = 'r' if labels[0] <= i < labels[1] else 'b' if labels[1] <= i < labels[2] else None
            if (wall == o) if wall else p not in g['shut']: yield (n, p, o), 0
    return go


def prove():
    q = installed(); go = walk(q); seen, todo, back = set(), [(1, q[1]['warps'][0], 'r'), (1, q[1]['warps'][0], 'b')], {}; seen |= set(todo)
    for s in todo:
        for t, _ in go(s) if isinstance(s, tuple) else ():
            back.setdefault(t, []).append(s)
            if t not in seen: seen.add(t); todo.append(t)
    for end in ('out', 'Regieleki'):
        ok = {end}; todo = [end]
        for t in todo:
            for s in back.get(t, ()):
                if s not in ok: ok.add(s); todo.append(s)
        stuck = [s for s in seen - ok if isinstance(s, tuple)]; assert end in seen and not stuck, (end, 'cannot be reached from', stuck[:5])
    for n, g in q.items():
        for a in g['hearts']:
            for p, i in g['id'].items(): assert not (0x21A <= i < 0x27A and abs(p[0] - a[0]) + abs(p[1] - a[1]) < 3), ('a wall within two squares of a crystal', n, a, p)
        feet = {p for m, p, _ in (s for s in seen if isinstance(s, tuple)) if m == n}
        print('room', n, len(feet), 'squares walked,', 'all items and people in reach:', all(any((x + i, y + j) in feet for i, j in ((1, 0), (-1, 0), (0, 1), (0, -1))) for x, y in g['solid']))
    print('nobody can be trapped: the way out and Regieleki can be reached from all', len(seen) - 2, 'states')


if __name__ == '__main__':
    install() if '--install' in sys.argv else prove() if '--check' in sys.argv else sheets()
