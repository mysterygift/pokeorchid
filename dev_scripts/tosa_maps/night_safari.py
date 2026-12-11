#!/usr/bin/env python3
"""
Pokétopia Night Safari (TODO.md: "Resort is home to the night safari"), reached from Corral City.

  Corral City  -- lodge door (new warp 8, north-west, cobble path to the station) -->
  NightSafari_Gate     vanilla Route 121 Safari Zone entrance room (restored from git history);
                       the counter trigger stops the player only at night (pay 500, 30 Safari
                       Balls, pick a trail for the tram or walk); by day it does nothing
  NightSafari_Plaza    hub: lodge back door, rest house, berry patch, trail signs
    west  -> NightSafari_RiverbankTrail    river + fishing, west bank needs Surf
    north -> NightSafari_RainforestTrail   dense forest -> east -> NightSafari_RidgeTrail
    east  -> NightSafari_GrasslandTrail    open plains  -> north -> NightSafari_RidgeTrail
  NightSafari_RestHouse                    (shared LAYOUT_ROUTE116_TUNNELERS_REST_HOUSE)
  NightSafari_SmugglersGrove               behind a gap in the Rainforest's north trees (Team Torrent bust)

  World layout of the connected outdoor maps (x, y of each map's top-left):
    Plaza (0, 0) 32x26, Riverbank (-36, 0) 36x32, Rainforest (0, -32) 40x32,
    Grassland (32, 0) 40x28, Ridge (40, -32) 36x32, Grove (0, -60) 40x28

  All of these live in their own map group, gMapGroup_NightSafari: WarpData.mapNum is an s8, so a
  map numbered 128+ in a group loads a garbage header (TosaRoutesAndInteriors already has 123 maps).

Team Torrent smuggling bust (VAR_NIGHT_SAFARI_BUST): by day two lookouts block the Rainforest gap
(double battle), then four grunts in side pockets of the grove trail, Shelly in the clearing, and a
cutscene (rangers + nurse tend the caged Pokémon, staff walk the player back to the lodge, entry is
free from then on). The gap is closed (trees, setmetatile) at night and in safari mode, so trainer
battles never mix with a safari. Active from the start; gate it on a story flag later if needed.

Every species on the trails is exclusive to the Night Safari (no family appears in any other table).
Wild Pokémon exist only in *_Night tables, and wild_encounter.c returns no header on
MAPSEC_NIGHT_SAFARI unless safari mode is on, so the trails are a quiet park by day and for anyone
who did not pay. Day-only NPCs carry FLAG_TEMP_1 and night-only NPCs FLAG_TEMP_2; every map's
ON_TRANSITION calls NightSafari_EventScript_DayNightObjects to set one of them.

Everything here uses existing metatiles of gTileset_General + gTileset_TosaPort (shared by most Tosa
outdoor maps; nothing in the tilesets changes).

Re-runnable: rewrites its own maps, layouts, scripts and encounter tables; the Corral City edit
is applied only once (checked by the lodge warp).
usage: python3 dev_scripts/tosa_maps/night_safari.py
"""
import json
import os
import sys
from collections import OrderedDict, deque

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import placeholders as PH        # noqa: E402
import dress                     # noqa: E402
import towns as TW               # noqa: E402

P = PH.P
G = lambda s: "OBJ_EVENT_GFX_" + s
MAPSEC = "MAPSEC_NIGHT_SAFARI"
MUSIC = "MUS_SAFARI_ZONE"
SOIL = 0x310C                           # General soft soil (MB_BERRY_TREE_SOIL), elevation 3
DAY, NIGHT = "FLAG_TEMP_1", "FLAG_TEMP_2"   # object flags: hidden at night / hidden by day

# ------------------------------------------------------------------ terrain (half resolution: 1 char = 2x2 metatiles)
#   X tree   . grass   T tall grass   P path   W water   R rock
RIVERBANK = """
XXXXXXXXXXXXXXXXXX
XXXWWWXX..TTTT..XX
XX.WWW.....TTTT..X
XX.WWW..PPPPPP...X
X..WWWW.P....P...X
X.WWWWW.P.TT.P....
X.WWWWW.PPPPPPPPPP
X..WWWW.P.TT......
XX.WWW..P....XX..X
XX..WWW.P.TT.XX..X
XXT.WWW.PPPPP....X
XXTT.WWW....P.TT.X
XX.T.WWWW...P.TTXX
XX...WWWW..PP....X
XXXX..WW....XX..XX
XXXXXXXXXXXXXXXXXX
"""
RAINFOREST = """
XXXXXXXXXXXX.XXXXXXX
XX..TTT.XXXX..TTT.XX
X..TTTT..XX..TTTT..X
X..TT..PPPPPP..TT..X
XX....PP.XX.PP....XX
XXX..PP..XX..PP..XXX
XX..PP..TTTT..PP....
X..PP..TTTTTT..PPPPP
X..P..XX.TT.XX..P...
X..P..XX....XX..P.XX
X..PP....WW....PP.XX
XX..PPP..WW..PPP..XX
XX.TT.PP....PP.TT.XX
XXTTT..PPPPPP..TTTXX
XXXXXX..P....XXXXXXX
XXXXXXX.P.XXXXXXXXXX
"""
GRASSLAND = """
XXXXXXXXXXXXX.P.XXXX
XXX..TTTTTT...P..XXX
XX..TTTTTTTT..P...XX
X..TTT.XX.TTT.P.TT.X
...TT..XX..TT.P.TTTX
PPPPPPPPPPPPPPP.TTTX
...TT.....P.....TT.X
X..TTTT...P..RR....X
X.TTTTTT..P..RR.TT.X
X.TTTTTT..PPPPPP.TTX
XX.TTTT..XX...P.TTXX
XX..TT...XX.TTP.T.XX
XXX.........TTPP..XX
XXXXXXXXXXXXXXXXXXXX
"""
RIDGE = """
XXXXXXXXXXXXXXXXXX
XX..TTT..RRR.X...X
X..TTTT..RRR.X...X
X..TT...PPPP.XXX.X
XX....PPRR.P.TT..X
XRR..PP.RR.P.TT..X
.RR..P.....PPPP..X
PPPPPP..TT....P..X
...TT...TTT...P..X
X.TTT..RR.....P.XX
X.TT...RR..PPPP.XX
XX....TT..P.....XX
XXRR..TT..P..RR.XX
XXRR......P..RR.XX
XXXXXXXX..P..XXXXX
XXXXXXXXX.P.XXXXXX
"""
PLAZA = """
XXXXXXX.P.XXXXXX
XXXX....P....XXX
XX.X....P..X...X
X.......P......X
X..X....P......X
X.......PPPPPPPP
PPPPPPPPPP.....X
X.......P...X..X
X..............X
X..........WW..X
X..........WW..X
X..............X
XXXXXXXXXXXXXXXX
"""
# the smugglers' grove behind the Rainforest's north trees: a winding trail with four side pockets (one grunt
# each, looking across the trail) up to a clearing with the crates and the caged Pokémon
GROVE = """
XXXXXXXXXXXXXXXXXXXX
XXX.PPP..PPP.XXXXXXX
XX...........XXXXXXX
XX...........XXXXXXX
XXX....P.....XXXXXXX
XXXXXXXPXXXXXXPXXXXX
XXXXXXXPPPPPPPPPPXXX
XXXXXXXXXXXXXXXXPXXX
XXXPPPPPPPPPPPPPPXXX
XXXPXXXXXXXXXXPXXXXX
XXXPPPPPPPPPPXXXXXXX
XXXXXXXPXXXXPXXXXXXX
XXXXXXXXXXXXPPXXXXXX
XXXXXXXXXXXXPXXXXXXX
"""
HALF = {"X": "X", ".": "G", "T": "T", "P": "P", "W": "W", "R": "R"}

# ------------------------------------------------------------------ text
SIGNS = {
    "Corral": "Pokétopia Night Safari\nTrails open all day. The safari starts after dark.",
    "PlazaBoard": "Night Safari Trail Map\nWest: Riverbank. North: Rainforest. East: Grassland and the Ridge.",
    "PlazaWest": "Riverbank Trail\nBring a rod. The river is busiest after dark.",
    "PlazaNorth": "Rainforest Trail\nMind the roots. Ghost and Poison Pokémon roam here.",
    "PlazaEast": "Grassland Trail\nOpen plains. The Ridge Trail climbs from the far side.",
    "Riverbank": "Riverbank Trail\nTadbulb light up the water on clear nights.",
    "Rainforest": "Rainforest Trail\nLitwick glow among the roots after dark.",
    "Grassland": "Grassland Trail\nThe Ridge Trail starts at the north gate.",
    "Ridge": "Ridge Trail\nLunatone drift over the high rocks when the moon is full.",
}


def tod(day, night):
    """A message that changes with the time of day."""
    return ("tod", day, night)


# per map: (gfx, x, y, move, when, text) - when: "day", "night" or "any"; text: str or tod()
PEOPLE = {
    "NightSafari_Plaza": [
        (G("WOMAN_5"), 18, 16, "down", "day",
         "Welcome to the Night Safari! By day it's a quiet park. The real show starts at 8 PM."),
        (G("SCHOOL_KID_M"), 25, 7, "wander", "day",
         "Our class came to sketch the trails. Everything's asleep, so I drew a lot of bushes."),
        (G("TOURIST_M"), 6, 7, "look", "day",
         "I took the train from Juran just for this. I'll stay up all night if I have to!"),
        (G("CAMERAMAN"), 27, 8, "look", "night",
         "No flash allowed on the trails. My best photo so far is a very dark bush."),
    ],
    "NightSafari_RestHouse": [
        (G("SCIENTIST_1"), 6, 5, "right", "any",
         "I study nocturnal Pokémon. Their eyes catch the light, so look for two little lamps."),
        (G("POKEMON_RANGER_M"), 3, 6, "look", "any",
         tod("Night shift starts at eight. I sleep here all day, so please don't tell my boss.",
             "Break time! The trails are busy tonight. Remember, a Safari Ball can't miss twice.")),
    ],
    "NightSafari_RiverbankTrail": [
        (G("FISHERMAN"), 14, 13, "left", "any",
         tod("The fish here only bite after dark. I come early to get the best spot.",
             "See that glow under the water? That's a Bellibolt. You'll need a Super Rod for that one!")),
        (G("BUG_CATCHER"), 24, 19, "wander", "day",
         "I saw a Wimpod carry off a whole sandwich once. It was faster than me!"),
        (G("POKEMON_RANGER_M"), 26, 8, "look", "night",
         "Pokémon that swim at night are hard to spot. Fish where the water glows."),
    ],
    "NightSafari_RainforestTrail": [
        (G("HEX_MANIAC"), 9, 18, "down", "day",
         "The Sinistea here rattle in the hollow trees at night. It's lovely, if you like being haunted."),
        (G("PICNICKER"), 30, 4, "look", "day",
         "It's so peaceful in the daytime. I nap under these trees between classes."),
        (G("BUG_CATCHER"), 18, 18, "wander", "night",
         "A Pumpkaboo followed me down the path just now. I think it wants to come home with me!"),
    ],
    "NightSafari_GrasslandTrail": [
        (G("CAMPER"), 14, 8, "look", "day",
         "Skorupi hide in this grass at night. Watch where you put your feet!"),
        (G("POKEFAN_M"), 24, 13, "down", "day",
         "My Boltund was born out here. It still runs laps whenever the moon comes up."),
        (G("POKEMON_RANGER_F"), 18, 13, "look", "night",
         "Elgyem come down to the plains at night. Some folk say they come from the stars."),
    ],
    "NightSafari_RidgeTrail": [
        (G("HIKER"), 13, 12, "look", "day",
         "This ridge is the best lookout on Pokétopia. On a clear day you can see the marina."),
        (G("BLACK_BELT"), 22, 19, "left", "day",
         "I train on these rocks at sunrise. The Maschiff keep stealing my snacks."),
        (G("PSYCHIC_M"), 20, 9, "down", "night",
         "The Chingling chime when the wind turns. It's going to be an interesting night."),
    ],
}

# items: (x, y, item, flag)
BALLS = {
    "NightSafari_RiverbankTrail": [(3, 9, "ITEM_LUMINOUS_MOSS", "FLAG_ITEM_NIGHT_SAFARI_LUMINOUS_MOSS")],
    "NightSafari_RainforestTrail": [(34, 3, "ITEM_BIG_MUSHROOM", "FLAG_ITEM_NIGHT_SAFARI_BIG_MUSHROOM")],
    "NightSafari_GrasslandTrail": [(4, 17, "ITEM_MOON_STONE", "FLAG_ITEM_NIGHT_SAFARI_MOON_STONE")],
    "NightSafari_RidgeTrail": [(5, 3, "ITEM_DUSK_STONE", "FLAG_ITEM_NIGHT_SAFARI_DUSK_STONE")],
}
HIDDEN = {
    "NightSafari_RiverbankTrail": [(33, 26, "ITEM_STARDUST", "FLAG_HIDDEN_ITEM_NIGHT_SAFARI_STARDUST")],
    "NightSafari_RainforestTrail": [(3, 18, "ITEM_TINY_MUSHROOM", "FLAG_HIDDEN_ITEM_NIGHT_SAFARI_TINY_MUSHROOM")],
    "NightSafari_GrasslandTrail": [(37, 13, "ITEM_HONEY", "FLAG_HIDDEN_ITEM_NIGHT_SAFARI_HONEY")],
    "NightSafari_RidgeTrail": [(31, 4, "ITEM_STAR_PIECE", "FLAG_HIDDEN_ITEM_NIGHT_SAFARI_STAR_PIECE")],
}
# berry trees on soil: (x, y, tree id, berry)
BERRIES = {
    "NightSafari_Plaza": [(9, 17, 90, "LEPPA"), (11, 17, 91, "LUM")],
    "NightSafari_RiverbankTrail": [(18, 27, 92, "KASIB"), (20, 27, 93, "PAYAPA")],
    "NightSafari_RainforestTrail": [(23, 21, 94, "COLBUR")],
    "NightSafari_GrasslandTrail": [(6, 23, 95, "DURIN")],
}

# tram drop-off point per trail (x, y), and sign position
TRAILS = OrderedDict([
    ("NightSafari_RiverbankTrail", dict(size=RIVERBANK, sign=(30, 11), tram=(29, 12), label="Riverbank")),
    ("NightSafari_RainforestTrail", dict(size=RAINFOREST, sign=(15, 27), tram=(16, 26), label="Rainforest")),
    ("NightSafari_GrasslandTrail", dict(size=GRASSLAND, sign=(4, 9), tram=(6, 10), label="Grassland")),
    ("NightSafari_RidgeTrail", dict(size=RIDGE, sign=(3, 13), tram=(4, 14), label="Ridge")),
])
CONNECTIONS = {
    "NightSafari_Plaza": [("left", "NightSafari_RiverbankTrail", 0), ("up", "NightSafari_RainforestTrail", 0),
                          ("right", "NightSafari_GrasslandTrail", 0)],
    "NightSafari_RiverbankTrail": [("right", "NightSafari_Plaza", 0)],
    "NightSafari_RainforestTrail": [("down", "NightSafari_Plaza", 0), ("right", "NightSafari_RidgeTrail", 0),
                                    ("up", "NightSafari_SmugglersGrove", 0)],
    "NightSafari_SmugglersGrove": [("down", "NightSafari_RainforestTrail", 0)],
    "NightSafari_GrasslandTrail": [("left", "NightSafari_Plaza", 0), ("up", "NightSafari_RidgeTrail", 8)],
    "NightSafari_RidgeTrail": [("left", "NightSafari_RainforestTrail", 0), ("down", "NightSafari_GrasslandTrail", -8)],
}


def snake_id(name):
    return "MAP_" + PH.snake(name).replace("NIGHT_SAFARI_", "NIGHT_SAFARI_")


def map_const(name):
    # NightSafari_RiverbankTrail -> MAP_NIGHT_SAFARI_RIVERBANK_TRAIL
    return "MAP_" + PH.snake(name)


def layout_const(name):
    return "LAYOUT_" + PH.snake(name)


# ------------------------------------------------------------------ building blocks copied from Corral City
def corral_blocks():
    lay = PH.load_layouts()["LAYOUT_CORRAL_CITY"]
    return PH.read_bin(P(lay["blockdata_filepath"])), lay["width"]


def cut(v, w, x0, y0, bw, bh):
    return [[v[(y0 + j) * w + x0 + i] for i in range(bw)] for j in range(bh)]


CV, CW = corral_blocks()
LODGE = cut(CV, CW, 33, 6, 6, 4)            # Corral's wide purple house; door at (2, 3)
REST = cut(CV, CW, 18, 10, 4, 4)            # Corral's red house; door at (1, 3)


# ------------------------------------------------------------------ canvas helpers
def half_canvas(text):
    rows = [r for r in text.strip("\n").split("\n")]
    hw, hh = len(rows[0]), len(rows)
    assert all(len(r) == hw for r in rows), "ragged ascii"
    cv = PH.Canvas(hw * 2, hh * 2, "G")
    for y, row in enumerate(rows):
        for x, c in enumerate(row):
            cv.rect(x * 2, y * 2, x * 2 + 1, y * 2 + 1, HALF[c])
    return cv


def collision(blocks, w, h):
    return [[(blocks[y * w + x] >> 10) & 3 for x in range(w)] for y in range(h)]


def reach(blocks, w, h, start, blocked=()):
    col = collision(blocks, w, h)
    seen = {start}
    q = deque([start])
    while q:
        x, y = q.popleft()
        for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)):
            n = (x + dx, y + dy)
            if 0 <= n[0] < w and 0 <= n[1] < h and n not in seen and not col[n[1]][n[0]] and n not in blocked:
                seen.add(n)
                q.append(n)
    return seen


def preview(name, blocks, w, h, marks):
    col = collision(blocks, w, h)
    out = []
    for y in range(h):
        row = ""
        for x in range(w):
            if (x, y) in marks:
                row += marks[(x, y)]
            else:
                mt = blocks[y * w + x] & 0x3FF
                c = dress.CLASS.get(mt, "")
                row += "#" if col[y][x] else ("w" if c in ("Q", "W") else ":" if c == "P" else
                                              "," if c == "T" else "s" if mt == SOIL & 0x3FF else ".")
        out.append(row)
    print("== %s %dx%d" % (name, w, h))
    print("\n".join(out))


# ------------------------------------------------------------------ writers
def write_layout(name, w, h, blocks, primary="gTileset_General", secondary="gTileset_TosaPort", border=None):
    """blocks=None registers a layout whose .bin files are already in the repo (the gate room)"""
    if blocks is not None:
        PH.write_bin(P("data", "layouts", name, "map.bin"), blocks)
        PH.write_bin(P("data", "layouts", name, "border.bin"), border or PH.OUTDOOR[2])
    lj_path = P("data", "layouts", "layouts.json")
    lj = json.load(open(lj_path), object_pairs_hook=OrderedDict)
    lid = layout_const(name)
    entry = OrderedDict([
        ("id", lid), ("name", name + "_Layout"), ("width", w), ("height", h),
        ("primary_tileset", primary), ("secondary_tileset", secondary),
        ("border_filepath", "data/layouts/%s/border.bin" % name),
        ("blockdata_filepath", "data/layouts/%s/map.bin" % name), ("layout_version", "emerald")])
    for i, l in enumerate(lj["layouts"]):
        if l.get("id") == lid:
            lj["layouts"][i] = entry
            break
    else:
        lj["layouts"].append(entry)
    PH.write_json(lj_path, lj)
    return lid


def obj(gfx, x, y, move, script, flag="0", elev=3, local_id=None, sight=None):
    o = TW.obj(gfx, x, y, elev, move, script)
    o["flag"] = flag
    if sight:
        o["trainer_type"] = "TRAINER_TYPE_NORMAL"
        o["trainer_sight_or_berry_tree_id"] = str(sight)
    if local_id:
        o = OrderedDict([("local_id", local_id)] + list(o.items()))
    return o


def item_ball(x, y, item, flag):
    o = obj(G("ITEM_BALL"), x, y, "MOVEMENT_TYPE_NONE", "Common_EventScript_FindItem", flag)
    o["trainer_sight_or_berry_tree_id"] = item
    return o


def berry_tree(x, y, tree):
    o = obj(G("BERRY_TREE"), x, y, "MOVEMENT_TYPE_BERRY_TREE_GROWTH", "BerryTreeScript")
    o["trainer_sight_or_berry_tree_id"] = "BERRY_TREE_NIGHT_SAFARI_%d" % (tree - 89)
    return o


def sign_ev(x, y, script):
    return OrderedDict([("type", "sign"), ("x", x), ("y", y), ("elevation", 0),
                        ("player_facing_dir", "BG_EVENT_PLAYER_FACING_ANY"), ("script", script)])


def hidden_ev(x, y, item, flag):
    return OrderedDict([("type", "hidden_item"), ("x", x), ("y", y), ("elevation", 3), ("item", item),
                        ("flag", flag)])


def warp_ev(x, y, dest, warp_id, elev=0):
    return OrderedDict([("x", x), ("y", y), ("elevation", elev), ("dest_map", dest), ("dest_warp_id", str(warp_id))])


def write_map(name, layout, map_type, objects, warps, coords, bgs, connections, show_name=True, music=MUSIC):
    m = OrderedDict([
        ("id", map_const(name)), ("name", name), ("layout", layout), ("music", music),
        ("region", "REGION_HOENN"), ("region_map_section", MAPSEC), ("requires_flash", False),
        ("weather", "WEATHER_SUNNY" if map_type == "MAP_TYPE_ROUTE" else "WEATHER_NONE"),
        ("map_type", map_type), ("allow_cycling", False), ("allow_escaping", False), ("allow_running", True),
        ("show_map_name", show_name), ("battle_scene", "MAP_BATTLE_SCENE_NORMAL"),
        ("connections", [OrderedDict([("map", map_const(mp)), ("offset", off), ("direction", d)])
                         for d, mp, off in connections] or None),
        ("object_events", objects), ("warp_events", warps), ("coord_events", coords), ("bg_events", bgs)])
    PH.write_json(P("data", "maps", name, "map.json"), m)


def pory_text(t):
    return t.replace('"', "'")


def say(label, text, kind="MSGBOX_NPC"):
    if isinstance(text, tuple):
        _, d, n = text
        return ('\nscript %s {\n    lock\n    faceplayer\n    gettimeofday\n    if (var(VAR_0x8000) == TIME_NIGHT) {\n'
                '        msgbox(format("%s"))\n    } else {\n        msgbox(format("%s"))\n    }\n    release\n}\n'
                % (label, pory_text(n), pory_text(d)))
    return TW.msg(label, text, kind)


def people_events(name):
    objs, pory = [], ""
    for n, (gfx, x, y, move, when, text) in enumerate(PEOPLE.get(name, []), 1):
        label = "%s_EventScript_Person%d" % (name, n)
        flag = {"day": DAY, "night": NIGHT, "any": "0"}[when]
        objs.append(obj(gfx, x, y, move, label, flag))
        pory += say(label, text)
    return objs, pory


def standard_events(name):
    objs, pory = people_events(name)
    objs += [item_ball(*b) for b in BALLS.get(name, [])]
    objs += [berry_tree(x, y, t) for x, y, t, _ in BERRIES.get(name, [])]
    bgs = [hidden_ev(*h) for h in HIDDEN.get(name, [])]
    return objs, bgs, pory


MAPSCRIPTS = """mapscripts %s_MapScripts {
    MAP_SCRIPT_ON_TRANSITION {
        call(NightSafari_EventScript_DayNightObjects)
    }
}
"""


def event_tiles(objs, bgs, extra=()):
    return [(o["x"], o["y"]) for o in objs] + [(b["x"], b["y"]) for b in bgs] + list(extra)


def finish_outdoor(name, cv, events, soil, seed_flowers):
    blocks = PH.render(cv, "reserve")
    for (x, y) in soil:
        blocks[y * cv.w + x] = SOIL
    blocks = dress.apply(blocks, cv.w, cv.h, "dirt", events, name, ledges=0, flowers=seed_flowers, rocks=False,
                         groves=0)
    for (x, y) in soil:                      # dress may turn soil into flowers; put it back
        blocks[y * cv.w + x] = SOIL
    return blocks


def check(name, blocks, w, h, start, must_reach, solid_objs, allow_unreached=()):
    got = reach(blocks, w, h, start, set(solid_objs))
    bad = []
    for (x, y) in must_reach:
        # reachable if the tile itself or a neighbour (for objects / signs) is reachable
        if not any((x + dx, y + dy) in got for dx, dy in ((0, 0), (1, 0), (-1, 0), (0, 1), (0, -1))):
            if (x, y) not in allow_unreached:
                bad.append((x, y))
    if bad:
        raise SystemExit("%s: unreachable %s" % (name, bad))


# ------------------------------------------------------------------ the maps
def build_plaza():
    name = "NightSafari_Plaza"
    cv = half_canvas(PLAZA)
    W_, H_ = cv.w, cv.h
    # lodge back (door 15, 21) and rest house (door 5, 19)
    lx, ly = 13, 18
    cv.stamp(lx, ly, LODGE)
    rx, ry = 4, 16
    cv.stamp(rx, ry, REST)
    for x in range(lx - 1, lx + 7):          # keep the plot round the buildings clear of trees / water
        for y in range(ly - 1, ly + 4):
            cv.set(x, y, "G")
    # paths: from the lodge door down and round to the hub, from the rest house door to the hub
    cv.rect(15, 22, 16, 23, "P")
    cv.rect(10, 22, 21, 23, "P")
    cv.rect(20, 14, 21, 23, "P")
    cv.rect(16, 13, 21, 14, "P")
    cv.rect(5, 20, 6, 23, "P")
    cv.rect(5, 22, 10, 23, "P")
    soil = [(x, 17) for x in (9, 10, 11)]
    for s in soil:
        cv.set(s[0], s[1], "G")
    signs = {"PlazaBoard": (22, 15), "PlazaWest": (2, 11), "PlazaNorth": (15, 2), "PlazaEast": (29, 9)}
    for s, (x, y) in signs.items():
        cv.stamp(x, y, [[PH.SIGN]])
    objs, bgs, pory = standard_events(name)
    gardener = obj(G("OLD_WOMAN"), 12, 17, "left", name + "_EventScript_Gardener", DAY)
    ranger = obj(G("POKEMON_RANGER_F"), 18, 16, "down", name + "_EventScript_NightRanger", NIGHT)
    objs = [gardener, ranger] + objs
    bgs += [sign_ev(x, y, "%s_EventScript_%s" % (name, s)) for s, (x, y) in signs.items()]
    warps = [warp_ev(15, 21, "MAP_NIGHT_SAFARI_GATE", 0), warp_ev(5, 19, "MAP_NIGHT_SAFARI_REST_HOUSE", 0)]
    events = event_tiles(objs, bgs, [(15, 21), (15, 22), (5, 19), (5, 20)])
    blocks = finish_outdoor(name, cv, events, soil, 10)
    marks = {(o["x"], o["y"]): "@" for o in objs}
    marks.update({(w["x"], w["y"]): "D" for w in warps})
    preview(name, blocks, W_, H_, marks)
    check(name, blocks, W_, H_, (15, 22), events + [(0, 12), (16, 0), (31, 10)],
          [(o["x"], o["y"]) for o in objs if o["graphics_id"] != G("BERRY_TREE")])
    lid = write_layout(name, W_, H_, blocks)
    write_map(name, lid, "MAP_TYPE_ROUTE", objs, warps, [], bgs, CONNECTIONS[name])
    for s in signs:
        pory += TW.msg("%s_EventScript_%s" % (name, s), SIGNS[s], "MSGBOX_SIGN")
    TW.write_pory(name, MAPSCRIPTS % name + PLAZA_PORY + pory)
    return name


def build_trail(name, spec):
    cv = half_canvas(spec["size"])
    W_, H_ = cv.w, cv.h
    soil = [(x, y) for x, y, _, _ in BERRIES.get(name, [])]
    for (x, y) in soil:
        assert cv.t[y][x] in "GT", (name, x, y, cv.t[y][x])
    sx, sy = spec["sign"]
    cv.stamp(sx, sy, [[PH.SIGN]])
    objs, bgs, pory = standard_events(name)
    if name == "NightSafari_RidgeTrail":
        objs.append(obj(G("EXPERT_M"), 32, 3, "down", name + "_EventScript_Trader"))
        pory += TRADER_PORY
    mapscripts = MAPSCRIPTS % name
    if name == "NightSafari_RainforestTrail":
        bust_objs, mapscripts, extra = rainforest_bust()
        objs += bust_objs
        pory += extra
    bgs.append(sign_ev(sx, sy, name + "_EventScript_Sign"))
    events = event_tiles(objs, bgs, [spec["tram"]])
    blocks = finish_outdoor(name, cv, events, soil, W_ * H_ // 220)
    if name == "NightSafari_RainforestTrail":
        for (x, y) in GAP:
            assert not (blocks[y * W_ + x] >> 10) & 3, ("gap blocked", x, y)
    marks = {(o["x"], o["y"]): "@" for o in objs}
    marks[spec["tram"]] = "*"
    preview(name, blocks, W_, H_, marks)
    unreached = [(b[0], b[1]) for b in BALLS.get(name, []) if name == "NightSafari_RiverbankTrail"]   # Surf only
    check(name, blocks, W_, H_, spec["tram"], events, [(o["x"], o["y"]) for o in objs if (o["x"], o["y"]) not in GAP],
          unreached + list(GAP))
    lid = write_layout(name, W_, H_, blocks)
    write_map(name, lid, "MAP_TYPE_ROUTE", objs, [], [], bgs, CONNECTIONS[name])
    pory += TW.msg(name + "_EventScript_Sign", SIGNS[spec["label"]], "MSGBOX_SIGN")
    TW.write_pory(name, mapscripts + pory)
    return name


def build_gate():
    name = "NightSafari_Gate"
    objs = [
        obj(G("PICNICKER"), 8, 2, "down", name + "_EventScript_Attendant"),
        obj(G("CAMPER"), 10, 2, "down", name + "_EventScript_Guide"),
        obj(G("MART_EMPLOYEE"), 17, 9, "left", name + "_EventScript_GiftShop"),
        obj(G("TOURIST_F"), 4, 2, "down", name + "_EventScript_Tourist"),
    ]
    warps = [warp_ev(2, 5, "MAP_NIGHT_SAFARI_PLAZA", 0), warp_ev(3, 5, "MAP_NIGHT_SAFARI_PLAZA", 0),
             warp_ev(14, 13, "MAP_DYNAMIC", "WARP_ID_DYNAMIC"), warp_ev(15, 13, "MAP_DYNAMIC", "WARP_ID_DYNAMIC")]
    # back out to Corral City or the Battle Park, whichever the player came in by (NightSafari_RememberEntrance)
    coords = [OrderedDict([("type", "trigger"), ("x", 8), ("y", 4), ("elevation", 3), ("var", "VAR_TEMP_1"),
                           ("var_value", "0"), ("script", name + "_EventScript_CounterTrigger")])]
    lid = write_layout(name, 18, 14, None, "gTileset_Building", "gTileset_Shop")   # Route 121 Safari Zone entrance
    write_map(name, lid, "MAP_TYPE_INDOOR", objs, warps, coords, [], [], show_name=False)
    TW.write_pory(name, GATE_PORY)
    return name


def build_rest_house():
    name = "NightSafari_RestHouse"
    objs, pory = people_events(name)
    warps = [warp_ev(4, 8, "MAP_NIGHT_SAFARI_PLAZA", 1), warp_ev(5, 8, "MAP_NIGHT_SAFARI_PLAZA", 1)]
    write_map(name, "LAYOUT_ROUTE116_TUNNELERS_REST_HOUSE", "MAP_TYPE_INDOOR", objs, warps, [], [], [],
              show_name=False)
    TW.write_pory(name, MAPSCRIPTS % name + pory)
    return name


# ------------------------------------------------------------------ Team Torrent's smuggling ring
# VAR_NIGHT_SAFARI_BUST: 0 lookouts guard the gap by day, 1 lookouts beaten (grove open), 2 Shelly beaten (thanks
# waiting at the lodge), 3 done (rangers guard the gap, entry is free).  The gap is open by day before the bust
# and closed (trees) at night or in safari mode, so trainer battles never happen during a safari.
GAP = [(24, 0), (25, 0), (24, 1), (25, 1)]
GAP_TREES = [(x, y, PH.TREE[(x % 2, y % 2)] & 0x3FF) for x, y in GAP]
CRATE, CRATE_LABEL, CRATE_FRONT, CRATE_LABEL_FRONT = 0x32E, 0x32F, 0x336, 0x337   # TosaPort crates (on path floor)
BUST = "VAR_NIGHT_SAFARI_BUST"
DONE = "FLAG_NIGHT_SAFARI_BUST_DONE"
RF = "NightSafari_RainforestTrail"
SG = "NightSafari_SmugglersGrove"


def rainforest_bust():
    objs = [
        obj(G("AQUA_MEMBER_M"), 24, 1, "down", RF + "_EventScript_Lookout", "FLAG_TEMP_3",
            local_id="LOCALID_NIGHT_SAFARI_LOOKOUT_1"),
        obj(G("AQUA_MEMBER_F"), 25, 1, "down", RF + "_EventScript_Lookout", "FLAG_TEMP_3",
            local_id="LOCALID_NIGHT_SAFARI_LOOKOUT_2"),
        obj(G("POKEMON_RANGER_M"), 24, 1, "down", RF + "_EventScript_GapRangerM", "FLAG_TEMP_4"),
        obj(G("POKEMON_RANGER_F"), 25, 1, "down", RF + "_EventScript_GapRangerF", "FLAG_TEMP_4"),
    ]
    mapscripts = """mapscripts %s_MapScripts {
    MAP_SCRIPT_ON_TRANSITION {
        call(NightSafari_EventScript_DayNightObjects)
        call(%s_EventScript_BustObjects)
    }
    MAP_SCRIPT_ON_LOAD {
        call(%s_EventScript_SetGap)
    }
}
""" % (RF, RF, RF)
    close = "\n".join("    setmetatile(%d, %d, 0x%03X, TRUE)" % t for t in GAP_TREES)
    pory = """
script RF_EventScript_BustObjects {
    setflag(FLAG_TEMP_3)
    setflag(FLAG_TEMP_4)
    if (var(BUST) >= 2) {
        clearflag(FLAG_TEMP_4)
    } elif (var(BUST) == 0 && !flag(FLAG_SYS_SAFARI_MODE)) {
        gettimeofday
        if (var(VAR_0x8000) != TIME_NIGHT) {
            clearflag(FLAG_TEMP_3)
        }
    }
    return
}

script RF_EventScript_SetGap {
    if (var(BUST) >= 2) {
        return
    }
    if (flag(FLAG_SYS_SAFARI_MODE)) {
        goto(RF_EventScript_CloseGap)
    }
    if (var(BUST) == 1) {
        return
    }
    gettimeofday
    if (var(VAR_0x8000) == TIME_NIGHT) {
        goto(RF_EventScript_CloseGap)
    }
    return
}

script RF_EventScript_CloseGap {
CLOSE
    return
}

script RF_EventScript_Lookout {
    trainerbattle_double(TRAINER_NIGHT_SAFARI_LOOKOUTS, RF_Text_LookoutIntro, RF_Text_LookoutDefeat, RF_Text_LookoutNotEnough, RF_EventScript_LookoutsFlee)
    release
}

movement RF_Movement_Flee {
    walk_fast_up * 3
}

script RF_EventScript_LookoutsFlee {
    msgbox(format("We're only the lookouts! Shelly is going to have our heads for this!"))
    closemessage
    applymovement(LOCALID_NIGHT_SAFARI_LOOKOUT_1, RF_Movement_Flee)
    applymovement(LOCALID_NIGHT_SAFARI_LOOKOUT_2, RF_Movement_Flee)
    waitmovement(0)
    removeobject(LOCALID_NIGHT_SAFARI_LOOKOUT_1)
    removeobject(LOCALID_NIGHT_SAFARI_LOOKOUT_2)
    setvar(BUST, 1)
    releaseall
}

text RF_Text_LookoutIntro {
    format("There's nothing between these trees but more trees, kid. Keep walking.\\pStill here? Then Team Torrent will make you leave!")
}

text RF_Text_LookoutDefeat {
    format("No way! We were supposed to keep people out!")
}

text RF_Text_LookoutNotEnough {
    format("Just one Pokémon? Turn around and pretend you never saw us.")
}

script RF_EventScript_GapRangerM {
    msgbox(format("This path is closed while the rescued Pokémon recover. Thank you again for what you did."), MSGBOX_NPC)
}

script RF_EventScript_GapRangerF {
    msgbox(format("We're checking every trail for more smuggling routes. Team Torrent won't use this park again."), MSGBOX_NPC)
}
""".replace("RF_", RF + "_").replace("BUST", BUST).replace("CLOSE", close)
    return objs, mapscripts, pory


GROVE_GRUNTS = [  # (gfx, x, y, facing, intro, defeat, after)
    ("AQUA_MEMBER_M", 26, 24, "left",
     "Who let you through? Those lookouts must be napping again.",
     "I only signed up to carry crates!",
     "The boss is waiting in the clearing. You'll be sorry you met her."),
    ("AQUA_MEMBER_F", 14, 22, "up",
     "Those crates are full of rare Pokémon from overseas. Each one is worth more than you!",
     "Ugh, and I broke a nail on that last crate too.",
     "Tourists come at night and never notice a thing. The safari is the perfect cover."),
    ("AQUA_MEMBER_M", 28, 18, "up",
     "The safari staff never come this far in. Nobody will hear you shout.",
     "Okay, somebody might have heard that.",
     "We grab a few Pokémon from the trails on our way out too. Nobody ever counts them."),
    ("AQUA_MEMBER_F", 28, 11, "down",
     "Team Torrent says people should leave Tosa to the Pokémon. Honestly, I'm here for the pay.",
     "Fine, fine. You win this round.",
     "Shelly hates being interrupted. Good luck in there."),
]
# the cutscene camera sits on (14, 6): keep the crates, caged Pokémon and rescuers within x 7-21, y 2-5
SMUGGLED = [("GLIMMET", 8, 4, "is huddled against its crate. Its crystals have gone dull."),
            ("KOMALA", 10, 4, "is fast asleep on a crate, still clutching its log."),
            ("SINISTEA", 18, 4, "rattles nervously inside a chipped teacup."),
            ("TADBULB", 20, 4, "is flickering weakly. Its light is almost out.")]
GROVE_CRATES = [(8, 2, CRATE), (8, 3, CRATE_FRONT), (9, 2, CRATE_LABEL), (9, 3, CRATE_LABEL_FRONT), (10, 3, CRATE),
                (12, 3, CRATE_LABEL), (18, 3, CRATE), (19, 2, CRATE), (19, 3, CRATE_FRONT), (20, 2, CRATE_LABEL),
                (20, 3, CRATE_LABEL_FRONT), (22, 3, CRATE),
                (27, 25, CRATE), (15, 23, CRATE_LABEL), (29, 19, CRATE), (29, 10, CRATE_LABEL)]
RESCUERS = [  # (gfx, x, y, facing, local id)
    ("POKEMON_RANGER_M", 8, 5, "up", "LOCALID_NIGHT_SAFARI_RANGER_M"),
    ("NURSE", 10, 5, "up", "LOCALID_NIGHT_SAFARI_NURSE"),
    ("POKEMON_RANGER_F", 20, 5, "up", "LOCALID_NIGHT_SAFARI_RANGER_F"),
    ("PICNICKER", 14, 11, "up", "LOCALID_NIGHT_SAFARI_ATTENDANT"),
    ("CAMPER", 15, 11, "up", "LOCALID_NIGHT_SAFARI_GUIDE"),
]
SHOWDOWN = [(14, 10), (15, 10)]


def grove_pory(name):
    out = """mapscripts %s_MapScripts {
    MAP_SCRIPT_ON_TRANSITION {
        setflag(FLAG_TEMP_5)
    }
}
""" % name
    for i, (_, _, _, _, intro, defeat, after) in enumerate(GROVE_GRUNTS, 1):
        L = "%s_%%s_Grunt%d" % (name, i)
        out += """
script %s {
    trainerbattle_single(TRAINER_NIGHT_SAFARI_GRUNT_%d, %s, %s)
    msgbox(%s, MSGBOX_AUTOCLOSE)
}

text %s { format("%s") }
text %s { format("%s") }
text %s { format("%s") }
""" % (L % "EventScript", i, L % "Text" + "Intro", L % "Text" + "Defeat", L % "Text" + "After",
       L % "Text" + "Intro", pory_text(intro), L % "Text" + "Defeat", pory_text(defeat),
       L % "Text" + "After", pory_text(after))
    for sp, _, _, line in SMUGGLED:
        out += """
script %s_EventScript_%s {
    lock
    faceplayer
    playmoncry(SPECIES_%s, CRY_MODE_NORMAL)
    msgbox(format("The %s %s"))
    waitmoncry
    release
}
""" % (name, sp.capitalize(), sp, sp.capitalize(), line)
    removes = "\n".join("    removeobject(LOCALID_NIGHT_SAFARI_GROVE_GRUNT_%d)" % i for i in range(1, 5))
    adds = "\n".join("    addobject(%s)" % r[4] for r in RESCUERS)
    out += """
script SG_EventScript_Rescuer {
    msgbox(format("Easy now. You're safe."), MSGBOX_NPC)
}

script SG_EventScript_ShellyTalk {
    msgbox(format("SHELLY: Go home, kid. This is no place for tourists."), MSGBOX_NPC)
}

movement SG_Movement_StepLeft {
    walk_left
}

movement SG_Movement_StepUp {
    walk_up
}

movement SG_Movement_StepDown {
    walk_down
}

movement SG_Movement_IntoClearing {
    walk_up * 3
}

movement SG_Movement_AttendantIn {
    walk_up * 4
}

movement SG_Movement_GuideIn {
    walk_up * 3
}

script SG_EventScript_Showdown {
    lockall
    getplayerxy(VAR_0x8004, VAR_0x8005)
    if (var(VAR_0x8004) == 15) {
        applymovement(OBJ_EVENT_ID_PLAYER, SG_Movement_StepLeft)
        waitmovement(0)
    }
    applymovement(OBJ_EVENT_ID_PLAYER, SG_Movement_StepUp)
    waitmovement(0)
    playse(SE_PIN)
    applymovement(LOCALID_NIGHT_SAFARI_SHELLY, Common_Movement_ExclamationMark)
    waitmovement(0)
    applymovement(LOCALID_NIGHT_SAFARI_SHELLY, SG_Movement_StepDown)
    waitmovement(0)
    msgbox(format("SHELLY: So you're the kid who got past my lookouts. The Night Safari makes such a nice front door, don't you think?"))
    msgbox(format("SHELLY: Every Pokémon in these crates is already sold. I won't let some tourist ruin the deal!"))
    trainerbattle_no_intro(TRAINER_NIGHT_SAFARI_SHELLY, SG_Text_ShellyDefeat)
    msgbox(format("SHELLY: Leave the cargo! Everyone, pull out now!"))
    closemessage
    fadescreen(FADE_TO_BLACK)
    removeobject(LOCALID_NIGHT_SAFARI_SHELLY)
REMOVES
    applymovement(OBJ_EVENT_ID_PLAYER, SG_Movement_IntoClearing)
    waitmovement(0)
    setflag(DONE)
    setvar(BUST, 2)
    clearflag(FLAG_TEMP_5)
ADDS
    delay(30)
    fadescreen(FADE_FROM_BLACK)
    msgbox(format("RANGER: Ranger patrol, nobody move! They've gone already? Did you take on that whole gang by yourself?"))
    msgbox(format("NURSE: These poor things are cold and frightened, but they'll be fine. I'll check each of them over right here."))
    msgbox(format("RANGER: Some were shipped in from overseas, and some were taken from these trails. We'll make sure every one gets home."))
    closemessage
    applymovement(LOCALID_NIGHT_SAFARI_ATTENDANT, SG_Movement_AttendantIn)
    waitmovement(0)
    applymovement(LOCALID_NIGHT_SAFARI_GUIDE, SG_Movement_GuideIn)
    applymovement(OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterDown)
    waitmovement(0)
    msgbox(format("We had no idea this was going on under our noses. Come on, {PLAYER}, we'll walk you back to the lodge."))
    closemessage
    fadescreen(FADE_TO_BLACK)
    warp(MAP_NIGHT_SAFARI_GATE, 8, 4)
    waitstate
}

text SG_Text_ShellyDefeat {
    format("Tch! You've cost us an entire shipment.")
}
""".replace("SG_", name + "_").replace("REMOVES", removes).replace("ADDS", adds).replace("BUST", BUST).replace(
        "DONE", DONE)
    return out


def build_grove():
    name = SG
    cv = half_canvas(GROVE)
    W_, H_ = cv.w, cv.h
    assert W_ == 40, "grove must match the Rainforest's width (connection offset 0)"
    for (x, y, mt) in GROVE_CRATES:
        assert cv.t[y][x] == "P", ("crate off the path floor", x, y)
    objs = []
    for i, (gfx, x, y, face, *_ ) in enumerate(GROVE_GRUNTS, 1):
        objs.append(obj(G(gfx), x, y, face, "%s_EventScript_Grunt%d" % (name, i), DONE,
                        local_id="LOCALID_NIGHT_SAFARI_GROVE_GRUNT_%d" % i, sight=3))
    objs.append(obj(G("AQUA_MEMBER_F"), 14, 7, "down", name + "_EventScript_ShellyTalk", DONE,
                    local_id="LOCALID_NIGHT_SAFARI_SHELLY"))
    for sp, x, y, _ in SMUGGLED:
        objs.append(obj("OBJ_EVENT_GFX_SPECIES(%s)" % sp, x, y, "down", "%s_EventScript_%s" % (name, sp.capitalize())))
    for gfx, x, y, face, lid in RESCUERS:
        objs.append(obj(G(gfx), x, y, face, name + "_EventScript_Rescuer", "FLAG_TEMP_5", local_id=lid))
    coords = [OrderedDict([("type", "trigger"), ("x", x), ("y", y), ("elevation", 3), ("var", BUST),
                           ("var_value", "1"), ("script", name + "_EventScript_Showdown")]) for x, y in SHOWDOWN]
    crate_tiles = [(x, y) for x, y, _ in GROVE_CRATES]
    events = event_tiles(objs, [], crate_tiles + SHOWDOWN + [(24, 27), (25, 27)])
    blocks = finish_outdoor(name, cv, events, [], 6)
    for (x, y, mt) in GROVE_CRATES:
        blocks[y * W_ + x] = mt | (1 << 10) | (3 << 12)
    marks = {(o["x"], o["y"]): "@" for o in objs}
    marks.update({(x, y): "c" for x, y in crate_tiles})
    marks.update({t: "!" for t in SHOWDOWN})
    preview(name, blocks, W_, H_, marks)
    # everything reachable from the entrance; each grunt's sight line crosses the whole (2-wide) trail
    check(name, blocks, W_, H_, (24, 27), events + [(14, 8)], [(o["x"], o["y"]) for o in objs if "LOCALID_NIGHT_SAFARI_SHELLY" != o.get("local_id")
                                                               and o["flag"] != "FLAG_TEMP_5"], crate_tiles)
    col = collision(blocks, W_, H_)
    step = {"left": (-1, 0), "right": (1, 0), "up": (0, -1), "down": (0, 1)}
    for gfx, x, y, face, *_ in GROVE_GRUNTS:
        dx, dy = step[face]
        lane = [(x + dx * k, y + dy * k) for k in (1, 2)]
        assert all(not col[ly][lx] for lx, ly in lane), ("sight blocked", x, y)
        assert col[y + dy * 3][x + dx * 3], ("trail wider than two tiles at", x, y)
    lid = write_layout(name, W_, H_, blocks)
    write_map(name, lid, "MAP_TYPE_ROUTE", objs, [], coords, [], CONNECTIONS[name], show_name=False,
              music="MUS_AQUA_MAGMA_HIDEOUT")
    TW.write_pory(name, grove_pory(name))
    return name


# ------------------------------------------------------------------ Corral City: the lodge
CORRAL_DOOR = (10, 5)


def patch_corral():
    mj_path = P("data", "maps", "CorralCity", "map.json")
    m = json.load(open(mj_path), object_pairs_hook=OrderedDict)
    if any(w["dest_map"] == "MAP_NIGHT_SAFARI_GATE" for w in m["warp_events"]):
        return
    assert len(m["warp_events"]) == 8, "Corral City warps changed; lodge warp must be index 8"
    lay = PH.load_layouts()["LAYOUT_CORRAL_CITY"]
    v, w = PH.read_bin(P(lay["blockdata_filepath"])), lay["width"]
    x0, y0 = CORRAL_DOOR[0] - 2, CORRAL_DOOR[1] - 3
    for j, row in enumerate(LODGE):
        for i, b in enumerate(row):
            v[(y0 + j) * w + x0 + i] = b
    # cobble: door connector (10..11, 6) and a band (10..21, 7..8) into the station path (22..23, 7..)
    cells = {(10, 6), (11, 6)} | {(x, y) for x in range(10, 22) for y in (7, 8)}
    cob_ids = {c & 0x3FF for c in TW.COBBLE.values()}
    is_cob = lambda x, y: (x, y) in cells or (v[y * w + x] & 0x3FF) in cob_ids
    for (x, y) in sorted(cells | {(22, 7), (22, 8)}):
        k = ("T" if not is_cob(x, y - 1) else "B" if not is_cob(x, y + 1) else "") + \
            ("L" if not is_cob(x - 1, y) else "R" if not is_cob(x + 1, y) else "")
        v[y * w + x] = TW.COBBLE[k or "C"]
    v[6 * w + 13] = PH.SIGN
    PH.write_bin(P(lay["blockdata_filepath"]), v)
    m["warp_events"].append(warp_ev(CORRAL_DOOR[0], CORRAL_DOOR[1], "MAP_NIGHT_SAFARI_GATE", 2))
    m["bg_events"].append(sign_ev(13, 6, "CorralCity_EventScript_NightSafariSign"))
    PH.write_json(mj_path, m)
    pory_p = P("data", "maps", "CorralCity", "scripts.pory")
    pory = open(pory_p).read()
    pory = pory.replace("The night safari opens after dark. You can see nocturnal Pokémon up close!",
                        "The Night Safari lodge is up past the station. After dark, the Pokémon wake up!")
    pory += TW.msg("CorralCity_EventScript_NightSafariSign", SIGNS["Corral"], "MSGBOX_SIGN")
    TW.write_pory("CorralCity", pory)


# ------------------------------------------------------------------ scripts
TRAIL_TEXTS = "\n".join('text NightSafari_Text_Tram%s { "%s Trail" }' % (s["label"], s["label"]) for s in TRAILS.values())

GATE_PORY = """mapscripts NightSafari_Gate_MapScripts {
    MAP_SCRIPT_ON_TRANSITION {
        callnative(NightSafari_RememberEntrance)
        call_if_unset(FLAG_NIGHT_SAFARI_BERRIES_PLANTED, NightSafari_EventScript_PlantBerries)
        setvar(VAR_TEMP_2, 0)
        if (flag(FLAG_SYS_SAFARI_MODE)) {
            setvar(VAR_TEMP_2, 1)
        }
    }
    MAP_SCRIPT_ON_FRAME_TABLE [
        VAR_SAFARI_ZONE_STATE, 1: NightSafari_Gate_EventScript_SafariOver
        VAR_TEMP_2, 1: NightSafari_Gate_EventScript_LeavingEarly
        VAR_NIGHT_SAFARI_BUST, 2: NightSafari_Gate_EventScript_BustThanks
    ]
}

movement NightSafari_Gate_Movement_WalkOut {
    walk_up
    walk_right * 7
}

movement NightSafari_Gate_Movement_BackFromCounter {
    walk_right
}

movement NightSafari_Gate_Movement_ToTrails {
    walk_left * 5
    walk_down
}

script NightSafari_Gate_EventScript_SafariOver {
    lockall
    applymovement(OBJ_EVENT_ID_PLAYER, NightSafari_Gate_Movement_WalkOut)
    waitmovement(0)
    setvar(VAR_SAFARI_ZONE_STATE, 0)
    setvar(VAR_TEMP_2, 0)
    msgbox(format("Thanks for visiting the Night Safari! We hope you saw something wonderful."))
    releaseall
}

script NightSafari_Gate_EventScript_LeavingEarly {
    lockall
    setvar(VAR_TEMP_2, 0)
    msgbox(format("Leaving already? If you go out now, your Night Safari will end."), MSGBOX_YESNO)
    if (var(VAR_RESULT) == NO) {
        msgbox(format("Enjoy the rest of your night!"))
        closemessage
        warp(MAP_NIGHT_SAFARI_PLAZA, 0)
        waitstate
    }
    special(ExitSafariMode)
    applymovement(OBJ_EVENT_ID_PLAYER, NightSafari_Gate_Movement_WalkOut)
    waitmovement(0)
    msgbox(format("Thanks for visiting the Night Safari! We hope you saw something wonderful."))
    releaseall
}

script NightSafari_Gate_EventScript_BustThanks {
    lockall
    applymovement(OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterUp)
    waitmovement(0)
    msgbox(format("Thank you, {PLAYER}. The rangers say every Pokémon from that grove will get the care it needs."))
    msgbox(format("As thanks from all of us, the Night Safari is free for you from now on. Come back any night you like!"))
    setvar(VAR_NIGHT_SAFARI_BUST, 3)
    releaseall
}

script NightSafari_Gate_EventScript_CounterTrigger {
    gettimeofday
    if (var(VAR_0x8000) != TIME_NIGHT) {
        end
    }
    specialvar(VAR_RESULT, GetPlayerFacingDirection)
    if (var(VAR_RESULT) == DIR_EAST) {
        end
    }
    lockall
    applymovement(OBJ_EVENT_ID_PLAYER, Common_Movement_WalkInPlaceFasterUp)
    waitmovement(0)
    showmoneybox(0, 0)
    if (var(VAR_NIGHT_SAFARI_BUST) >= 3) {
        msgbox(format("Good evening, {PLAYER}! Entry is free for you, as thanks for saving those Pokémon."))
    } else {
        msgbox(format("Good evening! The Night Safari is open until dawn. It's ¥500 for 30 Safari Balls and 500 steps."))
    }
    msgbox(format("Would you like to go in?"), MSGBOX_YESNO)
    if (var(VAR_RESULT) == NO) {
        msgbox(format("No problem. The trails are just as lovely in the daytime."))
        goto(NightSafari_Gate_EventScript_StepBack)
    }
    getpartysize
    if (var(VAR_RESULT) == PARTY_SIZE) {
        specialvar(VAR_RESULT, ScriptCheckFreePokemonStorageSpace)
        if (var(VAR_RESULT) == FALSE) {
            msgbox(format("Your party and your PC Boxes are both full. Please make some room first."))
            goto(NightSafari_Gate_EventScript_StepBack)
        }
    }
    if (var(VAR_NIGHT_SAFARI_BUST) >= 3) {
        msgbox(format("Here are your Safari Balls. Enjoy the night!"))
    } else {
        checkmoney(500)
        if (var(VAR_RESULT) == FALSE) {
            msgbox(format("I'm sorry, you don't have enough money. Entry is ¥500."))
            goto(NightSafari_Gate_EventScript_StepBack)
        }
        playse(SE_SHOP)
        removemoney(500)
        updatemoneybox
        msgbox(format("That's ¥500, thank you! Here are your Safari Balls."))
    }
    playfanfare(MUS_OBTAIN_ITEM)
    message(format("{PLAYER} received 30 Safari Balls."))
    waitfanfare
    hidemoneybox
    msgbox(format("Our tram can drop you at any trail. Where would you like to start?"))
    dynmultichoice(0, 0, TRUE, 5, 0, DYN_MULTICHOICE_CB_NONE, NightSafari_Text_TramRiverbank, NightSafari_Text_TramRainforest, NightSafari_Text_TramGrassland, NightSafari_Text_TramRidge, NightSafari_Text_TramWalk)
    copyvar(VAR_0x8004, VAR_RESULT)
    msgbox(format("Enjoy the night! Keep your voice down and your eyes open."))
    closemessage
    special(EnterSafariMode)
    setvar(VAR_SAFARI_ZONE_STATE, 0)
    switch (var(VAR_0x8004)) {
%s
    }
    applymovement(OBJ_EVENT_ID_PLAYER, NightSafari_Gate_Movement_ToTrails)
    waitmovement(0)
    warp(MAP_NIGHT_SAFARI_PLAZA, 0)
    waitstate
}

script NightSafari_Gate_EventScript_StepBack {
    closemessage
    hidemoneybox
    applymovement(OBJ_EVENT_ID_PLAYER, NightSafari_Gate_Movement_BackFromCounter)
    waitmovement(0)
    releaseall
}

script NightSafari_Gate_EventScript_Attendant {
    lock
    faceplayer
    gettimeofday
    if (var(VAR_0x8000) == TIME_NIGHT) {
        msgbox(format("The Night Safari is open until dawn. Step up to the counter if you'd like to go in."))
    } else {
        msgbox(format("The trails are free to wander by day. The Night Safari opens at 8 PM."))
    }
    release
}

script NightSafari_Gate_EventScript_Guide {
    msgbox(format("Safari Pokémon won't battle, so throw a Safari Ball while they're calm. Every step counts, so pick a trail and stick to it."), MSGBOX_NPC)
}

script NightSafari_Gate_EventScript_Tourist {
    msgbox(format("I came for the night tour and fell asleep on the train. Is it tonight or tomorrow now?"), MSGBOX_NPC)
}

script NightSafari_Gate_EventScript_GiftShop {
    lock
    faceplayer
    message(format("Welcome to the gift shop! Dusk Balls work wonders after dark."))
    waitmessage
    pokemart(NightSafari_Gate_Mart)
    msgbox(format("Come again!"))
    release
}

mart NightSafari_Gate_Mart {
    ITEM_DUSK_BALL
    ITEM_MOON_BALL
    ITEM_LURE
    ITEM_MOOMOO_MILK
}

%s
text NightSafari_Text_TramWalk { "I'll walk" }
""" % ("\n".join("        case %d:\n            warp(%s, %d, %d)\n            waitstate" % (i, map_const(n), s["tram"][0], s["tram"][1])
                 for i, (n, s) in enumerate(TRAILS.items())), TRAIL_TEXTS)

PLANT = "\n".join("    setberrytree(BERRY_TREE_NIGHT_SAFARI_%d, BERRY_ID_%s, BERRY_STAGE_BERRIES)" % (t - 89, b)
                  for trees in BERRIES.values() for _, _, t, b in trees)

PLAZA_PORY = """
script NightSafari_EventScript_DayNightObjects {
    clearflag(FLAG_TEMP_1)
    clearflag(FLAG_TEMP_2)
    gettimeofday
    if (var(VAR_0x8000) == TIME_NIGHT) {
        setflag(FLAG_TEMP_1)
    } else {
        setflag(FLAG_TEMP_2)
    }
}

script NightSafari_EventScript_PlantBerries {
%s
    setflag(FLAG_NIGHT_SAFARI_BERRIES_PLANTED)
}

script NightSafari_Plaza_EventScript_Gardener {
    lock
    faceplayer
    if (flag(FLAG_DAILY_NIGHT_SAFARI_BERRY)) {
        msgbox(format("Come back tomorrow, dear. Berry trees need their rest, same as us."))
        release
        end
    }
    msgbox(format("I grow berries for the night keepers. Here, take one for your journey."))
    random(4)
    switch (var(VAR_RESULT)) {
        case 0: giveitem(ITEM_KASIB_BERRY)
        case 1: giveitem(ITEM_COLBUR_BERRY)
        case 2: giveitem(ITEM_CHESTO_BERRY)
        default: giveitem(ITEM_DURIN_BERRY)
    }
    if (var(VAR_RESULT) == FALSE) {
        msgbox(format("Oh, your bag is full. Make some room and come back."))
        release
        end
    }
    setflag(FLAG_DAILY_NIGHT_SAFARI_BERRY)
    release
}

script NightSafari_Plaza_EventScript_NightRanger {
    lock
    faceplayer
    if (flag(FLAG_SYS_SAFARI_MODE)) {
        msgbox(format("Safari Pokémon can run at any moment. Get close quietly, then throw."))
    } else {
        msgbox(format("You'll need a ticket from the lodge counter to catch anything tonight."))
    }
    release
}
""" % PLANT

TRADER_PORY = """
script NightSafari_RidgeTrail_EventScript_Trader {
    lock
    faceplayer
    if (flag(FLAG_NIGHT_SAFARI_TRADE_DONE)) {
        msgbox(format("Gothita used to watch the stars with me all night. I hope it still gets to see them."))
        release
        end
    }
    ingame_trade(INGAME_TRADE_NIGHT_SAFARI_GOTHITA, NightSafari_RidgeTrail_Text_WantTrade, NightSafari_RidgeTrail_EventScript_Decline, NightSafari_RidgeTrail_EventScript_WrongMon, NightSafari_RidgeTrail_Text_TradeDone)
    setflag(FLAG_NIGHT_SAFARI_TRADE_DONE)
    release
}

script NightSafari_RidgeTrail_EventScript_Decline {
    msgbox(format("No matter. Gothita and I have all the time in the world."))
    release
}

script NightSafari_RidgeTrail_EventScript_WrongMon {
    bufferspeciesname(STR_VAR_1, VAR_0x8009)
    msgbox(format("That isn't a {STR_VAR_1}. My eyes are old, but they aren't that old!"))
    release
}

text NightSafari_RidgeTrail_Text_WantTrade {
    format("My {STR_VAR_2} stares at the stars all night and needs a younger trainer. Will you trade me a {STR_VAR_1}?")
}

text NightSafari_RidgeTrail_Text_TradeDone {
    format("My new {STR_VAR_1} already loves the dark. Look after that Gothita for me.")
}
"""

# ------------------------------------------------------------------ wild Pokémon (night only)
def mons(levels, species):
    return [OrderedDict([("min_level", lo), ("max_level", hi), ("species", "SPECIES_" + s)])
            for (lo, hi), s in zip(levels, species)]


LAND_LV = [(30, 33)] * 6 + [(32, 35)] * 4 + [(34, 36)] * 2
ENCOUNTERS = {     # every family here is exclusive to the Night Safari (checked against all other tables)
    "NightSafari_RiverbankTrail": OrderedDict([
        ("land_mons", OrderedDict([("encounter_rate", 25), ("mons", mons(LAND_LV, [
            "BIDOOF", "TADBULB", "WIMPOD", "VOLBEAT", "ILLUMISE", "BIDOOF",
            "BIBAREL", "TADBULB", "WIMPOD", "VOLBEAT", "BELLIBOLT", "GOLISOPOD"]))])),
        ("water_mons", OrderedDict([("encounter_rate", 4), ("mons", mons([(30, 35)] * 5, [
            "TADBULB", "WIMPOD", "VELUZA", "TATSUGIRI", "DONDOZO"]))])),
        ("fishing_mons", OrderedDict([("encounter_rate", 30), ("mons", mons(
            [(10, 15)] * 2 + [(25, 30)] * 3 + [(30, 36)] * 5, [
                "WIMPOD", "TADBULB", "VELUZA", "TATSUGIRI", "WIMPOD",
                "VELUZA", "TATSUGIRI", "GOLISOPOD", "BELLIBOLT", "DONDOZO"]))])),
    ]),
    "NightSafari_RainforestTrail": OrderedDict([
        ("land_mons", OrderedDict([("encounter_rate", 25), ("mons", mons(LAND_LV, [
            "SLAKOTH", "SHROODLE", "LITWICK", "PUMPKABOO", "SINISTEA", "SLAKOTH",
            "VIGOROTH", "GRAFAIAI", "LAMPENT", "PUMPKABOO", "KOMALA", "GOURGEIST"]))])),
    ]),
    "NightSafari_GrasslandTrail": OrderedDict([
        ("land_mons", OrderedDict([("encounter_rate", 25), ("mons", mons(LAND_LV, [
            "NYMBLE", "ELGYEM", "MUNNA", "SKORUPI", "BUNNELBY", "YAMPER",
            "LOKIX", "BEHEEYEM", "BOLTUND", "DIGGERSBY", "MUSHARNA", "DRAPION"]))])),
    ]),
    "NightSafari_RidgeTrail": OrderedDict([
        ("land_mons", OrderedDict([("encounter_rate", 25), ("mons", mons(LAND_LV, [
            "GLIGAR", "GLIMMET", "MASCHIFF", "PAWNIARD", "CHINGLING", "LUNATONE",
            "GLIGAR", "MABOSSTIFF", "GLIMMET", "LUNATONE", "GLIMMORA", "CHIMECHO"]))])),
    ]),
}


def write_encounters():
    we_path = P("src", "data", "wild_encounters.json")
    we = json.load(open(we_path), object_pairs_hook=OrderedDict)
    enc = we["wild_encounter_groups"][0]["encounters"]
    ours = {map_const(n) for n in ENCOUNTERS}
    at = next(i for i, e in enumerate(enc) if e.get("map") == "MAP_CORRAL_CITY") + 2
    enc[:] = [e for e in enc if e.get("map") not in ours]
    at = next(i for i, e in enumerate(enc) if e.get("map") == "MAP_CORRAL_CITY") + 2
    for n, tables in ENCOUNTERS.items():
        e = OrderedDict([("map", map_const(n)), ("base_label", "g%s_Night" % n.replace("_", ""))])
        e.update(tables)
        enc.insert(at, e)
        at += 1
    with open(we_path, "w") as f:
        json.dump(we, f, indent=2, ensure_ascii=False)
        f.write("\n")


# ------------------------------------------------------------------ registration
ALL_MAPS = ["NightSafari_Gate", "NightSafari_Plaza", "NightSafari_RestHouse"] + list(TRAILS) + ["NightSafari_SmugglersGrove"]


GROUP = "gMapGroup_NightSafari"   # own group: WarpData.mapNum is s8, and TosaRoutesAndInteriors is close to 128 maps


def register():
    mg_path = P("data", "maps", "map_groups.json")
    mg = json.load(open(mg_path), object_pairs_hook=OrderedDict)
    for g in mg["group_order"]:
        mg[g] = [n for n in mg[g] if n not in ALL_MAPS]
    if GROUP not in mg["group_order"]:
        mg["group_order"].append(GROUP)
    mg[GROUP] = list(ALL_MAPS)
    for g in mg["group_order"]:
        assert len(mg[g]) <= 128, "%s has %d maps; map numbers must stay below 128 (s8 in WarpData)" % (g, len(mg[g]))
    PH.write_json(mg_path, mg)
    es_path = P("data", "event_scripts.s")
    es = open(es_path).read()
    anchor = '\t.include "data/maps/InkaSeawall/scripts.inc"\n'
    add = "".join('\t.include "data/maps/%s/scripts.inc"\n' % n for n in ALL_MAPS
                  if '"data/maps/%s/scripts.inc"' % n not in es)
    if add:
        es = es.replace(anchor, anchor + add)
        open(es_path, "w").write(es)


def main():
    patch_corral()
    build_gate()
    build_plaza()
    build_rest_house()
    for n, spec in TRAILS.items():
        build_trail(n, spec)
    build_grove()
    write_encounters()
    register()
    print("done:", ", ".join(ALL_MAPS))


if __name__ == "__main__":
    main()
