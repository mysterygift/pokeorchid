AbyssalRuins_Altar_MapScripts::
# 4 "data/maps/AbyssalRuins_Altar/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, AbyssalRuins_Altar_MapScripts_MAP_SCRIPT_ON_LOAD
# 10 "data/maps/AbyssalRuins_Altar/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, AbyssalRuins_Altar_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

AbyssalRuins_Altar_MapScripts_MAP_SCRIPT_ON_LOAD:
# 5 "data/maps/AbyssalRuins_Altar/scripts.pory"
	goto_if_set FLAG_RUINS_ALTAR, AbyssalRuins_Altar_MapScripts_MAP_SCRIPT_ON_LOAD_1
	return

AbyssalRuins_Altar_MapScripts_MAP_SCRIPT_ON_LOAD_1:
# 6 "data/maps/AbyssalRuins_Altar/scripts.pory"
	setmetatile 11, 1, 0x20c, TRUE
# 7 "data/maps/AbyssalRuins_Altar/scripts.pory"
	setmetatile 11, 2, 0x26f, FALSE
	return

AbyssalRuins_Altar_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 11 "data/maps/AbyssalRuins_Altar/scripts.pory"
	callnative AbyssalRuins_Scatter
	return


AbyssalRuins_Altar_EventScript_PlaqueAltar::
# 16 "data/maps/AbyssalRuins_Altar/scripts.pory"
	lockall
# 17 "data/maps/AbyssalRuins_Altar/scripts.pory"
	msgbox AbyssalRuins_Altar_EventScript_PlaqueAltar_Text_0
# 18 "data/maps/AbyssalRuins_Altar/scripts.pory"
	braillemsgbox AbyssalRuins_Braille_Altar
# 19 "data/maps/AbyssalRuins_Altar/scripts.pory"
	goto_if_unset FLAG_RUINS_ALTAR, AbyssalRuins_Altar_EventScript_PlaqueAltar_2
AbyssalRuins_Altar_EventScript_PlaqueAltar_1:
# 36 "data/maps/AbyssalRuins_Altar/scripts.pory"
	releaseall
	return

AbyssalRuins_Altar_EventScript_PlaqueAltar_2:
# 20 "data/maps/AbyssalRuins_Altar/scripts.pory"
	checkitem ITEM_PEARL
# 21 "data/maps/AbyssalRuins_Altar/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq AbyssalRuins_Altar_EventScript_PlaqueAltar_4
# 24 "data/maps/AbyssalRuins_Altar/scripts.pory"
	msgbox AbyssalRuins_Altar_EventScript_PlaqueAltar_Text_2, MSGBOX_YESNO
# 25 "data/maps/AbyssalRuins_Altar/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq AbyssalRuins_Altar_EventScript_PlaqueAltar_7
	goto AbyssalRuins_Altar_EventScript_PlaqueAltar_1

AbyssalRuins_Altar_EventScript_PlaqueAltar_4:
# 22 "data/maps/AbyssalRuins_Altar/scripts.pory"
	msgbox AbyssalRuins_Altar_EventScript_PlaqueAltar_Text_1
	goto AbyssalRuins_Altar_EventScript_PlaqueAltar_1

AbyssalRuins_Altar_EventScript_PlaqueAltar_7:
# 26 "data/maps/AbyssalRuins_Altar/scripts.pory"
	removeitem ITEM_PEARL
# 27 "data/maps/AbyssalRuins_Altar/scripts.pory"
	msgbox AbyssalRuins_Altar_EventScript_PlaqueAltar_Text_3
# 28 "data/maps/AbyssalRuins_Altar/scripts.pory"
	closemessage
# 29 "data/maps/AbyssalRuins_Altar/scripts.pory"
	setflag FLAG_RUINS_ALTAR
# 30 "data/maps/AbyssalRuins_Altar/scripts.pory"
	setmetatile 11, 1, 0x20c, TRUE
# 31 "data/maps/AbyssalRuins_Altar/scripts.pory"
	setmetatile 11, 2, 0x26f, FALSE
# 32 "data/maps/AbyssalRuins_Altar/scripts.pory"
	special DrawWholeMapView
	goto AbyssalRuins_Altar_EventScript_PlaqueAltar_1


AbyssalRuins_Altar_EventScript_PlaqueCity::
# 40 "data/maps/AbyssalRuins_Altar/scripts.pory"
	lockall
# 41 "data/maps/AbyssalRuins_Altar/scripts.pory"
	msgbox AbyssalRuins_Altar_EventScript_PlaqueAltar_Text_0
# 42 "data/maps/AbyssalRuins_Altar/scripts.pory"
	braillemsgbox AbyssalRuins_Braille_City
# 43 "data/maps/AbyssalRuins_Altar/scripts.pory"
	releaseall
	return


AbyssalRuins_Altar_EventScript_Current::
# 47 "data/maps/AbyssalRuins_Altar/scripts.pory"
	lockall
# 48 "data/maps/AbyssalRuins_Altar/scripts.pory"
	msgbox AbyssalRuins_Altar_EventScript_Current_Text_0
# 49 "data/maps/AbyssalRuins_Altar/scripts.pory"
	closemessage
# 50 "data/maps/AbyssalRuins_Altar/scripts.pory"
	warpsilent MAP_ABYSSAL_RUINS_GATE_HALL, 9, 12
# 51 "data/maps/AbyssalRuins_Altar/scripts.pory"
	waitstate
# 52 "data/maps/AbyssalRuins_Altar/scripts.pory"
	releaseall
	return


# 55 "data/maps/AbyssalRuins_Altar/scripts.pory"

# 56 "data/maps/AbyssalRuins_Altar/scripts.pory"
AbyssalRuins_Braille_Altar:
# 57 "data/maps/AbyssalRuins_Altar/scripts.pory"
	brailleformat 0, 0, 0, 0, 0, 0
# 58 "data/maps/AbyssalRuins_Altar/scripts.pory"
	.braille "GIVE THE SEA\n"
# 59 "data/maps/AbyssalRuins_Altar/scripts.pory"
	.braille "A PEARL.\n"
# 60 "data/maps/AbyssalRuins_Altar/scripts.pory"
	.braille "THE SEA GIVES\n"
# 61 "data/maps/AbyssalRuins_Altar/scripts.pory"
	.braille "BACK.$"
# 62 "data/maps/AbyssalRuins_Altar/scripts.pory"
AbyssalRuins_Braille_City:
# 63 "data/maps/AbyssalRuins_Altar/scripts.pory"
	brailleformat 0, 0, 0, 0, 0, 0
# 64 "data/maps/AbyssalRuins_Altar/scripts.pory"
	.braille "WE GAVE OUR\n"
# 65 "data/maps/AbyssalRuins_Altar/scripts.pory"
	.braille "CITY TO THE\n"
# 66 "data/maps/AbyssalRuins_Altar/scripts.pory"
	.braille "SEA, SO THE\n"
# 67 "data/maps/AbyssalRuins_Altar/scripts.pory"
	.braille "SEA WOULD\n"
# 68 "data/maps/AbyssalRuins_Altar/scripts.pory"
	.braille "KEEP IT.$"

AbyssalRuins_Altar_EventScript_PlaqueAltar_Text_0:
# 17 "data/maps/AbyssalRuins_Altar/scripts.pory"
	.string "There's writing on the stone, in raised\n"
	.string "dots.$"

AbyssalRuins_Altar_EventScript_PlaqueAltar_Text_1:
# 22 "data/maps/AbyssalRuins_Altar/scripts.pory"
	.string "You don't have anything to give.$"

AbyssalRuins_Altar_EventScript_PlaqueAltar_Text_2:
# 24 "data/maps/AbyssalRuins_Altar/scripts.pory"
	.string "Give the sea a Pearl?$"

AbyssalRuins_Altar_EventScript_PlaqueAltar_Text_3:
# 27 "data/maps/AbyssalRuins_Altar/scripts.pory"
	.string "You placed the Pearl on the altar. The\n"
	.string "water stirs. The treasury door opens.$"

AbyssalRuins_Altar_EventScript_Current_Text_0:
# 48 "data/maps/AbyssalRuins_Altar/scripts.pory"
	.string "A strong current lifts you and carries\n"
	.string "you up!$"
