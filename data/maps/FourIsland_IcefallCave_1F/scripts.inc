FourIsland_IcefallCave_1F_MapScripts::
# 2 "data/maps/FourIsland_IcefallCave_1F/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, FourIsland_IcefallCave_1F_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

FourIsland_IcefallCave_1F_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/FourIsland_IcefallCave_1F/scripts.pory"
	goto_if_unset FLAG_SEVII_LEAGUE_SIGNED, FourIsland_IcefallCave_1F_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
# 3 "data/maps/FourIsland_IcefallCave_1F/scripts.pory"
	compare VAR_SEVII_FOUR, SEVII_FOUR_CAVE_CLEAR
	goto_if_ge FourIsland_IcefallCave_1F_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

FourIsland_IcefallCave_1F_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 4 "data/maps/FourIsland_IcefallCave_1F/scripts.pory"
	setflag FLAG_TEMP_11
	return


FourIsland_IcefallCave_1F_EventScript_Cutters::
# 11 "data/maps/FourIsland_IcefallCave_1F/scripts.pory"
	lockall
# 12 "data/maps/FourIsland_IcefallCave_1F/scripts.pory"
	applymovement LOCALID_ICEFALL_BARLOW, Common_Movement_FacePlayer
# 13 "data/maps/FourIsland_IcefallCave_1F/scripts.pory"
	applymovement LOCALID_ICEFALL_STIG, Common_Movement_FacePlayer
# 14 "data/maps/FourIsland_IcefallCave_1F/scripts.pory"
	waitmovement 0
# 15 "data/maps/FourIsland_IcefallCave_1F/scripts.pory"
	msgbox FourIsland_IcefallCave_1F_EventScript_Cutters_Text_0
# 16 "data/maps/FourIsland_IcefallCave_1F/scripts.pory"
	msgbox FourIsland_IcefallCave_1F_EventScript_Cutters_Text_1
# 17 "data/maps/FourIsland_IcefallCave_1F/scripts.pory"
	msgbox FourIsland_IcefallCave_1F_EventScript_Cutters_Text_2
# 18 "data/maps/FourIsland_IcefallCave_1F/scripts.pory"
	msgbox FourIsland_IcefallCave_1F_EventScript_Cutters_Text_3
# 19 "data/maps/FourIsland_IcefallCave_1F/scripts.pory"
	closemessage
# 20 "data/maps/FourIsland_IcefallCave_1F/scripts.pory"
	trainerbattle_no_intro TRAINER_STIG, FourIsland_IcefallCave_1F_Text_StigDefeat
# 21 "data/maps/FourIsland_IcefallCave_1F/scripts.pory"
	msgbox FourIsland_IcefallCave_1F_EventScript_Cutters_Text_4
# 22 "data/maps/FourIsland_IcefallCave_1F/scripts.pory"
	closemessage
# 23 "data/maps/FourIsland_IcefallCave_1F/scripts.pory"
	trainerbattle_no_intro TRAINER_BARLOW, FourIsland_IcefallCave_1F_Text_BarlowDefeat
# 24 "data/maps/FourIsland_IcefallCave_1F/scripts.pory"
	playse SE_M_ROCK_THROW
# 25 "data/maps/FourIsland_IcefallCave_1F/scripts.pory"
	setvar VAR_0x8004, 0
# 26 "data/maps/FourIsland_IcefallCave_1F/scripts.pory"
	setvar VAR_0x8005, 2
# 27 "data/maps/FourIsland_IcefallCave_1F/scripts.pory"
	setvar VAR_0x8006, 8
# 28 "data/maps/FourIsland_IcefallCave_1F/scripts.pory"
	setvar VAR_0x8007, 4
# 29 "data/maps/FourIsland_IcefallCave_1F/scripts.pory"
	special ShakeCamera
# 30 "data/maps/FourIsland_IcefallCave_1F/scripts.pory"
	waitstate
# 31 "data/maps/FourIsland_IcefallCave_1F/scripts.pory"
	msgbox FourIsland_IcefallCave_1F_EventScript_Cutters_Text_5
# 32 "data/maps/FourIsland_IcefallCave_1F/scripts.pory"
	msgbox FourIsland_IcefallCave_1F_EventScript_Cutters_Text_6
# 33 "data/maps/FourIsland_IcefallCave_1F/scripts.pory"
	closemessage
# 34 "data/maps/FourIsland_IcefallCave_1F/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 35 "data/maps/FourIsland_IcefallCave_1F/scripts.pory"
	playse SE_EXIT
# 36 "data/maps/FourIsland_IcefallCave_1F/scripts.pory"
	removeobject LOCALID_ICEFALL_BARLOW
# 37 "data/maps/FourIsland_IcefallCave_1F/scripts.pory"
	removeobject LOCALID_ICEFALL_STIG
# 38 "data/maps/FourIsland_IcefallCave_1F/scripts.pory"
	setflag FLAG_TEMP_11
# 39 "data/maps/FourIsland_IcefallCave_1F/scripts.pory"
	setvar VAR_SEVII_FOUR, SEVII_FOUR_CAVE_CLEAR
# 40 "data/maps/FourIsland_IcefallCave_1F/scripts.pory"
	delay 30
# 41 "data/maps/FourIsland_IcefallCave_1F/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 42 "data/maps/FourIsland_IcefallCave_1F/scripts.pory"
	releaseall
	end


FourIsland_IcefallCave_1F_EventScript_Cutters_Text_0:
# 15 "data/maps/FourIsland_IcefallCave_1F/scripts.pory"
	.string "Mind yourself, friend. This is a place of\n"
	.string "work. We're cutting ice for the hotels.\p"
	.string "It's the best ice there is. Forty\n"
	.string "thousand years old, and it goes in a\l"
	.string "glass of orange juice.$"

FourIsland_IcefallCave_1F_EventScript_Cutters_Text_1:
# 16 "data/maps/FourIsland_IcefallCave_1F/scripts.pory"
	.string "Tell them about the water, Barlow.$"

FourIsland_IcefallCave_1F_EventScript_Cutters_Text_2:
# 17 "data/maps/FourIsland_IcefallCave_1F/scripts.pory"
	.string "Nobody asked you about the water, Stig.\p"
	.string "All right, so it's coming up through the\n"
	.string "holes. It does that. We cut faster,\l"
	.string "that's all. Grand Table pays by the\l"
	.string "block.\p"
	.string "That Gym Leader's through there, and\n"
	.string "she's been very rude about it. Nobody's\l"
	.string "to go in until we've finished the order.$"

FourIsland_IcefallCave_1F_EventScript_Cutters_Text_3:
# 18 "data/maps/FourIsland_IcefallCave_1F/scripts.pory"
	.string "Unless you want to argue? We don't mind\n"
	.string "an argument. It warms you up.$"

FourIsland_IcefallCave_1F_EventScript_Cutters_Text_4:
# 21 "data/maps/FourIsland_IcefallCave_1F/scripts.pory"
	.string "My turn, then. I brought Magmortar\n"
	.string "along to dry my socks, but it does this\l"
	.string "as well!$"

FourIsland_IcefallCave_1F_EventScript_Cutters_Text_5:
# 31 "data/maps/FourIsland_IcefallCave_1F/scripts.pory"
	.string "Barlow… that wasn't us. That was the\n"
	.string "floor.$"

FourIsland_IcefallCave_1F_EventScript_Cutters_Text_6:
# 32 "data/maps/FourIsland_IcefallCave_1F/scripts.pory"
	.string "Right. Leave the saws. Leave the ice.\n"
	.string "Leave everything!\p"
	.string "She's still in there, you know. She\n"
	.string "wouldn't come out without some Lapras\l"
	.string "or other. You're the strong one, so you\l"
	.string "can go and tell her!$"

FourIsland_IcefallCave_1F_Text_StigDefeat::
# 46 "data/maps/FourIsland_IcefallCave_1F/scripts.pory"
	.string "Slipped up there.$"

FourIsland_IcefallCave_1F_Text_BarlowDefeat::
# 50 "data/maps/FourIsland_IcefallCave_1F/scripts.pory"
	.string "Put on ice. Typical.$"
