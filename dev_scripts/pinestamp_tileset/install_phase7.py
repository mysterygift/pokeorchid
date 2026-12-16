"""Farm phase 7, into both of the town's tilesets (gTileset_Pinestamp and gTileset_PinestampFestival), at the same ids in each:
- the player's stall for their pitch (pitch_stall.py, idea A), four rows of three;
- lanterns that light up after dark. They move from palette 8, which the stalls use too, to slots 8 to 15 of palette 12, which nothing drew
  with. palettes/12.pla says which of those glow.
Nothing that's there already moves, and the owner's edits are kept: it only fills blank tiles and metatiles.

usage: .venv/bin/python -B dev_scripts/pinestamp_tileset/install_phase7.py [--install]   without it, only says what would change. Run once."""
import json, os, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from core import *  # noqa: F401,F403
from eggant import put_tiles
from mockups2 import layers
import pitch_stall as Q, sheet as Z

AT = (0x3d0, 0x3d8, 0x3e0, 0x3e8)                                           # the stall's rows
GRASS = 1
LANTERN = {8: (246, 139, 115), 9: (222, 65, 65), 10: (156, 41, 65), 11: (255, 238, 139), 12: (246, 189, 65), 13: (213, 115, 49), 14: (172, 180, 197), 15: (106, 115, 139)}
GLOW = (0, 8, 9, 11, 12)
KIT = os.path.join(HERE, "kit.json")
FLIP = lambda t: (t, tuple(r[::-1] for r in t), t[::-1], tuple(r[::-1] for r in t[::-1]))


def plan(rel, kit):
    s = tsio.Tileset("secondary/" + rel); g = tsio.Tileset("primary/general"); d = os.path.join(ROOT, "data/tilesets/secondary", rel)
    metas = [list(m) for m in s.metatiles]; atts = list(struct.unpack("<512H", open(d + "/metatile_attributes.bin", "rb").read()))
    tiles = [tuple(map(tuple, t)) for t in g.tiles + s.tiles]
    # ---- lanterns
    ids = {int(c.split("/")[0], 16) for n, r in kit[rel]["prefabs"].items() if n.startswith("Lantern") for q in r for c in q} - {0x001, 0x121}
    pal = lambda n: [tuple(map(int, r.split())) for r in open(d + "/palettes/%02d.pal" % n).read().split("\n")[3:19]]
    p8, p12, moved = pal(8), pal(12), 0
    for k, m in enumerate(metas):
        for e in m:
            assert not (e >> 12 == 12 and any(v > 7 for r in tiles[e & 1023] for v in r)), "palette 12's slots are in use: %#x" % (k + 512)
    new12 = p12[:8] + [LANTERN[i] for i in range(8, 16)]
    assert p8[8:] == new12[8:]
    for i in ids:
        for q, e in enumerate(metas[i - 512]):
            cols = {v for r in tiles[e & 1023] for v in r}
            if e >> 12 == 8 and cols & {8, 9, 10, 11, 12, 13}:
                # 2 and 7 are palette 12's own pale grey and brown: a hair off, in a pixel or two of the pole and the lanterns' caps
                assert all(p8[v] == new12[v] for v in cols - {0, 2, 7}), (hex(i), [v for v in cols if p8[v] != new12[v]])
                metas[i - 512][q] = e & 0xFFF | 12 << 12; moved += 1
    # ---- the stall
    used = {e & 1023 for m in metas for e in m}; free = [n for n in range(513, 512 + 496) if n not in used and not any(map(any, tiles[n]))]
    have = {v: (n, f) for n in range(1023, -1, -1) if any(map(any, tiles[n])) for f, v in enumerate(FLIP(tiles[n]))}; new = {}

    def entry(a, x, y):
        px = [a.px[y + j][x:x + 8] for j in range(8)]; cols = {c for r in px for c in r if c}
        if not cols:
            return 0
        for n in (8, 9, 10, 12, 2, 3):
            if n != 12 and cols <= set(Z.PALS[n]):
                t = tuple(tuple(Z.PALS[n].index(c) + 1 if c else 0 for c in r) for r in px)
                if t in have:
                    return have[t][0] | have[t][1] << 10 | n << 12
        n = next(n for n in (8, 9, 10, 2, 3) if cols <= set(Z.PALS[n])); t = tuple(tuple(Z.PALS[n].index(c) + 1 if c else 0 for c in r) for r in px)
        i = free.pop(0); new[i] = [list(r) for r in t]
        for f, v in enumerate(FLIP(t)):
            have.setdefault(v, (i, f))
        return i | n << 12

    lo, hi = layers(*Q.curtain_stall()); ground = g.metatiles[GRASS]
    for y in range(4):
        for x in range(3):
            m = AT[y] + x; assert not any(metas[m - 512]), hex(m)
            b = [entry(lo, x * 16 + i, y * 16 + j) for j in (0, 8) for i in (0, 8)]; t = [entry(hi, x * 16 + i, y * 16 + j) for j in (0, 8) for i in (0, 8)]
            metas[m - 512] = [v or ground[k] for k, v in enumerate(b)] + t
            atts[m - 512] = 0x1080 if y == 3 else 0
    return new, metas, atts, new12, moved, len(free)


def install(rel, kit):
    new, metas, atts, p12, _, _ = plan(rel, kit); d = os.path.join(ROOT, "data/tilesets/secondary", rel); put_tiles(d, new)
    open(d + "/metatiles.bin", "wb").write(b"".join(struct.pack("<8H", *m) for m in metas))
    open(d + "/metatile_attributes.bin", "wb").write(struct.pack("<512H", *atts))
    f = d + "/palettes/12.pal"; raw = open(f, "rb").read(); nl = b"\r\n" if b"\r\n" in raw else b"\n"; rows = raw.split(nl)
    for k, c in LANTERN.items():
        rows[3 + k] = b"%d %d %d" % c
    open(f, "wb").write(nl.join(rows))
    open(d + "/palettes/12.pla", "w").write("# lanterns\n" + "".join("%d\n" % n for n in GLOW))


if __name__ == "__main__":
    kit = json.load(open(KIT))
    for rel in ("pinestamp", "pinestamp_festival"):
        new, _, _, _, moved, free = plan(rel, kit)
        print(rel, "%d new tiles, %d left free; %d metatile corners move to palette 12" % (len(new), free, moved))
    if "--install" in sys.argv:
        for rel in ("pinestamp", "pinestamp_festival"):
            install(rel, kit)
