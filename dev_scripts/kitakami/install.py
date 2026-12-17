"""Carmine and the mochi stall (K2 of docs/orchid/kitakami_mochi.md), into the game:
- her walking sprite (carmine.py, look B, from misusin's base) and its palette;
- the stall (stall.py, idea A) into gTileset_Pinestamp and gTileset_PinestampFestival, at the same ids in each.
Nothing that's there already moves, and the owner's edits are kept: it only fills blank tiles and metatiles. The festival's tileset is
short of tiles, so the pieces in UNUSED, which nothing places, make way. Their drawings stay in dev_scripts/pinestamp_tileset.

usage: .venv/bin/python -B dev_scripts/kitakami/install.py [--install]   without it, only says what would change. Run once."""
import json, os, struct, sys
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path[:0] = [HERE, os.path.join(HERE, "..", "pinestamp_tileset")]
from core import *  # noqa: F401,F403
from eggant import put_tiles
from mockups2 import layers
import carmine as C, sheet as Z, stall as M

KIT = os.path.join(ROOT, "dev_scripts/pinestamp_tileset/kit.json")
NAME, AT, GRASS = "Stall: Mochi", (0x3d3, 0x3db, 0x3e3, 0x3eb), 1           # the stall's rows
UNUSED = {"pinestamp": [], "pinestamp_festival": ["Giant pumpkin", "Stall: Ring toss and prizes, sand", "Stall: Ring toss and prizes"]}
FLIP = lambda t: (t, tuple(r[::-1] for r in t), t[::-1], tuple(r[::-1] for r in t[::-1]))  # noqa: E731
ids = lambda piece: {int(c.split("/")[0], 16) for r in piece for c in r}  # noqa: E731


def placed(rel):
    """every metatile a map with this tileset has on it"""
    label = "gTileset_" + "".join(w.capitalize() for w in rel.split("_")); out = set()
    for l in json.load(open(os.path.join(ROOT, "data/layouts/layouts.json")))["layouts"]:
        if l.get("secondary_tileset") == label:
            for f in ("blockdata_filepath", "border_filepath"):
                b = open(os.path.join(ROOT, l[f]), "rb").read(); out |= {v & 1023 for v in struct.unpack("<%dH" % (len(b) // 2), b)}
    assert out, label
    return out


def plan(rel, kit, drop):
    """-> new tiles (cleared ones are blank), metatiles, attributes, tiles left"""
    s = tsio.Tileset("secondary/" + rel); g = tsio.Tileset("primary/general"); d = os.path.join(ROOT, "data/tilesets/secondary", rel); pieces = kit[rel]["prefabs"]
    metas = [list(m) for m in s.metatiles]; atts = list(struct.unpack("<512H", open(d + "/metatile_attributes.bin", "rb").read()))
    tiles = [tuple(map(tuple, t)) for t in g.tiles + s.tiles]; use = lambda: {e & 1023 for m in metas for e in m}; new = {}  # noqa: E731
    before = use(); gone = set().union(*[ids(pieces[n]) for n in drop]) - set().union(*[ids(p) for n, p in pieces.items() if n not in drop]) if drop else set()
    assert not gone & placed(rel), gone & placed(rel)
    for m in gone:
        if m >= 512:
            metas[m - 512] = [0] * 8; atts[m - 512] = 0
    for n in before - use():
        if 512 < n < 1008:
            new[n] = [[0] * 8 for _ in range(8)]; tiles[n] = tuple(map(tuple, new[n]))
    used = use(); free = [n for n in range(513, 512 + 496) if n not in used and not any(map(any, tiles[n]))]; room = len(free)
    have = {v: (n, f) for n in range(1023, -1, -1) if any(map(any, tiles[n])) for f, v in enumerate(FLIP(tiles[n]))}

    def entry(a, x, y):
        px = [a.px[y + j][x:x + 8] for j in range(8)]; cols = {c for r in px for c in r if c}
        if not cols:
            return 0
        slots = lambda n: tuple(tuple(Z.PALS[n].index(c) + 1 if c else 0 for c in r) for r in px)  # noqa: E731
        fit = [n for n in (8, 9, 10, 2, 3) if cols <= set(Z.PALS[n])]
        for n in fit:
            if slots(n) in have:
                return have[slots(n)][0] | have[slots(n)][1] << 10 | n << 12
        assert free, (rel, "is out of tiles")
        t = slots(fit[0]); i = free.pop(0); new[i] = [list(r) for r in t]
        for f, v in enumerate(FLIP(t)):
            have.setdefault(v, (i, f))
        return i | fit[0] << 12

    lo, hi = layers(*M.planks()); ground = g.metatiles[GRASS]
    for y in range(4):
        for x in range(3):
            m = AT[y] + x; assert not any(metas[m - 512]), hex(m)
            b, t = ([entry(a, x * 16 + i, y * 16 + j) for j in (0, 8) for i in (0, 8)] for a in (lo, hi))
            metas[m - 512] = [v or ground[k] for k, v in enumerate(b)] + t; atts[m - 512] = 0x1080 if y == 3 else 0
    return new, metas, atts, room, len(free)


def least(rel, kit):
    """as few of the pieces nothing uses as will do"""
    for n in range(len(UNUSED[rel]) + 1):
        try:
            return UNUSED[rel][:n], plan(rel, kit, UNUSED[rel][:n])
        except AssertionError as e:
            if "out of tiles" not in str(e):
                raise
    raise SystemExit(rel + ": no room")


def prefabs(kit, sets):
    """the same in Porymap's list"""
    path = os.path.join(ROOT, "prefabs.json"); data = json.load(open(path))
    for label, rel in sets.items():
        data = [p for p in data if p["secondary_tileset"] != label or p["name"] not in ["Pinestamp: " + n for n in UNUSED[rel]]]
        at = 1 + max(i for i, p in enumerate(data) if p["secondary_tileset"] == label); rows = kit[rel]["prefabs"][NAME]
        data.insert(at, {"name": "Pinestamp: " + NAME, "width": 3, "height": 4, "primary_tileset": "gTileset_General", "secondary_tileset": label,
                         "metatiles": [dict(zip(("x", "y", "metatile_id", "collision", "elevation"), (x, y, int(c.split("/")[0], 16), int(c.split("/")[1]), int(c.split("/")[2]))))
                                       for y, r in enumerate(rows) for x, c in enumerate(r)]})
    json.dump(data, open(path, "w"), indent=2)


def sprite():
    im = C.strip(C.look_b()); out = os.path.join(ROOT, "graphics/object_events"); pal = [(115, 197, 164)] + list(C.PAL.values())
    assert im.size == (144, 32) and len(pal) == 16
    im.save(out + "/pics/people/carmine.png", bits=4)
    open(out + "/palettes/carmine.pal", "w", newline="").write("\r\n".join(["JASC-PAL", "0100", "16"] + ["%d %d %d" % c for c in pal]) + "\r\n")


if __name__ == "__main__":
    kit = json.load(open(KIT)); done = {}
    for rel in UNUSED:
        drop, p = done[rel] = least(rel, kit); print(rel, "%d tiles free, %d after. Makes way: %s" % (p[3], p[4], ", ".join(drop) or "nothing"))
    if "--install" in sys.argv:
        sprite()
        for rel, (drop, (new, metas, atts, _, _)) in done.items():
            d = os.path.join(ROOT, "data/tilesets/secondary", rel); put_tiles(d, new)
            open(d + "/metatiles.bin", "wb").write(b"".join(struct.pack("<8H", *m) for m in metas))
            open(d + "/metatile_attributes.bin", "wb").write(struct.pack("<512H", *atts))
            for n in drop:
                del kit[rel]["prefabs"][n]
            like = kit[rel]["prefabs"]["Stall: Satay grill"]                # collision and elevation are the same for every stall
            kit[rel]["prefabs"][NAME] = [["0x%03x/%s" % (AT[y] + x, like[y][x].split("/", 1)[1]) for x in range(3)] for y in range(4)]
        json.dump(kit, open(KIT, "w"), indent=1); prefabs(kit, {"gTileset_Pinestamp": "pinestamp", "gTileset_PinestampFestival": "pinestamp_festival"}); print("installed")
