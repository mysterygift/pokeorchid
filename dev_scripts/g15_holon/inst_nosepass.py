"""G15 round 6 (owner, 26 Dec): stone Nosepass in the Dragons' Hollow, in place of inst_caves.py's lodestones. V1 picked.

    .venv/bin/python -B dev_scripts/g15_holon/inst_nosepass.py

Run after inst_caves.py (never after Porymap edits to the hollow). Each lodestone's sign becomes a Nosepass statue object
(OBJ_EVENT_GFX_NOSEPASS_STATUE, nose north, as found), and its square goes back to the floor beside it, still solid. Talking to
any of them turns them all round and reverses every band (HolonHollow_Flip in src/holon_places.c). Idempotent.
"""
import json
import os
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(HERE, "mockups"))
import common as C   # noqa: E402
import caves as CV   # noqa: E402

MAP = C.P("data", "maps", "HolonDragonsHollow", "map.json")
BIN = C.P("data", "layouts", "HolonDragonsHollow", "map.bin")
W = 32
SCRIPT = "HolonDragonsHollow_EventScript_Nosepass"


def main():
    d = json.load(open(MAP))
    raw = bytearray(open(BIN, "rb").read())
    cell = lambda x, y: struct.unpack_from("<H", raw, 2 * (x + y * W))[0]
    bands = {k for k in ("HOLON_MAG_N", "HOLON_MAG_S", "HOLON_MAG_E", "HOLON_MAG_W")}
    consts = dict(l.split()[1:3] for l in open(C.P("include", "constants", "holon_places.h")) if l.startswith("#define") and len(l.split()) >= 3)
    band_ids = {int(consts[k], 0) for k in bands}
    for x, y in CV.STONES:
        floor = next(cell(x + dx, y + dy) for dx, dy in ((-1, 0), (1, 0), (0, 1), (0, -1))
                     if not cell(x + dx, y + dy) >> 10 & 3 and cell(x + dx, y + dy) & 0x3FF not in band_ids)
        struct.pack_into("<H", raw, 2 * (x + y * W), (cell(x, y) & 0xFC00) | (floor & 0x3FF))
    open(BIN, "wb").write(raw)
    d["bg_events"] = [b for b in d["bg_events"] if b["script"] != "HolonDragonsHollow_EventScript_Lodestone"]
    d["object_events"] = [o for o in d["object_events"] if o.get("graphics_id") != "OBJ_EVENT_GFX_NOSEPASS_STATUE"]
    d["object_events"] += [C.obj("OBJ_EVENT_GFX_NOSEPASS_STATUE", x, y, SCRIPT, move="MOVEMENT_TYPE_FACE_UP", local="LOCALID_HOLLOW_NOSEPASS_%d" % (i + 1))
                           for i, (x, y) in enumerate(CV.STONES)]
    open(MAP, "w").write(json.dumps(d, indent=2, ensure_ascii=False) + "\n")
    print("statues at", CV.STONES)


if __name__ == "__main__":
    main()
