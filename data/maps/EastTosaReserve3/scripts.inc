EastTosaReserve3_MapScripts::
# 2 "data/maps/EastTosaReserve3/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, EastTosaReserve3_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

EastTosaReserve3_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/EastTosaReserve3/scripts.pory"
	call EastTosaReserve3_EventScript_GatePlace
	return


EastTosaReserve3_EventScript_Sign::
# 9 "data/maps/EastTosaReserve3/scripts.pory"
	msgbox EastTosaReserve3_EventScript_Sign_Text_0, MSGBOX_SIGN
	return


EastTosaReserve3_EventScript_Npc1::
# 13 "data/maps/EastTosaReserve3/scripts.pory"
	msgbox EastTosaReserve3_EventScript_Npc1_Text_0, MSGBOX_NPC
	return


EastTosaReserve3_EventScript_Npc2::
# 17 "data/maps/EastTosaReserve3/scripts.pory"
	msgbox EastTosaReserve3_EventScript_Npc2_Text_0, MSGBOX_NPC
	return


EastTosaReserve3_EventScript_WoodRanger::
# 22 "data/maps/EastTosaReserve3/scripts.pory"
	msgbox EastTosaReserve3_EventScript_WoodRanger_Text_0, MSGBOX_NPC
	return


EastTosaReserve3_EventScript_GatePlace::
# 28 "data/maps/EastTosaReserve3/scripts.pory"
	goto_if_set FLAG_BADGE04_GET, EastTosaReserve3_EventScript_GatePlace_2
# 28 "data/maps/EastTosaReserve3/scripts.pory"
	goto_if_set FLAG_BADGE05_GET, EastTosaReserve3_EventScript_GatePlace_2
# 28 "data/maps/EastTosaReserve3/scripts.pory"
	goto_if_set FLAG_BADGE06_GET, EastTosaReserve3_EventScript_GatePlace_2
# 28 "data/maps/EastTosaReserve3/scripts.pory"
	goto_if_set FLAG_BADGE07_GET, EastTosaReserve3_EventScript_GatePlace_2
# 28 "data/maps/EastTosaReserve3/scripts.pory"
	goto_if_set FLAG_BADGE08_GET, EastTosaReserve3_EventScript_GatePlace_2
# 28 "data/maps/EastTosaReserve3/scripts.pory"
	goto_if_set FLAG_VISITED_MAUVILLE_CITY, EastTosaReserve3_EventScript_GatePlace_2
# 31 "data/maps/EastTosaReserve3/scripts.pory"
	setvar VAR_TEMP_7, 1
EastTosaReserve3_EventScript_GatePlace_1:
	return

EastTosaReserve3_EventScript_GatePlace_2:
# 29 "data/maps/EastTosaReserve3/scripts.pory"
	setvar VAR_TEMP_7, 0
	goto EastTosaReserve3_EventScript_GatePlace_1


EastTosaReserve3_EventScript_Gate::
# 37 "data/maps/EastTosaReserve3/scripts.pory"
	specialvar VAR_RESULT, GetPlayerFacingDirection
# 38 "data/maps/EastTosaReserve3/scripts.pory"
	compare VAR_RESULT, DIR_EAST
	goto_if_ne EastTosaReserve3_EventScript_Gate_2
# 41 "data/maps/EastTosaReserve3/scripts.pory"
	lockall
# 42 "data/maps/EastTosaReserve3/scripts.pory"
	playse SE_PIN
# 43 "data/maps/EastTosaReserve3/scripts.pory"
	msgbox EastTosaReserve3_EventScript_Gate_Text_0
# 44 "data/maps/EastTosaReserve3/scripts.pory"
	closemessage
# 45 "data/maps/EastTosaReserve3/scripts.pory"
	applymovement LOCALID_PLAYER, EastTosaReserve3_EventScript_Gate_Movement_0
# 46 "data/maps/EastTosaReserve3/scripts.pory"
	waitmovement 0
# 47 "data/maps/EastTosaReserve3/scripts.pory"
	releaseall
	end

EastTosaReserve3_EventScript_Gate_2:
	end


EastTosaReserve3_EventScript_GatePerson::
# 52 "data/maps/EastTosaReserve3/scripts.pory"
	compare VAR_TEMP_7, 1
	goto_if_eq EastTosaReserve3_EventScript_GatePerson_2
# 55 "data/maps/EastTosaReserve3/scripts.pory"
	msgbox EastTosaReserve3_EventScript_GatePerson_Text_0, MSGBOX_NPC
EastTosaReserve3_EventScript_GatePerson_1:
	end

EastTosaReserve3_EventScript_GatePerson_2:
# 53 "data/maps/EastTosaReserve3/scripts.pory"
	msgbox EastTosaReserve3_EventScript_Gate_Text_0, MSGBOX_NPC
	goto EastTosaReserve3_EventScript_GatePerson_1


# 45 "data/maps/EastTosaReserve3/scripts.pory"
EastTosaReserve3_EventScript_Gate_Movement_0:
# 45 "data/maps/EastTosaReserve3/scripts.pory"
	walk_left
# 45 "data/maps/EastTosaReserve3/scripts.pory"
	face_right
	step_end

EastTosaReserve3_EventScript_Sign_Text_0:
# 9 "data/maps/EastTosaReserve3/scripts.pory"
	.string "East Tosa Reserve\n"
	.string "East: Senoko City$"

EastTosaReserve3_EventScript_Npc1_Text_0:
# 13 "data/maps/EastTosaReserve3/scripts.pory"
	.string "On a clear day you can see Senoko's wind\n"
	.string "turbines from here. Mo keeps the whole\l"
	.string "region running.$"

EastTosaReserve3_EventScript_Npc2_Text_0:
# 17 "data/maps/EastTosaReserve3/scripts.pory"
	.string "I'm walking the whole reserve, end to\n"
	.string "end. Bura City to Senoko City! My feet\l"
	.string "hate me.$"

EastTosaReserve3_EventScript_WoodRanger_Text_0:
# 22 "data/maps/EastTosaReserve3/scripts.pory"
	.string "That pond runs back a long way, right\n"
	.string "under the trees. I've heard things\l"
	.string "calling from the far side.$"

EastTosaReserve3_EventScript_Gate_Text_0:
# 43 "data/maps/EastTosaReserve3/scripts.pory"
	.string "Whoa, stop there! The wind's brought a\n"
	.string "cable down on the Senoko road, and it's\l"
	.string "live.\p"
	.string "Anybody Tork has trained knows how to\n"
	.string "get past one of those. Have you got his\l"
	.string "Badge? No? Then not today.$"

EastTosaReserve3_EventScript_GatePerson_Text_0:
# 55 "data/maps/EastTosaReserve3/scripts.pory"
	.string "Tork's lot can walk past anything.\n"
	.string "Senoko City's just ahead.$"
