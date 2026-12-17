"""Pack the plant rebuilt after the story (look A2), the building work before it, and the membrane hall.

  gTileset_DesalinationSite        DesalinationPlant_Site      two more layouts of the
  gTileset_DesalinationRebuilt     DesalinationPlant_Rebuilt   plant's own map
  gTileset_DesalinationMembranes   DesalinationPlant_MembraneHall, 30 x 20

Route 315 meets the plant on its bottom rows, so those are copied from the map as it's installed, at gTileset_DesalinationPlant's ids and tile slots: run
install.py first if that has changed. The cut-open tube is art_gen3.cutaway() at rebuild.TUBE, on 3 x 2 squares of its own: change it there and run this again.
usage: .venv/bin/python -B dev_scripts/desalination_plant/install_rebuilt.py [--dry] [--look DIR]   (don't run it again after editing the maps in Porymap)"""
import os
import struct
import sys

import pack                                                        # first: it teaches kit.Room to remember its blocks
import coast
import exterior as ex
import front
import install
import install_inside as indoors
import joined
import kit
import rebuild as R
import rebuild_art as ra

SHARED = 36                                                          # from this row down, the map is Route 315's to look at
pal = install.pal
words = lambda p: struct.unpack("<%dH" % (os.path.getsize(p) // 2), open(p, "rb").read())
WHITE = [ra.WHITE, ra.PALE, ra.MIST, ra.HAZE, ra.GREY, ra.SLATE, ra.STEEL, ra.NAVY, ra.SKY, ra.SKY_D, ra.SEA]


def outside(name, m, doors=()):
    old = words(kit.ROOT + "/data/layouts/DesalinationPlant/map.bin")
    road = words(kit.ROOT + "/data/layouts/Route315/map.bin")
    ids = sorted({v & 1023 for v in (*old[SHARED * ex.W:], *road[:9 * coast.W]) if v & 1023 >= 512})
    pk = pack.Pack({6: pal("changu_airport", 6), 12: pal("changu_airport", 12), 7: pal("changu_airport", 7), 8: pal("tosa_port", 10), 9: pal("tosa_port", 12), 10: [(0, 0, 0)] + WHITE})
    pk.keep(kit.pair("desalination_plant"), ids)
    pk.ids = {(e, pk.attr[n]): n for n, e in pk.meta.items()}
    before, low = ex.intact(install.art_game, False), (0, SHARED * 16, ex.W * 16, ex.H * 16)
    assert m.im.crop(low).convert("RGB").tobytes() == before.im.crop(low).convert("RGB").tobytes(), name
    g = pack.pack(pk, m, name, {d: install.MB_NON_ANIMATED_DOOR for d in doors})
    v = install.cells(m, g, doors)
    v[SHARED * ex.W:] = old[SHARED * ex.W:]
    g[SHARED:] = [[c & 1023 for c in old[y * ex.W:(y + 1) * ex.W]] for y in range(SHARED, ex.H)]
    return pk, name, (m, g, v, struct.pack("<4H", *(n | install.SOLID for n in (0x1D4, 0x1D5, 0x1E4, 0x1E5))))


def hall():
    pals, _ = indoors.palettes()
    pk = indoors.packer({6: pals[6], 7: pals[7], 8: pals[8], 9: pals[9], 10: [(0, 0, 0)] + WHITE, 12: pals[12]})
    m = R.membrane_hall(people=False)
    g = indoors.quiet(pk, m, "hall", {(x, 17): indoors.MB_SOUTH for x in (14, 15)})
    v = [g[y][x] | (install.SOLID if m.solid[y][x] else 3 << 12) for y in range(m.h) for x in range(m.w)]
    black = indoors.BLACK
    assert black not in pk.meta and pk.pals[8][15] == (0, 0, 0)
    pk.meta[black], pk.attr[black] = (indoors.own(pk, ((15,) * 8,) * 8) | 8 << 12,) * 4 + (0,) * 4, pack.COVERED
    return pk, "DesalinationPlant_MembraneHall", (m, g, v, struct.pack("<4H", *[black | install.SOLID] * 4))


def main():
    bad, sets = False, {"desalination_site": outside("DesalinationPlant_Site", joined.site_blue(False)),
                        "desalination_rebuilt": outside("DesalinationPlant_Rebuilt", joined.look_blue(people=False), (front.DOOR,)), "desalination_membranes": hall()}
    for sec, (pk, *_) in sets.items():
        print(sec, "tiles", sum(t is not None for t in pk.tiles), "of 496, blocks", len(pk.meta), "of 511, squares that don't fit", len(pk.why), pk.why[:8])
        bad |= bool(pk.why)
    if bad or "--dry" in sys.argv:
        return int(bad)
    for sec, (pk, name, (m, g, v, border)) in sets.items():
        pack.write(pk, kit.ROOT + "/data/tilesets/secondary/" + sec)
        d = kit.ROOT + "/data/layouts/" + name
        os.makedirs(d, exist_ok=True)
        open(d + "/map.bin", "wb").write(struct.pack("<%dH" % len(v), *v))
        open(d + "/border.bin", "wb").write(border)
        im, wrong = pack.same(m, g, sec)
        print(name, "squares that differ from the drawing:", len(wrong), wrong[:20])
        if "--look" in sys.argv:
            im.convert("RGB").save(sys.argv[sys.argv.index("--look") + 1] + "/%s.png" % name)
    return 0


if __name__ == "__main__":
    sys.exit(main())
