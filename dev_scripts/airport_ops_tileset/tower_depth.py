"""Second look for the Changu control tower (gTileset_ChanguTower), to match base_depth.py. The Changu Gym is built from the same
pieces, so it takes the same art. Every piece keeps its name, size, floor and collision: new_set() hands back the installed list
with only the drawings changed.
 - the screens' palette goes over to vanilla's colours one to one, and every free-standing prop gets vanilla's navy outline
 - desks, racks and chairs are the hidden base's new ones (the racks keep their first faces on vanilla's box); the chairs are the vanilla lab's, in this tower's red
 - the walls keep their dark tops (the owner's pick over vanilla's white), and the floors and views are as they were
 - doorways line up with the wall beside them. In the entrance hall the floor under both doors takes the wall's shade: SHADE_FIX
Installed: install.py packs new_set()."""
import art_tower as T
import base_depth as B
import sets
from kit import Art, C, Pack, TOWER
import tsio

LAB = tsio.Pair("primary/building", "secondary/lab")
NV = C.NK                                                                       # one step off vanilla's navy; the same once on the GBA
TO = {C.AD: B.S1, C.A: B.G3, C.AG: B.G2, C.AL: B.L2, C.AH: B.L1, C.SC: B.DK, C.GD: (57, 131, 82), C.GR: (74, 180, 98),
      C.AB: B.YE, C.RE: B.OR, C.CY: B.C1, C.BB: B.C2, C.WHITE: C.WHITE}          # palette 10, colour for colour
FROM_BASE = {B.NV: NV, B.W: C.WHITE, B.G1: B.L1, B.G4: B.G3, B.C3: B.C2}
SHADE_FIX = {"ChanguAirport_Tower_Layout": [(11, 22), (18, 22)]}                  # "lino" to "lino, shade" in the map
PALS = {**TOWER, 7: TOWER[7] + [NV], 10: [TO.get(c, c) for c in TOWER[10]], 6: [C.WHITE if c == B.W else NV if c == B.NV else c for c in B.palettes()[6]]}


def grounded(a, old, shadow):
    """the installed piece's floor shadow, wherever the new drawing leaves it showing"""
    for y in range(a.h):
        for x in range(a.w):
            if a.px[y][x] is None and old.px[y][x] == shadow:
                a.px[y][x] = shadow
    return a


def outline(a, shadow=C.PS, open_sides=False, thin=3, top=0, line=NV):
    """vanilla's line: the outermost pixel of the thing itself turns navy. Parts up to `thin` px wide are left alone,
    and so is everything above row `top` (leaves, the model plane).
    open_sides: the piece runs on into the next cell, so its left and right edges stay open"""
    body = {(x, y) for y in range(a.h) for x in range(a.w) if a.px[y][x] not in (None, shadow)}

    def run(x, y, i, j):
        n = 0
        while (x + i * n, y + j * n) in body and n <= thin:
            n += 1
        return n
    hit = []
    for x, y in body:
        if y < top:
            continue
        for i, j in ((-1, 0), (1, 0), (0, -1), (0, 1)):
            if (x + i, y + j) in body or (open_sides and i and not 0 <= x + i < a.w):
                continue
            if run(x, y, -i, -j) > thin:
                hit.append((x, y))
                break
    for x, y in hit:
        a.px[y][x] = line
    return a


def swap(a, m):
    return B.recolour(a, m)


def chair(way):
    """the vanilla lab's swivel chair in the tower's red; from behind, its backrest hides the seat"""
    red = {(65, 65, 82): NV, (82, 180, 65): C.VD, (139, 230, 115): C.V}
    if way != "up":
        a = swap(B.lift(LAB, [[{"down": 569, "left": 577, "right": 585}[way]]]), red)
        for x in range(16):                                                      # a lit edge where the pad turns to the light
            for y in range(16):
                if a.px[y][x] == C.V and (y == 0 or a.px[y - 1][x] == NV):
                    a.px[y][x] = C.VL
        return a
    a = Art()
    a.rect(4, 0, 11, 10, NV).rect(3, 1, 12, 9, NV).rect(4, 1, 11, 9, C.V).rect(4, 1, 11, 1, C.VL).rect(4, 2, 4, 8, C.VL)
    a.rect(4, 8, 11, 9, C.VD).rect(5, 4, 10, 4, C.VD)
    a.rect(2, 11, 13, 12, NV).rect(7, 12, 8, 13, NV).rect(4, 13, 11, 14, NV)
    return a.rect(3, 15, 5, 15, NV).rect(10, 15, 12, 15, NV)


def console_back(part):
    a = swap(T.console_back(part), TO)
    if part == "m":                                                             # the monitor's back, outlined where it stands clear
        a.rect(1, 0, 14, 12, NV).rect(2, 1, 13, 4, C.WHITE).rect(2, 5, 13, 11, B.L2).rect(4, 7, 11, 7, B.S1).rect(4, 9, 11, 9, B.S1)
    return a


def strips():
    a = B.console("list")
    a.rect(1, 1, 14, 19, NV).rect(2, 2, 13, 3, C.WHITE).rect(2, 4, 13, 18, B.L2)
    for j, c in enumerate((B.C1, B.YE, B.C1, B.OR, B.YE)):
        a.rect(3, 4 + j * 3, 12, 5 + j * 3, C.WHITE).rect(3, 4 + j * 3, 4, 5 + j * 3, c).rect(6, 5 + j * 3, 10, 5 + j * 3, B.G2)
    return a


def doorway(n, a):
    """line a doorway up with the wall beside it: the wall's base line runs on under the lift's frame, and the stair arch is
    outlined in the wall's navy instead of the museum's blue-green"""
    if "lift" in n:
        return a.rect(11, a.h - 1, 36, a.h - 1, NV)
    return outline(a)


def redraw(name, old):
    """the new drawing of one installed piece (its art as it is now in `old`)"""
    n = name.split(" | ")[0]
    lino = any(C.NM == c for c in old.px[-3]) and C.PS not in [c for r in old.px for c in r]
    dark = C.NM if lino else C.PS
    a = old.copy()
    if n.startswith("console back"):
        return console_back(n[-1])
    if n == "console strips":
        return swap(strips(), FROM_BASE)
    if n.startswith("console "):
        return swap(B.console(n.split()[1]), FROM_BASE)
    if n.startswith("chair "):
        return grounded(chair(n.split()[1]), old, dark)
    if n in ("rack a", "rack b"):                                                # stood 5 px lower, on the installed ones' feet
        v = swap(B.rack(n[-1]), {**FROM_BASE, B.GN: TO[C.GR]})
        low = Art(16, 32)
        for y in range(24):
            low.px[y + 5] = v.px[y][:]
        return low.rect(0, 29, 15, 30, dark)                                     # one strip of shade under a row of them
    if n in ("wall screen", "strip board", "clocks", "badge", "bin"):
        return swap(a, TO)
    if n in ("radar table", "weather post", "water cooler", "binoculars", "filing cabinet"):
        return outline(swap(a, TO), dark, thin=2 if n == "binoculars" else 3)
    if n in ("sofa", "front desk", "bookshelf", "coffee bar", "model plane", "plant"):
        return outline(a, dark, top={"plant": 20, "model plane": 17}.get(n, 0))
    if "stairs" in n or n in ("lift, shut", "lift, open", "cab lift, shut"):
        return doorway(n, a)
    return a


def new_set():
    """(pack, pieces) like sets.tower(), with the new drawings"""
    p = Pack(PALS)
    out = []
    for x in sets.tower()[1]:
        x.art = redraw(x.name, x.art)
        p.add(x)
        out.append(x)
    return p, out
