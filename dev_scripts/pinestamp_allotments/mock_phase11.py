"""Phase 11, the town grows: what each level and each project adds to Pinestamp, drawn on the town as it is in data/. Every piece is already in both
of the town's tilesets (gTileset_Pinestamp, and gTileset_PinestampFestival for the festival's own layout), so there's nothing to install.

usage: .venv/bin/python -B dev_scripts/pinestamp_allotments/mock_phase11.py            -> mockups/phase11_*.png
       .venv/bin/python -B dev_scripts/pinestamp_allotments/mock_phase11.py --export   -> src/data/ranch_town_map.h, which the game draws from"""
import json, os, re, struct, sys
HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.abspath(os.path.join(HERE, "..", "..")); sys.path.insert(0, os.path.join(ROOT, "dev_scripts/rail_tileset"))
import tsio
from PIL import Image, ImageDraw, ImageFont
OUT = os.path.join(HERE, "mockups"); SECS = {"normal": "pinestamp", "market": "pinestamp", "festival": "pinestamp_festival"}
KIT = json.load(open(os.path.join(ROOT, "dev_scripts/pinestamp_tileset/kit.json"))); DAYS = {"normal": 1, "market": 2, "festival": 4}
ANY, NOT_FESTIVAL, MARKET, NORMAL = 7, 3, 2, 1
FLOWERS, PLANTER, WOOD_SIGN = 0x004, 0x007, 0x01B
# the picket fence in General
PEN = {"tl": 0x138, "t": 0x149, "tr": 0x13A, "l": 0x140, "r": 0x142, "bl": 0x148, "b": 0x149, "br": 0x14A}


def kit(name, x, y, need, days=ANY):
    for r, row in enumerate(KIT["pinestamp"]["prefabs"][name]):
        for c, cell in enumerate(row):
            m, solid, _ = cell.split("/"); m = int(m, 16)
            if m != 1:
                yield x + c, y + r, m, solid != "0", need, days


def cells(ids, spots, solid, need, days=ANY):
    for x, y in spots:
        yield x, y, ids, solid, need, days


def pen(x0, y0, x1, y1, need):
    for y in range(y0, y1 + 1):
        for x in range(x0, x1 + 1):
            k = ("t" if y == y0 else "b" if y == y1 else "") + ("l" if x == x0 else "r" if x == x1 else "")
            if k:
                yield x, y, PEN[k], True, need, ANY


def across(x, y, need, days):
    """lanterns over the north road, which is two wide with a ragged edge each side"""
    for r, row in enumerate(((0x270, 0x271, 0x249, 0x261, 0x274, 0x275), (0x278, 0x279, 0x251, 0x269, 0x001, 0x27D))):
        for c, m in enumerate(row):
            if m != 1:
                yield x + c, y + r, m, m in (0x278, 0x27D), need, days


def town():
    H = lambda y, xs: [(x, y) for x in xs]                                  # noqa: E731
    yield from cells(FLOWERS, H(13, (20, 21, 22, 27, 28, 29)) + [(14, 10), (14, 11), (9, 11)], False, "LEVEL(2)")
    yield from kit("Bench, back", 6, 24, "LEVEL(2)")
    yield from cells(PLANTER, H(10, (24, 25, 26)), True, "LEVEL(3)", NORMAL)
    yield from cells(PLANTER, [(19, 10), (32, 10)], True, "LEVEL(3)")
    yield from cells(PLANTER, [(19, 9)], True, "LEVEL(3)", NOT_FESTIVAL)
    yield from kit("Pottery mat", 28, 30, "LEVEL(3)", MARKET)
    yield from kit("Bench, sides", 24, 30, "LEVEL(4)")
    yield from cells(FLOWERS, [(15, 5), (13, 5), (18, 4), (19, 4)], False, "LEVEL(4)")
    yield from cells(FLOWERS, [(15, 9), (18, 9)], False, "LEVEL(4)", NOT_FESTIVAL)
    yield from cells(WOOD_SIGN, [(14, 5)], True, "LEVEL(5)")
    yield from cells(FLOWERS, [(15, 4), (14, 4), (14, 6), (13, 4), (13, 6)], False, "LEVEL(5)")
    yield from cells(FLOWERS, [(15, 6)], False, "LEVEL(5)", NOT_FESTIVAL)
    yield from across(14, 7, "LEVEL(5)", NOT_FESTIVAL)                      # where the festival has its gate
    for x, y in ((18, 13), (18, 19), (31, 13), (31, 19), (15, 17)):
        yield from kit("Lanterns going north, 5 cells", x, y, "PROJECT(LAMPS)")
    yield from cells(PLANTER, H(20, range(4, 8)) + H(22, range(4, 8)), True, "PROJECT(GARDEN)")
    yield from cells(WOOD_SIGN, [(8, 22)], True, "PROJECT(GARDEN)")
    yield from pen(8, 6, 12, 8, "PROJECT(DAY_CARE)")


def layout(day):
    n = "LAYOUT_PINESTAMP_TOWN" + ("_FESTIVAL" if day == "festival" else "")
    L = next(q for q in json.load(open(os.path.join(ROOT, "data/layouts/layouts.json")))["layouts"] if q.get("id") == n); w, h = L["width"], L["height"]
    g = {(i % w, i // w): [e & 1023, e >> 10 & 3] for i, e in enumerate(struct.unpack("<%dH" % (w * h), open(os.path.join(ROOT, L["blockdata_filepath"]), "rb").read()))}
    if day == "market":
        src = open(os.path.join(ROOT, "data/maps/PinestampTown/scripts.pory")).read(); s = src[src.index("EventScript_SetUpMarket {"):]
        for x, y, m, t in re.findall(r"setmetatile\((\d+), (\d+), (0x\w+), (\w+)\)", s[:s.index("return")]):
            g[int(x), int(y)] = [int(m, 16), int(t == "TRUE")]
    return g, w, h


def has(need, level, projects):
    k, v = re.match(r"(\w+)\((\w+)\)", need).groups()
    return level >= int(v) if k == "LEVEL" else v in projects


def build(day, level, projects):
    g, w, h = layout(day); doors = [(6, 16), (21, 10), (11, 12), (29, 10), (11, 25), (37, 25)]
    for x, y, m, solid, need, days in town():
        if has(need, level, projects) and days & DAYS[day]:
            was = g[x, y]
            ok = was[0] in (0x001, FLOWERS, 0x003) or (need == "LEVEL(5)" and y in (7, 8)) or was[0] == m
            if not ok:
                print("   covers", hex(was[0]), "at", (x, y), day, need)
            assert (x, y - 1) not in doors, (x, y)
            g[x, y] = [m, int(solid)]
    return g, w, h


def person(im, name, x, y, f=0):
    p = Image.open(os.path.join(ROOT, "graphics/object_events/pics/people/%s.png" % name)); fr = p.crop((f * 16, 0, f * 16 + 16, 32)); a = Image.new("RGBA", fr.size)
    pal = p.getpalette(); px = fr.load()
    for j in range(32):
        for i in range(16):
            v = px[i, j]
            if v:
                a.putpixel((i, j), tuple(pal[v * 3:v * 3 + 3]) + (255,))
    im.paste(a, (x * 16, y * 16 - 16), a)


def draw(day, level, projects, people=()):
    g, w, h = build(day, level, projects); pair = tsio.Pair("primary/general", "secondary/" + SECS[day]); im = Image.new("RGB", (w * 16, h * 16))
    for (x, y), (m, _) in g.items():
        pair.render_meta(im, m, x * 16, y * 16)
    for n, x, y in sorted(people, key=lambda p: p[2]):
        person(im, n, x, y)
    return im


F_ = lambda s: ImageFont.truetype("/System/Library/Fonts/Helvetica.ttc", s)  # noqa: E731


def sheet(name, title, sub, ims, cols=2, scale=1.5):
    w, h = int(ims[0][1].width * scale), int(ims[0][1].height * scale); rows = (len(ims) + cols - 1) // cols
    o = Image.new("RGB", (cols * (w + 16) + 16, 80 + rows * (h + 40)), (246, 244, 238)); d = ImageDraw.Draw(o)
    d.text((16, 12), title, font=F_(26), fill=(40, 50, 60)); d.text((16, 48), sub, font=F_(15), fill=(100, 110, 120))
    for k, (cap, im) in enumerate(ims):
        x, y = 16 + k % cols * (w + 16), 80 + k // cols * (h + 40); d.text((x, y), cap, font=F_(17), fill=(40, 50, 60)); o.paste(im.convert("RGB").resize((w, h), 0), (x, y + 24))
    o.save(os.path.join(OUT, name)); print(name, o.size)


KID, NIECE = ("school_kid_m", 6, 21), ("pokemon_breeder_f", 13, 8)
TRIPPERS = [("tourist_m", 19, 6), ("tourist_f", 18, 6), ("pokefan_f", 14, 33)]
ALL = ("LAMPS", "GARDEN", "DAY_CARE")


def export():
    rows = sorted(town(), key=lambda t: (t[4], t[1], t[0])); s = ["// Made by dev_scripts/pinestamp_allotments/mock_phase11.py --export, with its pictures: what each level and each project adds to PinestampTown.",
         "// Every metatile is in both of the town's tilesets", "static const struct RanchTownPiece sPieces[] =", "{"]
    for x, y, m, solid, need, days in rows:
        s.append("    {%2d, %2d, 0x%03X, %-5s, %s, %s}," % (x, y, m, "TRUE" if solid else "FALSE", need, {7: "ANY_DAY", 3: "NOT_FESTIVAL", 2: "MARKET_DAY", 1: "OTHER_DAYS"}[days]))
    open(os.path.join(ROOT, "src/data/ranch_town_map.h"), "w").write("\n".join(s) + "\n};\n"); print(len(rows), "pieces")


if __name__ == "__main__":
    if "--export" in sys.argv:
        sys.exit(export())
    LV = {1: "Level 1: as it is", 2: "Level 2: flower beds and benches", 3: "Level 3: vegetable boxes, and a pottery mat on market days", 4: "Level 4: day trippers on market days, flowers at the gate", 5: "Level 5: Harvest Town, with lanterns over the road and a new sign"}
    sheet("phase11_1_levels.png", "Pinestamp, level by level, on a market day", "Every piece is already in the town's tilesets. The player's pitch is left of the green, and Carmine's stall will stand on the right.",
          [(LV[n], draw("market", n, (), TRIPPERS if n >= 4 else ())) for n in (2, 3, 4, 5)])
    sheet("phase11_2_projects.png", "The three projects", "Street lamps are the festival's strings of lanterns, up for good: they already light up after dark. The garden and the day care use Hoenn's planters, fence and sign.",
          [("Nothing paid for", draw("normal", 1, ())), ("All three, on an ordinary day at level 2", draw("normal", 2, ALL, [KID, NIECE]))])
    sheet("phase11_3_harvest_town.png", "Harvest Town, with everything", "The festival has its own copy of the town, and the same pieces are drawn on both.",
          [("Market day", draw("market", 5, ALL, TRIPPERS + [KID, NIECE])), ("The harvest festival", draw("festival", 5, ALL, [KID, NIECE]))])
