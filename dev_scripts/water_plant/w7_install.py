"""W7: put Marlin Co.'s warehouse units into the game, each in its own tileset, from w7_units.py.

usage, from the repo root: .venv/bin/python -B dev_scripts/water_plant/w7_install.py [Unit2 ...] [--dry] [--maps]
--maps also writes each unit's map.json (its people, pallets, warps and signs): not after editing them in Porymap.

Each room: its colours fitted into palettes 6 to 12 (w7_pal.py: near shades merged, the count printed), packed (pack.py), written, rendered back
from the files and compared with the drawing square by square, and registered (graphics.h, metatiles.h, headers.h, tilesets.h,
layouts.json)."""
import json
import os
import struct
from PIL import Image
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE, os.path.join(HERE, "..", "desalination_plant")]
import pack  # noqa: E402    first: it teaches kit.Room to remember its blocks
import kit  # noqa: E402
import w7_pal  # noqa: E402
import w7_units as U  # noqa: E402
import register as REG  # noqa: E402
import w7_ship as S  # noqa: E402

SOLID, FLOOR = 1 << 10, 3 << 12
MB_NON_ANIMATED_DOOR = 0x60


class Packed:
    """what pack.pack reads: the picture, its size, and the block each square was drawn from"""
    def __init__(self, m, im):
        self.im, self.w, self.h = im, m.w, m.h
        self.base = {(x, y): (getattr(m, "sec", U.SEC), m.g[y][x]) for y in range(m.h) for x in range(m.w)}


def snake(s):
    return "".join("_" + c.lower() if c.isupper() and i else c.lower() for i, c in enumerate(s))


def tileset_name(key, prefix="IndustrialPark"):
    return snake(prefix) + "_" + key.lower()          # Unit2 -> industrial_park_unit2, Hold -> matt_ship_hold


def waters(pk):
    """General's moving water under the channels, as the valve hall has it (desalination_plant/install_inside.py): sea colours only"""
    g = kit.pair("desalination_inside")
    pk.waters = []
    for n in (0x14F,):
        for i, e in enumerate(g.meta(n)[:4]):
            t = g.tile(e & 1023)
            p = pk.pals[4]
            w = e & 0xFFF | 4 << 12, tuple(w7_pal.c5(p[v]) for r in t for v in r), i
            if w not in pk.waters:
                pk.waters.append(w)
    import art
    pk.ripple = {w7_pal.c5(c) for c in (*art.SEA, (106, 131, 213), (172, 197, 230))}


def toned_pair(src, tone):
    """a set's own tiles and blocks with its palettes recoloured, registered with kit as src + "@ship" """
    pr = kit.tsio.Pair("primary/general", "secondary/" + src)
    for i in range(6, 16):
        im = Image.new("RGBA", (16, 1))
        for k, c in enumerate(pr.s.pals[i]):
            im.putpixel((k, 0), tuple(c) + (255,))
        im = tone(im)
        pr.s.pals[i] = [im.getpixel((k, 0))[:3] for k in range(16)]
    kit._pairs[src + "@ship"] = pr
    return pr


def install_palswap(key, m, dry):
    """a room whose blocks are another set's, recoloured by palette only (the pump room: the valve hall's): every one of them kept at its
    own number and in its own tile slots, so the 64 valve settings need nothing new; only sheet 30's props are packed into what's left"""
    prefix = m.prefix
    sec, layout = tileset_name(key, prefix), prefix + "_" + key
    tp = toned_pair(m.palswap, m.tone)
    m.sec = m.palswap + "@ship"
    kept = {n for row in m.g for n in row if n >= 512}
    for e in S.door_swapped().values():
        kept |= {v & 0x3FF for v in e if v & 0x3FF >= 512}
    use = {}                                                          # the colours each palette's kept tiles really use
    for n in kept:
        for e in tp.meta(n):
            if e & 1023 >= 512:
                use.setdefault(e >> 12, set()).update(v for r in tp.tile(e & 1023) for v in r)
    im = m.image().convert("RGBA")
    free = {i: [k for k in range(1, 16) if k not in use.get(i, ())] for i in range(6, 13)}
    d2 = lambda p, q: sum((u - v) ** 2 for u, v in zip(p, q))
    allc = [tuple(c) for i in range(13) for c in tp.pal(i)[1:]]
    touched = m.dressed(0) | m.dressed()
    far = sorted({c[:3] for x, y in touched for c in im.crop((x * 16, y * 16, x * 16 + 16, y * 16 + 16)).getdata()
                  if min(d2(c[:3], h) for h in allc) > 28 ** 2})
    slots = [(i, k) for i in (11, 8, 7, 12, 9, 6, 10) for k in free[i]]
    for c, (i, k) in zip(far, slots):                                # colours nothing is near: spare entries, palette 11 first
        tp.s.pals[i][k] = c
    moved, worst, px = 0, 0, im.load()
    for x, y in sorted(touched):                                      # each 8 x 8 of a prop onto the one palette nearest it
        for qx in (0, 8):
            for qy in (0, 8):
                q = [(x * 16 + qx + i, y * 16 + qy + j) for j in range(8) for i in range(8)]
                cs = {px[u][:3] for u in q}
                best = None
                for i in range(13):
                    pal = [tuple(c) for c in tp.pal(i)[1:]]
                    cost = sum(min(d2(c, h) for h in pal) for c in cs)
                    if best is None or cost < best[0]:
                        best = cost, pal
                for u in q:
                    c = px[u][:3]
                    h = min(best[1], key=lambda h: d2(c, h))
                    if w7_pal.c5(h) != w7_pal.c5(c):
                        moved += 1
                        worst = max(worst, d2(c, h) ** .5)
                        px[u] = h + (255,)
    m.picture = im
    print("%s: %d kept blocks, %d far colours added, %d props' pixels moved to a palette's colour, the furthest %d" % (
        m.name, len(kept), min(len(far), len(slots)), moved, worst))
    pals = {i: tp.s.pals[i] for i in range(6, 13)}
    kit._meta.clear()
    pk = pack.Pack(pals)
    pk.keep(tp, sorted(kept))
    pk.kept, pk.home = kept, None
    special = dict(m.special)
    room = Packed(m, im)
    grid = pack.pack(pk, room, m.name, special)
    print("%s: %d tiles of 496, %d blocks of 511, palettes %s" % (sec, sum(t is not None for t in pk.tiles), len(pk.meta), sorted(i for i in pk.pals if i > 5)))
    if pk.why:
        print("squares that don't fit:", pk.why[:8])
        return 1
    height = getattr(m, "height", {})
    cells = [grid[y][x] | (SOLID if (x, y) in m.solid else 0) | height.get((x, y), 3) << 12 for y in range(m.h) for x in range(m.w)]
    m.cells = cells
    if dry:
        return 0
    pack.write(pk, kit.ROOT + "/data/tilesets/secondary/" + sec)
    d = kit.ROOT + "/data/layouts/" + layout
    os.makedirs(d, exist_ok=True)
    open(d + "/map.bin", "wb").write(struct.pack("<%dH" % len(cells), *cells))
    e = pk.quad(tuple([w7_pal.c5((0, 0, 0))] * 64))[0]
    dark = pk.add((e,) * 4 + (0,) * 4, pack.COVERED)
    open(d + "/border.bin", "wb").write(struct.pack("<4H", *[dark | SOLID] * 4))
    bad = pack.same(room, grid, sec)[1]
    print("differs from the drawing at", bad)
    for b in (0, 4, 36, 63):                                          # a few settings, drawn from the installed set
        g = [row[:] for row in grid]
        for (x, y), ent in S.door_swapped().items():
            g[y][x] = ent[b] & 0x3FF
        bb = [q for q in pack.same(Packed(m, S.pump_picture(b)), g, sec)[1] if q in S.door_swapped()]   # the valve squares: the props were fitted
        print("  setting %d differs from its drawing at" % b, bb)
        bad = bad + bb
    write_settings(key, m, {b: [[(S.door_swapped().get((x, y)) or [grid[y][x]] * 64)[b] & 0x3FF for x in range(m.w)] for y in range(m.h)] for b in range(64)})
    register(sec, layout, m, prefix)
    return 1 if bad else 0


def install(key, dry):
    if key == "Deck":
        return install_deck(dry)
    m = (U.UNITS.get(key) or S.ROOMS[key])()
    if getattr(m, "palswap", None):
        return install_palswap(key, m, dry)
    prefix = getattr(m, "prefix", "IndustrialPark")
    sec, layout = tileset_name(key, prefix), prefix + "_" + key
    vs = list(getattr(m, "variants", {}).values())
    settings = S.pump_settings() if getattr(m, "waters", False) else {}
    base = m.image()
    pics = [base] + [v.im for v in vs] + list(settings.values())
    whole = Image.new("RGBA", (base.width, base.height * len(pics)))     # every state fitted to the palettes together
    for i, pic in enumerate(pics):
        whole.paste(pic, (0, i * base.height))
    whole, pals, merged = w7_pal.fit(whole)
    im = whole.crop((0, 0, base.width, base.height))
    for i, v in enumerate(vs):
        v.im = whole.crop((0, (i + 1) * base.height, base.width, (i + 2) * base.height))
    for i, b in enumerate(settings):
        settings[b] = whole.crop((0, (1 + len(vs) + i) * base.height, base.width, (2 + len(vs) + i) * base.height))
    print("%s: %s" % (m.name, w7_pal.report(merged)), merged[:20] if len(merged) > 3 else "")
    pk = pack.Pack(pals)
    pk.kept, pk.home = set(), None
    if settings:
        waters(pk)
    special = dict(m.special)
    if getattr(m, "primary", None) == "building":                     # a Building block's number means nothing over General: never kept
        for y in range(m.h):
            for x in range(m.w):
                if m.g[y][x] < 512 and (x, y) not in special:
                    special[x, y] = kit.pair(m.sec).attr(m.g[y][x]) & 0xFF
    if hasattr(m, "g") and hasattr(m, "sec"):                          # a room cut from another layout keeps its blocks' behaviours
        for y in range(m.h):                                           # (doors, stairs, mats), which packing by picture would lose
            for x in range(m.w):
                if m.g[y][x] >= 512 and (x, y) not in special and kit.pair(m.sec).attr(m.g[y][x]) & 0xFF:
                    special[x, y] = kit.pair(m.sec).attr(m.g[y][x]) & 0xFF
    for q in getattr(m, "doors", ()):
        special[q] = MB_NON_ANIMATED_DOOR
    room = Packed(m, im)
    grid = pack.pack(pk, room, m.name, special)
    for v in getattr(m, "variants", {}).values():                     # puzzle states: their squares packed into the same set
        vs = dict(special)
        vs.update(getattr(v, "special", {}))
        v.blocks = pack.pack(pk, Packed(m, v.im), m.name + " " + v.name, vs)
    packed = {}
    for b, pic in settings.items():                                   # the pump room: the valve squares, for each of the 64 settings
        packed[b] = pack.pack(pk, Packed(m, pic), "%s %d" % (m.name, b), special)
    print("%s: %d tiles of 496, %d blocks of 511, palettes %s" % (sec, sum(t is not None for t in pk.tiles), len(pk.meta), sorted(i for i in pk.pals if i > 5)))
    if pk.why:
        print("squares that don't fit:", pk.why[:8])
        return 1
    e = pk.quad(tuple([w7_pal.c5((0, 0, 0))] * 64))[0]
    dark = pk.add((e,) * 4 + (0,) * 4, pack.COVERED)
    height = getattr(m, "height", {})                                 # raised floors (Unit 3's mezzanine): elevation 4, the rest 3
    cells = [grid[y][x] | (SOLID if (x, y) in m.solid else 0) | height.get((x, y), 3) << 12 for y in range(m.h) for x in range(m.w)]
    m.cells = cells
    if dry:
        return 0
    pack.write(pk, kit.ROOT + "/data/tilesets/secondary/" + sec)
    d = kit.ROOT + "/data/layouts/" + layout
    os.makedirs(d, exist_ok=True)
    open(d + "/map.bin", "wb").write(struct.pack("<%dH" % len(cells), *cells))
    open(d + "/border.bin", "wb").write(struct.pack("<4H", *[dark | SOLID] * 4))
    bad = pack.same(room, grid, sec)[1]
    print("differs from the drawing at", bad)
    for v in getattr(m, "variants", {}).values():
        vb = pack.same(Packed(m, v.im), v.blocks, sec)[1]
        print("  %s differs from its drawing at" % v.name, vb)
        bad = bad + vb
    for b, g in packed.items():
        bb = pack.same(Packed(m, settings[b]), g, sec)[1]
        if bb:
            print("  setting %d differs from its drawing at" % b, bb)
            bad = bad + bb
    write_states(key, m, grid)
    if packed:
        write_settings(key, m, packed)
    register(sec, layout, m, prefix)
    return 1 if bad else 0


# ------------------------------------------------------------------ the deck (phase C): w7_deck.py
MB_LADDER, MB_SOUTH_ARROW_WARP, MB_NORTH_ARROW_WARP = 0x61, 0x65, 0x64
NORMAL = 0x0000


def deck_states():
    """(name, crane places, gate open, door open): the map's own state first, then each one the scripts paint, in their order"""
    return [("Base", {1: 0, 2: 0}, False, False),
            ("C1_lo", {1: 1, 2: 0}, False, False), ("C1_hi", {1: 2, 2: 0}, False, False),
            ("C2_lo", {1: 0, 2: 1}, False, False), ("C2_hi", {1: 0, 2: 2}, False, False),
            ("GateOpen", {1: 0, 2: 0}, True, False), ("DoorOpen", {1: 0, 2: 0}, False, True)]


class DeckRoom:
    name, prefix = "Deck", "MattShip"

    def __init__(self):
        import w7_deck as D
        self.D, self.w, self.h, self.sec = D, D.W, D.H, "tosa_port"
        wet = D.wet_cells()
        self.g = [[0x170 if (x, y) in wet else 1 for x in range(self.w)] for y in range(self.h)]


def deck_cells(D, places, gate, door):
    """each square's collision and elevation in a state, from w7_deck's own squares"""
    g = D.grid_for(places, gate, door)
    out = {}
    for y in range(D.H):
        for x in range(D.W):
            k = g.get((x, y))
            lv = D.level(k) if k else None
            out[x, y] = (0 if lv is not None else 1, D.GROUND if lv is None else lv)
    return out


def deck_fit(m, pics, fixed=None, black=True, tries=1):
    """the deck's pictures (bg, top) -> the bgs and tops in fitted colours, and the palettes. What stands over the moving sea, the deck
    under a crane and the crane itself each have a layer to themselves, so each of their quarters must fit one palette"""
    n, w, h = len(pics), m.w * 16, m.h * 16
    whole = Image.new("RGBA", (w, h * 4 * n))
    sea_px = kit.meta("tosa_port", 0x170).convert("RGBA").load()
    for i, (bg, top) in enumerate(pics):
        whole.paste(bg, (0, i * h))
        whole.paste(top, (0, (n + i) * h))
        over = Image.new("RGBA", (w, h))
        bp, op = bg.load(), over.load()
        for y in range(m.h):
            for x in range(m.w):
                if m.g[y][x] == 0x170:
                    for j in range(16):
                        for k in range(16):
                            c = bp[x * 16 + k, y * 16 + j]
                            if c[:3] != sea_px[k, j][:3]:
                                op[x * 16 + k, y * 16 + j] = c
        whole.paste(over, (0, (2 * n + i) * h))
        under = Image.new("RGBA", (w, h))                               # under a crane the square is one layer, sea and all
        tp = top.load()
        sea_b = kit.meta("tosa_port", 0x170).convert("RGBA").tobytes()
        for y in range(m.h):
            for x in range(m.w):
                cell = bg.crop((x * 16, y * 16, x * 16 + 16, y * 16 + 16))
                if cell.convert("RGBA").tobytes() != sea_b and any(tp[x * 16 + k, y * 16 + j][3] for j in range(16) for k in range(16)):
                    under.paste(bg.crop((x * 16, y * 16, x * 16 + 16, y * 16 + 16)), (x * 16, y * 16))
        whole.paste(under, (0, (3 * n + i) * h))
    whole, pals, merged = w7_pal.fit(whole, alone_from=n * h, fixed=fixed, black=black, tries=tries)
    print("%s: %s" % (m.name, w7_pal.report(merged)), merged[:20] if len(merged) > 3 else "")
    bgs = [whole.crop((0, i * h, w, (i + 1) * h)) for i in range(n)]
    tops = [whole.crop((0, (n + i) * h, w, (n + i + 1) * h)) for i in range(n)]
    return bgs, tops, pals


def deck_pack(pk, m, names, bgs, tops, special):
    """each state's grid: the bg packed as usual, then each square a crane passes over a NORMAL block, the crane on its top layer"""
    sea = kit.meta("tosa_port", 0x170)
    sea_ents = kit.pair("tosa_port").meta(0x170)[:4]
    grids, bad = [], []
    for name, bg, top in zip(names, bgs, tops):
        grid = pack.pack(pk, Packed(m, bg), "deck " + name, special)
        tp = top.load()
        for y in range(m.h):
            for x in range(m.w):
                if not any(tp[x * 16 + i, y * 16 + j][3] for j in range(16) for i in range(16)):
                    continue
                cell = bg.crop((x * 16, y * 16, x * 16 + 16, y * 16 + 16))
                tq = pack.quads(top.crop((x * 16, y * 16, x * 16 + 16, y * 16 + 16)))
                if cell.tobytes() == sea.tobytes():
                    below = list(sea_ents)
                else:
                    got = [pk.quad(q) for q in pack.quads(cell)]
                    if None in got:
                        bad.append((name, x, y, "the deck under the crane needs two palettes"))
                        continue
                    below = [e[0] for e in got]
                over = [pk.quad(q) for q in tq]
                if None in over:
                    bad.append((name, x, y, "the crane needs two palettes"))
                    continue
                grid[y][x] = pk.add(tuple(below) + tuple(e[0] for e in over), NORMAL | special.get((x, y), 0))
        grids.append(grid)
    return grids, bad


def install_deck(dry):
    m = DeckRoom()
    D = m.D
    key, prefix = "Deck", "MattShip"
    sec, layout = tileset_name(key, prefix), prefix + "_" + key
    states = deck_states()
    pics = [D.picture(p, g, d) for _, p, g, d in states]
    bgs, tops, pals = deck_fit(m, pics)
    pk = pack.Pack(pals)
    pk.kept, pk.home = set(), None
    special = {D.HATCH: MB_LADDER, D.SHORTCUT: MB_LADDER, D.TOWER_DOOR: MB_NON_ANIMATED_DOOR, D.ARRIVE: MB_SOUTH_ARROW_WARP,
               (D.LADDER_GAP[0], D.LANDING_ROW): MB_NORTH_ARROW_WARP}     # the landing: out of reach here, the way aboard in the anchorage
    grids, bad = deck_pack(pk, m, [s[0] for s in states], bgs, tops, special)
    print("%s: %d tiles of 496, %d blocks of 511, palettes %s" % (sec, sum(t is not None for t in pk.tiles), len(pk.meta), sorted(i for i in pk.pals if i > 5)))
    if pk.why or bad:
        print("squares that don't fit:", (pk.why + bad)[:8])
        return 1
    cellinfo = [deck_cells(D, p, g, d) for _, p, g, d in states]
    entry = lambda i, x, y: grids[i][y][x] | cellinfo[i][x, y][0] << 10 | cellinfo[i][x, y][1] << 12
    cells = [entry(0, x, y) for y in range(m.h) for x in range(m.w)]
    m.cells = cells
    if dry:
        return 0
    pack.write(pk, kit.ROOT + "/data/tilesets/secondary/" + sec)
    d = kit.ROOT + "/data/layouts/" + layout
    os.makedirs(d, exist_ok=True)
    open(d + "/map.bin", "wb").write(struct.pack("<%dH" % len(cells), *cells))
    open(d + "/border.bin", "wb").write(struct.pack("<4H", *[0x170 | SOLID] * 4))
    for (name, *_), bg, top, grid in zip(states, bgs, tops, grids):
        want = bg.copy()
        want.alpha_composite(top)
        room = Packed(m, want)
        b = pack.same(room, grid, sec)[1]
        print("  %s differs from its drawing at" % name, b)
        bad += b
    out = ["// Made by dev_scripts/water_plant/w7_install.py from w7_deck.py: don't edit. The deck's states, each the squares it repaints",
           "// {x, y, block | collision | elevation}: each state's squares, then the same squares as the map has them (_Undo). The tops",
           "// of the cranes' boxes are elevation 5, the deck under them 3, so each square's height is painted with it."]
    for i, (name, *_) in enumerate(states[1:], 1):
        sq = [(x, y) for y in range(m.h) for x in range(m.w) if entry(i, x, y) != entry(0, x, y)]
        for nm, k in ((name, i), (name + "_Undo", 0)):
            out.append("static const struct MarlinSquare sDeck_%s[] = {" % nm)
            out += ["    {%d, %d, 0x%04X}," % (x, y, entry(k, x, y)) for x, y in sq]
            out.append("};")
    p = kit.ROOT + "/src/data/marlin_co_deck.h"
    open(p, "w").write("\n".join(out) + "\n")
    print("wrote", p)
    register(sec, layout, m, prefix)
    return 1 if bad else 0


def write_settings(key, m, packed):
    """the pump room: src/data/matt_ship_pumproom.h, each valve square's block and collision for each of the 64 settings"""
    ds = S.door_swapped()
    out = ["// Made by dev_scripts/water_plant/w7_install.py from w7_ship.py: don't edit. The pump room's valve squares, for each of the",
           "// 64 settings: block | collision. The water is the Desalination Plant valve hall's; the watertight door opens on tank water"]
    out.append("static const struct { u8 x; u8 y; u16 blocks[64]; } sPumpSquares[] =\n{")
    for (x, y), e in sorted(ds.items(), key=lambda q: (q[0][1], q[0][0])):
        bl = [packed[b][y][x] | (SOLID if e[b] & 0xC00 else 0) for b in range(64)]
        out.append("    {%d, %d, {%s}}," % (x, y, ", ".join("0x%04X" % v for v in bl)))
    out.append("};")
    V = S.valves()
    out.append("static const u8 sPumpEnds[64] = {%s};" % ", ".join(
        {S.INLET: "PUMP_TO_INLET", S.HALL_WON: "PUMP_TO_BALLAST_INLET"}.get(V.flow(b)[2], "PUMP_TO_" + ("BILGE" if V.flow(b)[2] == "the outfall" else "CAP"))
        for b in range(64)))
    p = kit.ROOT + "/src/data/matt_ship_%s.h" % key.lower()
    open(p, "w").write("\n".join(out) + "\n")
    print("wrote", p)


def write_states(key, m, grid):
    """every square a puzzle state repaints: src/data/marlin_co_<unit>.h, read by src/marlin_co.c"""
    vs = getattr(m, "variants", {})
    if not vs:
        return
    out = ["// Made by dev_scripts/water_plant/w7_install.py from w7_units.py: don't edit. %s's puzzle states, each the squares it repaints" % m.name,
           "// {x, y, block | collision}: each state's squares, then the same squares as the map has them (_Undo). Heights stay the map's."]
    for v in vs.values():
        cells = [(x, y, v.blocks[y][x] | (SOLID if (x, y) in getattr(v, "solid", m.solid) else 0)) for y in range(m.h) for x in range(m.w)
                 if v.blocks[y][x] != grid[y][x] or getattr(v, "solid", m.solid) != m.solid and ((x, y) in m.solid) != ((x, y) in v.solid)]
        back = [(x, y, grid[y][x] | (SOLID if (x, y) in m.solid else 0)) for x, y, _ in cells]
        for nm, cs in ((v.name, cells), (v.name + "_Undo", back)):
            out.append("static const struct MarlinSquare s%s_%s[] = {" % (key, nm))
            out += ["    {%d, %d, 0x%03X}," % c for c in cs]
            out.append("};")
    p = kit.ROOT + "/src/data/marlin_co_%s.h" % key.lower()
    open(p, "w").write("\n".join(out) + "\n")
    print("wrote", p)


def register(sec, layout, m, prefix="IndustrialPark"):
    os.chdir(kit.ROOT)
    REG.SETS.clear()
    where = "on Matt's ship off Wavebreak Town" if prefix == "MattShip" else "at the Industrial Park"
    REG.SETS[sec] = "Marlin Co.'s %s %s, W7 (dev_scripts/water_plant/w7_install.py)" % (m.name, where)
    REG.MAPS.clear()
    REG.MAPS[prefix] = (m.w, m.h, {layout.split("_", 1)[1]: sec})
    REG.main()


if __name__ == "__main__":
    keys = [a for a in sys.argv[1:] if not a.startswith("--")] or list(U.UNITS) + list(S.ROOMS) + ["Deck"]
    sys.exit(max(install(k, "--dry" in sys.argv) for k in keys))
