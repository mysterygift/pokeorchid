SixIsland_WaterPath_House2_MapScripts::
# 2 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, SixIsland_WaterPath_House2_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

SixIsland_WaterPath_House2_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	goto_if_unset FLAG_SEVII_LEAGUE_SIGNED, SixIsland_WaterPath_House2_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
# 4 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	compare VAR_SEVII_SIX, 0
	goto_if_ne SixIsland_WaterPath_House2_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

SixIsland_WaterPath_House2_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 5 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	setflag FLAG_TEMP_11
	return


SixIsland_WaterPath_House2_EventScript_Man::
# 11 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	goto_if_unset FLAG_SEVII_LEAGUE_SIGNED, SixIsland_WaterPath_House2_EventScript_Man_1
# 13 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	compare VAR_SEVII_SIX, 0
	goto_if_eq SixIsland_WaterPath_House2_EventScript_Man_2
# 15 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	compare VAR_SEVII_SIX, SEVII_SIX_GYM_OPEN
	goto_if_lt SixIsland_WaterPath_House2_EventScript_Man_3
# 18 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	msgbox SixIsland_WaterPath_House2_EventScript_Man_Text_3, MSGBOX_NPC
	return

SixIsland_WaterPath_House2_EventScript_Man_1:
# 12 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	msgbox SixIsland_WaterPath_House2_EventScript_Man_Text_0, MSGBOX_NPC
	return

SixIsland_WaterPath_House2_EventScript_Man_2:
# 14 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	msgbox SixIsland_WaterPath_House2_EventScript_Man_Text_1, MSGBOX_NPC
	return

SixIsland_WaterPath_House2_EventScript_Man_3:
# 16 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	msgbox SixIsland_WaterPath_House2_EventScript_Man_Text_2, MSGBOX_NPC
	return


SixIsland_WaterPath_House2_EventScript_Shuckle::
# 23 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	lock
# 24 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	faceplayer
# 25 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	playmoncry SPECIES_SHUCKLE, CRY_MODE_NORMAL
# 26 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	msgbox SixIsland_WaterPath_House2_EventScript_Shuckle_Text_0
# 27 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	waitmoncry
# 28 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	release
	end


SixIsland_WaterPath_House2_EventScript_Lucy::
# 34 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	lockall
# 35 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	applymovement LOCALID_HOUSE_LUCY, Common_Movement_FacePlayer
# 36 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	waitmovement 0
# 37 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	goto_if_unset FLAG_TEMP_2, SixIsland_WaterPath_House2_EventScript_Lucy_2
# 42 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	msgbox SixIsland_WaterPath_House2_EventScript_Lucy_Text_2, MSGBOX_YESNO
SixIsland_WaterPath_House2_EventScript_Lucy_1:
# 44 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq SixIsland_WaterPath_House2_EventScript_Lucy_6
# 49 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	msgbox SixIsland_WaterPath_House2_EventScript_Lucy_Text_4
# 50 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	closemessage
# 51 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	delay 30
# 52 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	callnative SeviiSix_QuietGame
# 53 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq SixIsland_WaterPath_House2_EventScript_Lucy_9
SixIsland_WaterPath_House2_EventScript_Lucy_8:
# 56 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	applymovement LOCALID_HOUSE_LUCY, SixIsland_WaterPath_House2_EventScript_Lucy_Movement_0
# 57 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	waitmovement 0
# 58 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	callnative SeviiSix_QuietGame
# 59 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq SixIsland_WaterPath_House2_EventScript_Lucy_12
SixIsland_WaterPath_House2_EventScript_Lucy_11:
# 62 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	playmoncry SPECIES_SHUCKLE, CRY_MODE_NORMAL
# 63 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	applymovement LOCALID_HOUSE_SHUCKLE, SixIsland_WaterPath_House2_EventScript_Lucy_Movement_1
# 64 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	waitmovement 0
# 65 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	waitmoncry
# 66 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	delay 40
# 67 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	msgbox SixIsland_WaterPath_House2_EventScript_Lucy_Text_5
# 68 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	closemessage
# 69 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	applymovement LOCALID_HOUSE_LUCY, SixIsland_WaterPath_House2_EventScript_Lucy_Movement_2
# 70 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	waitmovement 0
# 71 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	msgbox SixIsland_WaterPath_House2_EventScript_Lucy_Text_6
# 72 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	closemessage
# 73 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 74 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	playse SE_EXIT
# 75 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	removeobject LOCALID_HOUSE_LUCY
# 76 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	removeobject LOCALID_HOUSE_SHUCKLE
# 77 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	setflag FLAG_TEMP_11
# 78 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	setvar VAR_SEVII_SIX, SEVII_SIX_HIDING
# 79 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	random 3
# 80 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq SixIsland_WaterPath_House2_EventScript_Lucy_15
# 82 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	compare VAR_RESULT, 1
	goto_if_eq SixIsland_WaterPath_House2_EventScript_Lucy_16
SixIsland_WaterPath_House2_EventScript_Lucy_14:
# 85 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	delay 30
# 86 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 87 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	releaseall
	end

SixIsland_WaterPath_House2_EventScript_Lucy_2:
# 38 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	setflag FLAG_TEMP_2
# 39 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	msgbox SixIsland_WaterPath_House2_EventScript_Lucy_Text_0
# 40 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	msgbox SixIsland_WaterPath_House2_EventScript_Lucy_Text_1, MSGBOX_YESNO
	goto SixIsland_WaterPath_House2_EventScript_Lucy_1

SixIsland_WaterPath_House2_EventScript_Lucy_6:
# 45 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	msgbox SixIsland_WaterPath_House2_EventScript_Lucy_Text_3
# 46 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	releaseall
	end

SixIsland_WaterPath_House2_EventScript_Lucy_9:
# 54 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	goto SixIsland_WaterPath_House2_EventScript_Moved
	goto SixIsland_WaterPath_House2_EventScript_Lucy_8

SixIsland_WaterPath_House2_EventScript_Lucy_12:
# 60 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	goto SixIsland_WaterPath_House2_EventScript_Moved
	goto SixIsland_WaterPath_House2_EventScript_Lucy_11

SixIsland_WaterPath_House2_EventScript_Lucy_15:
# 81 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	setflag FLAG_SEVII_LUCY_HIDES_WEST
	goto SixIsland_WaterPath_House2_EventScript_Lucy_14

SixIsland_WaterPath_House2_EventScript_Lucy_16:
# 83 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	setflag FLAG_SEVII_LUCY_HIDES_EAST
	goto SixIsland_WaterPath_House2_EventScript_Lucy_14


SixIsland_WaterPath_House2_EventScript_Moved::
# 92 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	applymovement LOCALID_HOUSE_LUCY, Common_Movement_FacePlayer
# 93 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	waitmovement 0
# 94 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	msgbox SixIsland_WaterPath_House2_EventScript_Moved_Text_0
# 95 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	releaseall
	end


# 56 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
SixIsland_WaterPath_House2_EventScript_Lucy_Movement_0:
# 56 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	emote_question_mark
# 56 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	delay_16
# 56 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	delay_16
	step_end

# 63 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
SixIsland_WaterPath_House2_EventScript_Lucy_Movement_1:
# 63 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	emote_exclamation_mark
# 63 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	jump_in_place_down
# 63 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	delay_16
# 63 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	delay_16
	step_end

# 69 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
SixIsland_WaterPath_House2_EventScript_Lucy_Movement_2:
# 69 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	emote_exclamation_mark
# 69 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	delay_16
# 69 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	delay_16
# 69 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	delay_16
	step_end

SixIsland_WaterPath_House2_EventScript_Man_Text_0:
# 12 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	.string "Out here between the islands, you can\n"
	.string "hear the sea from every room.$"

SixIsland_WaterPath_House2_EventScript_Man_Text_1:
# 14 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	.string "Lucy rents my front room. She's the\n"
	.string "best lodger I've ever had. I only wish I\l"
	.string "could tell whether she's here.$"

SixIsland_WaterPath_House2_EventScript_Man_Text_2:
# 16 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	.string "Lucy went out! She put her good boots\n"
	.string "on and everything. She said she was\l"
	.string "going to hide in a bush.\p"
	.string "It's north up the path, then left along\n"
	.string "the Green Path. Pattern Bush, it's\l"
	.string "called.$"

SixIsland_WaterPath_House2_EventScript_Man_Text_3:
# 18 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	.string "Lucy's at the Gym all day now. The house\n"
	.string "is no quieter than it was. She still has\l"
	.string "the room, mind. She pays in silk.$"

SixIsland_WaterPath_House2_EventScript_Shuckle_Text_0:
# 26 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	.string "The Shuckle has something up its nose.\n"
	.string "It's being very brave about it.$"

SixIsland_WaterPath_House2_EventScript_Lucy_Text_0:
# 39 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	.string "…\p"
	.string "You're here about the Gym.\p"
	.string "It's shut. I wanted a quiet life. I've\n"
	.string "had a month of one.\p"
	.string "I'm bored.$"

SixIsland_WaterPath_House2_EventScript_Lucy_Text_1:
# 40 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	.string "I never lose. That's the trouble. Beat\n"
	.string "me at something, and I'll open up. I\l"
	.string "don't mind what.\p"
	.string "Three games. The quiet game's first. We\n"
	.string "sit still. Whoever speaks or moves has\l"
	.string "lost.\p"
	.string "Ready?$"

SixIsland_WaterPath_House2_EventScript_Lucy_Text_2:
# 42 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	.string "The quiet game. Don't speak. Don't move.\n"
	.string "Don't touch anything.\p"
	.string "Ready?$"

SixIsland_WaterPath_House2_EventScript_Lucy_Text_3:
# 45 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	.string "…\p"
	.string "I'll be here. Obviously.$"

SixIsland_WaterPath_House2_EventScript_Lucy_Text_4:
# 49 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	.string "Not a word. Not a finger.\p"
	.string "Starting now.$"

SixIsland_WaterPath_House2_EventScript_Lucy_Text_5:
# 67 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	.string "Bless you.$"

SixIsland_WaterPath_House2_EventScript_Lucy_Text_6:
# 71 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	.string "…\p"
	.string "I spoke.\p"
	.string "That's one to you. I've never lost that\n"
	.string "before.\p"
	.string "Again. Something else. Hide-and-seek.\n"
	.string "I'm good at it. I once hid for two days.\l"
	.string "It turned out nobody was looking.\p"
	.string "Pattern Bush. North up the Water Path,\n"
	.string "then left. Give me a minute's start.$"

SixIsland_WaterPath_House2_EventScript_Moved_Text_0:
# 94 "data/maps/SixIsland_WaterPath_House2/scripts.pory"
	.string "You moved.\p"
	.string "…\p"
	.string "I win. I always win.\p"
	.string "Try again. Please.$"
