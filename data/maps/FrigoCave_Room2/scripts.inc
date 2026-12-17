FrigoCave_Room2_MapScripts::
# 2 "data/maps/FrigoCave_Room2/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, FrigoCave_Room2_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 5 "data/maps/FrigoCave_Room2/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, FrigoCave_Room2_MapScripts_MAP_SCRIPT_ON_LOAD
# 8 "data/maps/FrigoCave_Room2/scripts.pory"
	map_script MAP_SCRIPT_ON_RESUME, FrigoCave_Room2_MapScripts_MAP_SCRIPT_ON_RESUME
# 11 "data/maps/FrigoCave_Room2/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, FrigoCave_Room2_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

FrigoCave_Room2_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/FrigoCave_Room2/scripts.pory"
	setvar VAR_ICE_STEP_COUNT, 1
	return

FrigoCave_Room2_MapScripts_MAP_SCRIPT_ON_LOAD:
# 6 "data/maps/FrigoCave_Room2/scripts.pory"
	special FrigoCave_SetIce
	return

FrigoCave_Room2_MapScripts_MAP_SCRIPT_ON_RESUME:
# 9 "data/maps/FrigoCave_Room2/scripts.pory"
	setstepcallback STEP_CB_FRIGO_ICE
	return

FrigoCave_Room2_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
# 12 "data/maps/FrigoCave_Room2/scripts.pory"
	map_script_2 VAR_ICE_STEP_COUNT, 0, FrigoCave_Room2_EventScript_Fall
	.2byte 0


FrigoCave_Room2_EventScript_Fall::
# 20 "data/maps/FrigoCave_Room2/scripts.pory"
	lockall
# 21 "data/maps/FrigoCave_Room2/scripts.pory"
	delay 20
# 22 "data/maps/FrigoCave_Room2/scripts.pory"
	applymovement LOCALID_PLAYER, FrigoCave_Room2_EventScript_Fall_Movement_0
# 23 "data/maps/FrigoCave_Room2/scripts.pory"
	waitmovement 0
# 24 "data/maps/FrigoCave_Room2/scripts.pory"
	playse SE_FALL
# 25 "data/maps/FrigoCave_Room2/scripts.pory"
	delay 60
# 26 "data/maps/FrigoCave_Room2/scripts.pory"
	warphole MAP_FRIGO_CAVE_BELOW2
# 27 "data/maps/FrigoCave_Room2/scripts.pory"
	waitstate
	return


FrigoCave_Room2_EventScript_Rolf::
# 31 "data/maps/FrigoCave_Room2/scripts.pory"
	trainerbattle_single TRAINER_ROLF, FrigoCave_Room2_Text_RolfIntro, FrigoCave_Room2_Text_RolfDefeat
# 32 "data/maps/FrigoCave_Room2/scripts.pory"
	msgbox FrigoCave_Room2_Text_RolfPost, MSGBOX_AUTOCLOSE
	return


# 22 "data/maps/FrigoCave_Room2/scripts.pory"
FrigoCave_Room2_EventScript_Fall_Movement_0:
# 22 "data/maps/FrigoCave_Room2/scripts.pory"
	set_invisible
	step_end

FrigoCave_Room2_Text_RolfIntro::
# 35 "data/maps/FrigoCave_Room2/scripts.pory"
	.string "Go on, ask me how I got across,\n"
	.string "Outsider. I fell in four times! Four! Now\l"
	.string "it's your turn to have a bad day.$"

FrigoCave_Room2_Text_RolfDefeat::
# 39 "data/maps/FrigoCave_Room2/scripts.pory"
	.string "Five.$"

FrigoCave_Room2_Text_RolfPost::
# 43 "data/maps/FrigoCave_Room2/scripts.pory"
	.string "Tread on every square once and the\n"
	.string "whole sheet locks solid. Leave one out\l"
	.string "and you'll find out what's underneath.$"
