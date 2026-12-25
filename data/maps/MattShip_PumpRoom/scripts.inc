MattShip_PumpRoom_MapScripts::
# 7 "data/maps/MattShip_PumpRoom/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, MattShip_PumpRoom_MapScripts_MAP_SCRIPT_ON_LOAD
	.byte 0

MattShip_PumpRoom_MapScripts_MAP_SCRIPT_ON_LOAD:
# 8 "data/maps/MattShip_PumpRoom/scripts.pory"
	callnative MattShip_PumpPaint
	return


MattShip_PumpRoom_EventScript_Wheel::
# 13 "data/maps/MattShip_PumpRoom/scripts.pory"
	lockall
# 14 "data/maps/MattShip_PumpRoom/scripts.pory"
	callnative MattShip_PumpEnd
# 15 "data/maps/MattShip_PumpRoom/scripts.pory"
	compare VAR_RESULT, PUMP_TO_INLET
	goto_if_eq MattShip_PumpRoom_EventScript_Wheel_2
# 20 "data/maps/MattShip_PumpRoom/scripts.pory"
	msgbox MattShip_PumpRoom_EventScript_Wheel_Text_1, MSGBOX_YESNO
# 21 "data/maps/MattShip_PumpRoom/scripts.pory"
	closemessage
# 22 "data/maps/MattShip_PumpRoom/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq MattShip_PumpRoom_EventScript_Wheel_5
# 26 "data/maps/MattShip_PumpRoom/scripts.pory"
	playse SE_TRUCK_DOOR
# 27 "data/maps/MattShip_PumpRoom/scripts.pory"
	delay 14
# 28 "data/maps/MattShip_PumpRoom/scripts.pory"
	playse SE_M_WHIRLPOOL
# 29 "data/maps/MattShip_PumpRoom/scripts.pory"
	callnative MattShip_PumpTurn
# 30 "data/maps/MattShip_PumpRoom/scripts.pory"
	delay 24
# 31 "data/maps/MattShip_PumpRoom/scripts.pory"
	switch VAR_RESULT
# 32 "data/maps/MattShip_PumpRoom/scripts.pory"
	case PUMP_TO_INLET, MattShip_PumpRoom_EventScript_Wheel_9
# 37 "data/maps/MattShip_PumpRoom/scripts.pory"
	case PUMP_TO_BALLAST_INLET, MattShip_PumpRoom_EventScript_Wheel_10
MattShip_PumpRoom_EventScript_Wheel_7:
# 41 "data/maps/MattShip_PumpRoom/scripts.pory"
	releaseall
	return

MattShip_PumpRoom_EventScript_Wheel_2:
# 16 "data/maps/MattShip_PumpRoom/scripts.pory"
	msgbox MattShip_PumpRoom_EventScript_Wheel_Text_0, MSGBOX_DEFAULT
# 17 "data/maps/MattShip_PumpRoom/scripts.pory"
	releaseall
	end

MattShip_PumpRoom_EventScript_Wheel_5:
# 23 "data/maps/MattShip_PumpRoom/scripts.pory"
	releaseall
	end

MattShip_PumpRoom_EventScript_Wheel_9:
# 33 "data/maps/MattShip_PumpRoom/scripts.pory"
	playse SE_SLIDING_DOOR
# 34 "data/maps/MattShip_PumpRoom/scripts.pory"
	delay 40
# 35 "data/maps/MattShip_PumpRoom/scripts.pory"
	playse SE_SUCCESS
# 36 "data/maps/MattShip_PumpRoom/scripts.pory"
	msgbox MattShip_PumpRoom_EventScript_Wheel_Text_2, MSGBOX_DEFAULT
	goto MattShip_PumpRoom_EventScript_Wheel_7

MattShip_PumpRoom_EventScript_Wheel_10:
# 38 "data/maps/MattShip_PumpRoom/scripts.pory"
	playse SE_FAILURE
# 39 "data/maps/MattShip_PumpRoom/scripts.pory"
	msgbox MattShip_PumpRoom_EventScript_Wheel_Text_3, MSGBOX_DEFAULT
	goto MattShip_PumpRoom_EventScript_Wheel_7


MattShip_PumpRoom_EventScript_Wheel0::
# 45 "data/maps/MattShip_PumpRoom/scripts.pory"
	setvar VAR_0x8004, 0
# 46 "data/maps/MattShip_PumpRoom/scripts.pory"
	goto MattShip_PumpRoom_EventScript_Wheel
	return


MattShip_PumpRoom_EventScript_Wheel1::
# 50 "data/maps/MattShip_PumpRoom/scripts.pory"
	setvar VAR_0x8004, 1
# 51 "data/maps/MattShip_PumpRoom/scripts.pory"
	goto MattShip_PumpRoom_EventScript_Wheel
	return


MattShip_PumpRoom_EventScript_Wheel2::
# 55 "data/maps/MattShip_PumpRoom/scripts.pory"
	setvar VAR_0x8004, 2
# 56 "data/maps/MattShip_PumpRoom/scripts.pory"
	goto MattShip_PumpRoom_EventScript_Wheel
	return


MattShip_PumpRoom_EventScript_Wheel3::
# 60 "data/maps/MattShip_PumpRoom/scripts.pory"
	setvar VAR_0x8004, 3
# 61 "data/maps/MattShip_PumpRoom/scripts.pory"
	goto MattShip_PumpRoom_EventScript_Wheel
	return


MattShip_PumpRoom_EventScript_Wheel4::
# 65 "data/maps/MattShip_PumpRoom/scripts.pory"
	setvar VAR_0x8004, 4
# 66 "data/maps/MattShip_PumpRoom/scripts.pory"
	goto MattShip_PumpRoom_EventScript_Wheel
	return


MattShip_PumpRoom_EventScript_Wheel5::
# 70 "data/maps/MattShip_PumpRoom/scripts.pory"
	setvar VAR_0x8004, 5
# 71 "data/maps/MattShip_PumpRoom/scripts.pory"
	goto MattShip_PumpRoom_EventScript_Wheel
	return


MattShip_PumpRoom_EventScript_Door::
# 75 "data/maps/MattShip_PumpRoom/scripts.pory"
	callnative MattShip_PumpEnd
# 76 "data/maps/MattShip_PumpRoom/scripts.pory"
	compare VAR_RESULT, PUMP_TO_INLET
	goto_if_ne MattShip_PumpRoom_EventScript_Door_1
	return

MattShip_PumpRoom_EventScript_Door_1:
# 77 "data/maps/MattShip_PumpRoom/scripts.pory"
	msgbox MattShip_PumpRoom_EventScript_Door_Text_0, MSGBOX_SIGN
	return


MattShip_PumpRoom_EventScript_Grunt1::
# 82 "data/maps/MattShip_PumpRoom/scripts.pory"
	trainerbattle_single TRAINER_GRUNT_MATT_SHIP_1, MattShip_PumpRoom_EventScript_Grunt1_Text_0, MattShip_PumpRoom_EventScript_Grunt1_Text_1
# 83 "data/maps/MattShip_PumpRoom/scripts.pory"
	msgbox MattShip_PumpRoom_EventScript_Grunt1_Text_2, MSGBOX_AUTOCLOSE
	return


MattShip_PumpRoom_EventScript_Grunt2::
# 87 "data/maps/MattShip_PumpRoom/scripts.pory"
	trainerbattle_single TRAINER_GRUNT_MATT_SHIP_2, MattShip_PumpRoom_EventScript_Grunt2_Text_0, MattShip_PumpRoom_EventScript_Grunt2_Text_1
# 88 "data/maps/MattShip_PumpRoom/scripts.pory"
	msgbox MattShip_PumpRoom_EventScript_Grunt2_Text_2, MSGBOX_AUTOCLOSE
	return


MattShip_PumpRoom_EventScript_Crewman::
# 92 "data/maps/MattShip_PumpRoom/scripts.pory"
	msgbox MattShip_PumpRoom_EventScript_Crewman_Text_0, MSGBOX_NPC
	return


MattShip_PumpRoom_EventScript_Wheel_Text_0:
# 16 "data/maps/MattShip_PumpRoom/scripts.pory"
	.string "The engine's getting tank water now.\n"
	.string "Better leave this alone.$"

MattShip_PumpRoom_EventScript_Wheel_Text_1:
# 20 "data/maps/MattShip_PumpRoom/scripts.pory"
	.string "It's a red handwheel.\n"
	.string "Turn it?$"

MattShip_PumpRoom_EventScript_Wheel_Text_2:
# 36 "data/maps/MattShip_PumpRoom/scripts.pory"
	.string "Tank water is running into the engine's\n"
	.string "cooling inlet.\p"
	.string "The watertight door clanks open!$"

MattShip_PumpRoom_EventScript_Wheel_Text_3:
# 39 "data/maps/MattShip_PumpRoom/scripts.pory"
	.string "Water reaches the cooling inlet, but\n"
	.string "it's been through the ballast tanks.\p"
	.string "An alarm buzzes.$"

MattShip_PumpRoom_EventScript_Door_Text_0:
# 77 "data/maps/MattShip_PumpRoom/scripts.pory"
	.string "The watertight door won't open until\n"
	.string "the engine has cooling water.$"

MattShip_PumpRoom_EventScript_Grunt1_Text_0:
# 82 "data/maps/MattShip_PumpRoom/scripts.pory"
	.string "Matt's orders. Nobody touches the\n"
	.string "pumps!$"

MattShip_PumpRoom_EventScript_Grunt1_Text_1:
# 82 "data/maps/MattShip_PumpRoom/scripts.pory"
	.string "Fine. Touch the pumps, then.$"

MattShip_PumpRoom_EventScript_Grunt1_Text_2:
# 83 "data/maps/MattShip_PumpRoom/scripts.pory"
	.string "The water's been going round and round\n"
	.string "the bilge for days.$"

MattShip_PumpRoom_EventScript_Grunt2_Text_0:
# 87 "data/maps/MattShip_PumpRoom/scripts.pory"
	.string "You came down through the hold? Then\n"
	.string "you're not going back up!$"

MattShip_PumpRoom_EventScript_Grunt2_Text_1:
# 87 "data/maps/MattShip_PumpRoom/scripts.pory"
	.string "Okay, okay, go back up.$"

MattShip_PumpRoom_EventScript_Grunt2_Text_2:
# 88 "data/maps/MattShip_PumpRoom/scripts.pory"
	.string "That door only opens once the engine's\n"
	.string "cooled.$"

MattShip_PumpRoom_EventScript_Crewman_Text_0:
# 92 "data/maps/MattShip_PumpRoom/scripts.pory"
	.string "Water you can see is water you can't\n"
	.string "walk through.\p"
	.string "And the engine wants it straight from\n"
	.string "the tanks.$"
