"""Every new piece of the water plant's: before, after, and the nearest thing in vanilla Emerald, at one scale with the Desalination Plant's four measurements.
usage, from the repo root: .venv/bin/python -B dev_scripts/water_plant/compare_water.py"""
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import falls as F  # noqa: E402
import falls_site as Site  # noqa: E402
import wart as one  # noqa: E402
import wart_gen3 as new  # noqa: E402
import centre as C  # noqa: E402
from falls import AP, CG, SH, TP, kit  # noqa: E402
import compare as K  # noqa: E402
import petition_art as P  # noqa: E402
import ice_art as ice1  # noqa: E402
import ice_gen3 as ice3  # noqa: E402
from PIL import Image, ImageDraw  # noqa: E402

kit.OUT = os.path.join(HERE, "mockups")
GRASS, SOIL, ICE, PAVE = (SH, 0x001), (SH, 0x10C), ("cave", 0x381), (AP, 0x241)
van = K.van


def part(f, x0, y0, x1, y1):
    """a piece of a finished scene, in the map's own squares"""
    return f.render().crop(((x0 - F.X0) * 16, (y0 - F.Y0) * 16, (x1 + 1 - F.X0) * 16, (y1 + 1 - F.Y0) * 16))


def scene(f, *q):
    return ("scene", part(f, *q))


def gen(rows, g=True):
    return van(SH, rows, None if g else True)


def ontop(sec, rows, grounds):
    im = van(sec, rows, None)
    return kit.lift(im, [kit.meta(sec, n) for n in grounds])


def ice_pool(a):
    import cave
    m = kit.Room(4, 3, "cave", 0x381)
    cells = {(x, y) for x in (0, 1, 2, 3) for y in (0, 1, 2)}
    for x, y in cells:
        m.art(a.water(y == 0, x == 3, y == 2, x == 0), x * 16, y * 16, ("w", x, y))
    return m.im


old3, old4, old7, s3, s4, s5, s7 = (F.stage(3, "C", False), F.stage(4, "C", False), F.stage(7, "C", False), Site.stage(3, False), Site.stage(4, False), Site.stage(5, False), Site.stage(7, False))
POND = gen("0B0 0B1 0B1 0B2/0B8 0A1 0A1 0BA/0B8 0A1 0A1 0BA/001 001 001 001")
FALL = gen("0BB 0B3 0BC/0B9 0B9 0B9/0C1 0C1 0C1")
WARE = van(TP, "399 39A 39A 39A 39B/399 39A 39A 39A 39B/39C 39D 39D 39D 39E/39F 3A0 3A0 3A0 3A1/3A2 3A3 3A3 3A3 3A4", None)
BOULDER = ontop(SH, "0E0", (0x001,))
SIGN, SIGN2 = ontop(SH, "003", (0x001,)), ontop(SH, "01B", (0x001,))
LAVA, MOUTH, ROCK = van("cave", "365 366 367/371 35F 370/371 35F 370", None), van("cave", "32D 32E 32F", None), van("cave", "37D 37E", None)
OTABLE, FRAME = van(C.OC, "22A 22B 22B 22C/232 248 249 234", None), van(C.LC, "258 259", None)
COT = ontop(SH, "355 356/35D 35E", (0x001,))

ROWS = [
    ("Footings for the pump house", scene(old3, 46, 46, 56, 52), scene(s3, 41, 43, 48, 50), ("scene", POND), "General's pond bank", GRASS),
    ("Filter beds", scene(old7, 52, 45, 57, 53), scene(s5, 48, 43, 53, 51), ("scene", POND), "General's pond", GRASS),
    ("Walls without a roof", scene(old4, 45, 45, 51, 53), scene(s4, 41, 43, 47, 50), ("scene", WARE), "Slateport's warehouse", GRASS),
    ("The finished building", scene(old7, 45, 44, 51, 53), scene(s7, 41, 43, 47, 50), ("scene", WARE), "Slateport's warehouse", GRASS),
    ("Step between the beds", None, new.weir("full"), ("scene", FALL), "General's waterfall", GRASS),
    ("Water under the road", None, new.culvert("wet"), K.RAIL, "hideout rails", GRASS),
    ("Intake", scene(F.stage(4, "C", False), 47, 42, 49, 45), new.headwall(), K.MACHINE, "hideout machine", GRASS),
    ("Little gate", None, new.sluice(), K.RAIL, "hideout rails", GRASS),
    ("Heap of earth", one.heap(), new.heap(), BOULDER, "General's boulder", SOIL),
    ("Footing", None, new.footing(), BOULDER, "General's boulder", SOIL),
    ("Well being dug", one.shaft(), new.shaft(), K.GANTRY, "Mossdeep's gantry", SOIL),
    ("Peg", one.peg(), new.peg(), SIGN, "General's sign", GRASS),
    ("Scaffolding", one.scaffold(2), new.g3.scaffold(), K.RAIL, "hideout rails", PAVE),
    ("Boarded door", one.doorway(), new.doorway(), None, "", PAVE),
    ("Under the thatch", None, new.lodge(), COT, "the Reserve's board (already in the game)", GRASS),
    ("Heater", ice1.heater(True), ice3.heater(True), K.MACHINE, "hideout machine", ICE),
    ("Warm pool", ("scene", ice_pool(ice1)), ("scene", ice_pool(ice3)), ("scene", LAVA), "Cave's lava bank", ICE),
    ("Icicles", None, ice3.curtain(), ("scene", ROCK), "Cave's ice rocks", ICE),
    ("Fall, warm", ice1.fall(True), ice3.fall(True), ("scene", FALL), "General's waterfall", ICE),
    ("Fall, frozen", ice1.fall(False), ice3.fall(False), ("scene", FALL), "General's waterfall", ICE),
    ("Melted gap", ice1.gap(), ice3.gap(), ("scene", MOUTH), "Cave's way through", ICE),
    ("Puddle", ice1.puddle(1), ice3.puddle(1), None, "", ICE),
    ("Model of the falls", None, ("scene", C.room(False).render().crop((7 * 16, 6 * 16, 14 * 16, 10 * 16))), ("scene", OTABLE), "Oceanic Museum's table", PAVE),
    ("The petition, framed", None, C.names(), ("scene", FRAME), "Lilycove Museum's frame", PAVE),
    ("Petition table (in the game)", P.table_one(), P.table(), ("scene", OTABLE), "Oceanic Museum's table", GRASS),
    ("Petition board (in the game)", P.board_one(), P.board(), SIGN2, "General's notice", GRASS),
]


def show(i, ground):
    if i is None:
        return None, ("", "")
    if isinstance(i, tuple):
        return i[1], K.measure(i[1])
    return K.on(i, ground), K.measure(i)


def main(s=3):
    cells = []
    for name, a, b, v, what, ground in ROWS:
        ims = [(c, *show(i, ground)) for c, i in (("before", a), ("after", b), ("vanilla: " + what, v)) if i is not None]
        cw = [max(i.width * s, 200, int(kit.font(13).getlength(c)) + 6) for c, i, _ in ims]
        im = Image.new("RGB", (sum(cw) + 6 * len(cw) + 6, 78 + max(i.height for _, i, _ in ims) * s), (28, 28, 40))
        d, x = ImageDraw.Draw(im), 6
        d.text((6, 3), name, fill=kit.GOLD, font=kit.font(16))
        for (c, i, (m1, m2)), w in zip(ims, cw):
            d.text((x, 24), c, fill=kit.FG, font=kit.font(13))
            im.paste(i.resize((i.width * s, i.height * s), 0).convert("RGB"), (x, 42))
            y = 44 + i.height * s
            d.text((x, y), m1, fill=kit.DIM, font=kit.font(12)), d.text((x, y + 16), m2, fill=kit.DIM, font=kit.font(12))
            x += w + 6
        cells.append(im)
    W, x, y, h, put = 2600, 12, 84, 0, []
    for c in cells:
        if x + c.width + 12 > W:
            x, y, h = 12, y + h + 12, 0
        put.append((c, x, y))
        x, h = x + c.width + 12, max(h, c.height)
    out = Image.new("RGB", (W, y + h + 12), kit.BG)
    d = ImageDraw.Draw(out)
    d.text((12, 8), "The water plant's new pieces: before, after, and the nearest thing in vanilla Emerald", fill=kit.FG, font=kit.font(22))
    d.text((12, 40), "Only the petition's table and board are in the game. Where there's no 'before', the piece is new in this round.", fill=kit.DIM, font=kit.font(14))
    d.text((12, 58), "Dark edge: how much of the outline is dark slate. Colour: how strong it is. Specks: pixels unlike all their neighbours. Cut-outs of whole scenes are measured with their ground.", fill=kit.DIM, font=kit.font(14))
    for c, x, y in put:
        out.paste(c, (x, y))
    out.save(kit.OUT + "/16_beside_vanilla.png")
    print(out.size)


if __name__ == "__main__":
    main()
