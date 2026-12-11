#!/usr/bin/env python3
"""
Round 5 mockups.

* Guardhouse v2: sleek 3 x 4 booth with a flat roof (parapet rim round a flat top, tan fascia to
  tie it to the checkpoint), smooth panelled walls, low windows, full-height sentry alcove for the
  guard NPC. General pal 5, soft outlines.
* Checkpoint alternatives: the same building with the soft Gen 3 outlining in two other
  colourways from General's own palettes (red pal 1, blue pal 4), each shown in a different route
  setting next to the tan original.

usage: .venv/bin/python dev_scripts/station_gatehouse/mockups_v5.py
writes dev_scripts/station_gatehouse/mockups/{guardhouse_v2,checkpoint_alts}.png
"""
import os
import sys

from PIL import Image

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import mockups as m1  # noqa: E402
import mockups_v3 as m3  # noqa: E402
import mockups_v4 as m4  # noqa: E402
from mockups import Art, PAIR, check  # noqa: E402
from mockups_v2 import R, o, s, r, e, c, b, g, G, S, T, W, Scheme  # noqa: E402

OUT = os.path.join(HERE, "mockups")
SC = m3.SOFT_TAN
T3, T4 = m1.T3, m1.T4


# ============================================================================================
# guardhouse v2: flat roof
# ============================================================================================

def guardhouse_flat(lip=8, windows=False):
    """lip: how far the roof's front lip sits below round 5's first try (8 = one 8x8 tile lower,
    that row filled with more flat roof, so the walls are shorter and the roof reads deeper)."""
    a = Art(3, 4)
    W_, H_ = a.w, a.h
    rb = 17 + lip                     # last row of the roof field / parapet
    fy = rb + 1                       # fascia top
    wy0 = fy + 6                      # wall top
    # flat roof seen from above: grey top edge, light parapet rim, recessed roof field
    for y in range(2, rb + 1):
        for x in range(W_):
            k = y - 2
            if (k == 0 and x in (0, W_ - 1)):
                continue
            if k == 0:
                v = g
            elif x == 0 or x == W_ - 1:
                v = G
            elif k <= 2 or x <= 2:
                v = e                                  # rim, lit
            elif x >= W_ - 3:
                v = b                                  # rim, shaded side
            elif k == 3 or x == 3:
                v = b                                  # inner lip shadow on the roof field
            elif y >= rb - 1:
                v = e                                  # front parapet top
            else:
                v = c                                  # roof field
            a.put(x, y, v)
    a.rect(3, rb - 2, W_ - 4, rb - 2, b)
    # fascia: tan band (the checkpoint's roof colours), dark line under it
    for y in range(fy, fy + 6):
        for x in range(W_):
            v = T3 if y == fy else T4
            if y == fy + 5:
                v = G
            if x in (0, W_ - 1):
                v = G
            a.put(x, y, v)
    # walls: smooth panels, lit left edge, shaded right, slim plinth
    for y in range(wy0, 63):
        a.put(1, y, G)
        a.put(W_ - 2, y, G)
        a.put(0, y, g)
        for x in range(2, W_ - 2):
            if y < wy0 + 2:
                v = g                                  # shadow under the fascia
            elif y >= 59:
                v = b                                  # plinth
            elif x == 2:
                v = e
            elif x == W_ - 3:
                v = b
            else:
                v = c
            a.put(x, y, v)
    a.rect(1, 62, W_ - 2, 62, G)
    a.rect(1, 63, W_ - 2, 63, g)
    a.rect(2, 58, W_ - 3, 58, b)
    # sentry alcove, full height under the fascia (the guard sprite is 32 px: rows 32..63)
    x0, x1 = 17, 30
    for y in range(wy0, 62):
        for x in range(x0, x1 + 1):
            if x in (x0, x1):
                v = G
            elif y < wy0 + 3:
                v = G                                  # deep shadow under the fascia
            elif x == x0 + 1:
                v = c                                  # lit jamb
            elif x <= x0 + 2:
                v = G
            elif y >= 55:
                v = b if y < 60 else c                 # floor
            else:
                v = g
            a.put(x, y, v)
    # low windows: 12 x 10, slim frame, glint, sill, sitting just above the plinth
    for wx in ((3, 33) if windows else ()):
        wy = 44
        a.box(wx, wy, wx + 11, wy + 9, G, S)
        a.rect(wx + 1, wy + 1, wx + 10, wy + 4, T)
        a.put(wx + 2, wy + 2, W)
        a.put(wx + 3, wy + 2, W)
        a.put(wx + 2, wy + 3, W)
        a.put(wx + 8, wy + 6, W)
        a.rect(wx, wy + 10, wx + 11, wy + 10, e)
        a.rect(wx, wy + 11, wx + 11, wy + 11, b)
    return a


# ============================================================================================
# checkpoint colourways
# ============================================================================================

SOFT_RED = Scheme(roof=R, ridge=s, edge_l=o, shade=s, rib=s, eave=r, eave_rib=G, top=g, out=G,
                  gutter=g, shadow=g)
SOFT_RED.eave_rib_lit = o
P4 = m1.P4
SOFT_BLUE = Scheme(roof=P4["b1"], ridge=P4["b3"], edge_l=P4["b0"], shade=P4["b3"], rib=P4["b3"],
                   eave=P4["b4"], eave_rib=P4["b6"], top=P4["GR"], out=P4["b5"], gutter=P4["GR"],
                   hi=P4["W"], light=P4["L"], dark=P4["b0"], shadow=P4["GR"], glass1=P4["b2"],
                   glass2=P4["b1"], glint=P4["W"])
SOFT_BLUE.eave_rib_lit = P4["b2"]


def route_scene(a, kind):
    """The checkpoint (with its canopy row) in a route: 'grass' (sand path), 'forest' (tree line
    and path), 'coast' (sand all round)."""
    cols, rows = a.cols + 4, a.rows + 4
    door = getattr(a, "ox", 0) // 16 + a.door_cols[0] + 2

    def gid(mx, my):
        if kind == "coast":
            return 289
        if kind == "forest" and my < 2 and mx != door:
            return (468 + (mx % 2)) if my == 0 else (484 + (mx % 2))
        return 289 if mx == door and (my < 3 or my >= rows - 2) else 1
    img = m4.ground(cols, rows, gid)
    m4.blit_art(img, a, 32, 32)
    return img


def main():
    os.makedirs(OUT, exist_ok=True)
    S_ = 3
    gh = guardhouse_flat()
    bad, used, uniq = check(gh, [5])
    print("guardhouse v2 tiles", uniq, "pals", used, "clashes", len(bad))
    img = m4.ground(7, 8, lambda x, y: 1)
    m4.blit_art(img, gh, 32, 32)
    m4.blit(img, m4.GUARD, 48, 64)
    cp = m3.checkpoint("NS", SC)
    img2 = m4.ground(17, 11, lambda x, y: 289 if x == 6 else 1)
    m4.blit_art(img2, cp, 32, 16)
    m4.blit_art(img2, gh, 32 + 144 + 32, 16 + 16 + 96 - 64)
    m4.blit(img2, m4.GUARD, 32 + 144 + 48, 16 + 16 + 96 - 32)
    old = m4.guardhouse()
    img3 = m4.ground(7, 8, lambda x, y: 1)
    m4.blit_art(img3, old, 32, 32)
    m4.blit(img3, m4.GUARD, 48, 64)
    cells = [("Guardhouse v2 (flat roof)", img.resize((img.width * S_, img.height * S_), Image.NEAREST),
              ["3 x 4, flat roof (lip one 8x8 tile lower, deeper roof), tan fascia",
               "shorter smooth walls, low 12x10 windows, alcove fits the guard",
               "General pal 5 only   unique 8x8 tiles: %d   clashes: %d" % (uniq, len(bad))]),
             ("Beside the checkpoint", img2.resize((img2.width * S_, img2.height * S_), Image.NEAREST),
              ["fascia picks up the checkpoint's tan roof"]),
             ("Before (round 4)", img3.resize((img3.width * S_, img3.height * S_), Image.NEAREST), [])]
    m4.caption_sheet("Guardhouse v2  -  gTileset_General", cells, 2).save(os.path.join(OUT, "guardhouse_v2.png"))

    cells = []
    for label, sc, pals, kind, ctx in (("Tan (current)", SC, [5, 3], "grass", "open grass route"),
                                       ("Red", SOFT_RED, [1, 3], "forest", "tree-lined route"),
                                       ("Blue", SOFT_BLUE, [4, 3], "coast", "sandy coastal route")):
        for mode in ("NS", "EW"):
            a = m3.checkpoint(mode, sc)
            bad, used, uniq = check(a, pals)
            print("%-6s %s tiles %d pals %s clashes %d" % (label, mode, uniq, sorted(used), len(bad)))
            if mode == "EW":
                a.door_cols = [4]
            im = route_scene(a, kind) if mode == "NS" else route_scene_ew(a, kind)
            cells.append(("%s - %s" % (label, "north-south" if mode == "NS" else "east-west"),
                          im.resize((im.width * S_, im.height * S_), Image.NEAREST),
                          ["%s, General pal %s" % (ctx, "/".join(str(p) for p in sorted(used))),
                           "unique 8x8 tiles: %d   clashes: %d" % (uniq, len(bad))]))
    m4.caption_sheet("Checkpoint  -  colourways in different route styles", cells, 2) \
        .save(os.path.join(OUT, "checkpoint_alts.png"))


def route_scene_ew(a, kind):
    cols, rows = a.cols + 4, a.rows + 4
    ry = a.side_row + 2

    def gid(mx, my):
        if kind == "coast":
            return 289
        if kind == "forest" and my < 2:
            return (468 + (mx % 2)) if my == 0 else (484 + (mx % 2))
        return 289 if my == ry and (mx < 3 or mx >= cols - 3) else 1
    img = m4.ground(cols, rows, gid)
    m4.blit_art(img, a, 32, 32)
    return img


if __name__ == "__main__":
    main()
