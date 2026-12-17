"""The Generating Hall's basement, from interior.py into the game: a primary and a secondary tileset of its own, the map's blocks, and what each
line, each gate and the end of it all changes (src/data/power_plant_basement.h, for src/power_plant.c). It doesn't write map.json or scripts.
Don't run it after editing the map in Porymap.
usage: .venv/bin/python -B dev_scripts/power_plant/install_basement.py [--look folder] [--write]"""
import os, sys
import interior as I, install_inside as N, packer, basement_board as BB

ROOT = N.ROOT; NAME, LID = "PowerPlant_Basement", "POWER_PLANT_BASEMENT"; FRAMES = 2
LINES = ["Timah and Faber", "Tosa Port and Moongrove", "Pinestamp", "Telok, Juran and Corral", "Changu and Bura", "Senoko"]      # the order of their bits
GATES = list(BB.GATES); ident = lambda n: n.upper().replace(" AND ", "_").replace(", ", "_").replace(" ", "_")
SHORT = {w: ident(w[1]) if w[1] != "Cable tunnel" else ident(w[0]).replace("'", "") + "_TUNNEL" for w in GATES}
SHORT = {w: n.replace("'", "") for w, n in SHORT.items()}


def draw(state):
    """the plant before anything is touched, with one thing the other way"""
    k = dict(people=False, spare=BB.TOTAL)
    if state == "over": return lambda f: I.basement(people=False, over=True, frame=f)
    if state in LINES: return lambda f: I.basement(on=(state,), frame=f, **k)
    if state in GATES: return lambda f: I.basement(flip=state, frame=f, **k)
    return lambda f: I.basement(frame=f, **k)


if __name__ == "__main__":
    pk = packer.Packer([n for n in range(1, 1024 - 16) if n != 512], list(range(13)), {}); states = [None, *LINES, *GATES, "over"]; cells = {}
    for s in states:
        fl = [draw(s)(n) for n in range(FRAMES)]; q = [(packer.quads(f.low), packer.quads(f.top)) for f in fl]; f = fl[0]
        cells[s] = {(x, y): (pk.cell(fl, x, y, q), (0 if (x, y) in f.walk else 1) << 10 | (3 if (x, y) in f.walk and not N.warps(f, x, y) else 0) << 12) for y in range(f.h) for x in range(f.w)}
        if s is None: base = f
    pk.finish(); ids = {m: i + 1 for i, m in enumerate(pk.metas)}; assert len(ids) < 1024
    ch = {s: {c: v for c, v in cells[s].items() if v != cells[None][c]} for s in states[1:]}; seen = {}
    for s in states[1:-1]:
        for c in ch[s]: assert c not in seen, (s, seen[c], c, "change the same cell"); seen[c] = s
    got = {NAME: (base, cells[None], ch)}
    print("tiles %d of %d, %d animated; palettes %s; metatiles %d; colours folded %d; pixels that differ %d" % (len(pk.tiles), len(pk.free), len(pk.moving), pk.used, len(ids), len(pk.folded), N.check(pk, got)))
    print({str(s): len(q) for s, q in ch.items()}, "way out", [c for c in base.beh if N.warps(base, *c)])
    if "--look" in sys.argv:
        d = sys.argv[sys.argv.index("--look") + 1]
        N.render(pk, got, NAME).save(d + "/packed_B1F.png"); N.render(pk, got, NAME, ("Timah and Faber", "Tosa Port and Moongrove", GATES[1])).save(d + "/packed_B1F_two.png"); N.render(pk, got, NAME, ("over",)).save(d + "/packed_B1F_over.png")
    if "--write" in sys.argv:
        A, B = os.path.join(ROOT, "data/tilesets/primary/power_plant_basement"), os.path.join(ROOT, "data/tilesets/secondary/power_plant_basement")
        pk.write(A, 0, ids); pk.write(B, 512, ids); os.makedirs(A + "/anim", exist_ok=True)
        for n in range(FRAMES): pk.strip(n).save(A + "/anim/%d.png" % n, bits=4)
        N.register("PowerPlantBasement", "power_plant_basement", False, "InitTilesetAnim_PowerPlantBasement"); N.register("PowerPlantBasement2", "power_plant_basement", True, "NULL")
        N.layouts([(NAME, LID)], got, ids, "PowerPlantBasement", "PowerPlantBasement2", ids[cells[None][0, 0][0]])
        tag = {**{n: "LINE_" + ident(n) for n in LINES}, **{w: "LINES + BLOCK_" + SHORT[w] for w in GATES}, "over": "0"}
        out = "// Written by dev_scripts/power_plant/install_basement.py\n\n// the ways that an arc or a blast door can block\nenum\n{\n" + "".join("    BLOCK_%s,\n" % SHORT[w] for w in GATES) + "    BLOCKS\n};\n\n"
        out += "// an arc jumps while there's this much spare or more; a blast door stays up while there is. x and y: the posts, or the sides of the door\n"
        out += "static const struct { u8 isDoor, megawatts, x[2], y[2]; } sBlocks[BLOCKS] =\n{\n"
        for w in GATES:
            k, *q = I.B1_WAYS[w]
            if k == "v": p = (q[0] - 1, q[0] + 1, q[2] - 3, q[2] - 3) if BB.GATES[w][0] == "arc" else (q[0] - 1, q[0] + 1, q[2] - 1, q[2] - 1)
            else: x = (q[0] + q[1]) // 2; p = (x, x, q[2] - 1, q[2] + 2)
            print(w, BB.GATES[w], p); out += "    [BLOCK_%s] = {%s, %d, {%d, %d}, {%d, %d}},\n" % (SHORT[w], "TRUE" if BB.GATES[w][0] == "blast" else "FALSE", BB.GATES[w][1], *p)
        out += "};\n\nstatic const struct { u8 x, y, line; } sBreakers[] =\n{\n" + "".join("    {%d, %d, LINE_%s},\n" % (*I.BREAKERS[BB.BREAKERS.get(n, n)], ident(n)) for n in LINES) + "};\n\n"
        cell = lambda c, v, t: "    {%d, %d, 0x%03X%s, %s},\n" % (*c, ids[v[0]], " | MAPGRID_COLLISION_MASK" if v[1] >> 10 & 1 else "", t); by = lambda z: z[0][::-1]
        out += "// what a reconnected line changes, and a gate that isn't the way it starts\nstatic const struct PlantCell sBasement_Changes[] =\n{\n" + "".join(cell(c, v, tag[s]) for s in states[1:-1] for c, v in sorted(ch[s].items(), key=by)) + "};\n\n"
        out += "// the generator cold, and every line live but Inka's\nstatic const struct PlantCell sBasement_Afterwards[] =\n{\n" + "".join(cell(c, v, "0") for c, v in sorted(ch["over"].items(), key=by)) + "};\n"
        open(os.path.join(ROOT, "src/data/power_plant_basement.h"), "w").write(out); print("written; animated tiles", len(pk.moving))
