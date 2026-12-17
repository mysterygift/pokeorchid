BattleResort_MapScripts::
# 3 "data/maps/BattleResort/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, BattleResort_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

BattleResort_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/BattleResort/scripts.pory"
	setflag FLAG_VISITED_BATTLE_RESORT
	return


BattleResort_EventScript_Sign::
# 9 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_Sign_Text_0, MSGBOX_SIGN
	return


BattleResort_EventScript_InnSign::
# 13 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_InnSign_Text_0, MSGBOX_SIGN
	return


BattleResort_EventScript_ExchangeSign::
# 17 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_ExchangeSign_Text_0, MSGBOX_SIGN
	return


BattleResort_EventScript_CafeSign::
# 21 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_CafeSign_Text_0, MSGBOX_SIGN
	return


BattleResort_EventScript_FurnitureDoor::
# 25 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_FurnitureDoor_Text_0, MSGBOX_SIGN
	return


BattleResort_EventScript_PalaceDoor::
# 29 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_PalaceDoor_Text_0, MSGBOX_SIGN
	return


BattleResort_EventScript_ContestDoor::
# 33 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_ContestDoor_Text_0, MSGBOX_SIGN
	return


BattleResort_EventScript_Sailor::
# 37 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_Sailor_Text_0, MSGBOX_NPC
	return


BattleResort_EventScript_Gentleman::
# 41 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_Gentleman_Text_0, MSGBOX_NPC
	return


BattleResort_EventScript_Lass::
# 45 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_Lass_Text_0, MSGBOX_NPC
	return


BattleResort_EventScript_OldMan::
# 49 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_OldMan_Text_0, MSGBOX_NPC
	return


BattleResort_EventScript_OldWoman::
# 53 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_OldWoman_Text_0, MSGBOX_NPC
	return


BattleResort_EventScript_Cook::
# 57 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_Cook_Text_0, MSGBOX_NPC
	return


BattleResort_EventScript_BridgeGuard::
# 63 "data/maps/BattleResort/scripts.pory"
	lock
# 64 "data/maps/BattleResort/scripts.pory"
	faceplayer
# 65 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_Text_NoVisitors
# 66 "data/maps/BattleResort/scripts.pory"
	applymovement LOCALID_BATTLE_RESORT_BRIDGE_GUARD, BattleResort_Movement_FaceRight
# 67 "data/maps/BattleResort/scripts.pory"
	waitmovement 0
# 68 "data/maps/BattleResort/scripts.pory"
	release
	return


BattleResort_EventScript_BridgeTrigger::
# 72 "data/maps/BattleResort/scripts.pory"
	lockall
# 73 "data/maps/BattleResort/scripts.pory"
	applymovement LOCALID_BATTLE_RESORT_BRIDGE_GUARD, BattleResort_Movement_FaceDown
# 74 "data/maps/BattleResort/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, BattleResort_Movement_FaceUp
# 75 "data/maps/BattleResort/scripts.pory"
	waitmovement 0
# 76 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_Text_NoVisitors
# 77 "data/maps/BattleResort/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, BattleResort_Movement_WalkRight
# 78 "data/maps/BattleResort/scripts.pory"
	applymovement LOCALID_BATTLE_RESORT_BRIDGE_GUARD, BattleResort_Movement_FaceRight
# 79 "data/maps/BattleResort/scripts.pory"
	waitmovement 0
# 80 "data/maps/BattleResort/scripts.pory"
	releaseall
	return


BattleResort_EventScript_StepsGuard::
# 84 "data/maps/BattleResort/scripts.pory"
	lock
# 85 "data/maps/BattleResort/scripts.pory"
	faceplayer
# 86 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_Text_NotUpHere
# 87 "data/maps/BattleResort/scripts.pory"
	applymovement LOCALID_BATTLE_RESORT_STEPS_GUARD, BattleResort_Movement_FaceDown
# 88 "data/maps/BattleResort/scripts.pory"
	waitmovement 0
# 89 "data/maps/BattleResort/scripts.pory"
	release
	return


BattleResort_EventScript_StepsTrigger::
# 93 "data/maps/BattleResort/scripts.pory"
	lockall
# 94 "data/maps/BattleResort/scripts.pory"
	applymovement LOCALID_BATTLE_RESORT_STEPS_GUARD, BattleResort_Movement_FaceRight
# 95 "data/maps/BattleResort/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, BattleResort_Movement_FaceLeft
# 96 "data/maps/BattleResort/scripts.pory"
	waitmovement 0
# 97 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_Text_NotUpHere
# 98 "data/maps/BattleResort/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, BattleResort_Movement_WalkDown
# 99 "data/maps/BattleResort/scripts.pory"
	applymovement LOCALID_BATTLE_RESORT_STEPS_GUARD, BattleResort_Movement_FaceDown
# 100 "data/maps/BattleResort/scripts.pory"
	waitmovement 0
# 101 "data/maps/BattleResort/scripts.pory"
	releaseall
	return


# 112 "data/maps/BattleResort/scripts.pory"
BattleResort_Movement_FaceRight:
# 112 "data/maps/BattleResort/scripts.pory"
	walk_in_place_faster_right
	step_end

# 113 "data/maps/BattleResort/scripts.pory"
BattleResort_Movement_FaceLeft:
# 113 "data/maps/BattleResort/scripts.pory"
	walk_in_place_faster_left
	step_end

# 114 "data/maps/BattleResort/scripts.pory"
BattleResort_Movement_FaceUp:
# 114 "data/maps/BattleResort/scripts.pory"
	walk_in_place_faster_up
	step_end

# 115 "data/maps/BattleResort/scripts.pory"
BattleResort_Movement_FaceDown:
# 115 "data/maps/BattleResort/scripts.pory"
	walk_in_place_faster_down
	step_end

# 116 "data/maps/BattleResort/scripts.pory"
BattleResort_Movement_WalkRight:
# 116 "data/maps/BattleResort/scripts.pory"
	walk_right
	step_end

# 117 "data/maps/BattleResort/scripts.pory"
BattleResort_Movement_WalkDown:
# 117 "data/maps/BattleResort/scripts.pory"
	walk_down
	step_end

BattleResort_EventScript_Sign_Text_0:
# 9 "data/maps/BattleResort/scripts.pory"
	.string "Battle Resort\n"
	.string "“Peace, quiet and a sea view.”$"

BattleResort_EventScript_InnSign_Text_0:
# 13 "data/maps/BattleResort/scripts.pory"
	.string "The Cove Inn\n"
	.string "Rooms, baths and breakfast$"

BattleResort_EventScript_ExchangeSign_Text_0:
# 17 "data/maps/BattleResort/scripts.pory"
	.string "Exchange Corner\n"
	.string "Spend your Battle Points here!$"

BattleResort_EventScript_CafeSign_Text_0:
# 21 "data/maps/BattleResort/scripts.pory"
	.string "Café Kopi Kosong\n"
	.string "One battle a day with our guest$"

BattleResort_EventScript_FurnitureDoor_Text_0:
# 25 "data/maps/BattleResort/scripts.pory"
	.string "It's locked. Through the window, there's\n"
	.string "furniture under dust sheets.$"

BattleResort_EventScript_PalaceDoor_Text_0:
# 29 "data/maps/BattleResort/scripts.pory"
	.string "The old palace is shut. The bolts\n"
	.string "haven't been drawn in years.$"

BattleResort_EventScript_ContestDoor_Text_0:
# 33 "data/maps/BattleResort/scripts.pory"
	.string "It's locked. Inside there's one big,\n"
	.string "empty room.$"

BattleResort_EventScript_Sailor_Text_0:
# 37 "data/maps/BattleResort/scripts.pory"
	.string "I used to row the guests over from\n"
	.string "Corral City. Then they built the\l"
	.string "boardwalk. Now I just sit here and look\l"
	.string "nautical.$"

BattleResort_EventScript_Gentleman_Text_0:
# 41 "data/maps/BattleResort/scripts.pory"
	.string "Hardly anybody lives here yet. That's\n"
	.string "exactly what I'm paying for.$"

BattleResort_EventScript_Lass_Text_0:
# 45 "data/maps/BattleResort/scripts.pory"
	.string "That big house lights up every night.\n"
	.string "I've never seen anyone go in.$"

BattleResort_EventScript_OldMan_Text_0:
# 49 "data/maps/BattleResort/scripts.pory"
	.string "They painted it, they polished it, and\n"
	.string "nobody moved in. A town needs people,\l"
	.string "not just houses.$"

BattleResort_EventScript_OldWoman_Text_0:
# 53 "data/maps/BattleResort/scripts.pory"
	.string "The old palace was here long before the\n"
	.string "houses. There was music in it once.$"

BattleResort_EventScript_Cook_Text_0:
# 57 "data/maps/BattleResort/scripts.pory"
	.string "The inn's breakfast is famous! Well, it\n"
	.string "will be. Once somebody stays there.$"

BattleResort_Text_NoVisitors::
# 104 "data/maps/BattleResort/scripts.pory"
	.string "The owner isn't receiving visitors.$"

BattleResort_Text_NotUpHere::
# 108 "data/maps/BattleResort/scripts.pory"
	.string "How did you get past the bridge?\p"
	.string "Never mind. The owner isn't receiving\n"
	.string "visitors, wet or dry.$"
