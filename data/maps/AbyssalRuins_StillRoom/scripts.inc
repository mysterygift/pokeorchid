AbyssalRuins_StillRoom_MapScripts::
# 3 "data/maps/AbyssalRuins_StillRoom/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, AbyssalRuins_StillRoom_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

AbyssalRuins_StillRoom_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/AbyssalRuins_StillRoom/scripts.pory"
	callnative AbyssalRuins_Scatter
# 5 "data/maps/AbyssalRuins_StillRoom/scripts.pory"
	goto_if_unset FLAG_RUINS_LAMP_STILL, AbyssalRuins_StillRoom_MapScripts_MAP_SCRIPT_ON_TRANSITION_2
AbyssalRuins_StillRoom_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 8 "data/maps/AbyssalRuins_StillRoom/scripts.pory"
	goto_if_unset FLAG_RUINS_LAMP_STILL, AbyssalRuins_StillRoom_MapScripts_MAP_SCRIPT_ON_TRANSITION_4
# 8 "data/maps/AbyssalRuins_StillRoom/scripts.pory"
	goto_if_set FLAG_ITEM_ABYSSAL_RUINS_SPOOKY_PLATE, AbyssalRuins_StillRoom_MapScripts_MAP_SCRIPT_ON_TRANSITION_4
	return

AbyssalRuins_StillRoom_MapScripts_MAP_SCRIPT_ON_TRANSITION_2:
# 6 "data/maps/AbyssalRuins_StillRoom/scripts.pory"
	setflag FLAG_TEMP_1
	goto AbyssalRuins_StillRoom_MapScripts_MAP_SCRIPT_ON_TRANSITION_1

AbyssalRuins_StillRoom_MapScripts_MAP_SCRIPT_ON_TRANSITION_4:
# 9 "data/maps/AbyssalRuins_StillRoom/scripts.pory"
	setflag FLAG_TEMP_2
	return


AbyssalRuins_StillRoom_EventScript_Plaque::
# 15 "data/maps/AbyssalRuins_StillRoom/scripts.pory"
	lockall
# 16 "data/maps/AbyssalRuins_StillRoom/scripts.pory"
	msgbox AbyssalRuins_StillRoom_EventScript_Plaque_Text_0
# 17 "data/maps/AbyssalRuins_StillRoom/scripts.pory"
	braillemsgbox AbyssalRuins_Braille_Still
# 18 "data/maps/AbyssalRuins_StillRoom/scripts.pory"
	releaseall
	return


AbyssalRuins_StillRoom_EventScript_Wake::
# 22 "data/maps/AbyssalRuins_StillRoom/scripts.pory"
	lockall
# 23 "data/maps/AbyssalRuins_StillRoom/scripts.pory"
	playse SE_M_HEAL_BELL
# 24 "data/maps/AbyssalRuins_StillRoom/scripts.pory"
	msgbox AbyssalRuins_StillRoom_EventScript_Wake_Text_0
# 25 "data/maps/AbyssalRuins_StillRoom/scripts.pory"
	closemessage
# 26 "data/maps/AbyssalRuins_StillRoom/scripts.pory"
	setflag FLAG_RUINS_LAMP_STILL
# 27 "data/maps/AbyssalRuins_StillRoom/scripts.pory"
	clearflag FLAG_TEMP_1
# 28 "data/maps/AbyssalRuins_StillRoom/scripts.pory"
	addobject LOCALID_RUINS_STILL_LAMP
# 29 "data/maps/AbyssalRuins_StillRoom/scripts.pory"
	goto_if_unset FLAG_ITEM_ABYSSAL_RUINS_SPOOKY_PLATE, AbyssalRuins_StillRoom_EventScript_Wake_2
AbyssalRuins_StillRoom_EventScript_Wake_1:
# 34 "data/maps/AbyssalRuins_StillRoom/scripts.pory"
	call AbyssalRuins_EventScript_LampLit
# 35 "data/maps/AbyssalRuins_StillRoom/scripts.pory"
	releaseall
	return

AbyssalRuins_StillRoom_EventScript_Wake_2:
# 30 "data/maps/AbyssalRuins_StillRoom/scripts.pory"
	clearflag FLAG_TEMP_2
# 31 "data/maps/AbyssalRuins_StillRoom/scripts.pory"
	addobject LOCALID_RUINS_STILL_PLATE
# 32 "data/maps/AbyssalRuins_StillRoom/scripts.pory"
	msgbox AbyssalRuins_StillRoom_EventScript_Wake_Text_1
	goto AbyssalRuins_StillRoom_EventScript_Wake_1


AbyssalRuins_StillRoom_EventScript_SpookyPlate::
# 39 "data/maps/AbyssalRuins_StillRoom/scripts.pory"
	finditem ITEM_SPOOKY_PLATE
# 40 "data/maps/AbyssalRuins_StillRoom/scripts.pory"
	compare VAR_0x8007, TRUE
	goto_if_eq AbyssalRuins_StillRoom_EventScript_SpookyPlate_1
	return

AbyssalRuins_StillRoom_EventScript_SpookyPlate_1:
# 41 "data/maps/AbyssalRuins_StillRoom/scripts.pory"
	setflag FLAG_ITEM_ABYSSAL_RUINS_SPOOKY_PLATE
	return


# 45 "data/maps/AbyssalRuins_StillRoom/scripts.pory"

# 46 "data/maps/AbyssalRuins_StillRoom/scripts.pory"
AbyssalRuins_Braille_Still:
# 47 "data/maps/AbyssalRuins_StillRoom/scripts.pory"
	brailleformat 0, 0, 0, 0, 0, 0
# 48 "data/maps/AbyssalRuins_StillRoom/scripts.pory"
	.braille "BE STILL.\n"
# 49 "data/maps/AbyssalRuins_StillRoom/scripts.pory"
	.braille "THE ROOM\n"
# 50 "data/maps/AbyssalRuins_StillRoom/scripts.pory"
	.braille "IS LISTENING.$"

AbyssalRuins_StillRoom_EventScript_Plaque_Text_0:
# 16 "data/maps/AbyssalRuins_StillRoom/scripts.pory"
	.string "There's writing on the stone, in raised\n"
	.string "dots.$"

AbyssalRuins_StillRoom_EventScript_Wake_Text_0:
# 24 "data/maps/AbyssalRuins_StillRoom/scripts.pory"
	.string "The ring under your feet hums. A lamp in\n"
	.string "the wall wakes.$"

AbyssalRuins_StillRoom_EventScript_Wake_Text_1:
# 32 "data/maps/AbyssalRuins_StillRoom/scripts.pory"
	.string "Something rises out of the floor.$"
