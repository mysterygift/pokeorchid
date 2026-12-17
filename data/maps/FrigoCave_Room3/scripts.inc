FrigoCave_Room3_MapScripts::
# 2 "data/maps/FrigoCave_Room3/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, FrigoCave_Room3_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 5 "data/maps/FrigoCave_Room3/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, FrigoCave_Room3_MapScripts_MAP_SCRIPT_ON_LOAD
# 8 "data/maps/FrigoCave_Room3/scripts.pory"
	map_script MAP_SCRIPT_ON_RESUME, FrigoCave_Room3_MapScripts_MAP_SCRIPT_ON_RESUME
# 11 "data/maps/FrigoCave_Room3/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, FrigoCave_Room3_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

FrigoCave_Room3_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/FrigoCave_Room3/scripts.pory"
	setvar VAR_ICE_STEP_COUNT, 1
	return

FrigoCave_Room3_MapScripts_MAP_SCRIPT_ON_LOAD:
# 6 "data/maps/FrigoCave_Room3/scripts.pory"
	special FrigoCave_SetIce
	return

FrigoCave_Room3_MapScripts_MAP_SCRIPT_ON_RESUME:
# 9 "data/maps/FrigoCave_Room3/scripts.pory"
	setstepcallback STEP_CB_FRIGO_ICE
	return

FrigoCave_Room3_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
# 12 "data/maps/FrigoCave_Room3/scripts.pory"
	map_script_2 VAR_ICE_STEP_COUNT, 0, FrigoCave_Room3_EventScript_Fall
	.2byte 0


FrigoCave_Room3_EventScript_Fall::
# 20 "data/maps/FrigoCave_Room3/scripts.pory"
	lockall
# 21 "data/maps/FrigoCave_Room3/scripts.pory"
	delay 20
# 22 "data/maps/FrigoCave_Room3/scripts.pory"
	applymovement LOCALID_PLAYER, FrigoCave_Room3_EventScript_Fall_Movement_0
# 23 "data/maps/FrigoCave_Room3/scripts.pory"
	waitmovement 0
# 24 "data/maps/FrigoCave_Room3/scripts.pory"
	playse SE_FALL
# 25 "data/maps/FrigoCave_Room3/scripts.pory"
	delay 60
# 26 "data/maps/FrigoCave_Room3/scripts.pory"
	warphole MAP_FRIGO_CAVE_BELOW3
# 27 "data/maps/FrigoCave_Room3/scripts.pory"
	waitstate
	return


FrigoCave_Room3_EventScript_Ingvar::
# 31 "data/maps/FrigoCave_Room3/scripts.pory"
	trainerbattle_single TRAINER_INGVAR, FrigoCave_Room3_Text_IngvarIntro, FrigoCave_Room3_Text_IngvarDefeat
# 32 "data/maps/FrigoCave_Room3/scripts.pory"
	msgbox FrigoCave_Room3_Text_IngvarPost, MSGBOX_AUTOCLOSE
	return


# 22 "data/maps/FrigoCave_Room3/scripts.pory"
FrigoCave_Room3_EventScript_Fall_Movement_0:
# 22 "data/maps/FrigoCave_Room3/scripts.pory"
	set_invisible
	step_end

FrigoCave_Room3_Text_IngvarIntro::
# 35 "data/maps/FrigoCave_Room3/scripts.pory"
	.string "This is as near to the giant as my\n"
	.string "dragons will go, Outsider. I've never\l"
	.string "seen them afraid of anything else.$"

FrigoCave_Room3_Text_IngvarDefeat::
# 39 "data/maps/FrigoCave_Room3/scripts.pory"
	.string "And they weren't afraid of you, until\n"
	.string "now.$"

FrigoCave_Room3_Text_IngvarPost::
# 43 "data/maps/FrigoCave_Room3/scripts.pory"
	.string "Crack every thin patch and the way\n"
	.string "opens. After that there's only the cold,\l"
	.string "and what makes it.$"
