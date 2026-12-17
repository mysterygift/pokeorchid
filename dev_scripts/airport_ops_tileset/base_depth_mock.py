"""Sheets for base_depth.py: each piece before and after, the hideout's first floor before and after, and a tile count.
Reads the installed tileset and map; writes only PNGs in mockups/base_v2/.
usage: .venv/bin/python -B dev_scripts/airport_ops_tileset/base_depth_mock.py"""
import json
import os
import struct

from PIL import Image, ImageDraw, ImageFont

import base_depth as B
import sets
import tower_depth as T
from kit import HERE, HIDDEN, ROOT, Art, Pack, Piece

OUT = os.path.join(HERE, "mockups", "base_v2")
OLD = B.tsio.Pair("primary/general", "secondary/changu_base")
KIT = {n: [[int(m, 16) & 1023 for m in r.split()] for r in v]
       for n, v in json.load(open(os.path.join(HERE, "kit.json")))["base"].items()}
FAC = B.FAC


def cabinet(a, b):
    return B.lift(FAC, [[a], [b]])


NAVY = {T.NV: B.NV}                                                          # the tower's turning chairs, in the same red


def pieces(edge=B.steel_edge):
    """{name in kit.json: art}. edge: steel_edge (V2, the owner's pick) or rock_edge (V1)"""
    P = {"plates": B.plates(), "grating": B.grating(), "hazard edge": B.hazard_edge(), "cables": B.cables()}
    for k in ("plain", "light", "pipes", "slats", "rock"):
        P["base wall, " + k] = B.wall(k)
    P.update({"blast door, shut": B.blast_door(), "blast door, open": B.blast_door(True), "ladder": B.ladder(),
              "generator": B.generator(), "holding tank": B.tank(), "planning table": B.war_table(), "vault": B.vault(),
              "warp pad": B.warp_pad(), "base lockers": B.lockers(), "base drum, blue": B.drum(), "base drum, orange": B.drum("orange"),
              "base carton": B.CARTON, "base open carton": B.OPEN, "base carton pile": B.carton_pile(),
              "base pallet": B.pallet(), "base loaded pallet": B.loaded_pallet(), "base big crate": B.big_crate(),
              "base racking a": B.racking(), "base Pokémon carrier": B.carrier(), "base sacks": B.sacks(),
              "base rack a": B.rack("a"), "base rack b": B.rack("b"),
              "base filing cabinet": cabinet(562, 570), "base bin": B.lift(FAC, [[644]])})
    for k in ("h", "post", "v", "gate", "tl", "tr", "bl", "br"):
        P["base mesh " + k] = B.mesh(k)
    for k in ("l", "radar", "list", "map", "radio", "r"):
        P["base console " + k] = B.console(k)
    for k in ("up", "down", "left", "right"):
        P["base chair " + k] = B.recolour(T.chair(k), NAVY)
    for k in ("l", "r", "b", "bl", "br", "tl", "tr"):
        P["base edge " + k] = edge(k)
    P["base floor hatch, shut"] = B.floor_hatch()
    return P


def rgb(a, look, under=None):
    """Art -> image, floor roles coloured in"""
    role = dict(zip((B.F0, B.F1, B.F2, B.E0, B.E1, B.E2), B.FLOORS[look]))
    im = under or Image.new("RGB", (a.w, a.h))
    px = im.load()
    for y in range(a.h):
        for x in range(a.w):
            c = a.px[y][x]
            if c is not None:
                px[x, y] = role.get(c, c) if isinstance(c, str) else c
    return im


def floor(w, h, shade, look):
    """plates, any 8 px quarter in `shade` in its shaded colours"""
    lit, dark, a = B.plates(), B.plates(True), Art(w, h)
    for y in range(h):
        for x in range(w):
            a.px[y][x] = (dark if (x // 8, y // 8) in shade else lit).px[y % 16][x % 16]
    return rgb(a, look)


def shadow(cx, cy, w, h):
    """vanilla's floor shade: half a cell to the right and half a cell below, set in by half a cell"""
    x0, y0, x1, y1 = cx * 2, cy * 2, (cx + w) * 2, (cy + h) * 2
    return {(x1, y) for y in range(y1 - 1 if h == 1 else y1 - 2, y1 + 1)} | {(x, y1) for x in range(x0 + 1, x1 + 1)}


FLAT = ("plates", "warp pad", "base mesh", "base chair", "base wall", "base edge", "base floor hatch", "blast", "base bin", "grating", "hazard", "cables", "ladder")


def room(look, P, people=True):
    L = next(x for x in json.load(open(os.path.join(ROOT, "data/layouts/layouts.json")))["layouts"] if x.get("name") == "ChanguAirport_HiddenBase_Layout")
    raw = open(os.path.join(ROOT, L["blockdata_filepath"]), "rb").read()
    w, h = L["width"], L["height"]
    cell = [[struct.unpack_from("<H", raw, (y * w + x) * 2)[0] & 1023 for x in range(w)] for y in range(h)]
    at = {}
    for n, ids in KIT.items():
        for j, r in enumerate(ids):
            for i, m in enumerate(r):
                at.setdefault(m, (n.split(" | ")[0], i, j, n))
    before = Image.new("RGB", (w * 16, h * 16))
    for y in range(h):
        for x in range(w):
            OLD.render_meta(before, cell[y][x], x * 16, y * 16)
    put, shade = [], {(x, y) for x in range(w * 2) for y in (4, 5)}
    for y in range(h):
        for x in range(w):
            n, i, j, full = at[cell[y][x]]
            if (i, j) == (0, 0) and n != "plates":
                a = P[n]
                put.append((x, y, a))
                if not n.startswith(FLAT) and (a.w, a.h) != (16, 16):
                    shade |= shadow(x, y, a.w // 16, a.h // 16)
    im = floor(w * 16, h * 16, shade, look)
    wall, lay = B.wall(), []
    for x in range(w):
        lay.append((x, 0, wall))
    for x, y, a in lay + sorted(put, key=lambda p: p[1]):
        im.paste(rgb(a, look, im.crop((x * 16, y * 16, x * 16 + a.w, y * 16 + a.h))), (x * 16, y * 16))
    if people:
        import re
        j = json.load(open(os.path.join(ROOT, "data/maps/ChanguAirport_HiddenBase/map.json")))
        for pic in (before, im):
            for o in sorted(j["object_events"], key=lambda o: o["y"]):
                n = {"AQUA_MEMBER_M": "team_aqua/aqua_member_m", "AQUA_MEMBER_F": "team_aqua/aqua_member_f",
                     "CONSTRUCTION_WORKER": "construction_worker"}[o["graphics_id"].replace("OBJ_EVENT_GFX_", "")]
                f = next((p for p in (os.path.join(ROOT, "graphics/object_events/pics/people", n + ".png"),) if os.path.exists(p)), None)
                if f:
                    s = Image.open(f)
                    s = s.crop((0, 0, 16, 32))
                    m = Image.new("L", s.size)
                    m.putdata([255 if v else 0 for v in s.getdata()])
                    pic.paste(s.convert("RGB"), (o["x"] * 16, o["y"] * 16 - 16), m)
    return before, im


SCENE = [  # a machine room to show the pieces the first floor has no room for: name, x, y
    ("generator", 2, 2), ("generator", 5, 2), ("holding tank", 8, 1), ("vault", 14, 1),
    ("planning table", 10, 6), ("base big crate", 2, 7), ("base carton pile", 4, 7), ("base racking a", 14, 6), ("warp pad", 7, 7),
    ("base chair right", 9, 6), ("base chair left", 13, 6), ("base chair up", 11, 8), ("base floor hatch, shut", 7, 9), ("base sacks", 12, 3), ("base drum, blue", 14, 3), ("base drum, orange", 15, 3)]


def scene(look, P):
    """17 x 11 with walls on all sides. Returns (now, new)"""
    w, h = 17, 11
    shade = {(x, y) for x in range(2, 32) for y in (4, 5)} | {(2, y) for y in range(4, 22)} | {(3, y) for y in range(4, 22)}
    for n, x, y in SCENE:
        a = P[n]
        if (a.w, a.h) != (16, 16):
            shade |= shadow(x, y, a.w // 16, a.h // 16)
    new = floor(w * 16, h * 16, shade, look)
    now = Image.new("RGB", (w * 16, h * 16))

    def old(n, x, y):
        for j, r in enumerate(KIT[n]):
            for i, m in enumerate(r):
                OLD.render_meta(now, m, (x + i) * 16, (y + j) * 16)

    def fresh(a, x, y):
        new.paste(rgb(a, look, new.crop((x * 16, y * 16, x * 16 + a.w, y * 16 + a.h))), (x * 16, y * 16))
    kinds = ["plain"] * w
    kinds[1], kinds[4], kinds[7], kinds[10:14] = "pipes", "light", "slats", ["rock l", "rock", "rock", "rock r"]
    for y in range(h):
        for x in range(w):
            old("plates", x, y)
    for x in range(1, w - 1):
        old("base wall, " + kinds[x][:5].replace("rock ", "rock"), x, 0), fresh(B.wall(kinds[x]), x, 0)
    for n, x, y in [("t" + k, x, 0) for k, x in (("l", 0), ("r", w - 1))] + [(k, x, y) for y in range(2, h - 1) for k, x in (("l", 0), ("r", w - 1))] \
            + [("bl" if x == 0 else "br" if x == w - 1 else "b", x, h - 1) for x in range(w)]:
        old("base edge " + n, x, y), fresh(P["base edge " + n], x, y)
    for x in (4, 5, 6):
        old("hazard edge", x, 5), fresh(P["hazard edge"], x, 5)
    for n, x, y in sorted(SCENE, key=lambda s: s[2]):
        old(n + " | wall" if y == 1 and n + " | wall" in KIT else n, x, y), fresh(P[n], x, y)
    return now, new


def font(n):
    return ImageFont.load_default(size=n)


def old_piece(n):
    ids = KIT[n]
    im = Image.new("RGB", (16 * len(ids[0]), 16 * len(ids)))
    for j, r in enumerate(ids):
        for i, m in enumerate(r):
            OLD.render_meta(im, m, i * 16, j * 16)
    return im


def new_piece(n, a, look="grey"):
    """on a patch of floor with its shade"""
    im = floor(a.w, a.h, set(), look)
    return rgb(a, look, im)


def pair_sheet(names, P, path, scale=4, width=1500):
    bg, fg, dim = (32, 32, 44), (232, 232, 232), (150, 150, 170)
    items = [(n, old_piece(n), new_piece(n, P[n])) for n in names]
    x = y = 14
    y += 30
    rowh, pos = 0, []
    for n, o, a in items:
        w = (o.width + a.width) * scale + 8
        w = max(w, 110)
        if x + w > width:
            x, y, rowh = 14, y + rowh + 34, 0
        pos.append((x, y))
        x += w + 26
        rowh = max(rowh, a.height * scale)
    im = Image.new("RGB", (width, y + rowh + 34), bg)
    d = ImageDraw.Draw(im)
    d.text((14, 8), "Each pair: now, then new", fill=fg, font=font(20))
    for (n, o, a), (x, y) in zip(items, pos):
        im.paste(o.resize((o.width * scale, o.height * scale), 0), (x, y))
        im.paste(a.resize((a.width * scale, a.height * scale), 0), (x + o.width * scale + 8, y))
        d.text((x, y + a.height * scale + 4), n.replace("base ", "").replace("Pokémon ", ""), fill=dim, font=font(13))
    im.save(path)


def vanilla(name, box):
    """a piece of a vanilla room, drawn from the tilesets still in the game (layouts read from before they were deleted)"""
    import subprocess
    sha = "1d1d50b3a2^:"

    def git(f):
        return subprocess.run(["git", "show", sha + f], capture_output=True, cwd=ROOT, check=True).stdout
    L = next(x for x in json.loads(git("data/layouts/layouts.json"))["layouts"] if x.get("name") == name)
    pair = FAC if L["secondary_tileset"] == "gTileset_Facility" else B.BIKE
    raw, w = git(L["blockdata_filepath"]), L["width"]
    x0, y0, cw, ch = box
    im = Image.new("RGB", (cw * 16, ch * 16))
    for y in range(ch):
        for x in range(cw):
            pair.render_meta(im, struct.unpack_from("<H", raw, ((y0 + y) * w + x0 + x) * 2)[0] & 1023, x * 16, y * 16)
    return im


def board(title, sub, cells, scale, path, across=True):
    """labelled pictures side by side (or stacked)"""
    bg, fg, dim = (32, 32, 44), (240, 240, 240), (160, 160, 180)
    ims = [(t, i.resize((i.width * scale, i.height * scale), 0)) for t, i in cells]
    gap, head, cap = 18, 70, 26
    if across:
        w, h = sum(i.width for _, i in ims) + gap * (len(ims) + 1), head + cap + max(i.height for _, i in ims) + gap
    else:
        w, h = max(i.width for _, i in ims) + 2 * gap, head + sum(i.height + cap + gap for _, i in ims)
    im = Image.new("RGB", (w, h), bg)
    d = ImageDraw.Draw(im)
    d.text((gap, 10), title, fill=fg, font=font(24)), d.text((gap, 42), sub, fill=dim, font=font(14))
    x, y = gap, head
    for t, i in ims:
        d.text((x, y), t, fill=(248, 216, 120), font=font(16))
        im.paste(i, (x, y + cap))
        x, y = (x + i.width + gap, y) if across else (x, y + i.height + cap + gap)
    im.save(path)


def generator_board(P):
    cell = []
    for tag, now in (("Now", True), ("New", False)):
        im = floor(64, 48, shadow(0, 0, 3, 2) if not now else set(), "grey")
        if now:
            for y in range(3):
                for x in range(4):
                    OLD.render_meta(im, KIT["plates"][0][0], x * 16, y * 16)
            im.paste(old_piece("generator"), (0, 0))
        else:
            im.paste(rgb(P["generator"], "grey", im.crop((0, 0, 48, 32))), (0, 0))
        cell.append((tag, im))
    cell.append(("Vanilla: Aqua Hideout", vanilla("AquaHideout_B1F_Layout", (28, 6, 5, 6)).crop((8, 0, 80, 96))))
    cell.append(("Vanilla: New Mauville", vanilla("NewMauville_Inside_Layout", (32, 1, 4, 4))))
    board("Generator", "Same 3 x 2 cells. The vanilla machines are there to compare the style.", cell, 6, os.path.join(OUT, "1_generator.png"))


def new_set(edge=B.steel_edge):
    """(pack, pieces) like sets.base(), with the new drawings. Last come the cells the old set has no name for: the floor in shade
    and the rock where it meets a panel. The crates carried over from the old map keep their art, in palette 12"""
    p, out, P = Pack({**B.palettes(), 12: HIDDEN[7]}), [], pieces(edge)
    p.pals[9] = [B.F0, B.F1, B.F2, B.E0, B.E1, B.E2] + p.pals[9][6:]
    for x in sets.base()[1]:
        n = x.name.split(" | ")[0]
        if n in P:
            assert (P[n].w, P[n].h) == (x.art.w, x.art.h), n
            x.art = P[n]
        elif "crate" not in n:
            print("not redrawn:", n)
        p.add(x)
        out.append(x)
    for x in [Piece("plates, shade", B.plates(True), solid=False)] + [Piece("base wall, rock " + k, B.wall("rock " + k)) for k in "lr"]:
        p.add(x)
        out.append(x)
    roles = dict(zip((B.F0, B.F1, B.F2, B.E0, B.E1, B.E2), B.FLOORS["grey"]))
    p.pals[9] = [roles.get(c, c) if isinstance(c, str) else c for c in p.pals[9]]
    return p, out


def last_pieces(P):
    """the hatch, the chairs and the edges, close up"""
    cargo, tarmac = B.tsio.Pair("primary/building", "secondary/changu_cargo"), 577

    def stand(im, a):
        base = im.copy()
        return rgb(a, "grey", base)
    ground = Image.new("RGB", (16, 16))
    cargo.render_meta(ground, tarmac, 0, 0)
    was = Image.new("RGB", (16, 16))
    cargo.render_meta(was, 704, 0, 0)
    cells = [("hatch, shut", old_piece("base floor hatch, shut"), new_piece("", P["base floor hatch, shut"])),
             ("hatch, open (warehouse)", was, stand(ground, B.floor_hatch(True)))]
    cells += [("chair " + k, old_piece("base chair " + k), new_piece("", P["base chair " + k])) for k in ("up", "down", "left", "right")]
    rim, sc = [], 7
    for e in (None, B.rock_edge, B.steel_edge):                                  # a tiny room: every edge piece round two cells of floor
        im = floor(64, 80, {(x, y) for x in range(2, 6) for y in (4,)}, "grey")
        Q = e and pieces(e)
        for n, x, y in (("base edge tl", 0, 0), ("base wall, plain", 1, 0), ("base wall, plain", 2, 0), ("base edge tr", 3, 0), ("base edge l", 0, 2),
                        ("base edge l", 0, 3), ("base edge r", 3, 2), ("base edge r", 3, 3), ("base edge bl", 0, 4), ("base edge b", 1, 4),
                        ("base edge b", 2, 4), ("base edge br", 3, 4)):
            im.paste(rgb(Q[n], "grey") if e else old_piece(n), (x * 16, y * 16))
        if not e:
            for x, y in ((1, 2), (2, 2), (1, 3), (2, 3)):
                im.paste(old_piece("plates"), (x * 16, y * 16))
        rim.append(im)
    im = Image.new("RGB", (3 * 64 * sc + 72, 5 * 16 * sc + 330), (32, 32, 44))
    d = ImageDraw.Draw(im)
    d.text((18, 10), "The last base pieces", fill=(240, 240, 240), font=font(24))
    for i, (n, o, a) in enumerate(cells):
        x = 18 + i * 228
        for k, v in enumerate((o, a)):
            im.paste(v.resize((96, 96), 0), (x + k * 104, 84))
            d.text((x + k * 104, 62), ("Now", "New")[k], fill=(248, 216, 120), font=font(15))
        d.text((x, 186), n, fill=(160, 160, 180), font=font(15))
    for i, (t, v) in enumerate(zip(("Now", "V1: rock", "V2: steel wall tops (picked)"), rim)):
        x = 18 + i * (64 * sc + 18)
        d.text((x, 240), t, fill=(248, 216, 120), font=font(18))
        im.paste(v.resize((64 * sc, 80 * sc), 0), (x, 270))
    im.save(os.path.join(OUT, "6_last_pieces.png"))


if __name__ == "__main__":
    os.makedirs(OUT, exist_ok=True)
    P = pieces()
    for tag, e in (("rock edges", B.rock_edge), ("steel edges", B.steel_edge)):
        k = new_set(e)[0]
        print(tag, "tiles", len(k.tiles), "metatiles", len(k.metas), "clashes", len(k.clash), *k.clash)
    pair_sheet(["generator", "holding tank", "planning table", "vault", "base lockers", "base big crate", "base loaded pallet", "base racking a",
                "base carton pile", "base carton", "base open carton", "base pallet", "base drum, blue", "base drum, orange", "base Pokémon carrier",
                "base sacks", "base console l", "base console radar", "base console list", "base console map", "base console radio",
                "base console r", "base rack a", "base rack b", "base filing cabinet", "base chair up", "base bin", "warp pad"], P,
               os.path.join(OUT, "4_props.png"))
    pair_sheet([n for n in P if "wall" in n or "door" in n or n in ("plates", "grating", "hazard edge", "cables", "ladder")
                or "mesh" in n], P, os.path.join(OUT, "5_shell.png"))
    generator_board(P)
    now, new = room("grey", P)
    board("Changu Airport hidden base, first floor", "Your layout, cell for cell. People are where they stand now.",
          [("Now", now), ("New, round 2", new)], 3, os.path.join(OUT, "2_first_floor.png"))
    now, new = scene("grey", P)
    rock = scene("grey", pieces(B.rock_edge))[1]
    board("The machines together", "A made-up room. Same cells in all three; only the room's edge differs between V1 and V2.",
          [("Now", now), ("V1: rock round the edge", rock), ("V2: steel wall tops round the edge (picked)", new)], 2, os.path.join(OUT, "3_machine_room.png"))
    last_pieces(P)
