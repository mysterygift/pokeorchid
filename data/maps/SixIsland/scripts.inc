SixIsland_MapScripts::
# 2 "data/maps/SixIsland/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, SixIsland_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 14 "data/maps/SixIsland/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, SixIsland_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

SixIsland_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/SixIsland/scripts.pory"
	setflag FLAG_VISITED_SIX_ISLAND
# 5 "data/maps/SixIsland/scripts.pory"
	goto_if_unset FLAG_SEVII_LEAGUE_SIGNED, SixIsland_MapScripts_MAP_SCRIPT_ON_TRANSITION_2
SixIsland_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 8 "data/maps/SixIsland/scripts.pory"
	goto_if_set FLAG_SEVII_LUCY_WALKS_HOME, SixIsland_MapScripts_MAP_SCRIPT_ON_TRANSITION_4
# 11 "data/maps/SixIsland/scripts.pory"
	setflag FLAG_TEMP_12
	return

SixIsland_MapScripts_MAP_SCRIPT_ON_TRANSITION_2:
# 6 "data/maps/SixIsland/scripts.pory"
	setflag FLAG_TEMP_11
	goto SixIsland_MapScripts_MAP_SCRIPT_ON_TRANSITION_1

SixIsland_MapScripts_MAP_SCRIPT_ON_TRANSITION_4:
# 9 "data/maps/SixIsland/scripts.pory"
	setvar VAR_TEMP_1, 1
	return

SixIsland_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
# 15 "data/maps/SixIsland/scripts.pory"
	map_script_2 VAR_TEMP_1, 1, SixIsland_EventScript_LucyOpensUp
	.2byte 0


SixIsland_EventScript_Boy::
# 20 "data/maps/SixIsland/scripts.pory"
	goto_if_set FLAG_SEVII_LEAGUE_SIGNED, SixIsland_EventScript_Boy_5
SixIsland_EventScript_Boy_4:
# 22 "data/maps/SixIsland/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE06_GET, SixIsland_EventScript_Boy_2
# 25 "data/maps/SixIsland/scripts.pory"
	msgbox SixIsland_EventScript_Boy_Text_2, MSGBOX_NPC
	return

SixIsland_EventScript_Boy_1:
# 21 "data/maps/SixIsland/scripts.pory"
	msgbox SixIsland_EventScript_Boy_Text_0, MSGBOX_NPC
	return

SixIsland_EventScript_Boy_2:
# 23 "data/maps/SixIsland/scripts.pory"
	msgbox SixIsland_EventScript_Boy_Text_1, MSGBOX_NPC
	return

SixIsland_EventScript_Boy_5:
# 20 "data/maps/SixIsland/scripts.pory"
	compare VAR_SEVII_SIX, SEVII_SIX_GYM_OPEN
	goto_if_lt SixIsland_EventScript_Boy_1
	goto SixIsland_EventScript_Boy_4


SixIsland_EventScript_Hiker::
# 30 "data/maps/SixIsland/scripts.pory"
	compare VAR_SEVII_SIX, SEVII_SIX_GYM_OPEN
	goto_if_ge SixIsland_EventScript_Hiker_1
# 33 "data/maps/SixIsland/scripts.pory"
	msgbox SixIsland_EventScript_Hiker_Text_1, MSGBOX_NPC
	return

SixIsland_EventScript_Hiker_1:
# 31 "data/maps/SixIsland/scripts.pory"
	msgbox SixIsland_EventScript_Hiker_Text_0, MSGBOX_NPC
	return


SixIsland_EventScript_Weaver::
# 39 "data/maps/SixIsland/scripts.pory"
	compare VAR_SEVII_SIX, 0
	goto_if_eq SixIsland_EventScript_Weaver_1
# 41 "data/maps/SixIsland/scripts.pory"
	compare VAR_SEVII_SIX, SEVII_SIX_GYM_OPEN
	goto_if_lt SixIsland_EventScript_Weaver_2
# 43 "data/maps/SixIsland/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE06_GET, SixIsland_EventScript_Weaver_3
# 46 "data/maps/SixIsland/scripts.pory"
	msgbox SixIsland_EventScript_Weaver_Text_3, MSGBOX_NPC
	return

SixIsland_EventScript_Weaver_1:
# 40 "data/maps/SixIsland/scripts.pory"
	msgbox SixIsland_EventScript_Weaver_Text_0, MSGBOX_NPC
	return

SixIsland_EventScript_Weaver_2:
# 42 "data/maps/SixIsland/scripts.pory"
	msgbox SixIsland_EventScript_Weaver_Text_1, MSGBOX_NPC
	return

SixIsland_EventScript_Weaver_3:
# 44 "data/maps/SixIsland/scripts.pory"
	msgbox SixIsland_EventScript_Weaver_Text_2, MSGBOX_NPC
	return


SixIsland_EventScript_IslandSign::
# 51 "data/maps/SixIsland/scripts.pory"
	msgbox SixIsland_EventScript_IslandSign_Text_0, MSGBOX_SIGN
	return


SixIsland_EventScript_GymNotice::
# 57 "data/maps/SixIsland/scripts.pory"
	lockall
# 58 "data/maps/SixIsland/scripts.pory"
	goto_if_set FLAG_SEVII_LEAGUE_SIGNED, SixIsland_EventScript_GymNotice_2
# 61 "data/maps/SixIsland/scripts.pory"
	msgbox SixIsland_EventScript_GymNotice_Text_1
SixIsland_EventScript_GymNotice_1:
# 63 "data/maps/SixIsland/scripts.pory"
	releaseall
	end

SixIsland_EventScript_GymNotice_2:
# 59 "data/maps/SixIsland/scripts.pory"
	msgbox SixIsland_EventScript_GymNotice_Text_0
	goto SixIsland_EventScript_GymNotice_1


SixIsland_EventScript_LucyOpensUp::
# 69 "data/maps/SixIsland/scripts.pory"
	lockall
# 70 "data/maps/SixIsland/scripts.pory"
	setvar VAR_TEMP_1, 2
# 71 "data/maps/SixIsland/scripts.pory"
	clearflag FLAG_SEVII_LUCY_WALKS_HOME
# 72 "data/maps/SixIsland/scripts.pory"
	turnobject LOCALID_PLAYER, DIR_EAST
# 73 "data/maps/SixIsland/scripts.pory"
	delay 40
# 74 "data/maps/SixIsland/scripts.pory"
	msgbox SixIsland_EventScript_LucyOpensUp_Text_0
# 75 "data/maps/SixIsland/scripts.pory"
	closemessage
# 76 "data/maps/SixIsland/scripts.pory"
	applymovement LOCALID_SIX_ISLAND_LUCY, SixIsland_EventScript_LucyOpensUp_Movement_0
# 77 "data/maps/SixIsland/scripts.pory"
	waitmovement 0
# 78 "data/maps/SixIsland/scripts.pory"
	msgbox SixIsland_EventScript_LucyOpensUp_Text_1
# 79 "data/maps/SixIsland/scripts.pory"
	closemessage
# 80 "data/maps/SixIsland/scripts.pory"
	applymovement LOCALID_SIX_ISLAND_LUCY, SixIsland_EventScript_LucyOpensUp_Movement_1
# 81 "data/maps/SixIsland/scripts.pory"
	waitmovement 0
# 82 "data/maps/SixIsland/scripts.pory"
	opendoor 21, 18
# 83 "data/maps/SixIsland/scripts.pory"
	waitdooranim
# 84 "data/maps/SixIsland/scripts.pory"
	applymovement LOCALID_SIX_ISLAND_LUCY, SixIsland_EventScript_LucyOpensUp_Movement_2
# 85 "data/maps/SixIsland/scripts.pory"
	waitmovement 0
# 86 "data/maps/SixIsland/scripts.pory"
	closedoor 21, 18
# 87 "data/maps/SixIsland/scripts.pory"
	waitdooranim
# 88 "data/maps/SixIsland/scripts.pory"
	removeobject LOCALID_SIX_ISLAND_LUCY
# 89 "data/maps/SixIsland/scripts.pory"
	setvar VAR_SEVII_SIX, SEVII_SIX_GYM_OPEN
# 90 "data/maps/SixIsland/scripts.pory"
	releaseall
	end


SixIsland_EventScript_Lucy::
	end


# 76 "data/maps/SixIsland/scripts.pory"
SixIsland_EventScript_LucyOpensUp_Movement_0:
# 76 "data/maps/SixIsland/scripts.pory"
	face_up
# 76 "data/maps/SixIsland/scripts.pory"
	delay_16
# 76 "data/maps/SixIsland/scripts.pory"
	delay_16
# 76 "data/maps/SixIsland/scripts.pory"
	face_left
	step_end

# 80 "data/maps/SixIsland/scripts.pory"
SixIsland_EventScript_LucyOpensUp_Movement_1:
# 80 "data/maps/SixIsland/scripts.pory"
	face_up
	step_end

# 84 "data/maps/SixIsland/scripts.pory"
SixIsland_EventScript_LucyOpensUp_Movement_2:
# 84 "data/maps/SixIsland/scripts.pory"
	walk_up
# 84 "data/maps/SixIsland/scripts.pory"
	set_invisible
	step_end

SixIsland_EventScript_Boy_Text_0:
# 21 "data/maps/SixIsland/scripts.pory"
	.string "Are you here for Lucy? She ran the\n"
	.string "Battle Pike, over in Hoenn. Then she\l"
	.string "retired to the Water Path, for some\l"
	.string "peace.\p"
	.string "She got it. Now she stands on the beach\n"
	.string "and looks at waves. I think she's trying\l"
	.string "to win.$"

SixIsland_EventScript_Boy_Text_1:
# 23 "data/maps/SixIsland/scripts.pory"
	.string "You beat Lucy! Did she say anything?\n"
	.string "She said “Hm” to me this morning. I've\l"
	.string "told everyone.$"

SixIsland_EventScript_Boy_Text_2:
# 25 "data/maps/SixIsland/scripts.pory"
	.string "Water Path runs from here all the way to\n"
	.string "Ruin Valley. If you head north on it\l"
	.string "instead, you come to the Green Path and\l"
	.string "Pattern Bush.\p"
	.string "Bring a net!$"

SixIsland_EventScript_Hiker_Text_0:
# 31 "data/maps/SixIsland/scripts.pory"
	.string "Ruin Valley's door? Sealed for a\n"
	.string "thousand years, that is. Nobody's ever\l"
	.string "had it open.\p"
	.string "Why are you looking at me like that?$"

SixIsland_EventScript_Hiker_Text_1:
# 33 "data/maps/SixIsland/scripts.pory"
	.string "Ruin Valley has a strange sealed door.\n"
	.string "Nobody has ever opened it.$"

SixIsland_EventScript_Weaver_Text_0:
# 40 "data/maps/SixIsland/scripts.pory"
	.string "I wove the curtains for Lucy's Gym.\n"
	.string "Forty bolts of silk! She looked at them\l"
	.string "all, and she said, “Fine.” I was so proud.\p"
	.string "But it hasn't opened. She says she's\n"
	.string "bored, and she's gone home to the Water\l"
	.string "Path. It's the house by the water,\l"
	.string "straight up the path from here. Do\l"
	.string "knock. She likes visitors. You just\l"
	.string "can't tell.$"

SixIsland_EventScript_Weaver_Text_1:
# 42 "data/maps/SixIsland/scripts.pory"
	.string "Lucy's playing hide-and-seek in\n"
	.string "Pattern Bush? Oh, that's wonderful.\l"
	.string "That's the most she's been out in weeks.\p"
	.string "It's north up the Water Path, and then\n"
	.string "left along the Green Path.$"

SixIsland_EventScript_Weaver_Text_2:
# 44 "data/maps/SixIsland/scripts.pory"
	.string "She asked me for more silk! A square of\n"
	.string "it, to cover up that humming box. She\l"
	.string "said it spoils the mood.$"

SixIsland_EventScript_Weaver_Text_3:
# 46 "data/maps/SixIsland/scripts.pory"
	.string "The Gym's open, and every one of my\n"
	.string "curtains is up! Please don't wipe your\l"
	.string "hands on them.$"

SixIsland_EventScript_IslandSign_Text_0:
# 51 "data/maps/SixIsland/scripts.pory"
	.string "SIX ISLAND\n"
	.string "Fortune Island. Water Path to the east.$"

SixIsland_EventScript_GymNotice_Text_0:
# 59 "data/maps/SixIsland/scripts.pory"
	.string "There's a card on the door, in very small\n"
	.string "handwriting.\p"
	.string "“Out. Bored. Water Path. Lucy”$"

SixIsland_EventScript_GymNotice_Text_1:
# 61 "data/maps/SixIsland/scripts.pory"
	.string "The doors are locked. There's a silk\n"
	.string "curtain drawn right across the inside.$"

SixIsland_EventScript_LucyOpensUp_Text_0:
# 74 "data/maps/SixIsland/scripts.pory"
	.string "…\p"
	.string "Three games. You won three.\p"
	.string "That hasn't happened before. I've\n"
	.string "checked how I feel about it. It's fine.\l"
	.string "It's good.\p"
	.string "The Gym's open. You'd better come in and\n"
	.string "win that too.$"

SixIsland_EventScript_LucyOpensUp_Text_1:
# 78 "data/maps/SixIsland/scripts.pory"
	.string "Don't talk about the key. Not out here.$"
