"""Pinestamp Town dressed for the harvest festival: a second layout of the same map, which the map's script swaps in on the day.

Run from the repo root: .venv/bin/python -B dev_scripts/pinestamp_tileset/festival_layout.py [--install]

It's made from the town's map.bin as it stands, so anything changed there in Porymap comes too. Only the festival's own pieces are
laid over it: the gate, the bunting, the lanterns and the stalls. Run it again after changing the town. The stalls' owners stand
where they do on any market day, so each has the festival stall that goes with them, and there's no ring toss.
"""
import json
import os
import shutil
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.dirname(os.path.dirname(HERE)); sys.path.insert(0, HERE)
import town_layouts as TL  # noqa: E402

KIT = json.load(open(os.path.join(HERE, "kit.json")))["pinestamp_festival"]["prefabs"]
BACK = (("Harvest vegetables", 19), ("Festival masks", 22), ("Candyfloss", 25), ("Goldeen scooping", 28))
SRC, OUT = (os.path.join(ROOT, "data/layouts", d) for d in ("PinestampTown", "PinestampTown_Festival"))


def cells():
    a, b = TL.town_b("normal", farm=True), TL.town_b("festival", farm=True); w, h = a.w, a.h
    g = list(struct.unpack("<%dH" % (w * h), open(os.path.join(SRC, "map.bin"), "rb").read())); pack = lambda c: c[0] | c[1] << 10 | c[2] << 12  # noqa: E731

    def lay(name, x, y):
        for j, row in enumerate(KIT[name]):
            for i, c in enumerate(row):
                m, col, e = c.split("/"); g[(y + j) * w + x + i] = pack((int(m, 16), int(col), int(e)))
    for y in range(h):
        for x in range(w):
            if a.g[x, y] != b.g[x, y]:
                assert g[y * w + x] == pack(a.g[x, y]), ("the town's been changed here", x, y)
                g[y * w + x] = pack(b.g[x, y])
    for name, x in BACK:
        lay("Stall: " + name, x, 14)
    for x in (18, 31):
        for y in (13, 19):                                                  # the lower string hangs from the upper one's last post
            lay("Lanterns going north, 5 cells", x, y)
    return g, w, h


if __name__ == "__main__":
    g, w, h = cells()
    if "--install" in sys.argv:
        os.makedirs(OUT, exist_ok=True); shutil.copy(os.path.join(SRC, "border.bin"), OUT)
        open(os.path.join(OUT, "map.bin"), "wb").write(struct.pack("<%dH" % len(g), *g)); p = os.path.join(ROOT, "data/layouts/layouts.json"); s = open(p).read()
        if "LAYOUT_PINESTAMP_TOWN_FESTIVAL" not in s:
            assert s.endswith("    }\n  ]\n}\n")
            s = s[:-len("\n  ]\n}\n")] + """,
    {
      "id": "LAYOUT_PINESTAMP_TOWN_FESTIVAL",
      "name": "PinestampTown_Festival_Layout",
      "width": %d,
      "height": %d,
      "primary_tileset": "gTileset_General",
      "secondary_tileset": "gTileset_PinestampFestival",
      "border_filepath": "data/layouts/PinestampTown_Festival/border.bin",
      "blockdata_filepath": "data/layouts/PinestampTown_Festival/map.bin",
      "layout_version": "emerald"
    }
  ]
}
""" % (w, h); json.loads(s); open(p, "w").write(s)
        print("installed", w, "x", h)
    # what it looks like, from the installed tiles
    sys.path.insert(0, os.path.join(ROOT, "dev_scripts/pinestamp_allotments"))
    import world as Wd
    t = Wd.World(w, h, "pinestamp_festival"); t.g = {(x, y): g[y * w + x] & 1023 for y in range(h) for x in range(w)}
    im = t.draw(); im.save(sys.argv[-1] if sys.argv[-1].endswith(".png") else "/dev/null", "PNG"); print("solid cells", sum(v >> 10 & 3 > 0 for v in g))
