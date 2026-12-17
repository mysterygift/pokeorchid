"""The warehouse (gTileset_ChanguCargo) with the hidden base's new props, so the two match, and vanilla's navy outline on the machines
only the warehouse has. Crates (vanilla's), floors, walls, belts' numbers and lines are left alone. Every piece keeps its name, size
and collision. Installed: install.py packs new_set()."""
import art_cargo as K
import base_depth as B
import base_depth_mock as M
import sets
from kit import CARGO, Art, Pack
from tower_depth import grounded, outline

C = K.C
STEEL = {C.SM: B.G3, C.SL: B.G1, C.SH: B.W, C.SD: B.G4}  # as the cage was done in the base
NAVY = C.IN
BP = B.palettes()


def clean(p):
    return [NAVY if c == B.NV else c for c in p]


DARK, BROWN = BP[7][11], BP[7][10]                                              # two near browns become one: the floor's shadow needs a slot
PALS = {**CARGO, 8: [STEEL.get(c, c) for c in CARGO[8]], 9: clean(BP[6]), 10: [C.FS if c == DARK else c for c in clean(BP[7])],
        12: clean(BP[11][:6]) + [C.FS, B.L1, B.L2, B.G2, B.G3, B.G4, B.C1, B.C2, B.C3]}    # sacks and blue steel share one
OWN = ("x-ray", "dispatch desk", "scale", "pallet jack", "charger", "bollard", "lockers", "air container")


def redraw(name, old, new):
    n = name.split(" | ")[0]
    if n == "floor hatch, open":                                                 # only the warehouse has it
        return B.recolour(B.floor_hatch(True), {B.NV: NAVY})
    if "base " + n in new and not n.startswith(("mesh", "edge")):                # (the cage and the hall's own wall tops stay)
        a = B.recolour(new["base " + n].copy(), {B.NV: NAVY, DARK: BROWN, **({B.G1: B.L1} if "carrier" in n else {})})
        if (a.w, a.h) == (old.w, old.h):
            return grounded(a, old, C.FS)
    a = B.recolour(old.copy(), STEEL) if n.startswith(OWN + ("belt", "rollers", "racking b", "mesh", "fuse box", "warning lamp")) else old
    return outline(a, C.FS, line=NAVY) if n.startswith(OWN) else a


def new_set():
    p, out, new = Pack(PALS), [], M.pieces()
    for x in sets.cargo()[1]:
        x.art = redraw(x.name, x.art, new)
        p.add(x)
        out.append(x)
    return p, out
