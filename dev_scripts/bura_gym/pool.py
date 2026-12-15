"""The gachapon pool: 16 cats (4 bits each, so six draws fit in two vars). All Lv 25, 31 IVs.
Run with --write to rewrite src/data/bura_gym_pool.h (the order is what the save stores: add or swap in place, never reorder).
(species folder, SPECIES_, ability, item, nature, EVs hp/atk/def/spe/spa/spd, moves, what it does)"""
import os
import re
import sys

ROOT = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))
FAST_P, FAST_S, BULK_P, BULK_S = (4, 252, 0, 252, 0, 0), (4, 0, 0, 252, 252, 0), (252, 252, 4, 0, 0, 0), (252, 0, 4, 0, 252, 0)
POOL = [
    ("meowth", "MEOWTH", "TECHNICIAN", "SILK_SCARF", "JOLLY", FAST_P, ("FAKE_OUT", "AERIAL_ACE", "BITE", "U_TURN"), "fast Technician"),
    ("meowth/alola", "MEOWTH_ALOLA", "TECHNICIAN", "LIFE_ORB", "TIMID", FAST_S, ("SNARL", "NASTY_PLOT", "ICY_WIND", "SWIFT"), "special sweeper"),
    ("persian", "PERSIAN", "LIMBER", "SCOPE_LENS", "JOLLY", FAST_P, ("SLASH", "BITE", "HYPNOSIS", "TAUNT"), "critical hits"),
    ("delcatty", "DELCATTY", "CUTE_CHARM", "LEFTOVERS", "CAREFUL", (252, 0, 4, 0, 0, 252), ("BODY_SLAM", "SING", "WISH", "DISARMING_VOICE"), "support"),
    ("purugly", "PURUGLY", "THICK_FAT", "SITRUS_BERRY", "ADAMANT", BULK_P, ("FAKE_OUT", "BODY_SLAM", "SUCKER_PUNCH", "SWAGGER"), "wall"),
    ("liepard", "LIEPARD", "PRANKSTER", "BLACK_GLASSES", "JOLLY", FAST_P, ("ASSURANCE", "THUNDER_WAVE", "ENCORE", "U_TURN"), "Prankster"),
    ("meowstic", "MEOWSTIC", "PRANKSTER", "LIGHT_CLAY", "BOLD", (252, 0, 252, 0, 4, 0), ("PSYBEAM", "REFLECT", "LIGHT_SCREEN", "YAWN"), "screens"),
    ("espeon", "ESPEON", "MAGIC_BOUNCE", "TWISTED_SPOON", "TIMID", FAST_S, ("PSYBEAM", "SWIFT", "CALM_MIND", "MORNING_SUN"), "set-up"),
    ("luxio", "LUXIO", "INTIMIDATE", "EVIOLITE", "ADAMANT", BULK_P, ("SPARK", "BITE", "ICE_FANG", "THUNDER_WAVE"), "Intimidate"),
    ("torracat", "TORRACAT", "INTIMIDATE", "EVIOLITE", "ADAMANT", BULK_P, ("FIRE_FANG", "DOUBLE_KICK", "FAKE_OUT", "WILL_O_WISP"), "pivot"),
    ("litleo", "LITLEO", "UNNERVE", "CHARCOAL", "TIMID", FAST_S, ("INCINERATE", "ECHOED_VOICE", "WILL_O_WISP", "WORK_UP"), "special fire"),
    ("meowth/galar", "MEOWTH_GALAR", "TOUGH_CLAWS", "EVIOLITE", "ADAMANT", BULK_P, ("METAL_CLAW", "FAKE_OUT", "SHADOW_CLAW", "HONE_CLAWS"), "steel bruiser"),
    ("sprigatito", "SPRIGATITO", "PROTEAN", "MIRACLE_SEED", "JOLLY", FAST_P, ("SEED_BOMB", "QUICK_ATTACK", "BITE", "U_TURN"), "Protean"),
    ("persian/alola", "PERSIAN_ALOLA", "FUR_COAT", "SITRUS_BERRY", "CALM", (252, 0, 4, 0, 0, 252), ("SNARL", "TAUNT", "POWER_GEM", "HYPNOSIS"), "Fur Coat wall"),
    ("meowstic/f", "MEOWSTIC_F", "COMPETITIVE", "EXPERT_BELT", "TIMID", FAST_S, ("PSYBEAM", "SIGNAL_BEAM", "CHARGE_BEAM", "FAKE_OUT"), "Competitive"),
    ("glameow", "GLAMEOW", "OWN_TEMPO", "EVIOLITE", "JOLLY", FAST_P, ("FAKE_OUT", "SUCKER_PUNCH", "AERIAL_ACE", "HYPNOSIS"), "fast disruptor"),
]


def check():
    """every constant exists and every ability is one the species really has"""
    info = "".join(open(os.path.join(ROOT, "src/data/pokemon/species_info", f)).read()
                   for f in sorted(os.listdir(os.path.join(ROOT, "src/data/pokemon/species_info"))))
    moves, items = (open(os.path.join(ROOT, "include/constants", f)).read() for f in ("moves.h", "items.h"))
    bad = []
    for _, sp, ab, item, _, ev, mv, _ in POOL:
        m = re.search(r"\[SPECIES_%s\]\s*=(.*?)\.abilities = \{(.*?)\}" % sp, info, re.S)
        if not m:
            m = re.search(r"\[SPECIES_%s(?:_M|_F)?\]\s*=(.*?)\.abilities = \{(.*?)\}" % sp, info, re.S)
        if not m or "ABILITY_" + ab not in m.group(2):
            bad.append((sp, ab, m.group(2) if m else "no entry"))
        bad += [(sp, x) for x in mv if not re.search(r"\bMOVE_%s\b" % x, moves)]
        if not re.search(r"\bITEM_%s\b" % item, items):
            bad.append((sp, item))
        if sum(ev) > 510:
            bad.append((sp, "EVs"))
    return bad


def write():
    out = ["// Written by dev_scripts/bura_gym/pool.py --write. The save stores these as numbers: swap in place, never reorder.",
           "static const struct RentalCat sRentalCats[] =", "{"]
    for k, (_, sp, ab, item, nature, ev, mv, what) in enumerate(POOL):
        sp = "MEOWSTIC_M" if sp == "MEOWSTIC" else sp
        gender = "FEMALE" if sp.endswith("_F") or not sp.endswith("_M") and k % 2 else "MALE"
        out += ["    { // %d: %s" % (k, what), "        .species = SPECIES_%s," % sp, "        .item = ITEM_%s," % item,
                "        .ability = ABILITY_%s," % ab, "        .nature = NATURE_%s," % nature, "        .gender = MON_%s," % gender,
                "        .evs = {%s}," % ", ".join(map(str, ev)), "        .moves = {%s}," % ", ".join("MOVE_" + m for m in mv), "    },"]
    open(os.path.join(ROOT, "src/data/bura_gym_pool.h"), "w").write("\n".join(out + ["};", ""]))


if __name__ == "__main__":
    b = check()
    if not b and "--write" in sys.argv:
        write()
    print("\n".join(map(str, b)) or "%d cats, all constants and abilities exist" % len(POOL))
    sys.exit(bool(b))
