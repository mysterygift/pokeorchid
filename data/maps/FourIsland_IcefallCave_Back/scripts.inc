FourIsland_IcefallCave_Back_MapScripts::
# 2 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, FourIsland_IcefallCave_Back_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

FourIsland_IcefallCave_Back_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	compare VAR_SEVII_FOUR, SEVII_FOUR_CAVE_CLEAR
	goto_if_ne FourIsland_IcefallCave_Back_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

FourIsland_IcefallCave_Back_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 4 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	setflag FLAG_TEMP_11
	return


FourIsland_IcefallCave_Back_EventScript_Scene::
# 11 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	lockall
# 12 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	applymovement LOCALID_ICEFALL_LORELEI, Common_Movement_FacePlayer
# 13 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	waitmovement 0
# 14 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	msgbox FourIsland_IcefallCave_Back_EventScript_Scene_Text_0
# 15 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	closemessage
# 16 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	applymovement LOCALID_ICEFALL_LORELEI, Common_Movement_WalkInPlaceFasterRight
# 17 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	waitmovement 0
# 18 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	playmoncry SPECIES_LAPRAS, CRY_MODE_WEAK
# 19 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	waitmoncry
# 20 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	msgbox FourIsland_IcefallCave_Back_EventScript_Scene_Text_1
# 21 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	msgbox FourIsland_IcefallCave_Back_EventScript_Scene_Text_2
# 22 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	closemessage
# 23 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	setvar VAR_RESULT, 0
FourIsland_IcefallCave_Back_EventScript_Scene_2:
# 24 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	compare VAR_RESULT, 2
	goto_if_ne FourIsland_IcefallCave_Back_EventScript_Scene_3
# 44 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	delay 60
# 45 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	msgbox FourIsland_IcefallCave_Back_EventScript_Scene_Text_8
# 46 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	closemessage
# 47 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	delay 90
# 48 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	applymovement LOCALID_ICEFALL_LAPRAS, Common_Movement_FacePlayer
# 49 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	waitmovement 0
# 50 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	delay 40
# 51 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	playmoncry SPECIES_LAPRAS, CRY_MODE_NORMAL
# 52 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	waitmoncry
# 53 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	applymovement LOCALID_ICEFALL_LAPRAS, FourIsland_IcefallCave_Back_Movement_Nearer
# 54 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	waitmovement 0
# 55 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	msgbox FourIsland_IcefallCave_Back_EventScript_Scene_Text_9
# 56 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	msgbox FourIsland_IcefallCave_Back_EventScript_Scene_Text_10
# 57 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	closemessage
# 58 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	playse SE_M_EARTHQUAKE
# 59 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	setvar VAR_0x8004, 2
# 60 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	setvar VAR_0x8005, 3
# 61 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	setvar VAR_0x8006, 16
# 62 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	setvar VAR_0x8007, 4
# 63 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	special ShakeCamera
# 64 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	waitstate
# 65 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	applymovement LOCALID_ICEFALL_LORELEI, Common_Movement_FacePlayer
# 66 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	waitmovement 0
# 67 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	msgbox FourIsland_IcefallCave_Back_EventScript_Scene_Text_11
# 68 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	closemessage
# 69 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	playse SE_M_WATERFALL
# 70 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	fadescreen FADE_TO_BLACK
# 71 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	msgbox FourIsland_IcefallCave_Back_EventScript_Scene_Text_12
# 72 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	closemessage
# 73 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	setvar VAR_SEVII_FOUR, SEVII_FOUR_LAPRAS_OUT
# 74 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	warpsilent MAP_FOUR_ISLAND, 38, 13
# 75 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	waitstate
# 76 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	releaseall
	end

FourIsland_IcefallCave_Back_EventScript_Scene_3:
# 25 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	dynmultichoice 0, 0, TRUE, 4, 0, DYN_MULTICHOICE_CB_NONE, FourIsland_IcefallCave_Back_EventScript_Scene_Text_3, FourIsland_IcefallCave_Back_EventScript_Scene_Text_4, FourIsland_IcefallCave_Back_EventScript_Scene_Text_5
# 26 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	switch VAR_RESULT
# 27 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	case 0, FourIsland_IcefallCave_Back_EventScript_Scene_7
# 33 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	case 1, FourIsland_IcefallCave_Back_EventScript_Scene_8
# 39 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	case 2, FourIsland_IcefallCave_Back_EventScript_Scene_9
FourIsland_IcefallCave_Back_EventScript_Scene_5:
# 42 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	closemessage
	goto FourIsland_IcefallCave_Back_EventScript_Scene_2

FourIsland_IcefallCave_Back_EventScript_Scene_7:
# 28 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	playmoncry SPECIES_LAPRAS, CRY_MODE_WEAK
# 29 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	waitmoncry
# 30 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	applymovement LOCALID_ICEFALL_LAPRAS, FourIsland_IcefallCave_Back_Movement_Flinch
# 31 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	waitmovement 0
# 32 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	msgbox FourIsland_IcefallCave_Back_EventScript_Scene_Text_6
	goto FourIsland_IcefallCave_Back_EventScript_Scene_5

FourIsland_IcefallCave_Back_EventScript_Scene_8:
# 34 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	playmoncry SPECIES_LAPRAS, CRY_MODE_WEAK
# 35 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	waitmoncry
# 36 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	applymovement LOCALID_ICEFALL_LAPRAS, FourIsland_IcefallCave_Back_Movement_Flinch
# 37 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	waitmovement 0
# 38 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	msgbox FourIsland_IcefallCave_Back_EventScript_Scene_Text_7
	goto FourIsland_IcefallCave_Back_EventScript_Scene_5

FourIsland_IcefallCave_Back_EventScript_Scene_9:
# 40 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	setvar VAR_RESULT, 2
	goto FourIsland_IcefallCave_Back_EventScript_Scene_5


# 80 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
FourIsland_IcefallCave_Back_Movement_Flinch:
# 81 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	walk_in_place_fast_up
# 82 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	walk_in_place_fast_up
	step_end

# 85 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
FourIsland_IcefallCave_Back_Movement_Nearer:
# 86 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	walk_slow_down
	step_end

FourIsland_IcefallCave_Back_EventScript_Scene_Text_0:
# 14 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	.string "Stop there, please. No nearer. And keep\n"
	.string "your voice down.\p"
	.string "I'm Lorelei. You're not one of the ice\n"
	.string "cutters. Your boots are clean. Have\l"
	.string "they gone? Good.$"

FourIsland_IcefallCave_Back_EventScript_Scene_Text_1:
# 20 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	.string "This one is very young. The rest of her\n"
	.string "family went out to sea when the sawing\l"
	.string "started, and she hid.\p"
	.string "She won't go into that water, and she's\n"
	.string "right not to. It's too warm. But she\l"
	.string "won't come with me either. She's heard\l"
	.string "nothing but men shouting for three\l"
	.string "days.$"

FourIsland_IcefallCave_Back_EventScript_Scene_Text_2:
# 21 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	.string "The roof is going. I should say we have\n"
	.string "five minutes. I have tried everything\l"
	.string "that I know.\p"
	.string "What would you do?$"

FourIsland_IcefallCave_Back_EventScript_Scene_Text_3:
# 25 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	.string "Call to her$"

FourIsland_IcefallCave_Back_EventScript_Scene_Text_4:
# 25 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	.string "Give her a push$"

FourIsland_IcefallCave_Back_EventScript_Scene_Text_5:
# 25 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	.string "Sit down and wait$"

FourIsland_IcefallCave_Back_EventScript_Scene_Text_6:
# 32 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	.string "She's had enough of voices. Look, she's\n"
	.string "shaking. Something quieter.$"

FourIsland_IcefallCave_Back_EventScript_Scene_Text_7:
# 38 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	.string "She weighs more than both of us, young\n"
	.string "as she is. And I wouldn't care to be\l"
	.string "pushed, would you?$"

FourIsland_IcefallCave_Back_EventScript_Scene_Text_8:
# 45 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	.string "{PLAYER} sat down on the ice, and\n"
	.string "didn't say anything at all.$"

FourIsland_IcefallCave_Back_EventScript_Scene_Text_9:
# 55 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	.string "Lapras: Kyuu?$"

FourIsland_IcefallCave_Back_EventScript_Scene_Text_10:
# 56 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	.string "Well. I talked to her for a day and a\n"
	.string "half, and you've managed it by shutting\l"
	.string "up.\p"
	.string "I shall have to think about that.$"

FourIsland_IcefallCave_Back_EventScript_Scene_Text_11:
# 67 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	.string "That's our five minutes. Take her other\n"
	.string "side. Don't run, and don't let her see\l"
	.string "that you want to!$"

FourIsland_IcefallCave_Back_EventScript_Scene_Text_12:
# 71 "data/maps/FourIsland_IcefallCave_Back/scripts.pory"
	.string "Behind them the ice came down, and the\n"
	.string "sea came up after it.\p"
	.string "They went up the ladders with the water\n"
	.string "at their heels: Lorelei in front, the\l"
	.string "Lapras in the middle, and {PLAYER}\l"
	.string "last of all.$"
