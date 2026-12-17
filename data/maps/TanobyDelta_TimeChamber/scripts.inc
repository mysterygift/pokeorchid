TanobyDelta_TimeChamber_MapScripts::
# 3 "data/maps/TanobyDelta_TimeChamber/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, TanobyDelta_TimeChamber_MapScripts_MAP_SCRIPT_ON_LOAD
	.byte 0

TanobyDelta_TimeChamber_MapScripts_MAP_SCRIPT_ON_LOAD:
# 4 "data/maps/TanobyDelta_TimeChamber/scripts.pory"
	goto_if_set FLAG_TANOBY_TIME, TanobyDelta_TimeChamber_MapScripts_MAP_SCRIPT_ON_LOAD_1
	return

TanobyDelta_TimeChamber_MapScripts_MAP_SCRIPT_ON_LOAD_1:
# 5 "data/maps/TanobyDelta_TimeChamber/scripts.pory"
	call TanobyDelta_TimeChamber_EventScript_SetDoor
	return


TanobyDelta_TimeChamber_EventScript_SetDoor::
# 11 "data/maps/TanobyDelta_TimeChamber/scripts.pory"
	setmetatile 9, 12, 0x3A3, TRUE
# 12 "data/maps/TanobyDelta_TimeChamber/scripts.pory"
	setmetatile 9, 13, 0x3A6, FALSE
	return


TanobyDelta_TimeChamber_EventScript_Door::
# 17 "data/maps/TanobyDelta_TimeChamber/scripts.pory"
	lockall
# 18 "data/maps/TanobyDelta_TimeChamber/scripts.pory"
	goto_if_set FLAG_TANOBY_TIME, TanobyDelta_TimeChamber_EventScript_Door_2
# 23 "data/maps/TanobyDelta_TimeChamber/scripts.pory"
	msgbox TanobyDelta_TimeChamber_EventScript_Door_Text_1
# 24 "data/maps/TanobyDelta_TimeChamber/scripts.pory"
	msgbox TanobyDelta_TimeChamber_EventScript_Door_Text_2, MSGBOX_YESNO
# 25 "data/maps/TanobyDelta_TimeChamber/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq TanobyDelta_TimeChamber_EventScript_Door_5
# 30 "data/maps/TanobyDelta_TimeChamber/scripts.pory"
	closemessage
# 31 "data/maps/TanobyDelta_TimeChamber/scripts.pory"
	special EnterCode
# 32 "data/maps/TanobyDelta_TimeChamber/scripts.pory"
	waitstate
# 33 "data/maps/TanobyDelta_TimeChamber/scripts.pory"
	special Tanoby_CheckWord
# 34 "data/maps/TanobyDelta_TimeChamber/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq TanobyDelta_TimeChamber_EventScript_Door_8
# 40 "data/maps/TanobyDelta_TimeChamber/scripts.pory"
	playmoncry SPECIES_UNOWN, CRY_MODE_NORMAL
# 41 "data/maps/TanobyDelta_TimeChamber/scripts.pory"
	waitmoncry
# 42 "data/maps/TanobyDelta_TimeChamber/scripts.pory"
	fadescreen FADE_TO_WHITE
# 43 "data/maps/TanobyDelta_TimeChamber/scripts.pory"
	removeobject LOCALID_TANOBY_TIME_1
# 44 "data/maps/TanobyDelta_TimeChamber/scripts.pory"
	removeobject LOCALID_TANOBY_TIME_2
# 45 "data/maps/TanobyDelta_TimeChamber/scripts.pory"
	removeobject LOCALID_TANOBY_TIME_3
# 46 "data/maps/TanobyDelta_TimeChamber/scripts.pory"
	removeobject LOCALID_TANOBY_TIME_4
# 47 "data/maps/TanobyDelta_TimeChamber/scripts.pory"
	setflag FLAG_TANOBY_TIME
# 48 "data/maps/TanobyDelta_TimeChamber/scripts.pory"
	call TanobyDelta_TimeChamber_EventScript_SetDoor
# 49 "data/maps/TanobyDelta_TimeChamber/scripts.pory"
	special DrawWholeMapView
# 50 "data/maps/TanobyDelta_TimeChamber/scripts.pory"
	fadescreen FADE_FROM_WHITE
# 51 "data/maps/TanobyDelta_TimeChamber/scripts.pory"
	playse SE_DOOR
# 52 "data/maps/TanobyDelta_TimeChamber/scripts.pory"
	delay 30
# 53 "data/maps/TanobyDelta_TimeChamber/scripts.pory"
	msgbox TanobyDelta_TimeChamber_EventScript_Door_Text_4
# 54 "data/maps/TanobyDelta_TimeChamber/scripts.pory"
	releaseall
	return

TanobyDelta_TimeChamber_EventScript_Door_2:
# 19 "data/maps/TanobyDelta_TimeChamber/scripts.pory"
	msgbox TanobyDelta_TimeChamber_EventScript_Door_Text_0
# 20 "data/maps/TanobyDelta_TimeChamber/scripts.pory"
	releaseall
	end

TanobyDelta_TimeChamber_EventScript_Door_5:
# 26 "data/maps/TanobyDelta_TimeChamber/scripts.pory"
	closemessage
# 27 "data/maps/TanobyDelta_TimeChamber/scripts.pory"
	releaseall
	end

TanobyDelta_TimeChamber_EventScript_Door_8:
# 35 "data/maps/TanobyDelta_TimeChamber/scripts.pory"
	playse SE_FAILURE
# 36 "data/maps/TanobyDelta_TimeChamber/scripts.pory"
	msgbox TanobyDelta_TimeChamber_EventScript_Door_Text_3
# 37 "data/maps/TanobyDelta_TimeChamber/scripts.pory"
	releaseall
	end


TanobyDelta_TimeChamber_EventScript_Door_Text_0:
# 19 "data/maps/TanobyDelta_TimeChamber/scripts.pory"
	.string "The eye on the door is open.$"

TanobyDelta_TimeChamber_EventScript_Door_Text_1:
# 23 "data/maps/TanobyDelta_TimeChamber/scripts.pory"
	.string "Four Unown hang in the air, all in a row.\n"
	.string "Over the door, somebody has cut a line\l"
	.string "into the stone.\p"
	.string "“WE GO ONE WAY, AND NEVER BACK. SAY OUR\n"
	.string "NAME AND PASS.”$"

TanobyDelta_TimeChamber_EventScript_Door_Text_2:
# 24 "data/maps/TanobyDelta_TimeChamber/scripts.pory"
	.string "Say a word to the door?$"

TanobyDelta_TimeChamber_EventScript_Door_Text_3:
# 36 "data/maps/TanobyDelta_TimeChamber/scripts.pory"
	.string "Nothing. The Unown turned to look at\n"
	.string "you, all at once, and turned away again.$"

TanobyDelta_TimeChamber_EventScript_Door_Text_4:
# 53 "data/maps/TanobyDelta_TimeChamber/scripts.pory"
	.string "The Unown are gone, and the stone went\n"
	.string "with them. The way in is open.$"
