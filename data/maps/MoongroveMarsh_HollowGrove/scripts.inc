MoongroveMarsh_HollowGrove_MapScripts::
# 2 "data/maps/MoongroveMarsh_HollowGrove/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, MoongroveMarsh_HollowGrove_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 7 "data/maps/MoongroveMarsh_HollowGrove/scripts.pory"
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, MoongroveMarsh_HollowGrove_MapScripts_MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE
	.byte 0

MoongroveMarsh_HollowGrove_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/MoongroveMarsh_HollowGrove/scripts.pory"
	goto_if_set FLAG_CAUGHT_MARSH_TREVENANT, MoongroveMarsh_HollowGrove_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

MoongroveMarsh_HollowGrove_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 4 "data/maps/MoongroveMarsh_HollowGrove/scripts.pory"
	setflag FLAG_TEMP_11
	return

MoongroveMarsh_HollowGrove_MapScripts_MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE:
# 8 "data/maps/MoongroveMarsh_HollowGrove/scripts.pory"
	map_script_2 VAR_TEMP_0, 0, MoongroveMarsh_HollowGrove_EventScript_FaceNorth
	.2byte 0


MoongroveMarsh_HollowGrove_EventScript_FaceNorth::
# 13 "data/maps/MoongroveMarsh_HollowGrove/scripts.pory"
	setvar VAR_TEMP_0, 1
# 14 "data/maps/MoongroveMarsh_HollowGrove/scripts.pory"
	turnobject LOCALID_PLAYER, DIR_NORTH
	return


MoongroveMarsh_HollowGrove_EventScript_Trevenant::
# 19 "data/maps/MoongroveMarsh_HollowGrove/scripts.pory"
	lock
# 20 "data/maps/MoongroveMarsh_HollowGrove/scripts.pory"
	faceplayer
# 21 "data/maps/MoongroveMarsh_HollowGrove/scripts.pory"
	msgbox MoongroveMarsh_HollowGrove_EventScript_Trevenant_Text_0, MSGBOX_DEFAULT
# 22 "data/maps/MoongroveMarsh_HollowGrove/scripts.pory"
	closemessage
# 23 "data/maps/MoongroveMarsh_HollowGrove/scripts.pory"
	playmoncry SPECIES_TREVENANT, CRY_MODE_ENCOUNTER
# 24 "data/maps/MoongroveMarsh_HollowGrove/scripts.pory"
	delay 40
# 25 "data/maps/MoongroveMarsh_HollowGrove/scripts.pory"
	waitmoncry
# 26 "data/maps/MoongroveMarsh_HollowGrove/scripts.pory"
	setwildbattle SPECIES_TREVENANT, 36
# 27 "data/maps/MoongroveMarsh_HollowGrove/scripts.pory"
	dowildbattle
# 28 "data/maps/MoongroveMarsh_HollowGrove/scripts.pory"
	specialvar VAR_RESULT, GetBattleOutcome
# 29 "data/maps/MoongroveMarsh_HollowGrove/scripts.pory"
	compare VAR_RESULT, B_OUTCOME_CAUGHT
	goto_if_eq MoongroveMarsh_HollowGrove_EventScript_Trevenant_2
MoongroveMarsh_HollowGrove_EventScript_Trevenant_1:
# 32 "data/maps/MoongroveMarsh_HollowGrove/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 33 "data/maps/MoongroveMarsh_HollowGrove/scripts.pory"
	removeobject LOCALID_HOLLOW_GROVE_TREVENANT
# 34 "data/maps/MoongroveMarsh_HollowGrove/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 35 "data/maps/MoongroveMarsh_HollowGrove/scripts.pory"
	goto_if_unset FLAG_CAUGHT_MARSH_TREVENANT, MoongroveMarsh_HollowGrove_EventScript_Trevenant_5
MoongroveMarsh_HollowGrove_EventScript_Trevenant_4:
# 38 "data/maps/MoongroveMarsh_HollowGrove/scripts.pory"
	release
	return

MoongroveMarsh_HollowGrove_EventScript_Trevenant_2:
# 30 "data/maps/MoongroveMarsh_HollowGrove/scripts.pory"
	setflag FLAG_CAUGHT_MARSH_TREVENANT
	goto MoongroveMarsh_HollowGrove_EventScript_Trevenant_1

MoongroveMarsh_HollowGrove_EventScript_Trevenant_5:
# 36 "data/maps/MoongroveMarsh_HollowGrove/scripts.pory"
	msgbox MoongroveMarsh_HollowGrove_EventScript_Trevenant_Text_1, MSGBOX_DEFAULT
	goto MoongroveMarsh_HollowGrove_EventScript_Trevenant_4


MoongroveMarsh_HollowGrove_EventScript_Trevenant_Text_0:
# 21 "data/maps/MoongroveMarsh_HollowGrove/scripts.pory"
	.string "A dead tree, up to its knees in the mud.\n"
	.string "None of the others have grown near it.\p"
	.string "It has one eye, and it's open.$"

MoongroveMarsh_HollowGrove_EventScript_Trevenant_Text_1:
# 36 "data/maps/MoongroveMarsh_HollowGrove/scripts.pory"
	.string "There's no tree there now. There are no\n"
	.string "tracks, either.$"
