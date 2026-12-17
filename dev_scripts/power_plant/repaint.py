"""Put a piece's new colours into the installed tilesets, in place: only the pixels that differ between its old drawing and its new one. No map, metatile
id, collision or tile the owner has touched changes; a pixel that isn't what was installed is left alone and reported.
Written for the third pass of the tank and the transformer (17 December 2026).
usage: .venv/bin/python -B dev_scripts/power_plant/repaint.py [--write]"""
import json, os, re, struct, sys
from collections import Counter, defaultdict
import art, ppkit as K
from PIL import Image

ROOT = K.ROOT; T = 16; five = lambda c: tuple(v >> 3 for v in c[:3])
PNG = {}; SKIPPED = []; FOLDED = Counter(); ANIMATED = {}                                  # what was left alone: (pixel, metatile, colour there, colours expected)


def png(path):
    if path not in PNG: PNG[path] = [Image.open(os.path.join(ROOT, path)), False]
    return PNG[path]


class Map:
    def __init__(self, layout, primary, secondary, strip=None):
        """strip: (first slot, count, image, last map row) of tiles swapped in while the player is in the north"""
        self.l = next(l for l in json.load(open(ROOT + "/data/layouts/layouts.json"))["layouts"] if l and l["name"] == layout)
        self.w, self.h = self.l["width"], self.l["height"]; raw = open(os.path.join(ROOT, self.l["blockdata_filepath"]), "rb").read()
        self.base = [v & 1023 for v in struct.unpack("<%dH" % (len(raw) // 2), raw)]
        self.dirs = ["data/tilesets/primary/" + primary, "data/tilesets/secondary/" + secondary]; self.strip = strip
        self.meta = {}; self.pal = {}; self.seen = defaultdict(set)
        for h, d in enumerate(self.dirs):
            raw = open(os.path.join(ROOT, d, "metatiles.bin"), "rb").read()
            for i in range(len(raw) // 16): self.meta[h * 512 + i] = struct.unpack_from("<8H", raw, i * 16)
            for n in (range(6) if h == 0 else range(6, 13)):
                v = open(os.path.join(ROOT, d, "palettes/%02d.pal" % n)).read().split()[3:]; self.pal[n] = [tuple(map(int, v[i * 3:i * 3 + 3])) for i in range(16)]
        for i, m in enumerate(self.base): self.seen[i % self.w, i // self.w].add(m)

    def where(self, n, y):
        if self.strip and self.strip[0] <= n < self.strip[0] + self.strip[1]: return (self.strip[2], n - self.strip[0]) if y <= self.strip[3] else None
        return self.dirs[n >= 512] + "/tiles.png", n % 512

    def tile(self, n, y):
        w = self.where(n, y)
        if not w: return None
        im = png(w[0])[0]; k = im.width // 8
        return tuple(im.getpixel((w[1] % k * 8 + i, w[1] // k * 8 + j)) & 15 for j in range(8) for i in range(8))


turn = lambda t, e: tuple(t[(7 - j if e >> 11 & 1 else j) * 8 + (7 - i if e >> 10 & 1 else i)] for j in range(8) for i in range(8))


def repaint(m, places, moving=range(0), shade=lambda c: c, same={}):
    """places: [(old drawing, new drawing, x, y) in map pixels, and for a piece with two looks, a test of (cell, metatile) that says which look that is]; moving: animated slots, never touched; shade: what a new colour becomes in this map;
    same: {an old drawing's colour: what else it may have been packed as}"""
    want = defaultdict(list); tally = Counter()            # a place can have two old looks, such as the tanks' band before and after
    for old, new, X, Y, *when in places:
        for j in range(old.h):
            for i in range(old.w):
                a, b = old.px[j][i], new.px[j][i]; assert bool(a) == bool(b)
                if a and a != b: want[X + i, Y + j].append((a, shade(b), when))
    uses = defaultdict(dict)                                # slot -> {(metatile, entry): its 64 new colours, or None where it stays as it is}
    for (x, y), ms in m.seen.items():
        for n in ms:
            e = m.meta[n]
            for k in range(4):
                lay = [(p, m.tile(e[p] & 1023, y)) for p in (4 + k, k) if e[p] & 1023]; lay = [(p, turn(t, e[p])) for p, t in lay if t]
                col = {p: [m.pal[e[p] >> 12][c] if c else None for c in t] for p, t in lay}; hit = set()
                for q in range(64):
                    at = x * T + k % 2 * 8 + q % 8, y * T + k // 2 * 8 + q // 8; p = next((p for p, t in lay if t[q]), None)
                    if at not in want or p is None: continue
                    new = next((b for a, b, when in want[at] if all(f((x, y), n) for f in when) and min(max(abs(u - v) for u, v in zip(five(col[p][q]), five(o))) for o in (a, *same.get(a, ()))) <= 2), None)
                    if not new: tally["left alone, something else is drawn there"] += 1; SKIPPED.append((at, n, col[p][q], [a for a, b, when in want[at] if all(f((x, y), n) for f in when)])); continue
                    if col[p][q] == new: continue                       # it's been done
                    if e[p] & 1023 in moving: tally["left alone, animated"] += 1; ANIMATED.setdefault((e[p] & 1023, (7 - q // 8 if e[p] >> 11 & 1 else q // 8) * 8 + (7 - q % 8 if e[p] >> 10 & 1 else q % 8)), set()).add((e[p] >> 12, col[p][q], new)); continue
                    col[p][q] = new; hit.add(p); tally["changed"] += 1
                for p, _ in lay:
                    w = m.where(e[p] & 1023, y); v = tuple(col[p]) if p in hit else None
                    assert uses[w].get((n, p), v) == v, "one metatile, two wishes"
                    uses[w][n, p] = v
    used = {e & 1023 for e4 in m.meta.values() for e in e4}; first = m.strip[0] if m.strip else 0; past = first + (m.strip[1] if m.strip else 0)
    free = [n for n in range(1, 1008) if n not in used and n not in moving and not first <= n < past and n != 512 and not (m.strip and (n in range(432, 512) or n > 1007))]
    off = lambda a, b: sum((u - v) ** 2 for u, v in zip(a, b)) ** .5; worst = Counter(); fresh = {}
    def best(v, own):
        """the palette that draws these colours most closely, its own if that's as good"""
        n = Counter(c for c in v if c); cost = {}
        for p, cols in m.pal.items():
            near = {c: min(range(1, 16), key=lambda i: off(cols[i], c)) for c in n}; cost[p] = (sum(k * off(cols[near[c]], c) ** 2 for c, k in n.items()), p != own), near
        p = min(cost, key=lambda p: cost[p][0]); near = cost[p][1]
        for c in n: worst[round(off(m.pal[p][near[c]], c))] += n[c]
        for c in n:
            if off(m.pal[p][near[c]], c) > 1: FOLDED[own, p, c, m.pal[p][near[c]]] += n[c]
        return p, tuple(near[c] if c else 0 for c in v)
    for w, u in uses.items():
        new = {}
        for (n, p), v in u.items():
            if v: e = m.meta[n][p]; pal, t = best(v, e >> 12); new[n, p] = pal, turn(t, e)
        if not new: continue
        im = png(w[0])[0]; k = im.width // 8; shapes = {t for _, t in new.values()}; stay = len(new) < len(u)
        for (n, p), (pal, t) in new.items():
            e = m.meta[n][p]; slot, to = e & 1023, w
            if stay or len(shapes) > 1:                      # something else uses this tile as it was: a slot of its own
                assert not w[0].endswith("north.png"), "shared, and in the north's slots"
                if t not in fresh: fresh[t] = free.pop(0); tally["new tiles"] += 1
                slot = fresh[t]; to = m.where(slot, 99)
            f = png(to[0]); kk = f[0].width // 8; f[1] = True
            for i in range(64): f[0].putpixel((to[1] % kk * 8 + i % 8, to[1] // kk * 8 + i // 8), t[i])
            v = slot | e & 0xC00 | pal << 12
            if v != e: q = list(m.meta[n]); q[p] = v; m.meta[n] = tuple(q); m.touched = True
    tally["free tiles left"] = len(free); return dict(tally), "how far colours are from the ones asked for, in pixels: %s" % dict(sorted(worst.items()))


def both(f, *k): return f(*k, third=False), f(*k)


if __name__ == "__main__":
    import exterior as E
    C = open(ROOT + "/src/tileset_anims.c").read(); run0 = int(re.search(r"so they share\n// tiles (\d+)-", C)[1])
    north = "data/tilesets/secondary/power_plant_outside/anim/north.png"
    P = Map("PowerPlant_Layout", "power_plant_outside", "power_plant_outside", (run0, png(north)[0].width // 8, north, 21)); J = json.load(open(ROOT + "/dev_scripts/power_plant/outside.json"))
    for s in J["changes"].values():
        for x, y, v in s: P.seen[x, y].add(v & 1023)
    L = J["left"] * T; places = []
    for _, go in E.things:
        r = go.rec
        if r[0] != "art" or r[1] not in ("tank", "transformer", "transformer, blown"): continue
        o, n = both(art.transformer_v2) if r[1] != "tank" else both(art.tank_v2, (art.CORAL, art.BRICK) if any(art.CORAL in q for q in r[2].px) else (art.SKY, art.SKY_D))
        places.append((o, n, r[3] + L, r[4]))
    a = repaint(P, places); print("outside: %d pieces," % len(places), *a)

    import interior as I
    B = Map("PowerPlant_Basement_Layout", "power_plant_basement", "power_plant_basement")
    for x, y, v in re.findall(r"\{(\d+), (\d+), 0x([0-9A-F]+)", open(ROOT + "/src/data/power_plant_basement.h").read()): B.seen[int(x), int(y)].add(int(v, 16) & 1023)
    dim = lambda q: tuple(I.dim(v) for v in q); hot, cool = (art.CORAL, art.BRICK), (art.SKY, art.SKY_D)
    places = [(*both(art.transformer_v2), x * T, 23 * T) for x in (3, 12)] + [(*dim(both(art.tank_v2, cool)), 54 * T, 37 * T)]
    places += [(*dim(both(art.tank_v2, band)), x * T, 23 * T) for band in (hot, cool) for x in (19, 38)]
    # it's darker down there, and slate is the floor's own colour: the edge goes a step down, to the generator's
    b = repaint(B, places, range(1, 1 + png("data/tilesets/primary/power_plant_basement/anim/0.png")[0].width * png("data/tilesets/primary/power_plant_basement/anim/0.png")[0].height // 64),
                lambda c: {art.STEEL: (32, 32, 48), art.SLATE: (41, 49, 90), I.BA.DIM[art.STEEL]: (32, 32, 48), I.BA.DIM[art.SLATE]: (41, 49, 90)}.get(c, c)); print("basement: %d pieces," % len(places), *b)
    if "--write" in sys.argv:
        for p, (im, hit) in PNG.items():
            if hit: im.save(os.path.join(ROOT, p), bits=4); print("wrote", p)
        for m in (P, B):
            if getattr(m, "touched", 0):
                for h, d in enumerate(m.dirs):
                    p = os.path.join(ROOT, d, "metatiles.bin"); n = os.path.getsize(p) // 16
                    open(p, "wb").write(b"".join(struct.pack("<8H", *m.meta[h * 512 + i]) for i in range(n))); print("wrote", d + "/metatiles.bin")
