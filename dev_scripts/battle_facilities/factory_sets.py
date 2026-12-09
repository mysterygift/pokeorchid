#!/usr/bin/env python3
"""Turn factory_sets.txt (Showdown export, split into "=== Tier N ===" blocks) into
src/data/battle_frontier/orchid_factory_mons.h and include/constants/orchid_factory.h.

Every set is checked before anything is written: species, item, ability, nature and move
constants must exist, the ability must be one the species can have, and every move must be in
the species' learnables (all_learnables.json, plus orchid_learnsets.h for the Orchid mons).

    python3 dev_scripts/battle_facilities/factory_sets.py [--check]
"""
import json
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.abspath(os.path.join(HERE, "..", ".."))
SRC = os.path.join(HERE, "factory_sets.txt")
OUT_DATA = os.path.join(ROOT, "src", "data", "battle_frontier", "orchid_factory_mons.h")
OUT_CONST = os.path.join(ROOT, "include", "constants", "orchid_factory.h")

# Moves a form gets from its form change rather than its learnset
FORM_MOVES = {
    "SPECIES_ROTOM_HEAT": ("MOVE_OVERHEAT",), "SPECIES_ROTOM_WASH": ("MOVE_HYDRO_PUMP",),
    "SPECIES_ROTOM_FROST": ("MOVE_BLIZZARD",), "SPECIES_ROTOM_FAN": ("MOVE_AIR_SLASH",),
    "SPECIES_ROTOM_MOW": ("MOVE_LEAF_STORM",),
}
STATS = ["HP", "Atk", "Def", "Spe", "SpA", "SpD"]  # TRAINER_PARTY_EVS order


def const(prefix, name):
    s = name.upper().replace("É", "E").replace("'", "").replace(".", "").replace(":", "")
    s = re.sub(r"[^A-Z0-9]+", "_", s).strip("_")
    return prefix + s


def read(path):
    with open(os.path.join(ROOT, path), encoding="utf-8") as f:
        return f.read()


def enum_names(path, prefix):
    return set(re.findall(r"\b(" + prefix + r"[A-Z0-9_]+)\b", read(path)))


def species_abilities():
    out = {}
    d = os.path.join(ROOT, "src", "data", "pokemon", "species_info")
    for fn in os.listdir(d):
        text = read(os.path.join("src", "data", "pokemon", "species_info", fn))
        for m in re.finditer(r"\[(SPECIES_\w+)\]\s*=\s*\{(.*?)\n    \},", text, re.S):
            a = re.search(r"\.abilities\s*=\s*\{([^}]*)\}", m.group(2))
            if a:
                out[m.group(1)] = {x.strip() for x in a.group(1).split(",") if x.strip()}
    return out


def learnables():
    data = json.loads(read("src/data/pokemon/all_learnables.json"))
    out = {"SPECIES_" + k: set(v) for k, v in data.items()}
    text = read("src/data/pokemon/orchid_learnsets.h")
    for m in re.finditer(r"static const [\w ]+? s(\w+?)(?:LevelUp|Teachable)Learnset\[\]\s*=\s*\{(.*?)\};", text, re.S):
        sp = "SPECIES_" + re.sub(r"(?<!^)(?=[A-Z])", "_", m.group(1)).upper()
        out.setdefault(sp, set()).update(re.findall(r"MOVE_\w+", m.group(2)))
    return out


def parse():
    tiers, cur, mon = [], None, None
    for raw in open(SRC, encoding="utf-8"):
        line = raw.strip()
        if not line or line.startswith("#"):
            mon = None
            continue
        t = re.match(r"=== Tier (\d+) ===", line)
        if t:
            cur = []
            tiers.append(cur)
            mon = None
            continue
        if mon is None:
            name, _, item = line.partition("@")
            mon = dict(name=name.strip(), item=item.strip(), moves=[], evs=[0] * 6, line=raw)
            cur.append(mon)
        elif line.startswith("Ability:"):
            mon["ability"] = line.split(":", 1)[1].strip()
        elif line.startswith("EVs:"):
            for part in line.split(":", 1)[1].split("/"):
                n, stat = part.split()
                mon["evs"][STATS.index(stat)] = int(n)
        elif line.endswith("Nature"):
            mon["nature"] = line.split()[0]
        elif line.startswith("- "):
            mon["moves"].append(line[2:].strip())
    return tiers


def main():
    tiers = parse()
    species = enum_names("include/constants/species.h", "SPECIES_")
    items = enum_names("include/constants/items.h", "ITEM_")
    moves = enum_names("include/constants/moves.h", "MOVE_")
    abilities = enum_names("include/constants/abilities.h", "ABILITY_")
    natures = enum_names("include/constants/pokemon.h", "NATURE_")
    ab = species_abilities()
    learn = learnables()

    errors, rows, ranges = [], [], []
    for ti, tier in enumerate(tiers):
        first = len(rows)
        items_in_tier = {}
        for mon in tier:
            sp = const("SPECIES_", mon["name"])
            it = const("ITEM_", mon["item"]) if mon["item"] else "ITEM_NONE"
            a = const("ABILITY_", mon.get("ability", ""))
            na = const("NATURE_", mon.get("nature", "Hardy"))
            mv = [const("MOVE_", m) for m in mon["moves"]]
            where = f"tier {ti + 1} {mon['name']}"
            for c, pool in ((sp, species), (it, items | {"ITEM_NONE"}), (a, abilities), (na, natures)):
                if c not in pool:
                    errors.append(f"{where}: unknown {c}")
            known = learn.get(sp) or learn.get(re.sub(r"_(THERIAN|INCARNATE)$", "", sp))
            for m in mv:
                if m not in moves:
                    errors.append(f"{where}: unknown {m}")
                elif known is not None and m not in known and m not in FORM_MOVES.get(sp, ()):
                    errors.append(f"{where}: cannot learn {m}")
            if known is None:
                errors.append(f"{where}: no learnset data for {sp}")
            if sp in ab and a not in ab[sp]:
                errors.append(f"{where}: {a} not in {sorted(ab[sp])}")
            if len(mv) != 4 or len(set(mv)) != 4:
                errors.append(f"{where}: needs 4 distinct moves")
            if sum(mon["evs"]) > 510:
                errors.append(f"{where}: EVs over 510")
            items_in_tier[it] = items_in_tier.get(it, 0) + 1
            rows.append((sp, it, a, na, mv, mon["evs"], mon["name"]))
        ranges.append((first, len(rows) - 1))
        dup = [i for i, n in items_in_tier.items() if n > 3 and i != "ITEM_NONE"]
        if dup:
            print(f"note: tier {ti + 1} repeats {dup} more than 3 times")

    if errors:
        print("\n".join(errors))
        sys.exit(1)
    print(f"{len(rows)} sets in {len(tiers)} tiers OK")
    if "--check" in sys.argv:
        return

    with open(OUT_CONST, "w") as f:
        f.write("// Generated by dev_scripts/battle_facilities/factory_sets.py from factory_sets.txt. Do not edit.\n")
        f.write("#ifndef GUARD_CONSTANTS_ORCHID_FACTORY_H\n#define GUARD_CONSTANTS_ORCHID_FACTORY_H\n\n")
        f.write(f"#define ORCHID_FACTORY_MON_COUNT {len(rows)}\n#define ORCHID_FACTORY_TIER_COUNT {len(tiers)}\n\n")
        for i, (a, b) in enumerate(ranges):
            f.write(f"#define ORCHID_FACTORY_TIER{i + 1}_FIRST {a}\n#define ORCHID_FACTORY_TIER{i + 1}_LAST  {b}\n")
        f.write("\n#endif // GUARD_CONSTANTS_ORCHID_FACTORY_H\n")

    with open(OUT_DATA, "w") as f:
        f.write("// Generated by dev_scripts/battle_facilities/factory_sets.py from factory_sets.txt. Do not edit.\n\n")
        f.write("const struct TrainerMon gOrchidFactoryMons[ORCHID_FACTORY_MON_COUNT] =\n{\n")
        ti = 0
        for i, (sp, it, a, na, mv, evs, name) in enumerate(rows):
            if i == ranges[ti][0]:
                f.write(f"    // Tier {ti + 1}\n")
            if i == ranges[ti][1] and ti + 1 < len(ranges):
                ti += 1
            f.write(f"    [{i}] = {{ // {name}\n")
            f.write(f"        .species = {sp},\n")
            f.write(f"        .moves = {{{', '.join(mv)}}},\n")
            f.write(f"        .heldItem = {it},\n")
            f.write(f"        .ability = {a},\n")
            f.write(f"        .ev = TRAINER_PARTY_EVS({', '.join(map(str, evs))}),\n")
            f.write(f"        .nature = {na},\n")
            f.write("        .ball = BALL_POKE,\n")
            f.write("    },\n")
        f.write("};\n")
    print("wrote", os.path.relpath(OUT_DATA, ROOT), "and", os.path.relpath(OUT_CONST, ROOT))


if __name__ == "__main__":
    main()
