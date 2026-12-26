"""The gatehouses that join Holon Village to the forest and the lake, once the village has its own tileset. Each is cut from a map
that already has one, so it looks like every other gatehouse in Tosa:

  ew_west   a gatehouse at a map's east edge, its door in its west end       Timah City's (to Route 302)       -> the forest
  ew_east   a gatehouse at a map's west edge, its door in its east end       Route 302's (to Timah City)        -> the village
  ns_front  a gatehouse at a map's north edge, its door in its front         South Tosa Reserve's (to Telok)    -> the lake
On the village's south edge there is no building, as on Telok Town's: the path runs off the edge onto the warp.

The insides are the two gateway maps that exist and that nothing warps to yet: HolonVillage_HolonMirageForest_Gateway
(LAYOUT_GATEWAY_EAST_WEST, doors (1,5) west and (11,5) east) and HolonVillage_HolonLake_Gateway (LAYOUT_GATEWAY_NORTH_SOUTH, doors
(4,1) north and (4,9) south)."""
import hr

GATES = {   # source layout, the block (x0, y0, x1, y1) in it, the door square inside the block, squares left as the ground
    'ew_west': ('LAYOUT_TIMAH_CITY', (38, 15, 41, 20), (0, 4), [(0, 4), (0, 5)]),
    'ew_east': ('LAYOUT_ROUTE302', (3, 11, 6, 16), (3, 4), [(3, 4), (3, 5)]),        # its body runs on off the map's west edge
    'ns_front': ('LAYOUT_SOUTHTOSARESERVE', (4, 0, 12, 6), (4, 6), [(0, 0), (1, 0), (2, 0), (6, 0), (7, 0), (8, 0)]),
}


def block(name):
    lay, (x0, y0, x1, y1), door, blank = GATES[name]
    cells, w, h, pair = hr.layout_of(lay)
    rows = [[cells[y * w + x] & 1023 for x in range(x0, x1 + 1)] for y in range(y0, y1 + 1)]
    for i, j in blank: rows[j][i] = None
    return rows, pair, door


def add(S, name, group='gatehouse'):
    """the gatehouse's cells in S (Holon's own gatehouse kit where it is the same picture, else copied in) and its door square"""
    rows, pair, door = block(name)
    mids = {v for r in rows for v in r if v is not None and v >= 512}
    pm = S.auto_palmap(pair, [m for m in mids if not S.same(pair, m)], group)
    return S.copies(pair, rows, pm, group, reuse=True), door
