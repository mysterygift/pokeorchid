"""Install the approved V2 art as three secondary tilesets (primary: gTileset_General).

  gTileset_Pinestamp            the town and its weekly market
  gTileset_PinestampFestival    the same town during the harvest festival
  gTileset_PinestampAllotments  the farm: beds, crops, sheds, hay, yard, fences

Maps that touch are drawn with one tileset, so what they share must sit in the same slots. The packer fills one base (the town's
Centre, Mart and flower blocks, which use only General's tiles, then the log houses) and copies it into all three; the town and
the festival go on to share their poles, lanterns, benches and the stalls that stand in both.

Tiles 496-511 stay blank: opening doors are drawn there. Palette 11 is Tosa Port's lit glass, for the Centre and Mart.
07.pla lights the log houses' windows at night: their glass is the only thing that uses palette 7's colours 9 and 10.
kit.json lists every piece (metatile/collision/elevation per cell) and the crop blocks by name.

usage (.venv/bin/python dev_scripts/pinestamp_tileset/install.py ...; close Porymap first):
  --install    write the three tilesets and kit.json from scratch. Ids can move: once a map uses them, repoint its cells by kit.json
  --labels     the log house door and the crop blocks in include/constants/metatile_labels.h
  --prefabs    add or replace the "Pinestamp: ..." prefabs
  --render     draw every piece back out of the installed files, compare with the art -> mockups/v2_8_installed_*.png
"""
import copy, json, os, shutil, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from core import *  # noqa: F401,F403
import town as T1, town2 as T2, stalls2 as S, farm2 as F, solid
import sheet as Z

SEC = os.path.join(ROOT, "data/tilesets/secondary")
KIT, PREFABS = os.path.join(HERE, "kit.json"), os.path.join(ROOT, "prefabs.json")
NAMES = {"pinestamp": "gTileset_Pinestamp", "pinestamp_festival": "gTileset_PinestampFestival", "pinestamp_allotments": "gTileset_PinestampAllotments"}
NORMAL, COVERED, COUNTER, DOOR = 0x0000, 0x1000, 0x80, 0x69           # layer types and behaviours
OVER, VENDOR, WALL = (NORMAL, 0, 3), (NORMAL, 0, 3), (NORMAL, 1, 0)   # (attributes, collision, elevation)
SOLID, SERVE, FLAT = (COVERED, 1, 0), (COVERED | COUNTER, 1, 0), (COVERED, 0, 3)
GRASS, SAND = 0x001, 0x121
ANIMATED = {*range(432, 462), *range(464, 474), *range(480, 490), *range(496, 502), *range(508, 512)}
CARRY = [0x241, 0x243, 0x24C, 0x250, *range(0x252, 0x256), *range(0x258, 0x25E), 0x26A, 0x286, 0x287, 0x28F, 0x2CC]
GEN, PORT = Z.GEN.p, tsio.Tileset("secondary/tosa_port")
HOUSE, REST = (6, 7, 0, 1, 2, 3, 4, 5), (8, 9, 10, 12, 2, 3, 0, 1, 4, 5)


def variants(t):
    h = tuple(r[::-1] for r in t)
    return [(t, 0), (h, 1 << 10), (t[::-1], 1 << 11), (h[::-1], 3 << 10)]


class Pack:
    def __init__(self):
        self.tiles, self.meta, self.attrs, self.kit, self.crops = [None] * 512, [None] * 512, [0] * 512, {}, {}
        self.tiles[0] = ((0,) * 8,) * 8
        self.index, self.cells, self.art = {}, {}, {}
        for i, t in enumerate(GEN.tiles):                                   # General's own tiles cost nothing
            t = tuple(map(tuple, t))
            if i not in ANIMATED and any(map(any, t)):
                self.index.setdefault(t, i)

    # ---- tiles
    def entry(self, px, pals):
        cols = {c for r in px for c in r if c}
        if not cols:
            return None
        fit = [n for n in pals if cols <= set(Z.PALS[n])]
        assert fit, cols
        keys = [tuple(tuple(Z.PALS[n].index(c) + 1 if c else 0 for c in r) for r in px) for n in fit]
        for n, k in zip(fit, keys):
            for v, f in variants(k):
                if v in self.index:
                    return self.index[v] | f | n << 12
        i = next((i for i in range(1, 496) if self.tiles[i] is None), None)
        assert i, "no tiles left"
        self.tiles[i] = keys[0]; self.index[keys[0]] = 512 + i
        return 512 + i | fit[0] << 12

    def quads(self, a, cx, cy, pals):
        """four entries of cell cx, cy; None where the art is clear"""
        if a is None:
            return [None] * 4
        return [self.entry([[a.px[cy * 16 + q // 2 * 8 + j][cx * 16 + q % 2 * 8 + i] for i in range(8)] for j in range(8)], pals) for q in range(4)]

    # ---- metatiles
    def room(self, w, h, want):
        """a w x h gap in Porymap's 8-wide picker for the wanted cells"""
        for y in range(64 - h + 1):
            for x in range(8 - w + 1):
                if all(self.meta[(y + j) * 8 + x + i] is None and (y + j) * 8 + x + i for i, j in want):
                    return {(i, j): (y + j) * 8 + x + i for i, j in want}

    def add(self, name, top, cell, bottom=None, ground=GRASS, pals=REST, keep=True, at=None):
        """cell(x, y) -> (attributes, collision, elevation). bottom: art under sprites, over the ground. ground: id or f(x, y)"""
        w, h = top.w // 16, top.h // 16
        g = ground if callable(ground) else lambda x, y: ground
        new, rows, whole = {}, [], {}
        for y in range(h):
            for x in range(w):
                up, lo = self.quads(top, x, y, pals), self.quads(bottom, x, y, pals)
                if not any(e is not None for e in up + lo):
                    continue
                base = GEN.metatiles[g(x, y)][:4]
                assert not any(e & 0x3FF for e in GEN.metatiles[g(x, y)][4:])
                whole[x, y] = (tuple(b if e is None else e for e, b in zip(lo, base)) + tuple(e or 0 for e in up), cell(x, y)[0])
        want = [k for k, m in whole.items() if m not in self.cells]
        if at and want:
            assert w == h == 1 and self.meta[at - 512] is None
            new = {(0, 0): at - 512}
        elif w <= 8 and want and len(want) > len(whole) // 2:                  # mostly new: keep the piece together
            new = self.room(w, h, list(whole)) or {}
        for k, m in whole.items():
            if k not in new and m not in self.cells:
                new[k] = next(i for i in range(1, 512) if self.meta[i] is None and i not in new.values())
        for k, i in new.items():
            self.meta[i], self.attrs[i] = whole[k]; self.cells.setdefault(whole[k], 512 + i)
        for y in range(h):
            rows.append([("%#05x/%d/%d" % ((512 + new[x, y] if (x, y) in new else self.cells[whole[x, y]],) + tuple(cell(x, y)[1:]))) if (x, y) in whole
                         else "%#05x/0/3" % g(x, y) for x in range(w)])
        if keep:
            self.kit[name] = rows
            self.art[name] = (top, bottom, g)
        return rows

    def both(self, name, top, cell, **k):
        """on grass and on sand: the same tiles, so only metatiles"""
        self.add(name, top, cell, **k), self.add(name + ", sand", top, cell, ground=SAND, **k)

    # ---- files
    def write(self, rel):
        d = os.path.join(SEC, rel); shutil.rmtree(d, ignore_errors=True); os.makedirs(d + "/palettes")
        from PIL import Image
        im = Image.new("P", (128, 256), 0); im.putpalette([v for i in range(16) for v in (i * 17,) * 3]); dot = im.load()
        for n, t in enumerate(self.tiles):
            for y in range(8):
                for x in range(8):
                    dot[n % 16 * 8 + x, n // 16 * 8 + y] = t[y][x] if t else 0
        im.save(d + "/tiles.png", bits=4)
        open(d + "/metatiles.bin", "wb").write(struct.pack("<4096H", *(e for m in self.meta for e in (m or [0] * 8))))
        open(d + "/metatile_attributes.bin", "wb").write(struct.pack("<512H", *self.attrs))
        for n in range(16):
            p = list(PORT.pals[n])
            if n in (6, 7, 8, 9, 10, 12):
                p = [PORT.pals[11][0]] + list(Z.PALS[n])
            assert len(p) == 16, (n, len(p))
            open(d + "/palettes/%02d.pal" % n, "w", newline="").write("JASC-PAL\r\n0100\r\n16\r\n" + "".join("%d %d %d\r\n" % tuple(c) for c in p))
        shutil.copy(os.path.join(SEC, "tosa_port/palettes/11.pla"), d + "/palettes")
        open(d + "/palettes/07.pla", "w").write("# log house glass\n0\n9\n10\n")
        nt, nm = sum(t is not None for t in self.tiles[1:]), sum(m is not None for m in self.meta)
        print("%-22s tiles %d of 495, metatiles %d of 511" % (rel, nt, nm))
        return dict(tiles=nt, metatiles=nm, prefabs=self.kit, crops=self.crops)


# =================================================================== what stands where
last = lambda n, foot: lambda x, y: foot if y == n else OVER                  # noqa: E731


def house(w):
    d = 2 if w == 5 else 1
    return lambda x, y: OVER if y == 0 else (COVERED | DOOR, 1, 0) if (x, y) == (d, 3) else SOLID if y == 3 else WALL


def stall_cell(x, y):
    return OVER if y == 0 else WALL if y == 1 else SERVE if y == 3 else VENDOR if x == 1 else WALL


def base():
    t = Pack()
    for m in CARRY:
        e = PORT.metatiles[m - 512]
        assert all(v & 0x3FF < 512 and (v >> 12 < 6 or v >> 12 == 11) for v in e), hex(m)
        t.meta[m - 512], t.attrs[m - 512] = tuple(e), PORT.attrs[m - 512]
    for w in (5, 4):
        t.add("Log house, %d wide" % w, T1.house(w), house(w), pals=HOUSE)
    return t


def stall(t, *names):
    from mockups2 import layers
    for n in names:
        if n in dict(S.STALLS):
            lo, hi = layers(*dict(S.STALLS)[n]())
            t.both("Stall: " + n, hi, stall_cell, bottom=lo)
        elif "cart" in n:
            t.both(n, dict(S.SMALL)[n](), last(2, SERVE))
        else:
            t.both(n, dict(S.SMALL)[n](), lambda x, y: SOLID)


def street(t):
    """poles, wires, lanterns, bunting, benches"""
    for k in ("plain", "transformer", "lamp"):
        t.both("Power pole, " + k, T2.pole(k), last(3, SOLID))
    run = T2.line(8, ["plain", "plain"])
    t.both("Power line, 8 cells", run, lambda x, y: SOLID if y == 3 else OVER)
    t.both("Power wires going north", T2.wire_ns(1), lambda x, y: OVER)
    string(t, "Lanterns", "lantern")
    ns = T2.string_ns(4)
    t.both("Lanterns going north, 5 cells", ns, lambda x, y: SOLID if y in (1, 5) else OVER)
    for x, g in ((0, 0x120), (1, 0x122)):                                   # strung across a path two cells wide
        for nm, a in (("Lantern, path edge", T2.string_cell("flat", "lantern", x)), ("Wires, path edge", T2.wire("flat"))):
            t.add("%s %s" % (nm, "left right".split()[x]), a, lambda x, y: OVER, ground=g)
    for n, b in T1.BENCHES.items():
        a = T1.lift(T1.RES, b)
        t.add("Bench, " + n, a, last(1, SOLID), pals=(2, 3, 0, 1, 4, 5))      # grass only: its shadow is green


def string(t, name, hang):
    foot = lambda x, y: SOLID if y and x % 5 == 0 else OVER                 # noqa: E731
    t.both(name + ", 6 cells", T2.string(5, hang), foot)
    t.both(name + ", 11 cells", T2.string(5, hang, 3), foot)


def town(t):
    stall(t, "Honey and jam", "Bakery", "Flowers", "Sweetcorn, aubergine and squash", "Pottery mat")
    t.both("Stall, packed up", S.packed(), lambda x, y: OVER if y == 0 else SOLID)


def festival(t):
    stall(t, "Goldeen scooping", "Candyfloss", "Festival masks", "Ring toss and prizes")
    string(t, "Bunting", "bunting")
    foot = lambda x, y: SOLID if y == 3 else OVER                           # noqa: E731
    t.both("Harvest gate", S.arch(), foot)
    t.add("Harvest gate, over a path 3 wide", S.arch(), foot, ground=lambda x, y: {1: 0x120, 2: 0x121, 3: 0x122}.get(x, GRASS))
    t.add("Harvest gate, over a path 2 wide", S.arch(), foot, ground=lambda x, y: {1: 0x120, 2: 0x122}.get(x, GRASS))
    a = S.giant_pumpkin()
    t.add("Giant pumpkin", a, last(1, SOLID), bottom=F.ground("pumpkin", a))


CROP_IDS = {"Seedlings": "Seedling", "Young plants": "Young", "Carrots": "Carrots", "Pak choi": "PakChoi", "Cabbage": "Cabbage", "Pumpkins": "Pumpkin",
            "Strawberries": "Strawberries", "Wheat": "Wheat", "Sweetcorn": "Sweetcorn", "Tomatoes on canes": "Tomatoes", "Aubergines": "EggantBerries"}


def part(a, cx, cy, w=1, h=1):
    b = Art(16 * w, 16 * h); b.px = [r[cx * 16:(cx + w) * 16] for r in a.px[cy * 16:(cy + h) * 16]]
    return b


def allotments(t):
    one = lambda n, *a, **k: t.add(n, *a, keep=False, **k)[0][0].split("/")[0]  # noqa: E731
    clear, crops = Art(16, 16), dict(F.crops())
    at = next(512 + i for i in range(8, 480, 8) if not any(t.meta[i:i + 32]))
    # one block per crop and state, wherever the plot lies, in a run the game can count along: first block + 2 * crop + watered
    for k, n in enumerate(["Bare"] + list(CROP_IDS)):
        a = part(crops[n], 0, crops[n].h // 16 - 1) if n in crops else clear
        t.crops[CROP_IDS.get(n, n)] = {s: one(n, a, lambda x, y: SOLID, bottom=F.plot(s == "wet"), at=at + 2 * k + (s == "wet")) for s in ("dry", "wet")}
    t.crops["Trodden"] = {"dry": one("trodden", clear, lambda x, y: FLAT, bottom=F.trodden(), at=at + 24)}
    for k, n in enumerate(n for n, a in crops.items() if a.h == 32 and any(map(any, a.px[:16]))):         # the cell behind a tall crop
        t.crops[CROP_IDS[n]]["top"] = one(n + " top", part(crops[n], 0, 0), lambda x, y: OVER, bottom=F.trodden(), at=at + 25 + k)
    blank = lambda w, h: Art(16 * w, 16 * h)                                # noqa: E731
    cell = lambda x, y: SOLID if y in (2, 4) and 0 < x < 7 else FLAT        # noqa: E731
    t.add("Bed, 12 plots", blank(8, 6), cell, bottom=F.bed(6))
    sp = blank(8, 6).blit(F.sprinkler(), 0, 16).blit(F.sprinkler(), 112, 16)
    t.add("Bed, 12 plots, sprinklers", sp, lambda x, y: SOLID if y == 1 and x in (0, 7) else cell(x, y), bottom=F.bed(6))
    t.add("Sprinkler", F.sprinkler(), lambda x, y: SOLID)

    def shaded(n, a, f, key=None):
        t.add(n, a, f, bottom=F.ground(key or n, a))
    shaded("Barn", solid.barn(), lambda x, y: OVER if y == 0 else SOLID, "barn")
    for n, a in (("Tool shed", solid.tool_shed()), ("Greenhouse", solid.greenhouse())):
        shaded(n, a, lambda x, y: OVER if y == 0 else SOLID, n.lower())
    shaded("Scarecrow", F.scarecrow(), last(1, SOLID), "scarecrow"), shaded("Scarecrow, pumpkin head", F.scarecrow("pumpkin"), last(1, SOLID), "scarecrow, pumpkin head")
    for k, w in (("straw", False), ("pumpkin", False)):                     # in a bed: on the walk between the rows
        a = F.scarecrow(k); bt = Art(16, 32).blit(F.plot(w)).blit(F.trodden(), 0, 16)
        t.add("Scarecrow on soil, " + k, a, lambda x, y: (NORMAL, 1, 0) if y == 0 else SOLID, bottom=bt)
    shaded("Hay bale", F.bales(), lambda x, y: SOLID, "bales 1"), shaded("Bale stack", F.bales(3), last(1, SOLID), "bales 3")
    shaded("Round bale", F.round_bale(), last(1, SOLID), "round bale")
    for n, a in F.small():
        shaded(n, a, last(a.h // 16 - 1, SOLID))
    for k in ("left", "ew", "right", "ns"):
        t.add("Fence, " + k, F.fence(k), lambda x, y: SOLID)
    t.add("Fence round a bed, 10 x 8", F.fence_run(10, 8), lambda x, y: SOLID)
    import cottage                                                          # last, so nothing drawn before it changes its id
    t.add("Farm cottage", cottage.cross(), lambda x, y: SOLID if y == 4 else house(5)(2 if (x, y) == (3, 3) else 0, y), pals=HOUSE)


def build():
    b = base(); farm = copy.deepcopy(b); allotments(farm)
    street(b); stall(b, "Harvest vegetables", "Satay grill", "Coconut and sugarcane", "Allotment surplus mat", "Kueh cart", "Shaved ice cart")
    f = copy.deepcopy(b); town(b), festival(f)
    return {"pinestamp": b, "pinestamp_festival": f, "pinestamp_allotments": farm}


def write_prefabs():
    kit, data = json.load(open(KIT)), json.load(open(PREFABS))
    data = [p for p in data if p["secondary_tileset"] not in NAMES.values()]; n = len(data)
    for rel, k in kit.items():
        for name, rows in k["prefabs"].items():
            data.append({"name": "Pinestamp: " + name, "width": len(rows[0]), "height": len(rows), "primary_tileset": "gTileset_General", "secondary_tileset": NAMES[rel],
                         "metatiles": [dict(zip(("x", "y", "metatile_id", "collision", "elevation"), (x, y, int(c.split("/")[0], 16), int(c.split("/")[1]), int(c.split("/")[2]))))
                                       for y, r in enumerate(rows) for x, c in enumerate(r)]})
    json.dump(data, open(PREFABS, "w"), indent=2)
    print("%d prefabs, %d added" % (len(data), len(data) - n))


LABELS = os.path.join(ROOT, "include/constants/metatile_labels.h")


def write_labels():
    """the log house's door and the crop blocks, for scripts and C"""
    kit = json.load(open(KIT)); s = open(LABELS).read()
    a, b = "// gTileset_Pinestamp*: written by dev_scripts/pinestamp_tileset/install.py --labels\n", "// end of gTileset_Pinestamp*\n"
    doors = {k["prefabs"]["Log house, %d wide" % w][3][2 if w == 5 else 1].split("/")[0] for k in kit.values() for w in (4, 5)}
    assert len(doors) == 1, doors
    out = [("Pinestamp_Door_LogHouse", doors.pop())]
    for n, c in kit["pinestamp_allotments"]["crops"].items():
        if n == "Trodden":
            out.append(("PinestampAllotments_Trodden", c["dry"])); continue
        for k, m in c.items():
            out.append(("PinestampAllotments_%s_%s" % ("Plot" if n == "Bare" else n, {"dry": "Dry", "wet": "Wet", "top": "CellBehind"}[k]), m))
    text = a + "".join("#define %-52s %s\n" % ("METATILE_" + n, "0x%03X" % int(m, 16)) for n, m in out) + b
    if a in s:
        s = s[:s.index(a)] + text + s[s.index(b) + len(b):]
    else:
        i = s.rindex("#endif // GUARD_METATILE_LABELS_H"); s = s[:i] + text + "\n" + s[i:]
    open(LABELS, "w").write(s); print(len(out), "labels")


def render():
    """every piece as the game will draw it, against the art it came from"""
    kit, packs, bad = json.load(open(KIT)), build(), 0
    for rel, k in kit.items():
        pair, out = tsio.Pair("primary/general", "secondary/" + rel), []
        for name, rows in k["prefabs"].items():
            w, h = len(rows[0]), len(rows); im, ref = (Z.Image.new("RGB", (16 * w, 16 * h)) for _ in "ab")
            top, bottom, g = packs[rel].art[name]
            for y, r in enumerate(rows):
                for x, c in enumerate(r):
                    pair.render_meta(im, int(c.split("/")[0], 16), x * 16, y * 16), Z.GEN.render_meta(ref, g(x, y), x * 16, y * 16)
            if bottom:
                Z.paste(ref, bottom, 0, 0)
            Z.paste(ref, top, 0, 0)
            if im.tobytes() != ref.tobytes():
                bad += 1; print("DIFFERS", rel, name)
            out.append((name, im))
        im = Z.Image.new("RGB", (16 * len(k["crops"]), 48))
        for x, (n, c) in enumerate(k["crops"].items()):
            for y, s in enumerate(("top", "dry", "wet")):
                pair.render_meta(im, int(c[s], 16) if s in c else 1, x * 16, y * 16)
        if k["crops"]:
            out.append(("Crop blocks: cell behind, dry, wet", im))
        Z.board(os.path.join(HERE, "mockups", "v2_8_installed_%s.png" % rel), NAMES[rel] + ", drawn from the installed files",
                "%d tiles of 495, %d metatiles of 511. One picture per Porymap prefab" % (k["tiles"], k["metatiles"]), out, 2, 1500)
    print("pieces that differ from the approved art:", bad)


if __name__ == "__main__":
    if "--install" in sys.argv:
        json.dump({r: p.write(r) for r, p in build().items()}, open(KIT, "w"), indent=1)
    if "--labels" in sys.argv:
        write_labels()
    if "--prefabs" in sys.argv:
        write_prefabs()
    if "--render" in sys.argv:
        render()
    if len(sys.argv) == 1:
        sys.exit(__doc__)
