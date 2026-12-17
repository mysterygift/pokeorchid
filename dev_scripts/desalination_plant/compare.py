"""Every new piece beside the nearest thing in vanilla Emerald: the second pass, the third, and vanilla, at one scale, with the same four measurements.
usage: compare.py [--check]"""
import colorsys
import sys

import kit
import art
import art_depth as two
import art_gen3 as gen3
import exterior as ex
import interior as it
import rebuild as R
import rebuild_art as ra
import valves
from PIL import Image, ImageDraw

CON, GRASS, SAND, ROOF, FLOOR = ("changu_airport", 0x241), ("changu_airport", 0x001), ("changu_airport", 0x121), ("changu_airport", 0x309), ("facility", 0x2F0)


def van(sec, rows, top=True):
    """a vanilla piece: its own blocks. top True: without the floor it stands on, so it can go on the same ground as ours"""
    rr = [r.split() for r in rows.split("/")]
    im = Image.new("RGBA", (16 * max(map(len, rr)), 16 * len(rr)))
    for j, r in enumerate(rr):
        for i, n in enumerate(r):
            if n != ".":
                im.alpha_composite(kit.meta(sec, int(n, 16), top), (i * 16, j * 16))
    return im


GANTRY, MACHINE = van("mossdeep", "371/381/391"), van("facility", "282 283/288 289/290 291")
ROCKET, BOILER = van("mossdeep", "37B 37C/38B 38C/39B 39C"), van("facility", "22B 22C 22D 22E/233 234 235 236/23B 23C 23D 23E/243 244 245 246", None)
RAIL, ROCKS = van("facility", "286 269 25E/260 . 2A4/268 269 2AC"), van("pacifidlog", "207 217")
GLASS, BUSH, STOOL = van("mossdeep", "2DC 2DD 2DE/2EC 2ED 2EE", None), van("changu_airport", "025", None), van("facility", "21D", None)
CONSOLE = van("facility", "230 231 230 232/238 239 238 23A", None)

NEW = [("Tank (the Power Plant's)", "tank", (), CON, MACHINE, "hideout machine"), ("Transformer (the Power Plant's)", "transformer", (), GRASS, MACHINE, "hideout machine"),
       ("Crane", "crane", (), SAND, GANTRY, "Mossdeep's gantry"), ("Steel frame", "frame", (), CON, RAIL, "hideout rails"), ("Scaffolding", "scaffold", (), CON, RAIL, "hideout rails"),
       ("Roof light", "skylight", (), ROOF, GLASS, "Space Centre glass"), ("Roof trough", "planter", (), ROOF, BUSH, "General's bush"), ("Membranes behind glass", "hall_glass", (), CON, GLASS, "Space Centre glass"),
       ("Pressure vessels, indoors", "rack", (), FLOOR, CONSOLE, "hideout consoles"), ("Pump", "pump", (), FLOOR, MACHINE, "now this piece itself")]
BUILT = [("Chimney", "stack", (), CON, ROCKET, "Mossdeep's rocket"), ("Intake pipe, across", "pipe", ("hf",), CON, RAIL, "hideout rails"), ("Intake pipe, down", "pipe", ("vf",), GRASS, RAIL, "hideout rails"),
         ("Pipe bend", "pipe", ("sw",), CON, MACHINE, "hideout machine"), ("Heap of rubble", "rubble", (0,), CON, ROCKS, "Pacifidlog's boulders"), ("Rubble", "rubble", (2,), CON, ROCKS, "Pacifidlog's boulders"),
         ("Fallen chimney", "fallen", (), CON, ROCKET, "Mossdeep's rocket"), ("Hand wheel", "wheel", (0,), FLOOR, STOOL, "hideout stool"), ("Valve basin", "basin", (0, "sea", "fresh"), FLOOR, RAIL, "hideout rails"),
         ("Channel, full", "channel_h", ("sea",), FLOOR, RAIL, "hideout rails"), ("Channel, dry", "channel_v", (None,), FLOOR, RAIL, "hideout rails"), ("Grille", "grille", ("sea",), FLOOR, MACHINE, "hideout machine"),
         ("Pipe between filters", "pipe_v", (), FLOOR, MACHINE, "hideout machine"), ("Pipe with a window", "glass", ("sea",), FLOOR, MACHINE, "hideout machine"),
         ("Giant boiler: no change", "big_boiler", ("cold",), FLOOR, BOILER, "hideout boiler")]


def measure(im):
    """-> share of the edge that is dark, shades to a tile, colour strength, and pixels unlike all four neighbours"""
    p, w, h = im.load(), im.width, im.height
    on = {(x, y): p[x, y][:3] for x in range(w) for y in range(h) if p[x, y][3] and p[x, y][:3] != two.SHADOW}
    near = lambda x, y: ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1))
    edge = [c for (x, y), c in on.items() if any(q not in on for q in near(x, y))]
    dark = sum(sum(c) < 330 for c in edge) / max(1, len(edge))
    tiles = [len({on[x + i, y + j] for i in range(8) for j in range(8) if (x + i, y + j) in on}) for x in range(0, w, 8) for y in range(0, h, 8)]
    tiles = [t for t in tiles if t]
    sat = sum(colorsys.rgb_to_hsv(*[v / 255 for v in c])[1] for c in on.values()) / len(on)
    lone = sum(all(on.get(q, c) != c or q not in on for q in near(x, y)) for (x, y), c in on.items()) / len(on)
    return "%d%% dark edge, %.1f shades a tile" % (round(dark * 100), sum(tiles) / len(tiles)), "%d%% colour, %d%% specks" % (round(sat * 100), round(lone * 100))


def on(im, ground):
    w, h = (im.width + 31) // 16, (im.height + 31) // 16
    b = Image.new("RGBA", (w * 16, h * 16))
    for i in range(w):
        for j in range(h):
            b.paste(kit.meta(*ground), (i * 16, j * 16))
    t, g = im.copy(), b.load()
    p = t.load()
    for y in range(t.height):
        for x in range(t.width):
            if p[x, y][3] and p[x, y][:3] == two.SHADOW:
                c = g[x + 8, y + 8][:3]
                p[x, y] = {**ex.SHADE, **R.ROOF}.get(c, tuple(int(v * .78) for v in c)) + (255,)
    b.alpha_composite(t, (8, 8))
    return b


def sheet(path, title, notes, rows, old, cols=2, s=3):
    cells = []
    for name, f, k, ground, v, what in rows:
        now = MACHINE if f == "pump" else getattr(gen3, f)(*k)
        ims = [(c, on(i, ground), measure(i)) for c, i in (("second pass", getattr(old, f)(*k)), ("third pass", now), ("vanilla: " + what, v))]
        cw = [max(i.width * s, 215) for _, i, _ in ims]
        c = Image.new("RGB", (sum(cw) + 24, 24 + 18 + max(i.height for _, i, _ in ims) * s + 36), (28, 28, 40))
        d, x = ImageDraw.Draw(c), 6
        d.text((6, 3), name, fill=kit.GOLD, font=kit.font(16))
        for (cap, i, (m1, m2)), w in zip(ims, cw):
            d.text((x, 24), cap, fill=kit.FG, font=kit.font(13))
            c.paste(i.resize((i.width * s, i.height * s), 0).convert("RGB"), (x, 42))
            d.text((x, 44 + i.height * s), m1, fill=kit.DIM, font=kit.font(12)), d.text((x, 60 + i.height * s), m2, fill=kit.DIM, font=kit.font(12))
            x += w + 6
        cells.append(c)
    W = 12 + max(c.width for c in cells) * cols + 12 * cols
    lines, x, y, h, put = [], 12, 48 + 18 * len(notes), 0, []
    for c in cells:
        if x + c.width + 12 > W:
            x, y, h = 12, y + h + 12, 0
        put.append((c, x, y))
        x, h = x + c.width + 12, max(h, c.height)
    out = Image.new("RGB", (W, y + h + 12), kit.BG)
    d = ImageDraw.Draw(out)
    d.text((12, 8), title, fill=kit.FG, font=kit.font(22))
    for i, n in enumerate(notes):
        d.text((12, 40 + 18 * i), n, fill=kit.DIM, font=kit.font(14))
    for c, x, y in put:
        out.paste(c, (x, y))
    out.save(kit.OUT + "/" + path)
    print(path, out.size)


def check():
    """the plant that's on dev, redrawn: the same palettes, and whether it still fits"""
    print("intact, second pass", ex.count(ex.intact(people=False)), "third", ex.count(ex.intact(gen3, False)))
    print("ruin, second pass", ex.count(ex.ruin(people=False)), "third", ex.count(ex.ruin(gen3, False)))
    i, r = ex.intact, ex.ruin
    ex.intact, ex.ruin = (lambda a=gen3, people=True: i(gen3, people)), (lambda a=gen3, people=True: r(gen3, people))
    ex.intact.__name__, ex.ruin.__name__ = "intact", "ruin"
    try:
        print("every 8 x 8 fits two palettes:", ex.palettes())
        print("walking:", ex.check())
    finally:
        ex.intact, ex.ruin = i, r
    real = it.boiler_hall
    it.boiler_hall = lambda a=gen3, *k, **kw: real(gen3, *k, **kw)
    try:
        print("boiler hall fits its palettes:", it.palettes())
    finally:
        it.boiler_hall = real
    hall = {}
    for a in (two, gen3):                                            # the valve hall over all 64 settings, the water left out: it runs underneath
        wet, tot = two.water, kit.Room(1, 1, "facility", valves.F)
        two.water = lambda s: Image.new("RGBA", (16, 16))
        for b in range(64):
            tot.new.update(valves.room(b, a, people=False).new)
        two.water = wet
        hall[a.__name__] = tot.budget()[1]
    print("valve hall, new tiles over all settings:", hall)
    pals = [frozenset(tuple(c) for c in kit.pair("facility").pal(n)[1:]) for n in range(9)] + [frozenset(two.PLANT), frozenset(art.TO_FRESH.values()) | frozenset(art.FRESH) | frozenset(art.SEA)]
    for a in (two, gen3):
        bad = set()
        for b in (0, 21, 42, 63):
            im = valves.room(b, a, people=False).render().convert("RGB")
            p = im.load()
            for y in range(0, im.height, 8):
                for x in range(0, im.width, 8):
                    c = {p[x + i, y + j] for i in range(8) for j in range(8)}
                    if not any(c <= q | r for q in pals for r in pals):
                        bad.add((x // 16, y // 16))
        print("valve hall,", a.__name__, "squares over two palettes:", sorted(bad))


MEANS = "Dark edge: how much of the outline is dark slate. Colour: how strong the colours are. Specks: pixels unlike all their neighbours. The stool, consoles, glass, bush and boiler are measured with some floor or wall, so their edge reads low."


def main():
    if "--check" in sys.argv:
        return check()
    sheet("33_vanilla_rebuilt.png", "The rebuilt plant's new tiles beside vanilla Emerald's", (MEANS,), NEW, ra.pick(2))
    sheet("34_vanilla_built.png", "The tiles already on dev beside vanilla Emerald's", ("The third pass is a mockup. Nothing in the game has changed.", MEANS), BUILT, two)
    yard, hole = (3 * 16, 20 * 16, 43 * 16, 36 * 16), (3 * 16, 13 * 16, 43 * 16, 36 * 16)
    cut = lambda f, a, b: f(a, False).render().crop(b)
    hall = lambda a: valves.room(0, a=a, people=False).render().crop((0, 0, 37 * 16, 16 * 16))
    kit.sheet("35_built_before_after.png", "The plant on dev: as it is, and redrawn closer to vanilla", [(c + n, i) for c, f in (("The plant, ", lambda a: cut(ex.intact, a, yard)), ("The crater, ", lambda a: cut(ex.ruin, a, hole)),
              ("The valve hall, ", hall)) for n, i in (("before", f(two)), ("after", f(gen3)))], 2, 2, ("Mockups. Nothing in the game has changed.",))
    cells = [("%s, %s" % (w, n), on(f(k), CON)) for n, k in (("heap", 0), ("heap", 1), ("loose", 2), ("loose", 3)) for w, f in (("On dev", two.rubble), ("Boulders", gen3.boulders), ("Blocks and brick", gen3.rubble))]
    kit.sheet("41_rubble.png", "The rubble: on dev, as boulders, and as broken blocks and brick", cells + [("Vanilla: Pacifidlog's boulders", on(ROCKS, CON))], 4, 3, (
        "The blocks and bricks use the hideout's steel palette, with vanilla's dark outline. The boulders match vanilla too, but look like natural rocks.",))
    b = it.boiler_hall(gen3, state="last", cast=it.LAST())
    kit.sheet("42_rubble_places.png", "The new rubble where it lies", [("The crater", ex.ruin(gen3).render().crop(hole)), ("The boiler hall, the last few seconds", b.render())], 2, 2, ("Mockups. Nothing in the game has changed.",))

if __name__ == "__main__":
    main()
