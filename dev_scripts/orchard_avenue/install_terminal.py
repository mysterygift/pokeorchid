"""Put the Orchard Avenue building (terminal.py: terminal() in "Avenue teal") into gTileset_ChanguAirport.

It takes the place of the Cold Storage warehouse: the warehouse's 24 metatile ids and the tiles nothing else used, plus a
few ids that were blank. The building's ids are in terminal_kit.json. dev_scripts/airport_tileset/build.py calls patch()
after it writes the tileset, so both ways give the same files.

usage: .venv/bin/python dev_scripts/orchard_avenue/install_terminal.py [--map X Y]
  patches data/tilesets/secondary/changu_airport and writes graphics/door_anims/changu_terminal.png
  --map X Y   also puts the building on the airport map with its top left corner at X, Y. Close Porymap first.
"""
import json, os, struct, sys
from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import terminal as T    # noqa: E402

TILESET = os.path.join(T.ROOT, "data/tilesets/secondary/changu_airport")
WAY, PAL = "Avenue teal", 8
OLD = [i for i in range(0x396, 0x3AF) if i != 0x3A8]             # the warehouse. 0x3A8, a wall gauge, was never part of it
BLANK = [0x395, 0x3BD, 0x387, 0x38F, 0x36F, 0x369, 0x367, 0x35F]  # used in this order if needed
DOOR_TOP, DOOR = 0x3A9, 0x3AA                                     # src/field_door.c knows the door by its id
DOOR_ATTR, SOLID_ATTR = 0x1069, 0x1000                            # animated door; both layers under sprites
GRASS = 0x001
RESERVED = range(1010, 1024)                                      # windsock and opening doors


def flips(t):
    h = lambda q: tuple(r[::-1] for r in q)                                                  # noqa: E731
    return ((0, t), (1 << 10, h(t)), (1 << 11, t[::-1]), (3 << 10, h(t)[::-1]))


def patch(folder=TILESET):
    """returns the building as rows of metatile ids"""
    meta = [list(struct.unpack_from("<8H", open(os.path.join(folder, "metatiles.bin"), "rb").read(), i * 16)) for i in range(512)]
    attr = list(struct.unpack("<512H", open(os.path.join(folder, "metatile_attributes.bin"), "rb").read()))
    kit = os.path.join(HERE, "terminal_kit.json")
    ours = OLD + BLANK
    blank = [i for i in BLANK if not any(meta[i - 512])]
    if len(blank) != len(BLANK):                                  # patched already? then they must be the building's
        mine = {i for r in json.load(open(kit)) for i in r} if os.path.exists(kit) else set()
        assert set(BLANK) - set(blank) <= mine, "ids taken by something else: %s" % (set(BLANK) - set(blank) - mine)
    others = {e & 0x3FF for i, m in enumerate(meta) if i + 512 not in ours for e in m}
    free = sorted({e & 0x3FF for i in ours for e in meta[i - 512] if e & 0x3FF >= 512 and e & 0x3FF not in RESERVED} - others)
    pal = T.tsio.load_pal(os.path.join(folder, "palettes/%02d.pal" % PAL))
    index = {c: i for i, c in reversed(list(enumerate(pal))) if i}
    px = T.coloured(T.terminal(), WAY)
    sheet, slots = Image.open(os.path.join(folder, "tiles.png")), {}
    grass = T.AIR.meta(GRASS)[:4]

    def entry(x, y):
        """(tilemap entry, has gaps) for the 8x8 at x, y; None if empty"""
        t = tuple(tuple(index[c] if c else 0 for c in px[y + j][x:x + 8]) for j in range(8))
        if not any(map(any, t)):
            return None, True
        for flag, f in flips(t):
            if f in slots:
                return slots[f] | flag | PAL << 12, any(0 in r for r in t)
        n = slots[t] = free[len(slots)]
        for j in range(8):
            for i in range(8):
                sheet.putpixel(((n - 512) % 16 * 8 + i, (n - 512) // 16 * 8 + j), t[j][i])
        return n | PAL << 12, any(0 in r for r in t)

    w, h = len(px[0]) // 16, len(px) // 16
    cells = {}
    for cy in range(h):
        for cx in range(w):
            bottom, top = [0] * 4, [0] * 4
            for q in range(4):
                e, gaps = entry(cx * 16 + q % 2 * 8, cy * 16 + q // 2 * 8)
                if gaps:                                          # the bevelled corners: grass shows behind
                    bottom[q], top[q] = grass[q], e or 0
                else:
                    bottom[q] = e
            cells[cx, cy] = tuple(bottom + top)
    door = (w // 2, h - 1)
    ids = {cells[door]: DOOR, cells[door[0], door[1] - 1]: DOOR_TOP}
    pool = [i for i in ours if i not in (DOOR, DOOR_TOP)]
    for cy in range(h):
        for cx in range(w):
            if cells[cx, cy] not in ids:
                ids[cells[cx, cy]] = pool.pop(0)
    for i in ours:
        meta[i - 512], attr[i - 512] = [0] * 8, 0
    for m, i in ids.items():
        meta[i - 512], attr[i - 512] = list(m), DOOR_ATTR if i == DOOR else SOLID_ATTR
    sheet.save(os.path.join(folder, "tiles.png"), bits=4)
    open(os.path.join(folder, "metatiles.bin"), "wb").write(struct.pack("<4096H", *(e for m in meta for e in m)))
    open(os.path.join(folder, "metatile_attributes.bin"), "wb").write(struct.pack("<512H", *attr))
    rows = [[ids[cells[cx, cy]] for cx in range(w)] for cy in range(h)]
    json.dump(rows, open(kit, "w"))
    print("terminal: %d tiles of %d freed, %d metatiles" % (len(slots), len(free), len(ids)))
    return rows


def door_frames():
    """the doors sliding open under the canopy, three 16x32 frames, in the building's palette"""
    pal = T.AIR.s.pals[PAL]
    index = {c: i for i, c in reversed(list(enumerate(pal))) if i}
    im = Image.new("P", (16, 96))
    im.putpalette([v for c in pal for v in c])
    for f, shift in enumerate((2, 5, 7)):
        px = T.coloured(T.terminal(shift), WAY)
        for y in range(32):
            for x in range(16):
                im.putpixel((x, f * 32 + y), index[px[48 + y][64 + x]])
    im.save(os.path.join(T.ROOT, "graphics/door_anims/changu_terminal.png"), bits=4)


def place(rows, x0, y0):
    lay = next(l for l in json.load(open(os.path.join(T.ROOT, "data/layouts/layouts.json")))["layouts"]
               if l.get("id") == "LAYOUT_CHANGU_AIRPORT")
    path = os.path.join(T.ROOT, lay["blockdata_filepath"])
    d = list(struct.unpack("<%dH" % (lay["width"] * lay["height"]), open(path, "rb").read()))
    for y, row in enumerate(rows):
        for x, i in enumerate(row):
            at = (y0 + y) * lay["width"] + x0 + x
            assert d[at] & 0x3FF == GRASS or d[at] & 0x3FF in OLD + BLANK, "something else stands at %d, %d" % (x0 + x, y0 + y)
            d[at] = i | (0x3000 if i == DOOR else 0x0400)
    open(path, "wb").write(struct.pack("<%dH" % len(d), *d))
    print("placed at %d, %d; the door is at %d, %d" % (x0, y0, x0 + len(rows[0]) // 2, y0 + len(rows) - 1))


if __name__ == "__main__":
    kit = patch()
    door_frames()
    if "--map" in sys.argv:
        k = sys.argv.index("--map")
        place(kit, int(sys.argv[k + 1]), int(sys.argv[k + 2]))
