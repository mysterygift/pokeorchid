"""Pack the Power Plant's outdoor map (exterior.py) into the game: a tileset of its own, primary and secondary, and the map.

  data/tilesets/primary/power_plant_outside/, data/tilesets/secondary/power_plant_outside/
  data/layouts/PowerPlant/map.bin, border.bin          the plant before anything happens: lights on, gates open, turbines turning
  dev_scripts/power_plant/outside.json                 metatiles of every cell that changes, in the plant's three states (for the story and the puzzle)

Fixed slots: General's water, shores and flowers (primary) and the turbines' blades (secondary 1-337) are animated, so they stay where the
animation code writes them. Metatiles taken from Tosa Port as they are keep their ids: Senoko City draws this map's top rows with its own tileset.
usage: .venv/bin/python -B dev_scripts/power_plant/install_outside.py [--write]     (close Porymap first; without --write it only counts)"""
import json, os, struct, sys
from collections import Counter, defaultdict
import exterior as E
import art, ppkit as K, yard_art as Y
import tsio
from exterior import G, TAR, QUAY, SEA, SAND, COB, T, W as EW, H
from PIL import Image

ROOT = tsio.ROOT
LEFT, RIGHT = 8, 6                                         # columns of trees and sea, so the screen never shows the border on land
W = LEFT + EW + RIGHT
WRITE = "--write" in sys.argv
NAME = "power_plant_outside"
NORMAL, COVERED = 0x0000, 0x1000
port = K.P("gTileset_TosaPort"); wind = tsio.Pair("primary/general", "secondary/wind_power_plant")
ANIM = set(range(432, 462)) | set(range(464, 474)) | set(range(480, 490)) | set(range(508, 512))      # General's slots that move
SPIN = range(512 + 1, 512 + 338)                                                                       # the blades


# ------------------------------------------------------------------ a tile: None, ("fix", entry) or ("px", 64 colours)
def px(pair, e):
    t, cols = pair.tile(e & 1023), pair.pal(e >> 12)
    r = [[cols[c] if c else None for c in row] for row in t]
    if e >> 10 & 1: r = [q[::-1] for q in r]
    if e >> 11 & 1: r = r[::-1]
    return tuple(tuple(c) if c else None for q in r for c in q)


def from_entry(pair, e, bottom=False):
    n = e & 1023
    if n in ANIM: return ("fix", e)
    if pair is wind and n in SPIN: return ("fix", e)
    p = px(pair, e)
    return ("px", p) if any(p) else None


def pixels(t):
    if t is None: return (None,) * 64
    return t[1] if t[0] == "px" else px(wind if (t[1] & 1023) >= 512 else port, t[1])


def merge(low, up):
    if up is None: return low
    a, b = pixels(low), pixels(up)
    return ("px", tuple(v or u for u, v in zip(a, b)))


def crop(im, x, y, k):
    """quarter k of the cell at pixel (x, y)"""
    q = im.crop((x + k % 2 * 8, y + k // 2 * 8, x + k % 2 * 8 + 8, y + k // 2 * 8 + 8))
    return tuple((c[:3] if len(c) == 3 or c[3] else None) for c in q.get_flattened_data())


# ------------------------------------------------------------------ the ground, then everything on it
class Cell:
    __slots__ = ("src", "q", "attr", "tur")

    def __init__(self, src, q, attr): self.src, self.q, self.attr, self.tur = src, q, attr, None


def meta_cell(sec, m):
    p = K.P("gTileset_" + sec); e = p.meta(m)
    return Cell((sec, m), [[from_entry(p, e[k]), from_entry(p, e[4 + k])] for k in range(4)], p.attr(m))


base = {}
for y in range(H):
    for x in range(EW):
        srcs = E.ground[x, y]
        if len(set(srcs)) == 1: c = meta_cell(*srcs[0])
        else:
            parts = [meta_cell(*s) for s in srcs]; c = Cell(None, [parts[k].q[k] for k in range(4)], K.P("gTileset_TosaPort").attr(srcs[0][1]))
        for k in range(4):                                 # kerbs, corners and the turned edge were painted by hand
            want = crop(E.clean[0], x * T, y * T, k); have = pixels(merge(c.q[k][0], c.q[k][1]))
            if want != have: c.q[k] = [("px", want), None]; c.src = None
        base[x, y] = c


def copy(c):
    n = Cell(c.src, [list(q) for q in c.q], c.attr); n.tur = c.tur; return n


SHADOW = {TAR: (98, 98, 123), COB: (164, 156, 164), G: (65, 180, 131), SEA: (57, 82, 156), QUAY: (164, 156, 164), SAND: (205, 156, 82)}
FLAT = {"beam h", "beam h post", "beam v", "crack", "oil", "scorch", "sea rock", "pipe end"}      # the player is drawn over these
kit = json.load(open(os.path.join(ROOT, "prefabs.json")))
TURB = {(q["name"]): q["metatiles"] for q in kit if q.get("secondary_tileset") == "gTileset_WindPowerPlant"}


def build(state):
    """state: 'calm' (before the bang), 'bang' (as the mockup), 'saved'"""
    cells = {k: copy(c) for k, c in base.items()}; over = defaultdict(list); notes = []
    def stamp(sec, m, x, y):
        if (x, y) in cells: cells[x, y] = meta_cell(sec, m); over[x, y] = []
    def lay(name, a, X, Y_):
        im = a.image(); flat = name in FLAT or name.startswith("landing")
        for y in range(Y_ // T, (Y_ + a.h + 4) // T + 1):
            for x in range(X // T, (X + a.w + 4) // T + 1):
                if (x, y) not in cells: continue
                out = [None] * 256; hit = False
                for j in range(T):
                    for i in range(T):
                        u, v = x * T + i - X, y * T + j - Y_
                        if 0 <= u < a.w and 0 <= v < a.h and a.px[v][u]: out[j * T + i] = tuple(a.px[v][u][:3]); hit = True
                        elif (u, v) in a.shadow: out[j * T + i] = SHADOW[E.at(x, y)]
                if any(out): over[x, y].append((name, flat, out, hit))
    for name, a, X, Y_ in E.decals:
        if name == "scorch" and state == "calm": continue
        lay(name, a, X, Y_)
    ev = []
    for (x, y) in sorted(E.trees, key=lambda q: q[1]):     # as exterior.draw_trees
        if not all(E.g[min(y + j, H - 1)][min(x + i, EW - 1)] == G for i in (0, 1) for j in (0, 1)): continue
        if (x, y - 2) not in E.trees and y > 0 and E.g[y - 1][x] == G and not E.solid[y - 1][x]:
            for i, m in enumerate((462, 463)): ev.append((-1, ("meta", "TosaPort", [(x + i, y - 1, m)])))
        for i in (0, 1): ev.append((-1, ("meta", "TosaPort", [(x + i, y, 468 + i), (x + i, y + 1, (484 if (x, y + 2) in E.trees else 476) + i)])))
    h = E.hall_image(state != "bang"); ha = art.Art(h.width, h.height)
    for j in range(h.height):
        for i in range(h.width):
            c = h.getpixel((i, j)); ha.px[j][i] = c[:3] if c[3] else None
    ev.append((E.hall_at[1] + 9, ("art", "hall", ha, E.hall_at[0] * T, E.hall_at[1] * T)))
    ev += [(k, go.rec) for k, go in E.things]
    for _, rec in sorted(ev, key=lambda q: q[0]):
        if rec[0] == "meta":
            if state == "calm" and rec[1] == "ChanguAirport" and {m for _, _, m in rec[2]} & {783, 791}: continue      # cones come with the bang
            for x, y, m in rec[2]: stamp(rec[1], m, x, y)
        elif rec[0] == "step":
            x, y = rec[1:]; c = cells[x, y]
            for k in range(4):
                p = list(pixels(merge(*c.q[k])))
                for n, v in enumerate(p):
                    i, j = n % 8 + k % 2 * 8, n // 8 + k // 2 * 8
                    if v in ((115, 197, 164), (164, 213, 197), (65, 180, 131)): p[n] = (189, 205, 230) if i + j < 24 else (156, 180, 222)
                c.q[k] = [("px", tuple(p)), None]
            c.src = None
        elif rec[0] == "art":
            _, name, a, X, Y_ = rec
            if state == "calm":
                if name == "flame": continue
                if name == "transformer, blown": a = art.transformer_v2()
                if name == "wires, snapped": a = Y.wires_v2()
            if state == "saved" and name == "flame": continue
            if state != "bang": a = {"gate across": art.gate_v2(True, True, True), "gate along": art.gate_v2(False, True, True), "panel": art.panel_v2(1, True)}.get(name, a)
            lay(name, a, X, Y_)
        elif rec[0] == "turbine":
            _, size, sea, X, Y_ = rec
            for q in TURB["Wind turbine: %s, on %s" % (size, "the sea" if sea else "grass")]:
                x, y = X + q["x"], Y_ + q["y"]
                if (x, y) not in cells: continue
                e = wind.meta(q["metatile_id"]); at = wind.attr(q["metatile_id"])
                cells[x, y].tur = ([from_entry(wind, v) for v in e[:4]], [from_entry(wind, v) for v in e[4:8]], at & 0xF000, (list(e[:4])), name_of(size, sea), q["collision"])
                over[x, y] = [("under",)] + over[x, y] if False else over[x, y]
    # ---- each cell to two layers
    out = {}
    for (x, y), c in cells.items():
        ov = over[x, y]; layer = c.attr & 0xF000; q = [list(v) for v in c.q]; src = c.src
        if ov:
            src = None; up = [[None] * 64 for _ in range(4)]
            for name, flat, p, hit in ov:
                for n, v in enumerate(p):
                    if v: up[(n // T // 8) * 2 + n % T // 8][(n // T % 8) * 8 + n % T % 8] = v
            walk = not E.solid[y][x]; top = walk and not all(f for _, f, _, h_ in ov if h_) and any(h_ for *_, h_ in ov)
            q = [[merge(b, t) if t else b, ("px", tuple(u)) if any(u) else None] for (b, t), u in zip(q, up)]
            layer = NORMAL if top else COVERED
        if c.tur:
            tb, tt, tl, raw, _, _ = c.tur; src = None
            plain = c.src in (("TosaPort", 1), ("TosaPort", 368)) and not ov
            for k in range(4):
                b, t = q[k]
                if t: b = merge(b, t)
                if plain: b = tb[k]
                elif tb[k] and tb[k] != base_tile(c, k):     # the pad's shade on other ground: leave that ground as it is, unless the pad itself is there
                    g_ = pixels(from_entry(port, port.meta(1)[k])); w_ = pixels(tb[k])
                    if E.at(x, y) == G: b = ("px", tuple(v if v != u else o for u, v, o in zip(g_, w_, pixels(b))))
                if tt[k] is None and b is None: b = None
                q[k] = [b, tt[k]]
            if any(tt): layer = tl if not ov or tl == NORMAL else layer
        for k in range(4):                                 # an opaque top hides what's under it
            if q[k][1] and q[k][1][0] == "px" and all(q[k][1][1]) and layer == COVERED: q[k] = [q[k][1], None]
        out[x, y] = (src, tuple(tuple(v) for v in q), layer, behaviour(x, y, c))
    return out


name_of = lambda size, sea: (size, sea)
base_tile = lambda c, k: None


def behaviour(x, y, c):
    if (x, y) == HALL_DOOR: return DOOR
    b = c.attr & 0xFF; k = E.at(x, y)
    if (x, y) in E.tag and E.tag[x, y] == "beam":
        return BEAM["UP_DOWN" if (x - 1, y) not in E.tag and (x + 1, y) not in E.tag else "ACROSS_WINDY" if y == WINDY else "ACROSS"]
    if k in (G, QUAY, TAR) and not E.solid[y][x]:           # nobody steps off a quay or a bank into the sea, or climbs out on to one
        s = "".join(n for n, i, j in (("SOUTH", 0, 1), ("NORTH", 0, -1), ("EAST", 1, 0), ("WEST", -1, 0)) if E.at(x + i, y + j) == SEA and (x + i, y + j) not in E.tag and (E.W > x + i >= 0))
        if s: return MB[{"SOUTHNORTH": "SOUTH_AND_NORTH", "EASTWEST": "WEST_AND_EAST"}.get(s, s)]
    return b


lines = open(os.path.join(ROOT, "include/constants/metatile_behaviors.h")).read().split("enum")[1]
names = [w.strip().rstrip(",").split("=")[0].strip() for w in lines[lines.index("{") + 1:lines.index("}")].split("\n")]; names = [n.split("//")[0].strip().rstrip(",") for n in names if n.startswith("MB_")]
MB = {n[14:]: i for i, n in enumerate(names) if n.startswith("MB_IMPASSABLE_")}
BEAM = {n[8:]: i for i, n in enumerate(names) if n.startswith("MB_BEAM_")}     # src/beams.c
HALL_DOOR = 69 - 8, 14                                  # exterior.py's x: the Generating Hall's door
WINDY = 56                                               # the row of the sea turbine's beam, where the gusts are
DOOR = names.index("MB_NON_ANIMATED_DOOR")

if __name__ == "__main__":
    states = {s: build(s) for s in ("calm", "bang", "saved")}
    def flips(p):
        r = [p[i:i + 8] for i in range(0, 64, 8)]
        return [(tuple(v for q in (r[::-1] if fv else r) for v in (q[::-1] if fh else q)), fh, fv) for fv in (0, 1) for fh in (0, 1)]
    canon = {}
    def key(p):
        if p not in canon: canon[p] = min(flips(p), key=lambda q: tuple(c or (-1,) for c in q[0]))
        return canon[p]
    tiles = Counter(); metas = {}; fixed = set()
    for s, c in states.items():
        for (x, y), v in c.items():
            metas.setdefault(v[1:], []).append((s, x, y))
            for q in v[1]:
                for t in q:
                    if t and t[0] == "px": tiles[key(t[1])[0]] += 1
                    elif t: fixed.add(t[1] & 1023)
    # ---- which rows each tile shows in: the north's own tiles share slots with the blades that only turn in the south
    north = {}                                             # tile -> lowest row it is used in
    for s, c in states.items():
        for (x, y), v in c.items():
            for q in v[1]:
                for t in q:
                    if t and t[0] == "px": k = key(t[1])[0]; north[k] = max(north.get(k, 0), y)
    blades = defaultdict(set)
    size_of = lambda n: "small" if n < 512 + 67 else "medium" if n < 512 + 144 else "big"
    low = {}
    for s, c in states.items():
        for (x, y), v in c.items():
            for q in v[1]:
                for t in q:
                    if t and t[0] == "fix" and t[1] & 1023 >= 512: n = t[1] & 1023; blades[size_of(n)].add(n); low[size_of(n)] = min(low.get(size_of(n), 99), y)
    water = sorted(f for f in fixed if f < 512)
    N_ROW = 21
    swap = [t for t, y in north.items() if y <= N_ROW]
    run = len(blades["big"]) + len(blades["small"])
    room = 1024 - 16 - 1 - 1 - len(water) - len(blades["medium"]) - run
    print("metatiles %d; static tiles %d; blades %s, first rows %s; water and shore %d" % (len(metas), len(tiles), {k: len(v) for k, v in blades.items()}, low, len(water)))
    print("tiles only in the north %d, of which %d can share the blades' slots; the rest need %d of %d" % (len(swap), min(len(swap), run), len(tiles) - min(len(swap), run), room))
    # ---- palettes: General's 1-5 stay (water and blades are drawn in them), eight more are packed here
    five = lambda c: tuple(v >> 3 for v in c)
    sets = Counter(frozenset(five(c) for c in t if c) for t in tiles)
    keep = {n: [five(c) for c in port.pal(n)] for n in range(1, 6)}
    left = [q for q in sets if not any(q <= set(p[1:]) for p in keep.values())]
    left = [q for q in left if not any(q < r for r in left)]
    print("colour sets outside General's palettes:", len(left), "colours", len(frozenset().union(*left)), "largest", max(map(len, left)))
    import random
    far = lambda a, b: 2 * (a[0] - b[0]) ** 2 + 4 * (a[1] - b[1]) ** 2 + 3 * (a[2] - b[2]) ** 2
    G5 = [set(p[1:]) for p in keep.values()]
    def pack(sets, tries):
        best = None
        for n in range(tries):
            bins = []
            for q in sorted(sets, key=lambda q: -len(q) + random.random() * (1 + n % 7)):
                fit = [b for b in bins if len(b | q) <= 15]
                if fit: b = min(fit, key=lambda b: (len(b | q) - len(b) - len(b & q) * .3, random.random())); b |= q
                else: bins.append(set(q))
            if best is None or len(bins) < len(best): best = bins
            if len(best) <= 8: break
        return best
    # the same grey was mixed separately for each tileset these pieces come from: fold near twins together, closest first, until eight will do
    odd = Counter()
    for t in tiles:
        q = frozenset(five(c) for c in t if c)
        if not any(q <= p for p in G5): odd[q] += tiles[t]
    fold = {}; STAND = {(15, 16, 19), (16, 16, 17), (17, 17, 18), (12, 12, 15)}      # the Hall's grey foot must not become the tarmac it stands on
    def to(c):
        while c in fold: c = fold[c]
        return c
    while True:
        now = {frozenset(to(c) for c in q) for q in odd}; now = [q for q in now if not any(q <= p for p in G5)]; now = [q for q in now if not any(q < r for r in now)]
        random.seed(5); best = pack(now, 300)
        if len(best) <= 8: break
        count = Counter()
        for q, n in odd.items():
            for c in {to(c) for c in q}: count[c] += n
        a, b = min(((a, b) for a in count for b in count if a < b and not {a, b} <= STAND), key=lambda p: far(*p))
        a, b = sorted((a, b), key=lambda c: count[c]); fold[a] = b
    print("extra palettes", [len(b) for b in best], "from", len(now), "sets; colours folded, in 31sts:", "; ".join("%s>%s" % (a, to(a)) for a in fold))
    exact = {}
    for t in tiles:
        for c in t:
            if c: exact.setdefault(five(c), c)
    PAL = {n: [tuple(c) for c in port.pal(n)] for n in range(1, 6)}
    for n, b in zip((0, 6, 7, 8, 9, 10, 11, 12), best): PAL[n] = [(0, 0, 0)] + [exact[c] for c in sorted(b)] + [(0, 0, 0)] * (15 - len(b))
    for n in range(16): PAL.setdefault(n, [(0, 0, 0)] * 16)
    look = {n: {five(c): i for i, c in reversed(list(enumerate(p))) if i} for n, p in PAL.items() if n < 13}
    def paint(t):
        for n in sorted(look, key=lambda n: (n in (0,) or n > 5, n)):
            if all(c is None or five(c) in look[n] for c in t): return n, tuple(look[n][five(c)] if c else 0 for c in t)
        for n in look:
            if all(c is None or to(five(c)) in look[n] for c in t): return n, tuple(look[n][to(five(c))] if c else 0 for c in t)
        raise SystemExit("a tile on no palette")

    # ---- slots. secondary: 1.. medium blades, then big and small (the shared run); primary: water where General has it
    med, shared = sorted(blades["medium"]), sorted(blades["big"]) + sorted(blades["small"])
    slot_fix = {f: f for f in water}; slot_fix.update({n: 513 + i for i, n in enumerate(med + shared)}); run0 = 513 + len(med)
    swap = sorted(swap, key=lambda t: (north[t], t.__repr__()))[:run]
    slot = {t: run0 + i for i, t in enumerate(swap)}
    free = [n for n in range(1, 512) if n not in water and n != 0] + list(range(run0 + run, 1024 - 16))
    rest = sorted((t for t in tiles if t not in slot), key=lambda t: -tiles[t]); assert len(rest) <= len(free), "too many tiles"
    slot.update(zip(rest, free)); print("slots left over:", len(free) - len(rest))
    data = {slot[t]: paint(t) for t in slot}
    def entry(t):
        if t is None: return 0
        if t[0] == "fix": return t[1] & ~1023 | slot_fix[t[1] & 1023]
        k, fh, fv = key(t[1]); return slot[k] | fh << 10 | fv << 11 | data[slot[k]][0] << 12

    # ---- metatiles. Tosa Port's own, unchanged, keep their ids
    LABELS = [int(l.split()[2], 16) for l in open(os.path.join(ROOT, "include/constants/metatile_labels.h")) if l.startswith("#define METATILE_General_")]
    ident, home = {}, {}
    for s, c in states.items():
        for (x, y), (src, q, layer, b) in c.items():
            if src and src[0] == "TosaPort" and port.attr(src[1]) == (layer | b) and src[1] not in ident:
                ident[src[1]] = (q, layer, b); home.setdefault((q, layer, b), src[1])
    ids = [n for n in range(1024) if n not in ident and n not in LABELS and n]
    for k in metas:
        if k not in home: home[k] = ids.pop(0); ident[home[k]] = k
    print("metatiles used", len(ident), "left", len(ids))
    table = {n: (struct.pack("<8H", *[entry(q[k][l]) for l in (0, 1) for k in range(4)]), layer | b) for n, (q, layer, b) in ident.items()}

    # ---- the map
    feet = {(r[3] + q["x"], r[4] + q["y"]) for _, go in E.things for r in [go.rec] if r[0] == "turbine" for q in TURB["Wind turbine: %s, on %s" % (r[1], "the sea" if r[2] else "grass")] if q["collision"]}
    rocks = {(X // T, Y_ // T) for n, _, X, Y_ in E.decals if n == "sea rock"}
    cones = {(x, y) for _, go in E.things if go.rec[0] == "meta" for x, y, m in go.rec[2] if m in (783, 791)}
    def wall(x, y, state):
        if (x, y) in ((45, 30), (53, 30), (61, 14)): return 1, 0                    # doors with nothing behind them yet
        if (x, y) == (34, 5): return 0, 0                                           # the gatehouse
        if E.at(x, y) == SEA and (x, y) not in E.tag:
            return (1, 0) if (x, y) in feet | rocks or E.at(x, y - 1) == QUAY else (0, 1)
        if state == "calm" and (x, y) in cones: return 0, 3
        if state == "bang" and any((x, y) in g_["cells"] for g_ in E.gates.values()): return 1, 0
        return (1, 0) if E.solid[y][x] else (0, 3)
    def cell(x, y, state):
        c, e = wall(x, y, state); return home[states[state][x, y][1:]] | c << 10 | e << 12
    grid = {s: [[cell(x, y, s) for x in range(EW)] for y in range(H)] for s in states}
    sea = home[states["calm"][40, 62][1:]] | 1 << 12; TL, TR, BL, BR, XL, XR, CL, CR = (n | (1 << 10 if n not in (462, 463) else 3 << 12) for n in (468, 469, 484, 485, 476, 477, 462, 463))
    full = []
    for y in range(H):
        L = [(grid["calm"][y][0] if (0, y) not in rocks else sea) if y >= 34 else (grid["calm"][y][0] if i % 2 == 0 else grid["calm"][y][1]) for i in range(LEFT)]
        if y >= 27: R = [grid["calm"][y][75]] * RIGHT
        else:
            a = [TL, TR] if (y % 2 == 0) == (y < 22) else [BL, BR]
            if y == 21 or y == 26: a = [XL, XR]
            if y == 22: a = [CL, CR]
            R = a * (RIGHT // 2)
        full.append(L + grid["calm"][y] + R)
    assert (W + 15) * (H + 14) <= 10240
    changes = {}
    for s in ("bang", "saved"):
        changes[s] = [[x + LEFT, y, grid[s][y][x]] for y in range(H) for x in range(EW) if grid[s][y][x] != grid["calm"][y][x]]
    print("map %dx%d; cells that change:" % (W, H), {k: len(v) for k, v in changes.items()})

    # ---- draw it all again from the numbers, against the layers
    bad = 0
    for s in states:
        for (x, y), v in states[s].items():
            e = struct.unpack("<8H", table[home[v[1:]]][0])
            for k in range(4):
                want = pixels(merge(*v[1][k])); got = [None] * 64
                for n in (e[k], e[4 + k]):
                    i = n & 1023
                    if not i: continue
                    if i in data: idx = data[i][1]; 
                    if i in slot_fix.values() and (t_ := next((t for t in v[1][k] if t and t[0] == "fix" and slot_fix[t[1] & 1023] == i), None)): p = pixels(t_)
                    else:
                        r = [idx[j:j + 8] for j in range(0, 64, 8)]; r = [q[::-1] for q in r] if n >> 10 & 1 else r; r = r[::-1] if n >> 11 & 1 else r
                        p = [PAL[n >> 12][c] if c else None for q in r for c in q]
                    got = [b or a for a, b in zip(got, p)]
                bad += sum((a and to(five(a))) != (b and to(five(b))) for a, b in zip(want, got))
    print("pixels that differ from the layers:", bad); assert not bad

    # ---- files
    if WRITE:
        A, B = os.path.join(ROOT, "data/tilesets/primary", NAME), os.path.join(ROOT, "data/tilesets/secondary", NAME)
        for d in (A, B): os.makedirs(d + "/palettes", exist_ok=True)
        for d in ("medium", "south"): os.makedirs(B + "/anim/" + d, exist_ok=True)
        def png(path, t, n, across=16):
            im = Image.new("P", (across * 8, (n + across - 1) // across * 8), 0); im.putpalette([v for c in PAL[1] for v in c] + [0] * 720); p = im.load()
            for i, a in t.items():
                for j, c in enumerate(a): p[i % across * 8 + j % 8, i // across * 8 + j // 8] = c
            im.save(path, bits=4)
        flat = lambda t: tuple(c for r in t for c in r)
        png(A + "/tiles.png", {**{i: d[1] for i, d in data.items() if i < 512}, **{f: flat(port.tile(f)) for f in water}}, 512)
        png(B + "/tiles.png", {**{i - 512: d[1] for i, d in data.items() if i >= 512}, **{slot_fix[n] - 512: flat(wind.tile(n)) for n in med}}, 512)
        frames = {}
        for size, st in (("small", 1), ("medium", 67), ("big", 144)):
            for f in range(4):
                im = Image.open(os.path.join(ROOT, "data/tilesets/secondary/wind_power_plant/anim/%s/%d.png" % (size, f)))
                for n in blades[size]: k = n - 512 - st; frames[n, f] = tuple(im.getpixel((k * 8 + x, y)) for y in range(8) for x in range(8))
        for f in range(4):
            png(B + "/anim/medium/%d.png" % f, {i: frames[n, f] for i, n in enumerate(med)}, len(med), len(med))
            png(B + "/anim/south/%d.png" % f, {i: frames[n, f] for i, n in enumerate(shared)}, run, run)
        png(B + "/anim/north.png", {i: data[run0 + i][1] for i in range(run) if run0 + i in data}, run, run)
        for d in (A, B):
            for n in range(16): open(d + "/palettes/%02d.pal" % n, "w", newline="").write("JASC-PAL\r\n0100\r\n16\r\n" + "".join("%d %d %d\r\n" % c for c in PAL[n]))
        for d, lo, hi in ((A, 0, 512), (B, 512, 1024)):
            open(d + "/metatiles.bin", "wb").write(b"".join(table[n][0] if n in table else bytes(16) for n in range(lo, hi)))
            open(d + "/metatile_attributes.bin", "wb").write(b"".join(struct.pack("<H", table[n][1] if n in table else 0) for n in range(lo, hi)))
        lay = os.path.join(ROOT, "data/layouts/PowerPlant")
        open(lay + "/map.bin", "wb").write(b"".join(struct.pack("<%dH" % W, *r) for r in full))
        open(lay + "/border.bin", "wb").write(struct.pack("<4H", *[sea] * 4))
        json.dump(dict(left=LEFT, width=W, height=H, gates={n: [[x + LEFT, y] for x, y in g_["cells"]] for n, g_ in E.gates.items()}, panels={n: [[x + LEFT, y] for x, y in g_["panels"]] for n, g_ in E.gates.items()},
                       turbines=[[t[0], t[1], t[2] + LEFT, t[3]] for t in E.turb if t[0] != "off"], beams=sorted([x + LEFT, y] for x, y in E.tag), changes=changes), open(os.path.join(os.path.dirname(os.path.abspath(__file__)), "outside.json"), "w"))
        groups = (("Water", 432, 30, 1), ("SandWaterEdge", 464, 10, 2), ("LandWaterEdge", 480, 10, 4), ("Flower", 508, 4, 0)); code = ""
        for g_, st, n, when in groups:
            u = [f for f in water if st <= f < st + n]; runs = []
            for f in u:
                if runs and runs[-1][-1] == f - 1: runs[-1].append(f)
                else: runs.append([f])
            if runs:
                code += "    if (timer %% 16 == %d)\n    {\n        const u16 *src = gTilesetAnims_General_%s[timer / 16 %% ARRAY_COUNT(gTilesetAnims_General_%s)];\n\n" % (when, g_, g_)
                code += "".join("        AppendTilesetAnimToBuffer(src + %d * TILE_SIZE_4BPP / 2, (u16 *)(BG_VRAM + TILE_OFFSET_4BPP(%d)), %d * TILE_SIZE_4BPP);\n" % (r[0] - st, r[0], len(r)) for r in runs) + "    }\n"
        D = "data/tilesets/secondary/" + NAME
        HEAD, TAIL = "// Power Plant, outdoors: written by dev_scripts/power_plant/install_outside.py\n", "// Power Plant, outdoors: end\n\n"
        anim = HEAD + "// General's water, shores and flowers, only the tiles this map uses\nstatic void TilesetAnim_PowerPlantOutside(u16 timer)\n{\n" + code + "}\n\n"
        anim += "void InitTilesetAnim_PowerPlantOutside(void)\n{\n    sPrimaryTilesetAnimCounter = 0;\n    sPrimaryTilesetAnimCounterMax = 256;\n    sPrimaryTilesetAnimCallback = TilesetAnim_PowerPlantOutside;\n}\n\n"
        for d in ("medium", "south"): anim += "".join('static const u16 sPlantBlades%s%d[] = INCGFX_U16("%s/anim/%s/%d.png", ".4bpp");\n' % (d.capitalize(), f, D, d, f) for f in range(4)) + "static const u16 *const sPlantBlades%s[] = {%s};\n" % (d.capitalize(), ", ".join("sPlantBlades%s%d" % (d.capitalize(), f) for f in range(4)))
        anim += 'static const u16 sPlantNorth[] = INCGFX_U16("%s/anim/north.png", ".4bpp");\n' % D
        anim += """
// The Hall, tanks and transformers in the north and the big and small turbines in the south are never on screen together, so they share
// tiles %d-%d. Rows 22-32 show neither, which is where they change over.
#define PLANT_SOUTH_ROW 28
#define PLANT_BIG_TILES %d // of the south's, the big turbines' blades; the rest are the small ones
enum { PLANT_NONE, PLANT_NORTH, PLANT_SOUTH };
static EWRAM_DATA u8 sPlantHalf = PLANT_NONE;

static void TilesetAnim_PowerPlantTurbines(u16 timer)
{
    u32 frame = timer / 8 %% 4;

    if (timer %% 8 == 6)
        AppendTilesetAnimToBuffer(sPlantBladesMedium[PowerPlant_GetBladeFrame(FALSE, frame)], (u16 *)(BG_VRAM + TILE_OFFSET_4BPP(NUM_TILES_IN_PRIMARY + 1)), sizeof(sPlantBladesMedium0));

    if (gSaveBlock1Ptr->pos.y < PLANT_SOUTH_ROW)
    {
        if (sPlantHalf != PLANT_NORTH)
            AppendTilesetAnimToBuffer(sPlantNorth, (u16 *)(BG_VRAM + TILE_OFFSET_4BPP(%d)), sizeof(sPlantNorth));
        sPlantHalf = PLANT_NORTH;
    }
    else
    {
        if (sPlantHalf != PLANT_SOUTH || timer %% 8 == 7)
        {
            // the big turbines stop while the plant is dark, the small ones far out at sea don't
            AppendTilesetAnimToBuffer(sPlantBladesSouth[PowerPlant_GetBladeFrame(TRUE, frame)], (u16 *)(BG_VRAM + TILE_OFFSET_4BPP(%d)), PLANT_BIG_TILES * TILE_SIZE_4BPP);
            AppendTilesetAnimToBuffer(sPlantBladesSouth[frame] + PLANT_BIG_TILES * TILE_SIZE_4BPP / 2, (u16 *)(BG_VRAM + TILE_OFFSET_4BPP(%d + PLANT_BIG_TILES)), sizeof(sPlantBladesSouth0) - PLANT_BIG_TILES * TILE_SIZE_4BPP);
        }
        sPlantHalf = PLANT_SOUTH;
    }
}

void InitTilesetAnim_PowerPlantTurbines(void)
{
    sPlantHalf = PLANT_NONE;
    sSecondaryTilesetAnimCounter = 0;
    sSecondaryTilesetAnimCounterMax = 256;
    sSecondaryTilesetAnimCallback = TilesetAnim_PowerPlantTurbines;
}

""" % (run0, run0 + run - 1, len(blades["big"]), run0, run0, run0) + TAIL
        p = os.path.join(ROOT, "src/tileset_anims.c"); s = open(p).read()
        if HEAD in s: s = s[:s.index(HEAD)] + s[s.index(TAIL) + len(TAIL):]
        mark = "void InitTilesetAnim_TimahGym(void)"; assert mark in s; open(p, "w").write(s.replace(mark, anim + mark, 1))
        def patch(path, text, before=None):
            p = os.path.join(ROOT, path); s = open(p).read()
            if "PowerPlantOutside" in s: return
            if before: assert before in s, before; s = s.replace(before, text + before, 1)
            else: s += text
            open(p, "w").write(s)
        g1 = m1 = h1 = ""
        for n, kind, cb in (("PowerPlantOutside", "primary", "PowerPlantOutside"), ("PowerPlantTurbines", "secondary", "PowerPlantTurbines")):
            D = "data/tilesets/%s/%s" % (kind, NAME)
            g1 += '\nconst u32 gTilesetTiles_%s[] = INCGFX_U32("%s/tiles.png", ".4bpp.fastSmol");\nconst u16 gTilesetPalettes_%s[][16] =\n{\n' % (n, D, n) + "".join('    INCGFX_U16("%s/palettes/%02d.pal", ".gbapal"),\n' % (D, i) for i in range(16)) + "};\n"
            m1 += '\nconst u16 gMetatiles_%s[] = INCBIN_U16("%s/metatiles.bin");\nconst u16 gMetatileAttributes_%s[] = INCBIN_U16("%s/metatile_attributes.bin");\n' % (n, D, n, D)
            h1 += "\n// The Power Plant outdoors: dev_scripts/power_plant/install_outside.py\nconst struct Tileset gTileset_%s =\n{\n    .isCompressed = TRUE,\n    .isSecondary = %s,\n    .tiles = gTilesetTiles_%s,\n    .palettes = gTilesetPalettes_%s,\n    .metatiles = gMetatiles_%s,\n    .metatileAttributes = gMetatileAttributes_%s,\n    .callback = InitTilesetAnim_%s,\n};\n" % (n, "FALSE" if kind == "primary" else "TRUE", n, n, n, n, cb)
        patch("src/data/tilesets/graphics.h", g1); patch("src/data/tilesets/metatiles.h", m1); patch("src/data/tilesets/headers.h", h1)
        patch("include/tilesets.h", "extern const struct Tileset gTileset_PowerPlantOutside;\nextern const struct Tileset gTileset_PowerPlantTurbines;\n", "extern const struct Tileset gTileset_TimahGym;")
        patch("include/tileset_anims.h", "void InitTilesetAnim_PowerPlantOutside(void);\nvoid InitTilesetAnim_PowerPlantTurbines(void);\n", "void InitTilesetAnim_TimahGym(void);")
        p = os.path.join(ROOT, "data/layouts/layouts.json"); L = json.load(open(p))
        l = next(q for q in L["layouts"] if q.get("id") == "LAYOUT_POWER_PLANT"); l.update(width=W, height=H, primary_tileset="gTileset_PowerPlantOutside", secondary_tileset="gTileset_PowerPlantTurbines")
        open(p, "w").write(json.dumps(L, indent=2) + "\n"); print("written")
