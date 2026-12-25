"""W7's Trainers: claims free slots in include/constants/opponents.h (plain "// FREE" only) and writes their parties in src/data/trainers.party.
Safe to run again: a slot already claimed keeps its number and gets its party rewritten.

usage, from the repo root: python3 dev_scripts/water_plant/w7_trainers.py; then python3 dev_scripts/trainer_slots/check_free.py

Levels as docs/orchid/water_plant_w7.md: the warehouses 44 to 46, after Courtney (45 to 47) and before Matt (47 to 49)."""
import os
import re

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
IVS = "IVs: 16 HP / 16 Atk / 16 Def / 16 SpA / 16 SpD / 16 Spe"
M, F = ("Aqua Grunt M", "Male"), ("Aqua Grunt F", "Female")

# name: (where, pic and gender, [(species, level)], trainer's own name)
TRAINERS = {
    "TRAINER_GRUNT_MARLIN_1": ("Unit 2, by the bay", M, [("Mightyena", 44), ("Carvanha", 44)], "Grunt"),
    "TRAINER_GRUNT_MARLIN_2": ("Unit 2, the dispatch office", F, [("Golbat", 44), ("Sealeo", 45)], "Grunt"),
    "TRAINER_GRUNT_MARLIN_3": ("Unit 4, by the belts", M, [("Grimer", 44), ("Sharpedo", 45)], "Grunt"),
    "TRAINER_GRUNT_MARLIN_4": ("Unit 4, the sorting floor", F, [("Wailmer", 44), ("Mightyena", 45)], "Grunt"),
    "TRAINER_GRUNT_MARLIN_5": ("Unit 3, in the dark", M, [("Zubat", 44), ("Golbat", 45)], "Grunt"),
    "TRAINER_GRUNT_MARLIN_6": ("Unit 3, the mezzanine", F, [("Seviper", 45), ("Crobat", 45)], "Grunt"),
    "TRAINER_GRUNT_MARLIN_7": ("Unit 1, by the crane", M, [("Weezing", 45), ("Sharpedo", 45)], "Grunt"),
    "TRAINER_GRUNT_MARLIN_8": ("Unit 1, the loading dock", F, [("Muk", 45), ("Sealeo", 46)], "Grunt"),
    "TRAINER_MARLIN_FOREMAN": ("Unit 1, the office: the last Trainer in the warehouses", M, [("Machamp", 45), ("Swalot", 45), ("Sharpedo", 46)], "Foreman"),
}


def party(name, how):
    where, (pic, gender), mons, own = how
    out = "=== %s ===\nName: %s\nClass: Team Aqua\nPic: %s\nGender: %s\nMusic: Aqua\nDouble Battle: No\nAI: Basic Trainer\n" % (name, own, pic, gender)
    for sp, lv in mons:
        out += "\n%s\nLevel: %d\n%s\n" % (sp, lv, IVS)
    return out + "\n"


def main():
    hp, pp = ROOT + "/include/constants/opponents.h", ROOT + "/src/data/trainers.party"
    h, p = open(hp).read(), open(pp).read()
    for name, how in TRAINERS.items():
        if not re.search(r"^#define %s\s" % name, h, re.M):
            m = next(m for m in re.finditer(r"^#define (TRAINER_\w+)(\s+)(\d+) // FREE$", h, re.M) if int(m.group(3)) >= 600)
            old, num = m.group(1), m.group(3)
            h = h[:m.start()] + "#define %-34s %s // Orchid: %s, W7 (was %s)" % (name, num, how[0], old) + h[m.end():]
            p = p.replace("=== %s ===\n" % old, "=== %s ===\n" % name, 1)
            print(name, num, "was", old)
        i = p.index("=== %s ===\n" % name)
        j = p.find("\n=== ", i + 1)
        p = p[:i] + party(name, how) + (p[j + 1:] if j >= 0 else "")
    open(hp, "w").write(h)
    open(pp, "w").write(p)


if __name__ == "__main__":
    main()
