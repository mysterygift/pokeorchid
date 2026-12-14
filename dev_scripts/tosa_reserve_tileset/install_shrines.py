"""Install the approved shrines, statue and water stones (art: solid.py, temples.py, water.py; picks: mockups_r6.py).

  gTileset_TosaReserve          mossy rock, hop stone, General's sea rock with lapping foam, Arcanine statue. Only blank ids and tiles
  gTileset_TosaReserveShrines   new: TosaReserve at the same ids, tile slots and palettes, with the waterfall and forest temples,
                                lanterns, spirit houses and roped stones where TosaReserve keeps its neighbours' town pieces (and no sea rock). The game
                                draws a connected map's edge with the current map's tileset, so use this one only on maps that do
                                not border a town; `--check` lists what a map would show wrongly
  gTileset_Lavaridge            volcano hall, wide shrine, cracked fang. Only blank ids and tiles
  gTileset_Desert               new: Route 111's sand, rocks, grass edges and Mirage Tower at gTileset_Mauville's ids, the stepped temple and the statue

The forest pieces are the waterfall's own tiles with other palettes: 0 -> 6 (roof), 1 -> 11 (walls), 8 -> 12 (small pieces).
Temple doors have MB_NON_ANIMATED_DOOR but collision 1: for a real entrance set collision 0, elevation 0 and add a warp.
Hop stones are MB_BUMPY_SLOPE, collision 0, elevation 15: only an Acro Bike hopping (hold B) can cross; walkers and surfers are stopped.

usage (.venv/bin/python dev_scripts/tosa_reserve_tileset/install_shrines.py ...; close Porymap first):
  --install    write all four tilesets and shrines_kit.json. Running again first takes out what the kit lists
  --prefabs    add or replace the "Shrine: ..." prefabs, and give the new reserve tileset copies of the "Reserve: ..." ones
  --render     draw every prefab back out of the installed files -> mockups/r7_installed.png
  --check      what each reserve map would lose at its borders on gTileset_TosaReserveShrines
"""
import glob, json, os, shutil, struct, sys
from PIL import Image

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import mockups_r6 as K  # noqa: E402
import solid as D  # noqa: E402

S, ROOT = K.S, K.S.P.ROOT
tsio, Art = S.tsio, D.Art
HERE = S.P.HERE
KIT, PROPS, PREFABS = os.path.join(HERE, "shrines_kit.json"), os.path.join(HERE, "props_kit.json"), os.path.join(ROOT, "prefabs.json")
SEC = os.path.join(ROOT, "data/tilesets/secondary")
NORMAL, COVERED, DOOR, BUMPY = 0x0000, 0x1000, 0x60, 0xD1
GRASS, SAND, ROCK, RIVER, POND = 0x001, 0x121, 0x071, 0x170, 0x0A1
LOOKOUT = range(0x3D8, 0x3EC)
NAMES = {"tosa_reserve": "gTileset_TosaReserve", "tosa_reserve_shrines": "gTileset_TosaReserveShrines", "lavaridge": "gTileset_Lavaridge", "desert": "gTileset_Desert"}
PRIMARY = tsio.Tileset("primary/general")
# Mauville's deep sand, sand rocks and arches, sand edges, and the Mirage Tower
DESERT = {0x201, 0x26A, 0x278, 0x279, 0x2BB, *range(0x248, 0x260), *range(0x3D8, 0x3DE), *range(0x3E0, 0x3E6), *range(0x3E8, 0x3EB), *range(0x3F0, 0x3F3)}
SEA = "Sea rock, lapping water"
FOREST_PAL = {0: 6, 1: 11, 8: 12}


def variants(t):
    h = [r[::-1] for r in t]
    return [(t, 0), (h, 1 << 10), (t[::-1], 1 << 11), (h[::-1], 3 << 10)]


class Target:
    def __init__(self, rel, old=None, last=496, keep_off=(), blank=()):
        ts = tsio.Tileset("secondary/" + rel)
        self.rel, self.dir = rel, ts.dir
        n = max(512, len(ts.tiles)) if last > 450 else len(ts.tiles)
        self.tiles = [[r[:] for r in t] for t in ts.tiles] + [[[0] * 8 for _ in range(8)] for _ in range(n - len(ts.tiles))]
        self.meta = [list(m) for m in ts.metatiles] + [[0] * 8 for _ in range(512 - len(ts.metatiles))]
        self.attrs = list(ts.attrs) + [0] * (512 - len(ts.attrs))
        self.pals = {i: list(PRIMARY.pals[i] if i < 6 else ts.pals[i]) for i in range(13)}
        for i in (old or {}).get("metatiles", []):
            self.meta[i - 512], self.attrs[i - 512] = [0] * 8, 0
        self.clear((old or {}).get("tiles", []))
        self.last, self.off, self.blank = last, set(keep_off), set(blank)
        self.new_tiles, self.new_meta, self.prefabs = [], [], {}
        self.reindex()

    def clear(self, tiles):
        used = {e & 0x3FF for m in self.meta for e in m}
        for t in tiles:
            if t not in used:
                self.tiles[t - 512] = [[0] * 8 for _ in range(8)]

    def reindex(self):
        used = {e & 0x3FF for m in self.meta for e in m}
        self.free = [512 + i for i in range(1, self.last) if i not in self.off and not any(map(any, self.tiles[i])) and 512 + i not in used]
        self.index = {}
        for i, t in enumerate(self.tiles):
            if any(map(any, t)) and i not in self.off:
                self.index.setdefault(tuple(map(tuple, t)), 512 + i)

    def put(self, t, pal):
        """an 8x8 of colour indices -> tilemap entry"""
        for v, f in variants(t):
            k = tuple(map(tuple, v))
            if k in self.index:
                return self.index[k] | f | pal << 12
        assert self.free, self.rel + ": no tiles left"
        i = self.free.pop(0)
        self.tiles[i - 512] = t; self.index[tuple(map(tuple, t))] = i; self.new_tiles.append(i)
        return i | pal << 12

    def place(self, w, h):
        """w x h metatile ids that sit together in Porymap's 8-wide picker, or row by row if there is no such gap"""
        ok = lambda i: 0 <= i < 512 and not any(self.meta[i]) and i + 512 not in self.new_meta and i + 512 not in self.blank and i  # noqa: E731
        for y in range(64 - h + 1):
            for x in range(8 - w + 1):
                if all(ok((y + j) * 8 + x + i) for j in range(h) for i in range(w)):
                    return [[512 + (y + j) * 8 + x + i for i in range(w)] for j in range(h)]
        out, taken = [], set()
        for _ in range(h):
            for s in range(1, 512):
                r = range(s, s + w)
                if all(ok(i) and i not in taken for i in r) and s % 8 + w <= 8:
                    out.append([512 + i for i in r]); taken |= set(r); break
            else:
                out.append([512 + i for i in range(1, 512) if ok(i) and i not in taken][:w]); taken |= {i - 512 for i in out[-1]}
                assert len(out[-1]) == w, self.rel + ": no metatiles left"
        return out

    def piece(self, name, entries, cell, ground):
        """entries: rows of [bottom 4, top 4] per cell, None where the ground shows; cell(x, y) -> (attr, collision, elevation)"""
        h, w = len(entries), len(entries[0])
        ids = self.place(w, h)
        for y in range(h):
            for x in range(w):
                attr, c, e = cell(x, y); g = PRIMARY.metatiles[ground(x, y) if callable(ground) else ground]
                i = ids[y][x]
                self.meta[i - 512] = [g[q] if v is None else v for q, v in enumerate(entries[y][x][0])] + list(entries[y][x][1])
                self.attrs[i - 512] = attr; self.new_meta.append(i)
        self.prefabs[name] = [["%#05x/%d/%d" % ((ids[y][x],) + cell(x, y)[1:]) for x in range(w)] for y in range(h)]
        return ids

    def write(self):
        rows = len(self.tiles) // 16
        src = Image.open(os.path.join(self.dir, "tiles.png"))
        img = Image.new("P", (128, rows * 8), 0); img.putpalette(src.getpalette()); dot = img.load()
        for n, t in enumerate(self.tiles):
            for y in range(8):
                for x in range(8):
                    dot[n % 16 * 8 + x, n // 16 * 8 + y] = t[y][x]
        img.save(os.path.join(self.dir, "tiles.png"), bits=4)
        open(os.path.join(self.dir, "metatiles.bin"), "wb").write(struct.pack("<4096H", *(e for m in self.meta for e in m)))
        open(os.path.join(self.dir, "metatile_attributes.bin"), "wb").write(struct.pack("<512H", *self.attrs))
        print("%-22s metatiles +%d, tiles +%d, tiles still free %d" % (self.rel, len(self.new_meta), len(self.new_tiles), len(self.free)))
        return dict(metatiles=sorted(self.new_meta), tiles=self.new_tiles, prefabs=self.prefabs)


def entries(t, a, pals, split=None):
    """art -> entries. pals: {palette number: {colour: index}} in order of choice; split(tile cells) overrides which palette a pixel takes"""
    out = []
    for cy in range(a.h // 16):
        row = []
        for cx in range(a.w // 16):
            bot, top = [None] * 4, [0] * 4
            for q in range(4):
                x0, y0 = cx * 16 + q % 2 * 8, cy * 16 + q // 2 * 8
                px = [[a.px[y0 + j][x0 + i] for i in range(8)] for j in range(8)]
                cols = {c for r in px for c in r if c}
                if not cols:
                    continue
                order = split(y0) if split else list(pals)
                one = [p for p in order if cols <= set(pals[p])]
                if one:
                    top[q] = t.put([[pals[one[0]][c] if c else 0 for c in r] for r in px], one[0]); continue
                two = [(m, n) for m in order for n in order if m != n and cols <= set(pals[m]) | set(pals[n])]
                assert two and not any(None in r for r in px), (t.rel, x0, y0, cols)
                m, n = (1, 0) if split else two[0]             # m holds all it can, on top; n shows through from below
                top[q] = t.put([[pals[m].get(c, 0) for c in r] for r in px], m)
                bot[q] = t.put([[0 if c in pals[m] else pals[n][c] for c in r] for r in px], n)
            row.append((bot, top))
        out.append(row)
    return out


def recolour(ents):
    """the same tiles in the forest's palettes"""
    f = lambda e: e if e is None or not e else e & 0xFFF | FOREST_PAL[e >> 12] << 12  # noqa: E731
    return [[([f(e) for e in b], [f(e) for e in t]) for b, t in r] for r in ents]


def lookup(pal):
    return {c: i for i, c in reversed(list(enumerate(pal))) if i}


solid, over = (COVERED, 1, 0), (NORMAL, 0, 3)
stand = lambda x, y: over if y == 0 else solid               # the top row draws over anyone behind it  # noqa: E731


def building(door, steps):
    return lambda x, y: (COVERED | DOOR, 1, 0) if (x, y) in door else (COVERED, 0, 3) if (x, y) in steps else solid


def sea_rock():
    """General's 2 x 2 rock with the lapping foam drawn into its own tiles (both in palette 1, so one layer is enough)"""
    foam, a = K.M.collar(2), Art(32, 32)
    for y in range(32):
        for x in range(32):
            e = PRIMARY.metatiles[(0x150, 0x151, 0x158, 0x159)[x // 16 + y // 16 * 2]][4 + x % 16 // 8 + y % 16 // 8 * 2]
            v = PRIMARY.tiles[e & 0x3FF][7 - y % 8 if e >> 11 & 1 else y % 8][7 - x % 8 if e >> 10 & 1 else x % 8] if e & 0x3FF else 0
            c = PRIMARY.pals[e >> 12][v] if v else foam.px[y][x]
            a.px[y][x] = {(172, 197, 230): (189, 205, 230)}.get(c, c)
    return a


def statue(t):
    t.piece("Arcanine statue", entries(t, D.statue(), {3: lookup(t.pals[3])}), stand, GRASS if t.rel != "desert" else SAND)


def common(t):
    """into gTileset_TosaReserve"""
    p3 = {3: lookup(t.pals[3])}
    mossy, hop = entries(t, K.mossy(), p3), entries(t, K.hop(), p3)
    for n, g, beh in (("river", RIVER, 0x15), ("pond", POND, 0x10)):
        t.piece("Mossy rock, " + n, mossy, lambda x, y: (COVERED | beh, 1, 0), g)
        t.piece("Hop stone, " + n, hop, lambda x, y: (COVERED | BUMPY, 0, 15), g)
    t.piece(SEA, entries(t, sea_rock(), {1: lookup(t.pals[1])}), lambda x, y: (COVERED, 1, 0), lambda x, y: (0x150, 0x151, 0x158, 0x159)[x + y * 2])
    statue(t)


def shrines(t):
    """into gTileset_TosaReserveShrines"""
    small = [(f("falls"), f("forest")) for f in (K.lantern, K.house, K.stone)]
    pairs = sorted({(p, q) for a, b in small for r, s in zip(a.px, b.px) for p, q in zip(r, s) if p})
    assert len(pairs) <= 15, len(pairs)
    back = PRIMARY.pals[2][0]
    t.pals[8] = [back] + [p for p, _ in pairs] + [(0, 0, 0)] * (15 - len(pairs))
    t.pals[12] = [back] + [q for _, q in pairs] + [(0, 0, 0)] * (15 - len(pairs))
    for mine, theirs in ((0, 6), (1, 11)):
        t.pals[theirs] = [back] + [K.TO_FOREST[mine].get(c, (0, 0, 0)) for c in PRIMARY.pals[mine][1:]]
    split = lambda y: (0, 1) if y < K.ROOF_ROWS else (1, 0)  # noqa: E731
    temple = entries(t, K.temple("falls"), {0: lookup(t.pals[0]), 1: lookup(t.pals[1])}, split)
    cell = building({(2, 4)}, {(2, 5)})
    t.piece("Waterfall temple", temple, cell, GRASS), t.piece("Forest temple", recolour(temple), cell, GRASS)
    for n, (a, b) in zip(("lantern", "spirit house", "roped stone"), small):
        both = Art(a.w, a.h); both.px = [[(p, q) if p else None for p, q in zip(r, s)] for r, s in zip(a.px, b.px)]
        e = entries(t, both, {8: {pq: i + 1 for i, pq in enumerate(pairs)}})
        t.piece("Waterfall " + n, e, stand, GRASS), t.piece("Forest " + n, recolour(e), stand, GRASS)


def volcano(t):
    p = {i: lookup(t.pals[i]) for i in (1, 0)}
    t.piece("Volcano hall", entries(t, D.temple("volcano", "hall"), p), building({(2, 3)}, {(2, 4)}), ROCK)
    t.piece("Volcano shrine", entries(t, D.wide(), p), stand, ROCK), t.piece("Cracked fang", entries(t, D.fang(), p), stand, ROCK)


def desert(t):
    t.piece("Desert temple", entries(t, D.desert(), {5: lookup(t.pals[5])}), building({(2, 1)}, {(2, 2), (2, 3), (2, 4)}), SAND)
    statue(t)


def maps():
    L = {l["id"]: l for l in json.load(open(os.path.join(ROOT, "data/layouts/layouts.json")))["layouts"] if "id" in l}
    M = {}
    for f in glob.glob(os.path.join(ROOT, "data/maps/*/map.json")):
        m = json.load(open(f)); M[m["id"]] = m
    return L, M


def cells(l, key="blockdata_filepath"):
    raw = open(os.path.join(ROOT, l[key]), "rb").read()
    return [struct.unpack_from("<H", raw, i)[0] & 1023 for i in range(0, len(raw), 2)]


def reserve_keeps(kit):
    """the metatiles of gTileset_TosaReserve that are its own: placed on its maps, its props, the viewpoint, this kit's"""
    L, _ = maps()
    placed = {i for l in L.values() if l["secondary_tileset"] in (NAMES["tosa_reserve"], NAMES["tosa_reserve_shrines"]) for k in ("blockdata_filepath", "border_filepath") for i in cells(l, k)}
    return {i for i in placed if i > 511} | set(json.load(open(PROPS))["metatiles"]) | set(LOOKOUT) | set(kit["metatiles"])


def new_dir(rel, src, skip=()):
    d = os.path.join(SEC, rel)
    shutil.rmtree(d, ignore_errors=True); os.makedirs(d + "/palettes")
    for f in ("tiles.png", "metatiles.bin", "metatile_attributes.bin"):
        shutil.copy(os.path.join(SEC, src, f), d)
    for f in sorted(glob.glob(os.path.join(SEC, src, "palettes/*"))):
        if not (f.endswith(".pla") and int(os.path.basename(f)[:2]) in skip):
            shutil.copy(f, d + "/palettes")
    return d


def write_pals(t, which):
    for n in which:
        open(os.path.join(t.dir, "palettes/%02d.pal" % n), "w", newline="").write("JASC-PAL\r\n0100\r\n16\r\n" + "".join("%d %d %d\r\n" % tuple(c) for c in t.pals[n]))


def install():
    old = json.load(open(KIT)) if os.path.exists(KIT) else {}
    kit = {}
    t = Target("tosa_reserve", old.get("tosa_reserve"), blank=seen("tosa_reserve")); common(t); kit[t.rel] = t.write()
    # three tiles short of holding everything, and the sea rock is the one piece that belongs on neither temple's map
    sea = {int(c.split("/")[0], 16) for r in kit["tosa_reserve"]["prefabs"][SEA] for c in r}
    keep = reserve_keeps(kit["tosa_reserve"]) - sea
    new_dir("tosa_reserve_shrines", "tosa_reserve", (6, 8, 11, 12))
    t = Target("tosa_reserve_shrines")
    for i in range(512):
        if i + 512 not in keep:
            t.meta[i], t.attrs[i] = [0] * 8, 0
    t.clear(range(512, 1024)); t.reindex()
    assert not {e >> 12 for m in t.meta for e in m if e & 0x3FF} & {6, 8, 11, 12}
    shrines(t); write_pals(t, (6, 8, 11, 12)); kit[t.rel] = t.write()
    t = Target("lavaridge", old.get("lavaridge"), 450, list(range(160, 164)) + list(range(288, 296)) + list(range(416, 420)), seen("lavaridge")); volcano(t); kit[t.rel] = t.write()
    L, _ = maps()
    sand = {i for l in L.values() if l["name"].startswith("Route111") for i in cells(l) if i > 511}
    new_dir("desert", "mauville"); t = Target("desert")
    sand = {i for i in sand if {e >> 12 for e in t.meta[i - 512] if e & 0x3FF} <= {2, 3, 5}}          # no town or gym walls
    sand |= DESERT
    for i in range(512):
        if i + 512 not in sand:
            t.meta[i], t.attrs[i] = [0] * 8, 0
    t.clear(range(512, 1024)); t.reindex(); desert(t); kit[t.rel] = t.write(); kit["desert"]["route111"] = sorted(sand)
    json.dump(kit, open(KIT, "w"), indent=1)


def write_prefabs():
    kit, data = json.load(open(KIT)), json.load(open(PREFABS))
    data = [p for p in data if not p["name"].startswith("Shrine: ") and p["secondary_tileset"] != NAMES["tosa_reserve_shrines"]]
    n = len(data)
    add = lambda name, sec, rows: data.append({"name": name, "width": len(rows[0]), "height": len(rows), "primary_tileset": "gTileset_General", "secondary_tileset": sec,  # noqa: E731
        "metatiles": [dict(zip(("x", "y", "metatile_id", "collision", "elevation"), (x, y, int(c.split("/")[0], 16), int(c.split("/")[1]), int(c.split("/")[2])))) for y, r in enumerate(rows) for x, c in enumerate(r)]})
    for rel, k in kit.items():
        for name, rows in k["prefabs"].items():
            add("Shrine: " + name, NAMES[rel], rows)
    for name, rows in kit["tosa_reserve"]["prefabs"].items():
        if name != SEA:
            add("Shrine: " + name, NAMES["tosa_reserve_shrines"], rows)
    meta = tsio.Tileset("secondary/tosa_reserve_shrines").metatiles
    for p in [p for p in data[:n] if p["secondary_tileset"] == NAMES["tosa_reserve"]]:
        if all(c["metatile_id"] < 512 or any(meta[c["metatile_id"] - 512]) for c in p["metatiles"]):
            data.append(dict(p, secondary_tileset=NAMES["tosa_reserve_shrines"]))
    json.dump(data, open(PREFABS, "w"), indent=2)
    print("%d prefabs, %d added" % (len(data), len(data) - n))


def render():
    kit, out = json.load(open(KIT)), []
    for rel, k in kit.items():
        pair = tsio.Pair("primary/general", "secondary/" + rel)
        for name, rows in k["prefabs"].items():
            im = Image.new("RGB", (max(64, 16 * len(rows[0])), 16 * len(rows)), S.BG)
            for y, r in enumerate(rows):
                for x, c in enumerate(r):
                    pair.render_meta(im, int(c.split("/")[0], 16), x * 16, y * 16)
            out.append((name, im))
    S.page("r7_installed", "Installed, drawn from the tileset files", "One per Porymap prefab.", out, 6, 3)


def across(m, L, M):
    """(neighbour's name, the metatiles of it that can be seen from map m) for each connection"""
    for c in m.get("connections") or []:
        l = L[M[c["map"]]["layout"]]; g, w, h, d = cells(l), l["width"], l["height"], c["direction"]
        yield M[c["map"]]["name"], {g[y * w + x] for y in range(h) for x in range(w) if d == "up" and y >= h - 8 or d == "down" and y < 8 or d == "left" and x >= w - 9 or d == "right" and x < 9}


def seen(rel):
    """ids a map on this tileset shows across its borders: a blank one must stay blank"""
    L, M = maps()
    return {i for m in M.values() if L.get(m["layout"], {}).get("secondary_tileset") == NAMES[rel] for _, ids in across(m, L, M) for i in ids}


def check():
    L, M = maps()
    have = {i + 512 for i, m in enumerate(tsio.Tileset("secondary/tosa_reserve_shrines").metatiles) if any(m)} - set(json.load(open(KIT))["tosa_reserve_shrines"]["metatiles"])
    for m in sorted(M.values(), key=lambda m: m["name"]):
        if "TosaReserve" not in L.get(m["layout"], {}).get("secondary_tileset", ""):
            continue
        bad = {}
        for name, ids in across(m, L, M):
            n = len({i for i in ids if i > 511} - have)
            if n:
                bad[name] = n
        print("%-20s %s" % (m["name"], "fine" if not bad else "wrong at the edge of " + ", ".join("%s (%d)" % b for b in bad.items())))


if __name__ == "__main__":
    for flag, f in (("--install", install), ("--prefabs", write_prefabs), ("--render", render), ("--check", check)):
        if flag in sys.argv:
            f()
    if len(sys.argv) == 1:
        sys.exit(__doc__)
