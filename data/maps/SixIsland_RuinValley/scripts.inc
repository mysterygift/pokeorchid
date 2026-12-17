SixIsland_RuinValley_MapScripts::
# 2 "data/maps/SixIsland_RuinValley/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, SixIsland_RuinValley_MapScripts_MAP_SCRIPT_ON_LOAD
# 7 "data/maps/SixIsland_RuinValley/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, SixIsland_RuinValley_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 22 "data/maps/SixIsland_RuinValley/scripts.pory"
	map_script MAP_SCRIPT_ON_RESUME, SixIsland_RuinValley_MapScripts_MAP_SCRIPT_ON_RESUME
# 27 "data/maps/SixIsland_RuinValley/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, SixIsland_RuinValley_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

SixIsland_RuinValley_MapScripts_MAP_SCRIPT_ON_LOAD:
# 3 "data/maps/SixIsland_RuinValley/scripts.pory"
	goto_if_set FLAG_SEVII_DOTTED_HOLE_OPEN, SixIsland_RuinValley_MapScripts_MAP_SCRIPT_ON_LOAD_1
	return

SixIsland_RuinValley_MapScripts_MAP_SCRIPT_ON_LOAD_1:
# 4 "data/maps/SixIsland_RuinValley/scripts.pory"
	setmetatile 24, 24, METATILE_SeviiIslands_DottedDoor_Open, FALSE
	return

SixIsland_RuinValley_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 8 "data/maps/SixIsland_RuinValley/scripts.pory"
	goto_if_set FLAG_SEVII_DOTTED_HOLE_OPEN, SixIsland_RuinValley_MapScripts_MAP_SCRIPT_ON_TRANSITION_2
SixIsland_RuinValley_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 12 "data/maps/SixIsland_RuinValley/scripts.pory"
	setflag FLAG_TEMP_12
# 13 "data/maps/SixIsland_RuinValley/scripts.pory"
	setflag FLAG_TEMP_13
# 14 "data/maps/SixIsland_RuinValley/scripts.pory"
	setflag FLAG_TEMP_14
# 15 "data/maps/SixIsland_RuinValley/scripts.pory"
	goto_if_set FLAG_SEVII_DOTTED_WATCH, SixIsland_RuinValley_MapScripts_MAP_SCRIPT_ON_TRANSITION_4
	return

SixIsland_RuinValley_MapScripts_MAP_SCRIPT_ON_TRANSITION_2:
# 9 "data/maps/SixIsland_RuinValley/scripts.pory"
	setobjectxyperm LOCALID_RUIN_VALLEY_SCIENTIST, 26, 25
# 10 "data/maps/SixIsland_RuinValley/scripts.pory"
	setobjectmovementtype LOCALID_RUIN_VALLEY_SCIENTIST, MOVEMENT_TYPE_FACE_LEFT
	goto SixIsland_RuinValley_MapScripts_MAP_SCRIPT_ON_TRANSITION_1

SixIsland_RuinValley_MapScripts_MAP_SCRIPT_ON_TRANSITION_4:
# 16 "data/maps/SixIsland_RuinValley/scripts.pory"
	callnative SeviiSix_MakeNight
# 17 "data/maps/SixIsland_RuinValley/scripts.pory"
	setflag FLAG_TEMP_11
# 18 "data/maps/SixIsland_RuinValley/scripts.pory"
	clearflag FLAG_TEMP_12
# 19 "data/maps/SixIsland_RuinValley/scripts.pory"
	setvar VAR_TEMP_1, 1
	return

SixIsland_RuinValley_MapScripts_MAP_SCRIPT_ON_RESUME:
# 23 "data/maps/SixIsland_RuinValley/scripts.pory"
	goto_if_set FLAG_SEVII_DOTTED_WATCH, SixIsland_RuinValley_MapScripts_MAP_SCRIPT_ON_RESUME_1
	return

SixIsland_RuinValley_MapScripts_MAP_SCRIPT_ON_RESUME_1:
# 24 "data/maps/SixIsland_RuinValley/scripts.pory"
	callnative SeviiSix_MakeNight
	return

SixIsland_RuinValley_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
# 28 "data/maps/SixIsland_RuinValley/scripts.pory"
	map_script_2 VAR_TEMP_1, 1, SixIsland_RuinValley_EventScript_Watch
	.2byte 0


SixIsland_RuinValley_EventScript_Watch::
# 34 "data/maps/SixIsland_RuinValley/scripts.pory"
	lockall
# 35 "data/maps/SixIsland_RuinValley/scripts.pory"
	setvar VAR_TEMP_1, 2
# 36 "data/maps/SixIsland_RuinValley/scripts.pory"
	turnobject LOCALID_PLAYER, DIR_EAST
# 37 "data/maps/SixIsland_RuinValley/scripts.pory"
	delay 40
# 38 "data/maps/SixIsland_RuinValley/scripts.pory"
	msgbox SixIsland_RuinValley_EventScript_Watch_Text_0
# 39 "data/maps/SixIsland_RuinValley/scripts.pory"
	closemessage
# 40 "data/maps/SixIsland_RuinValley/scripts.pory"
	delay 60
# 41 "data/maps/SixIsland_RuinValley/scripts.pory"
	playse SE_DOOR
# 42 "data/maps/SixIsland_RuinValley/scripts.pory"
	setmetatile 24, 24, METATILE_SeviiIslands_DottedDoor_Open, TRUE
# 43 "data/maps/SixIsland_RuinValley/scripts.pory"
	special DrawWholeMapView
# 44 "data/maps/SixIsland_RuinValley/scripts.pory"
	delay 30
# 45 "data/maps/SixIsland_RuinValley/scripts.pory"
	clearflag FLAG_TEMP_13
# 46 "data/maps/SixIsland_RuinValley/scripts.pory"
	addobject LOCALID_RUIN_VALLEY_COAT
# 47 "data/maps/SixIsland_RuinValley/scripts.pory"
	applymovement LOCALID_RUIN_VALLEY_COAT, SixIsland_RuinValley_EventScript_Watch_Movement_0
# 48 "data/maps/SixIsland_RuinValley/scripts.pory"
	waitmovement 0
# 49 "data/maps/SixIsland_RuinValley/scripts.pory"
	clearflag FLAG_TEMP_14
# 50 "data/maps/SixIsland_RuinValley/scripts.pory"
	setobjectxyperm LOCALID_RUIN_VALLEY_KEY, 24, 24
# 51 "data/maps/SixIsland_RuinValley/scripts.pory"
	addobject LOCALID_RUIN_VALLEY_KEY
# 52 "data/maps/SixIsland_RuinValley/scripts.pory"
	applymovement LOCALID_RUIN_VALLEY_KEY, SixIsland_RuinValley_EventScript_Watch_Movement_1
# 53 "data/maps/SixIsland_RuinValley/scripts.pory"
	waitmovement 0
# 54 "data/maps/SixIsland_RuinValley/scripts.pory"
	playse SE_DOOR
# 55 "data/maps/SixIsland_RuinValley/scripts.pory"
	setmetatile 24, 24, METATILE_SeviiIslands_DottedDoor_Shut, TRUE
# 56 "data/maps/SixIsland_RuinValley/scripts.pory"
	special DrawWholeMapView
# 57 "data/maps/SixIsland_RuinValley/scripts.pory"
	waitse
# 58 "data/maps/SixIsland_RuinValley/scripts.pory"
	delay 20
# 59 "data/maps/SixIsland_RuinValley/scripts.pory"
	playse SE_UNLOCK
# 60 "data/maps/SixIsland_RuinValley/scripts.pory"
	waitse
# 61 "data/maps/SixIsland_RuinValley/scripts.pory"
	msgbox SixIsland_RuinValley_EventScript_Watch_Text_1
# 62 "data/maps/SixIsland_RuinValley/scripts.pory"
	closemessage
# 63 "data/maps/SixIsland_RuinValley/scripts.pory"
	applymovement LOCALID_RUIN_VALLEY_KEY, SixIsland_RuinValley_EventScript_Watch_Movement_2
# 64 "data/maps/SixIsland_RuinValley/scripts.pory"
	waitmovement 0
# 65 "data/maps/SixIsland_RuinValley/scripts.pory"
	msgbox SixIsland_RuinValley_EventScript_Watch_Text_2
# 66 "data/maps/SixIsland_RuinValley/scripts.pory"
	msgbox SixIsland_RuinValley_EventScript_Watch_Text_3
# 67 "data/maps/SixIsland_RuinValley/scripts.pory"
	msgbox SixIsland_RuinValley_EventScript_Watch_Text_4
# 68 "data/maps/SixIsland_RuinValley/scripts.pory"
	msgbox SixIsland_RuinValley_EventScript_Watch_Text_5
# 69 "data/maps/SixIsland_RuinValley/scripts.pory"
	closemessage
# 70 "data/maps/SixIsland_RuinValley/scripts.pory"
	applymovement LOCALID_RUIN_VALLEY_COAT, SixIsland_RuinValley_EventScript_Watch_Movement_3
# 71 "data/maps/SixIsland_RuinValley/scripts.pory"
	applymovement LOCALID_RUIN_VALLEY_KEY, SixIsland_RuinValley_EventScript_Watch_Movement_4
# 72 "data/maps/SixIsland_RuinValley/scripts.pory"
	waitmovement LOCALID_RUIN_VALLEY_KEY
# 73 "data/maps/SixIsland_RuinValley/scripts.pory"
	removeobject LOCALID_RUIN_VALLEY_COAT
# 74 "data/maps/SixIsland_RuinValley/scripts.pory"
	removeobject LOCALID_RUIN_VALLEY_KEY
# 75 "data/maps/SixIsland_RuinValley/scripts.pory"
	delay 40
# 76 "data/maps/SixIsland_RuinValley/scripts.pory"
	applymovement LOCALID_RUIN_VALLEY_LUCY, SixIsland_RuinValley_EventScript_Watch_Movement_5
# 77 "data/maps/SixIsland_RuinValley/scripts.pory"
	waitmovement 0
# 78 "data/maps/SixIsland_RuinValley/scripts.pory"
	msgbox SixIsland_RuinValley_EventScript_Watch_Text_6
# 79 "data/maps/SixIsland_RuinValley/scripts.pory"
	closemessage
# 80 "data/maps/SixIsland_RuinValley/scripts.pory"
	clearflag FLAG_SEVII_DOTTED_WATCH
# 81 "data/maps/SixIsland_RuinValley/scripts.pory"
	setflag FLAG_SEVII_LUCY_WALKS_HOME
# 82 "data/maps/SixIsland_RuinValley/scripts.pory"
	warp MAP_SIX_ISLAND, 20, 19
# 83 "data/maps/SixIsland_RuinValley/scripts.pory"
	waitstate
# 84 "data/maps/SixIsland_RuinValley/scripts.pory"
	releaseall
	end


SixIsland_RuinValley_EventScript_Scientist::
# 89 "data/maps/SixIsland_RuinValley/scripts.pory"
	goto_if_set FLAG_SEVII_DOTTED_HOLE_OPEN, SixIsland_RuinValley_EventScript_Scientist_1
# 92 "data/maps/SixIsland_RuinValley/scripts.pory"
	compare VAR_SEVII_SIX, SEVII_SIX_GYM_OPEN
	goto_if_ge SixIsland_RuinValley_EventScript_Scientist_4
# 95 "data/maps/SixIsland_RuinValley/scripts.pory"
	msgbox SixIsland_RuinValley_EventScript_Scientist_Text_2, MSGBOX_NPC
	return

SixIsland_RuinValley_EventScript_Scientist_1:
# 90 "data/maps/SixIsland_RuinValley/scripts.pory"
	msgbox SixIsland_RuinValley_EventScript_Scientist_Text_0, MSGBOX_NPC
	return

SixIsland_RuinValley_EventScript_Scientist_4:
# 93 "data/maps/SixIsland_RuinValley/scripts.pory"
	msgbox SixIsland_RuinValley_EventScript_Scientist_Text_1, MSGBOX_NPC
	return


SixIsland_RuinValley_EventScript_Stanly::
# 101 "data/maps/SixIsland_RuinValley/scripts.pory"
	trainerbattle_single TRAINER_SEVII_STANLY, SixIsland_RuinValley_Text_StanlyIntro, SixIsland_RuinValley_Text_StanlyDefeat
# 102 "data/maps/SixIsland_RuinValley/scripts.pory"
	msgbox SixIsland_RuinValley_Text_StanlyPost, MSGBOX_AUTOCLOSE
	return


SixIsland_RuinValley_EventScript_Foster::
# 118 "data/maps/SixIsland_RuinValley/scripts.pory"
	msgbox SixIsland_RuinValley_EventScript_Foster_Text_0, MSGBOX_NPC
	return


SixIsland_RuinValley_EventScript_Larry::
# 122 "data/maps/SixIsland_RuinValley/scripts.pory"
	msgbox SixIsland_RuinValley_EventScript_Larry_Text_0, MSGBOX_NPC
	return


SixIsland_RuinValley_EventScript_Daryl::
# 126 "data/maps/SixIsland_RuinValley/scripts.pory"
	trainerbattle_single TRAINER_SEVII_DARYL, SixIsland_RuinValley_Text_DarylIntro, SixIsland_RuinValley_Text_DarylDefeat
# 127 "data/maps/SixIsland_RuinValley/scripts.pory"
	msgbox SixIsland_RuinValley_Text_DarylPost, MSGBOX_AUTOCLOSE
	return


SixIsland_RuinValley_EventScript_Hector::
# 143 "data/maps/SixIsland_RuinValley/scripts.pory"
	trainerbattle_single TRAINER_SEVII_HECTOR, SixIsland_RuinValley_Text_HectorIntro, SixIsland_RuinValley_Text_HectorDefeat
# 144 "data/maps/SixIsland_RuinValley/scripts.pory"
	msgbox SixIsland_RuinValley_Text_HectorPost, MSGBOX_AUTOCLOSE
	return


SixIsland_RuinValley_EventScript_DottedHoleDoor::
# 160 "data/maps/SixIsland_RuinValley/scripts.pory"
	msgbox SixIsland_RuinValley_EventScript_DottedHoleDoor_Text_0, MSGBOX_SIGN
	return


SixIsland_RuinValley_EventScript_Sealed::
# 165 "data/maps/SixIsland_RuinValley/scripts.pory"
	goto_if_set FLAG_SEVII_DOTTED_HOLE_OPEN, SixIsland_RuinValley_EventScript_Sealed_2
# 168 "data/maps/SixIsland_RuinValley/scripts.pory"
	msgbox SixIsland_RuinValley_EventScript_DottedHoleDoor_Text_0, MSGBOX_SIGN
	return

SixIsland_RuinValley_EventScript_Sealed_2:
	end


# 47 "data/maps/SixIsland_RuinValley/scripts.pory"
SixIsland_RuinValley_EventScript_Watch_Movement_0:
# 47 "data/maps/SixIsland_RuinValley/scripts.pory"
	walk_down
# 47 "data/maps/SixIsland_RuinValley/scripts.pory"
	walk_down
# 47 "data/maps/SixIsland_RuinValley/scripts.pory"
	delay_16
# 47 "data/maps/SixIsland_RuinValley/scripts.pory"
	face_up
	step_end

# 52 "data/maps/SixIsland_RuinValley/scripts.pory"
SixIsland_RuinValley_EventScript_Watch_Movement_1:
# 52 "data/maps/SixIsland_RuinValley/scripts.pory"
	walk_down
# 52 "data/maps/SixIsland_RuinValley/scripts.pory"
	delay_16
# 52 "data/maps/SixIsland_RuinValley/scripts.pory"
	walk_in_place_up
	step_end

# 63 "data/maps/SixIsland_RuinValley/scripts.pory"
SixIsland_RuinValley_EventScript_Watch_Movement_2:
# 63 "data/maps/SixIsland_RuinValley/scripts.pory"
	face_down
	step_end

# 70 "data/maps/SixIsland_RuinValley/scripts.pory"
SixIsland_RuinValley_EventScript_Watch_Movement_3:
# 70 "data/maps/SixIsland_RuinValley/scripts.pory"
	walk_down
# 70 "data/maps/SixIsland_RuinValley/scripts.pory"
	walk_down
# 70 "data/maps/SixIsland_RuinValley/scripts.pory"
	walk_down
# 70 "data/maps/SixIsland_RuinValley/scripts.pory"
	walk_down
# 70 "data/maps/SixIsland_RuinValley/scripts.pory"
	walk_down
# 70 "data/maps/SixIsland_RuinValley/scripts.pory"
	walk_down
# 70 "data/maps/SixIsland_RuinValley/scripts.pory"
	walk_down
# 70 "data/maps/SixIsland_RuinValley/scripts.pory"
	walk_down
	step_end

# 71 "data/maps/SixIsland_RuinValley/scripts.pory"
SixIsland_RuinValley_EventScript_Watch_Movement_4:
# 71 "data/maps/SixIsland_RuinValley/scripts.pory"
	delay_16
# 71 "data/maps/SixIsland_RuinValley/scripts.pory"
	walk_down
# 71 "data/maps/SixIsland_RuinValley/scripts.pory"
	walk_down
# 71 "data/maps/SixIsland_RuinValley/scripts.pory"
	walk_down
# 71 "data/maps/SixIsland_RuinValley/scripts.pory"
	walk_down
# 71 "data/maps/SixIsland_RuinValley/scripts.pory"
	walk_down
# 71 "data/maps/SixIsland_RuinValley/scripts.pory"
	walk_down
# 71 "data/maps/SixIsland_RuinValley/scripts.pory"
	walk_down
# 71 "data/maps/SixIsland_RuinValley/scripts.pory"
	walk_down
	step_end

# 76 "data/maps/SixIsland_RuinValley/scripts.pory"
SixIsland_RuinValley_EventScript_Watch_Movement_5:
# 76 "data/maps/SixIsland_RuinValley/scripts.pory"
	emote_exclamation_mark
# 76 "data/maps/SixIsland_RuinValley/scripts.pory"
	delay_16
# 76 "data/maps/SixIsland_RuinValley/scripts.pory"
	delay_16
# 76 "data/maps/SixIsland_RuinValley/scripts.pory"
	delay_16
	step_end

SixIsland_RuinValley_EventScript_Watch_Text_0:
# 38 "data/maps/SixIsland_RuinValley/scripts.pory"
	.string "Down. Behind the rocks. Watch the door.$"

SixIsland_RuinValley_EventScript_Watch_Text_1:
# 61 "data/maps/SixIsland_RuinValley/scripts.pory"
	.string "“That's the last of it for tonight. Is it\n"
	.string "locked?”$"

SixIsland_RuinValley_EventScript_Watch_Text_2:
# 65 "data/maps/SixIsland_RuinValley/scripts.pory"
	.string "“It's locked. I don't know why we\n"
	.string "bother. Nobody has ever so much as\l"
	.string "tried the handle.”$"

SixIsland_RuinValley_EventScript_Watch_Text_3:
# 66 "data/maps/SixIsland_RuinValley/scripts.pory"
	.string "“It hasn't got a handle.”$"

SixIsland_RuinValley_EventScript_Watch_Text_4:
# 67 "data/maps/SixIsland_RuinValley/scripts.pory"
	.string "“Well. That'll be why.”$"

SixIsland_RuinValley_EventScript_Watch_Text_5:
# 68 "data/maps/SixIsland_RuinValley/scripts.pory"
	.string "“Same time tomorrow. And keep that key\n"
	.string "out of sight.”$"

SixIsland_RuinValley_EventScript_Watch_Text_6:
# 78 "data/maps/SixIsland_RuinValley/scripts.pory"
	.string "…\p"
	.string "That door's been sealed for a thousand\n"
	.string "years. Everybody says so.\p"
	.string "They had a key.\p"
	.string "I've watched that light for a month. I\n"
	.string "thought it was a bug that was bad at\l"
	.string "being a bug.\p"
	.string "Let's go. Before they count us.$"

SixIsland_RuinValley_EventScript_Scientist_Text_0:
# 90 "data/maps/SixIsland_RuinValley/scripts.pory"
	.string "The dotted door finally opened! I only\n"
	.string "hope what's down there is friendly.$"

SixIsland_RuinValley_EventScript_Scientist_Text_1:
# 93 "data/maps/SixIsland_RuinValley/scripts.pory"
	.string "A key? To that door? Ha! It hasn't got a\n"
	.string "keyhole. I'd have noticed.\p"
	.string "…\p"
	.string "How odd. There's fresh oil on the hinges.\n"
	.string "I didn't know it had hinges.$"

SixIsland_RuinValley_EventScript_Scientist_Text_2:
# 95 "data/maps/SixIsland_RuinValley/scripts.pory"
	.string "That dotted door is a puzzle from\n"
	.string "ancient times. I've studied it for years\l"
	.string "with no luck.$"

SixIsland_RuinValley_EventScript_Foster_Text_0:
# 118 "data/maps/SixIsland_RuinValley/scripts.pory"
	.string "I come for the stones. My wife comes\n"
	.string "for the quiet. We meet in the middle for\l"
	.string "lunch.$"

SixIsland_RuinValley_EventScript_Larry_Text_0:
# 122 "data/maps/SixIsland_RuinValley/scripts.pory"
	.string "There are fresh boot prints all round\n"
	.string "the ruin of a morning. I keep early\l"
	.string "hours, and I've never once seen the\l"
	.string "boots.$"

SixIsland_RuinValley_EventScript_DottedHoleDoor_Text_0:
# 160 "data/maps/SixIsland_RuinValley/scripts.pory"
	.string "The door is sealed with a dotted stone\n"
	.string "slab.\n"
	.string "It won't budge. Maybe it will open some\l"
	.string "day.$"

SixIsland_RuinValley_Text_StanlyIntro::
# 105 "data/maps/SixIsland_RuinValley/scripts.pory"
	.string "These ruins are mine to dig! Out of my\n"
	.string "way!$"

SixIsland_RuinValley_Text_StanlyDefeat::
# 109 "data/maps/SixIsland_RuinValley/scripts.pory"
	.string "Buried alive!$"

SixIsland_RuinValley_Text_StanlyPost::
# 113 "data/maps/SixIsland_RuinValley/scripts.pory"
	.string "Ruin Valley is full of ancient carvings.$"

SixIsland_RuinValley_Text_DarylIntro::
# 130 "data/maps/SixIsland_RuinValley/scripts.pory"
	.string "Is that a tree? No, it's my partner!$"

SixIsland_RuinValley_Text_DarylDefeat::
# 134 "data/maps/SixIsland_RuinValley/scripts.pory"
	.string "Timber!$"

SixIsland_RuinValley_Text_DarylPost::
# 138 "data/maps/SixIsland_RuinValley/scripts.pory"
	.string "I've climbed every hill in the Sevii\n"
	.string "Islands. Some twice!$"

SixIsland_RuinValley_Text_HectorIntro::
# 147 "data/maps/SixIsland_RuinValley/scripts.pory"
	.string "My rare Pokémon will crush you!$"

SixIsland_RuinValley_Text_HectorDefeat::
# 151 "data/maps/SixIsland_RuinValley/scripts.pory"
	.string "My collection!$"

SixIsland_RuinValley_Text_HectorPost::
# 155 "data/maps/SixIsland_RuinValley/scripts.pory"
	.string "Each island has its own character. Have\n"
	.string "you visited them all?$"
