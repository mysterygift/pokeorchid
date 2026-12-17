"""Two of the eight Gyms: Lostelle's Mirror Hall and Crag's Boulder Floors. The rules and the solvers are in puzzles.py.

usage: .venv/bin/python -B dev_scripts/sevii/gyms.py
"""
import random
from sv import *
import puzzles as Z

ROOM1 = ['#a..|...#', '....|..b#', '....|...#', '..##|..##', '....|...#', '....|..#.', '....|.#..']
ROOM2 = ['.#..|##..', '#...|.b#.', '#a#.|....', '#..#|..#.', '#...|...#', '.#..|....', '.##.|....']
STONES = ['...........', '.#...S...#.', '....#......', '..#.....#..', '...........', '.#...#.....', '.........#.', '...........']


def tint(im, box, to=(120, 168, 224), k=.28):
    a = im.crop(box).convert('RGB'); b = Image.blend(a, Image.new('RGB', a.size, to), k); im.paste(Image.eval(b, lambda v: min(248, v // 8 * 8)), box)


def stand(d, x, y):
    """a standing mirror on cell x, y"""
    px, py = x * 16, y * 16
    d.ellipse((px + 2, py + 11, px + 15, py + 16), fill=(144, 136, 160))
    d.rounded_rectangle((px + 1, py - 8, px + 14, py + 13), 5, fill=(248, 144, 88), outline=(152, 72, 56))
    d.rounded_rectangle((px + 4, py - 5, px + 11, py + 10), 3, fill=(168, 216, 240)); d.line((px + 5, py + 4, px + 9, py - 3), fill=(232, 248, 248)); d.line((px + 6, py + 6, px + 10, py - 1), fill=(232, 248, 248))
    d.line((px + 2, py + 13, px + 4, py + 14), fill=(152, 72, 56)); d.line((px + 11, py + 14, px + 13, py + 13), fill=(152, 72, 56))


def pane(d, x, y0, y1):
    """the glass wall down the middle"""
    px = x * 16
    d.rectangle((px + 4, y0 * 16 - 8, px + 11, y1 * 16 + 11), fill=(168, 216, 240)); d.line((px + 4, y0 * 16 - 8, px + 4, y1 * 16 + 11), fill=(232, 248, 248)); d.line((px + 11, y0 * 16 - 8, px + 11, y1 * 16 + 11), fill=(88, 136, 192))
    d.rectangle((px + 4, y1 * 16 + 12, px + 11, y1 * 16 + 15), fill=(88, 136, 192))
    for y in range(y0 * 16, y1 * 16, 22): d.line((px + 6, y + 8, px + 9, y + 2), fill=(232, 248, 248))


def mirror_hall():
    T = Tiles('mossdeep_gym', 'building'); F, CAP, WALL = (0x20A, 0x203), 0x20E, 0x216
    plan = ['cap', 'wall', 'top', 'top', 'top', 'land', 'cap', 'wall'] + ['r2'] * 7 + ['land', 'cap', 'wall'] + ['r1'] * 7 + ['land', 'cap', 'wall'] + ['hall'] * 3
    g = []
    for y, k in enumerate(plan):
        r = [CAP if k == 'cap' else WALL if k == 'wall' else 0x20A] * 11
        if k in ('cap', 'wall') and y > 1: r[4] = 0x20A
        g.append(r)
    stamp(g, 4, 1, [[0x228, 0x229], ]); stamp(g, 3, 2, [[0x218, 0x219, 0x21A, 0x21B], [0x220, 0x221, 0x222, 0x223]])
    stamp(g, 2, len(g) - 3, [[0x204], [0x20C]]); stamp(g, 8, len(g) - 3, [[0x204], [0x20C]]); stamp(g, 5, len(g) - 1, [[0x006, 0x007]])
    im = draw(g, T).convert('RGB'); d = ImageDraw.Draw(im)
    ys = {'r2': plan.index('r2'), 'r1': plan.index('r1')}
    for k, room in (('r2', ROOM2), ('r1', ROOM1)):
        for j, r in enumerate(room):
            for i, v in enumerate(r):
                if v in 'ab': im.paste(T.img(0x25D if k == 'r1' else 0x254).convert('RGB'), ((i + 1) * 16, (ys[k] + j) * 16))
        tint(im, (6 * 16, ys[k] * 16, 11 * 16, (ys[k] + 7) * 16)); d = ImageDraw.Draw(im)
        for j, r in enumerate(room):
            for i, v in enumerate(r):
                if v == '#': stand(d, i + 1, ys[k] + j)
        for x in (0, 10):
            for j in range(7): d.rectangle((x * 16, (ys[k] + j) * 16, x * 16 + 15, (ys[k] + j) * 16 + 15), fill=(0, 0, 0))
        pane(d, 5, ys[k], ys[k] + 6)
    # the far door is still shut
    y = ys['r2'] - 2; d.rectangle((4 * 16, y * 16, 4 * 16 + 15, y * 16 + 31), fill=(88, 136, 192)); d.rectangle((4 * 16 + 1, y * 16 + 2, 4 * 16 + 14, y * 16 + 29), fill=(168, 216, 240)); d.line((4 * 16 + 4, y * 16 + 20, 4 * 16 + 11, y * 16 + 8), fill=(232, 248, 248))
    def refl(name, x, y, f):
        a = Image.new('RGBA', (16, 32)); s = Image.new('RGBA', im.size); person(s, name, 1, 2, f); a = s.crop((16, 16, 32, 48)).transpose(Image.FLIP_LEFT_RIGHT)
        b = Image.blend(a.convert('RGB'), Image.new('RGB', a.size, (120, 168, 224)), .4); im.paste(b, (x * 16, y * 16 - 16), a.getchannel('A'))
    person(im, 'brendan/walking', 4, ys['r1'] + 4, 1); refl('brendan/walking', 6, ys['r1'] + 4, 1)
    person(im, 'psychic_m', 2, ys['r1'] - 3, 0); person(im, 'hex_maniac', 8, ys['r2'] - 3, 0); person(im, 'lass', 5, 3, 0); person(im, 'gentleman', 7, len(g) - 2, 0)
    return im.crop((16, 0, 160, im.height)), ys


def shell(w, h, T, door=True):
    g = [[0x219] * (w + 2), [0x21B] + [0x219] * w + [0x21C]] + [[0x212] + [0x211] * w + [0x210] for _ in range(h)] + [[0x223] + [0x209] * (w + 1)]
    if door: g[h + 1][w // 2 + 1] = 0x23C
    return g


# Crag's first pair of floors (puzzles.find_boulders, seed 2): the upper one, the lower one, and where the boulders start
UPPER = ['.........#.', '#.....#.##.', '........O..', '#...#..O...', '..#O.#.#.#.', '.....##....', '.........#.', '.#.......#.']
LOWER = ['#...#...#..', '...S......#', '....S.#....', '...#..#..#.', '..#.......#', '....#......', '...#..#....', '..#...#.#..']
START, AT = ((1, 2), (2, 5)), (5, 7)


def prop(im, f, x, y):
    s = Image.open(os.path.join(ROOT, 'graphics/object_events/pics/misc', f)).crop((0, 0, 16, 16)); pal = [tuple(map(int, l.split())) for l in open(os.path.join(ROOT, 'graphics/object_events/palettes/npc_1.pal')).read().split('\n')[3:19]]; q = im.load()
    for j in range(16):
        for i in range(16):
            v = s.getpixel((i, j)) & 15
            if v: q[x * 16 + i, y * 16 + j] = pal[v]


def hole(im, x, y):
    """the Dotted Hole's own hole, in the cave's colours"""
    a = Tiles('navel_rock').img(0x206).convert('RGB'); f = Tiles('cave').img(0x211).convert('RGB'); b = f.copy()
    for j in range(16):
        for i in range(16):
            c = a.getpixel((i, j)); v = sum(c) / 3
            if v < 60: b.putpixel((i, j), (32, 24, 32))
            elif v < 130: b.putpixel((i, j), (96, 64, 56))
            elif v < 175: b.putpixel((i, j), (136, 104, 80))
    im.paste(b, (x * 16, y * 16))


def switch(im, x, y):
    d = ImageDraw.Draw(im); x, y = x * 16, y * 16
    d.rounded_rectangle((x + 1, y + 2, x + 14, y + 14), 2, fill=(96, 72, 64), outline=(64, 48, 48)); d.rounded_rectangle((x + 3, y + 3, x + 12, y + 11), 2, fill=(200, 184, 160), outline=(136, 104, 80)); d.line((x + 4, y + 4, x + 11, y + 4), fill=(232, 224, 200))


def floor(rows, stones, at, who, below=None, door=False):
    T = Tiles('cave'); g = shell(11, 8, T, door); r = random.Random(5)
    for y in range(2, 10):
        for x in range(1, 12):
            if r.random() < .22: g[y][x] = 0x201
    im = draw(g, T).convert('RGB')
    for y, row in enumerate(rows):
        for x, v in enumerate(row):
            if v == '#': im.paste(T.img(0x202 if (x + y) % 2 else 0x203).convert('RGB'), ((x + 1) * 16, (y + 2) * 16))
            if v == 'O': hole(im, x + 1, y + 2)
            if v == 'S': switch(im, x + 1, y + 2)
    for x, y in stones: prop(im, 'pushable_boulder.png', x + 1, y + 2)
    for n, x, y, f in who: person(im, n, x + 1, y + 2, f)
    return im


if __name__ == '__main__':
    a, b = Z.mirror(ROOM1), Z.mirror(ROOM2); print('mirror', len(a[0]), a, len(b[0]), b)
    from itertools import combinations
    sw = frozenset((x, y) for y, r in enumerate(LOWER) for x, v in enumerate(r) if v == 'S'); hs = [(x, y) for y, r in enumerate(UPPER) for x, v in enumerate(r) if v == 'O']
    ways = {p: Z.boulders(LOWER, p, AT, lambda q, f: q == sw, 10 ** 6) for p in combinations(hs, 2)}; good = [p for p in ways if ways[p]]; assert len(good) == 1, good
    up = Z.boulders(UPPER, START, AT, lambda q, f: f == frozenset(good[0]), 10 ** 6); low = ways[good[0]]; print('boulders', len(up), len(low), good)
    i, ys = mirror_hall(); K = 3; i = i.resize((i.width * K, i.height * K), 0); o = Image.new('RGB', (i.width + 860, i.height + 170), BG); d = ImageDraw.Draw(o)
    d.text((30, 22), "Lostelle's Gym, Two Island: the Mirror Hall", font=font(40, True), fill=INK); d.text((30, 76), 'Psychic type, Mirage Badge. Mossdeep Gym tiles. The glass wall and the standing mirrors are the only new ones.', font=font(22), fill=SOFT)
    o.paste(i, (30, 130)); x = i.width + 60
    for n, (cx, cy) in enumerate(((3.5, 25.6), (6.3, ys['r1'] + 2.2), (1.8, ys['r1'] - .2), (3.5, ys['r2'] - 2), (5.2, 1.6)), 1): pin(d, 30 + int(cx * 16 * K), 130 + int(cy * 16 * K), n)
    y = notes(d, x, 140, 760, (
        (1, 'Your reflection walks with you', 'Step into a room and somebody is behind the glass: you, the other way round. Go up and it goes up. Go left and it goes right.'),
        (2, "Its side isn't the same as yours", "The mirrors stand in different places. If one stops you, nothing moves. If one stops only your reflection, it stays behind while you walk on. Falling out of step on purpose is the whole puzzle."),
        (3, 'Two pads, at the same time', 'You on yours and your reflection on its own. Then the glass door slides open.'),
        (4, 'Two rooms, then Lostelle', f'The first takes {len(a[0])} steps at the least, the second {len(b[0])}. Both were solved by a program, which also shows that nobody can get stuck in either. A third could have a Trainer in the way.'),
        (5, 'Why a mirror', "As a child Lostelle followed a Hypno into Berry Forest. Nobody would ever be led off by something that looked like a friend again, so the Gym teaches people to watch what's on the other side."))) + 10
    d.text((x, y), 'New compared with Tosa and Tiksi', font=font(22, True), fill=GOLD)
    paragraph(d, x, y + 34, "Nothing in Tosa's Gyms or Tiksi's shrines moves two people at once. The game can already make somebody copy the player. It needs one more way of copying: left for right.", font(19), 760, SOFT, 1.25)
    o.save(os.path.join(OUT, 'gym_mirror_hall.png')); print(o.size)

    K = 4; a = floor(UPPER, START, AT, [('brendan/walking', 5, 7, 1), ('black_belt', 10, 6, 0)], door=True); b = floor(LOWER, good[0], AT, [('brendan/walking', 5, 6, 1), ('hiker', 9, 5, 0)])
    a, b = (i.resize((i.width * K, i.height * K), 0) for i in (a, b)); o = Image.new('RGB', (a.width * 2 + 90, a.height + 620), BG); d = ImageDraw.Draw(o)
    d.text((30, 22), "Crag's Gym, Seven Island: the Boulder Floors", font=font(44, True), fill=INK); d.text((30, 82), "Rock type, Monolith Badge. Strength boulders, like the Dotted Hole, Sevault Canyon and Mt. Ember's summit. Sevault Canyon's own cave tiles.", font=font(24), fill=SOFT)
    y = 170; X = 60 + a.width; d.text((30, y - 40), 'Upstairs', font=font(28, True), fill=GOLD); d.text((X, y - 40), 'Directly underneath', font=font(28, True), fill=GOLD); o.paste(a, (30, y)); o.paste(b, (X, y))
    for n, ox, (cx, cy) in ((1, 30, START[0]), (2, 30, good[0][0]), (3, X, good[0][1]), (4, X, sorted(sw)[0])): pin(d, int(ox + (cx + 2.1) * 16 * K), int(y + (cy + 2) * 16 * K), n)
    y += a.height + 24
    p = notes(d, 30, y, a.width, ((1, 'Two boulders, three holes', f'Push a boulder into a hole and it lands in the same place on the floor below. Upstairs takes {len(up)} pushes at the least.'),
                                  (2, 'One hole is the wrong one', "Only one pair of the three can be finished from. You can jump down a hole yourself to look first.")), 23)
    p2 = notes(d, X, y, a.width, ((3, 'They land where they fell', f'Downstairs takes {len(low)} pushes at the least. A solver checked both floors.'),
                                  (4, 'Both switches, and the wall opens', 'A boulder has to stay on each. If one gets stuck, leave and come back, and everything is where it started. Two pairs of floors, with a Trainer on each, and then Crag.')), 23)
    o = o.crop((0, 0, o.width, max(p, p2) + 16)); o.save(os.path.join(OUT, 'gym_boulders.png')); print(o.size)
