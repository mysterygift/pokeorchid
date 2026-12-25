IndustrialPark_Unit4_MapScripts::
# 8 "data/maps/IndustrialPark_Unit4/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, IndustrialPark_Unit4_MapScripts_MAP_SCRIPT_ON_LOAD
	.byte 0

IndustrialPark_Unit4_MapScripts_MAP_SCRIPT_ON_LOAD:
# 9 "data/maps/IndustrialPark_Unit4/scripts.pory"
	goto_if_set FLAG_TEMP_MARLIN_TURNED, IndustrialPark_Unit4_MapScripts_MAP_SCRIPT_ON_LOAD_2
IndustrialPark_Unit4_MapScripts_MAP_SCRIPT_ON_LOAD_1:
# 12 "data/maps/IndustrialPark_Unit4/scripts.pory"
	goto_if_set FLAG_MARLIN_UNIT3_DOOR, IndustrialPark_Unit4_MapScripts_MAP_SCRIPT_ON_LOAD_4
	return

IndustrialPark_Unit4_MapScripts_MAP_SCRIPT_ON_LOAD_2:
# 10 "data/maps/IndustrialPark_Unit4/scripts.pory"
	call IndustrialPark_Unit4_EventScript_PaintBelts
	goto IndustrialPark_Unit4_MapScripts_MAP_SCRIPT_ON_LOAD_1

IndustrialPark_Unit4_MapScripts_MAP_SCRIPT_ON_LOAD_4:
# 13 "data/maps/IndustrialPark_Unit4/scripts.pory"
	call IndustrialPark_Unit4_EventScript_OpenDoor
	return


IndustrialPark_Unit4_EventScript_PaintBelts::
# 19 "data/maps/IndustrialPark_Unit4/scripts.pory"
	setvar VAR_0x8004, 0
# 20 "data/maps/IndustrialPark_Unit4/scripts.pory"
	goto_if_set FLAG_TEMP_MARLIN_TURNED, IndustrialPark_Unit4_EventScript_PaintBelts_2
# 23 "data/maps/IndustrialPark_Unit4/scripts.pory"
	setvar VAR_0x8005, FALSE
IndustrialPark_Unit4_EventScript_PaintBelts_1:
# 25 "data/maps/IndustrialPark_Unit4/scripts.pory"
	callnative MarlinCo_PaintState
	return

IndustrialPark_Unit4_EventScript_PaintBelts_2:
# 21 "data/maps/IndustrialPark_Unit4/scripts.pory"
	setvar VAR_0x8005, TRUE
	goto IndustrialPark_Unit4_EventScript_PaintBelts_1


IndustrialPark_Unit4_EventScript_OpenDoor::
# 29 "data/maps/IndustrialPark_Unit4/scripts.pory"
	setvar VAR_0x8004, 24
# 30 "data/maps/IndustrialPark_Unit4/scripts.pory"
	setvar VAR_0x8005, 1
# 31 "data/maps/IndustrialPark_Unit4/scripts.pory"
	callnative MarlinCo_OpenSquare
	return


IndustrialPark_Unit4_EventScript_Lever::
# 35 "data/maps/IndustrialPark_Unit4/scripts.pory"
	lockall
# 36 "data/maps/IndustrialPark_Unit4/scripts.pory"
	msgbox IndustrialPark_Unit4_EventScript_Lever_Text_0, MSGBOX_YESNO
# 37 "data/maps/IndustrialPark_Unit4/scripts.pory"
	closemessage
# 38 "data/maps/IndustrialPark_Unit4/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq IndustrialPark_Unit4_EventScript_Lever_2
IndustrialPark_Unit4_EventScript_Lever_1:
# 51 "data/maps/IndustrialPark_Unit4/scripts.pory"
	releaseall
	return

IndustrialPark_Unit4_EventScript_Lever_2:
# 39 "data/maps/IndustrialPark_Unit4/scripts.pory"
	goto_if_set FLAG_TEMP_MARLIN_TURNED, IndustrialPark_Unit4_EventScript_Lever_5
# 42 "data/maps/IndustrialPark_Unit4/scripts.pory"
	setflag FLAG_TEMP_MARLIN_TURNED
IndustrialPark_Unit4_EventScript_Lever_4:
# 44 "data/maps/IndustrialPark_Unit4/scripts.pory"
	playse SE_SWITCH
# 45 "data/maps/IndustrialPark_Unit4/scripts.pory"
	call IndustrialPark_Unit4_EventScript_PaintBelts
# 46 "data/maps/IndustrialPark_Unit4/scripts.pory"
	special DrawWholeMapView
# 47 "data/maps/IndustrialPark_Unit4/scripts.pory"
	playse SE_BANG
# 48 "data/maps/IndustrialPark_Unit4/scripts.pory"
	waitse
# 49 "data/maps/IndustrialPark_Unit4/scripts.pory"
	msgbox IndustrialPark_Unit4_EventScript_Lever_Text_1, MSGBOX_DEFAULT
	goto IndustrialPark_Unit4_EventScript_Lever_1

IndustrialPark_Unit4_EventScript_Lever_5:
# 40 "data/maps/IndustrialPark_Unit4/scripts.pory"
	clearflag FLAG_TEMP_MARLIN_TURNED
	goto IndustrialPark_Unit4_EventScript_Lever_4


IndustrialPark_Unit4_EventScript_Crate::
# 55 "data/maps/IndustrialPark_Unit4/scripts.pory"
	lockall
# 56 "data/maps/IndustrialPark_Unit4/scripts.pory"
	msgbox IndustrialPark_Unit4_EventScript_Crate_Text_0, MSGBOX_DEFAULT
# 57 "data/maps/IndustrialPark_Unit4/scripts.pory"
	setflag FLAG_MARLIN_CODE_2
# 58 "data/maps/IndustrialPark_Unit4/scripts.pory"
	releaseall
	return


IndustrialPark_Unit4_EventScript_Keypad::
# 62 "data/maps/IndustrialPark_Unit4/scripts.pory"
	lockall
# 63 "data/maps/IndustrialPark_Unit4/scripts.pory"
	goto_if_set FLAG_MARLIN_UNIT3_DOOR, IndustrialPark_Unit4_EventScript_Keypad_2
# 65 "data/maps/IndustrialPark_Unit4/scripts.pory"
	goto_if_set FLAG_MARLIN_CODE_2, IndustrialPark_Unit4_EventScript_Keypad_3
# 75 "data/maps/IndustrialPark_Unit4/scripts.pory"
	msgbox IndustrialPark_Unit4_EventScript_Keypad_Text_3, MSGBOX_DEFAULT
IndustrialPark_Unit4_EventScript_Keypad_1:
# 77 "data/maps/IndustrialPark_Unit4/scripts.pory"
	releaseall
	return

IndustrialPark_Unit4_EventScript_Keypad_2:
# 64 "data/maps/IndustrialPark_Unit4/scripts.pory"
	msgbox IndustrialPark_Unit4_EventScript_Keypad_Text_0, MSGBOX_DEFAULT
	goto IndustrialPark_Unit4_EventScript_Keypad_1

IndustrialPark_Unit4_EventScript_Keypad_3:
# 66 "data/maps/IndustrialPark_Unit4/scripts.pory"
	msgbox IndustrialPark_Unit4_EventScript_Keypad_Text_1, MSGBOX_DEFAULT
# 67 "data/maps/IndustrialPark_Unit4/scripts.pory"
	playse SE_PIN
# 68 "data/maps/IndustrialPark_Unit4/scripts.pory"
	waitse
# 69 "data/maps/IndustrialPark_Unit4/scripts.pory"
	setflag FLAG_MARLIN_UNIT3_DOOR
# 70 "data/maps/IndustrialPark_Unit4/scripts.pory"
	call IndustrialPark_Unit4_EventScript_OpenDoor
# 71 "data/maps/IndustrialPark_Unit4/scripts.pory"
	special DrawWholeMapView
# 72 "data/maps/IndustrialPark_Unit4/scripts.pory"
	playse SE_DOOR
# 73 "data/maps/IndustrialPark_Unit4/scripts.pory"
	msgbox IndustrialPark_Unit4_EventScript_Keypad_Text_2, MSGBOX_DEFAULT
	goto IndustrialPark_Unit4_EventScript_Keypad_1


IndustrialPark_Unit4_EventScript_Worker::
# 81 "data/maps/IndustrialPark_Unit4/scripts.pory"
	msgbox IndustrialPark_Unit4_EventScript_Worker_Text_0, MSGBOX_NPC
	return


IndustrialPark_Unit4_EventScript_GruntNorth::
# 85 "data/maps/IndustrialPark_Unit4/scripts.pory"
	trainerbattle_single TRAINER_GRUNT_MARLIN_3, IndustrialPark_Unit4_EventScript_GruntNorth_Text_0, IndustrialPark_Unit4_EventScript_GruntNorth_Text_1
# 86 "data/maps/IndustrialPark_Unit4/scripts.pory"
	msgbox IndustrialPark_Unit4_EventScript_GruntNorth_Text_2, MSGBOX_AUTOCLOSE
	return


IndustrialPark_Unit4_EventScript_GruntSouth::
# 90 "data/maps/IndustrialPark_Unit4/scripts.pory"
	trainerbattle_single TRAINER_GRUNT_MARLIN_4, IndustrialPark_Unit4_EventScript_GruntSouth_Text_0, IndustrialPark_Unit4_EventScript_GruntSouth_Text_1
# 91 "data/maps/IndustrialPark_Unit4/scripts.pory"
	msgbox IndustrialPark_Unit4_EventScript_GruntSouth_Text_2, MSGBOX_AUTOCLOSE
	return


IndustrialPark_Unit4_EventScript_Lever_Text_0:
# 36 "data/maps/IndustrialPark_Unit4/scripts.pory"
	.string "It's the lever for the sorting belts.\n"
	.string "Pull it?$"

IndustrialPark_Unit4_EventScript_Lever_Text_1:
# 49 "data/maps/IndustrialPark_Unit4/scripts.pory"
	.string "Clunk! Every belt in the unit has turned\n"
	.string "round.$"

IndustrialPark_Unit4_EventScript_Crate_Text_0:
# 56 "data/maps/IndustrialPark_Unit4/scripts.pory"
	.string "It's a crate addressed to Changu City.\n"
	.string "Somebody has stencilled 6082 on its lid,\l"
	.string "under an arrow to Unit 3.$"

IndustrialPark_Unit4_EventScript_Keypad_Text_0:
# 64 "data/maps/IndustrialPark_Unit4/scripts.pory"
	.string "The door to the next unit is open.$"

IndustrialPark_Unit4_EventScript_Keypad_Text_1:
# 66 "data/maps/IndustrialPark_Unit4/scripts.pory"
	.string "You key in the code from the crate.$"

IndustrialPark_Unit4_EventScript_Keypad_Text_2:
# 73 "data/maps/IndustrialPark_Unit4/scripts.pory"
	.string "The lock clicks, and the door to Unit 3\n"
	.string "opens.$"

IndustrialPark_Unit4_EventScript_Keypad_Text_3:
# 75 "data/maps/IndustrialPark_Unit4/scripts.pory"
	.string "The door is locked. The keypad beside it\n"
	.string "wants a four-digit code.$"

IndustrialPark_Unit4_EventScript_Worker_Text_0:
# 81 "data/maps/IndustrialPark_Unit4/scripts.pory"
	.string "Everything in here goes round on the\n"
	.string "belts. The booth turns them round.$"

IndustrialPark_Unit4_EventScript_GruntNorth_Text_0:
# 85 "data/maps/IndustrialPark_Unit4/scripts.pory"
	.string "No entry means no entry! Didn't you\n"
	.string "read the sign?$"

IndustrialPark_Unit4_EventScript_GruntNorth_Text_1:
# 85 "data/maps/IndustrialPark_Unit4/scripts.pory"
	.string "Go on, then. The belts will take you for\n"
	.string "a ride.$"

IndustrialPark_Unit4_EventScript_GruntNorth_Text_2:
# 86 "data/maps/IndustrialPark_Unit4/scripts.pory"
	.string "Every crate in here is water for some\n"
	.string "town. They'll pay what we ask for it,\l"
	.string "too.$"

IndustrialPark_Unit4_EventScript_GruntSouth_Text_0:
# 90 "data/maps/IndustrialPark_Unit4/scripts.pory"
	.string "Keep your hands off that lever. It's my\n"
	.string "job to pull it!$"

IndustrialPark_Unit4_EventScript_GruntSouth_Text_1:
# 90 "data/maps/IndustrialPark_Unit4/scripts.pory"
	.string "Fine, pull it yourself, then.$"

IndustrialPark_Unit4_EventScript_GruntSouth_Text_2:
# 91 "data/maps/IndustrialPark_Unit4/scripts.pory"
	.string "I've been riding these belts all day. I'm\n"
	.string "starting to feel seasick.$"
