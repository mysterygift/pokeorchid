MoongroveMarsh_WreckGrove_MapScripts::
# 2 "data/maps/MoongroveMarsh_WreckGrove/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, MoongroveMarsh_WreckGrove_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 9 "data/maps/MoongroveMarsh_WreckGrove/scripts.pory"
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, MoongroveMarsh_WreckGrove_MapScripts_MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE
	.byte 0

MoongroveMarsh_WreckGrove_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/MoongroveMarsh_WreckGrove/scripts.pory"
	gettimeofday
# 5 "data/maps/MoongroveMarsh_WreckGrove/scripts.pory"
	compare VAR_0x8000, TIME_NIGHT
	goto_if_ne MoongroveMarsh_WreckGrove_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
# 5 "data/maps/MoongroveMarsh_WreckGrove/scripts.pory"
	goto_if_set FLAG_CAUGHT_MARSH_DHELMISE, MoongroveMarsh_WreckGrove_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

MoongroveMarsh_WreckGrove_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 6 "data/maps/MoongroveMarsh_WreckGrove/scripts.pory"
	setflag FLAG_TEMP_11
	return

MoongroveMarsh_WreckGrove_MapScripts_MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE:
# 10 "data/maps/MoongroveMarsh_WreckGrove/scripts.pory"
	map_script_2 VAR_TEMP_0, 0, MoongroveMarsh_WreckGrove_EventScript_FaceNorth
	.2byte 0


MoongroveMarsh_WreckGrove_EventScript_FaceNorth::
# 15 "data/maps/MoongroveMarsh_WreckGrove/scripts.pory"
	setvar VAR_TEMP_0, 1
# 16 "data/maps/MoongroveMarsh_WreckGrove/scripts.pory"
	turnobject LOCALID_PLAYER, DIR_NORTH
	return


MoongroveMarsh_WreckGrove_EventScript_Dhelmise::
# 21 "data/maps/MoongroveMarsh_WreckGrove/scripts.pory"
	lock
# 22 "data/maps/MoongroveMarsh_WreckGrove/scripts.pory"
	faceplayer
# 23 "data/maps/MoongroveMarsh_WreckGrove/scripts.pory"
	msgbox MoongroveMarsh_WreckGrove_EventScript_Dhelmise_Text_0, MSGBOX_DEFAULT
# 24 "data/maps/MoongroveMarsh_WreckGrove/scripts.pory"
	closemessage
# 25 "data/maps/MoongroveMarsh_WreckGrove/scripts.pory"
	playmoncry SPECIES_DHELMISE, CRY_MODE_ENCOUNTER
# 26 "data/maps/MoongroveMarsh_WreckGrove/scripts.pory"
	delay 40
# 27 "data/maps/MoongroveMarsh_WreckGrove/scripts.pory"
	waitmoncry
# 28 "data/maps/MoongroveMarsh_WreckGrove/scripts.pory"
	setwildbattle SPECIES_DHELMISE, 36
# 29 "data/maps/MoongroveMarsh_WreckGrove/scripts.pory"
	dowildbattle
# 30 "data/maps/MoongroveMarsh_WreckGrove/scripts.pory"
	specialvar VAR_RESULT, GetBattleOutcome
# 31 "data/maps/MoongroveMarsh_WreckGrove/scripts.pory"
	compare VAR_RESULT, B_OUTCOME_CAUGHT
	goto_if_eq MoongroveMarsh_WreckGrove_EventScript_Dhelmise_2
MoongroveMarsh_WreckGrove_EventScript_Dhelmise_1:
# 34 "data/maps/MoongroveMarsh_WreckGrove/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 35 "data/maps/MoongroveMarsh_WreckGrove/scripts.pory"
	removeobject LOCALID_WRECK_GROVE_DHELMISE
# 36 "data/maps/MoongroveMarsh_WreckGrove/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 37 "data/maps/MoongroveMarsh_WreckGrove/scripts.pory"
	goto_if_unset FLAG_CAUGHT_MARSH_DHELMISE, MoongroveMarsh_WreckGrove_EventScript_Dhelmise_5
MoongroveMarsh_WreckGrove_EventScript_Dhelmise_4:
# 40 "data/maps/MoongroveMarsh_WreckGrove/scripts.pory"
	release
	return

MoongroveMarsh_WreckGrove_EventScript_Dhelmise_2:
# 32 "data/maps/MoongroveMarsh_WreckGrove/scripts.pory"
	setflag FLAG_CAUGHT_MARSH_DHELMISE
	goto MoongroveMarsh_WreckGrove_EventScript_Dhelmise_1

MoongroveMarsh_WreckGrove_EventScript_Dhelmise_5:
# 38 "data/maps/MoongroveMarsh_WreckGrove/scripts.pory"
	msgbox MoongroveMarsh_WreckGrove_EventScript_Dhelmise_Text_1, MSGBOX_DEFAULT
	goto MoongroveMarsh_WreckGrove_EventScript_Dhelmise_4


MoongroveMarsh_WreckGrove_EventScript_Wreck::
# 44 "data/maps/MoongroveMarsh_WreckGrove/scripts.pory"
	lockall
# 45 "data/maps/MoongroveMarsh_WreckGrove/scripts.pory"
	goto_if_set FLAG_CAUGHT_MARSH_DHELMISE, MoongroveMarsh_WreckGrove_EventScript_Wreck_2
# 48 "data/maps/MoongroveMarsh_WreckGrove/scripts.pory"
	gettimeofday
# 49 "data/maps/MoongroveMarsh_WreckGrove/scripts.pory"
	compare VAR_0x8000, TIME_NIGHT
	goto_if_eq MoongroveMarsh_WreckGrove_EventScript_Wreck_5
# 52 "data/maps/MoongroveMarsh_WreckGrove/scripts.pory"
	msgbox MoongroveMarsh_WreckGrove_EventScript_Wreck_Text_2, MSGBOX_DEFAULT
MoongroveMarsh_WreckGrove_EventScript_Wreck_1:
# 55 "data/maps/MoongroveMarsh_WreckGrove/scripts.pory"
	releaseall
	return

MoongroveMarsh_WreckGrove_EventScript_Wreck_2:
# 46 "data/maps/MoongroveMarsh_WreckGrove/scripts.pory"
	msgbox MoongroveMarsh_WreckGrove_EventScript_Wreck_Text_0, MSGBOX_DEFAULT
	goto MoongroveMarsh_WreckGrove_EventScript_Wreck_1

MoongroveMarsh_WreckGrove_EventScript_Wreck_5:
# 50 "data/maps/MoongroveMarsh_WreckGrove/scripts.pory"
	msgbox MoongroveMarsh_WreckGrove_EventScript_Wreck_Text_1, MSGBOX_DEFAULT
	goto MoongroveMarsh_WreckGrove_EventScript_Wreck_1


MoongroveMarsh_WreckGrove_EventScript_Dhelmise_Text_0:
# 23 "data/maps/MoongroveMarsh_WreckGrove/scripts.pory"
	.string "An anchor, wrapped in weed. It's heavier\n"
	.string "than anything a rowboat would carry.\p"
	.string "It turns to face you.$"

MoongroveMarsh_WreckGrove_EventScript_Dhelmise_Text_1:
# 38 "data/maps/MoongroveMarsh_WreckGrove/scripts.pory"
	.string "The weed drags the anchor back into\n"
	.string "the water.$"

MoongroveMarsh_WreckGrove_EventScript_Wreck_Text_0:
# 46 "data/maps/MoongroveMarsh_WreckGrove/scripts.pory"
	.string "An old rowboat, pulled up on the bank.\n"
	.string "There's a rope at the bow, with nothing\l"
	.string "on the end of it.$"

MoongroveMarsh_WreckGrove_EventScript_Wreck_Text_1:
# 50 "data/maps/MoongroveMarsh_WreckGrove/scripts.pory"
	.string "An old rowboat. The rope at the bow has\n"
	.string "been pulled tight.$"

MoongroveMarsh_WreckGrove_EventScript_Wreck_Text_2:
# 52 "data/maps/MoongroveMarsh_WreckGrove/scripts.pory"
	.string "An old rowboat, pulled up on the bank.\n"
	.string "The rope at the bow runs down into the\l"
	.string "water.\p"
	.string "Whatever's on the end is asleep, or it's\n"
	.string "waiting for dark.$"
