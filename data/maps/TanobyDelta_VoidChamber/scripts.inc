TanobyDelta_VoidChamber_MapScripts::
# 3 "data/maps/TanobyDelta_VoidChamber/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, TanobyDelta_VoidChamber_MapScripts_MAP_SCRIPT_ON_LOAD
	.byte 0

TanobyDelta_VoidChamber_MapScripts_MAP_SCRIPT_ON_LOAD:
# 4 "data/maps/TanobyDelta_VoidChamber/scripts.pory"
	goto_if_set FLAG_TANOBY_VOID, TanobyDelta_VoidChamber_MapScripts_MAP_SCRIPT_ON_LOAD_1
	return

TanobyDelta_VoidChamber_MapScripts_MAP_SCRIPT_ON_LOAD_1:
# 5 "data/maps/TanobyDelta_VoidChamber/scripts.pory"
	call TanobyDelta_VoidChamber_EventScript_SetDoor
	return


TanobyDelta_VoidChamber_EventScript_SetDoor::
# 11 "data/maps/TanobyDelta_VoidChamber/scripts.pory"
	setmetatile 9, 12, 0x3A3, TRUE
# 12 "data/maps/TanobyDelta_VoidChamber/scripts.pory"
	setmetatile 9, 13, 0x3A6, FALSE
	return


TanobyDelta_VoidChamber_EventScript_Door::
# 17 "data/maps/TanobyDelta_VoidChamber/scripts.pory"
	lockall
# 18 "data/maps/TanobyDelta_VoidChamber/scripts.pory"
	goto_if_set FLAG_TANOBY_VOID, TanobyDelta_VoidChamber_EventScript_Door_2
# 23 "data/maps/TanobyDelta_VoidChamber/scripts.pory"
	msgbox TanobyDelta_VoidChamber_EventScript_Door_Text_1
# 24 "data/maps/TanobyDelta_VoidChamber/scripts.pory"
	msgbox TanobyDelta_VoidChamber_EventScript_Door_Text_2, MSGBOX_YESNO
# 25 "data/maps/TanobyDelta_VoidChamber/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq TanobyDelta_VoidChamber_EventScript_Door_5
# 30 "data/maps/TanobyDelta_VoidChamber/scripts.pory"
	closemessage
# 31 "data/maps/TanobyDelta_VoidChamber/scripts.pory"
	special EnterCode
# 32 "data/maps/TanobyDelta_VoidChamber/scripts.pory"
	waitstate
# 33 "data/maps/TanobyDelta_VoidChamber/scripts.pory"
	special Tanoby_CheckWord
# 34 "data/maps/TanobyDelta_VoidChamber/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq TanobyDelta_VoidChamber_EventScript_Door_8
# 40 "data/maps/TanobyDelta_VoidChamber/scripts.pory"
	playmoncry SPECIES_UNOWN, CRY_MODE_NORMAL
# 41 "data/maps/TanobyDelta_VoidChamber/scripts.pory"
	waitmoncry
# 42 "data/maps/TanobyDelta_VoidChamber/scripts.pory"
	fadescreen FADE_TO_WHITE
# 43 "data/maps/TanobyDelta_VoidChamber/scripts.pory"
	removeobject LOCALID_TANOBY_VOID_1
# 44 "data/maps/TanobyDelta_VoidChamber/scripts.pory"
	removeobject LOCALID_TANOBY_VOID_2
# 45 "data/maps/TanobyDelta_VoidChamber/scripts.pory"
	removeobject LOCALID_TANOBY_VOID_3
# 46 "data/maps/TanobyDelta_VoidChamber/scripts.pory"
	removeobject LOCALID_TANOBY_VOID_4
# 47 "data/maps/TanobyDelta_VoidChamber/scripts.pory"
	setflag FLAG_TANOBY_VOID
# 48 "data/maps/TanobyDelta_VoidChamber/scripts.pory"
	call TanobyDelta_VoidChamber_EventScript_SetDoor
# 49 "data/maps/TanobyDelta_VoidChamber/scripts.pory"
	special DrawWholeMapView
# 50 "data/maps/TanobyDelta_VoidChamber/scripts.pory"
	fadescreen FADE_FROM_WHITE
# 51 "data/maps/TanobyDelta_VoidChamber/scripts.pory"
	playse SE_DOOR
# 52 "data/maps/TanobyDelta_VoidChamber/scripts.pory"
	delay 30
# 53 "data/maps/TanobyDelta_VoidChamber/scripts.pory"
	msgbox TanobyDelta_VoidChamber_EventScript_Door_Text_4
# 54 "data/maps/TanobyDelta_VoidChamber/scripts.pory"
	releaseall
	return

TanobyDelta_VoidChamber_EventScript_Door_2:
# 19 "data/maps/TanobyDelta_VoidChamber/scripts.pory"
	msgbox TanobyDelta_VoidChamber_EventScript_Door_Text_0
# 20 "data/maps/TanobyDelta_VoidChamber/scripts.pory"
	releaseall
	end

TanobyDelta_VoidChamber_EventScript_Door_5:
# 26 "data/maps/TanobyDelta_VoidChamber/scripts.pory"
	closemessage
# 27 "data/maps/TanobyDelta_VoidChamber/scripts.pory"
	releaseall
	end

TanobyDelta_VoidChamber_EventScript_Door_8:
# 35 "data/maps/TanobyDelta_VoidChamber/scripts.pory"
	playse SE_FAILURE
# 36 "data/maps/TanobyDelta_VoidChamber/scripts.pory"
	msgbox TanobyDelta_VoidChamber_EventScript_Door_Text_3
# 37 "data/maps/TanobyDelta_VoidChamber/scripts.pory"
	releaseall
	end


TanobyDelta_VoidChamber_EventScript_Door_Text_0:
# 19 "data/maps/TanobyDelta_VoidChamber/scripts.pory"
	.string "The eye on the door is open.$"

TanobyDelta_VoidChamber_EventScript_Door_Text_1:
# 23 "data/maps/TanobyDelta_VoidChamber/scripts.pory"
	.string "The Unown in here won't keep still.\n"
	.string "There's a line cut over the door.\p"
	.string "“WE WILL NOT STAND IN ORDER. THERE WAS\n"
	.string "NO ORDER, AND NOTHING TO PUT IN IT.\l"
	.string "WHAT WERE WE?”$"

TanobyDelta_VoidChamber_EventScript_Door_Text_2:
# 24 "data/maps/TanobyDelta_VoidChamber/scripts.pory"
	.string "Say a word to the door?$"

TanobyDelta_VoidChamber_EventScript_Door_Text_3:
# 36 "data/maps/TanobyDelta_VoidChamber/scripts.pory"
	.string "Nothing. The Unown turned to look at\n"
	.string "you, all at once, and turned away again.$"

TanobyDelta_VoidChamber_EventScript_Door_Text_4:
# 53 "data/maps/TanobyDelta_VoidChamber/scripts.pory"
	.string "The Unown are gone, and the stone went\n"
	.string "with them. The way in is open.$"
