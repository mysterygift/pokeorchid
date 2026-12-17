FerrumShrine_Room1_MapScripts::
# 2 "data/maps/FerrumShrine_Room1/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, FerrumShrine_Room1_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 6 "data/maps/FerrumShrine_Room1/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, FerrumShrine_Room1_MapScripts_MAP_SCRIPT_ON_LOAD
	.byte 0

FerrumShrine_Room1_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/FerrumShrine_Room1/scripts.pory"
	call FerrumShrine_EventScript_OnTransition
	end

FerrumShrine_Room1_MapScripts_MAP_SCRIPT_ON_LOAD:
# 7 "data/maps/FerrumShrine_Room1/scripts.pory"
	call FerrumShrine_EventScript_OnLoad
	end


FerrumShrine_EventScript_Boulder::
# 15 "data/maps/FerrumShrine_Room1/scripts.pory"
	lock
# 16 "data/maps/FerrumShrine_Room1/scripts.pory"
	special FerrumShrine_PushBoulder
# 17 "data/maps/FerrumShrine_Room1/scripts.pory"
	waitstate
# 18 "data/maps/FerrumShrine_Room1/scripts.pory"
	switch VAR_RESULT
# 19 "data/maps/FerrumShrine_Room1/scripts.pory"
	case 0, FerrumShrine_EventScript_Boulder_3
# 21 "data/maps/FerrumShrine_Room1/scripts.pory"
	case 2, FerrumShrine_EventScript_Boulder_4
FerrumShrine_EventScript_Boulder_1:
# 25 "data/maps/FerrumShrine_Room1/scripts.pory"
	release
	return

FerrumShrine_EventScript_Boulder_3:
# 20 "data/maps/FerrumShrine_Room1/scripts.pory"
	msgbox FerrumShrine_EventScript_Boulder_Text_0
	goto FerrumShrine_EventScript_Boulder_1

FerrumShrine_EventScript_Boulder_4:
# 22 "data/maps/FerrumShrine_Room1/scripts.pory"
	removeobject VAR_LAST_TALKED
# 23 "data/maps/FerrumShrine_Room1/scripts.pory"
	playse SE_M_ROCK_THROW
	goto FerrumShrine_EventScript_Boulder_1


FerrumShrine_EventScript_OnLoad::
# 30 "data/maps/FerrumShrine_Room1/scripts.pory"
	special FerrumShrine_FillChasms
	return


FerrumShrine_EventScript_OnTransition::
# 35 "data/maps/FerrumShrine_Room1/scripts.pory"
	specialvar VAR_RESULT, FerrumShrine_GetBridge
# 36 "data/maps/FerrumShrine_Room1/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_ne FerrumShrine_EventScript_OnTransition_2
FerrumShrine_EventScript_OnTransition_1:
	return

FerrumShrine_EventScript_OnTransition_2:
# 37 "data/maps/FerrumShrine_Room1/scripts.pory"
	setflag FLAG_TEMP_11
# 38 "data/maps/FerrumShrine_Room1/scripts.pory"
	setflag FLAG_TEMP_12
# 39 "data/maps/FerrumShrine_Room1/scripts.pory"
	setflag FLAG_TEMP_13
	goto FerrumShrine_EventScript_OnTransition_1


FerrumShrine_EventScript_Across::
# 45 "data/maps/FerrumShrine_Room1/scripts.pory"
	special FerrumShrine_KeepBridge
# 46 "data/maps/FerrumShrine_Room1/scripts.pory"
	setvar VAR_TEMP_4, 1
	end


FerrumShrine_Room1_EventScript_Torvald::
# 51 "data/maps/FerrumShrine_Room1/scripts.pory"
	trainerbattle_single TRAINER_TORVALD, FerrumShrine_Room1_Text_TorvaldIntro, FerrumShrine_Room1_Text_TorvaldDefeat
# 52 "data/maps/FerrumShrine_Room1/scripts.pory"
	msgbox FerrumShrine_Room1_Text_TorvaldPost, MSGBOX_AUTOCLOSE
	return


FerrumShrine_EventScript_Boulder_Text_0:
# 20 "data/maps/FerrumShrine_Room1/scripts.pory"
	.string "It's solid iron, and it won't budge that\n"
	.string "way.$"

FerrumShrine_Room1_Text_TorvaldIntro::
# 55 "data/maps/FerrumShrine_Room1/scripts.pory"
	.string "You crossed it. Most turn back,\n"
	.string "Outsider. Come and be hit!$"

FerrumShrine_Room1_Text_TorvaldDefeat::
# 59 "data/maps/FerrumShrine_Room1/scripts.pory"
	.string "Hit harder than I hit.$"

FerrumShrine_Room1_Text_TorvaldPost::
# 63 "data/maps/FerrumShrine_Room1/scripts.pory"
	.string "I came in with nothing but my Pokémon.\n"
	.string "That's the rule here. Iron doesn't care\l"
	.string "what you own.$"
