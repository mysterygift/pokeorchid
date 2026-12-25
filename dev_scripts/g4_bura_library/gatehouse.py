"""G4: a gatehouse between East Tosa Reserve and Bura City, so nothing of Bura is ever drawn from the Reserve (mockup).
Writes mockups/10_gatehouse.png and prints every cell, warp and connection that would change.

The owner, 25 Dec 2026: "add a gatehouse north of Bura that connects to east tosa reserve so that the player can't see the
garbled library tiles when they approach Bura from the reserve".

  * The building is the route gatehouse (station_gatehouse/kit.json, checkpoint_ns, 9 x 7) as it already is in
    gTileset_TosaReserve, at the same ids and with the same art as Tosa Port's (checked: 32 of 32 blocks), as the Telok
    Town gatehouse stands in South Tosa Reserve. It goes in the Reserve's south-east corner, at x 28-36, y 73-79,
    its back (the rear door, a south-arrow warp) to the Reserve's path and its front to Bura. No new tiles or blocks
    in the Reserve. The pond at x 38-41 keeps it west of the old path, so the path is re-laid to the rear door.
  * Bura's north road ends at its top row between two trees, on two north-arrow warp cells: two new blocks in
    gTileset_BuraCity, copies of the cobble 0x210 / 0x212 with that behaviour (no new tiles).
  * The two maps no longer join: each one's connection to the other goes, so neither draws the other. Both maps'
    borders are General's forest, so each side sees trees past its edge.
  * The inside is the placeholder map BuraCity_EastTosaReserve_Gateway that's already there (LAYOUT_GATEWAY_NORTH_SOUTH,
    its attendant and her one greeting), its two warps pointed at the new ones.

    .venv/bin/python -B dev_scripts/g4_bura_library/gatehouse.py
"""
import json
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "..", "g3_city_hall"))
from common import *  # noqa

OUT = os.path.join(HERE, "mockups")
KIT = json.load(open(os.path.join(HERE, "..", "station_gatehouse", "kit.json")))["tosa"]["checkpoint_ns"]
BX, BY = 28, 73                      # the building's top-left cell in the Reserve
REAR = (BX + KIT["warps"]["rear"][0][0], BY + KIT["warps"]["rear"][0][1])          # (32, 73)
BURA_WARPS = [(20, 0), (21, 0)]
ARROW = {0x210: "north arrow (left)", 0x212: "north arrow (right)"}
GRASS, SHRUB = 0x3001, 0x300D


def reserve_plan():
    L = Layout("EastTosaReserve")
    g = [row[:] for row in L.cells]
    ch = {}

    def put(x, y, v, why):
        if g[y][x] != v:
            ch[(x, y)] = (g[y][x], v, why)
            g[y][x] = v
    for y in (73, 74, 75, 77, 78, 79):                    # the trees the building stands on, x 28-33
        for x in range(28, 34):
            put(x, y, GRASS, "tree under the gatehouse")
    for y in range(72, 80):                                # the old path down to Bura, x 36-37
        put(36, y, GRASS, "old path to Bura")
        put(37, y, GRASS, "old path to Bura")
    put(36, 71, g[71][35], "path edge: no turn south here now")
    put(37, 71, g[71][35], "path edge: no turn south here now")
    put(31, 71, g[70][36] & ~0x3FF | 0x121, "path: the turn south to the gatehouse")
    put(32, 71, g[70][36] & ~0x3FF | 0x121, "path: the turn south to the gatehouse")
    put(31, 72, g[72][36] & ~0x3FF | 0x120, "path to the rear door")
    put(32, 72, g[72][37] & ~0x3FF | 0x122, "path to the rear door")
    for x, y, v in ((38, 77, 0x1CE), (39, 77, 0x1CF), (38, 78, 0x5D4), (39, 78, 0x5D5), (38, 79, 0x5E4), (39, 79, 0x5E5)):
        put(x, y, g[y][x] & 0xF000 | v if v < 0x400 else v, "tree closing the old gap")
    for j, row in enumerate(KIT["rows"]):
        for i, v in enumerate(row):
            if v is not None:
                put(BX + i, BY + j, v, "gatehouse")
    return L, g, ch


def bura_plan():
    L = Layout("BuraCity")
    g = [row[:] for row in L.cells]
    ch = {}

    def put(x, y, v, why):
        if g[y][x] != v:
            ch[(x, y)] = (g[y][x], v, why)
            g[y][x] = v
    for x0 in (18, 22):                                    # a tree each side of the road's end
        put(x0, 0, 0x5D4, "tree beside the road's end"), put(x0 + 1, 0, 0x5D5, "tree beside the road's end")
        put(x0, 1, 0x5DC, "tree beside the road's end"), put(x0 + 1, 1, 0x5DD, "tree beside the road's end")
    for x, y in BURA_WARPS:
        ch[(x, y)] = (g[y][x], g[y][x], "same art, new block: " + ARROW[g[y][x] & 0x3FF] + " warp")
    return L, g, ch


def draw(L, g, x0, y0, x1, y1):
    border = L.l.get("border") or None
    import struct
    b = struct.unpack("<4H", open(os.path.join(ROOT, L.l["border_filepath"]), "rb").read()[:8])
    im = Image.new("RGBA", ((x1 - x0) * 16, (y1 - y0) * 16))
    for y in range(y0, y1):
        for x in range(x0, x1):
            v = g[y][x] if 0 <= x < L.w and 0 <= y < L.h else b[(x & 1) + (y & 1) * 2]
            im.alpha_composite(L.ts.metatile(v & 0x3FF), ((x - x0) * 16, (y - y0) * 16))
    return im


def interior():
    L = Layout("Gateway_NorthSouth")
    im = L.render()
    s = Scene(im)
    s.put(npc("link_receptionist", 3), 1, 5) if os.path.exists(os.path.join(ROOT, "graphics/object_events/pics/people/link_receptionist.png")) else None
    return s


def main():
    R, rg, rch = reserve_plan()
    B, bg, bch = bura_plan()
    panels = []
    before = draw(R, R.cells, 20, 62, 46, 82)
    after = draw(R, rg, 20, 62, 46, 82)
    panels.append(("East Tosa Reserve now: the path runs off the bottom into Bura", Scene(before).put(player(0), 36 - 20, 77 - 62).out()))
    panels.append(("1. East Tosa Reserve: down the path to the gatehouse's rear door, press DOWN (Bura is no longer drawn)",
                   Scene(after).put(player(0), REAR[0] - 20, REAR[1] - 1 - 62).out()))
    before = draw(B, B.cells, 6, -3, 32, 12)
    after = draw(B, bg, 6, -3, 32, 12)
    panels.append(("Bura City now: the road runs off the top into the Reserve", Scene(before).put(player(1), 20 - 6, 2 + 3).out()))
    panels.append(("3. Bura City: out onto the road's end, which now stops between two trees",
                   Scene(after).put(player(0), 20 - 6, 0 + 3).out()))
    inside = interior()
    inside.put(player(0), 4, 2)
    panels.append(("2. Inside (the map that's there): in at the north door, past the attendant, out at the south mat", inside.out()))
    notes = [
        "The walk from the Reserve: down the path to the gatehouse's back, onto the rear door (32, 73), DOWN: inside at "
        "the north door (4, 1); walk down past the attendant to the south door (4, 9), DOWN: Bura at the road's end "
        "(20, 0) facing south. Back the same way: UP on (20, 0) or (21, 0), up through the gatehouse, out at (32, 73).",
        "Reserve, %d cells: the gatehouse x 28-36, y 73-79 (the route gatehouse as it already is in its tileset, so no new "
        "tiles or blocks); the six trees under it go; the old path x 36-37, y 72-79 becomes grass and its turn at y 71 a "
        "plain edge; a new turn south at x 31-32, y 71-72 to the rear door; a tree at x 38-39, y 77-79 closes the old gap "
        "(x 37 stays a one-cell strip of grass by the gatehouse's east wall, as trees are two cells wide)."
        % len(rch),
        "Bura, %d cells: trees at x 18-19 and 22-23, y 0-1, either side of the road's end; (20, 0) and (21, 0) keep their "
        "look but become north-arrow warps: two new blocks in gTileset_BuraCity (301 spare ids left), no new tiles."
        % len(bch),
        "Warps (all appended, every old one stays on its square): the Reserve's warp 0 at (32, 73) -> the gatehouse's "
        "warp 1; Bura's warps 11 and 12 at (20, 0) and (21, 0) -> the gatehouse's warp 0; the gatehouse's warp 0 (4, 9) -> "
        "Bura 11 and warp 1 (4, 1) -> the Reserve 0. Nobody moves; no signs. The attendant keeps her one line: \"Hello! "
        "This gateway is open to everyone. Have a safe trip!\"",
        "Connections: Bura's 'up' to the Reserve and the Reserve's 'down' to Bura go; the Reserve keeps Challenger Gate, "
        "Bura keeps Route 309 and East Tosa Reserve 2. The Reserve's map preview shows on entry as before.",
        "Why the Reserve side: the Telok and Timah gatehouses stand the same way (in the Reserve, the town reached by arrow "
        "warps on its edge), and the Reserve's tileset already holds the building, so it costs nothing; in Bura it would "
        "need 50 new tiles and 32 blocks.",
        "Choice: with the maps no longer joined, the treeline table in src/fieldmap.c never comes into play. My suggestion "
        "is to take it out (no code for nothing); it can stay as a safeguard if the owner prefers.",
    ]
    compose(panels, "G4  A gatehouse between East Tosa Reserve and Bura City (existing art only, 3x)", notes,
            os.path.join(OUT, "10_gatehouse.png"), cols=2)
    for name, ch in (("Reserve", rch), ("Bura", bch)):
        print(name, len(ch), "cells")
        for (x, y), (a, b, why) in sorted(ch.items(), key=lambda t: (t[0][1], t[0][0])):
            print("  (%d, %d) 0x%04X -> 0x%04X  %s" % (x, y, a, b, why))
    return rch, bch


if __name__ == "__main__":
    main()
