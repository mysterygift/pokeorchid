"""Two of the eight Gyms: Lostelle's Mirror Hall and Crag's Monoliths. The rules and the solvers are in puzzles.py.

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


RAMP = {'lit': (208, 200, 208), 'top': (176, 168, 184), 'mid': (136, 128, 152), 'dark': (96, 88, 112), 'ink': (64, 56, 80)}


def stone(d, s, k=1, ox=0, oy=0):
    """a monolith: upright, or lying one way or the other"""
    x, y, t = s; px, py = ox + x * 16, oy + y * 16; R = RAMP
    def box(x0, y0, x1, y1, face):                                    # the top, then the front below it
        d.rectangle((x0 + 2, y1 + face - 2, x1 + 3, y1 + face + 1), fill=(88, 64, 48))
        d.rounded_rectangle((x0, y0, x1, y1 + face), 2, fill=R['mid'], outline=R['ink']); d.rounded_rectangle((x0, y0, x1, y1), 2, fill=R['top'], outline=R['dark'])
        d.line((x0 + 2, y0 + 1, x1 - 2, y0 + 1), fill=R['lit']); d.line((x0 + 1, y0 + 2, x0 + 1, y1 - 2), fill=R['lit']); d.line((x1 - 1, y1 + 2, x1 - 1, y1 + face - 2), fill=R['dark'])
    if t == 'u':
        box(px + 1, py - 15, px + 14, py - 9, 23); d.line((px + 4, py - 3, px + 11, py - 3), fill=R['ink']); d.ellipse((px + 5, py + 1, px + 10, py + 6), outline=R['ink']); d.point((px + 7, py + 3), fill=R['ink']); d.line((px + 3, py - 6, px + 3, py + 10), fill=R['lit'])
    if t == 'h':
        box(px + 1, py + 1, px + 30, py + 9, 5); d.line((px + 9, py + 3, px + 9, py + 7), fill=R['dark']); d.ellipse((px + 14, py + 3, px + 19, py + 7), outline=R['dark'])
    if t == 'v':
        box(px + 1, py + 1, px + 14, py + 25, 5); d.line((px + 4, py + 8, px + 11, py + 8), fill=R['dark']); d.ellipse((px + 5, py + 13, px + 10, py + 18), outline=R['dark'])


def socket(d, x, y):
    px, py = x * 16, y * 16; d.rectangle((px, py, px + 15, py + 15), fill=(176, 144, 104), outline=(104, 72, 56)); d.rectangle((px + 2, py + 2, px + 13, py + 13), fill=(64, 48, 56)); d.line((px + 2, py + 13, px + 13, py + 13), fill=(120, 88, 72))


def shell(w, h, T, door=True):
    g = [[0x219] * (w + 2), [0x21B] + [0x219] * w + [0x21C]] + [[0x212] + [0x211] * w + [0x210] for _ in range(h)] + [[0x223] + [0x209] * (w + 1)]
    if door: g[h + 1][w // 2 + 1] = 0x23C
    return g


def monoliths(start, at):
    T = Tiles('cave'); w, h = 11, 8; g = shell(w, h, T)
    r = random.Random(3)
    for y in range(2, h + 2):
        for x in range(1, w + 1):
            if g[y][x] == 0x211 and r.random() < .3: g[y][x] = 0x201
    up = [[0x219] * 13, [0x21B] + [0x219] * 11 + [0x21C]] + [[0x212] + [0x211] * 11 + [0x210] for _ in range(4)]
    n = len(up); g = up + [[0x212] + [0x219] * 11 + [0x210], [0x212] + [0x219] * 11 + [0x210]] + g[2:]; y0 = n + 2
    im = draw(g, T).convert('RGB')
    for y, row in enumerate(STONES):
        for x, v in enumerate(row):
            if v == '#': im.paste(T.img(0x202 if (x + y) % 2 else 0x203).convert('RGB'), ((x + 1) * 16, (y + y0) * 16))
    d = ImageDraw.Draw(im); X = 6
    d.rectangle((X * 16 - 1, n * 16, X * 16 + 16, n * 16 + 31), fill=(64, 56, 80)); d.rectangle((X * 16 + 1, n * 16 + 2, X * 16 + 14, n * 16 + 31), fill=RAMP['mid']); d.line((X * 16 + 7, n * 16 + 3, X * 16 + 7, n * 16 + 31), fill=RAMP['ink']); d.line((X * 16 + 1, n * 16 + 2, X * 16 + 14, n * 16 + 2), fill=RAMP['lit'])
    for y, row in enumerate(STONES):
        for x, v in enumerate(row):
            if v == 'S': socket(d, x + 1, y + y0)
    for sx in (2, 4, 8, 10): stone(d, (sx, 3, 'u'))
    stone(d, (start[0] + 1, start[1] + y0, 'u'))
    person(im, 'hiker', 6, 3, 0); person(im, 'ruin_maniac' if os.path.exists(os.path.join(PEOPLE, 'ruin_maniac.png')) else 'black_belt', 2, y0 + 5, 0); person(im, 'brendan/walking', at[0] + 1, at[1] + y0, 1)
    return im


def walker(im, x, y, f):
    """the player; f 2 is facing right"""
    if f != 2: return person(im, 'brendan/walking', x, y, f)
    a = Image.new('RGBA', (48, 48)); person(a, 'brendan/walking', 1, 2, 2); a = a.transpose(Image.FLIP_LEFT_RIGHT); im.paste(a, ((x - 1) * 16, (y - 2) * 16), a)


def steps():
    """how a stone moves, in four small pictures"""
    T = Tiles('cave'); out = []
    for s, p, f in (((2, 4, 'u'), (2, 5), 1), ((2, 2, 'v'), (2, 4), 1), ((3, 2, 'v'), (2, 3), 2), ((3, 1, 'u'), (3, 2), 1)):
        g = [[0x211] * 6 for _ in range(6)]; im = draw(g, T).convert('RGB'); d = ImageDraw.Draw(im); stone(d, s); walker(im, p[0], p[1], f); out.append(im)
    return out


if __name__ == '__main__':
    a, b = Z.mirror(ROOM1), Z.mirror(ROOM2); print('mirror', len(a[0]), a, len(b[0]), b)
    best = None
    r = random.Random(11)
    for _ in range(400):
        st = (r.randrange(2, 9), r.randrange(3, 7), 'u')
        if STONES[st[1]][st[0]] == '#': continue
        m = Z.monolith(STONES, st, (5, 7))
        if m and (best is None or len(m[0]) > len(best[1][0])): best = (st, m)
    print('stones', best and (best[0], len(best[1][0])))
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

    j = monoliths(best[0], (5, 7)); K = 4; j = j.resize((j.width * K, j.height * K), 0); o = Image.new('RGB', (j.width + 900, j.height + 170), BG); d = ImageDraw.Draw(o)
    d.text((30, 22), "Crag's Gym, Seven Island: the Monoliths", font=font(40, True), fill=INK); d.text((30, 76), 'Rock type (to be confirmed), Monolith Badge. The caves already under Sevault Canyon. The stone, its socket and the door are new.', font=font(22), fill=SOFT)
    o.paste(j, (30, 130)); x = j.width + 60; q = steps(); y = 134
    for n, (k, t) in enumerate(zip(q, ('Stand here and push', 'It falls away from you', 'On its side, it rolls', 'On its end, it stands'))):
        o.paste(k.resize((192, 192), 0), (x + n * 204, y)); d.text((x + n * 204, y + 198), t, font=font(18, True), fill=GOLD)
    y = notes(d, x, y + 244, 810, (
        (1, 'A stone twice as tall as it is wide', 'It never slides. Pushed while standing it topples over, and takes up two squares. Pushed on its end it stands up again. Pushed along its side it rolls.'),
        (2, 'It has to finish upright, in the socket', f"This room takes {len(best[1][0])} pushes at the least. The rocks decide where the stone can fall, and where you can stand to push it."),
        (3, 'It can go wrong, and that is all right', 'Unlike the mirrors, a stone can end up against a wall. Walk out and back in, and it stands where it started.'),
        (4, 'Three rooms, then Crag', "One stone, then two, then two that get in each other's way. One Trainer in each. Only this room is drawn and solved so far.")))
    d.text((x, y + 6), "Not another boulder puzzle", font=font(22, True), fill=GOLD)
    paragraph(d, x, y + 40, "Tiksi's boulders slide, bridge or stop sand, and they're one square wide. This one is about which way up it is.", font(19), 800, SOFT, 1.25)
    for n, (cx, cy) in enumerate(((4.5, 12.1), (6.5, 8.6), (2.5, 14.9), (6.5, 1.7)), 1): pin(d, 30 + int(cx * 16 * K), 130 + int(cy * 16 * K), n)
    o.save(os.path.join(OUT, 'gym_monoliths.png')); print(o.size)
