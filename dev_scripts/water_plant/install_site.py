"""Install the water plant's outdoor stages (W3) from the code that drew the approved mockups. Close Porymap first.

  road      Route 304's road to the stairs, on KantuFalls' own layout
  falls     KantuFalls, stages 2 to 7: one layout each, the same size as the map's own, which stays for stages 0 and 1
            gTileset_KantuFallsDigging (2 and 3), Building (4), River (5 and 6) and Centre (7: look C, from centre_depth.py)
  reserve   NorthTosaReserve, stages 2 to 5 and 7 (6 looks like 4): gTileset_TosaReserveWells

Every block the map has now keeps its number and its tile slots in the new sets, so the squares that don't change stay byte for byte the same, and whatever
shows across a map's edge still matches.

usage, from the repo root: .venv/bin/python -B dev_scripts/water_plant/install_site.py road|falls|reserve|peak [--dry]   (not again after editing the layouts in Porymap)"""
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, os.path.join(HERE, "..", "desalination_plant")]
import pack  # noqa: E402    first: it teaches kit.Room to remember its blocks
import kit  # noqa: E402
import falls as F  # noqa: E402
import falls_site as S  # noqa: E402

SOLID = 1 << 10
c5 = pack.c5


def stored(name):
    l = kit.layouts()[name]
    return l["width"], l["height"], list(struct.unpack("<%dH" % (l["width"] * l["height"]), open(l["blockdata_filepath"], "rb").read()))


def edge(name, side, n=8):
    """the block numbers of a neighbour that this map shows"""
    g = kit.grid(name)[0]
    return {b for r in (g[-n:] if side == "up" else g[:n] if side == "down" else [q[:n] if side == "right" else q[-n:] for q in g]) for b in r if b >= 512}


_square = pack.square


def square(pk, c, sec, n, beh=None):
    """art over moving water that has a bank on its upper layer: the packer drops the bank, so here the bank and the art go on top together"""
    pr = kit.pair(sec)
    if sec != pk.home and n in pk.kept:                              # another set's block that happens to have the same number as one of ours
        kept, pk.kept = pk.kept, set()
        try:
            return _square(pk, c, sec, n, beh)
        finally:
            pk.kept = kept
    if n < 512 and c.tobytes() != kit.meta(sec, n).tobytes() and any(e & 1023 in pack.ANIMATED for e in pr.meta(n)) and any(e & 1023 for e in pr.meta(n)[4:]):
        want, low = pack.quads(c), pack.quads(kit.meta(sec, n, False))
        top = [tuple(None if a == b else a for a, b in zip(w, g)) for w, g in zip(want, low)]
        if all(pk.quad(q, True) for q in top):
            return pk.add((*pr.meta(n)[:4], *(pk.quad(q)[0] for q in top)), pack.COVERED | (beh or 0)), "over water"
        return _square(pk, c, sec, 0x001, beh)                       # the water stands still in this one
    return _square(pk, c, sec, n, beh)


pack.square = square


def palettes(pk, rooms, free):
    """fill the free slots with the colours that fit nowhere, so that every quarter of a square is at most two palettes"""
    need = {}
    for m in rooms:
        for y in range(m.h):
            for x in range(m.w):
                sec, n = m.base[x, y]
                for q in pack.quads(m.im.crop((x * 16, y * 16, x * 16 + 16, y * 16 + 16))):
                    cs = frozenset(c for c in q if c)
                    if not any(cs <= p.keys() for p in pk.index.values()):
                        need[cs] = need.get(cs, 0) + 1
    slots = {i: set() for i in free}
    for cs in sorted(need, key=lambda s: (-len(s), sorted(s))):
        fixed = [set(p) for p in pk.index.values()]
        if any(cs <= s for s in slots.values()) or any(cs <= a | b for a in fixed for b in [*fixed, *slots.values()]):
            continue
        ways = []
        for i, s in slots.items():
            for a in [set(), *fixed]:                                # alone, or over something the set has already
                add = cs - s - a
                if len(s | add) <= 15:
                    ways.append((len(add) + (1 if a else 0) + (2 if not s else 0), i, add))
        if not ways:
            print("no room for", sorted(cs))
            continue
        _, i, add = min(ways, key=lambda w: (w[0], w[1]))
        slots[i] |= add
    return {i: [(0, 0, 0)] + [tuple(v << 3 | v >> 2 for v in c) for c in sorted(s)] for i, s in slots.items() if s}


def build(name, rooms, ids, pals, free, where, doors=()):
    """rooms: {stage: room}. -> the packed set and, for each stage, the whole map's squares"""
    w, h, v = stored(name)
    sec = kit.grid(name)[2]
    pair = kit.pair(sec)
    pk = pack.Pack(pals)
    pk = pack.Pack({**pals, **palettes(pk, rooms.values(), free)})
    ids = sorted(ids | {n & 1023 for n in v if n & 1023 >= 512})
    pk.keep(pair, ids)
    pk.kept, pk.home = set(ids), sec
    x0, y0, old = where
    out = {}
    for n, m in rooms.items():
        g = pack.pack(pk, m, "%s %d" % (name, n))
        cells, new = list(v), 0
        for y in range(m.h):
            for x in range(m.w):
                k = (y + y0) * w + x + x0
                same = m.im.crop((x * 16, y * 16, x * 16 + 16, y * 16 + 16)).tobytes() == old.im.crop((x * 16, y * 16, x * 16 + 16, y * 16 + 16)).tobytes()
                if same and m.solid[y][x] == old.solid[y][x]:
                    continue
                new += 1
                b = g[y][x]
                wet = (x + x0, y + y0) in getattr(m, "wet", ())
                cells[k] = b | (1 << 12 if wet else SOLID if m.solid[y][x] or (x + x0, y + y0) in doors else 3 << 12)
        out[n] = cells
        print("  squares changed", new)
    print(name, "tiles", sum(t is not None for t in pk.tiles), "of 496, blocks", len(pk.meta), "of 511, palettes", sorted(i for i in pk.pals if i > 5), "squares that don't fit", pk.why[:8])
    return pk, out


def render(v, w, h, sec):
    pr, im = kit.tsio.Pair("primary/general", "secondary/" + sec), kit.Image.new("RGB", (w * 16, h * 16))
    for y in range(h):
        for x in range(w):
            pr.render_meta(im, v[y * w + x] & 1023, x * 16, y * 16)
    return im


def differ(im, m, x0, y0):
    a, b = im.crop((x0 * 16, y0 * 16, (x0 + m.w) * 16, (y0 + m.h) * 16)).load(), m.im.convert("RGB").load()
    return sorted({(x // 16 + x0, y // 16 + y0) for y in range(m.h * 16) for x in range(m.w * 16) if c5(a[x, y]) != c5(b[x, y])})


def walk(v, w, h, start):
    """dry ground that can be walked to: no collision, not water (elevation 1)"""
    seen, st = {start}, [start]
    while st:
        x, y = st.pop()
        for i, j in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)):
            if 0 <= i < w and 0 <= j < h and (i, j) not in seen and not v[j * w + i] & 0xC00 and v[j * w + i] >> 12 != 1:
                seen.add((i, j)), st.append((i, j))
    return seen


def files(name, sets, stages, dry):
    """sets: {tileset folder: (pack, [stages])}"""
    w, h, v = stored(name)
    l = kit.layouts()[name]
    for d, (pk, ns) in sets.items():
        if pk.why:
            sys.exit("doesn't fit: %s" % pk.why[:5])
        if dry:
            continue
        pack.write(pk, f"{kit.ROOT}/data/tilesets/secondary/{d}")
        for n in ns:
            p = f"{kit.ROOT}/data/layouts/{name}_{stages[n][0]}"
            os.makedirs(p, exist_ok=True)
            open(p + "/map.bin", "wb").write(struct.pack("<%dH" % len(v), *stages[n][1]))
            open(p + "/border.bin", "wb").write(open(l["border_filepath"], "rb").read())


FALLS = {2: "Pegs", 3: "Digging", 4: "Building", 5: "WarmRiver", 6: "Stopped", 7: "Centre"}


def falls(dry):
    P = kit.pair("tosa_reserve_shrines")
    own = {i: [tuple(c) for c in P.pal(i)] for i in (8, 9)}
    tp = [tuple(c) for c in kit.pair("tosa_port").pal(12)]
    rooms = {n: S.stage(n, False) for n in FALLS if n != 7}
    import centre_depth  # noqa: E402    stage 7 is look C after its perspective pass, with the Day Care's roof and no roof gardens (the owner: "Yes, install it")
    rooms[7] = centre_depth.centre(False)
    today = F.Falls.__mro__[1](S.F.X1 - F.X0 + 1, S.F.Y1 - F.Y0 + 1, "tosa_reserve_shrines", 0x001)          # the map as it is, benches and all
    g, s, _ = kit.grid("KantuFalls")
    for y in range(today.h):
        for x in range(today.w):
            today.block(x, y, g[y + F.Y0][x + F.X0], s[y + F.Y0][x + F.X0])
    for n in (5,):
        rooms[n].wet = {q for q in S.FLOOD if q not in ((45, 42), (46, 42), (47, 42))}     # the intake pipe stands on those
    ids = edge("KantuPeak", "up")
    sets, st = {}, {}
    for d, ns, more, free, doors in (("kantu_falls_digging", (2, 3), {}, (6, 7, 10, 11), ()), ("kantu_falls_building", (4,), {}, (6, 7, 10, 11), ()), ("kantu_falls_river", (5, 6), {}, (6, 7, 10, 11), ()),
                                     ("kantu_falls_centre", (7,), {10: [tuple(c) for c in P.pal(10)], 11: [tuple(c) for c in P.pal(12)]}, (6, 7), {(44, 50)})):
        pk, got = build("KantuFalls", {n: rooms[n] for n in ns}, ids, {**own, 12: tp, **more}, free, (F.X0, F.Y0, today), doors)
        sets[d] = pk, ns
        st.update({n: (FALLS[n], c) for n, c in got.items()})
    files("KantuFalls", sets, st, dry)
    w, h, v = stored("KantuFalls")
    start = (37, 56)
    was = walk(v, w, h, start)
    for n, (nm, c) in st.items():
        got = walk(c, w, h, start)
        site = {(x, y) for x in range(F.X0, 57) for y in range(42, 63)}
        print(n, nm, "can be reached:", {k: q in got for k, q in {"stairs": (53, 39), "yard or door": (44, 51 if n == 7 else 53), "pool": (49, 42), "Route 304": (64, 41)}.items()}, "lost outside the site:", sorted(was - got - site)[:6],
              "border columns the same:", all(c[y * w + x] == v[y * w + x] for y in range(h) for x in range(58, 65)))
        if not dry:
            im = render(c, w, h, next(d for d, (_, ns) in sets.items() if n in ns))
            print("   differs from the mockup at", differ(im, rooms[n], F.X0, F.Y0))
            full = render(v, w, h, "tosa_reserve_shrines")
            assert all(im.crop((x * 16, y * 16, x * 16 + 16, y * 16 + 16)).tobytes() == full.crop((x * 16, y * 16, x * 16 + 16, y * 16 + 16)).tobytes() for y in range(h) for x in range(w) if c[y * w + x] == v[y * w + x])


def road(dry):
    """Route 304's road on the map's own layout, for stages 0 and 1. The other stages start from this one, so run it before `falls`"""
    w, h, v = stored("KantuFalls")
    v = list(v)
    cells = {(x, y) for x in range(53, 65) for y in (40, 41)} | {(53, 39), (54, 39)}
    for x, y in sorted(cells):
        u, d, l, r = (x, y - 1) in cells, (x, y + 1) in cells, (x - 1, y) in cells, (x + 1, y) in cells or x == 64
        n = 0x120 if (x, y) == (53, 39) else 0x122 if (x, y) == (54, 39) else S.SAND[(1 if u and d else 0 if d else 2) * 3 + (1 if l and r else 0 if r else 2)]
        assert v[y * w + x] in (0x3001, 0x3004, 3 << 12 | n), ("something stands there", x, y, hex(v[y * w + x]))
        v[y * w + x] = 3 << 12 | n
    if not dry:
        open(f"{kit.ROOT}/{kit.layouts()['KantuFalls']['blockdata_filepath']}", "wb").write(struct.pack("<%dH" % len(v), *v))


RESERVE = {2: "Pegs", 3: "Digging", 4: "Wells", 5: "WarmPonds", 7: "FilledIn"}


def reserve(dry):
    import reserve as R
    sec = "tosa_reserve"
    P = kit.pair(sec)
    g, s, _ = kit.grid("NorthTosaReserve")
    used = {e >> 12 for r in g for n in r for e in P.meta(n)} - set(range(6))
    today = kit.Room(40, 100, sec, 0x001)
    for y in range(100):
        for x in range(40):
            today.block(x, y, g[y][x], s[y][x])
    rooms = {n: R.land(n) for n in RESERVE}
    pk, got = build("NorthTosaReserve", rooms, set(), {i: [tuple(c) for c in P.pal(i)] for i in used}, [i for i in range(6, 13) if i not in used], (0, 0, today))
    st = {n: (RESERVE[n], c) for n, c in got.items()}
    files("NorthTosaReserve", {"tosa_reserve_wells": (pk, tuple(RESERVE))}, st, dry)
    w, h, v = stored("NorthTosaReserve")
    was = walk(v, w, h, (20, 8))
    for n, (nm, c) in st.items():
        got = walk(c, w, h, (20, 8))
        patch = {(x + i, y + j) for x, y in R.WELLS for i in range(6) for j in range(-1, 6)} | {(x, y) for x in range(22, 28) for y in range(48, 57)}
        print(n, nm, "the way south:", (20, 99) in got, "lost outside the wells:", sorted(was - got - patch)[:6], "first and last seven rows the same:", all(c[k] == v[k] for k in [*range(7 * w), *range(93 * w, 100 * w)]))
        if not dry:
            im = render(c, w, h, "tosa_reserve_wells")
            print("   differs from the mockup at", differ(im, rooms[n], 0, 0))
            im.crop((15 * 16, 5 * 16, 40 * 16, 60 * 16)).save(sys.argv[-1] + "/reserve_%d.png" % n) if "--show" in sys.argv else None


def peak(dry):
    import peak as K
    sec = "kantu_peak"
    P = kit.pair(sec)
    used = {e >> 12 for r in kit.grid("KantuPeak")[0] for n in r for e in P.meta(n)} - set(range(6))
    today, m = K.shelf(False), K.shelf(True)
    pk, got = build("KantuPeak", {5: m}, edge("KantuFalls", "down"), {i: [tuple(c) for c in P.pal(i)] for i in used}, [i for i in range(6, 13) if i not in used], (K.X0, K.Y0, today))
    files("KantuPeak", {"kantu_peak_melting": (pk, (5,))}, {5: ("Melting", got[5])}, dry)
    w, h, v = stored("KantuPeak")
    c = got[5]
    was, now = walk(v, w, h, (34, 20)), walk(c, w, h, (34, 20))
    print("the cave door:", (34, 18) in now, "the stairs:", (45, 24) in now, "lost:", sorted(was - now), "gained:", sorted(now - was), "first and last nine rows the same:", all(c[k] == v[k] for k in [*range(9 * w), *range((h - 9) * w, h * w)]))
    if not dry:
        print("differs from the mockup at", differ(render(c, w, h, "kantu_peak_melting"), m, K.X0, K.Y0))


if __name__ == "__main__":
    {"road": road, "falls": falls, "reserve": reserve, "peak": peak}[sys.argv[1]]("--dry" in sys.argv)
