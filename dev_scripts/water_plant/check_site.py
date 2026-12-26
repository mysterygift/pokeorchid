"""At every stage of the water plant, with everybody in place: the ways through Kantu Falls and the Reserve are open, and each person and sign of that stage
can be spoken to. usage, from the repo root: .venv/bin/python -B dev_scripts/water_plant/check_site.py"""
import json
import struct
import sys

import install_people as I
import install_site as S

LOOKS = {"KantuFalls": {0: None, 1: None, **S.FALLS}, "NorthTosaReserve": {0: None, 1: None, **S.RESERVE, 6: "Wells"}}
WAYS = {"KantuFalls": ((37, 56), {"stairs": (53, 39), "Route 304": (64, 41), "pool": (49, 42), "south of the site": (52, 60), "the sage": (50, 39)}),
        "NorthTosaReserve": ((20, 8), {"way south": (20, 99), "north pond": (28, 12), "middle pond": (24, 29), "south pond": (27, 55)})}
SIGNS = {"SiteSign": (6,), "MapBoard": (7,), "Door": (4, 5, 6, 7), "Peg": (2,), "Hole": (3, 7), "Shed": (4, 5, 6), "Pump": (4, 5, 6)}
bad = 0
for m, looks in LOOKS.items():
    w, h, base = S.stored(m)
    start, ways = WAYS[m]
    for n, k in sorted(looks.items()):
        v = list(struct.unpack("<%dH" % (w * h), open("data/layouts/%s_%s/map.bin" % (m, k), "rb").read())) if k else list(base)
        obj = [o for o in json.load(open("data/maps/%s/map.json" % m))["object_events"] if o["flag"] in ("0", I.FLAG % n)]
        on = [(o["x"], o["y"]) for o in obj if v[o["y"] * w + o["x"]] & 0xC00 and not o["graphics_id"].startswith("OBJ_EVENT_GFX_SPECIES") and o["flag"] != "0"]
        for o in obj:
            v[o["y"] * w + o["x"]] |= 1 << 10
        got = S.walk(v, w, h, start)
        near = lambda x, y: any(q in got for q in ((x + 1, y), (x - 1, y), (x, y + 1), (x, y - 1)))
        shut = [a for a, q in ways.items() if q not in got]
        alone = [(o["x"], o["y"], o["script"]) for o in obj if o["flag"] != "0" and o["script"] != "NULL" and not near(o["x"], o["y"])]
        signs = [(x, y, s) for x, y, s in I.SIGNS[m] if n in SIGNS[s] and not near(x, y)]
        open_signs = [(x, y, s) for x, y, s in I.SIGNS[m] if n in SIGNS[s] and (x, y) in got and s != "Hole"]
        print(m, n, "shut off:", shut, "standing in something:", on, "can't be reached:", alone, signs, "signs you could walk on:", open_signs, "people", len(obj))
        bad += len(shut) + len(on) + len(alone)
sys.exit(1 if bad else 0)
