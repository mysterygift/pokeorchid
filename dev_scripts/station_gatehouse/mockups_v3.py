#!/usr/bin/env python3
"""
Round 3 mockups.

* S2 Ramp: the left porthole becomes the Tosa Rail station sign (the train-front plate from
  gTileset_UrbanInterior, METATILE_UrbanInterior_StationSign) recoloured into the gateway's
  colours; no posts between the three doors; a row of roof vents running along the roof and down
  the ramp; the rear door becomes a small canopy poking out past the back of the roof.
* G3 Checkpoint (tan): Gen 3 selective outlining instead of the near-black navy everywhere: a
  lighter top edge, mid grey-violet sides and ribs, soft gutter; rear door -> canopy; east-west
  exits -> side canopies one metatile up from the bottom row.

usage: .venv/bin/python dev_scripts/station_gatehouse/mockups_v3.py
writes dev_scripts/station_gatehouse/mockups/{station_v3,gatehouse_v3}.png
"""
import os
import sys

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import mockups as m1  # noqa: E402
import mockups_v2 as m2  # noqa: E402
from mockups import Art, PAIR  # noqa: E402
from mockups_v2 import (GW, GW_COLOURS, R, o, s, r, e, c, b, g, G, D, S, T, W, X, Scheme, gw_building,  # noqa: E402
                        gw_window, gw_door)

OUT = os.path.join(HERE, "mockups")


def pad(a, top=0, left=0, right=0):
    """Same art inside a bigger canvas (extra metatile rows/columns for outcrops)."""
    n = Art(a.cols + left + right, a.rows + top)
    for y in range(a.h):
        for x in range(a.w):
            n.px[y + top * 16][x + left * 16] = a.px[y][x]
    n.ox, n.oy = left * 16, top * 16
    return n


# ---- the station sign, from the urban interior tileset ---------------------------------------

def station_sign_px():
    """Plate 12x11 + shadow row, read from the real metatile and recoloured to the gateway."""
    sys.path.insert(0, os.path.join(m1.ROOT, "dev_scripts", "rail_tileset"))
    from tsio import Pair
    p = Pair("primary/building", "secondary/urban_interior")
    img = Image.new("RGB", (16, 16))
    p.render_meta(img, 0x2C0, 0, 0)
    px = img.load()
    # concourse.py colours: NAVY plate, WHITE train, SLT windows/rail, AMBER lamps, WD shadow
    to_gw = {(40, 56, 112): D, (248, 248, 248): e, (208, 216, 224): c, (248, 200, 72): R,
             (48, 96, 120): b}
    out = []
    for y in range(4, 16):
        row = []
        for x in range(2, 14):
            v = to_gw.get(px[x, y])
            if v == b and y < 14:          # WD also appears in the wall's own boards
                v = None
            row.append(v)
        out.append(row)
    return out


SIGN = station_sign_px()


def roof_vent(a, x, y, sc_out=D, top=e, face=c, slat=G, low=b, shade=s):
    """8x7 louvred vent box sitting on the roof."""
    a.rect(x + 1, y, x + 6, y, sc_out)
    for k, col_ in enumerate((top, face, slat, low, slat)):
        a.rect(x + 1, y + 1 + k, x + 6, y + 1 + k, col_)
        a.put(x, y + 1 + k, sc_out)
        a.put(x + 7, y + 1 + k, sc_out)
    a.rect(x + 1, y + 6, x + 6, y + 6, sc_out)
    a.put(x, y + 6, shade)
    a.put(x + 7, y + 6, shade)


def rear_canopy(a, x0, roof_top, width=48, top=G, face=s, edge=D, lit=R, shade=r, rib=r):
    """The back door is hidden behind the building: show only its canopy, a slab 3 metatiles wide
    poking out past the roof's back edge (lower than the roof, so a shade darker), chamfered like
    the gateway's roof corners, ribs on the gateway's 8 px rhythm."""
    x1 = x0 + width - 1
    y0 = roof_top - 8
    for y in range(y0, roof_top):
        k = y - y0
        inset = max(0, 2 - k)
        for x in range(x0 + inset, x1 - inset + 1):
            if k == 0 or x == x0 + inset or x == x1 - inset:
                v = top if k == 0 or inset else edge
            elif k == 1:
                v = lit
            elif x >= x1 - 4:
                v = shade
            elif x % 8 in (3, 4):
                v = rib
            else:
                v = face
            a.put(x, y, v)


def side_canopy(a, side, row, sc, protrude=10, lift=24):
    """East/west door hidden in the side wall: a canopy running along the wall end for 3
    metatiles, centred on the exit row (row-1 .. row+1), seen from above: its lit top face, the
    outer edge, the south end face and a ground shadow under it."""
    bx0, bx1 = a.ox, a.w - a.ox - 1                     # building's left/right pixel columns
    ytop = a.oy + (row - 1) * 16 + 2 - lift
    ybot = a.oy + (row + 1) * 16 + 8 - lift              # last row of the south face
    xs = list(range(bx0 - protrude, bx0 + 1)) if side == "L" else list(range(bx1, bx1 + protrude + 1))
    outer = xs[0] if side == "L" else xs[-1]
    inner = xs[-1] if side == "L" else xs[0]
    for x in xs:
        for y in range(ytop, ybot + 3):
            k = y - ytop
            if y > ybot:
                v = sc.shadow if y == ybot + 1 or x != outer else None   # shadow on the ground
            elif k == 0:
                v = sc.top
            elif y >= ybot - 3:
                v = sc.out if y == ybot else sc.eave                     # south end face
                if y == ybot - 3:
                    v = sc.out
            elif x == outer:
                v = sc.out
            elif x == outer + (1 if side == "L" else -1):
                v = sc.edge_l
            elif (y - ytop) % 8 == 7:
                v = sc.rib
            else:
                v = sc.roof
            if v is not None:
                a.put(x, y, v)
    for y in range(ytop, ybot + 1):                      # where it meets the wall
        a.put(inner, y, sc.out)


def rail_band(a, xranges, y0=80):
    """Replace the gateway's flower band (rows 80..87) with a transit map: a blue and a red line,
    stop ticks, and interchange capsules every 32 px (tile-aligned, so it repeats cheaply)."""
    for x0, x1 in xranges:
        for x in range(x0, x1 + 1):
            for k in range(8):
                y = y0 + k
                if a.px[y][x] not in (e, S, c):
                    continue
                v = e
                if k in (2, 3):
                    v = T
                elif k == 5:
                    v = s
                elif k == 6:
                    v = r
                m = x % 32
                if m == 27:                              # stop ticks
                    if k == 1:
                        v = T
                    if k == 7:
                        v = s
                if 11 <= m <= 15:                        # interchange capsule over both lines
                    edge_col = m in (11, 15)
                    if k == 0 or k == 7:
                        v = D if not edge_col else v
                    elif edge_col:
                        v = D
                    else:
                        v = W
                a.px[y][x] = v


# ============================================================================================
# S2 Ramp v3
# ============================================================================================

def station_ramp_v3():
    saved = m2.rear_door_gw
    m2.rear_door_gw = lambda *a_, **k: None
    a = m2.station_ramp_v2()
    m2.rear_door_gw = saved

    # 1. no posts between the doors: the mullion columns go back to the opening colour
    for x0 in (62, 78):
        for y in range(80, 94):
            for x in range(x0, x0 + 4):
                a.px[y][x] = X

    # 2. porthole -> station sign: clear the porthole (and its halo) back to plain siding
    for y in range(63, 79):
        for x in range(24, 40):
            a.px[y][x] = GW[y][16 + x % 8]

    # 2a. no life ring over the doors: the red sign band runs straight across
    for y in range(70, 80):
        for x in range(64, 81):
            a.px[y][x] = a.px[y][58]

    # 2c. the station sign centred over the doors, in a raised panel built up from the door
    #     frame (the gateway's frame colours: grey top edge, outline sides, lit inner edge)
    px0, px1, py0 = 62, 81, 64
    for y in range(py0, 79):
        for x in range(px0, px1 + 1):
            k = y - py0
            if (k == 0 and (x < px0 + 2 or x > px1 - 2)) or (k == 1 and x in (px0, px1)):
                continue                                   # chamfered top corners
            if k == 0 or (k == 1 and x in (px0 + 1, px1 - 1)):
                v = g
            elif x in (px0, px1):
                v = g if k < 6 else D
            elif k == 1 or x == px0 + 1:
                v = e
            else:
                v = b
            a.px[y][x] = v
    sx, sy = 66, 66
    for j, row in enumerate(SIGN):
        for i, v in enumerate(row):
            if v is not None:
                a.px[sy + j][sx + i] = v

    # 2b. flower band -> transit-map lines (left wall and the wall under the ramp)
    rail_band(a, [(2, 39), (104, 141)])

    # 3. two roof vents on the flat part of the roof
    for x in (28, 76):
        roof_vent(a, x, 16)

    # 4. rear canopy instead of a door, over the middle column
    a = pad(a, top=1)
    rear_canopy(a, 48, a.oy + 2)
    a.notes = ["9 x 6 (+ canopy row), 3 doors in columns 4-6, no posts",
               "station sign centred over the doors in a raised frame",
               "rail-line band; 2 roof vents; rear canopy over columns 4-6"]
    return a


# ============================================================================================
# G3 Checkpoint v3: Gen 3 selective outlining
# ============================================================================================

SOFT_TAN = Scheme(roof=m1.T1, ridge=m1.T3, edge_l=m1.T2, shade=m1.T3, rib=m1.T3, eave=m1.T4,
                  eave_rib=G, top=g, out=G, gutter=g, shadow=g)
SOFT_TAN.eave_rib_lit = m1.T2          # ribs: lit edge + grey-violet shadow, not a solid dark bar
HARD_TAN = m2.SCHEMES["tan"]


def checkpoint(mode, sc, cols=9, rows=6):
    a = gw_building(cols, rows, sc)
    Gd = a.h
    mid = cols // 2
    wy = Gd - 31
    spots = {"NS": [14, 34, 98, 118], "EW": [30, 66, 102]}[mode]
    for x in spots:
        gw_window(a, x, wy, sc)
    if mode == "NS":
        gw_door(a, mid, sc)
        a = pad(a, top=1)
        rear_canopy(a, (mid - 1) * 16, a.oy + 2, top=sc.top, face=sc.edge_l, edge=sc.out, lit=sc.roof,
                    shade=sc.ridge, rib=sc.ridge)
        a.door_cols, a.rear_cols, a.side = [mid], [mid], ""
    else:
        a = pad(a, left=1, right=1)
        side_canopy(a, "L", rows - 2, sc)
        side_canopy(a, "R", rows - 2, sc)
        a.door_cols, a.rear_cols, a.side = [], [], "LR"
        a.side_row = rows - 2
    a.mode = mode
    return a


# ============================================================================================
# scene / sheet
# ============================================================================================

def scene(a, path_meta, margin=2):
    Wm, Hm = a.cols + margin * 2, a.rows + margin * 2
    img = Image.new("RGB", (Wm * 16, Hm * 16))
    for my in range(Hm):
        for mx in range(Wm):
            PAIR.render_meta(img, 1, mx * 16, my * 16)
    ox, oy = getattr(a, "ox", 0) // 16, getattr(a, "oy", 0) // 16
    for cc in getattr(a, "door_cols", []):
        for my in range(margin + a.rows, Hm):
            PAIR.render_meta(img, path_meta, (margin + ox + cc) * 16, my * 16)
    for cc in getattr(a, "rear_cols", []):
        for my in range(0, margin + oy):
            PAIR.render_meta(img, path_meta, (margin + ox + cc) * 16, my * 16)
    if getattr(a, "side", ""):
        ry = margin + oy + a.side_row
        for mx in list(range(0, margin + 1)) + list(range(margin + a.cols - 1, Wm)):
            PAIR.render_meta(img, path_meta, mx * 16, ry * 16)
    px = img.load()
    for y in range(a.h):
        for x in range(a.w):
            v = a.px[y][x]
            if v is not None:
                px[margin * 16 + x, margin * 16 + y] = v
    return img


def main():
    m2.scene = scene                         # the v2 sheet builder calls scene() from its module
    os.makedirs(OUT, exist_ok=True)
    s2 = station_ramp_v3()
    s2.door_cols, s2.rear_cols = [3, 4, 5], [4]
    gw = Art(7, 6)
    gw.px = [row[:] for row in GW]
    gw.door_cols, gw.rear_cols = [3], [3]
    gw.notes = ["the existing gateway, for comparison"]
    m2.sheet("S2 Ramp v3  -  gateway colours only", [("Tosa Port gateway (existing)", gw, [1, 3, 11, 0, 4]),
                                                      ("S2  Ramp v3", s2, [1, 3])],
             4, 528, 106, 2, colour_lock=GW_COLOURS).save(os.path.join(OUT, "station_v3.png"))

    items = []
    for label, sc in (("G3 v2 outlines (before)", HARD_TAN), ("G3 soft outlines", SOFT_TAN)):
        for mode, tag in (("NS", "north-south"), ("EW", "east-west")):
            a = checkpoint(mode, sc)
            a.notes = ["9 x 6, " + ("door col 5 + rear canopy" if mode == "NS"
                                    else "exits on row 5 of 6; 3-metatile canopies hang off the roof ends")]
            items.append(("%s - %s" % (label, tag), a, [5, 3]))
    m2.sheet("G3 Checkpoint v3  -  canopies for hidden doors, Gen 3 outlining", items, 3, 289, 57, 2) \
        .save(os.path.join(OUT, "gatehouse_v3.png"))


if __name__ == "__main__":
    main()
