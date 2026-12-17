"""Pack the plant's three rooms into two tilesets and write their maps. gTileset_DesalinationInside: the filter and valve halls.
gTileset_DesalinationBoiler: the boiler hall.

  DesalinationPlant_FilterHall   30 x 20
  DesalinationPlant_ValveHall    37 x 22   drawn for all 64 settings of its six valves; what changes goes into src/data/valve_hall.h
  DesalinationPlant_BoilerHall   22 x 27   as you walk in; Boiler 2's fire and the rubble are a few squares more, in the same header

The water in the channels and basins is General's, moving: the filtered water is the same tiles in a palette of its own. Boiler 2 has a palette to itself as
well, in Boiler 1's order, so lighting it is a change of palette.
usage: install_inside.py [--dry] [--look DIR]   (DIR: pictures of the installed rooms)"""
import os
import struct
import sys

import pack
import art
import art_depth
import art_game
import interior as it
import kit
import valves
from PIL import Image

c5 = pack.c5
SOLID = 1 << 10
B2 = 11                                                              # Boiler 2's palette
MB_DOOR, MB_COUNTER, MB_SOUTH = 0x60, 0x80, 0x65
steel = [tuple(c) for c in kit.pair("facility").pal(6)]


FLOOR = sorted({c[:3] for c in kit.meta("facility", 0x228).get_flattened_data()})      # in Boiler 1's spare places, for where floor, kerb and water meet


def palettes():
    print("floor", FLOOR)
    g = [tuple(c) for c in kit.pair("facility").pal(4)]
    fresh = [art.TO_FRESH.get(c, None) if i in (7, 8, 9, 10, 11, 12, 13, 14) else None for i, c in enumerate(g)]
    extra = [art.RED, art_depth.MAROON, art.D, art.S, art.W, art.PINK]
    fresh = [(0, 0, 0)] + [extra[i - 1] if i <= 6 else fresh[i] for i in range(1, 15)] + [art.ROSE]
    one = sorted({c[:3] for c in art_depth.big_boiler("cold").get_flattened_data() if c[3]})
    fire = [c for k in ("banked", "lit") for c in art.EMBER[k]]
    fire = list(dict.fromkeys(c for c in fire if c not in one))
    assert len(one) + max(len(FLOOR), len(fire)) <= 15
    cold = [(0, 0, 0)] + one + fire
    hot = [(0, 0, 0)] + [art.hot(Image.new("RGBA", (1, 1), c + (255,))).getpixel((0, 0))[:3] for c in one] + fire
    print("Boiler 1 colours", len(one), "fire", len(fire))
    return {6: steel, 7: kit.pair("facility").pal(7), 8: kit.pair("facility").pal(8), 9: [(0, 0, 0)] + list(art_depth.PLANT), 10: [(0, 0, 0)] + one + FLOOR, B2: cold, 12: fresh}, hot


def packer(pals):
    """Boiler 2's palette is left out, so that nothing else can end up in it"""
    pk = pack.Pack({i: p for i, p in pals.items() if i != B2})
    g = kit.pair("facility")
    pk.waters = []
    for n in (0x14F, 0x2A7):
        for i, e in enumerate(g.meta(n)[:4]):
            t = g.tile(e & 1023)
            for slot in (4, 12):
                p = pk.pals[slot]
                w = e & 0xFFF | slot << 12, tuple(c5(p[v]) for r in t for v in r), i
                if w not in pk.waters:
                    pk.waters.append(w)
    pk.ripple = {c5(c) for c in (*art.SEA, *art.FRESH[1:], (106, 131, 213), (172, 197, 230))}
    return pk


def boiler2(pk, m, cold):
    """Boiler 2 goes on in its own palette only: {square: its four top tiles}. The tiles are Boiler 1's where they are the same"""
    out, idx = {}, {c5(c): k for k, c in reversed(list(enumerate(cold))) if k}
    for y in range(9):
        for x in range(6):
            q4 = []
            for q in pack.quads(m.two.crop((x * 16, y * 16, x * 16 + 16, y * 16 + 16))):
                if not any(q):
                    q4.append(0)
                    continue
                t = tuple(tuple(idx[c] if c else 0 for c in q[j:j + 8]) for j in range(0, 64, 8))
                q4.append(own(pk, t) | B2 << 12)
            out[15 + x, y] = q4
    return out


def own(pk, t):
    """a tile by its numbers, whatever the palette"""
    for n, u in enumerate(pk.tiles):
        for f in range(4) if u else ():
            if pack.flip(tuple(map(tuple, u)), f & 1, f >> 1) == t:
                return 512 + n | f << 10
    n = next(k for k in range(1, pk.limit) if pk.tiles[k] is None)
    pk.tiles[n] = t
    pk.learn(512 + n, t, [10])
    return 512 + n


def main():
    pals, hot = palettes()
    inside, boiler = packer(pals), packer(pals)
    halls = {"filter": it.filter_hall(art_game, False), **{"v%d" % b: hall(b) for b in range(64)}}
    boil = {s: it.boiler_hall(art_game, False, s) for s in ("arrive", "lit", "last")}
    for s, m in boil.items():                                        # cold, whatever the scene: its heat is a palette
        m.two = art_depth.big_boiler("banked" if s == "arrive" else "lit")
    two = {}
    for s, m in boil.items():                                        # Boiler 2 first, so Boiler 1 finds the same tiles
        two[s] = boiler2(boiler, m, pals[B2])
        m.two, m.drum = None, m.two
    grid, inside.bent = {}, {}
    for pk, rooms in ((inside, halls), (boiler, boil)):
        for s, m in rooms.items():
            wet = fluid(pk, m) if s[0] == "v" else {}
            m.want = m.im.copy()
            for x, y in wet:                                         # these are done: hide them from the packer
                m.im.paste(kit.meta("facility", it.F), (x * 16, y * 16))
                m.base[x, y] = "facility", it.F
            grid[s] = quiet(pk, m, s, SPECIAL.get(s if s[0] != "v" else "v", {}))
            for (x, y), k in wet.items():
                grid[s][y][x] = k
    for s in two:
        for (x, y), q4 in two[s].items():
            e = list(boiler.meta[grid[s][y][x]]) if grid[s][y][x] >= 512 else list(kit.pair("facility").meta(grid[s][y][x]))
            if any(a and b & 1023 for a, b in zip(q4, e[4:])):
                boiler.why.append((s, x, y, "boiler over two layers"))
            grid[s][y][x] = boiler.add(tuple(e[:4] + [a or b for a, b in zip(q4, e[4:])]), pack.COVERED)
    for n, pk in (("inside", inside), ("boiler", boiler)):
        print(n, "tiles", sum(t is not None for t in pk.tiles), "of 496, blocks", len(pk.meta), "of 511, squares that don't fit", pk.why[:8])
    print("corners where a colour gave way", len(inside.bent), inside.bent)
    if inside.why or boiler.why or "--dry" in sys.argv:
        return 1 if inside.why or boiler.why else 0
    boiler.pals[B2] = pals[B2]
    return finish(inside, boiler, {**halls, **boil}, grid, hot)


SPECIAL = {"filter": {(25, 1): MB_DOOR, (13, 17): MB_SOUTH, (14, 17): MB_SOUTH}, "v": {(12, 1): MB_DOOR, (29, 19): MB_SOUTH, (30, 19): MB_SOUTH},
           **{s: {(10, 24): MB_SOUTH, (11, 24): MB_SOUTH} for s in ("arrive", "lit", "last")}}


BLACK = 1023
MARK = {"sea": (8, 0, 0), "fresh": (16, 0, 0), None: (24, 0, 0)}


def hall(b):
    """the valve hall, with what every channel and basin holds marked in flat colours: (the room, the marks)"""
    m, real = valves.room(b, art_game, False), art_depth.water
    art_depth.water = lambda s: Image.new("RGBA", (16, 16), MARK[s] + (255,))
    k = valves.room(b, art_game, False)
    art_depth.water = real
    m.marks = k.im
    return m


def fluid(pk, m):
    """the squares with a channel or a basin in them: what it holds goes underneath, and the stonework on top is the same whatever that is"""
    kind = {v: k for k, v in MARK.items()}
    seas = {"sea": [pk.waters[i] for i in range(0, len(pk.waters)) if pk.waters[i][0] >> 12 == 4][:4], "fresh": [w for w in pk.waters if w[0] >> 12 == 12][:4]}
    bed = pack.quads(art_depth.water(None))
    out = {}
    near = lambda c, p: min(p, key=lambda q: sum((i - j) ** 2 for i, j in zip(c, q)))
    for y in range(m.h):
        for x in range(m.w):
            box = (x * 16, y * 16, x * 16 + 16, y * 16 + 16)
            k, c = m.marks.crop(box).load(), m.im.crop(box).load()
            if not any(k[i, j][:3] in kind for i in range(16) for j in range(16)):
                continue
            ent = [0] * 8
            for i in range(4):
                cells = [(i % 2 * 8 + a, i // 2 * 8 + b) for b in range(8) for a in range(8)]
                n = {}
                for q in cells:
                    if k[q][:3] in kind:
                        n[kind[k[q][:3]]] = n.get(kind[k[q][:3]], 0) + 1
                top = [c5(c[q]) for q in cells]
                if not n:
                    e = pk.quad(tuple(top))
                    if e:
                        ent[i] = e[0]
                        continue
                    g = pack.quads(kit.meta("facility", m.base[x, y][1]))[i]
                    ent[i], ent[i + 4] = pk.quad(g)[0], pk.quad(tuple(None if a == b else a for a, b in zip(top, g)))[0]
                    continue
                s = "sea" if "sea" in n and "fresh" in n else max(n, key=lambda q: (n[q], str(q)))
                ent[i] = pk.quad(bed[i])[0] if s is None else next(w[0] for w in seas[s] if w[2] == i)
                two = {"sea", "fresh"} <= set(n)
                top = [None if kind.get(k[q][:3], 0) == s else t for q, t in zip(cells, top)]
                if two:
                    top = [None if t is None else near(t, pk.index[12]) for t in top]
                e = pk.quad(tuple(top))
                if e is None:
                    p = min(pk.index.values(), key=lambda p: sum(sum((i - j) ** 2 for i, j in zip(t, near(t, p))) for t in top if t))
                    top = [None if t is None else near(t, p) for t in top]
                    pk.bent[x, y, i] = pk.bent.get((x, y, i), 0) + 1
                    e = pk.quad(tuple(top))
                ent[i + 4] = e[0]
            out[x, y] = pk.add(tuple(ent), pack.COVERED)
    return out


def quiet(pk, m, s, special={}):
    import contextlib
    import io
    with contextlib.redirect_stdout(io.StringIO()):
        return pack.pack(pk, m, s, special)


def finish(inside, boiler, rooms, grid, hot):
    def cells(s):
        m, sp, out = rooms[s], SPECIAL.get(s if s[0] != "v" else "v"), []
        for y in range(m.h):
            for x in range(m.w):
                shut = m.solid[y][x] or s in ("arrive", "lit", "last") and y < 2       # nobody but Torrent leaves by the outfall
                out.append(grid[s][y][x] | (SOLID if shut else 0 if sp.get((x, y)) == MB_DOOR else 3 << 12))
        return out
    for pk in (inside, boiler):                                      # nothing at all, for outside the walls
        assert BLACK not in pk.meta and pk.pals[8][15] == (0, 0, 0)
        pk.meta[BLACK], pk.attr[BLACK] = (own(pk, ((15,) * 8,) * 8) | 8 << 12,) * 4 + (0,) * 4, pack.COVERED
    pack.write(inside, kit.ROOT + "/data/tilesets/secondary/desalination_inside"), pack.write(boiler, kit.ROOT + "/data/tilesets/secondary/desalination_boiler")
    for name, s in (("FilterHall", "filter"), ("ValveHall", "v%d" % valves.BITS), ("BoilerHall", "arrive")):
        d = kit.ROOT + "/data/layouts/DesalinationPlant_" + name
        os.makedirs(d, exist_ok=True)
        v = cells(s)
        open(d + "/map.bin", "wb").write(struct.pack("<%dH" % len(v), *v))
        open(d + "/border.bin", "wb").write(struct.pack("<4H", *[BLACK | SOLID] * 4))
    # ---- what the scenes and the valves change
    w = valves.W
    each = [cells("v%d" % b) for b in range(64)]
    vary = [i for i in range(w * valves.H) if len({e[i] for e in each}) > 1]
    kinds = {"the outfall": "OUTFALL", "Boiler 1": "BOILER", "Boiler 1's salt trap": "SALT", "a blank end": "BLANK", "the filters": "FILTERS", "the filters, wrong way": "FILTERS"}
    ends = []
    for b in range(64):
        wet, sides, end = valves.flow(b)
        (v, d), top = list(sides)[-1], valves.CX[valves.TERM.index(valves.BOILER) - valves.NH]
        x, y = valves.CX[v % valves.C], valves.CY[v // valves.C]
        if kinds[end] in ("BOILER", "SALT"):
            x, y = top, 2
        elif kinds[end] == "FILTERS":
            x = 30
        elif kinds[end] == "OUTFALL":
            x, y = valves.CX[valves.TERM.index(valves.OUTFALL) - valves.NH - valves.R * valves.C], valves.H - 5
        ends.append((kinds[end], x, y))
    first, lit, last = cells("arrive"), cells("lit"), cells("last")
    W = it.BW
    c = lambda p: "RGB2(%d, %d, %d)" % c5(p)
    with open(kit.ROOT + "/src/data/desalination_plant.h", "w") as f:
        f.write("// Written by dev_scripts/desalination_plant/install_inside.py: what changes on the maps of the Desalination Plant\n\n")
        f.write("#define VALVES_AT_START %d // a bit for each of the six valves\n#define VALVE_HALL_WIDTH %d\n#define VALVE_HALL_HEIGHT %d\n\n" % (valves.BITS, valves.W, valves.H))
        f.write("enum { WATER_TO_BLANK, WATER_TO_OUTFALL, WATER_TO_FILTERS, WATER_TO_SALT, WATER_TO_BOILER };\n\n")
        f.write("// the six handwheels, one to a valve\nstatic const struct Coords8 sWheels[] =\n{\n")
        for v, q in valves.WHEELS:
            f.write("    {%d, %d},\n" % (valves.CX[v % valves.C] + (2 if q & 1 else -2), valves.CY[v // valves.C] + (1 if q & 2 else -1)))
        f.write("};\n\n// where the water ends up, for each setting of the valves\nstatic const struct { u8 kind; u8 x; u8 y; } sWaterEnds[] =\n{\n")
        for k, x, y in ends:
            f.write("    {WATER_TO_%s, %d, %d},\n" % (k, x, y))
        f.write("};\n\n// every square that looks different, or can or can't be walked on, depending on the valves: the map's block for each setting\n")
        f.write("static const struct { u8 x; u8 y; u16 blocks[64]; } sValveHallSquares[] =\n{\n")
        for i in vary:
            f.write("    {%d, %d, {%s}},\n" % (i % w, i // w, ", ".join("0x%04X" % e[i] for e in each)))
        f.write("};\n\n")
        for name, new, old, what in (("sBoiler2Lit", lit, first, "Boiler 2's fire door, once it's lit"), ("sBoilerHallRubble", last, lit, "bits of the roof, on the floor")):
            f.write("// %s\nstatic const struct BoilerHallSquare %s[] =\n{\n" % (what, name))
            f.writelines("    {%d, %d, 0x%04X},\n" % (i % W, i // W, new[i]) for i in range(len(new)) if new[i] != old[i])
            f.write("};\n\n")
        f.write("// Boiler 2's own palette, hot\nstatic const u16 sBoiler2Hot[16] =\n{\n    %s\n};\n" % ", ".join(c(p) for p in (hot + [(0, 0, 0)] * 16)[:16]))
    print("squares the valves change", len(vary), " Boiler 2", sum(a != b for a, b in zip(lit, first)), " rubble", sum(a != b for a, b in zip(last, lit)))
    # ---- check: draw the installed sets and compare
    for s, sec in (("filter", "inside"), *(("v%d" % b, "inside") for b in (valves.BITS, 0, 9, 41, 63)), ("arrive", "boiler")):
        m = rooms[s]
        m.im, m.two = m.want, getattr(m, "drum", None)
        im, bad = pack.same(m, grid[s], "desalination_" + sec)
        print(s, "squares that differ from the drawing:", len(bad), bad[:20])
        im.convert("RGB").save(sys.argv[sys.argv.index("--look") + 1] + "/%s.png" % s) if "--look" in sys.argv else None
    return 0


if __name__ == "__main__":
    sys.exit(main())
