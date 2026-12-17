BattleResort_MapScripts::
# 3 "data/maps/BattleResort/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, BattleResort_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 10 "data/maps/BattleResort/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, BattleResort_MapScripts_MAP_SCRIPT_ON_LOAD
	.byte 0

BattleResort_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/BattleResort/scripts.pory"
	setflag FLAG_VISITED_BATTLE_RESORT
# 5 "data/maps/BattleResort/scripts.pory"
	callnative Villa_EnterTown
# 6 "data/maps/BattleResort/scripts.pory"
	goto_if_set FLAG_VILLA_KEYS, BattleResort_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

BattleResort_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 7 "data/maps/BattleResort/scripts.pory"
	setvar VAR_TEMP_0, 1
	return

BattleResort_MapScripts_MAP_SCRIPT_ON_LOAD:
# 11 "data/maps/BattleResort/scripts.pory"
	callnative Villa_OpenDoors
	return


BattleResort_EventScript_Sign::
# 16 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_Sign_Text_0, MSGBOX_SIGN
	return


BattleResort_EventScript_InnSign::
# 20 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_InnSign_Text_0, MSGBOX_SIGN
	return


BattleResort_EventScript_ExchangeSign::
# 24 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_ExchangeSign_Text_0, MSGBOX_SIGN
	return


BattleResort_EventScript_CafeSign::
# 28 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_CafeSign_Text_0, MSGBOX_SIGN
	return


BattleResort_EventScript_FurnitureDoor::
# 32 "data/maps/BattleResort/scripts.pory"
	goto_if_set FLAG_VILLA_HAS_VISITORS, BattleResort_EventScript_FurnitureDoor_1
# 35 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_FurnitureDoor_Text_1, MSGBOX_SIGN
	return

BattleResort_EventScript_FurnitureDoor_1:
# 33 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_FurnitureDoor_Text_0, MSGBOX_SIGN
	return


BattleResort_EventScript_PalaceDoor::
# 40 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_PalaceDoor_Text_0, MSGBOX_SIGN
	return


BattleResort_EventScript_ContestDoor::
# 44 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_ContestDoor_Text_0, MSGBOX_SIGN
	return


BattleResort_EventScript_Sailor::
# 48 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_Sailor_Text_0, MSGBOX_NPC
	return


BattleResort_EventScript_Gentleman::
# 52 "data/maps/BattleResort/scripts.pory"
	goto_if_set FLAG_VILLA_HAS_VISITORS, BattleResort_EventScript_Gentleman_1
# 55 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_Gentleman_Text_1, MSGBOX_NPC
	return

BattleResort_EventScript_Gentleman_1:
# 53 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_Gentleman_Text_0, MSGBOX_NPC
	return


BattleResort_EventScript_Lass::
# 60 "data/maps/BattleResort/scripts.pory"
	goto_if_set FLAG_VILLA_KEYS, BattleResort_EventScript_Lass_1
# 63 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_Lass_Text_1, MSGBOX_NPC
	return

BattleResort_EventScript_Lass_1:
# 61 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_Lass_Text_0, MSGBOX_NPC
	return


BattleResort_EventScript_OldMan::
# 68 "data/maps/BattleResort/scripts.pory"
	goto_if_set FLAG_VILLA_HAS_VISITORS, BattleResort_EventScript_OldMan_1
# 71 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_OldMan_Text_1, MSGBOX_NPC
	return

BattleResort_EventScript_OldMan_1:
# 69 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_OldMan_Text_0, MSGBOX_NPC
	return


BattleResort_EventScript_OldWoman::
# 76 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_OldWoman_Text_0, MSGBOX_NPC
	return


BattleResort_EventScript_Cook::
# 80 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_Cook_Text_0, MSGBOX_NPC
	return


BattleResort_EventScript_Visitor1::
# 86 "data/maps/BattleResort/scripts.pory"
	lock
# 87 "data/maps/BattleResort/scripts.pory"
	faceplayer
# 88 "data/maps/BattleResort/scripts.pory"
	callnative Villa_GetBestRoom
# 89 "data/maps/BattleResort/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq BattleResort_EventScript_Visitor1_2
# 92 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_Visitor1_Text_1
BattleResort_EventScript_Visitor1_1:
# 94 "data/maps/BattleResort/scripts.pory"
	release
	end

BattleResort_EventScript_Visitor1_2:
# 90 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_Visitor1_Text_0
	goto BattleResort_EventScript_Visitor1_1


BattleResort_EventScript_Visitor2::
# 99 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_Visitor2_Text_0, MSGBOX_NPC
	return


BattleResort_EventScript_Visitor3::
# 103 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_Visitor3_Text_0, MSGBOX_NPC
	return


BattleResort_EventScript_Visitor4::
# 107 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_EventScript_Visitor4_Text_0, MSGBOX_NPC
	return


BattleResort_EventScript_BridgeGuard::
# 113 "data/maps/BattleResort/scripts.pory"
	lock
# 114 "data/maps/BattleResort/scripts.pory"
	faceplayer
# 115 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_Text_NoVisitors
# 116 "data/maps/BattleResort/scripts.pory"
	applymovement LOCALID_BATTLE_RESORT_BRIDGE_GUARD, BattleResort_Movement_FaceRight
# 117 "data/maps/BattleResort/scripts.pory"
	waitmovement 0
# 118 "data/maps/BattleResort/scripts.pory"
	release
	return


BattleResort_EventScript_BridgeTrigger::
# 122 "data/maps/BattleResort/scripts.pory"
	lockall
# 123 "data/maps/BattleResort/scripts.pory"
	applymovement LOCALID_BATTLE_RESORT_BRIDGE_GUARD, BattleResort_Movement_FaceDown
# 124 "data/maps/BattleResort/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, BattleResort_Movement_FaceUp
# 125 "data/maps/BattleResort/scripts.pory"
	waitmovement 0
# 126 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_Text_NoVisitors
# 127 "data/maps/BattleResort/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, BattleResort_Movement_WalkRight
# 128 "data/maps/BattleResort/scripts.pory"
	applymovement LOCALID_BATTLE_RESORT_BRIDGE_GUARD, BattleResort_Movement_FaceRight
# 129 "data/maps/BattleResort/scripts.pory"
	waitmovement 0
# 130 "data/maps/BattleResort/scripts.pory"
	releaseall
	return


BattleResort_EventScript_StepsGuard::
# 134 "data/maps/BattleResort/scripts.pory"
	lock
# 135 "data/maps/BattleResort/scripts.pory"
	faceplayer
# 136 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_Text_NotUpHere
# 137 "data/maps/BattleResort/scripts.pory"
	applymovement LOCALID_BATTLE_RESORT_STEPS_GUARD, BattleResort_Movement_FaceDown
# 138 "data/maps/BattleResort/scripts.pory"
	waitmovement 0
# 139 "data/maps/BattleResort/scripts.pory"
	release
	return


BattleResort_EventScript_StepsTrigger::
# 143 "data/maps/BattleResort/scripts.pory"
	lockall
# 144 "data/maps/BattleResort/scripts.pory"
	applymovement LOCALID_BATTLE_RESORT_STEPS_GUARD, BattleResort_Movement_FaceRight
# 145 "data/maps/BattleResort/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, BattleResort_Movement_FaceLeft
# 146 "data/maps/BattleResort/scripts.pory"
	waitmovement 0
# 147 "data/maps/BattleResort/scripts.pory"
	msgbox BattleResort_Text_NotUpHere
# 148 "data/maps/BattleResort/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, BattleResort_Movement_WalkDown
# 149 "data/maps/BattleResort/scripts.pory"
	applymovement LOCALID_BATTLE_RESORT_STEPS_GUARD, BattleResort_Movement_FaceDown
# 150 "data/maps/BattleResort/scripts.pory"
	waitmovement 0
# 151 "data/maps/BattleResort/scripts.pory"
	releaseall
	return


# 162 "data/maps/BattleResort/scripts.pory"
BattleResort_Movement_FaceRight:
# 162 "data/maps/BattleResort/scripts.pory"
	walk_in_place_faster_right
	step_end

# 163 "data/maps/BattleResort/scripts.pory"
BattleResort_Movement_FaceLeft:
# 163 "data/maps/BattleResort/scripts.pory"
	walk_in_place_faster_left
	step_end

# 164 "data/maps/BattleResort/scripts.pory"
BattleResort_Movement_FaceUp:
# 164 "data/maps/BattleResort/scripts.pory"
	walk_in_place_faster_up
	step_end

# 165 "data/maps/BattleResort/scripts.pory"
BattleResort_Movement_FaceDown:
# 165 "data/maps/BattleResort/scripts.pory"
	walk_in_place_faster_down
	step_end

# 166 "data/maps/BattleResort/scripts.pory"
BattleResort_Movement_WalkRight:
# 166 "data/maps/BattleResort/scripts.pory"
	walk_right
	step_end

# 167 "data/maps/BattleResort/scripts.pory"
BattleResort_Movement_WalkDown:
# 167 "data/maps/BattleResort/scripts.pory"
	walk_down
	step_end

BattleResort_EventScript_Sign_Text_0:
# 16 "data/maps/BattleResort/scripts.pory"
	.string "Battle Resort\n"
	.string "“Peace, quiet and a sea view.”$"

BattleResort_EventScript_InnSign_Text_0:
# 20 "data/maps/BattleResort/scripts.pory"
	.string "The Cove Inn\n"
	.string "Rooms, baths and breakfast$"

BattleResort_EventScript_ExchangeSign_Text_0:
# 24 "data/maps/BattleResort/scripts.pory"
	.string "Exchange Corner\n"
	.string "Spend your Battle Points here!$"

BattleResort_EventScript_CafeSign_Text_0:
# 28 "data/maps/BattleResort/scripts.pory"
	.string "Café Kopi Kosong\n"
	.string "One battle a day with our guest$"

BattleResort_EventScript_FurnitureDoor_Text_0:
# 33 "data/maps/BattleResort/scripts.pory"
	.string "Pula Interiors\n"
	.string "Furniture for the house with\l"
	.string "everything$"

BattleResort_EventScript_FurnitureDoor_Text_1:
# 35 "data/maps/BattleResort/scripts.pory"
	.string "It's locked. Through the window, there's\n"
	.string "furniture under dust sheets.$"

BattleResort_EventScript_PalaceDoor_Text_0:
# 40 "data/maps/BattleResort/scripts.pory"
	.string "The old palace is shut. The bolts\n"
	.string "haven't been drawn in years.$"

BattleResort_EventScript_ContestDoor_Text_0:
# 44 "data/maps/BattleResort/scripts.pory"
	.string "It's locked. Inside there's one big,\n"
	.string "empty room.$"

BattleResort_EventScript_Sailor_Text_0:
# 48 "data/maps/BattleResort/scripts.pory"
	.string "I used to row the guests over from\n"
	.string "Corral City. Then they built the\l"
	.string "boardwalk. Now I just sit here and look\l"
	.string "nautical.$"

BattleResort_EventScript_Gentleman_Text_0:
# 53 "data/maps/BattleResort/scripts.pory"
	.string "Three people said good morning to me\n"
	.string "today. Three! I'm paying for peace and\l"
	.string "quiet.$"

BattleResort_EventScript_Gentleman_Text_1:
# 55 "data/maps/BattleResort/scripts.pory"
	.string "Hardly anybody lives here yet. That's\n"
	.string "exactly what I'm paying for.$"

BattleResort_EventScript_Lass_Text_0:
# 61 "data/maps/BattleResort/scripts.pory"
	.string "You're the one with the keys! What's it\n"
	.string "like in there? Is it all gold?$"

BattleResort_EventScript_Lass_Text_1:
# 63 "data/maps/BattleResort/scripts.pory"
	.string "That big house lights up every night.\n"
	.string "I've never seen anyone go in.$"

BattleResort_EventScript_OldMan_Text_0:
# 69 "data/maps/BattleResort/scripts.pory"
	.string "Hear that? Voices. Keep going with that\n"
	.string "villa of yours. This is how a town\l"
	.string "starts.$"

BattleResort_EventScript_OldMan_Text_1:
# 71 "data/maps/BattleResort/scripts.pory"
	.string "They painted it, they polished it, and\n"
	.string "nobody moved in. A town needs people,\l"
	.string "not just houses.$"

BattleResort_EventScript_OldWoman_Text_0:
# 76 "data/maps/BattleResort/scripts.pory"
	.string "The old palace was here long before the\n"
	.string "houses. There was music in it once.$"

BattleResort_EventScript_Cook_Text_0:
# 80 "data/maps/BattleResort/scripts.pory"
	.string "The inn's breakfast is famous! Well, it\n"
	.string "will be. Once somebody stays there.$"

BattleResort_EventScript_Visitor1_Text_0:
# 90 "data/maps/BattleResort/scripts.pory"
	.string "Is this your house? Somebody said the\n"
	.string "{STR_VAR_1}'s lovely. We came all the\l"
	.string "way from Corral City to look at it from\l"
	.string "out here.$"

BattleResort_EventScript_Visitor1_Text_1:
# 92 "data/maps/BattleResort/scripts.pory"
	.string "Is this your house? Somebody said it\n"
	.string "was lovely inside. We came all the way\l"
	.string "from Corral City to look at it from out\l"
	.string "here.$"

BattleResort_EventScript_Visitor2_Text_0:
# 99 "data/maps/BattleResort/scripts.pory"
	.string "We're not being nosy. We're being\n"
	.string "appreciative.$"

BattleResort_EventScript_Visitor3_Text_0:
# 103 "data/maps/BattleResort/scripts.pory"
	.string "A garden made of gravel! No watering, no\n"
	.string "weeding. Whoever thought of that is a\l"
	.string "genius.$"

BattleResort_EventScript_Visitor4_Text_0:
# 107 "data/maps/BattleResort/scripts.pory"
	.string "If I stand here I can get the villa, the\n"
	.string "sea and the sunset all in one picture.$"

BattleResort_Text_NoVisitors::
# 154 "data/maps/BattleResort/scripts.pory"
	.string "The owner isn't receiving visitors.$"

BattleResort_Text_NotUpHere::
# 158 "data/maps/BattleResort/scripts.pory"
	.string "How did you get past the bridge?\p"
	.string "Never mind. The owner isn't receiving\n"
	.string "visitors, wet or dry.$"
