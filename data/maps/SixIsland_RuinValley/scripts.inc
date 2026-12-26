SixIsland_RuinValley_MapScripts::
# 2 "data/maps/SixIsland_RuinValley/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, SixIsland_RuinValley_MapScripts_MAP_SCRIPT_ON_LOAD
# 11 "data/maps/SixIsland_RuinValley/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, SixIsland_RuinValley_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 29 "data/maps/SixIsland_RuinValley/scripts.pory"
	map_script MAP_SCRIPT_ON_RESUME, SixIsland_RuinValley_MapScripts_MAP_SCRIPT_ON_RESUME
# 34 "data/maps/SixIsland_RuinValley/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, SixIsland_RuinValley_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

SixIsland_RuinValley_MapScripts_MAP_SCRIPT_ON_LOAD:
# 3 "data/maps/SixIsland_RuinValley/scripts.pory"
	goto_if_set FLAG_SEVII_DOTTED_HOLE_OPEN, SixIsland_RuinValley_MapScripts_MAP_SCRIPT_ON_LOAD_2
SixIsland_RuinValley_MapScripts_MAP_SCRIPT_ON_LOAD_1:
# 7 "data/maps/SixIsland_RuinValley/scripts.pory"
	goto_if_set FLAG_METEORITE_FELL, SixIsland_RuinValley_MapScripts_MAP_SCRIPT_ON_LOAD_4
	return

SixIsland_RuinValley_MapScripts_MAP_SCRIPT_ON_LOAD_2:
# 4 "data/maps/SixIsland_RuinValley/scripts.pory"
	setmetatile 24, 24, METATILE_SeviiIslands_DottedDoor_Open, FALSE
	goto SixIsland_RuinValley_MapScripts_MAP_SCRIPT_ON_LOAD_1

SixIsland_RuinValley_MapScripts_MAP_SCRIPT_ON_LOAD_4:
# 8 "data/maps/SixIsland_RuinValley/scripts.pory"
	call SixIsland_RuinValley_EventScript_OpenCrack
	return

SixIsland_RuinValley_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 12 "data/maps/SixIsland_RuinValley/scripts.pory"
	goto_if_set FLAG_SEVII_DOTTED_HOLE_OPEN, SixIsland_RuinValley_MapScripts_MAP_SCRIPT_ON_TRANSITION_2
SixIsland_RuinValley_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 16 "data/maps/SixIsland_RuinValley/scripts.pory"
	setflag FLAG_TEMP_12
# 17 "data/maps/SixIsland_RuinValley/scripts.pory"
	setflag FLAG_TEMP_13
# 18 "data/maps/SixIsland_RuinValley/scripts.pory"
	setflag FLAG_TEMP_14
# 19 "data/maps/SixIsland_RuinValley/scripts.pory"
	goto_if_set FLAG_SEVII_DOTTED_WATCH, SixIsland_RuinValley_MapScripts_MAP_SCRIPT_ON_TRANSITION_5
SixIsland_RuinValley_MapScripts_MAP_SCRIPT_ON_TRANSITION_4:
# 25 "data/maps/SixIsland_RuinValley/scripts.pory"
	goto_if_set FLAG_SEVII_ARC_FINISHED, SixIsland_RuinValley_MapScripts_MAP_SCRIPT_ON_TRANSITION_8
	return

SixIsland_RuinValley_MapScripts_MAP_SCRIPT_ON_TRANSITION_2:
# 13 "data/maps/SixIsland_RuinValley/scripts.pory"
	setobjectxyperm LOCALID_RUIN_VALLEY_SCIENTIST, 26, 25
# 14 "data/maps/SixIsland_RuinValley/scripts.pory"
	setobjectmovementtype LOCALID_RUIN_VALLEY_SCIENTIST, MOVEMENT_TYPE_FACE_LEFT
	goto SixIsland_RuinValley_MapScripts_MAP_SCRIPT_ON_TRANSITION_1

SixIsland_RuinValley_MapScripts_MAP_SCRIPT_ON_TRANSITION_5:
# 20 "data/maps/SixIsland_RuinValley/scripts.pory"
	callnative SeviiSix_MakeNight
# 21 "data/maps/SixIsland_RuinValley/scripts.pory"
	setflag FLAG_TEMP_11
# 22 "data/maps/SixIsland_RuinValley/scripts.pory"
	clearflag FLAG_TEMP_12
# 23 "data/maps/SixIsland_RuinValley/scripts.pory"
	setvar VAR_TEMP_1, 1
	goto SixIsland_RuinValley_MapScripts_MAP_SCRIPT_ON_TRANSITION_4

SixIsland_RuinValley_MapScripts_MAP_SCRIPT_ON_TRANSITION_7:
# 26 "data/maps/SixIsland_RuinValley/scripts.pory"
	setvar VAR_TEMP_2, 1
	return

SixIsland_RuinValley_MapScripts_MAP_SCRIPT_ON_TRANSITION_8:
# 25 "data/maps/SixIsland_RuinValley/scripts.pory"
	goto_if_unset FLAG_METEORITE_FELL, SixIsland_RuinValley_MapScripts_MAP_SCRIPT_ON_TRANSITION_7
	return

SixIsland_RuinValley_MapScripts_MAP_SCRIPT_ON_RESUME:
# 30 "data/maps/SixIsland_RuinValley/scripts.pory"
	goto_if_set FLAG_SEVII_DOTTED_WATCH, SixIsland_RuinValley_MapScripts_MAP_SCRIPT_ON_RESUME_1
	return

SixIsland_RuinValley_MapScripts_MAP_SCRIPT_ON_RESUME_1:
# 31 "data/maps/SixIsland_RuinValley/scripts.pory"
	callnative SeviiSix_MakeNight
	return

SixIsland_RuinValley_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
# 35 "data/maps/SixIsland_RuinValley/scripts.pory"
	map_script_2 VAR_TEMP_1, 1, SixIsland_RuinValley_EventScript_Watch
# 36 "data/maps/SixIsland_RuinValley/scripts.pory"
	map_script_2 VAR_TEMP_2, 1, SixIsland_RuinValley_EventScript_MeteoriteHere
	.2byte 0


SixIsland_RuinValley_EventScript_Watch::
# 42 "data/maps/SixIsland_RuinValley/scripts.pory"
	lockall
# 43 "data/maps/SixIsland_RuinValley/scripts.pory"
	setvar VAR_TEMP_1, 2
# 44 "data/maps/SixIsland_RuinValley/scripts.pory"
	turnobject LOCALID_PLAYER, DIR_EAST
# 45 "data/maps/SixIsland_RuinValley/scripts.pory"
	delay 40
# 46 "data/maps/SixIsland_RuinValley/scripts.pory"
	msgbox SixIsland_RuinValley_EventScript_Watch_Text_0
# 47 "data/maps/SixIsland_RuinValley/scripts.pory"
	closemessage
# 48 "data/maps/SixIsland_RuinValley/scripts.pory"
	delay 60
# 49 "data/maps/SixIsland_RuinValley/scripts.pory"
	playse SE_DOOR
# 50 "data/maps/SixIsland_RuinValley/scripts.pory"
	setmetatile 24, 24, METATILE_SeviiIslands_DottedDoor_Open, TRUE
# 51 "data/maps/SixIsland_RuinValley/scripts.pory"
	special DrawWholeMapView
# 52 "data/maps/SixIsland_RuinValley/scripts.pory"
	delay 30
# 53 "data/maps/SixIsland_RuinValley/scripts.pory"
	clearflag FLAG_TEMP_13
# 54 "data/maps/SixIsland_RuinValley/scripts.pory"
	addobject LOCALID_RUIN_VALLEY_COAT
# 55 "data/maps/SixIsland_RuinValley/scripts.pory"
	applymovement LOCALID_RUIN_VALLEY_COAT, SixIsland_RuinValley_EventScript_Watch_Movement_0
# 56 "data/maps/SixIsland_RuinValley/scripts.pory"
	waitmovement 0
# 57 "data/maps/SixIsland_RuinValley/scripts.pory"
	clearflag FLAG_TEMP_14
# 58 "data/maps/SixIsland_RuinValley/scripts.pory"
	setobjectxyperm LOCALID_RUIN_VALLEY_KEY, 24, 24
# 59 "data/maps/SixIsland_RuinValley/scripts.pory"
	addobject LOCALID_RUIN_VALLEY_KEY
# 60 "data/maps/SixIsland_RuinValley/scripts.pory"
	applymovement LOCALID_RUIN_VALLEY_KEY, SixIsland_RuinValley_EventScript_Watch_Movement_1
# 61 "data/maps/SixIsland_RuinValley/scripts.pory"
	waitmovement 0
# 62 "data/maps/SixIsland_RuinValley/scripts.pory"
	playse SE_DOOR
# 63 "data/maps/SixIsland_RuinValley/scripts.pory"
	setmetatile 24, 24, METATILE_SeviiIslands_DottedDoor_Shut, TRUE
# 64 "data/maps/SixIsland_RuinValley/scripts.pory"
	special DrawWholeMapView
# 65 "data/maps/SixIsland_RuinValley/scripts.pory"
	waitse
# 66 "data/maps/SixIsland_RuinValley/scripts.pory"
	delay 20
# 67 "data/maps/SixIsland_RuinValley/scripts.pory"
	playse SE_UNLOCK
# 68 "data/maps/SixIsland_RuinValley/scripts.pory"
	waitse
# 69 "data/maps/SixIsland_RuinValley/scripts.pory"
	msgbox SixIsland_RuinValley_EventScript_Watch_Text_1
# 70 "data/maps/SixIsland_RuinValley/scripts.pory"
	closemessage
# 71 "data/maps/SixIsland_RuinValley/scripts.pory"
	applymovement LOCALID_RUIN_VALLEY_KEY, SixIsland_RuinValley_EventScript_Watch_Movement_2
# 72 "data/maps/SixIsland_RuinValley/scripts.pory"
	waitmovement 0
# 73 "data/maps/SixIsland_RuinValley/scripts.pory"
	msgbox SixIsland_RuinValley_EventScript_Watch_Text_2
# 74 "data/maps/SixIsland_RuinValley/scripts.pory"
	msgbox SixIsland_RuinValley_EventScript_Watch_Text_3
# 75 "data/maps/SixIsland_RuinValley/scripts.pory"
	msgbox SixIsland_RuinValley_EventScript_Watch_Text_4
# 76 "data/maps/SixIsland_RuinValley/scripts.pory"
	msgbox SixIsland_RuinValley_EventScript_Watch_Text_5
# 77 "data/maps/SixIsland_RuinValley/scripts.pory"
	closemessage
# 78 "data/maps/SixIsland_RuinValley/scripts.pory"
	applymovement LOCALID_RUIN_VALLEY_COAT, SixIsland_RuinValley_EventScript_Watch_Movement_3
# 79 "data/maps/SixIsland_RuinValley/scripts.pory"
	applymovement LOCALID_RUIN_VALLEY_KEY, SixIsland_RuinValley_EventScript_Watch_Movement_4
# 80 "data/maps/SixIsland_RuinValley/scripts.pory"
	waitmovement LOCALID_RUIN_VALLEY_KEY
# 81 "data/maps/SixIsland_RuinValley/scripts.pory"
	removeobject LOCALID_RUIN_VALLEY_COAT
# 82 "data/maps/SixIsland_RuinValley/scripts.pory"
	removeobject LOCALID_RUIN_VALLEY_KEY
# 83 "data/maps/SixIsland_RuinValley/scripts.pory"
	delay 40
# 84 "data/maps/SixIsland_RuinValley/scripts.pory"
	applymovement LOCALID_RUIN_VALLEY_LUCY, SixIsland_RuinValley_EventScript_Watch_Movement_5
# 85 "data/maps/SixIsland_RuinValley/scripts.pory"
	waitmovement 0
# 86 "data/maps/SixIsland_RuinValley/scripts.pory"
	msgbox SixIsland_RuinValley_EventScript_Watch_Text_6
# 87 "data/maps/SixIsland_RuinValley/scripts.pory"
	closemessage
# 88 "data/maps/SixIsland_RuinValley/scripts.pory"
	clearflag FLAG_SEVII_DOTTED_WATCH
# 89 "data/maps/SixIsland_RuinValley/scripts.pory"
	setflag FLAG_SEVII_LUCY_WALKS_HOME
# 90 "data/maps/SixIsland_RuinValley/scripts.pory"
	warp MAP_SIX_ISLAND, 20, 19
# 91 "data/maps/SixIsland_RuinValley/scripts.pory"
	waitstate
# 92 "data/maps/SixIsland_RuinValley/scripts.pory"
	releaseall
	end


SixIsland_RuinValley_EventScript_Scientist::
# 97 "data/maps/SixIsland_RuinValley/scripts.pory"
	goto_if_set FLAG_SEVII_DOTTED_HOLE_OPEN, SixIsland_RuinValley_EventScript_Scientist_1
# 100 "data/maps/SixIsland_RuinValley/scripts.pory"
	compare VAR_SEVII_SIX, SEVII_SIX_GYM_OPEN
	goto_if_ge SixIsland_RuinValley_EventScript_Scientist_4
# 103 "data/maps/SixIsland_RuinValley/scripts.pory"
	msgbox SixIsland_RuinValley_EventScript_Scientist_Text_2, MSGBOX_NPC
	return

SixIsland_RuinValley_EventScript_Scientist_1:
# 98 "data/maps/SixIsland_RuinValley/scripts.pory"
	msgbox SixIsland_RuinValley_EventScript_Scientist_Text_0, MSGBOX_NPC
	return

SixIsland_RuinValley_EventScript_Scientist_4:
# 101 "data/maps/SixIsland_RuinValley/scripts.pory"
	msgbox SixIsland_RuinValley_EventScript_Scientist_Text_1, MSGBOX_NPC
	return


SixIsland_RuinValley_EventScript_Stanly::
# 109 "data/maps/SixIsland_RuinValley/scripts.pory"
	trainerbattle_single TRAINER_SEVII_STANLY, SixIsland_RuinValley_Text_StanlyIntro, SixIsland_RuinValley_Text_StanlyDefeat
# 110 "data/maps/SixIsland_RuinValley/scripts.pory"
	msgbox SixIsland_RuinValley_Text_StanlyPost, MSGBOX_AUTOCLOSE
	return


SixIsland_RuinValley_EventScript_Foster::
# 126 "data/maps/SixIsland_RuinValley/scripts.pory"
	msgbox SixIsland_RuinValley_EventScript_Foster_Text_0, MSGBOX_NPC
	return


SixIsland_RuinValley_EventScript_Larry::
# 130 "data/maps/SixIsland_RuinValley/scripts.pory"
	msgbox SixIsland_RuinValley_EventScript_Larry_Text_0, MSGBOX_NPC
	return


SixIsland_RuinValley_EventScript_Daryl::
# 134 "data/maps/SixIsland_RuinValley/scripts.pory"
	trainerbattle_single TRAINER_SEVII_DARYL, SixIsland_RuinValley_Text_DarylIntro, SixIsland_RuinValley_Text_DarylDefeat
# 135 "data/maps/SixIsland_RuinValley/scripts.pory"
	msgbox SixIsland_RuinValley_Text_DarylPost, MSGBOX_AUTOCLOSE
	return


SixIsland_RuinValley_EventScript_Hector::
# 151 "data/maps/SixIsland_RuinValley/scripts.pory"
	trainerbattle_single TRAINER_SEVII_HECTOR, SixIsland_RuinValley_Text_HectorIntro, SixIsland_RuinValley_Text_HectorDefeat
# 152 "data/maps/SixIsland_RuinValley/scripts.pory"
	msgbox SixIsland_RuinValley_Text_HectorPost, MSGBOX_AUTOCLOSE
	return


SixIsland_RuinValley_EventScript_DottedHoleDoor::
# 168 "data/maps/SixIsland_RuinValley/scripts.pory"
	msgbox SixIsland_RuinValley_EventScript_DottedHoleDoor_Text_0, MSGBOX_SIGN
	return


SixIsland_RuinValley_EventScript_Sealed::
# 173 "data/maps/SixIsland_RuinValley/scripts.pory"
	goto_if_set FLAG_SEVII_DOTTED_HOLE_OPEN, SixIsland_RuinValley_EventScript_Sealed_2
# 176 "data/maps/SixIsland_RuinValley/scripts.pory"
	msgbox SixIsland_RuinValley_EventScript_DottedHoleDoor_Text_0, MSGBOX_SIGN
	return

SixIsland_RuinValley_EventScript_Sealed_2:
	end


SixIsland_EventScript_MeteoriteFalls::
# 183 "data/maps/SixIsland_RuinValley/scripts.pory"
	lockall
# 184 "data/maps/SixIsland_RuinValley/scripts.pory"
	setflag FLAG_METEORITE_FELL
# 185 "data/maps/SixIsland_RuinValley/scripts.pory"
	delay 30
# 186 "data/maps/SixIsland_RuinValley/scripts.pory"
	playse SE_FALL
# 187 "data/maps/SixIsland_RuinValley/scripts.pory"
	delay 50
# 188 "data/maps/SixIsland_RuinValley/scripts.pory"
	fadescreenswapbuffers FADE_TO_WHITE
# 189 "data/maps/SixIsland_RuinValley/scripts.pory"
	playse SE_M_EXPLOSION
# 190 "data/maps/SixIsland_RuinValley/scripts.pory"
	delay 10
# 191 "data/maps/SixIsland_RuinValley/scripts.pory"
	fadescreenswapbuffers FADE_FROM_WHITE
# 192 "data/maps/SixIsland_RuinValley/scripts.pory"
	setvar VAR_0x8004, 2
# 193 "data/maps/SixIsland_RuinValley/scripts.pory"
	setvar VAR_0x8005, 3
# 194 "data/maps/SixIsland_RuinValley/scripts.pory"
	setvar VAR_0x8006, 16
# 195 "data/maps/SixIsland_RuinValley/scripts.pory"
	setvar VAR_0x8007, 4
# 196 "data/maps/SixIsland_RuinValley/scripts.pory"
	special ShakeCamera
# 197 "data/maps/SixIsland_RuinValley/scripts.pory"
	waitstate
	return


SixIsland_RuinValley_EventScript_OpenCrack::
# 202 "data/maps/SixIsland_RuinValley/scripts.pory"
	setmetatile 42, 29, METATILE_General_CaveEntrance_Top, TRUE
# 203 "data/maps/SixIsland_RuinValley/scripts.pory"
	setmetatile 42, 30, METATILE_General_CaveEntrance_Bottom, FALSE
	return


SixIsland_RuinValley_EventScript_MeteoriteHere::
# 207 "data/maps/SixIsland_RuinValley/scripts.pory"
	setvar VAR_TEMP_2, 2
# 208 "data/maps/SixIsland_RuinValley/scripts.pory"
	call SixIsland_EventScript_MeteoriteFalls
# 209 "data/maps/SixIsland_RuinValley/scripts.pory"
	call SixIsland_RuinValley_EventScript_OpenCrack
# 210 "data/maps/SixIsland_RuinValley/scripts.pory"
	special DrawWholeMapView
# 211 "data/maps/SixIsland_RuinValley/scripts.pory"
	msgbox SixIsland_RuinValley_EventScript_MeteoriteHere_Text_0
# 212 "data/maps/SixIsland_RuinValley/scripts.pory"
	releaseall
	return


# 55 "data/maps/SixIsland_RuinValley/scripts.pory"
SixIsland_RuinValley_EventScript_Watch_Movement_0:
# 55 "data/maps/SixIsland_RuinValley/scripts.pory"
	walk_down
# 55 "data/maps/SixIsland_RuinValley/scripts.pory"
	walk_down
# 55 "data/maps/SixIsland_RuinValley/scripts.pory"
	delay_16
# 55 "data/maps/SixIsland_RuinValley/scripts.pory"
	face_up
	step_end

# 60 "data/maps/SixIsland_RuinValley/scripts.pory"
SixIsland_RuinValley_EventScript_Watch_Movement_1:
# 60 "data/maps/SixIsland_RuinValley/scripts.pory"
	walk_down
# 60 "data/maps/SixIsland_RuinValley/scripts.pory"
	delay_16
# 60 "data/maps/SixIsland_RuinValley/scripts.pory"
	walk_in_place_up
	step_end

# 71 "data/maps/SixIsland_RuinValley/scripts.pory"
SixIsland_RuinValley_EventScript_Watch_Movement_2:
# 71 "data/maps/SixIsland_RuinValley/scripts.pory"
	face_down
	step_end

# 78 "data/maps/SixIsland_RuinValley/scripts.pory"
SixIsland_RuinValley_EventScript_Watch_Movement_3:
# 78 "data/maps/SixIsland_RuinValley/scripts.pory"
	walk_down
# 78 "data/maps/SixIsland_RuinValley/scripts.pory"
	walk_down
# 78 "data/maps/SixIsland_RuinValley/scripts.pory"
	walk_down
# 78 "data/maps/SixIsland_RuinValley/scripts.pory"
	walk_down
# 78 "data/maps/SixIsland_RuinValley/scripts.pory"
	walk_down
# 78 "data/maps/SixIsland_RuinValley/scripts.pory"
	walk_down
# 78 "data/maps/SixIsland_RuinValley/scripts.pory"
	walk_down
# 78 "data/maps/SixIsland_RuinValley/scripts.pory"
	walk_down
	step_end

# 79 "data/maps/SixIsland_RuinValley/scripts.pory"
SixIsland_RuinValley_EventScript_Watch_Movement_4:
# 79 "data/maps/SixIsland_RuinValley/scripts.pory"
	delay_16
# 79 "data/maps/SixIsland_RuinValley/scripts.pory"
	walk_down
# 79 "data/maps/SixIsland_RuinValley/scripts.pory"
	walk_down
# 79 "data/maps/SixIsland_RuinValley/scripts.pory"
	walk_down
# 79 "data/maps/SixIsland_RuinValley/scripts.pory"
	walk_down
# 79 "data/maps/SixIsland_RuinValley/scripts.pory"
	walk_down
# 79 "data/maps/SixIsland_RuinValley/scripts.pory"
	walk_down
# 79 "data/maps/SixIsland_RuinValley/scripts.pory"
	walk_down
# 79 "data/maps/SixIsland_RuinValley/scripts.pory"
	walk_down
	step_end

# 84 "data/maps/SixIsland_RuinValley/scripts.pory"
SixIsland_RuinValley_EventScript_Watch_Movement_5:
# 84 "data/maps/SixIsland_RuinValley/scripts.pory"
	emote_exclamation_mark
# 84 "data/maps/SixIsland_RuinValley/scripts.pory"
	delay_16
# 84 "data/maps/SixIsland_RuinValley/scripts.pory"
	delay_16
# 84 "data/maps/SixIsland_RuinValley/scripts.pory"
	delay_16
	step_end

SixIsland_RuinValley_EventScript_Watch_Text_0:
# 46 "data/maps/SixIsland_RuinValley/scripts.pory"
	.string "Down. Behind the rocks. Watch the door.$"

SixIsland_RuinValley_EventScript_Watch_Text_1:
# 69 "data/maps/SixIsland_RuinValley/scripts.pory"
	.string "“That's the last of it for tonight. Is it\n"
	.string "locked?”$"

SixIsland_RuinValley_EventScript_Watch_Text_2:
# 73 "data/maps/SixIsland_RuinValley/scripts.pory"
	.string "“It's locked. I don't know why we\n"
	.string "bother. Nobody has ever so much as\l"
	.string "tried the handle.”$"

SixIsland_RuinValley_EventScript_Watch_Text_3:
# 74 "data/maps/SixIsland_RuinValley/scripts.pory"
	.string "“It hasn't got a handle.”$"

SixIsland_RuinValley_EventScript_Watch_Text_4:
# 75 "data/maps/SixIsland_RuinValley/scripts.pory"
	.string "“Well. That'll be why.”$"

SixIsland_RuinValley_EventScript_Watch_Text_5:
# 76 "data/maps/SixIsland_RuinValley/scripts.pory"
	.string "“Same time tomorrow. And keep that key\n"
	.string "out of sight.”$"

SixIsland_RuinValley_EventScript_Watch_Text_6:
# 86 "data/maps/SixIsland_RuinValley/scripts.pory"
	.string "…\p"
	.string "That door's been sealed for a thousand\n"
	.string "years. Everybody says so.\p"
	.string "They had a key.\p"
	.string "I've watched that light for a month. I\n"
	.string "thought it was a bug that was bad at\l"
	.string "being a bug.\p"
	.string "Let's go. Before they count us.$"

SixIsland_RuinValley_EventScript_Scientist_Text_0:
# 98 "data/maps/SixIsland_RuinValley/scripts.pory"
	.string "The dotted door finally opened! I only\n"
	.string "hope what's down there is friendly.$"

SixIsland_RuinValley_EventScript_Scientist_Text_1:
# 101 "data/maps/SixIsland_RuinValley/scripts.pory"
	.string "A key? To that door? Ha! It hasn't got a\n"
	.string "keyhole. I'd have noticed.\p"
	.string "…\p"
	.string "How odd. There's fresh oil on the hinges.\n"
	.string "I didn't know it had hinges.$"

SixIsland_RuinValley_EventScript_Scientist_Text_2:
# 103 "data/maps/SixIsland_RuinValley/scripts.pory"
	.string "That dotted door is a puzzle from\n"
	.string "ancient times. I've studied it for years\l"
	.string "with no luck.$"

SixIsland_RuinValley_EventScript_Foster_Text_0:
# 126 "data/maps/SixIsland_RuinValley/scripts.pory"
	.string "I come for the stones. My wife comes\n"
	.string "for the quiet. We meet in the middle for\l"
	.string "lunch.$"

SixIsland_RuinValley_EventScript_Larry_Text_0:
# 130 "data/maps/SixIsland_RuinValley/scripts.pory"
	.string "There are fresh boot prints all round\n"
	.string "the ruin of a morning. I keep early\l"
	.string "hours, and I've never once seen the\l"
	.string "boots.$"

SixIsland_RuinValley_EventScript_DottedHoleDoor_Text_0:
# 168 "data/maps/SixIsland_RuinValley/scripts.pory"
	.string "The door is sealed with a dotted stone\n"
	.string "slab.\n"
	.string "It won't budge. Maybe it will open some\l"
	.string "day.$"

SixIsland_RuinValley_EventScript_MeteoriteHere_Text_0:
# 211 "data/maps/SixIsland_RuinValley/scripts.pory"
	.string "Something fell out of the sky and hit\n"
	.string "the rocks to the south-east!$"

SixIsland_RuinValley_Text_StanlyIntro::
# 113 "data/maps/SixIsland_RuinValley/scripts.pory"
	.string "These ruins are mine to dig! Out of my\n"
	.string "way!$"

SixIsland_RuinValley_Text_StanlyDefeat::
# 117 "data/maps/SixIsland_RuinValley/scripts.pory"
	.string "Buried alive!$"

SixIsland_RuinValley_Text_StanlyPost::
# 121 "data/maps/SixIsland_RuinValley/scripts.pory"
	.string "Ruin Valley is full of ancient carvings.$"

SixIsland_RuinValley_Text_DarylIntro::
# 138 "data/maps/SixIsland_RuinValley/scripts.pory"
	.string "Is that a tree? No, it's my partner!$"

SixIsland_RuinValley_Text_DarylDefeat::
# 142 "data/maps/SixIsland_RuinValley/scripts.pory"
	.string "Timber!$"

SixIsland_RuinValley_Text_DarylPost::
# 146 "data/maps/SixIsland_RuinValley/scripts.pory"
	.string "I've climbed every hill in the Sevii\n"
	.string "Islands. Some twice!$"

SixIsland_RuinValley_Text_HectorIntro::
# 155 "data/maps/SixIsland_RuinValley/scripts.pory"
	.string "My rare Pokémon will crush you!$"

SixIsland_RuinValley_Text_HectorDefeat::
# 159 "data/maps/SixIsland_RuinValley/scripts.pory"
	.string "My collection!$"

SixIsland_RuinValley_Text_HectorPost::
# 163 "data/maps/SixIsland_RuinValley/scripts.pory"
	.string "Each island has its own character. Have\n"
	.string "you visited them all?$"
