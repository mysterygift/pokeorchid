"""Mt. Drake's 2F, 3F and 4F (phase 9), in the violet rock of drake.py. 2F is about its falls, 3F about its boulders and 4F about its climbs.

More letters than drake.py's: '=' and '%' are floor and rough floor two steps up, 'W' falling water, 'h' handholds, '<' a ledge to hop down westwards, 'k' floor where `search` may put loose rock and boulders.

usage: .venv/bin/python -B dev_scripts/tiksi/upper.py <folder>                        draws the three floors and checks them
       .venv/bin/python -B dev_scripts/tiksi/upper.py --search <seconds>              looks for 3F's boulders
       .venv/bin/python -B dev_scripts/tiksi/upper.py --install
"""
import random, sys, time
from drake import *
from ferrum import Puzzle, DIRS

LEDGE = 0x23A


class Terrace(Room):
    """a Room with floor at three heights, and falls"""
    def __init__(s, text, skin, seed=1):
        super().__init__(text, skin, seed); two = lambda x, y: 0 <= x < s.w and 0 <= y < s.h and s.rows[y][x] in '=%'
        s.two = {(x, y) for y in range(s.h) for x in range(s.w) if two(x, y) or s.rows[y][x].isalpha() and s.rows[y][x] not in 'hWk' and sum(two(x + i, y + j) for i, j in DIRS) >= 2}
        near = lambda x, y: any((x + i, y + j) in s.two for i in (-1, 0, 1) for j in (-1, 0, 1, 2))
        for y in range(s.h - 1, -1, -1):
            for x in range(s.w):
                c = s.rows[y][x]
                if (x, y) in s.two: s.ht[y][x] = 2
                elif c == '#': s.ht[y][x] = 4 if near(x, y) else 2 if y == s.h - 1 else min(2, max(0, s.ht[y + 1][x]) + 1)
                elif c == 'W': s.ht[y][x] = 2
        for x, y in s.find('h'): s.ht[y][x] = s.ht[y][x + 1] if s.rows[y][x + 1] != '#' else s.ht[y][x - 1]
    def up(s, x, y): return s.rows[y][x] not in 'hWk=%<' and super().up(x, y)


def build(text, seed):
    r = Terrace(text, SKIN['brown'], seed); r.scatter = 0; N = D.names
    for x, y in r.find('h'): r.put(x, y, N['handholds'], True)
    for x, y in r.find('h'):                                                                 # a worn gap in the rim: nobody can step up over a rim from behind
        if r.rows[y - 1][x] != 'h' and r.shape(x, y - 1) is not None: r.put(x, y - 1, r.k['floor'])
    W = set(r.find('W'))
    for x, y in W:
        r.put(x, y, N[f"{'top' if (x, y - 1) not in W else 'foot' if (x, y + 1) not in W else 'fall'} {'l' if (x - 1, y) not in W else 'r' if (x + 1, y) not in W else 'm'}"]); r.level[x, y] = 1
    for x, y in r.find('<'): r.put(x, y, LEDGE, True)
    for x, y in r.find('p'): pillar(r, x, y)
    for x, y in r.find('q'): stone(r, x, y)
    for x, y in r.find('r'): r.put(x, y, r.k['rock'][(x + y) % 2], True)
    for c, m in (('a', 'down'), ('U', 'up')):
        for x, y in r.find(c): r.put(x, y, r.k[m]); r.level[x, y] = 3
    for c in 'b': 
        for x, y in r.find(c): r.mat(x, y)
    for x, y in r.find('k') + (r.find('r') if 'k' in text else []):                          # no wild Pokemon while there are boulders to think about
        if r.shape(x, y) is None and (x, y) not in r.over: r.put(x, y, N['quiet'])
    for y in range(r.h):                                                                     # the second step's rough floor
        for x in range(r.w):
            if r.rows[y][x] == '%' and r.shape(x, y) is None: r.over.setdefault((x, y), r.k['rough'])
    return r


# a ladder down, U ladder up, b a way out, g grunts, t other trainers, n somebody to talk to, o item, i hidden item, p pillar, q standing stone, r loose rock
F2 = """
########################################
########################################
########################################
######.......#############........######
#####...U.....#########....q.......#####
####............####................####
####...,,...........~~~~~~~~........####
####..,,,,..g.....~~~~~~~~~~~~...o..####
#####..,,.......~~~~~~~~~~~~~~~~...#####
#####...............~~~~~~~~.......#####
######.....########~~~~~~~~~####..######
###################~~~~~~~~~~###########
#####################WWW################
#####################WWW################
#######....##########WWW#######....#####
######......######~~~~~~~~####.......###
#####........###~~~~~~~~~~~~##..,,,...##
#####..++++...~~~~~~~~~~~~~~~~.,,,,,..##
#####.+++++..~~~~~~~~~~~~~~~~~..,,,...##
#####.++i++..~~~~~~~~~~~~~~~~~........##
#####.+s++...~~~~~~~~~~~~~~~~...g.....##
######........~~~~~~~~~~~............###
######.........~~~~~~~~~.......+++++####
#####...,,,......~~~~~~.......++++h+####
####...,,,,,........~~......####....n.##
####....,,,................#####......##
####...a.......g.....r.....#####.o....##
#####....r.........#############......##
######.....###...################.b.####
########################################
########################################
########################################
"""

F3 = """
####################################
####################################
####################################
######......######.........#########
#####...,,...####...,,,,....########
####...,,,,.......,,,,,,,....#######
####...,,,,..g.....,,,,,...o.#######
#####...,,...####..........#########
#######...########....g...##########
#######...##########...#############
#######...##########...#############
#####kkkkkk######kkkkkkkkkkkkk######
####kkkkkkkkk####kkkkkkkkkkkkkk#####
####kkkkkkkkkk###kkkkkkkkkkkkkk#####
####kkkkkkkkkk###kkkkkkkkkkkkkk#####
####kkkkkkkkkk###kkkkkkkkkkkkkk#####
####kkkkkkkkkk####kkkkkkkkkkkkk#####
#####kkkkkkkk#####kkkkkkkkkkkkk#####
######kkkkkk#######kkkkkkkkkkk######
#######...############....##########
#######...############....##########
#####.......########.........#######
####..,,,,....####.<....U....,######
####.,,,,,,........<...g.....,,#####
####..,,,,...n.....<........,,,#####
####...a...........<.......i..######
#####.......#####.#####......#######
####################################
####################################
####################################
"""

F4 = """
##################################
##################################
##################################
######=====#########=====#########
#####==%%===#######==%%%===#######
####==%%%%===#####==%%%%%====#####
####==%%%%=======###==%%%=====####
####===%%=====o===##=======g===###
#####==============#===========###
#####======###===h=#==h===##====##
####+====h===##+++++++++++##====##
####++++++++##++++**++++++##%%==##
####+++**+++##++++***+++++##=%==##
####++****+++##+++**+++++###====##
####+++**+g++###+++o++++#####=####
####+++++++++####+++++++####===###
####+++h++++######++++######===###
####......,,......i........#=t=###
####.....,,,,....,,,...p...#===###
####......,,....,,,,,......#===###
#####............,,,......##===###
######..................####===###
#####...r.......#####.######=b=###
####.....,,....###################
####.a..,,,....###################
#####.........####################
######......######################
##################################
##################################
##################################
"""
NORTH = {2: ('U', 'a'), 3: ('U', 'a'), 4: ('b', 'a')}                                         # the way on, and the way in


def climbs(r, col):
    """square -> squares reached from it by climbing, falling or hopping"""
    o = {}; H = set(r.find('h'))
    for x, y in H:
        if (x, y - 1) in H: continue
        e = y
        while (x, e + 1) in H: e += 1
        o.setdefault((x, y - 1), []).append((x, e + 1)); o.setdefault((x, e + 1), []).append((x, y - 1))
    for x, y in r.find('<'): o.setdefault((x + 1, y), []).append((x - 1, y))
    return o


PICK3 = (  # loose rocks and boulders, for the two chambers. From `search`: 12 pushes and 17
    ([(4, 12), (5, 12), (5, 13), (5, 15), (6, 16), (6, 17), (7, 13), (7, 14), (7, 15), (8, 11), (8, 13), (8, 14), (8, 15), (9, 11), (9, 14), (9, 17), (10, 15), (10, 17), (11, 12), (11, 15), (11, 18), (12, 12), (12, 13), (13, 16)], [(8, 16), (9, 12), (10, 12)]),
    ([(17, 12), (17, 13), (17, 14), (17, 15), (18, 12), (18, 13), (18, 14), (18, 15), (18, 16), (18, 17), (19, 12), (19, 13), (19, 14), (19, 15), (19, 16), (19, 17), (19, 18), (20, 12), (20, 13), (20, 14), (20, 15), (20, 16), (21, 13), (21, 14), (21, 15), (21, 16), (21, 17), (22, 12), (22, 13), (22, 14), (22, 15), (22, 16), (23, 13), (23, 14), (23, 15), (23, 16), (24, 11), (24, 14), (24, 16), (24, 18), (25, 11), (25, 12), (25, 14), (25, 16), (25, 18), (26, 11), (26, 16), (27, 11), (27, 15), (27, 16), (28, 14), (28, 15), (28, 16), (28, 18), (29, 11), (29, 18), (30, 12), (30, 15)], [(25, 13), (27, 12), (28, 13), (30, 13)]))


class Push(Puzzle):
    """boulders that go one square at a time"""
    def slide(s, p, d, b, full):
        n = (p[0] + d[0], p[1] + d[1]); return None if n not in s.floor or n in s.rocks or n in b or n in s.stop else ('stop', n)


def chambers():
    rows = F3.strip('\n').split('\n'); K = {(x, y) for y, q in enumerate(rows) for x, c in enumerate(q) if c == 'k'}
    return (({p for p in K if p[0] < 16}, (8, 20), (8, 9)), ({p for p in K if p[0] > 16}, (21, 9), (24, 20)))


def near(g, way=3):
    """the chamber with a few squares of the passages either end of it"""
    K, a, b = g; out = set(K)
    for x, y in (a, b):
        for i in (-1, 0, 1):
            for j in range(-2, 3): out.add((x + i, y + j))
    return out


def search(secs, base=0):
    """starts from loose rock anywhere, and keeps every small change that makes the answer longer"""
    out = []
    for n, (B, R, most) in enumerate(((3, 22, 14), (4, 44, 26))):
        K, a, b = chambers()[n]; F = near(chambers()[n]); t = time.time(); q = random.Random(base * 10 + n); cells = sorted(p for p in K if abs(p[0] - a[0]) + abs(p[1] - a[1]) > 2 and abs(p[0] - b[0]) + abs(p[1] - b[1]) > 1); top = None
        def score(rocks, bs):
            z = Push(F, rocks, (), (), bs, a, b); whole = z.region(a, frozenset(), frozenset())
            if b not in whole or len(whole) < (len(F) - len(rocks)) * .8 or not set(bs) <= whole: return None
            z.rocks |= F - whole; r = z.solve(1500)
            if not r or not r[3] or r[0] > most: return None
            return r[0] + .5 * sum(x[1] != y[1] for x, y in zip(r[1], r[1][1:])) + .5 * len({tuple(m[0]) for m in r[1]}), z, r
        while time.time() - t < secs:
            now = None
            while not now and time.time() - t < secs:
                c = q.sample(cells, R + B); rocks, bs = set(c[:R]), set(c[R:]); now = score(rocks, bs)
            fails = 0
            while fails < 250 and time.time() - t < secs:
                r2, b2 = set(rocks), set(bs); free = [p for p in cells if p not in r2 and p not in b2]
                for _ in range(q.choice((1, 1, 2))):
                    s = r2 if q.random() < .6 else b2; s.discard(q.choice(sorted(s))); s.add(q.choice([p for p in free if p not in r2 and p not in b2]))
                new = score(r2, b2)
                if new and new[0] >= now[0]: fails = fails + 1 if new[0] == now[0] else 0; rocks, bs, now = r2, b2, new
                else: fails += 1
            if now and (not top or now[0] > top[0]): top = now
        if top: print(n, top[0], 'pushes', top[2][0], 'states', top[2][2]); out.append((top[0], sorted(top[1].rocks & K), sorted(top[1].boulders)))
    for n, o in enumerate(out): print('FOUND', n, o)


def floors():
    o = {}
    for n, t in ((2, F2), (3, F3), (4, F4)):
        rows = [list(q) for q in t.strip('\n').split('\n')]
        for c, b in PICK3 if n == 3 else ():
            for x, y in c: rows[y][x] = 'r'
        if n == 3:                                                                           # loose rock with nothing but rock round it is solid rock
            hard = lambda x, y: rows[y][x] in 'r#'; deep = {(x, y) for y in range(10, 19) for x in range(4, 32) if rows[y][x] == 'r' and all(hard(x + i, y + j) for i in (-1, 0, 1) for j in (-1, 0, 1))}
            solid = lambda x, y: rows[y][x] == '#' or (x, y) in deep
            while True:
                thin = {(x, y) for x, y in deep if not any(all(solid(x + i + a, y + j + b) for i in (0, 1) for j in (0, 1)) for a in (-1, 0) for b in (-1, 0))}
                if not thin: break
                deep -= thin
            for x, y in deep: rows[y][x] = '#'
        r = build('\n'.join(''.join(q) for q in rows), n); r.boulders = [p for c, b in PICK3 for p in b] if n == 3 else []; o[n] = r
    return o


def check(n, r, ids, col):
    X = climbs(r, col); up, down = NORTH[n]; foot = r.reach(col, r.one(down)); wet = r.reach(col, r.one(down), True, X)
    print(f'{n}F', r.w, 'x', r.h, 'on foot', len(foot), 'the way on by foot', r.one(up) in foot, 'with everything', r.one(up) in wet, {c: [p in wet for p in r.find(c)] for c in 'bgtnoi' if r.find(c)})
    if n == 3:                                                                               # the boulders in their places: solvable, and the way back out stays open whatever is pushed where
        F = {(x, y) for y in range(r.h) for x in range(r.w) if col[y][x] == (0, 3) and r.ch(x, y) != 'r'}
        for (K, a, b), (c, bs) in zip(chambers(), PICK3):
            z = Push(near((K, a, b)) & F, (), (), (), bs, a, b); q = z.solve(9000); assert q and q[3], 'the boulders can shut you in'; print('   boulders', len(bs), 'pushes', q[0])
            assert not any(p in z.region(a, z.boulders, frozenset()) for p in [b]), 'no need to push anything'
    return wet


def main():
    if '--search' in sys.argv: return search(int(sys.argv[2]), int(sys.argv[3]) if len(sys.argv) > 3 else 0)
    R = floors()
    for n, r in R.items():
        ids, col = r.cells(); check(n, r, ids, col)
        if '--install' in sys.argv: write_map(f'MtDrake_{n}F', ids, col, [r.k['floor'] | 1 << 10] * 4); continue
        who = [('people/team_aqua/aqua_member_' + 'mf'[k % 2], x, y) for k, (x, y) in enumerate(r.find('g') + r.find('t'))] + [('misc/pushable_boulder', x, y) for x, y in r.boulders]
        picture(D.view(), ids, [('brendan/walking', *r.one('a'), 1)], who).save(f'{sys.argv[1]}/drake{n}f.png')


if __name__ == '__main__': main()
