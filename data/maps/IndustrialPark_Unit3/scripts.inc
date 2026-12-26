IndustrialPark_Unit3_MapScripts::
# 10 "data/maps/IndustrialPark_Unit3/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, IndustrialPark_Unit3_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 17 "data/maps/IndustrialPark_Unit3/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, IndustrialPark_Unit3_MapScripts_MAP_SCRIPT_ON_LOAD
	.byte 0

IndustrialPark_Unit3_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 11 "data/maps/IndustrialPark_Unit3/scripts.pory"
	goto_if_set FLAG_MARLIN_POWER_LIGHTS, IndustrialPark_Unit3_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
# 14 "data/maps/IndustrialPark_Unit3/scripts.pory"
	setflashlevel 7
	return

IndustrialPark_Unit3_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 12 "data/maps/IndustrialPark_Unit3/scripts.pory"
	setflashlevel 0
	return

IndustrialPark_Unit3_MapScripts_MAP_SCRIPT_ON_LOAD:
# 18 "data/maps/IndustrialPark_Unit3/scripts.pory"
	goto_if_set FLAG_MARLIN_UNIT1_DOOR, IndustrialPark_Unit3_MapScripts_MAP_SCRIPT_ON_LOAD_1
	return

IndustrialPark_Unit3_MapScripts_MAP_SCRIPT_ON_LOAD_1:
# 19 "data/maps/IndustrialPark_Unit3/scripts.pory"
	call IndustrialPark_Unit3_EventScript_OpenShutter
	return


IndustrialPark_Unit3_EventScript_OpenShutter::
# 25 "data/maps/IndustrialPark_Unit3/scripts.pory"
	setvar VAR_0x8004, 1
# 26 "data/maps/IndustrialPark_Unit3/scripts.pory"
	setvar VAR_0x8005, 1
# 27 "data/maps/IndustrialPark_Unit3/scripts.pory"
	callnative MarlinCo_OpenSquare
# 28 "data/maps/IndustrialPark_Unit3/scripts.pory"
	setvar VAR_0x8004, 2
# 29 "data/maps/IndustrialPark_Unit3/scripts.pory"
	callnative MarlinCo_OpenSquare
	return


IndustrialPark_Unit3_EventScript_Count::
# 34 "data/maps/IndustrialPark_Unit3/scripts.pory"
	setvar VAR_0x8006, 0
# 35 "data/maps/IndustrialPark_Unit3/scripts.pory"
	goto_if_set FLAG_MARLIN_POWER_LIGHTS, IndustrialPark_Unit3_EventScript_Count_2
IndustrialPark_Unit3_EventScript_Count_1:
# 38 "data/maps/IndustrialPark_Unit3/scripts.pory"
	goto_if_set FLAG_MARLIN_POWER_LIFT, IndustrialPark_Unit3_EventScript_Count_5
IndustrialPark_Unit3_EventScript_Count_4:
# 41 "data/maps/IndustrialPark_Unit3/scripts.pory"
	goto_if_set FLAG_MARLIN_POWER_SHUTTER, IndustrialPark_Unit3_EventScript_Count_7
	return

IndustrialPark_Unit3_EventScript_Count_2:
# 36 "data/maps/IndustrialPark_Unit3/scripts.pory"
	addvar VAR_0x8006, 1
	goto IndustrialPark_Unit3_EventScript_Count_1

IndustrialPark_Unit3_EventScript_Count_5:
# 39 "data/maps/IndustrialPark_Unit3/scripts.pory"
	addvar VAR_0x8006, 1
	goto IndustrialPark_Unit3_EventScript_Count_4

IndustrialPark_Unit3_EventScript_Count_7:
# 42 "data/maps/IndustrialPark_Unit3/scripts.pory"
	addvar VAR_0x8006, 1
	return


IndustrialPark_Unit3_EventScript_Status::
# 47 "data/maps/IndustrialPark_Unit3/scripts.pory"
	goto_if_set FLAG_MARLIN_POWER_LIGHTS, IndustrialPark_Unit3_EventScript_Status_17
IndustrialPark_Unit3_EventScript_Status_15:
# 49 "data/maps/IndustrialPark_Unit3/scripts.pory"
	goto_if_set FLAG_MARLIN_POWER_LIGHTS, IndustrialPark_Unit3_EventScript_Status_14
IndustrialPark_Unit3_EventScript_Status_12:
# 51 "data/maps/IndustrialPark_Unit3/scripts.pory"
	goto_if_set FLAG_MARLIN_POWER_LIFT, IndustrialPark_Unit3_EventScript_Status_11
IndustrialPark_Unit3_EventScript_Status_10:
# 53 "data/maps/IndustrialPark_Unit3/scripts.pory"
	goto_if_set FLAG_MARLIN_POWER_LIGHTS, IndustrialPark_Unit3_EventScript_Status_4
# 55 "data/maps/IndustrialPark_Unit3/scripts.pory"
	goto_if_set FLAG_MARLIN_POWER_LIFT, IndustrialPark_Unit3_EventScript_Status_5
# 57 "data/maps/IndustrialPark_Unit3/scripts.pory"
	goto_if_set FLAG_MARLIN_POWER_SHUTTER, IndustrialPark_Unit3_EventScript_Status_6
# 60 "data/maps/IndustrialPark_Unit3/scripts.pory"
	msgbox IndustrialPark_Unit3_EventScript_Status_Text_6, MSGBOX_DEFAULT
	return

IndustrialPark_Unit3_EventScript_Status_1:
# 48 "data/maps/IndustrialPark_Unit3/scripts.pory"
	msgbox IndustrialPark_Unit3_EventScript_Status_Text_0, MSGBOX_DEFAULT
	return

IndustrialPark_Unit3_EventScript_Status_2:
# 50 "data/maps/IndustrialPark_Unit3/scripts.pory"
	msgbox IndustrialPark_Unit3_EventScript_Status_Text_1, MSGBOX_DEFAULT
	return

IndustrialPark_Unit3_EventScript_Status_3:
# 52 "data/maps/IndustrialPark_Unit3/scripts.pory"
	msgbox IndustrialPark_Unit3_EventScript_Status_Text_2, MSGBOX_DEFAULT
	return

IndustrialPark_Unit3_EventScript_Status_4:
# 54 "data/maps/IndustrialPark_Unit3/scripts.pory"
	msgbox IndustrialPark_Unit3_EventScript_Status_Text_3, MSGBOX_DEFAULT
	return

IndustrialPark_Unit3_EventScript_Status_5:
# 56 "data/maps/IndustrialPark_Unit3/scripts.pory"
	msgbox IndustrialPark_Unit3_EventScript_Status_Text_4, MSGBOX_DEFAULT
	return

IndustrialPark_Unit3_EventScript_Status_6:
# 58 "data/maps/IndustrialPark_Unit3/scripts.pory"
	msgbox IndustrialPark_Unit3_EventScript_Status_Text_5, MSGBOX_DEFAULT
	return

IndustrialPark_Unit3_EventScript_Status_11:
# 51 "data/maps/IndustrialPark_Unit3/scripts.pory"
	goto_if_set FLAG_MARLIN_POWER_SHUTTER, IndustrialPark_Unit3_EventScript_Status_3
	goto IndustrialPark_Unit3_EventScript_Status_10

IndustrialPark_Unit3_EventScript_Status_14:
# 49 "data/maps/IndustrialPark_Unit3/scripts.pory"
	goto_if_set FLAG_MARLIN_POWER_SHUTTER, IndustrialPark_Unit3_EventScript_Status_2
	goto IndustrialPark_Unit3_EventScript_Status_12

IndustrialPark_Unit3_EventScript_Status_17:
# 47 "data/maps/IndustrialPark_Unit3/scripts.pory"
	goto_if_set FLAG_MARLIN_POWER_LIFT, IndustrialPark_Unit3_EventScript_Status_1
	goto IndustrialPark_Unit3_EventScript_Status_15


IndustrialPark_Unit3_EventScript_TooMuch::
# 65 "data/maps/IndustrialPark_Unit3/scripts.pory"
	playse SE_FAILURE
# 66 "data/maps/IndustrialPark_Unit3/scripts.pory"
	msgbox IndustrialPark_Unit3_EventScript_TooMuch_Text_0, MSGBOX_DEFAULT
	return


IndustrialPark_Unit3_EventScript_Panel::
# 70 "data/maps/IndustrialPark_Unit3/scripts.pory"
	lockall
# 71 "data/maps/IndustrialPark_Unit3/scripts.pory"
	msgbox IndustrialPark_Unit3_EventScript_Panel_Text_0, MSGBOX_DEFAULT
# 72 "data/maps/IndustrialPark_Unit3/scripts.pory"
	call IndustrialPark_Unit3_EventScript_Status
# 73 "data/maps/IndustrialPark_Unit3/scripts.pory"
	msgbox IndustrialPark_Unit3_EventScript_Panel_Text_1, MSGBOX_DEFAULT
# 74 "data/maps/IndustrialPark_Unit3/scripts.pory"
	dynmultichoice 0, 0, FALSE, 4, 0, DYN_MULTICHOICE_CB_NONE, IndustrialPark_Unit3_EventScript_Panel_Text_2, IndustrialPark_Unit3_EventScript_Panel_Text_3, IndustrialPark_Unit3_EventScript_Panel_Text_4, IndustrialPark_Unit3_EventScript_Panel_Text_5
# 75 "data/maps/IndustrialPark_Unit3/scripts.pory"
	closemessage
# 76 "data/maps/IndustrialPark_Unit3/scripts.pory"
	call IndustrialPark_Unit3_EventScript_Count
# 77 "data/maps/IndustrialPark_Unit3/scripts.pory"
	switch VAR_RESULT
# 78 "data/maps/IndustrialPark_Unit3/scripts.pory"
	case 0, IndustrialPark_Unit3_EventScript_Panel_3
# 97 "data/maps/IndustrialPark_Unit3/scripts.pory"
	case 1, IndustrialPark_Unit3_EventScript_Panel_4
# 109 "data/maps/IndustrialPark_Unit3/scripts.pory"
	case 2, IndustrialPark_Unit3_EventScript_Panel_5
IndustrialPark_Unit3_EventScript_Panel_1:
# 122 "data/maps/IndustrialPark_Unit3/scripts.pory"
	releaseall
	return

IndustrialPark_Unit3_EventScript_Panel_3:
# 79 "data/maps/IndustrialPark_Unit3/scripts.pory"
	goto_if_set FLAG_MARLIN_POWER_LIGHTS, IndustrialPark_Unit3_EventScript_Panel_6
# 88 "data/maps/IndustrialPark_Unit3/scripts.pory"
	compare VAR_0x8006, 2
	goto_if_ge IndustrialPark_Unit3_EventScript_Panel_7
# 91 "data/maps/IndustrialPark_Unit3/scripts.pory"
	setflag FLAG_MARLIN_POWER_LIGHTS
# 92 "data/maps/IndustrialPark_Unit3/scripts.pory"
	playse SE_SWITCH
# 93 "data/maps/IndustrialPark_Unit3/scripts.pory"
	animateflash 0
# 94 "data/maps/IndustrialPark_Unit3/scripts.pory"
	setflashlevel 0
# 95 "data/maps/IndustrialPark_Unit3/scripts.pory"
	msgbox IndustrialPark_Unit3_EventScript_Panel_Text_7, MSGBOX_DEFAULT
	goto IndustrialPark_Unit3_EventScript_Panel_1

IndustrialPark_Unit3_EventScript_Panel_4:
# 98 "data/maps/IndustrialPark_Unit3/scripts.pory"
	goto_if_set FLAG_MARLIN_POWER_LIFT, IndustrialPark_Unit3_EventScript_Panel_11
# 102 "data/maps/IndustrialPark_Unit3/scripts.pory"
	compare VAR_0x8006, 2
	goto_if_ge IndustrialPark_Unit3_EventScript_Panel_12
# 105 "data/maps/IndustrialPark_Unit3/scripts.pory"
	setflag FLAG_MARLIN_POWER_LIFT
# 106 "data/maps/IndustrialPark_Unit3/scripts.pory"
	playse SE_SWITCH
# 107 "data/maps/IndustrialPark_Unit3/scripts.pory"
	msgbox IndustrialPark_Unit3_EventScript_Panel_Text_9, MSGBOX_DEFAULT
	goto IndustrialPark_Unit3_EventScript_Panel_1

IndustrialPark_Unit3_EventScript_Panel_5:
# 110 "data/maps/IndustrialPark_Unit3/scripts.pory"
	goto_if_set FLAG_MARLIN_POWER_SHUTTER, IndustrialPark_Unit3_EventScript_Panel_16
# 114 "data/maps/IndustrialPark_Unit3/scripts.pory"
	compare VAR_0x8006, 2
	goto_if_ge IndustrialPark_Unit3_EventScript_Panel_17
# 117 "data/maps/IndustrialPark_Unit3/scripts.pory"
	setflag FLAG_MARLIN_POWER_SHUTTER
# 118 "data/maps/IndustrialPark_Unit3/scripts.pory"
	playse SE_SWITCH
# 119 "data/maps/IndustrialPark_Unit3/scripts.pory"
	msgbox IndustrialPark_Unit3_EventScript_Panel_Text_11, MSGBOX_DEFAULT
	goto IndustrialPark_Unit3_EventScript_Panel_1

IndustrialPark_Unit3_EventScript_Panel_6:
# 80 "data/maps/IndustrialPark_Unit3/scripts.pory"
	clearflag FLAG_MARLIN_POWER_LIGHTS
# 81 "data/maps/IndustrialPark_Unit3/scripts.pory"
	playse SE_SWITCH
# 82 "data/maps/IndustrialPark_Unit3/scripts.pory"
	msgbox IndustrialPark_Unit3_EventScript_Panel_Text_6, MSGBOX_DEFAULT
# 83 "data/maps/IndustrialPark_Unit3/scripts.pory"
	closemessage
# 86 "data/maps/IndustrialPark_Unit3/scripts.pory"
	getplayerxy VAR_0x8007, VAR_0x8008
# 87 "data/maps/IndustrialPark_Unit3/scripts.pory"
	warpsilent MAP_INDUSTRIAL_PARK_UNIT3, VAR_0x8007, VAR_0x8008
	goto IndustrialPark_Unit3_EventScript_Panel_1

IndustrialPark_Unit3_EventScript_Panel_7:
# 89 "data/maps/IndustrialPark_Unit3/scripts.pory"
	call IndustrialPark_Unit3_EventScript_TooMuch
	goto IndustrialPark_Unit3_EventScript_Panel_1

IndustrialPark_Unit3_EventScript_Panel_11:
# 99 "data/maps/IndustrialPark_Unit3/scripts.pory"
	clearflag FLAG_MARLIN_POWER_LIFT
# 100 "data/maps/IndustrialPark_Unit3/scripts.pory"
	playse SE_SWITCH
# 101 "data/maps/IndustrialPark_Unit3/scripts.pory"
	msgbox IndustrialPark_Unit3_EventScript_Panel_Text_8, MSGBOX_DEFAULT
	goto IndustrialPark_Unit3_EventScript_Panel_1

IndustrialPark_Unit3_EventScript_Panel_12:
# 103 "data/maps/IndustrialPark_Unit3/scripts.pory"
	call IndustrialPark_Unit3_EventScript_TooMuch
	goto IndustrialPark_Unit3_EventScript_Panel_1

IndustrialPark_Unit3_EventScript_Panel_16:
# 111 "data/maps/IndustrialPark_Unit3/scripts.pory"
	clearflag FLAG_MARLIN_POWER_SHUTTER
# 112 "data/maps/IndustrialPark_Unit3/scripts.pory"
	playse SE_SWITCH
# 113 "data/maps/IndustrialPark_Unit3/scripts.pory"
	msgbox IndustrialPark_Unit3_EventScript_Panel_Text_10, MSGBOX_DEFAULT
	goto IndustrialPark_Unit3_EventScript_Panel_1

IndustrialPark_Unit3_EventScript_Panel_17:
# 115 "data/maps/IndustrialPark_Unit3/scripts.pory"
	call IndustrialPark_Unit3_EventScript_TooMuch
	goto IndustrialPark_Unit3_EventScript_Panel_1


IndustrialPark_Unit3_EventScript_LiftUp::
# 126 "data/maps/IndustrialPark_Unit3/scripts.pory"
	lockall
# 127 "data/maps/IndustrialPark_Unit3/scripts.pory"
	goto_if_set FLAG_MARLIN_POWER_LIFT, IndustrialPark_Unit3_EventScript_LiftUp_2
# 136 "data/maps/IndustrialPark_Unit3/scripts.pory"
	msgbox IndustrialPark_Unit3_EventScript_LiftUp_Text_1, MSGBOX_DEFAULT
IndustrialPark_Unit3_EventScript_LiftUp_1:
# 138 "data/maps/IndustrialPark_Unit3/scripts.pory"
	releaseall
	return

IndustrialPark_Unit3_EventScript_LiftUp_2:
# 128 "data/maps/IndustrialPark_Unit3/scripts.pory"
	msgbox IndustrialPark_Unit3_EventScript_LiftUp_Text_0, MSGBOX_YESNO
# 129 "data/maps/IndustrialPark_Unit3/scripts.pory"
	closemessage
# 130 "data/maps/IndustrialPark_Unit3/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq IndustrialPark_Unit3_EventScript_LiftUp_5
	goto IndustrialPark_Unit3_EventScript_LiftUp_1

IndustrialPark_Unit3_EventScript_LiftUp_5:
# 131 "data/maps/IndustrialPark_Unit3/scripts.pory"
	playse SE_ELEVATOR
# 132 "data/maps/IndustrialPark_Unit3/scripts.pory"
	waitse
# 133 "data/maps/IndustrialPark_Unit3/scripts.pory"
	warpsilent MAP_INDUSTRIAL_PARK_UNIT3, 12, 3
	goto IndustrialPark_Unit3_EventScript_LiftUp_1


IndustrialPark_Unit3_EventScript_LiftDown::
# 142 "data/maps/IndustrialPark_Unit3/scripts.pory"
	lockall
# 143 "data/maps/IndustrialPark_Unit3/scripts.pory"
	goto_if_set FLAG_MARLIN_POWER_LIFT, IndustrialPark_Unit3_EventScript_LiftDown_2
# 152 "data/maps/IndustrialPark_Unit3/scripts.pory"
	msgbox IndustrialPark_Unit3_EventScript_LiftDown_Text_1, MSGBOX_DEFAULT
IndustrialPark_Unit3_EventScript_LiftDown_1:
# 154 "data/maps/IndustrialPark_Unit3/scripts.pory"
	releaseall
	return

IndustrialPark_Unit3_EventScript_LiftDown_2:
# 144 "data/maps/IndustrialPark_Unit3/scripts.pory"
	msgbox IndustrialPark_Unit3_EventScript_LiftDown_Text_0, MSGBOX_YESNO
# 145 "data/maps/IndustrialPark_Unit3/scripts.pory"
	closemessage
# 146 "data/maps/IndustrialPark_Unit3/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq IndustrialPark_Unit3_EventScript_LiftDown_5
	goto IndustrialPark_Unit3_EventScript_LiftDown_1

IndustrialPark_Unit3_EventScript_LiftDown_5:
# 147 "data/maps/IndustrialPark_Unit3/scripts.pory"
	playse SE_ELEVATOR
# 148 "data/maps/IndustrialPark_Unit3/scripts.pory"
	waitse
# 149 "data/maps/IndustrialPark_Unit3/scripts.pory"
	warpsilent MAP_INDUSTRIAL_PARK_UNIT3, 10, 2
	goto IndustrialPark_Unit3_EventScript_LiftDown_1


IndustrialPark_Unit3_EventScript_LadderTop::
# 158 "data/maps/IndustrialPark_Unit3/scripts.pory"
	lockall
# 159 "data/maps/IndustrialPark_Unit3/scripts.pory"
	msgbox IndustrialPark_Unit3_EventScript_LadderTop_Text_0, MSGBOX_YESNO
# 160 "data/maps/IndustrialPark_Unit3/scripts.pory"
	closemessage
# 161 "data/maps/IndustrialPark_Unit3/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq IndustrialPark_Unit3_EventScript_LadderTop_2
IndustrialPark_Unit3_EventScript_LadderTop_1:
# 164 "data/maps/IndustrialPark_Unit3/scripts.pory"
	releaseall
	return

IndustrialPark_Unit3_EventScript_LadderTop_2:
# 162 "data/maps/IndustrialPark_Unit3/scripts.pory"
	warpsilent MAP_INDUSTRIAL_PARK_UNIT3, 24, 10
	goto IndustrialPark_Unit3_EventScript_LadderTop_1


IndustrialPark_Unit3_EventScript_LadderFoot::
# 168 "data/maps/IndustrialPark_Unit3/scripts.pory"
	msgbox IndustrialPark_Unit3_EventScript_LadderFoot_Text_0, MSGBOX_SIGN
	return


IndustrialPark_Unit3_EventScript_Whiteboard::
# 172 "data/maps/IndustrialPark_Unit3/scripts.pory"
	lockall
# 173 "data/maps/IndustrialPark_Unit3/scripts.pory"
	goto_if_set FLAG_MARLIN_POWER_LIGHTS, IndustrialPark_Unit3_EventScript_Whiteboard_2
# 177 "data/maps/IndustrialPark_Unit3/scripts.pory"
	msgbox IndustrialPark_Unit3_EventScript_Whiteboard_Text_1, MSGBOX_DEFAULT
IndustrialPark_Unit3_EventScript_Whiteboard_1:
# 179 "data/maps/IndustrialPark_Unit3/scripts.pory"
	releaseall
	return

IndustrialPark_Unit3_EventScript_Whiteboard_2:
# 174 "data/maps/IndustrialPark_Unit3/scripts.pory"
	msgbox IndustrialPark_Unit3_EventScript_Whiteboard_Text_0, MSGBOX_DEFAULT
# 175 "data/maps/IndustrialPark_Unit3/scripts.pory"
	setflag FLAG_MARLIN_CODE_3
	goto IndustrialPark_Unit3_EventScript_Whiteboard_1


IndustrialPark_Unit3_EventScript_Keypad::
# 183 "data/maps/IndustrialPark_Unit3/scripts.pory"
	lockall
# 184 "data/maps/IndustrialPark_Unit3/scripts.pory"
	goto_if_set FLAG_MARLIN_UNIT1_DOOR, IndustrialPark_Unit3_EventScript_Keypad_2
# 186 "data/maps/IndustrialPark_Unit3/scripts.pory"
	goto_if_unset FLAG_MARLIN_POWER_SHUTTER, IndustrialPark_Unit3_EventScript_Keypad_3
# 188 "data/maps/IndustrialPark_Unit3/scripts.pory"
	goto_if_set FLAG_MARLIN_CODE_3, IndustrialPark_Unit3_EventScript_Keypad_4
# 198 "data/maps/IndustrialPark_Unit3/scripts.pory"
	msgbox IndustrialPark_Unit3_EventScript_Keypad_Text_4, MSGBOX_DEFAULT
IndustrialPark_Unit3_EventScript_Keypad_1:
# 200 "data/maps/IndustrialPark_Unit3/scripts.pory"
	releaseall
	return

IndustrialPark_Unit3_EventScript_Keypad_2:
# 185 "data/maps/IndustrialPark_Unit3/scripts.pory"
	msgbox IndustrialPark_Unit3_EventScript_Keypad_Text_0, MSGBOX_DEFAULT
	goto IndustrialPark_Unit3_EventScript_Keypad_1

IndustrialPark_Unit3_EventScript_Keypad_3:
# 187 "data/maps/IndustrialPark_Unit3/scripts.pory"
	msgbox IndustrialPark_Unit3_EventScript_Keypad_Text_1, MSGBOX_DEFAULT
	goto IndustrialPark_Unit3_EventScript_Keypad_1

IndustrialPark_Unit3_EventScript_Keypad_4:
# 189 "data/maps/IndustrialPark_Unit3/scripts.pory"
	msgbox IndustrialPark_Unit3_EventScript_Keypad_Text_2, MSGBOX_DEFAULT
# 190 "data/maps/IndustrialPark_Unit3/scripts.pory"
	playse SE_PIN
# 191 "data/maps/IndustrialPark_Unit3/scripts.pory"
	waitse
# 192 "data/maps/IndustrialPark_Unit3/scripts.pory"
	setflag FLAG_MARLIN_UNIT1_DOOR
# 193 "data/maps/IndustrialPark_Unit3/scripts.pory"
	call IndustrialPark_Unit3_EventScript_OpenShutter
# 194 "data/maps/IndustrialPark_Unit3/scripts.pory"
	special DrawWholeMapView
# 195 "data/maps/IndustrialPark_Unit3/scripts.pory"
	playse SE_DOOR
# 196 "data/maps/IndustrialPark_Unit3/scripts.pory"
	msgbox IndustrialPark_Unit3_EventScript_Keypad_Text_3, MSGBOX_DEFAULT
	goto IndustrialPark_Unit3_EventScript_Keypad_1


IndustrialPark_Unit3_EventScript_GruntDark::
# 204 "data/maps/IndustrialPark_Unit3/scripts.pory"
	trainerbattle_single TRAINER_GRUNT_MARLIN_5, IndustrialPark_Unit3_EventScript_GruntDark_Text_0, IndustrialPark_Unit3_EventScript_GruntDark_Text_1
# 205 "data/maps/IndustrialPark_Unit3/scripts.pory"
	msgbox IndustrialPark_Unit3_EventScript_GruntDark_Text_2, MSGBOX_AUTOCLOSE
	return


IndustrialPark_Unit3_EventScript_GruntMezz::
# 209 "data/maps/IndustrialPark_Unit3/scripts.pory"
	trainerbattle_single TRAINER_GRUNT_MARLIN_6, IndustrialPark_Unit3_EventScript_GruntMezz_Text_0, IndustrialPark_Unit3_EventScript_GruntMezz_Text_1
# 210 "data/maps/IndustrialPark_Unit3/scripts.pory"
	msgbox IndustrialPark_Unit3_EventScript_GruntMezz_Text_2, MSGBOX_AUTOCLOSE
	return


IndustrialPark_Unit3_EventScript_Status_Text_0:
# 48 "data/maps/IndustrialPark_Unit3/scripts.pory"
	.string "Power is going to the lights and the\n"
	.string "goods lift.$"

IndustrialPark_Unit3_EventScript_Status_Text_1:
# 50 "data/maps/IndustrialPark_Unit3/scripts.pory"
	.string "Power is going to the lights and the\n"
	.string "shutter.$"

IndustrialPark_Unit3_EventScript_Status_Text_2:
# 52 "data/maps/IndustrialPark_Unit3/scripts.pory"
	.string "Power is going to the goods lift and the\n"
	.string "shutter.$"

IndustrialPark_Unit3_EventScript_Status_Text_3:
# 54 "data/maps/IndustrialPark_Unit3/scripts.pory"
	.string "Power is going to the lights.$"

IndustrialPark_Unit3_EventScript_Status_Text_4:
# 56 "data/maps/IndustrialPark_Unit3/scripts.pory"
	.string "Power is going to the goods lift.$"

IndustrialPark_Unit3_EventScript_Status_Text_5:
# 58 "data/maps/IndustrialPark_Unit3/scripts.pory"
	.string "Power is going to the shutter.$"

IndustrialPark_Unit3_EventScript_Status_Text_6:
# 60 "data/maps/IndustrialPark_Unit3/scripts.pory"
	.string "Nothing has any power.$"

IndustrialPark_Unit3_EventScript_TooMuch_Text_0:
# 66 "data/maps/IndustrialPark_Unit3/scripts.pory"
	.string "The generator coughs. It can't run a\n"
	.string "third thing.$"

IndustrialPark_Unit3_EventScript_Panel_Text_0:
# 71 "data/maps/IndustrialPark_Unit3/scripts.pory"
	.string "It's the generator's panel. The\n"
	.string "generator can run two things at once.$"

IndustrialPark_Unit3_EventScript_Panel_Text_1:
# 73 "data/maps/IndustrialPark_Unit3/scripts.pory"
	.string "Which switch will you flip?$"

IndustrialPark_Unit3_EventScript_Panel_Text_2:
# 74 "data/maps/IndustrialPark_Unit3/scripts.pory"
	.string "Lights$"

IndustrialPark_Unit3_EventScript_Panel_Text_3:
# 74 "data/maps/IndustrialPark_Unit3/scripts.pory"
	.string "Goods lift$"

IndustrialPark_Unit3_EventScript_Panel_Text_4:
# 74 "data/maps/IndustrialPark_Unit3/scripts.pory"
	.string "Shutter$"

IndustrialPark_Unit3_EventScript_Panel_Text_5:
# 74 "data/maps/IndustrialPark_Unit3/scripts.pory"
	.string "Leave it$"

IndustrialPark_Unit3_EventScript_Panel_Text_6:
# 82 "data/maps/IndustrialPark_Unit3/scripts.pory"
	.string "The lights go out.$"

IndustrialPark_Unit3_EventScript_Panel_Text_7:
# 95 "data/maps/IndustrialPark_Unit3/scripts.pory"
	.string "The lights flicker on.$"

IndustrialPark_Unit3_EventScript_Panel_Text_8:
# 101 "data/maps/IndustrialPark_Unit3/scripts.pory"
	.string "The goods lift's motor winds down.$"

IndustrialPark_Unit3_EventScript_Panel_Text_9:
# 107 "data/maps/IndustrialPark_Unit3/scripts.pory"
	.string "The goods lift's motor starts humming.$"

IndustrialPark_Unit3_EventScript_Panel_Text_10:
# 113 "data/maps/IndustrialPark_Unit3/scripts.pory"
	.string "The keypad by the shutter goes dark.$"

IndustrialPark_Unit3_EventScript_Panel_Text_11:
# 119 "data/maps/IndustrialPark_Unit3/scripts.pory"
	.string "The keypad by the shutter lights up.$"

IndustrialPark_Unit3_EventScript_LiftUp_Text_0:
# 128 "data/maps/IndustrialPark_Unit3/scripts.pory"
	.string "It's the goods lift. Ride it up to the\n"
	.string "mezzanine?$"

IndustrialPark_Unit3_EventScript_LiftUp_Text_1:
# 136 "data/maps/IndustrialPark_Unit3/scripts.pory"
	.string "It's the goods lift. Its button does\n"
	.string "nothing: it has no power.$"

IndustrialPark_Unit3_EventScript_LiftDown_Text_0:
# 144 "data/maps/IndustrialPark_Unit3/scripts.pory"
	.string "It's the goods lift. Ride it down?$"

IndustrialPark_Unit3_EventScript_LiftDown_Text_1:
# 152 "data/maps/IndustrialPark_Unit3/scripts.pory"
	.string "The goods lift has no power. There's a\n"
	.string "ladder at the far end.$"

IndustrialPark_Unit3_EventScript_LadderTop_Text_0:
# 159 "data/maps/IndustrialPark_Unit3/scripts.pory"
	.string "A ladder goes down to the floor. Climb\n"
	.string "down?$"

IndustrialPark_Unit3_EventScript_LadderFoot_Text_0:
# 168 "data/maps/IndustrialPark_Unit3/scripts.pory"
	.string "The ladder stops high above your head.\n"
	.string "You can't reach its bottom rung.$"

IndustrialPark_Unit3_EventScript_Whiteboard_Text_0:
# 174 "data/maps/IndustrialPark_Unit3/scripts.pory"
	.string "It's a whiteboard of shifts and\n"
	.string "deliveries. Across the top, beside an\l"
	.string "arrow to Unit 1, someone has written\l"
	.string "2741.$"

IndustrialPark_Unit3_EventScript_Whiteboard_Text_1:
# 177 "data/maps/IndustrialPark_Unit3/scripts.pory"
	.string "Something is written on the whiteboard,\n"
	.string "but it's too dark to read.$"

IndustrialPark_Unit3_EventScript_Keypad_Text_0:
# 185 "data/maps/IndustrialPark_Unit3/scripts.pory"
	.string "The shutter to the next unit is open.$"

IndustrialPark_Unit3_EventScript_Keypad_Text_1:
# 187 "data/maps/IndustrialPark_Unit3/scripts.pory"
	.string "The shutter's keypad is dark. It has no\n"
	.string "power.$"

IndustrialPark_Unit3_EventScript_Keypad_Text_2:
# 189 "data/maps/IndustrialPark_Unit3/scripts.pory"
	.string "You key in the code from the\n"
	.string "whiteboard.$"

IndustrialPark_Unit3_EventScript_Keypad_Text_3:
# 196 "data/maps/IndustrialPark_Unit3/scripts.pory"
	.string "The shutter to Unit 1 rolls up.$"

IndustrialPark_Unit3_EventScript_Keypad_Text_4:
# 198 "data/maps/IndustrialPark_Unit3/scripts.pory"
	.string "The shutter is locked. The keypad\n"
	.string "beside it wants a four-digit code.$"

IndustrialPark_Unit3_EventScript_GruntDark_Text_0:
# 204 "data/maps/IndustrialPark_Unit3/scripts.pory"
	.string "Who's there? I can't see a thing in here!$"

IndustrialPark_Unit3_EventScript_GruntDark_Text_1:
# 204 "data/maps/IndustrialPark_Unit3/scripts.pory"
	.string "Ow! I walked straight into a crate.$"

IndustrialPark_Unit3_EventScript_GruntDark_Text_2:
# 205 "data/maps/IndustrialPark_Unit3/scripts.pory"
	.string "The generator won't run it all. Ask\n"
	.string "yourself what you need right now.$"

IndustrialPark_Unit3_EventScript_GruntMezz_Text_0:
# 209 "data/maps/IndustrialPark_Unit3/scripts.pory"
	.string "Nobody comes up here! How did you get\n"
	.string "up?$"

IndustrialPark_Unit3_EventScript_GruntMezz_Text_1:
# 209 "data/maps/IndustrialPark_Unit3/scripts.pory"
	.string "I should have pulled the ladder up\n"
	.string "after me.$"

IndustrialPark_Unit3_EventScript_GruntMezz_Text_2:
# 210 "data/maps/IndustrialPark_Unit3/scripts.pory"
	.string "The boss writes the codes up on that\n"
	.string "whiteboard. He never wipes them off.$"
