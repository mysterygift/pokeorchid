DesalinationPlant_ValveHall_MapScripts::
# 4 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, DesalinationPlant_ValveHall_MapScripts_MAP_SCRIPT_ON_LOAD
	.byte 0

DesalinationPlant_ValveHall_MapScripts_MAP_SCRIPT_ON_LOAD:
# 5 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	callnative ValveHall_Paint
	return


DesalinationPlant_ValveHall_EventScript_Wheel::
# 10 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	lockall
# 11 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	callnative ValveHall_IsBoilerFed
# 12 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq DesalinationPlant_ValveHall_EventScript_Wheel_2
# 17 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	msgbox DesalinationPlant_ValveHall_EventScript_Wheel_Text_1, MSGBOX_YESNO
# 18 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	closemessage
# 19 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq DesalinationPlant_ValveHall_EventScript_Wheel_5
# 23 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	playse SE_TRUCK_DOOR
# 24 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	delay 14
# 25 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	playse SE_M_WHIRLPOOL
# 26 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	callnative ValveHall_Turn
# 27 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	delay 24
# 28 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	switch VAR_RESULT
# 29 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	case VALVE_HALL_SALT_TRAP, DesalinationPlant_ValveHall_EventScript_Wheel_9
# 36 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	case VALVE_HALL_BOILER_FED, DesalinationPlant_ValveHall_EventScript_Wheel_10
DesalinationPlant_ValveHall_EventScript_Wheel_7:
# 47 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	releaseall
	return

DesalinationPlant_ValveHall_EventScript_Wheel_2:
# 13 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	msgbox DesalinationPlant_ValveHall_EventScript_Wheel_Text_0
# 14 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	releaseall
	end

DesalinationPlant_ValveHall_EventScript_Wheel_5:
# 20 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	releaseall
	end

DesalinationPlant_ValveHall_EventScript_Wheel_9:
# 30 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	call DesalinationPlant_ValveHall_EventScript_CameraThere
# 31 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	playse SE_BANG
# 32 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	delay 30
# 33 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	msgbox DesalinationPlant_ValveHall_EventScript_Wheel_Text_2
# 34 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	closemessage
# 35 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	call DesalinationPlant_ValveHall_EventScript_CameraBack
	goto DesalinationPlant_ValveHall_EventScript_Wheel_7

DesalinationPlant_ValveHall_EventScript_Wheel_10:
# 37 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	call DesalinationPlant_ValveHall_EventScript_CameraThere
# 38 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	delay 20
# 39 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	playse SE_SLIDING_DOOR
# 40 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	callnative ValveHall_OpenShutter
# 41 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	delay 50
# 42 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	playse SE_SUCCESS
# 43 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	msgbox DesalinationPlant_ValveHall_EventScript_Wheel_Text_3
# 44 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	closemessage
# 45 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	call DesalinationPlant_ValveHall_EventScript_CameraBack
	goto DesalinationPlant_ValveHall_EventScript_Wheel_7


DesalinationPlant_ValveHall_EventScript_CameraThere:
# 51 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	special SpawnCameraObject
# 52 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	applymovement LOCALID_CAMERA, gValveHall_CameraThere
# 53 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	waitmovement 0
	return


DesalinationPlant_ValveHall_EventScript_CameraBack:
# 58 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	applymovement LOCALID_CAMERA, gValveHall_CameraBack
# 59 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	waitmovement 0
# 60 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	special RemoveCameraObject
	return


DesalinationPlant_ValveHall_EventScript_Board::
# 65 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	callnative ValveHall_IsBoilerFed
# 66 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq DesalinationPlant_ValveHall_EventScript_Board_1
# 69 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	msgbox DesalinationPlant_ValveHall_EventScript_Board_Text_1, MSGBOX_SIGN
	return

DesalinationPlant_ValveHall_EventScript_Board_1:
# 67 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	msgbox DesalinationPlant_ValveHall_EventScript_Board_Text_0, MSGBOX_SIGN
	return


DesalinationPlant_ValveHall_EventScript_Shutter::
# 74 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	callnative ValveHall_IsBoilerFed
# 75 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq DesalinationPlant_ValveHall_EventScript_Shutter_2
# 78 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	msgbox DesalinationPlant_ValveHall_EventScript_Shutter_Text_0, MSGBOX_SIGN
	return

DesalinationPlant_ValveHall_EventScript_Shutter_2:
	end


DesalinationPlant_ValveHall_EventScript_Scientist::
# 82 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	msgbox DesalinationPlant_ValveHall_EventScript_Scientist_Text_0, MSGBOX_NPC
	return


DesalinationPlant_ValveHall_EventScript_Worker::
# 86 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	msgbox DesalinationPlant_ValveHall_EventScript_Worker_Text_0, MSGBOX_NPC
	return


DesalinationPlant_ValveHall_EventScript_Grunt1::
# 90 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	trainerbattle_single TRAINER_GRUNT_DESALINATION_7, DesalinationPlant_ValveHall_EventScript_Grunt1_Text_0, DesalinationPlant_ValveHall_EventScript_Grunt1_Text_1
# 91 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	msgbox DesalinationPlant_ValveHall_EventScript_Grunt1_Text_2, MSGBOX_AUTOCLOSE
	return


DesalinationPlant_ValveHall_EventScript_Grunt2::
# 95 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	trainerbattle_single TRAINER_GRUNT_DESALINATION_8, DesalinationPlant_ValveHall_EventScript_Grunt2_Text_0, DesalinationPlant_ValveHall_EventScript_Grunt2_Text_1
# 96 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	msgbox DesalinationPlant_ValveHall_EventScript_Grunt2_Text_2, MSGBOX_AUTOCLOSE
	return


DesalinationPlant_ValveHall_EventScript_Grunt3::
# 100 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	trainerbattle_single TRAINER_GRUNT_DESALINATION_9, DesalinationPlant_ValveHall_EventScript_Grunt3_Text_0, DesalinationPlant_ValveHall_EventScript_Grunt3_Text_1
# 101 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	msgbox DesalinationPlant_ValveHall_EventScript_Grunt3_Text_2, MSGBOX_AUTOCLOSE
	return


DesalinationPlant_ValveHall_EventScript_Wheel_Text_0:
# 13 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	.string "The water's going where it should.\n"
	.string "Better leave it alone.$"

DesalinationPlant_ValveHall_EventScript_Wheel_Text_1:
# 17 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	.string "It's a red handwheel.\n"
	.string "Turn it?$"

DesalinationPlant_ValveHall_EventScript_Wheel_Text_2:
# 33 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	.string "CLANG! The salt trap has snapped shut.\n"
	.string "That's sea water!$"

DesalinationPlant_ValveHall_EventScript_Wheel_Text_3:
# 43 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	.string "Fresh water is pouring into Boiler 1. The\n"
	.string "shutter's open!$"

DesalinationPlant_ValveHall_EventScript_Board_Text_0:
# 67 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	.string "BOILER 1: FILLING.\n"
	.string "BOILER 2: OUT OF SERVICE.$"

DesalinationPlant_ValveHall_EventScript_Board_Text_1:
# 69 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	.string "BOILER 1: NO WATER.\n"
	.string "BOILER 2: OUT OF SERVICE.$"

DesalinationPlant_ValveHall_EventScript_Shutter_Text_0:
# 78 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	.string "A steel shutter. A sign says it only\n"
	.string "opens when Boiler 1 has water.$"

DesalinationPlant_ValveHall_EventScript_Scientist_Text_0:
# 82 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	.string "Number 2? That's been shut since\n"
	.string "spring.\p"
	.string "Funny, though. The wall's warm.$"

DesalinationPlant_ValveHall_EventScript_Worker_Text_0:
# 86 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	.string "They've turned every valve in the\n"
	.string "place! The sea comes in down there and\l"
	.string "goes straight back out again.\p"
	.string "The red wheels turn the valves. When a\n"
	.string "channel's dry, you can cross it at the\l"
	.string "yellow steps. Don't try it with water in.$"

DesalinationPlant_ValveHall_EventScript_Grunt1_Text_0:
# 90 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	.string "Hands off the wheels! Do you know how\n"
	.string "long it took to get them all wrong?$"

DesalinationPlant_ValveHall_EventScript_Grunt1_Text_1:
# 90 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	.string "Fine. Get them right, see if I care.$"

DesalinationPlant_ValveHall_EventScript_Grunt1_Text_2:
# 91 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	.string "Sea to the filters, filters to the\n"
	.string "boiler. I didn't say that, and you didn't\l"
	.string "hear it.$"

DesalinationPlant_ValveHall_EventScript_Grunt2_Text_0:
# 95 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	.string "I've been stuck on this side since they\n"
	.string "moved the water. You can be stuck here\l"
	.string "too!$"

DesalinationPlant_ValveHall_EventScript_Grunt2_Text_1:
# 95 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	.string "I can't even run away. Look at it!$"

DesalinationPlant_ValveHall_EventScript_Grunt2_Text_2:
# 96 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	.string "I'm not jumping that. These are new\n"
	.string "boots.$"

DesalinationPlant_ValveHall_EventScript_Grunt3_Text_0:
# 100 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	.string "The Admins said nobody gets past me.\n"
	.string "They were very clear about it.$"

DesalinationPlant_ValveHall_EventScript_Grunt3_Text_1:
# 100 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	.string "I'll say you were taller.$"

DesalinationPlant_ValveHall_EventScript_Grunt3_Text_2:
# 101 "data/maps/DesalinationPlant_ValveHall/scripts.pory"
	.string "Courtney keeps laughing. Nothing's\n"
	.string "funny. It's just boilers!$"
