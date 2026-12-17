"""The outdoor power puzzle's tables: src/data/power_plant.h, for src/power_plant.c.
Reads outside.json (written by install_outside.py) and power.py (the puzzle and its proof). Doesn't touch the map or the tileset.
usage: .venv/bin/python -B dev_scripts/power_plant/install_power.py [--write]"""
import json, os, sys
import power as P

HERE = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.join(HERE, "../..")
D = json.load(open(HERE + "/outside.json")); L = D["left"]
GATES = [("South gate", "GATE_SOUTH"), ("Headland gate", "GATE_HEADLAND"), ("Hall road", "GATE_HALL_ROAD"), ("Yard gate", "GATE_YARD"), ("Station door", "GATE_STATION"), ("Hall door", "GATE_HALL")]
TURB = [("T1", "TURBINE_FORECOURT"), ("T2", "TURBINE_BASIN"), ("T3", "TURBINE_WEST"), ("T4", "TURBINE_SEA"), ("T5", "TURBINE_EAST")]
DOORS = [(P.STATION_W, "GATE_STATION"), (P.STATION_E, "GATE_STATION"), ((69 - L, 15), "GATE_HALL")]      # the cell in front of each, and whose power opens it

owner = {(69, 13): "GATE_HALL", (69, 14): "GATE_HALL"}        # the Hall's door lights up
for n, c in GATES:
    mw, cells, panels = P.GATES[n]
    for x, y in panels: owner[x + L, y] = owner[x + L, y - 1] = c
    if cells:                                                # the posts are a cell either side, their tops a row above
        x0, x1, y0, y1 = min(x for x, _ in cells), max(x for x, _ in cells), min(y for _, y in cells), max(y for _, y in cells)
        along = x0 == x1
        for x in range(x0 - (not along), x1 + 2 - along):
            for y in range(y0 - 1, y1 + 1 + along): owner.setdefault((x + L, y), c)
size = {"medium": lambda x, y: [(x + 2, y + 7)], "big": lambda x, y: [(x + i, y + j) for j in (12, 13) for i in (3, 4, 5)]}
feet = [(x, y, dict(TURB)[n]) for n, s, x0, y0 in D["turbines"] for x, y in size[s](x0, y0)]
for n, c in TURB: assert (P.TURB[n][1][0] + L, P.TURB[n][1][1]) in [(x, y) for x, y, t in feet if t == c], n
boards = [(x + L, y, c) for n, c in GATES for x, y in P.GATES[n][2]]

out = "// Written by dev_scripts/power_plant/install_power.py\n\nstruct PlantCell\n{\n    u8 x;\n    u8 y;\n    u16 block; // metatile and collision\n    u8 gate;\n};\n\nstruct PlantBoard\n{\n    u8 x;\n    u8 y;\n    u8 thing;\n};\n\n"
out += "static const struct { u8 megawatts; } sTurbines[TURBINES] =\n{\n" + "".join("    [%s] = {%d},\n" % (c, P.TURB[n][0]) for n, c in TURB) + "};\n\n"
out += "static const u8 sGateMegawatts[GATES] =\n{\n" + "".join("    [%s] = %d,\n" % (c, P.GATES[n][0]) for n, c in GATES) + "};\n\n"
out += "// where you stand in front of each, and look\nstatic const struct PlantBoard sBoards[] =\n{\n" + "".join("    {%d, %d, %s},\n" % b for b in boards) + "};\n\n"
out += "static const struct PlantBoard sTurbineFeet[] =\n{\n" + "".join("    {%d, %d, %s},\n" % f for f in feet) + "};\n\n"
out += "static const struct { u8 x, y, gate; } sDoors[] = {" + ", ".join("{%d, %d, %s}" % (x + L, y - 1, g) for (x, y), g in DOORS) + "};\n\n"
cell = lambda v: "0x%03X%s" % (v & 1023, " | MAPGRID_COLLISION_MASK" if v >> 10 & 3 else "")
bang = [(x, y, v, owner.get((x, y), "SCENERY")) for x, y, v in D["changes"]["bang"]]
out += "// every cell that looks different without power, and whose power it is\nstatic const struct PlantCell sWithoutPower[] =\n{\n" + "".join("    {%d, %d, %s, %s},\n" % (x, y, cell(v), g) for x, y, v, g in bang) + "};\n\n"
out += "// what the bang leaves behind for good\nstatic const struct PlantCell sAfterwards[] =\n{\n" + "".join("    {%d, %d, %s, SCENERY},\n" % (x, y, cell(v)) for x, y, v in D["changes"]["saved"]) + "};\n"

if __name__ == "__main__":
    r = P.solve(False, True); assert not r["trapped"], "the puzzle can trap you"
    from collections import Counter
    print(Counter(g for *_, g in bang)); print("boards", len(boards), "turbine feet", len(feet))
    got = {(x, y) for x, y, _, g in bang if g != "SCENERY"}
    for n, c in GATES:
        for x, y in P.GATES[n][1]: assert (x + L, y) in got, ("a gate cell that never changes", n, x, y)
    for x, y, _ in boards: assert (x, y) in got, ("a board that never changes", x, y)
    if "--write" in sys.argv: open(os.path.join(ROOT, "src/data/power_plant.h"), "w").write(out); print("written")
