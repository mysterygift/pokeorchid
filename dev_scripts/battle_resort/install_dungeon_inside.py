"""Install V2 (look A) of the Battle Dungeon's inside into gTileset_BattlePyramid, from dungeon_inside.py's own drawings.

usage: .venv/bin/python dev_scripts/battle_resort/install_dungeon_inside.py [--write]
Without --write it packs everything and reports, touching nothing.

What it changes:
- gTileset_BattlePyramid (only the Dungeon's 19 maps use it): new tiles in free slots (none of the torch or statue-shadow
  animation's), palettes 9-12 (were empty), new metatiles appended, and the floor pieces repainted in place:
  the rock ridges (0x260-0x274) and the way down (0x28E) keep their ids, which the floor code and the 16 squares use.
  The floor pieces are two layers: the flagstones and their shadows in palette 6, which each floor tier swaps
  (SetPyramidFloorPalette), and the rock or the hole above in a palette of its own.
- The lobby (BattleFrontier_BattlePyramidLobby) and floor 30 (BattleFrontier_BattlePyramidTop) re-laid. Every event cell and scripted
  walk is kept; the lobby's two edge columns and bottom row become wall (all but the way out). Floor 30's walkable cells are all
  elevation 4, so its attendant goes from elevation 6 to 4 (it still blocks the causeway when it steps back).
- Four tile slots for Lavaridge's lava animation; src/tileset_anims.c queues it in TilesetAnim_BattlePyramid.
Run it once, on the tileset as it stands before the install: it asserts the old lobby is still in place.
"""
import json
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [HERE]
import dungeon_inside as di          # noqa: E402  (chdirs to the repo root)
from PIL import Image                # noqa: E402

TS = "data/tilesets/secondary/battle_pyramid/"
LOBBY = "data/layouts/BattleFrontier_BattlePyramidLobby/"
TOP = "data/layouts/BattleFrontier_BattlePyramidTop/"
TOP_MAP = "data/maps/BattleFrontier_BattlePyramidTop/map.json"
ANIM_SLOTS = set(range(135, 143)) | set(range(151, 159))     # statue shadow, torch
NEW_PALS = (9, 10, 11, 12)
LAVA_ANIM = [(205, 49, 0), (148, 49, 0), (246, 24, 24), (246, 148, 0)]    # Lavaridge pal 6, indices 9-12: the frames use them
COVERED = 0x1000


def tile_key(px):
    """px: 64 values; the canonical form over flips, and the flips that get there"""
    rows = [px[i * 8:i * 8 + 8] for i in range(8)]
    forms = {}
    for hf in (0, 1):
        for vf in (0, 1):
            r = rows[::-1] if vf else rows
            r = [row[::-1] for row in r] if hf else r
            forms[(hf, vf)] = tuple(v for row in r for v in row)
    best = min(forms, key=lambda k: forms[k])
    return forms[best], best


def tiles8(img):
    """the four 8x8 quarters of a 16x16 image, as lists of pixels (RGB or None for clear)"""
    out = []
    for ty in (0, 8):
        for tx in (0, 8):
            out.append([img[tx + x, ty + y] for y in range(8) for x in range(8)])
    return out


class Packer:
    def __init__(self):
        self.pyr_pals = {i: [tuple(c) for c in di.PYR.pal(i)] for i in (6, 7, 8)}
        self.jobs = []                     # (colours, pixels, palette or None, transparent)
        self.pals = []                     # new palettes: sets of colours
        self.lava = None

    def want(self, px, pal=None, clear=False):
        cols = {c for c in px if c is not None}
        self.jobs.append((cols, px, pal, clear))
        return len(self.jobs) - 1

    def fit(self):
        """give every tile a palette: one of the Pyramid's own if it fits, else one of the four new ones"""
        self.lava = set(LAVA_ANIM)
        self.pals = [self.lava]
        self.assign = {}
        hot = lambda j: bool(self.jobs[j][0] & set(LAVA_ANIM))          # lava tiles first, then the rest by size
        order = sorted(range(len(self.jobs)), key=lambda j: (not hot(j), -len(self.jobs[j][0])))
        for j in order:
            cols, px, pal, clear = self.jobs[j]
            if pal is not None:
                self.assign[j] = ("old", pal)
                continue
            old = [i for i, p in self.pyr_pals.items() if cols <= set(p[1:])]
            if old and not clear:
                self.assign[j] = ("old", old[0])
                continue
            if cols & set(LAVA_ANIM):
                if len(self.lava | cols) > 15:
                    raise SystemExit("the lava palette overflows")
                self.lava |= cols
                self.assign[j] = ("new", 0)
                continue
            cands = [i for i, p in enumerate(self.pals) if len(p | cols) <= 15]
            if not cands:
                self.pals.append(set(cols))
                self.assign[j] = ("new", len(self.pals) - 1)
            else:
                i = min(cands, key=lambda i: len(self.pals[i] | cols))
                self.pals[i] |= cols
                self.assign[j] = ("new", i)
        if len(self.pals) > len(NEW_PALS):
            raise SystemExit("needs %d new palettes, %d free" % (len(self.pals), len(NEW_PALS)))
        # colour lists: the lava palette keeps the animation's colours at 9-12
        self.lists = []
        for i, p in enumerate(self.pals):
            lst = [(0, 0, 0)] + [None] * 15
            if i == 0:
                for k, c in enumerate(LAVA_ANIM):
                    lst[9 + k] = c
            for c in sorted(p - set(lst), key=lambda c: -sum(c)):
                lst[lst.index(None)] = c
            self.lists.append([c or (0, 0, 0) for c in lst])

    def pal_of(self, j):
        kind, i = self.assign[j]
        return (i, self.pyr_pals[i]) if kind == "old" else (NEW_PALS[i], self.lists[i])

    def indices(self, j):
        slot, lst = self.pal_of(j)
        idx = {}
        for k in range(15, 0, -1):
            idx[lst[k]] = k
        return slot, [0 if c is None else idx[c] for c in self.jobs[j][1]]


def main(write):
    lob, floor_im, start, pieces, deep, shapes = di.sheets("v2")
    exit_img = di.exit_down()
    pk = Packer()
    old_meta = open(TS + "metatiles.bin", "rb").read()
    old_attr = open(TS + "metatile_attributes.bin", "rb").read()
    n_old = len(old_meta) // 16
    meta_of = lambda n: list(struct.unpack_from("<8H", old_meta, (n - 512) * 16))
    attr_of = lambda n: struct.unpack_from("<H", old_attr, (n - 512) * 2)[0]
    assert n_old == 221, "run it once, on the tileset before the install (it has %d metatiles)" % n_old
    lw, lh, lg = di.layout("LAYOUT_BATTLE_FRONTIER_BATTLE_PYRAMID_LOBBY")
    assert lg[4 * 15 + 7] & 1023 == 0x20D, "the old lobby is not in place"

    # ---- what each metatile needs: ("job" quarters for the bottom, top entries or quarter jobs, attribute)
    plans = {}          # key -> (bottom jobs, top: list of entries or jobs, attr)

    def flat(img16, attr=0):
        px = img16.convert("RGB").load()
        return ([pk.want(q) for q in tiles8(px)], None, attr)

    # lobby and floor 30
    cells = {}
    special_attr = {(7, 17): attr_of(0x2C4), (7, 4): attr_of(0x20D)}
    for name, rm in (("lobby", lob), ("top", deep)):
        im = rm.im.convert("RGB")
        for y in range(rm.h):
            for x in range(rm.w):
                box = (x * 16, y * 16, x * 16 + 16, y * 16 + 16)
                if (x, y) in rm.reuse:
                    cells[name, x, y] = ("id", rm.reuse[x, y])
                elif (x, y) in rm.layered:
                    n = rm.layered[x, y]
                    b = flat(rm.bottoms[x, y])[0]
                    cells[name, x, y] = ("plan", (b, meta_of(n)[4:], attr_of(n)))
                elif (x, y) in rm.lava and (x, y) not in rm.dirty:
                    cells[name, x, y] = ("lava", rm.lava[x, y])
                else:
                    a = special_attr.get((x, y), 0) if name == "lobby" else 0
                    cells[name, x, y] = ("plan", flat(im.crop(box), a))
    # the floor pieces: flagstones + shadow below in pal 6, rock above
    flr = di.meta(di.PYR, di.FLOOR).convert("RGB")
    floor_plans = {}
    for n, img in pieces.items():
        rock = di.RIDGE_ROCK[n]
        im = img.convert("RGB")
        bot = im.copy()
        for (x, y) in rock:
            bot.putpixel((x, y), flr.getpixel((x, y)))
        top = Image.new("RGBA", (16, 16), (0, 0, 0, 0))
        for (x, y) in rock:
            top.putpixel((x, y), im.getpixel((x, y)) + (255,))
        bpx, tpx = bot.load(), top.load()
        tq = [[None if tpx[x, y][3] == 0 else tpx[x, y][:3] for (x, y) in [(i % 8 + qx, i // 8 + qy) for i in range(64)]]
              for qy in (0, 8) for qx in (0, 8)]
        floor_plans[n] = ([pk.want(q, pal=6) for q in tiles8(bpx)], [pk.want(q, clear=True) for q in tq], attr_of(n))
    hole = Image.new("RGBA", (16, 16), (0, 0, 0, 0))
    for (x, y) in di.HOLE:
        hole.putpixel((x, y), exit_img.getpixel((x, y))[:3] + (255,))
    hp = hole.load()
    hq = [[None if hp[x, y][3] == 0 else hp[x, y][:3] for (x, y) in [(i % 8 + qx, i // 8 + qy) for i in range(64)]]
          for qy in (0, 8) for qx in (0, 8)]
    floor_plans[0x28E] = (meta_of(0x28D)[:4], [pk.want(q, clear=True) for q in hq], attr_of(0x28E))
    # lava: still (one plain tile), and the animated pair from Lavaridge's own tiles
    lav = di.LAVARIDGE
    lava_tiles = {}
    for n in di.LAVA_IDS:
        t = di.meta(lav, n).convert("RGB").load()
        lava_tiles[n] = [pk.want(q) for q in tiles8(t)]
    pk.fit()

    # ---- tiles into free slots
    tiles_png = Image.open(TS + "tiles.png")
    used = set()
    for e in struct.unpack("<%dH" % (len(old_meta) // 2), old_meta):
        if e & 1023 >= 512:
            used.add((e & 1023) - 512)
    free = [t for t in range(1, 512) if t not in used and t not in ANIM_SLOTS]
    lava_slot = next(t for t in free if all(t + k in free for k in range(4)))
    for k in range(4):
        free.remove(lava_slot + k)
    store = {}                    # canonical indices -> slot
    pixels = {}                   # slot -> 64 indices

    def entry(j):
        pal, idx = pk.indices(j)
        key, (hf, vf) = tile_key(idx)
        if key not in store:
            if not free:
                raise SystemExit("out of tile slots")
            store[key] = free.pop(0)
            pixels[store[key]] = key
        return (512 + store[key]) | hf << 10 | vf << 11 | pal << 12

    # the animated lava: its first frame in the four slots, as Lavaridge's tiles 160-163
    for n in (0x21C,):
        for k, j in enumerate(lava_tiles[n]):
            pal, idx = pk.indices(j)
            pixels[lava_slot + k] = tuple(idx)
    lava_pal = pk.pal_of(lava_tiles[0x2BD][0])[0]
    anim_entries = {0x21C: [lava_slot, lava_slot + 1, lava_slot + 2, lava_slot + 3],
                    0x333: [lava_slot, lava_slot + 1, lava_slot, lava_slot + 1]}

    # ---- metatiles
    metas, attrs = [list(struct.unpack_from("<8H", old_meta, i * 16)) for i in range(n_old)], \
        list(struct.unpack("<%dH" % n_old, old_attr))
    new_ids = {}

    def add_meta(ents, attr):
        k = (tuple(ents), attr)
        if k not in new_ids:
            metas.append(list(ents)); attrs.append(attr)
            new_ids[k] = 512 + len(metas) - 1
        return new_ids[k]

    def realise(plan):
        bottom, top, attr = plan
        b = [entry(j) for j in bottom]
        t = [0, 0, 0, 0] if top is None else top
        return b + list(t), attr

    lava_ids = {}
    for n in di.LAVA_IDS:
        if n in anim_entries:
            ents = [(512 + s) | lava_pal << 12 for s in anim_entries[n]] + [0, 0, 0, 0]
        else:
            ents = [entry(j) for j in lava_tiles[n]] + [0, 0, 0, 0]
        lava_ids[n] = add_meta(ents, 0)
    grid = {}
    for k, (kind, v) in cells.items():
        if kind == "id":
            grid[k] = v
        elif kind == "lava":
            grid[k] = lava_ids[v]
        else:
            ents, attr = realise(v)
            grid[k] = add_meta(ents, attr)
    for n, (bottom, top, attr) in floor_plans.items():
        b = [entry(j) for j in bottom] if n != 0x28E else bottom
        metas[n - 512] = b + [entry(j) for j in top]
        attrs[n - 512] = attr | COVERED
    if len(metas) > 512:
        raise SystemExit("too many metatiles: %d" % len(metas))

    # ---- maps
    def cellv(mid, coll, elev):
        return mid | coll << 10 | elev << 12
    lob_new = []
    for y in range(lh):
        for x in range(lw):
            v = lg[y * lw + x]
            coll, elev = v >> 10 & 3, v >> 12
            if x in (0, 14) and y >= 2 or y == 17 and x != 7:
                coll = 1
            if y == 4 and 1 <= x <= 13 and x not in (6, 8):
                coll, elev = 0, 4
            lob_new.append(cellv(grid["lobby", x, y], coll, elev))
    walk = set()
    for y in range(4, 8):
        for x in range(12, 23):
            walk.add((x, y))
    for y in range(8, 21):
        for x in range(14, 21):
            walk.add((x, y))
    solid = {(x, 7) for x in range(12, 23) if x != 17} | {(x, y) for y in (10, 13, 16, 19) for x in (14, 20)} | {(13, 5), (21, 5)}
    top_new = []
    for y in range(23):
        for x in range(34):
            ok = (x, y) in walk and (x, y) not in solid
            top_new.append(cellv(grid["top", x, y], 0 if ok else 1, 4 if ok else 0))
    fill_id = grid["top", 0, 0]

    report = {"new tiles": len(store), "free slots left": len(free), "lava slot": lava_slot, "palettes": len(pk.pals),
              "metatiles": "%d -> %d" % (n_old, len(metas)), "palette sizes": [len(p) for p in pk.pals]}
    print(report)
    if not write:
        return
    # tiles.png: grow to 512 tiles
    out = Image.new("P", (128, 256), 0)
    out.putpalette(tiles_png.getpalette())
    out.paste(tiles_png, (0, 0))
    opx = out.load()
    for slot, px in pixels.items():
        ox, oy = slot % 16 * 8, slot // 16 * 8
        for i, v in enumerate(px):
            opx[ox + i % 8, oy + i // 8] = v
    out.save(TS + "tiles.png")
    for i, lst in enumerate(pk.lists):
        with open(TS + "palettes/%02d.pal" % NEW_PALS[i], "w", newline="") as f:
            f.write("JASC-PAL\r\n0100\r\n16\r\n" + "".join("%d %d %d\r\n" % c for c in lst))
    open(TS + "metatiles.bin", "wb").write(b"".join(struct.pack("<8H", *m) for m in metas))
    open(TS + "metatile_attributes.bin", "wb").write(struct.pack("<%dH" % len(attrs), *attrs))
    open(LOBBY + "map.bin", "wb").write(struct.pack("<%dH" % len(lob_new), *lob_new))
    open(TOP + "map.bin", "wb").write(struct.pack("<%dH" % len(top_new), *top_new))
    for path in (LOBBY, TOP):
        open(path + "border.bin", "wb").write(struct.pack("<4H", *[fill_id] * 4))
    d = json.load(open(TOP_MAP))
    for o in d["object_events"]:
        if o["local_id"] == "LOCALID_PYRAMID_TOP_ATTENDANT":
            o["elevation"] = 4
    open(TOP_MAP, "w").write(json.dumps(d, indent=2) + "\n")
    json.dump({"lava_slot": lava_slot, "lava_palette": lava_pal, "fill": fill_id}, open(HERE + "/dungeon_inside_kit.json", "w"), indent=1)
    print("written")


if __name__ == "__main__":
    main("--write" in sys.argv)
