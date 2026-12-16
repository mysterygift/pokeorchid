# 1 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"

# 2 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
EverGrandeCity_HallOfFame_MapScripts::
# 3 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, EverGrandeCity_HallOfFame_OnFrame
# 4 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, EverGrandeCity_HallOfFame_OnWarp
# 5 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
	.byte 0
# 6 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"

# 7 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
EverGrandeCity_HallOfFame_OnWarp:
# 8 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
	map_script_2 VAR_TEMP_1, 0, EverGrandeCity_HallOfFame_EventScript_TurnPlayerNorth
# 9 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
	.2byte 0
# 10 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"

# 11 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
EverGrandeCity_HallOfFame_EventScript_TurnPlayerNorth::
# 12 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
	turnobject LOCALID_PLAYER, DIR_NORTH
# 13 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
	end
# 14 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"

# 15 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
EverGrandeCity_HallOfFame_OnFrame:
# 16 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
	map_script_2 VAR_TEMP_1, 0, EverGrandeCity_HallOfFame_EventScript_EnterHallOfFame
# 17 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
	.2byte 0
# 18 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"

# 19 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
EverGrandeCity_HallOfFame_EventScript_EnterHallOfFame::
# 20 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
	lockall
# 21 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
	applymovement LOCALID_HALL_OF_FAME_HARU, EverGrandeCity_HallOfFame_Movement_WalkIntoHallOfFame1
# 22 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
	applymovement LOCALID_PLAYER, EverGrandeCity_HallOfFame_Movement_WalkIntoHallOfFame1
# 23 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
	waitmovement 0
# 24 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
	applymovement LOCALID_HALL_OF_FAME_HARU, Common_Movement_WalkInPlaceFasterRight
# 25 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
# 26 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
	waitmovement 0
# 27 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
	msgbox EverGrandeCity_HallOfFame_Text_HereWeHonorLeagueChampions, MSGBOX_DEFAULT
# 28 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
	closemessage
# 29 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
	applymovement LOCALID_HALL_OF_FAME_HARU, EverGrandeCity_HallOfFame_Movement_WalkIntoHallOfFame2
# 30 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
	applymovement LOCALID_PLAYER, EverGrandeCity_HallOfFame_Movement_WalkIntoHallOfFame2
# 31 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
	waitmovement 0
# 32 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
	delay 20
# 33 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
	applymovement LOCALID_HALL_OF_FAME_HARU, Common_Movement_WalkInPlaceFasterRight
# 34 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterLeft
# 35 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
	waitmovement 0
# 36 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
	msgbox EverGrandeCity_HallOfFame_Text_LetsRecordYouAndYourPartnersNames, MSGBOX_DEFAULT
# 37 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
	closemessage
# 38 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
	applymovement LOCALID_HALL_OF_FAME_HARU, Common_Movement_WalkInPlaceFasterUp
# 39 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
	applymovement LOCALID_PLAYER, Common_Movement_WalkInPlaceFasterUp
# 40 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
	waitmovement 0
# 41 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
	delay 20
# 42 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
	dofieldeffect FLDEFF_HALL_OF_FAME_RECORD
# 43 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
	waitfieldeffect FLDEFF_HALL_OF_FAME_RECORD
# 44 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
	delay 40
# 45 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
	setvar VAR_TEMP_1, 1
# 46 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
	call EverGrandeCity_HallOfFame_EventScript_SetGameClearFlags
# 47 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
	checkplayergender
# 48 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
	goto_if_eq VAR_RESULT, MALE, EverGrandeCity_HallOfFame_EventScript_GameClearMale
# 49 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
	goto_if_eq VAR_RESULT, FEMALE, EverGrandeCity_HallOfFame_EventScript_GameClearFemale
# 50 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
	end
# 51 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"

# 52 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
EverGrandeCity_HallOfFame_EventScript_GameClearMale::
# 53 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
	setrespawn HEAL_LOCATION_OLDALE_TOWN
# 54 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
	fadescreenspeed FADE_TO_BLACK, 24
# 55 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
	special GameClear
# 56 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
	releaseall
# 57 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
	end
# 58 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"

# 59 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
EverGrandeCity_HallOfFame_EventScript_GameClearFemale::
# 60 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
	setrespawn HEAL_LOCATION_OLDALE_TOWN
# 61 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
	fadescreenspeed FADE_TO_BLACK, 24
# 62 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
	special GameClear
# 63 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
	releaseall
# 64 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
	end
# 65 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"

# 66 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
EverGrandeCity_HallOfFame_Movement_WalkIntoHallOfFame1:
# 67 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
	walk_up
# 68 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
	walk_up
# 69 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
	walk_up
# 70 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
	walk_up
# 71 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
	walk_up
# 72 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
	walk_up
# 73 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
	step_end
# 74 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"

# 75 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
EverGrandeCity_HallOfFame_Movement_WalkIntoHallOfFame2:
# 76 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
	walk_up
# 77 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
	walk_up
# 78 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
	walk_up
# 79 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
	walk_up
# 80 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
	walk_up
# 81 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
	step_end

EverGrandeCity_HallOfFame_Text_HereWeHonorLeagueChampions::
# 84 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
	.string "Haru: This is the Hall of Fame. Every\n"
	.string "Champion of the Tosa region is\l"
	.string "remembered here, along with the\l"
	.string "Pokémon who stood beside them.\p"
	.string "It's very quiet, isn't it? I talked to\n"
	.string "myself the whole way through when it\l"
	.string "was my turn.$"

EverGrandeCity_HallOfFame_Text_LetsRecordYouAndYourPartnersNames::
# 88 "data/maps/EverGrandeCity_HallOfFame/scripts.pory"
	.string "Haru: Let's record your name,\n"
	.string "{PLAYER}, and the names of the\l"
	.string "partners who battled with you. Nobody\l"
	.string "can ever take this away from you.$"
