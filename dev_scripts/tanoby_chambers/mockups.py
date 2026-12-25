"""Draws the Tanoby chamber mockups into this folder and prints the counts. Mockups only: reads data/, writes nothing there.

    .venv/bin/python -B dev_scripts/tanoby_chambers/mockups.py

00_emerald_ruins.png   what was compared: Emerald's ruins (Sealed Chamber, the Regi caves, Sky Pillar) and the Delta now
01_options.png         Monean Chamber: FRLG (the owner's picture), on dev now, then A, B, C, D, at 3x with the player
02_all_chambers.png    all seven Sevii chambers in each look, 1x
03_delta_rooms.png     each look on a Sevii chamber beside Tanoby Delta's middle chamber (2x), and the Delta's other rooms (1x)
04_new_tiles.png       C's shadows, V1 then V2, beside the Delta pillar's approved shadow; D's pieces before and after the remap
"""
import json
import os
import sys

from PIL import Image, ImageDraw, ImageFont

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import kit as K              # noqa: E402
import options as O          # noqa: E402
import render as R           # noqa: E402

R.BASE_REV = "d70e46e752"      # origin/dev before look A went in: "now" is the old look

BG = (32, 32, 40)
FG = (240, 236, 220)


def font(n):
    try:
        return ImageFont.load_default(size=n)
    except TypeError:
        return ImageFont.load_default()


def scaled(im, s):
    return im.resize((im.width * s, im.height * s), Image.NEAREST)


def draw(kit, w, h, cells, players=()):
    """the map with the player(s) stood in it, NORMAL-layer tops drawn over them as the game does"""
    im = kit.render(w, h, cells).convert("RGBA")
    for (x, y, f) in players:
        p = K.player(f)
        im.alpha_composite(p, (x * 16, y * 16 - 16))
    over = Image.new("RGBA", im.size, (0, 0, 0, 0))
    for i, c in enumerate(cells):
        m = c & 0x3FF
        if (kit.attr(m) >> 12) & 3 == K.NORMAL and any(e & 0x3FF for e in kit.entries(m)[4:]):
            over.alpha_composite(kit.metatile_img(m, layer=1), ((i % w) * 16, (i // w) * 16))
    im.alpha_composite(over)
    return im.convert("RGB")


def panel(img, title, sub=""):
    f1, f2 = font(22), font(15)
    out = Image.new("RGB", (img.width, img.height + 52), BG)
    d = ImageDraw.Draw(out)
    d.text((6, 4), title, fill=FG, font=f1)
    if sub:
        d.text((6, 31), sub, fill=(190, 186, 170), font=f2)
    out.paste(img, (0, 52))
    return out


def grid(panels, cols, pad=12):
    cw = max(p.width for p in panels)
    rows = [panels[i:i + cols] for i in range(0, len(panels), cols)]
    hs = [max(p.height for p in r) for r in rows]
    out = Image.new("RGB", (cols * cw + (cols + 1) * pad, sum(hs) + (len(rows) + 1) * pad), BG)
    y = pad
    for r, rh in zip(rows, hs):
        x = pad
        for p in r:
            out.paste(p, (x, y))
            x += cw + pad
        y += rh + pad
    return out


def hstack(ims, pad=12):
    out = Image.new("RGB", (sum(i.width for i in ims) + pad * (len(ims) + 1), max(i.height for i in ims) + 2 * pad), BG)
    x = pad
    for i in ims:
        out.paste(i, (x, pad))
        x += i.width + pad
    return out


def vstack(ims, pad=12):
    out = Image.new("RGB", (max(i.width for i in ims) + 2 * pad, sum(i.height for i in ims) + pad * (len(ims) + 1)), BG)
    y = pad
    for i in ims:
        out.paste(i, (pad, y))
        y += i.height + pad
    return out


# ------------------------------------------------------------------ build every option
def build():
    looks = {}
    # FRLG, as the owner's picture
    ft = R.FrlgTilesets()
    frlg = {n: R.frlg_chamber(n) for n in O.CHAMBERS}

    # on dev now
    k0 = K.Kit()
    looks["now"] = dict(kit=k0, sevii={n: O.load(O.SEVII[n]) for n in O.CHAMBERS},
                        delta={n: O.load(O.DELTA[n]) for n in O.DELTA})
    # A
    ka = K.Kit()
    imp = O.FrlgImport(ka)
    looks["A"] = dict(kit=ka, sevii={n: O.sevii_a(ka, imp, n) for n in O.CHAMBERS},
                      delta={n: O.delta_a(ka, imp, n) for n in O.DELTA})
    # B
    kb = K.Kit()
    looks["B"] = dict(kit=kb, sevii={n: O.sevii_b(kb, n) for n in O.CHAMBERS},
                      delta={n: O.delta_now(kb, n) for n in O.DELTA})
    # C (V2), and C's V1 for the comparison sheet
    kc = K.Kit()
    looks["C"] = dict(kit=kc, sevii={n: O.sevii_c(kc, n, 2) for n in O.CHAMBERS},
                      delta={n: O.delta_c(kc, n) for n in O.DELTA})
    kc1 = K.Kit()
    looks["C_V1"] = dict(kit=kc1, sevii={n: O.sevii_c(kc1, n, 1) for n in O.CHAMBERS}, delta={})
    # D
    kd = K.Kit()
    sup = O.Supplied(kd)
    looks["D"] = dict(kit=kd, sevii={n: O.sevii_d(kd, sup, n) for n in O.CHAMBERS},
                      delta={n: O.delta_d(kd, sup, n) for n in O.DELTA}, sup=sup)
    return ft, frlg, looks


def check_unchanged(looks):
    """collision/elevation and behaviour of every cell match the map on dev"""
    k0 = looks["now"]["kit"]
    report = {}
    for name, L in looks.items():
        bad = 0
        for group, ids in (("sevii", O.SEVII), ("delta", O.DELTA)):
            for n, (w, h, cells) in L[group].items():
                _, _, old = O.load(ids[n])
                for a, b in zip(old, cells):
                    if a & O.COLL != b & O.COLL or (k0.attr(a & 0x3FF) & 0xFF) != (L["kit"].attr(b & 0x3FF) & 0xFF):
                        bad += 1
        report[name] = bad
    return report


def counts(looks):
    out = {}
    for name in ("A", "B", "C", "C_V1", "D"):
        L = looks[name]
        kit = L["kit"]
        sev = [c for (_, _, c) in L["sevii"].values()]
        dl = [c for (_, _, c) in L["delta"].values()]
        out[name] = dict(sevii=kit.count(sev), delta=kit.count(dl) if dl else None, both=kit.count(sev + dl))
    k0 = looks["now"]["kit"]
    out["now"] = dict(sevii=k0.count([c for (_, _, c) in looks["now"]["sevii"].values()]),
                      delta=k0.count([c for (_, _, c) in looks["now"]["delta"].values()]))
    return out


# ------------------------------------------------------------------ sheets
SUBS = {
    "FRLG": "FireRed / LeafGreen, as in the owner's picture (BuildingFrlg + TanobyRuins tiles)",
    "now": "Orchid on dev: Emerald cave rock in a single row (gTileset_TanobyChamber)",
    "A": "A: FRLG's tiles, every colour moved 1:1 onto Emerald colours (Sky Pillar grey, Delta sand and gold), each chamber's own accent",
    "B": "B: the Sealed Chamber's braille blocks + the Delta's frame and floor, in the Delta's sand",
    "C": "C: B + one-cell columns drawn new, a braille tablet in the back wall, building-style shadows (V2)",
    "D": "D: the owner's supplied ruin blocks and stone floor (sheet3), remapped 1:1 to Emerald colours",
}
SEVII_PLAYERS = [(11, 13, 1), (6, 3, 3)]          # by the door facing north; one walking behind a wall, facing east


def frlg_img(ft, frlg, n, players=()):
    w, h, cells = frlg[n]
    im = R.render_blocks(ft, w, h, cells).convert("RGBA")
    for (x, y, f) in players:
        im.alpha_composite(K.player(f), (x * 16, y * 16 - 16))
    return im.convert("RGB")


def main():
    ft, frlg, looks = build()

    # 00: what was compared
    ref = []
    rev = "e397b2d374^"
    cave = R.Tilesets("gTileset_General", "gTileset_Cave")
    for lid, title in (("LAYOUT_SEALED_CHAMBER_OUTER_ROOM", "Sealed Chamber, outer room"),
                       ("LAYOUT_SEALED_CHAMBER_INNER_ROOM", "Sealed Chamber, inner room (braille wall)"),
                       ("LAYOUT_DESERT_RUINS", "Desert Ruins (Island Cave, Ancient Tomb: same map)")):
        _, w, h, b = R.layout(lid, rev)
        ref.append(panel(scaled(R.render_blocks(cave, w, h, b), 2), title, "Emerald, gTileset_Cave (from git)"))
    lay, w, h, b = R.layout("LAYOUT_SKY_PILLAR_1F_CLEAN")
    sp = R.Tilesets(lay["primary_tileset"], lay["secondary_tileset"])
    ref.append(panel(scaled(R.render_blocks(sp, w, h, b), 2), "Sky Pillar 1F", "Emerald, gTileset_Pacifidlog"))
    k0 = looks["now"]["kit"]
    w, h, c = looks["now"]["delta"]["Middle"]
    ref.append(panel(scaled(k0.render(w, h, c), 2), "Tanoby Delta, middle chamber", "Orchid on dev"))
    sh = O.sheet3()
    ref.append(panel(scaled(sh.crop((0, 688, 256, 848)), 3), "Owner's sheet3: teal ruin pieces",
                     "supplied 25 Dec; frame, bar and post used in D"))
    grid(ref, 3).save(os.path.join(HERE, "00_emerald_ruins.png"))

    # 01: the options, Monean Chamber
    n = "Monean"
    ps = [panel(scaled(frlg_img(ft, frlg, n, SEVII_PLAYERS), 3), "FRLG", SUBS["FRLG"])]
    for key in ("now", "A", "B", "C", "D"):
        L = looks[key]
        w, h, c = L["sevii"][n]
        ps.append(panel(scaled(draw(L["kit"], w, h, c, SEVII_PLAYERS), 3), {"now": "Now"}.get(key, key), SUBS[key]))
    grid(ps, 2).save(os.path.join(HERE, "01_options.png"))

    # 02: all seven
    rows = []
    strip = [panel(frlg_img(ft, frlg, m), m) for m in O.CHAMBERS]
    rows.append(panel(hstack(strip), "FRLG", SUBS["FRLG"]))
    for key in ("now", "A", "B", "C", "D"):
        L = looks[key]
        strip = [panel(draw(L["kit"], *L["sevii"][m]), m) for m in O.CHAMBERS]
        rows.append(panel(hstack(strip), {"now": "Now"}.get(key, key), SUBS[key]))
    vstack(rows).save(os.path.join(HERE, "02_all_chambers.png"))

    # 03: Sevii beside the Delta
    rows = []
    for key in ("now", "A", "B", "C", "D"):
        L = looks[key]
        kit = L["kit"]
        sv = panel(scaled(draw(kit, *L["sevii"]["Monean"], SEVII_PLAYERS), 2), "Sevii: Monean Chamber")
        dm = panel(scaled(draw(kit, *L["delta"]["Middle"], [(11, 29, 1)]), 2), "Tanoby Delta: middle chamber")
        others = [panel(draw(kit, *L["delta"][m]), m) for m in ("Time", "Space", "Void", "Heart", "Origin")]
        rows.append(panel(hstack([sv, dm, grid(others, 3, pad=6)]), {"now": "Now"}.get(key, key), SUBS[key]))
    vstack(rows).save(os.path.join(HERE, "03_delta_rooms.png"))

    # 04: new tiles
    crop = (2 * 16, 2 * 16, 13 * 16, 9 * 16)
    v1 = looks["C_V1"]
    v2 = looks["C"]
    b_ = looks["B"]
    a1 = scaled(b_["kit"].render(*b_["sevii"]["Monean"]).crop(crop), 4)
    a2 = scaled(v1["kit"].render(*v1["sevii"]["Monean"]).crop(crop), 4)
    a3 = scaled(v2["kit"].render(*v2["sevii"]["Monean"]).crop(crop), 4)
    w, h, c = looks["now"]["delta"]["Middle"]
    pill = scaled(k0.render(w, h, c).crop((2 * 16, 17 * 16, 8 * 16, 22 * 16)), 4)
    top = hstack([panel(a1, "B: Emerald's pieces only", "halved block ends make one-cell runs pointed"),
                  panel(a2, "C, V1 (first pass)", "straight one-cell column; flat 4 px shadow band and strip"),
                  panel(a3, "C, V2 (perspective pass)", "column lumps, lit lip, joints, round cap; shadow 3 px, 45-degree start"),
                  panel(pill, "Delta pillar (approved)", "the shadow style V2 follows")])
    tab = scaled(v2["kit"].render(*v2["sevii"]["Monean"]).crop((6 * 16, 0, 17 * 16, 3 * 16)), 4)
    sealed_tab = scaled(R.render_blocks(cave, 21, 23, R.layout("LAYOUT_SEALED_CHAMBER_INNER_ROOM", rev)[3])
                        .crop((6 * 16, 2 * 16, 15 * 16, 5 * 16)), 4)
    mid = hstack([panel(sealed_tab, "Sealed Chamber's carved wall", "Emerald"),
                  panel(tab, "C: the tablet in the back wall", "Sealed Chamber pieces, Delta sand")])
    # D: before / after the remap
    sup = looks["D"]["sup"]
    src = sh.crop((96, 704, 224, 832))
    after = src.copy()
    px = after.load()
    for y in range(after.height):
        for x in range(after.width):
            if px[x, y] in O.D_COLOURS:
                px[x, y] = O.D_COLOURS[px[x, y]]
    fsrc = sh.crop((128, 288, 224, 352))
    fafter = fsrc.copy()
    px = fafter.load()
    for y in range(fafter.height):
        for x in range(fafter.width):
            if px[x, y] in O.D_COLOURS:
                px[x, y] = O.D_COLOURS[px[x, y]]
    bot = hstack([panel(scaled(src, 3), "D: supplied blocks", "as cut"),
                  panel(scaled(after, 3), "D: remapped", "1:1 onto vanilla Emerald colours"),
                  panel(scaled(fsrc, 3), "D: supplied floor"), panel(scaled(fafter, 3), "D: remapped")])
    vstack([top, mid, bot]).save(os.path.join(HERE, "04_new_tiles.png"))

    # counts
    res = dict(counts=counts(looks), cells_changed_behaviour_or_collision=check_unchanged(looks),
               d_quadrant_fallbacks=sorted(set(map(str, sup.misses))),
               d_unmapped_colours=sorted(map(str, sup.unmapped([(96, 704, 128, 128), (128, 288, 96, 64)]))),
               d_order_swaps=O.order_kept(O.D_COLOURS), a_stone_order_swaps=None)
    json.dump(res, open(os.path.join(HERE, "counts.json"), "w"), indent=1)
    print(json.dumps(res, indent=1))


if __name__ == "__main__":
    main()
