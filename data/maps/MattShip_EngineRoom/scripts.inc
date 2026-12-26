MattShip_EngineRoom_MapScripts::
# 8 "data/maps/MattShip_EngineRoom/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, MattShip_EngineRoom_MapScripts_MAP_SCRIPT_ON_LOAD
	.byte 0

MattShip_EngineRoom_MapScripts_MAP_SCRIPT_ON_LOAD:
# 9 "data/maps/MattShip_EngineRoom/scripts.pory"
	goto_if_set FLAG_MATT_SHIP_POWER_SHUTTER, MattShip_EngineRoom_MapScripts_MAP_SCRIPT_ON_LOAD_1
	return

MattShip_EngineRoom_MapScripts_MAP_SCRIPT_ON_LOAD_1:
# 10 "data/maps/MattShip_EngineRoom/scripts.pory"
	call MattShip_EngineRoom_EventScript_ShutterSquare
# 11 "data/maps/MattShip_EngineRoom/scripts.pory"
	callnative MarlinCo_OpenSquare
	return


MattShip_EngineRoom_EventScript_ShutterSquare:
# 17 "data/maps/MattShip_EngineRoom/scripts.pory"
	setvar VAR_0x8004, 0
# 18 "data/maps/MattShip_EngineRoom/scripts.pory"
	setvar VAR_0x8005, 9
	return


MattShip_EngineRoom_EventScript_Generator:
# 22 "data/maps/MattShip_EngineRoom/scripts.pory"
	lockall
# 23 "data/maps/MattShip_EngineRoom/scripts.pory"
	callnative MarlinCo_FlagGet
# 24 "data/maps/MattShip_EngineRoom/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq MattShip_EngineRoom_EventScript_Generator_2
# 43 "data/maps/MattShip_EngineRoom/scripts.pory"
	callnative MattShip_PumpEnd
# 44 "data/maps/MattShip_EngineRoom/scripts.pory"
	compare VAR_RESULT, PUMP_TO_INLET
	goto_if_ne MattShip_EngineRoom_EventScript_Generator_5
# 49 "data/maps/MattShip_EngineRoom/scripts.pory"
	msgbox MattShip_EngineRoom_EventScript_Generator_Text_4, MSGBOX_YESNO
# 50 "data/maps/MattShip_EngineRoom/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq MattShip_EngineRoom_EventScript_Generator_11
# 54 "data/maps/MattShip_EngineRoom/scripts.pory"
	callnative MarlinCo_FlagToggle
# 55 "data/maps/MattShip_EngineRoom/scripts.pory"
	playse SE_M_EXPLOSION
# 56 "data/maps/MattShip_EngineRoom/scripts.pory"
	delay 20
# 57 "data/maps/MattShip_EngineRoom/scripts.pory"
	playse SE_PIN
# 58 "data/maps/MattShip_EngineRoom/scripts.pory"
	msgbox MattShip_EngineRoom_EventScript_Generator_Text_5, MSGBOX_DEFAULT
# 59 "data/maps/MattShip_EngineRoom/scripts.pory"
	releaseall
	return

MattShip_EngineRoom_EventScript_Generator_2:
# 25 "data/maps/MattShip_EngineRoom/scripts.pory"
	msgbox MattShip_EngineRoom_EventScript_Generator_Text_0, MSGBOX_YESNO
# 26 "data/maps/MattShip_EngineRoom/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq MattShip_EngineRoom_EventScript_Generator_8
# 30 "data/maps/MattShip_EngineRoom/scripts.pory"
	callnative MattShip_GeneratorCanStop
# 31 "data/maps/MattShip_EngineRoom/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq MattShip_EngineRoom_EventScript_Generator_14
# 37 "data/maps/MattShip_EngineRoom/scripts.pory"
	callnative MarlinCo_FlagToggle
# 38 "data/maps/MattShip_EngineRoom/scripts.pory"
	playse SE_M_MINIMIZE
# 39 "data/maps/MattShip_EngineRoom/scripts.pory"
	msgbox MattShip_EngineRoom_EventScript_Generator_Text_2, MSGBOX_DEFAULT
# 40 "data/maps/MattShip_EngineRoom/scripts.pory"
	releaseall
	end

MattShip_EngineRoom_EventScript_Generator_5:
# 45 "data/maps/MattShip_EngineRoom/scripts.pory"
	msgbox MattShip_EngineRoom_EventScript_Generator_Text_3, MSGBOX_DEFAULT
# 46 "data/maps/MattShip_EngineRoom/scripts.pory"
	releaseall
	end

MattShip_EngineRoom_EventScript_Generator_8:
# 27 "data/maps/MattShip_EngineRoom/scripts.pory"
	releaseall
	end

MattShip_EngineRoom_EventScript_Generator_11:
# 51 "data/maps/MattShip_EngineRoom/scripts.pory"
	releaseall
	end

MattShip_EngineRoom_EventScript_Generator_14:
# 32 "data/maps/MattShip_EngineRoom/scripts.pory"
	playse SE_FAILURE
# 33 "data/maps/MattShip_EngineRoom/scripts.pory"
	msgbox MattShip_EngineRoom_EventScript_Generator_Text_1, MSGBOX_DEFAULT
# 34 "data/maps/MattShip_EngineRoom/scripts.pory"
	releaseall
	end


MattShip_EngineRoom_EventScript_Generator1::
# 63 "data/maps/MattShip_EngineRoom/scripts.pory"
	setvar VAR_0x8007, FLAG_MATT_SHIP_GEN_1
# 64 "data/maps/MattShip_EngineRoom/scripts.pory"
	goto MattShip_EngineRoom_EventScript_Generator
	return


MattShip_EngineRoom_EventScript_Generator2::
# 68 "data/maps/MattShip_EngineRoom/scripts.pory"
	setvar VAR_0x8007, FLAG_MATT_SHIP_GEN_2
# 69 "data/maps/MattShip_EngineRoom/scripts.pory"
	goto MattShip_EngineRoom_EventScript_Generator
	return


MattShip_EngineRoom_EventScript_Generator3::
# 73 "data/maps/MattShip_EngineRoom/scripts.pory"
	setvar VAR_0x8007, FLAG_MATT_SHIP_GEN_3
# 74 "data/maps/MattShip_EngineRoom/scripts.pory"
	goto MattShip_EngineRoom_EventScript_Generator
	return


MattShip_EngineRoom_EventScript_Status:
# 78 "data/maps/MattShip_EngineRoom/scripts.pory"
	callnative MattShip_Power
# 79 "data/maps/MattShip_EngineRoom/scripts.pory"
	buffernumberstring STR_VAR_1, VAR_RESULT
# 80 "data/maps/MattShip_EngineRoom/scripts.pory"
	buffernumberstring STR_VAR_2, VAR_0x8006
# 81 "data/maps/MattShip_EngineRoom/scripts.pory"
	msgbox MattShip_EngineRoom_EventScript_Status_Text_0, MSGBOX_DEFAULT
	return


MattShip_EngineRoom_EventScript_Switchboard::
# 85 "data/maps/MattShip_EngineRoom/scripts.pory"
	lockall
# 86 "data/maps/MattShip_EngineRoom/scripts.pory"
	msgbox MattShip_EngineRoom_EventScript_Switchboard_Text_0, MSGBOX_DEFAULT
# 87 "data/maps/MattShip_EngineRoom/scripts.pory"
	call MattShip_EngineRoom_EventScript_Status
# 88 "data/maps/MattShip_EngineRoom/scripts.pory"
	msgbox MattShip_EngineRoom_EventScript_Switchboard_Text_1, MSGBOX_DEFAULT
# 89 "data/maps/MattShip_EngineRoom/scripts.pory"
	dynmultichoice 0, 0, FALSE, 5, 0, DYN_MULTICHOICE_CB_NONE, MattShip_EngineRoom_EventScript_Switchboard_Text_2, MattShip_EngineRoom_EventScript_Switchboard_Text_3, MattShip_EngineRoom_EventScript_Switchboard_Text_4, MattShip_EngineRoom_EventScript_Switchboard_Text_5, MattShip_EngineRoom_EventScript_Switchboard_Text_6
# 90 "data/maps/MattShip_EngineRoom/scripts.pory"
	closemessage
# 91 "data/maps/MattShip_EngineRoom/scripts.pory"
	compare VAR_RESULT, MATT_SHIP_BREAKER_LIGHTS
	goto_if_gt MattShip_EngineRoom_EventScript_Switchboard_2
# 95 "data/maps/MattShip_EngineRoom/scripts.pory"
	copyvar VAR_0x8004, VAR_RESULT
# 96 "data/maps/MattShip_EngineRoom/scripts.pory"
	switch VAR_0x8004
# 97 "data/maps/MattShip_EngineRoom/scripts.pory"
	case MATT_SHIP_BREAKER_SHUTTER, MattShip_EngineRoom_EventScript_Switchboard_6
# 98 "data/maps/MattShip_EngineRoom/scripts.pory"
	case MATT_SHIP_BREAKER_DOOR, MattShip_EngineRoom_EventScript_Switchboard_7
# 99 "data/maps/MattShip_EngineRoom/scripts.pory"
	case MATT_SHIP_BREAKER_GATE, MattShip_EngineRoom_EventScript_Switchboard_8
# 100 "data/maps/MattShip_EngineRoom/scripts.pory"
	setvar VAR_0x8007, FLAG_MATT_SHIP_POWER_LIGHTS
MattShip_EngineRoom_EventScript_Switchboard_4:
# 102 "data/maps/MattShip_EngineRoom/scripts.pory"
	callnative MarlinCo_FlagGet
# 103 "data/maps/MattShip_EngineRoom/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq MattShip_EngineRoom_EventScript_Switchboard_11
# 113 "data/maps/MattShip_EngineRoom/scripts.pory"
	callnative MattShip_BreakerFits
# 114 "data/maps/MattShip_EngineRoom/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq MattShip_EngineRoom_EventScript_Switchboard_18
# 120 "data/maps/MattShip_EngineRoom/scripts.pory"
	callnative MarlinCo_FlagToggle
# 121 "data/maps/MattShip_EngineRoom/scripts.pory"
	playse SE_SWITCH
# 122 "data/maps/MattShip_EngineRoom/scripts.pory"
	compare VAR_0x8004, MATT_SHIP_BREAKER_SHUTTER
	goto_if_eq MattShip_EngineRoom_EventScript_Switchboard_21
MattShip_EngineRoom_EventScript_Switchboard_20:
# 127 "data/maps/MattShip_EngineRoom/scripts.pory"
	msgbox MattShip_EngineRoom_EventScript_Switchboard_Text_9, MSGBOX_DEFAULT
MattShip_EngineRoom_EventScript_Switchboard_10:
# 129 "data/maps/MattShip_EngineRoom/scripts.pory"
	call MattShip_EngineRoom_EventScript_Status
# 130 "data/maps/MattShip_EngineRoom/scripts.pory"
	releaseall
	return

MattShip_EngineRoom_EventScript_Switchboard_2:
# 92 "data/maps/MattShip_EngineRoom/scripts.pory"
	releaseall
	end

MattShip_EngineRoom_EventScript_Switchboard_6:
# 97 "data/maps/MattShip_EngineRoom/scripts.pory"
	setvar VAR_0x8007, FLAG_MATT_SHIP_POWER_SHUTTER
	goto MattShip_EngineRoom_EventScript_Switchboard_4

MattShip_EngineRoom_EventScript_Switchboard_7:
# 98 "data/maps/MattShip_EngineRoom/scripts.pory"
	setvar VAR_0x8007, FLAG_MATT_SHIP_POWER_DOOR
	goto MattShip_EngineRoom_EventScript_Switchboard_4

MattShip_EngineRoom_EventScript_Switchboard_8:
# 99 "data/maps/MattShip_EngineRoom/scripts.pory"
	setvar VAR_0x8007, FLAG_MATT_SHIP_POWER_GATE
	goto MattShip_EngineRoom_EventScript_Switchboard_4

MattShip_EngineRoom_EventScript_Switchboard_11:
# 104 "data/maps/MattShip_EngineRoom/scripts.pory"
	callnative MarlinCo_FlagToggle
# 105 "data/maps/MattShip_EngineRoom/scripts.pory"
	playse SE_SWITCH
# 106 "data/maps/MattShip_EngineRoom/scripts.pory"
	compare VAR_0x8004, MATT_SHIP_BREAKER_SHUTTER
	goto_if_eq MattShip_EngineRoom_EventScript_Switchboard_15
MattShip_EngineRoom_EventScript_Switchboard_14:
# 111 "data/maps/MattShip_EngineRoom/scripts.pory"
	msgbox MattShip_EngineRoom_EventScript_Switchboard_Text_7, MSGBOX_DEFAULT
	goto MattShip_EngineRoom_EventScript_Switchboard_10

MattShip_EngineRoom_EventScript_Switchboard_15:
# 107 "data/maps/MattShip_EngineRoom/scripts.pory"
	call MattShip_EngineRoom_EventScript_ShutterSquare
# 108 "data/maps/MattShip_EngineRoom/scripts.pory"
	callnative MarlinCo_CloseSquare
# 109 "data/maps/MattShip_EngineRoom/scripts.pory"
	playse SE_SLIDING_DOOR
	goto MattShip_EngineRoom_EventScript_Switchboard_14

MattShip_EngineRoom_EventScript_Switchboard_18:
# 115 "data/maps/MattShip_EngineRoom/scripts.pory"
	playse SE_FAILURE
# 116 "data/maps/MattShip_EngineRoom/scripts.pory"
	msgbox MattShip_EngineRoom_EventScript_Switchboard_Text_8, MSGBOX_DEFAULT
# 117 "data/maps/MattShip_EngineRoom/scripts.pory"
	releaseall
	end

MattShip_EngineRoom_EventScript_Switchboard_21:
# 123 "data/maps/MattShip_EngineRoom/scripts.pory"
	call MattShip_EngineRoom_EventScript_ShutterSquare
# 124 "data/maps/MattShip_EngineRoom/scripts.pory"
	callnative MarlinCo_OpenSquare
# 125 "data/maps/MattShip_EngineRoom/scripts.pory"
	playse SE_SLIDING_DOOR
	goto MattShip_EngineRoom_EventScript_Switchboard_20


MattShip_EngineRoom_EventScript_Shutter::
# 134 "data/maps/MattShip_EngineRoom/scripts.pory"
	goto_if_set FLAG_MATT_SHIP_POWER_SHUTTER, MattShip_EngineRoom_EventScript_Shutter_1
# 137 "data/maps/MattShip_EngineRoom/scripts.pory"
	msgbox MattShip_EngineRoom_EventScript_Shutter_Text_1, MSGBOX_SIGN
	return

MattShip_EngineRoom_EventScript_Shutter_1:
# 135 "data/maps/MattShip_EngineRoom/scripts.pory"
	msgbox MattShip_EngineRoom_EventScript_Shutter_Text_0, MSGBOX_SIGN
	return


MattShip_EngineRoom_EventScript_Grunt::
# 142 "data/maps/MattShip_EngineRoom/scripts.pory"
	trainerbattle_single TRAINER_GRUNT_MATT_SHIP_3, MattShip_EngineRoom_EventScript_Grunt_Text_0, MattShip_EngineRoom_EventScript_Grunt_Text_1
# 143 "data/maps/MattShip_EngineRoom/scripts.pory"
	msgbox MattShip_EngineRoom_EventScript_Grunt_Text_2, MSGBOX_AUTOCLOSE
	return


MattShip_EngineRoom_EventScript_Engineer::
# 147 "data/maps/MattShip_EngineRoom/scripts.pory"
	msgbox MattShip_EngineRoom_EventScript_Engineer_Text_0, MSGBOX_NPC
	return


MattShip_EngineRoom_EventScript_Generator_Text_0:
# 25 "data/maps/MattShip_EngineRoom/scripts.pory"
	.string "This generator is running.\n"
	.string "Stop it?$"

MattShip_EngineRoom_EventScript_Generator_Text_1:
# 33 "data/maps/MattShip_EngineRoom/scripts.pory"
	.string "The switchboard is drawing on it. Switch\n"
	.string "something off first.$"

MattShip_EngineRoom_EventScript_Generator_Text_2:
# 39 "data/maps/MattShip_EngineRoom/scripts.pory"
	.string "The generator winds down and stops.$"

MattShip_EngineRoom_EventScript_Generator_Text_3:
# 45 "data/maps/MattShip_EngineRoom/scripts.pory"
	.string "The generator won't start. Its cooling\n"
	.string "pipe is dry.$"

MattShip_EngineRoom_EventScript_Generator_Text_4:
# 49 "data/maps/MattShip_EngineRoom/scripts.pory"
	.string "It's the generator's panel.\n"
	.string "Start it?$"

MattShip_EngineRoom_EventScript_Generator_Text_5:
# 58 "data/maps/MattShip_EngineRoom/scripts.pory"
	.string "The generator rumbles into life.$"

MattShip_EngineRoom_EventScript_Status_Text_0:
# 81 "data/maps/MattShip_EngineRoom/scripts.pory"
	.string "The generators are making\n"
	.string "{STR_VAR_1}.\p"
	.string "The switches that are on take\n"
	.string "{STR_VAR_2}.$"

MattShip_EngineRoom_EventScript_Switchboard_Text_0:
# 86 "data/maps/MattShip_EngineRoom/scripts.pory"
	.string "It's the ship's switchboard.$"

MattShip_EngineRoom_EventScript_Switchboard_Text_1:
# 88 "data/maps/MattShip_EngineRoom/scripts.pory"
	.string "Which switch will you flip?$"

MattShip_EngineRoom_EventScript_Switchboard_Text_2:
# 89 "data/maps/MattShip_EngineRoom/scripts.pory"
	.string "Stairs' shutter$"

MattShip_EngineRoom_EventScript_Switchboard_Text_3:
# 89 "data/maps/MattShip_EngineRoom/scripts.pory"
	.string "Tower's door$"

MattShip_EngineRoom_EventScript_Switchboard_Text_4:
# 89 "data/maps/MattShip_EngineRoom/scripts.pory"
	.string "Gate on deck$"

MattShip_EngineRoom_EventScript_Switchboard_Text_5:
# 89 "data/maps/MattShip_EngineRoom/scripts.pory"
	.string "Canteen lights$"

MattShip_EngineRoom_EventScript_Switchboard_Text_6:
# 89 "data/maps/MattShip_EngineRoom/scripts.pory"
	.string "Leave it$"

MattShip_EngineRoom_EventScript_Switchboard_Text_7:
# 111 "data/maps/MattShip_EngineRoom/scripts.pory"
	.string "Click! That switch is off.$"

MattShip_EngineRoom_EventScript_Switchboard_Text_8:
# 116 "data/maps/MattShip_EngineRoom/scripts.pory"
	.string "The switch won't stay on. There isn't\n"
	.string "the power for it.$"

MattShip_EngineRoom_EventScript_Switchboard_Text_9:
# 127 "data/maps/MattShip_EngineRoom/scripts.pory"
	.string "Click! That switch is on.$"

MattShip_EngineRoom_EventScript_Shutter_Text_0:
# 135 "data/maps/MattShip_EngineRoom/scripts.pory"
	.string "The shutter's up. Stairs go up behind it.$"

MattShip_EngineRoom_EventScript_Shutter_Text_1:
# 137 "data/maps/MattShip_EngineRoom/scripts.pory"
	.string "A heavy steel shutter is down over the\n"
	.string "stairs. It has no power.$"

MattShip_EngineRoom_EventScript_Grunt_Text_0:
# 142 "data/maps/MattShip_EngineRoom/scripts.pory"
	.string "Nobody gets past the engine room!$"

MattShip_EngineRoom_EventScript_Grunt_Text_1:
# 142 "data/maps/MattShip_EngineRoom/scripts.pory"
	.string "Well, you got past me.$"

MattShip_EngineRoom_EventScript_Grunt_Text_2:
# 143 "data/maps/MattShip_EngineRoom/scripts.pory"
	.string "The boss is up on the bridge. Good luck\n"
	.string "finding the way up.$"

MattShip_EngineRoom_EventScript_Engineer_Text_0:
# 147 "data/maps/MattShip_EngineRoom/scripts.pory"
	.string "Three generators, and every door on\n"
	.string "this ship wants one.$"
