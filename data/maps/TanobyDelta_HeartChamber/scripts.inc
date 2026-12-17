TanobyDelta_HeartChamber_MapScripts::
# 3 "data/maps/TanobyDelta_HeartChamber/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, TanobyDelta_HeartChamber_MapScripts_MAP_SCRIPT_ON_LOAD
	.byte 0

TanobyDelta_HeartChamber_MapScripts_MAP_SCRIPT_ON_LOAD:
# 4 "data/maps/TanobyDelta_HeartChamber/scripts.pory"
	goto_if_set FLAG_TANOBY_HEART, TanobyDelta_HeartChamber_MapScripts_MAP_SCRIPT_ON_LOAD_1
	return

TanobyDelta_HeartChamber_MapScripts_MAP_SCRIPT_ON_LOAD_1:
# 5 "data/maps/TanobyDelta_HeartChamber/scripts.pory"
	call TanobyDelta_HeartChamber_EventScript_SetDoor
	return


TanobyDelta_HeartChamber_EventScript_SetDoor::
# 11 "data/maps/TanobyDelta_HeartChamber/scripts.pory"
	setmetatile 9, 12, 0x3A3, TRUE
# 12 "data/maps/TanobyDelta_HeartChamber/scripts.pory"
	setmetatile 9, 13, 0x3A6, FALSE
	return


TanobyDelta_HeartChamber_EventScript_Door::
# 17 "data/maps/TanobyDelta_HeartChamber/scripts.pory"
	lockall
# 18 "data/maps/TanobyDelta_HeartChamber/scripts.pory"
	goto_if_set FLAG_TANOBY_HEART, TanobyDelta_HeartChamber_EventScript_Door_2
# 23 "data/maps/TanobyDelta_HeartChamber/scripts.pory"
	msgbox TanobyDelta_HeartChamber_EventScript_Door_Text_1
# 24 "data/maps/TanobyDelta_HeartChamber/scripts.pory"
	msgbox TanobyDelta_HeartChamber_EventScript_Door_Text_2, MSGBOX_YESNO
# 25 "data/maps/TanobyDelta_HeartChamber/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq TanobyDelta_HeartChamber_EventScript_Door_5
# 30 "data/maps/TanobyDelta_HeartChamber/scripts.pory"
	closemessage
# 31 "data/maps/TanobyDelta_HeartChamber/scripts.pory"
	special EnterCode
# 32 "data/maps/TanobyDelta_HeartChamber/scripts.pory"
	waitstate
# 33 "data/maps/TanobyDelta_HeartChamber/scripts.pory"
	special Tanoby_CheckWord
# 34 "data/maps/TanobyDelta_HeartChamber/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq TanobyDelta_HeartChamber_EventScript_Door_8
# 40 "data/maps/TanobyDelta_HeartChamber/scripts.pory"
	playmoncry SPECIES_UNOWN, CRY_MODE_NORMAL
# 41 "data/maps/TanobyDelta_HeartChamber/scripts.pory"
	waitmoncry
# 42 "data/maps/TanobyDelta_HeartChamber/scripts.pory"
	fadescreen FADE_TO_WHITE
# 43 "data/maps/TanobyDelta_HeartChamber/scripts.pory"
	removeobject LOCALID_TANOBY_HEART_1
# 44 "data/maps/TanobyDelta_HeartChamber/scripts.pory"
	removeobject LOCALID_TANOBY_HEART_2
# 45 "data/maps/TanobyDelta_HeartChamber/scripts.pory"
	removeobject LOCALID_TANOBY_HEART_3
# 46 "data/maps/TanobyDelta_HeartChamber/scripts.pory"
	removeobject LOCALID_TANOBY_HEART_4
# 47 "data/maps/TanobyDelta_HeartChamber/scripts.pory"
	setflag FLAG_TANOBY_HEART
# 48 "data/maps/TanobyDelta_HeartChamber/scripts.pory"
	call TanobyDelta_HeartChamber_EventScript_SetDoor
# 49 "data/maps/TanobyDelta_HeartChamber/scripts.pory"
	special DrawWholeMapView
# 50 "data/maps/TanobyDelta_HeartChamber/scripts.pory"
	fadescreen FADE_FROM_WHITE
# 51 "data/maps/TanobyDelta_HeartChamber/scripts.pory"
	playse SE_DOOR
# 52 "data/maps/TanobyDelta_HeartChamber/scripts.pory"
	delay 30
# 53 "data/maps/TanobyDelta_HeartChamber/scripts.pory"
	msgbox TanobyDelta_HeartChamber_EventScript_Door_Text_4
# 54 "data/maps/TanobyDelta_HeartChamber/scripts.pory"
	releaseall
	return

TanobyDelta_HeartChamber_EventScript_Door_2:
# 19 "data/maps/TanobyDelta_HeartChamber/scripts.pory"
	msgbox TanobyDelta_HeartChamber_EventScript_Door_Text_0
# 20 "data/maps/TanobyDelta_HeartChamber/scripts.pory"
	releaseall
	end

TanobyDelta_HeartChamber_EventScript_Door_5:
# 26 "data/maps/TanobyDelta_HeartChamber/scripts.pory"
	closemessage
# 27 "data/maps/TanobyDelta_HeartChamber/scripts.pory"
	releaseall
	end

TanobyDelta_HeartChamber_EventScript_Door_8:
# 35 "data/maps/TanobyDelta_HeartChamber/scripts.pory"
	playse SE_FAILURE
# 36 "data/maps/TanobyDelta_HeartChamber/scripts.pory"
	msgbox TanobyDelta_HeartChamber_EventScript_Door_Text_3
# 37 "data/maps/TanobyDelta_HeartChamber/scripts.pory"
	releaseall
	end


TanobyDelta_HeartChamber_EventScript_Door_Text_0:
# 19 "data/maps/TanobyDelta_HeartChamber/scripts.pory"
	.string "The eye on the door is open.$"

TanobyDelta_HeartChamber_EventScript_Door_Text_1:
# 23 "data/maps/TanobyDelta_HeartChamber/scripts.pory"
	.string "Four Unown in a row, with a gap where\n"
	.string "there ought to be another. There's a\l"
	.string "line cut over the door.\p"
	.string "“ONE OF US IS MISSING, AND IT BEATS\n"
	.string "WITHOUT US. YOU BROUGHT YOURS WITH\l"
	.string "YOU.”$"

TanobyDelta_HeartChamber_EventScript_Door_Text_2:
# 24 "data/maps/TanobyDelta_HeartChamber/scripts.pory"
	.string "Say a word to the door?$"

TanobyDelta_HeartChamber_EventScript_Door_Text_3:
# 36 "data/maps/TanobyDelta_HeartChamber/scripts.pory"
	.string "Nothing. The Unown turned to look at\n"
	.string "you, all at once, and turned away again.$"

TanobyDelta_HeartChamber_EventScript_Door_Text_4:
# 53 "data/maps/TanobyDelta_HeartChamber/scripts.pory"
	.string "The Unown are gone, and the stone went\n"
	.string "with them. The way in is open.$"
