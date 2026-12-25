"""Before/after sheets for the owner. Writes into mockups/ (or the folder given). Changes nothing in the game.

    .venv/bin/python -B dev_scripts/night_safari/mockups.py [outdir] [MapName ...]
"""
import os
import subprocess
import sys

from PIL import Image, ImageDraw, ImageFont

import art
import art_v2
import maps
import ns

BUILD = {"1": art.build, "2": art_v2.build}.get(os.environ.get("NS_V2", ""), art_v2.chosen)   # default: the picks

HERE = os.path.dirname(os.path.abspath(__file__))
LAYOUT = {"Plaza": "PLAZA", "Riverbank": "RIVERBANK_TRAIL", "Rainforest": "RAINFOREST_TRAIL",
          "Grassland": "GRASSLAND_TRAIL", "Ridge": "RIDGE_TRAIL", "Grove": "SMUGGLERS_GROVE"}
MARK = {"npc": ((70, 110, 230), "N"), "item": ((220, 60, 60), "I"), "hidden": ((230, 150, 40), "h"),
        "drop": ((250, 210, 40), "T"), "warp": ((255, 255, 255), "W"), "berry": ((200, 60, 150), "b"),
        "story": ((40, 40, 40), "!"), "rare": ((160, 60, 220), "R")}


def font(n):
    for f in ("/System/Library/Fonts/Supplemental/Arial Bold.ttf", "/System/Library/Fonts/Helvetica.ttc"):
        if os.path.exists(f):
            return ImageFont.truetype(f, n)
    return ImageFont.load_default()


def before(name, out):
    path = os.path.join(out, "before_%s.png" % name)
    subprocess.run([sys.executable, "-B", os.path.join(ns.ROOT, "dev_scripts/train_ui/render_layout.py"), "layout",
                    "LAYOUT_NIGHT_SAFARI_" + LAYOUT[name], path], check=True, capture_output=True)
    return Image.open(path).convert("RGBA")


def dusk(im):
    """a rough idea of the night tint (the game blends towards its night colour; lamps glow)"""
    px = im.load()
    out = im.copy(); po = out.load()
    for y in range(im.height):
        for x in range(im.width):
            r, g, b_, a = px[x, y]
            po[x, y] = (int(r * .45 + 10), int(g * .45 + 14), int(b_ * .55 + 40), a)
    return out


def after(b, marks=True):
    cells = b.cells()
    im = ns.render(cells)
    d = ImageDraw.Draw(im)
    f = font(9)
    if marks:
        for (x, y, kind, label) in getattr(b, "marks", []):
            col, ch = MARK[kind]
            cx, cy = x * 16 + 8, y * 16 + 8
            d.ellipse((cx - 6, cy - 6, cx + 6, cy + 6), fill=col + (230,), outline=(20, 20, 20, 255))
            d.text((cx - 3, cy - 6), ch, fill=(0, 0, 0, 255) if kind in ("drop", "warp") else (255, 255, 255, 255),
                   font=f)
    return im, cells


def check(b, cells):
    """every start (edges, doors, drop points) must reach the others"""
    starts = getattr(b, "starts", [])
    if not starts:
        return []
    seen = ns.reach(cells, starts[0], b)
    return [s for s in starts[1:] if s not in seen]


def side_by_side(name, bim, aim, out, scale=2):
    f = font(22); fs = font(15)
    pad = 20
    W = (bim.width + aim.width) * scale + pad * 3
    H = max(bim.height, aim.height) * scale + 70
    sheet = Image.new("RGB", (W, H), (28, 30, 38))
    d = ImageDraw.Draw(sheet)
    d.text((pad, 10), "%s: BEFORE" % name, fill=(230, 230, 230), font=f)
    d.text((pad * 2 + bim.width * scale, 10), "AFTER (round 1)", fill=(250, 220, 120), font=f)
    sheet.paste(bim.resize((bim.width * scale, bim.height * scale), Image.NEAREST), (pad, 50))
    sheet.paste(aim.resize((aim.width * scale, aim.height * scale), Image.NEAREST),
                (pad * 2 + bim.width * scale, 50))
    sheet.save(os.path.join(out, "%s.png" % name))


def main():
    out = sys.argv[1] if len(sys.argv) > 1 and not sys.argv[1] in maps.MAPS else os.path.join(HERE, "mockups")
    names = [a for a in sys.argv[1:] if a in maps.MAPS] or list(maps.MAPS)
    os.makedirs(out, exist_ok=True)
    BUILD()
    for name in names:
        b = maps.MAPS[name]()
        aim, cells = after(b)
        bad = check(b, cells)
        print(name, "%dx%d" % (b.w, b.h), "unreachable:", bad)
        side_by_side(name, before(name, out), aim, out)
        after(b, marks=False)[0].save(os.path.join(out, "after_%s.png" % name))
        dusk(after(b, marks=False)[0]).save(os.path.join(out, "dusk_%s.png" % name))



def night(b):
    """the map at night: everything dims towards blue, except lamp glass, which turns lamp-yellow"""
    day = ns.render(b.cells())
    saved = {k: v for k, v in ns.NEW.items()}
    glow = art.P11[0]
    for name in ("lamp_head",):
        im = ns.NEW[name].copy(); px = im.load()
        for y in range(16):
            for x in range(16):
                r, g, bb, a = px[x, y]
                if a and (r, g, bb) in (art.P11[5], art.P11[6]):
                    px[x, y] = glow + (255,)
        ns.NEW[name] = im
    ns._IMG.clear()
    lit = ns.render(b.cells())
    ns.NEW.update(saved)
    out = dusk(day)
    po, pl, pd = out.load(), lit.load(), day.load()
    for y in range(day.height):
        for x in range(day.width):
            if pl[x, y] != pd[x, y]:
                po[x, y] = pl[x, y]
    # a soft pool of light round each lamp
    from PIL import ImageDraw
    halo = Image.new("RGBA", out.size, (0, 0, 0, 0))
    d = ImageDraw.Draw(halo)
    for (x, y), n in b.notes.items():
        if n == "lamp":
            cx, cy = x * 16 + 8, y * 16
            d.ellipse((cx - 22, cy - 14, cx + 22, cy + 22), fill=(255, 210, 90, 40))
    out.alpha_composite(halo)
    return out


def pieces(out):
    """the new pieces at 4x on grass, with the borrowed ones beside them"""
    BUILD()
    grass = ns.meta_rgba("g", 0x001)
    rock = ns.meta_rgba("g", 0x071)
    groups = [
        ("Tram road (asphalt, stone kerb)", [["road_nw", "road_n", "road_n", "road_ne"],
                                             ["road_w", "road_m", "road_m", "road_e"],
                                             ["road_sw", "road_s", "road_s", "road_se"]]),
        ("Road inner corners", [["road_inw", "road_ine"], ["road_isw", "road_ise"]]),
        ("Park lamp", [["lamp_head"], ["lamp_post"]]),
        ("Berry feeder: empty, stocked", [["feeder_top", None, "feeder_top_full"], ["feeder_post", None, "feeder_post"]]),
        ("Swaying bridge E-W with its summit landings", [["bridge_land_w", "bridge_ew", "bridge_ew", "bridge_land_e"],
                                                  [None, "bridge_ew_below", "bridge_ew_below", None]]),
        ("Swaying bridge N-S", [["bridge_ns"], ["bridge_ns"]]),
        ("Parked safari tram", [["tram_%d_0" % i for i in range(5)], ["tram_%d_1" % i for i in range(5)]]),
    ]
    S = 4
    f = font(18)
    W = 1500
    rows_h = []
    y = 20
    sheet = Image.new("RGB", (W, 1200), (28, 30, 38))
    d = ImageDraw.Draw(sheet)
    x = 20
    rowh = 0
    for title, cells in groups:
        w = len(cells[0]) * 16 * S; h = len(cells) * 16 * S
        if x + w > W - 20:
            x = 20; y += rowh + 50; rowh = 0
        d.text((x, y), title, fill=(240, 220, 140), font=f)
        for j, row in enumerate(cells):
            for i, n in enumerate(row):
                c = Image.new("RGBA", (16, 16))
                c.alpha_composite(rock if n and n.startswith("bridge_land") else grass)
                if n:
                    if n.startswith("road_"):
                        c = ns.NEW[n].copy()
                    else:
                        c.alpha_composite(ns.NEW[n])
                sheet.paste(c.resize((16 * S, 16 * S), Image.NEAREST), (x + i * 16 * S, y + 28 + j * 16 * S))
        x += w + 40; rowh = max(rowh, h + 28)
    y += rowh + 60
    # borrowed pieces
    d.text((20, y), "Borrowed, unchanged: Tosa Reserve shelter (tram stop), trail map, boardwalks, logs, stumps, "
                    "toadstools, lilies, reeds; Battle Garden willows and orchid beds; General's hills, waterfall, "
                    "jungle canopy, ledges", fill=(200, 200, 210), font=font(15))
    y += 30
    b = ns.Board(30, 6)
    from kit import shelter, trailmap, boardwalk_ew, willow, log, stump, toadstools, reeds, lotus, lily
    b.rect("ground", 17, 0, 29, 5, "water")
    shelter(b, 0, 1); trailmap(b, 6, 2); log(b, 9, 3, 3, True); stump(b, 13, 3); toadstools(b, 14, 3)
    for xx in range(8, 15, 2):
        b.veg[5][xx] = "orchid"
    boardwalk_ew(b, 17, 22, 2); willow(b, 24, 1); reeds(b, 18, 4); lotus(b, 21, 4); lily(b, 28, 4)
    im = ns.render(b.cells(), 2)
    sheet.paste(im, (20, y + 10))
    sheet = sheet.crop((0, 0, W, y + 20 + im.height))
    sheet.save(os.path.join(out, "pieces.png"))


def all_sheets(out):
    main_out = out
    BUILD()
    pieces(main_out)
    for n in maps.MAPS:
        night(maps.MAPS[n]()).save(os.path.join(main_out, "night_%s.png" % n))


if __name__ == "__main__":
    main()
    all_sheets(sys.argv[1] if len(sys.argv) > 1 and sys.argv[1] not in maps.MAPS else os.path.join(HERE, "mockups"))
