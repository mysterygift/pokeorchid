AbandonedManor_Study_MapScripts::
# 2 "data/maps/AbandonedManor_Study/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, AbandonedManor_Study_MapScripts_MAP_SCRIPT_ON_LOAD
	.byte 0

AbandonedManor_Study_MapScripts_MAP_SCRIPT_ON_LOAD:
# 3 "data/maps/AbandonedManor_Study/scripts.pory"
	goto_if_unset FLAG_CAUGHT_ROTOM, AbandonedManor_Study_MapScripts_MAP_SCRIPT_ON_LOAD_2
	return

AbandonedManor_Study_MapScripts_MAP_SCRIPT_ON_LOAD_1:
# 4 "data/maps/AbandonedManor_Study/scripts.pory"
	specialvar VAR_RESULT, IsRotomNight
# 5 "data/maps/AbandonedManor_Study/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq AbandonedManor_Study_MapScripts_MAP_SCRIPT_ON_LOAD_5
	return

AbandonedManor_Study_MapScripts_MAP_SCRIPT_ON_LOAD_2:
# 3 "data/maps/AbandonedManor_Study/scripts.pory"
	goto_if_unset FLAG_TEMP_11, AbandonedManor_Study_MapScripts_MAP_SCRIPT_ON_LOAD_1
	return

AbandonedManor_Study_MapScripts_MAP_SCRIPT_ON_LOAD_5:
# 6 "data/maps/AbandonedManor_Study/scripts.pory"
	setmetatile 5, 2, METATILE_AbandonedManor_Study_TV_On, TRUE
	return


AbandonedManor_Study_EventScript_TV::
# 15 "data/maps/AbandonedManor_Study/scripts.pory"
	lockall
# 16 "data/maps/AbandonedManor_Study/scripts.pory"
	goto_if_set FLAG_CAUGHT_ROTOM, AbandonedManor_Study_EventScript_TV_2
# 32 "data/maps/AbandonedManor_Study/scripts.pory"
	specialvar VAR_RESULT, IsRotomNight
# 33 "data/maps/AbandonedManor_Study/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq AbandonedManor_Study_EventScript_TV_5
# 33 "data/maps/AbandonedManor_Study/scripts.pory"
	goto_if_set FLAG_TEMP_11, AbandonedManor_Study_EventScript_TV_5
# 38 "data/maps/AbandonedManor_Study/scripts.pory"
	setmetatile 5, 2, METATILE_AbandonedManor_Study_TV_On, TRUE
# 39 "data/maps/AbandonedManor_Study/scripts.pory"
	special DrawWholeMapView
# 40 "data/maps/AbandonedManor_Study/scripts.pory"
	playse SE_M_THUNDER_WAVE
# 41 "data/maps/AbandonedManor_Study/scripts.pory"
	msgbox AbandonedManor_Study_EventScript_TV_Text_2, MSGBOX_DEFAULT
# 42 "data/maps/AbandonedManor_Study/scripts.pory"
	closemessage
# 43 "data/maps/AbandonedManor_Study/scripts.pory"
	playmoncry SPECIES_ROTOM, CRY_MODE_ENCOUNTER
# 44 "data/maps/AbandonedManor_Study/scripts.pory"
	delay 40
# 45 "data/maps/AbandonedManor_Study/scripts.pory"
	waitmoncry
# 46 "data/maps/AbandonedManor_Study/scripts.pory"
	setflag FLAG_TEMP_11
# 47 "data/maps/AbandonedManor_Study/scripts.pory"
	setwildbattle SPECIES_ROTOM, 32
# 48 "data/maps/AbandonedManor_Study/scripts.pory"
	dowildbattle
# 49 "data/maps/AbandonedManor_Study/scripts.pory"
	specialvar VAR_RESULT, GetBattleOutcome
# 50 "data/maps/AbandonedManor_Study/scripts.pory"
	compare VAR_RESULT, B_OUTCOME_CAUGHT
	goto_if_eq AbandonedManor_Study_EventScript_TV_14
AbandonedManor_Study_EventScript_TV_13:
# 53 "data/maps/AbandonedManor_Study/scripts.pory"
	setmetatile 5, 2, METATILE_AbandonedManor_Study_TV_Off, TRUE
# 54 "data/maps/AbandonedManor_Study/scripts.pory"
	special DrawWholeMapView
# 55 "data/maps/AbandonedManor_Study/scripts.pory"
	goto_if_unset FLAG_CAUGHT_ROTOM, AbandonedManor_Study_EventScript_TV_19
AbandonedManor_Study_EventScript_TV_18:
# 58 "data/maps/AbandonedManor_Study/scripts.pory"
	releaseall
	return

AbandonedManor_Study_EventScript_TV_2:
# 17 "data/maps/AbandonedManor_Study/scripts.pory"
	specialvar VAR_RESULT, IsRotomInParty
# 18 "data/maps/AbandonedManor_Study/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq AbandonedManor_Study_EventScript_TV_10
# 27 "data/maps/AbandonedManor_Study/scripts.pory"
	msgbox AbandonedManor_Study_EventScript_TV_Text_1, MSGBOX_DEFAULT
AbandonedManor_Study_EventScript_TV_9:
# 29 "data/maps/AbandonedManor_Study/scripts.pory"
	releaseall
	end

AbandonedManor_Study_EventScript_TV_5:
# 34 "data/maps/AbandonedManor_Study/scripts.pory"
	msgbox AbandonedManor_Study_EventScript_TV_Text_1, MSGBOX_DEFAULT
# 35 "data/maps/AbandonedManor_Study/scripts.pory"
	releaseall
	end

AbandonedManor_Study_EventScript_TV_10:
# 19 "data/maps/AbandonedManor_Study/scripts.pory"
	msgbox AbandonedManor_Study_EventScript_TV_Text_0, MSGBOX_YESNO
# 20 "data/maps/AbandonedManor_Study/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq AbandonedManor_Study_EventScript_TV_16
	goto AbandonedManor_Study_EventScript_TV_9

AbandonedManor_Study_EventScript_TV_14:
# 51 "data/maps/AbandonedManor_Study/scripts.pory"
	setflag FLAG_CAUGHT_ROTOM
	goto AbandonedManor_Study_EventScript_TV_13

AbandonedManor_Study_EventScript_TV_16:
# 21 "data/maps/AbandonedManor_Study/scripts.pory"
	closemessage
# 22 "data/maps/AbandonedManor_Study/scripts.pory"
	setvar VAR_0x8004, 0
# 23 "data/maps/AbandonedManor_Study/scripts.pory"
	special ChooseRotomForAppliance
# 24 "data/maps/AbandonedManor_Study/scripts.pory"
	waitstate
	goto AbandonedManor_Study_EventScript_TV_9

AbandonedManor_Study_EventScript_TV_19:
# 56 "data/maps/AbandonedManor_Study/scripts.pory"
	msgbox AbandonedManor_Study_EventScript_TV_Text_3, MSGBOX_DEFAULT
	goto AbandonedManor_Study_EventScript_TV_18


AbandonedManor_Study_EventScript_Log::
# 62 "data/maps/AbandonedManor_Study/scripts.pory"
	msgbox AbandonedManor_Study_EventScript_Log_Text_0, MSGBOX_SIGN
	return


AbandonedManor_Study_EventScript_Chair::
# 66 "data/maps/AbandonedManor_Study/scripts.pory"
	msgbox AbandonedManor_Study_EventScript_Chair_Text_0, MSGBOX_SIGN
	return


AbandonedManor_Study_EventScript_Shelves::
# 70 "data/maps/AbandonedManor_Study/scripts.pory"
	msgbox AbandonedManor_Study_EventScript_Shelves_Text_0, MSGBOX_SIGN
	return


AbandonedManor_Study_EventScript_TV_Text_0:
# 19 "data/maps/AbandonedManor_Study/scripts.pory"
	.string "Rotom is staring at the television. Call\n"
	.string "it out of whatever it's in?$"

AbandonedManor_Study_EventScript_TV_Text_1:
# 27 "data/maps/AbandonedManor_Study/scripts.pory"
	.string "An old television. It isn't plugged in.$"

AbandonedManor_Study_EventScript_TV_Text_2:
# 41 "data/maps/AbandonedManor_Study/scripts.pory"
	.string "The television isn't plugged in. It's on.\p"
	.string "Something in the picture turns round.$"

AbandonedManor_Study_EventScript_TV_Text_3:
# 56 "data/maps/AbandonedManor_Study/scripts.pory"
	.string "The picture shrinks to a dot and goes\n"
	.string "out.$"

AbandonedManor_Study_EventScript_Log_Text_0:
# 62 "data/maps/AbandonedManor_Study/scripts.pory"
	.string "A notebook, in a careful hand.\p"
	.string "“The set came on again after dark.\n"
	.string "Thursday, as always. I pulled the plug\l"
	.string "out in the spring.”$"

AbandonedManor_Study_EventScript_Chair_Text_0:
# 66 "data/maps/AbandonedManor_Study/scripts.pory"
	.string "The chairs have been turned away from\n"
	.string "the television.$"

AbandonedManor_Study_EventScript_Shelves_Text_0:
# 70 "data/maps/AbandonedManor_Study/scripts.pory"
	.string "Manuals for a fridge, an oven, a washing\n"
	.string "machine, a fan and a lawnmower.\l"
	.string "Somebody's underlined every mention of\l"
	.string "a noise.$"
