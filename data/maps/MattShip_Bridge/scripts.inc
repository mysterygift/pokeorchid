MattShip_Bridge_MapScripts::
	.byte 0


MattShip_Bridge_EventScript_FirstMate::
# 9 "data/maps/MattShip_Bridge/scripts.pory"
	trainerbattle_single TRAINER_MATT_SHIP_FIRST_MATE, MattShip_Bridge_EventScript_FirstMate_Text_0, MattShip_Bridge_EventScript_FirstMate_Text_1
# 10 "data/maps/MattShip_Bridge/scripts.pory"
	msgbox MattShip_Bridge_EventScript_FirstMate_Text_2, MSGBOX_AUTOCLOSE
	return


MattShip_Bridge_EventScript_Matt::
# 14 "data/maps/MattShip_Bridge/scripts.pory"
	lock
# 15 "data/maps/MattShip_Bridge/scripts.pory"
	msgbox MattShip_Bridge_EventScript_Matt_Text_0, MSGBOX_DEFAULT
# 16 "data/maps/MattShip_Bridge/scripts.pory"
	closemessage
# 17 "data/maps/MattShip_Bridge/scripts.pory"
	applymovement LOCALID_BRIDGE_MATT, Common_Movement_ExclamationMark
# 18 "data/maps/MattShip_Bridge/scripts.pory"
	waitmovement 0
# 19 "data/maps/MattShip_Bridge/scripts.pory"
	faceplayer
# 20 "data/maps/MattShip_Bridge/scripts.pory"
	msgbox MattShip_Bridge_EventScript_Matt_Text_1, MSGBOX_DEFAULT
# 21 "data/maps/MattShip_Bridge/scripts.pory"
	msgbox MattShip_Bridge_EventScript_Matt_Text_2, MSGBOX_DEFAULT
# 22 "data/maps/MattShip_Bridge/scripts.pory"
	trainerbattle_no_intro TRAINER_MATT_SHIP, MattShip_Bridge_Text_MattDefeat
# 23 "data/maps/MattShip_Bridge/scripts.pory"
	msgbox MattShip_Bridge_EventScript_Matt_Text_3, MSGBOX_DEFAULT
# 24 "data/maps/MattShip_Bridge/scripts.pory"
	msgbox MattShip_Bridge_EventScript_Matt_Text_4, MSGBOX_DEFAULT
# 25 "data/maps/MattShip_Bridge/scripts.pory"
	closemessage
# 26 "data/maps/MattShip_Bridge/scripts.pory"
	applymovement LOCALID_BRIDGE_MATT, MattShip_Bridge_Movement_ToWing
# 27 "data/maps/MattShip_Bridge/scripts.pory"
	waitmovement 0
# 28 "data/maps/MattShip_Bridge/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 29 "data/maps/MattShip_Bridge/scripts.pory"
	playse SE_DOOR
# 30 "data/maps/MattShip_Bridge/scripts.pory"
	removeobject LOCALID_BRIDGE_MATT
# 31 "data/maps/MattShip_Bridge/scripts.pory"
	setflag FLAG_HIDE_MATT_SHIP_MATT
# 32 "data/maps/MattShip_Bridge/scripts.pory"
	setflag FLAG_MATT_SHIP_DEFEATED
# 33 "data/maps/MattShip_Bridge/scripts.pory"
	delay 30
# 34 "data/maps/MattShip_Bridge/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 35 "data/maps/MattShip_Bridge/scripts.pory"
	msgbox MattShip_Bridge_EventScript_Matt_Text_5, MSGBOX_DEFAULT
# 36 "data/maps/MattShip_Bridge/scripts.pory"
	release
	return


# 39 "data/maps/MattShip_Bridge/scripts.pory"
MattShip_Bridge_Movement_ToWing:
# 40 "data/maps/MattShip_Bridge/scripts.pory"
	face_right
# 41 "data/maps/MattShip_Bridge/scripts.pory"
	walk_right
# 42 "data/maps/MattShip_Bridge/scripts.pory"
	face_right
	step_end

MattShip_Bridge_EventScript_Wheel::
# 50 "data/maps/MattShip_Bridge/scripts.pory"
	msgbox MattShip_Bridge_EventScript_Wheel_Text_0, MSGBOX_SIGN
	return


MattShip_Bridge_EventScript_Console::
# 54 "data/maps/MattShip_Bridge/scripts.pory"
	msgbox MattShip_Bridge_EventScript_Console_Text_0, MSGBOX_SIGN
	return


MattShip_Bridge_EventScript_Chart::
# 58 "data/maps/MattShip_Bridge/scripts.pory"
	msgbox MattShip_Bridge_EventScript_Chart_Text_0, MSGBOX_SIGN
	return


MattShip_Bridge_EventScript_FirstMate_Text_0:
# 9 "data/maps/MattShip_Bridge/scripts.pory"
	.string "Matt doesn't want to be disturbed.\n"
	.string "You'll have to get past me first.$"

MattShip_Bridge_EventScript_FirstMate_Text_1:
# 9 "data/maps/MattShip_Bridge/scripts.pory"
	.string "I really should have locked my cabin.$"

MattShip_Bridge_EventScript_FirstMate_Text_2:
# 10 "data/maps/MattShip_Bridge/scripts.pory"
	.string "Matt's at the windows. He's been waiting\n"
	.string "for you.$"

MattShip_Bridge_EventScript_Matt_Text_0:
# 15 "data/maps/MattShip_Bridge/scripts.pory"
	.string "Matt: You've beaten Shelly and\n"
	.string "Courtney, and you've beaten me twice.$"

MattShip_Bridge_EventScript_Matt_Text_1:
# 20 "data/maps/MattShip_Bridge/scripts.pory"
	.string "Matt: Do you know what's on this ship?\n"
	.string "It's only water, and everybody needs it.$"

MattShip_Bridge_EventScript_Matt_Text_2:
# 21 "data/maps/MattShip_Bridge/scripts.pory"
	.string "Matt: When people are thirsty, they\n"
	.string "never ask who they're buying it from.$"

MattShip_Bridge_EventScript_Matt_Text_3:
# 23 "data/maps/MattShip_Bridge/scripts.pory"
	.string "Matt: You can keep the ship, and you\n"
	.string "can keep the water. It was only money.$"

MattShip_Bridge_EventScript_Matt_Text_4:
# 24 "data/maps/MattShip_Bridge/scripts.pory"
	.string "Matt: I know a coast where nobody asks\n"
	.string "any questions at all.$"

MattShip_Bridge_EventScript_Matt_Text_5:
# 35 "data/maps/MattShip_Bridge/scripts.pory"
	.string "Matt went out by the wing door.\p"
	.string "By the time you reach the window, his\n"
	.string "boat is gone into the rain.$"

MattShip_Bridge_EventScript_Wheel_Text_0:
# 50 "data/maps/MattShip_Bridge/scripts.pory"
	.string "It's the ship's wheel. The ship is at\n"
	.string "anchor, so it won't turn.$"

MattShip_Bridge_EventScript_Console_Text_0:
# 54 "data/maps/MattShip_Bridge/scripts.pory"
	.string "The screens show the anchor chain, and\n"
	.string "rain all over the radar.$"

MattShip_Bridge_EventScript_Chart_Text_0:
# 58 "data/maps/MattShip_Bridge/scripts.pory"
	.string "It's a chart of the coast round\n"
	.string "Wavebreak Town.$"

MattShip_Bridge_Text_MattDefeat::
# 45 "data/maps/MattShip_Bridge/scripts.pory"
	.string "Hm. I should have sailed last night.$"
