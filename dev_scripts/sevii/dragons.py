"""Lance's Gym, Nine Island: the rules of the Quiet Walk (S9), and the proof that it can be walked.

Three stretches of hall, eight rows each, with stairs between them. Some dragons sleep on the path for good. The others wake up, look one way and then
another, and go back to sleep. One that's awake sees along its row or column as far as the first thing in the way. Being seen puts the player back at
the bottom of that stretch. src/sevii_gyms.c (SeviiQuietWalk) has the same table and the same rules. Time goes in beats of 16 frames: one step.

'.' floor, 'W' a low wall, 'C' a column's foot, 'z' a sleeper, letters the ones that wake.
usage: .venv/bin/python -B dev_scripts/sevii/dragons.py
"""
PERIOD = 24                                                            # every dragon goes round in this many beats, so a stretch always repeats
U, D, L, R = (0, -1), (0, 1), (-1, 0), (1, 0)
ROWS = [                                                               # from the top of the hall down: stretches 3, 2 and 1
    (10, ['.............',
          'WWWW.....WWWW',
          'F...........G',
          '..CC.....CC..',
          '.....WzW.....',
          '.............',
          'z.....E.....z',
          '.............'], (9, 11), (5, 7)),
    (20, ['C............',
          '.............',
          'WWWWWWWWWW...',
          '............H',
          '...W...W...WW',
          '.WWWWWWWWWWWW',
          '.....z....z..',
          '.............'], (1, 3), (9, 11)),
    (30, ['.............',
          'WW.......WW..',
          '............B',
          '..CC....z....',
          '.............',
          'A......CC....',
          'W.z.......z.W',
          '.............'], (5, 7), (1, 3))]                             # (first row on the map, rows, columns you come in by, columns you leave by)
# who, facing at first, and (way, beats) from the start of the round; asleep for the rest
WAKERS = {'A': (R, 0, [(R, 7), (D, 4)]), 'B': (L, 12, [(L, 7), (D, 4)]),
          'H': (L, 0, [(L, 9)]), 'D': (R, 8, [(R, 8), (D, 4)]),
          'E': (L, 4, [(L, 5), (R, 5)]), 'F': (R, 0, [(R, 7), (D, 3)]), 'G': (L, 10, [(L, 7), (D, 3)])}
ROWS[1][1][0] = 'D............'


def look(who, t):
    """which way this one is looking at beat t, or None"""
    _, start, seq = WAKERS[who]; t = (t - start) % PERIOD
    for way, n in seq:
        if t < n: return way
        t -= n


def seen(rows, t):
    out = set()
    for y, r in enumerate(rows):
        for x, v in enumerate(r):
            if v not in WAKERS: continue
            w = look(v, t)
            if not w: continue
            a, b = x + w[0], y + w[1]
            while 0 <= a < 13 and 0 <= b < len(rows) and rows[b][a] == '.': out.add((a, b)); a += w[0]; b += w[1]
    return out


def walk(rows, into, out, slack=1):
    """beats from the stairs below to the stairs above, from the worst moment to set off, or None. slack: how many beats early or late each step can be"""
    S = [seen(rows, t) for t in range(PERIOD)]; assert not any(y >= len(rows) - 1 for s in S for _, y in s), 'the bottom row has to be safe'
    ok = lambda p, t: all(p not in S[(t + k) % PERIOD] for k in range(-slack, slack + 2))             # noqa: E731
    worst = 0
    for t0 in range(PERIOD):
        now = {(x, 7) for x in range(into[0], into[1] + 1)}; done = {(p, t0) for p in now}; n = 0
        while now:
            if any(y == 0 and out[0] <= x <= out[1] for x, y in now): break
            n += 1; nxt = set()
            for x, y in now:
                for a, b in ((x, y), (x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
                    if 0 <= a < 13 and 0 <= b < 8 and rows[b][a] == '.' and ok((a, b), t0 + n) and ((a, b), (t0 + n) % PERIOD) not in done: done.add(((a, b), (t0 + n) % PERIOD)); nxt.add((a, b))
            now = nxt
        if not now: return None
        worst = max(worst, n)
    return worst


def blind(rows, into, out):
    """whether there's a way through that nobody ever looks at. There mustn't be"""
    S = set().union(*(seen(rows, t) for t in range(PERIOD))); q = [(x, 7) for x in range(into[0], into[1] + 1)]; got = set(q)
    while q:
        x, y = q.pop()
        for p in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
            if 0 <= p[0] < 13 and 0 <= p[1] < 8 and rows[p[1]][p[0]] == '.' and p not in S and p not in got: got.add(p); q.append(p)
    return any(y == 0 and out[0] <= x <= out[1] for x, y in got)


def check():
    for top, rows, into, out in ROWS:
        assert all(len(r) == 13 for r in rows) and len(rows) == 8
        a, b, c = walk(rows, into, out, 0), walk(rows, into, out, 1), walk(rows, into, out, 2); print('stretch at row', top, ': beats at worst', a, 'with a step to spare', b, 'with two', c, '| a blind way:', blind(rows, into, out)); assert b and not blind(rows, into, out)


if __name__ == '__main__': check()
