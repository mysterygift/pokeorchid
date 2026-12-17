"""Sheets for tower_depth.py in mockups/tower_v2/: the tower's and the Changu Gym's real rooms, now and new. Reads only.
usage: .venv/bin/python -B dev_scripts/airport_ops_tileset/tower_depth_mock.py"""
import json
import os
import struct
import subprocess
import sys
import tempfile

from PIL import Image

import base_depth_mock as M
import cargo_depth
import tower_depth as D
from kit import HERE, ROOT
import tsio

OUT = os.path.join(HERE, "mockups", "tower_v2")
OLD = tsio.Pair("primary/general", "secondary/changu_tower")
KITS = {t: {n: [[int(m, 16) & 1023 for m in r.split()] for r in v] for n, v in k.items()}
        for t, k in json.load(open(os.path.join(HERE, "kit.json"))).items()}
KIT = KITS["tower"]


def pictures(new=D.new_set, KIT=KIT):
    """{installed metatile id: its new 16 x 16 picture}"""
    pack, ps = new()
    out = {}
    for x in ps:
        for j, r in enumerate(x.ids):
            for i, m in enumerate(r):
                im = Image.new("RGB", (16, 16))
                pack.draw(im, m, 0, 0)
                if x.name in KIT:
                    out.setdefault(KIT[x.name][j][i], im)
    return pack, out


def layout(name):
    L = next(x for x in json.load(open(os.path.join(ROOT, "data/layouts/layouts.json")))["layouts"] if x.get("name") == name)
    raw = open(os.path.join(ROOT, L["blockdata_filepath"]), "rb").read()
    w = L["width"]
    return [[struct.unpack_from("<H", raw, (y * w + x) * 2)[0] & 1023 for x in range(w)] for y in range(L["height"])]


def both(cells, new, OLD=OLD):
    h, w = len(cells), len(cells[0])
    a, b = Image.new("RGB", (w * 16, h * 16)), Image.new("RGB", (w * 16, h * 16))
    for y in range(h):
        for x in range(w):
            OLD.render_meta(a, cells[y][x], x * 16, y * 16)
            if cells[y][x] in new:
                b.paste(new[cells[y][x]], (x * 16, y * 16))
            else:
                OLD.render_meta(b, cells[y][x], x * 16, y * 16)
    return a, b


if __name__ == "__main__":
    os.makedirs(OUT, exist_ok=True)
    base_pieces, base_old = M.pieces(), M.old_piece
    pack, new = pictures()
    print("tiles", len(pack.tiles), "metatiles", len(pack.metas), "clashes", len(pack.clash))
    for c in pack.clash[:20]:
        print("  ", c)
    hall = layout("ChanguAirport_Tower_Layout")
    a, _ = both(hall, new)
    for x, y in D.SHADE_FIX["ChanguAirport_Tower_Layout"]:
        assert hall[y][x] == KIT["lino"][0][0]
        hall[y][x] = KIT["lino, shade"][0][0]
    _, b = both(hall, new)
    doors = [("Hall lift", (9, 20, 5, 3)), ("Hall stairs", (16, 20, 5, 3)), ("Cab lift", (14, 0, 5, 4)), ("Cab stairs", (17, 0, 5, 4))]
    doors = [(n, a.crop((x * 16, y * 16, (x + w) * 16, (y + h) * 16)), b.crop((x * 16, y * 16, (x + w) * 16, (y + h) * 16)))
             for n, (x, y, w, h) in doors]
    M.board("Control tower: the cab and the entrance hall", "The real map.", [("Now", a), ("New", b)], 2, os.path.join(OUT, "1_tower.png"))
    a, b = both(layout("ChanguAirport_TowerFloors_Layout"), new)
    M.board("Control tower: floors 2 to 8", "The real map.", [("Now", a), ("New", b)], 1, os.path.join(OUT, "2_floors.png"))
    with tempfile.TemporaryDirectory() as d:                                     # the Gym has a kit.py of its own: ask it
        atlas = Image.new("RGB", ((max(new) - 511) * 16, 16), (255, 0, 255))
        for m, im in new.items():
            atlas.paste(im, ((m - 512) * 16, 0))
        atlas.save(os.path.join(d, "atlas.png"))
        subprocess.run([sys.executable, "-W", "ignore", "-B", os.path.join(ROOT, "dev_scripts/changu_gym/depth_mock.py"), d,
                        os.path.join(d, "atlas.png")], check=True)
        pics = []
        for f in range(1, 7):
            pics += [("%dF now" % f, Image.open(os.path.join(d, "gym%d_now.png" % f)).copy()),
                     ("%dF new" % f, Image.open(os.path.join(d, "gym%d_new.png" % f)).copy())]
    w = max(i.width for _, i in pics)
    col = Image.new("RGB", (w * 4 + 48, sum(max(pics[k][1].height, pics[k + 2][1].height) + 14 for k in (0, 4, 8))), (32, 32, 42))
    y = 0
    for k in (0, 4, 8):
        for q in range(4):
            col.paste(pics[k + q][1], (q * (w + 16), y))
        y += max(pics[k][1].height, pics[k + 2][1].height) + 14
    M.board("Changu Gym with the same pieces", "1F and 2F, 3F and 4F, 5F and 6F. Each floor: now, then new.", [("", col)], 1,
            os.path.join(OUT, "3_changu_gym.png"))
    pack, new = pictures(cargo_depth.new_set, KITS["cargo"])
    print("cargo: tiles", len(pack.tiles), "metatiles", len(pack.metas), "clashes", len(pack.clash))
    for c in pack.clash[:20]:
        print("  ", c)
    a, b = both(layout("ChanguAirport_Cargo_Layout"), new, tsio.Pair("primary/general", "secondary/changu_cargo"))
    M.board("Changu warehouse with the base's props", "The real map.", [("Now", a), ("New", b)], 3, os.path.join(OUT, "4_warehouse.png"))
    names = ["console l", "console radar", "console list", "console map", "console strips", "console radio", "console r", "console back m", "radar table",
             "rack a", "rack b", "filing cabinet", "weather post", "water cooler", "binoculars", "chair up", "chair down", "chair left", "chair right",
             "bookshelf", "coffee bar", "front desk", "sofa", "plant", "model plane", "lift, shut", "stairs up", "stairs down", "wall screen", "strip board", "clocks"]
    _, new = pictures()

    def pic(n, fresh):
        r = KIT[n]
        im = Image.new("RGB", (len(r[0]) * 16, len(r) * 16))
        for j, q in enumerate(r):
            for i, m in enumerate(q):
                im.paste(new[m], (i * 16, j * 16)) if fresh else OLD.render_meta(im, m, i * 16, j * 16)
        return im
    M.old_piece, M.new_piece = lambda n: pic(n, False), lambda n, _: pic(n, True)
    M.pair_sheet(names, {n: None for n in names}, os.path.join(OUT, "5_pieces.png"))
    # every kind of doorway close up
    i, j = dict(pics)["2F now"], dict(pics)["2F new"]
    for n, box in (("Gym pass door", (240, 108, 320, 156)), ("Gym way through", (0, 108, 128, 156))):
        doors.append((n, i.crop(box), j.crop(box)))
    P, row = base_pieces, ["base wall, light", "blast door, shut", "base wall, plain", "blast door, open", "base wall, slats"]
    im = [Image.new("RGB", (144, 48)), M.floor(144, 48, set(), "grey")]
    x = 0
    for n in row:
        o, f = base_old(n), M.rgb(P[n], "grey")
        im[0].paste(o, (x, 0)), im[1].paste(f, (x, 0))
        x += f.width
    for x in range(0, 144, 16):
        M.OLD.render_meta(im[0], KITS["base"]["plates"][0][0], x, 32)
    doors.append(("Hideout doors", *im))
    cells, z = [], 4
    sheet = Image.new("RGB", (1370, 1260), (32, 32, 44))
    d = M.ImageDraw.Draw(sheet)
    d.text((18, 10), "Doorways against the walls beside them: now, then new", fill=(240, 240, 240), font=M.font(24))
    y = 56
    for k in range(0, len(doors), 2):
        x, deep = 18, 0
        for n, o, f in doors[k:k + 2]:
            q = 4 if o.width < 100 else 2 if k + 2 < len(doors) else 4
            d.text((x, y), n, fill=(248, 216, 120), font=M.font(16))
            for t in (o, f):
                sheet.paste(t.resize((t.width * q, t.height * q), 0), (x, y + 24))
                x += t.width * q + 8
            x += 14
            deep = max(deep, o.height * q)
        y += deep + 42
    sheet.crop((0, 0, 1370, y)).save(os.path.join(OUT, "6_doorways.png"))
    # the racks, in the row they stand in on 8F
    r = [q[0:5] for q in layout("ChanguAirport_TowerFloors_Layout")[5:9]]
    a, b = both(r, new)
    M.board("Racks A and B", "8F of the tower. Your faces on the new cabinet's box.", [("Now", a), ("New", b)], 8, os.path.join(OUT, "7_racks.png"))
