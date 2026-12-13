TimahCity_NorthTosaReserve_Gateway_MapScripts::
# 2 "data/maps/TimahCity_NorthTosaReserve_Gateway/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, TimahCity_NorthTosaReserve_Gateway_OnTransition
	.byte 0


TimahCity_NorthTosaReserve_Gateway_OnTransition::
# 9 "data/maps/TimahCity_NorthTosaReserve_Gateway/scripts.pory"
	setflag FLAG_TEMP_2
# 10 "data/maps/TimahCity_NorthTosaReserve_Gateway/scripts.pory"
	compare VAR_NORTH_TOSA_RESERVE_STATE, 1
	goto_if_ge TimahCity_NorthTosaReserve_Gateway_OnTransition_2
# 15 "data/maps/TimahCity_NorthTosaReserve_Gateway/scripts.pory"
	getplayerxy VAR_TEMP_2, VAR_TEMP_3
# 16 "data/maps/TimahCity_NorthTosaReserve_Gateway/scripts.pory"
	compare VAR_TEMP_3, 9
	goto_if_eq TimahCity_NorthTosaReserve_Gateway_OnTransition_5
TimahCity_NorthTosaReserve_Gateway_OnTransition_1:
	end

TimahCity_NorthTosaReserve_Gateway_OnTransition_2:
# 11 "data/maps/TimahCity_NorthTosaReserve_Gateway/scripts.pory"
	setflag FLAG_TEMP_1
# 12 "data/maps/TimahCity_NorthTosaReserve_Gateway/scripts.pory"
	clearflag FLAG_TEMP_2
	goto TimahCity_NorthTosaReserve_Gateway_OnTransition_1

TimahCity_NorthTosaReserve_Gateway_OnTransition_5:
# 17 "data/maps/TimahCity_NorthTosaReserve_Gateway/scripts.pory"
	setvar VAR_TEMP_1, 1
# 18 "data/maps/TimahCity_NorthTosaReserve_Gateway/scripts.pory"
	setobjectxyperm LOCALID_RANGER, 5, 9
# 19 "data/maps/TimahCity_NorthTosaReserve_Gateway/scripts.pory"
	setobjectmovementtype LOCALID_RANGER, MOVEMENT_TYPE_FACE_LEFT
	goto TimahCity_NorthTosaReserve_Gateway_OnTransition_1


TimahCity_NorthTosaReserve_Gateway_EventScript_Ranger_Blocked::
# 26 "data/maps/TimahCity_NorthTosaReserve_Gateway/scripts.pory"
	lock
# 27 "data/maps/TimahCity_NorthTosaReserve_Gateway/scripts.pory"
	faceplayer
# 28 "data/maps/TimahCity_NorthTosaReserve_Gateway/scripts.pory"
	compare VAR_NORTH_TOSA_RESERVE_STATE, 1
	goto_if_ge TimahCity_NorthTosaReserve_Gateway_EventScript_Ranger_Blocked_2
# 34 "data/maps/TimahCity_NorthTosaReserve_Gateway/scripts.pory"
	msgbox TimahCity_NorthTosaReserve_Gateway_EventScript_Ranger_Blocked_Text_1, MSGBOX_DEFAULT
# 35 "data/maps/TimahCity_NorthTosaReserve_Gateway/scripts.pory"
	closemessage
# 36 "data/maps/TimahCity_NorthTosaReserve_Gateway/scripts.pory"
	delay 30
# 38 "data/maps/TimahCity_NorthTosaReserve_Gateway/scripts.pory"
	goto_if_set FLAG_BADGE01_GET, TimahCity_NorthTosaReserve_Gateway_EventScript_Ranger_Blocked_7
TimahCity_NorthTosaReserve_Gateway_EventScript_Ranger_Blocked_4:
# 41 "data/maps/TimahCity_NorthTosaReserve_Gateway/scripts.pory"
	compare VAR_TEMP_1, 1
	goto_if_eq TimahCity_NorthTosaReserve_Gateway_EventScript_Ranger_Blocked_12
# 44 "data/maps/TimahCity_NorthTosaReserve_Gateway/scripts.pory"
	msgbox TimahCity_NorthTosaReserve_Gateway_EventScript_Ranger_Blocked_Text_3, MSGBOX_DEFAULT
TimahCity_NorthTosaReserve_Gateway_EventScript_Ranger_Blocked_11:
# 46 "data/maps/TimahCity_NorthTosaReserve_Gateway/scripts.pory"
	msgbox TimahCity_NorthTosaReserve_Gateway_EventScript_Ranger_Blocked_Text_4, MSGBOX_DEFAULT
# 47 "data/maps/TimahCity_NorthTosaReserve_Gateway/scripts.pory"
	closemessage
# 48 "data/maps/TimahCity_NorthTosaReserve_Gateway/scripts.pory"
	release
	end

TimahCity_NorthTosaReserve_Gateway_EventScript_Ranger_Blocked_2:
# 29 "data/maps/TimahCity_NorthTosaReserve_Gateway/scripts.pory"
	msgbox TimahCity_NorthTosaReserve_Gateway_EventScript_Ranger_Blocked_Text_0, MSGBOX_DEFAULT
# 30 "data/maps/TimahCity_NorthTosaReserve_Gateway/scripts.pory"
	closemessage
# 31 "data/maps/TimahCity_NorthTosaReserve_Gateway/scripts.pory"
	release
	end

TimahCity_NorthTosaReserve_Gateway_EventScript_Ranger_Blocked_5:
# 39 "data/maps/TimahCity_NorthTosaReserve_Gateway/scripts.pory"
	goto TimahCity_NorthTosaReserve_Gateway_EventScript_Ranger_Allow
	goto TimahCity_NorthTosaReserve_Gateway_EventScript_Ranger_Blocked_4

TimahCity_NorthTosaReserve_Gateway_EventScript_Ranger_Blocked_6:
# 38 "data/maps/TimahCity_NorthTosaReserve_Gateway/scripts.pory"
	goto_if_set FLAG_BADGE03_GET, TimahCity_NorthTosaReserve_Gateway_EventScript_Ranger_Blocked_5
	goto TimahCity_NorthTosaReserve_Gateway_EventScript_Ranger_Blocked_4

TimahCity_NorthTosaReserve_Gateway_EventScript_Ranger_Blocked_7:
# 38 "data/maps/TimahCity_NorthTosaReserve_Gateway/scripts.pory"
	goto_if_set FLAG_BADGE02_GET, TimahCity_NorthTosaReserve_Gateway_EventScript_Ranger_Blocked_6
	goto TimahCity_NorthTosaReserve_Gateway_EventScript_Ranger_Blocked_4

TimahCity_NorthTosaReserve_Gateway_EventScript_Ranger_Blocked_12:
# 42 "data/maps/TimahCity_NorthTosaReserve_Gateway/scripts.pory"
	msgbox TimahCity_NorthTosaReserve_Gateway_EventScript_Ranger_Blocked_Text_2, MSGBOX_DEFAULT
	goto TimahCity_NorthTosaReserve_Gateway_EventScript_Ranger_Blocked_11


TimahCity_NorthTosaReserve_Gateway_EventScript_Ranger_Allow::
# 53 "data/maps/TimahCity_NorthTosaReserve_Gateway/scripts.pory"
	msgbox TimahCity_NorthTosaReserve_Gateway_EventScript_Ranger_Allow_Text_0, MSGBOX_DEFAULT
# 54 "data/maps/TimahCity_NorthTosaReserve_Gateway/scripts.pory"
	closemessage
# 55 "data/maps/TimahCity_NorthTosaReserve_Gateway/scripts.pory"
	setvar VAR_NORTH_TOSA_RESERVE_STATE, 1
# 56 "data/maps/TimahCity_NorthTosaReserve_Gateway/scripts.pory"
	compare VAR_TEMP_1, 0
	goto_if_eq TimahCity_NorthTosaReserve_Gateway_EventScript_Ranger_Allow_2
TimahCity_NorthTosaReserve_Gateway_EventScript_Ranger_Allow_1:
# 66 "data/maps/TimahCity_NorthTosaReserve_Gateway/scripts.pory"
	release
	end

TimahCity_NorthTosaReserve_Gateway_EventScript_Ranger_Allow_2:
# 57 "data/maps/TimahCity_NorthTosaReserve_Gateway/scripts.pory"
	setvar VAR_TEMP_1, 1
# 59 "data/maps/TimahCity_NorthTosaReserve_Gateway/scripts.pory"
	compare VAR_FACING, DIR_WEST
	goto_if_eq TimahCity_NorthTosaReserve_Gateway_EventScript_Ranger_Allow_5
# 62 "data/maps/TimahCity_NorthTosaReserve_Gateway/scripts.pory"
	applymovement LOCALID_RANGER, TimahCity_NorthTosaReserve_Gateway_EventScript_Ranger_Allow_Movement_1
TimahCity_NorthTosaReserve_Gateway_EventScript_Ranger_Allow_4:
# 64 "data/maps/TimahCity_NorthTosaReserve_Gateway/scripts.pory"
	waitmovement 0
	goto TimahCity_NorthTosaReserve_Gateway_EventScript_Ranger_Allow_1

TimahCity_NorthTosaReserve_Gateway_EventScript_Ranger_Allow_5:
# 60 "data/maps/TimahCity_NorthTosaReserve_Gateway/scripts.pory"
	applymovement LOCALID_RANGER, TimahCity_NorthTosaReserve_Gateway_EventScript_Ranger_Allow_Movement_0
	goto TimahCity_NorthTosaReserve_Gateway_EventScript_Ranger_Allow_4


TimahCity_NorthTosaReserve_Gateway_EventScript_Ranger_Berries::
# 71 "data/maps/TimahCity_NorthTosaReserve_Gateway/scripts.pory"
	msgbox TimahCity_NorthTosaReserve_Gateway_EventScript_Ranger_Berries_Text_0, MSGBOX_NPC
	return


# 60 "data/maps/TimahCity_NorthTosaReserve_Gateway/scripts.pory"
TimahCity_NorthTosaReserve_Gateway_EventScript_Ranger_Allow_Movement_0:
# 60 "data/maps/TimahCity_NorthTosaReserve_Gateway/scripts.pory"
	walk_left
# 60 "data/maps/TimahCity_NorthTosaReserve_Gateway/scripts.pory"
	face_right
	step_end

# 62 "data/maps/TimahCity_NorthTosaReserve_Gateway/scripts.pory"
TimahCity_NorthTosaReserve_Gateway_EventScript_Ranger_Allow_Movement_1:
# 62 "data/maps/TimahCity_NorthTosaReserve_Gateway/scripts.pory"
	walk_right
# 62 "data/maps/TimahCity_NorthTosaReserve_Gateway/scripts.pory"
	face_left
	step_end

TimahCity_NorthTosaReserve_Gateway_EventScript_Ranger_Blocked_Text_0:
# 29 "data/maps/TimahCity_NorthTosaReserve_Gateway/scripts.pory"
	.string "You're all set. Enjoy the reserve, and\n"
	.string "look after the Pokémon in there!$"

TimahCity_NorthTosaReserve_Gateway_EventScript_Ranger_Blocked_Text_1:
# 34 "data/maps/TimahCity_NorthTosaReserve_Gateway/scripts.pory"
	.string "Hi there! If you're looking to enter the\n"
	.string "reserve I'll need to see your permit.$"

TimahCity_NorthTosaReserve_Gateway_EventScript_Ranger_Blocked_Text_2:
# 42 "data/maps/TimahCity_NorthTosaReserve_Gateway/scripts.pory"
	.string "Ah, it doesn't look like you've got the\n"
	.string "right certification for this part of the\l"
	.string "reserve. You can head through to Timah\l"
	.string "City, but I won't be able to let you back\l"
	.string "in this way.$"

TimahCity_NorthTosaReserve_Gateway_EventScript_Ranger_Blocked_Text_3:
# 44 "data/maps/TimahCity_NorthTosaReserve_Gateway/scripts.pory"
	.string "Ah, it doesn't look like you've got the\n"
	.string "right certification to enter this part\l"
	.string "of the reserve. I'm afraid I can't let\l"
	.string "you through.$"

TimahCity_NorthTosaReserve_Gateway_EventScript_Ranger_Blocked_Text_4:
# 46 "data/maps/TimahCity_NorthTosaReserve_Gateway/scripts.pory"
	.string "Come back once you've earned the Gym\n"
	.string "Badges from Timah City, Faber Town and\l"
	.string "Bura City.$"

TimahCity_NorthTosaReserve_Gateway_EventScript_Ranger_Allow_Text_0:
# 53 "data/maps/TimahCity_NorthTosaReserve_Gateway/scripts.pory"
	.string "Ah, it looks like you've got the right\n"
	.string "certification to enter this part of the\l"
	.string "reserve. You may proceed.$"

TimahCity_NorthTosaReserve_Gateway_EventScript_Ranger_Berries_Text_0:
# 71 "data/maps/TimahCity_NorthTosaReserve_Gateway/scripts.pory"
	.string "Off into the reserve? Keep an eye out\n"
	.string "for Berries while you're in there. The\l"
	.string "older Rangers swear there's an Enigma\l"
	.string "Berry growing somewhere out there.\l"
	.string "Nobody knows where it came from, or\l"
	.string "quite what it does.$"
