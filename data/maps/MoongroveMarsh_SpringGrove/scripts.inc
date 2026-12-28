MoongroveMarsh_SpringGrove_MapScripts::
# 2 "data/maps/MoongroveMarsh_SpringGrove/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, MoongroveMarsh_SpringGrove_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 7 "data/maps/MoongroveMarsh_SpringGrove/scripts.pory"
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, MoongroveMarsh_SpringGrove_MapScripts_MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE
	.byte 0

MoongroveMarsh_SpringGrove_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/MoongroveMarsh_SpringGrove/scripts.pory"
	goto_if_set FLAG_CAUGHT_MARSH_SLIGGOO, MoongroveMarsh_SpringGrove_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

MoongroveMarsh_SpringGrove_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 4 "data/maps/MoongroveMarsh_SpringGrove/scripts.pory"
	setflag FLAG_TEMP_11
	return

MoongroveMarsh_SpringGrove_MapScripts_MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE:
# 8 "data/maps/MoongroveMarsh_SpringGrove/scripts.pory"
	map_script_2 VAR_TEMP_0, 0, MoongroveMarsh_SpringGrove_EventScript_FaceNorth
	.2byte 0


MoongroveMarsh_SpringGrove_EventScript_FaceNorth::
# 13 "data/maps/MoongroveMarsh_SpringGrove/scripts.pory"
	setvar VAR_TEMP_0, 1
# 14 "data/maps/MoongroveMarsh_SpringGrove/scripts.pory"
	turnobject LOCALID_PLAYER, DIR_NORTH
	return


MoongroveMarsh_SpringGrove_EventScript_Sliggoo::
# 19 "data/maps/MoongroveMarsh_SpringGrove/scripts.pory"
	lock
# 20 "data/maps/MoongroveMarsh_SpringGrove/scripts.pory"
	faceplayer
# 21 "data/maps/MoongroveMarsh_SpringGrove/scripts.pory"
	msgbox MoongroveMarsh_SpringGrove_EventScript_Sliggoo_Text_0, MSGBOX_DEFAULT
# 22 "data/maps/MoongroveMarsh_SpringGrove/scripts.pory"
	closemessage
# 23 "data/maps/MoongroveMarsh_SpringGrove/scripts.pory"
	playmoncry SPECIES_SLIGGOO, CRY_MODE_ENCOUNTER
# 24 "data/maps/MoongroveMarsh_SpringGrove/scripts.pory"
	delay 40
# 25 "data/maps/MoongroveMarsh_SpringGrove/scripts.pory"
	waitmoncry
# 26 "data/maps/MoongroveMarsh_SpringGrove/scripts.pory"
	setwildbattle SPECIES_SLIGGOO, 34
# 27 "data/maps/MoongroveMarsh_SpringGrove/scripts.pory"
	dowildbattle
# 28 "data/maps/MoongroveMarsh_SpringGrove/scripts.pory"
	specialvar VAR_RESULT, GetBattleOutcome
# 29 "data/maps/MoongroveMarsh_SpringGrove/scripts.pory"
	compare VAR_RESULT, B_OUTCOME_CAUGHT
	goto_if_eq MoongroveMarsh_SpringGrove_EventScript_Sliggoo_2
MoongroveMarsh_SpringGrove_EventScript_Sliggoo_1:
# 32 "data/maps/MoongroveMarsh_SpringGrove/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 33 "data/maps/MoongroveMarsh_SpringGrove/scripts.pory"
	removeobject LOCALID_SPRING_GROVE_SLIGGOO
# 34 "data/maps/MoongroveMarsh_SpringGrove/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 35 "data/maps/MoongroveMarsh_SpringGrove/scripts.pory"
	goto_if_unset FLAG_CAUGHT_MARSH_SLIGGOO, MoongroveMarsh_SpringGrove_EventScript_Sliggoo_5
MoongroveMarsh_SpringGrove_EventScript_Sliggoo_4:
# 38 "data/maps/MoongroveMarsh_SpringGrove/scripts.pory"
	release
	return

MoongroveMarsh_SpringGrove_EventScript_Sliggoo_2:
# 30 "data/maps/MoongroveMarsh_SpringGrove/scripts.pory"
	setflag FLAG_CAUGHT_MARSH_SLIGGOO
	goto MoongroveMarsh_SpringGrove_EventScript_Sliggoo_1

MoongroveMarsh_SpringGrove_EventScript_Sliggoo_5:
# 36 "data/maps/MoongroveMarsh_SpringGrove/scripts.pory"
	msgbox MoongroveMarsh_SpringGrove_EventScript_Sliggoo_Text_1, MSGBOX_DEFAULT
	goto MoongroveMarsh_SpringGrove_EventScript_Sliggoo_4


MoongroveMarsh_SpringGrove_EventScript_Sliggoo_Text_0:
# 21 "data/maps/MoongroveMarsh_SpringGrove/scripts.pory"
	.string "Sliggoo is drinking from the pool. It\n"
	.string "lifts its head.$"

MoongroveMarsh_SpringGrove_EventScript_Sliggoo_Text_1:
# 36 "data/maps/MoongroveMarsh_SpringGrove/scripts.pory"
	.string "It slid under the lily pads.$"
