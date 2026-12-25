AbyssalRuins_RubbleHall_MapScripts::
# 3 "data/maps/AbyssalRuins_RubbleHall/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, AbyssalRuins_RubbleHall_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

AbyssalRuins_RubbleHall_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/AbyssalRuins_RubbleHall/scripts.pory"
	callnative AbyssalRuins_Scatter
# 5 "data/maps/AbyssalRuins_RubbleHall/scripts.pory"
	goto_if_set FLAG_RUINS_LAMP_RUBBLE, AbyssalRuins_RubbleHall_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
# 8 "data/maps/AbyssalRuins_RubbleHall/scripts.pory"
	setflag FLAG_TEMP_1
	return

AbyssalRuins_RubbleHall_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 6 "data/maps/AbyssalRuins_RubbleHall/scripts.pory"
	setflag FLAG_TEMP_13
	return


AbyssalRuins_RubbleHall_EventScript_Plaque::
# 14 "data/maps/AbyssalRuins_RubbleHall/scripts.pory"
	lockall
# 15 "data/maps/AbyssalRuins_RubbleHall/scripts.pory"
	msgbox AbyssalRuins_RubbleHall_EventScript_Plaque_Text_0
# 16 "data/maps/AbyssalRuins_RubbleHall/scripts.pory"
	braillemsgbox AbyssalRuins_Braille_Rubble
# 17 "data/maps/AbyssalRuins_RubbleHall/scripts.pory"
	releaseall
	return


AbyssalRuins_RubbleHall_EventScript_Stone::
# 22 "data/maps/AbyssalRuins_RubbleHall/scripts.pory"
	lockall
# 23 "data/maps/AbyssalRuins_RubbleHall/scripts.pory"
	checkfieldmove FIELD_MOVE_ROCK_SMASH, TRUE
# 24 "data/maps/AbyssalRuins_RubbleHall/scripts.pory"
	compare VAR_RESULT, PARTY_SIZE
	goto_if_eq AbyssalRuins_RubbleHall_EventScript_Stone_2
AbyssalRuins_RubbleHall_EventScript_Stone_1:
# 27 "data/maps/AbyssalRuins_RubbleHall/scripts.pory"
	setfieldeffectargument 0, VAR_RESULT
# 28 "data/maps/AbyssalRuins_RubbleHall/scripts.pory"
	bufferpartymonnick STR_VAR_1, VAR_RESULT
# 29 "data/maps/AbyssalRuins_RubbleHall/scripts.pory"
	buffermovename STR_VAR_2, MOVE_ROCK_SMASH
# 30 "data/maps/AbyssalRuins_RubbleHall/scripts.pory"
	msgbox AbyssalRuins_RubbleHall_EventScript_Stone_Text_0, MSGBOX_YESNO
# 31 "data/maps/AbyssalRuins_RubbleHall/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq AbyssalRuins_RubbleHall_EventScript_Stone_5
AbyssalRuins_RubbleHall_EventScript_Stone_4:
# 34 "data/maps/AbyssalRuins_RubbleHall/scripts.pory"
	msgbox AbyssalRuins_RubbleHall_EventScript_Stone_Text_1
# 35 "data/maps/AbyssalRuins_RubbleHall/scripts.pory"
	closemessage
# 36 "data/maps/AbyssalRuins_RubbleHall/scripts.pory"
	setfieldeffectargument 3, 0
# 37 "data/maps/AbyssalRuins_RubbleHall/scripts.pory"
	dofieldeffect FLDEFF_USE_ROCK_SMASH
# 38 "data/maps/AbyssalRuins_RubbleHall/scripts.pory"
	waitstate
# 39 "data/maps/AbyssalRuins_RubbleHall/scripts.pory"
	applymovement VAR_LAST_TALKED, AbyssalRuins_Movement_SmashRock
# 40 "data/maps/AbyssalRuins_RubbleHall/scripts.pory"
	waitmovement 0
# 41 "data/maps/AbyssalRuins_RubbleHall/scripts.pory"
	removeobject VAR_LAST_TALKED
# 42 "data/maps/AbyssalRuins_RubbleHall/scripts.pory"
	clearflag FLAG_TEMP_1
# 43 "data/maps/AbyssalRuins_RubbleHall/scripts.pory"
	addobject LOCALID_RUINS_RUBBLE_LAMP
# 44 "data/maps/AbyssalRuins_RubbleHall/scripts.pory"
	msgbox AbyssalRuins_RubbleHall_EventScript_Stone_Text_2
# 45 "data/maps/AbyssalRuins_RubbleHall/scripts.pory"
	setflag FLAG_RUINS_LAMP_RUBBLE
# 46 "data/maps/AbyssalRuins_RubbleHall/scripts.pory"
	call AbyssalRuins_EventScript_LampLit
# 47 "data/maps/AbyssalRuins_RubbleHall/scripts.pory"
	releaseall
	return

AbyssalRuins_RubbleHall_EventScript_Stone_2:
# 25 "data/maps/AbyssalRuins_RubbleHall/scripts.pory"
	goto EventScript_CantSmashRock
	goto AbyssalRuins_RubbleHall_EventScript_Stone_1

AbyssalRuins_RubbleHall_EventScript_Stone_5:
# 32 "data/maps/AbyssalRuins_RubbleHall/scripts.pory"
	goto EventScript_CancelSmash
	goto AbyssalRuins_RubbleHall_EventScript_Stone_4


# 50 "data/maps/AbyssalRuins_RubbleHall/scripts.pory"
AbyssalRuins_Movement_SmashRock:
# 51 "data/maps/AbyssalRuins_RubbleHall/scripts.pory"
	rock_smash_break
	step_end

# 54 "data/maps/AbyssalRuins_RubbleHall/scripts.pory"

# 55 "data/maps/AbyssalRuins_RubbleHall/scripts.pory"
AbyssalRuins_Braille_Rubble:
# 56 "data/maps/AbyssalRuins_RubbleHall/scripts.pory"
	brailleformat 0, 0, 0, 0, 0, 0
# 57 "data/maps/AbyssalRuins_RubbleHall/scripts.pory"
	.braille "BREAK THE\n"
# 58 "data/maps/AbyssalRuins_RubbleHall/scripts.pory"
	.braille "THIRD STONE\n"
# 59 "data/maps/AbyssalRuins_RubbleHall/scripts.pory"
	.braille "FROM THE\n"
# 60 "data/maps/AbyssalRuins_RubbleHall/scripts.pory"
	.braille "DOOR.$"

AbyssalRuins_RubbleHall_EventScript_Plaque_Text_0:
# 15 "data/maps/AbyssalRuins_RubbleHall/scripts.pory"
	.string "There's writing on the stone, in raised\n"
	.string "dots.$"

AbyssalRuins_RubbleHall_EventScript_Stone_Text_0:
# 30 "data/maps/AbyssalRuins_RubbleHall/scripts.pory"
	.string "This rock appears to be breakable.\n"
	.string "Would you like to use Rock Smash?$"

AbyssalRuins_RubbleHall_EventScript_Stone_Text_1:
# 34 "data/maps/AbyssalRuins_RubbleHall/scripts.pory"
	.string "{STR_VAR_1} used {STR_VAR_2}!$"

AbyssalRuins_RubbleHall_EventScript_Stone_Text_2:
# 44 "data/maps/AbyssalRuins_RubbleHall/scripts.pory"
	.string "The old lamp flickers, then burns blue.$"
