HolonFarawayForest_MapScripts::
# 4 "data/maps/HolonFarawayForest/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, HolonFarawayForest_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 8 "data/maps/HolonFarawayForest/scripts.pory"
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, HolonFarawayForest_MapScripts_MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE
	.byte 0

HolonFarawayForest_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 5 "data/maps/HolonFarawayForest/scripts.pory"
	special FarawayForest_OnTransition
	return

HolonFarawayForest_MapScripts_MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE:
# 9 "data/maps/HolonFarawayForest/scripts.pory"
	map_script_2 VAR_TEMP_4, 0, FarawayForest_EventScript_FaceNorth
	.2byte 0


FarawayForest_EventScript_FaceNorth::
# 14 "data/maps/HolonFarawayForest/scripts.pory"
	turnobject LOCALID_PLAYER, DIR_NORTH
# 15 "data/maps/HolonFarawayForest/scripts.pory"
	setvar VAR_TEMP_4, 1
	return


FarawayForest_EventScript_Gathering::
# 19 "data/maps/HolonFarawayForest/scripts.pory"
	lockall
# 20 "data/maps/HolonFarawayForest/scripts.pory"
	applymovement LOCALID_PLAYER, FarawayForest_Movement_StepUp
# 21 "data/maps/HolonFarawayForest/scripts.pory"
	waitmovement 0
# 22 "data/maps/HolonFarawayForest/scripts.pory"
	delay 20
# 23 "data/maps/HolonFarawayForest/scripts.pory"
	applymovement LOCALID_FARAWAY_MEW, Common_Movement_ExclamationMark
# 24 "data/maps/HolonFarawayForest/scripts.pory"
	waitmovement 0
# 25 "data/maps/HolonFarawayForest/scripts.pory"
	playmoncry SPECIES_MEW, CRY_MODE_NORMAL
# 26 "data/maps/HolonFarawayForest/scripts.pory"
	waitmoncry
# 27 "data/maps/HolonFarawayForest/scripts.pory"
	delay 40
# 28 "data/maps/HolonFarawayForest/scripts.pory"
	playse SE_M_TELEPORT
# 29 "data/maps/HolonFarawayForest/scripts.pory"
	fadescreenswapbuffers FADE_TO_WHITE
# 30 "data/maps/HolonFarawayForest/scripts.pory"
	special FarawayForest_Transform
# 31 "data/maps/HolonFarawayForest/scripts.pory"
	fadescreenswapbuffers FADE_FROM_WHITE
# 32 "data/maps/HolonFarawayForest/scripts.pory"
	delay 30
# 33 "data/maps/HolonFarawayForest/scripts.pory"
	compare VAR_0x8005, 0
	goto_if_eq FarawayForest_EventScript_Gathering_2
# 36 "data/maps/HolonFarawayForest/scripts.pory"
	applymovement VAR_0x8004, FarawayForest_Movement_RunOffRight
FarawayForest_EventScript_Gathering_1:
# 38 "data/maps/HolonFarawayForest/scripts.pory"
	waitmovement 0
# 39 "data/maps/HolonFarawayForest/scripts.pory"
	removeobject VAR_0x8004
# 40 "data/maps/HolonFarawayForest/scripts.pory"
	delay 30
# 41 "data/maps/HolonFarawayForest/scripts.pory"
	playse SE_M_DOUBLE_TEAM
# 42 "data/maps/HolonFarawayForest/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 43 "data/maps/HolonFarawayForest/scripts.pory"
	special FarawayForest_Scatter
# 44 "data/maps/HolonFarawayForest/scripts.pory"
	delay 20
# 45 "data/maps/HolonFarawayForest/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 46 "data/maps/HolonFarawayForest/scripts.pory"
	setvar VAR_TEMP_1, 1
# 47 "data/maps/HolonFarawayForest/scripts.pory"
	releaseall
	return

FarawayForest_EventScript_Gathering_2:
# 34 "data/maps/HolonFarawayForest/scripts.pory"
	applymovement VAR_0x8004, FarawayForest_Movement_RunOffLeft
	goto FarawayForest_EventScript_Gathering_1


# 50 "data/maps/HolonFarawayForest/scripts.pory"
FarawayForest_Movement_StepUp:
# 51 "data/maps/HolonFarawayForest/scripts.pory"
	walk_up
	step_end

# 54 "data/maps/HolonFarawayForest/scripts.pory"
FarawayForest_Movement_RunOffLeft:
# 55 "data/maps/HolonFarawayForest/scripts.pory"
	jump_in_place_left
# 56 "data/maps/HolonFarawayForest/scripts.pory"
	walk_faster_left
# 56 "data/maps/HolonFarawayForest/scripts.pory"
	walk_faster_left
# 56 "data/maps/HolonFarawayForest/scripts.pory"
	walk_faster_left
# 56 "data/maps/HolonFarawayForest/scripts.pory"
	walk_faster_left
# 56 "data/maps/HolonFarawayForest/scripts.pory"
	walk_faster_left
# 56 "data/maps/HolonFarawayForest/scripts.pory"
	walk_faster_left
	step_end

# 59 "data/maps/HolonFarawayForest/scripts.pory"
FarawayForest_Movement_RunOffRight:
# 60 "data/maps/HolonFarawayForest/scripts.pory"
	jump_in_place_right
# 61 "data/maps/HolonFarawayForest/scripts.pory"
	walk_faster_right
# 61 "data/maps/HolonFarawayForest/scripts.pory"
	walk_faster_right
# 61 "data/maps/HolonFarawayForest/scripts.pory"
	walk_faster_right
# 61 "data/maps/HolonFarawayForest/scripts.pory"
	walk_faster_right
# 61 "data/maps/HolonFarawayForest/scripts.pory"
	walk_faster_right
# 61 "data/maps/HolonFarawayForest/scripts.pory"
	walk_faster_right
	step_end

FarawayForest_EventScript_Pokemon::
# 65 "data/maps/HolonFarawayForest/scripts.pory"
	lock
# 66 "data/maps/HolonFarawayForest/scripts.pory"
	faceplayer
# 67 "data/maps/HolonFarawayForest/scripts.pory"
	special FarawayForest_BufferTalked
# 68 "data/maps/HolonFarawayForest/scripts.pory"
	playmoncry VAR_0x8004, CRY_MODE_NORMAL
# 69 "data/maps/HolonFarawayForest/scripts.pory"
	goto_if_set FLAG_CAUGHT_MEW, FarawayForest_EventScript_Pokemon_2
# 69 "data/maps/HolonFarawayForest/scripts.pory"
	compare VAR_TEMP_1, 0
	goto_if_eq FarawayForest_EventScript_Pokemon_2
# 75 "data/maps/HolonFarawayForest/scripts.pory"
	msgbox FarawayForest_EventScript_Pokemon_Text_1, MSGBOX_DEFAULT
# 76 "data/maps/HolonFarawayForest/scripts.pory"
	waitmoncry
# 77 "data/maps/HolonFarawayForest/scripts.pory"
	closemessage
# 78 "data/maps/HolonFarawayForest/scripts.pory"
	special FarawayForest_WarpBack
# 79 "data/maps/HolonFarawayForest/scripts.pory"
	waitstate
	return

FarawayForest_EventScript_Pokemon_2:
# 70 "data/maps/HolonFarawayForest/scripts.pory"
	msgbox FarawayForest_EventScript_Pokemon_Text_0, MSGBOX_DEFAULT
# 71 "data/maps/HolonFarawayForest/scripts.pory"
	waitmoncry
# 72 "data/maps/HolonFarawayForest/scripts.pory"
	release
	end


FarawayForest_EventScript_Mew::
# 83 "data/maps/HolonFarawayForest/scripts.pory"
	lock
# 84 "data/maps/HolonFarawayForest/scripts.pory"
	faceplayer
# 85 "data/maps/HolonFarawayForest/scripts.pory"
	playse SE_M_TELEPORT
# 86 "data/maps/HolonFarawayForest/scripts.pory"
	fadescreenswapbuffers FADE_TO_WHITE
# 87 "data/maps/HolonFarawayForest/scripts.pory"
	special FarawayForest_RevealMew
# 88 "data/maps/HolonFarawayForest/scripts.pory"
	fadescreenswapbuffers FADE_FROM_WHITE
# 89 "data/maps/HolonFarawayForest/scripts.pory"
	playmoncry SPECIES_MEW, CRY_MODE_ENCOUNTER
# 90 "data/maps/HolonFarawayForest/scripts.pory"
	msgbox FarawayForest_EventScript_Mew_Text_0, MSGBOX_DEFAULT
# 91 "data/maps/HolonFarawayForest/scripts.pory"
	waitmoncry
# 92 "data/maps/HolonFarawayForest/scripts.pory"
	closemessage
# 93 "data/maps/HolonFarawayForest/scripts.pory"
	setwildbattle SPECIES_MEW, 70
# 94 "data/maps/HolonFarawayForest/scripts.pory"
	special BattleSetup_StartLegendaryBattle
# 95 "data/maps/HolonFarawayForest/scripts.pory"
	waitstate
# 96 "data/maps/HolonFarawayForest/scripts.pory"
	specialvar VAR_RESULT, GetBattleOutcome
# 97 "data/maps/HolonFarawayForest/scripts.pory"
	compare VAR_RESULT, B_OUTCOME_CAUGHT
	goto_if_eq FarawayForest_EventScript_Mew_2
FarawayForest_EventScript_Mew_1:
# 100 "data/maps/HolonFarawayForest/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 101 "data/maps/HolonFarawayForest/scripts.pory"
	removeobject LOCALID_FARAWAY_MEW
# 102 "data/maps/HolonFarawayForest/scripts.pory"
	special FarawayForest_AfterBattle
# 103 "data/maps/HolonFarawayForest/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 104 "data/maps/HolonFarawayForest/scripts.pory"
	goto_if_unset FLAG_CAUGHT_MEW, FarawayForest_EventScript_Mew_5
FarawayForest_EventScript_Mew_4:
# 107 "data/maps/HolonFarawayForest/scripts.pory"
	release
	return

FarawayForest_EventScript_Mew_2:
# 98 "data/maps/HolonFarawayForest/scripts.pory"
	setflag FLAG_CAUGHT_MEW
	goto FarawayForest_EventScript_Mew_1

FarawayForest_EventScript_Mew_5:
# 105 "data/maps/HolonFarawayForest/scripts.pory"
	msgbox FarawayForest_EventScript_Mew_Text_1, MSGBOX_DEFAULT
	goto FarawayForest_EventScript_Mew_4


FarawayForest_EventScript_Leave::
# 111 "data/maps/HolonFarawayForest/scripts.pory"
	lockall
# 112 "data/maps/HolonFarawayForest/scripts.pory"
	setvar VAR_FARAWAY_FOREST_STATE, 0
# 113 "data/maps/HolonFarawayForest/scripts.pory"
	warp MAP_HOLON_MIRAGE_FOREST_EAST, 22, 1
# 114 "data/maps/HolonFarawayForest/scripts.pory"
	waitstate
	return


FarawayForest_EventScript_Pokemon_Text_0:
# 70 "data/maps/HolonFarawayForest/scripts.pory"
	.string "{STR_VAR_1} looks at you calmly.$"

FarawayForest_EventScript_Pokemon_Text_1:
# 75 "data/maps/HolonFarawayForest/scripts.pory"
	.string "{STR_VAR_1} stared at you, puzzled.\p"
	.string "Something giggled in the trees...$"

FarawayForest_EventScript_Mew_Text_0:
# 90 "data/maps/HolonFarawayForest/scripts.pory"
	.string "Mew: Myuu!!$"

FarawayForest_EventScript_Mew_Text_1:
# 105 "data/maps/HolonFarawayForest/scripts.pory"
	.string "Mew vanished into the trees...\n"
	.string "Something giggled, far off.$"
