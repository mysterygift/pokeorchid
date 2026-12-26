IndustrialPark_Unit1_MapScripts::
# 11 "data/maps/IndustrialPark_Unit1/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, IndustrialPark_Unit1_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 16 "data/maps/IndustrialPark_Unit1/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, IndustrialPark_Unit1_MapScripts_MAP_SCRIPT_ON_LOAD
	.byte 0

IndustrialPark_Unit1_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 12 "data/maps/IndustrialPark_Unit1/scripts.pory"
	goto_if_set FLAG_MARLIN_OFFICE_REACHED, IndustrialPark_Unit1_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

IndustrialPark_Unit1_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 13 "data/maps/IndustrialPark_Unit1/scripts.pory"
	setvar VAR_TEMP_1, 2
	return

IndustrialPark_Unit1_MapScripts_MAP_SCRIPT_ON_LOAD:
# 17 "data/maps/IndustrialPark_Unit1/scripts.pory"
	call IndustrialPark_Unit1_EventScript_PaintCrane
# 18 "data/maps/IndustrialPark_Unit1/scripts.pory"
	goto_if_set FLAG_MARLIN_FRONT_OPEN, IndustrialPark_Unit1_MapScripts_MAP_SCRIPT_ON_LOAD_1
	return

IndustrialPark_Unit1_MapScripts_MAP_SCRIPT_ON_LOAD_1:
# 19 "data/maps/IndustrialPark_Unit1/scripts.pory"
	setvar VAR_0x8004, 4
# 20 "data/maps/IndustrialPark_Unit1/scripts.pory"
	setvar VAR_0x8005, 19
# 21 "data/maps/IndustrialPark_Unit1/scripts.pory"
	callnative MarlinCo_OpenSquare
# 22 "data/maps/IndustrialPark_Unit1/scripts.pory"
	setvar VAR_0x8004, 5
# 23 "data/maps/IndustrialPark_Unit1/scripts.pory"
	callnative MarlinCo_OpenSquare
	return


IndustrialPark_Unit1_EventScript_PaintCrane::
# 30 "data/maps/IndustrialPark_Unit1/scripts.pory"
	compare VAR_TEMP_1, 0
	goto_if_ne IndustrialPark_Unit1_EventScript_PaintCrane_1
	return

IndustrialPark_Unit1_EventScript_PaintCrane_1:
# 31 "data/maps/IndustrialPark_Unit1/scripts.pory"
	copyvar VAR_0x8004, VAR_TEMP_1
# 32 "data/maps/IndustrialPark_Unit1/scripts.pory"
	subvar VAR_0x8004, 1
# 33 "data/maps/IndustrialPark_Unit1/scripts.pory"
	setvar VAR_0x8005, TRUE
# 34 "data/maps/IndustrialPark_Unit1/scripts.pory"
	callnative MarlinCo_PaintState
	return


IndustrialPark_Unit1_EventScript_ClearCrane::
# 39 "data/maps/IndustrialPark_Unit1/scripts.pory"
	compare VAR_TEMP_1, 0
	goto_if_ne IndustrialPark_Unit1_EventScript_ClearCrane_1
	return

IndustrialPark_Unit1_EventScript_ClearCrane_1:
# 40 "data/maps/IndustrialPark_Unit1/scripts.pory"
	copyvar VAR_0x8004, VAR_TEMP_1
# 41 "data/maps/IndustrialPark_Unit1/scripts.pory"
	subvar VAR_0x8004, 1
# 42 "data/maps/IndustrialPark_Unit1/scripts.pory"
	setvar VAR_0x8005, FALSE
# 43 "data/maps/IndustrialPark_Unit1/scripts.pory"
	callnative MarlinCo_PaintState
	return


IndustrialPark_Unit1_EventScript_Crane::
# 48 "data/maps/IndustrialPark_Unit1/scripts.pory"
	lockall
# 49 "data/maps/IndustrialPark_Unit1/scripts.pory"
	msgbox IndustrialPark_Unit1_EventScript_Crane_Text_0, MSGBOX_YESNO
# 50 "data/maps/IndustrialPark_Unit1/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq IndustrialPark_Unit1_EventScript_Crane_2
IndustrialPark_Unit1_EventScript_Crane_1:
# 65 "data/maps/IndustrialPark_Unit1/scripts.pory"
	closemessage
# 66 "data/maps/IndustrialPark_Unit1/scripts.pory"
	releaseall
	return

IndustrialPark_Unit1_EventScript_Crane_2:
# 51 "data/maps/IndustrialPark_Unit1/scripts.pory"
	closemessage
# 52 "data/maps/IndustrialPark_Unit1/scripts.pory"
	playse SE_SWITCH
# 53 "data/maps/IndustrialPark_Unit1/scripts.pory"
	waitse
# 54 "data/maps/IndustrialPark_Unit1/scripts.pory"
	call IndustrialPark_Unit1_EventScript_ClearCrane
# 55 "data/maps/IndustrialPark_Unit1/scripts.pory"
	addvar VAR_TEMP_1, 1
# 56 "data/maps/IndustrialPark_Unit1/scripts.pory"
	compare VAR_TEMP_1, 3
	goto_if_ge IndustrialPark_Unit1_EventScript_Crane_5
IndustrialPark_Unit1_EventScript_Crane_4:
# 59 "data/maps/IndustrialPark_Unit1/scripts.pory"
	call IndustrialPark_Unit1_EventScript_PaintCrane
# 60 "data/maps/IndustrialPark_Unit1/scripts.pory"
	special DrawWholeMapView
# 61 "data/maps/IndustrialPark_Unit1/scripts.pory"
	playse SE_BANG
# 62 "data/maps/IndustrialPark_Unit1/scripts.pory"
	waitse
# 63 "data/maps/IndustrialPark_Unit1/scripts.pory"
	msgbox IndustrialPark_Unit1_EventScript_Crane_Text_1, MSGBOX_DEFAULT
	goto IndustrialPark_Unit1_EventScript_Crane_1

IndustrialPark_Unit1_EventScript_Crane_5:
# 57 "data/maps/IndustrialPark_Unit1/scripts.pory"
	setvar VAR_TEMP_1, 0
	goto IndustrialPark_Unit1_EventScript_Crane_4


IndustrialPark_Unit1_EventScript_Crane1::
# 70 "data/maps/IndustrialPark_Unit1/scripts.pory"
	call IndustrialPark_Unit1_EventScript_Crane
	return


IndustrialPark_Unit1_EventScript_Crane2::
# 74 "data/maps/IndustrialPark_Unit1/scripts.pory"
	call IndustrialPark_Unit1_EventScript_Crane
	return


IndustrialPark_Unit1_EventScript_Front::
# 78 "data/maps/IndustrialPark_Unit1/scripts.pory"
	goto_if_unset FLAG_MARLIN_FRONT_OPEN, IndustrialPark_Unit1_EventScript_Front_1
	return

IndustrialPark_Unit1_EventScript_Front_1:
# 79 "data/maps/IndustrialPark_Unit1/scripts.pory"
	msgbox IndustrialPark_Unit1_EventScript_Front_Text_0, MSGBOX_SIGN
	return


IndustrialPark_Unit1_EventScript_GruntFloor::
# 84 "data/maps/IndustrialPark_Unit1/scripts.pory"
	trainerbattle_single TRAINER_GRUNT_MARLIN_7, IndustrialPark_Unit1_EventScript_GruntFloor_Text_0, IndustrialPark_Unit1_EventScript_GruntFloor_Text_1
# 85 "data/maps/IndustrialPark_Unit1/scripts.pory"
	msgbox IndustrialPark_Unit1_EventScript_GruntFloor_Text_2, MSGBOX_AUTOCLOSE
	return


IndustrialPark_Unit1_EventScript_GruntWay::
# 89 "data/maps/IndustrialPark_Unit1/scripts.pory"
	trainerbattle_single TRAINER_GRUNT_MARLIN_8, IndustrialPark_Unit1_EventScript_GruntWay_Text_0, IndustrialPark_Unit1_EventScript_GruntWay_Text_1
# 90 "data/maps/IndustrialPark_Unit1/scripts.pory"
	msgbox IndustrialPark_Unit1_EventScript_GruntWay_Text_2, MSGBOX_AUTOCLOSE
	return


IndustrialPark_Unit1_EventScript_Crane_Text_0:
# 49 "data/maps/IndustrialPark_Unit1/scripts.pory"
	.string "It's the crane's controls. Move the\n"
	.string "container to the next yellow bay?$"

IndustrialPark_Unit1_EventScript_Crane_Text_1:
# 63 "data/maps/IndustrialPark_Unit1/scripts.pory"
	.string "The crane runs along its rail and sets\n"
	.string "the container down.$"

IndustrialPark_Unit1_EventScript_Front_Text_0:
# 79 "data/maps/IndustrialPark_Unit1/scripts.pory"
	.string "The front shutter is down. It's worked\n"
	.string "from somewhere up in the office.$"

IndustrialPark_Unit1_EventScript_GruntFloor_Text_0:
# 84 "data/maps/IndustrialPark_Unit1/scripts.pory"
	.string "Nobody gets up to the office! The\n"
	.string "foreman's orders!$"

IndustrialPark_Unit1_EventScript_GruntFloor_Text_1:
# 84 "data/maps/IndustrialPark_Unit1/scripts.pory"
	.string "The foreman won't like this one bit.$"

IndustrialPark_Unit1_EventScript_GruntFloor_Text_2:
# 85 "data/maps/IndustrialPark_Unit1/scripts.pory"
	.string "The crane drops a box wherever there's\n"
	.string "a yellow mark.$"

IndustrialPark_Unit1_EventScript_GruntWay_Text_0:
# 89 "data/maps/IndustrialPark_Unit1/scripts.pory"
	.string "You came through all three units? On\n"
	.string "your own?$"

IndustrialPark_Unit1_EventScript_GruntWay_Text_1:
# 89 "data/maps/IndustrialPark_Unit1/scripts.pory"
	.string "I should have stayed in Unit 3.$"

IndustrialPark_Unit1_EventScript_GruntWay_Text_2:
# 90 "data/maps/IndustrialPark_Unit1/scripts.pory"
	.string "Those are the last papers we've got.\n"
	.string "The foreman's packing them up as we\l"
	.string "speak.$"
