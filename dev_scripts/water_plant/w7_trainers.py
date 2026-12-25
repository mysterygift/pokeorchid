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
    # Matt's ship: 46 to 47, before Matt (47 to 49)
    "TRAINER_GRUNT_MATT_SHIP_1": ("Matt's ship, the pump room, by the board", M, [("Sharpedo", 46), ("Golbat", 46)], "Grunt"),
    "TRAINER_GRUNT_MATT_SHIP_2": ("Matt's ship, the pump room, by the racking", F, [("Seviper", 46), ("Swalot", 46)], "Grunt"),
    "TRAINER_GRUNT_MATT_SHIP_3": ("Matt's ship, the engine room", M, [("Weezing", 46), ("Mightyena", 47)], "Grunt"),
    "TRAINER_GRUNT_MATT_SHIP_4": ("Matt's ship, the passage", F, [("Sealeo", 46), ("Crobat", 46)], "Grunt"),
    "TRAINER_GRUNT_MATT_SHIP_5": ("Matt's ship, the passage, by the cabins", M, [("Muk", 46), ("Sharpedo", 47)], "Grunt"),
    "TRAINER_GRUNT_MATT_SHIP_6": ("Matt's ship, the canteen", M, [("Mightyena", 46), ("Swalot", 47)], "Grunt"),
    "TRAINER_GRUNT_MATT_SHIP_7": ("Matt's ship, the canteen", F, [("Golbat", 46), ("Walrein", 47)], "Grunt"),
    "TRAINER_GRUNT_MATT_SHIP_8": ("Matt's ship, the deck, on watch by the ship's ladder", M, [("Wailord", 46), ("Golbat", 46)], "Grunt"),
    "TRAINER_GRUNT_MATT_SHIP_9": ("Matt's ship, the deck, up on the containers", F, [("Mightyena", 46), ("Pelipper", 47)], "Grunt"),
    "TRAINER_MATT_SHIP_FIRST_MATE": ("Matt's ship, the bridge: the first mate, the last Trainer before Matt", M,
                                     [("Lanturn", 46), ("Crawdaunt", 46), ("Sharpedo", 47)], "First Mate"),
    "TRAINER_MATT_SHIP": ("Matt's ship, the bridge: Matt, the last Tosa battle with him (water_plant.md)", ("Aqua Admin M", "Male"), [], "Matt"),
}

# parties written in full: Matt's six, as in Tiksi twenty-odd levels lower (water_plant.md, "Matt"), moves as in the control tower
FULL = {"TRAINER_MATT_SHIP": """=== TRAINER_MATT_SHIP ===
Name: Matt
Class: Aqua Leader
Pic: Aqua Admin M
Gender: Male
Music: Aqua
Double Battle: No
AI: Basic Trainer / Smart Switching

Pelipper
Level: 47
Ability: Drizzle
IVs: 24 HP / 24 Atk / 24 Def / 24 SpA / 24 SpD / 24 Spe
- Hurricane
- Surf
- Roost
- Protect

Crobat
Level: 47
Ability: Inner Focus
IVs: 24 HP / 24 Atk / 24 Def / 24 SpA / 24 SpD / 24 Spe
- Air Slash
- Cross Poison
- Bite
- Confuse Ray

Muk-Alola
Level: 48
Ability: Poison Touch
IVs: 24 HP / 24 Atk / 24 Def / 24 SpA / 24 SpD / 24 Spe
- Poison Jab
- Knock Off
- Shadow Sneak
- Disable

Ferrothorn
Level: 48
Ability: Iron Barbs
IVs: 24 HP / 24 Atk / 24 Def / 24 SpA / 24 SpD / 24 Spe
- Power Whip
- Gyro Ball
- Leech Seed
- Stealth Rock

Basculegion
Level: 48
Ability: Adaptability
IVs: 24 HP / 24 Atk / 24 Def / 24 SpA / 24 SpD / 24 Spe
- Wave Crash
- Aqua Jet
- Crunch
- Ice Fang

Swampert @ Sitrus Berry
Level: 49
Ability: Torrent
IVs: 24 HP / 24 Atk / 24 Def / 24 SpA / 24 SpD / 24 Spe
- Waterfall
- Earthquake
- Rock Slide
- Protect

"""}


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
        p = p[:i] + (FULL.get(name) or party(name, how)) + (p[j + 1:] if j >= 0 else "")
    open(hp, "w").write(h)
    open(pp, "w").write(p)


if __name__ == "__main__":
    main()
