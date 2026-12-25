"""Pack 16x16 RGB metatile art back into two layers of 8x8 tiles, one palette per tile, using only colours already in
the pair's palettes. For each quadrant every (bottom, top) palette pair is tried; pixels stay in the layer they were in
where they can, existing tiles (any flip) are reused, and the cheapest fit wins: clashes, then floor speckles dropped,
then pixels that change layer, then new tiles."""
import numpy as np
import ts

PALS = list(range(13))
RECOL = [0]            # prop pixels recoloured to the nearest palette colour, over the whole run (reset by the caller)


def g5(c):
    """the colour as the GBA stores it (5 bits a channel): (65, 74, 106) and (66, 74, 107) are the same colour"""
    return tuple(int(v) >> 3 for v in c)


def _idx(pal, c):
    if pal is None:
        return None
    k = g5(c)
    for i in range(1, 16):
        if g5(pal[i]) == k:
            return i
    return None


class Library:
    """every 8x8 tile already in the pair, plus the ones made so far, flips merged"""

    def __init__(self, pair):
        self.have = {}
        for base, tiles in ((0, pair.p.tiles), (512, pair.s.tiles)):
            for i, t in enumerate(tiles):
                for v, f in ts.variants(t):
                    self.have.setdefault(np.asarray(v, np.int64).tobytes(), (base + i, f))
        self.new = []

    def look(self, idx):
        return self.have.get(np.asarray(idx, np.int64).tobytes())

    def add(self, idx):
        idx = np.asarray(idx, np.int64)
        hit = self.look(idx)
        if hit:
            return hit
        n = ("new", len(self.new))
        self.new.append(idx)
        for v, f in ts.variants(idx):
            self.have.setdefault(np.asarray(v, np.int64).tobytes(), (n, f))
        return self.have[idx.tobytes()]


def fit_quadrant(pair, lib, rgb, top, under, pals=PALS, alt=None):
    """rgb 8x8x3 target, top 8x8 bool (pixel was in the top layer), under 8x8x3: what the bottom should show under top
    pixels (the floor). alt 8x8x3 or None: a stand-in colour for floor pixels whose own colour no palette pair holds
    (a speckle becomes plain floor); used only when it saves a clash. Returns (cost, bottom idx, pb, top idx or None, pt)"""
    P = [(y, x, tuple(int(v) for v in rgb[y, x]), tuple(int(v) for v in alt[y, x]) if alt is not None and
          alt[y, x].any() else None) for y in range(8) for x in range(8)]
    best = None
    for pb in pals:
        PB = pair.pal(pb)
        for pt in [None] + pals:
            PT = pair.pal(pt) if pt is not None else None
            b = np.zeros((8, 8), np.int64); t = np.zeros((8, 8), np.int64); moved = clash = subs = err = 0
            for y, x, c, a in P:
                for k, cc in enumerate((c, a)):
                    if cc is None:
                        continue
                    ib, it = _idx(PB, cc), _idx(PT, cc)
                    if it and (top[y, x] or ib is None):
                        t[y, x] = it
                        b[y, x] = _idx(PB, tuple(int(v) for v in under[y, x])) or ib or 1
                        moved += not top[y, x]; subs += k
                        break
                    if ib:
                        b[y, x] = ib; moved += bool(top[y, x]); subs += k
                        break
                else:
                    # no palette pair holds it: the nearest colour of either layer stands in (counted as a clash)
                    clash += 1
                    db = [sum((p - q) ** 2 for p, q in zip(c, PB[i])) for i in range(1, 16)]
                    dt = [sum((p - q) ** 2 for p, q in zip(c, PT[i])) for i in range(1, 16)] if PT else [1e9]
                    if min(dt) < min(db):
                        t[y, x] = 1 + int(np.argmin(dt)); b[y, x] = 1; err += min(dt)
                    else:
                        b[y, x] = 1 + int(np.argmin(db)); err += min(db)
                if best and clash and not best[0][0]:
                    break
            if best and clash and not best[0][0]:
                continue
            if pt is not None and not t.any():
                continue
            newt = (lib.look(b) is None) + (pt is not None and lib.look(t) is None)
            cost = (clash > 0, err, subs, moved, newt, pt is not None, clash)
            if best is None or cost < best[0]:
                best = (cost, b, pb, t if pt is not None else None, pt)
    return best


def pack_meta(pair, lib, rgb, top, under, pals=PALS, alt=None):
    """rgb 16x16x3, top 16x16 bool, under 16x16x3 -> (entries [8 placeholders], clashes, quads)"""
    quads, clashes, subs = [], 0, 0
    recol = RECOL
    for q in range(4):
        y0, x0 = q // 2 * 8, q % 2 * 8
        r = fit_quadrant(pair, lib, rgb[y0:y0 + 8, x0:x0 + 8], top[y0:y0 + 8, x0:x0 + 8], under[y0:y0 + 8, x0:x0 + 8], pals,
                         None if alt is None else alt[y0:y0 + 8, x0:x0 + 8])
        clashes += r[0][0] > 0
        recol[0] += r[0][-1]
        subs += r[0][2]
        quads.append(r)
    ents = []
    for layer in (0, 1):
        for q in range(4):
            cost, b, pb, t, pt = quads[q]
            if layer == 0:
                ents.append((lib.add(b), pb, b))
            else:
                ents.append((lib.add(t), pt, t) if t is not None else None)
    return ents, clashes, subs


def render_ents(pair, ents):
    """16x16 RGB from pack_meta's entries"""
    out = np.zeros((16, 16, 3), np.uint8)
    for k, e in enumerate(ents):
        if e is None:
            continue
        _, p, idx = e
        pal = pair.pal(p); q = k % 4; y0, x0 = q // 2 * 8, q % 2 * 8
        for y in range(8):
            for x in range(8):
                if idx[y, x] or k < 4:
                    out[y0 + y, x0 + x] = pal[idx[y, x]]
    return out
