"""W7: fit a drawn room into a secondary tileset's seven palettes (slots 6 to 12), for pack.py.

Each 8 x 8 quarter of a square has to find its colours in at most two palettes, one per layer: pack.py puts what one palette holds below
and the rest on top (a tile more). General's six palettes count, but can't take new colours. The rest are packed
first-fit, biggest first. While they don't fit, the two nearest colours (cheapest: pixels changed, times how far) are merged into one.

fit(im, room_for=15, slots=7, black=True) -> (image with colours merged, {slot: [16 colours]}, [(from, to, pixels)] merged)
"""
import os
import sys
import random
from collections import Counter

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, os.path.join(HERE, "..", "desalination_plant")]
import pack  # noqa: E402

c5 = pack.c5
up = lambda c: tuple(v << 3 | v >> 2 for v in c)
dist = lambda a, b: 3 * (a[0] - b[0]) ** 2 + 4 * (a[1] - b[1]) ** 2 + 2 * (a[2] - b[2]) ** 2


def general():
    return [frozenset(p) for p in list(pack.Pack({}).index.values())[:6]]


def quarters(im):
    px, W, H = im.load(), im.width, im.height
    out = Counter()
    for y in range(0, H, 8):
        for x in range(0, W, 8):
            s = frozenset(c5(px[i, j]) for j in range(y, y + 8) for i in range(x, x + 8) if px[i, j][3])
            if s:
                out[s] += 1
    return out


def first_fit(sets, room_for, slots, gen=(), alone=frozenset(), seed=(), rng=None):
    """Each quarter may use two palettes, one per layer (pack.py puts what one palette holds below and the rest on top); the quarters
    in `alone` only one (they have a layer to themselves: over moving water, or a crane over the deck).
    -> list of the secondary palettes (sets), or None, and the first set that didn't fit"""
    gen = list(gen)
    pals = [set(p) for p in seed]                                       # seed: palettes that start with colours already in them
    jig = (lambda: rng.random() * 3) if rng else (lambda: 0)            # rng: another order to try, the big sets still roughly first
    for s in sorted(sets, key=lambda s: (-len(s) + jig(), s not in alone)):
        every = gen + pals
        one = s in alone
        if any(s <= p for p in every) if one else any(s <= p | q for i, p in enumerate(every) for q in every[i:]):
            continue
        best = None
        for i, p in enumerate(pals):
            for q in [frozenset()] if one else every + [frozenset()]:
                add = s - q - p
                if len(p) + len(add) <= room_for[i] and (best is None or len(add) < best[0]):
                    best = len(add), i, add
        if len(pals) < slots:
            for q in [frozenset()] if one else every + [frozenset()]:
                add = s - q
                if len(add) <= room_for[len(pals)] and (best is None or len(add) < best[0] - 2):
                    best = len(add), len(pals), add
        if best is None:
            return None, s
        _, i, add = best
        if i == len(pals):
            pals.append(set(add))
        else:
            pals[i] = pals[i] | add
    return pals, None


def fit(im, room_for=15, slots=7, black=True, protect=(), alone_from=None, fixed=None, tries=1):
    """protect: colours (8-bit) never merged away, e.g. a sign's. alone_from: the picture's rows from there on are quarters that
    must each fit one palette (see first_fit). fixed: {slot: {index: colour}}, colours a town next door's blocks use, kept at their
    own index in their own slot (a crossing reloads palettes without redrawing): those slots start with them, and the rest of each is
    fitted as usual"""
    im = im.copy()
    fixed = fixed or {}
    order = sorted(fixed) + [i for i in range(6, 13) if i not in fixed]
    free = order[:slots]
    room = [room_for - (1 if black and i == slots - 1 else 0) for i in range(slots)]
    gen = general()
    seed = [frozenset(c5(c) for k, c in fixed[i].items() if k) for i in sorted(fixed)]
    prot = {c5(c) for c in protect}
    to = {}
    px = im.load()
    count = Counter(c5(px[x, y]) for y in range(im.height) for x in range(im.width) if px[x, y][3])
    qs = quarters(im)
    aq = quarters(im.crop((0, alone_from, im.width, im.height))) if alone_from is not None else {}
    while True:
        m = lambda c: to.get(c, c)
        sets = {frozenset(m(c) for c in s) for s in qs}
        alone = {frozenset(m(c) for c in s) for s in aq}
        need = [s for s in sets if not any(s <= g for g in gen)]
        pals, bad = first_fit(need, room, slots, gen, alone, seed)
        rng = random.Random(1)                                          # tries: other orders, the same every run, before merging
        for _ in range(tries - 1):
            if pals is not None:
                break
            pals, _bad = first_fit(need, room, slots, gen, alone, seed, rng)
        if pals is not None:
            break
        live = Counter()
        for c, n in count.items():
            live[m(c)] += n
        cols = list(live)
        hot = set(bad)                                                   # merge something in the quarter that didn't fit, if it can
        best = None
        for c in cols:
            if c in prot:
                continue
            for d in cols:
                if d == c:
                    continue
                cost = live[c] * dist(c, d) * (1 if c in hot else 3)
                if best is None or cost < best[0]:
                    best = cost, c, d
        _, c, d = best
        for k in [k for k, v in to.items() if v == c]:
            to[k] = d
        to[c] = d
    for y in range(im.height):
        for x in range(im.width):
            if px[x, y][3]:
                c = c5(px[x, y])
                if c in to:
                    px[x, y] = up(to[c]) + (255,)
    out = {}
    for i, p in enumerate(pals):
        if free[i] in fixed:                                            # the kept colours at their own index, the new ones in the gaps
            f = fixed[free[i]]
            have = {c5(c) for k, c in f.items() if k}
            new = iter(up(c) for c in sorted(p - have))
            row = [tuple(f[k]) if k in f else None for k in range(16)]
            row = [tuple(f.get(0, (0, 0, 0)))] + [c if c is not None else next(new, (0, 0, 0)) for c in row[1:]]
            assert p <= {c5(c) for c in row[1:]}, ("slot", free[i], "lost", sorted(p - {c5(c) for c in row[1:]}))
            out[free[i]] = row
            continue
        cs = [up(c) for c in sorted(p)]
        if black and i == slots - 1:
            cs.append((0, 0, 0))
        out[free[i]] = [(0, 0, 0)] + cs + [(0, 0, 0)] * (15 - len(cs))
    if black and len(pals) < slots:
        out[free[len(pals)]] = [(0, 0, 0), (0, 0, 0)] + [(0, 0, 0)] * 14
    merged = sorted(((up(c), up(d), count[c]) for c, d in to.items()), key=lambda t: -t[2])
    return im, out, merged


def report(merged):
    far = max((dist(c5(a), c5(b)) for a, b, _ in merged), default=0)
    return "%d colours merged (%d pixels), the furthest %d" % (len(merged), sum(n for *_, n in merged), far)
