"""The people and signs of the water plant's stages at Kantu Falls and in the North Tosa Reserve (W3), and on Kantu Peak (W4). Their lines are in the maps' scripts.pory.
Running it again puts back its own people and signs, and leaves everybody else's alone. usage, from the repo root: python3 dev_scripts/water_plant/install_people.py"""
import json

FLAG = "FLAG_TEMP_WATER_SITE_HIDE_%d"
WELLS = (30, 17), (28, 31), (29, 49)                                # as in reserve.py
F, N, P = "KantuFalls", "NorthTosaReserve", "KantuPeak"
# stage, sprite, x, y, way they face, script
PEOPLE = {
    F: [(1, "PETITION_BOARD", 54, 42, "FACE_DOWN", "Board"), (1, "EXPERT_M", 55, 42, "LOOK_AROUND", "Official"),
        (2, "SCIENTIST_1", 44, 47, "FACE_RIGHT", "Surveyor"), (2, "CONSTRUCTION_WORKER", 46, 47, "FACE_LEFT", "Worker1"), (2, "EXPERT_F", 50, 54, "FACE_UP", "Counter"),
        (3, "CONSTRUCTION_WORKER", 45, 51, "FACE_UP", "Worker1"), (3, "CONSTRUCTION_WORKER", 48, 47, "FACE_RIGHT", "Worker2"), (3, "CONSTRUCTION_WORKER", 48, 53, "FACE_RIGHT", "Worker3"), (3, "HIKER", 58, 47, "FACE_LEFT", "Hiker"),
        (4, "CONSTRUCTION_WORKER", 43, 52, "FACE_UP", "Worker1"), (4, "CONSTRUCTION_WORKER", 46, 52, "FACE_LEFT", "Worker2"), (4, "CONSTRUCTION_WORKER", 54, 50, "FACE_LEFT", "Worker3"), (4, "EXPERT_F", 58, 47, "FACE_LEFT", "Counter"), (4, "HIKER", 50, 42, "FACE_UP", "Hiker"),
        (5, "CONSTRUCTION_WORKER", 51, 52, "FACE_UP", "Worker1"), (5, "CONSTRUCTION_WORKER", 47, 53, "FACE_RIGHT", "Worker2"), (5, "SCIENTIST_1", 51, 42, "FACE_LEFT", "Surveyor"), (5, "EXPERT_F", 53, 43, "FACE_LEFT", "Counter"), (5, "WALLY", 55, 41, "FACE_RIGHT", "Haru"),
        (6, "POKEMON_RANGER_M", 48, 54, "FACE_UP", "Ranger"), (6, "EXPERT_F", 46, 55, "FACE_UP", "Counter"),
        (7, "POKEMON_RANGER_F", 46, 52, "LOOK_AROUND", "CentreRanger"), (7, "BOY_1", 51, 52, "FACE_UP", "CentreBoy"), (7, "GIRL_1", 52, 52, "FACE_UP", "CentreGirl"), (7, "WOMAN_2", 53, 53, "FACE_LEFT", "CentreParent"),
        (7, "LITTLE_BOY", 47, 52, "FACE_LEFT", "CentreLittleBoy"), (7, "PICNICKER", 42, 55, "FACE_RIGHT", "CentrePicnicker"), (7, "CAMPER", 57, 49, "FACE_LEFT", "CentreCamper"),
        (7, "SPECIES(LOTAD)", 50, 46, "LOOK_AROUND", None), (7, "SPECIES(MARILL)", 51, 50, "LOOK_AROUND", None)],
    N: [(1, "EXPERT_M", 24, 47, "FACE_LEFT", "OfficialM"), (1, "EXPERT_F", 22, 47, "FACE_RIGHT", "OfficialF"),
        *[(2, "CONSTRUCTION_WORKER", x + 1, y + 2, "FACE_RIGHT", "Worker%d" % (i + 1)) for i, (x, y) in enumerate(WELLS)],
        *[(3, "CONSTRUCTION_WORKER", x, y + 3, "FACE_RIGHT", "Worker%d" % (i + 1)) for i, (x, y) in enumerate(WELLS)], (3, "CONSTRUCTION_WORKER", 33, 52, "FACE_LEFT", "Worker4"),
        (7, "POKEMON_RANGER_F", 28, 50, "FACE_RIGHT", "PlantingRanger"), (7, "LITTLE_BOY", 31, 54, "FACE_UP", "PlantingBoy"), (7, "LITTLE_GIRL", 32, 54, "FACE_UP", "PlantingGirl"),
        (7, "SPECIES(LOTAD)", 25, 52, "LOOK_AROUND", None), (7, "SPECIES(LOTAD)", 28, 52, "LOOK_AROUND", None)],
    P: [(5, "AQUA_MEMBER_M", 33, 20, "FACE_RIGHT", "Grunt1"), (5, "AQUA_MEMBER_F", 37, 21, "FACE_RIGHT", "Grunt2")]}
SIGHT = {"KantuPeak_EventScript_Grunt1": 1, "KantuPeak_EventScript_Grunt2": 4}          # the Trainers, and how far they see. Grunt 1 mustn't take a step: the square in front of them is the only way to the cave door
LOCALID = {"KantuFalls_EventScript_Haru": "LOCALID_KANTU_FALLS_HARU", "KantuFalls_EventScript_Sage": "LOCALID_KANTU_FALLS_SAGE"}
TRIGGERS = {F: [(58, 40, "HaruRoadNorth"), (58, 41, "HaruRoadSouth"), (50, 42, "HaruPoolside"), (49, 43, "HaruPoolside")]}
SIGNS = {F: [(47, 54, "SiteSign"), (47, 55, "MapBoard"), (44, 50, "Door")],
         N: [q for x, y in WELLS for q in ((x + 2, y + 2, "Peg"), (x + 1, y + 3, "Hole"), (x + 2, y + 3, "Hole"), (x + 3, y + 3, "Hole"), (x + 1, y + 2, "Shed"), (x + 4, y + 2, "Pump"))], P: []}
# people who were on the map already: where they stand -> their script now
THERE = {F: {(27, 77): "OldWoman", (23, 71): "Boy", (29, 81): "Walker", (16, 56): "Expert", (17, 64): "Learner", (18, 64): "SwimmerF", (33, 53): "SwimmerM", (10, 67): "SageBelow", (49, 39): "Sage"},
         N: {(15, 46): "Ranger", (20, 46): "Scientist"}, P: {}}


def main():
    for m in PEOPLE:
        p = "data/maps/%s/map.json" % m
        j = json.load(open(p))
        own = "FLAG_TEMP_WATER_SITE_HIDE_"
        j["object_events"] = [o for o in j["object_events"] if not o["flag"].startswith(own)]
        for o in j["object_events"]:
            s = THERE[m].get((o["x"], o["y"]))
            if s:
                o["script"] = "%s_EventScript_%s" % (m, s)
        for n, g, x, y, d, s in PEOPLE[m]:
            j["object_events"].append({"graphics_id": "OBJ_EVENT_GFX_" + g, "x": x, "y": y, "elevation": 3, "movement_type": "MOVEMENT_TYPE_" + d, "movement_range_x": 0, "movement_range_y": 0,
                                       "trainer_type": "TRAINER_TYPE_NONE", "trainer_sight_or_berry_tree_id": "0", "script": "%s_EventScript_%s" % (m, s) if s else "NULL", "flag": FLAG % n})
            o = j["object_events"][-1]
            if o["script"] in SIGHT:
                o.update(trainer_type="TRAINER_TYPE_NORMAL", trainer_sight_or_berry_tree_id=str(SIGHT[o["script"]]))
        j["object_events"] = [{"local_id": LOCALID[o["script"]], **o} if o["script"] in LOCALID and "local_id" not in o else o for o in j["object_events"]]
        mine = {"%s_EventScript_%s" % (m, s) for _, _, s in TRIGGERS.get(m, ())}
        j["coord_events"] = [o for o in j["coord_events"] if o.get("script") not in mine] + [
            {"type": "trigger", "x": x, "y": y, "elevation": 3, "var": "VAR_TEMP_E", "var_value": "1", "script": "%s_EventScript_%s" % (m, s)} for x, y, s in TRIGGERS.get(m, ())]
        names = {"%s_EventScript_%s" % (m, s) for _, _, s in SIGNS[m]}
        j["bg_events"] = [o for o in j["bg_events"] if o.get("script") not in names] + [
            {"type": "sign", "x": x, "y": y, "elevation": 0, "player_facing_dir": "BG_EVENT_PLAYER_FACING_ANY", "script": "%s_EventScript_%s" % (m, s)} for x, y, s in SIGNS[m]]
        open(p, "w").write(json.dumps(j, indent=2, ensure_ascii=False) + "\n")
        print(m, len(j["object_events"]), "people,", len(j["bg_events"]), "signs")


if __name__ == "__main__":
    main()
