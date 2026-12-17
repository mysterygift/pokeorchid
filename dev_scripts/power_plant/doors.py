"""Does every gate, barrier, platform, arc and blast door block you exactly when it's shut? This reads what the game reads (each map.bin and the
tables in src/data/power_plant*.h), paints every state the way src/power_plant.c does, and walks the result. check.py tests the drawing and
board.py and power.py the puzzle: neither of them sees a door that's drawn shut and can be walked through. Run it after any install_*.py.
usage: .venv/bin/python -B dev_scripts/power_plant/doors.py"""
import itertools, json, os, re, struct, sys
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
import board as B, basement_board as BB
from check import flood, want
ROOT = os.path.join(HERE, "..", ".."); bad = []
LAYOUTS = {l["name"]: l for l in json.load(open(os.path.join(ROOT, "data/layouts/layouts.json")))["layouts"] if l}


def walls(name):
    """{cell: can you stand on it}, from map.bin"""
    l = LAYOUTS[name + "_Layout"]; b = open(os.path.join(ROOT, l["blockdata_filepath"]), "rb").read(); w = l["width"]
    return {(i % w, i // w): not v >> 10 & 3 for i, v in enumerate(struct.unpack("<%dH" % (len(b) // 2), b))}


def table(path, name):
    s = open(os.path.join(ROOT, path)).read().split(name + "[] =")[1].split("};")[0]
    return [((int(x), int(y)), not c, g.strip()) for x, y, c, g in re.findall(r"\{(\d+), (\d+), 0x[0-9A-Fa-f]+( \| MAPGRID_COLLISION_MASK)?, ([^}]+)\}", s)]


def painted(base, changes, other):
    """the cells you can stand on, when other(gate) says that gate isn't as map.bin has it"""
    c = dict(base); c.update({p: walk for p, walk, g in changes if other(g)}); return {p for p, walk in c.items() if walk}


def joined(walk, spots):
    out = set()
    for a, p in spots.items():
        if p not in walk: bad.append("%s %s isn't floor" % (a, p)); continue
        r = flood(walk, p); out |= {tuple(sorted((a, b))) for b, c in spots.items() if a != b and c in r}
    return out


def compare(what, got, should):
    for pair in sorted(got - should): bad.append("%s: you can walk between %s and %s, and shouldn't" % (what, *pair))
    for pair in sorted(should - got): bad.append("%s: there's no way between %s and %s" % (what, *pair))


def states(names): return itertools.chain.from_iterable(itertools.combinations(names, n) for n in range(len(names) + 1))


def inside():
    p = "src/data/power_plant_inside.h"; n = 0
    rooms = [("PowerPlant_SwitchingStation", "sSwitchingStation_Changes", B.STATION, {"fans": "LOAD_FANS", "green": "LOAD_GREEN", "blue": "LOAD_BLUE"},
              {"Entry": (6, 17), "Fan room": (8, 7), "Pit, west side": (16, 15), "Pit, east side": (24, 15), "Exit": (33, 16)}),
             ("PowerPlant_Hall_1F", "sHall1F_Changes", B.MAIN, {k: "LOAD_" + k.upper().replace(" ", "_") for k in B.MAIN["loads"]},
              {"Lobby": (24, 29), "Generator hall": (24, 18), "Store": (6, 29), "Cooling room": (42, 30), "Workshop": (6, 18), "Control room": (41, 18), "Gallery": (24, 5)}),
             ("PowerPlant_Hall_2F", "sHall2F_Changes", B.MAIN, {k: "LOAD_" + k.upper().replace(" ", "_") for k in B.MAIN["loads"]},
              {"West gantry": (12, 17), "East gantry": (35, 17), "Island 1": (19, 17), "Island 2": (28, 17), "North gantry": (25, 10)})]
    for m, t, model, names, spots in rooms:
        base, ch = walls(m), table(p, t)
        for on in states(names):
            live = {names[k] for k in on}; walk = painted(base, ch, lambda g: (g in live) != (g == "LOAD_FANS")); n += 1
            compare("%s, on: %s" % (m, ", ".join(on) or "nothing"), joined(walk, spots), want(model, spots, on))
            if m.endswith("1F") and ((24, 2) in walk) != ("Lift" in on): bad.append("the lift's door is wrong with " + ", ".join(on))
    return n


def basement():
    base, ch = walls("PowerPlant_Basement"), table("src/data/power_plant_basement.h", "sBasement_Changes"); n = 0
    s = open(os.path.join(ROOT, "src/data/power_plant_basement.h")).read()
    blocks = {"LINES + " + k: (d == "TRUE", int(mw)) for k, d, mw in re.findall(r"\[(BLOCK_\w+)\] = \{(TRUE|FALSE), (\d+)", s)}
    line = {"Timah and Faber": "LINE_TIMAH_FABER", "Tosa Port and Moongrove": "LINE_TOSA_PORT_MOONGROVE", "Pinestamp": "LINE_PINESTAMP", "Telok, Juran and Corral": "LINE_TELOK_JURAN_CORRAL", "Changu and Bura": "LINE_CHANGU_BURA"}
    spots = {"Lobby": (30, 8), "Control room": (14, 9), "Crew room": (50, 9), "Cable gallery": (30, 17), "Transformer hall": (9, 27), "Switchgear room": (51, 27), "Battery room": (9, 40), "Pump room": (51, 43), "Stores": (9, 52), "Torrent's stash": (51, 52), "Cable tunnel": (30, 51), "Generator chamber": (30, 42)}
    for on in states(line):
        spare = BB.TOTAL - sum(BB.LINES[k] for k in on); live = {line[k] for k in on}
        for wedged in (False, True):
            def other(g):
                if g not in blocks: return g in live
                door, mw = blocks[g]; shut = (spare < mw and not wedged) if door else spare >= mw
                return shut == door
            def way(w):
                if w not in BB.GATES: return True
                kind, mw = BB.GATES[w]; return spare < mw if kind == "arc" else wedged or spare >= mw
            compare("B1F with %d MW spare%s" % (spare, ", doors wedged" if wedged else ""), joined(painted(base, ch, other), spots), want(dict(ways=[w for w in BB.WAYS if way(w)], gated=[]), spots)); n += 1
    return n


def outside():
    """each gate on its own: the cells on its two sides, and only the ground round it"""
    p = "src/data/power_plant.h"; base, ch = walls("PowerPlant"), table(p, "sWithoutPower"); n = 0
    gates = {"GATE_SOUTH": ((42, 18), (42, 22)), "GATE_YARD": ((68, 20), (68, 24)), "GATE_HEADLAND": ((14, 32), (14, 36)), "GATE_HALL_ROAD": ((53, 17), (57, 17))}
    for on in states(gates):
        walk = painted(base, ch, lambda g: g == "GATES" or g == "SCENERY" or g not in on); n += 1
        for g, (a, b) in gates.items():
            near = {c for c in walk if min(a[0], b[0]) - 4 <= c[0] <= max(a[0], b[0]) + 4 and min(a[1], b[1]) <= c[1] <= max(a[1], b[1])}
            if a not in near or b not in near: bad.append("%s: %s or %s isn't floor" % (g, a, b)); continue
            if (b in flood(near, a)) != (g in on): bad.append("%s is %s and you %s walk through it" % (g, "open" if g in on else "shut", "can't" if g in on else "can"))
    return n


if __name__ == "__main__":
    n = (inside(), basement(), outside())
    print("\n".join(bad[:40]) if bad else "every door, gate, barrier, platform and arc blocks you when it's shut and lets you through when it's open"); print("states painted: %d indoors, %d in B1F, %d outside; faults: %d" % (*n, len(bad))); sys.exit(bool(bad))
