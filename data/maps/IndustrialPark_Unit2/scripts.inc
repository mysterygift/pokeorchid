IndustrialPark_Unit2_MapScripts::
# 7 "data/maps/IndustrialPark_Unit2/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, IndustrialPark_Unit2_MapScripts_MAP_SCRIPT_ON_LOAD
	.byte 0

IndustrialPark_Unit2_MapScripts_MAP_SCRIPT_ON_LOAD:
# 8 "data/maps/IndustrialPark_Unit2/scripts.pory"
	goto_if_set FLAG_MARLIN_UNIT4_DOOR, IndustrialPark_Unit2_MapScripts_MAP_SCRIPT_ON_LOAD_1
	return

IndustrialPark_Unit2_MapScripts_MAP_SCRIPT_ON_LOAD_1:
# 9 "data/maps/IndustrialPark_Unit2/scripts.pory"
	call IndustrialPark_Unit2_EventScript_OpenDoor
	return


IndustrialPark_Unit2_EventScript_OpenDoor::
# 15 "data/maps/IndustrialPark_Unit2/scripts.pory"
	setvar VAR_0x8004, 26
# 16 "data/maps/IndustrialPark_Unit2/scripts.pory"
	setvar VAR_0x8005, 1
# 17 "data/maps/IndustrialPark_Unit2/scripts.pory"
	callnative MarlinCo_OpenSquare
	return


IndustrialPark_Unit2_EventScript_Keypad::
# 21 "data/maps/IndustrialPark_Unit2/scripts.pory"
	lockall
# 22 "data/maps/IndustrialPark_Unit2/scripts.pory"
	goto_if_set FLAG_MARLIN_UNIT4_DOOR, IndustrialPark_Unit2_EventScript_Keypad_2
# 24 "data/maps/IndustrialPark_Unit2/scripts.pory"
	goto_if_set FLAG_MARLIN_CODE_1, IndustrialPark_Unit2_EventScript_Keypad_3
# 34 "data/maps/IndustrialPark_Unit2/scripts.pory"
	msgbox IndustrialPark_Unit2_EventScript_Keypad_Text_3, MSGBOX_DEFAULT
IndustrialPark_Unit2_EventScript_Keypad_1:
# 36 "data/maps/IndustrialPark_Unit2/scripts.pory"
	releaseall
	return

IndustrialPark_Unit2_EventScript_Keypad_2:
# 23 "data/maps/IndustrialPark_Unit2/scripts.pory"
	msgbox IndustrialPark_Unit2_EventScript_Keypad_Text_0, MSGBOX_DEFAULT
	goto IndustrialPark_Unit2_EventScript_Keypad_1

IndustrialPark_Unit2_EventScript_Keypad_3:
# 25 "data/maps/IndustrialPark_Unit2/scripts.pory"
	msgbox IndustrialPark_Unit2_EventScript_Keypad_Text_1, MSGBOX_DEFAULT
# 26 "data/maps/IndustrialPark_Unit2/scripts.pory"
	playse SE_PIN
# 27 "data/maps/IndustrialPark_Unit2/scripts.pory"
	waitse
# 28 "data/maps/IndustrialPark_Unit2/scripts.pory"
	setflag FLAG_MARLIN_UNIT4_DOOR
# 29 "data/maps/IndustrialPark_Unit2/scripts.pory"
	call IndustrialPark_Unit2_EventScript_OpenDoor
# 30 "data/maps/IndustrialPark_Unit2/scripts.pory"
	special DrawWholeMapView
# 31 "data/maps/IndustrialPark_Unit2/scripts.pory"
	playse SE_DOOR
# 32 "data/maps/IndustrialPark_Unit2/scripts.pory"
	msgbox IndustrialPark_Unit2_EventScript_Keypad_Text_2, MSGBOX_DEFAULT
	goto IndustrialPark_Unit2_EventScript_Keypad_1


IndustrialPark_Unit2_EventScript_Clipboard::
# 40 "data/maps/IndustrialPark_Unit2/scripts.pory"
	lockall
# 41 "data/maps/IndustrialPark_Unit2/scripts.pory"
	msgbox IndustrialPark_Unit2_EventScript_Clipboard_Text_0, MSGBOX_DEFAULT
# 42 "data/maps/IndustrialPark_Unit2/scripts.pory"
	msgbox IndustrialPark_Unit2_EventScript_Clipboard_Text_1, MSGBOX_DEFAULT
# 43 "data/maps/IndustrialPark_Unit2/scripts.pory"
	setflag FLAG_MARLIN_CODE_1
# 44 "data/maps/IndustrialPark_Unit2/scripts.pory"
	releaseall
	return


IndustrialPark_Unit2_EventScript_Pallet::
# 48 "data/maps/IndustrialPark_Unit2/scripts.pory"
	msgbox IndustrialPark_Unit2_EventScript_Pallet_Text_0, MSGBOX_SIGN
	return


IndustrialPark_Unit2_EventScript_GruntBay::
# 52 "data/maps/IndustrialPark_Unit2/scripts.pory"
	trainerbattle_single TRAINER_GRUNT_MARLIN_1, IndustrialPark_Unit2_EventScript_GruntBay_Text_0, IndustrialPark_Unit2_EventScript_GruntBay_Text_1
# 53 "data/maps/IndustrialPark_Unit2/scripts.pory"
	msgbox IndustrialPark_Unit2_EventScript_GruntBay_Text_2, MSGBOX_AUTOCLOSE
	return


IndustrialPark_Unit2_EventScript_GruntOffice::
# 57 "data/maps/IndustrialPark_Unit2/scripts.pory"
	trainerbattle_single TRAINER_GRUNT_MARLIN_2, IndustrialPark_Unit2_EventScript_GruntOffice_Text_0, IndustrialPark_Unit2_EventScript_GruntOffice_Text_1
# 58 "data/maps/IndustrialPark_Unit2/scripts.pory"
	msgbox IndustrialPark_Unit2_EventScript_GruntOffice_Text_2, MSGBOX_AUTOCLOSE
	return


IndustrialPark_Unit2_EventScript_Keypad_Text_0:
# 23 "data/maps/IndustrialPark_Unit2/scripts.pory"
	.string "The door to the next unit is open.$"

IndustrialPark_Unit2_EventScript_Keypad_Text_1:
# 25 "data/maps/IndustrialPark_Unit2/scripts.pory"
	.string "You key in the code from Unit 2's\n"
	.string "clipboard.$"

IndustrialPark_Unit2_EventScript_Keypad_Text_2:
# 32 "data/maps/IndustrialPark_Unit2/scripts.pory"
	.string "The lock clicks, and the door to Unit 4\n"
	.string "opens.$"

IndustrialPark_Unit2_EventScript_Keypad_Text_3:
# 34 "data/maps/IndustrialPark_Unit2/scripts.pory"
	.string "The door is locked. The keypad beside it\n"
	.string "wants a four-digit code.$"

IndustrialPark_Unit2_EventScript_Clipboard_Text_0:
# 41 "data/maps/IndustrialPark_Unit2/scripts.pory"
	.string "It's a clipboard of delivery notes for\n"
	.string "every town in Tosa. The orders are all\l"
	.string "for water.$"

IndustrialPark_Unit2_EventScript_Clipboard_Text_1:
# 42 "data/maps/IndustrialPark_Unit2/scripts.pory"
	.string "Somebody has written 3519 across the\n"
	.string "top in big numbers, with an arrow to Unit\l"
	.string "4.$"

IndustrialPark_Unit2_EventScript_Pallet_Text_0:
# 48 "data/maps/IndustrialPark_Unit2/scripts.pory"
	.string "It's a drum of water on a wheeled pallet.\n"
	.string "It moves when you push it.$"

IndustrialPark_Unit2_EventScript_GruntBay_Text_0:
# 52 "data/maps/IndustrialPark_Unit2/scripts.pory"
	.string "Who let you in under the shutter? This\n"
	.string "unit is private property!$"

IndustrialPark_Unit2_EventScript_GruntBay_Text_1:
# 52 "data/maps/IndustrialPark_Unit2/scripts.pory"
	.string "Fine, fine. I'm only here to count the\n"
	.string "drums.$"

IndustrialPark_Unit2_EventScript_GruntBay_Text_2:
# 53 "data/maps/IndustrialPark_Unit2/scripts.pory"
	.string "Those pallets only go where you push\n"
	.string "them. Mind you don't box yourself in.$"

IndustrialPark_Unit2_EventScript_GruntOffice_Text_0:
# 57 "data/maps/IndustrialPark_Unit2/scripts.pory"
	.string "You got through the drums? Then you've\n"
	.string "already seen too much.$"

IndustrialPark_Unit2_EventScript_GruntOffice_Text_1:
# 57 "data/maps/IndustrialPark_Unit2/scripts.pory"
	.string "The boss isn't hearing about this from\n"
	.string "me.$"

IndustrialPark_Unit2_EventScript_GruntOffice_Text_2:
# 58 "data/maps/IndustrialPark_Unit2/scripts.pory"
	.string "The dispatch notes are on the desk. I'm\n"
	.string "not reading them out for you.$"
