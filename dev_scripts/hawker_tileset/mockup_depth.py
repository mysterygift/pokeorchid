"""Before/after sheets for art_depth.py: the first version beside the redraw. Writes only to ./out.

Every tile shown is rendered from packed tiles, so palettes and tile counts are the real ones."""
import os
import sys

from PIL import Image, ImageDraw, ImageFont

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import kit                                                            # noqa: E402
import export_tileset as E                                            # noqa: E402

BG, FG, DIM = (32, 32, 44), (232, 232, 232), (160, 160, 176)
LABELS = [m.label for m in E.DEFS]
OUT = os.path.join(kit.HERE, "out")


def font(n):
    return ImageFont.load_default(size=n)


def grid_image(packed, rows):
    """rows of labels (None = black) -> 1x image"""
    bank, data, _ = packed
    im = Image.new("RGB", (16 * len(rows[0]), 16 * len(rows)))
    for y, row in enumerate(rows):
        for x, lab in enumerate(row):
            if lab:
                im.paste(kit.render_metatile(bank, data[LABELS.index(lab)]).convert("RGB"), (x * 16, y * 16))
    return im


def person(im, frame, x, y, png="brendan/walking.png", pal="brendan.pal", hflip=False):
    s = kit.sprite(E.people + png, E.pals + pal, frame, hflip=hflip)
    im.paste(s, (x * 16, y * 16 - 16), s)


def hall(packed, npcs=True):
    grid, _ = E.build_map(LABELS)
    im = E.render_map(packed[0], packed[1], grid, npcs=npcs, border=6)
    return im.crop((96, 96, im.width - 96, im.height - 96)).convert("RGB")


SEATS = [["Floor", "Stool", "Stool", "Stool", "Floor", "Stool_Teal", "Floor", "Stool"],
         ["Floor", "LongTable_L_Meal", "LongTable_M_Laksa", "LongTable_R_Chope", "Stool_Teal", "Table_Meal", "Stool_Teal", "Table_Laksa"],
         ["Floor", "Stool", "Floor", "Stool", "Floor", "Stool_Teal", "Floor", "Stool"],
         ["TrayReturn_Top_Floor", "Floor", "Floor", "RoofPillar_Top", "Floor", "Floor", "Floor", "Table"],
         ["TrayReturn_Base", "Bin", "PottedPalm", "RoofPillar_Base", "Edge_S_Rail", "Edge_S_Rail", "Basin", "Table_Chope"]]


def stall_rows(n):
    wall = f"BackWall_{n}" if f"BackWall_{n}" in LABELS else "BackWall_Bowls"
    return [[f"Sign_{n}_L", f"Sign_{n}_M", f"Sign_{n}_R"], [wall, "BackWall_Menu", "BackWall_Utensils"],
            [f"Kit_{n}_L", "KitchenFloor", f"Kit_{n}_R"], [f"Counter_{n}_L", f"Counter_{n}_Mid", f"Counter_{n}_R"]]


def columns(title, sub, cells, scale, names=("BEFORE", "AFTER")):
    """rows of [before, after] 1x images with a caption each"""
    gap, head, cap = 14, 64, 22
    cw = [max(r[1][i].width for r in cells) * scale for i in range(len(names))]
    h = head + 26 + sum(r[1][0].height * scale + cap + gap for r in cells)
    im = Image.new("RGB", (sum(cw) + (len(names) + 1) * gap, h), BG)
    d = ImageDraw.Draw(im)
    d.text((gap, 8), title, fill=FG, font=font(24)), d.text((gap, 38), sub, fill=DIM, font=font(14))
    y = head
    for i in range(len(names)):
        d.text((gap + sum(cw[:i]) + gap * i, y), names[i], fill=(248, 216, 120), font=font(16))
    y += 26
    for caption, ims in cells:
        if caption:
            d.text((gap, y), caption, fill=FG, font=font(14))
        y += cap
        for i, one in enumerate(ims):
            im.paste(kit.up(one, scale), (gap + sum(cw[:i]) + gap * i, y))
        y += ims[0].height * scale + gap
    return im


if __name__ == "__main__":
    os.makedirs(OUT, exist_ok=True)
    packs = [kit.pack(E.metatile_defs()), kit.pack(E.DEFS)]
    for name, p in zip(("before", "after"), packs):
        assert p[2] == packs[0][2] and len(p[1]) == len(packs[0][1])
        print(f"{name:7s} tiles {len(p[0].tiles)} of 512, metatiles {len(p[1])}; free {512 - len(p[0].tiles)}")
    same = [l for i, l in enumerate(LABELS) if l.startswith(("Sign", "BackWall_Menu", "Pillar", "Floor", "Walkway"))
            and kit.render_metatile(packs[0][0], packs[0][1][i]).tobytes() != kit.render_metatile(packs[1][0], packs[1][1][i]).tobytes()]
    print("signs, menus, pillars or floors changed:", same or "none")

    columns("The whole hall", "the real map, rendered from packed tiles, 3x", [("", [hall(p) for p in packs])], 3).save(
        os.path.join(OUT, "mockup_0_hall.png"))

    def seats(p):
        im = grid_image(p, SEATS)
        person(im, 0, 4, 2), person(im, 1, 2, 2, "gentleman.png", "npc_3.pal")
        return im
    columns("Seating and utilities", "real floor tiles, player for scale, 4x", [("", [seats(p) for p in packs])], 4).save(
        os.path.join(OUT, "mockup_1_furniture.png"))
    cooks = {n: c for n, c in zip(E.TOP_STALLS + E.WEST_STALLS + E.EAST_STALLS, E.NPCS[:8])}
    names = [s["name"] for s in E.art_stalls.STALLS]
    for k in (0, 4):
        cells = []
        for n in names[k:k + 4]:
            ims = []
            for p in packs:
                im = grid_image(p, stall_rows(n) + [["Walkway_ShadeN"] * 3])
                png, pal = cooks[n][:2]
                person(im, 0, 1, 2, png, pal)
                if n in ("Curry", "Satay"):
                    person(im, 1, 1, 4)
                ims.append(im)
            cells.append((n, ims))
        columns("Stalls", "signs, menu boards and floors unchanged, 5x", cells, 5).save(
            os.path.join(OUT, f"mockup_{2 + k // 4}_stalls.png"))
