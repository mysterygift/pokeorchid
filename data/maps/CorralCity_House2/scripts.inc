CorralCity_House2_MapScripts::
# 4 "data/maps/CorralCity_House2/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, CorralCity_House2_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 11 "data/maps/CorralCity_House2/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, CorralCity_House2_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

CorralCity_House2_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 5 "data/maps/CorralCity_House2/scripts.pory"
	goto_if_set FLAG_STERN_INVITED, CorralCity_House2_MapScripts_MAP_SCRIPT_ON_TRANSITION_3
CorralCity_House2_MapScripts_MAP_SCRIPT_ON_TRANSITION_2:
# 8 "data/maps/CorralCity_House2/scripts.pory"
	setflag FLAG_TEMP_1
	return

CorralCity_House2_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 6 "data/maps/CorralCity_House2/scripts.pory"
	setvar VAR_TEMP_1, 1
	return

CorralCity_House2_MapScripts_MAP_SCRIPT_ON_TRANSITION_3:
# 5 "data/maps/CorralCity_House2/scripts.pory"
	goto_if_unset FLAG_VOYAGE_HOLON, CorralCity_House2_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	goto CorralCity_House2_MapScripts_MAP_SCRIPT_ON_TRANSITION_2

CorralCity_House2_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
# 12 "data/maps/CorralCity_House2/scripts.pory"
	map_script_2 VAR_TEMP_1, 1, CorralCity_House2_EventScript_Stern
	.2byte 0


CorralCity_House2_EventScript_Npc1::
# 17 "data/maps/CorralCity_House2/scripts.pory"
	goto_if_set FLAG_STERN_INVITED, CorralCity_House2_EventScript_Npc1_1
# 20 "data/maps/CorralCity_House2/scripts.pory"
	msgbox CorralCity_House2_EventScript_Npc1_Text_1, MSGBOX_NPC
	return

CorralCity_House2_EventScript_Npc1_1:
# 18 "data/maps/CorralCity_House2/scripts.pory"
	msgbox CorralCity_House2_EventScript_Npc1_Text_0, MSGBOX_NPC
	return


CorralCity_House2_EventScript_Stern::
# 25 "data/maps/CorralCity_House2/scripts.pory"
	lockall
# 26 "data/maps/CorralCity_House2/scripts.pory"
	applymovement LOCALID_PLAYER, CorralCity_House2_EventScript_Stern_Movement_0
# 27 "data/maps/CorralCity_House2/scripts.pory"
	waitmovement 0
# 28 "data/maps/CorralCity_House2/scripts.pory"
	call SternHolon_EventScript_Map
# 29 "data/maps/CorralCity_House2/scripts.pory"
	releaseall
	return


# 26 "data/maps/CorralCity_House2/scripts.pory"
CorralCity_House2_EventScript_Stern_Movement_0:
# 26 "data/maps/CorralCity_House2/scripts.pory"
	walk_up
	step_end

CorralCity_House2_EventScript_Npc1_Text_0:
# 18 "data/maps/CorralCity_House2/scripts.pory"
	.string "The captain lets me have the back room.\n"
	.string "He's hardly ever in. That ship's his real\l"
	.string "home.$"

CorralCity_House2_EventScript_Npc1_Text_1:
# 20 "data/maps/CorralCity_House2/scripts.pory"
	.string "I crewed for Marina once. Never met\n"
	.string "anyone who reads the waves like she\l"
	.string "does.$"
