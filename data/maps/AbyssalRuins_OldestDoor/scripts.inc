AbyssalRuins_OldestDoor_MapScripts::
# 3 "data/maps/AbyssalRuins_OldestDoor/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, AbyssalRuins_OldestDoor_MapScripts_MAP_SCRIPT_ON_LOAD
# 9 "data/maps/AbyssalRuins_OldestDoor/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, AbyssalRuins_OldestDoor_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

AbyssalRuins_OldestDoor_MapScripts_MAP_SCRIPT_ON_LOAD:
# 4 "data/maps/AbyssalRuins_OldestDoor/scripts.pory"
	goto_if_set FLAG_RUINS_OLDEST_DOOR, AbyssalRuins_OldestDoor_MapScripts_MAP_SCRIPT_ON_LOAD_1
	return

AbyssalRuins_OldestDoor_MapScripts_MAP_SCRIPT_ON_LOAD_1:
# 5 "data/maps/AbyssalRuins_OldestDoor/scripts.pory"
	setmetatile 8, 1, 0x20c, TRUE
# 6 "data/maps/AbyssalRuins_OldestDoor/scripts.pory"
	setmetatile 8, 2, 0x26f, FALSE
	return

AbyssalRuins_OldestDoor_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 10 "data/maps/AbyssalRuins_OldestDoor/scripts.pory"
	callnative AbyssalRuins_Scatter
	return


AbyssalRuins_OldestDoor_EventScript_Plaque::
# 15 "data/maps/AbyssalRuins_OldestDoor/scripts.pory"
	lockall
# 16 "data/maps/AbyssalRuins_OldestDoor/scripts.pory"
	msgbox AbyssalRuins_OldestDoor_EventScript_Plaque_Text_0
# 17 "data/maps/AbyssalRuins_OldestDoor/scripts.pory"
	braillemsgbox AbyssalRuins_Braille_Oldest
# 18 "data/maps/AbyssalRuins_OldestDoor/scripts.pory"
	goto_if_unset FLAG_RUINS_OLDEST_DOOR, AbyssalRuins_OldestDoor_EventScript_Plaque_2
AbyssalRuins_OldestDoor_EventScript_Plaque_1:
# 32 "data/maps/AbyssalRuins_OldestDoor/scripts.pory"
	releaseall
	return

AbyssalRuins_OldestDoor_EventScript_Plaque_2:
# 19 "data/maps/AbyssalRuins_OldestDoor/scripts.pory"
	callnative AbyssalRuins_FossilMon
# 20 "data/maps/AbyssalRuins_OldestDoor/scripts.pory"
	compare VAR_RESULT, PARTY_SIZE
	goto_if_lt AbyssalRuins_OldestDoor_EventScript_Plaque_4
# 29 "data/maps/AbyssalRuins_OldestDoor/scripts.pory"
	msgbox AbyssalRuins_OldestDoor_EventScript_Plaque_Text_2
	goto AbyssalRuins_OldestDoor_EventScript_Plaque_1

AbyssalRuins_OldestDoor_EventScript_Plaque_4:
# 21 "data/maps/AbyssalRuins_OldestDoor/scripts.pory"
	bufferpartymonnick STR_VAR_1, VAR_RESULT
# 22 "data/maps/AbyssalRuins_OldestDoor/scripts.pory"
	msgbox AbyssalRuins_OldestDoor_EventScript_Plaque_Text_1
# 23 "data/maps/AbyssalRuins_OldestDoor/scripts.pory"
	closemessage
# 24 "data/maps/AbyssalRuins_OldestDoor/scripts.pory"
	setflag FLAG_RUINS_OLDEST_DOOR
# 25 "data/maps/AbyssalRuins_OldestDoor/scripts.pory"
	setmetatile 8, 1, 0x20c, TRUE
# 26 "data/maps/AbyssalRuins_OldestDoor/scripts.pory"
	setmetatile 8, 2, 0x26f, FALSE
# 27 "data/maps/AbyssalRuins_OldestDoor/scripts.pory"
	special DrawWholeMapView
	goto AbyssalRuins_OldestDoor_EventScript_Plaque_1


# 35 "data/maps/AbyssalRuins_OldestDoor/scripts.pory"

# 36 "data/maps/AbyssalRuins_OldestDoor/scripts.pory"
AbyssalRuins_Braille_Oldest:
# 37 "data/maps/AbyssalRuins_OldestDoor/scripts.pory"
	brailleformat 0, 0, 0, 0, 0, 0
# 38 "data/maps/AbyssalRuins_OldestDoor/scripts.pory"
	.braille "ONLY ONE\n"
# 39 "data/maps/AbyssalRuins_OldestDoor/scripts.pory"
	.braille "OLDER THAN\n"
# 40 "data/maps/AbyssalRuins_OldestDoor/scripts.pory"
	.braille "THE CITY\n"
# 41 "data/maps/AbyssalRuins_OldestDoor/scripts.pory"
	.braille "MAY PASS.$"

AbyssalRuins_OldestDoor_EventScript_Plaque_Text_0:
# 16 "data/maps/AbyssalRuins_OldestDoor/scripts.pory"
	.string "There's writing on the stone, in raised\n"
	.string "dots.$"

AbyssalRuins_OldestDoor_EventScript_Plaque_Text_1:
# 22 "data/maps/AbyssalRuins_OldestDoor/scripts.pory"
	.string "{STR_VAR_1} swims up to the door.\n"
	.string "The door knows it, and opens.$"

AbyssalRuins_OldestDoor_EventScript_Plaque_Text_2:
# 29 "data/maps/AbyssalRuins_OldestDoor/scripts.pory"
	.string "The door doesn't move.$"
