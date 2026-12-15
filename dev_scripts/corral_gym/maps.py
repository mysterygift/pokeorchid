"""Write the two maps' map.json from the plan and install.py's fittings. Overwrites both files: don't run it after editing them in Porymap.

usage: .venv/bin/python dev_scripts/corral_gym/maps.py"""
import json
import os

import art
import install
import plan_b2

MAPS = os.path.join(art.ROOT, "data", "maps")
FACING = {"up": "UP", "down": "DOWN", "left": "LEFT", "right": "RIGHT"}


def npc(gfx, x, y, script, face="down", sight=0, flag="0", elev=3, trainer="TRAINER_TYPE_NONE", local=None):
    o = {"local_id": local} if local else {}
    o.update(graphics_id="OBJ_EVENT_GFX_" + gfx, x=x, y=y, elevation=elev,
             movement_type="MOVEMENT_TYPE_FACE_" + FACING[face] if face else "MOVEMENT_TYPE_NONE", movement_range_x=0, movement_range_y=0,
             trainer_type=trainer, trainer_sight_or_berry_tree_id=str(sight), script=script, flag=flag)
    return o


def sign(x, y, script):
    return dict(type="sign", x=x, y=y, elevation=0, player_facing_dir="BG_EVENT_PLAYER_FACING_NORTH", script=script)


def put(name, ident, layout, weather, kind, other, way, objects, warps, signs):
    d = dict(id=ident, name=name, layout=layout, music="MUS_GYM", region="REGION_HOENN", region_map_section="MAPSEC_CORRAL_CITY",
             requires_flash=False, weather=weather, map_type=kind, allow_cycling=False, allow_escaping=False, allow_running=False,
             show_map_name=False, battle_scene="MAP_BATTLE_SCENE_GYM", connections=[dict(map=other, offset=0, direction=way)],
             object_events=objects, warp_events=warps, coord_events=[], bg_events=signs)
    os.makedirs(os.path.join(MAPS, name), exist_ok=True)
    open(os.path.join(MAPS, name, "map.json"), "w").write(json.dumps(d, indent=2, ensure_ascii=False) + "\n")


if __name__ == "__main__":
    p = plan_b2.plan()
    hall, sea = "CorralCity_Gym", "Underwater_CorralCity_Gym"
    people = [npc("BEAUTY", 16, 2, hall + "_EventScript_Marina"), npc("GYM_GUY", 19, 42, hall + "_EventScript_Guide"),
              npc("ITEM_BALL", *plan_b2.PRIZE, "Common_EventScript_FindItem", face=None, sight="ITEM_BIG_PEARL",
                  flag="FLAG_ITEM_CORRAL_GYM_BIG_PEARL")]
    signs = [sign(x, y, hall + "_EventScript_Intercom") for x, y in install.INTERCOMS.values()] + \
            [sign(x, y + 1, hall + "_EventScript_Statue") for x, y in install.STATUES]
    put(hall, "MAP_CORRAL_CITY_GYM", "LAYOUT_CORRAL_CITY_GYM", "WEATHER_NONE", "MAP_TYPE_INDOOR", "MAP_UNDERWATER_CORRAL_CITY_GYM", "dive",
        people, [dict(x=install.DOOR, y=p.h - 1, elevation=0, dest_map="MAP_CORRAL_CITY", dest_warp_id="4")], signs)
    who = ["Aisyah", "JunHao", "Kavitha", "ZhiHao", "Nurin", "Haziq"]
    put(sea, "MAP_UNDERWATER_CORRAL_CITY_GYM", "LAYOUT_UNDERWATER_CORRAL_CITY_GYM", "WEATHER_UNDERWATER_BUBBLES", "MAP_TYPE_UNDERWATER",
        "MAP_CORRAL_CITY_GYM", "emerge",
        [npc("SWIMMER_M" if k % 2 else "SWIMMER_F", d[0], d[1], "%s_EventScript_%s" % (sea, who[k]), face=d[2], sight=d[3],
             trainer="TRAINER_TYPE_NORMAL") for k, d in enumerate(p.divers)], [], [])
