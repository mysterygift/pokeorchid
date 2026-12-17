"""Phase 9: the hatchery the owner picked (mock_phase9.py's "B  A path of its own"), as it was drawn there.

It adds two blocks to gTileset_PinestampRanch, the nest with nothing in it and with one egg, in places that were empty. (The shed, the
sign and the nest with two eggs were already there.) And it lays out PinestampRanch_Hatchery, the ranch with the hatchery built:
src/ranch.c copies only HATCHERY_X0 to HATCHERY_Y1 of it over the paddock's map. Nothing else in data/ is changed.

Once the owner has edited the tileset or a map in Porymap, what's in data/ is the source: don't run --install again.

usage (.venv/bin/python -B dev_scripts/pinestamp_allotments/install_hatchery.py ...; close Porymap first):
  (nothing)        pack it and check it, and write nothing
  --install        the two blocks, the layout and kit.json
  --render FILE    draw the installed map, with each nest"""
import json, os, re, shutil, struct, sys
from mock_phase9 import Image, Installed, RM, ROOT, nest
import install_ranch as I
from world import tsio

D, W, H, NAME = I.D, I.W, I.H, "PinestampRanch_Hatchery"
NEST, TWO = (16, 10), 0x295
PAL = 8


def read(name):
    return list(struct.unpack("<%dH" % (W * H), open(os.path.join(ROOT, "data/layouts", name, "map.bin"), "rb").read()))


def pack():
    """the tileset's three files with the two nests added, and the nests' numbers"""
    im = Image.open(D + "/tiles.png"); assert im.mode == "P"; im = im.copy(); dot = im.load()
    meta = list(struct.unpack("<4096H", open(D + "/metatiles.bin", "rb").read())); attr = list(struct.unpack("<512H", open(D + "/metatile_attributes.bin", "rb").read()))
    pal = [tuple(map(int, l.split())) for l in open(D + "/palettes/%02d.pal" % PAL).read().split("\n")[3:19]]
    used = {e & 1023 for e in meta}
    blank = lambda i: all(dot[i % 16 * 8 + x, i // 16 * 8 + y] == 0 for x in range(8) for y in range(8))
    anim = {*range(432, 462), *range(464, 474), *range(480, 490), *range(496, 512)}
    tiles = [i for i in range(1, 496) if 512 + i not in used and i not in anim and blank(i)]; ids = []
    two = meta[(TWO - 512) * 8:(TWO - 512) * 8 + 8]; px2 = nest(2).px
    for q in range(4):                                                          # the one that's there is drawn the same way
        i = (two[4 + q] & 1023) - 512
        for y in range(8):
            for x in range(8):
                c = px2[q // 2 * 8 + y][q % 2 * 8 + x]; assert dot[i % 16 * 8 + x, i // 16 * 8 + y] == (pal.index(tuple(c)[:3], 1) if c else 0)
    for eggs in (0, 1):
        m = next(i for i in range(0x2b2 - 512, 512) if not any(meta[i * 8:i * 8 + 8]) and not attr[i] and i + 512 not in ids); px = nest(eggs).px; hi = []
        for q in range(4):
            i = tiles.pop(0)
            for y in range(8):
                for x in range(8):
                    c = px[q // 2 * 8 + y][q % 2 * 8 + x]; dot[i % 16 * 8 + x, i // 16 * 8 + y] = pal.index(tuple(c)[:3], 1) if c else 0
            hi.append(512 + i | PAL << 12)
        meta[m * 8:m * 8 + 8] = two[:4] + hi; attr[m] = attr[TWO - 512]; ids.append(m + 512)
    return im, meta, attr, ids, len(tiles)


def lay(ids):
    """the paddock's map, with the mockup's changes"""
    t = RM.Ranch(); was = Installed(t); now = Installed(t, "path"); new = I.blocks(t, now); out = read("PinestampRanch_Paddock")
    changed = [c for c in now.g if now.g[c] != was.g[c]] + [NEST]
    for x, y in changed:
        out[y * W + x] = new[x, y]
    out[NEST[1] * W + NEST[0]] = ids[0] | 1 << 10
    xs, ys = [c[0] for c in changed], [c[1] for c in changed]
    return out, (min(xs), min(ys), max(xs), max(ys))


def check(g, rect, ids):
    src = open(os.path.join(ROOT, "src/data/ranch.h")).read(); cells = {(i % W, i // W): e for i, e in enumerate(g)}
    assert rect[2] < W - 8, "the farm can see that"
    walk = I.reach(cells, (W - 1, 15)); assert {(14, 11), (15, 11), (15, 10)} & walk, "the shed's door"
    assert (NEST[0], NEST[1] + 1) in walk or (NEST[0] - 1, NEST[1]) in walk, "the nest"
    assert {c for c in walk if c[0] in (0, W - 1) or c[1] in (0, H - 1)} == {(W - 1, 15), (W - 1, 16)}
    names = dict(zip(("HATCHERY_X0", "HATCHERY_Y0", "HATCHERY_X1", "HATCHERY_Y1"), rect)); names.update(NEST_X=NEST[0], NEST_Y=NEST[1], NEST_EMPTY=ids[0], NEST_ONE_EGG=ids[1], NEST_TWO_EGGS=TWO)
    for n, v in names.items():
        m = re.search(r"#define %s\s+(\w+)" % n, src); print("  #define %-14s %s" % (n, hex(v) if v > 255 else v), "" if m and int(m[1], 0) == v else "<- not in src/data/ranch.h")


if __name__ == "__main__":
    if "--render" in sys.argv:
        pair = tsio.Pair("primary/general", "secondary/" + I.REL); v = read(NAME); o = Image.new("RGB", (3 * 24 * 16, 18 * 16))
        for k, m in enumerate((next(i for i in (0x2b2,)), 0x2b3, TWO)):
            v[NEST[1] * W + NEST[0]] = m; im = I.picture({(i % W, i // W): e for i, e in enumerate(v)}, pair); o.paste(im.crop((8 * 16, 3 * 16, 32 * 16, 21 * 16)), (k * 24 * 16, 0))
        o.save(sys.argv[-1]); sys.exit()
    im, meta, attr, ids, left = pack(); g, rect = lay(ids); check(g, rect, ids); print("blocks", [hex(i) for i in ids], "and", left, "tiles still free")
    if "--install" in sys.argv:
        im.save(D + "/tiles.png", bits=4)
        open(D + "/metatiles.bin", "wb").write(struct.pack("<4096H", *meta)); open(D + "/metatile_attributes.bin", "wb").write(struct.pack("<512H", *attr))
        d = os.path.join(ROOT, "data/layouts", NAME); os.makedirs(d, exist_ok=True)
        open(d + "/map.bin", "wb").write(struct.pack("<%dH" % (W * H), *g)); shutil.copy(os.path.join(ROOT, "data/layouts/PinestampRanch_Paddock/border.bin"), d)
        path = os.path.join(ROOT, "data/layouts/layouts.json"); text = open(path).read(); have = json.loads(text)
        if "LAYOUT_PINESTAMP_RANCH_HATCHERY" not in {x.get("id") for x in have["layouts"]}:
            new = dict(next(x for x in have["layouts"] if x.get("id") == "LAYOUT_PINESTAMP_RANCH_PADDOCK")); new.update(id="LAYOUT_PINESTAMP_RANCH_HATCHERY", name=NAME + "_Layout")
            for k in ("border_filepath", "blockdata_filepath"):
                new[k] = new[k].replace("PinestampRanch_Paddock", NAME)
            have["layouts"].append(new); open(path, "w").write(json.dumps(have, indent=2, ensure_ascii=False) + ("\n" if text.endswith("\n") else ""))
        path = os.path.join(ROOT, "dev_scripts/pinestamp_tileset/kit.json"); text = open(path).read(); kit = json.loads(text)
        for n, i in zip(("Nest, empty", "Nest, one egg"), ids):
            kit[I.REL]["prefabs"][n] = [["%03x/1/0" % i]]
        open(path, "w").write(json.dumps(kit, indent=1) + ("\n" if text.endswith("\n") else "")); print("written")
