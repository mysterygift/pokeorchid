RegolisShrine_Room1_MapScripts::
# 2 "data/maps/RegolisShrine_Room1/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, RegolisShrine_Room1_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 6 "data/maps/RegolisShrine_Room1/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, RegolisShrine_Room1_MapScripts_MAP_SCRIPT_ON_LOAD
	.byte 0

RegolisShrine_Room1_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/RegolisShrine_Room1/scripts.pory"
	call RegolisShrine_EventScript_OnTransition
	end

RegolisShrine_Room1_MapScripts_MAP_SCRIPT_ON_LOAD:
# 7 "data/maps/RegolisShrine_Room1/scripts.pory"
	call RegolisShrine_EventScript_OnLoad
	end


RegolisShrine_EventScript_OnTransition::
# 16 "data/maps/RegolisShrine_Room1/scripts.pory"
	setflag FLAG_SYS_USE_STRENGTH
# 17 "data/maps/RegolisShrine_Room1/scripts.pory"
	specialvar VAR_RESULT, RegolisShrine_HasSandRunOut
# 18 "data/maps/RegolisShrine_Room1/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne RegolisShrine_EventScript_OnTransition_2
RegolisShrine_EventScript_OnTransition_1:
	return

RegolisShrine_EventScript_OnTransition_2:
# 19 "data/maps/RegolisShrine_Room1/scripts.pory"
	setvar VAR_TEMP_4, 1
	goto RegolisShrine_EventScript_OnTransition_1


RegolisShrine_EventScript_OnLoad::
# 25 "data/maps/RegolisShrine_Room1/scripts.pory"
	special RegolisShrine_SetSand
	return


RegolisShrine_EventScript_Boulder::
# 30 "data/maps/RegolisShrine_Room1/scripts.pory"
	msgbox RegolisShrine_EventScript_Boulder_Text_0, MSGBOX_SIGN
	return


RegolisShrine_EventScript_FarDoor::
# 35 "data/maps/RegolisShrine_Room1/scripts.pory"
	lockall
# 36 "data/maps/RegolisShrine_Room1/scripts.pory"
	setvar VAR_TEMP_4, 1
# 37 "data/maps/RegolisShrine_Room1/scripts.pory"
	special RegolisShrine_LetSandRunOut
# 38 "data/maps/RegolisShrine_Room1/scripts.pory"
	waitstate
# 39 "data/maps/RegolisShrine_Room1/scripts.pory"
	msgbox RegolisShrine_EventScript_FarDoor_Text_0
# 40 "data/maps/RegolisShrine_Room1/scripts.pory"
	releaseall
	return


RegolisShrine_Room1_EventScript_Bodil::
# 44 "data/maps/RegolisShrine_Room1/scripts.pory"
	trainerbattle_single TRAINER_BODIL, RegolisShrine_Room1_Text_BodilIntro, RegolisShrine_Room1_Text_BodilDefeat
# 45 "data/maps/RegolisShrine_Room1/scripts.pory"
	msgbox RegolisShrine_Room1_Text_BodilPost, MSGBOX_AUTOCLOSE
	return


RegolisShrine_EventScript_Boulder_Text_0:
# 30 "data/maps/RegolisShrine_Room1/scripts.pory"
	.string "The wind has worn this boulder round. It\n"
	.string "would roll if you walked into it.$"

RegolisShrine_EventScript_FarDoor_Text_0:
# 39 "data/maps/RegolisShrine_Room1/scripts.pory"
	.string "Behind you, the last of the sand runs\n"
	.string "out.$"

RegolisShrine_Room1_Text_BodilIntro::
# 48 "data/maps/RegolisShrine_Room1/scripts.pory"
	.string "Hear that hiss, Outsider? That's the\n"
	.string "desert coming down on our heads. Let's\l"
	.string "not waste what's left!$"

RegolisShrine_Room1_Text_BodilDefeat::
# 52 "data/maps/RegolisShrine_Room1/scripts.pory"
	.string "Buried!$"

RegolisShrine_Room1_Text_BodilPost::
# 56 "data/maps/RegolisShrine_Room1/scripts.pory"
	.string "The sand has to go somewhere. Shut one\n"
	.string "crack, and it comes up in another place.\l"
	.string "I've been round this room six times\l"
	.string "working that out.$"
