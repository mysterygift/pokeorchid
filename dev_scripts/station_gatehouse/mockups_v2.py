#!/usr/bin/env python3
"""
Round 2 mockups.

* S2 'Ramp' station, rebuilt from the Tosa Port gateway's own pixels (its roof ribs, eave, gutter,
  siding, portholes, flower band, plinth and door frame), stretched to 9 metatiles and bent down
  45 degrees on the right. Every colour is checked against the colours the gateway itself uses.
* Route gatehouses one metatile deeper, drawn in the gateway's grammar (outline colour, siding,
  plinth, door, window glass), each in a north-south version (front + rear door) and an east-west
  version (doors in the left and right ends).

usage: .venv/bin/python dev_scripts/station_gatehouse/mockups_v2.py
writes dev_scripts/station_gatehouse/mockups/{station_v2,gatehouse_v2}.png
"""
import os
import struct
import sys

from PIL import Image, ImageDraw

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import mockups as m1  # noqa: E402
from mockups import Art, PAIR, PALS, ROOT, check, label_font  # noqa: E402

OUT = os.path.join(HERE, "mockups")
GRASS = {(115, 197, 164), (164, 213, 197), (65, 180, 131)}

# the gateway's colours, by the letters used in the notes (all General pal 1 except X/h: pal 3)
R = (255, 189, 131)   # roof
o = (238, 148, 115)   # roof left edge
s = (222, 106, 98)    # ridge / right-side shading / chamfers
r = (205, 65, 82)     # ribs, eave face
e = (222, 230, 238)   # highlights, flower band
c = (189, 205, 230)   # siding light
b = (156, 180, 222)   # siding dark, door frame
g = (131, 131, 139)   # shadow, screws
G = (98, 98, 123)     # top edge, gutter
D = (65, 74, 106)     # outline
S = (115, 189, 246)   # glass light / flowers
T = (98, 172, 238)    # glass dark
W = (255, 255, 255)   # glint
X = (65, 49, 65)      # door opening (pal 3)
h = (164, 164, 164)   # threshold (pal 3)


def gateway_px():
    """The gateway (7x6 metatiles at (8,2) in Tosa Port) as a pixel grid, grass -> None."""
    raw = open(os.path.join(ROOT, "data/layouts/TosaPort/map.bin"), "rb").read()
    B = struct.unpack("<%dH" % (len(raw) // 2), raw)
    img = Image.new("RGB", (112, 96))
    for my in range(6):
        for mx in range(7):
            PAIR.render_meta(img, B[(my + 2) * 38 + mx + 8] & 0x3FF, mx * 16, my * 16)
    px = img.load()
    return [[None if px[x, y] in GRASS else px[x, y] for x in range(112)] for y in range(96)]


GW = gateway_px()
GW_COLOURS = {p for row in GW for p in row if p is not None}


def col(gx):
    return [GW[y][gx] for y in range(96)]


# ============================================================================================
# S2 Ramp from the gateway
# ============================================================================================

def station_ramp_v2():
    a = Art(9, 6)
    XS = 104                      # the slope starts just past the right door post

    # 1. columns: left end + left porthole (gw 0..39), the door zone stretched to three doors
    #    (gw 40..71 -> 40..103, the emblem kept at the centre), then the right part (gw 72..111)
    #    with its porthole replaced by plain wall (the slope cuts through it).
    cols = []
    for dx in range(144):
        if dx < 40:
            gx = dx
        elif dx < 104:
            off = dx - 72
            if off < -24:
                gx = 56 + off + 16          # left frame   (gw 40..47)
            elif off < -6:
                gx = 49                     # wing / opening, repeated
            elif off < 6:
                gx = 56 + off               # emblem core  (gw 50..61)
            elif off < 24:
                gx = 62
            else:
                gx = 56 + off - 16          # right frame  (gw 64..71)
        elif dx < 136:
            gx = 88 + (dx % 8)              # plain wall run, same 8 px phase as the gateway
        else:
            gx = dx - 32                    # right end     (gw 104..111)
        cc = col(gx)
        # roof rows keep the gateway's 8 px rib rhythm everywhere
        rg = dx if dx < 8 else dx - 32 if dx >= 136 else 16 + dx % 8
        for y in range(62):
            cc[y] = GW[y][rg]
        cols.append(cc)

    # 2. mullions between the three openings (pal 3 greys, as the gateway's threshold)
    for x0 in (62, 78):
        for y in range(80, 94):
            cols[x0][y] = g
            cols[x0 + 1][y] = h
            cols[x0 + 2][y] = h
            cols[x0 + 3][y] = g

    # 3. the slope: from XS the roof (rows 2..61) slides down one row per column; the wall keeps
    #    its eave shadow and loses rows from the top; the plinth (rows 88..95) stays put, so the
    #    roof disappears behind it into the ground.
    for dx in range(144):
        src = cols[dx]
        if dx < XS:
            for y in range(96):
                a.px[y][dx] = src[y]
            continue
        d = dx - XS
        out = [None] * 96
        for y in range(2, 62):                       # roof + gutter
            if y + d < 88:
                out[y + d] = src[y]
        wall_top = 62 + d
        n = 88 - wall_top                            # wall rows left above the plinth
        if n > 0:
            rows = [62, 63] + list(range(88 - max(0, n - 2), 88))
            for i, y in enumerate(range(wall_top, 88)):
                out[y] = src[rows[i]] if i < len(rows) else src[87]
        for y in range(88, 96):
            out[y] = src[y]
        for y in range(96):
            a.px[y][dx] = out[y]

    # 4. the right end: once the roof meets the plinth, the plinth top gets the gutter line so the
    #    roof reads as going in behind it
    for dx in range(XS, 144):
        if 2 + (dx - XS) + 60 >= 88:
            a.px[88][dx] = D
    # 5. rear door cut into the back edge of the roof, centre column (pal 1 only)
    rear_door_gw(a, 64)
    a.notes = ["9 x 6, three doors in columns 4-6 of 9 (3 warps), rear door column 5",
               "every pixel is a gateway colour (General pal 1, door openings pal 3)",
               "roof, siding, portholes, flower band, plinth and door copied from the gateway"]
    return a


def rear_door_gw(a, x0, top=2, frame=e, post=b, edge=D, dark=G, lintel=s):
    """Back doorway set into the roof's top edge, drawn with the gateway's frame colours."""
    x1 = x0 + 15
    for y in range(0, top + 12):
        for x in range(x0 + 1, x1):
            a.px[y][x] = None
    a.rect(x0 + 1, top, x1 - 1, top, edge)
    a.rect(x0 + 1, top + 1, x1 - 1, top + 1, lintel)
    a.rect(x0 + 1, top + 2, x1 - 1, top + 2, edge)
    for y in range(top + 3, top + 12):
        a.put(x0 + 1, y, edge)
        a.put(x0 + 2, y, frame)
        a.put(x0 + 3, y, post)
        a.put(x1 - 3, y, post)
        a.put(x1 - 2, y, frame)
        a.put(x1 - 1, y, edge)
        for x in range(x0 + 4, x1 - 3):
            a.put(x, y, dark if y == top + 11 else edge)
    a.rect(x0 + 1, top + 12, x1 - 1, top + 12, edge)


# ============================================================================================
# gatehouses in the gateway's grammar
# ============================================================================================

class Scheme:
    """Colour roles. Default = the gateway's own (General pal 1)."""

    def __init__(self, **kw):
        self.roof, self.ridge, self.edge_l, self.shade, self.rib, self.eave = R, s, o, s, s, r
        self.eave_rib, self.top, self.out, self.gutter = D, G, D, G
        self.hi, self.light, self.dark, self.shadow = e, c, b, g
        self.glass1, self.glass2, self.glint = T, S, W
        self.band = None
        for k, v in kw.items():
            setattr(self, k, v)


def gw_building(cols, rows, sc, roof="shingle"):
    """A building in the gateway's proportions: chamfered roof with ridge line, an eave face with
    ribs, the 4-row gutter, a 1 px overhang, siding with a plinth, ground shadow."""
    a = Art(cols, rows)
    Wd, Gd = a.w, a.h
    eave1 = Gd - 39                  # last eave row (gateway: 57 of 96)
    eave0 = eave1 - 9
    for y in range(2, eave1 + 1):
        # chamfered corners: top (rows 2..8) and eave (rows eave0+1 .. eave1)
        inset = max(0, 8 - y)
        for x in range(inset, Wd - inset):
            k = x % 8
            if y == 2 or x == inset or x == Wd - inset - 1:
                c_ = sc.top if (y == 2 or y < 8) else sc.out
            elif y == 3:
                c_ = sc.ridge
            elif y < eave0:
                if roof == "rib":
                    c_ = sc.rib if k in (3, 4) else sc.roof
                else:
                    kk = (y - 4) % 5
                    c_ = sc.roof
                    if kk == 4:
                        c_ = sc.rib
                    elif kk in (1, 2, 3) and (x + (4 if ((y - 4) // 5) % 2 else 0)) % 8 == 0:
                        c_ = sc.rib
                if x == inset + 1:
                    c_ = sc.edge_l
                if x >= Wd - 8:
                    c_ = sc.shade
            else:
                c_ = (getattr(sc, "eave_rib_lit", sc.eave_rib) if k == 3 else sc.eave_rib) if k in (3, 4) else sc.eave
                ch = y - eave0
                if x - 1 < 7 - ch and x > 0:
                    c_ = sc.shade if x - 1 == 6 - ch else sc.roof if x - 1 < 6 - ch else c_
                if Wd - 2 - x < 9 - ch:
                    c_ = sc.shade
            a.put(x, y, c_)
    gy = eave1 + 1                   # gutter
    a.rect(0, gy, Wd - 1, gy, sc.out)
    a.rect(2, gy + 1, Wd - 3, gy + 1, sc.gutter)
    a.rect(0, gy + 1, 1, gy + 1, sc.out)
    a.rect(Wd - 2, gy + 1, Wd - 1, gy + 1, sc.out)
    a.rect(1, gy + 2, Wd - 2, gy + 2, sc.eave)
    a.put(0, gy + 2, sc.out)
    a.put(Wd - 1, gy + 2, sc.out)
    a.rect(0, gy + 3, Wd - 1, gy + 3, sc.out)
    # wall: 1 px inset on the left (that column is shadow), outline, siding
    wy0 = gy + 4
    for y in range(wy0, Gd - 1):
        k = y - wy0
        a.put(0, y, sc.shadow)
        a.put(1, y, sc.out)
        a.put(Wd - 2, y, sc.out)
        for x in range(2, Wd - 2):
            if k < 2:
                c_ = sc.shadow
            elif y >= Gd - 8:              # plinth: dashes, then dark band
                if y < Gd - 5:
                    c_ = sc.shadow if ((x + (y - (Gd - 8)) * 2) // 4) % 2 == 0 else sc.light
                else:
                    c_ = sc.dark
            else:
                c_ = sc.light if (k % 3) != 2 else sc.dark
                if k % 3 == 0:
                    c_ = sc.light
            if x == 2 and y < Gd - 8:
                c_ = sc.hi if k % 3 != 2 else sc.light
            if x == Wd - 3 and k >= 2:
                c_ = sc.dark
            a.put(x, y, c_)
    a.rect(1, Gd - 2, Wd - 2, Gd - 2, sc.out)
    a.rect(1, Gd - 1, Wd - 2, Gd - 1, sc.shadow)
    a.put(0, Gd - 3, sc.out)
    if sc.band:
        a.rect(2, wy0, Wd - 3, wy0 + 1, sc.band[0])
        a.rect(2, wy0 + 2, Wd - 3, wy0 + 2, sc.band[1])
    return a


def gw_window(a, x, y, sc):
    """12x10 window in the porthole's colours: outline, dark glass over light, a highlight sill."""
    a.box(x, y, x + 11, y + 9, sc.out, sc.glass2)
    a.rect(x + 1, y + 1, x + 10, y + 4, sc.glass1)
    a.rect(x + 1, y + 8, x + 10, y + 8, sc.hi)
    a.put(x + 1, y + 7, sc.hi)
    a.put(x + 10, y + 7, sc.hi)
    a.rect(x + 5, y + 1, x + 6, y + 8, sc.out)
    a.put(x + 2, y + 2, sc.glint)
    a.put(x + 7, y + 2, sc.glint)
    a.put(x, y, sc.shadow)
    a.put(x + 11, y, sc.shadow)


def gw_door(a, col, sc):
    """The gateway's door frame (8 px posts with screws) and 16 px pal-3 opening, no emblem."""
    Gd = a.h
    xs = col * 16 - 8
    for dx in range(32):
        for y in range(Gd - 16, Gd):
            v = GW[80 + (y - (Gd - 16))][40 + dx]
            v = {D: sc.out, b: sc.dark, e: sc.hi, c: sc.light, g: sc.shadow}.get(v, v) \
                if (dx < 8 or dx >= 24) else v
            if v is not None:
                a.put(xs + dx, y, v)
    # lintel over the opening
    a.rect(xs, Gd - 19, xs + 31, Gd - 19, sc.out)
    a.rect(xs + 1, Gd - 18, xs + 30, Gd - 18, sc.hi)
    a.rect(xs, Gd - 17, xs + 31, Gd - 17, sc.out)
    for xx in (xs, xs + 31):
        a.rect(xx, Gd - 19, xx, Gd - 1, sc.out)


def side_door(a, side, sc):
    """East/west entrance: the end of the wall opens into a passage (one 8 px tile column, pal 3),
    under a lintel and the roof's overhang."""
    Gd = a.h
    x0 = 0 if side == "L" else a.w - 8
    for y in range(Gd - 16, Gd):
        for x in range(x0, x0 + 8):
            a.put(x, y, X)
    jamb = x0 + 7 if side == "L" else x0
    for y in range(Gd - 16, Gd - 1):
        a.put(jamb, y, h)
        a.put(jamb + (-1 if side == "L" else 1), y, g)
    a.rect(x0, Gd - 1, x0 + 7, Gd - 1, h)
    a.rect(x0, Gd - 16, x0 + 7, Gd - 16, g)
    # the gateway's door post inboard of the opening (its right post for the west door, its
    # left post for the east door), recoloured to the scheme
    px0, gx0 = (8, 64) if side == "L" else (a.w - 16, 40)
    remap = {D: sc.out, b: sc.dark, e: sc.hi, c: sc.light, g: sc.shadow}
    for dx in range(8):
        for y in range(Gd - 16, Gd):
            v = GW[80 + (y - (Gd - 16))][gx0 + dx]
            if v is not None:
                a.put(px0 + dx, y, remap.get(v, v))
    # lintel over opening + post
    lx0, lx1 = (0, 15) if side == "L" else (a.w - 16, a.w - 1)
    a.rect(lx0, Gd - 19, lx1, Gd - 19, sc.out)
    a.rect(lx0, Gd - 18, lx1, Gd - 18, sc.hi)
    a.rect(lx0, Gd - 17, lx1, Gd - 17, sc.out)


P4 = m1.P4
SCHEMES = {
    "red": Scheme(),                                                       # pal 1, gateway reds
    "blue": Scheme(roof=P4["b1"], ridge=P4["b3"], edge_l=P4["b0"], shade=P4["b3"], rib=P4["b3"],
                   eave=P4["b4"], eave_rib=P4["b6"], top=P4["b6"], out=P4["OL"], gutter=P4["b5"],
                   hi=P4["W"], light=P4["L"], dark=P4["b0"], shadow=P4["GR"], glass1=P4["b2"],
                   glass2=P4["b1"], glint=P4["W"], band=(P4["Y"], P4["YD"])),  # pal 4, Mart blue
    "tan": Scheme(roof=m1.T1, ridge=m1.T3, edge_l=m1.T2, shade=m1.T3, rib=m1.T3, eave=m1.T4,
                  eave_rib=D, top=G),                                        # pal 5
}


def gatehouse(kind, cols, rows, mode):
    sc = SCHEMES[kind]
    a = gw_building(cols, rows, sc)
    Gd = a.h
    mid = cols // 2
    wy = Gd - 31
    # windows at the gateway's spacing: one or two a side, mirrored about the centre
    spots = {("NS", 5): [6, 62], ("NS", 7): [22, 78], ("NS", 9): [14, 34, 98, 118],
             ("EW", 5): [18, 50], ("EW", 7): [22, 50, 78], ("EW", 9): [30, 66, 102]}[(mode, cols)]
    for x in spots:
        gw_window(a, x, wy, sc)
    if mode == "NS":
        gw_door(a, mid, sc)
        rear_door_gw(a, mid * 16, frame=sc.hi, post=sc.dark, edge=sc.out, dark=sc.top, lintel=sc.ridge)
        a.door_cols, a.rear_cols, a.side = [mid], [mid], ""
    else:
        side_door(a, "L", sc)
        side_door(a, "R", sc)
        a.door_cols, a.rear_cols, a.side = [], [], "LR"
    a.notes = ["%d x %d, %s" % (cols, rows, "door in column %d of %d + rear door" % (mid + 1, cols)
                                if mode == "NS" else "doors in the left and right ends (bottom row)")]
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
    for cc in getattr(a, "door_cols", []):
        for my in range(margin + a.rows, Hm):
            PAIR.render_meta(img, path_meta, (margin + cc) * 16, my * 16)
    for cc in getattr(a, "rear_cols", []):
        for my in range(0, margin):
            PAIR.render_meta(img, path_meta, (margin + cc) * 16, my * 16)
    if "L" in getattr(a, "side", ""):
        for mx in list(range(0, margin)) + list(range(margin + a.cols, Wm)):
            PAIR.render_meta(img, path_meta, mx * 16, (margin + a.rows - 1) * 16)
    px = img.load()
    for y in range(a.h):
        for x in range(a.w):
            v = a.px[y][x]
            if v is not None:
                px[margin * 16 + x, margin * 16 + y] = v
    return img


def sheet(title, items, scale, path_meta, budget, ncol, ref=None, colour_lock=None):
    f1, f2, f3 = label_font(30), label_font(22), label_font(18)
    pad = 28
    cells = []
    if ref is not None:
        cells.append(ref)
    for name, a, allowed in items:
        bad, used, uniq = check(a, allowed)
        img = scene(a, path_meta)
        img = img.resize((img.width * scale, img.height * scale), Image.NEAREST)
        lines = list(a.notes) + [
            "palettes: " + ", ".join(("General %d" if p < 6 else "Tosa %d") % p for p in sorted(used)),
            "unique 8x8 tiles: %d  (budget ~%d)   metatiles: %d" % (uniq, budget, a.cols * a.rows)]
        if colour_lock:
            extra = {p for row in a.px for p in row if p is not None} - colour_lock
            lines.append("colours outside the gateway's: %d" % len(extra))
            if extra:
                print(name, "extra colours", extra)
        if bad:
            lines.append("PALETTE CLASH in %d tiles" % len(bad))
            print(name, "clash", bad[:6])
        print("%-30s tiles %3d  pals %s  clashes %d" % (name, uniq, sorted(used), len(bad)))
        cells.append((name, img, lines))
    colw = max(cc[1].width for cc in cells)
    rowh = max(cc[1].height for cc in cells) + 26 * 6 + 30
    nrow = (len(cells) + ncol - 1) // ncol
    Sh = Image.new("RGB", (pad + ncol * (colw + pad), 80 + nrow * rowh), (244, 242, 236))
    d = ImageDraw.Draw(Sh)
    d.text((pad, 22), title, font=f1, fill=(30, 30, 40))
    for i, (name, img, lines) in enumerate(cells):
        x = pad + (i % ncol) * (colw + pad)
        y = 80 + (i // ncol) * rowh
        d.text((x, y), name, font=f2, fill=(30, 30, 40))
        Sh.paste(img, (x, y + 34))
        ty = y + 40 + img.height
        for ln in lines:
            d.text((x, ty), ln, font=f3, fill=(180, 30, 30) if "CLASH" in ln else (70, 70, 80))
            ty += 26
    return Sh


def main():
    os.makedirs(OUT, exist_ok=True)
    s2 = station_ramp_v2()
    s2.door_cols, s2.rear_cols = [3, 4, 5], [4]
    gw = Art(7, 6)
    gw.px = [row[:] for row in GW]
    gw.door_cols, gw.rear_cols = [3], [3]
    gw.notes = ["the existing gateway, for comparison"]
    sheet("S2 Ramp v2  -  gateway colours only", [("Tosa Port gateway (existing)", gw, [1, 3, 11, 0, 4]),
                                                    ("S2  Ramp v2", s2, [1, 3])],
          4, 528, 106, 2, colour_lock=GW_COLOURS).save(os.path.join(OUT, "station_v2.png"))

    items = []
    for kind, label, cols, rows, pals in (("red", "G1 Route Gate", 7, 6, [1, 3]),
                                          ("blue", "G2 Booth", 5, 5, [4, 3]),
                                          ("tan", "G3 Checkpoint", 9, 6, [5, 3])):
        for mode, tag in (("NS", "north-south"), ("EW", "east-west")):
            items.append(("%s - %s" % (label, tag), gatehouse(kind, cols, rows, mode), pals))
    sheet("Route gatehouses v2  -  one metatile deeper, N-S and E-W", items, 3, 289, 57, 2) \
        .save(os.path.join(OUT, "gatehouse_v2.png"))


if __name__ == "__main__":
    main()
