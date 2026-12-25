"""Installs the Battle Garden's six gardens (docs/orchid/battle_garden_and_cassia.md, route A) from the mockups the owner approved,
drawn by gardens.py, so nothing is redrawn here.

Each map is gardens.py's picture cut into 16 x 16 cells:
  - a cell that is only an existing General metatile stays that metatile (tall grass, water and flowers keep their behaviour and
    animation);
  - any other cell becomes a metatile of the new secondary gTileset_BattleGarden: the ground's own bottom layer, with the new art
    (and any piece from another tileset) cut into the top layer. Shadows on the ground take the ground's own darker colours.
Collision and elevation come from the maps that already use each metatile; walls, the pavilion, glass and orchid clumps are solid.

The maps, in walking order, are joined by the moon gates (north) and the gateways in the near walls (south):
  BattleGarden_Meadow > LotusPond > Rainforest > OrchidGarden   catch here; the Orchid garden's gate ends the catch
  BattleGarden_Pavilion                                           battles 1 to 6 of a set
  BattleGarden_Glasshouse                                         battle 7 (Linden at sets 3 and 7)
The Meadow and the Pavilion keep the old Field and Court maps' slots in gMapGroup_BattlePark, so no other map's number moves.

    .venv/bin/python -B dev_scripts/battle_garden/install_gardens.py           check: tile, palette and colour counts, and the render-back
    .venv/bin/python -B dev_scripts/battle_garden/install_gardens.py --write   install (safe to rerun)
"""
import json
import os
import shutil
import struct
import sys
from collections import Counter

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(ROOT, "dev_scripts", "sevii"))
import gardens as GD                        # noqa: E402
import kit                                  # noqa: E402
from tsio import Pair                       # noqa: E402

GD.Garden.SPRITES = False
P = lambda *p: os.path.join(ROOT, *p)       # noqa: E731
SETS = [("BattleGarden", "battle_garden", ("Meadow", "LotusPond", "Rainforest", "OrchidGarden")),   # the catch
        ("BattleGardenPavilion", "battle_garden_pavilion", ("Pavilion", "Glasshouse"))]            # the battles
MB_NORMAL, MB_NORTH_ARROW_WARP, MB_SOUTH_ARROW_WARP = 0, 100, 101   # include/constants/metatile_behaviors.h
NORMAL, COVERED = 0x0000, 0x1000
ANIMATED = [(432, 461), (464, 473), (480, 489), (496, 501), (508, 511)]  # General's animated tile slots, never reused
SECONDARY = {id(GD.GEN): "gTileset_TosaReserveShrines", id(GD.MOON): "gTileset_MoongroveGym"}
NAMES = ["Meadow", "LotusPond", "Rainforest", "OrchidGarden", "Pavilion", "Glasshouse"]
SOLID_CHARS = {"o", "|", "G"}               # orchid clumps, side walls, under the glasshouse's sides
WALLS = {"moon gate wall", "side and bottom walls", "glasshouse wall", "glasshouse front", "pavilion"}


def rnd(c):
    return tuple(min(248, v // 8 * 8) for v in c[:3])


def lum(c):
    return c[0] * 3 + c[1] * 6 + c[2]


# ------------------------------------------------------------------ collision and elevation, read from the maps
def cell_stats():
    """(secondary or None, metatile) -> the (collision, elevation) most maps give it"""
    layouts = json.load(open(P("data/layouts/layouts.json")))["layouts"]
    want = set(SECONDARY.values())
    seen = {}
    for lay in layouts:
        f = lay.get("blockdata_filepath")
        if lay.get("primary_tileset") != "gTileset_General" or not f or not os.path.exists(P(f)):
            continue
        sec = lay.get("secondary_tileset")
        raw = open(P(f), "rb").read()
        for v in struct.unpack("<%dH" % (len(raw) // 2), raw):
            n = v & 0x3FF
            key = (None, n) if n < 0x200 else (sec, n) if sec in want else None
            if key:
                seen.setdefault(key, Counter())[(v >> 10 & 3, v >> 12)] += 1
    return {k: c.most_common(1)[0][0] for k, c in seen.items()}


# ------------------------------------------------------------------ the gardens, cell by cell
def layer_img(pair, n, li):
    im = Image.new("RGBA", (16, 16), (0, 0, 0, 0))
    m = pair.meta(n)
    for q in range(4):
        pair.render_entry(im, m[li * 4 + q], q % 2 * 8, q // 2 * 8, transparent=True)
    return im


def visible_pal(pair, n, x, y):
    """the number of the palette showing at pixel x, y of metatile n"""
    m = pair.meta(n)
    q = y // 8 * 2 + x // 8
    top = layer_img(pair, n, 1).getpixel((x, y))[3]
    return m[4 + q] >> 12 if top else m[q] >> 12


class Map:
    def __init__(self, name, g, stats):
        self.name, self.g = name, g
        self.w, self.h = g.w, g.h
        self.img = g.img.convert("RGB")
        self.final = self.img.copy()
        self.cells = {}
        self.stats = stats
        self.recolour_shadows()

    def recolour_shadows(self):
        """shadow pixels on the ground: the ground's own palette's nearest darker colour; none on water (it moves)"""
        g, px, out = self.g, self.img.load(), self.final.load()
        base = {}
        for (x, y) in g.shade:
            if (x, y) in g.art:
                continue
            cx, cy = x // 16, y // 16
            pair, n = g.base[cy][cx]
            if (cx, cy) not in base:
                im = Image.new("RGB", (16, 16))
                pair.render_meta(im, n, 0, 0)
                base[(cx, cy)] = im
            c = base[(cx, cy)].getpixel((x % 16, y % 16))
            num = visible_pal(pair, n, x % 16, y % 16)
            if num == 4:                                          # General's water and rocks: no shadow (the water moves)
                out[x, y] = c
                continue
            pal = pair.pal(num)
            dark = [q for q in pal[1:] if lum(rnd(q)) < lum(rnd(c))]
            want = px[x, y]
            out[x, y] = min(dark, key=lambda q: sum((a - b) ** 2 for a, b in zip(q, want))) if dark else want

    def char(self, x, y):
        return self.g.rows[y][x]

    def art_in(self, x, y):
        """the names of the drawings covering cell x, y"""
        names = set()
        for j in range(16):
            for i in range(16):
                n = self.g.art.get((x * 16 + i, y * 16 + j))
                if n:
                    names.add(n)
        return names

    def gap(self):
        x0, x1 = GD.gap_of(self.g)
        return range(x0 // 16, x1 // 16)

    def gates(self):
        """the moon gate's cells: the path's columns in the row under the wall"""
        if self.name == "Glasshouse":
            return []
        return [x for x in range(self.w) if self.char(x, self.g.wall) == "s"]


def cell_spec(m, x, y):
    """('prim', n) for an untouched General metatile, else ('new', bottom, top, behaviour, base layer):
    bottom is four entries (ints kept, or 8 x 8 RGBA pictures to cut), top the same"""
    pair, n = m.g.base[y][x]
    F = m.final.crop((x * 16, y * 16, x * 16 + 16, y * 16 + 16))
    B = Image.new("RGB", (16, 16))
    pair.render_meta(B, n, 0, 0)
    fp, bp = F.load(), B.load()
    diff = {(i, j) for j in range(16) for i in range(16) if fp[i, j] != bp[i, j]}
    if not diff and n < 0x200:
        return ("prim", n)
    meta = pair.meta(n)
    top_im = layer_img(pair, n, 1)
    tp = top_im.load()
    low_im = B.convert("RGBA")
    lp = low_im.load()
    lowered = set()
    for (i, j) in diff:                                   # shadows on the bare ground go in the ground's own layer and palette;
        X, Y = x * 16 + i, y * 16 + j                     # art (and shadow over a top layer) goes in the top layer
        if (X, Y) in m.g.shade and (X, Y) not in m.g.art and not tp[i, j][3]:
            lp[i, j] = fp[i, j] + (255,)
            lowered.add((i, j))
        else:
            tp[i, j] = fp[i, j] + (255,)
    bottom, top = [], []
    for q in range(4):
        ox, oy = q % 2 * 8, q // 2 * 8
        inq = lambda p: ox <= p[0] < ox + 8 and oy <= p[1] < oy + 8   # noqa: E731
        e = meta[q]
        bottom.append(e if (e & 0x3FF) < 512 and not any(map(inq, lowered)) else ("q", low_im.crop((ox, oy, ox + 8, oy + 8))))
        e = meta[4 + q]
        touched = any(inq(p) for p in diff - lowered)
        top.append(e if not touched and (e & 0x3FF) < 512 else ("q", top_im.crop((ox, oy, ox + 8, oy + 8))))
    attr = pair.attr(n)
    return ("new", bottom, top, attr & 0x0FFF, attr & 0xF000)


# ------------------------------------------------------------------ palettes and tiles
def colours(q):
    return {rnd(c) for c in q.getdata() if c[3] > 127}


def pack(quads, prim):
    """quads: {key: picture}. Returns {key: palette number}, the secondary palettes' colours and how many quads lost a colour"""
    choice, pals, lossy = {}, {}, 0
    rest = []
    for k, q in quads.items():
        s = colours(q)
        fits = [p for p in range(6) if s <= prim[p]]
        if fits:
            choice[k] = fits[0]
        else:
            rest.append((k, s))
    rest.sort(key=lambda t: -len(t[1]))
    for k, s in rest:
        best = None
        for p, cols in pals.items():
            u = len(cols | s)
            if u <= 15 and (best is None or (u - len(cols), -len(cols & s)) < best[0]):
                best = ((u - len(cols), -len(cols & s)), p)
        if best is None and len(pals) < 7:
            p = 6 + len(pals)
            pals[p] = set()
            best = (0, p)
        if best is None:                                          # full: the palette that loses least
            def cost(p):
                cols = pals[p]
                room = 15 - len(cols)
                extra = sorted(s - cols, key=lambda c: -min(sum((a - b) ** 2 for a, b in zip(c, d)) for d in cols))
                return sum(min(sum((a - b) ** 2 for a, b in zip(c, d)) for d in cols) for c in extra[room:])
            p = min(pals, key=cost)
            extra = sorted(s - pals[p], key=lambda c: -min(sum((a - b) ** 2 for a, b in zip(c, d)) for d in pals[p]))
            pals[p] |= set(extra[:15 - len(pals[p])])
            lossy += 1
            best = (0, p)
        p = best[1]
        pals[p] |= s
        choice[k] = p
    return choice, {p: sorted(c, key=lum) for p, c in pals.items()}, lossy


def blank_tileset(name):
    d = P("data/tilesets/secondary", name)
    if os.path.isdir(d):
        shutil.rmtree(d)
    os.makedirs(os.path.join(d, "palettes"))
    im = Image.new("P", (128, 8), 0)
    im.putpalette([0, 0, 0] * 16 + [0] * (768 - 48))
    im.save(os.path.join(d, "tiles.png"), bits=4)
    open(os.path.join(d, "metatiles.bin"), "wb").close()
    open(os.path.join(d, "metatile_attributes.bin"), "wb").close()
    for i in range(16):
        open(os.path.join(d, "palettes", "%02d.pal" % i), "w", newline="").write("JASC-PAL\r\n0100\r\n16\r\n" + "0 0 0\r\n" * 16)


def index_grid(q, cols):
    out = [[0] * 8 for _ in range(8)]
    px = q.load()
    for y in range(8):
        for x in range(8):
            c = px[x, y]
            if c[3] > 127:
                c = rnd(c)
                out[y][x] = cols.index(c, 1) if c in cols[1:] else min(range(1, 16), key=lambda i: sum((a - b) ** 2 for a, b in zip(cols[i], c)))
    return out


# ------------------------------------------------------------------ building the set and the maps
def build_maps():
    stats = cell_stats()
    maps = [Map(name, g, stats) for name, (g, _) in zip(NAMES, GD.build())]
    for m in maps:
        for y in range(m.h):
            for x in range(m.w):
                m.cells[(x, y)] = cell_spec(m, x, y)
    return maps


def quads_of(maps):
    quads = {}
    for m in maps:
        for s in m.cells.values():
            if s[0] == "new":
                for e in s[1] + s[2]:
                    if isinstance(e, tuple):
                        quads.setdefault(e[1].tobytes(), e[1])
    return quads


def layer_and_solid(m, x, y, spec):
    """the cell's layer type, behaviour and collision/elevation"""
    g, ch = m.g, m.char(x, y)
    pair, n = g.base[y][x]
    sec = SECONDARY.get(id(pair)) if n >= 0x200 else None
    coll, elev = m.stats.get((sec, n), (0, 3))
    if ch in SOLID_CHARS:
        coll = 1
    art = m.art_in(x, y)
    behaviour = spec[3] if spec[0] == "new" else None
    base_top = any(e & 0x3FF for e in pair.meta(n)[4:])
    layer = (spec[4] if base_top else COVERED) if spec[0] == "new" else None   # new art goes under people...
    in_gap = x in m.gap() and y >= m.h - 2
    if art & WALLS and not in_gap:
        if "side and bottom walls" in art and y < m.h - 2 and 0 < x < m.w - 1:
            layer = NORMAL                                        # ...but a pier's cap is over whoever walks behind it
        elif "pavilion" in art or y < g.wall or y >= m.h - 2 or x in (0, m.w - 1) or art & {"glasshouse wall", "glasshouse front"}:
            coll, behaviour = 1, MB_NORMAL
    if "orchid arch" in art:
        layer = NORMAL                                            # ...and so is the arch you walk under
    if y == g.wall - 1 and x in m.gates():
        coll, elev, behaviour, layer = 0, 3, MB_NORTH_ARROW_WARP, COVERED
    if in_gap:
        coll, elev = 0, 3
        if y == m.h - 1 and m.name not in ("Meadow", "Pavilion"):
            behaviour = MB_SOUTH_ARROW_WARP
    return layer, behaviour, coll, elev


BRIDGE_TOP, BRIDGE_DECK, BRIDGE_END = 0x325, 0x32D, 0x335       # the shrines' N-S rope bridge


def bridge_elevation(m, x, y):
    """footbridges as tosa_reserve_tileset/install_props.py lays them: the ground above 0, the first deck cell 4, the deck 15,
    the last deck cell 4, the end on the far bank 0. Walkers go over the logs and surfers under. None for other cells"""
    def n_at(j):
        pair, n = m.g.base[j][x] if 0 <= j < m.h else (None, None)
        return n if pair is GD.GEN else None
    n = n_at(y)
    if n == BRIDGE_TOP:
        return 4
    if n == BRIDGE_END:
        return 0
    if n == BRIDGE_DECK:
        return 4 if n_at(y + 1) == BRIDGE_END else 15
    if n_at(y + 1) == BRIDGE_TOP:
        return 0
    return None


def arch_feet(m):
    """the cells under the orchid arch's posts: the lowest arch pixels that stand on the lawn, not the path"""
    feet = set()
    pts = [p for p, n in m.g.art.items() if n == "orchid arch"]
    if not pts:
        return feet
    low = max(y for _, y in pts)
    for (x, y) in pts:
        if y >= low - 4 and m.char(x // 16, y // 16) != "s":
            feet.add((x // 16, y // 16))
    return feet


def make_set(ts, d, maps):
    """packs one tileset for these maps. Returns {map name: map.bin cells}"""
    quads = quads_of(maps)
    gen = Pair("primary/general")
    prim = [{rnd(c) for c in gen.pal(p)[1:]} for p in range(6)]
    choice, pals, lossy = pack(quads, prim)
    print("gTileset_%s: %d quads to cut, %d secondary palettes (%s colours), %d quads lost a colour"
          % (ts, len(quads), len(pals), ", ".join(str(len(c)) for _, c in sorted(pals.items())), lossy))
    blank_tileset(d)
    st = kit.Set(d, d, primary="general")
    st.look = {k: v for k, v in st.look.items() if not any(a <= (v & 0x3FF) <= b for a, b in ANIMATED)}
    for p, cols in pals.items():
        st.palette(p, [(0, 0, 0)] + list(cols) + [(0, 0, 0)] * (15 - len(cols)))
    cut = {}

    def entry(e):
        if not isinstance(e, tuple):
            return e
        k = e[1].tobytes()
        if k not in cut:
            p = choice[k]
            cols = [rnd(c) for c in st.pair.pal(p)]
            t = st.tile(index_grid(e[1], cols))
            cut[k] = t | p << 12 if t else 0
        return cut[k]

    ids, blocks = {}, {}
    for m in maps:
        feet = arch_feet(m)
        grid = []
        for y in range(m.h):
            for x in range(m.w):
                spec = m.cells[(x, y)]
                layer, behaviour, coll, elev = layer_and_solid(m, x, y, spec)
                if (x, y) in feet:
                    coll = 1
                if bridge_elevation(m, x, y) is not None:
                    elev = bridge_elevation(m, x, y)
                if spec[0] == "prim":
                    n = spec[1]
                    if behaviour is None:
                        grid.append(n | coll << 10 | elev << 12)
                        continue
                    spec = ("new", list(GD.GEN.meta(n)[:4]), list(GD.GEN.meta(n)[4:]), GD.GEN.attr(n) & 0x0FFF, GD.GEN.attr(n) & 0xF000)
                    layer, behaviour, coll, elev = layer_and_solid(m, x, y, spec)
                    if bridge_elevation(m, x, y) is not None:
                        elev = bridge_elevation(m, x, y)
                ents = tuple(entry(e) for e in spec[1]) + tuple(entry(e) for e in spec[2])
                attr = (layer if layer is not None else spec[4]) | (behaviour if behaviour is not None else spec[3])
                key = (ents, attr)
                if key not in ids:
                    st.metas.append(ents)
                    st.attrs.append(attr)
                    ids[key] = 511 + len(st.metas)
                grid.append(ids[key] | coll << 10 | elev << 12)
        blocks[m.name] = grid
    print("  %d tiles, %d metatiles" % (len(st.tiles), len(st.metas)))
    assert len(st.tiles) <= 496, "tiles 496-511 are the doors' slots"
    assert len(st.metas) <= 512
    st.save()
    check(d, maps, blocks)
    return blocks


def install(write):
    maps = build_maps()
    blocks = {}
    for ts, d, names in SETS:
        blocks.update(make_set(ts, d, [m for m in maps if m.name in names]))
    sheet(maps)
    if write:
        register(maps, blocks)
    else:
        for _, d, _ in SETS:
            shutil.rmtree(P("data/tilesets/secondary", d))
        print("checked only; --write installs")


def check(d, maps, blocks):
    """renders the maps back from the files just written and compares them with the mockup (shadows recoloured)"""
    pair = Pair("primary/general", "secondary/" + d)
    for m in maps:
        im = Image.new("RGB", (m.w * 16, m.h * 16))
        for i, v in enumerate(blocks[m.name]):
            pair.render_meta(im, v & 0x3FF, i % m.w * 16, i // m.w * 16)
        a, b = im.load(), m.final.load()
        bad = sum(1 for y in range(im.height) for x in range(im.width) if rnd(a[x, y]) != rnd(b[x, y]))
        print("  %-13s %2d x %2d   %5d pixels off the mockup" % (m.name, m.w, m.h, bad))
        m.back = im


def sheet(maps):
    sheets = [m.back for m in maps]
    W = sum(s.width for s in sheets) + 16 * (len(sheets) + 1)
    out = Image.new("RGB", (W, max(s.height for s in sheets) + 32), (34, 49, 42))
    x = 16
    for s in sheets:
        out.paste(s, (x, 16))
        x += s.width + 16
    out.save(os.path.join(HERE, "mockups", "gardens_installed.png"))


# ------------------------------------------------------------------ maps, scripts, encounters
def warps_of(m, names):
    i = NAMES.index(m.name)
    gates, gap = m.gates(), list(m.gap())
    out = []
    if m.name in ("LotusPond", "Rainforest", "OrchidGarden", "Glasshouse"):          # south, back the way you came
        prev = NAMES[i - 1]
        first = 2 if prev in ("LotusPond", "Rainforest") else 0
        for k, x in enumerate(gap):
            out.append(kit.warp(x, m.h - 1, "MAP_" + kit.const("BattleGarden_" + prev), first + k))
    if m.name in ("Meadow", "LotusPond", "Rainforest", "Pavilion"):                  # north, through the moon gate
        for k, x in enumerate(gates):
            out.append(kit.warp(x, m.g.wall - 1, "MAP_" + kit.const("BattleGarden_" + NAMES[i + 1]), k))
    return out


def objects_of(m):
    O = kit.obj
    if m.name == "Meadow":
        return [O("POKEMON_RANGER_F", 14, 18, "BattleGarden_EventScript_Gardener", "FACE_LEFT")]
    if m.name == "Pavilion":
        return [O("VAR_0", 12, 8, "0", "FACE_DOWN", "FLAG_TEMP_2", "LOCALID_GARDEN_OPPONENT")]
    if m.name == "Glasshouse":
        return [O("VAR_0", 11, 9, "BattleGarden_EventScript_Glasshouse", "FACE_DOWN", "0", "LOCALID_GARDEN_OPPONENT")]
    return []


def steps_of(m):
    S = kit.step
    if m.name == "Meadow":
        return [S(x, m.h - 1, "VAR_TEMP_1", 0, "BattleGarden_EventScript_BackToHall") for x in m.gap()]
    if m.name == "OrchidGarden":
        return [S(x, m.g.wall - 1, "VAR_TEMP_1", 0, "BattleGarden_EventScript_ToPavilion") for x in m.gates()]
    if m.name == "Pavilion":
        return [S(x, m.h - 1, "VAR_TEMP_1", 0, "BattleGarden_EventScript_GardensShut") for x in m.gap()]
    return []


MAPSCRIPTS = {
    "catch": "mapscripts BattleGarden_{n}_MapScripts {{\n    MAP_SCRIPT_ON_TRANSITION: BattleGarden_EventScript_GardenOnTransition\n}}\n",
    "Pavilion": "mapscripts BattleGarden_Pavilion_MapScripts {\n    MAP_SCRIPT_ON_TRANSITION: BattleGarden_EventScript_PavilionOnTransition\n"
                "    MAP_SCRIPT_ON_FRAME_TABLE [\n        VAR_TEMP_0, 0: BattleGarden_EventScript_Pavilion\n    ]\n}\n",
    "Glasshouse": "mapscripts BattleGarden_Glasshouse_MapScripts {\n    MAP_SCRIPT_ON_TRANSITION: BattleGarden_EventScript_GlasshouseOnTransition\n}\n",
}


def rename_old():
    """the old Field and Court become the Meadow and the Pavilion, in the same slots"""
    f = P("data/maps/map_groups.json")
    g = json.load(open(f))
    L = g["gMapGroup_BattlePark"]
    for old, new in (("BattleGarden_Field", "BattleGarden_Meadow"), ("BattleGarden_Court", "BattleGarden_Pavilion")):
        if old in L:
            L[L.index(old)] = new
        if os.path.isdir(P("data/maps", old)):
            shutil.rmtree(P("data/maps", old))
        t = kit.rd("data/event_scripts.s").replace(f'data/maps/{old}/scripts.inc', f'data/maps/{new}/scripts.inc')
        kit.wr("data/event_scripts.s", t)
    open(f, "w").write(json.dumps(g, indent=2) + "\n")
    t = kit.rd("data/layouts/layouts.json")
    t = t.replace('"LAYOUT_BATTLE_GARDEN_FIELD"', '"LAYOUT_BATTLE_GARDEN_MEADOW"').replace('"BattleGarden_Field_Layout"', '"BattleGarden_Meadow_Layout"')
    t = t.replace("data/layouts/BattleGarden_Field/", "data/layouts/BattleGarden_Meadow/")
    kit.wr("data/layouts/layouts.json", t)
    if os.path.isdir(P("data/layouts/BattleGarden_Field")):
        shutil.rmtree(P("data/layouts/BattleGarden_Field"))


def encounters():
    f = P("src/data/wild_encounters.json")
    text = open(f).read()
    wild = json.loads(text)
    assert json.dumps(wild, indent=2, ensure_ascii=False) + "\n" == text, "the file isn't in json.dump's own layout"
    encs = wild["wild_encounter_groups"][0]["encounters"]
    mon = {"min_level": 50, "max_level": 50, "species": "SPECIES_ODDISH"}   # placeholders: orchid_garden.c makes every encounter
    keep = [e for e in encs if not e.get("map", "").startswith("MAP_BATTLE_GARDEN_")]
    encs[:] = keep
    for name in NAMES[:4]:
        e = {"map": "MAP_" + kit.const("BattleGarden_" + name), "base_label": "gBattleGarden" + name,
             "land_mons": {"encounter_rate": 25, "mons": [mon] * 12}}
        if name in ("LotusPond", "Rainforest"):
            e["water_mons"] = {"encounter_rate": 8, "mons": [mon] * 5}
            e["fishing_mons"] = {"encounter_rate": 20, "mons": [mon] * 10}
        encs.append(e)
    open(f, "w").write(json.dumps(wild, indent=2, ensure_ascii=False) + "\n")


def register(maps, blocks):
    sets = {}
    for ts, d, names in SETS:
        kit.tileset(ts, d, note="the Battle Garden's gardens (dev_scripts/battle_garden/install_gardens.py)")
        sets.update({n: ts for n in names})
    rename_old()
    border = [0x1D4, 0x1D5, 0x1DC, 0x1DD]
    for m in maps:
        name = "BattleGarden_" + m.name
        kit.layout(name, blocks[m.name], m.w, "gTileset_General", "gTileset_" + sets[m.name], border)
        catch = m.name in NAMES[:4]
        kit.new_map(name, "BATTLE_FRONTIER", objects=objects_of(m), warps=warps_of(m, NAMES), steps=steps_of(m),
                    signs=[kit.sign(14, 17, "BattleGarden_EventScript_GardenSign")] if m.name == "Meadow" else [],
                    group="gMapGroup_BattlePark", music="MUS_SAFARI_ZONE" if catch else "MUS_B_PIKE",
                    weather="NONE",
                    kind="INDOOR" if m.name == "Glasshouse" else "ROUTE", run=True)
        pory = MAPSCRIPTS["catch"].format(n=m.name) if catch else MAPSCRIPTS[m.name]
        kit.wr(f"data/maps/{name}/scripts.pory", "// Generated by dev_scripts/battle_garden/install_gardens.py. Do not edit.\n" + pory)
    encounters()
    print("installed %d tilesets and %d maps" % (len(SETS), len(maps)))


if __name__ == "__main__":
    install("--write" in sys.argv)
