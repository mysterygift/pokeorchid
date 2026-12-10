#!/usr/bin/env python3
"""
Constant / engine edits for the Night Safari (see night_safari.py). Idempotent.

  - MAPSEC_SAFARI_ZONE (vanilla Hoenn, no maps left) becomes MAPSEC_NIGHT_SAFARI "Night Safari",
    drawn on Corral City's region-map cell; the old name stays as an alias
  - vanilla Safari Zone item / hidden-item flags (unreachable maps) -> the Night Safari's items;
    Fortree / Pacifidlog trade flags -> berry planting / Ridge Trail trade; Route 120's daily berry
    flag -> the plaza gardener (old names kept as aliases)
  - BERRY_TREE_NIGHT_SAFARI_1..6 = 90..95 (unused slots)
  - INGAME_TRADE_HORSEA (Pacifidlog, deleted) -> INGAME_TRADE_NIGHT_SAFARI_GOTHITA (Hoothoot -> Gothita)
  - Team Torrent smuggling bust: VAR_UNUSED_0x40DB -> VAR_NIGHT_SAFARI_BUST, FLAG_UNUSED_0x1DE ->
    FLAG_NIGHT_SAFARI_BUST_DONE, and six unused vanilla trainer slots (Luis .. Matthew, never placed on a
    Tosa map) -> the lookouts, four grove grunts and Shelly, with aliases for the old names

usage: python3 dev_scripts/tosa_maps/night_safari_constants.py
"""
import json
import os
import re
from collections import OrderedDict

ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))
P = lambda *p: os.path.join(ROOT, *p)


def edit(path, fn):
    s = open(P(path)).read()
    t = fn(s)
    if t != s:
        open(P(path), "w").write(t)
        print("edited", path)


FLAGS = [  # old, new
    ("FLAG_ITEM_SAFARI_ZONE_NORTH_WEST_TM_SOLAR_BEAM", "FLAG_ITEM_NIGHT_SAFARI_DUSK_STONE"),
    ("FLAG_ITEM_SAFARI_ZONE_NORTH_CALCIUM", "FLAG_ITEM_NIGHT_SAFARI_MOON_STONE"),
    ("FLAG_ITEM_SAFARI_ZONE_SOUTH_WEST_MAX_REVIVE", "FLAG_ITEM_NIGHT_SAFARI_BIG_MUSHROOM"),
    ("FLAG_ITEM_SAFARI_ZONE_NORTH_EAST_NUGGET", "FLAG_ITEM_NIGHT_SAFARI_LUMINOUS_MOSS"),
    ("FLAG_HIDDEN_ITEM_SAFARI_ZONE_SOUTH_EAST_FULL_RESTORE", "FLAG_HIDDEN_ITEM_NIGHT_SAFARI_STARDUST"),
    ("FLAG_HIDDEN_ITEM_SAFARI_ZONE_NORTH_EAST_RARE_CANDY", "FLAG_HIDDEN_ITEM_NIGHT_SAFARI_TINY_MUSHROOM"),
    ("FLAG_HIDDEN_ITEM_SAFARI_ZONE_NORTH_EAST_ZINC", "FLAG_HIDDEN_ITEM_NIGHT_SAFARI_HONEY"),
    ("FLAG_HIDDEN_ITEM_SAFARI_ZONE_SOUTH_EAST_PP_UP", "FLAG_HIDDEN_ITEM_NIGHT_SAFARI_STAR_PIECE"),
    ("FLAG_FORTREE_NPC_TRADE_COMPLETED", "FLAG_NIGHT_SAFARI_BERRIES_PLANTED"),
    ("FLAG_PACIFIDLOG_NPC_TRADE_COMPLETED", "FLAG_NIGHT_SAFARI_TRADE_DONE"),
    ("FLAG_DAILY_ROUTE_120_RECEIVED_BERRY", "FLAG_DAILY_NIGHT_SAFARI_BERRY"),
]
ALIAS_HEAD = "// Orchid Night Safari: vanilla flags reused (their maps are gone); old names kept so leftovers build."


def flags(s):
    if ALIAS_HEAD in s:
        return s
    for old, new in FLAGS:
        s, n = re.subn(r"#define %s( +)" % old,
                       lambda m: "#define %s%s" % (new, " " * max(1, len(old) + len(m.group(1)) - len(new))), s, count=1)
        assert n == 1, old
    anchor = "#define FLAG_ITEM_SAFARI_ZONE_SOUTH_EAST_BIG_PEARL FLAG_ITEM_HOLON_RUINS_HOUSE_STAR_PIECE\n"
    block = "\n" + ALIAS_HEAD + "\n" + "".join("#define %s %s\n" % (old, new) for old, new in FLAGS)
    assert anchor in s
    return s.replace(anchor, anchor + block)


def berry(s):
    if "BERRY_TREE_NIGHT_SAFARI_1" in s:
        return s
    anchor = "// Remainder are unused"
    block = "// Orchid Night Safari (Pokétopia)\n" + "".join(
        "#define BERRY_TREE_NIGHT_SAFARI_%d %d\n" % (i, 89 + i) for i in range(1, 7)) + "\n"
    return s.replace(anchor, block + anchor)


def trade_h(s):
    return s.replace("    INGAME_TRADE_HORSEA,\n", "    INGAME_TRADE_NIGHT_SAFARI_GOTHITA, // Orchid: was INGAME_TRADE_HORSEA (Pacifidlog)\n")


def trade_data(s):
    if "INGAME_TRADE_NIGHT_SAFARI_GOTHITA" in s:
        return s
    i = s.index("    [INGAME_TRADE_HORSEA] =")
    j = s.index("    },\n", i) + len("    },\n")
    new = """    [INGAME_TRADE_NIGHT_SAFARI_GOTHITA] =   // Orchid: the hermit on the Night Safari's Ridge Trail
    {
        .nickname = _("STELLA"),
        .species = SPECIES_GOTHITA,
        .ivs = {20, 24, 16, 28, 26, 18},
        .abilityNum = 0,
        .otId = 20614,
        .conditions = {5, 5, 30, 5, 5},
        .personality = 0x84,
        .heldItem = ITEM_NONE,
        .mailNum = 0,
        .otName = _("RAHIM"),
        .otGender = MALE,
        .sheen = 10,
        .requestedSpecies = SPECIES_HOOTHOOT
    },
"""
    return s[:i] + new + s[j:]


def mapsec_json(s):
    d = json.loads(s, object_pairs_hook=OrderedDict)
    for sec in d["map_sections"]:
        if sec["id"] in ("MAPSEC_SAFARI_ZONE", "MAPSEC_NIGHT_SAFARI"):
            sec.clear()
            sec.update(OrderedDict([("id", "MAPSEC_NIGHT_SAFARI"), ("name", "Night Safari"),
                                    ("x", 27), ("y", 14), ("width", 1), ("height", 1)]))
    return json.dumps(d, indent=2, ensure_ascii=False) + "\n"


def aliases(s):
    line = "#define MAPSEC_SAFARI_ZONE                   MAPSEC_NIGHT_SAFARI\n"
    if line in s:
        return s
    anchor = "#define MAPSEC_OUTCAST_ISLAND"
    return s.replace(anchor, line + anchor)


def tags(s):
    d = json.loads(s, object_pairs_hook=OrderedDict)
    for a in d["areas"]:
        if a["key"] in ("MAPSEC_SAFARI_ZONE", "MAPSEC_NIGHT_SAFARI"):
            a["key"] = a["id"] = "MAPSEC_NIGHT_SAFARI"
            a["name"] = "Night Safari"
            a["notes"] = "Pokétopia's night safari, behind the lodge in Corral City: four trails, open by day, safari after dark."
            a["habitat"] = "EAST"
    for k, v in list(d["mapAssign"].items()):
        pass
    for n in ("NightSafari_Gate", "NightSafari_Plaza", "NightSafari_RestHouse", "NightSafari_RiverbankTrail",
              "NightSafari_RainforestTrail", "NightSafari_GrasslandTrail", "NightSafari_RidgeTrail",
              "NightSafari_SmugglersGrove"):
        d["mapAssign"][n] = "MAPSEC_NIGHT_SAFARI"
    return json.dumps(d, indent=2, ensure_ascii=False) + "\n"


def safari_inc(s):
    s = s.replace("MAP_ROUTE121_SAFARI_ZONE_ENTRANCE, 2, 5", "MAP_NIGHT_SAFARI_GATE, 2, 5")
    s = s.replace('\t.string "Ding-dong! Time\'s up!\\n"\n\t.string "Your SAFARI Game is over.$"',
                  '\t.string "Ding-dong! Time\'s up!\\n"\n\t.string "That\'s the end of your Night Safari.$"')
    s = s.replace('\t.string "Would you like to exit the SAFARI\\n"\n\t.string "ZONE right now?$"',
                  '\t.string "Would you like to leave the\\n"\n\t.string "Night Safari right now?$"')
    return s


WILD_CHECK = """    // Orchid: the Night Safari's Pokémon only appear to paying visitors (safari mode, set at the lodge at night)
    if (gMapHeader.regionMapSectionId == MAPSEC_NIGHT_SAFARI && !GetSafariZoneFlag())
        return HEADER_NONE;

"""


def wild_c(s):
    if "MAPSEC_NIGHT_SAFARI" in s:
        return s
    anchor = "u16 GetCurrentMapWildMonHeaderId(void)\n{\n    u16 i;\n\n"
    assert anchor in s
    return s.replace(anchor, anchor + WILD_CHECK)


def habitats_c(s):
    if "MAPSEC_NIGHT_SAFARI" in s:
        return s
    old = "        mapsec_u16_t sec = Overworld_GetMapHeaderByGroupAndId(gWildMonHeaders[i].mapGroup, gWildMonHeaders[i].mapNum)->regionMapSectionId;\n"
    assert old in s
    return s.replace(old, old + "        if (sec == MAPSEC_NIGHT_SAFARI)   // Orchid: the Night Safari lists under Corral City\n"
                                "            sec = MAPSEC_CORRAL_CITY;\n")


BUST_VAR = ("#define VAR_UNUSED_0x40DB                                0x40DB // Unused Var\n",
            "#define VAR_NIGHT_SAFARI_BUST                            0x40DB // Orchid: Night Safari smuggling bust "
            "(0 none, 1 lookouts beaten, 2 Shelly beaten, 3 thanked at the lodge)\n")
BUST_FLAG = ("#define FLAG_UNUSED_0x1DE                    0x1DE // Unused Flag\n",
             "#define FLAG_NIGHT_SAFARI_BUST_DONE          0x1DE // Orchid: Team Torrent cleared out of the Night Safari grove\n")


def bust_var(s):
    return s.replace(*BUST_VAR)


def bust_flag(s):
    return s.replace(*BUST_FLAG)


TRAINERS = [  # old slot name, new name, party block
    ("TRAINER_LUIS", "TRAINER_NIGHT_SAFARI_LOOKOUTS", """Name: Grunts
Class: Team Aqua
Pic: Aqua Grunt M
Gender: Male
Music: Aqua
Double Battle: Yes
AI: Basic Trainer

Mightyena
Level: 34
IVs: 8 HP / 8 Atk / 8 Def / 8 SpA / 8 SpD / 8 Spe

Sharpedo
Level: 34
IVs: 8 HP / 8 Atk / 8 Def / 8 SpA / 8 SpD / 8 Spe
"""),
    ("TRAINER_DOMINIK", "TRAINER_NIGHT_SAFARI_GRUNT_1", """Name: Grunt
Class: Team Aqua
Pic: Aqua Grunt M
Gender: Male
Music: Aqua
Double Battle: No
AI: Basic Trainer

Golbat
Level: 34
IVs: 8 HP / 8 Atk / 8 Def / 8 SpA / 8 SpD / 8 Spe

Carvanha
Level: 35
IVs: 8 HP / 8 Atk / 8 Def / 8 SpA / 8 SpD / 8 Spe
"""),
    ("TRAINER_DOUGLAS", "TRAINER_NIGHT_SAFARI_GRUNT_2", """Name: Grunt
Class: Team Aqua
Pic: Aqua Grunt F
Gender: Female
Music: Aqua
Double Battle: No
AI: Basic Trainer

Liepard
Level: 35
IVs: 8 HP / 8 Atk / 8 Def / 8 SpA / 8 SpD / 8 Spe

Skuntank
Level: 35
IVs: 8 HP / 8 Atk / 8 Def / 8 SpA / 8 SpD / 8 Spe
"""),
    ("TRAINER_DARRIN", "TRAINER_NIGHT_SAFARI_GRUNT_3", """Name: Grunt
Class: Team Aqua
Pic: Aqua Grunt M
Gender: Male
Music: Aqua
Double Battle: No
AI: Basic Trainer

Krokorok
Level: 35
IVs: 8 HP / 8 Atk / 8 Def / 8 SpA / 8 SpD / 8 Spe

Mightyena
Level: 36
IVs: 8 HP / 8 Atk / 8 Def / 8 SpA / 8 SpD / 8 Spe
"""),
    ("TRAINER_JEROME", "TRAINER_NIGHT_SAFARI_GRUNT_4", """Name: Grunt
Class: Team Aqua
Pic: Aqua Grunt F
Gender: Female
Music: Aqua
Double Battle: No
AI: Basic Trainer

Tentacruel
Level: 36
IVs: 8 HP / 8 Atk / 8 Def / 8 SpA / 8 SpD / 8 Spe

Sharpedo
Level: 36
IVs: 8 HP / 8 Atk / 8 Def / 8 SpA / 8 SpD / 8 Spe
"""),
    ("TRAINER_MATTHEW", "TRAINER_NIGHT_SAFARI_SHELLY", """Name: Shelly
Class: Aqua Admin
Pic: Aqua Admin F
Gender: Female
Music: Aqua
Double Battle: No
AI: Basic Trainer

Golbat
Level: 37
IVs: 18 HP / 18 Atk / 18 Def / 18 SpA / 18 SpD / 18 Spe

Mightyena
Level: 37
IVs: 18 HP / 18 Atk / 18 Def / 18 SpA / 18 SpD / 18 Spe

Toxicroak
Level: 38
IVs: 18 HP / 18 Atk / 18 Def / 18 SpA / 18 SpD / 18 Spe

Sharpedo
Level: 39
IVs: 18 HP / 18 Atk / 18 Def / 18 SpA / 18 SpD / 18 Spe
"""),
]
TRAINER_HEAD = "// Orchid Night Safari: vanilla slots 151-154, 156-157 were reused for the Team Torrent bust."


def opponents(s):
    if TRAINER_HEAD in s:
        return s
    for old, new, _ in TRAINERS:
        s, n = re.subn(r"#define %s( +)(\d+)" % old,
                       lambda m: "#define %s%s%s" % (new, " " * max(1, len(old) + len(m.group(1)) - len(new)), m.group(2)),
                       s, count=1)
        assert n == 1, old
    anchor = "// Orchid: vanilla slots 10-17 were reused for the Inka Seawall trainers.\n"
    assert anchor in s
    block = TRAINER_HEAD + "\n" + "".join("#define %-38s %s\n" % (old, new) for old, new, _ in TRAINERS) + "\n"
    return s.replace(anchor, block + anchor)


def party(s):
    for old, new, body in TRAINERS:
        head = "=== %s ===\n" % new
        if head in s:
            i = s.index(head)
        else:
            i = s.index("=== %s ===\n" % old)
        j = s.index("\n=== ", i + 4) + 1
        s = s[:i] + head + body + "\n" + s[j:]
    return s


def main():
    edit("include/constants/flags.h", flags)
    edit("include/constants/berry.h", berry)
    edit("include/constants/trade.h", trade_h)
    edit("src/data/trade.h", trade_data)
    edit("src/data/region_map/region_map_sections.json", mapsec_json)
    edit("include/constants/region_map_section_aliases.h", aliases)
    edit("dev_scripts/region_map_tagger/tags.json", tags)
    edit("data/scripts/safari_zone.inc", safari_inc)
    edit("src/wild_encounter.c", wild_c)
    edit("src/pokedex_habitats.c", habitats_c)
    edit("include/constants/vars.h", bust_var)
    edit("include/constants/flags.h", bust_flag)
    edit("include/constants/opponents.h", opponents)
    edit("src/data/trainers.party", party)


if __name__ == "__main__":
    main()
